/*
 * menu/event_scene_sprites.c
 * Sprites of special scenes: enemy roster, beast scenes, cutscene pictures, digits and gauges of the minigames.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── sprite_runStateHandler_811DC34 ── */
/* The object's state byte. It is already scaled by 4, as a byte offset into the
 * original's handler table. */
enum { STATE_INIT = 0, STATE_UPDATE = 4, STATE_CLEAR_SCALE_sprite_runStateHandler_811DC34 = 8 };

SpriteUpdateResult init_sprite_object_at_fixed_position(BattleObject *object, u32 palette_record);
SpriteUpdateResult update_sprite_if_flagged(ObjectHeader *object, u32 palette_record, u32 update_leftover);
void tail_clear_scale_counter_and_make_unscalable_sub_811DC80(S2008450 *sprite_arg);

/* Run the handler for the object's current state. The init and update handlers
 * hand back a palette record and the last sub-frame index; the clear-scale
 * handler leaves both outputs to its own callees. */
static void run_object_state(S2008450 *object, u32 *palette_record, u32 *last_sub_frame) {
    switch (object->CurState) {
    case STATE_INIT: {
        SpriteUpdateResult result = init_sprite_object_at_fixed_position((BattleObject *)object, *palette_record);

        *palette_record = result.palette_record;
        *last_sub_frame = result.last_sub_frame;
        break;
    }
    case STATE_UPDATE: {
        SpriteUpdateResult result = update_sprite_if_flagged((ObjectHeader *)object, *palette_record, *last_sub_frame);

        *palette_record = result.palette_record;
        *last_sub_frame = result.last_sub_frame;
        break;
    }
    case STATE_CLEAR_SCALE_sprite_runStateHandler_811DC34:
        tail_clear_scale_counter_and_make_unscalable_sub_811DC80(object);
        break;
    default:
        /* no handler for any other state */
        break;
    }
}

