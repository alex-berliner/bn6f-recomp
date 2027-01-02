/*
 * menu/link_session_sprites.c
 * Sprites of the status screen, the running link session, the request board and some fixed-place signs.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_dispatchFrameUpdate_811B3F4 ── */
SpriteUpdateResult init_guisprite_2c(u32 fallback_sprite, S2008450 *object, u32 object_addr);
SpriteUpdateResult sprite_update_wrapper(ObjectHeader *header);
void object_clearSpriteScaleState(S2008450 *object, u32 *offset_or_mask);

/* Per-frame update of a menu sprite that only animates.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
static SpriteUpdateResult update_plain_menu_sprite(BattleObject *object, SpriteUpdateResult update) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = init_guisprite_2c(CUR_STATE_INITIALIZE, sprite, (uintptr_t)object);
        break;
    case CUR_STATE_UPDATE:
        update = sprite_update_wrapper((ObjectHeader *)object);
        break;
    case CUR_STATE_DESTROY:
        object_clearSpriteScaleState(sprite, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* object_dispatchFrameUpdate_811B3F4(r5 = object, r2, r3) -> r2, r3 */
Next object_dispatchFrameUpdate_811B3F4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_plain_menu_sprite(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── gui_initSprite0x2C_811B414 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
PetNaviStatus look_up_pet_navi_status(u32 lookup_key);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteUpdateResult sprite_update_wrapper(ObjectHeader *header);

enum {
    NAVI_PANEL_GUI_SPRITE = 0x2C,    /* GUI sprite id of the Navi panel element */
    NAVI_PANEL_SPRITE_BYTE_3 = 0x80, /* stored in byte 3 of the sprite at setup */
    NAVI_PANEL_SPRITE_PRIORITY = 2,
    NAVI_PANEL_SLOT_HALFWORD = 0xC0, /* written into the sprite's slot-list entry */
    NAVI_PANEL_PALETTE_BANK = 6,
    NAVI_PANEL_SUB_RECORD_FIELD_A = 4
};

/* Set up the Navi panel GUI sprite: mark the object active, create the sprite with the
 * PET Navi's animation, configure how it is drawn, then update it once. */
SpriteUpdateResult init_guisprite_2c(u32 fallback_sprite, S2008450 *object, u32 object_addr) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = OBJECT_FLAG_ACTIVE;

    init_gui_sprite_initGuiSprite_8002770(NAVI_PANEL_GUI_SPRITE, fallback_sprite, object_addr,
                                          NAVI_PANEL_SPRITE_BYTE_3);
    /* the lookup key does not change which Navi status is returned */
    PetNaviStatus status = look_up_pet_navi_status(fallback_sprite);
    set_sprite_animation_sprite_setAnimation(header, status.navi);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(NAVI_PANEL_SPRITE_PRIORITY, header);

    slot_store_halfword_and_clear_field(NAVI_PANEL_SLOT_HALFWORD, object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(NAVI_PANEL_PALETTE_BANK, header, object_addr);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, NAVI_PANEL_SUB_RECORD_FIELD_A);

    object->CurState = CUR_STATE_UPDATE;

    return sprite_update_wrapper(header);
}

