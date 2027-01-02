/*
 * menu/comm_menu_sessions.c
 * The screens of the link menu while a session runs: partner, text pairs and waits.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── menu_subMenu_dispatchByIndex_812A008 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);
/* generated wrapper: sprite_drawIfFlagSet_812B504 calls its typed function sprite_drawIfFlagSet directly (C values, no guest registers) */
static inline void call_sprite_drawIfFlagSet_812B504_menu_subMenu_dispatchByIndex_812A008(SubMenu *menu) {
    u32 left_r2 = 0;
    u32 left_r3 = 0;
    sprite_drawIfFlagSet(menu, false, false, &left_r2, &left_r3);
}

void call_boot_routine(void);
/* generated wrapper: crt0_start_800027C calls its typed function call_boot_routine directly (C values, no guest registers) */
static inline void call_crt0_start_800027C(void) {
    call_boot_routine();
}

u32 init_link_session(u32 *interrupt_master_enable_register_address);
void reset_link_state_for_new_use(u32 state_ptr);

/* menu_subMenu_dispatchByIndex_812A008: 0812A008-0812A028 THUMB, bn6f asm33.s:14575 */

enum { MENU_STATE_LINK_STARTED = 4, LINK_STARTED_COUNT = 3 };

/* Start the sub-menu: draw sprites, reset the CRT, and bring up the link session.
 * If the session came up, reset the link state and advance the menu. */
void dispatch_subMenuByIndex(SubMenu *menu) {
    u32 interrupt_enable_register;
    call_sprite_drawIfFlagSet_812B504_menu_subMenu_dispatchByIndex_812A008(menu);
    call_crt0_start_800027C();

    u32 started = init_link_session(&interrupt_enable_register);
    if (started == 0) {
        return;
    }

    reset_link_state_for_new_use(started);

    menu->JumpOffset02 = MENU_STATE_LINK_STARTED;
    menu->PieceXOrCount = LINK_STARTED_COUNT;
}

/* menu_subMenu_dispatchByIndex_812A008(r5 = menu) -> r5 r6 (left by callees) */
Next menu_subMenu_dispatchByIndex_812A008(void) {
    dispatch_subMenuByIndex(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_timerDialogueUpdate ── */
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);
u32 run_chatbox_text_script(u32 script_idx);
RfuResetResult reset_rfu_and_read_id(u32 resetArgA, u32 resetArgB);

enum {
    TIMER_DIALOGUE_SCRIPT = 0x5E, /* script run when the timer expires */
    STATE_TIMER_EXPIRED = 0x44,
    SUBSTATE_TIMER_EXPIRED = 0,
    TIMER_EXPIRED_UNK_10 = 5,
    RFU_ID_WIRELESS_ADAPTER = 0x8001, /* ID reported by the wireless adapter */
    STATE_ADAPTER_FOUND = 0x0C,
    SUBSTATE_ADAPTER_FOUND = 8
};

/* Per-frame update: draw the sprite and count the timer down. On expiry, set
 * the object's state and start its dialogue script. Every frame, if the
 * wireless adapter ID matches, move the object to the adapter-found state. */
void update_timer_dialogue(SubMenu *self, u32 drawRow, u32 drawTable) {
    /* The draw may replace the row and table, which the ID check then receives. */
    sprite_drawIfFlagSet(self, false, false, &drawRow, &drawTable);

    if (--self->PieceXOrCount == 0) {
        self->JumpOffset01 = STATE_TIMER_EXPIRED;
        self->JumpOffset02 = SUBSTATE_TIMER_EXPIRED;
        self->TextParam = TIMER_EXPIRED_UNK_10;

        run_chatbox_text_script(TIMER_DIALOGUE_SCRIPT);
    }

    RfuResetResult reset = reset_rfu_and_read_id(drawRow, drawTable);
    if (reset.status == RFU_ID_WIRELESS_ADAPTER) {
        self->JumpOffset01 = STATE_ADAPTER_FOUND;
        self->JumpOffset02 = SUBSTATE_ADAPTER_FOUND;
    }
}

/* object_timerDialogueUpdate(r5 = object) */
Next object_timerDialogueUpdate(void) {
    update_timer_dialogue(G(SubMenu, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_tutorialStepCheckChipSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection(void) {
    return read_jump_offset00().offset_byte;
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_battle_tutorialStepCheckChipSelection(void) {
    return eLinkState_address();
}

TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
/* generated wrapper: sub_81325F4 calls its typed function lookup_table_byte_sub_81325F4 directly (C values, no guest registers) */
static inline u32 call_sub_81325F4_battle_tutorialStepCheckChipSelection(u32 index) {
    return lookup_table_byte_sub_81325F4(index).value;
}

RollResult roll_table_entry(u32 index);
typedef struct {
    u32 value;
    u32 value2;
} call_battle_pickElementAndBias_81209DC_result;
/* generated wrapper: battle_pickElementAndBias_81209DC calls its typed function roll_table_entry directly (C values, no guest registers) */
static inline call_battle_pickElementAndBias_81209DC_result call_battle_pickElementAndBias_81209DC(u32 index) {
    RollResult result = roll_table_entry(index);
    return (call_battle_pickElementAndBias_81209DC_result){result.element, result.bias};
}

CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y);
/* generated wrapper: battleObject_setupCustomChipCursorState_803C59C calls its typed function update_custom_chip_cursor directly (C values, no guest registers) */
static inline void call_battleObject_setupCustomChipCursorState_803C59C_battle_tutorialStepCheckChipSelection(u32 x,
                                                                                                              u32 y) {
    update_custom_chip_cursor(x, y);
}

void draw_battle_bottom_bar(void);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 dispatch_menu_state(SubMenu *menu);
u32 run_chatbox_text_script(u32 script_idx);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);

enum {
    PLAYER_COUNT = 2,
    BOTTOM_BAR_JUMP_OFFSET = 8,
    SELECTION_TIMEOUT_FRAMES = 360,
    TIMEOUT_TEXT_SCRIPT = 0x24,
    ONE_MATCH_TEXT_SCRIPT = 0x25,
    BOTH_MATCH_TEXT_SCRIPT = 0x28,
    STEP_BOTH_MATCH = 0x14,
    STEP_ONE_MATCH = 0x38,
    STEP_TIMED_OUT = 0x3C,
    SUBSTEP_CHOICE_OPEN = 4,
    ONE_MATCH_TEXT_PARAM = 2,
    RETRY_SENT_STATE = 0x10,
    RETRY_LINK_MODE_ID = 0x2000,
    MENU_RESULT_PICKED = 0x18,
    MENU_RESULT_PICKED_ALT = 0x1C,
    ROW_VALUE_FIRST_POOL = 0x14,
    ROW_VALUE_SECOND_POOL = 0x18,
    THIRD_ELEMENT_POOL = 2,
    ELEMENT_BIAS_SHIFT = 8,
    CHIP_CURSOR_X_battle_tutorialStepCheckChipSelection = 0xDA,
    CHIP_CURSOR_Y_battle_tutorialStepCheckChipSelection = 2
};

/* Check both selection records against the current link state. */
static void check_tutorial_chip_records(SubMenu *menu, u32 *counter) {
    const LinkState *link = call_link_getELinkStateAddress_803E8F8_battle_tutorialStepCheckChipSelection();
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, counter);

    if (records == NULL) {
        return;
    }

    u32 matches = 0;
    for (u32 i = 0; i < PLAYER_COUNT; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return;
        }

        if (records[i].LinkModeId == link->LinkModeId) {
            matches++;
        }
    }

    if (matches == 0) {
        return;
    }

    if (matches == 1) {
        /* Only one selection matches. Prompt the player to try again. */
        menu->TextParam = ONE_MATCH_TEXT_PARAM;
        run_chatbox_text_script(ONE_MATCH_TEXT_SCRIPT);
        menu->JumpOffset01 = STEP_ONE_MATCH;
        menu->JumpOffset02 = 0;
        menu->CursorBPrev = RETRY_SENT_STATE;
        call_link_getELinkStateAddress_803E8F8_battle_tutorialStepCheckChipSelection()->LinkModeId = RETRY_LINK_MODE_ID;
        return;
    }

    /* Both selections match. Advance the tutorial and resolve the menu choice. */
    menu->JumpOffset01 = STEP_BOTH_MATCH;
    menu->JumpOffset02 = 0;
    menu->ExitFlags = 0;

    u32 menu_result = dispatch_menu_state(menu);
    if (menu_result == MENU_RESULT_PICKED || menu_result == MENU_RESULT_PICKED_ALT) {
        u32 row_value = call_sub_81325F4_battle_tutorialStepCheckChipSelection(menu->RowIndex);
        u32 element_pool;
        if (row_value == ROW_VALUE_FIRST_POOL) {
            element_pool = 0;
        } else if (row_value == ROW_VALUE_SECOND_POOL) {
            element_pool = 1;
        } else {
            element_pool = THIRD_ELEMENT_POOL;
        }

        call_battle_pickElementAndBias_81209DC_result element = call_battle_pickElementAndBias_81209DC(element_pool);
        menu->ListRow = element.value | (element.value2 << ELEMENT_BIAS_SHIFT);
    } else {
        menu->JumpOffset02 = SUBSTEP_CHOICE_OPEN;
    }

    menu->JumpOffset03 = 0;
    run_chatbox_text_script(BOTH_MATCH_TEXT_SCRIPT);
}

/* One tick of the tutorial's chip-selection check. `row` and `table` are the words the final sprite draw works on. */
static void tutorial_check_chip_selection(SubMenu *menu, u32 *row, u32 *table) {
    if (call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection() == BOTTOM_BAR_JUMP_OFFSET) {
        draw_battle_bottom_bar();
    }

    menu->TextParam = 0;
    LinkFrameResult frame = link_dispatch_mode_handler();
    *row = frame.sound_param;

    bool waiting = frame.status == LINK_FRAME_WAITING &&
                   call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection() != 0;
    bool timed_out = false;

    if (waiting) {
        /* Allow up to 360 frames for the selection to arrive. */
        u32 elapsed = menu->PieceXOrCount + 1;
        menu->PieceXOrCount = elapsed;
        timed_out = elapsed >= SELECTION_TIMEOUT_FRAMES;
    }

    if (frame.status == LINK_FRAME_FAILED || timed_out) {
        run_chatbox_text_script(TIMEOUT_TEXT_SCRIPT);
        menu->JumpOffset01 = STEP_TIMED_OUT;
        menu->JumpOffset02 = 0;
        menu->JumpOffset03 = 0;
    } else if (!waiting) {
        menu->TextParam = 1;

        if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
            LinkSyncRecord *outgoing = copy_link_state_to_end();
            menu->CursorBPrev = 0;
            outgoing->State = 0;
        }

        if (!(frame.status & LINK_FRAME_SKIP_CHECK)) {
            check_tutorial_chip_records(menu, table);
        }
    }

    run_wait_state_step(menu, table);

    if (call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection() != 0) {
        call_battleObject_setupCustomChipCursorState_803C59C_battle_tutorialStepCheckChipSelection(
            CHIP_CURSOR_X_battle_tutorialStepCheckChipSelection, CHIP_CURSOR_Y_battle_tutorialStepCheckChipSelection);
    } else {
        sprite_drawIfFlagSet(menu, false, false, row, table);
    }
}