/* sprite_runStateHandler_811DC34(r5 = object) */
Next sprite_runStateHandler_811DC34(void) {
    u32 return_addr = LR;
    run_object_state(G(S2008450, R5), &R2, &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_initStateAndCoordinates_811DC54 ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_sprite_if_flagged(ObjectHeader *object, u32 palette_record, u32 update_leftover);

enum {
    PLACED_SPRITE_SCREEN_X = 0xB0,
    PLACED_SPRITE_SCREEN_Y = 0x40,
    PLACED_SPRITE_STATE = 4,
};

/* Activate the object, put its sprite at its fixed screen position and update the sprite.
 * The object is left in the placed state. */
SpriteUpdateResult init_sprite_object_at_fixed_position(BattleObject *object, u32 palette_record) {
    SpriteBlock sprite_block;

    object->Flags = OBJECT_FLAG_ACTIVE;
    object->CurState = PLACED_SPRITE_STATE;
    sprite_block = set_sprite_coordinates(PLACED_SPRITE_SCREEN_X, PLACED_SPRITE_SCREEN_Y, object);

    /* The original stores the state again after positioning the sprite. */
    object->CurState = PLACED_SPRITE_STATE;
    return update_sprite_if_flagged((ObjectHeader *)object, palette_record, sprite_block.block);
}

Next sprite_initStateAndCoordinates_811DC54(void) {
    SpriteUpdateResult result = init_sprite_object_at_fixed_position(G(BattleObject, R5), R2);
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_updateIfFlagSet ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Bit of the object's Flags byte that must be set for it to be updated. */
#define SPRITE_UPDATE_FLAG 2

/* Run sprite_update on the object only if its update flag is set.
 * When it is skipped, the result is the Flags byte, and the palette record and
 * leftover value passed in are handed back unchanged. */
SpriteUpdateResult update_sprite_if_flagged(ObjectHeader *object, u32 palette_record, u32 update_leftover) {
    u8 flags = object->Flags;

    if (flags & SPRITE_UPDATE_FLAG) {
        return sprite_update_frame(object);
    }

    SpriteUpdateResult skipped = {flags, 0, palette_record, update_leftover, 0};
    return skipped;
}

Next sprite_updateIfFlagSet(void) {
    SpriteUpdateResult result = update_sprite_if_flagged(G(ObjectHeader, R5), R2, R3);
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleState_811DC80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811DC80(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Tail-style forwarder: clears the sprite's scale counter and makes it unscalable.
 * The callee leaves its results in r0-r7 and the flags, so nothing else is needed here.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void tail_clear_scale_counter_and_make_unscalable_sub_811DC80_with_offset_or_mask(S2008450 *sprite_arg,
                                                                                  u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811DC80(sprite_arg, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void tail_clear_scale_counter_and_make_unscalable_sub_811DC80(S2008450 *sprite_arg) {
    u32 offset_or_mask = 0;
    tail_clear_scale_counter_and_make_unscalable_sub_811DC80_with_offset_or_mask(sprite_arg, &offset_or_mask);
}

/* sprite_clearScaleState_811DC80(r5 = sprite) -> r2, r3. The original saves lr, calls the helper and
 * returns to the saved lr, so lr comes back unchanged. */
Next sprite_clearScaleState_811DC80(void) {
    u32 return_addr = LR;
    tail_clear_scale_counter_and_make_unscalable_sub_811DC80_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_loadEnemySprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *address;
    bool z;
} call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){result.address, result.flagByte == 0};
}

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_battle_loadEnemySprite(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_loadEnemySprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_loadEnemySprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_loadEnemySprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_loadEnemySprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_battle_loadEnemySprite(u32 priority, ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battle_loadEnemySprite(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, G(S2008450, slot));
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_battle_loadEnemySprite(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_battle_loadEnemySprite(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

void set_cursor_pos_from_table(u32 entry, BattleObject *sprite);
/* generated wrapper: sprite_setCursorPosFromCoordTable calls its typed function set_cursor_pos_from_table directly (C values, no guest registers) */
static inline void call_sprite_setCursorPosFromCoordTable(u32 entry, BattleObject *sprite) {
    set_cursor_pos_from_table(entry, sprite);
}

#define GFX_COMPRESSED_FLAG 0x80000000u

enum {
    DECOMPRESSED_GFX_HEADER_SIZE = 4,      /* bytes skipped at the start of unpacked graphics */
    ENEMY_SPRITE_SLOT_LIST_HALFWORD = 0x80 /* halfword put in the enemy sprite's slot list entry */
};

/* Set up the battle GUI sprite for an enemy in the given sprite slot.
 * Does nothing further if the slot lookup fails or the enemy has no graphics entry. */
void load_enemy_sprite(u32 enemyId, u32 slotIndex) {
    call_getStructFrom2008450_result slot = call_getStructFrom2008450(slotIndex);
    if (slot.z) {
        return;
    }

    BattleObject *sprite = slot.address;
    sprite->Flags = OBJECT_FLAG_ACTIVE;

    u32 wordOffset = enemyId << 2;
    u32 gfxEntry = byte_811DD94[wordOffset / sizeof(*byte_811DD94)];
    if (gfxEntry == 0) {
        return;
    }

    /* Compressed graphics are unpacked to a work buffer, skipping its header.
     * Otherwise the original leaves the graphics table address as the second argument. */
    u32 gfxData = A_byte_811DD94;
    if (gfxEntry & GFX_COMPRESSED_FLAG) {
        bios_lz77_unpack((const void *)(uintptr_t)(gfxEntry & ~GFX_COMPRESSED_FLAG), A_unk_20212F8);
        gfxData = A_unk_20212F8 + DECOMPRESSED_GFX_HEADER_SIZE;
    }

    call_initGuiSprite_8002770_battle_loadEnemySprite(byte_811DD14[wordOffset / sizeof(*byte_811DD14)], gfxData,
                                                      (uintptr_t)sprite);
    sprite->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    /* per-enemy byte tables are indexed by the id recovered from the word offset */
    u32 tableIndex = wordOffset >> 2;

    call_sprite_setAnimation_battle_loadEnemySprite(off_811DE18[tableIndex], ((ObjectHeader *)sprite));
    call_sprite_loadAnimationData_battle_loadEnemySprite((ObjectHeader *)sprite);
    call_sprite_noShadow_battle_loadEnemySprite(((ObjectHeader *)sprite));
    call_sprite_setPalette_battle_loadEnemySprite(byte_811DE54[tableIndex], ((ObjectHeader *)sprite));
    call_sprite_setPriority_8002E14_battle_loadEnemySprite(0, (ObjectHeader *)sprite);
    call_slotList_storeHalfwordAndClearField_800306C_battle_loadEnemySprite(ENEMY_SPRITE_SLOT_LIST_HALFWORD,
                                                                            (uintptr_t)sprite);
    call_sprite_setSubEntryPaletteBank_800304A_battle_loadEnemySprite(1, ((ObjectHeader *)sprite));
    call_sprite_setSubRecordFieldA_8003060_battle_loadEnemySprite(byte_811DE36[tableIndex], ((ObjectHeader *)sprite));
    call_sprite_setCursorPosFromCoordTable(tableIndex, sprite);
}

/* battle_loadEnemySprite(r0 = enemy id, r1 = sprite slot index); r4 and r5 are preserved */
Next battle_loadEnemySprite(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    load_enemy_sprite(R0, R1);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── sprite_setCursorPosFromCoordTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setCursorPosFromCoordTable(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Screen position that the cursor offsets in the table are relative to. */
enum {
    CURSOR_BASE_X = 0xB0,
    CURSOR_BASE_Y = 0x40,
};

/* Puts the cursor sprite at the base position plus the (x, y) offset of the table entry. */
void set_cursor_pos_from_table(u32 entry, BattleObject *sprite) {
    u32 x = byte_811DE94[entry].unk_00 + CURSOR_BASE_X;
    u32 y = byte_811DE94[entry].unk_02 + CURSOR_BASE_Y;
    call_sprite_setCoordinates_sprite_setCursorPosFromCoordTable(x, y, sprite);
}

/* sprite_setCursorPosFromCoordTable(r0 = entry index, r5 = sprite) */
Next sprite_setCursorPosFromCoordTable(void) {
    set_cursor_pos_from_table(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_setStructEntryActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_e_setStructEntryActive;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_setStructEntryActive call_getStructFrom2008450_e_setStructEntryActive(
    u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_setStructEntryActive){G(u8, result.address), result.flagByte == 0};
}

/* Mark a struct entry as active, if the lookup finds one.
 * getStructFrom2008450 returns the entry's pointer in r1 and sets Z when there is no entry. */
void set_struct_entry_active(u32 entryIndex) {
    call_getStructFrom2008450_result_e_setStructEntryActive found =
        call_getStructFrom2008450_e_setStructEntryActive(entryIndex);
    if (found.z) {
        return;
    }
    *found.address = 1;
}

/* e_setStructEntryActive(r0 = entry index) */
Next e_setStructEntryActive(void) {
    set_struct_entry_active(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchWeatherCompHandler_811DF1C ── */
roster_icon_update_result battleObject_initNaviRosterEntry_body(u32 fallbackSprite, BattleObject *obj,
                                                                BattleObject *rosterEntry);
roster_icon_update_result update_roster_icon(BattleObject *sprite, BattleObject *roster_entry, BattleObject *entry);
void clear_sprite_scale_and_make_unscalable(ObjectHeader *sprite);

/* States of the object; each value is the byte offset of its entry in the handler table. */
enum { STATE_INIT_ROSTER_ENTRY = 0, STATE_UPDATE_ROSTER_ICON = 4, STATE_MAKE_UNSCALABLE = 8 };

/* Run the weather-compensation handler for the object's current state.
 * The init and update states report their two post-update values; the
 * unscalable state does not write them. */
void dispatch_weather_comp_handler(BattleObject *obj, BattleObject *weather_state, u32 *first_update_value,
                                   u32 *second_update_value) {
    u32 state = obj->CurState;

    switch (state) {
    case STATE_INIT_ROSTER_ENTRY: {
        /* the state value doubles as the fallback sprite */
        roster_icon_update_result result = battleObject_initNaviRosterEntry_body(state, obj, weather_state);
        *first_update_value = result.value2;
        *second_update_value = result.value3;
        break;
    }
    case STATE_UPDATE_ROSTER_ICON: {
        roster_icon_update_result result = update_roster_icon(obj, weather_state, weather_state);
        *first_update_value = result.value2;
        *second_update_value = result.value3;
        break;
    }
    case STATE_MAKE_UNSCALABLE:
        clear_sprite_scale_and_make_unscalable((ObjectHeader *)obj);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_dispatchWeatherCompHandler_811DF1C(r5 = battle object) -> r2,r3,r5,r10,r11 set by handler */
Next battle_dispatchWeatherCompHandler_811DF1C(void) {
    u32 object = R5;
    dispatch_weather_comp_handler(G(BattleObject, R5), G(BattleObject, A_eWeatherCompState), &R2, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initNaviRosterEntry_811DF40 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
roster_icon_update_result update_roster_icon(BattleObject *sprite, BattleObject *roster_entry, BattleObject *entry);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

enum {
    ROSTER_ICON_SPRITE_ID = 0x3B,
    ROSTER_ICON_SPRITE_BYTE3 = 0,
    ROSTER_ICON_PALETTE_BANK = 11,
    ROSTER_ICON_SLOT_HALFWORD = 0x270,
    ROSTER_ICON_PRIORITY = 1,
    ROSTER_ICON_X = 210, /* staging position near the screen edge */
    ROSTER_ICON_Y = 10
};

/* battleObject_initNaviRosterEntry_811DF40: set up one navi roster icon object.
 * `obj` is the object being initialized, `fallbackSprite` is forwarded to the
 * GUI sprite setup, and `rosterEntry` is the entry the first icon update reads.
 * Returns what that first update leaves behind. */
roster_icon_update_result battleObject_initNaviRosterEntry_body(u32 fallbackSprite, BattleObject *obj,
                                                                BattleObject *rosterEntry) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(ROSTER_ICON_SPRITE_ID, fallbackSprite, (uintptr_t)obj,
                                          ROSTER_ICON_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0); /* animation: first */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(ROSTER_ICON_PALETTE_BANK, header, (uintptr_t)obj);
    set_sprite_palette(0, header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    slot_store_halfword_and_clear_field(ROSTER_ICON_SLOT_HALFWORD, (S2008450 *)obj);
    set_sprite_priority_sprite_setPriority_8002E14(ROSTER_ICON_PRIORITY, (ObjectHeader *)obj);
    set_sprite_coordinates(ROSTER_ICON_X, ROSTER_ICON_Y, obj);

    obj->CurAction = 0;
    obj->CurState = CUR_STATE_UPDATE;

    return update_roster_icon(obj, rosterEntry, rosterEntry);
}

Next battleObject_initNaviRosterEntry_811DF40(void) {
    u32 object = R5;
    roster_icon_update_result result =
        battleObject_initNaviRosterEntry_body(R1, G(BattleObject, R5), G(BattleObject, R6));
    R2 = result.value2;
    R3 = result.value3;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_rosterIconUpdate_811DF94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The game functions can only be reached through these wrappers, so they stay.
 * update_roster_icon returns the roster entry too, and the adapter writes it back to the output register. */

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_811DF94(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void roster_icon_set_shade(ObjectHeader *sprite, BattleObject *obj);
/* generated wrapper: battle_rosterIconSetShade calls its typed function roster_icon_set_shade directly (C values, no guest registers) */
static inline void call_battle_rosterIconSetShade(ObjectHeader *sprite, BattleObject *roster_entry) {
    roster_icon_set_shade(sprite, roster_entry);
}

typedef struct {
    BattleObject *sprite;
} call_sprite_playAltAnimationOnce_result;
BattleObject *play_alt_animation_once(BattleObject *obj, BattleObject *spriteAddr);
/* generated wrapper: sprite_playAltAnimationOnce calls its typed function play_alt_animation_once directly (C values, no guest registers) */
static inline call_sprite_playAltAnimationOnce_result call_sprite_playAltAnimationOnce(BattleObject *sprite) {
    BattleObject *result = play_alt_animation_once(sprite, sprite);
    return (call_sprite_playAltAnimationOnce_result){result};
}

/* value0..value3 are the post-update values in wrapper order; sprite is the object after the update */
typedef struct {
    u32 value0, value1, value2, value3, sprite;
    bool z, n, c, v;
} call_sprite_update_result;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result call_sprite_update(BattleObject *sprite) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)sprite));
    return (call_sprite_update_result){
        result.sub_frame_offset,
        result.palette_row,
        result.palette_record,
        result.last_sub_frame,
        ((u32)(uintptr_t)sprite),
        (result.palette_row == 0),
        ((s32)result.palette_row < 0),
        ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow),
        (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) &
           ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >>
          31) != 0)};
}

/* EVENT_BF2 flag constants (disassembled from "movflag EVENT_BF2"). */
#define FLAG_BF2_GROUP 0xB
#define FLAG_BF2_VALUE 0xF2

/* Roster slot marker written to Param1 when the slot is empty/idle. */
#define ROSTER_SLOT_EMPTY 0xFF

/*
 * Update a battle roster icon sprite.
 *
 * Reads the animation-state byte of the battle object (PhaseInitialized):
 *   0 → reset to idle: mark roster slot as empty (Param1 = ROSTER_SLOT_EMPTY), set animation 0,
 *       load data, clear shadow, then apply shade.
 *   ≠0 → check EVENT_BF2:
 *         flag set   → play the alternate animation once
 *         flag clear → apply shade
 *
 * Finally, update the sprite and return its post-update values along with the roster entry.
 */
roster_icon_update_result update_roster_icon(BattleObject *sprite, BattleObject *roster_entry, BattleObject *entry) {
    u8 anim_state = entry->PhaseInitialized;

    if (anim_state == 0) {
        entry->Param1 = ROSTER_SLOT_EMPTY;                     /* mark roster slot as empty/idle */
        call_sprite_setAnimation(0, ((ObjectHeader *)sprite)); /* animation 0: idle */
        call_sprite_loadAnimationData((ObjectHeader *)sprite);
        call_sprite_noShadow(((ObjectHeader *)sprite));
        call_battle_rosterIconSetShade(((ObjectHeader *)sprite), roster_entry);
    } else {
        bool flag_clear = call_TestEventFlagFromImmediate_sub_811DF94(FLAG_BF2_GROUP, FLAG_BF2_VALUE);
        if (flag_clear) {
            /* EVENT_BF2 not set – just shade the icon */
            call_battle_rosterIconSetShade(((ObjectHeader *)sprite), roster_entry);
        } else {
            /* EVENT_BF2 is set – play the alternate (reaction) animation */
            call_sprite_playAltAnimationOnce_result alt = call_sprite_playAltAnimationOnce(sprite);
            sprite = alt.sprite;
        }
    }

    call_sprite_update_result updated = call_sprite_update(sprite);
    return (roster_icon_update_result){updated.value2, updated.value3, updated.sprite, (uintptr_t)roster_entry};
}

/* battle_rosterIconUpdate_811DF94(r5 = sprite ptr, r6 = roster-entry ptr) -> r2, r3, r6; r5 is preserved */
Next battle_rosterIconUpdate_811DF94(void) {
    roster_icon_update_result result =
        update_roster_icon(G(BattleObject, R5), G(BattleObject, R6), G(BattleObject, R6));
    R2 = result.value2;
    R3 = result.value3;
    R6 = result.roster_entry;
    RETURN_TO_CALLER();
}

/* ── battle_weatherCompMakeSpriteUnscalable_811DFCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_weatherCompMakeSpriteUnscalable_811DFCC(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* Clear the sprite's scale and make it unscalable. The original is a bare tail
 * call: it pushes lr, calls the routine, and pops straight back to the caller, so
 * the callee's results and flags reach the caller unchanged.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_sprite_scale_and_make_unscalable_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_weatherCompMakeSpriteUnscalable_811DFCC((u8 *)sprite,
                                                                                                   offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scale_and_make_unscalable(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    clear_sprite_scale_and_make_unscalable_with_offset_or_mask(sprite, &offset_or_mask);
}

/* battle_weatherCompMakeSpriteUnscalable_811DFCC(r5 = sprite) -> r2, r3 */
Next battle_weatherCompMakeSpriteUnscalable_811DFCC(void) {
    clear_sprite_scale_and_make_unscalable_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battle_rosterIconSetShade ── */
/* Battle object fields and shade constants used by the roster icon. */
enum {
    SHADE_FULL_LIT = 0xFF,            /* shade index: fully lit */
    SHADE_FULL_LIT_WORD = 0x3F800000, /* float 1.0 bit pattern written for a lit icon */
    SHADE_BIT_BASE = 0x1D,            /* a shade index clears bit (base - index) */
    FLAG_WORD_BITS = 32               /* width of the flag word in bits */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Set the roster icon's shade on a battle object.
 * The shade index is in obj->Param1. Shade SHADE_FULL_LIT writes
 * SHADE_FULL_LIT_WORD over the whole 32-bit flag word. Any other index clears
 * one bit of that word, chosen by the index. Either way the sprite is updated
 * with the new word and the sprite handle. */
void roster_icon_set_shade(ObjectHeader *sprite, BattleObject *obj) {
    u32 shade = obj->Param1;

    if (shade == SHADE_FULL_LIT) {
        obj->TimerAndTimer2 = SHADE_FULL_LIT_WORD;
        call_sprite_setUnk0x2c(SHADE_FULL_LIT_WORD, sprite);
    } else {
        u32 shift = (SHADE_BIT_BASE - shade) & 0xFF; /* low byte of the shift count */
        u32 mask = (shift < FLAG_WORD_BITS) ? (1u << shift) : 0;
        u32 word = obj->TimerAndTimer2 & ~mask;

        obj->TimerAndTimer2 = word;
        call_sprite_setUnk0x2c(word, sprite);
    }
}

Next battle_rosterIconSetShade(void) {
    roster_icon_set_shade(G(ObjectHeader, R5), G(BattleObject, R6));
    RETURN_TO_CALLER();
}

/* ── sprite_playAltAnimationOnce ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sprite_playAltAnimationOnce(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_playAltAnimationOnce(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sprite_playAltAnimationOnce(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_playAltAnimationOnce(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Play the object's alternate animation exactly once.
 *
 * The object's started counter says how many times the alternate
 * animation has been started; once it is nonzero (already running), do
 * nothing. Otherwise bump the counter and kick off the alternate animation:
 * set the "one-shot" animation state, select animation slot 1, load its
 * graphics data, and clear the shadow. Returns the sprite, which the callers
 * expect back.
 * obj and spriteAddr are the same object. */
BattleObject *play_alt_animation_once(BattleObject *obj, BattleObject *spriteAddr) {
    if (obj->CurAction != 0) {
        return spriteAddr; /* alternate animation already in progress */
    }

    obj->CurAction++; /* mark it as started */

    call_sprite_setUnk0x2c_sprite_playAltAnimationOnce(
        1, ((ObjectHeader *)spriteAddr)); /* enable one-shot animation mode */
    call_sprite_setAnimation_sprite_playAltAnimationOnce(
        1, ((ObjectHeader *)spriteAddr)); /* select the alternate animation slot */

    /* loading the animation data leaves the sprite where it is */
    call_sprite_loadAnimationData_sprite_playAltAnimationOnce((ObjectHeader *)spriteAddr);

    call_sprite_noShadow_sprite_playAltAnimationOnce(
        ((ObjectHeader *)spriteAddr)); /* this animation has no shadow sprite */
    return spriteAddr;
}

/* sprite_playAltAnimationOnce(r5 = sprite) -> r5 */
Next sprite_playAltAnimationOnce(void) {
    R5 = (u32)(uintptr_t)play_alt_animation_once(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectState_811E024 ── */
SpriteUpdateResult beast_out_init_sprite(u32 gui_arg, ObjectHeader *obj, Struct2001010 *aux);
SpriteUpdateResult update_sprite_flag_and_place(ObjectHeader *sprite, BattleObject *owner);
void battle_object_clear_scale_unscalable_with_offset_or_mask(ObjectHeader *object_r5, u32 *offset_or_mask);

/* The object's state byte is a byte offset into the handler table. */
enum { STATE_INIT_SPRITE = 0, STATE_UPDATE_SPRITE = 4, STATE_CLEAR_SCALE = 8 };

/* Runs the Beast-out sprite handler for the object's current state:
 * initialise the sprite, update it each frame, or clear its scaling. The two sprite states
 * hand back the palette record address and last sub-frame of their sprite update. */
void dispatch_object_state_battle_dispatchObjectState_811E024(S2008450 *object, u32 *palette_record, u32 *last_value) {
    u32 state = object->CurState;
    SpriteUpdateResult update;

    switch (state) {
    case STATE_INIT_SPRITE:
        update = beast_out_init_sprite(state, (ObjectHeader *)object, &eStruct2001010);
        break;
    case STATE_UPDATE_SPRITE:
        update = update_sprite_flag_and_place((ObjectHeader *)object, (BattleObject *)&eStruct2001010);
        break;
    case STATE_CLEAR_SCALE:
        battle_object_clear_scale_unscalable_with_offset_or_mask((ObjectHeader *)object, last_value);
        return;
    default: /* past the three-entry table: out of domain */
        return;
    }
    *palette_record = update.palette_record;
    *last_value = update.last_sub_frame;
}

/* battle_dispatchObjectState_811E024: r5 = object -> runs its state handler. */
Next battle_dispatchObjectState_811E024(void) {
    u32 caller_lr = LR;
    R6 = A_eStruct2001010; /* code below the handlers still finds the shared struct here */
    dispatch_object_state_battle_dispatchObjectState_811E024(G(S2008450, R5), &R2, &R3);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutInitSprite_811E048 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *object, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult update_sprite_flag_and_place(ObjectHeader *sprite, BattleObject *owner);

enum {
    BEAST_OUT_GUI_SPRITE_ID = 0x31,    /* entry of the GUI sprite table */
    BEAST_OUT_GUI_SPRITE_BYTE3 = 0x80, /* value for byte 3 of the GUI sprite */
    BEAST_OUT_PALETTE_BANK = 0xB,
    BEAST_OUT_SLOT_VALUE = 0x298, /* halfword stored in the sprite's selected slot */
    BEAST_OUT_OBJECT_STATE = 4    /* state byte of the sprite object after setup */
};

/* Sets up the beast-out sprite on an object: animation 0, palette bank 0xB, OAM priority 1,
 * palette 0 and no shadow, then updates and places the sprite. */
SpriteUpdateResult beast_out_init_sprite(u32 gui_arg, ObjectHeader *object, Struct2001010 *aux) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(BEAST_OUT_GUI_SPRITE_ID, gui_arg, (uintptr_t)object,
                                          BEAST_OUT_GUI_SPRITE_BYTE3);

    /* Animation and shadow */
    set_sprite_animation_sprite_setAnimation(object, 0);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    set_sprite_no_shadow(object);

    /* Palette, sprite record and priority */
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(BEAST_OUT_PALETTE_BANK, object, (uintptr_t)object);
    slot_store_halfword_and_clear_field(BEAST_OUT_SLOT_VALUE, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(1, object);
    set_sprite_palette(0, object);

    ((BattleObject *)object)->CurState = BEAST_OUT_OBJECT_STATE;
    return update_sprite_flag_and_place(object, (BattleObject *)aux);
}

/* battle_beastOutInitSprite_811E048: r1 = gui arg, r5 = battle object, r6 = aux */
Next battle_beastOutInitSprite_811E048(void) {
    u32 object = R5;
    SpriteUpdateResult update = beast_out_init_sprite(R1, G(ObjectHeader, object), G(Struct2001010, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutUpdateSprite_811E090 ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Beast-out sprite position on the battle field. */
enum { BEAST_OUT_SPRITE_X = 0xBC, BEAST_OUT_SPRITE_Y = 0x0A };

/* Show the sprite when the owner's element is zero, hide it otherwise. Then place
 * it at the beast-out position and update it, returning the sprite update's result. */
SpriteUpdateResult update_sprite_flag_and_place(ObjectHeader *sprite, BattleObject *owner) {
    u8 flags = sprite->Flags;

    if (owner->Element == 0) {
        flags |= OBJECT_FLAG_VISIBLE;
    } else {
        flags &= ~OBJECT_FLAG_VISIBLE;
    }

    sprite->Flags = flags;
    set_sprite_coordinates(BEAST_OUT_SPRITE_X, BEAST_OUT_SPRITE_Y, (BattleObject *)sprite);
    return sprite_update_frame(sprite);
}

/* battle_beastOutUpdateSprite_811E090: the object in the sprite slot and its owner are passed in; the palette
 * record and last sub-frame index from the sprite update are handed back. */
Next battle_beastOutUpdateSprite_811E090(void) {
    SpriteUpdateResult update = update_sprite_flag_and_place(G(ObjectHeader, R5), G(BattleObject, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_objectStateClearScaleUnscalable_811E0B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_objectStateClearScaleUnscalable_811E0B2(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* Object state handler: clears the sprite's scale and makes it unscalable.
 * The sprite routine leaves its results in the guest registers, so nothing is returned here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void battle_object_clear_scale_unscalable_with_offset_or_mask(ObjectHeader *object_r5, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_objectStateClearScaleUnscalable_811E0B2((u8 *)object_r5,
                                                                                                   offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void battle_object_clear_scale_unscalable(ObjectHeader *object_r5) {
    u32 offset_or_mask = 0;
    battle_object_clear_scale_unscalable_with_offset_or_mask(object_r5, &offset_or_mask);
}

/* battle_objectStateClearScaleUnscalable_811E0B2: tail-forwards to the sprite routine, then returns to the saved caller LR. */
Next battle_objectStateClearScaleUnscalable_811E0B2(void) {
    u32 caller_lr = LR;
    battle_object_clear_scale_unscalable_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_gfx_renderLatticeOrSpinner_811E0BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_gfx_renderLatticeOrSpinner_811E0BA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_gfx_renderLatticeOrSpinner_811E0BA(u32 src, u32 dest,
                                                                                                   u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Layout and palette constants for the lattice/spinner strip. */
enum {
    STAGING_BUFFER_BYTES = 0xA << 5, /* 0x140-byte GFX staging buffer */
    LATTICE_VRAM_DEST = 0x6015580,   /* VRAM address the strip is uploaded to */

    GFX_ROW_BYTES = 0x20,   /* one strip row in the staging buffer */
    TILE_COLUMN_PIXELS = 8, /* entries written per tile column */
    TILE_COLUMN_STRIDE = 4, /* byte distance between those entries */
    GFX_ROW_COLUMNS = 8,    /* columns per row before moving to the next row */
    COLUMNS_PER_ENTRY = 2,  /* each loop step covers two adjacent columns */

    TILE_COUNT_HIGH = 0x28, /* tile count at or above which the high palette is used */
    TILE_COUNT_MID = 0x14,  /* tile count at or above which the mid palette is used */
    PAL_BASE_HIGH = 0xC0,
    PAL_BASE_MID = 0xD0,
    PAL_BASE_LOW = 0xE0,

    FLASH_TICK_SHIFT = 16,                      /* the flash tick is byte 2 of dword_2001020 */
    FLASH_TICK_MASK = 0xFF << FLASH_TICK_SHIFT, /* bits of dword_2001020 that hold the flash tick */
    FLASH_PERIOD_MASK = 0x3F,                   /* flash period within the tick counter */
    FLASH_ON_TICK = 0x20,                       /* tick from which the flash strip is drawn */
    FLASH_FILL_COLOR = 0xEE,
    FLASH_STRIP_SPAN = 0x50, /* columns covered by the flash strip */
};

/* Write one tile column: TILE_COLUMN_PIXELS entries at TILE_COLUMN_STRIDE. */
static void write_tile_column(u8 *column, u8 value) {
    for (u32 i = 0; i < TILE_COLUMN_PIXELS; i++) {
        column[i * TILE_COLUMN_STRIDE] = value;
    }
}

/* dword_2001020 holds the tile count in byte 0 and the flash tick in byte 2. */
static u8 get_flash_tick(void) {
    return dword_2001020 >> FLASH_TICK_SHIFT;
}

/* Replace only byte 2 of dword_2001020 with the flash tick. */
static void set_flash_tick(u8 tick) {
    dword_2001020 = (dword_2001020 & ~FLASH_TICK_MASK) | (tick << FLASH_TICK_SHIFT);
}

/* Fill the 0x140-byte GFX staging buffer at byte_2027200 with either a
 * coloured lattice/spinner strip or a solid "0" flash strip, then queue
 * a DMA transfer to VRAM at LATTICE_VRAM_DEST.
 *
 * When the tile count (byte 0 of dword_2001020) is non-zero, the strip is a
 * sprite made of tile-column entries. A base palette index is selected by
 * tile count; each step covers two adjacent columns and writes the combined
 * nibble (base|alt) when both are in range, or only alt for the trailing odd
 * column. Entries use a 4-byte stride inside a 0x20-byte row, moving to the
 * next row every 8 columns.
 *
 * When the tile count is zero the strip is a flashing placeholder: the tick
 * (byte 2 of dword_2001020) advances and from tick FLASH_ON_TICK onward the
 * buffer is filled with FLASH_FILL_COLOR. */
void render_lattice_or_spinner(void) {
    /* Clear the staging buffer before building the strip. */
    call_ZeroFillByWord_battle_gfx_renderLatticeOrSpinner_811E0BA(A_byte_2027200, STAGING_BUFFER_BYTES);

    u32 tile_count = dword_2001020 & 0xFF;
    u8 *dst = byte_2027200;

    if (tile_count != 0) {
        /* Sprite / lattice path: clear the flash tick. */
        set_flash_tick(0);

        u8 base_pal;
        if (tile_count >= TILE_COUNT_HIGH) {
            base_pal = PAL_BASE_HIGH;
        } else if (tile_count >= TILE_COUNT_MID) {
            base_pal = PAL_BASE_MID;
        } else {
            base_pal = PAL_BASE_LOW;
        }

        u8 alt_pal = base_pal >> 4;

        u32 col = 0;
        while (col < tile_count) {
            u8 color = alt_pal;
            if (col + 1 < tile_count) {
                color |= base_pal;
            }

            write_tile_column(dst, color);

            dst++;
            col += COLUMNS_PER_ENTRY;
            if (col % GFX_ROW_COLUMNS == 0) {
                dst += GFX_ROW_BYTES - TILE_COLUMN_STRIDE;
            }
        }
    } else {
        /* Flash "0" path: advance the tick and draw from FLASH_ON_TICK on. */
        u8 tick = get_flash_tick() + 1;
        set_flash_tick(tick);

        if ((tick & FLASH_PERIOD_MASK) >= FLASH_ON_TICK) {
            u32 row = 0;
            while (row < FLASH_STRIP_SPAN) {
                write_tile_column(dst, FLASH_FILL_COLOR);

                dst++;
                row += COLUMNS_PER_ENTRY;
                if (row % GFX_ROW_COLUMNS == 0) {
                    dst += GFX_ROW_BYTES - TILE_COLUMN_STRIDE;
                }
            }
        }
    }

    /* DMA the staging buffer to VRAM. */
    call_QueueEightWordAlignedGFXTransfer_battle_gfx_renderLatticeOrSpinner_811E0BA(A_byte_2027200, LATTICE_VRAM_DEST,
                                                                                    STAGING_BUFFER_BYTES);
}

/* battle_gfx_renderLatticeOrSpinner_811E0BA(r4 r5 r6 r7) */
Next battle_gfx_renderLatticeOrSpinner_811E0BA(void) {
    render_lattice_or_spinner();
    RETURN_TO_CALLER();
}

/* ── battle_aiState_dispatchStateMachine_811E168 ── */
void init_beast_sp_object_with_palette_record(u32 r1, BattleObject *r5, Struct2001010 *r6, u32 *palette_record,
                                              u32 *last_sub_frame);
HomeSpriteRefresh refresh_home_sprite(ObjectHeader *object, AIData *ai);
void clear_scale_step_with_offset_or_mask(ObjectHeader *spriteSlot, u32 *offset_or_mask);

/* AI states are byte offsets into the original table of handlers. */
enum { AI_STATE_INIT = 0, AI_STATE_UPDATE_SPRITE = 4, AI_STATE_CLEAR_SCALE = 8 };

/* Runs the handler selected by the object's AI state byte.
 * object_addr is the object's address as a number; the returned value is that
 * address, or whatever the sprite update hands back in its place.
 * palette_record and last_sub_frame are what the sprite update of the handler leaves; they stay as they are when there is none. */
u32 dispatch_ai_state(S2008450 *obj, BattleObject *object_addr, u32 *palette_record, u32 *last_sub_frame) {
    u32 state = obj->CurState;

    switch (state) {
    case AI_STATE_INIT:
        init_beast_sp_object_with_palette_record(state, object_addr, &eStruct2001010, palette_record, last_sub_frame);
        break;
    case AI_STATE_UPDATE_SPRITE:
        HomeSpriteRefresh sprite_refresh = refresh_home_sprite((ObjectHeader *)obj, (AIData *)&eStruct2001010);
        *last_sub_frame = sprite_refresh.last_sub_frame;
        *palette_record = sprite_refresh.palette_record;
        return sprite_refresh.unit;
    case AI_STATE_CLEAR_SCALE:
        clear_scale_step_with_offset_or_mask((ObjectHeader *)obj, last_sub_frame);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
    return (uintptr_t)object_addr;
}

/* battle_aiState_dispatchStateMachine_811E168(r5 = battle object) -> r5 */
Next battle_aiState_dispatchStateMachine_811E168(void) {
    u32 return_addr = LR;  /* the original saves LR with push {lr} */
    R6 = A_eStruct2001010; /* the handlers expect r6 to point at eStruct2001010 */
    R5 = dispatch_ai_state(G(S2008450, R5), G(BattleObject, R5), &R2, &R3);
    LR = return_addr; /* restore the caller's return address (pop {pc}) */
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpInit_811E18C ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
HomeSpriteRefresh refresh_home_sprite(ObjectHeader *object, AIData *ai);

enum {
    BEAST_SP_GUI_SPRITE = 0x32,    /* GUI sprite id of the overlay */
    BEAST_SP_SPRITE_BYTE_3 = 0x80, /* value for byte 3 of the new sprite */
    BEAST_SP_ANIMATION = 0,
    BEAST_SP_PALETTE_BANK = 0xA,
    BEAST_SP_SLOT_HALFWORD = 0x258, /* halfword stored in the sprite's slot */
    BEAST_SP_SUB_RECORD_FIELD_A = 0,
    BEAST_SP_SPRITE_PRIORITY = 1,
    BEAST_SP_SPRITE_PALETTE = 0,
    BEAST_SP_STATE_AFTER_INIT = 4 /* object state once setup is done */
};

/* battleObject_beastSpInit_811E18C: set up a beast-SP battle object.
 * palette_record and last_sub_frame are set from the final sprite refresh. */
void init_beast_sp_object_with_palette_record(u32 fallback_sprite, BattleObject *object, Struct2001010 *ai_block,
                                              u32 *palette_record, u32 *last_sub_frame) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(BEAST_SP_GUI_SPRITE, fallback_sprite, (uintptr_t)object,
                                          BEAST_SP_SPRITE_BYTE_3);
    set_sprite_animation_sprite_setAnimation(header, BEAST_SP_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(BEAST_SP_PALETTE_BANK, header, (uintptr_t)object);
    slot_store_halfword_and_clear_field(BEAST_SP_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, BEAST_SP_SUB_RECORD_FIELD_A);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SP_SPRITE_PRIORITY, header);
    set_sprite_palette(BEAST_SP_SPRITE_PALETTE, header);

    object->CurState = BEAST_SP_STATE_AFTER_INIT;

    /* snap the sprite to its home position and refresh it */
    HomeSpriteRefresh sprite_refresh = refresh_home_sprite(header, (AIData *)ai_block);
    *last_sub_frame = sprite_refresh.last_sub_frame;
    *palette_record = sprite_refresh.palette_record;
}

/* The same for callers that do not need palette_record. */
void init_beast_sp_object(u32 fallback_sprite, BattleObject *object, Struct2001010 *ai_block) {
    u32 last_sub_frame = 0;
    u32 palette_record = 0;
    init_beast_sp_object_with_palette_record(fallback_sprite, object, ai_block, &palette_record, &last_sub_frame);
}

/* Entry point: the palette record and last sub-frame of the sprite refresh are returned in r2 and r3. */
Next battleObject_beastSpInit_811E18C(void) {
    init_beast_sp_object_with_palette_record(R1, G(BattleObject, R5), G(Struct2001010, R6), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_setCoordsAndUpdateSprite_811E1D4 ── */
/* Constants of the battle object sprite update. */
enum {
    OBJECT_FLAG_NO_SUBORDINATE = 0x02, /* set when the AI data's subordinate slot is zero */
    SPRITE_HOME_X = 0xCC,
    SPRITE_HOME_Y = 0x1E,
};

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    ObjectHeader *unit;
} call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202_result;
ObjectHeader *clear_sprite_flags_from_ai_version(ObjectHeader *saved_r5);
/* generated wrapper: battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202 calls its typed function clear_sprite_flags_from_ai_version directly (C values, no guest registers) */
static inline call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202_result
call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(ObjectHeader *unit) {
    ObjectHeader *result = clear_sprite_flags_from_ai_version(unit);
    return (call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202_result){result};
}

/* What the sprite refresh leaves for the caller. */

/* battleObject_setCoordsAndUpdateSprite_811E1D4: 0811E1D4-0811E1FA THUMB, bn6f asm32.s:34030
 *
 * Sets or clears the no-subordinate flag in the object's header, based on the
 * AI data's subordinate slot, then places the sprite at the home position and updates it.
 * The flag is set when the subordinate slot is zero and cleared otherwise.
 * The sprite calls use the object that the flags helper returns. */
HomeSpriteRefresh refresh_home_sprite(ObjectHeader *object, AIData *ai) {
    if (ai->AISubordinateSlot == 0) {
        object->Flags |= OBJECT_FLAG_NO_SUBORDINATE;
    } else {
        object->Flags &= ~OBJECT_FLAG_NO_SUBORDINATE;
    }

    ObjectHeader *unit = call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(object).unit;

    set_sprite_coordinates(SPRITE_HOME_X, SPRITE_HOME_Y, (BattleObject *)unit);
    SpriteUpdateResult update = sprite_update_frame(unit);

    return (HomeSpriteRefresh){(uintptr_t)unit, update.palette_record, update.last_sub_frame};
}

/* Refresh the object's sprite at the home position; returns the object the sprite calls used. */
u32 update_battle_object_sprite_unit(ObjectHeader *object, AIData *ai) {
    return refresh_home_sprite(object, ai).unit;
}

/* Entry point: the battle object and its AI data are the inputs. The outputs are the
 * sprite update's palette record and last sub-frame; the object stays as it was. */
Next battleObject_setCoordsAndUpdateSprite_811E1D4(void) {
    HomeSpriteRefresh refresh = refresh_home_sprite(G(ObjectHeader, R5), G(AIData, R6));
    R2 = refresh.palette_record;
    R3 = refresh.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_aiStateClearScaleStep_811E1FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_aiStateClearScaleStep_811E1FA(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* battle_aiStateClearScaleStep_811E1FA: 0811E1FA-0811E202 THUMB.
 * Tail-call style wrapper: clears the sprite's scale and makes it unscalable,
 * then returns to the caller. The callee leaves r0-r7 and the flags set, so
 * nothing is written here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_scale_step_with_offset_or_mask(ObjectHeader *spriteSlot, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_aiStateClearScaleStep_811E1FA((u8 *)spriteSlot,
                                                                                         offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_scale_step(ObjectHeader *spriteSlot) {
    u32 offset_or_mask = 0;
    clear_scale_step_with_offset_or_mask(spriteSlot, &offset_or_mask);
}

/* battle_aiStateClearScaleStep_811E1FA(r5 = sprite slot) */
Next battle_aiStateClearScaleStep_811E1FA(void) {
    clear_scale_step_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202 ── */
AIDataVersionFields read_ai_data_version_fields(void);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    SHIFT_OUT_ALL_BITS = 32,
    VERSION_DIGIT_BASE = 10,
    INITIAL_SPRITE_FLAGS = 0x1FFFFFF8,
    /* Each flag is the bit for digit 0; a higher digit selects a lower bit. */
    FIRST_VERSION_TENS_FLAG = 1 << 28,
    FIRST_VERSION_ONES_FLAG = 1 << 25,
    SECOND_VERSION_TENS_FLAG = 1 << 15,
    SECOND_VERSION_ONES_FLAG = 1 << 12
};

/* Thumb-style logical shift right by a variable amount: only the low byte of
 * the amount counts, and a shift of 32 or more gives 0. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= SHIFT_OUT_ALL_BITS) {
        return 0;
    }
    return value >> amount;
}

/* battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202 (0811E202):
 * Clears four sprite flag bits chosen by two of the AI data version fields.
 * Each field is split into its tens (value / 10) and ones (value % 10), and
 * each of those selects one bit of the flag word. The result is stored in the
 * object's sprite, and the object is returned unchanged. */
ObjectHeader *clear_sprite_flags_from_ai_version(ObjectHeader *header) {
    AIDataVersionFields fields = read_ai_data_version_fields();
    u32 flags = INITIAL_SPRITE_FLAGS;
    s32 first_version = fields.field16;
    s32 second_version = fields.field15;

    flags &= ~lsr_by_reg(FIRST_VERSION_TENS_FLAG, first_version / VERSION_DIGIT_BASE);
    flags &= ~lsr_by_reg(FIRST_VERSION_ONES_FLAG, first_version % VERSION_DIGIT_BASE);
    flags &= ~lsr_by_reg(SECOND_VERSION_TENS_FLAG, second_version / VERSION_DIGIT_BASE);
    flags &= ~lsr_by_reg(SECOND_VERSION_ONES_FLAG, second_version % VERSION_DIGIT_BASE);

    store_script_param(header, flags);
    return header;
}

Next battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(void) {
    R5 = (u32)(uintptr_t)clear_sprite_flags_from_ai_version(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchScenarioEffect_811E248 ── */
SpriteUpdateResult init_beastSp(BattleObject *object, u32 fallback_sprite, Rec_beast_sp_update_owner *owner);
SpriteUpdateResult beast_sp_update(BattleObject *obj, Rec_beast_sp_update_owner *owner);
void scenario_effect_clear_scale_step(ObjectHeader *sprite, u32 *offset_or_mask);

/* Per-frame update of a scenario effect.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
SpriteUpdateResult update_scenario_effect(BattleObject *object, SpriteUpdateResult update) {
    Rec_beast_sp_update_owner *owner = (Rec_beast_sp_update_owner *)eScenarioEffectState2000780;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = init_beastSp(object, CUR_STATE_INITIALIZE, owner);
        break;
    case CUR_STATE_UPDATE:
        update = beast_sp_update(object, owner);
        break;
    case CUR_STATE_DESTROY:
        scenario_effect_clear_scale_step((ObjectHeader *)object, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* battle_dispatchScenarioEffect_811E248(r5 = object, r2, r3) -> r2, r3 */
Next battle_dispatchScenarioEffect_811E248(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_scenario_effect(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_init_811E26C ── */
enum {
    BEAST_SP_SPRITE_ID = 0x33,
    BEAST_SP_PALETTE_BANK_battleObject_beastSp_init_811E26C = 0xB,
    BEAST_SP_SPRITE_SLOT_HALFWORD = 0x290, /* halfword stored in the object's sprite slot */
};

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult beast_sp_update(BattleObject *obj, Rec_beast_sp_update_owner *owner);

/* Sets up the Beast Out / Cross Fusion player sprite object: sets its flags, sets up its sprite,
 * copies the animation id, loads the animation data, configures shadow, palette, priority and
 * record fields, then runs the first frame update and returns what that update produced. */
SpriteUpdateResult init_beastSp(BattleObject *object, u32 fallback_sprite, Rec_beast_sp_update_owner *owner) {
    ObjectHeader *header = (ObjectHeader *)object;
    u8 anim;

    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    init_gui_sprite_initGuiSprite_8002770(BEAST_SP_SPRITE_ID, fallback_sprite, (uintptr_t)object, 0);

    anim = object->Param1;
    object->Param2 = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(
        BEAST_SP_PALETTE_BANK_battleObject_beastSp_init_811E26C, header, (uintptr_t)object);
    slot_store_halfword_and_clear_field(BEAST_SP_SPRITE_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, header);
    set_sprite_palette(0, header);
    object->CurState = CUR_STATE_UPDATE;
    return beast_sp_update(object, owner);
}

Next battleObject_beastSp_init_811E26C(void) {
    SpriteUpdateResult update = init_beastSp(G(BattleObject, R5), R1, G(Rec_beast_sp_update_owner, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_update_811E2B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_byte(void);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut);

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

typedef struct {
    u32 object;
} call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314_result;
void update_sprite_unk_0x2c_from_scenario_flags(BattleObject *obj, u8 *effect_slots);
/* generated wrapper: battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314 calls its typed function update_sprite_unk_0x2c_from_scenario_flags directly (C values, no guest registers) */
static inline call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314_result
call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(BattleObject *r5) {
    update_sprite_unk_0x2c_from_scenario_flags(r5, G(u8, A_eScenarioEffectState2000780 + 0x10));
    return (call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314_result){((u32)(uintptr_t)r5)};
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { BEAST_SPRITE_X = 0xDC, BEAST_SPRITE_Y = 0x24, OFF_SCRIPT_SHIFT_LEFT = 0x14, OFF_SCRIPT_SHIFT_DOWN = 8 };

/* Refresh the beast sprite of a battle object.
 * The sprite is visible while the owner's byte at 0x0D is zero. If the object's
 * first parameter is nonzero, the animation index is the scenario effect state
 * byte + 1; when that differs from the second parameter, it is stored and the
 * animation is reloaded. Then the sprite is placed (shifted left and down while
 * the cutscene script is at its original position) and updated. */
SpriteUpdateResult beast_sp_update(BattleObject *obj, Rec_beast_sp_update_owner *owner) {
    /* Visibility follows the owner. */
    u8 flags = obj->Flags;
    if (owner->unk_0D == 0) {
        flags |= OBJECT_FLAG_VISIBLE;
    } else {
        flags &= ~OBJECT_FLAG_VISIBLE;
    }
    obj->Flags = flags;

    /* Change the animation when the scenario effect state says so. */
    if (obj->Param1 != 0) {
        u32 anim = read_scenario_effect_state_byte() + 1;
        if (anim != obj->Param2) {
            obj->Param2 = anim;
            set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
            load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        }
    }

    /* Default position; shifted if the script matches the saved original position. */
    u32 savedPos, matchFlag;
    u32 atOriginalPos = check_original_cutscene_script_pos(A_dword_8089128, &savedPos, &matchFlag);
    u32 x = BEAST_SPRITE_X;
    u32 y = BEAST_SPRITE_Y;
    if (atOriginalPos != 0) {
        x -= OFF_SCRIPT_SHIFT_LEFT;
        y += OFF_SCRIPT_SHIFT_DOWN;
    }

    set_sprite_coordinates(x, y, obj);
    call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(obj);
    return sprite_update_frame((ObjectHeader *)obj);
}

Next battleObject_beastSp_update_811E2B4(void) {
    SpriteUpdateResult update = beast_sp_update(G(BattleObject, R5), G(Rec_beast_sp_update_owner, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_scenarioEffectClearScaleStep_811E30C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_scenarioEffectClearScaleStep_811E30C(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* Forwards the scenario effect's sprite to the helper that clears its scale and makes it
 * unscalable. The callee leaves its results in the registers and flags, so nothing is
 * written here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void scenario_effect_clear_scale_step(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_scenarioEffectClearScaleStep_811E30C((u8 *)sprite,
                                                                                                offset_or_mask);
}

/* battle_scenarioEffectClearScaleStep_811E30C: r5 = sprite; returns to the caller. */
Next battle_scenarioEffectClearScaleStep_811E30C(void) {
    scenario_effect_clear_scale_step(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314 ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(
    u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

u32 read_scenario_effect_byte(u8 *effect_state_address);

enum {
    /* where the per-slot effect bytes start in the scenario effect state */
    SCENARIO_EFFECT_SLOTS_OFFSET = 0x10,

    /* the scenario effect slots that affect the sprite flags */
    EFFECT_SLOT_FIRST = 0,
    EFFECT_SLOT_SECOND = 1,
    EFFECT_SLOT_THIRD = 2,
    EFFECT_SLOT_FOURTH = 3,

    /* the mask before any scenario effect has cleared a bit */
    ALL_SPRITE_FLAGS = 0x0FFFFFFF,

    /* for each effect slot, the bit cleared when the slot's byte is 0 */
    EFFECT_SLOT_FIRST_BASE_BIT = 1 << 27,
    EFFECT_SLOT_SECOND_BASE_BIT = 1 << 20,
    EFFECT_SLOT_THIRD_BASE_BIT = 1 << 13,
    EFFECT_SLOT_FOURTH_BASE_BIT = 1 << 6,

    /* a shift by this much or more leaves no bits */
    SHIFT_ALL_BITS_OUT = 32
};

/* Logical shift right by the low byte of `amount`; shifts of 32 or more give 0. */
static u32 lsr_by_low_byte(u32 value, u32 amount) {
    u32 shift = amount & 0xFF;
    return shift >= SHIFT_ALL_BITS_OUT ? 0 : value >> shift;
}

/* Reads one scenario effect slot. Its value selects the bit (base_bit >> value) that is
 * cleared from the sprite flag mask. */
static u32 clear_effect_bit(u32 flags, u8 *effect_slot, u32 base_bit) {
    u32 effect_value = read_scenario_effect_byte(effect_slot);
    return flags & ~lsr_by_low_byte(base_bit, effect_value);
}

/* Starts from the full mask, clears one bit per scenario effect slot, and applies the
 * result to the object's sprite. */
void update_sprite_unk_0x2c_from_scenario_flags(BattleObject *obj, u8 *effect_slots) {
    u32 flags = ALL_SPRITE_FLAGS;
    flags = clear_effect_bit(flags, &effect_slots[EFFECT_SLOT_FIRST], EFFECT_SLOT_FIRST_BASE_BIT);
    flags = clear_effect_bit(flags, &effect_slots[EFFECT_SLOT_SECOND], EFFECT_SLOT_SECOND_BASE_BIT);
    flags = clear_effect_bit(flags, &effect_slots[EFFECT_SLOT_THIRD], EFFECT_SLOT_THIRD_BASE_BIT);
    flags = clear_effect_bit(flags, &effect_slots[EFFECT_SLOT_FOURTH], EFFECT_SLOT_FOURTH_BASE_BIT);
    call_sprite_setUnk0x2c_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(flags, (ObjectHeader *)obj);
}

/* 0811E314: inputs r5 (battle object); r5 is left unchanged. */
Next battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(void) {
    update_sprite_unk_0x2c_from_scenario_flags(G(BattleObject, R5),
                                               G(u8, A_eScenarioEffectState2000780 + SCENARIO_EFFECT_SLOTS_OFFSET));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurStateAction_811E360 ── */
/* the handlers of off_811E374 (typed functions, called directly) */
SpriteUpdateResult init_cutscene_sprite(u32 fallback_sprite, BattleObject *object,
                                        Rec_set_object_coords_from_cutscene_owner *owner, u8 sprite_byte3);
SpriteUpdateResult set_object_coords_from_cutscene(ObjectHeader *object,
                                                   Rec_set_object_coords_from_cutscene_owner *owner);
void clear_scenario_effect_scale_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask);

/* Selectors of off_811E374 (a byte offset; the ROM words, in order: 0x0811e385, 0x0811e3cd, 0x0811e40d). */
enum {
    RUN_BATTLE_OBJECT_INIT_CUTSCENE_SPRITE_811E384 = 0,
    RUN_BATTLE_OBJECT_SET_COORDS_FROM_CUTSCENE_SCRIPT_811E3CC = 4,
    RUN_SPRITE_CLEAR_SCENARIO_EFFECT_SCALE = 8,
};

/* Look up the handler for the object's current state and run it.
 * The state is a byte at offset 8. It is used directly as a byte offset into a
 * table of 32-bit handler addresses, so each entry is 4 bytes apart. */
void dispatch_cur_state_action(S2008450 *battleObject, u32 *last_param, u32 *last_address) {
    u8 state = battleObject->CurState;
    switch (state) {
    case RUN_BATTLE_OBJECT_INIT_CUTSCENE_SPRITE_811E384: {
        SpriteUpdateResult placed = init_cutscene_sprite(
            state, (BattleObject *)battleObject,
            (Rec_set_object_coords_from_cutscene_owner *)eScenarioEffectState2000780, A_eScenarioEffectState2000780);
        *last_param = placed.palette_record;
        *last_address = placed.last_sub_frame;
        break;
    }
    case RUN_BATTLE_OBJECT_SET_COORDS_FROM_CUTSCENE_SCRIPT_811E3CC: {
        SpriteUpdateResult update = set_object_coords_from_cutscene(
            (ObjectHeader *)battleObject, (Rec_set_object_coords_from_cutscene_owner *)eScenarioEffectState2000780);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_CLEAR_SCENARIO_EFFECT_SCALE:
        clear_scenario_effect_scale_with_offset_or_mask((ObjectHeader *)battleObject, last_address);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x02000780) */
        break;
    }
}

/* battleObject_dispatchCurStateAction_811E360: takes the battle object in r5.
 * Outputs (r2 r3 r5 r10 r11) are whatever the handler leaves behind. */
Next battleObject_dispatchCurStateAction_811E360(void) {
    dispatch_cur_state_action(G(S2008450, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_initCutsceneSprite_811E384 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult set_object_coords_from_cutscene(ObjectHeader *object,
                                                   Rec_set_object_coords_from_cutscene_owner *owner);

enum {
    CUTSCENE_GUI_SPRITE = 0x36,
    CUTSCENE_ANIMATION = 0,
    CUTSCENE_PALETTE_BANK = 10,
    CUTSCENE_SLOT_VALUE = 0x280,
    CUTSCENE_SUB_RECORD_VALUE = 0,
    CUTSCENE_SPRITE_PRIORITY = 0,
    CUTSCENE_SPRITE_PALETTE = 0
};

/* Initialize the cutscene sprite for a battle object: set its flags,
 * load the sprite, its animation and palette, then place it from the cutscene
 * script. Returns what the placement step leaves behind. */
SpriteUpdateResult init_cutscene_sprite(u32 fallback_sprite, BattleObject *object,
                                        Rec_set_object_coords_from_cutscene_owner *owner, u8 sprite_byte3) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    init_gui_sprite_initGuiSprite_8002770(CUTSCENE_GUI_SPRITE, fallback_sprite, (uintptr_t)object, sprite_byte3);
    set_sprite_animation_sprite_setAnimation(header, CUTSCENE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(CUTSCENE_PALETTE_BANK, header, (uintptr_t)object);
    slot_store_halfword_and_clear_field(CUTSCENE_SLOT_VALUE, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, CUTSCENE_SUB_RECORD_VALUE);
    set_sprite_priority_sprite_setPriority_8002E14(CUTSCENE_SPRITE_PRIORITY, header);
    set_sprite_palette(CUTSCENE_SPRITE_PALETTE, header);

    object->CurState = CUR_STATE_UPDATE;

    /* Set the sprite's coordinates from the active cutscene script. */
    return set_object_coords_from_cutscene(header, owner);
}

Next battleObject_initCutsceneSprite_811E384(void) {
    SpriteUpdateResult placed =
        init_cutscene_sprite(R1, G(BattleObject, R5), G(Rec_set_object_coords_from_cutscene_owner, R6), (u8)R6);
    R2 = placed.palette_record;
    R3 = placed.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_setCoordsFromCutsceneScript_811E3CC ── */
u32 read_scenario_effect_state_byte(void);
u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    /* Object flags bit 1: set when the owner's byte at 0x0D is zero. */
    CUTSCENE_SPRITE_SHOWN_FLAG = 0x02,

    /* Sprite placement: fixed X, and one row of height per scenario effect step. */
    SPRITE_BASE_X = 0xDC,
    SPRITE_BASE_Y = 0xC,
    SPRITE_ROW_HEIGHT = 0x10,

    /* Nudge applied when the script position is the cutscene's original one. */
    ORIGINAL_SCRIPT_X_SHIFT = 0x14,
    ORIGINAL_SCRIPT_Y_SHIFT = 8
};

/* Place a battle object's sprite for the cutscene script and update the sprite. */
SpriteUpdateResult set_object_coords_from_cutscene(ObjectHeader *object,
                                                   Rec_set_object_coords_from_cutscene_owner *owner) {
    u8 flags = object->Flags;
    if (owner->unk_0D == 0) {
        flags |= CUTSCENE_SPRITE_SHOWN_FLAG;
    } else {
        flags &= ~CUTSCENE_SPRITE_SHOWN_FLAG;
    }
    object->Flags = flags;

    /* The row comes from the scenario effect state. */
    u32 row = read_scenario_effect_state_byte();
    u32 x = SPRITE_BASE_X;
    u32 y = row * SPRITE_ROW_HEIGHT + SPRITE_BASE_Y;

    /* Nudge the sprite when the script position check matches. */
    u32 originalPos, matchFlag;
    if (check_original_cutscene_script_pos(A_dword_8089128, &originalPos, &matchFlag) != 0) {
        x -= ORIGINAL_SCRIPT_X_SHIFT;
        y += ORIGINAL_SCRIPT_Y_SHIFT;
    }

    set_sprite_coordinates(x, y, (BattleObject *)object);
    return sprite_update_frame(object);
}

Next battleObject_setCoordsFromCutsceneScript_811E3CC(void) {
    SpriteUpdateResult update =
        set_object_coords_from_cutscene(G(ObjectHeader, R5), G(Rec_set_object_coords_from_cutscene_owner, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScenarioEffectScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScenarioEffectScale(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* sprite_clearScenarioEffectScale: 0811E40C-0811E418
 * Forwards the sprite (in r5) to sprite_clearScaleAndMakeUnscalable_80468E0.
 * The callee's results (r0-r7 and flags) stay in the guest registers, so nothing is returned here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_scenario_effect_scale_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScenarioEffectScale((u8 *)sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_scenario_effect_scale(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    clear_scenario_effect_scale_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_clearScenarioEffectScale(r5 = sprite) -> r2, r3 */
Next sprite_clearScenarioEffectScale(void) {
    clear_scenario_effect_scale_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── object_dispatchModeHandler ── */
/* object_dispatchModeHandler: 0811E418-0811E438 THUMB, bn6f asm32.s:35335
 *
 * Calls the handler for the object's current mode. The mode is a byte of the
 * object, used directly as a byte offset into a table of three handlers
 * (off_811E42C). */

SpriteUpdateResult init_sprite_obj_a1(u32 r1, BattleObject *object);
SpriteUpdateResult update_sprite_obj_a1(ObjectHeader *obj);
SpriteUpdateResult step_color_fade_in_and_update(ObjectHeader *object);

/* Byte offsets into the handler table. */
enum { MODE_INIT = 0, MODE_UPDATE = 4, MODE_FADE_IN = 8 };

/* Run the handler for the object's mode on the same object and hand back what its sprite update reports. */
SpriteUpdateResult run_object_mode_handler(BattleObject *object, SpriteUpdateResult kept) {
    u32 mode = object->CurState;

    switch (mode) {
    case MODE_INIT:
        return init_sprite_obj_a1(mode, object);
    case MODE_UPDATE:
        return update_sprite_obj_a1((ObjectHeader *)object);
    case MODE_FADE_IN:
        return step_color_fade_in_and_update((ObjectHeader *)object);
    default: /* past the table: out of domain */
        return kept;
    }
}

Next object_dispatchModeHandler(void) {
    /* The original pushes LR and pops it as the return address, so keep the entry LR. */
    u32 return_addr = LR;
    SpriteUpdateResult kept = {.sub_frame_offset = R0, .palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = run_object_mode_handler(G(BattleObject, R5), kept);
    R0 = update.sub_frame_offset;
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_initSpriteObjA1 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSpriteObjA1(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteObjA1(u32 r0, BattleObject *r5) {
    slot_store_halfword_and_clear_field(r0, G(S2008450, ((u32)(uintptr_t)r5)));
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteObjA1(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

void randomize_lane_spawn_pos(BattleObject *object);
/* generated wrapper: object_randomizeLaneSpawnPos calls its typed function randomize_lane_spawn_pos directly (C values, no guest registers) */
static inline void call_object_randomizeLaneSpawnPos(BattleObject *object) {
    randomize_lane_spawn_pos(object);
}

void object_setRandomStateByte_typed(BattleObject *object);
/* generated wrapper: object_setRandomStateByte calls its typed function object_setRandomStateByte_typed directly (C values, no guest registers) */
static inline void call_object_setRandomStateByte(BattleObject *object) {
    object_setRandomStateByte_typed(object);
}

SpriteUpdateResult update_sprite_obj_a1(ObjectHeader *obj);
enum {
    SPRITE_OBJ_A1_GUI_SPRITE = 0xA1,
    SPRITE_OBJ_A1_GUI_SPRITE_BYTE3 = 0x80,
    SPRITE_OBJ_A1_POSITION_HALFWORD = 0x280,
    SPRITE_OBJ_A1_PALETTE_BANK = 0xC,
    SPRITE_OBJ_A1_PRIORITY = 2
};

/* Set up a sprite object A1: write its flags, configure its sprite
 * (animation, shadow, palette, priority), randomise its lane and state,
 * set its state and action, then refresh the sprite. */
SpriteUpdateResult init_sprite_obj_a1(u32 fallbackSprite, BattleObject *object) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(SPRITE_OBJ_A1_GUI_SPRITE, fallbackSprite, (uintptr_t)object,
                                          SPRITE_OBJ_A1_GUI_SPRITE_BYTE3);
    call_sprite_setAnimation_object_initSpriteObjA1(1, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteObjA1(SPRITE_OBJ_A1_POSITION_HALFWORD, object);
    call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteObjA1(SPRITE_OBJ_A1_PALETTE_BANK,
                                                                      (ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(SPRITE_OBJ_A1_PRIORITY, (ObjectHeader *)object);
    call_object_randomizeLaneSpawnPos(object);
    call_object_setRandomStateByte(object);
    object->CurState = CUR_STATE_UPDATE;
    object->CurAction = 1;
    return update_sprite_obj_a1((ObjectHeader *)object);
}

/* object_initSpriteObjA1: r1 = fallback sprite pointer, r5 = object pointer */
Next object_initSpriteObjA1(void) {
    u32 object = R5;
    SpriteUpdateResult update = init_sprite_obj_a1(R1, G(BattleObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteObjA1 ── */
void object_step_color_fade_in(ObjectHeader *object);
void randomize_lane_spawn_pos(BattleObject *object);
void object_setRandomStateByte_typed(BattleObject *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* object_updateSpriteObjA1 (0811E490): per-frame update for a sprite object that
 * accelerates leftwards across its lane. */

/* Sprite object 0xA1, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x7];
    u8 CountdownFrames; /* 0x07 */
    u8 State;           /* 0x08 */
    u8 Mode;            /* 0x09 */
    u8 pad_0A[0x2];
    union {
        u32 XFixed; /* 0x0C: 16.16 fixed point */
        struct {
            u8 pad_0C[0x2];
            u16 X; /* 0x0E: screen X, the whole part of XFixed */
        };
    };
    u8 pad_10[0x2];
    u16 Y;     /* 0x12: screen Y */
    u32 Speed; /* 0x14: 16.16 fixed point, leftwards */
    u8 pad_18[0x4];
    u16 FadeTimer; /* 0x1C */
} LaneSpriteObject_object_updateSpriteObjA1;

enum {
    MODE_MOVING = 0,
    MODE_COUNTDOWN = 1,
    MODE_FADE_OUT = 2,
    STATE_LEFT_SCREEN = 8,
    FADE_OUT_FRAME_THRESHOLD = 0x10, /* global byte_2011E42 must reach this */
    SPEED_STEP = 0x8000,             /* 16.16 fixed point, +0.5 px per frame */
    OFFSCREEN_LEFT_X = -168          /* the object has left the screen below this X */
};

SpriteUpdateResult update_sprite_obj_a1(ObjectHeader *obj) {
    LaneSpriteObject_object_updateSpriteObjA1 *sprite = (LaneSpriteObject_object_updateSpriteObjA1 *)obj;
    bool update_coords = true;

    /* Late in the stage, start fading this object out. */
    if (byte_2011E42 >= FADE_OUT_FRAME_THRESHOLD) {
        if (sprite->Mode != MODE_FADE_OUT) {
            sprite->Mode = MODE_FADE_OUT;
            sprite->FadeTimer = 0;
        }
        object_step_color_fade_in(obj);
    }

    if (sprite->Mode == MODE_COUNTDOWN) {
        /* Tick the timer; when it runs out, start moving. */
        if (--sprite->CountdownFrames == 0) {
            sprite->Mode = MODE_MOVING;
        }
    } else {
        /* Accelerate, then move left by the speed. */
        u32 speed = sprite->Speed + SPEED_STEP;
        sprite->Speed = speed;

        u32 x_fixed = sprite->XFixed - speed;
        sprite->XFixed = x_fixed;

        if (((s32)x_fixed >> 16) < OFFSCREEN_LEFT_X) {
            if (sprite->Mode == MODE_FADE_OUT) {
                /* A fading object that leaves is marked and skips the position update. */
                sprite->State = STATE_LEFT_SCREEN;
                update_coords = false;
            } else {
                /* Otherwise pick a new lane position and a new countdown. */
                randomize_lane_spawn_pos((BattleObject *)obj);
                object_setRandomStateByte_typed((BattleObject *)obj);
                sprite->Mode++;
            }
        }
    }

    if (update_coords) {
        set_sprite_coordinates(sprite->X, sprite->Y, (BattleObject *)obj);
    }

    return sprite_update_frame(obj);
}

/* object_updateSpriteObjA1: r5 = object -> r2, r3 from the sprite update */
Next object_updateSpriteObjA1(void) {
    SpriteUpdateResult update = update_sprite_obj_a1(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_stepColorFadeInAndUpdate ── */
void object_step_color_fade_in(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Step the object's colour fade-in, then update its sprite right away.
 * Returns what the sprite update reports: the sub-frame resource offset,
 * the palette row and record, and its leftover value. */
SpriteUpdateResult step_color_fade_in_and_update(ObjectHeader *object) {
    object_step_color_fade_in(object);
    return sprite_update_frame(object);
}

Next object_stepColorFadeInAndUpdate(void) {
    SpriteUpdateResult result = step_color_fade_in_and_update(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_randomizeLaneSpawnPos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_randomizeLaneSpawnPos(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

enum {
    LANE_HEIGHT = 0x20,      /* pixels per lane */
    LANE_RANDOM_MASK = 0x1F, /* random offset within a lane */
    LANE_SPAWN_BASE_Y = 0x10,
    LANE_SPAWN_X = 0x15E,        /* off-screen to the right */
    LANE_SPAWN_UNK_14 = 0x180000 /* initial value of the word at 0x14 */
};

/* Fields of the lane sprite object, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0E];
    u16 SpawnX;
    u8 pad_10[0x4];
    u32 unk_14;
} LaneSpriteObject;

/* Places a newly spawned object at a random Y position within its lane, off the
 * right edge of the screen. The lane index is byte 3 of the object. The Y position
 * is lane * 32, plus a random offset in 0..31, plus 16. */
void randomize_lane_spawn_pos(BattleObject *object) {
    u32 random_offset = call_GetRNG() & LANE_RANDOM_MASK;
    u8 lane = object->ListIndex;
    u16 spawn_y = lane * LANE_HEIGHT + random_offset + LANE_SPAWN_BASE_Y;
    LaneSpriteObject *lane_sprite = (LaneSpriteObject *)object;

    lane_sprite->SpawnX = LANE_SPAWN_X;
    object->PanelXY = spawn_y;
    call_sprite_setCoordinates_object_randomizeLaneSpawnPos(LANE_SPAWN_X, spawn_y, object);
    lane_sprite->unk_14 = LANE_SPAWN_UNK_14;
}

/* object_randomizeLaneSpawnPos: 0811E51C-0811E548 THUMB, bn6f asm32.s:35479
 * inputs: r5 | outputs: r7 (left by the GetRNG call) | preserved: r7 */
Next object_randomizeLaneSpawnPos(void) {
    randomize_lane_spawn_pos(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setRandomStateByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_object_setRandomStateByte(void) {
    return advance_rng_GetRNG().result;
}

enum {
    RANDOM_STATE_MASK = 0x3F /* the random state byte keeps 6 bits of the RNG value */
};

/* Store a random 6-bit value at object+7. Seeds the object's random state byte. */
void object_setRandomStateByte_typed(BattleObject *object) {
    u32 rng = call_GetRNG_object_setRandomStateByte();
    object->Param4 = rng & RANDOM_STATE_MASK;
}

/* object_setRandomStateByte: r5 = object -> (no results) */
Next object_setRandomStateByte(void) {
    object_setRandomStateByte_typed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepColorFadeIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_object_stepColorFadeIn(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

enum {
    FADE_STEP_COUNT = 0x20, /* the fade step stops advancing below this */
    COLOR_SHADER_FLAG = 0x8000
};

/* An object that can fade in, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u16 FadeStep;
} ColorFadeObject;

/* Each frame the object's color shader is set from its fade step (the same value
 * in all three 5-bit channels, plus the shader flag), then the step advances
 * until it reaches its last value. */
void object_step_color_fade_in(ObjectHeader *object) {
    ColorFadeObject *fade = (ColorFadeObject *)object;
    u32 step = fade->FadeStep;
    u32 color = step | (step << 5) | (step << 10) | COLOR_SHADER_FLAG;
    call_sprite_setColorShader_object_stepColorFadeIn(color, object);

    /* Re-read the step after the shader call, then advance it unless it is done. */
    u32 next_step = fade->FadeStep + 1;
    if (next_step < FADE_STEP_COUNT) {
        fade->FadeStep = next_step;
    }
}

/* object_stepColorFadeIn(r5 = object) */
Next object_stepColorFadeIn(void) {
    object_step_color_fade_in(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchGuiSpriteSubstate_811E57C ── */
SpriteUpdateResult init_gui_top_right_sprite(u32 initArg, BattleObject *sprite);
SpriteUpdateResult tick_top_right_sprite(ObjectHeader *spriteState);
void make_gui_sprite_unscalable(ObjectHeader *sprite);

/* The substate is a byte offset into a three-entry handler table. */
enum { SUBSTATE_INIT = 0, SUBSTATE_TICK = 4, SUBSTATE_MAKE_UNSCALABLE = 8 };

/* Run the GUI sprite handler for the object's substate. The init and tick handlers
 * report the palette record and last sub-frame; the third leaves both outputs alone. */
void dispatch_gui_sprite_substate(BattleObject *obj, u32 *paletteRecord, u32 *lastSubFrame) {
    u8 substate = obj->CurState;
    SpriteUpdateResult result;

    switch (substate) {
    case SUBSTATE_INIT:
        result = init_gui_top_right_sprite(substate, obj);
        *paletteRecord = result.palette_record;
        *lastSubFrame = result.last_sub_frame;
        break;
    case SUBSTATE_TICK:
        result = tick_top_right_sprite((ObjectHeader *)obj);
        *paletteRecord = result.palette_record;
        *lastSubFrame = result.last_sub_frame;
        break;
    case SUBSTATE_MAKE_UNSCALABLE:
        make_gui_sprite_unscalable((ObjectHeader *)obj);
        break;
    default:
        /* past the end of the table: out of domain */
        break;
    }
}

Next battleObject_dispatchGuiSpriteSubstate_811E57C(void) {
    u32 object = R5;
    dispatch_gui_sprite_substate(G(BattleObject, R5), &R2, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── initGuiTopRightSprite ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult tick_top_right_sprite(ObjectHeader *spriteState);

enum {
    TOP_RIGHT_GUI_SPRITE_ID = 0x3A,      /* entry of the GUI sprite table */
    GUI_SPRITE_SETUP_BYTE3 = 0x80,       /* last argument of the GUI sprite setup */
    TOP_RIGHT_SPRITE_SLOT_VALUE = 0x280, /* halfword stored in the sprite's slot */
    TOP_RIGHT_SPRITE_PALETTE_BANK = 10,
    TOP_RIGHT_SPRITE_X = 216,
    TOP_RIGHT_SPRITE_Y = 14
};

/* Create the fixed GUI sprite at the top right of the screen and run its first update. */
SpriteUpdateResult init_gui_top_right_sprite(u32 initArg, BattleObject *sprite) {
    ObjectHeader *header = (ObjectHeader *)sprite;

    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(TOP_RIGHT_GUI_SPRITE_ID, initArg, (uintptr_t)sprite, GUI_SPRITE_SETUP_BYTE3);

    /* Load the initial animation without a shadow. */
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Set up the sprite's graphics, palette and display priority. */
    slot_store_halfword_and_clear_field(TOP_RIGHT_SPRITE_SLOT_VALUE, (S2008450 *)sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(TOP_RIGHT_SPRITE_PALETTE_BANK, header,
                                                                     (uintptr_t)sprite);
    set_sprite_palette(0, header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, (ObjectHeader *)sprite);
    set_sprite_coordinates(TOP_RIGHT_SPRITE_X, TOP_RIGHT_SPRITE_Y, sprite);

    /* Enter the active state and run the first update. */
    sprite->CurState = CUR_STATE_UPDATE;
    return tick_top_right_sprite((ObjectHeader *)sprite);
}

Next initGuiTopRightSprite(void) {
    u32 object = R5;
    SpriteUpdateResult result = init_gui_top_right_sprite(R1, G(BattleObject, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── gui_tickTopRightSprite_811E5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_sprite_mask_from_event_flags(ObjectHeader *sprite_object);
/* generated wrapper: gui_updateTopRightSpriteMaskFromEventFlags_811E600 calls its typed function update_sprite_mask_from_event_flags directly (C values, no guest registers) */
static inline ObjectHeader *call_sub_811E600(ObjectHeader *sprite_object) {
    update_sprite_mask_from_event_flags(sprite_object);
    return sprite_object;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_gui_tickTopRightSprite_811E5EC(ObjectHeader *header) {
    return sprite_update_frame(header);
}

/* Advance the top-right GUI sprite: refresh its flag mask, then run the
 * sprite update. Returns the sprite state that sprite_update leaves behind. */
SpriteUpdateResult tick_top_right_sprite(ObjectHeader *spriteState) {
    spriteState = call_sub_811E600(spriteState);
    return call_sprite_update_gui_tickTopRightSprite_811E5EC(spriteState);
}

/* gui_tickTopRightSprite_811E5EC(r5 = sprite state) */
Next gui_tickTopRightSprite_811E5EC(void) {
    SpriteUpdateResult result = tick_top_right_sprite(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_makeGuiSpriteUnscalable_811E5F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0(u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* Make a GUI sprite unscalable: clears its scale. The callee's results and flags
 * are left in place for the caller, so nothing is returned here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void make_gui_sprite_unscalable_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0((u8 *)sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void make_gui_sprite_unscalable(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    make_gui_sprite_unscalable_with_offset_or_mask(sprite, &offset_or_mask);
}

/* battleObject_makeGuiSpriteUnscalable_811E5F8(r5 = sprite) -> returns to lr */
Next battleObject_makeGuiSpriteUnscalable_811E5F8(void) {
    make_gui_sprite_unscalable_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── gui_updateTopRightSpriteMaskFromEventFlags_811E600 ── */
/* Bit width of a guest word: a shift by this many or more leaves nothing. */
#define WORD_BIT_COUNT 32

/* Sprite mask before any bit is cleared. */
#define SPRITE_MASK_INITIAL 0x3FF00000u

/* Top bit of the sprite event-flag mask; it is shifted down by the count of set flags. */
#define SPRITE_MASK_TOP_BIT 0x20000000u

FlagCount count_flags_from_first_id(u32 *last_flag_address);

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_811E600(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Logical shift right by a variable amount: only the low byte of the amount counts,
 * and a shift of a full word or more gives 0 */
static u32 lsr_by_register(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= WORD_BIT_COUNT) {
        return 0;
    }
    return value >> amount;
}

/* Clear one bit of the top-right sprite's mask, chosen by the number of set event flags,
 * and store the mask in the sprite. */
void update_sprite_mask_from_event_flags(ObjectHeader *sprite_object) {
    u32 last_flag_address;
    FlagCount flags = count_flags_from_first_id(&last_flag_address);

    /* bit = the top mask bit shifted right by the count of set flags */
    u32 bit = lsr_by_register(SPRITE_MASK_TOP_BIT, flags.set_count);

    call_sprite_setUnk0x2c_sub_811E600(SPRITE_MASK_INITIAL & ~bit, sprite_object);
}

/* gui_updateTopRightSpriteMaskFromEventFlags_811E600(r5 = object with the sprite) -> r5 (unchanged) */
Next gui_updateTopRightSpriteMaskFromEventFlags_811E600(void) {
    /* r7 is preserved for the caller across the calls */
    u32 caller_r7 = R7;
    update_sprite_mask_from_event_flags(G(ObjectHeader, R5));
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSpriteInitByMode_811E61C ── */
SpriteUpdateResult init_sprite_type23(u32 gui_arg, BattleObject *object);
SpriteUpdateResult init_sprite_type23_tail(ObjectHeader *object_addr);
void forward_clear_scale_and_unscalable(ObjectHeader *sprite);

/* The selector byte is a byte offset into the table of sprite-init handlers. */
enum { SPRITE_INIT_CREATE = 0, SPRITE_INIT_UPDATE = 4, SPRITE_INIT_CLEAR_SCALE = 8 };

/* Run the sprite-init handler picked by the object's selector byte.
 * The two sprite-updating handlers report the palette record address and one more
 * left-over value; the scale-clearing handler leaves both outputs to its own callees,
 * so nothing is stored for it. */
void run_object_handler_battleObject_dispatchSpriteInitByMode_811E61C(S2008450 *object, u32 *palette_record,
                                                                      u32 *left_over) {
    u32 handler_offset = object->CurState;
    SpriteUpdateResult outcome;

    switch (handler_offset) {
    case SPRITE_INIT_CREATE:
        outcome = init_sprite_type23(handler_offset, (BattleObject *)object);
        *palette_record = outcome.palette_record;
        *left_over = outcome.last_sub_frame;
        break;
    case SPRITE_INIT_UPDATE:
        outcome = init_sprite_type23_tail((ObjectHeader *)object);
        *palette_record = outcome.palette_record;
        *left_over = outcome.last_sub_frame;
        break;
    case SPRITE_INIT_CLEAR_SCALE:
        forward_clear_scale_and_unscalable((ObjectHeader *)object);
        break;
    default: /* past the three-entry table: not a valid selector */
        break;
    }
}

/* battleObject_dispatchSpriteInitByMode_811E61C: r5 = object -> returns after running its handler.
 * Only the handler's own outputs (r2 r3 r5 r11) remain; r10 stays A_eToolkit. */
Next battleObject_dispatchSpriteInitByMode_811E61C(void) {
    u32 return_addr = LR;
    run_object_handler_battleObject_dispatchSpriteInitByMode_811E61C(G(S2008450, R5), &R2, &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_initSpriteType23 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult init_sprite_type23_tail(ObjectHeader *object_addr);

enum {
    SPRITE23_GUI_ID = 0x39,         /* GUI sprite id passed to initGuiSprite */
    SPRITE23_GUI_BYTE3 = 0x80,      /* initial value of the GUI sprite's byte 3 */
    SPRITE23_SLOT_HALFWORD = 0x2A8, /* halfword passed to the slot list */
    SPRITE23_PALETTE_BANK = 0x0B,   /* sprite palette bank index */
    SPRITE23_X = 0xDC,              /* screen position of the sprite */
    SPRITE23_Y = 0x2C
};

/* Set up the type-23 sprite object: header flags, GUI sprite, animation, palette,
 * priority, position, then hand off to the tail setup. */
SpriteUpdateResult init_sprite_type23(u32 gui_arg, BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(SPRITE23_GUI_ID, gui_arg, (uintptr_t)object, SPRITE23_GUI_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    slot_store_halfword_and_clear_field(SPRITE23_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(SPRITE23_PALETTE_BANK, header, (uintptr_t)object);
    set_sprite_palette(0, header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, header);
    set_sprite_coordinates(SPRITE23_X, SPRITE23_Y, object);
    object->CurState = CUR_STATE_UPDATE;
    return init_sprite_type23_tail(header);
}

/* object_initSpriteType23(r1 = gui arg, r5 = object) */
Next object_initSpriteType23(void) {
    SpriteUpdateResult result = init_sprite_type23(R1, G(BattleObject, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_initSpriteType23Tail ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_mask_from_crow_lesson_flag(ObjectHeader *object);
/* generated wrapper: sprite_setMaskFromCrowLessonFlag_811E6A0 calls its typed function set_mask_from_crow_lesson_flag directly (C values, no guest registers) */
static inline u32 call_sprite_setMaskFromCrowLessonFlag_811E6A0(ObjectHeader *object) {
    set_mask_from_crow_lesson_flag(object);
    return (u32)(uintptr_t)object;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_object_initSpriteType23Tail(u32 header) {
    return sprite_update_frame(G(ObjectHeader, header));
}

/* object_initSpriteType23Tail: 0811E68C-0811E698
 * Calls sprite_setMaskFromCrowLessonFlag_811E6A0(object), then sprite_update(object).
 * Returns the object pointer that sprite_update leaves behind. The extra results
 * from sprite_update stay in the registers from the wrapper call. */
SpriteUpdateResult init_sprite_type23_tail(ObjectHeader *object_addr) {
    u32 masked_object = call_sprite_setMaskFromCrowLessonFlag_811E6A0(object_addr);
    return call_sprite_update_object_initSpriteType23Tail(masked_object);
}

/* object_initSpriteType23Tail(object, link register) -> object, plus sprite_update's extra results.
 * The calls overwrite the link register, so the entry value is saved first and
 * restored before returning, as the original's pop {pc} does. The link register
 * is a clobber, so writing it here is allowed. */
Next object_initSpriteType23Tail(void) {
    u32 return_addr = LR;
    SpriteUpdateResult result = init_sprite_type23_tail(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndMakeUnscalableThunk_811E698 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E698(u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* sprite_clearScaleAndMakeUnscalable_80468E0 does the work. This function only
 * forwards the sprite argument to it; the callee's r0-r7 and flags are kept.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void forward_clear_scale_and_unscalable_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E698((u8 *)sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void forward_clear_scale_and_unscalable(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    forward_clear_scale_and_unscalable_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_clearScaleAndMakeUnscalableThunk_811E698(r5 = sprite) -> r2, r3 */
Next sprite_clearScaleAndMakeUnscalableThunk_811E698(void) {
    u32 return_lr = LR;
    forward_clear_scale_and_unscalable_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_setMaskFromCrowLessonFlag_811E6A0 ── */
u8 crow_lesson_flag(void);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

/* Look up the sprite mask byte for the crow lesson flag and store it, shifted
 * into the top byte, in field 0x2C of the object's sprite. */
void set_mask_from_crow_lesson_flag(ObjectHeader *object) {
    u8 lessonFlag = crow_lesson_flag();
    /* ROM table of sprite mask bytes indexed by the lesson flag */
    u8 spriteMask = byte_811E6B8[lessonFlag];
    store_script_param(object, spriteMask << 24);
}

/* sprite_setMaskFromCrowLessonFlag_811E6A0(r5 = object) */
Next sprite_setMaskFromCrowLessonFlag_811E6A0(void) {
    set_mask_from_crow_lesson_flag(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── e_dispatchByState ── */
SpriteUpdateResult init_object_sprite_type_35(ObjectHeader *object, u32 object_addr, u32 fallback_sprite);
SpriteUpdateResult reset_sprite_to_center(BattleObject *sprite);
void clear_sprite_scale(ObjectHeader *sprite);

/* The state byte is a byte offset into the handler table. */
enum { STATE_INIT_SPRITE_e_dispatchByState = 0, STATE_RESET_TO_CENTER = 4, STATE_CLEAR_SCALE_e_dispatchByState = 8 };

/* Run the sprite update handler chosen by the object's state byte.
 * The init and reset handlers report the palette record and the last sub-frame
 * read; the clear-scale handler reports neither, so both outputs are then left
 * as that handler left them. */
void dispatch_by_state_e_dispatchByState(BattleObject *object, u32 object_address, u32 *palette_record,
                                         u32 *last_sub_frame) {
    u8 state = object->CurState;
    SpriteUpdateResult update;

    switch (state) {
    case STATE_INIT_SPRITE_e_dispatchByState:
        update = init_object_sprite_type_35((ObjectHeader *)object, object_address, state);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case STATE_RESET_TO_CENTER:
        update = reset_sprite_to_center(object);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case STATE_CLEAR_SCALE_e_dispatchByState:
        clear_sprite_scale((ObjectHeader *)object);
        break;
    default:
        /* past the handler table: not a valid state */
        break;
    }
}

/* e_dispatchByState: dispatches on the object's state; the handler's results
 * are the function's results. */
Next e_dispatchByState(void) {
    dispatch_by_state_e_dispatchByState(G(BattleObject, R5), R5, &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── initObjectSpriteType35 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult reset_sprite_to_center(BattleObject *sprite);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

enum {
    SPRITE_TYPE35_SPRITE_ID = 0x63,
    SPRITE_TYPE35_PALETTE_BANK = 0xB,
    SPRITE_TYPE35_SLOT_VALUE = 0x1F0,
    SPRITE_TYPE35_INITIAL_STATE = 4
};

/* Initialize an object sprite of type 35: set up animation, palette,
 * priority and no shadow, then recenter it. */
SpriteUpdateResult init_object_sprite_type_35(ObjectHeader *object, u32 object_addr, u32 fallback_sprite) {
    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    init_gui_sprite_initGuiSprite_8002770(SPRITE_TYPE35_SPRITE_ID, fallback_sprite, object_addr, 0);
    set_sprite_animation_sprite_setAnimation(object, 0);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    set_sprite_no_shadow(object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(SPRITE_TYPE35_PALETTE_BANK, object, object_addr);
    slot_store_halfword_and_clear_field(SPRITE_TYPE35_SLOT_VALUE, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, object);
    set_sprite_palette(0, object);
    ((BattleObject *)object)->CurState = SPRITE_TYPE35_INITIAL_STATE;
    return reset_sprite_to_center((BattleObject *)object);
}

/* initObjectSpriteType35(r1 = fallback sprite, r5 = object sprite) -> r2, r3 */
Next initObjectSpriteType35(void) {
    SpriteUpdateResult update = init_object_sprite_type_35(G(ObjectHeader, R5), R5, R1);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_resetToCenter ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Screen position a sprite is reset to (both axes). */
enum { SPRITE_CENTER_X = 0x78, SPRITE_CENTER_Y = 0x78 };

/* Move the sprite to the centre position, then update it so the change takes effect. */
SpriteUpdateResult reset_sprite_to_center(BattleObject *sprite) {
    set_sprite_coordinates(SPRITE_CENTER_X, SPRITE_CENTER_Y, sprite);
    return sprite_update_frame((ObjectHeader *)sprite);
}

/* sprite_resetToCenter(r5 = sprite object); r2 and r3 are left as the sprite update leaves them */
Next sprite_resetToCenter(void) {
    SpriteUpdateResult update = reset_sprite_to_center(G(BattleObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScale(u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* sprite_clearScale (0811E73C): clear a sprite's scale by calling
 * sprite_clearScaleAndMakeUnscalable_80468E0. The original is a plain tail
 * call (push lr / bl / pop pc), so the callee's registers and flags are
 * returned as it leaves them.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_sprite_scale_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScale((u8 *)sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scale(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    clear_sprite_scale_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_clearScale(r5 = sprite) -> r2, r3 */
Next sprite_clearScale(void) {
    clear_sprite_scale_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_buildGaugeTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sprite_buildGaugeTiles(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

LevelLookup lookup_level_threshold(void);
/* generated wrapper: groundmanMinigame_getGaugeLevel_8144010 calls its typed function lookup_level_threshold directly (C values, no guest registers) */
static inline u32 call_sub_8144010(void) {
    return lookup_level_threshold().level;
}

GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueWordAlignedGFXTransfer calls its typed function queue_gfx_transfer_QueueWordAlignedGFXTransfer directly (C values, no guest registers) */
static inline void call_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, size, 3);
}

enum {
    GAUGE_MASK_BITS = 32,     /* bits in one gauge word */
    GAUGE_PIXELS_PER_ROW = 8, /* fill pixels covered by one full gauge row */
};

/* Mask with every bit set; shifting it right keeps the top bits of a partial row. */
static const u32 GAUGE_ALL_ONES_MASK = 0xFFFFFFFFu;

/* Keeps the top bits of a partial gauge row: 32 - 4*filled low bits are shifted
 * out, so a mask of ones is shifted right by that amount (0 once it reaches 32). */
static u32 gauge_partial_mask(s32 filled_pixels) {
    u32 shift = (GAUGE_MASK_BITS - (filled_pixels << 2)) & 0xFF;
    if (shift >= GAUGE_MASK_BITS) {
        return 0;
    }
    return GAUGE_ALL_ONES_MASK >> shift;
}

/* Rebuilds the 0x340-byte gauge tile buffer from the fill-pattern table and
 * queues it for VRAM. Returns saved_r5 unchanged: the original restores r5
 * from the stack, and the call to groundmanMinigame_getGaugeLevel_8144010 may have changed it. */
u32 build_gauge_tiles(u32 saved_r5) {
    enum {
        GAUGE_ROWS = 13,
        GAUGE_ROW_BYTES = 0x40,
        GAUGE_ROW_WORDS = GAUGE_ROW_BYTES / 4,
        GAUGE_WORDS_PER_ROW = 10,
        GAUGE_TILE_BYTES = 0x340,
        GAUGE_VRAM_DEST = 0x6014180,
    };

    u32 buffer = A_unk_2027000;
    call_ZeroFillByWord_sprite_buildGaugeTiles(buffer, GAUGE_TILE_BYTES);

    /* Pixels still to fill: once this drops below a full row, the last row is partial. */
    s32 remaining = call_sub_8144010();

    for (u32 row = 0; row < GAUGE_ROWS; row++) {
        u32 pattern = byte_811E7A0[row];

        if (remaining < GAUGE_PIXELS_PER_ROW) {
            pattern &= gauge_partial_mask(remaining);
            remaining = 0;
        } else {
            remaining -= GAUGE_PIXELS_PER_ROW;
        }

        for (u32 col = 0; col < GAUGE_WORDS_PER_ROW; col++) {
            unk_2027000[row * GAUGE_ROW_WORDS + col] = pattern;
        }
    }

    call_QueueWordAlignedGFXTransfer(buffer, GAUGE_VRAM_DEST, GAUGE_TILE_BYTES);
    return saved_r5;
}

/* sprite_buildGaugeTiles: r5 is the only output; the typed function returns it unchanged. */
Next sprite_buildGaugeTiles(void) {
    R5 = build_gauge_tiles(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchUpdate ── */
/* sprite_dispatchUpdate: 0811E7D4-0811E7F8 THUMB.
 * Looks up a handler in off_811E7E8 by the byte at object+8 and calls it.
 * The handler gets r0 = its table entry, r1 = the index, r6 = eStruct2001010,
 * and r5 = the object. Whatever the handler leaves in r5/r2/r3/r10/r11 stays there. */

/* the handlers of off_811E7E8 (typed functions, called directly) */
SpriteUpdateResult init_type23_centered_sprite(BattleObject *object, u32 fallback_sprite);
SpriteUpdateResult update_sprite_at_center(BattleObject *object);
void clear_sprite_scale_mode(ObjectHeader *sprite);

/* Selectors of off_811E7E8 (a byte offset; the ROM words, in order: 0x0811e7f9, 0x0811e841, 0x0811e851). */
enum {
    RUN_BATTLE_OBJECT_INIT_TYPE23_CENTERED_SPRITE_811E7F8 = 0,
    RUN_SPRITE_UPDATE_AT_CENTER = 4,
    RUN_SPRITE_CLEAR_SCALE_MODE_STEP_811E850 = 8,
};

void dispatch_sprite_update(S2008450 *object, u32 *last_param, u32 *last_address) {
    /* The byte at +8 selects one of three handlers in the table. */
    u32 index = object->CurState;
    switch (index) {
    case RUN_BATTLE_OBJECT_INIT_TYPE23_CENTERED_SPRITE_811E7F8: {
        SpriteUpdateResult update = init_type23_centered_sprite((BattleObject *)object, index);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_UPDATE_AT_CENTER: {
        SpriteUpdateResult update = update_sprite_at_center((BattleObject *)object);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_CLEAR_SCALE_MODE_STEP_811E850:
        clear_sprite_scale_mode((ObjectHeader *)object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x02001010) */
        break;
    }
}

Next sprite_dispatchUpdate(void) {
    dispatch_sprite_update(G(S2008450, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_initType23CenteredSprite_811E7F8 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult update_sprite_at_center(BattleObject *object);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

enum {
    CENTERED_SPRITE_ID = 0x64,
    CENTERED_SPRITE_PALETTE_BANK = 0xB,
    CENTERED_SPRITE_SLOT_HALFWORD = 0x230,
    CENTERED_SPRITE_STATE = 4
};

/* Set up a type-23 battle object with a centred sprite: mark the object type,
 * pick the animation and palette, drop the shadow, then place the sprite at
 * the centre of the screen. The fallback sprite comes from the caller and is
 * passed on to the sprite initialisation unchanged. */
SpriteUpdateResult init_type23_centered_sprite(BattleObject *object, u32 fallback_sprite) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(CENTERED_SPRITE_ID, fallback_sprite, (uintptr_t)object, 0);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(CENTERED_SPRITE_PALETTE_BANK, header,
                                                                     (uintptr_t)object);
    slot_store_halfword_and_clear_field(CENTERED_SPRITE_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, header);
    set_sprite_palette(0, header);
    object->CurState = CENTERED_SPRITE_STATE;
    return update_sprite_at_center(object);
}

/* battleObject_initType23CenteredSprite_811E7F8: r1, r5 in; r2, r3, r5 out. */
Next battleObject_initType23CenteredSprite_811E7F8(void) {
    u32 saved_r5 = R5;
    SpriteUpdateResult update = init_type23_centered_sprite(G(BattleObject, R5), R1);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_updateAtCenter ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { SPRITE_CENTER_X_sprite_updateAtCenter = 0x78, SPRITE_CENTER_Y_sprite_updateAtCenter = 0x78 };

/* Pin the object's sprite at (120, 120), then run its normal sprite update.
 * Returns what the sprite update leaves behind. */
SpriteUpdateResult update_sprite_at_center(BattleObject *object) {
    set_sprite_coordinates(SPRITE_CENTER_X_sprite_updateAtCenter, SPRITE_CENTER_Y_sprite_updateAtCenter, object);
    return sprite_update_frame((ObjectHeader *)object);
}

/* sprite_updateAtCenter(r5 = object) -> r2, r3 from the sprite update */
Next sprite_updateAtCenter(void) {
    SpriteUpdateResult update = update_sprite_at_center(G(BattleObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleModeStep_811E850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E850(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* Clears the scale mode of a sprite and makes it unscalable. Only the callee's
 * registers and flags are the result, so this just forwards the call.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_sprite_scale_mode_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E850((u8 *)sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scale_mode(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    clear_sprite_scale_mode_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_clearScaleModeStep_811E850(r5 = sprite) -> r2, r3 */
Next sprite_clearScaleModeStep_811E850(void) {
    clear_sprite_scale_mode_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── object_dispatchKind23Sprite65_811E858 ── */
SpriteUpdateResult init_object_sprite(u32 fallbackSprite, ObjectHeader *object);
SpriteUpdateResult step_sprite_at_fixed_position(ObjectHeader *object);
void clear_scale_mode_step(ObjectHeader *sprite);

/* State byte of the object: a byte offset into the handler table. */
enum {
    STATE_INIT_SPRITE_object_dispatchKind23Sprite65_811E858 = 0,
    STATE_SET_POSITION = 4,
    STATE_CLEAR_SCALE_object_dispatchKind23Sprite65_811E858 = 8
};

/* Per-frame update of kind 0x23 sprite object 0x65: run the handler for its current state
 * (init sprite, step and set position, or clear the sprite's scale mode).
 * The palette record and last sub-frame index are stored by the steps that place the sprite. */
void update_sprite65(S2008450 *object, u32 *palette_record, u32 *last_sub_frame) {
    u32 state = object->CurState;
    SpriteUpdateResult update;

    switch (state) {
    case STATE_INIT_SPRITE_object_dispatchKind23Sprite65_811E858:
        update = init_object_sprite(state, (ObjectHeader *)object);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case STATE_SET_POSITION:
        update = step_sprite_at_fixed_position((ObjectHeader *)object);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case STATE_CLEAR_SCALE_object_dispatchKind23Sprite65_811E858:
        clear_scale_mode_step((ObjectHeader *)object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

Next object_dispatchKind23Sprite65_811E858(void) {
    update_sprite65(G(S2008450, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_initObjectSprite ── */
enum {
    OBJECT_SPRITE_FLAGS = 0x23,          /* object flag byte of this sprite object */
    OBJECT_SPRITE_ID = 0x65,             /* sprite attached to the object */
    OBJECT_SPRITE_PALETTE_BANK = 0xF,    /* OAM palette bank of the sprite */
    OBJECT_SPRITE_SLOT_HALFWORD = 0x290, /* halfword stored in the object's sprite slot */
    OBJECT_STATE_INITIALIZED = 4         /* object state once the sprite is set up */
};

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult step_sprite_at_fixed_position(ObjectHeader *object);

/* Set up a new sprite object: attach its sprite, apply the default render state
 * (animation 0, no shadow, priority 0, palette 0), mark it initialized and place it
 * at its fixed screen position. Returns what the positioning step reports. */
SpriteUpdateResult init_object_sprite(u32 fallbackSprite, ObjectHeader *object) {
    object->Flags = OBJECT_SPRITE_FLAGS;
    /* sprite byte 3 is taken to be 0 for this entry of the sprite initializer */
    init_gui_sprite_initGuiSprite_8002770(OBJECT_SPRITE_ID, fallbackSprite, (uintptr_t)object, 0);

    set_sprite_animation_sprite_setAnimation(object, 0);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    set_sprite_no_shadow(object);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(OBJECT_SPRITE_PALETTE_BANK, object,
                                                                     (uintptr_t)object);
    slot_store_halfword_and_clear_field(OBJECT_SPRITE_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, object);
    set_sprite_palette(0, object);

    ((BattleObject *)object)->CurState = OBJECT_STATE_INITIALIZED;

    return step_sprite_at_fixed_position(object);
}

/* sprite_initObjectSprite: r1 r5 -> r2 r3 */
Next sprite_initObjectSprite(void) {
    SpriteUpdateResult update = init_object_sprite(R1, G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_stepSetPos22462 ── */
void apply_sprite_fade_bias(ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Screen position the sprite is placed at on every step. */
enum { FIXED_SPRITE_X = 0xE0, FIXED_SPRITE_Y = 0x3E };

/* One step of the sprite: apply the sound bias with sprite fade, pin the sprite
 * to its fixed screen position, then advance its animation.
 * Returns what the animation update produced. */
SpriteUpdateResult step_sprite_at_fixed_position(ObjectHeader *object) {
    apply_sprite_fade_bias(object);
    set_sprite_coordinates(FIXED_SPRITE_X, FIXED_SPRITE_Y, (BattleObject *)object);
    return sprite_update_frame(object);
}

/* sprite_stepSetPos22462(r5 = object) -> r2, r3 (as the sprite update leaves them), r5 unchanged */
Next sprite_stepSetPos22462(void) {
    SpriteUpdateResult update = step_sprite_at_fixed_position(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleModeStep_811E8D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E8D8(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* sprite_clearScaleModeStep_811E8D8: 0811E8D8-0811E8E0 THUMB, bn6f asm32.s:36043
 *
 * Clears the sprite's scale mode by delegating to sprite_clearScaleAndMakeUnscalable_80468E0.
 * The original does `push {lr}; bl ...; pop {pc}`. The pop returns to the caller's lr saved
 * at entry, while lr itself keeps the value the callee left. Registers and flags come from
 * the callee's wrapper call, so the adapter only passes r5 and returns to the saved address.
 */

/* offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_scale_mode_step_with_offset_or_mask(ObjectHeader *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E8D8((u8 *)sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_scale_mode_step(ObjectHeader *sprite) {
    u32 offset_or_mask = 0;
    clear_scale_mode_step_with_offset_or_mask(sprite, &offset_or_mask);
}

Next sprite_clearScaleModeStep_811E8D8(void) {
    clear_scale_mode_step_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sound_applyBiasWithSpriteFade ── */
u32 groundman_countdown_scaled_40(void);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    COUNTDOWN_UNITS_PER_FADE_STEP = 8 /* whole units of countdown (out of 40) sharing one table entry */
};

/* Pick the fade value for the time left in the Groundman minigame and apply it to
 * the current object's sprite. The countdown share is 16.16 fixed point, so only
 * its whole part selects the table entry, which is read as a 32-bit word. */
void apply_sprite_fade_bias(ObjectHeader *object) {
    u32 countdownShare = groundman_countdown_scaled_40();

    u32 fadeStep = (countdownShare >> 16) / COUNTDOWN_UNITS_PER_FADE_STEP;
    u32 fadeValue = byte_811E8FC[fadeStep];

    store_script_param(object, fadeValue);
}

/* sound_applyBiasWithSpriteFade: no arguments, no results. */
Next sound_applyBiasWithSpriteFade(void) {
    apply_sprite_fade_bias(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_initKind23Variant ── */
/* object_initKind23Variant: 0811E914-0811E938 THUMB, bn6f asm32.s:35672 */

/* the handlers of off_811E928 (typed functions, called directly) */
SpriteUpdateResult set_up_kind23_entity(BattleObject *object, u32 fallbackSprite);
SpriteUpdateResult place_countdown_marker(BattleObject *marker);
void sprite_forward_clear_scale(ObjectHeader *r5_arg);

/* Selectors of off_811E928 (a byte offset; the ROM words, in order: 0x0811e939, 0x0811e981, 0x0811e999). */
enum {
    RUN_OBJECT_INIT_KIND23_ENTITY = 0,
    RUN_GROUNDMAN_MINIGAME_PLACE_COUNTDOWN_MARKER_811E980 = 4,
    RUN_SPRITE_INIT_KIND23_CLEAR_SCALE_811E998 = 8,
};

/* Pick the handler for the object's variant byte and run it.
 * The table is indexed by the raw byte, not scaled by the entry size. */
void init_kind23_variant(BattleObject *object, u32 *last_param, u32 *last_address) {
    u32 variant = object->CurState;
    /* Variant handler table in ROM, indexed by the raw variant byte */
    switch (variant) {
    case RUN_OBJECT_INIT_KIND23_ENTITY:
        SpriteUpdateResult update_result = set_up_kind23_entity(object, variant);
        *last_address = update_result.last_sub_frame;
        *last_param = update_result.palette_record;
        break;
    case RUN_GROUNDMAN_MINIGAME_PLACE_COUNTDOWN_MARKER_811E980: {
        SpriteUpdateResult update = place_countdown_marker(object);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_INIT_KIND23_CLEAR_SCALE_811E998:
        sprite_forward_clear_scale((ObjectHeader *)object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x02001010) */
        break;
    }
}

/* Thin adapter. The handler call overwrites LR, so save the caller's return
 * address first and restore it before returning (the original's pop {pc}). */
Next object_initKind23Variant(void) {
    u32 return_addr = LR;
    init_kind23_variant(G(BattleObject, R5), &R2, &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_initKind23Entity ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult place_countdown_marker(BattleObject *marker);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

enum {
    KIND23_SPRITE_ID = 0x66,
    KIND23_SPRITE_BYTE3 = 0, /* byte 3 of the GUI sprite setup */
    KIND23_ANIMATION = 0,
    KIND23_PALETTE_BANK = 0xF,
    KIND23_SLOT_HALFWORD = 0x2A8,
    KIND23_SUB_RECORD_FIELD_A = 0,
    KIND23_SPRITE_PRIORITY = 0,
    KIND23_PALETTE = 0,
    KIND23_INITIAL_STATE = 4
};

/* Set up a kind-23 object: tag it, load its sprite animation and palette
 * state, then place its countdown marker. Returns what placing the marker
 * leaves behind. */
SpriteUpdateResult set_up_kind23_entity(BattleObject *object, u32 fallbackSprite) {
    ObjectHeader *header = (ObjectHeader *)object;

    header->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(KIND23_SPRITE_ID, fallbackSprite, (uintptr_t)object, KIND23_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, KIND23_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(KIND23_PALETTE_BANK, header, (uintptr_t)object);
    slot_store_halfword_and_clear_field(KIND23_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, KIND23_SUB_RECORD_FIELD_A);
    set_sprite_priority_sprite_setPriority_8002E14(KIND23_SPRITE_PRIORITY, header);
    set_sprite_palette(KIND23_PALETTE, header);
    object->CurState = KIND23_INITIAL_STATE;
    return place_countdown_marker(object);
}

/* The form other objects use to set up a kind-23 object, given its address as a
 * number; the marker results are not needed. */
void init_kind23_entity(BattleObject *entity, u32 a2) {
    set_up_kind23_entity(entity, a2);
}

/* object_initKind23Entity(r1 = fallback sprite, r5 = entity) -> r2 r3; keeps r5 */
Next object_initKind23Entity(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult update = set_up_kind23_entity(G(BattleObject, R5), R1);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_placeCountdownMarker_811E980 ── */
u32 groundman_countdown_scaled_40(void);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    COUNTDOWN_MARKER_X = 0xE0,      /* screen x of the marker */
    COUNTDOWN_MARKER_BASE_Y = 0x42, /* screen y when the scaled countdown is 0 */
};

/* Position the Groundman minigame's countdown marker and animate it.
 * The marker rises by the integer part (upper halfword) of the scaled countdown. */
SpriteUpdateResult place_countdown_marker(BattleObject *marker) {
    /* the scaled countdown is 16.16 fixed point */
    u32 rise = groundman_countdown_scaled_40() >> 16;

    set_sprite_coordinates(COUNTDOWN_MARKER_X, COUNTDOWN_MARKER_BASE_Y - rise, marker);
    return sprite_update_frame((ObjectHeader *)marker);
}

/* groundmanMinigame_placeCountdownMarker_811E980(r5 = marker object) -> r2, r3 (as left by the sprite update), r5 */
Next groundmanMinigame_placeCountdownMarker_811E980(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    SpriteUpdateResult update = place_countdown_marker(G(BattleObject, object));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_initKind23ClearScale_811E998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E998(u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* Forwards to the sprite scale-clear routine. Its results (r0-r7 and the flags)
 * are exactly what the callee leaves behind, so nothing is rewritten here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void sprite_forward_clear_scale_with_offset_or_mask(ObjectHeader *r5_arg, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E998((u8 *)r5_arg, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void sprite_forward_clear_scale(ObjectHeader *r5_arg) {
    u32 offset_or_mask = 0;
    sprite_forward_clear_scale_with_offset_or_mask(r5_arg, &offset_or_mask);
}

/* sprite_initKind23ClearScale_811E998(r5 = sprite, lr = return) -> whatever the callee leaves in r0-r7 and the flags */
Next sprite_initKind23ClearScale_811E998(void) {
    sprite_forward_clear_scale_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── object_dispatchKind23Sprite67_811E9A0 ── */
/* the handlers of off_811E9B4 (typed functions, called directly) */
SpriteUpdateResult init_type23_object(ObjectHeader *object, u32 object_address, u32 fallback_sprite);
SpriteUpdateResult update_digit_mask_at_fixed_pos(u32 initial_flag_value, ObjectHeader *object);
void clear_sprite_scale_step(ObjectHeader *sprite_r5);

/* Selectors of off_811E9B4 (a byte offset; the ROM words, in order: 0x0811e9c5, 0x0811ea0d, 0x0811ea21). */
enum {
    RUN_OBJECT_INIT_TYPE23 = 0,
    RUN_SPRITE_UPDATE_DIGIT_MASK_AT_FIXED_POS_811EA0C = 4,
    RUN_OBJECT_CLEAR_SPRITE_SCALE_STEP_811EA20 = 8,
};

/* The byte at +8 of the object selects an entry of the handler table.
 * The index is a raw byte offset (ldr r0, [r0, r1]), not a word index. */
void dispatch_object_kind23(S2008450 *object, u32 *last_param, u32 *last_address) {
    u32 index = object->CurState;
    switch (index) {
    case RUN_OBJECT_INIT_TYPE23: {
        SpriteUpdateResult update = init_type23_object((ObjectHeader *)object, (uintptr_t)object, index);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_SPRITE_UPDATE_DIGIT_MASK_AT_FIXED_POS_811EA0C: {
        SpriteUpdateResult update = update_digit_mask_at_fixed_pos(*last_address, (ObjectHeader *)object);
        *last_param = update.palette_record;
        *last_address = update.last_sub_frame;
        break;
    }
    case RUN_OBJECT_CLEAR_SPRITE_SCALE_STEP_811EA20:
        clear_sprite_scale_step((ObjectHeader *)object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x02001010) */
        break;
    }
}

/* object_dispatchKind23Sprite67_811E9A0 (0811E9A0): r5 = object.
 * The handler leaves its own results in r2 r3 r5 r10 r11. The original's
 * push {lr} / pop {pc} return to the caller, so the entry LR is saved
 * before the handler runs and restored for the return. */
Next object_dispatchKind23Sprite67_811E9A0(void) {
    u32 return_address = LR;
    dispatch_object_kind23(G(S2008450, R5), &R2, &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── object_initType23 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult update_digit_mask_at_fixed_pos(u32 initial_flag_value, ObjectHeader *object);

enum {
    TYPE23_GUI_SPRITE = 0x67, /* sprite attached to this object */
    TYPE23_PALETTE_BANK = 0xF,
    TYPE23_SLOT_HALFWORD = 0x250,
    TYPE23_INITIAL_STATE = 4
};

/* Set up a type-0x23 sprite object: header flags, sprite, animation, palette, shadow and priority,
 * then refresh its digit mask. */
SpriteUpdateResult init_type23_object(ObjectHeader *object, u32 object_address, u32 fallback_sprite) {
    u32 sprite_offset;

    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    init_gui_sprite_initGuiSprite_8002770(TYPE23_GUI_SPRITE, fallback_sprite, object_address, 0);
    set_sprite_animation_sprite_setAnimation(object, 0);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    set_sprite_no_shadow(object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(TYPE23_PALETTE_BANK, object, object_address);
    slot_store_halfword_and_clear_field(TYPE23_SLOT_HALFWORD, (S2008450 *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, object);
    sprite_offset = set_sprite_palette(0, object);
    ((BattleObject *)object)->CurState = TYPE23_INITIAL_STATE;

    /* the digit-mask update takes the address of the sprite block as its initial flag value */
    return update_digit_mask_at_fixed_pos(sprite_offset + object_address, object);
}

/* object_initType23(r1 r5 r10 lr) -> r2 r3 r5 */
Next object_initType23(void) {
    u32 saved_r5 = R5;
    SpriteUpdateResult update = init_type23_object(G(ObjectHeader, R5), R5, R1);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_updateDigitMaskAtFixedPos_811EA0C ── */
void store_digit_bitmask(u32 initial_flag_value, ObjectHeader *header);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Fixed screen position of the digit sprite. */
#define DIGIT_SPRITE_X 0xCE
#define DIGIT_SPRITE_Y 0x0C

/* Refresh the digit mask of the sprite object, pin it at its fixed screen
 * position and update the sprite. */
SpriteUpdateResult update_digit_mask_at_fixed_pos(u32 initial_flag_value, ObjectHeader *object) {
    store_digit_bitmask(initial_flag_value, object);
    set_sprite_coordinates(DIGIT_SPRITE_X, DIGIT_SPRITE_Y, (BattleObject *)object);
    return sprite_update_frame(object);
}

/* sprite_updateDigitMaskAtFixedPos_811EA0C(r5 = object) -> r2, r3 (as left by sprite_update), r5 unchanged */
Next sprite_updateDigitMaskAtFixedPos_811EA0C(void) {
    SpriteUpdateResult update = update_digit_mask_at_fixed_pos(R3, G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_clearSpriteScaleStep_811EA20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_object_clearSpriteScaleStep_811EA20(
    u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

/* object_clearSpriteScaleStep_811EA20: clears the scale of a sprite and makes it unscalable.
 * The wrapper leaves r0-r7 and the flags as the callee sets them, so nothing is returned here.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call. */
void clear_sprite_scale_step_with_offset_or_mask(ObjectHeader *sprite_r5, u32 *offset_or_mask) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_object_clearSpriteScaleStep_811EA20((u8 *)sprite_r5,
                                                                                        offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scale_step(ObjectHeader *sprite_r5) {
    u32 offset_or_mask = 0;
    clear_sprite_scale_step_with_offset_or_mask(sprite_r5, &offset_or_mask);
}

/* object_clearSpriteScaleStep_811EA20(r5 = sprite) -> r2, r3 */
Next object_clearSpriteScaleStep_811EA20(void) {
    clear_sprite_scale_step_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_storeDigitBitmask ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
CountSetEventFlagsResult count_set_event_flags_countSetEventFlags(u32 initial_value, ObjectHeader *passthrough_a,
                                                                  u32 passthrough_b);

enum {
    DECIMAL_BASE_sprite_storeDigitBitmask = 10,
    SHIFT_WIDTH_LIMIT = 32,      /* shifting by this much or more leaves nothing */
    ALL_DIGIT_BITS = 0x1FFFFFFF, /* every digit's bit set before any is cleared */
    SET_COUNT_TENS_TOP_BIT = 28, /* bit for digit 0; higher digits use lower bits */
    SET_COUNT_ONES_TOP_BIT = 23,
    TOTAL_COUNT_TENS_TOP_BIT = 13,
    TOTAL_COUNT_ONES_TOP_BIT = 8
};

/* Quotient and remainder of a division by ten, as the BIOS Div call returns them
 * (signed, truncating toward zero). */
typedef struct {
    s32 quotient;
    s32 remainder;
} DivMod10;

static DivMod10 div_mod_10(s32 value) {
    DivMod10 result;
    result.quotient = value / DECIMAL_BASE_sprite_storeDigitBitmask;
    result.remainder = value % DECIMAL_BASE_sprite_storeDigitBitmask;
    return result;
}

/* top_bit shifted right by the low byte of amount; shifts of the whole word or
 * more leave nothing. */
static u32 shifted_bit(u32 top_bit, s32 amount) {
    u32 shift = amount & 0xFF;
    if (shift >= SHIFT_WIDTH_LIMIT) {
        return 0;
    }
    return top_bit >> shift;
}

/* Clears from mask the bit for the tens digit of value and the bit for its ones digit. */
static u32 clear_digit_bits(u32 mask, s32 value, u32 tens_bit, u32 ones_bit) {
    DivMod10 split = div_mod_10(value);
    mask &= ~shifted_bit(tens_bit, split.quotient);
    mask &= ~shifted_bit(ones_bit, split.remainder);
    return mask;
}

/* Builds the digit bitmask from the number of set event flags and the size of the
 * flag list, and stores it in the object's sprite. */
void store_digit_bitmask(u32 initial_flag_value, ObjectHeader *header) {
    CountSetEventFlagsResult flags =
        count_set_event_flags_countSetEventFlags(initial_flag_value, header, ALL_DIGIT_BITS);
    u32 mask = ALL_DIGIT_BITS;
    mask = clear_digit_bits(mask, flags.count, 1u << SET_COUNT_TENS_TOP_BIT, 1u << SET_COUNT_ONES_TOP_BIT);
    mask = clear_digit_bits(mask, flags.second_count, 1u << TOTAL_COUNT_TENS_TOP_BIT, 1u << TOTAL_COUNT_ONES_TOP_BIT);
    store_script_param(flags.passthrough_a, mask);
}

Next sprite_storeDigitBitmask(void) {
    store_digit_bitmask(R3, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}
