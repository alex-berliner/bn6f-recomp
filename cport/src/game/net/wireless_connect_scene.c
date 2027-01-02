/*
 * net/wireless_connect_scene.c
 * The scene that searches for and connects to another player over the wireless adapter.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── game_resetStateAndSetMode_8039570 ── */
void zero_fill_by_word(u32 dest, u32 size);

enum {
    STATE_BLOCK_SIZE_game_resetStateAndSetMode_8039570 = 0x1B0, /* bytes cleared at eS200A290 */
    MAIN_JUMPTABLE_AFTER_RESET = 0x18,                          /* main jumptable entry selected by the reset */
    INITIAL_WORD_200A2B4 = 8,
    INITIAL_WORD_200A2B6 = 0xB
};

/* Start of the state block at eS200A290, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u8 ResetParam;
    u8 pad_15[2];
    u8 FromAltEntry;
} ResetStateBlock;

/* Clear the game state block, select the main jumptable entry that follows a reset,
 * store the two parameters in the state block, and initialise its two 16-bit mode fields. */
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry) {
    zero_fill_by_word(A_eS200A290, STATE_BLOCK_SIZE_game_resetStateAndSetMode_8039570);

    u8 *jumptable_index = eToolkit.MainJumptableIndexPtr;
    *jumptable_index = MAIN_JUMPTABLE_AFTER_RESET;

    ResetStateBlock *state = (ResetStateBlock *)&eS200A290;
    state->ResetParam = reset_param;
    state->FromAltEntry = from_alt_entry;
    word_200A2B4 = INITIAL_WORD_200A2B4;
    word_200A2B6 = INITIAL_WORD_200A2B6;

    /* callers of the alternate entry get the last mode value and the jumptable index address */
    ResetStateResult result = {INITIAL_WORD_200A2B6, (uintptr_t)jumptable_index};
    return result;
}

/* game_resetStateAndSetMode_8039570: normal call, reset param 0, not the alt entry. */
Next game_resetStateAndSetMode_8039570(void) {
    reset_state_and_set_mode(0, 0);
    RETURN_TO_CALLER();
}

/* The original pushes {r4-r7,lr} at this label and its own final pop returns to the entry lr, so the
 * return goes through RETURN_TO_CALLER and the caller's frame is left alone. */
