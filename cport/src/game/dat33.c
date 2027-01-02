/*
 * dat33.c: readable functions of bn6f dat33.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── commMenu_runSubStateAndUpdateSprites_812C2C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1;
} call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){R0, R1};
}

typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result
call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){
        R0, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* commMenu_runSubStateAndUpdateSprites_812C2C0 (0812C2C0): chip-pack section step.
 * Runs the section handler selected by the record's byte at +2 from the
 * handler table, then the two common update passes. If the jump offset is
 * nonzero, resets the custom chip cursor state. Returns the final r0 and the
 * value that the original's last cmp compared against zero. */
typedef struct {
    u32 result;      /* final r0 */
    u32 jump_offset; /* r0 of eStruct200BC30_getJumpOffset00 */
} ChipSectionStepResult;

/* register form: calls a section handler through a code address
 * (mov lr, pc; bx r0). The handler's own r0 result is not used. */
static void run_section_handler(u32 handler) {
    GUEST_CALL_ADDR(handler);
}

static ChipSectionStepResult chipPackSectionStep(Rec_chipPackSectionStep_record *record) {
    ChipSectionStepResult out;

    /* The table is indexed by the raw byte, not a scaled index. */
    u32 section_index = record->unk_02;
    u32 handler = off_812C2EC[section_index / sizeof(*off_812C2EC)];
    run_section_handler(handler);

    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();

    out.jump_offset = call_eStruct200BC30_getJumpOffset00().r0;
    if (out.jump_offset == 0) {
        out.result = out.jump_offset;
        return out;
    }
    /* Nonzero offset: reset the custom chip cursor state. Its flags are
     * the ones the original leaves when this path is taken (see the note
     * in the adapter). */
    out.result = call_battleObject_setupCustomChipCursorState_803C59C(0, 0).r0;
    return out;
}

/* Known gap: the original's cmp sets the flags only on the zero-offset path.
 * On the nonzero path it leaves the flags from the battleObject call, which
 * a thin adapter cannot reproduce without branching. The SET_FLAGS_CMP below
 * is exact on the zero path. Verify the nonzero path against the tests. */
Next commMenu_runSubStateAndUpdateSprites_812C2C0(void) {
    ChipSectionStepResult step = chipPackSectionStep(G(Rec_chipPackSectionStep_record, R5));
    R0 = step.result;
    SET_FLAGS_CMP(step.jump_offset, 0);
    RETURN_TO_CALLER();
}

/* ── link_waitForBothRecordsDcThenInitChipPack_812C320 ── */
LinkFrameResult link_dispatch_mode_handler(void);
void t4_enterTextState1C(SubMenu *menu);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
LinkSyncRecord *get_link_state_unk38(void);
u32 screen_fade_active_flag(void);
void init_battle_screen(SubMenu *menu);
ClearSelectedEntryResult clear_selected_entry(void);

enum { PLAYER_COUNT = 2, TEXT_PARAM = 0xC, STEP_LOADED = 4 };

/* Do both records carry the word and the mode id of our own link state, and the value this step waits for? */
static bool both_records_match(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId ||
            records[i].unk_0A != LINK_VALUE_FEDC) {
            return false;
        }
    }
    return true;
}

/* Send FEDC; when both players' records match and hold it too, and no screen fade runs, set up the chip pack screen. */
static void check_both_records(SubMenu *menu) {
    menu->MenuFlags = 0;
    menu->TextParam = TEXT_PARAM;
    u32 status = link_dispatch_mode_handler().status;
    if (status == LINK_FRAME_FAILED) {
        t4_enterTextState1C(menu);
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        menu->CursorBPrev = 0;
        outgoing->State = 0;
        outgoing->unk_0A = LINK_VALUE_FEDC;
    }
    if (status & LINK_FRAME_SKIP_CHECK) {
        return;
    }
    const LinkState *link = eLinkState_address();
    const LinkSyncRecord *records = scan_and_advance(get_link_state_unk38(), menu);
    if (records == NULL) {
        return;
    }
    if (!both_records_match(records, link) || screen_fade_active_flag() == 1) {
        return;
    }
    menu->JumpOffset02 = STEP_LOADED;
    menu->PetSlot = 0;
    menu->ListRow = LINK_VALUE_FEDC;
    init_battle_screen(menu);
    clear_selected_entry();
}

/* link_waitForBothRecordsDcThenInitChipPack_812C320: r5 = the menu; r4 to r7 end as they were. */
Next link_waitForBothRecordsDcThenInitChipPack_812C320(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    check_both_records(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_linkSelectionStep_812C3BC ── */
u32 pack_cell_entry(void);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
JumpOffsetResult read_jump_offset00(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 compare_link_states(const LinkSyncRecord *records);
void finish_comm_screen_step(Rec_finish_comm_screen_step_commScreen *commScreen, S200BC50 *battle);
u32 run_chatbox_text_script(u32 script_idx);
ModeCheckResult check_mode_or_link_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void t4_enterTextState1C(SubMenu *menu);
u32 screen_fade_active_flag(void);
ConfirmCancelListState submenu_confirmOrCancel(SubMenu *row, u32 sound_param, ConfirmCancelListState list);
u32 run_npc_dialog_41(u8 dialogParam, T4BattleObject *npc);
void clear_selected_field_elements(void);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);
saved_regs draw_submenu_screen_element(u32 held_first, u32 held_second, u32 held_third, u32 held_fourth);

enum {
    SELECTING_PLAYERS = 2,
    TEXT_PARAM_LINK_SELECTION = 0xC,
    TEXT_PARAM_RESULT = 4,
    TEXT_PARAM_OTHER_RESULT = 3,
    NPC_DIALOG_PARAM_submenu_linkSelectionStep_812C3BC = 4,
    STATE_LIMIT = 0xB560,    /* highest record value that can still be compared */
    LAST_RANKED_OUTCOME = 2, /* outcomes up to here finish the comm screen step */
    OUTCOME_WITHOUT_SCRIPT = 2,
    OUTCOME_UNDECIDED = 0xFF,
    MENU_FLAG_STEP_FINISHED = 0x10,
    RESULT_TEXT_SCRIPT = 0x40,
    CHOICE_WITH_OWN_RESULT_TEXT = 8,
    CHOICE_AFTER_RESULT = 0x10,
    CHOICE_CONFIRMED = 2,
    STEP_FADE_submenu_linkSelectionStep_812C3BC = 8,
    FADE_KIND_submenu_linkSelectionStep_812C3BC = 0xC,
    FADE_SPEED_submenu_linkSelectionStep_812C3BC = 0x10
};

/* Words handed on to the screen drawing routines, which keep them while they draw. */
typedef struct {
    u32 progress;              /* the link status, then the address of the record in use */
    u32 link_address;          /* our link state, once it has been looked up */
    u32 second_record_address; /* the second player's record, once the records exist */
} DrawContext;

/* Do both records carry the word and the mode id of our own link state? */
static bool both_records_match_submenu_linkSelectionStep_812C3BC(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < SELECTING_PLAYERS; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
    }
    return true;
}

/* Send our selection, then act on the two players' records.
 * The list state changes only when the confirm/cancel input is processed. */
static ConfirmCancelListState update_link_records(SubMenu *screen, u32 status, DrawContext *context,
                                                  ConfirmCancelListState list) {
    context->progress = status;

    /* Publish the current communication state and selection. */
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = screen->CursorBPrev;
        outgoing->unk_0A = screen->ListRow;
    }

    if (status & LINK_FRAME_SKIP_CHECK) {
        if (read_jump_offset00().offset_byte == 0) {
            run_npc_dialog_41(NPC_DIALOG_PARAM_submenu_linkSelectionStep_812C3BC, (T4BattleObject *)screen);
        }
        return list;
    }

    const LinkState *link = eLinkState_address();
    context->link_address = (uintptr_t)link;
    u32 counter_slot = 0;
    LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), screen, &counter_slot);
    if (records == NULL) {
        context->progress = -1;
        return list;
    }
    context->progress = (uintptr_t)records;
    context->second_record_address = (uintptr_t)&records[1];

    /* Both player records must match the current link session. */
    if (!both_records_match_submenu_linkSelectionStep_812C3BC(records, link)) {
        return list;
    }

    if (records[0].unk_0A <= STATE_LIMIT && records[1].unk_0A <= STATE_LIMIT) {
        u32 outcome = compare_link_states(records);

        if ((s32)outcome <= LAST_RANKED_OUTCOME) {
            finish_comm_screen_step((Rec_finish_comm_screen_step_commScreen *)screen, (S200BC50 *)&records[1]);
            screen->MenuFlags |= MENU_FLAG_STEP_FINISHED;
            screen->TextParam = TEXT_PARAM_RESULT;

            if (outcome != OUTCOME_WITHOUT_SCRIPT) {
                run_chatbox_text_script(RESULT_TEXT_SCRIPT);
                screen->TextParam =
                    screen->CursorBPrev == CHOICE_WITH_OWN_RESULT_TEXT ? TEXT_PARAM_RESULT : TEXT_PARAM_OTHER_RESULT;
                screen->CursorBPrev = CHOICE_AFTER_RESULT;
            }
            return list;
        }

        if (outcome != OUTCOME_UNDECIDED) {
            const LinkSyncRecord *selected = check_mode_or_link_state().is_set ? &records[1] : &records[0];
            context->progress = (uintptr_t)selected;
            if (selected->unk_0A == LINK_VALUE_FEDC) {
                return list;
            }

            /* Advance the communication screen and start the fade. */
            screen->JumpOffset02 = STEP_FADE_submenu_linkSelectionStep_812C3BC;
            screen->JumpOffset03 = 0;
            LinkSyncRecord *next = copy_link_state_to_end();
            screen->CursorBPrev = CHOICE_CONFIRMED;
            next->State = CHOICE_CONFIRMED;
            set_screen_fade(FADE_KIND_submenu_linkSelectionStep_812C3BC, FADE_SPEED_submenu_linkSelectionStep_812C3BC,
                            0);
            return list;
        }
    }

    if (screen_fade_active_flag() != 1) {
        /* the sound parameter is the record limit, as the original passes it */
        list = submenu_confirmOrCancel(screen, STATE_LIMIT, list);
    }
    return list;
}

static ConfirmCancelListState update_link_screen(SubMenu *screen, DrawContext context, ConfirmCancelListState list) {
    screen->TextParam = TEXT_PARAM_LINK_SELECTION;
    screen->ListRow = pack_cell_entry();

    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_FRAME_FAILED) {
        t4_enterTextState1C(screen);
    } else if (status != LINK_FRAME_WAITING) {
        list = update_link_records(screen, status, &context, list);
    }

    /* Redraw the chip pack screen on every path. */
    clear_selected_field_elements();
    SavedRegs_battle_renderChipPackScreenTilemap drawing = {context.progress, (uintptr_t)screen, context.link_address,
                                                            context.second_record_address};
    render_chip_pack_screen(drawing);
    draw_submenu_screen_element(context.progress, (uintptr_t)screen, context.link_address,
                                context.second_record_address);
    return list;
}

