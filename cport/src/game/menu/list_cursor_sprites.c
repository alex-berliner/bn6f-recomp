/*
 * menu/list_cursor_sprites.c
 * Cursor and icon sprites of the library, folder edit, sub chip, shop, chip select and link menus.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── stateDispatcher_3states_8116E10 ── */
/* the handlers of off_8116E24 (typed functions, called directly) */
SpriteUpdateResult battle_object_setup_and_update(S2008450 *obj);
SpriteUpdateResult update_object_by_kind(S2008450 *object);
void battleObject_stateMakeSpriteUnscalable(S2008450 *sprite_object);

/* Selectors of off_8116E24 (a byte offset; the ROM words, in order: 0x08116e31, 0x08116f35, 0x08116fd5). */
enum {
    RUN_BATTLE_OBJECT_INIT_8116E30 = 0,
    RUN_BATTLE_OBJECT_UPDATE_BY_KIND_8116F34 = 4,
    RUN_BATTLE_OBJECT_STATE_MAKE_SPRITE_UNSCALABLE_8116FD4 = 8,
};

/* Look up the handler for the object's state byte and call it.
 * last_update receives what the sprite update leaves. */
void dispatch_object_state_stateDispatcher_3states_8116E10(S2008450 *object, SpriteUpdateResult *last_update) {
    u32 state_index = object->CurState;
    switch (state_index) {
    case RUN_BATTLE_OBJECT_INIT_8116E30:
        *last_update = battle_object_setup_and_update(object);
        break;
    case RUN_BATTLE_OBJECT_UPDATE_BY_KIND_8116F34:
        *last_update = update_object_by_kind(object);
        break;
    case RUN_BATTLE_OBJECT_STATE_MAKE_SPRITE_UNSCALABLE_8116FD4:
        battleObject_stateMakeSpriteUnscalable(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2023b500) */
        break;
    }
}

/* stateDispatcher_3states_8116E10: calls the state handler for the object in r5,
 * then returns to the caller. The call overwrites LR, so the return address is
 * saved first and restored before returning. */
Next stateDispatcher_3states_8116E10(void) {
    u32 return_address = LR;
    SpriteUpdateResult update = {.palette_record = R2, .last_sub_frame = R3};
    dispatch_object_state_stateDispatcher_3states_8116E10(G(S2008450, R5), &update);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_objectInit_8116E30 ── */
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
SpriteUpdateResult update_object_by_kind(S2008450 *object);

enum {
    INIT_FLAGS_PARAM_CLEAR = 0x23,                    /* object flags when Param1 is zero */
    INIT_FLAGS_PARAM_SET = 0xA3,                      /* object flags when Param1 is non-zero */
    GUI_SPRITE_ID_battle_objectInit_8116E30 = 6,      /* guiSpritePtrs entry used by this object */
    GUI_SPRITE_BYTE3_battle_objectInit_8116E30 = 0x80 /* value for byte 3 of the new GUI sprite */
};

/* Initialize a battle object: set its flags from Param1, set up its GUI sprite with the team's
 * sprite data, apply the per-team and per-variant sprite settings, mark the object ready,
 * then run its per-kind update. */
SpriteUpdateResult battle_object_setup_and_update(S2008450 *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    u8 variant = obj->Param1;

    obj->Flags = variant != 0 ? INIT_FLAGS_PARAM_SET : INIT_FLAGS_PARAM_CLEAR;

    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID_battle_objectInit_8116E30, off_8116F0C[obj->Param2],
                                          (uintptr_t)obj, GUI_SPRITE_BYTE3_battle_objectInit_8116E30);

    set_sprite_animation_sprite_setAnimation(header, byte_8116F18[variant]);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(byte_8116F1D[variant], header);

    /* Each of the following tables is chosen by team and indexed by variant. */
    u8 team = obj->Param2;
    set_sprite_priority_sprite_setPriority_8002E14(team_sprite_priorities[team][variant], header);

    slot_store_halfword_and_clear_field(team_slot_values[team][variant], obj);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(team_palette_banks[team][variant], header,
                                                                     (uintptr_t)obj);

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, team_sub_record_values[team][variant]);

    obj->CurState = CUR_STATE_UPDATE;
    return update_object_by_kind(obj);
}

/* ---- Thin adapter ---- */

/* battle_objectInit_8116E30(r5 = battle object) */
Next battle_objectInit_8116E30(void) {
    SpriteUpdateResult update = battle_object_setup_and_update(G(S2008450, R5));
    R2 = update.palette_record, R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateByKind_8116F34 ── */
/* the handlers of jt_8116F4C (typed functions, called directly) */
BattleObject *refresh_sprite_anim(BattleObject *object);
u32 update_object_with_field_c(S2008450 *object);
u32 update_sprite_visibility(S2008450 *sprite);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* battle_objectUpdateByKind_8116F34: 08116F34-08116F60 THUMB, bn6f asm32.s:18741
 *
 * Runs the update routine for this object's kind (the byte at +4 indexes a
 * six-entry table of code addresses), then runs the generic sprite update on
 * the object. Results (r2, r3, r5) are those left by sprite_update; r10 and
 * r11 are untouched.
 *
 *   inputs:  r5 (object pointer), lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: -
 */

/* Selectors of jt_8116F4C (an index; the ROM words, in order: 0x08116f61, 0x08116f8d, 0x08116f9d, 0x08116f61, 0x08116f8d). */
enum {
    RUN_OBJECT_REFRESH_SPRITE_ANIM = 0,
    RUN_BATTLE_OBJECT_UPDATE_WITH_FIELD_C_8116F8C = 1,
    RUN_SPRITE_RAND_VISIBILITY_UPDATE = 2,
    RUN_OBJECT_REFRESH_SPRITE_ANIM_AT_3 = 3,
    RUN_BATTLE_OBJECT_UPDATE_WITH_FIELD_C_8116F8C_AT_4 = 4,
};

/* Update the object as its kind says, then its sprite. Returns what the sprite update leaves. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
SpriteUpdateResult update_object_by_kind(S2008450 *object) {
    u32 kind = object->Param1; /* byte at +4 selects the routine */

    switch (kind) {
    case RUN_OBJECT_REFRESH_SPRITE_ANIM:
    case RUN_OBJECT_REFRESH_SPRITE_ANIM_AT_3:
        refresh_sprite_anim((BattleObject *)object);
        break;
    case RUN_BATTLE_OBJECT_UPDATE_WITH_FIELD_C_8116F8C:
    case RUN_BATTLE_OBJECT_UPDATE_WITH_FIELD_C_8116F8C_AT_4:
        update_object_with_field_c(object);
        break;
    case RUN_SPRITE_RAND_VISIBILITY_UPDATE:
        update_sprite_visibility(object);
        break;
    default: /* out of domain: index 5 or more would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }
    return sprite_update_frame((ObjectHeader *)object);
}

Next battle_objectUpdateByKind_8116F34(void) {
    SpriteUpdateResult update = update_object_by_kind(G(S2008450, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_refreshSpriteAnim ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_palette_unless_fields_equal(ObjectHeader *sprite);

/* Object mode that skips the palette update. */
enum { SKIP_PALETTE_MODE = 3 };

/* object_refreshSpriteAnim (0x08116F60): refresh the sprite animation state of an
 * object. The animation index is 1 when the object's halfword Element is zero, else 0.
 * The animation data is reloaded and the shadow is cleared. The palette is applied
 * unless the object's mode (Param1) is SKIP_PALETTE_MODE or its Param2 byte is
 * nonzero. Returns the object, which is the only value the caller relies on. */
BattleObject *refresh_sprite_anim(BattleObject *object) {
    u8 anim_index = (object->Element == 0) ? 1 : 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, anim_index);

    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    /* Skip the palette update for mode-3 objects and for objects whose Param2 is set. */
    if (object->Param1 == SKIP_PALETTE_MODE) {
        return object;
    }
    if (object->Param2 != 0) {
        return object;
    }

    set_palette_unless_fields_equal((ObjectHeader *)object);
    return object;
}

