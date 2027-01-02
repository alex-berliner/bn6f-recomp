/*
 * menu/email_menu.c
 * The mail menu.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── HandleEmailMenu81279F8 ── */
void init_battle_scene_battle_sceneReset_8127A1C(SubMenu *state, u32 row_work_a, u32 row_work_b);
void run_entity_update_pipeline(SubMenu *menu, u32 sound_param, u32 row_work_a, u32 row_work_b, u32 row_work_c,
                                u32 *last_row, u32 *wrap_mode);
void run_closing_scene(SubMenu *work, SubMenu *work_address);

/* Selectors of off_8127A10 (a byte offset; the ROM words, in order: 0x08127a1d, 0x08127acd, 0x08127c65). */
enum {
    RUN_BATTLE_SCENE_RESET = 0,
    RUN_EMAIL_MENU_RUN_SUB_STATE_TICK = 4,
    RUN_SCENE_UPDATE_CLOSING = 8,
};

/* Run the handler of the current email menu state. The selector is a byte offset into the handler table. */
void run_email_submenu_handler(u32 sound_param, u32 row_work_a, u32 row_work_b, u32 entry_value7) {
    /* what the handlers leave in these is not read after the call */
    u32 last_row = 0;
    u32 wrap_mode = 0;
    SubMenu *menu = &sSubmenu;
    switch (menu->JumpOffset01) {
    case RUN_BATTLE_SCENE_RESET:
        init_battle_scene_battle_sceneReset_8127A1C(menu, row_work_a, row_work_b);
        break;
    case RUN_EMAIL_MENU_RUN_SUB_STATE_TICK:
        run_entity_update_pipeline(menu, sound_param, row_work_a, row_work_b, entry_value7, &last_row, &wrap_mode);
        break;
    case RUN_SCENE_UPDATE_CLOSING:
        run_closing_scene(menu, menu);
        break;
    default: /* past the handler table */
        break;
    }
}