Next loc_8039578(void) {
    ResetStateResult result = reset_state_and_set_mode((u8)R0, 1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── cb_80395A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2;
    bool z, n;
} call_IsCurSubsystemInUse_result;
/* register form: generated wrapper: IsCurSubsystemInUse has no typed C interface yet */
static inline call_IsCurSubsystemInUse_result call_IsCurSubsystemInUse(void) {
    GUEST_CALL(IsCurSubsystemInUse);
    return (call_IsCurSubsystemInUse_result){R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline void call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
}

/* Calls a guest state handler through its code address (the original's mov lr, pc; bx r0).
 * register form: the handler is reached only by its code address and reads the dispatcher's
 * register state (r1 = state index, r5 = eS200A290). The original's push/pop restores r4-r7
 * afterwards, so they are saved on entry and written back after the call. */
static void call_state_handler_cb_80395A4(u32 handler_addr, u32 state_index) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = state_index;
    R5 = A_eS200A290;
    GUEST_CALL_ADDR(handler_addr);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Runs the current battle subsystem state's handler, then, if the subsystem is idle,
 * starts the custom chip cursor (0xDA, mode 2). */
static void run_subsystem_callback(void) {
    u32 state_index = LD8(A_eS200A290 + oS200A290_StateOffset);
    u32 handler_addr = off_80395C8[state_index / sizeof(*off_80395C8)];

    call_state_handler_cb_80395A4(handler_addr, state_index);

    /* IsCurSubsystemInUse: Z clear while a subsystem is busy (the original's bne skips the cursor then). */
    if (call_IsCurSubsystemInUse().z) {
        call_battleObject_setupCustomChipCursorState_803C59C(0xDA, 2);
    }
}

/* cb_80395A4: 080395A4-080395E4 THUMB, bn6f asm03_1_1.s:1421 */
Next cb_80395A4(void) {
    run_subsystem_callback();
    RETURN_TO_CALLER();
}

/* ── init_textScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_textScene(void) {
    hide_chatbox_visible();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_textScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_init_textScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_init_textScene(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_textScene(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_init_textScene(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void load_initial_graphics(void);
/* generated wrapper: copyData_803B216 calls its typed function load_initial_graphics directly (C values, no guest registers) */
static inline void call_copyData_803B216_init_textScene(void) {
    load_initial_graphics();
}

ListRefreshResult load_two_lists(ListRecord *address);
/* generated wrapper: list_loadTwoListsAndCounts_803BA28 calls its typed function load_two_lists directly (C values, no guest registers) */
static inline u32 call_sub_803BA28_init_textScene(ListRecord *address) {
    return load_two_lists(address).bytes_left;
}

u32 read_status_byte(void);
typedef struct {
    bool z;
    bool n;
} call_submenu_readResultFlagByte_803C3E0_result_init_textScene;
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline call_submenu_readResultFlagByte_803C3E0_result_init_textScene
call_submenu_readResultFlagByte_803C3E0_init_textScene(void) {
    u32 result = read_status_byte();
    return (call_submenu_readResultFlagByte_803C3E0_result_init_textScene){result == 0, (s32)result < 0};
}

u32 load_and_check_save_info(u32 kept_second, u32 kept_third, u32 caller_return);
void build_text_records(void);
SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg);

enum {
    TEXT_SCENE_LCD_CONTROL = 0x40,     /* LCD control value for the text scene */
    TEXT_SCENE_OVERLAY_PALETTE = 0x11, /* overlay palette table entry */
    TEXT_SCENE_BG_MUSIC = 0x22,        /* background music track */
    SCENE_MODE_RESULT_SET = 8,         /* mode byte when the menu result byte is nonzero */
    SCENE_MODE_RESULT_CLEAR = 0x10     /* mode byte when the menu result byte is zero */
};

/* init_textScene: 080395E4-08039630 THUMB, bn6f asm03_1_1.s:1463. Brings up the text scene: checks
 * the save info, resets the display, loads the text records and lists, starts the music, then
 * writes the two-byte mode record at the start of the scene's list record. */
static void init_text_scene(ListRecord *record, u32 record_address, u32 return_address) {
    /* The save check only sets its second kept value aside, so zero serves. */
    load_and_check_save_info(record_address, 0, return_address);
    call_chatbox_8040818_init_textScene();

    call_SetRenderInfoLCDControl_init_textScene(TEXT_SCENE_LCD_CONTROL);
    call_renderInfo_8001788_init_textScene();
    call_renderInfo_80017A0_init_textScene();

    call_toolkit_applyOverlayPalette_80015FC_init_textScene(TEXT_SCENE_OVERLAY_PALETTE);
    call_resetAllGraphicsState_8005F40_init_textScene();
    call_copyData_803B216_init_textScene();

    build_text_records();
    u32 bytes_left = call_sub_803BA28_init_textScene(record);

    set_bg_music(TEXT_SCENE_BG_MUSIC, bytes_left);

    /* The menu result byte selects the scene's mode. */
    u32 mode = SCENE_MODE_RESULT_SET;
    if (call_submenu_readResultFlagByte_803C3E0_init_textScene().z) {
        mode = SCENE_MODE_RESULT_CLEAR;
    }

    Rec_init_text_scene_storeBase *mode_record = (Rec_init_text_scene_storeBase *)record;
    mode_record->unk_00 = mode;
    mode_record->unk_01 = 0;
}

/* init_textScene(void): brings up the text scene for the list record in r5. */
Next init_textScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_text_scene(G(ListRecord, R5), R5, LR);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── init_videoSystemsReset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_init_videoSystemsReset(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_init_videoSystemsReset(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_videoSystemsReset(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_init_videoSystemsReset(void) {
    copy_init_data_blocks();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_videoSystemsReset(void) {
    hide_chatbox_visible();
}

void startScreen_clear_and_reset_index(void);
/* generated wrapper: startScreen_init_802F530 calls its typed function startScreen_clear_and_reset_index directly (C values, no guest registers) */
static inline void call_startScreen_init_802F530_init_videoSystemsReset(void) {
    startScreen_clear_and_reset_index();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_videoSystemsReset(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

enum {
    LCD_CONTROL_OBJ_1D_MAPPING = 0x40 /* DISPCNT value: 1D sprite tile mapping, all layers off */
};

/* Reset the video systems: clear VRAM and the GFX buffer, copy the default
 * memory tables, set up the chatbox and start screen, then blank the display
 * through the LCD control value. Does nothing while a screen fade is running. */
void reset_video_systems(void) {
    if (call_IsScreenFadeActive_init_videoSystemsReset()) { /* a fade is still running: skip the reset */
        return;
    }
    call_zeroFillVRAM_init_videoSystemsReset();
    call_ZeroFillGFX30025c0_init_videoSystemsReset();
    call_copyMemory_8001850_init_videoSystemsReset();
    call_chatbox_8040818_init_videoSystemsReset();
    call_startScreen_init_802F530_init_videoSystemsReset();
    call_SetRenderInfoLCDControl_init_videoSystemsReset(LCD_CONTROL_OBJ_1D_MAPPING);
}

/* init_videoSystemsReset: nothing to read in or pass back. */
Next init_videoSystemsReset(void) {
    reset_video_systems();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchModeAndRunUpdates ── */
void reset_gfx_and_branch_state(Rec_reset_gfx_and_branch_state_state *state, u32 script_context);
RenderInfoAdvance advance_script_after_fade(u32 dispatch_context, NetworkScriptState *state);
CmpOperands_sub_8039734 menu_fade_step(u32 r2, u32 r4, ChoiceMenuRecord *r5);
void submenu_fade_wait_step(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenuState);
void battle_submenu_waitFadeThenDraw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu);
void submenu_update_fade_and_draw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu);
void battle_submenuWaitFadeSetMode4(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu_state);
void run_object_state_handler_dispatchByStateByte2_8039846(Rec_run_object_state_handler_object_5 *object);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);

/* Battle modes: the mode byte of the battle state is a byte offset into the
 * handler table (bn6f off_8039674). */
enum {
    MODE_RESET_GFX = 0x0,
    MODE_ADVANCE_SCRIPT = 0x4,
    MODE_CHOICE_INPUT = 0x8,
    MODE_WAIT_FADE_SET_MODE_0C = 0xC,
    MODE_WAIT_FADE_SET_MODE_10 = 0x10,
    MODE_UPDATE_FADE_AND_DRAW = 0x14,
    MODE_WAIT_FADE_SET_MODE_4 = 0x18,
    MODE_DISPATCH_BY_STATE_BYTE = 0x1C
};

/* Run the current battle mode's handler, then the per-frame entity and
 * E-structure sprite updates. The handlers each view the same state record
 * through their own layout. */
void run_battle_mode_and_updates(Rec_run_battle_mode_and_updates_battle_state *battle_state,
                                 Rec_reset_gfx_and_branch_state_state *reset_state, NetworkScriptState *script_state,
                                 Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu_state,
                                 Rec_run_object_state_handler_object_5 *object_state, u32 menu_step_value,
                                 u32 script_context, ChoiceMenuRecord *state_address) {
    switch (battle_state->unk_01) {
    case MODE_RESET_GFX:
        reset_gfx_and_branch_state(reset_state, script_context);
        break;
    case MODE_ADVANCE_SCRIPT:
        advance_script_after_fade(script_context, script_state);
        break;
    case MODE_CHOICE_INPUT:
        menu_fade_step(menu_step_value, script_context, state_address);
        break;
    case MODE_WAIT_FADE_SET_MODE_0C:
        submenu_fade_wait_step(submenu_state);
        break;
    case MODE_WAIT_FADE_SET_MODE_10:
        battle_submenu_waitFadeThenDraw(submenu_state);
        break;
    case MODE_UPDATE_FADE_AND_DRAW:
        submenu_update_fade_and_draw(submenu_state);
        break;
    case MODE_WAIT_FADE_SET_MODE_4:
        battle_submenuWaitFadeSetMode4(submenu_state);
        break;
    case MODE_DISPATCH_BY_STATE_BYTE:
        run_object_state_handler_dispatchByStateByte2_8039846(object_state);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    run_all_update_handlers();
    update_estruct_sprites();
}

/* battle_dispatchModeAndRunUpdates: 08039658-0803966C THUMB, bn6f asm03_1_1.s:1521 */
Next battle_dispatchModeAndRunUpdates(void) {
    /* The original saves r4-r7 with push/pop; the sprite pass also leaves
     * r8, r9 and r12 to its caller to keep. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    run_battle_mode_and_updates(G(Rec_run_battle_mode_and_updates_battle_state, R5),
                                G(Rec_reset_gfx_and_branch_state_state, R5), G(NetworkScriptState, R5),
                                G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5),
                                G(Rec_run_object_state_handler_object_5, R5), R2, R4, G(ChoiceMenuRecord, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── init_resetGfxAndBranchState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_init_resetGfxAndBranchState(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_resetGfxAndBranchState(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_resetGfxAndBranchState(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_init_resetGfxAndBranchState(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_init_resetGfxAndBranchState(void) {
    clear_render_mosaic_size();
}

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_init_resetGfxAndBranchState(void) {
    clear_work_buffers();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_resetGfxAndBranchState(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_init_resetGfxAndBranchState(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void load_initial_graphics(void);
/* generated wrapper: copyData_803B216 calls its typed function load_initial_graphics directly (C values, no guest registers) */
static inline void call_copyData_803B216(void) {
    load_initial_graphics();
}

void stub_return_to_caller(void);
/* generated wrapper: nullsub_803C2EC calls its typed function stub_return_to_caller directly (C values, no guest registers) */
static inline void call_sub_803C2EC(void) {
    stub_return_to_caller();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_init_resetGfxAndBranchState(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_resetGfxAndBranchState(void) {
    hide_chatbox_visible();
}

u32 load_emotion_table(u32 last_value);

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);
/* generated wrapper: chatbox_dispatchNetworkScript_803BB2C calls its typed function run_chatbox_script_for_state directly (C values, no guest registers) */
static inline void call_chatbox_dispatchNetworkScript_803BB2C_init_resetGfxAndBranchState(u32 scriptIdx, u32 r4) {
    run_chatbox_script_for_state(scriptIdx, r4);
}

enum {
    INIT_LCD_CONTROL = 0x1F40,    /* display control value for the fresh scene */
    INIT_OVERLAY_PALETTE = 0x11,  /* overlay palette entry applied at init */
    INIT_FADE_TYPE = 8,           /* screen fade type started at init */
    INIT_FADE_STEP = 0x10,        /* step value of that fade */
    INIT_MODE = 3,                /* mode byte set by every init */
    STEP_AFTER_LINK_SCRIPT = 4,   /* next step after the link script */
    STEP_AFTER_REMOTE_SCRIPT = 8, /* next step after the remote script */
    STEP_LOCAL = 0x1C             /* next step when no script is dispatched */
};

/* Reset graphics, screen and battle records, then choose the next battle step
 * from the link and remote flags (unk_14 and unk_17). */
void reset_gfx_and_branch_state(Rec_reset_gfx_and_branch_state_state *state, u32 script_context) {
    call_resetAllGraphicsState_8005F40_init_resetGfxAndBranchState();
    call_ZeroFillGFX30025c0_init_resetGfxAndBranchState();
    call_SetRenderInfoLCDControl_init_resetGfxAndBranchState(INIT_LCD_CONTROL);
    call_renderInfo_8001788_init_resetGfxAndBranchState();
    call_renderInfo_80017A0_init_resetGfxAndBranchState();
    call_cleareMemory_802FF2C_init_resetGfxAndBranchState();
    call_toolkit_applyOverlayPalette_80015FC_init_resetGfxAndBranchState(INIT_OVERLAY_PALETTE);
    call_SetScreenFade_init_resetGfxAndBranchState(INIT_FADE_TYPE, INIT_FADE_STEP);
    call_copyData_803B216();
    call_sub_803C2EC();
    call_battle_resetEStructRecords_8046664_init_resetGfxAndBranchState();
    call_chatbox_8040818_init_resetGfxAndBranchState();

    state->unk_05 = INIT_MODE;

    if (state->unk_14 != 0) {
        /* Network session: load the emotion table and dispatch the link script. */
        load_emotion_table(0);
        call_chatbox_dispatchNetworkScript_803BB2C_init_resetGfxAndBranchState(state->unk_14, script_context);
        state->unk_01 = STEP_AFTER_LINK_SCRIPT;
    } else if (state->unk_17 != 0) {
        /* Remote side ready: load the emotion table and dispatch the stored script. */
        load_emotion_table(0);
        call_chatbox_dispatchNetworkScript_803BB2C_init_resetGfxAndBranchState(state->unk_04, script_context);
        state->unk_01 = STEP_AFTER_REMOTE_SCRIPT;
    } else {
        /* Local-only path: no script. */
        state->unk_01 = STEP_LOCAL;
        state->unk_02 = 0;
    }
}

/* The original leaves C and V from its last callee (the chatbox call or the
 * dispatch call), so the adapter does not set flags. Result registers and
 * r4-r7 are left as the callees and the epilogue leave them. */
Next init_resetGfxAndBranchState(void) {
    reset_gfx_and_branch_state(G(Rec_reset_gfx_and_branch_state_state, R5), R4);
    RETURN_TO_CALLER();
}

/* ── network_advanceScriptAfterFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_network_advanceScriptAfterFade(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);

void draw_counter_pair(void);
/* generated wrapper: sprite_drawTwoBcdNumbers3Digit calls its typed function draw_counter_pair directly (C values, no guest registers) */
static inline void call_sprite_drawTwoBcdNumbers3Digit(void) {
    draw_counter_pair();
}

RenderInfoAdvance advance_field14_by_10(void);

/* Network screen state, layout as this function uses it. */

enum {
    NETWORK_SCRIPT_GATE_FLAG = 8,     /* chatbox event flag needed before the script runs */
    NETWORK_STATE_SCRIPT_STARTED = 8, /* state entered once the script is dispatched */
    FADE_ACTIVE = 1,                  /* screen fade slot still running */
};

/* Once the screen fade is over and the chatbox flag is set, start the network
 * chatbox script and move to the next state. Every update then draws the two
 * BCD counters and advances the render info field. */
RenderInfoAdvance advance_script_after_fade(u32 dispatch_context, NetworkScriptState *state) {
    if (screen_fade_active_flag() != FADE_ACTIVE) {
        if (!call_chatbox_mask_eFlags2009F38_network_advanceScriptAfterFade(NETWORK_SCRIPT_GATE_FLAG)) {
            state->unk_14 = 0;
            run_chatbox_script_for_state(0, dispatch_context);
            state->State = NETWORK_STATE_SCRIPT_STARTED;
        }
    }

    call_sprite_drawTwoBcdNumbers3Digit();
    return advance_field14_by_10();
}

/* network_advanceScriptAfterFade: the pop restores r4-r7 to their entry values, so the adapter writes those back. */
Next network_advanceScriptAfterFade(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    RenderInfoAdvance advance = advance_script_after_fade(entry_r4, G(NetworkScriptState, entry_r5));
    R4 = entry_r4, R5 = entry_r5;
    R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_handleChoiceInput_8039734 ── */
u32 screen_fade_active_flag(void);
u32 handle_menu_input_sub_803995C(SubMenu *menu, u32 sound_param);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);

enum {
    MENU_INPUT_BACK = 1,                                    /* B */
    MENU_INPUT_CONFIRM = 2,                                 /* A */
    MENU_INPUT_START_submenu_handleChoiceInput_8039734 = 3, /* Start */

    CHOICE_SECOND = 1,
    CHOICE_THIRD = 2,

    PHASE_CONFIRM_FIRST = 0x0C,
    PHASE_CONFIRM_SECOND = 0x10,
    PHASE_CONFIRM_THIRD = 0x14,
    PHASE_BACK = 0x18,

    MENU_FADE_OUT_TYPE = 0x0C,
    MENU_FADE_OUT_STEP = 0x10,
    MENU_FADE_SLOT_OFFSET = 0 /* the first fade slot */
};

/* Start the screen fade-out. */
static void start_menu_fade(void) {
    set_screen_fade(MENU_FADE_OUT_TYPE, MENU_FADE_OUT_STEP, MENU_FADE_SLOT_OFFSET);
}

/* A choice was confirmed: play the select sound, fade out and set the next phase.
 * The second and third choices play the select sound a second time. */
static void confirm_selection(ChoiceMenuRecord *menu, u32 sound_param) {
    play_sound_effect(SOUND_SELECT_67, sound_param);

    u8 choice = menu->Choice;
    if (choice == CHOICE_SECOND) {
        play_sound_effect(SOUND_SELECT_67, sound_param);
        start_menu_fade();
        menu->Phase = PHASE_CONFIRM_SECOND;
    } else if (choice == CHOICE_THIRD) {
        play_sound_effect(SOUND_SELECT_67, sound_param);
        start_menu_fade();
        menu->Phase = PHASE_CONFIRM_THIRD;
    } else {
        start_menu_fade();
        menu->Phase = PHASE_CONFIRM_FIRST;
    }
}

/* One step of the menu: while no screen fade runs, handle the buttons; then redraw,
 * and run the network chatbox script when the cursor moved.
 * Returns CMP operands for the flags: those of the equal compare when the cursor
 * did not move, else carry and overflow clear. */
CmpOperands_sub_8039734 menu_fade_step(u32 sound_param, u32 script_context, ChoiceMenuRecord *menu) {
    CmpOperands_sub_8039734 unchanged_flags = {0, 0};
    CmpOperands_sub_8039734 moved_flags = {0, 1};

    if (screen_fade_active_flag() != 1) {
        u32 input = handle_menu_input_sub_803995C((SubMenu *)menu, sound_param);

        if (input == MENU_INPUT_BACK) {
            play_sound_effect(SOUND_UNSELECT_68, sound_param);
            start_menu_fade();
            menu->Phase = PHASE_BACK;
        } else if (input == MENU_INPUT_CONFIRM || input == MENU_INPUT_START_submenu_handleChoiceInput_8039734) {
            confirm_selection(menu, sound_param);
        }
    }

    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)menu);

    u8 choice = menu->Choice;
    u8 previous_choice = menu->PreviousChoice;
    if (choice == previous_choice) {
        return unchanged_flags;
    }

    run_chatbox_script_for_state(choice, script_context);
    return moved_flags;
}

/* submenu_handleChoiceInput_8039734(r2, r4, r5) -> flags C and V */
Next submenu_handleChoiceInput_8039734(void) {
    u32 script_context = R4;
    u32 menu = R5;
    CmpOperands_sub_8039734 flags = menu_fade_step(R2, script_context, G(ChoiceMenuRecord, menu));
    R4 = script_context;
    R5 = menu;
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── submenu_drawNumbersAndCursor ── */
/* Submenu work memory, layout as this function uses it: the row the cursor is on. */
typedef struct {
    u8 pad_00[4];
    u8 SelectedRow;
} SubmenuCursorWork;

enum {
    CURSOR_X = 0x38,           /* horizontal position of the cursor */
    CURSOR_FIRST_ROW_Y = 0x1C, /* vertical position of the cursor on the top row */
    CURSOR_ROW_HEIGHT = 0x10   /* vertical distance between two rows */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_counter_pair(void);
/* generated wrapper: sprite_drawTwoBcdNumbers3Digit calls its typed function draw_counter_pair directly (C values, no guest registers) */
static inline void call_sprite_drawTwoBcdNumbers3Digit_submenu_drawNumbersAndCursor(void) {
    draw_counter_pair();
}

RenderInfoAdvance advance_field14_by_10(void);

u32 draw_animated_cursor_frame(u32 x_pos, u32 base_bits, u32 frame_step, u32 layer, u32 attr2_bits,
                               Rec_draw_animated_cursor_frame_cursor_addr *cursor);
/* generated wrapper: submenu_drawAnimatedCursorFrame_803BC02 calls its typed function draw_animated_cursor_frame directly (C values, no guest registers) */
static inline void call_submenu_drawAnimatedCursorFrame_803BC02(u32 x_pos, u32 base_bits, u32 frame_step, u32 layer,
                                                                u32 attr2_bits,
                                                                Rec_draw_animated_cursor_frame_cursor_addr *cursor) {
    draw_animated_cursor_frame(x_pos, base_bits, frame_step, layer, attr2_bits, cursor);
}

/* Draws the two BCD numbers, then the animated cursor for the currently selected row of the submenu. */
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu) {
    call_sprite_drawTwoBcdNumbers3Digit_submenu_drawNumbersAndCursor();

    advance_field14_by_10();

    const SubmenuCursorWork *work = (const SubmenuCursorWork *)submenu;
    u32 cursor_y = work->SelectedRow * CURSOR_ROW_HEIGHT + CURSOR_FIRST_ROW_Y;

    call_submenu_drawAnimatedCursorFrame_803BC02(CURSOR_X, cursor_y, 1, 0, 0, submenu);
}

/* submenu_drawNumbersAndCursor(r5 = submenu) */
Next submenu_drawNumbersAndCursor(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    draw_numbers_and_cursor(G(Rec_draw_animated_cursor_frame_cursor_addr, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_submenuWaitFadeSetMode0C_80397DC ── */
u32 screen_fade_active_flag(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C(void) {
    clear_work_buffers();
}

enum {
    SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode0C_80397DC =
        0x0C /* submenu mode entered once the screen fade is over */
};

/* Once the screen fade has finished, clear the shared work buffers and set the
 * submenu to its next mode with the following byte zeroed. The numbers and
 * cursor are drawn every frame, fading or not. */
void submenu_fade_wait_step(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenuState) {
    if (screen_fade_active_flag() != 1) { /* 1 means the fade is still running */
        call_cleareMemory_802FF2C();
        submenuState->unk_00 = SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode0C_80397DC;
        submenuState->unk_01 = 0;
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenuState);
}

/* battle_submenuWaitFadeSetMode0C_80397DC: r5 = submenu state pointer.
 * The final flags and r2/r3 come from the draw routine, which runs last. */
Next battle_submenuWaitFadeSetMode0C_80397DC(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    submenu_fade_wait_step(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_submenuWaitFadeSetMode10_80397F6 ── */
u32 screen_fade_active_flag(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

enum {
    SCREEN_FADE_RUNNING_battle_submenuWaitFadeSetMode10_80397F6 = 1,
    SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode10_80397F6 = 0x10
};

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_battle_submenuWaitFadeSetMode10_80397F6(void) {
    clear_work_buffers();
}

/* Clears the shared work buffers and puts the submenu in its start-up mode. */
static void battle_submenu_resetState(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu) {
    call_cleareMemory_802FF2C_battle_submenuWaitFadeSetMode10_80397F6();
    submenu->unk_08 = 0;
    submenu->unk_0A = 0;
    submenu->unk_00 = SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode10_80397F6;
    submenu->unk_01 = 0;
}

/* While the screen fade is running, do nothing but draw.
 * Once it has finished, reset the submenu state first, then draw. */
void battle_submenu_waitFadeThenDraw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING_battle_submenuWaitFadeSetMode10_80397F6) {
        battle_submenu_resetState(submenu);
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenu);
}

/* battle_submenuWaitFadeSetMode10_80397F6: r5 = submenu -> (flags and registers left by the draw call) */
Next battle_submenuWaitFadeSetMode10_80397F6(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    battle_submenu_waitFadeThenDraw(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_updateFadeAndDraw ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_submenu_updateFadeAndDraw(void) {
    clear_work_buffers();
}

u32 screen_fade_active_flag(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

/* submenu_updateFadeAndDraw: 08039816-08039830 THUMB, bn6f asm03_1_1.s:1756
 * Unless the screen fade flag reads 1, clear the work buffers and reset the
 * submenu's two state bytes (0x14 and 0). Then redraw the submenu numbers and
 * cursor. */
#define SUBMENU_STATE_RESET 0x14

void submenu_update_fade_and_draw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu) {
    if (screen_fade_active_flag() != 1) {
        call_cleareMemory_802FF2C_submenu_updateFadeAndDraw();
        submenu->unk_00 = SUBMENU_STATE_RESET;
        submenu->unk_01 = 0;
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenu);
}

/* submenu_updateFadeAndDraw: r5 = submenu state pointer. r4 and r5 are kept across the draw. */
Next submenu_updateFadeAndDraw(void) {
    u32 saved_r4 = R4;
    u32 saved_submenu = R5;
    submenu_update_fade_and_draw(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = saved_r4;
    R5 = saved_submenu;
    RETURN_TO_CALLER();
}

/* ── battle_submenuWaitFadeSetMode4_8039830 ── */
u32 screen_fade_active_flag(void);
void clear_work_buffers(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

/* Battle submenu, fade-wait step: once no screen fade is running, clear the
 * shared work buffers and set the submenu's mode byte to 4. The numbers and
 * cursor are drawn every time. */
enum { SCREEN_FADE_RUNNING = 1, SUBMENU_MODE_AFTER_FADE = 4 };

void battle_submenuWaitFadeSetMode4(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu_state) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING) {
        clear_work_buffers();
        submenu_state->unk_00 = SUBMENU_MODE_AFTER_FADE;
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenu_state);
}

/* battle_submenuWaitFadeSetMode4_8039830(r5 = submenu state ptr) */
Next battle_submenuWaitFadeSetMode4_8039830(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    battle_submenuWaitFadeSetMode4(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── dispatchByStateByte2_8039846 ── */
/* Object state handler dispatch: the object's state byte is a byte offset into
 * the three-entry handler table. */

void init_obj_bg2_display_mode(ObjBg2Object *obj, BattleObject *obj_address);
SelectFadeResult select_fade_to_state8(u32 eventSoundArg, SelectFadeObject *object);
void reset_battle_display(u32 scriptContext, DisplaySetupRecord *record);

enum {
    STATE_INIT_DISPLAY = 0,
    STATE_WAIT_SELECT_FADE = 4,
    STATE_RESET_DISPLAY = 8,
};

/* Values handed to the handlers when the dispatcher is called from C. */
#define DEFAULT_SELECT_SOUND_ARG 0
#define DEFAULT_SCRIPT_CONTEXT   0xFFFF0000

/* Run the handler for the object's current state. */
static void dispatch_object_state(Rec_run_object_state_handler_object_5 *object, u32 select_sound_arg,
                                  u32 script_context) {
    switch (object->unk_02) {
    case STATE_INIT_DISPLAY:
        init_obj_bg2_display_mode((ObjBg2Object *)object, (BattleObject *)object);
        break;
    case STATE_WAIT_SELECT_FADE:
        select_fade_to_state8(select_sound_arg, (SelectFadeObject *)object);
        break;
    case STATE_RESET_DISPLAY:
        reset_battle_display(script_context, (DisplaySetupRecord *)object);
        break;
    default: /* past the handler table: not a valid state */
        break;
    }
}

/* Look up the state handler for the object at 'object' and run it. */
void run_object_state_handler_dispatchByStateByte2_8039846(Rec_run_object_state_handler_object_5 *object) {
    dispatch_object_state(object, DEFAULT_SELECT_SOUND_ARG, DEFAULT_SCRIPT_CONTEXT);
}

/* dispatchByStateByte2_8039846(r5 = object) -> no results; r4-r7 are preserved */
Next dispatchByStateByte2_8039846(void) {
    u32 script_context = R4, object = R5, saved_r6 = R6, saved_r7 = R7, return_address = LR;
    dispatch_object_state(G(Rec_run_object_state_handler_object_5, object), R2, script_context);
    R4 = script_context;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── init_objBg2DisplayMode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_objBg2DisplayMode(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void store_object_field_28(BattleObject *object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_battleObject_setUseCounter_803BB7C_init_objBg2DisplayMode(u32 value, BattleObject *object) {
    store_object_field_28(object, value);
}

/* layout as this function uses it */
enum {
    LCD_CONTROL_OBJ_BG1_1D = 0x1240, /* OBJ and BG1 shown, 1D object tile mapping */
    OBJ_BG2_INITIAL_STATE = 4
};

/* Sets up the OBJ/BG display mode for an object: applies the LCD control value,
 * raises its flag, clears its use counter, points it at its data and sets its
 * initial state. */
void init_obj_bg2_display_mode(ObjBg2Object *obj, BattleObject *obj_address) {
    call_SetRenderInfoLCDControl_init_objBg2DisplayMode(LCD_CONTROL_OBJ_BG1_1D);
    obj->unk_17 = 1;
    call_battleObject_setUseCounter_803BB7C_init_objBg2DisplayMode(0, obj_address);
    obj->Data = A_byte_80393A4;
    obj->State = OBJ_BG2_INITIAL_STATE;
}

/* init_objBg2DisplayMode: 08039864-08039888 THUMB
 * inputs: r5 (the object), r10 (toolkit, implicit)
 * outputs: r4-r7 and lr are preserved; r0/r1 are clobbered */
Next init_objBg2DisplayMode(void) {
    init_obj_bg2_display_mode(G(ObjBg2Object, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_selectFadeToState8 ── */
bool step_event_script(EventScriptObject *state, u32 soundArg);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SELECT_BUTTON_MASK = 1 << 2,
    SKIP_FADE_TYPE = 4,
    SKIP_FADE_STEP = 0xFF,
    FIRST_FADE_SLOT = 0,
    SKIP_SOUND_EFFECT = 0xD7,
    STATE_AFTER_SKIP_FADE = 8
};

/* The object that runs the event script; layout as this function uses it. */

/* Open the screen fade to state 8 when the Select button is pressed or when the
 * event script has finished running. Otherwise leave the object alone. */
SelectFadeResult select_fade_to_state8(u32 eventSoundArg, SelectFadeObject *object) {
    SelectFadeResult outcome = {0};

    /* Select skips the event script step and goes straight to the fade. */
    if ((eToolkit.JoypadPtr->Pressed & SELECT_BUTTON_MASK) == 0) {
        bool running = step_event_script((EventScriptObject *)object, eventSoundArg);
        if (running) {
            outcome.flags.lhs = running;
            outcome.flags.rhs = 0;
            return outcome;
        }
    }

    /* Fade the screen out; the sound effect is given the fade's parameter address. */
    outcome.fade = set_screen_fade(SKIP_FADE_TYPE, SKIP_FADE_STEP, FIRST_FADE_SLOT);
    outcome.flags = play_sound_effect(SKIP_SOUND_EFFECT, outcome.fade.fade_params);

    object->State = STATE_AFTER_SKIP_FADE;

    return outcome;
}

Next object_selectFadeToState8(void) {
    SelectFadeResult result = select_fade_to_state8(R2, G(SelectFadeObject, R5));
    R2 = result.fade.fade_params | (R2 & ~result.fade.done_mask);
    RETURN_TO_CALLER();
}

/* ── screen_setupDisplayAndStartFade_80398B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_80398B0(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control);
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 scriptContext);
/* generated wrapper: chatbox_dispatchNetworkScript_803BB2C calls its typed function run_chatbox_script_for_state directly (C values, no guest registers) */
static inline void call_chatbox_dispatchNetworkScript_803BB2C_sub_80398B0(u32 scriptIdx, u32 scriptContext) {
    run_chatbox_script_for_state(scriptIdx, scriptContext);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_80398B0(void) {
    reset_entity_records();
}

void init_emotion_table(void);
/* generated wrapper: battle_initEStructRecordsFromList_803993A calls its typed function init_emotion_table directly (C values, no guest registers) */
static inline void call_sub_803993A_sub_80398B0(void) {
    init_emotion_table();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    BATTLE_DISPLAY_LCD_CONTROL = 0x1F40,
    BATTLE_FADE_TYPE = 0,
    BATTLE_FADE_STEP = 0x10,
    STATE_AFTER_FADE_START_screen_setupDisplayAndStartFade_80398B0 = 8,
};

/* layout as this function uses it */

/* Reset the battle display: set the LCD control, dispatch the record's chatbox
 * script, reset the E-structure records, then start the screen fade and move the
 * record to its next state with the sub-state cleared. */
void reset_battle_display(u32 scriptContext, DisplaySetupRecord *record) {
    call_SetRenderInfoLCDControl_sub_80398B0(BATTLE_DISPLAY_LCD_CONTROL);
    call_chatbox_dispatchNetworkScript_803BB2C_sub_80398B0(record->ScriptIndex, scriptContext);
    call_battle_resetEStructRecords_8046664_sub_80398B0();
    call_sub_803993A_sub_80398B0();
    /* The fade's scratch inputs and its result are not used here. */
    set_screen_fade(BATTLE_FADE_TYPE, BATTLE_FADE_STEP, 0);
    record->State = STATE_AFTER_FADE_START_screen_setupDisplayAndStartFade_80398B0;
    record->SubState = 0;
}

/* screen_setupDisplayAndStartFade_80398B0: the entry values the original saves and restores
 * are put back after the call. */
Next screen_setupDisplayAndStartFade_80398B0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    reset_battle_display(saved_r4, G(DisplaySetupRecord, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_stepEventScript ── */
DecResult decrement_use_counter(u32 *counter_addr);
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
void store_object_field_28(BattleObject *object, u32 value);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Commands of a battle event script. Any other value ends the script. */
enum {
    EVENT_CMD_INIT_EMOTION = 0,  /* 3 arguments */
    EVENT_CMD_SET_USE_COUNT = 1, /* 1 argument, then pauses the script */
    EVENT_CMD_END = 2,
    EVENT_CMD_SCREEN_FADE = 3, /* 2 arguments */
    EVENT_CMD_PLAY_SOUND = 4   /* 1 argument */
};

/* Word positions in a command, and the length of each command in words. */
enum {
    EVENT_WORD_COMMAND = 0,
    EVENT_WORD_ARG_1 = 1,
    EVENT_WORD_ARG_2 = 2,
    EVENT_WORD_ARG_3 = 3,

    INIT_EMOTION_WORDS = 4,
    SET_USE_COUNT_WORDS = 2,
    SCREEN_FADE_WORDS = 3,
    PLAY_SOUND_WORDS = 2
};

/* Run event script commands once the object's use counter allows it.
 * Returns false when the script has reached its end, true otherwise.
 * soundArg is the second value PlaySoundEffect takes; earlier commands replace it. */
bool step_event_script(EventScriptObject *state, u32 soundArg) {
    EventScriptObject *object = state;
    const u32 *cursor = object->cursor;
    bool running = true;

    if (decrement_use_counter(&object->useCounter).result != 0) {
        for (;;) {
            u32 command = cursor[EVENT_WORD_COMMAND];

            if (command == EVENT_CMD_INIT_EMOTION) {
                u32 kind = cursor[EVENT_WORD_ARG_1];
                u32 index = cursor[EVENT_WORD_ARG_2];

                soundArg = cursor[EVENT_WORD_ARG_3];
                init_emotion_table_entry(kind, index, soundArg);
                cursor += INIT_EMOTION_WORDS;
            } else if (command == EVENT_CMD_SET_USE_COUNT) {
                store_object_field_28((BattleObject *)object, cursor[EVENT_WORD_ARG_1]);
                cursor += SET_USE_COUNT_WORDS;
                break;
            } else if (command == EVENT_CMD_SCREEN_FADE) {
                /* the fade starts in the first slot (offset 0) */
                {
                    ScreenFadeResult fade = set_screen_fade(cursor[EVENT_WORD_ARG_1], cursor[EVENT_WORD_ARG_2], 0);
                    if (cursor[EVENT_WORD_ARG_1] != SCREEN_FADE_NONE) {
                        soundArg = fade.fade_params;
                    }
                }
                cursor += SCREEN_FADE_WORDS;
            } else if (command == EVENT_CMD_PLAY_SOUND) {
                play_sound_effect(cursor[EVENT_WORD_ARG_1], soundArg);
                cursor += PLAY_SOUND_WORDS;
            } else {
                /* end command: leave the cursor on it */
                running = false;
                break;
            }
        }
    }

    object->cursor = cursor;
    return running;
}

/* battle_stepEventScript(r5 = event state, r2) -> flags: Z set when the script has ended */
Next battle_stepEventScript(void) {
    bool running = step_event_script(G(EventScriptObject, R5), R2);
    SET_FLAGS_ADD((u32)running, 0); /* N/Z of the result, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_initEStructRecordsFromList_803993A ── */
void reset_entity_records(void);
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

/* Table of emotion-table entries at dword_80394CC, 16 bytes each:
 *   word 0: type (2 terminates the table)
 *   word 1..3: kind, slot index and flags value of the entry to initialise */
enum { EMOTION_TABLE_END = 2 };

/* Reset the emotion records, then initialise each table entry up to the terminator.
 * Returns the flags value of the last entry, or last_value if the table has no entries. */
u32 load_emotion_table(u32 last_value) {
    const Rec_dword_80394CC *entry = dword_80394CC;

    reset_entity_records();

    while (entry->unk_00 != EMOTION_TABLE_END) {
        init_emotion_table_entry(entry->unk_04, entry->unk_08, entry->unk_0C);
        last_value = entry->unk_0C;
        entry++;
    }
    return last_value;
}

void init_emotion_table(void) {
    load_emotion_table(0);
}

/* battle_initEStructRecordsFromList_803993A -> r2 = flags value of the last table entry */
Next battle_initEStructRecordsFromList_803993A(void) {
    R2 = load_emotion_table(R2);
    RETURN_TO_CALLER();
}

/* ── menu_readChoiceCursorInput_803995C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_803995C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* The cursor bytes of a vertical menu, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 Cursor;     /* selected entry */
    u8 EntryCount; /* number of entries */
    u8 PrevCursor; /* cursor as it was before this frame's input */
} MenuChoiceState;

enum {
    MENU_KEY_A = 0x01,
    MENU_KEY_B = 0x02,
    MENU_KEY_START = 0x08,
    MENU_KEY_UP = 0x40,
    MENU_KEY_DOWN = 0x80,

    MENU_INPUT_NONE = 0,
    MENU_INPUT_B = 1,
    MENU_INPUT_A = 2,
    MENU_INPUT_START = 3
};

/* Handle one frame of input for a vertical menu: report a B/A/Start press, or
 * move the cursor with Up/Down, wrapping around at both ends.
 * sound_param is only handed on to PlaySoundEffect. */
u32 handle_menu_input_sub_803995C(SubMenu *menu, u32 sound_param) {
    MenuChoiceState *choice = (MenuChoiceState *)menu;

    choice->PrevCursor = choice->Cursor;

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed & MENU_KEY_B) {
        return MENU_INPUT_B;
    }
    if (pressed & MENU_KEY_A) {
        return MENU_INPUT_A;
    }
    if (pressed & MENU_KEY_START) {
        return MENU_INPUT_START;
    }

    u32 repeated = eToolkit.JoypadPtr->LowSensitivityHeld;
    if (repeated & MENU_KEY_UP) {
        call_PlaySoundEffect_sub_803995C(SOUND_UNK_66, sound_param);
        s32 cursor = choice->Cursor - 1;
        choice->Cursor = cursor;
        if (cursor < 0) { /* wrap to the last entry */
            choice->Cursor = choice->EntryCount - 1;
        }
    } else if (repeated & MENU_KEY_DOWN) {
        call_PlaySoundEffect_sub_803995C(SOUND_UNK_66, sound_param);
        u32 cursor = choice->Cursor + 1;
        choice->Cursor = cursor;
        if (cursor >= choice->EntryCount) { /* wrap to the first entry */
            choice->Cursor = 0;
        }
    }
    return MENU_INPUT_NONE;
}

/* menu_readChoiceCursorInput_803995C(r2 = passed to the sound call, r5 = menu state) -> r0 = MENU_INPUT_* */
Next menu_readChoiceCursorInput_803995C(void) {
    R0 = handle_menu_input_sub_803995C(G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSubStateStep_80399CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2;
    bool c, v;
} call_sub_803CB78_result;
/* register form: generated wrapper: ow_syncJackInPairTableIfByteIs7_803CB78 has no typed C interface yet */
static inline call_sub_803CB78_result call_sub_803CB78(void) {
    GUEST_CALL(ow_syncJackInPairTableIfByteIs7_803CB78);
    return (call_sub_803CB78_result){R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sprite_tryLoadGFXAnim_result;
/* register form: generated wrapper: sprite_tryLoadGFXAnim has no typed C interface yet */
static inline call_sprite_tryLoadGFXAnim_result call_sprite_tryLoadGFXAnim(void) {
    GUEST_CALL(sprite_tryLoadGFXAnim);
    return (call_sprite_tryLoadGFXAnim_result){
        R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Per-object state machine step. The byte at object+1 is a byte offset into a
 * table of Thumb handler addresses (entries at 0x00, 0x04, ..., 0x6C). Runs the
 * selected handler, then the two shared follow-up steps. */

/* Calls a handler by address (the original's `mov lr, pc; bx r0`). The handler
 * gets the state index in r1 and the object in r5, as in the original.
 * register form: the handler may clobber r4-r7, but the original pushes and
 * pops them around the call, so they are restored here. */
static void call_state_handler_sub_80399CE(u32 handler, u32 state_index) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R1 = state_index;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

void step_object_state(Rec_step_object_state_object *object) {
    u32 state_index = object->unk_01;
    u32 handler = off_80399E8[state_index / sizeof(*off_80399E8)];

    call_state_handler_sub_80399CE(handler, state_index);
    call_sub_803CB78();
    call_sprite_tryLoadGFXAnim();
}

Next battle_dispatchSubStateStep_80399CE(void) {
    step_object_state(G(Rec_step_object_state_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_initScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_battle_initScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_battle_initScene(void) {
    clear_render_mosaic_size();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(EmotionRecord *record) {
    spawn_emotion_records(record);
}

u32 apply_overlay_palette(u32 entry_index);
Rec_copy_init_data_obj *copy_init_data_copyData_803B2E4(Rec_copy_init_data_obj *obj);
u32 hide_chatbox_visible(void);
void queue_sprite_frames_and_gfx(u32 table_index);
void cache_random_halfword(void);
u32 convert_two_code_lists(CharIndexWords *first_indices, CharCode *first_codes, CharIndexWords *second_indices,
                           CharCode *second_codes, const CodeListLengths *lengths);
u32 clear_state_fields_s200A290(void);
void clear_struct_buffer_pair(SubMenu *base);

enum {
    BATTLE_LCD_CONTROL_battle_initScene = 0x1F40,
    BATTLE_OVERLAY_PALETTE_ENTRY = 0x12,
    BATTLE_SPRITE_LIST_INDEX = 2,
    SCENE_STATE_INITIALIZED = 4,
    CODE_LIST_LENGTH = 48,
    INDEX_LIST_LENGTH = 16
};

/* The battle scene's work block; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0x2E];
    u16 FirstCodes[CODE_LIST_LENGTH];    /* 0x30 */
    u16 SecondCodes[CODE_LIST_LENGTH];   /* 0x90 */
    u8 FirstIndices[INDEX_LIST_LENGTH];  /* 0xF0 */
    u8 SecondIndices[INDEX_LIST_LENGTH]; /* 0x100 */
} BattleSceneBlock;

typedef struct {
    u32 cleared_state;  /* left by the state field clear */
    u32 convert_result; /* left by the code list conversion */
} BattleInitSceneResult;

/* Set up the battle scene: LCD control, render setup, overlay palette, chatbox, sprite animations,
 * E-struct records, the code list conversion and the two struct buffers. */
static BattleInitSceneResult init_battle_scene(BattleSceneBlock *scene, EmotionRecord *emotion_table) {
    BattleInitSceneResult result;

    call_SetRenderInfoLCDControl_battle_initScene(BATTLE_LCD_CONTROL_battle_initScene);
    call_renderInfo_8001788_battle_initScene();
    call_renderInfo_80017A0_battle_initScene();

    apply_overlay_palette(BATTLE_OVERLAY_PALETTE_ENTRY);
    scene = (BattleSceneBlock *)copy_init_data_copyData_803B2E4((Rec_copy_init_data_obj *)scene);
    hide_chatbox_visible();

    queue_sprite_frames_and_gfx(BATTLE_SPRITE_LIST_INDEX);
    call_battle_resetEStructRecords_8046664();
    call_battle_spawnEStructRecordsFromTable_80465A0(emotion_table);
    cache_random_halfword();

    result.convert_result = convert_two_code_lists((CharIndexWords *)scene->FirstIndices, (CharCode *)scene->FirstCodes,
                                                   (CharIndexWords *)scene->SecondIndices,
                                                   (CharCode *)scene->SecondCodes, (const CodeListLengths *)scene);
    result.cleared_state = clear_state_fields_s200A290();
    clear_struct_buffer_pair((SubMenu *)scene);

    scene->State = SCENE_STATE_INITIALIZED;
    return result;
}

Next battle_initScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BattleInitSceneResult result = init_battle_scene(G(BattleSceneBlock, R5), G(EmotionRecord, A_byte_8039390));
    R2 = result.cleared_state;
    R3 = result.convert_result;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_linkSessionStep ── */
u32 init_link_session(u32 *interrupt_master_enable_register_address);
u32 clear_state_fields_s200A290(void);
void show_network_script(u32 script_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

/* Start the link session. When that fails, fade the screen and show the failure script.
 * Then run one frame of the menu. */
static void link_session_step(SubMenu *menu) {
    u32 interrupt_enable_register;

    if (init_link_session(&interrupt_enable_register) == 0) {
        clear_state_fields_s200A290();
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
        show_network_script(LINK_SCRIPT_START_FAILED);
        menu->JumpOffset01 = LINK_MENU_START_FAILED;
    } else {
        menu->JumpOffset01 = LINK_MENU_CHECK_ADAPTER;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

/* rfu_linkSessionStep: 08039AB8-08039AE4 THUMB, bn6f asm03_1_1.s:2149 */
Next rfu_linkSessionStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    link_session_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_checkLinkIdAndStepFrame_8039AE4 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void show_network_script(u32 scriptIdx);
void battle_stepFrame_body(u32 menu_address);
bool rfu_adapter_responds(void);

/* Look for the wireless adapter. When it does not answer with its ID, fade the screen and show
 * the failure script. Then run one frame of the menu. */
static void check_link_and_step_frame(SubMenu *menu) {
    if (rfu_adapter_responds()) {
        menu->JumpOffset01 = LINK_MENU_ADAPTER_READY;
    } else {
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
        show_network_script(LINK_SCRIPT_START_FAILED);
        menu->JumpOffset01 = LINK_MENU_START_FAILED;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_checkLinkIdAndStepFrame_8039AE4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    check_link_and_step_frame(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_tryStartLinkSession ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 init_link_session(u32 *interrupt_master_enable_register_address);
void show_network_script(u32 scriptIdx);
u32 clear_state_fields_s200A290(void);
void battle_stepFrame_body(u32 menu_address);
void init_link_session_state_vars(void);
void receive_peer_string(u8 *source);
void store_value_bytes(u8 *callee_r0, u32 value);
u32 run_leaf_unless_jumptable_18(void);

/* the two texts at the end of the menu's work area that a new link session sends */
typedef struct {
    u8 pad_00[0xF0];
    u8 unk_F0[0x10];
    u8 unk_100[0x10];
} LinkMenuTexts;

/* Start a link session with the player's texts and move the menu on to the step for the result. */
void begin_link_session(SubMenu *menu, bool fades_screen) {
    LinkMenuTexts *texts = (LinkMenuTexts *)menu;
    u32 script = LINK_SCRIPT_STARTED;
    u32 next_step = LINK_MENU_SESSION_STARTED;
    u32 interrupt_enable_register;

    init_link_session_state_vars();
    receive_peer_string(texts->unk_F0);
    store_value_bytes(texts->unk_100, run_leaf_unless_jumptable_18());
    if (init_link_session(&interrupt_enable_register) == 0) {
        clear_state_fields_s200A290();
        script = LINK_SCRIPT_START_FAILED;
        next_step = LINK_MENU_START_FAILED;
    }
    if (fades_screen) {
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
    }
    show_network_script(script);
    menu->JumpOffset01 = next_step;
}

/* Start the link session with a screen fade, then run one frame of the menu. */
static void try_start_link_session(SubMenu *menu) {
    begin_link_session(menu, true);
    battle_stepFrame_body((uintptr_t)menu);
}

Next rfu_tryStartLinkSession(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    try_start_link_session(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startFadeOnEventFlagStepFrame_8039B60 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8039B60(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_GATE_EVENT_MASK = 8, /* eFlags2009F38 bit that asks for this fade */
    EVENT_FADE_TYPE = 0xC,    /* screen fade type started here */
    EVENT_FADE_STEP = 0x10,   /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_battle_startFadeOnEventFlagStepFrame_8039B60 = 0,
    STATE_FADE_STARTED = 0x14 /* object state byte once the fade is running */
};

/* If no screen fade is running and the event flag is set, start a fade and advance the object's state.
 * Then run the battle frame step and return what it leaves behind. */
static void fade_then_step_frame(u32 fade_params, SubMenu *menu) {
    u32 fade_active = screen_fade_active_flag();
    u32 slot_offset = FIRST_FADE_SLOT_OFFSET_battle_startFadeOnEventFlagStepFrame_8039B60;

    if (fade_active != 1 && !call_chatbox_mask_eFlags2009F38_sub_8039B60(FADE_GATE_EVENT_MASK)) {
        ScreenFadeResult fade;
        fade = set_screen_fade(EVENT_FADE_TYPE, EVENT_FADE_STEP,
                               FIRST_FADE_SLOT_OFFSET_battle_startFadeOnEventFlagStepFrame_8039B60);
        fade_params = fade.fade_params;
        slot_offset = fade.slot_offset;
        menu->JumpOffset01 = STATE_FADE_STARTED;
    }

    battle_stepFrame_body((uintptr_t)menu);
}

/* battle_startFadeOnEventFlagStepFrame_8039B60: thin adapter, arguments taken from the registers the caller set up. */
Next battle_startFadeOnEventFlagStepFrame_8039B60(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    fade_then_step_frame(R2, G(SubMenu, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setStateAfterFadeStepFrame_8039B82 ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    STATE_ON_FADE_CHECK = 8, /* state byte written when the fade check does not report 1 */
};

/* Unless the first screen fade slot's flag is 1, set the state to STATE_ON_FADE_CHECK and
 * clear the byte after it. Then always advance the battle by one frame. The carried values
 * are handed on unchanged to the frame step. */
static void battle_step_frame_with_fade_guard(Rec_battle_step_frame_with_fade_guard_r5 *state) {
    if (screen_fade_active_flag() != 1) {
        state->unk_00 = STATE_ON_FADE_CHECK;
        state->unk_01 = 0;
    }

    /* The second argument of the frame step is always 0 after the fade check. */
    battle_stepFrame_body((uintptr_t)state);
}

/* battle_setStateAfterFadeStepFrame_8039B82(r2, r4-r9, r10 = toolkit, r11, r12, lr) -> same registers */
Next battle_setStateAfterFadeStepFrame_8039B82(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    battle_step_frame_with_fade_guard(G(Rec_battle_step_frame_with_fade_guard_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeAndLinkPollStepFrame_8039B98 ── */
u32 clear_state_fields_s200A290(void);
void battle_stepFrame_body(u32 menu_address);
u32 screen_fade_active_flag(void);
u32 poll_link_step_and_store_value(u32 r4, Rec_poll_link_step_and_store_value_r5 *r5);
void store_object_field_28(BattleObject *object_addr, u32 value);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);

enum { FADE_ACTIVE_WHILE_POLLING = 1 };

/* Once the screen fade is over, poll the link. While it reports no new step, go on to wait for
 * other players with a fresh timeout. Then run one frame of the menu. */
static void update_battle_frame(SubMenu *menu, u32 poll_context) {
    if (screen_fade_active_flag() != FADE_ACTIVE_WHILE_POLLING &&
        poll_link_step_and_store_value(poll_context, (Rec_poll_link_step_and_store_value_r5 *)menu) == 0) {
        clear_state_fields_s200A290();
        menu->JumpOffset01 = LINK_MENU_WAIT_PLAYERS;
        store_object_field_28((BattleObject *)menu, LINK_NO_PLAYERS_TIMEOUT);
        set_object_net_script_timer((NetScriptObject *)menu, 0);
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_waitFadeAndLinkPollStepFrame_8039B98(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    update_battle_frame(G(SubMenu, R5), R4);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_chatboxStep ── */
void show_network_script(u32 scriptIdx);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);
void battle_stepFrame_body(u32 menu_address);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
DecResult decrement_use_counter(u32 *counter_addr);
void end_link_state_and_play_sfx(u32 sfxId);
u32 chatbox_mask_eFlags(u32 flag_mask);
TimerTickResult_t3_timerElapsed tick_timer_t3_timerElapsed(Rec_tick_timer_t3_timerElapsed_timer *timer);
PeerRefreshEnd clear_text_buffers(SubMenu *chatbox);
u32 read_jack_in_flag(void);

enum {
    LINK_MENU_CANCEL_BUTTON = 2, /* B button */
    TEXT_REFRESH_FRAMES = 0x1E
};

/* Wait for the first other player to show up. B leaves the menu. When the text timer runs out,
 * the texts are refreshed, and the list opens as soon as a player is there. */
static void wait_for_players(SubMenu *menu) {
    if (decrement_use_counter((u32 *)&menu->PieceXOrCount).result == 0) {
        return;
    }
    if (eToolkit.JoypadPtr->Pressed & LINK_MENU_CANCEL_BUTTON) {
        end_link_state_and_play_sfx(SOUND_UNSELECT_68);
        menu->JumpOffset01 = LINK_MENU_LEFT;
        return;
    }
    if (chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) == 0 ||
        tick_timer_t3_timerElapsed((Rec_tick_timer_t3_timerElapsed_timer *)menu).elapsed == 0) {
        return;
    }
    clear_text_buffers(menu);
    set_object_net_script_timer((NetScriptObject *)menu, TEXT_REFRESH_FRAMES);
    if (read_jack_in_flag() != 0) {
        show_network_script(LINK_SCRIPT_PLAYER_LIST);
        menu->JumpOffset01 = LINK_MENU_PLAYER_LIST;
    }
}

/* One frame of the wait for other players, unless the link reported a new step. */
static void chatbox_step(SubMenu *menu) {
    if (!run_state_handler_t3_runStateHandler(menu).new_step) {
        wait_for_players(menu);
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next object_chatboxStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    chatbox_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_gateFlagResetAndStepFrame_8039C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_gateFlagResetAndStepFrame_8039C14(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void battle_stepFrame_body(u32 menu_address);

enum {
    CHATBOX_FLAG_SKIP_RESET = 0x80, /* chatbox event flag that leaves the object as it is */
    RESET_TIMER_VALUE = 4,          /* new value of the timer at 0x0C */
    RESET_STATE = 0x24              /* new value of the state at 0x01 */
};

/* If the chatbox gate flag is clear, reset the object's timers and state. Then step one battle frame.
 * The carried values are only handed on to the frame step, whose results are returned. */
static void chatbox_gate_flag_reset_and_step_frame(Rec_chatbox_gate_flag_reset_and_step_frame_r5 *object) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_gateFlagResetAndStepFrame_8039C14(CHATBOX_FLAG_SKIP_RESET)) {
        object->unk_0E = 0;
        object->unk_0B = 0;
        object->unk_0C = RESET_TIMER_VALUE;
        object->unk_01 = RESET_STATE;
    }
    battle_stepFrame_body((uintptr_t)object);
}

/* chatbox_gateFlagResetAndStepFrame_8039C14: thin adapter for the original entry point. */
Next chatbox_gateFlagResetAndStepFrame_8039C14(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    chatbox_gate_flag_reset_and_step_frame(G(Rec_chatbox_gate_flag_reset_and_step_frame_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_advanceNetDialogue ── */
u32 read_jack_in_flag(void);
void store_object_field_28(BattleObject *object_addr, u32 value);
void show_network_script(u32 scriptIdx);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
u32 clear_state_fields_s200A290(void);
u32 rfu_or_flags(u32 mask);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 read_list_action(u32 move_sound, u32 sound_param, Rec_list_cursor_down_list *list);
void end_link_state_if_status_clear(Rec_end_link_state_if_status_clear_object *object);
void try_jack_in_sub_8039CB4(Rec_try_jack_in_sub_8039CB4_slot *slot);
u32 clear_status_bits(u32 mask, u32 *statusBase);
void draw_connected_player_entries(SubMenu *menu);

enum { RFU_STATUS_LIST_SHOWN = 1, RFU_STATUS_LIST_BUSY = 2, LIST_MOVE_SOUND = 0x66 };

/* What read_list_action reports. */
enum { LIST_CANCEL_PRESSED = 1, LIST_SELECT_PRESSED = 2, LIST_START_PRESSED = 3 };

/* Handle the player list for one frame: go back to waiting when nobody is left, else move the
 * cursor and act on the buttons. sound_param is the word that a cursor sound is queued with. */
static void update_player_list(SubMenu *menu, u32 sound_param) {
    if (read_jack_in_flag() == 0) {
        clear_state_fields_s200A290();
        menu->JumpOffset01 = LINK_MENU_WAIT_PLAYERS;
        store_object_field_28((BattleObject *)menu, LINK_NO_PLAYERS_TIMEOUT);
        set_object_net_script_timer((NetScriptObject *)menu, 0);
        show_network_script(LINK_SCRIPT_NO_PLAYERS);
        return;
    }
    switch (read_list_action(LIST_MOVE_SOUND, sound_param, (Rec_list_cursor_down_list *)menu)) {
    case LIST_CANCEL_PRESSED:
        end_link_state_if_status_clear((Rec_end_link_state_if_status_clear_object *)menu);
        break;
    case LIST_SELECT_PRESSED:
    case LIST_START_PRESSED:
        try_jack_in_sub_8039CB4((Rec_try_jack_in_sub_8039CB4_slot *)menu);
        break;
    }
}

/* One frame of the player list, then the drawing of its rows.
 * Returns the address of the link status block that the last step clears a flag in. */
static u32 advance_net_dialogue_frame(SubMenu *menu) {
    u32 status, status_block;

    rfu_or_flags(RFU_STATUS_LIST_SHOWN);
    LinkRequestStep link = run_state_handler_t3_runStateHandler(menu);
    if (!link.new_step && test_rfu_status_flags(RFU_STATUS_LIST_BUSY, &status, &status_block) == 0) {
        update_player_list(menu, link.sound_param);
    }
    draw_connected_player_entries(menu);
    clear_status_bits(RFU_STATUS_LIST_SHOWN, &status_block);
    return status_block;
}

Next object_advanceNetDialogue(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R3 = advance_net_dialogue_frame(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_endLinkIfStatusFlag2Clear_8039C9C ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void end_link_state_and_play_sfx(u32 sfxId);

enum {
    END_LINK_BLOCKING_STATUS_MASK = 2, /* RFU status flag that keeps the link up while set */
    LINK_ENDED_SFX = 0x68,             /* sound effect played when the link is ended */
    LINK_ENDED_OBJECT_VALUE = 0x60     /* written to the object's byte once the link is ended */
};

/* If the tested RFU status flag is clear, end the wireless link with its sound
 * effect and mark the object. Otherwise nothing changes. */
void end_link_state_if_status_clear(Rec_end_link_state_if_status_clear_object *object) {
    u32 status, state;

    if (test_rfu_status_flags(END_LINK_BLOCKING_STATUS_MASK, &status, &state) == 0) {
        end_link_state_and_play_sfx(LINK_ENDED_SFX);
        object->unk_01 = LINK_ENDED_OBJECT_VALUE;
    }
}

/* rfu_endLinkIfStatusFlag2Clear_8039C9C(r5 = object, lr = return address) */
Next rfu_endLinkIfStatusFlag2Clear_8039C9C(void) {
    end_link_state_if_status_clear(G(Rec_end_link_state_if_status_clear_object, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_trySelectSlotEntry_8039CB4 ── */
u32 read_jack_in_flag(void);
SlotDataPointers lookup_slot_data_pointers(u32 slot);
void convert_name_pair(u8 *first_src, u16 *first_dst, u8 *second_src, u16 *second_dst, NamePairRecord *names);
void save_jack_in_state(u8 *src_a, u8 *src_b, u8 *src_c, u8 *src_d);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    JACK_IN_NETWORK_SCRIPT = 0xC, /* chat box script announcing the jack-in */
    SLOT_STATE_JACKING_IN = 0x28, /* state the record moves to once the jack-in starts */
};

/* Try to jack the player in using the slot record. The jack-in is refused when the
 * record's two counters reach the limit from the jack-in flag. */
static void try_jack_in(Rec_try_jack_in_sub_8039CB4_slot *slot, u32 dispatch_context) {
    u32 limit = read_jack_in_flag();
    u32 count = slot->unk_0E + slot->unk_0B;

    if ((s32)count >= (s32)limit) {
        /* Refused: play the "can't jack in" cue and leave the slot as it is. */
        play_sound_effect(SOUND_CANT_JACK_IN, limit);
        return;
    }

    /* Look up the slot's name data, then pack it into the two save buffers. */
    SlotDataPointers names = lookup_slot_data_pointers(count);
    convert_name_pair(names.first, byte_202AB00, names.second, byte_202AF00, (NamePairRecord *)slot);
    save_jack_in_state((u8 *)byte_202AB00, (u8 *)byte_202AF00, names.first, names.second);

    /* Announce the jack-in in the chat box, mark the slot, and play the select cue. */
    run_chatbox_script_for_state(JACK_IN_NETWORK_SCRIPT, dispatch_context);
    ((Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4_r5 *)slot)->unk_01 = SLOT_STATE_JACKING_IN;
    play_sound_effect(SOUND_SELECT_67, 0);
}

void try_jack_in_sub_8039CB4(Rec_try_jack_in_sub_8039CB4_slot *slot) {
    try_jack_in(slot, 0);
}

Next rfu_trySelectSlotEntry_8039CB4(void) {
    u32 context = R4;
    u32 slot_address = R5;
    try_jack_in(G(Rec_try_jack_in_sub_8039CB4_slot, R5), R4);
    R4 = context;
    R5 = slot_address;
    RETURN_TO_CALLER();
}

/* ── rfu_confirmSlotEntryStep_8039D08 ── */
u32 read_jack_in_flag(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void show_network_script(u32 scriptIdx);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
u32 rfu_or_flags(u32 mask);
void draw_connected_player_entries(SubMenu *menu);
u32 chatbox_get_state(void);
void set_rfu_chosen_slot(u32 slot);

/* After the question about the chosen player: send the choice when the chatbox ended in state 0 and
 * the player is still in the list, else go back. */
static void confirm_slot(SubMenu *menu) {
    Rec_try_jack_in_sub_8039CB4_slot *list = (Rec_try_jack_in_sub_8039CB4_slot *)menu;
    s32 slot = list->unk_0E + list->unk_0B;

    if (chatbox_get_state() != 0 || slot >= read_jack_in_flag()) {
        show_network_script(LINK_SCRIPT_PLAYER_LIST);
        menu->JumpOffset01 = LINK_MENU_SLOT_GONE;
        return;
    }
    set_rfu_chosen_slot(slot);
    menu->Unk_16 = slot;
    rfu_or_flags(LINK_STATUS_CONFIRMED);
    rfu_or_flags(LINK_STATUS_SLOT_CONFIRMED);
    show_network_script(LINK_SCRIPT_SLOT_CONFIRMED);
    menu->JumpOffset01 = LINK_MENU_SLOT_CONFIRMED;
}

/* Handle the answer once the chatbox flag is set, unless the link reported a new step.
 * Then draw the list. */
static void confirm_slot_step(SubMenu *menu) {
    if (!run_state_handler_t3_runStateHandler(menu).new_step && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        confirm_slot(menu);
    }
    draw_connected_player_entries(menu);
}

Next rfu_confirmSlotEntryStep_8039D08(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    confirm_slot_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_stepWaitStatusFlags_8039D66 ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void show_network_script(u32 scriptIdx);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
void draw_connected_player_entries(SubMenu *menu);
void mark_object_flagged_clear_byte2(Rec_mark_object_flagged_clear_byte2_object *object);

/* Wait for the answer of the chosen player: stay while the wait flag is set, leave when the link is
 * cancelled, else go back to the list. Then draw the list. */
static void wait_for_answer_step(SubMenu *menu) {
    u32 status, status_block;

    if (!run_state_handler_t3_runStateHandler(menu).new_step &&
        test_rfu_status_flags(LINK_STATUS_WAIT, &status, &status_block) == 0) {
        if (test_rfu_status_flags(LINK_STATUS_CANCELLED, &status, &status_block) != 0) {
            menu->JumpOffset01 = LINK_MENU_CANCELLED;
        } else {
            mark_object_flagged_clear_byte2((Rec_mark_object_flagged_clear_byte2_object *)menu);
            show_network_script(LINK_SCRIPT_PLAYER_LIST);
            menu->JumpOffset01 = LINK_MENU_BACK_TO_LIST;
        }
    }
    draw_connected_player_entries(menu);
}

Next rfu_stepWaitStatusFlags_8039D66(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_for_answer_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t3_runConnectIdleOrAdvance ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
void draw_connected_player_entries(SubMenu *menu);

/* Unless the link reported a new step, move on once chatbox flag 0x80 is clear. Then draw the list. */
static void connect_idle_step(SubMenu *menu) {
    if (!run_state_handler_t3_runStateHandler(menu).new_step && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_80) == 0) {
        menu->JumpOffset01 = LINK_MENU_AFTER_CHATBOX_FLAG_80;
    }
    draw_connected_player_entries(menu);
}

Next t3_runConnectIdleOrAdvance(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    connect_idle_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_transitionToStart ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void show_network_script(u32 scriptIdx);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
u32 rfu_or_flags(u32 mask);
void draw_connected_player_entries(SubMenu *menu);
u32 clear_status_bits(u32 mask, u32 *statusBase);
RfuConnectionCheck check_rfu_connection(void);
u32 rfu_cancel_pressed(void);
void rfu_set_flag_08(void);
u32 reset_render_and_reload_tiles(Rec_reset_render_and_reload_tiles_owner *owner);
void zero_fill_shared_state_block(void);
Table32Entry table32_entry_address(u32 index);
void zero_fill_by_word(u32 dest, u32 size);
void init_rfu_comm_state(void);
u32 music_game_state_tick(u32 entry_word0, u32 entry_word2);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* layout of a table entry as init_tableEntry (asm03_0.s) resets it */
typedef struct {
    u8 pad_00[0x0D];
    u8 unk_0D;
    u8 pad_0E;
    u8 unk_0F;
    u8 unk_10;
    u8 pad_11[0x0F];
} LinkTableEntry;

enum { LINK_TABLE_ENTRY_START_VALUE = 100 };

/* What init_tableEntry (asm03_0.s) does: clear one table entry and set its two start values. */
static void reset_table_entry(u32 index) {
    LinkTableEntry *entry = (LinkTableEntry *)table32_entry_address(index).entry;

    zero_fill_by_word((uintptr_t)entry, sizeof(LinkTableEntry));
    entry->unk_10 = 0;
    entry->unk_0D = LINK_TABLE_ENTRY_START_VALUE;
    entry->unk_0F = LINK_TABLE_ENTRY_START_VALUE;
}

/* Reset the shared link data and start the battle with its fade and sound. The two sound requests
 * are queued with the words that the screen fade ends with, as in the original. */
void start_link_battle(SubMenu *menu) {
    u32 status_block;

    clear_status_bits(LINK_STATUS_SLOT_CONFIRMED, &status_block);
    zero_fill_shared_state_block();
    reset_table_entry(0);
    init_rfu_comm_state();
    ScreenFadeResult fade = set_screen_fade(LINK_FADE_BATTLE, LINK_FADE_TIMER, 0);
    music_game_state_tick(fade.fade_index, fade.fade_params);
    play_sound_effect(SOUND_BATTLE_START, fade.fade_params);
    menu->JumpOffset01 = LINK_MENU_BATTLE_START;
}

/* True when the link reports a cancel or the player asks for one now. */
static bool link_cancelled(void) {
    u32 status, status_block;

    if (test_rfu_status_flags(LINK_STATUS_CANCELLED, &status, &status_block) != 0) {
        return true;
    }
    if (rfu_cancel_pressed() == 0) {
        return false;
    }
    rfu_set_flag_08();
    rfu_or_flags(LINK_STATUS_20);
    return true;
}

/* One frame of the wait for the other player's battle. A new link step while the link is down shows
 * the disconnect script. Otherwise the player can cancel, and a ready link starts the battle. */
static void transition_to_start(SubMenu *menu) {
    u32 status, status_block;

    if (run_state_handler_t3_runStateHandler(menu).new_step) {
        if (check_rfu_connection().notConnected == 0) {
            reset_render_and_reload_tiles((Rec_reset_render_and_reload_tiles_owner *)menu);
            show_network_script(LINK_SCRIPT_DISCONNECTED);
            menu->JumpOffset01 = LINK_MENU_DISCONNECTED;
        }
    } else if (link_cancelled()) {
        menu->JumpOffset01 = LINK_MENU_CANCELLED;
    } else if (test_rfu_status_flags(LINK_STATUS_BATTLE_READY, &status, &status_block) != 0) {
        start_link_battle(menu);
    }
    draw_connected_player_entries(menu);
}

Next battle_transitionToStart(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    transition_to_start(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── start_wirelessLinkSession ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void draw_connected_player_entries(SubMenu *menu);
void begin_link_session(SubMenu *menu, bool fades_screen);
bool dispatch_wait_step(SubMenu *menu);

/* Start a new session once the old link is finished and the chatbox flag is set. Then draw the list. */
static void restart_link_session_step(SubMenu *menu) {
    if (dispatch_wait_step(menu) && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        begin_link_session(menu, false);
    }
    draw_connected_player_entries(menu);
}

Next start_wirelessLinkSession(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    restart_link_session_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runBattleBootState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r4, r5, r6;
    Rec_read_u16_le_at_offset_0B_base *r7;
    u32 r8, r9, r10, r11, r12;
} call_dispatch_803C620_result;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result call_dispatch_803C620(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9,
                                                                 u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result){R2, R4, R5,  R6,  G(Rec_read_u16_le_at_offset_0B_base, R7),
                                          R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_IsScreenFadeActive_result_battle_runBattleBootState;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_battle_runBattleBootState
call_IsScreenFadeActive_battle_runBattleBootState(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_battle_runBattleBootState){0, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_battle_runBattleBootState(void) {
    hide_chatbox_visible();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_battle_runBattleBootState(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_battle_runBattleBootState(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_battle_runBattleBootState(void) {
    init_battle_fade_gfx_state();
}

u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
/* generated wrapper: RandomizeExtraToolkitPointers calls its typed function randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers directly (C values, no guest registers) */
static inline void call_RandomizeExtraToolkitPointers_battle_runBattleBootState(void) {
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
}

Rec_get_battle_effects_from_settings_settings *battle_settings_list0_entry(u32 index);
/* generated wrapper: getBattleSettingsFromList0 calls its typed function battle_settings_list0_entry directly (C values, no guest registers) */
static inline u32 call_getBattleSettingsFromList0(u32 index) {
    return (u32)(uintptr_t)battle_settings_list0_entry(index);
}

void init_battle_structs_and_vram(BattleSettingsRecord *settings);

/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline void call_rfu_drawConnectedPlayerEntries_battle_runBattleBootState(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                                                                 Rec_read_u16_le_at_offset_0B_base *r7,
                                                                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
}

/* battle_runBattleBootState (08039E80). Once the screen fade has finished,
 * set up the battle and mark it booted. While the fade is still running,
 * draw the connected-player entries instead. */

#define BATTLE_BOOT_FLAG_VALUE 0x40

static void battle_run_boot_state(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_dispatch_803C620_result dispatch = call_dispatch_803C620(r2, r4, r5, r6, r8, r9, r11, r12);
    call_IsScreenFadeActive_result_battle_runBattleBootState fade = call_IsScreenFadeActive_battle_runBattleBootState();

    if (fade.z) {
        /* No fade running: keep showing the connected-player list. */
        call_rfu_drawConnectedPlayerEntries_battle_runBattleBootState(dispatch.r2, fade.value, dispatch.r4, dispatch.r5,
                                                                      dispatch.r6, dispatch.r7, dispatch.r8,
                                                                      dispatch.r9, dispatch.r11, dispatch.r12);
        return;
    }

    /* Fade is running: reset graphics and set up the battle. */
    call_chatbox_8040818_battle_runBattleBootState();
    call_copyMemory_8001850();
    call_resetAllGraphicsState_8005F40_battle_runBattleBootState();
    call_runSetupStepAndClearWorkArea_8005F6C_battle_runBattleBootState();
    call_sprite_initBattleFadeGfxState_80027C4_battle_runBattleBootState();
    call_RandomizeExtraToolkitPointers_battle_runBattleBootState();

    /* Battle settings from list 0, then build the battle structs and VRAM. */
    u32 settings = call_getBattleSettingsFromList0(0);
    Rec_battle_run_boot_state_battle *battle = G(Rec_battle_run_boot_state_battle, dispatch.r5);
    init_battle_structs_and_vram(G(BattleSettingsRecord, settings));

    /* Mark the battle as booted. */
    battle->unk_01 = BATTLE_BOOT_FLAG_VALUE;
}

Next battle_runBattleBootState(void) {
    battle_run_boot_state(R2, R4, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_runMainAndSetStateOnZ_8039EBA ── */
BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7);

/* The record that drives the battle run, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0x12];
    u8 StateNibbleLo;
    u8 StateNibbleHi;
} BattleRunRecord;

enum {
    STATE_AFTER_BATTLE_TICK = 0x44 /* state entered once the battle tick reports zero */
};

/* Run one battle tick. If it reports zero, keep the two state nibbles it returned
 * in the record and move the record to its next state; the new state then takes
 * the place of the tick's first result. Otherwise the tick's results are returned
 * as they are. The carried values are only handed on to the tick. */
static BattleMainResult run_battle_tick_and_advance(BattleRunRecord *record, u32 recordAddr, u32 carriedA, u32 carriedB,
                                                    u32 carriedC, u32 carriedD, u32 carriedE, u32 carriedF,
                                                    u32 carriedG, u32 carriedH) {
    BattleMainResult tick =
        battle_main(recordAddr, carriedA, carriedB, carriedC, carriedD, carriedE, carriedF, carriedG, carriedH);

    if (tick.pauseFlag == 0) {
        record->StateNibbleLo = tick.nibbleLo;
        record->StateNibbleHi = tick.nibbleHi;
        record->State = STATE_AFTER_BATTLE_TICK;
        tick.pauseFlag = STATE_AFTER_BATTLE_TICK;
    }
    return tick;
}

/* battle_runMainAndSetStateOnZ_8039EBA: returns the tick's results and N/Z/C/V, and restores r4-r7 as the original's pop does. */
Next battle_runMainAndSetStateOnZ_8039EBA(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BattleMainResult result = run_battle_tick_and_advance(G(BattleRunRecord, R5), R5, R8, R9, R11, R12, R2, R4, R6, R7);
    R0 = result.pauseFlag, R1 = result.nibbleLo, R2 = result.nibbleHi, R3 = result.effectsCount;
    SET_FLAGS_ADD(R0, 0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8039ECC ── */
/* Entity state handler table (dword_8039EE4): index 0 is unused, indices 1..n are Thumb handler addresses. */

/* register form: the state handler is picked at runtime from a table and called by address, and the
 * common tail save_writeInfoTextBlock_803F9E4 must run with whatever r8, r9, r11 and r12 the handler left behind. C cannot
 * read those guest registers back between the two calls, so both calls run on the guest registers:
 * the handler through its address, then the tail by name. The tail's results stay in the registers. */
static void run_state_handler_then_tail(Chatbox *entity) {
    u32 state_index = LD8((u32)(uintptr_t)entity + 0x14);
    u32 handler_addr = LD32(A_dword_8039EE4 + (state_index << 2));

    GUEST_CALL_ADDR(handler_addr);
    GUEST_CALL(save_writeInfoTextBlock_803F9E4);
}

/* sub_8039ECC: state dispatch for the entity in r5. The handler and tail run through the guest
 * registers, so r8-r12 and the flags reach the caller exactly as the original leaves them. */
Next sub_8039ECC(void) {
    run_state_handler_then_tail(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── counter_addOneThenCall8039578_8039F10 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    RESET_PARAM_BASE = 0x50, /* the object's byte is added to this to form the reset parameter */
    RESET_FROM_ALT_ENTRY = 1 /* the reset is entered through its second entry point */
};

/* Advances the pair of capped counters by one, then resets the state with a
 * parameter chosen by the object. */
static ResetStateResult start_object_sequence(const Rec_start_object_sequence_object *object, u32 *second_counter) {
    *second_counter = advance_counters(1);
    return reset_state_and_set_mode(RESET_PARAM_BASE + object->unk_15, RESET_FROM_ALT_ENTRY);
}

/* counter_addOneThenCall8039578_8039F10(r5 = object) */
Next counter_addOneThenCall8039578_8039F10(void) {
    u32 second_counter;
    ResetStateResult result = start_object_sequence(G(Rec_start_object_sequence_object, R5), &second_counter);
    R2 = second_counter;
    R3 = A_word_2006770;
    RETURN_TO_CALLER();
}

/* ── battle_bumpCounterAndCall8039578_8039F24 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    RESET_PARAM_BASE_battle_bumpCounterAndCall8039578_8039F24 =
        0x52 /* the object's byte is added to this to form the reset parameter */
};

/* Advances the first of the capped counter pair (nothing is added to the second), then resets the
 * state with a parameter chosen by the object's byte, read after the first call.
 * Returns the second counter's value. */
static u32 run_object_tail(Rec_run_object_tail_object *object) {
    u32 second_counter = advance_counters(0);
    reset_state_and_set_mode(RESET_PARAM_BASE_battle_bumpCounterAndCall8039578_8039F24 + object->unk_15,
                             1); /* entered at the alternate entry */
    return second_counter;
}

/* battle_bumpCounterAndCall8039578_8039F24(r5 = object) -> r2 = second counter, r3 = address of the counter block, r4..r7 preserved */
Next battle_bumpCounterAndCall8039578_8039F24(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    u32 second_counter = run_object_tail(G(Rec_run_object_tail_object, R5));
    R2 = second_counter;
    R3 = A_word_2006770;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_addCounters0ThenCall54_8039F38 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum { UNCOUNTED_RESET_PARAM = 0x54, FROM_ALT_ENTRY = 1 };

/* Refresh the capped counters without adding to them, then reset the state for parameter 0x54.
 * second_counter is what the counter update reports. */
static ResetStateResult refresh_counters_and_reset(u32 *second_counter) {
    *second_counter = advance_counters(0);
    return reset_state_and_set_mode(UNCOUNTED_RESET_PARAM, FROM_ALT_ENTRY);
}

/* battle_addCounters0ThenCall54_8039F38() -> r0-r3 as left by the callees */
Next battle_addCounters0ThenCall54_8039F38(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ResetStateResult result = refresh_counters_and_reset(&R2);
    R0 = result.r0;
    R1 = result.r1;
    R3 = A_word_2006770;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_incCounterAndCall8039578With55_8039F48 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    SECOND_COUNTER_DELTA = 0,   /* only the first counter advances */
    COUNTED_RESET_PARAM = 0x55, /* reset parameter used after counting */
    ENTERED_AT_LOC_8039578 = 1, /* the reset is entered through its alternate label */
};

/* Add 1 to the first capped counter, then reset the state and set the mode.
 * Also hands back the second counter's value, which the adapter leaves for the caller. */
static ResetStateResult count_and_reset_state(u32 *second_counter) {
    *second_counter = advance_counters(SECOND_COUNTER_DELTA);
    return reset_state_and_set_mode(COUNTED_RESET_PARAM, ENTERED_AT_LOC_8039578);
}

Next battle_incCounterAndCall8039578With55_8039F48(void) {
    u32 second_counter;
    ResetStateResult result = count_and_reset_state(&second_counter);
    R2 = second_counter;
    R3 = A_word_2006770;
    RETURN_TO_CALLER();
}

/* ── battle_callLoc8039578With56_8039F58 ── */
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    BATTLE_RESET_PARAM = 0x56, /* reset parameter this entry point passes on */
    VIA_ALT_ENTRY = 1,         /* assumed from loc_8039578 being an inner label; its adapter was not available */
};

/* Reset the state and set the mode, using this entry point's reset parameter. */
static ResetStateResult reset_state_for_battle(void) {
    return reset_state_and_set_mode(BATTLE_RESET_PARAM, VIA_ALT_ENTRY);
}

/* battle_callLoc8039578With56_8039F58() -> r0, r1; r4-r7 are kept across the call, as the original does. */
Next battle_callLoc8039578With56_8039F58(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ResetStateResult result = reset_state_for_battle();
    R0 = result.r0, R1 = result.r1;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_callResetStateAndSetMainJump_8039F62 ── */
u32 battle_resetStateAndSetMainJump(void);

/* Reset the battle state block and switch the game to another main mode. */
static void forward_to_reset_state_and_set_main_jump(void) {
    battle_resetStateAndSetMainJump();
}

Next battle_callResetStateAndSetMainJump_8039F62(void) {
    forward_to_reset_state_and_set_main_jump();
    RETURN_TO_CALLER();
}

/* ── t1_deferToState1c ── */
u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr);

/* Hands the main loop over to state 0x1C, with the Thumb entry address of the state-reset routine as
 * that state's deferred callback. */
static void defer_to_state_1c(u32 *state_index_ptr) {
    set_main_state_1c_with_arg(A_game_resetStateAndSetMode_8039570 + 1, state_index_ptr);
}

/* t1_deferToState1c: no arguments; passes on the state setter's two results. */
Next t1_deferToState1c(void) {
    u32 state_index_ptr;
    defer_to_state_1c(&state_index_ptr);
    RETURN_TO_CALLER();
}

/* ── battle_linkWaitStep_8039F78 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void start_link_battle(SubMenu *menu);
void show_network_script(u32 scriptIdx);
u32 reset_render_and_reload_tiles(Rec_reset_render_and_reload_tiles_owner *owner);
void draw_connected_player_entries(SubMenu *menu);
bool dispatch_wait_step(SubMenu *menu);

/* The script for the reason the link ended. */
static u32 link_ended_script(void) {
    u32 status, status_block;

    if (test_rfu_status_flags(LINK_STATUS_80, &status, &status_block) != 0) {
        return LINK_SCRIPT_DISCONNECTED;
    }
    if (test_rfu_status_flags(LINK_STATUS_20, &status, &status_block) != 0) {
        return LINK_SCRIPT_ENDED_FLAG_20;
    }
    return LINK_SCRIPT_ENDED;
}

/* Wait until the link is ready for the battle or finished. Then draw the list. */
static void link_wait_step(SubMenu *menu) {
    u32 status, status_block;
    bool link_finished = dispatch_wait_step(menu);

    if (test_rfu_status_flags(LINK_STATUS_BATTLE_READY, &status, &status_block) != 0) {
        start_link_battle(menu);
    } else if (link_finished) {
        u32 copied_size = reset_render_and_reload_tiles((Rec_reset_render_and_reload_tiles_owner *)menu);
        play_sound_effect(SOUND_UNSELECT_68, copied_size);
        show_network_script(link_ended_script());
        menu->JumpOffset01 = LINK_MENU_LINK_ENDED;
    }
    draw_connected_player_entries(menu);
}

Next battle_linkWaitStep_8039F78(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    link_wait_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_startLinkSessionStep_8039FEC ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void draw_connected_player_entries(SubMenu *menu);
void begin_link_session(SubMenu *menu, bool fades_screen);

/* Start the link session once the chatbox flag is set, then draw the player list. */
static void start_link_session_step(SubMenu *menu) {
    if (chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        begin_link_session(menu, false);
    }
    draw_connected_player_entries(menu);
}

Next rfu_startLinkSessionStep_8039FEC(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    start_link_session_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitSubStateFadeOutStep_803A03A ── */
connection_check_result_t check_connection_and_tick(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                    u32 r12);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_OUT_TYPE = 0xC,  /* screen fade type started by this step */
    FADE_OUT_STEP = 0x10, /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_battle_waitSubStateFadeOutStep_803A03A = 0,
    SUB_STATE_FADING_OUT = 0x54 /* sub-state entered once the fade has started */
};

/* battle_waitSubStateFadeOutStep_803A03A: run the link check; if it reports a non-zero result, start the
 * screen fade and move to the fading-out sub-state. Either way, finish by stepping the battle frame.
 * The other arguments are the caller's values, handed on to the callees. */

typedef struct {
    u32 r4, r5, r6, r7;
} PreservedRegs;

static void wait_sub_state_fade_out_step(SubMenu *menu, u32 menu_address, u32 fade_params, u32 fade_slot, u32 saved_a,
                                         u32 saved_c, u32 saved_d, u32 high_a, u32 high_b, u32 high_d, u32 high_e) {
    connection_check_result_t check;
    check =
        check_connection_and_tick(fade_params, saved_a, menu_address, saved_c, saved_d, high_a, high_b, high_d, high_e);

    if (check.connection_ready != 0) {
        ScreenFadeResult fade;
        fade = set_screen_fade(FADE_OUT_TYPE, FADE_OUT_STEP,
                               FIRST_FADE_SLOT_OFFSET_battle_waitSubStateFadeOutStep_803A03A);
        menu->JumpOffset01 = SUB_STATE_FADING_OUT;

        /* the battle frame step receives what the fade setup left behind */
        fade_params = fade.fade_params;
        fade_slot = fade.slot_offset;
    }

    battle_stepFrame_body(menu_address);
}

/* 0803A03A: push {r4-r7,lr} ... pop {r4-r7,pc} */
Next battle_waitSubStateFadeOutStep_803A03A(void) {
    PreservedRegs saved = {R4, R5, R6, R7};
    wait_sub_state_fade_out_step(G(SubMenu, R5), R5, R2, R3, R4, R6, R7, R8, R9, R11, R12);
    (R4 = saved.r4, R5 = saved.r5, R6 = saved.r6, R7 = saved.r7);
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeLoadGfxStep_803A054 ── */
u32 screen_fade_active_flag(void);
u32 load_init_data_blocks(u32 stack_word);
u32 battle_resetStateAndSetMainJump(void);
void battle_stepFrame_body(u32 menu_address);

enum { FADE_STILL_ACTIVE_battle_waitFadeLoadGfxStep_803A054 = 1 };

/* While the first screen fade is active, keep running the battle frame. Once it has
 * finished, load the graphics blocks, then reset the battle state and switch the
 * main mode.
 * The carried values are handed to the battle frame step, and what it leaves behind
 * is returned; they are not otherwise interpreted here.
 * init_data_blocks is set from the last copy_init_data_blocks call; it stays as it is when there is none. */
static void battle_waitFadeLoadGfxStep(u32 passedB, u32 *init_data_blocks) {
    if (screen_fade_active_flag() == FADE_STILL_ACTIVE_battle_waitFadeLoadGfxStep_803A054) {
        battle_stepFrame_body(passedB);
        return;
    }

    *init_data_blocks = load_init_data_blocks(0);
    battle_resetStateAndSetMainJump();
}

/* 0803A054: push {r4-r7,lr} ... pop {r4-r7,pc} */
Next battle_waitFadeLoadGfxStep_803A054(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    R3 = 0;
    battle_waitFadeLoadGfxStep(R5, &R2);
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStepFadeSet5C_803A06C ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);
bool dispatch_wait_step(SubMenu *menu);

/* Poll the wait step. When the wait is over, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void wait_then_fade_5c(SubMenu *menu) {
    if (dispatch_wait_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LINK_MENU_FADE_5C;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_dispatchStepFadeSet5C_803A06C(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_then_fade_5c(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenSwitchState_803A086 ── */
u32 screen_fade_active_flag(void);

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_battle_waitFadeThenSwitchState_803A086(void) {
    copy_init_data_blocks();
}

u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr);
/* generated wrapper: t1_setMainState1cWithArg calls its typed function set_main_state_1c_with_arg directly (C values, no guest registers) */
static inline void call_t1_setMainState1cWithArg(u32 argument) {
    u32 state_index_ptr;
    set_main_state_1c_with_arg(argument, &state_index_ptr);
}

void battle_stepFrame_body(u32 menu_address);

enum { INIT_IWRAM_BLOCK_SIZE = 0x20 }; /* bytes in the last block the graphics load copies */

/* battle_waitFadeThenSwitchState: while the first screen fade is still active, only run one
 * battle frame. Once it is done, load the graphics blocks and switch the main state to the
 * reset routine's Thumb entry.
 * Returns whether the graphics were loaded. */
static bool battle_waitFadeThenSwitchState(u32 battle_context) {
    enum { SCREEN_FADE_ACTIVE = 1 };

    if (screen_fade_active_flag() == SCREEN_FADE_ACTIVE) {
        battle_stepFrame_body(battle_context);
        return false;
    }
    call_copyMemory_8001850_battle_waitFadeThenSwitchState_803A086();
    call_t1_setMainState1cWithArg(A_game_resetStateAndSetMode_8039570 + 1);
    return true;
}

/* battle_waitFadeThenSwitchState_803A086 */
Next battle_waitFadeThenSwitchState_803A086(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    R3 = 0;
    bool loaded = battle_waitFadeThenSwitchState(R5);
    R2 = set_or_kept(loaded, INIT_IWRAM_BLOCK_SIZE, R2);
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStepFadeSet64_803A0A4 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
bool dispatch_wait_step(SubMenu *menu);
void battle_stepFrame_body(u32 menu_address);

/* Poll the wait step. When the wait is over, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void wait_then_fade_64(SubMenu *menu) {
    if (dispatch_wait_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LINK_MENU_FADE_64;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_dispatchStepFadeSet64_803A0A4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_then_fade_64(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenAdvanceStage_803A0BE ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_RUNNING = 1,           /* active flag of a fade that is still running */
    STAGE_STATE_AFTER_FADE = 8, /* stage state entered once no fade is running */
};

/* Battle stage state, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 SubStep;
} BattleStageRecord;

/* Once no screen fade is running, move the battle stage to its next state and restart
 * its sub-step. A battle frame is run every time. The inherited values are only handed
 * on to the frame step. */
static void wait_fade_then_advance_stage(BattleStageRecord *stage) {
    if (screen_fade_active_flag() != FADE_RUNNING) {
        stage->State = STAGE_STATE_AFTER_FADE;
        stage->SubStep = 0;
    }
    /* The second argument of the frame step is the 0 that the fade check leaves behind. */
    battle_stepFrame_body((uintptr_t)stage);
}

/* battle_waitFadeThenAdvanceStage_803A0BE: 0803A0BE-0803A0D4 THUMB */
Next battle_waitFadeThenAdvanceStage_803A0BE(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    wait_fade_then_advance_stage(G(BattleStageRecord, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_t4FadeWaitStep ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
bool dispatch_wait_step(SubMenu *menu);
void battle_stepFrame_body(u32 menu_address);

enum { TASK_JUMP_AFTER_WAIT = 0x6C /* jump offset the task takes once the fade has started */ };

/* battle_t4FadeWaitStep (0803A0D4): poll the wait step. Once nothing is left to wait on, start a
 * screen fade and move the task on. The battle frame is stepped either way. */
static void fade_wait_step_frame(SubMenu *task) {
    if (dispatch_wait_step(task)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        task->JumpOffset01 = TASK_JUMP_AFTER_WAIT;
    }
    battle_stepFrame_body((uintptr_t)task);
}

Next battle_t4FadeWaitStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    fade_wait_step_frame(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_fadeCheckSetState8_803A0EE ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    STATE_DURING_FADE = 8 /* value of the first state byte while the fade check fails */
};

/* While a screen fade is running, set the battle state bytes (state 8, step 0),
 * then run one battle frame. The values besides the state record are only carried into the frame step. */
static void step_frame_after_fade_check(Rec_step_frame_after_fade_check_r5 *state) {
    if (screen_fade_active_flag() != 1) {
        state->unk_00 = STATE_DURING_FADE;
        state->unk_01 = 0;
    }
    /* the fade check leaves 0 as the frame step's second value */
    battle_stepFrame_body((uintptr_t)state);
}

/* Thin adapter: writes the frame step's results back and keeps R6 as it was on entry. */
Next battle_fadeCheckSetState8_803A0EE(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    step_frame_after_fade_check(G(Rec_step_frame_after_fade_check_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_drawConnectedPlayerEntries ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_dispatchTransitionPhase_803A2A4 has no typed C interface yet */
static inline bool call_battle_dispatchTransitionPhase_803A2A4_rfu_drawConnectedPlayerEntries(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchTransitionPhase_803A2A4);
    return ZERO_FLAG();
}

Rec_draw_join_code_header_base *draw_join_code_header(Rec_draw_join_code_header_base *base);
/* generated wrapper: rfu_drawJoinCodeHeader calls its typed function draw_join_code_header directly (C values, no guest registers) */
static inline Rec_draw_join_code_header_base *call_rfu_drawJoinCodeHeader_rfu_drawConnectedPlayerEntries(
    Rec_draw_join_code_header_base *base) {
    return draw_join_code_header(base);
}

u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_rfu_drawConnectedPlayerEntries(void) {
    return read_jack_in_flag();
}

SlotDataPointers lookup_slot_data_pointers(u32 slot);
typedef struct {
    u32 first;
    Rec_read_u16_le_at_offset_0B_base *second;
} call_rfu_lookupSlotDataPointers_803C440_result;
/* generated wrapper: rfu_lookupSlotDataPointers_803C440 calls its typed function lookup_slot_data_pointers directly (C values, no guest registers) */
static inline call_rfu_lookupSlotDataPointers_803C440_result call_rfu_lookupSlotDataPointers_803C440(u32 slot) {
    SlotDataPointers result = lookup_slot_data_pointers(slot);
    return (call_rfu_lookupSlotDataPointers_803C440_result){(u32)(uintptr_t)result.first,
                                                            (Rec_read_u16_le_at_offset_0B_base *)result.second};
}

/* register form: generated wrapper: sprite_drawGlyphString has no typed C interface yet */
static inline void call_sprite_drawGlyphString(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sprite_drawGlyphString);
}

u32 read_u16_le_at_offset_0B(Rec_read_u16_le_at_offset_0B_base *base);
/* generated wrapper: sub_8146728 calls its typed function read_u16_le_at_offset_0B directly (C values, no guest registers) */
static inline u32 call_sub_8146728(Rec_read_u16_le_at_offset_0B_base *base) {
    return read_u16_le_at_offset_0B(base);
}

SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 entry_r5, u32 entry_r6);
/* generated wrapper: sprite_drawFiveDigitNumber_803B9C0 calls its typed function draw_bcd_number directly (C values, no guest registers) */
static inline void call_sub_803B9C0(u32 posHi, u32 posLo, u32 tileHi, u32 value) {
    draw_bcd_number(posHi, posLo, tileHi, value, 0, 0);
}

void set_row_style_flag(u32 row_bit, u32 clear_mode);
/* generated wrapper: submenu_setRowStyleFlag calls its typed function set_row_style_flag directly (C values, no guest registers) */
static inline void call_submenu_setRowStyleFlag(u32 row_bit, u32 clear_mode) {
    set_row_style_flag(row_bit, clear_mode);
}

void draw_connected_player_row(Rec_draw_connected_player_row_player *player, u32 row);

/* register form: generated wrapper: chatbox_waitStepUpdateEntities has no typed C interface yet */
static inline void call_chatbox_waitStepUpdateEntities_rfu_drawConnectedPlayerEntries(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_waitStepUpdateEntities);
}

enum { CONNECTED_PLAYER_ROWS = 4, ROW_HEIGHT = 0x20 };

/* Draw one row: an occupied slot gets its name, code, status icon and row style, an empty row
 * gets the empty-row drawing. */
static void draw_player_row(SubMenu *menu, u32 row) {
    if ((s32)row >= (s32)call_ow_checkJackInFlag_rfu_drawConnectedPlayerEntries()) {
        draw_connected_player_row((Rec_draw_connected_player_row_player *)menu, row);
        return;
    }
    u32 first_slot = ((Rec_try_jack_in_sub_8039CB4_slot *)menu)->unk_0B;
    call_rfu_lookupSlotDataPointers_803C440_result slot = call_rfu_lookupSlotDataPointers_803C440(first_slot + row);

    /* Name glyphs (x 0x27) and code glyphs (x 0x7B). */
    call_sprite_drawGlyphString(0x27, 0x23 + ROW_HEIGHT * row, 6, slot.first, menu->CursorB);
    call_sprite_drawGlyphString(0x7B, 0x23 + ROW_HEIGHT * row, 7, (uintptr_t)slot.second, menu->CursorBPrev);

    call_sub_803B9C0(0x21, 0x1A + ROW_HEIGHT * row, 4, call_sub_8146728(slot.second));
    call_submenu_setRowStyleFlag(row, 1);
}

/* rfu_drawConnectedPlayerEntries (0803A104): draws the connected-player list. While the byte at
 * +0x18 is set, the transition phase runs first and can end the call early. Otherwise the join-code
 * header and the four rows are drawn, and the chatbox entities are updated.
 *
 * register form: the transition phase and the chatbox update still run on the guest registers. They
 * leave r2, r3 and r8 to r12 there, as the original does. r4 to r7 are kept, as its push and pop do. */
void draw_connected_player_entries(SubMenu *menu) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    u32 menu_address = (uintptr_t)menu;
    bool transition_running = (menu->ScrollX & 0xFF) != 0 &&
                              call_battle_dispatchTransitionPhase_803A2A4_rfu_drawConnectedPlayerEntries(menu_address);

    if (!transition_running) {
        call_rfu_drawJoinCodeHeader_rfu_drawConnectedPlayerEntries((Rec_draw_join_code_header_base *)menu);
        for (u32 row = 0; row < CONNECTED_PLAYER_ROWS; row++) {
            draw_player_row(menu, row);
        }
        call_chatbox_waitStepUpdateEntities_rfu_drawConnectedPlayerEntries(menu_address);
    }
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7;
}

/* The same, for callers that queue sprites next: returns the order word that the drawing leaves in r3.
 * register form: the chatbox update has no typed C interface yet */
u32 draw_player_entries_and_order(SubMenu *menu) {
    draw_connected_player_entries(menu);
    return R3;
}

Next rfu_drawConnectedPlayerEntries(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_connected_player_entries(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_waitStepUpdateEntities ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
CursorOamQueuePosition queue_cursor_oam_and_advance(u32 attr1_bits, u32 attr0_bits, s32 step,
                                                    Rec_chatbox_wait_step_update_entities_chatbox *chatbox);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);

/* chatbox_waitStepUpdateEntities: 0803A186-0803A1B0 THUMB, bn6f.
 * One frame of a chatbox wait step: queues the blinking wait cursor, then
 * updates all entities and sprites so the world keeps animating. */
enum {
    CHATBOX_WAIT_FLAG = 0x80, /* chatbox event flag that holds the cursor animation */
    CHATBOX_CURSOR_ATTR1_BITS = 4,
    CHATBOX_CURSOR_ATTR0_BASE = 0x21,
    CHATBOX_CURSOR_ATTR0_STRIDE = 0x20 /* per step of the chatbox's byte at unk_0E */
};

/* queue_word is set by the last of these calls: queue_cursor_oam_and_advance, update_estruct_sprites. */
void chatbox_wait_step_update_entities_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word) {
    /* The cursor animation advances only while the wait flag is clear. */
    s32 cursor_step = chatbox_mask_eFlags(CHATBOX_WAIT_FLAG) == 0 ? 1 : 0;
    u32 cursor_attr0 = CHATBOX_CURSOR_ATTR0_BASE + CHATBOX_CURSOR_ATTR0_STRIDE * chatbox->unk_0E;

    *queue_word = queue_cursor_oam_and_advance(CHATBOX_CURSOR_ATTR1_BITS, cursor_attr0, cursor_step, chatbox).order;
    run_all_update_handlers();
    update_estruct_sprites_with_queue_word(queue_word);
}

/* The same for callers that do not need queue_word. */
void chatbox_wait_step_update_entities(Rec_chatbox_wait_step_update_entities_chatbox *chatbox) {
    u32 queue_word = 0;
    chatbox_wait_step_update_entities_with_queue_word(chatbox, &queue_word);
}

/* Thin adapter: r5 is the chatbox pointer. The sprite update can leave saved registers changed. */
Next chatbox_waitStepUpdateEntities(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    chatbox_wait_step_update_entities_with_queue_word(G(Rec_chatbox_wait_step_update_entities_chatbox, R5), &R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_stepFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r5, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_dispatchTransitionPhase_803A2A4_result;
/* register form: generated wrapper: battle_dispatchTransitionPhase_803A2A4 has no typed C interface yet */
static inline call_battle_dispatchTransitionPhase_803A2A4_result call_battle_dispatchTransitionPhase_803A2A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchTransitionPhase_803A2A4);
    return (call_battle_dispatchTransitionPhase_803A2A4_result){
        R0, R1, R2, R3, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r5;
} call_rfu_drawJoinCodeHeader_result;
/* register form: generated wrapper: rfu_drawJoinCodeHeader has no typed C interface yet */
static inline call_rfu_drawJoinCodeHeader_result call_rfu_drawJoinCodeHeader(u32 r5) {
    R5 = r5;
    GUEST_CALL(rfu_drawJoinCodeHeader);
    return (call_rfu_drawJoinCodeHeader_result){R5};
}

typedef struct {
    u32 r2, r3, r5, r6;
} call_rfu_drawConnectedPlayerRow_803A1D8_result;
/* register form: generated wrapper: rfu_drawConnectedPlayerRow_803A1D8 has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerRow_803A1D8_result call_rfu_drawConnectedPlayerRow_803A1D8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(rfu_drawConnectedPlayerRow_803A1D8);
    return (call_rfu_drawConnectedPlayerRow_803A1D8_result){R2, R3, R5, R6};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result_battle_stepFrame;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_stepFrame
call_entity_runAllUpdateHandlers_80465BC_battle_stepFrame(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_stepFrame){R2, R3, R4,  R5,  R6, R7,
                                                                              R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_updateEStructSprites_80465F8_result_battle_stepFrame;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_stepFrame
call_battle_updateEStructSprites_80465F8_battle_stepFrame(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_stepFrame){
        R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_stepFrame: 0803A1B0-0803A1D8 THUMB, bn6f asm03_1_1.s:3130
 * Per frame: if the object's phase byte (+0x18) is set, run the transition phase.
 * If that reports done (Z set), stop there. Otherwise draw the join-code header,
 * draw the four connected-player rows, then run the entity and sprite updates.
 * The toolkit (r10) is not passed; it is pinned to A_eToolkit.
 *
 * Flags: the adapter does not write N/Z/C/V. The last callee (battle_updateEStructSprites,
 * or battle_dispatchTransitionPhase on the early exit) leaves its flags in place, as the
 * original's final pop does. No SET_FLAGS_* form can encode arbitrary N/Z/C/V.
 * r6 is saved on entry and restored on the single return path, as the original does.
 */

void battle_stepFrame_body(u32 menu_address) {
    u32 obj = menu_address;

    /* Phase byte at +0x18: when set, run the transition phase first. */
    if (LD8(obj + 0x18) != 0) {
        call_battle_dispatchTransitionPhase_803A2A4_result phase = call_battle_dispatchTransitionPhase_803A2A4(obj);
        if (phase.z) {
            /* Transition still running: this frame ends here. */
            return;
        }
        obj = phase.r5;
    }

    /* Draw the join-code header, then the four connected-player rows. */
    obj = call_rfu_drawJoinCodeHeader(obj).r5;

    u32 row = 0;
    do {
        call_rfu_drawConnectedPlayerRow_803A1D8_result row_result = call_rfu_drawConnectedPlayerRow_803A1D8(obj, row);
        obj = row_result.r5;
        row = row_result.r6 + 1;
    } while ((s32)row < 4);

    /* Entity updates, then sprite updates. */
    call_entity_runAllUpdateHandlers_80465BC_battle_stepFrame();
    call_battle_updateEStructSprites_80465F8_battle_stepFrame();
}

Next battle_stepFrame(void) {
    u32 entry_r6 = R6;
    battle_stepFrame_body(R5);
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_drawConnectedPlayerRow_803A1D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TablePair get_table_addresses(void);
typedef struct {
    u32 first_table;
    u32 second_table;
} call_sub_803C458_result;
/* generated wrapper: rfu_getByteTables_803C458 calls its typed function get_table_addresses directly (C values, no guest registers) */
static inline call_sub_803C458_result call_sub_803C458(void) {
    TablePair result = get_table_addresses();
    return (call_sub_803C458_result){result.first_table, result.second_table};
}

void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr);

void set_row_style_flag(u32 row_bit, u32 clear_mode);
/* generated wrapper: submenu_setRowStyleFlag calls its typed function set_row_style_flag directly (C values, no guest registers) */
static inline void call_submenu_setRowStyleFlag_rfu_drawConnectedPlayerRow_803A1D8(u32 row_bit, u32 clear_mode) {
    set_row_style_flag(row_bit, clear_mode);
}

/* Draw one connected player's row: a glyph string on the left, a second
 * glyph string on the right, then update the row's style flag.
 * player: the player's connection record (the two strings' lengths at +0x24 and +0x26).
 * row: the row index on screen. */
enum {
    PLAYER_ROW_ORIGIN_Y = 0x23,
    PLAYER_ROW_STRIDE = 0x20,
    LEFT_COLUMN_X = 0x27,
    RIGHT_COLUMN_X = 0x7B,
    LEFT_COLUMN_PALETTE = 6,
    RIGHT_COLUMN_PALETTE = 7
};

void draw_connected_player_row(Rec_draw_connected_player_row_player *player, u32 row) {
    call_sub_803C458_result texts = call_sub_803C458();
    u32 row_y = PLAYER_ROW_ORIGIN_Y + PLAYER_ROW_STRIDE * row;

    /* Left column: the first table is the text, limited to the player's first length. */
    draw_glyph_string(LEFT_COLUMN_X, row_y, LEFT_COLUMN_PALETTE, texts.first_table, player->unk_24, (uintptr_t)player,
                      row, texts.second_table, 0);

    /* Right column: the second table is the text, limited to the player's second length. */
    draw_glyph_string(RIGHT_COLUMN_X, row_y, RIGHT_COLUMN_PALETTE, texts.second_table, player->unk_26,
                      (uintptr_t)player, row, texts.second_table, 0);

    call_submenu_setRowStyleFlag_rfu_drawConnectedPlayerRow_803A1D8(row, 0);
}

/* The text position left behind by the row: an empty right column never
 * advances it, so it stays at the start of the right column's text. */
static u32 row_end_text_position(const Rec_draw_connected_player_row_player *player, u32 drawn_position) {
    if (player->unk_26 == 0) {
        return call_sub_803C458().second_table;
    }
    return drawn_position;
}

/* rfu_drawConnectedPlayerRow_803A1D8: r5 = player record, r6 = row index.
 * The original pushes and pops r4, so r4 is restored to its entry value. */
Next rfu_drawConnectedPlayerRow_803A1D8(void) {
    u32 saved_r4 = R4;
    draw_connected_player_row(G(Rec_draw_connected_player_row_player, R5), R6);
    R2 = A_eS200A290; /* what the call leaves there */
    R3 = row_end_text_position(G(Rec_draw_connected_player_row_player, R5), R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_drawJoinCodeHeader ── */
u32 run_leaf_unless_jumptable_18(void);
/* generated wrapper: rfu_call8049D7CUnlessMainIndex18_803C418 calls its typed function run_leaf_unless_jumptable_18 directly (C values, no guest registers) */
static inline u32 call_sub_803C418(void) {
    return run_leaf_unless_jumptable_18();
}

SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 entry_r5, u32 entry_r6);
/* generated wrapper: sprite_drawFiveDigitNumber_803B9C0 calls its typed function draw_bcd_number directly (C values, no guest registers) */
static inline void call_sub_803B9C0_rfu_drawJoinCodeHeader(u32 posHi, u32 posLo, u32 tileHi, u32 value) {
    draw_bcd_number(posHi, posLo, tileHi, value, 0, 0);
}

void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr);

enum {
    TITLE_X = 0x43,
    TITLE_Y = 2,
    TITLE_PALETTE = 0xA,
    CODE_NUMBER_X = 0x1A,
    CODE_NUMBER_Y = 7,
    CODE_NUMBER_TILE_HIGH = 4
};

/* The header block as this function uses it: the title string lies past the end of the header record. */
typedef struct {
    u8 pad_00[0xF0];
    u8 text[];
} JoinCodeTitle;

/* Draws the "join code" header: the title glyph string held in the block at
 * `base` (limited to the block's character count), then the join code number
 * below the call that fetches it. Returns base unchanged. */
Rec_draw_join_code_header_base *draw_join_code_header(Rec_draw_join_code_header_base *base) {
    const JoinCodeTitle *title = (const JoinCodeTitle *)base;
    u16 title_max_chars = base->unk_24;

    draw_glyph_string(TITLE_X, TITLE_Y, TITLE_PALETTE, (uintptr_t)title->text, title_max_chars, (uintptr_t)base, 0, 0,
                      0);

    u32 join_code = call_sub_803C418();
    call_sub_803B9C0_rfu_drawJoinCodeHeader(CODE_NUMBER_X, CODE_NUMBER_Y, CODE_NUMBER_TILE_HIGH, join_code);
    return base;
}

/* rfu_drawJoinCodeHeader(r5 = base) -> r5 (unchanged); r4, r6 and r7 are restored as the original's pop does. */
Next rfu_drawJoinCodeHeader(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)draw_join_code_header(G(Rec_draw_join_code_header_base, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_setRowStyleFlag ── */
void clear_status_flags(u32 mask);
u32 set_status_bits(u32 bits);

enum {
    SHIFT_OUT_AMOUNT = 32 /* shifting a word by this much or more leaves nothing */
};

/* Left shift by a variable amount: only the low byte of the amount is used,
 * and shifts of 32 or more give 0. */
static u32 lsl_by_register(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= SHIFT_OUT_AMOUNT) {
        return 0;
    }
    return value << amount;
}

/* Set or clear one row-style bit of the menu status flags, selected by 'row_bit'.
 * A 'clear_mode' of zero clears the bit; any other value sets it. */
void set_row_style_flag(u32 row_bit, u32 clear_mode) {
    u32 flag_mask = lsl_by_register(1, row_bit);

    if (clear_mode == 0) {
        clear_status_flags(flag_mask);
    } else {
        set_status_bits(flag_mask);
    }
}

/* submenu_setRowStyleFlag: 0803A238-0803A252 THUMB, bn6f asm03_1_1.s:3210
 * r0 = row bit number, r1 = clear-mode selector. Output r2 = the status struct's address. */
Next submenu_setRowStyleFlag(void) {
    set_row_style_flag(R0, R1);
    R2 = A_eS200A290;
    RETURN_TO_CALLER();
}

/* ── rfu_setByte18ClearByte2_803A252 ── */
/* Mark an object as flagged (byte +0x18 = 1) and clear its byte at +2. */
void mark_object_flagged_clear_byte2(Rec_mark_object_flagged_clear_byte2_object *object) {
    object->unk_18 = 1;
    object->unk_02 = 0;
}

/* rfu_setByte18ClearByte2_803A252(r5 = object) */
Next rfu_setByte18ClearByte2_803A252(void) {
    mark_object_flagged_clear_byte2(G(Rec_mark_object_flagged_clear_byte2_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_transitionResetScreenLayers_803A25C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_803A25C(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

void blit_tile_table_entry(u32 index);

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline u32 call_CopyByEightWords_sub_803A25C(u32 src, u32 dest, u32 size) {
    return copy_by_eight_words_CopyByEightWords(src, dest, size, 0).size;
}

enum {
    RESET_LCD_CONTROL = 0x1F40,  /* all four BG layers and sprites on, 1D sprite tile mapping */
    FIRST_RELOAD_TILE_ENTRY = 4, /* BG tile table entries blitted by the reset */
    SECOND_RELOAD_TILE_ENTRY = 5,
    TILE_DATA_COPY_SIZE = 0x20 /* bytes of tile data copied into the work area */
};

/* Reset the render state and reload the tile data for one owner object.
 * Clears the owner's flag byte, resets the LCD control, terminates two
 * GFX animations, blits two BG tile table entries, zeroes two render-info
 * halfwords, and copies the tile data into the work area.
 * Returns the size value left by the copy. */
u32 reset_render_and_reload_tiles(Rec_reset_render_and_reload_tiles_owner *owner) {
    owner->unk_18 = 0;

    call_SetRenderInfoLCDControl_sub_803A25C(RESET_LCD_CONTROL);

    call_TerminateGFXAnim(0);
    call_TerminateGFXAnim(1);

    blit_tile_table_entry(FIRST_RELOAD_TILE_ENTRY);
    blit_tile_table_entry(SECOND_RELOAD_TILE_ENTRY);

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollXAlt = 0;
    renderInfo->BG2ScrollX = 0;

    return call_CopyByEightWords_sub_803A25C(A_byte_87E672C, A_unk_3001AE0, TILE_DATA_COPY_SIZE);
}

/* battle_transitionResetScreenLayers_803A25C: r5 = owner object -> r2 = size value left by the copy.
 * The tile blit can change r4 and r5, so they are put back as the original's pop does. */
Next battle_transitionResetScreenLayers_803A25C(void) {
    u32 saved_r4 = R4;
    u32 owner = R5;
    R2 = reset_render_and_reload_tiles(G(Rec_reset_render_and_reload_tiles_owner, owner));
    R4 = saved_r4;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchTransitionPhase_803A2A4 ── */
/* Dispatches the battle's split-screen transition to the handler of its current phase.
 * The phase byte of the transition state is a byte offset into the handler table. */

enum {
    PHASE_WAIT_THEN_SETUP_WIPE = 0,
    PHASE_SCREEN_WIPE = 4,
    PHASE_TIMER = 8,
    PHASE_SPLIT_SCROLL_INTRO = 12,
    PHASE_SPLIT_SCROLL_DRAW = 16
};

void chatbox_wait_then_setup_wipe_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                  u32 *queue_word);
ScreenWipeStepResult run_screen_wipe_step_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in,
                                                          u32 *queue_word);
TimerTransitionStep step_timer_transition(Rec_draw_split_strip_scroll_obj *object, u32 sound_param);
BgRowWrite run_split_scroll_intro_step(Rec_draw_split_strip_scroll_obj *task);
SplitScreenFrame draw_split_screen_frame(SubMenu *submenu);

/* Run the handler for the current transition phase and return its result.
 * layer_offset and src_end are set by the phase handlers that draw; waiting leaves its queue word in src_end. */
u32 dispatch_transition_phase(SubMenu *state, u32 *layer_offset, u32 *src_end) {
    u32 result = 0;

    switch (state->JumpOffset02) {
    case PHASE_WAIT_THEN_SETUP_WIPE:
        chatbox_wait_then_setup_wipe_with_queue_word((Rec_chatbox_wait_step_update_entities_chatbox *)state, src_end);
        result = 1;
        break;
    case PHASE_SCREEN_WIPE:
        ScreenWipeStepResult step_result =
            run_screen_wipe_step_with_queue_word((Rec_chatbox_wait_step_update_entities_chatbox *)state, src_end);
        *src_end = ((*src_end) & step_result.keptMask) | step_result.srcEnd;
        *layer_offset = ((*layer_offset) & step_result.keptMask) | step_result.layerOffset;
        result = 0;
        break;
    case PHASE_TIMER:
        TimerTransitionStep transition_step = step_timer_transition((Rec_draw_split_strip_scroll_obj *)state, 0);
        *src_end = transition_step.srcEnd;
        *layer_offset = transition_step.layerOffset;
        result = transition_step.status;
        break;
    case PHASE_SPLIT_SCROLL_INTRO:
        BgRowWrite row_write = run_split_scroll_intro_step((Rec_draw_split_strip_scroll_obj *)state);
        *src_end = row_write.srcEnd;
        *layer_offset = row_write.layerOffset;
        result = 0;
        break;
    case PHASE_SPLIT_SCROLL_DRAW:
        SplitScreenFrame screen_frame = draw_split_screen_frame(state);
        *src_end = screen_frame.valueSprite.order;
        *layer_offset = screen_frame.valueSprite.layer;
        result = 0;
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* battle_dispatchTransitionPhase_803A2A4: r5 = transition state; returns handler result in r0. */
Next battle_dispatchTransitionPhase_803A2A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = dispatch_transition_phase(G(SubMenu, saved_r5), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_waitFlagThenSetupWipe_803A2CC ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

void chatbox_wait_step_update_entities_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word);
/* generated wrapper: chatbox_waitStepUpdateEntities calls its typed function chatbox_wait_step_update_entities directly (C values, no guest registers) */
static inline void call_chatbox_waitStepUpdateEntities_chatbox_waitFlagThenSetupWipe_803A2CC(
    Rec_chatbox_wait_step_update_entities_chatbox *chatbox, u32 *queue_word) {
    chatbox_wait_step_update_entities_with_queue_word(chatbox, queue_word);
}

enum {
    CHATBOX_WAIT_FLAG_chatbox_waitFlagThenSetupWipe_803A2CC = 0x80, /* chatbox event flag this step tests */
    WIPE_LCD_CONTROL = 0x7F40,                                      /* display control value used for the wipe */
    WIPE_WIN0_LEFT = 0,
    WIPE_WIN0_RIGHT = 0xF0,
    WIPE_WIN0_TOP = 0,
    WIPE_WIN0_BOTTOM = 0xF0,
    WIPE_WIN1_LEFT = 0,
    WIPE_WIN1_RIGHT = 0x61,
    WIPE_WIN1_TOP = 0x40,
    WIPE_WIN1_BOTTOM = 0xA1,
    WIPE_WINDOW_INSIDE_LAYERS = 0x1F,
    WIPE_OUTSIDE_WINDOW_LAYERS = 0x11,
    CHATBOX_STATE_WIPE_STARTED = 4
};

/* Horizontal window edges at the start of the wipe block, layout as this function uses it. */
typedef struct {
    u8 Win0Right;
    u8 Win0Left;
    u8 pad_02[2];
    u8 Win1Right;
    u8 Win1Left;
} WipeWindowEdges;

/* Chatbox wait-then-wipe step. When the chatbox event flag is clear, set the LCD control,
 * write the window parameters of the wipe, load the wipe animation, copy the palette word
 * and move the chatbox to its next state. Every call then runs one wait/update step. */
void chatbox_wait_then_setup_wipe_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                  u32 *queue_word) {
    if (chatbox_mask_eFlags(CHATBOX_WAIT_FLAG_chatbox_waitFlagThenSetupWipe_803A2CC) == 0) {
        set_render_info_lcd_control_SetRenderInfoLCDControl(WIPE_LCD_CONTROL);

        S200F3A0 *wipe = eToolkit.Unk200f3a0_Ptr;
        WipeWindowEdges *edges = (WipeWindowEdges *)wipe;
        edges->Win0Left = WIPE_WIN0_LEFT;
        edges->Win1Left = WIPE_WIN1_LEFT;
        edges->Win0Right = WIPE_WIN0_RIGHT;
        edges->Win1Right = WIPE_WIN1_RIGHT;
        wipe->Unk_03 = WIPE_WIN0_TOP;
        wipe->Win1Top = WIPE_WIN1_TOP;
        wipe->Unk_02 = WIPE_WIN0_BOTTOM;
        wipe->Win1Bottom = WIPE_WIN1_BOTTOM;
        wipe->Window0InsideLayers = WIPE_WINDOW_INSIDE_LAYERS;
        wipe->Win1InsideLayers = WIPE_WINDOW_INSIDE_LAYERS;
        wipe->OutsideWindowLayers = WIPE_OUTSIDE_WINDOW_LAYERS;

        /* wipe animation script in ROM; no typed global is declared for it */
        load_gfx_anim(byte_80392A8);

        u16 paletteWord = word_87E672E;
        palette_3001960 = paletteWord;

        chatbox->unk_02 = CHATBOX_STATE_WIPE_STARTED;
    }

    call_chatbox_waitStepUpdateEntities_chatbox_waitFlagThenSetupWipe_803A2CC(chatbox, queue_word);
}

/* The same for callers that do not need queue_word. */
void chatbox_wait_then_setup_wipe(Rec_chatbox_wait_step_update_entities_chatbox *chatbox) {
    u32 queue_word = 0;
    chatbox_wait_then_setup_wipe_with_queue_word(chatbox, &queue_word);
}

/* chatbox_waitFlagThenSetupWipe_803A2CC: always returns 1. */
Next chatbox_waitFlagThenSetupWipe_803A2CC(void) {
    chatbox_wait_then_setup_wipe_with_queue_word(G(Rec_chatbox_wait_step_update_entities_chatbox, R5), &R3);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_screenWipeStep ── */
void chatbox_wait_step_update_entities_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word);
/* generated wrapper: chatbox_waitStepUpdateEntities calls its typed function chatbox_wait_step_update_entities directly (C values, no guest registers) */
static inline void call_chatbox_waitStepUpdateEntities(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word) {
    chatbox_wait_step_update_entities_with_queue_word(chatbox, queue_word);
}

BgCopyResult blit_table_entry_tiles(u32 index);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
BgRowWrite draw_split_strip_scroll(SubMenu *obj);

enum {
    WINDOW_EDGE_STEP = 0x30, /* how far each window edge moves per frame */
    WIPE_END_EDGE = 0x71,    /* window 1 bottom edge value that ends the wipe */
    WIPE_TILE_TABLE_ENTRY = 6,
    WIPE_FIRST_BACKGROUND = 2,
    WIPE_SECOND_BACKGROUND = 3,
    WIPE_WIDTH_TILES = 30,
    WIPE_HEIGHT_TILES = 20,
    POST_WIPE_UNK_1A = 15,
    POST_WIPE_JUMP_OFFSET = 8 /* menu step that follows the wipe */
};

/* layout as this function uses it: the window 0 vertical edges in the toolkit's window block */
typedef struct {
    u8 pad_00[4];
    u8 Win0Bottom;
    u8 Win0Top;
} ScreenWipeWindow0Edges;

/* What the step leaves for its caller besides the memory writes. */

/* Advance the screen-wipe effect by one step: the window edges move in opposite
 * directions. When the window 1 bottom edge lands on its end value the wipe is
 * finished: blit the final tiles, fill both backgrounds, draw the split scroll
 * strips and reset the menu's wipe fields. Otherwise run the normal wait-step
 * update.
 * queue_word is set by the last of these calls: draw_split_strip_scroll, chatbox_wait_step_update_entities; it stays as it is when there is none. */
ScreenWipeStepResult run_screen_wipe_step_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in,
                                                          u32 *queue_word) {
    ScreenWipeStepResult result = {~0u, 0, 0, true, false, false};
    S200F3A0 *wipe = eToolkit.Unk200f3a0_Ptr;
    ScreenWipeWindow0Edges *window0 = (ScreenWipeWindow0Edges *)eToolkit.Unk200f3a0_Ptr;

    window0->Win0Top += WINDOW_EDGE_STEP;
    window0->Win0Bottom -= WINDOW_EDGE_STEP;
    wipe->Win1Top += WINDOW_EDGE_STEP;
    u32 bottomEdge = wipe->Win1Bottom - WINDOW_EDGE_STEP; /* compared before truncation to a byte */
    wipe->Win1Bottom = bottomEdge;

    if (bottomEdge == WIPE_END_EDGE) {
        SubMenu *menu = (SubMenu *)chatbox_in;

        blit_table_entry_tiles(WIPE_TILE_TABLE_ENTRY);
        fill_background_rect(0, 0, WIPE_FIRST_BACKGROUND, 0, WIPE_WIDTH_TILES, WIPE_HEIGHT_TILES);
        fill_background_rect(0, 0, WIPE_SECOND_BACKGROUND, 0, WIPE_WIDTH_TILES, WIPE_HEIGHT_TILES);
        BgRowWrite lastWrite = draw_split_strip_scroll(menu);
        *queue_word = lastWrite.srcEnd;

        ((Rec_draw_split_strip_scroll_obj *)menu)->unk_19 = 0;
        menu->MenuFlags = 0;
        menu->Unk_1a = POST_WIPE_UNK_1A;
        menu->JumpOffset02 = POST_WIPE_JUMP_OFFSET;

        result.keptMask = 0;
        result.layerOffset = lastWrite.layerOffset;
        result.srcEnd = lastWrite.srcEnd;
        result.keptFlags = false;
        result.carry = true; /* the strip loop ends on an equal compare */
    } else {
        call_chatbox_waitStepUpdateEntities(chatbox_in, queue_word);
    }
    return result;
}

/* The same for callers that do not need queue_word. */
ScreenWipeStepResult run_screen_wipe_step(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in) {
    u32 queue_word = 0;
    return run_screen_wipe_step_with_queue_word(chatbox_in, &queue_word);
}

void advance_screen_wipe_step(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in) {
    u32 queue_word = 0;
    run_screen_wipe_step_with_queue_word(chatbox_in, &queue_word);
}

/* chatbox_screenWipeStep(r5 = chatbox) -> r0 = 0. */
Next chatbox_screenWipeStep(void) {
    ScreenWipeStepResult result =
        run_screen_wipe_step_with_queue_word(G(Rec_chatbox_wait_step_update_entities_chatbox, R5), &R3);
    R0 = 0;
    R2 = (R2 & result.keptMask) | result.layerOffset;
    R3 = (R3 & result.keptMask) | result.srcEnd;
    cpu.c = (CARRY_FLAG() & result.keptFlags) | result.carry;
    cpu.v = (OVERFLOW_FLAG() & result.keptFlags) | result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_timerTransition ── */
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BgRowWrite draw_split_strip_scroll(SubMenu *obj);

enum { TRANSITION_SOUND = 0xB7, STATE_TIMER_EXPIRED = 0x0C };

/* object_timerTransition: 0803A39C-0803A3C4
 * Counts the object's transition timer down by one. When the timer is already
 * at zero or has just reached zero, it loads the transition animation script,
 * plays the transition sound and moves the object to its timer-expired state.
 * Then it updates the split-strip scroll. */
TimerTransitionStep step_timer_transition(Rec_draw_split_strip_scroll_obj *object, u32 sound_param) {
    s32 timer = object->unk_1A - 1;
    object->unk_1A = timer;

    if (timer <= 0) {
        load_gfx_anim(byte_80392D8);
        play_sound_effect(TRANSITION_SOUND, sound_param);
        object->unk_02 = STATE_TIMER_EXPIRED;
    }

    BgRowWrite lastWrite = draw_split_strip_scroll((SubMenu *)object);
    return (TimerTransitionStep){0, lastWrite.layerOffset, lastWrite.srcEnd};
}

/* The same step for C callers, which have no sound parameter to hand on. Returns 0. */
u32 update_timer_transition(Rec_draw_split_strip_scroll_obj *object) {
    return step_timer_transition(object, 0).status;
}

Next object_timerTransition(void) {
    TimerTransitionStep step = step_timer_transition(G(Rec_draw_split_strip_scroll_obj, R5), R9);
    R0 = step.status;
    R2 = step.layerOffset;
    R3 = step.srcEnd;
    RETURN_TO_CALLER();
}

/* ── battle_splitScrollIntroStep_803A3C4 ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
BgRowWrite draw_split_strip_scroll(SubMenu *obj);

enum {
    SPLIT_SCROLL_SPEED = 8,            /* window edge movement per frame */
    SPLIT_SCROLL_END_BOTTOM = 0x91,    /* window 1 bottom edge at which the split is complete */
    SPLIT_SCROLL_LCD_CONTROL = 0x1F40, /* display control once the split is complete */
    PHASE_AFTER_SPLIT = 0x10           /* task phase offset that follows the split */
};

/* Window 0 edges in the toolkit's scroll record, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 Win0Bottom;
    u8 Win0Top;
} SplitScrollWindow0;

/* Move the two window strips apart, switch over to the next phase when they are fully open,
 * then draw the scrolling strips. */
BgRowWrite run_split_scroll_intro_step(Rec_draw_split_strip_scroll_obj *task) {
    SplitScrollWindow0 *window0 = (SplitScrollWindow0 *)eToolkit.Unk200f3a0_Ptr;
    S200F3A0 *scroll = eToolkit.Unk200f3a0_Ptr;

    window0->Win0Top -= SPLIT_SCROLL_SPEED;
    window0->Win0Bottom += SPLIT_SCROLL_SPEED;
    scroll->Win1Top -= SPLIT_SCROLL_SPEED;

    /* compared as the untruncated sum */
    u32 bottom = scroll->Win1Bottom + SPLIT_SCROLL_SPEED;
    scroll->Win1Bottom = bottom;

    if (bottom == SPLIT_SCROLL_END_BOTTOM) {
        set_render_info_lcd_control_SetRenderInfoLCDControl(SPLIT_SCROLL_LCD_CONTROL);
        /* the animation scripts are ROM data known only by their addresses */
        load_gfx_anim(off_8039308);
        load_gfx_anim(byte_8039350);
        task->unk_02 = PHASE_AFTER_SPLIT;
    }

    return draw_split_strip_scroll((SubMenu *)task);
}

/* Split-screen strip scroll step, called once per frame. Always returns 0. */
u32 step_split_strip_scroll(Rec_draw_split_strip_scroll_obj *task) {
    run_split_scroll_intro_step(task);
    return 0;
}

/* battle_splitScrollIntroStep_803A3C4(r5 = task) -> r0 = 0 */
Next battle_splitScrollIntroStep_803A3C4(void) {
    BgRowWrite last_write = run_split_scroll_intro_step(G(Rec_draw_split_strip_scroll_obj, R5));
    R0 = 0;
    R2 = last_write.layerOffset;
    R3 = last_write.srcEnd;
    RETURN_TO_CALLER();
}

/* ── battle_splitScrollDrawAndQueueOam_803A410 ── */
BgRowWrite draw_split_strip_scroll(SubMenu *obj);
SubMenu *scroll_background_columns(SubMenu *obj);
call_sprite_queueOamEntryAt_result draw_value_pair_and_queue_oam(Rec_draw_value_pair_and_queue_oam_object *object);

/* Draw one frame of the split screen: the scrolling strips, the background column
 * scroll, then the value pair and its OAM sprites. */
SplitScreenFrame draw_split_screen_frame(SubMenu *submenu) {
    SplitScreenFrame frame;

    draw_split_strip_scroll(submenu);
    frame.submenu = scroll_background_columns(submenu);
    frame.valueSprite = draw_value_pair_and_queue_oam((Rec_draw_value_pair_and_queue_oam_object *)frame.submenu);
    return frame;
}

/* Draw one split-screen frame and return the submenu's address. */
u32 battle_splitScrollDrawAndQueueOam(SubMenu *submenu) {
    return (uintptr_t)draw_split_screen_frame(submenu).submenu;
}

/* battle_splitScrollDrawAndQueueOam_803A410: draws one frame for the submenu; r0 = 0 on return.
 * r1-r3, carry and overflow are those of the value sprite drawing; r4-r7 are kept. */
Next battle_splitScrollDrawAndQueueOam_803A410(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SplitScreenFrame frame = draw_split_screen_frame(G(SubMenu, R5));
    R0 = 0;
    R1 = frame.valueSprite.attr2, R2 = frame.valueSprite.layer, R3 = frame.valueSprite.order;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    cpu.c = frame.valueSprite.carry, cpu.v = frame.valueSprite.overflow;
    RETURN_TO_CALLER();
}

/* ── drawSplitStripScroll ── */
BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count);

enum {
    SPLIT_STRIP_ROWS = 4,     /* each strip is four BG tile rows */
    SPLIT_ROW_STRIDE = 0x40,  /* bytes per row in a tile-ID buffer */
    SPLIT_ROW_WIDTH = 0x20,   /* tiles per row */
    UPPER_STRIP_BG_ROW = 4,   /* first BG map row of the upper strip */
    LOWER_STRIP_BG_ROW = 0xC, /* first BG map row of the lower strip */
};

/* Layout as this function uses it: a byte counter that ticks down once per call. */
typedef struct {
    u8 pad_00[0x19];
    u8 ScrollCounter;
} SplitScrollRecord;

/* Redraws four BG rows of one strip from a tile-ID buffer. Each row starts at the
 * scroll counter's column (or its mirror image, row width - counter, when `mirrored`).
 * Returns what the last row write reported. */
static BgRowWrite draw_strip_rows(SubMenu *obj, u32 firstBgRow, const u8 *buffer, bool mirrored) {
    SplitScrollRecord *scroll = (SplitScrollRecord *)obj;
    BgRowWrite lastWrite = {0};

    for (u32 row = 0; row < SPLIT_STRIP_ROWS; row++) {
        u32 counter = scroll->ScrollCounter;
        u32 startColumn = mirrored ? SPLIT_ROW_WIDTH - counter : counter;
        lastWrite = bg_write_tile_row(startColumn, firstBgRow + row, 1, (u16 *)(buffer + row * SPLIT_ROW_STRIDE),
                                      SPLIT_ROW_WIDTH);
    }
    return lastWrite;
}

/* Tick the scroll counter down, then redraw the upper strip (straight) and
 * the lower strip (mirrored, scrolling the other way).
 * Returns what the last row write of the lower strip reported. */
BgRowWrite draw_split_strip_scroll(SubMenu *obj) {
    SplitScrollRecord *scroll = (SplitScrollRecord *)obj;

    scroll->ScrollCounter--;
    draw_strip_rows(obj, UPPER_STRIP_BG_ROW, (const u8 *)split_scroll_upper_tiles, false);
    return draw_strip_rows(obj, LOWER_STRIP_BG_ROW, (const u8 *)split_scroll_lower_tiles, true);
}

Next drawSplitStripScroll(void) {
    BgRowWrite lastWrite = draw_split_strip_scroll(G(SubMenu, R5));
    R2 = lastWrite.layerOffset;
    R3 = lastWrite.srcEnd;
    RETURN_TO_CALLER();
}

/* ── battle_stepScrollAndCopyTwoTileRects_803A470 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    STRIP_SCROLL_STEP = 12,
    STRIP_SCROLL_END = 0x78,
    STRIP_SCROLL_START = 0x70, /* the strips' width: at scroll 0 they are off the screen */
    STRIP_TILE_PIXELS = 8,
    STRIP_TILE_WIDTH = 14,
    STRIP_TILE_HEIGHT = 4,
    LEFT_STRIP_ROW = 4,
    LEFT_STRIP_BLOCK = 2,
    RIGHT_STRIP_ROW = 12,
    RIGHT_STRIP_BLOCK = 3,
    RIGHT_STRIP_OFFSET = 0x90
};

/* The object that slides the strips; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1B];
    u8 Scroll;
} SlidingStripsObject;

/* The scroll register value that shows the part of a tile that pixel position x leaves over. */
static u32 fine_strip_scroll(u32 x) {
    return STRIP_TILE_PIXELS - x % STRIP_TILE_PIXELS;
}

/* Slide the two tile strips further into the screen: the first from the left, the second from
 * the right. Each gets a whole tile column and a fine scroll. Returns the object. */
SubMenu *scroll_background_columns(SubMenu *obj) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    SlidingStripsObject *strips = (SlidingStripsObject *)obj;
    s32 scroll = strips->Scroll + STRIP_SCROLL_STEP;
    if (scroll > STRIP_SCROLL_END) {
        scroll = STRIP_SCROLL_END;
    }
    strips->Scroll = scroll;

    /* the strips' tile maps were built in the two buffers */
    render_info->BG1ScrollXAlt = fine_strip_scroll(scroll);
    copy_background_tile_block((scroll - STRIP_SCROLL_START) >> 3, LEFT_STRIP_ROW, LEFT_STRIP_BLOCK,
                               (u16 *)(uintptr_t)A_reqBBS_requestInfo_textOffsets, STRIP_TILE_WIDTH, STRIP_TILE_HEIGHT);

    s32 right_x = STRIP_SCROLL_START - scroll + RIGHT_STRIP_OFFSET;
    render_info->BG2ScrollX = fine_strip_scroll(right_x);
    copy_background_tile_block(right_x >> 3, RIGHT_STRIP_ROW, RIGHT_STRIP_BLOCK, (u16 *)(uintptr_t)A_unk_2029E04,
                               STRIP_TILE_WIDTH, STRIP_TILE_HEIGHT);
    return obj;
}

/* battle_stepScrollAndCopyTwoTileRects_803A470(r5 = object); r4 to r7 are kept */
Next battle_stepScrollAndCopyTwoTileRects_803A470(void) {
    scroll_background_columns(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_drawValuePairAndQueueOam ── */
u32 run_leaf_unless_jumptable_18(void);
u32 read_u16_le_at_offset_0B(Rec_read_u16_le_at_offset_0B_base *base);
void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr);
QueuedIcon queue_oam_entry_at(u32 x, u32 y, u32 digit_tile_hi, u32 number, u32 saved_first, u32 saved_second);

enum {
    FIRST_TEXT_X = 8,
    FIRST_TEXT_Y = 0x13,
    SECOND_TEXT_X = 0xA8,
    SECOND_TEXT_Y = 0x83,
    TEXT_PALETTE = 6,
    FIRST_ICON_X = 0x58,
    FIRST_ICON_Y = 0x18,
    SECOND_ICON_X = 0x80,
    SECOND_ICON_Y = 0x88,
    ICON_DIGIT_TILE_HI = 4,
    FIRST_TEXT_SIZE = 0x20,
    SECOND_TEXT_SIZE = 0x10
};

/* The submenu's readout buffers; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xF0];
    u8 FirstText[FIRST_TEXT_SIZE];
    u8 SecondText[SECOND_TEXT_SIZE];
    Rec_read_u16_le_at_offset_0B_base SecondNumber;
} SubMenuReadout;

/* Draws the two text readouts of the submenu and queues an icon with a number for each.
 * The object's halfword unk_24 limits the characters drawn per string.
 * The saved values are the ones the callees keep in their stack frames. */
static call_sprite_queueOamEntryAt_result draw_readouts(Rec_draw_value_pair_and_queue_oam_object *object,
                                                        u32 saved_second, u32 return_address) {
    SubMenuReadout *readout = (SubMenuReadout *)object;
    u32 object_address = (uintptr_t)object;

    /* First readout and its icon. The third saved value of this draw is stack scratch
     * that the second draw overwrites. */
    draw_glyph_string(FIRST_TEXT_X, FIRST_TEXT_Y, TEXT_PALETTE, (uintptr_t)readout->FirstText, object->unk_24,
                      object_address, saved_second, 0, return_address);
    u32 first_number = run_leaf_unless_jumptable_18();
    queue_oam_entry_at(FIRST_ICON_X, FIRST_ICON_Y, ICON_DIGIT_TILE_HI, first_number, object_address, saved_second);

    /* Second readout and its icon. */
    u32 second_text = (uintptr_t)readout->SecondText;
    draw_glyph_string(SECOND_TEXT_X, SECOND_TEXT_Y, TEXT_PALETTE, second_text, object->unk_24, object_address,
                      saved_second, second_text, return_address);
    u32 second_number = read_u16_le_at_offset_0B(&readout->SecondNumber);
    QueuedIcon icon = queue_oam_entry_at(SECOND_ICON_X, SECOND_ICON_Y, ICON_DIGIT_TILE_HI, second_number,
                                         object_address, saved_second);

    /* The carry and overflow flags stay as the last queue call left them; it does not report them. */
    return (call_sprite_queueOamEntryAt_result){icon.attr2, icon.layer, icon.order, object_address, false, false};
}

call_sprite_queueOamEntryAt_result draw_value_pair_and_queue_oam(Rec_draw_value_pair_and_queue_oam_object *object) {
    return draw_readouts(object, 0, 0);
}

/* The original pushes and pops r4, so the entry value is restored on return. */
Next sprite_drawValuePairAndQueueOam(void) {
    u32 saved_r4 = R4;
    call_sprite_queueOamEntryAt_result last = draw_readouts(G(Rec_draw_value_pair_and_queue_oam_object, R5), R6, LR);
    R2 = last.layer;
    R3 = last.order;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_pollLinkStepAndStoreValue_803A524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3, r7, r10;
} call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524
call_dispatch_803C620_rfu_pollLinkStepAndStoreValue_803A524(void) {
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524){R0, R1, R3, R7, R10};
}

void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_pollLinkStepAndStoreValue_803A524(void) {
    set_rfu_state_ended();
}

void init_link_hardware(void);
/* generated wrapper: rfu_initLinkSession_8147F98 calls its typed function init_link_hardware directly (C values, no guest registers) */
static inline void call_sub_8147F98(void) {
    init_link_hardware();
}

/* Poll the RFU link step. When dispatch reports a valid step (no error and a
 * nonzero value), end the RFU state, store the step's table byte at out+1,
 * and return 1. Otherwise return 0. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static u32 poll_link_step_and_store_value_inner(Rec_poll_link_step_and_store_value_r5 *r5) {
    call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524 dispatch =
        call_dispatch_803C620_rfu_pollLinkStepAndStoreValue_803A524();
    u32 step = dispatch.r0;

    if (dispatch.r1 != 0 || step == 0) {
        call_sub_8147F98();
        return 0;
    }

    call_rfu_setStateEnded_rfu_pollLinkStepAndStoreValue_803A524();
    u32 table_value = dword_803A554[step];
    r5->unk_01 = table_value;
    call_sub_8147F98();
    return 1;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 poll_link_step_and_store_value(u32 r4, Rec_poll_link_step_and_store_value_r5 *r5) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R4 = r4;
    u32 closed_result = poll_link_step_and_store_value_inner(r5);
    R4 = kept_r4;
    return closed_result;
}

/* rfu_pollLinkStepAndStoreValue_803A524: r0 = result (1 or 0); r4..r7 are restored by the original's pop. */
Next rfu_pollLinkStepAndStoreValue_803A524(void) {
    R0 = poll_link_step_and_store_value(R4, G(Rec_poll_link_step_and_store_value_r5, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── t3_runStateHandler ── */
LinkStateResult step_link_state(void);
void set_rfu_state_ended(void);
void set_rfu_state_after_request(void);
u32 rfu_tick_connection_word(void);

/* Run one step of the link and tick the connection. When the link step reports a request, end the
 * link state and send the menu to the step for that request.
 * sound_param is the word the connection tick leaves for the next sound the caller queues. */
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu) {
    LinkRequestStep step = {false, 0};
    LinkStateResult link = step_link_state();

    if (link.busy == FALSE && link.request != 0) {
        step.new_step = true;
        set_rfu_state_ended();
        switch (link.request) {
        case LINK_REQUEST_1:
            menu->JumpOffset01 = LINK_MENU_REQUEST_1;
            set_rfu_state_after_request();
            break;
        case LINK_REQUEST_2:
            menu->JumpOffset01 = LINK_MENU_REQUEST_2;
            break;
        }
    }
    step.sound_param = rfu_tick_connection_word();
    return step;
}

/* t3_runStateHandler: only the Z flag is read by its callers */
Next t3_runStateHandler(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = run_state_handler_t3_runStateHandler(G(SubMenu, R5)).new_step;
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t4_dispatchWaitStep ── */
void set_rfu_state_after_request(void);
LinkStateResult step_link_state(void);
FlagByteRead read_eS200BC50_flag_byte(void);
void rfu_tick_connection_context(void);

/* Advance the wait for the link by one frame. Returns true when the wait is over: the link step
 * is not busy and the link's flag byte is clear. Until then the connection is ticked. */
bool dispatch_wait_step(SubMenu *menu) {
    LinkStateResult link = step_link_state();

    if (link.busy == FALSE) {
        if (link.request == LINK_REQUEST_1) {
            menu->JumpOffset01 = LINK_MENU_REQUEST_1;
            set_rfu_state_after_request();
        } else if (read_eS200BC50_flag_byte().value == 0) {
            return true;
        }
    }
    rfu_tick_connection_context();
    return false;
}

/* t4_dispatchWaitStep() -> r0 = finished, flags */
Next t4_dispatchWaitStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = dispatch_wait_step(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkAndCheckFlagClear_803A5DC ── */
LinkStateResult step_link_state(void);
void rfu_tick_connection_context(void);

FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline bool call_test0x200bc50_0x5_813D60C_sub_803A5DC(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return result.value == 0;
}

/* Step the wireless link state machine, then check the link flag byte: while it is set,
 * also tick the RFU connection context. The result reports 1 when the flag byte is clear
 * (no tick), else 0, and hands the caller's working values back unchanged. */
connection_check_result_t check_connection_and_tick(u32 fade_params, u32 color_mask, u32 joypad_address, u32 key_mask,
                                                    u32 menu_step, u32 high_value_a, u32 high_value_b, u32 high_value_d,
                                                    u32 high_value_e) {
    step_link_state();

    if (call_test0x200bc50_0x5_813D60C_sub_803A5DC()) {
        connection_check_result_t ready = {1, color_mask, joypad_address, key_mask, menu_step};
        return ready;
    }

    rfu_tick_connection_context();

    connection_check_result_t ticked = {0, color_mask, joypad_address, key_mask, menu_step};
    return ticked;
}

/* rfu_stepLinkAndCheckFlagClear_803A5DC(r2, r4..r7, r8, r9, r11, r12) -> r0 = 1 if the test passed, else 0 */
Next rfu_stepLinkAndCheckFlagClear_803A5DC(void) {
    connection_check_result_t res = check_connection_and_tick(R2, R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = res.connection_ready;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── menu_tickScrollListInput_803A5F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_sub_803A5F4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

enum { LIST_ACTION_NONE = 0, LIST_ACTION_B = 1, LIST_ACTION_A = 2, LIST_ACTION_START = 3 };

/* joypad button bits */
#define LIST_KEY_A     0x01
#define LIST_KEY_B     0x02
#define LIST_KEY_START 0x08
#define LIST_KEY_UP    0x40
#define LIST_KEY_DOWN  0x80

#define LIST_VISIBLE_ROWS 4
#define LIST_BOTTOM_ROW   (LIST_VISIBLE_ROWS - 1)

typedef struct {
    u32 action;
    u32 soundParam; /* sound parameter as left behind for the caller */
} ListInputResult;

/* Cursor up: move up a row, or scroll up once already on the top row. */
static void list_cursor_up(Rec_list_cursor_down_list *list) {
    s32 row = list->unk_0E - 1;
    list->unk_0E = row;
    if (row >= 0) {
        return;
    }
    list->unk_0E = 0;

    s32 scroll = list->unk_0B - 1;
    list->unk_0B = scroll;
    if (scroll < 0) {
        list->unk_0B = 0;
    }
}

/* Cursor down: move down a row, or scroll down once already on the bottom row.
 * Returns the new sound parameter: unchanged unless the list tried to scroll,
 * in which case it is the scroll limit that was worked out. */
static u32 list_cursor_down(Rec_list_cursor_down_list *list, u32 soundParam) {
    s32 row = list->unk_0E + 1;
    list->unk_0E = row;
    if (row < LIST_VISIBLE_ROWS) {
        return soundParam;
    }

    list->unk_0E = LIST_BOTTOM_ROW;

    s32 scroll = list->unk_0B + 1;
    list->unk_0B = scroll;

    /* clamp so the window does not run past the last entry */
    s32 scrollLimit = list->unk_0C - LIST_BOTTOM_ROW;
    if (scroll >= scrollLimit) {
        scrollLimit -= 1;
        list->unk_0B = scrollLimit;
    }
    return scrollLimit;
}

/* Handle one frame of input for a scrolling list, playing moveSound if the cursor moved. */
static ListInputResult update_list_input(u32 moveSound, u32 soundParam, Rec_list_cursor_down_list *list) {
    ListInputResult result;
    result.action = LIST_ACTION_NONE;
    result.soundParam = soundParam;

    /* remember the old position to detect movement */
    list->unk_0D = list->unk_0B;
    list->unk_0F = list->unk_0E;

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed & LIST_KEY_B) {
        result.action = LIST_ACTION_B;
    } else if (pressed & LIST_KEY_A) {
        result.action = LIST_ACTION_A;
    } else if (pressed & LIST_KEY_START) {
        result.action = LIST_ACTION_START;
    } else {
        /* directions use the key-repeat state */
        u32 repeated = eToolkit.JoypadPtr->LowSensitivityHeld;
        if (repeated & LIST_KEY_UP) {
            list_cursor_up(list);
        } else if (repeated & LIST_KEY_DOWN) {
            result.soundParam = list_cursor_down(list, result.soundParam);
        }
    }

    if (list->unk_0E != list->unk_0F || list->unk_0B != list->unk_0D) {
        result.soundParam = call_PlaySoundEffect_sub_803A5F4(moveSound, result.soundParam);
    }

    return result;
}

/* The same, for callers that only need to know which button was pressed. */
u32 read_list_action(u32 move_sound, u32 sound_param, Rec_list_cursor_down_list *list) {
    return update_list_input(move_sound, sound_param, list).action;
}

Next menu_tickScrollListInput_803A5F4(void) {
    ListInputResult result = update_list_input(R0, R2, G(Rec_list_cursor_down_list, R5));
    R0 = result.action;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}
