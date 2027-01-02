/*
 * menu/request_bbs_menu.c
 * The request board: list of requests, rank, accept and finish.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── OpenReqBBSMenu813F474 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_OpenReqBBSMenu813F474(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_OpenReqBBSMenu813F474(u32 flag) {
    story_flag_set(flag);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

ReqBBSGui *reqBBS_813FDA8_init(ReqBBSGui *gui);
void load_request_entries(ReqBBSGui *menu);
RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_value);

Rec_copy_text_data_object *copy_text_data(Rec_copy_text_data_object *object);
/* generated wrapper: reqBBS_copyTextDataToRAM calls its typed function copy_text_data directly (C values, no guest registers) */
static inline Rec_copy_text_data_object *call_reqBBS_copyTextDataToRAM(Rec_copy_text_data_object *object) {
    return copy_text_data(object);
}

void render_request_names(u32 entry_index, Rec_render_request_names_owner *owner);
void draw_request_bbs_text(u16 *text_script);

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
void render_selected_entry_header(ReqBBSGui *gui);

enum {
    TEXTUAL_SEEN_FLAG_BASE = 5, /* word of reqBBS_textualPointers: first "seen" flag */
    TEXTUAL_NEW_FLAG_BASE = 6,  /* word of reqBBS_textualPointers: first "new" flag */
    REQUEST_BBS_OVERLAY_PALETTE = 0x17,
    OPENING_FADE_TYPE = 8,
    OPENING_FADE_SPEED = 0x10,
    MENU_STATE_HEADER_VIEW = 4,
    MENU_STATE_LOADING_VIEW = 0x28,
    VIEW_ENTRY_TIMER_FRAMES = 5,
    HEADER_VIEW_DISPLAY_CONTROL = 0x5E40,
    LOADING_VIEW_DISPLAY_CONTROL = 0x5F40
};

/* Open the Request BBS menu screen.
 * If the intro event flag (0x173A) is set and the current request is new,
 * mark it seen, clear the intro flag, and reset its slot.  Either way,
 * clear the menu state fields, run the screen bring-up chain,
 * apply overlays/fade, spawn entry graphics, and enter either the header
 * view (unread entry selected) or the loading view. */
static void open_req_bbs_menu(ReqBBSGui *gui, u32 background_value, u16 *text_script, EmotionRecord *entry_graphics) {
    /* One-time intro-event cleanup */
    if (!call_TestEventFlagFromImmediate_OpenReqBBSMenu813F474(EVENT_FLAG_BANK_BEAST_OUT,
                                                               EVENT_FLAG_BBS_MENU_REQUEST)) {
        u32 slot = eReqBBSGui.SelectedRequestId;
        u32 new_flag = slot + reqBBS_textualPointers[TEXTUAL_NEW_FLAG_BASE];

        if (!call_TestEventFlag(new_flag)) {
            u32 seen_flag = slot + reqBBS_textualPointers[TEXTUAL_SEEN_FLAG_BASE];
            call_SetEventFlag_OpenReqBBSMenu813F474(seen_flag);
            call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BBS_MENU_REQUEST);
            eReqBBSGui.SelectedRequestId = 0;
        }
    }

    /* Clear menu state fields */
    gui->AnimationTimer0 = 0;
    gui->CursorPos = 0;
    gui->PagePos = 0;
    gui->PrevPagePos = 0;
    gui->CursorAnimStep = 0;
    gui->UnkState_0B = 0;

    /* Screen bring-up chain */
    ReqBBSGui *menu = reqBBS_813FDA8_init(gui);
    load_request_entries(menu);
    menu = draw_request_bbs_background(menu, background_value).menu;
    menu = (ReqBBSGui *)call_reqBBS_copyTextDataToRAM((Rec_copy_text_data_object *)menu);
    render_request_names(menu->PagePos, (Rec_render_request_names_owner *)menu);
    draw_request_bbs_text(text_script);

    /* Info overlays and screen fade */
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_toolkit_applyOverlayPalette_80015FC(REQUEST_BBS_OVERLAY_PALETTE);
    call_SetScreenFade(OPENING_FADE_TYPE, OPENING_FADE_SPEED);

    /* Spawn entry graphics records */
    walk_emotion_records(entry_graphics, 0, 0);

    /* Choose initial view: header for an unread selected entry, else loading */
    if (menu->NumRequests != 0 && menu->NumNewRequests == 0) {
        menu->SubsystemJumpTableOffset = MENU_STATE_HEADER_VIEW;
        menu->AnimationTimer0 = VIEW_ENTRY_TIMER_FRAMES;
        render_selected_entry_header(menu);
        eToolkit.RenderInfoPtr->LCDControl = HEADER_VIEW_DISPLAY_CONTROL;
    } else {
        menu->SubsystemJumpTableOffset = MENU_STATE_LOADING_VIEW;
        menu->AnimationTimer0 = VIEW_ENTRY_TIMER_FRAMES;
        eToolkit.RenderInfoPtr->LCDControl = LOADING_VIEW_DISPLAY_CONTROL;
    }
}

Next OpenReqBBSMenu813F474(void) {
    u32 preserved[3] = {R4, R5, R6};
    open_req_bbs_menu(G(ReqBBSGui, R5), R4, G(u16, A_reqBBS_eTextScript), G(EmotionRecord, A_reqBBS_entriesGfx));
    R4 = preserved[0];
    R5 = preserved[1]; /* the caller gets its menu pointer back unchanged */
    R6 = preserved[2];
    RETURN_TO_CALLER();
}

/* ── UpdateReqBBSMenu813F550 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_UpdateReqBBSMenu813F550(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    ReqBBSGui *r5;
    u32 r10, r11;
} call_reqBBS_8140358_result;
/* register form: generated wrapper: reqBBS_8140358 has no typed C interface yet */
static inline call_reqBBS_8140358_result call_reqBBS_8140358(u32 r0, ReqBBSGui *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_8140358);
    return (call_reqBBS_8140358_result){G(ReqBBSGui, R5), R10, R11};
}

typedef struct {
    ReqBBSGui *r5;
    u32 r10, r11;
} call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550 call_reqBBS_813F8F0_UpdateReqBBSMenu813F550(
    ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550){G(ReqBBSGui, R5), R10, R11};
}

/* register form: generated wrapper: reqBBS_animateCursor has no typed C interface yet */
static inline void call_reqBBS_animateCursor(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_animateCursor);
}

typedef struct {
    u32 r10;
    u32 r11;
} ReqBBSMenuResult;

/* Per-frame update of the request BBS menu. Steps the animation timer down,
 * mirrors it into a second byte, copies two HUD positions, then runs the menu
 * sub-updates. Returns the r10/r11 left by the last sub-update. */
static ReqBBSMenuResult update_req_bbs_menu(ReqBBSGui *menu, Toolkit *toolkit) {
    S2009740 *anim = toolkit->Unk2009740_Ptr;

    /* Count the timer down by 8 while it is non-zero. Byte stores keep the
     * low 8 bits, as strb does. */
    u8 timer = anim->Unk_06;
    if (timer != 0) {
        u32 next = timer - 8;
        anim->Unk_06 = next;
        anim->BlendFadeLevel = next >> 4;
    }

    /* Copy the two 16-bit HUD positions from the menu record. */
    menu->PrevCursorPos = menu->CursorPos;
    menu->PrevPagePos = menu->PagePos;

    /* Unless a screen fade is running, run the menu update with argument 0. */
    if (!call_IsScreenFadeActive_UpdateReqBBSMenu813F550()) {
        menu = call_reqBBS_8140358(0, menu).r5;
    }

    call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550 after_menu = call_reqBBS_813F8F0_UpdateReqBBSMenu813F550(menu);
    menu = after_menu.r5;
    call_reqBBS_animateCursor((u32)(uintptr_t)menu);

    return (ReqBBSMenuResult){after_menu.r10, after_menu.r11};
}

/* UpdateReqBBSMenu813F550: r2 r5 r10 in; r10 r11 out; r5 preserved. */
Next UpdateReqBBSMenu813F550(void) {
    call_SetRenderInfoLCDControl(0x1F40);
    ReqBBSMenuResult res = update_req_bbs_menu(G(ReqBBSGui, R5), G(Toolkit, R10));
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── ExitReqBBSMenu813F590 ── */
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
}

u32 reset_to_opening_state(void);
/* generated wrapper: resetGameStateToOpening_8005F84 calls its typed function reset_to_opening_state directly (C values, no guest registers) */
static inline void call_resetGameStateToOpening_8005F84(void) {
    reset_to_opening_state();
}

enum {
    /* display control: 1D sprite mapping, all four backgrounds and sprites on */
    REQ_BBS_EXIT_LCD_CONTROL = 0x1F40,
    /* value of the second byte of each control pair after the reset */
    CONTROL_PAIR_NONE = 0xFF
};

/* The memory behind the BBS text pointers, layout as this function uses it:
 * where to report the number of new requests. */
typedef struct {
    u8 pad_00[0x20];
    u32 *NewRequestCountOut;
} ExitReqBBSTextRecord;

/* The two toolkit pointers this function follows, layout as it uses them. */
typedef struct {
    u8 pad_00[0x1C];
    Rec_exit_req_bbs_menu_ctrl *Control;
    Rec_exit_req_bbs_menu_ow_state *OverworldState;
} ExitReqBBSToolkit;

/* Exit the BBS request screen: once the fade is over, report the new request
 * count, unlock the player, clear the control and overworld state and reset
 * the game to the opening screen. */
static void exit_req_bbs_menu(ReqBBSGui *panel) {
    eToolkit.RenderInfoPtr->LCDControl = REQ_BBS_EXIT_LCD_CONTROL;

    /* keep drawing the request panel while the screen fades */
    panel = reqBBS_drawRequestPanel(panel);

    if (call_IsScreenFadeActive()) {
        return;
    }

    u8 new_requests = panel->NumNewRequests;
    ExitReqBBSTextRecord *text_record = (ExitReqBBSTextRecord *)panel->TwoTextRelatedPointers;
    *text_record->NewRequestCountOut = new_requests;

    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();

    ExitReqBBSToolkit *toolkit = (ExitReqBBSToolkit *)&eToolkit;
    Rec_exit_req_bbs_menu_ctrl *control = toolkit->Control;
    control->unk_09 = 0;
    control->unk_0A = 0;
    control->unk_01 = CONTROL_PAIR_NONE;
    control->unk_05 = CONTROL_PAIR_NONE;
    control->unk_03 = CONTROL_PAIR_NONE;
    control->unk_07 = CONTROL_PAIR_NONE;
    control->unk_00 = 0;
    control->unk_04 = 0;
    control->unk_02 = 0;
    control->unk_06 = 0;

    Rec_exit_req_bbs_menu_ow_state *overworld_state = toolkit->OverworldState;
    overworld_state->unk_00 = 0;
    overworld_state->unk_04 = 0;
    overworld_state->unk_06 = 0;

    call_resetGameStateToOpening_8005F84();
}

