/*
 * menu/shop.c
 * The shop: screen, item list, stock and purchase.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── reqBBS_initRequestWorkArea_8046CC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_initRequestWorkArea_8046CC8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define REQ_WORK_AREA_SIZE 0x34 /* bytes of request state cleared on init */
#define REQ_TABLE_STRIDE   0x10 /* bytes per entry in the request data table */

/* Clears the request work area, then records the request index, its data-table
 * entry and the text-offset table. Copies the current map into the game state's
 * last-map fields for the return trip. Returns the data table base, which is
 * an output of the original. */
u32 init_request_work_area(u32 request_index) {
    call_ZeroFillByWord_reqBBS_initRequestWorkArea_8046CC8(A_byte_2011C10, REQ_WORK_AREA_SIZE);

    byte_2011C14 = request_index;
    dword_2011C2C = A_dword_8046B98 + request_index * REQ_TABLE_STRIDE;
    dword_2011C34 = A_reqBBS_requestInfo_textOffsets;

    GameState *game_state = eToolkit.GameStatePtr;
    /* one halfword copy: the map group together with the byte that follows it */
    *(u16 *)&game_state->LastMapGroup = *(u16 *)&game_state->MapGroup;

    return A_dword_8046B98;
}

/* reqBBS_initRequestWorkArea_8046CC8(r0 = request index, r10 = toolkit) -> r2 */
Next reqBBS_initRequestWorkArea_8046CC8(void) {
    R2 = init_request_work_area(R0);
    RETURN_TO_CALLER();
}

/* ── ShopControl ── */
/* ShopControl: selects a shop-phase handler via byte_2011C10 (byte offset into
 * the jump table at off_8046D1C) and dispatches to it, preserving r4-r7, r8-r9,
 * r12 and lr across the call. The handler receives:
 *   r0 = its own function pointer, r1 = state offset, r2 = caller r9,
 *   r3 = caller r12, r5 = &byte_2011C10.
 * After the handler returns, r0 and flags are left as the handler leaves them (no caller
 * of ShopControl reads them: its contract); r1/r2/r3 are set to the
 * caller's saved r8/r9/r12 (matching the original's push {r1-r3} / pop {r1-r3}). */

/* register form: dispatches to the selected shop handler, saving and restoring
 * r4-r7, r8-r9, r12, lr exactly as the original's push/pop pairs do */
static void call_shop_handler(u32 state_offset) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    u32 s8 = R8, s9 = R9, s12 = R12, slr = LR;

    R2 = s9;
    R3 = s12;
    R5 = A_byte_2011C10;

    switch (state_offset) {
    case 0:
        GUEST_CALL(shop_initScreen_8046D4C);
        break;
    case 4:
        GUEST_CALL(battle_objectAdvanceCounterToState8_8046DDC);
        break;
    case 8:
        GUEST_CALL(shop_navigateAndUpdateBuyMenu_8046DF8);
        break;
    case 12:
        GUEST_CALL(scramblePanel_tick_8046E06);
        break;
    case 16:
        GUEST_CALL(dialogueEnd_unlockPlayer_8046E48);
        break;
    case 20:
        GUEST_CALL(chatbox_tickBAndExit_8046E84);
        break;
    case 24:
        GUEST_CALL(chatbox_confirmShopPurchase_8046ED2);
        break;
    case 28:
        GUEST_CALL(chatbox_stepContextScript_8047028);
        break;
    case 32:
        GUEST_CALL(shop_stateStepWaitText);
        break;
    case 36:
        GUEST_CALL(shopBuyMenu_handleDialogChoice);
        break;
    case 40:
        GUEST_CALL(shopBuyMenu_confirmPurchase);
        break;
    default:
        break;
    }

    /* Restore as original's pop {r1-r3}; mov r8/r9/r12; pop {r4-r7,pc}:
     * r1 <- saved r8, r2 <- saved r9, r3 <- saved r12 */
    R1 = s8;
    R2 = s9;
    R3 = s12;
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    R8 = s8;
    R9 = s9;
    R12 = s12;
    LR = slr;
}

/* Read the state byte, look up the handler address, and dispatch. */
static void shop_execute(void) {
    u32 offset = byte_2011C10.unk_00;
    call_shop_handler(offset);
}

/* ShopControl() -> r1/r2/r3 = caller's saved r8/r9/r12;
 * r4-r7, r8-r9, r12, lr preserved; flags from handler. */
Next ShopControl(void) {
    shop_execute();
    RETURN_TO_CALLER();
}

/* ── shop_initScreen_8046D4C ── */
void pack_shop_chip_lists(u32 shop_index, Rec_byte_2019A00 *dest1, ShopChipSlot *dest2);
void load_game_data(void);
void text_decompress_message_assets(Rec_text_decompress_message_assets_object *object);
u32 build_shop_list(u32 target, ShopMenuState_shop_buildFilteredList_8047B88 *state_ptr);
Rec_chatbox_upload_window_tile_gfx_chatbox *chatbox_upload_window_tile_gfx(
    Rec_chatbox_upload_window_tile_gfx_chatbox *chatbox);
void copy_table_to_work_buffer(void);
u32 draw_chip_list_rows(u32 first, Rec_byte_2019A00 *entries, u32 menu, Toolkit *toolkit);
void redraw_selected_entry(Rec_draw_highlighted_mail_entry_entry *entry_index);
CopyTilesResult load_area_background_tiles(const AreaBackgroundState *state);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void reset_frame_render_info(void);
void clear_render_mosaic_size(void);
u32 apply_overlay_palette(u32 entry_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
BugfragsCheck get_protected_bugfrags(u32 arg1);
u32 protected_zenny_or_zero(void);
void store_obfuscated_random_token(u32 base, ScrambledCounterRecord *object);

enum {
    SHOP_LCD_CONTROL = 0x1F40,
    SHOP_OVERLAY_PALETTE = 0x18,
    SHOP_FADE_IN = 8,
    SHOP_FADE_SPEED = 0xC,
    SHOP_PRICES_IN_BUGFRAGS = 1,
    SHOP_PHASE_OPENING = 4
};

/* The state of the shop screen; layout as this function uses it. */
typedef struct {
    u8 Phase; /* byte offset of the phase's handler */
    u8 pad_01[3];
    u8 ShopIndex;
    u8 pad_05[0xD];
    u16 ListLength; /* 0x12 */
    u8 pad_14[8];
    const u32 *PriceKind; /* 0x1C: first word of the shop's record */
    u8 pad_20[4];
    u32 TextArchive; /* 0x24 */
    u32 Money;       /* 0x28: Zenny or BugFrags, whatever the shop takes */
} ShopScreen;

/* Open the shop: build its list, load its pictures and its greeting, and read how much the player can spend. */
void init_shop_screen(ScrambledCounterRecord *shop_record) {
    ShopScreen *shop = (ShopScreen *)shop_record;

    pack_shop_chip_lists(shop->ShopIndex, byte_2019A00, (ShopChipSlot *)byte_201AE00);
    load_game_data();
    text_decompress_message_assets((Rec_text_decompress_message_assets_object *)shop);
    shop->ListLength = build_shop_list(0, (ShopMenuState_shop_buildFilteredList_8047B88 *)shop);
    chatbox_upload_window_tile_gfx((Rec_chatbox_upload_window_tile_gfx_chatbox *)shop);
    copy_table_to_work_buffer();
    draw_chip_list_rows(0, byte_2019A00, (uintptr_t)shop, &eToolkit);
    redraw_selected_entry((Rec_draw_highlighted_mail_entry_entry *)shop);
    load_area_background_tiles((const AreaBackgroundState *)shop);
    walk_emotion_records((EmotionRecord *)(uintptr_t)A_byte_8046B8C, 0, 0);
    reset_and_run_chatbox_script((u16 *)(uintptr_t)shop->TextArchive, 0);

    set_render_info_lcd_control_SetRenderInfoLCDControl(SHOP_LCD_CONTROL);
    reset_frame_render_info();
    clear_render_mosaic_size();
    apply_overlay_palette(SHOP_OVERLAY_PALETTE);
    set_screen_fade(SHOP_FADE_IN, SHOP_FADE_SPEED, 0);

    if (*shop->PriceKind == SHOP_PRICES_IN_BUGFRAGS) {
        shop->Money = get_protected_bugfrags(0).bugfrags;
    } else {
        shop->Money = protected_zenny_or_zero();
    }
    store_obfuscated_random_token(shop->Money, shop_record);
    shop->Phase = SHOP_PHASE_OPENING;
}

/* shop_initScreen_8046D4C(r5 = shop screen) */
Next shop_initScreen_8046D4C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_shop_screen(G(ScrambledCounterRecord, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectAdvanceCounterToState8_8046DDC ── */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);

/* layout as this function uses it: only the step counter in the menu object */
typedef struct {
    u8 pad_00[8];
    u8 Counter;
} ShopMenuCounterRecord;

enum { COUNTER_STEP = 2, COUNTER_LIMIT = 0x15, STATE_COUNTER_DONE = 8 };

/* Advance the object's step counter. Once it reaches the limit, clamp it there and
 * switch the object's main state. Then run the shop buy menu's frame update for the
 * object. */
void battle_objectAdvanceCounterToState8(Rec_byte_2011C10 *object) {
    ShopMenuCounterRecord *record = (ShopMenuCounterRecord *)object;
    u32 counter = record->Counter + COUNTER_STEP;

    record->Counter = counter;
    if (counter >= COUNTER_LIMIT) {
        record->Counter = COUNTER_LIMIT;
        object->unk_00 = STATE_COUNTER_DONE;
    }
    shop_buy_menu_update_frame((ShopBuyMenuState *)object);
}

/* battle_objectAdvanceCounterToState8_8046DDC(r5 = object) */
Next battle_objectAdvanceCounterToState8_8046DDC(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    battle_objectAdvanceCounterToState8(G(Rec_byte_2011C10, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── shop_navigateAndUpdateBuyMenu_8046DF8 ── */
u32 battle_menu_navigate(Rec_battle_menu_navigate_menu *menu, u32 r2, u32 r3);
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);

/* Runs the battle menu's input frame, then one shop buy-menu frame on the same
 * menu. The two extra values only go to the input handler. */
void battle_menu_then_shop_frame(Rec_battle_menu_navigate_menu *menu, ShopBuyMenuState *menu_address, u32 navigate_data,
                                 u32 navigate_value) {
    battle_menu_navigate(menu, navigate_data, navigate_value);
    shop_buy_menu_update_frame(menu_address);
}

/* shop_navigateAndUpdateBuyMenu_8046DF8(r2, r3 = input handler values, r5 = menu) */
Next shop_navigateAndUpdateBuyMenu_8046DF8(void) {
    u32 saved_r4 = R4, menu_address = R5, saved_r6 = R6, saved_r7 = R7;
    battle_menu_then_shop_frame(G(Rec_battle_menu_navigate_menu, menu_address), G(ShopBuyMenuState, menu_address), R2,
                                R3);
    R4 = saved_r4, R5 = menu_address, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── scramblePanel_tick_8046E06 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 scrambled_counter_from_object(ScrambledCounterRecord *object);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);

enum {
    SCRAMBLE_CHATBOX_FLAG = 8,
    SCRAMBLE_TICKS_A_FRAME = 2,
    SCRAMBLE_FRAMES = 0x10,
    SCRAMBLE_STATE_LEAVE = 0x10,
    SCRAMBLE_FADE = 0xC,
    SCRAMBLE_FADE_TIMER = 0xC
};

/* Count down the scramble panel's ticker, and after SCRAMBLE_FRAMES runs of it leave with a screen fade.
 * Nothing counts while the chatbox flag is clear or while the shown counter differs from the real one. */
static void count_scramble_ticks(Rec_animate_scramble_panel_state_ptr *panel) {
    if (chatbox_mask_eFlags(SCRAMBLE_CHATBOX_FLAG) == 0 ||
        scrambled_counter_from_object((ScrambledCounterRecord *)panel) != panel->unk_28) {
        return;
    }

    s32 ticks = panel->unk_08 - SCRAMBLE_TICKS_A_FRAME;
    panel->unk_08 = ticks;
    if (ticks > 0) {
        return;
    }
    panel->unk_08 = 0;

    u32 frames = panel->unk_0A + 1;
    panel->unk_0A = frames;
    if (frames < SCRAMBLE_FRAMES) {
        return;
    }
    panel->unk_0A = 0;
    panel->unk_00 = SCRAMBLE_STATE_LEAVE;
    set_screen_fade(SCRAMBLE_FADE, SCRAMBLE_FADE_TIMER, 0);
}

/* One frame of the scramble panel: its countdown, then the shop menu it is part of. */
void animate_scramble_panel(Rec_animate_scramble_panel_state_ptr *panel) {
    count_scramble_ticks(panel);
    shop_buy_menu_update_frame((ShopBuyMenuState *)panel);
}

/* scramblePanel_tick_8046E06(r5 = panel) -> r0 = 0, flags from it */
Next scramblePanel_tick_8046E06(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    animate_scramble_panel(G(Rec_animate_scramble_panel_state_ptr, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dialogueEnd_unlockPlayer_8046E48 ── */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);
u32 screen_fade_active_flag(void);
u32 scrambled_counter_from_object(ScrambledCounterRecord *object);
void sync_protected_bugfrags(u32 bugfrags);
void protect_zenny(u32 zenny);
EventFlagByte end_nonnpc_dialogue(void);
u32 reset_to_opening_state(void);

enum { SHOP_CURRENCY_BUGFRAGS = 1 };

/* Leave the shop once the screen has faded: store what is left of the money, unlock the player
 * and go back to the map. Returns whether that is done. Nothing happens if the money does not
 * match its scrambled copy. */
u32 handle_dialogue_unlock(Rec_handle_dialogue_unlock_dialogue_ptr *dialogue_ptr) {
    shop_buy_menu_update_frame((ShopBuyMenuState *)dialogue_ptr);
    if (screen_fade_active_flag() == true) {
        return false;
    }

    u32 money = dialogue_ptr->unk_28;
    if (scrambled_counter_from_object((ScrambledCounterRecord *)dialogue_ptr) != money) {
        return false;
    }
    if (*dialogue_ptr->unk_1C == SHOP_CURRENCY_BUGFRAGS) {
        sync_protected_bugfrags(money);
    } else {
        protect_zenny(money);
    }
    end_nonnpc_dialogue();
    reset_to_opening_state();
    return true;
}

/* dialogueEnd_unlockPlayer_8046E48(r5 = shop menu) -> r0, flags */
Next dialogueEnd_unlockPlayer_8046E48(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7; /* the shop writes them */
    R0 = handle_dialogue_unlock(G(Rec_handle_dialogue_unlock_dialogue_ptr, R5));
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_tickBAndExit_8046E84 ── */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
void chatbox_or_eFlags2009F38(u32 bits);

enum {
    SHOP_CHATBOX_ANSWERED = 0x20, /* chatbox flags */
    SHOP_CHATBOX_CLOSING = 0x40,
    SHOP_SCRIPT_CONFIRM = 1, /* scripts of the shop's text archive */
    SHOP_SCRIPT_GOODBYE = 3,
    SHOP_STEP_CONFIRM = 8,
    SHOP_STEP_LEAVE = 12
};

/* One frame of the shop while its first text waits for an answer: B or the answer "no" ends the
 * shop with the goodbye text, any other answer goes on to the next text. */
static void wait_shop_answer(Rec_chatbox_tick_cb *shop) {
    u16 *texts = (u16 *)(uintptr_t)shop->unk_24;

    shop_buy_menu_update_frame((ShopBuyMenuState *)shop);
    if (eToolkit.JoypadPtr->Pressed & JOYPAD_B) {
        play_sound_effect(SOUND_UNSELECT_68, 0);
    } else if (chatbox_mask_eFlags(SHOP_CHATBOX_ANSWERED) == 0) {
        return;
    } else if (chatbox_get_state() != 0) {
        chatbox_runScript_impl(texts, SHOP_SCRIPT_CONFIRM);
        shop->unk_00 = SHOP_STEP_CONFIRM;
        return;
    }
    chatbox_or_eFlags2009F38(SHOP_CHATBOX_CLOSING);
    chatbox_runScript_impl(texts, SHOP_SCRIPT_GOODBYE);
    shop->unk_00 = SHOP_STEP_LEAVE;
}

/* chatbox_tickBAndExit_8046E84(r5 = shop menu) */
Next chatbox_tickBAndExit_8046E84(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7; /* the shop writes them */
    wait_shop_answer(G(Rec_chatbox_tick_cb, R5));
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_confirmShopPurchase_8046ED2 ── */
/* register form: calls shopBuyMenu_updateFrame_8047134 outside this file, which has no typed C interface yet */
static void call_refresh_chatbox(void) {
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
}

/* register form: calls chatbox_mask_eFlags2009F38 outside this file, which has no typed C interface yet */
/* register form: relies on chatbox_mask_eFlags2009F38 leaving r0: its Z is r0 == 0 (and r0, r1), so testing
 * r0 is the original's branch on Z */
static u32 chatbox_mask_flag(u32 flag) {
    R0 = flag;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return R0;
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound(u32 sound) {
    R0 = sound;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls PlaySoundEffect with R7=0xFF (success path: "item acquired" marker,
 * preserved across the call so the function returns with R7=0xFF) */
static void play_sound_success(u32 sound) {
    R7 = 0xFF;
    R0 = sound;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls chatbox_GetState_8045F4C outside this file, which has no typed C interface yet */
static u32 shop_chatbox_state(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return R0;
}

/* register form: calls checkScrambledCounter_8047366 outside this file, which has no typed C interface yet.
 * Inputs R0=counter R1=mult R2=cost; result in flags (Z=1 → check passed). */
static bool scrambled_check_fails(u32 counter, u32 mult, u32 cost) {
    R0 = counter;
    R1 = mult;
    R2 = cost;
    GUEST_CALL(checkScrambledCounter_8047366);
    return !ZERO_FLAG();
}

/* register form: calls chatbox_processPurchaseIfNotOwned outside this file, which has no typed C interface yet.
 * Inputs R0=code R1=param R7=item_ptr R8=remaining; result in flags (Z=1 → available). */
static bool availability_fails(u32 code, u32 param, u32 item_ptr) {
    R0 = code;
    R1 = param;
    R7 = item_ptr;
    GUEST_CALL(chatbox_processPurchaseIfNotOwned);
    return !ZERO_FLAG();
}

/* register form: calls GiveChips outside this file, which has no typed C interface yet.
 * R0 (chip code) arrives from chatbox_processPurchaseIfNotOwned; R2=qty. Preserves R4,R5,R7,R8. */
static u32 give_chips(u32 chip_code, u32 qty) {
    R2 = qty;
    GUEST_CALL(GiveChips);
    return R0;
}

/* register form: calls GiveItem outside this file, which has no typed C interface yet */
static u32 give_item_sub_8046ED2(u32 id, u32 qty) {
    R0 = id;
    R1 = qty;
    GUEST_CALL(GiveItem);
    return R0;
}

/* register form: calls GiveNaviCustPrograms outside this file, which has no typed C interface yet */
static u32 give_navicust(u32 prog, u32 qty) {
    R0 = prog;
    R2 = qty;
    GUEST_CALL(GiveNaviCustPrograms);
    return R0;
}

/* register form: calls storeObfuscatedRandomToken_804733C outside this file, which has no typed C interface yet */
static void store_obfuscated_token(u32 value) {
    R0 = value;
    GUEST_CALL(storeObfuscatedRandomToken_804733C);
}

static inline void run_chatbox_script_sub_8046ED2(u32 archive, u32 script_idx) {
    chatbox_runScript_impl((u16 *)(uintptr_t)archive, script_idx);
}

/* register form: calls shop_consumeMatchingEntry_8048DAE outside this file, which has no typed C interface yet */
static void record_purchase(u32 selected_idx, u32 kind, u32 code, u32 param) {
    R0 = selected_idx;
    R1 = kind;
    R2 = code;
    R3 = param;
    GUEST_CALL(shop_consumeMatchingEntry_8048DAE);
}

/* register form: calls shop_buildFilteredList_8047B88 outside this file, which has no typed C interface yet.
 * R7 = item_ptr is an input to shop_buildFilteredList_8047B88. */
static u32 get_updated_code(u32 code) {
    R0 = code;
    GUEST_CALL(shop_buildFilteredList_8047B88);
    return R0;
}

/* register form: calls menu_clampListScrollAfterCountChange_8047CB6 outside this file, which has no typed C interface yet */
static void menu_clamp_list(void) {
    GUEST_CALL(menu_clampListScrollAfterCountChange_8047CB6);
}

/* Handle item/chip/navi-cust selection in the shop menu.
 * ctx (r5) is the dialog-box state pointer. Returns 0 (always). */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static u32 handle_item_selection_inner(Rec_handle_item_selection_ctx *ctx, u32 entry_r11) {
    call_refresh_chatbox();

    /* If both confirm buttons are pressed, mark "pressed" and play unselect sound */
    if (chatbox_mask_flag(0x20) && chatbox_mask_flag(0x100)) {
        ctx->unk_07 = 1;
        play_sound(SOUND_UNSELECT_68);
    }

    /* Gate: flag 8 must be set to proceed */
    if (!chatbox_mask_flag(8)) {
        return 0;
    }

    /* If chatbox is busy displaying text */
    if (shop_chatbox_state() != 0) {
        if (!ctx->unk_07) {
            play_sound(SOUND_UNSELECT_68);
        }
        run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
        ctx->unk_00 = 8;
        return 0;
    }

    /* Compute adjusted cost: type 1 uses raw cost, others multiply by 100 */
    u32 type_val = *ctx->unk_1C;
    Rec_handle_item_selection_item_ptr *item_ptr = ctx->unk_20;
    u32 raw_cost = item_ptr->unk_06;
    u32 mult = (type_val == 1) ? 1 : 0x64;
    u32 adjusted_cost = raw_cost * mult;

    /* Verify scrambled counter allows the purchase */
    u32 counter = ctx->unk_28;
    if (scrambled_check_fails(counter, mult, adjusted_cost)) {
        run_chatbox_script_sub_8046ED2(ctx->unk_24, 8);
        play_sound(SOUND_CANT_JACK_IN);
        ctx->unk_00 = 0x1C;
        return 0;
    }

    s32 remaining = counter - adjusted_cost;
    if (remaining < 0) {
        run_chatbox_script_sub_8046ED2(ctx->unk_24, 8);
        play_sound(SOUND_CANT_JACK_IN);
        ctx->unk_00 = 0x1C;
        return 0;
    }

    /* Play select sound when browsing a "type 2" category */
    if (type_val == 2) {
        play_sound(SOUND_SELECT_67);
    }

    /* Dispatch by item kind byte */
    item_ptr = ctx->unk_20;
    u32 kind = item_ptr->unk_00;
    u32 script_idx;

    if (kind == 2) {
        /* Chip */
        if (type_val == 2) {
            /* Special chip: store to 0x2C, set state 0x28, run script 6 */
            ctx->unk_2C = remaining;
            store_obfuscated_token(remaining);
            ctx->unk_00 = 0x28;
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 6);
            return 0;
        }
        u32 chip_code = item_ptr->unk_02;
        if (availability_fails(chip_code, item_ptr->unk_04, (u32)(uintptr_t)item_ptr)) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
            ctx->unk_00 = 8;
            return 0;
        }
        if (give_chips(chip_code, 1) != 0) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 9);
            play_sound(SOUND_CANT_JACK_IN);
            ctx->unk_00 = 0x1C;
            return 0;
        }
        script_idx = 7;
    } else if (kind == 1) {
        /* Item */
        u32 item_id = item_ptr->unk_02;
        if (availability_fails(item_id, 0xFF, (u32)(uintptr_t)item_ptr)) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
            ctx->unk_00 = 8;
            return 0;
        }
        if (give_item_sub_8046ED2(item_id, 1) != 0) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 9);
            play_sound(SOUND_CANT_JACK_IN);
            ctx->unk_00 = 0x1C;
            return 0;
        }
        script_idx = 6;
    } else {
        /* Navi Cust Program */
        u32 prog_code = item_ptr->unk_02;
        if (availability_fails(prog_code, item_ptr->unk_04, (u32)(uintptr_t)item_ptr)) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
            ctx->unk_00 = 8;
            return 0;
        }
        if (give_navicust(prog_code + 0x90, 1) != 0) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 9);
            play_sound(SOUND_CANT_JACK_IN);
            ctx->unk_00 = 0x1C;
            return 0;
        }
        script_idx = 0xC;
    }

    /* Success: update counter, record purchase, refresh menu list */
    ctx->unk_28 = remaining;
    store_obfuscated_token(remaining);

    item_ptr = ctx->unk_20;
    type_val = *ctx->unk_1C;
    record_purchase(ctx->unk_04, item_ptr->unk_00, item_ptr->unk_02, item_ptr->unk_04);

    /* Reload item_ptr and pass it as R7 input to shop_buildFilteredList_8047B88 */
    item_ptr = ctx->unk_20;
    ctx->unk_12 = get_updated_code(item_ptr->unk_02);
    menu_clamp_list();

    ctx->unk_00 = 0x1C;
    run_chatbox_script_sub_8046ED2(ctx->unk_24, script_idx);
    ctx->unk_0D = 0xFF;
    play_sound_success(SOUND_UNK_73);
    return 0;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 handle_item_selection(Rec_handle_item_selection_ctx *ctx, u32 entry_r11) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)ctx;
    u32 closed_result = handle_item_selection_inner(ctx, entry_r11);
    R5 = kept_r5;
    return closed_result;
}