/* The list's wrap value is not written back: the original ends with what the callees left there. */
Next submenu_linkSelectionStep_812C3BC(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    ConfirmCancelListState list = {R9, R12};
    list = update_link_screen(G(SubMenu, saved5), (DrawContext){saved4, saved6, saved7}, list);
    R9 = list.lastRow;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── submenu_runStateHandler_812C4E8 ── */
void update_link_dialog(u32 r4, SubMenu *menu, u32 r6);
void update_link_exchange(SubMenu *screen);
LinkStepResult_link_stepCheckTwoRecords812C708 run_link_step(u32 r3, u32 r4, SubMenu *object);

/* Byte offsets of the submenu's link steps in its handler table. */
enum { STEP_LINK_DIALOG = 0, STEP_LINK_DIALOG_REPEAT = 4, STEP_LINK_EXCHANGE = 8, STEP_CHECK_TWO_RECORDS = 12 };

/* Run the link handler for the submenu's current step.
 * The arguments other than the menu are handed on to the handler unchanged. */
static void dispatch_state_handler(u32 dispatchArg, u32 context, SubMenu *menu, u32 linkArg) {
    switch (menu->JumpOffset03) {
    case STEP_LINK_DIALOG:
    case STEP_LINK_DIALOG_REPEAT:
        update_link_dialog(context, menu, linkArg);
        break;
    case STEP_LINK_EXCHANGE:
        update_link_exchange(menu);
        break;
    case STEP_CHECK_TWO_RECORDS:
        run_link_step(dispatchArg, context, menu);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* submenu_runStateHandler_812C4E8(r5 = submenu); r4-r7 are kept across the handler */
Next submenu_runStateHandler_812C4E8(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    dispatch_state_handler(R3, R4, G(SubMenu, R5), R6);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── submenu_updateLinkFadeState_812C50C ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
JumpOffsetResult read_jump_offset00(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
void enter_text_state(SubMenu *menu);
saved_regs draw_submenu_screen_element(u32 held_first, u32 held_second, u32 held_third, u32 held_fourth);
u32 screen_fade_active_flag(void);
RestoredRegs_t4_restoreBgTilemapAfterBattle restore_bg_tilemap_after_battle(u32 entry_r4, SubMenu *entry_r5,
                                                                            u32 entry_r6, u32 entry_r7);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 run_npc_dialog_41(u8 dialogParam, T4BattleObject *npc);

#define NO_RECORDS_WORD 0xFFFFFFFF /* what the record scan gives when it finds no records */

enum {
    PLAYER_COUNT_submenu_updateLinkFadeState_812C50C = 2,
    TEXT_PARAM_submenu_updateLinkFadeState_812C50C = 0x13,
    FADE_STEP_RESTORED = 4,
    FADE_STEP_DONE = 8,
    SENT_STATE_DONE = 4, /* link state sent once the fade step is over */
    FADE_KIND_submenu_updateLinkFadeState_812C50C = 8,
    FADE_SPEED_submenu_updateLinkFadeState_812C50C = 0x10,
    NPC_DIALOG_PARAM = 8,
    RECORD_VALUE_MAX = 0xB560
};

/* Do both players' records match our link state, with a state set and a value in range? */
static bool both_records_ready(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_submenu_updateLinkFadeState_812C50C; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId || records[i].State == 0 ||
            records[i].unk_0A > RECORD_VALUE_MAX) {
            return false;
        }
    }
    return true;
}

/* Rebuild the background after battle and start the fade. */
static void restore_screen_and_fade(SubMenu *menu, u32 restore_first, u32 restore_third) {
    /* the restore only hands these words back; nothing here reads its result */
    restore_bg_tilemap_after_battle(restore_first, menu, restore_third, 0);
    menu->JumpOffset03 = FADE_STEP_RESTORED;
    set_screen_fade(FADE_KIND_submenu_updateLinkFadeState_812C50C, FADE_SPEED_submenu_updateLinkFadeState_812C50C, 0);
}

/* Per-frame handler of the link dialog state. */
void update_link_dialog(u32 restore_first, SubMenu *menu, u32 restore_third) {
    menu->TextParam = TEXT_PARAM_submenu_updateLinkFadeState_812C50C;
    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_FRAME_FAILED) {
        enter_text_state(menu);
        restore_screen_and_fade(menu, restore_first, restore_third);
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }

    if (!(status & LINK_FRAME_SKIP_SEND)) {
        /* send the menu's choice to the other player */
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow;
    }

    if (status & LINK_FRAME_SKIP_CHECK) {
        if (read_jump_offset00().offset_byte == 0) {
            run_npc_dialog_41(NPC_DIALOG_PARAM, (T4BattleObject *)menu);
        }
        return;
    }

    const LinkState *link = eLinkState_address();
    const LinkSyncRecord *records = scan_and_advance(get_link_state_unk38(), menu);
    if (records != NULL) {
        /* the game checks the records here, but carries on the same way either way */
        (void)both_records_ready(records, link);
    }
    u32 records_word = records != NULL ? (uintptr_t)records : NO_RECORDS_WORD;
    u32 link_word = (uintptr_t)link;

    if (menu->JumpOffset03 == 0) {
        draw_submenu_screen_element(records_word, (uintptr_t)menu, link_word, 0);
    }

    if (screen_fade_active_flag() == 1) {
        return;
    }

    if (menu->JumpOffset03 != FADE_STEP_RESTORED) {
        restore_screen_and_fade(menu, records_word, link_word);
        return;
    }
    menu->JumpOffset03 = FADE_STEP_DONE;
    menu->CursorBPrev = SENT_STATE_DONE;
}

Next submenu_updateLinkFadeState_812C50C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_link_dialog(R4, G(SubMenu, R5), R6);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordCodesOrCancelStep_812C5D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r5, r7, r10;
} call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0
call_link_dispatchModeHandler_803EAE4_sub_812C5D0(void) {
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0){R0, R1, R2, R5, R7, R10};
}

typedef struct {
    Rec_check_link_cancel_outgoing *r0;
    u32 r4;
    bool z, n, c, v;
} call_camera_copyLinkStateToEnd_result_sub_812C5D0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812C5D0 call_camera_copyLinkStateToEnd_sub_812C5D0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812C5D0){
        G(Rec_check_link_cancel_outgoing, R0), R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_812C5D0(void) {
    return read_jump_offset00().offset_byte;
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812C5D0(void) {
    LinkState *result = eLinkState_address();
    return G(LinkState, ((u32)(uintptr_t)result));
}

LinkSyncRecord *get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812C5D0(void) {
    return (u32)(uintptr_t)get_link_state_unk38();
}

typedef struct {
    u32 r0, r2, r3, r6, r7;
} call_sub_81323B0_result_sub_812C5D0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C5D0 call_sub_81323B0_sub_812C5D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C5D0){R0, R2, R3, R6, R7};
}

typedef struct {
    u32 r0, r2, r3, r4;
    SubMenu *r5;
    u32 r6, r7;
} call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0
call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0){R0, R2, R3, R4, G(SubMenu, R5),
                                                                                     R6, R7};
}