/* ExitReqBBSMenu813F590(r5) */
Next ExitReqBBSMenu813F590(void) {
    u32 held_r5 = R5, held_r8 = R8, held_r9 = R9;
    exit_req_bbs_menu(G(ReqBBSGui, R5));
    R5 = held_r5;
    R8 = held_r8;
    R9 = held_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F5EC ── */
ReqBBSGui *chatbox_request_bbs(u16 *script_array, u32 script_index, u32 row_tiles, ReqBBSGui *caller_gui);
struct ReqBBSResult reqBBS_8140600_typed(u32 request_number, ReqBBSGui *request_arg_a, u32 request_arg_b);
void draw_chatbox_tiles(void);
void render_selected_entry_header(ReqBBSGui *gui);

enum {
    BOARD_LCD_CONTROL = 0x5F40,          /* render info LCD control value while the board opens */
    BLEND_FADE_STEP = 8,                 /* fade progress per frame */
    WINDOW_OPEN_STEP_reqBBS_813F5EC = 8, /* lines each window edge moves per frame */
    REQUEST_TEXT_PARAM = 4,              /* first text parameter for the request's script */
    STATE_SHOWING_REQUEST = 0x10,        /* board state once the request is on screen */
};

/* The board's text pointers, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 *RequestScripts; /* text archive with one script per request */
} RequestTextArchives;

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F5EC(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* Shows the request chosen on the request board: opens its script in the chatbox,
 * draws the chatbox tiles and the entry's header, and moves the board to the
 * showing state. Returns the board. */
static ReqBBSGui *reqBBS_showSelectedRequest(ReqBBSGui *entry) {
    const RequestTextArchives *archives;
    u32 selectedIndex, entryId;

    eToolkit.ChatboxPtr->TextParam1 = REQUEST_TEXT_PARAM;

    archives = (const RequestTextArchives *)entry->TwoTextRelatedPointers;
    selectedIndex = entry->CursorPos + entry->PagePos;
    entryId = reqBBS_eRequestEntriesIDs[selectedIndex];

    entry = chatbox_request_bbs(archives->RequestScripts, entryId, A_reqBBS_textualShades, entry);
    /* A no-op stub: it hands its arguments back, and the two numbers are unused. */
    entry = reqBBS_8140600_typed(0, entry, 0).request_arg_a;
    draw_chatbox_tiles();
    render_selected_entry_header(entry);

    entry->SubsystemJumpTableOffset = STATE_SHOWING_REQUEST;
    return entry;
}

/* Per-frame step while the request board opens. Advances the blend fade and widens
 * the window, counts the display timer down, and when it runs out shows the
 * selected request. Always finishes by drawing the request panel. */
static void reqBBS_stepEntry(ReqBBSGui *entry) {
    RenderInfo *renderInfo;
    S2009740 *fade;
    S200F3A0 *window;
    s32 timer;

    renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl = BOARD_LCD_CONTROL;

    /* The blend level is the fade progress divided by 16, taken from the unwrapped
     * sum before it is cut to a byte. */
    fade = eToolkit.Unk2009740_Ptr;
    {
        u32 progress = fade->Unk_06 + BLEND_FADE_STEP;
        fade->Unk_06 = progress;
        fade->BlendFadeLevel = progress >> 4;
    }

    /* Open the window upwards and downwards. */
    window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top -= WINDOW_OPEN_STEP_reqBBS_813F5EC;
    window->Win1Bottom += WINDOW_OPEN_STEP_reqBBS_813F5EC;

    /* Count the display timer down by one. */
    timer = entry->AnimationTimer0 - 1;
    entry->AnimationTimer0 = timer;

    if (timer <= 0) {
        entry = reqBBS_showSelectedRequest(entry);
    }

    call_reqBBS_813F8F0_reqBBS_813F5EC(entry);
}

/* Entry point: reqBBS_813F5EC(r5 = entry, r10 = toolkit) */
Next reqBBS_813F5EC(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqBBS_stepEntry(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F65C ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_clear(u32 flag);
u32 hide_chatbox_visible(void);
u32 reqbbs_flag_set(u32 text_index);
ReqBBSGui *chatbox_request_bbs(u16 *script_array, u32 script_index, u32 row_tiles, ReqBBSGui *caller_gui);
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
void queue_bbs_tile_block_transfer(void);
void draw_bbs_tile_strips(ReqBBSGui *selector);

enum {
    OPENING_COUNTER_END = 0x40, /* the opening fade advances while below this */
    OPENING_COUNTER_STEP = 8,
    BBS_WIN1_INSIDE_LAYERS = 0x1B,      /* layers shown inside window 1 while opening */
    CHATBOX_REQUEST_PENDING_FLAG = 0x8, /* chatbox flag that asks for the request text */
    REQUEST_FLAG_SET_TEXT_SCRIPT = 2,
    REQUEST_FLAG_CLEAR_TEXT_SCRIPT = 0x11,
    REQUEST_STATE_TEXT = 0x40 /* request BBS state while the text runs */
};

/* The request BBS text pointer table, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 EventFlagBase; /* event flag number of request entry 0 */
} ReqBBSFlagTable;

/* Index of the selected request inside reqBBS_eRequestEntriesIDs. */
static u32 request_entry_index(ReqBBSGui *req) {
    return req->CursorPos + req->PagePos;
}

/* Per-frame BBS request step: advance the opening fade, start the selected
 * request's text when the chatbox asks for it, then draw the board. */
static void reqbbs_step(ReqBBSGui *req, u16 *text_archive) {
    S2009740 *opening = eToolkit.Unk2009740_Ptr;
    u8 counter = opening->Unk_06;

    /* The blend fade level follows the high nibble of the opening counter. */
    if (counter < OPENING_COUNTER_END) {
        u8 advanced = counter + OPENING_COUNTER_STEP;
        opening->Unk_06 = advanced;
        opening->BlendFadeLevel = advanced >> 4;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = BBS_WIN1_INSIDE_LAYERS;
    }

    if (chatbox_mask_eFlags(CHATBOX_REQUEST_PENDING_FLAG) != 0) {
        u32 index = request_entry_index(req);
        u32 event_flag =
            reqBBS_eRequestEntriesIDs[index] + ((const ReqBBSFlagTable *)req->TwoTextRelatedPointers)->EventFlagBase;
        EventFlagByte flag_state = story_flag_test(event_flag);

        /* If the request's event flag is set, clear it. The original then
         * stores the new request count back unchanged. */
        if ((flag_state.value & flag_state.mask) != 0) {
            story_flag_clear(event_flag);
            req->NumNewRequests = req->NumNewRequests;
        }

        hide_chatbox_visible();
        index = request_entry_index(req);

        /* Pick the text script by whether the entry's event flag is set. */
        u8 entry_id = reqBBS_eRequestEntriesIDs[index];
        u32 script_index =
            (reqbbs_flag_set(entry_id) != 0) ? REQUEST_FLAG_SET_TEXT_SCRIPT : REQUEST_FLAG_CLEAR_TEXT_SCRIPT;

        req = chatbox_request_bbs(text_archive, script_index, A_reqBBS_textualShades, req);
        req->SubsystemJumpTableOffset = REQUEST_STATE_TEXT;
    }

    req = reqBBS_drawRequestPanel(req);
    queue_bbs_tile_block_transfer();
    draw_bbs_tile_strips(req);
}

/* reqBBS_813F65C: inputs r5 (request struct) and r10 (toolkit). */
Next reqBBS_813F65C(void) {
    u32 object = R5;
    u32 held_r9 = R9;
    reqbbs_step(G(ReqBBSGui, R5), G(u16, A_reqBBS_eTextScript));
    R5 = object;
    R9 = held_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F6F8 ── */
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);

enum {
    MENU_STATE_FINISHED = 4, /* request handler jump table offset once the animation is over */
    SCROLL_STEP = 8,         /* per-frame decrease of the scratch object's position */
    WINDOW_STEP = 8,         /* per-frame movement of each window edge */
    WINDOW_ANIMATING_LAYERS = 0x1B,
    WINDOW_ALL_LAYERS = 0x3F,
    WINDOW_EDGE_MAX = 0xFF /* final far edge of the window, its near edge being 0 */
};

/* reqBBS_813F6F8
 *
 * Per-frame tick of the BBS request handler: moves the two scratch objects of
 * the toolkit and draws the request panel. When the animation timer runs out,
 * it marks the menu as finished, redraws the background and resets the second
 * scratch object to its final values before drawing the panel.
 */
static void reqBBS_813F6F8_impl(ReqBBSGui *menu, u32 callerValue) {
    S2009740 *scroll = eToolkit.Unk2009740_Ptr;
    u32 position = scroll->Unk_06 - SCROLL_STEP;
    scroll->Unk_06 = position;
    scroll->BlendFadeLevel = position >> 4;

    eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = WINDOW_ANIMATING_LAYERS;

    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top += WINDOW_STEP;
    window->Win1Bottom -= WINDOW_STEP;

    s32 framesLeft = menu->AnimationTimer0 - 1;
    menu->AnimationTimer0 = framesLeft;
    if (framesLeft > 0) {
        reqBBS_drawRequestPanel(menu);
        return;
    }

    menu->SubsystemJumpTableOffset = MENU_STATE_FINISHED;
    draw_request_bbs_background(menu, callerValue);

    window = eToolkit.Unk200f3a0_Ptr;
    window->Win1InsideLayers = WINDOW_ALL_LAYERS;
    window->OutsideWindowLayers = WINDOW_ALL_LAYERS;
    window->Unk_03 = WINDOW_EDGE_MAX;
    window->Unk_02 = 0;
    window->Win1Top = WINDOW_EDGE_MAX;
    window->Win1Bottom = 0;

    reqBBS_drawRequestPanel(menu);
}

Next reqBBS_813F6F8(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqBBS_813F6F8_impl(G(ReqBBSGui, R5), R4);
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F754 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_813F754(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);

enum {
    REQUEST_WIN1_INSIDE_LAYERS = 0x1A,    /* layers shown inside window 1 */
    REQUEST_OUTSIDE_WINDOW_LAYERS = 0x36, /* layers shown outside the windows */
    REQUEST_FADE_UNK_02_INIT = 0xFF,
    REQUEST_WIN1_START_LINE = 0x50, /* window 1 starts with top and bottom on this line */
    REQUEST_BLEND_CONTROL_LOW = 0xF7,
    BBS_SUBSYSTEM_AFTER_FADE = 0x0C /* jump table offset the BBS continues at */
};

/* Set the BBS window and transition parameters in the fade block. */
static void init_fade_block(void) {
    S200F3A0 *fade_block = eToolkit.Unk200f3a0_Ptr;
    fade_block->Win1InsideLayers = REQUEST_WIN1_INSIDE_LAYERS;
    fade_block->OutsideWindowLayers = REQUEST_OUTSIDE_WINDOW_LAYERS;
    fade_block->Unk_03 = 0;
    fade_block->Unk_02 = REQUEST_FADE_UNK_02_INIT;
    fade_block->Win1Top = REQUEST_WIN1_START_LINE;
    fade_block->Win1Bottom = REQUEST_WIN1_START_LINE;
}

/* Drive the BBS screen transition: set up the fade parameters; when no screen
 * fade is running, also set the blend control, move the BBS to its next step
 * and set up the fade block again. Then draw the request panel. */
static void reqBBS_813F754_impl(ReqBBSGui *panel) {
    init_fade_block();

    if (!call_IsScreenFadeActive_reqBBS_813F754()) {
        S2009740 *blend = eToolkit.Unk2009740_Ptr;
        blend->BlendControlLow = REQUEST_BLEND_CONTROL_LOW;
        blend->BlendFadeLevel = 0;
        blend->Unk_06 = 0;
        panel->SubsystemJumpTableOffset = BBS_SUBSYSTEM_AFTER_FADE;
        init_fade_block();
    }

    reqBBS_drawRequestPanel(panel);
}

/* reqBBS_813F754(BBS GUI state) */
Next reqBBS_813F754(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqBBS_813F754_impl(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F7B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_813F7B0(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F7B0(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

enum {
    /* values this BBS setup puts in the f3a0 buffer */
    BBS_F3A0_UNK_02 = 0xFF,
    BBS_F3A0_UNK_03 = 0,
    BBS_F3A0_UNK_06 = 0x50,
    BBS_F3A0_UNK_07 = 0x50,
    BBS_F3A0_UNK_09 = 0x1A,
    BBS_F3A0_UNK_0A = 0x36,

    BBS_PENDING_REQUEST_MARKER = 0xF7,
    BBS_PENDING_REQUEST_JUMP_OFFSET = 0x1C /* panel's subsystem state once a request is marked */
};

/* Write the fixed byte sequence into the f3a0 toolkit buffer. */
static void set_f3a0_bytes(S200F3A0 *buf) {
    buf->Win1InsideLayers = BBS_F3A0_UNK_09;
    buf->OutsideWindowLayers = BBS_F3A0_UNK_0A;
    buf->Unk_03 = BBS_F3A0_UNK_03;
    buf->Unk_02 = BBS_F3A0_UNK_02;
    buf->Win1Top = BBS_F3A0_UNK_07;
    buf->Win1Bottom = BBS_F3A0_UNK_06;
}

/* Prepare the BBS request: configure the f3a0 buffer and, unless a screen fade
 * is active, write the pending-request marker and set up the buffer again.
 * Then draw the request panel. */
static void bbs_request_setup(ReqBBSGui *panel) {
    set_f3a0_bytes(eToolkit.Unk200f3a0_Ptr);

    /* no pending mark while the screen is fading */
    if (!call_IsScreenFadeActive_reqBBS_813F7B0()) {
        S2009740 *bbs = eToolkit.Unk2009740_Ptr;
        bbs->BlendControlLow = BBS_PENDING_REQUEST_MARKER;
        bbs->BlendFadeLevel = 0;
        bbs->Unk_06 = 0;
        panel->SubsystemJumpTableOffset = BBS_PENDING_REQUEST_JUMP_OFFSET;

        /* Re-initialise the f3a0 buffer after marking the request. */
        set_f3a0_bytes(eToolkit.Unk200f3a0_Ptr);
    }

    call_reqBBS_813F8F0_reqBBS_813F7B0(panel);
}

Next reqBBS_813F7B0(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    bbs_request_setup(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F80C ── */
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F80C(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

void render_selected_entry_header(ReqBBSGui *gui);

enum {
    REQBBS_LCD_CONTROL = 0x5F40,
    REQBBS_FADE_COUNTER_STEP = 8,
    REQBBS_WINDOW_WIDEN_LINES = 8,
    REQBBS_STATE_OPENED = 0x20
};

/* Per-frame tick of the request BBS screen's opening.
 * Sets the LCD control, advances the fade counter (the blend level is the counter / 16)
 * and widens window 1 at both edges. When the opening timer runs out, runs the BBS text
 * script (entry 1 if there are no requests, else 0), draws the selected entry's header
 * and moves the screen to its opened state. The request panel is drawn every frame. */
static void tick_reqBBS(ReqBBSGui *gui, u16 *text_script) {
    S2009740 *fade;
    S200F3A0 *window;
    u32 counter;
    s32 timer;

    eToolkit.RenderInfoPtr->LCDControl = REQBBS_LCD_CONTROL;

    /* The blend level follows the unwrapped sum. */
    fade = eToolkit.Unk2009740_Ptr;
    counter = fade->Unk_06 + REQBBS_FADE_COUNTER_STEP;
    fade->Unk_06 = counter;
    fade->BlendFadeLevel = counter >> 4;

    window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top -= REQBBS_WINDOW_WIDEN_LINES;
    window->Win1Bottom += REQBBS_WINDOW_WIDEN_LINES;

    /* Signed: a timer already at zero also counts as run out. */
    timer = gui->AnimationTimer0 - 1;
    gui->AnimationTimer0 = timer;

    if (timer <= 0) {
        chatbox_runScript_impl(text_script, gui->NumRequests == 0 ? 1 : 0);
        render_selected_entry_header(gui);
        gui->SubsystemJumpTableOffset = REQBBS_STATE_OPENED;
    }
    call_reqBBS_813F8F0_reqBBS_813F80C(gui);
}

/* reqBBS_813F80C(r5 = BBS screen state, r10 = toolkit). r10 and r11 come from the callees. */
Next reqBBS_813F80C(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    tick_reqBBS(G(ReqBBSGui, R5), G(u16, A_reqBBS_eTextScript));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F868 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_reqBBS_813F868(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F868(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

enum {
    FADE_IN_COUNTER_END = 0x40, /* the fade-in counter stops advancing here */
    FADE_IN_COUNTER_STEP = 8,
    FADE_IN_WINDOW_LAYERS = 0x1B, /* layers shown inside window 1 while fading in */
    CHOSEN_WINDOW_LAYERS = 0x1F,  /* layers shown inside window 1 once the chatbox flag is set */
    CHATBOX_FLAG_REQUEST_CHOSEN = 8,
    REQUEST_CHOSEN_STATE = 0x24, /* menu state that follows the chatbox flag */
    REQUEST_CHOSEN_ANIM_FRAMES = 5,
    REQUEST_CHOSEN_SCREEN_FADE = 0x10, /* screen fade id */
    REQUEST_CHOSEN_FADE_TIMER = 8
};

/* Request BBS menu step: advance the fade-in, move on to the next menu state when the
 * chatbox flag is set, and draw the request panel. */
static void reqBBS_813F868_typed(ReqBBSGui *panel) {
    S2009740 *fade = eToolkit.Unk2009740_Ptr;
    u32 fade_counter = fade->Unk_06;
    if (fade_counter < FADE_IN_COUNTER_END) {
        fade_counter += FADE_IN_COUNTER_STEP;
        fade->Unk_06 = fade_counter;
        fade->BlendFadeLevel = fade_counter >> 4;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = FADE_IN_WINDOW_LAYERS;
    }

    /* Once the flag is set: hide the chatbox, switch state and start the screen fade. */
    if (!call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_REQUEST_CHOSEN)) {
        call_chatbox_8040818();
        panel->SubsystemJumpTableOffset = REQUEST_CHOSEN_STATE;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = CHOSEN_WINDOW_LAYERS;
        panel->AnimationTimer0 = REQUEST_CHOSEN_ANIM_FRAMES;
        call_SetScreenFade_reqBBS_813F868(REQUEST_CHOSEN_SCREEN_FADE, REQUEST_CHOSEN_FADE_TIMER);
    }

    call_reqBBS_813F8F0_reqBBS_813F868(panel);
}

Next reqBBS_813F868(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqBBS_813F868_typed(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F8B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_reqBBS_813F8B0(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);
/* generated wrapper: reqBBS_813FEB0 calls its typed function draw_request_bbs_background directly (C values, no guest registers) */
static inline void call_reqBBS_813FEB0_reqBBS_813F8B0(ReqBBSGui *menu) {
    draw_request_bbs_background(menu, 0);
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);

enum {
    WINDOW_CLOSE_LINES = 8, /* lines window 1 closes by, from each edge, per frame */
    EXIT_FADE_TYPE = 0xC,   /* screen fade used when there are no requests */
    EXIT_FADE_STEP = 0x10,
    STATE_REQUEST_LIST = 4, /* next screen state when there are requests */
    STATE_FADE_OUT = 8      /* next screen state when there are none */
};

/* Request BBS transition step: close window 1 a little from the top and bottom
 * and count down the screen's timer. When it runs out, either start the screen
 * fade (no requests) or move on to the request list and draw its background.
 * The request panel is drawn every time. */
static void bbs_transition_step(ReqBBSGui *gui) {
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top += WINDOW_CLOSE_LINES;
    window->Win1Bottom -= WINDOW_CLOSE_LINES;

    /* The timer is still running while the decremented value is positive. */
    u8 timer = gui->AnimationTimer0;
    gui->AnimationTimer0 = timer - 1;

    if (timer <= 1) {
        if (gui->NumRequests == 0) {
            call_SetScreenFade_reqBBS_813F8B0(EXIT_FADE_TYPE, EXIT_FADE_STEP);
            gui->SubsystemJumpTableOffset = STATE_FADE_OUT;
        } else {
            gui->SubsystemJumpTableOffset = STATE_REQUEST_LIST;
            call_reqBBS_813FEB0_reqBBS_813F8B0(gui);
        }
    }

    reqBBS_drawRequestPanel(gui);
}

/* reqBBS_813F8B0: r5 = Request BBS screen state. */
Next reqBBS_813F8B0(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    bbs_transition_step(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F8F0 ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void render_request_names(u32 entry_index, Rec_render_request_names_owner *owner);
void draw_bbs_background(void);
Rec_draw_bbs_request_tiles_bbs_state *draw_bbs_request_tiles(Rec_draw_bbs_request_tiles_bbs_state *bbs_state);
ReqBBSGui *render_request_status(ReqBBSGui *gui);
void render_rank_stars(ReqBBSGui *gui);
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);

enum {
    /* BBS states (jump table offsets) that change how the panel is drawn */
    STATE_WITHOUT_STATUS = 0x18,
    STATE_WITHOUT_ANIM_STEP_STORE = 0x10,

    /* values of the gate byte that allow the request status */
    STATUS_GATE_OPEN_MARKED = 0x50,
    STATUS_GATE_OPEN_ALL = 0xFF,

    /* the scrollbar OAM piece of the request list */
    SCROLLBAR_ATTR01_reqBBS_813F8F0 = 0xE40010,
    SCROLLBAR_TILE_WORD = 0x20002,
    SCROLLBAR_ATTR2_BASE_reqBBS_813F8F0 = 0xC000,
    SCROLLBAR_TRACK_LENGTH_reqBBS_813F8F0 = 0x7C,
    VISIBLE_REQUEST_ROWS = 8
};

/* Returns true when the request status applies to this panel: there are requests, the BBS is
 * not in the state without status, and the toolkit's gate byte is open. */
static bool request_status_visible(ReqBBSGui *panel) {
    const Rec_request_status_visible_ctx *ctx;
    u8 gate;

    if (panel->NumRequests == 0 || panel->SubsystemJumpTableOffset == STATE_WITHOUT_STATUS) {
        return false;
    }
    ctx = (const Rec_request_status_visible_ctx *)&eToolkit;
    gate = ctx->unk_1C->unk_07;
    return gate == STATUS_GATE_OPEN_MARKED || gate == STATUS_GATE_OPEN_ALL || gate == 0;
}

/* Draws one request panel. Refreshes the entity sprites, draws the request names and the
 * background, then the request tiles, the status and the rank stars, and finally queues the
 * scrollbar's OAM entry. Returns the panel pointer unchanged. */
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel) {
    ReqBBSGui *gui;

    run_all_update_handlers();
    update_estruct_sprites();

    render_request_names(panel->PagePos, (Rec_render_request_names_owner *)panel);
    draw_bbs_background();

    if (request_status_visible(panel)) {
        /* The original writes the byte it just read back to the same place; kept as-is. */
        u8 anim_step = panel->CursorAnimStep;
        if (panel->SubsystemJumpTableOffset != STATE_WITHOUT_ANIM_STEP_STORE) {
            panel->CursorAnimStep = anim_step;
        }
    }

    gui = (ReqBBSGui *)draw_bbs_request_tiles((Rec_draw_bbs_request_tiles_bbs_state *)panel);
    gui = render_request_status(gui);
    render_rank_stars(gui);

    compute_and_queue_oam_entry(SCROLLBAR_ATTR01_reqBBS_813F8F0, SCROLLBAR_TILE_WORD, gui->NumRequests, gui->PagePos,
                                VISIBLE_REQUEST_ROWS, SCROLLBAR_ATTR2_BASE_reqBBS_813F8F0,
                                SCROLLBAR_TRACK_LENGTH_reqBBS_813F8F0);
    return panel;
}

Next reqBBS_813F8F0(void) {
    u32 held_r8 = R8, held_r9 = R9;
    R5 = (u32)(uintptr_t)reqBBS_drawRequestPanel(G(ReqBBSGui, R5));
    R8 = held_r8;
    R9 = held_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_copyTextDataToRAM ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* reqBBS_copyTextDataToRAM: 0813F964-0813F9A0 THUMB, bn6f reqBBS.s:2651.
 * Decompresses the three text blobs for the text slot named by byte [object+4]
 * into their RAM buffers. Returns object unchanged (r5 is preserved). */
Rec_copy_text_data_object *copy_text_data(Rec_copy_text_data_object *object) {
    u32 slot = object->unk_04;
    const Rec_off_813F378 *entry = &off_813F378[slot]; /* each slot is two compressed pointers */

    bios_lz77_unpack((const void *)(uintptr_t)entry->unk_00, A_unk_2025A00);
    bios_lz77_unpack((const void *)(uintptr_t)entry->unk_04, A_unk_2029A00);
    bios_lz77_unpack((const void *)(uintptr_t)A_CompText87EFE14, A_unk_2033A00);

    return object;
}

/* reqBBS_copyTextDataToRAM(r5 = object) -> r5 (unchanged) */
Next reqBBS_copyTextDataToRAM(void) {
    R5 = (u32)(uintptr_t)copy_text_data(G(Rec_copy_text_data_object, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_addRequest_813F9A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

/* reqBBS request queue: slots are grouped in 64-slot blocks, and each block
 * has a u32 fill counter in reqBBS_numRequestsSent. */
#define REQUEST_ID_BASE   0x1B60u /* subtracted from the request pointer to get the slot index */
#define REQUEST_FLAG_BASE 0x1BA0u /* added to the slot index for the second event flag */
#define SLOTS_PER_BLOCK   64u

/* Appends one request to its block and bumps the block's fill counter.
 * The two values the caller wants preserved are handed back unchanged. */
RequestAppend append_request(u32 requestPtr, u32 keptValue, u8 *keptPointer) {
    u32 slotIndex = requestPtr - REQUEST_ID_BASE;
    u32 blockStart = slotIndex & ~(SLOTS_PER_BLOCK - 1); /* first slot of the block */
    u32 block = blockStart / SLOTS_PER_BLOCK;
    u8 *blockEntries = &reqBBS_requestEntriesList[blockStart];
    u32 count;
    RequestAppend result;

    call_SetEventFlag(requestPtr);
    call_SetEventFlag(slotIndex + REQUEST_FLAG_BASE);

    /* Read the counter after the flag calls, in case they touch it. */
    count = reqBBS_numRequestsSent[block];
    blockEntries[count] = slotIndex & (SLOTS_PER_BLOCK - 1);
    reqBBS_numRequestsSent[block] = count + 1;

    result.newCount = count + 1;
    result.counterAddr = A_reqBBS_numRequestsSent;
    result.blockAddr = (uintptr_t)blockEntries;
    result.savedR3 = keptValue;
    result.savedR7 = keptPointer;
    return result;
}

/* Thin adapter. r3 and r7 are passed in and returned unchanged, as the original's pop does. */
Next reqBBS_addRequest_813F9A0(void) {
    RequestAppend r = append_request(R0, R3, G(u8, R7));
    R1 = r.counterAddr;
    R2 = r.blockAddr;
    R3 = r.savedR3;
    R7 = (u32)(uintptr_t)r.savedR7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_initMemory_813F9DA ── */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill_reqBBS_initMemory_813F9DA(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_initMemory_813F9DA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum { REQBBS_ENTRY_LIST_BYTES = 0x80, REQBBS_FREE_SLOT = 0x80, REQBBS_STATE_WORD_BYTES = 4 };

/* Mark every request slot free and reset the request board state. */
void reqBBS_clearMemory(void) {
    call_ByteFill_reqBBS_initMemory_813F9DA(reqBBS_requestEntriesList, REQBBS_ENTRY_LIST_BYTES, REQBBS_FREE_SLOT);
    call_ZeroFillByWord_reqBBS_initMemory_813F9DA(A_reqBBS_numRequestsSent, REQBBS_STATE_WORD_BYTES);
    call_ZeroFillByWord_reqBBS_initMemory_813F9DA(A_unk_2000770, REQBBS_STATE_WORD_BYTES);
}

Next reqBBS_initMemory_813F9DA(void) {
    reqBBS_clearMemory();
    RETURN_TO_CALLER();
}

/* ── reqBBS_dead_initMemory_813F9F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill_reqBBS_dead_initMemory_813F9F8(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_dead_initMemory_813F9F8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    REQUEST_ENTRY_SIZE = 0x80, /* bytes in one slot's request-entry block */
    REQUEST_ENTRY_FILL = 0x80, /* byte value a cleared entry block is filled with */
    REQUEST_WORD_SIZE = 4      /* bytes in each per-slot word (sent counter, unk_2000770) */
};

/* Clear one request slot: its request-entry block, then the sent counter
 * and the word at unk_2000770 for that slot. */
static void clear_request_slot(u32 index) {
    call_ByteFill_reqBBS_dead_initMemory_813F9F8(&reqBBS_requestEntriesList[index * REQUEST_ENTRY_SIZE],
                                                 REQUEST_ENTRY_SIZE, REQUEST_ENTRY_FILL);
    call_ZeroFillByWord_reqBBS_dead_initMemory_813F9F8(A_reqBBS_numRequestsSent + index * REQUEST_WORD_SIZE,
                                                       REQUEST_WORD_SIZE);
    call_ZeroFillByWord_reqBBS_dead_initMemory_813F9F8(A_unk_2000770 + index * REQUEST_WORD_SIZE, REQUEST_WORD_SIZE);
}

/* reqBBS_dead_initMemory_813F9F8(r0 = slot index) -> no results */
Next reqBBS_dead_initMemory_813F9F8(void) {
    clear_request_slot(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_addRangeRequests ── */
RequestAppend append_request(u32 requestPtr, u32 entryR3, u8 *entryR7);

/* reqBBS_addRangeRequests: 0813FA24-0813FA54 THUMB, bn6f reqBBS.s:2890. Queues 48 requests, base ..
 * base+0x2F, where base is the word at dword_813FA50. The original's outer loop over base ids runs
 * exactly once. */
enum {
    REQUEST_RANGE_COUNT = 0x30, /* requests queued per base id */
};

RangeResult queue_range_requests(u8 *callerData) {
    for (u32 i = 0; i < REQUEST_RANGE_COUNT; i++) {
        append_request(dword_813FA50 + i, A_dword_813FA50, callerData);
    }

    RangeResult result;
    result.requestCount = REQUEST_RANGE_COUNT;
    result.baseTableAddr = A_dword_813FA50;
    return result;
}

/* reqBBS_addRangeRequests: inputs r10 lr */
Next reqBBS_addRangeRequests(void) {
    RangeResult result = queue_range_requests(G(u8, R7));
    R2 = result.requestCount;
    R3 = result.baseTableAddr;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FA54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_reqBBS_813FA54(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813FA54(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

enum {
    BBS_DISPLAY_SETTING_09 = 0x1A,
    BBS_DISPLAY_SETTING_0A = 0x36,
    BBS_DISPLAY_MASK = 0xFF,
    BBS_DISPLAY_SETTING_06_07 = 0x50,
    BBS_FADE_MASK = 0xF7,
    BBS_POST_FADE_STATE_OFFSET = 0x30
};

/* Configure the request board display. */
static void write_bbs_display_regs(void) {
    S200F3A0 *regs = eToolkit.Unk200f3a0_Ptr;

    regs->Win1InsideLayers = BBS_DISPLAY_SETTING_09;
    regs->OutsideWindowLayers = BBS_DISPLAY_SETTING_0A;
    regs->Unk_03 = 0;
    regs->Unk_02 = BBS_DISPLAY_MASK;
    regs->Win1Top = BBS_DISPLAY_SETTING_06_07;
    regs->Win1Bottom = BBS_DISPLAY_SETTING_06_07;
}

static void request_bbs(ReqBBSGui *panel) {
    write_bbs_display_regs();

    /* Advance the request panel once the screen fade has finished. */
    if (!call_IsScreenFadeActive_reqBBS_813FA54()) {
        S2009740 *fade_regs = eToolkit.Unk2009740_Ptr;

        fade_regs->BlendControlLow = BBS_FADE_MASK;
        fade_regs->BlendFadeLevel = 0;
        fade_regs->Unk_06 = 0;
        panel->SubsystemJumpTableOffset = BBS_POST_FADE_STATE_OFFSET;
        write_bbs_display_regs();
    }

    call_reqBBS_813F8F0_reqBBS_813FA54(panel);
}

Next reqBBS_813FA54(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    request_bbs(G(ReqBBSGui, R5));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FAB0 ── */
enum {
    REQBBS_LCD_CONTROL_reqBBS_813FAB0 = 0x5F40, /* display control value while the chatbox opens */
    BLEND_FADE_STEP_reqBBS_813FAB0 = 8,         /* fade progress added each frame */
    WINDOW_GROW_STEP = 8,                       /* pixels each window edge moves per frame */
    SELECT_CHATBOX_TEXT_SCRIPT = 6,             /* script of the request BBS archive shown in the select chatbox */
    STATE_SELECT_CHATBOX = 0x34                 /* menu state once the select chatbox is open */
};

ReqBBSGui *chatbox_request_bbs(u16 *script_array, u32 script_index, u32 row_tiles, ReqBBSGui *caller_gui);

u32 draw_select_chatbox(u32 preserved_r5);
/* generated wrapper: reqBBS_drawSelectChatbox calls its typed function draw_select_chatbox directly (C values, no guest registers) */
static inline void call_reqBBS_drawSelectChatbox(void) {
    draw_select_chatbox(0);
}

void redraw_chatbox_header(void);

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813FAB0(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* reqBBS_813FAB0 (0813FAB0): per-frame step of the reqBBS screen.
 * Sets the display control, advances the blend fade, grows window 1,
 * counts down the screen's animation timer and opens the chatbox when it
 * runs out. Then draws the request panel. */

/* Opens the reqBBS chatbox and sets up its header. */
static void reqbbs_open_chatbox(ReqBBSGui *req, u16 *text_archive) {
    eChatbox.TextParam2 = eReqBBSGui.SelectedRequestId;

    chatbox_request_bbs(text_archive, SELECT_CHATBOX_TEXT_SCRIPT, A_reqBBS_textualShades, req);
    call_reqBBS_drawSelectChatbox();
    redraw_chatbox_header();
}

static void reqbbs_813FAB0_body(ReqBBSGui *req, u16 *text_archive) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = REQBBS_LCD_CONTROL_reqBBS_813FAB0;

    /* The blend fade level is the fade progress divided by 16. */
    S2009740 *blend = eToolkit.Unk2009740_Ptr;
    u32 fade_progress = blend->Unk_06 + BLEND_FADE_STEP_reqBBS_813FAB0;
    blend->Unk_06 = fade_progress;
    blend->BlendFadeLevel = fade_progress >> 4;

    /* Window 1 opens upwards and downwards. */
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Win1Top -= WINDOW_GROW_STEP;
    window->Win1Bottom += WINDOW_GROW_STEP;

    /* When the animation timer runs out, open the chatbox and move on. */
    s32 countdown = req->AnimationTimer0 - 1;
    req->AnimationTimer0 = countdown;
    if (countdown <= 0) {
        reqbbs_open_chatbox(req, text_archive);
        req->SubsystemJumpTableOffset = STATE_SELECT_CHATBOX;
    }

    call_reqBBS_813F8F0_reqBBS_813FAB0(req);
}

/* Thin entry point: r5 is the request object. */
Next reqBBS_813FAB0(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqbbs_813FAB0_body(G(ReqBBSGui, R5), G(u16, A_reqBBS_eTextScript));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FB24 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
ReqBBSGui *chatbox_request_bbs(u16 *script_array, u32 script_index, u32 row_tiles, ReqBBSGui *caller_r5);
void draw_chatbox_tiles(void);
void render_chatbox_header(ReqBBSGui *gui);
u32 hide_chatbox_visible(void);
void load_request_entries(ReqBBSGui *menu);
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
void request_bbs_tile_transfer(void);
RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);

enum {
    SLIDE_TIMER_END = 0x40, /* the panel has finished sliding open */
    SLIDE_TIMER_STEP = 8,
    SLIDE_FADE_FULL = 4,        /* fade level that matches the finished slide */
    SLIDE_WINDOW_LAYERS = 0x1B, /* layers shown inside window 1 */
    SLIDE_BLEND_CONTROL = 0xF7,
    CHATBOX_REQUEST_STEP_FLAG = 8,  /* chatbox flag that lets the request step run */
    MENU_STATE_SHOW_MESSAGE = 0x38, /* jump table offsets of the next menu state */
    MENU_STATE_CLOSE_CHATBOX = 0x3C,
    CLOSE_ANIMATION_FRAMES = 6
};

/* Slide timer: until it reaches its end, step it up, derive the fade level
 * from it and set the layers shown inside window 1. */
static void advance_slide_timer(void) {
    S2009740 *slide = eToolkit.Unk2009740_Ptr;
    u32 timer = slide->Unk_06;

    if (timer >= SLIDE_TIMER_END) {
        return;
    }

    timer += SLIDE_TIMER_STEP;
    slide->Unk_06 = timer;
    slide->BlendFadeLevel = timer >> 4;

    eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = SLIDE_WINDOW_LAYERS;
}

/* Event flag set: show the selected request's text in the chatbox and move to
 * the message state. Returns the menu as the chatbox setup hands it back. */
static ReqBBSGui *open_chatbox(ReqBBSGui *menu, u16 *text_offsets) {
    menu = chatbox_request_bbs(text_offsets, eReqBBSGui.SelectedRequestId, A_reqBBS_textualShades, menu);
    menu->SubsystemJumpTableOffset = MENU_STATE_SHOW_MESSAGE;
    draw_chatbox_tiles();
    render_chatbox_header(menu);
    return menu;
}

/* Event flag clear: hide the chatbox, reload the request entries and set up
 * the closing state, with the slide shown as fully open. */
static void close_chatbox(ReqBBSGui *menu) {
    hide_chatbox_visible();
    load_request_entries(menu);

    menu->SubsystemJumpTableOffset = MENU_STATE_CLOSE_CHATBOX;

    eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = SLIDE_WINDOW_LAYERS;

    menu->AnimationTimer0 = CLOSE_ANIMATION_FRAMES;

    {
        S2009740 *slide = eToolkit.Unk2009740_Ptr;
        slide->BlendControlLow = SLIDE_BLEND_CONTROL;
        slide->BlendFadeLevel = SLIDE_FADE_FULL;
        slide->Unk_06 = SLIDE_TIMER_END;
    }
}

/* Finish step used when the chatbox flag is clear or after the chatbox is opened. */
static void finish_step_mask_or_open(ReqBBSGui *menu) {
    reqBBS_drawRequestPanel(menu);
    request_bbs_tile_transfer();
}

/* Finish step used after the chatbox is closed. */
static void finish_step_after_close(ReqBBSGui *menu) {
    reqBBS_drawRequestPanel(menu);
    draw_request_bbs_background(menu, 0);
}

/* One step of the request BBS chatbox. Advances the slide timer, then:
 *   chatbox flag clear                    -> draw only (no chatbox change)
 *   chatbox flag set, EVENT_173A set      -> open the chatbox, then draw
 *   chatbox flag set, EVENT_173A clear    -> close the chatbox, then draw */
static void reqBBS_chatboxStep(ReqBBSGui *menu, u16 *text_offsets) {
    EventFlagByte message_flag;

    advance_slide_timer();

    if (chatbox_mask_eFlags(CHATBOX_REQUEST_STEP_FLAG) == 0) {
        finish_step_mask_or_open(menu);
        return;
    }

    message_flag = story_flag_test_from_immediate(EVENT_173A >> 8, EVENT_173A & 0xFF);
    if ((message_flag.value & message_flag.mask) == 0) {
        close_chatbox(menu);
        finish_step_after_close(menu);
        return;
    }

    menu = open_chatbox(menu, text_offsets);
    finish_step_mask_or_open(menu);
}

/* reqBBS_813FB24(r5 = menu, lr = return) */
Next reqBBS_813FB24(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    reqBBS_chatboxStep(G(ReqBBSGui, R5), G(u16, A_reqBBS_requestInfo_textOffsets));
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FBC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_813FBC0(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 hide_chatbox_visible(void);
void load_request_entries(ReqBBSGui *menu);
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);

void queue_bbs_tile_block_transfer(void);
/* generated wrapper: reqBBS_8140588 calls its typed function queue_bbs_tile_block_transfer directly (C values, no guest registers) */
static inline void call_reqBBS_8140588_reqBBS_813FBC0(void) {
    queue_bbs_tile_block_transfer();
}

void draw_reqbbs_tile_rows(void);
/* generated wrapper: reqBBS_814030C calls its typed function draw_reqbbs_tile_rows directly (C values, no guest registers) */
static inline void call_reqBBS_814030C(void) {
    draw_reqbbs_tile_rows();
}

RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);

/* reqBBS_813FBC0: 0813FBC0-0813FC30 THUMB, bn6f reqBBS.s:3092
 * Slides the chatbox panel open, then either redraws the BBS screen
 * (chatbox flag clear) or hides the chatbox, reloads the request list and
 * moves to the next menu state. */

enum {
    CHATBOX_PROGRESS_MAX = 0x40, /* the panel stops sliding here */
    CHATBOX_PROGRESS_STEP = 8,
    CHATBOX_WINDOW_MODE = 0x1B,
    CHATBOX_MASK_FLAG = 8,  /* chatbox event flag bit that is tested */
    NEXT_MENU_STATE = 0x3C, /* jump table offset of the following menu step */
    MENU_STATE_FRAMES = 6,
    OPEN_PANEL_UNK_00 = 0xF7, /* stored in the first byte of the panel block */
    OPEN_PANEL_UNK_04 = 4     /* panel row value once the menu state advances */
};

/* Advance the chatbox slide progress by one step while it is below the maximum.
 * The progress's high nibble is mirrored to a second byte and the window mode is set. */
static void advance_chatbox_progress(void) {
    S2009740 *progress_block = eToolkit.Unk2009740_Ptr;
    u8 progress = progress_block->Unk_06;

    if (progress < CHATBOX_PROGRESS_MAX) {
        progress += CHATBOX_PROGRESS_STEP;
        progress_block->Unk_06 = progress;
        progress_block->BlendFadeLevel = progress >> 4;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = CHATBOX_WINDOW_MODE;
    }
}

/* One step of the BBS panel opening. The saved value is only handed through to
 * the background draw routine. */
static void chatbox_request_step(ReqBBSGui *menu, u32 background_saved_value) {
    advance_chatbox_progress();

    if (call_chatbox_mask_eFlags2009F38_reqBBS_813FBC0(CHATBOX_MASK_FLAG)) {
        /* Flag is clear: only redraw the BBS screen. */
        reqBBS_drawRequestPanel(menu);
        call_reqBBS_8140588_reqBBS_813FBC0();
        call_reqBBS_814030C();
        return;
    }

    /* Flag is set: hide the chatbox, rebuild the list and advance the menu state. */
    hide_chatbox_visible();
    load_request_entries(menu);

    menu->SubsystemJumpTableOffset = NEXT_MENU_STATE;
    eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = CHATBOX_WINDOW_MODE;
    menu->AnimationTimer0 = MENU_STATE_FRAMES;

    {
        S2009740 *panel_block = eToolkit.Unk2009740_Ptr;
        panel_block->BlendControlLow = OPEN_PANEL_UNK_00;
        panel_block->BlendFadeLevel = OPEN_PANEL_UNK_04;
        panel_block->Unk_06 = CHATBOX_PROGRESS_MAX;
    }

    menu = reqBBS_drawRequestPanel(menu);
    draw_request_bbs_background(menu, background_saved_value);
}

/* Thin adapter: the request menu is the input and is kept for the caller. */
Next reqBBS_813FBC0(void) {
    u32 kept_r8 = R8, kept_r9 = R9;
    u32 menu_address = R5;
    chatbox_request_step(G(ReqBBSGui, R5), R4);
    R5 = menu_address;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FC30 ── */
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813FC30(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);

enum {
    PANEL_SLIDE_STEP = 8,      /* how far the panel slides shut each frame */
    SLIDING_LAYER_MASK = 0x1B, /* layers shown while the panel is sliding */
    ALL_LAYERS_MASK = 0x3F,    /* every layer shown again once it is shut */
    WINDOW_FAR_EDGE = 0xFF,    /* far edge of a screen window when it is reset */
    STATE_PANEL_CLOSED = 4     /* menu state entered when the timer runs out */
};

/* Panel-close step of the BBS request menu. Slides the panel shut a little,
 * counts the timer down, and on expiry moves the menu to its next state,
 * redraws the background and resets the screen settings. */
static void request_bbs_step(ReqBBSGui *request, u32 incoming_value) {
    /* Step the slide counter down and store its high nibble alongside it.
     * The counter stays 32-bit so the shift sees the same bits as the original. */
    S2009740 *slide = eToolkit.Unk2009740_Ptr;
    u32 counter = slide->Unk_06 - PANEL_SLIDE_STEP;
    slide->Unk_06 = counter;
    slide->BlendFadeLevel = counter >> 4;

    /* Choose the visible layers and move the two panel edges. */
    S200F3A0 *screen = eToolkit.Unk200f3a0_Ptr;
    screen->Win1InsideLayers = SLIDING_LAYER_MASK;
    screen->Win1Top += PANEL_SLIDE_STEP;
    screen->Win1Bottom -= PANEL_SLIDE_STEP;

    /* Count the request timer down; keep waiting while it is still positive. */
    s32 timer = request->AnimationTimer0 - 1;
    request->AnimationTimer0 = timer;
    if (timer <= 0) {
        request->SubsystemJumpTableOffset = STATE_PANEL_CLOSED;
        request = draw_request_bbs_background(request, incoming_value).menu;

        S200F3A0 *reset_screen = eToolkit.Unk200f3a0_Ptr;
        reset_screen->Win1InsideLayers = ALL_LAYERS_MASK;
        reset_screen->OutsideWindowLayers = ALL_LAYERS_MASK;
        reset_screen->Unk_03 = WINDOW_FAR_EDGE;
        reset_screen->Unk_02 = 0;
        reset_screen->Win1Top = WINDOW_FAR_EDGE;
        reset_screen->Win1Bottom = 0;
    }

    call_reqBBS_813F8F0_reqBBS_813FC30(request);
}

/* reqBBS_813FC30: takes the request menu; its only outputs are left as they
 * were or set by the final callee, so nothing else is written. */
Next reqBBS_813FC30(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9;
    request_bbs_step(G(ReqBBSGui, R5), R4);
    R5 = kept_r5;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FC8C ── */
u32 bbs_request(ReqBBSGui *board_state);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 hide_chatbox_visible(void);
void load_request_entries(ReqBBSGui *menu);
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
void queue_bbs_tile_block_transfer(void);
void draw_bbs_tile_strips(ReqBBSGui *selector);
RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);

enum {
    FADE_PROGRESS_STEP = 8,
    FADE_PROGRESS_FULL = 0x40,
    FADE_LEVEL_FULL = 4,
    BBS_BLEND_CONTROL = 0xF7,
    BBS_WIN1_LAYERS = 0x1B,
    BBS_STATE_SHOW_REPLY = 0x44,    /* menu state while the reply text runs */
    BBS_STATE_AFTER_CHATBOX = 0x14, /* menu state once the chatbox is hidden */
    CHATBOX_CLOSE_FLAG = 0x8,       /* chatbox event flag that asks to hide it */
    MENU_ANIMATION_TIMER_START = 6
};

/* Redraw while the menu stays in its current mode: request panel, tile block and tile strips. */
static void reqBBS_refresh_idle(ReqBBSGui *menu) {
    ReqBBSGui *panel = reqBBS_drawRequestPanel(menu);
    queue_bbs_tile_block_transfer();
    draw_bbs_tile_strips(panel);
}

/* Redraw after the chatbox has been hidden: request panel and background. */
static void reqBBS_refresh_menu(ReqBBSGui *menu) {
    ReqBBSGui *panel = reqBBS_drawRequestPanel(menu);
    draw_request_bbs_background(panel, 0);
}

/* One frame of the Request BBS menu.
 * Advances the fade-in. If a reply is waiting, runs its text script. Otherwise,
 * when the chatbox asks to be closed, hides it and returns to the request list. */
static void reqBBS_step(ReqBBSGui *menu, u16 *text_archive) {
    S2009740 *fade = eToolkit.Unk2009740_Ptr;

    /* Advance the fade while it is not full and mirror it into the blend level. */
    u32 progress = fade->Unk_06;
    if (progress < FADE_PROGRESS_FULL) {
        progress += FADE_PROGRESS_STEP;
        fade->Unk_06 = progress;
        fade->BlendFadeLevel = progress >> 4;
        eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = BBS_WIN1_LAYERS;
    }

    /* A reply is waiting: run its script. */
    u32 reply_script = bbs_request(menu);
    if (reply_script != 0) {
        chatbox_runScript_impl(text_archive, reply_script);
        menu->SubsystemJumpTableOffset = BBS_STATE_SHOW_REPLY;
        reqBBS_refresh_idle(menu);
        return;
    }

    if (chatbox_mask_eFlags(CHATBOX_CLOSE_FLAG) == 0) {
        reqBBS_refresh_idle(menu);
        return;
    }

    hide_chatbox_visible();
    load_request_entries(menu);
    menu->SubsystemJumpTableOffset = BBS_STATE_AFTER_CHATBOX;
    eToolkit.Unk200f3a0_Ptr->Win1InsideLayers = BBS_WIN1_LAYERS;
    menu->AnimationTimer0 = MENU_ANIMATION_TIMER_START;

    /* Leave the fade fully applied. */
    fade = eToolkit.Unk2009740_Ptr;
    fade->BlendControlLow = BBS_BLEND_CONTROL;
    fade->BlendFadeLevel = FADE_LEVEL_FULL;
    fade->Unk_06 = FADE_PROGRESS_FULL;
    reqBBS_refresh_menu(menu);
}

Next reqBBS_813FC8C(void) {
    u32 menu = R5, held_r8 = R8, held_r9 = R9;
    reqBBS_step(G(ReqBBSGui, menu), G(u16, A_reqBBS_eTextScript));
    R5 = menu;
    R8 = held_r8;
    R9 = held_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FD14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_813FD14(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 hide_chatbox_visible(void);
void load_request_entries(ReqBBSGui *menu);
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4);

enum {
    REQUEST_COUNTER_FULL = 0x40,
    REQUEST_COUNTER_STEP = 8,
    REQUEST_SEND_CHATBOX_FLAG = 8,
    REQUEST_GUI_STEP_SETTING = 0x1B,
    REQUEST_SENT_MENU_STATE = 0x14, /* jump table offset of the next menu state */
    REQUEST_SENT_TIMER_FRAMES = 6,
    REQUEST_SENT_BOARD_VALUE = 0xF7,
    REQUEST_COUNTER_FULL_NIBBLE = 4 /* high nibble of the full counter */
};

/* reqBBS_813FD14: 0813FD14-0813FDA8 THUMB, bn6f reqBBS.s:3158
 *
 * entry   = request entry pointer
 *
 * While the request counter is below full, advance it one step and mirror
 * its high nibble. Then, if the chatbox flag is set, send the request
 * and reset the toolkit state. Otherwise just run the request pump. */
static void req_bbs_step(ReqBBSGui *entry) {
    S2009740 *state = eToolkit.Unk2009740_Ptr;
    u32 counter = state->Unk_06;
    S200F3A0 *gui;
    ReqBBSGui *panel;

    if (counter < REQUEST_COUNTER_FULL) {
        counter += REQUEST_COUNTER_STEP;
        state->Unk_06 = counter;
        state->BlendFadeLevel = counter >> 4;
        gui = eToolkit.Unk200f3a0_Ptr;
        gui->Win1InsideLayers = REQUEST_GUI_STEP_SETTING;
    }

    if (call_chatbox_mask_eFlags2009F38_reqBBS_813FD14(REQUEST_SEND_CHATBOX_FLAG)) {
        /* Flag clear: nothing to send, just run the request pump. */
        reqBBS_drawRequestPanel(entry);
        return;
    }

    /* Flag set: send the request. */
    hide_chatbox_visible();
    load_request_entries(entry);

    entry->SubsystemJumpTableOffset = REQUEST_SENT_MENU_STATE;
    gui = eToolkit.Unk200f3a0_Ptr;
    gui->Win1InsideLayers = REQUEST_GUI_STEP_SETTING;
    entry->AnimationTimer0 = REQUEST_SENT_TIMER_FRAMES;

    state = eToolkit.Unk2009740_Ptr;
    state->BlendControlLow = REQUEST_SENT_BOARD_VALUE;
    state->BlendFadeLevel = REQUEST_COUNTER_FULL_NIBBLE;
    state->Unk_06 = REQUEST_COUNTER_FULL;

    panel = reqBBS_drawRequestPanel(entry);
    /* The background draw only hands its second argument back, unused here. */
    draw_request_bbs_background(panel, 0);
}

/* reqBBS_813FD14: r5 r10 in; r10 r11 out (left by the callees). */
Next reqBBS_813FD14(void) {
    u32 kept_r8 = R8, kept_r9 = R9;
    u32 request_gui = R5;
    req_bbs_step(G(ReqBBSGui, request_gui));
    R5 = request_gui;
    R8 = kept_r8;
    R9 = kept_r9;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FDA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
struct ReqBBSResult reqBBS_8140600_typed(u32 request_number, ReqBBSGui *request_arg_a, u32 request_arg_b);

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_sub_8046664(void) {
    reset_entity_records();
}

/* reqBBS_813FDA8 — BBS request-handler init (0813FDA8).
 *
 * Runs the standard loading sequence for this scene:
 *   1. clear VRAM and the palette buffer at 0x3001960,
 *   2. decompress/copy the resource reference table at byte_813FDCC
 *      (tiles, palettes, text script, ...),
 *   3. run the board's request stub,
 *   4. clear the BG tile ID blocks and reset the scene's entity records.
 *
 * The board GUI pointer is handed back to the caller.
 */
ReqBBSGui *reqBBS_813FDA8_init(ReqBBSGui *gui) {
    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();

    /* the copy list's pass-through values are not used here */
    process_copy_list(byte_813FDCC);

    /* the stub does nothing and returns its arguments; only the GUI matters here */
    gui = reqBBS_8140600_typed(0, gui, 0).request_arg_a;
    call_ZeroFillGFX30025c0();
    call_sub_8046664();

    return gui;
}

/* reqBBS_813FDA8(r10, lr) -> r5 (r5 unchanged; r0-r3, lr and flags clobbered) */
Next reqBBS_813FDA8(void) {
    u32 saved_gui = R5;
    reqBBS_813FDA8_init(G(ReqBBSGui, R5));
    R5 = saved_gui;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FE54 ── */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
u32 update_request_slot(u32 callerValue, ReqBBSGui *request, u32 flagBase, u32 entryPtr);
EventFlagByte story_flag_test(u32 flag);

enum {
    REQUEST_SLOTS = 0x30,   /* size of the request entry list, and number of request event flags */
    REQUEST_NO_ENTRY = 0x2F /* filler ID for unused slots */
};

/* Request board descriptor, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0C];
    u32 FirstFlag; /* first of the board's request event flags */
    u8 pad_10[0x0C];
    u32 *NumEntries;
    u8 pad_20[4];
    u8 *EntryIds;
} RequestBoard;

/* Build the request board's entry list (in reverse of the source order), then
 * count how many of the board's event flags are set. */
void load_request_entries(ReqBBSGui *menu) {
    fill_bytes_down(reqBBS_eRequestEntriesIDs, REQUEST_SLOTS, REQUEST_NO_ENTRY);

    const RequestBoard *board = (const RequestBoard *)menu->TwoTextRelatedPointers;
    s32 remaining = *board->NumEntries;
    menu->NumRequests = remaining;

    const u8 *source_ids = board->EntryIds;
    u8 *slot = reqBBS_eRequestEntriesIDs;
    while (remaining > 0) {
        remaining--;
        u8 entry_id = source_ids[remaining];
        *slot = entry_id;
        if (menu->SubsystemJumpTableOffset == 0) {
            update_request_slot(remaining, menu, entry_id, (uintptr_t)slot);
        }
        slot++;
    }

    u32 first_flag = ((const RequestBoard *)menu->TwoTextRelatedPointers)->FirstFlag;
    u32 flagged = 0;
    if (menu->NumRequests != 0) {
        for (u32 i = 0; i < REQUEST_SLOTS; i++) {
            EventFlagByte flag = story_flag_test(first_flag + i);
            if ((flag.value & flag.mask) != 0) {
                flagged++;
            }
        }
    }
    menu->NumNewRequests = flagged;
}

/* reqBBS_813FE54(r5 = BBS menu state); r5 is left unchanged */
Next reqBBS_813FE54(void) {
    u32 saved_r7 = R7;
    load_request_entries(G(ReqBBSGui, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FEB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_813FEB0(u32 start_col, u32 start_row, u32 block_index,
                                                           u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_reqBBS_813FEB0(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

/* Layout of the request screen's background layers, in tiles. */
enum {
    PANEL_COLUMN = 5,
    PANEL_ROW = 3,
    PANEL_WIDTH = 23,
    PANEL_HEIGHT = 16,
    SCREEN_WIDTH_TILES = 30,
    SCREEN_HEIGHT_TILES = 20,
    SCREEN_TILE_BLOCK = 1,
    PANEL_TILE_BLOCK = 2,
    CLEARED_TILE_BLOCK = 3
};

/* Draw the BBS request screen's background layers:
 *  - a fixed 23x16 tile panel at (5, 3) in tile block 2,
 *  - the full 30x20 screen tilemap from the menu's graphics table in tile block 1,
 *  - then run call_sub_3005EBA over the 30x20 screen area of tile block 3 with value 0.
 * The caller's value and the menu are handed back unchanged. */
RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_value) {
    call_CopyBackgroundTiles_reqBBS_813FEB0(PANEL_COLUMN, PANEL_ROW, PANEL_TILE_BLOCK, A_tileIds_813EF4C, PANEL_WIDTH,
                                            PANEL_HEIGHT);

    Rec_draw_request_bbs_background_gfx_table *gfx_table =
        (Rec_draw_request_bbs_background_gfx_table *)menu->TwoTextRelatedPointers;
    u32 screen_tile_ids = gfx_table->unk_28;
    call_CopyBackgroundTiles_reqBBS_813FEB0(0, 0, SCREEN_TILE_BLOCK, screen_tile_ids, SCREEN_WIDTH_TILES,
                                            SCREEN_HEIGHT_TILES);

    call_call_sub_3005EBA_reqBBS_813FEB0(0, 0, CLEARED_TILE_BLOCK, 0, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES);

    RequestBbsDrawResult result = {caller_value, menu};
    return result;
}

/* reqBBS_813FEB0(r5 = menu state) -> r4, r5 unchanged */
Next reqBBS_813FEB0(void) {
    RequestBbsDrawResult result = draw_request_bbs_background(G(ReqBBSGui, R5), R4);
    R4 = result.kept_r4;
    R5 = (u32)(uintptr_t)result.menu;
    RETURN_TO_CALLER();
}

/* ── reqBBS_renderRequestNames ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_reqBBS_renderRequestNames(u32 text_base, u32 entry_index, u32 work_buffer,
                                                                        u32 vram_dest, u32 width, u32 lines,
                                                                        u32 glyph_tiles, u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

#define REQBBS_NAME_COUNT  8
#define REQBBS_NAME_STRIDE 0x800     /* bytes between name slots in both buffers */
#define REQBBS_NAME_VRAM   0x6004000 /* VRAM destination of the first name's tiles */
#define REQBBS_NAME_WIDTH  0x17      /* text width of one name */
#define REQBBS_NAME_LINES  1

/* Renders the 8 request names starting at entry_index into the decomp buffer and VRAM.
 * owner is the caller's object, which points at the request data. */
void render_request_names(u32 entry_index, Rec_render_request_names_owner *owner) {
    u8 *request_table = &reqBBS_eRequestEntriesIDs[entry_index];
    u32 request_data = *owner->unk_28;
    u32 dest_gfx = A_eDecompBuffer2013A00;
    u32 dest_vram = REQBBS_NAME_VRAM;
    u32 i;

    for (i = 0; i < REQBBS_NAME_COUNT; i++) {
        u32 request_id = request_table[i];
        call_renderTextGfx_8045F8C_reqBBS_renderRequestNames(request_data, request_id, dest_gfx, dest_vram,
                                                             REQBBS_NAME_WIDTH, REQBBS_NAME_LINES,
                                                             A_textFontGlyphTiles_86A5D60, 0);
        dest_gfx += REQBBS_NAME_STRIDE;
        dest_vram += REQBBS_NAME_STRIDE;
    }
}

/* reqBBS_renderRequestNames(r0 = entry index, r5 = owner) -> no outputs; r4-r7 preserved */
Next reqBBS_renderRequestNames(void) {
    /* register form: the renderTextGfx wrapper overwrites r4-r7 with its own arguments,
     * while the original's push/pop {r4-r7} restores the entry values, so restore them here */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_request_names(R0, G(Rec_render_request_names_owner, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_nullsub_813FF30 ── */
/* reqBBS_nullsub_813FF30: 0813FF30-0813FF32 THUMB. A bare push {r4-r7,lr} / pop {r4-r7,pc} pair.
 * The callee-saved registers are restored to their entry values and control returns
 * to the caller, so there is no game-state effect. The byte tables that follow
 * (byte_813FF48, byte_813FFC8) are data, not code, and are not part of this routine. */
static void return_to_caller_unchanged_sub_813FF30(void) {
    /* Nothing to do: the saved registers are restored unchanged on the way out. */
}

/* reqBBS_nullsub_813FF30(lr) -> returns to lr, r4-r7 preserved */
Next reqBBS_nullsub_813FF30(void) {
    return_to_caller_unchanged_sub_813FF30();
    RETURN_TO_CALLER();
}

/* ── reqBBS_anim_814004C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_anim_814004C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_anim_814004C(u32 start_col, u32 start_row, u32 block_index,
                                                                u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_reqBBS_anim_814004C(u32 x, u32 y, u32 background, u32 tile, u32 width,
                                                             u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

enum {
    REQUEST_ENTRIES_PER_PAGE = 8,
    ANIM_FRAME_MASK = 0x1F, /* the tile animation repeats every 32 frames */
    BBS_TILE_BLOCK = 2,     /* 32 by 32 background tile block of the BBS screen */
    ICON_SIZE_TILES = 2,    /* each icon is a square of this side */
    ENTRY_ICON_COLUMN = 2,
    ENTRY_ICON_FIRST_ROW = 3,
    ENTRY_ROW_SPACING = 2,
    EXTRA_ICON_COLUMN = 0x15,
    EXTRA_ICON_ROW = 0
};

/* For each of the 8 BBS request entries from the current page position, check
 * its event flag: if set, draw the entry's animated 2x2 icon; if clear, blank
 * it. Then draw one more copy of the icon in the top row. The BBS state object
 * is returned unchanged. */
Rec_draw_bbs_request_tiles_bbs_state *draw_bbs_request_tiles(Rec_draw_bbs_request_tiles_bbs_state *bbs_state) {
    u32 page_pos = bbs_state->unk_24;
    u32 anim_frame = *eToolkit.CurFramePtr & ANIM_FRAME_MASK;
    u32 tile_ids = pt_81400C8[anim_frame];

    for (u32 i = 0; i < REQUEST_ENTRIES_PER_PAGE; i++) {
        u32 flag_base = bbs_state->unk_28->unk_0C;
        u32 event_flag = reqBBS_eRequestEntriesIDs[page_pos + i] + flag_base;
        u32 row = ENTRY_ROW_SPACING * i + ENTRY_ICON_FIRST_ROW;

        if (!call_TestEventFlag_reqBBS_anim_814004C(event_flag)) {
            call_CopyBackgroundTiles_reqBBS_anim_814004C(ENTRY_ICON_COLUMN, row, BBS_TILE_BLOCK, tile_ids,
                                                         ICON_SIZE_TILES, ICON_SIZE_TILES);
        } else {
            call_call_sub_3005EBA_reqBBS_anim_814004C(ENTRY_ICON_COLUMN, row, BBS_TILE_BLOCK, 0, ICON_SIZE_TILES,
                                                      ICON_SIZE_TILES);
        }
    }

    call_CopyBackgroundTiles_reqBBS_anim_814004C(EXTRA_ICON_COLUMN, EXTRA_ICON_ROW, BBS_TILE_BLOCK, tile_ids,
                                                 ICON_SIZE_TILES, ICON_SIZE_TILES);

    return bbs_state;
}

Next reqBBS_anim_814004C(void) {
    u32 s0 = R0, s1 = R1, s2 = R2, s3 = R3, s4 = R4, s6 = R6, s7 = R7;
    R5 = (u32)(uintptr_t)draw_bbs_request_tiles(G(Rec_draw_bbs_request_tiles_bbs_state, R5));
    R0 = s0, R1 = s1, R2 = s2, R3 = s3, R4 = s4, R6 = s6, R7 = s7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_renderRequestStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_renderRequestStatus(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_renderRequestStatus(u32 start_col, u32 start_row, u32 block_index,
                                                                       u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    REQUEST_ROWS = 8,
    MARK_TILE_COLUMN = 2,
    MARK_FIRST_TILE_ROW = 3,
    MARK_TILE_ROW_SPACING = 2,
    MARK_TILE_BLOCK = 2,
    MARK_WIDTH_TILES = 2,
    MARK_HEIGHT_TILES = 2
};

/* The request board's pointer table, layout as this function uses it:
 * event-flag base numbers to which a request's ID is added. */
typedef struct {
    u8 pad_00[0x10];
    u32 SecondStatusFlagBase;
    u32 FirstStatusFlagBase;
} ReqBBSPointers;

/* True if the status flag of the request listed at `entry` is set, counting from `flag_base`. */
static bool request_status_flag_set(u32 flag_base, u32 entry) {
    u32 request_id = reqBBS_eRequestEntriesIDs[entry];

    return !call_TestEventFlag_reqBBS_renderRequestStatus(request_id + flag_base);
}

/* Draw the 2x2-tile status mark next to each of the eight visible requests.
 * The first status takes priority over the second; rows with neither are left alone.
 * Returns the GUI pointer unchanged. */
ReqBBSGui *render_request_status(ReqBBSGui *gui) {
    u32 page_pos = gui->PagePos;

    for (u32 row = 0; row < REQUEST_ROWS; row++) {
        u32 entry = page_pos + row;
        u32 tile_row = row * MARK_TILE_ROW_SPACING + MARK_FIRST_TILE_ROW;

        if (request_status_flag_set((gui->TwoTextRelatedPointers)->FirstStatusFlagBase, entry)) {
            call_CopyBackgroundTiles_reqBBS_renderRequestStatus(MARK_TILE_COLUMN, tile_row, MARK_TILE_BLOCK,
                                                                A_byte_8140238, MARK_WIDTH_TILES, MARK_HEIGHT_TILES);
        } else if (request_status_flag_set((gui->TwoTextRelatedPointers)->SecondStatusFlagBase, entry)) {
            call_CopyBackgroundTiles_reqBBS_renderRequestStatus(MARK_TILE_COLUMN, tile_row, MARK_TILE_BLOCK,
                                                                A_byte_8140244, MARK_WIDTH_TILES, MARK_HEIGHT_TILES);
        }
    }
    return gui;
}

/* reqBBS_renderRequestStatus(r5 = request board GUI) -> r5 unchanged */
Next reqBBS_renderRequestStatus(void) {
    u32 savedR4 = R4; /* r4 carries a tile-copy size argument, but the caller's value is kept */
    R5 = (u32)(uintptr_t)render_request_status(G(ReqBBSGui, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── reqBBS_renderRankStars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_renderRankStars(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_renderRankStars(u32 start_col, u32 start_row, u32 block_index,
                                                                   u16 *tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

/* reqBBS_renderRankStars: render rank-star overlays on the request BBS page.
 * For each of the 8 request slots on the current page, if the slot's event flag
 * is set, prepare a 32×32 tile block and fill it with one star tile column per
 * earned rank star. The star count comes from byte_813F380 indexed by the
 * request-entry id; the tile id block is the constant dword_81402C8.
 * Input: gui (r5) – pointer to reqBBS GUI state. */
void render_rank_stars(ReqBBSGui *gui) {
    /* register form: wrappers pass arguments through R4-R7, which callees may
     * clobber; the contract lists all four as preserved, so save and restore. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    u32 page_pos = LD16((u32)(uintptr_t)gui + oReqBBSGui_PagePos);

    for (u32 slot = 0; slot < 8; slot++) {
        Rec_render_rank_stars_text_ptrs *text_ptrs =
            G(Rec_render_rank_stars_text_ptrs, LD32((u32)(uintptr_t)gui + 0x28)); /* reqBBS_textualPointers */
        u32 event_base = LD32((u32)(uintptr_t)text_ptrs + 8);
        u32 entry_id = LD8(A_reqBBS_eRequestEntriesIDs + page_pos + slot);
        u32 flag = entry_id + event_base;

        if (!call_TestEventFlag_reqBBS_renderRankStars(flag)) {
            /* Prepare tile block 2 at column 0x16, row (2*slot + 3). */
            call_call_sub_3005EBA(0x16, 2 * slot + 3, 2, 0, 5, 2);

            /* stars = rank byte for this request + 1 (always >= 1). */
            u32 stars = (u32)LD8(A_byte_813F380 + entry_id) + 1;
            for (u32 j = 0; j < stars; j++) {
                call_CopyBackgroundTiles_reqBBS_renderRankStars(0x1a - j, 2 * slot + 3, 2, G(u16, A_dword_81402C8), 1,
                                                                2);
            }
        }

        /* Restore preserved registers after any wrapper clobbering. */
        R4 = saved_r4;
        R5 = saved_r5;
        R6 = saved_r6;
        R7 = saved_r7;
    }
}

/* reqBBS_renderRankStars(r5 = gui) -> r5 (unchanged) */
Next reqBBS_renderRankStars(void) {
    render_rank_stars(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81402CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reqBBS_selected_entry_id(ReqBBSGui *board_state);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_81402CC(u32 start_col, u32 start_row, u32 block_index,
                                                           u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    STRIP_FIRST_COLUMN = 0x1A, /* rightmost strip; the following ones go leftward */
    STRIP_TILE_ROW = 6,
    STRIP_BLOCK_INDEX = 1, /* 32x32 background tile block drawn into */
    STRIP_WIDTH_reqBBS_81402CC = 1,
    STRIP_HEIGHT_reqBBS_81402CC = 2
};

/* reqBBS_81402CC (081402CC): draws a run of 1x2 background tile strips on the
 * BBS board. The number of strips comes from a lookup table indexed by the
 * e-Request ID of the selected entry (stored as count - 1). */
void draw_bbs_tile_strips(ReqBBSGui *selector) {
    u32 request_id = reqBBS_selected_entry_id(selector);

    /* The table stores count - 1, so the count is 1..256. */
    u32 strip_count = byte_813F380[request_id] + 1;

    for (u32 strip = 0; strip < strip_count; strip++) {
        call_CopyBackgroundTiles_reqBBS_81402CC(STRIP_FIRST_COLUMN - strip, STRIP_TILE_ROW, STRIP_BLOCK_INDEX,
                                                A_dword_8140308, STRIP_WIDTH_reqBBS_81402CC,
                                                STRIP_HEIGHT_reqBBS_81402CC);
    }
}

/* reqBBS_81402CC(r5 = selector) -> no results.
 * register form: the original restores r4-r5 from the stack before returning,
 * so the adapter saves them on entry and writes them back after the call. */
Next reqBBS_81402CC(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_bbs_tile_strips(G(ReqBBSGui, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_814030C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_814030C(u32 start_col, u32 start_row, u32 block_index,
                                                           u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Placement of the tile strips on the BBS screen. */
enum { STRIP_RIGHTMOST_COLUMN = 0x1A, STRIP_TOP_ROW = 6, STRIP_TILE_BLOCK = 1, STRIP_WIDTH = 1, STRIP_HEIGHT = 2 };

/* Draws the reqBBS tile strips, one column each, from right to left. The strip
 * count is the table entry selected by the BBS GUI state plus one, so at least
 * one strip is always drawn. */
void draw_reqbbs_tile_rows(void) {
    u32 gui_index = eReqBBSGui.SelectedRequestId;
    u32 strip_count = byte_813F380[gui_index] + 1;

    for (u32 strip = 0; strip < strip_count; strip++) {
        call_CopyBackgroundTiles_reqBBS_814030C(STRIP_RIGHTMOST_COLUMN - strip, STRIP_TOP_ROW, STRIP_TILE_BLOCK,
                                                A_dword_8140354, STRIP_WIDTH, STRIP_HEIGHT);
    }
}

/* reqBBS_814030C: no inputs, no outputs, no flags. r4 and r5 are preserved,
 * as the original's push/pop does. */
Next reqBBS_814030C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;

    draw_reqbbs_tile_rows();

    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140358 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reqBBS_run(u8 *menuState);
/* generated wrapper: reqBBS_81403A8 calls its typed function reqBBS_run directly (C values, no guest registers) */
static inline void call_reqBBS_81403A8(ReqBBSGui *menuState) {
    reqBBS_run((u8 *)(uintptr_t)menuState);
}

void reqBBS_setup_chatbox(ReqBBSGui *state, u32 r2);
/* generated wrapper: reqBBS_8140414 calls its typed function reqBBS_setup_chatbox directly (C values, no guest registers) */
static inline void call_reqBBS_8140414(u32 r2, ReqBBSGui *state) {
    reqBBS_setup_chatbox(state, r2);
}

typedef struct {
    u32 r8, r9, r10, r11;
} call_reqBBS_81403C0_result;
/* register form: generated wrapper: reqBBS_81403C0 has no typed C interface yet */
static inline call_reqBBS_81403C0_result call_reqBBS_81403C0(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(reqBBS_81403C0);
    return (call_reqBBS_81403C0_result){R8, R9, R10, R11};
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
/* generated wrapper: menu_adjustCursorOrValue_811F7F8 calls its typed function adjust_menu_cursor directly (C values, no guest registers) */
static inline void call_sub_811F7F8(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base) {
    adjust_menu_cursor(keys, options, mode, menuOffset, base);
}

/* Dispatch a BBS joypad request through the toolkit's joypad input.
 *
 * Reads the pressed button bits from the joypad pointed to by the toolkit
 * (R10) and forwards the request to one of four sub-handlers depending on
 * which button (or button combination) is pressed.  On the menu path it also
 * checks the held-button mask against 0x3C0 and, if any bit is set, calls
 * menu_adjustCursorOrValue_811F7F8 and stores the joypad pointer into the state block.
 *
 * R0  – ignored (set to r8 in the original, never read back)
 * R2  – parameter forwarded to every sub-handler
 * R5  – BBS state block (16-bit gate at +0x1E, byte at +0x0B written on menu path)
 * R10 – toolkit pointer (used to reach the joypad input structure)
 *
 * Preserved (original uses push {r4-r7,lr} / pop {r4-r7,pc}): R4, R5, R6, R7.
 * Output registers R10, R11 are left behind by the sub-handler wrappers. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void reqBBS_8140358_impl_inner(u32 input_r2, ReqBBSGui *input_r5) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;

    /* R button: open / refresh the BBS screen. */
    if (pressed & 2) {
        call_reqBBS_81403A8(input_r5);
        return;
    }

    /* If the per-slot action counter is zero there is nothing to dispatch. */
    if (input_r5->NumRequests == 0) {
        return;
    }

    /* A button: request the action handler. */
    if (pressed & 4) {
        call_reqBBS_8140414(input_r2, input_r5);
        return;
    }

    /* B button: request the cancel / back handler. */
    if (pressed & 1) {
        call_reqBBS_81403C0(input_r2, (u32)(uintptr_t)input_r5);
        return;
    }

    /* Start + Select + … mask 0x3C0 opens the menu through menu_adjustCursorOrValue_811F7F8. */
    u32 held = joypad->LowSensitivityHeld;
    if (held & 0x3C0) {
        call_sub_811F7F8(held, 8, 0, 0, (u8 *)input_r5);
        /* The original uses r7 (the joypad pointer) for the byte value. */
        input_r5->UnkState_0B = (u32)(uintptr_t)joypad;
    }
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void reqBBS_8140358_impl(u32 input_r2, ReqBBSGui *input_r5) {
    u32 kept_r5 = R5;
    reqBBS_8140358_impl_inner(input_r2, input_r5);
    R5 = kept_r5;
}

/* register form: original push {r4-r7,lr}/pop {r4-r7,pc} protects R4-R7
 * across callee wrappers that may clobber them (reqBBS_8140414, reqBBS_81403C0
 * do not SYNC_SNAP R4/R7); reproduce the protection without stack writes. */
Next reqBBS_8140358(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R8 =
        R0; /* mov r8, r0 at entry; r8 is not restored, and the callees (reqBBS_81403C0 ... renderTextGfx) save/restore it */
    reqBBS_8140358_impl(R2, G(ReqBBSGui, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81403A8 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

typedef struct {
    u32 fadeParamsAddr;
} call_SetScreenFade_result_reqBBS_81403A8;
/* Calls set_screen_fade and hands back the address of the fade parameters it used.
 * The fade id used here always starts a fade, so the carried-over arguments
 * (the last three) have no effect on that address. */
static inline call_SetScreenFade_result_reqBBS_81403A8 call_SetScreenFade_reqBBS_81403A8(u32 fadeIndex, u32 timer) {
    return (call_SetScreenFade_result_reqBBS_81403A8){set_screen_fade(fadeIndex, timer, 0).fade_params};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_reqBBS_81403A8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Request handler for the BBS menu: start a screen fade, mark the caller's
 * menu-state byte as "leaving", and play the "unselect" sound.
 *
 * The sound call receives as its second argument the fade parameter address
 * that the screen fade setup left behind. */
void reqBBS_run(u8 *menuState) {
    enum { BBS_EXIT_FADE_ID = 0xC, BBS_EXIT_FADE_SPEED = 0x10, MENU_STATE_LEAVING = 8 };

    call_SetScreenFade_result_reqBBS_81403A8 fade =
        call_SetScreenFade_reqBBS_81403A8(BBS_EXIT_FADE_ID, BBS_EXIT_FADE_SPEED);

    *menuState = MENU_STATE_LEAVING;

    call_PlaySoundEffect_reqBBS_81403A8(SOUND_UNSELECT_68, fade.fadeParamsAddr);
}

/* reqBBS_81403A8(r5 = menu state byte pointer) */
Next reqBBS_81403A8(void) {
    reqBBS_run(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81403C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_reqBBS_81403C0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_reqBBS_81403C0(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

void render_selected_entry_header(ReqBBSGui *gui);

enum {
    SUBSYSTEM_OPENING = 0x18, /* BBS jump table offset: entry opening */
    WINDOW1_INSIDE_LAYERS_reqBBS_81403C0 = 0x1B,
    WINDOW_OUTSIDE_LAYERS_reqBBS_81403C0 = 0x36,
    WINDOW_UNK_02_VALUE = 0xFF,
    WINDOW1_START_Y_reqBBS_81403C0 = 0x50, /* top == bottom: the window starts closed */
    OPEN_ANIMATION_FRAMES_reqBBS_81403C0 = 6,
    CLEAR_BACKGROUND_reqBBS_81403C0 = 3,
    CLEAR_WIDTH_TILES = 0x1E,
    CLEAR_HEIGHT_TILES = 0x14,
    MESSAGE_BOX_RESET_VALUE = 0xF7
};

/* layout as this function uses it: the toolkit's pointer to the message box */
typedef struct {
    u8 pad_00[0x20];
    Rec_reqBBS_open_selection_box *MessageBox;
} ReqBBSToolkitView;

/* BBS entry-open handler: stamp the state byte, configure the window-animation
 * slot, play SELECT, clear the background area, redraw the header text, then
 * reset the message box. */
void reqBBS_open_selection(ReqBBSGui *gui, u32 sound_param) {
    gui->SubsystemJumpTableOffset = SUBSYSTEM_OPENING;

    /* Window animation settings */
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Win1InsideLayers = WINDOW1_INSIDE_LAYERS_reqBBS_81403C0;
    window->OutsideWindowLayers = WINDOW_OUTSIDE_LAYERS_reqBBS_81403C0;
    window->Unk_03 = 0;
    window->Unk_02 = WINDOW_UNK_02_VALUE;
    window->Win1Top = WINDOW1_START_Y_reqBBS_81403C0;
    window->Win1Bottom = WINDOW1_START_Y_reqBBS_81403C0;

    call_PlaySoundEffect_reqBBS_81403C0(SOUND_SELECT_67, sound_param);

    gui->AnimationTimer0 = OPEN_ANIMATION_FRAMES_reqBBS_81403C0;

    /* Fill the whole screen area of the background with tile 0 */
    call_call_sub_3005EBA_reqBBS_81403C0(0, 0, CLEAR_BACKGROUND_reqBBS_81403C0, 0, CLEAR_WIDTH_TILES,
                                         CLEAR_HEIGHT_TILES);

    render_selected_entry_header(gui);

    Rec_reqBBS_open_selection_box *box = ((ReqBBSToolkitView *)&eToolkit)->MessageBox;
    box->unk_00 = MESSAGE_BOX_RESET_VALUE;
    box->unk_04 = 0;
    box->unk_06 = 0;
}

Next reqBBS_81403C0(void) {
    u32 gui_address = R5;
    u32 preserved_r6 = R6;
    reqBBS_open_selection(G(ReqBBSGui, R5), R2);
    R5 = gui_address;
    R6 = preserved_r6;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140414 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
void redraw_chatbox_header(void);

enum {
    CHATBOX_SCREEN_JUMP_OFFSET = 0x2C, /* BBS subsystem jump table offset set by this screen change */

    WINDOW1_INSIDE_LAYERS = 0x1B,
    WINDOW_OUTSIDE_LAYERS = 0x36,
    WINDOW_UNK_02_INIT = 0xFF,
    WINDOW1_START_Y = 0x50, /* top and bottom start on the same line */

    OPEN_ANIMATION_FRAMES = 6,

    CLEAR_RECT_X_reqBBS_8140414 = 0,
    CLEAR_RECT_Y_reqBBS_8140414 = 0,
    CLEAR_RECT_BACKGROUND_reqBBS_8140414 = 3,
    CLEAR_RECT_TILE_reqBBS_8140414 = 0,
    CLEAR_RECT_WIDTH_reqBBS_8140414 = 0x1E,
    CLEAR_RECT_HEIGHT_reqBBS_8140414 = 0x14,

    SCREEN_BLEND_CONTROL = 0xF7
};

/* Set up the BBS screen state: set the window parameters, play the select sound,
 * clear the background, redraw the chatbox header and store the chatbox's two
 * text values taken from the request state. */
void reqBBS_setup_chatbox(ReqBBSGui *state, u32 sound_param) {
    S200F3A0 *window;
    u32 value;
    u32 rank;
    S2009740 *blend;

    state->SubsystemJumpTableOffset = CHATBOX_SCREEN_JUMP_OFFSET;

    /* Set up the window */
    window = eToolkit.Unk200f3a0_Ptr;
    window->Win1InsideLayers = WINDOW1_INSIDE_LAYERS;
    window->OutsideWindowLayers = WINDOW_OUTSIDE_LAYERS;
    window->Unk_03 = 0;
    window->Unk_02 = WINDOW_UNK_02_INIT;
    window->Win1Top = WINDOW1_START_Y;
    window->Win1Bottom = WINDOW1_START_Y;

    play_sound_effect(SOUND_SELECT_67, sound_param);

    state->AnimationTimer0 = OPEN_ANIMATION_FRAMES;

    fill_background_rect(CLEAR_RECT_X_reqBBS_8140414, CLEAR_RECT_Y_reqBBS_8140414, CLEAR_RECT_BACKGROUND_reqBBS_8140414,
                         CLEAR_RECT_TILE_reqBBS_8140414, CLEAR_RECT_WIDTH_reqBBS_8140414,
                         CLEAR_RECT_HEIGHT_reqBBS_8140414);

    redraw_chatbox_header();

    /* Copy the point count and the value for the request rank into the chatbox */
    value = state->NumPoints;
    eChatbox.TextParam1 = value;

    rank = state->RequestRank;
    value = byte_8140494[rank];
    eChatbox.TextParam3 = value;

    /* Reset the screen blend settings */
    blend = eToolkit.Unk2009740_Ptr;
    blend->BlendControlLow = SCREEN_BLEND_CONTROL;
    blend->BlendFadeLevel = 0;
    blend->Unk_06 = 0;
}

/* reqBBS_8140414(r2 = sound parameter, r5 = state pointer) */
Next reqBBS_8140414(void) {
    u32 state = R5;
    u32 caller_r6 = R6;
    reqBBS_setup_chatbox(G(ReqBBSGui, state), R2);
    R5 = state;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── reqBBS_drawChatbox_dup1 ── */
/* Chat box placement on the background layer: tile block 1, starting at column 2, row 5,
 * spanning 26 by 10 tiles. */
enum {
    CHATBOX_TILE_BLOCK_reqBBS_drawChatbox_dup1 = 1,
    CHATBOX_COLUMN = 2,
    CHATBOX_ROW = 5,
    CHATBOX_WIDTH_TILES_reqBBS_drawChatbox_dup1 = 0x1A,
    CHATBOX_HEIGHT_TILES_reqBBS_drawChatbox_dup1 = 0xA,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_drawChatbox_dup1(u32 start_col, u32 start_row, u32 block_index,
                                                                    u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Copies the 2018A04 chat box tile IDs into tile block 1 at (column 2, row 5), size 26 x 10. */
void draw_chatbox_tiles(void) {
    call_CopyBackgroundTiles_reqBBS_drawChatbox_dup1(
        CHATBOX_COLUMN, CHATBOX_ROW, CHATBOX_TILE_BLOCK_reqBBS_drawChatbox_dup1, A_eTileIds2018A04,
        CHATBOX_WIDTH_TILES_reqBBS_drawChatbox_dup1, CHATBOX_HEIGHT_TILES_reqBBS_drawChatbox_dup1);
}

/* reqBBS_drawChatbox_dup1 (0x081404A0). The original pops r4-r7 back to their entry values,
 * so the adapter restores r4 and r5, which the call overwrote. */
Next reqBBS_drawChatbox_dup1(void) {
    u32 saved_r4 = R4;
    ReqBBSGui *saved_r5 = G(ReqBBSGui, R5);
    draw_chatbox_tiles();
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)saved_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_drawSelectChatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_reqBBS_drawSelectChatbox(u32 start_col, u32 start_row, u32 block_index,
                                                                     u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* reqBBS_drawSelectChatbox: copies the select-chatbox tile ids (unk_201BA04)
 * into tile block 1 at (5, 5), 0x14 wide by 0xA high. The copy clobbers
 * r4 and r5 through the call's argument registers, so the adapter restores
 * r4 and r5 to their entry values. The result is the original r5 value. */
u32 draw_select_chatbox(u32 preserved_r5) {
    const u32 tile_row = 5;
    const u32 tile_col = 5;
    const u32 tile_block_32x32 = 1;
    const u32 width = 0x14;
    const u32 height = 0xA;

    call_CopyBackgroundTiles_reqBBS_drawSelectChatbox(tile_row, tile_col, tile_block_32x32, A_unk_201BA04, width,
                                                      height);
    return preserved_r5;
}

Next reqBBS_drawSelectChatbox(void) {
    u32 entry_r4 = R4;            /* the original pops r4 back from the stack */
    R5 = draw_select_chatbox(R5); /* r5 is also restored to its entry value */
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── reqbbs_callSub3005EBAWithFixedArgs_81404D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_sub_81404D0(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

/* The rectangle of background tiles that gets blanked (position and size in tiles). */
enum {
    CLEAR_RECT_X = 3,
    CLEAR_RECT_Y = 5,
    CLEAR_RECT_BACKGROUND = 1,
    CLEAR_RECT_TILE = 0,
    CLEAR_RECT_WIDTH = 24,
    CLEAR_RECT_HEIGHT = 10
};

/* Fill the fixed rectangle of the background with tile 0. */
static void clear_fixed_background_rect(void) {
    call_call_sub_3005EBA_sub_81404D0(CLEAR_RECT_X, CLEAR_RECT_Y, CLEAR_RECT_BACKGROUND, CLEAR_RECT_TILE,
                                      CLEAR_RECT_WIDTH, CLEAR_RECT_HEIGHT);
}

/* reqbbs_callSub3005EBAWithFixedArgs_81404D0: no inputs or outputs. */
Next reqbbs_callSub3005EBAWithFixedArgs_81404D0(void) {
    clear_fixed_background_rect();
    RETURN_TO_CALLER();
}

/* ── reqBBS_renderSelectedEntry_HeaderText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_reqBBS_renderSelectedEntry_HeaderText(u32 text_base, u32 entry_index,
                                                                                    u32 work_buffer, u32 vram_dest,
                                                                                    u32 width, u32 lines,
                                                                                    u32 glyph_tiles,
                                                                                    u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    HEADER_TEXT_VRAM_DEST = 0x6008400,                              /* VRAM address the title tiles are drawn to */
    HEADER_TEXT_WIDTH_reqBBS_renderSelectedEntry_HeaderText = 0x17, /* width of the title area */
    HEADER_TEXT_LINES_reqBBS_renderSelectedEntry_HeaderText = 1
};

/* Draws the header text for the currently selected request entry.
 * The entry ID is indexed by page position plus cursor position. */
void render_selected_entry_header(ReqBBSGui *gui) {
    u16 page_pos = gui->PagePos;
    u16 cursor_pos = gui->CursorPos;
    u32 entry_index = page_pos + cursor_pos;
    u8 entry_id = reqBBS_eRequestEntriesIDs[entry_index];

    /* The first pointer of the GUI text table is the title text source. */
    u32 text_ptr = *(u32 *)gui->TwoTextRelatedPointers;

    /* Render into the text graphics buffer with the font tiles. */
    call_renderTextGfx_8045F8C_reqBBS_renderSelectedEntry_HeaderText(
        text_ptr, entry_id, A_byte_201B200, HEADER_TEXT_VRAM_DEST,
        HEADER_TEXT_WIDTH_reqBBS_renderSelectedEntry_HeaderText,
        HEADER_TEXT_LINES_reqBBS_renderSelectedEntry_HeaderText, A_textFontGlyphTiles_86A5D60, 0);
}

/* Adapter: r5 = GUI struct pointer. The callee's argument setup overwrites r4-r7,
 * so their entry values are saved and restored, as the original's pop does.
 * r5 is an output and receives its entry value back. r10 and r11 are left as the callee returns them. */
Next reqBBS_renderSelectedEntry_HeaderText(void) {
    /* register form: the wrapper's argument setup overwrites the preserved r4-r7; restore their entry values as the original's pop does */
    u32 preserved[4] = {R4, R5, R6, R7};
    render_selected_entry_header(G(ReqBBSGui, R5));
    R4 = preserved[0];
    R5 = preserved[1];
    R6 = preserved[2];
    R7 = preserved[3];
    RETURN_TO_CALLER();
}

/* ── reqBBS_setChatboxHeaderBasedOn_0F ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_reqBBS_setChatboxHeaderBasedOn_0F(u32 text_base, u32 entry_index,
                                                                                u32 work_buffer, u32 vram_dest,
                                                                                u32 width, u32 lines, u32 glyph_tiles,
                                                                                u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    CHATBOX_HEADER_VRAM = 0x6008400, /* VRAM destination of the header's glyph tiles */
    CHATBOX_HEADER_WIDTH = 0x17,
    CHATBOX_HEADER_LINES = 1
};

/* Renders the chatbox header text for the reqBBS GUI: the text entry of the
 * selected request, from the text base in the first word of the GUI's text
 * pointer pair. */
void render_chatbox_header(ReqBBSGui *gui) {
    u32 text_base = *(const u32 *)gui->TwoTextRelatedPointers;
    u32 request_id = eReqBBSGui.SelectedRequestId;

    call_renderTextGfx_8045F8C_reqBBS_setChatboxHeaderBasedOn_0F(text_base, request_id, A_byte_201B200,
                                                                 CHATBOX_HEADER_VRAM, CHATBOX_HEADER_WIDTH,
                                                                 CHATBOX_HEADER_LINES, A_textFontGlyphTiles_86A5D60, 0);
}

/* reqBBS_setChatboxHeaderBasedOn_0F: r5 holds the reqBBS GUI pointer on entry.
 * The renderer's wrapper overwrites r4-r7 as argument registers, so save them
 * on entry and restore them before returning, as the original's pop does. */
Next reqBBS_setChatboxHeaderBasedOn_0F(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_chatbox_header(G(ReqBBSGui, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_changeChatboxHeader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct ReqBBSRankResult reqBBS_read_rank(void);
/* generated wrapper: reqBBS_getRequestBBSRank calls its typed function reqBBS_read_rank directly (C values, no guest registers) */
static inline u32 call_reqBBS_getRequestBBSRank_reqBBS_changeChatboxHeader(void) {
    return reqBBS_read_rank().rank;
}

#define CHATBOX_HEADER_BASE_ID   8
#define CHATBOX_HEADER_COLUMNS   12
#define CHATBOX_HEADER_VRAM_DEST 0x6008400

/* The caller's four register values, saved on entry and restored on return. */
typedef struct {
    u32 caller_a, caller_b, caller_c, caller_d;
} ChatboxHeaderSaved;

/* Reload the BBS chatbox header graphics and text for the current request-BBS rank. */
void redraw_chatbox_header(void) {
    u32 rank = call_reqBBS_getRequestBBSRank_reqBBS_changeChatboxHeader();
    u32 header_id = CHATBOX_HEADER_BASE_ID + rank;

    TextDrawing text = {
        .archive = (const u16 *)(uintptr_t)A_reqBBS_eTextScript,
        .entry = header_id,
        .bitmap = (u8 *)(uintptr_t)A_byte_201B200,
        .vram_dest = CHATBOX_HEADER_VRAM_DEST,
        .columns = CHATBOX_HEADER_COLUMNS,
        .rows = 1,
        .glyphs = chatboxFontGlyphTiles_86ACD60,
        .tiles = (Rec_copy_tile_dest *)(uintptr_t)A_unk_201C200,
    };
    draw_archive_text(&text);
}

/* reqBBS_changeChatboxHeader(): the callee's results are left in the output
 * registers; the caller's four saved values are restored afterwards. */
Next reqBBS_changeChatboxHeader(void) {
    ChatboxHeaderSaved saved = {R4, R5, R6, R7};
    redraw_chatbox_header();
    R4 = saved.caller_a;
    R5 = saved.caller_b;
    R6 = saved.caller_c;
    R7 = saved.caller_d;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140588 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_reqBBS_8140588(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Byte offset of the BBS tile block inside the toolkit's iBGTileIdBlocks table. */
enum { BBS_TILE_BLOCK_TABLE_OFFSET = 0x180 };
/* Length in bytes of one BBS tile block transfer. */
enum { BBS_TILE_BLOCK_BYTES = 0x80 };

/* Queue an 8-word-aligned GFX transfer of the BBS tile block from the
 * toolkit's iBGTileIdBlocks table into VRAM. Source is the byte_813F22C table. */
void queue_bbs_tile_block_transfer(void) {
    u32 dest = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr + BBS_TILE_BLOCK_TABLE_OFFSET;
    call_QueueEightWordAlignedGFXTransfer_reqBBS_8140588(A_byte_813F22C, dest, BBS_TILE_BLOCK_BYTES);
}

/* reqBBS_8140588: queues the BBS tile block transfer for the global toolkit. */
Next reqBBS_8140588(void) {
    queue_bbs_tile_block_transfer();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81405A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_reqBBS_81405A4(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Size of one BBS tile block transfer, in bytes. */
#define BBS_TILE_TRANSFER_SIZE 0x80
/* Where the BBS tiles start inside the BG tile ID block: 0x180 bytes in. */
#define BBS_TILE_BLOCK_OFFSET_reqBBS_81405A4 (6u << 6)

/* Queue the 0x80-byte BBS tile transfer into the toolkit's BG tile ID block,
 * starting 0x180 bytes into that block. */
void request_bbs_tile_transfer(void) {
    u32 bbs_tile_rom = A_byte_813F2AC;
    u32 bbs_tile_dest = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr + BBS_TILE_BLOCK_OFFSET_reqBBS_81405A4;
    call_QueueEightWordAlignedGFXTransfer_reqBBS_81405A4(bbs_tile_rom, bbs_tile_dest, BBS_TILE_TRANSFER_SIZE);
}

Next reqBBS_81405A4(void) {
    request_bbs_tile_transfer();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81405C0 ── */
/* renderTextGfx: hands one entry of a text script to the text renderer. */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    BBS_TEXT_ENTRY = 0x12,     /* entry of the BBS text script that is drawn */
    BBS_TEXT_VRAM = 0x6003C00, /* VRAM address the text is drawn to */
    BBS_TEXT_WIDTH = 8,
    BBS_TEXT_LINES = 1,
    BBS_TEXT_PALETTE_OFFSET = 0
};

/* Draw the Request BBS text from its script archive. */
void draw_request_bbs_text(u16 *text_script) {
    render_text_entry(text_script, BBS_TEXT_ENTRY, A_byte_201CA00, BBS_TEXT_VRAM, BBS_TEXT_WIDTH, BBS_TEXT_LINES,
                      A_dword_86B7AE0, BBS_TEXT_PALETTE_OFFSET);
}

Next reqBBS_81405C0(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    draw_request_bbs_text(G(u16, A_reqBBS_eTextScript));
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81405E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Layout of the BBS (bulletin board) background block: an 8x2 run of tiles
 * drawn into tile block 32x32 #2, starting at column 10, row 0. */
enum {
    BBS_TILE_BLOCK_32X32 = 2,
    BBS_DEST_COLUMN = 10,
    BBS_WIDTH_TILES = 8,
    BBS_HEIGHT_TILES = 2,
};

/* Copy the BBS tile ids from the table at byte_813F32C into the background
 * tile block. CopyBackgroundTiles changes the caller-visible registers it
 * passes through, so the adapter saves and restores them around this call. */
void draw_bbs_background(void) {
    call_CopyBackgroundTiles(BBS_DEST_COLUMN, 0,                   /* destination row */
                             BBS_TILE_BLOCK_32X32, A_byte_813F32C, /* tileIds */
                             BBS_WIDTH_TILES, BBS_HEIGHT_TILES);
}

/* reqBBS_81405E8(lr = return address, r10 = context) -> r5 unchanged */
Next reqBBS_81405E8(void) {
    /* The original pushes and pops r4-r5, so the caller gets them back unchanged. */
    u32 caller_value_a = R4;
    ReqBBSGui *caller_value_b = G(ReqBBSGui, R5);
    draw_bbs_background();
    R4 = caller_value_a;
    R5 = (u32)(uintptr_t)caller_value_b;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140600 ── */
/* reqBBS_8140600 is one of the bulletin-board "request" handlers in reqBBS.s.
 * Its entire body saves and restores the saved-register set and returns to the
 * caller, so it accepts a request number and does nothing with it. Every
 * incoming value is passed back unchanged, and the return address is preserved
 * implicitly. */

struct ReqBBSResult reqBBS_8140600_typed(u32 request_number, ReqBBSGui *request_arg_a, u32 request_arg_b) {
    /* No request processing happens; every input is returned untouched. */
    struct ReqBBSResult result;
    result.request_number = request_number;
    result.request_arg_a = request_arg_a;
    result.request_arg_b = request_arg_b;
    return result;
}

/* reqBBS_8140600(): the request number and two request arguments are returned
 * unchanged, and control returns to the caller. */
Next reqBBS_8140600(void) {
    struct ReqBBSResult result = reqBBS_8140600_typed(R4, G(ReqBBSGui, R5), R6);
    R4 = result.request_number;
    R5 = (u32)(uintptr_t)result.request_arg_a;
    R6 = result.request_arg_b;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140604 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_8140604(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    LAST_CURSOR_POS = 7, /* furthest the cursor moves down before the list pages instead */
};

/* Once a request's event flag is set, move the request list onto its entry:
 * the cursor gets the entry index capped at LAST_CURSOR_POS, and both page
 * positions get the overflow past it (or 0).
 * Does nothing if there are no requests or the flag is clear.
 * The caller's value is passed in and returned unchanged on every path. */
u32 update_request_slot(u32 callerValue, ReqBBSGui *request, u32 flagBase, u32 entryPtr) {
    if (request->NumRequests == 0) {
        return callerValue;
    }

    u32 slot = entryPtr - A_reqBBS_eRequestEntriesIDs;

    Rec_update_request_slot_owner *owner = (Rec_update_request_slot_owner *)request->TwoTextRelatedPointers;
    u32 flagId = flagBase + owner->unk_0C;
    if (call_TestEventFlag_reqBBS_8140604(flagId)) { /* true: the flag is clear */
        return callerValue;
    }

    if ((s32)slot >= LAST_CURSOR_POS) {
        request->CursorPos = LAST_CURSOR_POS;
        request->PagePos = slot - LAST_CURSOR_POS;
        request->PrevPagePos = slot - LAST_CURSOR_POS;
    } else {
        request->CursorPos = slot;
        request->PagePos = 0;
        request->PrevPagePos = 0;
    }
    return callerValue;
}

/* reqBBS_8140604(r0 preserved, r3 = flag base, r5 = request, r7 = entry pointer) */
Next reqBBS_8140604(void) {
    R0 = update_request_slot(R0, G(ReqBBSGui, R5), R3, R7);
    RETURN_TO_CALLER();
}

/* ── sub_814063C ── */
/* Cursor movement on the D-pad for the menu object at obj (r5).
 * Field layout (from the assembly):
 *   obj+0x1E: last valid index (the value minus 1 is used as the bottom limit)
 *   obj+0x20: column, 0..7
 *   obj+0x24: row
 * Input state: toolkit+4 holds a pointer whose +4 halfword is the held-key mask.
 * Up (0x40): step the column back if it is nonzero, else step the row back if it is nonzero.
 * Down (0x80): step the column forward unless it is at the limit or at 7, else step the row
 * forward unless col+row already equals the limit. */
#define KEY_UP_MASK       0x40
#define KEY_DOWN_MASK     0x80
#define CURSOR_MAX_COLUMN 7

static void move_cursor_by_dpad(Rec_move_cursor_by_dpad_obj *obj) {
    /* Values are kept as u32 so the wrap-around of "last_index - 1" matches the 32-bit registers. */
    u32 last_index = obj->unk_1E;
    u32 column = obj->unk_20;
    u32 row = obj->unk_24;

    Joypad *input_state = eToolkit.JoypadPtr;
    u32 held_keys = input_state->LowSensitivityHeld;

    if (held_keys & KEY_UP_MASK) {
        if (column != 0) {
            column -= 1;
            obj->unk_20 = column;
        } else if (row != 0) {
            row -= 1;
            obj->unk_24 = row;
        }
        return;
    }

    if (!(held_keys & KEY_DOWN_MASK)) {
        return;
    }

    last_index -= 1;
    if (column != last_index && column != CURSOR_MAX_COLUMN) {
        column += 1;
        obj->unk_20 = column;
        return;
    }
    /* At the end of the column range: move down unless the cursor is already on the last cell. */
    if (column + row == last_index) {
        return;
    }
    row += 1;
    obj->unk_24 = row;
}

/* sub_814063C(r5 = menu object) */
Next sub_814063C(void) {
    move_cursor_by_dpad(G(Rec_move_cursor_by_dpad_obj, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_animateCursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    CURSOR_FRAMES_OFFSET = 2,          /* the frame table starts this far past its label */
    CURSOR_ANIM_END = 0xFF,            /* sentinel closing the frame table */
    CURSOR_ANIM_LOOP_STEP = 1,         /* step the animation restarts at */
    CURSOR_FRAME_SHIFT = 7,            /* each frame is 128 bytes of the tileset */
    CURSOR_TILES_SIZE = 0x80,          /* bytes of tile data per frame */
    CURSOR_TILES_VRAM = 0x6017F80,     /* OBJ VRAM destination of the cursor tiles */
    CURSOR_ROW_HEIGHT = 0x10,          /* pixels between request rows */
    CURSOR_TOP_Y = 0x18,               /* screen Y of the first row */
    CURSOR_X = 3,                      /* screen X of the cursor */
    CURSOR_OAM_SIZE_BITS = 0x40000000, /* size bit in OAM attributes 0/1 */
    CURSOR_OAM_ATTR2 = 0xC3FC,         /* OAM attribute 2 of the cursor sprite */
    CURSOR_OAM_LAYER = 0,
    CURSOR_OAM_ORDER = 3 /* list position in the sprite queue */
};

/* Animate one frame of the BBS request cursor:
 *  - queue the cursor tiles for the current animation step,
 *  - advance the animation step (wrapping at the end sentinel),
 *  - queue the cursor's OAM sprite entry on the selected row. */
void reqBBS_animateCursor_impl(ReqBBSGui *gui_ptr) {
    /* ROM byte table of cursor tile frames, one per animation step. */
    const u8 *cursor_frames = &dword_81406E4[CURSOR_FRAMES_OFFSET];

    /* Look up the tile frame for the current animation step. */
    u32 step = gui_ptr->CursorAnimStep;
    u32 frame = cursor_frames[step];

    /* Queue the frame's tile data from the tileset to OBJ VRAM. */
    call_QueueEightWordAlignedGFXTransfer((frame << CURSOR_FRAME_SHIFT) + A_unk_201AA04, CURSOR_TILES_VRAM,
                                          CURSOR_TILES_SIZE);

    /* Screen Y of the cursor on the selected row. */
    u32 cursor_y = gui_ptr->CursorPos * CURSOR_ROW_HEIGHT + CURSOR_TOP_Y;

    /* Advance the animation step, restarting the loop at the sentinel. */
    u32 next_step = gui_ptr->CursorAnimStep + 1;
    if (cursor_frames[next_step] == CURSOR_ANIM_END) {
        next_step = CURSOR_ANIM_LOOP_STEP;
    }
    gui_ptr->CursorAnimStep = next_step;

    /* OAM attributes 0/1: size bit, X position, Y = cursor row. */
    u32 position_attr = (CURSOR_X << 16) | cursor_y | CURSOR_OAM_SIZE_BITS;

    /* Queue the cursor sprite. */
    queue_sprite_oam_entry(position_attr, CURSOR_OAM_ATTR2, CURSOR_OAM_LAYER, CURSOR_OAM_ORDER);
}

/* 0x08140688: animate BBS request cursor (r5 = request-GUI object).
 * The original pushes and pops r0-r7 around its calls, so they are kept here. */
Next reqBBS_animateCursor(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6,
        saved_r7 = R7;
    reqBBS_animateCursor_impl(G(ReqBBSGui, saved_r5));
    R0 = saved_r0, R1 = saved_r1, R2 = saved_r2, R3 = saved_r3;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81406FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

enum {
    WORD_BITS = 32,
    ALL_PARTS_MASK = 0x3FFFFFFF,

    /* lowest count that has each tens digit */
    TENS_1_FLOOR = 10,
    TENS_2_FLOOR = 20,
    TENS_3_FLOOR = 30,
    TENS_4_FLOOR = 40,

    /* mask bit of each tens digit of the total request count */
    TOTAL_TENS_4_BIT = 0x0A,
    TOTAL_TENS_3_BIT,
    TOTAL_TENS_2_BIT,
    TOTAL_TENS_1_BIT,
    TOTAL_TENS_0_BIT,

    /* mask bit of each tens digit of the new request count */
    NEW_TENS_4_BIT = 0x19,
    NEW_TENS_3_BIT,
    NEW_TENS_2_BIT,
    NEW_TENS_1_BIT,
    NEW_TENS_0_BIT,

    ONES_ZERO_BIT = 9,        /* mask bit of ones digit 0; higher digits use lower bits */
    NEW_ONES_BIT_OFFSET = 0xF /* the new count's ones bits sit this far above the total's */
};

/* 1 << shift as the game's CPU does it: only the low byte of the shift counts,
 * and shifting by a whole word or more gives 0. */
static u32 one_lsl(u32 shift) {
    u32 amount = shift & 0xFFu;
    if (amount >= WORD_BITS) {
        return 0;
    }
    return 1u << amount;
}

/* Build the sprite mask that shows the two request counts of the board:
 * starting from all parts set, flip one bit for the tens digit and one for the
 * ones digit of each count. */
static u32 build_sprite_mask(ReqBBSGui *gui) {
    u32 mask = ALL_PARTS_MASK;

    /* total request count: tens digit */
    u32 total = gui->NumRequests;
    u32 total_floor, total_tens_bit;
    if (total >= TENS_4_FLOOR) {
        total_floor = TENS_4_FLOOR;
        total_tens_bit = TOTAL_TENS_4_BIT;
    } else if (total >= TENS_3_FLOOR) {
        total_floor = TENS_3_FLOOR;
        total_tens_bit = TOTAL_TENS_3_BIT;
    } else if (total >= TENS_2_FLOOR) {
        total_floor = TENS_2_FLOOR;
        total_tens_bit = TOTAL_TENS_2_BIT;
    } else if (total >= TENS_1_FLOOR) {
        total_floor = TENS_1_FLOOR;
        total_tens_bit = TOTAL_TENS_1_BIT;
    } else {
        total_floor = 0;
        total_tens_bit = TOTAL_TENS_0_BIT;
    }
    mask ^= one_lsl(total_tens_bit);

    /* total request count: ones digit (the count is read again) */
    u32 total_ones = gui->NumRequests - total_floor;
    mask ^= one_lsl(ONES_ZERO_BIT - total_ones);

    /* new request count: tens digit */
    u32 new_count = gui->NumNewRequests;
    u32 new_floor, new_tens_bit;
    if (new_count >= TENS_4_FLOOR) {
        new_floor = TENS_4_FLOOR;
        new_tens_bit = NEW_TENS_4_BIT;
    } else if (new_count >= TENS_3_FLOOR) {
        new_floor = TENS_3_FLOOR;
        new_tens_bit = NEW_TENS_3_BIT;
    } else if (new_count >= TENS_2_FLOOR) {
        new_floor = TENS_2_FLOOR;
        new_tens_bit = NEW_TENS_2_BIT;
    } else if (new_count >= TENS_1_FLOOR) {
        new_floor = TENS_1_FLOOR;
        new_tens_bit = NEW_TENS_1_BIT;
    } else {
        new_floor = 0;
        new_tens_bit = NEW_TENS_0_BIT;
    }
    mask ^= one_lsl(new_tens_bit);

    /* new request count: ones digit (the count is read again) */
    u32 new_ones = gui->NumNewRequests - new_floor;
    mask ^= one_lsl((ONES_ZERO_BIT - new_ones) + NEW_ONES_BIT_OFFSET);

    return mask;
}

/* Apply the request-count mask to the first sprite of the eStructArr2008450 array. */
void show_request_counts(ReqBBSGui *gui) {
    u32 mask = build_sprite_mask(gui);
    call_sprite_setUnk0x2c(mask, (ObjectHeader *)eStructArr2008450);
}

/* reqBBS_81406FC(r5 = request board GUI state) */
Next reqBBS_81406FC(void) {
    show_request_counts(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_getRequestBBSRank ── */
/* Request BBS rank: reads the current save's request rank byte straight out of
 * the request-BBS GUI work area.
 *
 * The original also leaves behind the rank field's offset within that work area
 * (it loaded it to do the read), so that is returned as a second result. */

struct ReqBBSRankResult reqBBS_read_rank(void) {
    struct ReqBBSRankResult res;

    res.rank = eReqBBSGui.RequestRank;
    res.rankFieldOffset = offsetof(__typeof__(eReqBBSGui), RequestRank);
    return res;
}

Next reqBBS_getRequestBBSRank(void) {
    struct ReqBBSRankResult res = reqBBS_read_rank();
    R0 = res.rank;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81407A8 ── */

/* reqBBS_81407A8 (r0 = value): store the low byte of value as the BBS GUI request. */
static void store_bbs_gui_request(u8 value) {
    eReqBBSGui.RequestRank = value;
}

/* reqBBS_81407A8(r0 = value): no outputs; r1 and r2 are scratch. */
Next reqBBS_81407A8(void) {
    store_bbs_gui_request((u8)R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_81407B8 ── */

static u8 read_req_bbs_gui_flag(void) {
    return eReqBBSGui.NumPoints;
}

/* reqBBS_81407B8(lr) -> r0 */
Next reqBBS_81407B8(void) {
    R0 = read_req_bbs_gui_flag();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81407C8 ── */
/* Store the BBS GUI request byte (r0) at eReqBBSGui + 0xD. */
static void set_bbs_gui_request(u8 request) {
    eReqBBSGui.NumPoints = request;
}

/* reqBBS_81407C8(r0 = request) -> nothing; r1 and r2 are clobbered */
Next reqBBS_81407C8(void) {
    set_bbs_gui_request((u8)R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_81407D8 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 reqBBS_flagIsSet(u32 flagIndex, EventFlagByte *flag);

/* Event flag 0x173A, passed to the test as two bytes. */
#define EVENT_173A_HI 0x17
#define EVENT_173A_LO 0x3A

/* Gate on event flag 0x173A and the BBS GUI's own story flag, then advance the
 * point index if its table entry is nonzero and not above the number of points. */
BbsAdvance try_advance_bbs_request(u32 pointIndexIn) {
    BbsAdvance out = {0, 0, pointIndexIn, 0};

    EventFlagByte gate = story_flag_test_from_immediate(EVENT_173A_HI, EVENT_173A_LO);
    out.maskOrLimit = gate.mask;
    out.flagAddress = gate.address;
    if ((gate.value & gate.mask) == 0) {
        return out;
    }

    EventFlagByte requestFlag;
    u32 isSet = reqBBS_flagIsSet(eReqBBSGui.SelectedRequestId, &requestFlag);
    out.maskOrLimit = requestFlag.mask;
    out.flagAddress = requestFlag.address;
    if (isSet == 0) {
        return out;
    }

    u32 limit = eReqBBSGui.NumPoints;
    u32 index = eReqBBSGui.RequestRank;
    out.maskOrLimit = limit;
    out.pointIndex = index;

    u32 entry = byte_8140828[index];
    if (entry == 0 || entry > limit) {
        return out;
    }

    index++;
    eReqBBSGui.RequestRank = index;
    out.advanced = 1;
    out.pointIndex = index;
    return out;
}

/* reqBBS_81407D8: r2 in; r0 = 1 if the index was advanced, else 0. */
Next reqBBS_81407D8(void) {
    BbsAdvance result = try_advance_bbs_request(R2);
    R0 = result.advanced;
    R1 = result.maskOrLimit;
    R2 = result.pointIndex;
    R3 = result.flagAddress;
    RETURN_TO_CALLER();
}

/* ── reqBBS_dead_8140830 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_dead_8140830(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    /* word of the request BBS pointer data that holds the first event flag number
     * (it lies past the two entries the table is declared with) */
    BBS_FLAG_BASE_ENTRY = 4
};

/* Returns 1 if the event flag at (flag base of the request BBS + flagOffset) is set, else 0. */
static u32 reqBBS_flag_is_set(u32 flagOffset) {
    u32 flagId = flagOffset + reqBBS_textualPointers[BBS_FLAG_BASE_ENTRY];
    /* TestEventFlag: Z is set when the flag is clear */
    return call_TestEventFlag_reqBBS_dead_8140830(flagId) ? 0 : 1;
}

/* reqBBS_dead_8140830(r0 = flag offset) -> r0 = 1 if set, else 0 */
Next reqBBS_dead_8140830(void) {
    R0 = reqBBS_flag_is_set(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_814084C ── */
EventFlagByte story_flag_test(u32 flag);

/* Byte offset inside the textual pointer table of the entry that holds the story flag base. */
enum { TEXTUAL_POINTERS_FLAG_BASE_OFFSET = 0x18 };

/* Returns 1 if the story flag numbered (table base + flagIndex) is set, else 0.
 * The base is the word in the textual pointer table at the flag base entry.
 * The tested flag's byte, bit mask and address are handed back through flag. */
u32 reqBBS_flagIsSet(u32 flagIndex, EventFlagByte *flag) {
    /* ROM textual pointer table entry (header has no type for it yet) */
    u32 flagBase = reqBBS_textualPointers[TEXTUAL_POINTERS_FLAG_BASE_OFFSET / sizeof(*reqBBS_textualPointers)];
    *flag = story_flag_test(flagIndex + flagBase);
    if ((flag->value & flag->mask) == 0) {
        return 0;
    }
    return 1;
}

/* reqBBS_814084C: 0814084C-08140868 THUMB, bn6f reqBBS.s:4593
 * inputs: r0; outputs: r0, plus the flag's bit mask (r1) and byte address (r3) from the flag test */
Next reqBBS_814084C(void) {
    EventFlagByte flag;
    R0 = reqBBS_flagIsSet(R0, &flag);
    R1 = flag.mask;
    R3 = flag.address;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140868 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_8140868(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Byte offset in the BBS text table of the word holding the base event flag. */
enum { BBS_TEXT_TABLE_EVENT_FLAG_BASE_OFFSET = 0x14 };

/* reqBBS_8140868: 08140868-08140884 THUMB, bn6f reqBBS.s:4613
 * Returns 1 if the event flag at (text_index + word in the BBS text table) is set, else 0.
 * The original's push/pop of saved registers is not reproduced. */
u32 reqbbs_flag_set(u32 text_index) {
    /* BBS text table entry holding the event flag base */
    u32 flag =
        text_index + reqBBS_textualPointers[BBS_TEXT_TABLE_EVENT_FLAG_BASE_OFFSET / sizeof(*reqBBS_textualPointers)];
    if (call_TestEventFlag_reqBBS_8140868(flag)) { /* Z set means the flag is clear */
        return 0;
    }
    return 1;
}

Next reqBBS_8140868(void) {
    R0 = reqbbs_flag_set(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct ReqBBSRankResult reqBBS_read_rank(void);
/* generated wrapper: reqBBS_getRequestBBSRank calls its typed function reqBBS_read_rank directly (C values, no guest registers) */
static inline u32 call_reqBBS_getRequestBBSRank(void) {
    return reqBBS_read_rank().rank;
}

/* reqBBS_8140884 returns the verdict (1 or 0) and leaves the preserved value as it was on entry. */

/* Returns 1 if the request BBS rank is below the threshold byte for the given index, else 0.
 * The comparison is signed. */
ReqBBSResult_reqBBS_8140884 req_bbs_rank_below_threshold(u32 threshold_index, ReqBBSGui *kept_value) {
    s32 rank = call_reqBBS_getRequestBBSRank();
    s32 threshold = byte_813F380[threshold_index]; /* Per-index rank threshold table */
    ReqBBSResult_reqBBS_8140884 result;

    if (rank < threshold) {
        result.rank_below_threshold = 1;
    } else {
        result.rank_below_threshold = 0;
    }
    result.kept_value = kept_value;
    return result;
}

/* reqBBS_8140884: inputs r0 (index), r5 (preserved); outputs r0, r5 */
Next reqBBS_8140884(void) {
    ReqBBSResult_reqBBS_8140884 res = req_bbs_rank_below_threshold(R0, G(ReqBBSGui, R5));
    R0 = res.rank_below_threshold;
    R5 = (u32)(uintptr_t)res.kept_value;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_reqBBS_81408A0(u32 flag) {
    story_flag_set(flag);
}

enum {
    /* word after the start of reqBBS_textualPointers that holds the event flag of request 0 */
    REQUEST_FLAG_BASE_INDEX = 4
};

/* ReqBBS "request accepted/completed" flag setter: adds the request index to
 * the first request flag ID and sets that event flag.
 * Returns the BBS GUI pointer unchanged. */
ReqBBSGui *set_bbs_request_flag(u32 requestIndex, ReqBBSGui *bbsGui) {
    u32 flagId = requestIndex + reqBBS_textualPointers[REQUEST_FLAG_BASE_INDEX];
    call_SetEventFlag_reqBBS_81408A0(flagId);
    return bbsGui;
}

Next reqBBS_81408A0(void) {
    R5 = (u32)(uintptr_t)set_bbs_request_flag(R0, G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408B4 ── */
EventFlagByte story_flag_set(u32 flag);

enum { REQUEST_FLAG_BASE_ENTRY = 6 };

/* Mark the BBS request as read using the text table's event flag base.
 * Returns the address of the byte that holds the event flag. */
u32 mark_bbs_request_read(u32 flagIndex, const u32 *textTable) {
    u32 flagBase = textTable[REQUEST_FLAG_BASE_ENTRY];
    return story_flag_set(flagBase + flagIndex).address;
}

Next reqBBS_81408B4(void) {
    R3 = mark_bbs_request_read(R0, reqBBS_textualPointers);
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408C8 ── */
/* reqBBS_81408C8 — read the request ID of the entry selected on the BBS board.
 * r5 points at the board state: halfword 0x20 is the page/cursor index and
 * halfword 0x24 the per-page offset; their sum indexes the ID table.
 * Returns the table byte in r0 and passes r5 through unchanged. */
u32 reqBBS_selected_entry_id(ReqBBSGui *board_state) {
    u32 entry_index = board_state->PagePos + board_state->CursorPos;
    return reqBBS_eRequestEntriesIDs[entry_index];
}

/* inputs: r5 (board state pointer; lr unused)
 * outputs: r0 = entry ID, r5 unchanged */
Next reqBBS_81408C8(void) {
    R0 = reqBBS_selected_entry_id(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408DC ── */
/* generated wrapper of the game function it calls (tools/abi/gen.py).
 * Still register form: reqBBS_81408C8 has no typed C interface yet, so this is the only way to call it.
 * Once it has one, this wrapper and the R5 handling in the adapter can go. */
u32 reqBBS_selected_entry_id(ReqBBSGui *board_state);
/* generated wrapper: reqBBS_81408C8 calls its typed function reqBBS_selected_entry_id directly (C values, no guest registers) */
static inline u32 call_reqBBS_81408C8(ReqBBSGui *board_state) {
    return reqBBS_selected_entry_id(board_state);
}

/* Store the e-Request ID of the selected BBS entry at eReqBBSGui+0xF.
 * Returns board_state unchanged, since the original leaves the input argument in place. */
u32 store_req_bbs_gui_byte(ReqBBSGui *board_state) {
    u32 entry_id = call_reqBBS_81408C8(board_state);

    eReqBBSGui.SelectedRequestId = entry_id;
    return (uintptr_t)board_state;
}

/* reqBBS_81408DC(r5 = board state for reqBBS_81408C8) -> r5 unchanged */
Next reqBBS_81408DC(void) {
    R5 = store_req_bbs_gui_byte(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408F0 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 reqBBS_selected_entry_id(ReqBBSGui *board_state);
u32 reqbbs_flag_set(u32 text_index);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
ReqBBSResult_reqBBS_8140884 req_bbs_rank_below_threshold(u32 threshold_index, ReqBBSGui *kept_value);
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
ReqBBSGui *set_bbs_request_flag(u32 requestIndex, ReqBBSGui *bbsGui);
u32 store_req_bbs_gui_byte(ReqBBSGui *board_state);

enum {
    /* chatbox flag masks checked before a request can be taken */
    CHATBOX_MASK_REFUSE_IF_CLEAR = 0x80,
    CHATBOX_MASK_WAIT_IF_CLEAR = 0x20,
    CHATBOX_MASK_WAIT_IF_SET = 0x110,

    /* result codes of the request */
    BBS_REQUEST_WAIT = 0,
    BBS_REQUEST_FINISHED = 0xD,
    BBS_REQUEST_REFUSED = 0xE,
    BBS_REQUEST_ALREADY_TAKEN = 0xF,
    BBS_REQUEST_RANK_TOO_LOW = 0x10
};

/* Try to take the request selected on the BBS board. It is checked against the chatbox
 * state, the story flags, the player's request rank and the PET navi, then registered.
 * Returns a BBS_REQUEST_* code. */
u32 bbs_request(ReqBBSGui *board_state) {
    if (chatbox_mask_eFlags(CHATBOX_MASK_REFUSE_IF_CLEAR) == 0) {
        return BBS_REQUEST_REFUSED;
    }
    if (chatbox_mask_eFlags(CHATBOX_MASK_WAIT_IF_CLEAR) == 0) {
        return BBS_REQUEST_WAIT;
    }
    if (chatbox_mask_eFlags(CHATBOX_MASK_WAIT_IF_SET) != 0) {
        return BBS_REQUEST_WAIT;
    }

    if (reqbbs_flag_set(reqBBS_selected_entry_id(board_state)) != 0) {
        return BBS_REQUEST_REFUSED;
    }

    /* a request is already taken */
    EventFlagByte taken = story_flag_test_from_immediate(EVENT_173A >> 8, EVENT_173A & 0xFF);
    if ((taken.value & taken.mask) != 0) {
        return BBS_REQUEST_ALREADY_TAKEN;
    }

    ReqBBSResult_reqBBS_8140884 rank = req_bbs_rank_below_threshold(reqBBS_selected_entry_id(board_state), board_state);
    board_state = rank.kept_value;
    if (rank.rank_below_threshold != 0) {
        return BBS_REQUEST_RANK_TOO_LOW;
    }

    /* registering needs the PET navi flag set and navi 0 selected */
    EventFlagByte navi_active =
        story_flag_test_from_immediate(EVENT_PET_NAVI_ACTIVE >> 8, EVENT_PET_NAVI_ACTIVE & 0xFF);
    if ((navi_active.value & navi_active.mask) == 0) {
        return BBS_REQUEST_FINISHED;
    }
    if (read_cur_pet_navi().navi != 0) {
        return BBS_REQUEST_FINISHED;
    }

    story_flag_set_from_immediate(EVENT_173A >> 8, EVENT_173A & 0xFF);
    story_flag_set_from_immediate(EVENT_173C >> 8, EVENT_173C & 0xFF);

    /* mark the selected request as accepted and refresh the board's byte */
    board_state = set_bbs_request_flag(reqBBS_selected_entry_id(board_state), board_state);
    store_req_bbs_gui_byte(board_state);

    return BBS_REQUEST_FINISHED;
}

/* reqBBS_81408F0(r5 = BBS toolkit ptr) -> r0 (result code) */
Next reqBBS_81408F0(void) {
    R0 = bbs_request(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140974 ── */
/* reqBBS_8140974: read a state byte out of the BBS request board GUI object.
 *
 * Returns the byte stored at offset 0x0F of the eReqBBSGui instance. The other
 * input value is restored from the routine's own save slot, so it comes back
 * exactly as it came in.
 */

/* The state byte read from the BBS request GUI, and the passed-through value. */

/* Fetch the state byte from the BBS request GUI at offset 0x0F. */
u32 reqBBS_read_state(void) {
    u32 result;

    result = eReqBBSGui.SelectedRequestId; /* state byte at offset 0x0F */
    return result;
}

/* reqBBS_8140974(): returns the state byte; the other input value is unchanged. */
Next reqBBS_8140974(void) {
    u32 result = reqBBS_read_state();
    R0 = result;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140984 ── */
/* Clear three single-byte flags at offsets 0xD, 0xE, 0xF in the eReqBBSGui state struct. */
void clear_reqbbs_flags(void) {
    u8 zero = 0;
    eReqBBSGui.NumPoints = zero;
    eReqBBSGui.RequestRank = zero;
    eReqBBSGui.SelectedRequestId = zero;
}

Next reqBBS_8140984(void) {
    clear_reqbbs_flags();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81409D0 ── */
RngStep advance_rng_GetRNG(void);

/* A random pick plus the shifted old seed that advancing the RNG leaves behind. */

/* Advance the RNG and divide its low byte by the number of choices (BIOS Divide). */
RandomChoiceRecord roll_random_choice(u32 choice_count) {
    RngStep rng = advance_rng_GetRNG();
    BiosDivision quotient = bios_divide(rng.result & 0xFF, choice_count);
    RandomChoiceRecord choice;

    choice.division.remainder = quotient.remainder;
    choice.division.abs_quotient = quotient.magnitude;
    choice.shifted_seed = rng.shifted;
    return choice;
}

/* Random byte modulo the divisor, with the sign rules of the BIOS Divide. */
DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw) {
    return roll_random_choice(divisor_raw).division;
}

/* Entry point: the divisor arrives in R0. Returns a random value in 0..divisor-1 in R0 and R1,
 * the shifted old RNG seed in R2 and the absolute quotient in R3. */
Next reqBBS_81409D0(void) {
    RandomChoiceRecord choice = roll_random_choice(R0);
    R0 = choice.division.remainder;
    R1 = choice.division.remainder;
    R2 = choice.shifted_seed;
    R3 = choice.division.abs_quotient;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81409E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* Trigger check for the overworld player's NPC script slot.
 * Walks toolkit -> game state -> player object, then checks the coordinate
 * trigger at the NPC script-array offset. Returns the callee's r0. */
#define NPC_SCRIPT_ARRAY_OFFSET 0x1C

u32 check_player_script_trigger_reqBBS_81409E4(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    return call_checkCoordinateTrigger_8031a7a((uintptr_t)player_object + NPC_SCRIPT_ARRAY_OFFSET).r0;
}

/* reqBBS_81409E4(r10 = toolkit) -> r0. The other registers are left by the callee. */
Next reqBBS_81409E4(void) {
    R0 = check_player_script_trigger_reqBBS_81409E4();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81409F4 ── */
/* reqBBS_81409F4: read the coord-interaction value from the current game state.
 * Returns CoordInteractionValue (u8, zero-extended). */
u32 reqBBS_81409F4_typed(void) {
    return eToolkit.GameStatePtr->CoordInteractionValue;
}

Next reqBBS_81409F4(void) {
    R0 = reqBBS_81409F4_typed();
    RETURN_TO_CALLER();
}

/* ── reqBBS_setFlag_e17b0f7_8140A00 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* Event entry that holds the BBS request flags. */
enum { BBS_EVENT_ENTRY = 0x17 };

/* Set the BBS request's event flag (entry 0x17, byte 0, flag 7) and report the flag byte touched. */
EventFlagByte set_bbs_request_flag_reqBBS_setFlag_e17b0f7_8140A00(void) {
    return story_flag_set_from_immediate(BBS_EVENT_ENTRY, 0);
}

/* Raise the BBS request event flag for callers that need nothing back. */
void set_event_flag_e17_b0_f7(void) {
    set_bbs_request_flag_reqBBS_setFlag_e17b0f7_8140A00();
}

/* reqBBS_setFlag_e17b0f7_8140A00() -> r1 = the flag's bit, r3 = address of the flag's byte */
Next reqBBS_setFlag_e17b0f7_8140A00(void) {
    EventFlagByte flag = set_bbs_request_flag_reqBBS_setFlag_e17b0f7_8140A00();
    R1 = flag.mask;
    R3 = flag.address;
    RETURN_TO_CALLER();
}

/* ── reqBBS_clearFlag_8140A0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline u32 call_ClearEventFlagFromImmediate_reqBBS_clearFlag_8140A0C(u32 high, u32 low) {
    return story_flag_clear_from_immediate(high, low).mask;
}

/* reqBBS_clearFlag_8140A0C: finish a bulletin-board request.
 *
 * Clears the request's event flag (EVENT_1700), then copies the request's
 * state halfword in the save work area onto the slot the game checks to treat
 * the request as resolved.
 *
 * Besides that, callers get back the flag clear's mask and the position of the
 * resolved slot in the work area. */

enum {
    RESOLVED_SLOT_POSITION = 0x12 /* where the resolved slot sits in the save work area */
};

/* Clear the request's event flag and fold its state onto the "resolved" slot. */
BbsClearResult bbs_clear_request_flag(void) {
    /* The flag number is passed split into its high and low bytes. */
    u32 cleared_mask = call_ClearEventFlagFromImmediate_reqBBS_clearFlag_8140A0C(EVENT_1700 >> 8, EVENT_1700 & 0xFF);

    /* Copy the request state onto the resolved slot of the save work area. */
    S2001c04 *work = eToolkit.S2001c04_Ptr;
    u32 state = work->LastEncounterCheckSteps;
    work->EncounterStepAccumulator = state;

    return (BbsClearResult){cleared_mask, RESOLVED_SLOT_POSITION};
}

Next reqBBS_clearFlag_8140A0C(void) {
    BbsClearResult out = bbs_clear_request_flag();
    R1 = out.cleared_mask;
    R3 = out.slot_position;
    RETURN_TO_CALLER();
}

/* ── reqBBS_setFlags_8140A24 ── */
/* Event word that holds the request-board (BBS) flags. */
#define BBS_EVENT_WORD 0x16
/* Range A: first byte flag and entry count (EVENT_1640). */
#define BBS_RANGE_A_FIRST_FLAG  0x40
#define BBS_RANGE_A_ENTRY_COUNT 0x40
/* Range B: first byte flag and entry count (EVENT_16C0). */
#define BBS_RANGE_B_FIRST_FLAG  0xC0
#define BBS_RANGE_B_ENTRY_COUNT 0x10

SetFlagRangeResult set_event_flag_range_from_immediate(u32 flag_group, u32 flag_index, u32 count);

/* Sets the two event-flag ranges used by the BBS request (EVENT_1640 and EVENT_16C0).
 * Returns what the flag setter reports for the second range. */
static SetFlagRangeResult set_reqbbs_event_flags(void) {
    /* EVENT_1640 */
    set_event_flag_range_from_immediate(BBS_EVENT_WORD, BBS_RANGE_A_FIRST_FLAG, BBS_RANGE_A_ENTRY_COUNT);
    /* EVENT_16C0 */
    return set_event_flag_range_from_immediate(BBS_EVENT_WORD, BBS_RANGE_B_FIRST_FLAG, BBS_RANGE_B_ENTRY_COUNT);
}

/* reqBBS_setFlags_8140A24: always returns 0 (success); the flag setter's results are passed on. */
Next reqBBS_setFlags_8140A24(void) {
    SetFlagRangeResult r = set_reqbbs_event_flags();
    R1 = r.last_mask;
    R2 = r.remaining;
    R3 = (u32)(uintptr_t)r.last_byte;
    RETURN_TO_CALLER();
}

/* ── reqBBS_setFlags_8140A40 ── */
SetFlagRangeResult set_event_flag_range_from_immediate(u32 flag_group, u32 flag_index, u32 count);

/* Event flag ranges that the request BBS sets on entry (bn6f reqBBS.s). */
#define EVENT_16F3_ENTRY_IDX  0x16
#define EVENT_16F3_BYTE_IDX   0xF3
#define EVENT_16F3_FLAG_COUNT 0xD
#define EVENT_16C0_ENTRY_IDX  0x16
#define EVENT_16C0_BYTE_IDX   0xC0
#define EVENT_16C0_FLAG_COUNT 0x10

/* Sets the EVENT_16F3 range (13 flags) and then the EVENT_16C0 range (16 flags).
 * Returns what the flag setter reports for the second range. */
static SetFlagRangeResult set_reqbbs_event_flags_reqBBS_setFlags_8140A40(void) {
    set_event_flag_range_from_immediate(EVENT_16F3_ENTRY_IDX, EVENT_16F3_BYTE_IDX, EVENT_16F3_FLAG_COUNT);
    return set_event_flag_range_from_immediate(EVENT_16C0_ENTRY_IDX, EVENT_16C0_BYTE_IDX, EVENT_16C0_FLAG_COUNT);
}

Next reqBBS_setFlags_8140A40(void) {
    SetFlagRangeResult last_range = set_reqbbs_event_flags_reqBBS_setFlags_8140A40();
    R1 = last_range.last_mask;
    R2 = last_range.remaining;
    R3 = (u32)(uintptr_t)last_range.last_byte;
    RETURN_TO_CALLER();
}

/* ── reqBBS_RunTextScriptWhoAmI ── */

/* Run script `script_idx` from the "Who Am I" text script archive selected by `archive_idx`.
 * The archive pointer is looked up in the TextScriptWhoAmIPtr table. */
void run_whoami_text_script(u32 archive_idx, u32 script_idx) {

    u16 *archive = TextScriptWhoAmIPtr[archive_idx];
    chatbox_runScript_impl(archive, script_idx);
}

/* reqBBS_RunTextScriptWhoAmI(r0 = archive index, r1 = script index); r4-r7 are kept */
Next reqBBS_RunTextScriptWhoAmI(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    run_whoami_text_script(R0, R1);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}