/* HandleEmailMenu81279F8(no arguments) */
Next HandleEmailMenu81279F8(void) {
    u32 saved_r5 = R5, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    run_email_submenu_handler(R2, R4, R6, R7);
    R5 = saved_r5, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_sceneReset_8127A1C ── */
enum {
    SCENE_LCD_CONTROL_battle_sceneReset_8127A1C = 0x1F40, /* display control value set on scene init */
    SCENE_OVERLAY_PALETTE = 0x10,                         /* overlay palette table entry for this scene */
    TRANSITION_MODE_ACTIVE = 4,
    SCENE_FADE_TYPE = 8,
    SCENE_FADE_SPEED = 0x10,
    FIRST_FADE_SLOT = 0,
    SCENE_STEP_COUNT = 4,
    NO_ENTRY = 0xFF,            /* marker: nothing selected or drawn yet */
    FIELD_LOCK_CONFIG_KIND = 7, /* first config byte read by the field lock */
    FIELD_LOCK_CONFIG_PARAM = 4 /* second config byte read by the field lock */
};

void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_palette_3001960(void);
void zero_fill_bg_tile_id_blocks(void);
u32 apply_overlay_palette(u32 entry_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void reset_entity_records(void);
void setup_battle_scene_tiles(SubMenu *submenu);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
void build_battle_objects(SubMenu *object_ptr);
FieldLockResult field_lock_apply(SubMenu *submenu);
void fill_palette_fade_buffer(void);
SubMenu *npc_run_flag_text(SubMenu *npc);
void npc_render_entry_rows_body(SubMenu *menu);
u32 redraw_submenu_region(const SubMenu *submenu, u32 last_cell_offset);
Rec_show_icon_sprites_state *show_icon_sprites(Rec_show_icon_sprites_state *state);
u32 tick_unflagged_sub_flag_slots(SubMenu *object);

/* ---- typed function ---- */

/*
 * Full scene-reset routine called when entering/exiting a battle or cutscene.
 * Clears VRAM and graphics buffers, initialises the render-info header,
 * sets up the transition/fade state, loads a fade palette entry,
 * writes the field-lock config bytes, and rebuilds backgrounds & palettes.
 */
void init_battle_scene_battle_sceneReset_8127A1C(SubMenu *state, u32 row_work_a, u32 row_work_b) {
    /* 1. Clear display memory */
    zero_fill_vram_zeroFillVRAM();
    zero_fill_palette_3001960();
    zero_fill_bg_tile_id_blocks();

    /* 2. One-time overlay palette setup */
    u32 palette_write_area = apply_overlay_palette(SCENE_OVERLAY_PALETTE);

    /* 3. Initialise render-info struct: set LCD control, clear scroll positions */
    RenderInfo *render = eToolkit.RenderInfoPtr;
    render->LCDControl = SCENE_LCD_CONTROL_battle_sceneReset_8127A1C;
    render->BG1ScrollX = 0;
    render->BG1ScrollY = 0;
    render->BG1ScrollXAlt = 0;
    render->BGScrollY2 = 0;
    render->BG2ScrollX = 0;
    render->BG3ScrollY = 0;

    /* 4. Transition state: mode byte and sub-state byte */
    state->JumpOffset01 = TRANSITION_MODE_ACTIVE;
    state->JumpOffset02 = 0; /* sub-state = idle */

    /* 5. Start screen fade */
    set_screen_fade(SCENE_FADE_TYPE, SCENE_FADE_SPEED, FIRST_FADE_SLOT);

    /* 6. Additional scene setup calls */
    reset_entity_records();
    setup_battle_scene_tiles(state);

    /* 7. Save current scene ID into transition struct */
    state->EntryCount = dword_2001140.unk_00;

    /* 8. Initialise fade/transition parameters */
    state->PieceXOrCount = SCENE_STEP_COUNT;
    state->CursorA = 0; /* current step */
    state->CursorB = 0;
    state->ListRow = 0;
    state->ListTop = 0;
    state->CursorAPrev = NO_ENTRY;
    state->CursorBPrev = NO_ENTRY;
    state->PieceY = NO_ENTRY;
    state->PageScroll = NO_ENTRY;

    /* 9. Look up the first fade palette step */
    anim_table_read_result fade = read_anim_table_byte(0, dword_8127980);
    state->SubStateOffset = fade.index;
    state->PaletteStep = fade.byte;
    state->FrameCounter = fade.index;
    state->TextParam = fade.byte;

    /* 10. Build the arena object list */
    build_battle_objects(state);

    /* 11. Write field-lock config bytes */
    byte_2000FE0.unk_00 = FIELD_LOCK_CONFIG_KIND;
    byte_2000FE0.unk_01 = FIELD_LOCK_CONFIG_PARAM;

    /* 12. Rebuild display: field lock, palettes, text, entry rows, background, icons */
    field_lock_apply(state);
    fill_palette_fade_buffer();
    SubMenu *npc = npc_run_flag_text(state);
    npc_render_entry_rows_body(npc);
    redraw_submenu_region(npc, 0); /* the returned cell offset is not used */
    show_icon_sprites((Rec_show_icon_sprites_state *)npc);
    tick_unflagged_sub_flag_slots(npc);
}

/* ---- thin adapter ---- */

/* battle_sceneReset_8127A1C(r5 = transition-state ptr, r10 = toolkit ptr) — full scene reset */
Next battle_sceneReset_8127A1C(void) {
    init_battle_scene_battle_sceneReset_8127A1C(G(SubMenu, R5), R4, R6);
    RETURN_TO_CALLER();
}

/* ── emailMenu_runSubStateTick_8127ACC ── */
void set_fade_mode_if_active(SubMenu *menu);
void submenu_handle_input_8127B18(SubMenu *state, u32 sound_param, u32 *last_row, u32 *wrap_mode);
SubMenu *chatbox_complete_cutscene_step(SubMenu *chatbox, u32 entry_value6, u32 entry_value7);
void submenu_frame(u32 r2, u32 r4, SubMenu *r5, u32 r6, u32 r7);
Rec_show_icon_sprites_state *show_icon_sprites(Rec_show_icon_sprites_state *state);
void tick_field_tile_anim(SubMenu *entity);
void queue_object_oam_entry_sub_8127FE4(SubMenu *object);
u32 tick_unflagged_sub_flag_slots(SubMenu *object);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);

/* Selectors of off_8127AF8 (a byte offset; the ROM words, in order: 0x08127b09, 0x08127b19, 0x08127b95, 0x08127be5). */
enum {
    RUN_SET_FADE_MODE_IF_FADING_8127B08 = 0,
    RUN_SUBMENU_HANDLE_INPUT_8127B18 = 4,
    RUN_CHATBOX_COMPLETE_CUTSCENE_STEP = 8,
    RUN_EMAIL_MENU_SORT_MENU_INPUT_TICK_8127BE4 = 12,
};

/* One frame of the email list: run the handler of the menu's state, then draw the icons, the cursor and the sprites.
 * row_work_a to row_work_c are values of the caller that two of the handlers pass on. */
void run_entity_update_pipeline(SubMenu *menu, u32 sound_param, u32 row_work_a, u32 row_work_b, u32 row_work_c,
                                u32 *last_row, u32 *wrap_mode) {
    switch (menu->JumpOffset02) {
    case RUN_SET_FADE_MODE_IF_FADING_8127B08:
        set_fade_mode_if_active(menu);
        break;
    case RUN_SUBMENU_HANDLE_INPUT_8127B18:
        submenu_handle_input_8127B18(menu, sound_param, last_row, wrap_mode);
        break;
    case RUN_CHATBOX_COMPLETE_CUTSCENE_STEP:
        chatbox_complete_cutscene_step(menu, row_work_b, row_work_c);
        break;
    case RUN_EMAIL_MENU_SORT_MENU_INPUT_TICK_8127BE4:
        submenu_frame(sound_param, row_work_a, menu, row_work_b, row_work_c);
        break;
    default: /* past the handler table */
        break;
    }
    show_icon_sprites((Rec_show_icon_sprites_state *)menu);
    tick_field_tile_anim(menu);
    queue_object_oam_entry_sub_8127FE4(menu);
    tick_unflagged_sub_flag_slots(menu);
    run_all_update_handlers();
    update_estruct_sprites();
}

/* emailMenu_runSubStateTick_8127ACC(r2 = sound parameter, r4, r5 = menu, r6, r7) -> r9, r12 */
Next emailMenu_runSubStateTick_8127ACC(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    run_entity_update_pipeline(G(SubMenu, menu), R2, saved_r4, saved_r6, saved_r7, &R9, &R12);
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── setFadeModeIfFading_8127B08 ── */
enum { FADE_OUT_JUMP_OFFSET = 4 };

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_is_screen_fade_active_sub_8127B08(int *fade_active_out) {
    u32 result = screen_fade_active_flag();
    *fade_active_out = result != 1;
    return result;
}

/* Switch to hiding mode while the screen fade is in progress. */
void set_fade_mode_if_active(SubMenu *menu) {
    int fade_active;
    call_is_screen_fade_active_sub_8127B08(&fade_active);
    if (fade_active) {
        menu->JumpOffset02 = FADE_OUT_JUMP_OFFSET;
    }
}

Next setFadeModeIfFading_8127B08(void) {
    set_fade_mode_if_active(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_HandleInput_8127B18 ── */
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param);
void run_actor_text_script(SubMenu *actor);
void npc_render_entry_rows_body(SubMenu *menu);
u32 redraw_submenu_region(const SubMenu *submenu, u32 last_cell_offset);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);

enum {
    EXIT_SELECTION = 8,        /* selection passed when leaving the submenu */
    STEP_START_PRESSED = 0x0C, /* submenu step entered by pressing Start */
    VISIBLE_ROWS = 4,          /* entry rows shown at once */
};

/* Process B/A/Start and the held-input helper for this submenu screen. The bottom visible
 * row and the wrap mode are written only when the list cursor is handled. */
void submenu_handle_input_8127B18(SubMenu *state, u32 sound_param, u32 *last_row, u32 *wrap_mode) {
    if ((read_pressed_buttons() & JOYPAD_B) != 0) {
        submenu_confirm_exit_and_fade(EXIT_SELECTION, state, sound_param);
        return;
    }

    if ((read_pressed_buttons() & JOYPAD_A) != 0) {
        if (state->EntryCount == 0) {
            submenu_confirm_exit_and_fade(EXIT_SELECTION, state, sound_param);
            return;
        }
        run_actor_text_script(state);
        npc_render_entry_rows_body(state);
        u32 select_sound_param = redraw_submenu_region(state, sound_param);
        play_sound_effect(SOUND_MENU_SELECT, select_sound_param);
        return;
    }

    if (state->EntryCount == 0) {
        return;
    }

    if ((read_pressed_buttons() & JOYPAD_START) != 0) {
        state->JumpOffset02 = STEP_START_PRESSED;
        play_sound_effect(SOUND_MENU_SELECT, sound_param);
        anim_table_read_result first = read_anim_table_byte(0, dword_8127980);
        state->FrameCounter = first.index;
        state->TextParam = first.byte;
        return;
    }

    Joypad *joypad = eToolkit.JoypadPtr;
    MenuCursorResult cursor = adjust_menu_cursor(joypad->LowSensitivityHeld, VISIBLE_ROWS, 0, 0, (u8 *)state);
    *last_row = cursor.lastRow;
    *wrap_mode = cursor.wrap;
    if (cursor.moved != 0) {
        /* the cursor or scroll position changed: redraw the list */
        npc_render_entry_rows_body(state);
        redraw_submenu_region(state, cursor.cursor);
    }
}

Next submenu_HandleInput_8127B18(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    submenu_handle_input_8127B18(G(SubMenu, object), R2, &R9, &R12);
    R4 = saved4, R5 = object;
    R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── chatbox_completeCutsceneStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_completeCutsceneStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

void npc_render_entry_rows_body(SubMenu *menu);
u32 redraw_submenu_region(const SubMenu *submenu, u32 last_cell_offset);
SubMenu *chatbox_runVariantScript(u32 scriptIdx, u32 r4, SubMenu *chatbox);

/* chatbox_completeCutsceneStep: 08127B94-08127BE4 */

enum {
    CUTSCENE_EVENT_FLAG_MASK = 8,
    CUTSCENE_CLEAR_FLAG_BASE = 0x1D20,
    CUTSCENE_SET_FLAG_BASE = 0x1DA0,
    CUTSCENE_NEXT_STEP = 4,
    CUTSCENE_FOLLOW_UP_SCRIPT = 1,
};

/* Story event record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x18];
    u32 FlagWord; /* the event flag index is in the upper halfword */
    u8 pad_1C[4];
} CutsceneRecord;

/* Finishes a cutscene step: swaps the entry's event flags, redraws the NPC rows and
 * background, then runs the follow-up script. Returns the submenu the script runner
 * leaves current, or the given one if the cutscene flag is not set. */
SubMenu *chatbox_complete_cutscene_step(SubMenu *chatbox, u32 entry_value6, u32 entry_value7) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_completeCutsceneStep(CUTSCENE_EVENT_FLAG_MASK)) {
        return chatbox;
    }

    /* The selected entry is the sum of the two cursors. */
    u32 slot = chatbox->CursorA + chatbox->CursorB;
    const CutsceneRecord *records = (const CutsceneRecord *)dword_2027590;
    u32 flag_index = records[slot].FlagWord >> 16;

    /* Clear the old flag and set the new one, both offset by the record's index. */
    call_ClearEventFlag(CUTSCENE_CLEAR_FLAG_BASE + flag_index);
    call_SetEventFlag(CUTSCENE_SET_FLAG_BASE + flag_index);

    /* Redraw the NPC rows, then reload the background region. */
    npc_render_entry_rows_body(chatbox);
    redraw_submenu_region(chatbox, 0); /* the returned cell offset is not used here */

    /* Advance the chatbox state and run the follow-up script. */
    chatbox->JumpOffset02 = CUTSCENE_NEXT_STEP;
    return chatbox_runVariantScript(CUTSCENE_FOLLOW_UP_SCRIPT, CUTSCENE_NEXT_STEP, chatbox);
}

Next chatbox_completeCutsceneStep(void) {
    u32 kept4 = R4, kept6 = R6, kept7 = R7;
    SubMenu *submenu = chatbox_complete_cutscene_step(G(SubMenu, R5), kept6, kept7);
    R4 = kept4;
    R5 = (u32)(uintptr_t)submenu;
    R6 = kept6;
    R7 = kept7;
    RETURN_TO_CALLER();
}

/* ── emailMenu_sortMenuInputTick_8127BE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8127BE4(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FieldLockResult field_lock_apply(SubMenu *submenu);
void npc_render_entry_rows_body(SubMenu *menu);
u32 redraw_submenu_region(const SubMenu *submenu, u32 last_cell_offset);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void battleObject_animateAndQueueOam_impl(SubMenu *menu);

void draw_tile_block_2028590(void);
/* generated wrapper: email_drawSortMenuTiles_812848C calls its typed function draw_tile_block_2028590 directly (C values, no guest registers) */
static inline void call_sub_812848C(void) {
    draw_tile_block_2028590();
}