/* gui_initSprite0x2C_811B414(r1 = fallback sprite, r5 = object) -> r2, r3 (from the sprite update) */
Next gui_initSprite0x2C_811B414(void) {
    u32 object = R5;
    SpriteUpdateResult result = init_guisprite_2c(R1, G(S2008450, object), object);
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_updateWrapper_811B45C ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advances the sprite of the given object by running the sprite frame update on it,
 * and hands the update's results back to the caller. */
SpriteUpdateResult sprite_update_wrapper(ObjectHeader *header) {
    return sprite_update_frame(header);
}

/* Sprite update wrapper: runs the sprite frame update on the current object and
 * passes its results straight back to the caller. */
Next sprite_updateWrapper_811B45C(void) {
    SpriteUpdateResult result = sprite_update_wrapper(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_clearSpriteScaleState_811B464 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_clearSpriteScaleState_811B464(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clear the scale counter of the object's sprite and make it unscalable.
 * The original is a tail-style wrapper: it calls the sprite routine and then returns
 * to its saved caller. The sprite routine leaves all results in the registers.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void object_clearSpriteScaleState(S2008450 *object, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_clearSpriteScaleState_811B464(object, offset_or_mask);
}

/* object_clearSpriteScaleState_811B464(r5 = object) -> r2, r3.
 * Return goes to the entry LR. The original leaves LR as the callee set it;
 * this port restores the entry LR for the return, so the final LR value needs checking. */
Next object_clearSpriteScaleState_811B464(void) {
    u32 return_address = LR;
    object_clearSpriteScaleState(G(S2008450, R5), &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordsIfExists_811B46C ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Look up the sprite by id; if its entry is in use, set its screen coordinates. */
void set_sprite_coords_if_found(u32 x, u32 y, u32 sprite_id) {
    StructEntryLookup entry = lookup_struct_entry(sprite_id);
    if (entry.flagByte == 0) {
        return;
    }

    set_sprite_coordinates(x, y, entry.address);
}

/* sprite_setCoordsIfExists_811B46C(r0 = x, r1 = y, r2 = sprite id):
 * move a sprite only if the id resolves to a live entry. */
Next sprite_setCoordsIfExists_811B46C(void) {
    u32 saved_r5 = R5;
    set_sprite_coords_if_found(R0, R1, R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplaySetEntryStatus_811B48C ── */
/* Status bytes this function writes to an entry of eStructArr2008450. */
enum { ENTRY_STATUS_IN_USE = 1, ENTRY_STATUS_IN_USE_FLAGGED = 0x23 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_sub_811B48C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811B48C call_getStructFrom2008450_sub_811B48C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811B48C){G(u8, result.address), result.flagByte == 0};
}

/* Set the status byte of entry `target`: flagged in-use if flag is nonzero, else plain in-use.
 * Does nothing when the entry's current status byte is zero. */
void store_status_byte(u32 flag, u32 target) {
    call_getStructFrom2008450_result_sub_811B48C found = call_getStructFrom2008450_sub_811B48C(target);
    if (found.z) {
        return;
    }
    u8 status = (flag != 0) ? ENTRY_STATUS_IN_USE_FLAGGED : ENTRY_STATUS_IN_USE;
    *found.address = status;
}

/* Adapter: set the status of one entry from the caller's flag and entry index. */
Next battle_petNaviDisplaySetEntryStatus_811B48C(void) {
    store_status_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_runCurStateHandler_811B4AC ── */
/* the handlers of jt_811B4C0 (typed functions, called directly) */
void init_variant_row_sprite(S2008450 *obj, u32 r7_in, u32 r12_in);
void sprite_run_state(S2008450 *sprite);
void forward_to_sprite_clear(S2008450 *sprite);
/* Selectors of jt_811B4C0 (a byte offset; the ROM words, in order: 0x0811b4cd, 0x0811b571, 0x0811b6d9). */
enum {
    RUN_OBJECT_INIT_VARIANT_ROW_SPRITE = 0,
    RUN_SPRITE_UPDATE_STATE_DISPATCH = 4,
    RUN_SPRITE_MAKE_OBJECT_UNSCALABLE_811B6D8 = 8,
};

/* Picks the handler from A_jt_811B4C0 using the byte at +8 of the object, then calls it.
 * The handler returns straight to our caller, so nothing is done afterwards. */
static void dispatch_object_handler_sub_811B4AC(S2008450 *object) {
    u32 index = object->CurState;
    switch (index) {
    case RUN_OBJECT_INIT_VARIANT_ROW_SPRITE:
        init_variant_row_sprite(object, 0, 0);
        break;
    case RUN_SPRITE_UPDATE_STATE_DISPATCH:
        sprite_run_state(object);
        break;
    case RUN_SPRITE_MAKE_OBJECT_UNSCALABLE_811B6D8:
        forward_to_sprite_clear(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2023b500) */
        break;
    }
}

/* object_runCurStateHandler_811B4AC: 0811B4AC-0811B4CC THUMB, bn6f asm32.s:29362
 * Dispatches on the object in r5. Results and flags come from the handler's own return. */
Next object_runCurStateHandler_811B4AC(void) {
    u32 saved_r7 = R7;
    dispatch_object_handler_sub_811B4AC(G(S2008450, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_initVariantRowSprite ── */
/* Values used to set up one row of the variant row sprites. */
enum {
    ROW_GUI_SPRITE_ID = 0x25,    /* GUI sprite loaded for every row */
    ROW_GUI_SPRITE_BYTE3 = 0x80, /* value for the GUI sprite's byte +3 */
    ROW_ANIMATION = 1,
    ROW_SPRITE_PRIORITY = 3,
    ROW_SUB_RECORD_FIELD_A = 3, /* field +0xA of the sprite's sub-record */
    ROW_SPRITE_X = 0xB0
};

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
void sprite_run_state(S2008450 *sprite);

/* Sets up the sprite of one row: the variant index (Param1) selects the slot list
 * value, the palette bank and the Y position, then the sprite gets its first update. */
void init_variant_row_sprite(S2008450 *obj, u32 update_word_a, u32 update_word_b) {
    ObjectHeader *header = (ObjectHeader *)obj;
    u32 row_table_offset;
    u16 row_y;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(ROW_GUI_SPRITE_ID, A_unk_2024290, (uintptr_t)obj, ROW_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, ROW_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_priority_sprite_setPriority_8002E14(ROW_SPRITE_PRIORITY, header);

    slot_store_halfword_and_clear_field(off_811B530[obj->Param1], obj);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(obj->Param1, header, (uintptr_t)obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, ROW_SUB_RECORD_FIELD_A);

    obj->CurState = CUR_STATE_UPDATE;
    obj->CurAction = 0;
    obj->CurPhase = 0;

    /* Y position of this row, also kept in the object. */
    row_table_offset = obj->Param1 << 1;
    row_y = byte_811B55C[row_table_offset / sizeof(*byte_811B55C)];
    obj->PosY = row_y;

    set_sprite_coordinates(ROW_SPRITE_X, row_y, (BattleObject *)obj);

    /* First update of the new sprite. */
    sprite_run_state(obj);
}

Next object_initVariantRowSprite(void) {
    u32 first_word = R4;
    u32 object = R5;
    u32 second_word = R6;
    init_variant_row_sprite(G(S2008450, R5), R7, R12);
    R4 = first_word;
    R5 = object;
    R6 = second_word;
    RETURN_TO_CALLER();
}

/* ── sprite_updateStateDispatch ── */
void run_state_sprite_setup(S2008450 *obj, u32 carried_a, u32 carried_b, u32 carried_c);
void copy_field_to_record(S2008450 *row);
void update_flash_shader(S2008450 *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* The actions of a list row: byte offsets into jt_811B58C (battle_stateSpriteSetupHandler,
 * sprite_runPhaseHandlerAndCopyHalf14_811B5C0) */
enum { LIST_ACTION_SET_UP = 0, LIST_ACTION_PHASE = 4 };

/* One frame of a list row: run its action, then update how it flashes and its sprite. */
void sprite_run_state(S2008450 *row) {
    switch (row->CurAction) {
    case LIST_ACTION_SET_UP:
        run_state_sprite_setup(row, 0, 0, 0);
        break;
    case LIST_ACTION_PHASE:
        copy_field_to_record(row);
        break;
    default: /* no such entry in the table */
        break;
    }
    update_flash_shader(row);
    sprite_update_frame((ObjectHeader *)row);
}

Next sprite_updateStateDispatch(void) {
    sprite_run_state(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateSpriteSetupHandler ── */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 r4, S2008450 *list_entry, u32 r6, u32 r7);
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);
SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite, u32 entryR1, u32 entryR2, u32 entryR4, u32 entryR6,
                                                   u32 entryR7);

/* Values this handler stores in the object's phase and action bytes. */
enum {
    SPRITE_SETUP_PHASE_RUN = 4,  /* first visit done: the next visit runs the setup */
    SPRITE_SETUP_ACTION_DONE = 4 /* action the object moves to once its sprite is set up */
};

/* The first visit only arms the phase; the next one loads the text glyph, draws the list entry,
 * configures and transforms the sprite, then advances the object's action. */
void run_state_sprite_setup(S2008450 *obj, u32 carried_a, u32 carried_b, u32 carried_c) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SPRITE_SETUP_PHASE_RUN;
        return;
    }

    update_object_state_sub_811B6E0(obj);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)obj);

    /* Every step keeps the object and the carried values, so they are reused as they are. */
    text_render_list_entry(carried_a, obj, carried_b, carried_c);
    setup_object_sprite_from_entry(obj);
    /* The two zeros stand for leftovers of the earlier steps, which this handler does not use. */
    apply_state_sprite_transform(obj, 0, 0, carried_a, carried_b, carried_c);

    obj->CurAction = SPRITE_SETUP_ACTION_DONE;
    obj->CurPhase = 0;
}

Next battle_stateSpriteSetupHandler(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    run_state_sprite_setup(G(S2008450, savedR5), savedR4, savedR6, savedR7);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sprite_runPhaseHandlerAndCopyHalf14_811B5C0 ── */
void sprite_applyStateSpriteTransform_forward(S2008450 *sprite, u32 secondValue, u32 thirdValue, u32 keptFirst,
                                              u32 keptSecond, u32 keptThird);
void ease_actor_toward_target(S2008450 *actor);
void popup_delay_step(S2008450 *popup, u32 carried_a, u32 carried_b, u32 carried_c);
ScaleStepResult scale_grow_step(S2008450 *obj);
ScaleStepResult scale_shrink_step(S2008450 *obj, u32 list_word_a, u32 list_word_b, u32 list_word_c);
void finish_text_entry_setup(u32 carried_a, S2008450 *entry, u32 carried_b, u32 carried_c);
NibbleAddress nibble_address(const ObjectHeader *obj);

/* The phases of a list row: byte offsets into jt_811B5DC (sprite_applyStateSpriteTransformThunk,
 * battle_easeObjectField14Toward16_811B5FC, battle_updatePopupDelay, object_scaleGrowStep, loc_811B66C,
 * battle_initQueuedTextObject_811B6B8) */
enum {
    LIST_ROW_TRANSFORM = 0,
    LIST_ROW_EASE = 4,
    LIST_ROW_DELAY = 8,
    LIST_ROW_GROW = 12,
    LIST_ROW_SHRINK = 16,
    LIST_ROW_SET_UP = 20
};

/* Run the phase of a list row, then store where it is in its record. */
void copy_field_to_record(S2008450 *row) {
    switch (row->CurPhase) {
    case LIST_ROW_TRANSFORM:
        sprite_applyStateSpriteTransform_forward(row, 0, 0, 0, 0, 0);
        break;
    case LIST_ROW_EASE:
        ease_actor_toward_target(row);
        break;
    case LIST_ROW_DELAY:
        popup_delay_step(row, 0, 0, 0);
        break;
    case LIST_ROW_GROW:
        scale_grow_step(row);
        break;
    case LIST_ROW_SHRINK:
        scale_shrink_step(row, 0, 0, 0);
        break;
    case LIST_ROW_SET_UP:
        finish_text_entry_setup(0, row, 0, 0);
        break;
    default: /* no such phase in the table */
        break;
    }
    nibble_address((const ObjectHeader *)row).sum->unk_0E = row->PosY;
}

Next sprite_runPhaseHandlerAndCopyHalf14_811B5C0(void) {
    copy_field_to_record(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyStateSpriteTransformThunk ── */
SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite, u32 entryR1, u32 entryR2, u32 entryR4, u32 entryR6,
                                                   u32 entryR7);

/* Thunk for the sprite's state-driven transform (position offset or scale-in):
 * it only forwards the sprite and the incoming values to the per-frame update.
 * Nothing the update returns is needed by this function's callers. */
void sprite_applyStateSpriteTransform_forward(S2008450 *sprite, u32 secondValue, u32 thirdValue, u32 keptFirst,
                                              u32 keptSecond, u32 keptThird) {
    apply_state_sprite_transform(sprite, secondValue, thirdValue, keptFirst, keptSecond, keptThird);
}

/* sprite_applyStateSpriteTransformThunk: forward to sprite_applyStateSpriteTransform, then return to caller. */
Next sprite_applyStateSpriteTransformThunk(void) {
    u32 saved_r5 = R5;
    sprite_applyStateSpriteTransform_forward(G(S2008450, R5), R1, R2, R4, R6, R7);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_easeObjectField14Toward16_811B5FC ── */
u32 ease_toward(u32 current, u32 target);

enum {
    PHASE_ARRIVED = 8,     /* actor phase once the value has reached its target */
    ARRIVED_STEP_TIMER = 2 /* step timer set together with that phase */
};

/* Move the actor's current value one step toward its target.
 * On arrival, also set the arrived phase and step timer. */
void ease_actor_toward_target(S2008450 *actor) {
    /* The target goes in as the first argument, the current value as the second. */
    actor->PosY = ease_toward(actor->TargetPos, actor->PosY);

    /* Both values are read again after the call. */
    if (actor->TargetPos != actor->PosY) {
        return;
    }

    /* Arrived: mark the actor. */
    actor->CurPhase = PHASE_ARRIVED;
    actor->StepTimer = ARRIVED_STEP_TIMER;
}

Next battle_easeObjectField14Toward16_811B5FC(void) {
    ease_actor_toward_target(G(S2008450, R5));
    /* The original leaves the offsets of the target and current values behind. */
    R4 = 0x16;
    R6 = 0x14;
    RETURN_TO_CALLER();
}

/* ── battle_updatePopupDelay ── */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c);
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);

/* Count down the popup's display delay. While time remains, nothing else happens.
 * When it runs out, show the popup at its saved position, clear its phase and
 * rebuild its row sprite, text glyphs, list row and object sprite.
 * The carried values are only handed on to the list-row renderer. */
void popup_delay_step(S2008450 *popup, u32 carried_a, u32 carried_b, u32 carried_c) {
    u16 timer = popup->StepTimer;

    popup->StepTimer = timer - 1;
    if (timer > 1) {
        return;
    }

    popup->PosY = popup->PosX;
    popup->CurPhase = 0;

    update_object_state_sub_811B6E0(popup);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)popup);
    text_render_list_entry(carried_a, popup, carried_b, carried_c);
    setup_object_sprite_from_entry(popup);
}

/* battle_updatePopupDelay: r5 = popup object */
Next battle_updatePopupDelay(void) {
    popup_delay_step(G(S2008450, R5), R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── object_scaleGrowStep ── */
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c);
EntrySpriteOutcome set_up_entry_sprite(S2008450 *sprite, u32 palette_table, u32 sprite_block);

typedef struct {
    u32 value, second_word;
    u32 palette_table, sprite_block;
    u32 flag_lhs, flag_rhs; /* ADDS operands that give the final flags */
} call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep;
/* The entry sprite setup, with its results under the names this part uses. */
static inline call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep
call_battle_setupObjectSpriteFromEntry_object_scaleGrowStep(S2008450 *sprite, u32 palette_table, u32 sprite_block) {
    EntrySpriteOutcome outcome = set_up_entry_sprite(sprite, palette_table, sprite_block);
    return (call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep){
        outcome.setup.r0,     outcome.setup.r1,       outcome.palette_table,
        outcome.sprite_block, outcome.setup.flag_lhs, outcome.setup.flag_rhs};
}

/* object_scaleGrowStep: 0811B648-0811B6B8 THUMB (bn6f). Entries: object_scaleGrowStep (grow, head at
 * 0811B648) and loc_811B66C (shrink). */

enum {
    SCALE_STEP = 0x30,        /* scale change per frame */
    SCALE_MIN = 0x40,         /* where shrinking stops */
    SCALE_FULL = 0xFF,        /* where growing stops */
    SCALE_PARAMETER_X = 0x40, /* horizontal value given to the sprite's scaling */
    PHASE_FULLY_GROWN = 0x10  /* object phase once it has reached full size */
};

/* Stores the new scale byte, applies it to the sprite, and returns the byte the
 * game reads back along with what the sprite scaling produced. */
static ScaleStepResult apply_object_scale(S2008450 *obj, u32 scale) {
    ScaleStepResult res;
    ScaleParameters applied;

    obj->Scale = scale;
    applied = apply_scale_parameters(0, SCALE_PARAMETER_X, scale, (ObjectHeader *)obj);

    res.value = obj->Scale;
    res.x_or_second = applied.x_after;
    res.y_or_palette = applied.y_after;
    res.transform_or_block = applied.result;
    res.nz_value = 0;
    res.carry = false;
    res.overflow = false;
    return res;
}

/* Grow step: the scale rises each frame, capped at full size. At full size the
 * object moves to its fully grown phase. */
ScaleStepResult scale_grow_step(S2008450 *obj) {
    u32 scale = obj->Scale + SCALE_STEP;
    ScaleStepResult res;

    if (scale >= SCALE_FULL) {
        scale = SCALE_FULL;
    }

    res = apply_object_scale(obj, scale);
    if (res.value == SCALE_FULL) {
        obj->CurPhase = PHASE_FULLY_GROWN;
        res.value = PHASE_FULLY_GROWN;
    }
    return res;
}

/* Shrink step: the scale falls each frame, floored at the minimum. When it gets
 * there the object is finished and its sprite is made unscalable. */
ScaleStepResult scale_shrink_step(S2008450 *obj, u32 list_word_a, u32 list_word_b, u32 list_word_c) {
    s32 scale = obj->Scale - SCALE_STEP;
    ScaleStepResult res;
    UnscalableResult unscaled;
    SpriteSlot slot;
    call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep done;

    if (scale <= SCALE_MIN) {
        scale = SCALE_MIN;
    }

    res = apply_object_scale(obj, scale);
    if (res.value != SCALE_MIN) {
        /* flags of the comparison with the minimum */
        res.nz_value = res.value - SCALE_MIN;
        res.carry = res.value >= SCALE_MIN;
        res.overflow = (((res.value ^ SCALE_MIN) & (res.value ^ res.nz_value)) >> 31) != 0;
        return res;
    }

    /* Finished: keep the X position as the Y position, clear the phase and the global flag byte. */
    obj->PosY = obj->PosX;
    obj->CurPhase = 0;
    unk_2037780.unk_0C = 0;

    unscaled = sprite_makeUnscalable_body((ObjectHeader *)obj, res.y_or_palette);
    slot = store_script_param((ObjectHeader *)obj, 0);
    update_object_state_sub_811B6E0(obj);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)obj);
    text_render_list_entry(list_word_a, obj, list_word_b, list_word_c);

    /* The last callee decides the results and flags of this step. */
    done = call_battle_setupObjectSpriteFromEntry_object_scaleGrowStep(obj, unscaled.flag_word, slot.sprite_addr);

    res.value = done.value;
    res.x_or_second = done.second_word;
    res.y_or_palette = done.palette_table;
    res.transform_or_block = done.sprite_block;
    res.nz_value = done.flag_lhs + done.flag_rhs;
    res.carry = res.nz_value < done.flag_lhs;
    res.overflow = ((~(done.flag_lhs ^ done.flag_rhs) & (done.flag_lhs ^ res.nz_value)) >> 31) != 0;
    return res;
}

/* Entry at object_scaleGrowStep: grow step. Its push/pop of lr is balanced
 * within the function, so RETURN_TO_CALLER is correct. */
Next object_scaleGrowStep(void) {
    ScaleStepResult res = scale_grow_step(G(S2008450, R5));
    R0 = res.value;
    R1 = res.x_or_second;
    R2 = res.y_or_palette;
    R3 = res.transform_or_block;
    RETURN_TO_CALLER();
}

/* Entry at loc_811B66C: shrink step. This code pushes and pops its own lr,
 * so it pops nothing from the caller's frame and RETURN_TO_CALLER is correct. */
Next loc_811B66C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ScaleStepResult res = scale_shrink_step(G(S2008450, saved_r5), saved_r4, saved_r6, saved_r7);
    R0 = res.value, R1 = res.x_or_second, R2 = res.y_or_palette, R3 = res.transform_or_block;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(res.nz_value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_initQueuedTextObject_811B6B8 ── */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c);
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);

/* Initialises a queued text entry: resets its phase, updates its shown state, loads its text glyph,
 * draws its list row and sets up its sprite, then clears a byte of the shared block unk_2037780.
 * The carried values are only handed on to the list-row renderer. */
void finish_text_entry_setup(u32 carried_a, S2008450 *entry, u32 carried_b, u32 carried_c) {
    entry->CurPhase = 0;
    update_object_state_sub_811B6E0(entry);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)entry);
    text_render_list_entry(carried_a, entry, carried_b, carried_c);
    setup_object_sprite_from_entry(entry);
    unk_2037780.unk_0C = 0;
}

Next battle_initQueuedTextObject_811B6B8(void) {
    finish_text_entry_setup(R4, G(S2008450, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_makeObjectUnscalable_811B6D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811B6D8(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Make a sprite object unscalable: its scale counter is zeroed and the sprite
 * is rebuilt as unscalable. A pure pass-through to the sprite routine.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void forward_to_sprite_clear_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811B6D8(sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void forward_to_sprite_clear(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    forward_to_sprite_clear_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_makeObjectUnscalable_811B6D8(r5 = sprite object, lr = return address) -> r2, r3 */
Next sprite_makeObjectUnscalable_811B6D8(void) {
    u32 caller_return = LR; /* saved like the original's push {lr} */
    forward_to_sprite_clear_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = caller_return; /* pop {pc}: return to the caller */
    RETURN_TO_CALLER();
}

/* ── battle_setObjectByte0ByCountAndPos_811B6E0 ── */
enum { MIN_BATTLE_COUNT = 2, VISIBLE_Y_MIN_EXCLUSIVE = 0x14, VISIBLE_Y_MAX = 0x80 };

/* Show the object only when the battle counters and vertical position allow it. */
u32 update_object_state_sub_811B6E0(S2008450 *obj) {
    const u16 counter = word_20377A4;
    const bool active = counter != 0;
    const s32 side = obj->Param1;

    if (active + side < MIN_BATTLE_COUNT) {
        obj->Flags = OBJECT_FLAG_ACTIVE;
        return A_unk_2037780;
    }

    if (counter + side - MIN_BATTLE_COUNT >= word_203779E) {
        obj->Flags = OBJECT_FLAG_ACTIVE;
        return A_unk_2037780;
    }

    const s32 y = obj->PosY;
    if (y > VISIBLE_Y_MIN_EXCLUSIVE && y <= VISIBLE_Y_MAX) {
        obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    } else {
        obj->Flags = OBJECT_FLAG_ACTIVE;
    }

    return VISIBLE_Y_MIN_EXCLUSIVE;
}

Next battle_setObjectByte0ByCountAndPos_811B6E0(void) {
    update_object_state_sub_811B6E0(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_loadQueuedTextGlyph ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Glyph queue: word_20377A4 is the running index, word_203779E the queue end.
 * word_2023FA0 holds one 4-byte entry per queued glyph:
 *   +0 halfword: glyph id (0x14C is special), +2 halfword: second word. */
#define GLYPH_ID_SPECIAL 0x14C
#define GLYPH_ID_BASE    0x90

enum {
    QUEUE_SLOT_BIAS = 2,        /* subtracted from running index + slot to get the queue index */
    GLYPH_KIND_SECOND_WORD = 0, /* ordinary glyph with a nonzero second word */
    GLYPH_KIND_NO_SECOND_WORD = 2,
    GLYPH_KIND_SPECIAL = 4,
    GLYPH_RENDER_WIDTH = 8,
    GLYPH_RENDER_LINES = 1
};

/* Queue the glyph at glyphObj if its slot is inside the queue. */
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj) {
    u32 pageIndex = glyphObj->unk_04;
    u32 sum = word_20377A4 + pageIndex;
    if (sum < QUEUE_SLOT_BIAS) {
        return; /* nothing queued at this slot */
    }
    u32 index = sum - QUEUE_SLOT_BIAS;
    if (index >= word_203779E) {
        return; /* past the end of the queue */
    }

    Rec_word_2023FA0 *entry = &word_2023FA0[index];
    u32 glyphId = entry->unk_00;
    u32 glyphKind = GLYPH_KIND_SPECIAL;
    u32 glyphArg = glyphId;
    if (glyphId != GLYPH_ID_SPECIAL) {
        glyphArg = entry->unk_02;
        glyphKind = (glyphArg != 0) ? GLYPH_KIND_SECOND_WORD : GLYPH_KIND_NO_SECOND_WORD;
    }
    glyphObj->unk_0E = glyphKind;

    S200A220 *statePtr = eToolkit.Unk200a220_Ptr;
    statePtr->Unk_08 = glyphArg;

    /* Reload after the stores above, which may alias these bytes. */
    pageIndex = glyphObj->unk_04;
    u32 cell = ((u32)entry->unk_00 - GLYPH_ID_BASE) >> 2;
    u32 workBuffer = off_811B784[pageIndex];
    u32 vramDest = byte_811B7B0[pageIndex];

    render_text_entry(TextScript873EA50, cell, workBuffer, vramDest, GLYPH_RENDER_WIDTH, GLYPH_RENDER_LINES,
                      A_dword_86B7AE0, 0);
}

Next battle_loadQueuedTextGlyph(void) {
    /* The original pops r4-r7 on return, so restore them after the draw call. */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    load_queued_text_glyph(G(Rec_load_queued_text_glyph_glyphObj, savedR5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── text_renderListEntry ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    LIST_ROW_BIAS = 2,            /* subtracted from scroll + row byte to get the list index */
    LIST_ENTRY_TEXT_INDEX = 0x46, /* entry of the text script drawn for a list row */
    LIST_ENTRY_TEXT_WIDTH = 1,
    LIST_ENTRY_TEXT_LINES = 1
};

/* Draw one text list entry if its index is in range.
 * `list_entry` is the list row; its Param1 byte selects the row's position and graphics table entry.
 * The three carried values and the row pointer are handed back unchanged. */
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c) {
    text_entry_regs kept = {carried_a, list_entry, carried_b, carried_c};

    /* List index = list scroll offset + row byte - bias; skip if it is negative or past the end. */
    u32 row = word_20377A4 + list_entry->Param1;
    if (row < LIST_ROW_BIAS) {
        return kept;
    }
    u32 index = row - LIST_ROW_BIAS;
    if (index >= word_203779E) {
        return kept;
    }

    /* Store the slot's halfword into the toolkit's text state. */
    u16 slot_value = word_2023FA0[index].unk_02;
    eToolkit.Unk200a220_Ptr->Unk_08 = slot_value;

    /* Pick the graphics table entries for this row's kind, then render the text. */
    u32 kind_offset = list_entry->Param1 << 2;
    /* the text script has no typed global, only its address label */
    render_text_entry(eTextScript201BA20, LIST_ENTRY_TEXT_INDEX, off_811B878[kind_offset / sizeof(*off_811B878)],
                      byte_811B8A4[kind_offset / sizeof(*byte_811B8A4)], LIST_ENTRY_TEXT_WIDTH, LIST_ENTRY_TEXT_LINES,
                      A_dword_86B7AE0, 0);
    return kept;
}

/* text_renderListEntry: r5 = list row, r4/r6/r7 preserved. */
Next text_renderListEntry(void) {
    text_entry_regs kept = text_render_list_entry(R4, G(S2008450, R5), R6, R7);
    R4 = kept.r4;
    R5 = (u32)(uintptr_t)kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── battle_setupObjectSpriteFromEntry ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u8 *battle_object_slot_address(u32 index);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum {
    ENTRY_POSITION_BASE = 2,             /* subtracted from list start + slot to get the list position */
    FIRST_OBJECT_ENTRY_ID = 0x90,        /* entry ids of battle objects start here; id minus this is the index */
    FIRST_OBJECT_SCRIPT_PARAM = 0x100000 /* sprite script parameter of the first battle object */
};

/* operands whose addition produces a wanted combination of condition flags */
#define FLAG_SIGN_BIT          0x80000000u
#define FLAG_ALL_ONES          0xFFFFFFFFu
#define FLAG_LARGEST_POSITIVE  (FLAG_SIGN_BIT - 1)
#define FLAG_SIGN_BIT_PLUS_ONE (FLAG_SIGN_BIT | 1)
#define FLAG_WRAP_PAST_ZERO    (1u << 1)

/* The setup result, plus the palette table address and sprite block address it leaves behind. */

/* Build the result, choosing two addends whose sum produces the given N, Z, C and V. */
static SpriteSetupResult_battle_setupObjectSpriteFromEntry sprite_setup_result(u32 value, u32 detail, bool negative,
                                                                               bool zero, bool carry, bool overflow) {
    u32 flag_lhs;
    u32 flag_rhs;
    if (zero) {
        flag_lhs = overflow ? FLAG_SIGN_BIT : (carry ? 1 : 0);
        flag_rhs = overflow ? FLAG_SIGN_BIT : (carry ? FLAG_ALL_ONES : 0);
    } else if (overflow) {
        flag_lhs = carry ? FLAG_SIGN_BIT : FLAG_LARGEST_POSITIVE;
        flag_rhs = carry ? FLAG_SIGN_BIT_PLUS_ONE : 1;
    } else if (carry) {
        flag_lhs = FLAG_ALL_ONES;
        flag_rhs = negative ? FLAG_ALL_ONES : FLAG_WRAP_PAST_ZERO;
    } else {
        flag_lhs = negative ? FLAG_ALL_ONES : 1;
        flag_rhs = 0;
    }
    return (SpriteSetupResult_battle_setupObjectSpriteFromEntry){value, detail, flag_lhs, flag_rhs};
}

/* Set up the sprite of the battle object named by this object's entry in the entry list.
 * If the entry position falls outside the list, nothing is done and the two addresses are returned as passed in. */
EntrySpriteOutcome set_up_entry_sprite(S2008450 *sprite, u32 palette_table, u32 sprite_block) {
    u32 slot = sprite->Param1;
    s32 position = word_20377A4 + slot - ENTRY_POSITION_BASE;
    if (position < 0) {
        return (EntrySpriteOutcome){sprite_setup_result(position, slot, true, false, false, false), palette_table,
                                    sprite_block};
    }

    s32 entry_count = word_203779E;
    if (position >= entry_count) {
        return (EntrySpriteOutcome){
            sprite_setup_result(position, entry_count, false, position == entry_count, true, false), palette_table,
            sprite_block};
    }

    u32 entry_id = word_2023FA0[position].unk_00;
    u32 object_index = entry_id - FIRST_OBJECT_ENTRY_ID;
    ObjectHeader *header = (ObjectHeader *)sprite;

    /* the first battle object gets its own script parameter */
    store_script_param(header, object_index == 0 ? FIRST_OBJECT_SCRIPT_PARAM : 0);

    /* the slot lookup gives the descriptor's address as a number */
    Rec_setup_object_sprite_from_entry_object *object =
        (Rec_setup_object_sprite_from_entry_object *)battle_object_slot_address(object_index);
    set_sprite_animation_sprite_setAnimation(header, object->unk_03);
    AnimLoadResult animation = load_sprite_animation_data_sprite_loadAnimationData(header);
    SpriteNoShadowResult shadow = set_sprite_no_shadow(header);

    /* N and Z follow the new sprite flags; C and V come from adding the block offset to the sprite address */
    u32 sprite_address = (uintptr_t)sprite;
    u32 block_address = shadow.spriteBlockOffset + sprite_address;
    bool carry = block_address < sprite_address;
    bool overflow = ((~(shadow.spriteBlockOffset ^ sprite_address) & (shadow.spriteBlockOffset ^ block_address)) &
                     FLAG_SIGN_BIT) != 0;

    return (EntrySpriteOutcome){
        sprite_setup_result(shadow.flags, shadow.resultFlag, (s32)shadow.flags < 0, shadow.flags == 0, carry, overflow),
        animation.sum, (uintptr_t)shadow.sprite};
}

SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite) {
    return set_up_entry_sprite(sprite, 0, 0).setup;
}

/* battle_setupObjectSpriteFromEntry(r5 = sprite object) -> r0, r1, r2, r3, flags */
Next battle_setupObjectSpriteFromEntry(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    EntrySpriteOutcome outcome = set_up_entry_sprite(G(S2008450, R5), R2, R3);
    R0 = outcome.setup.r0, R1 = outcome.setup.r1;
    R2 = outcome.palette_table, R3 = outcome.sprite_block;
    R4 = saved_r4, R5 = saved_r5;
    SET_FLAGS_ADD(outcome.setup.flag_lhs, outcome.setup.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_updateFlashShader ── */
enum {
    FLASH_COUNTER_LEAD = 2,       /* added to the shared flash counter before the comparison */
    FLASH_CYCLE_FRAME_MASK = 0xF, /* the colour sequence repeats every 16 frames */
    FIXED_COLOR_SHADER = 0xA108   /* shader used when the sprite's value does not match */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader(ObjectHeader *r5) {
    zero_color_shader_slot(r5, (u32)(uintptr_t)r5);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* sprite_updateFlashShader: 0811B8C8-0811B914.
 * Clears the sprite's colour shader, then sets a new one. If the sprite's Param1
 * equals the flash counter + 2, the colour is looked up in a table by the low bits of
 * the current frame count (one entry per two frames). Otherwise a fixed colour is used. */
void update_flash_shader(S2008450 *sprite) {
    u32 flash_counter;
    u16 *frame_ptr;
    u16 frame_count;
    u32 table_offset;
    u32 color;

    call_sprite_zeroColorShader((ObjectHeader *)sprite);

    flash_counter = word_20377A0 + FLASH_COUNTER_LEAD;
    if (flash_counter == sprite->Param1) {
        frame_ptr = eToolkit.CurFramePtr;
        frame_count = *frame_ptr;
        table_offset = ((frame_count & FLASH_CYCLE_FRAME_MASK) >> 1) << 1;
        color = byte_811B904[table_offset / sizeof(*byte_811B904)];
        call_sprite_setColorShader(color, (ObjectHeader *)sprite);
    } else {
        call_sprite_setColorShader(FIXED_COLOR_SHADER, (ObjectHeader *)sprite);
    }
}

/* sprite_updateFlashShader(r5 = sprite) -> nothing (r4-r7 are preserved) */
Next sprite_updateFlashShader(void) {
    update_flash_shader(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyStateSpriteTransform ── */
NibbleAddress nibble_address(const ObjectHeader *obj);
ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

/* sprite_applyStateSpriteTransform (0811B914).
 *
 * Picks a transform from the current transform kind and applies it to the sprite,
 * then stores the next phase in the sprite.
 *
 * Flags: each path's last flag-setting instruction fixes carry and overflow:
 *   idle        copy of the record address        carry clear, overflow clear
 *   copy        compare of equal values           carry set, overflow clear
 *   offset      the position addition             from the addition
 *   scaled      sprite_setUnk0x2c's address sum
 * N and Z come from the final phase value. */

enum {
    XFORM_KIND_IDLE = 0x00,
    XFORM_KIND_SCALED = 0x0C, /* scale the sprite */
    XFORM_KIND_COPY = 0x10,   /* copy the record's position into the sprite */
    XFORM_KIND_STEP = 4,      /* the other kinds are byte offsets into the offset table */

    PHASE_NONE = 0,
    PHASE_OFFSET_APPLIED = 0x04,
    PHASE_SCALED = 0x0C,
    PHASE_COPIED = 0x14,

    RECORD_MARK = 0xB0, /* written to the record when its position is taken */
    SPRITE_SCALE = 0x40
};

#define SCALED_SPRITE_PARAM (~(0xFCu << 24)) /* stored by sprite_setUnk0x2c */
#define SIGN_BIT            0x80000000u
#define LARGEST_POSITIVE    0x7FFFFFFFu
#define ALL_BITS_SET        0xFFFFFFFFu

/* Compare operands that produce the given carry and overflow. */
static void cv_operands(bool c, bool v, u32 *a, u32 *b) {
    if (!v) {
        *a = 0;
        *b = c ? 0u : 1u;
    } else {
        *a = c ? SIGN_BIT : LARGEST_POSITIVE;
        *b = c ? 1u : ALL_BITS_SET;
    }
}

/* Marks the record, copies its signed position into the sprite's two position fields,
 * and returns the position. */
static s32 copy_record_position(Rec_copy_record_position_record *record, S2008450 *sprite) {
    s32 pos = record->unk_0E;
    record->unk_0C = RECORD_MARK;
    sprite->PosX = pos;
    sprite->PosY = pos;
    return pos;
}

SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite, u32 second_value, u32 third_value, u32 kept_first,
                                                   u32 kept_second, u32 kept_third) {
    /* this sprite's record */
    Rec_copy_record_position_record *record = nibble_address((ObjectHeader *)sprite).sum;
    u32 kind = unk_2037780.unk_0C;

    u32 phase = PHASE_NONE;
    bool carry = false;
    bool overflow = false;

    /* Values a path does not change are handed back as they are. */
    u32 value = A_unk_2037780;
    u32 extra = second_value;
    u32 spare = third_value;
    u32 address = (uintptr_t)record;

    if (kind == XFORM_KIND_IDLE) {
        /* Nothing to apply. */
    } else if (kind == XFORM_KIND_COPY) {
        value = (u16)record->unk_0E;
        sprite->PosY = value;
        phase = PHASE_COPIED;
        carry = true; /* the kind compared equal */
        overflow = false;
    } else {
        s32 pos = copy_record_position(record, sprite);
        value = pos;

        if (kind == XFORM_KIND_SCALED) {
            sprite_make_scalable((ObjectHeader *)sprite, 0);
            sprite->StepTimer = SPRITE_SCALE; /* holds the scale value on this path */

            ScaleParameters scale = apply_scale_parameters(0, SPRITE_SCALE, SPRITE_SCALE, (ObjectHeader *)sprite);
            extra = scale.x_after;
            spare = scale.y_after;

            value = SCALED_SPRITE_PARAM;
            SpriteSlot slot = store_script_param((ObjectHeader *)sprite, value);
            address = slot.sprite_addr;

            u32 offset = slot.sprite_offset;
            u32 base = (uintptr_t)sprite;
            u32 end = offset + base;
            carry = end < offset;
            overflow = ((~(offset ^ base) & (offset ^ end)) >> 31) != 0;
            phase = PHASE_SCALED;
        } else {
            /* Add the table entry for this kind to the position. */
            u32 addend = byte_811B974[kind / XFORM_KIND_STEP];
            u32 sum = pos + addend;
            sprite->TargetPos = sum;

            value = sum;
            extra = addend;
            carry = sum < pos;
            overflow = (((pos ^ sum) & (addend ^ sum)) >> 31) != 0;
            phase = PHASE_OFFSET_APPLIED;
        }
    }

    sprite->CurPhase = phase;

    SpriteTransformResult t = {value, extra, spare, address, kept_first, sprite, kept_second, kept_third, phase};
    cv_operands(carry, overflow, &t.cmpA, &t.cmpB);
    return t;
}

Next sprite_applyStateSpriteTransform(void) {
    SpriteTransformResult t = apply_state_sprite_transform(G(S2008450, R5), R1, R2, R4, R6, R7);
    R0 = t.r0, R1 = t.r1, R2 = t.r2, R3 = t.r3, R4 = t.r4, R5 = (u32)(uintptr_t)t.r5, R6 = t.r6, R7 = t.r7;
    SET_FLAGS_CMP(t.cmpA, t.cmpB);
    SET_FLAGS_NZ(t.state);
    RETURN_TO_CALLER();
}

/* ── object_getSubRecordFromByte2_811B984 ── */
/* The high nibble of the object header's sprite offset byte is the sub-record's
 * offset from the object base, already in 16-byte steps. */
enum { SPRITE_OFFSET_HIGH_NIBBLE = 0xF0 };

/* Result of locating the sub-record: its offset within the object, and its address. */

/* Locate the object's sub-record from the high nibble of its sprite offset byte. */
NibbleAddress nibble_address(const ObjectHeader *obj) {
    NibbleAddress result;
    result.offset = obj->SpriteOffset & SPRITE_OFFSET_HIGH_NIBBLE;
    result.sum = (Rec_copy_record_position_record *)((u8 *)obj + result.offset);
    return result;
}

/* object_getSubRecordFromByte2_811B984(r5 = object) -> r0 = object + sub-record offset */
Next object_getSubRecordFromByte2_811B984(void) {
    NibbleAddress na = nibble_address(G(ObjectHeader, R5));
    R0 = (u32)(uintptr_t)na.sum;
    RETURN_TO_CALLER();
}

/* ── eEaseToward ── */
/* Move a value toward a target by a quarter-ish step: half the distance, but only
 * when that step is more than 1. Positive and negative distances round differently,
 * as in the original. Returns the new value. */
u32 ease_toward(u32 current, u32 target) {
    s32 distance = target - current;

    if (distance >= 0) {
        s32 step = (u32)distance >> 1;
        if (step <= 1) {
            return current;
        }
        return current + step;
    }

    /* Target is below current: the threshold uses the magnitude, but the step
     * is the arithmetic (round-toward-negative) half of the signed distance. */
    s32 magnitude_step = (0u - distance) >> 1;
    if (magnitude_step <= 1) {
        return current;
    }
    return current + (distance >> 1);
}

Next eEaseToward(void) {
    u32 eased = ease_toward(R0, R1);
    R0 = eased;
    RETURN_TO_CALLER();
}

/* ── object_runGuiSpriteStateHandler_811B9B4 ── */
SpriteUpdateResult init_gui_sprite_object_initGuiSprite(S2008450 *obj, Rec_counter_with_target_bonus_entity *entity);
SpriteUpdateResult update_object_sprite_object_updateStateAndSprite(S2008450 *obj,
                                                                    Rec_counter_with_target_bonus_entity *entity);
void tail_clear_scale_counter_and_make_unscalable_with_offset_or_mask(ObjectHeader *sprite_addr, u32 *offset_or_mask);

/* The object's state byte is a byte offset into the handler table. */
enum { STATE_INIT = 0, STATE_UPDATE_object_runGuiSpriteStateHandler_811B9B4 = 4, STATE_MAKE_UNSCALABLE = 8 };

/* Run the GUI sprite handler selected by the object's state byte.
 * The sprite outputs are written by the two states that update the sprite; otherwise they stay as they are. */
static void run_state_handler_sub_811B9B4(S2008450 *object, u32 *resource_offset, u32 *palette_record,
                                          u32 *last_value) {
    Rec_counter_with_target_bonus_entity *entity = (Rec_counter_with_target_bonus_entity *)&unk_2037780;
    SpriteUpdateResult update;

    switch (object->CurState) {
    case STATE_INIT:
        update = init_gui_sprite_object_initGuiSprite(object, entity);
        break;
    case STATE_UPDATE_object_runGuiSpriteStateHandler_811B9B4:
        update = update_object_sprite_object_updateStateAndSprite(object, entity);
        break;
    case STATE_MAKE_UNSCALABLE:
        tail_clear_scale_counter_and_make_unscalable_with_offset_or_mask((ObjectHeader *)object, last_value);
        return;
    default:
        return; /* past the handler table: out of domain */
    }
    *resource_offset = update.sub_frame_offset;
    *palette_record = update.palette_record;
    *last_value = update.last_sub_frame;
}

/* object_runGuiSpriteStateHandler_811B9B4(r5 = object) -> returns to the original caller's lr */
Next object_runGuiSpriteStateHandler_811B9B4(void) {
    u32 return_address = LR;
    R6 = A_unk_2037780;
    run_state_handler_sub_811B9B4(G(S2008450, R5), &R0, &R2, &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── object_initGuiSprite ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
SpriteUpdateResult update_object_sprite_object_updateStateAndSprite(S2008450 *obj,
                                                                    Rec_counter_with_target_bonus_entity *entity);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);

enum {
    GUI_SPRITE_ID = 0x12,    /* entry of the GUI sprite table */
    GUI_SPRITE_FLAGS = 0x80, /* second flag byte of a GUI sprite */
    GUI_SPRITE_ANIMATION = 6,
    GUI_SPRITE_PRIORITY = 3,
    GUI_SPRITE_SUB_RECORD_A = 1, /* value for field +0xA of the sprite's sub-record */
    GUI_PALETTE_BANK_BASE = 0xB, /* the list index is added to this in the slot-list case */
    GUI_ACTION_SINGLE = 0,
    GUI_ACTION_SLOT_LIST = 4
};

/* object_initGuiSprite (0811B9D8): sets up the object's GUI sprite and runs its first update. */
SpriteUpdateResult init_gui_sprite_object_initGuiSprite(S2008450 *obj, Rec_counter_with_target_bonus_entity *entity) {
    u32 slot_index;
    u32 palette_bank;
    u32 action;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID, A_unk_2025AE8, (uintptr_t)obj, GUI_SPRITE_FLAGS);

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, GUI_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY, (ObjectHeader *)obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)obj, GUI_SPRITE_SUB_RECORD_A);

    /* Param1 selects the slot-list case, where ListIndex picks the slot value and palette bank. */
    if (obj->Param1 != 0) {
        slot_index = obj->ListIndex;
        slot_store_halfword_and_clear_field(off_811BA4C[slot_index], obj);
        palette_bank = slot_index + GUI_PALETTE_BANK_BASE;
    } else {
        slot_store_halfword_and_clear_field(off_811BA4C[0], obj);
        palette_bank = GUI_PALETTE_BANK_BASE;
    }
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(palette_bank, (ObjectHeader *)obj, (uintptr_t)obj);

    obj->CurState = CUR_STATE_UPDATE;
    action = (obj->Param1 != 0) ? GUI_ACTION_SLOT_LIST : GUI_ACTION_SINGLE;
    obj->CurAction = action;
    obj->Animation = GUI_SPRITE_ANIMATION;

    return update_object_sprite_object_updateStateAndSprite(obj, entity);
}

/* object_initGuiSprite: r5 = object pointer; r4 is preserved. */
Next object_initGuiSprite(void) {
    SpriteUpdateResult update =
        init_gui_sprite_object_initGuiSprite(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_updateStateAndSprite ── */
u32 counter_with_target_bonus(S2008450 *owner, Rec_counter_with_target_bonus_entity *entity);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void setup_sprite_from_object(S2008450 *sprite, Rec_clear_flagged_bits_object *object);
void select_state_and_load_animation(S2008450 *battleObject);

/* object_updateStateAndSprite (0811BA58): run the object's state handler, then,
 * unless its state is 4, pick an animation and load it. Always refresh the sprite. */

enum {
    /* state handlers, keyed by the state byte as a byte offset into the handler table */
    STATE_HANDLER_SETUP_SPRITE = 0,
    STATE_HANDLER_SELECT_STATE = 4,
    /* state whose animation reload is skipped */
    STATE_SKIP_ANIMATION = 4
};

/* obj: the object being updated. entity: the record its setup handler and
 * animation choice look at. Returns what the sprite update leaves behind. */
SpriteUpdateResult update_object_sprite_object_updateStateAndSprite(S2008450 *obj,
                                                                    Rec_counter_with_target_bonus_entity *entity) {
    /* Run the handler for the object's current state. */
    switch (obj->CurAction) {
    case STATE_HANDLER_SETUP_SPRITE:
        setup_sprite_from_object(obj, (Rec_clear_flagged_bits_object *)entity);
        break;
    case STATE_HANDLER_SELECT_STATE:
        select_state_and_load_animation(obj);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    /* The handler may change the state, so read it again. */
    if (obj->CurAction != STATE_SKIP_ANIMATION) {
        u32 animation = counter_with_target_bonus(obj, entity);
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, animation);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

Next object_updateStateAndSprite(void) {
    SpriteUpdateResult update =
        update_object_sprite_object_updateStateAndSprite(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sub_811BA88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_811BA88(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline void call_sprite_disableAlpha(ObjectHeader *r5) {
    disable_sprite_alpha(r5, (u32)(uintptr_t)r5);
}

ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader_sub_811BA88(ObjectHeader *r5) {
    zero_color_shader_slot(r5, (u32)(uintptr_t)r5);
}

void sprite_set_palette_from_object(Rec_clear_flagged_bits_object *battle_obj, ObjectHeader *sprite_arg);
/* generated wrapper: sprite_setPaletteFromObject calls its typed function sprite_set_palette_from_object directly (C values, no guest registers) */
static inline void call_sprite_setPaletteFromObject(ObjectHeader *sprite_arg,
                                                    Rec_clear_flagged_bits_object *battle_obj) {
    sprite_set_palette_from_object(battle_obj, sprite_arg);
}

void clear_flagged_bits(Rec_clear_flagged_bits_object *object, ObjectHeader *sprite);

enum {
    CHATBOX_SPRITE_STATE_GATE_FLAG = 0x80, /* while set, the sprite keeps the default state */
    INACTIVE_OBJECT_KIND = 0xC,            /* object kind that keeps the default state */
    SPRITE_STATE_ACTIVE_sub_811BA88 = 0x23,
    SETUP_SPRITE_ANIMATION = 6
};

/* Sets up a sprite from its owning object: picks the sprite's state byte from the
 * object's fields (unless the chatbox gate flag is set), stores it along with a
 * fixed animation byte, then resets the sprite's alpha, color shader and palette
 * and runs the object's follow-up update. */
void setup_sprite_from_object(S2008450 *sprite, Rec_clear_flagged_bits_object *object) {
    u32 sprite_state = 1; /* default state */

    /* The state only changes while the chatbox gate flag is clear. */
    if (call_chatbox_mask_eFlags2009F38_sub_811BA88(CHATBOX_SPRITE_STATE_GATE_FLAG)) {
        u32 kind = object->unk_0C;
        u32 total = object->unk_20 + object->unk_24;
        u32 limit = object->unk_1E;

        /* Active unless the kind is the inactive one, the total is zero, or the total equals the limit. */
        bool active = (kind != INACTIVE_OBJECT_KIND) && (total != 0) && (total != limit);
        if (active) {
            sprite_state = SPRITE_STATE_ACTIVE_sub_811BA88;
        }
    }

    sprite->Flags = sprite_state;
    sprite->Animation = SETUP_SPRITE_ANIMATION;

    call_sprite_disableAlpha((ObjectHeader *)sprite);
    call_sprite_zeroColorShader_sub_811BA88((ObjectHeader *)sprite);
    call_sprite_setPaletteFromObject((ObjectHeader *)sprite, object);
    clear_flagged_bits(object, (ObjectHeader *)sprite);
}

/* sub_811BA88(r5 = sprite, r6 = object) */
Next sub_811BA88(void) {
    setup_sprite_from_object(G(S2008450, R5), G(Rec_clear_flagged_bits_object, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_selectStateAndLoadAnimation_811BAC4 ── */
void set_palette_from_battle_object(S2008450 *entity);
void refresh_sprite_flags(S2008450 *battle_object);
u32 adjusted_count_from_object(S2008450 *obj);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

enum {
    FIRST_TABLE_CHIP_INDEX = 0x90, /* the chip index that gets the plain state */
    FIRST_CHIP_STATE_FLAGS = 1,    /* state byte for that chip */
    OTHER_CHIP_STATE_FLAGS = 0x23  /* state byte for every other chip */
};

/* battleObject_selectStateAndLoadAnimation_811BAC4 (0811BAC4-0811BAEC, THUMB)
 * Picks the object's state byte from its chip index, then refreshes its palette,
 * sprite flags and animation. */
void select_state_and_load_animation(S2008450 *battleObject) {
    u8 state = OTHER_CHIP_STATE_FLAGS;
    if (battleObject->ChipIndex == FIRST_TABLE_CHIP_INDEX) {
        state = FIRST_CHIP_STATE_FLAGS;
    }
    battleObject->Flags = state;

    set_palette_from_battle_object(battleObject);
    refresh_sprite_flags(battleObject);

    /* The adjusted count is the animation to play. */
    u32 animation = adjusted_count_from_object(battleObject);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)battleObject, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)battleObject);
}

/* battleObject_selectStateAndLoadAnimation_811BAC4: r5 = battle object */
Next battleObject_selectStateAndLoadAnimation_811BAC4(void) {
    select_state_and_load_animation(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_callClearScaleAndMakeUnscalable_811BAEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811BAEC(ObjectHeader *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale(scale_counter_addr, 0).offset_or_mask;
}

/* Clear the sprite's scale counter and rebuild the sprite as unscalable.
 * Does nothing else: all the work, and the results left behind, are the callee's.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void tail_clear_scale_counter_and_make_unscalable_with_offset_or_mask(ObjectHeader *sprite_addr, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811BAEC(sprite_addr, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void tail_clear_scale_counter_and_make_unscalable(ObjectHeader *sprite_addr) {
    u32 offset_or_mask = 0;
    tail_clear_scale_counter_and_make_unscalable_with_offset_or_mask(sprite_addr, &offset_or_mask);
}

/* sprite_callClearScaleAndMakeUnscalable_811BAEC(r5) -> r2, r3; lr = caller's return address */
Next sprite_callClearScaleAndMakeUnscalable_811BAEC(void) {
    u32 return_lr = LR; /* caller's return address (push {lr}) */
    tail_clear_scale_counter_and_make_unscalable_with_offset_or_mask(G(ObjectHeader, R5), &R3);
    LR = return_lr; /* the callee's bl overwrote LR (pop {pc}) */
    RETURN_TO_CALLER();
}

/* ── battleObject_getByte0cPlusSlotFlag_811BAF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sub_811BAF4(u32 index) {
    return battle_object_slot_address(index);
}

/* 0x10-byte battle object slot, layout as this function uses it */
typedef struct BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4 {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[14];
} BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4;

enum {
    /* table entry value that stands for battle object slot 0 */
    SLOT_TABLE_ENTRY_BASE = 0x90
};

/* Returns the owner's counter byte, plus 1 when the battle object slot
 * found from the table cell for `entity` has its second byte set.
 * The cell index is the sum of two u16 fields of entity, and the cell's
 * u16 gives the slot index. */
u32 counter_with_target_bonus(S2008450 *owner, Rec_counter_with_target_bonus_entity *entity) {
    u32 cellIndex = entity->unk_3C + entity->unk_3E;
    u32 slotIndex = word_2023FA0[cellIndex].unk_00 - SLOT_TABLE_ENTRY_BASE;

    /* The slot lookup returns its address as a u32, not yet as a typed pointer. */
    BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4 *slotAddress =
        (BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4 *)call_battleObject_getByIndex_813B780_sub_811BAF4(
            slotIndex);

    /* The counter is read after the call. */
    u32 counter = owner->Animation;
    if (slotAddress->unk_01 != 0) {
        counter++;
    }
    return counter;
}

/* battleObject_getByte0cPlusSlotFlag_811BAF4(r5 = owner, r6 = entity) -> r0 */
Next battleObject_getByte0cPlusSlotFlag_811BAF4(void) {
    R0 = counter_with_target_bonus(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    RETURN_TO_CALLER();
}

/* ── battle_getAdjustedCountFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780(u32 index) {
    return battle_object_slot_address(index);
}

enum {
    FIRST_SLOT_CHIP_INDEX = 0x90 /* chip index that maps to descriptor slot 0 */
};

/* 0x10-byte battle object descriptor slot, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 CountBonusFlag; /* nonzero adds 1 to the count */
    u8 pad_02[14];
} BattleObjectSlot;

/* battle_getAdjustedCountFromObject: adds 1 to the object's count byte
 * when the battle object looked up from its index has its flag byte set.
 * Returns the adjusted count. */
u32 adjusted_count_from_object(S2008450 *obj) {
    /* The slot index is the chip index relative to the first slot (wraps as in the original). */
    u32 index = obj->ChipIndex - FIRST_SLOT_CHIP_INDEX;

    BattleObjectSlot *slot = (BattleObjectSlot *)call_battleObject_getByIndex_813B780(index);
    /* Read the count only after the lookup, as the original does. */
    u32 count = obj->Animation;
    if (slot->CountBonusFlag != 0) {
        count++;
    }
    return count;
}

/* battle_getAdjustedCountFromObject(r5 = object) -> r0 */
Next battle_getAdjustedCountFromObject(void) {
    R0 = adjusted_count_from_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sprite_setPaletteFromObject(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteFromObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

enum {
    OBJECT_INDEX_BIAS = 0x90, /* subtracted from the table entry to get the slot index */
    PALETTE_ENTRY_STRIDE = 4  /* bytes between the entries looked up in word_2023FA0 */
};

/* 0x10-byte battle object slot, layout as this function uses it */
typedef struct BattleObjectSlot_sprite_setPaletteFromObject {
    u8 pad_00[3];
    u8 PaletteNumber; /* one more than the sprite palette index */
    u8 pad_04[12];
} BattleObjectSlot_sprite_setPaletteFromObject;

/* sprite_setPaletteFromObject: 0811BB30-0811BB50 THUMB
 * Picks the word_2023FA0 entry numbered by the sum of the object's two fields at
 * 0x3E and 0x3C, looks up the battle object slot it names, and gives the sprite
 * that slot's palette number minus one. */
void sprite_set_palette_from_object(Rec_clear_flagged_bits_object *battle_obj, ObjectHeader *sprite_arg) {
    u32 table_offset = (battle_obj->unk_3E + battle_obj->unk_3C) * PALETTE_ENTRY_STRIDE;
    u32 object_index = word_2023FA0[table_offset / sizeof(word_2023FA0[0])].unk_00 - OBJECT_INDEX_BIAS;

    /* the slot lookup returns the slot's address as a number */
    BattleObjectSlot_sprite_setPaletteFromObject *slot_address = (BattleObjectSlot_sprite_setPaletteFromObject *)
        call_battleObject_getByIndex_813B780_sprite_setPaletteFromObject(object_index);
    u32 palette = slot_address->PaletteNumber - 1;
    call_sprite_setPalette_sprite_setPaletteFromObject(palette, sprite_arg);
}

/* sprite_setPaletteFromObject: no results and no flags to set */
Next sprite_setPaletteFromObject(void) {
    sprite_set_palette_from_object(G(Rec_clear_flagged_bits_object, R6), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sprite_setPaletteFromBattleObject(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteFromBattleObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* 0x10-byte battle object descriptor slot, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 PaletteNumber; /* one-based */
    u8 pad_04[12];
} BattleObjectSlot_sprite_setPaletteFromBattleObject;

enum {
    FIRST_BATTLE_OBJECT_ID = 0x90 /* entity's stored id of the descriptor in slot 0 */
};

/* sprite_setPaletteFromBattleObject: 0811BB50-0811BB64 THUMB
 * Looks up the battle object whose index is stored in the entity and
 * applies its palette (stored one-based) to the sprite. */
void set_palette_from_battle_object(S2008450 *entity) {
    u32 slotIndex = entity->ChipIndex - FIRST_BATTLE_OBJECT_ID;
    /* the lookup returns the slot's address as a number */
    BattleObjectSlot_sprite_setPaletteFromBattleObject *slot = (BattleObjectSlot_sprite_setPaletteFromBattleObject *)
        call_battleObject_getByIndex_813B780_sprite_setPaletteFromBattleObject(slotIndex);

    u32 paletteIndex = slot->PaletteNumber - 1;
    call_sprite_setPalette_sprite_setPaletteFromBattleObject(paletteIndex, (ObjectHeader *)entity);
}

/* sprite_setPaletteFromBattleObject(r5 = entity); no results, flags not used by callers */
Next sprite_setPaletteFromBattleObject(void) {
    set_palette_from_battle_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk2cMaskFromIndexedTable_811BB64 ── */
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    PART_ID_BASE = 0x90, /* subtracted from the part ids of the list */
    SHAPE_SIDE = 7,      /* cells of a part shape's side; the outer columns are not used */
    SHAPE_LAST_COLUMN = 5
};

enum { PART_SHAPE_UNTURNED = 0 };

#define PART_MASK_FIRST_BIT 0x08000000u

/* A mask with a bit for each cell of the shape from its second row down, columns 1 to 5, from
 * first_bit downwards; the bits of the cells that the part covers are 0. The mask has room for
 * more rows than a shape has: the original also reads the bytes behind it. */
static u32 uncovered_cells_mask(const u8 *shape, u32 first_bit) {
    u32 mask = -1;
    u32 bit = first_bit;

    for (u32 row = 1; row <= SHAPE_SIDE; row++) {
        for (u32 column = 1; column <= SHAPE_LAST_COLUMN; column++) {
            if (shape[row * SHAPE_SIDE + column] != 0) {
                mask &= ~bit;
            }
            bit >>= 1;
        }
    }
    return mask;
}

/* Give the sprite the mask of the cells that the selected part covers. */
void clear_flagged_bits(Rec_clear_flagged_bits_object *object, ObjectHeader *sprite) {
    u32 part = word_2023FA0[object->unk_3E + object->unk_3C].unk_00 - PART_ID_BASE;
    const u8 *shape = run_object_ai_action(part, PART_SHAPE_UNTURNED, unk_2009F00);
    store_script_param(sprite, uncovered_cells_mask(shape, PART_MASK_FIRST_BIT));
}

/* sprite_setUnk2cMaskFromIndexedTable_811BB64(r5 = sprite, r6 = menu) -> r2 */
Next sprite_setUnk2cMaskFromIndexedTable_811BB64(void) {
    clear_flagged_bits(G(Rec_clear_flagged_bits_object, R6), G(ObjectHeader, R5));
    R2 = 0; /* the mask bit, shifted out */
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk2cMaskFromObjectTable_811BBB8 ── */
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    FIRST_TABLE_CHIP_INDEX_sprite_setUnk2cMaskFromObjectTable_811BBB8 = 0x90, /* chip index that maps to AI record 0 */
    AI_ACTION_GET_TABLE = 0, /* dispatcher action whose result is the record's table */
    TABLE_HEADER_SIZE = 8,
    FLAG_ROWS = 7,
    FLAGS_PER_ROW = 5,
    ROW_PADDING_SIZE = 2,
    FIRST_FLAG_BIT = 27
};

/* layout as this function uses it: a header, then rows of flag bytes with padding after each row */
typedef struct {
    u8 pad_00[TABLE_HEADER_SIZE];
    struct {
        u8 Flags[FLAGS_PER_ROW];
        u8 pad_05[ROW_PADDING_SIZE];
    } Rows[FLAG_ROWS];
} AiFlagTable;

/* Build the 32-bit flag mask from one AI table. The mask starts as all ones;
 * each flag in order, from bit 27 down, clears its mask bit when its byte is nonzero.
 * Flags past bit 0 are still read but change nothing. */
static u32 build_flag_mask(const AiFlagTable *table) {
    u32 mask = ~0u;
    u32 bit = 1u << FIRST_FLAG_BIT;
    for (u32 row = 0; row < FLAG_ROWS; row++) {
        for (u32 col = 0; col < FLAGS_PER_ROW; col++) {
            if (table->Rows[row].Flags[col] != 0) {
                mask &= ~bit;
            }
            bit >>= 1;
        }
    }
    return mask;
}

/* Look up the battle object's AI table, build its flag mask, and hand the mask to the sprite code. */
void refresh_sprite_flags(S2008450 *battle_object) {
    u32 table_index = battle_object->ChipIndex - FIRST_TABLE_CHIP_INDEX_sprite_setUnk2cMaskFromObjectTable_811BBB8;
    /* the dispatcher returns the table's address as a number */
    const AiFlagTable *table = (const AiFlagTable *)run_object_ai_action(table_index, AI_ACTION_GET_TABLE, unk_2009F00);
    u32 mask = build_flag_mask(table);
    store_script_param((ObjectHeader *)battle_object, mask);
}

/* sprite_setUnk2cMaskFromObjectTable_811BBB8: input r5 = battle object. Nothing is returned in r0-r3. */
Next sprite_setUnk2cMaskFromObjectTable_811BBB8(void) {
    refresh_sprite_flags(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setWindowStateIfInUse_811BC00 ── */
/* An entry of the 0x58-byte struct array at eStructArr2008450, layout as this function uses it. */
typedef struct {
    u8 InUse;
    u8 pad_01[8];
    u8 State;
    u8 pad_0A[4];
    u16 unk_0E;
    u8 pad_10[8];
    u16 unk_18;
} WindowRecord;

/* What the window update leaves behind: the result value and what the entry lookup found. */

StructEntryLookup lookup_struct_entry(u32 index);

/* Look up the window entry for lookupKey and, if it is in use, store its state values. */
WindowStateUpdate update_window_state(u32 stateWord, u32 stateByte, u32 lookupKey, u32 extraWord) {
    StructEntryLookup found = lookup_struct_entry(lookupKey);
    WindowStateUpdate update = {found.flagByte, found.address, found.offset, found.flagByte};

    if (found.flagByte != 0) {
        WindowRecord *window = (WindowRecord *)found.address;
        window->unk_0E = stateWord;
        window->unk_18 = extraWord;
        window->State = stateByte;
        update.value = stateByte;
    }
    return update;
}

/* Set the state of the window entry for lookupKey if it is in use.
 * Returns stateByte if the entry was written, otherwise its in-use byte. */
u32 set_window_state_if_in_use(u32 stateWord, u32 stateByte, u32 lookupKey, u32 extraWord) {
    return update_window_state(stateWord, stateByte, lookupKey, extraWord).value;
}

Next battle_setWindowStateIfInUse_811BC00(void) {
    WindowStateUpdate update = update_window_state(R0, R1, R2, R3);
    R2 = update.entryOffset;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinatesIfEntityExists ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *sprite;
    bool notFound;
} call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists
call_getStructFrom2008450_sprite_setCoordinatesIfEntityExists(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_setCoordinates_sprite_setCoordinatesIfEntityExists(u32 x, u32 y, BattleObject *sprite) {
    return set_sprite_coordinates(x, y, sprite).block;
}

/* Sets the x/y position of the sprite of the given entity, if the entity is in use.
 * If the entity does not exist, nothing is written and entryValue is returned unchanged.
 * Otherwise returns the value produced by the coordinate setter. */
u32 set_sprite_coords_if_entity_exists(u32 x, u32 y, u32 entityId, u32 entryValue) {
    call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists lookup =
        call_getStructFrom2008450_sprite_setCoordinatesIfEntityExists(entityId);
    if (lookup.notFound) { /* entity not in use */
        return entryValue;
    }
    return call_sprite_setCoordinates_sprite_setCoordinatesIfEntityExists(x, y, lookup.sprite);
}

/* Adapter: x = R0, y = R1, entity id = R2, entry value = R3.
 * The original saves and restores the fifth register around its calls, so it is written back. */
Next sprite_setCoordinatesIfEntityExists(void) {
    u32 savedR5 = R5;
    set_sprite_coords_if_entity_exists(R0, R1, R2, R3);
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── object_runStateHandler_811BC44 ── */
/*
 * object_runStateHandler_811BC44: Proposed name: entity_dispatchStateTableHandler_811BC44. Reads the entity's state byte at offset
 * 8 and calls the matching handler from a four-entry table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BC44-0811BC68 THUMB, bn6f asm32.s:30439). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811BC44_typed) */
static Next L_object_runStateHandler_811BC44(void) {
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
L_0811BC44:;
    /* 0811BC44: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BC46: ldr r0, off_811BC54 // =off_811BC58 */
    r0 = A_off_811BC58;
    /* 0811BC48: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811BC4A: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811BC4C: mov lr, pc */
    lr = 0x811BC50;
    /* 0811BC4E: bx r0 */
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
        if (__builtin_expect(cpu.ret != (u32)0x811BC50, 0)) {
            RET_MISMATCH(0x811BC50);
        }
    }
    /* 0811BC50: pop {pc} */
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
static u32 sub_811BC44_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_object_runStateHandler_811BC44);
    LR = return_address;
    return R0;
}

/*
 * object_runStateHandler_811BC44(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_runStateHandler_811BC44(void) {
    R0 = sub_811BC44_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_initWindowGuiSprite_811BC68 ── */
/*
 * battle_initWindowGuiSprite_811BC68: Proposed name: battle_initWindowGuiSprite_811BC68. Sets up a GUI sprite
 * for a window object (type byte 0x23, sprite 0x29, animation 3, palette 0, priority 2, sub-record fields),
 * sets the state byte to 4, then runs one sprite update step.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BC68-0811BCD8 THUMB, bn6f asm32.s:30460). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initWindowGuiSprite_811BC68_typed) */
static Next L_battle_initWindowGuiSprite_811BC68(void) {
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
L_0811BC68:;
    /* 0811BC68: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BC6A: mov r0, #0x23 */
    r0 = 0x23;
    /* 0811BC6C: strb r0, [r5] */
    ST8(r5, r0);
    /* 0811BC6E: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0811BC70: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0811BC72: ldr r1, off_811BCC8 // =off_811BCCC */
    r1 = A_off_811BCCC;
    /* 0811BC74: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0811BC76: mov r0, #0x29 */
    r0 = 0x29;
    /* 0811BC78: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811BC7C | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811BC7C);
        SYNC_CHECK(0x811BC7C, R5);
        lr = LR;
        RET_ASSERT(0x811BC7C);
    }
    /* 0811BC7C: mov r0, #3 */
    r0 = 3;
    /* 0811BC7E: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BC82 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811BC82);
        SYNC_CHECK(0x811BC82, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BC82);
    }
    /* 0811BC82: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811BC86 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811BC86);
        SYNC_CHECK(0x811BC86, R5);
        lr = LR;
        RET_ASSERT(0x811BC86);
    }
    /* 0811BC86: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811BC8A | 1u;
        CALL_LEAF(sprite_noShadow, 0x811BC8A);
        SYNC_CHECK(0x811BC8A, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811BC8A);
    }
    /* 0811BC8A: mov r0, #0 */
    r0 = 0;
    /* 0811BC8C: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BC90 | 1u;
        CALL_LEAF(sprite_setPalette, 0x811BC90);
        SYNC_CHECK(0x811BC90, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BC90);
    }
    /* 0811BC90: mov r0, #2 */
    r0 = 2;
    /* 0811BC92: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x811BC96 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811BC96);
        SYNC_CHECK(0x811BC96, R5);
        lr = LR;
        RET_ASSERT(0x811BC96);
    }
    /* 0811BC96: ldr r0, off_811BCB8 // =off_811BCBC */
    r0 = A_off_811BCBC;
    /* 0811BC98: ldrb r1, [r5,#5] */
    r1 = LD8(r5 + 5);
    /* 0811BC9A: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0811BC9C: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811BC9E: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BCA2 | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811BCA2);
        SYNC_CHECK(0x811BCA2, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BCA2);
    }
    /* 0811BCA2: mov r0, #8 */
    r0 = 8;
    /* 0811BCA4: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x811BCA8 | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811BCA8);
        SYNC_CHECK(0x811BCA8, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811BCA8);
    }
    /* 0811BCA8: mov r0, #3 */
    r0 = 3;
    /* 0811BCAA: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BCAE | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811BCAE);
        SYNC_CHECK(0x811BCAE, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BCAE);
    }
    /* 0811BCAE: mov r0, #4 */
    r0 = 4;
    /* 0811BCB0: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811BCB2: bl sprite_runUpdateStep_811BD34 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811BCB6 | 1u;
        CALL_LEAF(sprite_runUpdateStep_811BD34, 0x811BCB6);
        SYNC_CHECK(0x811BCB6, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811BCB6);
    }
    /* 0811BCB6: pop {pc} */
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
static u32 battle_initWindowGuiSprite_811BC68_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_initWindowGuiSprite_811BC68);
    LR = return_address;
    return R0;
}

/*
 * battle_initWindowGuiSprite_811BC68(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initWindowGuiSprite_811BC68(void) {
    R0 = battle_initWindowGuiSprite_811BC68_typed(R5);
    return DONE;
}

/* ── text_loadWindowGlyphs ── */
/*
 * text_loadWindowGlyphs: Selects one of the text engine's three glyph buffers by a window-id byte and has the
 * text-gfx renderer copy that window's glyphs into its VRAM tile slot, then marks the window loaded.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BCD8-0811BD34 THUMB, bn6f asm32.s:30510). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is text_loadWindowGlyphs_typed) */
static Next L_text_loadWindowGlyphs(void) {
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
        cpu.nz = nz;                                                                                                   \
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
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_0811BCD8:;
    /* 0811BCD8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0811BCDA: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 0811BCDC: ldrb r7, [r5,#5] */
    r7 = LD8(r5 + 5);
    /* 0811BCDE: ldr r4, off_811BD04 // =dword_811BD30 */
    r4 = A_dword_811BD30;
    /* 0811BCE0: ldrb r1, [r4,r7] */
    r1 = LD8(r4 + r7);
    /* 0811BCE2: ldr r0, off_811BD08 // =eTextScript201BF20 */
    r0 = A_eTextScript201BF20;
    /* 0811BCE4: ldr r2, off_811BD0C // =off_811BD10 */
    r2 = A_off_811BD10;
    /* 0811BCE6: lsl r7, r7, #2 */
    r7 = (r7 << 2);
    /* 0811BCE8: ldr r2, [r2,r7] */
    r2 = LD32(r2 + r7);
    /* 0811BCEA: ldr r3, off_811BD1C // =byte_811BD20 */
    r3 = A_byte_811BD20;
    /* 0811BCEC: ldr r3, [r3,r7] */
    r3 = LD32(r3 + r7);
    /* 0811BCEE: mov r4, #9 */
    r4 = 9;
    /* 0811BCF0: mov r5, #1 */
    r5 = 1;
    /* 0811BCF2: ldr r6, off_811BD2C // =textFontGlyphTiles_86A5D60 */
    r6 = A_textFontGlyphTiles_86A5D60;
    /* 0811BCF4: mov r7, #0 */
    r7 = 0;
    /* 0811BCF6: bl renderTextGfx_8045F8C */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x811BCFA | 1u;
        CALL_LEAF(renderTextGfx_8045F8C, 0x811BCFA);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x811BCFA);
    }
    /* 0811BCFA: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 0811BCFC: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 0811BCFE: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811BD00: pop {r4-r7,pc} */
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
static u32 text_loadWindowGlyphs_typed(u32 text_window_struct) {
    R5 = text_window_struct;
    u32 return_address = LR;
    run(L_text_loadWindowGlyphs);
    LR = return_address;
    return R0;
}

/*
 * text_loadWindowGlyphs(r5 = text_window_struct) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next text_loadWindowGlyphs(void) {
    R0 = text_loadWindowGlyphs_typed(R5);
    return DONE;
}

/* ── sprite_runUpdateStep_811BD34 ── */
/*
 * sprite_runUpdateStep_811BD34: Proposed name: sprite_runUpdateStep_811BD34. Wrapper that runs one sprite
 * update step by calling sprite_update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BD34-0811BD3C THUMB, bn6f asm32.s:30555). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_runUpdateStep_811BD34_typed) */
static Next L_sprite_runUpdateStep_811BD34(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811BD34:;
    /* 0811BD34: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BD36: bl sprite_update */
    {
        LR = (u32)0x811BD3A | 1u;
        CALL_LEAF(sprite_update, 0x811BD3A);
        lr = LR;
        RET_ASSERT(0x811BD3A);
    }
    /* 0811BD3A: pop {pc} */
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
static u32 sprite_runUpdateStep_811BD34_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_runUpdateStep_811BD34);
    LR = return_address;
    return R0;
}

/*
 * sprite_runUpdateStep_811BD34(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sprite_runUpdateStep_811BD34(void) {
    R0 = sprite_runUpdateStep_811BD34_typed(R5);
    return DONE;
}

/* ── sprite_makeUnscalableWrapper ── */
/*
 * sprite_makeUnscalableWrapper: Thin wrapper that calls sprite_clearScaleCounterAndMakeUnscalable on the sprite
 * passed in r0, likely an alternate entry point (e.g. for a callback table).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BD3C-0811BD64 THUMB, bn6f asm32.s:30566). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_makeUnscalableWrapper_typed) */
static Next L_sprite_makeUnscalableWrapper(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811BD3C:;
    /* 0811BD3C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BD3E: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811BD42 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811BD42);
        lr = LR;
        RET_ASSERT(0x811BD42);
    }
    /* 0811BD42: pop {pc} */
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
static u32 sprite_makeUnscalableWrapper_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_makeUnscalableWrapper);
    LR = return_address;
    return R0;
}

/*
 * sprite_makeUnscalableWrapper(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_makeUnscalableWrapper(void) {
    R0 = sprite_makeUnscalableWrapper_typed(R5);
    return DONE;
}

/* ── submenu_runModeHandler_811BD64 ── */
/* Run the submenu's current mode handler.
 * The mode byte of the object (its current state) is a byte offset into the three-entry
 * mode handler table. */

enum { MODE_SELECTED_NAVI_SPRITE = 0, MODE_OBJECT_UPDATE = 4, MODE_UNSCALABLE_SPRITE = 8 };

void setup_navi_sprite(S2008450 *sprite, u32 *data_address, u32 *last_value);
void dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object, u32 *data_address,
                                                                u32 *last_value);
void sprite_make_unscalable_mode_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask);

/* data_address receives the data that the object update used last, offset_or_mask the value that it or
 * the unscalable mode leaves. */
static void run_submenu_mode(S2008450 *sprite, u32 *data_address, u32 *offset_or_mask) {
    /* The mode byte and the object update use the battle object layout of the same memory. */
    BattleObject *object = (BattleObject *)sprite;

    switch (object->CurState) {
    case MODE_SELECTED_NAVI_SPRITE:
        setup_navi_sprite(sprite, data_address, offset_or_mask);
        break;
    case MODE_OBJECT_UPDATE:
        dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(object, data_address, offset_or_mask);
        break;
    case MODE_UNSCALABLE_SPRITE:
        sprite_make_unscalable_mode_with_offset_or_mask(sprite, offset_or_mask);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* submenu_runModeHandler_811BD64(r5 = object) -> r2, r3 as the mode handler leaves them */
Next submenu_runModeHandler_811BD64(void) {
    u32 saved_r6 = R6;
    run_submenu_mode(G(S2008450, R5), &R2, &R3);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── petSprite_setupSelectedNaviSprite_811BD88 ── */
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 read_event_byte_200AD04(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 init_pet_navi_sprite(u32 slot_index, S2008450 *sprite_record, u32 r3_in);
void dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object, u32 *data_address,
                                                                u32 *last_value);

enum {
    SELECTED_NAVI_FRAME_BASE = 0x0B,   /* added to a nonzero selected navi to get its frame */
    NAVI_STATS_FRAME_OFFSET = 0x17,    /* NaviStats byte used as the frame when no navi is selected */
    ALTERNATE_FRAME_SHIFT = 0x17,      /* moves a stats frame to its alternate set */
    ALTERNATE_FRAME_BLOCK_FLAG = 0x163 /* story flag that keeps the normal set */
};

/* Sets up the PET navi sprite: marks it active, picks its frame from the navi data,
 * stores the frame, refreshes the visual and dispatches it.
 * data_address and last_value receive what the object update leaves. */
void setup_navi_sprite(S2008450 *sprite, u32 *data_address, u32 *last_value) {
    sprite->Flags = OBJECT_FLAG_ACTIVE;

    CurPETNaviInfo selected = read_cur_pet_navi();
    u32 lookup_address = selected.game_state; /* handed on to the visual setup */
    u32 frame;

    if (selected.navi != 0) {
        frame = selected.navi + SELECTED_NAVI_FRAME_BASE;
    } else {
        NaviStatsByteResult stat = find_curpet_navi_stats_byte(selected.navi, NAVI_STATS_FRAME_OFFSET);
        frame = stat.value;
        lookup_address = stat.entry;

        /* Use the alternate set only when the event byte is nonzero and the flag is clear. */
        if (read_event_byte_200AD04() != 0) {
            EventFlagByte flag =
                story_flag_test_from_immediate(ALTERNATE_FRAME_BLOCK_FLAG >> 8, ALTERNATE_FRAME_BLOCK_FLAG & 0xFF);
            lookup_address = flag.address;
            if ((flag.value & flag.mask) == 0) {
                frame += ALTERNATE_FRAME_SHIFT;
            }
        }
    }

    sprite->AnimationWord = frame;
    init_pet_navi_sprite(frame, sprite, lookup_address);
    sprite->CurState = CUR_STATE_UPDATE;
    dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC((BattleObject *)sprite, data_address, last_value);
}

/* petSprite_setupSelectedNaviSprite_811BD88(r5 = sprite) -> r2, r3; r4 is kept */
Next petSprite_setupSelectedNaviSprite_811BD88(void) {
    u32 kept = R4;
    setup_navi_sprite(G(S2008450, R5), &R2, &R3);
    R4 = kept;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchObjectUpdate_811BDCC ── */
u32 forward_adjust_sprite_offset(S2008450 *obj);
u8 read_object_status_flag(Rec_read_object_status_flag_obj *obj);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Byte offsets into the per-state handler table (A_off_811BDE8). */
enum { STATE_ADJUST_SPRITE = 0 };

/* Run the object's state handler, then update the sprite unless its status
 * flag is zero. data_address receives the address of the status flag table, or of the palette record
 * if the sprite was updated; last_value what the state handler or the sprite update left last. */
void dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object, u32 *data_address,
                                                                u32 *last_value) {
    *last_value = 0;
    switch (object->CurAction) {
    case STATE_ADJUST_SPRITE:
        *last_value = forward_adjust_sprite_offset((S2008450 *)object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
    *data_address = A_byte_811BF94;
    if (read_object_status_flag((Rec_read_object_status_flag_obj *)object) != 0) {
        SpriteUpdateResult update = sprite_update_frame((ObjectHeader *)object);
        *data_address = update.palette_record;
        *last_value = update.last_sub_frame;
    }
}

/* sprite_dispatchObjectUpdate_811BDCC(r5 = object) -> r2, r3 */
Next sprite_dispatchObjectUpdate_811BDCC(void) {
    dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(G(BattleObject, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_callAdjustByOffset_811BDEC ── */
u32 adjust_sprite_offset(S2008450 *obj);

/* Repositions the object's sprite by its per-type offset and returns the callee's result. */
u32 forward_adjust_sprite_offset(S2008450 *obj) {
    return adjust_sprite_offset(obj);
}

/* sprite_callAdjustByOffset_811BDEC(r5) -> r3 */
Next sprite_callAdjustByOffset_811BDEC(void) {
    R3 = forward_adjust_sprite_offset(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_makeSpriteUnscalableMode_811BDF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalableMode_811BDF4(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clears the sprite's scale counter and makes it unscalable. The original is a pure
 * tail-forward: it calls the sprite routine and returns straight to its caller, so the
 * callee's registers and flags are left as they are.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void sprite_make_unscalable_mode_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalableMode_811BDF4(sprite,
                                                                                                    offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void sprite_make_unscalable_mode(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    sprite_make_unscalable_mode_with_offset_or_mask(sprite, &offset_or_mask);
}

/* submenu_makeSpriteUnscalableMode_811BDF4(r5 = sprite) -> callee's r0-r7, flags, lr */
Next submenu_makeSpriteUnscalableMode_811BDF4(void) {
    sprite_make_unscalable_mode_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionByStructIndex_811BDFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *entry;
    bool z;
} call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC
call_getStructFrom2008450_sprite_setPositionByStructIndex_811BDFC(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC){result.address,
                                                                                      result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setPositionByStructIndex_811BDFC(u32 x, u32 y,
                                                                                      BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Sets a sprite's coordinates from the struct at the given index, if that struct exists.
 * x, y: the two coordinate values, passed through to sprite_setCoordinates.
 * structIndex: index looked up by getStructFrom2008450.
 * callerValue: the caller's value of this argument. The original's pop restores it on every path,
 * so it is returned unchanged. */
u32 set_position_by_struct_index(u32 x, u32 y, u32 structIndex, u32 callerValue) {
    call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC found =
        call_getStructFrom2008450_sprite_setPositionByStructIndex_811BDFC(structIndex);
    if (found.z) {
        return callerValue; /* no struct at that index: nothing to do */
    }
    call_sprite_setCoordinates_sprite_setPositionByStructIndex_811BDFC(x, y, found.entry);
    return callerValue;
}

/* sprite_setPositionByStructIndex_811BDFC(r0 = x, r1 = y, r2 = struct index, r5 preserved) */
Next sprite_setPositionByStructIndex_811BDFC(void) {
    R5 = set_position_by_struct_index(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── petSprite_setVisualForSelectedNavi_811BE1C ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    GUI_SPRITE_INIT_BYTE3 = 0x80, /* sprite byte 3 set up by the GUI sprite init */
    PET_SPRITE_PALETTE_BANK = 4,
    PET_SPRITE_PRIORITY = 2,
    PET_SPRITE_SLOT_HALFWORD = 0x120, /* halfword stored in the sprite's slot */
    KIND_CUR_PET_NAVI = 0x17,         /* kind that depends on the current PET Navi */
    NAVI_STATS_PALETTE_CHECK_OFFSET = 0x0E,
    NAVI_STATS_NO_DATA = 0xFF, /* stats byte value when there is no data */
    PALETTE_NO_NAVI_DATA = 0x0C
};

/* Initialize the GUI sprite for the selected navi's slot: sprite, animation, palette,
 * priority and screen position. A slot without a sprite is only marked active. */
u32 init_pet_navi_sprite(u32 slot_index, S2008450 *sprite_record, u32 block_if_no_sprite) {
    sprite_record->Flags = OBJECT_FLAG_ACTIVE;

    /* A zero sprite id means the slot has no sprite. */
    u32 sprite_id = byte_811BF94[slot_index];
    if (sprite_id == 0) {
        return block_if_no_sprite;
    }

    init_gui_sprite_initGuiSprite_8002770(sprite_id, 1, (uintptr_t)sprite_record, GUI_SPRITE_INIT_BYTE3);

    sprite_record->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite_record, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite_record);
    set_sprite_no_shadow((ObjectHeader *)sprite_record);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(
        PET_SPRITE_PALETTE_BANK, (ObjectHeader *)sprite_record, (uintptr_t)sprite_record);

    /* The current PET Navi's kind checks a stats byte: a Navi without data has its
     * own palette. Every other case reads the palette table by kind. */
    u8 kind = sprite_record->Animation;
    u8 palette_index;
    if (kind == KIND_CUR_PET_NAVI) {
        u8 navi = read_cur_pet_navi().navi;
        u8 stat_byte = find_curpet_navi_stats_byte(navi, NAVI_STATS_PALETTE_CHECK_OFFSET).value;
        if (stat_byte == NAVI_STATS_NO_DATA) {
            palette_index = PALETTE_NO_NAVI_DATA;
        } else {
            palette_index = byte_811BFD8[KIND_CUR_PET_NAVI];
        }
    } else {
        palette_index = byte_811BFD8[kind];
    }
    set_sprite_palette(palette_index, (ObjectHeader *)sprite_record);

    slot_store_halfword_and_clear_field(PET_SPRITE_SLOT_HALFWORD, sprite_record);
    set_sprite_priority_sprite_setPriority_8002E14(PET_SPRITE_PRIORITY, (ObjectHeader *)sprite_record);

    /* Per-kind visual variant. The kind is read again after the sprite helpers. */
    u8 variant_kind = sprite_record->Animation;
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)sprite_record, byte_811BFB6[variant_kind]);

    /* Per-kind screen position (signed x, y). */
    u8 position_kind = sprite_record->Animation;
    const Rec_byte_811BF0C *position = &byte_811BF0C[position_kind];
    s16 x = position->unk_00;
    s16 y = position->unk_02;
    return set_sprite_coordinates(x, y, (BattleObject *)sprite_record).block;
}

Next petSprite_setVisualForSelectedNavi_811BE1C(void) {
    u32 object = R5;
    init_pet_navi_sprite(R0, G(S2008450, R5), R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_checkStatusFlag_811BE90 ── */
/* Reads the status byte of the object in r5: the byte at table[obj->field_0xC].
 * Returns the byte; the caller only needs its zero/nonzero state. */
u8 read_object_status_flag(Rec_read_object_status_flag_obj *obj) {
    u32 index = obj->unk_0C;
    return byte_811BF94[index];
}

/* object_checkStatusFlag_811BE90(r5 = object) -> flags (N/Z from the byte), r2 = table base */
Next object_checkStatusFlag_811BE90(void) {
    u8 flag = read_object_status_flag(G(Rec_read_object_status_flag_obj, R5));
    R2 = A_byte_811BF94;
    SET_FLAGS_NZ(flag);
    RETURN_TO_CALLER();
}

/* ── adjustSpriteByOffset_811BE9C ── */
/* Sprite position offset table (signed 16-bit dx,dy pairs indexed by sprite ID). */
#define SPRITE_OFFSET_TABLE byte_811BF0C

/* Sprite attribute flag table (one byte per sprite ID). */
#define SPRITE_FLAG_TABLE byte_811BF94

/* Values written to the sprite object's first byte after repositioning. */
#define SPRITE_ATTR_NORMAL  0x01
#define SPRITE_ATTR_SPECIAL 0x23

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Reposition a sprite by its per-type offset, then tag it normal or special.
 * Returns the address of the sprite position block that was written.
 * The sprite ID is re-read for the tag after the position has been set. */
u32 adjust_sprite_offset(S2008450 *obj) {
    SpriteCoords pos = sprite_get_coordinates((BattleObject *)obj);

    const Rec_byte_811BF0C *offset = &(SPRITE_OFFSET_TABLE)[obj->Animation];
    u32 new_x = pos.x + offset->unk_00;
    u32 new_y = pos.y + offset->unk_02;
    SpriteBlock block = set_sprite_coordinates(new_x, new_y, (BattleObject *)obj);

    u8 *flag_table = SPRITE_FLAG_TABLE;
    obj->Flags = flag_table[obj->Animation] != 0 ? SPRITE_ATTR_SPECIAL : SPRITE_ATTR_NORMAL;

    return block.block;
}

/* adjustSpriteByOffset_811BE9C(r5 = sprite object ptr) -> r3 = sprite position block */
Next adjustSpriteByOffset_811BE9C(void) {
    R3 = adjust_sprite_offset(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── struct_setRecordStatusByKind_811BED4 ── */
/* Status byte stamped on a record whose kind is marked (non-zero) in byte_811BF94. */
enum { RECORD_STATUS_MARKED_KIND = 0x23 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_sub_811BED4_address *address;
    bool z;
} call_getStructFrom2008450_result_sub_811BED4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811BED4 call_getStructFrom2008450_sub_811BED4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811BED4){
        G(Rec_getStructFrom2008450_result_sub_811BED4_address, result.address), result.flagByte == 0};
}

/* Set the status byte of a record in the shared structure pool according to its kind.
 * Does nothing if the record's status byte is zero (not in use).
 * enable_flag == 0 stores 1 unconditionally; otherwise a marked kind gets RECORD_STATUS_MARKED_KIND
 * and any other kind gets 1. */
void set_object_state_byte(u32 enable_flag, u32 object_id) {
    call_getStructFrom2008450_result_sub_811BED4 found = call_getStructFrom2008450_sub_811BED4(object_id);
    if (found.z) {
        return;
    }

    u32 status = 1;
    if (enable_flag != 0) {
        u8 kind = found.address->unk_0C;
        u8 kind_is_marked = byte_811BF94[kind];
        if (kind_is_marked != 0) {
            status = RECORD_STATUS_MARKED_KIND;
        }
    }
    found.address->unk_00 = status;
}

/* struct_setRecordStatusByKind_811BED4(r0 = enable flag, r1 = object id) -> no results; r5 and r7 preserved */
Next struct_setRecordStatusByKind_811BED4(void) {
    set_object_state_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_spawnObjectType23 ── */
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
SpriteUpdateResult update_sprite_and_pass_results(ObjectHeader *sprite);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);

enum {
    SPAWNED_SPRITE_ID = 0x34,
    /* assumed: the sprite byte 3 value used by this entry of the sprite initializer is 0 */
    SPAWNED_SPRITE_BYTE3 = 0,
    FIRST_SPAWN_ANIMATION = 8,   /* the object's animation is this plus its slot */
    SPAWN_SLOT_HALFWORD = 0x1F8, /* halfword stored in the object's sprite slot */
    SPAWN_PALETTE_BANK = 0xB
};

/* Spawn a type-0x23 sprite object, place it by its slot and run its first sprite update. */
static SpriteUpdateResult spawn_object_type23(S2008450 *object, u32 fallbackSprite) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(SPAWNED_SPRITE_ID, fallbackSprite, (uintptr_t)object, SPAWNED_SPRITE_BYTE3);

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, object->Param1 + FIRST_SPAWN_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    slot_store_halfword_and_clear_field(SPAWN_SLOT_HALFWORD, object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(SPAWN_PALETTE_BANK, (ObjectHeader *)object,
                                                                     (uintptr_t)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(0, (ObjectHeader *)object);

    /* Position comes from a table of (x, y) byte pairs, indexed by the object's slot. */
    {
        const Rec_dword_811C078 *position = &dword_811C078 + object->Param1;
        set_sprite_coordinates(position->unk_00, position->unk_01, (BattleObject *)object);
    }

    object->CurState = CUR_STATE_UPDATE;
    return update_sprite_and_pass_results((ObjectHeader *)object);
}

/* sprite_spawnObjectType23: r5 = object, r1 = second argument, passed on to the sprite initializer. */
Next sprite_spawnObjectType23(void) {
    u32 saved_r5 = R5;
    SpriteUpdateResult result = spawn_object_type23(G(S2008450, R5), R1);
    R0 = result.sub_frame_offset;
    R1 = result.palette_row;
    R3 = result.last_sub_frame;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_callUpdate_811C07C ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advance the object's sprite by calling sprite_update, and hand its results
 * back to the caller unchanged. */
SpriteUpdateResult update_sprite_and_pass_results(ObjectHeader *sprite) {
    return sprite_update_frame(sprite);
}

Next sprite_callUpdate_811C07C(void) {
    SpriteUpdateResult result = update_sprite_and_pass_results(G(ObjectHeader, R5));
    R0 = result.sub_frame_offset;
    R1 = result.palette_row;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_callClearScaleCounter_811C084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C084(S2008450 *scale_counter_addr,
                                                                                      u32 *value, u32 *mask_or_addr,
                                                                                      u32 *offset_or_mask) {
    UnscalableResult unscalable_result = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0);
    *offset_or_mask = unscalable_result.offset_or_mask;
    *mask_or_addr = unscalable_result.mask_or_addr;
    *value = unscalable_result.value;
}

/* Forwards to sprite_clearScaleCounterAndMakeUnscalable_804668A with r5 as its argument.
 * The callee's results (r0-r7, flags, lr) stay in the registers, so nothing is returned here.
 * value is set from the last clear_scale_counter_and_make_unscalable call.
 * mask_or_addr is set from the last clear_counter_and_unscale call.
 * offset_or_mask is set from the last clear_counter_and_unscale call. */
static void forward_clear_scale_counter_sub_811C084(S2008450 *r5_value, u32 *value, u32 *mask_or_addr,
                                                    u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C084(r5_value, value, mask_or_addr, offset_or_mask);
}

/* sprite_callClearScaleCounter_811C084: push {lr}; bl sprite_clearScaleCounterAndMakeUnscalable_804668A; pop {pc}
 * Calls the sprite routine, then returns to the caller's saved lr. The pop restores the
 * entry lr, so it is saved before the call and put back before returning. */
Next sprite_callClearScaleCounter_811C084(void) {
    u32 caller_lr = LR;
    forward_clear_scale_counter_sub_811C084(G(S2008450, R5), &R0, &R1, &R3);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandler ── */
/* the handlers of off_811C0A0 (typed functions, called directly) */
SpriteUpdateResult init_centered_sprite(S2008450 *object, u32 spriteParam);
SpriteUpdateResult update_sprite_timer_state8(BattleObject *obj);
u32 copy_tiles_and_disable_scaling(ObjectHeader *scale_counter_addr);
/* Selectors of off_811C0A0 (a byte offset; the ROM words, in order: 0x0811c0ad, 0x0811c0f9, 0x0811c10f). */
enum {
    RUN_OBJECT_INIT_CENTERED_SPRITE = 0,
    RUN_OBJECT_UPDATE_SPRITE_TIMER_STATE8 = 4,
    RUN_SUB_811C10E = 8,
};

/* Run the handler for the object's current state: initialise the centred sprite,
 * update the sprite timer, or copy the tiles and make the sprite unscalable.
 * The sprite handlers replace the caller's sprite result; the other paths leave it as it was. */
static void dispatch_object_state_object_dispatchStateHandler(BattleObject *object, S2008450 *centeredObject,
                                                              ObjectHeader *scale_counter_addr,
                                                              SpriteUpdateResult *sprite) {
    u32 stateOffset = object->CurState;
    /* State handler table, indexed by the state byte offset */

    switch (stateOffset) {
    case RUN_OBJECT_INIT_CENTERED_SPRITE:
        *sprite = init_centered_sprite(centeredObject, stateOffset);
        break;
    case RUN_OBJECT_UPDATE_SPRITE_TIMER_STATE8:
        *sprite = update_sprite_timer_state8(object);
        break;
    case RUN_SUB_811C10E:
        copy_tiles_and_disable_scaling(scale_counter_addr);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2023b500) */
        break;
    }
}

/* object_dispatchStateHandler(object in the object register); the remaining outputs are left as the handler leaves them */
Next object_dispatchStateHandler(void) {
    u32 entryR1 = R1;
    SpriteUpdateResult sprite = {.palette_record = R2, .last_sub_frame = R3};
    dispatch_object_state_object_dispatchStateHandler(G(BattleObject, R5), G(S2008450, R5), G(ObjectHeader, R5),
                                                      &sprite);
    R1 = entryR1, R2 = sprite.palette_record, R3 = sprite.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_initCenteredSprite ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_sprite_timer_state8(BattleObject *obj);

enum {
    CENTERED_GUI_SPRITE_ID = 0x3D,
    CENTERED_GUI_SPRITE_BYTE3 = 0x80, /* value initGuiSprite gives to byte 3 of the sprite */
    CENTERED_SPRITE_ANIMATION = 4,
    CENTERED_SPRITE_SLOT_VALUE = 0x3C0, /* halfword stored in the sprite's slot */
    CENTERED_SPRITE_PALETTE_BANK = 15,
    CENTERED_SPRITE_PRIORITY = 1,
    CENTERED_SPRITE_X = 120, /* horizontal middle of the screen */
    CENTERED_SPRITE_TIMER_FRAMES = 16
};

/* Set up a horizontally centered GUI sprite object and run its first update. */
SpriteUpdateResult init_centered_sprite(S2008450 *object, u32 spriteParam) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(CENTERED_GUI_SPRITE_ID, spriteParam, (uintptr_t)object,
                                          CENTERED_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, CENTERED_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    slot_store_halfword_and_clear_field(CENTERED_SPRITE_SLOT_VALUE, object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(CENTERED_SPRITE_PALETTE_BANK,
                                                                     (ObjectHeader *)object, (uintptr_t)object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)object, 0);
    set_sprite_priority_sprite_setPriority_8002E14(CENTERED_SPRITE_PRIORITY, (ObjectHeader *)object);

    /* Center horizontally before reusing the Y coordinate field as a timer. */
    set_sprite_coordinates(CENTERED_SPRITE_X, object->Params, (BattleObject *)object);
    object->CurState = CUR_STATE_UPDATE;
    object->Param1 = CENTERED_SPRITE_TIMER_FRAMES;
    return update_sprite_timer_state8((BattleObject *)object);
}

Next object_initCenteredSprite(void) {
    u32 saved_r5 = R5;
    SpriteUpdateResult result = init_centered_sprite(G(S2008450, R5), R1);
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteTimerState8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_object_updateSpriteTimerState8(BattleObject *object_addr) {
    return sprite_update_frame(((ObjectHeader *)object_addr));
}

#define OBJ_STATE_TIMER_EXPIRED 8

/* Advance the object's sprite animation and count down its timer;
 * when the timer runs out, move the object to state 8. */
SpriteUpdateResult update_sprite_timer_state8(BattleObject *obj) {
    /* the sprite routine works on the object by address; its results are not needed here */
    SpriteUpdateResult result = call_sprite_update_object_updateSpriteTimerState8(obj);

    s32 remaining = obj->Param1 - 1;
    obj->Param1 = remaining;
    /* a timer that was already 0 goes negative here and also counts as expired */
    if (remaining <= 0) {
        obj->CurState = OBJ_STATE_TIMER_EXPIRED;
    }
    return result;
}

/* object_updateSpriteTimerState8(r5 = object) */
Next object_updateSpriteTimerState8(void) {
    SpriteUpdateResult result = update_sprite_timer_state8(G(BattleObject, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_call8002676ThenMakeUnscalable_811C10E ── */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
u32 copy_tile_block_copy_8002668(void);

/* Run the chatbox tile copy, then clear the sprite's scale counter and make the
 * sprite unscalable.
 * Returns offset_or_mask, from clear_counter_and_unscale().
 * flag_word is set by the last of these calls: copy_chatbox_tiles, clear_counter_and_unscale. */
u32 copy_tiles_and_disable_scaling_with_flag_word(ObjectHeader *scale_counter_addr, u32 *flag_word) {
    *flag_word = copy_tile_block_copy_8002668();
    UnscalableResult unscalable_result = clear_counter_and_unscale(scale_counter_addr, *flag_word);
    *flag_word = unscalable_result.flag_word;
    return unscalable_result.offset_or_mask;
}

/* The same for callers that do not need flag_word. */
u32 copy_tiles_and_disable_scaling(ObjectHeader *scale_counter_addr) {
    u32 flag_word = 0;
    return copy_tiles_and_disable_scaling_with_flag_word(scale_counter_addr, &flag_word);
}

/* sprite_call8002676ThenMakeUnscalable_811C10E(r5 = sprite's scale counter); r2, r3 and r5 are left as the callees set them */
Next sprite_call8002676ThenMakeUnscalable_811C10E(void) {
    R3 = copy_tiles_and_disable_scaling_with_flag_word(G(ObjectHeader, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBeastOutGuiState_811C11C ── */
/* BeastOut GUI dispatcher: the object's state byte (a byte offset into the
 * handler table) selects set-up, per-frame update or clearing the sprite scale. */

enum {
    STATE_INIT_GUI = 0,
    STATE_UPDATE_FRAME = 4,
    STATE_CLEAR_SPRITE_SCALE_battle_dispatchBeastOutGuiState_811C11C = 8
};

SpriteUpdateResult init_beast_out_overworld_gui(u32 fallback_sprite, BattleObject *object);
SpriteUpdateResult update_request_bbs_frame(ObjectHeader *sprite_object);
void clear_beast_out_sprite_scale(S2008450 *sprite);

/* Run the handler for the object's current state. The set-up and update handlers
 * hand back the palette record and last sub-frame index of their sprite update;
 * clearing the scale leaves both outputs to its callee. */
static void run_state_handler(S2008450 *object, u32 *palette_record, u32 *last_sub_frame) {
    u32 state = object->CurState; /* raw table byte offset, not scaled */
    SpriteUpdateResult frame;

    switch (state) {
    case STATE_INIT_GUI:
        /* the set-up handler's fallback sprite is the state value itself */
        frame = init_beast_out_overworld_gui(state, (BattleObject *)object);
        *palette_record = frame.palette_record;
        *last_sub_frame = frame.last_sub_frame;
        break;
    case STATE_UPDATE_FRAME:
        frame = update_request_bbs_frame((ObjectHeader *)object);
        *palette_record = frame.palette_record;
        *last_sub_frame = frame.last_sub_frame;
        break;
    case STATE_CLEAR_SPRITE_SCALE_battle_dispatchBeastOutGuiState_811C11C:
        clear_beast_out_sprite_scale(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battle_dispatchBeastOutGuiState_811C11C(r5 = object, lr = return address) -> r2 r3 r5 r10 r11 */
Next battle_dispatchBeastOutGuiState_811C11C(void) {
    u32 object = R5;
    run_state_handler(G(S2008450, R5), &R2, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOutOverworldGui_811C13C ── */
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
SpriteUpdateResult update_request_bbs_frame(ObjectHeader *sprite_object);

enum {
    BEAST_OUT_GUI_SPRITE_ID = 0x3E,
    BEAST_OUT_GUI_SPRITE_BYTE3 = 0x80,
    BEAST_OUT_GUI_PRIORITY = 3,
    BEAST_OUT_GUI_SLOT_HALFWORD = 0x390,
    BEAST_OUT_GUI_X = 0xD8,
    BEAST_OUT_GUI_Y = 7
};

/* Sets up the beast-out overworld GUI sprite for a battle object: marks the
 * object's flags, loads the GUI sprite, configures animation, shadow, palette,
 * priority and position, then runs one frame update.
 * Returns what that frame update leaves behind. */
SpriteUpdateResult init_beast_out_overworld_gui(u32 fallback_sprite, BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    ObjectHeader *object_addr = (ObjectHeader *)object;

    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    init_gui_sprite_initGuiSprite_8002770(BEAST_OUT_GUI_SPRITE_ID, fallback_sprite, (uintptr_t)object_addr,
                                          BEAST_OUT_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(0, header, (uintptr_t)object_addr);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_OUT_GUI_PRIORITY, object_addr);
    slot_store_halfword_and_clear_field(BEAST_OUT_GUI_SLOT_HALFWORD, ((S2008450 *)object_addr));
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    object->CurState = CUR_STATE_UPDATE;
    set_sprite_coordinates(BEAST_OUT_GUI_X, BEAST_OUT_GUI_Y, object);
    return update_request_bbs_frame(header);
}

/* battleObject_initBeastOutOverworldGui_811C13C: inputs r1 (fallback sprite), r5 (battle object) -> r2, r3, r5 */
Next battleObject_initBeastOutOverworldGui_811C13C(void) {
    u32 object = R5;
    SpriteUpdateResult frame = init_beast_out_overworld_gui(R1, G(BattleObject, object));
    R2 = frame.palette_record;
    R3 = frame.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── reqBBS_updateFrame_811C18C ── */
void show_request_counts(ReqBBSGui *gui);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* reqBBS_updateFrame_811C18C — per-frame update of the request BBS screen.
 *
 * Refreshes the request counts shown by the request BBS GUI (eReqBBSGui), then
 * runs the sprite update for the object passed in by the caller. Returns what
 * the sprite update leaves behind.
 */
SpriteUpdateResult update_request_bbs_frame(ObjectHeader *sprite_object) {
    show_request_counts(&eReqBBSGui);

    return sprite_update_frame(sprite_object);
}

Next reqBBS_updateFrame_811C18C(void) {
    SpriteUpdateResult update = update_request_bbs_frame(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutGuiClearSpriteScale_811C1A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_beastOutGuiClearSpriteScale_811C1A4(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Beast-out GUI helper: clears the sprite's scale counter and makes it unscalable.
 * The original is a pure tail call (push lr; bl; pop pc), so the callee's
 * results in r0-r7 and the flags are what the caller receives.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void clear_beast_out_sprite_scale_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_beastOutGuiClearSpriteScale_811C1A4(sprite,
                                                                                                      offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_beast_out_sprite_scale(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    clear_beast_out_sprite_scale_with_offset_or_mask(sprite, &offset_or_mask);
}

/* battle_beastOutGuiClearSpriteScale_811C1A4(r5 = sprite) -> r2, r3 */
Next battle_beastOutGuiClearSpriteScale_811C1A4(void) {
    clear_beast_out_sprite_scale_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByClass_811C1AC ── */
void setup_gui_sprite_object(S2008450 *work);
SpriteUpdatePassResult sprite_update_passthrough(S2008450 *sprite);
void object_clear_sprite_scale_with_offset_or_mask(S2008450 *object_ptr, u32 *offset_or_mask);

/* Byte offsets into the handler table, as stored in the object's CurState */
enum {
    HANDLER_SETUP_GUI_SPRITE = 0,
    HANDLER_UPDATE_SPRITE_ANIM = 4,
    HANDLER_CLEAR_SPRITE_SCALE = 8,
};

/* Run the handler selected by the object's state: set up its GUI sprite, advance the sprite
 * animation, or clear the sprite's scaling. Only the animation update hands values on to the
 * caller; on the other paths the three outputs are not written. */
static void dispatch_battle_object(S2008450 *obj, u32 *third, u32 *fourth, u32 *sixth) {
    switch (obj->CurState) {
    case HANDLER_SETUP_GUI_SPRITE:
        setup_gui_sprite_object(obj);
        break;
    case HANDLER_UPDATE_SPRITE_ANIM: {
        SpriteUpdatePassResult update = sprite_update_passthrough(obj);
        *third = update.third;
        *fourth = update.fourth;
        *sixth = update.sixth;
        break;
    }
    case HANDLER_CLEAR_SPRITE_SCALE:
        object_clear_sprite_scale_with_offset_or_mask(obj, fourth);
        break;
    default:
        break; /* not in the handler table */
    }
}

/* battle_dispatchByClass_811C1AC(r5 = battle object) -> r2, r3, r5 */
Next battle_dispatchByClass_811C1AC(void) {
    dispatch_battle_object(G(S2008450, R5), &R2, &R3, &R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setupGuiResourceObject_811C1CC ── */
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
u32 set_sprite_position_by_id(u32 x, u32 y, u32 id, u32 callerSprite);
SpriteUpdatePassResult sprite_update_passthrough(S2008450 *sprite);

enum {
    STILL_SPRITE_ID = 0x69,
    STILL_SPRITE_FLAGS = 0x23,
    STILL_SPRITE_FLAGS_2 = 0x80,
    STILL_SPRITE_PRIORITY = 2,
    STILL_SPRITE_TILE = 0xF0,
    STILL_SPRITE_PALETTE_BANK = 5,
    STILL_SPRITE_RECORD_FIELD = 3,
    STILL_SPRITE_STATE_UPDATE = 4,
    SCREEN_CENTER_X = 0x78,
    STILL_SPRITE_Y = 0x28
};

/* Set up the sprite in the middle of the screen and go on to its update state. */
void setup_gui_sprite_object(S2008450 *sprite) {
    ObjectHeader *header = (ObjectHeader *)sprite;
    sprite->Flags = STILL_SPRITE_FLAGS;
    init_gui_sprite_initGuiSprite_8002770(STILL_SPRITE_ID, A_unk_20222A0, (uintptr_t)sprite, STILL_SPRITE_FLAGS_2);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(STILL_SPRITE_PRIORITY, header);
    slot_store_halfword_and_clear_field(STILL_SPRITE_TILE, sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(STILL_SPRITE_PALETTE_BANK, header,
                                                                     (uintptr_t)sprite);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, STILL_SPRITE_RECORD_FIELD);
    sprite->CurState = STILL_SPRITE_STATE_UPDATE;
    set_sprite_position_by_id(SCREEN_CENTER_X, STILL_SPRITE_Y, sprite->ListIndex, 0);
    sprite_update_passthrough(sprite);
}

Next sprite_setupGuiResourceObject_811C1CC(void) {
    setup_gui_sprite_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimPassthrough_811C22C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 third;
    u32 fourth;
    u32 sixth;
} call_sprite_update_result_sprite_updateAnimPassthrough_811C22C;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_sprite_updateAnimPassthrough_811C22C
call_sprite_update_sprite_updateAnimPassthrough_811C22C(S2008450 *sprite) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)sprite));
    return (call_sprite_update_result_sprite_updateAnimPassthrough_811C22C){
        result.palette_record, result.last_sub_frame, (u32)(uintptr_t)sprite};
}

/* sprite_updateAnimPassthrough_811C22C: calls sprite_update with the object's sprite and
 * returns its third, fourth and sixth results. The original saves and restores the link
 * register around the call, so RETURN_TO_CALLER() returns to the original caller. */

SpriteUpdatePassResult sprite_update_passthrough(S2008450 *sprite) {
    call_sprite_update_result_sprite_updateAnimPassthrough_811C22C sprite_update_result =
        call_sprite_update_sprite_updateAnimPassthrough_811C22C(sprite);
    SpriteUpdatePassResult pass_result = {sprite_update_result.third, sprite_update_result.fourth,
                                          sprite_update_result.sixth};
    return pass_result;
}

/* sprite_updateAnimPassthrough_811C22C(sprite = the object's sprite) -> third, fourth, sixth */
Next sprite_updateAnimPassthrough_811C22C(void) {
    SpriteUpdatePassResult result = sprite_update_passthrough(G(S2008450, R5));
    R2 = result.third;
    R3 = result.fourth;
    R5 = result.sixth;
    RETURN_TO_CALLER();
}

/* ── battle_objectClearSpriteScale_811C234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectClearSpriteScale_811C234(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clear the sprite scale counter and make the sprite unscalable.
 * The original is a bare tail-style call: bl into the callee, then pop {pc}
 * returns to the caller. The callee's results and flags are left as they are.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void object_clear_sprite_scale_with_offset_or_mask(S2008450 *object_ptr, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectClearSpriteScale_811C234(object_ptr,
                                                                                                 offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void object_clear_sprite_scale(S2008450 *object_ptr) {
    u32 offset_or_mask = 0;
    object_clear_sprite_scale_with_offset_or_mask(object_ptr, &offset_or_mask);
}

/* battle_objectClearSpriteScale_811C234(r5 = object) -> r2, r3 */
Next battle_objectClearSpriteScale_811C234(void) {
    object_clear_sprite_scale_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionById_811C23C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *spriteStruct;
    bool z;
} call_getStructFrom2008450_result_sprite_setPositionById_811C23C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setPositionById_811C23C
call_getStructFrom2008450_sprite_setPositionById_811C23C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setPositionById_811C23C){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setPositionById_811C23C(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Move the sprite of the object with the given id to (x, y); do nothing if
 * there is no such object.
 * callerSprite is the sprite value the caller had. sprite_setCoordinates takes
 * its sprite in the same place, so the caller's value is returned to be put back afterwards. */
u32 set_sprite_position_by_id(u32 x, u32 y, u32 id, u32 callerSprite) {
    call_getStructFrom2008450_result_sprite_setPositionById_811C23C found =
        call_getStructFrom2008450_sprite_setPositionById_811C23C(id);

    if (!found.z) {
        call_sprite_setCoordinates_sprite_setPositionById_811C23C(
            x, y, found.spriteStruct); /* spriteStruct = the object's sprite struct */
    }

    return callerSprite;
}

/* sprite_setPositionById_811C23C(x, y, id); the caller's sprite value is preserved */
Next sprite_setPositionById_811C23C(void) {
    R5 = set_sprite_position_by_id(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── object_runCurStateHandler_811C25C ── */
SpriteUpdateResult init_sprite_object_sprite_setCoordsAndUpdate_811C27C(S2008450 *object);
SpriteUpdateResult update_object_sprite_sprite_updateCurrentObject_811C298(ObjectHeader *object);
void clear_scale_counter_sub_811C2A0(S2008450 *sprite, u32 *offset_or_mask);

/* Run the handler for the object's current state: set up its sprite, update it, or make it
 * unscalable. The sprite handlers report the palette record and the last sub-frame read;
 * the destroy handler updates only the offset-or-mask value. */
static void run_state_handler_sub_811C25C(S2008450 *object, u32 *palette_record, u32 *last_sub_frame_or_mask) {
    SpriteUpdateResult result;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        result = init_sprite_object_sprite_setCoordsAndUpdate_811C27C(object);
        *palette_record = result.palette_record;
        *last_sub_frame_or_mask = result.last_sub_frame;
        break;
    case CUR_STATE_UPDATE:
        result = update_object_sprite_sprite_updateCurrentObject_811C298((ObjectHeader *)object);
        *palette_record = result.palette_record;
        *last_sub_frame_or_mask = result.last_sub_frame;
        break;
    case CUR_STATE_DESTROY:
        clear_scale_counter_sub_811C2A0(object, last_sub_frame_or_mask);
        break;
    default: /* the handler table has only these three entries */
        break;
    }
}

/* object_runCurStateHandler_811C25C(r5 = object); r2 and r3 are whatever the handler leaves */
Next object_runCurStateHandler_811C25C(void) {
    run_state_handler_sub_811C25C(G(S2008450, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordsAndUpdate_811C27C ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_object_sprite_sprite_updateCurrentObject_811C298(ObjectHeader *object);

enum { SPRITE_OBJ_START_STATE = 4, SPRITE_OBJ_START_X = 0xB0, SPRITE_OBJ_START_Y = 0x40 };

/* Activate the sprite object, place it at its starting position and run its
 * first update. Returns what the update produces. */
SpriteUpdateResult init_sprite_object_sprite_setCoordsAndUpdate_811C27C(S2008450 *object) {
    object->Flags = OBJECT_FLAG_ACTIVE;
    object->CurState = SPRITE_OBJ_START_STATE;
    set_sprite_coordinates(SPRITE_OBJ_START_X, SPRITE_OBJ_START_Y, (BattleObject *)object);

    /* the state is written again after positioning, as in the original */
    object->CurState = SPRITE_OBJ_START_STATE;

    return update_object_sprite_sprite_updateCurrentObject_811C298((ObjectHeader *)object);
}

Next sprite_setCoordsAndUpdate_811C27C(void) {
    SpriteUpdateResult result = init_sprite_object_sprite_setCoordsAndUpdate_811C27C(G(S2008450, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_updateCurrentObject_811C298 ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advance the sprite of the current object by one step.
 * What the callers read afterwards is what the sprite update leaves behind. */
SpriteUpdateResult update_object_sprite_sprite_updateCurrentObject_811C298(ObjectHeader *object) {
    return sprite_update_frame(object);
}

Next sprite_updateCurrentObject_811C298(void) {
    SpriteUpdateResult result = update_object_sprite_sprite_updateCurrentObject_811C298(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_makeUnscalable_811C2A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C2A0(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Zeros the sprite's scale counter and rebuilds it as unscalable.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void clear_scale_counter_sub_811C2A0(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C2A0(sprite, offset_or_mask);
}

/* sprite_makeUnscalable_811C2A0: make the given sprite unscalable, then return to the caller. */
Next sprite_makeUnscalable_811C2A0(void) {
    clear_scale_counter_sub_811C2A0(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiSpriteByIndex_811C2A8 ── */
StructEntryLookup lookup_struct_entry(u32 index);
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
void set_sprite_coordinates_from_table(u32 index, BattleObject *sprite);

/* Sprite pointer-table entries: bit 31 set means the graphics are LZ77-compressed. */
#define SPRITE_GFX_COMPRESSED 0x80000000u
#define SPRITE_GFX_ADDR_MASK  0x7FFFFFFFu

enum {
    DECOMPRESSED_GFX_HEADER_SIZE = 4, /* bytes skipped at the start of the unpacked data */
    GUI_SPRITE_ATTR_BYTE3 = 0x80,     /* value initGuiSprite stores in the sprite's byte 3 */
    GUI_SPRITE_SUB_FIELD_A = 3        /* value for field 0xA of the sprite's sub-record */
};

/* Sets up one GUI sprite. Looks up the struct for struct_key, loads the sprite's
 * graphics (decompressing them when the table entry is flagged), then configures
 * animation, palette, priority and position from slot_index.
 * Returns r6_in unchanged on every path. */
u32 setup_battle_sprite_sub_811C2A8(u32 slot_index, u32 struct_key, u32 r6_in) {
    StructEntryLookup lookup = lookup_struct_entry(struct_key);
    if (lookup.flagByte == 0) {
        return r6_in; /* entry not in use: nothing to set up */
    }

    ObjectHeader *sprite = (ObjectHeader *)lookup.address;
    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    u32 table_offset = slot_index << 2; /* 4-byte table entries */
    u32 entry = SpritePointerArr811C3A4[slot_index];

    /* The graphics argument is the table address unless the graphics were
     * decompressed into the scratch buffer. */
    u32 gfx_arg = A_SpritePointerArr811C3A4;
    if (entry & SPRITE_GFX_COMPRESSED) {
        bios_lz77_unpack((const void *)(uintptr_t)(entry & SPRITE_GFX_ADDR_MASK), A_unk_201D2F8);
        gfx_arg = A_unk_201D2F8 + DECOMPRESSED_GFX_HEADER_SIZE;
    }

    init_gui_sprite_initGuiSprite_8002770(byte_811C324[table_offset / sizeof(*byte_811C324)], gfx_arg,
                                          (uintptr_t)sprite, GUI_SPRITE_ATTR_BYTE3);

    set_sprite_animation_sprite_setAnimation(sprite, off_811C420[slot_index]);
    load_sprite_animation_data_sprite_loadAnimationData(sprite);
    set_sprite_no_shadow(sprite);
    set_sprite_palette(0, sprite);
    set_sprite_priority_sprite_setPriority_8002E14(0, sprite);
    slot_store_halfword_and_clear_field(0, (S2008450 *)sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(0, sprite, (uintptr_t)sprite);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(sprite, GUI_SPRITE_SUB_FIELD_A);
    set_sprite_coordinates_from_table(slot_index, (BattleObject *)sprite);

    return r6_in;
}

/* sprite_initGuiSpriteByIndex_811C2A8(r0 = slot index, r1 = struct key) -> r4 r5 r6 */
Next sprite_initGuiSpriteByIndex_811C2A8(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    R6 = setup_battle_sprite_sub_811C2A8(R0, R1, R6);
    R4 = entry_r4; /* pop {r4,r5} restores the caller's values */
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinatesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setCoordinatesFromTable(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Screen position that the table's offset pairs are relative to. */
enum { SPRITE_BASE_X = 176, SPRITE_BASE_Y = 64 };

/* Position the sprite at the base position plus the offset pair selected by index. */
void set_sprite_coordinates_from_table(u32 index, BattleObject *sprite) {
    const Rec_byte_811C460 *offset = &byte_811C460[index];
    s32 x = offset->unk_00 + SPRITE_BASE_X;
    s32 y = offset->unk_02 + SPRITE_BASE_Y;

    call_sprite_setCoordinates_sprite_setCoordinatesFromTable(x, y, sprite);
}

Next sprite_setCoordinatesFromTable(void) {
    set_sprite_coordinates_from_table(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_resetEntryStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_e_resetEntryStatus;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_resetEntryStatus call_getStructFrom2008450_e_resetEntryStatus(
    u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_resetEntryStatus){G(u8, result.address), result.flagByte == 0};
}

/* e_resetEntryStatus: 0811C4D8-0811C4E8 THUMB, bn6f asm32.s:31455
 *
 * Looks up the entry record for the given key. If the lookup finds one
 * (Z clear), marks its status byte as 1 ("reset"). Otherwise does nothing.
 */
void reset_entry_status(u32 entry_key) {
    call_getStructFrom2008450_result_e_resetEntryStatus found = call_getStructFrom2008450_e_resetEntryStatus(entry_key);
    if (found.z) {
        return; /* lookup failed: nothing to reset */
    }
    *found.address = 1; /* r1 points at the entry's status byte */
}

/* e_resetEntryStatus(r0 = entry key); no outputs. */
Next e_resetEntryStatus(void) {
    reset_entry_status(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_runStateHandler_811C4E8 ── */
/*
 * sprite_runStateHandler_811C4E8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C4E8-0811C508 THUMB, bn6f asm32.s:31469). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C4E8_typed) */
static Next L_sprite_runStateHandler_811C4E8(void) {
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
L_0811C4E8:;
    /* 0811C4E8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C4EA: ldr r0, off_811C4F8 // =off_811C4FC */
    r0 = A_off_811C4FC;
    /* 0811C4EC: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811C4EE: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811C4F0: mov lr, pc */
    lr = 0x811C4F4;
    /* 0811C4F2: bx r0 */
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
        if (__builtin_expect(cpu.ret != (u32)0x811C4F4, 0)) {
            RET_MISMATCH(0x811C4F4);
        }
    }
    /* 0811C4F4: pop {pc} */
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
static u32 sub_811C4E8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_sprite_runStateHandler_811C4E8);
    LR = return_address;
    return R0;
}

/*
 * sprite_runStateHandler_811C4E8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_runStateHandler_811C4E8(void) {
    R0 = sub_811C4E8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sprite_initToCenter ── */
/*
 * sprite_initToCenter: Initializes/resets a sprite-bearing object: sets byte [r5] to 1 and [r5+8] to 4, calls
 * sprite_setCoordinates with (0x80, 0x80) to recenter the sprite, re-asserts 4 at [r5+8], clears two counter
 * bytes at [r5+0x12]/[r5+0x13], and tails into sprite_updateIfFlag02_811C52C.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C508-0811C52C THUMB, bn6f asm32.s:31491). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_initToCenter_typed) */
static Next L_sprite_initToCenter(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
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
L_0811C508:;
    /* 0811C508: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0811C50A: mov r4, #1 */
    r4 = 1;
    /* 0811C50C: strb r4, [r5] */
    ST8(r5, r4);
    /* 0811C50E: mov r0, #4 */
    r0 = 4;
    /* 0811C510: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811C512: mov r0, #0x80 */
    r0 = 0x80;
    /* 0811C514: mov r1, #0x80 */
    r1 = 0x80;
    /* 0811C516: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C51A | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811C51A);
        SYNC_CHECK(0x811C51A, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C51A);
    }
    /* 0811C51A: mov r0, #4 */
    r0 = 4;
    /* 0811C51C: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811C51E: mov r0, #0 */
    r0 = 0;
    /* 0811C520: strb r0, [r5,#0x12] */
    ST8(r5 + 0x12, r0);
    /* 0811C522: strb r0, [r5,#0x13] */
    ST8(r5 + 0x13, r0);
    /* 0811C524: bl sprite_updateIfFlag02_811C52C */
    {
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x811C528 | 1u;
        CALL_LEAF(sprite_updateIfFlag02_811C52C, 0x811C528);
        SYNC_CHECK(0x811C528, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C528);
    }
    /* 0811C528: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_initToCenter_typed(u32 object_sprite_struct) {
    R5 = object_sprite_struct;
    u32 return_address = LR;
    run(L_sprite_initToCenter);
    LR = return_address;
    return R0;
}

/*
 * sprite_initToCenter(r5 = object_sprite_struct) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_initToCenter(void) {
    R0 = sprite_initToCenter_typed(R5);
    return DONE;
}

/* ── sprite_updateIfFlag02_811C52C ── */
/*
 * sprite_updateIfFlag02_811C52C: Proposed name: sprite_tickWhenFlag2Set_811C52C. Runs the sub-handler only when bit 2 of the
 * sprite flag byte is set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C52C-0811C53C THUMB, bn6f asm32.s:31513). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C52C_typed) */
static Next L_sprite_updateIfFlag02_811C52C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0811C52C:;
    /* 0811C52C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C52E: ldrb r1, [r5] */
    r1 = LD8(r5);
    /* 0811C530: mov r0, #2 */
    r0 = 2;
    /* 0811C532: tst r0, r1 */
    nz = r0 & r1;
    /* 0811C534: beq locret_811C53A */
    if (COND_EQ) {
        goto L_0811C53A;
    }
    /* 0811C536: bl sprite_updateTableDrivenScreenMover_811C654 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C53A | 1u;
        CALL_LEAF(sprite_updateTableDrivenScreenMover_811C654, 0x811C53A);
        SYNC_CHECK(0x811C53A, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811C53A);
    }
L_0811C53A:;
    /* 0811C53A: pop {pc} */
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
static u32 sub_811C52C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_updateIfFlag02_811C52C);
    LR = return_address;
    return R0;
}

/*
 * sprite_updateIfFlag02_811C52C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_updateIfFlag02_811C52C(void) {
    R0 = sub_811C52C_typed(R5);
    return DONE;
}

/* ── sprite_clearScaleAndMakeUnscalable_811C53C ── */
/*
 * sprite_clearScaleAndMakeUnscalable_811C53C: Proposed name: sprite_makeUnscalableStep_811C53C. Clears the sprite scale counter and makes it
 * unscalable.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C53C-0811C544 THUMB, bn6f asm32.s:31527). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C53C_typed) */
static Next L_sprite_clearScaleAndMakeUnscalable_811C53C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811C53C:;
    /* 0811C53C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C53E: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811C542 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811C542);
        lr = LR;
        RET_ASSERT(0x811C542);
    }
    /* 0811C542: pop {pc} */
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
static u32 sub_811C53C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_clearScaleAndMakeUnscalable_811C53C);
    LR = return_address;
    return R0;
}

/*
 * sprite_clearScaleAndMakeUnscalable_811C53C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_clearScaleAndMakeUnscalable_811C53C(void) {
    R0 = sub_811C53C_typed(R5);
    return DONE;
}

/* ── e_setField12IfActive ── */
/*
 * e_setField12IfActive: If the eStructArr2008450 entry for the given index is in use, sets its byte at offset
 * 0x12 to 1; otherwise does nothing.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C544-0811C554
 * THUMB, bn6f asm32.s:31539). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_setField12IfActive_typed) */
static Next L_e_setField12IfActive(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C544: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 0811C546: bl getStructFrom2008450 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C54A | 1u;
        CALL_LEAF(getStructFrom2008450, 0x811C54A);
        SYNC_CHECK(0x811C54A, R5);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C54A);
    }
    /* 0811C54A: beq locret_811C550 */
    if (COND_EQ) {
        goto L_0811C550;
    }
    /* 0811C54C: mov r0, #1 */
    r0 = 1;
    /* 0811C54E: strb r0, [r1,#0x12] */
    ST8(r1 + 0x12, r0);
L_0811C550:;
    /* 0811C550: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void e_setField12IfActive_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_e_setField12IfActive);
    LR = return_address;
}

/*
 * e_setField12IfActive(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next e_setField12IfActive(void) {
    e_setField12IfActive_typed(R0);
    return DONE;
}

/* ── sprite_initLanOrMegaManInStructEntry_811C554 ── */
/*
 * sprite_initLanOrMegaManInStructEntry_811C554: Proposed name: sprite_initCharacterSpriteForSlot_811C554. Checks that a slot is in use, marks it
 * as a sprite object, loads its graphics and sets up animation, palette, priority and slot fields from small
 * tables.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C554-0811C620
 * THUMB, bn6f asm32.s:31553). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C554_typed) */
static Next L_sprite_initLanOrMegaManInStructEntry_811C554(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C554: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0811C556: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0811C558: str r0, [sp] */
    ST32(SP, r0);
    /* 0811C55A: mov r0, r1 */
    r0 = r1;
    /* 0811C55C: bl getStructFrom2008450 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C560 | 1u;
        CALL_LEAF(getStructFrom2008450, 0x811C560);
        SYNC_CHECK(0x811C560, R4, R5);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C560);
    }
    /* 0811C560: beq loc_811C5C8 */
    if (COND_EQ) {
        goto L_0811C5C8;
    }
    /* 0811C562: mov r5, r1 */
    r5 = ADDS(r1, 0);
    /* 0811C564: mov r1, #0x23 */
    r1 = 0x23;
    /* 0811C566: strb r1, [r5] */
    ST8(r5, r1);
    /* 0811C568: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0811C56A: lsl r4, r0, #2 */
    r4 = (r0 << 2);
    /* 0811C56C: ldr r1, off_811C5F8 // =dword_811C5FC */
    r1 = A_dword_811C5FC;
    /* 0811C56E: ldr r0, [r1,r4] */
    r0 = LD32(r1 + r4);
    /* 0811C570: lsl r0, r0, #1 */
    {
        u32 t = (r0 << 1);
        c = ((r0 >> 31) & 1);
        r0 = t;
    }
    /* 0811C572: bcs loc_811C578 */
    if (COND_CS) {
        goto L_0811C578;
    }
    /* 0811C574: lsr r0, r0, #1 */
    r0 = (r0 >> 1);
    /* 0811C576: b loc_811C584 */
    goto L_0811C584;
L_0811C578:;
    /* 0811C578: lsr r0, r0, #1 */
    {
        u32 t = (r0 >> 1);
        c = ((r0 >> 0) & 1);
        r0 = t;
    }
    nz = r0;
    /* 0811C57A: ldr r1, off_811C5F4 // =unk_2018A00 */
    r1 = A_unk_2018A00;
    /* 0811C57C: bl SWI_LZ77UnCompReadNormalWrite8bit // (src: *const LZ77Compressed<T>, mut_dest: *mut T -> () */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C580 | 1u;
        CALL_LEAF(SWI_LZ77UnCompReadNormalWrite8bit, 0x811C580);
        SYNC_CHECK(0x811C580, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C580);
    }
    /* 0811C580: ldr r1, off_811C5F4 // =unk_2018A00 */
    r1 = A_unk_2018A00;
    /* 0811C582: add r1, #4 */
    r1 = r1 + 4;
L_0811C584:;
    /* 0811C584: ldr r0, off_811C5DC // =byte_811C5E0 */
    r0 = A_byte_811C5E0;
    /* 0811C586: ldr r0, [r0,r4] */
    r0 = LD32(r0 + r4);
    /* 0811C588: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x811C58C | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811C58C);
        lr = LR;
        RET_ASSERT(0x811C58C);
    }
    /* 0811C58C: lsr r1, r4, #2 */
    r1 = (r4 >> 2);
    /* 0811C58E: ldr r0, off_811C610 // =byte_811C618 */
    r0 = A_byte_811C618;
    /* 0811C590: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811C592: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C596 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811C596);
        SYNC_CHECK(0x811C596, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C596);
    }
    /* 0811C596: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811C59A | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811C59A);
        SYNC_CHECK(0x811C59A, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C59A);
    }
    /* 0811C59A: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811C59E | 1u;
        CALL_LEAF(sprite_noShadow, 0x811C59E);
        SYNC_CHECK(0x811C59E, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C59E);
    }
    /* 0811C59E: mov r0, #0 */
    r0 = 0;
    /* 0811C5A0: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5A4 | 1u;
        CALL_LEAF(sprite_setPalette, 0x811C5A4);
        SYNC_CHECK(0x811C5A4, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5A4);
    }
    /* 0811C5A4: mov r0, #2 */
    r0 = 2;
    /* 0811C5A6: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C5AA | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811C5AA);
        SYNC_CHECK(0x811C5AA, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C5AA);
    }
    /* 0811C5AA: ldr r0, off_811C5CC // =byte_811C5D0 */
    r0 = A_byte_811C5D0;
    /* 0811C5AC: ldr r0, [r0,r4] */
    r0 = LD32(r0 + r4);
    /* 0811C5AE: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5B2 | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811C5B2);
        SYNC_CHECK(0x811C5B2, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5B2);
    }
    /* 0811C5B2: ldr r0, off_811C614 // =byte_811C61B */
    r0 = A_byte_811C61B;
    /* 0811C5B4: lsr r1, r4, #2 */
    r1 = (r4 >> 2);
    /* 0811C5B6: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811C5B8: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C5BC | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811C5BC);
        SYNC_CHECK(0x811C5BC, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C5BC);
    }
    /* 0811C5BC: mov r0, #3 */
    r0 = 3;
    /* 0811C5BE: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5C2 | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811C5C2);
        SYNC_CHECK(0x811C5C2, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5C2);
    }
    /* 0811C5C2: lsr r0, r4, #2 */
    r0 = (r4 >> 2);
    /* 0811C5C4: bl sprite_setCoordinatesFromTable_811C620 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C5C8 | 1u;
        CALL_LEAF(sprite_setCoordinatesFromTable_811C620, 0x811C5C8);
        SYNC_CHECK(0x811C5C8, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5C8);
    }
L_0811C5C8:;
    /* 0811C5C8: add sp, sp, #4 */
    SP = SP + 4;
    /* 0811C5CA: pop {r4,r5,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_811C554_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_sprite_initLanOrMegaManInStructEntry_811C554);
    LR = return_address;
}

/*
 * sprite_initLanOrMegaManInStructEntry_811C554(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_initLanOrMegaManInStructEntry_811C554(void) {
    sub_811C554_typed(R0, R1);
    return DONE;
}

/* ── sprite_setCoordinatesFromTable_811C620 ── */
/*
 * sprite_setCoordinatesFromTable_811C620: Proposed name: sprite_setCoordsFromOffsetTable_811C620. Moves a sprite to a preset screen
 * position picked from a small coordinate table by index, with a fixed 0x80 offset added to both axes.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C620-0811C654
 * THUMB, bn6f asm32.s:31639). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C620_typed) */
static Next L_sprite_setCoordinatesFromTable_811C620(void) {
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
    /* 0811C620: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C622: lsl r2, r0, #2 */
    r2 = (r0 << 2);
    /* 0811C624: ldr r1, off_811C63C // =byte_811C640 */
    r1 = A_byte_811C640;
    /* 0811C626: ldrsh r0, [r1,r2] */
    r0 = LDS16(r1 + r2);
    /* 0811C628: add r2, #2 */
    r2 = r2 + 2;
    /* 0811C62A: ldrsh r1, [r1,r2] */
    r1 = LDS16(r1 + r2);
    /* 0811C62C: mov r2, #0x80 */
    r2 = 0x80;
    /* 0811C62E: mov r3, #0x80 */
    r3 = 0x80;
    /* 0811C630: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0811C632: add r1, r1, r3 */
    r1 = r1 + r3;
    /* 0811C634: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2) LR = (u32)0x811C638 | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811C638);
        SYNC_CHECK(0x811C638, R2);
        lr = LR;
        RET_ASSERT(0x811C638);
    }
    /* 0811C638: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_811C620_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_setCoordinatesFromTable_811C620);
    LR = return_address;
}

/*
 * sprite_setCoordinatesFromTable_811C620(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_setCoordinatesFromTable_811C620(void) {
    sub_811C620_typed(R0, R5);
    return DONE;
}

/* ── sprite_updateTableDrivenScreenMover_811C654 ── */
/*
 * sprite_updateTableDrivenScreenMover_811C654: Proposed name: sprite_tickMoveAndScreenCull_811C654. Per-frame update for a moving sprite that
 * loads its motion data, advances it by velocity, and changes state or hides it when it leaves the screen.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C654-0811C754 THUMB, bn6f asm32.s:31663). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C654_typed) */
static Next L_sprite_updateTableDrivenScreenMover_811C654(void) {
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
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C654: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C656: ldrb r0, [r5,#0xb] */
    r0 = LD8(r5 + 0xB);
    /* 0811C658: cmp r0, #0 */
    if (r0 != 0) {
        goto L_0811C698;
    }
    /* 0811C65A: bne loc_811C698 */
    /* 0811C65C: ldrb r0, [r5,#0x13] */
    r0 = LD8(r5 + 0x13);
    /* 0811C65E: add r0, #1 */
    r0 = r0 + 1;
    /* 0811C660: cmp r0, #6 */
    if ((s32)r0 < (s32)6) {
        goto L_0811C666;
    }
    /* 0811C662: blt loc_811C666 */
    /* 0811C664: mov r0, #0 */
    r0 = 0;
L_0811C666:;
    /* 0811C666: strb r0, [r5,#0x13] */
    ST8(r5 + 0x13, r0);
    /* 0811C668: ldr r3, off_811C6D0 // =off_811C6D4 */
    r3 = A_off_811C6D4;
    /* 0811C66A: ldrb r1, [r5,#3] */
    r1 = LD8(r5 + 3);
    /* 0811C66C: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0811C66E: ldr r3, [r3,r1] */
    r3 = LD32(r3 + r1);
    /* 0811C670: mov r2, #0xa */
    r2 = 0xA;
    /* 0811C672: mul r0, r2 */
    r0 = r0 * r2;
    /* 0811C674: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0811C676: ldrh r0, [r3] */
    r0 = LD16(r3);
    /* 0811C678: strh r0, [r5,#0x1a] */
    ST16(r5 + 0x1A, r0);
    /* 0811C67A: ldrh r0, [r3,#2] */
    r0 = LD16(r3 + 2);
    /* 0811C67C: strh r0, [r5,#0x1e] */
    ST16(r5 + 0x1E, r0);
    /* 0811C67E: ldrh r0, [r3,#4] */
    r0 = LD16(r3 + 4);
    /* 0811C680: strh r0, [r5,#0x14] */
    ST16(r5 + 0x14, r0);
    /* 0811C682: ldrh r0, [r3,#6] */
    r0 = LD16(r3 + 6);
    /* 0811C684: strh r0, [r5,#0x16] */
    ST16(r5 + 0x16, r0);
    /* 0811C686: ldrh r0, [r3,#8] */
    r0 = LD16(r3 + 8);
    /* 0811C688: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x811C68C | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811C68C);
        SYNC_CHECK(0x811C68C, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x811C68C);
    }
    /* 0811C68C: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C690 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811C690);
        SYNC_CHECK(0x811C690, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811C690);
    }
    /* 0811C690: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x811C694 | 1u;
        CALL_LEAF(sprite_noShadow, 0x811C694);
        SYNC_CHECK(0x811C694, R2, R5);
        lr = LR;
        RET_ASSERT(0x811C694);
    }
    /* 0811C694: mov r0, #1 */
    r0 = 1;
    /* 0811C696: strb r0, [r5,#0xb] */
    ST8(r5 + 0xB, r0);
L_0811C698:;
    /* 0811C698: ldrb r0, [r5,#0xb] */
    r0 = LD8(r5 + 0xB);
    /* 0811C69A: cmp r0, #1 */
    if (r0 != 1) {
        goto L_0811C6B6;
    }
    /* 0811C69C: bne loc_811C6B6 */
    /* 0811C69E: bl sprite_isWithinScreenBounds */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C6A2 | 1u;
        CALL_LEAF(sprite_isWithinScreenBounds, 0x811C6A2);
        SYNC_CHECK(0x811C6A2, R5);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C6A2);
    }
    /* 0811C6A2: beq loc_811C6C2 */
    if (COND_EQ) {
        goto L_0811C6C2;
    }
    /* 0811C6A4: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 0811C6A6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0811C6B0;
    }
    /* 0811C6A8: beq loc_811C6B0 */
    /* 0811C6AA: mov r0, #8 */
    r0 = 8;
    /* 0811C6AC: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811C6AE: b loc_811C6C2 */
    goto L_0811C6C2;
L_0811C6B0:;
    /* 0811C6B0: mov r0, #2 */
    r0 = 2;
    /* 0811C6B2: strb r0, [r5,#0xb] */
    ST8(r5 + 0xB, r0);
    /* 0811C6B4: b loc_811C6C2 */
    goto L_0811C6C2;
L_0811C6B6:;
    /* 0811C6B6: bl sprite_isWithinScreenBounds */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C6BA | 1u;
        CALL_LEAF(sprite_isWithinScreenBounds, 0x811C6BA);
        SYNC_CHECK(0x811C6BA, R5);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C6BA);
    }
    /* 0811C6BA: bne loc_811C6C2 */
    if (COND_NE) {
        goto L_0811C6C2;
    }
    /* 0811C6BC: mov r0, #0 */
    r0 = 0;
    /* 0811C6BE: strb r0, [r5,#9] */
    ST8(r5 + 9, r0);
    /* 0811C6C0: strh r0, [r5,#0xa] */
    ST16(r5 + 0xA, r0);
L_0811C6C2:;
    /* 0811C6C2: bl sprite_advancePointersByVelocity */
    {
        SYNC_SNAP(R3, R5) LR = (u32)0x811C6C6 | 1u;
        CALL_LEAF(sprite_advancePointersByVelocity, 0x811C6C6);
        SYNC_CHECK(0x811C6C6, R3, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811C6C6);
    }
    /* 0811C6C6: bl sprite_setCoordinatesFromObjectPosition_811C7A0 */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x811C6CA | 1u;
        CALL_LEAF(sprite_setCoordinatesFromObjectPosition_811C7A0, 0x811C6CA);
        SYNC_CHECK(0x811C6CA, R2, R5);
        lr = LR;
        RET_ASSERT(0x811C6CA);
    }
    /* 0811C6CA: bl sprite_update */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C6CE | 1u;
        CALL_LEAF(sprite_update, 0x811C6CE);
        SYNC_CHECK(0x811C6CE, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811C6CE);
    }
    /* 0811C6CE: pop {pc} */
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
static u32 sub_811C654_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_updateTableDrivenScreenMover_811C654);
    LR = return_address;
    return R0;
}

/*
 * sprite_updateTableDrivenScreenMover_811C654(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_updateTableDrivenScreenMover_811C654(void) {
    R0 = sub_811C654_typed(R5);
    return DONE;
}

/* ── sprite_isWithinScreenBounds ── */
/*
 * sprite_isWithinScreenBounds: Returns whether a sprite's position lies inside the screen area padded by 32 px
 * on every side.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C754-0811C784 THUMB, bn6f asm32.s:31748). Contract: inputs r5 lr; outputs nz.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_isWithinScreenBounds_typed) */
static Next L_sprite_isWithinScreenBounds(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz;
    /* 0811C754: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C756: bl sprite_getCoordinates */
    {
        SYNC_SNAP(R2) LR = (u32)0x811C75A | 1u;
        CALL_LEAF(sprite_getCoordinates, 0x811C75A);
        SYNC_CHECK(0x811C75A, R2);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C75A);
    }
    /* 0811C75A: ldr r2, dword_811C778 // =0xffffffe0 */
    r2 = 0xFFFFFFE0;
    /* 0811C75C: cmp r0, r2 */
    if ((s32)r0 < (s32)r2) {
        goto L_0811C774;
    }
    /* 0811C75E: blt loc_811C774 */
    /* 0811C760: cmp r1, r2 */
    if ((s32)r1 < (s32)r2) {
        goto L_0811C774;
    }
    /* 0811C762: blt loc_811C774 */
    /* 0811C764: ldr r3, off_811C77C // =0x110 */
    r3 = 0x110;
    /* 0811C766: cmp r0, r3 */
    if ((s32)r0 > (s32)r3) {
        goto L_0811C774;
    }
    /* 0811C768: bgt loc_811C774 */
    /* 0811C76A: ldr r3, off_811C780 // =0xc0 */
    r3 = 0xC0;
    /* 0811C76C: cmp r1, r3 */
    if ((s32)r1 > (s32)r3) {
        goto L_0811C774;
    }
    /* 0811C76E: bgt loc_811C774 */
    /* 0811C770: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0811C772: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0811C774:;
    /* 0811C774: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 0811C776: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_isWithinScreenBounds_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_isWithinScreenBounds);
    LR = return_address;
}

/*
 * sprite_isWithinScreenBounds(r5 = a5) -> nothing. The other results its contract lists (nz) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_isWithinScreenBounds(void) {
    sprite_isWithinScreenBounds_typed(R5);
    return DONE;
}

/* ── sprite_advancePointersByVelocity ── */
/*
 * sprite_advancePointersByVelocity: Per-frame step that advances the two 32-bit pointer fields at r5+0x18 and
 * r5+0x1c by the sprite's signed x/y velocity from r5+0x14/r5+0x16, each scaled by 16.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C784-0811C7A0 THUMB, bn6f asm32.s:31780). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_advancePointersByVelocity_typed) */
static Next L_sprite_advancePointersByVelocity(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
    /* 0811C784: ldr r0, [r5,#0x18] */
    r0 = LD32(r5 + 0x18);
    /* 0811C786: mov r2, #0x14 */
    r2 = 0x14;
    /* 0811C788: ldrsh r1, [r5,r2] */
    r1 = LDS16(r5 + r2);
    /* 0811C78A: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0811C78C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0811C78E: str r0, [r5,#0x18] */
    ST32(r5 + 0x18, r0);
    /* 0811C790: ldr r0, [r5,#0x1c] */
    r0 = LD32(r5 + 0x1C);
    /* 0811C792: mov r2, #0x16 */
    r2 = 0x16;
    /* 0811C794: ldrsh r1, [r5,r2] */
    r1 = LDS16(r5 + r2);
    /* 0811C796: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0811C798: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0811C79A: str r0, [r5,#0x1c] */
    ST32(r5 + 0x1C, r0);
    /* 0811C79C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_advancePointersByVelocity_typed(u32 sprite_object) {
    R5 = sprite_object;
    u32 return_address = LR;
    run(L_sprite_advancePointersByVelocity);
    LR = return_address;
}

/*
 * sprite_advancePointersByVelocity(r5 = sprite_object) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_advancePointersByVelocity(void) {
    sprite_advancePointersByVelocity_typed(R5);
    return DONE;
}

/* ── sprite_setCoordinatesFromObjectPosition_811C7A0 ── */
/*
 * sprite_setCoordinatesFromObjectPosition_811C7A0: Proposed name: battleObject_syncSpritePosition_811C7A0. Copies the object's stored X and Y
 * position fields into its sprite's coordinates.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C7A0-0811C9FC THUMB, bn6f asm32.s:31800). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C7A0_typed) */
static Next L_sprite_setCoordinatesFromObjectPosition_811C7A0(void) {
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
    /* 0811C7A0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C7A2: ldrh r0, [r5,#0x1a] */
    r0 = LD16(r5 + 0x1A);
    /* 0811C7A4: ldrh r1, [r5,#0x1e] */
    r1 = LD16(r5 + 0x1E);
    /* 0811C7A6: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811C7AA | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811C7AA);
        SYNC_CHECK(0x811C7AA, R5);
        lr = LR;
        RET_ASSERT(0x811C7AA);
    }
    /* 0811C7AA: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_811C7A0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_setCoordinatesFromObjectPosition_811C7A0);
    LR = return_address;
}

/*
 * sprite_setCoordinatesFromObjectPosition_811C7A0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_setCoordinatesFromObjectPosition_811C7A0(void) {
    sub_811C7A0_typed(R5);
    return DONE;
}
