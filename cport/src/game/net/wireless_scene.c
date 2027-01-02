/*
 * net/wireless_scene.c
 * UNSURE: The scene of subsystem 0x30, which steps the wireless link and shows its result after a battle or
 * trade.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── rfu_getCommStatusBytes ── */
/* Start of the wireless-comm status block at eS200A290, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Status;
} RfuCommStatus;

/* Second byte of the RFU comm status block (the first byte, which the original
 * also loads, is unused by callers, so it is not read). */
static u8 comm_status_byte1(void) {
    const RfuCommStatus *comm = (const RfuCommStatus *)&eS200A290;

    return comm->Status;
}

/* rfu_getCommStatusBytes(void) -> r1 = comm status byte 1; r0 is clobbered. */
Next rfu_getCommStatusBytes(void) {
    R1 = comm_status_byte1();
    RETURN_TO_CALLER();
}

/* ── cb_8048FD4 ── */
void run_selected_scene_handler(Rec_run_selected_scene_handler_state *state);
bool reset_video_and_scene(u32 saved_a, Rec_init_battle_scene_sub_8129248_state_r5 *scene_arg, u32 saved_c, u32 saved_d,
                           u32 saved_e, u32 saved_f, u32 saved_g);
void refresh_chatbox(SceneRecord *scene);
void chatbox_dispatch(SubMenu *scene, u32 sound_param, u32 caller_value, u32 caller_word_a, u32 caller_word_b,
                      u32 text_param, u32 caller_high_b, u32 caller_high_c, u32 caller_high_d);
CurSubsystemResult check_cur_subsystem_in_use(void);
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y);

enum {
    SCREEN_E290_TEARDOWN = 0, /* byte offsets into the table of handlers */
    SCREEN_E290_RESET = 4,
    SCREEN_E290_LINK_SCENE = 8,
    SCREEN_E290_CHATBOX = 0xC,
    E290_CURSOR_X = 0xDA,
    E290_CURSOR_Y = 2
};

