/*
 * battle/link_battle_stats.c
 * Copies the battle state, navi stats and hand for restart and link battles, and restores the results.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_initBattleStateBuffer_800B144 ── */
u32 get_battle_effects_GetBattleEffects(void);
u32 get_battle_mode(void);
CurPETNaviInfo read_cur_pet_navi(void);
u32 navi_stats_addr_for_cur_pet_navi(u32 cur_pet_navi);
NaviStatsAddrResult navi_stats_addr_of(u32 index);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
void init_wireless_navi_stats(NaviStats *stats);
void init_navi_stats(NaviStats *stats);
void init_navi_struct(NaviStats *base);
void init_chip_select_state(ChipSelectState *state);
u32 is_battle_flag_0x40_set(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
RollResult roll_table_entry(u32 index);
u32 stub_always_returns_false(void);
u32 navi_stat_delta(void);
BugfragsCheck get_protected_bugfrags(u32 arg1);
void set_struct_byte_and_flag(u8 value);

enum {
    EFFECT_LINK_SIDES = 0x8,
    EFFECT_BACKUP_STATS = 0x200000, /* fight with the saved copy of the navi's stats */

    MODE_WIRELESS = 1,
    MODE_DEFAULT_STATS_2 = 2,
    MODE_DEFAULT_STATS_3 = 3,
    MODE_DEFAULT_STATS_4 = 4,
    MODE_DEFAULT_STATS_OWN_HP_5 = 5,
    MODE_FIXED_NAVI = 7,
    MODE_DEFAULT_STATS_OWN_HP_8 = 8,
    MODE_CHIP_SELECT = 9,

    EMPTY_TIME = 0x474,
    LINK_BEAST_OUT_TURNS = 3,
    HIDDEN_NAVI_VALUE = 12,
    FLAG_163_HIGH = 0x01,
    FLAG_163_LOW = 0x63,
    NO_STAT_DELTA = 0xFF,
    SENT_EVENT_FLAGS = 0x3C4, /* the first of the event flag bytes that go along */
    BUGFRAGS_LIMIT_ARGUMENT = 0xC0,
    BATTLE_RECORD_MARKER = 0x12345678,
    BATTLE_RECORD_READY = 0x3E
};

/* Tests event flag 163. */
static bool event_163_is_set(void) {
    EventFlagByte flag = story_flag_test_from_immediate(FLAG_163_HIGH, FLAG_163_LOW);
    return (flag.value & flag.mask) != 0;
}

/* Default stats, but with the HP of MegaMan's own ones. */
static void init_navi_stats_with_own_hp(NaviStats *stats) {
    init_navi_stats(stats);
    const NaviStats *own = (const NaviStats *)(uintptr_t)navi_stats_addr_for_cur_pet_navi(0);
    stats->MaxBaseHP = own->MaxBaseHP;
    stats->CurHP = own->MaxHP;
    stats->MaxHP = own->MaxHP;
}

/* The stats of the navi in the PET, with what link battles and an unnamed story state change in them. */
static void copy_current_navi_stats(NaviStats *stats) {
    copy_words_CopyWords(navi_stats_addr_for_cur_pet_navi(read_cur_pet_navi().navi), (uintptr_t)stats, sizeof(*stats));

    if (get_battle_effects_GetBattleEffects() & EFFECT_LINK_SIDES) {
        stats->BeastOutCounter = LINK_BEAST_OUT_TURNS;
    }
    if (is_battle_flag_0x40_set() && !event_163_is_set() && read_cur_pet_navi().navi == 0) {
        stats->Unk_17 = HIDDEN_NAVI_VALUE;
    }
}

/* Fill the record of the own side for the coming battle: the seed, the settings, the navi's stats, the best times and
 * some of the event flags. A link battle sends it to the other side. */
void init_battle_state_battle_initBattleStateBuffer_800B144(void) {
    BattleSideRecord *record = (BattleSideRecord *)&dword_203CBE0;
    NaviStats *stats = &record->Stats;

    record->Seed = ePrimaryRngSeed;
    record->Settings = eToolkit.BattleStatePtr->BattleSettings;

    if (get_battle_effects_GetBattleEffects() & EFFECT_BACKUP_STATS) {
        copy_words_CopyWords((uintptr_t)navi_stats_addr_of(0).addr, (uintptr_t)stats, sizeof(*stats));
        for (u32 i = 0; i < RECORD_TIMES; i++) {
            record->Times[i] = EMPTY_TIME;
        }
        for (u32 i = 0; i < RECORD_TIMES; i++) {
            record->BestTimes[i] = EMPTY_TIME;
        }
    } else {
        switch (get_battle_mode()) {
        case MODE_WIRELESS:
            init_wireless_navi_stats(stats);
            break;
        case MODE_DEFAULT_STATS_2:
        case MODE_DEFAULT_STATS_3:
        case MODE_DEFAULT_STATS_4:
            init_navi_stats(stats);
            break;
        case MODE_DEFAULT_STATS_OWN_HP_5:
        case MODE_DEFAULT_STATS_OWN_HP_8:
            init_navi_stats_with_own_hp(stats);
            break;
        case MODE_FIXED_NAVI:
            init_navi_struct(stats);
            break;
        case MODE_CHIP_SELECT:
            init_chip_select_state((ChipSelectState *)stats);
            break;
        default:
            copy_current_navi_stats(stats);
            break;
        }
        copy_words_CopyWords(A_unk_20018C0, (uintptr_t)record->Times, sizeof(record->Times));
        copy_words_CopyWords(A_battleBestTimes, (uintptr_t)record->BestTimes, sizeof(record->BestTimes));
    }

    for (u32 i = 0; i < RECORD_ROLLS; i++) {
        RollResult roll = roll_table_entry(1);
        record->Rolls[i].Element = roll.element;
        record->Rolls[i].Bias = roll.bias;
    }

    copy_bytes_backward(eToolkit.EventFlagsPtr + SENT_EVENT_FLAGS, record->EventFlags, sizeof(record->EventFlags));
    record->Unk_F4 = stub_always_returns_false();
    record->StatDelta = event_163_is_set() ? navi_stat_delta() : NO_STAT_DELTA;
    record->Bugfrags = get_protected_bugfrags(BUGFRAGS_LIMIT_ARGUMENT).bugfrags;
    record->Marker = BATTLE_RECORD_MARKER;
    set_struct_byte_and_flag(BATTLE_RECORD_READY);
}

/* battle_initBattleStateBuffer_800B144() */
Next battle_initBattleStateBuffer_800B144(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_battle_state_battle_initBattleStateBuffer_800B144();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_copyStructsIncludingBattleStats_800b2d8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_copyStructsIncludingBattleStats_800b2d8(void) {
    return get_battle_effects_GetBattleEffects();
}

void nand_byte_array40(u8 *src_a, u8 *src_b, u8 *dst);

enum {
    BATTLE_EFFECT_COPY_SECONDARY_STATS = 8, /* battle-effect bit 3 */
    NAVI_AUX_DATA_SIZE = 0x28,              /* bytes in each auxiliary data array */
};

/* Write one side's word into a two-entry (one word per side) battle-result table. */
static void store_side_word(u32 *table, u32 side, u32 value) {
    table[side] = value;
}

/* Copy the working navi-stats buffer into all four battle slots (and the
 * secondary buffer too when battle-effect bit 3 is set), then transfer the
 * auxiliary battle data: RNG seed, 40-byte arrays, counter and result pairs. */
void copy_battle_structs(void) {
    /* Copy working stats into the four active navi slots */
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats0, sizeof(NaviStats));
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats203CB10, sizeof(NaviStats));
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats2034A60, sizeof(NaviStats));
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats203C9E4, sizeof(NaviStats));

    /* If battle-effect bit 3 is set, also propagate the secondary stats buffer */
    if (call_GetBattleEffects_battle_copyStructsIncludingBattleStats_800b2d8() & BATTLE_EFFECT_COPY_SECONDARY_STATS) {
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats1, sizeof(NaviStats));
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats203CB74, sizeof(NaviStats));
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats2034AC4, sizeof(NaviStats));
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats203C980, sizeof(NaviStats));
    }

    /* Snapshot the RNG seed from the working copy */
    ePrimaryRngSeed = byte_203F4A4;

    /* Copy four auxiliary data arrays */
    call_CopyWords(A_sBattleNaviAuxData, A_byte_203EB00, NAVI_AUX_DATA_SIZE);
    call_CopyWords(A_byte_203F610, A_byte_203EB28, NAVI_AUX_DATA_SIZE);
    call_CopyWords(A_byte_203F538, A_unk_2036790, NAVI_AUX_DATA_SIZE);
    call_CopyWords(A_byte_203F638, A_unk_20367B8, NAVI_AUX_DATA_SIZE);

    /* Copy a single dword counter */
    byte_203CA50 = dword_203F568;

    /* NAND the 40-byte battle-availability arrays: two sources into one destination */
    nand_byte_array40(byte_203F56C, byte_203F66C, unk_2036750);

    /* Write each side's word into the three battle-result tables */
    store_side_word(dword_203CDF0, 0, byte_203F594);
    store_side_word(dword_203CDF0, 1, byte_203F694);
    store_side_word(dword_203CFA0, 0, dword_203F560);
    store_side_word(dword_203CFA0, 1, dword_203F660);
    store_side_word(battleAllianceLists, 0, dword_203F564);
    store_side_word(battleAllianceLists, 1, byte_203F664);
}

