/*
 * asm35.c: readable functions of bn6f asm35.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── CopyBackgroundTiles812EAAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copy the 30x20-tile background block from the tile-ID buffer unk_201EE20 into
 * tile-block 1 at background position (0, 0). The callee's r0-r3 and flags are
 * its own result, so the caller does not need them. r4 and r5 are restored by
 * the adapter below. */
void copy_background_tiles_from_buffer(void) {
    call_CopyBackgroundTiles(0, 0, 1, A_unk_201EE20, 0x1E, 0x14);
}

/* CopyBackgroundTiles812EAAC: no arguments. The callee clobbers r4 and r5 (they
 * are its arguments), so save them on entry and restore them before returning,
 * as the original's push/pop does. */
Next CopyBackgroundTiles812EAAC(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_background_tiles_from_buffer();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_collectUnassignedKeyPresses ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_state_address(void);
/* generated wrapper: submenu_getStatePtr calls its typed function submenu_state_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getStatePtr_battle_collectUnassignedKeyPresses(void) {
    return submenu_state_address();
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).r0;
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780(u32 index) {
    return battle_object_slot_address(index);
}

/* Caller-visible registers that the original restores from its push/pop. */

/* Submenu state fields this routine updates (offsets into submenu_getStatePtr's struct). */
#define STATE_ENTRY_COUNT   0x1E   /* number of entries collected */
#define STATE_SCROLL_TOP    0x20   /* first visible row */
#define STATE_CURSOR        0x24   /* selected row within the window */

#define KEY_ID_FIRST        0x91
#define KEY_ID_LIMIT        0x14C
#define KEY_ID_TO_OBJ_INDEX 0x90   /* key ID minus this gives the battle object index */
#define TOOLKIT_SLOT_COUNT  0x31
#define VISIBLE_ROWS        7

/* Build the list of held key items that are not yet assigned to a toolkit slot.
 * Each entry is {u16 keyId, u16 count}, written from A_word_2023FA0 + 4. */
CallerRegs_battle_collectUnassignedKeyPresses collect_unassigned_key_presses(CallerRegs_battle_collectUnassignedKeyPresses caller) {
    u32 state = (u32)(uintptr_t)call_submenu_getStatePtr_battle_collectUnassignedKeyPresses();
    Rec_word_2023FA0 *list_base = word_2023FA0;
    Rec_word_2023FA0 *cursor = list_base + 1;          /* next free list entry */

    call_ZeroFillByEightWords((u32)(uintptr_t)list_base, 0xBC << 2);
    list_base->unk_00 = 0x90;
    list_base->unk_02 = 1;

    for (u32 key = KEY_ID_FIRST; key < KEY_ID_LIMIT; key++) {
        u32 count = call_CheckKeyItem(key);   /* nonzero if the key item is held */
        if (count == 0)
            continue;

        /* Discount every toolkit slot that already uses this key. */
        for (u32 slot = 0; slot < TOOLKIT_SLOT_COUNT; slot++) {
            u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC(slot);
            if (LD16(entry) + 0x90 == key)
                count--;
        }
        if (count == 0)
            continue;

        /* Only list keys whose battle object is flagged. */
        u32 obj = call_battleObject_getByIndex_813B780(key - KEY_ID_TO_OBJ_INDEX);
        if (LD8(obj + 3) != 0) {
            cursor->unk_00 = key;
            cursor->unk_02 = count;
            cursor += 1;
        }
    }

    /* Number of entries collected, then clamp the scroll window. */
    u32 entry_count = ((u32)(uintptr_t)cursor - (u32)(uintptr_t)list_base) >> 2;
    ST16(state + STATE_ENTRY_COUNT, entry_count);

    if (entry_count >= VISIBLE_ROWS) {
        s32 overflow = (s32)entry_count - VISIBLE_ROWS;
        if ((s32)LD16(state + STATE_CURSOR) > overflow) {
            ST16(state + STATE_CURSOR, overflow);
            s32 top = LD16(state + STATE_SCROLL_TOP) - overflow;
            if (top > VISIBLE_ROWS)
                ST16(state + STATE_SCROLL_TOP, top);
        }
    } else {
        s32 top = LD16(state + STATE_SCROLL_TOP);
        if (top >= (s32)entry_count)
            top = entry_count;
        ST16(state + STATE_SCROLL_TOP, top);
        ST16(state + STATE_CURSOR, 0);
    }

    return caller;   /* r4-r7 are restored by the original's pop */
}

Next battle_collectUnassignedKeyPresses(void) {
    CallerRegs_battle_collectUnassignedKeyPresses regs = {R4, R5, R6, R7};
    regs = collect_unassigned_key_presses(regs);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── submenu_spawnEStructRecordsFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_submenu_spawnEStructRecordsFromTable(u32 record) {
    spawn_emotion_records(record);
}

/* submenu_spawnEStructRecordsFromTable (0812EB78): spawns the submenu's
 * E-struct records from the static submenu record table. The callee leaves
 * r5 (and the other registers it reports) as they are, so nothing is copied
 * back here. */
void spawn_submenu_estruct_records(void) {
    (void)call_battle_spawnEStructRecordsFromTable_80465A0_submenu_spawnEStructRecordsFromTable(
        A_submenuEStructRecordTable_812DA94);
}

Next submenu_spawnEStructRecordsFromTable(void) {
    spawn_submenu_estruct_records();
    RETURN_TO_CALLER();
}

/* ── submenu_initEntryTable ── */
/* Shared body of the submenu entry-table setup, entered at loc_812EB9A.
 *
 * register form: loc_812EB9A is the middle of a routine, not a function with its
 * own prologue. It expects r1, r2 and r4 to be loaded and the caller's r4-r7 and
 * lr to be on the guest stack, and its epilogue pops that frame. No wrapper
 * covers it, so the frame is built here.
 *
 * Porting note: the body of loc_812EB9A was not available for this conversion.
 * This assumes GUEST_CALL can enter it and return when it pops the stacked lr. */
static void enter_entry_table_body(u32 entryParam, u32 entrySize, u32 sourceData) {
    u32 returnAddress = LR;

    /* push {r4-r7, lr}; the shared epilogue pops these, so no SP += here */
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, returnAddress);

    R1 = entryParam;
    R2 = entrySize;
    R4 = sourceData;
    GUEST_CALL(loc_812EB9A);

    /* keep the adapter's return going to our own caller */
    LR = returnAddress;
}

/* Set up the submenu's entry table from byte_812DABC (parameters 9 and 0x44). */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void submenu_init_entry_table(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    enter_entry_table_body(9, 0x44, A_byte_812DABC);
}

/* submenu_initEntryTable() -> r5 (left in place by the shared body) */
Next submenu_initEntryTable(void) {
    submenu_init_entry_table(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_spawnTable812DAC4IfSlot0Free_812EB92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_getStructFrom2008450_result;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result call_getStructFrom2008450_sub_812EB92(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: e_spawnFromTableAndPlaceByAltY has no typed C interface yet */
static inline void call_e_spawnFromTableAndPlaceByAltY_sub_812EB92(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(e_spawnFromTableAndPlaceByAltY);
}

/* battle_spawnTable812DAC4IfSlot0Free_812EB92 and loc_812EB9A share one body. Spawn the table entry for `slot`
 * unless getStructFrom2008450(slot) returns with Z clear (the original's bne exit). */
void spawn_slot_if_free(u32 table, u32 slot, u32 count) {
    if (!call_getStructFrom2008450_sub_812EB92(slot).z)
        return;
    call_e_spawnFromTableAndPlaceByAltY_sub_812EB92(table, slot, count);
}

/* Head of battle_spawnTable812DAC4IfSlot0Free_812EB92: slot 0 of the byte_812DAC4 table, count 0x3C. */
Next battle_spawnTable812DAC4IfSlot0Free_812EB92(void) {
    spawn_slot_if_free(A_byte_812DAC4, 0, 0x3C);
    RETURN_TO_CALLER();
}

/* Entry from a jump at 0812EB9A: r1 = slot, r2 = count, r4 = table.
 * The jumper pushed {r4-r7, lr}; pop them on return. */
Next loc_812EB9A(void) {
    spawn_slot_if_free(R4, R1, R2);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_spawnTableEntryIfSlotFree_812EBB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline bool call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return result.flagByte == 0;
}

void spawn_from_table_and_place_by_alt_y(u32 record_table, u32 struct_id, u32 alt_y);
/* generated wrapper: e_spawnFromTableAndPlaceByAltY calls its typed function spawn_from_table_and_place_by_alt_y directly (C values, no guest registers) */
static inline void call_e_spawnFromTableAndPlaceByAltY(u32 record_table, u32 struct_id, u32 alt_y) {
    spawn_from_table_and_place_by_alt_y(record_table, struct_id, alt_y);
}

enum {
    BATTLE_RECORD_SLOT = 1,
    BATTLE_SPAWN_ALT_Y = 0xB4
};

/* Spawn the battle records only if slot 1 is free. */
void spawn_table_entry_if_slot_free(void) {
    if (!call_getStructFrom2008450(BATTLE_RECORD_SLOT))
        return;

    call_e_spawnFromTableAndPlaceByAltY(A_byte_812DACC, BATTLE_RECORD_SLOT, BATTLE_SPAWN_ALT_Y);
}

/* battle_spawnTableEntryIfSlotFree_812EBB8: no register outputs. */
Next battle_spawnTableEntryIfSlotFree_812EBB8(void) {
    spawn_table_entry_if_slot_free();
    RETURN_TO_CALLER();
}

/* ── e_spawnFromTableAndPlaceByAltY ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *address; bool z; } call_getStructFrom2008450_result_e_spawnFromTableAndPlaceByAltY;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_spawnFromTableAndPlaceByAltY call_getStructFrom2008450_e_spawnFromTableAndPlaceByAltY(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_spawnFromTableAndPlaceByAltY){ G(BattleObject, result.address), result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

enum {
    SPRITE_UPPER_Y = 0x34,
    SPRITE_LOWER_Y = 0x44,
};

/* Spawn the table's records and place the selected sprite on the alternate row. */
void spawn_from_table_and_place_by_alt_y(u32 record_table, u32 struct_id, u32 alt_y) {
    call_battle_spawnEStructRecordsFromTable_80465A0(record_table);

    call_getStructFrom2008450_result_e_spawnFromTableAndPlaceByAltY found =
        call_getStructFrom2008450_e_spawnFromTableAndPlaceByAltY(struct_id);
    if (found.z)
        return; /* The selected record is unused. */

    u32 y;
    if (alt_y == SPRITE_LOWER_Y)
        y = SPRITE_UPPER_Y;
    else
        y = SPRITE_LOWER_Y;

    call_sprite_setCoordinates(alt_y, y, found.address);
}

/* e_spawnFromTableAndPlaceByAltY(r0 = record table, r1 = struct id, r2 = alt Y) */
Next e_spawnFromTableAndPlaceByAltY(void) {
    u32 entry_r5 = R5;
    spawn_from_table_and_place_by_alt_y(R0, R1, R2);
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_loadSelectedEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: submenu_getStatePtr has no typed C interface yet */
static inline Rec_unk_2037780 *call_submenu_getStatePtr_submenu_loadSelectedEntry(void) {
    GUEST_CALL(submenu_getStatePtr);
    return G(Rec_unk_2037780, R0);
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_battle_setWindowStateIfInUse_811BC00_result_submenu_loadSelectedEntry;
/* register form: generated wrapper: battle_setWindowStateIfInUse_811BC00 has no typed C interface yet */
static inline call_battle_setWindowStateIfInUse_811BC00_result_submenu_loadSelectedEntry call_battle_setWindowStateIfInUse_811BC00_submenu_loadSelectedEntry(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_setWindowStateIfInUse_811BC00);
    return (call_battle_setWindowStateIfInUse_811BC00_result_submenu_loadSelectedEntry){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the selected submenu entry and load its window state.
 * The entry index is the sum of two 16-bit fields in the submenu state;
 * each table slot is 4 bytes, and the entry's first halfword is the window id. */
void load_selected_entry(void) {
    u32 state = (u32)(uintptr_t)call_submenu_getStatePtr_submenu_loadSelectedEntry();
    u32 slot = LD16(state + 0x20) + LD16(state + 0x24);
    u16 window_id = word_2023FA0[slot].unk_00;
    call_battle_setWindowStateIfInUse_811BC00_submenu_loadSelectedEntry(window_id, 0, 9, slot);
}

/* submenu_loadSelectedEntry: no arguments; the callee's results and flags are left in place. */
Next submenu_loadSelectedEntry(void) {
    load_selected_entry();
    RETURN_TO_CALLER();
}

/* ── battleSetSelectedWindow ── */
u32 set_window_state_if_in_use(u32 stateWord, u32 stateByte, u32 lookupKey, u32 extraWord);

enum {
    WINDOW_INDEX_MASK = 0x7FFF, /* the window index is the low 15 bits of the window ID */
    WINDOW_RECORD_SIZE = 0x58   /* size of one window record, selected by the lookup key */
};

/* battleSetSelectedWindow: selects a battle-overlay window by ID and applies a
 * state to it if that window is in use. Returns the window index. */
u32 set_selected_window(u32 window_bits, u32 lookup_key, u32 state_byte) {
    u32 window = window_bits & WINDOW_INDEX_MASK;
    set_window_state_if_in_use(window, state_byte, lookup_key, 0);
    return window;
}

/* 0812EC2C: battleSetSelectedWindow(r0 = window ID, r1 = lookup key, r2 = state)
 * -> r0 = window index, r2 = offset of the looked-up window record */
Next battleSetSelectedWindow(void) {
    u32 lookup_key = R1;
    R0 = set_selected_window(R0, lookup_key, R2);
    R2 = lookup_key * WINDOW_RECORD_SIZE;
    RETURN_TO_CALLER();
}

/* ── submenu_handleCursorAndABInput_812ECAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_state_address(void);
/* generated wrapper: submenu_getStatePtr calls its typed function submenu_state_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getStatePtr(void) {
    return submenu_state_address();
}

typedef struct { u32 r0, r1, r2, r3, r4, r6, r8, r9, r10, r12; } call_menu_adjustCursorOrValue_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result call_menu_adjustCursorOrValue_811F7F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result){ R0, R1, R2, R3, R4, R6, R8, R9, R10, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_submenu_renderSelectedWindow_result;
/* register form: generated wrapper: submenu_renderSelectedWindow has no typed C interface yet */
static inline call_submenu_renderSelectedWindow_result call_submenu_renderSelectedWindow(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_renderSelectedWindow);
    return (call_submenu_renderSelectedWindow_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r5, r7; } call_submenu_getScrollStep_result;
/* register form: generated wrapper: submenu_getScrollStep has no typed C interface yet */
static inline call_submenu_getScrollStep_result call_submenu_getScrollStep(u32 r1) {
    R1 = r1;
    GUEST_CALL(submenu_getScrollStep);
    return (call_submenu_getScrollStep_result){ R0, R2, R5, R7 };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* submenu_handleCursorAndABInput_812ECAC (0812ECAC): submenu tick. Latches the cursor, applies cursor/value
 * input while the menu is open, then handles B (cancel) and A (confirm). */

/* Low-sensitivity held buttons, read through the toolkit (r10 is always A_eToolkit). */
static u32 held_low_sensitivity(void) {
    Joypad *joypad = eToolkit.JoypadPtr;
    return joypad->LowSensitivityHeld;
}

/* register form: the original keeps values in r4, r5 and r7 across calls whose wrappers
 * do not take them, and those callees can hand them back (r4, r5, r7 are their outputs). */
static void set_live_registers(u32 scroll_step, u32 item, u32 state) {
    R4 = scroll_step;
    R5 = item;
    R7 = state;
}

/* input_r2 is the caller's r2 and item is the caller's r5. The render and scroll-step calls
 * return r5 and r7, and the original keeps using those values, so the code does too. */
void submenu_tick_sub_812ECAC(u32 input_r2, SubMenu *item) {
    u32 state = (uintptr_t)call_submenu_getStatePtr();
    u32 r2 = input_r2;
    u32 result = 0;   /* written to item+0x26; selects the sound */

    /* Latch the current cursor position. */
    ST16(state + 0x22, LD16(state + 0x20));
    ST16(state + 0x26, LD16(state + 0x24));

    if (LD16(state + 0x1E) != 0) {
        u32 scroll_step;

        set_live_registers(0, state, state);
        call_menu_adjustCursorOrValue_811F7F8_result menu =
            call_menu_adjustCursorOrValue_811F7F8(held_low_sensitivity(), 6, 0, 0, state);
        r2 = menu.r2;
        scroll_step = menu.r4;
        if (menu.r0 != 0) {
            set_live_registers(menu.r1, (uintptr_t)item, state);
            call_submenu_renderSelectedWindow_result render =
                call_submenu_renderSelectedWindow((uintptr_t)item);
            scroll_step = render.r4;
            r2 = render.r2;
            item = G(SubMenu, render.r5);
            state = render.r7;
        }

        /* Advance the scroll step unless it is already at its limit (0x0C). */
        if (LD8(state + 0x0C) != 0x0C) {
            set_live_registers(scroll_step, (uintptr_t)item, state);
            call_submenu_getScrollStep_result scroll = call_submenu_getScrollStep(scroll_step);
            r2 = scroll.r2;
            item = G(SubMenu, scroll.r5);
            state = scroll.r7;
            ST8(state + 0x0C, scroll.r0);
        }

        ST16(state + 0x3E, LD16(state + 0x24));
        ST16(state + 0x3C, LD16(state + 0x20));
    }

    /* B cancels. Otherwise A confirms, and a flagged item behaves like a cancel. */
    if (!call_IsButtonPressed(JOYPAD_B)) {
        item->MenuFlags = item->MenuFlags | 1;
        result = 8;
    } else {
        if (call_IsButtonPressed(JOYPAD_A))
            return;                       /* neither button pressed */
        result = 4;
        if (item->ExitFlags != 0) {
            item->MenuFlags = item->MenuFlags | 1;
            result = 8;
        }
    }

    item->CursorBPrev = result;
    call_PlaySoundEffect(result == 4 ? 0x81 : 0x83, r2);
}

/* submenu_handleCursorAndABInput_812ECAC: r2 = input, r5 = item. The original pops r4-r7 back to their entry values
 * on every return path, so the adapter restores them. No register results. */
Next submenu_handleCursorAndABInput_812ECAC(void) {
    u32 r4 = R4, item = R5, r6 = R6, r7 = R7;
    submenu_tick_sub_812ECAC(R2, G(SubMenu, item));
    R4 = r4;
    R5 = item;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── submenu_getStatePtr ── */
/* Returns the address of the submenu state block (unk_2037780).
 * The original loads this constant from a literal pool and returns it in r0. */
Rec_unk_2037780 *submenu_state_address(void) {
    return &unk_2037780;
}

/* submenu_getStatePtr(lr) -> r0 */
Next submenu_getStatePtr(void) {
    R0 = (u32)(uintptr_t)submenu_state_address();
    RETURN_TO_CALLER();
}

/* ── submenu_getSelectedTile ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_state_address(void);
/* generated wrapper: submenu_getStatePtr calls its typed function submenu_state_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getStatePtr_submenu_getSelectedTile(void) {
    return submenu_state_address();
}

/* Submenu state, layout as this function uses it: the two halfwords add up to the selected list index. */
typedef struct {
    u8 pad_00[0x20];
    u16 unk_20;
    u8 pad_22[2];
    u16 unk_24;
} SubmenuListState;

/* submenu_getSelectedTile: returns the 16-bit tile entry for the current selection with bit 15 set.
 * The index is the sum of two fields of the submenu state; each table entry is 4 bytes apart. */
#define SUBMENU_TILE_FLAG 0x8000u

u32 selected_tile_value(void) {
    SubmenuListState *state = (SubmenuListState *)call_submenu_getStatePtr_submenu_getSelectedTile();
    u32 first_part = state->unk_24;
    u32 second_part = state->unk_20;
    Rec_word_2023FA0 *entry = &word_2023FA0[first_part + second_part];
    return entry->unk_00 | SUBMENU_TILE_FLAG;
}

/* submenu_getSelectedTile(-) -> r0 */
Next submenu_getSelectedTile(void) {
    R0 = selected_tile_value();
    RETURN_TO_CALLER();
}

/* ── submenu_setState1cAndRunScript_812ED58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeBytes read_screen_fade_bytes(void);
/* generated wrapper: screenFade_80062C8 calls its typed function read_screen_fade_bytes directly (C values, no guest registers) */
static inline u32 call_screenFade_80062C8_sub_812ED58(void) {
    return read_screen_fade_bytes().fade_mode;
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_sub_812ED58;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812ED58 call_SetScreenFade_sub_812ED58(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812ED58){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 eStruct200BC30_address(void);
/* generated wrapper: eStruct200BC30_getRef calls its typed function eStruct200BC30_address directly (C values, no guest registers) */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef_sub_812ED58(void) {
    return G(Rec_eStruct200BC30, eStruct200BC30_address());
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812ED58;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812ED58 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812ED58(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812ED58){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 value;
    u32 options;
} ChatboxTransitionResult;

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static ChatboxTransitionResult advance_chatbox_state(u32 context, SubMenu *state) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)state;
    u32 fade = call_screenFade_80062C8_sub_812ED58();

    /* register form: The options test preserves carry and overflow from
     * either the fade comparison or SetScreenFade. The script path
     * instead returns all four flags directly from the chatbox call. */
    SET_FLAGS_CMP(fade, 0xC);
    if (fade == 0xC)
        state = call_SetScreenFade_sub_812ED58(8, 0x10).r5;

    /* Advance to the next state and reset its counters. */
    ST8((u32)(uintptr_t)state + 2, 0x1C);
    ST8((u32)(uintptr_t)state + 0xC, 0);
    ST8((u32)(uintptr_t)state + 3, 0);

    u32 options = LD8((u32)(uintptr_t)state + 0x1B);
    SET_FLAGS_NZ(options & 1);
    if (options & 1)
        return (ChatboxTransitionResult){ 1, options };

    /* Select the script for the current mode. */
    u32 ref = (u32)(uintptr_t)call_eStruct200BC30_getRef_sub_812ED58();
    u32 script = LD8(ref + 0xE) == 2 ? 0x30 : 0x40;
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812ED58 result =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812ED58(script, context, (u32)(uintptr_t)state);

    return (ChatboxTransitionResult){ result.r0, result.r1 };
}

Next submenu_setState1cAndRunScript_812ED58(void) {
    ChatboxTransitionResult result = advance_chatbox_state(R4, G(SubMenu, R5));
    R0 = result.value;
    R1 = result.options;
    RETURN_TO_CALLER();
}

/* ── battle_restoreMapBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillGFX30025c0_result_battle_restoreMapBackground;
/* register form: generated wrapper: ZeroFillGFX30025c0 has no typed C interface yet */
static inline call_ZeroFillGFX30025c0_result_battle_restoreMapBackground call_ZeroFillGFX30025c0(void) {
    GUEST_CALL(ZeroFillGFX30025c0);
    return (call_ZeroFillGFX30025c0_result_battle_restoreMapBackground){ R2, R3 };
}

typedef struct { u32 r6, r7; } call_battle_resetEStructRecords_8046664_result_battle_restoreMapBackground;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_battle_restoreMapBackground call_battle_resetEStructRecords_8046664_battle_restoreMapBackground(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_battle_restoreMapBackground){ R6, R7 };
}

typedef struct { u32 r3, r4, r6, r7; } call_CopyBackgroundTiles_result_battle_restoreMapBackground;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_restoreMapBackground call_CopyBackgroundTiles_battle_restoreMapBackground(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_restoreMapBackground){ R3, R4, R6, R7 };
}

typedef struct { Rec_restore_map_background_battle *r5; } call_sub_812EB92_result;
/* register form: generated wrapper: battle_spawnTable812DAC4IfSlot0Free_812EB92 has no typed C interface yet */
static inline call_sub_812EB92_result call_sub_812EB92(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnTable812DAC4IfSlot0Free_812EB92);
    return (call_sub_812EB92_result){ G(Rec_restore_map_background_battle, R5) };
}

typedef struct { u32 r0, r2, r4, r5; } call_battleSetSelectedWindow_result;
/* register form: generated wrapper: battleSetSelectedWindow has no typed C interface yet */
static inline call_battleSetSelectedWindow_result call_battleSetSelectedWindow(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleSetSelectedWindow);
    return (call_battleSetSelectedWindow_result){ R0, R2, R4, R5 };
}

typedef struct { u32 r4, r5; } call_t3_renderTextByWindowId_result;
/* register form: generated wrapper: t3_renderTextByWindowId has no typed C interface yet */
static inline call_t3_renderTextByWindowId_result call_t3_renderTextByWindowId(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(t3_renderTextByWindowId);
    return (call_t3_renderTextByWindowId_result){ R4, R5 };
}

/* register form: generated wrapper: battle_spawnTableEntryIfSlotFree_812EBB8 has no typed C interface yet */
static inline void call_battle_spawnTableEntryIfSlotFree_812EBB8(void) {
    GUEST_CALL(battle_spawnTableEntryIfSlotFree_812EBB8);
}

typedef struct { u32 r2; } call_battle_spawnSceneEStructRecords_812EDE4_result;
/* register form: generated wrapper: battle_spawnSceneEStructRecords_812EDE4 has no typed C interface yet */
static inline call_battle_spawnSceneEStructRecords_812EDE4_result call_battle_spawnSceneEStructRecords_812EDE4(void) {
    GUEST_CALL(battle_spawnSceneEStructRecords_812EDE4);
    return (call_battle_spawnSceneEStructRecords_812EDE4_result){ R2 };
}

/* Offset in the r5 battle structure of the value given to the first selected window. */
#define STATE_WINDOW_VALUE 0x2A

/* loc_812EE38 has no generated wrapper (r0 = its argument). */
static void call_loc_812ee38(u32 arg) { /* register form: calls loc_812EE38, which has no typed C interface yet (noted by the tool) */
    R0 = arg;
    GUEST_CALL(loc_812EE38);
}

/* Rebuild the battle screen: clear the graphics, redraw the 30x20 map tilemap,
 * reopen the selected window with its text and respawn the scene objects.
 * state is the caller's r5 structure; r6 is only handed on to battle_spawnTable812DAC4IfSlot0Free_812EB92. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void restore_map_background(u32 state, u32 r6, u32 entry_r5, u32 entry_r6) {
    u32 kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    R6 = entry_r6;
    call_ZeroFillGFX30025c0();
    call_battle_resetEStructRecords_8046664_battle_restoreMapBackground();

    /* Copy the battle map (30x20 tiles) to tile block 1 at (0, 0). */
    u32 tiles_r4 = call_CopyBackgroundTiles_battle_restoreMapBackground(0, 0, 1, A_battleMapTilemapBuffer, 30, 20).r4;

    /* The original keeps the state pointer in r7 across the calls above. */
    Rec_restore_map_background_battle *battle = call_sub_812EB92(tiles_r4, state, r6, state).r5;

    u32 window = call_battleSetSelectedWindow(battle->unk_2A, 0, 4).r0;
    call_t3_renderTextByWindowId(window, 0);

    call_loc_812ee38(0);
    call_battle_spawnTableEntryIfSlotFree_812EBB8();

    call_battleSetSelectedWindow(0x90, 1, 4);
    call_battle_spawnSceneEStructRecords_812EDE4();
    R5 = kept_r5;
    R6 = kept_r6;
}

/* battle_restoreMapBackground(r5 = battle state, r6); r2 is left by the last callee.
 * r4-r7 come back as they were on entry. */
Next battle_restoreMapBackground(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    restore_map_background(saved_r5, saved_r6, R5, R6);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnSceneEStructRecords_812EDE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnSceneEStructRecords_812EDE4 call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnSceneEStructRecords_812EDE4(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnSceneEStructRecords_812EDE4){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_spawnSceneEStructRecords_812EDE4: 0812EDE4-0812EDFC THUMB, bn6f asm35.s:510
 *
 * Spawns the E-struct records for a scene. The head selects the scene's record
 * table (byte_812DAD4); loc_812EDEA selects the other table (byte_812DADC). Both
 * then share the same spawn call. The flags and r0-r2 come from the callee's last
 * flag-setting instruction, which the call wrapper leaves in place. */

/* Shared body: spawn the E-struct records described by one table. */
call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnSceneEStructRecords_812EDE4 battle_spawnSceneEStructRecords(u32 recordTable) {
    return call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnSceneEStructRecords_812EDE4(recordTable);
}

/* Entry at 0812EDE4: scene table A (byte_812DAD4). Returns to the entry lr. */
Next battle_spawnSceneEStructRecords_812EDE4(void) {
    call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnSceneEStructRecords_812EDE4 res =
        battle_spawnSceneEStructRecords(A_byte_812DAD4);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* Entry at 0812EDEA: scene table B (byte_812DADC). The original executes its own
 * push {lr} at this label and the shared code's pop {pc} undoes it, so the net
 * effect is a plain return to the entry lr with the guest stack unchanged. The
 * port keeps no guest stack, so there is nothing to pop here. */
Next loc_812EDEA(void) {
    call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnSceneEStructRecords_812EDE4 res =
        battle_spawnSceneEStructRecords(A_byte_812DADC);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── t3_renderTextByWindowId ── */
u32 render_indexed_text(u32 column, u32 row, u32 string_index);

/* t3_renderTextByWindowId: 0812EDFC-0812EE20 THUMB, bn6f asm35.s:533 */

enum {
    FIRST_TEXT_WINDOW_ID = 0x90,
    TEXT_WINDOW_ROW = 0xA
};

/* Render the text picked by textId from the table of text pointers. The window
 * id selects the string index: one index per four ids, counted from the first
 * text window. Returns what the renderer returns. */
u32 render_text_by_window(u32 windowId, u32 textId) {
    u32 stringIndex = (windowId - FIRST_TEXT_WINDOW_ID) >> 2;
    u32 textData = off_812EE18[textId];

    return render_indexed_text(textData, TEXT_WINDOW_ROW, stringIndex);
}

/* t3_renderTextByWindowId(r0 = window id, r1 = text id) -> r0, r4, r5 */
Next t3_renderTextByWindowId(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R0 = render_text_by_window(R0, R1);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── copy_drawEntry8x2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_call_sub_3005EBA_result_copy_drawEntry8x2;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_copy_drawEntry8x2 call_call_sub_3005EBA_copy_drawEntry8x2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_copy_drawEntry8x2){ R6, R7 };
}

typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result_copy_drawEntry8x2;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_copy_drawEntry8x2 call_CopyBackgroundTiles_copy_drawEntry8x2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_copy_drawEntry8x2){ R2, R3 };
}

enum {
    ENTRY_WIDTH = 8,            /* tiles */
    ENTRY_HEIGHT = 2,           /* tiles */
    ENTRY_BG_BLOCK = 2,
    FIRST_ENTRY_COLUMN = 4,
    FIRST_ENTRY_ROW_OFFSET = 16,
    oDrawEntry_SlideStep = 0x30
};

/* Clear the entry's 8x2 area at its resting column, then copy its tiles in,
 * shifted right by the current slide offset. */
static void draw_entry_8x2(u32 tile_ids, u32 column, u32 slid_column, u32 row) {
    call_call_sub_3005EBA_copy_drawEntry8x2(column, row, ENTRY_BG_BLOCK, 0, ENTRY_WIDTH, ENTRY_HEIGHT);
    call_CopyBackgroundTiles_copy_drawEntry8x2(slid_column, row, ENTRY_BG_BLOCK, tile_ids,
                             ENTRY_WIDTH, ENTRY_HEIGHT);
}

/* The first entry: fixed column and row, with its own slide-offset table. */
void draw_first_entry_8x2(Rec_draw_first_entry_8x2_state *state) {
    u32 tile_ids = off_812EEB0[0];
    u32 slide = off_812EED8[state->unk_30];
    u32 row = byte_812EEBC[FIRST_ENTRY_ROW_OFFSET / sizeof(*byte_812EEBC)];

    draw_entry_8x2(tile_ids, FIRST_ENTRY_COLUMN, FIRST_ENTRY_COLUMN + slide, row);
}

/* Any entry chosen by index: column and row come from the position table. */
void draw_indexed_entry_8x2(u32 index, Rec_draw_indexed_entry_8x2_state *state) {
    u32 offset = index << 2;
    u32 tile_ids = off_812EEB0[offset / sizeof(*off_812EEB0)];
    u32 column = byte_812EEBC[offset / sizeof(*byte_812EEBC)];
    u32 slide = byte_812EEE1[state->unk_30];
    u32 row = byte_812EEBC[offset / sizeof(*byte_812EEBC) + 2];

    draw_entry_8x2(tile_ids, column, column + slide, row);
}

/* copy_drawEntry8x2(r5 = state) */
Next copy_drawEntry8x2(void) {
    u32 saved_r4 = R4;
    u32 state = R5;
    draw_first_entry_8x2(G(Rec_draw_first_entry_8x2_state, state));
    R4 = saved_r4;
    R5 = state;
    RETURN_TO_CALLER();
}

/* loc_812EE38(r0 = entry index, r5 = state)
 * This label does its own push {r4-r7,lr}, so no frame is waiting on the stack:
 * it returns to its caller like any other function. */
Next loc_812EE38(void) {
    u32 saved_r4 = R4;
    u32 state = R5;
    draw_indexed_entry_8x2(R0, G(Rec_draw_indexed_entry_8x2_state, state));
    R4 = saved_r4;
    R5 = state;
    RETURN_TO_CALLER();
}

/* ── bg_call3005EBAByIndex_812EE78 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    ROW_TABLE_START = 2,  /* the rows follow the two columns in byte_812EEBC */
    FILL_BACKGROUND = 2,
    FILL_TILE = 0,
    FILL_WIDTH = 8,
    FILL_HEIGHT = 2
};


/* Fill a background rectangle whose column and row are picked from byte_812EEBC
 * by index; the size, background and tile are fixed. */
TableRectFill draw_table_pair(u32 index) {
    u32 column = byte_812EEBC[index];
    u32 row = byte_812EEBC[index + ROW_TABLE_START];
    u32 fill_result = fill_background_rect(column, row, FILL_BACKGROUND, FILL_TILE, FILL_WIDTH, FILL_HEIGHT);
    return (TableRectFill){ row + FILL_HEIGHT, fill_result, FILL_TILE };
}

/* bg_call3005EBAByIndex_812EE78(r0 = index) -> r1 = bottom row of the fill, r2 = result of the fill, r3 = tile.
 * r4 and r5 keep their entry values. */
Next bg_call3005EBAByIndex_812EE78(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    TableRectFill fill = draw_table_pair(R0);
    R1 = fill.bottom;
    R2 = fill.fill_result;
    R3 = fill.tile;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_getScrollStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_state_address(void);
/* generated wrapper: submenu_getStatePtr calls its typed function submenu_state_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getStatePtr_submenu_getScrollStep(void) {
    return submenu_state_address();
}

/* submenu_getScrollStep: 0812EEEC-0812EF20 THUMB, bn6f asm35.s:661
 *
 * Picks the per-frame pixel scroll step that moves the submenu list from its
 * current position (CurPos) toward the destination (DstPos).
 *   snap requested            -> SCROLL_STEP_MAX
 *   |cur - dst| == 6          -> SCROLL_STEP_MAX
 *   cur == dst                -> SCROLL_STEP_NONE
 *   cur > dst                 -> SCROLL_STEP_ABOVE
 *   cur < dst                 -> SCROLL_STEP_BELOW
 * Also returns |cur - dst|, or the value passed in when a snap is requested.
 */

enum {
    SCROLL_STEP_NONE = 0,
    SCROLL_STEP_BELOW = 4,   /* cur < dst */
    SCROLL_STEP_ABOVE = 8,   /* cur > dst */
    SCROLL_STEP_MAX = 0xC,
    SCROLL_DELTA_MAX = 6     /* |cur - dst| that forces SCROLL_STEP_MAX */
};

/* Submenu state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x24];
    u16 CurPos;   /* 0x24 */
    u16 DstPos;   /* 0x26 */
} SubmenuScrollState;

ScrollStepResult_submenu_getScrollStep scroll_step_for(u32 snap, u32 prior_delta) {
    ScrollStepResult_submenu_getScrollStep res;
    SubmenuScrollState *state = (SubmenuScrollState *)call_submenu_getStatePtr_submenu_getScrollStep();

    /* A snap request always gives the maximum step and leaves the delta as it was. */
    if (snap != 0) {
        res.step = SCROLL_STEP_MAX;
        res.abs_delta = prior_delta;
        return res;
    }

    u16 cur = state->CurPos;
    u16 dst = state->DstPos;

    s32 delta = cur - dst;
    u32 abs_delta;
    if (delta < 0)
        abs_delta = -delta;
    else
        abs_delta = delta;
    res.abs_delta = abs_delta;

    if (abs_delta == SCROLL_DELTA_MAX) {
        res.step = SCROLL_STEP_MAX;
    } else if (cur == dst) {
        res.step = SCROLL_STEP_NONE;
    } else if (cur > dst) {
        res.step = SCROLL_STEP_ABOVE;
    } else {
        res.step = SCROLL_STEP_BELOW;
    }
    return res;
}

/* r4-r7 are restored by the original's pop, so this adapter never writes them. */
Next submenu_getScrollStep(void) {
    ScrollStepResult_submenu_getScrollStep res = scroll_step_for(R1, R2);
    R0 = res.step;
    R2 = res.abs_delta;
    RETURN_TO_CALLER();
}

/* ── submenu_renderSelectedWindow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_state_address(void);
/* generated wrapper: submenu_getStatePtr calls its typed function submenu_state_address directly (C values, no guest registers) */
static inline u32 call_submenu_getStatePtr_submenu_renderSelectedWindow(void) {
    return (u32)(uintptr_t)submenu_state_address();
}

SavedRegs_renderTextWindowToBg render_text_window(u32 window, u32 r4, u32 r5, u32 r6, u32 r7);
/* generated wrapper: renderTextWindowToBg calls its typed function render_text_window directly (C values, no guest registers) */
static inline void call_renderTextWindowToBg(u32 window) {
    render_text_window(window, 0, 0, 0, 0);
}

typedef struct { u32 r0, r4, r5; } call_battleSetSelectedWindow_result_submenu_renderSelectedWindow;
/* register form: generated wrapper: battleSetSelectedWindow has no typed C interface yet */
static inline call_battleSetSelectedWindow_result_submenu_renderSelectedWindow call_battleSetSelectedWindow_submenu_renderSelectedWindow(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleSetSelectedWindow);
    return (call_battleSetSelectedWindow_result_submenu_renderSelectedWindow){ R0, R4, R5 };
}

typedef struct { u32 r0, r4, r5; } call_t3_renderTextByWindowId_result_submenu_renderSelectedWindow;
/* register form: generated wrapper: t3_renderTextByWindowId has no typed C interface yet */
static inline call_t3_renderTextByWindowId_result_submenu_renderSelectedWindow call_t3_renderTextByWindowId_submenu_renderSelectedWindow(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(t3_renderTextByWindowId);
    return (call_t3_renderTextByWindowId_result_submenu_renderSelectedWindow){ R0, R4, R5 };
}

typedef struct { u32 r2, r3; } call_copy_drawEntry8x2_result;
/* register form: generated wrapper: copy_drawEntry8x2 has no typed C interface yet */
static inline call_copy_drawEntry8x2_result call_copy_drawEntry8x2(u32 r5) {
    R5 = r5;
    GUEST_CALL(copy_drawEntry8x2);
    return (call_copy_drawEntry8x2_result){ R2, R3 };
}

/* Look up the selected window's table entry from the cursor state, draw it, and
 * store the text-window result in the caller's block at +0x30. */
void render_selected_window(u32 result_block) {
    u32 state = call_submenu_getStatePtr_submenu_renderSelectedWindow();

    /* Table index: (state[0x20] + state[0x24]) * 4 into the 4-byte-stride table. */
    u32 table_index = (LD16(state + 0x20) + LD16(state + 0x24)) << 2;
    u32 window_entry = LD16(A_word_2023FA0 + table_index);

    /* Draw the window (its id is the entry shifted down from the 0x90 base). */
    u32 window_id = (window_entry - 0x90) >> 2;
    call_renderTextWindowToBg(window_id);

    /* Select the window in slot 9 and render its text. */
    u32 selected = call_battleSetSelectedWindow_submenu_renderSelectedWindow(window_entry, 9, 0).r0;
    u32 text_result = call_t3_renderTextByWindowId_submenu_renderSelectedWindow(selected, 0).r0;
    ST16(result_block + 0x30, text_result);

    call_copy_drawEntry8x2(result_block);
}

/* submenu_renderSelectedWindow: 0812EF20-0812EF60 THUMB, bn6f asm35.s:697
 * inputs: r5 (result block), outputs: none computed (callee-left registers stand). */
Next submenu_renderSelectedWindow(void) {
    render_selected_window(R5);
    RETURN_TO_CALLER();
}

/* ── renderTextWindowToBg ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C(u32 text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles, u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles, palette_offset);
}

void fill_text_window_tilemap(void);
/* generated wrapper: t3_fillTextWindowTilemap calls its typed function fill_text_window_tilemap directly (C values, no guest registers) */
static inline void call_t3_fillTextWindowTilemap(void) {
    fill_text_window_tilemap();
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width, u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_renderTextWindowToBg(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

enum {
    TEXT_GLYPH_VRAM = 0x600B800,    /* VRAM destination of the rendered window text */
    TEXT_WIDTH = 10,
    TEXT_LINES = 3,
    WINDOW_COLUMN = 3,              /* where the window's tile block goes in the background */
    WINDOW_ROW = 13,
    WINDOW_BG_BLOCK = 3,
    WINDOW_WIDTH_TILES = 10,
    WINDOW_HEIGHT_TILES = 6
};

/* renderTextWindowToBg: draws the text window into BG tiles and tilemap.
 * The four caller values are handed back unchanged. */

SavedRegs_renderTextWindowToBg render_text_window(u32 window, u32 caller_value_a, u32 caller_value_b,
                                                  u32 caller_value_c, u32 caller_value_d) {
    /* Render the window text graphics. */
    call_renderTextGfx_8045F8C(A_unk_2025070, window, A_byte_201B200, TEXT_GLYPH_VRAM,
                               TEXT_WIDTH, TEXT_LINES, A_textFontGlyphTiles_86A5D60, 0);
    /* Clear and fill the window tilemap. */
    call_t3_fillTextWindowTilemap();
    /* Copy the window tile block into the background. */
    call_CopyBackgroundTiles_renderTextWindowToBg(WINDOW_COLUMN, WINDOW_ROW, WINDOW_BG_BLOCK, A_unk_2025A70,
                                                  WINDOW_WIDTH_TILES, WINDOW_HEIGHT_TILES);

    SavedRegs_renderTextWindowToBg kept = { caller_value_a, caller_value_b, caller_value_c, caller_value_d };
    return kept;
}

Next renderTextWindowToBg(void) {
    SavedRegs_renderTextWindowToBg kept = render_text_window(R0, R4, R5, R6, R7);
    R4 = kept.r4;
    R5 = kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── t3_fillTextWindowTilemap ── */
/* Text window tile map: unk_2025A70 receives consecutive tile numbers from 0x21C0.
 * It is filled as three blocks of two rows of 10 tiles. Within a block the numbers
 * run down each column: upper row first, then the lower row. */
enum {
    TEXT_WINDOW_FIRST_TILE    = 0x21C0,
    TEXT_WINDOW_COLUMNS       = 10,
    TEXT_WINDOW_BLOCKS        = 3,
    TEXT_WINDOW_BLOCK_ENTRIES = 2 * TEXT_WINDOW_COLUMNS
};

void fill_text_window_tilemap(void) {
    u16 tile = TEXT_WINDOW_FIRST_TILE;
    for (u32 block = 0; block < TEXT_WINDOW_BLOCKS; block++) {
        u32 upper_row = block * TEXT_WINDOW_BLOCK_ENTRIES;
        u32 lower_row = upper_row + TEXT_WINDOW_COLUMNS;
        for (u32 col = 0; col < TEXT_WINDOW_COLUMNS; col++) {
            unk_2025A70[upper_row + col] = tile;
            tile++;
            unk_2025A70[lower_row + col] = tile;
            tile++;
        }
    }
}

/* t3_fillTextWindowTilemap: takes no arguments and returns nothing. */
Next t3_fillTextWindowTilemap(void) {
    fill_text_window_tilemap();
    RETURN_TO_CALLER();
}

/* ── nullsub_812EFD4 ── */
/* nullsub_812EFD4: a bare register save/restore and return. The original pushes r4-r7 and lr,
 * then pops r4-r7 and returns to lr, so all four registers come back unchanged.
 * Nothing is computed, so there is nothing to write back to the outputs. */
void restore_saved_registers_and_return(void) {
    /* The saved registers are already preserved; the caller's return address is in LR. */
}

/* nullsub_812EFD4(lr) -> r4 r5 r6 r7 (unchanged) */
Next nullsub_812EFD4(void) {
    restore_saved_registers_and_return();
    RETURN_TO_CALLER();
}
