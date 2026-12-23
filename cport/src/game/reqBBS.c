/*
 * reqBBS.c: readable functions of bn6f reqBBS.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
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
static u32 reset_req_bbs(struct ReqBBS2001150 *req, u32 slot) {
    call_ZeroFillByWord_reqBBS_813E07C(A_eReqBBS2001150, sizeof(struct ReqBBS2001150));
    req->Unk_04 = slot;
    req->FrameCounter = A_off_813DF74 + slot * REQ_BBS_TABLE_ENTRY_SIZE;
    return A_off_813DF74;
}

/* reqBBS_813E07C(r0 = slot) -> r2 */
Next reqBBS_813E07C(void) {
    R2 = reset_req_bbs(G(struct ReqBBS2001150, A_eReqBBS2001150), R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_cb_draw_813E0A4 ── */
/* Draw callback for the BBS request screen: dispatch on the current screen state.
 * The state byte is used directly as a byte offset into the table of draw handlers
 * (the stored values are already multiples of 4). */

/* register form: the draw handlers expect r5 = &eReqBBS2001150, r1 = state offset
 * and r0 = handler address as the original leaves them, and they may change
 * r4-r9/r12, which the original saves and restores around the call. */
static void call_draw_handler(u32 handler, u32 state) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    u32 saved_r12 = R12;

    R0 = handler;
    R1 = state;
    R5 = A_eReqBBS2001150;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

static void reqBBS_draw_dispatch(void) {
    u32 state = eReqBBS2001150;
    u32 handler = reqBBS_jtDraw_813E0CC[state / sizeof(*reqBBS_jtDraw_813E0CC)];
    call_draw_handler(handler, state);
}

/* reqBBS_cb_draw_813E0A4() */
Next reqBBS_cb_draw_813E0A4(void) {
    reqBBS_draw_dispatch();
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_draw_813E0F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_reqBBS_vram_813E6D0_result;
/* register form: generated wrapper: reqBBS_vram_813E6D0 has no typed C interface yet */
static inline call_reqBBS_vram_813E6D0_result call_reqBBS_vram_813E6D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_vram_813E6D0);
    return (call_reqBBS_vram_813E6D0_result){ R5 };
}

ReqBBSGui *reqBBS_rebuild_request_entries(ReqBBSGui *gui);
/* generated wrapper: reqBBS_813E834 calls its typed function reqBBS_rebuild_request_entries directly (C values, no guest registers) */
static inline ReqBBSGui *call_reqBBS_813E834_reqBBS_static_draw_813E0F8(ReqBBSGui *gui) {
    return reqBBS_rebuild_request_entries(gui);
}

typedef struct { u32 r5, r7; } call_reqBBS_813E890_result_reqBBS_static_draw_813E0F8;
/* register form: generated wrapper: reqBBS_813E890 has no typed C interface yet */
static inline call_reqBBS_813E890_result_reqBBS_static_draw_813E0F8 call_reqBBS_813E890_reqBBS_static_draw_813E0F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E890);
    return (call_reqBBS_813E890_result_reqBBS_static_draw_813E0F8){ R5, R7 };
}

