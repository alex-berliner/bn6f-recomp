/*
 * menu/navicust_sprites.c
 * Sprites of the NaviCust screen: blocks, cursor and side pictures.
 * The beast sequence sprite of the NaviCust screen.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_aiStateJumpTableDispatcher_8117EC8 ── */
void init_beast_sp_cursor(S2008450 *sprite);
void dispatch_beast_sp_action(S2008450 *object);
void battleObject_resetScaleCounter(S2008450 *sprite_arg);

/* CurState holds the byte offset of the AI state's handler. */
enum { BEAST_SP_STATE_INIT = 0, BEAST_SP_STATE_ACTION = 4, BEAST_SP_STATE_RESET_SCALE = 8 };

/* Run the handler for the BeastSP object's current AI state. */
static void dispatch_beast_sp_ai_state(S2008450 *battleObject) {
    switch (battleObject->CurState) {
    case BEAST_SP_STATE_INIT:
        init_beast_sp_cursor(battleObject);
        break;
    case BEAST_SP_STATE_ACTION:
        dispatch_beast_sp_action(battleObject);
        break;
    case BEAST_SP_STATE_RESET_SCALE:
        battleObject_resetScaleCounter(battleObject);
        break;
    default:
        /* no handler: outside the state table */
        break;
    }
}

