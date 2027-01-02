/*
 * battle/navi_stats.c
 * The navi stats tables: start values and the get and set functions.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_InitNaviStatsByIndex_8013422 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats(NaviStats *stats);
/* generated wrapper: initNaviStats_WithDefaultStatsMaybe_8013438 calls its typed function init_navi_stats directly (C values, no guest registers) */
static inline void call_initNaviStats_WithDefaultStatsMaybe_8013438(NaviStats *stats) {
    init_navi_stats(stats);
}

/* Initialize the Navi battle-stats record at the given index with default stats.
 * The records are consecutive, starting at eBattleNaviStats0. */
void init_navi_stats_by_index(u32 index) {
    NaviStats *stats = &eBattleNaviStats0 + index;
    call_initNaviStats_WithDefaultStatsMaybe_8013438(stats);
}

/* battle_InitNaviStatsByIndex_8013422(r0 = index) -> no results */
Next battle_InitNaviStatsByIndex_8013422(void) {
    init_navi_stats_by_index(R0);
    RETURN_TO_CALLER();
}

/* ── initNaviStats_WithDefaultStatsMaybe_8013438 ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_initNaviStats_WithDefaultStatsMaybe_8013438(u32 mem, u32 size) {
    zero_fill_by_word(mem, size);
}

/* Initialize a Navi battle-stats block with default values. */
void init_navi_stats(NaviStats *stats) {
    NaviStats *navi = stats;
    NaviStatsUnnamed *unnamed = (NaviStatsUnnamed *)navi;
    u8 *folder_regs;
    u8 *folder_tags;

    call_zero_fill_by_word_initNaviStats_WithDefaultStatsMaybe_8013438((uintptr_t)stats, NAVI_STATS_SIZE);

    unnamed->unk_20 = 1;
    navi->BPwrAtk = 1;
    navi->BLeftAbility = NO_LEFT_ABILITY;
    unnamed->unk_18 = 0;
    navi->CustHPBug = 0;
    unnamed->unk_08 = 0;
    navi->RegMemory = DEFAULT_REG_MEMORY;
    navi->CustomLevel = DEFAULT_CUSTOM_LEVEL;
    navi->MegaChipLimit = DEFAULT_MEGA_CHIP_LIMIT;
    navi->GigaLevel = 1;
    unnamed->unk_0D = 0;
    unnamed->unk_26 = 0;
    unnamed->unk_12 = DEFAULT_UNK_12;
    unnamed->unk_27 = DEFAULT_UNK_27;
    unnamed->unk_28 = 0;
    navi->Mood = DEFAULT_MOOD;

    navi->CurHP = DEFAULT_HP;
    navi->MaxHP = DEFAULT_HP;
    navi->MaxBaseHP = DEFAULT_HP;

    navi->Transformation = 0;
    unnamed->unk_2D = 0;

    /* folder Reg chip slots: none */
    folder_regs = &navi->Folder1Reg;
    for (u32 i = 0; i < FOLDER_REG_BYTES; i++) {
        folder_regs[i] = NO_FOLDER_CHIP;
    }

    /* folder tag chip slots: none */
    folder_tags = &navi->Folder1Tag1;
    for (u32 i = 0; i < FOLDER_TAG_BYTES; i++) {
        folder_tags[i] = NO_FOLDER_CHIP;
    }

    navi->BeastOutCounter = DEFAULT_BEAST_OUT_COUNTER;
}

/* initNaviStats_WithDefaultStatsMaybe_8013438(r0 = Navi stats block address) */
Next initNaviStats_WithDefaultStatsMaybe_8013438(void) {
    init_navi_stats(G(NaviStats, R0));
    RETURN_TO_CALLER();
}

/* ── battle_initStateBlockDefaults_80134C8 ── */
void zero_fill_by_word(u32 dest, u32 size);

enum { WIRELESS_HP = 500, WIRELESS_BUSTER_LEVEL = 2, WIRELESS_BEAST_OUT_COUNTER = 1 };

/* The navi's stats for battle mode 1, which only a wireless battle has. */
void init_wireless_navi_stats(NaviStats *stats) {
    NaviStatsUnnamed *unnamed = (NaviStatsUnnamed *)stats;

    zero_fill_by_word((uintptr_t)stats, NAVI_STATS_SIZE);

    unnamed->unk_20 = 1;
    stats->BPwrAtk = 1;
    stats->BLeftAbility = NO_LEFT_ABILITY;
    unnamed->unk_18 = 0;
    stats->CustHPBug = 0;
    unnamed->unk_08 = 0;
    stats->RegMemory = DEFAULT_REG_MEMORY;
    stats->CustomLevel = DEFAULT_CUSTOM_LEVEL;
    stats->MegaChipLimit = DEFAULT_MEGA_CHIP_LIMIT;
    stats->GigaLevel = 1;
    unnamed->unk_0D = 0;
    unnamed->unk_26 = 0;
    unnamed->unk_12 = DEFAULT_UNK_12;
    unnamed->unk_27 = DEFAULT_UNK_27;
    unnamed->unk_28 = 0;
    stats->Mood = DEFAULT_MOOD;

    stats->CurHP = WIRELESS_HP;
    stats->MaxHP = WIRELESS_HP;
    stats->MaxBaseHP = WIRELESS_HP;
    stats->Attack = WIRELESS_BUSTER_LEVEL;
    stats->Speed = WIRELESS_BUSTER_LEVEL;
    stats->Charge = WIRELESS_BUSTER_LEVEL;

    stats->Transformation = 0;
    u8 *folder_regs = &stats->Folder1Reg;
    for (u32 i = 0; i < FOLDER_REG_BYTES; i++) {
        folder_regs[i] = NO_FOLDER_CHIP;
    }
    stats->BeastOutCounter = WIRELESS_BEAST_OUT_COUNTER;
}

/* battle_initStateBlockDefaults_80134C8(r0 = navi stats) */
Next battle_initStateBlockDefaults_80134C8(void) {
    init_wireless_navi_stats(G(NaviStats, R0));
    RETURN_TO_CALLER();
}

