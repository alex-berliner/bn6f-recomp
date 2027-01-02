/*
 * overworld/inventory.c
 * Key items, zenny, bug frags, NaviCust programs and the HP of the current navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── keyItems_ResetInventoryAndGrantScenarioItems_803CD74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_keyItems_ResetInventoryAndGrantScenarioItems_803CD74(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void remove_key_item_and_give(u32 item_index, u32 r1);

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74: 0803CD74-0803CD98 THUMB, bn6f asm03_1_1.s:8931
 *
 * Clears the key item inventory, then grants two scenario items:
 * the scenario starter item x4, then key item 0 x1.
 *
 * The first two working values leave the function with their entry values.
 */

#define KEY_ITEMS_BUFFER_BYTES 0x190

enum {
    KEY_ITEM_SCENARIO_STARTER = 0x75,
    STARTER_KEY_ITEM_COUNT = 4,
    SECOND_KEY_ITEM_COUNT = 1,
};

KeyItemsResetResult keyItems_ResetAndGrantScenarioItems(u32 workPtr, u32 workIndex, u32 auxPtr, u32 listPtr,
                                                        u32 listEnd) {
    /* Clear the whole key item inventory buffer. */
    u32 keyItemsBuffer = (uintptr_t)eToolkit.KeyItemsPtr;
    call_ZeroFillByWord_keyItems_ResetInventoryAndGrantScenarioItems_803CD74(keyItemsBuffer, KEY_ITEMS_BUFFER_BYTES);

    /* Grant the scenario starter key item, quantity 4. */
    remove_key_item_and_give(KEY_ITEM_SCENARIO_STARTER, STARTER_KEY_ITEM_COUNT);

    /* Grant key item 0, quantity 1. */
    remove_key_item_and_give(0, SECOND_KEY_ITEM_COUNT);

    /* The first two working values are restored to their entry values by the original. */
    KeyItemsResetResult out = {
        .workPtr = workPtr,
        .workIndex = workIndex,
        .auxPtr = auxPtr,
        .toolkit = A_eToolkit,
        .listPtr = listPtr,
        .listEnd = listEnd,
    };
    return out;
}

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74 (THUMB entry point) */
Next keyItems_ResetInventoryAndGrantScenarioItems_803CD74(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    KeyItemsResetResult res = keyItems_ResetAndGrantScenarioItems(R5, R7, R9, R11, R12);
    /* The other outputs stay as the item grants left them. */
    R5 = res.workPtr, R7 = res.workIndex;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── GiveItem ── */
void copy_byte_xor6f_to_toolkit_buffer(u32 index);
NaviReloadLeftovers reload_navi_stats(u32 bug_value);
void add_navi_hp_stat(u32 amount, u32 item_id);
KeyItemStatUpdate update_navi_stat_byte9_from_key_items(void);

enum {
    ITEM_ADDED = 0,
    ITEM_ALREADY_FULL = 1,
    ITEM_FILLED_UP = 2,       /* more were given than there was room for */
    ITEM_STATS_RELOAD = 0x71, /* the Navi's stats depend on this one */
    ITEM_SUB_CHIP_FIRST = 0x80,
    ITEM_SUB_CHIP_LAST = 0x85,
    ITEM_SUB_CHIP_LIMIT = 0x75, /* the item whose count is the limit of the Sub Chips */
    ITEM_PROGRAM_FIRST = 0x90,
    LIMIT_STATS_RELOAD = 2,
    LIMIT_PROGRAM = 9,
    LIMIT_OTHER = 0xFF
};

static u32 item_limit(u32 item_id) {
    if (item_id >= ITEM_SUB_CHIP_FIRST && item_id <= ITEM_SUB_CHIP_LAST) {
        return eToolkit.KeyItemsPtr[ITEM_SUB_CHIP_LIMIT];
    }
    if (item_id == ITEM_STATS_RELOAD) {
        return LIMIT_STATS_RELOAD;
    }
    return item_id >= ITEM_PROGRAM_FIRST ? LIMIT_PROGRAM : LIMIT_OTHER;
}

/* Put items in the inventory, up to the limit of their kind. Returns one of ITEM_ADDED, ITEM_ALREADY_FULL and
 * ITEM_FILLED_UP. */
u32 give_item_GiveItem(u32 item_id, u32 quantity) {
    copy_byte_xor6f_to_toolkit_buffer(item_id);

    u8 *count = &eToolkit.KeyItemsPtr[item_id];
    u32 limit = item_limit(item_id);
    u32 result = ITEM_ALREADY_FULL;
    if (*count != limit) {
        u32 total = *count + quantity;
        result = (s32)total > (s32)limit ? ITEM_FILLED_UP : ITEM_ADDED;
        *count = result == ITEM_FILLED_UP ? limit : total;
    }

    if (item_id == ITEM_STATS_RELOAD) {
        reload_navi_stats(0);
    }
    add_navi_hp_stat(quantity, item_id);
    update_navi_stat_byte9_from_key_items();
    return result;
}

/* GiveItem(r0 = item, r1 = quantity) -> r0 = how it went */
Next GiveItem(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = give_item_GiveItem(R0, R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── keyItems_RemoveFromInventoryAndGive_803CDF8 ── */
u32 give_item_GiveItem(u32 item_id, u32 quantity);

/* Clears the key item's slot in the toolkit's key-item table, then hands the item
 * over to GiveItem. The last five values are the caller's context, passed through
 * to GiveItem. Returns GiveItem's add status. */
u32 clear_key_item_slot_and_give(u32 item_index, u32 quantity) {
    u8 *key_items = eToolkit.KeyItemsPtr;
    key_items[item_index] = 0;
    return give_item_GiveItem(item_index, quantity);
}

/* The same operation for callers that do not use the add status. */
void remove_key_item_and_give(u32 item_index, u32 quantity) {
    clear_key_item_slot_and_give(item_index, quantity);
}

/* keyItems_RemoveFromInventoryAndGive_803CDF8 (0803CDF8, bn6f asm03_1_1.s:9012)
 * inputs:  r0 r1 r5 r7 r9 r10 r11 r12 lr
 * outputs: r0 r2 r3 r5-r12 (as left by GiveItem) */
Next keyItems_RemoveFromInventoryAndGive_803CDF8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R0 = clear_key_item_slot_and_give(R0, R1);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── TakeItem ── */
/* TakeItem result codes. */
enum {
    TAKE_ITEM_OK = 0,         /* count was enough; amount was subtracted */
    TAKE_ITEM_NONE_HELD = 1,  /* the slot was empty; nothing changed */
    TAKE_ITEM_NOT_ENOUGH = 2, /* fewer than amount held; count left as it was */
};

/* Try to take `amount` items from the key item slot `index` of the toolkit.
 * The count is always written back, as the original does.
 * Also returns the address of the key item array. */
TakeItemResult take_item(u32 index, u32 amount) {
    u8 *keyItems = eToolkit.KeyItemsPtr;
    u32 count = keyItems[index];
    u32 result;
    u32 newCount;

    if (count == 0) {
        result = TAKE_ITEM_NONE_HELD;
        newCount = 0;
    } else if ((s32)count >= (s32)amount) {
        result = TAKE_ITEM_OK;
        newCount = count - amount;
    } else {
        result = TAKE_ITEM_NOT_ENOUGH;
        newCount = count;
    }

    keyItems[index] = newCount;

    TakeItemResult out = {result, (uintptr_t)keyItems};
    return out;
}

/* TakeItem(r0 = index, r1 = amount, r10 = toolkit) -> r0 = result code */
Next TakeItem(void) {
    TakeItemResult out = take_item(R0, R1);
    R0 = out.result;
    R3 = out.result;
    R2 = out.keyItems;
    RETURN_TO_CALLER();
}

/* ── CheckKeyItem ── */
u32 navicust_check_byte(u32 index);

/* Returns the owned flag byte of key item 'keyIndex' from the toolkit's key-item table, along with
 * the table's address. If the integrity check reports a mismatch, the byte is 0 and the second
 * value is 'valueOnMismatch', passed through unchanged. */
CheckKeyItemResult lookup_key_item(u32 keyIndex, u32 valueOnMismatch) {
    if (navicust_check_byte(keyIndex) != 0) {
        return (CheckKeyItemResult){0, valueOnMismatch};
    }

    u8 *keyItems = eToolkit.KeyItemsPtr;
    return (CheckKeyItemResult){keyItems[keyIndex], (uintptr_t)keyItems};
}

/* Entry point for C callers, which have no earlier table address to keep: on a mismatch the
 * second value is 0. */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex) {
    return lookup_key_item(keyIndex, 0);
}

/* CheckKeyItem(r0 = key index, r10 = toolkit) -> r0 = flag byte or 0; Z/N from r0 */
Next CheckKeyItem(void) {
    CheckKeyItemResult result = lookup_key_item(R0, R1);
    R0 = result.item_count;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_syncNaviActiveNaviMaxHP_803CE44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pet_syncNaviActiveNaviMaxHP_803CE44(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    return read_cur_pet_navi().navi;
}

/* Stat slots of the PET navi stats table (GetCurPETNaviStatsHword / SetCurPETNaviStatsHword). */
#define NAVI_STAT_HP_BONUS 0x3E /* base value added to the navi's max HP */
#define NAVI_STAT_CUR_HP   0x40 /* current HP */
#define NAVI_STAT_MAX_HP   0x42 /* max HP */

/* Event flag EVENT_PET_NAVI_ACTIVE, as the two bytes TestEventFlagFromImmediate takes. */
#define EVENT_PET_NAVI_ACTIVE_HIGH 0x17
#define EVENT_PET_NAVI_ACTIVE_LOW  0x1D

/* Skipped unless the map group is below 0x80. Recomputes the max HP of PET navi 0 from the
 * HP bonus stat plus the base HP read through the toolkit. While the PET navi is active, refills
 * its current HP and then syncs the max and current HP of the active navi.
 * Returns the last HP value written to the navi stats, or lastHp unchanged if nothing was written. */
u32 sync_navi_max_hp(u32 lastHp) {
    GameState *gameState = eToolkit.GameStatePtr;
    u8 mapGroup = gameState->MapGroup;
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START) {
        return lastHp;
    }

    u32 hpBonus = call_GetCurPETNaviStatsHword(0, NAVI_STAT_HP_BONUS);
    u16 *statsBlock = eToolkit.Unk2004334_Ptr;
    u32 baseHp = *statsBlock;
    u32 newMaxHp = baseHp + hpBonus;
    set_cur_pet_navi_stats_hword(0, NAVI_STAT_MAX_HP, newMaxHp);

    /* Only continue while EVENT_PET_NAVI_ACTIVE is set. */
    if (call_TestEventFlagFromImmediate_pet_syncNaviActiveNaviMaxHP_803CE44(EVENT_PET_NAVI_ACTIVE_HIGH,
                                                                            EVENT_PET_NAVI_ACTIVE_LOW)) {
        return newMaxHp;
    }

    set_cur_pet_navi_stats_hword(0, NAVI_STAT_CUR_HP, newMaxHp);

    /* Active navi index 0 means no navi is out, so nothing more to sync. */
    if (call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44() == 0) {
        return newMaxHp;
    }

    u32 activeNavi = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    u32 activeHpBonus = call_GetCurPETNaviStatsHword(activeNavi, NAVI_STAT_HP_BONUS);

    u32 activeForMaxHp = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    set_cur_pet_navi_stats_hword(activeForMaxHp, NAVI_STAT_MAX_HP, activeHpBonus);

    u32 activeForCurHp = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    set_cur_pet_navi_stats_hword(activeForCurHp, NAVI_STAT_CUR_HP, activeHpBonus);
    return activeHpBonus;
}

/* pet_syncNaviActiveNaviMaxHP_803CE44 (0x0803CE44) */
Next pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    R2 = sync_navi_max_hp(R2);
    RETURN_TO_CALLER();
}

/* ── SetCurNaviHPToFull ── */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* What the heal leaves for the caller: the stat written, the HP value and where the navi's stats entry is. */

/* SetCurNaviHPToFull: set the current navi's current HP to its max HP. */
NaviHealResult set_cur_navi_hp_to_full_SetCurNaviHPToFull(void) {
    u32 navi = read_cur_pet_navi().navi;
    u32 max_hp = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, MaxHP)).value;
    u32 current_hp_stat = offsetof(NaviStats, CurHP);
    NaviStatsEntryAddr entry = set_cur_pet_navi_stats_hword(navi, current_hp_stat, max_hp);
    return (NaviHealResult){current_hp_stat, max_hp, entry.entry_addr};
}