Next battle_tutorialStepCheckChipSelection(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    tutorial_check_chip_selection(G(SubMenu, R5), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── object_tickChipCursorSprite ── */
JumpOffsetResult read_jump_offset00(void);
void step_screen_E290(void);
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y);
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);
void beast_gate_step_tick(SubMenu *menu);
void run_link_pair_scene_step(SubMenu *menu);

/* object_tickChipCursorSprite: 0812A8A4-0812A8EC THUMB, bn6f asm33.s:15957 */

enum {
    JUMP_OFFSET_NONE = 0,
    JUMP_OFFSET_CURSOR_UPDATE = 8, /* the cursor subsystem also gets its own tick */

    STEP_BEAST_LINK_GATE = 0, /* byte offsets into the state handler table */
    STEP_LINK_PAIR_SCENE = 4,

    CHIP_CURSOR_X = 0xDA,
    CHIP_CURSOR_Y = 2
};

/* Ticks the chip cursor sprite object. Runs the cursor subsystem's tick when the jump offset
 * asks for it, runs the handler for the object's state, then either updates the custom chip
 * cursor or draws the sprite, depending on the jump offset.
 * The carried_* values come from the caller and are only handed on to the callees. */
static void tick_chip_cursor_sprite(SubMenu *object, u32 carried_row, u32 carried_data, u32 carried_mask,
                                    u32 carried_flags, u32 carried_step, u32 carried_pointer, u32 carried_chatbox,
                                    u32 carried_zero, u32 carried_color) {
    if (read_jump_offset00().offset_byte == JUMP_OFFSET_CURSOR_UPDATE) {
        step_screen_E290();
    }

    switch (object->JumpOffset02) {
    case STEP_BEAST_LINK_GATE:
        beast_gate_step_tick(object);
        break;
    case STEP_LINK_PAIR_SCENE:
        run_link_pair_scene_step(object);
        break;
    default:
        break; /* the table has only these two entries */
    }

    if (read_jump_offset00().offset_byte != JUMP_OFFSET_NONE) {
        update_custom_chip_cursor(CHIP_CURSOR_X, CHIP_CURSOR_Y);
    } else {
        sprite_drawIfFlagSet(object, false, false, &carried_row, &carried_data);
    }
}