/* ── initBattleNaviData_8013554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 get_navi_stats_hword(u32 record, u32 field_offset);
/* generated wrapper: GetNaviStatsHword calls its typed function get_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsHword(u32 record, u32 field_offset) {
    return get_navi_stats_hword(record, field_offset);
}

enum {
    DEFAULT_B_BUTTON = 0x46,
    NO_B_POWER_ATTACK = 0xFF,
    NO_B_LEFT_ABILITY = 0xFF,
    DEFAULT_REG_MEMORY_initBattleNaviData_8013554 = 4,
    DEFAULT_CUSTOM_LEVEL_initBattleNaviData_8013554 = 5,
    DEFAULT_MEGA_CHIP_LIMIT_initBattleNaviData_8013554 = 5,
    DEFAULT_UNK_12_initBattleNaviData_8013554 = 0xFF,
    DEFAULT_UNK_27_initBattleNaviData_8013554 = 0x1F,
    DEFAULT_MOOD_initBattleNaviData_8013554 = 0x99,
    DEFAULT_NAVI_INDEX = 7,
    HP_SOURCE_STATS_RECORD = 1, /* stats record the starting HP is copied from */
    UNK_2E_LENGTH = 3,
    UNK_56_LENGTH = 6,
    EMPTY_SLOT = 0xFF /* sentinel filling the two byte ranges */
};

/* Bytes of the Navi stats block that NaviStats leaves unnamed; layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u8 unk_08;
    u8 pad_09[4];
    u8 unk_0D;
    u8 pad_0E[4];
    u8 unk_12;
    u8 pad_13[5];
    u8 unk_18;
    u8 pad_19[0xD];
    u8 unk_26;
    u8 unk_27;
    u8 unk_28;
    u8 pad_29[4];
    u8 unk_2D;
    u8 unk_2E[UNK_2E_LENGTH];
    u8 pad_31[0x25];
    u8 unk_56[UNK_56_LENGTH];
} NaviStatsInitRecord;

/* Initialize a battle NetNavi's stats: zero-fill the block, write the default
 * byte fields, copy a max HP value into the three HP slots, then fill two byte
 * ranges with sentinel markers. */
void init_navi_struct(NaviStats *base) {
    NaviStatsInitRecord *record = (NaviStatsInitRecord *)base;

    call_ZeroFillByWord((uintptr_t)base, ZERO_FILL_NAVI_DATA);

    /* Fixed byte fields */
    base->BButton = DEFAULT_B_BUTTON;
    base->BPwrAtk = NO_B_POWER_ATTACK;
    base->BLeftAbility = NO_B_LEFT_ABILITY;
    record->unk_18 = 0;
    base->CustHPBug = 0;
    record->unk_08 = 0;
    base->RegMemory = DEFAULT_REG_MEMORY_initBattleNaviData_8013554;
    base->CustomLevel = DEFAULT_CUSTOM_LEVEL_initBattleNaviData_8013554;
    base->MegaChipLimit = DEFAULT_MEGA_CHIP_LIMIT_initBattleNaviData_8013554;
    base->GigaLevel = 1;
    record->unk_0D = 0;
    record->unk_26 = 0;
    record->unk_12 = DEFAULT_UNK_12_initBattleNaviData_8013554;
    record->unk_27 = DEFAULT_UNK_27_initBattleNaviData_8013554;
    record->unk_28 = 0;
    base->Mood = DEFAULT_MOOD_initBattleNaviData_8013554;

    /* One stat query fills the three HP slots */
    u32 max_hp = call_GetNaviStatsHword(HP_SOURCE_STATS_RECORD, offsetof(NaviStats, MaxHP));
    base->CurHP = max_hp;
    base->MaxHP = max_hp;
    base->MaxBaseHP = max_hp;

    /* Remaining byte fields */
    base->Transformation = 0;
    base->NaviIndex = DEFAULT_NAVI_INDEX;
    record->unk_2D = 0;

    /* Sentinel ranges */
    for (u32 i = 0; i < UNK_2E_LENGTH; i++) {
        record->unk_2E[i] = EMPTY_SLOT;
    }

    for (u32 i = 0; i < UNK_56_LENGTH; i++) {
        record->unk_56[i] = EMPTY_SLOT;
    }
}