/* chatbox_confirmShopPurchase_8046ED2(r5 = ctx) -> r0 = 0, nz/c/v from final R0 */
Next chatbox_confirmShopPurchase_8046ED2(void) {
    R0 = handle_item_selection(G(Rec_handle_item_selection_ctx, R5), R11);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepContextScript_8047028 ── */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    CHATBOX_CONTEXT_EVENT_MASK = 8,
    CHATBOX_REPEAT_SPEED = 8,
    CHATBOX_INITIAL_SPEED = 0x20,
    CHATBOX_REPEAT_SCRIPT = 1,
    CHATBOX_INITIAL_SCRIPT = 0xA
};

/* Shop menu record; layout as this function uses it. */

/* Update the shop menu and restart its dialogue while the event is active. */
void chatbox_stepContextScript(ShopMenuRecord *menu) {
    shop_buy_menu_update_frame((ShopBuyMenuState *)menu);

    if (chatbox_mask_eFlags(CHATBOX_CONTEXT_EVENT_MASK) == 0) {
        return;
    }

    u32 scriptIndex = CHATBOX_REPEAT_SCRIPT;
    u8 speed = CHATBOX_REPEAT_SPEED;

    if (menu->repeatFlag == 0) {
        scriptIndex = CHATBOX_INITIAL_SCRIPT;
        speed = CHATBOX_INITIAL_SPEED;
    }

    /* Set the dialogue speed before fetching the script archive. */
    menu->textSpeed = speed;
    chatbox_runScript_impl(menu->textArchive, scriptIndex);
}

