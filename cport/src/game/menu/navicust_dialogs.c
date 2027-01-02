/*
 * menu/navicust_dialogs.c
 * The dialogs of the NaviCust screen and the codes typed there.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_runBeastSpFunction_8136DE0 ── */
/* The beast-out dialog record at byte_2009390, layout as this function uses it: the current step
 * and the joypad halfwords put aside while the step runs. */
typedef struct {
    u8 Step;
    u8 pad_01[7];
    u16 SavedHeld;
    u16 SavedPressed;
    u16 SavedLowSensitivityHeld;
} BeastSpDialogState;

/* Dialog steps: byte offsets into the handler table off_8136E2C. */
enum {
    STEP_PHASE_TIMER = 0x00,
    STEP_SHOW_FIRST_DIALOG = 0x04,
    STEP_ADVANCE_EVENT_DIALOG = 0x08,
    STEP_TRIGGER_BEAST_OUT_DIALOG = 0x0C,
    STEP_RUN_ONCE_DIALOG = 0x10,
    STEP_HOLD_DURING_CHATBOX = 0x14,
    STEP_OBJECT_DIALOG_SCRIPT = 0x18,
    STEP_WAIT_CHAT_TO_STATE_18 = 0x1C,
    STEP_PLACE_PIECE_ON_BOARD = 0x20,
    STEP_DIALOG_WAIT_CHAT_IDLE = 0x24,
    STEP_BEAST_OUT_DIALOG_DELAY = 0x28,
    STEP_WAIT_CHAT_TO_STATE_30 = 0x2C,
    STEP_CHECK_EQUIP_DIALOGS = 0x30,
    STEP_DIALOG_NEXT_AFTER_CHAT = 0x34,
    STEP_BEAST_OUT_USES_DIALOG = 0x38,
    STEP_WAIT_CHAT_TO_STATE_40 = 0x3C,
    STEP_FINALIZE_PIECE_DROP = 0x40,
    STEP_AWAIT_CHAT_CLEAR_AFTER_DROP = 0x44,
    STEP_DELAYED_DIALOG = 0x48,
    STEP_WAIT_CHAT_TO_STATE_50 = 0x4C,
    STEP_CHECK_BEAST_SP_STATE = 0x50,
    STEP_AWAIT_CHAT_CLEAR_AFTER_CHECK = 0x54,
    STEP_CLEAR_AND_RUN_DIALOG = 0x58,
    STEP_TRY_SHOW_DIALOG = 0x5C,
    STEP_RESET_COUNTER_AFTER_CHAT = 0x60,
    STEP_CHECK_PIECE_PLACEMENT = 0x64,
    STEP_WAIT_CHATBOX_FREE = 0x68,
    STEP_COUNT_THEN_SHOW_DIALOG = 0x6C,
    STEP_WAIT_CHAT_TO_STATE_74 = 0x70,
    STEP_DIALOG_STATE = 0x74,
    STEP_HANDLE_CHAT_FLAG = 0x78,
    STEP_CHECK_PART_PAIR = 0x7C,
    STEP_DIALOG_DELAY_TICK = 0x80,
    STEP_QUEUE_BEAST_OUT_DIALOG = 0x84,
    STEP_QUEUE_COMMAND_AFTER_CHAT = 0x88,
    STEP_INJECT_KEY = 0x8C,
    STEP_REWRITE_STATE_BYTE = 0x90
};

void dispatch_beastsp_handler(SubMenu *menu);
void tick_phase_timer(AIState *object);
u32 navicust_show_dialog_store8(NaviCustDialogRecord *record);
void advance_beast_event_dialog(OverworldNPCObject *dialog, u32 *tile_base);
void trigger_beast_out_dialog(OverworldNPCObject *object, u32 *tile_base);
void navicust_runOnceDialog_body(OverworldNPCObject *navicust, u8 *menu_state, u32 *tile_base);
void npc_hold_timer_during_chatbox(Rec_npc_hold_timer_during_chatbox_npc *npc);
u32 navicust_object_dialog_step(OverworldNPCObject *object, JoypadInputBlock *input, SubMenu *submenu);
void update_chatbox_state(u8 *state);
void confirm_navicust_piece_placement(NaviCustPlacement *placement, SubMenu *menu);
void beast_sp_dialog_wait_chat_idle(BeastSpDialogRecord *dialog);
u32 tick_beast_out_dialog_delay(Rec_tick_beast_out_dialog_delay_state *state, u32 tile_base);
void set_chatbox_state_unless_blocked(u8 *chatboxState);
u32 check_navicust_equip_dialogs(NaviCustMenuRecord *record, SubMenu *menu);
void beast_sp_dialog_next_after_chat(u8 *dialog_state);
void navicust_beast_out_dialog(OverworldNPCObject *object, u32 *tile_base);
void store_40h_if_chatbox_flag_clear(u8 *dest);
void finalize_piece_drop(JoypadInputBlock *input, SubMenu *menu);
void await_chatbox_clear(u8 *dialog_state);
u32 navicust_delayedDialogTimer_body(NaviCustDialogDelayRecord *obj, u32 tile_base);
void set_state_byte_if_flag_clear(u8 *state_byte);
u32 check_beast_sp_state(OverworldNPCObject *state_ptr, SubMenu *submenu);
void await_chatbox_clear_battle_beastSpDialogAwaitChatboxClearB_81372E4(u8 *dialogState);
void update_beast_out_state(Rec_update_beast_out_state_object *object, u32 *dialog_tile_base);
void beast_out_dialog_check(OverworldNPCObject *object, u8 *beast_state, u32 *dialog_tile_base);
void reset_counter_if_flag_clear(u8 *counter);
void check_piece_placement(JoypadInputBlock *input, SubMenu *menu);
void battle_beast_sp_wait_chatbox_free_step(BeastSpState *beast);
u32 navicust_counter_then_show_dialog(NaviCustDialogDelayRecord *obj, u32 tile_base);
void check_chatbox_flag_and_store(u8 *dest);
u32 navicust_dialogStep(SubMenu *state, OverworldNPCObject *inputBlock);
void handle_event_flag80(u8 *chatboxState);
void reset_matched_entity(Rec_reset_matched_entity_entity *entity, SubMenu *record);
u32 tick_navicust_dialog_delay(NaviCustDialogDelayRecord *dialog, u32 tile_base);
void queue_beast_out_dialog(OverworldNPCObject *navi_state, u32 *tile_base);
void queue_cmd8C_if_flag80_clear(u8 *cmd_slot);
u32 force_key_for_trigger(BattleObject *stateObj, BattleObject *entry, u32 joypadAddress);
void rewrite_patch_site_byte(volatile u8 *patch_site);

/* One frame of the Beast SP dialog: hide the joypad input, run the current dialog step and the
 * Beast SP dispatcher, then give the input back. */
void run_beastsp_dialog(u32 tile_base, u32 piece_word, u32 table_word) {
    u8 *state = &byte_2009390;
    BeastSpDialogState *dialog = (BeastSpDialogState *)state;
    SubMenu *submenu = eToolkit.SubmenuPtr;
    Joypad *joypad = eToolkit.JoypadPtr;

    dialog->SavedHeld = joypad->Held;
    dialog->SavedPressed = joypad->Pressed;
    dialog->SavedLowSensitivityHeld = joypad->LowSensitivityHeld;

    joypad->Held = 0;
    joypad->Pressed = 0;
    joypad->LowSensitivityHeld = 0;

    switch (dialog->Step) {
    case STEP_PHASE_TIMER:
        tick_phase_timer((AIState *)state);
        break;
    case STEP_SHOW_FIRST_DIALOG:
        tile_base = navicust_show_dialog_store8((NaviCustDialogRecord *)state);
        break;
    case STEP_ADVANCE_EVENT_DIALOG:
        advance_beast_event_dialog((OverworldNPCObject *)state, &tile_base);
        break;
    case STEP_TRIGGER_BEAST_OUT_DIALOG:
        trigger_beast_out_dialog((OverworldNPCObject *)state, &tile_base);
        break;
    case STEP_RUN_ONCE_DIALOG:
        navicust_runOnceDialog_body((OverworldNPCObject *)state, state, &tile_base);
        break;
    case STEP_HOLD_DURING_CHATBOX:
        npc_hold_timer_during_chatbox((Rec_npc_hold_timer_during_chatbox_npc *)state);
        break;
    case STEP_OBJECT_DIALOG_SCRIPT:
        tile_base = navicust_object_dialog_step((OverworldNPCObject *)state, (JoypadInputBlock *)state, submenu);
        break;
    case STEP_WAIT_CHAT_TO_STATE_18:
        update_chatbox_state(state);
        break;
    case STEP_PLACE_PIECE_ON_BOARD:
        confirm_navicust_piece_placement((NaviCustPlacement *)state, submenu);
        break;
    case STEP_DIALOG_WAIT_CHAT_IDLE:
        beast_sp_dialog_wait_chat_idle((BeastSpDialogRecord *)state);
        break;
    case STEP_BEAST_OUT_DIALOG_DELAY:
        tile_base = tick_beast_out_dialog_delay((Rec_tick_beast_out_dialog_delay_state *)state, tile_base);
        break;
    case STEP_WAIT_CHAT_TO_STATE_30:
        set_chatbox_state_unless_blocked(state);
        break;
    case STEP_CHECK_EQUIP_DIALOGS:
        tile_base = check_navicust_equip_dialogs((NaviCustMenuRecord *)state, submenu);
        break;
    case STEP_DIALOG_NEXT_AFTER_CHAT:
        beast_sp_dialog_next_after_chat(state);
        break;
    case STEP_BEAST_OUT_USES_DIALOG:
        navicust_beast_out_dialog((OverworldNPCObject *)state, &tile_base);
        break;
    case STEP_WAIT_CHAT_TO_STATE_40:
        store_40h_if_chatbox_flag_clear(state);
        break;
    case STEP_FINALIZE_PIECE_DROP:
        finalize_piece_drop((JoypadInputBlock *)(uintptr_t)A_byte_2009390, submenu);
        break;
    case STEP_AWAIT_CHAT_CLEAR_AFTER_DROP:
        await_chatbox_clear(state);
        break;
    case STEP_DELAYED_DIALOG:
        tile_base = navicust_delayedDialogTimer_body((NaviCustDialogDelayRecord *)state, tile_base);
        break;
    case STEP_WAIT_CHAT_TO_STATE_50:
        set_state_byte_if_flag_clear(state);
        break;
    case STEP_CHECK_BEAST_SP_STATE:
        tile_base = check_beast_sp_state((OverworldNPCObject *)state, submenu);
        break;
    case STEP_AWAIT_CHAT_CLEAR_AFTER_CHECK:
        await_chatbox_clear_battle_beastSpDialogAwaitChatboxClearB_81372E4(state);
        break;
    case STEP_CLEAR_AND_RUN_DIALOG:
        update_beast_out_state((Rec_update_beast_out_state_object *)state, &tile_base);
        break;
    case STEP_TRY_SHOW_DIALOG:
        beast_out_dialog_check((OverworldNPCObject *)state, state, &tile_base);
        break;
    case STEP_RESET_COUNTER_AFTER_CHAT:
        reset_counter_if_flag_clear(state);
        break;
    case STEP_CHECK_PIECE_PLACEMENT:
        check_piece_placement((JoypadInputBlock *)(uintptr_t)A_byte_2009390, submenu);
        break;
    case STEP_WAIT_CHATBOX_FREE:
        battle_beast_sp_wait_chatbox_free_step((BeastSpState *)state);
        break;
    case STEP_COUNT_THEN_SHOW_DIALOG:
        tile_base = navicust_counter_then_show_dialog((NaviCustDialogDelayRecord *)state, tile_base);
        break;
    case STEP_WAIT_CHAT_TO_STATE_74:
        check_chatbox_flag_and_store(state);
        break;
    case STEP_DIALOG_STATE:
        tile_base = navicust_dialogStep(submenu, (OverworldNPCObject *)state);
        break;
    case STEP_HANDLE_CHAT_FLAG:
        handle_event_flag80(state);
        break;
    case STEP_CHECK_PART_PAIR:
        reset_matched_entity((Rec_reset_matched_entity_entity *)state, submenu);
        break;
    case STEP_DIALOG_DELAY_TICK:
        tile_base = tick_navicust_dialog_delay((NaviCustDialogDelayRecord *)state, tile_base);
        break;
    case STEP_QUEUE_BEAST_OUT_DIALOG:
        queue_beast_out_dialog((OverworldNPCObject *)state, &tile_base);
        break;
    case STEP_QUEUE_COMMAND_AFTER_CHAT:
        queue_cmd8C_if_flag80_clear(state);
        break;
    case STEP_INJECT_KEY:
        tile_base = force_key_for_trigger((BattleObject *)state, (BattleObject *)submenu, tile_base);
        break;
    case STEP_REWRITE_STATE_BYTE:
        rewrite_patch_site_byte(state);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }

    dispatch_beastsp_handler(eToolkit.SubmenuPtr);

    /* give the joypad input back */
    joypad = eToolkit.JoypadPtr;
    joypad->Held = dialog->SavedHeld;
    joypad->Pressed = dialog->SavedPressed;
    joypad->LowSensitivityHeld = dialog->SavedLowSensitivityHeld;
}

