/*
 * menu/chip_folder_sprites.c
 * Sprites of the chip folder menu and of the trader and library lists.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_beastOutDispatch ── */
SpriteUpdateResult battleObject_initBeastOutSprite(S2008450 *obj, SubMenu *objParams);
SpriteUpdateResult sub_8118F14_forward(ObjectHeader *object);
void reset_sprite_scaling_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask);

/* CurState is a byte offset into the handler table. */
enum { STATE_INIT_SPRITE_battleObject_beastOutDispatch = 0, STATE_UPDATE_SPRITE = 4, STATE_RESET_SCALING = 8 };

/* Run the beast-out visual's handler for its current state. The two sprite states hand back
 * the palette record address and last sub-frame of their sprite update. */
static void dispatch_beast_out(S2008450 *object, u32 *paletteRecord, u32 *lastValue) {
    SpriteUpdateResult update;

    switch (object->CurState) {
    case STATE_INIT_SPRITE_battleObject_beastOutDispatch:
        update = battleObject_initBeastOutSprite(object, &sSubmenu);
        break;
    case STATE_UPDATE_SPRITE:
        update = sub_8118F14_forward((ObjectHeader *)object);
        break;
    case STATE_RESET_SCALING:
        reset_sprite_scaling_with_offset_or_mask(object, lastValue);
        return;
    default: /* past the handler table: out of domain */
        return;
    }
    *paletteRecord = update.palette_record;
    *lastValue = update.last_sub_frame;
}