Next chatbox_stepContextScript_8047028(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    chatbox_stepContextScript(G(ShopMenuRecord, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── shop_stateStepWaitText ── */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    CHATBOX_FLAG_TEXT_WAIT = 8,       /* chatbox flag checked while the shop's text is shown */
    SHOP_STATE_NEXT_AFTER_TEXT = 0x0C /* shop state that follows the text */
};

/* Per-frame shop step while text is shown: update the buy menu, then move on to
 * the next shop state once chatbox flag 8 reads as set by the mask query. */
void shop_wait_for_text_step(Rec_byte_2011C10 *shop_state) {
    shop_buy_menu_update_frame((ShopBuyMenuState *)shop_state);

    if (chatbox_mask_eFlags(CHATBOX_FLAG_TEXT_WAIT) != 0) {
        shop_state->unk_00 = SHOP_STATE_NEXT_AFTER_TEXT;
    }
}

/* shop_stateStepWaitText: 08047050-08047066 THUMB, bn6f asm03_2.s:2111 inputs: r5, lr. */
Next shop_stateStepWaitText(void) {
    u32 saved_r4 = R4, state = R5, saved_r6 = R6, saved_r7 = R7;
    shop_wait_for_text_step(G(Rec_byte_2011C10, state));
    R4 = saved_r4, R5 = state, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_handleDialogChoice ── */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);

/* The shop menu's fields used by the dialog choice; layout as this function uses it. */

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_shopBuyMenu_handleDialogChoice(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_entry(u32 index);
/* generated wrapper: chatbox_8045EEC calls its typed function chatbox_entry directly (C values, no guest registers) */
static inline u32 call_chatbox_8045EEC(u32 index) {
    return chatbox_entry(index);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

enum {
    SHOP_DIALOG_CHOICE_FLAG_BASE = 0x2420, /* event flag of the first dialog choice */
    CHOICE_READY_FLAG = 8,                 /* chatbox flag: the choice has been made */
    MENU_CHOICE_HANDLED = 0xFF
};

/* Handle the shop's dialog choice. Once the chatbox reports a choice, record the chosen option as an
 * event flag, mark the menu, enter its next state and run the follow-up text script. */
void shopBuyMenu_applyDialogChoice(ShopDialogMenu *menu) {
    shop_buy_menu_update_frame((ShopBuyMenuState *)menu);

    /* True means the choice-ready flag is clear: nothing more to do. */
    if (call_chatbox_mask_eFlags2009F38_shopBuyMenu_handleDialogChoice(CHOICE_READY_FLAG)) {
        return;
    }

    u32 chosenOption = call_chatbox_8045EEC(0);
    call_SetEventFlag(SHOP_DIALOG_CHOICE_FLAG_BASE + chosenOption);

    menu->unk_0D = MENU_CHOICE_HANDLED;
    menu->State = menu->NextState;

    chatbox_runScript_impl(menu->DescriptionArchive, menu->ScriptIndex);
}

Next shopBuyMenu_handleDialogChoice(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6;
    shopBuyMenu_applyDialogChoice(G(ShopDialogMenu, menu));
    R4 = saved_r4;
    R5 = menu;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_confirmPurchase ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 scrambled_counter_from_object(ScrambledCounterRecord *object);
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu);
ChatboxProcessPurchaseCheck purchase_flag_if_not_owned(u32 item_id, u32 code, CutsceneCameraInfo *menu);
GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);
void store_obfuscated_random_token(u32 base, ScrambledCounterRecord *object);
u32 find_matching_entry(u32 record_index, u32 want_tag, u32 want_key, u32 want_sub);
u32 build_shop_list(u32 target, ShopMenuState_shop_buildFilteredList_8047B88 *state_ptr);
void clamp_list_scroll_after_count_change(MenuListState *list);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Shop menu state, layout as this function uses it */

enum {
    CHATBOX_WAIT_FLAG_shopBuyMenu_confirmPurchase = 8, /* chatbox flag that lets the purchase go ahead */
    STATE_PURCHASE_REJECTED = 8,
    STATE_SHOW_RESULT = 0x1C,
    REJECTED_TEXT_SCRIPT = 1,
    PURCHASED_TEXT_SCRIPT = 7,
    REFUNDED_TEXT_SCRIPT = 9,
    UNK_0D_AFTER_PURCHASE = 0xFF,
    CHIPS_PER_PURCHASE = 1,
};

/* Confirm the purchase of the highlighted shop entry. Chips are handed over here;
 * if they can't be given, the money is restored and the shopkeeper says so. */
void confirm_shop_purchase(ShopPurchaseMenu *menu) {
    shop_buy_menu_update_frame((ShopBuyMenuState *)menu);

    /* wait until the chatbox flag is set */
    if (chatbox_mask_eFlags(CHATBOX_WAIT_FLAG_shopBuyMenu_confirmPurchase) == 0) {
        return;
    }

    /* stop if the scrambled counter fails its check */
    u32 expected_money = menu->Money;
    if (scrambled_counter_from_object((ScrambledCounterRecord *)menu) != expected_money) {
        return;
    }

    Rec_confirm_shop_purchase_item *item = menu->SelectedItem;
    ChatboxProcessPurchaseCheck purchase =
        purchase_flag_if_not_owned(item->unk_02, item->unk_04, (CutsceneCameraInfo *)menu);
    if (purchase.not_owned) {
        chatbox_runScript_impl(menu->TextArchive, REJECTED_TEXT_SCRIPT);
        menu->State = STATE_PURCHASE_REJECTED;
        return;
    }

    if (give_chips_GiveChips(purchase.item_id, purchase.code, CHIPS_PER_PURCHASE).chipsAdded != 0) {
        /* the chip couldn't be given: refund */
        u32 refund = menu->MoneyBackup;
        menu->Money = refund;
        store_obfuscated_random_token(refund, (ScrambledCounterRecord *)menu);
        chatbox_runScript_impl(menu->TextArchive, REFUNDED_TEXT_SCRIPT);
        play_sound_effect(SOUND_CANT_JACK_IN, 0);
        menu->State = STATE_SHOW_RESULT;
        return;
    }

    /* purchase succeeded: commit the new money value */
    u32 money = menu->Money;
    menu->MoneyBackup = money;
    store_obfuscated_random_token(money, (ScrambledCounterRecord *)menu);

    /* take the bought entry out of the shop's stock */
    item = menu->SelectedItem;
    u32 shop_index = menu->ShopIndex;
    find_matching_entry(shop_index, item->unk_00, item->unk_02, item->unk_04);

    /* rebuild the item list and keep the cursor in range */
    item = menu->SelectedItem;
    menu->ItemCount = build_shop_list(item->unk_02, (ShopMenuState_shop_buildFilteredList_8047B88 *)menu);
    clamp_list_scroll_after_count_change((MenuListState *)menu);

    menu->State = STATE_SHOW_RESULT;
    chatbox_runScript_impl(menu->TextArchive, PURCHASED_TEXT_SCRIPT);
    menu->unk_0D = UNK_0D_AFTER_PURCHASE;
    play_sound_effect(SOUND_UNK_73, 0);
}

/* shopBuyMenu_confirmPurchase(r5 = shop menu state) */
Next shopBuyMenu_confirmPurchase(void) {
    u32 menu = R5, saved_r6 = R6;
    confirm_shop_purchase(G(ShopPurchaseMenu, menu));
    R5 = menu;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_updateFrame_8047134 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void dispatch_state_handler_dispatchStateHandler_81179AE(void);
bool clear_queue_if_matched(CutsceneCameraInfo *owner);
u32 build_shop_list(u32 target, ShopMenuState_shop_buildFilteredList_8047B88 *state_ptr);
void clamp_list_scroll_after_count_change(MenuListState *list);
void copy_table_to_work_buffer(void);
u32 draw_chip_list_rows(u32 first, Rec_byte_2019A00 *entries, u32 menu, Toolkit *toolkit);
u32 run_event_step(EventStepObject *object);
void redraw_selected_entry(Rec_draw_highlighted_mail_entry_entry *entry_index);
CopyTilesResult load_area_background_tiles(const AreaBackgroundState *state);
ColumnStep advance_column(u32 x, u32 y, u32 column);
u32 queue_scroll_arrow(u32 x, u32 attr0, u32 arrow, const ShopMenuState *menu);

enum {
    MENU_BACKGROUND_LAYER = 2,
    MENU_FILL_WIDTH_TILES = 32,
    MENU_FILL_HEIGHT_TILES = 20,

    STATE_NO_CURSOR_A = 0x4,
    STATE_BROWSING = 0x8, /* the only state that advances the cursor animation */
    STATE_NO_CURSOR_B = 0xC,
    STATE_NO_CURSOR_C = 0x10,

    CURSOR_TOP_Y = 8, /* cursor y on the first row; rows are 16 pixels apart */
    SHOP_VISIBLE_ROWS = 5,

    SCROLL_ARROW_X = 0x50,
    UP_ARROW_Y = 3,
    DOWN_ARROW_Y = 0x55
};

/* Shop "buy" menu work area, layout as this function uses it */
typedef struct {
    u8 State;
    u8 pad_01[10];
    u8 CursorAnim; /* cursor animation counter */
    u8 pad_0C;
    u8 RebuildList; /* the item list must be rebuilt and recounted */
    u16 BusyTimer;
    u8 pad_10[2];
    u16 ItemCount;
    u16 CursorRow;
    u8 pad_16[2];
    u16 Scroll; /* index of the first visible item */
} ShopBuyMenuFields;

/* One frame of the shop's buy menu: update the scene, refresh the item list if
 * needed, then draw the cursor and the scroll arrows. */
ShopFrameEnd shop_buy_menu_update_frame(ShopBuyMenuState *menu) {
    ShopBuyMenuFields *fields = (ShopBuyMenuFields *)menu;

    fill_background_rect(0, 0, MENU_BACKGROUND_LAYER, 0, MENU_FILL_WIDTH_TILES, MENU_FILL_HEIGHT_TILES);
    run_all_update_handlers();
    update_estruct_sprites();
    dispatch_state_handler_dispatchStateHandler_81179AE();

    /* The list is redrawn unless nothing is queued, busy or waiting for a recount */
    bool redraw_list = true;
    if (!clear_queue_if_matched((CutsceneCameraInfo *)menu) && fields->BusyTimer == 0) {
        if (fields->RebuildList == 0) {
            redraw_list = false;
        } else {
            fields->RebuildList = 0;
            fields->ItemCount = build_shop_list(0, (ShopMenuState_shop_buildFilteredList_8047B88 *)menu);
        }
    }

    if (redraw_list) {
        clamp_list_scroll_after_count_change((MenuListState *)menu);
        copy_table_to_work_buffer();
        draw_chip_list_rows(fields->Scroll, byte_2019A00, (uintptr_t)menu, &eToolkit);
        run_event_step((EventStepObject *)menu);
    }

    redraw_selected_entry((Rec_draw_highlighted_mail_entry_entry *)menu);
    CopyTilesResult tiles = load_area_background_tiles((const AreaBackgroundState *)menu);

    /* Move the background one step on both axes */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG1ScrollX--;
    render_info->BG1ScrollY--;

    /* No cursor or arrows in these menu states */
    u32 state = fields->State;
    if (state == STATE_NO_CURSOR_A || state == STATE_NO_CURSOR_B || state == STATE_NO_CURSOR_C) {
        return (ShopFrameEnd){tiles.row, state, state};
    }

    /* Cursor next to the selected row */
    u32 cursor_y = (fields->CursorRow << 4) + CURSOR_TOP_Y;
    ColumnStep cursor = advance_column(0, cursor_y, fields->CursorAnim);
    if (fields->State == STATE_BROWSING) {
        fields->CursorAnim = cursor.next_column;
    }

    /* Scroll arrows only matter once the list fills the window */
    u32 item_count = fields->ItemCount;
    if (item_count < SHOP_VISIBLE_ROWS) {
        return (ShopFrameEnd){cursor_y, item_count, SHOP_VISIBLE_ROWS};
    }

    /* Up arrow: there are items above the window */
    if (fields->Scroll != 0) {
        queue_scroll_arrow(SCROLL_ARROW_X, UP_ARROW_Y, 0, (const ShopMenuState *)menu);
    }

    /* Down arrow: there are items below the window */
    u32 scroll = fields->Scroll;
    u32 items_from_top = fields->ItemCount - scroll;
    if ((s32)items_from_top <= SHOP_VISIBLE_ROWS) {
        return (ShopFrameEnd){scroll, items_from_top, SHOP_VISIBLE_ROWS};
    }

    queue_scroll_arrow(SCROLL_ARROW_X, DOWN_ARROW_Y, 1, (const ShopMenuState *)menu);
    return (ShopFrameEnd){DOWN_ARROW_Y, items_from_top, SHOP_VISIBLE_ROWS};
}

Next shopBuyMenu_updateFrame_8047134(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9;
    shop_buy_menu_update_frame(G(ShopBuyMenuState, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7; /* r4-r7 are preserved */
    R8 = saved_r8, R9 = saved_r9;
    RETURN_TO_CALLER();
}

/* ── text_decompressMessageAssets_80471F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Unpacks the three LZ77-compressed message text assets into their RAM buffers.
 * The first source is found by following the pointer chain at object+0x1C, then +4.
 * The caller's r5 (the object) is preserved. */
void text_decompress_message_assets(Rec_text_decompress_message_assets_object *object) {
    Rec_text_decompress_message_assets_asset_table *asset_table = object->unk_1C;
    u32 first_source = asset_table->unk_04;

    bios_lz77_unpack((const void *)(uintptr_t)first_source, A_unk_2029A00);
    bios_lz77_unpack((const void *)(uintptr_t)A_CompText873DE4C, A_eDecomp202BA00);
    bios_lz77_unpack((const void *)(uintptr_t)A_CompText873ECC8, A_eDecompressedTextArchive202DA00);
}

/* text_decompressMessageAssets_80471F8: input r5, output r5 (unchanged) */
Next text_decompressMessageAssets_80471F8(void) {
    text_decompress_message_assets(G(Rec_text_decompress_message_assets_object, R5));
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_queueScrollArrowOam_804722C ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Shop menu state, layout as this function uses it. */

enum {
    ARROW_ANIM_FRAME_MASK = 0x1F /* the arrow animation repeats every 32 frames */
};

/* Queue the sprite for one of the shop buy list's scroll arrows.
 * x and attr0 form the first two OAM attributes; arrow picks the top (0) or
 * bottom (1) arrow's tile (two tiles apart). The base tile cycles over a
 * 32-frame animation.
 * Returns 0 (the sprite layer used) if the arrow was queued. If the arrows are
 * hidden, nothing is queued and arrow is returned unchanged. */
u32 queue_scroll_arrow(u32 x, u32 attr0, u32 arrow, const ShopMenuState *menu) {
    if (menu->HideScrollArrow != 0) {
        return arrow;
    }

    u32 attr01 = (x << 16) | attr0;
    u32 animFrame = *eToolkit.CurFramePtr & ARROW_ANIM_FRAME_MASK;
    /* byte_8047268: one halfword of OAM attr2 per animation frame */
    u32 attr2 = byte_8047268[animFrame] + (arrow << 1);
    u32 layer = 0;

    queue_sprite_oam_entry(attr01, attr2, layer, 1);
    return layer;
}

/* shopBuyMenu_queueScrollArrowOam_804722C(r0 = x, r1 = attr0, r2 = arrow, r5 = menu state) -> r2 */
Next shopBuyMenu_queueScrollArrowOam_804722C(void) {
    R2 = queue_scroll_arrow(R0, R1, R2, G(ShopMenuState, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_emitColumnEntry_80472E8 ── */
/* byte_8047318: halfword table indexed by column -- columns 0-5 hold
 * 0xE002, columns 6-11 hold 0xE006, columns 12-17 hold 0xE00A. */
#define COLUMN_COUNT 0x12
/* Sprite size 1 in OAM attribute 1, the upper halfword of the packed attribute pair. */
#define OAM_ATTR01_SIZE_1 0x40000000

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_emit_column(u32 packed, u16 entry) {
    queue_sprite_oam_entry(packed, entry, 0, 0);
}

/* Queue one sprite at (x, y) using the current column's table entry as its
 * third attribute, then advance the 18-column counter, wrapping back to 0 once
 * it passes the last column (the original compares signed, so negative counters
 * are left to keep incrementing). */
ColumnStep advance_column(u32 x, u32 y, u32 column) {
    u32 attr01 = OAM_ATTR01_SIZE_1 | (x << 16) | y;
    u16 entry = byte_8047318[column];

    call_emit_column(attr01, entry);

    u32 next = column + 1;
    if ((s32)next >= COLUMN_COUNT) {
        next = 0;
    }

    ColumnStep result = {entry, next, 0};
    return result;
}

/* sprite_emitColumnEntry_80472E8(r0 = x, r1 = y, r2 = column counter) -> r2 = next column
 * Passes the position plus the column's table entry on to sprite_queueOamEntryThunk_802FE28. */
Next sprite_emitColumnEntry_80472E8(void) {
    ColumnStep result = advance_column(R0, R1, R2);
    R2 = result.next_column;
    RETURN_TO_CALLER();
}

/* ── storeObfuscatedRandomToken_804733C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

enum { LOW_NIBBLE_MASK = 0xF };

/* Roll a nonzero random byte and store an obfuscated token built from it:
 *     ~(((base + byte) << 8) | (high nibble << 28) | (low nibble ^ high nibble))
 */
void store_obfuscated_random_token(u32 base, ScrambledCounterRecord *object) {
    u32 byte;
    do {
        byte = call_GetPositiveSignedRNG() & 0xFF;
    } while (byte == 0);

    u32 high_nibble = byte >> 4;
    u32 folded_nibbles = (byte & LOW_NIBBLE_MASK) ^ high_nibble;
    u32 token = ((base + byte) << 8) | (high_nibble << 28) | folded_nibbles;
    object->ScrambledCounter = ~token;
}

/* storeObfuscatedRandomToken_804733C(r0 = base value, r5 = object) -> r1 (unchanged) */
Next storeObfuscatedRandomToken_804733C(void) {
    u32 base = R0, saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    store_obfuscated_random_token(base, G(ScrambledCounterRecord, R5));
    R0 = base;
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── checkScrambledCounter_8047366 ── */
enum {
    COUNTER_SHIFT = 8,      /* the counter sits above the check byte */
    COUNTER_MASK = 0xFFFFF, /* 20-bit counter */
    NIBBLE_MASK = 0xF,
    NIBBLE_BITS = 4,
    TOP_NIBBLE_SHIFT = 28
};

/* Recompute the check value for a scrambled counter word. The word is stored
 * inverted, so the counter is taken from bits 8..27 of ~word, and a check byte
 * built from its top and bottom nibbles is subtracted from it. */
static u32 scrambled_counter_expected(u32 stored_word) {
    u32 inverted = ~stored_word;
    u32 counter = (inverted >> COUNTER_SHIFT) & COUNTER_MASK;
    u32 top_nibble = inverted >> TOP_NIBBLE_SHIFT;
    u32 low_nibble = inverted & NIBBLE_MASK;
    u32 check = (top_nibble << NIBBLE_BITS) | (low_nibble ^ top_nibble);
    return counter - check;
}

/* Decode the scrambled counter of the record at the given address. */
u32 scrambled_counter_from_object(ScrambledCounterRecord *object) {
    const ScrambledCounterRecord *record = object;
    return scrambled_counter_expected(record->ScrambledCounter);
}

/* Compare the decoded counter against the caller's expected value; the result
 * is reported through the flags only. */
Next checkScrambledCounter_8047366(void) {
    u32 computed = scrambled_counter_from_object(G(ScrambledCounterRecord, R5));
    SET_FLAGS_CMP(computed, R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_processPurchaseIfNotOwned ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_record_with_halfword_at_offset2(u32 key, Rec_byte_8047DA0 *first, s32 count);
/* generated wrapper: findRecordWithHalfwordAtOffset2_804743C calls its typed function find_record_with_halfword_at_offset2 directly (C values, no guest registers) */
static inline bool call_findRecordWithHalfwordAtOffset2_804743C_chatbox_processPurchaseIfNotOwned(
    u32 key, u32 r4, Rec_byte_8047DA0 *first) {
    u32 result = find_record_with_halfword_at_offset2(key, first, (s32)r4);
    return result == 0;
}

u32 battle_entry_missing(u32 wanted, s32 count, MatchEntry *entry);
/* generated wrapper: battleFindEntryByFieldByte_8047456 calls its typed function battle_entry_missing directly (C values, no guest registers) */
static inline bool call_battleFindEntryByFieldByte_8047456_chatbox_processPurchaseIfNotOwned(u32 wanted, u32 r4,
                                                                                             Rec_byte_8047DA0 *entry) {
    u32 result = battle_entry_missing(wanted, (s32)r4, (MatchEntry *)entry);
    return result == 0;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_processPurchaseIfNotOwned(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 is_chip_code_invalid(u32 chip_id, u32 code);
/* generated wrapper: chip_isChipCodeAcceptable_8006F1E calls its typed function is_chip_code_invalid directly (C values, no guest registers) */
static inline bool call_sub_8006F1E(u32 chip_id, u32 code) {
    u32 result = is_chip_code_invalid(chip_id, code);
    return result == 0;
}

/* chatbox_processPurchaseIfNotOwned: 08047384-080473E6 THUMB, bn6f asm03_2.s:2496. */

enum {
    SHOP_ITEM_KIND_CHIP = 2, /* item checked by chip ID and code */
    PURCHASE_WORK_BUFFER_SIZE = 0x80
};

/* Result of the check, with the item ID and code that were checked. */

/* Looks up the highlighted item. If it is not found, clears the work buffer and
 * flags the menu. The item record has its kind in unk_00, the byte offset of its
 * list in unk_08 and the list length in unk_0C. */
ChatboxProcessPurchaseCheck purchase_flag_if_not_owned(u32 item_id, u32 code, CutsceneCameraInfo *menu) {
    ChatboxProcessPurchaseCheck check = {false, item_id, code};
    Rec_purchase_flag_if_not_owned_record *item = menu->ShopItemRecord;

    if (item->unk_00 == SHOP_ITEM_KIND_CHIP) {
        /* Chips are checked by chip_isChipCodeAcceptable_8006F1E alone. */
        check.not_owned = !call_sub_8006F1E(item_id, code);
    } else {
        u32 count = item->unk_0C;
        Rec_byte_8047DA0 *list = (Rec_byte_8047DA0 *)((u8 *)byte_8047DA0 + menu->ShopItemRecord->unk_08);
        if (!call_findRecordWithHalfwordAtOffset2_804743C_chatbox_processPurchaseIfNotOwned(item_id, count, list)) {
            check.not_owned = true;
        } else {
            check.not_owned =
                !call_battleFindEntryByFieldByte_8047456_chatbox_processPurchaseIfNotOwned(code, count, list);
        }
    }

    if (check.not_owned) {
        call_ZeroFillByWord_chatbox_processPurchaseIfNotOwned(A_byte_2019A00, PURCHASE_WORK_BUFFER_SIZE);
        byte_2011C10.unk_12 = 0;
        /* the menu's "not found" flag is the upper halfword of this word */
        ((u16 *)&menu->ScrollStartY)[1] = true;
    }
    return check;
}

/* Entry point. Keeps the item ID and code, and sets nz from the result. */
Next chatbox_processPurchaseIfNotOwned(void) {
    ChatboxProcessPurchaseCheck check = purchase_flag_if_not_owned(R0, R1, G(CutsceneCameraInfo, R5));
    R0 = check.item_id;
    R1 = check.code;
    SET_FLAGS_NZ(check.not_owned);
    RETURN_TO_CALLER();
}

/* ── battle_clearMatchedQueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_record_with_halfword_at_offset2(u32 key, Rec_byte_8047DA0 *first, s32 count);
/* generated wrapper: findRecordWithHalfwordAtOffset2_804743C calls its typed function find_record_with_halfword_at_offset2 directly (C values, no guest registers) */
static inline bool call_findRecordWithHalfwordAtOffset2_804743C(u32 key, u32 r4, Rec_byte_8047DA0 *first) {
    u32 result = find_record_with_halfword_at_offset2(key, first, (s32)r4);
    return result == 0;
}

u32 battle_entry_missing(u32 wanted, s32 count, MatchEntry *entry);
/* generated wrapper: battleFindEntryByFieldByte_8047456 calls its typed function battle_entry_missing directly (C values, no guest registers) */
static inline bool call_battleFindEntryByFieldByte_8047456(u32 wanted, u32 r4, Rec_byte_8047DA0 *entry) {
    u32 result = battle_entry_missing(wanted, (s32)r4, (MatchEntry *)entry);
    return result == 0;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_clearMatchedQueue(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define QUEUE_CLEAR_BYTES   0x80
#define QUEUE_DISABLED_MODE 2

/* Look for any occupied queue entry whose halfword (+2) or byte (+4) matches one of the
 * rule records. On the first match, wipe the whole queue and reset word_2011C22.
 * Returns true if the queue was cleared. */
bool clear_queue_if_matched(CutsceneCameraInfo *owner) {
    const Rec_purchase_flag_if_not_owned_record *rules = owner->ShopItemRecord;

    if (rules->unk_00 == QUEUE_DISABLED_MODE) {
        return false;
    }

    s32 count = rules->unk_0C;
    Rec_byte_2019A00 *entry = byte_2019A00;
    s32 index = 0;

    do {
        if (entry->unk_00 != 0) {
            Rec_byte_8047DA0 *records = (Rec_byte_8047DA0 *)((const u8 *)byte_8047DA0 + rules->unk_08);

            /* both searches clear Z when they find a match */
            bool matched = !call_findRecordWithHalfwordAtOffset2_804743C(entry->unk_02, count, records) ||
                           !call_battleFindEntryByFieldByte_8047456(entry->unk_04_u8, count, records);

            if (matched) {
                call_ZeroFillByWord_battle_clearMatchedQueue(A_byte_2019A00, QUEUE_CLEAR_BYTES);
                word_2011C22 = 0;
                return true;
            }
        }
        entry++;
        index++;
    } while (index < count);

    return false;
}

/* battle_clearMatchedQueue(r5 = owner) -> Z clear if the queue was cleared */
/* register form: the search wrappers load r4 and r7 with their arguments, but callers
 * expect both to be preserved, so they are saved and restored around the call. */
Next battle_clearMatchedQueue(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    u32 cleared = clear_queue_if_matched(G(CutsceneCameraInfo, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    SET_FLAGS_NZ(cleared);
    RETURN_TO_CALLER();
}

/* ── findRecordWithHalfwordAtOffset2_804743C ── */
/* 8-byte record, layout as this function uses it. */
typedef struct {
    u8 unk_00[2];
    u16 key;
    u8 pad_04[4];
} HalfwordKeyRecord;

/* Scans `count` records starting at `first` (always visits at least one, like the
 * original do-while loop) for one whose key halfword equals `key`.
 * Returns 0 if a match was found, 1 if not. */
u32 find_record_with_halfword_at_offset2(u32 key, Rec_byte_8047DA0 *first, s32 count) {
    const HalfwordKeyRecord *record = (const HalfwordKeyRecord *)first;
    s32 index = 0;
    do {
        if (key == record->key) {
            return 0;
        }
        record++;
        index++;
    } while (index < count);
    return 1;
}

/* findRecordWithHalfwordAtOffset2_804743C(key, record count, first record)
 * Sets Z when a match was found; the saved registers are left unchanged. */
Next findRecordWithHalfwordAtOffset2_804743C(void) {
    u32 notFound = find_record_with_halfword_at_offset2(R0, G(Rec_byte_8047DA0, R7), (s32)R4);
    SET_FLAGS_NZ(notFound);
    RETURN_TO_CALLER();
}

/* ── battleFindEntryByFieldByte_8047456 ── */

/* Scan a table of entries for one whose key byte equals `wanted`.
 * The first entry is always checked, even when count <= 0.
 * Returns 1 if no entry matched, 0 if one did.
 * The exported interface takes the table address as a u32, shared with callers in other files. */
u32 battle_entry_missing(u32 wanted, s32 count, MatchEntry *entry) {
    const MatchEntry *current = entry;
    s32 index = 0;
    do {
        if (wanted == current->Key) {
            return 0;
        }
        current++;
        index++;
    } while (index < count);
    return 1;
}

/* battleFindEntryByFieldByte_8047456(r0 = wanted byte, r4 = entry count, r7 = table base)
 * Sets Z when a matching entry is found (the original's tst r6, r6).
 * r3..r7 are restored by the original's pop, so the adapter leaves them alone. */
Next battleFindEntryByFieldByte_8047456(void) {
    u32 not_found = battle_entry_missing(R0, (s32)R4, G(MatchEntry, R7));
    SET_FLAGS_NZ(not_found);
    RETURN_TO_CALLER();
}

/* ── copyData_804747C ── */
void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_zero_fill_gfx(void) {
    zero_fill_bg_tile_id_blocks();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_init_sub_8046664(void) {
    reset_entity_records();
}

CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load game data into VRAM/work RAM: zero-fill GFX scratch buffers,
 * run the per-object init pass, then walk the ROM data table at
 * off_8047494 to decompress and copy all static graphics and data. */
void load_game_data(void) {
    call_zero_fill_gfx();
    call_init_sub_8046664();
    /* The last two arguments are only carry-over values of the list walk; nothing
     * here uses them or the walk's result. */
    process_copy_list(off_8047494);
}

/* copyData_804747C: no computed outputs. */
Next copyData_804747C(void) {
    load_game_data();
    RETURN_TO_CALLER();
}

/* ── chatbox_uploadWindowTileGfx_804754C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords_chatbox_uploadWindowTileGfx_804754C(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_chatbox_uploadWindowTileGfx_804754C(u32 text_base, u32 entry_index,
                                                                                  u32 work_buffer, u32 vram_dest,
                                                                                  u32 width, u32 lines, u32 glyph_tiles,
                                                                                  u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    WINDOW_TILE_BLOCK_OFFSET = 0x800, /* window tiles' place within the BG tile block */
    WINDOW_TILE_BYTES = 0x800,        /* size of the staged window tile graphics */
    WINDOW_TEXT_ENTRY = 0x10,         /* text entry rendered into the window */
    WINDOW_TEXT_VRAM = 0x6002000,     /* VRAM destination of the rendered text */
    WINDOW_TEXT_WIDTH = 1,
    WINDOW_TEXT_LINES = 1,
    WINDOW_TEXT_PALETTE_OFFSET = 0
};

/* chatbox_uploadWindowTileGfx_804754C (0804754C): copies the chatbox window
 * staging buffer into the toolkit's BG tile block, then renders the window text
 * into VRAM. Returns the chatbox pointer unchanged. */
Rec_chatbox_upload_window_tile_gfx_chatbox *chatbox_upload_window_tile_gfx(
    Rec_chatbox_upload_window_tile_gfx_chatbox *chatbox) {
    u32 tile_block = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr + WINDOW_TILE_BLOCK_OFFSET;

    call_CopyByEightWords_chatbox_uploadWindowTileGfx_804754C(A_chatboxWindowTileStaging, tile_block,
                                                              WINDOW_TILE_BYTES);

    /* The chatbox's text source is read after the copy, as in the original */
    call_renderTextGfx_8045F8C_chatbox_uploadWindowTileGfx_804754C(chatbox->unk_24,                  /* text source */
                                                                   WINDOW_TEXT_ENTRY, A_unk_2015E00, /* work buffer */
                                                                   WINDOW_TEXT_VRAM, WINDOW_TEXT_WIDTH,
                                                                   WINDOW_TEXT_LINES, A_textFontGlyphTiles_86A5D60,
                                                                   WINDOW_TEXT_PALETTE_OFFSET);
    return chatbox;
}

/* chatbox_uploadWindowTileGfx_804754C(r5 = chatbox, r10 = toolkit) -> r5; r10 and r11 pass through the wrappers */
Next chatbox_uploadWindowTileGfx_804754C(void) {
    R5 = (u32)(uintptr_t)chatbox_upload_window_tile_gfx(G(Rec_chatbox_upload_window_tile_gfx_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── mail_redrawSelectedEntry_804758C ── */
void draw_highlighted_mail_entry(Rec_draw_highlighted_mail_entry_entry *entry);

/* Redraw the currently highlighted mail entry: its icon tiles, name strip and mail reader text. */
void redraw_selected_entry(Rec_draw_highlighted_mail_entry_entry *entry_index) {
    draw_highlighted_mail_entry(entry_index);
}

/* mail_redrawSelectedEntry_804758C(r5 = mail entry); r4-r7 are kept */
Next mail_redrawSelectedEntry_804758C(void) {
    u32 keep_r4 = R4, keep_r5 = R5, keep_r6 = R6, keep_r7 = R7;
    redraw_selected_entry(G(Rec_draw_highlighted_mail_entry_entry, R5));
    R4 = keep_r4;
    R5 = keep_r5;
    R6 = keep_r6;
    R7 = keep_r7;
    RETURN_TO_CALLER();
}

/* ── drawChipListRowGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C(u32 text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width,
                                              u32 lines, u32 glyph_tiles, u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

#define CHIP_ROW_GFX_SIZE 0x400 /* tile bytes per chip list row */
#define CHIP_NAME_LENGTH  8     /* characters drawn for the chip name */
#define CHIP_NAME_VRAM    0x6008400
#define CHIP_SUFFIX_VRAM  0x6008600 /* directly after the name's 8 characters */
#define CHIP_SUFFIX_ENTRY 0x10      /* script entry drawn after the name */

/* Render the text tiles for one row of the chip list: the chip's name, then the
 * single character that follows it (presumably the chip code).
 * nameIndexX4 is the name's index in the text script, times 4. */
static void draw_chip_list_row(u32 row, u32 nameIndexX4, Rec_draw_chip_list_row_listState *listState) {
    u32 rowOffset = row * CHIP_ROW_GFX_SIZE;

    call_renderTextGfx_8045F8C(A_TextScript873EA50, nameIndexX4 >> 2, A_eDecompBuffer2013A00 + rowOffset,
                               CHIP_NAME_VRAM + rowOffset, CHIP_NAME_LENGTH, 1, A_textFontGlyphTiles_86A5D60, 0);

    u32 suffixScript = listState->unk_24;
    call_renderTextGfx_8045F8C(suffixScript, CHIP_SUFFIX_ENTRY, A_unk_2013C00 + rowOffset, CHIP_SUFFIX_VRAM + rowOffset,
                               1, 1, A_textFontGlyphTiles_86A5D60, 0);
}

/* drawChipListRowGfx(r0 = row, r1 = name index * 4, r5 = list state); keeps r0, r5, r7 */
Next drawChipListRowGfx(void) {
    u32 row = R0;
    u32 listState = R5;
    u32 savedR7 = R7;
    draw_chip_list_row(row, R1, G(Rec_draw_chip_list_row_listState, listState));
    R0 = row;
    R5 = listState;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── background_LoadAreaTiles_8047800 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Background state block, layout as this function uses it. */

enum {
    /* first tile map: 21x12 tiles */
    FIRST_MAP_WIDTH = 21,
    FIRST_MAP_HEIGHT = 12,
    FIRST_MAP_TILE_BLOCK = 2,
    /* second tile map: 18x10 tiles, starting a little right of the first */
    SECOND_MAP_WIDTH = 18,
    SECOND_MAP_HEIGHT = 10,
    SECOND_MAP_COLUMN_INSET = 2
};

/* Copy the two area background tile maps into place, positioned horizontally
 * by the column stored in the state block. Returns what the second copy
 * leaves behind. */
CopyTilesResult load_area_background_tiles(const AreaBackgroundState *state) {
    /* first map at row 0 */
    u32 column = state->RightColumn - FIRST_MAP_WIDTH;
    copy_background_tile_block(column, 0, FIRST_MAP_TILE_BLOCK, eTileIds2018A04, FIRST_MAP_WIDTH, FIRST_MAP_HEIGHT);

    /* second map at row 1, into tile block 0.
     * The column byte is read again after the first copy. */
    column = state->RightColumn - FIRST_MAP_WIDTH + SECOND_MAP_COLUMN_INSET;
    return copy_background_tile_block(column, 1, 0, byte_202F800, SECOND_MAP_WIDTH, SECOND_MAP_HEIGHT);
}

/* background_LoadAreaTiles_8047800(r5 = state block) -> r5 unchanged. */
Next background_LoadAreaTiles_8047800(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    CopyTilesResult copy = load_area_background_tiles(G(AreaBackgroundState, R5));
    R2 = copy.offset;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_runEventStepFromStateTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 init_chapter_state_slots(u32 pass_through);
/* generated wrapper: initChapterSlots_80478B8 calls its typed function init_chapter_state_slots directly (C values, no guest registers) */
static inline void call_sub_80478B8_ow_runEventStepFromStateTable(void) {
    init_chapter_state_slots(0);
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
/* generated wrapper: setFieldsInThreeTableEntries_811980C calls its typed function set_fields_in_three_entries directly (C values, no guest registers) */
static inline void call_setFieldsInThreeTableEntries_811980C(u32 field_a, u32 field_b, u32 first_index, u32 field_c) {
    set_fields_in_three_entries(field_a, field_b, first_index, field_c);
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
/* generated wrapper: sprite_setPositionForIdRange3_8119854 calls its typed function setPositionForIdRange3 directly (C values, no guest registers) */
static inline void call_sprite_setPositionForIdRange3_8119854(u32 x, u32 y, u32 firstId) {
    setPositionForIdRange3(x, y, firstId, 0);
}

/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_ow_runEventStepFromStateTable(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

enum {
    EVENT_STATE_TEXT_ONLY = 1,
    EVENT_STATE_SPAWN_AND_CENTER = 2,
    SCREEN_CENTER_X = 120,
    SCREEN_CENTER_Y = 80,
    SPAWN_AND_CENTER_TEXT_SCRIPT = 0x7F
};

/* ow_runEventStepFromStateTable: 08047834-080478B8 THUMB, bn6f asm03_2.s:3185
 *
 * The object is looked up in a state table (byte_2019A00), indexed by the sum of
 * two of its halfwords. The state byte selects which text script runs and which
 * sprite and table setup happens. The object is returned unchanged.
 */

u32 run_event_step(EventStepObject *object) {
    /* other files pass the object's address as a number */
    EventStepObject *step = object;
    Rec_byte_2019A00 *entry;
    u8 state;

    /* Nothing to do unless the object is active. */
    if (step->active == 0) {
        return (uintptr_t)object;
    }

    /* Find this object's state-table entry. */
    entry = &byte_2019A00[step->entryIndexBase + step->entryIndexOffset];
    state = entry->unk_00;

    if (state == EVENT_STATE_SPAWN_AND_CENTER) {
        call_sub_80478B8_ow_runEventStepFromStateTable();
        call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8046B74);
        call_setFieldsInThreeTableEntries_811980C(entry->unk_02, entry->unk_04_u8, 0, 0);
        call_sprite_setPositionForIdRange3_8119854(SCREEN_CENTER_X, SCREEN_CENTER_Y, 0);
        call_chatbox_runScript_ow_runEventStepFromStateTable(eTextScript202BA04, SPAWN_AND_CENTER_TEXT_SCRIPT);
    } else if (state == EVENT_STATE_TEXT_ONLY) {
        call_chatbox_runScript_ow_runEventStepFromStateTable(eTextScript202BA04, entry->unk_02);
        call_sub_80478B8_ow_runEventStepFromStateTable();
    } else {
        call_chatbox_runScript_ow_runEventStepFromStateTable(eTextScript202DA04, entry->unk_02 >> 2);
        call_sub_80478B8_ow_runEventStepFromStateTable();
        call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8046B84);
    }

    return (uintptr_t)object;
}

/* ow_runEventStepFromStateTable: runs the event step for the object; the object is left unchanged. */
Next ow_runEventStepFromStateTable(void) {
    R5 = run_event_step(G(EventStepObject, R5));
    RETURN_TO_CALLER();
}

/* ── initChapterSlots_80478B8 ── */
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);

/* Number of chapter/area state slots, indexed 0..3. */
enum { CHAPTER_SLOT_COUNT = 4 };

/* Clear every chapter slot's state entry and make its sprite unscalable, in slot order.
 * Each call takes the pass-through value left by the one before it; the last one is
 * returned to the caller. */
u32 init_chapter_state_slots(u32 pass_through) {
    for (u32 slot = 0; slot < CHAPTER_SLOT_COUNT; slot++) {
        pass_through = clear_sprite_slot_scale(slot, pass_through).flag_word;
    }

    return pass_through;
}

/* initChapterSlots_80478B8: initializes the four chapter slots during chapter setup.
 * The caller's preserved values are held across the work and put back. */
Next initChapterSlots_80478B8(void) {
    u32 held4 = R4, held5 = R5, held6 = R6, held7 = R7;
    R2 = init_chapter_state_slots(R2);
    R4 = held4;
    R5 = held5;
    R6 = held6;
    R7 = held7;
    RETURN_TO_CALLER();
}

/* ── mail_drawSelectedEntry_80478D4 ── */
/* Tile layout and text settings used to redraw the highlighted mail entry. */
enum {
    MAIL_TILE_COLUMN_BASE = 0x1E, /* a strip's column is this minus (cursor - bias) */
    ICON_CURSOR_BIAS = 0xC,
    NAME_CURSOR_BIAS = 0xD,
    ICON_ROW = 0,
    NAME_ROW = 2, /* just below the icon */
    ICON_TILE_BLOCK = 2,
    NAME_TILE_BLOCK_mail_drawSelectedEntry_80478D4 = 0,
    ICON_WIDTH_TILES = 9,
    ICON_HEIGHT_TILES = 5,
    NAME_WIDTH_TILES_mail_drawSelectedEntry_80478D4 = 7,
    NAME_HEIGHT_TILES_mail_drawSelectedEntry_80478D4 = 2,
    READER_TEXT_INDEX_ALTERNATE = 0xD,
    READER_TEXT_INDEX_NORMAL = 0xE,
    READER_TEXT_WIDTH = 7,
    READER_TEXT_LINES = 1,
    READER_TEXT_PALETTE_OFFSET = 0,
    READER_TEXT_VRAM = 0x600A400 /* reader text tiles */
};

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_background_tiles_sub_80478D4(u32 j, u32 i, u32 which_tile_block_32x32, u16 *tile_ids,
                                                          u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, which_tile_block_32x32, tile_ids, j_size, i_size);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_render_text_gfx(u16 *text_ptr, u32 style, u32 source_gfx, u32 dest_vram, u32 param4, u32 param5,
                                        u32 lookup_table, u32 param7) {
    render_text_entry(text_ptr, style, source_gfx, dest_vram, param4, param5, lookup_table, param7);
}

/* Redraw the currently highlighted entry of the mail list: its icon tiles,
 * the name strip next to it, and the text the reader shows for it. */
void draw_highlighted_mail_entry(Rec_draw_highlighted_mail_entry_entry *entry) {
    /* An entry info value of 1 selects the alternate icon tiles and reader text. */
    u16 *icon_tile_ids = (*entry->unk_1C == 1) ? unk_2019404 : unk_2019204;

    /* Icon tiles, one column further left for each step of the cursor. */
    call_copy_background_tiles_sub_80478D4(MAIL_TILE_COLUMN_BASE - (entry->unk_08 - ICON_CURSOR_BIAS), ICON_ROW,
                                           ICON_TILE_BLOCK, icon_tile_ids, ICON_WIDTH_TILES, ICON_HEIGHT_TILES);

    /* Name strip, just below the icon. */
    call_copy_background_tiles_sub_80478D4(MAIL_TILE_COLUMN_BASE - (entry->unk_08 - NAME_CURSOR_BIAS), NAME_ROW,
                                           NAME_TILE_BLOCK_mail_drawSelectedEntry_80478D4, byte_8046B58,
                                           NAME_WIDTH_TILES_mail_drawSelectedEntry_80478D4,
                                           NAME_HEIGHT_TILES_mail_drawSelectedEntry_80478D4);

    u32 text_index = (*entry->unk_1C == 1) ? READER_TEXT_INDEX_ALTERNATE : READER_TEXT_INDEX_NORMAL;

    /* Remember which entry is selected, then render its text into VRAM. */
    eToolkit.Unk200a220_Ptr->Unk_08 = entry->unk_28;
    call_render_text_gfx(entry->unk_24, text_index, A_unk_2015A00, READER_TEXT_VRAM, READER_TEXT_WIDTH,
                         READER_TEXT_LINES, A_textFontGlyphTiles_86A5D60, READER_TEXT_PALETTE_OFFSET);
}

/* mail_drawSelectedEntry_80478D4: r5 = mail list entry, r10 = toolkit.
 * The routine itself preserves r4-r9 (the original push/pop), and the callees
 * leave r10-r12 alone, so only the callee-clobbered r4-r7 need restoring. */
Next mail_drawSelectedEntry_80478D4(void) {
    u32 keep_r4 = R4, keep_r5 = R5, keep_r6 = R6, keep_r7 = R7;
    draw_highlighted_mail_entry(G(Rec_draw_highlighted_mail_entry_entry, R5));
    R4 = keep_r4;
    R5 = keep_r5;
    R6 = keep_r6;
    R7 = keep_r7;
    RETURN_TO_CALLER();
}

/* ── battleMenu_navigate_8047950 ── */
/* battleMenu_navigate_8047950 (0x08047950): per-frame input for the battle chip menu.
 * Moves the cursor and the scroll window, opens the dialog or chip info, and requests
 * a redraw when the selection changed. Field names other than the joypad ones are
 * provisional, inferred from how the code uses them. */

void menu_showDialogOnUnselect(Rec_menu_showDialogOnUnselect_menu *menu, u32 sound_param);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 init_chapter_state_slots(u32 pass_through);
void show_chip_info_battleMenu_showChipInfo(Rec_run_chip_script_silently_menu *menu);

/* Members of the chip menu in the gaps of its record, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 InfoOpen; /* info panel toggle */
    u8 pad_06[7];
    u8 Redraw; /* set to request a redraw */
    u8 pad_0E[0x16];
    u16 *ScriptArchive; /* text archive for the panel */
} BattleMenuPanel;

#define MENU_KEY_A    0x001
#define MENU_KEY_B    0x002
#define MENU_KEY_UP   0x040
#define MENU_KEY_DOWN 0x080
#define MENU_KEY_R    0x100
#define MENU_KEY_L    0x200

enum {
    VISIBLE_ROWS_battleMenu_navigate_8047950 = 5, /* entries in the scroll window, also the page step */
    LIST_MODE_PAGED = 2,                          /* L and R page through the list */
    PANEL_TOGGLE_MASK = 0xFF,
    REDRAW_REQUEST = 0xFF,
    PANEL_SCRIPT = 1 /* script of the menu's archive run when the info panel closes */
};

/* Flip the info panel. Closing it (flag goes to 0) runs the panel script.
 * Returns the sound parameter for a following sound effect. */
static u32 toggle_panel(Rec_battle_menu_navigate_menu *menu, u32 sound_param) {
    BattleMenuPanel *panel = (BattleMenuPanel *)menu;
    u8 open;

    play_sound_effect(SOUND_UNK_66, sound_param);
    open = panel->InfoOpen ^ PANEL_TOGGLE_MASK;
    panel->InfoOpen = open;
    if (open == 0) {
        chatbox_runScript_impl(panel->ScriptArchive, PANEL_SCRIPT);
        sound_param = init_chapter_state_slots(sound_param);
    }
    panel->Redraw = REDRAW_REQUEST;
    return sound_param;
}

/* Up/Down and L/R movement of the cursor and the scroll window.
 * Returns the sound parameter that the cursor sound call receives after this movement. */
static u32 move_selection(Rec_battle_menu_navigate_menu *menu, u32 mode, u16 held, u32 sound_param) {
    s32 count = menu->unk_12;
    s32 cursor;
    s32 scroll;
    s32 limit;
    s32 max_scroll;

    if (held & MENU_KEY_UP) {
        /* Move the cursor up; at the top, scroll the window up instead. */
        cursor = menu->unk_14;
        if (cursor != 0) {
            menu->unk_14 = cursor - 1;
        } else {
            scroll = menu->unk_18;
            if (scroll != 0) {
                menu->unk_18 = scroll - 1;
            }
        }
        return sound_param;
    }

    if (count > VISIBLE_ROWS_battleMenu_navigate_8047950 && mode == LIST_MODE_PAGED && (held & MENU_KEY_L)) {
        /* Page up by one window. */
        scroll = menu->unk_18;
        if (scroll >= VISIBLE_ROWS_battleMenu_navigate_8047950) {
            menu->unk_18 = scroll - VISIBLE_ROWS_battleMenu_navigate_8047950;
        } else {
            menu->unk_18 = 0;
        }
        return sound_param;
    }

    if (held & MENU_KEY_DOWN) {
        /* Move the cursor down, up to the visible window size; then scroll. */
        cursor = menu->unk_14 + 1;
        menu->unk_14 = cursor;
        limit = (count <= VISIBLE_ROWS_battleMenu_navigate_8047950) ? count : VISIBLE_ROWS_battleMenu_navigate_8047950;
        if (cursor < limit) {
            return VISIBLE_ROWS_battleMenu_navigate_8047950;
        }

        menu->unk_14 = limit - 1;
        scroll = menu->unk_18 + 1;
        menu->unk_18 = scroll;
        max_scroll = count - limit;
        if (scroll > max_scroll) {
            menu->unk_18 = max_scroll;
            return max_scroll;
        }
        return max_scroll + 1;
    }

    if (count > VISIBLE_ROWS_battleMenu_navigate_8047950 && mode == LIST_MODE_PAGED && (held & MENU_KEY_R)) {
        /* Page down by one window. */
        scroll = menu->unk_18 + VISIBLE_ROWS_battleMenu_navigate_8047950;
        menu->unk_18 = scroll;
        max_scroll = count - VISIBLE_ROWS_battleMenu_navigate_8047950;
        if (scroll >= max_scroll) {
            menu->unk_18 = max_scroll;
        }
        return max_scroll;
    }

    return sound_param;
}

u32 battle_menu_navigate(Rec_battle_menu_navigate_menu *menu, u32 sound_param, u32 navigate_value) {
    BattleMenuPanel *panel = (BattleMenuPanel *)menu;
    u32 mode;
    Joypad *joypad;
    u16 pressed;
    s32 count;

    (void)navigate_value;

    /* Remember the cursor and scroll so the end can tell whether they moved. */
    menu->unk_1A = menu->unk_18;
    menu->unk_16 = menu->unk_14;

    mode = *menu->unk_1C;
    joypad = eToolkit.JoypadPtr;
    pressed = joypad->Pressed;
    count = menu->unk_12;

    if (pressed & MENU_KEY_B) {
        /* B: show the dialog, or close the panel if it is open. */
        if (panel->InfoOpen == 0) {
            menu_showDialogOnUnselect((Rec_menu_showDialogOnUnselect_menu *)menu, sound_param);
        } else {
            sound_param = toggle_panel(menu, sound_param);
        }
    } else if (count == 0) {
        /* Empty list: nothing to do. */
    } else if (mode != LIST_MODE_PAGED && (pressed & MENU_KEY_R)) {
        sound_param = toggle_panel(menu, sound_param);
    } else if (pressed & MENU_KEY_A) {
        /* A: show chip info, or toggle the panel if it is open. */
        if (panel->InfoOpen != 0) {
            sound_param = toggle_panel(menu, sound_param);
        } else {
            show_chip_info_battleMenu_showChipInfo((Rec_run_chip_script_silently_menu *)menu);
        }
    } else {
        sound_param = move_selection(menu, mode, joypad->LowSensitivityHeld, sound_param);
    }

    /* If the selection moved, play the cursor sound and request a redraw. */
    if (menu->unk_14 != menu->unk_16 || menu->unk_18 != menu->unk_1A) {
        play_sound_effect(SOUND_UNK_66, sound_param);
        panel->Redraw = REDRAW_REQUEST;
    }
    return (uintptr_t)menu;
}

Next battleMenu_navigate_8047950(void) {
    /* Thin adapter: r5 is the menu pointer, r2 and r3 are inputs, r10 is the toolkit. */
    u32 held4 = R4, held6 = R6, held7 = R7;
    R5 = battle_menu_navigate(G(Rec_battle_menu_navigate_menu, R5), R2, R3);
    R4 = held4;
    R6 = held6;
    R7 = held7;
    RETURN_TO_CALLER();
}

/* ── menu_showDialogOnUnselect_8047A80 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Menu state struct, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 pad_01[0x23];
    u16 *DialogArchive; /* text script archive holding the menu's dialogs */
} DialogMenu;

enum { MENU_STATE_SHOW_DIALOG = 0x14, UNSELECT_DIALOG_SCRIPT = 2 };

/* Switch the menu to its dialog state and run the unselect dialog in the chatbox.
 * The unselect sound follows. */
void menu_showDialogOnUnselect(Rec_menu_showDialogOnUnselect_menu *menu, u32 sound_param) {
    DialogMenu *dialog = (DialogMenu *)menu;

    dialog->State = MENU_STATE_SHOW_DIALOG;
    chatbox_runScript_impl(dialog->DialogArchive, UNSELECT_DIALOG_SCRIPT);
    play_sound_effect(SOUND_UNSELECT_68, sound_param);
}

/* menu_showDialogOnUnselect_8047A80(r5 = menu, r2 = sound argument) */
Next menu_showDialogOnUnselect_8047A80(void) {
    menu_showDialogOnUnselect(G(Rec_menu_showDialogOnUnselect_menu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleMenu_showChipInfo ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scale_value_unless_state1(u32 value, Rec_run_chip_script_silently_menu *object);
/* generated wrapper: menu_scaleValueUnlessModeOne_8047CDC calls its typed function scale_value_unless_state1 directly (C values, no guest registers) */
static inline u32 call_sub_8047CDC(u32 value, Rec_run_chip_script_silently_menu *object) {
    return scale_value_unless_state1(value, object);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

void chatbox_set_text_params(u32 text_param1, u32 text_param2, u32 param_c, u32 text_param4);
u32 stub_return_zero(void);
u32 find_id_in_list(u32 id);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    /* chip list entries of this type number their ids from a higher base */
    ENTRY_TYPE_OFFSET_ID = 3,
    OFFSET_ID_BASE = 0x90,

    /* menu mode in which the per-chip event flags choose the description */
    MENU_MODE_FLAGGED_INFO = 2,

    /* menu states */
    MENU_STATE_SHOW_INFO = 0x18,
    MENU_STATE_SHOW_INFO_NO_CODE = 0x1C,
    MENU_STATE_SHOW_UNFLAGGED_INFO = 0x24,

    /* states stored for after the unflagged chip's text */
    RETURN_STATE_WITH_CODE = 0x18,
    RETURN_STATE_NO_CODE = 0x1C,
    FOLLOWUP_STATE_WITH_CODE = 0x1B,
    FOLLOWUP_STATE_NO_CODE = 0x1C,
    FOLLOWUP_STATE_NO_CODE_LISTED = 0x1D,

    /* text scripts for the other menu modes, by entry type */
    ENTRY_TYPE_1 = 1,
    ENTRY_TYPE_2 = 2,
    SCRIPT_ENTRY_TYPE_1 = 4,
    SCRIPT_ENTRY_TYPE_2 = 5,
    SCRIPT_ENTRY_OTHER_TYPE = 0xB,

    /* text scripts for the flag-dependent mode */
    SCRIPT_FLAGGED_CHIP = 5,
    SCRIPT_FLAGGED_CHIP_NO_CODE = 0x1C,
    SCRIPT_UNFLAGGED_CHIP = 0x18,
    SCRIPT_UNFLAGGED_CHIP_NO_CODE = 0x19,
    SCRIPT_UNFLAGGED_CHIP_LISTED = 0x1A
};

/* Event flag bases, indexed by chip id */
#define CHIP_FLAGS_A 0x1E20
#define CHIP_FLAGS_B 0x2420

static void run_chip_script_silently(Rec_run_chip_script_silently_menu *menu, u32 script) {
    chatbox_runScript_impl(menu->unk_24, script);
}

/* Play the selection sound, then open the description script. */
static void run_chip_script_with_sound(Rec_run_chip_script_silently_menu *menu, u32 script, u32 sound_param) {
    play_sound_effect(SOUND_SELECT_67, sound_param);
    run_chip_script_silently(menu, script);
}

/* Show the info text for the chip under the cursor in the battle menu. */
void show_chip_info_battleMenu_showChipInfo(Rec_run_chip_script_silently_menu *menu) {
    u32 index = menu->unk_14 + menu->unk_18;
    Rec_byte_2019A00 *entry = &byte_2019A00[index];
    menu->unk_20 = (uintptr_t)entry;

    u32 chip_id = entry->unk_02;
    if (entry->unk_00 == ENTRY_TYPE_OFFSET_ID) {
        chip_id += OFFSET_ID_BASE;
    }

    u32 text_value = call_sub_8047CDC(entry->unk_06, menu);
    chatbox_set_text_params(chip_id, entry->unk_04_u8, text_value, text_value);

    u32 mode = *menu->unk_1C;
    if (mode != MENU_MODE_FLAGGED_INFO) {
        /* the stub always returns zero, so the refusal sound is never played */
        if (stub_return_zero() != 0) {
            play_sound_effect(SOUND_CANT_JACK_IN, mode);
            return;
        }

        /* the script depends on the entry type */
        u32 type = entry->unk_00;
        u32 script = (type == ENTRY_TYPE_2)   ? SCRIPT_ENTRY_TYPE_2
                     : (type == ENTRY_TYPE_1) ? SCRIPT_ENTRY_TYPE_1
                                              : SCRIPT_ENTRY_OTHER_TYPE;

        menu->unk_00 = MENU_STATE_SHOW_INFO;
        menu->unk_07 = 0;
        run_chip_script_with_sound(menu, script, type);
        return;
    }

    u32 code = entry->unk_01; /* zero selects the alternate description scripts */
    menu->unk_00 = MENU_STATE_SHOW_INFO;
    menu->unk_07 = 0;

    /* check both sets of per-chip event flags */
    u32 flag = CHIP_FLAGS_A + chip_id;
    bool flag_set = !call_TestEventFlag(flag);
    if (!flag_set) {
        flag = CHIP_FLAGS_B + chip_id;
        flag_set = !call_TestEventFlag(flag);
    }

    if (flag_set) {
        if (code != 0) {
            run_chip_script_with_sound(menu, SCRIPT_FLAGGED_CHIP, flag);
        } else {
            menu->unk_00 = MENU_STATE_SHOW_INFO_NO_CODE;
            run_chip_script_silently(menu, SCRIPT_FLAGGED_CHIP_NO_CODE);
        }
        return;
    }

    /* neither flag is set: pick a script, noting whether the chip is in the ID list */
    u32 script = SCRIPT_UNFLAGGED_CHIP;
    menu->unk_06 = FOLLOWUP_STATE_WITH_CODE;
    if (find_id_in_list(chip_id) != 0) {
        script = SCRIPT_UNFLAGGED_CHIP_LISTED;
        menu->unk_06 = FOLLOWUP_STATE_WITH_CODE;
    }

    menu->unk_00 = MENU_STATE_SHOW_UNFLAGGED_INFO;
    menu->unk_01 = RETURN_STATE_WITH_CODE;

    if (code != 0) {
        run_chip_script_with_sound(menu, script, flag);
        return;
    }

    script = SCRIPT_UNFLAGGED_CHIP_NO_CODE;
    menu->unk_06 = FOLLOWUP_STATE_NO_CODE;
    menu->unk_01 = RETURN_STATE_NO_CODE;
    if (find_id_in_list(chip_id) != 0) {
        script = SCRIPT_UNFLAGGED_CHIP_LISTED;
        menu->unk_06 = FOLLOWUP_STATE_NO_CODE_LISTED;
    }
    run_chip_script_silently(menu, script);
}

/* battleMenu_showChipInfo(r5 = menu state) */
Next battleMenu_showChipInfo(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_chip_info_battleMenu_showChipInfo(G(Rec_run_chip_script_silently_menu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── shop_buildFilteredList_8047B88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8047B88(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8047B88(void) {
    return read_cur_pet_navi().navi;
}

enum {
    SHOP_LIST_SLOTS = 16,
    SHOP_MODE_PET_NAVI = 2,      /* shop mode that lists from the PET-navi item list */
    NAVI_HIDDEN_ITEM_TYPE = 1,   /* type and number of the item not offered */
    NAVI_HIDDEN_ITEM_NUM = 0x70, /* while a PET navi is selected */
    STOCK_UNLIMITED_shop_buildFilteredList_8047B88 = 0xFF
};

#define SHOP_LIST_SIZE (SHOP_LIST_SLOTS * sizeof(ShopListEntry))

/* Data of the active shop mode, layout as this function uses it. */
typedef struct {
    u32 Mode;
    u8 pad_04[4];
    u32 ItemsOffset; /* from the start of the shop data */
    s32 ItemCount;
} ShopModeData;

/* Shop menu state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    ShopModeData *ModeData;
} ShopBuildMenuState;

u32 stub_returns_zero(void);
/* generated wrapper: shop_alwaysZeroStub_8047CB0 calls its typed function stub_returns_zero directly (C values, no guest registers) */
static inline bool call_shop_item_filter(u8 item_type, u16 item_num) {
    u32 result = stub_returns_zero();
    return (result == 0);
}

u32 stub_check_always_false(void);
/* generated wrapper: shop_alwaysFalseCheck_8047CA8 calls its typed function stub_check_always_false directly (C values, no guest registers) */
static inline bool call_pet_navi_filter(u16 item_num) {
    u32 result = stub_check_always_false();
    return (result == 0);
}

/* Result of building a shop item list. */
struct ShopBuildResult {
    u32 count; /* number of valid entries in the display list */
};

/* Regular shop path: scan inventory, deduplicate, filter, copy survivors. */
static struct ShopBuildResult build_regular_shop_list(const ShopModeData *mode_data, ShopListEntry *list) {
    s32 item_count = mode_data->ItemCount;
    ShopListEntry *src = (ShopListEntry *)(eToolkit.ShopDataPtr + mode_data->ItemsOffset);
    ShopListEntry *dest = list;
    u32 last_type = 0, last_num = 0, last_category = 0;

    s32 i = 0;
    do {
        u8 type = src->Type;
        u8 stock = src->Stock;
        u16 num = src->Num;
        u8 category = src->Category;

        bool copy = true;

        if (type == 0 || stock == 0) {
            copy = false;
        } else if (type == last_type && num == last_num && category == last_category) {
            copy = false;
        } else if (!call_shop_item_filter(type, num)) {
            copy = false;
        } else {
            u32 pet = call_GetCurPETNavi_sub_8047B88();
            if (pet != 0 && type == NAVI_HIDDEN_ITEM_TYPE && num == NAVI_HIDDEN_ITEM_NUM) {
                copy = false;
            }
        }

        if (copy) {
            dest->Type = src->Type;
            dest->Stock = src->Stock;
            dest->Num = src->Num;
            dest->Category = src->Category;
            dest->Flag = src->Flag;
            dest->Extra = src->Extra;

            last_type = dest->Type;
            last_num = dest->Num;
            last_category = dest->Category;
            dest++;
        }

        src++;
        i++;
    } while (i < item_count);

    /* Count output slots whose stock byte is non-zero */
    u32 count = 0;
    s32 j = 0;
    do {
        if (list[j].Stock != 0) {
            count++;
        }
        j++;
    } while (j < item_count);

    return (struct ShopBuildResult){count};
}

/* PET-navi path: scan the PET-navi item list, filter, copy survivors,
 * decrement stock for the requested target item. */
static struct ShopBuildResult build_pet_navi_list(const ShopModeData *mode_data, u32 target, ShopListEntry *src,
                                                  ShopListEntry *list) {
    s32 item_count = mode_data->ItemCount;
    ShopListEntry *dest = list;

    s32 i = 0;
    do {
        if (call_pet_navi_filter(src->Num)) {
            dest->Type = src->Type;
            u16 num = src->Num;
            dest->Num = num;
            dest->Category = src->Category;
            dest->Flag = src->Flag;
            dest->Extra = src->Extra;

            u8 stock = src->Stock;
            dest->Stock = stock;

            if (num == target && stock != STOCK_UNLIMITED_shop_buildFilteredList_8047B88) {
                stock--;
                src->Stock = stock;
                dest->Stock = stock;
            }
            dest++;
        }

        src++;
        i++;
    } while (i < item_count);

    /* Count output slots whose item number is non-zero */
    u32 count = 0;
    s32 j = 0;
    do {
        if (list[j].Num != 0) {
            count++;
        }
        j++;
    } while (j < item_count);

    return (struct ShopBuildResult){count};
}

/* Master entry: build a filtered shop item list into the display buffer. */
u32 build_shop_list(u32 target, ShopMenuState_shop_buildFilteredList_8047B88 *state_ptr) {
    call_ZeroFillByWord_sub_8047B88(A_byte_2019A00, SHOP_LIST_SIZE);

    const ShopModeData *mode_data = ((ShopBuildMenuState *)state_ptr)->ModeData;
    /* The item buffers have no typed global in the headers. */
    ShopListEntry *list = shop_list_entries;

    if (mode_data->Mode == SHOP_MODE_PET_NAVI) {
        return build_pet_navi_list(mode_data, target, byte_201AE00, list).count;
    }

    return build_regular_shop_list(mode_data, list).count;
}

/* shop_buildFilteredList_8047B88(r0 = target item num, r5 = state ptr, r10 = toolkit ptr) → r0 = entry count */
Next shop_buildFilteredList_8047B88(void) {
    R0 = build_shop_list(R0, G(ShopMenuState_shop_buildFilteredList_8047B88, R5));
    RETURN_TO_CALLER();
}

/* ── stub_doNothingReturnZero_8047CA0 ── */
/* stub_doNothingReturnZero_8047CA0: 08047CA0-08047CA8 THUMB, bn6f asm03_2.s:3813
 * Empty stub: the original saves r2-r7, sets r0 = 0, tests it, restores the
 * saved registers and returns. Net effect: r0 = 0 and Z set (N clear).
 * Returns 0 (the original leaves r2-r7 and lr as they were). */
u32 stub_return_zero(void) {
    return 0;
}

/* stub_doNothingReturnZero_8047CA0(lr = return address) -> r0 = 0, flags from TST r0, r0 */
Next stub_doNothingReturnZero_8047CA0(void) {
    R0 = stub_return_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── shop_alwaysFalseCheck_8047CA8 ── */
/* A stubbed-out check: it always reports "no" (zero, so callers see the Z flag set). */
u32 stub_check_always_false(void) {
    return 0;
}

/* shop_alwaysFalseCheck_8047CA8() -> Z set, N clear; every register callers use is left unchanged */
Next shop_alwaysFalseCheck_8047CA8(void) {
    R0 = stub_check_always_false();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── shop_alwaysZeroStub_8047CB0 ── */
/* Stub that always yields 0. The original sets r0 = 0 and returns straight to the caller. */
u32 stub_returns_zero(void) {
    return 0;
}

/* shop_alwaysZeroStub_8047CB0(lr = return address) -> r0 = 0, N/Z set from r0 */
Next shop_alwaysZeroStub_8047CB0(void) {
    R0 = stub_returns_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── menu_clampListScrollAfterCountChange_8047CB6 ── */

enum { LIST_VISIBLE_ROWS_menu_clampListScrollAfterCountChange_8047CB6 = 5 };

void clamp_list_scroll_after_count_change(MenuListState *list) {
    MenuListState *state = list;
    s32 count = state->ItemCount;

    if (count >= LIST_VISIBLE_ROWS_menu_clampListScrollAfterCountChange_8047CB6) {
        /* Long list: pull the page offset back if it runs past the new end. */
        s32 pageOffset = state->PageOffset;
        if (count < pageOffset + LIST_VISIBLE_ROWS_menu_clampListScrollAfterCountChange_8047CB6) {
            state->PageOffset = count - LIST_VISIBLE_ROWS_menu_clampListScrollAfterCountChange_8047CB6;
        }
        return;
    }

    /* Short list: keep the scroll offset within the remaining items. */
    if (count == 0) {
        return;
    }
    s32 lastIndex = count - 1;
    s32 scroll = state->ShortListScroll;
    if (lastIndex <= scroll) {
        state->ShortListScroll = lastIndex;
    }
}

/* menu_clampListScrollAfterCountChange_8047CB6(r5 = list state) */
Next menu_clampListScrollAfterCountChange_8047CB6(void) {
    clamp_list_scroll_after_count_change(G(MenuListState, R5));
    RETURN_TO_CALLER();
}

/* ── menu_scaleValueUnlessModeOne_8047CDC ── */
enum {
    MODE_UNSCALED = 1,            /* mode word that leaves the value as it is */
    SCALED_VALUE_MULTIPLIER = 100 /* applied to the value in every other mode */
};

/* Scale value up unless the mode word the object points to is MODE_UNSCALED,
 * in which case value is returned unchanged. */
u32 scale_value_unless_state1(u32 value, Rec_run_chip_script_silently_menu *object) {
    u32 *mode_ptr = object->unk_1C;
    u32 mode = *mode_ptr;
    if (mode == MODE_UNSCALED) {
        return value;
    }
    return value * SCALED_VALUE_MULTIPLIER;
}

/* Scale the menu value according to the object's mode word; only the value changes. */
Next menu_scaleValueUnlessModeOne_8047CDC(void) {
    R1 = scale_value_unless_state1(R1, G(Rec_run_chip_script_silently_menu, R5));
    RETURN_TO_CALLER();
}

/* ── copy_table_80469F0_to_202F800_8047CEC ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum { COPY_TABLE_SIZE_BYTES = 0x168 };

/* Copy the 0x168-byte table at 0x080469F0 into the work buffer at 0x0202F800. */
void copy_table_to_work_buffer(void) {
    copy_words_CopyWords(A_byte_80469F0, A_byte_202F800, COPY_TABLE_SIZE_BYTES);
}

Next copy_table_80469F0_to_202F800_8047CEC(void) {
    u32 saved_r3 = R3;
    copy_table_to_work_buffer();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── dimUnownedChipStrip_8047CFA ── */
sub_803D138_out do_key_item_sequence(u32 alliance, u32 search_arg);
u8 get_chip_count_of_code(u32 chip_id, u32 code, u32 quantity_offset);

enum {
    STRIP_ROW_TILES = 36,      /* tilemap entries per chip strip row */
    STRIP_BOTTOM_LINE = 18,    /* entries from the strip's top line to its bottom line */
    STRIP_WIDTH = 10,          /* tiles per line */
    KEY_ITEM_CHIP_BASE = 0x90, /* added to a chip to get its key item */
    TILE_NUMBER_MASK = 0xFFF,
    EVEN_ROW_PALETTE = 0x3000,
    ODD_ROW_PALETTE = 0x4000
};

/* Replace the palette bits of one line of the strip's tiles, keeping the tile numbers. */
static void recolor_strip_line(u16 *line, u32 palette_bits, u32 palette_shift) {
    for (u32 i = 0; i < STRIP_WIDTH; i++) {
        line[i] = ((line[i] & TILE_NUMBER_MASK) | palette_bits) + palette_shift;
    }
}

/* Dim the chip strip in the given row if the player does not own the chip.
 * With the secret collection set, ownership is a key item check; otherwise it is
 * the number of copies of the chip with this code. */
static void dim_unowned_chip_strip(u32 row, u32 chip, u32 code, u32 palette, bool secret_collection) {
    u32 owned;
    if (secret_collection) {
        owned = do_key_item_sequence(chip + KEY_ITEM_CHIP_BASE, code).owned_flag;
    } else {
        owned = get_chip_count_of_code(chip, code, code);
    }
    if (owned != 0) {
        return;
    }

    u32 palette_bits = (row & 1) ? ODD_ROW_PALETTE : EVEN_ROW_PALETTE; /* rows alternate palettes */
    u32 palette_shift = palette << 13;
    u16 *strip = &byte_202F800[row * STRIP_ROW_TILES];

    recolor_strip_line(strip, palette_bits, palette_shift);
    recolor_strip_line(strip + STRIP_BOTTOM_LINE, palette_bits, palette_shift);
}

/* dimUnownedChipStrip_8047CFA(r0 = row, r1 = chip, r2 = code, r4 = palette, r6 = secret collection flag).
 * The original pushes and pops r0-r7, so the registers its callees may touch are put back.
 * The key item check is entered with r4 = code, as its trampoline sets it up. */
Next dimUnownedChipStrip_8047CFA(void) {
    const u32 row = R0, chip = R1, code = R2, kept_r3 = R3, palette = R4, kept_r5 = R5, secret = R6;
    R4 = code;
    dim_unowned_chip_strip(row, chip, code, palette, secret != 0);
    R0 = row, R1 = chip, R2 = code;
    R3 = kept_r3, R4 = palette, R5 = kept_r5, R6 = secret;
    RETURN_TO_CALLER();
}

/* ── battle_getCursorCellAddress_8047D84 ── */
/* Address of the battle grid cell under the cursor. Each cell record is 8 bytes,
 * and the record index is cursor column + cursor row. The cursor column and row
 * live as u16s at word_2011C24 / word_2011C28 in the battle state block at byte_2011C10.
 *
 * Note: the original pushes/pops r4-r7, so r4-r6 and r7 are left exactly as
 * they came in; only r0 carries the result (r1 and the flags are scratch). */
Rec_byte_2019A00 *battle_cell_address(void) {
    u32 cursor_column = word_2011C24;
    u32 cursor_row = word_2011C28;
    u32 cell_index = cursor_column + cursor_row;
    /* guest address of byte_2019A00[cell_index]: the record array starts at A_byte_2019A00 */
    return &byte_2019A00[cell_index];
}

/* battle_getCursorCellAddress_8047D84() -> r0 (r4-r7 preserved; r1, nz/c/v scratch) */
Next battle_getCursorCellAddress_8047D84(void) {
    R0 = (u32)(uintptr_t)battle_cell_address();
    RETURN_TO_CALLER();
}

/* ── shop_checkUniqueItemLocked_8048C24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8048C24(void) {
    return read_cur_pet_navi().navi;
}

/* Walk a shop's item entries and report whether the shop holds an active entry that
 * locks it: any active entry while the current PET navi is 0, or, with another navi,
 * any active entry other than a unique item with the sentinel price.
 * The result holds the locked answer (0/1), the address of the entry where the walk
 * stopped (past the last one if none locks) and the last active byte read. */

enum { SHOP_KIND_UNIQUE = 1, SHOP_PRICE_SENTINEL = 0x70 };

/* One item entry of a shop, layout as this function uses it. */
typedef struct {
    u8 Kind;
    u8 Active;
    u16 Price;
    u8 pad_04[4];
} ShopItemEntry;

ShopCheckResult check_shop_entry(u32 shop_index) {
    /* Per-shop descriptor: number of entries and where they start in the shop data. */
    Rec_dword_8046B98 *descriptor = &dword_8046B98[shop_index];
    s32 entry_count = descriptor->unk_0C;
    u32 data_offset = descriptor->unk_08;

    ShopItemEntry *entry = (ShopItemEntry *)(eToolkit.ShopDataPtr + data_offset);
    s32 checked = 0;
    u8 active;

    /* The first entry is examined even if the count is not positive. */
    do {
        active = entry->Active;

        if (active != 0) {
            u32 navi = call_GetCurPETNavi_sub_8048C24();

            if (navi == 0 || entry->Kind != SHOP_KIND_UNIQUE || entry->Price != SHOP_PRICE_SENTINEL) {
                ShopCheckResult locked = {1, (uintptr_t)entry, active};
                return locked;
            }
        }

        entry++;
        checked++;
    } while (checked < entry_count);

    ShopCheckResult unlocked = {0, (uintptr_t)entry, active};
    return unlocked;
}

Next shop_checkUniqueItemLocked_8048C24(void) {
    ShopCheckResult res = check_shop_entry(R0);
    R0 = res.available;
    R2 = res.entry_address;
    R3 = res.active_flag;
    RETURN_TO_CALLER();
}

/* ── shop_resetStockTable_8048C68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_shop_resetStockTable_8048C68(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_shop_resetStockTable_8048C68(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Stock table layout: 8-byte entries. Byte 1 of an entry is non-zero when the
 * entry should be filled from the ROM stock template at byte_8047DA0. */
#define SHOP_STOCK_ENTRY_SIZE  8
#define SHOP_STOCK_TABLE_SIZE  0xE80
#define SHOP_STOCK_ENTRY_COUNT (SHOP_STOCK_TABLE_SIZE / SHOP_STOCK_ENTRY_SIZE)

/* Clear the shop's stock table, then copy each entry whose flag byte is set
 * from the ROM template. */
void shop_reset_stock_table(void) {
    u32 stock = (uintptr_t)eToolkit.ShopDataPtr;
    call_ZeroFillByWord_shop_resetStockTable_8048C68(stock, SHOP_STOCK_TABLE_SIZE);

    /* Reload the table pointer after the clear, as the original does. */
    const Rec_byte_8047DA0 *src = byte_8047DA0;
    /* ShopDataPtr holds the shop's stock table address; the table is byte-addressed here. */
    u8 *dest = eToolkit.ShopDataPtr;

    for (u32 entry = 0; entry < SHOP_STOCK_ENTRY_COUNT; entry++) {
        if (src->unk_01 != 0) {
            call_CopyBytes_shop_resetStockTable_8048C68((u8 *)src, dest, SHOP_STOCK_ENTRY_SIZE);
        }
        src += 1;
        dest += SHOP_STOCK_ENTRY_SIZE;
    }
}

/* shop_resetStockTable_8048C68(r10 = toolkit) -> - */
Next shop_resetStockTable_8048C68(void) {
    shop_reset_stock_table();
    RETURN_TO_CALLER();
}

/* ── shop_copyItemTableToShopData_8048C98 ── */
enum {
    SHOP_ITEM_SLOT_COUNT = 464 /* entries in the shop item table */
};

/* Copy one shop item entry from the item table to the same slot of the shop data.
 * Only entries whose second byte is nonzero are in use and get copied. */
static void copy_shop_item_entry(const Rec_copy_shop_item_entry_src *src, Rec_copy_shop_item_entry_dst *dst) {
    if (src->unk_01 == 0) {
        return;
    }
    dst->unk_00 = src->unk_00;
    dst->unk_02 = src->unk_02;
    dst->unk_04 = src->unk_04;
    dst->unk_06 = src->unk_06;
}

/* Walk every slot of the item table and copy each in-use entry into the
 * toolkit's shop data buffer, leaving empty slots untouched. */
void shop_copyItemTableToShopData(void) {
    const Rec_copy_shop_item_entry_src *items = (const Rec_copy_shop_item_entry_src *)byte_8047DA0;
    Rec_copy_shop_item_entry_dst *shop_data = (Rec_copy_shop_item_entry_dst *)eToolkit.ShopDataPtr;

    for (s32 slot = 0; slot < SHOP_ITEM_SLOT_COUNT; slot++) {
        copy_shop_item_entry(&items[slot], &shop_data[slot]);
    }
}

/* shop_copyItemTableToShopData_8048C98: inputs r10 (toolkit), lr; no outputs */
Next shop_copyItemTableToShopData_8048C98(void) {
    shop_copyItemTableToShopData();
    RETURN_TO_CALLER();
}

/* ── shop_addItemStockEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
typedef struct {
    u32 remainingBytes;
    u32 lastByte;
} call_CopyBytes_result;

/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline call_CopyBytes_result call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    u8 result = copy_bytes_backward(src, dst, count);
    return (call_CopyBytes_result){0, result};
}

enum {
    STOCK_TABLE_ENTRY_SIZE = 0x10,
    STOCK_ENTRY_SIZE = 8,
    STOCK_ITEM_ID = 0,
    STOCK_QUANTITY = 1,
    STOCK_SUBTYPE_HALFWORD = 1,
    STOCK_ITEM_FLAG = 4,
    STOCK_QUANTITY_MAX = 255
};

/* Merge matching items and place new items in the first empty stock slot. */
StockAddResult addItemStockEntries(u32 tableIndex, u8 *sourceList, u32 initialRemainingBytes) {
    const Rec_dword_8046B98 *tableEntry = &dword_8046B98[tableIndex];
    u32 slotCount = tableEntry->unk_0C;
    /* pointer field ShopDataPtr is still u32 */
    u8 *stockBase = (u8 *)(uintptr_t)(tableEntry->unk_08 + (uintptr_t)eToolkit.ShopDataPtr);
    u32 processed = 0;
    u32 slotIndex = STOCK_TABLE_ENTRY_SIZE;
    u32 remainingBytes = initialRemainingBytes;
    u32 lastItemValue;

    do {
        u8 *source = &sourceList[processed * STOCK_ENTRY_SIZE];
        lastItemValue = source[STOCK_ITEM_ID];
        if (lastItemValue == 0) {
            continue;
        }

        /* Search all occupied slots before considering an empty one. */
        bool matched = false;
        slotIndex = 0;
        do {
            u8 *slot = &stockBase[slotIndex * STOCK_ENTRY_SIZE];
            u8 stockId = slot[STOCK_ITEM_ID];
            if (stockId == 0) {
                continue;
            }

            lastItemValue = source[STOCK_ITEM_ID];
            if (lastItemValue != stockId) {
                continue;
            }

            lastItemValue = ((const u16 *)source)[STOCK_SUBTYPE_HALFWORD];
            if (lastItemValue != ((const u16 *)slot)[STOCK_SUBTYPE_HALFWORD]) {
                continue;
            }

            lastItemValue = source[STOCK_ITEM_FLAG];
            if (lastItemValue != slot[STOCK_ITEM_FLAG]) {
                continue;
            }

            /* Cap the combined quantity at the shop's stock limit. */
            lastItemValue = source[STOCK_QUANTITY];
            u32 quantity = slot[STOCK_QUANTITY] + lastItemValue;
            if (quantity > STOCK_QUANTITY_MAX) {
                quantity = STOCK_QUANTITY_MAX;
            }
            slot[STOCK_QUANTITY] = quantity;
            matched = true;
            break;
        } while (++slotIndex < slotCount);

        if (matched) {
            continue;
        }

        /* Drop the new item if every stock slot is occupied. */
        slotIndex = 0;
        do {
            u8 *slot = &stockBase[slotIndex * STOCK_ENTRY_SIZE];
            if (slot[STOCK_ITEM_ID] == 0) {
                call_CopyBytes_result copy = call_CopyBytes(source, slot, STOCK_ENTRY_SIZE);
                remainingBytes = copy.remainingBytes;
                lastItemValue = copy.lastByte;
                break;
            }
        } while (++slotIndex < slotCount);
    } while (++processed < slotCount);

    return (StockAddResult){slotIndex, remainingBytes, lastItemValue, processed, slotCount};
}

Next shop_addItemStockEntry(void) {
    StockAddResult out = addItemStockEntries(R0, G(u8, R1), R2);
    R2 = out.remaining_bytes;
    R3 = out.stock_address;
    RETURN_TO_CALLER();
}

/* ── shop_incrementPurchaseCount ── */
/* One entry of a shop's item list in shop data; layout as this function uses it. */
typedef struct {
    u8 Type; /* 0 = empty slot */
    u8 PurchaseCount;
    u16 Id;
    u8 pad_04[4];
} ShopItem;

enum { SHOP_ITEM_TYPE_EMPTY = 0, PURCHASE_COUNT_MAX = 0xFF };

/* Count one more purchase of an item in a shop (saturating at the maximum).
 * Only the first non-empty entry with a matching id is updated. */
void increment_purchase_count(u32 shopIndex, u32 itemId) {
    /* The shop's ROM record gives the start of its item list within shop data (unk_08)
     * and the number of entries (unk_0C). */
    const Rec_dword_8046B98 *shop = &dword_8046B98[shopIndex];
    s32 itemCount = shop->unk_0C;
    u8 *shopData = eToolkit.ShopDataPtr;
    ShopItem *item = (ShopItem *)(shopData + shop->unk_08);
    s32 i = 0;

    /* The first entry is checked even if the count is not positive. */
    do {
        if (item->Type != SHOP_ITEM_TYPE_EMPTY && itemId == item->Id) {
            u32 count = item->PurchaseCount + 1;
            if (count > PURCHASE_COUNT_MAX) {
                count = PURCHASE_COUNT_MAX;
            }
            item->PurchaseCount = count;
            return;
        }
        item++;
        i++;
    } while (i < itemCount);
}

/* Entry point: takes the shop index and the item id. */
Next shop_incrementPurchaseCount(void) {
    increment_purchase_count(R0, R1);
    RETURN_TO_CALLER();
}

/* ── shop_getEntryDataPtr ── */
/* Each shop entry is a 16-byte record in the table at dword_8046B98.
 * Its word at +8 is an offset, which is added to the toolkit's shop data pointer.
 * Returns the resulting address of the entry's data. */
static u32 shop_entry_data_ptr(u32 index) {
    const Rec_dword_8046B98 *entry = &dword_8046B98[index];
    u32 entry_offset = entry->unk_08;
    u32 shop_data = (uintptr_t)eToolkit.ShopDataPtr;
    return entry_offset + shop_data;
}

/* shop_getEntryDataPtr(r0 = entry index) -> r0 */
Next shop_getEntryDataPtr(void) {
    R0 = shop_entry_data_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── shop_consumeMatchingEntry_8048DAE ── */
/* Shop table record (16 bytes, indexed by record_index):
 *   +8  u32 offset of this record's entries from the toolkit's shop data
 *   +C  u32 number of entries
 * Entry (8 bytes):
 *   +0 u8  tag (0 = empty)
 *   +1 u8  remaining uses (0 = used up, 0xFF = unlimited)
 *   +2 u16 key
 *   +4 u8  sub-key
 */
enum { STOCK_UNLIMITED = 0xFF };

/* One slot of a shop's entry list, layout as this function uses it: the fields
 * it reads, padded to the spacing of the list. */
typedef struct {
    Rec_entry_matches_and_consume_entry item;
    u8 pad_06[2];
} ShopEntrySlot;

/* Returns true if the entry matches the wanted tag, key and sub-key and has
 * uses left. A limited entry loses one use. */
static bool entry_matches_and_consume(Rec_entry_matches_and_consume_entry *entry, u32 want_tag, u32 want_key,
                                      u32 want_sub) {
    u32 tag = entry->unk_00;
    if (tag == 0 || tag != want_tag) {
        return false;
    }
    if (entry->unk_02 != want_key) {
        return false;
    }
    if (entry->unk_04 != want_sub) {
        return false;
    }
    u32 uses = entry->unk_01;
    if (uses == 0) {
        return false;
    }
    if (uses != STOCK_UNLIMITED) {
        entry->unk_01 = uses - 1;
    }
    return true;
}

/* Scans the entries of one record and consumes the first match. Returns 1 if
 * a match was found, else 0. The original checks the first entry before it
 * tests the count, so one entry is always examined. */
u32 find_matching_entry(u32 record_index, u32 want_tag, u32 want_key, u32 want_sub) {
    const Rec_dword_8046B98 *record = &dword_8046B98[record_index];
    s32 entry_count = record->unk_0C;
    ShopEntrySlot *slot = (ShopEntrySlot *)(eToolkit.ShopDataPtr + record->unk_08);
    s32 i = 0;
    do {
        if (entry_matches_and_consume(&slot->item, want_tag, want_key, want_sub)) {
            return 1;
        }
        slot++;
        i++;
    } while (i < entry_count);
    return 0;
}

Next shop_consumeMatchingEntry_8048DAE(void) {
    /* r5 is restored by the original's pop, so it is left untouched. */
    find_matching_entry(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── packShopChipLists_8048DF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_packShopChipLists_8048DF8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_packShopChipLists_8048DF8(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_pack_shop_chip_lists_chip_info *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_pack_shop_chip_lists_chip_info, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/*
 * packShopChipLists_8048DF8 – Pack an event-gated shop's chip list into a
 * normal list and a special list, then compact each list to remove gaps.
 */

enum {
    EVENT_GATED_SHOP = 2, /* shop type whose chips are packed */
    SLOTS_PER_CHIP = 2,   /* list slots reserved for each chip of the shop */
    /* Event-flag bases: added to the chip id to form the flag number. */
    FLAG_BASE_SPECIAL = 0x1E20,
    FLAG_BASE_ALT1 = 0x2020,
    FLAG_BASE_ALT2 = 0x2220,
    /* Added to the slot index when the special flag is set. */
    SPECIAL_SLOT_OFFSET = 0x140
};

/* First word of a shop record, layout as this function uses it. */
typedef struct {
    u32 Type;
} ShopRecordHeader;

/* One 8-byte chip record of a shop list, layout as this function uses it. */
typedef struct {
    u8 InUse; /* 0 marks an empty slot */
    u8 unk_01;
    u16 ChipId;
    u8 unk_04;
    u8 NotSpecial; /* written 0 for special-flag chips, else 1 */
    u16 unk_06;
} ShopChipEntry;

/*
 * Compact one chip list in place: for each empty slot find the next occupied
 * slot ahead and slide it down, clearing the source.  The source is read
 * before the end bound is checked, and compaction stops when no occupied slot
 * remains ahead.
 */
static void compact_chip_list(ShopChipEntry *dst, const ShopChipEntry *end) {
    for (;;) {
        if (dst->InUse == 0) {
            ShopChipEntry *src = dst + 1;
            while (src->InUse == 0) {
                if (++src >= end) {
                    return;
                }
            }
            /* Slide the occupied slot down. */
            dst->InUse = src->InUse;
            dst->unk_01 = src->unk_01;
            dst->ChipId = src->ChipId;
            dst->unk_04 = src->unk_04;
            dst->NotSpecial = src->NotSpecial;
            dst->unk_06 = src->unk_06;
            /* Clear the source slot. */
            src->InUse = 0;
            src->unk_01 = 0;
            src->ChipId = 0;
            src->unk_04 = 0;
            src->NotSpecial = 0;
            src->unk_06 = 0;
        }
        if (++dst >= end) {
            return;
        }
    }
}

void pack_shop_chip_lists(u32 shop_index, Rec_byte_2019A00 *dest1, ShopChipSlot *dest2) {
    const Rec_dword_8046B98 *shop = &dword_8046B98[shop_index];

    u32 shop_type = ((const ShopRecordHeader *)shop)->Type;
    u32 chip_count = shop->unk_0C;
    u32 chip_offset = shop->unk_08;
    const u8 *shop_data = eToolkit.ShopDataPtr;

    if (shop_type != EVENT_GATED_SHOP) {
        return;
    }

    const ShopChipEntry *chip = (const ShopChipEntry *)(shop_data + chip_offset);
    ShopChipEntry *normal_list = (ShopChipEntry *)dest1;
    ShopChipEntry *special_list = (ShopChipEntry *)dest2;

    u32 slot_count = chip_count * SLOTS_PER_CHIP;
    u32 total_bytes = slot_count * sizeof(ShopChipEntry);

    ShopChipEntry *normal_end = normal_list + slot_count;
    call_ZeroFillByWord_packShopChipLists_8048DF8((uintptr_t)dest1, total_bytes);

    ShopChipEntry *special_end = special_list + slot_count;
    call_ZeroFillByWord_packShopChipLists_8048DF8((uintptr_t)dest2, total_bytes);

    /* Walk the shop's chips up to the first empty entry. */
    for (; chip->InUse != 0; chip++) {
        u16 chip_id = chip->ChipId;

        /* The chip goes to the normal list only if none of its three event flags is set. */
        ShopChipEntry *list = special_list;
        u32 slot_offset = SPECIAL_SLOT_OFFSET;

        if (call_TestEventFlag_packShopChipLists_8048DF8(chip_id + FLAG_BASE_SPECIAL)) {
            slot_offset = 0;
            if (call_TestEventFlag_packShopChipLists_8048DF8(chip_id + FLAG_BASE_ALT1)) {
                if (call_TestEventFlag_packShopChipLists_8048DF8(chip_id + FLAG_BASE_ALT2)) {
                    list = normal_list;
                }
            }
        }

        /* The slot within the list comes from the static chip data. */
        Rec_pack_shop_chip_lists_chip_info *chip_info = call_getChip8021DA8(chip_id);
        u32 slot_index = chip_info->unk_1C + slot_offset;
        ShopChipEntry *target = &list[slot_index];

        target->InUse = chip->InUse;
        target->unk_01 = chip->unk_01;
        target->ChipId = chip->ChipId;
        target->unk_04 = chip->unk_04;
        target->NotSpecial = (slot_offset != 0) ? 0 : 1;
        target->unk_06 = chip->unk_06;
    }

    /* Compact both lists (always runs, even with no chips). */
    compact_chip_list(normal_list, normal_end);
    compact_chip_list(special_list, special_end);
}

/* packShopChipLists_8048DF8(r0 = shop_index, r1 = dest1, r2 = dest2, r10 = toolkit) */
Next packShopChipLists_8048DF8(void) {
    pack_shop_chip_lists(R0, G(Rec_byte_2019A00, R1), G(ShopChipSlot, R2));
    RETURN_TO_CALLER();
}

/* ── isIdInList ── */
/* isIdInList: returns 1 if id appears in the zero-terminated halfword list at
 * A_word_8048BE0, else 0. */
u32 find_id_in_list(u32 id) {
    const u16 *cursor = word_8048BE0;
    for (;;) {
        u16 entry = *cursor;
        if (entry == 0) { /* 0 terminates the list */
            return 0;
        }
        if (id == entry) {
            return 1;
        }
        cursor += 1;
    }
}

/* isIdInList(r0 = id) -> flags only. r0 and r2 are restored to their input values
 * by the original's pop, so only the Z flag is set: Z when the result is 0. */
Next isIdInList(void) {
    u32 found = find_id_in_list(R0);
    SET_FLAGS_NZ(found);
    RETURN_TO_CALLER();
}

/* ── shop_addStockEntry_kind4_8048F88 ── */
StockAddResult addItemStockEntries(u32 tableIndex, u8 *sourceList, u32 initialRemainingBytes);

/* Stock entry kind for an item described by an item table. */
enum { STOCK_ENTRY_KIND_ITEM_TABLE = 4 };

/* Merge the items of the table at byte_8048BE4 into the shop stock (entry kind 4).
 * The remaining byte count is the starting value handed on to the merge routine. */
StockAddResult add_item_table_stock(u32 initial_remaining_bytes) {
    return addItemStockEntries(STOCK_ENTRY_KIND_ITEM_TABLE, byte_8048BE4, initial_remaining_bytes);
}

/* Shop stock setup: register the kind 4 stock entry, ignoring the merge results. */
void add_stock_entry_kind4(void) {
    add_item_table_stock(0);
}

Next shop_addStockEntry_kind4_8048F88(void) {
    StockAddResult out = add_item_table_stock(R2);
    R2 = out.remaining_bytes;
    R3 = out.stock_address;
    RETURN_TO_CALLER();
}

/* ── initSaveStateBlock_8048F9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* initSaveStateBlock_8048F9C: 08048F9C-08048FC4 THUMB, bn6f asm03_2.s:4863. Clears the 0x1B0-byte
 * save-state block at eS200A290, sets the main jumptable index to the save state, and fills three
 * 16-bit fields of the block. */
enum { MAIN_JUMPTABLE_SAVE_STATE = 0x30, SAVE_BLOCK_INITIAL_UNK_24 = 8, SAVE_BLOCK_INITIAL_UNK_26 = 0xA };

InitSaveStateResult init_save_state_block(u32 entry_value) {
    /* Zero the whole save-state block. */
    call_ZeroFillByWord(A_eS200A290, ZERO_FILL_SAVE_STATE_BLOCK);

    /* Point the main state machine at the start-of-save state. */
    u8 *index_ptr = eToolkit.MainJumptableIndexPtr;
    *index_ptr = MAIN_JUMPTABLE_SAVE_STATE;

    /* Fill the three save-state header fields. */
    word_200A2B2 = entry_value;
    word_200A2B4 = SAVE_BLOCK_INITIAL_UNK_24;
    word_200A2B6 = SAVE_BLOCK_INITIAL_UNK_26;

    InitSaveStateResult result = {SAVE_BLOCK_INITIAL_UNK_26, (uintptr_t)index_ptr};
    return result;
}

Next initSaveStateBlock_8048F9C(void) {
    InitSaveStateResult result = init_save_state_block(R0);
    RETURN_TO_CALLER();
}
