/*
 * menu/status_and_library_sprites.c
 * Sprites of the MegaMan status screen and of the library.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8119ACC ── */

/* the handlers of off_8119AE0 (typed functions, called directly) */
SpriteUpdateResult build_pet_status_icon(S2008450 *obj, u32 object_addr);
SpriteUpdateResult apply_computed_palette_and_update(ObjectHeader *header);
void forward_clear_scale_counter(S2008450 *sprite_r5);

/* Selectors of off_8119AE0 (a byte offset; the ROM words, in order: 0x08119aed, 0x08119bd1, 0x08119be1). */
enum {
    RUN_BUILD_PET_STATUS_ICON_SPRITE_8119AEC = 0,
    RUN_SPRITE_APPLY_COMPUTED_PALETTE_AND_UPDATE_8119BD0 = 4,
    RUN_SPRITE_CLEAR_SCALE_COUNTER_AND_MAKE_UNSCALABLE_THUNK_8119BE0 = 8,
};

/* Picks a handler from the table by the object's current state byte and runs it.
 * The table is indexed by the raw state value, not scaled by 4. */
static void run_pet_status_handler(BattleObject *obj, u32 *last_param, u32 *last_address) {
    u32 state = obj->CurState;
    switch (state) {
    case RUN_BUILD_PET_STATUS_ICON_SPRITE_8119AEC: {
        SpriteUpdateResult update = build_pet_status_icon((S2008450 *)obj, (uintptr_t)obj);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_APPLY_COMPUTED_PALETTE_AND_UPDATE_8119BD0: {
        SpriteUpdateResult update = apply_computed_palette_and_update((ObjectHeader *)obj);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_CLEAR_SCALE_COUNTER_AND_MAKE_UNSCALABLE_THUNK_8119BE0:
        forward_clear_scale_counter((S2008450 *)obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2423b510) */
        break;
    }
}

Next sub_8119ACC(void) {
    run_pet_status_handler(G(BattleObject, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── buildPetStatusIconSprite_8119AEC ── */
/* buildPetStatusIconSprite_8119AEC: build the PET-status icon sprite of the current PET Navi:
 * pick the sprite form, initialise the sprite and its animation without a shadow, then apply
 * palette, priority and sub-entry settings. */

CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 read_event_byte_200AD04(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 pet_status_icon_index(void);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteUpdateResult apply_computed_palette_and_update(ObjectHeader *header);

enum {
    NAVI_STATS_ICON_FORM = 0x17,  /* NaviStats byte that selects the icon form */
    FORM_INDEX_FROM_STATS = 0x0C, /* first table entry used for the stats byte */
    FORM_BLOCK_FLAG_HIGH = 0x01,  /* event flag 0x163, as its two bytes */
    FORM_BLOCK_FLAG_LOW = 0x63,
    ICON_GUI_SPRITE_BYTE3 = 0x80,
    ICON_PRIORITY = 2,
    ICON_SUB_RECORD_FIELD_A = 3
};

/* Sprite-form IDs, the words of byte_8119B74. */
static const u32 kSpriteFormTable[] = {0x1B, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x62,
                                       0x5F, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D};

/* Pick the sprite-form ID the icon should display.
 *
 *  - If a PET Navi is out, its ID is the table index.
 *  - Otherwise, when the byte at 0x200AD04 is set and event flag 0x163 is clear, the index
 *    comes from the Navi's stats byte; in every other case it is 0. */
static u32 pick_sprite_form_id(void) {
    u8 navi = read_cur_pet_navi().navi;
    if (navi != 0) {
        return kSpriteFormTable[navi];
    }

    u32 stats_form = find_curpet_navi_stats_byte(0, NAVI_STATS_ICON_FORM).value;
    u32 index = 0;
    if (read_event_byte_200AD04() != 0) {
        EventFlagByte block_flag = story_flag_test_from_immediate(FORM_BLOCK_FLAG_HIGH, FORM_BLOCK_FLAG_LOW);
        if ((block_flag.value & block_flag.mask) == 0) {
            index = FORM_INDEX_FROM_STATS + stats_form;
        }
    }
    return kSpriteFormTable[index];
}

/* Build the PET-status icon sprite of the object, then apply its computed palette. */
SpriteUpdateResult build_pet_status_icon(S2008450 *obj, u32 object_addr) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    u32 form_id = pick_sprite_form_id();
    init_gui_sprite_initGuiSprite_8002770(form_id, A_byte_8119B74, object_addr, ICON_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(pet_status_icon_index(), header);
    set_sprite_priority_sprite_setPriority_8002E14(ICON_PRIORITY, header);
    slot_store_halfword_and_clear_field(0, obj);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(0, header, object_addr);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, ICON_SUB_RECORD_FIELD_A);
    obj->CurState = CUR_STATE_UPDATE;
    return apply_computed_palette_and_update(header);
}

Next buildPetStatusIconSprite_8119AEC(void) {
    SpriteUpdateResult update = build_pet_status_icon(G(S2008450, R5), R5);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_applyComputedPaletteAndUpdate_8119BD0 ── */
u32 pet_status_icon_index(void);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* sprite_applyComputedPaletteAndUpdate_8119BD0: fetch the pet's status icon palette index,
 * apply it to the sprite object, then refresh that sprite.
 * Returns what the sprite update leaves behind. */
SpriteUpdateResult apply_computed_palette_and_update(ObjectHeader *header) {
    u32 paletteIndex = pet_status_icon_index();
    set_sprite_palette(paletteIndex, header);
    return sprite_update_frame(header);
}

/* sprite_applyComputedPaletteAndUpdate_8119BD0 (0x08119BD0) */
Next sprite_applyComputedPaletteAndUpdate_8119BD0(void) {
    SpriteUpdateResult update = apply_computed_palette_and_update(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleCounterAndMakeUnscalableThunk_8119BE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8119BE0(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Tail-forwards r5 to sprite_clearScaleCounterAndMakeUnscalable_804668A.
 * The original's push {lr} / pop {pc} returns to the caller once the callee
 * finishes, so the caller's lr is restored before returning.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void forward_clear_scale_counter_with_offset_or_mask(S2008450 *sprite_r5, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8119BE0(sprite_r5, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void forward_clear_scale_counter(S2008450 *sprite_r5) {
    u32 offset_or_mask = 0;
    forward_clear_scale_counter_with_offset_or_mask(sprite_r5, &offset_or_mask);
}

/* sprite_clearScaleCounterAndMakeUnscalableThunk_8119BE0(r5 = sprite, lr = return address): forwards to the callee and returns. */
Next sprite_clearScaleCounterAndMakeUnscalableThunk_8119BE0(void) {
    u32 caller_lr = LR;
    forward_clear_scale_counter_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_setSpritePosition_8119BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *sprite_struct;
    bool z;
} call_getStructFrom2008450_result_object_setSpritePosition_8119BE8;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setSpritePosition_8119BE8
call_getStructFrom2008450_object_setSpritePosition_8119BE8(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setSpritePosition_8119BE8){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_setSpritePosition_8119BE8(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Move the sprite of the object slot `slot` to (x, y), if that slot has one.
 * Returns current_value unchanged: the original reuses that value's register to
 * hold the sprite struct for sprite_setCoordinates, then restores it. */
u32 set_object_sprite_position(u32 x, u32 y, u32 slot, u32 current_value) {
    call_getStructFrom2008450_result_object_setSpritePosition_8119BE8 sprite =
        call_getStructFrom2008450_object_setSpritePosition_8119BE8(slot);

    if (!sprite.z) {
        call_sprite_setCoordinates_object_setSpritePosition_8119BE8(x, y, sprite.sprite_struct);
    }

    return current_value;
}

/* object_setSpritePosition_8119BE8(r0 = x, r1 = y, r2 = slot); r5 is preserved */
Next object_setSpritePosition_8119BE8(void) {
    R5 = set_object_sprite_position(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── pet_getStatusIconIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_getStatusIconIndex(void) {
    return read_cur_pet_navi().navi;
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_pet_getStatusIconIndex(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_getStatusIconIndex(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 pet_navi_stats_base_or_empty(u32 base);
/* generated wrapper: pet_GetNaviStatsBaseOrEmpty_8119C58 calls its typed function pet_navi_stats_base_or_empty directly (C values, no guest registers) */
static inline u32 call_pet_GetNaviStatsBaseOrEmpty_8119C58(u32 base) {
    return pet_navi_stats_base_or_empty(base);
}

/* pet_getStatusIconIndex: 08119C08-08119C58
 * Returns the status-icon index for the active PET navi.
 *
 * The stats-byte path is used only for navi 0 while the event byte at
 * 0x200AD04 is zero; every other case starts from index 0. */

enum {
    NAVI_STATS_STATUS_ICON_BYTE = 0x10, /* NaviStats byte that picks the icon */
    STATUS_ICONS_PER_STAT_STEP = 5,
    STATUS_ICON_STAT_BASE = 0x12
};

/* Index derived from the navi's status-icon stats byte.
 * A nonzero value selects its own group of icons. Zero falls back to
 * the first entry of the navi palette index table. */
static u32 status_index_from_stats(void) {
    u32 icon_stat = call_GetCurPETNaviStatsByte_pet_getStatusIconIndex(0, NAVI_STATS_STATUS_ICON_BYTE);

    if (icon_stat != 0) {
        return icon_stat * STATUS_ICONS_PER_STAT_STEP + STATUS_ICON_STAT_BASE;
    }

    return naviPaletteIndexTable_80203EA[0];
}

u32 pet_status_icon_index(void) {
    u32 index = 0;

    /* the event byte is only checked when navi 0 is selected */
    if (call_GetCurPETNavi_pet_getStatusIconIndex() == 0 && call_notZero_eByte200AD04_pet_getStatusIconIndex()) {
        index = status_index_from_stats();
    }

    return call_pet_GetNaviStatsBaseOrEmpty_8119C58(index);
}

Next pet_getStatusIconIndex(void) {
    R0 = pet_status_icon_index();
    RETURN_TO_CALLER();
}

/* ── pet_GetNaviStatsBaseOrEmpty_8119C58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_GetNaviStatsBaseOrEmpty_8119C58(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_GetNaviStatsBaseOrEmpty_8119C58(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

/* Field id passed to GetCurPETNaviStatsByte to read the current navi's stats byte. */
#define NAVI_STATS_FIELD_ID 0x0E
/* Stats byte value meaning the navi has no stats entry. */
#define NAVI_STATS_EMPTY 0xFF

/* Distance from the stats block base to the empty entry that follows it. */
enum { NAVI_STATS_EMPTY_ENTRY_STEP = 4 };

/* Returns the stats block base, or the empty entry that follows it when the
 * current navi's stats byte is NAVI_STATS_EMPTY. */
u32 pet_navi_stats_base_or_empty(u32 base) {
    u32 navi = call_GetCurPETNavi_pet_GetNaviStatsBaseOrEmpty_8119C58();
    u32 stats_byte = call_GetCurPETNaviStatsByte_pet_GetNaviStatsBaseOrEmpty_8119C58(navi, NAVI_STATS_FIELD_ID);
    if (stats_byte == NAVI_STATS_EMPTY) {
        return base + NAVI_STATS_EMPTY_ENTRY_STEP;
    }
    return base;
}

/* pet_GetNaviStatsBaseOrEmpty_8119C58(r0 = base) -> r0 */
Next pet_GetNaviStatsBaseOrEmpty_8119C58(void) {
    R0 = pet_navi_stats_base_or_empty(R0);
    RETURN_TO_CALLER();
}

/* ── registry_setEntryStatusByKey_8119C74 ── */
/* Status bytes this function stores into a registry entry. */
enum { ENTRY_STATUS_FLAG_CLEAR = 1, ENTRY_STATUS_FLAG_SET = 0x23 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74
call_getStructFrom2008450_registry_setEntryStatusByKey_8119C74(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74){G(u8, result.address),
                                                                                   result.flagByte == 0};
}

/* Store a status byte into the registry entry found by key. If the lookup
 * finds nothing (the entry's first byte is zero), nothing is written. The
 * status stored depends on whether the flag is set. */
void registry_set_entry_status(u32 key, u32 flag) {
    call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74 entry =
        call_getStructFrom2008450_registry_setEntryStatusByKey_8119C74(key);
    if (entry.z) {
        return;
    }
    u8 status = (flag == 0) ? ENTRY_STATUS_FLAG_CLEAR : ENTRY_STATUS_FLAG_SET;
    *entry.address = status;
}

/* registry_setEntryStatusByKey_8119C74(r0 = flag, r1 = key) */
Next registry_setEntryStatusByKey_8119C74(void) {
    registry_set_entry_status(R1, R0);
    RETURN_TO_CALLER();
}

/* ── battle_petNaviGetOffsetPair_8119C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8119C94(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_sub_8119C94(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8119C94(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum { PET_NAVI_ROW_BASE = 0xB, NAVI_STATS_ROW_SELECTOR = 0x17, ALTERNATE_ROW_SET_OFFSET = 0x17, OFFSETS_PER_ROW = 2 };

/* Navi zero selects a row from one of two sets using its stats byte. */
static u32 navi_stats_row(void) {
    u32 navi = call_GetCurPETNavi_sub_8119C94();
    if (navi != 0) {
        return PET_NAVI_ROW_BASE + navi;
    }

    u32 row = call_GetCurPETNaviStatsByte_sub_8119C94(0, NAVI_STATS_ROW_SELECTOR);
    if (!call_TestEventFlagFromImmediate_sub_8119C94(EVENT_163 >> 8, EVENT_163 & 0xFF)) {
        row += ALTERNATE_ROW_SET_OFFSET;
    }

    return row;
}

/* Each row contains signed horizontal and vertical offsets. */
navi_stats_pair navi_stats_lookup(void) {
    u32 index = navi_stats_row() * OFFSETS_PER_ROW;
    navi_stats_pair pair;
    pair.x = byte_8119CCC[index];
    pair.y = byte_8119CCC[index + 1];
    return pair;
}

Next battle_petNaviGetOffsetPair_8119C94(void) {
    navi_stats_pair pair = navi_stats_lookup();
    R0 = pair.x;
    R1 = pair.y;
    RETURN_TO_CALLER();
}

/* ── ow_dispatchEventObjectState_8119D54 ── */
/*
 * ow_dispatchEventObjectState_8119D54: Proposed name: ow_dispatchEventObjectState_8119D54. Calls the per-state
 * handler of an overworld event object, chosen from a three-entry table by the object's state byte at offset
 * +8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119D54-08119D74 THUMB, bn6f asm32.s:25904). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_dispatchEventObjectState_8119D54_typed) */
static Next L_ow_dispatchEventObjectState_8119D54(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_08119D54:;
    /* 08119D54: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08119D56: ldr r0, off_8119D64 // =off_8119D68 */
    r0 = A_off_8119D68;
    /* 08119D58: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 08119D5A: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 08119D5C: mov lr, pc */
    lr = 0x8119D60;
    /* 08119D5E: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x8119D60, 0)) {
            RET_MISMATCH(0x8119D60);
        }
    }
    /* 08119D60: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 ow_dispatchEventObjectState_8119D54_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                     u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_ow_dispatchEventObjectState_8119D54);
    LR = return_address;
    return R0;
}

/*
 * ow_dispatchEventObjectState_8119D54(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_dispatchEventObjectState_8119D54(void) {
    R0 = ow_dispatchEventObjectState_8119D54_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ow_initEventObjectSprite_8119D74 ── */
/*
 * ow_initEventObjectSprite_8119D74: Proposed name: ow_initEventObjectSprite_8119D74. Initialises the sprite and
 * display state of an overworld event object, sets its state to 4, then calls the per-frame update once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119D74-08119DE8 THUMB, bn6f asm32.s:25924). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_initEventObjectSprite_8119D74_typed) */
static Next L_ow_initEventObjectSprite_8119D74(void) {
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
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
L_08119D74:;
    /* 08119D74: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08119D76: mov r4, #0xa3 */
    r4 = 0xA3;
    /* 08119D78: strb r4, [r5] */
    ST8(r5, r4);
    /* 08119D7A: mov r0, #0x2d */
    r0 = 0x2D;
    /* 08119D7C: ldr r1, off_8119DC0 // =unk_201D774 */
    r1 = A_unk_201D774;
    /* 08119D7E: ldrb r2, [r5,#4] */
    r2 = LD8(r5 + 4);
    /* 08119D80: tst r2, r2 */
    if ((r2 & r2) == 0) {
        goto L_08119D86;
    }
    /* 08119D82: beq loc_8119D86 */
    /* 08119D84: ldr r1, off_8119DC4 // =unk_2024A00 */
    r1 = A_unk_2024A00;
L_08119D86:;
    /* 08119D86: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x8119D8A | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x8119D8A);
        SYNC_CHECK(0x8119D8A, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119D8A);
    }
    /* 08119D8A: mov r0, #0 */
    r0 = 0;
    /* 08119D8C: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119D90 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x8119D90);
        SYNC_CHECK(0x8119D90, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119D90);
    }
    /* 08119D90: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x8119D94 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x8119D94);
        SYNC_CHECK(0x8119D94, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119D94);
    }
    /* 08119D94: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x8119D98 | 1u;
        CALL_LEAF(sprite_noShadow, 0x8119D98);
        SYNC_CHECK(0x8119D98, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119D98);
    }
    /* 08119D98: ldr r0, byte_8119DC8 // =0x0 */
    r0 = 0;
    /* 08119D9A: bl object_writeSubstructField30_8002FEC */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119D9E | 1u;
        CALL_LEAF(object_writeSubstructField30_8002FEC, 0x8119D9E);
        SYNC_CHECK(0x8119D9E, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119D9E);
    }
    /* 08119D9E: mov r0, #2 */
    r0 = 2;
    /* 08119DA0: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x8119DA4 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x8119DA4);
        SYNC_CHECK(0x8119DA4, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119DA4);
    }
    /* 08119DA4: ldr r0, dword_8119DBC // =0x20 */
    r0 = 0x20;
    /* 08119DA6: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119DAA | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x8119DAA);
        SYNC_CHECK(0x8119DAA, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119DAA);
    }
    /* 08119DAA: mov r0, #3 */
    r0 = 3;
    /* 08119DAC: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119DB0 | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x8119DB0);
        SYNC_CHECK(0x8119DB0, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119DB0);
    }
    /* 08119DB0: mov r0, #4 */
    r0 = 4;
    /* 08119DB2: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 08119DB4: bl ow_updateEventObjectSprite */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x8119DB8 | 1u;
        CALL_LEAF(ow_updateEventObjectSprite, 0x8119DB8);
        SYNC_CHECK(0x8119DB8, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119DB8);
    }
    /* 08119DB8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ow_initEventObjectSprite_8119D74_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_ow_initEventObjectSprite_8119D74);
    LR = return_address;
    return R0;
}

/*
 * ow_initEventObjectSprite_8119D74(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ow_initEventObjectSprite_8119D74(void) {
    R0 = ow_initEventObjectSprite_8119D74_typed(R5);
    return DONE;
}

/* ── ow_updateEventObjectSprite ── */
/*
 * ow_updateEventObjectSprite: Per-frame update for overworld event object at entry 0 of eStructArr2008450:
 * repositions it from struct+0x2C/+0x2E via sprite_setCoordinates, sets bit 0x80 on the status byte kept only
 * when EVENT_1720 or EVENT_1723 is set (otherwise stores 1 to hide it), sets sprite alpha from mosaic params,
 * runs obj_getSpriteFlag10AndRenderInfoHigh_8002F3E and the loc_8002F02 render-info helper, then calls
 * sprite_update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119DE8-08119E38 THUMB, bn6f asm32.s:25970). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_updateEventObjectSprite_typed) */
static Next L_ow_updateEventObjectSprite(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08119DE8:;
    /* 08119DE8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08119DEA: mov r0, #0 */
    r0 = 0;
    /* 08119DEC: bl getStructFrom2008450 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119DF0 | 1u;
        CALL_LEAF(getStructFrom2008450, 0x8119DF0);
        SYNC_CHECK(0x8119DF0, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8119DF0);
    }
    /* 08119DF0: mov r6, r1 */
    r6 = r1;
    /* 08119DF2: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 08119DF4: ldrh r0, [r1,#0xc] */
    r0 = LD16(r1 + 0xC);
    /* 08119DF6: ldrh r1, [r1,#0xe] */
    r1 = LD16(r1 + 0xE);
    /* 08119DF8: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119DFC | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x8119DFC);
        SYNC_CHECK(0x8119DFC, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8119DFC);
    }
    /* 08119DFC: ldrb r4, [r6] */
    r4 = LD8(r6);
    /* 08119DFE: mov r1, #0x80 */
    r1 = 0x80;
    /* 08119E00: orr r4, r1 */
    r4 = r4 | r1;
    /* 08119E02: movflag EVENT_1720 */
    r0 = 0x17;
    /* 08119E04: movs r1, #32 */
    r1 = 0x20;
    /* 08119E06: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E0A | 1u;
        CALL_DIRECT(TestEventFlagFromImmediate);
        SYNC_CHECK(0x8119E0A, R4, R5, R6, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8119E0A);
    }
    /* 08119E0A: bne loc_8119E1A */
    if (COND_NE) {
        goto L_08119E1A;
    }
    /* 08119E0C: b loc_8119E18 */
    goto L_08119E18;
L_08119E18:;
    /* 08119E18: mov r4, #1 */
    r4 = 1;
L_08119E1A:;
    /* 08119E1A: strb r4, [r5] */
    ST8(r5, r4);
    /* 08119E1C: mov r0, r6 */
    r0 = r6;
    /* 08119E1E: bl sprite_getMosaicScalingParameters */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E22 | 1u;
        CALL_LEAF(sprite_getMosaicScalingParameters, 0x8119E22);
        SYNC_CHECK(0x8119E22, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8119E22);
    }
    /* 08119E22: bl sprite_setAlpha */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E26 | 1u;
        CALL_LEAF(sprite_setAlpha, 0x8119E26);
        SYNC_CHECK(0x8119E26, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8119E26);
    }
    /* 08119E26: mov r0, r6 */
    r0 = r6;
    /* 08119E28: bl obj_getSpriteFlag10AndRenderInfoHigh_8002F3E */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E2C | 1u;
        CALL_LEAF(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E, 0x8119E2C);
        SYNC_CHECK(0x8119E2C, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8119E2C);
    }
    /* 08119E2C: bl loc_8002F02 */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E30 | 1u;
        CALL_DIRECT(loc_8002F02);
        SYNC_CHECK(0x8119E30, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8119E30);
    }
    /* 08119E30: bl sprite_update */
    {
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8119E34 | 1u;
        CALL_LEAF(sprite_update, 0x8119E34);
        SYNC_CHECK(0x8119E34, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8119E34);
    }
    /* 08119E34: pop {r4-r7,pc} */
    {
        u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ow_updateEventObjectSprite_typed(u32 pointer_receiving) {
    R5 = pointer_receiving;
    u32 return_address = LR;
    run(L_ow_updateEventObjectSprite);
    LR = return_address;
    return R0;
}

/*
 * ow_updateEventObjectSprite(r5 = pointer_receiving) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ow_updateEventObjectSprite(void) {
    R0 = ow_updateEventObjectSprite_typed(R5);
    return DONE;
}

/* ── sprite_resetScaleToUnscalable_8119E38 ── */
/*
 * sprite_resetScaleToUnscalable_8119E38: Proposed name: sprite_resetScaleToUnscalable_8119E38. Wrapper that
 * tail-calls sprite_clearScaleCounterAndMakeUnscalable_804668A, making a sprite unscalable by clearing its
 * scale counter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119E38-08119E40 THUMB, bn6f asm32.s:26007). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_resetScaleToUnscalable_8119E38_typed) */
static Next L_sprite_resetScaleToUnscalable_8119E38(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08119E38:;
    /* 08119E38: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08119E3A: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x8119E3E | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x8119E3E);
        lr = LR;
        RET_ASSERT(0x8119E3E);
    }
    /* 08119E3E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_resetScaleToUnscalable_8119E38_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_resetScaleToUnscalable_8119E38);
    LR = return_address;
    return R0;
}

/*
 * sprite_resetScaleToUnscalable_8119E38(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sprite_resetScaleToUnscalable_8119E38(void) {
    R0 = sprite_resetScaleToUnscalable_8119E38_typed(R5);
    return DONE;
}

/* ── entity_RunStateHandler_8119E40 ── */
void setup_object_sprite_sub_8119E60(S2008450 *obj);
void object_run_type_update_then_sprite(S2008450 *object);
void reset_scale_to_unscalable(S2008450 *sprite);

/* CurState is a byte offset into the handler table, so the states step by 4. */
enum { STATE_INIT_SPRITE = 0, STATE_UPDATE = 4, STATE_RESET_SCALE = 8 };

/* Runs the handler for the entity's current state. */
static void entity_run_state_handler(S2008450 *entity) {
    switch (entity->CurState) {
    case STATE_INIT_SPRITE:
        setup_object_sprite_sub_8119E60(entity);
        break;
    case STATE_UPDATE:
        object_run_type_update_then_sprite(entity);
        break;
    case STATE_RESET_SCALE:
        reset_scale_to_unscalable(entity);
        break;
    default:
        /* no such state in the handler table */
        break;
    }
}

/* entity_RunStateHandler_8119E40: 08119E40-08119E60 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr */
Next entity_RunStateHandler_8119E40(void) {
    entity_run_state_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── entity_initSpriteForState_8119E60 ── */
void clear_object_tiles(S2008450 *object);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
void object_run_type_update_then_sprite(S2008450 *object);

enum {
    OBJECT_FLAGS_VARIANT_1 = 0x23, /* object flags of variant 1 */
    OBJECT_FLAGS_OTHER = 0x83,     /* object flags of every other variant */
    GUI_SPRITE_BYTE3 = 0x80,       /* byte 3 of a newly set up GUI sprite */
    RUNTIME_FIELD_UNSET = 0xFF     /* starting value of runtime fields that hold nothing yet */
};

/* Sets up one battle object's sprite from its variant (Param1) and layout (Param2) bytes.
 * Variant 0 also clears the object's VRAM tile blocks first. The object's type update runs last. */
void setup_object_sprite_sub_8119E60(S2008450 *obj) {
    u32 variant = obj->Param1;
    u32 layout = obj->Param2;
    ObjectHeader *header = (ObjectHeader *)obj;
    u32 flags;
    u32 spriteId;
    u32 animId;
    u32 fallbackSprite;
    u32 slotValue;

    if (variant == 1) {
        flags = OBJECT_FLAGS_VARIANT_1;
    } else {
        flags = OBJECT_FLAGS_OTHER;
    }
    obj->Flags = flags;

    if (variant == 0) {
        clear_object_tiles(obj);
    }

    /* Base sprite and its graphics. */
    spriteId = dword_8119FC8[variant];
    fallbackSprite = off_8119FF8[layout][variant];
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, (uintptr_t)obj, GUI_SPRITE_BYTE3);

    animId = dword_811A01C[variant];
    set_sprite_animation_sprite_setAnimation(header, animId);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);

    /* Priority, slot list entry and palette settings from the layout tables. */
    set_sprite_priority_sprite_setPriority_8002E14(dword_811A024[layout << 2], header);

    slotValue = ((const u32 *)off_8119FD0[layout])[variant];
    slot_store_halfword_and_clear_field(slotValue, obj);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(off_811A010[layout][variant], header,
                                                                     (uintptr_t)obj);

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, off_811A02C[layout][variant]);

    /* Mark the object initialized and reset its runtime fields. */
    obj->CurState = CUR_STATE_UPDATE;
    obj->Unk_10 = RUNTIME_FIELD_UNSET;
    obj->AnimationLoaded = RUNTIME_FIELD_UNSET;
    obj->Radius = RUNTIME_FIELD_UNSET;

    object_run_type_update_then_sprite(obj);
}

/* entity_initSpriteForState_8119E60(r5 = object) */
Next entity_initSpriteForState_8119E60(void) {
    setup_object_sprite_sub_8119E60(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── menu_drawChipDescription ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MenuTableEntry read_state_table_entry(void);
typedef struct {
    u32 second_byte;
    u32 third_byte;
} call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription;
/* generated wrapper: menu_getTableEntryForStateIndex_811A268 calls its typed function read_state_table_entry directly (C values, no guest registers) */
static inline call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription
call_menu_getTableEntryForStateIndex_811A268_menu_drawChipDescription(void) {
    MenuTableEntry result = read_state_table_entry();
    return (call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription){result.second_byte,
                                                                                          result.third_byte};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_draw_chip_description_chipData *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_draw_chip_description_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void clear_object_tiles(S2008450 *object);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    CLEAR_ENTRY_FIRST_CHIP = 0x140, /* chip index that the clear entries are counted from */
    CLEAR_ENTRIES_PER_CHIP = 5,
    LAST_CHIP_OF_FIRST_SCRIPT = 0xFF, /* higher chips are described by the second script */
    DESC_WIDTH = 9,
    CLEAR_LINES = 5,
    DESC_LINES = 4,
};

/* Object tile numbers of the description area; layout as this function uses it. */
typedef struct {
    u32 clear_tile;
    u32 unk_04;
    u32 text_tile;
} ChipDescTiles;

/* Draw the selected chip's description in the chip-info menu.
 * Blanks the object's tiles instead when there is no chip, the menu table entry
 * rejects it, or the chip has no description pointer. */
void draw_chip_description(S2008450 *menu, u16 *clear_script, u16 *first_desc_script, u16 *second_desc_script) {
    u32 chip = menu->ChipIndex;
    bool show_empty = false;

    if (chip == 0) {
        show_empty = true;
    } else {
        call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription entry =
            call_menu_getTableEntryForStateIndex_811A268_menu_drawChipDescription();
        if (entry.third_byte == 0 && entry.second_byte != 0) {
            show_empty = true;
        } else {
            Rec_draw_chip_description_chipData *chip_data = call_getChip8021DA8(chip);
            if (chip_data->unk_24 == 0) {
                show_empty = true;
            }
        }
    }

    if (show_empty) {
        clear_object_tiles(menu);
        return;
    }

    /* Clear the chip description tile area */
    {
        u32 entry_index = (menu->ChipIndex - CLEAR_ENTRY_FIRST_CHIP) * CLEAR_ENTRIES_PER_CHIP + menu->Animation;
        u32 work_buffer = off_8119FF0[menu->Param2];
        const ChipDescTiles *tiles = (const ChipDescTiles *)off_8119FD0[menu->Param2];
        u32 vram_dest = (tiles->clear_tile << 5) + A_vObjectTiles;

        render_text_entry(clear_script, entry_index, work_buffer, vram_dest, DESC_WIDTH, CLEAR_LINES, A_dword_86B7AE0,
                          0);
    }

    /* Render the description text */
    {
        u32 text_chip = menu->ChipIndex;
        u16 *script = (text_chip > LAST_CHIP_OF_FIRST_SCRIPT) ? second_desc_script : first_desc_script;
        u32 work_buffer = off_8119FE8[menu->Param2];
        const ChipDescTiles *tiles = (const ChipDescTiles *)off_8119FD0[menu->Param2];
        u32 vram_dest = (tiles->text_tile << 5) + A_vObjectTiles;

        render_text_entry(script, text_chip & 0xFF, work_buffer, vram_dest, DESC_WIDTH, DESC_LINES,
                          A_textFontGlyphTiles_86A5D60, 0);
    }
}

/* menu_drawChipDescription(r5 = menu struct, r10) -> r5, r10, r11; r4-r7 preserved */
Next menu_drawChipDescription(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chip_description(G(S2008450, R5), G(u16, A_chipDescClearTileBuffer), G(u16, A_TextScriptChipDescriptions0),
                          G(u16, A_TextScriptChipDesc1));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_clearVramTileBlocks_8119F88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8119F88(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

enum { FIRST_TILE_BLOCK_BYTES = 0xA00, SECOND_TILE_BLOCK_BYTES = 0x780 };

/* The tile block record of this object: its Param2 selects the entry of the table at off_8119FD0. */
static ObjectTileBlocks *object_tile_blocks_sub_8119F88(S2008450 *object) {

    return off_8119FD0[object->Param2];
}

/* Address of a tile in object VRAM (32 bytes per tile). */
static u32 object_tile_address_sub_8119F88(u32 tile) {
    return (tile << 5) + A_vObjectTiles;
}

/* Zero the object's two tile blocks in object VRAM. The second block is looked up after the first clear. */
void clear_object_tiles(S2008450 *object) {
    u32 first_block = object_tile_address_sub_8119F88(object_tile_blocks_sub_8119F88(object)->FirstTile);
    call_ZeroFillByEightWords_sub_8119F88(first_block, FIRST_TILE_BLOCK_BYTES);

    u32 second_block = object_tile_address_sub_8119F88(object_tile_blocks_sub_8119F88(object)->SecondTile);
    call_ZeroFillByEightWords_sub_8119F88(second_block, SECOND_TILE_BLOCK_BYTES);
}

/* object_clearVramTileBlocks_8119F88(r5 = object, r0 preserved) -> no results */
Next object_clearVramTileBlocks_8119F88(void) {
    clear_object_tiles(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runTypeUpdateThenSpriteUpdate_811A0A4 ── */
void dispatch_state_handler_stateObj_dispatchByStateByte_811A0CC(S2008450 *obj);
ObjectHeader *object_runUpdateDispatch(S2008450 *menu);
void return_to_caller_only_object_noOp_811A1E8(void);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* What the object is: indices of off_811A0BC (stateObj_dispatchByStateByte_811A0CC, object_runUpdateDispatch_811A190,
 * object_noOp_811A1E8, stateObj_dispatchByStateByte_811A0CC) */
enum { OBJECT_KIND_STATES = 0, OBJECT_KIND_MENU = 1, OBJECT_KIND_STILL = 2, OBJECT_KIND_STATES_2 = 3 };

/* One frame of an object: run what belongs to its kind and update its sprite. */
void object_run_type_update_then_sprite(S2008450 *object) {
    switch (object->Param1) {
    case OBJECT_KIND_STATES:
    case OBJECT_KIND_STATES_2:
        dispatch_state_handler_stateObj_dispatchByStateByte_811A0CC(object);
        break;
    case OBJECT_KIND_MENU:
        object_runUpdateDispatch(object);
        break;
    case OBJECT_KIND_STILL:
        return_to_caller_only_object_noOp_811A1E8();
        break;
    default: /* no such kind in the table */
        break;
    }
    sprite_update_frame((ObjectHeader *)object);
}

Next object_runTypeUpdateThenSpriteUpdate_811A0A4(void) {
    object_run_type_update_then_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── stateObj_dispatchByStateByte_811A0CC ── */
void update_cached_state(Rec_update_cached_state_obj *obj);
S2008450 *battle_initScalableSpriteObject(S2008450 *object);
void npc_clear_busy_and_reset_state(BattleObject *npc);
void stateObj_advanceToState0x10(S2008450 *obj, u16 *clear_script, u16 *first_desc_script, u16 *second_desc_script);
ObjectHeader *sprite_scaleShrinkStep(S2008450 *sprite);

/* Actions of the state object: offsets into the jump table at 0x0811A0E0, so multiples of 4. */
enum {
    STATE_ACTION_CACHE_PENDING = 0x00,
    STATE_ACTION_INIT_SPRITE = 0x04,
    STATE_ACTION_CLEAR_BUSY = 0x08,
    STATE_ACTION_SHOW_TEXT = 0x0C,
    STATE_ACTION_SHRINK = 0x10
};

/* Run the handler of the object's current action. */
void dispatch_state_handler_stateObj_dispatchByStateByte_811A0CC(S2008450 *obj) {
    switch (obj->CurAction) {
    case STATE_ACTION_CACHE_PENDING:
        update_cached_state((Rec_update_cached_state_obj *)obj);
        break;
    case STATE_ACTION_INIT_SPRITE:
        battle_initScalableSpriteObject(obj);
        break;
    case STATE_ACTION_CLEAR_BUSY:
        npc_clear_busy_and_reset_state((BattleObject *)obj);
        break;
    case STATE_ACTION_SHOW_TEXT:
        stateObj_advanceToState0x10(obj, (u16 *)(uintptr_t)A_chipDescClearTileBuffer,
                                    (u16 *)(uintptr_t)A_TextScriptChipDescriptions0,
                                    (u16 *)(uintptr_t)A_TextScriptChipDesc1);
        break;
    case STATE_ACTION_SHRINK:
        sprite_scaleShrinkStep(obj);
        break;
    default: /* past the table: never stored */
        break;
    }
}

/* stateObj_dispatchByStateByte_811A0CC(r5 = state object) */
Next stateObj_dispatchByStateByte_811A0CC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_state_handler_stateObj_dispatchByStateByte_811A0CC(G(S2008450, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── stateObj_cachePendingStateIfChanged_811A0F4 ── */
/* Value written to the state byte (+0x09) after the cache is refreshed, so the
 * state machine notices the change and reprocesses the object. */
enum { STATE_CACHE_CHANGED = 4 };

/* Caches the object's pending state: when the pending id (+0x18) differs from the
 * cached id (+0x1A), or the pending halfword (+0x0E) differs from +0x10, or the pending
 * byte (+0x0C) differs from +0x0D, copy all three into their cached fields and set the
 * byte at +0x09 to STATE_CACHE_CHANGED. Nothing is written when the cache already matches. */
void update_cached_state(Rec_update_cached_state_obj *obj) {
    u16 pending_hw = obj->unk_0E;
    u8 pending_b = obj->unk_0C;
    u16 pending_id = obj->unk_18;
    u16 cached_id = obj->unk_1A;

    if (pending_id == cached_id && pending_hw == obj->unk_10 && pending_b == obj->unk_0D) {
        return;
    }

    obj->unk_1A = pending_id;
    obj->unk_10 = pending_hw;
    obj->unk_0D = pending_b;
    obj->unk_09 = STATE_CACHE_CHANGED;
}

/* stateObj_cachePendingStateIfChanged_811A0F4(object in R5) -> R5 unchanged; R0, R1, R3 and the flags are clobbered */
Next stateObj_cachePendingStateIfChanged_811A0F4(void) {
    update_cached_state(G(Rec_update_cached_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initScalableSpriteObject_811A11C ── */
ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    INITIAL_SCALE_X = 0x90, /* also kept in the object's Scale byte */
    INITIAL_SCALE_Y = 0x40,
    /* this object's action after setup; not a BattleObject, so CUR_ACTION_DELAY_WAIT is not used */
    ACTION_AFTER_SPRITE_SETUP = 8
};

/* Set up a battle object's scalable sprite: record the starting scale, make the
 * sprite scalable, apply the X/Y scale parameters and set the object's action.
 * Returns the object. */
S2008450 *battle_initScalableSpriteObject(S2008450 *object) {
    object->Scale = INITIAL_SCALE_X;
    sprite_make_scalable((ObjectHeader *)object, 0);
    apply_scale_parameters(0, INITIAL_SCALE_X, INITIAL_SCALE_Y, (ObjectHeader *)object);
    object->CurAction = ACTION_AFTER_SPRITE_SETUP;
    return object;
}

/* battle_initScalableSpriteObject_811A11C(r5 = object) -> r5 */
Next battle_initScalableSpriteObject_811A11C(void) {
    R5 = (u32)(uintptr_t)battle_initScalableSpriteObject(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_ClearBusyFlagAndResetState_811A138 ── */
/* Busy flag in the NPC object's flags byte (bit 1). */
#define NPC_FLAG_BUSY   0x02
#define NPC_STATE_RESET 0x0C

/* Clear the busy flag and reset the NPC's state byte (CurAction), which restarts its state timer.
 * Nothing is returned: callers do not read any scratch values left by this work. */
void npc_clear_busy_and_reset_state(BattleObject *npc) {
    npc->Flags &= ~NPC_FLAG_BUSY;
    npc->CurAction = NPC_STATE_RESET;
}

/* npc_ClearBusyFlagAndResetState_811A138(r5 = npc) -> (none); returns via lr */
Next npc_ClearBusyFlagAndResetState_811A138(void) {
    npc_clear_busy_and_reset_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── stateObj_advanceToState0x10_811A148 ── */
void draw_chip_description(S2008450 *menu, u16 *clear_script, u16 *first_desc_script, u16 *second_desc_script);

typedef struct {
    ObjectHeader *sprite;
} call_sprite_scaleShrinkStep_811A160_result;
ObjectHeader *sprite_scaleShrinkStep(S2008450 *sprite);
/* generated wrapper: sprite_scaleShrinkStep_811A160 calls its typed function sprite_scaleShrinkStep directly (C values, no guest registers) */
static inline call_sprite_scaleShrinkStep_811A160_result call_sprite_scaleShrinkStep_811A160(S2008450 *r5) {
    ObjectHeader *result = sprite_scaleShrinkStep(r5);
    return (call_sprite_scaleShrinkStep_811A160_result){result};
}

/* The shared state-0x10 names belong to battle and overworld NPC objects, not to this menu object. */
enum { STATE_SHRINK_STEP = 0x10 };

/* Advance the state object to the shrink-step state and step it once.
 * If its first parameter byte is zero, the chip description is drawn first. */
void stateObj_advanceToState0x10(S2008450 *obj, u16 *clear_script, u16 *first_desc_script, u16 *second_desc_script) {
    if (obj->Param1 == 0) {
        draw_chip_description(obj, clear_script, first_desc_script, second_desc_script);
    }

    obj->CurAction = STATE_SHRINK_STEP;
    call_sprite_scaleShrinkStep_811A160(obj);
}

/* stateObj_advanceToState0x10_811A148: r5 = state object, kept across the call. */
Next stateObj_advanceToState0x10_811A148(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    stateObj_advanceToState0x10(G(S2008450, R5), G(u16, A_chipDescClearTileBuffer),
                                G(u16, A_TextScriptChipDescriptions0), G(u16, A_TextScriptChipDesc1));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_scaleShrinkStep_811A160 ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    SHRINK_SCALE_STEP = 0x20,   /* scale lost per call */
    SHRINK_SCALE_END = 0x40,    /* the shrink ends at or below this; also the second scale value while it runs */
    SHRINK_SCALE_RESTART = 0xC0 /* scale left in the object when the shrink ends */
};

/* Shrink step of a sprite's scale-out animation. Makes the object visible,
 * lowers its scale by one step, and applies it while it stays above the end
 * value. Once it reaches the end value, it resets the scale and the current
 * action, and makes the sprite unscalable. Returns the sprite pointer. */
ObjectHeader *sprite_scaleShrinkStep(S2008450 *sprite) {
    ObjectHeader *object = (ObjectHeader *)sprite;
    s32 scale;

    sprite->Flags |= OBJECT_FLAG_VISIBLE;
    scale = sprite->Scale - SHRINK_SCALE_STEP;
    sprite->Scale = scale;

    if (scale > SHRINK_SCALE_END) {
        apply_scale_parameters(0, scale, SHRINK_SCALE_END, object);
    } else {
        sprite->Scale = SHRINK_SCALE_RESTART;
        sprite->CurAction = 0;
        /* the pass-through value only comes back in a result that is not used */
        sprite_makeUnscalable_body(object, 0);
    }
    return object;
}

/* sprite_scaleShrinkStep_811A160: r5 = sprite -> r5 */
Next sprite_scaleShrinkStep_811A160(void) {
    R5 = (u32)(uintptr_t)sprite_scaleShrinkStep(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runUpdateDispatch_811A190 ── */
/* object_runUpdateDispatch_811A190: 0811A190-0811A1B0 THUMB
 *
 * Per-frame update of a submenu object: runs the handler selected by the
 * object's CurAction byte, then the two shared sprite attribute updates on
 * the same object. Returns the object as the last update hands it back.
 */

void update_chip_preview_sprite(S2008450 *menu, ObjectHeader *sprite);
void update_sprite_flags_from_menu_state(ObjectHeader *header);
ObjectHeader *update_sprite_state_bits(ObjectHeader *sprite);

/* Byte offsets into the handler table (off_811A1AC). */
enum { HANDLER_CHIP_PREVIEW = 0 };

ObjectHeader *object_runUpdateDispatch(S2008450 *menu) {
    /* The same object, seen through its sprite header. */
    ObjectHeader *sprite = (ObjectHeader *)menu;

    switch (menu->CurAction) {
    case HANDLER_CHIP_PREVIEW:
        update_chip_preview_sprite(menu, sprite);
        break;
    default:
        /* past the end of the one-entry table: out of domain */
        break;
    }

    update_sprite_flags_from_menu_state(sprite);
    return update_sprite_state_bits(sprite);
}

Next object_runUpdateDispatch_811A190(void) {
    R5 = (u32)(uintptr_t)object_runUpdateDispatch(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPreviewSprite_811A1B0 ── */
/* layout as this function uses it: the palette selector inside a chip data record */
typedef struct {
    u8 pad_00[7];
    u8 paletteIndex;
} ChipPreviewRecord;

enum {
    PREVIEW_HOLD_FLAG = 1 << 1 /* gate flag: keep the current preview while the cursor is unchanged */
};

CursorCompare compare_cursor_bytes(S2008450 *cursorBlock);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

/*
 * Update the chip-preview sprite palette of a submenu line.
 *
 * Nothing happens when the cursor bytes match and the hold flag is set.
 * Otherwise the selected chip's palette is looked up, remapped through
 * byte_811A1E0 and applied to the sprite, and the current selection is
 * saved as the previous one.
 */
void update_chip_preview_sprite(S2008450 *menu, ObjectHeader *sprite) {
    CursorCompare cursor = compare_cursor_bytes(menu);

    if (cursor.paletteStep == cursor.frameCounter) {
        if ((*menu->FlagBytes & PREVIEW_HOLD_FLAG) != 0) {
            return;
        }
    }

    u16 chip_index = menu->ChipIndex;
    u8 cursor_byte = menu->Animation;

    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(chip_index);
    const ChipPreviewRecord *record = (const ChipPreviewRecord *)chip.addr;
    set_sprite_palette(byte_811A1E0[record->paletteIndex], sprite);

    /* Remember what is shown now. */
    menu->Unk_10 = chip_index;
    menu->AnimationLoaded = cursor_byte;
}

Next submenu_updateChipPreviewSprite_811A1B0(void) {
    update_chip_preview_sprite(G(S2008450, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_noOp_811A1E8 ── */
/* object_noOp_811A1E8: "push {lr}; pop {pc}" is a bare return to the caller.
 * Nothing is computed and no register is written, so the typed part is empty. */
void return_to_caller_only_object_noOp_811A1E8(void) {
}

/* Thin adapter: the original only returns, leaving every register as it was. */
Next object_noOp_811A1E8(void) {
    return_to_caller_only_object_noOp_811A1E8();
    RETURN_TO_CALLER();
}

/* ── sprite_resetScaleToUnscalable_811A1EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaleToUnscalable_811A1EC(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clear the sprite's scale counter and make it unscalable. Pure pass-through:
 * the callee's results (r0-r7 and flags) are left in place for the caller.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void reset_scale_to_unscalable_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaleToUnscalable_811A1EC(sprite,
                                                                                                 offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void reset_scale_to_unscalable(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    reset_scale_to_unscalable_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_resetScaleToUnscalable_811A1EC(r5 = sprite) -> r2, r3 */
Next sprite_resetScaleToUnscalable_811A1EC(void) {
    reset_scale_to_unscalable_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── setSlotFieldsFromStartTo3_811A1F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_set_slot_fields_from_start_to_3_entry *address;
    bool z;
} call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4
call_getStructFrom2008450_setSlotFieldsFromStartTo3_811A1F4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4){
        G(Rec_set_slot_fields_from_start_to_3_entry, result.address), result.flagByte == 0};
}

enum { ENTITY_SLOT_COUNT = 4 };

/* Writes three fields into each entry of the slot table from start_index up to the last entity slot.
 * Entries whose in-use byte is zero are skipped.
 * The loop body runs at least once, even when start_index is already past the last slot. */
void set_slot_fields_from_start_to_3(u16 slot_id, u8 slot_kind, s32 start_index, u16 slot_flag) {
    s32 index = start_index;
    do {
        call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4 found =
            call_getStructFrom2008450_setSlotFieldsFromStartTo3_811A1F4(index);
        if (!found.z) {
            Rec_set_slot_fields_from_start_to_3_entry *entry = found.address;
            entry->unk_0E = slot_id;
            entry->unk_0C = slot_kind;
            entry->unk_18 = slot_flag;
        }
        index++;
    } while (index < ENTITY_SLOT_COUNT);
}

/* setSlotFieldsFromStartTo3_811A1F4(r0 = slot_id, r1 = slot_kind, r2 = start_index, r3 = slot_flag) */
Next setSlotFieldsFromStartTo3_811A1F4(void) {
    set_slot_fields_from_start_to_3((u16)R0, (u8)R1, (s32)R2, (u16)R3);
    RETURN_TO_CALLER();
}

/* ── sprite_moveSlotGroupXY_811A220 ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Number of consecutive sprite slots in one group. */
#define SPRITE_GROUP_SLOT_COUNT 4

/* Move every in-use slot of the group starting at first_slot to (x, y); empty slots are skipped. */
void move_live_slots(u32 x, u32 y, u32 first_slot) {
    s32 slot = first_slot;
    s32 end = (s32)first_slot + SPRITE_GROUP_SLOT_COUNT;

    do {
        StructEntryLookup found = lookup_struct_entry(slot);
        if (found.flagByte != 0) {
            set_sprite_coordinates(x, y, found.address);
        }
        slot++;
    } while (slot < end);
}

/* sprite_moveSlotGroupXY_811A220(x, y, first slot) -> sprite sub-block of the last slot moved */
Next sprite_moveSlotGroupXY_811A220(void) {
    move_live_slots(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── submenu_compareCursorBytes_811A24C ── */
enum { CURSOR_COMPARE_SKIP_FIRST = 2, CURSOR_COMPARE_SKIP_LAST = 3 };

/* The two skip states leave the cursor comparison equal. */
CursorCompare compare_cursor_bytes(S2008450 *cursorBlock) {
    CursorCompare result;
    u32 mode = cursorBlock->Param2;

    if (mode == CURSOR_COMPARE_SKIP_FIRST || mode == CURSOR_COMPARE_SKIP_LAST) {
        result.paletteStep = mode;
        result.frameCounter = mode;
        return result;
    }

    result.paletteStep = sSubmenu.PaletteStep;
    result.frameCounter = sSubmenu.FrameCounter;
    return result;
}

/* submenu_compareCursorBytes_811A24C: r5 = cursor block -> nz */
Next submenu_compareCursorBytes_811A24C(void) {
    CursorCompare cmp = compare_cursor_bytes(G(S2008450, R5));
    SET_FLAGS_CMP(cmp.paletteStep, cmp.frameCounter);
    RETURN_TO_CALLER();
}

/* ── menu_getTableEntryForStateIndex_811A268 ── */
/* menu_getTableEntryForStateIndex_811A268 (0811A268): reads a 4-byte entry from the state table.
 * The entry's index in the table at dword_201FC20 is the sum of the halfwords at +0x40 and +0x3C
 * of the menu block. The block is sSubmenu when the byte at sSubmenu is 8, otherwise unk_2037780.
 * Returns the entry's first halfword, its byte at +2 and its byte at +3. */

enum {
    /* value of sSubmenu's first byte for which sSubmenu itself holds the state index */
    SUBMENU_STATE_OWN_INDEX = 8
};

/* The menu block that holds the state index: sSubmenu in its own-index state, else unk_2037780.
 * Both are viewed through the layout of the two index halfwords. */
static Rec_read_state_table_entry_block *state_table_block(void) {
    if (sSubmenu.idx_00 == SUBMENU_STATE_OWN_INDEX) {
        return (Rec_read_state_table_entry_block *)&sSubmenu;
    }
    return (Rec_read_state_table_entry_block *)&unk_2037780;
}

MenuTableEntry read_state_table_entry(void) {
    Rec_read_state_table_entry_block *block = state_table_block();
    u32 index = block->unk_40 + block->unk_3C;
    Rec_dword_201FC20 *entry = &dword_201FC20[index];

    MenuTableEntry result;
    result.first_half = entry->unk_00_u16;
    result.second_byte = entry->unk_02;
    result.third_byte = entry->unk_03;
    return result;
}

Next menu_getTableEntryForStateIndex_811A268(void) {
    MenuTableEntry entry = read_state_table_entry();
    R0 = entry.first_half;
    R1 = entry.second_byte;
    R2 = entry.third_byte;
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteUnk0x2cFromMenuState_811A29C ── */
SpriteScriptParam get_sprite_script_param(ObjectHeader *header);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
MenuTableEntry read_state_table_entry(void);

enum {
    FIRST_FLAGGED_ENTRY_ID = 0x140, /* table entry id that maps to byte_8124B1C[0] */
    PARAM_FLAG_BITS = 0x7E,         /* the flag bits of the script parameter set here */
    DEFAULT_PARAM_FLAGS = 0x3E,     /* flag bits used when the entry does not apply */
    TOP_PARAM_FLAG = 0x40,          /* flag bit cleared for a table byte of 0 */
    SHIFT_LIMIT = 32                /* a shift this large or larger leaves no bit */
};

/* Update the flag bits of the object's sprite script parameter from the menu state's table entry.
 * When the entry applies, all the flag bits are set except the one its byte_8124B1C byte selects
 * (counted down from the top flag); otherwise the default flags replace them. */
void update_sprite_flags_from_menu_state(ObjectHeader *header) {
    MenuTableEntry entry = read_state_table_entry();
    u32 entry_id = entry.first_half;

    if (entry_id != 0 && (entry.third_byte != 0 || entry.second_byte == 0)) {
        u32 flag_shift = byte_8124B1C[entry_id - FIRST_FLAGGED_ENTRY_ID];
        u32 cleared_flag = (flag_shift < SHIFT_LIMIT) ? ((u32)TOP_PARAM_FLAG >> flag_shift) : 0;
        u32 script_param = get_sprite_script_param(header).scriptParam | PARAM_FLAG_BITS;
        store_script_param(header, script_param & ~cleared_flag);
    } else {
        u32 script_param = get_sprite_script_param(header).scriptParam;
        store_script_param(header, (script_param & ~PARAM_FLAG_BITS) | DEFAULT_PARAM_FLAGS);
    }
}

Next object_updateSpriteUnk0x2cFromMenuState_811A29C(void) {
    update_sprite_flags_from_menu_state(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── menu_setStateSpriteAttrField_811A2EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MenuTableEntry read_state_table_entry(void);
typedef struct {
    u32 first_half;
    u32 second_byte;
    u32 third_byte;
} call_menu_getTableEntryForStateIndex_811A268_result;
/* generated wrapper: menu_getTableEntryForStateIndex_811A268 calls its typed function read_state_table_entry directly (C values, no guest registers) */
static inline call_menu_getTableEntryForStateIndex_811A268_result call_menu_getTableEntryForStateIndex_811A268(void) {
    MenuTableEntry result = read_state_table_entry();
    return (call_menu_getTableEntryForStateIndex_811A268_result){result.first_half, result.second_byte,
                                                                 result.third_byte};
}

SpriteScriptParam get_sprite_script_param(ObjectHeader *header);
/* generated wrapper: sprite_getUnk0x2c calls its typed function get_sprite_script_param directly (C values, no guest registers) */
static inline u32 call_sprite_getUnk0x2c(ObjectHeader *header) {
    return get_sprite_script_param(header).scriptParam;
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

#define SPRITE_STATE_FIELD_MASK  0x1FC0u
#define SPRITE_STATE_DEFAULT     0x0F80u
#define SPRITE_STATE_TOP_BIT     0x1000u
#define SPRITE_SCRIPT_PARAM_BITS 32u

/* Fill the sprite state field and clear the selected bit, or restore its default. */
ObjectHeader *update_sprite_state_bits(ObjectHeader *sprite) {
    call_menu_getTableEntryForStateIndex_811A268_result menu = call_menu_getTableEntryForStateIndex_811A268();
    u32 script_param;

    if (menu.first_half != 0 && (menu.third_byte != 0 || menu.second_byte == 0)) {
        /* Only the low byte of the shift count is used. */
        u32 shift = (menu.third_byte + 1) & 0xFF;
        u32 selected_bit = shift < SPRITE_SCRIPT_PARAM_BITS ? SPRITE_STATE_TOP_BIT >> shift : 0;

        script_param = call_sprite_getUnk0x2c(sprite);
        script_param = (script_param | SPRITE_STATE_FIELD_MASK) & ~selected_bit;
    } else {
        script_param = call_sprite_getUnk0x2c(sprite);
        script_param = (script_param & ~SPRITE_STATE_FIELD_MASK) | SPRITE_STATE_DEFAULT;
    }

    call_sprite_setUnk0x2c(script_param, sprite);
    return sprite;
}

/* menu_setStateSpriteAttrField_811A2EC: r5 = sprite -> r5 (unchanged). */
Next menu_setStateSpriteAttrField_811A2EC(void) {
    R5 = (u32)(uintptr_t)update_sprite_state_bits(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}