/* Thin adapter: r5 = object in, r5 = object out. */
Next object_refreshSpriteAnim(void) {
    R5 = (u32)refresh_sprite_anim(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateWithFieldC_8116F8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_palette_unless_fields_equal(ObjectHeader *sprite);
/* generated wrapper: sprite_setPaletteUnlessFieldsEqual_81170AC calls its typed function set_palette_unless_fields_equal directly (C values, no guest registers) */
static inline void call_sprite_setPaletteUnlessFieldsEqual_81170AC_battle_objectUpdateWithFieldC_8116F8C(
    ObjectHeader *sprite) {
    set_palette_unless_fields_equal(sprite);
}

void draw_sprite_random_mask(u32 first_seed, ObjectHeader *object);
/* generated wrapper: sprite_setRandomMask_81170C0 calls its typed function draw_sprite_random_mask directly (C values, no guest registers) */
static inline u32 call_sprite_setRandomMask_81170C0(u32 first_seed, ObjectHeader *object) {
    draw_sprite_random_mask(first_seed, object);
    return (u32)(uintptr_t)object;
}

/* Refresh the object's sprite palette, then apply a random visibility mask
 * seeded from the object's halfword at 0x0C. Returns the object's address. */
u32 update_object_with_field_c(S2008450 *object) {
    call_sprite_setPaletteUnlessFieldsEqual_81170AC_battle_objectUpdateWithFieldC_8116F8C((ObjectHeader *)object);
    u16 first_seed = object->ItemCount;
    return call_sprite_setRandomMask_81170C0(first_seed, (ObjectHeader *)object);
}

/* battle_objectUpdateWithFieldC_8116F8C(r5 = object) -> r5 */
Next battle_objectUpdateWithFieldC_8116F8C(void) {
    R5 = update_object_with_field_c(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_randVisibilityUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_palette_unless_fields_equal(ObjectHeader *sprite);
/* generated wrapper: sprite_setPaletteUnlessFieldsEqual_81170AC calls its typed function set_palette_unless_fields_equal directly (C values, no guest registers) */
static inline void call_sprite_setPaletteUnlessFieldsEqual_81170AC_sprite_randVisibilityUpdate(ObjectHeader *sprite) {
    set_palette_unless_fields_equal(sprite);
}

void draw_sprite_random_mask(u32 first_seed, ObjectHeader *object);
/* generated wrapper: sprite_setRandomMask_81170C0 calls its typed function draw_sprite_random_mask directly (C values, no guest registers) */
static inline S2008450 *call_sub_81170C0(u32 first_seed, S2008450 *object) {
    draw_sprite_random_mask(first_seed, (ObjectHeader *)object);
    return object;
}

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_getCoordinates(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (u32)result.x;
}

enum {
    SPRITE_FLAGS_SHOWN = 0xA3,     /* flags byte while the sprite has a chip index */
    CLIPPING_SUBMENU_FIRST = 0x18, /* the two submenus that cut the sprite off at the left */
    CLIPPING_SUBMENU_SECOND = 8,
    LEFT_CLIP_X = 0x38 /* in those submenus, sprites left of this x are not shown */
};

/* sprite_randVisibilityUpdate: 08116F9C-08116FD4 THUMB, bn6f asm32.s:18808
 * Shows the sprite while its chip index is nonzero, else leaves it only active.
 * Then updates its palette and random visibility mask. In the two clipping
 * submenus, a sprite left of the clip position is also left only active.
 * Returns the sprite. */
u32 update_sprite_visibility(S2008450 *sprite) {
    u16 chip_index = sprite->ChipIndex;
    sprite->Flags = chip_index != 0 ? SPRITE_FLAGS_SHOWN : OBJECT_FLAG_ACTIVE;

    call_sprite_setPaletteUnlessFieldsEqual_81170AC_sprite_randVisibilityUpdate((ObjectHeader *)sprite);

    chip_index = sprite->ChipIndex;
    sprite = call_sub_81170C0(chip_index, sprite);

    u8 submenu = sSubmenu.idx_00;
    if (submenu == CLIPPING_SUBMENU_FIRST || submenu == CLIPPING_SUBMENU_SECOND) {
        s32 x = call_sprite_getCoordinates((BattleObject *)sprite);
        if (x < LEFT_CLIP_X) {
            sprite->Flags = OBJECT_FLAG_ACTIVE;
        }
    }
    return (uintptr_t)sprite;
}

/* sprite_randVisibilityUpdate(r5 = sprite) -> r5 */
Next sprite_randVisibilityUpdate(void) {
    R5 = update_sprite_visibility(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stateMakeSpriteUnscalable_8116FD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void
call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_stateMakeSpriteUnscalable_8116FD4(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Tail-call wrapper: makes the sprite unscalable. The leaf routine takes the
 * sprite object in r5 and leaves its results in the guest registers, which
 * the wrapper call preserves.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void battleObject_stateMakeSpriteUnscalable_with_offset_or_mask(S2008450 *sprite_object, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_stateMakeSpriteUnscalable_8116FD4(
        sprite_object, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void battleObject_stateMakeSpriteUnscalable(S2008450 *sprite_object) {
    u32 offset_or_mask = 0;
    battleObject_stateMakeSpriteUnscalable_with_offset_or_mask(sprite_object, &offset_or_mask);
}

/* battleObject_stateMakeSpriteUnscalable_8116FD4(r5 = sprite object, lr = return address).
 * The original saves lr, calls the leaf, then pops the saved lr into pc, so it
 * returns to the caller. The saved return address is taken before the call.
 * Caveat: LR is set back to the caller's address for the return, so the LR output
 * is not the leftover bl return address (0x08116FDB) that the original leaves. */
Next battleObject_stateMakeSpriteUnscalable_8116FD4(void) {
    u32 caller_return = LR;
    battleObject_stateMakeSpriteUnscalable_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = caller_return;
    RETURN_TO_CALLER();
}

/* ── sprite_positionSubmenuEntries_8116FDC ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Entry of the 0x58-byte struct array at eStructArr2008450; layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 pad_01[11];
    u16 HuddleCounter; /* picks how far a huddling side entry sits from the anchor */
    u16 unk_0E;        /* a side entry huddles while this is zero */
} SubmenuEntry;

enum {
    SUBMENU_ENTRY_COUNT = 3,   /* the selected entry and its two neighbours */
    OFFSET_WORDS_PER_SLOT = 2, /* byte_8117060 holds one {dx, dy} pair per slot */
    OFFSET_WORD_X = 0,
    OFFSET_WORD_Y = 1,
    HUDDLE_FAR_STEPS = 10, /* counter value at which a huddling entry moves closer */
    HUDDLE_EARLY_OFFSET_X = -7,
    HUDDLE_LATE_OFFSET_X = -3,
    ANCHOR_ON_SCREEN_LIMIT_X = 0x38,
    SUBMENU_WITH_ENTRY_SPRITES_MAIN = 0x18, /* submenu id that shows these sprites */
    SUBMENU_WITH_ENTRY_SPRITES_ALT = 8,     /* the other submenu id that shows them */
    ENTRY_FLAG_OFF_SCREEN = 0x2
};

/* Move the three sprites belonging to the submenu entries starting at pool
 * index firstIndex, and set or clear each entry's "off screen" flag.
 *
 * The selected entry (firstIndex itself) is drawn at the anchor (baseX,
 * baseY).  Its two neighbours use their slot's offset from byte_8117060, but
 * while their unk_0E is zero their x offset is replaced: 7 pixels left of the
 * anchor while their counter is below 10, 3 pixels left after that.  The flag
 * stays set unless the anchor is on screen and the submenu id in sSubmenu is
 * one of the two that show these sprites.
 *
 * Returns the sprite block of the last entry positioned, or spriteBlock if
 * none of the three is registered. */
u32 layoutSubmenuEntrySprites(u32 baseX, u32 baseY, u32 firstIndex, u32 spriteBlock) {
    u32 endIndex = firstIndex + SUBMENU_ENTRY_COUNT;
    u32 slot = 0;

    for (u32 index = firstIndex; (s32)index < (s32)endIndex; index++, slot++) {
        StructEntryLookup lookup = lookup_struct_entry(index);
        if (lookup.flagByte == 0) {
            continue; /* nothing registered at this index */
        }

        SubmenuEntry *entry = (SubmenuEntry *)lookup.address;

        u32 xOffset;
        if (index != firstIndex && entry->unk_0E == 0) {
            /* Side entries huddle by the selected one while it counts up. */
            xOffset = (entry->HuddleCounter < HUDDLE_FAR_STEPS) ? HUDDLE_EARLY_OFFSET_X : HUDDLE_LATE_OFFSET_X;
        } else {
            xOffset = byte_8117060[slot * OFFSET_WORDS_PER_SLOT + OFFSET_WORD_X];
        }
        u32 yOffset = byte_8117060[slot * OFFSET_WORDS_PER_SLOT + OFFSET_WORD_Y];

        spriteBlock = set_sprite_coordinates(baseX + xOffset, baseY + yOffset, lookup.address).block;

        if ((s32)baseX < ANCHOR_ON_SCREEN_LIMIT_X &&
            (sSubmenu.idx_00 == SUBMENU_WITH_ENTRY_SPRITES_MAIN || sSubmenu.idx_00 == SUBMENU_WITH_ENTRY_SPRITES_ALT)) {
            entry->Flags &= ~ENTRY_FLAG_OFF_SCREEN;
        } else {
            entry->Flags |= ENTRY_FLAG_OFF_SCREEN;
        }
    }
    return spriteBlock;
}

/* Lay out the submenu entry sprites; carried is handed back unchanged. */
u32 moveSubmenuEntrySprites(u32 baseX, u32 baseY, u32 firstIndex, u32 carried) {
    layoutSubmenuEntrySprites(baseX, baseY, firstIndex, 0);
    return carried;
}

Next sprite_positionSubmenuEntries_8116FDC(void) {
    layoutSubmenuEntrySprites(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sprite_setStructHalfwordPairOnThree_8117084 ── */
/* Entry of the 0x58-byte struct array at eStructArr2008450; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 unk_0C;
    u16 unk_0E;
} Struct2008450Entry;

enum { ENTRIES_TO_FILL = 3 };

StructEntryLookup lookup_struct_entry(u32 index);

/* For each struct index in [first, first + 3), stop if the lookup fails,
 * otherwise write value_a and value_b as halfwords into the struct's pair.
 * last_offset receives the array byte offset of the last entry looked up. */
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset) {
    u32 end = first + ENTRIES_TO_FILL;
    u32 index = first;

    do {
        StructEntryLookup found = lookup_struct_entry(index);
        Struct2008450Entry *entry;

        *last_offset = found.offset;
        if (found.flagByte == 0) {
            return (SetHalfwordsResult){found.flagByte, 0, 0};
        }

        entry = (Struct2008450Entry *)found.address;
        entry->unk_0C = value_a;
        entry->unk_0E = value_b;

        index++;
    } while ((s32)index < (s32)end);

    return (SetHalfwordsResult){value_b, index, end};
}

SetHalfwordsResult set_halfwords_on_three(u32 value_a, u32 value_b, u32 first) {
    u32 last_offset;

    return fill_halfword_pairs(value_a, value_b, first, &last_offset);
}

/* sprite_setStructHalfwordPairOnThree_8117084(r0 = value_a, r1 = value_b, r2 = first index)
 * -> r2 = array byte offset of the last entry looked up */
Next sprite_setStructHalfwordPairOnThree_8117084(void) {
    u32 last_offset;
    fill_halfword_pairs(R0, R1, R2, &last_offset);
    R2 = last_offset;
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteUnlessFieldsEqual_81170AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteUnlessFieldsEqual_81170AC(u32 palette,
                                                                                     ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* Set the sprite's palette from two of the object's halfwords (0x0C and 0x0E):
 * palette 0 when they are equal, palette 1 when they differ. */
void set_palette_unless_fields_equal(ObjectHeader *sprite) {
    /* The two compared halfwords sit past the object header. */
    const S2008450 *object = (const S2008450 *)sprite;
    u32 palette = 1;

    if (object->ItemCount == object->ChipIndex) {
        palette = 0;
    }

    call_sprite_setPalette_sprite_setPaletteUnlessFieldsEqual_81170AC(palette, sprite);
}

/* sprite_setPaletteUnlessFieldsEqual_81170AC: no register outputs. */
Next sprite_setPaletteUnlessFieldsEqual_81170AC(void) {
    set_palette_unless_fields_equal(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setRandomMask_81170C0 ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

/* sprite_setRandomMask_81170C0:
 *   inputs:  r0 r5 lr
 *   outputs: r5
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *
 * Splits a number into its hundreds, tens and ones digits (BIOS divide), uses
 * each digit to punch a hole out of a default bitmask, and stores the mask in
 * field 0x2c of the object's sprite. */

enum { HUNDRED = 100, TEN = 10, REGISTER_BITS = 32 };

#define DEFAULT_SPRITE_MASK     0x7FFFFE00u
#define MASK_BIT_HUNDREDS_DIGIT 0x80000000u
#define MASK_BIT_TENS_DIGIT     0x10000000u
#define MASK_BIT_ONES_DIGIT     0x00040000u

/* ARM register-shift LSR: the shift amount is the low byte; a count of the
 * register width or more yields zero. */
static u32 lsr_byte(u32 value, u32 amount) {
    u32 shift = amount & 0xFF;
    return (shift >= REGISTER_BITS) ? 0 : (value >> shift);
}

/* Punch the digit holes out of DEFAULT_SPRITE_MASK. The tens digit's hole is
 * skipped only when both the hundreds and the tens digits are zero. */
static u32 build_sprite_mask(u32 hundreds_digit, u32 tens_digit, u32 ones_digit) {
    u32 mask = DEFAULT_SPRITE_MASK;
    mask &= ~lsr_byte(MASK_BIT_HUNDREDS_DIGIT, hundreds_digit);
    if (hundreds_digit != 0 || tens_digit != 0) {
        mask &= ~lsr_byte(MASK_BIT_TENS_DIGIT, tens_digit);
    }
    mask &= ~lsr_byte(MASK_BIT_ONES_DIGIT, ones_digit);
    return mask;
}

void draw_sprite_random_mask(u32 first_seed, ObjectHeader *object) {
    BiosDivision by_hundred = bios_divide(first_seed, HUNDRED);
    BiosDivision by_ten = bios_divide(by_hundred.remainder, TEN);
    u32 mask = build_sprite_mask(by_hundred.quotient, by_ten.quotient, by_ten.remainder);

    store_script_param(object, mask);
}

Next sprite_setRandomMask_81170C0(void) {
    draw_sprite_random_mask(R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchBeastOutAction_8117110 ── */
/* battleObject_dispatchBeastOutAction_8117110 (0x08117110)
 * Runs the beast-out step selected by the object's state byte: set up the
 * Beast Out sprite, update its animation, or clear its sprite scaling. */

/* The state byte is the byte offset of the step's handler in the game's table. */
enum { BEAST_OUT_STATE_INIT = 0, BEAST_OUT_STATE_ANIMATE = 4, BEAST_OUT_STATE_CLEAR_SCALE = 8 };

SpriteUpdateResult init_beast_out_sprite_battleObject_initBeastOut_8117130(S2008450 *sprite);
SpriteUpdateResult set_beast_out_anim(BattleObject *obj);
void clear_sprite_scaling_with_offset_or_mask(S2008450 *object, u32 *offset_or_mask);

/* The two sprite steps report the palette record and the last sub-frame read;
 * clearing the scaling reports nothing, so both outputs are then left as that
 * step leaves them. */
void dispatch_beast_out_action(S2008450 *object, u32 *palette_record, u32 *last_sub_frame) {
    SpriteUpdateResult anim;

    switch (object->CurState) {
    case BEAST_OUT_STATE_INIT:
        anim = init_beast_out_sprite_battleObject_initBeastOut_8117130(object);
        *palette_record = anim.palette_record;
        *last_sub_frame = anim.last_sub_frame;
        break;
    case BEAST_OUT_STATE_ANIMATE:
        anim = set_beast_out_anim((BattleObject *)object);
        *palette_record = anim.palette_record;
        *last_sub_frame = anim.last_sub_frame;
        break;
    case BEAST_OUT_STATE_CLEAR_SCALE:
        clear_sprite_scaling_with_offset_or_mask(object, last_sub_frame);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

Next battleObject_dispatchBeastOutAction_8117110(void) {
    u32 object = R5;
    dispatch_beast_out_action(G(S2008450, object), &R2, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOut_8117130 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline u32 call_initGuiSprite_8002770_battleObject_initBeastOut_8117130(u32 spriteId, u32 fallbackSprite,
                                                                               u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initBeastOut_8117130(u32 animationIndex,
                                                                              ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_battleObject_initBeastOut_8117130(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initBeastOut_8117130(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initBeastOut_8117130(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_battleObject_initBeastOut_8117130(u32 priority,
                                                                                     ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastOut_8117130(u32 value,
                                                                                                      S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastOut_8117130(u32 bank,
                                                                                                ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastOut_8117130(u32 value,
                                                                                            ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

SpriteUpdateResult set_beast_out_anim(BattleObject *obj);

enum {
    PARAM3_ALTERNATE_FLAGS_BIT = 2,   /* bit of Param3 that selects the fuller flag set */
    BEAST_OUT_ALTERNATE_FLAGS = 0x23, /* object flags used when that bit is set */
    BEAST_OUT_GUI_SPRITE_ID = 0xB,
    BEAST_OUT_SPRITE_PRIORITY = 2,
    FIRST_HIGH_VARIANT = 2, /* variants from here on use the other palette bank */
    LOW_VARIANT_PALETTE_BANK = 0xA,
    HIGH_VARIANT_PALETTE_BANK = 4,
    BEAST_OUT_SUB_RECORD_FIELD_A = 3
};

/* Initialize the Beast Out sprite: set its flags, load the GUI sprite, configure
 * animation, palette, priority and slot linkage, then start the beast-out
 * animation and return the result of that sprite update. */
SpriteUpdateResult init_beast_out_sprite_battleObject_initBeastOut_8117130(S2008450 *sprite) {
    u32 flags = (sprite->Param3 & PARAM3_ALTERNATE_FLAGS_BIT) ? BEAST_OUT_ALTERNATE_FLAGS : 1;
    sprite->Flags = flags;

    /* Sprite data chosen by the second parameter. */
    u32 spriteData = off_81171AC[sprite->Param2];
    call_initGuiSprite_8002770_battleObject_initBeastOut_8117130(BEAST_OUT_GUI_SPRITE_ID, spriteData,
                                                                 (uintptr_t)sprite);

    /* Set up animation data and turn the shadow off. */
    call_sprite_setAnimation_battleObject_initBeastOut_8117130(sprite->Param1, (ObjectHeader *)sprite);
    call_sprite_loadAnimationData_battleObject_initBeastOut_8117130((ObjectHeader *)sprite);
    call_sprite_noShadow_battleObject_initBeastOut_8117130((ObjectHeader *)sprite);

    /* Configure palette and render priority. */
    call_sprite_setPalette_battleObject_initBeastOut_8117130(0, (ObjectHeader *)sprite);
    call_sprite_setPriority_8002E14_battleObject_initBeastOut_8117130(BEAST_OUT_SPRITE_PRIORITY,
                                                                      (ObjectHeader *)sprite);

    /* Link to the slot-list entry chosen by the variant table. */
    u32 slotValue = off_8117198[sprite->Param1];
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastOut_8117130(slotValue, sprite);

    u32 bank = (sprite->Param1 < FIRST_HIGH_VARIANT) ? LOW_VARIANT_PALETTE_BANK : HIGH_VARIANT_PALETTE_BANK;
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastOut_8117130(bank, (ObjectHeader *)sprite);
    call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastOut_8117130(BEAST_OUT_SUB_RECORD_FIELD_A,
                                                                             (ObjectHeader *)sprite);

    /* Initialization done: move on to the update state. */
    sprite->CurState = CUR_STATE_UPDATE;

    return set_beast_out_anim((BattleObject *)sprite);
}

Next battleObject_initBeastOut_8117130(void) {
    u32 object = R5;
    SpriteUpdateResult anim = init_beast_out_sprite_battleObject_initBeastOut_8117130(G(S2008450, object));
    R2 = anim.palette_record;
    R3 = anim.last_sub_frame;
    R5 = object; /* the callees' register code can move it; the caller's object stays */
    RETURN_TO_CALLER();
}

/* ── battleObject_setBeastOutAnim ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    PARAM3_BEAST_OUT_ALT = 1 << 1,    /* Param3 bit that selects the alternate value */
    BEAST_OUT_ALT_OBJECT_FLAGS = 0x23 /* header flags stored when that bit is set */
};

/* Sets the object's header flags for Beast Out according to its third parameter,
 * then updates its sprite. */
SpriteUpdateResult set_beast_out_anim(BattleObject *obj) {
    u8 object_flags = (obj->Param3 & PARAM3_BEAST_OUT_ALT) ? BEAST_OUT_ALT_OBJECT_FLAGS : OBJECT_FLAG_ACTIVE;
    obj->Flags = object_flags;
    return sprite_update_frame((ObjectHeader *)obj);
}

/* battleObject_setBeastOutAnim(r5 = object) -> r2, r3 */
Next battleObject_setBeastOutAnim(void) {
    SpriteUpdateResult sprite = set_beast_out_anim(G(BattleObject, R5));
    R2 = sprite.palette_record;
    R3 = sprite.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutClearSpriteScale_81171CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_81171CC(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Reset the sprite's scale counter and make it unscalable again.
 * r5 is the object that owns the sprite.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void clear_sprite_scaling_with_offset_or_mask(S2008450 *object, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_81171CC(object, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scaling(S2008450 *object) {
    u32 offset_or_mask = 0;
    clear_sprite_scaling_with_offset_or_mask(object, &offset_or_mask);
}

/* battleObject_beastOutClearSpriteScale_81171CC(r5 = object); r2, r3 and r5 are left as the sprite routine sets them */
Next battleObject_beastOutClearSpriteScale_81171CC(void) {
    clear_sprite_scaling_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *entry_addr;
    bool z;
} call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4
call_getStructFrom2008450_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4){
        result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(
    u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* If the entry at `index` of the 0x2008450 struct array is active, move that
 * object's sprite to (x, y). sprite_setCoordinates takes the object's entry address.
 * Returns the caller's value, which the original restores before returning. */
u32 set_entry_sprite_coords_if_active(u32 x, u32 y, u32 index, u32 caller_value) {
    call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 entry =
        call_getStructFrom2008450_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(index);

    /* Z set means the entry is not active; entry_addr is the entry's address */
    if (!entry.z) {
        call_sprite_setCoordinates_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(x, y, entry.entry_addr);
    }

    return caller_value;
}

/* battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(r0 = x, r1 = y, r2 = entry index) */
Next battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(void) {
    R5 = set_entry_sprite_coords_if_active(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setFlags6Bit_81171F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_setBattleObjectFlags6Bit_object *address;
    u32 offset;
    bool z;
} call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){G(Rec_setBattleObjectFlags6Bit_object, result.address), result.offset,
                                              result.flagByte == 0};
}

/* battleObject_setFlags6Bit_81171F4: 081171F4-08117218 THUMB, bn6f asm32.s:19173
 *
 * Looks up the battle object for objectKey. If it exists, sets bit 1 of its
 * flags byte (offset 6) when setBit is 0, or clears it when setBit is nonzero.
 * Returns the new flags byte if an object was found, else the lookup's r2
 * unchanged (the original leaves r2 alone on that path). */
u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey) {
    call_getStructFrom2008450_result found = call_getStructFrom2008450(objectKey);
    if (found.z) {
        return found.offset;
    }

    Rec_setBattleObjectFlags6Bit_object *object = found.address;
    u32 flags = object->unk_06;
    const u32 flagBit = 2;
    if (setBit != 0) {
        flags &= ~flagBit;
    } else {
        flags |= flagBit;
    }
    object->unk_06 = flags;
    return flags;
}

/* battleObject_setFlags6Bit_81171F4(r0 = setBit, r1 = objectKey) -> r2 */
Next battleObject_setFlags6Bit_81171F4(void) {
    R2 = setBattleObjectFlags6Bit(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_scaleStateStep ── */
/*
 * object_scaleStateStep: Tail-calling state dispatcher that selects one of three Thumb handlers via the
 * object's r5+8 state byte and the table at off_81175E4, including the sprite-scale-clear routine as state 2.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (081175D0-081175F0 THUMB, bn6f asm32.s:20161). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_scaleStateStep_typed) */
static Next L_object_scaleStateStep(void) {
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
L_081175D0:;
    /* 081175D0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081175D2: ldr r0, off_81175E0 // =off_81175E4 */
    r0 = A_off_81175E4;
    /* 081175D4: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 081175D6: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 081175D8: mov lr, pc */
    lr = 0x81175DC;
    /* 081175DA: bx r0 */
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
        if (__builtin_expect(cpu.ret != (u32)0x81175DC, 0)) {
            RET_MISMATCH(0x81175DC);
        }
    }
    /* 081175DC: pop {pc} */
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
static u32 object_scaleStateStep_typed(u32 a2, u32 a3, u32 a4, u32 object_work_area, u32 a6, u32 a7, u32 a8, u32 a9,
                                       u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = object_work_area;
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
    run(L_object_scaleStateStep);
    LR = return_address;
    return R0;
}

/*
 * object_scaleStateStep(r2 = a2, r3 = a3, r4 = a4, r5 = object_work_area, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_scaleStateStep(void) {
    R0 = object_scaleStateStep_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sprite_initGuiObjectState_81175F0 ── */
/*
 * sprite_initGuiObjectState_81175F0: Proposed name: battleObject_setupSpriteAndCoords_81175F0. Sets up a battle object's GUI sprite,
 * animation, palette, priority and screen position, then advances its state byte to 4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (081175F0-08117680 THUMB, bn6f asm32.s:20181). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_81175F0_typed) */
static Next L_sprite_initGuiObjectState_81175F0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_081175F0:;
    /* 081175F0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081175F2: mov r0, #0x23 */
    r0 = 0x23;
    /* 081175F4: strb r0, [r5] */
    ST8(r5, r0);
    /* 081175F6: mov r0, #0xd */
    r0 = 0xD;
    /* 081175F8: ldr r1, off_8117638 // =byte_2016A04 */
    r1 = A_byte_2016A04;
    /* 081175FA: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x81175FE | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x81175FE);
        SYNC_CHECK(0x81175FE, R5);
        lr = LR;
        RET_ASSERT(0x81175FE);
    }
    /* 081175FE: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 08117600: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x8117604 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x8117604);
        SYNC_CHECK(0x8117604, R1, R5);
        lr = LR;
        RET_ASSERT(0x8117604);
    }
    /* 08117604: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x8117608 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x8117608);
        SYNC_CHECK(0x8117608, R5);
        lr = LR;
        RET_ASSERT(0x8117608);
    }
    /* 08117608: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811760C | 1u;
        CALL_LEAF(sprite_noShadow, 0x811760C);
        SYNC_CHECK(0x811760C, R5);
        lr = LR;
        RET_ASSERT(0x811760C);
    }
    /* 0811760C: mov r0, #0 */
    r0 = 0;
    /* 0811760E: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x8117612 | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x8117612);
        SYNC_CHECK(0x8117612, R5);
        lr = LR;
        RET_ASSERT(0x8117612);
    }
    /* 08117612: ldrb r0, [r5,#3] */
    r0 = LD8(r5 + 3);
    /* 08117614: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 08117616: ldr r1, off_811763C // =byte_8117640 */
    r1 = A_byte_8117640;
    /* 08117618: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0811761A: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811761E | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811761E);
        SYNC_CHECK(0x811761E, R1, R5);
        lr = LR;
        RET_ASSERT(0x811761E);
    }
    /* 0811761E: mov r0, #2 */
    r0 = 2;
    /* 08117620: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x8117624 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x8117624);
        SYNC_CHECK(0x8117624, R5);
        lr = LR;
        RET_ASSERT(0x8117624);
    }
    /* 08117624: ldrb r0, [r5,#5] */
    r0 = LD8(r5 + 5);
    /* 08117626: ldrb r1, [r5,#6] */
    r1 = LD8(r5 + 6);
    /* 08117628: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811762C | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811762C);
        SYNC_CHECK(0x811762C, R5);
        lr = LR;
        RET_ASSERT(0x811762C);
    }
    /* 0811762C: mov r0, #4 */
    r0 = 4;
    /* 0811762E: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 08117630: bl battleObject_refreshSprite_8117680 */
    {
        SYNC_SNAP(R5) LR = (u32)0x8117634 | 1u;
        CALL_LEAF(battleObject_refreshSprite_8117680, 0x8117634);
        SYNC_CHECK(0x8117634, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8117634);
    }
    /* 08117634: pop {pc} */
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
static u32 sub_81175F0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_initGuiObjectState_81175F0);
    LR = return_address;
    return R0;
}

/*
 * sprite_initGuiObjectState_81175F0(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_initGuiObjectState_81175F0(void) {
    R0 = sub_81175F0_typed(R5);
    return DONE;
}

/* ── battleObject_refreshSprite_8117680 ── */
/*
 * battleObject_refreshSprite_8117680: Proposed name: battleObject_refreshSprite_8117680. Refreshes a battle
 * object's sprite by calling sprite_update on it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08117680-08117688 THUMB, bn6f asm32.s:20224). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_refreshSprite_8117680_typed) */
static Next L_battleObject_refreshSprite_8117680(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08117680:;
    /* 08117680: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08117682: bl sprite_update */
    {
        LR = (u32)0x8117686 | 1u;
        CALL_LEAF(sprite_update, 0x8117686);
        lr = LR;
        RET_ASSERT(0x8117686);
    }
    /* 08117686: pop {pc} */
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
static u32 battleObject_refreshSprite_8117680_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_refreshSprite_8117680);
    LR = return_address;
    return R0;
}

/*
 * battleObject_refreshSprite_8117680(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_refreshSprite_8117680(void) {
    R0 = battleObject_refreshSprite_8117680_typed(R5);
    return DONE;
}

/* ── sprite_makeUnscalableAndClearScaleCycle ── */
/*
 * sprite_makeUnscalableAndClearScaleCycle: Thin wrapper that zeroes a sprite's scale-cycle counter byte and
 * rebuilds it as unscalable.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08117688-08117690 THUMB, bn6f asm32.s:20235). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_makeUnscalableAndClearScaleCycle_typed) */
static Next L_sprite_makeUnscalableAndClearScaleCycle(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08117688:;
    /* 08117688: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811768A: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811768E | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811768E);
        lr = LR;
        RET_ASSERT(0x811768E);
    }
    /* 0811768E: pop {pc} */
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
static u32 sprite_makeUnscalableAndClearScaleCycle_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_makeUnscalableAndClearScaleCycle);
    LR = return_address;
    return R0;
}

/*
 * sprite_makeUnscalableAndClearScaleCycle(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sprite_makeUnscalableAndClearScaleCycle(void) {
    R0 = sprite_makeUnscalableAndClearScaleCycle_typed(R5);
    return DONE;
}

/* ── battleObject_dispatchStateHandler_8117690 ── */
void start_object_triple_sound(BattleObject *object);
void play_object_triple_sound(S2008450 *obj);
void battleObject_clearSpriteScale(S2008450 *sprite, u32 *offset_or_mask);

/* Per-frame update of a menu object that plays three sounds; an ending object changes *offset_or_mask. */
static void update_triple_sound_object(BattleObject *object, u32 *offset_or_mask) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        start_object_triple_sound(object);
        break;
    case CUR_STATE_UPDATE:
        play_object_triple_sound(sprite);
        break;
    case CUR_STATE_DESTROY:
        battleObject_clearSpriteScale(sprite, offset_or_mask);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchStateHandler_8117690(r5 = object, r3) -> r3 */
Next battleObject_dispatchStateHandler_8117690(void) {
    update_triple_sound_object(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_setState4AndRunTripleSound_81176B0 ── */
void play_object_triple_sound(S2008450 *obj);

/* CurState value that makes the object run its shared update routine. */
enum { OBJECT_STATE_UPDATE = 4 };

/* Set the object active and its state to update, then play its triple sound. */
void start_object_triple_sound(BattleObject *object) {
    object->Flags = OBJECT_FLAG_ACTIVE;
    object->CurState = OBJECT_STATE_UPDATE;
    play_object_triple_sound((S2008450 *)object);
}

/* battleObject_setState4AndRunTripleSound_81176B0(object = battle object) -> outputs set by the sound call */
Next battleObject_setState4AndRunTripleSound_81176B0(void) {
    start_object_triple_sound(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runTripleSoundDispatch_81176C0 ── */
u32 battle_play_object_sounds(S2008450 *obj_ptr);

/* battleObject_runTripleSoundDispatch_81176C0 (0x081176C0): the update-phase entry of one
 * battle object type; all it does is play the object's three sounds. */
void play_object_triple_sound(S2008450 *obj) {
    battle_play_object_sounds(obj);
}

/* battleObject_runTripleSoundDispatch_81176C0(r5 = object) */
Next battleObject_runTripleSoundDispatch_81176C0(void) {
    play_object_triple_sound(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearSpriteScale_81176C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_clearSpriteScale_81176C8(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clears the scale counter of the sprite in r5 and makes it unscalable.
 * The callee leaves its results and flags in the registers; the original's
 * push {lr} / pop {pc} wrapper only needs the caller's return address back in LR.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void battleObject_clearSpriteScale(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_clearSpriteScale_81176C8(sprite,
                                                                                                 offset_or_mask);
}

/* battleObject_clearSpriteScale_81176C8(r5 = sprite, lr = return address) */
Next battleObject_clearSpriteScale_81176C8(void) {
    u32 return_lr = LR; /* the callee's bl overwrites LR */
    battleObject_clearSpriteScale(G(S2008450, R5), &R3);
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_playObjectTripleSound_81176D0 ── */
u32 get_object_pair_odd_byte_clamped8(BattleObject *obj);
u32 get_fixed_sound_attr_value(void);
u32 clamp_enemy_count_by_battle_start_progress(void);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    /* which value each of the three sprites shows */
    GETTER_PAIR_BYTE = 0,
    GETTER_FIXED_VALUE = 1,
    GETTER_ENEMY_COUNT = 2,
    SPRITE_COUNT_SHOWN = 3,

    ATTR01_IDS_PER_SLOT = 2,         /* u16 entries per type in the position table */
    SPRITE_ATTR01_STEP = 0x00080000, /* 8 pixels to the right (X is in the upper half) */
    SPRITE_ATTR2_PALETTE = 0xA000,
    SPRITE_ATTR2_PRIORITY = 0x800,
    SPRITE_OAM_LAYER = 0,
    SPRITE_OAM_ORDER = 3
};

/* The value shown by one of the three sprites, which is also its tile number. */
static u32 get_sprite_value(S2008450 *obj_ptr, int index) {
    u32 value = 0;

    switch (index) {
    case GETTER_PAIR_BYTE:
        value = get_object_pair_odd_byte_clamped8((BattleObject *)obj_ptr);
        break;
    case GETTER_FIXED_VALUE:
        value = get_fixed_sound_attr_value();
        break;
    case GETTER_ENEMY_COUNT:
        value = clamp_enemy_count_by_battle_start_progress();
        break;
    default: /* outside the getter table */
        break;
    }
    return value;
}

/* Read the first sprite's OAM attributes 0 and 1 from the ROM table slot
 * selected by the object's type: two u16 entries, upper half first. */
static u32 read_first_sprite_attr01(S2008450 *obj_ptr) {
    u32 slot = obj_ptr->Param1 * ATTR01_IDS_PER_SLOT;
    u32 upper = byte_8117724[slot];
    u32 lower = byte_8117724[slot + 1];
    return (upper << 16) | lower;
}

/* Queue three sprites in a row for a battle object, one for each getter's value.
 * Returns the position step (what the original's last move leaves behind). */
u32 battle_play_object_sounds(S2008450 *obj_ptr) {
    u32 attr01 = read_first_sprite_attr01(obj_ptr);

    for (int i = 0; i < SPRITE_COUNT_SHOWN; i++) {
        u32 tile = get_sprite_value(obj_ptr, i);
        u32 attr2 = SPRITE_ATTR2_PALETTE | SPRITE_ATTR2_PRIORITY | tile;
        queue_sprite_oam_entry(attr01, attr2, SPRITE_OAM_LAYER, SPRITE_OAM_ORDER);
        attr01 += SPRITE_ATTR01_STEP;
    }
    return SPRITE_ATTR01_STEP;
}

/* r4-r7 preserved (push/pop in original). */
Next battle_playObjectTripleSound_81176D0(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    battle_play_object_sounds(G(S2008450, object));
    R2 = SPRITE_OAM_LAYER;
    R3 = SPRITE_OAM_ORDER;
    R4 = saved4, R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_getObjectPairOddByteClamped8_811774C ── */
/* battle_getObjectPairOddByteClamped8_811774C: 0811774C-08117764 THUMB
 *
 * Reads the byte at the odd offset (index * 2 + 1) of the table at
 * A_unk_201C400, where index is the byte at +4 of the object, and clamps
 * the result to 8. Values up to 8 pass through unchanged.
 */

/* Each entry of unk_201C400 is a byte pair; the odd byte of the pair is read. */
enum {
    PAIR_ENTRY_BYTES = 2,
    PAIR_ODD_BYTE_OFFSET = 1,
    PAIR_VALUE_CLAMP_MAX = 8,
};

u32 get_object_pair_odd_byte_clamped8(BattleObject *obj) {
    /* Assumes BattleObject.Param1 is the u8 at offset 4 (oBattleObject_Param1). */
    u32 pair_index = obj->Param1;
    u32 odd_offset = pair_index * PAIR_ENTRY_BYTES + PAIR_ODD_BYTE_OFFSET;
    u32 value = unk_201C400[odd_offset];

    if (value <= PAIR_VALUE_CLAMP_MAX) {
        return value;
    }
    return PAIR_VALUE_CLAMP_MAX;
}

/* battle_getObjectPairOddByteClamped8_811774C(r5 = object) -> r0. r1 and the flags are clobbered, so they are not set. */
Next battle_getObjectPairOddByteClamped8_811774C(void) {
    R0 = get_object_pair_odd_byte_clamped8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getFixedSoundAttrValue_8117764 ── */
/* Fixed sound attribute value returned by battle_getFixedSoundAttrValue_8117764.
 * One of three fixed attribute getters used by battle_playObjectTripleSound_81176D0. */
enum { FIXED_SOUND_ATTR_VALUE = 9 };

u32 get_fixed_sound_attr_value(void) {
    return FIXED_SOUND_ATTR_VALUE;
}

/* battle_getFixedSoundAttrValue_8117764(lr = return address) -> r0 */
Next battle_getFixedSoundAttrValue_8117764(void) {
    R0 = get_fixed_sound_attr_value();
    RETURN_TO_CALLER();
}

/* ── battle_clampEnemyCountByBattleStartProgress_8117768 ── */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);

/* CheckKeyItem's result with named fields: the owned flag byte of the key item
 * and a second value that this part does not use. The shared header's result
 * type has no descriptive field names, so the wrapper converts it here. */
typedef struct {
    u32 owned_flag;
    u32 unused;
} call_CheckKeyItem_result;

static inline call_CheckKeyItem_result call_CheckKeyItem(u32 key_item_index) {
    CheckKeyItemResult result = check_key_item_CheckKeyItem(key_item_index);
    return (call_CheckKeyItem_result){result.item_count, result.r1};
}

#define ENEMY_COUNT_MIN                4
#define ENEMY_COUNT_MAX                8
#define KEY_ITEM_BATTLE_START_PROGRESS 0x75

/* Clamps the enemy count to [ENEMY_COUNT_MIN, ENEMY_COUNT_MAX] using the
 * battle-start progress key item. The original compares as signed values. */
u32 clamp_enemy_count_by_battle_start_progress(void) {
    s32 battle_start_progress = call_CheckKeyItem(KEY_ITEM_BATTLE_START_PROGRESS).owned_flag;

    if (battle_start_progress < ENEMY_COUNT_MIN) {
        return ENEMY_COUNT_MIN;
    }
    if (battle_start_progress > ENEMY_COUNT_MAX) {
        return ENEMY_COUNT_MAX;
    }
    return battle_start_progress;
}

/* battle_clampEnemyCountByBattleStartProgress_8117768(): no arguments, r0 = clamped count */
Next battle_clampEnemyCountByBattleStartProgress_8117768(void) {
    R0 = clamp_enemy_count_by_battle_start_progress();
    RETURN_TO_CALLER();
}

/* ── object_dispatchHandler ── */
SpriteUpdateResult init_spawned_object_initSpawnedObject(S2008450 *object,
                                                         Rec_play_animation_frame_sfx_sprite *work_area);
SpriteUpdateResult refresh_sprite_anim_state(S2008450 *sprite, Rec_play_animation_frame_sfx_sprite *object);
u32 sub_8117818_typed(u32 a5);

/* The object's state byte is a byte offset into the original's handler table. */
enum { STATE_INIT = 0, STATE_UPDATE_SPRITE_ANIM = 4, STATE_CLEAR_SPRITE_SCALE = 8 };

/* Run the object's current state: set it up, animate its sprite, or clear the
 * sprite's scaling. The animation state uses the shared work area byte_2011C10.
 * Only the scale-clearing state stores a value in handler_result.
 * palette_record is set from the last update_sprite_anim_state call; it stays as it is when there is none.
 * last_sub_frame is set from the last refresh_sprite_anim_state call; it stays as it is when there is none. */
static void dispatch_object_state(BattleObject *object, u32 object_address, u32 *handler_result, u32 *palette_record,
                                  u32 *last_sub_frame) {
    switch (object->CurState) {
    case STATE_INIT:
        SpriteUpdateResult update_result_again = init_spawned_object_initSpawnedObject(
            (S2008450 *)object, (Rec_play_animation_frame_sfx_sprite *)&byte_2011C10);
        *last_sub_frame = update_result_again.last_sub_frame;
        *palette_record = update_result_again.palette_record;
        break;
    case STATE_UPDATE_SPRITE_ANIM:
        SpriteUpdateResult update_result =
            refresh_sprite_anim_state((S2008450 *)object, (Rec_play_animation_frame_sfx_sprite *)&byte_2011C10);
        *last_sub_frame = update_result.last_sub_frame;
        *palette_record = update_result.palette_record;
        *last_sub_frame = update_result.last_sub_frame;
        *palette_record = update_result.palette_record;
        break;
    case STATE_CLEAR_SPRITE_SCALE:
        *handler_result = sub_8117818_typed(object_address);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* object_dispatchHandler(r5 = object); leaves r6 = the shared work area */
Next object_dispatchHandler(void) {
    R6 = A_byte_2011C10;
    dispatch_object_state(G(BattleObject, R5), R5, &R0, &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── initSpawnedObject ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

SpriteUpdateResult refresh_sprite_anim_state(S2008450 *sprite, Rec_play_animation_frame_sfx_sprite *object);

enum {
    GUI_SPRITE_ID_initSpawnedObject = 0xF,
    GUI_SPRITE_FLAGS = 0x80, /* second flag byte of a GUI sprite */
    FIRST_ANIMATION = 0,
    SPRITE_PALETTE_BANK_initSpawnedObject = 8,
    SPRITE_SLOT_VALUE_initSpawnedObject = 0x40, /* halfword stored in the sprite's slot */
    SPRITE_SUB_RECORD_VALUE = 1,                /* field A of the sprite's sub-record */
    SPRITE_OAM_PRIORITY = 0
};

/* Set up a newly spawned object and its GUI sprite, then run its first sprite update.
 * Returns the result of refresh_sprite_anim_state(). */
SpriteUpdateResult init_spawned_object_initSpawnedObject(S2008450 *object,
                                                         Rec_play_animation_frame_sfx_sprite *work_area) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID_initSpawnedObject, A_byte_202FA04, (uintptr_t)object,
                                          GUI_SPRITE_FLAGS);

    /* Start the sprite on its first animation. */
    object->AnimationWord = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, FIRST_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(SPRITE_PALETTE_BANK_initSpawnedObject,
                                                                     (ObjectHeader *)object, (uintptr_t)object);
    slot_store_halfword_and_clear_field(SPRITE_SLOT_VALUE_initSpawnedObject, object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)object, SPRITE_SUB_RECORD_VALUE);
    set_sprite_priority_sprite_setPriority_8002E14(SPRITE_OAM_PRIORITY, (ObjectHeader *)object);

    /* Advance to the next object state and update the sprite. */
    object->CurState = CUR_STATE_UPDATE;
    return refresh_sprite_anim_state(object, work_area);
}

Next initSpawnedObject(void) {
    SpriteUpdateResult update_result =
        init_spawned_object_initSpawnedObject(G(S2008450, R5), G(Rec_play_animation_frame_sfx_sprite, R6));
    R2 = update_result.palette_record;
    R3 = update_result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteAnimState ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    SPRITE_SCREEN_X = 0x78, /* fixed position of this sprite object */
    SPRITE_SCREEN_Y = 0x40,
};

u32 update_sprite_palette(ObjectHeader *caller_r5, Rec_play_animation_frame_sfx_sprite *r6);
/* generated wrapper: sprite_updatePalette calls its typed function update_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_updatePalette(ObjectHeader *caller_r5, Rec_play_animation_frame_sfx_sprite *r6) {
    update_sprite_palette(caller_r5, r6);
}

void update_sprite_grid_mask(ObjectHeader *object, Rec_play_animation_frame_sfx_sprite *sprite, u8 *gridBuffer);
/* generated wrapper: sprite_setUnk0x2cFromByteGrid_8117820 calls its typed function update_sprite_grid_mask directly (C values, no guest registers) */
static inline void call_sub_8117820(ObjectHeader *object, Rec_play_animation_frame_sfx_sprite *sprite) {
    update_sprite_grid_mask(object, sprite, G(u8, A_unk_2009F00));
}

u32 play_frame_sfx_and_check_object(Rec_play_animation_frame_sfx_sprite *spriteOwner);
/* generated wrapper: object_isLinkedObjectActive_811788C calls its typed function play_frame_sfx_and_check_object directly (C values, no guest registers) */
static inline u32 call_object_isLinkedObjectActive_811788C(Rec_play_animation_frame_sfx_sprite *spriteOwner) {
    return play_frame_sfx_and_check_object(spriteOwner);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_updateSpriteAnimState(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

/* Per-frame update of the fixed-position sprite object; returns what the final sprite update reports. */
SpriteUpdateResult refresh_sprite_anim_state(S2008450 *sprite, Rec_play_animation_frame_sfx_sprite *object) {
    set_sprite_coordinates(SPRITE_SCREEN_X, SPRITE_SCREEN_Y, (BattleObject *)sprite);
    call_sprite_updatePalette((ObjectHeader *)sprite, object);
    call_sub_8117820((ObjectHeader *)sprite, object);

    /* Reload the animation only when the linked object's state changes. */
    u32 animation = call_object_isLinkedObjectActive_811788C(object);
    if (animation != sprite->AnimationWord) {
        sprite->AnimationWord = animation;
        call_sprite_setAnimation_object_updateSpriteAnimState(animation, (ObjectHeader *)sprite);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    }

    return sprite_update_frame((ObjectHeader *)sprite);
}

void update_sprite_anim_state(S2008450 *sprite, Rec_play_animation_frame_sfx_sprite *object) {
    refresh_sprite_anim_state(sprite, object);
}

Next object_updateSpriteAnimState(void) {
    SpriteUpdateResult update = refresh_sprite_anim_state(G(S2008450, R5), G(Rec_play_animation_frame_sfx_sprite, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sub_8117818 ── */
/*
 * sub_8117818: State 8 of GUI type 0x0B (object_dispatchHandler, off_8117794+8): calls
 * sprite_clearScaleCounterAndMakeUnscalable_804668A. Never set: no writer stores 8 into slot 3.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08117818-08117820 THUMB, bn6f asm32.s:20498). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8117818_typed) */
static Next L_sub_8117818(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08117818:;
    /* 08117818: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811781A: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811781E | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811781E);
        lr = LR;
        RET_ASSERT(0x811781E);
    }
    /* 0811781E: pop {pc} */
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
u32 sub_8117818_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8117818);
    LR = return_address;
    return R0;
}

/*
 * sub_8117818(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8117818(void) {
    R0 = sub_8117818_typed(R5);
    return DONE;
}

/* ── sprite_setUnk0x2cFromByteGrid_8117820 ── */
u32 play_animation_frame_sfx(Rec_play_animation_frame_sfx_sprite *sprite);
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    FIRST_GRID_FRAME_SFX = 0x90, /* frame result that selects object index 0 */
    AI_ACTION_GET_DATA = 0,      /* dispatcher action used to obtain the object's data */
    GRID_SIZE = 5,               /* rows and columns of cells turned into mask bits */
    GRID_ROW_STRIDE = 7,         /* bytes from one grid row to the next */
    GRID_OFFSET = 8,             /* position of the cell bytes in the object's data */
};

#define NO_GRID_SPRITE_MASK   0xFFFFFFFFu
#define FULL_GRID_SPRITE_MASK 0x0FFFFFFFu

/* Object AI data, layout as this function uses it. */
typedef struct {
    u8 pad_00[GRID_OFFSET];
    u8 cells[GRID_SIZE][GRID_ROW_STRIDE];
} ObjectCellGridRecord;

/* Plays the current animation frame's sound, then sets the sprite's 0x2C mask from the
 * cell grid of the object that the frame selects (all bits set when it selects none). */
void update_sprite_grid_mask(ObjectHeader *object, Rec_play_animation_frame_sfx_sprite *sprite, u8 *gridBuffer) {
    u32 frameResult = play_animation_frame_sfx(sprite);

    if (frameResult == 0) {
        store_script_param(object, NO_GRID_SPRITE_MASK);
        return;
    }

    /* The dispatcher's prototype returns the data address as a number. */
    ObjectCellGridRecord *grid = (ObjectCellGridRecord *)run_object_ai_action(frameResult - FIRST_GRID_FRAME_SFX,
                                                                              AI_ACTION_GET_DATA, gridBuffer);

    u32 mask = FULL_GRID_SPRITE_MASK;
    u32 bit = 1u << 27;

    /* Clear one bit, from the top down, for each occupied cell. */
    for (u32 row = 0; row < GRID_SIZE; row++) {
        for (u32 col = 0; col < GRID_SIZE; col++) {
            if (grid->cells[row][col] != 0) {
                mask &= ~bit;
            }
            bit >>= 1;
        }
    }

    store_script_param(object, mask);
}

Next sprite_setUnk0x2cFromByteGrid_8117820(void) {
    u32 savedObject = R5;
    update_sprite_grid_mask(G(ObjectHeader, R5), G(Rec_play_animation_frame_sfx_sprite, R6), G(u8, A_unk_2009F00));
    R5 = savedObject;
    RETURN_TO_CALLER();
}

/* ── sprite_updatePalette ── */
u32 play_animation_frame_sfx(Rec_play_animation_frame_sfx_sprite *sprite);
u8 *battle_object_slot_address(u32 index);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

/* The sound effect step returns this plus the battle object's index when an object drives the palette. */
#define PALETTE_OBJECT_BASE 0x90

/* One slot of the battle object slot array; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 PaletteNumberPlusOne;
    u8 pad_04[0xC];
} UpdatePaletteSlotRecord;

/* Play the current animation frame's sound effect, then apply the sprite's palette.
 * A non-zero result from the sound effect step names a battle object (index + PALETTE_OBJECT_BASE),
 * and the palette is then that object's slot byte minus one. Zero means palette 0.
 * Returns the sprite header address it was given. */
u32 update_sprite_palette(ObjectHeader *header_address, Rec_play_animation_frame_sfx_sprite *sprite_address) {
    /* both addresses arrive as u32: the exported interface is shared with other callers */
    u32 palette = play_animation_frame_sfx(sprite_address);

    if (palette != 0) {
        const UpdatePaletteSlotRecord *slot =
            (const UpdatePaletteSlotRecord *)battle_object_slot_address(palette - PALETTE_OBJECT_BASE);
        palette = slot->PaletteNumberPlusOne - 1;
    }

    set_sprite_palette(palette, header_address);
    return (uintptr_t)header_address;
}

/* sprite_updatePalette(r5, r6); r4-r7 are preserved */
Next sprite_updatePalette(void) {
    R5 = update_sprite_palette(G(ObjectHeader, R5), G(Rec_play_animation_frame_sfx_sprite, R6));
    RETURN_TO_CALLER();
}

/* ── object_isLinkedObjectActive_811788C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 play_animation_frame_sfx(Rec_play_animation_frame_sfx_sprite *sprite);
/* generated wrapper: sprite_playAnimationFrameSfx calls its typed function play_animation_frame_sfx directly (C values, no guest registers) */
static inline u32 call_sprite_playAnimationFrameSfx_sub_811788C(Rec_play_animation_frame_sfx_sprite *sprite) {
    return play_animation_frame_sfx(sprite);
}

u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sub_811788C(u32 index) {
    return battle_object_slot_address(index);
}

/* The 0x10-byte object slot, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[0xE];
} LinkedObjectSlot;

/* Frame-sound results are battle object indices offset by this amount. */
#define FRAME_SFX_OBJECT_BIAS 0x90

/* Play the sound effect of the current animation frame. If the frame result names a
 * battle object, report whether that object's header byte 1 is nonzero (1), else 0. */
u32 play_frame_sfx_and_check_object(Rec_play_animation_frame_sfx_sprite *spriteOwner) {
    u32 frameResult = call_sprite_playAnimationFrameSfx_sub_811788C(spriteOwner);
    if (frameResult == 0) {
        return 0;
    }

    /* the slot lookup returns its address as a number */
    LinkedObjectSlot *object =
        (LinkedObjectSlot *)call_battleObject_getByIndex_813B780_sub_811788C(frameResult - FRAME_SFX_OBJECT_BIAS);
    return object->unk_01 != 0;
}

/* object_isLinkedObjectActive_811788C(r6) -> r0; r5 is saved across the calls, as in the original */
Next object_isLinkedObjectActive_811788C(void) {
    u32 savedR5 = R5;
    R0 = play_frame_sfx_and_check_object(G(Rec_play_animation_frame_sfx_sprite, R6));
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── sprite_playAnimationFrameSfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
/* generated wrapper: battleObject_findSlotByAlliance_803D148 calls its typed function find_battle_object_by_alliance directly (C values, no guest registers) */
static inline u32 call_battleObject_findSlotByAlliance_803D148(u32 table, u32 alliance) {
    return find_battle_object_by_alliance(table, alliance);
}

/* Event table entry types: only the sound-effect type plays a sound. */
enum {
    EVENT_FRAME_TYPE_SOUND_EFFECT = 3,
};

/* Sound effect IDs in the table are offsets from this base. */
#define SFX_SOUND_ID_BASE 0x90

u32 play_animation_frame_sfx(Rec_play_animation_frame_sfx_sprite *sprite) {
    u32 frameIndex = sprite->unk_14 + sprite->unk_18;
    Rec_byte_2019A00 *frame = &byte_2019A00[frameIndex];

    /* Only sound-effect frames trigger a sound effect. */
    if (frame->unk_00 != EVENT_FRAME_TYPE_SOUND_EFFECT) {
        return 0;
    }

    u32 soundId = frame->unk_02 + SFX_SOUND_ID_BASE;
    u32 soundParam = frame->unk_04;
    return call_battleObject_findSlotByAlliance_803D148(soundId, soundParam);
}

Next sprite_playAnimationFrameSfx(void) {
    R0 = play_animation_frame_sfx(G(Rec_play_animation_frame_sfx_sprite, R6));
    RETURN_TO_CALLER();
}

/* ── object_dispatchModeHandler_81178D8 ── */
SpriteUpdateResult start_slot_animation(S2008450 *slot, Rec_refresh_sprite_animation_obj_ptr *owner);
SpriteUpdateResult refresh_sprite_animation(S2008450 *sprite, Rec_refresh_sprite_animation_obj_ptr *owner);
void object_makeSpriteUnscalable(S2008450 *spriteRef, u32 *offset_or_mask);

/* Runs the handler for the object's mode: set up its animation, step it, or
 * make its sprite unscalable. The two animation handlers report the palette
 * record and the last sub-frame read. The unscalable handler updates only
 * last_sub_frame's slot, through the pointer it is given. */
static void dispatch_mode_handler(S2008450 *object, u32 *palette_record, u32 *last_sub_frame) {
    Rec_refresh_sprite_animation_obj_ptr *owner = (Rec_refresh_sprite_animation_obj_ptr *)&byte_2011C10;
    SpriteUpdateResult update;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = start_slot_animation(object, owner);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case CUR_STATE_UPDATE:
        update = refresh_sprite_animation(object, owner);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case CUR_STATE_DESTROY:
        object_makeSpriteUnscalable(object, last_sub_frame);
        break;
    default:
        break; /* no handler: outside the three-entry table */
    }
}

/* object_dispatchModeHandler_81178D8: r5 = object. Runs the handler for the
 * object's mode, then returns to the original caller. */
Next object_dispatchModeHandler_81178D8(void) {
    u32 return_addr = LR;
    u32 object = R5;
    dispatch_mode_handler(G(S2008450, object), &R2, &R3);
    R5 = object;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_slotInitKind23_81178FC ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult refresh_sprite_animation(S2008450 *sprite, Rec_refresh_sprite_animation_obj_ptr *owner);
u32 compute_table_offset(const S2008450 *object);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

enum {
    SLOT_SPRITE_ID = 0x10,      /* sprite loaded into this slot */
    SLOT_PALETTE_BANK_BASE = 9, /* palette bank of variant 0; the slot's variant is added */
    SLOT_HALFWORD_VALUE = 0x180 /* halfword stored in the slot's sprite sub-record */
};

/* Mark a sprite state slot as in use and set up its GUI sprite. */
static void load_slot_sprite(S2008450 *slot) {
    slot->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(SLOT_SPRITE_ID, A_byte_2030204, (uintptr_t)slot, 0);
}

/* Set up the slot's sprite, pick and load the slot's animation, configure palette and priority, then run
 * its first refresh step. */
SpriteUpdateResult start_slot_animation(S2008450 *slot, Rec_refresh_sprite_animation_obj_ptr *owner) {
    load_slot_sprite(slot);

    u8 variant = slot->Param1;
    ObjectHeader *header = (ObjectHeader *)slot;
    u8 anim = compute_table_offset(slot);

    slot->Param2 = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(SLOT_PALETTE_BANK_BASE + variant, header,
                                                                     (uintptr_t)slot);

    slot_store_halfword_and_clear_field(SLOT_HALFWORD_VALUE, slot);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 1);
    set_sprite_priority_sprite_setPriority_8002E14(0, header);

    slot->CurState = CUR_STATE_UPDATE;
    return refresh_sprite_animation(slot, owner);
}

/* sprite_slotInitKind23_81178FC(r5 = slot ptr, r7 = owner) -> r2, r3 left by the first refresh */
Next sprite_slotInitKind23_81178FC(void) {
    u32 object = R5;
    SpriteUpdateResult update = start_slot_animation(G(S2008450, object), G(Rec_refresh_sprite_animation_obj_ptr, R7));
    R5 = object;
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_refreshAnimationAndPosition_811794C ── */
Rec_byte_2019A00 *battle_cell_address(void);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
u32 compute_table_offset(const S2008450 *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    SPRITE_ANIM_DEFAULT = 0x23,
    SPRITE_ANIM_ALT = 0x21,
    SPRITE_CHECK_TYPE = 1,     /* first byte of the cursor's cell record that selects the alternate look */
    SPRITE_CHECK_VALUE = 0x70, /* halfword of the cell record that must also match */
    HEIGHT_BASE = 0xC,         /* subtracted from the object's height byte */
    HEIGHT_MIRROR = 0x1E,      /* the adjusted height is counted back from here */
    SPRITE_X_ORIGIN = 0x24,
    SPRITE_Y_POSITION = 0x38
};

/* Refresh one object's sprite.
 * sprite: the sprite record. owner: the owning object.
 * Picks the sprite's look from the cursor's cell record, places the sprite from the
 * owner's height, restarts the animation when its index changes, and advances it.
 * Returns what the frame update produced. */
SpriteUpdateResult refresh_sprite_animation(S2008450 *sprite, Rec_refresh_sprite_animation_obj_ptr *owner) {
    Rec_byte_2019A00 *cell = battle_cell_address();

    u32 look = SPRITE_ANIM_DEFAULT;
    if (cell->unk_00 == SPRITE_CHECK_TYPE && cell->unk_02 == SPRITE_CHECK_VALUE) {
        look = SPRITE_ANIM_ALT;
    }
    sprite->Flags = look;

    /* Screen position from the owner's height byte. */
    u32 height = owner->unk_08 - HEIGHT_BASE;
    u32 x = ((HEIGHT_MIRROR - height) << 3) + SPRITE_X_ORIGIN;
    set_sprite_coordinates(x, SPRITE_Y_POSITION, (BattleObject *)sprite);

    /* Animation index for this sprite; switch only when it changed. */
    u32 animation = compute_table_offset(sprite);
    if (animation != sprite->Param2) {
        sprite->Param2 = animation;
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, animation);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    }

    return sprite_update_frame((ObjectHeader *)sprite);
}

/* sprite_refreshAnimationAndPosition_811794C: 0811794C-0811798E THUMB, bn6f asm32.s:20191
 * inputs: r5 r7 lr | outputs: r2 r3 r5 | clobbers: nz c v r0 r1 r4 lr */
Next sprite_refreshAnimationAndPosition_811794C(void) {
    SpriteUpdateResult update = refresh_sprite_animation(G(S2008450, R5), G(Rec_refresh_sprite_animation_obj_ptr, R7));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_makeSpriteUnscalable_8117990 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_makeSpriteUnscalable_8117990(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Make the sprite unscalable after clearing its scale counter.
 * This is a tail call: the callee's registers and flags are left as the call produced them.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void object_makeSpriteUnscalable(S2008450 *spriteRef, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_makeSpriteUnscalable_8117990(spriteRef,
                                                                                               offset_or_mask);
}

/* object_makeSpriteUnscalable_8117990(r5 = sprite, lr = return address) */
Next object_makeSpriteUnscalable_8117990(void) {
    u32 returnAddress = LR;
    object_makeSpriteUnscalable(G(S2008450, R5), &R3);
    LR = returnAddress; /* the original pops the saved return address into pc */
    RETURN_TO_CALLER();
}

/* ── battle_getCursorCellPairIndex_8117998 ── */
Rec_byte_2019A00 *battle_cell_address(void);

/* Animation number for the cell under the cursor: the cell's first byte, counted from 1, selects
 * a pair of entries, and the object's first parameter selects the entry within the pair. */
u32 compute_table_offset(const S2008450 *object) {
    Rec_byte_2019A00 *cell = battle_cell_address();
    u32 cell_value = cell->unk_00;

    return ((cell_value - 1) << 1) + object->Param1;
}

/* battle_getCursorCellPairIndex_8117998(r5 = object) -> r0 = pair index; r5 and r7 are left as on entry */
Next battle_getCursorCellPairIndex_8117998(void) {
    R0 = compute_table_offset(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── dispatchStateHandler_81179AE ── */
Rec_byte_2019A00 *battle_cell_address(void);
void render_key_item_description(const Rec_render_key_item_description_entry *entry, const CutsceneCameraInfo *menu);
void build_code_counter_tiles(Rec_build_code_counter_tiles_entry *entry, u32 carried_word);
void update_battle_object_graphics(Rec_update_battle_object_graphics_state *state,
                                   Rec_init_entry_pair_entries *palette);

/* What the detail window shows: indices of off_81179CC (sub_81179E0_noOpStateHandler_81179E0,
 * keyItemMenu_renderDescription_81179E4, folder_DrawSelectedChipCodeCounts_8117A14,
 * gfx_buildFourEntryColoursAndTiles_8117AB4) */
enum { DETAIL_NOTHING = 0, DETAIL_KEY_ITEM = 1, DETAIL_CHIP_CODES = 2, DETAIL_COLOURS = 3 };

/* Draw what the detail window shows for the entry at the cursor. */
void dispatch_state_handler_dispatchStateHandler_81179AE(void) {
    Rec_byte_2019A00 *cell = battle_cell_address();
    switch (cell->unk_00) {
    case DETAIL_NOTHING:
        break;
    case DETAIL_KEY_ITEM:
        render_key_item_description((const Rec_render_key_item_description_entry *)cell,
                                    (const CutsceneCameraInfo *)&byte_2011C10);
        break;
    case DETAIL_CHIP_CODES:
        build_code_counter_tiles((Rec_build_code_counter_tiles_entry *)cell, 0);
        break;
    case DETAIL_COLOURS:
        update_battle_object_graphics((Rec_update_battle_object_graphics_state *)cell, detail_palette_entries);
        break;
    default: /* no such entry in the table */
        break;
    }
}

Next dispatchStateHandler_81179AE(void) {
    dispatch_state_handler_dispatchStateHandler_81179AE();
    RETURN_TO_CALLER();
}

/* ── sub_81179E0_noOpStateHandler_81179E0 ── */
/* sub_81179E0_noOpStateHandler_81179E0: a bare register save/restore and return. The original pushes
 * r4-r7 and lr, then pops them again, so every saved register already holds
 * its entry value and the only effect is the return to the caller.
 * The push/pop traffic is not reproduced. */
static void restore_saved_registers(void) {
    /* Nothing to do: r4-r7 are unchanged, so the net effect is the return. */
}

/* sub_81179E0_noOpStateHandler_81179E0: push {r4-r7,lr} / pop {r4-r7,pc} -> return to lr */
Next sub_81179E0_noOpStateHandler_81179E0(void) {
    restore_saved_registers();
    RETURN_TO_CALLER();
}

/* ── keyItemMenu_renderDescription_81179E4 ── */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    DESCRIPTION_TEXT_ENTRY = 0x12,     /* entry of the text data that is rendered as the description */
    DESCRIPTION_VRAM_DEST = 0x6013520, /* the menu screen's VRAM slot for the description */
    DESCRIPTION_WIDTH = 2,
    DESCRIPTION_LINES = 1
};

/* Look up the key item of the selected menu entry, store the lookup result in the
 * toolkit's info block, then render the description text into the menu's VRAM slot. */
void render_key_item_description(const Rec_render_key_item_description_entry *entry, const CutsceneCameraInfo *menu) {
    CheckKeyItemResult check = check_key_item_CheckKeyItem(entry->unk_02);
    S200A220 *info = eToolkit.Unk200a220_Ptr;
    info->Unk_08 = check.item_count;
    render_text_entry(menu->DescriptionArchive, DESCRIPTION_TEXT_ENTRY, A_unk_2016200, DESCRIPTION_VRAM_DEST,
                      DESCRIPTION_WIDTH, DESCRIPTION_LINES, A_textFontGlyphTiles_86A5D60, 0);
}

/* Entry point: r4 = menu entry, r7 = key item menu screen data.
 * The original preserves r4-r7, so their entry values are put back after the call. */
Next keyItemMenu_renderDescription_81179E4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_key_item_description(G(Rec_render_key_item_description_entry, R4), G(CutsceneCameraInfo, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── folder_DrawSelectedChipCodeCounts_8117A14 ── */
/* Folder screen, selected-entry redraw: render the four code letters of the
 * chip shown at the folder cursor entry into the tile buffer at
 * folder_ChipCodeCountTileBuffer, then draw the per-code "copies in folder"
 * tallies by scanning the folder, and queue the finished tiles to VRAM.
 *
 * Each drawing callee advances the tile-buffer write cursor and hands it back,
 * so the cursor is threaded from call to call. */

#define CODE_TILE_BUFFER      A_folder_ChipCodeCountTileBuffer
#define CODE_TILE_BUFFER_SIZE 0x200u /* 0x20 << 4 in the original */
#define CODE_TILE_VRAM_DEST   0x6013B40u

/* The tally routine's quantity offset. This screen computes none of its own
 * (the original leaves a drawing callee's leftover there), so 0 stands in. */
enum { TALLY_QUANTITY_OFFSET = 0 };

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_clear_code_tile_buffer(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_code_counter_tiles_chip *call_get_chip_data_sub_8117A14(u32 which_chip) {
    return G(Rec_build_code_counter_tiles_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 copy_slot_and_advance(s32 slot_index, u32 cursor, u32 carried_word);
ChipCountResult_folder_CountChipsOfCodeOrSkipEntry_8117AA0 count_chips_or_skip_entry(u32 chip_id, u32 chip_code,
                                                                                     u32 state_a, u32 state_b,
                                                                                     u32 tile_dest,
                                                                                     u32 quantity_offset);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Draw the tally of folder copies of this chip with this code at the cursor
 * (the chip's own entry is skipped) and return the advanced cursor. */
static u32 draw_code_tally(u32 chip_id, u32 code, const Rec_build_code_counter_tiles_chip *chip, u32 cursor) {
    return count_chips_or_skip_entry(chip_id, code, chip_id, (uintptr_t)chip, cursor, TALLY_QUANTITY_OFFSET)
        .row_position;
}

void build_code_counter_tiles(Rec_build_code_counter_tiles_entry *entry, u32 carried_word) {
    /* Clear the tile buffer the codes and tallies are rendered into. */
    call_clear_code_tile_buffer(CODE_TILE_BUFFER, CODE_TILE_BUFFER_SIZE);

    Rec_build_code_counter_tiles_chip *chip = call_get_chip_data_sub_8117A14(entry->unk_02);

    /* The first four bytes of the chip's database entry are its code letters.
     * Draw the letters first, the cursor advancing through the buffer. */
    u32 cursor = CODE_TILE_BUFFER;
    cursor = copy_slot_and_advance(chip->unk_00, cursor, carried_word);
    cursor = copy_slot_and_advance(chip->unk_01, cursor, carried_word);
    cursor = copy_slot_and_advance(chip->unk_02, cursor, carried_word);
    cursor = copy_slot_and_advance(chip->unk_03, cursor, carried_word);

    /* Then the per-code folder tallies; the original re-reads the id here. */
    u32 chip_id = entry->unk_02;
    cursor = draw_code_tally(chip_id, chip->unk_00, chip, cursor);
    cursor = draw_code_tally(chip_id, chip->unk_01, chip, cursor);
    cursor = draw_code_tally(chip_id, chip->unk_02, chip, cursor);
    draw_code_tally(chip_id, chip->unk_03, chip, cursor);

    /* Hand the finished tiles to the graphics transfer queue. */
    queue_eight_word_transfer(CODE_TILE_BUFFER, CODE_TILE_VRAM_DEST, CODE_TILE_BUFFER_SIZE);
}

/* folder_DrawSelectedChipCodeCounts_8117A14(r4 -> folder cursor entry, chip id at +2)
 * r4-r7 preserved. */
Next folder_DrawSelectedChipCodeCounts_8117A14(void) {
    u32 entry = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    build_code_counter_tiles(G(Rec_build_code_counter_tiles_entry, entry), R3);
    R4 = entry, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── folder_copy64ByteEntryAndAdvance_8117A84 ── */
/* Copies record `slot_index` (64 bytes) of the record table to `cursor` when the index
 * is in range, then advances the cursor by one record whether or not it copied. */
#define RECORD_SIZE       0x40 /* bytes per record */
#define RECORD_LAST_INDEX 0x1A /* highest record index that is copied */

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

/* Copies record `slot_index` of the table at unk_2031344 to `cursor` when the index is
 * RECORD_LAST_INDEX or less, then advances the cursor by RECORD_SIZE whether or not it copied.
 * `carried_word` is handed on to the block copy. Returns the new cursor. */
u32 copy_slot_and_advance(s32 slot_index, u32 cursor, u32 carried_word) {
    if (slot_index <= RECORD_LAST_INDEX) {
        /* no struct: fixed table of 64-byte records at unk_2031344 */
        u32 source = A_unk_2031344 + slot_index * RECORD_SIZE;
        copy_by_eight_words_CopyByEightWords(source, cursor, RECORD_SIZE, carried_word);
    }
    return cursor + RECORD_SIZE;
}

/* folder_copy64ByteEntryAndAdvance_8117A84(r0 = slot index, r6 = cursor) -> r6 */
Next folder_copy64ByteEntryAndAdvance_8117A84(void) {
    u32 preserved = R3;
    R6 = copy_slot_and_advance((s32)R0, R6, preserved);
    R3 = preserved;
    RETURN_TO_CALLER();
}

/* ── folder_CountChipsOfCodeOrSkipEntry_8117AA0 ── */
u32 copy_two_digit_tiles(u32 number, u32 dest);
/* generated wrapper: copyTwoDigitNumberTiles_8117B94 calls its typed function copy_two_digit_tiles directly (C values, no guest registers) */
static inline u32 call_copyTwoDigitNumberTiles_8117B94_folder_CountChipsOfCodeOrSkipEntry_8117AA0(u32 number,
                                                                                                  u32 dest) {
    return copy_two_digit_tiles(number, dest);
}

u8 get_chip_count_of_code(u32 chip_id, u32 code, u32 quantity_offset);

/* folder_CountChipsOfCodeOrSkipEntry_8117AA0 (08117AA0, THUMB, bn6f asm32.s:20397)
 *
 * If the chip code is LAST_COUNTED_CHIP_CODE or below, count the chips of that
 * code and draw the two-digit count. Otherwise draw nothing and advance the
 * tile position past the space of the count. state_a and state_b are returned
 * unchanged on both paths. */

enum {
    LAST_COUNTED_CHIP_CODE = 0x1A,
    COUNT_TILES_BYTES = 0x40, /* two 32-byte digit tiles */
};

ChipCountResult_folder_CountChipsOfCodeOrSkipEntry_8117AA0 count_chips_or_skip_entry(u32 chip_id, u32 chip_code,
                                                                                     u32 state_a, u32 state_b,
                                                                                     u32 tile_dest,
                                                                                     u32 quantity_offset) {
    ChipCountResult_folder_CountChipsOfCodeOrSkipEntry_8117AA0 res;

    res.state_a = state_a;
    res.state_b = state_b;

    /* Codes above the last counted code are not counted: leave the count's tiles as they are. */
    if ((s32)chip_code > LAST_COUNTED_CHIP_CODE) {
        res.row_position = tile_dest + COUNT_TILES_BYTES;
        return res;
    }

    u32 chip_count = get_chip_count_of_code(chip_id, chip_code, quantity_offset);

    /* Draw the count at the tile position. */
    res.row_position =
        call_copyTwoDigitNumberTiles_8117B94_folder_CountChipsOfCodeOrSkipEntry_8117AA0(chip_count, tile_dest);
    return res;
}

Next folder_CountChipsOfCodeOrSkipEntry_8117AA0(void) {
    ChipCountResult_folder_CountChipsOfCodeOrSkipEntry_8117AA0 res = count_chips_or_skip_entry(R0, R1, R4, R5, R6, R2);
    R4 = res.state_a;
    R5 = res.state_b;
    R6 = res.row_position;
    RETURN_TO_CALLER();
}

/* ── gfx_buildFourEntryColoursAndTiles_8117AB4 ── */
void init_entry_pair(Rec_init_entry_pair_entries *entries);
u8 *battle_object_slot_address(u32 index);
u16 *append_table_entry(u32 id, u16 *cursor);
void zero_fill_by_eight_words(u32 dest, u32 size);
u32 draw_key_item_count(u32 itemIndex, u32 enabled, u32 destBuffer);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum { ENTRY_COUNT = 4, GFX_BUFFER_SIZE = 0x100, GFX_VRAM_DEST = 0x06013C40 };

/* One 0x10-byte battle object slot; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 colourIndex;
    u8 pad_04[12];
} BattleObjectSlot_gfx_buildFourEntryColoursAndTiles_8117AB4;

/* Build the palette and graphics for four battle object entries. */
void update_battle_object_graphics(Rec_update_battle_object_graphics_state *state,
                                   Rec_init_entry_pair_entries *palette) {
    const u32 gfxBuffer = A_unk_2016400;

    /* Start the palette, then append each entry's colour to it. */
    init_entry_pair(palette);
    u16 *paletteCursor = entry_colour_list;
    BattleObjectSlot_gfx_buildFourEntryColoursAndTiles_8117AB4 *slot =
        (BattleObjectSlot_gfx_buildFourEntryColoursAndTiles_8117AB4 *)battle_object_slot_address(state->unk_02);
    for (u32 i = 0; i < ENTRY_COUNT; ++i, ++slot) {
        paletteCursor = append_table_entry(slot->colourIndex, paletteCursor);
    }

    /* Draw all four entries into the cleared graphics buffer. */
    zero_fill_by_eight_words(gfxBuffer, GFX_BUFFER_SIZE);
    slot = (BattleObjectSlot_gfx_buildFourEntryColoursAndTiles_8117AB4 *)battle_object_slot_address(state->unk_02);
    u32 drawCursor = gfxBuffer;
    for (u32 i = 0; i < ENTRY_COUNT; ++i, ++slot) {
        drawCursor = draw_key_item_count(state->unk_02, slot->colourIndex, drawCursor);
    }

    queue_eight_word_transfer(gfxBuffer, GFX_VRAM_DEST, GFX_BUFFER_SIZE);
}

Next gfx_buildFourEntryColoursAndTiles_8117AB4(void) {
    u32 savedR6 = R6;
    update_battle_object_graphics(G(Rec_update_battle_object_graphics_state, R4),
                                  G(Rec_init_entry_pair_entries, A_byte_30016A8));
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── gfx_drawKeyItemCountIfNonzero_8117B38 ── */
/* The digit copy stays a generated wrapper (its typed function is not declared in this part).
 * It returns the advanced destination position. */
DigitTilesCopy copy_digit_pair(u32 number, u32 dest);
/* generated wrapper: copyTwoDigitNumberTiles_8117B94 calls its typed function copy_two_digit_tiles directly (C values, no guest registers) */
static inline u32 call_copyTwoDigitNumberTiles_8117B94(u32 number, u32 dest, u32 *last_copy_size) {
    DigitTilesCopy tiles_copy = copy_digit_pair(number, dest);
    *last_copy_size = tiles_copy.last_copy_size;
    return tiles_copy.dest;
}

sub_803D138_out do_key_item_sequence(u32 alliance, u32 search_arg);

/* Offset from the caller's item index to the key item id that gets looked up */
#define KEY_ITEM_ID_BASE 0x90

/* If the entry is enabled, look up key item (index + 0x90) and draw the
 * resulting number as two digit tiles. Returns the destination position:
 * advanced past the digits when drawn, else unchanged.
 * last_copy_size is set from the last copy_two_digit_tiles call; it stays as it is when there is none. */
u32 draw_key_item_count_with_last_copy_size(u32 itemIndex, u32 enabled, u32 destBuffer, u32 *last_copy_size) {
    if (enabled == 0) {
        return destBuffer;
    }

    sub_803D138_out item = do_key_item_sequence(itemIndex + KEY_ITEM_ID_BASE, enabled);
    return call_copyTwoDigitNumberTiles_8117B94(item.owned_flag, destBuffer, last_copy_size);
}

/* The same for callers that do not need last_copy_size. */
u32 draw_key_item_count(u32 itemIndex, u32 enabled, u32 destBuffer) {
    u32 last_copy_size = 0;
    return draw_key_item_count_with_last_copy_size(itemIndex, enabled, destBuffer, &last_copy_size);
}

/* gfx_drawKeyItemCountIfNonzero_8117B38(r0 = item index, r1 = enabled flag, r6 = destination buffer) -> r6 */
Next gfx_drawKeyItemCountIfNonzero_8117B38(void) {
    R6 = draw_key_item_count_with_last_copy_size(R0, R1, R6, &R2);
    RETURN_TO_CALLER();
}

/* ── palette_appendColourByIndex_8117B4A ── */
/* Append the colour from the byte_8117B78 table for `id` to the output list at `cursor`.
 * Id 0 appends nothing. Returns the cursor for the next entry. */
u16 *append_table_entry(u32 id, u16 *cursor) {
    if (id != 0) {
        *cursor++ = byte_8117B78[id];
    }
    return cursor;
}

/* palette_appendColourByIndex_8117B4A(r0 = id, r6 = output cursor) -> r6 = advanced cursor */
Next palette_appendColourByIndex_8117B4A(void) {
    R6 = (uintptr_t)append_table_entry(R0, G(u16, R6));
    RETURN_TO_CALLER();
}

/* ── gfx_writeHalfwordPairTwice_8117B5C ── */

/* Initialize two consecutive entries with the same pair of 16-bit values. */
void init_entry_pair(Rec_init_entry_pair_entries *entries) {
    const GraphicsEntryPair *source = off_8117B8C;

    u16 first = source->first;
    entries->unk_00 = first;
    entries->unk_04 = first;

    u16 second = source->second;
    entries->unk_02 = second;
    entries->unk_06 = second;
}

Next gfx_writeHalfwordPairTwice_8117B5C(void) {
    init_entry_pair(G(Rec_init_entry_pair_entries, R6));
    RETURN_TO_CALLER();
}

/* ── copyTwoDigitNumberTiles_8117B94 ── */
/* Each digit tile is DIGIT_TILE_BYTES long in the table at A_unk_2031204. The tens
 * tile is skipped when it is zero, and both digit slots advance dest by one tile.
 * The split into digits is the BIOS signed division by ten. */
enum {
    DECIMAL_BASE = 10,
    DIGIT_TILE_BYTES = 0x20,
    DIGIT_TILE_SHIFT = 5,
};

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

DigitTilesCopy copy_digit_pair(u32 number, u32 dest) {
    BiosDivision digits = bios_divide(number, DECIMAL_BASE);
    s32 tens = digits.quotient;
    s32 ones = digits.remainder;

    if (tens != 0) {
        copy_by_eight_words_CopyByEightWords(A_unk_2031204 + (tens << DIGIT_TILE_SHIFT), dest, DIGIT_TILE_BYTES,
                                             digits.magnitude);
    }
    dest += DIGIT_TILE_BYTES;

    CopyByEightWordsResult ones_copy = copy_by_eight_words_CopyByEightWords(A_unk_2031204 + (ones << DIGIT_TILE_SHIFT),
                                                                            dest, DIGIT_TILE_BYTES, digits.magnitude);

    DigitTilesCopy result;
    result.dest = dest + DIGIT_TILE_BYTES;
    result.last_copy_size = ones_copy.size;
    return result;
}

/* Draw a number from 0 to 99 as two digit tiles; returns the advanced destination. */
u32 copy_two_digit_tiles(u32 number, u32 dest) {
    return copy_digit_pair(number, dest).dest;
}

/* copyTwoDigitNumberTiles_8117B94(r0 = number, r6 = dest) -> r2, r6 */
Next copyTwoDigitNumberTiles_8117B94(void) {
    DigitTilesCopy copy = copy_digit_pair(R0, R6);
    R2 = copy.last_copy_size;
    R6 = copy.dest;
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandlerByByte8_8117BC8 ── */
SpriteUpdateResult initGuiSpriteRecord(S2008450 *recordPtr, u32 recordAddr);
SpriteUpdateResult run_sub_state_and_update(S2008450 *sprite);
void reset_sprite_scale_handler(S2008450 *sprite_scale_arg, u32 *offset_or_mask);

/* Per-frame update of the sprite of a menu slot.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
static SpriteUpdateResult update_gui_slot_sprite(BattleObject *object, SpriteUpdateResult update) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = initGuiSpriteRecord(sprite, (uintptr_t)object);
        break;
    case CUR_STATE_UPDATE:
        update = run_sub_state_and_update(sprite);
        break;
    case CUR_STATE_DESTROY:
        reset_sprite_scale_handler(sprite, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* object_dispatchStateHandlerByByte8_8117BC8(r5 = object, r2, r3) -> r2, r3 */
Next object_dispatchStateHandlerByByte8_8117BC8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_gui_slot_sprite(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiSlotA_8117BE8 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult run_sub_state_and_update(S2008450 *sprite);

enum {
    GUI_SPRITE_ENTRY = 0xA,                              /* entry of the GUI sprite pointer table */
    GUI_SPRITE_BYTE3_sprite_initGuiSlotA_8117BE8 = 0x80, /* value for byte 3 of the new sprite */
    GUI_SPRITE_PALETTE_BANK = 9,
    GUI_SPRITE_PALETTE = 0,
    GUI_SPRITE_PRIORITY = 2,
    GUI_SPRITE_ATTR2 = 0x170, /* halfword stored in the sprite's slot */
    GUI_SPRITE_X = 0xD4,
    GUI_SPRITE_Y = 0xC
};

/* Set up the GUI sprite of this record at its fixed screen position, put the
 * record in its update state and run its first update. */
SpriteUpdateResult initGuiSpriteRecord(S2008450 *recordPtr, u32 recordAddr) {
    ObjectHeader *header = (ObjectHeader *)recordPtr;

    recordPtr->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ENTRY, A_unk_2034B6C, recordAddr,
                                          GUI_SPRITE_BYTE3_sprite_initGuiSlotA_8117BE8);
    recordPtr->Animation = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(GUI_SPRITE_PALETTE_BANK, header, recordAddr);
    set_sprite_palette(GUI_SPRITE_PALETTE, header);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY, header);
    slot_store_halfword_and_clear_field(GUI_SPRITE_ATTR2, recordPtr);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    set_sprite_coordinates(GUI_SPRITE_X, GUI_SPRITE_Y, (BattleObject *)recordPtr);
    recordPtr->CurState = CUR_STATE_UPDATE;
    recordPtr->CurAction = 0;
    return run_sub_state_and_update(recordPtr);
}

Next sprite_initGuiSlotA_8117BE8(void) {
    u32 record = R5;
    SpriteUpdateResult updated = initGuiSpriteRecord(G(S2008450, record), record);
    R2 = updated.palette_record;
    R3 = updated.last_sub_frame;
    R5 = record;
    RETURN_TO_CALLER();
}

/* ── sprite_runSubStateHandlerAndUpdate_8117C4C ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 update_cursor_sprite(S2008450 *cursor);
void play_anim1_once(S2008450 *sprite);
void run_cursor_highlight_state(void);

/* The sprite's sub-state is a byte offset into the handler table. */
enum {
    SUB_STATE_UPDATE_CURSOR = 0,
    SUB_STATE_PLAY_ANIM1_ONCE = 4,
    SUB_STATE_CURSOR_HIGHLIGHT = 8,
};

/* Run the sprite's current sub-state handler, then the shared per-frame sprite update. */
SpriteUpdateResult run_sub_state_and_update(S2008450 *sprite) {
    switch (sprite->CurAction) {
    case SUB_STATE_UPDATE_CURSOR:
        /* the handler keeps the same sprite */
        update_cursor_sprite(sprite);
        break;
    case SUB_STATE_PLAY_ANIM1_ONCE:
        play_anim1_once(sprite);
        break;
    case SUB_STATE_CURSOR_HIGHLIGHT:
        run_cursor_highlight_state();
        break;
    default:
        break; /* past the end of the 3-entry table: out of domain */
    }
    return sprite_update_frame((ObjectHeader *)sprite);
}

/* sprite_runSubStateHandlerAndUpdate_8117C4C(sprite) -> the two values sprite_update leaves for the caller */
Next sprite_runSubStateHandlerAndUpdate_8117C4C(void) {
    SpriteUpdateResult updated = run_sub_state_and_update(G(S2008450, R5));
    R2 = updated.palette_record;
    R3 = updated.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── submenu_updateCursorSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_submenu_updateCursorSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_submenu_updateCursorSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_submenu_updateCursorSprite(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

void submenu_update_cursor(void);

/* Cursor sprite constants. */
#define CURSOR_SPRITE_MARK     0x23
#define CURSOR_FRAME_FLAG_MASK 0xC0

/* Marks the cursor sprite. If its animation-reset byte is set, clears it and
 * reloads the animation. Then draws the cursor highlight when the current
 * frame's flag bits are set. Returns the address of the cursor object. */
u32 update_cursor_sprite(S2008450 *cursor) {
    cursor->Flags = CURSOR_SPRITE_MARK;

    if (cursor->Animation != 0) {
        cursor->Animation = 0;
        call_sprite_setAnimation_submenu_updateCursorSprite(0, (ObjectHeader *)cursor);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)cursor);
        call_sprite_noShadow_submenu_updateCursorSprite((ObjectHeader *)cursor);
    }

    u32 frame_flags = call_sprite_getFrameParameters_submenu_updateCursorSprite((ObjectHeader *)cursor);
    if (frame_flags & CURSOR_FRAME_FLAG_MASK) {
        submenu_update_cursor();
    }

    return (uintptr_t)cursor;
}

/* submenu_updateCursorSprite (08117C70): r5 in, r5 out. */
Next submenu_updateCursorSprite(void) {
    R5 = update_cursor_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_playAnim1Once ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_playAnim1Once(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sprite_playAnim1Once(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_playAnim1Once(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sprite_playAnim1Once(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

enum {
    FRAME_ATTR_ANIM_END_BITS = 0xC0 /* frame attribute bits that mark the end of the animation */
};

/* Start the play-once animation (id 1) on a sprite if it is not already active,
 * refresh its frame parameters, and mark the sprite done once the end bits are set. */
void play_anim1_once(S2008450 *sprite) {
    if (sprite->Animation != 1) {
        sprite->Animation = 1; /* animation: play-once */
        call_sprite_setAnimation_sprite_playAnim1Once(1, (ObjectHeader *)sprite);
        call_sprite_loadAnimationData_sprite_playAnim1Once((ObjectHeader *)sprite);
        call_sprite_noShadow_sprite_playAnim1Once((ObjectHeader *)sprite);
    }

    u32 frame_attributes = call_sprite_getFrameParameters_sprite_playAnim1Once((ObjectHeader *)sprite);
    if (frame_attributes & FRAME_ATTR_ANIM_END_BITS) {
        sprite->Flags = 1;
    }
}

/* sprite_playAnim1Once: plays animation 1 once on the given sprite object. */
Next sprite_playAnim1Once(void) {
    play_anim1_once(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_runCursorHighlightState_8117CC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void submenu_update_cursor(void);
/* generated wrapper: submenu_drawCursorHighlight_8117CD4 calls its typed function submenu_update_cursor directly (C values, no guest registers) */
static inline void call_submenu_drawCursorHighlight_8117CD4_submenu_runCursorHighlightState_8117CC4(void) {
    submenu_update_cursor();
}

/* Cursor highlight state: runs the highlight draw and returns to the caller.
 * The original is a bare tail call (push lr / bl / pop pc), so the callee's
 * r0-r7 and flags are already live when it returns; nothing is passed back. */
void run_cursor_highlight_state(void) {
    call_submenu_drawCursorHighlight_8117CD4_submenu_runCursorHighlightState_8117CC4();
}

/* submenu_runCursorHighlightState_8117CC4: no arguments; r0-r7, flags, lr pass through from the draw call. */
Next submenu_runCursorHighlightState_8117CC4(void) {
    run_cursor_highlight_state();
    RETURN_TO_CALLER();
}

/* ── object_resetSpriteScaleHandler_8117CCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_resetSpriteScaleHandler_8117CCC(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* object_resetSpriteScaleHandler_8117CCC: 08117CCC-08117CD4 THUMB, bn6f asm32.s:21223.
 * Forwards r5 to sprite_clearScaleCounterAndMakeUnscalable_804668A and returns to the
 * caller. The callee leaves r0-r7 and the flags, which the wrapper call keeps, and the
 * pop does not touch them.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void reset_sprite_scale_handler(S2008450 *sprite_scale_arg, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_resetSpriteScaleHandler_8117CCC(sprite_scale_arg,
                                                                                                  offset_or_mask);
}

/* Thin adapter. The original's pop {pc} returns to the entry LR, so save it before the
 * callee's bl overwrites LR, then restore it before returning. */
Next object_resetSpriteScaleHandler_8117CCC(void) {
    u32 return_addr = LR;
    reset_sprite_scale_handler(G(S2008450, R5), &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── submenu_drawCursorHighlight_8117CD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

Rec_unk_2037700 *submenu_get_state_block_ptr(void);
/* generated wrapper: submenu_getStateBlockPtr_81312F4 calls its typed function submenu_get_state_block_ptr directly (C values, no guest registers) */
static inline Rec_unk_2037700 *call_sub_81312F4(void) {
    return submenu_get_state_block_ptr();
}

void queue_two_sprite_pairs(u32 first_gfx, u32 tile, u32 position, u32 second_gfx);
/* generated wrapper: sprite_queueTwoSpritePairs_812068C calls its typed function queue_two_sprite_pairs directly (C values, no guest registers) */
static inline void call_sub_812068C(u32 first_gfx, u32 tile, u32 position, u32 second_gfx) {
    queue_two_sprite_pairs(first_gfx, tile, position, second_gfx);
}

enum {
    CURSOR_BASE_POSITION = 0xC08003,      /* packed sprite position of the cursor with no scroll */
    CURSOR_SCROLL_SHIFT = 19,             /* scroll value -> horizontal offset in the packed position */
    CURSOR_TILE_SELECTION_MATCH = 0x5140, /* tile variant when the selection matches the entry value */
    CURSOR_TILE_DEFAULT = 0x6140
};

/* Draws the submenu cursor highlight. The submenu data is sSubmenu, or the submenu
 * state block when submenu_isOpen_81355D8 does not report an open submenu. The cursor
 * slides horizontally with the scroll value, and its tile variant depends on whether
 * the byte Unk_17 equals EntryCount. */
void submenu_update_cursor(void) {
    SubMenu *submenu = &sSubmenu;
    if (!call_submenu_isOpen_81355D8()) {
        submenu = (SubMenu *)call_sub_81312F4();
    }

    u32 position = CURSOR_BASE_POSITION - (submenu->ScrollX << CURSOR_SCROLL_SHIFT);

    u32 cursor_index = submenu->Unk_17;
    u32 entry_count = submenu->EntryCount;
    u32 tile = (cursor_index == entry_count) ? CURSOR_TILE_SELECTION_MATCH : CURSOR_TILE_DEFAULT;

    call_sub_812068C(cursor_index, tile, position, entry_count);
}

Next submenu_drawCursorHighlight_8117CD4(void) {
    submenu_update_cursor();
    RETURN_TO_CALLER();
}

/* ── entity_setLookupEntryStateFromFlag_8117D10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_set_lookup_entry_state_entry *address;
    bool z;
} call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10
call_getStructFrom2008450_entity_setLookupEntryStateFromFlag_8117D10(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10){
        G(Rec_set_lookup_entry_state_entry, result.address), result.flagByte == 0};
}

/* values of the lookup entry's state byte, chosen by the caller's flag */
enum {
    ENTRY_STATE_FLAG_CLEAR = 0,
    ENTRY_STATE_FLAG_SET = 4,
};

/* Sets the state byte of the lookup entry for key according to whether flag is set.
 * Does nothing if the lookup finds no entry. */
void set_lookup_entry_state(u32 flag, u32 key) {
    call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10 found =
        call_getStructFrom2008450_entity_setLookupEntryStateFromFlag_8117D10(key);
    if (found.z) {
        return;
    }

    Rec_set_lookup_entry_state_entry *entry = found.address;
    u8 state = (flag == 0) ? ENTRY_STATE_FLAG_CLEAR : ENTRY_STATE_FLAG_SET;
    entry->unk_09 = state;
}

/* entity_setLookupEntryStateFromFlag_8117D10(r0 = flag, r1 = key) */
Next entity_setLookupEntryStateFromFlag_8117D10(void) {
    set_lookup_entry_state(R0, R1);
    RETURN_TO_CALLER();
}

/* ── objectStateDispatcher_8117D2C ── */
/* Run the update handler the object's state selects. The state byte is a byte
 * offset into a three-entry handler table (0, 4, 8). */

LinkPortraitPlacement init_link_portrait(S2008450 *portrait);
void dispatch_object_mode(S2008450 *object);
void reset_sprite_scale_object_resetSpriteScaleHandler_8117EC0(S2008450 *object, u32 *offset_or_mask);

enum { PORTRAIT_STATE_INIT = 0, STATE_RUN_MODE = 4, STATE_RESET_SPRITE_SCALE = 8 };

/* Pick and run the state handler for this object. The pointed-to values are
 * updated only where the chosen handler hands back a new one. */
static void run_object_state_handler(S2008450 *object, u32 *row_offset, u32 *entry_or_mask) {
    switch (object->CurState) {
    case PORTRAIT_STATE_INIT: {
        LinkPortraitPlacement portrait = init_link_portrait(object);
        *row_offset = portrait.rowOffset;
        *entry_or_mask = portrait.spriteEntry;
        dispatch_object_mode(object);
        break;
    }
    case STATE_RUN_MODE:
        dispatch_object_mode(object);
        break;
    case STATE_RESET_SPRITE_SCALE:
        reset_sprite_scale_object_resetSpriteScaleHandler_8117EC0(object, entry_or_mask);
        break;
    default: /* past the end of the handler table: not a valid state */
        break;
    }
}

/* objectStateDispatcher_8117D2C: 08117D2C-08117D4C THUMB
 *   inputs:  r5 lr
 *   outputs: r2 r3 (left by the handler)
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: - */
Next objectStateDispatcher_8117D2C(void) {
    u32 caller_return = LR; /* the handlers may overwrite LR */
    run_object_state_handler(G(S2008450, R5), &R2, &R3);
    LR = caller_return; /* restore the return address for the caller */
    RETURN_TO_CALLER();
}

/* ── battleObject_initDmgNumberCounter_8117D4C ── */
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
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
void dispatch_object_mode(S2008450 *object);

enum {
    PORTRAIT_GUI_SPRITE_ID = 0x61, /* entry of the GUI sprite table */
    PORTRAIT_SPRITE_BYTE3 = 0x80,  /* value for byte 3 of the GUI sprite */
    PORTRAIT_FIRST_ANIMATION = 5,  /* animation of portrait graphic 0 */
    PORTRAIT_OAM_PRIORITY = 2,
    PORTRAIT_SUB_RECORD_FIELD_A = 3, /* stored in field 0xA of the sprite sub-record */
    PORTRAIT_X = 0x78,
    PORTRAIT_FIRST_ROW_Y = 0x28,
    PORTRAIT_ROW_SPACING = 0x20,
    SPRITE_ENTRY_OFFSET_MASK = 0xF0 /* high nibble of the sprite offset byte: sub-entry offset in the object */
};

/* off_8117DB4: palette-VRAM base values (0x90, 0xC0) indexed by the player
 * slot.  byte_8117DC4: palette-bank numbers (2, 3, 4, 0), likewise indexed by
 * slot. */

/* Initialize and position one link/select portrait sprite.  Param1 picks the
 * portrait graphic and ListIndex is the player slot (0-3), one screen row per
 * slot. */
LinkPortraitPlacement init_link_portrait(S2008450 *portrait) {
    portrait->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(PORTRAIT_GUI_SPRITE_ID, A_unk_20251B0, (uintptr_t)portrait,
                                          PORTRAIT_SPRITE_BYTE3);

    u32 animation = portrait->Param1 + PORTRAIT_FIRST_ANIMATION;
    portrait->Animation = animation;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)portrait, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)portrait);
    set_sprite_no_shadow((ObjectHeader *)portrait);
    set_sprite_palette(0, (ObjectHeader *)portrait);
    set_sprite_priority_sprite_setPriority_8002E14(PORTRAIT_OAM_PRIORITY, (ObjectHeader *)portrait);

    slot_store_halfword_and_clear_field(off_8117DB4[portrait->ListIndex], portrait);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(byte_8117DC4[portrait->ListIndex],
                                                                     (ObjectHeader *)portrait, (uintptr_t)portrait);

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)portrait, PORTRAIT_SUB_RECORD_FIELD_A);

    LinkPortraitPlacement placement;
    placement.rowOffset = portrait->ListIndex * PORTRAIT_ROW_SPACING;
    set_sprite_coordinates(PORTRAIT_X, PORTRAIT_FIRST_ROW_Y + placement.rowOffset, (BattleObject *)portrait);
    placement.spriteEntry = (uintptr_t)portrait + (portrait->SpriteOffset & SPRITE_ENTRY_OFFSET_MASK);

    portrait->CurState = CUR_STATE_UPDATE;

    return placement;
}

/* battleObject_initDmgNumberCounter_8117D4C(r5 = sprite control block) -> r2 r3 */
Next battleObject_initDmgNumberCounter_8117D4C(void) {
    u32 saved_r4 = R4;
    LinkPortraitPlacement placement = init_link_portrait(G(S2008450, R5));
    R2 = placement.rowOffset;
    R3 = placement.spriteEntry;
    dispatch_object_mode(G(S2008450, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchModeHandler_8117DC8 ── */
SpriteUpdateResult update_submenu_sprites(S2008450 *r5);

/* Index into the mode handler table off_8117DDC. */
enum { MODE_UPDATE_SPRITES = 0 };

/* Run the handler for the object's current mode. */
void dispatch_object_mode(S2008450 *object) {
    switch (object->Param2) {
    case MODE_UPDATE_SPRITES:
        update_submenu_sprites(object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

Next battleObject_dispatchModeHandler_8117DC8(void) {
    u32 saved_r4 = R4;
    dispatch_object_mode(G(S2008450, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_updateSprites ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteUpdateResult battle_refresh_object_sprite(S2008450 *obj, SubMenu *owner);
SpriteUpdateResult update_sprite_animation_sprite_pickAnimByOwnerFacing_8117E60(S2008450 *sprite, SubMenu *owner);

/* The steps of the submenu: byte offsets into off_8117E00 (battle_refreshObjectSprite_8117E20 three times,
 * sprite_pickAnimByOwnerFacing_8117E60, battle_refreshObjectSprite_8117E20, sprite_pickAnimByOwnerFacing_8117E60 twice) */
enum {
    SUBMENU_STEP_REFRESH = 0,
    SUBMENU_STEP_REFRESH_2 = 4,
    SUBMENU_STEP_REFRESH_3 = 8,
    SUBMENU_STEP_FACING = 12,
    SUBMENU_STEP_REFRESH_4 = 16,
    SUBMENU_STEP_FACING_2 = 20,
    SUBMENU_STEP_FACING_3 = 24
};
enum { SUBMENU_MODE_SPRITE_ONLY = 8 };

/* One frame of a submenu sprite, as the submenu's step asks for it. Returns what the last sprite update leaves. */
SpriteUpdateResult update_submenu_sprites(S2008450 *sprite) {
    if (sSubmenu.JumpOffset01 == SUBMENU_MODE_SPRITE_ONLY) {
        return sprite_update_frame((ObjectHeader *)sprite);
    }
    switch (sSubmenu.JumpOffset02) {
    case SUBMENU_STEP_REFRESH:
    case SUBMENU_STEP_REFRESH_2:
    case SUBMENU_STEP_REFRESH_3:
    case SUBMENU_STEP_REFRESH_4:
        return battle_refresh_object_sprite(sprite, &sSubmenu);
    case SUBMENU_STEP_FACING:
    case SUBMENU_STEP_FACING_2:
    case SUBMENU_STEP_FACING_3:
        return update_sprite_animation_sprite_pickAnimByOwnerFacing_8117E60(sprite, &sSubmenu);
    default: /* no such step in the table */
        return (SpriteUpdateResult){0};
    }
}

Next submenu_updateSprites(void) {
    SpriteUpdateResult update = update_submenu_sprites(G(S2008450, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_refreshObjectSprite_8117E20 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    UNSELECTED_ANIMATION_OFFSET = 5 /* added to the base animation when the cursor is elsewhere */
};

/* battle_refreshObjectSprite_8117E20: 08117E20-08117E60 THUMB, bn6f asm32.s:20914
 *
 * Refreshes a battle object's sprite animation. The object's base animation id
 * is offset when its list index differs from the owner's cursor. When the id
 * differs from the one last applied, it is cached and the sprite's animation,
 * data, and shadow are reloaded. The sprite is then advanced one frame. */
SpriteUpdateResult battle_refresh_object_sprite(S2008450 *obj, SubMenu *owner) {
    u32 animation;

    if (owner->YesNoCursor == obj->ListIndex) {
        animation = obj->Param1;
    } else {
        animation = obj->Param1 + UNSELECTED_ANIMATION_OFFSET;
    }

    if (animation != obj->Animation) {
        obj->Animation = animation;
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, animation);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        set_sprite_no_shadow((ObjectHeader *)obj);
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

/* battle_refreshObjectSprite_8117E20(r5 = object, r7 = owner) -> r2, r3 */
Next battle_refreshObjectSprite_8117E20(void) {
    SpriteUpdateResult update = battle_refresh_object_sprite(G(S2008450, R5), G(SubMenu, R7));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_pickAnimByOwnerFacing_8117E60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    OWNER_STATE_PAIR1_FIRST = 2, /* first owner state whose key (state >> 1) is not 0 */
    OTHER_KEY_ANIM_OFFSET = 5    /* added when the owner's key differs from the sprite's */
};

/* Picks the sprite's animation index from its owner's state and reloads the
 * animation when the index changes, then runs the per-frame sprite update. */
SpriteUpdateResult update_sprite_animation_sprite_pickAnimByOwnerFacing_8117E60(S2008450 *sprite, SubMenu *owner) {
    ObjectHeader *header = (ObjectHeader *)sprite;
    u32 ownerState = owner->YesNoCursor;
    u32 anim = sprite->Param1;

    if ((ownerState >> 1) == sprite->ListIndex) {
        /* Matching key: add 1 unless the state is the first of pair 0 or pair 1. */
        if (ownerState != 0 && ownerState != OWNER_STATE_PAIR1_FIRST) {
            anim += 1;
        }
    } else {
        /* Other key: add 1 from pair 1 on with the owner flag set, then the offset. */
        if (ownerState >= OWNER_STATE_PAIR1_FIRST && owner->YesNoCursorCopy != 0) {
            anim += 1;
        }
        anim += OTHER_KEY_ANIM_OFFSET;
    }

    /* Reload only when the animation actually changes. */
    if (anim != sprite->Animation) {
        sprite->Animation = anim;
        set_sprite_animation_sprite_setAnimation(header, anim);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        set_sprite_no_shadow(header);
    }

    return sprite_update_frame(header);
}

/* sprite_pickAnimByOwnerFacing_8117E60(r5 = sprite, r7 = owner) -> r2, r3 as the sprite update leaves them */
Next sprite_pickAnimByOwnerFacing_8117E60(void) {
    SpriteUpdateResult update =
        update_sprite_animation_sprite_pickAnimByOwnerFacing_8117E60(G(S2008450, R5), G(SubMenu, R7));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_resetSpriteScaleHandler_8117EC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_resetSpriteScaleHandler_8117EC0(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Reset an object's sprite scale: the callee clears the scale counter and marks
 * the sprite unscalable. The callee's results (r0-r7 and flags) stay in place.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void reset_sprite_scale_object_resetSpriteScaleHandler_8117EC0(S2008450 *object, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_resetSpriteScaleHandler_8117EC0(object,
                                                                                                  offset_or_mask);
}

/* object_resetSpriteScaleHandler_8117EC0(r5 = object) */
Next object_resetSpriteScaleHandler_8117EC0(void) {
    reset_sprite_scale_object_resetSpriteScaleHandler_8117EC0(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}