Next SetCurNaviHPToFull(void) {
    NaviHealResult heal = set_cur_navi_hp_to_full_SetCurNaviHPToFull();
    R2 = heal.max_hp;
    R3 = heal.stats_entry_addr;
    RETURN_TO_CALLER();
}

/* ── petnavi_setStat42ToStat3EPlusCounter_803CED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(u32 which_navi,
                                                                                            u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* Offsets of the navi stats fields used here. */
enum {
    NAVI_STAT_COUNTER_BASE = 0x3E,     /* stat the toolkit counter is added to */
    NAVI_STAT_BASE_PLUS_COUNTER = 0x42 /* stat that receives the sum */
};

/* Adds the toolkit's 16-bit counter to the current navi's base stat, stores
 * the sum in the target stat of the same navi and returns that sum. */
u32 store_base_stat_plus_counter(void) {
    u32 navi = call_GetCurPETNavi_petnavi_setStat42ToStat3EPlusCounter_803CED4();
    u32 base_stat =
        call_GetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(navi, NAVI_STAT_COUNTER_BASE);
    u16 *counter_ptr = eToolkit.Unk2004334_Ptr;
    u32 counter = *counter_ptr;
    u32 sum = counter + base_stat;
    set_cur_pet_navi_stats_hword(navi, NAVI_STAT_BASE_PLUS_COUNTER, sum);
    return sum;
}