/* battle_copyStructsIncludingBattleStats_800b2d8() */
Next battle_copyStructsIncludingBattleStats_800b2d8(void) {
    copy_battle_structs();
    RETURN_TO_CALLER();
}

/* ── battle_backupStateForRestart_800B3A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_battle_backupStateForRestart_800B3A2(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsAddr(u32 navi_index) {
    return (u32)(uintptr_t)navi_stats_addr(navi_index).entry_address;
}

void set_struct_byte_and_flag(u8 value);
/* generated wrapper: battle_requestSetBattleMode_80200A4 calls its typed function set_struct_byte_and_flag directly (C values, no guest registers) */
static inline void call_battle_requestSetBattleMode_80200A4(u32 value) {
    set_struct_byte_and_flag((u8)value);
}

enum {
    WORK_AREA_BACKUP_SIZE = 0x50,       /* bytes of the first working area that are saved */
    NAVI_STATS_BACKUP_SIZE = 0x64,      /* bytes of the player's NaVi stats entry */
    TRAILER_BACKUP_SIZE = 0x10,         /* bytes of the trailing block */
    RESTART_BACKUP_MARKER = 0x56789123, /* stamps the backup as valid */
    RESTART_BATTLE_MODE = 0x32          /* battle mode requested once the backup is made */
};

/* Backs up the battle state so it can be restored on restart, then requests the restart battle mode. */
void backup_battle_state_for_restart(void) {
    /* Copy the snapshot of the first working area. */
    call_CopyWords_battle_backupStateForRestart_800B3A2(A_byte_20366C0, A_dword_203CBE4, WORK_AREA_BACKUP_SIZE);

    /* Write the restart marker word. */
    dword_203CBE0.BufferMarker = RESTART_BACKUP_MARKER;

    /* Look up the NaVi stats block for the player's side of the battle. */
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 alliance = battle_state->PlayerSide;
    u32 navi_stats = call_GetBattleNaviStatsAddr(alliance);

    /* Copy the NaVi stats block into the backup area. */
    call_CopyWords_battle_backupStateForRestart_800B3A2(navi_stats, A_byte_203CC34, NAVI_STATS_BACKUP_SIZE);

    /* Copy the trailer block. */
    call_CopyWords_battle_backupStateForRestart_800B3A2(A_byte_203CED0, A_byte_203CC98, TRAILER_BACKUP_SIZE);

    /* Ask the battle system to switch modes. */
    call_battle_requestSetBattleMode_80200A4(RESTART_BATTLE_MODE);
}

/* battle_backupStateForRestart_800B3A2 (r10 = toolkit) -> no results */
Next battle_backupStateForRestart_800B3A2(void) {
    backup_battle_state_for_restart();
    RETURN_TO_CALLER();
}

/* ── transferBattleHandNaviStats_800B3D8 ── */
/* Effect flag bit checked in GetBattleEffects to decide if the secondary
 * (AI) hand/navi stats buffers are used in place of the primary ones. */
#define BATTLE_EFFECT_FLAG_8 0x8

/* Size of a battle hand/navi stats record copied by CopyWords (in bytes). */
#define HAND_NAVI_RECORD_SIZE 0x50
/* Size of a battle navi stats record copied by CopyWords (in bytes). */
#define BATTLE_NAVI_STATS_SIZE 0x64

/* First byte of a hand/navi record that has nothing to transfer. */
enum { SLOT_EMPTY = 0xFF };

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_get_battle_effects_transferBattleHandNaviStats_800B3D8(void) {
    return get_battle_effects_GetBattleEffects();
}

/* When the record's marker byte is not SLOT_EMPTY, copy HAND_NAVI_RECORD_SIZE bytes
 * of the record into the corresponding destination buffer. */
static void copy_slot_if_active(const u8 *marker, u32 src_addr, u32 dst_addr) {
    if (*marker != SLOT_EMPTY) {
        copy_words_CopyWords(src_addr, dst_addr, HAND_NAVI_RECORD_SIZE);
    }
}

/* Transfer the battle hand/navi stats: the primary pairs are always copied
 * (subject to per-slot activity), and the AI-flagged pairs additionally
 * when the AI battle-effect flag is set in GetBattleEffects. */
void transfer_battle_hand_navi_stats(void) {
    /* Primary hand/navi stats: copy only if the slot's marker byte is not empty. */
    copy_slot_if_active((const u8 *)&byte_203F4A4, A_byte_203F4A4, A_byte_20349C0);

    /* AI battle-effect flag => copy the secondary hand/navi stats if active. */
    if (call_get_battle_effects_transferBattleHandNaviStats_800B3D8() & BATTLE_EFFECT_FLAG_8) {
        copy_slot_if_active(eBattleLinkPacketEnemy, A_eBattleLinkPacketEnemy, A_byte_2034A10);
    }

    /* Primary battle navi stats block (always copied). */
    copy_words_CopyWords(A_byte_203F4F4, A_eBattleNaviStats0, BATTLE_NAVI_STATS_SIZE);

    /* AI battle-effect flag => copy the secondary battle navi stats block. */
    if (call_get_battle_effects_transferBattleHandNaviStats_800B3D8() & BATTLE_EFFECT_FLAG_8) {
        copy_words_CopyWords(A_byte_203F5F4, A_eBattleNaviStats1, BATTLE_NAVI_STATS_SIZE);
    }
}