Next battleObject_beastOutDispatch(void) {
    dispatch_beast_out(G(S2008450, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOutSprite_8118EA8 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjWindowModeResult set_obj_window_mode(ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult sub_8118F14_forward(ObjectHeader *object);

enum {
    BEAST_OUT_GUI_SPRITE = 0x17, /* entry of the GUI sprite table */
    BEAST_OUT_GUI_SPRITE_BYTE3_battleObject_initBeastOutSprite_8118EA8 =
        0x80, /* value for byte 3 of the new GUI sprite */
    BEAST_OUT_SPRITE_PRIORITY_battleObject_initBeastOutSprite_8118EA8 = 0,
    BEAST_OUT_SLOT_HALFWORD = 0x220, /* halfword stored in the sprite's slot */
    BEAST_OUT_SUB_RECORD_FIELD_A_battleObject_initBeastOutSprite_8118EA8 = 4,
    BEAST_OUT_PALETTE_BANK_battleObject_initBeastOutSprite_8118EA8 = 4,
    BEAST_OUT_PALETTE = 0
};

/* Set up the beast-out sprite of a battle object and run its first sprite update.
 * The animation index in the parameters also picks the sprite's coordinates. */
SpriteUpdateResult battleObject_initBeastOutSprite(S2008450 *obj, SubMenu *objParams) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(BEAST_OUT_GUI_SPRITE, A_unk_20226F0, (uintptr_t)obj,
                                          BEAST_OUT_GUI_SPRITE_BYTE3_battleObject_initBeastOutSprite_8118EA8);

    set_sprite_animation_sprite_setAnimation(header, objParams->FrameCounter);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    set_sprite_priority_sprite_setPriority_8002E14(BEAST_OUT_SPRITE_PRIORITY_battleObject_initBeastOutSprite_8118EA8,
                                                   header);
    slot_store_halfword_and_clear_field(BEAST_OUT_SLOT_HALFWORD, obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(
        header, BEAST_OUT_SUB_RECORD_FIELD_A_battleObject_initBeastOutSprite_8118EA8);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(
        BEAST_OUT_PALETTE_BANK_battleObject_initBeastOutSprite_8118EA8, header, (uintptr_t)obj);
    set_sprite_palette(BEAST_OUT_PALETTE, header);
    set_obj_window_mode(header);
    obj->CurState = CUR_STATE_UPDATE;

    /* Re-read the animation index: the calls above may have changed memory. */
    const Rec_byte_8118F0C *coords = &byte_8118F0C[objParams->FrameCounter];
    set_sprite_coordinates(coords->unk_00, coords->unk_01, (BattleObject *)obj);

    return sub_8118F14_forward(header);
}

/* Thin adapter: the final sprite update's palette record and last sub-frame are the results. */
Next battleObject_initBeastOutSprite_8118EA8(void) {
    u32 object = R5;
    SpriteUpdateResult update = battleObject_initBeastOutSprite(G(S2008450, R5), G(SubMenu, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_updateWrapper_8118F14 ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Run the per-frame sprite update on the object and hand back what it reports. */
SpriteUpdateResult sub_8118F14_forward(ObjectHeader *object) {
    return sprite_update_frame(object);
}

Next sprite_updateWrapper_8118F14(void) {
    SpriteUpdateResult update = sub_8118F14_forward(G(ObjectHeader, R5));

    R2 = update.palette_record;
    R3 = update.last_sub_frame;

    RETURN_TO_CALLER();
}

/* ── sprite_resetScaling ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaling(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Reset a sprite's scaling by clearing its scale counter and making it unscalable.
 * The original is a tail-style wrapper: it calls the clear routine and returns.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void reset_sprite_scaling_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaling(sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void reset_sprite_scaling(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    reset_sprite_scaling_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_resetScaling(r5 = sprite) -> returns to the caller in lr */
Next sprite_resetScaling(void) {
    u32 return_addr = LR; /* caller's return address, restored below */
    reset_sprite_scaling_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sub_8118F24 ── */
SpriteUpdateResult init_battle_sprite(S2008450 *sprite);
u32 update_sprite_sprite_dispatchUpdate_8118FC0(const S2008450 *sprite, BattleObject *object, ObjectHeader *header,
                                                u32 object_address);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void reset_sprite_scale(S2008450 *sprite, u32 *offset_or_mask);

/* Per-frame update of a sprite of the battle menu.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
static SpriteUpdateResult update_battle_menu_sprite(BattleObject *object, SpriteUpdateResult update) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = init_battle_sprite(sprite);
        break;
    case CUR_STATE_UPDATE:
        update_sprite_sprite_dispatchUpdate_8118FC0(sprite, object, (ObjectHeader *)object, (uintptr_t)object);
        update = sprite_update_frame((ObjectHeader *)object);
        break;
    case CUR_STATE_DESTROY:
        reset_sprite_scale(sprite, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* sub_8118F24(r5 = object, r2, r3) -> r2, r3 */
Next sub_8118F24(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_battle_menu_sprite(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_initBattle_8118F44 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
void set_sub_entry_palette_bank(ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
u32 update_sprite_sprite_dispatchUpdate_8118FC0(const S2008450 *sprite, BattleObject *object, ObjectHeader *header,
                                                u32 object_address);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    GUI_SPRITE_FLAGS_sprite_initBattle_8118F44 = 0x23, /* active, visible, and the GUI bit */
    GUI_SPRITE_ID_sprite_initBattle_8118F44 = 8,
    GUI_SPRITE_PRIORITY_sprite_initBattle_8118F44 = 2,
    GUI_SPRITE_SUB_FIELD = 4,
    GUI_SPRITE_STATE_RUNNING = 4
};

/* A pair of byte_8118FA4: where a sprite of this kind stands. */
typedef struct {
    u16 X, Y;
} SpritePlace;

/* Set up the sprite of a GUI object: its graphics, its animation (Param1), its place (Param2)
 * and the first update. */
SpriteUpdateResult init_battle_sprite(S2008450 *sprite) {
    ObjectHeader *header = (ObjectHeader *)sprite;
    const SpritePlace *place = &((const SpritePlace *)byte_8118FA4)[sprite->Param2];

    sprite->Flags = GUI_SPRITE_FLAGS_sprite_initBattle_8118F44;
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID_sprite_initBattle_8118F44, A_unk_201E284, (uintptr_t)sprite, 0);
    sprite->Animation = sprite->Param1;
    set_sprite_animation_sprite_setAnimation(header, sprite->Param1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY_sprite_initBattle_8118F44, header);
    slot_store_halfword_and_clear_field(0, sprite);
    set_sub_entry_palette_bank(header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, GUI_SPRITE_SUB_FIELD);

    set_sprite_coordinates(place->X, place->Y, (BattleObject *)sprite);
    sprite->CurState = GUI_SPRITE_STATE_RUNNING;
    update_sprite_sprite_dispatchUpdate_8118FC0(sprite, (BattleObject *)sprite, header, (uintptr_t)sprite);
    return sprite_update_frame(header);
}

/* sprite_initBattle_8118F44(r5 = GUI object) -> r2, r3 */
Next sprite_initBattle_8118F44(void) {
    SpriteUpdateResult update = init_battle_sprite(G(S2008450, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchUpdate_8118FC0 ── */
void nullsub_8118FE0_body(void);
void tick_state_and_refresh_animation(BattleObject *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { HANDLER_NONE = 0, HANDLER_TICK_BATTLE_OBJECT = 1 };

/* Run the update handler chosen by the sprite's dispatch index (byte 6).
 * Returns the address of the object whose sprite is to be updated next:
 * the handler may move on to a different one. */
u32 update_sprite_sprite_dispatchUpdate_8118FC0(const S2008450 *sprite, BattleObject *object, ObjectHeader *header,
                                                u32 object_address) {
    switch (sprite->Param3) {
    case HANDLER_NONE:
        nullsub_8118FE0_body();
        break;
    case HANDLER_TICK_BATTLE_OBJECT:
        tick_state_and_refresh_animation(object);
        break;
    default: /* past the end of the two-entry handler table: out of domain */
        break;
    }
    return object_address;
}

/* sprite_dispatchUpdate_8118FC0(r5 = sprite) -> r2 r3 r5 r10 r11
 * The return address is saved first because the calls below overwrite LR. */
Next sprite_dispatchUpdate_8118FC0(void) {
    u32 return_address = LR;
    R5 = update_sprite_sprite_dispatchUpdate_8118FC0(G(S2008450, R5), G(BattleObject, R5), G(ObjectHeader, R5), R5);
    SpriteUpdateResult update = sprite_update_frame(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── nullsub_8118FE0 ── */
/* nullsub_8118FE0: a do-nothing routine. Its only job is to return to the caller
 * (the original pushes LR and pops it straight back into PC). Nothing is read,
 * written, or changed, so there is no state to pass in or out. */
void nullsub_8118FE0_body(void) {
}

/* nullsub_8118FE0: 08118FE0-08118FE4 THUMB, bn6f asm32.s:23515
 *   inputs:  lr
 *   outputs: -
 *   clobbers: -
 *   preserved: - */
Next nullsub_8118FE0(void) {
    nullsub_8118FE0_body();
    RETURN_TO_CALLER();
}

/* ── battleObject_tickStateAndRefreshAnim_8118FE4 ── */
void do_battle_event_script(Rec_do_battle_event_script_object *object);
void queue_oam_row_of_8(Rec_queue_oam_row_of_8_object *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sub_entry_palette_bank(ObjectHeader *object);

/* The actions of the object: byte offsets into off_8119010 (battle_dispatchEventScript_8119018,
 * sprite_queueOamRowOf8_8119084) */
enum { ACTION_EVENT_SCRIPT = 0, ACTION_DRAW_ROW = 4 };

/* Run the object's action. When that asks for another animation, load it. */
void tick_state_and_refresh_animation(BattleObject *object) {
    switch (object->CurAction) {
    case ACTION_EVENT_SCRIPT:
        do_battle_event_script((Rec_do_battle_event_script_object *)object);
        break;
    case ACTION_DRAW_ROW:
        queue_oam_row_of_8((Rec_queue_oam_row_of_8_object *)object);
        break;
    default: /* no such entry in the table */
        break;
    }
    if (object->Param1 == object->DirectionAngle) { /* the animation that is wanted, and the one that is loaded */
        return;
    }
    object->DirectionAngle = object->Param1;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, object->Param1);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    set_sub_entry_palette_bank((ObjectHeader *)object);
}

Next battleObject_tickStateAndRefreshAnim_8118FE4(void) {
    tick_state_and_refresh_animation(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchEventScript_8119018 ── */
u32 battle_getPlayerCurState(u32 playerIndex);
u8 *lookup_table_entry(u32 index);
RenderedText render_script_to_buffer(u8 *script, u32 buffer, u32 vramDest, u32 width, u32 height, u32 glyphTiles,
                                     u32 fontOffset);

enum {
    OBJECT_STATE_EVENT_SCRIPT = 4, /* value the object takes while its event script is dispatched */
    FIRST_SCRIPT_LIST_INDEX = 7,   /* list index of the object that uses the first script slot */
    SCRIPT_TEXT_WIDTH = 8,
    SCRIPT_TEXT_HEIGHT = 1,
    SCRIPT_FONT_OFFSET = 0
};

/* Dispatch a battle event script for the given object: mark the object, pick the
 * slot's text buffer and VRAM destination from its list index, look up the text
 * script from the player's current state, and render it. */
void do_battle_event_script(Rec_do_battle_event_script_object *object) {
    object->unk_09 = OBJECT_STATE_EVENT_SCRIPT;

    u32 slot = object->unk_03 - FIRST_SCRIPT_LIST_INDEX;
    u32 textBuffer = off_811905C[slot];
    u32 vramDest = byte_811906C[slot];

    u32 playerState = battle_getPlayerCurState(slot);
    u8 *script = lookup_table_entry(playerState >> 4);

    render_script_to_buffer(script, textBuffer, vramDest, SCRIPT_TEXT_WIDTH, SCRIPT_TEXT_HEIGHT, A_dword_86B7AE0,
                            SCRIPT_FONT_OFFSET);
}

/* battle_dispatchEventScript_8119018(r5 = battle object ptr) */
Next battle_dispatchEventScript_8119018(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    do_battle_event_script(G(Rec_do_battle_event_script_object, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamRowOf8_8119084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

/* A row of eight 8x16 sprites, drawn left to right. */
#define ROW_SPRITE_COUNT     8
#define ROW_SPRITE_X_STEP    (8u << 16) /* 8 pixels right (X lives in the upper halfword, attr1) */
#define ROW_SPRITE_TILE_STEP 2          /* each 8x16 sprite uses two tiles */
#define ROW_FIRST_VARIANT    7          /* value of the object's byte 3 that selects row 0 */
#define ROW_TABLE_ENTRY_SIZE 4          /* bytes per row in the position and tile tables */
#define ROW_LIST_POSITION    5          /* OAM list position of every sprite in the row */

/* Queue the row of sprites chosen by the byte at object+3 (7, 8 or 9).
 * Each variant has its own screen position and starting tile. */
void queue_oam_row_of_8(Rec_queue_oam_row_of_8_object *object) {
    u32 table_offset = (object->unk_03 - ROW_FIRST_VARIANT) * ROW_TABLE_ENTRY_SIZE;
    u32 attr2 = byte_81190CC[table_offset / sizeof(*byte_81190CC)];  /* tile, priority and palette */
    u32 attr01 = byte_81190B8[table_offset / sizeof(*byte_81190B8)]; /* shape, Y and X */

    for (int i = 0; i < ROW_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, ROW_LIST_POSITION);
        attr01 += ROW_SPRITE_X_STEP;
        attr2 += ROW_SPRITE_TILE_STEP;
    }
}

/* sprite_queueOamRowOf8_8119084(r5 = object); r5 is left unchanged */
Next sprite_queueOamRowOf8_8119084(void) {
    queue_oam_row_of_8(G(Rec_queue_oam_row_of_8_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_resetScaleAndMakeUnscalable_81190D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A(S2008450 *scale_counter_addr,
                                                                          u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* sprite_resetScaleAndMakeUnscalable_81190D8: clear a sprite's scale counter and mark it unscalable.
 *
 * The original is a bare tail-call stub: it forwards the sprite object
 * pointer in r5 to sprite_clearScaleCounterAndMakeUnscalable_804668A and
 * returns immediately. Everything the caller sees afterwards (r2, r3, the
 * flags, and the untouched r4/r5/r6/r7) is simply whatever that callee
 * leaves behind, so the wrapper's execution of the callee already puts the
 * guest registers in their final state and the adapter has nothing to copy. */

/* Forward the object pointer to the scale-reset routine. The generated
 * wrapper runs the callee in place, leaving its register results (r2, r3,
 * ...) and flags exactly as the original tail call does.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void reset_sprite_scale(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A(sprite, offset_or_mask);
}

/* sprite_resetScaleAndMakeUnscalable_81190D8(r5 = sprite object pointer) */
Next sprite_resetScaleAndMakeUnscalable_81190D8(void) {
    reset_sprite_scale(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteBankFromIndexTable_81190E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_sub_81190E0(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

enum { BITS_PER_BYTE_sprite_setPaletteBankFromIndexTable_81190E0 = 8, BITS_PER_WORD = 32 };

/* Look up the object's palette bank word in the table at off_81190F4 and apply
 * it to the object's sprite sub-entry. The object's Param1 byte is the byte
 * offset of the word in the table. */

/* sprite_setPaletteBankFromIndexTable_81190E0(object) */
void set_sub_entry_palette_bank(ObjectHeader *object) {
    u8 table_offset = ((S2008450 *)object)->Param1;
    u32 palette_bank = off_81190F4[table_offset / sizeof(u32)];
    u32 rotation = (table_offset % sizeof(u32)) * BITS_PER_BYTE_sprite_setPaletteBankFromIndexTable_81190E0;

    /* A word load from an unaligned offset yields the aligned word rotated right. */
    if (rotation != 0) {
        palette_bank = (palette_bank >> rotation) | (palette_bank << (BITS_PER_WORD - rotation));
    }

    call_sprite_setSubEntryPaletteBank_800304A_sub_81190E0(palette_bank, object);
}

Next sprite_setPaletteBankFromIndexTable_81190E0(void) {
    set_sub_entry_palette_bank(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_testFrameParamsMaskC0_81190F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    ObjectHeader *entry_addr;
    bool z;
} call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8
call_getStructFrom2008450_sprite_testFrameParamsMaskC0_81190F8(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8){((ObjectHeader *)result.address),
                                                                                   result.flagByte == 0};
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sprite_testFrameParamsMaskC0_81190F8(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* Result of the frame-parameter test: flag is 1 when the frame attribute bits (0xC0) are set.
 * preserved_arg is the caller's value, passed through unchanged (the original restores it with pop). */

#define FRAME_PARAM_MASK_C0 0xC0u

/* Looks up the struct for lookup_key. If it exists, reads its frame parameters and checks the
 * 0xC0 attribute bits. Returns 1 when that check passes, else 0. */
frame_mask_result test_frame_params_mask_c0(u32 lookup_key, u32 preserved_arg) {
    frame_mask_result res;
    u32 found = 0;

    call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8 lookup =
        call_getStructFrom2008450_sprite_testFrameParamsMaskC0_81190F8(lookup_key);
    if (!lookup.z) {
        /* The entry's address is the object whose frame parameters are read. */
        u32 params = call_sprite_getFrameParameters_sprite_testFrameParamsMaskC0_81190F8(lookup.entry_addr);
        if ((params & FRAME_PARAM_MASK_C0) != 0) {
            found = 1;
        }
    }

    res.flag = found;
    res.preserved_arg = preserved_arg; /* returned unchanged on every path */
    return res;
}

/* sprite_testFrameParamsMaskC0_81190F8(first argument = lookup key, second argument preserved) -> nz */
Next sprite_testFrameParamsMaskC0_81190F8(void) {
    frame_mask_result res = test_frame_params_mask_c0(R0, R5);
    R5 = res.preserved_arg;
    SET_FLAGS_NZ(res.flag);
    RETURN_TO_CALLER();
}

/* ── struct2008450_setByte8To8IfInUse_8119118 ── */
enum {
    /* written to the byte at +8 of every entry that is in use */
    ENTRY_PRESENT_STATE = 8
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_sub_8119118_address *address;
    bool z;
} call_getStructFrom2008450_result_sub_8119118;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_8119118 call_getStructFrom2008450_sub_8119118(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_8119118){
        G(Rec_getStructFrom2008450_result_sub_8119118_address, result.address), result.flagByte == 0};
}

/* Set the byte at +8 of the struct array entry, but only if the entry is in use. */
void update_entry_if_present(u32 entryId) {
    call_getStructFrom2008450_result_sub_8119118 entry = call_getStructFrom2008450_sub_8119118(entryId);

    if (!entry.z) {
        entry.address->unk_08 = ENTRY_PRESENT_STATE;
    }
}

Next struct2008450_setByte8To8IfInUse_8119118(void) {
    update_entry_if_present(R0);
    RETURN_TO_CALLER();
}

/* ── npc_StateModeDispatcher_8119364 ── */
void init_panel_sprite(S2008450 *sprite);
void dispatch_sprite_action(S2008450 *sprite);
void clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804_with_offset_or_mask(S2008450 *sprite,
                                                                                        u32 *offset_or_mask);

/* Handler selected by the NPC's mode byte: a byte offset into the handler table. */
enum { MODE_INIT_SPRITE = 0, MODE_UPDATE_SPRITE = 4, MODE_CLEAR_SPRITE_SCALE = 8 };

/* Run the handler for the NPC's current mode.
 * offset_or_mask is set from the last clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804 call; it stays as it is when there is none. */
static void dispatch_npc_state(S2008450 *npc, u32 *offset_or_mask) {
    switch (npc->CurState) {
    case MODE_INIT_SPRITE:
        init_panel_sprite(npc);
        break;
    case MODE_UPDATE_SPRITE:
        dispatch_sprite_action(npc);
        break;
    case MODE_CLEAR_SPRITE_SCALE:
        clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804_with_offset_or_mask(npc, offset_or_mask);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

/* npc_StateModeDispatcher_8119364: r5 = NPC object, lr = return address.
 * A handler may clobber LR, so save the return address first and restore it
 * before returning, as the original's pop {pc} does. */
Next npc_StateModeDispatcher_8119364(void) {
    u32 return_addr = LR;
    dispatch_npc_state(G(S2008450, R5), &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spriteInit_8119384 ── */
void clear_object_tile_sheets(S2008450 *object);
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
void object_write_substruct_field30(u32 sprite_flags4, ObjectHeader *object);
void dispatch_sprite_action(S2008450 *sprite);

enum {
    PANEL_SPRITE_WINDOW = 0, /* S2008450.Param1: the sprite that also fills the panel's tiles */
    PANEL_SPRITE_CURSOR = 1,
    PANEL_SPRITE_SKIP_INTRO = 0x10, /* bit of Param1: start in the second phase */
    PANEL_SPRITE_GFX_FLAGS = 0x80,
    PANEL_SPRITE_STATE_RUN = 4,
    PANEL_SPRITE_NONE = 0xFF, /* nothing shown or counted yet */
    PANEL_SPRITE_CURSOR_FLAGS = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20,
    PANEL_SPRITE_FLAGS = 0x83 /* as the cursor's, but with 0x80 (keep the palette) for 0x20 */
};

/* First frame of a sprite of the list panels: load what the tables have for its kind (Param1) and its panel (Param2),
 * then run its first action. */
void init_panel_sprite(S2008450 *sprite) {
    ObjectHeader *header = (ObjectHeader *)sprite;

    if (sprite->Param1 & PANEL_SPRITE_SKIP_INTRO) {
        sprite->Param1 &= ~PANEL_SPRITE_SKIP_INTRO;
        sprite->CurPhase = 1;
    }
    u32 kind = sprite->Param1;
    u32 panel = sprite->Param2;

    sprite->Flags = kind == PANEL_SPRITE_CURSOR ? PANEL_SPRITE_CURSOR_FLAGS : PANEL_SPRITE_FLAGS;
    if (kind == PANEL_SPRITE_WINDOW) {
        clear_object_tile_sheets(sprite);
    }
    init_gui_sprite_initGuiSprite_8002770(dword_8119624[kind], off_81191B4[panel][kind], (uintptr_t)sprite,
                                          PANEL_SPRITE_GFX_FLAGS);
    set_sprite_animation_sprite_setAnimation(header, dword_811963C[kind]);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(off_8119208[panel][kind], header);
    slot_store_halfword_and_clear_field(((const u32 *)off_8119128[panel])[kind], sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(off_8119170[panel][kind], header,
                                                                     (uintptr_t)sprite);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, off_8119228[panel][kind]);
    if (kind == PANEL_SPRITE_WINDOW) {
        object_write_substruct_field30(off_811924C[panel], header);
    }

    sprite->CurState = PANEL_SPRITE_STATE_RUN;
    sprite->Unk_10 = PANEL_SPRITE_NONE;
    sprite->AnimationLoaded = PANEL_SPRITE_NONE;
    sprite->Radius = PANEL_SPRITE_NONE;
    sprite->Unk_13 = 0;
    dispatch_sprite_action(sprite);
}

Next battle_spriteInit_8119384(void) {
    u32 sprite = R5;
    init_panel_sprite(G(S2008450, sprite));
    R5 = sprite;
    RETURN_TO_CALLER();
}

/* ── chipPanel_renderChipGfxAndText_8119438 ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
u32 get_chip_field_1a_or_table_lookup(u32 which_chip);
u32 chip_scale_or_raw(u32 chip_id);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
void clear_object_tile_sheets(S2008450 *object);
u32 draw_number_digits(u32 value, u32 panel_base, u32 saved_context);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* A chip's record, the members that its panel shows */
typedef struct {
    u8 pad_00[6];
    u8 Element; /* 0x06 */
    u8 pad_07[2];
    u8 Flags; /* 0x09 */
    u8 pad_0A[0x10];
    u16 AttackPower; /* 0x1A */
    u8 pad_1C[8];
    u32 Picture;        /* 0x24: address of the tiles */
    u32 PicturePalette; /* 0x28: address of the colours */
} PanelChipData;

enum {
    PANEL_CHIP_FLAG_HAS_POWER = 0x02,
    PANEL_CHIP_FLAG_UNKNOWN_POWER = 0x10, /* shown as question marks */
    HIGHEST_PLAIN_POWER = 1000,           /* the power of a higher number is worked out */
    UNKNOWN_POWER_DIGITS = 0xAAAA
};
/* The tiles of a panel in the video memory, and what goes where */
enum {
    PANEL_TILES_SIZE = 0x800,
    PICTURE_ROWS = 6,
    PICTURE_ROW_SIZE = 0xE0,
    TILE_ROW_SIZE = 0x100,
    TILE_SIZE = 0x20,
    PANEL_CODE_OFFSET = 0x800,
    PANEL_CODE_SIZE = 0x40,
    PANEL_ELEMENT_OFFSET = 0x840,
    PANEL_ELEMENT_SIZE = 0x80,
    PANEL_POWER_OFFSET = 0x8C0,
    PANEL_POWER_SIZE = 0x100,
    PALETTE_SIZE = 0x20,
    PALETTE_WORDS = PALETTE_SIZE / 4
};
enum { DESCRIPTIONS_PER_ARCHIVE = 0x100, DESCRIPTION_COLUMNS = 0x0A, DESCRIPTION_ROWS = 3 };
/* The submenu in which the power comes from the folder's own table */
enum { POWER_TABLE_SUBMENU = 0x18, POWER_TABLE_SUBMENU_STEP = 0x1C };

static u32 panel_tile_address(u32 tile) {
    return A_vObjectTiles + tile * TILE_SIZE;
}

static void load_panel_palette(u32 source, const u8 *palette_number) {
    copy_words_CopyWords(source, (uintptr_t)&byte_3001550[*palette_number * PALETTE_WORDS], PALETTE_SIZE);
}

/* The power that the panel shows. */
static u32 shown_attack_power(const S2008450 *panel, const PanelChipData *chip) {
    if (chip->AttackPower <= HIGHEST_PLAIN_POWER) {
        return chip->AttackPower;
    }
    if (panel->CurPhase != 0 && sSubmenu.idx_00 == POWER_TABLE_SUBMENU &&
        sSubmenu.JumpOffset01 == POWER_TABLE_SUBMENU_STEP) {
        return get_chip_field_1a_or_table_lookup(panel->ChipIndex);
    }
    return chip_scale_or_raw(panel->ChipIndex);
}

/* Draw the panel of a chip: its picture, code, element, power and description. Without a chip, the panel is empty. */
void render_chip_gfx_and_text(S2008450 *panel) {
    u32 chip_id = panel->ChipIndex;
    const PanelChipData *chip = NULL;
    if (chip_id != 0) {
        chip = (const PanelChipData *)chip_data_ptr_getChip8021DA8(chip_id).addr;
    }
    if (chip == NULL || chip->Picture == 0) {
        clear_object_tile_sheets(panel);
        return;
    }

    u32 panel_kind = panel->Param2;
    u32 tiles = panel_tile_address(off_8119128[panel_kind]->HeaderTile);
    zero_fill_by_eight_words(tiles, PANEL_TILES_SIZE);
    for (u32 row = 0; row < PICTURE_ROWS; row++) {
        queue_eight_word_transfer(chip->Picture + row * PICTURE_ROW_SIZE, tiles + row * TILE_ROW_SIZE,
                                  PICTURE_ROW_SIZE);
    }
    load_panel_palette(chip->PicturePalette, off_8119170[panel_kind]);

    queue_eight_word_transfer(A_chipPanelGfxTable_86E2E98 + panel->Animation * PANEL_CODE_SIZE,
                              tiles + PANEL_CODE_OFFSET, PANEL_CODE_SIZE);
    load_panel_palette(A_chipPanelGfxRows_86E587C, off_8119304[panel_kind]);

    queue_eight_word_transfer(A_dword_86E3B9C + chip->Element * PANEL_ELEMENT_SIZE, tiles + PANEL_ELEMENT_OFFSET,
                              PANEL_ELEMENT_SIZE);
    load_panel_palette(A_dword_86E43DC, off_8119330[panel_kind]);

    if (chip->Flags & PANEL_CHIP_FLAG_UNKNOWN_POWER) {
        draw_number_digits(UNKNOWN_POWER_DIGITS, tiles, 0);
    } else if (chip->Flags & PANEL_CHIP_FLAG_HAS_POWER) {
        draw_number_digits(shown_attack_power(panel, chip), tiles, 0);
    } else {
        zero_fill_by_eight_words(tiles + PANEL_POWER_OFFSET, PANEL_POWER_SIZE);
    }

    render_text_entry(chip_id < DESCRIPTIONS_PER_ARCHIVE ? chip_descriptions_first : chip_descriptions_second,
                      chip_id % DESCRIPTIONS_PER_ARCHIVE, dword_811919C[panel_kind],
                      panel_tile_address(off_8119128[panel_kind]->BodyTile), DESCRIPTION_COLUMNS, DESCRIPTION_ROWS,
                      A_textFontGlyphTiles_86A5D60, 0);
}

Next chipPanel_renderChipGfxAndText_8119438(void) {
    render_chip_gfx_and_text(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── chipPanel_drawNumberDigits_8119594 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8119594(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

#define NUM_BUF_OFFSET    0x8C0 /* no struct: chip panel number buffer */
#define NUM_BUF_SIZE      0xC0
#define GLYPH_SIZE        0x40
#define NUM_SPECIAL_VALUE 0xAAAA
#define NUM_DIGIT_SLOTS   3
#define BCD_DIGIT_MASK    0xF

/* Clear the number buffer and draw right-aligned digit glyphs. */
u32 draw_number_digits(u32 value, u32 panel_base, u32 saved_context) {
    u32 buffer = panel_base + NUM_BUF_OFFSET;
    u32 dest = buffer + NUM_BUF_SIZE;
    u32 packed_digits;
    s32 digit_count;

    call_ZeroFillByEightWords_sub_8119594(buffer, NUM_BUF_SIZE);

    if (value == NUM_SPECIAL_VALUE) {
        /* Draw the special glyph in all three slots. */
        packed_digits = value;
        digit_count = NUM_DIGIT_SLOTS;
    } else {
        packed_digits = call_memory_bcdConvert(value);
        digit_count = call_countHexDigits_8000C5C(packed_digits);
    }

    /* Start with the least significant digit and work left. */
    do {
        u32 digit = packed_digits & BCD_DIGIT_MASK;
        packed_digits >>= 4;

        u32 glyph = A_battleNumberDigitTiles_86E411C + digit * GLYPH_SIZE;
        call_CopyByEightWords(glyph, dest, GLYPH_SIZE);
        dest -= GLYPH_SIZE;
    } while (--digit_count > 0);

    return saved_context;
}

/* chipPanel_drawNumberDigits_8119594(r0 = value, r1 = panel base) -> r5 unchanged */
Next chipPanel_drawNumberDigits_8119594(void) {
    R5 = draw_number_digits(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── clearObjectTileBlocks_81195E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

enum { HEADER_TILES_BYTES = 0xA00, BODY_TILES_BYTES = 0x780 };

/* The tile record of the object, selected by its second parameter byte. */
static ObjectTileRecord *object_tile_record(S2008450 *object) {

    return off_8119128[object->Param2];
}

/* Address of a tile (32 bytes each) in vObjectTiles. */
static u32 object_tile_address(u32 tile_index) {
    return (tile_index << 5) + A_vObjectTiles;
}

/* Clear the object's header tile block, then its body tile block. The record
 * is looked up again after the first clear, as the original does. */
void clear_object_tile_sheets(S2008450 *object) {
    call_ZeroFillByEightWords(object_tile_address(object_tile_record(object)->HeaderTile), HEADER_TILES_BYTES);
    call_ZeroFillByEightWords(object_tile_address(object_tile_record(object)->BodyTile), BODY_TILES_BYTES);
}

/* clearObjectTileBlocks_81195E4(r5 = object) -> none. Clears the object's tile sheets.
 * The fill wrappers overwrite r0 with their address argument, but the original
 * saves and restores r0 around each call, so r0 is put back on exit. */
Next clearObjectTileBlocks_81195E4(void) {
    u32 entry_r0 = R0;
    clear_object_tile_sheets(G(S2008450, R5));
    R0 = entry_r0;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSpriteAction_81196A0 ── */
void submenu_dispatchByCurAction(S2008450 *panel, bool keep_target);
u32 npc_dispatch_state_handler(OverworldNPCObject *npc, u32 object_address);
void null_stub_8119800(void);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* What the sprite is: indices of off_81196B8 (submenu_dispatchByCurAction_81196C4, npc_dispatchStateHandler_811979C,
 * nullStub_8119800) */
enum { PANEL_KIND_CHIP = 0, PANEL_KIND_NPC = 1, PANEL_KIND_STILL = 2 };

/* One frame of a sprite of the chip panel: run what belongs to its kind and update the sprite. */
void dispatch_sprite_action(S2008450 *sprite) {
    switch (sprite->Param1) {
    case PANEL_KIND_CHIP:
        submenu_dispatchByCurAction(sprite, true); /* the index of the kind, 0, set the zero flag */
        break;
    case PANEL_KIND_NPC:
        npc_dispatch_state_handler((OverworldNPCObject *)sprite, (uintptr_t)sprite);
        break;
    case PANEL_KIND_STILL:
        null_stub_8119800();
        break;
    default: /* no such kind in the table */
        break;
    }
    sprite_update_frame((ObjectHeader *)sprite);
}

Next battle_dispatchSpriteAction_81196A0(void) {
    dispatch_sprite_action(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByCurAction_81196C4 ── */
void sync_panel_chip(S2008450 *panel, bool keep_target);
void init_scaled_sprite(S2008450 *sprite, u32 sprite_addr);
void clear_busy_flag_and_set_mode(S2008450 *submenu);
void npc_stepChainSetState0x10(S2008450 *panel);
void sprite_zoom_shrink_step(S2008450 *sprite);
void set_sprite_unk0x2c_from_loader(S2008450 *sprite);

/* The actions of a chip panel: byte offsets into off_81196DC (submenu_updatePanelChipInfoIfDirty_81196F0,
 * sprite_setupScaledSprite_8119730, submenu_clearBusyFlagAndSetMode_811974C, npc_stepChainSetState0x10_811975C,
 * sprite_stepZoomShrinkOut_811976C) */
enum {
    PANEL_ACTION_REDRAW = 0,
    PANEL_ACTION_START_ZOOM = 4,
    PANEL_ACTION_CLEAR_BUSY = 8,
    PANEL_ACTION_STEP_CHAIN = 12,
    PANEL_ACTION_ZOOM_OUT = 16
};

/* Run the action of a chip panel, then set which tiles its sprite uses. keep_target: see sync_panel_chip. */
void submenu_dispatchByCurAction(S2008450 *panel, bool keep_target) {
    switch (panel->CurAction) {
    case PANEL_ACTION_REDRAW:
        sync_panel_chip(panel, keep_target);
        break;
    case PANEL_ACTION_START_ZOOM:
        init_scaled_sprite(panel, (uintptr_t)panel);
        break;
    case PANEL_ACTION_CLEAR_BUSY:
        clear_busy_flag_and_set_mode(panel);
        break;
    case PANEL_ACTION_STEP_CHAIN:
        npc_stepChainSetState0x10(panel);
        break;
    case PANEL_ACTION_ZOOM_OUT:
        sprite_zoom_shrink_step(panel);
        break;
    default: /* no such entry in the table */
        break;
    }
    set_sprite_unk0x2c_from_loader(panel);
}

Next submenu_dispatchByCurAction_81196C4(void) {
    submenu_dispatchByCurAction(G(S2008450, R5), ZERO_FLAG());
    RETURN_TO_CALLER();
}

/* ── submenu_updatePanelChipInfoIfDirty_81196F0 ── */
void render_chip_gfx_and_text(S2008450 *panel);
u32 check_submenu_diff(S2008450 *context, u32 previous_submenu, bool incoming_z, u32 *out_submenu);

/* Redraw the panel when the submenu has another target; otherwise, when the panel got another chip, remember it and start
 * the zoom that shows it. keep_target: the original skips the look at the submenu when the zero flag is set on entry. */
void sync_panel_chip(S2008450 *panel, bool keep_target) {
    enum { PANEL_ZOOM_ACTION = 4 };
    PanelChipState *state = (PanelChipState *)panel;
    u32 submenu;
    if (check_submenu_diff(panel, 0, keep_target, &submenu) != 0) {
        render_chip_gfx_and_text(panel);
    } else if (state->Value == state->ShownValue && state->Chip == state->ShownChip &&
               state->Code == state->ShownCode) {
        return;
    } else {
        state->Action = PANEL_ZOOM_ACTION;
    }
    state->ShownChip = state->Chip;
    state->ShownCode = state->Code;
    state->ShownValue = state->Value;
}

Next submenu_updatePanelChipInfoIfDirty_81196F0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    sync_panel_chip(G(S2008450, R5), ZERO_FLAG());
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_setupScaledSprite_8119730 ── */
ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    INITIAL_SPRITE_SCALE = 0x90, /* stored in the object's Scale field */
    SCALE_PARAM_X = 0x90,        /* horizontal scale parameter */
    SCALE_PARAM_Y = 0x40,        /* vertical scale parameter */
    ACTION_AFTER_SCALE_SETUP = 8 /* CurAction once scaling is set up; not known to be a battle object's delay wait */
};

/* Set up a scalable sprite: record its initial scale, make it scalable,
 * apply the scale parameters, then advance the object's action. */
void init_scaled_sprite(S2008450 *sprite, u32 sprite_addr) {
    sprite->Scale = INITIAL_SPRITE_SCALE;
    sprite_make_scalable((ObjectHeader *)sprite, 0);
    apply_scale_parameters(0, SCALE_PARAM_X, SCALE_PARAM_Y, (ObjectHeader *)sprite);
    sprite->CurAction = ACTION_AFTER_SCALE_SETUP;
}

/* sprite_setupScaledSprite_8119730(r5 = sprite) -> r5 */
Next sprite_setupScaledSprite_8119730(void) {
    u32 saved_r5 = R5;
    init_scaled_sprite(G(S2008450, R5), R5);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_clearBusyFlagAndSetMode_811974C ── */
enum {
    SUBMENU_FLAG_BUSY = 1 << 1,
    /* Submenu mode, distinct from battle actions and NPC movement states. */
    SUBMENU_MODE_AFTER_BUSY = 0x0C
};

void clear_busy_flag_and_set_mode(S2008450 *submenu) {
    submenu->Flags &= ~SUBMENU_FLAG_BUSY;
    submenu->CurAction = SUBMENU_MODE_AFTER_BUSY;
}

Next submenu_clearBusyFlagAndSetMode_811974C(void) {
    clear_busy_flag_and_set_mode(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_stepChainSetState0x10_811975C ── */
void render_chip_gfx_and_text(S2008450 *panel);
void sprite_zoom_shrink_step(S2008450 *sprite);

/* State byte value set before the zoom-shrink step runs. */
enum { PANEL_STATE_AFTER_RENDER = 0x10 };

/* Draw the selected chip's graphics and text into the panel, set the object's
 * state byte, then advance its zoom-shrink animation. */
void npc_stepChainSetState0x10(S2008450 *panel) {
    render_chip_gfx_and_text(panel);
    /* the state byte is accessed through the overworld NPC layout */
    (panel)->CurAction = PANEL_STATE_AFTER_RENDER;
    sprite_zoom_shrink_step(panel);
}

/* npc_stepChainSetState0x10_811975C: r5 = object */
Next npc_stepChainSetState0x10_811975C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    npc_stepChainSetState0x10(G(S2008450, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_stepZoomShrinkOut_811976C ── */
u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object);
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

enum {
    ZOOM_SCALE_STEP = 0x30,       /* subtracted from the scale each frame */
    ZOOM_SCALE_LIMIT = 0x40,      /* the zoom ends at or below this scale */
    ZOOM_FIXED_AFFINE_ARG = 0x40, /* third affine argument, the same on every frame */
    ZOOM_FINISHED_SCALE = 0xC0    /* scale left behind once the zoom ends */
};

/* sprite_stepZoomShrinkOut_811976C: one frame of the shrink-out zoom.
 * Marks the sprite visible and steps its scale down.
 * While the scale is still above the limit, the sprite is scaled with the new value.
 * Once it reaches the limit, the scale is set to its finished value, the action is
 * cleared and the sprite becomes unscalable. */
void sprite_zoom_shrink_step(S2008450 *sprite) {
    sprite->Flags |= OBJECT_FLAG_VISIBLE;

    /* The comparison is signed on the full difference, which is negative for small scales. */
    s32 scale = sprite->Scale - ZOOM_SCALE_STEP;
    sprite->Scale = scale;

    if (scale > ZOOM_SCALE_LIMIT) {
        set_scale_parameters(0, scale, ZOOM_FIXED_AFFINE_ARG, (ObjectHeader *)sprite);
        return;
    }

    sprite->Scale = ZOOM_FINISHED_SCALE;
    sprite->CurAction = 0;
    /* The pass-through value only comes back in the result, which is not used here. */
    sprite_makeUnscalable_body((ObjectHeader *)sprite, 0);
}

/* sprite_stepZoomShrinkOut_811976C: inputs r5 (sprite), outputs r5 (unchanged). */
Next sprite_stepZoomShrinkOut_811976C(void) {
    sprite_zoom_shrink_step(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_dispatchStateHandler_811979C ── */
u32 update_chip_palette(ObjectHeader *sprite);

/* The action state is a byte offset into the handler table. */
enum { STATE_UPDATE_CHIP_PALETTE = 0 };

/* Runs the handler for the NPC's current action state and returns the object
 * address the handler leaves behind. */
u32 npc_dispatch_state_handler(OverworldNPCObject *npc, u32 object_address) {
    switch (npc->CurAction) {
    case STATE_UPDATE_CHIP_PALETTE:
        object_address = update_chip_palette((ObjectHeader *)npc);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return object_address;
}

/* npc_dispatchStateHandler_811979C(r5 = NPC object) -> r5 = object left by the handler */
Next npc_dispatchStateHandler_811979C(void) {
    R5 = npc_dispatch_state_handler(G(OverworldNPCObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPalette_81197B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SubmenuCheckResult check_submenu_state(S2008450 *submenu);
/* generated wrapper: submenu_isStateChanged_81198B0 calls its typed function check_submenu_state directly (C values, no guest registers) */
static inline bool call_submenu_isStateChanged_81198B0(u32 submenu) {
    SubmenuCheckResult result = check_submenu_state(G(S2008450, submenu));
    return (u32)result.palette_step == (u32)result.frame_counter;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_update_chip_palette_chip *call_getChip8021DA8_submenu_updateChipPalette_81197B4(u32 which_chip) {
    return G(Rec_update_chip_palette_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_submenu_updateChipPalette_81197B4(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

enum {
    SUBMENU_FLAG_KEEP_PALETTE = 0x02, /* while the submenu state is unchanged, leave the palette alone */
    CHIP_FLAG_OWN_PALETTE = 0x20,     /* chip data flag: the chip uses one fixed palette */
    OWN_CHIP_PALETTE = 3              /* the palette for chips with that flag */
};

/* Keep the palette of the chip-select submenu's highlighted chip sprite up to date. */
u32 update_chip_palette(ObjectHeader *sprite) {
    S2008450 *submenu = (S2008450 *)sprite;

    if (call_submenu_isStateChanged_81198B0((uintptr_t)sprite) && (submenu->FlagBytes[0] & SUBMENU_FLAG_KEEP_PALETTE)) {
        return (uintptr_t)sprite;
    }

    u16 chipId = submenu->ChipIndex;
    u8 state = submenu->Animation;
    u8 palette = submenu->Unk_13;

    /* Use the palette override when set, otherwise derive it from the chip. */
    if (palette == 0) {
        Rec_update_chip_palette_chip *chip = call_getChip8021DA8_submenu_updateChipPalette_81197B4(chipId);
        if (chip->unk_09 & CHIP_FLAG_OWN_PALETTE) {
            palette = OWN_CHIP_PALETTE;
        } else {
            palette = byte_81197F8[chip->unk_07];
        }
    }

    call_sprite_setPalette_submenu_updateChipPalette_81197B4(palette, sprite);

    /* Remember the chip and state used for this palette. */
    submenu->Unk_10 = chipId;
    submenu->AnimationLoaded = state;
    return (uintptr_t)sprite;
}

Next submenu_updateChipPalette_81197B4(void) {
    u32 savedR6 = R6;
    R5 = update_chip_palette(G(ObjectHeader, R5));
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── nullStub_8119800 ── */
/* nullStub_8119800 (0x08119800): does nothing. The original pushes LR and pops it
 * straight into PC, which is just a return to the caller with the stack balanced. */
void null_stub_8119800(void) {
}

/* nullStub_8119800: no inputs, no outputs; returns to the caller. */
Next nullStub_8119800(void) {
    null_stub_8119800();
    RETURN_TO_CALLER();
}

/* ── npc_clearSpriteScaleCounter_8119804 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_npc_clearSpriteScaleCounter_8119804(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Tail-forwarder: the original saves lr, calls sprite_clearScaleCounterAndMakeUnscalable_804668A
 * with r5 = the sprite, then returns. The callee's r0-r7 and flags are left as the call
 * produced them, so nothing is copied back here.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804_with_offset_or_mask(S2008450 *sprite,
                                                                                        u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_npc_clearSpriteScaleCounter_8119804(sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804_with_offset_or_mask(sprite, &offset_or_mask);
}

/* npc_clearSpriteScaleCounter_8119804(r5 = sprite) -> returns to caller */
Next npc_clearSpriteScaleCounter_8119804(void) {
    clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── setFieldsInThreeTableEntries_811980C ── */
/* entry of eStructArr2008450, layout as this function uses it */
typedef struct {
    u8 pad_00[0x0C];
    u8 unk_0C;
    u8 pad_0D[1];
    u16 unk_0E;
    u8 pad_10[8];
    u16 unk_18;
    u8 pad_1A[0x3E];
} Struct2008450Entry_setFieldsInThreeTableEntries_811980C;

enum { FILLED_ENTRY_COUNT = 3 };

StructEntryLookup lookup_struct_entry(u32 index);

/* Writes three fields into the table entries at first_index, first_index+1 and first_index+2.
 * Entries whose first byte is zero (absent) are skipped.
 * Returns the last value looked up or stored (the entry's first byte when skipped, field_c when
 * filled), and the operands of the loop's final compare (index after the last increment, and the
 * loop bound), which set the flags. */
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c) {
    u32 index = first_index;
    u32 end_index = first_index + FILLED_ENTRY_COUNT;
    u32 last_value;

    do {
        StructEntryLookup lookup = lookup_struct_entry(index);
        last_value = lookup.flagByte;

        /* Only fill entries the lookup found. */
        if (lookup.flagByte != 0) {
            Struct2008450Entry_setFieldsInThreeTableEntries_811980C *entry =
                (Struct2008450Entry_setFieldsInThreeTableEntries_811980C *)lookup.address;

            entry->unk_0E = field_a;
            entry->unk_0C = field_b;
            entry->unk_18 = field_c;
            last_value = field_c;
        }

        index++;
    } while ((s32)index < (s32)end_index);

    return (SetFieldsResult){last_value, index, end_index};
}

/* setFieldsInThreeTableEntries_811980C(r0, r1 = field values, r2 = first index, r3 = field value) */
Next setFieldsInThreeTableEntries_811980C(void) {
    set_fields_in_three_entries(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── e_setField13 ── */
/* Entry of the 0x58-byte struct array at eStructArr2008450, layout as this function uses it. */
typedef struct {
    u8 flagByte;
    u8 pad_01[0x12];
    u8 unk_13;
    u8 pad_14[0x44];
} StructArr2008450Entry_e_setField13;

StructEntryLookup lookup_struct_entry(u32 index);

/* e_setField13: look up the entry for id in the array at 2008450. If it is in
 * use (first byte nonzero), store the low byte of value in its byte 0x13.
 * Returns the entry's byte offset from the array base. */
u32 set_field13_with_result(u32 value, u32 id) {
    StructEntryLookup found = lookup_struct_entry(id);
    if (found.flagByte != 0) {
        StructArr2008450Entry_e_setField13 *entry = (StructArr2008450Entry_e_setField13 *)found.address;
        entry->unk_13 = value;
    }
    return found.offset;
}

/* The same for callers that need no result. */
void set_field13(u32 value, u32 id) {
    set_field13_with_result(value, id);
}

/* e_setField13(r0 = value, r1 = id) -> r2 = byte offset of the entry */
Next e_setField13(void) {
    R2 = set_field13_with_result(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionForIdRange3_8119854 ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Number of consecutive sprite-table entries moved by one call. */
enum { SPRITES_PER_GROUP = 3 };

/* The loop's end state and the values the last lookups and moves leave behind. */

/* Sets the position of the three sprites with ids firstId, firstId+1, firstId+2.
 * Ids whose entry is not in use are skipped. The preserved value is handed back unchanged. */
IdRangePlacement place_id_range(u32 x, u32 y, u32 firstId, u32 preservedValue, u32 spriteBlock) {
    IdRangePlacement placement;
    u32 id = firstId;
    u32 end = firstId + SPRITES_PER_GROUP;

    placement.spriteBlock = spriteBlock;
    do {
        StructEntryLookup entry = lookup_struct_entry(id);

        placement.entryOffset = entry.offset;
        if (entry.flagByte != 0) {
            /* the lookup gives the entry's address as a number */
            placement.spriteBlock = set_sprite_coordinates(x, y, entry.address).block;
            placement.xOrFlagByte = x;
            placement.yOrEntryAddress = y;
        } else {
            placement.xOrFlagByte = entry.flagByte;
            placement.yOrEntryAddress = (uintptr_t)entry.address;
        }
        id++;
    } while ((s32)id < (s32)end);

    placement.loop = (IdRangeLoopEnd){id, end, preservedValue};
    return placement;
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue) {
    return place_id_range(x, y, firstId, preservedValue, 0).loop;
}

/* sprite_setPositionForIdRange3_8119854(r0 = x, r1 = y, r2 = firstId, r5 preserved) */
Next sprite_setPositionForIdRange3_8119854(void) {
    IdRangePlacement placement = place_id_range(R0, R1, R2, R5, R3);
    R2 = placement.entryOffset;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPwrAtkTargetSwitch_8119880 ── */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_is_open_sub_8119880(void) {
    u32 result = submenu_state_not_0x20();
    return !(result == 0);
}

Rec_unk_2037700 *submenu_get_state_block_ptr(void);
/* generated wrapper: submenu_getStateBlockPtr_81312F4 calls its typed function submenu_get_state_block_ptr directly (C values, no guest registers) */
static inline SubMenu *call_get_active_submenu(void) {
    return G(SubMenu, submenu_get_state_block_ptr());
}

/* Compare the target selection slots unless the caller's comparison was equal. */
u32 check_submenu_diff(S2008450 *context, u32 previous_submenu, bool incoming_z, u32 *out_submenu) {
    u32 press_index = context->Param2;
    (void)byte_811935C[press_index];

    if (incoming_z) {
        *out_submenu = previous_submenu;
        return 0;
    }

    SubMenu *submenu = &sSubmenu;
    if (call_submenu_is_open_sub_8119880()) {
        submenu = call_get_active_submenu();
    }

    *out_submenu = (uintptr_t)submenu;

    u32 selection = submenu->PaletteStep;
    u32 switch_target = submenu->FrameCounter;
    return selection - switch_target;
}

Next battleObject_checkPwrAtkTargetSwitch_8119880(void) {
    u32 submenu;
    u32 result = check_submenu_diff(G(S2008450, R5), R6, ZERO_FLAG(), &submenu);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── submenu_isStateChanged_81198B0 ── */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_is_open_sub_81198B0(void) {
    u32 result = submenu_state_not_0x20();
    return !(result == 0);
}

Rec_unk_2037700 *submenu_get_state_block_ptr(void);
/* generated wrapper: submenu_getStateBlockPtr_81312F4 calls its typed function submenu_get_state_block_ptr directly (C values, no guest registers) */
static inline SubMenu *call_get_active_submenu_ptr(void) {
    return G(SubMenu, submenu_get_state_block_ptr());
}

enum { ALWAYS_CHANGED_STATE_COUNT = 5 };

SubmenuCheckResult check_submenu_state(S2008450 *submenu) {
    u32 state = submenu->Param2;

    /* The first five nonzero states always count as changed. */
    if (state >= 1 && state <= ALWAYS_CHANGED_STATE_COUNT) {
        return (SubmenuCheckResult){1, 0};
    }

    SubMenu *target;
    if (call_submenu_is_open_sub_81198B0()) {
        target = call_get_active_submenu_ptr();
    } else {
        target = &sSubmenu;
    }

    u32 palette_step = target->PaletteStep;
    u32 frame_counter = target->FrameCounter;
    return (SubmenuCheckResult){palette_step, frame_counter};
}

Next submenu_isStateChanged_81198B0(void) {
    SubmenuCheckResult result = check_submenu_state(G(S2008450, R5));
    SET_FLAGS_CMP(result.palette_step, result.frame_counter);
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk0x2cFromLoader_81198E8 ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    ANIMATION_UNSET = 0xFF,
    UNK2C_ANIMATION_UNSET = 0x40000000,
};

/* Set the sprite's unk0x2c field according to the object's animation byte:
 * a special value when the animation is unset (0xFF), otherwise 0. */
void set_sprite_unk0x2c_from_loader(S2008450 *sprite) {
    u32 value = (sprite->Animation == ANIMATION_UNSET) ? UNK2C_ANIMATION_UNSET : 0;
    store_script_param((ObjectHeader *)sprite, value);
}

Next sprite_setUnk0x2cFromLoader_81198E8(void) {
    set_sprite_unk0x2c_from_loader(G(S2008450, R5));
    RETURN_TO_CALLER();
}
