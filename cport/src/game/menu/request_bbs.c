/*
 * menu/request_bbs.c
 * The bulletin boards: open a board, list messages and show one.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── reqBBS_813E07C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_813E07C(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Bytes from one frame-counter entry of the table to the next. */
enum { REQ_BBS_TABLE_ENTRY_SIZE = 0x24 };

/* Zero the request record, store the slot index in its Unk_04 byte, and point
 * its frame counter at the table entry for that slot.
 * Returns the table base. */
u32 reset_req_bbs(u32 slot) {
    struct ReqBBS2001150 *req = (struct ReqBBS2001150 *)&eReqBBS2001150;

    call_ZeroFillByWord_reqBBS_813E07C(A_eReqBBS2001150, sizeof(struct ReqBBS2001150));
    req->Unk_04 = slot;
    req->FrameCounter = A_off_813DF74 + slot * REQ_BBS_TABLE_ENTRY_SIZE;
    return A_off_813DF74;
}

/* reqBBS_813E07C(r0 = slot) -> r2 */
Next reqBBS_813E07C(void) {
    R2 = reset_req_bbs(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_cb_draw_813E0A4 ── */
/* Draw callback for the BBS request screen: dispatch on the current screen state.
 * The state byte is a byte offset into the original table of draw handlers
 * (the stored values are multiples of 4). */

enum {
    DRAW_STATE_SETUP = 0x00,
    DRAW_STATE_BOARD = 0x04,
    DRAW_STATE_EXIT = 0x08,
    DRAW_STATE_SHOW_REQUEST = 0x0C,
    DRAW_STATE_CONFIRM_REQUEST = 0x10,
    DRAW_STATE_CLOSE_WINDOW = 0x14,
    DRAW_STATE_FADE_CHECK = 0x18,
    DRAW_STATE_SCROLL_IN = 0x1C,
    DRAW_STATE_FINISH_TEXT = 0x20,
    DRAW_STATE_SLIDE_PANEL = 0x24,
    DRAW_STATE_WAIT_FADE = 0x28
};

void reqBBS_static_draw(ReqBBSGui *gui);
void reqBBS_draw_body(ReqBBSGui *gui, u32 r2);
void draw_request_bbs(ReqBBSGui *gui);
void reqBBS_draw_step(ReqBBSGui *gui);
void reqbbs_draw_step(ReqBBSGui *gui);
void reqBBS_draw_frame(ReqBBSGui *gui);
void request_bbs_draw(ReqBBSGui *state_ptr);
void reqBBS_draw_frame_reqBBS_draw_813E450(ReqBBSGui *request);
void reqBBS_draw_step_reqBBS_draw_813E4AC(ReqBbsScreen *req);
void reqBBS_draw_frame_reqBBS_draw_813E4F4(ReqBBSGui *obj);
void request_bbs_draw_reqBBS_draw_813E3F4(ReqBBSGui *requestState);

/* Run this frame's draw step. The board step also receives a value carried over
 * from the caller of the draw callback. */
static void reqBBS_draw_dispatch(ReqBBSGui *gui, u32 carried_value) {
    switch (eReqBBS2001150) {
    case DRAW_STATE_SETUP:
        reqBBS_static_draw((ReqBBSGui *)&eReqBBS2001150);
        break;
    case DRAW_STATE_BOARD:
        reqBBS_draw_body(gui, carried_value);
        break;
    case DRAW_STATE_EXIT:
        draw_request_bbs(gui);
        break;
    case DRAW_STATE_SHOW_REQUEST:
        reqBBS_draw_step(gui);
        break;
    case DRAW_STATE_CONFIRM_REQUEST:
        reqbbs_draw_step(gui);
        break;
    case DRAW_STATE_CLOSE_WINDOW:
        reqBBS_draw_frame((ReqBBSGui *)&eReqBBS2001150);
        break;
    case DRAW_STATE_FADE_CHECK:
        request_bbs_draw(gui);
        break;
    case DRAW_STATE_SCROLL_IN:
        reqBBS_draw_frame_reqBBS_draw_813E450((ReqBBSGui *)&eReqBBS2001150);
        break;
    case DRAW_STATE_FINISH_TEXT:
        reqBBS_draw_step_reqBBS_draw_813E4AC((ReqBbsScreen *)&eReqBBS2001150);
        break;
    case DRAW_STATE_SLIDE_PANEL:
        reqBBS_draw_frame_reqBBS_draw_813E4F4((ReqBBSGui *)&eReqBBS2001150);
        break;
    case DRAW_STATE_WAIT_FADE:
        request_bbs_draw_reqBBS_draw_813E3F4(gui);
        break;
    default:
        /* not a screen state: past the handler table */
        break;
    }
}

/* reqBBS_cb_draw_813E0A4() */
Next reqBBS_cb_draw_813E0A4(void) {
    u32 held4 = R4, held5 = R5, held6 = R6, held7 = R7, held8 = R8, held9 = R9, held12 = R12;
    R5 = A_eReqBBS2001150;
    reqBBS_draw_dispatch(G(ReqBBSGui, R5), held9);
    R4 = held4, R5 = held5;
    R6 = held6, R7 = held7;
    R8 = held8, R9 = held9;
    R12 = held12;
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_draw_813E0F8 ── */
ReqBBSGui *reqBBS_rebuild_request_entries(ReqBBSGui *gui);
void load_bbs_board_vram(Rec_load_bbs_board_vram_board_r5 *board);
void load_bbs_background(ReqBBSGui *object);
void decompress_bbs_set(Rec_decompress_bbs_set_r5 *request);
void reqBBS_draw_entry_lines(u32 entry_index, Rec_reqBBS_draw_entry_lines_requester *requester);
void request_bbs_text(Rec_request_bbs_text_obj *obj);
void clear_render_info(void);
void clear_render_mosaic_size(void);
u32 apply_overlay_palette(u32 entry_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
void draw_header_text(ReqBBSGui *gui);

enum {
    BBS_OVERLAY_PALETTE = 0x17,
    BBS_ENTRY_FADE_TYPE = 8,
    BBS_ENTRY_FADE_STEP = 0x10,
    BBS_STATE_SHOW_LIST = 4,
    BBS_STATE_NO_LIST = 0x28,
    BBS_ENTRY_ANIMATION_TIMER = 5,
    BBS_LCD_CONTROL_SHOW_LIST = 0x5E40,
    BBS_LCD_CONTROL_NO_LIST = 0x5F40,
};

/* reqBBS_static_draw_813E0F8: resets the request-list GUI state, redraws the static
 * parts of the screen, and picks the next state from the request count and new-request byte. */
void reqBBS_static_draw(ReqBBSGui *gui) {
    /* Clear the animation timers, cursor and page positions. */
    gui->AnimationTimer0 = 0;
    gui->CursorPos = 0;
    gui->PagePos = 0;
    gui->PrevPagePos = 0;
    gui->CursorAnimStep = 0;
    gui->UnkState_0B = 0;

    /* Redraw the static screen parts. */
    load_bbs_board_vram((Rec_load_bbs_board_vram_board_r5 *)gui);
    gui = reqBBS_rebuild_request_entries(gui);
    load_bbs_background(gui);
    decompress_bbs_set((Rec_decompress_bbs_set_r5 *)gui);

    reqBBS_draw_entry_lines(gui->PagePos, (Rec_reqBBS_draw_entry_lines_requester *)gui);
    request_bbs_text((Rec_request_bbs_text_obj *)gui);

    clear_render_info();
    clear_render_mosaic_size();
    apply_overlay_palette(BBS_OVERLAY_PALETTE);
    ScreenFadeResult fade = set_screen_fade(BBS_ENTRY_FADE_TYPE, BBS_ENTRY_FADE_STEP, 0);

    /* Spawn the sprite records; the walk starts with what the fade setup produced. */
    walk_emotion_records(byte_813DBDC, fade.timer, fade.fade_params);

    if (gui->NumRequests != 0 && gui->NumNewRequests == 0) {
        /* Show the list, with the header text of the entry under the cursor. */
        gui->SubsystemJumpTableOffset = BBS_STATE_SHOW_LIST;
        gui->AnimationTimer0 = BBS_ENTRY_ANIMATION_TIMER;
        draw_header_text(gui);
        eToolkit.RenderInfoPtr->LCDControl = BBS_LCD_CONTROL_SHOW_LIST;
    } else {
        /* No requests, or the new-request byte is set: skip the header text. */
        gui->SubsystemJumpTableOffset = BBS_STATE_NO_LIST;
        gui->AnimationTimer0 = BBS_ENTRY_ANIMATION_TIMER;
        eToolkit.RenderInfoPtr->LCDControl = BBS_LCD_CONTROL_NO_LIST;
    }
}

/* reqBBS_static_draw_813E0F8: r5 = GUI struct pointer, r10 = toolkit (fixed). */
Next reqBBS_static_draw_813E0F8(void) {
    reqBBS_static_draw(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E188 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_reqBBS_draw_813E188(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_draw_813E188(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void bbs_request_from_input(u32 fade_params, ReqBBSGui *gui);

void reqBBS_update_and_queue(ReqBBSGui *bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline ReqBBSGui *call_reqBBS_813E534(ReqBBSGui *bbs) {
    reqBBS_update_and_queue(bbs);
    return bbs;
}

struct bbs_entry_regs reqbbs_stream_and_queue(u32 entry_r0, u32 entry_r1, u32 entry_r2, u32 entry_r3, ReqBBSGui *obj);
/* generated wrapper: reqBBS_813EDE4 calls its typed function reqbbs_stream_and_queue directly (C values, no guest registers) */
static inline void call_reqBBS_813EDE4(ReqBBSGui *obj) {
    reqbbs_stream_and_queue(0, 0, 0, 0, obj);
}

/* reqBBS_draw_813E188: per-frame draw for the BBS request screen. */

enum {
    BBS_LCD_CONTROL = 0x1F40, /* LCD control value for the BBS screen */
    FADE_COUNTER_STEP = 8     /* how far the fade counter drops each frame */
};

/* Steps the fade counter down while it is nonzero, and mirrors the high
 * nibble of the new value into the blend fade level. */
static void step_toolkit_fade_counter(void) {
    S2009740 *state = eToolkit.Unk2009740_Ptr;
    u8 counter = state->Unk_06;
    if (counter != 0) {
        u32 next = counter - FADE_COUNTER_STEP;
        state->Unk_06 = next;
        state->BlendFadeLevel = next >> 4;
    }
}

/* Draws one frame of the request board. */
void reqBBS_draw_body(ReqBBSGui *gui, u32 fade_params) {
    call_SetRenderInfoLCDControl_reqBBS_draw_813E188(BBS_LCD_CONTROL);
    step_toolkit_fade_counter();

    /* Latch the cursor and page positions for the renderer. */
    u16 cursor = gui->CursorPos;
    gui->PrevCursorPos = cursor;
    u16 page = gui->PagePos;
    gui->PrevPagePos = page;

    /* Handle the board's input unless the screen fade flag reads 1. */
    if (!call_IsScreenFadeActive_reqBBS_draw_813E188()) {
        bbs_request_from_input(fade_params, gui);
    }

    gui = call_reqBBS_813E534(gui);
    call_reqBBS_813EDE4(gui);
}

/* reqBBS_draw_813E188: r2 r5 r10 lr -> r10 r11 */
Next reqBBS_draw_813E188(void) {
    u32 kept_r5 = R5;
    reqBBS_draw_body(G(ReqBBSGui, R5), R2);
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E1C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reqBBS_update_and_queue(ReqBBSGui *bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline void call_reqBBS_813E534_reqBBS_draw_813E1C8(ReqBBSGui *bbs) {
    reqBBS_update_and_queue(bbs);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_draw_813E1C8(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_reqBBS_draw_813E1C8(void) {
    unlock_player_after_nonnpc_dialogue();
}

u32 reset_to_opening_state(void);
/* generated wrapper: resetGameStateToOpening_8005F84 calls its typed function reset_to_opening_state directly (C values, no guest registers) */
static inline void call_resetGameStateToOpening_8005F84_reqBBS_draw_813E1C8(void) {
    reset_to_opening_state();
}

enum {
    REQUEST_BBS_EXIT_LCD_CONTROL = 0x1F40, /* LCD control value set while leaving the board */
    REQUEST_BBS_SLOT_EMPTY = 0xFF          /* marker for an unused slot byte */
};

/* Text-related pointers of the request board, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u32 *NewRequestCount; /* receives the number of new requests */
} DrawRequestBbsTextPointers;

/* Clear the request-BBS slot table: bytes 1, 3, 5 and 7 are marked empty,
 * and the other slot bytes and the two trailing bytes are set to 0. */
static void reset_request_bbs_slots(S200F3A0 *table) {
    Rec_reset_request_bbs_slots_slots *slots = (Rec_reset_request_bbs_slots_slots *)table;
    slots->unk_09 = 0;
    slots->unk_0A = 0;
    slots->unk_01 = REQUEST_BBS_SLOT_EMPTY;
    slots->unk_05 = REQUEST_BBS_SLOT_EMPTY;
    slots->unk_03 = REQUEST_BBS_SLOT_EMPTY;
    slots->unk_07 = REQUEST_BBS_SLOT_EMPTY;
    slots->unk_00 = 0;
    slots->unk_04 = 0;
    slots->unk_02 = 0;
    slots->unk_06 = 0;
}

/* Clear the three request-BBS counter bytes. */
static void reset_request_bbs_counters(S2009740 *counters) {
    counters->BlendControlLow = 0;
    counters->BlendFadeLevel = 0;
    counters->Unk_06 = 0;
}

/* Exit step of the request board: once the screen fade has ended, record the new
 * request count, release the player, clear the board state and go back to the
 * opening game state. */
void draw_request_bbs(ReqBBSGui *gui) {
    eToolkit.RenderInfoPtr->LCDControl = REQUEST_BBS_EXIT_LCD_CONTROL;
    call_reqBBS_813E534_reqBBS_draw_813E1C8(gui);

    /* Wait while the screen fade is still active. */
    if (call_IsScreenFadeActive_reqBBS_draw_813E1C8()) {
        return;
    }
    DrawRequestBbsTextPointers *text_pointers = (DrawRequestBbsTextPointers *)gui->TwoTextRelatedPointers;
    *text_pointers->NewRequestCount = gui->NumNewRequests;

    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_reqBBS_draw_813E1C8();

    reset_request_bbs_slots(eToolkit.Unk200f3a0_Ptr);
    reset_request_bbs_counters(eToolkit.Unk2009740_Ptr);

    call_resetGameStateToOpening_8005F84_reqBBS_draw_813E1C8();
}

Next reqBBS_draw_813E1C8(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    draw_request_bbs(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E224 ── */
ReqBBSGui *chatbox_request_bbs(u16 *script_array, u32 script_index, u32 row_tiles, ReqBBSGui *caller_gui);
u32 draw_reqbbs_chatbox(u32 kept_r5);
void draw_header_text(ReqBBSGui *gui);
void reqBBS_update_and_queue(ReqBBSGui *bbs);

enum {
    BOARD_DISPLAY_CONTROL = 0x5F40, /* display control value while the board is drawn */
    BLEND_SCROLL_STEP = 8,          /* per-frame advance of the blend counter */
    WINDOW_OPEN_STEP = 8,           /* per-frame growth of window 1 at each edge */
    BOARD_TEXT_PARAM1 = 4,          /* second text parameter of the request script */
    GUI_STATE_SHOWING_TEXT = 0x10   /* screen state after the request text is opened */
};

/* reqBBS_draw_813E224: per-frame draw step for the reqBBS board screen.
 * Advances the blend fade and opens window 1, counts down the animation timer,
 * and when it runs out, shows the selected request's text and header. */
void reqBBS_draw_step(ReqBBSGui *gui) {
    S2009740 *layer;
    S200F3A0 *window;
    s32 timer;

    eToolkit.RenderInfoPtr->LCDControl = BOARD_DISPLAY_CONTROL;

    /* The blend fade level is the counter divided by 16. */
    layer = eToolkit.Unk2009740_Ptr;
    {
        u32 scroll = layer->Unk_06 + BLEND_SCROLL_STEP;
        layer->Unk_06 = scroll;
        layer->BlendFadeLevel = scroll >> 4;
    }

    /* Move the window's top and bottom edges apart. */
    window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top -= WINDOW_OPEN_STEP;
    window->Win1Bottom += WINDOW_OPEN_STEP;

    timer = gui->AnimationTimer0 - 1;
    gui->AnimationTimer0 = timer;

    /* When the timer has run out, open the request text and draw the header. */
    if (timer <= 0) {
        u32 page_pos, cursor_pos, entry_index, entry_id, row_tiles;
        Rec_reqBBS_draw_step_textPtrs *text_pointers;
        Chatbox *chatbox = eToolkit.ChatboxPtr;

        chatbox->TextParam1 = BOARD_TEXT_PARAM1;

        page_pos = gui->PagePos;
        cursor_pos = gui->CursorPos;
        entry_index = cursor_pos + page_pos;

        text_pointers = ((Rec_reqBBS_draw_step_textPtrs *)gui->TwoTextRelatedPointers);
        entry_id = reqBBS_eRequestEntriesIDs[entry_index];
        row_tiles = off_813E294[gui->Unk_04];

        gui = chatbox_request_bbs(text_pointers->unk_04, entry_id, row_tiles, gui);
        draw_reqbbs_chatbox((uintptr_t)gui);
        draw_header_text(gui);

        gui->SubsystemJumpTableOffset = GUI_STATE_SHOWING_TEXT;
    }

    reqBBS_update_and_queue(gui);
}

/* reqBBS_draw_813E224(r5 = gui) -> r10 r11 (r10 unchanged; r11 comes from callees) */
Next reqBBS_draw_813E224(void) {
    u32 kept_r8 = R8, kept_r9 = R9;
    u32 gui = R5;
    reqBBS_draw_step(G(ReqBBSGui, gui));
    R5 = gui;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E2AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_draw_813E2AC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_draw_813E2AC(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_reqBBS_draw_813E2AC(u32 flag) {
    story_flag_clear(flag);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_reqBBS_draw_813E2AC(void) {
    hide_chatbox_visible();
}

ReqBBSGui *reqBBS_rebuild_request_entries(ReqBBSGui *gui);

void reqBBS_update_and_queue(ReqBBSGui *bbs);

void queue_bbs_tile_transfer(void);
/* generated wrapper: reqBBS_813ED40 calls its typed function queue_bbs_tile_transfer directly (C values, no guest registers) */
static inline void call_reqBBS_813ED40(void) {
    queue_bbs_tile_transfer();
}

void load_bbs_background(ReqBBSGui *gui);

enum {
    FADE_PROGRESS_FULL_reqBBS_draw_813E2AC = 0x40,
    FADE_PROGRESS_STEP_reqBBS_draw_813E2AC = 8,
    BBS_WIN1_INSIDE_LAYERS_reqBBS_draw_813E2AC = 0x1B,
    REQUEST_SELECTED_CHATBOX_FLAG = 0x8,
    STATE_OFFSET_SHOW_ENTRY = 0x14,
    SHOW_ENTRY_TIMER_FRAMES = 6,
    SHOW_ENTRY_BLEND_CONTROL = 0xF7,
    SHOW_ENTRY_BLEND_LEVEL = 4
};

/* Text data of the request BBS, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 FirstEntryFlag; /* event flag that request ID 0 maps to */
} ReqBbsTextData;

/* Draw state of the request BBS: advance the fade-in, then either show the request
 * entry under the cursor (when the chatbox flag is set) or redraw the idle screen. */
void reqbbs_draw_step(ReqBBSGui *gui) {
    /* Grow the fade progress in steps, using a sixteenth of it as the blend level. */
    S2009740 *fade = eToolkit.Unk2009740_Ptr;
    if (fade->Unk_06 < FADE_PROGRESS_FULL_reqBBS_draw_813E2AC) {
        u8 progress = fade->Unk_06 + FADE_PROGRESS_STEP_reqBBS_draw_813E2AC;
        fade->Unk_06 = progress;
        fade->BlendFadeLevel = progress >> 4;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = BBS_WIN1_INSIDE_LAYERS_reqBBS_draw_813E2AC;
    }

    /* Chatbox flag not set: idle screen. */
    if (call_chatbox_mask_eFlags2009F38_reqBBS_draw_813E2AC(REQUEST_SELECTED_CHATBOX_FLAG)) {
        reqBBS_update_and_queue(gui);
        call_reqBBS_813ED40();
        return;
    }

    /* Find the request entry under the cursor and clear its event flag if it is set. */
    u32 entry_index = gui->PagePos + gui->CursorPos;
    u32 first_entry_flag = ((const ReqBbsTextData *)gui->TwoTextRelatedPointers)->FirstEntryFlag;
    u32 flag = reqBBS_eRequestEntriesIDs[entry_index] + first_entry_flag;
    if (!call_TestEventFlag_reqBBS_draw_813E2AC(flag)) {
        call_ClearEventFlag_reqBBS_draw_813E2AC(flag);
    }

    /* Switch to the active request screen. */
    call_chatbox_8040818_reqBBS_draw_813E2AC();
    reqBBS_rebuild_request_entries(gui);
    gui->SubsystemJumpTableOffset = STATE_OFFSET_SHOW_ENTRY;
    eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = BBS_WIN1_INSIDE_LAYERS_reqBBS_draw_813E2AC;
    gui->AnimationTimer0 = SHOW_ENTRY_TIMER_FRAMES;

    S2009740 *blend = eToolkit.Unk2009740_Ptr;
    blend->BlendControlLow = SHOW_ENTRY_BLEND_CONTROL;
    blend->BlendFadeLevel = SHOW_ENTRY_BLEND_LEVEL;
    blend->Unk_06 = FADE_PROGRESS_FULL_reqBBS_draw_813E2AC;

    reqBBS_update_and_queue(gui);
    load_bbs_background(gui);
}

/* reqBBS_draw_813E2AC: thin adapter. The incoming r5 and r9 are kept across the callees. */
Next reqBBS_draw_813E2AC(void) {
    u32 object = R5, saved_r9 = R9;
    reqbbs_draw_step(G(ReqBBSGui, object));
    R5 = object;
    R9 = saved_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E33C ── */
void load_bbs_background(ReqBBSGui *object);
void reqBBS_update_and_queue(ReqBBSGui *bbs);

enum {
    PANEL_SCROLL_STEP = 8,               /* panel scroll decrease per frame */
    WINDOW_CLOSE_STEP = 8,               /* lines each window edge moves per frame */
    CLOSING_WINDOW_INSIDE_LAYERS = 0x1B, /* BG0, BG1, BG3 and sprites */
    ALL_WINDOW_LAYERS = 0x3F,            /* every background, sprites and blending */
    WINDOW_UNK_03_RESET = 0xFF,          /* written with the window reset */
    RESET_WINDOW_TOP = 0xFF,             /* window 1 top line after the reset */
    BBS_STATE_WINDOW_CLOSED = 4          /* state entered when the closing animation ends */
};

/* One frame of the BBS request window's closing animation: scrolls the panel,
 * narrows window 1 and counts the animation timer down. When the timer runs out
 * it advances the state, reloads the background and resets the window. The
 * common BBS update always runs last. */
void reqBBS_draw_frame(ReqBBSGui *gui) {
    ReqBBSGui *bbs = gui;
    S2009740 *panel;
    S200F3A0 *window;
    u32 scroll;
    s32 framesLeft;

    /* The fade level follows the panel scroll (the subtraction wraps as 32-bit). */
    panel = eToolkit.Unk2009740_Ptr;
    scroll = panel->Unk_06 - PANEL_SCROLL_STEP;
    panel->Unk_06 = scroll;
    panel->BlendFadeLevel = scroll >> 4;

    /* Move both edges of window 1 towards each other. */
    window = eToolkit.Unk200f3a0_Ptr;
    window->Win1InsideLayers = CLOSING_WINDOW_INSIDE_LAYERS;
    window->Win1Top += WINDOW_CLOSE_STEP;
    window->Win1Bottom -= WINDOW_CLOSE_STEP;

    framesLeft = bbs->AnimationTimer0 - 1;
    bbs->AnimationTimer0 = framesLeft;

    if (framesLeft <= 0) {
        bbs->SubsystemJumpTableOffset = BBS_STATE_WINDOW_CLOSED;
        load_bbs_background(bbs);

        window = eToolkit.Unk200f3a0_Ptr;
        window->Win1InsideLayers = ALL_WINDOW_LAYERS;
        window->OutsideWindowLayers = ALL_WINDOW_LAYERS;
        window->Unk_03 = WINDOW_UNK_03_RESET;
        window->Unk_02 = 0;
        window->Win1Top = RESET_WINDOW_TOP;
        window->Win1Bottom = 0;
    }

    reqBBS_update_and_queue(bbs);
}

/* Thin adapter: the GUI state comes in r5; r5, r8 and r9 are kept across the frame. */
Next reqBBS_draw_813E33C(void) {
    u32 entry_r5 = R5, entry_r8 = R8, entry_r9 = R9;
    reqBBS_draw_frame(G(ReqBBSGui, entry_r5));
    R5 = entry_r5;
    R8 = entry_r8;
    R9 = entry_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E398 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_draw_813E398(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void reqBBS_update_and_queue(ReqBBSGui *bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline void call_reqBBS_813E534_reqBBS_draw_813E398(ReqBBSGui *bbs) {
    reqBBS_update_and_queue(bbs);
}

/* Draw-control block values written by the BBS request set-up. */
enum {
    BBS_DRAW_CTRL_BYTE09_VALUE = 0x1A,
    BBS_DRAW_CTRL_BYTE0A_VALUE = 0x36,
    BBS_DRAW_CTRL_BYTE02_VALUE = 0xFF,
    BBS_DRAW_CTRL_BYTE07_VALUE = 0x50,
    BBS_DRAW_CTRL_BYTE06_VALUE = 0x50,
    FADE_CTRL_BYTE00_RESET_VALUE = 0xF7,
    REQBBS_SUBSYS_STATE_AFTER_FADE = 0x0C,
};

/* Fill the toolkit's draw-control block (r0 = toolkit->Unk200f3a0 pointer).
 * Reads the pointer fresh each time, as the original does. */
static void set_bbs_draw_fields(void) {
    S200F3A0 *draw_ctrl = eToolkit.Unk200f3a0_Ptr;
    draw_ctrl->Win1InsideLayers = BBS_DRAW_CTRL_BYTE09_VALUE;
    draw_ctrl->OutsideWindowLayers = BBS_DRAW_CTRL_BYTE0A_VALUE;
    draw_ctrl->Unk_03 = 0;
    draw_ctrl->Unk_02 = BBS_DRAW_CTRL_BYTE02_VALUE;
    draw_ctrl->Win1Top = BBS_DRAW_CTRL_BYTE07_VALUE;
    draw_ctrl->Win1Bottom = BBS_DRAW_CTRL_BYTE06_VALUE;
}

/* Set up the BBS draw request. If a screen fade is running, also reset the
 * fade control block and mark the request state before the final set-up. */
void request_bbs_draw(ReqBBSGui *state_ptr) {
    set_bbs_draw_fields();
    if (!call_IsScreenFadeActive_reqBBS_draw_813E398()) {
        S2009740 *fade_ctrl = eToolkit.Unk2009740_Ptr;
        fade_ctrl->BlendControlLow = FADE_CTRL_BYTE00_RESET_VALUE;
        fade_ctrl->BlendFadeLevel = 0;
        fade_ctrl->Unk_06 = 0;
        state_ptr->SubsystemJumpTableOffset = REQBBS_SUBSYS_STATE_AFTER_FADE;
        set_bbs_draw_fields();
    }
    call_reqBBS_813E534_reqBBS_draw_813E398(state_ptr);
}

/* reqBBS_draw_813E398(r5 = state pointer) -> r10 r11 (set by the callee) */
Next reqBBS_draw_813E398(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    request_bbs_draw(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E3F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_draw_813E3F4(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void reqBBS_update_and_queue(ReqBBSGui *bbs);

enum {
    /* initial values of the BBS draw block */
    BBS_DRAW_INIT_UNK_09 = 0x1A,
    BBS_DRAW_INIT_UNK_0A = 0x36,
    BBS_DRAW_INIT_UNK_02 = 0xFF,
    BBS_DRAW_INIT_UNK_07 = 0x50,
    BBS_DRAW_INIT_UNK_06 = 0x50,
    /* written to the fade state block once no fade is running */
    BBS_FADE_STATE_INIT_UNK_00 = 0xF7,
    /* request screen step that follows the screen fade */
    REQ_BBS_STEP_AFTER_FADE = 0x1C
};

/* Writes the BBS draw parameters into the toolkit's BBS draw block. */
static void set_bbs_draw_params(void) {
    S200F3A0 *bbsDraw = eToolkit.Unk200f3a0_Ptr;
    bbsDraw->Win1InsideLayers = BBS_DRAW_INIT_UNK_09;
    bbsDraw->OutsideWindowLayers = BBS_DRAW_INIT_UNK_0A;
    bbsDraw->Unk_03 = 0;
    bbsDraw->Unk_02 = BBS_DRAW_INIT_UNK_02;
    bbsDraw->Win1Top = BBS_DRAW_INIT_UNK_07;
    bbsDraw->Win1Bottom = BBS_DRAW_INIT_UNK_06;
}

/* Sets the BBS draw parameters. Once no screen fade is running, also sets up
 * the fade state block, moves the request screen to its next step and sets the
 * draw parameters again. Then runs the request BBS per-frame routine. */
void request_bbs_draw_reqBBS_draw_813E3F4(ReqBBSGui *requestState) {
    set_bbs_draw_params();

    /* IsScreenFadeActive: true while the fade is still active */
    if (!call_IsScreenFadeActive_reqBBS_draw_813E3F4()) {
        S2009740 *fadeState = eToolkit.Unk2009740_Ptr;
        fadeState->BlendControlLow = BBS_FADE_STATE_INIT_UNK_00;
        fadeState->BlendFadeLevel = 0;
        fadeState->Unk_06 = 0;
        requestState->SubsystemJumpTableOffset = REQ_BBS_STEP_AFTER_FADE;
        set_bbs_draw_params();
    }

    reqBBS_update_and_queue(requestState);
}

/* reqBBS_draw_813E3F4(r5 = request state); r11 is left as the BBS routine leaves it,
 * r10 (toolkit) is unchanged. */
Next reqBBS_draw_813E3F4(void) {
    u32 kept_r8 = R8, kept_r9 = R9;
    u32 request = R5;
    request_bbs_draw_reqBBS_draw_813E3F4(G(ReqBBSGui, R5));
    R5 = request;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E450 ── */
void draw_header_text(ReqBBSGui *gui);
void reqBBS_update_and_queue(ReqBBSGui *bbs);

enum {
    BBS_SCROLL_LCD_CONTROL = 0x5F40,
    FADE_COUNTER_STEP_reqBBS_draw_813E450 = 8,
    WINDOW_OPEN_STEP_reqBBS_draw_813E450 = 8,
    STATE_AFTER_SCROLL_IN = 0x20
};

/* Scrolls the request BBS screen in: advances the fade level, opens window 1
 * and counts down the scroll timer. Once the timer runs out, it runs the BBS
 * text script, draws the header text and changes the screen state. The common
 * BBS screen routine runs every frame. */
void reqBBS_draw_frame_reqBBS_draw_813E450(ReqBBSGui *request) {
    /* The callers hand over the screen record as a plain address. */
    ReqBBSGui *record = request;

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl = BBS_SCROLL_LCD_CONTROL;

    /* The blend fade level follows the counter at 1/16 of its value. */
    S2009740 *fade = eToolkit.Unk2009740_Ptr;
    u32 advanced = fade->Unk_06 + FADE_COUNTER_STEP_reqBBS_draw_813E450;
    fade->Unk_06 = advanced;
    fade->BlendFadeLevel = advanced >> 4;

    /* Grow window 1 upwards and downwards. */
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top -= WINDOW_OPEN_STEP_reqBBS_draw_813E450;
    window->Win1Bottom += WINDOW_OPEN_STEP_reqBBS_draw_813E450;

    s32 timeLeft = record->AnimationTimer0 - 1;
    record->AnimationTimer0 = timeLeft;
    if (timeLeft <= 0) {
        /* Script 1 when the halfword is zero, else script 0. The script
         * archive is a RAM buffer known by its address. */
        chatbox_runScript_impl(reqBBS_eTextScript, record->NumRequests == 0);
        draw_header_text(record);
        record->SubsystemJumpTableOffset = STATE_AFTER_SCROLL_IN;
    }

    reqBBS_update_and_queue(record);
}

Next reqBBS_draw_813E450(void) {
    u32 entry_r5 = R5, entry_r8 = R8, entry_r9 = R9;
    reqBBS_draw_frame_reqBBS_draw_813E450(G(ReqBBSGui, entry_r5));
    R5 = entry_r5;
    R8 = entry_r8;
    R9 = entry_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E4AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_draw_813E4AC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 hide_chatbox_visible(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void reqBBS_update_and_queue(ReqBBSGui *bbs);

enum {
    SLIDE_IN_END = 0x40,
    SLIDE_IN_STEP = 8,
    WIN1_LAYERS_SLIDING_IN = 0x1B,
    WIN1_LAYERS_CLOSING = 0x1F,
    CHATBOX_FLAG_CLOSE_BBS = 8,
    BBS_STATE_CLOSING = 0x24,
    BBS_CLOSING_STEP = 5,
    BBS_CLOSE_FADE_TYPE = 0x10,
    BBS_CLOSE_FADE_SPEED = 8
};

/* Finish the BBS slide-in, start closing the screen when the chatbox asks for it,
 * then run the screen's common per-frame routine. */
void reqBBS_draw_step_reqBBS_draw_813E4AC(ReqBbsScreen *req) {
    /* Advance the slide-in progress until it reaches its end. */
    S2009740 *state = eToolkit.Unk2009740_Ptr;
    u8 progress = state->Unk_06;

    if (progress < SLIDE_IN_END) {
        progress += SLIDE_IN_STEP;
        state->Unk_06 = progress;
        state->BlendFadeLevel = progress >> 4;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = WIN1_LAYERS_SLIDING_IN;
    }

    /* Close the screen once the chatbox flag is set. */
    if (!call_chatbox_mask_eFlags2009F38_reqBBS_draw_813E4AC(CHATBOX_FLAG_CLOSE_BBS)) {
        /* The block's address arrives as a number from the callers. */
        ReqBbsScreen *screen = req;

        hide_chatbox_visible();
        screen->State = BBS_STATE_CLOSING;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = WIN1_LAYERS_CLOSING;
        screen->Step = BBS_CLOSING_STEP;
        set_screen_fade(BBS_CLOSE_FADE_TYPE, BBS_CLOSE_FADE_SPEED, 0);
    }

    reqBBS_update_and_queue((ReqBBSGui *)req);
}

/* reqBBS_draw_813E4AC: r5 -> (r10, r11 left by reqBBS_813E534) */
Next reqBBS_draw_813E4AC(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqBBS_draw_step_reqBBS_draw_813E4AC(G(ReqBbsScreen, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E4F4 ── */

enum {
    PANEL_SLIDE_STEP_reqBBS_draw_813E4F4 = 8, /* units the panel window moves per frame */
    BBS_EXIT_FADE = 0x0C,                     /* screen fade type */
    BBS_EXIT_FADE_STEP = 0x10,
    BBS_STATE_REDRAWN = 4,
    BBS_STATE_FADING = 8
};

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void load_bbs_background(ReqBBSGui *object);
void reqBBS_update_and_queue(ReqBBSGui *bbs);

/* Per-frame step of the BBS request screen: slides the panel window and counts down the slide timer.
 * When the timer runs out, either starts the screen fade or redraws the background,
 * then runs the common per-frame update. */
void reqBBS_draw_frame_reqBBS_draw_813E4F4(ReqBBSGui *obj) {
    ReqBBSGui *bbs = obj;
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;

    /* Move the window edges in opposite directions. */
    window->Win1Top += PANEL_SLIDE_STEP_reqBBS_draw_813E4F4;
    window->Win1Bottom -= PANEL_SLIDE_STEP_reqBBS_draw_813E4F4;

    s32 timer = bbs->AnimationTimer0 - 1;
    bbs->AnimationTimer0 = timer;
    if (timer <= 0) {
        if (bbs->NumRequests == 0) {
            set_screen_fade(BBS_EXIT_FADE, BBS_EXIT_FADE_STEP, 0);
            bbs->SubsystemJumpTableOffset = BBS_STATE_FADING;
        } else {
            bbs->SubsystemJumpTableOffset = BBS_STATE_REDRAWN;
            load_bbs_background(bbs);
        }
    }

    reqBBS_update_and_queue(bbs);
}

/* Thin adapter: passes the screen object on and keeps the preserved registers. */
Next reqBBS_draw_813E4F4(void) {
    u32 entry_r5 = R5, entry_r8 = R8, entry_r9 = R9;
    reqBBS_draw_frame_reqBBS_draw_813E4F4(G(ReqBBSGui, entry_r5));
    R5 = entry_r5;
    R8 = entry_r8;
    R9 = entry_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E534 ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void reqBBS_draw_entry_lines(u32 entry_index, Rec_reqBBS_draw_entry_lines_requester *requester);
request_bbs_saved_regs draw_request_bbs_tiles(u32 caller_value, u32 caller_bbs);
ReqBBSGui *reqBBS_draw_tiles(ReqBBSGui *gui);
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);

enum {
    /* values of the screen's jump table offset */
    STATE_KEEP_CURSOR = 0x10,
    STATE_NO_CURSOR = 0x18,

    /* window 1 top edge values that allow the cursor step (0 does too) */
    CURSOR_WINDOW_TOP_SHOWN = 0x50,
    CURSOR_WINDOW_TOP_OFF = 0xFF,

    /* request list scroll bar */
    SCROLLBAR_ATTR01 = 0x00E40010,
    SCROLLBAR_PACKED_ATTR = 0x20002,
    SCROLLBAR_VISIBLE_ENTRIES = 8,
    SCROLLBAR_ATTR2_BASE = 0xC000,
    SCROLLBAR_TRACK_LENGTH = 0x7C
};

/* True when the window 1 top edge is at a value that lets the cursor step run. */
static bool bbs_toolkit_state_is_armed(void) {
    u8 window_top = eToolkit.Unk200f3a0_Ptr->Win1Top;
    return window_top == CURSOR_WINDOW_TOP_SHOWN || window_top == CURSOR_WINDOW_TOP_OFF || window_top == 0;
}

/* Unless the screen is in the keep-cursor state, write the cursor animation step
 * back to itself (the original does this store). */
static void bbs_arm_slot(ReqBBSGui *bbs) {
    if (bbs->SubsystemJumpTableOffset == STATE_KEEP_CURSOR) {
        return;
    }
    bbs->CursorAnimStep = bbs->CursorAnimStep;
}

/* Per-frame routine of the request BBS screen: update entities and sprites, draw
 * the request list and its markers, then queue the list's scroll bar sprite. */
void reqBBS_update_and_queue(ReqBBSGui *bbs) {
    ReqBBSGui *gui = bbs;

    run_all_update_handlers();
    update_estruct_sprites();
    reqBBS_draw_entry_lines(gui->PagePos, (Rec_reqBBS_draw_entry_lines_requester *)gui);
    draw_request_bbs_tiles(0, (uintptr_t)bbs);

    bool has_cursor = gui->NumRequests != 0 && gui->SubsystemJumpTableOffset != STATE_NO_CURSOR;
    if (has_cursor && bbs_toolkit_state_is_armed()) {
        bbs_arm_slot(gui);
    }

    gui = reqBBS_draw_tiles(gui);

    compute_and_queue_oam_entry(SCROLLBAR_ATTR01, SCROLLBAR_PACKED_ATTR, gui->NumRequests, gui->PagePos,
                                SCROLLBAR_VISIBLE_ENTRIES, SCROLLBAR_ATTR2_BASE, SCROLLBAR_TRACK_LENGTH);
}

/* reqBBS_813E534: the screen object and the preserved registers come back unchanged. */
Next reqBBS_813E534(void) {
    u32 entry_r5 = R5, entry_r8 = R8, entry_r9 = R9;
    reqBBS_update_and_queue(G(ReqBBSGui, entry_r5));
    R5 = entry_r5;
    R8 = entry_r8;
    R9 = entry_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_uncomp_813E5A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Decompress the three graphics blobs for the BBS set selected by the request's set index.
 * The table at off_813E04C has 8-byte entries: { source for buffer A, source for buffer B }.
 * The request structure is not modified here, so the caller's register is left as it was. */
void decompress_bbs_set(Rec_decompress_bbs_set_r5 *request) {
    u32 set_index = request->unk_04;
    const Rec_off_813E04C *entry = &off_813E04C[set_index];

    bios_lz77_unpack((const void *)(uintptr_t)entry->unk_00, A_unk_2025A00);
    bios_lz77_unpack((const void *)(uintptr_t)entry->unk_04, A_unk_2029A00);
    bios_lz77_unpack((const void *)(uintptr_t)A_CompText87EE1AC, A_unk_2033A00);
}

Next reqBBS_uncomp_813E5A0(void) {
    decompress_bbs_set(G(Rec_decompress_bbs_set_r5, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_addBBSMessage_813e5dc ── */
/* BBS (bulletin-board) message bookkeeping: event-flag ids and RAM tables
 * used by reqBBS_addBBSMessage. */
#define BBS_FLAG_FIRST     0x17A0             /* event-flag id of BBS message 0 */
#define BBS_FLAG_SECOND    0x19A0             /* second flag range also marked when adding */
#define BBS_BOARD_CAPACITY 64                 /* message numbers logged per board */
#define BBS_MESSAGE_LOG    byte_2001400       /* per board: 64 logged message numbers */
#define BBS_WRITE_INDEX    A_BBSMessageCounts /* per board: u32 index of the next free log slot */

/* The registers the original leaves behind for its caller. */

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_set_event_flag(u32 flag) {
    story_flag_set(flag);
}

/* Add the message identified by event flag `flag`
 * (BBS_FLAG_FIRST + board * 64 + number on that board) to its board:
 * mark it in both flag ranges, then append its number to the board's log
 * and bump the board's write index. */
BbsAddResult add_bbs_message(u32 flag) {
    u32 message = flag - BBS_FLAG_FIRST; /* message number over all boards */

    call_set_event_flag(flag);
    call_set_event_flag(BBS_FLAG_SECOND + message);

    u32 board = message / BBS_BOARD_CAPACITY;
    u32 number = message % BBS_BOARD_CAPACITY;

    u8 *boardLog = &BBS_MESSAGE_LOG[board * BBS_BOARD_CAPACITY]; /* this board's log */
    u32 *boardIndex = &BBSMessageCounts[board];                  /* its u32 write index */

    u32 nextSlot = *boardIndex;
    boardLog[nextSlot] = number; /* log the message number */
    *boardIndex = nextSlot + 1;  /* one log slot used up */

    BbsAddResult result;
    result.writeIndex = nextSlot + 1;
    result.indexTable = BBS_WRITE_INDEX;
    result.messageLog = (uintptr_t)boardLog;
    return result;
}

/* r3 and r7 come back unchanged (the original pushed/popped them; the helper shields them around the
 * guest calls) and lr stays as the last SetEventFlag call left it, exactly as in the original. */
Next reqBBS_addBBSMessage_813e5dc(void) {
    BbsAddResult result = add_bbs_message(R0);
    R1 = result.indexTable;
    R2 = result.messageLog;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E616 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum { BBS_WORK_BUFFER_SIZE = 0x200, BBS_SLOT_UNUSED = 0x40 };

/* Mark every board slot as unused and clear the BBS message counts and work data. */
void reset_bbs_buffers(void) {
    call_ByteFill(byte_2001400, BBS_WORK_BUFFER_SIZE, BBS_SLOT_UNUSED);
    call_ZeroFillByWord(A_BBSMessageCounts, ZERO_FILL_SMALL_BUFFER);
    call_ZeroFillByWord(A_unk_2000FF0, ZERO_FILL_SMALL_BUFFER);
}

Next reqBBS_813E616(void) {
    reset_bbs_buffers();
    RETURN_TO_CALLER();
}

/* ── reqBBS_dead_813E634 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill_reqBBS_dead_813E634(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_dead_813E634(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    BBS_SLOT_BUFFER_SIZE = 0x40, /* bytes of byte_2001400 per message slot */
    BBS_SLOT_BUFFER_FILL = 0x40, /* byte value a cleared slot buffer holds */
    BBS_SLOT_WORD_SIZE = 4       /* bytes of each per-slot word */
};

/* Clear the BBS data for one message slot: a 64-byte buffer, plus the
 * per-slot message count word and the word at unk_2000FF0. */
static void clear_bbs_message_slot(u32 slot) {
    call_ByteFill_reqBBS_dead_813E634(&byte_2001400[(slot << 6)], BBS_SLOT_BUFFER_SIZE, BBS_SLOT_BUFFER_FILL);
    call_ZeroFillByWord_reqBBS_dead_813E634(A_BBSMessageCounts + slot * BBS_SLOT_WORD_SIZE, BBS_SLOT_WORD_SIZE);
    call_ZeroFillByWord_reqBBS_dead_813E634(A_unk_2000FF0 + slot * BBS_SLOT_WORD_SIZE, BBS_SLOT_WORD_SIZE);
}

/* reqBBS_dead_813E634(r0 = slot index) -> - */
Next reqBBS_dead_813E634(void) {
    clear_bbs_message_slot(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E660 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BbsAddResult add_bbs_message(u32 flag);
/* generated wrapper: reqBBS_addBBSMessage_813e5dc calls its typed function add_bbs_message directly (C values, no guest registers) */
static inline void call_reqBBS_addBBSMessage_813e5dc_reqBBS_813E660(u32 flag) {
    add_bbs_message(flag);
}

/* Table of BBS message groups: each entry is a base message ID. */
#define BBS_MESSAGE_GROUPS     6
#define BBS_MESSAGES_PER_GROUP 31

/* Queue every BBS message: for each group, request its base ID plus each offset in that group. The
 * table is re-read on every request, as the original does. */
void queue_bbs_message_table(void) {
    u32 *table = byte_813E68C;
    u32 last_id = 0;

    for (u32 group = 0; group < BBS_MESSAGE_GROUPS; group++) {
        for (u32 offset = 0; offset < BBS_MESSAGES_PER_GROUP; offset++) {
            last_id = table[group] + offset;
            call_reqBBS_addBBSMessage_813e5dc_reqBBS_813E660(last_id);
        }
    }
}

/* reqBBS_813E660: queue all BBS messages. */
Next reqBBS_813E660(void) {
    queue_bbs_message_table();
    R2 = BBS_MESSAGES_PER_GROUP;
    R3 = A_byte_813E68C;
    RETURN_TO_CALLER();
}

/* ── reqBBS_vram_813E6D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_reqBBS_vram_813E6D0(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_reqBBS_vram_813E6D0(void) {
    zero_fill_palette_3001960();
}

CopyListResult process_copy_list(const CopyListEntry *entry);

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_reqBBS_vram_813E6D0(void) {
    zero_fill_bg_tile_id_blocks();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

/* Loads the BBS board's graphics and palettes into VRAM and palette RAM. */
void load_bbs_board_vram(Rec_load_bbs_board_vram_board_r5 *board) {
    call_zeroFillVRAM_reqBBS_vram_813E6D0();
    call_ZeroFill_byte_3001960_reqBBS_vram_813E6D0();

    /* Tiles and palettes common to every board. The list is not empty, so its
     * entries replace both starting values of 0. */
    process_copy_list(byte_813E6FC);

    /* The board variant selects one of five copy lists, none of them empty. */
    u8 variant = board->unk_04;
    process_copy_list(bbs_board_copy_lists[variant]);

    call_ZeroFillGFX30025c0_reqBBS_vram_813E6D0();
    call_battle_resetEStructRecords_8046664();
}

/* reqBBS_vram_813E6D0: inputs r5 r10 lr, outputs r5 */
Next reqBBS_vram_813E6D0(void) {
    load_bbs_board_vram(G(Rec_load_bbs_board_vram_board_r5, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E834 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill_reqBBS_813E834(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

void reqbbs_update_cursor(ReqBBSGui *gui, u32 flag_base, u32 entry_id);
/* generated wrapper: reqBBS_813ED60 calls its typed function reqbbs_update_cursor directly (C values, no guest registers) */
static inline void call_reqBBS_813ED60(u32 flag_base, ReqBBSGui *gui, u32 entry_id) {
    reqbbs_update_cursor(gui, flag_base, entry_id);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_813E834(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    REQUEST_SLOTS_reqBBS_813E834 = 0x30, /* entries in the board's ID list, and request flags to check */
    EMPTY_REQUEST_ID = 0x2F              /* marks an unused slot of the ID list */
};

/* The board's request data, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 FirstRequestFlag;    /* event flag of the first request */
    const u32 *RequestCount; /* number of request IDs in the list */
    u8 pad_14[4];
    const u8 *RequestIds;
} ReqBBSRequestTable;

/* Rebuild the request-board entry list: fill the ID list with empty slots,
 * copy the request IDs into it (back to front), then count how many of the
 * request event flags are set and store that count in the GUI struct.
 * Returns the GUI struct unchanged. */
ReqBBSGui *reqBBS_rebuild_request_entries(ReqBBSGui *gui) {
    const ReqBBSRequestTable *table;
    const u8 *requestIds;
    u8 *entry;
    s32 remaining;
    u32 firstFlag;
    u32 setFlagCount;
    u32 i;

    call_ByteFill_reqBBS_813E834(reqBBS_eRequestEntriesIDs, REQUEST_SLOTS_reqBBS_813E834, EMPTY_REQUEST_ID);

    table = (const ReqBBSRequestTable *)gui->TwoTextRelatedPointers;
    remaining = *table->RequestCount;
    gui->NumRequests = remaining;
    requestIds = table->RequestIds;
    entry = reqBBS_eRequestEntriesIDs;

    /* Copy IDs from the list, last to first, into consecutive slots. */
    while (--remaining >= 0) {
        u8 id = requestIds[remaining];
        *entry = id;
        if (gui->SubsystemJumpTableOffset == 0) {
            call_reqBBS_813ED60(id, gui, (uintptr_t)entry);
        }
        entry++;
    }

    /* Count the request event flags that are set. */
    firstFlag = ((const ReqBBSRequestTable *)gui->TwoTextRelatedPointers)->FirstRequestFlag;
    setFlagCount = 0;
    if (gui->NumRequests != 0) {
        for (i = 0; i < REQUEST_SLOTS_reqBBS_813E834; i++) {
            if (!call_TestEventFlag_reqBBS_813E834(i + firstFlag)) {
                setFlagCount++;
            }
        }
    }
    gui->NumNewRequests = setFlagCount;
    return gui;
}

/* reqBBS_813E834(r5 = GUI struct) -> r5
 * r6 and r7 are callee-saved in the original (push/pop), so restore them
 * after the call, since the inner wrapper leaves its own values there. */
Next reqBBS_813E834(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)reqBBS_rebuild_request_entries(G(ReqBBSGui, R5));
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E890 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_813E890(u32 start_col, u32 start_row, u32 block_index,
                                                           u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_reqBBS_813E890(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

enum {
    LIST_LAYER_COLUMN = 5,
    LIST_LAYER_ROW = 3,
    LIST_LAYER_BLOCK = 2,
    LIST_LAYER_WIDTH = 23,
    LIST_LAYER_HEIGHT = 16,
    BACK_LAYER_BLOCK = 1,
    FILL_LAYER_BLOCK = 3,
    SCREEN_WIDTH_IN_TILES = 30,
    SCREEN_HEIGHT_IN_TILES = 20
};

/* Data the BBS screen points to; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 BackLayerTileIds;
} ReqBBSTextData;

/* Loads the BBS background: one tile block from the BBS tile list, a second
 * layer whose tile list is reached through the screen's data, and then a
 * screen-sized fill of a third block with tile 0. */
void load_bbs_background(ReqBBSGui *gui) {
    /* Main layer from the BBS tile list. */
    call_CopyBackgroundTiles_reqBBS_813E890(LIST_LAYER_COLUMN, LIST_LAYER_ROW, LIST_LAYER_BLOCK, A_tileIds_813DBE4,
                                            LIST_LAYER_WIDTH, LIST_LAYER_HEIGHT);

    /* Second layer, covering the screen from the origin. Its tile list is read after the first copy. */
    ReqBBSTextData *text_data = ((ReqBBSTextData *)gui->TwoTextRelatedPointers);
    call_CopyBackgroundTiles_reqBBS_813E890(0, 0, BACK_LAYER_BLOCK, text_data->BackLayerTileIds, SCREEN_WIDTH_IN_TILES,
                                            SCREEN_HEIGHT_IN_TILES);

    /* Fill the same screen area of the third block. */
    call_call_sub_3005EBA_reqBBS_813E890(0, 0, FILL_LAYER_BLOCK, 0, SCREEN_WIDTH_IN_TILES, SCREEN_HEIGHT_IN_TILES);
}

/* reqBBS_813E890: r5 is the object on entry. The generated wrappers overwrite
 * r4, r5 and r7 with their own argument values, so the adapter saves them on
 * entry and writes them back before returning, as the original's pop does. */
Next reqBBS_813E890(void) {
    u32 saved_r4 = R4;
    ReqBBSGui *saved_r5 = G(ReqBBSGui, R5);
    u32 saved_r7 = R7;
    load_bbs_background(saved_r5);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E8CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_reqBBS_813E8CC(u32 text_base, u32 entry_index, u32 work_buffer,
                                                             u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                             u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    ENTRY_LINE_COUNT = 8,            /* request entries drawn in the list */
    ENTRY_LINE_WIDTH = 0x17,         /* text renderer width of one entry line */
    ENTRY_LINE_GFX_STRIDE = 0x800,   /* bytes from one line's graphics to the next */
    ENTRY_LIST_VRAM_DEST = 0x6004000 /* VRAM address of the first entry line */
};

/* Draws the eight text lines of a request's entry list. Each line goes
 * one graphics stride further into the decomp buffer and VRAM than the last.
 * entry_index: offset added to the request entry ID table to pick the ID list.
 * requester: object with a field that points to the text source pointer. */
void reqBBS_draw_entry_lines(u32 entry_index, Rec_reqBBS_draw_entry_lines_requester *requester) {
    u8 *entry_ids = &reqBBS_eRequestEntriesIDs[entry_index];
    u32 text_source = *requester->unk_28;
    u32 work_buffer = A_eDecompBuffer2013A00;
    u32 vram_dest = ENTRY_LIST_VRAM_DEST;
    u32 font_tiles = A_textFontGlyphTiles_86A5D60;

    for (u32 line = 0; line < ENTRY_LINE_COUNT; line++) {
        u32 entry_id = entry_ids[line];
        call_renderTextGfx_8045F8C_reqBBS_813E8CC(text_source, entry_id, work_buffer, vram_dest, ENTRY_LINE_WIDTH, 1,
                                                  font_tiles, 0);
        work_buffer += ENTRY_LINE_GFX_STRIDE;
        vram_dest += ENTRY_LINE_GFX_STRIDE;
    }
}

/* reqBBS_813E8CC: draws the request's entry lines. The text renderer leaves
 * r4-r7 holding its own arguments, but the original restores them, so the
 * adapter saves them on entry and writes them back before returning. */
Next reqBBS_813E8CC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reqBBS_draw_entry_lines(R0, G(Rec_reqBBS_draw_entry_lines_requester, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_dead_813E910 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_dead_813E910(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    DEAD_TILE_BYTES = 0x40, /* size of the tile buffer that is cleared */
    DEAD_SLOT_COUNT = 8,    /* one slot per entry ID */
    FRAME_INDEX_MASK = 0x1F /* low 5 bits of the current frame halfword */
};

/* The block that owns a request, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0C];
    u32 FlagBase; /* base event-flag number for the entries */
} DeadRequestOwner;

/* One slot of the tile buffer: four tile IDs, written as two words. */
typedef struct {
    u32 first_tiles;
    u32 second_tiles;
} DeadTileSlot;

/* Table row for the toolkit's current frame. */
static u32 current_frame_index(void) {
    return *eToolkit.CurFramePtr & FRAME_INDEX_MASK;
}

/* Write the two tile words for one slot, chosen by the current frame. */
static void write_slot_tiles(u32 slot) {
    u32 frame_offset = current_frame_index() * sizeof(u32); /* one word per table row */
    DeadTileSlot *slots = (DeadTileSlot *)eTileIds2018A04;
    slots[slot].first_tiles = byte_813E990[frame_offset / sizeof(*byte_813E990)];
    slots[slot].second_tiles = byte_813EA10[frame_offset / sizeof(*byte_813EA10)];
}

/* Clear the tile buffer, then fill in each slot whose event flag is set. */
static void fill_dead_request_tiles(Rec_fill_dead_request_tiles_request *request) {
    call_ZeroFillByHalfword(A_eTileIds2018A04, DEAD_TILE_BYTES);

    u8 *entry_ids = &reqBBS_eRequestEntriesIDs[request->unk_24];
    const DeadRequestOwner *owner = ((DeadRequestOwner *)request->unk_28);
    u32 flag_base = owner->FlagBase;

    for (u32 slot = 0; slot < DEAD_SLOT_COUNT; slot++) {
        u32 event_flag = entry_ids[slot] + flag_base;
        /* TestEventFlag: Z clear when the flag is set */
        if (!call_TestEventFlag_reqBBS_dead_813E910(event_flag)) {
            write_slot_tiles(slot);
        }
    }
}

/* reqBBS_dead_813E910(r5 = request block) */
Next reqBBS_dead_813E910(void) {
    fill_dead_request_tiles(G(Rec_fill_dead_request_tiles_request, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_813EA94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_static_813EA94(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_static_813EA94(u32 start_col, u32 start_row, u32 block_index,
                                                                  u16 *tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_reqBBS_static_813EA94(u32 x, u32 y, u32 background, u32 tile, u32 width,
                                                               u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

enum {
    REQUEST_ROWS_reqBBS_static_813EA94 = 8, /* requests listed on one page */
    MARKER_COLUMN = 2,
    MARKER_FIRST_ROW = 3,
    MARKER_ROW_SPACING = 2, /* tile rows from one request to the next */
    MARKER_SIZE = 2,        /* width and height in tiles, also of the footer */
    MARKER_TILE_BLOCK = 2,  /* 32x32 background tile block drawn into */
    BLANK_TILE = 0,
    FOOTER_COLUMN = 0x13,
    FOOTER_ROW = 0,
    ANIMATION_FRAME_MASK = 0x1F /* the animation repeats every 32 frames */
};

/* Draws the eight request rows of the reqBBS page. Each row gets a 2x2 tile
 * block, two tile rows apart. The row's event flag (from the page's entry table
 * plus a per-GUI base) decides whether it is drawn with the frame's tile set or
 * blanked. A footer block is drawn last. Returns gui unchanged. */
ReqBBSGui *reqBBS_draw_tiles(ReqBBSGui *gui) {
    u16 page_pos = gui->PagePos;
    /* The frame counter selects the animation's tile set. */
    u32 frame = *eToolkit.CurFramePtr & ANIMATION_FRAME_MASK;

    for (u32 i = 0; i < REQUEST_ROWS_reqBBS_static_813EA94; i++) {
        Rec_reqBBS_draw_tiles_text_ptrs *text_ptrs = (Rec_reqBBS_draw_tiles_text_ptrs *)gui->TwoTextRelatedPointers;
        u32 flag_base = text_ptrs->unk_0C;
        u32 flag = reqBBS_eRequestEntriesIDs[page_pos + i] + flag_base;
        u32 row = MARKER_ROW_SPACING * i + MARKER_FIRST_ROW;

        if (!call_TestEventFlag_reqBBS_static_813EA94(flag)) { /* flag set: draw the frame's tiles */
            call_CopyBackgroundTiles_reqBBS_static_813EA94(MARKER_COLUMN, row, MARKER_TILE_BLOCK, off_813EB10[frame],
                                                           MARKER_SIZE, MARKER_SIZE);
        } else { /* flag clear: blank the spot */
            call_call_sub_3005EBA_reqBBS_static_813EA94(MARKER_COLUMN, row, MARKER_TILE_BLOCK, BLANK_TILE, MARKER_SIZE,
                                                        MARKER_SIZE);
        }
    }

    /* Footer block. */
    call_CopyBackgroundTiles_reqBBS_static_813EA94(FOOTER_COLUMN, FOOTER_ROW, MARKER_TILE_BLOCK, off_813EB10[frame],
                                                   MARKER_SIZE, MARKER_SIZE);
    return gui;
}

/* The wrapper calls above overwrite r0-r4, which the original restores from its
 * push/pop, so save them on entry and put them back before returning. */
Next reqBBS_static_813EA94(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r4 = R4;
    R5 = (u32)(uintptr_t)reqBBS_draw_tiles(G(ReqBBSGui, R5));
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_813EC10 ── */
void reqbbs_begin_close(ReqBBSGui *menu_state_addr);
void reqBBS_static_setup(u32 r2, ReqBBSGui *r5);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);

enum {
    BBS_KEY_CONFIRM = 0x1,   /* A button */
    BBS_KEY_CANCEL = 0x2,    /* B button */
    BBS_CURSOR_KEYS = 0x3C0, /* Up, Down, R and L */
    BBS_CURSOR_OPTIONS = 8   /* options argument of the request list's cursor */
};

/* Handle joypad input for the BBS request screen.
 *   B pressed: close the screen.
 *   With no requests listed, nothing else happens.
 *   A pressed: set up the screen for the chosen request.
 *   Otherwise Up, Down, L or R move the list cursor. */
void bbs_request_from_input(u32 fade_params, ReqBBSGui *gui) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;
    u32 held;

    if (pressed & BBS_KEY_CANCEL) {
        reqbbs_begin_close(gui);
        return;
    }

    if (gui->NumRequests == 0) {
        return;
    }

    if (pressed & BBS_KEY_CONFIRM) {
        reqBBS_static_setup(fade_params, gui);
        return;
    }

    held = joypad->LowSensitivityHeld;
    if ((held & BBS_CURSOR_KEYS) == 0) {
        return;
    }

    adjust_menu_cursor(held, BBS_CURSOR_OPTIONS, 0, 0, (u8 *)gui);
    /* the original stores the low byte of the joypad pointer here */
    gui->UnkState_0B = (uintptr_t)joypad;
}

/* reqBBS_static_813EC10(r2, r5, r10, r11) -> r10, r11
 * r4 and r7 are restored on return, as the original's push/pop does. */
Next reqBBS_static_813EC10(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    bbs_request_from_input(R2, G(ReqBBSGui, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_813EC54 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers);
 * returns the address of the started fade's parameters */
static inline u32 call_SetScreenFade_reqBBS_static_813EC54(u32 fade_index, u32 timer) {
    /* the slot offset is computed by the fade itself for this fade id */
    return set_screen_fade(fade_index, timer, 0).fade_params;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { REQBBS_CLOSE_FADE_MODE = 0xC, REQBBS_CLOSE_FADE_SPEED = 0x10, REQBBS_STATE_CLOSING = 8 };

/* Leave the request BBS: start the closing screen fade, switch the menu to
 * its closing state and play the cancel sound. */
void reqbbs_begin_close(ReqBBSGui *menu_state_addr) {
    u32 fade_params = call_SetScreenFade_reqBBS_static_813EC54(REQBBS_CLOSE_FADE_MODE, REQBBS_CLOSE_FADE_SPEED);

    menu_state_addr->SubsystemJumpTableOffset = REQBBS_STATE_CLOSING;

    /* the sound effect's second argument is the address of the fade parameters */
    call_PlaySoundEffect(SOUND_UNSELECT_68, fade_params);
}

/* reqBBS_static_813EC54(r2, r5 = menu state); r10 is left as PlaySoundEffect leaves it */
Next reqBBS_static_813EC54(void) {
    reqbbs_begin_close(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_813EC6C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
void draw_header_text(ReqBBSGui *gui);

enum {
    BBS_STATIC_STATE_OFFSET = 0x18, /* jump table offset of the static header screen */
    STATIC_WIN1_INSIDE_LAYERS = 0x1B,
    STATIC_OUTSIDE_WINDOW_LAYERS = 0x36,
    STATIC_SCREEN_UNK_02 = 0xFF,
    STATIC_WIN1_EDGE = 0x50, /* window 1 top and bottom start on the same line */
    STATIC_ANIMATION_FRAMES = 6,
    CLEAR_BACKGROUND = 3,
    CLEAR_TILE = 0,
    SCREEN_TILE_WIDTH = 30,
    SCREEN_TILE_HEIGHT = 20,
    HEADER_BLEND_CONTROL = 0xF7
};

/* reqBBS_static_813EC6C: set up the static BBS header screen.
 * Writes the screen-state block the toolkit points at, plays the select sound,
 * clears the background, draws the header text, then clears the header's cursor fields. */
void reqBBS_static_setup(u32 sound_param, ReqBBSGui *gui) {
    /* Mark the screen state as static before loading the state pointer. */
    gui->SubsystemJumpTableOffset = BBS_STATIC_STATE_OFFSET;

    S200F3A0 *state = eToolkit.Unk200f3a0_Ptr;
    state->Win1InsideLayers = STATIC_WIN1_INSIDE_LAYERS;
    state->OutsideWindowLayers = STATIC_OUTSIDE_WINDOW_LAYERS;
    state->Unk_03 = 0;
    state->Unk_02 = STATIC_SCREEN_UNK_02;
    state->Win1Top = STATIC_WIN1_EDGE;
    state->Win1Bottom = STATIC_WIN1_EDGE;

    play_sound_effect(SOUND_SELECT_67, sound_param);
    gui->AnimationTimer0 = STATIC_ANIMATION_FRAMES;

    /* Clear the whole screen area of the background before drawing the header. */
    fill_background_rect(0, 0, CLEAR_BACKGROUND, CLEAR_TILE, SCREEN_TILE_WIDTH, SCREEN_TILE_HEIGHT);
    draw_header_text(gui);

    /* Clear the header's cursor and scroll fields. */
    S2009740 *header = eToolkit.Unk2009740_Ptr;
    header->BlendControlLow = HEADER_BLEND_CONTROL;
    header->BlendFadeLevel = 0;
    header->Unk_06 = 0;
}

Next reqBBS_static_813EC6C(void) {
    u32 gui_address = R5, saved_r6 = R6;
    reqBBS_static_setup(R2, G(ReqBBSGui, R5));
    R5 = gui_address;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_chatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_draw_chatbox(u32 start_col, u32 start_row, u32 block_index,
                                                                u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    CHATBOX_TILE_X = 2,
    CHATBOX_TILE_Y = 5,
    CHATBOX_TILE_BLOCK = 1,
    CHATBOX_WIDTH_TILES = 26,
    CHATBOX_HEIGHT_TILES = 10,
};

/* Draw the request BBS chatbox onto the background from its prepared tile IDs.
 * Returns kept_r5 unchanged: the caller's r5 survives the draw. */
u32 draw_reqbbs_chatbox(u32 kept_r5) {
    call_CopyBackgroundTiles_reqBBS_draw_chatbox(CHATBOX_TILE_X, CHATBOX_TILE_Y, CHATBOX_TILE_BLOCK, A_eTileIds2018A04,
                                                 CHATBOX_WIDTH_TILES, CHATBOX_HEIGHT_TILES);
    return kept_r5;
}

/* reqBBS_draw_chatbox() -> r5 (unchanged); r4 is preserved too */
Next reqBBS_draw_chatbox(void) {
    u32 entry_r4 = R4;
    R5 = draw_reqbbs_chatbox(R5);
    R4 = entry_r4; /* the copy's width argument went through r4 */
    RETURN_TO_CALLER();
}

/* ── reqBBS_dead_813ECD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_reqBBS_dead_813ECD8(u32 x, u32 y, u32 background, u32 tile, u32 width,
                                                             u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

enum {
    BBS_AREA_X = 3,
    BBS_AREA_Y = 5,
    BBS_AREA_BACKGROUND = 1,
    BBS_AREA_FILL_TILE = 0,
    BBS_AREA_WIDTH = 24,
    BBS_AREA_HEIGHT = 10
};

/* Fill the BBS area of the background with tile 0. */
static void request_bbs_dead_tiles(void) {
    call_call_sub_3005EBA_reqBBS_dead_813ECD8(BBS_AREA_X, BBS_AREA_Y, BBS_AREA_BACKGROUND, BBS_AREA_FILL_TILE,
                                              BBS_AREA_WIDTH, BBS_AREA_HEIGHT);
}

/* reqBBS_dead_813ECD8: no inputs used, no outputs. */
Next reqBBS_dead_813ECD8(void) {
    request_bbs_dead_tiles();
    RETURN_TO_CALLER();
}

/* ── dead_813ECF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_dead_813ECF4(u32 start_col, u32 start_row, u32 block_index,
                                                         u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Where the tile map goes, and its size in tiles. */
enum {
    TILE_MAP_START_COLUMN = 3,
    TILE_MAP_START_ROW = 5,
    TILE_MAP_BG_BLOCK = 1,
    TILE_MAP_WIDTH = 0x18,
    TILE_MAP_HEIGHT = 0xA
};

/* Copies the eTileIds2018A04 tile map into its rectangle of a background tile block. */
static void load_tile_map_block_1(void) {
    call_CopyBackgroundTiles_dead_813ECF4(TILE_MAP_START_COLUMN, TILE_MAP_START_ROW, TILE_MAP_BG_BLOCK,
                                          A_eTileIds2018A04, TILE_MAP_WIDTH, TILE_MAP_HEIGHT);
}

/* dead_813ECF4: no inputs or outputs. */
Next dead_813ECF4(void) {
    load_tile_map_block_1();
    RETURN_TO_CALLER();
}

/* ── reqBBS_drawHeaderText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_reqBBS_drawHeaderText(u32 text_base, u32 entry_index, u32 work_buffer,
                                                                    u32 vram_dest, u32 width, u32 lines,
                                                                    u32 glyph_tiles, u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    HEADER_TEXT_VRAM = 0x6008400, /* VRAM destination of the header text tiles */
    HEADER_TEXT_WIDTH = 0x17,
    HEADER_TEXT_LINES = 1
};

/* reqBBS_drawHeaderText (0813ED0C): draws the header text for the currently selected request entry.
 * The text base is the first word of the BBS textual pointer table. */
void draw_header_text(ReqBBSGui *gui) {
    u16 page_pos = gui->PagePos;
    u16 cursor_pos = gui->CursorPos;
    u32 entry_index = page_pos + cursor_pos;

    u32 request_entry_id = reqBBS_eRequestEntriesIDs[entry_index];
    const u32 *textual_pointers = (const u32 *)gui->TwoTextRelatedPointers;
    u32 text_base = textual_pointers[0];

    call_renderTextGfx_8045F8C_reqBBS_drawHeaderText(text_base, request_entry_id, A_byte_201B200, HEADER_TEXT_VRAM,
                                                     HEADER_TEXT_WIDTH, HEADER_TEXT_LINES, A_textFontGlyphTiles_86A5D60,
                                                     0);
}

/* Thin adapter. The original pushes and pops r4-r7, so their entry values are restored.
 * r10 is never passed on, and the flags are left alone. */
Next reqBBS_drawHeaderText(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_header_text(G(ReqBBSGui, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813ED40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_reqBBS_813ED40(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Offset into the BG tile ID blocks that receives the graphics, and the transfer size. */
#define BBS_TILE_BLOCK_OFFSET (6 << 6)
#define BBS_TRANSFER_SIZE     0x80

/* Queue the BBS graphics at byte_813DEC4 for transfer into the BG tile ID blocks. */
void queue_bbs_tile_transfer(void) {
    u32 tile_id_blocks = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr;

    call_QueueEightWordAlignedGFXTransfer_reqBBS_813ED40(A_byte_813DEC4, tile_id_blocks + BBS_TILE_BLOCK_OFFSET,
                                                         BBS_TRANSFER_SIZE);
}

/* reqBBS_813ED40: queues the BBS graphics for the request board screen */
Next reqBBS_813ED40(void) {
    queue_bbs_tile_transfer();
    RETURN_TO_CALLER();
}

/* ── reqBBS_813ED5C ── */
/* reqBBS_813ED5C: 0813ED5C-0813ED60 THUMB, bn6f reqBBS.s:1588.
 * Saves r4-r7 and lr, then restores them and returns to the caller.
 * Net effect: no register or memory change, just a return to LR. */
static void reqBBS_813ED5C_body(void) {
    /* Nothing to do: the saved registers are restored unchanged. */
}

/* inputs: lr; outputs: none; preserved: r4 r5 r6 r7 */
Next reqBBS_813ED5C(void) {
    reqBBS_813ED5C_body();
    RETURN_TO_CALLER();
}

/* ── reqBBS_813ED60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_813ED60(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Cursor stops at the last row of the visible window; any extra rows scroll the page. */
#define REQBBS_CURSOR_MAX 7

/* Data the request board GUI points to; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 EntryFlagOffset; /* added to the flag base to get the entry's event flag */
} ReqBBSBoardInfo;

/* Places the cursor and page for the selected request entry.
 * entry_id is the entry's address in reqBBS_eRequestEntriesIDs.
 * Only runs when the GUI has entries and the entry's event flag (flag_base + the
 * flag offset stored in the GUI's sub-object) is set. */
void reqbbs_update_cursor(ReqBBSGui *gui, u32 flag_base, u32 entry_id) {
    if (gui->NumRequests == 0) {
        return;
    }

    u32 flag = flag_base + ((ReqBBSBoardInfo *)gui->TwoTextRelatedPointers)->EntryFlagOffset;
    if (call_TestEventFlag_reqBBS_813ED60(flag)) { /* flag not set: leave the cursor alone */
        return;
    }

    u32 row = entry_id - A_reqBBS_eRequestEntriesIDs;
    if ((s32)row >= REQBBS_CURSOR_MAX) {
        /* Past the visible window: pin the cursor and scroll the page. */
        u32 page = row - REQBBS_CURSOR_MAX;
        gui->CursorPos = REQBBS_CURSOR_MAX;
        gui->PagePos = page;
        gui->PrevPagePos = page;
    } else {
        /* Inside the window: cursor follows the row, page stays at the top. */
        gui->CursorPos = row;
        gui->PagePos = 0;
        gui->PrevPagePos = 0;
    }
}

/* reqBBS_813ED60: r5 = GUI, r3 = flag base, r7 = entry id. The original pops r0
 * back to its entry value on return, but the TestEventFlag wrapper may change r0,
 * so save it on entry and restore it before returning. r4-r7 are never written
 * by the typed code, so they need no handling. */
Next reqBBS_813ED60(void) {
    u32 entry_r0 = R0;
    reqbbs_update_cursor(G(ReqBBSGui, R5), R3, R7);
    R0 = entry_r0;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813ED98 ── */
enum {
    REQBBS_KEY_UP = 0x40,   /* joypad bit for Up */
    REQBBS_KEY_DOWN = 0x80, /* joypad bit for Down */
    REQBBS_BOTTOM_ROW = 7   /* lowest cursor row shown on one page */
};

/* Up/Down on the request list: move the cursor within the visible rows, or scroll the page
 * when the cursor is already at the edge. Down stops once the last request is on screen. */
static void reqbbs_handle_list_input(ReqBBSGui *gui) {
    u32 last_index = gui->NumRequests - 1; /* reqBBS_GUI.totalNewRequests, minus one */
    u32 cursor = gui->CursorPos;
    u32 page = gui->PagePos;
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->LowSensitivityHeld;

    if (pressed & REQBBS_KEY_UP) {
        if (cursor != 0) {
            gui->CursorPos = cursor - 1;
        } else if (page != 0) {
            gui->PagePos = page - 1;
        }
        return;
    }

    if (!(pressed & REQBBS_KEY_DOWN)) { /* not Down: nothing to do */
        return;
    }

    /* Down */
    if (cursor != last_index && cursor != REQBBS_BOTTOM_ROW) {
        gui->CursorPos = cursor + 1;
        return;
    }
    /* Cursor is at the bottom row or the last request: scroll the page if more remain. */
    if (page + cursor != last_index) {
        gui->PagePos = page + 1;
    }
}

/* reqBBS_813ED98: 0813ED98-0813EDE4 THUMB, bn6f reqBBS.s:1632 */
Next reqBBS_813ED98(void) {
    reqbbs_handle_list_input(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813EDE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_reqBBS_813EDE4(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_reqBBS_813EDE4(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    SELECTOR_SEQUENCE_OFFSET = 2,
    SELECTOR_VRAM_DEST = 0x06017F80,
    SELECTOR_FRAME_SIZE = 0x80,
    SELECTOR_SPRITE_SIZE = 0x40000000,
    SELECTOR_X = 3,
    SELECTOR_FIRST_ROW_Y = 0x18,
    SELECTOR_ROW_HEIGHT = 0x10,
    SELECTOR_ATTR2 = 0xC3FC,
    SELECTOR_OAM_ORDER = 3,
    SELECTOR_SEQUENCE_END = 0xFF,
    SELECTOR_LOOP_START = 1
};

/* The selector animation starts two bytes into the OAM attribute word. */
static const u8 *const selector_sequence = (const u8 *)(uintptr_t)(A_dword_813EE40 + SELECTOR_SEQUENCE_OFFSET);

/* Upload the current selector frame, advance its animation and draw it
 * on the selected BBS row. Preserve the caller's four input values. */
struct bbs_entry_regs reqbbs_stream_and_queue(u32 saved_first, u32 saved_second, u32 saved_third, u32 saved_fourth,
                                              ReqBBSGui *obj) {
    u32 frame = selector_sequence[obj->CursorAnimStep];

    call_QueueEightWordAlignedGFXTransfer_reqBBS_813EDE4(A_unk_201AA04 + frame * SELECTOR_FRAME_SIZE,
                                                         SELECTOR_VRAM_DEST, SELECTOR_FRAME_SIZE);

    /* Read the selected row and re-read the animation step after queuing the transfer. */
    u32 y = obj->CursorPos * SELECTOR_ROW_HEIGHT + SELECTOR_FIRST_ROW_Y;
    u32 attr01 = (SELECTOR_X << 16) | y;

    u32 next_step = obj->CursorAnimStep + 1;
    if (selector_sequence[next_step] == SELECTOR_SEQUENCE_END) {
        next_step = SELECTOR_LOOP_START;
    }
    obj->CursorAnimStep = next_step;

    call_sprite_queueOamEntryThunk_802FE28_reqBBS_813EDE4(attr01 | SELECTOR_SPRITE_SIZE, SELECTOR_ATTR2, 0,
                                                          SELECTOR_OAM_ORDER);

    return (struct bbs_entry_regs){saved_first, saved_second, saved_third, saved_fourth};
}

/* reqBBS_813EDE4: r5 = BBS GUI. All input registers are preserved. */
Next reqBBS_813EDE4(void) {
    struct bbs_entry_regs saved = reqbbs_stream_and_queue(R0, R1, R2, R3, G(ReqBBSGui, R5));
    R0 = saved.r0;
    R1 = saved.r1;
    R2 = saved.r2;
    R3 = saved.r3;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813EE58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_reqBBS_813EE58(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

enum {
    LSL_REG_MAX_SHIFT = 32,       /* shifts of this size or more yield 0 */
    TIMER_MASK_INIT = 0x3FFFFFFF, /* mask before any timer bit is toggled */
    TIMER_BUCKET_BIT_BASE = 10,   /* timer bucket bits start here (10..14) */
    TIMER_REMAINDER_BIT_TOP = 9,  /* timer remainder bit is this minus the remainder */
    LEVEL_BUCKET_BIT_BASE = 25,   /* level bucket bits start here (25..29) */
    LEVEL_REMAINDER_BIT_TOP = 24  /* level remainder bit is this minus the remainder */
};

/* ARM LSL by register: only the low byte of the amount counts,
 * and a shift of 32 or more yields 0. */
u32 lsl_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= LSL_REG_MAX_SHIFT) {
        return 0;
    }
    return value << amount;
}

/* Thresholds for the timer buckets, highest first. The last bucket is 0,
 * so a search over this table always stops there. */
static const u32 timer_threshold[5] = {0x28, 0x1E, 0x14, 0x0A, 0x00};

/* Returns the index of the first threshold that value reaches (0..4). */
static u32 timer_bucket(u32 value) {
    u32 bucket = 0;
    while (value < timer_threshold[bucket]) {
        bucket++;
    }
    return bucket;
}

/* Builds the mask from the battle object's timers. The original toggles one bit
 * per timer bucket, then one more bit for the remainder within that bucket.
 * The first half uses the 16-bit timer at +0x1E, the second the 8-bit value at +0x05.
 * Returns the mask that is passed to sprite_setUnk0x2c. */
static u32 reqBBS_build_mask(Rec_reqBBS_build_mask_battle_object *battle_object) {
    u32 mask = TIMER_MASK_INIT;

    /* Timer: bucket bits, then remainder bit. */
    u32 timer = battle_object->unk_1E;
    u32 bucket = timer_bucket(timer);
    u32 threshold = timer_threshold[bucket];
    mask ^= lsl_by_reg(1, TIMER_BUCKET_BIT_BASE + bucket);
    mask ^= lsl_by_reg(1, TIMER_REMAINDER_BIT_TOP - (timer - threshold));

    /* Level: bucket bits, then remainder bit. */
    u32 level = battle_object->unk_05;
    bucket = timer_bucket(level);
    threshold = timer_threshold[bucket];
    mask ^= lsl_by_reg(1, LEVEL_BUCKET_BIT_BASE + bucket);
    mask ^= lsl_by_reg(1, LEVEL_REMAINDER_BIT_TOP - (level - threshold));

    return mask;
}

/* Give the sprite of the first struct array entry the timer mask of the battle object as its script parameter. */
void reqBBS_set_timer_mask(Rec_reqBBS_build_mask_battle_object *battle_object) {
    call_sprite_setUnk0x2c_reqBBS_813EE58(reqBBS_build_mask(battle_object), (ObjectHeader *)eStructArr2008450);
}

/* reqBBS_813EE58(r5 = battle object) */
Next reqBBS_813EE58(void) {
    reqBBS_set_timer_mask(G(Rec_reqBBS_build_mask_battle_object, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813EEF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_reqBBS_813EEF4(u32 text_base, u32 entry_index, u32 work_buffer,
                                                             u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                             u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

/* Draw the text line for the object in r5 (its line index is at +4).
 * Each line id comes from a 5-entry table, read by index. */
#define BBS_TEXT_VRAM_DEST  0x6003C00u
#define BBS_TEXT_WIDTH_CODE 0xCu
#define BBS_TEXT_LAYER      1u

void request_bbs_text(Rec_request_bbs_text_obj *obj) {
    u32 line_index = obj->unk_04;
    u32 line_id = byte_813EF24[line_index];
    call_renderTextGfx_8045F8C_reqBBS_813EEF4(A_reqBBS_eTextScript, line_id, A_byte_201CA00, BBS_TEXT_VRAM_DEST,
                                              BBS_TEXT_WIDTH_CODE, BBS_TEXT_LAYER, A_dword_86B7AE0, 0);
}

/* reqBBS_813EEF4: 0813EEF4-0813EF2C THUMB, bn6f reqBBS.s:1823
 * inputs: r5 (object)   outputs: r5 r10 r11
 * The original pushes and pops r4-r7, so the callee's changes to them are undone
 * before returning. r10/r11 are left by the callee. */
Next reqBBS_813EEF4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    request_bbs_text(G(Rec_request_bbs_text_obj, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_drawRequestBBS ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_drawRequestBBS(u32 start_col, u32 start_row, u32 block_index,
                                                                  u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    REQUEST_LIST_COLUMN = 1,
    REQUEST_LIST_ROW = 0,
    REQUEST_LIST_TILE_BLOCK = 2, /* 32x32 background tile block */
    REQUEST_LIST_WIDTH = 12,
    REQUEST_LIST_HEIGHT = 2
};

/* Draw the request-list background tiles: a 12 x 2 block of tile IDs from
 * tileIds_813DF44 into 32x32 tile block 2 at column 1, row 0.
 * The caller's two saved values are passed in and returned unchanged. */

request_bbs_saved_regs draw_request_bbs_tiles(u32 caller_value, u32 caller_bbs) {
    call_CopyBackgroundTiles_reqBBS_drawRequestBBS(REQUEST_LIST_COLUMN, REQUEST_LIST_ROW, REQUEST_LIST_TILE_BLOCK,
                                                   A_tileIds_813DF44, REQUEST_LIST_WIDTH, REQUEST_LIST_HEIGHT);
    request_bbs_saved_regs saved = {caller_value, caller_bbs};
    return saved;
}

/* reqBBS_drawRequestBBS (0813EF2C): r10 lr -> r5 (r4 and r5 preserved) */
Next reqBBS_drawRequestBBS(void) {
    request_bbs_saved_regs regs = draw_request_bbs_tiles(R4, R5);
    R4 = regs.r4;
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_init_s_2005780 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_init_s_2005780(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Request-BBS GUI layout, from the reqBBS_GUI offsets used in the disassembly. */
#define REQ_BBS_GUI_SIZE           0x2C /* bytes zero-filled at the start of reqBBS_GUI */
#define REQ_BBS_TEXTUAL_ENTRY_SIZE 0x2C /* bytes per reqBBS_textualPointers entry */

/* Resets the request-BBS GUI for text entry `index`. The point-count bytes
 * survive the reset; everything else in the GUI block is cleared, then the
 * index is stored and the entry pointer is set to that entry's text.
 * Returns reqBBS_textualPointers, which the original leaves in r2. */
u32 reqBBS_reset_gui_for_entry(u32 index) {

    /* Keep the three point-count bytes across the clear. */
    u8 numPoints = eReqBBSGui.NumPoints;
    u8 totalPointsIndex = eReqBBSGui.RequestRank;
    u8 unk0F = eReqBBSGui.SelectedRequestId;

    call_ZeroFillByWord_reqBBS_init_s_2005780(A_eReqBBSGui, REQ_BBS_GUI_SIZE);

    eReqBBSGui.NumPoints = numPoints;
    eReqBBSGui.RequestRank = totalPointsIndex;
    eReqBBSGui.SelectedRequestId = unk0F;
    eReqBBSGui.Unk_04 = index;

    /* Point the entry pointer at this index's text. */
    eReqBBSGui.TwoTextRelatedPointers =
        (ReqBBSTextPointers *)((u8 *)reqBBS_textualPointers + index * REQ_BBS_TEXTUAL_ENTRY_SIZE);

    return A_reqBBS_textualPointers;
}

/* reqBBS_init_s_2005780(r0 = entry index) -> r2 = reqBBS_textualPointers */
Next reqBBS_init_s_2005780(void) {
    R2 = reqBBS_reset_gui_for_entry(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_subsystemCotnrol ── */
/* reqBBS_subsystemCotnrol (0813F404-0813F474): runs the handler for the current
 * ReqBBS subsystem. The handler address comes from ReqBBSSubSystemJumpTable at the
 * byte stored in eReqBBSGui + SubsystemJumpTableOffset. */

/* register form: the handler is guest code that may clobber r4-r9, r12 and lr.
 * The original saves them with push {r4-r7,lr} and push {r1-r3} (where r1=r8,
 * r2=r9, r3=r12), then restores them with the matching pops. This helper makes the
 * same stack writes and reads, so memory and SP match the original. */
static void call_reqbbs_handler(u32 handler, u32 table_offset, u32 gui) {
    u32 saved_lr = LR;
    Rec_reqbbs_handler_sp *sp;

    /* push {r4-r7,lr} */
    sp = G(Rec_reqbbs_handler_sp, SP - 20);
    ST32((u32)(uintptr_t)sp, R4);
    ST32((u32)(uintptr_t)sp + 4, R5);
    ST32((u32)(uintptr_t)sp + 8, R6);
    ST32((u32)(uintptr_t)sp + 12, R7);
    ST32((u32)(uintptr_t)sp + 16, saved_lr);
    SP = (u32)(uintptr_t)sp;

    /* push {r1-r3}: mov r1,r8 / mov r2,r9 / mov r3,r12 happen first */
    sp = G(Rec_reqbbs_handler_sp, SP - 12);
    ST32((u32)(uintptr_t)sp, R8);
    ST32((u32)(uintptr_t)sp + 4, R9);
    ST32((u32)(uintptr_t)sp + 8, R12);
    SP = (u32)(uintptr_t)sp;

    /* The handler sees r0 = its address, r1 = table offset, r2 = r9, r3 = r12,
     * r5 = the GUI struct. */
    R0 = handler;
    R1 = table_offset;
    R2 = R9;
    R3 = R12;
    R5 = gui;
    GUEST_CALL_ADDR(handler);

    /* pop {r1-r3}, then mov r8,r1 / mov r9,r2 / mov r12,r3 */
    sp = G(Rec_reqbbs_handler_sp, SP);
    R8 = LD32((u32)(uintptr_t)sp);
    R9 = LD32((u32)(uintptr_t)sp + 4);
    R12 = LD32((u32)(uintptr_t)sp + 8);
    SP = (u32)(uintptr_t)sp + 12;

    /* pop {r4-r7,pc}: the saved lr becomes the return address */
    sp = G(Rec_reqbbs_handler_sp, SP);
    R4 = LD32((u32)(uintptr_t)sp);
    R5 = LD32((u32)(uintptr_t)sp + 4);
    R6 = LD32((u32)(uintptr_t)sp + 8);
    R7 = LD32((u32)(uintptr_t)sp + 12);
    LR = LD32((u32)(uintptr_t)sp + 16);
    SP = (u32)(uintptr_t)sp + 20;
}

/* Reads the current subsystem's jump-table offset and handler, then runs the handler. */
static void reqbbs_subsystem_control(void) {
    u32 table_offset = eReqBBSGui.SubsystemJumpTableOffset;
    u32 handler = ReqBBSSubSystemJumpTable[table_offset / sizeof(*ReqBBSSubSystemJumpTable)];
    call_reqbbs_handler(handler, table_offset, A_eReqBBSGui);
}

/* Outputs r4-r9 and r12 are restored by the helper, so the adapter writes no results.
 * r10 and r11 are left as the handler leaves them. */
Next reqBBS_subsystemCotnrol(void) {
    reqbbs_subsystem_control();
    RETURN_TO_CALLER();
}