void set_stat42_to_stat3e_plus_counter(void) {
    store_base_stat_plus_counter();
}

/* petnavi_setStat42ToStat3EPlusCounter_803CED4 -> r2 = the value stored in the target stat */
Next petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    R2 = store_base_stat_plus_counter();
    RETURN_TO_CALLER();
}

/* ── pet_copyCurNaviStat42To40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

/* NaviStats halfword fields, by offset in the entry */
enum { NAVI_STAT_CUR_HP_pet_copyCurNaviStat42To40 = 0x40, NAVI_STAT_MAX_HP_pet_copyCurNaviStat42To40 = 0x42 };

/* Restore the selected Navi to full health: copy its max HP into its current HP. */
static void copy_cur_navi_stat42_to40(u32 navi) {
    u32 max_hp =
        call_GetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(navi, NAVI_STAT_MAX_HP_pet_copyCurNaviStat42To40);
    call_SetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(navi, NAVI_STAT_CUR_HP_pet_copyCurNaviStat42To40, max_hp);
}

Next pet_copyCurNaviStat42To40(void) {
    copy_cur_navi_stat42_to40(R0);
    RETURN_TO_CALLER();
}

/* ── pet_recalcCurrentNaviHp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_recalcCurrentNaviHp(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

/* NaviStats fields this function reads and writes */
enum { NAVI_STAT_BASE_HP = 0x3E, NAVI_STAT_TOTAL_HP = 0x42 };