Next object_tickChipCursorSprite(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    tick_chip_cursor_sprite(G(SubMenu, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_beastGateStepTick_812A8EC ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
u32 run_chatbox_text_script(u32 script_idx);
PackRebuildResult rebuild_pack_and_count_categories(void);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *read_link_state_word_34(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
ScanResult scan_entry_pair(const LinkSyncRecord *records);
JumpOffsetResult read_jump_offset00(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
PlayerStatusCounts count_players_by_status(void);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
u32 store_byte_word_200AD04(u8 value);
ModeCheckResult check_mode_or_link_state(void);
u32 dispatch_menu_state(SubMenu *menu);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 step_waitForStateRunUpdate(SubMenu *menuRecord);

enum {
    /* chatbox event flags */
    GATE_INPUT_CHOICE_MADE = 0x80,
    GATE_INPUT_CHOICE_FIRST = 0x10,
    GATE_INPUT_CHOICE_SECOND = 0x20,

    /* gate text scripts */
    GATE_SCRIPT_SECOND_CHOICE = 0x23,
    GATE_SCRIPT_OWN_PLAYER_NO_CHIPS = 0x26,
    GATE_SCRIPT_PLAYER_COUNT_WRONG = 0x27,
    GATE_SCRIPT_OTHER_PLAYER_REFUSED = 0x29,
    GATE_SCRIPT_BOTH_REFUSED = 0x2A,

    /* submenu states */
    GATE_MENU_FADE_OUT = 0x1C,
    GATE_MENU_LINK_LOST = 0x34,
    GATE_MENU_CLOSED = 0x38,

    /* values of the submenu's link status byte */
    GATE_STATUS_IDLE = 0,
    GATE_STATUS_SENDING = 1,
    GATE_STATUS_CLOSED_BY_OTHER = 3,
    GATE_STATUS_CLOSED = 4,

    /* results of the link frame handler */
    GATE_FRAME_WAITING = 1,
    GATE_FRAME_LOST = 4,

    /* results of the record pair scan */
    GATE_PAIR_BOTH_REFUSED = 2,
    GATE_PAIR_READY = 4,

    /* step values exchanged with the other player */
    GATE_STEP_FIRST_CHOICE = 8,
    GATE_STEP_SECOND_CHOICE = 4,
    GATE_STEP_CLOSED = 0x10,
    GATE_STEP_NO_CHIPS = 0x84,

    /* EVENT_1722_BEAST_LINK_GATE_RELATED, passed as high and low byte */
    GATE_EVENT_HIGH = 0x17,
    GATE_EVENT_LOW = 0x22,

    GATE_PLAYER_COUNT = 2,
    GATE_HOST_MODE = 1,
    GATE_FIRST_PLAYER_BIT = 1,
    GATE_SECOND_PLAYER_BIT = 2,

    GATE_FADE_INDEX = 0xC,
    GATE_FADE_TIMER = 0x10
};

/* One player's 0x10-byte link record; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 Selection;
    u8 pad_04[4];
    union {
        u16 StepValue;
        u8 StepValueLow;
    };
    u8 pad_0A[6];
} BeastGateRecord;

/* Handle chatbox input flags and choose the step value to send. */
static void beast_gate_read_input(SubMenu *menu) {
    if (chatbox_mask_eFlags(GATE_INPUT_CHOICE_MADE) == 0) {
        return;
    }

    if (chatbox_mask_eFlags(GATE_INPUT_CHOICE_FIRST) != 0) {
        menu->ExitFlags = 1;
    } else {
        if (chatbox_mask_eFlags(GATE_INPUT_CHOICE_SECOND) == 0) {
            return;
        }
        if (chatbox_get_state() != 0) {
            menu->ExitFlags = 1;
        } else {
            run_chatbox_text_script(GATE_SCRIPT_SECOND_CHOICE);
            menu->ExitFlags = 0;
        }
    }

    u32 step = menu->ExitFlags != 0 ? GATE_STEP_FIRST_CHOICE : GATE_STEP_SECOND_CHOICE;
    if (step == GATE_STEP_SECOND_CHOICE) {
        PackRebuildResult counts = rebuild_pack_and_count_categories();
        if (counts.cat0_count == 0 && counts.cat1_count == 0 && counts.cat5_count == 0) {
            step = GATE_STEP_NO_CHIPS;
        }
    }
    menu->CursorBPrev = step;
}

/* Show a gate message, then close the gate. */
static void beast_gate_abort_with_message(u32 script, SubMenu *menu) {
    run_chatbox_text_script(script);
    menu->JumpOffset01 = GATE_MENU_CLOSED;
    menu->JumpOffset02 = 0;
    menu->TextParam = GATE_STATUS_CLOSED;
    menu->CursorBPrev = GATE_STEP_CLOSED;
}

/* Both players are ready: check the player count, then run the menu state handler. */
static void beast_gate_link_ready(const BeastGateRecord *players, SubMenu *menu) {
    if (read_jump_offset00().offset_byte == 0) {
        story_flag_clear_from_immediate(GATE_EVENT_HIGH, GATE_EVENT_LOW);
        u32 count = count_players_by_status().count_status2;
        if (count == GATE_PLAYER_COUNT) {
            story_flag_set_from_immediate(GATE_EVENT_HIGH, GATE_EVENT_LOW);
        } else if (count == 0) {
            store_byte_word_200AD04(0);
        } else {
            beast_gate_abort_with_message(GATE_SCRIPT_PLAYER_COUNT_WRONG, menu);
            return;
        }
    }
    if (read_jump_offset00().offset_byte != 0) {
        store_byte_word_200AD04(0);
    }

    if (menu->RowIndexPrev == GATE_HOST_MODE) {
        /* which of the two players have no chips for the gate */
        u32 no_chips = 0;
        if (players[0].StepValueLow == GATE_STEP_NO_CHIPS) {
            no_chips |= GATE_FIRST_PLAYER_BIT;
        }
        if (players[1].StepValueLow == GATE_STEP_NO_CHIPS) {
            no_chips |= GATE_SECOND_PLAYER_BIT;
        }
        if (no_chips != 0) {
            u32 own_bit = check_mode_or_link_state().is_set != 0 ? GATE_SECOND_PLAYER_BIT : GATE_FIRST_PLAYER_BIT;
            u32 script = (no_chips & own_bit) != 0 ? GATE_SCRIPT_OWN_PLAYER_NO_CHIPS : GATE_SCRIPT_OTHER_PLAYER_REFUSED;
            beast_gate_abort_with_message(script, menu);
            return;
        }
    }

    u32 next_state = dispatch_menu_state(menu);
    menu->JumpOffset01 = next_state;
    if (next_state == GATE_MENU_FADE_OUT) {
        set_screen_fade(GATE_FADE_INDEX, GATE_FADE_TIMER, 0);
    }
    menu->JumpOffset02 = 0;
    menu->JumpOffset03 = 0;
    menu->MenuFlags = 0;
    menu->ListRow = players[0].Selection;
}

/* Act on the linked players' state. */
static void beast_gate_check_link(const LinkSyncRecord *records, SubMenu *menu) {
    s32 pair_state = scan_entry_pair(records).pair_state;

    if (pair_state <= GATE_PAIR_BOTH_REFUSED) {
        menu->JumpOffset01 = GATE_MENU_CLOSED;
        menu->JumpOffset02 = 0;
        menu->TextParam = GATE_STATUS_CLOSED;
        if (pair_state == GATE_PAIR_BOTH_REFUSED) {
            run_chatbox_text_script(GATE_SCRIPT_BOTH_REFUSED);
            return;
        }

        u32 link_status = GATE_STATUS_CLOSED_BY_OTHER;
        u32 script = GATE_SCRIPT_OTHER_PLAYER_REFUSED;
        if (menu->CursorBPrev == GATE_STEP_FIRST_CHOICE) {
            link_status = GATE_STATUS_CLOSED;
            script = GATE_SCRIPT_BOTH_REFUSED;
        }
        menu->TextParam = link_status;
        run_chatbox_text_script(script);
        menu->CursorBPrev = GATE_STEP_CLOSED;
        return;
    }

    if (pair_state == GATE_PAIR_READY) {
        beast_gate_link_ready((const BeastGateRecord *)records, menu);
    }
}

/* One tick of the Beast Link Gate step. */
void beast_gate_step_tick(SubMenu *menu) {
    menu->TextParam = GATE_STATUS_IDLE;
    beast_gate_read_input(menu);

    u32 frame_status = link_dispatch_mode_handler().status;
    if (frame_status == GATE_FRAME_LOST) {
        menu->JumpOffset01 = GATE_MENU_LINK_LOST;
        menu->JumpOffset02 = 0;
        menu->JumpOffset03 = 0;
    } else if (frame_status != GATE_FRAME_WAITING) {
        menu->TextParam = GATE_STATUS_SENDING;

        /* send our selection and step value */
        BeastGateRecord *send = (BeastGateRecord *)read_link_state_word_34();
        send->Selection = menu->ListRow;
        send->StepValue = menu->CursorBPrev;

        eLinkState_address();
        LinkSyncRecord *found = scan_and_advance(get_link_state_unk38(), menu);
        if (found != NULL) {
            beast_gate_check_link(found, menu);
        }
    }

    step_waitForStateRunUpdate(menu);
}

Next link_beastGateStepTick_812A8EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    beast_gate_step_tick(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runLinkPairSceneStep ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
u32 run_chatbox_text_script(u32 script_idx);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
u32 compare_link_states(const LinkSyncRecord *records);
u32 dispatch_menu_state(SubMenu *menu);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);

enum {
    PAIR_PLAYER_COUNT = 2,
    /* chatbox flags */
    PAIR_BOX_ACTIVE = 0x80,
    PAIR_BOX_YES = 0x10,
    PAIR_BOX_NO = 0x20,
    /* states in the record that goes to the other player */
    PAIR_SEND_STAY = 4,
    PAIR_SEND_LEAVE = 8,
    PAIR_SEND_SEEN = 0x10,
    /* compare_link_states */
    PAIR_RESULT_LEAVE = 2, /* up to here the pair does not go on */
    PAIR_RESULT_GO_ON = 4,
    /* SubMenu.TextParam */
    PAIR_TEXT_CONNECTED = 1,
    PAIR_TEXT_OTHER_MODE = 2,
    PAIR_TEXT_PARTNER_LEFT = 3,
    PAIR_TEXT_LEFT = 4,
    /* text scripts */
    PAIR_SCRIPT_ASK_AGAIN = 0x23,
    PAIR_SCRIPT_OTHER_MODE = 0x25,
    PAIR_SCRIPT_PARTNER_LEFT = 0x29,
    PAIR_SCRIPT_LEFT = 0x2A,
    /* SubMenu.JumpOffset01 */
    PAIR_SCENE_FIRST_WITH_FADE = 0x28,
    PAIR_SCENE_ERROR = 0x34,
    PAIR_SCENE_CLOSE = 0x38,
    PAIR_FADE_KIND = 0x0C,
    PAIR_FADE_SPEED = 0x10
};

/* The player answers the chatbox that asks whether to leave. */
static void read_leave_answer(SubMenu *menu) {
    if (!chatbox_mask_eFlags(PAIR_BOX_ACTIVE)) {
        return;
    }
    if (chatbox_mask_eFlags(PAIR_BOX_YES)) {
        menu->ExitFlags = 1;
    } else if (!chatbox_mask_eFlags(PAIR_BOX_NO)) {
        return;
    } else if (chatbox_get_state() != 0) {
        menu->ExitFlags = 1;
    } else {
        run_chatbox_text_script(PAIR_SCRIPT_ASK_AGAIN);
        menu->ExitFlags = 0;
    }
    menu->CursorBPrev = menu->ExitFlags != 0 ? PAIR_SEND_LEAVE : PAIR_SEND_STAY;
}

static void go_to_scene(SubMenu *menu, u32 scene) {
    menu->JumpOffset01 = scene;
    menu->JumpOffset02 = 0;
    menu->JumpOffset03 = 0;
}

/* Both records belong to our mode: close the scene when one player leaves, go on when both stay. */
static void act_on_pair_result(SubMenu *menu, const LinkSyncRecord *records) {
    s32 result = compare_link_states(records);

    if (result == PAIR_RESULT_GO_ON) {
        go_to_scene(menu, dispatch_menu_state(menu));
        if (menu->JumpOffset01 >= PAIR_SCENE_FIRST_WITH_FADE) {
            set_screen_fade(PAIR_FADE_KIND, PAIR_FADE_SPEED, 0);
        }
        return;
    }
    if (result > PAIR_RESULT_LEAVE) {
        return;
    }
    menu->JumpOffset01 = PAIR_SCENE_CLOSE;
    menu->JumpOffset02 = 0;
    menu->TextParam = PAIR_TEXT_LEFT;
    if (result == PAIR_RESULT_LEAVE) {
        run_chatbox_text_script(PAIR_SCRIPT_LEFT);
        return;
    }
    if (menu->CursorBPrev == PAIR_SEND_LEAVE) {
        run_chatbox_text_script(PAIR_SCRIPT_LEFT);
    } else {
        menu->TextParam = PAIR_TEXT_PARTNER_LEFT;
        run_chatbox_text_script(PAIR_SCRIPT_PARTNER_LEFT);
    }
    menu->CursorBPrev = PAIR_SEND_SEEN;
}

/* Look at both players' records: do they carry our link word and our mode? */
static void check_pair_records(SubMenu *menu) {
    const LinkState *link = eLinkState_address();
    const LinkSyncRecord *records = scan_and_advance(get_link_state_unk38(), menu);

    if (records == NULL) {
        return;
    }
    u32 players_in_mode = 0;
    for (u32 i = 0; i < PAIR_PLAYER_COUNT; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return;
        }
        players_in_mode += records[i].LinkModeId == link->LinkModeId;
    }
    if (players_in_mode == PAIR_PLAYER_COUNT) {
        act_on_pair_result(menu, records);
    } else if (players_in_mode != 0) {
        menu->TextParam = PAIR_TEXT_OTHER_MODE;
        run_chatbox_text_script(PAIR_SCRIPT_OTHER_MODE);
        go_to_scene(menu, PAIR_SCENE_ERROR);
    }
}

/* One frame of the scene where two linked players wait for each other. */
void run_link_pair_scene_step(SubMenu *menu) {
    u32 queue_word = 0; /* what the frame update leaves here is not read after the call */

    menu->TextParam = 0;
    read_leave_answer(menu);
    u32 status = link_dispatch_mode_handler().status;
    if (status == LINK_FRAME_FAILED) {
        go_to_scene(menu, PAIR_SCENE_ERROR);
    } else if (status != LINK_FRAME_WAITING) {
        /* the original tests a constant here where the other link steps test the status: it always sends and checks */
        menu->TextParam = PAIR_TEXT_CONNECTED;
        copy_link_state_to_end()->State = menu->CursorBPrev;
        check_pair_records(menu);
    }
    run_wait_state_step(menu, &queue_word);
}

Next chatbox_runLinkPairSceneStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_link_pair_scene_step(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepDispatchByEntityArg2 ── */
void step_comm_state(u8 *comm);
void update_link_message(SubMenu *screen);
void run_scene_init_step(SubMenu *scene);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);

/* Selectors of off_812AC04 (a byte offset; the ROM words, in order: 0x0812ac1b, 0x0812ac81, 0x0812ac81, 0x0812acf1). */
enum {
    RUN_LINK_STEP_COMM_STATE = 0,
    RUN_LINK_STEP_RUN_SCRIPT_WAIT_BUTTON = 4,
    RUN_LINK_STEP_RUN_SCRIPT_WAIT_BUTTON_2 = 8,
    RUN_BATTLE_RUN_SCENE_INIT_STEP = 12,
};

/* Run the handler of the communication menu's current step (a byte offset into the handler table), then the update of the
 * waiting state. */
static void dispatch_entity_step(SubMenu *menu) {
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    switch (menu->JumpOffset02) {
    case RUN_LINK_STEP_COMM_STATE:
        step_comm_state((u8 *)menu);
        break;
    case RUN_LINK_STEP_RUN_SCRIPT_WAIT_BUTTON:
    case RUN_LINK_STEP_RUN_SCRIPT_WAIT_BUTTON_2:
        update_link_message(menu);
        break;
    case RUN_BATTLE_RUN_SCENE_INIT_STEP:
        run_scene_init_step(menu);
        break;
    default: /* past the handler table */
        break;
    }
    run_wait_state_step(menu, &queueWord);
}

/* battle_stepDispatchByEntityArg2(r5 = menu) */
Next battle_stepDispatchByEntityArg2(void) {
    u32 saved_r5 = R5;
    dispatch_entity_step(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_812AC14 ── */
CommStepLeft run_comm_step(u8 *comm, u32 state_offset);

enum { SUB_STATE_OFFSET_SUB_812AC14 = 0xC };

/* sub_812AC14: the comm step of link_stepCommState for an object that keeps the state it advances at +0xC. */
void run_comm_step_sub_state(u8 *comm) {
    run_comm_step(comm, SUB_STATE_OFFSET_SUB_812AC14);
}

Next sub_812AC14(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_comm_step_sub_state(G(u8, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_stepCommState ── */
JumpOffsetResult read_jump_offset00(void);
void step_battle_frame_sub_803C612(void);
LinkFrameResult link_dispatch_mode_handler(void);
u32 init_wait_timer(S200BC50 *self, u32 *status);
FlagByteRead read_eS200BC50_flag_byte(void);
void init_link_state(void);
u32 link_is_busy(u32 *slot_bits);
void reset_comm_hardware(void);

enum {
    COMM_STATE_OFFSET = 2,   /* the state byte that link_stepCommState advances */
    COMM_WAIT_STARTED = 3,   /* offset of the byte that is nonzero once the wait for the link to end has started */
    COMM_STATE_NEXT = 4,     /* value written to advance the state or to mark the wait as started */
    LINK_MODE_VARIANT_B = 8, /* first byte of eStruct200BC30: link_tickRfuAndRunStepVariantB_803EB60 runs the link */
    COMM_LINK_STATUS_WAITING = 1, /* the status battle_updateLinkState_803DEB4 starts from */
    COMM_LINK_STATUS_STOPPED = 4,
    LINK_BUFFER_CLEAR_MODE = 0x1000002, /* CpuSet mode of the last buffer clear of reset_comm_hardware() */
};

#define WHOLE_REGISTER 0xFFFFFFFFu /* mask: the value replaces the whole register; mask 0 leaves the register alone */

/* Nonzero while the link that ends still needs frames; the first call starts the wait. The cable (mode 0) waits for its
 * hardware, the wireless link for a flag of its state machine. */
static u32 wait_for_link_end(u8 *comm, u32 state_offset, bool cable, CommStepLeft *left) {
    if (comm[COMM_WAIT_STARTED] == 0) {
        if (cable) {
            init_link_state();
            left->carry_mask = 1;
        } else {
            /* The original leaves the state offset where the timer code takes its struct: its store of 0 goes to an address in
             * the BIOS and does nothing. */
            init_wait_timer((S200BC50 *)(uintptr_t)state_offset, &left->address);
            left->address_mask = WHOLE_REGISTER;
        }
        comm[COMM_WAIT_STARTED] = COMM_STATE_NEXT;
        return COMM_STATE_NEXT;
    }
    if (cable) {
        u32 slot_bits;
        return link_is_busy(&slot_bits);
    }
    return read_eS200BC50_flag_byte().value;
}

/* Run one frame of the link; when the link has ended, advance the state byte at `state_offset`. */
CommStepLeft run_comm_step(u8 *comm, u32 state_offset) {
    LinkFrameResult frame = link_dispatch_mode_handler();
    bool cable = read_jump_offset00().offset_byte == 0;
    bool stopped = frame.status == COMM_LINK_STATUS_STOPPED;
    CommStepLeft left = {
        .sound_param = frame.sound_param,
        .carry = frame.status >= (cable ? COMM_LINK_STATUS_WAITING : COMM_LINK_STATUS_STOPPED),
        .carry_mask = !cable,
    };

    if (!stopped && !(cable && frame.status == COMM_LINK_STATUS_WAITING)) {
        left.waiting_or_next_state = wait_for_link_end(comm, state_offset, cable, &left);
        if (left.waiting_or_next_state != 0) {
            return left;
        }
    }
    if (cable) {
        reset_comm_hardware();
        left.address = A_unk_200F44C;
        left.address_mask = left.reset_mask = WHOLE_REGISTER;
        left.sound_param = LINK_BUFFER_CLEAR_MODE;
        left.carry = 0;
        left.carry_mask = 1;
    }
    comm[state_offset] = COMM_STATE_NEXT;
    left.waiting_or_next_state = COMM_STATE_NEXT;
    return left;
}

/* link_stepCommState: one frame of the menu state in which a link ends. */
void step_comm_state(u8 *comm) {
    if (read_jump_offset00().offset_byte == LINK_MODE_VARIANT_B) {
        step_battle_frame_sub_803C612();
    }
    run_comm_step(comm, COMM_STATE_OFFSET);
}

Next link_stepCommState(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    u32 r5 = R5, r6 = R6; /* the battle frame changes them */
    step_comm_state(G(u8, R5));
    R5 = r5, R6 = r6;
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* loc_812AC2A: r7 = the offset of the state byte. r1, r3 and the carry flag stay as they are where a mask is 0. */
Next loc_812AC2A(void) {
    CommStepLeft step = run_comm_step(G(u8, R5), R7);
    R0 = step.waiting_or_next_state;
    R1 = (R1 & ~step.address_mask) | step.address;
    R2 = step.sound_param;
    R3 = (R3 & ~step.reset_mask) | (BIOS_CPU_SET_RETURN & step.reset_mask);
    SET_FLAGS_NZ(R0);
    cpu.c = (cpu.c & ~step.carry_mask) | (step.carry & step.carry_mask);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── link_stepRunScriptWaitButton_812AC80 ── */
JumpOffsetResult read_jump_offset00(void);
Rec_eStruct200BC30 *eStruct200BC30_address(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
u32 run_chatbox_text_script(u32 script_idx);
u32 read_pressed_buttons(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
void step_battle_frame_sub_803C612(void);

enum {
    LINK_STEP_MESSAGE_SHOWN = 8, /* JumpOffset02: the message is on the screen */
    LINK_STEP_LEAVE = 0xC,       /* JumpOffset02: fade out and build the menu again */
    LINK_ENDED_SCRIPT = 0x24,
    LINK_STATUS_2_SCRIPT = 0x30,
    LINK_STATUS_2 = 2, /* link status with a message of its own that no button closes */
    LINK_STATE_OPEN = 8,
    LINK_LEAVE_FADE = 0xC,
    LINK_LEAVE_FADE_FRAMES = 0x10
};

/* Stop the wireless adapter if a link is open, and show why the link has ended. */
static void show_link_message(SubMenu *menu) {
    u32 script = LINK_ENDED_SCRIPT;
    if (read_jump_offset00().offset_byte != 0) {
        request_stop_mode(0, 0);
        rfu_wait_req_complete(0);
        if (eStruct200BC30_address()->unk_0E == LINK_STATUS_2) {
            script = LINK_STATUS_2_SCRIPT;
        }
    }
    run_chatbox_text_script(script);
    menu->JumpOffset02 = LINK_STEP_MESSAGE_SHOWN;
}

/* Show the message of an ended link until A or B is pressed, then leave through a fade, or directly to the menu if no link
 * was open. */
void update_link_message(SubMenu *menu) {
    if (menu->JumpOffset02 != LINK_STEP_MESSAGE_SHOWN) {
        show_link_message(menu);
    }
    if (eStruct200BC30_address()->unk_0E != LINK_STATUS_2 && (read_pressed_buttons() & (JOYPAD_A | JOYPAD_B)) != 0) {
        if (read_jump_offset00().offset_byte != 0) {
            menu->JumpOffset02 = LINK_STEP_LEAVE;
            menu->JumpOffset03 = 0;
            set_screen_fade(LINK_LEAVE_FADE, LINK_LEAVE_FADE_FRAMES, 0);
        } else {
            update_menu_sub_state((uintptr_t)menu, (BattleObject *)menu);
        }
    }
    if (read_jump_offset00().offset_byte == LINK_STATE_OPEN) {
        step_battle_frame_sub_803C612();
    }
}

/* link_stepRunScriptWaitButton_812AC80(r5 = menu) */
Next link_stepRunScriptWaitButton_812AC80(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    update_link_message(G(SubMenu, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runSceneInitStep_812ACF0 ── */
void init_battle_scene_from_fade(SubMenu *scene);
JumpOffsetResult read_jump_offset00(void);
void step_battle_frame_sub_803C612(void);

enum { LINK_STATE_CONNECTED = 8 };

/* Leave the communication step: build the menu's scene again after the fade, and keep the link running while it is open. */
void run_scene_init_step(SubMenu *scene) {
    init_battle_scene_from_fade(scene);
    if (read_jump_offset00().offset_byte == LINK_STATE_CONNECTED) {
        step_battle_frame_sub_803C612();
    }
}

/* battle_runSceneInitStep_812ACF0(r5 = menu) */
Next battle_runSceneInitStep_812ACF0(void) {
    u32 saved_r4 = R4, scene = R5, saved_r6 = R6, saved_r7 = R7;
    run_scene_init_step(G(SubMenu, scene));
    R4 = saved_r4, R5 = scene, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_commMenuStepMatchPeerRecords_812AD04 ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
ModeCheckResult check_mode_or_link_state(void);
LinkConnectionTypes read_link_connection_type(const LinkSyncRecord *base);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);
JumpOffsetResult read_jump_offset00(void);
void step_battle_frame_sub_803C612(void);
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);

enum {
    LINK_RECORD_ALREADY_SENT = 0x10, /* bits of the link's status */
    LINK_NOTHING_RECEIVED = 8,
    COMM_MENU_LINK_LOST = 0x34, /* the steps of the communication menu */
    COMM_MENU_PAIRED = 0x3C,
    PEER_TYPE_ONE_WAY = 8, /* the two types that fit each other */
    PEER_TYPE_BOTH_WAYS = 0x10,
    BEAST_LINK_RUNNING = 8
};

/* Did both players choose connection types that fit: the same link, and one of each type, or both the second one? */
bool link_peer_types_match(SubMenu *menu) {
    const LinkState *link = eLinkState_address();
    u32 last_counter = 0; /* nobody needs it here */
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &last_counter);

    if (records == NULL) {
        return false; /* ORIGINAL_BUGS 90 */
    }
    for (u32 i = 0; i <= 1; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
    }

    LinkConnectionTypes types = read_link_connection_type(records);
    bool second_player = check_mode_or_link_state().is_set != 0;
    u32 own = second_player ? types.second : types.first;
    u32 other = second_player ? types.first : types.second;
    if (own != menu->CursorBPrev) {
        return false;
    }
    return (own == PEER_TYPE_BOTH_WAYS && (other == PEER_TYPE_ONE_WAY || other == PEER_TYPE_BOTH_WAYS)) ||
           (own == PEER_TYPE_ONE_WAY && other == PEER_TYPE_BOTH_WAYS);
}

/* Go to another step of the communication menu. */
static void set_comm_menu_step(SubMenu *menu, u32 step) {
    menu->JumpOffset01 = step;
    menu->JumpOffset02 = 0;
    menu->JumpOffset03 = 0;
}

/* One frame of waiting until the other player has chosen a fitting connection type. */
static void match_peer_records(SubMenu *menu) {
    u32 status = link_dispatch_mode_handler().status;
    u32 queue_word, row, table; /* what the drawing leaves: nobody needs it here */

    if (status == LINK_FRAME_FAILED) {
        set_comm_menu_step(menu, COMM_MENU_LINK_LOST);
    } else if (status != LINK_FRAME_WAITING) {
        if (!(status & LINK_RECORD_ALREADY_SENT)) {
            copy_link_state_to_end()->State = menu->CursorBPrev;
        }
        if (!(status & LINK_NOTHING_RECEIVED) && link_peer_types_match(menu)) {
            set_comm_menu_step(menu, COMM_MENU_PAIRED);
        }
    }

    run_wait_state_step(menu, &queue_word);
    u32 scene_step = read_jump_offset00().offset_byte;
    if (scene_step == BEAST_LINK_RUNNING) {
        step_battle_frame_sub_803C612();
    } else if (scene_step == 0) {
        sprite_drawIfFlagSet(menu, false, false, &row, &table);
    }
}

/* link_commMenuStepMatchPeerRecords_812AD04(r5 = communication menu) */
Next link_commMenuStepMatchPeerRecords_812AD04(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    match_peer_records(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── commMenu_runStateHandlerAndDraw_812ADFC ── */
void step_comm_state(u8 *comm);
SubMenu *dispatch_event_by_offset(u32 object_addr, SubMenu *menu, BattleObject *object);
void init_battle_scene_from_fade(SubMenu *scene);
JumpOffsetResult read_jump_offset00(void);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);
void step_battle_frame_sub_803C612(void);
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table);

/* Selectors of off_812AE30 (a byte offset; the ROM words, in order: 0x0812ac1b, 0x0812ae3d, 0x0812ae75). */
enum {
    RUN_LINK_STEP_COMM_STATE_812ADFC = 0,
    RUN_CHATBOX_DISPATCH_EVENT_BY_OFFSET = 4,
    RUN_BATTLE_INIT_SCENE_FROM_FADE = 8,
};

/* Run one frame of the communication menu: the handler of its step (a byte offset into the handler table), the update of
 * the waiting state, and its sprite while the link state is at 0. */
static void commMenu_runStateHandlerAndDraw(SubMenu *menu) {
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    u32 row = 0;
    u32 table = 0;
    if (read_jump_offset00().offset_byte == LINK_STATE_MENU && menu->JumpOffset02 != 0) {
        step_battle_frame_sub_803C612();
    }
    switch (menu->JumpOffset02) {
    case RUN_LINK_STEP_COMM_STATE_812ADFC:
        step_comm_state((u8 *)menu);
        break;
    case RUN_CHATBOX_DISPATCH_EVENT_BY_OFFSET:
        dispatch_event_by_offset((uintptr_t)menu, menu, (BattleObject *)menu);
        break;
    case RUN_BATTLE_INIT_SCENE_FROM_FADE:
        init_battle_scene_from_fade(menu);
        break;
    default: /* past the handler table */
        break;
    }
    run_wait_state_step(menu, &queueWord);
    if (read_jump_offset00().offset_byte == 0) {
        sprite_drawIfFlagSet(menu, false, false, &row, &table);
    }
}

/* commMenu_runStateHandlerAndDraw_812ADFC(r5 = menu) */
Next commMenu_runStateHandlerAndDraw_812ADFC(void) {
    u32 saved_r5 = R5;
    commMenu_runStateHandlerAndDraw(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchEventByOffset ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
JumpOffsetResult read_jump_offset00(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);

enum {
    EVENT_FLAG_HOLD = 0x80, /* while set, dispatch only if the release flag is also set */
    EVENT_FLAG_RELEASE = 0x08,
    EVENT_STATE_FADING = 8, /* value of JumpOffset02 once the fade is started */
    EVENT_SCREEN_FADE_TYPE = 0x0C,
    EVENT_SCREEN_FADE_STEP = 0x10
};

/* chatbox_dispatchEventByOffset: 0812AE3C-0812AE74 THUMB
 * Dispatches the chatbox event on the jump offset: either advances the menu choice
 * or starts a screen fade. Returns the event object, as the menu step may replace it. */
SubMenu *dispatch_event_by_offset(u32 object_addr, SubMenu *menu, BattleObject *object) {
    /* If the hold flag is set and the release flag is clear, there is nothing to dispatch. */
    if (chatbox_mask_eFlags(EVENT_FLAG_HOLD) != 0) {
        if (chatbox_mask_eFlags(EVENT_FLAG_RELEASE) == 0) {
            return menu;
        }
    }

    /* Otherwise, dispatch on the jump offset. */
    if (read_jump_offset00().offset_byte == 0) {
        return update_menu_sub_state(object_addr, object).objectAddr;
    }

    /* Mark the object's state fields and start the screen fade. */
    menu->JumpOffset02 = EVENT_STATE_FADING;
    menu->JumpOffset03 = 0;
    set_screen_fade(EVENT_SCREEN_FADE_TYPE, EVENT_SCREEN_FADE_STEP, 0);
    return menu;
}

/* Entry point: pass the event object to the typed function, then return to the caller.
 * The original's pop {pc} returns to the entry LR, which the callees overwrite, so save it first. */
Next chatbox_dispatchEventByOffset(void) {
    u32 return_addr = LR;
    R5 = (u32)(uintptr_t)dispatch_event_by_offset(R5, G(SubMenu, R5), G(BattleObject, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneFromFade ── */
u32 screen_fade_active_flag(void);
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state, u32 *out_zero,
                                   u32 *out_variant_byte);
u32 load_entity_jump_offset00_gfx(SubMenu *entity);
u32 hide_chatbox_visible(void);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
void zero_fill_by_word(u32 dest, u32 size);
u32 screens3_load_background_tiles(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
JumpOffsetResult read_jump_offset00(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);

enum {
    LINK_STEP_MENU_LAST = 0x14, /* steps below this one belong to the first menu */
    LINK_SCENE_READY_FIRST_MENU = 0x10,
    LINK_SCENE_READY_SECOND_MENU = 0x2C,
    LINK_CHOICE_BYTES = 0x10,
    LINK_FADE_RUNNING = 1
};

/* Once the screen has faded out, close the chatbox, build the communication menu's scene again and, if a link is open, stop
 * the wireless adapter. */
void init_battle_scene_from_fade(SubMenu *scene) {
    u32 zero, variant_byte;
    if (screen_fade_active_flag() == LINK_FADE_RUNNING) {
        return;
    }
    init_battle_scene_sub_8129248((Rec_init_battle_scene_sub_8129248_state_r5 *)scene, &zero, &variant_byte);
    load_entity_jump_offset00_gfx(scene);
    hide_chatbox_visible();
    update_menu_sub_state((uintptr_t)scene, (BattleObject *)scene);
    scene->JumpOffset03 =
        scene->JumpOffset02 < LINK_STEP_MENU_LAST ? LINK_SCENE_READY_FIRST_MENU : LINK_SCENE_READY_SECOND_MENU;
    scene->NextIndex = 0;
    zero_fill_by_word(A_unk_20251A0, LINK_CHOICE_BYTES);
    screens3_load_background_tiles();
    walk_emotion_records(scene_emotion_records, 0, 0);
    if (read_jump_offset00().offset_byte != 0) {
        request_stop_mode(0, 0);
        rfu_wait_req_complete(0);
    }
}

/* battle_initSceneFromFade(r5 = menu) */
Next battle_initSceneFromFade(void) {
    u32 saved_r4 = R4, scene = R5, saved_r6 = R6, saved_r7 = R7, saved_r11 = R11;
    init_battle_scene_from_fade(G(SubMenu, scene));
    R4 = saved_r4, R5 = scene, R6 = saved_r6, R7 = saved_r7, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── pet_tickEntitiesAndExitToMap_812AEC8 ── */
void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_run_entity_updates_sub_812AEC8(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_screen_fade_active_sub_812AEC8(void) {
    u32 result = screen_fade_active_flag();
    return ((u32)result == (u32)1);
}

u32 pet_menuExitToMap(void);
/* generated wrapper: pet_menuExitToMap_811F708 calls its typed function pet_menuExitToMap directly (C values, no guest registers) */
static inline void call_exit_to_overworld_map(void) {
    pet_menuExitToMap();
}

/* Advance all entity update handlers and the eStruct sprites, then return to the
 * overworld map unless a screen fade is currently in progress. */
static void process_tick_and_fade_exit(void) {
    call_run_entity_updates_sub_812AEC8();
    update_estruct_sprites();
    if (!call_screen_fade_active_sub_812AEC8()) {
        call_exit_to_overworld_map();
    }
}

/* pet_tickEntitiesAndExitToMap_812AEC8() -> void; output registers and flags pass through from callees. */
Next pet_tickEntitiesAndExitToMap_812AEC8(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    process_tick_and_fade_exit();
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_object_updateDispatcher_812AEE0 ── */
u32 poll_menu_sub_state(u32 menu_addr, BattleObject *menu);
void run_wait_state_step(SubMenu *menu, u32 *queue_word);

/* Selectors of off_812AEF8 (a byte offset; the ROM words, in order: 0x0812aefd). */
enum {
    RUN_CHATBOX_CHECK_MASK_POLL_INPUTS = 0,
};

/* Run the handler of the menu's current step (a byte offset into the handler table), then the update of the waiting state. */
static void update_battle_object(SubMenu *menu) {
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    switch (menu->JumpOffset02) {
    case RUN_CHATBOX_CHECK_MASK_POLL_INPUTS:
        poll_menu_sub_state((uintptr_t)menu, (BattleObject *)menu);
        break;
    default: /* past the handler table */
        break;
    }
    run_wait_state_step(menu, &queueWord);
}

/* battle_object_updateDispatcher_812AEE0(r5 = menu) */
Next battle_object_updateDispatcher_812AEE0(void) {
    u32 saved_r5 = R5;
    update_battle_object(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_checkMaskPollInputs_812AEFC ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);

/* Bits of the chatbox event word (eFlags2009F38) that the poll reads. */
enum {
    CHATBOX_FLAG_GATE = 0x80,  /* when set, the menu step also needs the allow flag */
    CHATBOX_FLAG_ALLOW = 0x08, /* lets the menu step run while the gate flag is set */
};

/* Advances the menu's choice sub-state unless the gate flag is set and the allow
 * flag is clear. Returns the menu record's address as the step leaves it, or
 * unchanged when the step is skipped. */
u32 poll_menu_sub_state(u32 menu_addr, BattleObject *menu) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_GATE) != 0 && chatbox_mask_eFlags(CHATBOX_FLAG_ALLOW) == 0) {
        return menu_addr;
    }

    return (uintptr_t)update_menu_sub_state(menu_addr, menu).objectAddr;
}

/* chatbox_checkMaskPollInputs_812AEFC(r5 = menu record) -> r5 */
Next chatbox_checkMaskPollInputs_812AEFC(void) {
    R5 = poll_menu_sub_state(R5, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── commMenu_nullsub_812AF14 ── */
/* This stub does nothing. */
static void noop_812AF14(void) {
}

Next commMenu_nullsub_812AF14(void) {
    noop_812AF14();
    RETURN_TO_CALLER();
}

/* ── scene_loadAndStartCutscene_812AF18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_load_init_refs(void);
/* generated wrapper: decomp_buildInitRefTable_812AF3C calls its typed function build_and_load_init_refs directly (C values, no guest registers) */
static inline void call_decomp_buildInitRefTable_812AF3C(void) {
    build_and_load_init_refs();
}

CopyListResult process_copy_list(const CopyListEntry *entry);

void load_decompressed_asset(void);
/* generated wrapper: loadDecompressedAsset_812AF78 calls its typed function load_decompressed_asset directly (C values, no guest registers) */
static inline void call_loadDecompressedAsset_812AF78(void) {
    load_decompressed_asset();
}

TextScriptLoadResult load_and_run_embedded_archive(void);
/* generated wrapper: textScript_loadAndRunEmbeddedArchive_812AF84 calls its typed function load_and_run_embedded_archive directly (C values, no guest registers) */
static inline void call_textScript_loadAndRunEmbeddedArchive_812AF84(void) {
    load_and_run_embedded_archive();
}

void decomp_init_refs(void);
/* generated wrapper: sprite_decompInitRefs_812AF98 calls its typed function decomp_init_refs directly (C values, no guest registers) */
static inline void call_sprite_decompInitRefs_812AF98(void) {
    decomp_init_refs();
}

void load_init_refs(void);
/* generated wrapper: sprite_decompressInitRefAssets_812AFA4 calls its typed function load_init_refs directly (C values, no guest registers) */
static inline void call_sprite_decompressInitRefAssets_812AFA4(void) {
    load_init_refs();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_scene_loadAndStartCutscene_812AF18(void) {
    hide_chatbox_visible();
}

/* Load and start a cutscene: build the init-ref table, decompress the
 * cutscene data, then run its text script, sprites and chatbox.
 * The caller's saved value is handed back unchanged. */
u32 load_and_start_cutscene(u32 saved_value) {
    call_decomp_buildInitRefTable_812AF3C();
    /* the two trailing arguments only feed the unused result */
    process_copy_list(off_812B08C);
    call_loadDecompressedAsset_812AF78();
    call_textScript_loadAndRunEmbeddedArchive_812AF84();
    call_sprite_decompInitRefs_812AF98();
    call_sprite_decompressInitRefAssets_812AFA4();
    call_chatbox_8040818_scene_loadAndStartCutscene_812AF18();
    return saved_value;
}

/* scene_loadAndStartCutscene_812AF18: inputs r10 lr, output r5 (unchanged) */
Next scene_loadAndStartCutscene_812AF18(void) {
    R5 = load_and_start_cutscene(R5);
    RETURN_TO_CALLER();
}

/* ── decomp_buildInitRefTable_812AF3C ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

enum {
    INIT_REF_SOURCE_WORDS = 24, /* 6 source records of 4 words */
    PLAIN_WORDS_PER_RECORD = 2, /* words copied unchanged after each lookup */
};

/* Build a zero-terminated list of init refs in RAM and load the data it names.
 * Each source record is { key, table index, word, word }: the key and table
 * index pick a table entry that becomes the first word of the ref, and the
 * other two words are copied unchanged. */
void build_and_load_init_refs(void) {
    u32 src_word = 0;
    u32 dst_word = 0;
    u32 slot_list; /* left by the last lookup, handed on to the loader */

    do {
        u32 key = off_812B024[src_word];
        src_word++;
        u32 table_index = off_812B024[src_word];
        src_word++;

        KeyLookup lookup = find_key_entry(key, table_index, A_unk_201D020, A_off_812B024, dst_word * sizeof(u32),
                                          src_word * sizeof(u32));
        slot_list = lookup.slotList;
        unk_201D020[dst_word] = lookup.value;
        dst_word++;

        for (int i = 0; i < PLAIN_WORDS_PER_RECORD; i++) {
            unk_201D020[dst_word] = off_812B024[src_word];
            dst_word++;
            src_word++;
        }
    } while (src_word < INIT_REF_SOURCE_WORDS);

    unk_201D020[dst_word] = 0; /* list terminator */
    process_copy_list((const CopyListEntry *)unk_201D020);
}

/* decomp_buildInitRefTable_812AF3C(); r4-r7 are left as on entry */
Next decomp_buildInitRefTable_812AF3C(void) {
    build_and_load_init_refs();
    RETURN_TO_CALLER();
}

/* ── loadDecompressedAsset_812AF78 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load the assets listed in the init-refs table at off_812B0E8 (decompressed or
 * copied to their destinations). */
void load_decompressed_asset(void) {
    process_copy_list(off_812B0E8);
}

/* loadDecompressedAsset_812AF78: thin adapter over the typed function. */
Next loadDecompressedAsset_812AF78(void) {
    load_decompressed_asset();
    RETURN_TO_CALLER();
}

/* ── textScript_loadAndRunEmbeddedArchive_812AF84 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);

/* Decompress the data listed in the copy list, then unpack the per-navi tile grid
 * for the embedded text-script archive. The result carries no data: every field
 * is zero and no caller reads it. */
TextScriptLoadResult load_and_run_embedded_archive(void) {
    TextScriptLoadResult unused = {0};

    /* the two extra arguments only pass through to results that are not used here */
    process_copy_list(byte_812B168);
    /* the text-script buffer has no typed global, only its address label */
    decompress_navi_graphic(off_812AFE4, (u8 *)eTextScript201BA20, (u32 *)eDecompBuffer2013A00);
    return unused;
}

/* textScript_loadAndRunEmbeddedArchive_812AF84 (0812AF84): no arguments. */
Next textScript_loadAndRunEmbeddedArchive_812AF84(void) {
    load_and_run_embedded_archive();
    RETURN_TO_CALLER();
}

/* ── sprite_decompInitRefs_812AF98 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Decompress and copy the sprite init reference data listed at byte_812B1A0.
 * The values the copy list leaves behind are not used by any caller. */
void decomp_init_refs(void) {
    process_copy_list(byte_812B1A0);
}

/* sprite_decompInitRefs_812AF98: takes no inputs. */
Next sprite_decompInitRefs_812AF98(void) {
    decomp_init_refs();
    RETURN_TO_CALLER();
}

/* ── sprite_decompressInitRefAssets_812AFA4 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Decompress and copy the game's initial reference assets, as listed in the ROM table byte_812B1C0. */
void load_init_refs(void) {
    /* The last two arguments are only carried through to the callee's result, which is not used here. */
    process_copy_list(byte_812B1C0);
}

/* sprite_decompressInitRefAssets_812AFA4: 0812AFA4-0812AFB0 THUMB. */
Next sprite_decompressInitRefAssets_812AFA4(void) {
    load_init_refs();
    RETURN_TO_CALLER();
}

/* ── bg_LoadFullScreenTilesAndSetup_812AFB0 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
struct sub_812B4AC_kept open_submenu_windows(u32 first, u32 second, u32 third, u32 fourth);

/* Size of the background screen in 8x8 tiles */
enum {
    SCREEN_TILE_COLUMNS = 30,
    SCREEN_TILE_ROWS = 20,
};

/* bg_LoadFullScreenTilesAndSetup_812AFB0: copies the full screen of tile IDs
 * into background block 1, then opens the battle submenu's text windows. The
 * caller's three saved values are passed in and returned unchanged. */

BgLoadSavedValues bg_LoadFullScreenTilesAndSetup(u32 kept_first, SubMenu *kept_second, u32 kept_third,
                                                 u32 kept_fourth) {
    /* Copy the whole screen of tile IDs, starting at (0,0), into block 1 */
    copy_background_tile_block(0, 0, 1, unk_201FDA0, SCREEN_TILE_COLUMNS, SCREEN_TILE_ROWS);

    /* The window setup is entered with the screen size still held as its first two values */
    open_submenu_windows(SCREEN_TILE_COLUMNS, SCREEN_TILE_ROWS, kept_third, kept_fourth);

    BgLoadSavedValues saved = {kept_first, kept_second, kept_third};
    return saved;
}

/* bg_LoadFullScreenTilesAndSetup_812AFB0: no arguments; the caller's saved values are kept */
Next bg_LoadFullScreenTilesAndSetup_812AFB0(void) {
    u32 kept_fourth = R7;
    BgLoadSavedValues saved = bg_LoadFullScreenTilesAndSetup(R4, G(SubMenu, R5), R6, kept_fourth);
    R4 = saved.kept_first;
    R5 = (u32)(uintptr_t)saved.menu;
    R6 = saved.kept_third;
    R7 = kept_fourth;
    RETURN_TO_CALLER();
}

/* ── screens3_loadBackgroundTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 redraw_text_panel(void);

enum { SCREEN_WIDTH_TILES_screens3_loadBackgroundTiles = 30, SCREEN_HEIGHT_TILES_screens3_loadBackgroundTiles = 20 };

/* Load the background tile map for this screen: copy the 30x20 tile block
 * from the tile-ID table at unk_201D120 into 32x32 block 1 at (0,0),
 * then redraw the screen's two text panels. */
u32 screens3_load_background_tiles(void) {
    copy_background_tile_block(0,           /* start column */
                               0,           /* start row */
                               1,           /* 32x32 tile block number */
                               unk_201D120, /* tile IDs */
                               SCREEN_WIDTH_TILES_screens3_loadBackgroundTiles,
                               SCREEN_HEIGHT_TILES_screens3_loadBackgroundTiles);
    return redraw_text_panel();
}

/* r10 = caller's value, passed through the callees unchanged.
 * r4-r7 are pushed/popped by the original, so restore them after the call. */
Next screens3_loadBackgroundTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = screens3_load_background_tiles();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── loadEntryPairTable_812B1DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_initEmotionTableEntry_8046670(u32 kind, u32 index, u32 value) {
    return (u32)(uintptr_t)init_emotion_table_entry((u8)kind, index, value).entry;
}

#define ENTRY_SIZE_loadEntryPairTable_812B1DC 4
#define ENTRY_LIST_END                        0xFF

/* Run one 4-byte list entry { u8 id, u8 parameter, u16 value } through the emotion
 * table setup. `slot` goes in the upper half of the third argument. Returns the
 * value the setup produces for this entry. */
static u32 init_emotion_entry(const u8 *entry, u32 slot) {
    const u16 *entry_halves = (const u16 *)entry;
    u32 id = entry[0];
    u32 param = entry[1];
    u32 value = entry_halves[1] | (slot << 16); /* second half of the entry */

    return call_battle_initEmotionTableEntry_8046670(id, param, value);
}

/* Set up the emotion table entries from a list terminated by an 0xFF id byte.
 * The first entry's result is discarded; the results of the following entries
 * are stored in order in the table at unk_20251A0, which is cleared first.
 * At least one entry after the first is always processed. */
void load_entry_pair_table(const u8 *list) {
    u32 slot = 0;

    call_ZeroFillByWord(A_unk_20251A0, ZERO_FILL_PAIR_TABLE);
    init_emotion_entry(list, 0);
    list += ENTRY_SIZE_loadEntryPairTable_812B1DC;

    do {
        u32 result = init_emotion_entry(list, slot);
        unk_20251A0[slot] = result;
        slot++;
        list += ENTRY_SIZE_loadEntryPairTable_812B1DC;
    } while (list[0] != ENTRY_LIST_END); /* next entry's id byte */
}

/* loadEntryPairTable_812B1DC(r0 = entry list) */
Next loadEntryPairTable_812B1DC(void) {
    load_entry_pair_table(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── battle_fillNextTableSlot_812B218 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_initEmotionTableEntry_8046670_sub_812B218(u32 kind, u32 index, u32 value) {
    return (u32)(uintptr_t)init_emotion_table_entry((u8)kind, index, value).entry;
}

#define SLOT_IN_USE              0x80000000u
#define EMOTION_ENTRY_BASE_FLAGS 0x01000001u
#define MENU_SLOT_EMOTION_KIND   0x1C

/* Fill the current emotion slot and advance the menu index only if empty. */
SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 entry_flags, u32 initialized) {
    u32 index = menu->NextIndex;
    u32 *slot = &unk_20251A0[index];
    u32 slot_value = *slot;

    if (slot_value != 0) {
        return (SlotInitResult){entry_flags, initialized};
    }

    entry_flags = EMOTION_ENTRY_BASE_FLAGS | (index << 16);
    u32 handle = call_battle_initEmotionTableEntry_8046670_sub_812B218(MENU_SLOT_EMOTION_KIND, index + 1, entry_flags);
    *slot = handle | SLOT_IN_USE;

    /* Return the full incremented index before truncation to the byte field. */
    u32 next_index = menu->NextIndex + 1;
    menu->NextIndex = next_index;

    return (SlotInitResult){entry_flags, 1};
}

Next battle_fillNextTableSlot_812B218(void) {
    SlotInitResult result = init_next_emotion_slot(G(SubMenu, R5), R2, R3);
    R2 = result.entry_flags;
    RETURN_TO_CALLER();
}

/* ── battle_runFrameUpdate ── */
AnimStepLeftovers step_object_anim(u8 *obj, u32 table_index, AnimStepLeftovers left);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);

/* One frame of battle updates: queue the object's current animation frame for
 * OAM and advance it, run every entity's update handler, then update the
 * entity sprites.
 * queue_word is set by the last of these calls: queue_object_oam_frame, update_estruct_sprites. */
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word) {
    *queue_word = step_object_anim(obj, anim_table_index, (AnimStepLeftovers){0, 0}).order_left;
    run_all_update_handlers();
    update_estruct_sprites_with_queue_word(queue_word);
}

/* battle_runFrameUpdate(r0 = animation table index, r5 = object) */
Next battle_runFrameUpdate(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    run_battle_frame_battle_runFrameUpdate(G(u8, R5), R0, &R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_stepWaitForStateRunUpdate ── */
u32 dispatch_menu_state(SubMenu *menu);
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);

/* battle_stepWaitForStateRunUpdate: 0812B26C-0812B288 THUMB, bn6f asm33.s:17015
 *
 * Dispatches the current menu state, then runs one frame update. The frame
 * update gets FRAME_COMMAND_MAIN if the dispatch result is one of the two
 * codes that keep it, else FRAME_COMMAND_ALT.
 */
enum {
    FRAME_COMMAND_ALT = 0x12,
    FRAME_COMMAND_MAIN = 0x13,
    DISPATCH_KEEPS_MAIN_FIRST = 0x18,
    DISPATCH_KEEPS_MAIN_SECOND = 0x1C
};

void run_wait_state_step(SubMenu *menu, u32 *queue_word) {
    u32 command = FRAME_COMMAND_MAIN;
    u32 dispatch_result = dispatch_menu_state(menu);

    if (dispatch_result != DISPATCH_KEEPS_MAIN_FIRST && dispatch_result != DISPATCH_KEEPS_MAIN_SECOND) {
        command = FRAME_COMMAND_ALT;
    }
    run_battle_frame_battle_runFrameUpdate((u8 *)menu, command, queue_word);
}

/* Returns the menu record, which the step leaves in place for the caller. */
u32 step_waitForStateRunUpdate(SubMenu *menuRecord) {
    u32 queue_word = 0;

    run_wait_state_step(menuRecord, &queue_word);
    return (uintptr_t)menuRecord;
}

/* Entry point: the menu record comes in as the context value. */
Next battle_stepWaitForStateRunUpdate(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    run_wait_state_step(G(SubMenu, R5), &R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── submenu_positionOptionSpriteByIndex ── */
u32 place_option_sprite(u32 x, u32 option_index, u32 submenu_address);

/* Bit 0 of MenuFlags suppresses positioning the option sprite. */
#define SUBMENU_SKIP_SPRITE_FLAG 1

#define OPTION_SPRITE_BASE_POS 0x78 /* x coordinate of the option sprite */

/* Position the option sprite for the option stored, doubled, at byte `index` of the submenu,
 * unless the submenu has it disabled. */
void position_option_sprite(SubMenu *submenu, u32 index) {
    const u8 *submenu_bytes = (const u8 *)submenu;

    if (!(submenu->MenuFlags & SUBMENU_SKIP_SPRITE_FLAG)) {
        place_option_sprite(OPTION_SPRITE_BASE_POS, submenu_bytes[index] >> 1, (uintptr_t)submenu);
    }
}

/* submenu_positionOptionSpriteByIndex(r0 = offset of the option byte, r5 = submenu) */
Next submenu_positionOptionSpriteByIndex(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    position_option_sprite(G(SubMenu, R5), R0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_positionOptionSprite ── */
u32 set_sprite_position_by_id(u32 x, u32 y, u32 id, u32 callerSprite);

/* submenu_positionOptionSprite: 0812B29C-0812B2C4 THUMB, bn6f asm33.s:17301
 * Entries: submenu_positionOptionSprite (0812B29C) and loc_812B2AC (0812B2AC).
 * Positions the option sprite for one submenu entry, unless the submenu's hidden bit is set. */

enum {
    SUBMENU_FLAG_HIDDEN = 0x01,  /* bit 0 of MenuFlags: submenu is hidden, leave sprites alone */
    OPTION_SPRITE_X = 0x78,      /* x coordinate of the option sprite */
    OPTION_SPRITE_Y_STEP = 0x20, /* vertical distance between options */
    OPTION_SPRITE_Y_BASE = 0x28, /* y coordinate of option 0 */
    OPTION_SPRITE_ID = 2         /* id of the sprite to move */
};

/* Moves the option sprite to the slot of option_index and returns what the sprite call leaves
 * as the caller's sprite (the submenu address is passed in for it). */
u32 place_option_sprite(u32 x, u32 option_index, u32 submenu_address) {
    u32 y = option_index * OPTION_SPRITE_Y_STEP + OPTION_SPRITE_Y_BASE;
    return set_sprite_position_by_id(x, y, OPTION_SPRITE_ID, submenu_address);
}

/* Returns the submenu address unchanged when the submenu is hidden. */
u32 position_option_sprite_submenu_positionOptionSprite(u8 *submenu, u32 option_offset) {
    const SubMenu *menu = (const SubMenu *)submenu;

    if (menu->MenuFlags & SUBMENU_FLAG_HIDDEN) {
        return (uintptr_t)submenu;
    }
    return place_option_sprite(OPTION_SPRITE_X, submenu[option_offset], (uintptr_t)submenu);
}

/* submenu_positionOptionSprite(r0 = option offset, r5 = submenu); the submenu stays in place */
Next submenu_positionOptionSprite(void) {
    position_option_sprite_submenu_positionOptionSprite(G(u8, R5), R0);
    RETURN_TO_CALLER();
}

/* loc_812B2AC(r0 = sprite x, r1 = option index, r5 = submenu); the submenu stays in place.
 * The caller's push {r4,r6,lr} is still on the guest stack, so pop it on return. */
Next loc_812B2AC(void) {
    place_option_sprite(R0, R1, R5);
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── battle_tickAnimFrameQueueOam_812B2C4 ── */
RowDrawResult draw_table_row(u32 coords, u32 packed, u32 row, const u16 *tiles, u32 table_address, u32 extra_attr);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

/* Animated record, layout as this function uses it. The byte that picks the
 * sprite's table entry sits at an offset the caller chooses. */
typedef struct {
    u8 pad_00[0x17];
    u8 Frame;      /* current animation frame */
    u8 FramesLeft; /* frames left on that animation frame */
    u8 pad_19[2];
    u8 Flags; /* ANIM_FLAG_* */
} AnimRecord;

#define ANIM_FLAG_HIDDEN 0x01 /* nothing is queued */

#define QUEUE_ATTR_HIGH   0x80000u    /* ORed into the frame's first attribute word */
#define QUEUE_ATTR_LOW    0x20004u    /* second attribute argument */
#define QUEUE_SPRITE_FLAG 0x40000000u /* extra attribute of the queued sprite */
#define QUEUE_ATTR_BASE   0x1Du       /* added to the table entry * stride */
#define QUEUE_ATTR_STRIDE 0x13u

/* What the last callee of the animation step leaves behind for the caller. */

/* Shared tail: count down the frame timer; when it runs out, advance the
 * animation table and store its new frame and timer. next_row is the index
 * the queue call returned. */
static AnimStepLeftovers count_down_anim_frame(AnimRecord *record, u32 next_row, AnimStepLeftovers left) {
    if (--record->FramesLeft != 0) {
        return left;
    }

    anim_table_read_result next = read_anim_table_byte(next_row, dword_8129180);
    record->Frame = next.index;
    record->FramesLeft = next.byte;

    /* the table read leaves the table address and the index it was given */
    left.layer_left = A_dword_8129180;
    left.order_left = next_row;
    return left;
}

/* Head of the routine: unless the object is hidden, queue the sprite for
 * the table entry at table_index, then run the frame countdown. */
AnimStepLeftovers step_object_anim(u8 *obj, u32 table_index, AnimStepLeftovers left) {
    AnimRecord *record = (AnimRecord *)obj;

    if (record->Flags & ANIM_FLAG_HIDDEN) {
        return left;
    }

    u32 attr0 = QUEUE_ATTR_HIGH | (obj[table_index] * QUEUE_ATTR_STRIDE + QUEUE_ATTR_BASE);
    RowDrawResult drawn =
        draw_table_row(attr0, QUEUE_ATTR_LOW, record->Frame, byte_8129178, A_byte_8129178, QUEUE_SPRITE_FLAG);
    left.layer_left = drawn.layer_left;
    left.order_left = drawn.order_left;
    return count_down_anim_frame(record, drawn.next_row, left);
}

void queue_object_oam_frame(u8 *obj, u32 table_index) {
    step_object_anim(obj, table_index, (AnimStepLeftovers){0, 0});
}

/* Jump-in path (locret_812B2FC): the original has no work left here, only the
 * final pop, which the adapter performs. */
static void leave_anim_step(void) {
}

/* Entry battle_tickAnimFrameQueueOam_812B2C4: the original restores r4 and r6
 * from its push, so put back the values from entry. */
Next battle_tickAnimFrameQueueOam_812B2C4(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    AnimStepLeftovers left = step_object_anim(G(u8, R5), R0, (AnimStepLeftovers){R2, R3});
    R2 = left.layer_left;
    R3 = left.order_left;
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* Entry locret_812B2FC: jumped to from other functions, which pushed {r4,r6,lr}.
 * Make the (empty) shared call, then pop the caller's frame. */
Next locret_812B2FC(void) {
    leave_anim_step();
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── battleObject_advanceChipAnimFrames_812B318 ── */
SpriteStepLeftResult step_sprite_left_and_check_offscreen(u32 dx, BattleObject *object);

enum {
    SLOT_SPRITE_STEP_X = -16 /* added to a slot sprite's X on each call */
};

/* Bit of a slot entry that marks it as locked: it is counted but not moved. */
#define SLOT_LOCKED_FLAG 0x80000000u

/* Advance the object's frame counter, then service the entry slots of unk_20251A0:
 * up to slot_count of them, a further one joining as the counter passes each
 * threshold of byte_812B394. An unlocked sprite is stepped left, and its slot is
 * cleared once it has left the screen.
 * success is 0 if a slot was cleared on this call, else 1; the result also counts
 * the empty and the locked slots visited. */
Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base) {
    BattleObject **slots = (BattleObject **)unk_20251A0; /* each entry is a sprite object */
    u32 null_count = 0;
    u32 locked_count = 0;
    u32 success = 1;

    entity_base->ContactPanelOffsetX++; /* frame counter */

    s32 joined = 1; /* number of slots that have joined, counting the current one */
    do {
        BattleObject *sprite = slots[joined - 1];

        if (sprite == NULL) {
            null_count++;
        } else if (((uintptr_t)sprite & SLOT_LOCKED_FLAG) != 0) {
            locked_count++;
        } else {
            if (step_sprite_left_and_check_offscreen(SLOT_SPRITE_STEP_X, sprite).on_screen == 0) {
                slots[joined - 1] = NULL;
                success = 0;
            }
        }

        /* the next slot has not joined yet */
        if (byte_812B394[joined] >= entity_base->ContactPanelOffsetX) {
            break;
        }

        joined++;
    } while (joined < (s32)(slot_count + 1));

    Result_812B318 out = {success, null_count, locked_count};
    return out;
}

/* battleObject_advanceChipAnimFrames_812B318(r0=slot_count, r5=entity_base) → r0,r1,r2 */
Next battleObject_advanceChipAnimFrames_812B318(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    Result_812B318 res = process_dealloc_slots(R0, G(BattleObject, R5));
    R0 = res.success;
    R1 = res.null_slots;
    R2 = res.locked_slots;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_runVariantScriptForObject_812B39C ── */
u32 run_chatbox_text_script(u32 script_idx);

/* chatbox_runVariantScriptForObject_812B39C: pick the chat script for an object and run it.
 * The script id comes from a byte table (dword_812B3B0) indexed by the
 * object's selector byte. The runner context value and the object are
 * passed through to the script runner. */
void run_object_chat_script(SubMenu *object) {
    u32 selector = object->RowIndex;
    u32 script_id = dword_812B3B0[selector];
    run_chatbox_text_script(script_id);
}

/* chatbox_runVariantScriptForObject_812B39C: r4 and r5 are inputs; r4-r6 come back from the script runner. */
Next chatbox_runVariantScriptForObject_812B39C(void) {
    run_object_chat_script(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runObjectScriptFromTable_812B3B4 ── */
u32 run_chatbox_text_script(u32 script_idx);

/* Look up the chatbox script id for the submenu's row in the table at
 * dword_812B3C8 and run that script. The caller's value and the submenu's
 * address are handed on to the script runner. */
void run_chatbox_script_for_object(SubMenu *submenu) {
    u8 script_id = dword_812B3C8[submenu->RowIndex];
    run_chatbox_text_script(script_id);
}

/* chatbox_runObjectScriptFromTable_812B3B4(r4 = arg, r5 = object) -> results left by the chatbox script */
Next chatbox_runObjectScriptFromTable_812B3B4(void) {
    run_chatbox_script_for_object(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runScriptByObjMsgId_812B3CC ── */
u32 run_chatbox_text_script(u32 script_idx);

/* Look up a script id from the byte table at dword_812B3E0, indexed by the
 * object's message id (the byte at RowIndex), and run that chatbox script.
 * The caller's value and the object are handed on to the script runner. */
void run_chatbox_script_from_object(SubMenu *object) {
    u32 script_id = dword_812B3E0[object->RowIndex];
    run_chatbox_text_script(script_id);
}

/* chatbox_runScriptByObjMsgId_812B3CC: inputs r4 r5 (r10 preserved), outputs r4 r5 r6 as left by the script */
Next chatbox_runScriptByObjMsgId_812B3CC(void) {
    run_chatbox_script_from_object(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runObjectTableScript_812B3E4 ── */
u32 run_chatbox_text_script(u32 script_idx);

/* Text script id for an object: the object's row index byte selects the table entry. */
static u32 chatbox_script_for_object(SubMenu *object) {
    u32 table_index = object->RowIndexPrev;
    return dword_812B3F8[table_index];
}

/* Runs the chatbox text script selected by the object's table entry.
 * The caller's value and the object's address are handed on to the script runner. */
void run_object_chatbox_script(SubMenu *object) {
    u32 script_id = chatbox_script_for_object(object);
    run_chatbox_text_script(script_id);
}

/* chatbox_runObjectTableScript_812B3E4(r4 = arg, r5 = object): runs the object's chatbox script.
 * r0/r1 are clobbers, so nothing is written back; flags and r2-r7 come from the callee. */
Next chatbox_runObjectTableScript_812B3E4(void) {
    run_object_chatbox_script(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runTableScriptFromObj_812B3FC ── */
u32 run_chatbox_text_script(u32 script_idx);

/* Reads a script id from the byte table at A_dword_812B410, indexed by the chatbox's
 * reset flag byte, and runs that script in the chatbox with the given text context.
 * Returns the text context it was given. */
u32 run_table_script(u32 text_context, Chatbox *chatbox) {
    u32 table_index = chatbox->ResetFlag;
    u32 script_id = dword_812B410[table_index]; /* Script id table */
    run_chatbox_text_script(script_id);
    return text_context;
}

/* chatbox_runTableScriptFromObj_812B3FC(r4, r5, r10, lr) -> leaves r2-r7, c, v, lr as the callee does */
Next chatbox_runTableScriptFromObj_812B3FC(void) {
    run_table_script(R4, G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── battle_selectTarget_812B414 ── */
u32 run_chatbox_text_script(u32 script_idx);

enum {
    SELECT_TARGET_SCRIPT = 0x23,      /* "Target selected" dialogue */
    TARGET_SELECT_JUMP_OFFSET = 0x0C, /* submenu jump offset set when a target is selected */
    TARGET_SELECT_FLAG = 1
};

/* Switches the submenu to its target-selected step, then runs the prompt script.
 * The script value and the submenu address are handed on to the script runner. */
void battle_selectTarget(SubMenu *menu) {
    menu->JumpOffset01 = TARGET_SELECT_JUMP_OFFSET;
    menu->JumpOffset02 = 0;
    menu->JumpOffset03 = 0;
    menu->MenuFlags |= TARGET_SELECT_FLAG;
    run_chatbox_text_script(SELECT_TARGET_SCRIPT);
}

/* battle_selectTarget_812B414: inputs r4 r5, outputs r4 r5 r6 (left as the script runner leaves them) */
Next battle_selectTarget_812B414(void) {
    battle_selectTarget(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812B430 ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

#define PANEL_FIRST_TEXT_VRAM  0x06007200u
#define PANEL_SECOND_TEXT_VRAM 0x06007480u

enum {
    PANEL_FIRST_TEXT = 0x20,
    PANEL_SECOND_TEXT = 0x21,
    PANEL_TEXT_WIDTH = 10,
    PANEL_TEXT_HEIGHT = 2, /* tiles */
    PANEL_BACKGROUND = 2,
    PANEL_FIRST_COLUMN = 16,
    PANEL_FIRST_ROW = 4,
    PANEL_SECOND_COLUMN = 17,
    PANEL_SECOND_ROW = 6
};

/* Draw the panel's two lines of text, and hand the saved position on to the player's record.
 * Returns the address after the last tile numbers. */
u32 redraw_text_panel(void) {
    const Rec_redraw_text_panel_src *saved = (const Rec_redraw_text_panel_src *)eToolkit.S2001c04_Ptr;
    Rec_redraw_text_panel_dst *record = (Rec_redraw_text_panel_dst *)eToolkit.Unk200a220_Ptr;

    render_text_entry(eTextScript201BA20, PANEL_FIRST_TEXT, A_byte_2017A00, PANEL_FIRST_TEXT_VRAM, PANEL_TEXT_WIDTH, 1,
                      A_dword_86B7AE0, 0);
    record->unk_08 = saved->unk_08;
    record->unk_0C = saved->unk_0A;
    render_text_entry(eTextScript201BA20, PANEL_SECOND_TEXT, A_eTextGfxRenderBuffer, PANEL_SECOND_TEXT_VRAM,
                      PANEL_TEXT_WIDTH, 1, A_dword_86B7AE0, 0);

    copy_background_tile_block(PANEL_FIRST_COLUMN, PANEL_FIRST_ROW, PANEL_BACKGROUND, (u16 *)(uintptr_t)A_byte_8129188,
                               PANEL_TEXT_WIDTH, PANEL_TEXT_HEIGHT);
    return copy_background_tile_block(PANEL_SECOND_COLUMN, PANEL_SECOND_ROW, PANEL_BACKGROUND,
                                      (u16 *)(uintptr_t)A_byte_81291B0, PANEL_TEXT_WIDTH, PANEL_TEXT_HEIGHT)
        .tile_ptr;
}

/* sub_812B430() -> r3 */
Next sub_812B430(void) {
    R3 = redraw_text_panel();
    RETURN_TO_CALLER();
}

/* ── battle_submenuOpenTextWindows_812B4AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

/* Text window IDs and the layout of the two submenu windows:
 * window A is 4 columns wide, window B is 6, both 2 rows tall,
 * and both start at column 0x0A on row 2. */
enum {
    SUBMENU_WINDOW_A_ID = 0x10,
    SUBMENU_WINDOW_B_ID = 0x11,
    SUBMENU_WINDOW_A_COLUMNS = 4,
    SUBMENU_WINDOW_B_COLUMNS = 6,
    SUBMENU_WINDOW_ROWS = 2,
    SUBMENU_WINDOW_COLUMN = 0xA,
    SUBMENU_WINDOW_ROW = 2,
};

/* The window-enqueue routine trashes the caller's preserved registers even though
 * this function must preserve them, so their entry values round-trip through the adapter. */

/* Queue the two text windows of the submenu, then hand back the preserved values. */
struct sub_812B4AC_kept open_submenu_windows(u32 first, u32 second, u32 third, u32 fourth) {
    call_call_sub_3005EBA(SUBMENU_WINDOW_A_ID, SUBMENU_WINDOW_A_COLUMNS, SUBMENU_WINDOW_ROWS, 0, SUBMENU_WINDOW_COLUMN,
                          SUBMENU_WINDOW_ROW);
    call_call_sub_3005EBA(SUBMENU_WINDOW_B_ID, SUBMENU_WINDOW_B_COLUMNS, SUBMENU_WINDOW_ROWS, 0, SUBMENU_WINDOW_COLUMN,
                          SUBMENU_WINDOW_ROW);
    struct sub_812B4AC_kept kept = {first, second, third, fourth};
    return kept;
}

/* battle_submenuOpenTextWindows_812B4AC: open the submenu's two windows, then return to the caller.
 * r4-r7 are preserved by the original (it saves and restores them around the
 * calls), so the adapter hands them in and writes the unchanged values back. */
Next battle_submenuOpenTextWindows_812B4AC(void) {
    struct sub_812B4AC_kept kept = open_submenu_windows(R4, R5, R6, R7);
    R4 = kept.first;
    R5 = kept.second;
    R6 = kept.third;
    R7 = kept.fourth;
    RETURN_TO_CALLER();
}

/* ── sprite_drawIfFlagSet_812B504 ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

/* sprite_drawIfFlagSet: if the menu's "draw sprite" flag is set, queue its OAM
 * table row with fixed arguments. Otherwise nothing is drawn. */

#define MENU_FLAG_DRAW_SPRITE 0x10       /* bit: draw this menu's sprite */
#define OAM_DRAW_ATTR01       0xC80008   /* fixed attribute pair 0/1 for the draw row */
#define OAM_DRAW_ATTR2        0x20004    /* fixed attribute 2 for the draw row */
#define OAM_DRAW_EXTRA        0x80004000 /* fixed extra argument for the draw row */

/* Carry and overflow as the caller finds them. */

/* `row` and `table` change only when the sprite is drawn: they are left for the
 * caller unless the queueing code replaces them. */
SpriteDrawFlags sprite_drawIfFlagSet(const SubMenu *menu, bool carry, bool overflow, u32 *row, u32 *table) {
    SpriteDrawFlags flags = {carry, overflow};

    if (menu->MenuFlags & MENU_FLAG_DRAW_SPRITE) {
        u32 leftover = 0;

        *row = 0;
        *table = A_dword_8129184;
        queue_oam_from_table_row(OAM_DRAW_ATTR01, OAM_DRAW_ATTR2, 0, dword_8129184, OAM_DRAW_EXTRA, &leftover);
        flags.carry = false;
        flags.overflow = false;
    }
    return flags;
}

Next sprite_drawIfFlagSet_812B504(void) {
    u32 saved = R4;
    SpriteDrawFlags flags = sprite_drawIfFlagSet(G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG(), &R2, &R3);
    R4 = saved;
    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── loadEntityJumpOffset00Gfx_812B530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00(void) {
    return read_jump_offset00().offset_byte;
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    DECOMP_HEADER_BYTES = 4,        /* the tiles start this far into the decompressed data */
    JUMP_GFX_VRAM_DEST = 0x6014700, /* VRAM address the tiles are uploaded to */
    JUMP_GFX_SIZE_BYTES = 0x100,    /* size of the uploaded graphics slot */
    ENTITY_FLAG_JUMP00_GFX = 0x10   /* set once the jump-offset-00 graphics are queued */
};

/* Looks up the jump-offset-00 graphics source, decompresses it into the shared
 * decompression buffer, queues it for upload to VRAM, and sets the flag bit
 * in the entity's flags byte. Returns the size of the queued upload. */
u32 load_entity_jump_offset00_gfx(SubMenu *entity) {
    u32 table_offset = call_eStruct200BC30_getJumpOffset00();
    u32 src = off_812B55C[table_offset / sizeof(*off_812B55C)];
    u32 decomp_buf = A_eDecompBuffer2013A00;

    bios_lz77_unpack((const void *)(uintptr_t)src, decomp_buf);
    queue_eight_word_transfer(decomp_buf + DECOMP_HEADER_BYTES, JUMP_GFX_VRAM_DEST, JUMP_GFX_SIZE_BYTES);

    entity->MenuFlags |= ENTITY_FLAG_JUMP00_GFX;
    return JUMP_GFX_SIZE_BYTES;
}

Next loadEntityJumpOffset00Gfx_812B530(void) {
    load_entity_jump_offset00_gfx(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAnimationFromState ── */
SetEntityAnimResult set_entity_animation(u32 animation, u32 entity);

/* object_setAnimationFromState: 0812B5AC-0812B5C8 THUMB, bn6f asm33.s:17810
 *
 * Picks an animation from the entity's state byte:
 * 0x14 -> animation 4, 0x18 -> animation 5, otherwise 7.
 * Then plays it with a second argument of 0. */
enum {
    STATE_PLAYS_ANIM_A = 0x14,
    STATE_PLAYS_ANIM_B = 0x18,
    ANIM_STATE_A = 4,
    ANIM_STATE_B = 5,
    ANIM_DEFAULT = 7,
};

SetEntityAnimResult set_animation_from_state(SubMenu *entity) {
    u32 animation;

    if (entity->JumpOffset02 == STATE_PLAYS_ANIM_A) {
        animation = ANIM_STATE_A;
    } else if (entity->JumpOffset02 == STATE_PLAYS_ANIM_B) {
        animation = ANIM_STATE_B;
    } else {
        animation = ANIM_DEFAULT;
    }

    return set_entity_animation(animation, 0);
}

/* Thin adapter: passes on the third result and the flags of the animation change,
 * and keeps the saved registers as they were on entry. */
Next object_setAnimationFromState(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    SetEntityAnimResult res = set_animation_from_state(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
