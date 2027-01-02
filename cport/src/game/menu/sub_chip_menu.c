/*
 * menu/sub_chip_menu.c
 * The sub chip menu.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── DispatchSubChipMenu8123F5C ── */
/* the handlers of jt_8123F70 (typed functions, called directly) */
void submenu_subchip_init(SubMenu *state);
void submenu_subchip_dispatch_submenu_subchip_dispatch_812407C(SubMenu *state_a5);
void submenu_subchip_frame(SubMenu *state);
/* Selectors of jt_8123F70 (a byte offset; the ROM words, in order: 0x08123f7d, 0x0812407d, 0x08124351). */
enum {
    RUN_SUBMENU_SUBCHIP_INIT_8123F7C = 0,
    RUN_SUBMENU_SUBCHIP_DISPATCH_812407C = 4,
    RUN_SUBMENU_SUBCHIP_8124350 = 8,
};

/* Run the handler for the menu's current sub-state. The sub-state is a raw byte
 * at offset 1 of the state struct, used directly as a byte offset into the
 * jump table (not scaled). */
void dispatch_subchip_menu(SubMenu *state) {
    u32 table_offset = state->JumpOffset01;
    switch (table_offset) {
    case RUN_SUBMENU_SUBCHIP_INIT_8123F7C:
        submenu_subchip_init(state);
        break;
    case RUN_SUBMENU_SUBCHIP_DISPATCH_812407C:
        submenu_subchip_dispatch_submenu_subchip_dispatch_812407C(state);
        break;
    case RUN_SUBMENU_SUBCHIP_8124350:
        submenu_subchip_frame(state);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf6ddb5f0) */
        break;
    }
}