/* Set the current Navi's total HP to its base HP plus the global HP modifier. */
static void recalc_current_navi_hp(void) {
    u32 navi = call_GetCurPETNavi_pet_recalcCurrentNaviHp();
    u32 base_hp = call_GetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(navi, NAVI_STAT_BASE_HP);
    u32 hp_bonus = *eToolkit.Unk2004334_Ptr;
    s32 hp = base_hp + hp_bonus;

    /* Keep the current Navi at a minimum of 1 HP. */
    if (hp < 1) {
        hp = 1;
    }

    call_SetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(navi, NAVI_STAT_TOTAL_HP, hp);
}

Next pet_recalcCurrentNaviHp(void) {
    recalc_current_navi_hp();
    RETURN_TO_CALLER();
}

/* ── pet_addCurNaviStat0x3ECapped_803CF3C ── */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
void add_curnavi_hp_capped(u32 amount);

enum {
    HP_MEMORY_ITEM_ID = 0x70, /* only this item raises HP here */
    PLAYER_NAVI_INDEX = 0,    /* the player's own navi */
    NAVI_STAT_BASE_HP_pet_addCurNaviStat0x3ECapped_803CF3C =
        0x3E, /* navi stat field that the HP Memory bonus is stored in */
    HP_PER_HP_MEMORY = 20,
    BASE_HP_CAP = 1000
};

/* For HP Memories: adds 20 HP per unit of amount to the player navi's base HP stat, capped
 * at 1000, then raises the current navi's HP by the same gain. Other items change nothing.
 * The pass-through values are only handed on to the HP routine. */
void add_navi_hp_stat(u32 amount, u32 item_id) {
    u32 hp_gain;
    s32 new_base_hp;

    if (item_id != HP_MEMORY_ITEM_ID) {
        return;
    }

    hp_gain = HP_PER_HP_MEMORY * amount;
    new_base_hp =
        get_cur_pet_navi_stats_hword(PLAYER_NAVI_INDEX, NAVI_STAT_BASE_HP_pet_addCurNaviStat0x3ECapped_803CF3C).value +
        hp_gain;
    if (new_base_hp > BASE_HP_CAP) {
        new_base_hp = BASE_HP_CAP;
    }

    set_cur_pet_navi_stats_hword(PLAYER_NAVI_INDEX, NAVI_STAT_BASE_HP_pet_addCurNaviStat0x3ECapped_803CF3C,
                                 new_base_hp);

    add_curnavi_hp_capped(hp_gain);
}

/* pet_addCurNaviStat0x3ECapped_803CF3C: amount and item id come in, the pass-through
 * values are handed on unchanged. Nothing is returned; the HP routine leaves
 * the outputs in the CPU state. */
Next pet_addCurNaviStat0x3ECapped_803CF3C(void) {
    add_navi_hp_stat(R1, R4);
    RETURN_TO_CALLER();
}

/* ── pet_addCurNaviHPCapped ── */
CurPETNaviInfo read_cur_pet_navi(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* Add `amount` to the active Navi's current HP, capped at its max HP. */
void add_curnavi_hp_capped(u32 amount) {
    u32 navi = read_cur_pet_navi().navi;

    /* Reload the Navi's stat boosts before reading or writing HP. */
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();

    /* Add the amount to current HP. */
    s32 new_hp = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP)).value + amount;
    set_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP), new_hp);

    /* Clamp to max HP (signed comparison). */
    s32 max_hp = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, MaxHP)).value;
    if (new_hp > max_hp) {
        set_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP), max_hp);
    }
}

/* Shared exit of pet_addCurNaviHPCapped. The clamp decision is already made
 * by the time control gets here, so there is no typed work left to do. */
static void pet_addCurNaviHPCapped_exit(void) {
}

/* pet_addCurNaviHPCapped: r1 = HP amount to add.
 * The callees can leave r4-r7 different, but the original pushes and pops
 * them, so the adapter writes the entry values back before returning. */
Next pet_addCurNaviHPCapped(void) {
    u32 entry_regs[4] = {R4, R5, R6, R7};
    add_curnavi_hp_capped(R1);
    R4 = entry_regs[0];
    R5 = entry_regs[1];
    R6 = entry_regs[2];
    R7 = entry_regs[3];
    RETURN_TO_CALLER();
}

/* locret_803CFAE is the final pop of pet_addCurNaviHPCapped. Its typed tail does
 * nothing, and the pop restores r4-r7 and the return address from the frame
 * that the jumping function pushed. */
