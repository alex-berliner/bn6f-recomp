/*
 * engine/save.c
 * Writes, reads and checks the save in SRAM.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── save_writeAndVerifyEWRAMToSRAM_803F79E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r8, r9, r10, r11, r12;
    bool z, n;
} call_save_BackupToGamePakWithRetry_803FAB4_result;
/* register form: generated wrapper: save_BackupToGamePakWithRetry_803FAB4 has no typed C interface yet */
static inline call_save_BackupToGamePakWithRetry_803FAB4_result call_save_BackupToGamePakWithRetry_803FAB4(u32 r8,
                                                                                                           u32 r9,
                                                                                                           u32 r11,
                                                                                                           u32 r12) {
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_BackupToGamePakWithRetry_803FAB4);
    return (call_save_BackupToGamePakWithRetry_803FAB4_result){R4, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: rollRngSeedIntoExtraToolkitPtrs_8006e26 has no typed C interface yet */
static inline void call_rollRngSeedIntoExtraToolkitPtrs_8006e26(void) {
    GUEST_CALL(rollRngSeedIntoExtraToolkitPtrs_8006e26);
}

/* register form: generated wrapper: info_copyTimestampToWorkArea_803F8B2 has no typed C interface yet */
static inline void call_info_copyTimestampToWorkArea_803F8B2(void) {
    GUEST_CALL(info_copyTimestampToWorkArea_803F8B2);
}

typedef struct {
    u32 r0, r4;
} call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result;
/* register form: generated wrapper: s2001c04_ComputeChecksumOfEwramRegion_803F894 has no typed C interface yet */
static inline call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result
call_s2001c04_ComputeChecksumOfEwramRegion_803F894(void) {
    GUEST_CALL(s2001c04_ComputeChecksumOfEwramRegion_803F894);
    return (call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result){R0, R4};
}

/* register form: generated wrapper: save_CommitWorkBufferToGamePak_803FB04 has no typed C interface yet */
static inline void call_save_CommitWorkBufferToGamePak_803FB04(u32 r0) {
    R0 = r0;
    GUEST_CALL(save_CommitWorkBufferToGamePak_803FB04);
}

/* register form: generated wrapper: encryption_xorBufferWithKey_8006df6 has no typed C interface yet */
static inline void call_encryption_xorBufferWithKey_8006df6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(encryption_xorBufferWithKey_8006df6);
}

typedef struct {
    u32 r3, r4, r5;
} call_libSave_CopyToGamePak_result;
/* register form: generated wrapper: libSave_CopyToGamePak has no typed C interface yet */
static inline call_libSave_CopyToGamePak_result call_libSave_CopyToGamePak_save_writeAndVerifyEWRAMToSRAM_803F79E(
    u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(libSave_CopyToGamePak);
    return (call_libSave_CopyToGamePak_result){R3, R4, R5};
}

typedef struct {
    u32 r0, r5, r6, r8, r9, r10, r11, r12;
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
    return (call_save_runCompareRoutineFromStack_814D9C4_result){R0, R5, R6, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: encryption_save_memSetFlags_8006E0E has no typed C interface yet */
static inline void call_encryption_save_memSetFlags_8006E0E_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(encryption_save_memSetFlags_8006E0E);
}

typedef struct {
    bool c, v;
} call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E
call_ClearEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E){CARRY_FLAG(),
                                                                                            OVERFLOW_FLAG()};
}

typedef struct {
    bool c, v;
} call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E
call_SetEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E){CARRY_FLAG(),
                                                                                          OVERFLOW_FLAG()};
}

#define SAVE_BUFFER_SIZE     0x6710
#define SAVE_SRAM_ADDRESS    0x0E000100
#define SAVE_VERIFY_ATTEMPTS 3
#define S2001C04_CHECKSUM    0x68
/* EVENT_1704, split into the two immediates the flag routines take */
#define SAVE_FAILED_FLAG_LO 0x17
#define SAVE_FAILED_FLAG_HI 4

/* Record where the overworld player is standing, so loading the save puts them back there. */
static void store_player_position_in_game_state(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    gameState->PlayerX = player->X;
    gameState->PlayerY = player->Y;
    gameState->PlayerZ = player->Z;
    gameState->PlayerFacingDirection = player->FacingDirection;
}

/* Write the save to the cartridge and read it back to verify it.
 * keepStoredPosition == 0 first stores the player's current position in the save.
 * r8/r9/r11/r12 are only handed on to the callees.
 * Returns 0 on success, 1 on failure (and clears EVENT_1704). */