/* One frame of the screen whose state is eS200A290. The link cursor is drawn while no other subsystem runs. */
void step_screen_E290(void) {
    SubMenu *screen = (SubMenu *)&eS200A290;

    switch (eS200A290) {
    case SCREEN_E290_TEARDOWN:
        refresh_chatbox((SceneRecord *)screen);
        break;
    case SCREEN_E290_RESET:
        reset_video_and_scene(0, (Rec_init_battle_scene_sub_8129248_state_r5 *)screen, 0, 0, 0, 0, 0);
        break;
    case SCREEN_E290_LINK_SCENE:
        run_selected_scene_handler((Rec_run_selected_scene_handler_state *)screen);
        break;
    case SCREEN_E290_CHATBOX:
        chatbox_dispatch(screen, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    default:
        break; /* past the table */
    }
    if (!check_cur_subsystem_in_use().is_in_use) {
        update_custom_chip_cursor(E290_CURSOR_X, E290_CURSOR_Y);
    }
}

/* cb_8048FD4() */
Next cb_8048FD4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    step_screen_E290();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── scene_teardownAndSetNextState_804900C ── */
/* Prototypes of the typed callees. */
u32 hide_chatbox_visible(void);

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_804900C(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_sub_804900C(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_sub_804900C(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void build_text_records(void);
void fill_block_status(ListBlock *block);
u32 load_status_byte(void);

enum {
    SCENE_LCD_CONTROL = 0x40, /* DISPCNT value for the next scene */
    SCENE_OVERLAY_PALETTE_ENTRY = 0x11,
    SCENE_STATE_STATUS_SET = 8, /* status byte set and the record's halfword clear */
    SCENE_STATE_DEFAULT = 0xC
};

/* scene_teardownAndSetNextState_804900C: 0804900C-08049058 THUMB, bn6f asm03_2.s:4938
 * Hides the chatbox, resets the render and graphics setup, rebuilds the text records and
 * block status, then moves the scene to its next state. */
void refresh_chatbox(SceneRecord *scene) {
    hide_chatbox_visible();

    call_SetRenderInfoLCDControl_sub_804900C(SCENE_LCD_CONTROL);
    call_renderInfo_8001788_sub_804900C();
    call_renderInfo_80017A0_sub_804900C();
    apply_overlay_palette(SCENE_OVERLAY_PALETTE_ENTRY);

    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    build_text_records();
    fill_block_status((ListBlock *)scene);

    u8 next_state = SCENE_STATE_DEFAULT;
    if (load_status_byte() != 0 && scene->unk_22 == 0) {
        next_state = SCENE_STATE_STATUS_SET;
    }
    scene->State = next_state;
    scene->Substate = 0;
}

/* Entry point: the results in r3, c and v are whatever the callees leave. */
Next scene_teardownAndSetNextState_804900C(void) {
    refresh_chatbox(G(SceneRecord, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetVideoAndScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
u32 hide_chatbox_visible(void);
void reset_and_init_scene(u32 saved_a, Rec_init_battle_scene_sub_8129248_state_r5 *scene_arg_in, u32 saved_c,
                          u32 saved_d, u32 saved_e, u32 saved_f, u32 saved_g);

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_battle_resetVideoAndScene(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_battle_resetVideoAndScene(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_battle_resetVideoAndScene(void) {
    copy_init_data_blocks();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_resetVideoAndScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

enum {
    BATTLE_LCD_CONTROL = 0x40 /* LCD control value the battle scene starts with */
};

/* battle_resetVideoAndScene (08049058): reset the video hardware, clear the
 * tile and sprite graphics, reset the chatbox, set the LCD control, then
 * reinitialize the battle scene. Does nothing if the screen fade flag is 1.
 * Returns true if the reset was skipped. The arguments are handed straight to
 * the scene reset. */
bool reset_video_and_scene(u32 saved_a, Rec_init_battle_scene_sub_8129248_state_r5 *scene_arg, u32 saved_c, u32 saved_d,
                           u32 saved_e, u32 saved_f, u32 saved_g) {
    if (screen_fade_active_flag() == 1) {
        return true;
    }

    call_zeroFillVRAM_battle_resetVideoAndScene();
    call_ZeroFillGFX30025c0_battle_resetVideoAndScene();
    call_copyMemory_8001850_battle_resetVideoAndScene();
    hide_chatbox_visible();
    call_SetRenderInfoLCDControl_battle_resetVideoAndScene(BATTLE_LCD_CONTROL);
    reset_and_init_scene(saved_a, scene_arg, saved_c, saved_d, saved_e, saved_f, saved_g);
    return false;
}

/* A skipped reset means the check compared equal, which also sets carry. The scene reset can change
 * r7, which the original restores. */
Next battle_resetVideoAndScene(void) {
    u32 caller_r9 = R9, caller_r11 = R11;
    u32 saved_r7 = R7, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    bool skipped = reset_video_and_scene(R4, G(Rec_init_battle_scene_sub_8129248_state_r5, R5), R6, R7, R9, R11, R12);
    cpu.c = CARRY_FLAG() | skipped;
    R7 = saved_r7;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    R9 = caller_r9, R11 = caller_r11;
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchSceneState_8049080 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_sub_803CB78_result_sub_8049080;
/* register form: generated wrapper: ow_syncJackInPairTableIfByteIs7_803CB78 has no typed C interface yet */
static inline call_sub_803CB78_result_sub_8049080 call_sub_803CB78_sub_8049080(void) {
    GUEST_CALL(ow_syncJackInPairTableIfByteIs7_803CB78);
    return (call_sub_803CB78_result_sub_8049080){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Calls the scene handler at `handler_addr` through its code address, with the
 * original register setup: r0 = handler address, r1 = the byte offset used to
 * find it. Result is R0 as the handler left it. */
/* register form: calls a guest code address (mov lr, pc; bx rN) */
static void run_scene_handler(u32 handler_addr, u32 table_offset) {
    R0 = handler_addr;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler_addr);
}

/* Runs the scene handler selected by the byte at state+1, then refreshes the
 * scene via ow_syncJackInPairTableIfByteIs7_803CB78. The table offset is a raw byte, not scaled by 4,
 * exactly as the original indexes it. The results of ow_syncJackInPairTableIfByteIs7_803CB78 are left in
 * r0-r3 and the flags by its call, so nothing is returned here. */
void run_selected_scene_handler(Rec_run_selected_scene_handler_state *state) {
    u32 table_offset = state->unk_01;
    u32 handler_addr = off_8049098[table_offset / sizeof(*off_8049098)];
    run_scene_handler(handler_addr, table_offset);
    call_sub_803CB78_sub_8049080();
}

/* rfu_dispatchSceneState_8049080(r5 = state) -> r0-r3, flags from ow_syncJackInPairTableIfByteIs7_803CB78; LR restored on return */
Next rfu_dispatchSceneState_8049080(void) {
    u32 return_lr = LR;
    run_selected_scene_handler(G(Rec_run_selected_scene_handler_state, R5));
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── initPostBattleScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_initPostBattleScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_initPostBattleScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_initPostBattleScene(void) {
    clear_render_mosaic_size();
}

void init_copy_data(void);

void store_random_seed(void);
/* generated wrapper: storeNextRngSeed_8049D70 calls its typed function store_random_seed directly (C values, no guest registers) */
static inline void call_storeNextRngSeed_8049D70(void) {
    store_random_seed();
}

u32 apply_overlay_palette(u32 entry_index);
void reset_entity_records(void);
u32 hide_chatbox_visible(void);
void queue_sprite_frames_and_gfx(u32 table_index);
u32 convert_two_code_lists(CharIndexWords *first_indices, CharCode *first_codes, CharIndexWords *second_indices,
                           CharCode *second_codes, const CodeListLengths *lengths);
u32 clear_state_fields_s200A290(void);
void clear_struct_buffer_pair(SubMenu *base);

enum {
    POST_BATTLE_LCD_CONTROL = 0x1F40,   /* DISPCNT value of the post-battle screen */
    POST_BATTLE_OVERLAY_PALETTE = 0x12, /* overlay palette table entry */
    POST_BATTLE_SPRITE_LIST = 2,        /* sprite animation table entry */
    SCENE_STATE_INITIALISED = 4
};

/* Post-battle scene record, layout as this function uses it. */

/* Scene setup: reset the render and battle state, then lay out the post-battle screen. */
PostBattleSceneResult init_post_battle_scene(PostBattleSceneRecord *scene) {
    PostBattleSceneResult result;

    /* Configure LCD control and renderer for the post-battle screen. */
    call_SetRenderInfoLCDControl_initPostBattleScene(POST_BATTLE_LCD_CONTROL);
    call_renderInfo_8001788_initPostBattleScene();
    call_renderInfo_80017A0_initPostBattleScene();
    apply_overlay_palette(POST_BATTLE_OVERLAY_PALETTE);

    /* Reset battle records, load the scene data, and start the chat box and sprite animations. */
    reset_entity_records();
    init_copy_data();
    scene->unk_18 = 0;
    hide_chatbox_visible();
    queue_sprite_frames_and_gfx(POST_BATTLE_SPRITE_LIST);
    call_storeNextRngSeed_8049D70();

    /* Convert the two code lists held in the scene record. */
    result.conversion_result = convert_two_code_lists((CharIndexWords *)&scene->unk_F0, (CharCode *)&scene->unk_30,
                                                      (CharIndexWords *)&scene->unk_100, (CharCode *)&scene->unk_90,
                                                      (const CodeListLengths *)scene);
    result.state_clear_result = clear_state_fields_s200A290();
    clear_struct_buffer_pair((SubMenu *)scene);

    /* Mark the scene as initialised. */
    scene->State = SCENE_STATE_INITIALISED;
    return result;
}

/* initPostBattleScene: 08049104-08049158 THUMB inputs: r5 r10 lr. r12 lr. */
Next initPostBattleScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    PostBattleSceneResult result = init_post_battle_scene(G(PostBattleSceneRecord, R5));
    R2 = result.state_clear_result;
    R3 = result.conversion_result;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_setSceneState8AndStepFrame_8049158 ── */
void battle_stepFrame_body(u32 menu_address);

enum {
    SCENE_STATE_STEP_FRAME = 8 /* value this handler puts in the record's state byte before the battle tick */
};

/* State handler: set the record's state byte, then run one battle frame.
 * The other arguments are only handed on to the frame step, whose leftover values are returned. */
void set_scene_state_and_step_frame(Rec_set_mode8_and_step_frame_r5 *scene) {
    scene->unk_01 = SCENE_STATE_STEP_FRAME;
    battle_stepFrame_body((uintptr_t)scene);
}

/* rfu_setSceneState8AndStepFrame_8049158: thin adapter; the frame step's leftovers go back to the caller, R6 is kept. */
Next rfu_setSceneState8AndStepFrame_8049158(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    set_scene_state_and_step_frame(G(Rec_set_mode8_and_step_frame_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_idMatchAdvanceState ── */
bool rfu_adapter_responds(void);
void show_network_script(u32 script_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

/* Look for the wireless adapter. When it does not answer with its ID, fade the screen and show
 * the failure script. Then run one frame of the menu. */
static void check_adapter_step(SubMenu *menu) {
    if (rfu_adapter_responds()) {
        menu->JumpOffset01 = LOBBY_ADAPTER_READY;
    } else {
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
        show_network_script(LINK_SCRIPT_START_FAILED);
        menu->JumpOffset01 = LOBBY_START_FAILED;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next rfu_idMatchAdvanceState(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    check_adapter_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkSessionAndStartFade_804918A ── */
/* The link-session object, layout as this function uses it. */

void init_link_session_state_vars(void);
void receive_peer_string(u8 *source);
u16 read_word_2001800_halfword(void);
void store_value_bytes(u8 *callee_r0, u32 value);
void refresh_pack_screen_navi_id(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);
void battle_stepFrame_body(u32 menu_address);

enum {
    LINK_START_FADE_TYPE = 8,
    LINK_START_FADE_STEP = 0x10,
    LINK_START_SCRIPT = 0xA, /* network text script shown as the link starts */
    STATE_AFTER_LINK_START = 0x18
};

/* Start a link-battle frame for the link-session object. Sets up the link session,
 * takes in the peer string and values, refreshes the pack screen navi, fades the
 * screen, shows the network chatbox message, advances the object's state and runs
 * one battle frame. The remaining arguments are carried through to the chatbox and
 * frame step. */
void link_battle_begin_frame(LinkSessionRecord *session, u32 script_context) {
    init_link_session_state_vars();

    receive_peer_string(session->PeerString);
    u32 link_value = read_word_2001800_halfword();
    store_value_bytes(session->PeerValues, link_value);
    refresh_pack_screen_navi_id();

    u32 session_address = (uintptr_t)session;
    /* first fade slot; the fade results are not used */
    set_screen_fade(LINK_START_FADE_TYPE, LINK_START_FADE_STEP, 0);

    u32 chat_context = run_chatbox_script_for_state(LINK_START_SCRIPT, script_context);

    session->State = STATE_AFTER_LINK_START;

    /* the two leading scratch arguments of the frame step carry nothing from here */
    battle_stepFrame_body(session_address);
}

/* rfu_initLinkSessionAndStartFade_804918A: thin adapter. The original saves and restores r4-r7 with push/pop,
 * so they are restored here. */
Next rfu_initLinkSessionAndStartFade_804918A(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    link_battle_begin_frame(G(LinkSessionRecord, R5), R4);
    (R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7);
    RETURN_TO_CALLER();
}

/* ── battle_stepFrameStartFadeOnFlag8_80491C4 ── */
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_80491C4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum {
    CHATBOX_FLAG_START_FADE = 0x8,                                       /* chatbox event flag that asks for the fade */
    BATTLE_FADE_TYPE = 0x0C,                                             /* screen fade type started here */
    BATTLE_FADE_STEP = 0x10,                                             /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_battle_stepFrameStartFadeOnFlag8_80491C4 = 0, /* offset of the first screen fade slot */
    JUMP_OFFSET_AFTER_FADE_START = 0x14                                  /* state selected once the fade has started */
};

/* When no screen fade is running and the chatbox asks for it, start the fade and
 * advance the state. Then run one battle frame. */
void battle_frame_with_fade_check(u32 carried2, SubMenu *menu) {
    u32 fade_params = carried2;
    u32 fade_slot_offset = FIRST_FADE_SLOT_OFFSET_battle_stepFrameStartFadeOnFlag8_80491C4;

    if (screen_fade_active_flag() != 1 && !call_chatbox_mask_eFlags2009F38_sub_80491C4(CHATBOX_FLAG_START_FADE)) {
        ScreenFadeResult fade;

        fade = set_screen_fade(BATTLE_FADE_TYPE, BATTLE_FADE_STEP,
                               FIRST_FADE_SLOT_OFFSET_battle_stepFrameStartFadeOnFlag8_80491C4);
        menu->JumpOffset01 = JUMP_OFFSET_AFTER_FADE_START;
        fade_params = fade.fade_params;
        fade_slot_offset = fade.slot_offset;
    }

    battle_stepFrame_body((uintptr_t)menu);
}

/* battle_stepFrameStartFadeOnFlag8_80491C4: optional fade check, then one battle frame. */
Next battle_stepFrameStartFadeOnFlag8_80491C4(void) {
    u32 saved_r6 = R6, saved_r5 = R5;
    battle_frame_with_fade_check(R2, G(SubMenu, R5));
    R6 = saved_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_stepFrameSetState4AfterFade_80491E6 ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    SCREEN_FADE_RUNNING = 1,    /* screen_fade_active_flag result while the first fade slot runs */
    BATTLE_STATE_AFTER_FADE = 4 /* state entered once the fade is no longer running */
};

/* battle_stepFrameSetState4AfterFade_80491E6 (080491E6-080491FC, bn6f asm03_2.s:5189)
 * Once the first screen fade is no longer running, move the battle control bytes
 * to the after-fade state (sub-state 0). The battle frame is stepped either way.
 * The carried values are not used here; they are handed on to the frame step. */
void step_battle_frame_after_fade_check(Rec_step_battle_frame_after_fade_check_r5 *control) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING) {
        control->unk_00 = BATTLE_STATE_AFTER_FADE;
        control->unk_01 = 0;
    }
    /* the second argument of the frame step is always 0 after the fade check */
    battle_stepFrame_body((uintptr_t)control);
}

/* battle_stepFrameSetState4AfterFade_80491E6(r2, r4..r9, r11, r12 as inputs) -> r2, r3, r8, r9, r11, r12
 * The outputs are those of the battle frame step. */
Next battle_stepFrameSetState4AfterFade_80491E6(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    step_battle_frame_after_fade_check(G(Rec_step_battle_frame_after_fade_check_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_runFadeFrame ── */
u32 screen_fade_active_flag(void);
u32 clear_state_fields_s200A290(void);
void store_object_field_28(BattleObject *object, u32 value);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_RESET_STATE = 0x1C,    /* state the object is put in by the fade reset */
    FADE_RESET_USE_COUNTER = 30 /* use counter stored by the fade reset */
};

/* The battle mode's state object, layout as this function uses it. */

/* battle_runFadeFrame (080491FC): unless the screen fade flag reads 1, reset the state
 * object's state, use counter and net script timer. Then run the normal battle frame step.
 * The values besides the object are handed through to the frame step. */
void run_fade_frame(u32 step_value, BattleFadeState *state, u32 state_address) {
    if (screen_fade_active_flag() != 1) {
        /* the clearing routine also supplies a new value for the frame step */
        step_value = clear_state_fields_s200A290();
        state->State = FADE_RESET_STATE;
        store_object_field_28((BattleObject *)state, FADE_RESET_USE_COUNTER);
        set_object_net_script_timer((NetScriptObject *)state, 0);
    }

    /* the second argument is the 0 that the fade check leaves for the frame step */
    battle_stepFrame_body(state_address);
}

/* battle_runFadeFrame(r2, r4-r9, r11, r12 -> battle_stepFrame's registers) */
Next battle_runFadeFrame(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    run_fade_frame(R2, G(BattleFadeState, R5), R5);
    (R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7);
    RETURN_TO_CALLER();
}

/* ── object_netScriptTriggerStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DecResult decrement_use_counter(u32 *counter_addr);
/* generated wrapper: object_consumeUseCounter_803BB80 calls its typed function decrement_use_counter directly (C values, no guest registers) */
static inline bool call_object_consumeUseCounter_803BB80(Rec_object_consumeUseCounter_803BB80_r5 *r5) {
    DecResult result = decrement_use_counter(G(u32, (u32)(uintptr_t)r5 + 0x28));
    return result.result == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_object_netScriptTriggerStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

TimerTickResult_t3_timerElapsed tick_timer_t3_timerElapsed(Rec_tick_timer_t3_timerElapsed_timer *timer);
/* generated wrapper: t3_timerElapsed calls its typed function tick_timer_t3_timerElapsed directly (C values, no guest registers) */
static inline bool call_t3_timerElapsed(u32 timer) {
    TimerTickResult_t3_timerElapsed result = tick_timer_t3_timerElapsed(G(Rec_tick_timer_t3_timerElapsed_timer, timer));
    return result.elapsed == 0;
}

void set_object_net_script_timer(NetScriptObject *object, u32 timer);
/* generated wrapper: object_setNetScriptTimer calls its typed function set_object_net_script_timer directly (C values, no guest registers) */
static inline void call_object_setNetScriptTimer_object_netScriptTriggerStep(u32 timer, u32 object) {
    set_object_net_script_timer(G(NetScriptObject, object), timer);
}

u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline bool call_ow_checkJackInFlag_object_netScriptTriggerStep(void) {
    u32 result = read_jack_in_flag();
    return result == 0;
}

u32 get_global_state(u32 *state_base);
void end_link_state_and_play_sfx(u32 sfxId);
PeerRefreshEnd clear_text_buffers(SubMenu *chatbox);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);
void battle_stepFrame_body(u32 menu_address);

enum {
    JOYPAD_B_BUTTON = 0x2,
    GLOBAL_STATE_BLOCK_EXIT = 0x8, /* global state bit that blocks ending the link state */
    LINK_END_SFX = 0x83,
    CHATBOX_FLAG_WAITING = 0x8,
    NET_SCRIPT_TIMER_FRAMES = 0x1E,
    NET_SCRIPT_JACKED_IN = 0xB,
    NET_SCRIPT_STATE_RUNNING = 0x20
};

/* The object running the net script; layout as this function uses it. */

/* React to the player's input or the script timer while a use counter is being consumed.
 * state_base and script_context are values carried on to the battle frame. */
static void handle_net_script_trigger(NetScriptTriggerObject *object, u32 *state_base, u32 *script_context) {
    if (call_object_consumeUseCounter_803BB80((Rec_object_consumeUseCounter_803BB80_r5 *)object)) {
        return;
    }

    Joypad *joypad = eToolkit.JoypadPtr;
    if (joypad->Pressed & JOYPAD_B_BUTTON) {
        /* B pressed: end the link state, unless the global state forbids it */
        if (get_global_state(state_base) & GLOBAL_STATE_BLOCK_EXIT) {
            return;
        }

        end_link_state_and_play_sfx(LINK_END_SFX);
        return;
    }

    if (call_chatbox_mask_eFlags2009F38_object_netScriptTriggerStep(CHATBOX_FLAG_WAITING)) {
        return;
    }
    u32 object_addr = (uintptr_t)object;
    if (call_t3_timerElapsed(object_addr)) {
        return;
    }

    /* timer ran out: clear the text and restart the timer */
    clear_text_buffers((SubMenu *)object);
    call_object_setNetScriptTimer_object_netScriptTriggerStep(NET_SCRIPT_TIMER_FRAMES, object_addr);

    if (call_ow_checkJackInFlag_object_netScriptTriggerStep()) {
        return;
    }

    *script_context = run_chatbox_script_for_state(NET_SCRIPT_JACKED_IN, *script_context);
    object->State = NET_SCRIPT_STATE_RUNNING;
}

/* Handle the net script trigger, then run the battle frame. */
void net_script_trigger_step(u32 state_base, u32 script_context, NetScriptTriggerObject *object) {
    handle_net_script_trigger(object, &state_base, &script_context);
    battle_stepFrame_body((uintptr_t)object);
}

/* object_netScriptTriggerStep: r4-r7 are preserved; the other outputs are those
 * left by battle_stepFrame. */
Next object_netScriptTriggerStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    net_script_trigger_step(R3, R4, G(NetScriptTriggerObject, R5));
    (R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7);
    RETURN_TO_CALLER();
}

/* ── battle_stepFrameSetState24OnFlag80Clear_8049272 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void battle_stepFrame_body(u32 menu_address);

enum {
    CHATBOX_FLAG_BLOCKS_RESET = 0x80, /* chatbox event flag: while set, the state is left alone */
    RESET_VALUE_0C = 4,               /* written to unk_0C on reset */
    STATE_AFTER_CHATBOX = 0x24        /* written to unk_01 on reset */
};

/* Chatbox idle check: when the chatbox event flag is clear, reset the state fields
 * of the object. Then always run one battle frame and hand its result to the caller. */
void chatbox_idle_reset_and_step(Rec_chatbox_idle_reset_and_step_r5 *state) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_BLOCKS_RESET) == 0) {
        state->unk_0E = 0;
        state->unk_0B = 0;
        state->unk_0C = RESET_VALUE_0C;
        state->unk_01 = STATE_AFTER_CHATBOX;
    }
    battle_stepFrame_body((uintptr_t)state);
}

/* battle_stepFrameSetState24OnFlag80Clear_8049272(r2..r12, lr) -> r0..r3, r8, r9, r11, r12 from battle_stepFrame */
Next battle_stepFrameSetState24OnFlag80Clear_8049272(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    chatbox_idle_reset_and_step(G(Rec_chatbox_idle_reset_and_step_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_updateLinkPlayerList_8049290 ── */
void show_network_script(u32 scriptIdx);
u32 rfu_or_flags(u32 mask);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 read_jack_in_flag(void);
u32 clear_state_fields_s200A290(void);
void store_object_field_28(BattleObject *object_addr, u32 value);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);
u32 read_list_action(u32 move_sound, u32 sound_param, Rec_list_cursor_down_list *list);
void end_link_if_idle(SubMenu *menu);
void attempt_jack_in(SubMenu *menu, u16 *first_name_codes, u16 *second_name_codes);
SlotIconValues draw_lobby(SubMenu *menu);

enum { LOBBY_STATUS_LIST_SHOWN = 0x01, LOBBY_STATUS_LIST_BUSY = 0x02, LOBBY_LIST_MOVE_SOUND = 0x7F };

/* What read_list_action reports. */
enum { LOBBY_LIST_CANCEL = 1, LOBBY_LIST_SELECT = 2, LOBBY_LIST_START = 3 };

/* Handle the player list for one frame: go back to waiting when nobody is left, else move the
 * cursor and act on the buttons. sound_param is the word that a cursor sound is queued with. */
static void update_lobby_list(SubMenu *menu, u32 sound_param) {
    if (read_jack_in_flag() == 0) {
        clear_state_fields_s200A290();
        menu->JumpOffset01 = LOBBY_WAIT_PLAYERS;
        store_object_field_28((BattleObject *)menu, LINK_NO_PLAYERS_TIMEOUT);
        set_object_net_script_timer((NetScriptObject *)menu, 0);
        show_network_script(LINK_SCRIPT_NO_PLAYERS);
        return;
    }
    switch (read_list_action(LOBBY_LIST_MOVE_SOUND, sound_param, (Rec_list_cursor_down_list *)menu)) {
    case LOBBY_LIST_CANCEL:
        end_link_if_idle(menu);
        break;
    case LOBBY_LIST_SELECT:
    case LOBBY_LIST_START:
        attempt_jack_in(menu, byte_202AB00, byte_202AF00);
        break;
    }
}

/* One frame of the player list, then the drawing of the lobby. */
static SlotIconValues run_network_script_step(SubMenu *menu, u32 sound_param) {
    u32 status, status_block;

    rfu_or_flags(LOBBY_STATUS_LIST_SHOWN);
    if (test_rfu_status_flags(LOBBY_STATUS_LIST_BUSY, &status, &status_block) == 0) {
        update_lobby_list(menu, sound_param);
    }
    return draw_lobby(menu);
}

Next rfu_updateLinkPlayerList_8049290(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = run_network_script_step(G(SubMenu, R5), R2);
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_cancelLinkPlayerList_80492F4 ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void end_link_state_and_play_sfx(u32 sfxId);

enum {
    CANCEL_BLOCKING_STATUS_MASK = 2, /* RFU status flag that blocks cancelling */
    CANCEL_LINK_SFX = 0x83,          /* sound played when the link is ended */
    STATE_LINK_CANCELLED = 0x5C      /* list state after cancelling */
};

/* B button on the link player list: if the blocking RFU status flag is clear, ends the
 * link with a sound and moves the list to its cancelled state. */
void end_link_if_idle(SubMenu *menu) {
    u32 status, flagState;

    if (test_rfu_status_flags(CANCEL_BLOCKING_STATUS_MASK, &status, &flagState) != 0) {
        return;
    }

    end_link_state_and_play_sfx(CANCEL_LINK_SFX);
    menu->JumpOffset01 = STATE_LINK_CANCELLED;
}

Next rfu_cancelLinkPlayerList_80492F4(void) {
    end_link_if_idle(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── ow_attemptJackIn ── */
void show_network_script(u32 scriptIdx);
u32 read_jack_in_flag(void);
SlotDataPointers lookup_slot_data_pointers(u32 slot);
void convert_name_pair(u8 *first_src, u16 *first_dst, u8 *second_src, u16 *second_dst, NamePairRecord *names);
void save_jack_in_state(u8 *src_a, u8 *src_b, u8 *src_c, u8 *src_d);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CONNECT_MESSAGE_SCRIPT = 0xC, /* chatbox script shown when the jack-in starts */
    MENU_STATE_JACKING_IN = 0x28, /* menu state entered after a successful jack-in */
};

/* layout as this function uses it: a byte that SubMenu leaves as padding */
typedef struct {
    u8 pad_00[0x0B];
    u8 PendingCount;
} JackInCountRecord;

/* ow_attemptJackIn: 0804930C-08049360 THUMB, bn6f asm03_2.s:5352 Try to jack the player into the
 * network. Fails (and plays the error sound) when the used slots plus the pending count reach the
 * limit from ow_checkJackInFlag. On success, converts the pair of name strings, saves the jack-in
 * state, shows the connect message, sets the menu state, and plays the select sound. */
void attempt_jack_in(SubMenu *menu, u16 *first_name_codes, u16 *second_name_codes) {
    s32 limit = read_jack_in_flag();
    /* PaletteStep holds the number of used slots here */
    s32 slots_in_use = menu->PaletteStep + ((JackInCountRecord *)menu)->PendingCount;

    if (slots_in_use >= limit) {
        play_sound_effect(SOUND_CANT_JACK_IN, limit);
        return;
    }

    SlotDataPointers slot = lookup_slot_data_pointers(slots_in_use);
    convert_name_pair(slot.first, first_name_codes, slot.second, second_name_codes, (NamePairRecord *)menu);
    save_jack_in_state((u8 *)byte_202AB00, (u8 *)byte_202AF00, slot.first, slot.second);
    show_network_script(CONNECT_MESSAGE_SCRIPT);

    menu->JumpOffset01 = MENU_STATE_JACKING_IN;
    play_sound_effect(SOUND_MENU_SELECT, 0); /* no meaningful second argument on this path */
}

Next ow_attemptJackIn(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    attempt_jack_in(G(SubMenu, R5), byte_202AB00, byte_202AF00);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_confirmLinkPlayerChoice_8049360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8049360(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct {
    u32 r0, r1;
} call_chatbox_GetState_8045F4C_result_sub_8049360;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_sub_8049360 call_chatbox_GetState_8045F4C_sub_8049360(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_sub_8049360){R0, R1};
}

u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_sub_8049360(void) {
    return read_jack_in_flag();
}

/* register form: generated wrapper: sub_813D5C8 has no typed C interface yet */
static inline void call_sub_813D5C8_sub_8049360(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_813D5C8);
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_sub_8049360(u32 mask) {
    rfu_or_flags(mask);
}

typedef struct {
    u32 r2, r3, r4;
    Rec_NetRegs_r5 *r5;
    u32 r6, r7;
    bool c, v;
} call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360
call_chatbox_dispatchNetworkScript_803BB2C_sub_8049360(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360){R2, R3, R4,           G(Rec_NetRegs_r5, R5),
                                                                           R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline void call_rfu_drawConnectedPlayerEntries_sub_8049360(u32 r2, u32 r3, u32 r4, Rec_NetRegs_r5 *r5, u32 r6,
                                                                   Rec_read_u16_le_at_offset_0B_base *r7, u32 r8,
                                                                   u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
}

SlotIconValues queue_slot_icons(u32 order);
/* generated wrapper: submenu_queueSlotIcons calls its typed function queue_all_slot_icons directly (C values, no guest registers) */
static inline void call_submenu_queueSlotIcons_sub_8049360(u32 *flag_base_or_layer) {
    *flag_base_or_layer = queue_slot_icons(0).flagBaseOrLayer;
}

/* Registers the connected-player draw routine reads. The chatbox dispatch
 * returns new values for r2-r7, so they are carried in one struct. */

/* Run a chatbox network script and take back the registers it returns. */
static void dispatch_network_script(NetRegs *regs, u32 scriptId) {
    call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360 d =
        call_chatbox_dispatchNetworkScript_803BB2C_sub_8049360(scriptId, regs->r4, (u32)(uintptr_t)regs->r5);
    regs->r2 = d.r2;
    regs->r3 = d.r3;
    regs->r4 = d.r4;
    regs->r5 = d.r5;
    regs->r6 = d.r6;
    regs->r7 = G(Rec_read_u16_le_at_offset_0B_base, d.r7);
}

/* Try to start a jack-in. Returns false when the chatbox is busy or the
 * jack-in limit is not met, so the caller shows the "busy" script instead. */
static bool start_jack_in(NetRegs *regs) {
    if (call_chatbox_GetState_8045F4C_sub_8049360().r0 != 0) {
        return false;
    }

    {
        u32 jackInLimit = call_ow_checkJackInFlag_sub_8049360();
        u32 slotSum = (u32)regs->r5->unk_0E + (u32)regs->r5->unk_0B;

        if ((s32)slotSum >= (s32)jackInLimit) {
            return false;
        }

        call_sub_813D5C8_sub_8049360(slotSum);
        regs->r5->unk_16 = slotSum;
        call_rfu_orFlags_sub_8049360(4);
        call_rfu_orFlags_sub_8049360(0x100); /* 0x10 << 4 */
        dispatch_network_script(regs, 0xD);
        regs->r5->unk_01 = 0x2C; /* r5 is the value the dispatch returned */
        return true;
    }
}

/* flag_base_or_layer is set from the last queue_all_slot_icons call. */
void chatbox_network_turn(NetRegs regs, u32 *flag_base_or_layer) {
    /* Chatbox flag 8 clear: skip the turn logic and only redraw. */
    if (!call_chatbox_mask_eFlags2009F38_sub_8049360(8)) {
        if (!start_jack_in(&regs)) {
            dispatch_network_script(&regs, 0xB);
            regs.r5->unk_01 = 0x30;
        }
    }

    call_rfu_drawConnectedPlayerEntries_sub_8049360(regs.r2, regs.r3, regs.r4, regs.r5, regs.r6, regs.r7, regs.r8,
                                                    regs.r9, regs.r11, regs.r12);
    call_submenu_queueSlotIcons_sub_8049360(flag_base_or_layer);
}

/* rfu_confirmLinkPlayerChoice_8049360: flags and r0-r3, r8-r12 come from the last callee, as in the original. */
Next rfu_confirmLinkPlayerChoice_8049360(void) {
    NetRegs entry = {R2, R3, R4, G(Rec_NetRegs_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12};
    chatbox_network_turn(entry, &R2);
    /* The original pops r4-r7 back to their entry values on return. */
    R4 = entry.r4;
    R5 = (u32)(uintptr_t)entry.r5;
    R6 = entry.r6;
    R7 = (u32)(uintptr_t)entry.r7;
    RETURN_TO_CALLER();
}

/* ── rfu_linkMenuStateStep ── */
SlotIconValues draw_lobby(SubMenu *menu);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 rfu_cancel_pressed(void);
void rfu_set_flag_08(void);
u32 rfu_or_flags(u32 mask);
u32 draw_player_entries_and_order(SubMenu *menu);
SlotIconValues queue_slot_icons(u32 order);

/* True when the link reports a cancel or the player asks for one now. */
bool lobby_cancelled(void) {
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

/* Unless the link asks to wait, move on when the player cancels or the link is connected. */
static SlotIconValues link_menu_state_step(SubMenu *menu) {
    u32 status, status_block;

    if (test_rfu_status_flags(LINK_STATUS_WAIT, &status, &status_block) == 0) {
        if (lobby_cancelled()) {
            menu->JumpOffset01 = LOBBY_CANCELLED;
        } else if (test_rfu_status_flags(LINK_STATUS_BATTLE_READY, &status, &status_block) != 0) {
            menu->JumpOffset01 = LOBBY_CONNECTED;
        }
    }
    return draw_lobby(menu);
}

/* rfu_linkMenuStateStep (0x080493BC): r5 is the link menu struct. */
Next rfu_linkMenuStateStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = link_menu_state_step(G(SubMenu, R5));
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_refreshRfuAndSubmenuIfFlag ── */
SlotIconValues draw_lobby(SubMenu *menu);
u32 chatbox_mask_eFlags(u32 flag_mask);

/* battle_refreshRfuAndSubmenuIfFlag (0x080493FE): move on once chatbox flag 0x80 is clear, then
 * draw the lobby. */
static SlotIconValues refresh_rfu_and_submenu_if_flag(SubMenu *menu) {
    if (chatbox_mask_eFlags(LINK_CHATBOX_FLAG_80) == 0) {
        menu->JumpOffset01 = LOBBY_AFTER_CHATBOX_FLAG_80;
    }
    return draw_lobby(menu);
}

Next battle_refreshRfuAndSubmenuIfFlag(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = refresh_rfu_and_submenu_if_flag(G(SubMenu, R5));
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_wirelessConnectStep ── */
void show_network_script(u32 scriptIdx);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
bool lobby_cancelled(void);
SlotIconValues draw_lobby(SubMenu *menu);
RfuConnectionCheck check_rfu_connection(void);
bool rfu_dispatch_request(SubMenu *menu);
void reset_submenu_cursor(void);
void begin_wireless_session(void);

/* One frame of the wait for the connection. A new link step while the link is down shows the
 * disconnect script. Otherwise the player can cancel, and a finished connection starts the session. */
static SlotIconValues wireless_connect_step(SubMenu *menu) {
    u32 status, status_block;

    if (rfu_dispatch_request(menu)) {
        if (check_rfu_connection().notConnected == 0) {
            show_network_script(LINK_SCRIPT_DISCONNECTED);
            menu->JumpOffset01 = LOBBY_DISCONNECTED;
        }
    } else if (lobby_cancelled()) {
        menu->JumpOffset01 = LOBBY_CANCELLED;
    } else if (test_rfu_status_flags(LINK_STATUS_BATTLE_READY, &status, &status_block) != 0) {
        reset_submenu_cursor();
        begin_wireless_session();
        menu->JumpOffset01 = LOBBY_CONNECTED;
    }
    return draw_lobby(menu);
}

Next rfu_wirelessConnectStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = wireless_connect_step(G(SubMenu, R5));
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_gatedInitLinkSessionStep_804946E ── */
void show_network_script(u32 scriptIdx);
u32 chatbox_mask_eFlags(u32 flag_mask);
SlotIconValues draw_lobby(SubMenu *menu);
bool connection_state_step(SubMenu *menu);
void init_link_session_state_vars(void);
void receive_peer_string(u8 *source);
u16 read_word_2001800_halfword(void);
void store_value_bytes(u8 *callee_r0, u32 value);
void refresh_pack_screen_navi_id(void);
u32 init_link_session(u32 *interrupt_master_enable_register_address);
u32 clear_state_fields_s200A290(void);

/* the two texts at the end of the menu's work area that a new link session sends */
typedef struct {
    u8 pad_00[0xF0];
    u8 unk_F0[0x10];
    u8 unk_100[0x10];
} LobbyMenuTexts;

/* Start a link session with the player's texts and move the menu on to the step for the result. */
void begin_lobby_session(SubMenu *menu) {
    LobbyMenuTexts *texts = (LobbyMenuTexts *)menu;
    u32 interrupt_enable_register;

    init_link_session_state_vars();
    receive_peer_string(texts->unk_F0);
    store_value_bytes(texts->unk_100, read_word_2001800_halfword());
    refresh_pack_screen_navi_id();
    if (init_link_session(&interrupt_enable_register) == 0) {
        clear_state_fields_s200A290();
        show_network_script(LINK_SCRIPT_START_FAILED);
        menu->JumpOffset01 = LOBBY_START_FAILED;
    } else {
        show_network_script(LINK_SCRIPT_STARTED);
        menu->JumpOffset01 = LOBBY_SESSION_STARTED;
    }
}

/* Start a new session once the old link is finished and the chatbox flag is set. */
static SlotIconValues restart_session_step(SubMenu *menu) {
    if (connection_state_step(menu) && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        begin_lobby_session(menu);
    }
    return draw_lobby(menu);
}

Next rfu_gatedInitLinkSessionStep_804946E(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = restart_session_step(G(SubMenu, R5));
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_refreshConnectedPlayerDisplay_80494CA ── */
u32 draw_player_entries_and_order(SubMenu *menu);
SlotIconValues queue_slot_icons(u32 order);

/* Draw the player rows, then queue the slot icons. Returns the values the icon queue ends with: the
 * order word of the drawing when no slot has an icon. */
SlotIconValues draw_lobby(SubMenu *menu) {
    u32 order = draw_player_entries_and_order(menu);
    return queue_slot_icons(order);
}

Next rfu_refreshConnectedPlayerDisplay_80494CA(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = draw_lobby(G(SubMenu, R5));
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80494D6_callSub81291D8_80494D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_tutorialRunChipSelectionCheck_81291D8 has no typed C interface yet */
static inline void call_sub_81291D8(u32 r12) {
    R12 = r12;
    GUEST_CALL(battle_tutorialRunChipSelectionCheck_81291D8);
}

/* sub_80494D6_callSub81291D8_80494D6: a pass-through to battle_tutorialRunChipSelectionCheck_81291D8. The original saves r4-r7 and lr, calls
 * battle_tutorialRunChipSelectionCheck_81291D8, then restores them and returns. The callee leaves its results in
 * r0-r3, r8-r12 and the flags, and it does not touch r4-r7, so nothing needs copying here. */
void forward_to_sub_81291D8(u32 r12) {
    /* The callee's results stay in the registers and flags after the call. */
    call_sub_81291D8(r12);
}

/* sub_80494D6_callSub81291D8_80494D6: passes its arguments straight through to battle_tutorialRunChipSelectionCheck_81291D8 and returns. */
Next sub_80494D6_callSub81291D8_80494D6(void) {
    forward_to_sub_81291D8(R12);
    RETURN_TO_CALLER();
}

/* ── submenu_selectNetworkScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
typedef struct {
    u32 value;
    bool z;
} call_rfu_testStatusFlags_result;
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline call_rfu_testStatusFlags_result call_rfu_testStatusFlags(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return (call_rfu_testStatusFlags_result){state, result == 0};
}

FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline bool call_test0x200bc50_0x5_813D60C_submenu_selectNetworkScript(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return result.value == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);

u32 clear_status_bits(u32 mask, u32 *statusBase);
/* generated wrapper: clearStatusBits calls its typed function clear_status_bits directly (C values, no guest registers) */
static inline u32 call_clearStatusBits(u32 mask) {
    u32 statusBase;
    clear_status_bits(mask, &statusBase);
    return statusBase;
}

void draw_connected_player_entries(SubMenu *menu);

SlotIconValues queue_slot_icons(u32 order);
/* generated wrapper: submenu_queueSlotIcons calls its typed function queue_all_slot_icons directly (C values, no guest registers) */
static inline void call_submenu_queueSlotIcons_submenu_selectNetworkScript(u32 *flag_base_or_layer) {
    *flag_base_or_layer = queue_slot_icons(0).flagBaseOrLayer;
}

enum {
    /* wireless status bits */
    RFU_STATUS_EXIT_REQUEST = 0x10,
    RFU_STATUS_EXIT_PENDING = RFU_STATUS_EXIT_REQUEST << 4,
    RFU_STATUS_PRIMARY_SCRIPT = 0x80,
    RFU_STATUS_SECONDARY_SCRIPT = 0x20,

    /* submenu states */
    SUBMENU_STATE_SCRIPT_STARTED = 0x40,
    SUBMENU_STATE_EXIT_REQUESTED = 0x44,

    /* network text scripts */
    NETWORK_SCRIPT_PRIMARY = 0xF,
    NETWORK_SCRIPT_SECONDARY = 0x10,
    NETWORK_SCRIPT_FALLBACK = 0x11
};

/* Redraw the connected-player list and queue the slot icons. Shared tail of every path. */
static u32 redraw_connected_players(SubMenu *menu) {
    u32 flag_base_or_layer;
    draw_connected_player_entries(menu);
    call_submenu_queueSlotIcons_submenu_selectNetworkScript(&flag_base_or_layer);
    return flag_base_or_layer;
}

/* The submenu state byte, at offset 1 of the submenu (layout as this function uses it). */
static void set_submenu_state(SubMenu *menu, u8 state) {
    ((Rec_refresh_rfu_and_submenu_if_flag_r5 *)menu)->unk_01 = state;
}

/* Network-script selection for the submenu.
 * Returns the value left by queuing the slot icons. */
u32 submenu_select_network_script_body(u32 sound_param, SubMenu *menu) {
    call_rfu_testStatusFlags_result exit_request = call_rfu_testStatusFlags(RFU_STATUS_EXIT_REQUEST);

    if (!exit_request.z) {
        /* Exit requested: clear the pending status bit and record it in the submenu state. */
        call_clearStatusBits(RFU_STATUS_EXIT_PENDING);
        set_submenu_state(menu, SUBMENU_STATE_EXIT_REQUESTED);
        return redraw_connected_players(menu);
    }

    bool flag_byte_clear = call_test0x200bc50_0x5_813D60C_submenu_selectNetworkScript();
    if (!flag_byte_clear) {
        /* Nothing to select, just redraw. */
        return redraw_connected_players(menu);
    }

    /* Play the exit sound, then pick the script from the status bits. */
    play_sound_effect(SOUND_EXIT_SUBMENU, sound_param);
    u32 script_id = NETWORK_SCRIPT_PRIMARY;
    call_rfu_testStatusFlags_result primary = call_rfu_testStatusFlags(RFU_STATUS_PRIMARY_SCRIPT);
    if (primary.z) {
        script_id = NETWORK_SCRIPT_SECONDARY;
        call_rfu_testStatusFlags_result secondary = call_rfu_testStatusFlags(RFU_STATUS_SECONDARY_SCRIPT);
        if (secondary.z) {
            script_id = NETWORK_SCRIPT_FALLBACK;
        }
    }

    /* Run the chosen network script, mark the submenu state, then redraw. */
    run_chatbox_script_for_state(script_id, script_id);
    set_submenu_state(menu, SUBMENU_STATE_SCRIPT_STARTED);
    return redraw_connected_players(menu);
}

Next submenu_selectNetworkScript(void) {
    /* The original pushes r4-r7 and pops them on return; the calls clobber them, so restore. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    /* The status checks leave the wireless status block's address here on every path;
     * set it first so that later callees can still overwrite it. */
    R3 = A_eS200BC50;
    R2 = submenu_select_network_script_body(R2, G(SubMenu, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkSessionStep_804952C ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SlotIconValues draw_lobby(SubMenu *menu);
void begin_lobby_session(SubMenu *menu);

/* Start a new session once the chatbox flag is set. */
static SlotIconValues start_session_step(SubMenu *menu) {
    if (chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        begin_lobby_session(menu);
    }
    return draw_lobby(menu);
}

Next rfu_initLinkSessionStep_804952C(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SlotIconValues icons = start_session_step(G(SubMenu, R5));
    R2 = icons.flagBaseOrLayer;
    R3 = icons.order;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_fadeAndSetState50OnSub8049704_8049582 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);
bool tick_rfu_connection(void);

/* Poll the link. When it is finished, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
void battle_check_fade_and_step(SubMenu *menu) {
    if (tick_rfu_connection()) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LOBBY_FADE_50;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_fadeAndSetState50OnSub8049704_8049582(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    battle_check_fade_and_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenLoadGraphics_804959C ── */
u32 screen_fade_active_flag(void);
u32 load_init_data_blocks(u32 stack_word);
u32 battle_resetStateAndSetMainJump(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_STILL_ACTIVE = 1 /* active flag of the first screen fade slot */
};

/* While the screen fade is running, keep the battle running one frame at a time.
 * Once it is over, load the fixed graphics blocks and reset the battle state,
 * which switches the main mode.
 * The values other than the scratch word are only handed on to the frame step.
 * The scratch word is read again after the graphics copy, which may change it.
 * init_data_blocks is set from the last copy_init_data_blocks call; it stays as it is when there is none. */
void wait_fade_then_load_graphics(u32 frame_object, u32 *init_data_blocks) {
    if (screen_fade_active_flag() == FADE_STILL_ACTIVE) {
        battle_stepFrame_body(frame_object);
        return;
    }

    *init_data_blocks = load_init_data_blocks(0);
    battle_resetStateAndSetMainJump();
}

/* 0804959C: bl IsScreenFadeActive; beq -> battle_stepFrame, else copy + reset. */
Next battle_waitFadeThenLoadGraphics_804959C(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    R3 = 0;
    wait_fade_then_load_graphics(R5, &R2);
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_startFadeAndSetState58_80495B4 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);
bool connection_state_step(SubMenu *menu);

/* Poll the link. When it is finished, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void wait_link_then_fade_58(SubMenu *menu) {
    if (connection_state_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LOBBY_FADE_58;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_startFadeAndSetState58_80495B4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_link_then_fade_58(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_loadTilesDuringFadeOrRun ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    PALETTE_BLOCK_BYTES = 32 /* size of the second block copied, left behind by the copy */
};

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_sprite_loadTilesDuringFadeOrRun(void) {
    copy_init_data_blocks();
}

u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr);
/* generated wrapper: t1_setMainState1cWithArg calls its typed function set_main_state_1c_with_arg directly (C values, no guest registers) */
static inline void call_t1_setMainState1cWithArg_sprite_loadTilesDuringFadeOrRun(u32 argument) {
    u32 state_index_ptr;
    set_main_state_1c_with_arg(argument, &state_index_ptr);
}

/* If the screen fade check returns 1, run one battle frame. Otherwise copy the tile
 * and palette data and switch to the main state that follows the fade.
 * Returns whether the graphics were loaded. */
bool load_tiles_or_run_frame(u32 carried_5) {
    if (screen_fade_active_flag() == 1) {
        battle_stepFrame_body(carried_5);
        return false;
    }

    call_copyMemory_8001850_sprite_loadTilesDuringFadeOrRun();
    call_t1_setMainState1cWithArg_sprite_loadTilesDuringFadeOrRun(A_game_resetStateAndSetMode_8039570 + 1);
    return true;
}

/* sprite_loadTilesDuringFadeOrRun (080495CE): no results of its own; the callees' leftovers stand. */
Next sprite_loadTilesDuringFadeOrRun(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    R3 = 0;
    bool loaded = load_tiles_or_run_frame(R5);
    R2 = set_or_kept(loaded, PALETTE_BLOCK_BYTES, R2);
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_startFadeAndSetState60_80495EC ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);
bool connection_state_step(SubMenu *menu);

/* Poll the link. When it is finished, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void battle_startFadeAndSetState60(SubMenu *menu) {
    if (connection_state_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LOBBY_FADE_60;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_startFadeAndSetState60_80495EC(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    battle_startFadeAndSetState60(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setState4AfterScreenFade_8049606 ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    STATE_AFTER_FADE = 4, /* state entered once the screen fade has finished */
};

/* Once the first screen fade is no longer running, moves the record to the
 * post-fade state and resets the byte after it. Runs one battle frame either way.
 * The carried values are only handed on to the frame step, whose register results
 * are returned to the caller. */
void step_battle_frame_after_fade(Rec_step_battle_frame_with_fade_sub_8049606_r5 *state) {
    if (screen_fade_active_flag() != 1) {
        state->unk_00 = STATE_AFTER_FADE;
        state->unk_01 = 0;
    }
    /* the fade check always leaves 0 as the frame step's second value */
    battle_stepFrame_body((uintptr_t)state);
}

/* battle_setState4AfterScreenFade_8049606(r2, r4..r9, r11, r12) -> r2, r3, r8, r9, r11, r12 from the frame step; r6 is kept */
Next battle_setState4AfterScreenFade_8049606(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    step_battle_frame_after_fade(G(Rec_step_battle_frame_with_fade_sub_8049606_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_fadeAndSetState68OnSub80496B4_804961C ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);
bool connection_state_step(SubMenu *menu);

/* Poll the link. When it is finished, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void wait_link_then_fade_68(SubMenu *menu) {
    if (connection_state_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LOBBY_FADE_68;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_fadeAndSetState68OnSub80496B4_804961C(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_link_then_fade_68(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8049636 ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_SLOT_ACTIVE = 1,       /* active flag of a fade that is still running */
    BATTLE_STATE_FADE_DONE = 4, /* state entered once the fade is no longer running */
    BATTLE_SUBSTATE_START = 0
};

/* Frame step gated on the screen fade: once the first fade slot is no longer
 * running, move the state byte pair on to the post-fade state. In both cases
 * run one battle frame. The carried values are only handed on to the frame step. */
void fade_gated_frame_step(Rec_fade_gated_frame_step_r5 *state) {
    if (screen_fade_active_flag() != FADE_SLOT_ACTIVE) {
        state->unk_00 = BATTLE_STATE_FADE_DONE;
        state->unk_01 = BATTLE_SUBSTATE_START;
    }

    /* the second argument is the zero that the fade check leaves for the frame step */
    battle_stepFrame_body((uintptr_t)state);
}

/* sub_8049636: thin adapter. */
Next sub_8049636(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    fade_gated_frame_step(G(Rec_fade_gated_frame_step_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkStateAndCheckDone_804964C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3;
    Rec_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C_r5 *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C
call_dispatch_803C620_rfu_stepLinkStateAndCheckDone_804964C(u32 r2, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C){
        R0, R1,  R2,  R3, G(Rec_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C_r5, R5), R6, R7, R8,
        R9, R10, R11, R12};
}

void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_stepLinkStateAndCheckDone_804964C(void) {
    set_rfu_state_ended();
}

void init_link_hardware(void);
/* generated wrapper: rfu_initLinkSession_8147F98 calls its typed function init_link_hardware directly (C values, no guest registers) */
static inline void call_sub_8147F98_rfu_stepLinkStateAndCheckDone_804964C(void) {
    init_link_hardware();
}

/* Step the RFU link state machine once. The step is done when dispatch returns
 * a nonzero state with r1 clear. Then mark the RFU state ended, store the
 * per-state byte from the table at dword_804967C into the link struct at
 * [r5 + 1], and run the post-step hook. Otherwise run only the hook.
 * Callers see no result; the original's r0 return value is clobbered. */
static void rfu_step_link_state_and_check_done(u32 a2, u32 a5, u32 a6, u32 a8, u32 a9, u32 a11, u32 a12) {
    call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C step =
        call_dispatch_803C620_rfu_stepLinkStateAndCheckDone_804964C(a2, a5, a6, a8, a9, a11, a12);

    u32 link_state = step.r0;
    bool step_done = (step.r1 == 0) && (step.r0 != 0);

    if (!step_done) {
        call_sub_8147F98_rfu_stepLinkStateAndCheckDone_804964C();
        return;
    }

    call_rfu_setStateEnded_rfu_stepLinkStateAndCheckDone_804964C();

    /* r5 is whatever dispatch left in it, as the original uses it here. */
    u8 next_byte = dword_804967C[link_state];
    step.r5->unk_01 = next_byte;
    call_sub_8147F98_rfu_stepLinkStateAndCheckDone_804964C();
}

Next rfu_stepLinkStateAndCheckDone_804964C(void) {
    rfu_step_link_state_and_check_done(R2, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchRequest ── */
LinkStateResult step_link_state(void);
void set_rfu_state_ended(void);
void set_rfu_state_after_request(void);
void rfu_tick_connection_state(void);

/* Run one step of the link and tick the connection. When the link step reports a request, end the
 * link state, send the menu to the step for that request, and return true. */
bool rfu_dispatch_request(SubMenu *menu) {
    LinkStateResult link = step_link_state();
    bool new_step = link.busy == FALSE && link.request != 0;

    if (new_step) {
        set_rfu_state_ended();
        switch (link.request) {
        case LINK_REQUEST_1:
            menu->JumpOffset01 = LOBBY_REQUEST_1;
            set_rfu_state_after_request();
            break;
        case LINK_REQUEST_2:
            menu->JumpOffset01 = LOBBY_REQUEST_2;
            break;
        }
    }
    rfu_tick_connection_state();
    return new_step;
}

Next rfu_dispatchRequest(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = rfu_dispatch_request(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_checkLinkReadyOrSetState4C_80496B4 ── */
void set_rfu_state_after_request(void);
void rfu_tick_connection_state(void);
LinkStateResult step_link_state(void);
FlagByteRead read_eS200BC50_flag_byte(void);

/* Advance the wait for the link by one frame. Returns true when the wait is over: the link step
 * is not busy and the link's flag byte is clear. Until then the connection is ticked. */
bool connection_state_step(SubMenu *menu) {
    LinkStateResult link = step_link_state();

    if (link.busy == FALSE) {
        if (link.request == LINK_REQUEST_1) {
            menu->JumpOffset01 = LOBBY_REQUEST_1;
            set_rfu_state_after_request();
        } else if (read_eS200BC50_flag_byte().value == 0) {
            return true;
        }
    }
    rfu_tick_connection_state();
    return false;
}

Next rfu_checkLinkReadyOrSetState4C_80496B4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = connection_state_step(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchThenCheckS200BC50Byte5_8049704 ── */
LinkStateResult step_link_state(void);
void rfu_tick_connection_state(void);
FlagByteRead read_eS200BC50_flag_byte(void);

/* Run one step of the link. Returns true when the link's flag byte is clear. Until then the
 * connection is ticked. */
bool tick_rfu_connection(void) {
    step_link_state();
    if (read_eS200BC50_flag_byte().value == 0) {
        return true;
    }
    rfu_tick_connection_state();
    return false;
}

Next rfu_dispatchThenCheckS200BC50Byte5_8049704(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = tick_rfu_connection();
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchStateHandler_804971C ── */
void run_battle_screen_setup(SubMenu *menu, u32 caller_value, u32 text_param);
void fade_out_then_init(u32 script_context, SubMenu *module);
void chatbox_gated_init(BattleObject *obj);
void run_chip_select_menu(Rec_chip_select_cursor_move_menu *menu, u32 sound_param, u32 script_param);
void battle_wait_chatbox_then_init(BattleWaitModuleState *state);
void init_battle_module_state(SubMenu *module_state);
void chatbox_update_input(SubMenu *menu);
void battle_pre_init_setup(BattlePreInitState *state);
void init_battle_work_area_battle_workInit_80498D4(BattleObject *work);
void init_battle_module(SubMenu *modulePtr);
void chip_select_run_state_step(ChipSelectMenu *menu, u32 sound_param, u32 chatbox_value, u32 script_extra_arg);
void battle_setup_start_transition(SubMenu *menu);
void battle_beginSetup_body(SubMenu *module_state);
void chatbox_step_state(Chatbox *chatbox);
void battle_setupBegin_body(BattleSetupState *state);
void close_chatbox_after_fade(Rec_init_battle_scene_sub_8129248_state_r5 *chatbox, u32 caller_word_a, u32 caller_word_b,
                              u32 caller_high_a, u32 caller_high_b, u32 caller_high_c, u32 caller_high_d);

/* Selectors of off_8049730 (a byte offset; the ROM words, in order: 0x08049771, 0x080497d1, 0x080497ef, 0x08049809, 0x08049845, 0x0804986f, 0x08049889, 0x080498ab, 0x080498d5, 0x080498e5, 0x080498f9, 0x08049935, 0x0804996b, 0x08049985, 0x080499af, 0x080499cf). */
enum {
    RUN_SCENE_ENTER = 0,
    RUN_BATTLE_FADE_OUT_THEN_INIT_MODULE = 4,
    RUN_CHATBOX_GATED_SUBSTATE_STEP = 8,
    RUN_SUBMENU_HANDLE_INPUT_AND_DRAW = 12,
    RUN_BATTLE_WAIT_CHATBOX_THEN_INIT = 16,
    RUN_INIT_BATTLE_MODULE = 20,
    RUN_CHATBOX_INPUT_HANDLER = 24,
    RUN_BATTLE_PRE_INIT_SETUP_STATE = 28,
    RUN_BATTLE_WORK_INIT = 32,
    RUN_BATTLE_INIT_MODULE_WAIT_CHATBOX_FLAG = 36,
    RUN_CHIP_SELECT_RUN_STATE_STEP_ONCE = 40,
    RUN_BATTLE_SETUP_START_TRANSITION = 44,
    RUN_BATTLE_BEGIN_SETUP = 48,
    RUN_CHATBOX_STEP_STATE = 52,
    RUN_BATTLE_SETUP_BEGIN = 56,
    RUN_CHATBOX_CLOSE_FADE_HANDLER = 60,
};

/* Run the handler of the current scene state. The selector is a byte offset into the handler table. */
void chatbox_dispatch(SubMenu *scene, u32 sound_param, u32 caller_value, u32 caller_word_a, u32 caller_word_b,
                      u32 text_param, u32 caller_high_b, u32 caller_high_c, u32 caller_high_d) {
    switch (scene->JumpOffset01) {
    case RUN_SCENE_ENTER:
        run_battle_screen_setup(scene, caller_value, text_param);
        break;
    case RUN_BATTLE_FADE_OUT_THEN_INIT_MODULE:
        fade_out_then_init(caller_value, scene);
        break;
    case RUN_CHATBOX_GATED_SUBSTATE_STEP:
        chatbox_gated_init((BattleObject *)scene);
        break;
    case RUN_SUBMENU_HANDLE_INPUT_AND_DRAW:
        run_chip_select_menu((Rec_chip_select_cursor_move_menu *)scene, sound_param, text_param);
        break;
    case RUN_BATTLE_WAIT_CHATBOX_THEN_INIT:
        battle_wait_chatbox_then_init((BattleWaitModuleState *)scene);
        break;
    case RUN_INIT_BATTLE_MODULE:
        init_battle_module_state(scene);
        break;
    case RUN_CHATBOX_INPUT_HANDLER:
        chatbox_update_input(scene);
        break;
    case RUN_BATTLE_PRE_INIT_SETUP_STATE:
        battle_pre_init_setup((BattlePreInitState *)scene);
        break;
    case RUN_BATTLE_WORK_INIT:
        init_battle_work_area_battle_workInit_80498D4((BattleObject *)scene);
        break;
    case RUN_BATTLE_INIT_MODULE_WAIT_CHATBOX_FLAG:
        init_battle_module(scene);
        break;
    case RUN_CHIP_SELECT_RUN_STATE_STEP_ONCE:
        chip_select_run_state_step((ChipSelectMenu *)scene, sound_param, caller_value, text_param);
        break;
    case RUN_BATTLE_SETUP_START_TRANSITION:
        battle_setup_start_transition(scene);
        break;
    case RUN_BATTLE_BEGIN_SETUP:
        battle_beginSetup_body(scene);
        break;
    case RUN_CHATBOX_STEP_STATE:
        chatbox_step_state((Chatbox *)scene);
        break;
    case RUN_BATTLE_SETUP_BEGIN:
        battle_setupBegin_body((BattleSetupState *)scene);
        break;
    case RUN_CHATBOX_CLOSE_FADE_HANDLER:
        close_chatbox_after_fade((Rec_init_battle_scene_sub_8129248_state_r5 *)scene, caller_word_a, caller_word_b,
                                 text_param, caller_high_b, caller_high_c, caller_high_d);
        break;
    default: /* past the handler table */
        break;
    }
}

/* chatbox_dispatchStateHandler_804971C(r5 = scene) */
Next chatbox_dispatchStateHandler_804971C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r11 = R11;
    chatbox_dispatch(G(SubMenu, R5), R2, R4, R6, R7, R8, R9, R11, R12);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}