Next battleObject_aiStateJumpTableDispatcher_8117EC8(void) {
    dispatch_beast_sp_ai_state(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpInit_8117EE8 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
void dispatch_beast_sp_action(S2008450 *object);

enum {
    BEAST_SP_CURSOR_GUI_SPRITE = 0x11,
    BEAST_SP_CURSOR_SPRITE_BYTE3 = 0x80, /* stored in byte 3 of the sprite data by the GUI sprite setup */
    BEAST_SP_CURSOR_ANIMATION = 0,
    BEAST_SP_CURSOR_PRIORITY = 3,
    BEAST_SP_CURSOR_SPRITE_FIELD_A = 3,
    BEAST_SP_CURSOR_SCREEN_X = 0xB8,
};

/* Initialize the beast-slot battle cursor sprite: load its GUI sprite, set up
 * animation, shadow and priority, apply the per-slot table values, position it,
 * then run its first action. */
void init_beast_sp_cursor(S2008450 *sprite) {
    ObjectHeader *header = (ObjectHeader *)sprite;

    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(BEAST_SP_CURSOR_GUI_SPRITE, A_unk_201DD70, (uintptr_t)sprite,
                                          BEAST_SP_CURSOR_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, BEAST_SP_CURSOR_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SP_CURSOR_PRIORITY, (ObjectHeader *)sprite);

    /* per-slot value from the table, indexed by the cursor's slot number */
    slot_store_halfword_and_clear_field(off_8117F44[sprite->Param1], sprite);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, BEAST_SP_CURSOR_SPRITE_FIELD_A);

    sprite->CurState = CUR_STATE_UPDATE;
    sprite->CurAction = 0;
    sprite->CurPhase = 0;

    /* fixed screen X, per-slot screen Y */
    u32 y = byte_8117F68[sprite->Param1];
    sprite->PosY = y;
    set_sprite_coordinates(BEAST_SP_CURSOR_SCREEN_X, y, (BattleObject *)sprite);

    dispatch_beast_sp_action(sprite);
}

/* battleObject_beastSpInit_8117EE8(r5 = sprite, r10 preserved through dispatch) -> r2 r3 r5 r10 r11 */
Next battleObject_beastSpInit_8117EE8(void) {
    init_beast_sp_cursor(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDispatchAction_8117F78 ── */
void refresh_menu_row_state(S2008450 *entry);
void beastsp_dispatch_to_phase_handler(S2008450 *row);
void submenu_updateChipPalette(S2008450 *chip);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* The actions of a submenu row sprite: byte offsets into off_8117F94 (submenu_refreshRowState_8117F9C,
 * battle_beastsp_dispatchToPhaseHandler_8117FC4) */
enum { ROW_ACTION_REFRESH = 0, ROW_ACTION_PHASE = 4 };

/* One frame of a submenu row sprite: run its action, then update its palette and its sprite. */
void dispatch_beast_sp_action(S2008450 *row) {
    switch (row->CurAction) {
    case ROW_ACTION_REFRESH:
        refresh_menu_row_state(row);
        break;
    case ROW_ACTION_PHASE:
        beastsp_dispatch_to_phase_handler(row);
        break;
    default: /* no such entry in the table */
        break;
    }
    submenu_updateChipPalette(row);
    sprite_update_frame((ObjectHeader *)row);
}

Next battleObject_beastSpDispatchAction_8117F78(void) {
    dispatch_beast_sp_action(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_refreshRowState_8117F9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_submenu_entry_state(S2008450 *entry);
/* generated wrapper: submenu_updateEntryState_8118104 calls its typed function update_submenu_entry_state directly (C values, no guest registers) */
static inline void call_sub_8118104(S2008450 *entry) {
    update_submenu_entry_state(entry);
}

void submenu_render_entry_text(S2008450 *entry);

S2008450 *submenu_applyRowSpriteParam(S2008450 *object);
/* generated wrapper: submenu_applySpriteParamForRow calls its typed function submenu_applyRowSpriteParam directly (C values, no guest registers) */
static inline S2008450 *call_submenu_applySpriteParamForRow(S2008450 *object) {
    return submenu_applyRowSpriteParam(object);
}

typedef struct {
    S2008450 *row_address;
} call_battleObject_setBeastOutPhaseAndSprite_81182A4_result_sub_8117F9C;
void set_beast_out_phase_and_sprite(S2008450 *obj);
/* generated wrapper: battleObject_setBeastOutPhaseAndSprite_81182A4 calls its typed function set_beast_out_phase_and_sprite directly (C values, no guest registers) */
static inline call_battleObject_setBeastOutPhaseAndSprite_81182A4_result_sub_8117F9C
call_battleObject_setBeastOutPhaseAndSprite_81182A4_sub_8117F9C(S2008450 *entry) {
    set_beast_out_phase_and_sprite(entry);
    return (call_battleObject_setBeastOutPhaseAndSprite_81182A4_result_sub_8117F9C){entry};
}

enum {
    ROW_PHASE_MARKED = 4,    /* phase given to a row that was idle */
    ROW_ACTION_REFRESHED = 4 /* action given to a row once it has been redrawn */
};

/* Refresh one submenu row.
 * An idle row (phase 0) is only marked. Otherwise the row is updated and redrawn,
 * given its new action, and its phase is reset to idle. */
void refresh_menu_row_state(S2008450 *entry) {
    /* the row's action and phase bytes sit where a battle object keeps them */
    BattleObject *row = (BattleObject *)entry;

    if (row->CurPhase == 0) {
        row->CurPhase = ROW_PHASE_MARKED;
        return;
    }

    call_sub_8118104(entry);
    submenu_render_entry_text(entry);
    entry = call_submenu_applySpriteParamForRow(entry);
    call_battleObject_setBeastOutPhaseAndSprite_81182A4_sub_8117F9C(entry);

    row->CurAction = ROW_ACTION_REFRESHED;
    row->CurPhase = 0;
}

/* submenu_refreshRowState_8117F9C(r5, r10, lr) -> r5, r10, r11 */
Next submenu_refreshRowState_8117F9C(void) {
    u32 saved_r4 = R4, entry = R5, saved_r6 = R6, saved_r7 = R7;
    refresh_menu_row_state(G(S2008450, entry));
    R4 = saved_r4;
    R5 = entry;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastsp_dispatchToPhaseHandler_8117FC4 ── */
void clear_beast_out_submenu_flag(BattleObject *obj);
void ease_toward_target(S2008450 *work);
void tick_submenu_entry_delay(S2008450 *entry);
void scale_up_then_open_row(S2008450 *entity);
void scale_down_then_finish(S2008450 *entity);
void reset_submenu(S2008450 *submenu);
u32 battle_object_cur_state_row_ptr(S2008450 *object);

/* The phases of a submenu row sprite: byte offsets into off_8117FE0 (battleObject_clearBeastOutSubmenuFlag_8117FF8,
 * battle_beastSpStepHalfwayToTarget_811800C, submenu_entryDelayTick, submenu_growSpriteScaleStep_811805C, loc_8118098,
 * submenu_reset) */
enum {
    ROW_PHASE_CLEAR_FLAG = 0,
    ROW_PHASE_EASE = 4,
    ROW_PHASE_DELAY = 8,
    ROW_PHASE_GROW = 12,
    ROW_PHASE_SHRINK = 16,
    ROW_PHASE_RESET = 20
};

/* Run the phase of a row sprite, then store where it is in its menu row. */
void beastsp_dispatch_to_phase_handler(S2008450 *row) {
    switch (row->CurPhase) {
    case ROW_PHASE_CLEAR_FLAG:
        clear_beast_out_submenu_flag((BattleObject *)row);
        break;
    case ROW_PHASE_EASE:
        ease_toward_target(row);
        break;
    case ROW_PHASE_DELAY:
        tick_submenu_entry_delay(row);
        break;
    case ROW_PHASE_GROW:
        scale_up_then_open_row(row);
        break;
    case ROW_PHASE_SHRINK:
        scale_down_then_finish(row);
        break;
    case ROW_PHASE_RESET:
        reset_submenu(row);
        break;
    default: /* no such entry in the table */
        break;
    }
    Rec_beastsp_dispatch_to_phase_handler_state_row *menu_row =
        (Rec_beastsp_dispatch_to_phase_handler_state_row *)(uintptr_t)battle_object_cur_state_row_ptr(row);
    menu_row->unk_0E = row->PosY;
}

Next battle_beastsp_dispatchToPhaseHandler_8117FC4(void) {
    beastsp_dispatch_to_phase_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearBeastOutSubmenuFlag_8117FF8 ── */
void set_beast_out_phase_and_sprite(S2008450 *obj);

/* Clear the submenu's Beast-Out flag when the battle object is in phase zero. */
void clear_beast_out_submenu_flag(BattleObject *obj) {
    set_beast_out_phase_and_sprite((S2008450 *)obj);

    if (obj->CurPhase == 0) {
        sSubmenu.YesNoCursor = 0;
    }
}

/* battleObject_clearBeastOutSubmenuFlag_8117FF8(r5 = battle object) -> r5 */
Next battleObject_clearBeastOutSubmenuFlag_8117FF8(void) {
    u32 saved_r5 = R5;
    clear_beast_out_submenu_flag(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStepHalfwayToTarget_811800C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_sub_811800C(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

enum {
    BEAST_SP_PHASE_TARGET_REACHED = 8,
    /* This delay follows arrival, while AI_ATTACK_STEP_TIMER_START_STEP precedes movement. */
    BEAST_SP_ARRIVAL_DELAY_FRAMES = 2
};

/* Move halfway toward the target and start the next phase on arrival. */
void ease_toward_target(S2008450 *work) {
    s32 target = work->TargetPos;
    s32 current = work->PosY;

    work->PosY = call_calc_stepHalfwayToTarget_8118320_sub_811800C(target, current);

    if (work->TargetPos == work->PosY) {
        work->CurPhase = BEAST_SP_PHASE_TARGET_REACHED;
        work->StepTimer = BEAST_SP_ARRIVAL_DELAY_FRAMES;
    }
}

/* battle_beastSpStepHalfwayToTarget_811800C(r5 = work struct) */
Next battle_beastSpStepHalfwayToTarget_811800C(void) {
    ease_toward_target(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_entryDelayTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_submenu_entry_state(S2008450 *entry);
/* generated wrapper: submenu_updateEntryState_8118104 calls its typed function update_submenu_entry_state directly (C values, no guest registers) */
static inline void call_sub_8118104_submenu_entryDelayTick(S2008450 *entry) {
    update_submenu_entry_state(entry);
}

void submenu_render_entry_text(S2008450 *entry);

S2008450 *submenu_applyRowSpriteParam(S2008450 *object);
/* generated wrapper: submenu_applySpriteParamForRow calls its typed function submenu_applyRowSpriteParam directly (C values, no guest registers) */
static inline void call_submenu_applySpriteParamForRow_submenu_entryDelayTick(S2008450 *object) {
    submenu_applyRowSpriteParam(object);
}

/* Count down the entry's delay; when it runs out, settle the entry and redraw its row. */
void tick_submenu_entry_delay(S2008450 *entry) {
    s32 remaining = entry->StepTimer - 1;
    entry->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Reset the entry and refresh its text and row sprite. */
    entry->PosY = entry->PosX;
    entry->CurPhase = 0;
    sSubmenu.YesNoCursor = sSubmenu.YesNoCursor >> 1;

    call_sub_8118104_submenu_entryDelayTick(entry);
    submenu_render_entry_text(entry);
    call_submenu_applySpriteParamForRow_submenu_entryDelayTick(entry);
}

Next submenu_entryDelayTick(void) {
    u32 entry = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    tick_submenu_entry_delay(G(S2008450, entry));
    R4 = saved_r4;
    R5 = entry;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_growSpriteScaleStep_811805C ── */
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
void update_submenu_entry_state(S2008450 *entry);
void submenu_render_entry_text(S2008450 *entry);
S2008450 *submenu_applyRowSpriteParam(S2008450 *object);

enum {
    ENTRY_SCALE_STEP = 0x30,     /* change of the scale per frame */
    ENTRY_SCALE_BASE = 0x40,     /* scale of a shrunk entry, and the fixed horizontal scale */
    ENTRY_SCALE_FULL = 0xFF,     /* scale of a fully grown entry */
    ENTRY_PHASE_GROWN = 0x10,    /* phase once the entry has reached full size */
    ENTRY_STATE_OUT_OF_LIST = 1, /* the entry's row is outside the list */
    ENTRY_STATE_IN_LIST = 0x23,  /* the entry's row is inside the list */
    ENTRY_ROW_CURSOR_BIAS = 2    /* subtracted from cursor + list index to get the list row */
};

/* submenu_growSpriteScaleStep_811805C: entity scale-up step. Called once per frame while the entry
 * grows toward full size. Once full, sets the entry's state according to whether
 * the entry's row is inside the submenu's list. */
void scale_up_then_open_row(S2008450 *entity) {
    /* Step the scale up, clamping at full size. */
    u32 scale = entity->Scale + ENTRY_SCALE_STEP;
    if (scale >= ENTRY_SCALE_FULL) {
        scale = ENTRY_SCALE_FULL;
    }
    entity->Scale = scale;
    apply_scale_parameters(0, ENTRY_SCALE_BASE, scale, (ObjectHeader *)entity);

    /* Not fully scaled yet: try again on the next frame. */
    if (entity->Scale != ENTRY_SCALE_FULL) {
        return;
    }

    entity->CurPhase = ENTRY_PHASE_GROWN;

    /* The row must lie in [0, entry count). */
    s32 row = sSubmenu.CursorB + entity->ListIndex - ENTRY_ROW_CURSOR_BIAS;
    u32 state = ENTRY_STATE_OUT_OF_LIST;
    if (row >= 0 && row < sSubmenu.EntryCount) {
        state = ENTRY_STATE_IN_LIST;
    }
    entity->Flags = state;
}

/* loc_8118098: entity scale-down step. Called while the entry shrinks back
 * to base size. Once there, copies the saved position, makes the sprite
 * unscalable, and refreshes the submenu's entry text and row sprite. */
void scale_down_then_finish(S2008450 *entity) {
    /* Step the scale down, clamping at base size. */
    s32 scale = entity->Scale - ENTRY_SCALE_STEP;
    if (scale <= ENTRY_SCALE_BASE) {
        scale = ENTRY_SCALE_BASE;
    }
    entity->Scale = scale;
    ScaleParameters applied = apply_scale_parameters(0, ENTRY_SCALE_BASE, scale, (ObjectHeader *)entity);

    /* Not yet back at base scale: try again on the next frame. */
    if (entity->Scale != ENTRY_SCALE_BASE) {
        return;
    }

    /* Copy the saved horizontal position over the vertical one. */
    entity->PosY = entity->PosX;
    entity->CurPhase = 0;
    sSubmenu.SubStateOffset = 0;

    sprite_makeUnscalable_body((ObjectHeader *)entity, applied.y_after);
    store_script_param((ObjectHeader *)entity, 0);
    update_submenu_entry_state(entity);
    submenu_render_entry_text(entity);
    submenu_applyRowSpriteParam(entity);
}

/* submenu_growSpriteScaleStep_811805C: entry point for the grow step. */
Next submenu_growSpriteScaleStep_811805C(void) {
    scale_up_then_open_row(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* loc_8118098: entry point for the shrink step. The registers the callees may
 * change but the original keeps are put back after the call. */
Next loc_8118098(void) {
    u32 saved_r4 = R4, entry = R5, saved_r6 = R6, saved_r7 = R7;
    scale_down_then_finish(G(S2008450, entry));
    R4 = saved_r4;
    R5 = entry;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_reset ── */
void update_submenu_entry_state(S2008450 *entry);
void submenu_render_entry_text(S2008450 *entry);
S2008450 *submenu_applyRowSpriteParam(S2008450 *object);

/* Resets the submenu: clears the entry's current phase, updates the entry's state,
 * renders its text, applies the row's sprite parameter and then restarts the
 * submenu's sub-state. */
void reset_submenu(S2008450 *submenu) {
    submenu->CurPhase = 0;
    update_submenu_entry_state(submenu);
    submenu_render_entry_text(submenu);
    submenu_applyRowSpriteParam(submenu);
    sSubmenu.SubStateOffset = 0;
}

/* submenu_reset: r5 r10 lr -> r5 r10 r11 */
Next submenu_reset(void) {
    u32 saved_r4 = R4, submenu = R5, saved_r6 = R6, saved_r7 = R7;
    reset_submenu(G(S2008450, submenu));
    R4 = saved_r4;
    R5 = submenu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_resetScaleCounter_81180FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_resetScaleCounter_81180FC(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* battleObject_resetScaleCounter_81180FC: 081180FC-08118104 THUMB, bn6f.
 * Tail-calls sprite_clearScaleCounterAndMakeUnscalable_804668A with r5 unchanged.
 * The callee's results (r0-r7, flags) are left in place by the wrapper call.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void battleObject_resetScaleCounter_with_offset_or_mask(S2008450 *sprite_arg, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_resetScaleCounter_81180FC(sprite_arg,
                                                                                                  offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void battleObject_resetScaleCounter(S2008450 *sprite_arg) {
    u32 offset_or_mask = 0;
    battleObject_resetScaleCounter_with_offset_or_mask(sprite_arg, &offset_or_mask);
}

/* battleObject_resetScaleCounter_81180FC(r5 = sprite arg) -> returns via lr */
Next battleObject_resetScaleCounter_81180FC(void) {
    battleObject_resetScaleCounter_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── submenu_updateEntryState_8118104 ── */
enum { SUBMENU_CURSOR_SLOT = 2 };

/* Show the entry only when its slot corresponds to an item in the list. */
void update_submenu_entry_state(S2008450 *entry) {
    s32 slot = entry->Param1;
    s32 step = sSubmenu.CursorB != 0;

    /* Allow at most one slot above the cursor. */
    if (step + slot < SUBMENU_CURSOR_SLOT) {
        entry->Flags = OBJECT_FLAG_ACTIVE;
        return;
    }

    s32 position = sSubmenu.CursorB + slot - SUBMENU_CURSOR_SLOT;
    s32 limit = sSubmenu.EntryCount;
    if (position < limit) {
        entry->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    } else {
        entry->Flags = OBJECT_FLAG_ACTIVE;
    }
}

Next submenu_updateEntryState_8118104(void) {
    update_submenu_entry_state(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_renderEntryText ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    FIRST_ROW_NUMBER = 2,       /* row number of the entry drawn at the cursor position */
    SLOT_HALFWORDS = 2,         /* each list slot is an id followed by an amount */
    UNCOUNTED_ENTRY_ID = 0x14C, /* this entry has no amount of its own */
    PALETTE_COUNTED = 0,
    PALETTE_NONE_LEFT = 2,
    PALETTE_UNCOUNTED = 4,
    ENTRY_TEXT_WIDTH = 8
};

/* id of the entry whose name is the first one in the text script */
#define FIRST_TEXT_ID 0x90u

/* Draws the text of one submenu entry and picks its palette.
 * Does nothing if the entry's list index is out of range. */
void submenu_render_entry_text(S2008450 *entry) {
    s32 index = sSubmenu.CursorB + entry->Param1 - FIRST_ROW_NUMBER;
    if (index < 0 || index >= sSubmenu.EntryCount) {
        return;
    }

    s32 slot = index * SLOT_HALFWORDS;
    u32 id = word_201DA80[slot];

    u32 amount;
    u32 palette;
    if (id == UNCOUNTED_ENTRY_ID) {
        palette = PALETTE_UNCOUNTED;
        amount = id;
    } else {
        amount = word_201DA80[slot + 1];
        palette = (amount != 0) ? PALETTE_COUNTED : PALETTE_NONE_LEFT;
    }
    entry->PaletteBase = palette;
    eToolkit.Unk200a220_Ptr->Unk_08 = amount;

    /* four ids share one text */
    u32 text_index = (word_201DA80[slot] - FIRST_TEXT_ID) >> 2;

    /* each row has its own work buffer and VRAM destination */
    u32 work_buffer = off_811819C[entry->Param1];
    u32 vram_dest = byte_81181C0[entry->Param1];

    render_text_entry(TextScript873EA50, text_index, work_buffer, vram_dest, ENTRY_TEXT_WIDTH, 1, A_dword_86B7AE0, 0);
}

/* The text renderer can change r4-r7, which the original restores from its stack. */
Next submenu_renderEntryText(void) {
    u32 saved_r4 = R4, entry = R5, saved_r6 = R6, saved_r7 = R7;
    submenu_render_entry_text(G(S2008450, entry));
    R4 = saved_r4;
    R5 = entry;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_applySpriteParamForRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_submenu_applySpriteParamForRow(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

enum {
    ROW_PARAM_BASE = 2,   /* the object's Param1 value that stands for the submenu's base row */
    HALFWORDS_PER_ROW = 2 /* each row record in word_201DA80 is two halfwords */
};

/* Applies the sprite parameter for the submenu row this object shows.
 * Row = sSubmenu base row + the object's Param1 - 2. Rows that are negative
 * or at/after the submenu's entry count are skipped. Returns the object unchanged. */
S2008450 *submenu_applyRowSpriteParam(S2008450 *object) {
    s32 row = sSubmenu.CursorB + object->Param1 - ROW_PARAM_BASE;
    if (row < 0) {
        return object;
    }
    if (row >= sSubmenu.EntryCount) {
        return object;
    }

    /* The second halfword of the row's record selects a 32-bit sprite parameter in byte_811820C. */
    u32 paramIndex = word_201DA80[row * HALFWORDS_PER_ROW + 1];
    u32 spriteParam = byte_811820C[paramIndex * sizeof(u32) / sizeof(*byte_811820C)];

    call_sprite_setUnk0x2c_submenu_applySpriteParamForRow(spriteParam, (ObjectHeader *)object);
    return object;
}

/* submenu_applySpriteParamForRow(r5 = object) -> r5 (unchanged) */
Next submenu_applySpriteParamForRow(void) {
    R5 = (u32)(uintptr_t)submenu_applyRowSpriteParam(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPalette_8118234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_submenu_updateChipPalette_8118234(u32 bank,
                                                                                                ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_submenu_updateChipPalette_8118234(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

enum {
    SUBMENU_PHASE_CHIP_PAL = 4,
    CHIP_CURSOR_ID_OFFSET = 2,
    CHIP_FLAG_BIT6 = 0x40,
    CHIP_DEFAULT_PALETTE_BANK = 10,
    CHIP_DEFAULT_PALETTE_INDEX = 1
};

/* Animate the highlighted chip's palette and restore the default for other chips. */
void submenu_updateChipPalette(S2008450 *chip) {
    bool highlighted =
        sSubmenu.JumpOffset02 == SUBMENU_PHASE_CHIP_PAL && sSubmenu.CursorA + CHIP_CURSOR_ID_OFFSET == chip->Param1;

    u32 paletteBank = CHIP_DEFAULT_PALETTE_BANK;
    u32 paletteIndex = CHIP_DEFAULT_PALETTE_INDEX;

    chip->Flags &= ~CHIP_FLAG_BIT6;

    if (highlighted) {
        const Rec_byte_811829C *frame = &byte_811829C[chip->Animation];
        paletteBank = frame->unk_00;
        paletteIndex = frame->unk_01;

        /* Advance after displaying the current frame with its timer at zero. */
        if (chip->AnimationLoaded-- == 0) {
            chip->Animation = frame->unk_02;
            chip->AnimationLoaded = frame->unk_03;
        }
    }

    /* Each palette bank covers two palette slots. */
    call_sprite_setSubEntryPaletteBank_800304A_submenu_updateChipPalette_8118234(paletteBank + (chip->PaletteBase >> 1),
                                                                                 (ObjectHeader *)chip);
    call_sprite_setPalette_submenu_updateChipPalette_8118234(paletteIndex + chip->PaletteBase, (ObjectHeader *)chip);
}

Next submenu_updateChipPalette_8118234(void) {
    submenu_updateChipPalette(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setBeastOutPhaseAndSprite_81182A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_cur_state_row_ptr(S2008450 *object);
/* generated wrapper: battleObject_getCurStateRowPtr_8118314 calls its typed function battle_object_cur_state_row_ptr directly (C values, no guest registers) */
static inline Rec_beastsp_dispatch_to_phase_handler_state_row *call_battleObject_getCurStateRowPtr_8118314(
    S2008450 *object) {
    return G(Rec_beastsp_dispatch_to_phase_handler_state_row, battle_object_cur_state_row_ptr(object));
}

ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_battleObject_setBeastOutPhaseAndSprite_81182A4(u32 script_param,
                                                                                         ObjectHeader *header) {
    store_script_param(header, script_param);
}

enum {
    /* values of the submenu's mode byte (byte offsets, 4 apart) */
    SUBMENU_MODE_SCALABLE = 0x0C,
    SUBMENU_MODE_LOAD_POS_Y = 0x10,

    /* phases of the object */
    PHASE_IDLE = 0,
    PHASE_MOVE_TO_TARGET = 4,
    PHASE_SCALABLE = 0x0C,
    PHASE_LOAD_POS_Y = 0x14,

    BEAST_OUT_ROW_UNK_0C = 0xB8,        /* written to the state row when the mode sets a position */
    SCALABLE_SPRITE_SCALE = 0x40,       /* initial X and Y scale of the scalable sprite */
    SCALABLE_SPRITE_UNK_2C = 0x03FFFFFF /* sprite field 0x2C of the scalable sprite */
};

/* battleObject_setBeastOutPhaseAndSprite_81182A4: sets the battle object's beast-out
 * sprite values and phase from the current state row and the sSubmenu selection. */
void set_beast_out_phase_and_sprite(S2008450 *obj) {
    Rec_beastsp_dispatch_to_phase_handler_state_row *row = call_battleObject_getCurStateRowPtr_8118314(obj);
    u32 submenu_mode = sSubmenu.SubStateOffset;
    u32 phase = PHASE_IDLE;

    if (submenu_mode == SUBMENU_MODE_LOAD_POS_Y) {
        /* Load the object's Y position from the state row. */
        obj->PosY = row->unk_0E;
        phase = PHASE_LOAD_POS_Y;
    } else if (submenu_mode != 0) {
        s32 pos = row->unk_0E;

        row->unk_0C = BEAST_OUT_ROW_UNK_0C;
        obj->PosX = pos;
        obj->PosY = pos;

        if (submenu_mode == SUBMENU_MODE_SCALABLE) {
            /* Scalable sprite: set up scaling, then a fixed 0x2C value. */
            sprite_make_scalable((ObjectHeader *)obj, 0);
            obj->StepTimer = SCALABLE_SPRITE_SCALE;
            apply_scale_parameters(0, SCALABLE_SPRITE_SCALE, SCALABLE_SPRITE_SCALE, (ObjectHeader *)obj);
            call_sprite_setUnk0x2c_battleObject_setBeastOutPhaseAndSprite_81182A4(SCALABLE_SPRITE_UNK_2C,
                                                                                  (ObjectHeader *)obj);
            phase = PHASE_SCALABLE;
        } else {
            /* Other modes: offset from the table entry selected by the mode. */
            obj->TargetPos = pos + byte_8118304[submenu_mode / sizeof(*byte_8118304)];
            phase = PHASE_MOVE_TO_TARGET;
        }
    }

    obj->CurPhase = phase;
}

Next battleObject_setBeastOutPhaseAndSprite_81182A4(void) {
    u32 object = R5;
    set_beast_out_phase_and_sprite(G(S2008450, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_getCurStateRowPtr_8118314 ── */
enum { STATE_ROW_OFFSET_MASK = 0xF0 };

/* The high nibble of SpriteOffset selects the current 16-byte state row. */
u32 battle_object_cur_state_row_ptr(S2008450 *object) {
    u32 row_offset = object->SpriteOffset & STATE_ROW_OFFSET_MASK;
    return (uintptr_t)object + row_offset;
}

Next battleObject_getCurStateRowPtr_8118314(void) {
    R0 = battle_object_cur_state_row_ptr(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── calc_stepHalfwayToTarget_8118320 ── */
/* Move the current value halfway toward the target, rounding toward the current
 * value. Moves only when the remaining step is more than 1; otherwise returns
 * current unchanged. */
u32 step_halfway_to_target(u32 current, u32 target) {
    s32 gap = target - current;

    if (gap >= 0) {
        u32 half_gap = (u32)gap >> 1;
        if (half_gap <= 1) {
            return current;
        }
        return current + half_gap;
    }

    /* Target is below current. Test the magnitude of the half gap, but
     * step by the arithmetic shift of the signed gap (rounds toward -infinity). */
    u32 half_magnitude = (0u - gap) >> 1;
    if (half_magnitude <= 1) {
        return current;
    }
    return current + (gap >> 1);
}

/* calc_stepHalfwayToTarget_8118320(r0 = current, r1 = target) -> r0 */
Next calc_stepHalfwayToTarget_8118320(void) {
    R0 = step_halfway_to_target(R0, R1);
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByIndex_8118344 ── */
SpriteUpdateResult init_beast_out_actor(BattleObject *actor, BattleObject *source,
                                        BeastOutResult_sub_81184EC *sequence_result);
SpriteUpdateResult beast_out_run_battle_step(S2008450 *object, AIState *ai_state, SubMenu *menu,
                                             BeastOutResult_sub_81184EC *sequence_result);
void make_sprite_unscalable(S2008450 *sprite);

/* The actor's state byte is a byte offset into the handler table. */
enum { STATE_INIT_ACTOR = 0, STATE_RUN_BATTLE_STEP = 4, STATE_MAKE_SPRITE_UNSCALABLE = 8 };

/* Run the submenu handler selected by the actor's state.
 * The Beast Out handlers report a palette record and the last sub-frame through the
 * out-parameters; the unscalable-sprite handler leaves both as its own call does. */
static void submenu_dispatch_by_index(S2008450 *actor, SubMenu *menu, BeastOutResult_sub_81184EC *sequence_result,
                                      u32 *palette_record, u32 *last_sub_frame) {
    SpriteUpdateResult report;

    switch (actor->CurState) {
    case STATE_INIT_ACTOR:
        /* the submenu block serves as the source object */
        report = init_beast_out_actor((BattleObject *)actor, (BattleObject *)menu, sequence_result);
        *palette_record = report.palette_record;
        *last_sub_frame = report.last_sub_frame;
        break;
    case STATE_RUN_BATTLE_STEP:
        report = beast_out_run_battle_step(actor, (AIState *)menu, menu, sequence_result);
        *palette_record = report.palette_record;
        *last_sub_frame = report.last_sub_frame;
        break;
    case STATE_MAKE_SPRITE_UNSCALABLE:
        make_sprite_unscalable(actor);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

/* The sSubmenu base is set up before the handler runs and is passed on to it. */
Next submenu_dispatchByIndex_8118344(void) {
    R6 = A_sSubmenu;
    BeastOutResult_sub_81184EC kept = {.r5 = R5, .r11 = R11};
    submenu_dispatch_by_index(G(S2008450, R5), G(SubMenu, R6), &kept, &R2, &R3);
    R5 = kept.r5;
    R11 = kept.r11;
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_initActor_8118368 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult beast_out_run_battle_step(S2008450 *object, AIState *ai_state, SubMenu *menu,
                                             BeastOutResult_sub_81184EC *sequence_result);

/* battle_beastOut_initActor_8118368: sets up the beast-out actor from the source battle object,
 * then runs the first battle step and returns what that step leaves. */

enum {
    BEAST_OUT_GUI_SPRITE_ID_battle_beastOut_initActor_8118368 = 0x12,
    BEAST_OUT_GUI_SPRITE_BYTE3 = 0x80,
    BEAST_OUT_ANIM_ID = 0,
    BEAST_OUT_PRIORITY = 3,
    BEAST_OUT_SLOT_LIST_VALUE = 0x1C0,
    BEAST_OUT_SUB_RECORD_FIELD = 1,
    BEAST_OUT_PALETTE_BANK = 8,
    BEAST_OUT_INITIAL_STATE = 4,
    BEAST_OUT_BASE_X = 0xE6,
    BEAST_OUT_BASE_Y = 0x1B,
    BEAST_OUT_ROW_SPACING = 0x14
};

SpriteUpdateResult init_beast_out_actor(BattleObject *actor, BattleObject *source,
                                        BeastOutResult_sub_81184EC *sequence_result) {
    ObjectHeader *header = (ObjectHeader *)actor;
    ObjectHeader *actor_address = (ObjectHeader *)actor;

    actor->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    /* Attach the GUI sprite and configure how it is drawn. */
    init_gui_sprite_initGuiSprite_8002770(BEAST_OUT_GUI_SPRITE_ID_battle_beastOut_initActor_8118368, A_unk_201F6F0,
                                          (uintptr_t)actor_address, BEAST_OUT_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, BEAST_OUT_ANIM_ID);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_OUT_PRIORITY, actor_address);
    slot_store_halfword_and_clear_field(BEAST_OUT_SLOT_LIST_VALUE, ((S2008450 *)actor_address));
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, BEAST_OUT_SUB_RECORD_FIELD);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(BEAST_OUT_PALETTE_BANK, header,
                                                                     (uintptr_t)actor_address);

    actor->CurState = BEAST_OUT_INITIAL_STATE;

    /* Y position is offset by the source object's row index. */
    u32 row = source->Timer;
    set_sprite_coordinates(BEAST_OUT_BASE_X, BEAST_OUT_BASE_Y + row * BEAST_OUT_ROW_SPACING, actor);

    actor->DirectionAngle = 0;

    return beast_out_run_battle_step((S2008450 *)actor, (AIState *)source, (SubMenu *)source, sequence_result);
}

/* battle_beastOut_initActor_8118368(r5 = actor, r6 = source) -> r2 r3 r5 r10 r11 */
Next battle_beastOut_initActor_8118368(void) {
    BeastOutResult_sub_81184EC kept = {.r5 = R5, .r11 = R11};
    SpriteUpdateResult update = init_beast_out_actor(G(BattleObject, R5), G(BattleObject, R6), &kept);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = kept.r5;
    R11 = kept.r11;
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_runBattleStep_81183C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 count_alive_enemies_in_row(S2008450 *row_info, SubMenu *self_obj);
/* generated wrapper: battle_aiCountAliveEnemiesInRow_81185C0 calls its typed function count_alive_enemies_in_row directly (C values, no guest registers) */
static inline u32 call_battle_aiCountAliveEnemiesInRow_81185C0(S2008450 *row_info, SubMenu *self_obj) {
    return count_alive_enemies_in_row(row_info, self_obj);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void set_flag_byte_true(u8 *flag_byte);
void beast_set_out_transform(S2008450 *sprite, SubMenu *battleObject);
void tick_beast_out_transform(BattleObject *object, BattleObject *transform, ObjectHeader *object_addr,
                              SubMenu *transform_addr);
u32 init_state_and_sprite(BattleObject *actor, ObjectHeader *actor_addr, SubMenu *sprite_arg);
void init_beast_out_form(BattleObject *obj, ObjectHeader *sprite_object, SubMenu *battle_object);
BeastOutResult_sub_81184EC beast_out_begin(S2008450 *object, SubMenu *param);
void update_beast_out_transform(S2008450 *effect, SubMenu *transform);
void init_beast_sp_sprite(BattleObject *obj, SubMenu *sprite_data);
void finish_beast_out_transform(BattleObject *object, SubMenu *battleData);
void set_byte_if_chatbox_flag_80(u8 *marker);

/* Beast-out steps: the AI sub-state is a byte offset into the handler table. */
enum {
    STEP_SET_FLAG = 0x0,
    STEP_SET_TRANSFORM = 0x4,
    STEP_TRANSFORM_TICK = 0x8,
    STEP_REFRESH_SPRITE = 0xC,
    STEP_INIT_FORM = 0x10,
    STEP_START_SEQUENCE = 0x14,
    STEP_TRANSFORM_UPDATE = 0x18,
    STEP_REFRESH_SPRITE_AGAIN = 0x1C,
    STEP_RESET_VISUALS = 0x20,
    STEP_TRANSFORM_END = 0x24,
    STEP_TRANSFORM_UPDATE_AGAIN = 0x28,
    STEP_SET_TRANSFORM_AGAIN = 0x2C,
    STEP_SET_BYTE_IF_CHATBOX_FLAG = 0x30,
    STEP_SET_TRANSFORM_LAST = 0x34,
    STEP_REFRESH_SPRITE_LAST = 0x38
};

/* Runs one step of the beast-out sequence, then picks the object's animation
 * from the alive-enemy count of its row and advances its sprite. The start
 * sequence step also hands back values of its own through sequence_result.
 * Returns what the sprite update left. */
SpriteUpdateResult beast_out_run_battle_step(S2008450 *object, AIState *ai_state, SubMenu *menu,
                                             BeastOutResult_sub_81184EC *sequence_result) {
    switch (ai_state->SubState) {
    case STEP_SET_FLAG:
        set_flag_byte_true((u8 *)object);
        break;
    case STEP_SET_TRANSFORM:
    case STEP_SET_TRANSFORM_AGAIN:
    case STEP_SET_TRANSFORM_LAST:
        beast_set_out_transform(object, menu);
        break;
    case STEP_TRANSFORM_TICK:
        tick_beast_out_transform((BattleObject *)object, (BattleObject *)menu, (ObjectHeader *)object, menu);
        break;
    case STEP_REFRESH_SPRITE:
    case STEP_REFRESH_SPRITE_AGAIN:
    case STEP_REFRESH_SPRITE_LAST:
        init_state_and_sprite((BattleObject *)object, (ObjectHeader *)object, menu);
        break;
    case STEP_INIT_FORM:
        init_beast_out_form((BattleObject *)object, (ObjectHeader *)object, menu);
        break;
    case STEP_START_SEQUENCE:
        *sequence_result = beast_out_begin(object, menu);
        break;
    case STEP_TRANSFORM_UPDATE:
    case STEP_TRANSFORM_UPDATE_AGAIN:
        update_beast_out_transform(object, menu);
        break;
    case STEP_RESET_VISUALS:
        init_beast_sp_sprite((BattleObject *)object, menu);
        break;
    case STEP_TRANSFORM_END:
        finish_beast_out_transform((BattleObject *)object, menu);
        break;
    case STEP_SET_BYTE_IF_CHATBOX_FLAG:
        set_byte_if_chatbox_flag_80((u8 *)object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    /* Update the animation with the alive-enemy count for this row. */
    u32 enemies_alive = call_battle_aiCountAliveEnemiesInRow_81185C0(object, menu);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, enemies_alive);

    /* Load the animation data, then update the sprite. */
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    return sprite_update_frame((ObjectHeader *)object);
}

/* Thin adapter for the original entry point. */
Next battle_beastOut_runBattleStep_81183C4(void) {
    BeastOutResult_sub_81184EC kept = {.r5 = R5, .r11 = R11};
    SpriteUpdateResult update = beast_out_run_battle_step(G(S2008450, R5), G(AIState, R6), G(SubMenu, R6), &kept);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    R5 = kept.r5;
    R11 = kept.r11;
    RETURN_TO_CALLER();
}

/* ── setFlagByteTrue_8118424 ── */
void set_flag_byte_true(u8 *flag_byte) {
    *flag_byte = 1;
}

Next setFlagByteTrue_8118424(void) {
    set_flag_byte_true(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── beastOutOrProgramAdvanceSetTransform_811842C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_beastOutOrProgramAdvanceSetTransform_811842C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_beastOutOrProgramAdvanceSetTransform_811842C(u32 x, u32 y, u32 sprite) {
    set_sprite_coordinates(x, y, G(BattleObject, sprite));
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline void call_sprite_disableAlpha(ObjectHeader *r5) {
    disable_sprite_alpha(r5, (u32)(uintptr_t)r5);
}

ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader_beastOutOrProgramAdvanceSetTransform_811842C(ObjectHeader *r5) {
    zero_color_shader_slot(r5, (u32)(uintptr_t)r5);
}

void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
/* generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 calls its typed function set_palette_from_offset_table directly (C values, no guest registers) */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4_beastOutOrProgramAdvanceSetTransform_811842C(
    ObjectHeader *sprite_arg, SubMenu *battle_object) {
    set_palette_from_offset_table(battle_object, sprite_arg);
}

BeastSlotMaskResult beast_update_slot_mask(SubMenu *sprite, ObjectHeader *r5_in);
/* generated wrapper: battleObject_updateBeastSpSlotMask_8118604 calls its typed function beast_update_slot_mask directly (C values, no guest registers) */
static inline void call_battleObject_updateBeastSpSlotMask_8118604(ObjectHeader *r5_in, SubMenu *sprite) {
    beast_update_slot_mask(sprite, r5_in);
}

enum {
    MENU_STATE_IGNORES_CHATBOX = 0x28, /* menu state that skips the chatbox check */
    MENU_SUBSTATE_HIDES_SPRITE = 0x0C, /* menu substate with the sprite hidden */
    CHATBOX_FLAG_HIDES_SPRITE = 0x80,
    SPRITE_FLAGS_SHOWN_beastOutOrProgramAdvanceSetTransform_811842C = 0x23,
    TRANSFORM_SPRITE_ANIMATION = 4,
    TRANSFORM_SPRITE_X = 0xE6,
    TRANSFORM_SPRITE_TOP_Y = 0x1B, /* y on the first row */
    TRANSFORM_SPRITE_ROW_HEIGHT = 0x12
};

/* Header flags for the transform sprite: shown, or only active (hidden) while the
 * chatbox or the menu substate asks for it, or when the cursor is on the last entry. */
static u8 beast_transform_state(SubMenu *menu) {
    if (menu->idx_00 != MENU_STATE_IGNORES_CHATBOX) {
        /* the wrapper returns true when the chatbox flag is clear */
        if (!call_chatbox_mask_eFlags2009F38_beastOutOrProgramAdvanceSetTransform_811842C(CHATBOX_FLAG_HIDES_SPRITE)) {
            return OBJECT_FLAG_ACTIVE;
        }
    }
    if (menu->SubStateOffset == MENU_SUBSTATE_HIDES_SPRITE) {
        return OBJECT_FLAG_ACTIVE;
    }

    if (menu->CursorA + menu->CursorB == menu->EntryCount - 1) {
        return OBJECT_FLAG_ACTIVE;
    }
    return SPRITE_FLAGS_SHOWN_beastOutOrProgramAdvanceSetTransform_811842C;
}

/* Sets up the sprite for the beast out / program advance transform: flags, animation and
 * position on the cursor's row, then resets its effects and updates palette and SP slot mask. */
void beast_set_out_transform(S2008450 *sprite, SubMenu *menu) {
    sprite->Flags = beast_transform_state(menu);
    sprite->Animation = TRANSFORM_SPRITE_ANIMATION;

    u32 y = TRANSFORM_SPRITE_TOP_Y + menu->CursorA * TRANSFORM_SPRITE_ROW_HEIGHT;
    call_sprite_setCoordinates_beastOutOrProgramAdvanceSetTransform_811842C(TRANSFORM_SPRITE_X, y, (uintptr_t)sprite);
    call_sprite_disableAlpha((ObjectHeader *)sprite);
    call_sprite_zeroColorShader_beastOutOrProgramAdvanceSetTransform_811842C((ObjectHeader *)sprite);
    call_battleObject_setPaletteFromOffsetTable_81185E4_beastOutOrProgramAdvanceSetTransform_811842C(
        (ObjectHeader *)sprite, menu);
    call_battleObject_updateBeastSpSlotMask_8118604((ObjectHeader *)sprite, menu);
}

Next beastOutOrProgramAdvanceSetTransform_811842C(void) {
    beast_set_out_transform(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformTick ── */
/* Object flags while the beast-out event bit is clear (scroll not yet shown). */
enum {
    BEAST_OUT_EVENT_BIT = 0x80,         /* chatbox event bit checked each tick */
    BEAST_OUT_FLAGS_UNTIL_EVENT = 0x23, /* object flags while that bit is clear */
    BEAST_OUT_SCROLL_RUNNING = 2,       /* scroll state while the transformation runs */
};

BeastSlotMaskResult beast_update_slot_mask(SubMenu *sprite, ObjectHeader *r5_in);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_beastOutTransformTick(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 beast_out_scroll_step(ObjectHeader *effect_index, SubMenu *obj);
typedef struct {
    ObjectHeader *sprite_arg;
    SubMenu *battle_object;
} call_battle_beastOutScrollStep_result_battle_beastOutTransformTick;
/* generated wrapper: battle_beastOutScrollStep calls its typed function beast_out_scroll_step directly (C values, no guest registers) */
static inline call_battle_beastOutScrollStep_result_battle_beastOutTransformTick
call_battle_beastOutScrollStep_battle_beastOutTransformTick(ObjectHeader *effect_index, SubMenu *obj) {
    beast_out_scroll_step(effect_index, obj);
    return (call_battle_beastOutScrollStep_result_battle_beastOutTransformTick){effect_index, obj};
}

void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
/* generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 calls its typed function set_palette_from_offset_table directly (C values, no guest registers) */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4_battle_beastOutTransformTick(
    ObjectHeader *sprite_arg, SubMenu *battle_object) {
    set_palette_from_offset_table(battle_object, sprite_arg);
}

void tick_beast_out_transform(BattleObject *object, BattleObject *transform, ObjectHeader *object_addr,
                              SubMenu *transform_addr) {
    u8 flags = call_chatbox_mask_eFlags2009F38_battle_beastOutTransformTick(BEAST_OUT_EVENT_BIT)
                   ? BEAST_OUT_FLAGS_UNTIL_EVENT
                   : 1;
    u8 scroll_state = BEAST_OUT_SCROLL_RUNNING;

    /* Restore the normal object state when the transformation ends. */
    if (transform->CurAnim == 0) {
        scroll_state = 0;
        flags = 1;
    }

    /* the scroll state byte is the object's DirectionAngle field */
    object->DirectionAngle = scroll_state;
    object->Flags = flags;

    call_battle_beastOutScrollStep_result_battle_beastOutTransformTick scroll =
        call_battle_beastOutScrollStep_battle_beastOutTransformTick(object_addr, transform_addr);
    call_battleObject_setPaletteFromOffsetTable_81185E4_battle_beastOutTransformTick(scroll.sprite_arg,
                                                                                     scroll.battle_object);
    /* submit the Beast SP active-slot mask to the sprite */
    beast_update_slot_mask(scroll.battle_object, scroll.sprite_arg);
}

Next battle_beastOutTransformTick(void) {
    u32 savedR4 = R4, object = R5, transform = R6;
    tick_beast_out_transform(G(BattleObject, object), G(BattleObject, transform), G(ObjectHeader, object),
                             G(SubMenu, transform));
    R4 = savedR4;
    R5 = object;
    R6 = transform;
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_activateAndRefreshSprite_81184A8 ── */
u32 ease_sub_record_fields(ObjectHeader *nibble_selector, SubMenu *source);
void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object);

/* Beast-out start: mark the actor active, reset its direction angle, run the easing
 * step, load its palette and build the Beast/SP sprite mask.
 * `actor` and `actor_addr` are the same object (two struct views of it).
 * Returns the object's address. */
u32 init_state_and_sprite(BattleObject *actor, ObjectHeader *actor_addr, SubMenu *sprite_arg) {
    actor->Flags = OBJECT_FLAG_ACTIVE;
    actor->DirectionAngle = 0;

    ease_sub_record_fields(actor_addr, sprite_arg);
    set_palette_from_offset_table(sprite_arg, actor_addr);
    build_battle_beast_mask(sprite_arg, actor_addr);
    return (uintptr_t)actor_addr;
}

/* battle_beastOut_activateAndRefreshSprite_81184A8(r5 = battle object, r6 = sprite argument) -> r5 */
Next battle_beastOut_activateAndRefreshSprite_81184A8(void) {
    R5 = init_state_and_sprite(G(BattleObject, R5), G(ObjectHeader, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutForm ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, ObjectHeader *object) {
    set_sprite_alpha_blend(alpha_level, object);
}

ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader(ObjectHeader *r5) {
    zero_color_shader_slot(r5, (u32)(uintptr_t)r5);
}

u32 beast_out_scroll_step(ObjectHeader *effect_index, SubMenu *obj);
typedef struct {
    ObjectHeader *sprite_object;
    SubMenu *battle_object;
} call_battle_beastOutScrollStep_result;
/* generated wrapper: battle_beastOutScrollStep calls its typed function beast_out_scroll_step directly (C values, no guest registers) */
static inline call_battle_beastOutScrollStep_result call_battle_beastOutScrollStep(ObjectHeader *effect_index,
                                                                                   SubMenu *obj) {
    beast_out_scroll_step(effect_index, obj);
    return (call_battle_beastOutScrollStep_result){effect_index, obj};
}

void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
/* generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 calls its typed function set_palette_from_offset_table directly (C values, no guest registers) */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4(ObjectHeader *sprite_arg,
                                                                       SubMenu *battle_object) {
    set_palette_from_offset_table(battle_object, sprite_arg);
}

void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object);

enum {
    /* cutscene event flag that keeps the object from being shown */
    BEAST_OUT_HIDE_EVENT_FLAG = 0x80,
    /* object flags while the hide event flag is clear */
    BEAST_OUT_SHOWN_OBJECT_FLAGS = 0x23,
    BEAST_OUT_ALPHA_LEVEL = 10
};

/* Set up an object for the beast-out form: pick its object flags from the
 * cutscene flag, reset blending and color shader, then run the scroll, palette
 * and sprite-mask steps. The scroll step can change which objects the later
 * steps work on, so they use the ones it returns. */
void init_beast_out_form(BattleObject *obj, ObjectHeader *sprite_object, SubMenu *battle_object) {
    u8 object_flags = OBJECT_FLAG_ACTIVE;
    if (call_chatbox_mask_eFlags2009F38(BEAST_OUT_HIDE_EVENT_FLAG)) {
        object_flags = BEAST_OUT_SHOWN_OBJECT_FLAGS;
    }
    obj->Flags = object_flags;
    obj->DirectionAngle = 0;

    call_sprite_setAlpha_8002c7a(BEAST_OUT_ALPHA_LEVEL, sprite_object);
    call_sprite_zeroColorShader(sprite_object);

    call_battle_beastOutScrollStep_result scroll = call_battle_beastOutScrollStep(sprite_object, battle_object);

    call_battleObject_setPaletteFromOffsetTable_81185E4(scroll.sprite_object, scroll.battle_object);
    build_battle_beast_mask(scroll.battle_object, scroll.sprite_object);
}

/* battle_initBeastOutForm(r5 = object, r6 = battle object) -> r10 r11 as the last callee leaves them */
Next battle_initBeastOutForm(void) {
    u32 object = R5;
    init_beast_out_form(G(BattleObject, R5), G(ObjectHeader, R5), G(SubMenu, R6));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutStartSequence_81184EC ── */
void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
u32 beast_out_scroll_step(ObjectHeader *effect_index, SubMenu *obj);
void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object);

enum {
    BEAST_OUT_ALPHA_LEVEL_battle_beastOutStartSequence_81184EC =
        0xA /* blend level of the sprite as the sequence starts */
};

/* Start the beast-out sequence for one battle object.
 * Clears the object's animation byte, marks it active and visible,
 * alpha-blends its sprite, then runs the scroll, palette and mask steps.
 * Returns the object, the parameter and the toolkit; the last field of the
 * result is not computed here (left 0, and the adapter does not use it). */
BeastOutResult_sub_81184EC beast_out_begin(S2008450 *object, SubMenu *param) {
    object->Animation = 0;
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    set_sprite_alpha_blend(BEAST_OUT_ALPHA_LEVEL_battle_beastOutStartSequence_81184EC, (ObjectHeader *)object);
    zero_color_shader_slot((ObjectHeader *)object, (uintptr_t)object);
    beast_out_scroll_step((ObjectHeader *)object, param);
    set_palette_from_offset_table(param, (ObjectHeader *)object);
    build_battle_beast_mask(param, (ObjectHeader *)object);

    return (BeastOutResult_sub_81184EC){(uintptr_t)object, (uintptr_t)param, A_eToolkit, 0};
}

/* battle_beastOutStartSequence_81184EC: r5 = battle object, r6 = parameter -> r5 r6 r10 r11
 * r10 and r11 stay as the last callee left them. */
Next battle_beastOutStartSequence_81184EC(void) {
    BeastOutResult_sub_81184EC res = beast_out_begin(G(S2008450, R5), G(SubMenu, R6));
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformUpdate ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 advance_beast_out_timers(ObjectHeader *battleObject);
u32 beast_out_scroll_step(ObjectHeader *effect_index, SubMenu *obj);
void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object);

enum {
    CHATBOX_BEAST_OUT_FLAG = 0x80,          /* chatbox event flag that selects the effect's flags */
    EFFECT_FLAGS_CHATBOX_FLAG_CLEAR = 0x23, /* effect flags while that chatbox flag is clear */
    TRANSFORM_STATE_TIMERS = 0x28,          /* transform state that runs the timers, not the scroll */
    BEAST_OUT_TIMER_COUNT = 2,              /* timers that must reach their targets */
    BEAST_OUT_STRIP_COUNT = 2               /* scrolling strips that must arrive */
};

/* Per-frame update of the Beast Out transformation:
 *  - sets the effect's flags according to the chatbox flag and clears its animation;
 *  - runs the timer step or the scroll step, depending on the transform's state,
 *    and records whether that step is still in progress;
 *  - refreshes the palette and rebuilds the sprite mask. */
void update_beast_out_transform(S2008450 *effect, SubMenu *transform) {
    u8 effect_flags = 1;
    bool step_active;

    if (chatbox_mask_eFlags(CHATBOX_BEAST_OUT_FLAG) == 0) {
        effect_flags = EFFECT_FLAGS_CHATBOX_FLAG_CLEAR;
    }
    effect->Flags = effect_flags;
    effect->Animation = 0;

    if (transform->JumpOffset02 == TRANSFORM_STATE_TIMERS) {
        step_active = advance_beast_out_timers((ObjectHeader *)effect) != BEAST_OUT_TIMER_COUNT;
    } else {
        step_active = beast_out_scroll_step((ObjectHeader *)effect, transform) != BEAST_OUT_STRIP_COUNT;
    }
    transform->YesNoCursor = step_active ? 1 : 0;

    set_palette_from_offset_table(transform, (ObjectHeader *)effect);
    build_battle_beast_mask(transform, (ObjectHeader *)effect);
}

/* battle_beastOutTransformUpdate(r5, r6) */
Next battle_beastOutTransformUpdate(void) {
    u32 effect_address = R5;
    update_beast_out_transform(G(S2008450, R5), G(SubMenu, R6));
    R5 = effect_address;
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_resetSpriteVisuals_8118550 ── */
/* Constants for the beast-out reset. */
enum {
    CHATBOX_BIT_BEAST_OUT = 0x80,         /* chatbox event flag bit tested on reset */
    BEAST_STATE_FLAGS_EVENT_SET = 1,      /* state byte when that bit is set */
    BEAST_STATE_FLAGS_EVENT_CLEAR = 0x23, /* state byte when that bit is clear */
    BEAST_RESET_ALPHA = 10                /* sprite alpha level after the reset */
};

u32 chatbox_mask_eFlags(u32 flag_mask);
void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
void compute_sprite_tile_offsets(ObjectHeader *battleObject, SubMenu *sprite);
void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object);

/* Beast-out reset: sets the state byte, alpha, colour shader, tile offsets,
 * palette and element mask of the battle object. */
void init_beast_sp_sprite(BattleObject *obj, SubMenu *sprite_data) {
    u8 state_flags =
        chatbox_mask_eFlags(CHATBOX_BIT_BEAST_OUT) != 0 ? BEAST_STATE_FLAGS_EVENT_SET : BEAST_STATE_FLAGS_EVENT_CLEAR;
    obj->Flags = state_flags;
    obj->DirectionAngle = 0;

    set_sprite_alpha_blend(BEAST_RESET_ALPHA, (ObjectHeader *)obj);

    ObjectHeader *header = (ObjectHeader *)obj;
    zero_color_shader_slot(header, (uintptr_t)obj);
    compute_sprite_tile_offsets(header, sprite_data);
    set_palette_from_offset_table(sprite_data, header);
    build_battle_beast_mask(sprite_data, header);
}

Next battle_beastOut_resetSpriteVisuals_8118550(void) {
    u32 object = R5;
    init_beast_sp_sprite(G(BattleObject, R5), G(SubMenu, R6));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformEndStep ── */
/* Beast-out transform constants. */
enum {
    BEAST_OUT_CUTSCENE_FLAG = 0x80,       /* chatbox/cutscene event bit: beast-out sequence */
    BEAST_OUT_FLAGS_IF_FLAG_CLEAR = 0x23, /* object flags once the bit is clear */
    BEAST_OUT_FLAGS_IF_FLAG_SET = 1,      /* object flags while the bit is set */
    BEAST_OUT_END_ALPHA = 0xA,            /* sprite alpha level at the end of the transform */
};

u32 chatbox_mask_eFlags(u32 flag_mask);
void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
u32 beast_out_scroll_step(ObjectHeader *effect_index, SubMenu *obj);
void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg);
void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object);

void finish_beast_out_transform(BattleObject *object, SubMenu *battleData) {
    bool beastOutFlagClear = chatbox_mask_eFlags(BEAST_OUT_CUTSCENE_FLAG) == 0;
    u8 objectFlags = beastOutFlagClear ? BEAST_OUT_FLAGS_IF_FLAG_CLEAR : BEAST_OUT_FLAGS_IF_FLAG_SET;

    /* Reset the transformation state and restore the sprite's appearance. */
    object->DirectionAngle = 0;
    object->Flags = objectFlags;
    set_sprite_alpha_blend(BEAST_OUT_END_ALPHA, (ObjectHeader *)object);
    zero_color_shader_slot((ObjectHeader *)object, (uintptr_t)object);

    /* Update the scroll, palette and sprite mask. */
    beast_out_scroll_step((ObjectHeader *)object, battleData);
    set_palette_from_offset_table(battleData, (ObjectHeader *)object);
    build_battle_beast_mask(battleData, (ObjectHeader *)object);
}

Next battle_beastOutTransformEndStep(void) {
    u32 object = R5;
    finish_beast_out_transform(G(BattleObject, R5), G(SubMenu, R6));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── chatbox_setByteIfFlag80_81185A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_sub_81185A8(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

/* Chatbox event flag bit that causes the caller's marker byte to be set. */
enum { CHATBOX_FLAG_MARKS_BYTE = 0x80 };

/* Set *marker to 1 when the marking bit of the chatbox event flags is set;
 * leaves *marker untouched otherwise. */
void set_byte_if_chatbox_flag_80(u8 *marker) {
    if (call_chatbox_mask_eFlags2009F38_sub_81185A8(CHATBOX_FLAG_MARKS_BYTE) != 0) {
        *marker = 1;
    }
}

Next chatbox_setByteIfFlag80_81185A8(void) {
    set_byte_if_chatbox_flag_80(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_makeSpriteUnscalable_81185B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalable_81185B8(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Make the sprite unscalable: clears its scale counter and sets the unscalable flag.
 * The callee leaves its results (r0-r7 and the flags) in place, so nothing is returned here.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void make_sprite_unscalable_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalable_81185B8(sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void make_sprite_unscalable(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    make_sprite_unscalable_with_offset_or_mask(sprite, &offset_or_mask);
}

/* submenu_makeSpriteUnscalable_81185B8(r5 = sprite) -> callee's results.
 * The original pushes lr and pops it back into pc, so the caller's return address is kept. */
Next submenu_makeSpriteUnscalable_81185B8(void) {
    u32 return_lr = LR;
    make_sprite_unscalable_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_aiCountAliveEnemiesInRow_81185C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_battle_aiCountAliveEnemiesInRow_81185C0(u32 index) {
    return battle_object_slot_address(index);
}

enum {
    ROW_TABLE_HALFWORDS_PER_ENTRY = 2, /* each grid entry is 4 bytes; the id is its first halfword */
    ROW_TABLE_OBJECT_ID_BIAS = 0x90    /* the table stores object ids offset by this much */
};

/* Count the enemy row's alive entries: the base count from row_info,
 * plus one if the object looked up from the grid position is alive. */
u32 count_alive_enemies_in_row(S2008450 *row_info, SubMenu *self_obj) {
    u32 grid_sum = self_obj->TileIndexHigh + self_obj->TileIndexLow;
    u32 object_id = word_201DA80[grid_sum * ROW_TABLE_HALFWORDS_PER_ENTRY] - ROW_TABLE_OBJECT_ID_BIAS;
    ObjectHeader *target =
        (ObjectHeader *)call_battleObject_getByIndex_813B780_battle_aiCountAliveEnemiesInRow_81185C0(object_id);

    /* Read the base count after the call, as the original does */
    u32 count = row_info->Animation;

    if (target->Index != 0) {
        count++;
    }
    return count;
}

/* battle_aiCountAliveEnemiesInRow_81185C0(r5 = row_info, r6 = self_obj) -> r0 */
Next battle_aiCountAliveEnemiesInRow_81185C0(void) {
    R0 = count_alive_enemies_in_row(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_setPaletteFromOffsetTable_81185E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_setPaletteFromOffsetTable_81185E4(u32 palette,
                                                                                         ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

enum {
    TABLE_ENTRIES_PER_OFFSET = 2, /* u16 elements of word_201DA80 per offset step */
    SLOT_INDEX_BIAS = 0x90        /* table entries hold the slot index plus this */
};

/* One 0x10-byte battle object descriptor slot; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 PaletteNumber; /* sprite palette index plus 1 */
    u8 pad_04[12];
} BattleObjectSlot;

/* Look up the battle object descriptor slot selected by the two offsets in `battle_object`,
 * then set the sprite palette to that slot's palette number minus 1.
 * The sum of the offsets selects an entry of word_201DA80, which holds the biased slot index. */
void set_palette_from_offset_table(SubMenu *battle_object, ObjectHeader *sprite_arg) {
    u32 offset_high = battle_object->TileIndexHigh;
    u32 offset_low = battle_object->TileIndexLow;
    u32 slot_index = word_201DA80[(offset_high + offset_low) * TABLE_ENTRIES_PER_OFFSET] - SLOT_INDEX_BIAS;
    /* the slot's address comes back as a number */
    const BattleObjectSlot *slot = (BattleObjectSlot *)call_battleObject_getByIndex_813B780(slot_index);
    u32 palette_index = slot->PaletteNumber - 1; /* a palette number of 0 wraps to 0xFFFFFFFF */
    call_sprite_setPalette_battleObject_setPaletteFromOffsetTable_81185E4(palette_index, sprite_arg);
}

/* battleObject_setPaletteFromOffsetTable_81185E4: takes the battle object and the sprite's object header */
Next battleObject_setPaletteFromOffsetTable_81185E4(void) {
    set_palette_from_offset_table(G(SubMenu, R6), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastSpSlotMask_8118604 ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);

enum {
    BEAST_PATTERN_ID_BASE = 0x90, /* table id of the pattern record with object index 0 */
    PATTERN_ROWS = 7,
    PATTERN_COLUMNS = 5,    /* slots used in each row */
    PATTERN_ROW_STRIDE = 7, /* bytes from one row to the next */
    PATTERN_HEADER_SIZE = 8,
    ALL_SLOTS_MASK = 0x7FFFFFFF,
    FIRST_SLOT_BIT = 1 << 30
};

/* Animation pattern record, layout as this function uses it. */
typedef struct {
    u8 unk_00[PATTERN_HEADER_SIZE];
    u8 Slots[PATTERN_ROWS][PATTERN_ROW_STRIDE];
} BeastSlotPattern;

/* Build a 31-bit mask from a beast sprite's animation pattern and store it in the sprite.
 * The mask starts full; each non-zero slot clears its bit, from the highest bit down.
 * The last argument is not read. */
BeastSlotMaskResult beast_update_slot_mask(SubMenu *sprite, ObjectHeader *object) {
    u32 record_offset = (sprite->TileIndexHigh + sprite->TileIndexLow) << 2;
    u32 object_index = word_201DA80[record_offset / sizeof(*word_201DA80)] - BEAST_PATTERN_ID_BASE;

    BeastSlotPattern *pattern =
        (BeastSlotPattern *)run_object_ai_action(object_index, sprite->PaletteStep, unk_2009F00);

    u32 mask = ALL_SLOTS_MASK;
    u32 slot_bit = FIRST_SLOT_BIT;

    for (s32 row = 0; row < PATTERN_ROWS; row++) {
        for (s32 column = 0; column < PATTERN_COLUMNS; column++) {
            if (pattern->Slots[row][column] != 0) {
                mask &= ~slot_bit;
            }
            slot_bit >>= 1;
        }
    }

    store_script_param(object, mask);

    BeastSlotMaskResult result = {0};
    return result;
}

/* battleObject_updateBeastSpSlotMask_8118604(r6 = sprite, r5 = object, lr) */
Next battleObject_updateBeastSpSlotMask_8118604(void) {
    u32 object = R5;
    beast_update_slot_mask(G(SubMenu, R6), G(ObjectHeader, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpBuildSpriteMaskFromFlagTable ── */
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    PART_ID_BASE = 0x90, /* subtracted from the part ids of the list */
    SHAPE_SIDE = 7,      /* cells of a part shape's side; the outer columns are not used */
    SHAPE_LAST_COLUMN = 5
};

enum { PART_LIST_ENTRY_HALFWORDS = 2 }; /* size of an entry of word_201DA80 */

#define BEAST_MASK_FIRST_BIT 0x80000000u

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
void build_battle_beast_mask(SubMenu *sprite, ObjectHeader *object) {
    u32 entry = sprite->TileIndexHigh + sprite->TileIndexLow;
    u32 part = word_201DA80[entry * PART_LIST_ENTRY_HALFWORDS] - PART_ID_BASE;
    const u8 *shape = run_object_ai_action(part, sprite->PaletteStep, unk_2009F00);
    store_script_param(object, uncovered_cells_mask(shape, BEAST_MASK_FIRST_BIT));
}

/* battle_beastSpBuildSpriteMaskFromFlagTable(r5 = object, r6 = menu) */
Next battle_beastSpBuildSpriteMaskFromFlagTable(void) {
    build_battle_beast_mask(G(SubMenu, R6), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutScrollStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_sub_record_address(u32 object_address, const ObjectHeader *object);
/* generated wrapper: battle_getSubRecordByNibbleSelector_81187DC calls its typed function object_sub_record_address directly (C values, no guest registers) */
static inline Rec_beast_out_scroll_step_effect *call_sub_81187DC(ObjectHeader *r5) {
    return G(Rec_beast_out_scroll_step_effect, object_sub_record_address((u32)(uintptr_t)r5, r5));
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

enum {
    SCROLL_UNITS_PER_PIECE = 20 /* scroll distance covered by one step of a piece coordinate */
};

/* Step both scroll axes of the beast-out effect toward their targets.
 * Returns how many axes reached their target this step (0..2). */
u32 beast_out_scroll_step(ObjectHeader *effect_index, SubMenu *obj) {
    Rec_beast_out_scroll_step_effect *effect = call_sub_81187DC(effect_index);
    u32 arrived = 0;

    /* Pair of per-axis offsets, selected by the object's FrameCounter byte. */
    const Rec_byte_811873C *offsets = &byte_811873C[obj->FrameCounter];

    /* X axis: target from the piece column and the X offset. */
    u32 target_x = obj->PieceXOrCount * SCROLL_UNITS_PER_PIECE + offsets->unk_00 - 1;
    u32 pos_x = call_calc_stepHalfwayToTarget_8118320(target_x, effect->unk_0C);
    effect->unk_0C = pos_x;
    if (pos_x == target_x) {
        arrived++;
    }

    /* Y axis: same formula with the piece row and the Y offset. */
    u32 target_y = obj->PieceY * SCROLL_UNITS_PER_PIECE + offsets->unk_01 - 1;
    u32 pos_y = call_calc_stepHalfwayToTarget_8118320(target_y, effect->unk_0E);
    effect->unk_0E = pos_y;
    if (pos_y == target_y) {
        arrived++;
    }

    return arrived;
}

/* battle_beastOutScrollStep: advance the scroll one step; callers branch on the
 * number of arrived axes compared with 2. */
Next battle_beastOutScrollStep(void) {
    u32 arrived = beast_out_scroll_step(G(ObjectHeader, R5), G(SubMenu, R6));
    SET_FLAGS_CMP(arrived, 2);
    RETURN_TO_CALLER();
}

/* ── sprite_computeTileOffsets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_sub_record_address(u32 object_address, const ObjectHeader *object);
/* generated wrapper: battle_getSubRecordByNibbleSelector_81187DC calls its typed function object_sub_record_address directly (C values, no guest registers) */
static inline Rec_beast_out_scroll_step_effect *
call_battle_getSubRecordByNibbleSelector_81187DC_sprite_computeTileOffsets(ObjectHeader *r5) {
    return G(Rec_beast_out_scroll_step_effect, object_sub_record_address((u32)(uintptr_t)r5, r5));
}

/* Convert tile coordinates to pixel offsets using the sprite's alignment. */
void compute_sprite_tile_offsets(ObjectHeader *battleObject, SubMenu *sprite) {
    const u32 tileSize = 20;
    Rec_beast_out_scroll_step_effect *record =
        call_battle_getSubRecordByNibbleSelector_81187DC_sprite_computeTileOffsets(battleObject);
    const Rec_byte_811873C *offsets = &byte_811873C[sprite->FrameCounter];

    u32 x = sprite->PieceXOrCount * tileSize + offsets->unk_00;
    record->unk_0C = x;

    u32 y = sprite->PieceY * tileSize + offsets->unk_01;
    record->unk_0E = y;
}

Next sprite_computeTileOffsets(void) {
    compute_sprite_tile_offsets(G(ObjectHeader, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battle_easeSubRecordFieldsStep_8118744 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_sub_record_address(u32 object_address, const ObjectHeader *object);
/* generated wrapper: battle_getSubRecordByNibbleSelector_81187DC calls its typed function object_sub_record_address directly (C values, no guest registers) */
static inline Rec_beast_out_scroll_step_effect *call_battle_getSubRecordByNibbleSelector_81187DC(ObjectHeader *r5) {
    return G(Rec_beast_out_scroll_step_effect, object_sub_record_address((u32)(uintptr_t)r5, r5));
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_battle_easeSubRecordFieldsStep_8118744(u32 current,
                                                                                               u32 target) {
    return step_halfway_to_target(current, target);
}

enum {
    FIRST_FIELD_TARGET = 0xB6,         /* fixed target of the field at +0x0C */
    SECOND_FIELD_BASE_TARGET = 0x1B,   /* target of the field at +0x0E with the cursor at 0 */
    SECOND_FIELD_CURSOR_SPACING = 0x12 /* added to that target per cursor step */
};

/* Ease two 16-bit fields of a sub-record one step toward their targets.
 * Field A (+0x0C) eases toward a fixed target.
 * Field B (+0x0E) eases toward a target that follows the submenu cursor.
 * Returns how many of the two fields reached their target (0..2). */
u32 ease_sub_record_fields(ObjectHeader *nibble_selector, SubMenu *source) {
    Rec_beast_out_scroll_step_effect *sub = call_battle_getSubRecordByNibbleSelector_81187DC(nibble_selector);
    u32 reached = 0;

    /* Field A: step toward the fixed target. */
    u32 target_a = FIRST_FIELD_TARGET;
    u32 stepped_a = call_calc_stepHalfwayToTarget_8118320_battle_easeSubRecordFieldsStep_8118744(target_a, sub->unk_0C);
    sub->unk_0C = stepped_a;
    if (stepped_a == target_a) {
        reached++;
    }

    /* Field B: the cursor is read after field A's step. */
    u32 target_b = source->CursorA * SECOND_FIELD_CURSOR_SPACING + SECOND_FIELD_BASE_TARGET;
    u32 stepped_b = call_calc_stepHalfwayToTarget_8118320_battle_easeSubRecordFieldsStep_8118744(target_b, sub->unk_0E);
    sub->unk_0E = stepped_b;
    if (stepped_b == target_b) {
        reached++;
    }

    return reached;
}

Next battle_easeSubRecordFieldsStep_8118744(void) {
    ease_sub_record_fields(G(ObjectHeader, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformAdvanceTimers ── */
/* The values the two Beast Out transformation timers advance to. */
enum { BEAST_OUT_FIRST_TIMER_END = 0xB6, BEAST_OUT_SECOND_TIMER_END = 0x2F };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_sub_record_address(u32 object_address, const ObjectHeader *object);
/* generated wrapper: battle_getSubRecordByNibbleSelector_81187DC calls its typed function object_sub_record_address directly (C values, no guest registers) */
static inline Rec_beast_out_scroll_step_effect *
call_battle_getSubRecordByNibbleSelector_81187DC_battle_beastOutTransformAdvanceTimers(ObjectHeader *r5) {
    return G(Rec_beast_out_scroll_step_effect, object_sub_record_address((u32)(uintptr_t)r5, r5));
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_battle_beastOutTransformAdvanceTimers(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

/* Advance both Beast Out transformation timers and count those that have reached their end values. */
u32 advance_beast_out_timers(ObjectHeader *battleObject) {
    Rec_beast_out_scroll_step_effect *record =
        call_battle_getSubRecordByNibbleSelector_81187DC_battle_beastOutTransformAdvanceTimers(battleObject);
    u32 completed = 0;
    u32 timer;

    timer = call_calc_stepHalfwayToTarget_8118320_battle_beastOutTransformAdvanceTimers(BEAST_OUT_FIRST_TIMER_END,
                                                                                        record->unk_0C);
    record->unk_0C = timer;
    if (timer == BEAST_OUT_FIRST_TIMER_END) {
        completed++;
    }

    timer = call_calc_stepHalfwayToTarget_8118320_battle_beastOutTransformAdvanceTimers(BEAST_OUT_SECOND_TIMER_END,
                                                                                        record->unk_0E);
    record->unk_0E = timer;
    if (timer == BEAST_OUT_SECOND_TIMER_END) {
        completed++;
    }

    return completed;
}

Next battle_beastOutTransformAdvanceTimers(void) {
    u32 completed = advance_beast_out_timers(G(ObjectHeader, R5));
    SET_FLAGS_CMP(completed, 2);
    RETURN_TO_CALLER();
}

/* ── battle_getSubRecordByNibbleSelector_81187DC ── */
enum {
    SPRITE_OFFSET_MASK = 0xF0, /* high nibble of the header byte: the slot number times the slot size */
};

/* Return the address of the object's 16-byte sub-record chosen by the high nibble
 * of its header's sprite offset byte. */
u32 object_sub_record_address(u32 object_address, const ObjectHeader *object) {
    u32 sub_record_offset = object->SpriteOffset & SPRITE_OFFSET_MASK;
    return object_address + sub_record_offset;
}

/* battle_getSubRecordByNibbleSelector_81187DC(r5 = object) -> r0 (address of the selected sub-record) */
Next battle_getSubRecordByNibbleSelector_81187DC(void) {
    R0 = object_sub_record_address(R5, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByIndex_81187E8 ── */
/* submenu_dispatchByIndex_81187E8: runs the BeastSP sprite handler selected by the byte at
 * offset 8 of the object. The index is a byte offset into a three-entry table (0, 4, 8).
 * Whatever the chosen handler leaves behind is what the caller gets. */

enum { HANDLER_INIT_SPRITE = 0, HANDLER_UPDATE_SPRITE = 4, HANDLER_CLEAR_SPRITE_SCALE = 8 };

call_battleObject_dispatchSpriteUpdate_8118874_result init_beastrn_sprite(S2008450 *sprite, SubMenu *battle_data);
void dispatch_sprite_update_battleObject_dispatchSpriteUpdate_8118874(S2008450 *object, SubMenu *owner);
void submenu_clear_sprite_scale(S2008450 *sprite);

/* Reads the dispatch index from the object and calls the matching handler. */
static void dispatch_by_object_index(S2008450 *object) {
    switch (object->CurState) {
    case HANDLER_INIT_SPRITE:
        init_beastrn_sprite(object, &sSubmenu);
        break;
    case HANDLER_UPDATE_SPRITE:
        dispatch_sprite_update_battleObject_dispatchSpriteUpdate_8118874(object, &sSubmenu);
        break;
    case HANDLER_CLEAR_SPRITE_SCALE:
        submenu_clear_sprite_scale(object);
        break;
    default:
        /* an index past the table is out of domain */
        break;
    }
}

/* Thin adapter. The handlers clobber LR, so the caller's return address is saved and restored
 * before returning. */
Next submenu_dispatchByIndex_81187E8(void) {
    u32 return_address = LR;
    R6 = A_sSubmenu;
    dispatch_by_object_index(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSP_811880C ── */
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
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
void dispatch_sprite_update_battleObject_dispatchSpriteUpdate_8118874(S2008450 *object, SubMenu *owner);

enum {
    BEAST_SPRITE_ID = 0x15,    /* GUI sprite table entry */
    BEAST_SPRITE_BYTE3 = 0x80, /* value for the sprite's byte +3 */
    BEAST_SPRITE_START_ANIMATION = 0,
    BEAST_SPRITE_PRIORITY = 3,          /* OAM priority */
    BEAST_SPRITE_SLOT_HALFWORD = 0x1D8, /* halfword stored in the sprite's slot */
    BEAST_SPRITE_SUB_RECORD_VALUE = 3,  /* byte +0xA of the sprite's sub-record */
    BEAST_SPRITE_PALETTE_BANK = 7,
    BEAST_SPRITE_PALETTE = 0,
    NO_ANIMATION_LOADED = 0xFF, /* matches no animation index */
    BEAST_SPRITE_X = 0x88,
    BEAST_SPRITE_TOP_Y = 0x1B, /* Y of the sprite on the first menu row */
    BEAST_SPRITE_ROW_HEIGHT = 0x14
};

/* Initialize a "Beast Link" battle sprite: tag the record, set up graphics/palette/coords,
 * then dispatch the per-slot update routine which finalises the OAM entries. */
call_battleObject_dispatchSpriteUpdate_8118874_result init_beastrn_sprite(S2008450 *sprite, SubMenu *battle_data) {
    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(BEAST_SPRITE_ID, A_unk_20218F0, (uintptr_t)sprite, BEAST_SPRITE_BYTE3);

    sprite->Animation = BEAST_SPRITE_START_ANIMATION;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, BEAST_SPRITE_START_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    set_sprite_no_shadow((ObjectHeader *)sprite);

    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SPRITE_PRIORITY, (ObjectHeader *)sprite);
    slot_store_halfword_and_clear_field(BEAST_SPRITE_SLOT_HALFWORD, sprite);

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)sprite, BEAST_SPRITE_SUB_RECORD_VALUE);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(BEAST_SPRITE_PALETTE_BANK, (ObjectHeader *)sprite,
                                                                     (uintptr_t)sprite);
    set_sprite_palette(BEAST_SPRITE_PALETTE, (ObjectHeader *)sprite);

    sprite->CurState = CUR_STATE_UPDATE;
    sprite->AnimationLoaded = NO_ANIMATION_LOADED;

    u16 row = battle_data->CursorA;
    set_sprite_coordinates(BEAST_SPRITE_X, BEAST_SPRITE_TOP_Y + row * BEAST_SPRITE_ROW_HEIGHT, (BattleObject *)sprite);

    sprite->Animation = BEAST_SPRITE_START_ANIMATION;

    dispatch_sprite_update_battleObject_dispatchSpriteUpdate_8118874(sprite, battle_data);

    /* The callers do not read the result. */
    call_battleObject_dispatchSpriteUpdate_8118874_result no_result = {0};
    return no_result;
}

/* battleObject_initBeastSP_811880C(r5 = sprite, r6 = battle_data) -> r2 r3 r5 r10 r11 */
Next battleObject_initBeastSP_811880C(void) {
    u32 sprite = R5;
    init_beastrn_sprite(G(S2008450, R5), G(SubMenu, R6));
    R5 = sprite;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSpriteUpdate_8118874 ── */
u32 force_anim_index2(S2008450 *object, SubMenu *menu);
void place_row_sprite_state23_anim3(S2008450 *sprite, const SubMenu *menu);
void refresh_anim_state_from_flags(S2008450 *object, SubMenu *record);
void setup_actor_variant(ObjectHeader *actor, SubMenu *menu);
void update_state_23(S2008450 *npc, SubMenu *partner);
void start_linked_record_ease(S2008450 *record, SubMenu *menu);
u32 update_object_anim_by_flag(S2008450 *object, SubMenu *linked_record);
void start_linked_record_ease_sub_81189D4(S2008450 *record, SubMenu *context);
void start_object_animation_2(S2008450 *obj, SubMenu *data);
u32 select_beast_sp_state_and_ease(S2008450 *object, SubMenu *slot);
void place_row_sprite_state1_anim3(S2008450 *sprite, SubMenu *row);
u32 sprite_apply_anim_request(S2008450 *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* What a row sprite does in each step of its submenu: byte offsets into off_8118890 (object_forceAnimIndex2,
 * submenu_placeRowSpriteState23Anim3_81188EC, object_refreshAnimStateFromFlags, object_setupActorVariant,
 * npc_updateState23, battleObject_beastSpStartLinkedRecordEase_81189C0, objectUpdateAnimByFlag,
 * battleObject_beastSpEaseToSlot_81189D4, battleObject_setState23AndAnim2_81189E0, object_refreshAnimStateFromFlags,
 * battleObject_beastSpSelectStateAndEase_8118A2C, submenu_placeRowSpriteState1Anim3_8118A58, sprite_applyAnimRequest,
 * submenu_placeRowSpriteState23Anim3_81188EC, battleObject_beastSpEaseToSlot_81189D4) */
enum {
    ROW_STEP_FORCE_ANIMATION = 0,
    ROW_STEP_PLACE = 4,
    ROW_STEP_REFRESH = 8,
    ROW_STEP_SET_UP_ACTOR = 12,
    ROW_STEP_UPDATE_STATE = 16,
    ROW_STEP_START_EASE = 20,
    ROW_STEP_UPDATE_BY_FLAG = 24,
    ROW_STEP_EASE_TO_SLOT = 28,
    ROW_STEP_START_ANIMATION = 32,
    ROW_STEP_REFRESH_AGAIN = 36,
    ROW_STEP_SELECT_AND_EASE = 40,
    ROW_STEP_PLACE_IN_FRONT = 44,
    ROW_STEP_APPLY_REQUEST = 48,
    ROW_STEP_PLACE_AGAIN = 52,
    ROW_STEP_EASE_TO_SLOT_AGAIN = 56
};

/* One frame of a row sprite: keep its last animation, run what belongs to the submenu's step and update the sprite. */
void dispatch_sprite_update_battleObject_dispatchSpriteUpdate_8118874(S2008450 *row, SubMenu *menu) {
    row->AnimationLoaded = row->Animation;
    switch (menu->JumpOffset02) {
    case ROW_STEP_FORCE_ANIMATION:
        force_anim_index2(row, menu);
        break;
    case ROW_STEP_PLACE:
    case ROW_STEP_PLACE_AGAIN:
        place_row_sprite_state23_anim3(row, menu);
        break;
    case ROW_STEP_REFRESH:
    case ROW_STEP_REFRESH_AGAIN:
        refresh_anim_state_from_flags(row, menu);
        break;
    case ROW_STEP_SET_UP_ACTOR:
        setup_actor_variant((ObjectHeader *)row, menu);
        break;
    case ROW_STEP_UPDATE_STATE:
        update_state_23(row, menu);
        break;
    case ROW_STEP_START_EASE:
        start_linked_record_ease(row, menu);
        break;
    case ROW_STEP_UPDATE_BY_FLAG:
        update_object_anim_by_flag(row, menu);
        break;
    case ROW_STEP_EASE_TO_SLOT:
    case ROW_STEP_EASE_TO_SLOT_AGAIN:
        start_linked_record_ease_sub_81189D4(row, menu);
        break;
    case ROW_STEP_START_ANIMATION:
        start_object_animation_2(row, menu);
        break;
    case ROW_STEP_SELECT_AND_EASE:
        select_beast_sp_state_and_ease(row, menu);
        break;
    case ROW_STEP_PLACE_IN_FRONT:
        place_row_sprite_state1_anim3(row, menu);
        break;
    case ROW_STEP_APPLY_REQUEST:
        sprite_apply_anim_request(row);
        break;
    default: /* no such step in the table */
        break;
    }
    sprite_update_frame((ObjectHeader *)row);
}

Next battleObject_dispatchSpriteUpdate_8118874(void) {
    dispatch_sprite_update_battleObject_dispatchSpriteUpdate_8118874(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── object_forceAnimIndex2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
/* generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 calls its typed function ease_linked_record_to_slot directly (C values, no guest registers) */
static inline S2008450 *call_submenu_easeLinkedRecordToSlot_8118AB0_object_forceAnimIndex2(S2008450 *cursor,
                                                                                           SubMenu *obj) {
    ease_linked_record_to_slot(cursor, obj);
    return cursor;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_forceAnimIndex2(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_object_forceAnimIndex2(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

enum {
    FORCED_ANIMATION = 2 /* animation index this function switches the object to */
};

/* Force the forced animation on an object: mark it active, ease the linked
 * record toward its menu slot, request the animation, and reload the sprite
 * animation only when a different one is currently loaded.
 * Returns the address of the object. */
u32 force_anim_index2(S2008450 *object, SubMenu *menu) {
    object->Flags = OBJECT_FLAG_ACTIVE;

    object = call_submenu_easeLinkedRecordToSlot_8118AB0_object_forceAnimIndex2(object, menu);

    object->Animation = FORCED_ANIMATION;

    /* Already loaded: nothing more to do. */
    if (object->AnimationLoaded == FORCED_ANIMATION) {
        return (uintptr_t)object;
    }

    call_sprite_setAnimation_object_forceAnimIndex2(FORCED_ANIMATION, (ObjectHeader *)object);
    return call_sprite_loadAnimationData_object_forceAnimIndex2((ObjectHeader *)object);
}

/* object_forceAnimIndex2: r5 = object, r6 -> r5 */
Next object_forceAnimIndex2(void) {
    R5 = force_anim_index2(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── submenu_placeRowSpriteState23Anim3_81188EC ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_submenu_placeRowSpriteState23Anim3_81188EC(u32 x, u32 y,
                                                                                         BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_submenu_placeRowSpriteState23Anim3_81188EC(u32 animationIndex,
                                                                                       ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_submenu_placeRowSpriteState23Anim3_81188EC(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

enum {
    ROW_SPRITE_X_submenu_placeRowSpriteState23Anim3_81188EC = 0x88,
    ROW_SPRITE_Y_BASE_submenu_placeRowSpriteState23Anim3_81188EC = 0x1B,
    ROW_SPRITE_Y_STRIDE = 0x12,
    ROW_SPRITE_ANIM = 3,
    ROW_SPRITE_ANIM_SETUP = 4
};

/* Position the submenu sprite on the cursor's row and reload animation 3 if needed. */
void place_row_sprite_state23_anim3(S2008450 *sprite, const SubMenu *menu) {
    sprite->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    sprite->Animation = ROW_SPRITE_ANIM_SETUP;

    u32 y = ROW_SPRITE_Y_BASE_submenu_placeRowSpriteState23Anim3_81188EC + menu->CursorA * ROW_SPRITE_Y_STRIDE;

    call_sprite_setCoordinates_submenu_placeRowSpriteState23Anim3_81188EC(
        ROW_SPRITE_X_submenu_placeRowSpriteState23Anim3_81188EC, y, (BattleObject *)sprite);

    sprite->Animation = ROW_SPRITE_ANIM;
    if (sprite->AnimationLoaded != ROW_SPRITE_ANIM) {
        call_sprite_setAnimation_submenu_placeRowSpriteState23Anim3_81188EC(ROW_SPRITE_ANIM, (ObjectHeader *)sprite);
        call_sprite_loadAnimationData_submenu_placeRowSpriteState23Anim3_81188EC((ObjectHeader *)sprite);
    }
}

Next submenu_placeRowSpriteState23Anim3_81188EC(void) {
    place_row_sprite_state23_anim3(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── object_refreshAnimStateFromFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_object_refreshAnimStateFromFlags(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline bool call_battle_checkItemFlagFor_813B9B4(u32 flag_index, u32 slot) {
    u8 result = read_item_flag_byte(flag_index, slot);
    return result == 0;
}

u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
/* generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 calls its typed function ease_linked_record_to_slot directly (C values, no guest registers) */
static inline bool call_submenu_easeLinkedRecordToSlot_8118AB0_object_refreshAnimStateFromFlags(S2008450 *cursor,
                                                                                                SubMenu *obj) {
    u32 result = ease_linked_record_to_slot(cursor, obj);
    return (u32)result == (u32)2;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_refreshAnimStateFromFlags(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_object_refreshAnimStateFromFlags(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

enum {
    CHATBOX_STATE_FLAG_MASK = 0x80,         /* chatbox/cutscene event flag tested here */
    OBJECT_FLAGS_CHATBOX_FLAG_CLEAR = 0x23, /* object flags while that event flag is clear */
    ANIMATION_TEXT_PARAM_OVERRIDE = 2       /* animation used when the record's TextParam is set */
};

void refresh_anim_state_from_flags(S2008450 *object, SubMenu *record) {
    u8 objectFlags = call_chatbox_mask_eFlags2009F38_object_refreshAnimStateFromFlags(CHATBOX_STATE_FLAG_MASK)
                         ? OBJECT_FLAGS_CHATBOX_FLAG_CLEAR
                         : 1;
    object->Flags = objectFlags;

    /* The record's override takes priority over the item flag. */
    u8 animation;
    if (record->TextParam != 0) {
        animation = ANIMATION_TEXT_PARAM_OVERRIDE;
    } else {
        u16 item = record->PieceXOrCount;
        u16 flag = record->PieceY;
        animation = call_battle_checkItemFlagFor_813B9B4(item, flag) ? 0 : 1;
    }
    object->Animation = animation;

    bool moving = !call_submenu_easeLinkedRecordToSlot_8118AB0_object_refreshAnimStateFromFlags(object, record);
    record->YesNoCursor = moving;

    /* Reload the sprite only when its requested animation changes. */
    animation = object->Animation;
    if (animation != object->AnimationLoaded) {
        call_sprite_setAnimation_object_refreshAnimStateFromFlags(animation, (ObjectHeader *)object);
        call_sprite_loadAnimationData_object_refreshAnimStateFromFlags((ObjectHeader *)object);
    }
}

Next object_refreshAnimStateFromFlags(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    u32 record = R6;
    refresh_anim_state_from_flags(G(S2008450, object), G(SubMenu, record));
    R4 = savedR4;
    R5 = object;
    R6 = record;
    RETURN_TO_CALLER();
}

/* ── object_setupActorVariant ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 move_linked_record_to_row(S2008450 *table, SubMenu *menu);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

enum {
    CURSOR_VISIBLE_CHATBOX_FLAG = 0x80, /* while this is clear the cursor is shown */
    CURSOR_FLAGS_SHOWN_object_setupActorVariant = 0x23,
    CURSOR_FLAGS_HIDDEN_object_setupActorVariant = 1,
    CURSOR_ANIMATION_object_setupActorVariant = 3,
    AXES_OF_CURSOR = 2
};

/* The two animation bytes of the cursor object; layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 pad_01[11];
    u8 Animation;
    u8 LoadedAnimation;
} CursorObject;

/* The menu that the cursor belongs to; layout as this function uses it. */
typedef struct {
    u8 pad_00[13];
    u8 CursorMoves;
} CursorMenu;

/* Show or hide the cursor object, move the record linked to it toward the menu's row, and
 * note in the menu whether it still moves. Load the cursor's animation if it is not loaded. */
void setup_actor_variant(ObjectHeader *actor, SubMenu *menu) {
    CursorObject *cursor = (CursorObject *)actor;
    bool shown = chatbox_mask_eFlags(CURSOR_VISIBLE_CHATBOX_FLAG) == 0;

    cursor->Flags = shown ? CURSOR_FLAGS_SHOWN_object_setupActorVariant : CURSOR_FLAGS_HIDDEN_object_setupActorVariant;
    cursor->Animation = CURSOR_ANIMATION_object_setupActorVariant;

    ((CursorMenu *)menu)->CursorMoves = move_linked_record_to_row((S2008450 *)actor, menu) != AXES_OF_CURSOR;

    if (cursor->Animation != cursor->LoadedAnimation) {
        set_sprite_animation_sprite_setAnimation(actor, cursor->Animation);
        load_sprite_animation_data_sprite_loadAnimationData(actor);
    }
}

Next object_setupActorVariant(void) {
    setup_actor_variant(G(ObjectHeader, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── npc_updateState23 ── */
u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

/* npc_updateState23 (0x08118998): put the object in its ease-to-slot state and
 * run one ease step. Once the step reports arrival, set the partner's trigger
 * byte. Then request this state's animation and, if it differs from the one
 * loaded, set and load it. */

enum {
    STATE_EASE_TO_SLOT = 0x23,
    EASE_ARRIVED = 2, /* ease step result: both coordinates on target */
    PARTNER_TRIGGER_SET = 1,
    EASE_STATE_ANIMATION = 4
};

void update_state_23(S2008450 *npc, SubMenu *partner) {
    npc->Flags = STATE_EASE_TO_SLOT;

    if (ease_linked_record_to_slot(npc, partner) == EASE_ARRIVED) {
        partner->YesNoCursor = PARTNER_TRIGGER_SET;
    }

    npc->Animation = EASE_STATE_ANIMATION;
    {
        u8 requested = npc->Animation;
        u8 loaded = npc->AnimationLoaded;
        if (requested != loaded) {
            set_sprite_animation_sprite_setAnimation((ObjectHeader *)npc, requested);
            load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)npc);
        }
    }
}

Next npc_updateState23(void) {
    update_state_23(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpStartLinkedRecordEase_81189C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
/* generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 calls its typed function ease_linked_record_to_slot directly (C values, no guest registers) */
static inline bool call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189C0(S2008450 *cursor, SubMenu *obj) {
    u32 result = ease_linked_record_to_slot(cursor, obj);
    return (u32)result == (u32)2;
}

/* Mark the record at `record` as active, ease its linked record toward its
 * slot, and note in byte 0xD of `menu` whether the easing returned non-zero
 * (Z clear). */
void start_linked_record_ease(S2008450 *record, SubMenu *menu) {
    record->Flags = 1;

    bool ease_zero = call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189C0(record, menu);

    menu->YesNoCursor = ease_zero ? 0 : 1;
}

/* battleObject_beastSpStartLinkedRecordEase_81189C0(r5 = record, r6 = menu state); r5 is left as it was */
Next battleObject_beastSpStartLinkedRecordEase_81189C0(void) {
    start_linked_record_ease(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpEaseToSlot_81189D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
/* generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 calls its typed function ease_linked_record_to_slot directly (C values, no guest registers) */
static inline void call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189D4(S2008450 *cursor, SubMenu *obj) {
    ease_linked_record_to_slot(cursor, obj);
}

/* Value written to the record's first byte before easing it toward its slot. */
#define EASE_RECORD_FIRST_BYTE 0x23

/* Set the record's leading byte, then run one easing step of the linked record toward its slot.
 * r6 is passed straight through to the easing routine. */
void start_linked_record_ease_sub_81189D4(S2008450 *record, SubMenu *context) {
    record->Flags = EASE_RECORD_FIRST_BYTE;
    call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189D4(record, context);
}

/* battleObject_beastSpEaseToSlot_81189D4(r5 = record, r6 = context); r5 is left unchanged */
Next battleObject_beastSpEaseToSlot_81189D4(void) {
    start_linked_record_ease_sub_81189D4(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_setState23AndAnim2_81189E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_81189E0(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_81189E0(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

enum {
    OBJECT_STARTED_ANIMATION = 2 /* animation the object switches to when started */
};

/* Set the object's flags, mark its data as started and switch it to the started
 * animation, restarting the sprite animation only if it is not already loaded. */
void start_object_animation_2(S2008450 *obj, SubMenu *data) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    data->YesNoCursor = 1;
    obj->Animation = OBJECT_STARTED_ANIMATION;

    u8 anim = obj->Animation;
    if (anim != obj->AnimationLoaded) {
        call_sprite_setAnimation_sub_81189E0(anim, (ObjectHeader *)obj);
        call_sprite_loadAnimationData_sub_81189E0((ObjectHeader *)obj);
    }
}

/* battleObject_setState23AndAnim2_81189E0(r5 = object, r6 = its data block) */
Next battleObject_setState23AndAnim2_81189E0(void) {
    start_object_animation_2(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── objectUpdateAnimByFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_objectUpdateAnimByFlag(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
/* generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 calls its typed function ease_linked_record_to_slot directly (C values, no guest registers) */
static inline S2008450 *call_submenu_easeLinkedRecordToSlot_8118AB0_objectUpdateAnimByFlag(S2008450 *cursor,
                                                                                           SubMenu *obj) {
    ease_linked_record_to_slot(cursor, obj);
    return cursor;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_objectUpdateAnimByFlag(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_objectUpdateAnimByFlag(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

enum {
    CHATBOX_FLAG_HIDE_CURSOR = 0x80, /* chatbox event flag under which the cursor object is only kept active */
    CURSOR_FLAGS_SHOWN = 0x23,       /* object header flags while that event flag is clear */
    CURSOR_FLAGS_HIDDEN = 1,         /* object header flags while that event flag is set */
    CURSOR_ANIMATION = 2             /* animation requested for the cursor */
};

/* Set up the cursor object for this frame and ease it toward its menu slot. */
u32 update_object_anim_by_flag(S2008450 *object, SubMenu *linked_record) {
    u8 flags = call_chatbox_mask_eFlags2009F38_objectUpdateAnimByFlag(CHATBOX_FLAG_HIDE_CURSOR) ? CURSOR_FLAGS_SHOWN
                                                                                                : CURSOR_FLAGS_HIDDEN;
    object->Flags = flags;
    object->Animation = CURSOR_ANIMATION;

    S2008450 *sprite = call_submenu_easeLinkedRecordToSlot_8118AB0_objectUpdateAnimByFlag(object, linked_record);

    /* Reload animation data only when the requested animation changes. */
    u8 animation = sprite->Animation;
    if (animation != sprite->AnimationLoaded) {
        call_sprite_setAnimation_objectUpdateAnimByFlag(animation, ((ObjectHeader *)sprite));
        call_sprite_loadAnimationData_objectUpdateAnimByFlag(((ObjectHeader *)sprite));
    }

    return (uintptr_t)object;
}

Next objectUpdateAnimByFlag(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_object_anim_by_flag(G(S2008450, R5), G(SubMenu, R6));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpSelectStateAndEase_8118A2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battleObject_beastSpSelectStateAndEase_8118A2C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj);
/* generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 calls its typed function ease_linked_record_to_slot directly (C values, no guest registers) */
static inline S2008450 *call_submenu_easeLinkedRecordToSlot_8118AB0_battleObject_beastSpSelectStateAndEase_8118A2C(
    S2008450 *cursor, SubMenu *obj) {
    ease_linked_record_to_slot(cursor, obj);
    return cursor;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSpSelectStateAndEase_8118A2C(u32 animationIndex,
                                                                                           ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_beastSpSelectStateAndEase_8118A2C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

enum {
    BEAST_SP_SELECT_CHATBOX_FLAG = 0x80, /* chatbox event flag that picks the object's flags */
    FLAGS_WHILE_CHATBOX_FLAG_SET = 1,
    FLAGS_WHILE_CHATBOX_FLAG_CLEAR = 0x23
};

/* Set the object's flags from the chatbox flag, restart its animation index and ease
 * the linked record toward its menu slot. Returns the object. */
u32 select_beast_sp_state_and_ease(S2008450 *object, SubMenu *slot) {
    u8 flags =
        call_chatbox_mask_eFlags2009F38_battleObject_beastSpSelectStateAndEase_8118A2C(BEAST_SP_SELECT_CHATBOX_FLAG)
            ? FLAGS_WHILE_CHATBOX_FLAG_CLEAR
            : FLAGS_WHILE_CHATBOX_FLAG_SET;
    object->Flags = flags;
    object->Animation = 0;

    S2008450 *sprite =
        call_submenu_easeLinkedRecordToSlot_8118AB0_battleObject_beastSpSelectStateAndEase_8118A2C(object, slot);

    /* Reload the sprite only if its requested animation changed. */
    u8 animation = sprite->Animation;
    if (animation != sprite->AnimationLoaded) {
        call_sprite_setAnimation_battleObject_beastSpSelectStateAndEase_8118A2C(animation, ((ObjectHeader *)sprite));
        call_sprite_loadAnimationData_battleObject_beastSpSelectStateAndEase_8118A2C(((ObjectHeader *)sprite));
    }

    return (uintptr_t)object;
}

Next battleObject_beastSpSelectStateAndEase_8118A2C(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R5 = select_beast_sp_state_and_ease(G(S2008450, R5), G(SubMenu, R6));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── submenu_placeRowSpriteState1Anim3_8118A58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_submenu_placeRowSpriteState1Anim3_8118A58(u32 x, u32 y, u32 sprite) {
    set_sprite_coordinates(x, y, G(BattleObject, sprite));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_submenu_placeRowSpriteState1Anim3_8118A58(u32 animationIndex,
                                                                                      ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_submenu_placeRowSpriteState1Anim3_8118A58(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

#define ROW_SPRITE_X          0x88
#define ROW_SPRITE_Y_BASE     0x1B
#define ROW_SPRITE_Y_STEP     0x12 /* pixels between list rows */
#define ROW_STATE_PLACED      4
#define ROW_STATE_ANIM3       3
#define ROW_ANIM_STATE1_ANIM3 3

/* Place a row sprite at its list position and start its animation,
 * reloading the animation only when it is not already the one wanted. */
void place_row_sprite_state1_anim3(S2008450 *sprite, SubMenu *row) {
    u16 rowIndex = row->CursorA;
    u32 y = ROW_SPRITE_Y_BASE + rowIndex * ROW_SPRITE_Y_STEP;

    sprite->Flags = 1;
    sprite->Animation = ROW_STATE_PLACED;

    call_sprite_setCoordinates_submenu_placeRowSpriteState1Anim3_8118A58(ROW_SPRITE_X, y, (uintptr_t)sprite);

    sprite->Animation = ROW_STATE_ANIM3;

    u8 currentAnim = sprite->AnimationLoaded;
    if (currentAnim != ROW_ANIM_STATE1_ANIM3) {
        call_sprite_setAnimation_submenu_placeRowSpriteState1Anim3_8118A58(ROW_ANIM_STATE1_ANIM3,
                                                                           (ObjectHeader *)sprite);
        call_sprite_loadAnimationData_submenu_placeRowSpriteState1Anim3_8118A58((ObjectHeader *)sprite);
    }
}

/* submenu_placeRowSpriteState1Anim3_8118A58 (r5 = sprite, r6 = row record) */
Next submenu_placeRowSpriteState1Anim3_8118A58(void) {
    place_row_sprite_state1_anim3(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── sprite_applyAnimRequest ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_applyAnimRequest(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sprite_applyAnimRequest(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline void call_sprite_update_sprite_applyAnimRequest(ObjectHeader *header) {
    sprite_update_frame(header);
}

/* sprite_applyAnimRequest: 08118A88-08118AA8 THUMB, bn6f asm32.s:22732
 *
 * Marks the sprite active and resets its animation to 0. If the loaded
 * animation differs from that, selects the animation and loads its data.
 * Then always updates the sprite.
 * Returns the sprite's address unchanged. */
u32 sprite_apply_anim_request(S2008450 *sprite) {
    sprite->Flags = OBJECT_FLAG_ACTIVE;
    sprite->Animation = 0;

    u8 animation = sprite->Animation;
    if (animation != sprite->AnimationLoaded) {
        call_sprite_setAnimation_sprite_applyAnimRequest(animation, (ObjectHeader *)sprite);
        call_sprite_loadAnimationData_sprite_applyAnimRequest((ObjectHeader *)sprite);
    }

    call_sprite_update_sprite_applyAnimRequest((ObjectHeader *)sprite);
    return (uintptr_t)sprite;
}

/* Thin adapter: r5 = sprite pointer, in and out. */
Next sprite_applyAnimRequest(void) {
    R5 = sprite_apply_anim_request(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_clearSpriteScaleHandler_8118AA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleHandler_8118AA8(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clear the scale counter of the sprite in r5 and make it unscalable.
 * The original is a tail call (push lr / bl / pop pc), so the callee's
 * result, flags and registers are what the caller sees.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void submenu_clear_sprite_scale_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleHandler_8118AA8(sprite,
                                                                                                   offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void submenu_clear_sprite_scale(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    submenu_clear_sprite_scale_with_offset_or_mask(sprite, &offset_or_mask);
}

/* submenu_clearSpriteScaleHandler_8118AA8(r5 = sprite) -> callee's registers and flags */
Next submenu_clearSpriteScaleHandler_8118AA8(void) {
    u32 return_address = LR; /* the original returns to the entry lr after the call */
    submenu_clear_sprite_scale_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── submenu_easeLinkedRecordToSlot_8118AB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 next_record(u32 record);
/* generated wrapper: table_getNextLinkedRecord_8118B98 calls its typed function next_record directly (C values, no guest registers) */
static inline Rec_move_linked_record_to_row_record *call_table_getNextLinkedRecord_8118B98(S2008450 *record) {
    return G(Rec_move_linked_record_to_row_record, next_record((u32)(uintptr_t)record));
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_submenu_easeLinkedRecordToSlot_8118AB0(u32 current,
                                                                                               u32 target) {
    return step_halfway_to_target(current, target);
}

enum {
    SLOT_CELL_SIZE = 20, /* spacing of the slot grid, in position units, on both axes */
    AXIS_COUNT = 2       /* x and y */
};

/* One axis of the record's position: step halfway from the current coordinate
 * toward the target, store the new 16-bit value, and return the full result
 * (the original compares the unnarrowed result against the target). */
static u32 ease_coordinate_toward(u32 target, u16 *coord_addr) {
    u32 current = *coord_addr;
    u32 stepped = call_calc_stepHalfwayToTarget_8118320_submenu_easeLinkedRecordToSlot_8118AB0(target, current);
    *coord_addr = stepped;
    return stepped;
}

/* Ease a linked record's x and y toward the slot position given by obj's
 * fields. Returns how many of the two axes reached their target this frame. */
u32 ease_linked_record_to_slot(S2008450 *cursor, SubMenu *obj) {
    u32 arrived_count = 0;
    Rec_move_linked_record_to_row_record *linked = call_table_getNextLinkedRecord_8118B98(cursor);

    /* Offset table: an (x, y) byte pair for each value of the menu's frame counter field */
    const Rec_byte_8118B40 *offset_entry = &byte_8118B40[obj->FrameCounter];

    /* X axis: slot column in grid cells plus the table offset */
    u32 target_x = obj->PieceXOrCount * SLOT_CELL_SIZE + offset_entry->unk_00;
    if (ease_coordinate_toward(target_x, &linked->unk_0C) == target_x) {
        arrived_count++;
    }

    /* Y axis: slot row in grid cells plus the table offset */
    u32 target_y = obj->PieceY * SLOT_CELL_SIZE + offset_entry->unk_01;
    if (ease_coordinate_toward(target_y, &linked->unk_0E) == target_y) {
        arrived_count++;
    }

    return arrived_count;
}

/* submenu_easeLinkedRecordToSlot_8118AB0: r5 = cursor, r6 = object.
 * The cursor register is left as it was on entry; Z is set when both axes arrived. */
Next submenu_easeLinkedRecordToSlot_8118AB0(void) {
    u32 cursor_addr = R5;
    u32 arrived_count = ease_linked_record_to_slot(G(S2008450, cursor_addr), G(SubMenu, R6));
    R5 = cursor_addr;
    SET_FLAGS_CMP(arrived_count, AXIS_COUNT);
    RETURN_TO_CALLER();
}

/* ── submenu_easeNextRecordToCursorRow_8118B48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 next_record(u32 record);
/* generated wrapper: table_getNextLinkedRecord_8118B98 calls its typed function next_record directly (C values, no guest registers) */
static inline Rec_move_linked_record_to_row_record *call_table_getNextLinkedRecord_8118B98_sub_8118B48(
    S2008450 *record) {
    return G(Rec_move_linked_record_to_row_record, next_record((u32)(uintptr_t)record));
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_sub_8118B48(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

/* Screen position the linked record eases toward: a fixed column, one row per cursor step. */
enum { CURSOR_ROW_TARGET_X = 0x88, CURSOR_ROW_FIRST_Y = 27, CURSOR_ROW_SPACING_Y = 18 };

/* Move the linked record toward its row and count the axes at their target. */
u32 move_linked_record_to_row(S2008450 *table, SubMenu *menu) {
    Rec_move_linked_record_to_row_record *record = call_table_getNextLinkedRecord_8118B98_sub_8118B48(table);
    u32 axesAtTarget = 0;

    u32 targetX = CURSOR_ROW_TARGET_X;
    u32 x = call_calc_stepHalfwayToTarget_8118320_sub_8118B48(targetX, record->unk_0C);
    record->unk_0C = x;
    if (x == targetX) {
        axesAtTarget++;
    }

    u32 targetY = CURSOR_ROW_FIRST_Y + CURSOR_ROW_SPACING_Y * menu->CursorA;
    u32 y = call_calc_stepHalfwayToTarget_8118320_sub_8118B48(targetY, record->unk_0E);
    record->unk_0E = y;
    if (y == targetY) {
        axesAtTarget++;
    }

    return axesAtTarget;
}

/* Z is set when both coordinates have reached their targets. */
Next submenu_easeNextRecordToCursorRow_8118B48(void) {
    u32 axesAtTarget = move_linked_record_to_row(G(S2008450, R5), G(SubMenu, R6));
    SET_FLAGS_CMP(axesAtTarget, 2);
    RETURN_TO_CALLER();
}

/* ── table_getNextLinkedRecord_8118B98 ── */
/* The high nibble encodes the distance to the next record in 16-byte units. */
u32 next_record(u32 record_addr) {
    const S2008450 *record = (const S2008450 *)(uintptr_t)record_addr;
    u32 stride = (record->SpriteOffset >> 4) << 4;
    return record_addr + stride;
}

Next table_getNextLinkedRecord_8118B98(void) {
    R0 = next_record(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateDispatcher_8118BA4 ── */
SpriteUpdateResult init_panel_cursor(S2008450 *object, SubMenu *owner);
SpriteUpdateResult battle_object_update_by_type_battleObject_updateByType_8118C2C(S2008450 *obj, SubMenu *type_ptr);
void battleObject_clearSpriteScaleState_with_offset_or_mask(S2008450 *battle_object, u32 *offset_or_mask);

/* The cursor state is a byte offset into the handler table. */
enum {
    CURSOR_STATE_INIT = 0,
    CURSOR_STATE_UPDATE = 4,
    CURSOR_STATE_CLEAR_SCALE = 8,
};

/* Run the panel cursor's routine for its current state. The palette record and
 * last sub-frame are written only by the states that update the sprite. */
static void update_panel_cursor(S2008450 *cursor, u32 *palette_record, u32 *last_sub_frame) {
    SpriteUpdateResult update;

    switch (cursor->CurState) {
    case CURSOR_STATE_INIT:
        update = init_panel_cursor(cursor, &sSubmenu);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case CURSOR_STATE_UPDATE:
        update = battle_object_update_by_type_battleObject_updateByType_8118C2C(cursor, &sSubmenu);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    case CURSOR_STATE_CLEAR_SCALE:
        battleObject_clearSpriteScaleState_with_offset_or_mask(cursor, last_sub_frame);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

Next battleObject_updateDispatcher_8118BA4(void) {
    update_panel_cursor(G(S2008450, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelCursor_8118BC8 ── */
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
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult battle_object_update_by_type_battleObject_updateByType_8118C2C(S2008450 *obj, SubMenu *type_ptr);

enum {
    PANEL_CURSOR_GUI_SPRITE = 0x13,       /* GUI sprite table entry of the panel cursor */
    PANEL_CURSOR_GUI_SPRITE_BYTE3 = 0x80, /* value the GUI sprite setup uses for sprite byte 3 */
    PANEL_CURSOR_ANIMATION = 0,
    PANEL_CURSOR_OAM_PRIORITY = 3,
    PANEL_CURSOR_SLOT_VALUE = 0x1E0, /* halfword stored in the sprite's slot */
    PANEL_CURSOR_SUB_RECORD_FIELD_A = 4,
    PANEL_CURSOR_PALETTE_BANK = 6,
    PANEL_CURSOR_PALETTE = 0,
    PANEL_CURSOR_X = 0x80,
    PANEL_CURSOR_FIRST_ROW_Y = 0x1B,
    PANEL_CURSOR_ROW_HEIGHT = 0x14,
    PANEL_CURSOR_ANIMATION_NONE = 0xFF, /* no animation recorded yet, before the first update */
};

/* Set up a battle object as the panel cursor and run its first update. `owner`
 * supplies the cursor row. Returns what the update leaves. */
SpriteUpdateResult init_panel_cursor(S2008450 *object, SubMenu *owner) {
    u32 row;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(PANEL_CURSOR_GUI_SPRITE, A_unk_2021FF0, (uintptr_t)object,
                                          PANEL_CURSOR_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, PANEL_CURSOR_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    set_sprite_priority_sprite_setPriority_8002E14(PANEL_CURSOR_OAM_PRIORITY, (ObjectHeader *)object);
    slot_store_halfword_and_clear_field(PANEL_CURSOR_SLOT_VALUE, object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)object, PANEL_CURSOR_SUB_RECORD_FIELD_A);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(PANEL_CURSOR_PALETTE_BANK, (ObjectHeader *)object,
                                                                     (uintptr_t)object);
    set_sprite_palette(PANEL_CURSOR_PALETTE, (ObjectHeader *)object);
    object->CurState = CUR_STATE_UPDATE;

    /* Screen X is fixed; screen Y goes down one row height per row of the owner. */
    row = owner->CursorA;
    set_sprite_coordinates(PANEL_CURSOR_X, PANEL_CURSOR_FIRST_ROW_Y + row * PANEL_CURSOR_ROW_HEIGHT,
                           (BattleObject *)object);

    object->Animation = PANEL_CURSOR_ANIMATION_NONE;
    object->AnimationLoaded = PANEL_CURSOR_ANIMATION_NONE;

    return battle_object_update_by_type_battleObject_updateByType_8118C2C(object, owner);
}

/* battleObject_initPanelCursor_8118BC8(r5 = object, r6 = owner) -> r2 r3 r5 r10 r11 */
Next battleObject_initPanelCursor_8118BC8(void) {
    SpriteUpdateResult update = init_panel_cursor(G(S2008450, R5), G(SubMenu, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateByType_8118C2C ── */
void set_flag_true(u8 *flag);
void refresh_text_script_on_change(S2008450 *sprite, SubMenu *submenu);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Byte offsets of the entries in the per-type handler table. */
enum {
    ENTRY_SET_FLAG_1 = 0x00,
    ENTRY_SET_FLAG_2 = 0x04,
    ENTRY_REFRESH_TEXT = 0x08,
    ENTRY_SET_FLAG_3 = 0x0C,
    ENTRY_SET_FLAG_4 = 0x10,
    ENTRY_SET_FLAG_5 = 0x14,
    ENTRY_SET_FLAG_6 = 0x18,
    ENTRY_SET_FLAG_7 = 0x1C,
    ENTRY_SET_FLAG_8 = 0x20,
    ENTRY_SET_FLAG_9 = 0x24,
    ENTRY_SET_FLAG_10 = 0x28,
    ENTRY_SET_FLAG_11 = 0x2C,
    ENTRY_SET_FLAG_12 = 0x30,
    ENTRY_SET_FLAG_13 = 0x34,
    ENTRY_SET_FLAG_14 = 0x38
};

/* Per-frame update of an object: back up its animation, run the handler for its type,
 * then refresh its sprite. */
SpriteUpdateResult battle_object_update_by_type_battleObject_updateByType_8118C2C(S2008450 *obj, SubMenu *type_ptr) {
    obj->AnimationLoaded = obj->Animation;

    switch (type_ptr->JumpOffset02) {
    case ENTRY_SET_FLAG_1:
    case ENTRY_SET_FLAG_2:
    case ENTRY_SET_FLAG_3:
    case ENTRY_SET_FLAG_4:
    case ENTRY_SET_FLAG_5:
    case ENTRY_SET_FLAG_6:
    case ENTRY_SET_FLAG_7:
    case ENTRY_SET_FLAG_8:
    case ENTRY_SET_FLAG_9:
    case ENTRY_SET_FLAG_10:
    case ENTRY_SET_FLAG_11:
    case ENTRY_SET_FLAG_12:
    case ENTRY_SET_FLAG_13:
    case ENTRY_SET_FLAG_14:
        /* the flag is the object's first byte */
        set_flag_true((u8 *)obj);
        break;
    case ENTRY_REFRESH_TEXT:
        refresh_text_script_on_change(obj, type_ptr);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

/* battleObject_updateByType_8118C2C(r5 = obj, r6 = type_ptr, r10 unchanged) */
Next battleObject_updateByType_8118C2C(void) {
    SpriteUpdateResult update =
        battle_object_update_by_type_battleObject_updateByType_8118C2C(G(S2008450, R5), G(SubMenu, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── setFlagTrue_8118C84 ── */
/* Marks a flag byte as set (true). */
void set_flag_true(u8 *flag) {
    *flag = 1;
}

Next setFlagTrue_8118C84(void) {
    set_flag_true(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── t3_refreshTextScriptOnChange ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u8 read_item_flag_byte(u32 flag_index, u32 slot);
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
void set_sprite_xy_from_cursor_cell(S2008450 *submenu, SubMenu *cursor);

enum {
    CHATBOX_HIDE_ITEM_FLAG = 0x80, /* chatbox event flag that keeps the item sprite hidden */
    SPRITE_FLAGS_HIDDEN = 1,
    SPRITE_FLAGS_SHOWN_t3_refreshTextScriptOnChange = 0x43,
    ITEM_TEXT_VRAM = 0x6013C00, /* tile memory the item text is drawn into */
    ITEM_TEXT_WIDTH = 8,
    ITEM_TEXT_LINES = 1,
    ITEM_TEXT_PALETTE_OFFSET = 0
};

/* Show or hide the sprite for the item under the cursor, redraw its text when
 * the selected script changes, then move the sprite to the cursor cell. */
void refresh_text_script_on_change(S2008450 *sprite, SubMenu *submenu) {
    bool chatboxClear = chatbox_mask_eFlags(CHATBOX_HIDE_ITEM_FLAG) == 0;
    u8 itemFlags = read_item_flag_byte(submenu->PieceXOrCount, submenu->PieceY);

    sprite->Flags =
        chatboxClear && itemFlags != 0 ? SPRITE_FLAGS_SHOWN_t3_refreshTextScriptOnChange : SPRITE_FLAGS_HIDDEN;

    if (itemFlags != 0) {
        Unk2004190Lookup lookup = toolkit_unk2004190_entry_ptr(itemFlags - 1);

        u16 *entry = ((u16 *)lookup.entry_ptr);
        u32 scriptId = *entry >> 2;

        /* Redraw the text only when the selected script changes. */
        if (scriptId != sprite->AnimationLoaded) {
            sprite->Animation = scriptId;
            RenderedText text =
                render_text_entry(TextScript873EA50, scriptId, A_byte_2017A00, ITEM_TEXT_VRAM, ITEM_TEXT_WIDTH,
                                  ITEM_TEXT_LINES, A_dword_86B7AE0, ITEM_TEXT_PALETTE_OFFSET);
            sprite->PaletteBase = text.glyph_count;
        }
    }

    set_sprite_xy_from_cursor_cell(sprite, submenu);
}

Next t3_refreshTextScriptOnChange(void) {
    u32 savedR4 = R4, savedR7 = R7;
    refresh_text_script_on_change(G(S2008450, R5), G(SubMenu, R6));
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearSpriteScaleState_8118CEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_clearSpriteScaleState_8118CEC(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clear the sprite's scale counter and mark it unscalable. The original
 * pushes LR, makes the call, and pops PC, so the caller's return address
 * is the value LR held on entry.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void battleObject_clearSpriteScaleState_with_offset_or_mask(S2008450 *battle_object, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battleObject_clearSpriteScaleState_8118CEC(battle_object,
                                                                                                      offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void battleObject_clearSpriteScaleState(S2008450 *battle_object) {
    u32 offset_or_mask = 0;
    battleObject_clearSpriteScaleState_with_offset_or_mask(battle_object, &offset_or_mask);
}

/* battleObject_clearSpriteScaleState_8118CEC(r5 = battle object) */
Next battleObject_clearSpriteScaleState_8118CEC(void) {
    u32 return_address = LR;
    battleObject_clearSpriteScaleState_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── submenu_setSpriteXYFromCursorCell_8118CF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_record_by_high_nibble(S2008450 *object);
/* generated wrapper: submenu_getPtrByHighNibbleOfByte2_8118D54 calls its typed function object_record_by_high_nibble directly (C values, no guest registers) */
static inline Rec_set_sprite_xy_from_cursor_cell_sprite *call_sub_8118D54(S2008450 *object) {
    return G(Rec_set_sprite_xy_from_cursor_cell_sprite, object_record_by_high_nibble(object));
}

/* Unsigned: the unused width is computed with a logical shift. */
#define FULL_WIDTH_CELLS 8u

enum {
    FIRST_CURSOR_COLUMN = 1,
    LAST_CURSOR_COLUMN = 4,
    CURSOR_CELL_PIXELS = 20,
    WIDTH_CELL_PIXELS = 8,
    CURSOR_GRID_ROWS = 6,
    GRID_ROW_Y_OFFSET = 6,
    BELOW_GRID_ROW = 4,
    BELOW_GRID_Y_OFFSET = 16
};

void set_sprite_xy_from_cursor_cell(S2008450 *submenu, SubMenu *cursor) {
    Rec_set_sprite_xy_from_cursor_cell_sprite *sprite = call_sub_8118D54(submenu);
    const Rec_byte_8118D4C *origin = &byte_8118D4C[cursor->FrameCounter];
    u32 column = cursor->PieceXOrCount;

    /* Keep the sprite within the cursor's column range. */
    if (column == 0) {
        column = FIRST_CURSOR_COLUMN;
    } else if (column > LAST_CURSOR_COLUMN) {
        column = LAST_CURSOR_COLUMN;
    }

    /* Center by half of the unused width. */
    u32 xOffset = ((FULL_WIDTH_CELLS - submenu->PaletteBase) >> 1) * WIDTH_CELL_PIXELS;
    sprite->unk_0C = origin->unk_00 + column * CURSOR_CELL_PIXELS + xOffset;

    u32 row = cursor->PieceY;
    u32 yOffset = GRID_ROW_Y_OFFSET;

    /* Cursor positions beyond the grid share a fixed vertical position. */
    if (row >= CURSOR_GRID_ROWS) {
        row = BELOW_GRID_ROW;
        yOffset = BELOW_GRID_Y_OFFSET;
    }

    sprite->unk_0E = origin->unk_01 + row * CURSOR_CELL_PIXELS + yOffset;
}

Next submenu_setSpriteXYFromCursorCell_8118CF4(void) {
    set_sprite_xy_from_cursor_cell(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── submenu_getPtrByHighNibbleOfByte2_8118D54 ── */
enum { SPRITE_OFFSET_HIGH_NIBBLE_MASK = 0xF0 };

/* The high nibble of SpriteOffset selects a record in 16-byte steps. */
u32 object_record_by_high_nibble(S2008450 *object) {
    u32 offset = object->SpriteOffset & SPRITE_OFFSET_HIGH_NIBBLE_MASK;
    return (uintptr_t)object + offset;
}

/* submenu_getPtrByHighNibbleOfByte2_8118D54(r5 = object) -> r0 = record address */
Next submenu_getPtrByHighNibbleOfByte2_8118D54(void) {
    R0 = object_record_by_high_nibble(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_stepGuiSprite ── */
/* The sprite state is a byte offset into the original's handler table. */
enum {
    GUI_SPRITE_STEP_INIT = 0,
    GUI_SPRITE_STEP_UPDATE = 4,
    GUI_SPRITE_STEP_UNSCALABLE = 8,
};

GuiSpriteEntryResult set_up_gui_sprite_entry(S2008450 *sprite, SubMenu *context);
SpriteUpdateResult update_gui_sprite_entry(BattleObject *object, SubMenu *work);
void make_sprite_unscalable_submenu_makeSpriteUnscalable_8118E1C(S2008450 *sprite);

/* Run one step of a submenu GUI sprite entry, chosen by its state.
 * Only the update step reports the palette record and the last sub-frame read;
 * the other steps leave both as their handlers did. */
static void step_gui_sprite(S2008450 *sprite, u32 *palette_record, u32 *last_sub_frame) {
    switch (sprite->CurState) {
    case GUI_SPRITE_STEP_INIT:
        GuiSpriteEntryResult entry_result = set_up_gui_sprite_entry(sprite, &sSubmenu);
        *last_sub_frame = entry_result.last_sub_frame;
        *palette_record = entry_result.palette_record;
        break;
    case GUI_SPRITE_STEP_UPDATE: {
        SpriteUpdateResult update = update_gui_sprite_entry((BattleObject *)sprite, &sSubmenu);
        *palette_record = update.palette_record;
        *last_sub_frame = update.last_sub_frame;
        break;
    }
    case GUI_SPRITE_STEP_UNSCALABLE:
        make_sprite_unscalable_submenu_makeSpriteUnscalable_8118E1C(sprite);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

Next submenu_stepGuiSprite(void) {
    u32 return_address = LR;
    step_gui_sprite(G(S2008450, R5), &R2, &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── spawn_initGuiSpriteEntry ── */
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
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_gui_sprite_entry(BattleObject *object, SubMenu *work);

enum {
    LIST_SPRITE_ID = 0x14,     /* entry of guiSpritePtrs */
    LIST_SPRITE_BYTE_3 = 0x80, /* value initGuiSprite puts in the sprite's byte 3 */
    LIST_SPRITE_ANIMATION = 0,
    LIST_SPRITE_PRIORITY = 3,
    LIST_SPRITE_SLOT_HALFWORD = 0x200, /* halfword stored in the sprite's slot */
    LIST_SPRITE_SUB_RECORD_VALUE = 4,
    LIST_SPRITE_PALETTE_BANK = 5,
    LIST_SPRITE_PALETTE = 0,
    LIST_SPRITE_X = 128,
    LIST_FIRST_ROW_Y = 27,
    LIST_ROW_HEIGHT = 20
};

/* Set up the GUI sprite of one list row and run its first update. */
GuiSpriteEntryResult set_up_gui_sprite_entry(S2008450 *sprite, SubMenu *context) {
    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(LIST_SPRITE_ID, A_unk_20222F0, (uintptr_t)sprite, LIST_SPRITE_BYTE_3);

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, LIST_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    set_sprite_no_shadow((ObjectHeader *)sprite);
    set_sprite_priority_sprite_setPriority_8002E14(LIST_SPRITE_PRIORITY, (ObjectHeader *)sprite);

    slot_store_halfword_and_clear_field(LIST_SPRITE_SLOT_HALFWORD, sprite);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)sprite, LIST_SPRITE_SUB_RECORD_VALUE);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(LIST_SPRITE_PALETTE_BANK, (ObjectHeader *)sprite,
                                                                     (uintptr_t)sprite);
    set_sprite_palette(LIST_SPRITE_PALETTE, (ObjectHeader *)sprite);

    /* Enter the update state and position the sprite in its list row. */
    sprite->CurState = CUR_STATE_UPDATE;
    u32 row = context->CursorA;
    set_sprite_coordinates(LIST_SPRITE_X, LIST_FIRST_ROW_Y + LIST_ROW_HEIGHT * row, (BattleObject *)sprite);

    SpriteUpdateResult update = update_gui_sprite_entry((BattleObject *)sprite, context);
    return (GuiSpriteEntryResult){update.palette_record, update.last_sub_frame, sprite};
}

void init_gui_sprite_entry(S2008450 *sprite, SubMenu *context) {
    set_up_gui_sprite_entry(sprite, context);
}

Next spawn_initGuiSpriteEntry(void) {
    GuiSpriteEntryResult result = set_up_gui_sprite_entry(G(S2008450, R5), G(SubMenu, R6));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    R5 = (u32)(uintptr_t)result.sprite;
    RETURN_TO_CALLER();
}

/* ── spawn_updateGuiSpriteEntry ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 update_sprite_unk0x2c(ObjectHeader *object, SubMenu *work);

/* byte offsets into the state handler table */
enum { STATE_UPDATE_SPRITE_SETTING = 0 };

/* Per-frame update of a GUI sprite entry: state logic first, then sprite animation.
 * Returns what the sprite updater leaves behind. */
SpriteUpdateResult update_gui_sprite_entry(BattleObject *object, SubMenu *work) {
    switch (object->CurAction) {
    case STATE_UPDATE_SPRITE_SETTING:
        update_sprite_unk0x2c((ObjectHeader *)object, work);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return sprite_update_frame((ObjectHeader *)object);
}

/* spawn_updateGuiSpriteEntry(r5 = GUI sprite entry, r6 = submenu work) -> r2, r3 */
Next spawn_updateGuiSpriteEntry(void) {
    SpriteUpdateResult update = update_gui_sprite_entry(G(BattleObject, R5), G(SubMenu, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_updatePosAndSetUnk2cByIndex_8118DFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_npc_attachment_position(ObjectHeader *npc, SubMenu *grid);
typedef struct {
    ObjectHeader *npc;
    SubMenu *grid;
} call_sub_8118E24_result;
/* generated wrapper: submenu_setAttachedRecordPosFromGridCell_8118E24 calls its typed function update_npc_attachment_position directly (C values, no guest registers) */
static inline call_sub_8118E24_result call_sub_8118E24(ObjectHeader *npc, SubMenu *grid) {
    update_npc_attachment_position(npc, grid);
    return (call_sub_8118E24_result){npc, grid};
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_8118DFC(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Run submenu_setAttachedRecordPosFromGridCell_8118E24, then set the sprite's unk0x2c value, picked from a two-entry
 * table (0x08000000 or 0x10000000) by the halfword at +0x30 of the work data.
 * Returns r5 as submenu_setAttachedRecordPosFromGridCell_8118E24 leaves it. */
u32 update_sprite_unk0x2c(ObjectHeader *object, SubMenu *work) {
    call_sub_8118E24_result updated = call_sub_8118E24(object, work);
    u32 tableIndex = updated.grid->PageScroll;
    u32 value = off_8118E14[tableIndex];

    call_sprite_setUnk0x2c_sub_8118DFC(value, updated.npc);
    return (uintptr_t)updated.npc;
}

/* sprite_updatePosAndSetUnk2cByIndex_8118DFC(r5 = object, r6 = work data) -> r5 */
Next sprite_updatePosAndSetUnk2cByIndex_8118DFC(void) {
    R5 = update_sprite_unk0x2c(G(ObjectHeader, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── submenu_makeSpriteUnscalable_8118E1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalable_8118E1C(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* submenu_makeSpriteUnscalable_8118E1C: tail-calls the sprite routine that clears the
 * scale counter and makes the sprite unscalable. The callee's results (r0-r7 and flags)
 * are left in place by its wrapper, so nothing is copied here.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void make_sprite_unscalable_submenu_makeSpriteUnscalable_8118E1C_with_offset_or_mask(S2008450 *sprite,
                                                                                     u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalable_8118E1C(sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void make_sprite_unscalable_submenu_makeSpriteUnscalable_8118E1C(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    make_sprite_unscalable_submenu_makeSpriteUnscalable_8118E1C_with_offset_or_mask(sprite, &offset_or_mask);
}

/* submenu_makeSpriteUnscalable_8118E1C(r5 = sprite) -> r2, r3 */
Next submenu_makeSpriteUnscalable_8118E1C(void) {
    make_sprite_unscalable_submenu_makeSpriteUnscalable_8118E1C_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── submenu_setAttachedRecordPosFromGridCell_8118E24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *object_sub_block_address(ObjectHeader *object);
/* generated wrapper: npc_getAttachedSubRecordPtr_8118E78 calls its typed function object_sub_block_address directly (C values, no guest registers) */
static inline u8 *call_npc_getAttachedSubRecordPtr_8118E78(ObjectHeader *object) {
    u8 *result = object_sub_block_address(object);
    return result;
}

/* The NPC's attached record; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 X;
    u16 Y;
} AttachedRecord;

enum {
    LAST_COLUMN = 5,
    CELL_WIDTH = 20,
    CELL_HEIGHT = 20,
    FIRST_RAISED_ROW = 5, /* from this row on, the record goes above the cell */
    LOWERED_Y_OFFSET = 20,
    RAISED_Y_OFFSET = -30
};

/* Position the NPC's attached record relative to the selected grid cell. */
void update_npc_attachment_position(ObjectHeader *npc, SubMenu *grid) {
    AttachedRecord *attachment = (AttachedRecord *)call_npc_getAttachedSubRecordPtr_8118E78(npc);
    const Rec_byte_8118E70 *offsets = &byte_8118E70[grid->FrameCounter];

    /* Keep the attachment within columns 1 through 5. */
    u32 column = grid->PieceXOrCount;
    if (column < 1) {
        column = 1;
    } else if (column > LAST_COLUMN) {
        column = LAST_COLUMN;
    }

    attachment->X = column * CELL_WIDTH + offsets->unk_00;

    /* Place the attachment above the cell for rows 5 and beyond. */
    u32 row = grid->PieceY;
    s32 yOffset = row < FIRST_RAISED_ROW ? LOWERED_Y_OFFSET : RAISED_Y_OFFSET;
    attachment->Y = row * CELL_HEIGHT + offsets->unk_01 + yOffset;
}

Next submenu_setAttachedRecordPosFromGridCell_8118E24(void) {
    update_npc_attachment_position(G(ObjectHeader, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── npc_getAttachedSubRecordPtr_8118E78 ── */
/* Mask for the part of the header's sprite offset byte that is used as the offset. */
enum { SUB_BLOCK_OFFSET_MASK = 0xF0 };

/* Return the address of a block inside the object. The high nibble of the
 * object's header sprite offset byte gives its offset from the object, in
 * 16-byte units (the low nibble is not part of the offset). */
u8 *object_sub_block_address(ObjectHeader *object) {
    u32 offset = object->SpriteOffset & SUB_BLOCK_OFFSET_MASK;
    return (u8 *)object + offset;
}

/* npc_getAttachedSubRecordPtr_8118E78(r5 = object) -> r0 = address of the block inside the object */
Next npc_getAttachedSubRecordPtr_8118E78(void) {
    R0 = (u32)(uintptr_t)object_sub_block_address(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchState ── */
void init_beast_sp_charge(S2008450 *obj, SubMenu *src);
void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState);
void clear_sprite_scale_state(S2008450 *sprite);

/* Values of the state byte: byte offsets into the submenu state handler table. */
enum {
    SUBMENU_STATE_INIT_CHARGE = 0,
    SUBMENU_STATE_CHARGE_TICK = 4,
    SUBMENU_STATE_CLEAR_SPRITE_SCALE = 8,
};

/* Reads the current state from the object and dispatches to the matching handler. */
static void submenu_dispatch_state(S2008450 *object) {
    /* The state byte is where a battle object keeps CurState. */
    switch ((object)->CurState) {
    case SUBMENU_STATE_INIT_CHARGE:
        init_beast_sp_charge(object, &sSubmenu);
        break;
    case SUBMENU_STATE_CHARGE_TICK:
        beast_sp_charge_tick(object, &sSubmenu);
        break;
    case SUBMENU_STATE_CLEAR_SPRITE_SCALE:
        clear_sprite_scale_state(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* submenu_dispatchState: 0811997C-081199A0 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r5 r10 r11 (written by the handler, not here)
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr */
Next submenu_dispatchState(void) {
    u32 saved_r4 = R4;
    submenu_dispatch_state(G(S2008450, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSpChargeFromRecord_81199A0 ── */
void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState);

/* Reset a battle object's beast SP-charge state from the source record, then run one charge tick.
 * The complement of the source's saved halfword becomes the object's animation word. */
void init_beast_sp_charge(S2008450 *obj, SubMenu *src) {
    u32 saved_index;

    obj->Flags = OBJECT_FLAG_ACTIVE;
    obj->AnimationWord = 0; /* clear charge fields */
    obj->FrameTimer = 0;
    obj->FlagsPtr = 0;
    obj->TickCount = 0;
    obj->CurState = CUR_STATE_UPDATE;

    saved_index = src->SavedIndex;
    obj->AnimationWord = ~saved_index;

    beast_sp_charge_tick(obj, src);
}

/* battleObject_initBeastSpChargeFromRecord_81199A0: r5 = battle object, r6 = source record. Outputs are left by the tick call. */
Next battleObject_initBeastSpChargeFromRecord_81199A0(void) {
    u32 kept_r4 = R4;
    init_beast_sp_charge(G(S2008450, R5), G(SubMenu, R6));
    R4 = kept_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpChargeTick ── */
void render_text_pair(S2008450 *textBlock, SubMenu *submenu);
void beast_sp_advance_and_draw(BarSprite *bar);

enum {
    SAVED_INDEX_NONE = 0xFF, /* no index saved: the text pair needs no redraw */
};

void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState) {
    /* Refresh the text pair unless the charge display is already clear. */
    if (chargeState->RowIndexPrev != 0 || chargeState->SavedIndex != SAVED_INDEX_NONE) {
        render_text_pair(battleObject, chargeState);
    }

    chargeState->SavedIndex = SAVED_INDEX_NONE;
    beast_sp_advance_and_draw((BarSprite *)battleObject);
}

Next battleObject_beastSpChargeTick(void) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    beast_sp_charge_tick(G(S2008450, R5), G(SubMenu, R6));
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    RETURN_TO_CALLER();
}

/* ── submenu_clearSpriteScaleState_81199DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleState_81199DC(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Clear the scale state of the sprite passed in r5. The callee's results
 * (r0-r7 and the flags) are left in the guest registers by the call itself.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void clear_sprite_scale_state_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleState_81199DC(sprite,
                                                                                                 offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_sprite_scale_state(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    clear_sprite_scale_state_with_offset_or_mask(sprite, &offset_or_mask);
}

/* submenu_clearSpriteScaleState_81199DC(r5 = sprite) -> returns to lr */
Next submenu_clearSpriteScaleState_81199DC(void) {
    u32 return_address = LR; /* the original pops the saved lr back into pc */
    clear_sprite_scale_state_with_offset_or_mask(G(S2008450, R5), &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── renderTextPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline u32 call_renderTextGfx_8045F8C_renderTextPair(u32 text_base, u32 entry_index, u32 work_buffer,
                                                            u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                            u32 palette_offset) {
    return render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                             palette_offset)
        .glyph_count;
}

/* renderTextPair: 081199E4-08119A48 THUMB, bn6f asm32.s:24817
 * Clears the frame timer of the text block, renders one entry from each of two
 * text scripts, then stores the second render's glyph count at +0x14 and zero
 * at +0x18. */

enum {
    FIRST_TEXT_DEFAULT_ENTRY = 10,    /* first script's entry when the block's parameter is 0 */
    TEXT_WIDTH = 10,                  /* width passed to both renders */
    FIRST_TEXT_VRAM_DEST = 0x600B800, /* VRAM tiles of the first text */
    SECOND_TEXT_VRAM_DEST = 0x600BA80 /* VRAM tiles of the second text */
};

void render_text_pair(S2008450 *textBlock, SubMenu *submenu) {
    textBlock->FrameTimer = 0;

    /* The first text is a fixed entry unless the block asks for the submenu's saved one. */
    u32 firstEntry = FIRST_TEXT_DEFAULT_ENTRY;
    if (textBlock->Param1 != 0) {
        firstEntry = submenu->SavedIndex;
    }

    call_renderTextGfx_8045F8C_renderTextPair(A_eTextScript201D280, firstEntry, A_byte_201B200, FIRST_TEXT_VRAM_DEST,
                                              TEXT_WIDTH, 1, A_textFontGlyphTiles_86A5D60, 0);

    /* The second text is always the submenu's saved entry. */
    u32 secondEntry = submenu->SavedIndex;
    u32 secondGlyphCount = call_renderTextGfx_8045F8C_renderTextPair(A_TextScript873EA50, secondEntry, A_byte_201B480,
                                                                     SECOND_TEXT_VRAM_DEST, TEXT_WIDTH, 1,
                                                                     A_textFontGlyphTiles_86A5D60, 0);

    textBlock->FlagsPtr = secondGlyphCount;
    textBlock->TickCount = 0;
}

/* renderTextPair(r5 = text block, r6 = submenu). */
Next renderTextPair(void) {
    render_text_pair(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpAdvanceAndDrawTiles_8119A48 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
CopyBgTilesResult copy_bg_tiles_from_table(u32 column, u32 row, u32 count, u32 tileIds);

enum {
    BAR_FILL_SPEED = 2,
    BAR_TILE_SHIFT = 2, /* quarters of a tile in a tile */
    BAR_FULL = 0x28,
    BAR_SOUND_PERIOD = 4, /* frames between two sounds */
    CHATBOX_FLAG_QUIET = 0x80,
    BAR_COLUMN = 0x12,
    BAR_FRAME_ROW = 0x0D,
    BAR_FRAME_COLUMNS = 0x0A,
    BAR_FRAME_ROWS = 2,
    BAR_ROW = 0x0F
};

/* Fill the bar a little more, with a sound every few frames, and draw it. */
void beast_sp_advance_and_draw(BarSprite *bar) {
    s32 filled = BAR_FULL;
    bar->Filled += BAR_FILL_SPEED;
    if (bar->Filled < bar->Tiles << BAR_TILE_SHIFT) {
        filled = bar->Filled;
        bar->Ticks++;
        if (bar->Ticks % BAR_SOUND_PERIOD == 0 && chatbox_mask_eFlags(CHATBOX_FLAG_QUIET) == 0) {
            play_sound_effect(SOUND_UNK_7E, filled);
        }
    }
    copy_background_tile_block(BAR_COLUMN, BAR_FRAME_ROW, 0, bar_frame_tiles, BAR_FRAME_COLUMNS, BAR_FRAME_ROWS);
    if (bar->BarHidden == 0) {
        copy_bg_tiles_from_table(BAR_COLUMN, BAR_ROW, (u32)filled >> BAR_TILE_SHIFT, A_hword_811992C);
    }
}

Next battleObject_beastSpAdvanceAndDrawTiles_8119A48(void) {
    beast_sp_advance_and_draw(G(BarSprite, R5));
    RETURN_TO_CALLER();
}

/* ── copyBgTilesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Each call copies one rectangle of tile IDs, TILE_RECT_WIDTH tiles wide and
 * TILE_RECT_HEIGHT tiles high. The table rows are halfword pairs, so the table
 * pointer steps TABLE_ROW_BYTES per row. */
enum {
    TILE_RECT_WIDTH = 1,  /* tiles per row of the copied rectangle */
    TILE_RECT_HEIGHT = 2, /* tile rows of the copied rectangle */
    TABLE_ROW_BYTES = 4,  /* byte stride between table rows */
    TABLE_ROW_COUNT = 10, /* most rows copied in one run */
};

CopyBgTilesResult copy_bg_tiles_from_table(u32 column, u32 row, u32 count, u32 tileIds) {
    u32 remaining = count;
    u32 tablePtr = tileIds;
    u32 rowIndex = 0;

    for (;;) {
        call_CopyBackgroundTiles(column, row, 0, tablePtr, TILE_RECT_WIDTH, TILE_RECT_HEIGHT);

        /* The original tests the count after decrementing it, with a signed
         * "greater than zero" check: continue only if the old count is > 1. */
        bool moreRows = (s32)remaining > 1;
        remaining -= 1;
        if (!moreRows) {
            break;
        }

        column += 1;
        tablePtr += TABLE_ROW_BYTES;
        rowIndex += 1;
        if (rowIndex >= TABLE_ROW_COUNT) {
            break;
        }
    }

    CopyBgTilesResult result;
    result.remainingCount = remaining;
    result.tablePtr = tablePtr;
    return result;
}

/* copyBgTilesFromTable(r0 = j, r1 = i, r2 = count) -> r2, r3.
 * The wrapper call overwrites r1, r4 and r5 (its argument registers), but the
 * original restores them from the stack, so they are saved here and written back. */
Next copyBgTilesFromTable(void) {
    u32 entryR1 = R1, entryR4 = R4, entryR5 = R5;
    CopyBgTilesResult res = copy_bg_tiles_from_table(R0, R1, R2, A_hword_811992C);
    R1 = entryR1;
    R4 = entryR4;
    R5 = entryR5;
    R2 = res.remainingCount;
    R3 = res.tablePtr;
    RETURN_TO_CALLER();
}