enum {
    STEP_LEAVE_SORT_MENU = 4,
    SORT_ENTRY_COUNT = 4,
    CURSOR_WRAPS = 1,
    SORT_TOGGLE_BIT = 4,
};

/* One frame of the e-mail sort menu. B or Start leaves it. A applies the
 * highlighted sort order and refreshes the field lock, the entry rows and the
 * background. Otherwise the d-pad moves the cursor. Then the menu marker is
 * queued and the sort menu tiles are drawn. Returns the values the field lock
 * produced, or the ones passed in when A was not handled. */
static FieldLockResult run_sort_menu_frame(u32 sound_param, u32 lock_param, SubMenu *submenu, u32 lock_flags, u32 row) {
    FieldLockResult lock = {lock_param, lock_flags, row};

    if (!call_IsButtonPressed_sub_8127BE4(JOYPAD_START | JOYPAD_B)) {
        /* B or Start: leave the menu without applying an order */
        submenu->JumpOffset02 = STEP_LEAVE_SORT_MENU;
        play_sound_effect(SOUND_EXIT_SUBMENU, sound_param);
    } else if (!call_IsButtonPressed_sub_8127BE4(JOYPAD_A)) {
        /* A: apply the highlighted sort order */
        play_sound_effect(SOUND_MENU_SELECT, sound_param);
        u32 order = dword_8127C54[submenu->ListRow];
        if (order != byte_2000FE0.unk_00) {
            /* new order: remember it and clear the toggle */
            byte_2000FE0.unk_00 = order;
            byte_2000FE1 = 0;
        } else {
            /* same order again: flip the toggle */
            byte_2000FE1 = byte_2000FE1 ^ SORT_TOGGLE_BIT;
        }
        lock = field_lock_apply(submenu);
        npc_render_entry_rows_body(submenu);
        redraw_submenu_region(submenu, 0);
    } else {
        /* no A/B/Start: move the cursor with the d-pad */
        Joypad *joypad = eToolkit.JoypadPtr;
        u32 held = joypad->LowSensitivityHeld;
        CursorMove moved = move_cursor_up_down(held, SORT_ENTRY_COUNT, CURSOR_WRAPS, submenu->ListRow);
        submenu->ListRow = moved.index;
    }
    battleObject_animateAndQueueOam_impl(submenu);
    call_sub_812848C();
    return lock;
}

void submenu_frame(u32 sound_param, u32 lock_param, SubMenu *submenu, u32 lock_flags, u32 row) {
    run_sort_menu_frame(sound_param, lock_param, submenu, lock_flags, row);
}

Next emailMenu_sortMenuInputTick_8127BE4(void) {
    u32 object = R5;
    FieldLockResult result = run_sort_menu_frame(R2, R4, G(SubMenu, object), R6, R7);
    R4 = result.sweepValue;
    R5 = object;
    R6 = result.sweepOffset;
    R7 = result.row;
    RETURN_TO_CALLER();
}

/* ── scene_updateClosing_8127C64 ── */
Rec_show_icon_sprites_state *show_icon_sprites(Rec_show_icon_sprites_state *state);
void tick_field_tile_anim(SubMenu *entity);
void queue_object_oam_entry_sub_8127FE4(SubMenu *object);
u32 tick_unflagged_sub_flag_slots(SubMenu *object);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 screen_fade_active_flag(void);
void reset_entity_records(void);
u32 count_matched_flags(SubMenu *menu);
u32 clear_pet_menu_data_flag(u32 clear_mask);
void exit_to_map(void);
u32 pet_menuExitToMap(void);

enum {
    SCREEN_FADE_RUNNING = 1,    /* screen fade active flag while the fade is in progress */
    SCENE_VARIANT_BIT = 1,      /* bit of the scene's mode byte that picks the exit variant */
    SCENE_END_PET_MENU_FLAG = 1 /* PET menu data flag cleared before leaving for the map */
};

/* Per-frame update of the scenario-end cutscene: run the scene's script steps
 * and the entity update handlers. While the screen fade is still running, stop
 * here and let the scene run again next frame. After that, finalize: store the
 * count of matched story flag gates in the game state and return to the map.
 * work: scene object; its mode byte selects where the count is stored and which
 *       exit routine to use.
 * work_address: the same object, for the steps that take its address. */
void run_closing_scene(SubMenu *work, SubMenu *work_address) {
    show_icon_sprites((Rec_show_icon_sprites_state *)work);
    tick_field_tile_anim(work_address);
    queue_object_oam_entry_sub_8127FE4(work_address);
    tick_unflagged_sub_flag_slots(work_address);
    run_all_update_handlers();
    update_estruct_sprites();

    if (screen_fade_active_flag() == SCREEN_FADE_RUNNING) {
        return; /* keep the scene running */
    }

    reset_entity_records();
    u32 exit_value = count_matched_flags(work);

    GameState *game_state = eToolkit.GameStatePtr;

    /* the variant bit picks a word store or a byte store into the game state */
    if (work->YesNoCursor & SCENE_VARIANT_BIT) {
        game_state->Unk_78 = exit_value;
    } else {
        game_state->SeenListEntryCount = exit_value;
    }

    /* the mode byte is read again after the store */
    if (work->YesNoCursor & SCENE_VARIANT_BIT) {
        clear_pet_menu_data_flag(SCENE_END_PET_MENU_FLAG);
        exit_to_map();
    } else {
        pet_menuExitToMap();
    }
}

/* scene_updateClosing_8127C64: run the closing scene, keeping the registers the
 * original preserves. */
Next scene_updateClosing_8127C64(void) {
    u32 object = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    run_closing_scene(G(SubMenu, object), G(SubMenu, object));
    R5 = object, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_setupSceneTiles_8127CB8 ── */
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_decompress_text_table(u32 table, u8 *text_dest, u32 *decomp_buf) {
    decompress_navi_graphic(G(u32, table), text_dest, decomp_buf);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_bg_tiles(u32 j, u32 i, u32 block, u32 tile_ids, u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, block, G(u16, tile_ids), j_size, i_size);
}

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

enum {
    SOURCE_TABLE_WORDS_battle_setupSceneTiles_8127CB8 =
        12,                     /* three source entries: key, table index, destination, size */
    COPIED_WORDS_PER_ENTRY = 2, /* destination and size go into the descriptor unchanged */
    SCENE_TILE_BLOCK = 1,
    SCENE_GRID_WIDTH = 30,
    SCENE_GRID_HEIGHT = 20
};

/* Build the descriptor list at eDecompInitRefsBuffer from the 3-entry source table,
 * then decompress scene data and blit background tiles for the current battle.
 * Bit 0 of the submenu byte YesNoCursor selects which tile-set variant is used. */
void setup_battle_scene_tiles(SubMenu *submenu) {
    u32 variant_flag = submenu->YesNoCursor;

    /* build the descriptor list (3 words per source entry + null terminator) */
    u32 src = 0;
    u32 dest = 0;
    while (src < SOURCE_TABLE_WORDS_battle_setupSceneTiles_8127CB8) {
        /* first two words: look up the source pointer of the descriptor */
        u32 key = off_8127DB8[src++];
        u32 table_index = off_8127DB8[src++];
        KeyLookup lookup = find_key_entry(key, table_index, A_eDecompInitRefsBuffer, A_off_8127DB8,
                                          dest * sizeof(*eDecompInitRefsBuffer), src * sizeof(*off_8127DB8));
        eDecompInitRefsBuffer[dest++] = lookup.value;

        /* next two words: copy verbatim (destination and size) */
        for (u32 word = 0; word < COPIED_WORDS_PER_ENTRY; word++) {
            eDecompInitRefsBuffer[dest++] = off_8127DB8[src++];
        }
    }
    eDecompInitRefsBuffer[dest] = 0; /* null-terminate the descriptor list */

    /* decompress the looked-up data, then the main scene data.
     * The last two arguments of process_copy_list only feed its leftover results, which are not used here. */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)byte_8127DF0);

    /* pick the variant-specific tile-set list based on flag bit 0 */
    process_copy_list((variant_flag & 1) != 0 ? dword_8127D98 : off_8127D78);

    /* decompress the per-navi tile grid into script RAM */
    call_decompress_text_table(A_byte_8127D38, eTextScript201BA00, (u32 *)eDecompBuffer2013A00);

    /* blit the 30x20 tile grid into VRAM using the selected tile-ID array */
    u32 tile_ids = ((variant_flag & 1) != 0) ? A_eBattleSceneTileIds : A_unk_201C200;
    call_copy_bg_tiles(0, 0, SCENE_TILE_BLOCK, tile_ids, SCENE_GRID_WIDTH, SCENE_GRID_HEIGHT);
}