u32 write_and_verify_save(u32 keepStoredPosition, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_save_BackupToGamePakWithRetry_803FAB4_result backup =
        call_save_BackupToGamePakWithRetry_803FAB4(r8, r9, r11, r12);
    r8 = backup.r8;
    r9 = backup.r9;
    r11 = backup.r11;
    r12 = backup.r12;

    if (backup.z) {
        if (keepStoredPosition == 0) {
            store_player_position_in_game_state();
        }

        /* The whole write is redone if the buffer's checksum no longer matches afterwards. */
        for (;;) {
            u32 attempt;
            bool verified = false;

            call_rollRngSeedIntoExtraToolkitPtrs_8006e26();
            call_info_copyTimestampToWorkArea_803F8B2();
            call_save_CommitWorkBufferToGamePak_803FB04(call_s2001c04_ComputeChecksumOfEwramRegion_803F894().r0);
            call_encryption_xorBufferWithKey_8006df6(A_timer_2000000, SAVE_BUFFER_SIZE);

            for (attempt = 0; attempt < SAVE_VERIFY_ATTEMPTS; attempt++) {
                call_save_runCompareRoutineFromStack_814D9C4_result compare;

                call_libSave_CopyToGamePak_save_writeAndVerifyEWRAMToSRAM_803F79E(A_timer_2000000, SAVE_SRAM_ADDRESS,
                                                                                  SAVE_BUFFER_SIZE);
                compare = call_save_runCompareRoutineFromStack_814D9C4(A_timer_2000000, SAVE_SRAM_ADDRESS,
                                                                       SAVE_BUFFER_SIZE, attempt, r8, r9, r11, r12);
                r8 = compare.r8;
                r9 = compare.r9;
                r11 = compare.r11;
                r12 = compare.r12;

                if (compare.r0 == 0) {
                    verified = true;
                    break;
                }
            }

            call_encryption_save_memSetFlags_8006E0E_save_writeAndVerifyEWRAMToSRAM_803F79E(A_timer_2000000,
                                                                                            SAVE_BUFFER_SIZE);
            if (!verified) {
                break;
            }

            u32 savedChecksum = LD32((uintptr_t)eToolkit.S2001c04_Ptr + S2001C04_CHECKSUM);
            if (call_s2001c04_ComputeChecksumOfEwramRegion_803F894().r0 == savedChecksum) {
                call_SetEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(SAVE_FAILED_FLAG_LO,
                                                                                      SAVE_FAILED_FLAG_HI);
                return 0;
            }
        }
    }

    call_ClearEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(SAVE_FAILED_FLAG_LO, SAVE_FAILED_FLAG_HI);
    return 1;
}

/* save_writeAndVerifyEWRAMToSRAM_803F79E() -> r0; r1-r7 preserved. Keeps the stored position. */
Next save_writeAndVerifyEWRAMToSRAM_803F79E(void) {
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    R0 = write_and_verify_save(1, R8, R9, R11, R12);
    R1 = r1, R2 = r2, R3 = r3;
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    RETURN_TO_CALLER();
}