/* DispatchSubChipMenu8123F5C(r5 = state) -> void */
Next DispatchSubChipMenu8123F5C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_subchip_menu(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_init_8123F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_submenu_subchip_init_8123F7C(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_submenu_subchip_init_8123F7C(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_submenu_subchip_init_8123F7C(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_submenu_subchip_init_8123F7C(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_submenu_subchip_init_8123F7C(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C
call_battleObject_advanceAnimTableBy0xFF_8120CC8_submenu_subchip_init_8123F7C(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C){result.index,
                                                                                                  result.byte};
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void reset_entity_records(void);
void fill_key_item_table(void);
void subchip_initGfx_init(void);
void fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(u32 dest, u16 *tilemap, u32 width, u32 rows,
                                                                  u32 first_tile);
void draw_text_rows(void);
CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC copy_tile_block_8x12(
    CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC caller);
u32 refresh_text_box(SubMenu *submenu);
void update_score_tilemap(Rec_update_score_tilemap_scoreboard *scoreboard);
u32 spawn_emotion_records(EmotionRecord *record);

enum {
    SUBCHIP_OVERLAY_PALETTE_ENTRY = 0x10,
    SUBCHIP_LCD_CONTROL = 0x1F40,
    SUBMENU_STEP_AFTER_SETUP = 4,
    SUBMENU_INITIAL_SUBSTATE = 6,

    SUBCHIP_FADE_TYPE = 8,
    SUBCHIP_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET = 0,

    /* tilemap blocks: width in tiles, height in two-row bands, first tile entry */
    LIST_WIDTH = 8,
    LIST_BANDS = 6,
    LIST_FIRST_TILE = 0x306200,
    TEXT_BOX_WIDTH = 0xB,
    TEXT_BOX_BANDS = 3,
    TEXT_BOX_FIRST_TILE = 0x30B380,
    STRIP_WIDTH_submenu_subchip_init_8123F7C = 8,
    TOP_STRIP_FIRST_TILE = 0x306220,
    MIDDLE_STRIP_FIRST_TILE = 0x306230,
    BOTTOM_STRIP_FIRST_TILE = 0x306240,
};

/* Sets the display mode and resets the background scroll positions. */
static void set_render_info_defaults(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    render_info->LCDControl = SUBCHIP_LCD_CONTROL;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;
}

/* Shows the current navi's current and max HP in the submenu state. */
static void store_navi_hp(Rec_store_navi_hp_state *state) {
    u32 navi = call_GetCurPETNavi_submenu_subchip_init_8123F7C();
    u32 cur_hp = call_GetCurPETNaviStatsHword(navi, offsetof(NaviStats, CurHP));
    u32 max_hp = call_GetCurPETNaviStatsHword(navi, offsetof(NaviStats, MaxHP));

    state->unk_18 = cur_hp;
    state->unk_1A = max_hp;
}

/* Sub-chip screen setup: clears the graphics buffers, starts the fade, resets the
 * scene records, draws the tilemaps and shows the navi HP. */
void submenu_subchip_init(SubMenu *state) {
    call_zeroFillVRAM_submenu_subchip_init_8123F7C();
    call_ZeroFill_byte_3001960_submenu_subchip_init_8123F7C();
    call_ZeroFillGFX30025c0_submenu_subchip_init_8123F7C();

    call_toolkit_applyOverlayPalette_80015FC_submenu_subchip_init_8123F7C(SUBCHIP_OVERLAY_PALETTE_ENTRY);
    set_render_info_defaults();

    state->JumpOffset01 = SUBMENU_STEP_AFTER_SETUP;
    state->JumpOffset02 = 0;
    set_screen_fade(SUBCHIP_FADE_TYPE, SUBCHIP_FADE_STEP, FIRST_FADE_SLOT_OFFSET);

    reset_entity_records();
    fill_key_item_table();

    state->SubStateOffset = SUBMENU_INITIAL_SUBSTATE;
    subchip_initGfx_init();

    fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(A_unk_201EC2C, unk_201EC2C, LIST_WIDTH, LIST_BANDS,
                                                                 LIST_FIRST_TILE);
    draw_text_rows();
    copy_tile_block_8x12((CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC){0, state});

    state->PetSlot = 0;
    state->YesNoCursor = 0;
    state->FrameCounter = 0;
    state->ExitFlags = 0;

    store_navi_hp((Rec_store_navi_hp_state *)state);

    fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(A_submenuSubchipTileIds, submenuSubchipTileIds,
                                                                 TEXT_BOX_WIDTH, TEXT_BOX_BANDS, TEXT_BOX_FIRST_TILE);
    refresh_text_box(state);

    fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(
        A_unk_201EC8C, unk_201EC8C, STRIP_WIDTH_submenu_subchip_init_8123F7C, 1, TOP_STRIP_FIRST_TILE);
    fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(
        A_middleStripTilemap, middleStripTilemap, STRIP_WIDTH_submenu_subchip_init_8123F7C, 1, MIDDLE_STRIP_FIRST_TILE);
    fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(
        A_unk_201ECCC, unk_201ECCC, STRIP_WIDTH_submenu_subchip_init_8123F7C, 1, BOTTOM_STRIP_FIRST_TILE);
    update_score_tilemap((Rec_update_score_tilemap_scoreboard *)state);

    spawn_emotion_records(byte_8123F40);

    {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C anim =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_submenu_subchip_init_8123F7C(0, dword_8123F3C);
        state->YesNoCursor = anim.index;
        state->RowIndex = anim.byte;
    }
}

Next submenu_subchip_init_8123F7C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    submenu_subchip_init(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_dispatch_812407C ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);
u32 refresh_text_box(SubMenu *submenu);
void update_background_strips(void);
void subchip_submenu_tick(SubMenu *state);
u32 submenu_subchip_handle(SubMenu *state, u32 sound_param, u32 dialog_context);
void resume_subchip_menu_if_chatbox_closed(SubMenu *state);
u32 submenu_subchip_dispatch(SubMenu *menu, u32 sound_param);
void submenu_subchip_update(SubMenu *menu);
SubchipExit submenu_subchip(Rec_submenu_subchip_state *state, u32 fadeParams, bool carry, bool overflow);
u32 advance_subchip_submenu_after_fade_check(SubMenu *state);

/* Phases of the sub-chip submenu, as byte offsets into its handler table. */
enum {
    PHASE_FADE_IN = 0x00,
    PHASE_INPUT = 0x04,
    PHASE_WAIT_CHATBOX = 0x08,
    PHASE_CHATBOX_STEP = 0x0C,
    PHASE_CONSUME_SUBCHIP = 0x10,
    PHASE_USE_KEY_SUBCHIP = 0x14,
    PHASE_EXIT_FADE = 0x18
};

/* Run the handler of the current sub-chip submenu phase, then the per-frame
 * entity, sprite, text box and background updates.
 * Returns the address of the submenu state as the phase handler leaves it. */
static u32 run_subchip_menu_phase(SubMenu *state, u32 sound_or_fade_param, u32 input_value4, u32 input_value6,
                                  u32 input_value7) {
    u32 menu_address = (uintptr_t)state;
    u32 queue_word = 0;

    switch (state->JumpOffset02) {
    case PHASE_FADE_IN:
        subchip_submenu_tick(state);
        break;
    case PHASE_INPUT:
        submenu_subchip_handle(state, sound_or_fade_param, input_value4);
        break;
    case PHASE_WAIT_CHATBOX:
        resume_subchip_menu_if_chatbox_closed(state);
        break;
    case PHASE_CHATBOX_STEP:
        menu_address = submenu_subchip_dispatch(state, sound_or_fade_param);
        break;
    case PHASE_CONSUME_SUBCHIP:
        submenu_subchip_update(state);
        break;
    case PHASE_USE_KEY_SUBCHIP:
        submenu_subchip((Rec_submenu_subchip_state *)state, sound_or_fade_param, false, false);
        break;
    case PHASE_EXIT_FADE:
        advance_subchip_submenu_after_fade_check(state);
        break;
    default: /* past the end of the table: never happens */
        break;
    }

    run_all_update_handlers();
    update_estruct_sprites_with_queue_word(&queue_word);
    refresh_text_box(state);
    update_background_strips();
    return menu_address;
}

void submenu_subchip_dispatch_submenu_subchip_dispatch_812407C(SubMenu *state_a5) {
    run_subchip_menu_phase(state_a5, 0, 0, 0, 0);
}

/* submenu_subchip_dispatch_812407C: (r5 = state) -> r5 = state */
Next submenu_subchip_dispatch_812407C(void) {
    u32 saved_r8 = R8, saved_r9 = R9;
    R5 = run_subchip_menu_phase(G(SubMenu, R5), R2, R4, R6, R7);
    R8 = saved_r8;
    R9 = saved_r9;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81240BC ── */
u32 tick_subchip_oam_and_anim(SubMenu *obj);
u32 screen_fade_active_flag(void);

enum {
    SUBCHIP_STEP_AFTER_FADE = 4 /* sub-menu jump offset selected once the screen fade is over */
};

/* Advance the subchip submenu one frame: tick its OAM and animation, then move on
 * to the next step when the screen fade is no longer running. */
void subchip_submenu_tick(SubMenu *state) {
    tick_subchip_oam_and_anim(state);

    if (screen_fade_active_flag() != 1) {
        state->JumpOffset02 = SUBCHIP_STEP_AFTER_FADE;
    }
}

Next submenu_subchip_81240BC(void) {
    subchip_submenu_tick(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81240D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_subchip_81240D0(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_map_group_dialog(u32 context, SubMenu *actor);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
u32 tick_subchip_oam_and_anim(SubMenu *obj);

enum {
    SUBCHIP_MENU_EXIT_SELECTION = 8, /* entry confirmed when leaving with Start/B */
    CURSOR_OPTION_WRAP = 1           /* cursor wraps around the ends of the list */
};

/* One entry of the sub-chip slot table, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 HasSubChip;
} SubChipSlot;

/* Sub-chip submenu handler: Start/B exits, A uses the highlighted sub-chip,
 * Up/Down moves the cursor. Always finishes by animating the submenu, and
 * returns the submenu address that the animation tick leaves behind.
 * SubStateOffset holds the number of sub-chip options (0 = none). */
u32 submenu_subchip_handle(SubMenu *state, u32 sound_param, u32 dialog_context) {
    /* Start or B: confirm exit and fade out */
    if (!call_IsButtonPressed_submenu_subchip_81240D0(JOYPAD_START | JOYPAD_B)) {
        submenu_confirm_exit_and_fade(SUBCHIP_MENU_EXIT_SELECTION, state, sound_param);
        return tick_subchip_oam_and_anim(state);
    }

    /* A pressed and there are options: try to use the highlighted slot */
    if (state->SubStateOffset != 0 && !call_IsButtonPressed_submenu_subchip_81240D0(JOYPAD_A)) {
        u16 cursor = state->SelectedIndex;
        const SubChipSlot *slots = (const SubChipSlot *)unk_201C400;
        if (slots[cursor].HasSubChip == 0) {
            play_sound_effect(SOUND_CANT_JACK_IN, sound_param);
            return tick_subchip_oam_and_anim(state);
        }
        /* filled slot: run the map's dialog, then play the select sound */

        run_map_group_dialog(dialog_context, state);
        play_sound_effect(SOUND_MENU_SELECT, sound_param);
        return tick_subchip_oam_and_anim(state);
    }

    /* Up/Down cursor movement, only with more than one option */
    Joypad *joypad = eToolkit.JoypadPtr;
    u16 held = joypad->LowSensitivityHeld;
    u32 count = state->SubStateOffset;

    if (count > 1) {
        CursorMove move = move_cursor_up_down(held, count, CURSOR_OPTION_WRAP, state->SelectedIndex);
        state->SelectedIndex = move.index;
    }
    return tick_subchip_oam_and_anim(state);
}

/* submenu_subchip_81240D0(r2, r4, r5, r6, r7, r10) → r5 r8 r9 r10 r11 r12 */
Next submenu_subchip_81240D0(void) {
    R5 = submenu_subchip_handle(G(SubMenu, R5), R2, R4);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124134 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_subchip_8124134(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum {
    CHATBOX_OPEN_MASK = 0x80,
    SUBCHIP_RESUME_OFFSET = 4,
};

/* Restore the subchip menu state once the chatbox closes. */
void resume_subchip_menu_if_chatbox_closed(SubMenu *state) {
    if (call_chatbox_mask_eFlags2009F38_submenu_subchip_8124134(CHATBOX_OPEN_MASK)) {
        state->JumpOffset02 = SUBCHIP_RESUME_OFFSET;
    }
}

/* submenu_subchip_8124134: r5 = state; no outputs. */
Next submenu_subchip_8124134(void) {
    resume_subchip_menu_if_chatbox_closed(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_dispatch_8124144 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
void update_subchip_heal(SubMenu *menu, u32 sound_param);
void submenu_subchip_core(SubMenu *menu);
u32 run_subchip_chatbox_script(SubMenu *menu);
u32 submenu_subchip_setup(SubMenu *menu);
void submenu_subchip_close(SubMenu *submenu);

enum {
    /* byte offsets into the step handler table */
    STEP_HEAL = 0,
    STEP_HEAL_ALTERNATE = 4,
    STEP_SNEAK_RUN = 8,
    STEP_CHATBOX_SCRIPT = 0xC,
    STEP_LOCK_ON = 0x10,
    STEP_CLOSE = 0x14,

    /* menu state entered when the chatbox ends the current step */
    MENU_STATE_AFTER_CHATBOX = 4,

    /* menu option bit: run the step without looking at the chatbox */
    MENU_IGNORES_CHATBOX = 1,

    /* chatbox event flags */
    CHATBOX_FLAG_ACTIVE = 0x80,
    CHATBOX_FLAG_END_STEP = 0x10,
    CHATBOX_FLAG_CHECK_STATE = 0x20
};

/* Runs the step handler selected by the menu's handler offset. Returns the menu
 * address as the handler leaves it. */
static u32 run_substate_handler(SubMenu *menu, u32 sound_param) {
    /* the header has no members for the menu's handler offset */
    Rec_submenu_subchip_dispatch_state *state = (Rec_submenu_subchip_dispatch_state *)menu;

    switch (state->unk_03) {
    case STEP_HEAL:
    case STEP_HEAL_ALTERNATE:
        update_subchip_heal(menu, sound_param);
        break;
    case STEP_SNEAK_RUN:
        submenu_subchip_core(menu);
        break;
    case STEP_CHATBOX_SCRIPT:
        return run_subchip_chatbox_script(menu);
    case STEP_LOCK_ON:
        return submenu_subchip_setup(menu);
    case STEP_CLOSE:
        submenu_subchip_close(menu);
        break;
    default: /* past the handler table: not a valid menu step */
        break;
    }
    return (uintptr_t)menu;
}

/* Per-frame dispatch of the sub-chip menu: waits on the chatbox, then either runs
 * the current step or moves the menu on. Returns the menu address. */
u32 submenu_subchip_dispatch(SubMenu *menu, u32 sound_param) {
    /* the header has no members for the menu's state and option bytes */
    Rec_submenu_subchip_dispatch_state *state = (Rec_submenu_subchip_dispatch_state *)menu;

    if (state->unk_11 & MENU_IGNORES_CHATBOX) {
        return run_substate_handler(menu, sound_param);
    }

    if (chatbox_mask_eFlags(CHATBOX_FLAG_ACTIVE) == 0) {
        return (uintptr_t)menu;
    }

    if (chatbox_mask_eFlags(CHATBOX_FLAG_END_STEP) != 0) {
        state->unk_02 = MENU_STATE_AFTER_CHATBOX;
        return (uintptr_t)menu;
    }

    if (chatbox_mask_eFlags(CHATBOX_FLAG_CHECK_STATE) == 0) {
        return (uintptr_t)menu;
    }

    /* Chatbox state clear: run the step. */
    if (chatbox_get_state() == 0) {
        return run_substate_handler(menu, sound_param);
    }

    state->unk_02 = MENU_STATE_AFTER_CHATBOX;
    return (uintptr_t)menu;
}

/* Thin adapter: r5 = menu pointer in and out; r2 goes to the heal step. */
Next submenu_subchip_dispatch_8124144(void) {
    R5 = submenu_subchip_dispatch(G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81241A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_subchip_81241A0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void chatbox_run_text_script(u32 script_idx);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline SubMenu *call_chatbox_runScript201C100_812474C_submenu_subchip_81241A0(u32 script_idx,
                                                                                     SubMenu *runner_arg_b) {
    chatbox_run_text_script(script_idx);
    return runner_arg_b;
}

void build_bcd_tilemap(u16 *tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j, u32 bg_i);
/* generated wrapper: scoreboard_buildScoreBcdTilemap_8120900 calls its typed function build_bcd_tilemap directly (C values, no guest registers) */
static inline void call_scoreboard_buildScoreBcdTilemap_8120900(u32 tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j,
                                                                u32 bg_i) {
    build_bcd_tilemap(G(u16, tile_map), val1, val2, base_id, bg_j, bg_i);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_submenu_subchip_81241A0(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

enum {
    HEAL_FLAG_STARTED = 1,           /* exit flags bit: healing is in progress */
    HEAL_STATE_DONE = 0x10,          /* submenu state after the last heal step */
    HEAL_SCRIPT_RECOVERED = 8,       /* text script: HP recovered */
    HEAL_SCRIPT_FULL_HP = 9,         /* text script: HP is full */
    NAVI_STAT_CUR_HP = 0x40,         /* NaviStats field holding the current HP */
    HP_COUNTER_TILE_BASE = 0x3091E0, /* base tile id of the "current / max" HP digits */
    HP_COUNTER_BG_J = 2,             /* background position of the HP counter */
    HP_COUNTER_BG_I = 3
};

/* One frame of a SubChip's HP recovery: move HP from the remaining heal amount
 * to the navi (1 per frame, or all of it when B is pressed), redraw the HP
 * counter and save the new HP to the current navi's stats.
 * In this submenu, ScrollX holds the current HP and ScrollXPrev the maximum HP. */
void update_subchip_heal(SubMenu *menu, u32 sound_param) {
    u32 step = 1;
    Joypad *joypad = eToolkit.JoypadPtr;

    if (joypad->Pressed & JOYPAD_B) {
        step = menu->HealAmountLeft;
    }

    /* play the recovery sound once when healing starts */
    u32 flags = menu->ExitFlags;
    if (!(flags & HEAL_FLAG_STARTED)) {
        menu->ExitFlags = flags | HEAL_FLAG_STARTED;
        call_PlaySoundEffect_submenu_subchip_81241A0(SOUND_UNK_8A, sound_param);
    }

    u32 script = HEAL_SCRIPT_RECOVERED;

    /* this step uses up the rest of the heal amount */
    if (menu->HealAmountLeft <= step) {
        menu->JumpOffset02 = HEAL_STATE_DONE;
    }

    u32 new_hp = (u16)menu->ScrollX + step;
    u32 max_hp = (u16)menu->ScrollXPrev;
    if (new_hp <= max_hp) {
        menu->ScrollX = new_hp;
        menu->HealAmountLeft -= step;
    } else {
        /* HP is capped at the maximum, which also ends the healing */
        menu->ScrollX = max_hp;
        menu->JumpOffset02 = HEAL_STATE_DONE;
        script = HEAL_SCRIPT_FULL_HP;
    }

    if (menu->JumpOffset02 == HEAL_STATE_DONE) {
        menu = call_chatbox_runScript201C100_812474C_submenu_subchip_81241A0(script, menu);
        menu->ExitFlags &= ~HEAL_FLAG_STARTED;
    }

    /* draw "current / max" HP */
    call_scoreboard_buildScoreBcdTilemap_8120900(A_unk_201C4B0, (u16)menu->ScrollX, (u16)menu->ScrollXPrev,
                                                 HP_COUNTER_TILE_BASE, HP_COUNTER_BG_J, HP_COUNTER_BG_I);

    u32 navi = call_GetCurPETNavi_submenu_subchip_81241A0();
    call_SetCurPETNaviStatsHword(navi, NAVI_STAT_CUR_HP, (u16)menu->ScrollX);
}

/* submenu_subchip_81241A0(r5 = submenu state, r10 = toolkit, r2 = passed to PlaySoundEffect) */
/* register form: r4, r6 and r7 are preserved for the caller, but the call wrappers
 * and callees overwrite them, so they are saved and restored around the call. */
Next submenu_subchip_81241A0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_subchip_heal(G(SubMenu, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void chatbox_run_text_script(u32 script_idx);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline u32 call_chatbox_runScript201C100_812474C_submenu_subchip_8124230(u32 script_idx, u32 runner_arg_b) {
    chatbox_run_text_script(script_idx);
    return runner_arg_b;
}

enum {
    SNEAKRUN_EVENT_HIGH = 0x17,         /* EVENT_170A, high byte */
    SNEAKRUN_EVENT_LOW = 0x0A,          /* EVENT_170A, low byte */
    SNEAKRUN_STEPS = 6000,              /* how long SneakRun lasts */
    SUBMENU_STATE_SNEAKRUN_TEXT = 0x10, /* sub-chip menu state after using SneakRun */
    SNEAKRUN_TEXT_SCRIPT = 0x0A         /* chatbox script shown on using SneakRun */
};

/* Using the SneakRun sub-chip: sets its event flag, starts the step counter, moves
 * the menu on and runs the chatbox script with the menu's text parameter. */
void submenu_subchip_core(SubMenu *menu) {
    call_SetEventFlagFromImmediate(SNEAKRUN_EVENT_HIGH, SNEAKRUN_EVENT_LOW);

    eToolkit.S2001c04_Ptr->SneakRunStepsLeft = SNEAKRUN_STEPS;

    menu->JumpOffset02 = SUBMENU_STATE_SNEAKRUN_TEXT;

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = *(u16 *)&menu->TextParam; /* read as a halfword */

    call_chatbox_runScript201C100_812474C_submenu_subchip_8124230(SNEAKRUN_TEXT_SCRIPT, (uintptr_t)menu);
}

/* submenu_subchip_8124230(r5 = sub-chip menu, r10 = toolkit) -> r5 (unchanged) */
Next submenu_subchip_8124230(void) {
    submenu_subchip_core(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_812425C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_submenu_subchip_812425C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void chatbox_run_text_script(u32 script_idx);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline u32 call_chatbox_runScript201C100_812474C_submenu_subchip_812425C(u32 script_idx, u32 runner_arg_b) {
    chatbox_run_text_script(script_idx);
    return runner_arg_b;
}

enum {
    SUBMENU_STATE_SUBCHIP_MESSAGE = 0x10, /* menu state while the sub-chip message is up */
    SUBCHIP_MESSAGE_TEXT_SCRIPT = 0xA     /* chatbox script this menu step plays */
};

/* Run the subchip chatbox script for the menu. Sets EVENT_1709, moves the
 * menu to its message state, copies the menu's stored text parameter into the
 * chatbox, then runs the chatbox script. Returns the menu address as the
 * chatbox script runner hands it back. */
u32 run_subchip_chatbox_script(SubMenu *menu) {
    call_SetEventFlagFromImmediate_submenu_subchip_812425C(EVENT_1709 >> 8, EVENT_1709 & 0xFF);
    menu->JumpOffset02 = SUBMENU_STATE_SUBCHIP_MESSAGE;

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    /* the text parameter is read as a halfword here */
    chatbox->TextParam1 = *(u16 *)&menu->TextParam;

    return call_chatbox_runScript201C100_812474C_submenu_subchip_812425C(SUBCHIP_MESSAGE_TEXT_SCRIPT, (uintptr_t)menu);
}

/* submenu_subchip_812425C(r5 = submenu) -> r5
 * The original pushes and pops r4, so r4 is restored on return. */
Next submenu_subchip_812425C(void) {
    u32 saved_r4 = R4;
    R5 = run_subchip_chatbox_script(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_812427C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_submenu_subchip_812427C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void chatbox_run_text_script(u32 script_idx);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline u32 call_chatbox_runScript201C100_812474C_submenu_subchip_812427C(u32 script_idx, u32 runner_arg_b) {
    chatbox_run_text_script(script_idx);
    return runner_arg_b;
}

enum {
    SUBCHIP_EVENT_HIGH = 0x17, /* high byte of EVENT_170B */
    SUBCHIP_EVENT_LOW = 0x0B,  /* low byte of EVENT_170B */
    SUBCHIP_ENCOUNTER_GATE_VALUE = 0x1770,
    SUBMENU_STATE_SUBCHIP_SCRIPT = 0x10,
    SUBCHIP_TEXT_SCRIPT = 0x0A
};

/* Subchip submenu setup: sets EVENT_170B, writes the subchip object's gate value
 * and battle data pointer, moves the menu to its script state and runs the subchip
 * chatbox script with the menu's 16-bit text parameter.
 * Returns the menu state's address. */
u32 submenu_subchip_setup(SubMenu *menu) {
    call_SetEventFlagFromImmediate_submenu_subchip_812427C(SUBCHIP_EVENT_HIGH, SUBCHIP_EVENT_LOW);

    S2001c04 *subchip = eToolkit.S2001c04_Ptr;
    subchip->EncounterGateFlag = SUBCHIP_ENCOUNTER_GATE_VALUE;
    subchip->OptCurBattleDataPtr = subchip->LastLockableBattlePtr;
    menu->JumpOffset02 = SUBMENU_STATE_SUBCHIP_SCRIPT;

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = *(u16 *)&menu->TextParam; /* read as a halfword */
    return call_chatbox_runScript201C100_812474C_submenu_subchip_812427C(SUBCHIP_TEXT_SCRIPT, (uintptr_t)menu);
}

/* submenu_subchip_812427C: r5 = state -> r5 */
Next submenu_subchip_812427C(void) {
    u32 saved_r4 = R4; /* original pushes/pops r4 */
    R5 = submenu_subchip_setup(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81242AC ── */
/* submenu_subchip_81242AC: closes the subchip submenu. Sets event flag 0x1708, moves the submenu to its
 * next step, runs the chatbox script with the submenu's text parameter, then sets the map-enter fade. */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
void chatbox_run_text_script(u32 script_idx);

enum {
    SUBCHIP_STEP_CLOSE_TEXT = 0x14,  /* submenu step set while closing */
    SUBCHIP_CLOSE_TEXT_SCRIPT = 0xA, /* chatbox script run on close */
    CLOSE_MAP_FADE_TYPE = 0xC,
    CLOSE_MAP_FADE_PARAM2 = 0xFF
};

void submenu_subchip_close(SubMenu *submenu) {
    story_flag_set_from_immediate(EVENT_1708 >> 8, EVENT_1708 & 0xFF);
    submenu->JumpOffset02 = SUBCHIP_STEP_CLOSE_TEXT;

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = *(u16 *)&submenu->TextParam; /* the text parameter is read as a halfword here */
    chatbox_run_text_script(SUBCHIP_CLOSE_TEXT_SCRIPT);

    GameState *game_state = eToolkit.GameStatePtr;
    game_state->EnterMapFadeType = CLOSE_MAP_FADE_TYPE;
    game_state->EnterMapFadeParam2 = CLOSE_MAP_FADE_PARAM2;
}

/* The original pushes and pops r4, so the adapter saves r4 on entry and restores it before returning. */
Next submenu_subchip_81242AC(void) {
    u32 saved_r4 = R4;
    submenu_subchip_close(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81242D8 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
TakeItemResult take_item(u32 index, u32 amount);
void fill_key_item_table(void);
void update_score_tilemap(Rec_update_score_tilemap_scoreboard *scoreboard);

enum {
    CHATBOX_HOLD_FLAG = 0x80,  /* while set, the sub-chip is not consumed yet */
    SUBMENU_STEP_AFTER_USE = 4 /* submenu step entered once the sub-chip is used */
};

/* Sub-chip submenu update. Once the chatbox flag is clear, advance the submenu,
 * take one of the selected sub-chip, refresh the key item table and pull the
 * cursor back if the list shrank below it. The number pair is redrawn either way. */
void submenu_subchip_update(SubMenu *menu) {
    if (chatbox_mask_eFlags(CHATBOX_HOLD_FLAG) == 0) {
        menu->JumpOffset02 = SUBMENU_STEP_AFTER_USE;

        /* the selected item is read as a halfword */
        u32 selected_item = *(const u16 *)&menu->TextParam;
        take_item(selected_item, 1);
        fill_key_item_table();

        s32 last_index = menu->SubStateOffset - 1;
        if (last_index < menu->PetSlot) {
            menu->PetSlot = last_index;
        }
    }
    update_score_tilemap((Rec_update_score_tilemap_scoreboard *)menu);
}

/* submenu_subchip_81242D8: r5 = submenu state -> r5 (unchanged) */
Next submenu_subchip_81242D8(void) {
    u32 menu = R5;
    submenu_subchip_update(G(SubMenu, menu));
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124308 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
TakeItemResult take_item(u32 index, u32 amount);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

void fill_key_item_table(void);
/* generated wrapper: buildKeyItemFlagsTable_8124384 calls its typed function fill_key_item_table directly (C values, no guest registers) */
static inline void call_buildKeyItemFlagsTable_8124384_submenu_subchip_8124308(void) {
    fill_key_item_table();
}

enum {
    SUBCHIP_CHATBOX_FLAGS = 0x80,    /* chatbox event flags that hold the sub-chip use back */
    SUBCHIP_SCREEN_FADE = 0x0C,      /* fade id started after using the sub-chip */
    SUBCHIP_SCREEN_FADE_TIME = 0x0C, /* timer of that fade */
    SUBCHIP_FADE_SLOT_OFFSET = 0,    /* that fade runs in the first fade slot */
    SUBMENU_EXIT_USED_ITEM = 0x02,   /* exit flag: a sub-chip was used */
    SUBMENU_STATE_EXIT = 0x18        /* menu state of the exit phase */
};

/* What the caller finds besides the memory writes: the values left by the screen fade,
 * or the ones it came in with when nothing was done. */

/* Use up one sub-chip, update its count and the key item table, fade the screen
 * and move the submenu to its exit phase. Waits while the chatbox flags are set. */
SubchipExit submenu_subchip(Rec_submenu_subchip_state *state, u32 fadeParams, bool carry, bool overflow) {
    SubchipExit out = {fadeParams, carry, overflow};
    TakeItemResult taken;
    ScreenFadeResult fade;
    s32 count;

    if (chatbox_mask_eFlags(SUBCHIP_CHATBOX_FLAGS) != 0) {
        return out;
    }

    /* Take one of the item and refresh the key item flag table. */
    taken = take_item(state->unk_10, 1);
    call_buildKeyItemFlagsTable_8124384_submenu_subchip_8124308();

    /* The count after this use lowers the stored limit if it is below it. */
    count = state->unk_0C - 1;
    if (count < state->unk_14) {
        state->unk_14 = count;
    }

    fade = set_screen_fade(SUBCHIP_SCREEN_FADE, SUBCHIP_SCREEN_FADE_TIME, SUBCHIP_FADE_SLOT_OFFSET);
    state->unk_11 |= SUBMENU_EXIT_USED_ITEM;
    state->unk_02 = SUBMENU_STATE_EXIT;

    out.fadeParams = fade.fade_params;
    out.carry = fade.cmpLhs >= fade.cmpRhs;
    out.overflow = (((fade.cmpLhs ^ fade.cmpRhs) & (fade.cmpLhs ^ (fade.cmpLhs - fade.cmpRhs))) >> 31) != 0;
    return out;
}

Next submenu_subchip_8124308(void) {
    SubchipExit r = submenu_subchip(G(Rec_submenu_subchip_state, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R2 = r.fadeParams;
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124340 ── */
u32 screen_fade_active_flag(void);

enum { SUBMENU_SUBCHIP_NEXT_STEP = 8 };

/* Wait for the screen fade to finish, then move the SubChip submenu to its next step.
 * Returns the fade's active flag. */
u32 advance_subchip_submenu_after_fade_check(SubMenu *state) {
    u32 fade_active = screen_fade_active_flag();

    if (fade_active != 1) {
        state->JumpOffset01 = SUBMENU_SUBCHIP_NEXT_STEP;
    }

    return fade_active;
}

Next submenu_subchip_8124340(void) {
    u32 fade_active = advance_subchip_submenu_after_fade_check(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124350 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_subchip_oam_and_anim(SubMenu *obj);

void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_submenu_subchip_8124350(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_submenu_subchip_8124350(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void reset_entity_records(void);

u32 clear_pet_menu_data_flag(u32 clear_mask);
/* generated wrapper: ClearPETMenuDataFlag calls its typed function clear_pet_menu_data_flag directly (C values, no guest registers) */
static inline void call_ClearPETMenuDataFlag(u32 clear_mask) {
    clear_pet_menu_data_flag(clear_mask);
}

void exit_to_map(void);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map();
}

u32 pet_menuExitToMap(void);
/* generated wrapper: pet_menuExitToMap_811F708 calls its typed function pet_menuExitToMap directly (C values, no guest registers) */
static inline void call_pet_menuExitToMap_811F708(void) {
    pet_menuExitToMap();
}

/* Exit bit in the submenu state's exit flags: picks which exit path runs. */
#define SUBCHIP_EXIT_TO_NEXT_FLAG 0x02

/* Per-frame update of the submenu subchip. Ticks the OAM/animation table, the
 * entity update handlers and the e-struct sprites. Once no screen fade is
 * running, it resets the e-structs and leaves to the map, choosing the exit
 * from the state's exit flags. */
void submenu_subchip_frame(SubMenu *state) {
    tick_subchip_oam_and_anim(state);
    call_entity_runAllUpdateHandlers_80465BC_submenu_subchip_8124350();
    update_estruct_sprites();

    /* Wait for the screen fade to finish. */
    if (call_IsScreenFadeActive_submenu_subchip_8124350()) {
        return;
    }

    reset_entity_records();

    if (state->ExitFlags & SUBCHIP_EXIT_TO_NEXT_FLAG) {
        call_ClearPETMenuDataFlag(1);
        call_next_exitToMap_811F728();
    } else {
        call_pet_menuExitToMap_811F708();
    }
}

/* submenu_subchip_8124350(r5 = state); the registers the original preserves are put back */
Next submenu_subchip_8124350(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    submenu_subchip_frame(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── buildKeyItemFlagsTable_8124384 ── */
/* Register-form call helpers for game functions outside this file */

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_by_byte(u8 *addr, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(addr, num_bytes);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_check_key_item(u32 item_id) {
    return check_key_item_CheckKeyItem(item_id).item_count;
}

enum { KEY_ITEM_TABLE_BYTES = 16, FIRST_TRACKED_KEY_ITEM = 0x80, LAST_TRACKED_KEY_ITEM = 0x85 };

/* Record each tracked key item's ID and ownership flag as consecutive bytes. */
void fill_key_item_table(void) {
    u8 *table = unk_201C400;
    call_zero_fill_by_byte(table, KEY_ITEM_TABLE_BYTES);

    u32 offset = 0;
    for (u32 item = FIRST_TRACKED_KEY_ITEM; item <= LAST_TRACKED_KEY_ITEM; item++) {
        u32 owned = call_check_key_item(item);
        table[offset++] = item;
        table[offset++] = owned;
    }
}

Next buildKeyItemFlagsTable_8124384(void) {
    fill_key_item_table();
    RETURN_TO_CALLER();
}

/* ── subchip_initGfx_81243B0 ── */
/* ------------------------------------------------------------------
 * Subchip graphics initialisation.
 *
 * Builds a list of "init refs" at eDecompInitRefsBuffer from a static template
 * table: each template entry is { key, table index, word, word } and becomes
 * { key table lookup result, word, word } in the output list, which ends with
 * a 0 word. The ref lists are then decompressed and the subchip background
 * tiles are copied into the text layer.
 * ------------------------------------------------------------------ */

enum {
    TEMPLATE_KEY = 0,          /* word of an entry: key to look up */
    TEMPLATE_TABLE_INDEX = 1,  /* word of an entry: which key table to search */
    TEMPLATE_COPIED_WORDS = 2, /* first word of an entry that is copied unchanged */
    TEMPLATE_ENTRY_WORDS = 4,
    TEMPLATE_WORDS = 12, /* three entries */

    SUBCHIP_TILE_BLOCK = 1,
    SUBCHIP_MAP_WIDTH = 30, /* in tiles: one full screen */
    SUBCHIP_MAP_HEIGHT = 20
};

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

void subchip_initGfx_init(void) {
    u32 out = 0;
    for (u32 in = 0; in < TEMPLATE_WORDS; in += TEMPLATE_ENTRY_WORDS) {
        u32 key = off_8124450[in + TEMPLATE_KEY];
        u32 table_index = off_8124450[in + TEMPLATE_TABLE_INDEX];
        /* the lookup only hands its last four arguments back, and they are not used here */
        eDecompInitRefsBuffer[out++] = find_key_entry(key, table_index, 0, 0, 0, 0).value;
        /* the two trailing words of each entry are copied unchanged */
        for (u32 word = TEMPLATE_COPIED_WORDS; word < TEMPLATE_ENTRY_WORDS; word++) {
            eDecompInitRefsBuffer[out++] = off_8124450[in + word];
        }
    }
    eDecompInitRefsBuffer[out] = 0; /* terminate the ref list */

    /* the other two arguments only matter for values the loader hands back, unused here */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)byte_8124488);

    decompress_navi_graphic(off_8124410, eTextScript201C100, (u32 *)eDecompBuffer2013A00);

    copy_background_tile_block(0, 0, SUBCHIP_TILE_BLOCK, (u16 *)eTextScript201BA00, SUBCHIP_MAP_WIDTH,
                               SUBCHIP_MAP_HEIGHT);
}

/* subchip_initGfx_81243B0() -> r4 r5 r6 r7 (all preserved; the original
 * pushes r4-r7, works in them, and pops the saved values back) */
Next subchip_initGfx_81243B0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    subchip_initGfx_init();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_tickOamAndAdvanceAnimTable_81244EC ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(
    u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){result.index, result.byte};
}

enum {
    CURSOR_OAM_X_BITS = 0x40000,        /* horizontal position, in the upper half of the coordinates */
    CURSOR_OAM_TOP_Y = 0x30,            /* vertical position of the first menu row */
    CURSOR_OAM_ROW_HEIGHT = 0x10,       /* vertical distance between menu rows */
    CURSOR_OAM_PACKED = 0x10002,        /* packed sprite description for the queue routine */
    CURSOR_OAM_EXTRA_ATTR = 0x40000000, /* extra attribute bits for the queued entry */
};

/* submenu_subchip_tickOamAndAdvanceAnimTable_81244EC: 081244EC-0812453C THUMB
 *
 * Per-frame tick for the subchip menu. If its sub-state is nonzero, queue one
 * OAM entry beside the selected row. Then count down the animation frame timer.
 * When it reaches zero, read the next animation table entry and store its index
 * and duration back into the menu.
 *
 * Returns the menu's address, which stays the same. */
u32 tick_subchip_oam_and_anim(SubMenu *obj) {
    if (obj->SubStateOffset == 0) {
        return (uintptr_t)obj;
    }

    u32 unused_leftover;
    u32 next_frame = queue_oam_from_table_row(
        CURSOR_OAM_X_BITS | (obj->SelectedIndex * CURSOR_OAM_ROW_HEIGHT + CURSOR_OAM_TOP_Y), CURSOR_OAM_PACKED,
        obj->YesNoCursor, byte_8123F34, CURSOR_OAM_EXTRA_ATTR, &unused_leftover);

    /* Count down the frame timer. */
    if (--obj->RowIndex != 0) {
        return (uintptr_t)obj;
    }

    /* Timer expired: advance the animation table, starting from the queue result. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result advanced =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8(next_frame, dword_8123F3C);
    obj->YesNoCursor = advanced.index;
    obj->RowIndex = advanced.byte;
    return (uintptr_t)obj;
}

/* submenu_subchip_tickOamAndAdvanceAnimTable_81244EC: r5 = object -> r5 */
Next submenu_subchip_tickOamAndAdvanceAnimTable_81244EC(void) {
    /* The original saves r4 and restores it before returning. */
    u32 entry_r4 = R4;
    R5 = tick_subchip_oam_and_anim(G(SubMenu, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderNextChar_812453C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline u32 call_renderTextGfx_8045F8C_sub_812453C(u32 text_base, u32 entry_index, u32 work_buffer, u32 vram_dest,
                                                         u32 width, u32 lines, u32 glyph_tiles, u32 palette_offset) {
    return render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                             palette_offset)
        .glyph_count;
}

typedef struct {
    u32 submenu;
} call_sub_8124588_result;
void draw_submenu_subchip(SubMenu *object);
/* generated wrapper: submenu_subchip_drawTiles_8124588 calls its typed function draw_submenu_subchip directly (C values, no guest registers) */
static inline call_sub_8124588_result call_sub_8124588(SubMenu *submenu) {
    draw_submenu_subchip(submenu);
    return (call_sub_8124588_result){((u32)(uintptr_t)submenu)};
}

enum {
    DESCRIPTION_ID_BASE = 0x80,        /* subtracted from a list id to get its text script entry */
    DESCRIPTION_VRAM_DEST = 0x6007000, /* VRAM address the description is rendered to */
    DESCRIPTION_WIDTH = 0xB,
    DESCRIPTION_LINES = 3
};

/* Refresh the submenu's text box (chatbox_renderNextChar_812453C). Clears the rendered
 * glyph count; if the box is active, looks up the text entry of the selected list item,
 * remembers it and renders that entry. Either way it then redraws the subchip tiles.
 * Returns the submenu's address. */
u32 refresh_text_box(SubMenu *submenu) {
    submenu->PaletteStep = 0;
    if (submenu->SubStateOffset != 0) {
        u32 list_offset = submenu->SelectedIndex << 1;
        u32 entry_index = unk_201C400[list_offset] - DESCRIPTION_ID_BASE;
        submenu->FrameCounter = entry_index;

        u32 glyph_count = call_renderTextGfx_8045F8C_sub_812453C(A_eTextScript201C100, entry_index, A_unk_201AA00,
                                                                 DESCRIPTION_VRAM_DEST, DESCRIPTION_WIDTH,
                                                                 DESCRIPTION_LINES, A_textFontGlyphTiles_86A5D60, 0);
        submenu->PaletteStep = glyph_count;
    }

    return call_sub_8124588(submenu).submenu;
}

Next chatbox_renderNextChar_812453C(void) {
    /* Keep the caller's values across the text rendering, as the original's push/pop does. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = refresh_text_box(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_drawTiles_8124588 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_sub_8124588(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* The background area of the submenu that shows the subchips. */
enum {
    SUBCHIP_AREA_COLUMN = 15,
    SUBCHIP_AREA_ROW = 12,
    SUBCHIP_AREA_WIDTH = 11,
    SUBCHIP_AREA_HEIGHT = 6,
    SUBCHIP_AREA_BG_BLOCK = 2
};

/* Redraw the subchip area of the submenu. While the menu's PaletteStep is zero the
 * area is filled with tile 0; otherwise the subchip tile-id table is copied into it. */
void draw_submenu_subchip(SubMenu *object) {
    if (object->PaletteStep == 0) {
        call_call_sub_3005EBA_sub_8124588(SUBCHIP_AREA_COLUMN, SUBCHIP_AREA_ROW, SUBCHIP_AREA_BG_BLOCK, 0,
                                          SUBCHIP_AREA_WIDTH, SUBCHIP_AREA_HEIGHT);
    } else {
        call_CopyBackgroundTiles(SUBCHIP_AREA_COLUMN, SUBCHIP_AREA_ROW, SUBCHIP_AREA_BG_BLOCK, A_submenuSubchipTileIds,
                                 SUBCHIP_AREA_WIDTH, SUBCHIP_AREA_HEIGHT);
    }
}

/* submenu_subchip_drawTiles_8124588(r5 = submenu) -> r5 is returned unchanged. */
Next submenu_subchip_drawTiles_8124588(void) {
    draw_submenu_subchip(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── bg_CopyTileBlock2At2_6_8x12_81245BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2;
    bool c, v;
} call_CopyBackgroundTiles_result;
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles_bg_CopyTileBlock2At2_6_8x12_81245BC(
    u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    CopyTilesResult result = copy_background_tile_block(r0, r1, r2, r3, r4, r5);
    return (call_CopyBackgroundTiles_result){
        result.row, result.offset, ((u32)result.row >= (u32)result.end_row),
        (((((u32)result.row ^ (u32)result.end_row) & ((u32)result.row ^ ((u32)result.row - (u32)result.end_row))) >>
          31) != 0)};
}

/* Background rectangle to draw: 8x12 tiles at (j=2, i=6) in 32x32 tile block 2. */
enum { TILE_RECT_J = 2, TILE_RECT_I = 6, TILE_RECT_BLOCK = 2, TILE_RECT_J_SIZE = 8, TILE_RECT_I_SIZE = 12 };

/* The caller's values that the tile copy overwrites and that must survive it. */

/* Copy the tile IDs buffered at unk_201EC2C into that background rectangle.
 * CopyBackgroundTiles takes the size in r4/r5 and does not restore the caller's
 * values, so they are handed back for the adapter to restore. */
CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC copy_tile_block_8x12(
    CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC caller) {
    call_CopyBackgroundTiles_bg_CopyTileBlock2At2_6_8x12_81245BC(TILE_RECT_J, TILE_RECT_I, TILE_RECT_BLOCK, unk_201EC2C,
                                                                 TILE_RECT_J_SIZE, TILE_RECT_I_SIZE);
    return caller;
}

/* bg_CopyTileBlock2At2_6_8x12_81245BC() -> r5 (unchanged; r4 is preserved too) */
Next bg_CopyTileBlock2At2_6_8x12_81245BC(void) {
    CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC restored =
        copy_tile_block_8x12((CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC){R4, G(SubMenu, R5)});
    R4 = restored.r4;
    R5 = (u32)(uintptr_t)restored.r5;
    RETURN_TO_CALLER();
}

/* ── mapObj_interactDispatch_81245D4 ── */
void chatbox_run_text_script(u32 script_idx);
u32 chatbox_show_next_page(SubMenu *chatbox, u32 page_mode, u32 runner_arg_entry);
u32 run_beast_out_dialog(u32 arg, SubMenu *obj);
void show_npc_story_text(u8 text_index, SubMenu *npc);
void run_conditional_chatbox_script(u32 text_id, SubMenu *box);
void npc_conditional_chat(u32 value, u32 chatContext, Chatbox *task);

/* Chatbox request for NPC/object dialog, based on the current map group.
 * Map groups below 0x80 show the default text: the actor's state byte becomes 8
 * and script 6 runs. From 0x80 up, the actor's script id selects a dialog handler
 * from a jump table, and that handler is called. */

enum {
    FIRST_DIALOG_MAP_GROUP = 0x80,
    FIRST_DIALOG_HANDLER_TYPE = 0x80,
    DIALOG_STATE_DEFAULT = 8,
    DIALOG_SCRIPT_DEFAULT = 6,
    DIALOG_ENTRY_SIZE = 2,

    /* byte offsets into the dialog handler jump table */
    HANDLER_NEXT_PAGE = 0,
    HANDLER_NEXT_PAGE_ALT = 4,
    HANDLER_BEAST_OUT = 8,
    HANDLER_STORY_FLAG = 0xC,
    HANDLER_CONDITIONAL_SCRIPT = 0x10,
    HANDLER_CONDITIONAL_CHAT = 0x14
};

void run_map_group_dialog(u32 context, SubMenu *actor) {
    u8 map_group = eToolkit.GameStatePtr->MapGroup;

    if (map_group < FIRST_DIALOG_MAP_GROUP) {
        actor->JumpOffset02 = DIALOG_STATE_DEFAULT;
        chatbox_run_text_script(DIALOG_SCRIPT_DEFAULT);
        return;
    }

    /* The actor's script id indexes a byte table; the byte selects a jump-table entry. */
    u16 script_id = actor->SelectedIndex;
    u8 handler_type = unk_201C400[script_id * DIALOG_ENTRY_SIZE];
    u32 handler_offset = (handler_type - FIRST_DIALOG_HANDLER_TYPE) << 2;

    switch (handler_offset) {
    case HANDLER_NEXT_PAGE:
    case HANDLER_NEXT_PAGE_ALT:
        chatbox_show_next_page(actor, handler_type, context);
        break;
    case HANDLER_BEAST_OUT:
        run_beast_out_dialog(handler_type, actor);
        break;
    case HANDLER_STORY_FLAG:
        show_npc_story_text(handler_type, actor);
        break;
    case HANDLER_CONDITIONAL_SCRIPT:
        run_conditional_chatbox_script(handler_type, actor);
        break;
    case HANDLER_CONDITIONAL_CHAT:
        npc_conditional_chat(handler_type, context, (Chatbox *)actor);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* mapObj_interactDispatch_81245D4: r4 = context, r5 = actor, r10 = toolkit. */
Next mapObj_interactDispatch_81245D4(void) {
    run_map_group_dialog(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_textShowNextPage ── */
/* Chatbox state machine states written to byte 2 of the chatbox state. */
#define CHATBOX_STATE_WAIT_NEXT_PAGE 0x0C
#define CHATBOX_STATE_LAST_PAGE      0x08

/* Script indices handed to the chatbox text script runner. */
#define CHATBOX_SCRIPT_NEXT_PAGE   7
#define CHATBOX_SCRIPT_END_OF_TEXT 6

/* Special "page mode" byte meaning "use the fixed 0x32 value" instead of the page target. */
#define CHATBOX_PAGE_MODE_FIXED  0x80
#define CHATBOX_FIXED_PAGE_VALUE 0x32

void chatbox_run_text_script(u32 script_idx);

/* Advance the chatbox text to its next page.
 * chatbox          : chatbox state
 * page_mode        : byte stored in the chatbox's text parameter
 * runner_arg_entry : first script runner argument on the last-page path
 * If the current page differs from the page target, the chatbox enters the
 * "next page" state and runs script 7; otherwise it enters the "last page"
 * state and runs script 6.
 * Returns the chatbox's address, which the caller of the entry gets back. */
u32 chatbox_show_next_page(SubMenu *chatbox, u32 page_mode, u32 runner_arg_entry) {
    u32 chatbox_address = (uintptr_t)chatbox;
    u32 script_idx;
    u32 runner_arg = runner_arg_entry;

    chatbox->TextParam = page_mode;

    u16 current_page = chatbox->ScrollX;
    u16 page_target = chatbox->ScrollXPrev;

    if (current_page == page_target) {
        /* No more pages: finish the text. */
        chatbox->JumpOffset02 = CHATBOX_STATE_LAST_PAGE;
        script_idx = CHATBOX_SCRIPT_END_OF_TEXT;
    } else {
        chatbox->JumpOffset02 = CHATBOX_STATE_WAIT_NEXT_PAGE;
        chatbox->JumpOffset03 = 0;

        Chatbox *chatbox_data = eToolkit.ChatboxPtr;
        u8 mode = chatbox->TextParam;

        /* Fixed mode stores a constant; otherwise remember the page target. */
        u16 page_value = (mode == CHATBOX_PAGE_MODE_FIXED) ? CHATBOX_FIXED_PAGE_VALUE : page_target;
        chatbox->HealAmountLeft = page_value;
        chatbox_data->TextParam1 = mode;

        runner_arg = (uintptr_t)chatbox_data;
        script_idx = CHATBOX_SCRIPT_NEXT_PAGE;
    }

    chatbox_run_text_script(script_idx);
    return chatbox_address;
}

/* chatbox_textShowNextPage(r0 = page mode, r4, r5 = chatbox) -> r5 = chatbox
 * r2 is left behind by the script runner; r4 is restored as the original's
 * push/pop does. */
Next chatbox_textShowNextPage(void) {
    u32 saved_r4 = R4;
    R5 = chatbox_show_next_page(G(SubMenu, R5), R0, R4);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_runBeastOutDialog ── */
/* Runs one chatbox text script (script index in the first argument) in the chatbox. */
void chatbox_run_text_script(u32 script_idx);

/* Script IDs and object state values used by the dialog. */
#define BEAST_OUT_SCRIPT_FIRST    0x07
#define BEAST_OUT_SCRIPT_CONTINUE 0x0B
#define BEAST_OUT_STATE_FIRST     0x0C
#define BEAST_OUT_SUBSTATE_FIRST  0x08
#define BEAST_OUT_STATE_CONTINUE  0x08

/* Starts the beast-out dialog for `obj`, storing `arg` as its dialog argument.
 * Returns the object, as the chatbox script call leaves it. */
u32 run_beast_out_dialog(u32 arg, SubMenu *obj) {
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 script;

    obj->TextParam = arg;

    if (s2001c04->SneakRunStepsLeft == 0) {
        /* First time: set up the full dialog state and play the first script. */
        obj->JumpOffset02 = BEAST_OUT_STATE_FIRST;
        obj->JumpOffset03 = BEAST_OUT_SUBSTATE_FIRST;
        script = BEAST_OUT_SCRIPT_FIRST;
    } else {
        /* Already in progress: only update the state and play the continuation script. */
        obj->JumpOffset02 = BEAST_OUT_STATE_CONTINUE;
        script = BEAST_OUT_SCRIPT_CONTINUE;
    }

    chatbox->TextParam1 = (u8)arg;
    chatbox_run_text_script(script);
    return (uintptr_t)obj;
}

/* npc_runBeastOutDialog(R0 = arg, R5 = object) -> R5 as the chatbox script call leaves it. */
Next npc_runBeastOutDialog(void) {
    /* The original preserves the caller's R4 and pops LR on return, so restore both. */
    u32 saved_r4 = R4;
    u32 saved_lr = LR;

    R5 = run_beast_out_dialog(R0, G(SubMenu, R5));

    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── npc_showTextByStoryFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_npc_showTextByStoryFlag(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void chatbox_run_text_script(u32 script_idx);

enum {
    /* menu jump offsets stored in the NPC object, depending on the story flag */
    FLAG_CLEAR_JUMP_OFFSET = 0x0C,
    FLAG_SET_JUMP_OFFSET = 0x08,
    /* NPC text scripts of the eTextScript201C100 archive */
    FLAG_CLEAR_TEXT_SCRIPT = 0x07,
    FLAG_SET_TEXT_SCRIPT = 0x0B,
};

/* npc_showTextByStoryFlag (0812469C): show one of two NPC text scripts,
 * chosen by whether the story flag EVENT_1709 is set. The text index is
 * stored in the NPC object, and the chosen script is started through the
 * toolkit's chatbox. */
void show_npc_story_text(u8 text_index, SubMenu *npc) {
    npc->TextParam = text_index;

    /* TestEventFlagFromImmediate: Z clear when the flag is set; the flag is passed as two bytes */
    bool story_flag_set = !call_TestEventFlagFromImmediate_npc_showTextByStoryFlag(EVENT_1709 >> 8, EVENT_1709 & 0xFF);

    u32 script_id;
    if (!story_flag_set) {
        npc->JumpOffset02 = FLAG_CLEAR_JUMP_OFFSET;
        npc->JumpOffset03 = FLAG_CLEAR_JUMP_OFFSET;
        script_id = FLAG_CLEAR_TEXT_SCRIPT;
    } else {
        npc->JumpOffset02 = FLAG_SET_JUMP_OFFSET;
        script_id = FLAG_SET_TEXT_SCRIPT;
    }

    /* Pass the text index to the chatbox, then start the script */
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = npc->TextParam;
    chatbox_run_text_script(script_id);
}

/* npc_showTextByStoryFlag: r0 = text index, r5 = NPC object.
 * The original pushes and pops r4, so keep its value across the call. */
Next npc_showTextByStoryFlag(void) {
    u32 saved_r4 = R4;
    show_npc_story_text((u8)R0, G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── t4_runConditionalChatboxScript ── */
void chatbox_run_text_script(u32 script_idx);

enum {
    /* Scripts in the eTextScript201C100 archive, named for the branch that runs them. */
    CHATBOX_SCRIPT_PRIMARY = 0x7,
    CHATBOX_SCRIPT_QUEUED = 0xB,
    CHATBOX_SCRIPT_FALLBACK = 0xD,

    /* Values for the submenu's jump offset bytes. */
    PRIMARY_JUMP_OFFSET_02 = 0xC,
    PRIMARY_JUMP_OFFSET_03 = 0x10,
    DONE_JUMP_OFFSET_02 = 0x8
};

/* Show a text id in a dialogue box, choosing the chatbox script from the
 * control block state. The box's state bytes are updated as the original does. */
void run_conditional_chatbox_script(u32 text_id, SubMenu *box) {
    S2001c04 *ctrl;

    box->TextParam = text_id;
    ctrl = eToolkit.S2001c04_Ptr;

    if (ctrl->EncounterGateFlag != 0) {
        /* Busy: queue the text on the chatbox and mark the box done. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = box->TextParam;
        chatbox_run_text_script(CHATBOX_SCRIPT_QUEUED);
        box->JumpOffset02 = DONE_JUMP_OFFSET_02;
    } else if (ctrl->LastLockableBattlePtr != 0) {
        /* Pending: set up the box for the primary script and run it.
         * The box is not marked done here. */
        Chatbox *chatbox;
        box->JumpOffset02 = PRIMARY_JUMP_OFFSET_02;
        box->JumpOffset03 = PRIMARY_JUMP_OFFSET_03;
        chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = box->TextParam;
        chatbox_run_text_script(CHATBOX_SCRIPT_PRIMARY);
    } else {
        /* Nothing pending: run the fallback script, with the control block
         * as the chatbox argument, then mark the box done. */
        chatbox_run_text_script(CHATBOX_SCRIPT_FALLBACK);
        box->JumpOffset02 = DONE_JUMP_OFFSET_02;
    }
}

Next t4_runConditionalChatboxScript(void) {
    /* The script runner clobbers r4; the original pushes and pops it. */
    u32 saved_r4 = R4;
    run_conditional_chatbox_script(R0, G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_conditionalChat ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_mystery_data_id(void);
/* generated wrapper: getMysteryDataId calls its typed function get_mystery_data_id directly (C values, no guest registers) */
static inline u32 call_getMysteryDataId(void) {
    return get_mystery_data_id();
}

void chatbox_run_text_script(u32 script_idx);

#define CHAT_SCRIPT_ID_MYSTERY 7
#define CHAT_SCRIPT_ID_DEFAULT 0x0C

enum { NPC_CHAT_STATE_DEFAULT = 8, NPC_CHAT_STATE_MYSTERY = 0x0C, NPC_CHAT_SUBSTATE_MYSTERY = 0x14 };

/* Save the chat value and select a script based on the current mystery data. */
void npc_conditional_chat(u32 value, u32 chatContext, Chatbox *task) {
    u32 scriptId;

    task->OpenState_10 = value;

    if (call_getMysteryDataId() != 0) {
        task->CurrLine = NPC_CHAT_STATE_MYSTERY;
        task->SubState = NPC_CHAT_SUBSTATE_MYSTERY;

        /* Supply the saved chat value as the mystery-data script's text parameter. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = task->OpenState_10;

        /* The mystery-data script runs with the chatbox as its context. */
        chatContext = (uintptr_t)chatbox;
        scriptId = CHAT_SCRIPT_ID_MYSTERY;
    } else {
        task->CurrLine = NPC_CHAT_STATE_DEFAULT;
        scriptId = CHAT_SCRIPT_ID_DEFAULT;
    }

    chatbox_run_text_script(scriptId);
}

/* Preserve the caller's saved registers around the script call. */
Next npc_conditionalChat(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    npc_conditional_chat(R0, R4, G(Chatbox, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript201C100_812474C ── */
u32 run_script_from_top(u32 archive, u32 script_index);

/* Start text script script_idx of the eTextScript201C100 archive on the chatbox, from the top. */
void chatbox_run_text_script(u32 script_idx) {
    run_script_from_top(A_eTextScript201C100, script_idx);
}

/* chatbox_runScript201C100_812474C: 0812474C-0812475C THUMB, bn6f asm33.s:3046
 * inputs:  r0 r4 r5 r10 lr
 * outputs: nz c v r0 r1 r2 r3 r5 r6 lr
 * clobbers: r4
 * preserved: r6 r7 */
Next chatbox_runScript201C100_812474C(void) {
    chatbox_run_text_script(R0);
    RETURN_TO_CALLER();
}

/* ── background_updateSceneStrips_812475C ── */
/* ---------------------------------------------------------------------------
 * Background strip refresh for the current scene (background_updateSceneStrips_812475C).
 *
 * Three 8x2-tile strips in tile block 2, all starting at the same column, are
 * either filled from a tile-id table or cleared, depending on the scene state:
 *   - the lower strip follows the Sneak Run steps left,
 *   - the middle strip follows event flag 0x1709,
 *   - the upper strip follows the encounter gate flag.
 * --------------------------------------------------------------------------- */

/* Event flag tested for the middle strip. */
#define EVENT_1709 0x1709

enum {
    STRIP_COLUMN = 0x15,
    SNEAK_RUN_STRIP_ROW = 8,
    EVENT_STRIP_ROW = 5,
    ENCOUNTER_GATE_STRIP_ROW = 2,
    STRIP_TILE_BLOCK_background_updateSceneStrips_812475C = 2,
    STRIP_WIDTH = 8,
    STRIP_HEIGHT = 2
};

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_background_tiles_sub_812475C(u32 j, u32 i, u32 tile_block_32x32, const u16 *tile_ids,
                                                          u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, tile_block_32x32, (u16 *)tile_ids, j_size, i_size);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_clear_background_tiles(u32 j, u32 i, u32 tile_block_32x32, u32 tile_ids, u32 j_size,
                                               u32 i_size) {
    fill_background_rect(j, i, tile_block_32x32, tile_ids, j_size, i_size);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline u32 call_test_event_flag_from_immediate(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

/* Redraw the three background strips for the current scene. */
void update_background_strips(void) {
    S2001c04 *state = eToolkit.S2001c04_Ptr;

    /* Sneak Run strip: real tiles while steps are left, cleared otherwise. */
    if (state->SneakRunStepsLeft != 0) {
        call_copy_background_tiles_sub_812475C(STRIP_COLUMN, SNEAK_RUN_STRIP_ROW,
                                               STRIP_TILE_BLOCK_background_updateSceneStrips_812475C, unk_201EC8C,
                                               STRIP_WIDTH, STRIP_HEIGHT);
    } else {
        call_clear_background_tiles(STRIP_COLUMN, SNEAK_RUN_STRIP_ROW,
                                    STRIP_TILE_BLOCK_background_updateSceneStrips_812475C, 0, STRIP_WIDTH,
                                    STRIP_HEIGHT);
    }

    /* Event strip: real tiles while event flag 0x1709 is set. */
    if (call_test_event_flag_from_immediate(EVENT_1709)) {
        call_copy_background_tiles_sub_812475C(STRIP_COLUMN, EVENT_STRIP_ROW,
                                               STRIP_TILE_BLOCK_background_updateSceneStrips_812475C,
                                               middleStripTilemap, STRIP_WIDTH, STRIP_HEIGHT);
    } else {
        call_clear_background_tiles(STRIP_COLUMN, EVENT_STRIP_ROW,
                                    STRIP_TILE_BLOCK_background_updateSceneStrips_812475C, 0, STRIP_WIDTH,
                                    STRIP_HEIGHT);
    }

    /* Encounter gate strip: real tiles when the gate flag is set, cleared otherwise. */
    if (state->EncounterGateFlag != 0) {
        call_copy_background_tiles_sub_812475C(STRIP_COLUMN, ENCOUNTER_GATE_STRIP_ROW,
                                               STRIP_TILE_BLOCK_background_updateSceneStrips_812475C, unk_201ECCC,
                                               STRIP_WIDTH, STRIP_HEIGHT);
    } else {
        call_clear_background_tiles(STRIP_COLUMN, ENCOUNTER_GATE_STRIP_ROW,
                                    STRIP_TILE_BLOCK_background_updateSceneStrips_812475C, 0, STRIP_WIDTH,
                                    STRIP_HEIGHT);
    }
}

/* background_updateSceneStrips_812475C(r4, r5, r6, r7, r10) -> r4, r5, r6, r7
 * r4-r7 are saved and restored around the calls, exactly like the original's
 * push/pop; r0-r3 and the flags are left as the last callee left them. */
Next background_updateSceneStrips_812475C(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    update_background_strips();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_drawDescriptionLines_81247EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_sub_81247EC(u32 text_base, u32 entry_index, u32 work_buffer,
                                                          u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                          u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum { DESCRIPTION_ROW_COUNT = 6, DESCRIPTION_ROW_WIDTH_TILES = 8, DESCRIPTION_ROW_LINES = 1 };

/* Draw the six description text rows. Each row renders its own entry of the
 * text script into its work buffer and VRAM destination, taken from the
 * per-row tables. */
void draw_text_rows(void) {
    for (u32 row = 0; row < DESCRIPTION_ROW_COUNT; row++) {
        u32 text_id = byte_8124864[row];
        u32 work_buffer = off_812482C[row];
        u32 vram_dest = byte_8124848[row];
        call_renderTextGfx_8045F8C_sub_81247EC(A_TextScript873D9FC, text_id, work_buffer, vram_dest,
                                               DESCRIPTION_ROW_WIDTH_TILES, DESCRIPTION_ROW_LINES, A_dword_86B7AE0, 0);
    }
}

/* submenu_subchip_drawDescriptionLines_81247EC: draws the six text rows. The original pushes r4-r7 on entry and
 * pops them on exit, so they end with their entry values. Every call to the
 * renderTextGfx wrapper overwrites r4-r7 as its arguments, so they are saved
 * here and restored after the draw. r8-r12 keep the callee's results. */
Next submenu_subchip_drawDescriptionLines_81247EC(void) {
    /* register form: r4-r7 are argument registers of renderTextGfx_8045F8C, so the
     * wrapper overwrites them; the original saves and restores them, which is
     * reproduced by saving the entry values here and writing them back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_text_rows();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_drawNumberPair_8124870 ── */
enum {
    NUMBER_ATTRS_QUARTER_OR_LESS = 0x3081E0, /* tile attributes when the first number is low */
    NUMBER_ATTRS_NORMAL = 0x3071E0,
    NUMBER_PAIR_BG_J = 2, /* where the pair is placed on the background */
    NUMBER_PAIR_BG_I = 3
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_bcd_tilemap(u16 *tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j, u32 bg_i);
/* generated wrapper: scoreboard_buildScoreBcdTilemap_8120900 calls its typed function build_bcd_tilemap directly (C values, no guest registers) */
static inline void call_scoreboard_buildScoreBcdTilemap_8120900_sub_8124870(u32 tile_map, u32 val1, u32 val2,
                                                                            u32 base_id, u32 bg_j, u32 bg_i) {
    build_bcd_tilemap(G(u16, tile_map), val1, val2, base_id, bg_j, bg_i);
}

/* Draw the sub-chip menu's number pair. */
void update_score_tilemap(Rec_update_score_tilemap_scoreboard *scoreboard) {
    u16 score = scoreboard->unk_18;
    u16 maxScore = scoreboard->unk_1A;

    /* Switch palettes when the first number falls to a quarter of the second or less. */
    u32 tileAttrs = score <= (maxScore >> 2) ? NUMBER_ATTRS_QUARTER_OR_LESS : NUMBER_ATTRS_NORMAL;

    call_scoreboard_buildScoreBcdTilemap_8120900_sub_8124870(A_unk_201C4B0, score, maxScore, tileAttrs,
                                                             NUMBER_PAIR_BG_J, NUMBER_PAIR_BG_I);
}

Next submenu_subchip_drawNumberPair_8124870(void) {
    /* register form: the generated wrapper overwrites the caller's saved R4 and R6. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    update_score_tilemap(G(Rec_update_score_tilemap_scoreboard, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}