typedef struct { u32 r5; } call_reqBBS_uncomp_813E5A0_result;
/* register form: generated wrapper: reqBBS_uncomp_813E5A0 has no typed C interface yet */
static inline call_reqBBS_uncomp_813E5A0_result call_reqBBS_uncomp_813E5A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_uncomp_813E5A0);
    return (call_reqBBS_uncomp_813E5A0_result){ R5 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E8CC_result_reqBBS_static_draw_813E0F8;
/* register form: generated wrapper: reqBBS_813E8CC has no typed C interface yet */
static inline call_reqBBS_813E8CC_result_reqBBS_static_draw_813E0F8 call_reqBBS_813E8CC_reqBBS_static_draw_813E0F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(reqBBS_813E8CC);
    return (call_reqBBS_813E8CC_result_reqBBS_static_draw_813E0F8){ R5, R10, R11 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813EEF4_result;
/* register form: generated wrapper: reqBBS_813EEF4 has no typed C interface yet */
static inline call_reqBBS_813EEF4_result call_reqBBS_813EEF4(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813EEF4);
    return (call_reqBBS_813EEF4_result){ R5, R10, R11 };
}

void clear_render_info(u32 unused_toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_reqBBS_static_draw_813E0F8(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit_addr);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_reqBBS_static_draw_813E0F8(void) {
    clear_render_mosaic_size(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_reqBBS_static_draw_813E0F8(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { u32 r1, r2, r3; SubMenu *r5; } call_SetScreenFade_result_reqBBS_static_draw_813E0F8;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_static_draw_813E0F8 call_SetScreenFade_reqBBS_static_draw_813E0F8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_static_draw_813E0F8){ R1, R2, R3, G(SubMenu, R5) };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_reqBBS_static_draw_813E0F8;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_reqBBS_static_draw_813E0F8 call_battle_spawnEStructRecordsFromTable_80465A0_reqBBS_static_draw_813E0F8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_reqBBS_static_draw_813E0F8){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_drawHeaderText_result_reqBBS_static_draw_813E0F8;
/* register form: generated wrapper: reqBBS_drawHeaderText has no typed C interface yet */
static inline call_reqBBS_drawHeaderText_result_reqBBS_static_draw_813E0F8 call_reqBBS_drawHeaderText_reqBBS_static_draw_813E0F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_drawHeaderText);
    return (call_reqBBS_drawHeaderText_result_reqBBS_static_draw_813E0F8){ R5, R10, R11 };
}

/* reqBBS_static_draw_813E0F8: resets the request-list GUI state, redraws the static
 * parts of the screen, and picks the next state based on whether there are new requests.
 * The GUI pointer is threaded through each callee's returned r5, as the original does. */
static void reqBBS_static_draw(u32 gui) {
    /* Clear the animation timers, cursor and page positions. */
    G(ReqBBSGui, gui)->AnimationTimer0 = 0;
    G(ReqBBSGui, gui)->CursorPos = 0;
    G(ReqBBSGui, gui)->PagePos = 0;
    G(ReqBBSGui, gui)->PagePosUpdate = 0;
    G(ReqBBSGui, gui)->AnimationTimer1 = 0;
    G(ReqBBSGui, gui)->UnkState_0B = 0;

    /* Redraw the static screen parts. */
    gui = call_reqBBS_vram_813E6D0(gui).r5;
    gui = (u32)(uintptr_t)call_reqBBS_813E834_reqBBS_static_draw_813E0F8(G(ReqBBSGui, gui));
    gui = call_reqBBS_813E890_reqBBS_static_draw_813E0F8(gui).r5;
    gui = call_reqBBS_uncomp_813E5A0(gui).r5;

    u32 page_pos = G(ReqBBSGui, gui)->PagePos;
    gui = call_reqBBS_813E8CC_reqBBS_static_draw_813E0F8(page_pos, gui).r5;
    gui = call_reqBBS_813EEF4(gui).r5;

    call_renderInfo_8001788_reqBBS_static_draw_813E0F8();
    call_renderInfo_80017A0_reqBBS_static_draw_813E0F8();
    call_toolkit_applyOverlayPalette_80015FC_reqBBS_static_draw_813E0F8(0x17);
    gui = (u32)(uintptr_t)call_SetScreenFade_reqBBS_static_draw_813E0F8(8, 0x10).r5;
    gui = call_battle_spawnEStructRecordsFromTable_80465A0_reqBBS_static_draw_813E0F8(A_byte_813DBDC).r5;

    /* u16 at +0x1E is the total number of new requests; byte at +5 is a flag. */
    u32 total_new_requests = LD16(gui + 0x1E);
    if (total_new_requests != 0 && LD8(gui + 5) == 0) {
        /* No new requests to show: header-text state, render info 0x40 (stored as 0x5E40). */
        ST8(gui, 4);
        ST8(gui + 8, 5);
        gui = call_reqBBS_drawHeaderText_reqBBS_static_draw_813E0F8(gui).r5;
        RenderInfo *render_info = eToolkit.RenderInfoPtr;
        render_info->LCDControl = 0x5E40;
    } else {
        /* New requests pending: state 0x28, render info 0x5F40. */
        ST8(gui, 0x28);
        ST8(gui + 8, 5);
        RenderInfo *render_info = eToolkit.RenderInfoPtr;
        render_info->LCDControl = 0x5F40;
    }
}

/* reqBBS_static_draw_813E0F8: r5 = GUI struct pointer, r10 = toolkit (fixed). */
Next reqBBS_static_draw_813E0F8(void) {
    reqBBS_static_draw(R5);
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

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_static_813EC10_result;
/* register form: generated wrapper: reqBBS_static_813EC10 has no typed C interface yet */
static inline call_reqBBS_static_813EC10_result call_reqBBS_static_813EC10(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(reqBBS_static_813EC10);
    return (call_reqBBS_static_813EC10_result){ G(ReqBBSGui, R5), R10, R11 };
}

void reqBBS_update_and_queue(u32 bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline ReqBBSGui *call_reqBBS_813E534(ReqBBSGui *bbs) {
    reqBBS_update_and_queue((u32)(uintptr_t)bbs);
    return bbs;
}

/* register form: generated wrapper: reqBBS_813EDE4 has no typed C interface yet */
static inline void call_reqBBS_813EDE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813EDE4);
}

/* reqBBS_draw_813E188: per-frame draw for the BBS request screen. */

#define BBS_LCD_CONTROL       0x1F40  /* LCD control value for the BBS screen */
#define BBS_GUI_CURSOR_SHADOW 0x22    /* read-only copy of the cursor position */

/* Steps the toolkit's fade counter down by 8 while it is positive, and
 * mirrors the high nibble of the new value into the byte at +4. */
static void step_toolkit_fade_counter(void) {
    S2009740 *state = eToolkit.Unk2009740_Ptr;
    u8 counter = state->Unk_06;
    if (counter != 0) {
        u32 next = counter - 8;
        state->Unk_06 = next;
        state->Unk_04 = next >> 4;
    }
}

/* gui: the reqBBS GUI struct (r5). r2 is passed to the static setup as on entry. */
static void reqBBS_draw_body(ReqBBSGui *gui, u32 r2) {
    call_SetRenderInfoLCDControl_reqBBS_draw_813E188(BBS_LCD_CONTROL);
    step_toolkit_fade_counter();

    /* Latch the cursor and page positions for the renderer. */
    u16 cursor = gui->CursorPos;
    gui->CursorPosUpdate = cursor;
    u16 page = gui->PagePos;
    gui->PagePosUpdate = page;

    /* While a screen fade is in progress (Z clear), run the static setup first. */
    if (!call_IsScreenFadeActive_reqBBS_draw_813E188()) {
        gui = call_reqBBS_static_813EC10(0, r2, (u32)(uintptr_t)gui).r5;
    }

    gui = call_reqBBS_813E534(gui);
    call_reqBBS_813EDE4((u32)(uintptr_t)gui);
    /* r10/r11 are left as the last callee leaves them. */
}

/* reqBBS_draw_813E188: r2 r5 r10 lr -> r10 r11 */
Next reqBBS_draw_813E188(void) {
    reqBBS_draw_body(G(ReqBBSGui, R5), R2);
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E1C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reqBBS_update_and_queue(u32 bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline void call_reqBBS_813E534_reqBBS_draw_813E1C8(ReqBBSGui *bbs) {
    reqBBS_update_and_queue((u32)(uintptr_t)bbs);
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

u32 reset_to_opening_state(Toolkit *toolkit_addr);
/* generated wrapper: resetGameStateToOpening_8005F84 calls its typed function reset_to_opening_state directly (C values, no guest registers) */
static inline void call_resetGameStateToOpening_8005F84_reqBBS_draw_813E1C8(void) {
    reset_to_opening_state(&eToolkit);
}

/* Clear the request-BBS slot table at the given base: bytes 1, 3, 5 and 7 are set
 * to 0xFF, and the other slot bytes and the two trailing bytes are set to 0. */
static void reset_request_bbs_slots(S200F3A0 *slots_addr) {
    Rec_reset_request_bbs_slots_slots *slots = G(Rec_reset_request_bbs_slots_slots, slots_addr);
    slots->unk_09 = 0;
    slots->unk_0A = 0;
    slots->unk_01 = 0xFF;
    slots->unk_05 = 0xFF;
    slots->unk_03 = 0xFF;
    slots->unk_07 = 0xFF;
    slots->unk_00 = 0;
    slots->unk_04 = 0;
    slots->unk_02 = 0;
    slots->unk_06 = 0;
}

/* Clear the three request-BBS counter bytes (offsets 0, 4 and 6) at the given base. */
static void reset_request_bbs_counters(S2009740 *counters) {
    counters->Unk_00 = 0;
    counters->Unk_04 = 0;
    counters->Unk_06 = 0;
}

/* Draw the request-BBS text count and, once the screen fade has finished, reset
 * the request-BBS state and return to the opening. Returns 1 if the state was
 * reset, else 0 (fade still running). */
static u32 draw_request_bbs(ReqBBSGui *gui) {
    /* Set the render info halfword to 0x1F40 before drawing. */
    eToolkit.RenderInfoPtr->LCDControl = 0x1F40;
    call_reqBBS_813E534_reqBBS_draw_813E1C8(gui);

    /* Wait while the screen fade is still active. */
    if (call_IsScreenFadeActive_reqBBS_draw_813E1C8())
        return 0;

    /* Write the number of new requests (gui+5) into the text counter
     * pointed to by gui+0x28 -> +0x14. */
    {
        Rec_draw_request_bbs_textual_pointers *textual_pointers = G(Rec_draw_request_bbs_textual_pointers, gui->TwoTextRelatedPointers);
        ST32(textual_pointers->unk_14, gui->NumNewRequests);
    }

    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_reqBBS_draw_813E1C8();

    reset_request_bbs_slots(eToolkit.Unk200f3a0_Ptr);
    reset_request_bbs_counters(eToolkit.Unk2009740_Ptr);

    call_resetGameStateToOpening_8005F84_reqBBS_draw_813E1C8();
    return 1;
}

/* reqBBS_draw_813E1C8(r5 = gui) -> r0 (1 if the state was reset, else 0) */
Next reqBBS_draw_813E1C8(void) {
    R0 = draw_request_bbs(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E224 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ReqBBSGui *r5; } call_chatbox_reqBBS_80404C0_result_reqBBS_draw_813E224;
/* register form: generated wrapper: chatbox_reqBBS_80404C0 has no typed C interface yet */
static inline call_chatbox_reqBBS_80404C0_result_reqBBS_draw_813E224 call_chatbox_reqBBS_80404C0_reqBBS_draw_813E224(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(chatbox_reqBBS_80404C0);
    return (call_chatbox_reqBBS_80404C0_result_reqBBS_draw_813E224){ G(ReqBBSGui, R5) };
}

typedef struct { u32 r5; } call_reqBBS_draw_chatbox_result;
/* register form: generated wrapper: reqBBS_draw_chatbox has no typed C interface yet */
static inline call_reqBBS_draw_chatbox_result call_reqBBS_draw_chatbox(void) {
    GUEST_CALL(reqBBS_draw_chatbox);
    return (call_reqBBS_draw_chatbox_result){ R5 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_drawHeaderText_result;
/* register form: generated wrapper: reqBBS_drawHeaderText has no typed C interface yet */
static inline call_reqBBS_drawHeaderText_result call_reqBBS_drawHeaderText(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_drawHeaderText);
    return (call_reqBBS_drawHeaderText_result){ R5, R10, R11 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E534_result_reqBBS_draw_813E224;
/* register form: generated wrapper: reqBBS_813E534 has no typed C interface yet */
static inline call_reqBBS_813E534_result_reqBBS_draw_813E224 call_reqBBS_813E534_reqBBS_draw_813E224(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E534);
    return (call_reqBBS_813E534_result_reqBBS_draw_813E224){ R5, R10, R11 };
}

/* reqBBS_draw_813E224: per-frame draw step for the reqBBS board screen.
 * Advances two toolkit scroll counters, counts down the animation timer,
 * and when it runs out, redraws the chatbox and header text. */
static void reqBBS_draw_step(ReqBBSGui *gui) {
    S2009740 *layer;
    S200F3A0 *bg;
    s32 timer;
    Chatbox *chatbox; u32 pagePos, cursorPos, entryIndex; Rec_reqBBS_draw_step_textPtrs *textPtrs; u32 textArg;
    u32 entryId, kind, table;

    /* Set the render-info word to 0x5F40. */
    eToolkit.RenderInfoPtr->LCDControl = 0x5F40;

    /* Advance the first layer's scroll by 8. Byte 4 receives the
     * scroll value divided by 16. */
    layer = eToolkit.Unk2009740_Ptr;
    {
        u32 scroll = layer->Unk_06 + 8;
        layer->Unk_06 = scroll;
        layer->Unk_04 = scroll >> 4;
    }

    /* Move the background's two offsets in opposite directions by 8. */
    bg = eToolkit.Unk200f3a0_Ptr;
    bg->Unk_07 = bg->Unk_07 - 8;
    bg->Unk_06 = bg->Unk_06 + 8;

    /* Count down the animation timer and store it back.
     * The original writes the result to offset 8. */
    timer = gui->AnimationTimer0 - 1;
    gui->AnimationTimer0 = timer;

    /* When the timer has run out, redraw the chatbox and header. */
    if (timer <= 0) {
        chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = 4;

        pagePos = gui->PagePos;
        cursorPos = gui->CursorPos;
        entryIndex = cursorPos + pagePos;

        /* 0x28 is reqBBS_GUI.reqBBS_textualPointers. */
        textPtrs = G(Rec_reqBBS_draw_step_textPtrs, gui->TwoTextRelatedPointers);
        textArg = textPtrs->unk_04;
        entryId = reqBBS_eRequestEntriesIDs[entryIndex];

        /* Byte 4 of the GUI (reqBBS_GUI.unk_04) selects an entry in the pointer table. */
        kind = gui->Unk_04;
        table = off_813E294[kind];

        /* Each callee returns the GUI pointer in r5; keep the latest value. */
        gui = call_chatbox_reqBBS_80404C0_reqBBS_draw_813E224(textArg, entryId, table).r5;
        gui = G(ReqBBSGui, call_reqBBS_draw_chatbox().r5);
        gui = G(ReqBBSGui, call_reqBBS_drawHeaderText((u32)(uintptr_t)gui).r5);

        gui->SubsystemJumpTableOffset = 0x10;
    }

    call_reqBBS_813E534_reqBBS_draw_813E224((u32)(uintptr_t)gui);
}

/* reqBBS_draw_813E224(r5 = gui) -> r10 r11 (r10 unchanged; r11 comes from callees) */
Next reqBBS_draw_813E224(void) {
    reqBBS_draw_step(G(ReqBBSGui, R5));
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

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_reqBBS_draw_813E2AC(void) {
    hide_chatbox_visible(&eToolkit);
}

ReqBBSGui *reqBBS_rebuild_request_entries(ReqBBSGui *gui);
/* generated wrapper: reqBBS_813E834 calls its typed function reqBBS_rebuild_request_entries directly (C values, no guest registers) */
static inline void call_reqBBS_813E834(u32 gui) {
    reqBBS_rebuild_request_entries(G(ReqBBSGui, gui));
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E534_result_reqBBS_draw_813E2AC;
/* register form: generated wrapper: reqBBS_813E534 has no typed C interface yet */
static inline call_reqBBS_813E534_result_reqBBS_draw_813E2AC call_reqBBS_813E534_reqBBS_draw_813E2AC(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813E534);
    return (call_reqBBS_813E534_result_reqBBS_draw_813E2AC){ R5, R10, R11 };
}

void queue_bbs_tile_transfer(void);
/* generated wrapper: reqBBS_813ED40 calls its typed function queue_bbs_tile_transfer directly (C values, no guest registers) */
static inline void call_reqBBS_813ED40(void) {
    queue_bbs_tile_transfer();
}

typedef struct { u32 r5, r7; } call_reqBBS_813E890_result;
/* register form: generated wrapper: reqBBS_813E890 has no typed C interface yet */
static inline call_reqBBS_813E890_result call_reqBBS_813E890(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813E890);
    return (call_reqBBS_813E890_result){ R5, R7 };
}

/* reqBBS_draw_813E2AC: advance the fill gauge, then either show the request entry
 * under the cursor (when the chatbox is open) or fall back to the idle screen.
 * The result is void; the caller reads r10 and r11 as left by the callees. */
static void reqbbs_draw_step(ReqBBSGui *gui) {
    /* Grow the gauge in steps of 8 up to 0x40, mirroring the level into the high nibble. */
    S2009740 *fill_block = eToolkit.Unk2009740_Ptr;
    if (fill_block->Unk_06 < 0x40) {
        u8 level = fill_block->Unk_06 + 8;
        fill_block->Unk_06 = level;
        fill_block->Unk_04 = level >> 4;
        eToolkit.Unk200f3a0_Ptr->Unk_09 = 0x1B;
    }

    /* Chatbox flag 8 not set: idle screen. */
    if (call_chatbox_mask_eFlags2009F38_reqBBS_draw_813E2AC(8)) {
        call_reqBBS_813E534_reqBBS_draw_813E2AC(gui);
        call_reqBBS_813ED40();
        return;
    }

    /* Find the request entry under the cursor and clear its event flag if it is set.
     * (The original also re-stores byte [gui+5] unchanged here; that write is a no-op.) */
    u32 entry_index = gui->PagePos + gui->CursorPos;
    u32 text_base = LD32(gui->TwoTextRelatedPointers + 0xC);
    u32 flag = reqBBS_eRequestEntriesIDs[entry_index] + text_base;
    if (!call_TestEventFlag_reqBBS_draw_813E2AC(flag)) {
        call_ClearEventFlag_reqBBS_draw_813E2AC(flag);
    }

    /* Switch to the active request screen. */
    call_chatbox_8040818_reqBBS_draw_813E2AC();
    call_reqBBS_813E834((uintptr_t)gui);
    gui->SubsystemJumpTableOffset = 0x14;
    eToolkit.Unk200f3a0_Ptr->Unk_09 = 0x1B;
    gui->AnimationTimer0 = 6;

    S2009740 *gauge = eToolkit.Unk2009740_Ptr;
    gauge->Unk_00 = 0xF7;
    gauge->Unk_04 = 4;
    gauge->Unk_06 = 0x40;

    call_reqBBS_813E534_reqBBS_draw_813E2AC(gui);
    call_reqBBS_813E890(gui);
}

/* reqBBS_draw_813E2AC: thin adapter. r10 is always A_eToolkit; r11 is left by the callee wrappers.
 * The original's r0 = 0 result is in the clobber list, so it is not written here. */
Next reqBBS_draw_813E2AC(void) {
    reqbbs_draw_step(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E33C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_reqBBS_813E890_result_reqBBS_draw_813E33C;
/* register form: generated wrapper: reqBBS_813E890 has no typed C interface yet */
static inline call_reqBBS_813E890_result_reqBBS_draw_813E33C call_reqBBS_813E890_reqBBS_draw_813E33C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E890);
    return (call_reqBBS_813E890_result_reqBBS_draw_813E33C){ R5, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E534_result_reqBBS_draw_813E33C;
/* register form: generated wrapper: reqBBS_813E534 has no typed C interface yet */
static inline call_reqBBS_813E534_result_reqBBS_draw_813E33C call_reqBBS_813E534_reqBBS_draw_813E33C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E534);
    return (call_reqBBS_813E534_result_reqBBS_draw_813E33C){ R5, R10, R11 };
}

/* One frame of the BBS request screen at gui (r5).
 * Scrolls the panel and sprite records, counts the animation timer down, and
 * when it runs out moves the state to 4, resets the sprite to its closed
 * layout, and runs the handover routine. The draw routine always runs last. */
static void reqBBS_draw_frame(u32 gui) {
    ReqBBSGui *r5 = G(ReqBBSGui, gui);
    S2009740 *panel; S200F3A0 *sprite; u32 moved;
    s32 timer;
    call_reqBBS_813E890_result_reqBBS_draw_813E33C handover;

    /* Panel: byte +6 minus 8 (kept as 32-bit, as the original does), stored
     * back, then that value shifted right by 4 goes to byte +4. */
    panel = eToolkit.Unk2009740_Ptr;
    moved = (u32)panel->Unk_06 - 8;
    panel->Unk_06 = moved;
    panel->Unk_04 = moved >> 4;

    /* Sprite: byte +9 = 0x1B, then byte +7 += 8 and byte +6 -= 8. */
    sprite = eToolkit.Unk200f3a0_Ptr;
    sprite->Unk_09 = 0x1B;
    sprite->Unk_07 = (u32)sprite->Unk_07 + 8;
    sprite->Unk_06 = (u32)sprite->Unk_06 - 8;

    /* Count the animation timer down by one. */
    timer = r5->AnimationTimer0 - 1;
    r5->AnimationTimer0 = timer;

    /* Timer expired (signed result <= 0): advance the state and reset the sprite. */
    if (timer <= 0) {
        r5->SubsystemJumpTableOffset = 4;
        handover = call_reqBBS_813E890_reqBBS_draw_813E33C((u32)(uintptr_t)r5);
        r5 = G(ReqBBSGui, handover.r5);

        /* The original sets r7 to the toolkit (r10) before this call, and the
         * sprite record is read through that pointer. The wrapper cannot set
         * guest r7, so use the toolkit directly rather than the callee's r7. */
        sprite = eToolkit.Unk200f3a0_Ptr;
        sprite->Unk_09 = 0x3F;
        sprite->Unk_0a = 0x3F;
        sprite->Unk_03 = 0xFF;
        sprite->Unk_02 = 0;
        sprite->Unk_07 = 0xFF;
        sprite->Unk_06 = 0;
    }

    /* Always finish by drawing the request layer. Its wrapper leaves r10 and r11. */
    call_reqBBS_813E534_reqBBS_draw_813E33C((u32)(uintptr_t)r5);
}

/* Thin adapter: r5 is the GUI state. r10 is always A_eToolkit and is not passed on.
 * r10 and r11 are left by the call_reqBBS_813E534_reqBBS_draw_813E33C wrapper. */
Next reqBBS_draw_813E33C(void) {
    reqBBS_draw_frame(R5);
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

void reqBBS_update_and_queue(u32 bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline void call_reqBBS_813E534_reqBBS_draw_813E398(ReqBBSGui *bbs) {
    reqBBS_update_and_queue((u32)(uintptr_t)bbs);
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
    draw_ctrl->Unk_09 = BBS_DRAW_CTRL_BYTE09_VALUE;
    draw_ctrl->Unk_0a = BBS_DRAW_CTRL_BYTE0A_VALUE;
    draw_ctrl->Unk_03 = 0;
    draw_ctrl->Unk_02 = BBS_DRAW_CTRL_BYTE02_VALUE;
    draw_ctrl->Unk_07 = BBS_DRAW_CTRL_BYTE07_VALUE;
    draw_ctrl->Unk_06 = BBS_DRAW_CTRL_BYTE06_VALUE;
}

/* Set up the BBS draw request. If a screen fade is running, also reset the
 * fade control block and mark the request state before the final set-up. */
static void request_bbs_draw(ReqBBSGui *state_ptr) {
    set_bbs_draw_fields();
    if (!call_IsScreenFadeActive_reqBBS_draw_813E398()) {
        S2009740 *fade_ctrl = eToolkit.Unk2009740_Ptr;
        fade_ctrl->Unk_00 = FADE_CTRL_BYTE00_RESET_VALUE;
        fade_ctrl->Unk_04 = 0;
        fade_ctrl->Unk_06 = 0;
        state_ptr->SubsystemJumpTableOffset = REQBBS_SUBSYS_STATE_AFTER_FADE;
        set_bbs_draw_fields();
    }
    call_reqBBS_813E534_reqBBS_draw_813E398(state_ptr);
}

/* reqBBS_draw_813E398(r5 = state pointer) -> r10 r11 (set by the callee) */
Next reqBBS_draw_813E398(void) {
    request_bbs_draw(G(ReqBBSGui, R5));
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

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E534_result_reqBBS_draw_813E3F4;
/* register form: generated wrapper: reqBBS_813E534 has no typed C interface yet */
static inline call_reqBBS_813E534_result_reqBBS_draw_813E3F4 call_reqBBS_813E534_reqBBS_draw_813E3F4(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813E534);
    return (call_reqBBS_813E534_result_reqBBS_draw_813E3F4){ R5, R10, R11 };
}

/* Writes the BBS draw parameters into the toolkit's BBS draw block. */
static void set_bbs_draw_params(void) {
    S200F3A0 *bbsDraw = eToolkit.Unk200f3a0_Ptr;
    bbsDraw->Unk_09 = 0x1A;
    bbsDraw->Unk_0a = 0x36;
    bbsDraw->Unk_03 = 0;
    bbsDraw->Unk_02 = 0xFF;
    bbsDraw->Unk_07 = 0x50;
    bbsDraw->Unk_06 = 0x50;
}

/* While a screen fade is running, also set up the fade state block and
 * mark the request as done (0x1C) before the BBS request runs.
 * Returns r11 from reqBBS_813E534. */
static u32 request_bbs_draw_reqBBS_draw_813E3F4(ReqBBSGui *requestState) {
    set_bbs_draw_params();

    /* IsScreenFadeActive: Z set when no fade is active */
    if (!call_IsScreenFadeActive_reqBBS_draw_813E3F4()) {
        S2009740 *fadeState = eToolkit.Unk2009740_Ptr;
        fadeState->Unk_00 = 0xF7;
        fadeState->Unk_04 = 0;
        fadeState->Unk_06 = 0;
        requestState->SubsystemJumpTableOffset = 0x1C;
        set_bbs_draw_params();
    }

    return call_reqBBS_813E534_reqBBS_draw_813E3F4(requestState).r11;
}

/* reqBBS_draw_813E3F4(r5 = request state) -> r11; r10 (toolkit) is unchanged. */
Next reqBBS_draw_813E3F4(void) {
    R11 = request_bbs_draw_reqBBS_draw_813E3F4(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E450 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; OverworldNPCObject *r5; u32 r6, r7; } call_chatbox_runScript_result_reqBBS_draw_813E450;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_reqBBS_draw_813E450 call_chatbox_runScript_reqBBS_draw_813E450(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_reqBBS_draw_813E450){ R4, G(OverworldNPCObject, R5), R6, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_drawHeaderText_result_reqBBS_draw_813E450;
/* register form: generated wrapper: reqBBS_drawHeaderText has no typed C interface yet */
static inline call_reqBBS_drawHeaderText_result_reqBBS_draw_813E450 call_reqBBS_drawHeaderText_reqBBS_draw_813E450(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_drawHeaderText);
    return (call_reqBBS_drawHeaderText_result_reqBBS_draw_813E450){ R5, R10, R11 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E534_result_reqBBS_draw_813E450;
/* register form: generated wrapper: reqBBS_813E534 has no typed C interface yet */
static inline call_reqBBS_813E534_result_reqBBS_draw_813E450 call_reqBBS_813E534_reqBBS_draw_813E450(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E534);
    return (call_reqBBS_813E534_result_reqBBS_draw_813E450){ R5, R10, R11 };
}

/* Per-frame update for the request BBS screen (reqBBS_draw_813E450).
 * Advances two toolkit counters, counts down the request timer at +8, and
 * when the timer runs out, shows the text script and header before the tail
 * (reqBBS_813E534). r10/r11 are left by the final callee, so the adapter
 * does not set them. */
static void reqBBS_draw_frame_reqBBS_draw_813E450(u32 request) {
    /* Render info: write the 0x5F40 word. */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl = 0x5F40;

    /* First counter: add 8, then store a copy of the sum shifted down by 4. */
    S2009740 *counterPtr = eToolkit.Unk2009740_Ptr;
    u32 advanced = counterPtr->Unk_06 + 8;
    counterPtr->Unk_06 = advanced;
    counterPtr->Unk_04 = advanced >> 4;

    /* Second block: subtract 8 from byte +7 and add 8 to byte +6. */
    S200F3A0 *blockPtr = eToolkit.Unk200f3a0_Ptr;
    blockPtr->Unk_07 = blockPtr->Unk_07 - 8;
    blockPtr->Unk_06 = blockPtr->Unk_06 + 8;

    /* Request timer: count down; the script runs only when it reaches zero or below. */
    s32 timeLeft = (s32)LD8(request + 8) - 1;
    ST8(request + 8, timeLeft);
    if (timeLeft <= 0) {
        /* Script index is 1 when the halfword at +0x1E is zero, else 0. */
        u32 scriptIdx = (LD16(request + 0x1E) == 0) ? 1 : 0;
        call_chatbox_runScript_result_reqBBS_draw_813E450 script =
            call_chatbox_runScript_reqBBS_draw_813E450(A_reqBBS_eTextScript, scriptIdx);
        request = (u32)(uintptr_t)script.r5;

        call_reqBBS_drawHeaderText_result_reqBBS_draw_813E450 header = call_reqBBS_drawHeaderText_reqBBS_draw_813E450(request);
        request = header.r5;

        ST8(request, 0x20);
    }

    /* Common tail: this call leaves r10 and r11 as the function's outputs. */
    call_reqBBS_813E534_reqBBS_draw_813E450(request);
}

Next reqBBS_draw_813E450(void) {
    reqBBS_draw_frame_reqBBS_draw_813E450(R5);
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

typedef struct { u32 r2, r5; } call_chatbox_8040818_result_reqBBS_draw_813E4AC;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_reqBBS_draw_813E4AC call_chatbox_8040818_reqBBS_draw_813E4AC(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_reqBBS_draw_813E4AC){ R2, R5 };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool v; } call_SetScreenFade_result_reqBBS_draw_813E4AC;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_draw_813E4AC call_SetScreenFade_reqBBS_draw_813E4AC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_draw_813E4AC){ R2, R3, G(SubMenu, R5), OVERFLOW_FLAG() };
}

void reqBBS_update_and_queue(u32 bbs);
/* generated wrapper: reqBBS_813E534 calls its typed function reqBBS_update_and_queue directly (C values, no guest registers) */
static inline void call_reqBBS_813E534_reqBBS_draw_813E4AC(SubMenu *bbs) {
    reqBBS_update_and_queue((u32)(uintptr_t)bbs);
}

/* Body of reqBBS_draw_813E4AC. r5 (the request block) is passed in and may be
 * replaced by the r5 that the chatbox and fade calls return, as the original
 * reuses r5 after those calls. */
static void reqBBS_draw_step_reqBBS_draw_813E4AC(u32 req) {
    /* Advance the progress byte in the toolkit's state block until it reaches 0x40. */
    S2009740 *state = eToolkit.Unk2009740_Ptr;
    u8 progress = state->Unk_06;

    if (progress < 0x40) {
        progress += 8;
        state->Unk_06 = progress;
        state->Unk_04 = progress >> 4;
        eToolkit.Unk200f3a0_Ptr->Unk_09 = 0x1B;
    }

    /* Run the chatbox step only when the mask check does not set Z. */
    if (!call_chatbox_mask_eFlags2009F38_reqBBS_draw_813E4AC(8)) {
        req = call_chatbox_8040818_reqBBS_draw_813E4AC().r5;
        ST8(req, 0x24);
        eToolkit.Unk200f3a0_Ptr->Unk_09 = 0x1F;
        ST8(req + 8, 5);
        req = (u32)(uintptr_t)call_SetScreenFade_reqBBS_draw_813E4AC(0x10, 8).r5;
    }

    /* Always hand the request block to the next stage. */
    call_reqBBS_813E534_reqBBS_draw_813E4AC(G(SubMenu, req));
}

/* reqBBS_draw_813E4AC: r5 -> (r10, r11 left by reqBBS_813E534) */
Next reqBBS_draw_813E4AC(void) {
    reqBBS_draw_step_reqBBS_draw_813E4AC(R5);
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_813E4F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; SubMenu *r5; bool v; } call_SetScreenFade_result_reqBBS_draw_813E4F4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_draw_813E4F4 call_SetScreenFade_reqBBS_draw_813E4F4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_draw_813E4F4){ R2, R3, G(SubMenu, R5), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r7; } call_reqBBS_813E890_result_reqBBS_draw_813E4F4;
/* register form: generated wrapper: reqBBS_813E890 has no typed C interface yet */
static inline call_reqBBS_813E890_result_reqBBS_draw_813E4F4 call_reqBBS_813E890_reqBBS_draw_813E4F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E890);
    return (call_reqBBS_813E890_result_reqBBS_draw_813E4F4){ R5, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E534_result_reqBBS_draw_813E4F4;
/* register form: generated wrapper: reqBBS_813E534 has no typed C interface yet */
static inline call_reqBBS_813E534_result_reqBBS_draw_813E4F4 call_reqBBS_813E534_reqBBS_draw_813E4F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813E534);
    return (call_reqBBS_813E534_result_reqBBS_draw_813E4F4){ R5, R10, R11 };
}

/* reqBBS_draw_813E4F4: per-frame step of the BBS request.
 * Moves the toolkit's draw window (byte +7 up by 8, byte +6 down by 8), counts the
 * object's timer (byte +8) down, and once it reaches zero either starts the screen
 * fade (if the halfword at +0x1E is clear) or switches the object to state 4 and
 * runs the state-4 update. Finally it runs the common draw update.
 * Outputs (r10, r11) are left by the last callee. */
static void reqBBS_draw_frame_reqBBS_draw_813E4F4(u32 obj) {
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;

    /* Scroll the draw window by 8 units in opposite directions. */
    window->Unk_07 = window->Unk_07 + 8;
    window->Unk_06 = window->Unk_06 - 8;

    /* Count the timer down; act only once it is no longer positive. */
    s32 timer = (s32)LD8(obj + 8) - 1;
    ST8(obj + 8, timer);
    if (timer <= 0) {
        if (LD16(obj + 0x1E) == 0) {
            /* Nothing pending: start the screen fade and move to state 8. */
            obj = (u32)(uintptr_t)call_SetScreenFade_reqBBS_draw_813E4F4(0xC, 0x10).r5;
            ST8(obj, 8);
        } else {
            /* Something pending: move to state 4 and run its update. */
            ST8(obj, 4);
            obj = call_reqBBS_813E890_reqBBS_draw_813E4F4(obj).r5;
        }
    }

    /* Common draw update. */
    call_reqBBS_813E534_reqBBS_draw_813E4F4(obj);
}

/* Thin adapter: reads r5 and hands it to the typed function. */
Next reqBBS_draw_813E4F4(void) {
    reqBBS_draw_frame_reqBBS_draw_813E4F4(R5);
    RETURN_TO_CALLER();
}

/* ── reqBBS_813E534 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_reqBBS_813E534;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_reqBBS_813E534 call_entity_runAllUpdateHandlers_80465BC_reqBBS_813E534(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_reqBBS_813E534){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_reqBBS_813E534;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_reqBBS_813E534 call_battle_updateEStructSprites_80465F8_reqBBS_813E534(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_reqBBS_813E534){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813E8CC_result;
/* register form: generated wrapper: reqBBS_813E8CC has no typed C interface yet */
static inline call_reqBBS_813E8CC_result call_reqBBS_813E8CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(reqBBS_813E8CC);
    return (call_reqBBS_813E8CC_result){ R5, R10, R11 };
}

typedef struct { u32 r5; } call_reqBBS_drawRequestBBS_result;
/* register form: generated wrapper: reqBBS_drawRequestBBS has no typed C interface yet */
static inline call_reqBBS_drawRequestBBS_result call_reqBBS_drawRequestBBS(void) {
    GUEST_CALL(reqBBS_drawRequestBBS);
    return (call_reqBBS_drawRequestBBS_result){ R5 };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_static_813EA94_result;
/* register form: generated wrapper: reqBBS_static_813EA94 has no typed C interface yet */
static inline call_reqBBS_static_813EA94_result call_reqBBS_static_813EA94(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_static_813EA94);
    return (call_reqBBS_static_813EA94_result){ G(ReqBBSGui, R5) };
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_object_computeAndQueueOamEntry_811FA98_result_reqBBS_813E534;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result_reqBBS_813E534 call_object_computeAndQueueOamEntry_811FA98_reqBBS_813E534(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result_reqBBS_813E534){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Toolkit state byte (+7 of the pointer at oToolkit_Unk200f3a0_Ptr): 0x50, 0xFF or 0
 * means the request-BBS slot is armed. */
static bool bbs_toolkit_state_is_armed(void) {
    S200F3A0 *state_ptr = eToolkit.Unk200f3a0_Ptr;
    u8 state = state_ptr->Unk_07;
    return state == 0x50 || state == 0xFF || state == 0;
}

/* Arm the slot unless its byte at +0 is 0x10. The original writes the byte at +9
 * back to itself here, so that write is kept. */
static void bbs_arm_slot(ReqBBSGui *bbs) {
    if (bbs->SubsystemJumpTableOffset == 0x10)
        return;
    bbs->AnimationTimer1 = bbs->AnimationTimer1;
}

/* Refresh the request-BBS object at bbs, draw it, and queue its OAM entry.
 * Each callee may return a different r5, so the returned r5 is used afterwards. */
void reqBBS_update_and_queue(u32 bbs) {
    bbs = call_entity_runAllUpdateHandlers_80465BC_reqBBS_813E534().r5;
    bbs = call_battle_updateEStructSprites_80465F8_reqBBS_813E534().r5;
    bbs = call_reqBBS_813E8CC(LD16(bbs + 0x24), bbs).r5;
    bbs = call_reqBBS_drawRequestBBS().r5;

    bool active = LD16(bbs + 0x1E) != 0 && LD8(bbs) != 0x18;
    if (active && bbs_toolkit_state_is_armed())
        bbs_arm_slot(G(ReqBBSGui, bbs));

    bbs = (u32)(uintptr_t)call_reqBBS_static_813EA94(bbs).r5;

    /* attr0 = 0x00E40010 (mov/lsl/orr), attr1 = 0x20002, r4 = 8, r6 = 0xC000, r7 = 0x7C */
    call_object_computeAndQueueOamEntry_811FA98_reqBBS_813E534(0x00E40010, 0x20002,
                                                LD16(bbs + 0x1E), LD16(bbs + 0x24),
                                                8, 0xC000, 0x7C);
}

/* reqBBS_813E534: pop {r5,pc} restores r5, so the adapter returns the entry value. */
Next reqBBS_813E534(void) {
    u32 entry_r5 = R5;
    reqBBS_update_and_queue(entry_r5);
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_uncomp_813E5A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_reqBBS_uncomp_813E5A0(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* Decompress the three graphics blobs for the BBS set selected by the request's set index.
 * The table at off_813E04C has 8-byte entries: { source for buffer A, source for buffer B }.
 * The request structure is not modified here, so the caller's register is left as it was. */
static void decompress_bbs_set(Rec_decompress_bbs_set_r5 *request) {
    u32 set_index = request->unk_04;
    const Rec_off_813E04C *entry = &off_813E04C[set_index];

    call_SWI_LZ77UnCompReadNormalWrite8bit_reqBBS_uncomp_813E5A0(entry->unk_00, A_unk_2025A00);
    call_SWI_LZ77UnCompReadNormalWrite8bit_reqBBS_uncomp_813E5A0(entry->unk_04, A_unk_2029A00);
    call_SWI_LZ77UnCompReadNormalWrite8bit_reqBBS_uncomp_813E5A0(A_CompText87EE1AC, A_unk_2033A00);
}

Next reqBBS_uncomp_813E5A0(void) {
    decompress_bbs_set(G(Rec_decompress_bbs_set_r5, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_addBBSMessage_813e5dc ── */
/* BBS (bulletin-board) message bookkeeping: event-flag ids and RAM tables
 * used by reqBBS_addBBSMessage. */
#define BBS_FLAG_FIRST      0x17A0         /* event-flag id of BBS message 0 */
#define BBS_FLAG_SECOND     0x19A0         /* second flag range also marked when adding */
#define BBS_FLAG_VALUE      2              /* value both flags are set to */
#define BBS_BOARD_CAPACITY  64             /* message numbers logged per board */
#define BBS_MESSAGE_LOG     byte_2001400 /* per board: 64 logged message numbers */
#define BBS_WRITE_INDEX     A_BBSMessageCounts  /* per board: u32 index of the next free log slot */

/* The registers the original leaves behind for its caller. */

/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag(u32 flag, u32 value) {
    /* register form: the original pushes its caller's r3/r7 and pops them at
     * the end, so both must survive this guest call; SetEventFlag may clobber
     * the caller-saved r3, which plain typed C cannot express. */
    u32 keepR3 = R3;
    u32 keepR7 = R7;
    R0 = flag;
    R1 = value;
    GUEST_CALL(SetEventFlag);
    R3 = keepR3;
    R7 = keepR7;
}

/* Add the message identified by event flag `flag`
 * (BBS_FLAG_FIRST + board * 64 + number on that board) to its board:
 * mark it in both flag ranges, then append its number to the board's log
 * and bump the board's write index. */
BbsAddResult add_bbs_message(u32 flag) {
    u32 message = flag - BBS_FLAG_FIRST;   /* message number over all boards */

    set_event_flag(flag, BBS_FLAG_VALUE);
    set_event_flag(BBS_FLAG_SECOND + message, BBS_FLAG_VALUE);

    u32 board = message / BBS_BOARD_CAPACITY;
    u32 number = message % BBS_BOARD_CAPACITY;

    u8 *boardLog = &BBS_MESSAGE_LOG[board * BBS_BOARD_CAPACITY]; /* this board's log */
    u32 *boardIndex = &BBSMessageCounts[board];                /* its u32 write index */

    u32 nextSlot = *boardIndex;
    boardLog[nextSlot] = number;   /* log the message number */
    *boardIndex = nextSlot + 1;     /* one log slot used up */

    BbsAddResult result;
    result.writeIndex = nextSlot + 1;
    result.indexTable = BBS_WRITE_INDEX;
    result.messageLog = (u32)(uintptr_t)boardLog;
    return result;
}

/* reqBBS_addBBSMessage_813e5dc(r0 = event flag of the message) -> r0 r1 r2.
 * r3 and r7 come back unchanged (the original pushed/popped them; the helper
 * shields them around the guest calls) and lr stays as the last SetEventFlag
 * call left it, exactly as in the original. */
Next reqBBS_addBBSMessage_813e5dc(void) {
    BbsAddResult result = add_bbs_message(R0);
    R0 = result.writeIndex;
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

enum {
    BBS_WORK_BUFFER_SIZE = 0x200,
    BBS_SLOT_UNUSED = 0x40
};

/* Mark every board slot as unused and clear the BBS message counts and work data. */
static void reset_bbs_buffers(void) {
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

/* Clear the BBS data for one message slot: a 64-byte buffer, plus the
 * per-slot message count word and the word at unk_2000FF0. */
static void clear_bbs_message_slot(u32 slot) {
    call_ByteFill_reqBBS_dead_813E634(&byte_2001400[(slot << 6)], 0x40, 0x40);
    call_ZeroFillByWord_reqBBS_dead_813E634(A_BBSMessageCounts + slot * 4, 4);
    call_ZeroFillByWord_reqBBS_dead_813E634(A_unk_2000FF0 + slot * 4, 4);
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
#define BBS_MESSAGE_GROUPS          6
#define BBS_MESSAGES_PER_GROUP      31

/* Queue every BBS message: for each group, request its base ID plus each
 * offset in that group. The table is re-read on every request, as the
 * original does. Returns the last ID requested. */
static u32 queue_bbs_message_table(void) {
    u32 *table = byte_813E68C;
    u32 last_id = 0;

    for (u32 group = 0; group < BBS_MESSAGE_GROUPS; group++) {
        for (u32 offset = 0; offset < BBS_MESSAGES_PER_GROUP; offset++) {
            last_id = table[group] + offset;
            call_reqBBS_addBBSMessage_813e5dc_reqBBS_813E660(last_id);
        }
    }
    return last_id;
}

/* reqBBS_813E660: queue all BBS messages.
 * Outputs: r0 = last ID requested, r1 = BBS_MESSAGE_GROUPS, r2 = BBS_MESSAGES_PER_GROUP,
 * r3 = message table address; flags as the final CMP r1, #6 (Z set). */
Next reqBBS_813E660(void) {
    R0 = queue_bbs_message_table();
    R1 = BBS_MESSAGE_GROUPS;
    R2 = BBS_MESSAGES_PER_GROUP;
    R3 = A_byte_813E68C;
    SET_FLAGS_CMP(R1, 6);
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

typedef struct { u32 r2, r3, r4; Rec_load_bbs_board_vram_board_r5 *r5; u32 r6, r7; } call_decompAndCopyData_result_reqBBS_vram_813E6D0;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_reqBBS_vram_813E6D0 call_decompAndCopyData_reqBBS_vram_813E6D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_reqBBS_vram_813E6D0){ R2, R3, R4, G(Rec_load_bbs_board_vram_board_r5, R5), R6, R7 };
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_reqBBS_vram_813E6D0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

/* Loads the BBS board's graphics and palettes into VRAM and palette RAM.
 * Returns r5 unchanged (the original pops it back from the stack). */
static u32 load_bbs_board_vram(u32 entry_r5) {
    call_zeroFillVRAM_reqBBS_vram_813E6D0();
    call_ZeroFill_byte_3001960_reqBBS_vram_813E6D0();

    /* The decompression call leaves its own r5 result behind, and the
     * board-variant byte is read from that value, not from the entry r5. */
    Rec_load_bbs_board_vram_board_r5 *board_r5 = call_decompAndCopyData_reqBBS_vram_813E6D0(A_byte_813E6FC).r5;

    /* The board variant (byte at [r5 + 4]) selects one of five data blocks. */
    u32 variant = board_r5->unk_04;
    u32 variant_data = off_813E758[variant];
    call_decompAndCopyData_reqBBS_vram_813E6D0(variant_data);

    call_ZeroFillGFX30025c0_reqBBS_vram_813E6D0();
    call_battle_resetEStructRecords_8046664();
    return entry_r5;
}

/* reqBBS_vram_813E6D0: inputs r5 r10 lr, outputs r5 */
Next reqBBS_vram_813E6D0(void) {
    R5 = load_bbs_board_vram(R5);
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

/* Rebuild the request-board entry list: fill the ID table with 0x2F (empty),
 * copy the new request IDs into it (back to front), then count how many of
 * the 0x30 request flags are set and store that count in the GUI struct.
 * r5 (the GUI struct pointer) is returned unchanged. */
ReqBBSGui *reqBBS_rebuild_request_entries(ReqBBSGui *gui) {
    Rec_reqBBS_rebuild_request_entries_textPtrs *textPtrs; u8 *idList; u32 flagBase, entry;
    s32 idx;
    u32 flagCount;
    u32 i;

    call_ByteFill_reqBBS_813E834(reqBBS_eRequestEntriesIDs, 0x30, 0x2F);

    textPtrs = G(Rec_reqBBS_rebuild_request_entries_textPtrs, gui->TwoTextRelatedPointers);                /* reqBBS_textualPointers */
    idx = LD32(textPtrs->unk_10);     /* number of new requests */
    gui->TotalNewRequests = idx;                      /* totalNewRequests */
    idList = G(u8, textPtrs->unk_18);
    entry = A_reqBBS_eRequestEntriesIDs;

    /* Copy IDs from the list, last to first, into consecutive table slots. */
    for (;;) {
        u32 id;
        idx--;
        if (idx < 0)
            break;
        id = idList[idx];
        ST8(entry, id);
        if (gui->SubsystemJumpTableOffset == 0)
            call_reqBBS_813ED60(id, gui, entry);
        entry++;
    }

    /* Count the request event flags that are set. */
    flagBase = LD32(gui->TwoTextRelatedPointers + 0xC);
    flagCount = 0;
    if (gui->TotalNewRequests != 0) {
        for (i = 0; i < 0x30; i++) {
            if (!call_TestEventFlag_reqBBS_813E834(i + flagBase))
                flagCount++;
        }
    }
    gui->NumNewRequests = flagCount;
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
typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_reqBBS_813E890;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_reqBBS_813E890 call_CopyBackgroundTiles_reqBBS_813E890(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_reqBBS_813E890){ R6, R7 };
}

typedef struct { u32 r1, r2; bool c, v; } call_call_sub_3005EBA_result_reqBBS_813E890;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_reqBBS_813E890 call_call_sub_3005EBA_reqBBS_813E890(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_reqBBS_813E890){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Loads the BBS background: one tile block from the BBS tile list, a second
 * layer whose tile list is reached through the object, and then the
 * sub_3005EBA setup pass. `object` is the caller's r5 on entry. */
static void load_bbs_background(ReqBBSGui *object) {
    /* Main layer: 0x17 x 0x10 tiles from the BBS tile list, block 2. */
    call_CopyBackgroundTiles_reqBBS_813E890(5, 3, 2, A_tileIds_813DBE4, 0x17, 0x10);

    /* Second layer: tile list at *(object + 0x28) + 0x1C, block 1,
     * 0x1E x 0x14 tiles from the origin. Read after the first copy. */
    u32 layer_tiles = LD32(object->TwoTextRelatedPointers + 0x1C);
    call_CopyBackgroundTiles_reqBBS_813E890(0, 0, 1, layer_tiles, 0x1E, 0x14);

    /* Block 3 setup over the same 0x1E x 0x14 area. */
    call_call_sub_3005EBA_reqBBS_813E890(0, 0, 3, 0, 0x1E, 0x14);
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
typedef struct { u32 r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_reqBBS_813E8CC;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_reqBBS_813E8CC call_renderTextGfx_8045F8C_reqBBS_813E8CC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_reqBBS_813E8CC){ R8, R9, R10, R11, R12 };
}

/* Draws the eight text lines of a request's entry list. Each line goes
 * 0x800 bytes further into the decomp buffer and VRAM than the last.
 * entry_index: offset added to A_reqBBS_eRequestEntriesIDs to pick the ID list.
 * requester: object whose +0x28 field points to the text source pointer. */
static void reqBBS_draw_entry_lines(u32 entry_index, Rec_reqBBS_draw_entry_lines_requester *requester) {
    u8 *entry_ids = &reqBBS_eRequestEntriesIDs[entry_index];
    u32 text_source = *requester->unk_28;
    u32 dst = A_eDecompBuffer2013A00;
    u32 vram_dst = 0x6004000;
    u32 font_tiles = A_textFontGlyphTiles_86A5D60;

    for (u32 line = 0; line < 8; line++) {
        u32 glyph = entry_ids[line];
        call_renderTextGfx_8045F8C_reqBBS_813E8CC(text_source, glyph, dst, vram_dst,
                                   0x17, 1, font_tiles, 0);
        dst += 0x800;
        vram_dst += 0x800;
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

/* Request-block fields used by the dead-state tile fill. */
#define REQ_ENTRY_OFFSET      0x24  /* halfword: offset into the entry-ID table */
#define REQ_OWNER             0x28  /* word: pointer to the owning block */
#define OWNER_FLAG_BASE       0x0C  /* word: base event-flag number for the entries */

#define DEAD_TILE_HALFWORDS   0x40  /* size of the tile buffer that is cleared */
#define DEAD_SLOT_COUNT       8     /* one slot per entry ID */
#define FRAME_INDEX_MASK      0x1F  /* low 5 bits of the current frame halfword */

/* Table row for the toolkit's current frame. */
static u32 current_frame_index(void) {
    return LD16(eToolkit.CurFramePtr) & FRAME_INDEX_MASK;
}

/* Write the two tile words for one slot, chosen by the current frame.
 * Each slot owns 8 bytes of the tile buffer. */
static void write_slot_tiles(u32 slot) {
    u32 frame_offset = current_frame_index() * 4;  /* 4-byte table entries */
    u32 dest = A_eTileIds2018A04 + slot * 8;
    ST32(dest, byte_813E990[frame_offset / sizeof(*byte_813E990)]);
    ST32(dest + 4, byte_813EA10[frame_offset / sizeof(*byte_813EA10)]);
}

/* Clear the tile buffer, then fill in each slot whose event flag is set.
 * The original's r3 pointer from the fill is never read, so it is not kept. */
static void fill_dead_request_tiles(Rec_fill_dead_request_tiles_request *request) {
    call_ZeroFillByHalfword(A_eTileIds2018A04, DEAD_TILE_HALFWORDS);

    u8 *entry_ids = &reqBBS_eRequestEntriesIDs[(u32)request->unk_24];
    u32 flag_base = request->unk_28->unk_0C;

    for (u32 slot = 0; slot < DEAD_SLOT_COUNT; slot++) {
        u32 event_flag = (u32)entry_ids[slot] + flag_base;
        /* TestEventFlag: Z clear when the flag is set */
        if (!call_TestEventFlag_reqBBS_dead_813E910(event_flag))
            write_slot_tiles(slot);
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

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_reqBBS_static_813EA94(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_reqBBS_static_813EA94(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

/* Draws the eight request rows of the reqBBS page. Each row j gets a 2x2 tile
 * block at tile row 2*j+3. The row's event flag (from the page's entry table plus
 * a per-GUI base) decides whether it is drawn with the frame's tile set or the
 * blank set. A footer block is drawn last. Returns gui unchanged. */
static ReqBBSGui *reqBBS_draw_tiles(ReqBBSGui *gui) {
    u16 page_pos = gui->PagePos;
    /* Frame counter selects one of 32 tile sets (4 bytes each). */
    u32 frame_index = (LD16(eToolkit.CurFramePtr) & 0x1F) << 2;

    for (u32 j = 0; j < 8; j++) {
        Rec_reqBBS_draw_tiles_text_ptrs *text_ptrs = G(Rec_reqBBS_draw_tiles_text_ptrs, gui->TwoTextRelatedPointers);           /* reqBBS_GUI.reqBBS_textualPointers */
        u32 flag_base = text_ptrs->unk_0C;
        u32 flag = LD8(A_reqBBS_eRequestEntriesIDs + page_pos + j) + flag_base;
        u32 row = 2 * j + 3;

        if (!call_TestEventFlag_reqBBS_static_813EA94(flag)) {          /* flag set: draw the frame's tiles */
            call_CopyBackgroundTiles_reqBBS_static_813EA94(2, row, 2, off_813EB10[frame_index / sizeof(*off_813EB10)], 2, 2);
        } else {                                    /* flag clear: draw blank tiles */
            call_call_sub_3005EBA_reqBBS_static_813EA94(2, row, 2, 0, 2, 2);
        }
    }

    /* Footer block. */
    call_CopyBackgroundTiles_reqBBS_static_813EA94(0x13, 0, 2, off_813EB10[frame_index / sizeof(*off_813EB10)], 2, 2);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10; } call_reqBBS_static_813EC54_result;
/* register form: generated wrapper: reqBBS_static_813EC54 has no typed C interface yet */
static inline call_reqBBS_static_813EC54_result call_reqBBS_static_813EC54(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(reqBBS_static_813EC54);
    return (call_reqBBS_static_813EC54_result){ R10 };
}

typedef struct { u32 r10, r11; } call_reqBBS_static_813EC6C_result;
/* register form: generated wrapper: reqBBS_static_813EC6C has no typed C interface yet */
static inline call_reqBBS_static_813EC6C_result call_reqBBS_static_813EC6C(u32 r2, ReqBBSGui *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_static_813EC6C);
    return (call_reqBBS_static_813EC6C_result){ R10, R11 };
}

typedef struct { u32 r2, r3, r5, r7, r8, r9, r10, r12; bool v; } call_menu_adjustCursorOrValue_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result call_menu_adjustCursorOrValue_811F7F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result){ R2, R3, R5, R7, R8, R9, R10, R12, OVERFLOW_FLAG() };
}

/* Results of reqBBS_static_813EC10: the registers the original leaves behind.
 * r5 is always the entry value (the original pops it back), so it is returned unchanged. */
typedef struct {
    ReqBBSGui *r5;
    u32 r10;
    u32 r11;
} ReqBbsResult;

/* Handle joypad input for the BBS request screen.
 *   A (bit 1) held: request handler 813EC54.
 *   B (bit 0) held, and obj+0x1E nonzero: request handler 813EC6C.
 *   Otherwise, if obj+0x1E is nonzero and any of 0x3C0 is held on joypad+4:
 *     call the cursor/value menu adjuster with (held, 8, 0, 0) and store the
 *     joypad pointer's low byte at obj+0xB (the original's r7 at that store). */
static ReqBbsResult bbs_request_from_input(u32 request_arg, ReqBBSGui *obj, u32 r11_in) {
    ReqBbsResult out;
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;

    /* Default: nothing changes. r10 is always the toolkit. */
    out.r5 = obj;
    out.r10 = A_eToolkit;
    out.r11 = r11_in;

    if (pressed & 0x2) {
        out.r10 = call_reqBBS_static_813EC54(request_arg, (uintptr_t)obj).r10;
        return out;
    }

    /* obj+0x1E is a count/flag: nothing to do when it is zero. */
    if (obj->TotalNewRequests == 0)
        return out;

    if (pressed & 0x1) {
        call_reqBBS_static_813EC6C_result r = call_reqBBS_static_813EC6C(request_arg, obj);
        out.r10 = r.r10;
        out.r11 = r.r11;
        return out;
    }

    {
        u32 held = joypad->LowSensitivityHeld;
        call_menu_adjustCursorOrValue_811F7F8_result m;

        if ((held & 0x3C0) == 0)
            return out;

        m = call_menu_adjustCursorOrValue_811F7F8(held, 8, 0, 0, (uintptr_t)obj);
        obj->UnkState_0B = (uintptr_t)joypad;
        out.r10 = m.r10;
        return out;
    }
}

/* reqBBS_static_813EC10(r2, r5, r10, r11) -> r5, r10, r11
 * r4 and r7 are restored on return, as the original's push/pop does. */
Next reqBBS_static_813EC10(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    ReqBbsResult res = bbs_request_from_input(R2, G(ReqBBSGui, R5), R11);
    R5 = (u32)(uintptr_t)res.r5;
    R10 = res.r10;
    R11 = res.r11;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_813EC54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result_reqBBS_static_813EC54;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_static_813EC54 call_SetScreenFade_reqBBS_static_813EC54(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_static_813EC54){ R1, R2, R3, R5 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    REQBBS_CLOSE_FADE_MODE = 0xC,
    REQBBS_CLOSE_FADE_SPEED = 0x10,
    REQBBS_STATE_CLOSING = 8
};

/* Leave the request BBS: start the closing screen fade, switch the menu to
 * its closing state and play the cancel sound. */
static void reqbbs_begin_close(ReqBBSGui *menu_state_addr) {
    call_SetScreenFade_result_reqBBS_static_813EC54 fade =
        call_SetScreenFade_reqBBS_static_813EC54(REQBBS_CLOSE_FADE_MODE, REQBBS_CLOSE_FADE_SPEED);

    menu_state_addr->SubsystemJumpTableOffset = REQBBS_STATE_CLOSING;

    /* PlaySoundEffect also takes r2, as SetScreenFade left it */
    call_PlaySoundEffect(SOUND_UNSELECT_68, fade.r2);
}

/* reqBBS_static_813EC54(r5 = menu state); r10 is left as PlaySoundEffect leaves it */
Next reqBBS_static_813EC54(void) {
    reqbbs_begin_close(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_static_813EC6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7, r10; } call_PlaySoundEffect_result_reqBBS_static_813EC6C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_reqBBS_static_813EC6C call_PlaySoundEffect_reqBBS_static_813EC6C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_reqBBS_static_813EC6C){ R5, R6, R7, R10 };
}

typedef struct { u32 r4, r6, r7; } call_call_sub_3005EBA_result_reqBBS_static_813EC6C;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_reqBBS_static_813EC6C call_call_sub_3005EBA_reqBBS_static_813EC6C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_reqBBS_static_813EC6C){ R4, R6, R7 };
}

typedef struct { u32 r10, r11; } call_reqBBS_drawHeaderText_result_reqBBS_static_813EC6C;
/* register form: generated wrapper: reqBBS_drawHeaderText has no typed C interface yet */
static inline call_reqBBS_drawHeaderText_result_reqBBS_static_813EC6C call_reqBBS_drawHeaderText_reqBBS_static_813EC6C(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_drawHeaderText);
    return (call_reqBBS_drawHeaderText_result_reqBBS_static_813EC6C){ R10, R11 };
}

/* reqBBS_static_813EC6C: set up the static BBS header screen.
 * Writes the screen-state block the toolkit points at, plays the select sound,
 * queues the header text, then clears the header's cursor fields. */
static void reqBBS_static_setup(u32 r2, ReqBBSGui *r5) {
    /* Mark the screen state as static before loading the state pointer. */
    r5->SubsystemJumpTableOffset = 0x18;

    S200F3A0 *state = eToolkit.Unk200f3a0_Ptr;
    state->Unk_09 = 0x1B;
    state->Unk_0a = 0x36;
    state->Unk_03 = 0;
    state->Unk_02 = 0xFF;
    state->Unk_07 = 0x50;
    state->Unk_06 = 0x50;

    /* PlaySoundEffect can change r5, so continue with the value it returns. */
    r5 = G(ReqBBSGui, call_PlaySoundEffect_reqBBS_static_813EC6C(SOUND_SELECT_67, r2).r5);
    r5->AnimationTimer0 = 6;

    /* The original saves r5 around this call and restores it afterwards,
     * so the header draw below uses the same r5 as before the call. */
    call_call_sub_3005EBA_reqBBS_static_813EC6C(0, 0, 3, 0, 0x1E, 0x14);
    call_reqBBS_drawHeaderText_reqBBS_static_813EC6C(r5);

    /* Clear the header's cursor and scroll fields. */
    S2009740 *header = eToolkit.Unk2009740_Ptr;
    header->Unk_00 = 0xF7;
    header->Unk_04 = 0;
    header->Unk_06 = 0;
}

Next reqBBS_static_813EC6C(void) {
    reqBBS_static_setup(R2, G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_draw_chatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_reqBBS_draw_chatbox(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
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
static u32 draw_reqbbs_chatbox(u32 kept_r5) {
    call_CopyBackgroundTiles_reqBBS_draw_chatbox(CHATBOX_TILE_X, CHATBOX_TILE_Y, CHATBOX_TILE_BLOCK,
                             A_eTileIds2018A04,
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
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_reqBBS_dead_813ECD8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

/* Request the dead-state BBS tile load: sub_3005EBA with r0=3, r1=5, r2=1, r3=0,
 * r4=0x18, r5=0xA. The ldr into r3 is overwritten by the mov, so it has no effect. */
static void request_bbs_dead_tiles(void) {
    call_call_sub_3005EBA_reqBBS_dead_813ECD8(3, 5, 1, 0, 0x18, 0xA);
}

/* reqBBS_dead_813ECD8: no inputs used, no outputs.
 * The callee leaves r4 and r5 changed, and the original restores them with its
 * pop, so the adapter saves them on entry and writes them back before returning. */
Next reqBBS_dead_813ECD8(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    request_bbs_dead_tiles();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── dead_813ECF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_dead_813ECF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Copies the eTileIds2018A04 tile map into background tile block 1 at (j = 3, i = 5),
 * a 0x18 x 0xA region. Returns nothing. */
static void load_tile_map_block_1(void) {
    call_CopyBackgroundTiles_dead_813ECF4(3, 5, 1, A_eTileIds2018A04, 0x18, 0xA);
}

/* dead_813ECF4: no inputs or outputs. The wrapper overwrites r4 and r5 with its
 * arguments, but the original pushes and pops them, so restore both before returning. */
Next dead_813ECF4(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    load_tile_map_block_1();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_drawHeaderText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result_reqBBS_drawHeaderText;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_reqBBS_drawHeaderText call_renderTextGfx_8045F8C_reqBBS_drawHeaderText(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_reqBBS_drawHeaderText){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* reqBBS_drawHeaderText (0813ED0C): draws the header text for the currently selected request entry.
 * gui is the reqBBS GUI struct (r5). The text pointer comes from gui->textualPointers[0]. */
static void draw_header_text(ReqBBSGui *gui) {
    u16 page_pos = gui->PagePos;
    u16 cursor_pos = gui->CursorPos;
    u32 entry_index = page_pos + cursor_pos;

    u32 request_entry_id = reqBBS_eRequestEntriesIDs[entry_index];
    u32 text_ptr = LD32(gui->TwoTextRelatedPointers);   /* reqBBS_GUI.reqBBS_textualPointers, then its first entry */

    /* Render the text into VRAM at 0x6008400 with font 0x17 settings, in palette bank 1. */
    call_renderTextGfx_8045F8C_reqBBS_drawHeaderText(text_ptr,
                               request_entry_id,
                               A_byte_201B200,
                               0x6008400,
                               0x17,
                               1,
                               A_textFontGlyphTiles_86A5D60,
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
typedef struct { u32 result; bool carry, overflow; } call_QueueEightWordAlignedGFXTransfer_result_reqBBS_813ED40;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_reqBBS_813ED40 call_QueueEightWordAlignedGFXTransfer_reqBBS_813ED40(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_reqBBS_813ED40){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset into the BG tile ID blocks that receives the graphics, and the transfer size. */
#define BBS_TILE_BLOCK_OFFSET (6 << 6)
#define BBS_TRANSFER_SIZE     0x80

/* Queue the BBS graphics at byte_813DEC4 for transfer into the BG tile ID blocks. */
void queue_bbs_tile_transfer(void) {
    u32 tile_id_blocks = eToolkit.iBGTileIdBlocks_Ptr;

    call_QueueEightWordAlignedGFXTransfer_reqBBS_813ED40(A_byte_813DEC4,
                                          tile_id_blocks + BBS_TILE_BLOCK_OFFSET,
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

/* Places the cursor and page for the selected request entry.
 * entry_id is the entry's address in reqBBS_eRequestEntriesIDs (r7 on entry).
 * Only runs when the GUI has entries and the entry's event flag (flag_base + the
 * flag offset stored in the GUI's sub-object) is set. */
void reqbbs_update_cursor(ReqBBSGui *gui, u32 flag_base, u32 entry_id) {
    if (gui->TotalNewRequests == 0)
        return;

    u32 flag = flag_base + LD32(gui->TwoTextRelatedPointers + 0xC);
    if (call_TestEventFlag_reqBBS_813ED60(flag))     /* flag not set: leave the cursor alone */
        return;

    u32 row = entry_id - A_reqBBS_eRequestEntriesIDs;
    if ((s32)row >= REQBBS_CURSOR_MAX) {
        /* Past the visible window: pin the cursor and scroll the page. */
        u32 page = row - REQBBS_CURSOR_MAX;
        gui->CursorPos = REQBBS_CURSOR_MAX;
        gui->PagePos = page;
        gui->PagePosUpdate = page;
    } else {
        /* Inside the window: cursor follows the row, page stays at the top. */
        gui->CursorPos = row;
        gui->PagePos = 0;
        gui->PagePosUpdate = 0;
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
/* Up/Down on the request list: move the cursor within the visible rows, or scroll the page
 * when the cursor is already at the edge. Down stops once the last request is on screen. */
static void reqbbs_handle_list_input(Rec_reqbbs_handle_list_input_gui *gui) {
    u32 last_index = (u32)gui->unk_1E - 1;      /* reqBBS_GUI.totalNewRequests, minus one */
    u32 cursor = gui->CursorPos;
    u32 page = gui->PagePos;
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->LowSensitivityHeld;

    if (pressed & 0x40) {                       /* Up */
        if (cursor != 0) {
            gui->CursorPos = cursor - 1;
        } else if (page != 0) {
            gui->PagePos = page - 1;
        }
        return;
    }

    if (!(pressed & 0x80))                      /* not Down: nothing to do */
        return;

    /* Down */
    if (cursor != last_index && cursor != 7) {
        gui->CursorPos = cursor + 1;
        return;
    }
    /* Cursor is at the bottom row or the last request: scroll the page if more remain. */
    if (page + cursor != last_index)
        gui->PagePos = page + 1;
}

/* reqBBS_813ED98: 0813ED98-0813EDE4 THUMB, bn6f reqBBS.s:1632 */
Next reqBBS_813ED98(void) {
    reqbbs_handle_list_input(G(Rec_reqbbs_handle_list_input_gui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813EDE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_reqBBS_813EDE4;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_reqBBS_813EDE4 call_QueueEightWordAlignedGFXTransfer_reqBBS_813EDE4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_reqBBS_813EDE4){ R4, R5, R6, R7 };
}

typedef struct { bool c, v; } call_sprite_queueOamEntryThunk_802FE28_result_reqBBS_813EDE4;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_reqBBS_813EDE4 call_sprite_queueOamEntryThunk_802FE28_reqBBS_813EDE4(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_reqBBS_813EDE4){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Table of 8x8 VRAM bank indices, starting two bytes into the word at A_dword_813EE40. */
#define SEQ_BANK_TABLE        (A_dword_813EE40 + 2)
#define SEQ_VRAM_DEST         0x6017F80u
#define SEQ_BANK_SIZE         0x80u
#define SEQ_OAM_BASE_ATTR     0x40000000u
#define SEQ_OAM_SHAPE         0x30000u
#define SEQ_OAM_TILE_OFFSET   0x18u
#define SEQ_OAM_TILE_SCALE    0x10u
#define SEQ_OAM_ATTR1         0xC3FCu
#define SEQ_TABLE_END         0xFFu

/* r0..r3 as they were on entry. The original pushes and pops them around its calls. */
struct bbs_entry_regs {
    u32 r0, r1, r2, r3;
};

/* Streams the current bank of the object's graphics to VRAM, queues its OAM entry,
 * then advances the object's step index (wrapping to 1 at the table terminator).
 * Returns r0..r3 as they came in, since the original restores them on return. */
static struct bbs_entry_regs reqbbs_stream_and_queue(u32 entry_r0, u32 entry_r1,
                                                     u32 entry_r2, u32 entry_r3, ReqBBSGui *obj) {
    u32 step = obj->AnimationTimer1;
    u32 bank = LD8(SEQ_BANK_TABLE + step);
    call_QueueEightWordAlignedGFXTransfer_reqBBS_813EDE4(A_unk_201AA04 + (bank << 7), SEQ_VRAM_DEST, SEQ_BANK_SIZE);

    /* Re-read after the transfer, as the original does. */
    u32 tile = obj->CursorPos * SEQ_OAM_TILE_SCALE + SEQ_OAM_TILE_OFFSET;
    u32 attr0 = SEQ_OAM_SHAPE | tile;

    u32 next_step = obj->AnimationTimer1 + 1;
    if (LD8(SEQ_BANK_TABLE + next_step) == SEQ_TABLE_END)
        next_step = 1;
    obj->AnimationTimer1 = next_step;

    call_sprite_queueOamEntryThunk_802FE28_reqBBS_813EDE4(attr0 | SEQ_OAM_BASE_ATTR, SEQ_OAM_ATTR1, 0, 3);

    struct bbs_entry_regs entry = { entry_r0, entry_r1, entry_r2, entry_r3 };
    return entry;
}

/* reqBBS_813EDE4: r5 = object. No flag or result outputs; r0..r3 restored, r4..r7 untouched. */
Next reqBBS_813EDE4(void) {
    struct bbs_entry_regs regs = reqbbs_stream_and_queue(R0, R1, R2, R3, G(ReqBBSGui, R5));
    R0 = regs.r0;
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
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
    LSL_REG_MAX_SHIFT = 32,            /* shifts of this size or more yield 0 */
    TIMER_MASK_INIT = 0x3FFFFFFF,      /* mask before any timer bit is toggled */
    TIMER_BUCKET_BIT_BASE = 10,        /* timer bucket bits start here (10..14) */
    TIMER_REMAINDER_BIT_TOP = 9,       /* timer remainder bit is this minus the remainder */
    LEVEL_BUCKET_BIT_BASE = 25,        /* level bucket bits start here (25..29) */
    LEVEL_REMAINDER_BIT_TOP = 24       /* level remainder bit is this minus the remainder */
};

/* ARM LSL by register: only the low byte of the amount counts,
 * and a shift of 32 or more yields 0. */
u32 lsl_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= LSL_REG_MAX_SHIFT)
        return 0;
    return value << amount;
}

/* Thresholds for the timer buckets, highest first. The last bucket is 0,
 * so a search over this table always stops there. */
static const u32 timer_threshold[5] = { 0x28, 0x1E, 0x14, 0x0A, 0x00 };

/* Returns the index of the first threshold that value reaches (0..4). */
static u32 timer_bucket(u32 value) {
    u32 bucket = 0;
    while (value < timer_threshold[bucket])
        bucket++;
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

/* The sprite call overwrites the battle object pointer, so it is kept in a local
 * and restored before returning. */
Next reqBBS_813EE58(void) {
    u32 battle_object = R5;
    u32 mask = reqBBS_build_mask(G(Rec_reqBBS_build_mask_battle_object, battle_object));
    call_sprite_setUnk0x2c_reqBBS_813EE58(mask, G(ObjectHeader, A_eStructArr2008450));
    R5 = battle_object;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813EEF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result_reqBBS_813EEF4;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_reqBBS_813EEF4 call_renderTextGfx_8045F8C_reqBBS_813EEF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_reqBBS_813EEF4){ R2, R3, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Draw the text line for the object in r5 (its line index is at +4).
 * Each line id comes from a 5-entry table, read by index. */
#define BBS_TEXT_OBJ_INDEX_OFFSET 4
#define BBS_TEXT_VRAM_DEST        0x6003C00u
#define BBS_TEXT_WIDTH_CODE       0xCu
#define BBS_TEXT_LAYER            1u

static void request_bbs_text(Rec_request_bbs_text_obj *obj) {
    u32 line_index = obj->unk_04;
    u32 line_id = byte_813EF24[line_index];
    call_renderTextGfx_8045F8C_reqBBS_813EEF4(A_reqBBS_eTextScript, line_id, A_byte_201CA00,
                               BBS_TEXT_VRAM_DEST, BBS_TEXT_WIDTH_CODE,
                               BBS_TEXT_LAYER, A_dword_86B7AE0, 0);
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
typedef struct { u32 r1, r2, r3; } call_CopyBackgroundTiles_result_reqBBS_drawRequestBBS;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_reqBBS_drawRequestBBS call_CopyBackgroundTiles_reqBBS_drawRequestBBS(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_reqBBS_drawRequestBBS){ R1, R2, R3 };
}

/* Draw the request-list background tiles: a 12 x 2 block of tile IDs from
 * tileIds_813DF44 into 32x32 tile block 2 at (j=1, i=0).
 * The original pushes r4-r7 and pops them after the call, so the caller's
 * r4 and r5 are passed in and returned unchanged. */
typedef struct {
    u32 r4;
    u32 r5;
} request_bbs_saved_regs;

static request_bbs_saved_regs draw_request_bbs_tiles(u32 saved_r4, u32 saved_r5) {
    call_CopyBackgroundTiles_reqBBS_drawRequestBBS(1, 0, 2, A_tileIds_813DF44, 12, 2);
    request_bbs_saved_regs saved = { saved_r4, saved_r5 };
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
#define REQ_BBS_GUI_SIZE               0x2C  /* bytes zero-filled at the start of reqBBS_GUI */
#define REQ_BBS_GUI_UNK_04             0x04  /* holds the entry index */
#define REQ_BBS_GUI_NUM_POINTS         0x0D
#define REQ_BBS_GUI_TOTAL_POINTS_INDEX 0x0E
#define REQ_BBS_GUI_UNK_0F             0x0F
#define REQ_BBS_GUI_TEXTUAL_POINTERS   0x28  /* pointer to the current entry's text */
#define REQ_BBS_TEXTUAL_ENTRY_SIZE     0x2C  /* bytes per reqBBS_textualPointers entry */

/* Resets the request-BBS GUI for text entry `index`. The point-count bytes
 * survive the reset; everything else in the GUI block is cleared, then the
 * index is stored and the entry pointer is set to that entry's text.
 * Returns reqBBS_textualPointers, which the original leaves in r2. */
u32 reqBBS_reset_gui_for_entry(u32 index) {

    /* Keep the three point-count bytes across the clear. */
    u8 numPoints = eReqBBSGui.NumPoints;
    u8 totalPointsIndex = eReqBBSGui.TotalPointsIdx;
    u8 unk0F = eReqBBSGui.Unk_0F;

    call_ZeroFillByWord_reqBBS_init_s_2005780(A_eReqBBSGui, REQ_BBS_GUI_SIZE);

    eReqBBSGui.NumPoints = numPoints;
    eReqBBSGui.TotalPointsIdx = totalPointsIndex;
    eReqBBSGui.Unk_0F = unk0F;
    eReqBBSGui.Unk_04 = index;

    /* Point the entry pointer at this index's text. */
    eReqBBSGui.TwoTextRelatedPointers = A_reqBBS_textualPointers + index * REQ_BBS_TEXTUAL_ENTRY_SIZE;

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

typedef struct { ReqBBSGui *gui; } call_reqBBS_813FDA8_result;
ReqBBSGui *reqBBS_813FDA8_init(ReqBBSGui *r5_in);
/* register form: generated wrapper: reqBBS_813FDA8 runs its typed function reqBBS_813FDA8_init directly (the adapter's statements, no GUEST_CALL) */
static inline call_reqBBS_813FDA8_result call_reqBBS_813FDA8(void) {
    R5 = (u32)(uintptr_t)reqBBS_813FDA8_init(G(ReqBBSGui, R5));
    return (call_reqBBS_813FDA8_result){ G(ReqBBSGui, R5) };
}

typedef struct { u32 gui; } call_reqBBS_813FE54_result;
void load_request_entries(ReqBBSGui *menu);
/* register form: generated wrapper: reqBBS_813FE54 runs its typed function load_request_entries directly (the adapter's statements, no GUEST_CALL) */
static inline call_reqBBS_813FE54_result call_reqBBS_813FE54(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    load_request_entries(G(ReqBBSGui, R5));
    return (call_reqBBS_813FE54_result){ R5 };
}

typedef struct { u32 leftover_a; ReqBBSGui *gui; u32 leftover_b, leftover_c; } call_reqBBS_813FEB0_result;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result call_reqBBS_813FEB0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result){ R4, G(ReqBBSGui, R5), R6, R7 };
}

Rec_copy_text_data_object *copy_text_data(Rec_copy_text_data_object *object);
/* generated wrapper: reqBBS_copyTextDataToRAM calls its typed function copy_text_data directly (C values, no guest registers) */
static inline Rec_copy_text_data_object *call_reqBBS_copyTextDataToRAM(Rec_copy_text_data_object *object) {
    return copy_text_data(object);
}

typedef struct { u32 gui, leftover_a, leftover_b, toolkit, text_state; } call_reqBBS_renderRequestNames_result;
/* register form: generated wrapper: reqBBS_renderRequestNames has no typed C interface yet */
static inline call_reqBBS_renderRequestNames_result call_reqBBS_renderRequestNames(u32 r0, Rec_render_request_names_owner *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_renderRequestNames);
    return (call_reqBBS_renderRequestNames_result){ R5, R8, R9, R10, R11 };
}

typedef struct { ReqBBSGui *gui; u32 toolkit, text_state; } call_reqBBS_81405C0_result;
/* register form: generated wrapper: reqBBS_81405C0 has no typed C interface yet */
static inline call_reqBBS_81405C0_result call_reqBBS_81405C0(void) {
    GUEST_CALL(reqBBS_81405C0);
    return (call_reqBBS_81405C0_result){ G(ReqBBSGui, R5), R10, R11 };
}

void clear_render_info(u32 unused_toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5 };
}

typedef struct { u32 leftover_a, leftover_b, gui, leftover_c, leftover_d; } call_battle_spawnEStructRecordsFromTable_80465A0_result;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result call_battle_spawnEStructRecordsFromTable_80465A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 gui, toolkit, text_state; } call_reqBBS_renderSelectedEntry_HeaderText_result;
/* register form: generated wrapper: reqBBS_renderSelectedEntry_HeaderText has no typed C interface yet */
static inline call_reqBBS_renderSelectedEntry_HeaderText_result call_reqBBS_renderSelectedEntry_HeaderText(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_renderSelectedEntry_HeaderText);
    return (call_reqBBS_renderSelectedEntry_HeaderText_result){ R5, R10, R11 };
}

/* Open the Request BBS menu screen.
 * If the intro event flag (0x173A) is set and the current request is new,
 * mark it seen, clear the intro flag, and reset its slot.  Either way,
 * clear the menu state fields, run the screen bring-up chain,
 * apply overlays/fade, spawn entry graphics, and enter either the header
 * view (unread entry selected) or the loading view. */
static void open_req_bbs_menu(ReqBBSGui *gui) {
    /* One-time intro-event cleanup */
    if (!call_TestEventFlagFromImmediate_OpenReqBBSMenu813F474(0x17, 0x3A)) {
        u32 slot = eReqBBSGui.Unk_0F;
        /* word table: entry 6 is the base of the "new" flags, entry 5 of the "seen" flags */
        u32 new_flag = slot + reqBBS_textualPointers[6];

        if (!call_TestEventFlag(new_flag)) {
            u32 seen_flag = slot + reqBBS_textualPointers[5];
            call_SetEventFlag_OpenReqBBSMenu813F474(seen_flag);
            call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BBS_MENU_REQUEST);
            eReqBBSGui.Unk_0F = 0;
        }
    }

    /* Clear menu state fields */
    gui->AnimationTimer0 = 0;
    gui->CursorPos = 0;
    gui->PagePos = 0;
    gui->PagePosUpdate = 0;
    gui->AnimationTimer1 = 0;
    gui->UnkState_0B = 0;

    /* Screen bring-up chain */
    u32 gui_addr = (u32)(uintptr_t)call_reqBBS_813FDA8().gui;
    gui_addr = call_reqBBS_813FE54(G(ReqBBSGui, gui_addr)).gui;
    gui_addr = (u32)(uintptr_t)call_reqBBS_813FEB0(gui_addr).gui;
    gui_addr = (u32)(uintptr_t)call_reqBBS_copyTextDataToRAM(G(Rec_copy_text_data_object, gui_addr));
    gui_addr = call_reqBBS_renderRequestNames(G(ReqBBSGui, gui_addr)->PagePos, G(Rec_render_request_names_owner, gui_addr)).gui;
    gui_addr = (u32)(uintptr_t)call_reqBBS_81405C0().gui;

    /* Info overlays and screen fade */
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_toolkit_applyOverlayPalette_80015FC(0x17);
    call_SetScreenFade(8, 0x10);

    /* Spawn entry graphics records */
    gui_addr = call_battle_spawnEStructRecordsFromTable_80465A0(A_reqBBS_entriesGfx).gui;

    /* Choose initial view: header for an unread selected entry, else loading */
    ReqBBSGui *menu = G(ReqBBSGui, gui_addr);
    if (menu->TotalNewRequests != 0 && menu->NumNewRequests == 0) {
        menu->SubsystemJumpTableOffset = 4;
        menu->AnimationTimer0 = 5;
        call_reqBBS_renderSelectedEntry_HeaderText(gui_addr);
        eToolkit.RenderInfoPtr->LCDControl = 0x5E40; /* display control */
    } else {
        menu->SubsystemJumpTableOffset = 0x28;
        menu->AnimationTimer0 = 5;
        eToolkit.RenderInfoPtr->LCDControl = 0x5F40; /* display control */
    }
}

Next OpenReqBBSMenu813F474(void) {
    u32 gui_addr = R5;
    open_req_bbs_menu(G(ReqBBSGui, gui_addr));
    R5 = gui_addr; /* the caller gets its menu pointer back unchanged */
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

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_8140358_result;
/* register form: generated wrapper: reqBBS_8140358 has no typed C interface yet */
static inline call_reqBBS_8140358_result call_reqBBS_8140358(u32 r0, u32 r2, ReqBBSGui *r5) {
    R0 = r0;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_8140358);
    return (call_reqBBS_8140358_result){ G(ReqBBSGui, R5), R10, R11 };
}

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550 call_reqBBS_813F8F0_UpdateReqBBSMenu813F550(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550){ G(ReqBBSGui, R5), R10, R11 };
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
static ReqBBSMenuResult update_req_bbs_menu(u32 arg2, ReqBBSGui *menu, Toolkit *toolkit) {
    S2009740 *anim = toolkit->Unk2009740_Ptr;

    /* Count the timer down by 8 while it is non-zero. Byte stores keep the
     * low 8 bits, as strb does. */
    u8 timer = anim->Unk_06;
    if (timer != 0) {
        u32 next = timer - 8;
        anim->Unk_06 = next;
        anim->Unk_04 = next >> 4;
    }

    /* Copy the two 16-bit HUD positions from the menu record. */
    menu->CursorPosUpdate = menu->CursorPos;
    menu->PagePosUpdate = menu->PagePos;

    /* Unless a screen fade is running, run the menu update with argument 0. */
    if (!call_IsScreenFadeActive_UpdateReqBBSMenu813F550()) {
        menu = call_reqBBS_8140358(0, arg2, menu).r5;
    }

    call_reqBBS_813F8F0_result_UpdateReqBBSMenu813F550 after_menu = call_reqBBS_813F8F0_UpdateReqBBSMenu813F550(menu);
    menu = after_menu.r5;
    call_reqBBS_animateCursor((u32)(uintptr_t)menu);

    return (ReqBBSMenuResult){ after_menu.r10, after_menu.r11 };
}

/* UpdateReqBBSMenu813F550: r2 r5 r10 in; r10 r11 out; r5 preserved. */
Next UpdateReqBBSMenu813F550(void) {
    call_SetRenderInfoLCDControl(0x1F40);
    ReqBBSMenuResult res = update_req_bbs_menu(R2, G(ReqBBSGui, R5), G(Toolkit, R10));
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── ExitReqBBSMenu813F590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9; Rec_ExitReqBBSOutput_r10 *r10; u32 r11; } call_reqBBS_813F8F0_result;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result call_reqBBS_813F8F0(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result){ R5, R8, R9, G(Rec_ExitReqBBSOutput_r10, R10), R11 };
}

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

u32 reset_to_opening_state(Toolkit *toolkit_addr);
/* generated wrapper: resetGameStateToOpening_8005F84 calls its typed function reset_to_opening_state directly (C values, no guest registers) */
static inline void call_resetGameStateToOpening_8005F84(void) {
    reset_to_opening_state(&eToolkit);
}

/* ExitReqBBSMenu813F590: exit the BBS request screen after the menu closes.
 * Sets the render-info timer, drives the BBS request state machine, then
 * either defers (fade still in progress) or tears down the overworld state
 * and resets to the opening. Returns modified r10/r11 from reqBBS_813F8F0. */

typedef struct {
    Rec_ExitReqBBSOutput_r10 *r10;
    u32 r11;
} ExitReqBBSOutput;

static ExitReqBBSOutput exit_req_bbs_menu(ReqBBSGui *r5, Toolkit *r10) {
    /* Set the render-info fade timer to 0x1F40 (5000 ticks). */
    RenderInfo *render_info = r10->RenderInfoPtr;
    render_info->LCDControl = 0x1F40;

    /* Drive the BBS request state machine; it may modify r10 and r11. */
    call_reqBBS_813F8F0_result reqBBS_res = call_reqBBS_813F8F0(r5);

    ExitReqBBSOutput out;
    out.r10 = reqBBS_res.r10;
    out.r11 = reqBBS_res.r11;

    /* If the screen fade is still active (Z set), the menu cannot close yet. */
    bool fade = call_IsScreenFadeActive();
    if (fade)
        return out;

    /* Fade complete – write the dialog-response byte into the NPC's field. */
    u8 dialog_byte = r5->NumNewRequests;
    Rec_exit_req_bbs_menu_npc_base *npc_base = G(Rec_exit_req_bbs_menu_npc_base, r5->TwoTextRelatedPointers);
    ST32(npc_base->unk_20, dialog_byte);

    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();

    /* Clear/initialize the player-control block at toolkit+0x1C.
     * Fields at +1,+3,+5,+7 = 0xFF (active), others = 0 (inactive). */
    Rec_exit_req_bbs_menu_ctrl *ctrl = G(Rec_exit_req_bbs_menu_ctrl, out.r10->unk_1C);
    ctrl->unk_09 = 0;
    ctrl->unk_0A = 0;
    ctrl->unk_01 = 0xFF;
    ctrl->unk_05 = 0xFF;
    ctrl->unk_03 = 0xFF;
    ctrl->unk_07 = 0xFF;
    ctrl->unk_00 = 0;
    ctrl->unk_04 = 0;
    ctrl->unk_02 = 0;
    ctrl->unk_06 = 0;

    /* Clear the overworld-state block at toolkit+0x20. */
    Rec_exit_req_bbs_menu_ow_state *ow_state = G(Rec_exit_req_bbs_menu_ow_state, out.r10->unk_20);
    ow_state->unk_00 = 0;
    ow_state->unk_04 = 0;
    ow_state->unk_06 = 0;

    /* Reset the global game state back to the opening screen. */
    call_resetGameStateToOpening_8005F84();

    return out;
}

/* ExitReqBBSMenu813F590(r5, r10) -> r10, r11 */
Next ExitReqBBSMenu813F590(void) {
    ExitReqBBSOutput out = exit_req_bbs_menu(G(ReqBBSGui, R5), G(Toolkit, R10));
    R10 = (u32)(uintptr_t)out.r10;
    R11 = out.r11;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ReqBBSGui *r5; } call_chatbox_reqBBS_80404C0_result;
/* register form: generated wrapper: chatbox_reqBBS_80404C0 has no typed C interface yet */
static inline call_chatbox_reqBBS_80404C0_result call_chatbox_reqBBS_80404C0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(chatbox_reqBBS_80404C0);
    return (call_chatbox_reqBBS_80404C0_result){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_8140600_result_reqBBS_813F5EC;
/* register form: generated wrapper: reqBBS_8140600 has no typed C interface yet */
static inline call_reqBBS_8140600_result_reqBBS_813F5EC call_reqBBS_8140600_reqBBS_813F5EC(void) {
    GUEST_CALL(reqBBS_8140600);
    return (call_reqBBS_8140600_result_reqBBS_813F5EC){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_drawChatbox_dup1_result;
/* register form: generated wrapper: reqBBS_drawChatbox_dup1 has no typed C interface yet */
static inline call_reqBBS_drawChatbox_dup1_result call_reqBBS_drawChatbox_dup1(void) {
    GUEST_CALL(reqBBS_drawChatbox_dup1);
    return (call_reqBBS_drawChatbox_dup1_result){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_813F5EC;
/* register form: generated wrapper: reqBBS_renderSelectedEntry_HeaderText has no typed C interface yet */
static inline call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_813F5EC call_reqBBS_renderSelectedEntry_HeaderText_reqBBS_813F5EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_renderSelectedEntry_HeaderText);
    return (call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_813F5EC){ G(ReqBBSGui, R5), R10, R11 };
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F5EC(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* Shows the request chosen on the request board. Sets the chatbox to mode 4, draws
 * the selected entry's header and text, and marks the entry as finished (state 0x10).
 * Returns the entry pointer as the last callee left it in r5. */
static ReqBBSGui *reqBBS_showSelectedRequest(ReqBBSGui *entry, Toolkit *toolkit) {
    Rec_reqBBS_showSelectedRequest_requestEntry *requestEntry; u32 selectedIndex, entryId;

    toolkit->ChatboxPtr->TextParam1 = 4;

    requestEntry  = G(Rec_reqBBS_showSelectedRequest_requestEntry, entry->TwoTextRelatedPointers);
    selectedIndex = (u32)entry->CursorPos + (u32)entry->PagePos;
    entryId       = reqBBS_eRequestEntriesIDs[selectedIndex];

    entry = call_chatbox_reqBBS_80404C0(requestEntry->unk_04, entryId,
                                        A_reqBBS_textualShades).r5;
    entry = call_reqBBS_8140600_reqBBS_813F5EC().r5;
    entry = call_reqBBS_drawChatbox_dup1().r5;
    entry = call_reqBBS_renderSelectedEntry_HeaderText_reqBBS_813F5EC((u32)(uintptr_t)entry).r5;

    entry->SubsystemJumpTableOffset = 0x10;
    return entry;
}

/* Per-frame step for one request-board entry. Scrolls the two background offsets,
 * counts the entry's display timer down, and when it runs out shows the selected
 * request. Always finishes with the shared board update. */
static void reqBBS_stepEntry(ReqBBSGui *entry, Toolkit *toolkit) {
    RenderInfo *renderInfo; S2009740 *scrollA; S200F3A0 *scrollB;
    s32 timer;

    /* Set the render info mode register to 0x5F40. */
    renderInfo = toolkit->RenderInfoPtr;
    renderInfo->LCDControl = 0x5F40;

    /* Advance scroll A by 8 units. The coarse copy holds the value divided by 16.
     * The division uses the unwrapped sum, so it is taken before the byte store. */
    scrollA = toolkit->Unk2009740_Ptr;
    {
        u32 offset = (u32)scrollA->Unk_06 + 8;
        scrollA->Unk_06 = offset;
        scrollA->Unk_04 = offset >> 4;
    }

    /* Move scroll B by 8 units in the opposite direction on its two bytes. */
    scrollB = toolkit->Unk200f3a0_Ptr;
    scrollB->Unk_07 = (u32)scrollB->Unk_07 - 8;
    scrollB->Unk_06 = (u32)scrollB->Unk_06 + 8;

    /* Count the entry's timer down by one. */
    timer = (s32)entry->AnimationTimer0 - 1;
    entry->AnimationTimer0 = timer;

    if (timer <= 0)
        entry = reqBBS_showSelectedRequest(entry, toolkit);

    call_reqBBS_813F8F0_reqBBS_813F5EC(entry);
}

/* Entry point: reqBBS_813F5EC(r5 = entry, r10 = toolkit) */
Next reqBBS_813F5EC(void) {
    reqBBS_stepEntry(G(ReqBBSGui, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F65C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_813F65C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_813F65C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

typedef struct { u32 r2; ReqBBSGui *r5; } call_chatbox_8040818_result_reqBBS_813F65C;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_reqBBS_813F65C call_chatbox_8040818_reqBBS_813F65C(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_reqBBS_813F65C){ R2, G(ReqBBSGui, R5) };
}

typedef struct { u32 r0; ReqBBSGui *r5; } call_reqBBS_8140868_result_reqBBS_813F65C;
/* register form: generated wrapper: reqBBS_8140868 has no typed C interface yet */
static inline call_reqBBS_8140868_result_reqBBS_813F65C call_reqBBS_8140868_reqBBS_813F65C(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_8140868);
    return (call_reqBBS_8140868_result_reqBBS_813F65C){ R0, G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; } call_chatbox_reqBBS_80404C0_result_reqBBS_813F65C;
/* register form: generated wrapper: chatbox_reqBBS_80404C0 has no typed C interface yet */
static inline call_chatbox_reqBBS_80404C0_result_reqBBS_813F65C call_chatbox_reqBBS_80404C0_reqBBS_813F65C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(chatbox_reqBBS_80404C0);
    return (call_chatbox_reqBBS_80404C0_result_reqBBS_813F65C){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_813F8F0_result_reqBBS_813F65C;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_reqBBS_813F65C call_reqBBS_813F8F0_reqBBS_813F65C(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_reqBBS_813F65C){ G(ReqBBSGui, R5), R10, R11 };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_8140588_result;
/* register form: generated wrapper: reqBBS_8140588 has no typed C interface yet */
static inline call_reqBBS_8140588_result call_reqBBS_8140588(void) {
    GUEST_CALL(reqBBS_8140588);
    return (call_reqBBS_8140588_result){ G(ReqBBSGui, R5) };
}

/* register form: generated wrapper: reqBBS_81402CC has no typed C interface yet */
static inline void call_reqBBS_81402CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_81402CC);
}

/* Byte offset of the current request inside reqBBS_eRequestEntriesIDs. */
static u32 request_entry_index(ReqBBSGui *req) {
    return (u32)req->CursorPos + (u32)req->PagePos;
}

/* Per-frame BBS request step.
 * req:     request struct (guest r5)
 * toolkit: toolkit pointer (guest r10) */
static void reqbbs_step(ReqBBSGui *req, Toolkit *toolkit) {
    S2009740 *unk = toolkit->Unk2009740_Ptr;
    u8 counter = unk->Unk_06;

    /* Advance the counter by 8 while it is below 0x40, mirror it into
     * unk+4 (high nibble), and set the display mode byte to 0x1B. */
    if (counter < 0x40) {
        u8 advanced = counter + 8;
        unk->Unk_06 = advanced;
        unk->Unk_04 = advanced >> 4;
        toolkit->Unk200f3a0_Ptr->Unk_09 = 0x1B;
    }

    /* Chat box is free: handle the pending request. */
    if (!call_chatbox_mask_eFlags2009F38_reqBBS_813F65C(8)) {
        u32 index = request_entry_index(req);
        u32 flagId = reqBBS_eRequestEntriesIDs[index]
                   + LD32(req->TwoTextRelatedPointers + 0xC);

        /* If the request's event flag is set, clear it. The original then
         * re-stores the flags byte unchanged (its "add #0" is a no-op). */
        if (!call_TestEventFlag_reqBBS_813F65C(flagId)) {
            call_ClearEventFlag(flagId);
            req->NumNewRequests = req->NumNewRequests;
        }

        req = call_chatbox_8040818_reqBBS_813F65C().r5;
        index = request_entry_index(req);

        /* Look up the entry and show its text: 2 if the lookup succeeds,
         * 0x11 otherwise. */
        u8 entryId = reqBBS_eRequestEntriesIDs[index];
        call_reqBBS_8140868_result_reqBBS_813F65C pick = call_reqBBS_8140868_reqBBS_813F65C(entryId);
        req = pick.r5;
        u32 mode = (pick.r0 != 0) ? 2 : 0x11;

        req = call_chatbox_reqBBS_80404C0_reqBBS_813F65C(A_reqBBS_eTextScript, mode,
                                          A_reqBBS_textualShades).r5;
        req->SubsystemJumpTableOffset = 0x40;
    }

    req = call_reqBBS_813F8F0_reqBBS_813F65C(req).r5;
    req = call_reqBBS_8140588().r5;
    call_reqBBS_81402CC((u32)(uintptr_t)req);
}

/* reqBBS_813F65C: inputs r5 (request struct) and r10 (toolkit).
 * The typed step writes no result registers of its own; the callees
 * leave r10 and r11 as the original does. */
Next reqBBS_813F65C(void) {
    reqbbs_step(G(ReqBBSGui, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F6F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_reqBBS_813FEB0_result_reqBBS_813F6F8;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813F6F8 call_reqBBS_813FEB0_reqBBS_813F6F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813F6F8){ R4, R5, R6, R7 };
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F6F8(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* reqBBS_813F6F8
 *
 * Called from the BBS request handler. Performs a small animation/state update
 * on the toolkit's two scratch objects (offsets 0x9740 and 0xF3A0) and, when
 * the per-request counter at r5+8 drops to zero or below, marks the request
 * as finished (writes 4 at r5+0) and runs the BBS finishing sequence.
 *
 * Inputs:  r5 = request state pointer, r10 = toolkit pointer (and the LR for the call)
 * Outputs: r10 = toolkit pointer (unchanged), r11 unchanged
 */
static void reqBBS_813F6F8_impl(ReqBBSGui *r5, Toolkit *r10) {
    S2009740 *ptr9740 = r10->Unk2009740_Ptr;
    u32 obj9740_6 = (u32)ptr9740->Unk_06 - 8;
    ptr9740->Unk_06 = obj9740_6;
    ptr9740->Unk_04 = obj9740_6 >> 4;

    S200F3A0 *ptrF3A0 = r10->Unk200f3a0_Ptr;
    ptrF3A0->Unk_09 = 0x1B;

    ptrF3A0->Unk_07 = (u32)ptrF3A0->Unk_07 + 8;
    ptrF3A0->Unk_06 = (u32)ptrF3A0->Unk_06 - 8;

    s32 count = (s32)r5->AnimationTimer0 - 1;
    r5->AnimationTimer0 = count;
    if (count > 0) {
        call_reqBBS_813F8F0_reqBBS_813F6F8(r5);
        return;
    }

    r5->SubsystemJumpTableOffset = 4;
    call_reqBBS_813FEB0_reqBBS_813F6F8((u32)(uintptr_t)r5);

    ptrF3A0 = r10->Unk200f3a0_Ptr;
    ptrF3A0->Unk_09 = 0x3F;
    ptrF3A0->Unk_0a = 0x3F;
    ptrF3A0->Unk_03 = 0xFF;
    ptrF3A0->Unk_02 = 0;
    ptrF3A0->Unk_07 = 0xFF;
    ptrF3A0->Unk_06 = 0;

    call_reqBBS_813F8F0_reqBBS_813F6F8(r5);
}

Next reqBBS_813F6F8(void) {
    reqBBS_813F6F8_impl(G(ReqBBSGui, R5), G(Toolkit, R10));
    R0 = 0;
    SET_FLAGS_NZ(R0);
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

typedef struct { u32 r5, r8, r9, r10, r11; } call_reqBBS_813F8F0_result_reqBBS_813F754;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_reqBBS_813F754 call_reqBBS_813F8F0_reqBBS_813F754(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_reqBBS_813F754){ R5, R8, R9, R10, R11 };
}

/* Configure the BBS fade/transition parameters stored in the toolkit block
 * pointed to by offset oToolkit_Unk200f3a0_Ptr. */
static void init_fade_block(Toolkit *toolkit) {
    S200F3A0 *fade_block = toolkit->Unk200f3a0_Ptr;
    fade_block->Unk_09 = 0x1A;
    fade_block->Unk_0a = 0x36;
    fade_block->Unk_03 = 0;
    fade_block->Unk_02 = 0xFF;
    fade_block->Unk_07 = 0x50;
    fade_block->Unk_06 = 0x50;
}

struct bbs_req_out { u32 r10, r11; };

/* Drive the BBS screen transition: set up fade parameters, force an extra
 * fast-forward command through the 0x9740 control block when no screen fade
 * is already running, then dispatch the actual request. */
static struct bbs_req_out reqBBS_813F754_impl(ReqBBSGui *r5, Toolkit *r10) {
    init_fade_block(r10);

    if (!call_IsScreenFadeActive_reqBBS_813F754()) {
        /* No fade active – send the fast-forward byte, clear timers,
         * stamp the caller's request buffer, and re-init the fade block. */
        S2009740 *ctrl = r10->Unk2009740_Ptr;
        ctrl->Unk_00 = 0xF7;
        ctrl->Unk_04 = 0;
        ctrl->Unk_06 = 0;
        r5->SubsystemJumpTableOffset = 0x0C;
        init_fade_block(r10);
    }

    call_reqBBS_813F8F0_result_reqBBS_813F754 res = call_reqBBS_813F8F0_reqBBS_813F754(r5);
    return (struct bbs_req_out){ (uintptr_t)r10, res.r11 };
}

/* reqBBS_813F754(r5 = caller buffer, r10 = toolkit) -> r10 r11 */
Next reqBBS_813F754(void) {
    struct bbs_req_out out = reqBBS_813F754_impl(G(ReqBBSGui, R5), G(Toolkit, R10));
    R10 = out.r10;
    R11 = out.r11;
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

/* Write the fixed byte sequence into the f3a0 toolkit buffer. */
static void set_f3a0_bytes(S200F3A0 *buf_addr) {
    S200F3A0 *buf = buf_addr;
    buf->Unk_09 = 0x1A;
    buf->Unk_0a = 0x36;
    buf->Unk_03 = 0;
    buf->Unk_02 = 0xFF;
    buf->Unk_07 = 0x50;
    buf->Unk_06 = 0x50;
}

/* Prepare the BBS request: configure the f3a0 buffer, check whether a screen fade
 * is active, optionally write the pending-request marker (0xF7, 0x1C), then
 * dispatch through reqBBS_813F8F0. */
static void bbs_request_setup(Toolkit *toolkit, ReqBBSGui *slot) {
    S200F3A0 *f3a0 = toolkit->Unk200f3a0_Ptr;
    set_f3a0_bytes(f3a0);

    /* IsScreenFadeActive: Z set → fade active, skip the pending mark. */
    bool fade = call_IsScreenFadeActive_reqBBS_813F7B0();
    if (!fade) {
        S2009740 *bbs = toolkit->Unk2009740_Ptr;
        bbs->Unk_00 = 0xF7;
        bbs->Unk_04 = 0;
        bbs->Unk_06 = 0;
        slot->SubsystemJumpTableOffset = 0x1C;

        /* Re-initialise the f3a0 buffer after marking the request. */
        f3a0 = toolkit->Unk200f3a0_Ptr;
        set_f3a0_bytes(f3a0);
    }

    call_reqBBS_813F8F0_reqBBS_813F7B0(slot);
}

/* reqBBS_813F7B0(r5 = slot pointer, r10 = toolkit) -> r0=0, nz; r10/r11 from callee */
Next reqBBS_813F7B0(void) {
    bbs_request_setup(G(Toolkit, R10), G(ReqBBSGui, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F80C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; OverworldNPCObject *r5; u32 r6, r7; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R4, G(OverworldNPCObject, R5), R6, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_813F80C;
/* register form: generated wrapper: reqBBS_renderSelectedEntry_HeaderText has no typed C interface yet */
static inline call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_813F80C call_reqBBS_renderSelectedEntry_HeaderText_reqBBS_813F80C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_renderSelectedEntry_HeaderText);
    return (call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_813F80C){ R5, R10, R11 };
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F80C(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* Per-frame update of the BBS menu entry at `entry`, with the toolkit at `toolkit`.
 * - Sets the render-info word to 0x5F40.
 * - Advances toolkit animation byte +6 by 8, then sets byte +4 to the new sum >> 4.
 * - Scrolls the other toolkit block: byte +7 down by 8, byte +6 up by 8.
 * - Counts down the entry timer at +8. When it has run out (zero or below), runs the
 *   reqBBS text script (index 1 if the word at +0x1E is zero, else 0), refreshes the
 *   header, and sets the entry state byte to 0x20.
 * - Finally calls reqBBS_813F8F0 on the (possibly updated) entry. */
static void tick_reqBBS(Toolkit *toolkit, ReqBBSGui *entry) {
    S2009740 *anim;
    S200F3A0 *scroll;
    u32 sum;
    s32 timer;
    u32 list_entry;
    u32 script_index;

    toolkit->RenderInfoPtr->LCDControl = 0x5F40;

    /* Animation counters: the +4 byte follows the unwrapped sum, as the original does. */
    anim = toolkit->Unk2009740_Ptr;
    sum = (u32)anim->Unk_06 + 8;
    anim->Unk_06 = sum;
    anim->Unk_04 = sum >> 4;

    /* Scroll bytes of the other toolkit block. */
    scroll = toolkit->Unk200f3a0_Ptr;
    scroll->Unk_07 = (u32)scroll->Unk_07 - 8;
    scroll->Unk_06 = (u32)scroll->Unk_06 + 8;

    /* Entry timer: the branch is taken only while the decremented value is positive. */
    timer = (s32)entry->AnimationTimer0 - 1;
    entry->AnimationTimer0 = timer;

    list_entry = (u32)(uintptr_t)entry;
    if (timer <= 0) {
        script_index = (entry->TotalNewRequests == 0) ? 1 : 0;
        list_entry = (u32)(uintptr_t)call_chatbox_runScript(A_reqBBS_eTextScript, script_index).r5;
        list_entry = call_reqBBS_renderSelectedEntry_HeaderText_reqBBS_813F80C(list_entry).r5;
        ST8(list_entry, 0x20);
    }
    call_reqBBS_813F8F0_reqBBS_813F80C(G(ReqBBSGui, list_entry));
}

/* reqBBS_813F80C(r5 = entry, r10 = toolkit). r10 and r11 come from the final callee call. */
Next reqBBS_813F80C(void) {
    tick_reqBBS(G(Toolkit, R10), G(ReqBBSGui, R5));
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

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible(&eToolkit);
}

typedef struct { u32 r2, r3, r5; bool v; } call_SetScreenFade_result_reqBBS_813F868;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_813F868 call_SetScreenFade_reqBBS_813F868(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_813F868){ R2, R3, R5, OVERFLOW_FLAG() };
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813F868(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* Some BBS / chip / map system message: bump a counter, then ask chatbox whether to start
 * the chatbox/screen-fade transition, doing it if needed, then drive reqBBS_813F8F0 and
 * return 0. Preserves r10/r11 to its caller (r10 is the toolkit, r5 holds r10 on return).
 */
static void reqBBS_813F868_typed(ReqBBSGui *r5_host, Toolkit *toolkit_ptr) {
    /* The chip-page counter sits at oToolkit_Unk2009740_Ptr + 6; if it's still under 0x40
     * advance it, write the page index to the field at +4, and prime the music state
     * pointer's +9 with 0x1B. */
    S2009740 *unk2009740 = toolkit_ptr->Unk2009740_Ptr;
    u32 page_counter = unk2009740->Unk_06;
    if (page_counter < 0x40) {
        page_counter += 8;
        unk2009740->Unk_06 = page_counter;
        unk2009740->Unk_04 = page_counter >> 4;
        S200F3A0 *unk200f3a0 = toolkit_ptr->Unk200f3a0_Ptr;
        unk200f3a0->Unk_09 = 0x1B;
    }

    /* chatbox_mask_eFlags2009F38: returns nz that the original tests as r0 != 8. When the
     * chatbox is allowed, run its transition: mark r5 with 0x24, set the music byte to 0x1F,
     * store 5 at r5+8, and call SetScreenFade(0x10, 8). */
    bool mask_r = call_chatbox_mask_eFlags2009F38(8);
    if (!mask_r) {
        (void)call_chatbox_8040818();
        r5_host->SubsystemJumpTableOffset = 0x24;
        S200F3A0 *unk200f3a0 = toolkit_ptr->Unk200f3a0_Ptr;
        unk200f3a0->Unk_09 = 0x1F;
        r5_host->AnimationTimer0 = 5;
        (void)call_SetScreenFade_reqBBS_813F868(0x10, 8);
    }

    (void)call_reqBBS_813F8F0_reqBBS_813F868(r5_host);
}

Next reqBBS_813F868(void) {
    u32 r5 = R5;
    u32 r10 = R10;
    reqBBS_813F868_typed(G(ReqBBSGui, r5), G(Toolkit, r10));
    R10 = r10;
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F8B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool v; } call_SetScreenFade_result_reqBBS_813F8B0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_813F8B0 call_SetScreenFade_reqBBS_813F8B0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_813F8B0){ R2, R3, R5, OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r7; } call_reqBBS_813FEB0_result_reqBBS_813F8B0;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813F8B0 call_reqBBS_813FEB0_reqBBS_813F8B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813F8B0){ R5, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_813F8F0_result_reqBBS_813F8B0;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_reqBBS_813F8B0 call_reqBBS_813F8F0_reqBBS_813F8B0(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_reqBBS_813F8B0){ R5, R10, R11 };
}

/* BBS transition step: nudge the toolkit's fade offsets, count down the object's
 * timer, then either start the screen fade (timer ran out, no pending wait) or
 * request the next BBS state, and finally run the common tail. */
static void bbs_transition_step(Toolkit *toolkit, ReqBBSGui *obj) {
    /* Shift the fade window: +8 on one byte, -8 on the other. */
    S200F3A0 *fade = toolkit->Unk200f3a0_Ptr;
    fade->Unk_07 = (u32)fade->Unk_07 + 8;
    fade->Unk_06 = (u32)fade->Unk_06 - 8;

    /* Count the object's timer down; it is still running while the
     * decremented value is positive. */
    u8 timer = obj->AnimationTimer0;
    obj->AnimationTimer0 = timer - 1;

    if (timer > 1) {
        /* Still running: nothing more to do this frame. */
    } else if (obj->TotalNewRequests == 0) {
        /* Timer expired with no pending wait: fade out, then move to state 8. */
        call_SetScreenFade_reqBBS_813F8B0(0xC, 0x10);
        obj->SubsystemJumpTableOffset = 8;
    } else {
        /* Timer expired with a pending wait: move to state 4 and request the next BBS. */
        obj->SubsystemJumpTableOffset = 4;
        call_reqBBS_813FEB0_reqBBS_813F8B0((u32)(uintptr_t)obj);
    }

    /* Common tail for every path. */
    call_reqBBS_813F8F0_reqBBS_813F8B0(obj);
}

/* reqBBS_813F8B0: r5 = object, r10 = toolkit. Outputs r10/r11 are left by the
 * callee; this function does not modify them. */
Next reqBBS_813F8B0(void) {
    bbs_transition_step(G(Toolkit, R10), G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813F8F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; Rec_request_status_visible_ctx *r10; u32 r11; } call_reqBBS_renderRequestNames_result_reqBBS_813F8F0;
/* register form: generated wrapper: reqBBS_renderRequestNames has no typed C interface yet */
static inline call_reqBBS_renderRequestNames_result_reqBBS_813F8F0 call_reqBBS_renderRequestNames_reqBBS_813F8F0(u32 r0, Rec_render_request_names_owner *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_renderRequestNames);
    return (call_reqBBS_renderRequestNames_result_reqBBS_813F8F0){ R5, G(Rec_request_status_visible_ctx, R10), R11 };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_81405E8_result;
/* register form: generated wrapper: reqBBS_81405E8 has no typed C interface yet */
static inline call_reqBBS_81405E8_result call_reqBBS_81405E8(void) {
    GUEST_CALL(reqBBS_81405E8);
    return (call_reqBBS_81405E8_result){ G(ReqBBSGui, R5) };
}

typedef struct { Rec_draw_bbs_request_tiles_bbs_state *r5; } call_reqBBS_anim_814004C_result;
/* register form: generated wrapper: reqBBS_anim_814004C has no typed C interface yet */
static inline call_reqBBS_anim_814004C_result call_reqBBS_anim_814004C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_anim_814004C);
    return (call_reqBBS_anim_814004C_result){ G(Rec_draw_bbs_request_tiles_bbs_state, R5) };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_renderRequestStatus_result;
/* register form: generated wrapper: reqBBS_renderRequestStatus has no typed C interface yet */
static inline call_reqBBS_renderRequestStatus_result call_reqBBS_renderRequestStatus(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_renderRequestStatus);
    return (call_reqBBS_renderRequestStatus_result){ G(ReqBBSGui, R5) };
}

typedef struct { u32 r5; } call_reqBBS_renderRankStars_result;
/* register form: generated wrapper: reqBBS_renderRankStars has no typed C interface yet */
static inline call_reqBBS_renderRankStars_result call_reqBBS_renderRankStars(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_renderRankStars);
    return (call_reqBBS_renderRankStars_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_object_computeAndQueueOamEntry_811FA98_result;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result call_object_computeAndQueueOamEntry_811FA98(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Returns true when the request-status sprite is drawn for this panel: the halfword at +0x1E is
 * non-zero, the type byte at +0 is not 0x18, and the gate byte at [ctx+0x1C]+7 is 0x50, 0xFF or 0. */
static bool request_status_visible(Rec_request_status_visible_panel *panel, Rec_request_status_visible_ctx *ctx) {
    u8 gate;
    if (panel->unk_1E == 0 || panel->unk_00 == 0x18)
        return false;
    gate = ctx->unk_1C->unk_07;
    return gate == 0x50 || gate == 0xFF || gate == 0;
}

/* Draws one request panel. Refreshes the entity sprites, draws the request names, then
 * queues the status sprite (when visible), the anim, the status and the rank stars, and
 * finally the panel's OAM entry. Returns the panel pointer unchanged (the original restores
 * r5 from the stack). */
ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel) {
    u32 cur = (u32)(uintptr_t)panel;
    Rec_request_status_visible_ctx *ctx;
    call_reqBBS_renderRequestNames_result_reqBBS_813F8F0 names;

    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();

    names = call_reqBBS_renderRequestNames_reqBBS_813F8F0(LD16(cur + 0x24), G(Rec_render_request_names_owner, cur));
    cur = names.r5;
    ctx = names.r10;

    cur = (u32)(uintptr_t)call_reqBBS_81405E8().r5;

    if (request_status_visible(G(Rec_request_status_visible_panel, cur), ctx)) {
        /* The original writes the byte it just read back to the same place; kept as-is. */
        if (LD8(cur) != 0x10)
            ST8(cur + 9, LD8(cur + 9));
    }

    cur = (u32)(uintptr_t)call_reqBBS_anim_814004C(cur).r5;
    cur = (u32)(uintptr_t)call_reqBBS_renderRequestStatus(cur).r5;
    cur = call_reqBBS_renderRankStars(G(ReqBBSGui, cur)).r5;

    call_object_computeAndQueueOamEntry_811FA98(0xE40010, 0x20002, LD16(cur + 0x1E),
                                                LD16(cur + 0x24), 8, 0xC000, 0x7C);
    return panel;
}

Next reqBBS_813F8F0(void) {
    R5 = (u32)(uintptr_t)reqBBS_drawRequestPanel(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_copyTextDataToRAM ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R2, R3 };
}

/* reqBBS_copyTextDataToRAM: 0813F964-0813F9A0 THUMB, bn6f reqBBS.s:2651.
 * Decompresses the three text blobs for the text slot named by byte [object+4]
 * into their RAM buffers. Returns object unchanged (r5 is preserved). */
Rec_copy_text_data_object *copy_text_data(Rec_copy_text_data_object *object) {
    u32 slot = object->unk_04;
    const Rec_off_813F378 *entry = &off_813F378[slot];   /* each slot is two compressed pointers */

    call_SWI_LZ77UnCompReadNormalWrite8bit(entry->unk_00, A_unk_2025A00);
    call_SWI_LZ77UnCompReadNormalWrite8bit(entry->unk_04, A_unk_2029A00);
    call_SWI_LZ77UnCompReadNormalWrite8bit(A_CompText87EFE14, A_unk_2033A00);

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
 * has a u32 fill counter at reqBBS_numRequestsSent + block * 4. */
#define REQUEST_ID_BASE    0x1B60u  /* subtracted from the request pointer to get the slot index */
#define REQUEST_FLAG_BASE  0x1BA0u  /* added to the slot index for the second event flag */

typedef struct {
    u32 newCount;     /* r0: block fill count after the append */
    u32 counterAddr;  /* r1: address of reqBBS_numRequestsSent */
    u32 blockAddr;    /* r2: address of the block's first entry */
    u32 savedR3;      /* r3: entry value, restored by the original's pop */
    u8 *savedR7;      /* r7: entry value, restored by the original's pop */
} RequestAppend;

/* Appends one request to its block and bumps the block's fill counter.
 * The flag calls may clobber r3, so the caller's r3 and r7 are handed back unchanged. */
static RequestAppend append_request(u32 requestPtr, u32 entryR3, u8 *entryR7) {
    u32 slotIndex = requestPtr - REQUEST_ID_BASE;
    u32 blockStart = slotIndex & ~0x3Fu;   /* first slot of the 64-slot block */
    u32 counterAddr = A_reqBBS_numRequestsSent;
    u32 counterOffset = blockStart >> 4;   /* one u32 counter per block: block * 4 */
    u8 *blockAddr = &reqBBS_requestEntriesList[blockStart];
    u32 count;
    RequestAppend result;

    call_SetEventFlag(requestPtr);
    call_SetEventFlag(slotIndex + REQUEST_FLAG_BASE);

    /* Read the counter after the flag calls, in case they touch it. */
    count = LD32(counterAddr + counterOffset);
    blockAddr[count] = slotIndex & 0x3Fu;
    ST32(counterAddr + counterOffset, count + 1);

    result.newCount = count + 1;
    result.counterAddr = counterAddr;
    result.blockAddr = (u32)(uintptr_t)blockAddr;
    result.savedR3 = entryR3;
    result.savedR7 = entryR7;
    return result;
}

/* Thin adapter. r3 and r7 are passed in and returned unchanged, as the original's pop does. */
Next reqBBS_addRequest_813F9A0(void) {
    RequestAppend r = append_request(R0, R3, G(u8, R7));
    R0 = r.newCount;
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

typedef struct {
    u32 fillControl;
    u32 preservedValue;
} call_ZeroFillByWord_result_reqBBS_initMemory_813F9DA;

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_initMemory_813F9DA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    REQBBS_ENTRY_LIST_BYTES = 0x80,
    REQBBS_FREE_SLOT = 0x80,
    REQBBS_STATE_WORD_BYTES = 4
};

/* Mark every request slot free and reset the request board state. */
static void reqBBS_clearMemory(void) {
    call_ByteFill_reqBBS_initMemory_813F9DA(
        reqBBS_requestEntriesList, REQBBS_ENTRY_LIST_BYTES, REQBBS_FREE_SLOT);
    call_ZeroFillByWord_reqBBS_initMemory_813F9DA(
        A_reqBBS_numRequestsSent, REQBBS_STATE_WORD_BYTES);
    call_ZeroFillByWord_reqBBS_initMemory_813F9DA(
        A_unk_2000770, REQBBS_STATE_WORD_BYTES);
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

/* Clear one request slot: its 128-byte request-entry block, then the
 * 4-byte sent counter and the 4-byte word at unk_2000770 for that slot. */
static void clear_request_slot(u32 index) {
    call_ByteFill_reqBBS_dead_initMemory_813F9F8(&reqBBS_requestEntriesList[index * 0x80], 0x80, 0x80);
    call_ZeroFillByWord_reqBBS_dead_initMemory_813F9F8(A_reqBBS_numRequestsSent + index * 4, 4);
    call_ZeroFillByWord_reqBBS_dead_initMemory_813F9F8(A_unk_2000770 + index * 4, 4);
}

/* reqBBS_dead_initMemory_813F9F8(r0 = slot index) -> no results */
Next reqBBS_dead_initMemory_813F9F8(void) {
    clear_request_slot(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_addRangeRequests ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_reqBBS_addRequest_813F9A0_result_reqBBS_addRangeRequests;
/* register form: generated wrapper: reqBBS_addRequest_813F9A0 has no typed C interface yet */
static inline call_reqBBS_addRequest_813F9A0_result_reqBBS_addRangeRequests call_reqBBS_addRequest_813F9A0_reqBBS_addRangeRequests(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_addRequest_813F9A0);
    return (call_reqBBS_addRequest_813F9A0_result_reqBBS_addRangeRequests){ R7 };
}

/* reqBBS_addRangeRequests: 0813FA24-0813FA54 THUMB, bn6f reqBBS.s:2890.
 * Queues 48 requests, base .. base+0x2F, where base is the word at A_dword_813FA50.
 * The original's outer loop runs exactly once: r1 goes 0 -> 1 and the loop exits.
 * Final registers: r0 = last request value, r1 = 1, r2 = 0x30, r3 = table address.
 * Flags come from the final CMP r1, #1 (Z and C set). */
#define REQUEST_RANGE_COUNT 0x30

typedef struct {
    u32 r0, r1, r2, r3;
} RangeRegs;

static RangeRegs queue_range_requests(void) {
    u32 base = dword_813FA50;

    for (u32 i = 0; i < REQUEST_RANGE_COUNT; i++)
        call_reqBBS_addRequest_813F9A0_reqBBS_addRangeRequests(base + i);

    RangeRegs regs;
    regs.r0 = base + REQUEST_RANGE_COUNT - 1;   /* last value pushed and restored */
    regs.r1 = 1;                                /* outer loop counter after one pass */
    regs.r2 = REQUEST_RANGE_COUNT;
    regs.r3 = A_dword_813FA50;
    return regs;
}

/* reqBBS_addRangeRequests: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r7 lr */
Next reqBBS_addRangeRequests(void) {
    RangeRegs regs = queue_range_requests();
    R0 = regs.r0;
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    SET_FLAGS_CMP(regs.r1, 1);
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

    regs->Unk_09 = BBS_DISPLAY_SETTING_09;
    regs->Unk_0a = BBS_DISPLAY_SETTING_0A;
    regs->Unk_03 = 0;
    regs->Unk_02 = BBS_DISPLAY_MASK;
    regs->Unk_07 = BBS_DISPLAY_SETTING_06_07;
    regs->Unk_06 = BBS_DISPLAY_SETTING_06_07;
}

static void request_bbs(ReqBBSGui *panel) {
    write_bbs_display_regs();

    /* Advance the request panel once the screen fade has finished. */
    if (!call_IsScreenFadeActive_reqBBS_813FA54()) {
        S2009740 *fade_regs = eToolkit.Unk2009740_Ptr;

        fade_regs->Unk_00 = BBS_FADE_MASK;
        fade_regs->Unk_04 = 0;
        fade_regs->Unk_06 = 0;
        panel->SubsystemJumpTableOffset = BBS_POST_FADE_STATE_OFFSET;
        write_bbs_display_regs();
    }

    call_reqBBS_813F8F0_reqBBS_813FA54(panel);
}

Next reqBBS_813FA54(void) {
    request_bbs(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FAB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_chatbox_reqBBS_80404C0_result_reqBBS_813FAB0;
/* register form: generated wrapper: chatbox_reqBBS_80404C0 has no typed C interface yet */
static inline call_chatbox_reqBBS_80404C0_result_reqBBS_813FAB0 call_chatbox_reqBBS_80404C0_reqBBS_813FAB0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(chatbox_reqBBS_80404C0);
    return (call_chatbox_reqBBS_80404C0_result_reqBBS_813FAB0){ R5 };
}

typedef struct { u32 r5; } call_reqBBS_drawSelectChatbox_result;
/* register form: generated wrapper: reqBBS_drawSelectChatbox has no typed C interface yet */
static inline call_reqBBS_drawSelectChatbox_result call_reqBBS_drawSelectChatbox(void) {
    GUEST_CALL(reqBBS_drawSelectChatbox);
    return (call_reqBBS_drawSelectChatbox_result){ R5 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_changeChatboxHeader_result;
/* register form: generated wrapper: reqBBS_changeChatboxHeader has no typed C interface yet */
static inline call_reqBBS_changeChatboxHeader_result call_reqBBS_changeChatboxHeader(void) {
    GUEST_CALL(reqBBS_changeChatboxHeader);
    return (call_reqBBS_changeChatboxHeader_result){ R5, R10, R11 };
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813FAB0(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* reqBBS_813FAB0 (0813FAB0): per-frame update of the reqBBS screen.
 * Writes the render-info word, nudges two toolkit byte pairs, counts down
 * the request's timer at +8, and opens the chatbox when it runs out.
 * Then calls reqBBS_813F8F0 for the rest of the frame. */

/* Opens the reqBBS chatbox and sets up its header. */
static void reqbbs_open_chatbox(void) {
    /* Chatbox field +0x50 takes the byte at eReqBBSGui+0xF, zero-extended. */
    u32 gui_value = eReqBBSGui.Unk_0F;
    eChatbox.TextParam2 = gui_value;

    call_chatbox_reqBBS_80404C0_reqBBS_813FAB0(A_reqBBS_eTextScript, 6, A_reqBBS_textualShades);
    call_reqBBS_drawSelectChatbox();
    call_reqBBS_changeChatboxHeader();
}

static void reqbbs_813FAB0_body(ReqBBSGui *req) {
    /* Render info word is set to 0x5F40. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = 0x5F40;

    /* Byte +6 goes up by 8; byte +4 gets the new +6 value divided by 16. */
    S2009740 *unk2009740 = eToolkit.Unk2009740_Ptr;
    u32 new_value6 = unk2009740->Unk_06 + 8;
    unk2009740->Unk_06 = new_value6;
    unk2009740->Unk_04 = new_value6 >> 4;

    /* Byte +7 goes down by 8 and byte +6 goes up by 8. */
    S200F3A0 *unk200f3a0 = eToolkit.Unk200f3a0_Ptr;
    unk200f3a0->Unk_07 = unk200f3a0->Unk_07 - 8;
    unk200f3a0->Unk_06 = unk200f3a0->Unk_06 + 8;

    /* Count down the request's timer at +8. When it reaches zero or
     * goes below, open the chatbox and set the state byte to 0x34. */
    s32 countdown = (s32)req->AnimationTimer0 - 1;
    req->AnimationTimer0 = countdown;
    if (countdown <= 0) {
        reqbbs_open_chatbox();
        req->SubsystemJumpTableOffset = 0x34;
    }

    call_reqBBS_813F8F0_reqBBS_813FAB0(req);
}

/* Thin entry point: r5 is the request object. */
Next reqBBS_813FAB0(void) {
    reqbbs_813FAB0_body(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FB24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_813FB24(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_reqBBS_813FB24(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r5; } call_chatbox_reqBBS_80404C0_result_reqBBS_813FB24;
/* register form: generated wrapper: chatbox_reqBBS_80404C0 has no typed C interface yet */
static inline call_chatbox_reqBBS_80404C0_result_reqBBS_813FB24 call_chatbox_reqBBS_80404C0_reqBBS_813FB24(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(chatbox_reqBBS_80404C0);
    return (call_chatbox_reqBBS_80404C0_result_reqBBS_813FB24){ R5 };
}

typedef struct { u32 r5; } call_reqBBS_drawChatbox_dup1_result_reqBBS_813FB24;
/* register form: generated wrapper: reqBBS_drawChatbox_dup1 has no typed C interface yet */
static inline call_reqBBS_drawChatbox_dup1_result_reqBBS_813FB24 call_reqBBS_drawChatbox_dup1_reqBBS_813FB24(void) {
    GUEST_CALL(reqBBS_drawChatbox_dup1);
    return (call_reqBBS_drawChatbox_dup1_result_reqBBS_813FB24){ R5 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_setChatboxHeaderBasedOn_0F_result;
/* register form: generated wrapper: reqBBS_setChatboxHeaderBasedOn_0F has no typed C interface yet */
static inline call_reqBBS_setChatboxHeaderBasedOn_0F_result call_reqBBS_setChatboxHeaderBasedOn_0F(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_setChatboxHeaderBasedOn_0F);
    return (call_reqBBS_setChatboxHeaderBasedOn_0F_result){ R5, R10, R11 };
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_reqBBS_813FB24(void) {
    hide_chatbox_visible(&eToolkit);
}

void load_request_entries(ReqBBSGui *menu);
/* generated wrapper: reqBBS_813FE54 calls its typed function load_request_entries directly (C values, no guest registers) */
static inline void call_reqBBS_813FE54_reqBBS_813FB24(u32 menu) {
    load_request_entries(G(ReqBBSGui, menu));
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813FB24(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

void request_bbs_tile_transfer(void);
/* generated wrapper: reqBBS_81405A4 calls its typed function request_bbs_tile_transfer directly (C values, no guest registers) */
static inline void call_reqBBS_81405A4(void) {
    request_bbs_tile_transfer();
}

typedef struct { u32 r5, r7; } call_reqBBS_813FEB0_result_reqBBS_813FB24;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813FB24 call_reqBBS_813FEB0_reqBBS_813FB24(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813FB24){ R5, R7 };
}

/* Reveal timer: while below 0x40, step it up by 8, mirror it into the
 * high byte, and set the text-box byte to 0x1B. */
static void advance_reveal_timer(void) {
    S2009740 *timer = eToolkit.Unk2009740_Ptr;
    u32 counter = timer->Unk_06;

    if (counter >= 0x40)
        return;

    counter += 8;
    timer->Unk_06 = counter;
    timer->Unk_04 = counter >> 4;

    {
        S200F3A0 *box = eToolkit.Unk200f3a0_Ptr;
        box->Unk_09 = 0x1B;
    }
}

/* Event flag set: show the request text in the chatbox and set the state byte. */
static void open_chatbox(ReqBBSGui *state_ptr) {
    call_chatbox_reqBBS_80404C0_reqBBS_813FB24(A_reqBBS_requestInfo_textOffsets,
                                eReqBBSGui.Unk_0F,
                                A_reqBBS_textualShades);
    state_ptr->SubsystemJumpTableOffset = 0x38;
    call_reqBBS_drawChatbox_dup1_reqBBS_813FB24();
    call_reqBBS_setChatboxHeaderBasedOn_0F((uintptr_t)state_ptr);
}

/* Event flag clear: close the chatbox and set the closing state and timers. */
static void close_chatbox(ReqBBSGui *state_ptr) {
    call_chatbox_8040818_reqBBS_813FB24();
    call_reqBBS_813FE54_reqBBS_813FB24((uintptr_t)state_ptr);

    state_ptr->SubsystemJumpTableOffset = 0x3C;

    {
        S200F3A0 *box = eToolkit.Unk200f3a0_Ptr;
        box->Unk_09 = 0x1B;
    }

    state_ptr->AnimationTimer0 = 6;

    {
        S2009740 *timer = eToolkit.Unk2009740_Ptr;
        timer->Unk_00 = 0xF7;
        timer->Unk_04 = 4;
        timer->Unk_06 = 0x40;
    }
}

/* Finish step used when the mask check fails or after the chatbox is opened. */
static void finish_step_mask_or_open(ReqBBSGui *state_ptr) {
    call_reqBBS_813F8F0_reqBBS_813FB24(state_ptr);
    call_reqBBS_81405A4();
}

/* Finish step used after the chatbox is closed. */
static void finish_step_after_close(ReqBBSGui *state_ptr) {
    call_reqBBS_813F8F0_reqBBS_813FB24(state_ptr);
    call_reqBBS_813FEB0_reqBBS_813FB24((u32)(uintptr_t)state_ptr);
}

/* reqBBS_813FB24: one step of the request-BBS chatbox.
 * state_ptr is the r5 state byte. Advances the reveal timer, then:
 *   mask 8 clear          -> finish (no chatbox change)
 *   mask 8 set, EVENT_173A set   -> open chatbox, finish
 *   mask 8 set, EVENT_173A clear -> close chatbox, finish after close */
static void reqBBS_chatboxStep(ReqBBSGui *state_ptr) {
    advance_reveal_timer();

    if (call_chatbox_mask_eFlags2009F38_reqBBS_813FB24(8)) {
        finish_step_mask_or_open(state_ptr);
        return;
    }

    /* EVENT_173A is passed as r0 = 0x17, r1 = 0x3A. Z set means the flag is clear. */
    if (call_TestEventFlagFromImmediate_reqBBS_813FB24(0x17, 0x3A)) {
        close_chatbox(state_ptr);
        finish_step_after_close(state_ptr);
        return;
    }

    open_chatbox(state_ptr);
    finish_step_mask_or_open(state_ptr);
}

/* reqBBS_813FB24(r5 = state_ptr, lr = return) */
Next reqBBS_813FB24(void) {
    reqBBS_chatboxStep(G(ReqBBSGui, R5));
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

typedef struct { ReqBBSGui *r5; } call_chatbox_8040818_result_reqBBS_813FBC0;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_reqBBS_813FBC0 call_chatbox_8040818_reqBBS_813FBC0(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_reqBBS_813FBC0){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_813FE54_result_reqBBS_813FBC0;
/* register form: generated wrapper: reqBBS_813FE54 has no typed C interface yet */
static inline call_reqBBS_813FE54_result_reqBBS_813FBC0 call_reqBBS_813FE54_reqBBS_813FBC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FE54);
    return (call_reqBBS_813FE54_result_reqBBS_813FBC0){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_813F8F0_result_reqBBS_813FBC0;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_reqBBS_813FBC0 call_reqBBS_813F8F0_reqBBS_813FBC0(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_reqBBS_813FBC0){ G(ReqBBSGui, R5), R10, R11 };
}

void queue_bbs_tile_block_transfer(void);
/* generated wrapper: reqBBS_8140588 calls its typed function queue_bbs_tile_block_transfer directly (C values, no guest registers) */
static inline void call_reqBBS_8140588_reqBBS_813FBC0(void) {
    queue_bbs_tile_block_transfer();
}

/* register form: generated wrapper: reqBBS_814030C has no typed C interface yet */
static inline void call_reqBBS_814030C(void) {
    GUEST_CALL(reqBBS_814030C);
}

typedef struct { u32 r5, r7; } call_reqBBS_813FEB0_result_reqBBS_813FBC0;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813FBC0 call_reqBBS_813FEB0_reqBBS_813FBC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813FBC0){ R5, R7 };
}

/* reqBBS_813FBC0: 0813FBC0-0813FC30 THUMB, bn6f reqBBS.s:3092
 * Steps the chatbox request progress, then either finishes the request
 * (chatbox flag clear) or opens the chatbox window and runs the completion calls.
 * r5 is the request record, passed in. */

#define CHATBOX_PROGRESS_MAX      0x40   /* progress byte at +6 stops stepping here */
#define CHATBOX_PROGRESS_STEP     8
#define CHATBOX_WINDOW_MODE       0x1B   /* mode byte at window_state+9 */
#define CHATBOX_MASK_FLAG         8      /* argument to the chatbox flag test */
#define REQ_STATE_DONE            0x3C   /* request state byte at record+0 */
#define REQ_FRAME_COUNT           6      /* frame counter at record+8 */
#define REQ_LOCK_VALUE            0xF7   /* toolkit lock block byte at +0 */
#define REQ_LOCK_LEVEL            4      /* toolkit lock block byte at +4 */

/* Advance the chatbox progress counter by one step while it is below the maximum.
 * The counter's high nibble is mirrored to +4 and the window mode is set. */
static void advance_chatbox_progress(void) {
    S2009740 *progress_block = eToolkit.Unk2009740_Ptr;
    u8 progress = progress_block->Unk_06;

    if (progress < CHATBOX_PROGRESS_MAX) {
        progress += CHATBOX_PROGRESS_STEP;
        progress_block->Unk_06 = progress;
        progress_block->Unk_04 = progress >> 4;
        eToolkit.Unk200f3a0_Ptr->Unk_09 = CHATBOX_WINDOW_MODE;
    }
}

/* Chatbox request step. r5 is the request record on entry. */
static void chatbox_request_step(ReqBBSGui *r5) {
    advance_chatbox_progress();

    if (call_chatbox_mask_eFlags2009F38_reqBBS_813FBC0(CHATBOX_MASK_FLAG)) {
        /* Flag is set: nothing to open, finish the request without the chatbox. */
        r5 = call_reqBBS_813F8F0_reqBBS_813FBC0(r5).r5;
        call_reqBBS_8140588_reqBBS_813FBC0();
        call_reqBBS_814030C();
        return;
    }

    /* Flag is clear: open the chatbox, mark the request done, and lock the toolkit. */
    r5 = call_chatbox_8040818_reqBBS_813FBC0().r5;
    r5 = call_reqBBS_813FE54_reqBBS_813FBC0((u32)(uintptr_t)r5).r5;

    r5->SubsystemJumpTableOffset = REQ_STATE_DONE;
    eToolkit.Unk200f3a0_Ptr->Unk_09 = CHATBOX_WINDOW_MODE;
    r5->AnimationTimer0 = REQ_FRAME_COUNT;

    {
        S2009740 *lock_block = eToolkit.Unk2009740_Ptr;
        lock_block->Unk_00 = REQ_LOCK_VALUE;
        lock_block->Unk_04 = REQ_LOCK_LEVEL;
        lock_block->Unk_06 = CHATBOX_PROGRESS_MAX;
    }

    r5 = call_reqBBS_813F8F0_reqBBS_813FBC0(r5).r5;
    call_reqBBS_813FEB0_reqBBS_813FBC0((u32)(uintptr_t)r5);
}

/* Thin adapter: r5 is the only input; r0 is clobbered and no flags are returned. */
Next reqBBS_813FBC0(void) {
    chatbox_request_step(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FC30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ReqBBSGui *r5; u32 r7; } call_reqBBS_813FEB0_result_reqBBS_813FC30;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813FC30 call_reqBBS_813FEB0_reqBBS_813FC30(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813FC30){ G(ReqBBSGui, R5), R7 };
}

ReqBBSGui *reqBBS_drawRequestPanel(ReqBBSGui *panel);
/* generated wrapper: reqBBS_813F8F0 calls its typed function reqBBS_drawRequestPanel directly (C values, no guest registers) */
static inline void call_reqBBS_813F8F0_reqBBS_813FC30(ReqBBSGui *panel) {
    reqBBS_drawRequestPanel(panel);
}

/* Request-state step for the BBS request. Advances the toolkit's frame counter
 * and the sprite, counts the request timer down, and on expiry resets the
 * request and the sprite before the final call. */
static void request_bbs_step(ReqBBSGui *request) {
    /* Drop the toolkit's counter by 8 and store its high nibble alongside it.
     * The counter stays 32-bit so the shift sees the same bits as the original. */
    S2009740 *toolkit_state = eToolkit.Unk2009740_Ptr;
    u32 counter = toolkit_state->Unk_06 - 8;
    toolkit_state->Unk_06 = counter;
    toolkit_state->Unk_04 = counter >> 4;

    /* Set the sprite's animation frame and nudge its position by 8 units. */
    S200F3A0 *sprite = eToolkit.Unk200f3a0_Ptr;
    sprite->Unk_09 = 0x1B;
    sprite->Unk_07 = sprite->Unk_07 + 8;
    sprite->Unk_06 = sprite->Unk_06 - 8;

    /* Count the request timer down; keep waiting while it is still positive. */
    s32 timer = (s32)request->AnimationTimer0 - 1;
    request->AnimationTimer0 = timer;
    if (timer <= 0) {
        /* Timer expired: switch the request to phase 4 and run the reset step. */
        request->SubsystemJumpTableOffset = 4;
        request = call_reqBBS_813FEB0_reqBBS_813FC30((u32)(uintptr_t)request).r5;

        /* The original reads the sprite through the toolkit pointer in r7 here,
         * and r7 holds the toolkit at this point, so read it through A_eToolkit. */
        S200F3A0 *reset_sprite = eToolkit.Unk200f3a0_Ptr;
        reset_sprite->Unk_09 = 0x3F;
        reset_sprite->Unk_0a = 0x3F;
        reset_sprite->Unk_03 = 0xFF;
        reset_sprite->Unk_02 = 0;
        reset_sprite->Unk_07 = 0xFF;
        reset_sprite->Unk_06 = 0;
    }

    call_reqBBS_813F8F0_reqBBS_813FC30(request);
}

/* reqBBS_813FC30: r5 = request pointer. The outputs r10/r11 are left by the
 * final callee, and the flags are clobbered, so nothing else is written. */
Next reqBBS_813FC30(void) {
    request_bbs_step(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FC8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; ReqBBSGui *r5; } call_reqBBS_81408F0_result;
/* register form: generated wrapper: reqBBS_81408F0 has no typed C interface yet */
static inline call_reqBBS_81408F0_result call_reqBBS_81408F0(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_81408F0);
    return (call_reqBBS_81408F0_result){ R0, G(ReqBBSGui, R5) };
}

typedef struct { u32 r2, r3, r4; OverworldNPCObject *r5; u32 r6, r7; bool v; } call_chatbox_runScript_result_reqBBS_813FC8C;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_reqBBS_813FC8C call_chatbox_runScript_reqBBS_813FC8C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_reqBBS_813FC8C){ R2, R3, R4, G(OverworldNPCObject, R5), R6, R7, OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_813FC8C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { ReqBBSGui *r5; } call_chatbox_8040818_result_reqBBS_813FC8C;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_reqBBS_813FC8C call_chatbox_8040818_reqBBS_813FC8C(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_reqBBS_813FC8C){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_813FE54_result_reqBBS_813FC8C;
/* register form: generated wrapper: reqBBS_813FE54 has no typed C interface yet */
static inline call_reqBBS_813FE54_result_reqBBS_813FC8C call_reqBBS_813FE54_reqBBS_813FC8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FE54);
    return (call_reqBBS_813FE54_result_reqBBS_813FC8C){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_813F8F0_result_reqBBS_813FC8C;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_reqBBS_813FC8C call_reqBBS_813F8F0_reqBBS_813FC8C(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_reqBBS_813FC8C){ G(ReqBBSGui, R5), R10, R11 };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_8140588_result_reqBBS_813FC8C;
/* register form: generated wrapper: reqBBS_8140588 has no typed C interface yet */
static inline call_reqBBS_8140588_result_reqBBS_813FC8C call_reqBBS_8140588_reqBBS_813FC8C(void) {
    GUEST_CALL(reqBBS_8140588);
    return (call_reqBBS_8140588_result_reqBBS_813FC8C){ G(ReqBBSGui, R5) };
}

/* register form: generated wrapper: reqBBS_81402CC has no typed C interface yet */
static inline void call_reqBBS_81402CC_reqBBS_813FC8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_81402CC);
}

typedef struct { u32 r5, r7; } call_reqBBS_813FEB0_result_reqBBS_813FC8C;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813FC8C call_reqBBS_813FEB0_reqBBS_813FC8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813FC8C){ R5, R7 };
}

/* Tail for "nothing to show": refresh the three idle sub-states. */
static void reqBBS_refresh_idle(ReqBBSGui *state) {
    state = call_reqBBS_813F8F0_reqBBS_813FC8C(state).r5;
    state = call_reqBBS_8140588_reqBBS_813FC8C().r5;
    call_reqBBS_81402CC_reqBBS_813FC8C((u32)(uintptr_t)state);
}

/* Tail after the menu has been opened. */
static void reqBBS_refresh_menu(ReqBBSGui *state) {
    state = call_reqBBS_813F8F0_reqBBS_813FC8C(state).r5;
    call_reqBBS_813FEB0_reqBBS_813FC8C((u32)(uintptr_t)state);
}

/* One step of the BBS request state machine.
 * Advances the request timer by 8 (up to 0x40). If a reply is waiting, plays its
 * text script. Otherwise, once the menu is ready, opens it and arms the timer. */
static void reqBBS_step(u32 state, Toolkit *toolkit) {
    S2009740 *timer = toolkit->Unk2009740_Ptr;

    /* Advance the timer while it is below 0x40 and mirror it into the display. */
    u32 progress = timer->Unk_06;
    if (progress < 0x40) {
        progress += 8;
        timer->Unk_06 = progress;
        timer->Unk_04 = progress >> 4;
        toolkit->Unk200f3a0_Ptr->Unk_09 = 0x1B;
    }

    /* A reply is waiting: play its script, then go idle. */
    call_reqBBS_81408F0_result reply = call_reqBBS_81408F0(G(ReqBBSGui, state));
    state = (u32)(uintptr_t)reply.r5;
    if (reply.r0 != 0) {
        call_chatbox_runScript_result_reqBBS_813FC8C script =
            call_chatbox_runScript_reqBBS_813FC8C(A_reqBBS_eTextScript, reply.r0);
        state = (u32)(uintptr_t)script.r5;
        ST8(state, 0x44);
        reqBBS_refresh_idle(G(ReqBBSGui, state));
        return;
    }

    /* No reply: open the menu only when the mask check says it is ready. */
    bool menu_ready =
        call_chatbox_mask_eFlags2009F38_reqBBS_813FC8C(8);
    if (menu_ready) {
        reqBBS_refresh_idle(G(ReqBBSGui, state));
        return;
    }

    state = (u32)(uintptr_t)call_chatbox_8040818_reqBBS_813FC8C().r5;
    state = (u32)(uintptr_t)call_reqBBS_813FE54_reqBBS_813FC8C(state).r5;
    ST8(state, 0x14);
    toolkit->Unk200f3a0_Ptr->Unk_09 = 0x1B;
    ST8(state + 8, 6);

    /* Re-arm the timer block for the next request cycle. */
    timer = toolkit->Unk2009740_Ptr;
    timer->Unk_00 = 0xF7;
    timer->Unk_04 = 4;
    timer->Unk_06 = 0x40;
    reqBBS_refresh_menu(G(ReqBBSGui, state));
}

Next reqBBS_813FC8C(void) {
    reqBBS_step(R5, G(Toolkit, R10));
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

typedef struct { ReqBBSGui *r5; } call_chatbox_8040818_result_reqBBS_813FD14;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_reqBBS_813FD14 call_chatbox_8040818_reqBBS_813FD14(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_reqBBS_813FD14){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_813FE54_result_reqBBS_813FD14;
/* register form: generated wrapper: reqBBS_813FE54 has no typed C interface yet */
static inline call_reqBBS_813FE54_result_reqBBS_813FD14 call_reqBBS_813FE54_reqBBS_813FD14(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FE54);
    return (call_reqBBS_813FE54_result_reqBBS_813FD14){ G(ReqBBSGui, R5) };
}

typedef struct { ReqBBSGui *r5; u32 r10, r11; } call_reqBBS_813F8F0_result_reqBBS_813FD14;
/* register form: generated wrapper: reqBBS_813F8F0 has no typed C interface yet */
static inline call_reqBBS_813F8F0_result_reqBBS_813FD14 call_reqBBS_813F8F0_reqBBS_813FD14(ReqBBSGui *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(reqBBS_813F8F0);
    return (call_reqBBS_813F8F0_result_reqBBS_813FD14){ G(ReqBBSGui, R5), R10, R11 };
}

typedef struct { u32 r5, r7; } call_reqBBS_813FEB0_result_reqBBS_813FD14;
/* register form: generated wrapper: reqBBS_813FEB0 has no typed C interface yet */
static inline call_reqBBS_813FEB0_result_reqBBS_813FD14 call_reqBBS_813FEB0_reqBBS_813FD14(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813FEB0);
    return (call_reqBBS_813FEB0_result_reqBBS_813FD14){ R5, R7 };
}

/* reqBBS_813FD14: 0813FD14-0813FDA8 THUMB, bn6f reqBBS.s:3158
 *
 * entry   = request entry pointer (r5)
 * toolkit = toolkit base pointer (r10)
 *
 * While the request counter is below 0x40, advance it by 8 and mirror
 * its high nibble. Then, if the chatbox mask is set, send the request
 * and reset the toolkit state. Otherwise just run the request pump. */
static void req_bbs_step(ReqBBSGui *entry, Toolkit *toolkit) {
    S2009740 *state = toolkit->Unk2009740_Ptr;
    u32 counter = state->Unk_06;
    S200F3A0 *gui;

    if (counter < 0x40) {
        counter += 8;
        state->Unk_06 = counter;
        state->Unk_04 = counter >> 4;
        gui = toolkit->Unk200f3a0_Ptr;
        gui->Unk_09 = 0x1B;
    }

    if (call_chatbox_mask_eFlags2009F38_reqBBS_813FD14(8)) {
        /* Mask clear: nothing to send, just run the request pump. */
        call_reqBBS_813F8F0_reqBBS_813FD14(entry);
        return;
    }

    /* Mask set: send the request. The callees can change memory and
     * the entry pointer, so re-read both after each call. */
    entry = call_chatbox_8040818_reqBBS_813FD14().r5;
    entry = call_reqBBS_813FE54_reqBBS_813FD14((u32)(uintptr_t)entry).r5;

    entry->SubsystemJumpTableOffset = 0x14;
    gui = toolkit->Unk200f3a0_Ptr;
    gui->Unk_09 = 0x1B;
    entry->AnimationTimer0 = 6;

    state = toolkit->Unk2009740_Ptr;
    state->Unk_00 = 0xF7;
    state->Unk_04 = 4;
    state->Unk_06 = 0x40;

    entry = call_reqBBS_813F8F0_reqBBS_813FD14(entry).r5;
    call_reqBBS_813FEB0_reqBBS_813FD14((u32)(uintptr_t)entry);
}

/* reqBBS_813FD14: r5 r10 in; r10 r11 out (left by the callees). */
Next reqBBS_813FD14(void) {
    req_bbs_step(G(ReqBBSGui, R5), G(Toolkit, R10));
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

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6; } call_reqBBS_8140600_result;
/* register form: generated wrapper: reqBBS_8140600 has no typed C interface yet */
static inline call_reqBBS_8140600_result call_reqBBS_8140600(void) {
    GUEST_CALL(reqBBS_8140600);
    return (call_reqBBS_8140600_result){ R4, R5, R6 };
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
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
 *   3. reqBBS_8140600 sets up the scene state,
 *   4. clear the GFX area at 0x30025c0 and run battle_resetEStructRecords_8046664.
 *
 * The original pushes r5 around the calls and pops it back, so r5 comes out
 * exactly as it went in. r10 is untouched throughout.
 */
ReqBBSGui *reqBBS_813FDA8_init(ReqBBSGui *r5_in) {
    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();

    call_decompAndCopyData(A_byte_813FDCC);

    call_reqBBS_8140600();
    call_ZeroFillGFX30025c0();
    call_sub_8046664();

    return r5_in;   /* r5 was pushed on entry and popped on exit */
}

/* reqBBS_813FDA8(r10, lr) -> r5 (r5 unchanged; r0-r3, lr and flags clobbered) */
Next reqBBS_813FDA8(void) {
    R5 = (u32)(uintptr_t)reqBBS_813FDA8_init(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FE54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill_reqBBS_813FE54(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

typedef struct { u32 r0, r5, r6, r7; } call_reqBBS_8140604_result;
/* register form: generated wrapper: reqBBS_8140604 has no typed C interface yet */
static inline call_reqBBS_8140604_result call_reqBBS_8140604(u32 r3, u32 r5, u32 r7) {
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(reqBBS_8140604);
    return (call_reqBBS_8140604_result){ R0, R5, R6, R7 };
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_813FE54(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    REQUEST_SLOTS     = 0x30,  /* size of the request entry list */
    REQUEST_NO_ENTRY  = 0x2F,  /* filler ID for unused slots */

    /* BBS menu state (r5) */
    BBS_STATE         = 0x00,
    BBS_FLAGGED_COUNT = 0x05,
    BBS_ENTRY_COUNT   = 0x1E,
    BBS_BOARD_INFO    = 0x28,

    /* board descriptor pointed to by BBS_BOARD_INFO */
    BOARD_FIRST_FLAG  = 0x0C,
    BOARD_COUNT_PTR   = 0x1C,
    BOARD_ENTRY_IDS   = 0x24
};

/* register form: reqBBS_8140604 takes the list slot in r7, which this function
 * must hand back to its caller unchanged, so r7 is saved around the call. */
static void process_request_entry(u32 entry_id, u32 menu, u32 slot) {
    u32 caller_r7 = R7;
    call_reqBBS_8140604(entry_id, menu, slot);
    R7 = caller_r7;
}

/* Build the request board's entry list (in reverse of the source order), then
 * count how many of the board's 0x30 event flags are set. */
void load_request_entries(ReqBBSGui *menu) {
    call_ByteFill_reqBBS_813FE54(reqBBS_eRequestEntriesIDs, REQUEST_SLOTS, REQUEST_NO_ENTRY);

    Rec_load_request_entries_board *board = G(Rec_load_request_entries_board, menu->TwoTextRelatedPointers);
    u32 remaining = LD32(board->unk_1C);
    menu->TotalNewRequests = remaining;

    u8 *source_ids = G(u8, board->unk_24);
    u8 *slot = reqBBS_eRequestEntriesIDs;
    while ((s32)remaining >= 1) {
        remaining--;
        u32 entry_id = source_ids[remaining];
        *slot = entry_id;
        if (menu->SubsystemJumpTableOffset == 0)
            process_request_entry(entry_id, (uintptr_t)menu, (uintptr_t)slot);
        slot++;
    }

    u32 first_flag = LD32(menu->TwoTextRelatedPointers + BOARD_FIRST_FLAG);
    u32 flagged = 0;
    if (menu->TotalNewRequests != 0) {
        for (u32 i = 0; i < REQUEST_SLOTS; i++) {
            if (!call_TestEventFlag_reqBBS_813FE54(first_flag + i))  /* Z clear: flag is set */
                flagged++;
        }
    }
    menu->NumNewRequests = flagged;
}

/* reqBBS_813FE54(r5 = BBS menu state); r5 is left unchanged */
Next reqBBS_813FE54(void) {
    load_request_entries(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_813FEB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_reqBBS_813FEB0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_reqBBS_813FEB0 call_CopyBackgroundTiles_reqBBS_813FEB0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_reqBBS_813FEB0){ R6, R7 };
}

typedef struct { u32 r1, r2; bool c, v; } call_call_sub_3005EBA_result_reqBBS_813FEB0;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_reqBBS_813FEB0 call_call_sub_3005EBA_reqBBS_813FEB0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_reqBBS_813FEB0){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers the caller expects to get back; the tile-copy calls overwrite both. */
typedef struct {
    u32 kept_r4;
    ReqBBSGui *menu;
} RequestBbsDrawResult;

/* Draw the BBS request screen's background layers:
 *  - a fixed 23x16 tile panel at (5, 3) in tile block 2,
 *  - the full 30x20 screen tilemap from the menu's graphics table in tile block 1,
 *  - then run call_sub_3005EBA over the 30x20 screen area of tile block 3 with value 0.
 * caller_r4 and menu are handed back unchanged. */
static RequestBbsDrawResult draw_request_bbs_background(ReqBBSGui *menu, u32 caller_r4) {
    call_CopyBackgroundTiles_reqBBS_813FEB0(5, 3, 2, A_tileIds_813EF4C, 23, 16);

    Rec_draw_request_bbs_background_gfx_table *gfx_table = G(Rec_draw_request_bbs_background_gfx_table, menu->TwoTextRelatedPointers);
    u32 screen_tile_ids = gfx_table->unk_28;
    call_CopyBackgroundTiles_reqBBS_813FEB0(0, 0, 1, screen_tile_ids, 30, 20);

    call_call_sub_3005EBA_reqBBS_813FEB0(0, 0, 3, 0, 30, 20);

    RequestBbsDrawResult result = { caller_r4, menu };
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
typedef struct { u32 r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_reqBBS_renderRequestNames;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_reqBBS_renderRequestNames call_renderTextGfx_8045F8C_reqBBS_renderRequestNames(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_reqBBS_renderRequestNames){ R8, R9, R10, R11, R12 };
}

#define REQBBS_NAME_COUNT   8
#define REQBBS_NAME_STRIDE  0x800   /* bytes between name slots in both buffers (0x80 << 4) */
#define REQBBS_NAME_STYLE   0x17
#define REQBBS_NAME_FLAG    1

/* Renders the 8 request names for entry_index into the decomp buffer and VRAM.
 * owner is the caller's object; its +0x28 field points at the request data.
 * The original's epilogue restores the entry r5, so it is not returned here. */
static void render_request_names(u32 entry_index, Rec_render_request_names_owner *owner) {
    u8 *request_table = &reqBBS_eRequestEntriesIDs[entry_index];
    u32 request_data = *owner->unk_28;
    u32 dest_gfx = A_eDecompBuffer2013A00;
    u32 dest_vram = 0x6004000;
    u32 i;

    for (i = 0; i < REQBBS_NAME_COUNT; i++) {
        u32 request_id = request_table[i];
        call_renderTextGfx_8045F8C_reqBBS_renderRequestNames(request_data, request_id, dest_gfx, dest_vram,
                                   REQBBS_NAME_STYLE, REQBBS_NAME_FLAG,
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

/* ── sub_813FF30 ── */
/* sub_813FF30: 0813FF30-0813FF32 THUMB. A bare push {r4-r7,lr} / pop {r4-r7,pc} pair.
 * The callee-saved registers are restored to their entry values and control returns
 * to the caller, so there is no game-state effect. The byte tables that follow
 * (byte_813FF48, byte_813FFC8) are data, not code, and are not part of this routine. */
static void return_to_caller_unchanged_sub_813FF30(void) {
    /* Nothing to do: the saved registers are restored unchanged on the way out. */
}

/* sub_813FF30(lr) -> returns to lr, r4-r7 preserved */
Next sub_813FF30(void) {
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

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_reqBBS_anim_814004C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_reqBBS_anim_814004C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

/* For each of 8 BBS request entries on the current sub-screen, check its
 * event flag: if set, draw the entry's 2x2 tile block; if clear, blank it.
 * Then redraw the bottom border row. The BBS state object (r5) is returned
 * unchanged; all other registers are restored by the adapter. */
static Rec_draw_bbs_request_tiles_bbs_state *draw_bbs_request_tiles(Rec_draw_bbs_request_tiles_bbs_state *bbs_state, Toolkit *toolkit) {
    u32 entry_base = bbs_state->unk_24;
    u32 frame = LD16(toolkit->CurFramePtr);
    u32 palette_off = (frame & 0x1F) << 2;
    u32 tile_ids = pt_81400C8[palette_off / sizeof(*pt_81400C8)];

    for (u32 i = 0; i < 8; i++) {
        u32 flag_base = bbs_state->unk_28->unk_0C;
        u32 event_flag = LD8(A_reqBBS_eRequestEntriesIDs + entry_base + i) + flag_base;

        if (!call_TestEventFlag_reqBBS_anim_814004C(event_flag))
            call_CopyBackgroundTiles_reqBBS_anim_814004C(2, 2 * i + 3, 2, tile_ids, 2, 2);
        else
            call_call_sub_3005EBA_reqBBS_anim_814004C(2, 2 * i + 3, 2, 0, 2, 2);
    }

    /* Bottom border row */
    call_CopyBackgroundTiles_reqBBS_anim_814004C(0x15, 0, 2, tile_ids, 2, 2);

    return bbs_state;
}

Next reqBBS_anim_814004C(void) {
    u32 s0 = R0, s1 = R1, s2 = R2, s3 = R3, s4 = R4, s6 = R6, s7 = R7;
    R5 = (u32)(uintptr_t)draw_bbs_request_tiles(G(Rec_draw_bbs_request_tiles_bbs_state, R5), G(Toolkit, R10));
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

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_reqBBS_renderRequestStatus(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

#define REQUEST_ROWS 8

enum {
    oReqBBSGui_TextualPointers = 0x28,
    /* Event-flag base numbers in the board's pointer table; a request's ID is added to them. */
    oReqBBSPointers_SecondStatusFlags = 0x10,
    oReqBBSPointers_FirstStatusFlags = 0x14
};

/* True if the status flag for the request listed at `entry` is set, using the
 * flag base found at `flagBaseOffset` in the board's pointer table. */
static bool request_status_flag_set(ReqBBSGui *gui_addr, u32 entry, u32 flagBaseOffset) {
    ReqBBSGui *gui = gui_addr;
    u32 flagBase = LD32(gui->TwoTextRelatedPointers + flagBaseOffset);
    u32 requestId = reqBBS_eRequestEntriesIDs[entry];

    return !call_TestEventFlag_reqBBS_renderRequestStatus(requestId + flagBase);
}

/* Draw the 2x2-tile status mark next to each of the eight visible requests.
 * The first status takes priority over the second; rows with neither are left alone.
 * Returns the GUI pointer, which stays in r5. */
static ReqBBSGui *render_request_status(ReqBBSGui *gui) {
    u32 pagePos = gui->PagePos;

    for (u32 row = 0; row < REQUEST_ROWS; row++) {
        u32 entry = pagePos + row;
        u32 tileY = row * 2 + 3;

        if (request_status_flag_set(gui, entry, oReqBBSPointers_FirstStatusFlags))
            call_CopyBackgroundTiles_reqBBS_renderRequestStatus(2, tileY, 2, A_byte_8140238, 2, 2);
        else if (request_status_flag_set(gui, entry, oReqBBSPointers_SecondStatusFlags))
            call_CopyBackgroundTiles_reqBBS_renderRequestStatus(2, tileY, 2, A_byte_8140244, 2, 2);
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

/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_reqBBS_renderRankStars(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* reqBBS_renderRankStars: render rank-star overlays on the request BBS page.
 * For each of the 8 request slots on the current page, if the slot's event flag
 * is set, prepare a 32×32 tile block and fill it with one star tile column per
 * earned rank star. The star count comes from byte_813F380 indexed by the
 * request-entry id; the tile id block is the constant dword_81402C8.
 * Input: gui (r5) – pointer to reqBBS GUI state. */
static void render_rank_stars(ReqBBSGui *gui) {
    /* register form: wrappers pass arguments through R4-R7, which callees may
     * clobber; the contract lists all four as preserved, so save and restore. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    u32 page_pos = LD16((u32)(uintptr_t)gui + oReqBBSGui_PagePos);

    for (u32 slot = 0; slot < 8; slot++) {
        Rec_render_rank_stars_text_ptrs *text_ptrs = G(Rec_render_rank_stars_text_ptrs, LD32((u32)(uintptr_t)gui + 0x28));           /* reqBBS_textualPointers */
        u32 event_base = LD32((u32)(uintptr_t)text_ptrs + 8);
        u32 entry_id   = LD8(A_reqBBS_eRequestEntriesIDs + page_pos + slot);
        u32 flag       = entry_id + event_base;

        if (!call_TestEventFlag_reqBBS_renderRankStars(flag)) {
            /* Prepare tile block 2 at column 0x16, row (2*slot + 3). */
            call_call_sub_3005EBA(0x16, 2 * slot + 3, 2, 0, 5, 2);

            /* stars = rank byte for this request + 1 (always >= 1). */
            u32 stars = (u32)LD8(A_byte_813F380 + entry_id) + 1;
            for (u32 j = 0; j < stars; j++) {
                call_CopyBackgroundTiles_reqBBS_renderRankStars(0x1a - j, 2 * slot + 3, 2,
                                         A_dword_81402C8, 1, 2);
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
/* generated wrapper: reqBBS_81408C8 calls its typed function reqBBS_selected_entry_id directly (C values, no guest registers) */
static inline u32 call_reqBBS_81408C8_reqBBS_81402CC(ReqBBSGui *board_state) {
    return reqBBS_selected_entry_id(board_state);
}

typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result_reqBBS_81402CC;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_reqBBS_81402CC call_CopyBackgroundTiles_reqBBS_81402CC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_reqBBS_81402CC){ R2, R3 };
}

/* reqBBS_81402CC (081402CC): loads a run of background tile rows, one 32x32
 * tile block at a time. The row count comes from a lookup table indexed by the
 * value reqBBS_81408C8 returns in r0 (stored as count - 1). */
static void load_bbs_tile_rows(ReqBBSGui *selector) {
    u32 lookup = call_reqBBS_81408C8_reqBBS_81402CC(selector);

    /* The table stores count - 1, and the original adds 1, so the count is 1..256. */
    u32 rowCount = (u32)byte_813F380[lookup] + 1;

    /* Rows fill from the bottom of the block upward. */
    for (u32 row = 0; row < rowCount; row++) {
        call_CopyBackgroundTiles_reqBBS_81402CC(0x1A - row, 6, 1, A_dword_8140308, 1, 2);
    }
}

/* reqBBS_81402CC(r5 = selector) -> no results.
 * register form: the CopyBackgroundTiles wrapper loads r4 and r5 with its own
 * arguments, but the original restores r4-r5 from the stack before returning,
 * so the adapter saves them on entry and writes them back after the call. */
Next reqBBS_81402CC(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    load_bbs_tile_rows(G(ReqBBSGui, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_814030C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result_reqBBS_814030C;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_reqBBS_814030C call_CopyBackgroundTiles_reqBBS_814030C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_reqBBS_814030C){ R2, R3 };
}

/* Draws the reqBBS tile rows. The row count is table[gui[0xF]] + 1, so the
 * loop always runs at least once; the original's zero test can never fire
 * because a byte plus one is never zero, so it is omitted. */
static void draw_reqbbs_tile_rows(void) {
    u32 gui_index = eReqBBSGui.Unk_0F;
    u32 row_count = byte_813F380[gui_index] + 1;

    /* Each row copies one 1x2 strip of tiles, counting j down from 0x1A. */
    for (u32 row = 0; row < row_count; row++) {
        call_CopyBackgroundTiles_reqBBS_814030C(0x1A - row, 6, 1, A_dword_8140354, 1, 2);
    }
}

/* reqBBS_814030C: no inputs, no outputs, no flags. The tile-copy wrapper
 * overwrites r4 and r5 as its arguments, so restore them as the original's
 * push/pop does. */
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
static inline void call_reqBBS_81403A8(u32 unused_r2, ReqBBSGui *menuState) {
    reqBBS_run((u8 *)(uintptr_t)menuState);
}

void reqBBS_setup_chatbox(ReqBBSGui *state, u32 r2);
/* generated wrapper: reqBBS_8140414 calls its typed function reqBBS_setup_chatbox directly (C values, no guest registers) */
static inline void call_reqBBS_8140414(u32 r2, ReqBBSGui *state) {
    reqBBS_setup_chatbox(state, r2);
}

typedef struct { u32 r8, r9, r10, r11; } call_reqBBS_81403C0_result;
/* register form: generated wrapper: reqBBS_81403C0 has no typed C interface yet */
static inline call_reqBBS_81403C0_result call_reqBBS_81403C0(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(reqBBS_81403C0);
    return (call_reqBBS_81403C0_result){ R8, R9, R10, R11 };
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u32 base);
/* generated wrapper: menu_adjustCursorOrValue_811F7F8 calls its typed function adjust_menu_cursor directly (C values, no guest registers) */
static inline void call_sub_811F7F8(u32 keys, u32 options, u32 mode, u32 menuOffset, u32 base) {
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
static void reqBBS_8140358_impl(u32 input_r2, ReqBBSGui *input_r5, Toolkit *input_r10) {
    Joypad *joypad = input_r10->JoypadPtr;
    u32 pressed = joypad->Pressed;

    /* R button: open / refresh the BBS screen. */
    if (pressed & 2) {
        call_reqBBS_81403A8(input_r2, input_r5);
        return;
    }

    /* If the per-slot action counter is zero there is nothing to dispatch. */
    if (input_r5->TotalNewRequests == 0)
        return;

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
        call_sub_811F7F8(held, 8, 0, 0, (u32)(uintptr_t)input_r5);
        /* The original uses r7 (the joypad pointer) for the byte value. */
        input_r5->UnkState_0B = (u32)(uintptr_t)joypad;
    }
}

/* register form: original push {r4-r7,lr}/pop {r4-r7,pc} protects R4-R7
 * across callee wrappers that may clobber them (reqBBS_8140414, reqBBS_81403C0
 * do not SYNC_SNAP R4/R7); reproduce the protection without stack writes. */
Next reqBBS_8140358(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R8 = R0;  /* mov r8, r0 at entry; r8 is not restored, and the callees (reqBBS_81403C0 ... renderTextGfx) save/restore it */
    reqBBS_8140358_impl(R2, G(ReqBBSGui, R5), G(Toolkit, R10));
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81403A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fadeValue1, leftoverSoundArg, fadeValue3, menuStateAddr; } call_SetScreenFade_result_reqBBS_81403A8;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_reqBBS_81403A8 call_SetScreenFade_reqBBS_81403A8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_reqBBS_81403A8){ R1, R2, R3, R5 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_reqBBS_81403A8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Request handler for the BBS menu: start a screen fade, mark the caller's
 * menu-state byte as "leaving", and play the "unselect" sound.
 *
 * The sound call receives the second argument exactly as the screen fade
 * setup left it behind. */
void reqBBS_run(u8 *menuState) {
    enum {
        BBS_EXIT_FADE_ID = 0xC,
        BBS_EXIT_FADE_SPEED = 0x10,
        MENU_STATE_LEAVING = 8
    };

    call_SetScreenFade_result_reqBBS_81403A8 fade =
        call_SetScreenFade_reqBBS_81403A8(BBS_EXIT_FADE_ID, BBS_EXIT_FADE_SPEED);

    *menuState = MENU_STATE_LEAVING;

    call_PlaySoundEffect_reqBBS_81403A8(SOUND_UNSELECT_68, fade.leftoverSoundArg);
}

/* reqBBS_81403A8(r5 = menu state byte pointer) -> r10 (as PlaySoundEffect leaves it) */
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

typedef struct { u32 r4, r6, r7; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA_reqBBS_81403C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R4, R6, R7 };
}

typedef struct { Rec_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_81403C0_r10 *r10; u32 r11; } call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_81403C0;
/* register form: generated wrapper: reqBBS_renderSelectedEntry_HeaderText has no typed C interface yet */
static inline call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_81403C0 call_reqBBS_renderSelectedEntry_HeaderText_reqBBS_81403C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_renderSelectedEntry_HeaderText);
    return (call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_81403C0){ G(Rec_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_81403C0_r10, R10), R11 };
}

/* BBS entry-open handler (0x81403C0): stamp the state byte, configure the
 * window-animation slot, play SELECT, launch the easing pass, redraw the
 * header text, then reset the message-box pointer. */

typedef struct { u32 r10; u32 r11; } ReqBBSSelResult;

static ReqBBSSelResult reqBBS_open_selection(ReqBBSGui *r5, Toolkit *r10, u32 r2) {
    /* State byte 0x18 = "opening" */
    r5->SubsystemJumpTableOffset = 0x18;

    /* Window animation struct lives at the toolkit pointer + field offset */
    S200F3A0 *win = r10->Unk200f3a0_Ptr;
    win->Unk_09 = 0x1B;
    win->Unk_0a = 0x36;
    win->Unk_03 = 0x00;
    win->Unk_02 = 0xFF;
    win->Unk_07 = 0x50;
    win->Unk_06 = 0x50;

    /* SELECT sound – PlaySoundEffect touches r5/r10 but the wrapper restores them */
    (void)call_PlaySoundEffect_reqBBS_81403C0(SOUND_SELECT_67, r2);

    /* Sub-state field 8 = 6 (animation phase) */
    r5->AnimationTimer0 = 6;

    /* Easing / layout pass: 0×0 offset, size 3, 0×0 base, 0x1E×0x14 grid */
    (void)call_call_sub_3005EBA_reqBBS_81403C0(0, 0, 3, 0, 0x1E, 0x14);

    /* Render the header text; yields the updated toolkit pointer (r10) and r11 */
    call_reqBBS_renderSelectedEntry_HeaderText_result_reqBBS_81403C0 hdr =
        call_reqBBS_renderSelectedEntry_HeaderText_reqBBS_81403C0((u32)(uintptr_t)r5);

    /* Message box (toolkit_new + 0x20): mark "ready", clear active-slot bytes */
    Rec_reqBBS_open_selection_box *box = G(Rec_reqBBS_open_selection_box, hdr.r10->unk_20);
    box->unk_00 = 0xF7;
    box->unk_04 = 0x00;
    box->unk_06 = 0x00;

    return (ReqBBSSelResult){ (u32)(uintptr_t)hdr.r10, hdr.r11 };
}

Next reqBBS_81403C0(void) {
    ReqBBSSelResult res = reqBBS_open_selection(G(ReqBBSGui, R5), G(Toolkit, R10), R2);
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140414 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_reqBBS_8140414(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r2, r4, r6, r7; } call_call_sub_3005EBA_result_reqBBS_8140414;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_reqBBS_8140414 call_call_sub_3005EBA_reqBBS_8140414(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_reqBBS_8140414){ R2, R4, R6, R7 };
}

typedef struct { u32 r5, r10, r11; } call_reqBBS_changeChatboxHeader_result_reqBBS_8140414;
/* register form: generated wrapper: reqBBS_changeChatboxHeader has no typed C interface yet */
static inline call_reqBBS_changeChatboxHeader_result_reqBBS_8140414 call_reqBBS_changeChatboxHeader_reqBBS_8140414(void) {
    GUEST_CALL(reqBBS_changeChatboxHeader);
    return (call_reqBBS_changeChatboxHeader_result_reqBBS_8140414){ R5, R10, R11 };
}

#define CHATBOX_CURSOR_OFFSET   0x4C
#define CHATBOX_SPEED_OFFSET    0x54
#define STATE_FIELD_A           0xD
#define STATE_FIELD_B           0xE

/* register form: call_sub_3005EBA takes its 6th argument in r5, so the wrapper
 * overwrites r5 (the state pointer). The original pushes r5 before the call and
 * pops it after, and reqBBS_changeChatboxHeader reads r5 right afterwards, so
 * r5 has to be restored here. */
static void open_window_keep_r5(void) {
    u32 savedState = R5;
    call_call_sub_3005EBA_reqBBS_8140414(0, 0, 3, 0, 0x1E, 0x14);
    R5 = savedState;
}

/* Set up the BBS screen state: set the sound/window parameters, open the chatbox
 * and store its two values taken from the state struct. */
void reqBBS_setup_chatbox(ReqBBSGui *state, u32 r2) {
    S200F3A0 *unk200f3a0;
    u32 value;
    u32 index;
    S2009740 *object;

    state->SubsystemJumpTableOffset = 0x2C;

    /* Fill in the fields of the toolkit's Unk200f3a0 struct */
    unk200f3a0 = eToolkit.Unk200f3a0_Ptr;
    unk200f3a0->Unk_09 = 0x1B;
    unk200f3a0->Unk_0a = 0x36;
    unk200f3a0->Unk_03 = 0;
    unk200f3a0->Unk_02 = 0xFF;
    unk200f3a0->Unk_07 = 0x50;
    unk200f3a0->Unk_06 = 0x50;

    call_PlaySoundEffect_reqBBS_8140414(SOUND_SELECT_67, r2);

    state->AnimationTimer0 = 6;

    open_window_keep_r5();

    call_reqBBS_changeChatboxHeader_reqBBS_8140414();

    /* Copy the selected values into the chatbox */
    value = state->NumPoints;
    eChatbox.TextParam1 = value;

    index = state->TotalPointsIdx;
    value = byte_8140494[index];
    eChatbox.ParamC = value;

    /* Reset the object pointed to by toolkit +0x20 */
    object = eToolkit.Unk2009740_Ptr;
    object->Unk_00 = 0xF7;
    object->Unk_04 = 0;
    object->Unk_06 = 0;
}

/* reqBBS_8140414(r2, r5 = state pointer) */
Next reqBBS_8140414(void) {
    reqBBS_setup_chatbox(G(ReqBBSGui, R5), R2);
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
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_reqBBS_drawChatbox_dup1(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Copies the 2018A04 chat box tile IDs into tile block 1 at (column 2, row 5), size 26 x 10. */
static void draw_chatbox_tiles(void) {
    call_CopyBackgroundTiles_reqBBS_drawChatbox_dup1(CHATBOX_COLUMN, CHATBOX_ROW, CHATBOX_TILE_BLOCK_reqBBS_drawChatbox_dup1,
                                                     A_eTileIds2018A04, CHATBOX_WIDTH_TILES_reqBBS_drawChatbox_dup1, CHATBOX_HEIGHT_TILES_reqBBS_drawChatbox_dup1);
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
typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result_reqBBS_drawSelectChatbox;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_reqBBS_drawSelectChatbox call_CopyBackgroundTiles_reqBBS_drawSelectChatbox(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_reqBBS_drawSelectChatbox){ R2, R3 };
}

/* reqBBS_drawSelectChatbox: copies the select-chatbox tile ids (unk_201BA04)
 * into tile block 1 at (5, 5), 0x14 wide by 0xA high. The copy clobbers
 * r4 and r5 through the call's argument registers, so the adapter restores
 * r4 and r5 to their entry values. The result is the original r5 value. */
static u32 draw_select_chatbox(u32 preserved_r5) {
    const u32 tile_row = 5;
    const u32 tile_col = 5;
    const u32 tile_block_32x32 = 1;
    const u32 width = 0x14;
    const u32 height = 0xA;

    call_CopyBackgroundTiles_reqBBS_drawSelectChatbox(tile_row, tile_col, tile_block_32x32,
                             A_unk_201BA04, width, height);
    return preserved_r5;
}

Next reqBBS_drawSelectChatbox(void) {
    u32 entry_r4 = R4;               /* the original pops r4 back from the stack */
    R5 = draw_select_chatbox(R5);    /* r5 is also restored to its entry value */
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── sub_81404D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_sub_81404D0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

/* Caller values of r4 and r5, returned so the adapter can restore them.
 * The callee changes both registers, and the original pops them back. */
typedef struct {
    u32 r4;
    u32 r5;
} SavedRegs;

/* Fixed request to sub_3005EBA: r0=3, r1=5, r2=1, r3=0, r4=0x18, r5=0xA.
 * Returns the caller's r4 and r5 unchanged, for the adapter to write back. */
static SavedRegs request_fixed_sub_3005EBA(u32 callerR4, u32 callerR5) {
    call_call_sub_3005EBA_sub_81404D0(3, 5, 1, 0, 0x18, 0xA);
    SavedRegs restored = { callerR4, callerR5 };
    return restored;
}

/* sub_81404D0: no inputs or outputs. Issues the fixed sub_3005EBA request,
 * then restores r4 and r5 to their values on entry, as the original's pop does. */
Next sub_81404D0(void) {
    SavedRegs restored = request_fixed_sub_3005EBA(R4, R5);
    R4 = restored.r4;
    R5 = restored.r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_renderSelectedEntry_HeaderText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result_reqBBS_renderSelectedEntry_HeaderText;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_reqBBS_renderSelectedEntry_HeaderText call_renderTextGfx_8045F8C_reqBBS_renderSelectedEntry_HeaderText(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_reqBBS_renderSelectedEntry_HeaderText){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draws the header text for the currently selected request entry.
 * The entry ID is indexed by page position plus cursor position. */
static void render_selected_entry_header(ReqBBSGui *gui) {
    u16 page_pos = gui->PagePos;
    u16 cursor_pos = gui->CursorPos;
    u32 entry_index = page_pos + cursor_pos;
    u8 entry_id = reqBBS_eRequestEntriesIDs[entry_index];

    /* GUI field 0x28 points to the textual pointer table; its first entry is the text source. */
    u32 *text_table = G(u32, gui->TwoTextRelatedPointers);
    u32 text_ptr = *text_table;

    /* Render into the text graphics buffer with the original's fixed arguments. */
    call_renderTextGfx_8045F8C_reqBBS_renderSelectedEntry_HeaderText(text_ptr, entry_id, A_byte_201B200, 0x6008400,
                               0x17, 1, A_textFontGlyphTiles_86A5D60, 0);
}

/* Adapter: r5 = GUI struct pointer. The callee's argument setup overwrites r4-r7,
 * so their entry values are saved and restored, as the original's pop does.
 * r5 is an output and receives its entry value back. r10 and r11 are left as the callee returns them. */
Next reqBBS_renderSelectedEntry_HeaderText(void) {
    /* register form: the wrapper's argument setup overwrites the preserved r4-r7; restore their entry values as the original's pop does */
    u32 preserved[4] = { R4, R5, R6, R7 };
    render_selected_entry_header(G(ReqBBSGui, R5));
    R4 = preserved[0];
    R5 = preserved[1];
    R6 = preserved[2];
    R7 = preserved[3];
    RETURN_TO_CALLER();
}

/* ── reqBBS_setChatboxHeaderBasedOn_0F ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result_reqBBS_setChatboxHeaderBasedOn_0F;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_reqBBS_setChatboxHeaderBasedOn_0F call_renderTextGfx_8045F8C_reqBBS_setChatboxHeaderBasedOn_0F(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_reqBBS_setChatboxHeaderBasedOn_0F){ R2, R3, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Renders the chatbox header text for the reqBBS GUI. The header index is the
 * byte at eReqBBSGui+0xF. The text comes from the pointer stored at the GUI's
 * reqBBS_textualPointers field (offset 0x28) and then dereferenced once more. */
static void render_chatbox_header(ReqBBSGui *gui) {
    u32 *text_table = G(u32, gui->TwoTextRelatedPointers);
    u32 text_ptr = *text_table;
    u32 header_id = eReqBBSGui.Unk_0F;

    call_renderTextGfx_8045F8C_reqBBS_setChatboxHeaderBasedOn_0F(text_ptr, header_id, A_byte_201B200, 0x6008400,
                               0x17, 1, A_textFontGlyphTiles_86A5D60, 0);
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

typedef struct { u32 out_a, out_b, out_c, out_d, out_e, out_f, out_g; } call_sub_8045FC6_result;
/* register form: generated wrapper: sub_8045FC6 has no typed C interface yet */
static inline call_sub_8045FC6_result call_sub_8045FC6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8045FC6);
    return (call_sub_8045FC6_result){ R2, R3, R8, R9, R10, R11, R12 };
}

#define CHATBOX_HEADER_BASE_ID   8
#define CHATBOX_HEADER_ARG_R4    0xC
#define CHATBOX_HEADER_ARG_R5    1
#define CHATBOX_HEADER_VRAM_DEST 0x6008400

/* The caller's four register values, saved on entry and restored on return. */
typedef struct {
    u32 caller_a, caller_b, caller_c, caller_d;
} ChatboxHeaderSaved;

/* Reload the BBS chatbox header graphics and text for the current request-BBS rank. */
static void redraw_chatbox_header(void) {
    u32 rank = call_reqBBS_getRequestBBSRank_reqBBS_changeChatboxHeader();
    u32 header_id = CHATBOX_HEADER_BASE_ID + rank;

    call_sub_8045FC6(A_reqBBS_eTextScript,
                     header_id,
                     A_byte_201B200,
                     CHATBOX_HEADER_VRAM_DEST,
                     CHATBOX_HEADER_ARG_R4,
                     CHATBOX_HEADER_ARG_R5,
                     A_byte_86ACD60,
                     A_unk_201C200);
}

/* reqBBS_changeChatboxHeader(): the callee's results are left in the output
 * registers; the caller's four saved values are restored afterwards. */
Next reqBBS_changeChatboxHeader(void) {
    ChatboxHeaderSaved saved = { R4, R5, R6, R7 };
    redraw_chatbox_header();
    R4 = saved.caller_a;
    R5 = saved.caller_b;
    R6 = saved.caller_c;
    R7 = saved.caller_d;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140588 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 queue_result; } call_QueueEightWordAlignedGFXTransfer_result_reqBBS_8140588;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_reqBBS_8140588 call_QueueEightWordAlignedGFXTransfer_reqBBS_8140588(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_reqBBS_8140588){ R3 };
}

/* Byte offset of the BBS tile block inside the toolkit's iBGTileIdBlocks table. */
enum { BBS_TILE_BLOCK_TABLE_OFFSET = 0x180 };
/* Length in bytes of one BBS tile block transfer. */
enum { BBS_TILE_BLOCK_BYTES = 0x80 };

/* Queue an 8-word-aligned GFX transfer of the BBS tile block from the
 * toolkit's iBGTileIdBlocks table into VRAM. Source is the byte_813F22C table. */
void queue_bbs_tile_block_transfer(void) {
    u32 dest = eToolkit.iBGTileIdBlocks_Ptr + BBS_TILE_BLOCK_TABLE_OFFSET;
    call_QueueEightWordAlignedGFXTransfer_reqBBS_8140588(A_byte_813F22C, dest, BBS_TILE_BLOCK_BYTES);
}

/* reqBBS_8140588: queues the BBS tile block transfer for the global toolkit. */
Next reqBBS_8140588(void) {
    queue_bbs_tile_block_transfer();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81405A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Result; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_reqBBS_81405A4;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_reqBBS_81405A4 call_QueueEightWordAlignedGFXTransfer_reqBBS_81405A4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_reqBBS_81405A4){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of one BBS tile block transfer, in bytes. */
#define BBS_TILE_TRANSFER_SIZE 0x80
/* Where the BBS tiles start inside the BG tile ID block: 0x180 bytes in. */
#define BBS_TILE_BLOCK_OFFSET_reqBBS_81405A4 (6u << 6)

/* Queue the 0x80-byte BBS tile transfer into the toolkit's BG tile ID block,
 * starting 0x180 bytes into that block. */
void request_bbs_tile_transfer(void) {
    u32 bbs_tile_rom = A_byte_813F2AC;
    u32 bbs_tile_dest = eToolkit.iBGTileIdBlocks_Ptr + BBS_TILE_BLOCK_OFFSET_reqBBS_81405A4;
    call_QueueEightWordAlignedGFXTransfer_reqBBS_81405A4(bbs_tile_rom, bbs_tile_dest, BBS_TILE_TRANSFER_SIZE);
}

Next reqBBS_81405A4(void) {
    request_bbs_tile_transfer();
    RETURN_TO_CALLER();
}

/* ── reqBBS_81405C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_a, result_b, result_c, result_d, result_e, result_f, result_g; bool overflow; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R2, R3, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Values that reqBBS_81405C0 leaves behind. The saved values are the caller's
 * values from entry, restored unchanged; the result values come from the callee. */
typedef struct {
    u32 saved_a; ReqBBSGui *saved_b; u32 saved_c, saved_d;
    u32 result_e, result_f;
} reqbbs_regs;

/* VRAM address the BBS text is drawn to. */
static const u32 BBS_TEXT_VRAM_TARGET = 0x6003C00;

/* Text-layout arguments of renderTextGfx for the BBS script. The meaning
 * is taken from the argument position; confirm against renderTextGfx. */
static const u32 BBS_TEXT_LAYOUT_FLAGS = 0x12;
static const u32 BBS_TEXT_GLYPH_CHUNK = 8;

/* Render the BBS text script with renderTextGfx. The callee overwrites the
 * saved working values, so the caller's values are passed in and handed back unchanged. */
static reqbbs_regs reqbbs_render_text(u32 saved_a, ReqBBSGui *saved_b, u32 saved_c, u32 saved_d) {
    call_renderTextGfx_8045F8C_result res =
        call_renderTextGfx_8045F8C(A_reqBBS_eTextScript, BBS_TEXT_LAYOUT_FLAGS, A_byte_201CA00,
                                   BBS_TEXT_VRAM_TARGET, BBS_TEXT_GLYPH_CHUNK, 1, A_dword_86B7AE0, 0);
    reqbbs_regs out = { saved_a, saved_b, saved_c, saved_d, res.result_e, res.result_f };
    return out;
}

Next reqBBS_81405C0(void) {
    reqbbs_regs out = reqbbs_render_text(R4, G(ReqBBSGui, R5), R6, R7);
    R4 = out.saved_a;
    R5 = (u32)(uintptr_t)out.saved_b;
    R6 = out.saved_c;
    R7 = out.saved_d;
    R10 = out.result_e;
    R11 = out.result_f;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81405E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_first, leftover_second, leftover_third; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R1, R2, R3 };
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
static void draw_bbs_background(void) {
    call_CopyBackgroundTiles(
        BBS_DEST_COLUMN,
        0,                      /* destination row */
        BBS_TILE_BLOCK_32X32,
        A_byte_813F32C,         /* tileIds */
        BBS_WIDTH_TILES,
        BBS_HEIGHT_TILES);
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

struct ReqBBSResult {
    u32 request_number;
    ReqBBSGui *request_arg_a;
    u32 request_arg_b;
};

static struct ReqBBSResult reqBBS_8140600_typed(u32 request_number, ReqBBSGui *request_arg_a, u32 request_arg_b) {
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

/* Once a request's event flag is set, record its entry slot in the request
 * header: 0x20 gets min(slot, 7), and 0x24/0x26 get max(slot - 7, 0).
 * Does nothing if the request is inactive (0x1E == 0) or the flag is clear.
 * The original saves r0 on entry and restores it on every exit, so the
 * caller's r0 is passed in and returned unchanged. */
static u32 update_request_slot(u32 savedR0, ReqBBSGui *request, u32 flagBase, u32 entryPtr) {
    if (request->TotalNewRequests == 0)
        return savedR0;

    u32 slot = entryPtr - A_reqBBS_eRequestEntriesIDs;

    Rec_update_request_slot_owner *owner = G(Rec_update_request_slot_owner, request->TwoTextRelatedPointers);
    u32 flagId = flagBase + owner->unk_0C;
    if (call_TestEventFlag_reqBBS_8140604(flagId))   /* Z set: flag is clear */
        return savedR0;

    if ((s32)slot >= 7) {
        request->CursorPos = 7;
        request->PagePos = slot - 7;
        request->PagePosUpdate = slot - 7;
    } else {
        request->CursorPos = slot;
        request->PagePos = 0;
        request->PagePosUpdate = 0;
    }
    return savedR0;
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
#define KEY_UP_MASK         0x40
#define KEY_DOWN_MASK       0x80
#define CURSOR_MAX_COLUMN   7
#define OBJ_LAST_INDEX_OFF  0x1E
#define OBJ_COLUMN_OFF      0x20
#define OBJ_ROW_OFF         0x24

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

    if (!(held_keys & KEY_DOWN_MASK))
        return;

    last_index -= 1;
    if (column != last_index && column != CURSOR_MAX_COLUMN) {
        column += 1;
        obj->unk_20 = column;
        return;
    }
    /* At the end of the column range: move down unless the cursor is already on the last cell. */
    if (column + row == last_index)
        return;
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
typedef struct { u32 leftover_a, leftover_b, leftover_c, leftover_d; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R4, R5, R6, R7 };
}

typedef struct { bool c, v; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Animate one frame of the BBS request cursor:
 *  - queue the cursor tiles for the current animation step,
 *  - advance the animation step (wrapping at the 0xFF sentinel),
 *  - queue the cursor's OAM sprite entry on the selected row. */
static void reqBBS_animateCursor_impl(ReqBBSGui *gui_ptr) {
    /* ROM byte table of cursor tile frames, one per animation step, ended by 0xFF;
     * it starts 2 bytes past this label. */
    const u8 *cursor_frames = &dword_81406E4[2];

    /* Look up the tile frame for the current animation step. */
    u32 step = gui_ptr->AnimationTimer1;
    u32 frame = cursor_frames[step];

    /* Queue 0x80 bytes of tile data (frame * 128 into the tileset) to OBJ VRAM. */
    call_QueueEightWordAlignedGFXTransfer((frame << 7) + A_unk_201AA04, 0x6017F80, 0x80);

    /* Screen Y of the cursor: 16 pixels per row, starting at 24. */
    u32 cursor_y = gui_ptr->CursorPos * 0x10 + 0x18;

    /* Advance the animation step; the 0xFF sentinel restarts it at step 1. */
    u32 next_step = gui_ptr->AnimationTimer1 + 1;
    if (cursor_frames[next_step] == 0xFF)
        next_step = 1;
    gui_ptr->AnimationTimer1 = next_step;

    /* OAM attributes 0/1: size bit, X = 3, Y = cursor row. */
    u32 position_attr = (3u << 16) | cursor_y | 0x40000000;

    /* Queue the cursor sprite (attribute 2 = 0xC3FC, layer 0, list position 3). */
    call_sprite_queueOamEntryThunk_802FE28(position_attr, 0xC3FC, 0, 3);
}

/* 0x08140688: animate BBS request cursor (r5 = request-GUI object).
 * The original pushes and pops r0-r7 around its calls, so they are kept here. */
Next reqBBS_animateCursor(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r3 = R3,
        saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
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

/* reqBBS_81406FC: Build a per-sprite animation mask by banding the HP half-word
 * (r5+0x1E) and stock byte (r5+0x5) each into a band bit and a progress bit,
 * XOR-ing all four bits into 0x3FFFFFFF, then applying the result via
 * sprite_setUnk0x2c on the eStructArr2008450 sprite array. */

/* ARM THUMB register-form LSL of the value 1: shift amount taken from low byte;
 * if the effective shift >= 32 the result is 0 (all bits shifted out). */
static u32 one_lsl(u32 shift) {
    u32 s = shift & 0xFFu;
    if (s >= 32u)
        return 0;
    return 1u << s;
}

static u32 build_sprite_mask(ReqBBSGui *r5) {
    u32 mask = 0x3FFFFFFFu;

    /* --- HP half-word (offset 0x1E): band bit 0x0A..0x0E --- */
    u32 hp = r5->TotalNewRequests;
    u32 hp_base, hp_band;
    if (hp >= 0x28u)      { hp_base = 0x28u; hp_band = 0x0Au; }
    else if (hp >= 0x1Eu) { hp_base = 0x1Eu; hp_band = 0x0Bu; }
    else if (hp >= 0x14u) { hp_base = 0x14u; hp_band = 0x0Cu; }
    else if (hp >= 0x0Au) { hp_base = 0x0Au; hp_band = 0x0Du; }
    else                  { hp_base = 0x00u; hp_band = 0x0Eu; }
    mask ^= one_lsl(hp_band);

    /* Progress bit within the band: 9 - (current_hp - band_floor), re-reads HP. */
    u32 hp_delta = r5->TotalNewRequests - hp_base;
    mask ^= one_lsl(9u - hp_delta);

    /* --- Stock byte (offset 0x5): band bit 0x19..0x1D --- */
    u32 stock = r5->NumNewRequests;
    u32 stock_base, stock_band;
    if (stock >= 0x28u)      { stock_base = 0x28u; stock_band = 0x19u; }
    else if (stock >= 0x1Eu) { stock_base = 0x1Eu; stock_band = 0x1Au; }
    else if (stock >= 0x14u) { stock_base = 0x14u; stock_band = 0x1Bu; }
    else if (stock >= 0x0Au) { stock_base = 0x0Au; stock_band = 0x1Cu; }
    else                     { stock_base = 0x00u; stock_band = 0x1Du; }
    mask ^= one_lsl(stock_band);

    /* Progress bit for stock: 9 - delta + 0xF, re-reads stock. */
    u32 stock_delta = r5->NumNewRequests - stock_base;
    mask ^= one_lsl((9u - stock_delta) + 0xFu);

    return mask;
}

/* reqBBS_81406FC(r5 = sprite data pointer) -> (void); preserves r5 */
Next reqBBS_81406FC(void) {
    /* register form: r5 is preserved across the call because the original pushes/pops it,
       and call_sprite_setUnk0x2c overwrites r5 with the sprite-array address */
    u32 saved_r5 = R5;
    u32 mask = build_sprite_mask(G(ReqBBSGui, R5));
    call_sprite_setUnk0x2c(mask, G(ObjectHeader, A_eStructArr2008450));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_getRequestBBSRank ── */
/* Request BBS rank: reads the current save's request rank byte straight out of
 * the request-BBS GUI work area.
 *
 * The original also leaves behind the rank field's offset within that work area
 * (it loaded it to do the read), so that is returned as a second result. */

struct ReqBBSRankResult reqBBS_read_rank(void)
{
    struct ReqBBSRankResult res;

    res.rank = eReqBBSGui.TotalPointsIdx;
    res.rankFieldOffset = offsetof(__typeof__(eReqBBSGui), TotalPointsIdx);
    return res;
}

Next reqBBS_getRequestBBSRank(void)
{
    struct ReqBBSRankResult res = reqBBS_read_rank();
    R0 = res.rank;
    R1 = res.rankFieldOffset;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81407A8 ── */
/* Offset of the BBS request byte inside the eReqBBSGui block. */
#define oReqBBSGui_Request 0xE

/* reqBBS_81407A8 (r0 = value): store the low byte of value as the BBS GUI request. */
static void store_bbs_gui_request(u8 value) {
    eReqBBSGui.TotalPointsIdx = value;
}

/* reqBBS_81407A8(r0 = value): no outputs; r1 and r2 are scratch. */
Next reqBBS_81407A8(void) {
    store_bbs_gui_request((u8)R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_81407B8 ── */
/* reqBBS_81407B8: 081407B8-081407C8 THUMB, bn6f reqBBS.s:4673.
 * Returns the byte at eReqBBSGui + 0xD (the original loads it into r0).
 * Clobbers r0, r1; preserves r4-r7. */
#define REQ_BBS_GUI_FLAG_OFFSET 0xD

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; } call_reqBBS_814084C_result;
/* register form: generated wrapper: reqBBS_814084C has no typed C interface yet */
static inline call_reqBBS_814084C_result call_reqBBS_814084C(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_814084C);
    return (call_reqBBS_814084C_result){ R0, R1, R3 };
}

/* Event flag 0x173A (movflag: r0 = 0x17, r1 = 0x3A). */
#define EVENT_173A_HI 0x17
#define EVENT_173A_LO 0x3A

/* Byte offsets into eReqBBSGui. */
#define BBS_GUI_QUERY_OFS  0xF  /* value passed to reqBBS_814084C */
#define BBS_GUI_MAX_OFS    0xD  /* upper bound compared against the table entry */
#define BBS_GUI_INDEX_OFS  0xE  /* index into byte_8140828, incremented on success */

/* Results of the routine. r1 and r2 carry the values the original leaves behind on each path. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} BbsRequestResult;

/* Gate on event flag 0x173A, query reqBBS_814084C, then advance the GUI index
 * if the table entry is nonzero and not above the limit. r2_in is the entry value of r2. */
static BbsRequestResult advance_bbs_request(u32 r2_in) {
    BbsRequestResult out = { 0, 0, r2_in };

    call_TestEventFlagFromImmediate_result flagResult =
        call_TestEventFlagFromImmediate(EVENT_173A_HI, EVENT_173A_LO);
    out.r1 = flagResult.r1;
    if (flagResult.z)                      /* flag clear: Z set */
        return out;

    u32 query = eReqBBSGui.Unk_0F;
    call_reqBBS_814084C_result queryResult = call_reqBBS_814084C(query);
    out.r1 = queryResult.r1;
    if (queryResult.r0 == 0)
        return out;

    u32 maxLevel = eReqBBSGui.NumPoints;
    u32 index = eReqBBSGui.TotalPointsIdx;
    out.r1 = maxLevel;
    out.r2 = index;

    u32 entry = byte_8140828[index];
    if (entry == 0 || (s32)entry > (s32)maxLevel)
        return out;

    index += 1;
    eReqBBSGui.TotalPointsIdx = index;
    out.r0 = 1;
    out.r2 = index;
    return out;
}

/* reqBBS_81407D8: r2 in; r0 = 1 if the index was advanced, else 0. */
Next reqBBS_81407D8(void) {
    BbsRequestResult result = advance_bbs_request(R2);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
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

/* Returns 1 if the event flag at (flagOffset + reqBBS_textualPointers[0x10]) is set, else 0. */
static u32 reqBBS_flag_is_set(u32 flagOffset) {
    u32 flagId = flagOffset + LD32(A_reqBBS_textualPointers + 0x10);
    /* TestEventFlag: Z is set when the flag is clear */
    return call_TestEventFlag_reqBBS_dead_8140830(flagId) ? 0 : 1;
}

/* reqBBS_dead_8140830(r0 = flag offset) -> r0 = 1 if set, else 0 */
Next reqBBS_dead_8140830(void) {
    R0 = reqBBS_flag_is_set(R0);
    RETURN_TO_CALLER();
}

/* ── reqBBS_814084C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratchA, scratchB; bool z, n, c, v; } call_TestEventFlag_result_reqBBS_814084C;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_reqBBS_814084C call_TestEventFlag_reqBBS_814084C(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_reqBBS_814084C){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offset inside the textual pointer table of the entry that holds the story flag base. */
enum {
    TEXTUAL_POINTERS_FLAG_BASE_OFFSET = 0x18
};

/* Returns 1 if the event flag at (table base + flagIndex) is set, else 0.
 * The base is the word in the textual pointer table at the flag base entry.
 * TestEventFlag leaves Z clear when the flag is set. */
static u32 reqBBS_flagIsSet(u32 flagIndex) {
    /* ROM textual pointer table entry (header has no type for it yet) */
    u32 flagBase = reqBBS_textualPointers[TEXTUAL_POINTERS_FLAG_BASE_OFFSET / sizeof(*reqBBS_textualPointers)];
    call_TestEventFlag_result_reqBBS_814084C flag = call_TestEventFlag_reqBBS_814084C(flagIndex + flagBase);
    if (flag.z)
        return 0;
    return 1;
}

/* reqBBS_814084C: 0814084C-08140868 THUMB, bn6f reqBBS.s:4593
 * inputs: r0; outputs: r0 (the other outputs are left by the TestEventFlag call) */
Next reqBBS_814084C(void) {
    R0 = reqBBS_flagIsSet(R0);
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
static u32 reqbbs_flag_set(u32 text_index) {
    /* BBS text table entry holding the event flag base */
    u32 flag = text_index + reqBBS_textualPointers[BBS_TEXT_TABLE_EVENT_FLAG_BASE_OFFSET / sizeof(*reqBBS_textualPointers)];
    if (call_TestEventFlag_reqBBS_8140868(flag))   /* Z set means the flag is clear */
        return 0;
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
typedef struct {
    u32 rank_below_threshold;
    ReqBBSGui *kept_value;
} ReqBBSResult_reqBBS_8140884;

/* Returns 1 if the request BBS rank is below the threshold byte for the given index, else 0.
 * The comparison is signed. */
static ReqBBSResult_reqBBS_8140884 req_bbs_rank_below_threshold(u32 threshold_index, ReqBBSGui *kept_value) {
    s32 rank = call_reqBBS_getRequestBBSRank();
    s32 threshold = byte_813F380[threshold_index]; /* Per-index rank threshold table */
    ReqBBSResult_reqBBS_8140884 result;

    if (rank < threshold)
        result.rank_below_threshold = 1;
    else
        result.rank_below_threshold = 0;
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

/* ReqBBS "request accepted/completed" flag setter: adds the fixed flag-table
 * offset (reqBBS_textualPointers + 0x10) to the request index in r0 and sets
 * that event flag. r10 (the flag-word base) is consumed by SetEventFlag.
 * Returns r5 unchanged (the original only restores it from the stack). */
static ReqBBSGui *set_bbs_request_flag(u32 requestIndex, ReqBBSGui *r5_out) {
    u32 flagId = requestIndex + LD32(A_reqBBS_textualPointers + 0x10);
    call_SetEventFlag_reqBBS_81408A0(flagId);
    return r5_out;
}

Next reqBBS_81408A0(void) {
    R5 = (u32)(uintptr_t)set_bbs_request_flag(R0, G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408B4 ── */
typedef struct { u32 flagMask, flagAddress; } call_SetEventFlag_result_reqBBS_81408B4;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_reqBBS_81408B4 call_SetEventFlag_reqBBS_81408B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_reqBBS_81408B4){ R1, R3 };
}

enum { REQUEST_FLAG_BASE_ENTRY = 6 };

/* Mark the BBS request as read using the text table's event flag base. */
static void mark_bbs_request_read(u32 flagIndex, const u32 *textTable) {
    u32 flagBase = textTable[REQUEST_FLAG_BASE_ENTRY];
    call_SetEventFlag_reqBBS_81408B4(flagBase + flagIndex);
}

Next reqBBS_81408B4(void) {
    mark_bbs_request_read(R0, G(u32, A_reqBBS_textualPointers));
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

    eReqBBSGui.Unk_0F = entry_id;
    return (uintptr_t)board_state;
}

/* reqBBS_81408DC(r5 = board state for reqBBS_81408C8) -> r5 unchanged */
Next reqBBS_81408DC(void) {
    R5 = store_req_bbs_gui_byte(G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_81408F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_reqBBS_81408F0(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 reqBBS_selected_entry_id(ReqBBSGui *board_state);
typedef struct { u32 result; ReqBBSGui *board_state; } call_reqBBS_81408C8_result_reqBBS_81408F0;
/* generated wrapper: reqBBS_81408C8 calls its typed function reqBBS_selected_entry_id directly (C values, no guest registers) */
static inline call_reqBBS_81408C8_result_reqBBS_81408F0 call_reqBBS_81408C8_reqBBS_81408F0(ReqBBSGui *board_state) {
    u32 result = reqBBS_selected_entry_id(board_state);
    return (call_reqBBS_81408C8_result_reqBBS_81408F0){ result, board_state };
}

typedef struct { u32 r0; ReqBBSGui *r5; } call_reqBBS_8140868_result;
/* register form: generated wrapper: reqBBS_8140868 has no typed C interface yet */
static inline call_reqBBS_8140868_result call_reqBBS_8140868(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_8140868);
    return (call_reqBBS_8140868_result){ R0, G(ReqBBSGui, R5) };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_reqBBS_81408F0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r0; ReqBBSGui *r5; } call_reqBBS_8140884_result;
/* register form: generated wrapper: reqBBS_8140884 has no typed C interface yet */
static inline call_reqBBS_8140884_result call_reqBBS_8140884(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_8140884);
    return (call_reqBBS_8140884_result){ R0, G(ReqBBSGui, R5) };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_reqBBS_81408F0(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_reqBBS_81408F0(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

typedef struct { ReqBBSGui *r5; } call_reqBBS_81408A0_result;
/* register form: generated wrapper: reqBBS_81408A0 has no typed C interface yet */
static inline call_reqBBS_81408A0_result call_reqBBS_81408A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_81408A0);
    return (call_reqBBS_81408A0_result){ G(ReqBBSGui, R5) };
}

u32 store_req_bbs_gui_byte(ReqBBSGui *board_state);
/* generated wrapper: reqBBS_81408DC calls its typed function store_req_bbs_gui_byte directly (C values, no guest registers) */
static inline void call_reqBBS_81408DC(ReqBBSGui *board_state) {
    store_req_bbs_gui_byte(board_state);
}

/* BBS request handler: gates on chatbox/EFLAGS mask bits, tests event flags
 * and PET/Navi state, then on success sets flags 0x173A/0x173C and runs the
 * BBS sub-request helper chain.  Returns a result code in r0.
 * r5 is tracked locally for intermediate helper calls but is preserved
 * (pop restores it) so it is not a computed output. */
static u32 bbs_request(ReqBBSGui *r5) {
    /* Gate: chatbox mask bit 0x80 – if Z (bit absent), bail with 0xE. */
    if (call_chatbox_mask_eFlags2009F38_reqBBS_81408F0(0x80))
        return 0xE;

    /* Gate: chatbox mask bit 0x20 – if Z (bit absent), bail with 0. */
    if (call_chatbox_mask_eFlags2009F38_reqBBS_81408F0(0x20))
        return 0;

    /* Gate: chatbox mask bit 0x110 – if NOT Z (bit present), bail with 0. */
    if (!call_chatbox_mask_eFlags2009F38_reqBBS_81408F0(0x110))
        return 0;

    /* Helper pair 1: 81408C8(r5)→r0,r5; 8140868(r0)→r0,r5. */
    call_reqBBS_81408C8_result_reqBBS_81408F0 c1 = call_reqBBS_81408C8_reqBBS_81408F0(r5);
    r5 = c1.board_state;
    u32 r0_val = c1.result;

    call_reqBBS_8140868_result c2 = call_reqBBS_8140868(r0_val);
    r5 = c2.r5;
    r0_val = c2.r0;

    if (r0_val != 0)
        return 0xE;

    /* Event flag 0x173A must be clear (Z set) to continue. */
    if (!call_TestEventFlagFromImmediate_reqBBS_81408F0(0x17, 0x3A))
        return 0xF;

    /* Helper pair 2: 81408C8(r5)→r0,r5; 8140884(r0)→r0,r5. */
    call_reqBBS_81408C8_result_reqBBS_81408F0 c3 = call_reqBBS_81408C8_reqBBS_81408F0(r5);
    r5 = c3.board_state;
    r0_val = c3.result;

    call_reqBBS_8140884_result c4 = call_reqBBS_8140884(r0_val);
    r5 = c4.r5;
    r0_val = c4.r0;

    if (r0_val != 0)
        return 0x10;

    /* EVENT_PET_NAVI_ACTIVE must be set (Z clear) to continue. */
    if (call_TestEventFlagFromImmediate_reqBBS_81408F0(0x17, 0x1D))
        return 0xD;

    /* No current PET/Navi required. */
    if (call_GetCurPETNavi_reqBBS_81408F0() != 0)
        return 0xD;

    /* Success path: set event flags 0x173A and 0x173C. */
    call_SetEventFlagFromImmediate_reqBBS_81408F0(0x17, 0x3A);
    call_SetEventFlagFromImmediate_reqBBS_81408F0(0x17, 0x3C);

    /* Helper chain 3: 81408C8(r5)→r0,r5; 81408A0(r0)→r5; 81408DC(r5). */
    call_reqBBS_81408C8_result_reqBBS_81408F0 c5 = call_reqBBS_81408C8_reqBBS_81408F0(r5);
    r5 = c5.board_state;
    r0_val = c5.result;

    call_reqBBS_81408A0_result c6 = call_reqBBS_81408A0(r0_val);
    r5 = c6.r5;

    call_reqBBS_81408DC(r5);

    return 0xD;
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
typedef struct {
    u32 state;
    u32 preserved;
} ReqBBSStateResult;

/* Fetch the state byte from the BBS request GUI at offset 0x0F. */
static ReqBBSStateResult reqBBS_read_state(u32 preserved) {
    ReqBBSStateResult result;

    result.state = eReqBBSGui.Unk_0F;   /* state byte at offset 0x0F */
    result.preserved = preserved;       /* passed through unchanged */
    return result;
}

/* reqBBS_8140974(): returns the state byte; the other input value is unchanged. */
Next reqBBS_8140974(void) {
    ReqBBSStateResult result = reqBBS_read_state(R5);
    R0 = result.state;
    R5 = result.preserved;
    RETURN_TO_CALLER();
}

/* ── reqBBS_8140984 ── */
/* Clear three single-byte flags at offsets 0xD, 0xE, 0xF in the eReqBBSGui state struct. */
static void clear_reqbbs_flags(void) {
    u8 zero = 0;
    eReqBBSGui.NumPoints = zero;
    eReqBBSGui.TotalPointsIdx = zero;
    eReqBBSGui.Unk_0F = zero;
}

Next reqBBS_8140984(void) {
    clear_reqbbs_flags();
    /* The original's last instructions load r2 = 0xF, leaving 0xF in r2. */
    R2 = 0xF;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81409D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 rng_value;  /* new 32-bit RNG seed returned by GetRNG */
    u32 aux_a;      /* other values GetRNG leaves behind; unused here */
    u32 aux_b;
    u32 aux_c;
} call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R2, R3, R7 };
}

/* Remainder of the random byte divided by the divisor, and the absolute value of the quotient. */
typedef struct {
    u32 remainder;
    u32 abs_quotient;
} DivideResult;

/* register form: SWI 6 (Divide) takes its operands in r0 and r1 and returns the quotient in r0.
 * The BIOS defines the result for a zero divisor, so the division is delegated to it. */
static s32 bios_divide_quotient(s32 numerator, s32 divisor) {
    R0 = (u32)numerator;
    R1 = (u32)divisor;
    swi_call(6);
    return (s32)R0;
}

/* register form: SWI 6 (Divide) leaves the remainder in r1. */
static s32 bios_divide_remainder(s32 numerator, s32 divisor) {
    R0 = (u32)numerator;
    R1 = (u32)divisor;
    swi_call(6);
    return (s32)R1;
}

/* Random byte modulo the divisor, with the sign rules of the BIOS Divide. */
static DivideResult random_byte_divide(u32 divisor_raw) {
    s32 divisor = divisor_raw;
    s32 numerator = call_GetRNG().rng_value & 0xFF;
    s32 quotient = bios_divide_quotient(numerator, divisor);
    s32 remainder = bios_divide_remainder(numerator, divisor);
    DivideResult result;

    if (quotient < 0)
        quotient = -quotient;
    result.remainder = remainder;
    result.abs_quotient = quotient;
    return result;
}

/* Entry point: the divisor arrives in R0. Returns a random value in 0..divisor-1 in R0 and R1,
 * and the absolute quotient in R3. The GetRNG call leaves its other values as they are. */
Next reqBBS_81409D0(void) {
    DivideResult division = random_byte_divide(R0);
    R0 = division.remainder;
    R1 = division.remainder;
    R3 = division.abs_quotient;
    RETURN_TO_CALLER();
}

/* ── reqBBS_81409E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Trigger check for the overworld player's NPC script slot.
 * Walks toolkit -> game state -> player object, then checks the coordinate
 * trigger at the NPC script-array offset. Returns the callee's r0. */
#define NPC_SCRIPT_ARRAY_OFFSET 0x1C

u32 check_player_script_trigger_reqBBS_81409E4(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    return call_checkCoordinateTrigger_8031a7a((uintptr_t)player_object + NPC_SCRIPT_ARRAY_OFFSET).r0;
}

/* reqBBS_81409E4(r10 = toolkit) -> r0. The other registers are left by the callee. */
Next reqBBS_81409E4(void) {
    R0 = check_player_script_trigger_reqBBS_81409E4(G(Toolkit, R10));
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, scratch; bool carry, overflow; } call_SetEventFlagFromImmediate_result_reqBBS_setFlag_e17b0f7_8140A00;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_reqBBS_setFlag_e17b0f7_8140A00 call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_reqBBS_setFlag_e17b0f7_8140A00){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event entry that holds the BBS request flags. */
enum { BBS_EVENT_ENTRY = 0x17 };

/* Set event flag 0x17/0 (entry 17, byte 0, flag 7) via SetEventFlagFromImmediate.
 * The callee's result registers and flags are left as the wrapper call leaves them. */
void set_event_flag_e17_b0_f7(void) {
    call_SetEventFlagFromImmediate(BBS_EVENT_ENTRY, 0);
}

/* reqBBS_setFlag_e17b0f7_8140A00(): no inputs beyond r10, which the callee preserves. */
Next reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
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
 * state halfword from offset 0x14 of the save work area onto offset 0x12 --
 * the slot the game checks to treat the request as resolved.
 *
 * Register effects visible to callers:
 *   r1     - as left by ClearEventFlagFromImmediate
 *   r3     - 0x12, the destination halfword offset (the original's final r3)
 *   c/v    - as left by ClearEventFlagFromImmediate (the closing
 *            `movs r3, #0x12` only refreshes n/z, which is a clobber here)
 *   r4/r5  - preserved, as by the original's push/pop
 *   lr     - as left by ClearEventFlagFromImmediate; pop {pc} returns through
 *            the stacked value, so the adapter leaves lr alone */

/* Results of the typed worker that the adapter distributes to the registers. */

/* Clear the request's event flag and fold its state onto the "resolved" slot. */
BbsClearResult bbs_clear_request_flag(Toolkit *toolkit) {
    BbsClearResult out;

    /* movflag EVENT_1700: ClearEventFlagFromImmediate takes the flag number
     * split across registers -- high byte in r0, low byte in r1. */
    u32 cleared =
        call_ClearEventFlagFromImmediate_reqBBS_clearFlag_8140A0C(EVENT_1700 >> 8, EVENT_1700 & 0xFF);

    /* Copy the request state halfword 0x14 -> 0x12 in the 2001c04 work area. */
    S2001c04 *work = toolkit->S2001c04_Ptr;
    u32 state = work->EncounterRollValue;
    work->EncounterStepAccumulator = state;

    out.r1 = cleared;
    out.r3 = 0x12;
    return out;
}

Next reqBBS_clearFlag_8140A0C(void) {
    BbsClearResult out = bbs_clear_request_flag(G(Toolkit, R10));
    R1 = out.r1;
    R3 = out.r3;
    /* `movs r3, #0x12` is the original's last flag-setting instruction: it
     * refreshes n/z only, so c/v stay as ClearEventFlagFromImmediate left
     * them. */
    SET_FLAGS_NZ(R3);
    RETURN_TO_CALLER();
}

/* ── reqBBS_setFlags_8140A24 ── */
/* Event word that holds the request-board (BBS) flags. */
#define BBS_EVENT_WORD 0x16
/* Range A: first byte flag and entry count (EVENT_1640). */
#define BBS_RANGE_A_FIRST_FLAG 0x40
#define BBS_RANGE_A_ENTRY_COUNT 0x40
/* Range B: first byte flag and entry count (EVENT_16C0). */
#define BBS_RANGE_B_FIRST_FLAG 0xC0
#define BBS_RANGE_B_ENTRY_COUNT 0x10

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* The callee leaves these values in its argument and scratch registers; this part does not use them. */
typedef struct { u32 flag_word, flag_mask, flag_count, flag_cursor, flag_end; } call_SetEventFlagRangeFromImmediate_result;
/* register form: generated wrapper: SetEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_SetEventFlagRangeFromImmediate_result call_SetEventFlagRangeFromImmediate(u32 event_word, u32 first_flag, u32 entry_count) {
    R0 = event_word;
    R1 = first_flag;
    R2 = entry_count;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
    return (call_SetEventFlagRangeFromImmediate_result){ R1, R2, R3, R4, R5 };
}

/* Sets the two event-flag ranges used by the BBS request (EVENT_1640 and EVENT_16C0). */
static void set_reqbbs_event_flags(void) {
    /* EVENT_1640 */
    call_SetEventFlagRangeFromImmediate(BBS_EVENT_WORD, BBS_RANGE_A_FIRST_FLAG, BBS_RANGE_A_ENTRY_COUNT);
    /* EVENT_16C0 */
    call_SetEventFlagRangeFromImmediate(BBS_EVENT_WORD, BBS_RANGE_B_FIRST_FLAG, BBS_RANGE_B_ENTRY_COUNT);
}

/* reqBBS_setFlags_8140A24: no result in r0 beyond 0; r1 r2 r3 r5 are left by the callee. */
Next reqBBS_setFlags_8140A24(void) {
    set_reqbbs_event_flags();
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── reqBBS_setFlags_8140A40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry_idx_after, byte_idx_after, count_after, temp_a, temp_b; } call_SetEventFlagRangeFromImmediate_result_reqBBS_setFlags_8140A40;
/* register form: generated wrapper: SetEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_SetEventFlagRangeFromImmediate_result_reqBBS_setFlags_8140A40 call_SetEventFlagRangeFromImmediate_reqBBS_setFlags_8140A40(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
    return (call_SetEventFlagRangeFromImmediate_result_reqBBS_setFlags_8140A40){ R1, R2, R3, R4, R5 };
}

/* Event flag ranges that the request BBS sets on entry (bn6f reqBBS.s). */
#define EVENT_16F3_ENTRY_IDX 0x16
#define EVENT_16F3_BYTE_IDX  0xF3
#define EVENT_16F3_FLAG_COUNT 0xD
#define EVENT_16C0_ENTRY_IDX 0x16
#define EVENT_16C0_BYTE_IDX  0xC0
#define EVENT_16C0_FLAG_COUNT 0x10

/* Sets the EVENT_16F3 range (13 entries) and the EVENT_16C0 range (16 entries). */
static void set_reqbbs_event_flags_reqBBS_setFlags_8140A40(void) {
    call_SetEventFlagRangeFromImmediate_reqBBS_setFlags_8140A40(EVENT_16F3_ENTRY_IDX, EVENT_16F3_BYTE_IDX, EVENT_16F3_FLAG_COUNT);
    call_SetEventFlagRangeFromImmediate_reqBBS_setFlags_8140A40(EVENT_16C0_ENTRY_IDX, EVENT_16C0_BYTE_IDX, EVENT_16C0_FLAG_COUNT);
}

/* reqBBS_setFlags_8140A40: returns 0 in r0. The callee leaves r1 r2 r3 r5 as they are. */
Next reqBBS_setFlags_8140A40(void) {
    set_reqbbs_event_flags_reqBBS_setFlags_8140A40();
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── reqBBS_RunTextScriptWhoAmI ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5; } call_chatbox_runScript_result_reqBBS_RunTextScriptWhoAmI;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_reqBBS_RunTextScriptWhoAmI call_chatbox_runScript_reqBBS_RunTextScriptWhoAmI(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_reqBBS_RunTextScriptWhoAmI){ R2, R4, R5 };
}

/* Run script `script_idx` from the "Who Am I" text script archive selected by `archive_idx`.
 * The archive pointer is looked up in the TextScriptWhoAmIPtr table. */
static void run_whoami_text_script(u32 archive_idx, u32 script_idx) {
    u32 archive = TextScriptWhoAmIPtr[archive_idx];
    call_chatbox_runScript_reqBBS_RunTextScriptWhoAmI(archive, script_idx);
}

/* reqBBS_RunTextScriptWhoAmI(r0 = archive index, r1 = script index) -> r4, r5 (left by chatbox_runScript) */
Next reqBBS_RunTextScriptWhoAmI(void) {
    run_whoami_text_script(R0, R1);
    RETURN_TO_CALLER();
}