/* battle_setupSceneTiles_8127CB8(r4, r5 = submenu, r6, r7, r10, lr) -> preserves r4-r7 */
Next battle_setupSceneTiles_8127CB8(void) {
    setup_battle_scene_tiles(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── npc_runFlagConditionalText ── */
u32 count_matched_flags(SubMenu *menu);
SubMenu *chatbox_runVariantScript(u32 scriptIdx, u32 r4, SubMenu *chatbox);

/* Which of the NPC's three chatbox text variants to run */
enum { TEXT_VARIANT_COUNT_DIFFERS = 0, TEXT_VARIANT_COUNT_MATCHES = 1, TEXT_VARIANT_NO_FLAG_LIST = 2 };

/* npc_runFlagConditionalText (0x08127E9C).
 * If the NPC has no story-flag list (the halfword at +0x1E is zero), runs text variant 2.
 * Otherwise counts the matched story-flag gates and compares the count with the game-state
 * value selected by bit 0 of the NPC's flag byte (+0xD): variant 1 when equal, 0 when not.
 * After starting the chatbox script, clears the NPC's byte at +2.
 * Returns the object pointer that the chatbox script runner hands back. */
SubMenu *npc_run_flag_text(SubMenu *npc) {
    u32 variant;
    SubMenu *chatbox;

    if (npc->EntryCount == 0) {
        variant = TEXT_VARIANT_NO_FLAG_LIST;
    } else {
        u32 matchedCount = count_matched_flags(npc);
        GameState *gameState = eToolkit.GameStatePtr;
        u32 expectedCount;

        if (npc->YesNoCursor & 1) {
            expectedCount = gameState->Unk_78;
        } else {
            expectedCount = gameState->SeenListEntryCount;
        }

        variant = (matchedCount == expectedCount) ? TEXT_VARIANT_COUNT_MATCHES : TEXT_VARIANT_COUNT_DIFFERS;
    }

    chatbox = chatbox_runVariantScript(variant, variant, npc);
    chatbox->JumpOffset02 = 0;

    return chatbox;
}

Next npc_runFlagConditionalText(void) {
    u32 callerValue = R4;
    R5 = (u32)(uintptr_t)npc_run_flag_text(G(SubMenu, R5));
    R4 = callerValue;
    RETURN_TO_CALLER();
}

/* ── chatbox_runVariantScript_8127ED4 ── */
u32 run_chatbox_script_and_load_graphics(u16 *archive, u32 script_idx, u32 palette_flag);
u32 run_script_from_top(u32 archive, u32 script_index);

enum {
    VARIANT_SCRIPT_FLAG = 1,    /* bit of the chatbox's flags byte that selects the second script set */
    VARIANT_SCRIPT_OFFSET = 0xA /* index distance from a script to its variant */
};

/* chatbox_runVariantScript_8127ED4: runs one text script from the eTextScript201BA00 archive.
 * Bit 0 of the chatbox's flags byte (+0xD) selects the second script set, whose index is offset by 0xA.
 * The second argument is not read here. Returns the chatbox pointer. */
SubMenu *chatbox_runVariantScript(u32 scriptIdx, u32 step, SubMenu *chatbox) {
    (void)step;

    if (chatbox->YesNoCursor & VARIANT_SCRIPT_FLAG) {
        run_chatbox_script_and_load_graphics((u16 *)eTextScript201BA00, scriptIdx + VARIANT_SCRIPT_OFFSET, TRUE);
    } else {
        run_script_from_top(A_eTextScript201BA00, scriptIdx);
    }
    return chatbox;
}

/* chatbox_runVariantScript_8127ED4: r0 = script index, r4 and r5 as on entry -> r5 */
Next chatbox_runVariantScript_8127ED4(void) {
    R5 = (u32)(uintptr_t)chatbox_runVariantScript(R0, R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── story_countMatchedFlagGates_8127EF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_8127EF4(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

#define FLAG_LO_BASE 0x1CA0u
#define FLAG_HI_BASE 0x1D20u
#define FLAG_TABLE   byte_812851C

enum {
    FLAG_GATE_ENTRY_SIZE = 4, /* bytes per flag pair in the gate table */
    FLAG_GATE_SIDE_BIT = 0x80 /* entry bit compared with the menu's yes/no choice */
};

/* Count the story event flag pairs (lo/hi) in [0x1CA0, 0x1D20) where both flags are
 * set and the gate table entry's side bit matches the low bit of the menu's yes/no cursor. */
u32 count_matched_flags(SubMenu *menu) {
    u32 count = 0;
    for (u32 idx = 0; idx < (FLAG_HI_BASE - FLAG_LO_BASE); idx++) {
        if (call_TestEventFlag_sub_8127EF4(FLAG_LO_BASE + idx)) {
            continue;
        }
        if (call_TestEventFlag_sub_8127EF4(FLAG_HI_BASE + idx)) {
            continue;
        }

        u8 gate_byte = FLAG_TABLE[idx * FLAG_GATE_ENTRY_SIZE];
        u8 cursor = menu->YesNoCursor;

        bool gate_side = (gate_byte & FLAG_GATE_SIDE_BIT) != 0;
        bool cursor_side = (cursor & 1) != 0;

        if (gate_side == cursor_side) {
            count++;
        }
    }
    return count;
}

/* story_countMatchedFlagGates_8127EF4(submenu) -> matched count */
Next story_countMatchedFlagGates_8127EF4(void) {
    R0 = count_matched_flags(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── fieldEntityTileAnimTick_8127F54 ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

enum {
    TILE_ANIM_STATE_HIDDEN = 0x0C,
    TILE_ANIM_Y_COORD = 0xE0000,           /* screen Y, in the upper half of the OAM coordinates */
    TILE_ANIM_COLUMN_WIDTH = 0x10,         /* pixels per column */
    TILE_ANIM_FIRST_COLUMN_X = 0x18,       /* screen X of column 0 */
    TILE_ANIM_OAM_PACKED = 0x20003,        /* packed OAM argument of the tile sprite */
    TILE_ANIM_OAM_EXTRA_ATTR = 0x40000000, /* extra OAM attribute bits */
};

/* Per-frame update of an animated field tile entity: queue its current frame
 * for drawing, then count down the frame timer and advance the animation when
 * it expires. Inactive entities and those in the hidden state are skipped.
 * The entity lives in submenu memory; as used here:
 *   NextIndex = in-use flag, JumpOffset02 = state, CursorA = column,
 *   SubStateOffset = animation frame, PaletteStep = ticks left on the frame. */
void tick_field_tile_anim(SubMenu *entity) {

    SubMenu *tile = entity;
    if (tile->NextIndex == 0) {
        return;
    }
    if (tile->JumpOffset02 == TILE_ANIM_STATE_HIDDEN) {
        return;
    }

    u32 coords = TILE_ANIM_Y_COORD | (tile->CursorA * TILE_ANIM_COLUMN_WIDTH + TILE_ANIM_FIRST_COLUMN_X);
    u32 unused_leftover;
    u32 next_frame = queue_oam_from_table_row(coords, TILE_ANIM_OAM_PACKED, tile->SubStateOffset, byte_8127978,
                                              TILE_ANIM_OAM_EXTRA_ATTR, &unused_leftover);

    if (--tile->PaletteStep != 0) {
        return;
    }

    /* Frame expired: fetch the next (frame, duration) pair. */
    anim_table_read_result next = read_anim_table_byte(next_frame, dword_8127980);
    tile->SubStateOffset = next.index;
    tile->PaletteStep = next.byte;
}

/* fieldEntityTileAnimTick_8127F54(r5 = entity) -> r5 (unchanged) */
Next fieldEntityTileAnimTick_8127F54(void) {
    u32 saved_r4 = R4; /* the original pushes and pops r4 */
    tick_field_tile_anim(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_animateAndQueueOam ── */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam
call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_animateAndQueueOam(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam){result.index,
                                                                                                     result.byte};
}

u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

enum {
    SPRITE_X_BITS = 0x420000,      /* screen X position, in the upper half of the OAM coordinates */
    LIST_ROW_HEIGHT = 0x10,        /* pixels between list rows */
    FIRST_ROW_Y = 0x18,            /* screen Y of list row 0 */
    SPRITE_QUEUE_PACKED_ARG = 3,   /* `packed` argument this sprite is queued with */
    SPRITE_EXTRA_ATTR = 0x40000000 /* extra OAM attribute bits for this sprite */
};

/* Queue the current animation frame of the sprite on the selected list row as OAM,
 * then tick its frame timer. When the timer runs out, advance to the next entry of
 * the animation table. */
void battleObject_animateAndQueueOam_impl(SubMenu *menu) {
    u32 coords = SPRITE_X_BITS | (menu->ListRow * LIST_ROW_HEIGHT + FIRST_ROW_Y);
    u32 unused_leftover;

    u32 next_row = queue_oam_from_table_row(coords, SPRITE_QUEUE_PACKED_ARG, menu->FrameCounter, byte_8127978,
                                            SPRITE_EXTRA_ATTR, &unused_leftover);

    /* byte timer: a stored 0 wraps to 0xFF and does not count as expired */
    if (--menu->TextParam == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_animateAndQueueOam(next_row, dword_8127980);
        menu->FrameCounter = next.index; /* new animation frame index */
        menu->TextParam = next.byte;     /* new frame duration */
    }
}

/* battleObject_animateAndQueueOam(r5 = submenu); r4 is preserved */
Next battleObject_animateAndQueueOam(void) {
    u32 savedR4 = R4;
    battleObject_animateAndQueueOam_impl(G(SubMenu, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamFromHalfwords1E24_8127FE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);
/* generated wrapper: object_computeAndQueueOamEntry_811FA98 calls its typed function compute_and_queue_oam_entry directly (C values, no guest registers) */
static inline void call_object_computeAndQueueOamEntry_811FA98_sub_8127FE4(u32 attr01, u32 packed, u32 layer, u32 scale,
                                                                           u32 origin, u32 attr2Base, u32 numerator) {
    compute_and_queue_oam_entry(attr01, packed, layer, scale, origin, attr2Base, numerator);
}

/* The submenu's scrollbar thumb: its sprite, and the list and track sizes that place it. */
enum {
    SCROLLBAR_OAM_ATTR01 = 0xE10014,
    SCROLLBAR_OAM_PACKED = 0x20002,
    SCROLLBAR_VISIBLE_ENTRIES_sprite_queueOamFromHalfwords1E24_8127FE4 = 4,
    SCROLLBAR_OAM_ATTR2 = 0x30CA4C,
    SCROLLBAR_TRACK_LENGTH = 0x35
};

/* Queue the scrollbar thumb, positioned from the list's length and scroll position. */
void queue_object_oam_entry_sub_8127FE4(SubMenu *object) {
    SubMenu *submenu = object;
    u32 entry_count = submenu->EntryCount;
    u32 scroll_position = submenu->CursorB;

    call_object_computeAndQueueOamEntry_811FA98_sub_8127FE4(
        SCROLLBAR_OAM_ATTR01, SCROLLBAR_OAM_PACKED, entry_count, scroll_position,
        SCROLLBAR_VISIBLE_ENTRIES_sprite_queueOamFromHalfwords1E24_8127FE4, SCROLLBAR_OAM_ATTR2,
        SCROLLBAR_TRACK_LENGTH);
}

/* sprite_queueOamFromHalfwords1E24_8127FE4(r5 = object); r5 is left unchanged */
Next sprite_queueOamFromHalfwords1E24_8127FE4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the original pushes and pops r4, r6, r7 */
    queue_object_oam_entry_sub_8127FE4(G(SubMenu, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_renderEntryRows ── */
u32 build_npc_entry_table(u32 tile, u32 count, SubMenu *context);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    VISIBLE_REQUESTS = 4,
    REQUEST_FIRST_TILE = 0x201,
    REQUEST_ROW_BYTES = 0x5C0, /* of the tiles of one row, both in the buffer and in video memory */
    REQUEST_TITLE_VRAM = 0x06004020,
    REQUEST_TITLE_TILES = 11,
    REQUEST_CLIENT_VRAM = 0x06004320,
    REQUEST_CLIENT_TILES = 8,
    REQUEST_NUMBER_VRAM = 0x06004560,
    REQUEST_NUMBER_TILES = 2,
    REQUEST_NUMBER_TEXT = 3
};

/* An entry of the request list; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x10];
    u8 ClientText; /* 0x10 */
    u8 pad_11[3];
    u8 TitleText; /* 0x14 */
    u8 pad_15[9];
    u16 Number; /* 0x1E */
} RequestEntry;

/* Write one text of a row into its buffer and to video memory. */
static void render_request_text(u32 archive, u32 text, u32 buffer, u32 vram, u32 width) {
    render_text_entry((u16 *)(uintptr_t)archive, text, buffer, vram, width, 1, A_textFontGlyphTiles_86A5D60, 0);
}

/* Draw the visible rows of the request list: the title, the client and the number of each. */
void npc_render_entry_rows_body(SubMenu *menu) {
    const RequestEntry *entries = (const RequestEntry *)(uintptr_t)A_dword_2027590;
    u32 rows = menu->EntryCount < VISIBLE_REQUESTS ? menu->EntryCount : VISIBLE_REQUESTS;

    build_npc_entry_table(REQUEST_FIRST_TILE, rows, menu);

    for (u32 row = 0; row < rows; row++) {
        const RequestEntry *entry = &entries[menu->CursorB + row];
        u32 offset = row * REQUEST_ROW_BYTES;

        render_request_text(A_unk_2025700, entry->TitleText, A_byte_2017A20 + offset, REQUEST_TITLE_VRAM + offset,
                            REQUEST_TITLE_TILES);
        render_request_text(A_unk_2025700, entry->ClientText, A_unk_2017D20 + offset, REQUEST_CLIENT_VRAM + offset,
                            REQUEST_CLIENT_TILES);
        eToolkit.Unk200a220_Ptr->Unk_08 = entry->Number; /* the text below shows this number */
        render_request_text(A_eTextScript201BA00, REQUEST_NUMBER_TEXT, A_npcEntryRowNameBuffers + offset,
                            REQUEST_NUMBER_VRAM + offset, REQUEST_NUMBER_TILES);
    }
}

/* npc_renderEntryRows(r5 = request menu) */
Next npc_renderEntryRows(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    npc_render_entry_rows_body(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── buildNpcEntryEventTable_81280DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

u32 npc_value_if_entry_flag_set(u32 value, SubMenu *object, u32 index);
/* generated wrapper: npc_checkEntryEventFlagOrHidden_812818C calls its typed function npc_value_if_entry_flag_set directly (C values, no guest registers) */
static inline u32 call_npc_checkEntryEventFlagOrHidden_812818C(u32 value, u32 index, SubMenu *object) {
    return npc_value_if_entry_flag_set(value, object, index);
}

enum {
    NPC_TABLE_BYTES = 0x170, /* four entries */
    NPC_ENTRY_BYTES = 0x5C,  /* two rows of 23 tilemap cells */
    NPC_ROW_BYTES = 0x2E,
    CELL_BYTES = 2,          /* one 16-bit tilemap cell */
    TILES_PER_TALL_CELL = 2, /* a two-tile-high cell uses two consecutive tiles */
    BLANK_COLUMN_TILES = 2,  /* the blank column between spans skips its two tiles */

    NPC_NAME_COLUMN = 0,
    NPC_NAME_WIDTH = 11,
    NPC_MIDDLE_COLUMN = 12,
    NPC_MIDDLE_WIDTH = 8,
    NPC_LAST_COLUMN = 21,
    NPC_LAST_WIDTH = 2,

    NPC_TEXT_PALETTE = 7,
    NPC_TEXT_ATTR = NPC_TEXT_PALETTE << 12, /* tilemap palette 7 */
    NPC_MIDDLE_ATTR = 0x9000                /* tilemap palette 9 */
};

/* Store a 16-bit tilemap cell at a byte offset into the NPC table, low byte first. */
static void store_cell(u32 offset, u32 value) {
    unk_2026700[offset] = value & 0xFF;
    unk_2026700[offset + 1] = (value >> 8) & 0xFF;
}

/* Fill a run of two-tile-high cells with consecutive tiles (even tile on the top
 * row, the next one below it). Returns the first tile after the run. */
static u32 write_tall_cells(u32 entry, u32 column, u32 width, u32 tile, u32 attr) {
    for (u32 i = 0; i < width; i++) {
        u32 offset = entry + (column + i) * CELL_BYTES;
        u32 top = tile | attr;

        store_cell(offset, top);
        store_cell(offset + NPC_ROW_BYTES, top + 1);
        tile += TILES_PER_TALL_CELL;
    }
    return tile;
}

/* Clear the NPC entry tilemap table, then lay out the tiles of each entry.
 * The first span's attribute depends on the entry's event flag / hidden state.
 * Returns the value the original leaves in r2. */
u32 build_npc_entry_table(u32 tile, u32 count, SubMenu *context) {
    call_ZeroFillByByte(unk_2026700, NPC_TABLE_BYTES);
    if (count == 0) {
        return NPC_TEXT_PALETTE; /* r2 still holds the palette number */
    }

    s32 index = 0;
    do {
        u32 entry = index * NPC_ENTRY_BYTES;
        u32 nameAttr = call_npc_checkEntryEventFlagOrHidden_812818C(NPC_TEXT_ATTR, index, context);

        tile = write_tall_cells(entry, NPC_NAME_COLUMN, NPC_NAME_WIDTH, tile, nameAttr);
        tile += BLANK_COLUMN_TILES;
        tile = write_tall_cells(entry, NPC_MIDDLE_COLUMN, NPC_MIDDLE_WIDTH, tile, NPC_MIDDLE_ATTR);
        tile += BLANK_COLUMN_TILES;
        tile = write_tall_cells(entry, NPC_LAST_COLUMN, NPC_LAST_WIDTH, tile, NPC_TEXT_ATTR);

        index++;
    } while (index < (s32)count);

    return NPC_TEXT_ATTR;
}

/* buildNpcEntryEventTable_81280DC(r0 = first tile, r1 = entry count, r5) -> r2 */
Next buildNpcEntryEventTable_81280DC(void) {
    u32 count = R1;
    R2 = build_npc_entry_table(R0, count, G(SubMenu, R5));
    R1 = count; /* r1 is preserved for the caller */
    RETURN_TO_CALLER();
}

/* ── npc_checkEntryEventFlagOrHidden_812818C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_npc_checkEntryEventFlagOrHidden_812818C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* npc_checkEntryEventFlagOrHidden_812818C: 0812818C-081281C0 THUMB (bn6f)
 * Returns `value` if the NPC entry's event flag is set, else 0x8000 (hidden).
 * The flag id comes from a 0x20-byte record in the table dword_2027590,
 * indexed by the object's CursorB plus `index`.
 * The flag test does not touch the caller's registers, so only r2 is written back. */

/* Entry records are 0x20 bytes (8 dwords); the event flag is the dword at +0x18. */
enum {
    ENTRY_RECORD_DWORDS = 0x20 / 4,
    ENTRY_FLAG_DWORD = 0x18 / 4,
};

#define ENTRY_EVENT_FLAG_BASE 0x1D20 /* event flag ids for NPC entries start here */
#define NPC_HIDDEN_VALUE      0x8000 /* returned when the entry's flag is clear */

/* Event flag id for entry `index` of an object: upper half-word of its record, plus the base. */
static u32 npc_entry_event_flag(SubMenu *object, u32 index) {
    u32 slot = object->CursorB + index;
    u32 flag_word = slot * ENTRY_RECORD_DWORDS + ENTRY_FLAG_DWORD;
    return (dword_2027590[flag_word] >> 16) + ENTRY_EVENT_FLAG_BASE;
}

/* Returns NPC_HIDDEN_VALUE when the flag is clear, else `value` unchanged. */
u32 npc_value_if_entry_flag_set(u32 value, SubMenu *object, u32 index) {
    u32 flag = npc_entry_event_flag(object, index);
    /* TestEventFlag: Z is set when the flag is clear */
    if (call_TestEventFlag_npc_checkEntryEventFlagOrHidden_812818C(flag)) {
        return NPC_HIDDEN_VALUE;
    }
    return value;
}

Next npc_checkEntryEventFlagOrHidden_812818C(void) {
    R2 = npc_value_if_entry_flag_set(R2, G(SubMenu, R5), R3);
    RETURN_TO_CALLER();
}

/* ── bg_ReloadBackgroundRegion_5_3_81281C0 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    REGION_START_COLUMN = 5,
    REGION_START_ROW = 3,
    REGION_TILE_BLOCK = 2,
    REGION_WIDTH_TILES = 0x17,
    REGION_HEIGHT_TILES = 8
};

/* Redraws a 23x8 tile region of one background tile block from the tile id table
 * at unk_2026700, only when the submenu's entry count is non-zero.
 * Returns the offset of the last cell the copy visited, or last_cell_offset
 * unchanged when there is nothing to redraw. */
u32 redraw_submenu_region(const SubMenu *submenu, u32 last_cell_offset) {
    if (submenu->EntryCount == 0) { /* nothing to reload */
        return last_cell_offset;
    }

    CopyTilesResult copy = copy_background_tile_block(REGION_START_COLUMN, REGION_START_ROW, REGION_TILE_BLOCK,
                                                      (u16 *)unk_2026700, REGION_WIDTH_TILES, REGION_HEIGHT_TILES);
    return copy.offset;
}

/* bg_ReloadBackgroundRegion_5_3_81281C0(r5 = object) -> r2, r4, r5 */
Next bg_ReloadBackgroundRegion_5_3_81281C0(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    R2 = redraw_submenu_region(G(SubMenu, object), R2);
    R4 = entry_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_drawIconSprites_81281E0 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    MAX_ICONS = 4,
    ICON_RECORD_WORDS = 8, /* each icon record is 0x20 bytes */
    ICON_TILE_FLAG = 0x80, /* bit of the record's tile number that is not part of it */
    ICON_BASE_TILE = 0x210,
    ICON_ATTR01_SIZE = 0x40000000, /* OBJ size bits of attr1 */
    ICON_PALETTE = 0xA,
    ICON_PRIORITY = 2,
    ICON_ATTR2_BASE = (ICON_PALETTE << 12) | (ICON_PRIORITY << 10),
    ICON_OAM_LAYER = 0,
    ICON_OAM_ORDER = 2
};

/* Queue up to four icon sprites.
 * The state holds the number of icons (0 draws nothing, more than four is clamped)
 * and the index of the first icon's record; the index is re-read for every icon.
 * Screen positions come from the byte_8128250 ROM table, the tile number from
 * the high halfword of the record's first word. */
Rec_show_icon_sprites_state *show_icon_sprites(Rec_show_icon_sprites_state *state) {
    u32 count = state->unk_1E;
    if (count == 0) {
        return state;
    }
    if (count > MAX_ICONS) {
        count = MAX_ICONS;
    }

    for (u32 i = 0; i < count; i++) {
        /* packed on-screen position of this icon (two halfwords in ROM) */
        const Rec_byte_8128250 *position = &byte_8128250[i];
        u32 packedPosition = (position->unk_00 << 16) | position->unk_02;

        u32 recordWord = dword_2027590[(state->unk_24 + i) * ICON_RECORD_WORDS];
        u32 tile = ICON_BASE_TILE + (((recordWord >> 16) & ~ICON_TILE_FLAG) << 2);

        queue_sprite_oam_entry(ICON_ATTR01_SIZE | packedPosition, ICON_ATTR2_BASE | tile, ICON_OAM_LAYER,
                               ICON_OAM_ORDER);
    }

    return state;
}

/* battleObject_drawIconSprites_81281E0(r5 = state ptr) -> r5 (unchanged) */
Next battleObject_drawIconSprites_81281E0(void) {
    R5 = (u32)(uintptr_t)show_icon_sprites(G(Rec_show_icon_sprites_state, R5));
    RETURN_TO_CALLER();
}

/* ── palette_fillBufferWithFadeByte_8128260 ── */
u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);

enum { PALETTE_FADE_BUFFER_HALFWORDS = 0x100 };

/* Fill the palette fade buffer (256 halfwords) with the current fade byte,
 * placed in the high byte of each halfword. */
void fill_palette_fade_buffer(void) {
    u32 fade_byte = byte_812798A; /* Fade byte constant in ROM */
    u32 fill_value = fade_byte << 8;

    fill_halfwords_HalfwordFill(A_unk_2026870, PALETTE_FADE_BUFFER_HALFWORDS, fill_value);
}

/* palette_fillBufferWithFadeByte_8128260: no inputs used, no outputs.
 * Clobbers: nz c v r0 r1 r2 lr. Preserves: r3. */
Next palette_fillBufferWithFadeByte_8128260(void) {
    u32 saved_r3 = R3;
    fill_palette_fade_buffer();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── battle_checkSubFlags_8128280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_checkSubFlags_8128280(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

void tick_oam_anim_slot(u32 slot);
/* generated wrapper: battleObject_tickOamSubFlagAnimSlot_81282C0 calls its typed function tick_oam_anim_slot directly (C values, no guest registers) */
static inline void call_battleObject_tickOamSubFlagAnimSlot_81282C0(u32 slot) {
    tick_oam_anim_slot(slot);
}

enum {
    SUB_FLAG_EVENT_BASE = 0x1DA0, /* first event flag used for slot sub-flags */
    SUB_FLAG_MAX_SLOTS = 4
};

/* One entry of the slot table at dword_2027590; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x18];
    u32 SubFlagWord; /* the slot's sub-flag id is the high half */
    u8 pad_1C[4];
} SubFlagSlot;

/* Tick each of the object's sub-flag animation slots (at most 4) whose event
 * flag is not set. Returns the object address, which is left unchanged. */
u32 tick_unflagged_sub_flag_slots(SubMenu *object) {
    const SubMenu *menu = object;
    const SubFlagSlot *slots = (const SubFlagSlot *)dword_2027590;
    u32 first_slot = menu->CursorB;
    u32 slot_count = menu->EntryCount;

    for (u32 i = 0; i < SUB_FLAG_MAX_SLOTS && i < slot_count; i++) {
        u32 sub_flag = slots[first_slot + i].SubFlagWord >> 16;

        /* true means the event flag is clear */
        if (call_TestEventFlag_battle_checkSubFlags_8128280(sub_flag + SUB_FLAG_EVENT_BASE)) {
            call_battleObject_tickOamSubFlagAnimSlot_81282C0(i);
        }
    }
    return (uintptr_t)object;
}

/* battle_checkSubFlags_8128280(r5 = battle object) -> r5 */
Next battle_checkSubFlags_8128280(void) {
    R5 = tick_unflagged_sub_flag_slots(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickOamSubFlagAnimSlot_81282C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline u32 call_battleObject_queueOamFromTableRow_811FAF4_battleObject_tickOamSubFlagAnimSlot_81282C0(
    u32 coords, u32 packed, u32 row, u32 table, u32 extra_attr) {
    u32 left_r1 = packed;
    u32 result = queue_oam_from_table_row(coords, packed, row, G(u16, table), extra_attr, &left_r1);
    return result;
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0
call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_tickOamSubFlagAnimSlot_81282C0(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0){
        result.index, result.byte};
}

/* Placement of each slot's sprite: all share one high halfword, and the low
 * halfword steps by 0x10 per slot. */
#define SLOT_POS_HIGH     0x17
#define SLOT_POS_LOW_BASE 0x17
#define SLOT_POS_SPACING  0x10

/* OAM arguments shared by every slot's sprite. */
#define SLOT_OAM_PACKED_ATTR 0x10002
#define SLOT_OAM_EXTRA_ATTR  0x4000

/* Draw the slot's current animation frame, then count down its timer and move to
 * the next frame when it runs out. */
void tick_oam_anim_slot(u32 slot) {
    Rec_unk_2026870 *state = &unk_2026870[slot];
    u32 frame = state->unk_00;
    u32 position = (SLOT_POS_HIGH << 16) | (SLOT_POS_LOW_BASE + SLOT_POS_SPACING * slot);

    u32 queue_result = call_battleObject_queueOamFromTableRow_811FAF4_battleObject_tickOamSubFlagAnimSlot_81282C0(
        position, SLOT_OAM_PACKED_ATTR, frame, A_byte_8127984, SLOT_OAM_EXTRA_ATTR);

    if (--state->unk_01 != 0) {
        return;
    }

    /* The advance routine takes the queue call's result and returns the new frame and duration. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0 next =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_tickOamSubFlagAnimSlot_81282C0(queue_result,
                                                                                                     &byte_812798A);
    state->unk_00 = next.index;
    state->unk_01 = next.byte;
}

/* battleObject_tickOamSubFlagAnimSlot_81282C0(r0 = slot); r4, r5 and r7 are kept for the caller */
Next battleObject_tickOamSubFlagAnimSlot_81282C0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    tick_oam_anim_slot(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_playActorTextScript_8128318 ── */
void chatbox_run_script_and_refresh(u16 *archive, u32 scriptIdx, bool useVariantB);
void run_chatbox_script_without_flag(u16 *archive, u32 script_index);

enum {
    SCRIPT_ENTRY_WORDS = 8,       /* each dword_2027590 entry is 0x20 bytes */
    SCRIPT_ENTRY_SCRIPT_WORD = 6, /* the word at 0x18: script index (low half), parameter (high half) */
    ACTOR_STATE_SCRIPT_DONE = 8
};

/* Play the text script of the entry picked by the actor's two cursors, then mark the actor as done.
 * Bit 0 of the actor's yes/no cursor byte selects the chatbox runner. */
void run_actor_text_script(SubMenu *actor) {
    u32 entry = actor->CursorA + actor->CursorB;
    u32 entry_word = dword_2027590[entry * SCRIPT_ENTRY_WORDS + SCRIPT_ENTRY_SCRIPT_WORD];
    u32 script_index = entry_word & 0xFFFF;
    u32 script_param = entry_word >> 16;

    if (actor->YesNoCursor & 1) {
        chatbox_run_script_and_refresh(eTextScript201C700, script_index, script_param != 0);
    } else {
        run_chatbox_script_without_flag(eTextScript201C700, script_index);
    }

    actor->JumpOffset02 = ACTOR_STATE_SCRIPT_DONE;
}

/* battleObject_playActorTextScript_8128318: inputs r5 (actor); outputs r4 r5 r6 r7 (all kept) */
Next battleObject_playActorTextScript_8128318(void) {
    u32 saved = R4;
    u32 actor = R5;
    run_actor_text_script(G(SubMenu, actor));
    R4 = saved;
    R5 = actor;
    RETURN_TO_CALLER();
}

/* ── testStateByte0DBit0_8128354 ── */
/*
 * testStateByte0DBit0_8128354: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08128354-0812835C
 * THUMB, bn6f asm33.s:10880). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8128354_typed) */
static Next L_testStateByte0DBit0_8128354(void) {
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
    /* 08128354: mov r1, #1 */
    r1 = 1;
    /* 08128356: ldrb r0, [r5,#0xd] */
    r0 = LD8(r5 + 0xD);
    /* 08128358: tst r0, r1 */
    /* 0812835A: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8128354_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_testStateByte0DBit0_8128354);
    LR = return_address;
}

/*
 * testStateByte0DBit0_8128354(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next testStateByte0DBit0_8128354(void) {
    sub_8128354_typed(R5);
    return DONE;
}

/* ── get_latestSetFlagFromList ── */
/*
 * get_latestSetFlagFromList: Scans a stored list of event-flag IDs from the end backwards for the highest one
 * that is set, and writes the found index split into two fields of the caller's struct.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812835C-081283A0
 * THUMB, bn6f asm33.s:10892). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_latestSetFlagFromList_typed) */
static Next L_get_latestSetFlagFromList(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0812835C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0812835E: ldrh r4, [r5,#0x1e] */
    r4 = LD16(r5 + 0x1E);
    /* 08128360: sub r4, #1 */
    r4 = r4 - 1;
    /* 08128362: ldr r6, off_812839C // =byte_2006530 */
    r6 = A_byte_2006530;
L_08128364:;
    /* 08128364: ldrb r0, [r6,r4] */
    r0 = LD8(r6 + r4);
    /* 08128366: ldr r1, dword_8128398 // =0x1d20 */
    r1 = 0x1D20;
    /* 08128368: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0812836A: mov r0, r0 */
    r0 = r0;
    /* 0812836C: bl TestEventFlag // (flag: u16) -> !zf */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x8128370 | 1u;
        CALL_LEAF(TestEventFlag, 0x8128370);
        SYNC_CHECK(0x8128370, R4, R5, R6);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8128370);
    }
    /* 08128370: bne loc_812837E */
    if (COND_NE) {
        goto L_0812837E;
    }
    /* 08128372: sub r4, #1 */
    {
        u32 a = r4, b = 1;
        r4 = a - b;
        if ((s32)a > (s32)b) {
            goto L_08128364;
        }
    }
    /* 08128374: bgt loc_8128364 */
    /* 08128376: mov r0, #0 */
    r0 = 0;
    /* 08128378: strh r0, [r5,#0x20] */
    ST16(r5 + 0x20, r0);
    /* 0812837A: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 0812837C: b locret_8128394 */
    goto L_08128394;
L_0812837E:;
    /* 0812837E: cmp r4, #4 */
    if ((s32)r4 > (s32)4) {
        goto L_0812838A;
    }
    /* 08128380: bgt loc_812838A */
    /* 08128382: strh r4, [r5,#0x20] */
    ST16(r5 + 0x20, r4);
    /* 08128384: mov r0, #0 */
    r0 = 0;
    /* 08128386: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 08128388: b locret_8128394 */
    goto L_08128394;
L_0812838A:;
    /* 0812838A: add r4, #1 */
    r4 = r4 + 1;
    /* 0812838C: sub r4, #5 */
    r4 = r4 - 5;
    /* 0812838E: strh r4, [r5,#0x24] */
    ST16(r5 + 0x24, r4);
    /* 08128390: mov r0, #4 */
    r0 = 4;
    /* 08128392: strh r0, [r5,#0x20] */
    ST16(r5 + 0x20, r0);
L_08128394:;
    /* 08128394: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void get_latestSetFlagFromList_typed(u32 result_struct_u16) {
    R5 = result_struct_u16;
    u32 return_address = LR;
    run(L_get_latestSetFlagFromList);
    LR = return_address;
}

/*
 * get_latestSetFlagFromList(r5 = result_struct_u16) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next get_latestSetFlagFromList(void) {
    get_latestSetFlagFromList_typed(R5);
    return DONE;
}

/* ── battle_buildArenaObjectList_81283A0 ── */
void zero_fill_by_eight_words(u32 dest, u32 size);
TagCounts count_tag_entries(void);
FieldLockResult field_lock_dispatch(ChipSearchEntry *entries, u32 count, u32 key_index, u32 order);

enum {
    EMAIL_SORT_BUFFER_BYTES = 0x1000,
    EMAIL_RECORD_TAGGED = 0x80, /* flag in the record's first byte: the email belongs to the second list */
    EMAIL_LIST_TAGGED = 1       /* bit of the menu's list number: it shows the second list */
};

/* One record of the table at byte_812851C: the values that the email list can be sorted by. */
typedef struct {
    u8 flags;
    u8 key_01;
    u8 key_02;
    u8 key_03;
} EmailSortRecord;

/* Fill in the sort entry of one email. rank counts down from the newest; ties in the sorts that go the other way use its
 * complement. */
static void fill_email_sort_entry(Rec_dword_2027590 *entry, u32 email, const EmailSortRecord *record, u32 rank) {
    u32 reversed_rank = (u16)~rank;
    entry->unk_1C = rank << 16 | rank;
    entry->unk_00 = record->flags << 16 | reversed_rank;
    entry->unk_04 = record->key_01;
    entry->unk_08 = record->key_02 << 16 | reversed_rank;
    entry->unk_0C = record->key_03 << 16 | reversed_rank;
    entry->unk_10 = email << 1;
    entry->unk_14 = (email << 1) + 1;
    entry->unk_18 = email << 16 | email;
}

/* Collect the received emails of the list that the menu shows in the sort buffer, and sort them in the chosen order. */
void build_battle_objects(SubMenu *menu) {
    Rec_dword_2027590 *entry = (Rec_dword_2027590 *)dword_2027590;
    zero_fill_by_eight_words(A_dword_2027590, EMAIL_SORT_BUFFER_BYTES);
    TagCounts counts = count_tag_entries();
    bool show_tagged = (menu->YesNoCursor & EMAIL_LIST_TAGGED) != 0;
    u32 rank = show_tagged ? counts.set_count : counts.reset_count;
    u32 email_count = dword_2001140.unk_00_u8;
    if (email_count == 0) {
        return;
    }
    menu->EntryCount = 0;
    for (u32 i = 0; i < email_count; i++) {
        u32 email = byte_2006530[i];
        const EmailSortRecord *record = (const EmailSortRecord *)byte_812851C + email;
        bool tagged = (record->flags & EMAIL_RECORD_TAGGED) != 0;
        if (tagged == show_tagged) {
            fill_email_sort_entry(entry, email, record, rank);
            rank--;
            menu->EntryCount++;
            entry++;
        }
    }
    if (menu->EntryCount != 0) {
        field_lock_dispatch((ChipSearchEntry *)dword_2027590, menu->EntryCount, byte_2000FE0.unk_00,
                            byte_2000FE0.unk_01);
    }
}

/* battle_buildArenaObjectList_81283A0(r5 = email menu) */
Next battle_buildArenaObjectList_81283A0(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    build_battle_objects(G(SubMenu, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── email_drawSortMenuTiles_812848C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_sub_812848C(u32 start_col, u32 start_row, u32 block_index,
                                                        u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Email sort menu tile block: column 9, row 1, 8 tiles wide, 11 tiles high. */
enum {
    SORT_MENU_BLOCK_COLUMN = 9,
    SORT_MENU_BLOCK_ROW = 1,
    SORT_MENU_BLOCK_WIDTH = 8,
    SORT_MENU_BLOCK_HEIGHT = 0xB,
};

/* Copy the 8x11-tile block at unk_2028590 to column 9, row 1 of BG tile block 0. */
void draw_tile_block_2028590(void) {
    call_CopyBackgroundTiles_sub_812848C(SORT_MENU_BLOCK_COLUMN, SORT_MENU_BLOCK_ROW, 0, /* 32x32 tile block */
                                         A_unk_2028590,                                  /* tile ids */
                                         SORT_MENU_BLOCK_WIDTH, SORT_MENU_BLOCK_HEIGHT);
}

Next email_drawSortMenuTiles_812848C(void) {
    /* r4 and r5 carry the block size into the copy; the caller's values are kept.
     * The other outputs and the flags are left as CopyBackgroundTiles set them. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_tile_block_2028590();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── gameState_resetModeSevenPhaseFour_81284A4 ── */
enum { GAME_STATE_RESET_MODE = 7, GAME_STATE_RESET_PHASE = 4 };

void reset_game_state_gameState_resetModeSevenPhaseFour_81284A4(void) {
    byte_2000FE0.unk_00 = GAME_STATE_RESET_MODE;
    byte_2000FE0.unk_01 = GAME_STATE_RESET_PHASE;
}

Next gameState_resetModeSevenPhaseFour_81284A4(void) {
    reset_game_state_gameState_resetModeSevenPhaseFour_81284A4();
    RETURN_TO_CALLER();
}

/* ── battle_countFlaggedActions_81284B4 ── */
/* Count entries in the tag index table whose first byte has bit 7 set vs unset.
 * dword_2001140: number of entries to scan (loop bound; signed do-while runs at least once).
 * byte_2006530: byte array of tag indices into byte_812851C.
 * byte_812851C: 4-byte-per-entry table; byte 0 of each entry carries the flag. */

enum {
    TAG_ENTRY_SIZE = 4,       /* bytes per entry in the tag table */
    TAG_ENTRY_FLAG_BIT = 0x80 /* bit 7 of the entry's first byte */
};

TagCounts count_tag_entries(void) {
    /* Entry count to scan */
    u32 remaining = dword_2001140.unk_00;
    u32 tag_slot = 0;
    u32 set_count = 0;
    u32 reset_count = 0;

    /* do-while: body always executes at least once; loop while remaining (signed) > 0 */
    do {
        /* Byte array of tag indices */
        u32 tag_index = byte_2006530[tag_slot];
        /* ROM tag table, 4 bytes per entry */
        u32 entry_flags = byte_812851C[tag_index * TAG_ENTRY_SIZE];
        if (entry_flags & TAG_ENTRY_FLAG_BIT) {
            set_count++;
        } else {
            reset_count++;
        }
        tag_slot++;
        remaining--;
    } while ((s32)remaining > 0);

    return (TagCounts){set_count, reset_count};
}

/* battle_countFlaggedActions_81284B4 -> r0 = set_count, r1 = reset_count (r4-r7 preserved by original push/pop) */
Next battle_countFlaggedActions_81284B4(void) {
    TagCounts result = count_tag_entries();
    R0 = result.set_count;
    R1 = result.reset_count;
    RETURN_TO_CALLER();
}

/* ── battle_fieldLockApply ── */
FieldLockResult field_lock_dispatch(ChipSearchEntry *entries, u32 count, u32 index, u32 mode);

/* Apply the field lock: pass the lock work area, the submenu's entry count and
 * the two bytes of lock state to the field-lock dispatcher, along with the
 * caller's context value, and hand back what the dispatcher produces. */
FieldLockResult field_lock_apply(SubMenu *submenu) {
    u32 lock_index = byte_2000FE0.unk_00;
    u32 lock_mode = byte_2000FE1;
    u32 entry_count = submenu->EntryCount;

    return field_lock_dispatch((ChipSearchEntry *)A_dword_2027590, entry_count, lock_index, lock_mode);
}

/* battle_fieldLockApply(r5 = submenu, r8 = passthrough) -> r4..r12 (set by the dispatcher) */
Next battle_fieldLockApply(void) {
    FieldLockResult res = field_lock_apply(G(SubMenu, R5));
    R4 = res.sweepValue;
    R6 = res.sweepOffset;
    R7 = res.row;
    RETURN_TO_CALLER();
}