void finish_comm_screen_step(Rec_finish_comm_screen_step_commScreen *commScreen, S200BC50 *battle);
/* generated wrapper: rfu_finishCommScreenStep calls its typed function finish_comm_screen_step directly (C values, no guest registers) */
static inline void call_rfu_finishCommScreenStep_sub_812C5D0(Rec_finish_comm_screen_step_commScreen *commScreen,
                                                             S200BC50 *battle) {
    finish_comm_screen_step(commScreen, battle);
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7;
} call_e_compareLinkStates_result_sub_812C5D0;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812C5D0 call_e_compareLinkStates_sub_812C5D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812C5D0){R0, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_sub_812D204_result;
/* register form: generated wrapper: link_initState10FromTwoHalfwords_812D204 has no typed C interface yet */
static inline call_sub_812D204_result call_sub_812D204(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(link_initState10FromTwoHalfwords_812D204);
    return (call_sub_812D204_result){R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

void t4_enterTextState1C(SubMenu *menu);
/* generated wrapper: t4_transitionToTextState1C calls its typed function t4_enterTextState1C directly (C values, no guest registers) */
static inline void call_t4_transitionToTextState1C_sub_812C5D0(SubMenu *menu) {
    t4_enterTextState1C(menu);
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_812C5D0(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_812C5D0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_812C5D0(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline void call_npc_runDialog41_sub_812C5D0(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_runDialog41);
}

enum { LINK_RECORD_SIZE = 0x10, LINK_REMOTE_EXIT = 0xFEDB, LINK_LOCAL_EXIT = 0xFEDC, LINK_VALUE_LIMIT = 0x3560 };

/* register form: The button test replaces N/Z but preserves C/V from
 * the preceding comparison. Other exits retain all four callee flags. */
static void check_link_cancel(SubMenu *screen, u32 value, u32 progress, u32 compared, u32 expected) {
    SET_FLAGS_CMP(compared, expected);
    R2 = value;
    R3 = progress;

    if (call_IsButtonPressed_sub_812C5D0(JOYPAD_B)) {
        return;
    }

    call_PlaySoundEffect_sub_812C5D0(SOUND_EXIT_SUBMENU, value);
    call_SetScreenFade_sub_812C5D0(0x0C, 0x10);

    ST8((u32)(uintptr_t)screen + 2, 0x0C);
    ST8((u32)(uintptr_t)screen + 0x14, 0);
    ST16((u32)(uintptr_t)screen + 0x2A, LINK_LOCAL_EXIT);
    ST16((u32)(uintptr_t)screen + 0x26, 0);

    /* Publish the cancellation to the other player. */
    Rec_check_link_cancel_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812C5D0().r0;
    ST16((u32)(uintptr_t)outgoing + 8, LD16((u32)(uintptr_t)screen + 0x26));
    ST16((u32)(uintptr_t)screen + 0x2A, LINK_LOCAL_EXIT);
    ST16((u32)(uintptr_t)outgoing + 0x0A, LINK_LOCAL_EXIT);
    R1 = LINK_LOCAL_EXIT;
}

/* register form: Several early exits return a comparison's flags and
 * partially updated registers, while others forward a callee's results.
 * The link-state address and record bounds also live across guest calls
 * in registers omitted from their generated argument lists. */
void update_link_exchange(SubMenu *screen) {
    ST8((u32)(uintptr_t)screen + 0x10, 0x13);

    call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812C5D0();
    u32 mode = dispatch.r0;

    if (mode == 4) {
        call_t4_transitionToTextState1C_sub_812C5D0(screen);
        return;
    }
    if (mode == 1) {
        SET_FLAGS_CMP(mode, 1);
        return;
    }

    /* Publish the local selection unless transmission is suspended. */
    R4 = mode;
    if (!(mode & 0x10)) {
        Rec_check_link_cancel_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812C5D0().r0;
        ST16((u32)(uintptr_t)outgoing + 8, LD16((u32)(uintptr_t)screen + 0x26));
        ST16((u32)(uintptr_t)outgoing + 0x0A, LD16((u32)(uintptr_t)screen + 0x2A) & 0x7FFF);
        R2 = 0x8000;
    }

    if (mode & 8) {
        u32 offset = call_eStruct200BC30_getJumpOffset00_sub_812C5D0();
        SET_FLAGS_CMP(offset, 0);
        if (offset == 0) {
            call_npc_runDialog41_sub_812C5D0(8, mode, screen);
        }
        return;
    }

    LinkState *link = call_link_getELinkStateAddress_803E8F8_sub_812C5D0();
    R6 = (u32)(uintptr_t)link;
    u32 selection = call_get_eLinkStateUnk38_sub_812C5D0();
    call_sub_81323B0_result_sub_812C5D0 lookup = call_sub_81323B0_sub_812C5D0(selection, (u32)(uintptr_t)screen);
    u32 records = lookup.r0;

    R4 = records;
    if (records == 0xFFFFFFFFu) {
        check_link_cancel(screen, lookup.r2, lookup.r3, records, 0xFFFFFFFFu);
        return;
    }

    /* Both records must belong to this link session. */
    u32 last = records + LINK_RECORD_SIZE;
    u32 progress = 8;
    u32 record = records;
    u32 value = 0;
    R7 = last;

    do {
        u32 session = LD32(record + 4);
        value = LD32((u32)(uintptr_t)link + 0x1C);
        if (session != value) {
            check_link_cancel(screen, value, progress, session, value);
            return;
        }

        progress >>= 1;
        u32 partner = LD16(record + 2);
        value = LD16((u32)(uintptr_t)link + 0x0A);
        if (partner != value) {
            check_link_cancel(screen, value, progress, partner, value);
            return;
        }

        u32 state = LD16(record + 8);
        if (state == 2) {
            R0 = record;
            R1 = state;
            R2 = value;
            R3 = progress;
            SET_FLAGS_CMP(state, 2);
            return;
        }

        if (state != 8) {
            if (state == 0) {
                value = LINK_REMOTE_EXIT;
                if (LD16(record + 0x0A) == LINK_REMOTE_EXIT) {
                    /* The other player ended the exchange. */
                    R1 = LINK_REMOTE_EXIT;
                    R2 = value;
                    R3 = progress;
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(0x40, records,
                                                                                     (u32)(uintptr_t)screen);
                    call_rfu_finishCommScreenStep_sub_812C5D0(G(Rec_finish_comm_screen_step_commScreen, R5),
                                                              G(S200BC50, last));
                    return;
                }
            }

            if (state != 4) {
                check_link_cancel(screen, value, progress, state, 4);
                return;
            }

            u32 amount = LD16(record + 0x0A);
            value = LINK_VALUE_LIMIT;
            if (amount > LINK_VALUE_LIMIT) {
                check_link_cancel(screen, value, progress, amount, value);
                return;
            }
        }

        progress >>= 1;
        record += LINK_RECORD_SIZE;
    } while ((s32)record <= (s32)last);

    if (progress != 0) {
        check_link_cancel(screen, value, progress, record, last);
        return;
    }

    R2 = value;
    call_e_compareLinkStates_result_sub_812C5D0 comparison = call_e_compareLinkStates_sub_812C5D0(records);
    u32 result = comparison.r0;

    if ((s32)result > 2) {
        if (result == 0xFF) {
            check_link_cancel(screen, value, comparison.r3, result, 0xFF);
        } else {
            SET_FLAGS_CMP(result, 0xFF);
            call_sub_812D204(records, screen);
        }
        return;
    }

    /* Advance the communication screen after matching both records. */
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0 script =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(0x40, records, (u32)(uintptr_t)screen);
    screen = script.r5;

    ST8((u32)(uintptr_t)screen + 2, 0x24);
    ST8((u32)(uintptr_t)screen + 0x1B, LD8((u32)(uintptr_t)screen + 0x1B) & ~0x10u);
    ST8((u32)(uintptr_t)screen + 0x10, 4);

    if (result == 2) {
        check_link_cancel(screen, 0x10, script.r3, result, 2);
        return;
    }

    u32 localState = LD16((u32)(uintptr_t)screen + 0x26);
    ST8((u32)(uintptr_t)screen + 0x10, localState == 8 ? 4 : 3);
    ST16((u32)(uintptr_t)screen + 0x26, 0x10);
    check_link_cancel(screen, 0x10, script.r3, localState, 8);
}

Next link_checkRecordCodesOrCancelStep_812C5D0(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_exchange(G(SubMenu, R5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── link_stepCheckTwoRecords812C708 ── */
LinkFrameResult link_dispatch_mode_handler(void);
void enter_text_state(SubMenu *menu);
LinkSyncRecord *copy_link_state_to_end(void);
JumpOffsetResult read_jump_offset00(void);
u32 run_npc_dialog_41(u8 dialogParam, T4BattleObject *npc);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);

/* The step's result carries the last values it compared: N and Z come from a final
 * flag-setting value, C and V from a comparison of two operands. */

enum {
    PLAYER_COUNT_link_stepCheckTwoRecords812C708 = 2,
    TEXT_PARAM_link_stepCheckTwoRecords812C708 = 0x13,

    MODE_STATUS_DONE = 1,
    MODE_STATUS_TEXT = 4,

    MODE_FLAG_DIALOG = 0x08,
    MODE_FLAG_SKIP_COPY = 0x10,

    LIST_ROW_TOP_BIT = 0x8000,
    DIALOG_PARAM = 8,
    CHECKS_PENDING_START = 8, /* halved twice for each record that passes */
    STEP_RECORDS_MATCHED = 8,
    LINK_RECORD_LIMIT = 0xB560
};

#define RECORDS_NOT_FOUND 0xFFFFFFFFu

/* Pack the step's final values and the operands of its flags. */
static LinkStepResult_link_stepCheckTwoRecords812C708 pack_link_step_result(u32 outcome, u32 compared, u32 expected,
                                                                            u32 pending, u32 lhs, u32 rhs,
                                                                            u32 nzValue) {
    LinkStepResult_link_stepCheckTwoRecords812C708 result = {outcome, compared, expected, pending, lhs, rhs, nzValue};
    return result;
}

/* Result of a path that ends on a comparison of `lhs` with `rhs`. */
static LinkStepResult_link_stepCheckTwoRecords812C708 ended_on_compare(u32 outcome, u32 compared, u32 expected,
                                                                       u32 pending, u32 lhs, u32 rhs) {
    return pack_link_step_result(outcome, compared, expected, pending, lhs, rhs, lhs - rhs);
}

/* Result of a path that ends by handing over to another routine: nothing is reported. */
static LinkStepResult_link_stepCheckTwoRecords812C708 ended_on_handover(void) {
    return pack_link_step_result(0, 0, 0, 0, 0, 0, 0);
}

/* One step of the link sequence for the menu: run the link mode handler, send our cursor and row,
 * then advance the menu when both players' records match our link state.
 * The two address and mask values of the signature play no part in the step. */
LinkStepResult_link_stepCheckTwoRecords812C708 run_link_step(u32 event_data_address, u32 script_mask, SubMenu *menu) {
    menu->TextParam = TEXT_PARAM_link_stepCheckTwoRecords812C708;

    LinkFrameResult frame = link_dispatch_mode_handler();
    u32 status = frame.status;

    if (status == MODE_STATUS_TEXT) {
        enter_text_state(menu);
        return ended_on_handover();
    }
    if (status == MODE_STATUS_DONE) {
        return ended_on_compare(status, 0, frame.sound_param, 0, status, MODE_STATUS_DONE);
    }

    if (!(status & MODE_FLAG_SKIP_COPY)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow & ~LIST_ROW_TOP_BIT;
    }

    if ((status & MODE_FLAG_DIALOG) && read_jump_offset00().offset_byte == 0) {
        run_npc_dialog_41(DIALOG_PARAM, (T4BattleObject *)menu);
        return ended_on_handover();
    }

    const LinkState *link = eLinkState_address();
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);
    if (records == NULL) {
        return ended_on_compare(RECORDS_NOT_FOUND, RECORDS_NOT_FOUND, 0, counter, RECORDS_NOT_FOUND, RECORDS_NOT_FOUND);
    }

    /* check both records */
    const LinkSyncRecord *record = records;
    const LinkSyncRecord *lastRecord = records + (PLAYER_COUNT_link_stepCheckTwoRecords812C708 - 1);
    u32 pending = CHECKS_PENDING_START;
    do {
        u32 recordId = record->unk_04;
        u32 linkId = link->Unk_1c;
        if (recordId != linkId) {
            return ended_on_compare((uintptr_t)record, recordId, linkId, pending, recordId, linkId);
        }
        pending >>= 1;

        u32 recordKey = record->LinkModeId;
        u32 linkKey = link->LinkModeId;
        if (recordKey != linkKey) {
            return ended_on_compare((uintptr_t)record, recordKey, linkKey, pending, recordKey, linkKey);
        }

        u32 value = record->unk_0A;
        if ((s32)value > LINK_RECORD_LIMIT) {
            return ended_on_compare((uintptr_t)record, value, LINK_RECORD_LIMIT, pending, value, LINK_RECORD_LIMIT);
        }
        pending >>= 1;
        record++;
    } while (record <= lastRecord);

    /* C and V come from the loop's final compare, N and Z from what follows it */
    u32 outcome = (uintptr_t)record;
    u32 nzValue = pending;
    if (pending == 0) {
        menu->JumpOffset03 = STEP_RECORDS_MATCHED;
        outcome = STEP_RECORDS_MATCHED;
        nzValue = STEP_RECORDS_MATCHED;
    }
    return pack_link_step_result(outcome, lastRecord->unk_0A, LINK_RECORD_LIMIT, pending, (uintptr_t)record,
                                 (uintptr_t)lastRecord, nzValue);
}

Next link_stepCheckTwoRecords812C708(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    LinkStepResult_link_stepCheckTwoRecords812C708 result = run_link_step(R3, R4, G(SubMenu, R5));
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── link_waitRecordThenShowChipPack_812C7B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
LinkFrameResult link_dispatch_mode_handler(void);
void enter_text_state(SubMenu *menu);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 compare_link_states(const LinkSyncRecord *records);
ModeCheckResult check_mode_or_link_state(void);
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void reset_entity_records(void);
void spawn_chip_pack_slot0_group(u32 leader);
void load_background_tile_blocks(void);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);

saved_regs draw_submenu_screen_element(u32 r4_entry, u32 r5_entry, u32 r6_entry, u32 r7_entry);
/* generated wrapper: submenu_drawScreenElement calls its typed function draw_submenu_screen_element directly (C values, no guest registers) */
static inline void call_submenu_drawScreenElement_sub_812C7B4(void) {
    draw_submenu_screen_element(0, 0, 0, 0);
}

ChipPackScrollResult scroll_chip_pack_screen(u32 region);

enum {
    PLAYER_COUNT_link_waitRecordThenShowChipPack_812C7B4 = 2,
    TEXT_PARAM_link_waitRecordThenShowChipPack_812C7B4 = 0x13,
    MENU_ENTRY_COUNT = 7,
    FADE_KIND_link_waitRecordThenShowChipPack_812C7B4 = 8,
    FADE_SPEED_link_waitRecordThenShowChipPack_812C7B4 = 0x10,
    STEP_CHIP_PACK_SCREEN = 4
};

/* Do both records carry the word and the mode id of our own link state? */
static bool both_records_match_link_waitRecordThenShowChipPack_812C7B4(const LinkSyncRecord *records,
                                                                       const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_link_waitRecordThenShowChipPack_812C7B4; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
    }
    return true;
}

/* Move the menu cursor and send our choice; once both players' records match and the chosen one is
 * marked ready, start a screen fade, redraw the chip pack screen and advance the submenu. */
static void wait_record_then_show_chip_pack(SubMenu *menu, u32 return_address) {
    menu->TextParam = TEXT_PARAM_link_waitRecordThenShowChipPack_812C7B4;

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    u32 cursor = menu->PetSlot;
    u32 moved_cursor = move_cursor_up_down(pressed, MENU_ENTRY_COUNT, 1, cursor).index;
    if (moved_cursor != cursor) {
        menu->PetSlot = moved_cursor;
    }

    u32 status = link_dispatch_mode_handler().status;
    if (status == LINK_FRAME_FAILED) {
        enter_text_state(menu);
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }

    /* Publish the local menu selection when the link permits it. */
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow;
    }
    if (status & LINK_FRAME_SKIP_CHECK) {
        return;
    }

    const LinkState *link = eLinkState_address();
    u32 looked_up_counter = 0;
    LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &looked_up_counter);
    if (records == NULL) {
        return;
    }

    /* Both players must match the current link state. */
    if (!both_records_match_link_waitRecordThenShowChipPack_812C7B4(records, link)) {
        return;
    }

    compare_link_states(records);
    LinkSyncRecord *second_record = &records[1];
    LinkSyncRecord *chosen = check_mode_or_link_state().is_set ? second_record : records;

    /* Wait for the chosen record's ready marker and the fade gate. */
    if (chosen->unk_0A != LINK_VALUE_FEDC) {
        return;
    }
    if (screen_fade_active_flag() == 1) {
        return;
    }

    /* Rebuild the chip pack screen and advance the submenu. */
    set_screen_fade(FADE_KIND_link_waitRecordThenShowChipPack_812C7B4,
                    FADE_SPEED_link_waitRecordThenShowChipPack_812C7B4, 0);
    reset_entity_records();
    spawn_chip_pack_slot0_group((uintptr_t)second_record);
    SubMenu *screen = menu;
    load_background_tile_blocks();
    SavedRegs_battle_renderChipPackScreenTilemap render_values = {(uintptr_t)chosen, (uintptr_t)screen, (uintptr_t)link,
                                                                  (uintptr_t)second_record};
    render_chip_pack_screen(render_values);
    call_submenu_drawScreenElement_sub_812C7B4();
    scroll_chip_pack_screen(0);
    screen->JumpOffset02 = STEP_CHIP_PACK_SCREEN;
}

Next link_waitRecordThenShowChipPack_812C7B4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    SubMenu *menu = G(SubMenu, R5);
    R4 = menu->PetSlot; /* the link handlers read the entry's cursor position */
    wait_record_then_show_chip_pack(menu, LR);
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── link_updateChoiceInput_812C884 ── */
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index);
LinkFrameResult link_dispatch_mode_handler(void);
void enter_text_state(SubMenu *menu);
JumpOffsetResult read_jump_offset00(void);
u32 run_npc_dialog_41(u8 dialogParam, T4BattleObject *npc);
LinkState *eLinkState_address(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
LinkSyncRecord *get_link_state_unk38(void);
u32 run_chatbox_text_script(u32 script_idx);
pack_all_folder_result finish_step_and_return_chips(Rec_finish_comm_screen_step_commScreen *commScreen,
                                                    S200BC50 *battle);
SlotScan scan_slots_sub_81324A8(const LinkSyncRecord *records);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 set_fields_from_packed_word(u32 packed_word, u32 first_index, u32 field_c);
u32 expand_string_from_ram_table(u32 string_id, u32 table_index);
ChipPackScrollResult scroll_chip_pack_screen(u32 region);
u32 spawn_estructs_from_table(EmotionRecord *table_addr);
u32 start_sprite_animation(Struct2008450Entry_sprite_startAnimationNoShadow_811A940 *entries, u32 animation, u32 index);
u32 apply_obj_oam_attr(u32 attrIndex, u32 structIndex);

enum {
    CHOICE_SCREEN_TEXT_PARAM = 0x16,
    /* the two-option menu */
    CHOICE_OPTION_COUNT = 2,
    CHOICE_CURSOR_WRAPS = 1,
    CHOICE_FIRST_OPTION = 4,
    CHOICE_SECOND_OPTION = 8,
    SOUND_PICK_FIRST_OPTION = SOUND_MENU_SELECT,
    SOUND_PICK_SECOND_OPTION = SOUND_EXIT_SUBMENU,
    PARTNER_RECORD_COUNT = 2,
    PARTNER_TIMEOUT_FRAMES = 0xB4,
    PARTNER_TIMEOUT_TEXT_SCRIPT = 0x40,
    LINK_DIALOG_PARAM = 0x10,
    /* code for the pair of partner choices; codes below OUTCOME_CLOSE go back to the chip pack */
    OUTCOME_CLOSE = 2,
    OUTCOME_ASK_AGAIN = 3,
    OUTCOME_WAIT_THEN_CLOSE = 4,
    OUTCOME_CLOSE_ALTERNATE = 8,
    OUTCOME_UNDECIDED_link_updateChoiceInput_812C884 = 0xFF,
    /* menu steps */
    SCREEN_STEP_CHIP_PACK = 8,
    SCREEN_STEP_FADE_OUT = 0x14,
    SCREEN_STEP_CLOSE_WAIT = 0x18,
    CHIP_PACK_SUBSTEP = 0xC,
    ASK_AGAIN_SUBSTEP = 4,
    CLOSE_FADE_TYPE = 0xC,
    CLOSE_FADE_SPEED = 0x10,
    CLOSE_WAIT_FRAMES = 0x78,
    CHIP_PACK_TABLE_ENTRY = 3,
    CHOICE_SPRITE_INDEX = 6
};

/* Move the cursor of the two-option menu and record a confirmed choice. */
static void handle_choice_menu(SubMenu *menu, u32 sound_param) {
    menu->TextParam = CHOICE_SCREEN_TEXT_PARAM;

    if (menu->JumpOffset03 != 0) {
        /* B cancels the pending choice */
        if (read_pressed_buttons() & JOYPAD_B) {
            menu->CursorBPrev = 0;
            play_sound_effect(SOUND_EXIT_SUBMENU, sound_param);
        }
        return;
    }

    u32 keys = eToolkit.JoypadPtr->Pressed;
    u32 cursor = menu->ByteTimer;
    CursorMove move = move_cursor_left_right(keys, CHOICE_OPTION_COUNT, CHOICE_CURSOR_WRAPS, cursor);

    if (move.index != cursor) {
        menu->ByteTimer = move.index;
        return;
    }

    if (read_pressed_buttons() & JOYPAD_B) {
        /* B picks the second option right away */
        menu->ByteTimer = 1;
        play_sound_effect(SOUND_EXIT_SUBMENU, move.wrap_or_sound);
    } else if (!(read_pressed_buttons() & JOYPAD_A)) {
        return;
    }

    menu->CursorBPrev = menu->ByteTimer != 0 ? CHOICE_SECOND_OPTION : CHOICE_FIRST_OPTION;
    play_sound_effect(menu->CursorBPrev == CHOICE_FIRST_OPTION ? SOUND_PICK_FIRST_OPTION : SOUND_PICK_SECOND_OPTION,
                      move.wrap_or_sound);
}

/* Act on the link status: check the partner's records and move on to the next screen state. */
static void act_on_link_status(SubMenu *menu, Struct2008450Entry_sprite_startAnimationNoShadow_811A940 *sprites) {
    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_FRAME_FAILED) {
        enter_text_state(menu);
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }

    /* publish our choice */
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();

        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = LINK_VALUE_FEDB;
    }

    if (status & LINK_FRAME_SKIP_CHECK) {
        if (read_jump_offset00().offset_byte == 0) {
            run_npc_dialog_41(LINK_DIALOG_PARAM, (T4BattleObject *)menu);
        }
        return;
    }

    LinkState *link_state = eLinkState_address();
    u32 counter = 0;
    LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);

    if (records == NULL) {
        return;
    }

    /* check both partner records against the link state */
    const LinkSyncRecord *partner = records;

    for (s32 i = 0; i < PARTNER_RECORD_COUNT; i++) {
        if (!link_record_matches(&partner[i], link_state)) {
            return;
        }

        if (partner[i].unk_0A != LINK_VALUE_FEDB) {
            /* with a nonzero link record byte the original goes on to compare unrelated memory, which does not match */
            if (read_jump_offset00().offset_byte != 0) {
                return;
            }

            /* partner not ready: count frames until timeout */
            u32 frames = menu->PieceXOrCount + 1;

            menu->PieceXOrCount = frames;
            if (frames < PARTNER_TIMEOUT_FRAMES) {
                return;
            }

            run_chatbox_text_script(PARTNER_TIMEOUT_TEXT_SCRIPT);
            finish_step_and_return_chips((Rec_finish_comm_screen_step_commScreen *)menu, (S200BC50 *)&records[1]);
            return;
        }
    }

    u32 outcome = scan_slots_sub_81324A8(records).result;

    if (outcome == OUTCOME_CLOSE_ALTERNATE || outcome == OUTCOME_CLOSE) {
        /* fade out and leave the screen */
        set_screen_fade(CLOSE_FADE_TYPE, CLOSE_FADE_SPEED, 0);

        menu->JumpOffset02 = SCREEN_STEP_FADE_OUT;
        menu->JumpOffset03 = 0;
        menu->PetSlot = 0;
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        menu->CursorBPrev = 0;
        outgoing->State = 0;
        menu->ListRow = LINK_VALUE_FEDC;
        outgoing->unk_0A = LINK_VALUE_FEDC;
    } else if ((s32)outcome < OUTCOME_CLOSE) {
        /* go back to the chip pack screen */
        menu->JumpOffset02 = SCREEN_STEP_CHIP_PACK;
        menu->JumpOffset03 = CHIP_PACK_SUBSTEP;
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = CHOICE_FIRST_OPTION;
        menu->CursorBPrev = CHOICE_FIRST_OPTION;
        outgoing->unk_0A = menu->ListRow;

        u32 string_id = set_fields_from_packed_word(0, CHIP_PACK_TABLE_ENTRY, 0);
        menu->PageScroll = expand_string_from_ram_table(string_id, 1);

        scroll_chip_pack_screen(1);
        spawn_estructs_from_table(chip_pack_choice_effects);
    } else if (outcome == OUTCOME_UNDECIDED_link_updateChoiceInput_812C884) {
        if (menu->JumpOffset03 == ASK_AGAIN_SUBSTEP) {
            menu->JumpOffset03 = 0;
            start_sprite_animation(sprites, 0, CHOICE_SPRITE_INDEX);
        } else {
            apply_obj_oam_attr(menu->ByteTimer, CHOICE_SPRITE_INDEX);
        }
    } else if (outcome == OUTCOME_ASK_AGAIN) {
        start_sprite_animation(sprites, 1, CHOICE_SPRITE_INDEX);
        menu->JumpOffset03 = ASK_AGAIN_SUBSTEP;
    } else if (outcome == OUTCOME_WAIT_THEN_CLOSE) {
        start_sprite_animation(sprites, 1, CHOICE_SPRITE_INDEX);
        menu->JumpOffset02 = SCREEN_STEP_CLOSE_WAIT;
        menu->PetSlot = 0;
        menu->PieceXOrCount = CLOSE_WAIT_FRAMES;
    }
}