Next transferBattleHandNaviStats_800B3D8(void) {
    u32 saved_r3 = R3, saved_r4 = R4;
    transfer_battle_hand_navi_stats();
    R3 = saved_r3;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_800B428 ── */
u32 busting_update(Rec_busting_update_base *base);
void set_struct_byte_and_flag(u8 value);

/* Sentinel stored to dword_203CBE0 before the battle mode change is requested. */
#define BATTLE_MODE_SENTINEL 0x1F2F3F4Fu
/* Battle mode requested at the end of setup. */
#define BATTLE_MODE_REQUEST 4u

/* Fills the battle result record, stamps the sentinel next to it, then requests
 * battle mode 4. Returns the number of rewards. */
u32 prepare_and_request_battle_mode(Rec_busting_update_base *result_record) {
    u32 filled = busting_update(result_record);
    dword_203CBE0.BufferMarker = BATTLE_MODE_SENTINEL;
    set_struct_byte_and_flag(BATTLE_MODE_REQUEST);
    return filled;
}

/* sub_800B428: takes no arguments. Leaves what the two calls leave: the record's
 * reward count, and the outputs of the battle mode request. */
Next sub_800B428(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_lr = LR;
    u32 filled = prepare_and_request_battle_mode(G(Rec_busting_update_base, A_dword_203CBE4));
    R1 = 1, R3 = A_eStruct203F7D8;
    R2 = filled;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_restoreLinkResultRecords_800B444 ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
EffectSlotSync sync_effect_slot(u32 leftover_a, u32 leftover_b, u32 *source_address, u32 *dest_address, bool carry_in,
                                bool overflow_in);

/* Size of one link result record in bytes; CopyWords takes a byte count. */
enum { LINK_RECORD_BYTES = 12 };

/* Restores both battle result records from the received link payloads, then
 * syncs the effect slot between the two buffers. class_count and the
 * two addresses come back unchanged when the sync has nothing to do. */
EffectSlotSync restore_records_and_sync_slot(u32 class_count, u32 *source_address, u32 *dest_address,
                                             bool overflow_in) {
    copy_words_CopyWords(A_byte_203F4A4, A_unk_2035260, LINK_RECORD_BYTES);
    CopyWordsFlags enemy_copy = copy_words_CopyWords(A_eBattleLinkPacketEnemy, A_unk_203526C, LINK_RECORD_BYTES);
    return sync_effect_slot(LINK_RECORD_BYTES, class_count, source_address, dest_address, enemy_copy.carry,
                            overflow_in);
}

/* Restores the link result records and syncs the effect slot, for callers that
 * use none of the sync's results. */
void copy_link_packets_and_sync_effects(void) {
    u32 source_address = 0;
    u32 dest_address = 0;
    restore_records_and_sync_slot(0, &source_address, &dest_address, false);
}

/* battle_restoreLinkResultRecords_800B444(lr = return address) -> the sync call's registers and flags */
Next battle_restoreLinkResultRecords_800B444(void) {
    EffectSlotSync res = restore_records_and_sync_slot(R3, &R6, &R7, OVERFLOW_FLAG());
    R2 = res.picker.r2;
    R3 = res.picker.r3;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_resetLinkSyncFlags_800B460 ── */
/* Clear the two link-sync words: the transfer buffer head and dword_203F5A0. */
void battle_resetLinkSyncFlags(void) {
    battleLinkTransferBuffer = 0; /* Link transfer buffer head */
    dword_203F5A0 = 0;            /* Link sync word */
}

/* battle_resetLinkSyncFlags_800B460(lr) -> no registers */
Next battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
    RETURN_TO_CALLER();
}

/* ── battle_doBothTrackedIdsMatch_800B46C ── */
/* Tracked-ID check: the link transfer buffer and dword_203F5A0 both hold `id`. */

TrackedIdMatch match_tracked_ids(u32 id) {
    TrackedIdMatch m;
    m.link_id = battleLinkTransferBuffer;
    m.tracked_id = dword_203F5A0;
    m.matched = FALSE;

    if (m.link_id != id) {
        m.cmp_lhs = m.link_id;
        return m;
    }
    m.cmp_lhs = m.tracked_id;
    if (m.tracked_id != id) {
        return m;
    }

    m.matched = TRUE;
    return m;
}

/* battle_doBothTrackedIdsMatch_800B46C(id) -> TRUE/FALSE, link id, tracked id, id, V from the last compare */
Next battle_doBothTrackedIdsMatch_800B46C(void) {
    u32 id = R0;
    TrackedIdMatch m = match_tracked_ids(id);
    R0 = m.matched;
    R2 = m.tracked_id;
    R3 = id;
    RETURN_TO_CALLER();
}

/* ── battle_sendLinkPacketF1RequestMode10 ── */
/*
 * battle_sendLinkPacketF1RequestMode10: Queues an outgoing battle link packet tagged 0xF1F1F1F1 carrying 60
 * bytes from byte_203F6D0, then requests battle mode 0x10.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B484-0800B49E
 * THUMB, bn6f asm00_1.s:19588). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_sendLinkPacketF1RequestMode10_typed) */
static Next L_battle_sendLinkPacketF1RequestMode10(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0800B484: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0800B486: ldr r0, dword_800B668 // =0xf1f1f1f1 */
    r0 = 0xF1F1F1F1;
    /* 0800B488: ldr r1, off_800B66C // =dword_203CBE0 */
    r1 = A_dword_203CBE0;
    /* 0800B48A: str r0, [r1] */
    ST32(r1, r0);
    /* 0800B48C: ldr r0, off_800B670 // =byte_203F6D0 */
    r0 = A_byte_203F6D0;
    /* 0800B48E: ldr r1, off_800B674 // =dword_203CBE4 */
    r1 = A_dword_203CBE4;
    /* 0800B490: mov r2, #0x3c */
    r2 = 0x3C;
    /* 0800B492: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x800B496 | 1u;
        CALL_LEAF(CopyWords, 0x800B496);
        SYNC_CHECK(0x800B496, R4);
        lr = LR;
        RET_ASSERT(0x800B496);
    }
    /* 0800B496: mov r0, #0x10 */
    r0 = 0x10;
    /* 0800B498: bl battle_requestSetBattleMode_80200A4 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4) LR = (u32)0x800B49C | 1u;
        CALL_LEAF(battle_requestSetBattleMode_80200A4, 0x800B49C);
        SYNC_CHECK(0x800B49C, R2, R4);
        lr = LR;
        RET_ASSERT(0x800B49C);
    }
    /* 0800B49C: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_sendLinkPacketF1RequestMode10_typed(void) {
    u32 return_address = LR;
    run(L_battle_sendLinkPacketF1RequestMode10);
    LR = return_address;
}

/*
 * battle_sendLinkPacketF1RequestMode10() -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_sendLinkPacketF1RequestMode10(void) {
    battle_sendLinkPacketF1RequestMode10_typed();
    return DONE;
}

/* ── battle_initLoopbackLinkPackets ── */
/*
 * battle_initLoopbackLinkPackets: (Re)builds the two loopback battle link packets the game exchanges with
 * itself in solo battles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B49E-0800B4B2
 * THUMB, bn6f asm00_1.s:19606). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initLoopbackLinkPackets_typed) */
static Next L_battle_initLoopbackLinkPackets(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, r7 = R7, lr = LR;
    /* 0800B49E: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0800B4A0: mov r0, #0 */
    r0 = 0;
    /* 0800B4A2: ldr r1, off_800B678 // =byte_203F4A4 */
    r1 = A_byte_203F4A4;
    /* 0800B4A4: bl battle_copyIntoRecordByIndex_802E45E */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R6, R7) LR = (u32)0x800B4A8 | 1u;
        CALL_LEAF(battle_copyIntoRecordByIndex_802E45E, 0x800B4A8);
        SYNC_CHECK(0x800B4A8, R6, R7);
        lr = LR;
        RET_ASSERT(0x800B4A8);
    }
    /* 0800B4A8: mov r0, #1 */
    r0 = 1;
    /* 0800B4AA: ldr r1, off_800B67C // =eBattleLinkPacketEnemy */
    r1 = A_eBattleLinkPacketEnemy;
    /* 0800B4AC: bl battle_copyIntoRecordByIndex_802E45E */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R6, R7) LR = (u32)0x800B4B0 | 1u;
        CALL_LEAF(battle_copyIntoRecordByIndex_802E45E, 0x800B4B0);
        SYNC_CHECK(0x800B4B0, R6, R7);
        lr = LR;
        RET_ASSERT(0x800B4B0);
    }
    /* 0800B4B0: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_initLoopbackLinkPackets_typed(void) {
    u32 return_address = LR;
    run(L_battle_initLoopbackLinkPackets);
    LR = return_address;
}

/*
 * battle_initLoopbackLinkPackets() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_initLoopbackLinkPackets(void) {
    battle_initLoopbackLinkPackets_typed();
    return DONE;
}

/* ── battle_linkSendTaggedPacketMode3 ── */
/*
 * battle_linkSendTaggedPacketMode3: Writes a 0xA9B8C7D6-tagged two-word packet into the outgoing battle link
 * buffer and requests battle mode 3.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800B4B2-0800B4CE THUMB, bn6f asm00_1.s:19622). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_linkSendTaggedPacketMode3_typed) */
