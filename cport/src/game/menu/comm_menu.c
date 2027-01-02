/*
 * menu/comm_menu.c
 * The link menu and its choice of link play.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── HandleCommMenu81291E8 ── */
/* register form: tail-call dispatch through CommMenuJumpTable81291FC.
   The handler address is loaded from the jump table at runtime (indexed by
   byte [r5+1]); there is no single callee name for GUEST_CALL.
   Original pattern: push {lr}; mov lr,pc; bx handler; pop {pc}. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void comm_menu_execute(u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    SP -= 4;
    ST32(SP, LR);                               /* push {lr} — save caller's return address */
    R1 = LD8(R5 + 1);                           /* handler index from comm-menu state byte */
    R0 = LD32(A_CommMenuJumpTable81291FC + R1); /* target handler entry point */
    LR = 0x081291F4;                            /* mov lr,pc — handler returns to pop {pc} */
    dispatch(R0);                               /* bx r0 — tail-call dispatch to handler */
    LR = LD32(SP);                              /* pop {pc} — restore caller's return address */
    SP += 4;
}

/* HandleCommMenu81291E8: dispatch to a comm-menu handler via jump table. */
Next HandleCommMenu81291E8(void) {
    comm_menu_execute(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initScene_8129248 ── */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zero_fill_vram_battle_initScene_8129248(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_zero_fill_byte_3001960_battle_initScene_8129248(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_zero_fill_gfx_30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_sub_8046664_call_sub_8129248(void) {
    reset_entity_records();
}

u32 load_and_start_cutscene(u32 callers_r5);

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

enum {
    SCENE_OVERLAY_PALETTE_ENTRY = 0x10, /* overlay palette slot used by the scene */
    SCENE_LCD_CONTROL = 0x1F40,         /* display control value for the scene */
    SCENE_INITIAL_STATE = 4,
    SCENE_INITIAL_COUNTDOWN = 0x3C,
    VARIANT_TABLE_INDEX = 0, /* entry of the variant table that is read */
    VARIANT_TABLE_END_MARKER = 0xFF
};

/* Init battle scene: clear VRAM/GFX, prime render info, start the opening cutscene,
 * then write the variant bytes from the dword_8129180 table into the state struct.
 * out_zero receives 0; out_variant_byte receives the variant byte read from the table. */
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state, u32 *out_zero,
                                   u32 *out_variant_byte) {
    RenderInfo *render_info;
    anim_table_read_result variant;

    call_zero_fill_vram_battle_initScene_8129248();
    call_zero_fill_byte_3001960_battle_initScene_8129248();
    call_zero_fill_gfx_30025c0();
    apply_overlay_palette(SCENE_OVERLAY_PALETTE_ENTRY);
    call_sub_8046664_call_sub_8129248();

    render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = SCENE_LCD_CONTROL;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    /* the state this scene runs on is the submenu state */
    load_and_start_cutscene(A_sSubmenu);

    state->unk_01 = SCENE_INITIAL_STATE;
    state->unk_02 = 0;
    eStruct200BC30.unk_0C = SCENE_INITIAL_COUNTDOWN;

    variant = read_anim_table_byte(VARIANT_TABLE_INDEX, dword_8129180);
    state->unk_17 = variant.index;
    state->unk_18 = variant.byte;
    state->unk_1B = 0;

    *out_zero = 0;
    *out_variant_byte = variant.byte;
}

Next battle_initScene_8129248(void) {
    u32 zero, variant_byte;

    init_battle_scene_sub_8129248(G(Rec_init_battle_scene_sub_8129248_state_r5, R5), &zero, &variant_byte);

    R0 = R3 = zero; /* the table index left by the read is also 0 */
    R1 = variant_byte;
    R2 = A_dword_8129180;
    /* carry and overflow come from the table read's end-marker compare; at index 0 the byte read is the one compared */
    SET_FLAGS_CMP(variant_byte, VARIANT_TABLE_END_MARKER);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dispatchBattleState_81292A8 ── */
void play_cutscene_setup(SubMenu *menu, EmotionRecord *scene_records, u32 bg_setup_value_b, u32 bg_setup_value_c);
void menu_input_update(SubMenu *menu);
void run_fade_pop_tick(SubMenu *record, u32 script_context, u32 tile_setup_third, u32 tile_setup_fourth);
void yesNoPrompt_update(SubMenu *menu, u32 spriteWord, u32 spriteExtra);
void update_entities_and_start_fade_out(SubMenu *menu);
void end_battle_save(BattleState *battle_state);
void battle_stopRfuAfterFade(SubMenu *submenu, u32 stop_mode_context, u32 stop_mode_value);

/* Steps of the comm menu's battle state, entries of the handler table off_81292BC (byte offsets). */
enum {
    COMM_BATTLE_INIT = 0x00,
    COMM_BATTLE_INPUT = 0x04,
    COMM_BATTLE_FADE_POP = 0x08,
    COMM_BATTLE_YES_NO = 0x0C,
    COMM_BATTLE_START_FADE_OUT = 0x10,
    COMM_BATTLE_SAVE = 0x14,
    COMM_BATTLE_STOP_RFU = 0x18
};

/* Values that the caller holds and the handlers only hand on. */
typedef struct {
    u32 script_context;
    u32 setup_first;
    u32 setup_second;
    u32 stop_context;
    u32 stop_value;
} CommBattleHeldValues;

/* Run the handler of the menu's current battle step. */
static void dispatch_battle_state(SubMenu *menu, CommBattleHeldValues held) {
    switch (menu->JumpOffset02) {
    case COMM_BATTLE_INIT:
        play_cutscene_setup(menu, (EmotionRecord *)(uintptr_t)A_byte_8129158, held.setup_first, held.setup_second);
        break;
    case COMM_BATTLE_INPUT:
        menu_input_update(menu);
        break;
    case COMM_BATTLE_FADE_POP:
        run_fade_pop_tick(menu, held.script_context, held.setup_first, held.setup_second);
        break;
    case COMM_BATTLE_YES_NO:
        yesNoPrompt_update(menu, held.script_context, held.setup_first);
        break;
    case COMM_BATTLE_START_FADE_OUT:
        update_entities_and_start_fade_out(menu);
        break;
    case COMM_BATTLE_SAVE:
        end_battle_save((BattleState *)menu);
        break;
    case COMM_BATTLE_STOP_RFU:
        battle_stopRfuAfterFade(menu, held.stop_context, held.stop_value);
        break;
    default: /* past the table: never stored */
        break;
    }
}

/* dispatchBattleState_81292A8(r5 = menu; r4, r6, r7, r9, r11 = values handed on) */
Next dispatchBattleState_81292A8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_battle_state(G(SubMenu, R5), (CommBattleHeldValues){R4, R6, R7, R9, R11});
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initFullCutscene_81292D8 ── */
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);
u32 screen_fade_active_flag(void);
void reset_entity_records(void);
void clear_eStruct200BC30(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
BgLoadSavedValues bg_LoadFullScreenTilesAndSetup(u32 loader_value, SubMenu *menu, u32 setup_value_b, u32 setup_value_c);
u32 hide_chatbox_visible(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 read_anti_tamper_flags(void);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    FADE_IS_ACTIVE = 1,      /* screen fade check: value that means "still running" */
    CUTSCENE_SHOWN_STEP = 4, /* menu step once the cutscene screen is set up */
    CUTSCENE_FADE_TYPE = 8,
    CUTSCENE_FADE_STEP = 0x10,
    CUTSCENE_FIRST_TEXT_SCRIPT = 0x5A,      /* script for the first cursor position */
    CUTSCENE_SECOND_TEXT_SCRIPT = 0x5B,     /* script for the second cursor position */
    CUTSCENE_FIRST_ALT_TEXT_SCRIPT = 0x5F,  /* replaces the first script */
    CUTSCENE_SECOND_ALT_TEXT_SCRIPT = 0x60, /* replaces the second script */
    PROGRESS_ALT_FIRST_SCRIPT = 1 << 0,
    PROGRESS_ALT_SECOND_SCRIPT = 1 << 1
};

/* Full-screen cutscene setup: draw the sprite, bail while a fade runs, load the
 * background, hide the chatbox, start a fade and run the matching text script.
 * The two setup values are handed on to the background loader. */
void play_cutscene_setup(SubMenu *menu, EmotionRecord *scene_records, u32 bg_setup_value_b, u32 bg_setup_value_c) {
    u32 sprite_row = 0;
    u32 sprite_table = 0;

    /* Draw the battle sprite if its visibility flag is set */
    sprite_drawIfFlagSet(menu, false, false, &sprite_row, &sprite_table);

    /* Bail while a screen-fade transition is in progress */
    if (screen_fade_active_flag() == FADE_IS_ACTIVE) {
        return;
    }

    /* Reset the scene records and advance the menu step */
    reset_entity_records();
    menu->JumpOffset02 = CUTSCENE_SHOWN_STEP;

    /* Clear the work struct, spawn the scene records, load the full-screen tiles.
     * The loader only hands its first value back, which is not used here. */
    clear_eStruct200BC30();
    walk_emotion_records(scene_records, 0, 0);
    menu = bg_LoadFullScreenTilesAndSetup(0, menu, bg_setup_value_b, bg_setup_value_c).menu;

    hide_chatbox_visible();
    set_screen_fade(CUTSCENE_FADE_TYPE, CUTSCENE_FADE_STEP, 0);

    /* Clear sub-state flag */
    menu->PaletteStep = 0;

    /* The cursor position picks the base script */
    u32 script_id = CUTSCENE_FIRST_TEXT_SCRIPT + menu->YesNoCursor;

    /* Game progress may swap in an alternate script */
    u32 progress_flags = read_anti_tamper_flags();
    if (progress_flags & PROGRESS_ALT_FIRST_SCRIPT) {
        if (script_id == CUTSCENE_FIRST_TEXT_SCRIPT) {
            script_id = CUTSCENE_FIRST_ALT_TEXT_SCRIPT;
        }
    } else if ((progress_flags & PROGRESS_ALT_SECOND_SCRIPT) && script_id == CUTSCENE_SECOND_TEXT_SCRIPT) {
        script_id = CUTSCENE_SECOND_ALT_TEXT_SCRIPT;
    }

    run_chatbox_text_script(script_id);
}

/* battle_initFullCutscene_81292D8(menu = r5); r4 is preserved */
Next battle_initFullCutscene_81292D8(void) {
    u32 saved = R4;
    play_cutscene_setup(G(SubMenu, R5), G(EmotionRecord, A_byte_8129158), R6, R7);
    R4 = saved;
    RETURN_TO_CALLER();
}

/* ── battle_submenuInputUpdate_812933C ── */
#define MENU_SCRIPT_TABLE dword_81293FC /* one dialogue script index per option */

enum {
    FADE_ACTIVE_FLAG = 1, /* value of the fade slot's flag while a fade runs */
    OPTION_COUNT = 2,
    CURSOR_MOVE_OPTIONS = 1,
    FIRST_OPTION_SCRIPT = 0x5A,
    SECOND_OPTION_SCRIPT = 0x5B,
    FIRST_OPTION_ALT_SCRIPT = 0x5F,
    SECOND_OPTION_ALT_SCRIPT = 0x60,
    FIRST_OPTION_ALT_FLAG = 1 << 0, /* game state flags that swap in the other dialogue */
    SECOND_OPTION_ALT_FLAG = 1 << 1,
    CANCEL_SOUND = 0x83,
    CANCEL_EXIT_SELECTION = 0x40,
    EXIT_JUMP_OFFSET = 8, /* menu state entered by the first option */
    ITEM_JUMP_OFFSET = 8, /* menu step entered by the other option */
    MENU_FADE_TYPE = 0xC,
    MENU_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_battle_submenuInputUpdate_812933C = 0
};

u32 screen_fade_active_flag(void);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
u32 read_anti_tamper_flags(void);
u32 run_chatbox_text_script(u32 script_idx);
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void eStruct200BC30_store_jump_offset00(u8 offset);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 r2);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 position_option_sprite_submenu_positionOptionSprite(u8 *submenu, u32 option_offset);

/*
 * Battle-menu input handler: processes cursor movement and button presses
 * (A = confirm current option, B = exit submenu).  menu is the menu state block.
 */
void menu_input_update(SubMenu *menu) {
    if (screen_fade_active_flag() != FADE_ACTIVE_FLAG) {
        u32 pressed = eToolkit.JoypadPtr->Pressed;
        u32 cursor = menu->YesNoCursor;
        CursorMove result;
        result = move_cursor_up_down(pressed, OPTION_COUNT, CURSOR_MOVE_OPTIONS, cursor);

        if (result.index != cursor) {
            /* Cursor moved to a different option: show its dialogue */
            menu->YesNoCursor = result.index;
            u32 script = MENU_SCRIPT_TABLE[result.index];
            u32 game_flags = read_anti_tamper_flags();
            if ((game_flags & FIRST_OPTION_ALT_FLAG) && script == FIRST_OPTION_SCRIPT) {
                script = FIRST_OPTION_ALT_SCRIPT;
            }
            if ((game_flags & SECOND_OPTION_ALT_FLAG) && script == SECOND_OPTION_SCRIPT) {
                script = SECOND_OPTION_ALT_SCRIPT;
            }
            run_chatbox_text_script(script);
        } else if (read_pressed_buttons() & JOYPAD_A) {
            /* Confirm the currently highlighted option */
            play_sound_effect(SOUND_MENU_SELECT, result.wrap_or_sound);
            if (menu->YesNoCursor == 0) {
                /* "Exit" selected: reset state and fade out */
                eStruct200BC30_store_jump_offset00(0);
                menu->JumpOffset01 = EXIT_JUMP_OFFSET;
                menu->JumpOffset02 = 0;
                menu->JumpOffset03 = 0;
                menu->PaletteStep = 0;
                set_screen_fade(MENU_FADE_TYPE, MENU_FADE_STEP,
                                FIRST_FADE_SLOT_OFFSET_battle_submenuInputUpdate_812933C);
            } else {
                /* A submenu item: advance and fade */
                menu->JumpOffset02 = ITEM_JUMP_OFFSET;
                menu->YesNoCursorCopy = 0;
                set_screen_fade(MENU_FADE_TYPE, MENU_FADE_STEP,
                                FIRST_FADE_SLOT_OFFSET_battle_submenuInputUpdate_812933C);
            }
        } else if (read_pressed_buttons() & JOYPAD_B) {
            /* Cancel: back out of the menu */
            play_sound_effect(CANCEL_SOUND, result.wrap_or_sound);
            submenu_confirm_exit_and_fade(CANCEL_EXIT_SELECTION, menu, result.wrap_or_sound);
            set_screen_fade(MENU_FADE_TYPE, MENU_FADE_STEP, FIRST_FADE_SLOT_OFFSET_battle_submenuInputUpdate_812933C);
        }
    }

    /* Always run entity and sprite updates, then place the option sprite */
    run_all_update_handlers();
    update_estruct_sprites();
    position_option_sprite_submenu_positionOptionSprite(&menu->idx_00, offsetof(SubMenu, YesNoCursor));
}

/* battle_submenuInputUpdate_812933C(r5 = menu state ptr, r10 = toolkit ptr) */
Next battle_submenuInputUpdate_812933C(void) {
    u32 saved_r4 = R4, menu_addr = R5, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    menu_input_update(G(SubMenu, R5));
    R4 = saved_r4, R5 = menu_addr, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── scene_runFadePopTick_8129400 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_scene_runFadePopTick_8129400(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void reset_entity_records(void);

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC(void) {
    clear_eStruct200BC30();
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

BgLoadSavedValues bg_LoadFullScreenTilesAndSetup(u32 kept_first, SubMenu *kept_second, u32 kept_third, u32 kept_fourth);
u32 hide_chatbox_visible(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 run_chatbox_text_script(u32 script_idx);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 position_option_sprite_submenu_positionOptionSprite(u8 *submenu, u32 option_offset);

/* Constants of the pop-up fade scene. */
enum {
    FADE_PHASE_SETUP = 0xC,    /* phase written when a fade-pop begins */
    POP_FADE_TYPE = 0x8,       /* screen fade type of the pop-up */
    POP_FADE_STEP = 0x10,      /* screen fade step value */
    CURSOR_OPTION_OFFSET = 0xD /* sub-menu byte that selects the option sprite's slot */
};
#define SCENE_SPAWN_TABLE A_byte_8129168 /* entity spawn table for this scene */
#define POP_SCRIPT_TABLE  dword_8129450  /* step index -> chatbox script id */

/* Scene tick for the pop-up fade. Unless the screen fade flag reads active, reset the
 * scene record, set up the fade-pop scene and play the pop-up script for the current
 * step. Every tick, update the entities and position the option sprite. */
void run_fade_pop_tick(SubMenu *record, u32 script_context, u32 tile_setup_third, u32 tile_setup_fourth) {
    if (!call_IsScreenFadeActive_scene_runFadePopTick_8129400()) {
        /* Reset the record and set up the fade-pop scene. */
        reset_entity_records();
        record->YesNoCursor = 0;
        record->JumpOffset02 = FADE_PHASE_SETUP;
        call_clearStruct200BC30_803EBAC();
        call_battle_spawnEStructRecordsFromTable_80465A0(SCENE_SPAWN_TABLE);

        BgLoadSavedValues saved =
            bg_LoadFullScreenTilesAndSetup(script_context, record, tile_setup_third, tile_setup_fourth);
        hide_chatbox_visible();
        /* The two zeros are only handed back in the result, which is not used. */
        set_screen_fade(POP_FADE_TYPE, POP_FADE_STEP, 0);

        /* Play the pop-up script that the record's step selects. */
        u32 pop_script_id = POP_SCRIPT_TABLE[saved.menu->YesNoCursor];
        run_chatbox_text_script(pop_script_id);
    }

    /* Every tick: run the entity updates and place the option sprite. */
    run_all_update_handlers();
    update_estruct_sprites();
    position_option_sprite_submenu_positionOptionSprite((u8 *)record, CURSOR_OPTION_OFFSET);
}

/* scene_runFadePopTick_8129400: r5 = scene record. r10 and r11 are left as the
 * callees leave them; the other kept registers are put back after the call. */
Next scene_runFadePopTick_8129400(void) {
    u32 record = R5, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    run_fade_pop_tick(G(SubMenu, record), R4, R6, kept_r7);
    R5 = record;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    RETURN_TO_CALLER();
}

/* ── menu_yesNoPromptUpdate ── */
u32 screen_fade_active_flag(void);
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
u32 run_chatbox_text_script(u32 script_idx);
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void zero_fill_keep_byte(void);
void eStruct200BC30_store_jump_offset00(u8 offset);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void position_option_sprite(SubMenu *submenu, u32 index);

enum {
    CURSOR_OPTION_COUNT = 2,       /* entries each cursor direction moves over */
    CURSOR_OPTIONS_WRAP = 1,       /* option word given to the cursor movers */
    LIST_CURSOR = 2,               /* selection that skips the left/right step */
    PHASE_CLOSE_PROMPT = 8,        /* prompt phase after a yes/no choice */
    STATE_CONFIRMED = 0x14,        /* prompt state after A on a list entry */
    STATE_CANCELLED = 0x18,        /* prompt state after B */
    JUMP_OFFSET_FIRST_CHOICE = 4,  /* jump offset when option 0 is confirmed */
    JUMP_OFFSET_SECOND_CHOICE = 8, /* jump offset when option 1 is confirmed */
    PROMPT_FADE_TYPE = 0xC,        /* screen fade that closes the prompt */
    PROMPT_FADE_STEP = 0x10,
    OPTION_SPRITE_CURSOR_FIELD = 0xD /* work area entry that places the option sprite */
};

/* Current joypad state: buttons pressed this frame. */
static u32 yesNo_pressedButtons(void) {
    return eToolkit.JoypadPtr->Pressed;
}

/* A confirms the selection, B cancels. Either one closes the prompt with a fade. */
static void yesNo_handleButtons(SubMenu *menu, u32 soundParam) {
    u32 jumpOffset;

    if (read_pressed_buttons() & JOYPAD_A) {
        play_sound_effect(SOUND_MENU_SELECT, soundParam);
        if (menu->YesNoCursor <= 1) {
            /* Yes/No: reset the state bytes and hand off to the jump offset. */
            zero_fill_keep_byte();
            jumpOffset = (menu->YesNoCursor != 0) ? JUMP_OFFSET_SECOND_CHOICE : JUMP_OFFSET_FIRST_CHOICE;
            eStruct200BC30_store_jump_offset00(jumpOffset);
            menu->JumpOffset01 = PHASE_CLOSE_PROMPT;
            menu->JumpOffset02 = 0;
            menu->JumpOffset03 = 0;
        } else {
            menu->JumpOffset02 = STATE_CONFIRMED;
        }
        set_screen_fade(PROMPT_FADE_TYPE, PROMPT_FADE_STEP, 0);
        return;
    }

    if (!(read_pressed_buttons() & JOYPAD_B)) {
        return;
    }
    play_sound_effect(SOUND_EXIT_SUBMENU, soundParam);
    menu->JumpOffset02 = STATE_CANCELLED;
    set_screen_fade(PROMPT_FADE_TYPE, PROMPT_FADE_STEP, 0);
}

/* Up/down list navigation. An unchanged selection falls through to the buttons.
 * Returns the list row that was selected on entry. */
static u32 yesNo_updownOrButtons(SubMenu *menu) {
    u32 rowIndex = menu->YesNoCursor >> 1;
    CursorMove move = move_cursor_up_down(yesNo_pressedButtons(), CURSOR_OPTION_COUNT, CURSOR_OPTIONS_WRAP, rowIndex);
    u32 index;

    if (rowIndex == move.index) {
        yesNo_handleButtons(menu, move.wrap_or_sound);
        return rowIndex;
    }

    index = move.index << 1;
    menu->YesNoCursor = index;
    if (index == 0) {
        /* Index 0 restores the saved copy of the selection. */
        menu->YesNoCursor = menu->YesNoCursorCopy;
    }
    run_chatbox_text_script(dword_8129528[index]);
    return rowIndex;
}

/* One frame of the yes/no prompt. The two sprite words are handed on to the option sprite
 * placement; cursor handling replaces the first with the selection it started from. */
void yesNoPrompt_update(SubMenu *menu, u32 spriteWord, u32 spriteExtra) {
    bool moved = false;

    if (screen_fade_active_flag() != 1) {
        /* List mode skips the left/right step. */
        if (menu->YesNoCursor != LIST_CURSOR) {
            u32 cursor = menu->YesNoCursor;
            CursorMove move =
                move_cursor_left_right(yesNo_pressedButtons(), CURSOR_OPTION_COUNT, CURSOR_OPTIONS_WRAP, cursor);
            spriteWord = cursor;
            if (cursor != move.index) {
                menu->YesNoCursor = move.index;
                menu->YesNoCursorCopy = move.index;
                moved = true;
            }
        }
        if (!moved) {
            spriteWord = yesNo_updownOrButtons(menu);
        }
    }

    run_all_update_handlers();
    update_estruct_sprites();
    position_option_sprite(menu, OPTION_SPRITE_CURSOR_FIELD);
}

Next menu_yesNoPromptUpdate(void) {
    u32 object = R5, saved8 = R8, saved9 = R9, saved12 = R12;
    yesNoPrompt_update(G(SubMenu, object), R4, R6);
    R5 = object;
    R8 = saved8;
    R9 = saved9;
    R12 = saved12;
    RETURN_TO_CALLER();
}

/* ── battle_updateEntitiesAndStartFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_battle_updateEntitiesAndStartFadeOut(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_updateEntitiesAndStartFadeOut(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_battle_updateEntitiesAndStartFadeOut(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum {
    STATE_FADING_OUT = 0x0C, /* state entered once the fade-out is started */
    FADE_OUT_TYPE = 8,       /* screen fade type used for this fade-out */
    FADE_OUT_STEP = 0x10     /* screen fade step per frame */
};

/* Update all entities and their sprites; once no screen fade is running,
 * advance the state and start the fade-out. */
void update_entities_and_start_fade_out(SubMenu *menu) {
    call_entity_runAllUpdateHandlers_80465BC_battle_updateEntitiesAndStartFadeOut();
    update_estruct_sprites();

    if (call_IsScreenFadeActive_battle_updateEntitiesAndStartFadeOut()) {
        return;
    }

    menu->JumpOffset02 = STATE_FADING_OUT;
    call_SetScreenFade_battle_updateEntitiesAndStartFadeOut(FADE_OUT_TYPE, FADE_OUT_STEP);
}

Next battle_updateEntitiesAndStartFadeOut(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    update_entities_and_start_fade_out(G(SubMenu, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_endBattleSave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_battle_endBattleSave(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_endBattleSave(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_battle_endBattleSave(void) {
    hide_chatbox_visible();
}

InitSaveStateResult init_save_state_block(u32 entry_value);
/* generated wrapper: initSaveStateBlock_8048F9C calls its typed function init_save_state_block directly (C values, no guest registers) */
static inline void call_initSaveStateBlock_8048F9C_battle_endBattleSave(u32 entry_value) {
    init_save_state_block(entry_value);
}

enum {
    BATTLE_STATE_PHASE_END_BATTLE_SAVE = 8 /* phase that hands off to the extra-save flow */
};

/* Run one more frame of battle entity and sprite updates at the end of a battle.
 * Once the screen fade is no longer active, also hide the chatbox, set the
 * battle state phase to the extra-save phase and initialise save state block 1. */
void end_battle_save(BattleState *battle_state) {
    call_entity_runAllUpdateHandlers_80465BC_battle_endBattleSave();
    update_estruct_sprites();

    if (call_IsScreenFadeActive_battle_endBattleSave()) {
        return;
    }

    call_chatbox_8040818_battle_endBattleSave();
    battle_state->StatePhase = BATTLE_STATE_PHASE_END_BATTLE_SAVE;
    call_initSaveStateBlock_8048F9C_battle_endBattleSave(1);
}

/* battle_endBattleSave(battle state block) */
Next battle_endBattleSave(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    end_battle_save(G(BattleState, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_frameUpdateAndStopRfuAfterFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade
call_IsScreenFadeActive_battle_frameUpdateAndStopRfuAfterFade(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade){
        (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1,
        ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0};
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_battle_frameUpdateAndStopRfuAfterFade(void) {
    return read_jump_offset00().offset_byte;
}

void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);

enum {
    /* Thumb return address of the wait call, which is the last call of this function */
    WAIT_REQ_RETURN_ADDRESS = 0x08129595
};

/* Runs the per-frame entity and sprite updates. Once the screen fade has
 * finished, updates the submenu state, and if the jump offset is non-zero,
 * stops RFU mode and waits for the request to finish. */
void battle_stopRfuAfterFade(SubMenu *submenu, u32 stop_mode_context, u32 stop_mode_value) {
    run_all_update_handlers();
    update_estruct_sprites();

    /* The fade is still running, so there is nothing to finish. */
    if (call_IsScreenFadeActive_battle_frameUpdateAndStopRfuAfterFade().z) {
        return;
    }

    submenu->JumpOffset02 = 0;
    submenu->YesNoCursor = 1;

    if (call_eStruct200BC30_getJumpOffset00_battle_frameUpdateAndStopRfuAfterFade() == 0) {
        return;
    }

    request_stop_mode(stop_mode_context, stop_mode_value);
    rfu_wait_req_complete(WAIT_REQ_RETURN_ADDRESS);
}

Next battle_frameUpdateAndStopRfuAfterFade(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    battle_stopRfuAfterFade(G(SubMenu, R5), R9, R11);
    R4 = savedR4, R5 = savedR5, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── menu_screens3Dispatch ── */
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);
void menu_runScreens3Step(SubMenu *menu, u32 entryScratch, const u8 *entryPairList, u32 *keptObject, u32 *keptScratch);
void run_battle_state_battle_dispatchAiSubState_8129658(SubMenu *object, u32 object_addr, u32 text_context,
                                                        u32 *queue_word);
void battle_dispatch_and_post(SubMenu *menu);
void battle_ai_step(ObjectHeader *obj, u32 *cursorRow, u32 entryFlags, u32 initialized, u32 *queueWord);
void dispatch_text_box_command(ObjectHeader *header, SubMenu *menu, u32 overflow, u32 *queue_word);
void run_menu_step(SubMenu *menu);
void update_scene_until_fade_done(SubMenu *state, bool carry, bool overflow, u32 row, u32 table);

/* Byte offsets into the screen-3 routine table, as held in the menu's JumpOffset02. */
enum {
    SCREEN_STEP_TICK = 0x00,
    SCREEN_STEP_AI_SUB_STATE = 0x04,
    SCREEN_STEP_BATTLE_PHASE = 0x08,
    SCREEN_STEP_AI_MENU = 0x0C,
    SCREEN_STEP_TEXT_BOX = 0x10,
    SCREEN_STEP_MENU_FIRST = 0x14,
    SCREEN_STEP_MENU_SECOND = 0x18,
    SCREEN_STEP_MENU_THIRD = 0x1C,
    SCREEN_STEP_FADE_WAIT = 0x20
};

/* Menu screen 3 dispatch. If the menu's step byte is nonzero, draw the sprite
 * first. Then run the screen routine that the same byte selects. */
static void menu_screens3_run(SubMenu *menu, const u8 *pair_list, u32 text_context, bool carry, bool overflow,
                              u32 *row_word, u32 *table_word, u32 *cursor_word, u32 *object_word, u32 *update_word) {
    u32 object_address;
    u32 update_value;

    if (menu->JumpOffset02 != 0) {
        SpriteDrawFlags flags = sprite_drawIfFlagSet(menu, carry, overflow, row_word, table_word);
        carry = flags.carry;
        overflow = flags.overflow;
    }

    object_address = *object_word;
    update_value = *update_word;

    switch (menu->JumpOffset02) {
    case SCREEN_STEP_TICK:
        /* this step alone hands back a new object and update value */
        menu_runScreens3Step(menu, update_value, pair_list, object_word, update_word);
        break;
    case SCREEN_STEP_AI_SUB_STATE:
        run_battle_state_battle_dispatchAiSubState_8129658(menu, object_address, *cursor_word, table_word);
        *object_word = object_address;
        *update_word = update_value;
        break;
    case SCREEN_STEP_BATTLE_PHASE:
        battle_dispatch_and_post(menu);
        break;
    case SCREEN_STEP_AI_MENU:
        battle_ai_step((ObjectHeader *)menu, cursor_word, *row_word, *table_word, table_word);
        *object_word = object_address;
        *update_word = update_value;
        break;
    case SCREEN_STEP_TEXT_BOX:
        dispatch_text_box_command((ObjectHeader *)menu, menu, overflow, table_word);
        *object_word = object_address;
        *update_word = update_value;
        break;
    case SCREEN_STEP_MENU_FIRST:
    case SCREEN_STEP_MENU_SECOND:
    case SCREEN_STEP_MENU_THIRD:
        run_menu_step(menu);
        *object_word = object_address;
        *update_word = update_value;
        break;
    case SCREEN_STEP_FADE_WAIT:
        update_scene_until_fade_done(menu, carry, overflow, *row_word, *table_word);
        *object_word = object_address;
        *update_word = update_value;
        break;
    default:
        break; /* past the routine table: out of domain */
    }
}

Next menu_screens3Dispatch(void) {
    u32 saved8 = R8, saved9 = R9;
    menu_screens3_run(G(SubMenu, R5), G(u8, A_byte_812913C), R6, CARRY_FLAG(), OVERFLOW_FLAG(), &R2, &R3, &R4, &R5,
                      &R12);
    R8 = saved8, R9 = saved9;
    RETURN_TO_CALLER();
}

/* ── menu_runScreens3Step_81295D8 ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
InitSaveStateResult init_save_state_block(u32 entry_value);
u32 screens3_load_background_tiles(void);
void load_entry_pair_table(const u8 *list);
void queue_object_oam_frame(u8 *obj, u32 table_index);
u32 load_entity_jump_offset00_gfx(SubMenu *entity);
u32 run_chatbox_text_script(u32 script_idx);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_menu_runScreens3Step_81295D8(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_menu_runScreens3Step_81295D8(void) {
    return read_jump_offset00().offset_byte;
}

u32 load_status_byte(void);
/* generated wrapper: chatbox_readStateFlagByte_8049D42 calls its typed function load_status_byte directly (C values, no guest registers) */
static inline bool call_sub_8049D42(void) {
    u32 result = load_status_byte();
    return result == 0;
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

enum {
    MENU_FLAG_SAVE_STATE_STARTED = 0x04,
    NEXT_MENU_STATE = 4,
    SETUP_DONE_SUBSTATE = 4,
    SAVE_STATE_ARG = 1,
    OAM_FRAME_TABLE_INDEX = 0x0E,
    SCREEN_PROMPT_TEXT_SCRIPT = 1,
    SCREEN_CHATBOX_FLAGS = 0x40,
    SCREEN_FADE_TYPE = 8,
    SCREEN_FADE_STEP = 0x10
};

/* menu_runScreens3Step_81295D8: 081295D8-08129658 THUMB, bn6f asm33.s:13006
 *
 * Per-frame step of the screen-3 menu. Runs the update handlers, then waits for
 * the screen fade. Once the fade is over it either finishes the step (clearing or
 * setting a menu flag) or sets up the screen and starts a new fade. */

/* Set up the screen's tiles and entry tables, then start a fade-in. */
static void loadScreensAndStartFade(SubMenu *menu, const u8 *entryPairList, u32 *keptObject) {
    screens3_load_background_tiles();
    /* The menu object stays current across the tile load. */
    *keptObject = (uintptr_t)menu;

    load_entry_pair_table(entryPairList);
    queue_object_oam_frame((u8 *)menu, OAM_FRAME_TABLE_INDEX);

    menu->JumpOffset02 = SETUP_DONE_SUBSTATE;
    menu->JumpOffset03 = 0;

    load_entity_jump_offset00_gfx(menu);

    /* The text script may leave a different current object behind. */
    run_chatbox_text_script(SCREEN_PROMPT_TEXT_SCRIPT);

    call_chatbox_set_eFlags2009F38(SCREEN_CHATBOX_FLAGS);

    /* The fade's leftover values are not used here. */
    set_screen_fade(SCREEN_FADE_TYPE, SCREEN_FADE_STEP, 0);
}

void menu_runScreens3Step(SubMenu *menu, u32 entryScratch, const u8 *entryPairList, u32 *keptObject, u32 *keptScratch) {
    run_all_update_handlers();
    update_estruct_sprites();
    /* The sprite update keeps the current object and the scratch value. */
    *keptObject = (uintptr_t)menu;
    *keptScratch = entryScratch;

    /* Nothing to do while the fade is idle. */
    if (call_IsScreenFadeActive_menu_runScreens3Step_81295D8()) {
        return;
    }

    /* Start the screen setup unless a jump offset is pending and the
     * sub-state check passes. */
    s32 jumpOffset = call_eStruct200BC30_getJumpOffset00_menu_runScreens3Step_81295D8();
    if (jumpOffset <= 0 || !call_sub_8049D42()) {
        loadScreensAndStartFade(menu, entryPairList, keptObject);
        return;
    }

    if (menu->MenuFlags & MENU_FLAG_SAVE_STATE_STARTED) {
        /* Save state already prepared: clear the flag and finish the step. */
        menu->MenuFlags &= ~MENU_FLAG_SAVE_STATE_STARTED;
        menu->JumpOffset01 = NEXT_MENU_STATE;
        menu->JumpOffset02 = 0;
        return;
    }

    /* Prepare the save-state block, then remember that it was done. */
    init_save_state_block(SAVE_STATE_ARG);
    menu->MenuFlags |= MENU_FLAG_SAVE_STATE_STARTED;
}

/* Thin adapter for the game's entry point. */
Next menu_runScreens3Step_81295D8(void) {
    u32 savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9;
    menu_runScreens3Step(G(SubMenu, R5), R12, G(u8, A_byte_812913C), &R5, &R12);
    R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAiSubState_8129658 ── */
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);
void clear_chatbox_after_fade(Chatbox *chatbox);
void update_chatbox_mode(u32 text_context, Chatbox *chatbox);
void submenu_cursor_and_buttons(SubMenu *menu);
void battle_object_advance_state3_if_anim_done(BattleObject *battleObject);
u32 update_chip_anim(BattleObject *object, u32 object_addr);
u32 release_chip_slots_if_idle(SubMenu *obj);
void battle_runSubsystemSlice(SubMenu *submenu);

/* Byte offsets into the state handler table, and the frame update's argument. */
enum {
    STATE_WAIT_FADE = 0x0,
    STATE_CHATBOX_TICK = 0x4,
    STATE_CURSOR_INPUT = 0x8,
    STATE_ADVANCE_WHEN_ANIM_DONE = 0xC,
    STATE_CHIP_ANIM = 0x10,
    STATE_RELEASE_CHIP_SLOTS = 0x14,
    STATE_RUN_SUBSYSTEMS = 0x18,
    FRAME_UPDATE_ANIM_TABLE_INDEX = 0xE
};

/* Runs the handler for the object's current state, then the battle frame update. */
void run_battle_state_battle_dispatchAiSubState_8129658(SubMenu *object, u32 object_addr, u32 text_context,
                                                        u32 *queue_word) {
    switch (object->JumpOffset03) {
    case STATE_WAIT_FADE:
        clear_chatbox_after_fade((Chatbox *)object);
        break;
    case STATE_CHATBOX_TICK:
        update_chatbox_mode(text_context, (Chatbox *)object);
        break;
    case STATE_CURSOR_INPUT:
        submenu_cursor_and_buttons(object);
        break;
    case STATE_ADVANCE_WHEN_ANIM_DONE:
        battle_object_advance_state3_if_anim_done((BattleObject *)object);
        break;
    case STATE_CHIP_ANIM:
        update_chip_anim((BattleObject *)object, object_addr);
        break;
    case STATE_RELEASE_CHIP_SLOTS:
        release_chip_slots_if_idle(object);
        break;
    case STATE_RUN_SUBSYSTEMS:
        battle_runSubsystemSlice(object);
        break;
    default:
        break; /* past the end of the handler table: not a valid state */
    }
    run_battle_frame_battle_runFrameUpdate((u8 *)object, FRAME_UPDATE_ANIM_TABLE_INDEX, queue_word);
}

/* battle_dispatchAiSubState_8129658: runs the current state's handler, then the frame update.
 * r5 is the battle object. */
Next battle_dispatchAiSubState_8129658(void) {
    u32 object = R5, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    run_battle_state_battle_dispatchAiSubState_8129658(G(SubMenu, object), object, R4, &R3);
    R5 = object, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── chatbox_waitFadeThenAdvance_812968C ── */
/* Chatbox flag bit cleared once the screen fade has finished, and the sub-state the chatbox advances to. */
enum {
    CHATBOX_FLAG_FADE_WAIT = 0x40,
    CHATBOX_SUBSTATE_AFTER_FADE = 4,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_812968C(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38(u32 mask) {
    clear_eflags_bits(mask);
}

/* Clears the chatbox fade-wait flag and moves the chatbox to its advance sub-state
 * when no screen fade is in progress. Z set from IsScreenFadeActive means the
 * fade is still running, so nothing is done. */
void clear_chatbox_after_fade(Chatbox *chatbox) {
    if (call_IsScreenFadeActive_sub_812968C()) {
        return;
    }
    call_chatbox_clear_eFlags2009F38(CHATBOX_FLAG_FADE_WAIT);
    chatbox->SubState = CHATBOX_SUBSTATE_AFTER_FADE;
}

/* chatbox_waitFadeThenAdvance_812968C(chatbox = R5) -> none */
Next chatbox_waitFadeThenAdvance_812968C(void) {
    clear_chatbox_after_fade(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── sub_81296A0 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 run_table_script(u32 text_context, Chatbox *chatbox);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Chatbox mask flags tested by sub_81296A0 (game-side meanings not yet identified). */
#define CHATBOX_FLAG_MODE_A 0x08
#define CHATBOX_FLAG_MODE_B 0x20
#define CHATBOX_FLAG_EXTRA  0x110

/* Screen fade started when the MODE_B and EXTRA flags are both set. */
#define MODE_B_SCREEN_FADE_ID    0x0C
#define MODE_B_SCREEN_FADE_TIMER 0x10

/* Pick a chatbox mode from the flag checks. The first set flag decides the
 * path: MODE_A is written to SubState and the table script runs; otherwise,
 * if MODE_B and EXTRA are both set, MODE_B is written to CurrLine and the
 * screen fades. */
void update_chatbox_mode(u32 text_context, Chatbox *chatbox) {
    if (!call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_MODE_A)) {
        chatbox->SubState = CHATBOX_FLAG_MODE_A;
        run_table_script(text_context, chatbox);
        return;
    }
    if (call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_MODE_B)) {
        return;
    }
    if (call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_EXTRA)) {
        return;
    }
    chatbox->CurrLine = CHATBOX_FLAG_MODE_B;
    /* The zero arguments are pass-through values that a real fade id does not use. */
    set_screen_fade(MODE_B_SCREEN_FADE_ID, MODE_B_SCREEN_FADE_TIMER, 0);
}

/* sub_81296A0: chatbox phase-4 tick. Thin adapter. */
Next sub_81296A0(void) {
    update_chatbox_mode(R4, G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── menu_submenuHandleCursorAndButtons_81296D8 ── */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_81296D8(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_81296D8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
u32 run_table_script(u32 text_context, Chatbox *chatbox);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    SUBMENU_ENTRY_COUNT_menu_submenuHandleCursorAndButtons_81296D8 = 3,
    SUBMENU_CURSOR_OPTIONS_menu_submenuHandleCursorAndButtons_81296D8 = 1,
    SUBMENU_PHASE_CONFIRM = 0xC,
    SUBMENU_PHASE_EXIT = 0x18,
    EXIT_FADE_TYPE = 0xC,
    EXIT_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_menu_submenuHandleCursorAndButtons_81296D8 = 0
};

/* Handle cursor movement and A/B button presses on a menu sub-page. */
void submenu_cursor_and_buttons(SubMenu *menu) {
    u32 pressed = eToolkit.JoypadPtr->Pressed;
    u32 cursor = menu->PaletteStep;

    CursorMove move = move_cursor_up_down(pressed, SUBMENU_ENTRY_COUNT_menu_submenuHandleCursorAndButtons_81296D8,
                                          SUBMENU_CURSOR_OPTIONS_menu_submenuHandleCursorAndButtons_81296D8, cursor);

    if (move.index != cursor) {
        /* Cursor moved: commit new index and redraw the list. */
        menu->PaletteStep = move.index;
        run_table_script(cursor, (Chatbox *)menu);
        return;
    }

    /* Cursor stayed – check A button to confirm selection. */
    if (!call_IsButtonPressed_sub_81296D8(JOYPAD_A)) {
        call_PlaySoundEffect_sub_81296D8(SOUND_MENU_SELECT, move.wrap_or_sound);
        menu->JumpOffset03 = SUBMENU_PHASE_CONFIRM;
        menu->MenuFlags |= 1;
        menu->Unk_1c = 0;
        menu->NextIndex = 0;
    } else if (!call_IsButtonPressed_sub_81296D8(JOYPAD_B)) {
        /* B: exit sub-menu with fade-out. */
        call_PlaySoundEffect_sub_81296D8(SOUND_EXIT_SUBMENU, move.wrap_or_sound);
        menu->JumpOffset03 = SUBMENU_PHASE_EXIT;
        set_screen_fade(EXIT_FADE_TYPE, EXIT_FADE_STEP, FIRST_FADE_SLOT_menu_submenuHandleCursorAndButtons_81296D8);
    }
    /* Neither A nor B: nothing to do. */
}

/* menu_submenuHandleCursorAndButtons_81296D8(r5=menu, r10=toolkit) -> r4, r5; r4 r6 r7 r10 preserved */
Next menu_submenuHandleCursorAndButtons_81296D8(void) {
    u32 saved_r4 = R4;
    submenu_cursor_and_buttons(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_object_advanceState3_8129738 ── */
enum {
    CHIP_SELECT_ENTRY_SLOTS = 3,       /* chip-select entry slots walked by the chip animation */
    BATTLE_OBJECT_STATE_ANIM_DONE = 3, /* state entered once the chip animation has finished */
};

Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
u32 lookup_table_byte_sub_81325E4(u32 index);

/* Advances the chip animation; the result is nonzero while it is still playing. */
static inline u32 call_battleObject_advanceChipAnimFrames_812B318(u32 slot_count, BattleObject *battle_object) {
    return process_dealloc_slots(slot_count, battle_object).success;
}

/* Start the battle object's state-3 sequence once its chip animation has finished.
 * While the animation is still running, do nothing. Otherwise set the state to
 * the animation-done state, copy the table value for the object's element into
 * its type field, and clear its list index. */
void battle_object_advance_state3_if_anim_done(BattleObject *battleObject) {
    u32 still_running = call_battleObject_advanceChipAnimFrames_812B318(CHIP_SELECT_ENTRY_SLOTS, battleObject);

    if (still_running != 0) {
        return;
    }

    battleObject->ContactOffsetY = BATTLE_OBJECT_STATE_ANIM_DONE; /* state byte */
    battleObject->Type = lookup_table_byte_sub_81325E4(battleObject->Element);
    battleObject->ListIndex = 0; /* clear the companion byte */
}

/* battle_object_advanceState3_8129738: advance the battle object once its chip animation is done. */
Next battle_object_advanceState3_8129738(void) {
    battle_object_advance_state3_if_anim_done(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8129758 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
typedef struct {
    u32 Out1;
    u32 Out2;
} call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758;
/* generated wrapper: battleObject_advanceChipAnimFrames_812B318 calls its typed function process_dealloc_slots directly (C values, no guest registers) */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758
call_battleObject_advanceChipAnimFrames_812B318_sub_8129758(u32 slot_count, u32 entity_base) {
    Result_812B318 result = process_dealloc_slots(slot_count, G(BattleObject, entity_base));
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758){result.null_slots, result.locked_slots};
}

SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
/* generated wrapper: battle_fillNextTableSlot_812B218 calls its typed function init_next_emotion_slot directly (C values, no guest registers) */
static inline void call_sub_812B218_sub_8129758(u32 menu) {
    init_next_emotion_slot(G(SubMenu, menu), 0, 0);
}

SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);
/* generated wrapper: sprite_setEntityAnimation calls its typed function set_entity_animation directly (C values, no guest registers) */
static inline void call_sprite_setEntityAnimation_sub_8129758(u32 animation, u32 entity_index) {
    set_entity_animation(animation, entity_index);
}

#define ANIM_STEP_FINISHED      3
#define OBJECT_STATE_AFTER_ANIM 0x14

/* Advance the battle object's chip animation by one tick. When it reaches its
 * final step, move the object to its next state and switch the sprite to
 * animation 0. object_addr is the same object's guest address, which the
 * callees take as their argument. Returns the animation step. */
u32 update_chip_anim(BattleObject *object, u32 object_addr) {
    call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758 anim =
        call_battleObject_advanceChipAnimFrames_812B318_sub_8129758(object->ContactOffsetY, object_addr);
    u32 step = anim.Out2;

    if (anim.Out1 != 0) {
        call_sub_812B218_sub_8129758(object_addr);
    }

    if (step == ANIM_STEP_FINISHED) {
        object->ListIndex = OBJECT_STATE_AFTER_ANIM; /* state byte at +0x03 */
        call_sprite_setEntityAnimation_sub_8129758(0, 0);
    }
    return step;
}

/* sub_8129758(r5 = battle object) -> r4 = animation step */
Next sub_8129758(void) {
    R4 = update_chip_anim(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sub_812977C ── */
u32 run_table_script(u32 text_context, Chatbox *chatbox);

enum {
    CHIP_SLOT_COUNT = 3,
    CHIP_SLOT_BYTES = CHIP_SLOT_COUNT * sizeof(u32), /* size of the slot table */
    SUBMENU_JUMP_RUN_SCRIPT = 8,                     /* submenu state set once the slots are released */
    SUBMENU_FLAG_SLOTS_HELD = 1                      /* menu flag cleared after the script is run */
};

#define CHIP_SLOT_PENDING 0x80000000u /* top bit of a slot marks a pending entry */

/* Release the three chip slots unless one of their targets is still in use,
 * then run the submenu's table script.
 * Returns the byte offset in the slot table where the busy check stopped
 * (the table size if no slot was busy). */
u32 release_chip_slots_if_idle(SubMenu *obj) {
    u32 slot;

    for (slot = 0; slot < CHIP_SLOT_COUNT; slot++) {
        SlotObject *marked = marked_slot_objects[slot];
        SlotObject *target = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & CHIP_SLOT_PENDING));
        if (target->Busy != 0) {
            return slot * sizeof(u32);
        }
    }

    for (slot = 0; slot < CHIP_SLOT_COUNT; slot++) {
        unk_20251A0[slot] &= ~CHIP_SLOT_PENDING;
    }

    obj->JumpOffset03 = SUBMENU_JUMP_RUN_SCRIPT;
    run_table_script(A_unk_20251A0, (Chatbox *)obj);
    obj->MenuFlags &= ~SUBMENU_FLAG_SLOTS_HELD;

    return CHIP_SLOT_BYTES;
}

Next sub_812977C(void) {
    u32 object = R5;
    R4 = A_unk_20251A0;
    R6 = CHIP_SLOT_BYTES;
    R6 = release_chip_slots_if_idle(G(SubMenu, object));
    R4 = A_unk_20251A0;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_runSubsystemSlice_81297C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_battle_runSubsystemSlice_81297C0(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_runSubsystemSlice_81297C0(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

/* Submenu jump offsets set once the slice has finished. */
enum {
    SUBMENU_JUMP_SLICE_DONE = 4,
};

/* Run the entity update handlers and the eStruct sprite update. Once the screen
 * fade is no longer running, advance the submenu and reset its next-level jump offset. */
void battle_runSubsystemSlice(SubMenu *submenu) {
    call_entity_runAllUpdateHandlers_80465BC_battle_runSubsystemSlice_81297C0();
    update_estruct_sprites();

    if (call_IsScreenFadeActive_battle_runSubsystemSlice_81297C0()) {
        return;
    }

    submenu->JumpOffset01 = SUBMENU_JUMP_SLICE_DONE;
    submenu->JumpOffset02 = 0;
}

/* battle_runSubsystemSlice_81297C0: 081297C0-081297DC THUMB */
Next battle_runSubsystemSlice_81297C0(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    battle_runSubsystemSlice(G(SubMenu, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battleState_dispatchPhaseHandler_81297DC ── */
void advance_chip_animation(SubMenu *menu, BattleObject *menu_address);
ClearedStageSlots sub_812982C_impl(SubMenu *battle_state);
void menu_vpad_handler(SubMenu *menu, u32 *previous_row_out);
void set_canceled_pose(SubMenu *menu);
void finish_chip_anim_and_reset_state(SubMenu *battleObject);
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);

/* Selectors of off_81297F4 (a byte offset; the ROM words, in order: 0x08129809, 0x0812982d, 0x08129871, 0x081298d5, 0x081298f9). */
enum {
    RUN_BATTLE_ADVANCE_CHIP_ANIM_AND_SET_ANIM1_ON3 = 0,
    RUN_SUB = 4,
    RUN_MENU_VERTICAL_LIST_TICK_INPUT = 8,
    RUN_BATTLE_OBJ_SET_CANCELED_POSE = 12,
    RUN_BATTLE_SET_STATE_BYTES_IF812_B318_ZERO = 16,
};

/* Run the handler of the menu's current substep (a byte offset into the handler table), then the frame update. */
void battle_dispatch_and_post(SubMenu *menu) {
    /* what the handlers leave in these is not read after the call */
    u32 previous_row_out = 0;
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    switch (menu->JumpOffset03) {
    case RUN_BATTLE_ADVANCE_CHIP_ANIM_AND_SET_ANIM1_ON3:
        advance_chip_animation(menu, (BattleObject *)menu);
        break;
    case RUN_SUB:
        sub_812982C_impl(menu);
        break;
    case RUN_MENU_VERTICAL_LIST_TICK_INPUT:
        menu_vpad_handler(menu, &previous_row_out);
        break;
    case RUN_BATTLE_OBJ_SET_CANCELED_POSE:
        set_canceled_pose(menu);
        break;
    case RUN_BATTLE_SET_STATE_BYTES_IF812_B318_ZERO:
        finish_chip_anim_and_reset_state(menu);
        break;
    default: /* past the handler table */
        break;
    }
    run_battle_frame_battle_runFrameUpdate((u8 *)menu, FRAME_ANIM_TABLE, &queueWord);
}

/* battleState_dispatchPhaseHandler_81297DC(r5 = menu) */
Next battleState_dispatchPhaseHandler_81297DC(void) {
    u32 saved_r5 = R5;
    battle_dispatch_and_post(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_advanceChipAnimAndSetAnim1On3_8129808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
typedef struct {
    u32 needs_cleanup;
    u32 anim_state;
    u32 object;
} call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808;
/* generated wrapper: battleObject_advanceChipAnimFrames_812B318 calls its typed function process_dealloc_slots directly (C values, no guest registers) */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808
call_battleObject_advanceChipAnimFrames_812B318_sub_8129808(u32 slot_count, BattleObject *entity_base) {
    Result_812B318 result = process_dealloc_slots(slot_count, entity_base);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808){result.null_slots, result.locked_slots,
                                                                                (u32)(uintptr_t)entity_base};
}

SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);

enum {
    CHIP_ANIM_STATE_FINISHING = 3, /* animation state that triggers the switch */
    CHIP_ANIM_NEXT_STATE = 4,      /* phase written to the menu when finishing */
    CHIP_FINISH_ANIMATION = 1      /* sprite animation shown when finishing */
};

/* Advance the chip animation frames, filling the next table slot if the step asks
 * for it. If the step reports "finishing", move to the next phase and switch the
 * sprite animation. */
void advance_chip_animation(SubMenu *menu, BattleObject *menu_address) {
    call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808 anim =
        call_battleObject_advanceChipAnimFrames_812B318_sub_8129808(menu->AnimArg, menu_address);

    /* The slot fill only hands its last two arguments back, and they are not used here. */
    if (anim.needs_cleanup != 0) {
        init_next_emotion_slot(menu, anim.anim_state, 0);
    }

    /* The state tested is the one the frame step reported, taken before the slot fill. */
    if (anim.anim_state == CHIP_ANIM_STATE_FINISHING) {
        menu->JumpOffset03 = CHIP_ANIM_NEXT_STATE;
        set_entity_animation(CHIP_FINISH_ANIMATION, 0);
    }
}

/* battle_advanceChipAnimAndSetAnim1On3_8129808(r5 = submenu) -> r4, r5, r6 preserved */
Next battle_advanceChipAnimAndSetAnim1On3_8129808(void) {
    u32 entry_r4 = R4;
    u32 menu_address = R5;
    advance_chip_animation(G(SubMenu, R5), G(BattleObject, R5));
    R4 = entry_r4;
    R5 = menu_address;
    RETURN_TO_CALLER();
}

/* ── sub_812982C ── */
void run_object_chat_script(SubMenu *object);

/*
 * sub_812982C: scan the three battle object slots at unk_20251A0.
 * Each slot holds an object address, with bit 31 as its "active" flag.
 * If any slot's object has a non-zero pending byte, stop there.
 * Otherwise clear all three active flags, move the menu to its next stage,
 * run the object's chat script and clear bit 0 of the menu flags.
 */

#define SLOT_ACTIVE 0x80000000u

enum { SLOT_COUNT = 3, SLOT_STRIDE = 4, STAGE_SLOTS_CLEARED = 8 };

ClearedStageSlots sub_812982C_impl(SubMenu *battle_state) {
    ClearedStageSlots result = {A_unk_20251A0, SLOT_COUNT * SLOT_STRIDE};

    /* Stop if any slot's object still has its pending byte set. */
    for (u32 i = 0; i < SLOT_COUNT; i++) {
        SlotObject *marked = marked_slot_objects[i];
        SlotObject *object = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & SLOT_ACTIVE));
        if (object->Busy != 0) {
            result.scan_offset = i * SLOT_STRIDE;
            return result;
        }
    }

    /* Deactivate all three slots. */
    for (u32 i = 0; i < SLOT_COUNT; i++) {
        unk_20251A0[i] &= ~SLOT_ACTIVE;
    }

    battle_state->JumpOffset03 = STAGE_SLOTS_CLEARED;
    run_object_chat_script(battle_state);
    battle_state->MenuFlags &= ~1u;

    return result;
}

/* sub_812982C(r5 = battle-state ptr, r10, lr) -> r4 r5 r6 */
Next sub_812982C(void) {
    u32 battle_state = R5;
    ClearedStageSlots out = sub_812982C_impl(G(SubMenu, battle_state));
    R4 = out.slot_table;
    R5 = battle_state;
    R6 = out.scan_offset;
    RETURN_TO_CALLER();
}

/* ── menu_verticalListTickInput_8129870 ── */
/* submenu cursor and sub-state values used by this vertical list */
enum {
    LIST_ITEM_COUNT = 3,
    LIST_CURSOR_OPTIONS = 1,  /* option bits given to the cursor helper */
    SUBSTATE_CONFIRMED = 0xC, /* sub-state after A */
    SUBSTATE_CANCELLED = 0x10 /* sub-state after B */
};

CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void run_object_chat_script(SubMenu *object);

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8129870(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8129870(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Handle D-pad cursor movement and A/B confirm/cancel for a 3-item vertical menu.
 * On cursor change, save the new index and run the chat script for the menu.
 * On A press, play the select sound and advance to the "selected" sub-state.
 * On B press, play the exit sound and advance to the "cancel" sub-state.
 * The row the cursor was on at entry is also handed back through previous_row_out;
 * it is stored before the chat script runs, so the script may replace it. */
void menu_vpad_handler(SubMenu *menu, u32 *previous_row_out) {
    u16 pressed = eToolkit.JoypadPtr->Pressed;
    u8 previous_row = menu->RowIndex;

    CursorMove move;
    move = move_cursor_up_down(pressed, LIST_ITEM_COUNT, LIST_CURSOR_OPTIONS, previous_row);
    *previous_row_out = previous_row;

    if (previous_row != move.index) {
        /* Selection moved: persist the new index and redraw. */
        menu->RowIndex = move.index;
        run_object_chat_script(menu);
    } else if (!call_IsButtonPressed_sub_8129870(JOYPAD_A)) {
        /* A button: confirm current selection. */
        call_PlaySoundEffect_sub_8129870(SOUND_MENU_SELECT, move.wrap_or_sound);
        menu->JumpOffset03 = SUBSTATE_CONFIRMED;
        menu->Unk_1c = 0;
        menu->NextIndex = 0;
        menu->MenuFlags |= 1;
    } else if (!call_IsButtonPressed_sub_8129870(JOYPAD_B)) {
        /* B button: cancel / go back. */
        call_PlaySoundEffect_sub_8129870(SOUND_EXIT_SUBMENU, move.wrap_or_sound);
        menu->JumpOffset03 = SUBSTATE_CANCELLED;
        menu->Unk_1c = 0;
        menu->NextIndex = 0;
        menu->MenuFlags |= 1;
    }
}

/* menu_verticalListTickInput_8129870(r5 = menu state ptr, r6, r7, r10 = toolkit ptr) -> r4, r5 */
Next menu_verticalListTickInput_8129870(void) {
    menu_vpad_handler(G(SubMenu, R5), &R4);
    RETURN_TO_CALLER();
}

/* ── battleObj_setCanceledPose_81298D4 ── */
TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
/* generated wrapper: sub_81325F4 calls its typed function lookup_table_byte_sub_81325F4 directly (C values, no guest registers) */
static inline u32 call_sub_81325F4(u32 index) {
    return lookup_table_byte_sub_81325F4(index).value;
}

Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);

/* battleObj_setCanceledPose_81298D4: 081298D4-081298F8 THUMB, bn6f asm33.s:13462
 *
 * Advances the chip animation with up to 3 entry slots. Once it has finished
 * (returns 0), puts the object into the canceled pose: sets the state fields,
 * looks up the next state from the object's row index, and clears the substate.
 */

enum { CHIP_ANIM_SLOT_COUNT = 3, CANCELED_POSE_ANIM_ARG = 3, CANCELED_POSE_ROW_LIMIT = 2 };

void set_canceled_pose(SubMenu *menu) {
    Result_812B318 advance = process_dealloc_slots(CHIP_ANIM_SLOT_COUNT, (BattleObject *)menu);

    /* Animation finished: switch the object to the canceled pose. */
    if (advance.success == 0) {
        menu->AnimArg = CANCELED_POSE_ANIM_ARG;
        menu->RowLimit = CANCELED_POSE_ROW_LIMIT;

        /* Next state is looked up from the row index. */
        menu->JumpOffset02 = call_sub_81325F4(menu->RowIndex);
        menu->JumpOffset03 = 0;
    }
}

/* battleObj_setCanceledPose_81298D4: inputs r5 (lr unused), outputs r4 r5 r6 */
Next battleObj_setCanceledPose_81298D4(void) {
    u32 saved_r4 = R4;
    set_canceled_pose(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_setStateBytesIf812B318Zero_81298F8 ── */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);

enum {
    CHIP_SELECT_SLOT_COUNT = 3, /* chip-select entry slots to process */
    FINISHED_ANIM_ARG = 3,
    FINISHED_JUMP_OFFSET_02 = 4,
    FINISHED_JUMP_OFFSET_03 = 0x10
};

/* Process the chip-select entry slots. While the callee reports a non-zero
 * status, leave the submenu alone. Once it reports zero, set the submenu's
 * animation argument and jump offsets and clear both row indices. */
void finish_chip_anim_and_reset_state(SubMenu *battleObject) {
    Result_812B318 slots = process_dealloc_slots(CHIP_SELECT_SLOT_COUNT, (BattleObject *)battleObject);
    const u32 *status = (const u32 *)&slots; /* the status is the result's first member */

    if (*status != 0) {
        return;
    }

    battleObject->AnimArg = FINISHED_ANIM_ARG;
    battleObject->JumpOffset02 = FINISHED_JUMP_OFFSET_02;
    battleObject->JumpOffset03 = FINISHED_JUMP_OFFSET_03;
    battleObject->RowIndex = 0;
    battleObject->RowIndexPrev = 0;
}

/* battle_setStateBytesIf812B318Zero_81298F8(r5 = submenu) -> no results; r5 is preserved. */
Next battle_setStateBytesIf812B318Zero_81298F8(void) {
    finish_chip_anim_and_reset_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchTextBoxCommand_8129918 ── */
u32 chip_anim_step(SubMenu *obj);
TableWalkResult walk_pointer_table(SubMenu *obj);
u32 menu_cursor_handler(SubMenu *menu);
u32 forward_reset_pose_after_chip_anim(SubMenu *battleObject);
u32 deal_chips_on_fade_in(SubMenu *menu);
WaitResult wait_objects_done_then_chatbox(SubMenu *state, u32 overflow);
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);

/* The command state of the text box is a byte offset into the handler table. */
enum {
    STEP_ADVANCE_CHIP_ANIM = 0x0,
    STEP_RELEASE_CHIP_SLOTS = 0x4,
    STEP_SUB_MENU_INPUT = 0x8,
    STEP_RESET_POSE = 0xC,
    STEP_DEAL_CHIPS = 0x10,
    STEP_WAIT_OBJECTS_THEN_CHATBOX = 0x14,

    TEXT_BOX_FRAME_UPDATE_COMMAND = 0x12
};

/* Run the current text-box command, then advance the battle scene.
 * Returns the address of the object the command leaves current. */
void dispatch_text_box_command(ObjectHeader *header, SubMenu *menu, u32 overflow, u32 *queue_word) {
    switch (header->ListIndex) {
    case STEP_ADVANCE_CHIP_ANIM:
        chip_anim_step(menu);
        break;
    case STEP_RELEASE_CHIP_SLOTS:
        walk_pointer_table(menu);
        break;
    case STEP_SUB_MENU_INPUT:
        menu_cursor_handler(menu);
        break;
    case STEP_RESET_POSE:
        forward_reset_pose_after_chip_anim(menu);
        break;
    case STEP_DEAL_CHIPS:
        deal_chips_on_fade_in(menu);
        break;
    case STEP_WAIT_OBJECTS_THEN_CHATBOX:
        wait_objects_done_then_chatbox(menu, overflow);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    run_battle_frame_battle_runFrameUpdate((u8 *)menu, TEXT_BOX_FRAME_UPDATE_COMMAND, queue_word);
}

Next battle_dispatchTextBoxCommand_8129918(void) {
    u32 object = R5, saved8 = R8, saved9 = R9, saved12 = R12;
    dispatch_text_box_command(G(ObjectHeader, R5), G(SubMenu, R5), OVERFLOW_FLAG(), &R3);
    R5 = object;
    R8 = saved8;
    R9 = saved9;
    R12 = saved12;
    RETURN_TO_CALLER();
}

/* ── battle_advanceChipAnimAndSetAnim3On3_8129948 ── */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);

enum {
    ALL_SLOTS_LOCKED = 3, /* this many slots are finished */
    CHIP_ANIM_DONE_STEP = 4,
    CHIP_ANIM_DONE_ANIMATION = 3
};

/* The menu that shows the chips; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 Step;
    u8 pad_04[25];
    u8 SlotCount;
} ChipAnimMenu;

/* Step the animations of the chip slots and fill the next slot if one is empty. Once all
 * three are finished, go to the next step. Returns how many are. */
u32 chip_anim_step(SubMenu *obj) {
    ChipAnimMenu *menu = (ChipAnimMenu *)obj;
    Result_812B318 slots = process_dealloc_slots(menu->SlotCount, (BattleObject *)obj);

    if (slots.null_slots != 0) {
        init_next_emotion_slot(obj, 0, 0);
    }
    if (slots.locked_slots == ALL_SLOTS_LOCKED) {
        menu->Step = CHIP_ANIM_DONE_STEP;
        set_entity_animation(CHIP_ANIM_DONE_ANIMATION, 0);
    }
    return slots.locked_slots;
}

/* battle_advanceChipAnimAndSetAnim3On3_8129948(r5 = menu) -> r4 */
Next battle_advanceChipAnimAndSetAnim3On3_8129948(void) {
    R4 = chip_anim_step(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseChipSlotsIfReady_812996C ── */
void run_chatbox_script_from_object(SubMenu *object);

enum { CHIP_SLOT_COUNT_battleObject_releaseChipSlotsIfReady_812996C = 3, SUBMENU_STEP_SLOTS_RELEASED = 8 };

/* top bit of a slot word: set while the slot is held, not part of the address */
#define CHIP_SLOT_HELD_BIT 0x80000000u

/* If byte 7 of every record in the three chip slots is zero, release the slots
 * (clear their held bits), advance the submenu, run its chatbox script and
 * clear bit 0 of the menu flags. Otherwise change nothing.
 * Also returns the slot table's address, the submenu and the byte offset in the
 * table where the walk stopped. */
TableWalkResult walk_pointer_table(SubMenu *obj) {
    for (u32 i = 0; i < CHIP_SLOT_COUNT_battleObject_releaseChipSlotsIfReady_812996C; i++) {
        SlotObject *marked = marked_slot_objects[i];
        SlotObject *record = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & CHIP_SLOT_HELD_BIT));
        if (record->Busy != 0) {
            return (TableWalkResult){A_unk_20251A0, (uintptr_t)obj, i * sizeof(u32)};
        }
    }

    for (u32 i = 0; i < CHIP_SLOT_COUNT_battleObject_releaseChipSlotsIfReady_812996C; i++) {
        unk_20251A0[i] &= ~CHIP_SLOT_HELD_BIT;
    }

    obj->JumpOffset03 = SUBMENU_STEP_SLOTS_RELEASED;
    run_chatbox_script_from_object(obj);
    obj->MenuFlags &= ~1;

    return (TableWalkResult){A_unk_20251A0, (uintptr_t)obj,
                             CHIP_SLOT_COUNT_battleObject_releaseChipSlotsIfReady_812996C * sizeof(u32)};
}

/* battleObject_releaseChipSlotsIfReady_812996C(r5, r10) -> r4, r5, r6 */
Next battleObject_releaseChipSlotsIfReady_812996C(void) {
    TableWalkResult out = walk_pointer_table(G(SubMenu, R5));
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleSubMenuInput_81299B0 ── */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_81299B0(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_81299B0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void run_chatbox_script_from_object(SubMenu *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_text_script(u32 script_idx);
void battle_selectTarget(SubMenu *menu);

#define JOYPAD_A_sub_81299B0 1
#define JOYPAD_B_sub_81299B0 2
#define EVENT_F2             0xF2

enum {
    SUBMENU_ITEM_COUNT = 3,
    UNFLAGGED_ITEM_SCRIPT = 5,      /* script for item 1 while event F2 is clear */
    SUBMENU_STATE_BACKED_OUT = 0x0C /* sub-menu state entered with B */
};

/* A sub-menu byte that the header struct leaves as padding; layout as this function uses it. */
typedef struct {
    u8 pad_00[28];
    u8 unk_1C;
} SubMenuBackOutRecord;

/* Handle one frame of input in the battle object's three-item sub-menu:
 * Up/Down moves the cursor, A confirms the item, B backs out.
 * Returns the cursor position from before this frame's input, which the handler leaves behind for its caller. */
u32 menu_cursor_handler(SubMenu *menu) {
    u32 pressed_keys = eToolkit.JoypadPtr->Pressed;
    u32 cursor_index = menu->RowIndex;

    CursorMove moved = move_cursor_up_down(pressed_keys, SUBMENU_ITEM_COUNT, 1, cursor_index);

    if (cursor_index != moved.index) {
        /* Cursor moved: store the new item and show its text. */
        menu->RowIndex = moved.index;
        run_chatbox_script_from_object(menu);
        return cursor_index;
    }

    /* A confirms the highlighted item. */
    if (!call_IsButtonPressed_sub_81299B0(JOYPAD_A_sub_81299B0)) {
        play_sound_effect(SOUND_MENU_SELECT, moved.wrap_or_sound);

        /* Item 1 has its own chatbox script while TestEventFlag reports Z for event F2. */
        if (menu->RowIndex == 1 && call_TestEventFlagFromImmediate_sub_81299B0(0, EVENT_F2)) {
            run_chatbox_text_script(UNFLAGGED_ITEM_SCRIPT);
            return cursor_index;
        }

        battle_selectTarget(menu);
        return cursor_index;
    }

    if (call_IsButtonPressed_sub_81299B0(JOYPAD_B_sub_81299B0)) {
        return cursor_index;
    }

    /* B backs out: switch to the backed-out sub-menu state and reset its bytes. */
    play_sound_effect(SOUND_EXIT_SUBMENU, moved.wrap_or_sound);
    menu->JumpOffset03 = SUBMENU_STATE_BACKED_OUT;
    ((SubMenuBackOutRecord *)menu)->unk_1C = 0;
    menu->NextIndex = 0;
    menu->MenuFlags |= 1;
    return cursor_index;
}

/* battleObject_handleSubMenuInput_81299B0(r5 r6 r7 r10) -> r4, r5 */
Next battleObject_handleSubMenuInput_81299B0(void) {
    R4 = menu_cursor_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_callSub81298F8_8129A20 ── */
/* Typed function for battle_setStateBytesIf812B318Zero_81298F8 (battle_setStateBytesIf812B318Zero_81298F8). */
void finish_chip_anim_and_reset_state(SubMenu *battleObject);

/* Forwards the battle object to the pose reset after its chip animation.
 * The reset leaves the object unchanged, so the same object is returned. */
u32 forward_reset_pose_after_chip_anim(SubMenu *battleObject) {
    finish_chip_anim_and_reset_state(battleObject);
    return (uintptr_t)battleObject;
}

/* battle_callSub81298F8_8129A20: takes the battle object, returns it
 * in the same register. The callee's other outputs are left as they were on entry. */
Next battle_callSub81298F8_8129A20(void) {
    R5 = forward_reset_pose_after_chip_anim(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dealChipsOnFadeIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
typedef struct {
    u32 null_slots;
    u32 locked_slots;
} call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn;
/* generated wrapper: battleObject_advanceChipAnimFrames_812B318 calls its typed function process_dealloc_slots directly (C values, no guest registers) */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn
call_battleObject_advanceChipAnimFrames_812B318_battle_dealChipsOnFadeIn(u32 slot_count, u32 entity_base) {
    Result_812B318 result = process_dealloc_slots(slot_count, G(BattleObject, entity_base));
    return (call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn){result.null_slots,
                                                                                             result.locked_slots};
}

SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
/* generated wrapper: battle_fillNextTableSlot_812B218 calls its typed function init_next_emotion_slot directly (C values, no guest registers) */
static inline void call_sub_812B218_battle_dealChipsOnFadeIn(SubMenu *menu) {
    init_next_emotion_slot(menu, 0, 0);
}

SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);
/* generated wrapper: sprite_setEntityAnimation calls its typed function set_entity_animation directly (C values, no guest registers) */
static inline void call_sprite_setEntityAnimation_battle_dealChipsOnFadeIn(u32 animation, u32 entity_index) {
    set_entity_animation(animation, entity_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_SetScreenFade_result_battle_dealChipsOnFadeIn;
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline call_SetScreenFade_result_battle_dealChipsOnFadeIn call_SetScreenFade_battle_dealChipsOnFadeIn(
    u32 fadeIndex, u32 timer) {
    ScreenFadeResult result = set_screen_fade(fadeIndex, timer, 0);
    return (call_SetScreenFade_result_battle_dealChipsOnFadeIn){
        (u32)result.cmpLhs == (u32)result.cmpRhs, (s32)((u32)result.cmpLhs - (u32)result.cmpRhs) < 0,
        (u32)result.cmpLhs >= (u32)result.cmpRhs,
        ((((u32)result.cmpLhs ^ (u32)result.cmpRhs) &
          ((u32)result.cmpLhs ^ ((u32)result.cmpLhs - (u32)result.cmpRhs))) >>
         31) != 0};
}

enum {
    DEAL_STEP_FINISHED = 3, /* stepper result once the chips are dealt */
    DEAL_STATE_FADING_IN = 0x14,
    DEAL_DONE_ANIMATION = 3,
    DEAL_DONE_ENTITY_INDEX = 0, /* entity that gets the animation */
    DEAL_FADE_TYPE = 8,
    DEAL_FADE_SPEED = 0x10
};

/* Step the chip-dealing animation during the battle fade-in. When it
 * finishes, move the menu to its next state and start the screen fade.
 * Returns the animation step. */
u32 deal_chips_on_fade_in(SubMenu *menu) {
    u32 anim_arg = menu->AnimArg;
    call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn anim =
        call_battleObject_advanceChipAnimFrames_812B318_battle_dealChipsOnFadeIn(anim_arg, (uintptr_t)menu);
    u32 step = anim.locked_slots;

    if (anim.null_slots != 0) {
        call_sub_812B218_battle_dealChipsOnFadeIn(menu);
    }

    if (step == DEAL_STEP_FINISHED) {
        menu->JumpOffset03 = DEAL_STATE_FADING_IN;
        call_sprite_setEntityAnimation_battle_dealChipsOnFadeIn(DEAL_DONE_ANIMATION, DEAL_DONE_ENTITY_INDEX);
        call_SetScreenFade_battle_dealChipsOnFadeIn(DEAL_FADE_TYPE, DEAL_FADE_SPEED);
    }
    return step;
}

/* battle_dealChipsOnFadeIn(r5 = submenu) -> r4 = animation step */
Next battle_dealChipsOnFadeIn(void) {
    R4 = deal_chips_on_fade_in(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── t1_waitObjectsDoneThenChatbox ── */
u32 run_table_script(u32 text_context, Chatbox *chatbox);

/* The three object slots waited on. Each word is a pointer with a mark in bit 31. */
enum { OBJECT_SLOT_COUNT = 3, SCRIPT_STEP_JUMP_OFFSET = 8, MENU_WAIT_FLAG = 1 };
#define SLOT_MARK 0x80000000u

/* Cutscene/textbox step: wait until none of the three objects is still busy,
 * then strip the marks from their slots and start the chatbox script.
 * Returns the slot list and the byte offset where the last slot loop stopped. */
WaitResult wait_objects_done_then_chatbox(SubMenu *state, u32 overflow) {
    u32 slot;

    for (slot = 0; slot < OBJECT_SLOT_COUNT; slot++) {
        SlotObject *marked = marked_slot_objects[slot];
        SlotObject *object = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & SLOT_MARK));

        if (object->Busy != 0) {
            return (WaitResult){A_unk_20251A0, slot * sizeof(*unk_20251A0)};
        }
    }

    for (slot = 0; slot < OBJECT_SLOT_COUNT; slot++) {
        unk_20251A0[slot] &= ~SLOT_MARK;
    }

    state->JumpOffset03 = SCRIPT_STEP_JUMP_OFFSET;
    run_table_script(A_unk_20251A0, (Chatbox *)state);
    state->MenuFlags &= ~MENU_WAIT_FLAG;

    return (WaitResult){A_unk_20251A0, OBJECT_SLOT_COUNT * sizeof(*unk_20251A0)};
}

Next t1_waitObjectsDoneThenChatbox(void) {
    WaitResult result = wait_objects_done_then_chatbox(G(SubMenu, R5), OVERFLOW_FLAG());
    R4 = result.r4;
    R6 = result.r6;
    RETURN_TO_CALLER();
}

/* ── battle_aiMenuRunPhaseStep_8129A98 ── */
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);
void decide_battle_action(SubMenu *menu, u32 passthrough);
void run_script_if_slots_free(SubMenu *chatbox);
void battle_submenu_tick_input(u32 *cursor_row_out, SubMenu *submenu);
void chip_select_init(BattleObject *obj);
ScreenFadeResult begin_entity_entrance(SubMenu *entity, u32 entry_flags, u32 initialized);
void start_fade_when_scripts_idle(SubMenu *object);

/* The menu phase is a byte offset into the table of phase handlers. */
enum {
    PHASE_DECIDE_ACTION = 0x0,
    PHASE_RUN_SCRIPT = 0x4,
    PHASE_TICK_INPUT = 0x8,
    PHASE_INIT_CHIP_SELECT = 0xC,
    PHASE_BEGIN_ENTRANCE = 0x10,
    PHASE_FADE_AND_RUN_SCRIPT = 0x14,
    AI_MENU_FRAME_COMMAND = 0x12
};

/* Run the opponent's menu phase, then advance the battle frame. */
void battle_ai_step(ObjectHeader *obj, u32 *cursorRow, u32 entryFlags, u32 initialized, u32 *queueWord) {
    SubMenu *menu = (SubMenu *)obj;

    switch (obj->ListIndex) {
    case PHASE_DECIDE_ACTION:
        decide_battle_action(menu, initialized);
        break;
    case PHASE_RUN_SCRIPT:
        run_script_if_slots_free(menu);
        break;
    case PHASE_TICK_INPUT:
        battle_submenu_tick_input(cursorRow, menu);
        break;
    case PHASE_INIT_CHIP_SELECT:
        chip_select_init((BattleObject *)obj);
        break;
    case PHASE_BEGIN_ENTRANCE:
        begin_entity_entrance(menu, entryFlags, initialized);
        break;
    case PHASE_FADE_AND_RUN_SCRIPT:
        start_fade_when_scripts_idle(menu);
        break;
    default:
        break; /* no such phase: past the end of the handler table */
    }

    run_battle_frame_battle_runFrameUpdate((u8 *)obj, AI_MENU_FRAME_COMMAND, queueWord);
}

Next battle_aiMenuRunPhaseStep_8129A98(void) {
    u32 object = R5, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    battle_ai_step(G(ObjectHeader, R5), &R4, R2, R3, &R3);
    R5 = object, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── decideBattleAction_8129AC8 ── */
/* Result type and prototypes of the callees. */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);

enum {
    LOCKED_SLOTS_FINISH = 2,  /* locked slot count that ends the action */
    JUMP_OFFSET_FINISHED = 4, /* sub-menu step once the action has ended */
    FINISH_ANIMATION = 2      /* entity animation played when the action ends */
};

/* Advances the chip animation slots of the sub-menu. When the advance reports
 * empty slots, either finishes the action (step change and entity animation) or
 * fills the next emotion table slot. */
void decide_battle_action(SubMenu *menu, u32 passthrough) {
    Result_812B318 advance = process_dealloc_slots(menu->AnimArg, (BattleObject *)menu);

    /* Nothing more to do unless the advance reported a result. */
    if (advance.null_slots == 0) {
        return;
    }

    if (advance.locked_slots == LOCKED_SLOTS_FINISH) {
        menu->JumpOffset03 = JUMP_OFFSET_FINISHED;
        set_entity_animation(FINISH_ANIMATION, 0);
    } else {
        init_next_emotion_slot(menu, advance.locked_slots, passthrough);
    }
}

/* decideBattleAction_8129AC8: r5 = sub-menu; r4, r5 and r6 are kept */
Next decideBattleAction_8129AC8(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    decide_battle_action(G(SubMenu, R5), R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScriptIfSlotsFree ── */
enum {
    SCRIPT_SLOT_COUNT = 2,
    CHATBOX_STATE_OBJECT_SCRIPT = 8 /* chatbox state set before running the object's script */
};

#define SCRIPT_SLOT_FLAG 0x80000000u /* top bit of a slot word, not part of the pointer */

void run_chatbox_script_for_object(SubMenu *submenu);

/* Once neither script slot's object is busy, clear the slots' flag bits, put the
 * chatbox in the object script state and run the object's chatbox script. */
void run_script_if_slots_free(SubMenu *chatbox) {
    for (u32 i = 0; i < SCRIPT_SLOT_COUNT; i++) {
        SlotObject *marked = marked_slot_objects[i];
        SlotObject *object = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & SCRIPT_SLOT_FLAG));
        if (object->Busy != 0) {
            return;
        }
    }

    for (u32 i = 0; i < SCRIPT_SLOT_COUNT; i++) {
        unk_20251A0[i] &= ~SCRIPT_SLOT_FLAG;
    }

    chatbox->JumpOffset03 = CHATBOX_STATE_OBJECT_SCRIPT;
    run_chatbox_script_for_object(chatbox);
    chatbox->MenuFlags &= ~1u;
}

/* chatbox_runScriptIfSlotsFree(r5 = chatbox); r4, r5 and r6 are left as on entry */
Next chatbox_runScriptIfSlotsFree(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    run_script_if_slots_free(G(SubMenu, entry_r5));
    R4 = entry_r4; /* the call to chatbox_runObjectScriptFromTable_812B3B4 changes r4 and r5 */
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_submenuTickInput_8129B34 ── */
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void run_chatbox_script_for_object(SubMenu *submenu);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void battle_selectTarget(SubMenu *menu);

enum {
    SUBMENU_ENTRY_COUNT = 2,       /* entries the cursor moves between */
    SUBMENU_CURSOR_OPTIONS = 1,    /* option argument of the cursor movement */
    SUBMENU_STATE_CANCELLED = 0x0C /* state entered when the player backs out */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8129B34(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

/* One frame of the battle submenu: up/down moves the cursor, A confirms,
 * B cancels. Nothing happens while a screen fade is running.
 * cursor_row_out receives the row the cursor was on at the start of the frame;
 * it is left alone during a fade, and the scripts run from here may change it. */
void battle_submenu_tick_input(u32 *cursor_row_out, SubMenu *submenu) {
    if (call_IsScreenFadeActive_sub_8129B34()) {
        return;
    }

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    u32 previous_row = submenu->RowIndex;
    *cursor_row_out = previous_row;
    CursorMove cursor;
    cursor = move_cursor_up_down(pressed, SUBMENU_ENTRY_COUNT, SUBMENU_CURSOR_OPTIONS, previous_row);

    if (previous_row != cursor.index) {
        /* The cursor moved: save it and show the text for the new row. */
        submenu->RowIndex = cursor.index;
        run_chatbox_script_for_object(submenu);
        return;
    }

    /* A: confirm. Play the select sound and open the target picker. */
    if (!call_IsButtonPressed(JOYPAD_A)) {
        play_sound_effect(SOUND_MENU_SELECT, cursor.wrap_or_sound);
        battle_selectTarget(submenu);
        return;
    }

    /* B: cancel. Play the exit sound and set up the cancel state. */
    if (call_IsButtonPressed(JOYPAD_B)) {
        return;
    }

    play_sound_effect(SOUND_EXIT_SUBMENU, cursor.wrap_or_sound);
    /* These bytes are written through the battle object field layout. */
    BattleObject *fields = (BattleObject *)submenu;
    fields->ListIndex = SUBMENU_STATE_CANCELLED;
    fields->ContactPanelOffsetX = 0;
    fields->MoveToFuturePanelStepTimer = 0;
    fields->PanelShiftCounter |= 1;
}

/* battle_submenuTickInput_8129B34: one frame of the battle submenu. */
Next battle_submenuTickInput_8129B34(void) {
    battle_submenu_tick_input(&R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chipSelectInit_8129B90 ── */
enum {
    CHIP_ANIM_SLOT_COUNT_chipSelectInit_8129B90 = 2,
    CHIP_SELECT_CONTACT_OFFSET = 3,
    CHIP_SELECT_OBJECT_TYPE = 4,
    CHIP_SELECT_LIST_INDEX = 0x10,
};

Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);

/* chipSelectInit_8129B90: 08129B90-08129BB0 THUMB, bn6f asm33.s:13898 */

/* Advance the chip animation on the object. If the animation is still running,
 * the object is left alone. Otherwise, set up the chip-select fields on it. */
void chip_select_init(BattleObject *obj) {
    Result_812B318 anim = process_dealloc_slots(CHIP_ANIM_SLOT_COUNT_chipSelectInit_8129B90, obj);

    if (anim.success != 0) {
        return;
    }

    obj->ContactOffsetY = CHIP_SELECT_CONTACT_OFFSET;
    obj->Type = CHIP_SELECT_OBJECT_TYPE;
    obj->ListIndex = CHIP_SELECT_LIST_INDEX;
    obj->PanelX = 0;
    obj->PanelY = 0;
}

/* chipSelectInit_8129B90: inputs r5; outputs r4 r5 r6 (unchanged) */
Next chipSelectInit_8129B90(void) {
    chip_select_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setStep14AndStartFade_8129BB0 ── */
SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    SLOT_FILL_PASSES = 2, /* emotion table slots filled on entrance */
    ENTRANCE_STEP = 0x14,
    ENTRANCE_MENU_FLAG = 0x10,
    ENTRANCE_ANIMATION = 2,
    ENTRANCE_ENTITY_INDEX = 0,
    ENTRANCE_FADE_TYPE = 8,
    ENTRANCE_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_battle_setStep14AndStartFade_8129BB0 = 0
};

/* Entrance sequence for a battle entity: fill the next two empty emotion table slots, set the
 * entity's step and menu flag, play the entrance animation and start a screen fade. */
ScreenFadeResult begin_entity_entrance(SubMenu *entity, u32 entry_flags, u32 initialized) {
    SlotInitResult slot = {entry_flags, initialized};
    for (u32 pass = 0; pass < SLOT_FILL_PASSES; pass++) {
        slot = init_next_emotion_slot(entity, slot.entry_flags, slot.initialized);
    }

    entity->JumpOffset03 = ENTRANCE_STEP;
    entity->MenuFlags |= ENTRANCE_MENU_FLAG;

    set_entity_animation(ENTRANCE_ANIMATION, ENTRANCE_ENTITY_INDEX);
    return set_screen_fade(ENTRANCE_FADE_TYPE, ENTRANCE_FADE_STEP,
                           FIRST_FADE_SLOT_OFFSET_battle_setStep14AndStartFade_8129BB0);
}

/* r4 and r5 are kept across the calls, as the original preserves them. */
Next battle_setStep14AndStartFade_8129BB0(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    ScreenFadeResult fade = begin_entity_entrance(G(SubMenu, R5), R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R2 = fade.fade_params;
    RETURN_TO_CALLER();
}

/* ── battle_waitSlotsThenFadeAndRunScript_8129BDC ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void run_chatbox_script_for_object(SubMenu *submenu);

#define SLOT_FLAG_BIT 0x80000000u /* top bit of a slot word, not part of the pointer */

enum {
    SCRIPT_SLOT_COUNT_battle_waitSlotsThenFadeAndRunScript_8129BDC = 2,
    STATE_AFTER_FADE_START = 8, /* jump offset of the object's next step */
    SCRIPT_FADE_TYPE = 8,
    SCRIPT_FADE_STEP = 0x10
};

/* Once neither script slot is busy, clear the slots' top bits, advance the
 * object's state, start a screen fade and run the chatbox object script. */
void start_fade_when_scripts_idle(SubMenu *object) {

    for (u32 slot = 0; slot < SCRIPT_SLOT_COUNT_battle_waitSlotsThenFadeAndRunScript_8129BDC; slot++) {
        SlotObject *marked = marked_slot_objects[slot];
        SlotObject *script = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & SLOT_FLAG_BIT));

        if (script->Busy != 0) {
            return;
        }
    }

    for (u32 slot = 0; slot < SCRIPT_SLOT_COUNT_battle_waitSlotsThenFadeAndRunScript_8129BDC; slot++) {
        unk_20251A0[slot] &= ~SLOT_FLAG_BIT;
    }

    object->JumpOffset03 = STATE_AFTER_FADE_START;
    set_screen_fade(SCRIPT_FADE_TYPE, SCRIPT_FADE_STEP, 0);
    run_chatbox_script_for_object(object);
    object->MenuFlags &= ~1u;
}

Next battle_waitSlotsThenFadeAndRunScript_8129BDC(void) {
    u32 callerR4 = R4;
    start_fade_when_scripts_idle(G(SubMenu, R5));
    R4 = callerR4;
    RETURN_TO_CALLER();
}

/* ── sub_8129C28 ── */
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);
void update_chip_animation(SubMenu *menu);
void release_object_slots(SubMenu *menu);
u32 menu_handle_list_input(SubMenu *menu);
void advance_chip_anim_and_reset_when_done(SubMenu *battleObject);
void alloc_resources_step_state_fade(SubMenu *menu);
void wait_entries_idle_then_fade(SubMenu *object);
void show_state_dialogue(SubMenu *npc);
NpcTalkOutcome run_npc_talk(SubMenu *npc);
void run_script_when_all_cleared(SubMenu *object_addr);
u32 update_screen_fade_state(Rec_update_screen_fade_state_object *object);

/* Menu step, stored as a byte offset into the step handler table. */
enum {
    STEP_CHIP_ANIM = 0x00,
    STEP_RELEASE_SLOTS = 0x04,
    STEP_LIST_INPUT = 0x08,
    STEP_CHIP_ANIM_RESET = 0x0C,
    STEP_ALLOC_RESOURCES = 0x10,
    STEP_WAIT_IDLE = 0x14,
    STEP_STATE_DIALOGUE = 0x18,
    STEP_NPC_TALK = 0x1C,
    STEP_ALLOC_RESOURCES_SECOND = 0x20,
    STEP_ALL_CLEARED_SCRIPT = 0x24,
    STEP_CHECK_FADE = 0x28,
    STEP_ALLOC_RESOURCES_THIRD = 0x2C,
    STEP_WAIT_IDLE_SECOND = 0x30,

    FRAME_UPDATE_ANIM_TABLE_INDEX_sub_8129C28 = 0x13
};

/* Run the handler of the menu's current step, then the per-frame battle
 * update, which keeps the frame's sprites updated. */
void run_menu_step(SubMenu *menu) {
    u32 queue_word = 0; /* word the frame update takes by reference */

    switch (menu->JumpOffset03) {
    case STEP_CHIP_ANIM:
        update_chip_animation(menu);
        break;
    case STEP_RELEASE_SLOTS:
        release_object_slots(menu);
        break;
    case STEP_LIST_INPUT:
        menu_handle_list_input(menu);
        break;
    case STEP_CHIP_ANIM_RESET:
        advance_chip_anim_and_reset_when_done(menu);
        break;
    case STEP_ALLOC_RESOURCES:
    case STEP_ALLOC_RESOURCES_SECOND:
    case STEP_ALLOC_RESOURCES_THIRD:
        alloc_resources_step_state_fade(menu);
        break;
    case STEP_WAIT_IDLE:
    case STEP_WAIT_IDLE_SECOND:
        wait_entries_idle_then_fade(menu);
        break;
    case STEP_STATE_DIALOGUE:
        show_state_dialogue(menu);
        break;
    case STEP_NPC_TALK:
        run_npc_talk(menu);
        break;
    case STEP_ALL_CLEARED_SCRIPT:
        run_script_when_all_cleared(menu);
        break;
    case STEP_CHECK_FADE:
        update_screen_fade_state((Rec_update_screen_fade_state_object *)menu);
        break;
    default: /* past the step table: out of domain */
        break;
    }

    run_battle_frame_battle_runFrameUpdate((u8 *)menu, FRAME_UPDATE_ANIM_TABLE_INDEX_sub_8129C28, &queue_word);
}

Next sub_8129C28(void) {
    u32 menu = R5, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    run_menu_step(G(SubMenu, menu));
    R5 = menu;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceChipAnimStep_8129C74 ── */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);

enum {
    FINAL_ROW_LIMIT = 2,        /* row limit at which nothing is left to do once no work is pending */
    NEXT_JUMP_STEP = 4,         /* jump-table offset of the step after all slots have joined */
    MENU_MODE_ALT_FIRST = 0x14, /* menu modes that have their own sprite animation */
    MENU_MODE_ALT_SECOND = 0x18,
    ANIMATION_ALT_FIRST = 4, /* sprite animations picked by menu mode */
    ANIMATION_ALT_SECOND = 5,
    ANIMATION_DEFAULT = 7
};

/* Sprite animation id for the given menu mode. */
static u32 entity_animation_for_mode(u32 mode) {
    if (mode == MENU_MODE_ALT_FIRST) {
        return ANIMATION_ALT_FIRST;
    }
    if (mode == MENU_MODE_ALT_SECOND) {
        return ANIMATION_ALT_SECOND;
    }
    return ANIMATION_DEFAULT;
}

/* Advances the chip animation and then, depending on how many slots have joined,
 * either fills the next table slot or switches the sprite animation. */
void update_chip_animation(SubMenu *menu) {
    Result_812B318 frames;
    u32 row_limit;

    /* the last argument is only handed back in the result's last word, which is not used here */
    frames = process_dealloc_slots(menu->AnimArg, (BattleObject *)menu);

    row_limit = menu->RowLimit;

    /* Final row limit with no work pending: nothing more to do. */
    if (row_limit == FINAL_ROW_LIMIT && frames.null_slots == 0) {
        return;
    }

    /* Not every slot has joined yet: fill the next one. */
    if (frames.locked_slots != row_limit) {
        /* the original passes the row limit's field offset along as the second value */
        init_next_emotion_slot(menu, frames.locked_slots, offsetof(SubMenu, RowLimit));
        return;
    }

    /* All slots joined: move to the next step and set the sprite animation. */
    menu->JumpOffset03 = NEXT_JUMP_STEP;
    set_entity_animation(entity_animation_for_mode(menu->JumpOffset02), 0);
}

/* battleObject_advanceChipAnimStep_8129C74(r5 = battle object). r4, r5 and r6 are left as they were on entry. */
Next battleObject_advanceChipAnimStep_8129C74(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    update_chip_animation(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseSlotsWhenIdle_8129CB4 ── */
void run_object_chatbox_script(SubMenu *object);

/* Top bit of a slot table entry: a tag on top of the record's address. */
#define SLOT_TAG_BIT 0x80000000u

enum {
    MENU_STEP_SLOTS_RELEASED = 8, /* menu step entered once the slots are released */
    MENU_FLAG_SLOTS_HELD = 1      /* menu flag dropped after the follow-up script */
};

/* Release the slot table of one menu. Each table entry is a record address whose
 * top bit is a tag. If any listed record is busy (non-zero byte 7), nothing changes.
 * Otherwise the tags are cleared, the menu moves to its next step, the menu's
 * chatbox script runs, and the held flag of the menu is cleared. */
void release_object_slots(SubMenu *menu) {
    s32 slot_count = menu->RowLimit;
    s32 slot = 0;

    /* Bail out if any slot's record is busy. The body runs at least once. */
    do {
        SlotObject *marked = marked_slot_objects[slot];
        SlotObject *record = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & SLOT_TAG_BIT));
        if (record->Busy != 0) {
            return;
        }
        slot++;
    } while (slot < slot_count);

    /* Clear the tag bit on every slot entry. */
    slot = 0;
    do {
        unk_20251A0[slot] &= ~SLOT_TAG_BIT;
        slot++;
    } while (slot < slot_count);

    menu->JumpOffset03 = MENU_STEP_SLOTS_RELEASED;

    run_object_chatbox_script(menu);
    menu->MenuFlags &= ~MENU_FLAG_SLOTS_HELD;
}

/* battleObject_releaseSlotsWhenIdle_8129CB4(r4, r5, r6 as saved by the caller) -> r4 r5 r6 (unchanged) */
Next battleObject_releaseSlotsWhenIdle_8129CB4(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6;
    release_object_slots(G(SubMenu, menu));
    R4 = saved_r4;
    R5 = menu;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── menu_handleListInput_8129D00 ── */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8129D00(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8129D00(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void run_object_chatbox_script(SubMenu *object);
void battle_selectTarget(SubMenu *menu);

/* menu_handleListInput_8129D00: handle joystick cursor movement and A/B confirm/back for a menu list. */

enum {
    CURSOR_MOVE_WRAP = 1,         /* cursor movement option: wrap around at the ends */
    JUMP_OFFSET_CLOSE_LIST = 0x0C /* menu state that closes the list */
};

/* Returns the cursor position the list had on entry. */
u32 menu_handle_list_input(SubMenu *menu) {
    u32 pressed_keys = eToolkit.JoypadPtr->Pressed;
    u32 row_count = menu->RowLimit;
    u32 old_cursor = menu->RowIndexPrev;

    CursorMove cursor;
    cursor = move_cursor_up_down(pressed_keys, row_count, CURSOR_MOVE_WRAP, old_cursor);

    if (old_cursor != cursor.index) {
        /* Cursor moved: store the new index and run the script for it. */
        menu->RowIndexPrev = cursor.index;
        run_object_chatbox_script(menu);
    } else if (!call_IsButtonPressed_sub_8129D00(JOYPAD_A)) {
        /* Confirm: play the select sound, then let the target chooser take over. */
        call_PlaySoundEffect_sub_8129D00(SOUND_MENU_SELECT, cursor.wrap_or_sound);
        battle_selectTarget(menu);
    } else if (!call_IsButtonPressed_sub_8129D00(JOYPAD_B)) {
        /* Back out: play the exit sound and mark the list as closing. */
        call_PlaySoundEffect_sub_8129D00(SOUND_EXIT_SUBMENU, cursor.wrap_or_sound);
        menu->JumpOffset03 = JUMP_OFFSET_CLOSE_LIST;
        menu->Unk_1c = 0;
        menu->NextIndex = 0;
        menu->MenuFlags |= 1;
    }

    return old_cursor;
}

/* menu_handleListInput_8129D00(r5 = list base, r6 r7 r10 preserved) -> r4, r5, r6 */
Next menu_handleListInput_8129D00(void) {
    u32 kept_r6 = R6;
    R4 = menu_handle_list_input(G(SubMenu, R5));
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepChipAnimAndReset_8129D58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base);
/* generated wrapper: battleObject_advanceChipAnimFrames_812B318 calls its typed function process_dealloc_slots directly (C values, no guest registers) */
static inline u32 call_battleObject_advanceChipAnimFrames_812B318_sub_8129D58(u32 slot_count, u32 entity_base) {
    return process_dealloc_slots(slot_count, G(BattleObject, entity_base)).success;
}

/* Values written when the finished chip animation puts the object back into its initial chip-use state. */
enum { CHIP_USE_RESET_ANIM_ARG = 3, CHIP_USE_RESET_JUMP_OFFSET = 8 };

/* Advance the battle object's chip animation by one step. */
void advance_chip_anim_and_reset_when_done(SubMenu *battleObject) {
    u32 animResult =
        call_battleObject_advanceChipAnimFrames_812B318_sub_8129D58(battleObject->RowLimit, (uintptr_t)battleObject);

    if (animResult != 0) {
        return;
    }

    battleObject->AnimArg = CHIP_USE_RESET_ANIM_ARG;
    battleObject->JumpOffset02 = CHIP_USE_RESET_JUMP_OFFSET;
    battleObject->JumpOffset03 = 0;
    battleObject->RowIndexPrev = 0;
}

Next battleObject_stepChipAnimAndReset_8129D58(void) {
    advance_chip_anim_and_reset_when_done(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_allocResourcesStepStateFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized);
/* generated wrapper: battle_fillNextTableSlot_812B218 calls its typed function init_next_emotion_slot directly (C values, no guest registers) */
static inline void call_sub_812B218_object_allocResourcesStepStateFade(SubMenu *menu) {
    init_next_emotion_slot(menu, 0, 0);
}

SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index);
/* generated wrapper: sprite_setEntityAnimation calls its typed function set_entity_animation directly (C values, no guest registers) */
static inline void call_sprite_setEntityAnimation_object_allocResourcesStepStateFade(u32 animation, u32 entity_index) {
    set_entity_animation(animation, entity_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_object_allocResourcesStepStateFade(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum {
    /* jump offsets of the menu's sub-step: the one found on entry selects the next one */
    SUBSTEP_FIRST_SOURCE = 0x2C,
    SUBSTEP_AFTER_FIRST_SOURCE = 0x30,
    SUBSTEP_SECOND_SOURCE = 0x20,
    SUBSTEP_AFTER_SECOND_SOURCE = 0x24,
    SUBSTEP_AFTER_OTHER_SOURCE = 0x14,

    /* jump offsets of the menu's step that have their own entity animation */
    STEP_WITH_FIRST_ANIMATION = 0x14,
    STEP_WITH_SECOND_ANIMATION = 0x18,

    /* entity animations for those steps */
    FIRST_STEP_ANIMATION = 4,
    SECOND_STEP_ANIMATION = 5,
    OTHER_STEP_ANIMATION = 7,

    ANIMATED_ENTITY_INDEX = 0,
    MENU_FLAG_FADE_STARTED = 0x10,
    RESOURCE_FADE_TYPE = 8,
    RESOURCE_FADE_STEP = 0x10
};

/* Fade step of the menu's resource allocation: fills one table slot per row
 * (at least once), advances the sub-step, picks the entity animation from the
 * current step, flags the menu and starts the screen fade. */
void alloc_resources_step_state_fade(SubMenu *menu) {
    /* The body runs at least once and repeats while the signed count stays positive. */
    s32 remaining = menu->RowLimit;
    do {
        call_sub_812B218_object_allocResourcesStepStateFade(menu);
        remaining--;
    } while (remaining > 0);

    u8 substep = menu->JumpOffset03;
    u32 next_substep = SUBSTEP_AFTER_OTHER_SOURCE;
    if (substep == SUBSTEP_FIRST_SOURCE) {
        next_substep = SUBSTEP_AFTER_FIRST_SOURCE;
    } else if (substep == SUBSTEP_SECOND_SOURCE) {
        next_substep = SUBSTEP_AFTER_SECOND_SOURCE;
    }
    menu->JumpOffset03 = next_substep;

    u8 step = menu->JumpOffset02;
    u32 animation = OTHER_STEP_ANIMATION;
    if (step == STEP_WITH_FIRST_ANIMATION) {
        animation = FIRST_STEP_ANIMATION;
    } else if (step == STEP_WITH_SECOND_ANIMATION) {
        animation = SECOND_STEP_ANIMATION;
    }
    call_sprite_setEntityAnimation_object_allocResourcesStepStateFade(animation, ANIMATED_ENTITY_INDEX);

    menu->MenuFlags |= MENU_FLAG_FADE_STARTED;

    call_SetScreenFade_object_allocResourcesStepStateFade(RESOURCE_FADE_TYPE, RESOURCE_FADE_STEP);
}

Next object_allocResourcesStepStateFade(void) {
    alloc_resources_step_state_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_waitEntriesIdleThenFade ── */
SetEntityAnimResult set_animation_from_state(SubMenu *entity);
void run_object_chatbox_script(SubMenu *object);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    STATE_SCRIPT_PENDING = 0x30, /* leaving this state also runs the object's chatbox script */
    STATE_AFTER_SCRIPT = 0x28,   /* next state after the script has been started */
    STATE_AFTER_WAIT = 0x18,     /* next state from any other state */
    WAIT_DONE_FADE_TYPE = 8,
    WAIT_DONE_FADE_STEP = 0x10,
};

#define WAIT_ENTRY_MARK 0x80000000u /* top bit of a list entry's record pointer */

/* Once every listed entry is idle, unmark the entries, move the object to its
 * next state and start a screen fade. While any entry is busy, do nothing more
 * and let the caller try again next frame. */
void wait_entries_idle_then_fade(SubMenu *object) {
    set_animation_from_state(object);

    u32 entry_count = object->RowLimit;
    u32 i = 0;

    do {
        SlotObject *marked = marked_slot_objects[i];
        SlotObject *record = (SlotObject *)((u8 *)marked - ((uintptr_t)marked & WAIT_ENTRY_MARK));
        if (record->Busy != 0) {
            return; /* this entry is still busy */
        }
        i++;
    } while (i < entry_count);

    i = 0;
    do {
        unk_20251A0[i] &= ~WAIT_ENTRY_MARK;
        i++;
    } while (i < entry_count);

    if (object->JumpOffset03 == STATE_SCRIPT_PENDING) {
        object->JumpOffset03 = STATE_AFTER_SCRIPT;
        run_object_chatbox_script(object);
        object->MenuFlags &= ~1;
    } else {
        object->JumpOffset03 = STATE_AFTER_WAIT;
    }

    set_screen_fade(WAIT_DONE_FADE_TYPE, WAIT_DONE_FADE_STEP, 0);
}

/* object_waitEntriesIdleThenFade(r5 = object) */
Next object_waitEntriesIdleThenFade(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    wait_entries_idle_then_fade(G(SubMenu, savedR5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── npc_showStateDialogue ── */
u32 screen_fade_active_flag(void);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    DIALOGUE_SHOWN_JUMP_OFFSET = 0x1C /* value of the NPC's jump offset once its line has been started */
};

/* npc_showStateDialogue: unless the screen is fading, show the dialogue line for this NPC's state byte
 * (the script id comes from the table byte_8129E48), then advance the NPC's jump offset. */

void show_state_dialogue(SubMenu *npc) {
    if (screen_fade_active_flag() == 1) {
        /* A fade is running: nothing to show. */
        return;
    }

    /* The low byte of the halfword at CursorAPrev is the NPC's dialogue state. */
    u32 state = npc->CursorAPrev & 0xFF;
    u32 script_id = byte_8129E48[state];
    run_chatbox_text_script(script_id);

    npc->JumpOffset03 = DIALOGUE_SHOWN_JUMP_OFFSET;
}

Next npc_showStateDialogue(void) {
    u32 script_context = R4;
    show_state_dialogue(G(SubMenu, R5));
    R4 = script_context;
    RETURN_TO_CALLER();
}

/* ── npc_talkIfFlagSet ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void run_object_chatbox_script(SubMenu *object);

enum {
    TALK_CHATBOX_FLAG = 8,   /* chatbox flag that must be set for the NPC to react */
    NPC_STATE_MASK = 0xFF,   /* the NPC's state is the low byte of its halfword */
    NPC_STATE_NO_TALK = 9,   /* state that blocks talking */
    NPC_ACTION_TALKING = 8,  /* stored in the NPC when the talk script starts */
    NPC_TALK_CLEARED_BIT = 1 /* NPC menu flag cleared once the script has run */
};

/* The talk result, and whether the NPC's state blocked the talk */

/* If the chatbox talk flag is set and the NPC's state allows it, switch the NPC to talking,
 * run its chatbox script and clear its pending talk bit. */
NpcTalkOutcome run_npc_talk(SubMenu *npc) {
    if (chatbox_mask_eFlags(TALK_CHATBOX_FLAG) == 0) {
        return (NpcTalkOutcome){{0, 0, 0}, false};
    }

    u32 state = npc->CursorAPrev & NPC_STATE_MASK;
    if (state == NPC_STATE_NO_TALK) {
        return (NpcTalkOutcome){{state, NPC_STATE_MASK, 0}, true};
    }

    npc->JumpOffset03 = NPC_ACTION_TALKING;
    run_object_chatbox_script(npc);

    u32 menu_flags = npc->MenuFlags & ~NPC_TALK_CLEARED_BIT;
    npc->MenuFlags = menu_flags;
    return (NpcTalkOutcome){{1, menu_flags, menu_flags}, false};
}

Next npc_talkIfFlagSet(void) {
    NpcTalkOutcome outcome = run_npc_talk(G(SubMenu, R5));
    cpu.c = CARRY_FLAG() | outcome.blocked;
    cpu.v = OVERFLOW_FLAG() & !outcome.blocked;
    RETURN_TO_CALLER();
}

/* ── object_allClearedRunScriptFade ── */
SetEntityAnimResult set_animation_from_state(SubMenu *entity);
u32 run_table_script(u32 text_context, Chatbox *chatbox);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

#define SLOT_TAG 0x80000000u /* top bit of a slot word: the slot is in use */

enum { MENU_STEP_SCRIPT_STARTED = 0x28, CLEARED_FADE = 8, CLEARED_FADE_TIMER = 0x10 };

/* Once the objects of all the menu's slots are idle, clear the slots' tags, start the table's
 * text script and fade the screen. The first slot is looked at even if the count is 0. */
void run_script_when_all_cleared(SubMenu *object_addr) {
    u32 count = object_addr->RowLimit;
    u32 slot = 0;

    set_animation_from_state(object_addr);
    do {
        /* the slot words are pointers with a tag in the top bit */
        const Rec_run_script_when_all_cleared_tracked *tracked =
            (const Rec_run_script_when_all_cleared_tracked *)(uintptr_t)(unk_20251A0[slot] & ~SLOT_TAG);
        if (tracked->unk_07 != 0) {
            return;
        }
        slot++;
    } while (slot < count);

    slot = 0;
    do {
        unk_20251A0[slot] &= ~SLOT_TAG;
        slot++;
    } while (slot < count);

    object_addr->JumpOffset03 = MENU_STEP_SCRIPT_STARTED;
    run_table_script(A_unk_20251A0, (Chatbox *)object_addr);
    set_screen_fade(CLEARED_FADE, CLEARED_FADE_TIMER, 0);
}

/* object_allClearedRunScriptFade(r5 = menu) */
Next object_allClearedRunScriptFade(void) {
    run_script_when_all_cleared(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_checkFadeThenSetStep8_8129ECC ── */
u32 screen_fade_active_flag(void);

enum {
    FADE_STILL_RUNNING = 1, /* screen fade flag while the first fade slot is running */
    STATE_AFTER_FADE = 8    /* state entered once the fade is over */
};

/* Once the screen fade is no longer running, switch to the next state and clear flag bit 0.
 * Returns the screen fade flag that was checked. */
u32 update_screen_fade_state(Rec_update_screen_fade_state_object *object) {
    u32 fade_flag = screen_fade_active_flag();

    if (fade_flag != FADE_STILL_RUNNING) {
        object->unk_03 = STATE_AFTER_FADE;
        object->unk_1B &= ~1u;
    }
    return fade_flag;
}

Next battle_checkFadeThenSetStep8_8129ECC(void) {
    u32 fade_flag = update_screen_fade_state(G(Rec_update_screen_fade_state_object, R5));
    RETURN_TO_CALLER();
}

/* ── menu_screens3TickSpritesAndFade_8129EE4 ── */
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);
EStructLastValues update_estruct_sprites(void);

void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_sub_8129EE4(void) {
    run_all_update_handlers();
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    bool z;
} call_IsScreenFadeActive_result_sub_8129EE4;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_8129EE4 call_IsScreenFadeActive_sub_8129EE4(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_8129EE4){result, (u32)result == (u32)1};
}

enum {
    MENU_STATE_AFTER_FADE = 4,
    MENU_SUBSTATE_START = 0,
};

/* Draw and update the scene for one frame; once the screen fade check clears Z, advance to the next menu state. */
void update_scene_until_fade_done(SubMenu *state, bool carry, bool overflow, u32 row, u32 table) {
    call_IsScreenFadeActive_result_sub_8129EE4 fade;

    sprite_drawIfFlagSet(state, carry, overflow, &row, &table);
    call_entity_runAllUpdateHandlers_80465BC_sub_8129EE4();
    update_estruct_sprites();

    fade = call_IsScreenFadeActive_sub_8129EE4();
    if (fade.z) {
        return;
    }

    state->JumpOffset01 = MENU_STATE_AFTER_FADE;
    state->JumpOffset02 = MENU_SUBSTATE_START;
}

/* menu_screens3TickSpritesAndFade_8129EE4(r5 = state object) */
Next menu_screens3TickSpritesAndFade_8129EE4(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    update_scene_until_fade_done(G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG(), R2, R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── sub_8129F04 ── */
void run_kind_handler(SubMenu *menu);
void dispatch_state_handler_sub_8129FE0(SubMenu *state_ptr);
JumpOffsetResult read_jump_offset00(void);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);
void commit_sprite(const SubMenu *menu);

/* Selectors of off_8129F1C (a byte offset; the ROM words, in order: 0x08129f29, 0x08129fe1, 0x08129fe1). */
enum {
    RUN_OBJECT_DRAW_BY_KIND_THEN_COMMIT = 0,
    RUN_SUB_8129F04 = 4,
    RUN_SUB_2 = 8,
};

/* Run the handler of the link state (a byte offset into the handler table), then the update of the waiting state. */
static void run_jump_table_step(SubMenu *menu) {
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    switch (read_jump_offset00().offset_byte) {
    case RUN_OBJECT_DRAW_BY_KIND_THEN_COMMIT:
        run_kind_handler(menu);
        commit_sprite(menu);
        break;
    case RUN_SUB_8129F04:
    case RUN_SUB_2:
        dispatch_state_handler_sub_8129FE0(menu);
        break;
    default: /* past the handler table */
        break;
    }
    run_wait_state_step(menu, &queueWord);
}

/* sub_8129F04(r5 = menu) */
Next sub_8129F04(void) {
    u32 saved_r5 = R5;
    run_jump_table_step(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_drawByKindThenCommit_8129F28 ── */
void setup_link_state(SubMenu *menu);
void submenu_waitCancelButton_body(SubMenu *submenu);
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);

/* Drawing one battle object (object_drawByKindThenCommit_8129F28).
 *
 * The kind byte of the object selects one of two handlers. The handler does
 * the type-specific work and may move on to another object. The sprite of that
 * object is then committed to the OAM if its visibility flag is set. */

/* The kind byte is a byte offset into the two-entry handler table. */
enum { KIND_LINK_INIT = 0, KIND_WAIT_CANCEL = 4 };

/* Run the handler for the object's kind. */
void run_kind_handler(SubMenu *menu) {
    switch (menu->JumpOffset02) {
    case KIND_LINK_INIT:
        setup_link_state(menu);
        break;
    case KIND_WAIT_CANCEL:
        submenu_waitCancelButton_body(menu);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* Commit the object's sprite if it is visible. */
void commit_sprite(const SubMenu *menu) {
    u32 row = 0;
    u32 table = 0;

    /* the resulting flags, row and table are not used by callers */
    sprite_drawIfFlagSet(menu, false, false, &row, &table);
}

Next object_drawByKindThenCommit_8129F28(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_kind_handler(G(SubMenu, object));
    commit_sprite(G(SubMenu, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── eLink_initSessionForNewUse_8129F48 ── */
void install_link_interrupts(void);
void reset_link_state_for_new_use(u32 value);
void link_reset_and_return(void);
void camera_init_sub_803DCE8(u32 clear_bytes, u32 record_index, u32 setting, u32 mode);
void zero_fill_after_setup(void);
void mode_dispatch(void);
void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E);
void run_class_dispatch(SubMenu *menu);

enum {
    LINK_SESSION_WAIT_STEP = 4, /* SubMenu.JumpOffset02 once the session is set up */
    LINK_SESSION_STATE = 4,
    LINK_SESSION_RECORD_BYTES = 0x10, /* size of the record that goes over the link */
    LINK_SESSION_SETUP_INDEX = 3,
    LINK_SESSION_SETTING = 2,
    LINK_SESSION_WORD = 0x42523545, /* "E5RB": both games must send the same word */
    LINK_SESSION_MODE = 0x2000
};

/* Start a link session for the link menus. */
void setup_link_state(SubMenu *menu) {
    install_link_interrupts();
    menu->JumpOffset02 = LINK_SESSION_WAIT_STEP;
    reset_link_state_for_new_use(LINK_SESSION_STATE);
    link_reset_and_return();
    camera_init_sub_803DCE8(LINK_SESSION_RECORD_BYTES, LINK_SESSION_SETUP_INDEX, LINK_SESSION_SETTING, 0);
    zero_fill_after_setup();
    mode_dispatch();
    store_link_state_fields(LINK_SESSION_WORD, LINK_SESSION_MODE, 0);
    run_class_dispatch(menu);
}

Next eLink_initSessionForNewUse_8129F48(void) {
    setup_link_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_waitCancelButton ── */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_waitCancelButton(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_waitCancelButton(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
/* generated wrapper: sub_81325F4 calls its typed function lookup_table_byte_sub_81325F4 directly (C values, no guest registers) */
static inline u32 call_sub_81325F4_submenu_waitCancelButton(u32 index) {
    return lookup_table_byte_sub_81325F4(index).value;
}

u32 lookup_table_byte_sub_81325E4(u32 index);
/* generated wrapper: sub_81325E4 calls its typed function lookup_table_byte_sub_81325E4 directly (C values, no guest registers) */
static inline u32 call_sub_81325E4_submenu_waitCancelButton(u32 index) {
    return lookup_table_byte_sub_81325E4(index);
}

u32 submenu_reset_state(SubMenu *submenu);
/* generated wrapper: submenu_resetState calls its typed function submenu_reset_state directly (C values, no guest registers) */
static inline void call_submenu_resetState(SubMenu *submenu) {
    submenu_reset_state(submenu);
}

LinkFrameResult link_dispatch_mode_handler(void);

enum {
    LINK_STATUS_RETURN_TO_ROOT = 2, /* link handler result: abandon the current screen */
    LINK_STATUS_RESTART_STEP = 4,   /* link handler result: restart the current step */
    SUBMENU_STATE_EXIT = 8,         /* state entered after B is pressed */
    SUBMENU_STATE_ROOT = 0x10,      /* state entered when the link handler asks to return */
    SUBMENU_EXIT_STEP = 4           /* starting step of the exit state */
};

/* Per-frame submenu handler: runs the link mode handler and waits for a B press.
 * The parameters after `submenu` are not read. */
void submenu_waitCancelButton_body(SubMenu *submenu) {
    LinkFrameResult frame = link_dispatch_mode_handler();

    if (frame.status == LINK_STATUS_RETURN_TO_ROOT) {
        /* Reset path: clear the menu state and return to the submenu root. */
        submenu->JumpOffset01 = SUBMENU_STATE_ROOT;
        submenu->JumpOffset02 = 0;
        submenu->PieceXOrCount = 0;
        call_submenu_resetState(submenu);
        return;
    }
    if (frame.status == LINK_STATUS_RESTART_STEP) {
        submenu->JumpOffset02 = 0;
    }

    /* Only a B press leaves the submenu; otherwise keep waiting. */
    if (call_IsButtonPressed_submenu_waitCancelButton(JOYPAD_B)) {
        return;
    }

    call_PlaySoundEffect_submenu_waitCancelButton(SOUND_EXIT_SUBMENU, frame.sound_param);
    submenu->JumpOffset01 = SUBMENU_STATE_EXIT;

    /* The palette step chooses which table gives the follow-up state. */
    u32 palette_step = submenu->PaletteStep;
    if (palette_step != 0) {
        u32 next_state = call_sub_81325E4_submenu_waitCancelButton(palette_step);
        submenu->JumpOffset02 = next_state;
    } else {
        u32 next_state = call_sub_81325F4_submenu_waitCancelButton(submenu->RowIndex);
        submenu->JumpOffset02 = next_state;
    }
    submenu->JumpOffset03 = SUBMENU_EXIT_STEP;
}

Next submenu_waitCancelButton(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    submenu_waitCancelButton_body(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8129FE0 ── */
/* Calls the handler at (handler table + byte index), passing the index in r1.
 * Register form: the handler is reached through a code address. */
static void call_guest_handler(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* Dispatches on the byte at state_ptr+2. The table is indexed by byte offset,
 * not by word index, so the byte is used directly as the offset. */
void dispatch_state_handler_sub_8129FE0(SubMenu *state_ptr) {
    u32 index = state_ptr->JumpOffset02;
    u32 handler = off_8129FF4[index / sizeof(*off_8129FF4)];
    call_guest_handler(handler, index);
}

/* sub_8129FE0(r5 = state pointer) -> r5 r6 r10 r11 as left by the handler */
Next sub_8129FE0(void) {
    dispatch_state_handler_sub_8129FE0(G(SubMenu, R5));
    RETURN_TO_CALLER();
}