/* battleObject_runBeastSpFunction_8136DE0
 * inputs: r2 r4 r6 r9 r10 r11 r12  ->  outputs: r8 r9 r10 r11 r12
 * preserved: r4 r5 r6 r7 */
Next battleObject_runBeastSpFunction_8136DE0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R5 = A_byte_2009390, R7 = (u32)(uintptr_t)eToolkit.SubmenuPtr; /* the step handlers find the two here */
    run_beastsp_dialog(R2, saved_r6, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_tickTimerPhaseEnd4_8136EE4 ── */
/* Halfword phase timer: low byte in Unk_0e, high byte in Unk_0f (little-endian). */
enum {
    PHASE_TIMER_HIGH_BYTE_SHIFT = 8,
    PHASE_TIMER_END_FRAMES = 20, /* the phase ends after 20 frames */
};

/* Advance the object's phase timer by one frame. When the new count reaches
 * 20, set the object's state byte to AI_SCRIPT_WAIT to end the phase. */
void tick_phase_timer(AIState *object) {
    /* The comparison uses the full 32-bit count, so 0xFFFF + 1 still ends the
     * phase even though the stored halfword wraps to 0. */
    u32 low_byte = object->Unk_0e;
    u32 high_byte = object->Unk_0f;
    u32 ticks = (low_byte | (high_byte << PHASE_TIMER_HIGH_BYTE_SHIFT)) + 1;

    /* Store the halfword back, low byte first. */
    object->Unk_0e = ticks;
    object->Unk_0f = ticks >> PHASE_TIMER_HIGH_BYTE_SHIFT;

    if (ticks >= PHASE_TIMER_END_FRAMES) {
        object->ScriptId = AI_SCRIPT_WAIT; /* offset 0: state byte */
    }
}

Next npc_tickTimerPhaseEnd4_8136EE4(void) {
    tick_phase_timer(G(AIState, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_showDialogStore8 ── */
void clear_beast_sp_state(OverworldNPCObject *object);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

/* NaviCust screen record, layout as this function uses it: only the leading state byte. */

enum {
    NAVICUST_DIALOG_SCRIPT_navicust_showDialogStore8 = 0,     /* script in the NaviCust dialog text archive */
    NAVICUST_STATE_AFTER_DIALOG_navicust_showDialogStore8 = 8 /* state entered once the dialog has been started */
};

/* Clear the beast special state, run the NaviCust dialog script, then advance
 * the record's state. Returns the tile base that the dialog script run hands back. */
u32 navicust_show_dialog_store8(NaviCustDialogRecord *record) {
    clear_beast_sp_state((OverworldNPCObject *)record);
    NaviCustDialogResult dialog = run_navicust_dialog(NAVICUST_DIALOG_SCRIPT_navicust_showDialogStore8);
    record->State = NAVICUST_STATE_AFTER_DIALOG_navicust_showDialogStore8;
    return dialog.copied_size;
}

/* navicust_showDialogStore8: r5 = state record -> r2 = tile base from the dialog call;
 * r4 r6 r7 stay as they were on entry */
Next navicust_showDialogStore8(void) {
    R2 = navicust_show_dialog_store8(G(NaviCustDialogRecord, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_advanceBeastEventDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_navicust_advanceBeastEventDialog(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);

u32 count_beast_out_uses(OverworldNPCObject *entry);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_navicust_advanceBeastEventDialog(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void clear_beast_sp_state(OverworldNPCObject *object);

NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    BEAST_DIALOG_EVENT_FLAG = 0xEE, /* story flag EVENT_EE */
    DIALOG_SPRITE_X = 0x48,
    DIALOG_SPRITE_Y = 0x40,
    DIALOG_SPRITE_TABLE_ENTRY = 0,
    CHATBOX_DIALOG_GATE_MASK = 8, /* bit tested in eFlags2009F38 */
    BEAST_DIALOG_TEXT_SCRIPT = 1, /* script in the NaviCust dialog archive */
    DIALOG_STATE_SCRIPT_STARTED = 0x0C
};

/* navicust_advanceBeastEventDialog: if EVENT_EE is set and the chatbox mask
 * check passes, clear the Beast SP state, run the NaviCust dialog, and set
 * the dialog state byte. the size of its last copy is only written when the
 * script runs. */
void advance_beast_event_dialog(OverworldNPCObject *dialog, u32 *copied_size) {
    /* stop if the EVENT_EE flag is clear */
    if (call_TestEventFlagFromImmediate_navicust_advanceBeastEventDialog(0, BEAST_DIALOG_EVENT_FLAG)) {
        return;
    }

    jump_table_dispatch(DIALOG_SPRITE_TABLE_ENTRY, DIALOG_SPRITE_X, DIALOG_SPRITE_Y);
    count_beast_out_uses(dialog);

    /* stop if the chatbox flag bit is clear */
    if (call_chatbox_mask_eFlags2009F38_navicust_advanceBeastEventDialog(CHATBOX_DIALOG_GATE_MASK)) {
        return;
    }

    clear_beast_sp_state(dialog);
    *copied_size = run_navicust_dialog(BEAST_DIALOG_TEXT_SCRIPT).copied_size;
    dialog->Flags = DIALOG_STATE_SCRIPT_STARTED; /* the dialog's state byte */
}

/* navicust_advanceBeastEventDialog: the dialog object comes in; the script's
 * tile base goes out through the pointer. No flags to write back. */
Next navicust_advanceBeastEventDialog(void) {
    advance_beast_event_dialog(G(OverworldNPCObject, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── beastSp_triggerBeastOutDialog_8136F40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8136F40(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);

u32 count_beast_out_uses(OverworldNPCObject *entry);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8136F40(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void clear_beast_sp_state(OverworldNPCObject *object);

NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    BEAST_OUT_SETUP_TABLE_INDEX = 1, /* selects the table word for the setup call */
    BEAST_OUT_SETUP_FIRST_ARG = 0x7A,
    BEAST_OUT_SETUP_SECOND_ARG = 0x30,
    CHATBOX_DIALOG_ALLOWED_MASK = 8, /* chatbox event flag bit that lets the dialog run */
    BEAST_OUT_DIALOG_SCRIPT_beastSp_triggerBeastOutDialog_8136F40 = 2, /* NaviCust dialog text script */
    STATE_BEAST_OUT_DIALOG_SHOWN = 0x10
};

/* Beast Out dialog trigger. Runs only when event flag EVENT_EE is set. If the chatbox mask
 * also allows it, clears the Beast SP state, shows the NaviCust Beast Out dialog and advances
 * the state byte. the size of its last copy is stored only when the dialog runs. */
void trigger_beast_out_dialog(OverworldNPCObject *object, u32 *copied_size) {
    if (call_TestEventFlagFromImmediate_sub_8136F40(EVENT_EE >> 8, EVENT_EE & 0xFF)) {
        return;
    }

    /* Run the setup call, then count Beast Out uses */
    jump_table_dispatch(BEAST_OUT_SETUP_TABLE_INDEX, BEAST_OUT_SETUP_FIRST_ARG, BEAST_OUT_SETUP_SECOND_ARG);
    count_beast_out_uses(object);

    if (call_chatbox_mask_eFlags2009F38_sub_8136F40(CHATBOX_DIALOG_ALLOWED_MASK)) {
        return;
    }

    clear_beast_sp_state(object);
    NaviCustDialogResult dialog = run_navicust_dialog(BEAST_OUT_DIALOG_SCRIPT_beastSp_triggerBeastOutDialog_8136F40);
    *copied_size = dialog.copied_size;
    object->Flags = STATE_BEAST_OUT_DIALOG_SHOWN;
}

/* beastSp_triggerBeastOutDialog_8136F40(r5 = state record) */
Next beastSp_triggerBeastOutDialog_8136F40(void) {
    u32 object = R5;
    trigger_beast_out_dialog(G(OverworldNPCObject, R5), &R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── navicust_runOnceDialog ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);
u32 count_beast_out_uses(OverworldNPCObject *entry);
u32 chatbox_mask_eFlags(u32 flag_mask);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    NAVICUST_DIALOG_DISPATCH_X = 0x48,
    NAVICUST_DIALOG_DISPATCH_Y = 0x61,
    NAVICUST_DIALOG_BLOCKING_FLAG = 0x80,
    NAVICUST_BEAST_OUT_DIALOG_SCRIPT = 3,
    NAVICUST_STATE_AFTER_DIALOG = 0x14
};

/* Start the one-time Beast Out dialog when story progress and chatbox state allow it.
 * The tile base is written only when the dialog script is run. */
void navicust_runOnceDialog_body(OverworldNPCObject *navicust, u8 *menu_state, u32 *copied_size) {
    EventFlagByte story_flag = story_flag_test_from_immediate(0, EVENT_EE);
    if ((story_flag.value & story_flag.mask) == 0) {
        return;
    }

    jump_table_dispatch(0, NAVICUST_DIALOG_DISPATCH_X, NAVICUST_DIALOG_DISPATCH_Y);

    /* The count check also records the Beast Out milestone. */
    if (count_beast_out_uses(navicust) == 0) {
        return;
    }

    if (chatbox_mask_eFlags(NAVICUST_DIALOG_BLOCKING_FLAG) != 0) {
        return;
    }

    NaviCustDialogResult dialog = run_navicust_dialog(NAVICUST_BEAST_OUT_DIALOG_SCRIPT);
    *copied_size = dialog.copied_size;
    *menu_state = NAVICUST_STATE_AFTER_DIALOG;
}

Next navicust_runOnceDialog(void) {
    u32 held_r4 = R4, held_r6 = R6, held_r7 = R7;
    navicust_runOnceDialog_body(G(OverworldNPCObject, R5), G(u8, R5), &R2);
    R4 = held_r4;
    R6 = held_r6;
    R7 = held_r7;
    RETURN_TO_CALLER();
}

/* ── npc_holdTimerDuringChatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_npc_holdTimerDuringChatbox(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Mask for the chatbox event flag checked by this NPC's hold logic. */
#define CHATBOX_FLAG_MASK 0x80

/* State byte value the NPC is set to when its hold timer is cleared. */
#define NPC_STATE_RESET 0x18

/* While the chatbox is open (flag set), the NPC holds: its hold timer
 * (byte +4) is cleared and its state byte (byte +0) is reset. When the
 * chatbox is closed, nothing changes. */
void npc_hold_timer_during_chatbox(Rec_npc_hold_timer_during_chatbox_npc *npc) {
    /* Z clear means the flag is not set; leave the NPC alone. */
    if (!call_chatbox_mask_eFlags2009F38_npc_holdTimerDuringChatbox(CHATBOX_FLAG_MASK)) {
        return;
    }

    npc->unk_04 = 0;               /* clear hold timer */
    npc->unk_00 = NPC_STATE_RESET; /* reset state */
}

/* npc_holdTimerDuringChatbox: r5 = NPC base; no outputs; clobbers nz, r0, lr. */
Next npc_holdTimerDuringChatbox(void) {
    npc_hold_timer_during_chatbox(G(Rec_npc_hold_timer_during_chatbox_npc, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_runObjectDialogScript ── */
u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    /* Buttons let through while waiting for the trigger: Start, D-pad, R and L. */
    JOYPAD_MASK_START_DPAD_SHOULDERS = 0x3F8,
    DIALOG_TRIGGER_MASK_OFFSET = 0xA,
    SUBMENU_STEP_DIALOG = 4,
    /* Submenu cursor values that open a dialog */
    CURSOR_FIRST_SCRIPT = 1,
    CURSOR_FIRST_SCRIPT_ALT = 2,
    CURSOR_SECOND_SCRIPT = 3,
    /* Scripts in the NaviCust dialog text archive */
    FIRST_DIALOG_SCRIPT = 0xA,
    SECOND_DIALOG_SCRIPT = 0xB,
    OBJECT_STATE_AFTER_DIALOG = 0x1C,
    OBJECT_STATE_IDLE_SET = 0x20
};

/* Block the joypad, run the text script for script_id, then set the object's
 * dialog state.
 * Returns the size of its last copy. */
static u32 run_dialog_and_set_state(OverworldNPCObject *object, JoypadInputBlock *input, u32 script_id, u8 next_state) {
    update_joypad_state_battle_copyMaskedJoypadState_8137670(0, input);
    NaviCustDialogResult dialog = run_navicust_dialog(script_id);
    object->Flags = next_state;
    return dialog.copied_size;
}

/* Per-frame check for a navicust object's dialog. Returns the address or tile
 * base left behind by the last step that ran. */
u32 navicust_object_dialog_step(OverworldNPCObject *object, JoypadInputBlock *input, SubMenu *submenu) {
    update_joypad_state_battle_copyMaskedJoypadState_8137670(JOYPAD_MASK_START_DPAD_SHOULDERS, input);

    /* The trigger flag must be set. The flag test leaves its table address behind. */
    if (navicust_flag_match(0, DIALOG_TRIGGER_MASK_OFFSET, object) == 0) {
        return A_byte_813765C;
    }

    if (submenu->JumpOffset02 != SUBMENU_STEP_DIALOG) {
        return A_byte_813765C;
    }

    u16 cursor = submenu->CursorA;
    if (cursor == CURSOR_FIRST_SCRIPT || cursor == CURSOR_FIRST_SCRIPT_ALT) {
        return run_dialog_and_set_state(object, input, FIRST_DIALOG_SCRIPT, OBJECT_STATE_AFTER_DIALOG);
    }
    if (cursor == CURSOR_SECOND_SCRIPT) {
        return run_dialog_and_set_state(object, input, SECOND_DIALOG_SCRIPT, OBJECT_STATE_AFTER_DIALOG);
    }

    u32 joypad_block = update_joypad_state_battle_copyMaskedJoypadState_8137670(1, input);
    object->Flags = OBJECT_STATE_IDLE_SET;
    return joypad_block;
}

/* navicust_runObjectDialogScript: 08136FB8-08137018 THUMB */
Next navicust_runObjectDialogScript(void) {
    R2 = navicust_object_dialog_step(G(OverworldNPCObject, R5), G(JoypadInputBlock, R5), G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpSetState18WhenChatFlagClear_8137018 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_sub_8137018;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8137018 call_chatbox_mask_eFlags2009F38_sub_8137018(
    u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8137018){result, result == 0, (s32)result < 0};
}

enum {
    CHAT_FLAG_HOLDS_STATE = 0x80,      /* chatbox event flag that keeps the state from changing */
    STATE_AFTER_CHAT_FLAG_CLEAR = 0x18 /* state entered once that flag reads clear */
};

void update_chatbox_state(u8 *state) {
    call_chatbox_mask_eFlags2009F38_result_sub_8137018 chat_flag =
        call_chatbox_mask_eFlags2009F38_sub_8137018(CHAT_FLAG_HOLDS_STATE);

    if (!chat_flag.z) {
        return;
    }

    *state = STATE_AFTER_CHAT_FLAG_CLEAR;
}

Next battle_beastSpSetState18WhenChatFlagClear_8137018(void) {
    update_chatbox_state(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_tryPlacePieceOnBoard_8137028 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *run_ai_action_from_global_byte(u32 object_index);
u32 piece_violates_board(const u8 *shape, s32 boardX, s32 boardY);

u32 check_row_occupied(const u8 *grid, u32 column, u32 row);

u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

/* NaviCust placement record, layout as this function uses it. */

enum {
    SUBMENU_STEP_CONFIRM_PLACEMENT = 0x14,
    PLACEMENT_BUTTON_MASK = 0x3F8,
    PLACE_FLAG_TABLE_OFFSET = 0,
    PLACE_FLAG_MASK_OFFSET = 0xA,
    NAVICUST_BOARD_ID = 0x34,
    OUT_OF_BOARD_TEXT_SCRIPT = 0xD,
    EMPTY_CENTER_ROW_TEXT_SCRIPT = 0xC,
    PLACEMENT_REJECTED = 0x24,
    PLACEMENT_ACCEPTED = 0x28
};

/* Clears the masked joypad state and marks the placement as rejected. */
static void reject_navicust_placement(NaviCustPlacement *placement) {
    update_joypad_state_battle_copyMaskedJoypadState_8137670(0, (JoypadInputBlock *)placement);
    placement->Status = PLACEMENT_REJECTED;
}

/* Records the placed piece's position and marks the placement as done. */
static void accept_navicust_placement(NaviCustPlacement *placement, SubMenu *menu) {
    placement->PieceColumn = menu->PieceXOrCount;
    placement->PieceRow = menu->PieceY;
    update_joypad_state_battle_copyMaskedJoypadState_8137670(1, (JoypadInputBlock *)placement);
    placement->unk_0E = 0;
    placement->Status = PLACEMENT_ACCEPTED;
}

/* Checks whether the held piece can go on the NaviCust board, and either
 * records the placement or shows the matching rejection dialog. */
void confirm_navicust_piece_placement(NaviCustPlacement *placement, SubMenu *menu) {
    NaviCustDialogResult dialog;

    update_joypad_state_battle_copyMaskedJoypadState_8137670(PLACEMENT_BUTTON_MASK, (JoypadInputBlock *)placement);

    if (menu->JumpOffset02 != SUBMENU_STEP_CONFIRM_PLACEMENT) {
        return;
    }
    if (menu->YesNoCursor != 0) {
        return;
    }
    if (navicust_flag_match(PLACE_FLAG_TABLE_OFFSET, PLACE_FLAG_MASK_OFFSET, (OverworldNPCObject *)placement) == 0) {
        return;
    }

    if (piece_violates_board(run_ai_action_from_global_byte(NAVICUST_BOARD_ID), menu->PieceXOrCount, menu->PieceY) !=
        0) {
        /* Part of the piece falls outside the board. */
        dialog = run_navicust_dialog(OUT_OF_BOARD_TEXT_SCRIPT);
        reject_navicust_placement(placement);
        return;
    }

    if (check_row_occupied(run_ai_action_from_global_byte(NAVICUST_BOARD_ID), menu->PieceXOrCount, menu->PieceY) == 0) {
        /* The centre row of the grid has no occupied cell. */
        dialog = run_navicust_dialog(EMPTY_CENTER_ROW_TEXT_SCRIPT);
        reject_navicust_placement(placement);
        return;
    }

    accept_navicust_placement(placement, menu);
}

Next navicust_tryPlacePieceOnBoard_8137028(void) {
    confirm_navicust_piece_placement(G(NaviCustPlacement, R5), G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDialogWaitChatIdle_813709C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogWaitChatIdle_813709C;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogWaitChatIdle_813709C
call_chatbox_mask_eFlags2009F38_battleObject_beastSpDialogWaitChatIdle_813709C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogWaitChatIdle_813709C){result, result == 0,
                                                                                                   (s32)result < 0};
}

/* Beast SP dialog record, layout as this function uses it. */

enum {
    CHATBOX_BUSY_FLAG_battleObject_beastSpDialogWaitChatIdle_813709C =
        0x80,                              /* chatbox event flag: still showing the dialog */
    BEAST_SP_DIALOG_STATE_CHAT_DONE = 0x20 /* dialog step once the chatbox is free */
};

/* Wait for the chatbox to finish the beast special dialog. While it is busy, leave the dialog alone so
 * the caller retries on a later frame; once it is free, advance the dialog state. */
void beast_sp_dialog_wait_chat_idle(BeastSpDialogRecord *dialog) {
    call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogWaitChatIdle_813709C chat =
        call_chatbox_mask_eFlags2009F38_battleObject_beastSpDialogWaitChatIdle_813709C(
            CHATBOX_BUSY_FLAG_battleObject_beastSpDialogWaitChatIdle_813709C);

    if (!chat.z) {
        return;
    }

    dialog->State = BEAST_SP_DIALOG_STATE_CHAT_DONE;
}

Next battleObject_beastSpDialogWaitChatIdle_813709C(void) {
    beast_sp_dialog_wait_chat_idle(G(BeastSpDialogRecord, R5));
    RETURN_TO_CALLER();
}

/* ── beastOutDialogDelayStep ── */
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum { BEAST_OUT_DIALOG_DELAY_FRAMES = 20, BEAST_OUT_DIALOG_SCRIPT = 0xF, BEAST_OUT_STATE_AFTER_DIALOG = 0x2C };

/* Dialog-delay tick for the beast-out sequence. Each call advances the frame
 * counter; once the delay has passed, the NaviCust dialog script is started and
 * the state byte at the start of the record moves on. Returns the dialog's tile
 * base once it has started, else the passed-in value unchanged. */
u32 tick_beast_out_dialog_delay(Rec_tick_beast_out_dialog_delay_state *state, u32 copied_size) {
    u32 timer = state->unk_0E + 1;
    state->unk_0E = timer;
    if (timer < BEAST_OUT_DIALOG_DELAY_FRAMES) {
        return copied_size;
    }

    NaviCustDialogResult dialog = run_navicust_dialog(BEAST_OUT_DIALOG_SCRIPT);
    /* the state byte lies in the record type's leading gap */
    *(u8 *)state = BEAST_OUT_STATE_AFTER_DIALOG;
    return dialog.copied_size;
}

/* beastOutDialogDelayStep(r5 = state pointer, r2 = tile base) -> r2 */
Next beastOutDialogDelayStep(void) {
    R2 = tick_beast_out_dialog_delay(G(Rec_tick_beast_out_dialog_delay_state, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_writeState30IfFlag80Clear_81370C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_81370C4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum {
    /* chatbox event flag that, once set, stops the state byte from being written */
    CHATBOX_FLAG_BLOCKS_STATE_WRITE = 0x80,
    /* chatbox state byte stored while that flag is clear; the name gives only
     * this role, as what the state itself does is not known from this code */
    CHATBOX_STATE_WHILE_UNBLOCKED = 0x30,
};

/* Chatbox: set the state byte only while the blocking chatbox event flag
 * is clear; do nothing once it is set. */
void set_chatbox_state_unless_blocked(u8 *chatboxState) {
    /* Z is set when the masked flag bits are all zero (flag not set). */
    if (!call_chatbox_mask_eFlags2009F38_sub_81370C4(CHATBOX_FLAG_BLOCKS_STATE_WRITE)) {
        return; /* flag already set: leave the state alone */
    }

    *chatboxState = CHATBOX_STATE_WHILE_UNBLOCKED;
}

Next chatbox_writeState30IfFlag80Clear_81370C4(void) {
    set_chatbox_state_unless_blocked(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_checkEquipDialogs ── */
void clear_beast_sp_state(OverworldNPCObject *object);
u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);
u8 read_item_flag_byte(u32 flag_index, u32 slot);

/* layout as this function uses it: the record that holds the NaviCust menu state */

enum {
    CHECK_BUTTON_MASK = 0x3F8,    /* joypad mask applied before the checks */
    BEAST_DIALOG_BUTTON_MASK = 1, /* joypad mask for the Beast SP dialog */
    SETUP_FLAG_TABLE_OFFSET = 0,
    SETUP_FLAG_MASK_OFFSET = 0xA,
    WARNING_KIND_PROGRAM = 4, /* dialog chosen by the warning case */
    WARNING_KIND_ITEM = 8,    /* dialog gated by an item flag */
    PROGRAM_CASE_FIRST = 1,
    PROGRAM_CASE_SECOND = 2,
    FIRST_WARNING_TEXT_SCRIPT = 0x10,
    SECOND_WARNING_TEXT_SCRIPT = 0x11,
    ITEM_WARNING_TEXT_SCRIPT = 0x12,
    BEAST_WARNING_TEXT_SCRIPT = 0x14,
    MENU_STATE_WARNING_SHOWN = 0x34,
    MENU_STATE_BEAST_WARNING_SHOWN = 0x38,
    ITEM_FLAG_ROW_SIZE = 7 /* item flags per slot */
};

/* Show the NaviCust warning dialog that applies to the current part setup, then
 * update the menu state. Returns the leftover value of the last step taken. */
u32 check_navicust_equip_dialogs(NaviCustMenuRecord *record, SubMenu *menu) {
    JoypadInputBlock *inputBlock = (JoypadInputBlock *)record;
    OverworldNPCObject *flagRecord = (OverworldNPCObject *)record;
    NaviCustDialogResult dialog;
    u32 joypad;
    u8 kind;
    u16 programCase;

    joypad = update_joypad_state_battle_copyMaskedJoypadState_8137670(CHECK_BUTTON_MASK, inputBlock);

    /* Bail out if the menu's flag byte is set, or if the NaviCust flag is not set. */
    if (menu->YesNoCursor != 0) {
        return joypad;
    }
    if (navicust_flag_match(SETUP_FLAG_TABLE_OFFSET, SETUP_FLAG_MASK_OFFSET, flagRecord) == 0) {
        return A_byte_813765C;
    }

    kind = menu->JumpOffset02;
    if (kind == WARNING_KIND_PROGRAM) {
        programCase = menu->CursorA;
        if (programCase == PROGRAM_CASE_FIRST) {
            update_joypad_state_battle_copyMaskedJoypadState_8137670(0, inputBlock);
            dialog = run_navicust_dialog(FIRST_WARNING_TEXT_SCRIPT);
            record->MenuState = MENU_STATE_WARNING_SHOWN;
        } else if (programCase == PROGRAM_CASE_SECOND) {
            update_joypad_state_battle_copyMaskedJoypadState_8137670(0, inputBlock);
            dialog = run_navicust_dialog(SECOND_WARNING_TEXT_SCRIPT);
            record->MenuState = MENU_STATE_WARNING_SHOWN;
        } else {
            /* Beast SP case: show the dialog, then clear the Beast SP state. */
            update_joypad_state_battle_copyMaskedJoypadState_8137670(BEAST_DIALOG_BUTTON_MASK, inputBlock);
            dialog = run_navicust_dialog(BEAST_WARNING_TEXT_SCRIPT);
            clear_beast_sp_state(flagRecord);
            record->MenuState = MENU_STATE_BEAST_WARNING_SHOWN;
        }
        return dialog.copied_size;
    }

    if (kind != WARNING_KIND_ITEM) {
        return A_byte_813765C;
    }

    /* Item warning: show the dialog only if the item flag check passes. */
    if (read_item_flag_byte(menu->PieceXOrCount, menu->PieceY) == 0) {
        return ITEM_FLAG_ROW_SIZE;
    }
    run_navicust_dialog(ITEM_WARNING_TEXT_SCRIPT);
    record->MenuState = MENU_STATE_WARNING_SHOWN;
    return update_joypad_state_battle_copyMaskedJoypadState_8137670(0, inputBlock);
}

/* navicust_checkEquipDialogs: r5 = menu state record, r7 = submenu -> r2 */
Next navicust_checkEquipDialogs(void) {
    R2 = check_navicust_equip_dialogs(G(NaviCustMenuRecord, R5), G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDialogNextAfterChat_8137160 ── */
enum {
    CHATBOX_BUSY_FLAG = 0x80,      /* chatbox event flag: set while the chat is still up */
    DIALOG_STATE_AFTER_CHAT = 0x30 /* beast SP dialog step that follows the chat */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogNextAfterChat_8137160;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogNextAfterChat_8137160
call_chatbox_mask_eFlags2009F38_battleObject_beastSpDialogNextAfterChat_8137160(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogNextAfterChat_8137160){result, result == 0,
                                                                                                    (s32)result < 0};
}

/* battleObject_beastSpDialogNextAfterChat_8137160: 08137160-08137170 THUMB, bn6f asm36.s:15547
 *
 * Beast SP dialog step: once the chatbox is free, advance the dialog state.
 * While the chatbox is still busy, do nothing so the caller retries on a later
 * frame.
 */

void beast_sp_dialog_next_after_chat(u8 *dialog_state) {
    call_chatbox_mask_eFlags2009F38_result_battleObject_beastSpDialogNextAfterChat_8137160 chat =
        call_chatbox_mask_eFlags2009F38_battleObject_beastSpDialogNextAfterChat_8137160(CHATBOX_BUSY_FLAG);

    if (!chat.z) {
        return;
    }

    /* Chat finished: move on to the next dialog step. */
    *dialog_state = DIALOG_STATE_AFTER_CHAT;
}

Next battleObject_beastSpDialogNextAfterChat_8137160(void) {
    beast_sp_dialog_next_after_chat(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpRunNaviCustDialog15_8137170 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8137170(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);
u32 count_beast_out_uses(OverworldNPCObject *entry);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8137170(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    SETUP_FIRST_ARG = 0x40,
    SETUP_SECOND_ARG = 0x40,
    SETUP_TABLE_INDEX = 0,
    CHATBOX_BLOCKING_FLAG = 0x80,
    BEAST_OUT_DIALOG_SCRIPT_sub_8137170 = 0x15,
    /* a state value, not the object flag bits that share this number */
    STATE_AFTER_DIALOG = 0x3C
};

/* Shows the "Beast Out" navi-cust dialog and then sets the object's state byte, when every
 * gate passes: event flag EVENT_EE set, the Beast Out use count check nonzero, and the
 * chatbox flag mask clear. */
void navicust_beast_out_dialog(OverworldNPCObject *object, u32 *copied_size) {
    /* Gate 1: the event flag must be set. */
    bool flag_clear = call_TestEventFlagFromImmediate_sub_8137170(0, EVENT_EE);
    if (flag_clear) {
        return;
    }

    /* The table index stays behind as the tile base value unless the dialog replaces it. */
    *copied_size = SETUP_TABLE_INDEX;
    jump_table_dispatch(SETUP_TABLE_INDEX, SETUP_FIRST_ARG, SETUP_SECOND_ARG);

    /* Gate 2: the Beast Out use count check must pass. */
    if (count_beast_out_uses(object) == 0) {
        return;
    }

    /* Gate 3: the chatbox flag must be clear. */
    bool chatbox_clear = call_chatbox_mask_eFlags2009F38_sub_8137170(CHATBOX_BLOCKING_FLAG);
    if (!chatbox_clear) {
        return;
    }

    /* Show the dialog, then set the object's state byte. */
    NaviCustDialogResult dialog = run_navicust_dialog(BEAST_OUT_DIALOG_SCRIPT_sub_8137170);
    *copied_size = dialog.copied_size;
    object->Flags = STATE_AFTER_DIALOG;
}

/* battle_beastSpRunNaviCustDialog15_8137170(r2, r5 as on entry) -> r2; r4, r6 and r7 are kept */
Next battle_beastSpRunNaviCustDialog15_8137170(void) {
    u32 kept_r4 = R4;
    u32 kept_r6 = R6;
    u32 kept_r7 = R7;
    navicust_beast_out_dialog(G(OverworldNPCObject, R5), &R2);
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_store40IfFlag80Clear_81371A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_81371A0(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Chatbox eFlags bit that marks the chatbox as busy (0x80), and the value
 * stored into the caller's byte when that bit is clear. */
#define CHATBOX_EFLAG_BIT_80      0x80
#define CHATBOX_CLEAR_STORE_VALUE 0x40

/* Test chatbox eFlags bit 0x80; if that flag is clear, store 0x40 to the
 * byte at dest. Otherwise leave the byte alone. */
void store_40h_if_chatbox_flag_clear(u8 *dest) {
    bool chatbox_flag_clear = call_chatbox_mask_eFlags2009F38_sub_81371A0(CHATBOX_EFLAG_BIT_80);
    if (chatbox_flag_clear) {
        *dest = CHATBOX_CLEAR_STORE_VALUE;
    }
}

/* chatbox_store40IfFlag80Clear_81371A0(destination byte pointer in R5) -> nothing (flags and the scratch register are clobbered) */
Next chatbox_store40IfFlag80Clear_81371A0(void) {
    store_40h_if_chatbox_flag_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_finalizePieceDrop ── */
u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);
u8 *run_ai_action_from_global_byte(u32 object_index);
overlap_result check_piece_overlap(const u8 *footprint_row, u32 column, u32 row);
u32 piece_violates_board(const u8 *shape, s32 boardX, s32 boardY);
u32 check_row_occupied(const u8 *grid, u32 column, u32 row);

enum {
    DROP_BUTTONS = 0x3F8, /* the buttons that the piece follows */
    DROP_BUTTON_TEST = 0xA,
    DROP_SHAPE = 0x8C,
    DROP_SCRIPT_OVERLAPS = 0x17, /* the messages for a piece that may not stay there */
    DROP_SCRIPT_OFF_BOARD = 0x18,
    DROP_SCRIPT_ROW = 0x16,
    DROP_STEP_REFUSED = 0x44,
    DROP_STEP_PLACED = 0x48
};

/* One frame of holding a piece over the board of the Navi Customizer: once the button is pressed, either the piece stays
 * there or a message tells why it may not. */
void finalize_piece_drop(JoypadInputBlock *input, SubMenu *menu) {
    update_joypad_state_battle_copyMaskedJoypadState_8137670(DROP_BUTTONS, input);
    if (menu->YesNoCursor != 0 || navicust_flag_match(0, DROP_BUTTON_TEST, (OverworldNPCObject *)input) == 0) {
        return;
    }

    const u8 *shape = run_ai_action_from_global_byte(DROP_SHAPE);
    if (check_piece_overlap(shape, menu->PieceXOrCount, menu->PieceY).found != 0) {
        run_navicust_dialog(DROP_SCRIPT_OVERLAPS);
        input->Step = DROP_STEP_REFUSED;
        return;
    }
    u32 refused = 0;
    if (piece_violates_board(shape, menu->PieceXOrCount, menu->PieceY) != 0) {
        refused = DROP_SCRIPT_OFF_BOARD;
    } else if (check_row_occupied(shape, menu->PieceXOrCount, menu->PieceY) != 0) {
        refused = DROP_SCRIPT_ROW;
    }

    if (refused != 0) {
        run_navicust_dialog(refused);
        update_joypad_state_battle_copyMaskedJoypadState_8137670(0, input);
        input->Step = DROP_STEP_REFUSED;
    } else {
        update_joypad_state_battle_copyMaskedJoypadState_8137670(1, input);
        input->Unk_0E = 0;
        input->Step = DROP_STEP_PLACED;
    }
}

/* navicust_finalizePieceDrop(r5 = input block, r7 = menu) */
Next navicust_finalizePieceDrop(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    finalize_piece_drop(G(JoypadInputBlock, R5), G(SubMenu, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpDialogAwaitChatboxClearA_8137234 ── */
enum {
    CHATBOX_FLAG_AWAITED = 0x80,        /* chatbox event flag the dialog waits on to clear */
    DIALOG_STATE_CHATBOX_CLEARED = 0x40 /* Beast SP dialog state set once the flag is clear */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearA_8137234;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearA_8137234
call_chatbox_mask_eFlags2009F38_battle_beastSpDialogAwaitChatboxClearA_8137234(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearA_8137234){result, result == 0,
                                                                                                   (s32)result < 0};
}

/* Waits for the chatbox event flag to clear: while it is still set, nothing changes.
 * Once it is clear, advances the Beast SP dialog state byte. */
void await_chatbox_clear(u8 *dialog_state) {
    call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearA_8137234 mask =
        call_chatbox_mask_eFlags2009F38_battle_beastSpDialogAwaitChatboxClearA_8137234(CHATBOX_FLAG_AWAITED);

    if (!mask.z) {
        /* Flag still set: keep waiting. */
        return;
    }

    *dialog_state = DIALOG_STATE_CHATBOX_CLEARED;
}

Next battle_beastSpDialogAwaitChatboxClearA_8137234(void) {
    await_chatbox_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_delayedDialogTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    DIALOG_DELAY_FRAMES = 20,
    NAVICUST_DELAYED_DIALOG_SCRIPT = 0x19 /* script in the NaviCust dialog archive */
};

/* Advance the object's dialog delay counter. Once it reaches the delay,
 * open the NaviCust dialog and advance the state machine.
 * Returns the size of its last copy if the script ran, else the one passed in. */
u32 navicust_delayedDialogTimer_body(NaviCustDialogDelayRecord *obj, u32 copied_size) {
    /* The counter is a 16-bit field, but the comparison uses the sum before truncation. */
    u32 timer = obj->DelayTicks + 1;
    obj->DelayTicks = timer;
    if (timer < DIALOG_DELAY_FRAMES) {
        return copied_size;
    }

    NaviCustDialogResult dialog = run_navicust_dialog(NAVICUST_DELAYED_DIALOG_SCRIPT);
    obj->State = OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE | OBJECT_FLAG_UNK_40;

    return dialog.copied_size;
}

/* navicust_delayedDialogTimer: 08137244 (r5 = object, r2 passed through) */
Next navicust_delayedDialogTimer(void) {
    R2 = navicust_delayedDialogTimer_body(G(NaviCustDialogDelayRecord, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_setState50IfFlag80Clear_813725C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_sub_813725C(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

/* Constants for the chatbox state byte. */
enum {
    /* chatbox flag bit in eFlags2009F38: while it is set, the state byte is left alone */
    CHATBOX_STATE_LOCK_FLAG = 0x80,
    /* state code stored into the caller's object byte (meaning not named yet) */
    CHATBOX_STATE_CODE = 0x50,
};

/* If the chatbox lock flag is clear, write CHATBOX_STATE_CODE to the caller's state byte. */
void set_state_byte_if_flag_clear(u8 *state_byte) {
    u32 flag_bits = call_chatbox_mask_eFlags2009F38_sub_813725C(CHATBOX_STATE_LOCK_FLAG);
    if (flag_bits == 0) { /* flag not set -> bne not taken -> store runs */
        *state_byte = CHATBOX_STATE_CODE;
    }
}

/* chatbox_setState50IfFlag80Clear_813725C(r5 = target byte address) -> nothing (r1 preserved, r0/nz clobbered) */
Next chatbox_setState50IfFlag80Clear_813725C(void) {
    set_state_byte_if_flag_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_checkBeastSpState_813726C ── */
void clear_beast_sp_state(OverworldNPCObject *object);
/* generated wrapper: clearBeastSpState calls its typed function clear_beast_sp_state directly (C values, no guest registers) */
static inline void call_clearBeastSpState_sub_813726C(OverworldNPCObject *object) {
    clear_beast_sp_state(object);
}

u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);
u8 read_item_flag_byte(u32 flag_index, u32 slot);

/* Dialog IDs, menu steps and state bytes used by the beast/item check below.
 * The NaviCust test ID is the flag index passed to navicust_testFlag(0, id, ...). */
enum {
    JOYPAD_CHECK_BUTTON_MASK = 0x3F8,
    NAVICUST_TEST_FLAG_ID = 0x0A,
    MENU_STEP_BEAST_SP = 4,
    MENU_STEP_ITEM_CHECK = 8,
    ITEM_FLAG_ROW_LENGTH = 7,
    DIALOG_BEAST_SP_SETUP = 0x1C,
    DIALOG_BEAST_SP_DONE = 0x1A,
    DIALOG_ITEM_CHECK = 0x1B,
    STATE_BEAST_SP_SET = 0x58,
    STATE_DONE = 0x54,
};

/* Checks the battle object's NaviCust state and, if a condition holds, shows the
 * matching dialog and writes the next state byte to *state_ptr.
 * Returns the value the last lookup, dialog or joypad update leaves for the caller. */
u32 check_beast_sp_state(OverworldNPCObject *state_ptr, SubMenu *submenu) {
    /* Always runs first, whatever the object's state. */
    u32 leftover = update_joypad_state_battle_copyMaskedJoypadState_8137670(JOYPAD_CHECK_BUTTON_MASK,
                                                                            (JoypadInputBlock *)state_ptr);

    /* Bail out while the object's busy byte is set. */
    if (submenu->YesNoCursor != 0) {
        return leftover;
    }

    /* Bail out unless NaviCust flag NAVICUST_TEST_FLAG_ID is set. */
    u32 flag_match = navicust_flag_match(0, NAVICUST_TEST_FLAG_ID, state_ptr);
    leftover = A_byte_813765C; /* left behind by the flag test */
    if (flag_match == 0) {
        return leftover;
    }

    if (submenu->JumpOffset02 == MENU_STEP_BEAST_SP) {
        if (submenu->CursorA == 1) {
            /* Completed-beast path. */
            update_joypad_state_battle_copyMaskedJoypadState_8137670(0, (JoypadInputBlock *)state_ptr);
            NaviCustDialogResult dialog = run_navicust_dialog(DIALOG_BEAST_SP_DONE);
            leftover = dialog.copied_size;
            state_ptr->Flags = STATE_DONE;
        } else {
            /* Setup path: reset beast SP state, then mark the state byte. */
            update_joypad_state_battle_copyMaskedJoypadState_8137670(1, (JoypadInputBlock *)state_ptr);
            NaviCustDialogResult dialog = run_navicust_dialog(DIALOG_BEAST_SP_SETUP);
            leftover = dialog.copied_size;
            call_clearBeastSpState_sub_813726C(state_ptr);
            state_ptr->Flags = STATE_BEAST_SP_SET;
        }
    } else if (submenu->JumpOffset02 == MENU_STEP_ITEM_CHECK) {
        /* Item-check path: only proceeds if the item flag is set. */
        u8 item_flag = read_item_flag_byte(submenu->PieceXOrCount, submenu->PieceY);
        leftover = ITEM_FLAG_ROW_LENGTH; /* left behind by the item lookup */
        if (item_flag == 0) {
            return leftover;
        }
        NaviCustDialogResult dialog = run_navicust_dialog(DIALOG_ITEM_CHECK);
        state_ptr->Flags = STATE_DONE;
        leftover = update_joypad_state_battle_copyMaskedJoypadState_8137670(0, (JoypadInputBlock *)state_ptr);
    }
    return leftover;
}

/* battleObject_checkBeastSpState_813726C: 0813726C-081372E4 THUMB, bn6f asm36.s:15407
 * inputs: r5 (state pointer), r7 (battle object); output: r2 */
Next battleObject_checkBeastSpState_813726C(void) {
    R2 = check_beast_sp_state(G(OverworldNPCObject, R5), G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpDialogAwaitChatboxClearB_81372E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearB_81372E4;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearB_81372E4
call_chatbox_mask_eFlags2009F38_battle_beastSpDialogAwaitChatboxClearB_81372E4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearB_81372E4){result, result == 0,
                                                                                                   (s32)result < 0};
}

enum { CHATBOX_BUSY_FLAG_battle_beastSpDialogAwaitChatboxClearB_81372E4 = 0x80, BEAST_SP_DIALOG_STATE_DONE = 0x50 };

/* Wait for the chatbox to clear before completing the Beast SP dialog. */
void await_chatbox_clear_battle_beastSpDialogAwaitChatboxClearB_81372E4(u8 *dialogState) {
    call_chatbox_mask_eFlags2009F38_result_battle_beastSpDialogAwaitChatboxClearB_81372E4 mask =
        call_chatbox_mask_eFlags2009F38_battle_beastSpDialogAwaitChatboxClearB_81372E4(
            CHATBOX_BUSY_FLAG_battle_beastSpDialogAwaitChatboxClearB_81372E4);

    if (!mask.z) {
        return;
    }

    *dialogState = BEAST_SP_DIALOG_STATE_DONE;
}

Next battle_beastSpDialogAwaitChatboxClearB_81372E4(void) {
    await_chatbox_clear_battle_beastSpDialogAwaitChatboxClearB_81372E4(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpClearAndRunNaviCustDialog1D_81372F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_81372F4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);
u32 count_beast_out_uses(OverworldNPCObject *entry);
u32 chatbox_mask_eFlags(u32 flag_mask);
void clear_beast_sp_state(OverworldNPCObject *object);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    ICON_PIXELS_PER_CELL = 0x14,
    ICON_ORIGIN_X = 4,
    ICON_ORIGIN_Y = 0x1A,
    BEAST_ICON_TABLE_INDEX = 1,              /* which entry of the icon draw table to use */
    DIALOG_BLOCKING_CHATBOX_FLAGS = 0x80,    /* the dialog is skipped while this is set */
    BEAST_OUT_TEXT_SCRIPT_sub_81372F4 = 0x1D /* script in the NaviCust dialog archive */
};

/* Beast-out check on an object: if EVENT_EE is set, draw the icon at the object's grid cell.
 * If the Navi-cust beast-out count then reports nonzero and the blocking chatbox flag is
 * clear, clear the beast special state, run the NaviCust dialog, and set the object's flags.
 * the size of its last copy is stored only when the dialog runs. */
void update_beast_out_state(Rec_update_beast_out_state_object *object, u32 *copied_size) {
    bool flag_clear = call_TestEventFlagFromImmediate_sub_81372F4(0, EVENT_EE);
    if (flag_clear) {
        return;
    }

    /* Screen position derived from the object's grid cells */
    u32 x_pos = object->unk_05 * ICON_PIXELS_PER_CELL + ICON_ORIGIN_X;
    u32 y_pos = object->unk_06 * ICON_PIXELS_PER_CELL + ICON_ORIGIN_Y;

    jump_table_dispatch(BEAST_ICON_TABLE_INDEX, x_pos, y_pos);

    if (count_beast_out_uses((OverworldNPCObject *)object) == 0) { /* no beast-out uses */
        return;
    }

    if (chatbox_mask_eFlags(DIALOG_BLOCKING_CHATBOX_FLAGS) != 0) {
        return;
    }

    clear_beast_sp_state((OverworldNPCObject *)object);
    *copied_size = run_navicust_dialog(BEAST_OUT_TEXT_SCRIPT_sub_81372F4).copied_size;
    ((ObjectHeader *)object)->Flags = OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE |
                                      OBJECT_FLAG_UPDATE_DURING_TIMESTOP | OBJECT_FLAG_UNK_40;
}

/* battle_beastSpClearAndRunNaviCustDialog1D_81372F4(r5 = object) -> r2 from the dialog when it runs; r4 r6 r7 r10 unchanged */
Next battle_beastSpClearAndRunNaviCustDialog1D_81372F4(void) {
    update_beast_out_state(G(Rec_update_beast_out_state_object, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpTryShowNaviCustDialog1E_8137334 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);
u32 count_beast_out_uses(OverworldNPCObject *entry);
u32 chatbox_mask_eFlags(u32 flag_mask);
void clear_beast_sp_state(OverworldNPCObject *object);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    /* Event flag EE (EVENT_EE), passed as a group and a flag id. */
    EVENT_EE_GROUP = 0,
    EVENT_EE_ID = 0xEE,

    /* Arguments of the Beast Out setup call. */
    BEAST_SETUP_TABLE_INDEX = 0,
    BEAST_SETUP_FIRST_ARG = 0x48,
    BEAST_SETUP_SECOND_ARG = 0x52,

    CHATBOX_MASK_BEAST = 0x80,
    BEAST_DIALOG_SCRIPT = 0x1E,
    BEAST_STATE_DONE = 0x60
};

/* Show the Beast Out dialog if the event flag is set, the Beast Out count is
 * nonzero and the chatbox mask is clear, then mark the Beast Out state as done.
 * The object and the state byte are the same record. When the dialog is run,
 * the size of its last copy is stored in copied_size; otherwise that is left alone. */
void beast_out_dialog_check(OverworldNPCObject *object, u8 *beast_state, u32 *copied_size) {
    EventFlagByte event = story_flag_test_from_immediate(EVENT_EE_GROUP, EVENT_EE_ID);

    /* Stop unless the event flag is set. */
    if ((event.value & event.mask) == 0) {
        return;
    }

    jump_table_dispatch(BEAST_SETUP_TABLE_INDEX, BEAST_SETUP_FIRST_ARG, BEAST_SETUP_SECOND_ARG);

    /* Stop unless at least one Beast Out use is counted. */
    if (count_beast_out_uses(object) == 0) {
        return;
    }

    /* Stop if the chatbox mask is set. */
    if (chatbox_mask_eFlags(CHATBOX_MASK_BEAST) != 0) {
        return;
    }

    clear_beast_sp_state(object);
    *copied_size = run_navicust_dialog(BEAST_DIALOG_SCRIPT).copied_size;
    *beast_state = BEAST_STATE_DONE;
}

/* battle_beastSpTryShowNaviCustDialog1E_8137334: takes the Beast Out state address and leaves it in place */
Next battle_beastSpTryShowNaviCustDialog1E_8137334(void) {
    u32 state_address = R5;
    beast_out_dialog_check(G(OverworldNPCObject, state_address), G(u8, state_address), &R2);
    R5 = state_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_resetCounterIfFlag80Clear_8137368 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8137368(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum {
    CHATBOX_FLAG_HOLD_COUNTER = 0x80, /* while set, the counter is not reset */
    CHATBOX_COUNTER_RESET_VALUE = 100
};

/* Reset the chatbox byte counter unless the hold flag is set.
 * Callers use no outputs. */
void reset_counter_if_flag_clear(u8 *counter) {
    bool test = call_chatbox_mask_eFlags2009F38_sub_8137368(CHATBOX_FLAG_HOLD_COUNTER);

    if (test) { /* flag clear */
        *counter = CHATBOX_COUNTER_RESET_VALUE;
    }
}

Next chatbox_resetCounterIfFlag80Clear_8137368(void) {
    reset_counter_if_flag_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_checkPiecePlacement ── */
u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);
u8 *run_ai_action_from_global_byte(u32 object_index);
overlap_result check_piece_overlap(const u8 *footprint_row, u32 column, u32 row);
u32 piece_violates_board(const u8 *shape, s32 boardX, s32 boardY);
u32 check_row_occupied(const u8 *grid, u32 column, u32 row);
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

enum {
    PLACE_BUTTONS = 0x3F8, /* the buttons that the piece follows */
    PLACE_BUTTON_TEST = 0xA,
    PLACE_SHAPE = 0x90,
    PLACE_SCRIPT_OVERLAPS = 0x20, /* the messages for a piece that may not stay there */
    PLACE_SCRIPT_OFF_BOARD = 0x22,
    PLACE_SCRIPT_ROW = 0x1F,
    PLACE_SCRIPT_TOUCHES = 0x21,
    LONELY_PROGRAM = 0x34, /* the program that nothing may touch */
    PLACE_STEP_REFUSED = 0x68,
    PLACE_STEP_PLACED = 0x6C
};

/* Would the piece touch the program LONELY_PROGRAM if it moved by one place? */
static bool touches_lonely_program(const u8 *shape, const SubMenu *menu, s32 dx, s32 dy) {
    overlap_result overlap = check_piece_overlap(shape, menu->PieceXOrCount + dx, menu->PieceY + dy);

    return overlap.found != 0 &&
           *(const u16 *)toolkit_unk2004190_entry_ptr(overlap.occupant_or_board_x - 1).entry_ptr == LONELY_PROGRAM;
}

/* The message for a piece that may not stay where it is, or 0. */
static u32 piece_refusal(const SubMenu *menu) {
    const u8 *shape = run_ai_action_from_global_byte(PLACE_SHAPE);

    if (check_piece_overlap(shape, menu->PieceXOrCount, menu->PieceY).found != 0) {
        return PLACE_SCRIPT_OVERLAPS;
    }
    if (piece_violates_board(shape, menu->PieceXOrCount, menu->PieceY) != 0) {
        return PLACE_SCRIPT_OFF_BOARD;
    }
    if (check_row_occupied(shape, menu->PieceXOrCount, menu->PieceY) != 0) {
        return PLACE_SCRIPT_ROW;
    }
    if (touches_lonely_program(shape, menu, -1, 0) || touches_lonely_program(shape, menu, 1, 0) ||
        touches_lonely_program(shape, menu, 0, -1) || touches_lonely_program(shape, menu, 0, 1)) {
        return PLACE_SCRIPT_TOUCHES;
    }
    return 0;
}

/* One frame of holding a piece over the board, as in finalize_piece_drop, but with the one more rule of LONELY_PROGRAM. */
void check_piece_placement(JoypadInputBlock *input, SubMenu *menu) {
    update_joypad_state_battle_copyMaskedJoypadState_8137670(PLACE_BUTTONS, input);
    if (menu->YesNoCursor != 0 || navicust_flag_match(0, PLACE_BUTTON_TEST, (OverworldNPCObject *)input) == 0) {
        return;
    }

    u32 refused = piece_refusal(menu);
    if (refused != 0) {
        run_navicust_dialog(refused);
        update_joypad_state_battle_copyMaskedJoypadState_8137670(0, input);
        input->Step = PLACE_STEP_REFUSED;
    } else {
        update_joypad_state_battle_copyMaskedJoypadState_8137670(1, input);
        input->Unk_0E = 0;
        input->Step = PLACE_STEP_PLACED;
    }
}

/* navicust_checkPiecePlacement(r5 = input block, r7 = menu) */
Next navicust_checkPiecePlacement(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    check_piece_placement(G(JoypadInputBlock, R5), G(SubMenu, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpWaitChatboxFreeStep_813749C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battle_beastSpWaitChatboxFreeStep_813749C;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_beastSpWaitChatboxFreeStep_813749C
call_chatbox_mask_eFlags2009F38_battle_beastSpWaitChatboxFreeStep_813749C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_beastSpWaitChatboxFreeStep_813749C){result, result == 0,
                                                                                              (s32)result < 0};
}

enum { CHATBOX_BUSY_MASK = 0x80, BEAST_SP_STATE_CHATBOX_FREE = 0x64 };

/* Beast SP state layout as this step uses it. */

/* Advance Beast SP once the chatbox is free. */
void battle_beast_sp_wait_chatbox_free_step(BeastSpState *beast) {
    call_chatbox_mask_eFlags2009F38_result_battle_beastSpWaitChatboxFreeStep_813749C mask =
        call_chatbox_mask_eFlags2009F38_battle_beastSpWaitChatboxFreeStep_813749C(CHATBOX_BUSY_MASK);

    if (!mask.z) {
        return;
    }

    beast->State = BEAST_SP_STATE_CHATBOX_FREE;
}

Next battle_beastSpWaitChatboxFreeStep_813749C(void) {
    battle_beast_sp_wait_chatbox_free_step(G(BeastSpState, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_counterThenShowDialog ── */
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

/* NaviCust dialog counter: after enough calls, show the dialog and mark the object as done. */
enum {
    NAVICUST_DIALOG_THRESHOLD = 20, /* frames counted before the dialog is shown */
    NAVICUST_DIALOG_SCRIPT = 0x23,  /* script index in the NaviCust dialog text archive */
    NAVICUST_DONE_STATE = 0x70      /* object state byte once the dialog has been shown */
};

/* Increment the counter. Once it reaches the threshold, run the NaviCust
 * dialog script and mark the object as done.
 * Returns the size of its last copy, or `copied_size` unchanged when no dialog is shown. */
u32 navicust_counter_then_show_dialog(NaviCustDialogDelayRecord *obj, u32 copied_size) {
    u32 counter = obj->DelayTicks + 1;
    obj->DelayTicks = counter;

    if (counter < NAVICUST_DIALOG_THRESHOLD) {
        return copied_size;
    }

    NaviCustDialogResult dialog = run_navicust_dialog(NAVICUST_DIALOG_SCRIPT);
    obj->State = NAVICUST_DONE_STATE;
    return dialog.copied_size;
}

/* r5 = object pointer. Output r2 comes from the dialog, or stays unchanged when no dialog is shown. */
Next navicust_counterThenShowDialog(void) {
    R2 = navicust_counter_then_show_dialog(G(NaviCustDialogDelayRecord, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_store74IfFlag80Clear_81374C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_81374C4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum {
    CHATBOX_FLAG_BLOCKS_STORE = 0x80, /* chatbox event flag that suppresses the write */
    CHATBOX_UNFLAGGED_BYTE = 0x74     /* byte written while that flag is clear */
};

/* Write the chatbox byte to the caller's destination, unless the blocking chatbox flag is set. */
void check_chatbox_flag_and_store(u8 *dest) {
    /* the flag test sets Z when the tested flag is clear */
    if (call_chatbox_mask_eFlags2009F38_sub_81374C4(CHATBOX_FLAG_BLOCKS_STORE)) {
        *dest = CHATBOX_UNFLAGGED_BYTE;
    }
}

Next chatbox_store74IfFlag80Clear_81374C4(void) {
    check_chatbox_flag_and_store(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_dialogStateHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock);
/* generated wrapper: battle_copyMaskedJoypadState_8137670 calls its typed function update_joypad_state_battle_copyMaskedJoypadState_8137670 directly (C values, no guest registers) */
static inline u32 call_sub_8137670_navicust_dialogStateHandler(u32 buttonMask, OverworldNPCObject *inputBlock) {
    return update_joypad_state_battle_copyMaskedJoypadState_8137670(buttonMask, (JoypadInputBlock *)inputBlock);
}

u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
typedef struct {
    u32 value;
    bool z;
} call_navicust_testFlag_result_navicust_dialogStateHandler;
/* generated wrapper: navicust_testFlag calls its typed function navicust_flag_match directly (C values, no guest registers) */
static inline call_navicust_testFlag_result_navicust_dialogStateHandler
call_navicust_testFlag_navicust_dialogStateHandler(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase) {
    u32 result = navicust_flag_match(tableOffset, maskOffset, maskBase);
    return (call_navicust_testFlag_result_navicust_dialogStateHandler){A_byte_813765C, result == 0};
}

u8 read_item_flag_byte(u32 flag_index, u32 slot);
typedef struct {
    u32 value;
    bool z;
} call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler;
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler
call_battle_checkItemFlagFor_813B9B4_navicust_dialogStateHandler(u32 flag_index, u32 slot) {
    u8 result = read_item_flag_byte(flag_index, slot);
    return (call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler){7, result == 0};
}

NaviCustDialogResult run_navicust_dialog(u32 script_idx);

/* navicust_dialogStateHandler: 081374D4-08137528 THUMB
 * Per-frame check for the Navi Cust dialog triggers. Looks at the submenu
 * state and writes a dialog-state byte into the input block.
 */

enum {
    /* joypad button masks: everything except A, B and Select; the A button alone */
    NAVICUST_BUTTONS_START_DPAD_SHOULDERS = 0x3F8,
    NAVICUST_BUTTON_A = 1,
    /* where the trigger test finds its flag halfword in the input block */
    NAVICUST_TRIGGER_FLAGS_OFFSET = 0xA,
    /* submenu steps that raise a dialog */
    NAVICUST_STEP_FIRST_DIALOG = 4,
    NAVICUST_STEP_ITEM_DIALOG = 8,
    /* dialog-state values: not object header flags, so bn6f's flag bit names do not apply */
    NAVICUST_DIALOG_STATE_FIRST = 0x7C,
    NAVICUST_DIALOG_STATE_ITEM = 0x78,
    NAVICUST_ITEM_TEXT_SCRIPT = 0x24
};

/* Returns the result of the last check or joypad refresh made on the path taken. */
u32 navicust_dialogStep(SubMenu *state, OverworldNPCObject *inputBlock) {
    /* Always refresh the joypad state first. */
    u32 lastCallResult =
        call_sub_8137670_navicust_dialogStateHandler(NAVICUST_BUTTONS_START_DPAD_SHOULDERS, inputBlock);

    /* Bail out while the submenu's busy byte is set. */
    if (state->YesNoCursor != 0) {
        return lastCallResult;
    }

    /* Bail out unless the trigger flag is set. */
    call_navicust_testFlag_result_navicust_dialogStateHandler trigger =
        call_navicust_testFlag_navicust_dialogStateHandler(0, NAVICUST_TRIGGER_FLAGS_OFFSET, inputBlock);
    lastCallResult = trigger.value;
    if (trigger.z) {
        return lastCallResult;
    }

    /* First dialog step: refresh with A only, set the dialog state, done. */
    if (state->JumpOffset02 == NAVICUST_STEP_FIRST_DIALOG) {
        lastCallResult = call_sub_8137670_navicust_dialogStateHandler(NAVICUST_BUTTON_A, inputBlock);
        inputBlock->Flags = NAVICUST_DIALOG_STATE_FIRST;
        return lastCallResult;
    }

    if (state->JumpOffset02 != NAVICUST_STEP_ITEM_DIALOG) {
        return lastCallResult;
    }

    /* Item dialog step: exit if the selected item's flag is not set. */
    call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler item =
        call_battle_checkItemFlagFor_813B9B4_navicust_dialogStateHandler(state->PieceXOrCount, state->PieceY);
    lastCallResult = item.value;
    if (item.z) {
        return lastCallResult;
    }

    /* Run the item text script, then set the dialog state and refresh the joypad state. */
    run_navicust_dialog(NAVICUST_ITEM_TEXT_SCRIPT);
    inputBlock->Flags = NAVICUST_DIALOG_STATE_ITEM;
    return call_sub_8137670_navicust_dialogStateHandler(0, inputBlock);
}

Next navicust_dialogStateHandler(void) {
    R2 = navicust_dialogStep(G(SubMenu, R7), G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_handleEventFlag80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_chatbox_handleEventFlag80;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_handleEventFlag80
call_chatbox_mask_eFlags2009F38_chatbox_handleEventFlag80(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_handleEventFlag80){result, result == 0, (s32)result < 0};
}

/* chatbox_handleEventFlag80: 08137528-08137538 THUMB, bn6f asm36.s:16108
 *
 * Tests event flag 0x80. If the flag is still set, the mask result is returned
 * unchanged. If it is clear, the chatbox state byte at the pointer is set to
 * CHATBOX_STATE_CLOSED and that value is returned.
 */

#define EVENT_FLAG_80        0x80
#define CHATBOX_STATE_CLOSED 0x74

void handle_event_flag80(u8 *chatboxState) {
    call_chatbox_mask_eFlags2009F38_result_chatbox_handleEventFlag80 mask =
        call_chatbox_mask_eFlags2009F38_chatbox_handleEventFlag80(EVENT_FLAG_80);

    if (!mask.z) {
        /* Flag still set: return the mask result. */
        return;
    }

    /* Flag clear: store the closed state. */
    *chatboxState = CHATBOX_STATE_CLOSED;
}

Next chatbox_handleEventFlag80(void) {
    handle_event_flag80(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpCheckPair2C30SetState80_8137538 ── */
/* Values the record's two jump-offset bytes must hold for the entity to be reset. */
enum {
    RECORD_JUMP_OFFSET02_MATCH = 0x2C,
    RECORD_JUMP_OFFSET03_MATCH = 0x30,
    ENTITY_STATE_MATCHED = 0x80,
};

/* battle_beastSpCheckPair2C30SetState80_8137538: if the record at r7 has 0x2C at +2 and 0x30 at +3, clear the
 * halfword at entity+0xE and set the entity's state byte to 0x80.
 * Otherwise nothing changes. Flags and r0 are clobbered and not returned. */
void reset_matched_entity(Rec_reset_matched_entity_entity *entity, SubMenu *record) {
    if (record->JumpOffset02 != RECORD_JUMP_OFFSET02_MATCH) {
        return;
    }
    if (record->JumpOffset03 != RECORD_JUMP_OFFSET03_MATCH) {
        return;
    }
    entity->unk_0E = 0;
    entity->unk_00 = ENTITY_STATE_MATCHED;
}

/* battle_beastSpCheckPair2C30SetState80_8137538(r5 = entity, r7 = record) */
Next battle_beastSpCheckPair2C30SetState80_8137538(void) {
    reset_matched_entity(G(Rec_reset_matched_entity_entity, R5), G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── navicust_dialogDelayTick ── */
void clear_beast_sp_state(OverworldNPCObject *object);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    DIALOG_DELAY_TICK_LIMIT = 0x3C, /* frames to wait before the dialog script runs */
    NAVICUST_DELAYED_DIALOG_SCRIPT_navicust_dialogDelayTick =
        0x25,                /* NaviCust dialog text script run after the delay */
    DIALOG_STATE_DONE = 0x84 /* state the object switches to after the script starts */
};

/* Advance the dialog's delay counter. Once it reaches the limit, clear the
 * beast special-attack state, start the dialog script and mark the object done.
 * Returns the size of the script's last copy, or the passed-in value while still waiting. */
u32 tick_navicust_dialog_delay(NaviCustDialogDelayRecord *dialog, u32 copied_size) {
    u32 ticks = dialog->DelayTicks + 1;
    dialog->DelayTicks = ticks;
    if (ticks < DIALOG_DELAY_TICK_LIMIT) {
        return copied_size;
    }
    clear_beast_sp_state((OverworldNPCObject *)dialog);
    copied_size = run_navicust_dialog(NAVICUST_DELAYED_DIALOG_SCRIPT_navicust_dialogDelayTick).copied_size;
    dialog->State = DIALOG_STATE_DONE;
    return copied_size;
}

Next navicust_dialogDelayTick(void) {
    R2 = tick_navicust_dialog_delay(G(NaviCustDialogDelayRecord, R5), R2);
    RETURN_TO_CALLER();
}

/* ── navicust_queueBeastOutDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_navicust_queueBeastOutDialog(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 count_beast_out_uses(OverworldNPCObject *entry);
/* generated wrapper: navicust_countBeastOutUses calls its typed function count_beast_out_uses directly (C values, no guest registers) */
static inline bool call_navicust_countBeastOutUses_navicust_queueBeastOutDialog(OverworldNPCObject *entry) {
    u32 result = count_beast_out_uses(entry);
    return result == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_navicust_queueBeastOutDialog(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void jump_table_dispatch(u32 table_index, u32 entry_r0, u32 entry_r1);
NaviCustDialogResult run_navicust_dialog(u32 script_idx);

enum {
    BEAST_OUT_DIALOG_EVENT_HIGH = 0,
    BEAST_OUT_DIALOG_EVENT_LOW = 0xEE,
    BEAST_OUT_ICON_TABLE_INDEX = 0,
    BEAST_OUT_ICON_X = 0x3C,
    BEAST_OUT_ICON_Y = 0x20,
    CHATBOX_DIALOG_GATE_FLAG = 8,
    BEAST_OUT_TEXT_SCRIPT = 0x26
};

/* navicust_queueBeastOutDialog: show the Beast Out dialog when its event flag
 * is set, Beast Out still has uses left, and the chatbox gate flag is set.
 * Then sets the dialog marker on the navi state. the size of its last copy is
 * stored only when the dialog runs. */
void queue_beast_out_dialog(OverworldNPCObject *navi_state, u32 *copied_size) {
    NaviCustDialogResult dialog;

    /* The event flag is clear. */
    if (call_TestEventFlagFromImmediate_navicust_queueBeastOutDialog(BEAST_OUT_DIALOG_EVENT_HIGH,
                                                                     BEAST_OUT_DIALOG_EVENT_LOW)) {
        return;
    }

    jump_table_dispatch(BEAST_OUT_ICON_TABLE_INDEX, BEAST_OUT_ICON_X, BEAST_OUT_ICON_Y);

    /* No Beast Out uses left. */
    if (call_navicust_countBeastOutUses_navicust_queueBeastOutDialog(navi_state)) {
        return;
    }

    /* The chatbox gate flag is not set. */
    if (call_chatbox_mask_eFlags2009F38_navicust_queueBeastOutDialog(CHATBOX_DIALOG_GATE_FLAG)) {
        return;
    }

    /* Run the Beast Out text script, then mark the dialog as queued. */
    dialog = run_navicust_dialog(BEAST_OUT_TEXT_SCRIPT);
    *copied_size = dialog.copied_size;
    navi_state->Flags = OBJECT_FLAG_STOP_SPRITE_UPDATE | OBJECT_FLAG_UNK_80;
}

Next navicust_queueBeastOutDialog(void) {
    /* Save the return address first: the calls above overwrite LR. */
    u32 return_addr = LR;
    u32 object = R5;
    queue_beast_out_dialog(G(OverworldNPCObject, R5), &R2);
    R5 = object;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_queueCmd8C_ifFlag80Clear_813759C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_813759C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Bit of the chatbox event flag word that, when set, blocks the command queue. */
enum { CHATBOX_EVENT_FLAG_CMD8C_GATE = 0x80 };

/* Textbox command byte queued when the gate flag is clear (ID, no name yet). */
enum { CHATBOX_CMD_QUEUED = 0x8C };

/* If the gate flag is clear, write the textbox command to the byte at cmd_slot.
 * Does nothing otherwise. */
void queue_cmd8C_if_flag80_clear(u8 *cmd_slot) {
    /* chatbox_mask_eFlags2009F38: Z clear when the flag is set */
    if (call_chatbox_mask_eFlags2009F38_sub_813759C(CHATBOX_EVENT_FLAG_CMD8C_GATE)) {
        *cmd_slot = CHATBOX_CMD_QUEUED;
    }
}

/* chatbox_queueCmd8C_ifFlag80Clear_813759C(r5 = destination byte pointer) */
Next chatbox_queueCmd8C_ifFlag80Clear_813759C(void) {
    queue_cmd8C_if_flag80_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDialogInjectKeyStep_81375AC ── */
Joypad *force_keys_on(u16 keyMask);

enum {
    OW_ENTRY_KIND_TRIGGER = 0x2C,    /* kind of the trigger entry */
    OW_ENTRY_SUBKIND_TRIGGER = 0x30, /* subkind of the trigger entry */
    OW_FORCED_KEY_MASK = 1           /* keys injected into the joypad state */
};

/* If the entry is the trigger entry, force the overworld key state
 * and write the marker flags to the state object. Otherwise do nothing.
 * Returns the joypad address left by the key injection, else the value passed in. */
u32 force_key_for_trigger(BattleObject *stateObj, BattleObject *entry, u32 joypadAddress) {
    if (entry->Type != OW_ENTRY_KIND_TRIGGER) {
        return joypadAddress;
    }
    if (entry->ListIndex != OW_ENTRY_SUBKIND_TRIGGER) {
        return joypadAddress;
    }
    joypadAddress = (uintptr_t)force_keys_on(OW_FORCED_KEY_MASK);
    stateObj->Flags = (OBJECT_FLAG_UPDATE_DURING_TIMESTOP | OBJECT_FLAG_UNK_80);
    return joypadAddress;
}

/* battleObject_beastSpDialogInjectKeyStep_81375AC(r5 = state object, r7 = entry) -> r2 */
Next battleObject_beastSpDialogInjectKeyStep_81375AC(void) {
    R2 = force_key_for_trigger(G(BattleObject, R5), G(BattleObject, R7), R2);
    RETURN_TO_CALLER();
}

/* ── battle_rewriteByteAtR5_81375CC ── */
/* Re-store the byte at the patch site unchanged.
 *
 * The original loads the byte, adds 0 and stores it back, so the value never
 * changes. The flags from the add are discarded and no caller uses them.
 * It is most likely a breakpoint/patch site kept as a plain memory round-trip.
 * The pointer is volatile so the load and the store are both kept.
 */
void rewrite_patch_site_byte(volatile u8 *patch_site) {
    u8 value = *patch_site;
    *patch_site = value;
}

/* battle_rewriteByteAtR5_81375CC(patch site address in r5) -> nothing (r0 and flags clobbered) */
Next battle_rewriteByteAtR5_81375CC(void) {
    rewrite_patch_site_byte(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── clearBeastSpState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_clearBeastSpState(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* clearBeastSpState: 081375D8-081375F4 THUMB, bn6f asm36.s:15917
 * Resets the two beast SP state bytes (+2, +3) of the object in r5,
 * then clears event flags EVENT_EE and EVENT_EF.
 * inputs: r5 (object pointer); outputs: none. */
void clear_beast_sp_state(OverworldNPCObject *object) {
    object->SpriteOffset = 0;
    object->ListIndex = 0;
    call_ClearEventFlagFromImmediate_clearBeastSpState(0, EVENT_EE);
    call_ClearEventFlagFromImmediate_clearBeastSpState(0, EVENT_EF);
}

Next clearBeastSpState(void) {
    clear_beast_sp_state(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_call8001048WithTableWord_81375F4 ── */
void draw_blinking_sprite(u32 x, u32 attrLow, u32 attrExtra, u32 baseTile, u32 packedPosition, u32 beep);

enum {
    SPRITE_BASE_TILE = 0x2E40,  /* tile attribute of the blinking sprite */
    SPRITE_PACKED_POSITION = 2, /* position argument this caller uses */
    SPRITE_BEEPS = 1
};

/* Table entry selected by index: 0x40000000 for entry 0, 0x50000000 for entry 1. */
static u32 select_handler_arg(u32 table_index) {
    return byte_813760C[table_index];
}

/* Draw the blinking sprite at the given coordinates, with the extra attribute
 * bits selected by table_index. */
void jump_table_dispatch(u32 table_index, u32 x, u32 y) {
    draw_blinking_sprite(x, y, select_handler_arg(table_index), SPRITE_BASE_TILE, SPRITE_PACKED_POSITION, SPRITE_BEEPS);
}

/* navicust_call8001048WithTableWord_81375F4: draws the blinking sprite at the given
 * coordinates; the third argument is an index into the table at byte_813760C. */
Next navicust_call8001048WithTableWord_81375F4(void) {
    jump_table_dispatch(R2, R0, R1);
    RETURN_TO_CALLER();
}

/* ── navicust_countBeastOutUses ── */
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    BEAST_OUT_FLAG_TABLE_OFFSET = 2,    /* which flag halfword navicust_testFlag reads */
    BEAST_OUT_FLAG_MASK_OFFSET = 8,     /* which bit mask it tests against */
    BEAST_OUT_FLAGGED_USE_LIMIT = 0x20, /* cap threshold while the flag bit matches */
    BEAST_OUT_USE_MAX = 0x4F            /* highest value the counter keeps */
};

/* navicust_countBeastOutUses: 08137618-08137648 THUMB, bn6f asm36.s:15958
 *
 * Bumps the Beast Out use counter of the given entry. The counter is capped at
 * BEAST_OUT_USE_MAX and the EVENT_EF flag is set when the cap is applied. That happens
 * when the NaviCust flag bit matches and the count is at least
 * BEAST_OUT_FLAGGED_USE_LIMIT, or when the count is above BEAST_OUT_USE_MAX.
 * Returns 1 if the cap was applied, else 0.
 */
u32 count_beast_out_uses(OverworldNPCObject *entry) {
    u32 capped = 0;
    u32 uses = entry->ListIndex + 1;

    u32 flag_match = navicust_flag_match(BEAST_OUT_FLAG_TABLE_OFFSET, BEAST_OUT_FLAG_MASK_OFFSET, entry);

    if (flag_match != 0 && uses >= BEAST_OUT_FLAGGED_USE_LIMIT) {
        capped = 1;
    } else if (uses > BEAST_OUT_USE_MAX) {
        capped = 1;
    }

    if (capped) {
        uses = BEAST_OUT_USE_MAX;
        story_flag_set_from_immediate(0, EVENT_EF);
    }

    entry->ListIndex = uses;
    return capped;
}

Next navicust_countBeastOutUses(void) {
    u32 capped = count_beast_out_uses(G(OverworldNPCObject, R5));
    R2 = A_byte_813765C; /* left behind by the flag test */
    SET_FLAGS_NZ(capped);
    RETURN_TO_CALLER();
}

/* ── navicust_testFlag ── */
/* Test the selected NaviCust flag bits against the state's flag halfword. */
u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, OverworldNPCObject *maskBase) {
    u16 flagWord = byte_813765C[tableOffset / sizeof(*byte_813765C)];
    const u8 *stateBytes = (const u8 *)maskBase;
    u16 mask;

    __builtin_memcpy(&mask, &stateBytes[maskOffset], sizeof(mask));
    return flagWord & mask;
}

/* Set Z when none of the selected flag bits are set. */
Next navicust_testFlag(void) {
    u32 match = navicust_flag_match(R0, R1, G(OverworldNPCObject, R5));
    R2 = A_byte_813765C;
    SET_FLAGS_NZ(match);
    RETURN_TO_CALLER();
}

/* ── battle_copyMaskedJoypadState_8137670 ── */

/* Joypad update for battle_copyMaskedJoypadState_8137670.
 * Masks the held, low-sensitivity held and pressed button words of the input
 * block with the button mask and stores them into the joypad block.
 * Returns the joypad block pointer. */
u32 update_joypad_state_battle_copyMaskedJoypadState_8137670(u32 buttonMask, JoypadInputBlock *inputBlock) {
    /* the callers in other files pass the input block's address as a number */
    const JoypadInputBlock *input = inputBlock;
    Joypad *joypad = eToolkit.JoypadPtr;

    joypad->Held = input->Held & buttonMask;
    joypad->LowSensitivityHeld = input->LowSensitivityHeld & buttonMask;
    joypad->Pressed = input->Pressed & buttonMask;

    return (uintptr_t)joypad;
}

/* battle_copyMaskedJoypadState_8137670(r0 = button mask, r5 = input block, r10 = toolkit) -> r2 = joypad block */
Next battle_copyMaskedJoypadState_8137670(void) {
    R2 = update_joypad_state_battle_copyMaskedJoypadState_8137670(R0, G(JoypadInputBlock, R5));
    RETURN_TO_CALLER();
}

/* ── ow_forceKeyState ── */
/* Force the given keys on in the joypad state, injecting fake button input:
 * OR them into the held, low-sensitivity (repeat) held and just-pressed words.
 * Returns the joypad state that was changed. */
Joypad *force_keys_on(u16 keyMask) {
    Joypad *joypad = eToolkit.JoypadPtr;

    joypad->Held |= keyMask;
    joypad->LowSensitivityHeld |= keyMask;
    joypad->Pressed |= keyMask;

    return joypad;
}

/* ow_forceKeyState(r0 = key mask) -> r2 = joypad state pointer */
Next ow_forceKeyState(void) {
    R2 = (uintptr_t)force_keys_on((u16)R0);
    RETURN_TO_CALLER();
}

/* ── RunTextScriptNaviCustDialog ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);

/* Run one script of the NaviCust dialog archive in the chatbox. Returns what its last palette copy leaves. */
NaviCustDialogResult run_navicust_dialog(u32 script_idx) {
    CopyByEightWordsResult last_copy = reset_and_run_chatbox_script(naviCustDialogScripts, script_idx);
    return (NaviCustDialogResult){last_copy.size, last_copy.carried_word};
}

/* RunTextScriptNaviCustDialog(r0 = script index); r4 to r7 are kept */
Next RunTextScriptNaviCustDialog(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    NaviCustDialogResult dialog = run_navicust_dialog(R0);
    R2 = dialog.copied_size, R3 = dialog.carried_word;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── setUnkFieldOfChipCodeInChipPack_81376b8 ── */
/* Layout as this function uses it: a halfword 4 bytes into the chip's entry. */
typedef struct {
    u8 pad_00[4];
    u16 SelectionNumber;
} ChipStampRecord;

/* Chip-pack update: stamp the chip's entry (shifted by the code index in bytes) with the
 * current selection-tray counter, then decrement the counter. Returns the doubled code
 * index and the counter's address, both of which the original leaves behind. */

ChipPackUpdate store_chip_slot_and_decrement(u8 *base, u32 index) {
    u32 count = byte_20065B4;
    u8 *entry = base + index;

    /* the halfword store ignores the lowest address bit */
    entry -= (uintptr_t)entry & 1;

    ((ChipStampRecord *)entry)->SelectionNumber = count;
    byte_20065B4 = count - 1;

    ChipPackUpdate result;
    result.doubled_index = index << 1;
    result.counter_addr = (uintptr_t)&byte_20065B4;
    return result;
}

/* setUnkFieldOfChipCodeInChipPack_81376b8(r0 = base, r1 = index) -> r1, r2 */
Next setUnkFieldOfChipCodeInChipPack_81376b8(void) {
    ChipPackUpdate update = store_chip_slot_and_decrement(G(u8, R0), R1);
    R1 = update.doubled_index;
    R2 = update.counter_addr;
    RETURN_TO_CALLER();
}

/* ── loadU16FromTableEntry_81376CC ── */
/* A byte table that follows a 4-byte header (layout as this function uses it).
 * The halfword is read at a byte position within the table. */
typedef struct {
    u8 unk_00[0x4];
    u8 Entries[];
} U16TableRecord;

/* Returns the halfword that starts `index` bytes into the table's entries. */
u32 load_u16_from_table_entry(U16TableRecord *table, u32 index) {
    u16 *entry = (u16 *)&table->Entries[index];
    return *entry;
}

/* loadU16FromTableEntry_81376CC(r0 = table, r1 = index) -> r0 */
Next loadU16FromTableEntry_81376CC(void) {
    R0 = load_u16_from_table_entry(G(U16TableRecord, R0), R1);
    RETURN_TO_CALLER();
}

/* ── clearToolkitUnk2002230RecordFields_81376E8 ── */
/* Clears the 0x140 twelve-byte records of the toolkit's Unk2002230 table.
 * Each record's four halfwords at offsets 4..0xA are set to zero; the first
 * four bytes are left intact. */
enum { UNK2002230_RECORD_COUNT = 0x140 };

void clear_toolkit_unk2002230_records(void) {

    ChipCountRow *records = eToolkit.Unk2002230_Ptr;

    for (u32 i = 0; i < UNK2002230_RECORD_COUNT; i++) {
        records[i].unk_04 = 0;
        records[i].unk_06 = 0;
        records[i].unk_08 = 0;
        records[i].unk_0A = 0;
    }
}

/* clearToolkitUnk2002230RecordFields_81376E8(r10 = toolkit) -> nothing */
Next clearToolkitUnk2002230RecordFields_81376E8(void) {
    clear_toolkit_unk2002230_records();
    RETURN_TO_CALLER();
}

/* ── timer_setNoTimeout_8137700 ── */
/* Timer value meaning "no timeout": 0x7F00 | 0xFF = 0x7FFF. */
#define TIMER_NO_TIMEOUT_VALUE 0x7FFF

/* Store the no-timeout value into the timer halfword at byte_20065B4. */
void timer_set_no_timeout(void) {
    byte_20065B4 = TIMER_NO_TIMEOUT_VALUE;
}

/* timer_setNoTimeout_8137700(): no inputs, no outputs. */
Next timer_setNoTimeout_8137700(void) {
    timer_set_no_timeout();
    RETURN_TO_CALLER();
}
