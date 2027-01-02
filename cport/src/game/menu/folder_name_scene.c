/*
 * menu/folder_name_scene.c
 * UNSURE: A chat box scene that shows folder names and a chosen entry.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── sceneEnter_8049770 ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void clear_render_info(void);
void clear_render_mosaic_size(void);
u32 apply_overlay_palette(u32 entry_index);
void reset_entity_records(void);
u32 copy_init_data(u32 saved_r5);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void build_text_records(void);
void fill_block_status(ListBlock *block);
TextDrawn call_entries_4_to_9(u32 param_0, u32 param_1, u32 param_2, u32 param_3);
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved);
CopyTilesResult load_background_tile_range(void);
void queue_sprite_frames_and_gfx(u32 table_index);
u32 hide_chatbox_visible(void);

enum {
    SCENE_LCD_CONTROL_sceneEnter_8049770 = 0x1F40, /* all four backgrounds and sprites on, 1D sprite mapping */
    SCENE_PALETTE_ENTRY = 0x13,
    SCENE_FADE_TYPE = 8,
    SCENE_FADE_STEP = 0x10,
    SCENE_PHASE_SETUP_DONE = 4
};

/* Bytes of the screen's state block that SubMenu leaves unnamed, layout as this function uses them. */
typedef struct {
    u8 pad_00[8];
    u8 unk_08;
    u8 pad_09[19];
    u8 unk_1C;
} SceneSetupFlags;

/* Battle screen setup: configure the display, load graphics, start the screen fade,
 * reset the state flags, fill the text and block tables, queue the first sprite
 * frames and hide the chatbox. */
void run_battle_screen_setup(SubMenu *menu, u32 caller_value, u32 text_param) {
    u32 menu_address = (uintptr_t)menu;
    SceneSetupFlags *flags = (SceneSetupFlags *)menu;

    set_render_info_lcd_control_SetRenderInfoLCDControl(SCENE_LCD_CONTROL_sceneEnter_8049770);
    clear_render_info();
    clear_render_mosaic_size();
    apply_overlay_palette(SCENE_PALETTE_ENTRY);

    reset_entity_records();
    copy_init_data(menu_address);
    ScreenFadeResult fade = set_screen_fade(SCENE_FADE_TYPE, SCENE_FADE_STEP, 0);

    /* Clear the five state flags. */
    flags->unk_08 = 0;
    menu->RowIndex = 0;
    flags->unk_1C = 0;
    menu->AnimArg = 0;
    menu->RowIndexPrev = 0;

    build_text_records();
    fill_block_status((ListBlock *)menu);

    /* The slot setup receives the values the screen fade left behind. */
    call_entries_4_to_9(fade.timer, fade.fade_params, fade.slot_offset, text_param);
    process_entries_4_to_15((CallerRegs_sub_803A752){caller_value, menu_address});
    load_background_tile_range();

    queue_sprite_frames_and_gfx(0);
    queue_sprite_frames_and_gfx(1);
    hide_chatbox_visible();

    menu->JumpOffset01 = SCENE_PHASE_SETUP_DONE;
}