/* Shared entry: r4 = keep-stored-position flag, {r1-r7,lr} already pushed by the jumper. */
Next loc_803F7A2(void) {
    R0 = write_and_verify_save(R4, R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 1 | 1u << 2 | 1u << 3 | 1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── toolkit_initAndVerifyWorkArea_0803F838 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: save_readSramViaStackCopy_814D8F0 has no typed C interface yet */
static inline void call_sub_814D8F0_toolkit_initAndVerifyWorkArea_0803F838(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(save_readSramViaStackCopy_814D8F0);
}

void xor_buffer_with_key(u8 *base, u32 size);
/* generated wrapper: encryption_save_memSetFlags_8006E0E calls its typed function xor_buffer_with_key directly (C values, no guest registers) */
static inline void call_encryption_save_memSetFlags_8006E0E(u8 *base, u32 size) {
    xor_buffer_with_key(base, size);
}

void set_extra_toolkit_pointers(void);
/* generated wrapper: SetExtraToolkitPointers calls its typed function set_extra_toolkit_pointers directly (C values, no guest registers) */
static inline void call_SetExtraToolkitPointers(void) {
    set_extra_toolkit_pointers();
}

u32 verify_ewram_work_area_checksum(void);
/* generated wrapper: verifyEwramWorkAreaChecksum_803F8C4 calls its typed function verify_ewram_work_area_checksum directly (C values, no guest registers) */
static inline bool call_verifyEwramWorkAreaChecksum_803F8C4(void) {
    u32 result = verify_ewram_work_area_checksum();
    return result == 0;
}

u32 info_text_timestamp_mismatch(void);
/* generated wrapper: infoText_IsTimestampUnchanged_803F8F4 calls its typed function info_text_timestamp_mismatch directly (C values, no guest registers) */
static inline bool call_infoText_IsTimestampUnchanged_803F8F4(void) {
    u32 result = info_text_timestamp_mismatch();
    return result == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void seed_primary_rng(void);
/* generated wrapper: SeedRNG calls its typed function seed_primary_rng directly (C values, no guest registers) */
static inline void call_SeedRNG(void) {
    seed_primary_rng();
}

u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
/* generated wrapper: RandomizeExtraToolkitPointers calls its typed function randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers directly (C values, no guest registers) */
static inline void call_RandomizeExtraToolkitPointers(void) {
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
}

/* Restore the saved work area. Return TRUE if either verification fails. */
bool init_and_verify_work_area(void) {
    const u32 saveAddress = 0x0E000100;
    const u32 workArea = A_timer_2000000;
    const u32 workAreaSize = 0x6710;

    call_sub_814D8F0_toolkit_initAndVerifyWorkArea_0803F838(saveAddress, workArea, workAreaSize);
    call_encryption_save_memSetFlags_8006E0E(G(u8, workArea), workAreaSize);
    call_SetExtraToolkitPointers();

    bool valid = call_verifyEwramWorkAreaChecksum_803F8C4() && call_infoText_IsTimestampUnchanged_803F8F4();

    if (valid) {
        call_SetEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(EVENT_1704 >> 8, EVENT_1704 & 0xFF);
    } else {
        /* Reset the RNG when the saved work area cannot be trusted. */
        call_ClearEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(EVENT_1704 >> 8, EVENT_1704 & 0xFF);
        call_SeedRNG();
    }

    call_RandomizeExtraToolkitPointers();
    return !valid;
}

Next toolkit_initAndVerifyWorkArea_0803F838(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved4 = R4;
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = init_and_verify_work_area();
    R1 = saved1, R2 = saved2, R3 = saved3;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── s2001c04_ComputeChecksumOfEwramRegion_803F894 ── */
enum {
    CHECKSUMMED_BYTES = 0x6710, /* length of the EWRAM region covered by the checksum */
    CHECKSUM_BIAS = 0x18        /* added to the byte sum before it is stored */
};

/* S2001c04 work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x68];
    u32 Checksum;
} ChecksumWorkArea;

/* Sums the bytes of the EWRAM region from the last one down to the first, adds the bias,
 * then stores the checksum in the S2001c04 work area and returns it. */
u32 s2001c04_checksum_ewram(const u8 *region) {
    ChecksumWorkArea *work = (ChecksumWorkArea *)eToolkit.S2001c04_Ptr;
    u32 sum = 0;

    /* The stored checksum lies inside the summed region, so it is cleared first. */
    work->Checksum = 0;

    for (s32 offset = CHECKSUMMED_BYTES - 1; offset >= 0; offset--) {
        sum += region[offset];
    }

    sum += CHECKSUM_BIAS;
    work->Checksum = sum;
    return sum;
}

/* s2001c04_ComputeChecksumOfEwramRegion_803F894() -> r0 = checksum */
Next s2001c04_ComputeChecksumOfEwramRegion_803F894(void) {
    R0 = s2001c04_checksum_ewram(G(u8, A_timer_2000000));
    RETURN_TO_CALLER();
}

/* ── info_copyTimestampToWorkArea_803F8B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 remaining_count; /* count left over after the copy */
    u32 last_value;      /* value left behind after the copy */
} call_CopyBytes_result_info_copyTimestampToWorkArea_803F8B2;
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_info_copyTimestampToWorkArea_803F8B2(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Copy the 20-byte timestamp text into the toolkit's work area.
 * The destination is the S2001c04 buffer plus the timestamp slot position.
 * bn6f has no member for the S2001c04 field at this position, so the
 * destination is computed from the struct pointer as an address. */
#define TIMESTAMP_BYTES 0x14 /* length of the timestamp text */

void copy_timestamp_to_work_area(void) {
    u8 *work_area = &eToolkit.S2001c04_Ptr->BuildString[0];
    call_CopyBytes_info_copyTimestampToWorkArea_803F8B2(EXE6_InfoText_timestamp, work_area, TIMESTAMP_BYTES);
}

/* info_copyTimestampToWorkArea_803F8B2 -> nothing; the toolkit is the global eToolkit */
Next info_copyTimestampToWorkArea_803F8B2(void) {
    copy_timestamp_to_work_area();
    RETURN_TO_CALLER();
}

/* ── verifyEwramWorkAreaChecksum_803F8C4 ── */
enum { EWRAM_WORK_AREA_SIZE = 0x6710, EWRAM_CHECKSUM_BIAS = 0x18 };

/* Layout of the checksum storage in S2001c04 as this function uses it. */
typedef struct {
    u8 pad_00[0x68];
    u32 StoredChecksum;
} EwramChecksumState;

/* Clear the stored checksum before summing the work area in reverse order.
 * Returns 0 if the checksums match, else 1. */
u32 verify_ewram_work_area_checksum(void) {
    EwramChecksumState *state = (EwramChecksumState *)eToolkit.S2001c04_Ptr;
    const u8 *work_area = (const u8 *)timer_2000000;
    u32 stored_checksum = state->StoredChecksum;
    u32 sum = 0;

    state->StoredChecksum = 0;

    for (s32 offset = EWRAM_WORK_AREA_SIZE - 1; offset >= 0; --offset) {
        sum += work_area[offset];
    }

    sum += EWRAM_CHECKSUM_BIAS;
    return sum != stored_checksum;
}

/* Set the zero flag when the work area checksum matches. */
Next verifyEwramWorkAreaChecksum_803F8C4(void) {
    R0 = verify_ewram_work_area_checksum();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── infoText_IsTimestampUnchanged_803F8F4 ── */
/* Timestamp block: 20 bytes at toolkit->S2001c04 + 0x6C, compared against
 * EXE6_InfoText_timestamp from the last byte (index 0x13) down to index 0. */
#define INFO_TEXT_TIMESTAMP_LAST_INDEX 0x13

/* Returns 1 as soon as a byte differs, or 0 if every byte matches. */
u32 info_text_timestamp_mismatch(void) {
    u8 *block = &eToolkit.S2001c04_Ptr->BuildString[0];
    const u8 *expected = EXE6_InfoText_timestamp;

    for (s32 i = INFO_TEXT_TIMESTAMP_LAST_INDEX; i >= 0; i--) {
        if (block[i] != expected[i]) {
            return 1;
        }
    }
    return 0;
}

/* infoText_IsTimestampUnchanged_803F8F4(r10 = toolkit) -> r0; sets N/Z from r0.
 * Z is set when the timestamp is unchanged (result 0). */
Next infoText_IsTimestampUnchanged_803F8F4(void) {
    R0 = info_text_timestamp_mismatch();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── saveInfoTextBlockToSram ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_saveInfoTextBlockToSram(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak_saveInfoTextBlockToSram(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

typedef struct {
    u32 r0, r5, r6, r10;
} call_save_runCompareRoutineFromStack_814D9C4_result_saveInfoTextBlockToSram;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result_saveInfoTextBlockToSram
call_save_runCompareRoutineFromStack_814D9C4_saveInfoTextBlockToSram(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result_saveInfoTextBlockToSram){R0, R5, R6, R10};
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_saveInfoTextBlockToSram(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_saveInfoTextBlockToSram(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define INFO_TEXT_TIMESTAMP_SIZE 0x14
#define INFO_TEXT_BLOCK_SIZE     0x28
#define INFO_TEXT_SAVE_ATTEMPTS  3
#define INFO_TEXT_GAMEPAK_ADDR   0x0E007E00
#define EVENT_172E_ARG0          0x17 /* first immediate passed to the flag routines */
#define EVENT_172E_ARG1          0x2E /* second immediate */

/* Byte sum of the 40-byte info-text block, as a 32-bit word. */
static u32 info_text_block_checksum(void) {
    u32 sum = 0;
    for (u32 i = 0; i < INFO_TEXT_BLOCK_SIZE; i++) {
        sum += byte_2006710[i];
    }
    return sum;
}

/* Copies the info-text timestamp and block to save memory, then writes the block to the
 * Game Pak and verifies it up to INFO_TEXT_SAVE_ATTEMPTS times.
 * EVENT_172E is set when the save verifies and cleared when every attempt fails.
 * Returns 0 on success, 1 on failure. */
static u32 save_info_text_block_to_sram(void) {
    call_CopyBytes_saveInfoTextBlockToSram(EXE6_InfoText_timestamp, eInfoTextSavedTimestamp, INFO_TEXT_TIMESTAMP_SIZE);

    /* The original zeroes the checksum word, then stores the computed sum. */
    eInfoTextSaveChecksum = 0;
    eInfoTextSaveChecksum = info_text_block_checksum();

    for (u32 attempt = 0; attempt < INFO_TEXT_SAVE_ATTEMPTS; attempt++) {
        call_libSave_CopyToGamePak_saveInfoTextBlockToSram(byte_2006710, G(u8, INFO_TEXT_GAMEPAK_ADDR),
                                                           INFO_TEXT_BLOCK_SIZE);

        /* Nonzero mismatch means the Game Pak copy did not verify; retry. */
        u32 mismatch = call_save_runCompareRoutineFromStack_814D9C4_saveInfoTextBlockToSram(
                           A_byte_2006710, INFO_TEXT_GAMEPAK_ADDR, INFO_TEXT_BLOCK_SIZE, attempt)
                           .r0;

        if (mismatch == 0) {
            call_SetEventFlagFromImmediate_saveInfoTextBlockToSram(EVENT_172E_ARG0, EVENT_172E_ARG1);
            return 0;
        }
    }

    call_ClearEventFlagFromImmediate_saveInfoTextBlockToSram(EVENT_172E_ARG0, EVENT_172E_ARG1);
    return 1;
}

/* saveInfoTextBlockToSram (0803F918): the result goes in r0. The original saves r1-r7 on
 * entry and pops them on return, so the guest registers the callees clobber are restored. */
Next saveInfoTextBlockToSram(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = save_info_text_block_to_sram();
    R1 = saved_r1, R2 = saved_r2, R3 = saved_r3, R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── save_verifyInfoTextBlock_803F976 ── */
DispatchResult_sub_814D8F0 dispatch_with_copied_code(u32 r0, u32 r1, u32 r2, u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                                     u32 saved_lr);

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803F976(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803F976(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Event flag set when the info-text save verifies (movflag EVENT_172E). */
#define EVENT_172E_ARG0_sub_803F976 0x17
#define EVENT_172E_ARG1_sub_803F976 0x2E

/* Number of timestamp bytes compared, and size of the save block. */
#define INFO_TEXT_TIMESTAMP_LEN 0x14
#define INFO_TEXT_SAVE_LEN      0x28

/* Where the info-text save block lives in SRAM. */
#define INFO_TEXT_SAVE_SRAM_ADDR 0xE007E00

/* Code address following the SRAM read call, handed to the reader as its return address. */
#define SRAM_READ_RETURN_ADDR 0x803F985

/* True when the saved timestamp matches the one in ROM. */
static bool info_text_timestamp_matches(void) {
    for (u32 i = 0; i < INFO_TEXT_TIMESTAMP_LEN; i++) {
        if (EXE6_InfoText_timestamp[i] != eInfoTextSavedTimestamp[i]) {
            return false;
        }
    }
    return true;
}

/* Reload the info-text save block from SRAM, then check it against the timestamp
 * and the stored checksum. Sets or clears EVENT_172E to match the result.
 * Returns 0 if the save is valid, 1 otherwise. */
static u32 verify_info_text_save(u32 saved_second, u32 saved_third) {
    /* The first preserved value is only handed back by the reader, and not used here. */
    dispatch_with_copied_code(INFO_TEXT_SAVE_SRAM_ADDR, A_byte_2006710, INFO_TEXT_SAVE_LEN, 0, saved_second,
                              saved_third, SRAM_READ_RETURN_ADDR);

    if (!info_text_timestamp_matches()) {
        call_ClearEventFlagFromImmediate_sub_803F976(EVENT_172E_ARG0_sub_803F976, EVENT_172E_ARG1_sub_803F976);
        return 1;
    }

    /* Take the stored checksum, then reset it to zero. */
    u32 stored_checksum = eInfoTextSaveChecksum;
    eInfoTextSaveChecksum = 0;

    /* Sum the save block bytes. */
    u32 checksum = 0;
    for (u32 i = 0; i < INFO_TEXT_SAVE_LEN; i++) {
        checksum += byte_2006710[i];
    }

    if (checksum == stored_checksum) {
        call_SetEventFlagFromImmediate_sub_803F976(EVENT_172E_ARG0_sub_803F976, EVENT_172E_ARG1_sub_803F976);
        return 0;
    }
    call_ClearEventFlagFromImmediate_sub_803F976(EVENT_172E_ARG0_sub_803F976, EVENT_172E_ARG1_sub_803F976);
    return 1;
}

/* save_verifyInfoTextBlock_803F976: verify the info-text save; the result is 0 if valid, 1 if not.
 * The helper calls may clobber registers the original preserves, so the entry
 * values are written back before returning. */
Next save_verifyInfoTextBlock_803F976(void) {
    u32 entry_r1 = R1, entry_r2 = R2, entry_r3 = R3, entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = verify_info_text_save(R5, R6);
    R1 = entry_r1, R2 = entry_r2, R3 = entry_r3, R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── save_writeInfoTextBlock_803F9E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_sub_803F9E4(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak_sub_803F9E4(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

typedef struct {
    u32 r0, r5, r6, r8, r9, r10, r11, r12;
} call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4
call_save_runCompareRoutineFromStack_814D9C4_sub_803F9E4(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11,
                                                         u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4){R0, R5, R6, R8, R9, R10, R11, R12};
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803F9E4(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803F9E4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Constants of the save routine */
#define SAVE_TIMESTAMP_SIZE        0x14       /* bytes of EXE6 info text copied to byte_2006750 */
#define SAVE_INFO_SIZE_sub_803F9E4 0x78       /* bytes of the save info block, also the checksum span */
#define SAVE_SRAM_DEST             0x0E007E80 /* SRAM address the info block is written to */
#define SAVE_VERIFY_TRIES          3
/* EVENT_1737 is passed to the flag helpers as two immediates (r0 = 0x17, r1 = 0x37) */
#define EVENT_1737_R0 0x17
#define EVENT_1737_R1 0x37

/* Results of save_info_and_verify: the verdict in result, and the guest registers
 * the adapter writes back (r1, r2, r3, r7 are returned unchanged, as the original pops them). */

/* Sums the save info block into the word at dword_2006744.
 * That word lies inside the summed block, so it is zeroed first and its bytes count as 0. */
static void store_info_checksum(void) {
    u32 sum = 0;
    u32 i;

    dword_2006744 = 0;
    for (i = SAVE_INFO_SIZE_sub_803F9E4; i > 0; i--) {
        sum += LD8(A_dword_2006740 + i - 1);
    }
    dword_2006744 = sum;
}

/* Writes the info block to SRAM and reads it back to compare, up to three times.
 * Sets EVENT_1737 to match the result. The verdict is 1 if all attempts verified, else 0.
 * r8, r9, r11 and r12 are carried from one compare call to the next, as the original does. */
struct SaveVerifyResult save_info_and_verify(u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    struct SaveVerifyResult out;
    bool all_verified = true;
    u32 attempt;

    call_CopyBytes_sub_803F9E4(G(u8, A_EXE6_InfoText_timestamp), G(u8, A_byte_2006750), SAVE_TIMESTAMP_SIZE);
    store_info_checksum();

    for (attempt = 0; attempt < SAVE_VERIFY_TRIES; attempt++) {
        call_libSave_CopyToGamePak_sub_803F9E4(&dword_2006740.unk_00_u8[0], G(u8, SAVE_SRAM_DEST),
                                               SAVE_INFO_SIZE_sub_803F9E4);

        call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4 cmp =
            call_save_runCompareRoutineFromStack_814D9C4_sub_803F9E4(
                A_dword_2006740, SAVE_SRAM_DEST, SAVE_INFO_SIZE_sub_803F9E4, attempt, r8, r9, r11, r12);
        r8 = cmp.r8;
        r9 = cmp.r9;
        r11 = cmp.r11;
        r12 = cmp.r12;

        if (cmp.r0 == 0) {
            all_verified = false;
            break;
        }
    }

    if (all_verified) {
        /* Every attempt verified: clear the flag */
        call_ClearEventFlagFromImmediate_sub_803F9E4(EVENT_1737_R0, EVENT_1737_R1);
    } else {
        /* Verification failed: set the flag */
        call_SetEventFlagFromImmediate_sub_803F9E4(EVENT_1737_R0, EVENT_1737_R1);
    }

    out.result = 0;
    if (all_verified) {
        out.result = 1;
    }
    out.r1 = r1;
    out.r2 = r2;
    out.r3 = r3;
    out.r7 = r7;
    out.r8 = r8;
    out.r9 = r9;
    out.r11 = r11;
    out.r12 = r12;
    return out;
}

/* save_writeInfoTextBlock_803F9E4: copies the info text, checksums it, and saves and verifies it. Returns 1 or 0 in r0. */
Next save_writeInfoTextBlock_803F9E4(void) {
    struct SaveVerifyResult out = save_info_and_verify(R1, R2, R3, R7, R8, R9, R11, R12);
    R0 = out.result, R1 = out.r1, R2 = out.r2, R3 = out.r3, R7 = out.r7;
    R8 = out.r8, R9 = out.r9, R11 = out.r11, R12 = out.r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── save_validateInfoBlockFromSram_803FA42 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803FA42(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803FA42(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void init_state_block(void);
/* generated wrapper: initStateBlock_803C352 calls its typed function init_state_block directly (C values, no guest registers) */
static inline void call_initStateBlock_803C352(void) {
    init_state_block();
}

DispatchResult_sub_814D8F0 dispatch_with_copied_code(u32 r0, u32 r1, u32 r2, u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                                     u32 saved_lr);

#define SRAM_SAVE_INFO      0x0E007E80 /* SRAM source of the save info block */
#define SAVE_INFO_SIZE      0x78
#define SAVE_INFO_CHECKSUM  dword_2006744 /* checksum word inside the RAM copy */
#define SAVE_INFO_TIMESTAMP byte_2006750  /* timestamp inside the RAM copy */
#define TIMESTAMP_LENGTH    0x14

/* Event flag 0x1737 (save info is valid), as the two bytes the flag functions take. */
enum { SAVE_INFO_VALID_FLAG_HIGH = 0x17, SAVE_INFO_VALID_FLAG_LOW = 0x37 };

/* True if the loaded block carries this game's InfoText timestamp. */
static bool save_info_timestamp_matches(void) {
    for (u32 i = 0; i < TIMESTAMP_LENGTH; i++) {
        if (EXE6_InfoText_timestamp[i] != SAVE_INFO_TIMESTAMP[i]) {
            return false;
        }
    }
    return true;
}

/* True if the byte sum of the loaded block equals its stored checksum.
 * The checksum word is zeroed first (and left zeroed), so it is not part of the sum. */
static bool save_info_checksum_matches(void) {
    u32 expected = SAVE_INFO_CHECKSUM;
    SAVE_INFO_CHECKSUM = 0;

    u32 sum = 0;
    for (s32 i = SAVE_INFO_SIZE - 1; i >= 0; i--) {
        sum += dword_2006740.unk_00_u8[i];
    }
    return sum == expected;
}

/* Read the save info block from SRAM and validate it, recording the result in
 * event flag 0x1737. Returns 0 if valid; otherwise resets the state block and returns 1.
 * The caller's values are only handed through to the SRAM read. */
u32 load_and_check_save_info(u32 kept_second, u32 kept_third, u32 caller_return) {
    /* The copy routine only saves and restores its first kept value, so none is needed here. */
    dispatch_with_copied_code(SRAM_SAVE_INFO, A_dword_2006740, SAVE_INFO_SIZE, 0, kept_second, kept_third,
                              caller_return);

    if (save_info_timestamp_matches() && save_info_checksum_matches()) {
        call_SetEventFlagFromImmediate_sub_803FA42(SAVE_INFO_VALID_FLAG_HIGH, SAVE_INFO_VALID_FLAG_LOW);
        return 0;
    }

    call_ClearEventFlagFromImmediate_sub_803FA42(SAVE_INFO_VALID_FLAG_HIGH, SAVE_INFO_VALID_FLAG_LOW);
    call_initStateBlock_803C352();
    return 1;
}

Next save_validateInfoBlockFromSram_803FA42(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_and_check_save_info(R5, R6, LR);
    R1 = saved_r1, R2 = saved_r2, R3 = saved_r3;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── save_BackupToGamePakWithRetry_803FAB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r7;
} call_rng_FillSeedBuffer_803FAEE_result;
/* register form: generated wrapper: rng_FillSeedBuffer_803FAEE has no typed C interface yet */
static inline call_rng_FillSeedBuffer_803FAEE_result call_rng_FillSeedBuffer_803FAEE(void) {
    GUEST_CALL(rng_FillSeedBuffer_803FAEE);
    return (call_rng_FillSeedBuffer_803FAEE_result){R7};
}

u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak_save_BackupToGamePakWithRetry_803FAB4(u32 src, u32 dst, u32 count) {
    copy_to_gamepak((u8 *)(uintptr_t)src, (u8 *)(uintptr_t)dst, count);
}

typedef struct {
    u32 r0, r5, r8, r9, r10, r11, r12;
} call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4
call_save_runCompareRoutineFromStack_814D9C4_save_BackupToGamePakWithRetry_803FAB4(u32 r0, u32 r1, u32 r2, u32 r7,
                                                                                   u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4){R0,  R5,  R8, R9,
                                                                                                       R10, R11, R12};
}

#define SAVE_BACKUP_GAMEPAK_ADDR 0xE007F80
#define SAVE_BACKUP_SIZE         0x80
#define SAVE_BACKUP_ATTEMPTS     3

/* Back up the save work buffer to the game pak and verify it, three times over.
 * Every attempt runs, even after an earlier one has verified.
 * Returns 1 if at least one attempt verified, 0 if all of them failed.
 * r8, r9, r11 and r12 are passed through the verify routine from one attempt to the next. */
u32 backup_save_to_gamepak(u32 r8, u32 r9, u32 r11, u32 r12) {
    s32 failures = 0;

    for (s32 attempt = 0; attempt < SAVE_BACKUP_ATTEMPTS; attempt++) {
        /* Refill the RNG seed buffer before each attempt. */
        call_rng_FillSeedBuffer_803FAEE();

        call_libSave_CopyToGamePak_save_BackupToGamePakWithRetry_803FAB4(A_eSaveWorkBuffer, SAVE_BACKUP_GAMEPAK_ADDR,
                                                                         SAVE_BACKUP_SIZE);

        call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4 verify =
            call_save_runCompareRoutineFromStack_814D9C4_save_BackupToGamePakWithRetry_803FAB4(
                A_eSaveWorkBuffer, SAVE_BACKUP_GAMEPAK_ADDR, SAVE_BACKUP_SIZE, attempt, r8, r9, r11, r12);

        if (verify.r0 == 0) {
            failures++;
        }

        r8 = verify.r8;
        r9 = verify.r9;
        r11 = verify.r11;
        r12 = verify.r12;
    }

    return failures < SAVE_BACKUP_ATTEMPTS ? 1 : 0;
}

/* save_BackupToGamePakWithRetry_803FAB4() -> r0 = success, nz set from it.
 * r4, r5 and r7 are written by the callees, so they are restored for the caller. */
Next save_BackupToGamePakWithRetry_803FAB4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    R0 = backup_save_to_gamepak(R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rng_FillSeedBuffer_803FAEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

#define SEED_BUFFER_SIZE 0x80

/* Fill the first 0x80 bytes of the save work buffer with random words.
 * The caller's value is handed back unchanged: the original saves and restores it,
 * while GetRNG also reports that value as one of its results. */
u32 fill_seed_buffer(u32 caller_value) {
    for (s32 offset = 0; offset < SEED_BUFFER_SIZE; offset += sizeof(u32)) {
        u32 random = call_GetRNG();
        eSaveWorkBuffer[offset / sizeof(*eSaveWorkBuffer)] = random;
    }
    return caller_value;
}

/* rng_FillSeedBuffer_803FAEE() -> r7 (unchanged) */
Next rng_FillSeedBuffer_803FAEE(void) {
    R7 = fill_seed_buffer(R7);
    RETURN_TO_CALLER();
}

/* ── save_CommitWorkBufferToGamePak_803FB04 ── */
/* Size of the save work buffer, and the Game Pak save area it is copied to. */
#define SAVE_WORK_BUFFER_BYTES 0x80
#define GAMEPAK_SAVE_AREA_ADDR 0x0E007F80

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

/* Stores the caller's value in the first word of the save work buffer, then
 * copies the whole buffer to the Game Pak save area. */
void commit_work_buffer_to_game_pak(u32 value, u8 *save_area) {
    eSaveWorkBuffer[0] = value;
    call_libSave_CopyToGamePak((u8 *)eSaveWorkBuffer, save_area, SAVE_WORK_BUFFER_BYTES);
}

/* Supplies the fixed Game Pak save area as the destination. The original leaves
 * the argument registers as they were on entry. */
Next save_CommitWorkBufferToGamePak_803FB04(void) {
    u32 value = R0, arg1 = R1, arg2 = R2, arg3 = R3;
    commit_work_buffer_to_game_pak(value, G(u8, GAMEPAK_SAVE_AREA_ADDR));
    R0 = value;
    R1 = arg1;
    R2 = arg2;
    R3 = arg3;
    RETURN_TO_CALLER();
}