/* initBattleNaviData_8013554: initialize the Navi stats block passed by the caller */
Next initBattleNaviData_8013554(void) {
    init_navi_struct(G(NaviStats, R0));
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelectState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initChipSelectState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 get_navi_stats_hword(u32 record, u32 field_offset);
/* generated wrapper: GetNaviStatsHword calls its typed function get_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsHword_battle_initChipSelectState(u32 record, u32 field_offset) {
    return get_navi_stats_hword(record, field_offset);
}

enum {
    CHIP_SELECT_STATE_SIZE = 0x64,
    CHIP_SELECT_NAVI_INDEX = 1,
    CHIP_SELECT_NAVI_STAT = oNaviStats_MaxHP,

    FIRST_LIST_SLOTS = 3,
    SECOND_LIST_SLOTS = 6,
    SLOT_EMPTY = 0xFF,

    INITIAL_UNK_04 = 0x4C,
    INITIAL_UNK_44 = 0x4B,
    UNSET_BYTE = 0xFF,
    INITIAL_UNK_09 = 4,
    INITIAL_UNK_0A = 5,
    INITIAL_UNK_0B = 5,
    INITIAL_UNK_27 = 0x1F,
    INITIAL_UNK_0E = 0x99,
    INITIAL_UNK_29 = 10
};

/* Reset the battle chip select (Custom screen) state block to its starting values. */
void init_chip_select_state(ChipSelectState *state) {
    call_ZeroFillByWord_battle_initChipSelectState((uintptr_t)state, CHIP_SELECT_STATE_SIZE);

    ChipSelectState *select = state;

    select->unk_04 = INITIAL_UNK_04;
    select->unk_44 = INITIAL_UNK_44;
    select->unk_05 = UNSET_BYTE;
    select->unk_07 = UNSET_BYTE;
    select->unk_18 = 0;
    select->unk_19 = 0;
    select->unk_08 = 0;
    select->unk_09 = INITIAL_UNK_09;
    select->unk_0A = INITIAL_UNK_0A;
    select->unk_0B = INITIAL_UNK_0B;
    select->unk_0C = 1;
    select->unk_0D = 0;
    select->unk_26 = 0;
    select->unk_12 = UNSET_BYTE;
    select->unk_27 = INITIAL_UNK_27;
    select->unk_28 = 0;
    select->unk_0E = INITIAL_UNK_0E;

    /* The navi's max HP seeds three halfword fields. */
    u32 max_hp = call_GetNaviStatsHword_battle_initChipSelectState(CHIP_SELECT_NAVI_INDEX, CHIP_SELECT_NAVI_STAT);
    select->hp_40 = max_hp;
    select->hp_42 = max_hp;
    select->hp_3E = max_hp;

    select->unk_2C = 0;
    select->unk_29 = INITIAL_UNK_29;
    select->unk_2D = 0;

    /* Mark both slot lists as empty. */
    for (u32 i = 0; i < FIRST_LIST_SLOTS; i++) {
        select->first_slots[i] = SLOT_EMPTY;
    }
    for (u32 i = 0; i < SECOND_LIST_SLOTS; i++) {
        select->second_slots[i] = SLOT_EMPTY;
    }
}

/* battle_initChipSelectState(r0 = state block); r4 is left as on entry */
Next battle_initChipSelectState(void) {
    init_chip_select_state(G(ChipSelectState, R0));
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsAddr ── */
/* GetBattleNaviStatsAddr: returns the address of a navi's stats entry.
 * The index is multiplied by the entry size and offset by the table base.
 * The flags come from the final add (scaled + base), as in the original. */

NaviStatsAddr navi_stats_addr(u32 navi_index) {
    NaviStatsAddr s;
    s.entry_offset = navi_index * sizeof(NaviStats);
    s.table_base = A_eBattleNaviStats0;
    s.entry_address = (u8 *)&eBattleNaviStats0 + s.entry_offset;
    return s;
}

/* GetBattleNaviStatsAddr(r0 = index) -> r0 = entry address, r1 = table base */
Next GetBattleNaviStatsAddr(void) {
    NaviStatsAddr s = navi_stats_addr(R0);
    R0 = (u32)(uintptr_t)s.entry_address;
    R1 = s.table_base;
    SET_FLAGS_ADD(s.entry_offset, s.table_base);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStats203CB10Addr ── */
/*
 * GetBattleNaviStats203CB10Addr: Returns the address of one entry in the battle navi stats table at
 * eBattleNaviStats203CB10. It multiplies the index by the entry size and adds the table base.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013690-080136A0
 * THUMB, bn6f asm00_2.s:11432). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetBattleNaviStats203CB10Addr_typed) */
static Next L_GetBattleNaviStats203CB10Addr(void) {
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
    /* 08013690: mov r1, #oNaviStats_Size */
    r1 = oNaviStats_Size;
    /* 08013692: mul r0, r1 */
    r0 = r0 * r1;
    /* 08013694: ldr r1, off_801369C // =eBattleNaviStats203CB10 */
    r1 = A_eBattleNaviStats203CB10;
    /* 08013696: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08013698: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 GetBattleNaviStats203CB10Addr_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_GetBattleNaviStats203CB10Addr);
    LR = return_address;
    return R0;
}

/*
 * GetBattleNaviStats203CB10Addr(r0 = a0) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next GetBattleNaviStats203CB10Addr(void) {
    R0 = GetBattleNaviStats203CB10Addr_typed(R0);
    return DONE;
}

/* ── GetBattleNaviStats2034A60Addr ── */
/* Address of the NaviStats record with the given index in the battle table.
 * Returns eBattleNaviStats2034A60 + index * sizeof(NaviStats). */
u32 battle_navi_stats_addr(u32 index) {
    return A_eBattleNaviStats2034A60 + index * sizeof(NaviStats);
}

/* GetBattleNaviStats2034A60Addr(r0 = record index) -> r0 (address of that record) */
Next GetBattleNaviStats2034A60Addr(void) {
    R0 = battle_navi_stats_addr(R0);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline u8 *call_GetBattleNaviStatsAddr_SetBattleNaviStatsByte(u32 navi_index) {
    return navi_stats_addr(navi_index).entry_address;
}

/* Store the low byte of `value` at byte offset `offset` inside the NaviStats block
 * for the given alliance. The original's pop restores r6 and r7 to their entry
 * values, so this routine leaves them alone. */
void store_navi_stats_byte(u32 alliance, u32 offset, u32 value) {
    u8 *stats = call_GetBattleNaviStatsAddr_SetBattleNaviStatsByte(alliance);
    stats[offset] = value;
}

/* SetBattleNaviStatsByte(r0 = alliance, r1 = offset, r2 = value) */
Next SetBattleNaviStatsByte(void) {
    store_navi_stats_byte(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsHword ── */
/*
 * SetBattleNaviStatsHword: Writes a 16-bit value into a field of one navi's battle stats block. The navi is
 * chosen by the first argument, the field offset comes from the second, and the value from the third.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080136BE-080136CC
 * THUMB, bn6f asm00_2.s:11475). Contract: inputs r0 r1 r2 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is SetBattleNaviStatsHword_typed) */
static Next L_SetBattleNaviStatsHword(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r6 = R6, r7 = R7, lr = LR;
    /* 080136BE: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080136C0: mov r6, r1 */
    r6 = r1;
    /* 080136C2: mov r7, r2 */
    r7 = r2;
    /* 080136C4: bl GetBattleNaviStatsAddr // (alliance: bool) -> * NaviStats */
    {
        SYNC_SNAP(R2, R6, R7) LR = (u32)0x80136C8 | 1u;
        CALL_LEAF(GetBattleNaviStatsAddr, 0x80136C8);
        SYNC_CHECK(0x80136C8, R2, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80136C8);
    }
    /* 080136C8: strh r7, [r0,r6] */
    ST16(r0 + r6, r7);
    /* 080136CA: pop {r6,r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, and LR is kept as GUEST_CALL keeps it
 */
static void SetBattleNaviStatsHword_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_SetBattleNaviStatsHword);
    LR = return_address;
}

/*
 * SetBattleNaviStatsHword(r0 = a0, r1 = a1, r2 = a2) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next SetBattleNaviStatsHword(void) {
    SetBattleNaviStatsHword_typed(R0, R1, R2);
    return DONE;
}

/* ── GetBattleNaviStatsByte ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);

/* A byte of a Navi's stats, with the parts of the table address computation
 * that the original leaves behind for its caller. */

/* Reads the byte at `offset` within the NaviStats record for `alliance`. The
 * offset is chosen by the caller at run time, so there is no field name for it;
 * the record is indexed as bytes. */
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset) {
    NaviStatsAddr entry = navi_stats_addr(alliance);

    u8 *stats = entry.entry_address;
    return (NaviStatsByte){stats[offset], entry.entry_offset, entry.table_base};
}

/* Returns one byte of a Navi's stats block. */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return read_navi_stats_byte(alliance, offset).value;
}

/* Adapter: alliance and offset arrive in the first two argument registers, the stats byte is returned
 * in the first. */
Next GetBattleNaviStatsByte(void) {
    NaviStatsByte read = read_navi_stats_byte(R0, R1);
    R0 = read.value;
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsSignedByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline s8 *call_GetBattleNaviStatsAddr(u32 navi_index) {
    return G(s8, navi_stats_addr(navi_index).entry_address);
}

/* Read one signed byte from a NaviStats record.
 * r0 selects which alliance record GetBattleNaviStatsAddr returns,
 * r1 is the byte offset within that record. The value is sign-extended.
 * The original borrows r6 only as scratch and restores it with the pop,
 * so r6 ends the call exactly as it began. */
s32 get_navi_stats_s8(u32 alliance, u32 offset) {
    s8 *stats = call_GetBattleNaviStatsAddr(alliance);
    return stats[offset];
}

/* GetBattleNaviStatsSignedByte(r0 = alliance, r1 = offset) -> r0 */
Next GetBattleNaviStatsSignedByte(void) {
    R0 = (u32)get_navi_stats_s8(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsHword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline const u16 *call_GetBattleNaviStatsAddr_GetBattleNaviStatsHword(u32 navi_index) {
    return G(u16, navi_stats_addr(navi_index).entry_address);
}

/* Read the battle Navi stat selected by its byte offset. */
u32 get_navi_stats_hword_GetBattleNaviStatsHword(u32 alliance, u32 offset) {
    const u16 *stats = call_GetBattleNaviStatsAddr_GetBattleNaviStatsHword(alliance);
    return stats[offset >> 1];
}

/* GetBattleNaviStatsHword(r0 = alliance, r1 = offset) -> r0 */
Next GetBattleNaviStatsHword(void) {
    R0 = get_navi_stats_hword_GetBattleNaviStatsHword(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SetNaviStatsByte ── */
/* Writes `value` into a navi-stats record at byte offset `field`.
 * `flag` is normalized to 0 or 1 and selects which record is used.
 * Returns that record's address. */
u32 set_navi_stats_byte(u32 flag, u32 field, u8 value) {
    NaviStats *record = &eToolkit.NaviStatsPtr[flag != 0];
    /* the caller picks the field at run time, so the record is written as bytes */
    u8 *record_bytes = (u8 *)record;
    record_bytes[field] = value;
    return (uintptr_t)record;
}

Next SetNaviStatsByte(void) {
    set_navi_stats_byte(R0, R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsByte ── */

/* Select MegaMan's stats or the second Navi's stats and read the requested byte. */
NaviStatsLookup navi_stats_lookup_GetNaviStatsByte(u32 record_flag, u32 field_offset) {
    NaviStatsLookup lookup;
    u32 record_index;

    if (record_flag != 0) {
        record_index = 1;
    } else {
        record_index = 0;
    }

    lookup.record = &eToolkit.NaviStatsPtr[record_index];
    lookup.value = ((const u8 *)lookup.record)[field_offset];
    return lookup;
}

Next GetNaviStatsByte(void) {
    NaviStatsLookup lookup = navi_stats_lookup_GetNaviStatsByte(R0, R1);
    R0 = lookup.value;
    R3 = (uintptr_t)lookup.record;
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsByte_8013718 ── */
/*
 * GetNaviStatsByte_8013718: Reads one byte field from a NaviStats entry, choosing slot 0 or slot 1 from the
 * toolkit's NaviStats table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013718-0801372C
 * THUMB, bn6f asm00_2.s:11566). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetNaviStatsByte_8013718_typed) */
static Next L_GetNaviStatsByte_8013718(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r10 = R10, lr = LR;
    /* 08013718: cmp r0, #0 */
    if (r0 == 0) {
        goto L_0801371E;
    }
    /* 0801371A: beq loc_801371E */
    /* 0801371C: mov r0, #1 */
    r0 = 1;
L_0801371E:;
    /* 0801371E: mov r3, #oNaviStats_Size */
    r3 = oNaviStats_Size;
    /* 08013720: mul r0, r3 */
    r0 = r0 * r3;
    /* 08013722: mov r3, r10 */
    r3 = r10;
    /* 08013724: ldr r3, [r3,#oToolkit_NaviStatsPtr] */
    r3 = LD32(r3 + oToolkit_NaviStatsPtr);
    /* 08013726: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 08013728: ldrb r0, [r3,r1] */
    r0 = LD8(r3 + r1);
    /* 0801372A: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void GetNaviStatsByte_8013718_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_GetNaviStatsByte_8013718);
    LR = return_address;
}

/*
 * GetNaviStatsByte_8013718(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next GetNaviStatsByte_8013718(void) {
    GetNaviStatsByte_8013718_typed(R0, R1);
    return DONE;
}

/* ── SetNaviStatsHword ── */
/*
 * SetNaviStatsHword: Writes one halfword field into a NaviStats entry, choosing slot 0 or slot 1 from the
 * toolkit's NaviStats table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801372C-08013740
 * THUMB, bn6f asm00_2.s:11583). Contract: inputs r0 r1 r2 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is SetNaviStatsHword_typed) */
static Next L_SetNaviStatsHword(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r10 = R10, lr = LR;
    /* 0801372C: cmp r0, #0 */
    if (r0 == 0) {
        goto L_08013732;
    }
    /* 0801372E: beq loc_8013732 */
    /* 08013730: mov r0, #1 */
    r0 = 1;
L_08013732:;
    /* 08013732: mov r3, #oNaviStats_Size */
    r3 = oNaviStats_Size;
    /* 08013734: mul r0, r3 */
    r0 = r0 * r3;
    /* 08013736: mov r3, r10 */
    r3 = r10;
    /* 08013738: ldr r3, [r3,#oToolkit_NaviStatsPtr] */
    r3 = LD32(r3 + oToolkit_NaviStatsPtr);
    /* 0801373A: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0801373C: strh r2, [r3,r1] */
    ST16(r3 + r1, r2);
    /* 0801373E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, and LR is kept as GUEST_CALL keeps it
 */
static void SetNaviStatsHword_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_SetNaviStatsHword);
    LR = return_address;
}

/*
 * SetNaviStatsHword(r0 = a0, r1 = a1, r2 = a2) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next SetNaviStatsHword(void) {
    SetNaviStatsHword_typed(R0, R1, R2);
    return DONE;
}

/* ── GetNaviStatsHword ── */
/* Any nonzero selector chooses the second Navi stats record. */
u32 get_navi_stats_hword(u32 record, u32 field_offset) {
    if (record != 0) {
        record = 1;
    }

    NaviStats *stats = &eToolkit.NaviStatsPtr[record];
    const u8 *fields = (const u8 *)stats;
    u16 value;
    __builtin_memcpy(&value, &fields[field_offset], sizeof(value));
    return value;
}

Next GetNaviStatsHword(void) {
    R0 = get_navi_stats_hword(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsByte_AllianceFromBattleObject ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);

/* Store `value` in byte `offset` of the NaviStats entry that belongs to the battle
 * object's alliance. Returns where that entry was found. */
NaviStatsAddr write_navi_stats_byte(BattleObject *battle_object, u32 offset, u8 value) {
    NaviStatsAddr navi = navi_stats_addr(battle_object->Alliance);
    navi.entry_address[offset] = value;
    return navi;
}

/* Set one byte of the NaviStats of the navi that a battle object represents. */
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value) {
    write_navi_stats_byte(battle_object, offset, value);
}

/* SetBattleNaviStatsByte_AllianceFromBattleObject(r1 = offset, r2 = value, r5 = battle object) */
Next SetBattleNaviStatsByte_AllianceFromBattleObject(void) {
    NaviStatsAddr navi = write_navi_stats_byte(G(BattleObject, R5), R1, (u8)R2);
    R1 = navi.table_base;
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsHword_AllianceFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);

/* Write one halfword field of the NaviStats belonging to the battle object's side
 * (its alliance picks which navi's stats are changed). */
void set_navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset, u16 value) {
    u16 *stat_halfwords = (u16 *)navi_stats_addr(battle_object->Alliance).entry_address;

    /* The caller chooses the field by its byte offset in NaviStats. The halfword store
     * ignores the lowest offset bit, and an offset with the top bit set reaches backwards. */
    stat_halfwords[(s32)stat_offset >> 1] = value;
}

/* SetBattleNaviStatsHword_AllianceFromBattleObject(r5 = battle object,
 *                                                  r1 = NaviStats field offset,
 *                                                  r2 = value)
 * r6 and r7 are left as they were on entry. */
Next SetBattleNaviStatsHword_AllianceFromBattleObject(void) {
    set_navi_stats_hword_for_object(G(BattleObject, R5), R1, (u16)R2);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsByte_AllianceFromBattleObject ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);

/* Read one stat byte from the NaviStats block of the side the battle object
 * belongs to (its alliance selects whose stats are used). */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset) {
    NaviStatsAddr naviStats = navi_stats_addr(battleObject->Alliance);
    AllianceNaviStat stat;

    stat.value = naviStats.entry_address[statOffset];
    stat.stats_table = naviStats.table_base;
    return stat;
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset) {
    return read_alliance_navi_stat(battleObject, statOffset).value;
}

/* GetBattleNaviStatsByte_AllianceFromBattleObject(r5 = *BattleObject, r1 = statOffset) -> r0 = stat byte, r1 = stats table address */
Next GetBattleNaviStatsByte_AllianceFromBattleObject(void) {
    AllianceNaviStat stat = read_alliance_navi_stat(G(BattleObject, R5), R1);
    R0 = stat.value;
    R1 = stat.stats_table;
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsByte_AllianceFromBattleObject_8013782 ── */
/*
 * GetBattleNaviStatsByte_AllianceFromBattleObject_8013782
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013782-08013790
 * THUMB, bn6f asm00_2.s:11660). Contract: inputs r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetBattleNaviStatsByte_AllianceFromBattleObject_8013782_typed) */
static Next L_GetBattleNaviStatsByte_AllianceFromBattleObject_8013782(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r6 = R6, lr = LR;
    /* 08013782: push {r6,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, lr);
    }
    /* 08013784: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 08013786: mov r6, r1 */
    r6 = r1;
    /* 08013788: bl GetBattleNaviStatsAddr // (alliance: bool) -> * NaviStats */
    {
        R0 = r0;
        SYNC_SNAP(R5, R6) LR = (u32)0x801378C | 1u;
        CALL_LEAF(GetBattleNaviStatsAddr, 0x801378C);
        SYNC_CHECK(0x801378C, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801378C);
    }
    /* 0801378C: ldrb r0, [r0,r6] */
    r0 = LD8(r0 + r6);
    /* 0801378E: pop {r6,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void GetBattleNaviStatsByte_AllianceFromBattleObject_8013782_typed(u32 a1, u32 a5) {
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_GetBattleNaviStatsByte_AllianceFromBattleObject_8013782);
    LR = return_address;
}

/*
 * GetBattleNaviStatsByte_AllianceFromBattleObject_8013782(r1 = a1, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next GetBattleNaviStatsByte_AllianceFromBattleObject_8013782(void) {
    GetBattleNaviStatsByte_AllianceFromBattleObject_8013782_typed(R1, R5);
    return DONE;
}

/* ── GetBattleNaviStatsHword_AllianceFromBattleObject ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);

/* A stat read from a navi's stats block, with the lookup values behind its address. */

/* Look up the stats block of the battle object's alliance and read the 16-bit
 * stat at byte offset `stat_offset` within it. */
AllianceStatHword look_up_navi_stat_hword(BattleObject *battle_object, u32 stat_offset) {
    NaviStatsAddr stats = navi_stats_addr(battle_object->Alliance);
    u16 *stat = (u16 *)&stats.entry_address[stat_offset];
    return (AllianceStatHword){*stat, stats.table_base, stats.entry_offset};
}

/* Read the 16-bit NaviStats field at byte offset `stat_offset` within the
 * stats block of the battle object's alliance. */
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset) {
    return look_up_navi_stat_hword(battle_object, stat_offset).value;
}

Next GetBattleNaviStatsHword_AllianceFromBattleObject(void) {
    AllianceStatHword lookup = look_up_navi_stat_hword(G(BattleObject, R5), R1);
    R0 = lookup.value;
    RETURN_TO_CALLER();
}

/* ── SetCurPETNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsByte(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Navi stat record addressed by a PET-navi index: the scaled index and the record's address. */

/* Look up the current PET navi's stats record and store one byte at the given offset into it.
 * Returns the addresses involved so the adapter can set the flags and registers. */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value) {
    NaviStatsSlot slot;
    u32 navi_index = call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsByte(navi_arg);
    NaviStats *records = eToolkit.NaviStatsPtr;

    slot.scaled = navi_index * sizeof(NaviStats);
    slot.base = (uintptr_t)records;
    /* the record as raw bytes: the caller chooses which one to set */
    slot.entry = (u8 *)&records[navi_index];
    slot.entry[offset] = value;
    return slot;
}

/* SetCurPETNaviStatsByte: the navi arg, byte offset and value arrive as the adapter's inputs;
 * the toolkit is always A_eToolkit.
 * Outputs: the scaled index, the record address, and flags from base + scaled.
 * The offset and value are preserved. */
Next SetCurPETNaviStatsByte(void) {
    NaviStatsSlot slot = store_cur_pet_navi_stats_byte(R0, R1, (u8)R2);
    R3 = (u32)(uintptr_t)slot.entry;
    RETURN_TO_CALLER();
}

/* ── GetCurPETNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* GetCurPETNaviStatsByte: returns the byte at byte_offset inside the NaviStats entry
 * of the PET's current navi, along with the entry address and the operands of the
 * final table + entry_offset addition, which set the condition flags. */

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset) {
    NaviStatsByteResult res;

    /* The index lookup runs first and may change memory, so the table pointer is read after it. */
    u32 stats_index = call_GetNaviStatsIndexGivenCurPETNavi(pet_navi);
    NaviStats *stats_table = eToolkit.NaviStatsPtr;
    NaviStats *stats = &stats_table[stats_index];
    /* The caller picks the field by its byte position, so view the entry as bytes. */
    const u8 *stats_bytes = (const u8 *)stats;

    res.entry_offset = stats_index * sizeof(NaviStats);
    res.table = (uintptr_t)stats_table;
    res.entry = (uintptr_t)stats;
    res.value = stats_bytes[byte_offset];
    return res;
}

/* GetCurPETNaviStatsByte(navi arg, byte offset) -> value, entry address, flags */
Next GetCurPETNaviStatsByte(void) {
    NaviStatsByteResult res = find_curpet_navi_stats_byte(R0, R1);
    R0 = res.value;
    R3 = res.entry;
    SET_FLAGS_ADD(res.table, res.entry_offset);
    RETURN_TO_CALLER();
}

/* ── GetCurPetNaviStatsSignedByte ── */
/*
 * GetCurPetNaviStatsSignedByte: Reads one signed byte from the stats of the currently selected PET navi. The
 * byte offset comes in r1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080137CE-080137E6
 * THUMB, bn6f asm00_2.s:11725). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetCurPetNaviStatsSignedByte_typed) */
static Next L_GetCurPetNaviStatsSignedByte(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r10 = R10, lr = LR;
    /* 080137CE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080137D0: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 080137D2: bl GetNaviStatsIndexGivenCurPETNavi // (int idx) -> bool8 */
    {
        SYNC_SNAP(R3, R10) LR = (u32)0x80137D6 | 1u;
        CALL_LEAF(GetNaviStatsIndexGivenCurPETNavi, 0x80137D6);
        SYNC_CHECK(0x80137D6, R3, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80137D6);
    }
    /* 080137D6: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 080137D8: mov r3, #oNaviStats_Size */
    r3 = oNaviStats_Size;
    /* 080137DA: mul r0, r3 */
    r0 = r0 * r3;
    /* 080137DC: mov r3, r10 */
    r3 = r10;
    /* 080137DE: ldr r3, [r3,#oToolkit_NaviStatsPtr] */
    r3 = LD32(r3 + oToolkit_NaviStatsPtr);
    /* 080137E0: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 080137E2: ldrsb r0, [r3,r1] */
    r0 = LDS8(r3 + r1);
    /* 080137E4: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void GetCurPetNaviStatsSignedByte_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_GetCurPetNaviStatsSignedByte);
    LR = return_address;
}

/*
 * GetCurPetNaviStatsSignedByte(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next GetCurPetNaviStatsSignedByte(void) {
    GetCurPetNaviStatsSignedByte_typed(R0, R1);
    return DONE;
}

/* ── SetCurPETNaviStatsHword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsHword(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Result of locating a PET navi's stats entry: the byte offset of the entry
 * within the stats table, the table base, and the resulting entry address. */

/* Store the low halfword of value at field_offset inside the current PET navi's stats entry.
 * Returns the entry's offset and addresses, which the original leaves behind for its caller. */
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value) {
    NaviStatsEntryAddr loc;

    u32 navi_index = call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsHword(navi);
    NaviStats *stats_table = eToolkit.NaviStatsPtr;
    NaviStats *entry = &stats_table[navi_index];

    loc.byte_offset = navi_index * sizeof(NaviStats);
    loc.stats_base = (uintptr_t)stats_table;
    loc.entry_addr = (uintptr_t)entry;

    /* the caller chooses which field, as a byte offset into the entry */
    u8 *entry_bytes = (u8 *)entry;
    *(u16 *)&entry_bytes[field_offset] = value;
    return loc;
}

Next SetCurPETNaviStatsHword(void) {
    NaviStatsEntryAddr loc = set_cur_pet_navi_stats_hword(R0, R1, R2);
    R3 = loc.entry_addr;
    RETURN_TO_CALLER();
}

/* ── GetCurPETNaviStatsHword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_GetCurPETNaviStatsHword(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Result of get_cur_pet_navi_stats_hword: the stat value and the address of the
 * selected navi's stats entry. */

/* Reads the u16 stat at byte offset which_stat in the stats entry of the navi
 * currently selected on the PET. */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat) {
    NaviStatHword result;
    u32 navi_index = call_GetNaviStatsIndexGivenCurPETNavi_GetCurPETNaviStatsHword(which_navi);
    NaviStats *entry = &eToolkit.NaviStatsPtr[navi_index];
    /* the caller picks the stat by its byte offset within the entry */
    const u16 *stat = (const u16 *)&((const u8 *)entry)[which_stat];

    result.entry_addr = (uintptr_t)entry;
    result.value = *stat;
    return result;
}

/* GetCurPETNaviStatsHword: which_navi and which_stat come in; the stat value
 * and the entry address go out. */
Next GetCurPETNaviStatsHword(void) {
    NaviStatHword lookup = get_cur_pet_navi_stats_hword(R0, R1);
    R0 = lookup.value;
    R3 = lookup.entry_addr;
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStats203CB10Byte ── */
/*
 * GetBattleNaviStats203CB10Byte: Returns one byte from a NaviStats record in the 203CB10 battle table, at the
 * byte offset given in r1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013816-08013822
 * THUMB, bn6f asm00_2.s:11789). Contract: inputs r0 r1 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetBattleNaviStats203CB10Byte_typed) */
static Next L_GetBattleNaviStats203CB10Byte(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, lr = LR;
    /* 08013816: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08013818: mov r4, r1 */
    r4 = r1;
    /* 0801381A: bl GetBattleNaviStats203CB10Addr */
    {
        SYNC_SNAP(R4) LR = (u32)0x801381E | 1u;
        CALL_LEAF(GetBattleNaviStats203CB10Addr, 0x801381E);
        SYNC_CHECK(0x801381E, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801381E);
    }
    /* 0801381E: ldrb r0, [r0,r4] */
    r0 = LD8(r0 + r4);
    /* 08013820: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 GetBattleNaviStats203CB10Byte_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_GetBattleNaviStats203CB10Byte);
    LR = return_address;
    return R0;
}

/*
 * GetBattleNaviStats203CB10Byte(r0 = a0, r1 = a1) -> r0. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next GetBattleNaviStats203CB10Byte(void) {
    R0 = GetBattleNaviStats203CB10Byte_typed(R0, R1);
    return DONE;
}

/* ── GetBattleNaviStats203CB10Hword ── */
/*
 * GetBattleNaviStats203CB10Hword: Returns one halfword (16-bit value) from a NaviStats record in the 203CB10
 * battle table, at the offset given in r1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013822-0801382E
 * THUMB, bn6f asm00_2.s:11800). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetBattleNaviStats203CB10Hword_typed) */
static Next L_GetBattleNaviStats203CB10Hword(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, lr = LR;
    /* 08013822: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08013824: mov r4, r1 */
    r4 = r1;
    /* 08013826: bl GetBattleNaviStats203CB10Addr */
    {
        SYNC_SNAP(R4) LR = (u32)0x801382A | 1u;
        CALL_LEAF(GetBattleNaviStats203CB10Addr, 0x801382A);
        SYNC_CHECK(0x801382A, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801382A);
    }
    /* 0801382A: ldrh r0, [r0,r4] */
    r0 = LD16(r0 + r4);
    /* 0801382C: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void GetBattleNaviStats203CB10Hword_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_GetBattleNaviStats203CB10Hword);
    LR = return_address;
}

/*
 * GetBattleNaviStats203CB10Hword(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next GetBattleNaviStats203CB10Hword(void) {
    GetBattleNaviStats203CB10Hword_typed(R0, R1);
    return DONE;
}

/* ── GetBattleNaviStats2034A60Byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_navi_stats_addr(u32 index);
/* generated wrapper: GetBattleNaviStats2034A60Addr calls its typed function battle_navi_stats_addr directly (C values, no guest registers) */
static inline NaviStats *call_GetBattleNaviStats2034A60Addr_GetBattleNaviStats2034A60Byte(u32 index) {
    return G(NaviStats, battle_navi_stats_addr(index));
}

/* Returns one byte of the battle-side NaviStats record number `record_index`,
 * at byte position `offset` within the record. */
u32 get_navi_stats_2034a60_byte(u32 record_index, u32 offset) {
    NaviStats *stats = call_GetBattleNaviStats2034A60Addr_GetBattleNaviStats2034A60Byte(record_index);
    const u8 *stats_bytes = (const u8 *)stats; /* the caller picks which stat by its offset */
    return stats_bytes[offset];
}

/* GetBattleNaviStats2034A60Byte: record index and byte offset in, that byte of the record out. */
Next GetBattleNaviStats2034A60Byte(void) {
    R0 = get_navi_stats_2034a60_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStats2034A60Hword ── */
/*
 * GetBattleNaviStats2034A60Hword: Reads one 16 bit value from a battle navi stats record. It takes the record
 * address from the table getter and loads the halfword at the offset passed in r1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801383A-08013846
 * THUMB, bn6f asm00_2.s:11822). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is GetBattleNaviStats2034A60Hword_typed) */
static Next L_GetBattleNaviStats2034A60Hword(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR;
    /* 0801383A: push {r6,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, lr);
    }
    /* 0801383C: mov r6, r1 */
    r6 = r1;
    /* 0801383E: bl GetBattleNaviStats2034A60Addr */
    {
        SYNC_SNAP(R6) LR = (u32)0x8013842 | 1u;
        CALL_LEAF(GetBattleNaviStats2034A60Addr, 0x8013842);
        SYNC_CHECK(0x8013842, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8013842);
    }
    /* 08013842: ldrh r0, [r0,r6] */
    r0 = LD16(r0 + r6);
    /* 08013844: pop {r6,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void GetBattleNaviStats2034A60Hword_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_GetBattleNaviStats2034A60Hword);
    LR = return_address;
}

/*
 * GetBattleNaviStats2034A60Hword(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next GetBattleNaviStats2034A60Hword(void) {
    GetBattleNaviStats2034A60Hword_typed(R0, R1);
    return DONE;
}

/* ── initNaviStats203CCE0_8013846 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddrResult navi_stats_addr_of(u32 index);
/* generated wrapper: GetNaviStats203CCE0Addr calls its typed function navi_stats_addr_of directly (C values, no guest registers) */
static inline u32 call_GetNaviStats203CCE0Addr_initNaviStats203CCE0_8013846(u32 index) {
    return (u32)(uintptr_t)navi_stats_addr_of(index).addr;
}

void init_navi_stats(NaviStats *stats);
/* generated wrapper: initNaviStats_WithDefaultStatsMaybe_8013438 calls its typed function init_navi_stats directly (C values, no guest registers) */
static inline void call_initNaviStats_WithDefaultStatsMaybe_8013438_initNaviStats203CCE0_8013846(u32 stats) {
    init_navi_stats(G(NaviStats, stats));
}

/* initNaviStats203CCE0_8013846 (08013846-08013854): look up the default NAVI stats
 * block (index 0) and initialize it with the default stats. The second call
 * leaves r3 as its own result, and the adapter does not touch it. */
void init_default_navi_stats(void) {
    u32 stats_addr = call_GetNaviStats203CCE0Addr_initNaviStats203CCE0_8013846(0);
    call_initNaviStats_WithDefaultStatsMaybe_8013438_initNaviStats203CCE0_8013846(stats_addr);
}

Next initNaviStats203CCE0_8013846(void) {
    init_default_navi_stats();
    RETURN_TO_CALLER();
}

/* ── GetNaviStats203CCE0Addr ── */
/* Address of the NaviStats entry for the given index: index * sizeof(NaviStats) + eNaviStats203CCE0.
 * Returns both the product and the final address, because the original's last
 * flag-setting instruction is the ADD, so the flags come from product + base. */

NaviStatsAddrResult navi_stats_addr_of(u32 index) {
    NaviStatsAddrResult result;
    /* The table is an array of NaviStats records, so the record size is the struct size. */
    result.product = index * sizeof(NaviStats);
    result.addr = eNaviStats203CCE0 + result.product;
    return result;
}

Next GetNaviStats203CCE0Addr(void) {
    NaviStatsAddrResult result = navi_stats_addr_of(R0);
    R0 = (u32)(uintptr_t)result.addr;
    RETURN_TO_CALLER();
}

/* ── SetNaviStats203CCE0Byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddrResult navi_stats_addr_of(u32 index);
/* generated wrapper: GetNaviStats203CCE0Addr calls its typed function navi_stats_addr_of directly (C values, no guest registers) */
static inline u8 *call_GetNaviStats203CCE0Addr_SetNaviStats203CCE0Byte(u32 index) {
    return navi_stats_addr_of(index).addr;
}

/* Store one byte at `offset` into the NAVI stats block. The block address
 * comes from GetNaviStats203CCE0Addr(0). */
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value) {
    u8 *block = call_GetNaviStats203CCE0Addr_SetNaviStats203CCE0Byte(0);
    block[offset] = value;
}

/* SetNaviStats203CCE0Byte(r1 = offset, r2 = value). The original restores r6/r7
 * from the stack, and the lookup leaves r0, r1 and the flags as the original does,
 * so the adapter only performs the store. */
Next SetNaviStats203CCE0Byte(void) {
    store_navi_stats_byte_SetNaviStats203CCE0Byte(R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── SetNaviStats203CCE0Hword ── */
NaviStatsAddrResult navi_stats_addr_of(u32 index);

/* Write a 16-bit navi stat at a byte offset into the first record of the 203CCE0 navi stats table.
 * The write is halfword-aligned: the low bit of the address is ignored. */
void store_navi_stats_hword(u32 offset, u16 value) {
    NaviStatsAddrResult record = navi_stats_addr_of(0);
    /* the record address is only available as a u32 */
    u8 *field = record.addr + offset;
    *(u16 *)(field - ((uintptr_t)field & 1)) = value;
}

/* SetNaviStats203CCE0Hword(r1 = offset, r2 = value); r6/r7 are restored by the original's pop. */
Next SetNaviStats203CCE0Hword(void) {
    store_navi_stats_hword(R1, (u16)R2);
    RETURN_TO_CALLER();
}

/* ── GetNaviStats203CCE0Byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddrResult navi_stats_addr_of(u32 index);
/* generated wrapper: GetNaviStats203CCE0Addr calls its typed function navi_stats_addr_of directly (C values, no guest registers) */
static inline u8 *call_GetNaviStats203CCE0Addr(u32 index) {
    return navi_stats_addr_of(index).addr;
}

/* Read one byte from the table at the address returned by GetNaviStats203CCE0Addr,
 * at byte offset `index`. */
u32 navi_stats_203cce0_byte(u32 index) {
    u8 *table = call_GetNaviStats203CCE0Addr(0);
    return table[index];
}

/* GetNaviStats203CCE0Byte(r1 = index) -> r0 */
Next GetNaviStats203CCE0Byte(void) {
    R0 = navi_stats_203cce0_byte(R1);
    RETURN_TO_CALLER();
}