/* sceneEnter_8049770: battle screen setup entry point. Thin adapter. */
Next sceneEnter_8049770(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_battle_screen_setup(G(SubMenu, R5), R4, R8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutThenInitModule_80497D0 ── */
u32 screen_fade_active_flag(void);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);
void store_object_field_28(BattleObject *object, u32 value);
u32 battle_module_init(SubMenu *module_state);

enum {
    FADE_NETWORK_SCRIPT = 0x14, /* network chatbox script run by the fade-out step */
    FADE_USE_COUNTER = 0xF,     /* word stored at +0x28 of the module by the fade-out step */
    MODULE_STATE_AFTER_FADE = 8
};

/* Unless the screen fade check returns 1, run the network chatbox script, set the module's
 * use counter and set its jump offset byte. Then always initialize the battle module. */
void fade_out_then_init(u32 script_context, SubMenu *module) {
    if (screen_fade_active_flag() != 1) {
        run_chatbox_script_for_state(FADE_NETWORK_SCRIPT, script_context);
        store_object_field_28((BattleObject *)module, FADE_USE_COUNTER);
        module->JumpOffset01 = MODULE_STATE_AFTER_FADE;
    }
    battle_module_init(module);
}

/* battle_fadeOutThenInitModule_80497D0: r4 and r5 in, r10 passed through. */
Next battle_fadeOutThenInitModule_80497D0(void) {
    u32 saved_r5 = R5;
    fade_out_then_init(R4, G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_gatedSubstateStep_80497EE ── */
enum {
    CHATBOX_EVENT_MASK = 0x80, /* chatbox bit of the event flag word that gates the step */
    STATE_USES_EXHAUSTED_chatbox_gatedSubstateStep_80497EE = 0x0C /* state taken when no uses are left */
};

u32 chatbox_mask_eFlags(u32 flag_mask);
DecResult decrement_use_counter(u32 *counter_addr);
u32 battle_module_init(SubMenu *module_state);

/* While the chatbox bit is clear, consumes one use; once the uses are exhausted, changes the
 * object's state. The battle module init always runs, with the object as its module state. */
void chatbox_gated_init(BattleObject *obj) {
    if (chatbox_mask_eFlags(CHATBOX_EVENT_MASK) == 0) {
        if (decrement_use_counter(&obj->NameIDAndChip).result != 0) {
            obj->Index = STATE_USES_EXHAUSTED_chatbox_gatedSubstateStep_80497EE;
        }
    }
    battle_module_init((SubMenu *)obj);
}

/* chatbox_gatedSubstateStep_80497EE(r5 = object pointer);
 * c, v, r3, r8-r12 are left by the battle module init. */
Next chatbox_gatedSubstateStep_80497EE(void) {
    u32 saved_r5 = R5;
    chatbox_gated_init(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_handleInputAndDraw_8049808 ── */
u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu);
void exit_submenu_after_stack_pop(Rec_reset_object_state_sub_803A86A_object *battler, u32 sound_param);
void dispatch_substate(u32 sound_arg, Rec_dispatch_substate_battle_obj *battle_obj);
void play_cursor_move_sfx_and_mark_slot(BattleObject *slot, u32 sound_param);
void advance_move_step(u32 sfxArg, BattleObject *battleObj);
void remove_last_entry(EntryListRecord *record, u32 sound_param);
void battle_setup_sequence(u8 *chatbox_buffer, u32 script_param);
u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state);

/* Results of the chip-select input check; 0 means there is nothing to handle. */
enum {
    MENU_ACTION_EXIT = 1,
    MENU_ACTION_DISPATCH_SUBSTATE = 2,
    MENU_ACTION_MARK_SLOT = 3,
    MENU_ACTION_ADVANCE_STEP = 4,
    MENU_ACTION_REMOVE_LAST = 5
};

/* Per-frame step of the chip-select submenu: handles input, runs the handler of the
 * chosen action, then redoes the background display and draws the overlay frame. */
void run_chip_select_menu(Rec_chip_select_cursor_move_menu *menu, u32 sound_param, u32 script_param) {
    u32 action = chip_select_cursor_move(0, sound_param, menu);

    if (action != 0) {
        switch (action) {
        case MENU_ACTION_EXIT:
            exit_submenu_after_stack_pop((Rec_reset_object_state_sub_803A86A_object *)menu, sound_param);
            break;
        case MENU_ACTION_DISPATCH_SUBSTATE:
            dispatch_substate(sound_param, (Rec_dispatch_substate_battle_obj *)menu);
            break;
        case MENU_ACTION_MARK_SLOT:
            play_cursor_move_sfx_and_mark_slot((BattleObject *)menu, sound_param);
            break;
        case MENU_ACTION_ADVANCE_STEP:
            advance_move_step(sound_param, (BattleObject *)menu);
            break;
        case MENU_ACTION_REMOVE_LAST:
            remove_last_entry((EntryListRecord *)menu, sound_param);
            break;
        default:
            break; /* past the end of the handler table: does not occur */
        }
    }

    battle_setup_sequence((u8 *)menu, script_param);
    draw_overlay_tiles(0, (Rec_draw_overlay_tiles_state *)menu);
}

/* submenu_handleInputAndDraw_8049808: thin adapter. */
Next submenu_handleInputAndDraw_8049808(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r8 = R8;
    run_chip_select_menu(G(Rec_chip_select_cursor_move_menu, R5), R2, entry_r8);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = entry_r8;
    RETURN_TO_CALLER();
}

/* ── battle_waitChatboxThenInit ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_waitChatboxThenInit(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_WAIT_FLAG_battle_waitChatboxThenInit = 0x80, /* chatbox event flag that holds off the next state */
    MODULE_START_FADE_TYPE = 0x0C,
    MODULE_START_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_battle_waitChatboxThenInit = 0,
    MODULE_STATE_CHATBOX_ACTIVE = 0x0C, /* the chatbox state selector is non-zero */
    MODULE_STATE_FADE_STARTED = 0x14
};

/* battle_waitChatboxThenInit: wait for the battle chatbox to close, then start the battle module.
 * While the chatbox flag is set, leave the state alone. Once it is clear, either start a screen fade and
 * move to the fade state, or (when the chatbox state is non-zero) move to the chatbox state.
 * The module init always runs last. */
void battle_wait_chatbox_then_init(BattleWaitModuleState *state) {
    if (call_chatbox_mask_eFlags2009F38_battle_waitChatboxThenInit(
            CHATBOX_WAIT_FLAG_battle_waitChatboxThenInit)) { /* the flag is clear */
        if (chatbox_get_state() != 0) {
            state->State = MODULE_STATE_CHATBOX_ACTIVE;
        } else {
            set_screen_fade(MODULE_START_FADE_TYPE, MODULE_START_FADE_STEP,
                            FIRST_FADE_SLOT_OFFSET_battle_waitChatboxThenInit);
            state->State = MODULE_STATE_FADE_STARTED;
        }
    }
    battle_module_init((SubMenu *)state);
}

/* battle_waitChatboxThenInit(r5 = module state) */
Next battle_waitChatboxThenInit(void) {
    u32 saved_r5 = R5;
    battle_wait_chatbox_then_init(G(BattleWaitModuleState, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── init_battleModule ── */
u32 screen_fade_active_flag(void);
u32 battle_module_init(SubMenu *module_state);

void fill_block_status(ListBlock *block);
/* generated wrapper: list_copyTwoBlocksAndStoreCounts_8049CBC calls its typed function fill_block_status directly (C values, no guest registers) */
static inline void call_sub_8049CBC_init_battleModule(u32 block) {
    fill_block_status(G(ListBlock, block));
}

enum {
    SCREEN_FADE_RUNNING_init_battleModule = 1, /* active flag of the first screen fade slot */
    MODULE_STATE_WITHOUT_FADE = 4              /* state the module starts in when no fade is running */
};

/* If no screen fade is running, fill the module's block status lists and
 * restart its state, then run the battle module init. */
void init_battle_module_state(SubMenu *module_state) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING_init_battleModule) {
        call_sub_8049CBC_init_battleModule((uintptr_t)module_state);
        module_state->idx_00 = MODULE_STATE_WITHOUT_FADE;
        module_state->JumpOffset01 = 0;
    }
    battle_module_init(module_state);
}

/* init_battleModule: r5 = module work structure. */
Next init_battleModule(void) {
    u32 saved_r5 = R5;
    init_battle_module_state(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_inputHandler_8049888 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_FLAG_KEEP_INPUT_MODE = 0x80, /* while set, the input mode is left alone */
    INPUT_MODE_CHATBOX_BUSY = 0x0C,      /* chatbox state is nonzero */
    INPUT_MODE_CHATBOX_IDLE = 0x20       /* chatbox state is zero */
};

/* chatbox_inputHandler_8049888: 08049888-080498AA THUMB, bn6f asm03_2.s:6054
 * Sets the chatbox input mode from the chatbox state, then runs the
 * battle module update. */
void chatbox_update_input(SubMenu *menu) {
    /* The mode is only updated while the gating chatbox flag is clear. */
    if (chatbox_mask_eFlags(CHATBOX_FLAG_KEEP_INPUT_MODE) == 0) {
        if (chatbox_get_state() != 0) {
            menu->JumpOffset01 = INPUT_MODE_CHATBOX_BUSY;
        } else {
            menu->JumpOffset01 = INPUT_MODE_CHATBOX_IDLE;
        }
    }
    battle_module_init(menu);
}

/* chatbox_inputHandler_8049888(r5 = menu block) */
Next chatbox_inputHandler_8049888(void) {
    u32 saved_r5 = R5;
    chatbox_update_input(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_preInitSetupState ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
u32 count_entries_to_end_marker(const u8 *entry);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_FLAG_SKIP_LIST_SETUP = 0x80,               /* when set, the list is left as it is */
    ENTRY_COUNT_INDEX = 0x10,                          /* where the state keeps the list's entry count */
    ENTRY_LIST_OFFSET_battle_preInitSetupState = 0x30, /* where the list starts in the state */
    STATE_AFTER_LIST_SETUP = 0xC
};

/* Pre-init battle state: unless chatbox flag 0x80 is set, clear the state's
 * byte at +0x13, reclaim the free-list tail, and store the count of entries
 * up to the list's end marker. Then always run battle module init. */
void battle_pre_init_setup(BattlePreInitState *state) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_SKIP_LIST_SETUP) == 0) {
        Joypad *fields = (Joypad *)state;
        fields->LowSensitivityTimer = 0; /* the state's byte at +0x13 */

        reclaim_free_list_tail((const u8 *)state, ENTRY_COUNT_INDEX, state->Entries, (uintptr_t)state->Entries,
                               ENTRY_LIST_OFFSET_battle_preInitSetupState);

        fields->RHeldTimer = count_entries_to_end_marker(state->Entries); /* the list's entry count */
        state->State = STATE_AFTER_LIST_SETUP;
    }

    battle_module_init((SubMenu *)state);
}

/* battle_preInitSetupState: 080498AA-080498D4 THUMB */
Next battle_preInitSetupState(void) {
    u32 saved_r5 = R5;
    battle_pre_init_setup(G(BattlePreInitState, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_workInit_80498D4 ── */
u32 battle_module_init(SubMenu *module_state);

enum {
    BATTLE_WORK_INIT_MARKER = 0x24, /* stored in the work area before the battle module sets it up */
};

/* battle_workInit_80498D4: reset a battle work area (initialize state, init marker),
 * then let the battle module initializer fill in the rest. */
void init_battle_work_area_battle_workInit_80498D4(BattleObject *work) {
    work->CurState = CUR_STATE_INITIALIZE;
    work->Index = BATTLE_WORK_INIT_MARKER;
    battle_module_init((SubMenu *)work);
}

Next battle_workInit_80498D4(void) {
    u32 saved_r5 = R5;
    init_battle_work_area_battle_workInit_80498D4(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initModuleWaitChatboxFlag_80498E4 ── */
/* battle_initModuleWaitChatboxFlag_80498E4: battle module init hook.
 *
 * If the chatbox flag tested here is clear, store the module's state byte,
 * then run the shared battle module initializer. */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_WAIT_FLAG_MASK = 0x80,    /* bit of the chatbox event flags that is tested */
    MODULE_STATE_CHATBOX_CLEAR = 0x28 /* state stored when that bit is clear */
};

void init_battle_module(SubMenu *modulePtr) {
    if (chatbox_mask_eFlags(CHATBOX_WAIT_FLAG_MASK) == 0) {
        modulePtr->JumpOffset01 = MODULE_STATE_CHATBOX_CLEAR;
    }

    battle_module_init(modulePtr);
}

Next battle_initModuleWaitChatboxFlag_80498E4(void) {
    u32 saved_r5 = R5;
    init_battle_module(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chipSelect_runStateStepOnce_80498F8 ── */
u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu);
void run_sub_803A7EC(u8 *chatbox_buffer, BattleObject *obj, Rec_draw_object_tiles_sub_803A8E2_obj *tile_object,
                     u32 script_extra_arg);
u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state);
void submenu_try_exit(Rec_reset_object_state_sub_803A86A_object *menu, u32 end_marker);
void dispatch_chip_state(Rec_dispatch_chip_state_battle_object *battle_object, ChipSelectMenu *object_address,
                         u32 sound_param, u32 chatbox_value);
void play_cursor_move_and_mark(u32 sound_arg, BattleObject *object);
void menu_select_next_element(u32 sound_param, Rec_clear_element_selection_menu *menu);
void submenu_move_cursor_back(Joypad *menu, u32 sound_param);

/* What the cursor step asks for; each non-zero value has its own handler. */
enum {
    CURSOR_ACTION_EXIT = 1,
    CURSOR_ACTION_RUN_CHIP_STATE = 2,
    CURSOR_ACTION_START = 3,
    CURSOR_ACTION_NEXT_ELEMENT = 4,
    CURSOR_ACTION_BACK = 5
};

/* One frame of the chip-select menu: handle the cursor input, run the handler for the
 * resulting action, then the common scene update and overlay frame drawing. */
void chip_select_run_state_step(ChipSelectMenu *menu, u32 sound_param, u32 chatbox_value, u32 script_extra_arg) {
    u32 action = chip_select_cursor_move(0, sound_param, (Rec_chip_select_cursor_move_menu *)menu);

    if (action != 0) {
        switch (action) {
        case CURSOR_ACTION_EXIT:
            submenu_try_exit((Rec_reset_object_state_sub_803A86A_object *)menu, sound_param);
            break;
        case CURSOR_ACTION_RUN_CHIP_STATE:
            dispatch_chip_state((Rec_dispatch_chip_state_battle_object *)menu, menu, sound_param, chatbox_value);
            break;
        case CURSOR_ACTION_START:
            play_cursor_move_and_mark(sound_param, (BattleObject *)menu);
            break;
        case CURSOR_ACTION_NEXT_ELEMENT:
            menu_select_next_element(sound_param, (Rec_clear_element_selection_menu *)menu);
            break;
        case CURSOR_ACTION_BACK:
            submenu_move_cursor_back((Joypad *)menu, sound_param);
            break;
        default: /* past the handler table: out of domain */
            break;
        }
    }

    run_sub_803A7EC((u8 *)menu, (BattleObject *)menu, (Rec_draw_object_tiles_sub_803A8E2_obj *)menu, script_extra_arg);
    draw_overlay_tiles(0, (Rec_draw_overlay_tiles_state *)menu);
}

/* chipSelect_runStateStepOnce_80498F8: 080498F8-08049934 THUMB */
Next chipSelect_runStateStepOnce_80498F8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    chip_select_run_state_step(G(ChipSelectMenu, R5), R2, R4, R8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setupStartTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_setupStartTransition(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_TRANSITION_FLAG_MASK = 0x80, /* chatbox flag that holds back the transition choice */
    MENU_STATE_START_WITHOUT_FADE = 0x0C,
    MENU_STATE_CHATBOX_BUSY = 0x28,
    MENU_STATE_START_WITH_FADE = 0x30,
    BATTLE_START_FADE_TYPE = 0x0C,
    BATTLE_START_FADE_STEP = 0x10
};

/* Unless the chatbox flag is set, pick the next battle-entry state of the menu
 * (start the screen fade if the chatbox is idle), then initialize the battle module. */
void battle_setup_start_transition(SubMenu *menu) {
    if (call_chatbox_mask_eFlags2009F38_battle_setupStartTransition(CHATBOX_TRANSITION_FLAG_MASK)) {
        if (menu->JumpOffset03 == 1) {
            menu->JumpOffset01 = MENU_STATE_START_WITHOUT_FADE;
        } else if (chatbox_get_state() == 0) {
            set_screen_fade(BATTLE_START_FADE_TYPE, BATTLE_START_FADE_STEP, 0);
            menu->JumpOffset01 = MENU_STATE_START_WITH_FADE;
        } else {
            menu->JumpOffset01 = MENU_STATE_CHATBOX_BUSY;
        }
    }

    battle_module_init(menu);
}

Next battle_setupStartTransition(void) {
    u32 saved_r5 = R5;
    battle_setup_start_transition(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_beginSetup ── */
enum {
    SCREEN_FADE_FLAG_SET = 1, /* active flag value of the first screen fade slot that skips the reset */
    BATTLE_SETUP_START_STATE = 4,
    BATTLE_SETUP_START_SUBSTATE = 0
};

u32 screen_fade_active_flag(void);
void fill_block_status(ListBlock *block);
u32 battle_module_init(SubMenu *module_state);

/* battle_beginSetup (0x0804996A): unless the screen fade flag is 1, refill the
 * block's lists and restart its state and substate; then run battle module
 * init on the block. */
void battle_beginSetup_body(SubMenu *module_state) {
    if (screen_fade_active_flag() != SCREEN_FADE_FLAG_SET) {
        fill_block_status((ListBlock *)module_state);
        module_state->idx_00 = BATTLE_SETUP_START_STATE;
        module_state->JumpOffset01 = BATTLE_SETUP_START_SUBSTATE;
    }
    battle_module_init(module_state);
}

Next battle_beginSetup(void) {
    u32 saved_r5 = R5;
    battle_beginSetup_body(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepState_8049984 ── */
/* Chatbox state step (bn6f 08049984).
 * While the chatbox's wait flag is set, the state stays as it is. Once it clears, the
 * chatbox moves to its next state: directly if the text state is nonzero, otherwise
 * after starting a screen fade. The battle module init always runs last. */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_WAIT_FLAG = 0x80,
    CHATBOX_FADE_TYPE = 0x0C,
    CHATBOX_FADE_STEP = 0x10,
    CHATBOX_STATE_READY = 0x28,
    CHATBOX_STATE_FADED = 0x3C,
    FIRST_FADE_SLOT_chatbox_stepState_8049984 = 0
};

void chatbox_step_state(Chatbox *chatbox) {
    if (chatbox_mask_eFlags(CHATBOX_WAIT_FLAG) == 0) {
        if (chatbox_get_state() != 0) {
            chatbox->TextScriptIdx = CHATBOX_STATE_READY;
        } else {
            set_screen_fade(CHATBOX_FADE_TYPE, CHATBOX_FADE_STEP, FIRST_FADE_SLOT_chatbox_stepState_8049984);
            chatbox->TextScriptIdx = CHATBOX_STATE_FADED;
        }
    }
    battle_module_init((SubMenu *)chatbox);
}

Next chatbox_stepState_8049984(void) {
    u32 saved_r5 = R5;
    chatbox_step_state(G(Chatbox, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setupBegin ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_FLAG_SKIP_RESET = 0x80, /* eFlags2009F38 bit that skips the reset */
    TAIL_COUNT_INDEX = 0x11,        /* where the list reclaim finds its entry count */
    TAIL_LIST_OFFSET = 0x90,        /* where the reclaimed list starts in the state block */
    RESET_STATE_VALUE = 0x28
};

/* battle_setupBegin: 080499AE-080499CE THUMB, bn6f asm03_2.s:6318.
 * If chatbox flag 0x80 is clear, clears the byte at +0x13, reclaims the chatbox
 * free-list tail, and resets the state byte at +1.
 * Then always initialises the battle module. */
void battle_setupBegin_body(BattleSetupState *state) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_SKIP_RESET) == 0) {
        state->joypad.LowSensitivityTimer = 0;
        reclaim_free_list_tail((const u8 *)state, TAIL_COUNT_INDEX, state->List, (uintptr_t)state->List,
                               TAIL_LIST_OFFSET);
        ((u8 *)&state->joypad.Held)[1] = RESET_STATE_VALUE; /* the state byte at +1 */
    }
    battle_module_init((SubMenu *)state);
}

Next battle_setupBegin(void) {
    u32 saved_r5 = R5;
    battle_setupBegin_body(G(BattleSetupState, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_closeFadeHandler_80499CE ── */
u32 screen_fade_active_flag(void);
u32 load_status_byte(void);
void store_random_seed(void);
void copy_palette_slices_to_buffer(void);
u32 set_flag_byte_2001802(void);
u32 write_and_verify_save(u32 keepStoredPosition, u32 r8, u32 r9, u32 r11, u32 r12);
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_bg_tile_id_blocks(void);
void copy_init_data_blocks(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
u32 hide_chatbox_visible(void);
void reset_and_init_scene(u32 r4, Rec_init_battle_scene_sub_8129248_state_r5 *r5, u32 r6, u32 r7, u32 r9, u32 r11,
                          u32 r12);
u32 battle_module_init(SubMenu *module_state);

enum {
    SCREEN_FADE_RUNNING_chatbox_closeFadeHandler_80499CE = 1,
    LCD_CONTROL_OBJ_1D_MAPPING = 0x40,
};

/* The chatbox's state record, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 HadStateFlag;
} ChatboxCloseRecord;

/* Once the screen fade has ended, close the chatbox: record its state flag, save, reset the screen
 * and start the scene again. Until then only the battle module runs. The caller_ values are the
 * caller's registers, which the save and the scene setup hand on. */
void close_chatbox_after_fade(Rec_init_battle_scene_sub_8129248_state_r5 *chatbox, u32 caller_word_a, u32 caller_word_b,
                              u32 caller_high_a, u32 caller_high_b, u32 caller_high_c, u32 caller_high_d) {
    if (screen_fade_active_flag() == SCREEN_FADE_RUNNING_chatbox_closeFadeHandler_80499CE) {
        battle_module_init((SubMenu *)chatbox);
        return;
    }

    u32 had_state_flag = load_status_byte() != 0;
    ((ChatboxCloseRecord *)chatbox)->HadStateFlag = had_state_flag;

    store_random_seed();
    copy_palette_slices_to_buffer();
    write_and_verify_save(set_flag_byte_2001802(), caller_high_a, caller_high_b, caller_high_c, caller_high_d);

    zero_fill_vram_zeroFillVRAM();
    zero_fill_bg_tile_id_blocks();
    copy_init_data_blocks();
    set_render_info_lcd_control_SetRenderInfoLCDControl(LCD_CONTROL_OBJ_1D_MAPPING);

    hide_chatbox_visible();
    reset_and_init_scene(had_state_flag, chatbox, caller_word_a, caller_word_b, caller_high_b, caller_high_c,
                         caller_high_d);
}

/* chatbox_closeFadeHandler_80499CE(r5 = chatbox state) */
Next chatbox_closeFadeHandler_80499CE(void) {
    u32 caller_r9 = R9, caller_r11 = R11;
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    close_chatbox_after_fade(G(Rec_init_battle_scene_sub_8129248_state_r5, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R9 = caller_r9, R11 = caller_r11;
    RETURN_TO_CALLER();
}

/* ── copyData_8049A18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

void blit_tile_table_entry(u32 index);

/* copyData_8049A18: 08049A18-08049AAC THUMB, bn6f asm03_2.s:6303
 *
 * Clears VRAM and the BG tile ID blocks, loads the init graphics, palettes and
 * tilemaps, pulls four background scroll values back by a few pixels and blits
 * one BG tile table entry. */

enum {
    BG_SCROLL_Y2_INSET = 4,
    BG1_SCROLL_X_INSET = 2,
    BG3_SCROLL_Y_INSET = 2,
    BG2_SCROLL_X_INSET = 4,
    INIT_BG_TILE_ENTRY = 3
};

/* Shrink the four render-info scroll fields, leaving the rest of the struct alone. */
static void shrink_render_info(RenderInfo *render_info) {
    render_info->BGScrollY2 -= BG_SCROLL_Y2_INSET;
    render_info->BG1ScrollXAlt -= BG1_SCROLL_X_INSET;
    render_info->BG3ScrollY -= BG3_SCROLL_Y_INSET;
    render_info->BG2ScrollX -= BG2_SCROLL_X_INSET;
}

/* Returns saved_r5 unchanged (the original restores it with pop). */
u32 copy_init_data(u32 saved_r5) {
    call_zeroFillVRAM();
    call_ZeroFillGFX30025c0();
    call_copyMemory_8001850();

    /* Decompress and copy the init-ref table into VRAM, palette and buffers. */
    call_decompAndCopyData(A_initRefs_8049A54);

    shrink_render_info(eToolkit.RenderInfoPtr);

    blit_tile_table_entry(INIT_BG_TILE_ENTRY);
    return saved_r5;
}

/* copyData_8049A18: r10 = toolkit, r5 preserved -> r5 */
Next copyData_8049A18(void) {
    u32 saved_r4 = R4; /* the tile blit can change it; the original keeps it */
    R5 = copy_init_data(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── copyData_8049AAC ── */
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_bg_tile_id_blocks(void);
void copy_init_data_blocks(void);
CopyListResult process_copy_list(const CopyListEntry *entry);
BgCopyResult blit_table_entry_tiles(u32 index);

enum { SCENE_FIRST_BG_TILE_ENTRY = 4, SCENE_SECOND_BG_TILE_ENTRY = 5 };

/* Reset video memory and background tilemaps, then reload the scene graphics
 * and palettes and install both background tile entries. */
void init_copy_data(void) {
    zero_fill_vram_zeroFillVRAM();
    zero_fill_bg_tile_id_blocks();
    copy_init_data_blocks();
    process_copy_list(byte_8049AD8);

    blit_table_entry_tiles(SCENE_FIRST_BG_TILE_ENTRY);
    blit_table_entry_tiles(SCENE_SECOND_BG_TILE_ENTRY);
}

/* Both blits preserve the scene pointer. The parameterless init_copy_data
 * interface cannot receive it, so direct C callers also need this state reset. */
Next copyData_8049AAC(void) {
    Rec_copy_init_data_obj *scene = G(Rec_copy_init_data_obj, R5);
    init_copy_data();
    scene->unk_18 = 0;
    R5 = (u32)(uintptr_t)scene;
    RETURN_TO_CALLER();
}

/* ── submenu_queueSlotIcons ── */
struct FlagTestResult_t1_testFlagBit t1_test_flag_bit(u32 mask);
u32 read_jack_in_flag(void);
SlotDataPointers lookup_slot_data_pointers(u32 slot);
u32 read_object_byte_0A(Rec_read_object_byte_0A_object *object);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
OamPairResult_sub_8132A50 queue_oam_pair_sub_8132A50(u32 x, u32 y, u32 palette, u32 tile);

enum {
    SLOT_COUNT = 4,
    ICON_INDEX_MASK = 0xF, /* low nibble of the slot's info byte; the high nibble is the text row */
    ICON_PALETTE_BYTES = 0x20,
    ICON_TILE_BASE = 0xB30,
    ICON_OAM_ATTR01 = 0x40110020, /* OAM attributes 0/1 of the first slot's icon */
    ICON_OAM_SLOT_STEP = 32,
    ICON_OAM_LAYER = 2,
    ICON_GFX_VRAM = 0x6016E00,
    ICON_GFX_BYTES = 0x200,
    PAIR_SPRITE_X = 0xA6,
    PAIR_SPRITE_Y = 0x13,
    PAIR_SPRITE_SLOT_HEIGHT = 32,
    PAIR_SPRITE_PALETTE = 1,
    PAIR_SPRITE_TILE = 0x370,
    PAIR_SPRITE_SLOT_TILES = 16
};

/* What the last step of the slot loop leaves behind for the caller. */

/* Queue one slot's icon graphics and OAM entry if the slot is in use and has jacked in.
 * Slots are 0..3. */
static void queue_slot_icon(u32 slot, SlotIconValues *values) {
    u32 slotBit = 1u << slot;
    struct FlagTestResult_t1_testFlagBit slotTest = t1_test_flag_bit(slotBit);
    values->maskOrNextX = slotBit;
    values->flagWordOrAttr = slotTest.flagWord;
    values->flagBaseOrLayer = slotTest.flagBase;
    if (slotTest.masked == 0) {
        return; /* slot not in use */
    }

    u32 jackInValue = read_jack_in_flag();
    values->maskOrNextX = jackInValue;
    if ((s32)slot >= (s32)jackInValue) {
        return; /* not yet jacked in */
    }

    SlotDataPointers slotData = lookup_slot_data_pointers(slot);

    u32 info = read_object_byte_0A((Rec_read_object_byte_0A_object *)slotData.second);
    u32 iconIndex = info & ICON_INDEX_MASK; /* selects icon palette and tile */
    u32 iconRow = info >> 4;                /* selects the text-script row */

    /* Copy this icon's palette into the slot's transfer buffer. */
    u32 paletteSrc = off_8049C84[iconIndex];
    u32 paletteDst = off_8049C70[slot];
    copy_words_CopyWords(paletteSrc, paletteDst, ICON_PALETTE_BYTES);

    /* Queue the slot's OAM entry: base tile plus palette bank. */
    u32 paletteBank = dword_8049C68[slot] << 12;
    u32 tile = ICON_TILE_BASE + byte_8049C58[iconIndex];
    u32 oamAttr = tile | paletteBank;
    queue_sprite_oam_entry(ICON_OAM_ATTR01 + slot * ICON_OAM_SLOT_STEP, oamAttr, ICON_OAM_LAYER, 0);

    /* Queue the text-row graphics and the slot's icon transfer. */
    queue_eight_word_transfer(A_eTextScript202BA04 + (iconRow << 9), ICON_GFX_VRAM + (slot << 9), ICON_GFX_BYTES);
    OamPairResult_sub_8132A50 pair =
        queue_oam_pair_sub_8132A50(PAIR_SPRITE_X, PAIR_SPRITE_Y + slot * PAIR_SPRITE_SLOT_HEIGHT, PAIR_SPRITE_PALETTE,
                                   PAIR_SPRITE_TILE + slot * PAIR_SPRITE_SLOT_TILES);
    values->maskOrNextX = pair.next_x;
    values->flagWordOrAttr = pair.last_attr2;
    values->flagBaseOrLayer = pair.layer;
    values->order = pair.order;
}

/* Run queue_slot_icon for each of the four slots. */
SlotIconValues queue_slot_icons(u32 order) {
    SlotIconValues values = {0, 0, 0, order};
    for (u32 slot = 0; slot < SLOT_COUNT; slot++) {
        queue_slot_icon(slot, &values);
    }
    return values;
}

void queue_all_slot_icons(void) {
    queue_slot_icons(0);
}

/* submenu_queueSlotIcons: no arguments. The loop always ends by comparing the slot number
 * with the slot count when they are equal, which gives the final flags. */
Next submenu_queueSlotIcons(void) {
    SlotIconValues values = queue_slot_icons(R3);
    R0 = values.maskOrNextX;
    R1 = values.flagWordOrAttr;
    R2 = values.flagBaseOrLayer;
    R3 = values.order;
    SET_FLAGS_CMP(SLOT_COUNT, SLOT_COUNT);
    RETURN_TO_CALLER();
}

/* ── list_copyTwoBlocksAndStoreCounts_8049CBC ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
u32 count_entries_to_end_marker(const u8 *entry);

enum {
    FIRST = 0,
    SECOND = 1,
    LIST_BYTES = 0x20,        /* size of each copied list */
    LIST_ENTRY_BYTES = 2,     /* the lists are counted in halfword steps */
    SECOND_LIST_OFFSET = 0x90 /* position of the second list in the block */
};

/* The two source lists in shared work RAM; layout as this function uses it. */
typedef struct {
    u8 unk_00[0x08];
    u8 FirstList[LIST_BYTES];
    u8 SecondList[LIST_BYTES];
} SharedListBuffer;

/* Copy both lists from the shared work RAM buffer into the block and store
 * each list's entry count. Returns the second list's count. */
static u32 copy_lists_and_count(ListBlock *block) {
    const SharedListBuffer *shared = (const SharedListBuffer *)&word_2001800;

    copy_bytes_backward(shared->FirstList, block->FirstList, LIST_BYTES);
    copy_bytes_backward(shared->SecondList, block->SecondList, LIST_BYTES);

    block->EntryCounts[FIRST] = count_entries_to_end_marker(block->FirstList);

    u32 second_count = count_entries_to_end_marker(block->SecondList);
    block->EntryCounts[SECOND] = second_count;
    return second_count;
}

void fill_block_status(ListBlock *block) {
    copy_lists_and_count(block);
}

/* list_copyTwoBlocksAndStoreCounts_8049CBC: 08049CBC-08049CF8 THUMB, bn6f asm03_2.s:6577
 *   inputs:  r5 lr
 *   outputs: c v r1 r2 r3 r5
 *   clobbers: nz r0 lr
 *   preserved: r4 r5 r6 r7 */
Next list_copyTwoBlocksAndStoreCounts_8049CBC(void) {
    u32 second_count = copy_lists_and_count(G(ListBlock, R5));
    R1 = SECOND_LIST_OFFSET;
    R2 = 0;
    R3 = R5 + SECOND_LIST_OFFSET + second_count * LIST_ENTRY_BYTES;
    RETURN_TO_CALLER();
}

/* ── chatbox_initTextLineBuffer_8049CF8 ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_words(u32 dst, u32 byte_count) {
    zero_fill_by_word(dst, byte_count);
}

u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_fill_halfwords(u32 dst, u32 count, u32 value) {
    fill_halfwords_HalfwordFill(dst, count, value);
}

enum {
    TEXT_LINE_HEADER_SIZE = 8,
    TEXT_LINE_SIZE = 0x20, /* bytes per line */
    FIRST_LINE_MARKER_INDEX = 0x10,
    SECOND_LINE_MARKER_INDEX = 0x14,
    BLANK_TILE_PAIR = 0xE5E5, /* two blank tile bytes */
    LINE_MARKER_TILE = 0xE6
};

/* Dialog-text work buffer, layout as this function uses it. */
typedef struct {
    u8 pad_00[TEXT_LINE_HEADER_SIZE];
    u8 FirstLine[TEXT_LINE_SIZE];
    u8 SecondLine[TEXT_LINE_SIZE];
} TextLineBuffer;

/* Clear the dialog-text work buffer, then fill each of its two lines with
 * blank tiles and place the line's marker byte. */
void init_work_buffer(void) {
    TextLineBuffer *buffer = (TextLineBuffer *)&word_2001800;

    call_zero_fill_words(A_word_2001800, sizeof(TextLineBuffer));

    call_fill_halfwords(A_word_2001800 + __builtin_offsetof(TextLineBuffer, FirstLine), TEXT_LINE_SIZE,
                        BLANK_TILE_PAIR);
    buffer->FirstLine[FIRST_LINE_MARKER_INDEX] = LINE_MARKER_TILE;

    call_fill_halfwords(A_word_2001800 + __builtin_offsetof(TextLineBuffer, SecondLine), TEXT_LINE_SIZE,
                        BLANK_TILE_PAIR);
    buffer->SecondLine[SECOND_LINE_MARKER_INDEX] = LINE_MARKER_TILE;
}

Next chatbox_initTextLineBuffer_8049CF8(void) {
    init_work_buffer();
    RETURN_TO_CALLER();
}

/* ── setByte2001802_8049D3A ── */
/* Set the flag byte at byte_2001802 to 1 (the enable flag, two bytes past word_2001800).
 * Returns the value written, which the caller reads back as the result. */
u32 set_flag_byte_2001802(void) {
    byte_2001802 = 1; /* Enable flag byte of the word_2001800 block */
    return 1;
}

Next setByte2001802_8049D3A(void) {
    set_flag_byte_2001802();
    RETURN_TO_CALLER();
}

/* ── chatbox_readStateFlagByte_8049D42 ── */
/* Reads the chatbox state flag byte (offset 2 of the word at 0x2001800). */
u32 load_status_byte(void) {
    return byte_2001802; /* State flag byte */
}

/* chatbox_readStateFlagByte_8049D42() -> state flag byte; the N/Z flags are set from it (tst) */
Next chatbox_readStateFlagByte_8049D42(void) {
    R0 = load_status_byte();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── copyTwoS200A290BlocksTo2001808_8049D4A ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* Byte sizes and offsets of the two palette slices in the animation source and buffer. */
enum {
    PALETTE_SLICE_BYTES = 0x20,   /* one tile block copied per call */
    SLICE_A_SOURCE_OFFSET = 0x70, /* first slice inside the compressed source table */
    SLICE_A_BUFFER_OFFSET = 0x08, /* first slice inside the staging buffer */
    SLICE_B_SOURCE_OFFSET = 0xD0, /* second slice inside the compressed source table */
    SLICE_B_BUFFER_OFFSET = 0x28, /* second slice inside the staging buffer */
};

/* Copy two 32-byte palette slices from the source table into the staging buffer: source +0x70 ->
 * buffer +0x08, then source +0xD0 -> buffer +0x28. */
static void copy_palette_slices(void) {
    const u8 *source = &eS200A290;
    u8 *buffer = (u8 *)&word_2001800;

    copy_bytes_backward(source + SLICE_A_SOURCE_OFFSET, buffer + SLICE_A_BUFFER_OFFSET, PALETTE_SLICE_BYTES);
    copy_bytes_backward(source + SLICE_B_SOURCE_OFFSET, buffer + SLICE_B_BUFFER_OFFSET, PALETTE_SLICE_BYTES);
}

void copy_palette_slices_to_buffer(void) {
    copy_palette_slices();
}

/* copyTwoS200A290BlocksTo2001808_8049D4A: no register inputs beyond lr. */
Next copyTwoS200A290BlocksTo2001808_8049D4A(void) {
    copy_palette_slices();
    RETURN_TO_CALLER();
}

/* ── storeNextRngSeed_8049D70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_8049D70(void) {
    return advance_rng_GetRNG().result;
}

/* Advance the RNG and save the low half of the new value as the stored seed. */
void store_random_seed(void) {
    u32 new_seed = call_GetRNG_sub_8049D70();
    word_2001800 = new_seed;
}

/* storeNextRngSeed_8049D70(void) */
Next storeNextRngSeed_8049D70(void) {
    store_random_seed();
    RETURN_TO_CALLER();
}

/* ── getHalfword2001800_8049D7C ── */
/* Reads the 16-bit value at word_2001800. ldrh zero-extends it into r0. */
u16 read_word_2001800_halfword(void) {
    return word_2001800;
}

/* getHalfword2001800_8049D7C(lr) -> r0 */
Next getHalfword2001800_8049D7C(void) {
    R0 = read_word_2001800_halfword();
    RETURN_TO_CALLER();
}

/* ── getWorkBufTriplePtrs ── */
/* getWorkBufTriplePtrs: returns three pointers into the work buffer at 0x02001800:
 * two slot areas inside it, and the start of the buffer itself. */

enum { WORK_BUF_SLOTS_A_OFFSET = 0x8, WORK_BUF_SLOTS_B_OFFSET = 0x28 };

WorkBufTriplePtrs get_work_buf_triple_ptrs(void) {
    u32 base = A_word_2001800;
    WorkBufTriplePtrs ptrs;
    ptrs.buf_a = base + WORK_BUF_SLOTS_A_OFFSET;
    ptrs.buf_b = base + WORK_BUF_SLOTS_B_OFFSET;
    ptrs.buf_c = base;
    return ptrs;
}

/* getWorkBufTriplePtrs(void) -> r0, r1, r2 (flags untouched; r3 is clobbered) */
Next getWorkBufTriplePtrs(void) {
    WorkBufTriplePtrs ptrs = get_work_buf_triple_ptrs();
    R0 = ptrs.buf_a;
    R1 = ptrs.buf_b;
    R2 = ptrs.buf_c;
    RETURN_TO_CALLER();
}

/* ── chatbox_expandWordTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_text_records(void);
/* generated wrapper: chatbox_buildTextRecordTable_803BEC0 calls its typed function build_text_records directly (C values, no guest registers) */
static inline void call_chatbox_buildTextRecordTable_803BEC0(void) {
    build_text_records();
}

/* Expand the word table by rebuilding the text record table.
 * Takes no arguments and produces no result. The original's push/pop
 * keeps r4-r7 intact, so the typed function leaves them alone. */
static void expand_word_table(void) {
    call_chatbox_buildTextRecordTable_803BEC0();
}

/* chatbox_expandWordTable: no inputs, no output registers to write. */
Next chatbox_expandWordTable(void) {
    expand_word_table();
    RETURN_TO_CALLER();
}

/* ── text_convertTwoStringsToIndices_8049DA0 ── */
u32 write_char_indices(CharIndexWords *dst, CharCode *src, s32 count);

enum {
    FIRST_STRING_MAX_CHARS = 8,
    SECOND_STRING_MAX_CHARS = 10,
};

/* Convert two halfword strings into character table indices: the string at
 * unk_2001808 goes to first_indices, then the one at unk_2001828 goes to
 * second_indices. */
static void convert_two_strings_to_indices(CharIndexWords *first_indices, CharIndexWords *second_indices) {
    write_char_indices(first_indices, unk_2001808, FIRST_STRING_MAX_CHARS);
    write_char_indices(second_indices, unk_2001828, SECOND_STRING_MAX_CHARS);
}

/* text_convertTwoStringsToIndices_8049DA0(r0 = first index buffer, r1 = second index buffer); r5-r7 are preserved */
Next text_convertTwoStringsToIndices_8049DA0(void) {
    convert_two_strings_to_indices(G(CharIndexWords, R0), G(CharIndexWords, R1));
    RETURN_TO_CALLER();
}

/* ── chatbox_convertTwoByteStringsToCharCodes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void convert_byte_string_to_char_codes(u8 *src, u16 *dst, u32 count, u32 fill_value);
/* generated wrapper: convertByteStringToCharCodes calls its typed function convert_byte_string_to_char_codes directly (C values, no guest registers) */
static inline void call_convertByteStringToCharCodes(u8 *src, u16 *dst, u32 count, u32 fill_value) {
    convert_byte_string_to_char_codes(src, dst, count, fill_value);
}

enum {
    FIRST_STRING_LENGTH = 8,    /* length passed for the first string */
    SECOND_STRING_LENGTH = 0xA, /* length passed for the second string */
    CHAR_CODE_FILL_ARG = 0x20   /* the converter's fill argument, the same for both strings */
};

/* Converts two byte-index strings to character codes for chatbox display,
 * first one and then the other. No results are returned. */
static void convert_two_byte_strings(u8 *first_src, u16 *first_dst, u8 *second_src, u16 *second_dst) {
    call_convertByteStringToCharCodes(first_src, first_dst, FIRST_STRING_LENGTH, CHAR_CODE_FILL_ARG);
    call_convertByteStringToCharCodes(second_src, second_dst, SECOND_STRING_LENGTH, CHAR_CODE_FILL_ARG);
}

/* chatbox_convertTwoByteStringsToCharCodes(source and destination of two strings) */
Next chatbox_convertTwoByteStringsToCharCodes(void) {
    convert_two_byte_strings(G(u8, R0), G(u16, R1), G(u8, R2), G(u16, R3));
    RETURN_TO_CALLER();
}

/* ── sub_8049DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8049DDC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    WORK_BLOCK_SIZE = 0x1B0,
    MAIN_STATE_AFTER_BLOCK_RESET = 0x4C,
    WORK_BLOCK_FIELD_24_INIT = 8,
    WORK_BLOCK_FIELD_26_INIT = 1
};

/* Clear the work block at eS200A290, switch the main jumptable to its next state
 * and set the block's first three halfword fields. */
void start_main_state_4c(u32 fieldValue) {
    call_ZeroFillByWord_sub_8049DDC(A_eS200A290, WORK_BLOCK_SIZE);

    *eToolkit.MainJumptableIndexPtr = MAIN_STATE_AFTER_BLOCK_RESET;

    word_200A2B2 = fieldValue;               /* block + 0x22 */
    word_200A2B4 = WORK_BLOCK_FIELD_24_INIT; /* block + 0x24 */
    word_200A2B6 = WORK_BLOCK_FIELD_26_INIT; /* block + 0x26 */
}

/* sub_8049DDC(r0 = value for the work block's +0x22 field)
 * r5 is left as it was on entry. */
Next sub_8049DDC(void) {
    start_main_state_4c(R0);
    RETURN_TO_CALLER();
}