Next locret_803CFAE(void) {
    pet_addCurNaviHPCapped_exit();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── pet_updateNaviStatByte9FromKeyItems ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
CurPETNaviInfo read_cur_pet_navi(void);

enum {
    NAVI_STAT_BYTE9 = 9,    /* NaviStats byte that holds the key-item total */
    NAVI_STAT_MAX = 0x63,   /* the total is clamped to this */
    NAVI_STAT_BASE = 4,     /* total with none of the three key items */
    KEY_ITEM_73_WEIGHT = 2, /* points per count of the second key item */
    KEY_ITEM_74_WEIGHT = 3  /* points per count of the third key item */
};

/* Recomputes NaviStats byte 9 from three key-item counts: a weighted sum plus a base,
 * clamped to NAVI_STAT_MAX. It is written for navi 0 and then for the current PET navi. */
KeyItemStatUpdate update_navi_stat_byte9_from_key_items(void) {

    Rec_update_navi_stat_byte9_from_key_items_key_items *key_items =
        ((Rec_update_navi_stat_byte9_from_key_items_key_items *)eToolkit.KeyItemsPtr);

    u32 count_a = key_items->unk_72;
    u32 count_b = key_items->unk_73;
    u32 count_c = key_items->unk_74;

    s32 stat = count_a + count_b * KEY_ITEM_73_WEIGHT + count_c * KEY_ITEM_74_WEIGHT + NAVI_STAT_BASE;
    if (stat > NAVI_STAT_MAX) {
        stat = NAVI_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, NAVI_STAT_BYTE9, stat);

    CurPETNaviInfo current = read_cur_pet_navi();
    NaviStatsSlot slot = store_cur_pet_navi_stats_byte(current.navi, NAVI_STAT_BYTE9, stat);

    return (KeyItemStatUpdate){NAVI_STAT_BYTE9, stat, slot.entry};
}

/* pet_updateNaviStatByte9FromKeyItems: -> r1 = stat offset, r2 = stat value, r3 = stats record */
Next pet_updateNaviStatByte9FromKeyItems(void) {
    KeyItemStatUpdate update = update_navi_stat_byte9_from_key_items();
    R1 = update.offset;
    R2 = update.stat;
    R3 = (u32)(uintptr_t)update.entry;
    RETURN_TO_CALLER();
}

/* ── GiveZenny ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_zenny_encryption(void);
/* generated wrapper: encryption_zenny_8006f78 calls its typed function check_zenny_encryption directly (C values, no guest registers) */
static inline bool call_encryption_zenny_8006f78_GiveZenny(void) {
    u32 result = check_zenny_encryption();
    return result == 0;
}

void update_zenny_checksum_encryption_zenny_8006f54(void);
/* generated wrapper: encryption_zenny_8006f54 calls its typed function update_zenny_checksum_encryption_zenny_8006f54 directly (C values, no guest registers) */
static inline void call_encryption_zenny_8006f54(void) {
    update_zenny_checksum_encryption_zenny_8006f54();
}

#define MAX_ZENNY 999999

/* Result of a deposit. */
enum {
    ZENNY_ADDED = 0,
    ZENNY_ALREADY_MAX = 1,
    ZENNY_CAPPED = 2,
    ZENNY_CHECK_FAILED = 1,
};

/* Add `amount` zenny to the player's wallet, capped at MAX_ZENNY.
 * Nothing is changed if the wallet fails its integrity check: the caller gets
 * its other three values back. */
GiveZennyResult give_zenny(u32 amount, u32 kept1, u32 kept2, u32 kept3) {
    /* Z is clear if the protected zenny value does not check out. */
    if (!call_encryption_zenny_8006f78_GiveZenny()) {
        return (GiveZennyResult){ZENNY_CHECK_FAILED, kept1, kept2, kept3};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 zenny = game_state->ProtectedZenny;
    u32 status;

    if (zenny == MAX_ZENNY) {
        status = ZENNY_ALREADY_MAX;
    } else {
        status = ZENNY_ADDED;
        zenny += amount;
        if ((s32)zenny > MAX_ZENNY) {
            status = ZENNY_CAPPED;
            zenny = MAX_ZENNY;
        }
    }
    game_state->ProtectedZenny = zenny;

    /* Re-encrypt the new balance. */
    call_encryption_zenny_8006f54();

    return (GiveZennyResult){status, zenny, (uintptr_t)game_state, status};
}

Next GiveZenny(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GiveZennyResult result = give_zenny(R0, R1, R2, R3);
    R0 = result.status;
    R2 = result.game_state_address;
    R3 = result.deposit_status;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── protectZenny_803D02C ── */
u32 check_zenny_encryption(void);
void update_zenny_checksum_encryption_zenny_8006f54(void);

/* Store a zenny amount in the protected zenny slot and re-encrypt it, but only
 * when the zenny integrity check passes (it returns 0). */
void protect_zenny(u32 zenny) {
    if (check_zenny_encryption() != 0) {
        return;
    }

    eToolkit.GameStatePtr->ProtectedZenny = zenny;
    update_zenny_checksum_encryption_zenny_8006f54();
}

/* protectZenny_803D02C(r0 = zenny amount) */
Next protectZenny_803D02C(void) {
    protect_zenny(R0);
    RETURN_TO_CALLER();
}

/* ── TakeZenny ── */
u32 check_zenny_encryption(void);
void update_zenny_checksum_encryption_zenny_8006f54(void);

/* TakeZenny result codes */
enum {
    TAKE_ZENNY_OK = 0,
    TAKE_ZENNY_NONE_OWNED = 1,
    TAKE_ZENNY_FAILED = 2 /* not enough zenny, or the protection check failed */
};

/* The result code, plus the other values TakeZenny hands back to its caller: the
 * new balance, the game state address and a second copy of the result code. */

/* Spend `amount` zenny. The balance is left unchanged if the player cannot afford it.
 * The other three arguments come back unchanged if the protection check fails. */
TakeZennyResult take_zenny(u32 amount, u32 entry_zenny, u32 entry_state_address, u32 entry_status_copy) {
    /* nonzero: the protected zenny value failed its check */
    if (check_zenny_encryption() != 0) {
        return (TakeZennyResult){TAKE_ZENNY_FAILED, entry_zenny, entry_state_address, entry_status_copy};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 zenny = game_state->ProtectedZenny;
    u32 status;

    if (zenny == 0) {
        status = TAKE_ZENNY_NONE_OWNED;
    } else if ((s32)zenny >= (s32)amount) {
        zenny -= amount;
        status = TAKE_ZENNY_OK;
    } else {
        status = TAKE_ZENNY_FAILED;
    }

    game_state->ProtectedZenny = zenny;
    update_zenny_checksum_encryption_zenny_8006f54();
    return (TakeZennyResult){status, zenny, (uintptr_t)game_state, status};
}

/* TakeZenny(r0 = amount) -> r0 = result code */
Next TakeZenny(void) {
    TakeZennyResult result = take_zenny(R0, R1, R2, R3);
    R0 = result.status;
    R2 = result.game_state_address;
    R3 = result.status_copy;
    RETURN_TO_CALLER();
}

/* ── protectedZennyOrZero_803D06C ── */
u32 check_zenny_encryption(void);

/* Return the protected zenny of the game state when the encryption check passes, or 0 when it fails. */
u32 protected_zenny_or_zero(void) {
    if (check_zenny_encryption() != 0) {
        return 0;
    }
    return eToolkit.GameStatePtr->ProtectedZenny;
}

/* protectedZennyOrZero_803D06C() -> r0 = protected zenny or 0 */
Next protectedZennyOrZero_803D06C(void) {
    R0 = protected_zenny_or_zero();
    RETURN_TO_CALLER();
}

/* ── GiveBugfrags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BugfragCheck verify_protected_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fd0 calls its typed function verify_protected_bugfrags directly (C values, no guest registers) */
static inline bool call_encryption_bugfrags_8006fd0_GiveBugfrags(void) {
    BugfragCheck result = verify_protected_bugfrags();
    return result.mismatch == 0;
}

void encryption_bugfrags(void);

#define BUGFRAGS_MAX 9999 /* 0x270F, the most BugFrags the player can hold */

enum {
    BUGFRAGS_ADDED = 0,        /* the whole amount was added */
    BUGFRAGS_ALREADY_FULL = 1, /* the counter was already at the cap */
    BUGFRAGS_CAPPED = 2,       /* the new total was clamped to the cap */
    BUGFRAGS_TAMPERED = 1      /* the counter failed its integrity check */
};

/* Add BugFrags to the protected counter, capping it at 9999, then re-encrypt it.
 * If the integrity check fails, the counter is not touched and the two
 * previous values are passed back unchanged. */
BugfragGrant grant_bugfrags(u32 amount, u32 previous_state_address, u32 previous_grant_status) {
    BugfragGrant grant;

    if (!call_encryption_bugfrags_8006fd0_GiveBugfrags()) {
        grant.outcome = BUGFRAGS_TAMPERED;
        grant.game_state_address = previous_state_address;
        grant.grant_status = previous_grant_status;
        return grant;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 count = game_state->ProtectedBugfrags;
    u32 status = BUGFRAGS_ALREADY_FULL;

    if (count != BUGFRAGS_MAX) {
        status = BUGFRAGS_ADDED;
        count += amount;
        if ((s32)count > BUGFRAGS_MAX) {
            status = BUGFRAGS_CAPPED;
            count = BUGFRAGS_MAX;
        }
    }
    game_state->ProtectedBugfrags = count;
    encryption_bugfrags();

    grant.outcome = status;
    grant.game_state_address = (uintptr_t)game_state;
    grant.grant_status = status;
    return grant;
}

/* Give the player BugFrags; returns one of the BUGFRAGS_ results. */
u32 give_bugfrags(u32 amount) {
    return grant_bugfrags(amount, 0, 0).outcome;
}

/* GiveBugfrags(r0 = amount) -> r0, r2, r3 */
Next GiveBugfrags(void) {
    BugfragGrant grant = grant_bugfrags(R0, R2, R3);
    R0 = grant.outcome;
    R2 = grant.game_state_address;
    R3 = grant.grant_status;
    RETURN_TO_CALLER();
}

/* ── bugfrags_syncProtectedCounters ── */
/* The anti-tamper check of the protected BugFrag counter, as a typed function. */
BugfragCheck verify_protected_bugfrags(void);

void encryption_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fac calls its typed function encryption_bugfrags directly (C values, no guest registers) */
static inline void call_encryption_bugfrags_8006fac(void) {
    encryption_bugfrags();
}

/* If the protected BugFrag counter passes its integrity check, store the new
 * count in the game state, then recompute the counter's obfuscated copies. */
void sync_protected_bugfrags(u32 bugfrags) {
    BugfragCheck check = verify_protected_bugfrags();

    if (check.mismatch != 0) { /* tampered: leave the saved value alone */
        return;
    }

    GameState *state = eToolkit.GameStatePtr;
    state->ProtectedBugfrags = bugfrags;
    call_encryption_bugfrags_8006fac();
}

Next bugfrags_syncProtectedCounters(void) {
    sync_protected_bugfrags(R0);
    RETURN_TO_CALLER();
}

/* ── TakeBugfrags ── */
BugfragCheck verify_protected_bugfrags(void);
void encryption_bugfrags(void);

enum {
    BUGFRAGS_TAKEN = 0,
    BUGFRAGS_EMPTY = 1,
    BUGFRAGS_FAILED = 2,
};

/* Take `amount` bugfrags from the protected count, if the count passes its check and is large enough. */
BugfragTaking take_bugfrags(u32 amount) {
    if (verify_protected_bugfrags().mismatch != 0) {
        return (BugfragTaking){BUGFRAGS_FAILED, false, 0, NULL};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 status = BUGFRAGS_FAILED;

    if (game_state->ProtectedBugfrags == 0) {
        status = BUGFRAGS_EMPTY;
    } else if ((s32)game_state->ProtectedBugfrags >= (s32)amount) {
        game_state->ProtectedBugfrags -= amount;
        status = BUGFRAGS_TAKEN;
    }

    encryption_bugfrags();
    return (BugfragTaking){status, true, game_state->ProtectedBugfrags, game_state};
}

/* TakeBugfrags(r0 = amount) -> r0 = status; if the check passed, r1 = bugfrags left, r2 = game state, r3 = status */
Next TakeBugfrags(void) {
    BugfragTaking taking = take_bugfrags(R0);
    R0 = taking.status;
    R1 = set_or_kept(taking.intact, taking.left, R1);
    R2 = set_or_kept(taking.intact, (u32)(uintptr_t)taking.gameState, R2);
    R3 = set_or_kept(taking.intact, taking.status, R3);
    RETURN_TO_CALLER();
}

/* ── gameState_getProtectedBugfrags_803D0F4 ── */
BugfragCheck verify_protected_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fd0 calls its typed function verify_protected_bugfrags directly (C values, no guest registers) */
static inline bool call_encryption_bugfrags_succeeded(void) {
    BugfragCheck result = verify_protected_bugfrags();
    return !(result.mismatch == 0);
}

/* Return the protected-bugfrags value from the game state, or 0 if encryption is active. */
BugfragsCheck get_protected_bugfrags(u32 arg1) {
    if (call_encryption_bugfrags_succeeded()) {
        return (BugfragsCheck){0, arg1};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    return (BugfragsCheck){game_state->ProtectedBugfrags, (uintptr_t)game_state};
}

Next gameState_getProtectedBugfrags_803D0F4(void) {
    BugfragsCheck check = get_protected_bugfrags(R1);
    R0 = check.bugfrags;
    RETURN_TO_CALLER();
}

/* ── GiveNaviCustPrograms ── */
/* GiveNaviCustPrograms: resolves the NaviCust program awarded for the current event
 * and passes it to GiveItem. */

u32 find_battle_object_by_alliance(u32 table, u32 alliance);
u32 give_item_GiveItem(u32 item_id, u32 quantity);

/* Look up the program's item id from the award's table position and variant, then
 * give the player that many of it. The caller's chatbox, joypad and other context
 * values are handed on to GiveItem. Returns GiveItem's status. */
u32 give_program_with_context(u32 lookup_key, u32 lookup_ctx, u32 quantity) {
    u32 item_id = find_battle_object_by_alliance(lookup_key, lookup_ctx);
    return give_item_GiveItem(item_id, quantity);
}

/* Entry for callers that supply no chatbox or joypad context. */
u32 give_navi_cust_programs(u32 lookup_key, u32 lookup_ctx, u32 quantity) { /* GiveItem takes no such value */

    return give_program_with_context(lookup_key, lookup_ctx, quantity);
}

Next GiveNaviCustPrograms(void) {
    u32 saved_r4 = R4, saved_r6 = R6;

    R0 = give_program_with_context(R0, R1, R2);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── keyItems_removeAndGiveByAllianceSlot_803D118 ── */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
void remove_key_item_and_give(u32 item_index, u32 r1);

/* Find the battle slot matching the alliance, then clear that key item slot and give the item.
 * The last five values are only handed on to the item transfer. */
void give_key_item_by_alliance(u32 table, u32 alliance, u32 item, u32 caller_object, u32 caller_input, u32 context,
                               u32 state, u32 data) {
    u32 slot = find_battle_object_by_alliance(table, alliance);

    remove_key_item_and_give(slot, item);
}

Next keyItems_removeAndGiveByAllianceSlot_803D118(void) {
    u32 savedR4 = R4, saved_r6 = R6;
    give_key_item_by_alliance(R0, R1, R2, R5, R7, R9, R11, R12);
    R4 = savedR4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── TakeNaviCustPrograms ── */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
TakeItemResult take_item(u32 index, u32 amount);

/* Take `count` NaviCust programs from the player's inventory.
 * The (program, variant) pair is looked up to get the key item slot, and `count` items are removed from it.
 * Returns what the removal reports: its result code and the key item table. */
TakeItemResult remove_program_items(u32 program, u32 variant, u32 count) {
    u32 item = find_battle_object_by_alliance(program, variant);
    return take_item(item, count);
}

/* Take `count` NaviCust programs, for callers that ignore the result. */
void take_navicust_programs(u32 program, u32 variant, u32 count) {
    remove_program_items(program, variant, count);
}

Next TakeNaviCustPrograms(void) {
    u32 count = R2;
    TakeItemResult taken = remove_program_items(R0, R1, count);
    R2 = taken.keyItems;
    R3 = taken.result;
    RETURN_TO_CALLER();
}

/* ── npc_checkKeyItemTrampoline_803D138 ── */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
CheckKeyItemResult lookup_key_item(u32 keyIndex, u32 valueOnMismatch);

/* Finds the key item slot that matches the code, searching from the given ID, then looks up whether
 * the player owns that key item. The data pointer is handed back as it was given. */
static sub_803D138_out check_key_item(u32 first_id, u32 code, u32 data_pointer) {
    u32 key_index = find_battle_object_by_alliance(first_id, code);
    CheckKeyItemResult key_item = lookup_key_item(key_index, code);

    sub_803D138_out out;
    out.owned_flag = key_item.item_count;
    out.aux_2 = data_pointer;
    return out;
}

/* The key item check for callers that only need the owned flag. */
sub_803D138_out do_key_item_sequence(u32 first_id, u32 code) {
    return check_key_item(first_id, code, 0);
}

/* npc_checkKeyItemTrampoline_803D138(r0 = first ID, r1 = code, r2 = data pointer) -> r0 = owned flag */
Next npc_checkKeyItemTrampoline_803D138(void) {
    sub_803D138_out out = check_key_item(R0, R1, R2);
    R0 = out.owned_flag;
    R2 = out.aux_2;
    RETURN_TO_CALLER();
}

/* ── battleObject_findSlotByAlliance_803D148 ── */
u8 *battle_object_slot_address(u32 index);

enum {
    FIRST_SLOT_POSITION = 0x90, /* a table position is this far above its slot index */
    ALLIANCE_SLOT_COUNT = 4,    /* battle object slots scanned */
    SLOT_DESCRIPTOR_SIZE = 0x10 /* size of one battle object descriptor slot */
};

/* Returns the table position of the first of the four battle object slots whose
 * alliance byte equals alliance, or 0 if none match. */
u32 find_battle_object_by_alliance(u32 table, u32 alliance) {
    u32 first_slot = table - FIRST_SLOT_POSITION;
    u32 slot;

    for (slot = 0; slot < ALLIANCE_SLOT_COUNT; slot++) {

        Rec_find_battle_object_by_alliance_object *object =
            (Rec_find_battle_object_by_alliance_object *)battle_object_slot_address(first_slot + slot);
        if (object->unk_03 == alliance) {
            return table + slot;
        }
    }
    return 0;
}

/* battleObject_findSlotByAlliance_803D148(r0 = table, r1 = alliance) -> r0; r2 is the slot size
 * that the slot address lookup leaves behind. */
Next battleObject_findSlotByAlliance_803D148(void) {
    R0 = find_battle_object_by_alliance(R0, R1);
    R2 = SLOT_DESCRIPTOR_SIZE;
    RETURN_TO_CALLER();
}

/* ── keyItem_checkFromQuadSlotResult_803D170 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_active_quad_slot(u32 firstSlot);
/* generated wrapper: battleObject_findActiveQuadSlot calls its typed function find_active_quad_slot directly (C values, no guest registers) */
static inline u32 call_battleObject_findActiveQuadSlot(u32 firstSlot) {
    return find_active_quad_slot(firstSlot);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline void call_CheckKeyItem_sub_803D170(u32 keyIndex) {
    check_key_item_CheckKeyItem(keyIndex);
}

static void check_active_quad_key_item(u32 object) {
    u32 slot = call_battleObject_findActiveQuadSlot(object);
    call_CheckKeyItem_sub_803D170(slot);
}

Next keyItem_checkFromQuadSlotResult_803D170(void) {
    check_active_quad_key_item(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_findActiveQuadSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_battleObject_findActiveQuadSlot(u32 index) {
    return battle_object_slot_address(index);
}

enum {
    SLOT_NUMBER_BASE = 0x90, /* slot number that corresponds to descriptor index 0 */
    SLOTS_PER_GROUP = 4
};

/* Return the first active slot in a group of four, or 0 if all are inactive. */
u32 find_active_quad_slot(u32 firstSlot) {
    u32 firstIndex = firstSlot - SLOT_NUMBER_BASE;

    for (u32 offset = 0; offset < SLOTS_PER_GROUP; ++offset) {
        ObjectHeader *slotAddress =
            (ObjectHeader *)call_battleObject_getByIndex_813B780_battleObject_findActiveQuadSlot(firstIndex + offset);

        ObjectHeader *slot = slotAddress;
        if (slot->ListIndex != 0) {
            return firstSlot + offset;
        }
    }

    return 0;
}

Next battleObject_findActiveQuadSlot(void) {
    R0 = find_active_quad_slot(R0);
    RETURN_TO_CALLER();
}