static Next L_battle_linkSendTaggedPacketMode3(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0800B4B2: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0800B4B4: mov r5, r1 */
    r5 = r1;
    /* 0800B4B6: bl battle_findActorSlotOffset */
    {
        SYNC_SNAP(R5) LR = (u32)0x800B4BA | 1u;
        CALL_LEAF(battle_findActorSlotOffset, 0x800B4BA);
        SYNC_CHECK(0x800B4BA, R5);
        r4 = R4;
        lr = LR;
        RET_ASSERT(0x800B4BA);
    }
    /* 0800B4BA: ldr r0, dword_800B680 // =0xa9b8c7d6 */
    r0 = 0xA9B8C7D6;
    /* 0800B4BC: ldr r1, off_800B684 // =dword_203CBE0 */
    r1 = A_dword_203CBE0;
    /* 0800B4BE: str r0, [r1] */
    ST32(r1, r0);
    /* 0800B4C0: ldr r1, off_800B688 // =dword_203CBE4 */
    r1 = A_dword_203CBE4;
    /* 0800B4C2: str r4, [r1] */
    ST32(r1, r4);
    /* 0800B4C4: str r5, [r1,#0x4] // (byte_203CBE8 - 0x203cbe4) */
    ST32(r1 + (A_byte_203CBE8 - 0x203CBE4), r5);
    /* 0800B4C6: mov r0, #3 */
    r0 = 3;
    /* 0800B4C8: bl battle_requestSetBattleMode_80200A4 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x800B4CC | 1u;
        CALL_LEAF(battle_requestSetBattleMode_80200A4, 0x800B4CC);
        SYNC_CHECK(0x800B4CC, R4, R5);
        lr = LR;
        RET_ASSERT(0x800B4CC);
    }
    /* 0800B4CC: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void battle_linkSendTaggedPacketMode3_typed(u32 passed, u32 second_payload_word) {
    R0 = passed;
    R1 = second_payload_word;
    u32 return_address = LR;
    run(L_battle_linkSendTaggedPacketMode3);
    LR = return_address;
}

/*
 * battle_linkSendTaggedPacketMode3(r0 = passed, r1 = second_payload_word) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_linkSendTaggedPacketMode3(void) {
    battle_linkSendTaggedPacketMode3_typed(R0, R1);
    return DONE;
}

/* ── battle_findActorSlotOffset ── */
/*
 * battle_findActorSlotOffset: Scans BattleState's alive-opponent actor list and battle-object list for an actor
 * pointer and returns the field offset (in r4) of the matching slot, or 0 if not found or if GetBattleEffects
 * bit 0x8 is set on a first-slot match.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800B4CE-0800B50E THUMB, bn6f asm00_1.s:19643). Contract: inputs r0 r10 lr; outputs r4.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_findActorSlotOffset_typed) */
static Next L_battle_findActorSlotOffset(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800B4CE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800B4D0: mov r4, r0 */
    r4 = r0;
    /* 0800B4D2: mov r0, r10 */
    r0 = r10;
    /* 0800B4D4: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800B4D6: mov r1, #oBattleState_AliveOpponentActors */
    r1 = oBattleState_AliveOpponentActors;
L_0800B4D8:;
    /* 0800B4D8: ldr r2, [r0,r1] */
    r2 = LD32(r0 + r1);
    /* 0800B4DA: cmp r2, r4 */
    if (r2 != r4) {
        goto L_0800B4F0;
    }
    /* 0800B4DC: bne loc_800B4F0 */
    /* 0800B4DE: mov r4, r1 */
    r4 = r1;
    /* 0800B4E0: cmp r1, #oBattleState_AliveOpponentActors */
    nz = SUBS(r1, oBattleState_AliveOpponentActors);
    /* 0800B4E2: bne locret_800B50C */
    if (COND_NE) {
        goto L_0800B50C;
    }
    /* 0800B4E4: bl GetBattleEffects // () -> int */
    {
        SYNC_SNAP(R1, R2, R3, R4, R10) LR = (u32)0x800B4E8 | 1u;
        CALL_LEAF(GetBattleEffects, 0x800B4E8);
        SYNC_CHECK(0x800B4E8, R1, R2, R3, R4, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800B4E8);
    }
    /* 0800B4E8: mov r1, #8 */
    r1 = 8;
    /* 0800B4EA: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0800B50C;
    }
    /* 0800B4EC: beq locret_800B50C */
    /* 0800B4EE: b loc_800B50A */
    goto L_0800B50A;
L_0800B4F0:;
    /* 0800B4F0: add r1, #4 */
    r1 = r1 + 4;
    /* 0800B4F2: cmp r1, #oBattleState_Drop */
    if (r1 != oBattleState_Drop) {
        goto L_0800B4D8;
    }
    /* 0800B4F4: bne loc_800B4D8 */
    /* 0800B4F6: mov r1, #oBattleState_BattleObjectList */
    r1 = oBattleState_BattleObjectList;
    /* 0800B4F8: mov r3, #8 */
    r3 = 8;
L_0800B4FA:;
    /* 0800B4FA: ldr r2, [r0,r1] */
    r2 = LD32(r0 + r1);
    /* 0800B4FC: cmp r2, r4 */
    if (r2 != r4) {
        goto L_0800B504;
    }
    /* 0800B4FE: bne loc_800B504 */
    /* 0800B500: mov r4, r1 */
    r4 = ADDS(r1, 0);
    /* 0800B502: b locret_800B50C */
    goto L_0800B50C;
L_0800B504:;
    /* 0800B504: add r1, #4 */
    r1 = r1 + 4;
    /* 0800B506: sub r3, #1 */
    r3 = SUBS(r3, 1);
    nz = r3;
    /* 0800B508: bne loc_800B4FA */
    if (COND_NE) {
        goto L_0800B4FA;
    }
L_0800B50A:;
    /* 0800B50A: mov r4, #0 */
    r4 = 0;
L_0800B50C:;
    /* 0800B50C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_findActorSlotOffset_typed(u32 actor_pointer) {
    R0 = actor_pointer;
    u32 return_address = LR;
    run(L_battle_findActorSlotOffset);
    LR = return_address;
}

/*
 * battle_findActorSlotOffset(r0 = actor_pointer) -> nothing. The other results its contract lists (r4) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_findActorSlotOffset(void) {
    battle_findActorSlotOffset_typed(R0);
    return DONE;
}

/* ── battle_loadBattlerSeed ── */
/*
 * battle_loadBattlerSeed: Loads the primary RNG seed word and a related seed byte from byte_203F4A4 into
 * unk_2036120 entry 0's +0x44/+0xE fields (via sub_800B548), and conditionally does the same for entry 1 from
 * byte_203F5A4 when GetBattleEffects has bit 0x8 set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B50E-0800B548
 * THUMB, bn6f asm00_1.s:19688). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_loadBattlerSeed_typed) */
static Next L_battle_loadBattlerSeed(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0800B50E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800B510: mov r0, #0 */
    r0 = 0;
    /* 0800B512: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3) LR = (u32)0x800B516 | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x800B516);
        SYNC_CHECK(0x800B516, R2, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800B516);
    }
    /* 0800B516: ldr r1, off_800B68C // =byte_203F4A4 */
    r1 = A_byte_203F4A4;
    /* 0800B518: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 0800B51A: mov r3, #0 */
    r3 = 0;
    /* 0800B51C: bl sub_800B548 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R0) LR = (u32)0x800B520 | 1u;
        CALL_LEAF(sub_800B548, 0x800B520);
        SYNC_CHECK(0x800B520, R0);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x800B520);
    }
    /* 0800B520: str r2, [r0,#0x44] */
    ST32(r0 + 0x44, r2);
    /* 0800B522: ldr r2, [r1,#4] */
    r2 = LD32(r1 + 4);
    /* 0800B524: strb r2, [r0,#0xe] */
    ST8(r0 + 0xE, r2);
    /* 0800B526: bl GetBattleEffects // () -> int */
    {
        SYNC_SNAP(R1, R2, R3) LR = (u32)0x800B52A | 1u;
        CALL_LEAF(GetBattleEffects, 0x800B52A);
        SYNC_CHECK(0x800B52A, R1, R2, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800B52A);
    }
    /* 0800B52A: mov r1, #8 */
    r1 = 8;
    /* 0800B52C: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0800B546;
    }
    /* 0800B52E: beq locret_800B546 */
    /* 0800B530: mov r0, #1 */
    r0 = 1;
    /* 0800B532: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3) LR = (u32)0x800B536 | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x800B536);
        SYNC_CHECK(0x800B536, R2, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800B536);
    }
    /* 0800B536: ldr r1, off_800B690 // =eBattleLinkPacketEnemy */
    r1 = A_eBattleLinkPacketEnemy;
    /* 0800B538: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 0800B53A: mov r3, #1 */
    r3 = 1;
    /* 0800B53C: bl sub_800B548 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R0) LR = (u32)0x800B540 | 1u;
        CALL_LEAF(sub_800B548, 0x800B540);
        SYNC_CHECK(0x800B540, R0);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x800B540);
    }
    /* 0800B540: str r2, [r0,#0x44] */
    ST32(r0 + 0x44, r2);
    /* 0800B542: ldr r2, [r1,#4] */
    r2 = LD32(r1 + 4);
    /* 0800B544: strb r2, [r0,#0xe] */
    ST8(r0 + 0xE, r2);
L_0800B546:;
    /* 0800B546: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_loadBattlerSeed_typed(void) {
    u32 return_address = LR;
    run(L_battle_loadBattlerSeed);
    LR = return_address;
}

/*
 * battle_loadBattlerSeed() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_loadBattlerSeed(void) {
    battle_loadBattlerSeed_typed();
    return DONE;
}

/* ── sub_800B548 ── */
/*
 * sub_800B548: Proposed name: battle_getAliveActorsForAlliance_800B548. Returns a field from the battle state,
 * or the alive actor list for the player or opponent side when no offset is given.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800B548-0800B694 THUMB, bn6f asm00_1.s:19719). Contract: inputs r2 r3 r10 lr; outputs r0 r1 r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800B548_typed) */
static Next L_sub_800B548(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800B548: push {r0,r1,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, lr);
    }
    /* 0800B54A: mov r0, r10 */
    r0 = r10;
    /* 0800B54C: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800B54E: cmp r2, #0 */
    nz = SUBS(r2, 0);
    /* 0800B550: bne loc_800B55A */
    if (COND_NE) {
        goto L_0800B55A;
    }
    /* 0800B552: mov r2, #oBattleState_AlivePlayerActors */
    r2 = oBattleState_AlivePlayerActors;
    /* 0800B554: tst r3, r3 */
    if ((r3 & r3) != 0) {
        goto L_0800B55A;
    }
    /* 0800B556: bne loc_800B55A */
    /* 0800B558: mov r2, #oBattleState_AliveOpponentActors */
    r2 = oBattleState_AliveOpponentActors;
L_0800B55A:;
    /* 0800B55A: ldr r2, [r0,r2] */
    r2 = LD32(r0 + r2);
    /* 0800B55C: pop {r0,r1,pc} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_800B548_typed(u32 a2, u32 a3) {
    R2 = a2;
    R3 = a3;
    u32 return_address = LR;
    run(L_sub_800B548);
    LR = return_address;
    return R0;
}

/*
 * sub_800B548(r2 = a2, r3 = a3) -> r0. The other results its contract lists (r1 r2) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800B548(void) {
    R0 = sub_800B548_typed(R2, R3);
    return DONE;
}

/* ── clearEOWPlayerObjectEndFields_800B694 ── */
/*
 * clearEOWPlayerObjectEndFields_800B694: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B694-0800B6AA
 * THUMB, bn6f asm00_1.s:19892). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800B694_typed) */
static Next L_clearEOWPlayerObjectEndFields_800B694(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r3 = R3, lr = LR;
    /* 0800B694: ldr r3, off_800B828 // =eOWPlayerObjectEnd */
    r3 = A_eOWPlayerObjectEnd;
    /* 0800B696: ldr r0, dword_800B82C // =0xffff */
    r0 = 0xFFFF;
    /* 0800B698: strh r0, [r3,#0x4] // (word_200A00C - 0x200a008) */
    ST16(r3 + (A_word_200A00C - 0x200A008), r0);
    /* 0800B69A: strh r0, [r3,#0x6] // (word_200A00E - 0x200a008) */
    ST16(r3 + (A_word_200A00E - 0x200A008), r0);
    /* 0800B69C: mov r0, #0 */
    r0 = 0;
    /* 0800B69E: strb r0, [r3] */
    ST8(r3, r0);
    /* 0800B6A0: mov r0, #0 */
    r0 = 0;
    /* 0800B6A2: strb r0, [r3,#0x1] // (byte_200A009 - 0x200a008) */
    ST8(r3 + (A_byte_200A009 - 0x200A008), r0);
    /* 0800B6A4: mov r0, #0 */
    r0 = 0;
    /* 0800B6A6: strb r0, [r3,#0x2] // (byte_200A00A - 0x200a008) */
    ST8(r3 + (A_byte_200A00A - 0x200A008), r0);
    /* 0800B6A8: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800B694_typed(void) {
    u32 return_address = LR;
    run(L_clearEOWPlayerObjectEndFields_800B694);
    LR = return_address;
}

/*
 * clearEOWPlayerObjectEndFields_800B694() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next clearEOWPlayerObjectEndFields_800B694(void) {
    sub_800B694_typed();
    return DONE;
}

/* ── eStruct200A008_setBattleResult ── */
/* Stores the battle result byte in the byte after the overworld player object's end.
 * Returns the address of eOWPlayerObjectEnd, which the adapter passes back as the output. */
u32 set_battle_result(u32 result) {
    u32 object_end = A_eOWPlayerObjectEnd;
    eOWPlayerObjectEnd.unk_01 = result;
    return object_end;
}

Next eStruct200A008_setBattleResult(void) {
    set_battle_result(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getBattleResult ── */
/* eStruct200A008_getBattleResult: reads the byte just past eOWPlayerObjectEnd
 * (the battle-result byte at 0x200A009). Returns that byte and the address
 * of eOWPlayerObjectEnd, which the original leaves in r1. */

BattleResultRead read_battle_result(void) {
    BattleResultRead out;
    out.objectEndAddr = A_eOWPlayerObjectEnd;
    out.result = eOWPlayerObjectEnd.unk_01;
    return out;
}

/* eStruct200A008_getBattleResult(-> r0 = battle result byte, r1 = object end address) */
Next eStruct200A008_getBattleResult(void) {
    BattleResultRead read = read_battle_result();
    R0 = read.result;
    R1 = read.objectEndAddr;
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_setUnk00 ── */
/* Store the low byte of the value at the end marker of the overworld player object. */
void set_ow_player_object_end(u8 value) {
    /* The header declares no variable for this address, so the raw store stays */
    eOWPlayerObjectEnd.unk_00 = value;
}

/* eStruct200A008_setUnk00(r0 = value) -> no outputs; r1 is clobbered and not returned. */
Next eStruct200A008_setUnk00(void) {
    set_ow_player_object_end((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk00 ── */
/*
 * eStruct200A008_getUnk00: Returns one byte read from the memory location named eOWPlayerObjectEnd.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B6BC-0800B6C2
 * THUMB, bn6f asm00_1.s:19940). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct200A008_getUnk00_typed) */
static Next L_eStruct200A008_getUnk00(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800B6BC: ldr r1, off_800B83C // =eOWPlayerObjectEnd */
    r1 = A_eOWPlayerObjectEnd;
    /* 0800B6BE: ldrb r0, [r1] */
    r0 = LD8(r1);
    /* 0800B6C0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void eStruct200A008_getUnk00_typed(void) {
    u32 return_address = LR;
    run(L_eStruct200A008_getUnk00);
    LR = return_address;
}

/*
 * eStruct200A008_getUnk00() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next eStruct200A008_getUnk00(void) {
    eStruct200A008_getUnk00_typed();
    return DONE;
}

/* ── eStruct200A008_setUnk02 ── */
/* eStruct200A008_setUnk02: stores the low byte of its argument at eOWPlayerObjectEnd + 2
 * (byte_200A00A). */
u32 store_ow_player_object_end_unk02(u8 value) {
    Rec_eOWPlayerObjectEnd *base = &eOWPlayerObjectEnd;
    base[1].unk_00 = value;
    return (uintptr_t)base;
}

Next eStruct200A008_setUnk02(void) {
    store_ow_player_object_end_unk02((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk02 ── */
/*
 * eStruct200A008_getUnk02: Returns one byte from the shared block at 0x0200A008, at offset 2 (0x0200A00A). The
 * field itself is unnamed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B6C8-0800B6CE
 * THUMB, bn6f asm00_1.s:19960). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct200A008_getUnk02_typed) */
static Next L_eStruct200A008_getUnk02(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800B6C8: ldr r1, off_800B844 // =eOWPlayerObjectEnd */
    r1 = A_eOWPlayerObjectEnd;
    /* 0800B6CA: ldrb r0, [r1,#0x2] // (byte_200A00A - 0x200a008) */
    r0 = LD8(r1 + (A_byte_200A00A - 0x200A008));
    /* 0800B6CC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void eStruct200A008_getUnk02_typed(void) {
    u32 return_address = LR;
    run(L_eStruct200A008_getUnk02);
    LR = return_address;
}

/*
 * eStruct200A008_getUnk02() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next eStruct200A008_getUnk02(void) {
    eStruct200A008_getUnk02_typed();
    return DONE;
}

/* ── eStruct200A008_setUnk04 ── */
/* Store the low halfword of 'value' into the overworld player object's end-state
 * field, word_200A00C. */
void eOWPlayerObject_setUnk04(u32 value) {
    word_200A00C = value;
}

/* eStruct200A008_setUnk04(r0 = value) -> no outputs; clobbers r1 */
Next eStruct200A008_setUnk04(void) {
    eOWPlayerObject_setUnk04(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk04 ── */
/* Start of eOWPlayerObjectEnd, layout as this function uses it: a 16-bit value at offset 4. */
typedef struct {
    u8 pad_00[4];
    u16 unk_04;
} OWPlayerObjectEndRecord;

/* Returns the 16-bit Unk04 value of the overworld player object struct at 0x200A008. */
u32 read_player_object_end_unk04(void) {
    const OWPlayerObjectEndRecord *object_end = (const OWPlayerObjectEndRecord *)&eOWPlayerObjectEnd;
    return object_end->unk_04;
}

/* eStruct200A008_getUnk04() -> r0 */
Next eStruct200A008_getUnk04(void) {
    R0 = read_player_object_end_unk04();
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_setUnk06 ── */
/* Store a halfword into the field at offset 0x6 of the fixed overworld struct
 * at 0x200A008 (its end marker is eOWPlayerObjectEnd).
 * no struct: the header has no member for this field, so the labeled address is kept. */
void set_ow_player_object_field06(u16 value) {
    word_200A00E = value;
}

/* eStruct200A008_setUnk06(r0 = value) -> nothing (clobbers r1) */
Next eStruct200A008_setUnk06(void) {
    set_ow_player_object_field06((u16)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk06 ── */
/* Reads the halfword at the unk06 field of the OW player object-end block
 * (the address is A_word_200A00E, 6 bytes past 200A008). */
u32 read_ow_player_unk06(void) {
    /* No member is named at offset 6 of the block at 0x200A008 */
    return word_200A00E;
}

/* eStruct200A008_getUnk06: returns the halfword in r0 (r1 is clobbered). */
Next eStruct200A008_getUnk06(void) {
    R0 = read_ow_player_unk06();
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_setUnk03 ── */
/* Store the low byte of value at eOWPlayerObjectEnd + 3 (byte_200A00B). */
u32 set_player_object_end_byte(u8 value) {
    Rec_eOWPlayerObjectEnd *player_object_end = &eOWPlayerObjectEnd;
    player_object_end[1].unk_01 = value;
    return (uintptr_t)player_object_end;
}

Next eStruct200A008_setUnk03(void) {
    set_player_object_end_byte((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk03 ── */
/*
 * eStruct200A008_getUnk03: Returns one byte from the shared block at 0x0200A008, at offset 3 (0x0200A00B). The
 * field itself is unnamed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B6EC-0800B6F2
 * THUMB, bn6f asm00_1.s:20020). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct200A008_getUnk03_typed) */
static Next L_eStruct200A008_getUnk03(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800B6EC: ldr r1, off_800B85C // =eOWPlayerObjectEnd */
    r1 = A_eOWPlayerObjectEnd;
    /* 0800B6EE: ldrb r0, [r1,#0x3] // (byte_200A00B - 0x200a008) */
    r0 = LD8(r1 + (A_byte_200A00B - 0x200A008));
    /* 0800B6F0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void eStruct200A008_getUnk03_typed(void) {
    u32 return_address = LR;
    run(L_eStruct200A008_getUnk03);
    LR = return_address;
}

/*
 * eStruct200A008_getUnk03() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next eStruct200A008_getUnk03(void) {
    eStruct200A008_getUnk03_typed();
    return DONE;
}

/* ── battle_scanPendingEventFlags_800B6F2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_800B6F2(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2(void) {
    return battle_player_side();
}

EventFlagByte story_flag_set(u32 flag);

enum {
    BATTLE_EFFECT_SKIP_LOW = 0x8, /* either effect bit suppresses the scan */
    BATTLE_EFFECT_SKIP_HIGH = 0x80000,
    SCAN_SKIPPED = 2,          /* result when the scan is suppressed */
    ENTRY_MIN_VALUE = 0x100,   /* smaller entries raise no flag */
    ENTRY_FLAG_OFFSET = 0x200, /* event flag = entry + this */
    EVENT_TABLE_START = 0x4C,
    EVENT_TABLE_ROWS = 2,
    EVENT_TABLE_ROW_ENTRIES = 4
};

/* Pending-event table inside the battle state; layout as this function uses it. */
typedef struct {
    u8 pad_00[EVENT_TABLE_START];
    u16 PendingEvents[EVENT_TABLE_ROWS][EVENT_TABLE_ROW_ENTRIES];
} BattleEventTable;

/* Raise the event flags listed in the opposite side's row of the pending-event table, unless a
 * battle effect suppresses it. flag_address receives the byte address of each flag set and is
 * left alone if none is set. Returns SCAN_SKIPPED when suppressed, else the entry counter as it
 * was before its last decrement. */
u32 scan_pending_event_flags(u32 *flag_address) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 effects = call_GetBattleEffects_sub_800B6F2();

    if (effects & BATTLE_EFFECT_SKIP_LOW) {
        return SCAN_SKIPPED;
    }
    if (effects & BATTLE_EFFECT_SKIP_HIGH) {
        return SCAN_SKIPPED;
    }

    u32 row = call_battle_getStateByte0d_800A7E2() ^ 1;
    /* one count byte per row */
    s32 remaining = ((const u8 *)&battle_state->AliveActorCounts)[row];
    const u16 *next_entry = ((const BattleEventTable *)battle_state)->PendingEvents[row];

    /* At least one entry is examined, even when the count is 0. */
    s32 counter_before_last_step;
    do {
        u32 entry = *next_entry;
        if (entry >= ENTRY_MIN_VALUE) {
            *flag_address = story_flag_set(entry + ENTRY_FLAG_OFFSET).address;
        }
        next_entry++;
        counter_before_last_step = remaining;
        remaining--;
    } while (remaining > 0);

    return counter_before_last_step;
}

/* The same scan, for callers that do not need the flag address. */
u32 scan_battle_event_table(void) {
    u32 flag_address = 0;
    return scan_pending_event_flags(&flag_address);
}

Next battle_scanPendingEventFlags_800B6F2(void) {
    u32 flag_address = R3;
    scan_pending_event_flags(&flag_address);
    R3 = flag_address;
    RETURN_TO_CALLER();
}

/* ── getTimeTierFromSum ── */
/* Tier thresholds for the summed time values. */
#define TIME_TIER_HIGH_LIMIT   0x2A30
#define TIME_TIER_MID_LIMIT    0x1C20
#define TIME_TIER_SAMPLE_COUNT 12

/* Tier returned for the total: which threshold it is above. */
enum { TIME_TIER_ABOVE_HIGH = 0, TIME_TIER_ABOVE_MID = 1, TIME_TIER_AT_MOST_MID = 2 };

/* Sums the 12 halfword entries at word_2000FA0 and maps the total to a tier:
 * 0 if above the high limit, 1 if above the mid limit, otherwise 2. */
struct TimeTierResult time_tier_from_sum_table(void) {
    struct TimeTierResult res;
    u16 *entry = word_2000FA0;
    u32 sum = 0;
    u32 last = 0;
    u32 i;

    for (i = 0; i < TIME_TIER_SAMPLE_COUNT; i++) {
        last = *entry;
        sum += last;
        entry += 1;
    }

    res.sum = sum;
    res.lastSample = last;

    if ((s32)sum > TIME_TIER_HIGH_LIMIT) {
        res.tier = TIME_TIER_ABOVE_HIGH;
        res.limit = TIME_TIER_HIGH_LIMIT;
    } else if ((s32)sum > TIME_TIER_MID_LIMIT) {
        res.tier = TIME_TIER_ABOVE_MID;
        res.limit = TIME_TIER_MID_LIMIT;
    } else {
        res.tier = TIME_TIER_AT_MOST_MID;
        res.limit = TIME_TIER_MID_LIMIT;
    }
    return res;
}

/* getTimeTierFromSum(lr) -> r0 = tier, r1 = limit, r2 = last sample, r3 = sum */
Next getTimeTierFromSum(void) {
    struct TimeTierResult res = time_tier_from_sum_table();
    R0 = res.tier;
    R1 = res.limit;
    R2 = res.lastSample;
    R3 = res.sum;
    RETURN_TO_CALLER();
}

/* ── battle_setByte203C960ToFF_800B75A ── */
/* The "none" value for the cancel-request byte. */
enum { CANCEL_REQUEST_NONE = 0xFF };

/* Clears the cancel-request byte to the "none" value.
 * Called from battle_setByte203C960ToFF_800B75A; the original clobbers r0 and r1 only. */
void clear_cancel_request_byte(void) {
    /* Byte_203C960 is not a declared global in the header */
    byte_203C960 = CANCEL_REQUEST_NONE;
}

/* battle_setByte203C960ToFF_800B75A: 0800B75A-0800B762 THUMB, bn6f asm00_1.s:19817
 * inputs:  lr
 * outputs: -
 * clobbers (unused by callers): nz r0 r1
 * preserved: - */
Next battle_setByte203C960ToFF_800B75A(void) {
    clear_cancel_request_byte();
    RETURN_TO_CALLER();
}

/* ── battle_removeHandCardEntry ── */
/*
 * battle_removeHandCardEntry: Deletes one entry from a battle hand slot by shifting the slot's data left by 2
 * bytes until the 0xFFFF end marker is reached.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B762-0800B79A
 * THUMB, bn6f asm00_1.s:20113). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_removeHandCardEntry_typed) */
static Next L_battle_removeHandCardEntry(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, lr = LR;
    /* 0800B762: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 0800B764: lsl r4, r1, #1 */
    r4 = (r1 << 1);
    /* 0800B766: bl getBattleHandAddr_8010018 */
    {
        SYNC_SNAP(R2, R3, R4, R6) LR = (u32)0x800B76A | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x800B76A);
        SYNC_CHECK(0x800B76A, R2, R3, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800B76A);
    }
    /* 0800B76A: ldr r6, dword_800B82C // =0xffff */
    r6 = 0xFFFF;
    /* 0800B76C: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 0800B76E: add r1, r0, #2 */
    r1 = r0 + 2;
L_0800B770:;
    /* 0800B770: ldrh r2, [r1,#0xe] */
    r2 = LD16(r1 + 0xE);
    /* 0800B772: strh r2, [r0,#0xe] */
    ST16(r0 + 0xE, r2);
    /* 0800B774: ldrh r2, [r1,#0x1a] */
    r2 = LD16(r1 + 0x1A);
    /* 0800B776: strh r2, [r0,#0x1a] */
    ST16(r0 + 0x1A, r2);
    /* 0800B778: ldrh r2, [r1,#0x26] */
    r2 = LD16(r1 + 0x26);
    /* 0800B77A: strh r2, [r0,#0x26] */
    ST16(r0 + 0x26, r2);
    /* 0800B77C: ldrh r2, [r1,#0x32] */
    r2 = LD16(r1 + 0x32);
    /* 0800B77E: strh r2, [r0,#0x32] */
    ST16(r0 + 0x32, r2);
    /* 0800B780: mov r3, #0x3e */
    r3 = 0x3E;
    /* 0800B782: ldrb r2, [r1,r3] */
    r2 = LD8(r1 + r3);
    /* 0800B784: strb r2, [r0,r3] */
    ST8(r0 + r3, r2);
    /* 0800B786: mov r3, #0x44 */
    r3 = 0x44;
    /* 0800B788: ldrb r2, [r1,r3] */
    r2 = LD8(r1 + r3);
    /* 0800B78A: strb r2, [r0,r3] */
    ST8(r0 + r3, r2);
    /* 0800B78C: ldrh r2, [r1,#2] */
    r2 = LD16(r1 + 2);
    /* 0800B78E: strh r2, [r0,#2] */
    ST16(r0 + 2, r2);
    /* 0800B790: add r0, #2 */
    r0 = r0 + 2;
    /* 0800B792: add r1, #2 */
    r1 = r1 + 2;
    /* 0800B794: cmp r2, r6 */
    if (r2 != r6) {
        goto L_0800B770;
    }
    /* 0800B796: bne loc_800B770 */
    /* 0800B798: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_removeHandCardEntry_typed(u32 battle_hand_slot, u32 halfword_entry_index) {
    R0 = battle_hand_slot;
    R1 = halfword_entry_index;
    u32 return_address = LR;
    run(L_battle_removeHandCardEntry);
    LR = return_address;
}

/*
 * battle_removeHandCardEntry(r0 = battle_hand_slot, r1 = halfword_entry_index) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_removeHandCardEntry(void) {
    battle_removeHandCardEntry_typed(R0, R1);
    return DONE;
}

/* ── battle_dispatchNaviStatsByte18ById_800B79A ── */
/* battle_dispatchNaviStatsByte18ById_800B79A: for ids 0x11E..0x122, runs one of five handlers on the battle object's
 * NaviStats byte 0x18 (add 2, add 1, set 7, nothing, add 4). Any other id does nothing. */

enum {
    NAVI_STAT_ID_MIN = 0x11E,
    NAVI_STAT_ID_MAX = 0x122,

    /* position of each handler in the game's table (off_800B7BC) */
    HANDLER_RAISE_BY_TWO = 0,
    HANDLER_RAISE_BY_ONE = 1,
    HANDLER_SET_TO_SEVEN = 2,
    HANDLER_NOTHING = 3,
    HANDLER_RAISE_BY_FOUR = 4
};

void raise_navi_stat_by_two_capped(BattleObject *battle_object);
u32 increment_navi_stat_byte18_saturating(BattleObject *battle_object);
u32 set_navi_stats_byte_18_to_7(BattleObject *battle_object);
void do_nothing_nullsub_2(void);
void raise_navi_stat_by_four_capped(BattleObject *alliance);

/* Run the handler for an id in range. left_value receives what the routine leaves behind:
 * the nearest range bound for an id out of range, otherwise the handler table's address
 * unless the handler produces a value of its own. */
static void dispatch_navi_stat(BattleObject *battle_object, s32 id, u32 *left_value) {
    if (id > NAVI_STAT_ID_MAX) {
        *left_value = NAVI_STAT_ID_MAX;
        return;
    }
    if (id < NAVI_STAT_ID_MIN) {
        *left_value = NAVI_STAT_ID_MIN;
        return;
    }

    *left_value = A_off_800B7BC;
    switch (id - NAVI_STAT_ID_MIN) {
    case HANDLER_RAISE_BY_TWO:
        raise_navi_stat_by_two_capped(battle_object);
        break;
    case HANDLER_RAISE_BY_ONE:
        *left_value = increment_navi_stat_byte18_saturating(battle_object);
        break;
    case HANDLER_SET_TO_SEVEN:
        *left_value = set_navi_stats_byte_18_to_7(battle_object);
        break;
    case HANDLER_NOTHING:
        do_nothing_nullsub_2();
        break;
    case HANDLER_RAISE_BY_FOUR:
        raise_navi_stat_by_four_capped(battle_object);
        break;
    default: /* not reachable: the range check above covers the whole table */
        break;
    }
}

/* battle_dispatchNaviStatsByte18ById_800B79A(r0 = id, r5 = battle object) -> r1 = range bound on early exits, else the table or handler value */
Next battle_dispatchNaviStatsByte18ById_800B79A(void) {
    dispatch_navi_stat(G(BattleObject, R5), (s32)R0, &R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_raiseNaviStatByTwoCapped_800B7D0 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);

enum {
    RAISED_STAT_OFFSET = 0x18, /* offset in NaviStats of the stat being raised */
    STAT_RAISE_AMOUNT = 2,
    RAISED_STAT_MAX = 7
};

/* Raise one of the battle object's NaviStats bytes by 2, capping the result at 7 (signed compare). */
void raise_navi_stat_by_two_capped(BattleObject *battle_object) {
    s32 raised = get_alliance_navi_stats_byte(battle_object, RAISED_STAT_OFFSET) + STAT_RAISE_AMOUNT;

    if (raised > RAISED_STAT_MAX) {
        raised = RAISED_STAT_MAX;
    }

    set_navi_stats_byte_for_object(battle_object, RAISED_STAT_OFFSET, raised);
}

/* battleObject_raiseNaviStatByTwoCapped_800B7D0(r5 = battle object): no results of its own;
 * the output registers are left as the stat read and write leave them. */
Next battleObject_raiseNaviStatByTwoCapped_800B7D0(void) {
    raise_navi_stat_by_two_capped(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_incrementNaviStatsByte18Saturating ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
NaviStatsAddr write_navi_stats_byte(BattleObject *battle_object, u32 offset, u8 value);

/* NaviStats byte 0x18 is the counter this function bumps. It is capped at 7. */
enum { NAVI_STAT_BYTE_INDEX = 0x18, NAVI_STAT_MAX = 7 };

/* Add one to the counter of the battle object's navi, saturating at the maximum.
 * Returns the table base reported by the stat write. */
u32 increment_navi_stat_byte18_saturating(BattleObject *battle_object) {
    u32 next_value = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_BYTE_INDEX) + 1;

    if (next_value > NAVI_STAT_MAX) {
        next_value = NAVI_STAT_MAX;
    }

    return write_navi_stats_byte(battle_object, NAVI_STAT_BYTE_INDEX, next_value).table_base;
}

Next battle_incrementNaviStatsByte18Saturating(void) {
    increment_navi_stat_byte18_saturating(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setNaviStatsByte18To7 ── */
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);

enum {
    NAVI_STATS_TARGET_OFFSET = 0x18,       /* offset of the NaviStats byte this function sets */
    NAVI_STATS_TARGET_VALUE = 7,           /* value stored in that byte */
    BATTLE_NAVI_STATS_ADDRESS = 0x203CE00, /* start of the battle NaviStats records */
};

/* Sets one byte in the NaviStats record of the navi the battle object represents.
 * Returns the address of the battle NaviStats records, which the original also leaves for its caller. */
u32 set_navi_stats_byte_18_to_7(BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, NAVI_STATS_TARGET_OFFSET, NAVI_STATS_TARGET_VALUE);
    return BATTLE_NAVI_STATS_ADDRESS;
}

/* battle_setNaviStatsByte18To7: 0800B800-0800B80C THUMB, bn6f asm00_1.s:20218 inputs: r5 lr;
 * preserved: r6 r7 */
Next battle_setNaviStatsByte18To7(void) {
    set_navi_stats_byte_18_to_7(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_2 ── */
/* Does nothing: an empty stub in the original game (a bare return). */
void do_nothing_nullsub_2(void) {
}

/* nullsub_2() */
Next nullsub_2(void) {
    do_nothing_nullsub_2();
    RETURN_TO_CALLER();
}

/* ── battle_naviStatsRaiseByFourCapped_800B80E ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);

enum {
    RAISED_NAVI_STAT_OFFSET = 0x18, /* offset of the stat byte in NaviStats */
    NAVI_STAT_RAISE_AMOUNT = 4,
    NAVI_STAT_RAISE_CAP = 7
};

/* Raise one stat byte of the battle object's navi by four, capped at 7. */
static void raise_navi_stat(BattleObject *battle_object) {
    s32 raised = get_alliance_navi_stats_byte(battle_object, RAISED_NAVI_STAT_OFFSET) + NAVI_STAT_RAISE_AMOUNT;

    if (raised > NAVI_STAT_RAISE_CAP) {
        raised = NAVI_STAT_RAISE_CAP;
    }
    set_navi_stats_byte_for_object(battle_object, RAISED_NAVI_STAT_OFFSET, raised);
}

void raise_navi_stat_by_four_capped(BattleObject *alliance) {
    raise_navi_stat(alliance);
}

/* battle_naviStatsRaiseByFourCapped_800B80E: inputs r5 (battle object), lr */
Next battle_naviStatsRaiseByFourCapped_800B80E(void) {
    raise_navi_stat(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