Next link_updateChoiceInput_812C884(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SubMenu *menu = G(SubMenu, R5);
    handle_choice_menu(menu, R2);
    act_on_link_status(menu, G(Struct2008450Entry_sprite_startAnimationNoShadow_811A940, A_eStructArr2008450));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── dispatchByR5Byte3_812CA68 ── */
typedef struct {
    u32 value, field, expected, matchMask;
    u32 compareLeft, compareRight;
    u32 flagValue;
} SubMenuHandlerResult;

ChipPackLinkResult update_chip_pack_link(u32 dispatchArg, u32 context, SubMenu *screen, u32 linkArg, u32 arg8, u32 arg9,
                                         u32 arg11, u32 arg12);
LinkUpdateResult_sub_812CB74 update_link_exchange_sub_812CB74(u32 modeArg, u32 context, SubMenu *state, u32 linkArg,
                                                              u32 arg8, u32 arg9, u32 arg11, u32 arg12);

/* Byte offsets into the handler table. */
enum { STATE_CHIP_PACK_LINK = 0, STATE_LINK_EXCHANGE = 4 };

/* Run the link handler for the submenu's current state. */
static SubMenuHandlerResult dispatch_object_state(u32 dispatchArg, u32 context, SubMenu *screen, u32 linkArg, u32 arg8,
                                                  u32 arg9, u32 arg11, u32 arg12) {
    SubMenuHandlerResult result = {0};

    switch (screen->JumpOffset03) {
    case STATE_CHIP_PACK_LINK: {
        ChipPackLinkResult link =
            update_chip_pack_link(dispatchArg, context, screen, linkArg, arg8, arg9, arg11, arg12);
        result.value = link.value;
        result.field = link.field;
        result.expected = link.expected;
        result.matchMask = link.matchMask;
        result.compareLeft = link.compareLeft;
        result.compareRight = link.compareRight;
        result.flagValue = link.flagValue;
        break;
    }
    case STATE_LINK_EXCHANGE: {
        LinkUpdateResult_sub_812CB74 exchange =
            update_link_exchange_sub_812CB74(dispatchArg, context, screen, linkArg, arg8, arg9, arg11, arg12);
        result.value = exchange.value;
        result.field = exchange.actual;
        result.expected = exchange.expected;
        result.matchMask = exchange.progress;
        result.compareLeft = exchange.compareLeft;
        result.compareRight = exchange.compareRight;
        result.flagValue = exchange.flagValue;
        break;
    }
    default:
        break; /* past the handler table: out of domain */
    }
    return result;
}

Next dispatchByR5Byte3_812CA68(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    SubMenuHandlerResult result = dispatch_object_state(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.value, R1 = result.field, R2 = result.expected, R3 = result.matchMask;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordIdsUpdateChipPack_812CA84 ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
ModeCheckResult check_mode_or_link_state(void);
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
ChipPackScrollResult scroll_chip_pack_screen(u32 region);
void reset_entity_records(void);
void spawn_chip_pack_slot0_group(u32 leader);
void load_background_tile_blocks(void);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);
saved_regs draw_submenu_screen_element(u32 first, u32 second, u32 third, u32 fourth);
u32 compare_link_states(const LinkSyncRecord *records);
void enter_text_state(SubMenu *menu);

enum {
    CHIP_PACK_TEXT_PARAM = 0x13,

    LINK_STATUS_WAITING = 1,           /* nothing to do this frame */
    LINK_STATUS_TEXT = 4,              /* switch to the text state */
    LINK_STATUS_HOLD_BIT = 8,          /* do not check the records yet */
    LINK_STATUS_NO_PUBLISH_BIT = 0x10, /* do not publish the local selection */

    LINK_CHECKS_PENDING = 8, /* shifted once per passed record check */
    LINK_EMPTY_ID = 0xFEDB,
    LINK_CHIP_PACK_ID = 0xFEDC,

    LINK_RANKING_BOTH_EMPTY = 4,
    MENU_STATE_LINK_WAIT = 0x18,
    LINK_WAIT_FRAMES = 0x78,

    CHIP_PACK_FADE_TYPE = 8,
    CHIP_PACK_FADE_STEP = 0x10,
    MENU_JUMP_CHIP_PACK = 4
};

/* One player's link record, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 LinkModeId;
    u32 SessionCode;
    u16 State;
    u16 SelectionId;
    u8 pad_0C[4];
} ChipPackLinkRecord;

static ChipPackLinkResult link_comparison_result(u32 value, u32 field, u32 expected, u32 matchMask, u32 left,
                                                 u32 right) {
    return (ChipPackLinkResult){value, field, expected, matchMask, left, right, left - right};
}

/* Synchronize the chip pack screen with both players' link records. */
ChipPackLinkResult update_chip_pack_link(u32 dispatchKey, u32 dispatchContext, SubMenu *screen, u32 linkMask,
                                         u32 stateWordA, u32 stateWordB, u32 stateWordC, u32 stateWordD) {
    screen->TextParam = CHIP_PACK_TEXT_PARAM;

    LinkFrameResult frame = link_dispatch_mode_handler();
    u32 status = frame.status;

    if (status == LINK_STATUS_TEXT) {
        enter_text_state(screen);
        return (ChipPackLinkResult){0};
    }

    if (status == LINK_STATUS_WAITING) {
        return link_comparison_result(status, 0, frame.sound_param, 0, status, LINK_STATUS_WAITING);
    }

    /* Publish the local selection when the link permits an update. */
    if (!(status & LINK_STATUS_NO_PUBLISH_BIT)) {
        ChipPackLinkRecord *outgoing = (ChipPackLinkRecord *)copy_link_state_to_end();
        outgoing->State = screen->CursorBPrev;
        outgoing->SelectionId = screen->ListRow;
    }

    if (status & LINK_STATUS_HOLD_BIT) {
        return (ChipPackLinkResult){0};
    }

    LinkState *linkState = eLinkState_address();
    u32 counter = 0;
    LinkSyncRecord *found = scan_with_counter(get_link_state_unk38(), screen, &counter);

    if (found == NULL) {
        return link_comparison_result(-1, -1, 0, counter, -1, -1);
    }

    /* Check both session fields for each player's record. */
    ChipPackLinkRecord *records = (ChipPackLinkRecord *)found;
    ChipPackLinkRecord *secondRecord = records + 1;
    ChipPackLinkRecord *record = records;
    u32 matchMask = LINK_CHECKS_PENDING;

    do {
        u32 field = record->SessionCode;
        u32 expected = linkState->Unk_1c;
        if (field != expected) {
            return link_comparison_result((uintptr_t)record, field, expected, matchMask, field, expected);
        }
        matchMask >>= 1;

        field = record->LinkModeId;
        expected = linkState->LinkModeId;
        if (field != expected) {
            return link_comparison_result((uintptr_t)record, field, expected, matchMask, field, expected);
        }
        matchMask >>= 1;

        record++;
    } while (record <= secondRecord);

    if (records->SelectionId == LINK_EMPTY_ID && secondRecord->SelectionId == LINK_EMPTY_ID) {
        u32 ranking = compare_link_states(found);

        if (ranking != LINK_RANKING_BOTH_EMPTY) {
            return link_comparison_result(ranking, 0, LINK_EMPTY_ID, 0, ranking, LINK_RANKING_BOTH_EMPTY);
        }

        /* Both selections are empty. Enter the timed waiting state. */
        screen->JumpOffset02 = MENU_STATE_LINK_WAIT;

        screen->PetSlot = 0;
        screen->PieceXOrCount = LINK_WAIT_FRAMES;

        return (ChipPackLinkResult){
            LINK_WAIT_FRAMES, 0, LINK_EMPTY_ID, 0, LINK_RANKING_BOTH_EMPTY, LINK_RANKING_BOTH_EMPTY, LINK_WAIT_FRAMES};
    }

    u32 player = check_mode_or_link_state().is_set;
    ChipPackLinkRecord *playerRecord = player ? secondRecord : records;
    u32 id = playerRecord->SelectionId;

    if (id != LINK_CHIP_PACK_ID) {
        return link_comparison_result(player, id, LINK_CHIP_PACK_ID, matchMask, id, LINK_CHIP_PACK_ID);
    }

    u32 fadeActive = screen_fade_active_flag();
    if (fadeActive == 1) {
        return link_comparison_result(fadeActive, 1, LINK_CHIP_PACK_ID, 0, fadeActive, 1);
    }

    /* Start the fade and rebuild both chip pack layers. */
    set_screen_fade(CHIP_PACK_FADE_TYPE, CHIP_PACK_FADE_STEP, 0);
    screen->JumpOffset03 = MENU_JUMP_CHIP_PACK;
    scroll_chip_pack_screen(0);
    scroll_chip_pack_screen(1);
    reset_entity_records();
    spawn_chip_pack_slot0_group((uintptr_t)secondRecord);
    SubMenu *menu = screen;
    load_background_tile_blocks();
    render_chip_pack_screen((SavedRegs_battle_renderChipPackScreenTilemap){
        (uintptr_t)playerRecord, (uintptr_t)menu, (uintptr_t)linkState, (uintptr_t)secondRecord});
    draw_submenu_screen_element((uintptr_t)playerRecord, (uintptr_t)menu, (uintptr_t)linkState,
                                (uintptr_t)secondRecord);
    return (ChipPackLinkResult){0};
}

Next link_checkRecordIdsUpdateChipPack_812CA84(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7, return_address = LR;
    ChipPackLinkResult result = update_chip_pack_link(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.value, R1 = result.field, R2 = result.expected, R3 = result.matchMask;
    R4 = saved4, R5 = saved5;
    R6 = saved6, R7 = saved7, LR = return_address;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_updateState13CheckRecords_812CB74 ── */
LinkFrameResult link_dispatch_mode_handler(void);
void enter_text_state(SubMenu *menu);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
ModeCheckResult check_mode_or_link_state(void);
u32 screen_fade_active_flag(void);
u32 compare_link_states(const LinkSyncRecord *records);

enum {
    PLAYER_COUNT_link_updateState13CheckRecords_812CB74 = 2,
    TEXT_PARAM_link_updateState13CheckRecords_812CB74 = 0x13,
    RECORD_CHECK_BITS = 8, /* shifted right once per passed record field check */
    START_RANK = 4,        /* record comparison result that starts the countdown */
    STEP_RESET_SELECTION = 4,
    STEP_COUNTDOWN = 0x18,
    COUNTDOWN_FRAMES = 60,
    LINK_READY = 0xFEDB,
    LINK_RESET = 0xFEDC,
    LINK_NO_RECORDS = 0xFFFFFFFFu
};

/* Return the field comparison that stopped the link update. */
static LinkUpdateResult_sub_812CB74 link_update_comparison(u32 value, u32 actual, u32 expected, u32 progress) {
    return (LinkUpdateResult_sub_812CB74){value, actual, expected, progress, actual, expected, actual - expected};
}

/* A result that ends on a move or test, with carry and overflow clear. */
static LinkUpdateResult_sub_812CB74 link_update_tested(u32 value, u32 actual, u32 expected, u32 progress, u32 tested) {
    return (LinkUpdateResult_sub_812CB74){value, actual, expected, progress, 0, 1, tested};
}

/* Exchange link records with the other player, then start the countdown or reset the selection. */
LinkUpdateResult_sub_812CB74 update_link_exchange_sub_812CB74(u32 dispatch_value, u32 context_value, SubMenu *state,
                                                              u32 session_value, u32 first_ram_address,
                                                              u32 second_ram_address, u32 zero_word, u32 color_word) {
    state->TextParam = TEXT_PARAM_link_updateState13CheckRecords_812CB74;

    LinkFrameResult frame = link_dispatch_mode_handler();

    if (frame.status == LINK_FRAME_FAILED) {
        enter_text_state(state);
        return link_update_tested(0, 0, 0, 0, 0);
    }

    if (frame.status == LINK_FRAME_WAITING) {
        return (LinkUpdateResult_sub_812CB74){frame.status, 0, frame.sound_param, 0, 1, 1, 0};
    }

    /* Publish the current selection and link command when allowed. */
    u32 published = frame.status;

    if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        published = (uintptr_t)outgoing;
        outgoing->State = state->CursorBPrev;
        outgoing->unk_0A = state->ListRow;
    }

    if (frame.status & LINK_FRAME_SKIP_CHECK) {
        return link_update_tested(published, LINK_FRAME_SKIP_CHECK, frame.sound_param, 0, LINK_FRAME_SKIP_CHECK);
    }

    const LinkState *link = eLinkState_address();
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), state, &counter);

    if (records == NULL) {
        return (LinkUpdateResult_sub_812CB74){LINK_NO_RECORDS, LINK_NO_RECORDS, 0, counter,
                                              LINK_NO_RECORDS, LINK_NO_RECORDS, 0};
    }

    /* Both players' records must match the current link session. */
    u32 progress = RECORD_CHECK_BITS;
    for (u32 player = 0; player < PLAYER_COUNT_link_updateState13CheckRecords_812CB74; ++player) {
        const LinkSyncRecord *record = &records[player];
        u32 actual = record->unk_04;
        u32 expected = link->Unk_1c;

        if (actual != expected) {
            return link_update_comparison((uintptr_t)record, actual, expected, progress);
        }
        progress >>= 1;

        actual = record->LinkModeId;
        expected = link->LinkModeId;
        if (actual != expected) {
            return link_update_comparison((uintptr_t)record, actual, expected, progress);
        }
        progress >>= 1;
    }

    if (records[0].unk_0A == LINK_READY && records[1].unk_0A == LINK_READY) {
        u32 rank = compare_link_states(records);

        if (rank != START_RANK) {
            return (LinkUpdateResult_sub_812CB74){rank, 0, LINK_READY, 0, rank, START_RANK, rank - START_RANK};
        }

        /* Both players are ready. Start the 60-frame countdown. */
        state->JumpOffset02 = STEP_COUNTDOWN;
        state->PetSlot = 0;
        state->PieceXOrCount = COUNTDOWN_FRAMES;
        return (LinkUpdateResult_sub_812CB74){COUNTDOWN_FRAMES, 0,          LINK_READY,      0,
                                              START_RANK,       START_RANK, COUNTDOWN_FRAMES};
    }

    /* Check the selected player's reset command. */
    u32 selected = check_mode_or_link_state().is_set;
    const LinkSyncRecord *record = selected ? &records[1] : &records[0];
    u32 command = record->unk_0A;

    if (command != LINK_RESET) {
        return link_update_comparison(selected, command, LINK_RESET, progress);
    }

    u32 fading = screen_fade_active_flag();
    if (fading == 1) {
        return (LinkUpdateResult_sub_812CB74){fading, 1, LINK_RESET, 0, 1, 0, 0};
    }

    /* Reset the selection and acknowledge the command in the outgoing record. */
    state->JumpOffset02 = STEP_RESET_SELECTION;
    state->PetSlot = 0;
    LinkSyncRecord *reply = copy_link_state_to_end();
    state->CursorBPrev = 0;
    reply->State = 0;
    state->ListRow = LINK_RESET;
    reply->unk_0A = LINK_RESET;

    return link_update_tested((uintptr_t)reply, LINK_RESET, LINK_RESET, 0, 0);
}

Next link_updateState13CheckRecords_812CB74(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult_sub_812CB74 result =
        update_link_exchange_sub_812CB74(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.value, R1 = result.actual;
    R2 = result.expected, R3 = result.progress;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_updateState19SlideSprites_812CC44 ── */
JumpOffsetResult read_jump_offset00(void);
typedef struct {
    u32 offset_byte;
    u32 table_base;
} call_eStruct200BC30_getJumpOffset00_result_sub_812CC44;
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CC44 call_eStruct200BC30_getJumpOffset00_sub_812CC44(
    void) {
    JumpOffsetResult result = read_jump_offset00();
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CC44){result.offset_byte, result.table_base};
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
/* generated wrapper: sprite_setPositionForIdRange3_8119854 calls its typed function setPositionForIdRange3 directly (C values, no guest registers) */
static inline void call_sprite_setPositionForIdRange3_8119854(u32 x, u32 y, u32 firstId) {
    setPositionForIdRange3(x, y, firstId, 0);
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812CC44(void) {
    return eLinkState_address();
}

LinkSyncRecord *get_link_state_unk38(void);
LinkConnectionTypes read_link_connection_type(const LinkSyncRecord *base);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
void make_sprite_unscalable_by_index(u32 index);
u32 expand_string_from_ram_table(u32 string_id, u32 table_index);
u32 draw_tile_strip_sub_812D954(u32 strip, SubMenu *state);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
void enter_text_state(SubMenu *menu);

enum {
    MODE_STATUS_WAITING = 1,
    MODE_STATUS_TEXT_STATE = 4,
    MODE_STATUS_CHECK_JUMP_OFFSET = 8,
    MODE_STATUS_SKIP_ANIMATION = 0x10,

    LINK_WAIT_TEXT_PARAM = 0x19,
    SAME_CHOICE_TEXT_PARAM = 0x1E,
    DIFFERENT_CHOICE_TEXT_PARAM = 0x1C,
    STEP_AFTER_BOTH_READY = 0x2C,

    PLAYER_STATE_READY = 0x20,
    LINK_PLAYER_COUNT = 2,
    PENDING_RECORD_CHECKS = 8, /* halved by each passed check */

    SLIDE_START_TIMER = 0x32,
    SLIDE_STEP = 8,
    SLIDE_LEFT_X = 0x30,
    SLIDE_RIGHT_X = 0xC0,
    SLIDE_Y = 0x58,
    RISING_SPRITES_FIRST_ID = 0,
    FALLING_SPRITES_FIRST_ID = 3,
    UNSCALED_SPRITE_INDEX = 6,
    SPRITE_STRING_ID_MASK = 0x1FF
};

/* Expand the string for a new sprite id and draw its tile strip. */
static void reload_link_sprite(SubMenu *menu, u32 spriteId, u32 slot) {
    menu->PageScroll = expand_string_from_ram_table(spriteId, slot);
    draw_tile_strip_sub_812D954(slot, menu);
}

/* Slide the two sprites in from opposite sides, swapping in each new sprite at the screen edge. */
static void slide_link_sprites(SubMenu *menu) {
    u32 offset = menu->ListTop + SLIDE_STEP;
    menu->ListTop = offset;

    s32 risingX = SLIDE_LEFT_X + offset;
    if (risingX >= SLIDE_RIGHT_X) {
        reload_link_sprite(menu, menu->PieceY & SPRITE_STRING_ID_MASK, 0);
        risingX = SLIDE_RIGHT_X;
    }
    call_sprite_setPositionForIdRange3_8119854(risingX, SLIDE_Y, RISING_SPRITES_FIRST_ID);

    s32 fallingX = SLIDE_RIGHT_X - menu->ListTop;
    if (fallingX <= SLIDE_LEFT_X) {
        reload_link_sprite(menu, menu->ListRow & SPRITE_STRING_ID_MASK, 1);
        fallingX = SLIDE_LEFT_X;
    }
    call_sprite_setPositionForIdRange3_8119854(fallingX, SLIDE_Y, FALLING_SPRITES_FIRST_ID);
}

/* Count down the animation timer and update the outgoing link record to match. */
static void step_link_animation(SubMenu *menu, LinkSyncRecord *outgoing) {
    s32 timer = menu->PieceXOrCount - 1;

    if (timer == 0) {
        menu->CursorBPrev = PLAYER_STATE_READY;
        outgoing->State = PLAYER_STATE_READY;
        outgoing->unk_0A = LINK_VALUE_FEDC;
        return;
    }

    menu->PieceXOrCount = timer;
    if (timer == SLIDE_START_TIMER) {
        make_sprite_unscalable_by_index(UNSCALED_SPRITE_INDEX);
        menu->ListTop = 0;
    } else if (timer < SLIDE_START_TIMER) {
        slide_link_sprites(menu);
    }

    menu->CursorBPrev = 0;
    outgoing->State = 0;
    outgoing->unk_0A = 0;
}

/* Once both players' records are current and both report ready, advance the menu's state. */
static void check_both_players_ready(SubMenu *menu) {
    const LinkState *link = call_link_getELinkStateAddress_803E8F8_sub_812CC44();
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);

    if (records == NULL) {
        return;
    }

    u32 pending = PENDING_RECORD_CHECKS; /* 0 once both records match */
    for (u32 player = 0; player < LINK_PLAYER_COUNT; player++) {
        if (records[player].unk_04 != link->Unk_1c) {
            return;
        }
        pending >>= 1;

        if (records[player].LinkModeId != link->LinkModeId) {
            return;
        }
        if (records[player].unk_0A != LINK_VALUE_FEDC) {
            return;
        }
        pending >>= 1;
    }

    if (pending != 0) {
        return;
    }

    /* the player states are read from the pair of records that follows the checked pair */
    LinkConnectionTypes states = read_link_connection_type(&records[LINK_PLAYER_COUNT]);
    if (states.first != PLAYER_STATE_READY) {
        return;
    }
    if (states.second != PLAYER_STATE_READY) {
        return;
    }

    menu->JumpOffset02 = STEP_AFTER_BOTH_READY;
    menu->SubStateOffset = 0;
    menu->JumpOffset03 = 0;

    u32 fallingId = menu->ListRow;
    u32 risingId = menu->PieceY;
    u32 textParam = SAME_CHOICE_TEXT_PARAM;
    if (fallingId != risingId) {
        textParam = DIFFERENT_CHOICE_TEXT_PARAM;
    }
    menu->TextParam = textParam;
}

/* Link battle screen step: run the link mode handler, animate the sprites and wait for both players. */
static void update_link_wait(SubMenu *menu) {
    menu->TextParam = LINK_WAIT_TEXT_PARAM;
    u32 status = link_dispatch_mode_handler().status;

    if (status == MODE_STATUS_TEXT_STATE) {
        enter_text_state(menu);
        return;
    }
    if (status == MODE_STATUS_WAITING) {
        return;
    }

    if (!(status & MODE_STATUS_SKIP_ANIMATION)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        if (status & MODE_STATUS_CHECK_JUMP_OFFSET) {
            call_eStruct200BC30_getJumpOffset00_result_sub_812CC44 jump =
                call_eStruct200BC30_getJumpOffset00_sub_812CC44();
            if (jump.offset_byte == 0) {
                return;
            }
        }
        step_link_animation(menu, outgoing);
    }

    check_both_players_ready(menu);
}

/* link_updateState19SlideSprites_812CC44: r5 = the menu; r4 to r7 end as they were. */
Next link_updateState19SlideSprites_812CC44(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_link_wait(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchSubState_812CD88 ── */
void run_comm_step_sub_state(u8 *comm);
void apply_chip_slots_and_notify(SubMenu *menu, u32 take_status);
ScreenFadeOutcome start_fade_after_chatbox_check(SubMenu *submenu, u32 incoming_params, bool incoming_carry,
                                                 bool incoming_overflow);
BattleSceneSetupResult battle_scene_setup(SubMenu *entity, u32 stop_value_a, u32 stop_value_b);

/* Byte offsets into the sub-state handler table. */
enum {
    SUB_STATE_COMM_STEP = 0x0,
    SUB_STATE_TRADE_CHIPS = 0x4,
    SUB_STATE_START_FADE = 0x8,
    SUB_STATE_SETUP_BATTLE_SCENE = 0xC
};

/* Run the handler for the submenu's current sub-state.
 * Returns the submenu address, which the battle scene setup may replace. */
static u32 dispatch_active_handler(SubMenu *menu, u32 take_status, u32 fade_params, bool carry, bool overflow,
                                   u32 stop_value_a, u32 stop_value_b) {
    u32 menu_addr = (uintptr_t)menu;

    switch (menu->SubStateOffset) {
    case SUB_STATE_COMM_STEP:
        run_comm_step_sub_state((u8 *)menu);
        break;
    case SUB_STATE_TRADE_CHIPS:
        apply_chip_slots_and_notify(menu, take_status);
        break;
    case SUB_STATE_START_FADE:
        start_fade_after_chatbox_check(menu, fade_params, carry, overflow);
        break;
    case SUB_STATE_SETUP_BATTLE_SCENE:
        menu_addr = battle_scene_setup(menu, stop_value_a, stop_value_b).entity_addr;
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return menu_addr;
}

Next submenu_dispatchSubState_812CD88(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = dispatch_active_handler(G(SubMenu, R5), R3, R2, CARRY_FLAG(), OVERFLOW_FLAG(), R9, R11);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chip_takeAndGivePackedChips_812CDAC ── */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
GiveChipsResult give_chips_keeping_status(u32 chipIdx, u32 codeLetter, u32 count, u32 priorStatus);
pack_all_folder_result add_all_folder_chips_to_pack(void);
void start_at_first_index(void);
u32 run_chatbox_text_script(u32 script_idx);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    /* A packed chip halfword: chip id in bits 0-8, chip code in bits 9-14. */
    PACKED_CHIP_ID_MASK = 0x1FF,
    PACKED_CHIP_CODE_SHIFT = 9,
    PACKED_CHIP_CODE_MASK = 0x3F,
    CHIP_NOTICE_TEXT_SCRIPT = 0x3D,
    SUBMENU_STATE_CHIPS_EXCHANGED = 8
};

/* Take and/or give the chips packed in the submenu, add the folder chips to the pack, then show the
 * notice text and play its sound. The submenu's ListRow holds the chip to take and PieceY the chip
 * to give. */
void apply_chip_slots_and_notify(SubMenu *menu, u32 take_status) {
    /* Take one copy, only if the chip id is nonzero. */
    u32 take_chip = menu->ListRow;
    if ((take_chip & PACKED_CHIP_ID_MASK) != 0) {
        struct TakeChipsResult taken = take_chips(take_chip & PACKED_CHIP_ID_MASK,
                                                  (take_chip >> PACKED_CHIP_CODE_SHIFT) & PACKED_CHIP_CODE_MASK, 1);
        take_status = taken.status;
    }

    /* Give one copy; the slot is read after the take so any change is seen. */
    u32 give_chip = menu->PieceY;
    if ((give_chip & PACKED_CHIP_ID_MASK) != 0) {
        give_chips_keeping_status(give_chip & PACKED_CHIP_ID_MASK,
                                  (give_chip >> PACKED_CHIP_CODE_SHIFT) & PACKED_CHIP_CODE_MASK, 1, take_status);
    }

    /* Rebuild the pack from the folders, then refresh the list from its first index. */
    add_all_folder_chips_to_pack();
    start_at_first_index();

    /* Show the chip notice text, then play its sound. The sound's second argument only shapes the
     * condition flags, which are not used afterwards. */
    run_chatbox_text_script(CHIP_NOTICE_TEXT_SCRIPT);
    play_sound_effect(SOUND_UNK_73, 0);

    menu->SubStateOffset = SUBMENU_STATE_CHIPS_EXCHANGED;
}

/* chip_takeAndGivePackedChips_812CDAC: r5 = submenu; r4 is handed on to the text script. */
Next chip_takeAndGivePackedChips_812CDAC(void) {
    u32 saved_r4 = R4;
    apply_chip_slots_and_notify(G(SubMenu, R5), R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_clearAndFadeIfFlag8_812CDF4 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
JumpOffsetResult read_jump_offset00(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u8 rfu_should_restart_wireless_link(void);
/* generated wrapper: rfu_shouldRestartWirelessLink calls its typed function rfu_should_restart_wireless_link directly (C values, no guest registers) */
static inline u32 call_rfu_shouldRestartWirelessLink(void) {
    return rfu_should_restart_wireless_link();
}

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC(void) {
    clear_eStruct200BC30();
}

void eStruct200BC30_store_jump_offset00(u8 offset);
/* generated wrapper: eStruct200BC30_setJumpOffset00 calls its typed function eStruct200BC30_store_jump_offset00 directly (C values, no guest registers) */
static inline void call_eStruct200BC30_setJumpOffset00(u32 offset) {
    eStruct200BC30_store_jump_offset00((u8)offset);
}

u32 set_struct_byte_01(u8 value);
/* generated wrapper: eStruct200BC30_setByte01 calls its typed function set_struct_byte_01 directly (C values, no guest registers) */
static inline void call_eStruct200BC30_setByte01(u32 value) {
    set_struct_byte_01((u8)value);
}

enum {
    CHATBOX_CLEAR_AND_FADE_FLAG = 0x8, /* chatbox event flag that requests the reset and fade */
    SUBMENU_SUBSTATE_FADING = 0xC,     /* submenu sub-state while the fade runs */
    LINK_RESET_FADE_TYPE = 0xC,        /* screen fade type used after the reset */
    LINK_RESET_FADE_STEP = 0x10,       /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_eStruct200BC30_clearAndFadeIfFlag8_812CDF4 = 0 /* the fade runs in the first fade slot */
};

/* What the routine leaves behind for its caller. */

/* If the chatbox flag is set, reset the work struct (keeping its jump offset and
 * recording whether the wireless link should restart), mark the submenu as
 * fading and start a screen fade. Otherwise only the flag test result changes;
 * the other values are returned as they came in. */
ScreenFadeOutcome start_fade_after_chatbox_check(SubMenu *submenu, u32 incoming_params, bool incoming_carry,
                                                 bool incoming_overflow) {
    ScreenFadeOutcome out;
    u32 flag_state = chatbox_mask_eFlags(CHATBOX_CLEAR_AND_FADE_FLAG);

    if (flag_state == 0) {
        out.fade_params = incoming_params;
        out.nz_source = flag_state;
        out.carry = incoming_carry;
        out.overflow = incoming_overflow;
        return out;
    }

    /* Keep the jump offset and the wireless-restart flag across the clear. */
    u32 saved_jump_offset = read_jump_offset00().offset_byte;
    u32 restart_flag = call_rfu_shouldRestartWirelessLink();
    call_clearStruct200BC30_803EBAC();
    call_eStruct200BC30_setJumpOffset00(saved_jump_offset);
    call_eStruct200BC30_setByte01(restart_flag);

    submenu->SubStateOffset = SUBMENU_SUBSTATE_FADING;
    ScreenFadeResult fade = set_screen_fade(LINK_RESET_FADE_TYPE, LINK_RESET_FADE_STEP,
                                            FIRST_FADE_SLOT_OFFSET_eStruct200BC30_clearAndFadeIfFlag8_812CDF4);

    out.fade_params = fade.fade_params;
    /* The flags are those of the fade routine's last compare. */
    out.nz_source = fade.cmpLhs - fade.cmpRhs;
    out.carry = fade.cmpLhs >= fade.cmpRhs;
    out.overflow = (((fade.cmpLhs ^ fade.cmpRhs) & (fade.cmpLhs ^ out.nz_source)) >> 31) != 0;
    return out;
}

Next eStruct200BC30_clearAndFadeIfFlag8_812CDF4(void) {
    ScreenFadeOutcome out = start_fade_after_chatbox_check(G(SubMenu, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R2 = out.fade_params;
    cpu.c = out.carry, cpu.v = out.overflow;
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchById ── */
void run_comm_step_sub_state(u8 *comm);
void update_link_state(SubMenu *submenu, u32 stop_arg_a, u32 stop_arg_b);
BattleSceneSetupResult battle_scene_setup(SubMenu *entity, u32 stop_value_a, u32 stop_value_b);
void link_menu_idle_step(void);
void draw_screen_element_if_unused(void);

/* The steps of off_812CE40: byte offsets into the table (0812AC15, 0812CE51, 0812CEA5, 0812CEED) */
enum { CHIP_TRADE_COMM_STEP = 0, CHIP_TRADE_STOP_LINK = 4, CHIP_TRADE_SCENE_AFTER_FADE = 8, CHIP_TRADE_IDLE = 12 };

/* Run the sub-state that the byte at 0xC selects, then draw the screen. Returns the menu, which the scene set-up
 * may replace. */
static SubMenu *dispatch_submenu_by_id(SubMenu *menu, u32 stop_arg_a, u32 stop_arg_b) {
    switch (menu->SubStateOffset) {
    case CHIP_TRADE_COMM_STEP:
        run_comm_step_sub_state((u8 *)menu);
        break;
    case CHIP_TRADE_STOP_LINK:
        update_link_state(menu, stop_arg_a, stop_arg_b);
        break;
    case CHIP_TRADE_SCENE_AFTER_FADE:
        menu = (SubMenu *)(uintptr_t)battle_scene_setup(menu, stop_arg_a, stop_arg_b).entity_addr;
        break;
    case CHIP_TRADE_IDLE:
        link_menu_idle_step();
        break;
    default: /* no such step in the table */
        break;
    }
    draw_screen_element_if_unused();
    return menu;
}

Next submenu_dispatchById(void) {
    R5 = (u32)(uintptr_t)dispatch_submenu_by_id(G(SubMenu, R5), R9, R11);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_stopRfuOrClearAndFade_812CE50 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
Rec_eStruct200BC30 *eStruct200BC30_address(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
JumpOffsetResult read_jump_offset00(void);
u8 rfu_should_restart_wireless_link(void);
void clear_eStruct200BC30(void);
void eStruct200BC30_store_jump_offset00(u8 offset);
u32 set_struct_byte_01(u8 value);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* The wireless link record at eStruct200BC30: layout as this function uses it. */
typedef struct {
    u8 unk_00[14];
    u8 LinkState;
} LinkRecord;

enum {
    CHATBOX_FLAG_LINK_CHECK = 0x80,
    CHATBOX_FLAG_LINK_READY = 0x08,
    SUBMENU_STATE_RESTART = 0x8,
    SUBMENU_STATE_STOP_LINK = 0xC,
    LINK_STATE_ACTIVE = 2,
    RESTART_FADE_TYPE = 0xC,
    RESTART_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET = 0,
};

/* Return address of the request wait, which the wait hands back to its caller. */
#define WAIT_REQ_RETURN_ADDRESS 0x0812CE79

/* Updates the wireless link. If chatbox flag 0x80 is set, it does nothing unless
 * flag 0x08 is also set; if the link is then active, it stops wireless mode and
 * waits for the request to complete. Otherwise it resets the link: it keeps the
 * jump offset and restart flag across a clear of the link record, selects the
 * restart state and starts a screen fade. */
void update_link_state(SubMenu *submenu, u32 stop_arg_a, u32 stop_arg_b) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_LINK_CHECK) != 0) {
        if (chatbox_mask_eFlags(CHATBOX_FLAG_LINK_READY) == 0) {
            return;
        }

        if (((const LinkRecord *)eStruct200BC30_address())->LinkState == LINK_STATE_ACTIVE) {
            submenu->SubStateOffset = SUBMENU_STATE_STOP_LINK;
            request_stop_mode(stop_arg_a, stop_arg_b);
            rfu_wait_req_complete(WAIT_REQ_RETURN_ADDRESS);
            return;
        }
    }

    /* Restart path: save the current jump offset and restart flag, then clear. */
    JumpOffsetResult jump = read_jump_offset00();
    u8 restart_flag = rfu_should_restart_wireless_link();
    clear_eStruct200BC30();
    eStruct200BC30_store_jump_offset00(jump.offset_byte);
    set_struct_byte_01(restart_flag);
    submenu->SubStateOffset = SUBMENU_STATE_RESTART;

    set_screen_fade(RESTART_FADE_TYPE, RESTART_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
}

/* eStruct200BC30_stopRfuOrClearAndFade_812CE50: thin adapter. The submenu comes from r5 and the
 * stop-mode arguments from r9 and r11. Stopping the wireless adapter may change
 * r6 and r7, so they are restored from their entry values. */
Next eStruct200BC30_stopRfuOrClearAndFade_812CE50(void) {
    u32 saved_r6 = R6, saved_r7 = R7, saved_r9 = R9, saved_r11 = R11;
    update_link_state(G(SubMenu, R5), R9, R11);
    R6 = saved_r6;
    R7 = saved_r7;
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneAfterFade_812CEA4 ── */
u32 screen_fade_active_flag(void);
JumpOffsetResult read_jump_offset00(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state_r5, u32 *out_r0, u32 *out_r1);
u32 load_entity_jump_offset00_gfx(SubMenu *entity);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
void zero_fill_by_word(u32 dest, u32 size);
u32 screens3_load_background_tiles(void);
u32 spawn_emotion_records(u32 record);

enum {
    UNK_20251A0_BYTES = 4 * sizeof(unk_20251A0[0]),
    SCREEN_FADE_BUSY = 1,            /* fade flag value that postpones the setup */
    SCENE_READY_JUMP_OFFSET = 0x10,  /* jump offset of the entity once the scene is set up */
    AFTER_RFU_WAIT_ADDR = 0x0812CEBD /* code address the RFU wait returns to */
};

/* Battle scene setup that runs once the screen fade has finished (bn6f battle_initSceneAfterFade_812CEA4).
 * The two stop values are handed on to the wireless adapter stop request. */
BattleSceneSetupResult battle_scene_setup(SubMenu *entity, u32 stop_value_a, u32 stop_value_b) {
    BattleSceneSetupResult result;
    u32 init_status;
    u32 scene_variant;
    SubStateResult sub_state;

    /* Nothing to do while the screen fade is still active. */
    result.status = screen_fade_active_flag();
    result.entity_addr = (uintptr_t)entity;
    if (result.status == SCREEN_FADE_BUSY) {
        return result;
    }

    /* If the jump offset is nonzero, stop RFU REQ mode and wait for it to finish. */
    if (read_jump_offset00().offset_byte != 0) {
        request_stop_mode(stop_value_a, stop_value_b);
        rfu_wait_req_complete(AFTER_RFU_WAIT_ADDR);
    }

    /* Set up the battle scene and entity graphics. */
    init_battle_scene_sub_8129248((Rec_init_battle_scene_sub_8129248_state_r5 *)entity, &init_status, &scene_variant);
    load_entity_jump_offset00_gfx(entity);
    sub_state = update_menu_sub_state((uintptr_t)entity, (BattleObject *)entity);
    result.entity_addr = (uintptr_t)sub_state.objectAddr;

    entity->JumpOffset03 = SCENE_READY_JUMP_OFFSET;
    entity->NextIndex = 0;

    /* Clear the RAM block at unk_20251A0 and load the background tiles. */
    zero_fill_by_word(A_unk_20251A0, UNK_20251A0_BYTES);
    screens3_load_background_tiles();

    /* Spawn the enemy struct records from the battle setup table. */
    result.status = spawn_emotion_records(A_byte_8129150);
    return result;
}

/* battle_initSceneAfterFade_812CEA4(r5, r9, r11): thin adapter. R1 and R3 are what the fade check leaves; later calls
 * overwrite them when the setup runs. Both paths end with the flags of an equal compare. */
Next battle_initSceneAfterFade_812CEA4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_r11 = R11;
    BattleSceneSetupResult result = battle_scene_setup(G(SubMenu, R5), R9, R11);
    R5 = result.entity_addr;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── nullsub_812CEEC ── */
void link_menu_idle_step(void) {
}

Next nullsub_812CEEC(void) {
    link_menu_idle_step();
    RETURN_TO_CALLER();
}

/* ── link_compareRecordsStep_812CEF0 ── */
JumpOffsetResult read_jump_offset00(void);
void render_chip_pack_screen_tiles(SubMenu *screen);
u32 run_npc_dialog_41(u8 dialogParam, T4BattleObject *npc);
LinkState *eLinkState_address(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
LinkSyncRecord *get_link_state_unk38(void);
u32 compare_link_states(const LinkSyncRecord *records);
u32 run_chatbox_text_script(u32 script_idx);
void update_submenu_cursor_and_tiles(u32 toggleAux, SubMenu *menu);
LinkFrameResult link_dispatch_mode_handler(void);
void enter_text_state(SubMenu *menu);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);
saved_regs draw_submenu_screen_element(u32 held_first, u32 held_second, u32 held_third, u32 held_fourth);

enum {
    MESSAGE_TEXT_SCRIPT = 0x40,
    DIALOG_PARAM_link_compareRecordsStep_812CEF0 = 0x20,
    STEP_MESSAGE = 0x24,
    MENU_FLAG_EXCHANGE_DONE = 0x10,
    TEXT_PARAM_DEFAULT = 4,
    TEXT_PARAM_OTHER = 3,
    CHOICE_WITH_DEFAULT_TEXT = 8,
    CHOICE_SETTLED = 0x10
};

/* Process the link exchange and update the chip pack submenu. */
static void update_chip_pack_link_sub_812CEF0(SubMenu *menu, u32 status) {
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        send_menu_position(menu);
    }

    if (status & LINK_FRAME_SKIP_CHECK) {
        bool showDialog = read_jump_offset00().offset_byte == 0;
        render_chip_pack_screen_tiles(menu);
        if (showDialog) {
            run_npc_dialog_41(DIALOG_PARAM_link_compareRecordsStep_812CEF0, (T4BattleObject *)menu);
        }
        return;
    }

    const LinkState *link = eLinkState_address();
    u32 counter = 0;
    LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);

    if (records != NULL && link_records_match(records, link)) {
        s32 rank = compare_link_states(records);

        if (rank <= LINK_RANK_OTHER_TOP) {
            run_chatbox_text_script(MESSAGE_TEXT_SCRIPT);

            /* Enter the message state and mark the exchange as complete. */
            menu->JumpOffset02 = STEP_MESSAGE;
            menu->MenuFlags |= MENU_FLAG_EXCHANGE_DONE;
            menu->TextParam = TEXT_PARAM_DEFAULT;

            if (rank != LINK_RANK_OTHER_TOP) {
                menu->TextParam = menu->CursorBPrev == CHOICE_WITH_DEFAULT_TEXT ? TEXT_PARAM_DEFAULT : TEXT_PARAM_OTHER;
                menu->CursorBPrev = CHOICE_SETTLED;
            }
        } else if (rank == LINK_NO_RESULT) {
            update_submenu_cursor_and_tiles(link->LinkModeId, menu);
            return;
        }
    }

    render_chip_pack_screen_tiles(menu);
}

/* Run one frame of the record comparison, then redraw the chip pack screen. */
static void update_chip_pack_screen(SubMenu *menu) {
    menu->ListRow = menu->PetSlot;

    u32 status = link_dispatch_mode_handler().status;

    switch (status) {
    case LINK_FRAME_WAITING:
        break;

    case LINK_FRAME_FAILED:
        enter_text_state(menu);
        render_chip_pack_screen_tiles(menu);
        break;

    default:
        update_chip_pack_link_sub_812CEF0(menu, status);
        break;
    }

    /* Both drawing routines work on the menu; the other values are only handed back. */
    SavedRegs_battle_renderChipPackScreenTilemap drawState = {0, (uintptr_t)menu, 0, 0};
    render_chip_pack_screen(drawState);
    draw_submenu_screen_element(0, (uintptr_t)menu, 0, 0);
}

Next link_compareRecordsStep_812CEF0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_chip_pack_screen(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsSetState1C_812CFD4 ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
ModeCheckResult check_mode_or_link_state(void);
LinkConnectionTypes read_link_connection_type(const LinkSyncRecord *base);
void enter_text_state(SubMenu *menu);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);
saved_regs draw_submenu_screen_element(u32 held_first, u32 held_second, u32 held_third, u32 held_fourth);

enum {
    PLAYER_COUNT_link_checkRecordsSetState1C_812CFD4 = 2,
    LINK_TYPE_8 = 8,
    LINK_TYPE_16 = 0x10,
    LINK_TEXT_STATE = 0x1C,
    MENU_REDRAW_FLAG = 0x10
};

/* what the record search yields when there is no complete pair */
#define NO_RECORD_PAIR 0xFFFFFFFF

/* The three words this handler leaves for its caller. */
typedef struct {
    u32 progress;    /* the link frame status, then the address of the record pair */
    u32 link_state;  /* address of our link state once the records are checked */
    u32 last_record; /* address of the second player's record */
} LinkMenuWords;

/* Do both records carry the word and the mode id of our own link state?
 * A wrong word stops the check at once. */
static bool both_records_match_link_checkRecordsSetState1C_812CFD4(const LinkSyncRecord *records,
                                                                   const LinkState *link) {
    bool modes_match = true;
    for (u32 i = 0; i < PLAYER_COUNT_link_checkRecordsSetState1C_812CFD4; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return false;
        }
        if (records[i].LinkModeId != link->LinkModeId) {
            modes_match = false;
        }
    }
    return modes_match;
}

/* A type-16 request needs our type 16 and accepts either partner type.
 * A type-8 request needs our type 8 and a type-16 partner. */
static void accept_connection_types(SubMenu *menu, const LinkSyncRecord *records) {
    u32 requested_type = menu->CursorBPrev;
    if (requested_type != LINK_TYPE_16 && requested_type != LINK_TYPE_8) {
        return;
    }

    bool second_player = check_mode_or_link_state().is_set != 0;
    LinkConnectionTypes types = read_link_connection_type(records);
    u32 local_type = second_player ? types.second : types.first;
    u32 remote_type = second_player ? types.first : types.second;

    if (requested_type == LINK_TYPE_16) {
        if (local_type != LINK_TYPE_16) {
            return;
        }
        if (remote_type != LINK_TYPE_16 && remote_type != LINK_TYPE_8) {
            return;
        }
    } else {
        if (remote_type != LINK_TYPE_16) {
            return;
        }
        if (local_type != LINK_TYPE_8) {
            return;
        }
    }

    menu->JumpOffset02 = LINK_TEXT_STATE;
    menu->SubStateOffset = 0;
    menu->JumpOffset03 = 0;
}

/* Run one link frame: send our choice, check both players' records, then redraw if the menu asks for it. */
static LinkMenuWords update_link_menu(SubMenu *menu, u32 progress, u32 link_state, u32 last_record) {
    LinkMenuWords words = {progress, link_state, last_record};
    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_FRAME_FAILED) {
        enter_text_state(menu);
    } else if (status != LINK_FRAME_WAITING) {
        words.progress = status;

        if (!(status & LINK_FRAME_SKIP_SEND)) {
            LinkSyncRecord *outgoing = copy_link_state_to_end();
            menu->Unk_0a = menu->ListRow;
            outgoing->State = menu->CursorBPrev;
        }

        if (!(status & LINK_FRAME_SKIP_CHECK)) {
            const LinkState *link = eLinkState_address();
            u32 slot_counter = 0;
            const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &slot_counter);

            words.link_state = (uintptr_t)link;
            if (records == NULL) {
                words.progress = NO_RECORD_PAIR;
            } else {
                words.progress = (uintptr_t)records;
                words.last_record = (uintptr_t)&records[PLAYER_COUNT_link_checkRecordsSetState1C_812CFD4 - 1];
                if (both_records_match_link_checkRecordsSetState1C_812CFD4(records, link)) {
                    accept_connection_types(menu, records);
                }
            }
        }
    }

    if (menu->MenuFlags & MENU_REDRAW_FLAG) {
        SavedRegs_battle_renderChipPackScreenTilemap held = {words.progress, (uintptr_t)menu, words.link_state,
                                                             words.last_record};
        render_chip_pack_screen(held);
        draw_submenu_screen_element(words.progress, (uintptr_t)menu, words.link_state, words.last_record);
    }
    return words;
}

Next link_checkRecordsSetState1C_812CFD4(void) {
    u32 menu_address = R5;
    LinkMenuWords words = update_link_menu(G(SubMenu, R5), R4, R6, R7);
    R4 = words.progress;
    R5 = menu_address;
    R6 = words.link_state;
    R7 = words.last_record;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsAndSetState14_812D0C0 ── */
LinkFrameResult link_dispatch_mode_handler(void);
void t4_enterTextState1C(SubMenu *menu);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
LinkSyncRecord *get_link_state_unk38(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 hide_chatbox_visible(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    PLAYER_COUNT_link_checkRecordsAndSetState14_812D0C0 = 2,
    TEXT_PARAM_link_checkRecordsAndSetState14_812D0C0 = 0x13,
    SENT_VALUE = 0x800,
    CHATBOX_READY_FLAG = 8,
    FADE_KIND = 0xC,
    FADE_SPEED = 0x10,
    STEP_FADE = 0x14
};

/* Do both records carry the word and the mode id of our own link state? */
static bool both_records_match_link_checkRecordsAndSetState14_812D0C0(const LinkSyncRecord *records,
                                                                      const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_link_checkRecordsAndSetState14_812D0C0; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
    }
    return true;
}

/* Send our choice; when both players' records match and the chatbox is ready, close it, fade out and go to the fade step. */
static void check_both_records_link_checkRecordsAndSetState14_812D0C0(SubMenu *menu) {
    menu->TextParam = TEXT_PARAM_link_checkRecordsAndSetState14_812D0C0;
    u32 status = link_dispatch_mode_handler().status;
    if (status == LINK_FRAME_FAILED) {
        t4_enterTextState1C(menu);
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = SENT_VALUE;
    }
    if (status & LINK_FRAME_SKIP_CHECK) {
        return;
    }
    const LinkState *link = eLinkState_address();
    const LinkSyncRecord *records = scan_and_advance(get_link_state_unk38(), menu);
    if (records == NULL) {
        return;
    }
    if (!both_records_match_link_checkRecordsAndSetState14_812D0C0(records, link) ||
        chatbox_mask_eFlags(CHATBOX_READY_FLAG) == 0) {
        return;
    }
    hide_chatbox_visible();
    set_screen_fade(FADE_KIND, FADE_SPEED, 0);
    menu->JumpOffset02 = STEP_FADE;
    menu->JumpOffset03 = 0;
    menu->PetSlot = 0;

    LinkSyncRecord *next = copy_link_state_to_end();
    menu->CursorBPrev = 0;
    next->State = 0;
    menu->ListRow = LINK_VALUE_FEDC;
    next->unk_0A = LINK_VALUE_FEDC;
}

/* link_checkRecordsAndSetState14_812D0C0: r5 = the menu; r4 to r7 end as they were. */
Next link_checkRecordsAndSetState14_812D0C0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    check_both_records_link_checkRecordsAndSetState14_812D0C0(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_runModeThenAdvanceStateAndDraw_812D164 ── */
u8 read_link_state(void);
u32 hide_chatbox_visible(void);
void clear_selected_field_elements(void);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
void enter_text_state(SubMenu *menu);
void copy_bg_tiles_to_block0(void);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);
saved_regs draw_submenu_screen_element(u32 held_first, u32 held_second, u32 held_third, u32 held_fourth);
RestoredRegs_t4_restoreBgTilemapAfterBattle restore_bg_tilemap_after_battle(u32 entry_r4, SubMenu *entry_r5,
                                                                            u32 entry_r6, u32 entry_r7);

/* The submenu work struct, layout as this function uses it: the byte that picks what is redrawn. */
typedef struct {
    u8 pad_00[0x1F];
    u8 TextState;
} LinkTextMenuRecord;

enum {
    /* text-state values */
    TEXT_STATE_RESTORE_BG = 0x08,
    TEXT_STATE_IDLE = 0x10,
    TEXT_STATE_FULL_DRAW = 0x20,

    /* link mode handler result that switches to the text state */
    LINK_RESULT_ENTER_TEXT = 4,

    /* bits of the other link mode handler results (except 1) */
    LINK_STATUS_HOLD_TEXT = 0x08,
    LINK_STATUS_SKIP_CAMERA = 0x10,

    /* link state during which the text state is not advanced */
    LINK_STATE_HOLDS_TEXT = 0x0C,

    /* the background is restored only while the menu's substate is below this */
    RESTORE_BG_SUBSTATE_END = 8
};

/* Redraw the chip pack screen and the animated submenu element on top of it. */
static void redraw_chip_pack_screen(SubMenu *menu, u32 link_value, u32 tile_flags, u32 draw_param) {
    SavedRegs_battle_renderChipPackScreenTilemap render_values = {link_value, (uintptr_t)menu, tile_flags, draw_param};

    render_chip_pack_screen(render_values);
    draw_submenu_screen_element(link_value, (uintptr_t)menu, tile_flags, draw_param);
}

/* Per-frame update of the battle text box during link play: run the link mode handler,
 * advance the text state (countdown, then copy it to the menu's state and hide the chatbox),
 * and redraw the screen parts that the current text state needs.
 * Returns the link handler's result if it was neither 1 nor "enter text", else link_value unchanged. */
static u32 update_link_battle_text(SubMenu *menu, u32 link_value, u32 tile_flags, u32 draw_param) {
    LinkTextMenuRecord *text = (LinkTextMenuRecord *)menu;
    LinkFrameResult frame = link_dispatch_mode_handler();
    u32 status = frame.status;

    if (status == LINK_RESULT_ENTER_TEXT) {
        enter_text_state(menu);
    } else if (status != 1) {
        link_value = status;

        if (!(status & LINK_STATUS_SKIP_CAMERA)) {
            /* copy the menu's two positions into the camera's end point */
            Rec_update_link_battle_text_camera *camera = (Rec_update_link_battle_text_camera *)copy_link_state_to_end();
            camera->unk_08 = menu->CursorBPrev;
            camera->unk_0A = menu->ListRow;
        }

        if (!(status & LINK_STATUS_HOLD_TEXT)) {
            u16 delay = menu->PieceXOrCount;
            if (delay != 0) {
                menu->PieceXOrCount = delay - 1;
            } else if (read_link_state() != LINK_STATE_HOLDS_TEXT) {
                u8 next_state = text->TextState;
                if (next_state == TEXT_STATE_IDLE) {
                    menu->PieceXOrCount = 0;
                }
                menu->JumpOffset02 = next_state;
                hide_chatbox_visible();
            }
        }
    }

    u8 text_state = text->TextState;

    if (text_state == TEXT_STATE_FULL_DRAW) {
        copy_bg_tiles_to_block0();
        redraw_chip_pack_screen(menu, link_value, tile_flags, draw_param);
    } else if (text_state == TEXT_STATE_RESTORE_BG) {
        if (menu->JumpOffset03 < RESTORE_BG_SUBSTATE_END) {
            restore_bg_tilemap_after_battle(link_value, menu, tile_flags, draw_param);
        }
    } else if (text_state != TEXT_STATE_IDLE) {
        clear_selected_field_elements();
        redraw_chip_pack_screen(menu, link_value, tile_flags, draw_param);
    }

    return link_value;
}

Next link_runModeThenAdvanceStateAndDraw_812D164(void) {
    u32 menu_address = R5, tile_flags = R6, draw_param = R7;
    R4 = update_link_battle_text(G(SubMenu, R5), R4, R6, R7);
    R5 = menu_address;
    R6 = tile_flags;
    R7 = draw_param;
    RETURN_TO_CALLER();
}

/* ── link_initState10FromTwoHalfwords_812D204 ── */
ModeCheckResult check_mode_or_link_state(void);
u32 set_fields_from_packed_word(u32 packed_word, u32 first_index, u32 field_c);
u32 expand_string_from_ram_table(u32 string_id, u32 table_index);
u32 draw_tile_strip_sub_812D954(u32 strip, SubMenu *state);
u32 run_chatbox_text_script(u32 script_idx);
u32 spawn_estructs_from_table(EmotionRecord *table_addr);
u32 apply_obj_oam_attr(u32 attrIndex, u32 structIndex);

enum {
    STATE_MOVE_SETUP = 0x10,
    STATE_NOWHERE_MESSAGE = 0x28,
    NOWHERE_TEXT_SCRIPT = 0x3C,
    PACKED_FIELDS_FIRST_INDEX = 3,
    PACKED_FIELDS_VALUE = 1,
    NAME_STRING_BUFFER = 1,
    TILE_STRIP_DRAWN = 1,
    MOVE_OAM_ATTR_INDEX = 0,
    MOVE_SPRITE_STRUCT_INDEX = 6
};

/* Set up the next camera move for the submenu, using the two halfword positions
 * stored in the pair of records. If there is nowhere to go (both ends are 0),
 * show a chatbox message instead. */
static void setup_camera_move(LinkSyncRecord *records, SubMenu *menu) {
    u32 first = records[0].unk_0A;
    u32 second = records[1].unk_0A;

    /* the link mode decides which record is the start and which is the end */
    if (check_mode_or_link_state().is_set != 0) {
        menu->ListRow = second;
        menu->PieceY = first;
    } else {
        menu->ListRow = first;
        menu->PieceY = second;
    }

    LinkSyncRecord *camera = copy_link_state_to_end();
    camera->unk_0A = LINK_VALUE_FEDB;
    menu->CursorBPrev = 0;
    camera->State = 0;

    menu->JumpOffset02 = STATE_MOVE_SETUP;
    menu->ByteTimer = 0;
    menu->JumpOffset03 = 0;
    menu->PieceXOrCount = 0;

    u32 string_id = set_fields_from_packed_word(menu->PieceY, PACKED_FIELDS_FIRST_INDEX, PACKED_FIELDS_VALUE);
    menu->PageScroll = expand_string_from_ram_table(string_id, NAME_STRING_BUFFER);
    draw_tile_strip_sub_812D954(TILE_STRIP_DRAWN, menu);

    u32 from = menu->ListRow;
    u32 to = menu->PieceY;
    if (from == to && from == 0) {
        menu->JumpOffset02 = STATE_NOWHERE_MESSAGE;
        menu->JumpOffset03 = 0;
        run_chatbox_text_script(NOWHERE_TEXT_SCRIPT);
        menu->PetSlot = 0;

        camera = copy_link_state_to_end();
        menu->CursorBPrev = 0;
        camera->State = 0;
        menu->ListRow = LINK_VALUE_FEDC;
        camera->unk_0A = LINK_VALUE_FEDC;
    } else {
        spawn_estructs_from_table(chip_pack_window_effects);
        apply_obj_oam_attr(MOVE_OAM_ATTR_INDEX, MOVE_SPRITE_STRUCT_INDEX);
    }
}

/* link_initState10FromTwoHalfwords_812D204(r4 = records, r5 = submenu) */
Next link_initState10FromTwoHalfwords_812D204(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    setup_camera_move(G(LinkSyncRecord, saved_r4), G(SubMenu, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_initChipPackScreen_812D298 ── */
Rec_unk_2037780 *submenu_work_address(void);
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_palette_3001960(void);
void zero_fill_bg_tile_id_blocks(void);
u32 apply_overlay_palette(u32 entry_index);
void reset_entity_records(void);
u32 hide_chatbox_visible(void);
u32 init_battle_chip_search_list(T4BattleObject *record);
call_decompAndCopyData_result_sub_812D310 run_decomp_init_sequence(void);
void load_background_tile_blocks(void);
SavedRegs_battle_renderChipPackScreenTilemap render_chip_pack_screen(
    SavedRegs_battle_renderChipPackScreenTilemap saved);
saved_regs draw_submenu_screen_element(u32 held_first, u32 held_second, u32 held_third, u32 held_fourth);
void spawn_chip_pack_slot0_group(u32 leader);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    BATTLE_RENDER_INFO_INIT = 0x1F40, /* initial LCD control value */
    CHIP_PACK_OVERLAY_PALETTE = 0x10,
    SUBMENU_WORK_CLEAR_SIZE = 0x80,
    CHIP_PACK_FADE_INDEX = 8,
    CHIP_PACK_FADE_TIMER = 0x10
};

/* layout as this function uses it: the two animation bytes of the chip pack screen's menu struct */
typedef struct {
    u8 pad_00[0x17];
    u8 AnimIndex;
    u8 AnimByte;
} ChipPackMenuAnim;

/* Chip pack submenu screen setup: clear video memory, reset the battle scene,
 * build the chip list, load and draw the screen, then start the fade. */
void init_battle_screen(SubMenu *menu) {
    /* The work buffer is fetched once and used for both the clear and the chip list. */
    Rec_unk_2037780 *work = submenu_work_address();

    zero_fill_vram_zeroFillVRAM();
    zero_fill_palette_3001960();
    zero_fill_bg_tile_id_blocks();
    apply_overlay_palette(CHIP_PACK_OVERLAY_PALETTE);

    reset_entity_records();
    hide_chatbox_visible();

    /* Reset the render info block: set the LCD control value and clear the scrolls. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = BATTLE_RENDER_INFO_INIT;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    zero_fill_by_eight_words((uintptr_t)work, SUBMENU_WORK_CLEAR_SIZE);
    u32 search_list_word = init_battle_chip_search_list((T4BattleObject *)work);
    run_decomp_init_sequence();
    load_background_tile_blocks();

    render_chip_pack_screen((SavedRegs_battle_renderChipPackScreenTilemap){0});
    draw_submenu_screen_element(0, 0, 0, 0);
    spawn_chip_pack_slot0_group(search_list_word);

    /* Advance the animation table and keep its two results in the menu struct. */
    anim_table_read_result anim = read_anim_table_byte(0, dword_8129180);
    ChipPackMenuAnim *menu_anim = (ChipPackMenuAnim *)menu;
    menu_anim->AnimIndex = anim.index;
    menu_anim->AnimByte = anim.byte;

    set_screen_fade(CHIP_PACK_FADE_INDEX, CHIP_PACK_FADE_TIMER, 0);
}

/* submenu_initChipPackScreen_812D298: r7 is restored to its entry value. */
Next submenu_initChipPackScreen_812D298(void) {
    u32 saved_r7 = R7;
    init_battle_screen(G(SubMenu, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_loadChipPackScreenAssets_812D310 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_load_init_refs(void);
/* generated wrapper: decomp_buildInitRefTable_812AF3C calls its typed function build_and_load_init_refs directly (C values, no guest registers) */
static inline void call_decomp_buildInitRefTable_812AF3C(void) {
    build_and_load_init_refs();
}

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

CopyListResult process_copy_list(const CopyListEntry *entry);

/* Runs the three init loaders, then decompresses or copies each asset of the chip
 * pack screen's table to its destination. The returned struct carries nothing:
 * it is all zero and callers ignore it. */
call_decompAndCopyData_result_sub_812D310 run_decomp_init_sequence(void) {
    call_decomp_buildInitRefTable_812AF3C();
    call_loadDecompressedAsset_812AF78();
    call_textScript_loadAndRunEmbeddedArchive_812AF84();
    /* The table has entries, so the two incoming scratch values are unused. */
    process_copy_list(decompInitRefTable_812D32C);
    return (call_decompAndCopyData_result_sub_812D310){0};
}

/* submenu_loadChipPackScreenAssets_812D310 */
Next submenu_loadChipPackScreenAssets_812D310(void) {
    run_decomp_init_sequence();
    RETURN_TO_CALLER();
}
