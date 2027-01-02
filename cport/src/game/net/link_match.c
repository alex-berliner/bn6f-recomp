/*
 * net/link_match.c
 * Runs link matches step by step: wait for records, scene, score rows, the random navi and its stats.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── link_resetOrStartWaitTimer_8130864 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_link_resetOrStartWaitTimer_8130864(void) {
    return read_jump_offset00().offset_byte;
}

void reset_comm_hardware(void);
/* generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 calls its typed function reset_comm_hardware directly (C values, no guest registers) */
static inline void call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    reset_comm_hardware();
}

u32 init_wait_timer(S200BC50 *self, u32 *status);
/* generated wrapper: battle_initWaitTimer calls its typed function init_wait_timer directly (C values, no guest registers) */
static inline void call_battle_initWaitTimer(S200BC50 *self) {
    u32 status;
    init_wait_timer(self, &status);
}

enum {
    SUBMENU_STEP_AFTER_WAIT_SETUP = 0x1C /* submenu jump offset selected once the link/wait setup is done */
};

/* Reset the link hardware or start the battle wait timer, then move the submenu to
 * its next step. The two leading values are handed back to the caller unchanged. */
WaitTimerRegs link_resetOrStartWaitTimer(u32 first_passthrough, u32 second_passthrough, SubMenu *menu,
                                         S200BC50 *wait_timer) {
    /* Jump offset 0 means no link jump is pending: reset the link hardware and
     * buffers. Otherwise start the battle wait timer. */
    if (call_eStruct200BC30_getJumpOffset00_link_resetOrStartWaitTimer_8130864() == 0) {
        call_link_resetHardwareAndClearLinkBuffers_81440D8();
    } else {
        call_battle_initWaitTimer(wait_timer);
    }

    /* Select the next submenu step and restart its sub-states. */
    menu->JumpOffset02 = SUBMENU_STEP_AFTER_WAIT_SETUP;
    menu->SubStateOffset = 0;
    menu->JumpOffset03 = 0;

    WaitTimerRegs out = {first_passthrough, second_passthrough, (uintptr_t)menu};
    return out;
}

/* link_resetOrStartWaitTimer_8130864(r5 = submenu, r7 = wait timer) -> r0, r4, r5 preserved */
Next link_resetOrStartWaitTimer_8130864(void) {
    WaitTimerRegs out = link_resetOrStartWaitTimer(R0, R4, G(SubMenu, R5), G(S200BC50, R7));
    R0 = out.r0;
    R4 = out.r4;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── battle_updateFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result_battle_updateFrame;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_updateFrame
call_entity_runAllUpdateHandlers_80465BC_battle_updateFrame(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_updateFrame){R2, R3, R4,  R5,  R6, R7,
                                                                                R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_updateEStructSprites_80465F8_result_battle_updateFrame;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_updateFrame
call_battle_updateEStructSprites_80465F8_battle_updateFrame(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_updateFrame){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1;
} call_eStruct200BC30_getJumpOffset00_result_battle_updateFrame;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_updateFrame
call_eStruct200BC30_getJumpOffset00_battle_updateFrame(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_updateFrame){R0, R1};
}

/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline void call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
}

/* Calls a battle state handler through its jump-table address (mov lr, pc; bx r0).
 * register form: the handler address is a code address, not a wrapper-covered function. */
static void call_guest_handler_battle_updateFrame(u32 handler, u32 handler_index) {
    R0 = handler;
    R1 = handler_index;
    GUEST_CALL_ADDR(handler);
}

/* Body of battle_updateFrame for the battle object in r5.
 * 1. Runs the state handler selected by the byte at +2. The table index is a byte offset, not scaled.
 * 2. Unless flag 0x08 at +0x1B is set, runs the entity update handlers and the sprite update.
 * 3. Returns the jump offset; a nonzero offset triggers the custom chip cursor setup. */
static u32 update_battle_frame(Rec_update_battle_frame_object *object) {
    u32 handler_index = object->unk_02;
    u32 handler = off_8130938[handler_index / sizeof(*off_8130938)];
    call_guest_handler_battle_updateFrame(handler, handler_index);

    if ((object->unk_1B & 0x08) == 0) {
        call_entity_runAllUpdateHandlers_80465BC_battle_updateFrame();
        call_battle_updateEStructSprites_80465F8_battle_updateFrame();
    }

    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_updateFrame().r0;
    if (jump_offset != 0) {
        call_battleObject_setupCustomChipCursorState_803C59C(0, 0);
    }
    return jump_offset;
}

/* battle_updateFrame: r5 = battle object. The original's last flag-setting instruction is cmp r0, #0
 * on the jump offset when the offset is zero. Callers that branch on nz after that path may differ and
 * need checking against the original. */
Next battle_updateFrame(void) {
    u32 jump_offset = update_battle_frame(G(Rec_update_battle_frame_object, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_waitLinkRecordsForCutscene ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 screen_fade_active_flag(void);
void init_cutscene_scene(SubMenu *scene, u32 script_context);
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot);

/* rfu_waitLinkRecordsForCutscene: 0813096C-08130A04 THUMB, bn6f asm36.s:1301
 *
 * Waits for the link-record exchange before a cutscene. Sets the wait flag, dispatches
 * the link mode, and once the link records match and the screen fade has finished,
 * moves the cutscene scene state on.
 */

enum { PLAYER_COUNT_rfu_waitLinkRecordsForCutscene = 2, LINK_WAIT_TEXT_PARAM = 0x20, STEP_CUTSCENE_STARTED = 4 };

/* Do both records carry the word and the mode id of our own link state, and the cutscene marker? */
static bool both_cutscene_records_match(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_rfu_waitLinkRecordsForCutscene; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId ||
            records[i].unk_0A != LINK_VALUE_FEDC) {
            return false;
        }
    }
    return true;
}

static void wait_link_records_for_cutscene(SubMenu *menu, u32 fade_slot) {
    /* Mark the cutscene wait as running, then dispatch the link mode. */
    menu->TextParam = LINK_WAIT_TEXT_PARAM;
    LinkFrameResult frame = link_dispatch_mode_handler();
    if (frame.status == LINK_FRAME_FAILED) {
        show_dialog_state24(menu, frame.sound_param, fade_slot);
        return;
    }
    if (frame.status == LINK_FRAME_WAITING) {
        return;
    }
    if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
        /* Send the cutscene marker with our link state. */
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        menu->CursorBPrev = 0;
        outgoing->State = 0;
        outgoing->unk_0A = LINK_VALUE_FEDC;
    }
    if (frame.status & LINK_FRAME_SKIP_CHECK) {
        return;
    }

    const LinkState *link = eLinkState_address();
    u32 counter = 0; /* filled by the scan, not needed here */
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);
    if (records == NULL) {
        return;
    }
    if (!both_cutscene_records_match(records, link)) {
        return;
    }
    if (screen_fade_active_flag() == 1) {
        return;
    }

    /* Both players are ready: start the cutscene scene and reset the wait state. */
    menu->PageScrollPrev = menu->ListRow;
    /* The scene's script context is the address just past the matched records. */
    init_cutscene_scene(menu, (uintptr_t)(records + PLAYER_COUNT_rfu_waitLinkRecordsForCutscene));
    menu->JumpOffset02 = STEP_CUTSCENE_STARTED;
    menu->PetSlot = 0;
    menu->ListRow = LINK_VALUE_FEDC;
}

Next rfu_waitLinkRecordsForCutscene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    wait_link_records_for_cutscene(G(SubMenu, R5), R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_linkMatchObjectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 flagged_field_from_result(void);
/* generated wrapper: unk2037780_getByteCWithBit15_81312D8 calls its typed function flagged_field_from_result directly (C values, no guest registers) */
static inline u32 call_sub_81312D8(void) {
    return flagged_field_from_result();
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00(void) {
    return read_jump_offset00().offset_byte;
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_e_linkMatchObjectUpdate(void) {
    return eLinkState_address();
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_e_linkMatchObjectUpdate(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void link_match_show_script67(void);
/* generated wrapper: e_linkMatchShowScript67 calls its typed function link_match_show_script67 directly (C values, no guest registers) */
static inline void call_e_linkMatchShowScript67(void) {
    link_match_show_script67();
}

void chatbox_threeChoiceMenuUpdate_impl(Rec_step_link_match_states *entryBase,
                                        Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox *chatbox, u32 callerR6);
/* generated wrapper: chatbox_threeChoiceMenuUpdate calls its typed function chatbox_threeChoiceMenuUpdate_impl directly (C values, no guest registers) */
static inline void call_chatbox_threeChoiceMenuUpdate(Rec_step_link_match_states *entryBase,
                                                      Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox *chatbox,
                                                      u32 callerR6) {
    chatbox_threeChoiceMenuUpdate_impl(entryBase, chatbox, callerR6);
}

void copy_bg_tile_block_11x3(void);
/* generated wrapper: e_copyBgTileBlock11x3 calls its typed function copy_bg_tile_block_11x3 directly (C values, no guest registers) */
static inline void call_e_copyBgTileBlock11x3(void) {
    copy_bg_tile_block_11x3();
}

LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 compare_link_states(const LinkSyncRecord *records);
void link_resetOrWaitAndSwitchState(SubMenu *menu, S200BC50 *wait_timer);
u32 run_chatbox_text_script(u32 script_idx);
void exit_link_match_state(Rec_exit_link_match_state_obj *obj, u32 sound_param);
void tick_sub_state(void);
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot);
u32 screen_fade_active_flag(void);
StepAnimResult queue_battle_sprite(void);

enum {
    LINK_MODE_SKIP = 1,           /* dispatcher result: only redraw */
    LINK_MODE_DIALOG = 4,         /* dispatcher result: show the event dialog */
    LINK_STATUS_JUMP = 0x08,      /* status bit: check for a pending jump */
    LINK_STATUS_NO_CAMERA = 0x10, /* status bit: skip the camera state copy */
    LINK_COMPARE_PEER_AHEAD = 2,  /* highest comparison rank that resets or waits */
    LINK_COMPARE_MATCH = 4,
    LINK_COMPARE_MENU = 0xFF,

    PLAYER_COUNT_e_linkMatchObjectUpdate = 2,
    MATCH_TEXT_PARAM = 0x20,
    PENDING_TEXT_PARAM = 4,
    CHOICE_ACCEPTED = 8,
    ACCEPTED_TEXT_PARAM = 4,
    OTHER_TEXT_PARAM = 3,
    CHOICE_HANDLED = 0x10,
    MATCHED_STEP = 8,
    MATCHED_LIST_ROW = 0xFED9,
    JUMP_STEP = 0x30,
    JUMP_SUBSTATE = 4,
    JUMP_DELAY_FRAMES = 0xF0,
    LINK_RANK_TEXT_SCRIPT = 0x40,
    LINK_PROCEED_TEXT_SCRIPT = 0x41
};

/* Run the three-choice menu unless the screen fade flag is set. */
static void update_choice_menu(Rec_step_link_match_states *choice_records,
                               Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox *chatbox, u32 choice_context) {
    if (screen_fade_active_flag() != 1) {
        call_chatbox_threeChoiceMenuUpdate(choice_records, chatbox, choice_context);
    }
}

/* Do both players' records carry the word and the mode id of our own link state? */
static bool both_records_match_e_linkMatchObjectUpdate(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_e_linkMatchObjectUpdate; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
    }
    return true;
}

/* One step of the link match object's logic, before the background is redrawn.
 * Returns true if a jump is pending and the object has to switch over to it. */
static bool step_link_match(Rec_step_link_match_states *dialog_records, SubMenu *menu, u32 dialog_context,
                            u32 fade_slot) {
    menu->TextParam = MATCH_TEXT_PARAM;
    menu->ListRow = call_sub_81312D8();

    LinkFrameResult frame = link_dispatch_mode_handler();

    if (frame.status == LINK_MODE_DIALOG) {
        show_dialog_state24(menu, frame.sound_param, fade_slot);
        update_choice_menu(dialog_records, (Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox *)menu, dialog_context);
        return false;
    }
    if (frame.status == LINK_MODE_SKIP) {
        return false;
    }

    if (!(frame.status & LINK_STATUS_NO_CAMERA)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow;
    }

    if (frame.status & LINK_STATUS_JUMP) {
        return call_eStruct200BC30_getJumpOffset00() == 0;
    }

    LinkState *link = call_link_getELinkStateAddress_803E8F8_e_linkMatchObjectUpdate();
    u32 counter = fade_slot;
    LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);
    if (records == NULL) {
        return false;
    }

    /* Both players' link states must agree with the local one */
    if (!both_records_match_e_linkMatchObjectUpdate(records, link)) {
        return false;
    }

    u32 rank = compare_link_states(records);

    if ((s32)rank <= LINK_COMPARE_PEER_AHEAD) {
        link_resetOrWaitAndSwitchState(menu, (S200BC50 *)&records[1]);
        menu->TextParam = PENDING_TEXT_PARAM;
        if (rank != LINK_COMPARE_PEER_AHEAD) {
            run_chatbox_text_script(LINK_RANK_TEXT_SCRIPT);
            u32 text_param = OTHER_TEXT_PARAM;
            if (menu->CursorBPrev == CHOICE_ACCEPTED) {
                text_param = ACCEPTED_TEXT_PARAM;
            }
            menu->TextParam = text_param;
            menu->CursorBPrev = CHOICE_HANDLED;
        }
    } else if (rank == LINK_COMPARE_MENU) {
        update_choice_menu((Rec_step_link_match_states *)records,
                           (Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox *)menu, (uintptr_t)link);
    } else if (rank != LINK_COMPARE_MATCH) {
        /* B backs out of the match */
        if (!call_IsButtonPressed_e_linkMatchObjectUpdate(JOYPAD_B)) {
            exit_link_match_state((Rec_exit_link_match_state_obj *)menu, link->LinkModeId);
        }
    } else {
        if (records[0].unk_0A != records[1].unk_0A) {
            call_e_linkMatchShowScript67();
        } else {
            /* The players match: advance the object to its next state */
            menu->JumpOffset02 = MATCHED_STEP;
            menu->JumpOffset03 = 0;
            copy_link_state_to_end();
            menu->CursorBPrev = 0;
            menu->ListRow = MATCHED_LIST_ROW;
            tick_sub_state();
            run_chatbox_text_script(LINK_PROCEED_TEXT_SCRIPT);
        }
    }
    return false;
}

/* Update the link match object, then redraw its background block. */
static void update_link_match_object(Rec_step_link_match_states *dialog_records, SubMenu *menu, u32 dialog_context,
                                     u32 fade_slot) {
    bool start_jump = step_link_match(dialog_records, menu, dialog_context, fade_slot);

    call_e_copyBgTileBlock11x3();
    queue_battle_sprite();

    if (start_jump) {
        menu->JumpOffset02 = JUMP_STEP;
        menu->Unk_1f = JUMP_SUBSTATE;
        run_chatbox_text_script(LINK_PROCEED_TEXT_SCRIPT);
        ((Rec_step_link_match_chatObj *)menu)->unk_28 = JUMP_DELAY_FRAMES;
    }
}

Next e_linkMatchObjectUpdate(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_link_match_object(G(Rec_step_link_match_states, R4), G(SubMenu, R5), R6, R3);
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_tickAndCheckBothEntriesFed9_8130B30 ── */
LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_8130B30(void) {
    return eLinkState_address();
}

Rec_reset_and_snapshot_table_obj *reset_and_snapshot_table(Rec_reset_and_snapshot_table_obj *obj);
/* generated wrapper: link_resetBuffersAndCopyTableWithSum_81317A8 calls its typed function reset_and_snapshot_table directly (C values, no guest registers) */
static inline Rec_reset_and_snapshot_table_obj *call_sub_81317A8(Rec_reset_and_snapshot_table_obj *obj) {
    return reset_and_snapshot_table(obj);
}

void copy_bg_tile_block_11x3(void);
/* generated wrapper: e_copyBgTileBlock11x3 calls its typed function copy_bg_tile_block_11x3 directly (C values, no guest registers) */
static inline void call_e_copyBgTileBlock11x3_sub_8130B30(void) {
    copy_bg_tile_block_11x3();
}

LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot);
StepAnimResult queue_battle_sprite(void);

enum {
    PLAYER_COUNT_link_tickAndCheckBothEntriesFed9_8130B30 = 2,
    LINK_TEXT_PARAM = 0x21,
    RECORD_CONFIRM_MAGIC = 0xFED9,
    STEP_BOTH_CONFIRMED = 0x10
};

/* Do both players' records match our link state and carry the confirm mark? */
static bool both_records_confirmed(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_link_tickAndCheckBothEntriesFed9_8130B30; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return false;
        }
        if (records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
        if (records[i].unk_0A != RECORD_CONFIRM_MAGIC) {
            return false;
        }
    }
    return true;
}

/* Run the link mode handler; send our cursor position and, once both records are confirmed,
 * reset the link buffers and go to the next menu step. A failed link shows the dialog. */
static void exchange_link_records(SubMenu *menu, u32 fade_slot) {
    menu->TextParam = LINK_TEXT_PARAM;

    LinkFrameResult frame = link_dispatch_mode_handler();
    if (frame.status == LINK_FRAME_FAILED) {
        show_dialog_state24(menu, frame.sound_param, fade_slot);
        return;
    }
    if (frame.status == LINK_FRAME_WAITING) {
        return;
    }

    if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow;
    }
    if (frame.status & LINK_FRAME_SKIP_CHECK) {
        return;
    }

    const LinkState *link = call_link_getELinkStateAddress_803E8F8_sub_8130B30();
    const LinkSyncRecord *records = scan_and_advance(get_link_state_unk38(), menu);
    if (records == NULL || !both_records_confirmed(records, link)) {
        return;
    }

    menu = (SubMenu *)call_sub_81317A8((Rec_reset_and_snapshot_table_obj *)menu);
    menu->JumpOffset02 = STEP_BOTH_CONFIRMED;
    menu->ListTop = 0;
}

/* Per-frame link update of the menu; the background block and the sprite are redrawn on every path. */
static void link_frame_update(SubMenu *menu, u32 fade_slot) {
    exchange_link_records(menu, fade_slot);
    call_e_copyBgTileBlock11x3_sub_8130B30();
    queue_battle_sprite();
}

/* link_tickAndCheckBothEntriesFed9_8130B30: r5 = the menu, r3 = the fade slot for the dialog;
 * r4 to r7 end as they were. */
Next link_tickAndCheckBothEntriesFed9_8130B30(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    link_frame_update(G(SubMenu, R5), R3);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── link_tickAndCheckEntryFedcRunScript68_8130BC8 ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
LinkSyncRecord *get_link_state_unk38(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
ModeCheckResult check_mode_or_link_state(void);
u32 run_chatbox_text_script(u32 script_idx);
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot);
void copy_bg_tile_block_11x3(void);
StepAnimResult queue_battle_sprite(void);

enum {
    PLAYER_COUNT = 2,
    TEXT_PARAM = 0x23,
    CHATBOX_READY_FLAG = 8,
    STEP_AFTER_MATCH = 4,
    LINK_MATCH_TEXT_SCRIPT_link_tickAndCheckEntryFedcRunScript68_8130BC8 = 0x68,
    MENU_FLAG_MATCH_SCRIPT_RUN = 0x20
};

/* Draw step shared by the paths that keep the chatbox on screen. */
static void chatbox_draw_frame(void) {
    copy_bg_tile_block_11x3();
    queue_battle_sprite();
}

/* Do both players' records carry the word and the mode id of our own link state? */
static bool link_pair_matches(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
    }
    return true;
}

/* One frame of the link chatbox: exchange our choice and, when both players' records match
 * and the picked one still holds the marker, run the dialog script. */
static void chatbox_update_frame(SubMenu *menu, u32 fade_slot) {
    menu->TextParam = TEXT_PARAM;

    if (chatbox_mask_eFlags(CHATBOX_READY_FLAG) != 0) {
        menu->ListRow = LINK_VALUE_FEDC;
    }
    menu->CursorBPrev = 0;

    LinkFrameResult frame = link_dispatch_mode_handler();
    if (frame.status == LINK_FRAME_FAILED) {
        show_dialog_state24(menu, frame.sound_param, fade_slot);
        chatbox_draw_frame();
        return;
    }
    if (frame.status == LINK_FRAME_WAITING) {
        return;
    }

    if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow;
    }
    if (frame.status & LINK_FRAME_SKIP_CHECK) {
        chatbox_draw_frame();
        return;
    }

    const LinkState *link = eLinkState_address();
    const LinkSyncRecord *records = scan_and_advance(get_link_state_unk38(), menu);
    if (records != NULL && link_pair_matches(records, link)) {
        /* The mode check says which of the two records to look at. */
        const LinkSyncRecord *picked = check_mode_or_link_state().is_set != 0 ? &records[1] : &records[0];
        if (picked->unk_0A == LINK_VALUE_FEDC) {
            menu->JumpOffset02 = STEP_AFTER_MATCH;
            run_chatbox_text_script(LINK_MATCH_TEXT_SCRIPT_link_tickAndCheckEntryFedcRunScript68_8130BC8);
            menu->MenuFlags |= MENU_FLAG_MATCH_SCRIPT_RUN;
        }
    }
    chatbox_draw_frame();
}

/* link_tickAndCheckEntryFedcRunScript68_8130BC8: r5 = the menu; r4 to r7 end as they were. */
Next link_tickAndCheckEntryFedcRunScript68_8130BC8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    chatbox_update_frame(G(SubMenu, R5), R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_syncStateTickMatchRecord_8130C98 ── */
void copy_bg_tile_block_11x3(void);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
Rec_write_sprite_fields_sub_81317F0_obj *write_sprite_fields_sub_81317F0(Rec_write_sprite_fields_sub_81317F0_dest *dest,
                                                                         Rec_write_sprite_fields_sub_81317F0_obj *obj);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
void receive_transfer_halfword(Rec_receive_transfer_halfword_packet *packet, SubMenu *state);
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot);
StepAnimResult queue_battle_sprite(void);

enum {
    TICK_MATCH_TEXT_PARAM = 0x21,
    TICK_RECORD_COUNT = 2, /* one record from each player */
    TICK_RECORD_VALUE_BASE = 0xFEDA,
    TRANSFER_STEP_BYTES = 2
};

/* True if both received records agree with our link state and current tick. */
static bool tick_records_match(const LinkSyncRecord *records, const LinkState *link, const SubMenu *menu) {
    for (u32 i = 0; i < TICK_RECORD_COUNT; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return false;
        }
        if (records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
        if (records[i].unk_0A != TICK_RECORD_VALUE_BASE + menu->ListTop) {
            return false;
        }
    }
    return true;
}

/* Redraw the tile block and queue the link sprite. */
static void redraw_and_finish(void) {
    copy_bg_tile_block_11x3();
    queue_battle_sprite();
}

/* Link sync step: wait for both sides' records of the current tick to match,
 * then advance the tick and collect the next halfword of the transfer. */
static void sync_state_tick_match_record(SubMenu *menu, u32 fade_slot) {
    menu->TextParam = TICK_MATCH_TEXT_PARAM;
    LinkFrameResult frame = link_dispatch_mode_handler();

    if (frame.status == LINK_FRAME_FAILED) {
        show_dialog_state24(menu, frame.sound_param, fade_slot);
        redraw_and_finish();
        return;
    }
    if (frame.status == LINK_FRAME_WAITING) {
        return;
    }

    /* Without a send, the original aims the next writes at the status word as an
     * address, which lies in BIOS ROM: they have no effect. */
    Rec_write_sprite_fields_sub_81317F0_dest ignored_dest = {0};
    Rec_write_sprite_fields_sub_81317F0_dest *dest = &ignored_dest;
    if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
        dest = (Rec_write_sprite_fields_sub_81317F0_dest *)copy_link_state_to_end();
    }

    if (frame.status & LINK_FRAME_SKIP_CHECK) {
        redraw_and_finish();
        return;
    }

    menu = (SubMenu *)write_sprite_fields_sub_81317F0(dest, (Rec_write_sprite_fields_sub_81317F0_obj *)menu);
    const LinkState *link = eLinkState_address();
    u32 counter = 0;
    LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);

    if (records != NULL && tick_records_match(records, link, menu)) {
        menu->TransferPosition += TRANSFER_STEP_BYTES;
        menu->ListTop++;
        receive_transfer_halfword((Rec_receive_transfer_halfword_packet *)records, menu);
    }
    redraw_and_finish();
}

/* link_syncStateTickMatchRecord_8130C98: r5 = the menu; r4 to r7 end as they were. */
Next link_syncStateTickMatchRecord_8130C98(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    sync_state_tick_match_record(G(SubMenu, R5), R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_stateTickWaitFadeThenMessage_8130D40 ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 screen_fade_active_flag(void);
void init_message_state(SubMenu *chatbox);
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot);
void copy_bg_tile_block_11x3(void);
StepAnimResult queue_battle_sprite(void);

enum {
    PLAYER_COUNT_link_stateTickWaitFadeThenMessage_8130D40 = 2,
    TEXT_PARAM_WAIT = 0x21,   /* TextParam sent while this tick waits */
    STEP_WAIT_MESSAGE = 0x18, /* menu step once the waiting message has started */
    LINK_ENTRY_TAG = 0xFEDB   /* tag both players' records carry */
};

/* Do both records carry the word and the mode id of our own link state, and the expected tag? */
static bool both_records_match(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < PLAYER_COUNT_link_stateTickWaitFadeThenMessage_8130D40; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return false;
        }
        if (records[i].LinkModeId != link->LinkModeId) {
            return false;
        }
        if (records[i].unk_0A != LINK_ENTRY_TAG) {
            return false;
        }
    }
    return true;
}

/* Once both players' records match and the screen fade check passes, start the waiting message. */
static void start_message_when_link_ready(SubMenu *menu) {
    const LinkState *link = eLinkState_address();
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);
    if (records == NULL) {
        return;
    }
    if (!both_records_match(records, link)) {
        return;
    }
    if (screen_fade_active_flag() == 1) {
        return;
    }
    init_message_state(menu);
    menu->JumpOffset02 = STEP_WAIT_MESSAGE;
}

/* Copy the menu's two values into the outgoing link record. */
static void send_menu_values(const SubMenu *menu) {
    LinkSyncRecord *outgoing = copy_link_state_to_end();
    outgoing->State = menu->CursorBPrev;
    outgoing->unk_0A = menu->ListRow;
}

/* Per-frame link state tick: run the link mode, then either show the failure dialog or
 * exchange records and wait for the other player; always redraw the block and the sprite.
 * fade_slot is handed on to the dialog's fade handling. */
static void link_stateTickWaitFadeThenMessage(SubMenu *menu, u32 fade_slot) {
    menu->TextParam = TEXT_PARAM_WAIT;

    LinkFrameResult frame = link_dispatch_mode_handler();

    if (frame.status == LINK_FRAME_FAILED) {
        show_dialog_state24(menu, frame.sound_param, fade_slot);
    } else if (frame.status != LINK_FRAME_WAITING) {
        if (!(frame.status & LINK_FRAME_SKIP_SEND)) {
            send_menu_values(menu);
        }
        if (!(frame.status & LINK_FRAME_SKIP_CHECK)) {
            start_message_when_link_ready(menu);
        }
    }

    copy_bg_tile_block_11x3();
    queue_battle_sprite();
}

Next link_stateTickWaitFadeThenMessage_8130D40(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    link_stateTickWaitFadeThenMessage(G(SubMenu, R5), R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_checkLinkPacketsStep_8130DD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r5, r7, r8, r10;
} call_link_dispatchModeHandler_803EAE4_result_sub_8130DD0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_8130DD0
call_link_dispatchModeHandler_803EAE4_sub_8130DD0(u32 r4, u32 r6, u32 r8) {
    R4 = r4;
    R6 = r6;
    R8 = r8;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_8130DD0){R0, R2, R5, R7, R8, R10};
}

LinkSyncRecord *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_8130DD0(void) {
    return (u32)(uintptr_t)copy_link_state_to_end();
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_8130DD0(void) {
    return read_jump_offset00().offset_byte;
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_8130DD0(void) {
    return eLinkState_address();
}

LinkSyncRecord *get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_8130DD0(void) {
    return (u32)(uintptr_t)get_link_state_unk38();
}

typedef struct {
    u32 r0, r2, r3, r6, r7;
} call_sub_81323B0_result_sub_8130DD0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_8130DD0 call_sub_81323B0_sub_8130DD0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_8130DD0){R0, R2, R3, R6, R7};
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7;
} call_e_compareLinkStates_result_sub_8130DD0;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_8130DD0 call_e_compareLinkStates_sub_8130DD0(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_8130DD0){R0, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r3, r5;
    bool c, v;
} call_SetScreenFade_result_sub_8130DD0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8130DD0 call_SetScreenFade_sub_8130DD0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8130DD0){R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battleObject_setFlag40AndDispatchUpdate has no typed C interface yet */
static inline void call_battleObject_setFlag40AndDispatchUpdate_sub_8130DD0(u32 r0, u32 r2, u32 r4, SubMenu *r5, u32 r6,
                                                                            u32 r7, u32 r8) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_setFlag40AndDispatchUpdate);
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_npc_eventShowDialogState24_result_sub_8130DD0;
/* register form: generated wrapper: npc_eventShowDialogState24 has no typed C interface yet */
static inline call_npc_eventShowDialogState24_result_sub_8130DD0 call_npc_eventShowDialogState24_sub_8130DD0(
    u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_eventShowDialogState24);
    return (call_npc_eventShowDialogState24_result_sub_8130DD0){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 run_chatbox_text_script(u32 script_idx);
/* generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 calls its typed function run_chatbox_text_script directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_8130DD0(u32 script_idx) {
    run_chatbox_text_script(script_idx);
}

/* register form: the handler dispatched by battleObject_setFlag40AndDispatchUpdate reads r3, which its wrapper does not set */
static void leave_match_bits_in_r3(u32 matchBits) {
    R3 = matchBits;
}

/* register form: the dispatched handler reads the C flag left by the last compare */
static void leave_compare_flags(u32 left, u32 right) {
    SET_FLAGS_CMP(left, right);
}

/* register form: the dispatched handler sees the N/Z flags of the update argument */
static void leave_update_arg_flags(u32 value) {
    SET_FLAGS_NZ(value);
}

static void update_link_handshake(u32 context, SubMenu *event, LinkState *linkState, u32 lastRecord, u32 updateArg) {
    ST8((u32)(uintptr_t)event + 0x10, 0x21);

    call_link_dispatchModeHandler_803EAE4_result_sub_8130DD0 mode =
        call_link_dispatchModeHandler_803EAE4_sub_8130DD0(context, (uintptr_t)linkState, updateArg);
    u32 status = mode.r0;
    u32 updateData = mode.r2;
    bool showError = status == 1;
    bool waiting = true;

    updateArg = mode.r8;

    if (status == 4) {
        leave_compare_flags(status, 4);
        leave_update_arg_flags(0);
        call_battleObject_setFlag40AndDispatchUpdate_sub_8130DD0(0, updateData, context, event, (uintptr_t)linkState,
                                                                 lastRecord, updateArg);
        call_npc_eventShowDialogState24_sub_8130DD0(context, event);
        return;
    }

    /* Operands of the last compare before the object update. */
    u32 compareLeft = status;
    u32 compareRight = 1;
    bool fadeStarted = false;

    if (!showError) {
        context = status;

        /* Publish the local handshake values when the link is ready. */
        if (!(status & 0x10)) {
            u32 outgoing = call_camera_copyLinkStateToEnd_sub_8130DD0();
            ST16(outgoing + 8, LD16((u32)(uintptr_t)event + 0x26));
            ST16(outgoing + 0xA, LD16((u32)(uintptr_t)event + 0x2A));
        }

        if (status & 8) {
            u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_8130DD0();
            compareLeft = jumpOffset;
            compareRight = 0;
            showError = jumpOffset == 0;
        } else {
            linkState = call_link_getELinkStateAddress_803E8F8_sub_8130DD0();
            call_sub_81323B0_result_sub_8130DD0 received =
                call_sub_81323B0_sub_8130DD0(call_get_eLinkStateUnk38_sub_8130DD0(), (u32)(uintptr_t)event);
            u32 records = received.r0;
            context = records;
            updateData = received.r2;
            compareLeft = records;
            compareRight = 0xFFFFFFFFu;

            if (records != 0xFFFFFFFFu) {
                lastRecord = records + 0x10;
                bool matched = true;
                u32 matchBits = 8; /* halved after each passed check */

                /* Both players must match the session and send the ready code. */
                for (u32 record = records; (s32)record <= (s32)lastRecord; record += 0x10) {
                    updateData = linkState->Unk_1c;
                    compareLeft = LD32(record + 4);
                    compareRight = updateData;
                    if (compareLeft != compareRight) {
                        matched = false;
                        break;
                    }
                    matchBits >>= 1;

                    updateData = linkState->LinkModeId;
                    compareLeft = LD16(record + 2);
                    compareRight = updateData;
                    if (compareLeft != compareRight) {
                        matched = false;
                        break;
                    }

                    updateData = 0xFEDB;
                    compareLeft = LD16(record + 0xA);
                    compareRight = updateData;
                    if (compareLeft != compareRight) {
                        matched = false;
                        showError = true;
                        break;
                    }
                    matchBits >>= 1;

                    compareLeft = record + 0x10;
                    compareRight = lastRecord;
                }

                if (!matched) {
                    leave_match_bits_in_r3(matchBits);
                }

                if (matched) {
                    s32 comparison = call_e_compareLinkStates_sub_8130DD0(records).r0;
                    waiting = false;

                    if (comparison <= 2) {
                        /* Advance the handshake and start the screen fade. */
                        ST8((u32)(uintptr_t)event + 2, 0x28);
                        ST8((u32)(uintptr_t)event + 3, 0);
                        ST8((u32)(uintptr_t)event + 0xC, 0);
                        ST16((u32)(uintptr_t)event + 0x2A, 0xFED9);
                        ST16((u32)(uintptr_t)event + 0x26, 0);
                        leave_compare_flags(comparison, 2);
                        updateData = call_SetScreenFade_sub_8130DD0(0xC, 0x10).r2;
                        fadeStarted = true; /* keeps the fade's C and V */
                    } else {
                        compareLeft = comparison;
                        compareRight = 4;

                        if (comparison == 4) {
                            /* Return to the previous link state. */
                            ST8((u32)(uintptr_t)event + 1, 0x18);
                            ST8((u32)(uintptr_t)event + 2, 0);
                            ST8((u32)(uintptr_t)event + 3, 0);
                            ST8((u32)(uintptr_t)event + 0x1B, 0);
                            ST16((u32)(uintptr_t)event + 0x2A, LD16((u32)(uintptr_t)event + 0x32));
                        }
                    }
                }
            }
        }
    }

    if (!fadeStarted) {
        leave_compare_flags(compareLeft, compareRight);
    }
    leave_update_arg_flags(waiting);
    call_battleObject_setFlag40AndDispatchUpdate_sub_8130DD0(waiting, updateData, context, event, (uintptr_t)linkState,
                                                             lastRecord, updateArg);

    if (showError) {
        ST8((u32)(uintptr_t)event + 2, 0x30);
        ST8((u32)(uintptr_t)event + 0x1F, 0x18);
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_8130DD0(0x41);
        ST16((u32)(uintptr_t)event + 0x28, 0xF0);
    }
}

Next battle_checkLinkPacketsStep_8130DD0(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_handshake(R4, G(SubMenu, R5), G(LinkState, R6), R7, R8);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_noop_8130ED4 ── */
/* battle_noop_8130ED4: a bare return. The original pushes LR and pops it straight
 * into PC, so the function does nothing but return to its caller. */
static void return_to_caller_unchanged(void) {
    /* Nothing to do: the saved LR is returned to unchanged. */
}

/* battle_noop_8130ED4 has no arguments and no results. */
Next battle_noop_8130ED4(void) {
    return_to_caller_unchanged();
    RETURN_TO_CALLER();
}

/* ── battle_noop_8130ED8 ── */
/* Empty stub in the original game: returns immediately with no effect. */
static void sub_8130ED8_stub(void) {
}

/* battle_noop_8130ED8() */
Next battle_noop_8130ED8(void) {
    sub_8130ED8_stub();
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSubStateTick_8130EDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battleObject_setFlag40AndDispatchUpdate_result;
/* register form: generated wrapper: battleObject_setFlag40AndDispatchUpdate has no typed C interface yet */
static inline call_battleObject_setFlag40AndDispatchUpdate_result call_battleObject_setFlag40AndDispatchUpdate(
    u32 r0, u32 r2, u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r8) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_setFlag40AndDispatchUpdate);
    return (call_battleObject_setFlag40AndDispatchUpdate_result){R0,
                                                                 R1,
                                                                 R2,
                                                                 R3,
                                                                 R4,
                                                                 R5,
                                                                 R6,
                                                                 R7,
                                                                 R8,
                                                                 R9,
                                                                 R10,
                                                                 R11,
                                                                 R12,
                                                                 ZERO_FLAG(),
                                                                 NEGATIVE_FLAG(),
                                                                 CARRY_FLAG(),
                                                                 OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_e_copyBgTileBlock11x3_result_battleObject_dispatchSubStateTick_8130EDC;
/* register form: generated wrapper: e_copyBgTileBlock11x3 has no typed C interface yet */
static inline call_e_copyBgTileBlock11x3_result_battleObject_dispatchSubStateTick_8130EDC
call_e_copyBgTileBlock11x3_battleObject_dispatchSubStateTick_8130EDC(void) {
    GUEST_CALL(e_copyBgTileBlock11x3);
    return (call_e_copyBgTileBlock11x3_result_battleObject_dispatchSubStateTick_8130EDC){R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_sub_8131458_result_battleObject_dispatchSubStateTick_8130EDC;
/* register form: generated wrapper: link_stepAnimAndQueueOam_8131458 has no typed C interface yet */
static inline call_sub_8131458_result_battleObject_dispatchSubStateTick_8130EDC
call_sub_8131458_battleObject_dispatchSubStateTick_8130EDC(void) {
    GUEST_CALL(link_stepAnimAndQueueOam_8131458);
    return (call_sub_8131458_result_battleObject_dispatchSubStateTick_8130EDC){
        R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Calls a sub-state handler through its code address. The handler reads its
 * state index from r1 and its battle object from r5.
 * register form: the handler is reached through a code address, so r1 and r5
 * must be set by hand before the call. */
static u32 run_substate_handler(u32 handler, u32 state, u32 object) {
    R1 = state;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Runs the battle object's current sub-state handler, then, if the object's
 * flag byte (+0x16) is set, either finishes via the dispatch-update path
 * (bit 3 of +0x1B) or runs the BG tile copy and the follow-up routine.
 * Returns the value the original leaves in r0.
 * Assumes the sub-state handler preserves r2, r4, r6, r7 and r8 and the
 * object pointer in r5, as the original's code after the call relies on. */
static u32 battleObject_dispatchSubStateTick(SubMenu *object, u32 r2, u32 r4, u32 r6, u32 r7, u32 r8) {
    u32 state = object->SubStateOffset;
    u32 handler = off_8130F0C[state / sizeof(*off_8130F0C)];

    run_substate_handler(handler, state, (u32)(uintptr_t)object);

    if (object->Unk_16 == 0) {
        return 0;
    }

    if (object->MenuFlags & 0x8) {
        return call_battleObject_setFlag40AndDispatchUpdate(0, r2, r4, object, r6, r7, r8).r0;
    }

    call_e_copyBgTileBlock11x3_battleObject_dispatchSubStateTick_8130EDC();
    return call_sub_8131458_battleObject_dispatchSubStateTick_8130EDC().r0;
}

/* battleObject_dispatchSubStateTick_8130EDC: r5 = battle object -> r0 */
Next battleObject_dispatchSubStateTick_8130EDC(void) {
    R0 = battleObject_dispatchSubStateTick(G(SubMenu, R5), R2, R4, R6, R7, R8);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_stopOrFadeScene ── */
Rec_eStruct200BC30 *eStruct200BC30_address(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
u32 chatbox_mask_eFlags(u32 flag_mask);
JumpOffsetResult read_jump_offset00(void);
u8 rfu_should_restart_wireless_link(void);
void clear_eStruct200BC30(void);
void eStruct200BC30_store_jump_offset00(u8 offset);
u32 set_struct_byte_01(u8 value);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    LINK_MODE_STOP = 2,               /* link mode: the wireless adapter has to be stopped */
    SCENE_FLAG_SKIP_CHATBOX_WAIT = 2, /* scene option bit */
    CHATBOX_FLAG_HOLDS_SCENE = 0x80,  /* chatbox flag: the scene exit has to wait */
    CHATBOX_FLAG_SCENE_MAY_EXIT = 8,  /* chatbox flag: the wait is over */
    SCENE_STATE_FADE_OUT = 8,
    SCENE_STATE_STOP_LINK = 0xC,
    SCENE_EXIT_FADE_TYPE = 0xC,
    SCENE_EXIT_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_rfu_stopOrFadeScene = 0
};

/* return address (Thumb) of the wait for the stop request, which the wait hands back */
#define STOP_WAIT_RETURN_ADDRESS 0x08130F35u
/* a value whose sign bit gives a set N flag */
#define NEGATIVE_NZ_VALUE 0x80000000u

/* layout of the link work record as this function uses it */
typedef struct {
    u8 pad_00[0x0E];
    u8 LinkMode;
} LinkSceneWork;

typedef struct {
    /* what the exit hands back, in the layout of a fade result: request status, chatbox flag
     * state or fade result first, then the wait's return address, scene option bits or fade
     * step, then the fade parameters address and the fade slot offset */
    ScreenFadeResult handedBack;
    u32 nzValue; /* value whose N/Z flags the function ends with */
    bool carry;
    bool overflow;
} StopOrFadeResult;

/* A value that produces the given N and Z flags. */
static u32 nz_value_rfu_stopOrFadeScene(bool n, bool z) {
    if (z) {
        return 0;
    }
    return n ? NEGATIVE_NZ_VALUE : 1;
}

/* Either put the wireless adapter into stop mode, or (once the chatbox allows it)
 * reset the link scene's work data and fade the screen out. */
static StopOrFadeResult stop_or_fade_scene(SubMenu *scene, const LinkSceneWork *link, u32 stopModeArg0,
                                           u32 stopModeArg1, u32 fadeParams, u32 fadeSlotOffset, bool negative,
                                           bool zero, bool carry, bool overflow) {
    StopOrFadeResult result;
    u32 linkMode = link->LinkMode;

    if (linkMode == LINK_MODE_STOP) {
        scene->SubStateOffset = SCENE_STATE_STOP_LINK;
        request_stop_mode(stopModeArg0, stopModeArg1);
        RfuWaitResult wait = rfu_wait_req_complete(STOP_WAIT_RETURN_ADDRESS);
        result.handedBack = (ScreenFadeResult){wait.status, wait.return_addr, fadeParams, fadeSlotOffset};
        result.nzValue = nz_value_rfu_stopOrFadeScene(negative, zero);
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    u32 sceneFlags = scene->MenuFlags;
    if (!(sceneFlags & SCENE_FLAG_SKIP_CHATBOX_WAIT)) {
        if (chatbox_mask_eFlags(CHATBOX_FLAG_HOLDS_SCENE) != 0) {
            u32 mayExit = chatbox_mask_eFlags(CHATBOX_FLAG_SCENE_MAY_EXIT);
            if (mayExit == 0) {
                /* carry and overflow are still those of the link mode compare */
                result.handedBack = (ScreenFadeResult){mayExit, sceneFlags, fadeParams, fadeSlotOffset};
                result.nzValue = mayExit;
                result.carry = linkMode >= LINK_MODE_STOP;
                result.overflow = false;
                return result;
            }
        }
    }

    /* clear the work record, keeping the jump offset and recording whether to restart the link */
    u32 jumpOffset = read_jump_offset00().offset_byte;
    u8 restartLink = rfu_should_restart_wireless_link();
    clear_eStruct200BC30();
    eStruct200BC30_store_jump_offset00(jumpOffset);
    set_struct_byte_01(restartLink);

    scene->SubStateOffset = SCENE_STATE_FADE_OUT;
    ScreenFadeResult fade =
        set_screen_fade(SCENE_EXIT_FADE_TYPE, SCENE_EXIT_FADE_STEP, FIRST_FADE_SLOT_OFFSET_rfu_stopOrFadeScene);
    u32 difference = fade.cmpLhs - fade.cmpRhs;
    result.handedBack = fade;
    result.nzValue = difference;
    result.carry = fade.cmpLhs >= fade.cmpRhs;
    result.overflow = (((fade.cmpLhs ^ fade.cmpRhs) & (fade.cmpLhs ^ difference)) >> 31) != 0;
    return result;
}

/* rfu_stopOrFadeScene(r5 = scene work) -> r0, r1, r2, r3, nz, c, v */
Next rfu_stopOrFadeScene(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, saved_r9 = R9, saved_r11 = R11;
    StopOrFadeResult result = stop_or_fade_scene(G(SubMenu, R5), G(LinkSceneWork, eStruct200BC30_address()), R9, R11,
                                                 R2, R3, NEGATIVE_FLAG(), ZERO_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R0 = result.handedBack.fade_index, R1 = result.handedBack.timer, R2 = result.handedBack.fade_params,
    R3 = result.handedBack.slot_offset;
    SET_FLAGS_NZ(result.nzValue);
    cpu.c = result.carry, cpu.v = result.overflow;
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── battle_initScenarioScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_initScenarioScene(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_battle_initScenarioScene(void) {
    return read_jump_offset00().offset_byte;
}

void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
u32 hide_chatbox_visible(void);

void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state, u32 *out_zero,
                                   u32 *out_variant_byte);
/* generated wrapper: battle_initScene_8129248 calls its typed function init_battle_scene_sub_8129248 directly (C values, no guest registers) */
static inline u32 call_battle_initScene_8129248(u32 state) {
    u32 zero;
    u32 variant_byte;
    init_battle_scene_sub_8129248(G(Rec_init_battle_scene_sub_8129248_state_r5, state), &zero, &variant_byte);
    return state;
}

u32 load_entity_jump_offset00_gfx(SubMenu *entity);

SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
/* generated wrapper: sub_8132614 calls its typed function update_menu_sub_state directly (C values, no guest registers) */
static inline u32 call_sub_8132614(u32 r5) {
    SubStateResult result = update_menu_sub_state(r5, G(BattleObject, r5));
    return (u32)(uintptr_t)result.objectAddr;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initScenarioScene(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 screens3_load_background_tiles(void);
/* generated wrapper: screens3_loadBackgroundTiles calls its typed function screens3_load_background_tiles directly (C values, no guest registers) */
static inline void call_screens3_loadBackgroundTiles(void) {
    screens3_load_background_tiles();
}

EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function walk_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_initScenarioScene(u32 record) {
    walk_emotion_records(G(EmotionRecord, record), 0, 0);
}

enum {
    SCENE_START_JUMP_OFFSET = 0x20, /* initial value of the scene's third jump offset */
    SCENE_BUFFER_BYTES = 0x10       /* size of the scene buffer at unk_20251A0 */
};

/* battle_initScenarioScene (0x08130F78): set up the battle scenario scene.
 * Does nothing while the screen fade flag reads 1. Otherwise it stops the RFU
 * link mode if one is active, rebuilds the scene objects, clears the scene
 * buffer at unk_20251A0 and spawns the scenario's E-structs. */
static void init_scenario_scene(SubMenu *scene, u32 stop_mode_arg_a, u32 stop_mode_arg_b, u32 return_addr) {
    if (call_IsScreenFadeActive_battle_initScenarioScene()) {
        return;
    }

    /* If a link is running, stop it and wait for the request to finish. */
    if (call_eStruct200BC30_getJumpOffset00_battle_initScenarioScene() != 0) {
        request_stop_mode(stop_mode_arg_a, stop_mode_arg_b);
        rfu_wait_req_complete(return_addr);
    }

    /* Build the scene objects. */
    hide_chatbox_visible();
    call_battle_initScene_8129248((uintptr_t)scene);
    load_entity_jump_offset00_gfx(scene);
    call_sub_8132614((uintptr_t)scene);

    scene->JumpOffset03 = SCENE_START_JUMP_OFFSET;
    scene->NextIndex = 0;

    /* Clear the scene buffer, load the background tiles and spawn the
     * scenario's E-structs from the table at byte_8129150. */
    call_ZeroFillByWord_battle_initScenarioScene(A_unk_20251A0, SCENE_BUFFER_BYTES);
    call_screens3_loadBackgroundTiles();
    call_battle_spawnEStructRecordsFromTable_80465A0_battle_initScenarioScene(A_byte_8129150);
}

/* Thin adapter: arguments come from the registers, results and flags are
 * left by the callees. */
Next battle_initScenarioScene(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7,
        kept_r11 = R11; /* the typed functions called below use them for their guest calls */
    init_scenario_scene(G(SubMenu, R5), R9, R11, LR);
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_noop_8130FC4 ── */
/* Empty hook: does nothing and returns to the caller. */
static void sub_8130FC4_noop(void) {
}

/* battleObject_noop_8130FC4() */
Next battleObject_noop_8130FC4(void) {
    sub_8130FC4_noop();
    RETURN_TO_CALLER();
}

/* ── e_checkLinkMatchAndStartCutscene ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 screen_fade_active_flag(void);
void init_cutscene_scene(SubMenu *scene, u32 script_context);

enum {
    LINKED_PLAYER_COUNT = 2,
    CUTSCENE_TEXT_PARAM = 0x21,
    MENU_FLAG_CLEARED_ON_CHECK = 0x08,
    MENU_FLAG_ADVANCE = 0x20,
    FRAME_STATUS_HOLD = 1,         /* link frame status: do nothing this frame */
    FRAME_STATUS_MATCHED = 4,      /* link frame status: no record check needed */
    PARTNER_RECORD_VALUE = 0xFED9, /* what both players' records must carry */
    STEP_AFTER_CUTSCENE_INIT = 4
};

/* Do both players' records carry our link state's word and mode id, and the expected value? */
static bool both_link_records_match(const LinkSyncRecord *records, const LinkState *link) {
    for (u32 i = 0; i < LINKED_PLAYER_COUNT; i++) {
        if (records[i].unk_04 != link->Unk_1c || records[i].LinkModeId != link->LinkModeId ||
            records[i].unk_0A != PARTNER_RECORD_VALUE) {
            return false;
        }
    }
    return true;
}

/* Send our choice and wait for both players' records to match; once no screen fade is running,
 * set up the cutscene scene and advance the menu. */
static void check_link_match_and_start_cutscene(u32 script_context, SubMenu *menu) {
    menu->MenuFlags &= ~MENU_FLAG_CLEARED_ON_CHECK;
    menu->TextParam = CUTSCENE_TEXT_PARAM;

    u32 status = link_dispatch_mode_handler().status;
    if (status == FRAME_STATUS_HOLD) {
        return;
    }

    if (status != FRAME_STATUS_MATCHED) {
        if (!(status & LINK_FRAME_SKIP_SEND)) {
            LinkSyncRecord *outgoing = copy_link_state_to_end();
            outgoing->State = menu->CursorBPrev;
            outgoing->unk_0A = menu->ListRow;
        }
        if (status & LINK_FRAME_SKIP_CHECK) {
            return;
        }

        const LinkState *link = eLinkState_address();
        u32 counter_looked_up = 0;
        const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter_looked_up);
        if (records == NULL) {
            return;
        }
        /* from here on the cutscene setup is given the records' address */
        script_context = (uintptr_t)records;
        if (!both_link_records_match(records, link)) {
            return;
        }
    }

    if (screen_fade_active_flag() == 1) {
        return;
    }

    init_cutscene_scene(menu, script_context);
    menu->MenuFlags = 0;
    menu->JumpOffset02 = STEP_AFTER_CUTSCENE_INIT;
    menu->PetSlot = 0;
    menu->ListRow = LINK_VALUE_FEDC;
    menu->MenuFlags |= MENU_FLAG_ADVANCE;
}

Next e_checkLinkMatchAndStartCutscene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    check_link_match_and_start_cutscene(R4, G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── camera_checkLinkEndSync ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
bool link_peer_types_match(SubMenu *menu);
void copy_bg_tile_block_11x3(void);
StepAnimResult queue_battle_sprite(void);

enum {
    PARTNER_RECORD_SENT = 0x10, /* bits of the link's status */
    PARTNER_NOTHING_RECEIVED = 8,
    PARTNER_STEP_LINK_LOST = 0x34,
    PARTNER_STEP_FOUND = 0x24
};

/* One frame of waiting until the other player has chosen a fitting connection type. */
static void wait_for_fitting_partner(SubMenu *menu) {
    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_FRAME_FAILED) {
        menu->JumpOffset01 = PARTNER_STEP_LINK_LOST;
        menu->JumpOffset02 = 0;
        menu->JumpOffset03 = 0;
    } else if (status != LINK_FRAME_WAITING) {
        if (!(status & PARTNER_RECORD_SENT)) {
            LinkSyncRecord *record = copy_link_state_to_end();
            menu->Unk_0a = menu->ListRow;
            record->State = menu->CursorBPrev;
        }
        if (!(status & PARTNER_NOTHING_RECEIVED) && link_peer_types_match(menu)) {
            menu->JumpOffset02 = PARTNER_STEP_FOUND;
            menu->SubStateOffset = 0;
            menu->JumpOffset03 = 0;
        }
    }

    copy_bg_tile_block_11x3();
    queue_battle_sprite();
}

/* camera_checkLinkEndSync(r5 = menu) */
Next camera_checkLinkEndSync(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    wait_for_fitting_partner(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_tickModeResultAndDelay_8131150 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r4;
    Rec_update_link_event_object_obj *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_link_dispatchModeHandler_803EAE4_result_sub_8131150;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_8131150
call_link_dispatchModeHandler_803EAE4_sub_8131150(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_8131150){
        R0, R2, R3, R4, G(Rec_update_link_event_object_obj, R5), R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2;
    Rec_update_link_event_object_obj *r5;
} call_chatbox_8040818_result_sub_8131150;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_8131150 call_chatbox_8040818_sub_8131150(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_8131150){R2, G(Rec_update_link_event_object_obj, R5)};
}

typedef struct {
    u32 r2, r3, r4;
    Rec_update_link_event_object_obj *r5;
    u32 r6, r7;
} call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_8131150;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_8131150
call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_8131150(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_8131150){
        R2, R3, R4, G(Rec_update_link_event_object_obj, R5), R6, R7};
}

typedef struct {
    u32 r2, r3, r4;
    Rec_update_link_event_object_obj *r5;
    u32 r6, r7;
} call_npc_eventShowDialogState24_result_sub_8131150;
/* register form: generated wrapper: npc_eventShowDialogState24 has no typed C interface yet */
static inline call_npc_eventShowDialogState24_result_sub_8131150 call_npc_eventShowDialogState24_sub_8131150(
    u32 r4, Rec_update_link_event_object_obj *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_eventShowDialogState24);
    return (call_npc_eventShowDialogState24_result_sub_8131150){R2, R3, R4, G(Rec_update_link_event_object_obj, R5),
                                                                R6, R7};
}

/* register form: generated wrapper: battleObject_setFlag40AndDispatchUpdate has no typed C interface yet */
static inline void call_battleObject_setFlag40AndDispatchUpdate_sub_8131150(u32 r0, u32 r2, u32 r4,
                                                                            Rec_update_link_event_object_obj *r5,
                                                                            u32 r6, u32 r7, u32 r8) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_setFlag40AndDispatchUpdate);
}

void copy_bg_tile_block_11x3(void);
/* generated wrapper: e_copyBgTileBlock11x3 calls its typed function copy_bg_tile_block_11x3 directly (C values, no guest registers) */
static inline void call_e_copyBgTileBlock11x3_sub_8131150(void) {
    copy_bg_tile_block_11x3();
}

StepAnimResult queue_battle_sprite(void);
/* generated wrapper: link_stepAnimAndQueueOam_8131458 calls its typed function queue_battle_sprite directly (C values, no guest registers) */
static inline void call_sub_8131458_sub_8131150(void) {
    queue_battle_sprite();
}

#define OBJ_STATE_BG_SCREEN 4 /* state that redraws a BG tile block instead of updating the object */

/* Results of the link mode handler */
#define LINK_RESULT_IDLE   1
#define LINK_RESULT_DIALOG 4
#define LINK_RESULT_WAIT   8 /* bit flag */

#define LINK_DIALOG_SCRIPT 0x68

/* Handle the link result, count down to the next state, then update the object
 * (or redraw the BG block in state 4). R0, R1 and the flags are left by the last callee. */
static void update_link_event_object(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_8131150 link =
        call_link_dispatchModeHandler_803EAE4_sub_8131150(r3, r4, r6, r8, r9, r11, r12);

    /* register values the callees leave behind, which later callees take as arguments */
    u32 linkResult = link.r0;
    u32 reg2 = link.r2;
    u32 reg4 = link.r4;
    Rec_update_link_event_object_obj *obj = link.r5;
    u32 reg6 = link.r6;
    u32 reg7 = link.r7;

    if (linkResult == LINK_RESULT_DIALOG) {
        call_npc_eventShowDialogState24_result_sub_8131150 dialog =
            call_npc_eventShowDialogState24_sub_8131150(reg4, obj);
        reg2 = dialog.r2;
        reg4 = dialog.r4;
        obj = dialog.r5;
        reg6 = dialog.r6;
        reg7 = dialog.r7;
    } else if (linkResult != LINK_RESULT_IDLE) {
        reg4 = linkResult;
        if (!(linkResult & LINK_RESULT_WAIT)) {
            u32 timer = obj->unk_28;
            if (timer != 0) {
                obj->unk_28 = timer - 1;
            } else {
                u32 nextState = obj->unk_1F;
                obj->unk_02 = nextState;
                if (nextState == OBJ_STATE_BG_SCREEN) {
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_8131150 script =
                        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_8131150(LINK_DIALOG_SCRIPT, reg4,
                                                                                         (u32)(uintptr_t)obj);
                    reg2 = script.r2;
                    reg4 = script.r4;
                    obj = script.r5;
                    reg6 = script.r6;
                    reg7 = script.r7;
                } else {
                    /* r2 is preserved by this call, so reg2 stays as it is */
                    call_chatbox_8040818_result_sub_8131150 chatbox = call_chatbox_8040818_sub_8131150();
                    obj = chatbox.r5;
                }
            }
        }
    }

    if (obj->unk_1F != OBJ_STATE_BG_SCREEN) {
        call_battleObject_setFlag40AndDispatchUpdate_sub_8131150(1, reg2, reg4, obj, reg6, reg7, link.r8);
    } else {
        call_e_copyBgTileBlock11x3_sub_8131150();
        call_sub_8131458_sub_8131150();
    }
}

/* link_tickModeResultAndDelay_8131150(r3, r4, r6, r8, r9, r11, r12); r4-r7 are preserved */
Next link_tickModeResultAndDelay_8131150(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    update_link_event_object(R3, R4, R6, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── dead_81311C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkSyncRecord *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline LinkSyncRecord *call_camera_copyLinkStateToEnd_dead_81311C8(void) {
    return copy_link_state_to_end();
}

enum {
    CAMERA_LINK_SETUP_STATE = 0x1C,   /* state byte written to the object */
    CAMERA_LINK_RESET_MARKER = 0xFEDB /* written to both the object and the link-state block */
};

/* Sets up the camera link state for the object: writes its setup state, then
 * clears one halfword and stores the reset marker in another, both in the
 * object and in the record to send. */
static void reset_camera_link_state(Rec_reset_camera_link_state_obj *obj) {
    obj->unk_02 = CAMERA_LINK_SETUP_STATE;

    LinkSyncRecord *outgoing = call_camera_copyLinkStateToEnd_dead_81311C8();
    obj->unk_26 = 0;
    outgoing->State = 0;
    obj->unk_2A = CAMERA_LINK_RESET_MARKER;
    outgoing->unk_0A = CAMERA_LINK_RESET_MARKER;
}

/* dead_81311C8(r5 = object pointer) -> no results */
Next dead_81311C8(void) {
    reset_camera_link_state(G(Rec_reset_camera_link_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── t3_setStateAndFadeScreen ── */
void t3_remap_ids_via_lookup_table(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    NEXT_SUBMENU_STATE = 0x14,      /* submenu state entered while the screen fades */
    LIST_ROW_START_MARKER = 0xFEDB, /* value the list row is preset to on this state change */
    STATE_CHANGE_FADE = 0x0C,       /* fade id of the transition */
    STATE_CHANGE_FADE_TIMER = 0x10  /* timer parameter of that fade */
};

/* Switch the submenu to its next state, preset its cursor and list fields, remap the
 * ID array through the lookup table, then start the screen fade. */
void set_state_and_fade_screen(SubMenu *state) {
    state->JumpOffset02 = NEXT_SUBMENU_STATE;
    state->CursorBPrev = 0;
    state->ListRow = LIST_ROW_START_MARKER;
    t3_remap_ids_via_lookup_table();
    /* the zero arguments are pass-through values that nothing here reads back */
    set_screen_fade(STATE_CHANGE_FADE, STATE_CHANGE_FADE_TIMER, 0);
}

/* t3_setStateAndFadeScreen(r5 = state base) -> - */
Next t3_setStateAndFadeScreen(void) {
    set_state_and_fade_screen(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_threeChoiceMenuUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *unk_2037780_address(void);
/* generated wrapper: unk2037780_getAddress_81312EC calls its typed function unk_2037780_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_sub_81312EC(void) {
    return unk_2037780_address();
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_threeChoiceMenuUpdate(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 run_chatbox_text_script(u32 script_idx);

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60(void) {
    return check_mode_or_link_state().is_set;
}

CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);

void load_cutscene_text_glyphs(void);
/* generated wrapper: init_loadCutsceneTextGlyphs calls its typed function load_cutscene_text_glyphs directly (C values, no guest registers) */
static inline void call_init_loadCutsceneTextGlyphs(void) {
    load_cutscene_text_glyphs();
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_chatbox_threeChoiceMenuUpdate(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_chatbox_threeChoiceMenuUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* chatbox_threeChoiceMenuUpdate (0x08131210): per-frame update of the three-choice
 * menu in the chat box. The adapter puts the caller's saved values back after the
 * call, because the callees can leave them changed. */

#define CHOICE_STATE_OPEN      4      /* waiting for the player to pick */
#define CHOICE_STATE_DONE      8      /* confirmed or cancelled */
#define CHOICE_ENTRY_LIMIT     0x8003 /* entries with a larger value in this halfword are skipped */
#define CHOICE_COUNT           3      /* number of options in the menu */
#define CHOICE_CURSOR_OPTIONS  1      /* cursor movement options for this menu */
#define CHATBOX_EVENT_BOX_DONE 8      /* chat box event flag awaited before the script runs */
#define CHAT_FLAG_SCRIPT       0x20   /* chat box flag: a script is pending */
#define CHAT_FLAG_CLOSING      0x02   /* chat box flag: menu has finished */
#define SCRIPT_CONFIRM         0x69   /* script run when A confirms */
#define SFX_MENU_OPEN          0x81
#define SFX_MENU_CLOSE         0x83

/* Script id for a choice index, from the table at A_dword_81312D4. */
static u32 choice_script(u32 choice) {
    return dword_81312D4[choice];
}

void chatbox_threeChoiceMenuUpdate_impl(Rec_step_link_match_states *entryBase,
                                        Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox *chatbox, u32 unused) {
    Rec_unk_2037780 *choice = call_sub_81312EC(); /* choice menu state, holds the selected index */

    if (chatbox->unk_1B & CHAT_FLAG_SCRIPT) {
        /* A script is pending: wait for the box, then clear the flag and run
         * the script for the current choice. */
        if (call_chatbox_mask_eFlags2009F38_chatbox_threeChoiceMenuUpdate(CHATBOX_EVENT_BOX_DONE)) {
            return;
        }
        chatbox->unk_1B &= ~CHAT_FLAG_SCRIPT;
        run_chatbox_text_script(choice_script(choice->unk_0C));
        return;
    }

    /* The second entry is used when the link mode/state check is set. */
    Rec_step_link_match_states *entry = entryBase;
    if (call_sub_803DD60() != 0) {
        entry = &entryBase[1];
    }
    if (entry->unk_0A > CHOICE_ENTRY_LIMIT) {
        return;
    }

    u32 state = chatbox->unk_26;
    u32 scriptContext = (uintptr_t)entryBase;
    u32 soundParam = CHOICE_ENTRY_LIMIT;

    if (state != CHOICE_STATE_OPEN) {
        /* Not choosing yet: up/down moves the highlight. */
        u32 cursor = choice->unk_0C;
        CursorMove moved =
            move_cursor_up_down(eToolkit.JoypadPtr->LowSensitivityHeld, CHOICE_COUNT, CHOICE_CURSOR_OPTIONS, cursor);

        if (cursor != moved.index) {
            /* Selection changed: store it, run its script, refresh the glyphs. */
            choice->unk_0C = moved.index;
            run_chatbox_text_script(choice_script(moved.index));
            call_init_loadCutsceneTextGlyphs();
            return;
        }
        /* Selection unchanged: fall through to the buttons. */
        soundParam = moved.wrap_or_sound;
        scriptContext = cursor;
    }

    /* Buttons: B cancels, A confirms. */
    if (call_IsButtonPressed_chatbox_threeChoiceMenuUpdate(JOYPAD_B) == 0) {
        chatbox->unk_1B |= CHAT_FLAG_CLOSING;
        state = CHOICE_STATE_DONE;
    } else {
        if (call_IsButtonPressed_chatbox_threeChoiceMenuUpdate(JOYPAD_A)) {
            return;
        }
        /* A pressed: run the confirmation script. */
        run_chatbox_text_script(SCRIPT_CONFIRM);
        if (chatbox->unk_11 == 0) {
            state = CHOICE_STATE_OPEN;
        } else {
            chatbox->unk_1B |= CHAT_FLAG_CLOSING;
            state = CHOICE_STATE_DONE;
        }
    }

    chatbox->unk_26 = state;
    /* Open sound when the menu is still open, close sound when it has finished.
     * The script runner returns no value, so the second sound argument is the one
     * held before any confirmation script. */
    call_PlaySoundEffect_chatbox_threeChoiceMenuUpdate(state == CHOICE_STATE_OPEN ? SFX_MENU_OPEN : SFX_MENU_CLOSE,
                                                       soundParam);
}

Next chatbox_threeChoiceMenuUpdate(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    chatbox_threeChoiceMenuUpdate_impl(G(Rec_step_link_match_states, savedR4),
                                       G(Rec_chatbox_threeChoiceMenuUpdate_impl_chatbox, savedR5), savedR6);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── unk2037780_getByteCWithBit15_81312D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *unk_2037780_address(void);
/* generated wrapper: unk2037780_getAddress_81312EC calls its typed function unk_2037780_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_sub_81312EC_sub_81312D8(void) {
    return unk_2037780_address();
}

enum {
    LIST_ROW_FLAG = 0x80 << 8 /* bit 15, set on the value the caller stores as a list row */
};

/* unk2037780_getByteCWithBit15_81312D8: returns the byte at offset 0xC of the unk_2037780 record,
 * with bit 15 set. */
u32 flagged_field_from_result(void) {
    Rec_unk_2037780 *record = call_sub_81312EC_sub_81312D8();
    u32 row = record->unk_0C;
    return row | LIST_ROW_FLAG;
}

/* unk2037780_getByteCWithBit15_81312D8(lr) -> r0 */
Next unk2037780_getByteCWithBit15_81312D8(void) {
    R0 = flagged_field_from_result();
    RETURN_TO_CALLER();
}

/* ── unk2037780_getAddress_81312EC ── */
/* unk2037780_getAddress_81312EC: returns the address of the unk_2037780 IWRAM/EWRAM variable.
 * The original only loads the literal-pool address into r0 and returns; the
 * variable's purpose is not yet known, so the name stays generic. */
Rec_unk_2037780 *unk_2037780_address(void) {
    return &unk_2037780;
}

/* unk2037780_getAddress_81312EC(void) -> r0 = &unk_2037780 */
Next unk2037780_getAddress_81312EC(void) {
    R0 = (u32)(uintptr_t)unk_2037780_address();
    RETURN_TO_CALLER();
}

/* ── submenu_getStateBlockPtr_81312F4 ── */
/* submenu_getStateBlockPtr_81312F4: returns the address of the submenu state block.
 * Returns it in r0; the original does not touch any other register. */
Rec_unk_2037700 *submenu_get_state_block_ptr(void) {
    return &unk_2037700;
}

/* submenu_getStateBlockPtr_81312F4(lr) -> r0 */
Next submenu_getStateBlockPtr_81312F4(void) {
    R0 = (u32)(uintptr_t)submenu_get_state_block_ptr();
    RETURN_TO_CALLER();
}

/* ── init_cutsceneSceneState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *unk_2037780_address(void);
/* generated wrapper: unk2037780_getAddress_81312EC calls its typed function unk_2037780_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_sub_81312EC_init_cutsceneSceneState(void) {
    return unk_2037780_address();
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_init_cutsceneSceneState(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_init_cutsceneSceneState(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_cutsceneSceneState(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_init_cutsceneSceneState(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_cutsceneSceneState(void) {
    hide_chatbox_visible();
}

void zero_fill_by_eight_words(u32 dest, u32 size);

void load_cutscene_scene_assets(void);
/* generated wrapper: init_loadCutsceneSceneAssets calls its typed function load_cutscene_scene_assets directly (C values, no guest registers) */
static inline void call_init_loadCutsceneSceneAssets(void) {
    load_cutscene_scene_assets();
}

void load_scene_background_init_loadSceneBackground(void);
/* generated wrapper: init_loadSceneBackground calls its typed function load_scene_background_init_loadSceneBackground directly (C values, no guest registers) */
static inline void call_init_loadSceneBackground(void) {
    load_scene_background_init_loadSceneBackground();
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

void init_cutscene_emotion_entries(void);
/* generated wrapper: init_cutsceneEmotionEntries calls its typed function init_cutscene_emotion_entries directly (C values, no guest registers) */
static inline void call_init_cutsceneEmotionEntries(void) {
    init_cutscene_emotion_entries();
}

void load_cutscene_text_glyphs(void);

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 run_chatbox_text_script(u32 script_idx);

enum {
    CUTSCENE_STATE_SIZE = 0x80,
    CUTSCENE_DISPCNT = 0x1F40,
    CUTSCENE_OVERLAY_PALETTE = 0x10,
    CUTSCENE_FADE_TYPE = 8,
    CUTSCENE_FADE_STEP = 0x10,
    CUTSCENE_SCRIPT = 0x68,
    BG_SCROLL_VALUES = 6,
    ANIM_BYTE_SHIFT = 4,
    SCENE_FLAG_SCRIPT_STARTED = 0x20
};

/* cutscene state block, layout as this function uses it */
typedef struct {
    u8 pad_00[0x12];
    u8 AnimByte;
} CutsceneStateRecord;

/* render info, layout as this function uses it: the background scroll positions */
typedef struct {
    u8 pad_00[0x10];
    u16 BgScroll[BG_SCROLL_VALUES];
} CutsceneScrollRecord;

/* Set up a cutscene scene: clear graphics and state, load its assets, fade in and start its text
 * script. */
void init_cutscene_scene(SubMenu *scene, u32 script_context) {
    Rec_unk_2037780 *state = call_sub_81312EC_init_cutsceneSceneState();

    call_zeroFillVRAM_init_cutsceneSceneState();
    call_ZeroFill_byte_3001960_init_cutsceneSceneState();
    call_ZeroFillGFX30025c0_init_cutsceneSceneState();
    apply_overlay_palette(CUTSCENE_OVERLAY_PALETTE);
    call_battle_resetEStructRecords_8046664_init_cutsceneSceneState();
    call_chatbox_8040818_init_cutsceneSceneState();

    /* reset display control and the background scroll positions */
    eToolkit.RenderInfoPtr->LCDControl = CUTSCENE_DISPCNT;
    CutsceneScrollRecord *scroll = (CutsceneScrollRecord *)eToolkit.RenderInfoPtr;
    for (u32 i = 0; i < BG_SCROLL_VALUES; i++) {
        scroll->BgScroll[i] = 0;
    }

    /* wipe the state; with the scene's flag set, one byte survives and becomes the script context */
    if (scene->JumpOffset02 != 0) {
        script_context = state->unk_0C;
        zero_fill_by_eight_words((uintptr_t)state, CUTSCENE_STATE_SIZE);
        state->unk_0C = script_context;
    } else {
        zero_fill_by_eight_words((uintptr_t)state, CUTSCENE_STATE_SIZE);
    }

    call_init_loadCutsceneSceneAssets();
    call_init_loadSceneBackground();

    anim_table_read_result anim = read_anim_table_byte(0, dword_8129180);
    ((CutsceneStateRecord *)state)->AnimByte = anim.index | (anim.byte << ANIM_BYTE_SHIFT);

    call_init_cutsceneEmotionEntries();
    load_cutscene_text_glyphs();
    /* first fade slot; the script start replaces whatever the fade call leaves behind */
    set_screen_fade(CUTSCENE_FADE_TYPE, CUTSCENE_FADE_STEP, 0);

    run_chatbox_text_script(CUTSCENE_SCRIPT);

    ((Rec_init_cutscene_scene_scriptScene *)scene)->unk_1B |= SCENE_FLAG_SCRIPT_STARTED;
}

Next init_cutsceneSceneState(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    init_cutscene_scene(G(SubMenu, R5), R4);
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── init_cutsceneEmotionEntries ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline void call_battle_initEmotionTableEntry_8046670(u32 kind, u32 index, u32 value) {
    init_emotion_table_entry((u8)kind, index, value);
}

enum { CUTSCENE_EMOTION_ENTRY_TYPE = 0x1C, CUTSCENE_EMOTION_ENTRY_COUNT = 4 };

/* Set up the four emotion table entries used by cutscenes, taking each
 * entry's parameter word from a ROM table. */
void init_cutscene_emotion_entries(void) {
    for (u32 slot = 0; slot < CUTSCENE_EMOTION_ENTRY_COUNT; slot++) {
        u32 entry_params = byte_81313B0[slot];
        call_battle_initEmotionTableEntry_8046670(CUTSCENE_EMOTION_ENTRY_TYPE, slot, entry_params);
    }
}

/* init_cutsceneEmotionEntries() r5 are left as the callee leaves them */
Next init_cutsceneEmotionEntries(void) {
    init_cutscene_emotion_entries();
    RETURN_TO_CALLER();
}

/* ── npc_eventShowDialogState24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeBytes read_screen_fade_bytes(void);
/* generated wrapper: screenFade_80062C8 calls its typed function read_screen_fade_bytes directly (C values, no guest registers) */
static inline u32 call_screenFade_80062C8_npc_eventShowDialogState24(void) {
    return read_screen_fade_bytes().fade_mode;
}

Rec_eStruct200BC30 *eStruct200BC30_address(void);
/* generated wrapper: eStruct200BC30_getRef calls its typed function eStruct200BC30_address directly (C values, no guest registers) */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef_npc_eventShowDialogState24(void) {
    return eStruct200BC30_address();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    FADE_MODE_RESTART = 0x0C, /* fade mode that makes the dialog start a new fade */
    DIALOG_FADE_TYPE = 8,
    DIALOG_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_npc_eventShowDialogState24 = 0,
    NPC_STATE_DIALOG = 0x24,
    MENU_FLAG_NO_DIALOG = 0x02,
    SCRIPT_SELECT_ALTERNATE = 2,
    DIALOG_SCRIPT_ALTERNATE = 0x30,
    DIALOG_SCRIPT_DEFAULT = 0x40
};

/* layout as this function uses it: the byte of eStruct200BC30 that picks the dialog script */
typedef struct {
    u8 pad_00[14];
    u8 ScriptSelect;
} DialogScriptRecord;

/* Puts an NPC into its dialog state and opens its dialog script.
 * The fade is checked first. If it is in the restart mode, a new screen fade is started.
 * The previous state is saved, and the NPC's substates are cleared.
 * Unless the NPC's flags suppress the dialog, the script runner is called with the
 * script picked from eStruct200BC30. */
DialogStateResult show_dialog_state24(SubMenu *npc, u32 fade_params, u32 fade_slot) {
    u32 fade = call_screenFade_80062C8_npc_eventShowDialogState24();

    /* without a new fade, the fade parameters and slot stay as they were */
    ScreenFadeResult unchanged_fade = {0, 0, fade_params, fade_slot};

    /* flags of the fade mode compare, unless starting a fade replaces them */
    DialogStateResult result;
    result.flags.carry = fade >= FADE_MODE_RESTART;
    result.flags.overflow = (((fade ^ FADE_MODE_RESTART) & (fade ^ (fade - FADE_MODE_RESTART))) >> 31) != 0;
    result.fade_left = unchanged_fade;
    result.script_mask = 0;

    if (fade == FADE_MODE_RESTART) {
        result.fade_left =
            set_screen_fade(DIALOG_FADE_TYPE, DIALOG_FADE_STEP, FIRST_FADE_SLOT_OFFSET_npc_eventShowDialogState24);
        u32 lhs = result.fade_left.cmpLhs;
        u32 rhs = result.fade_left.cmpRhs;
        result.flags.carry = lhs >= rhs;
        result.flags.overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    }

    /* save the old state and switch to the dialog state */
    npc->Unk_16 = npc->JumpOffset02;
    npc->JumpOffset02 = NPC_STATE_DIALOG;
    npc->SubStateOffset = 0;
    npc->JumpOffset03 = 0;

    if (npc->MenuFlags & MENU_FLAG_NO_DIALOG) {
        return result;
    }

    const DialogScriptRecord *record =
        (const DialogScriptRecord *)call_eStruct200BC30_getRef_npc_eventShowDialogState24();
    u32 script = (record->ScriptSelect == SCRIPT_SELECT_ALTERNATE) ? DIALOG_SCRIPT_ALTERNATE : DIALOG_SCRIPT_DEFAULT;

    run_chatbox_text_script(script);
    result.flags.carry = false;
    result.flags.overflow = false;
    result.script_mask = -1;
    return result;
}

/* Puts the NPC into its dialog state, for C callers. ctx is passed on to the script runner. */
DialogFlags npc_show_dialog_state24(SubMenu *npc) {
    return show_dialog_state24(npc, 0, FIRST_FADE_SLOT_OFFSET_npc_eventShowDialogState24).flags;
}

/* npc_eventShowDialogState24: 081313C0-08131400 THUMB
 * inputs: r4 r5 r10 lr; outputs: c v (plus callee-left registers) */
Next npc_eventShowDialogState24(void) {
    DialogStateResult result = show_dialog_state24(G(SubMenu, R5), R2, R3);
    R2 = (R2 & result.script_mask) | (result.fade_left.fade_params & ~result.script_mask);
    cpu.c = result.flags.carry | (result.script_mask & CARRY_FLAG());
    cpu.v = result.flags.overflow | (result.script_mask & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── init_loadCutsceneSceneAssets ── */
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

CopyListResult process_copy_list(const CopyListEntry *entry);

/* Cutscene scene assets: build the init ref table, load the decompressed
 * assets, then decompress and copy the table's entries into place. */
void load_cutscene_scene_assets(void) {
    call_decomp_buildInitRefTable_812AF3C();
    call_loadDecompressedAsset_812AF78();
    /* The table at A_byte_8131418 lists the compressed scene assets and their
     * destination buffers. It has entries before its terminator, so the two
     * carried-through values of the copy routine start at 0 and its result is
     * not needed. */
    process_copy_list(byte_8131418);
}

/* init_loadCutsceneSceneAssets: no results of its own. */
Next init_loadCutsceneSceneAssets(void) {
    load_cutscene_scene_assets();
    RETURN_TO_CALLER();
}

/* ── init_loadSceneBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_init_loadSceneBackground(u32 start_col, u32 start_row, u32 block_index,
                                                                     u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum { SCENE_BACKGROUND_WIDTH_TILES = 30, SCENE_BACKGROUND_HEIGHT_TILES = 20 };

/* Load the scene background: copy the tile-id table at unk_2021DA0 into
 * 32x32 tile block 1, covering a 30 x 20 tile area from the origin. */
void load_scene_background_init_loadSceneBackground(void) {
    call_CopyBackgroundTiles_init_loadSceneBackground(0, 0, 1, A_unk_2021DA0, SCENE_BACKGROUND_WIDTH_TILES,
                                                      SCENE_BACKGROUND_HEIGHT_TILES);
}

/* init_loadSceneBackground (0x08131440): no inputs beyond r10; returns to caller.
 * The original preserves r4 and r5 around its size arguments, so they are saved
 * and put back here. */
Next init_loadSceneBackground(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    load_scene_background_init_loadSceneBackground();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── link_stepAnimAndQueueOam_8131458 ── */
Rec_unk_2037780 *unk_2037780_address(void);
StepAnimResult step_anim_and_queue_oam(Rec_unk_2037780 *obj, u32 attr0_hi, u32 attr1_base, u32 index_offset,
                                       u32 state_offset, u16 *list_pos, u32 gate, u32 attr2);

/* fixed sprite parameters of this object */
enum {
    SPRITE_ATTR0_HI = 8,
    SPRITE_ATTR1_BASE = 0x1D,
    SPRITE_INDEX_OFFSET = 0xC,
    SPRITE_STATE_OFFSET = 0x12,
    SPRITE_GATE = 0x40000000,
    SPRITE_ATTR2 = 0x20004
};

/* link_stepAnimAndQueueOam_8131458: step the animation of the object at unk_2037780 and queue its
 * one OAM entry, with fixed sprite parameters. */
StepAnimResult queue_battle_sprite(void) {
    Rec_unk_2037780 *object = unk_2037780_address();

    return step_anim_and_queue_oam(object, SPRITE_ATTR0_HI, SPRITE_ATTR1_BASE, SPRITE_INDEX_OFFSET, SPRITE_STATE_OFFSET,
                                   byte_8129178, /* data table */
                                   SPRITE_GATE, SPRITE_ATTR2);
}

/* link_stepAnimAndQueueOam_8131458 (r10 implicit; r4-r7 preserved, r2, r3, c and v from the callee).
 * The callee still has register code inside that works on the object in place,
 * so the registers are loaded as the original has them at the call. */
Next link_stepAnimAndQueueOam_8131458(void) {
    u32 kept4 = R4, kept5 = R5, kept6 = R6, kept7 = R7;
    R0 = SPRITE_ATTR0_HI, R1 = SPRITE_ATTR1_BASE, R2 = SPRITE_INDEX_OFFSET, R3 = SPRITE_STATE_OFFSET,
    R4 = A_byte_8129178, R5 = A_unk_2037780, R6 = SPRITE_GATE, R7 = SPRITE_ATTR2;
    StepAnimResult res = queue_battle_sprite();
    R4 = kept4, R5 = kept5, R6 = kept6, R7 = kept7;
    SET_FLAGS_ADD(res.cv.a, res.cv.b);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepAnimAndQueueOam_8131480 ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
    bool v;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_stepAnimAndQueueOam_8131480;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_stepAnimAndQueueOam_8131480
call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_stepAnimAndQueueOam_8131480(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_stepAnimAndQueueOam_8131480){
        result.index, result.byte,
        ((((u32)result.tested ^ (u32)0xFF) & ((u32)result.tested ^ ((u32)result.tested - (u32)0xFF))) >> 31) != 0};
}

/* battleObject_stepAnimAndQueueOam_8131480: 08131480-081314E4 THUMB. Advances the object's animation
 * state byte and queues one OAM entry. State byte at obj + state_offset: high nibble = ticks until the
 * next animation step, low nibble = current frame. On the last tick the animation table advances and
 * the frame comes back in the low nibble. */

#define FRAME_MASK    0xF  /* low nibble of the state byte */
#define TICKS_SHIFT   4    /* high nibble of the state byte */
#define POSITION_STEP 0x13 /* distance per unit of the object's position halfword */

/* Top address byte of the memory that has no single-byte writes. */
#define PALETTE_REGION 0x05
#define VIDEO_REGION   0x06

/* Operands whose addition produces a wanted carry/overflow pair. */
#define SIGNED_OVERFLOW_OPERAND 0x40000000u /* added to itself: overflow, no carry */
#define CARRY_OVERFLOW_OPERAND  0x80000000u /* added to itself: overflow and carry */
#define CARRY_ONLY_OPERAND      0xFFFFFFFFu /* plus 1: carry, no overflow */

/* Only the flags are used. */
static AddOperands_battleObject_stepAnimAndQueueOam_8131480 operands_for_carry_overflow(bool carry, bool overflow) {
    AddOperands_battleObject_stepAnimAndQueueOam_8131480 ops;
    if (overflow) {
        ops.a = carry ? CARRY_OVERFLOW_OPERAND : SIGNED_OVERFLOW_OPERAND;
        ops.b = ops.a;
    } else {
        /* 0 + 0 sets neither flag */
        ops.a = carry ? CARRY_ONLY_OPERAND : 0;
        ops.b = carry ? 1 : 0;
    }
    return ops;
}

/* Byte store as the GBA does it: in palette and video memory the byte fills its whole halfword. */
static void store_state_byte(u8 *dest, u8 value) {
    u32 region = (uintptr_t)dest >> 24;
    if (region == PALETTE_REGION || region == VIDEO_REGION) {
        u8 *halfword = dest - ((uintptr_t)dest & 1);
        *(u16 *)halfword = value | (value << 8);
    } else {
        *dest = value;
    }
}

StepAnimResult step_anim_and_queue_oam(Rec_unk_2037780 *obj, u32 attr0_hi, u32 attr1_base, u32 index_offset,
                                       u32 state_offset, u16 *list_pos, u32 gate, u32 attr2) {
    /* The callers choose which object fields hold the position halfword and the state byte. */
    u8 *fields = (u8 *)obj;

    /* Position: a halfword of the object (0 if its offset is 0), scaled and added to the base. */
    u32 position_index = (index_offset != 0) ? *(u16 *)&fields[index_offset] : 0;
    u32 attr01 = (attr0_hi << 16) | (attr1_base + position_index * POSITION_STEP);

    /* Read the state byte before queueing: the queue call may change memory. */
    u32 state_before = fields[state_offset];
    u32 ticks = state_before >> TICKS_SHIFT;

    u32 queue_leftover; /* second value left by the queue call, not used here */
    u32 next_frame =
        queue_oam_from_table_row(attr01, attr2, state_before & FRAME_MASK, list_pos, gate, &queue_leftover);
    u32 countdown = ticks - 1;
    bool overflow = false;

    if (ticks == 1) {
        /* Last tick: step the animation and store the frame it returns. */
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_stepAnimAndQueueOam_8131480 stepped =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_stepAnimAndQueueOam_8131480(next_frame,
                                                                                                      dword_8129180);
        store_state_byte(&fields[state_offset], stepped.index);
        countdown = stepped.byte;
        overflow = stepped.v;
    }

    /* Rewrite the state byte: ticks go to the high nibble, the frame stays in the low nibble.
     * The frame is reread from memory, as the original does. */
    bool carry = ((countdown >> 28) & 1) != 0; /* last bit shifted out of the word */
    u32 shifted_ticks = countdown << TICKS_SHIFT;
    store_state_byte(&fields[state_offset], (fields[state_offset] & FRAME_MASK) | shifted_ticks);

    StepAnimResult out;
    out.cv = operands_for_carry_overflow(carry, overflow);
    return out;
}

Next battleObject_stepAnimAndQueueOam_8131480(void) {
    u32 saved_r4 = R4; /* the original pushes and pops it */
    StepAnimResult res = step_anim_and_queue_oam(G(Rec_unk_2037780, R5), R0, R1, R2, R3, G(u16, R4), R6, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── init_loadCutsceneTextGlyphs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *unk_2037780_address(void);
/* generated wrapper: unk2037780_getAddress_81312EC calls its typed function unk_2037780_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_sub_81312EC_init_loadCutsceneTextGlyphs(void) {
    return unk_2037780_address();
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest,
                                              u32 width, u32 lines, u32 glyph_tiles, u32 palette_offset) {
    render_text_entry(text_base, entry_index, work_buffer, vram_dest, width, lines, glyph_tiles, palette_offset);
}

enum {
    CAPTION_GLYPH_COUNT = 4,
    CAPTION_FIRST_GLYPH_CODE = 0x90,
    CAPTION_GLYPH_SLOT_BYTES = 0x200, /* per glyph, in both the work buffer and VRAM */
    CAPTION_VRAM_DEST = 0x600A000,
    CAPTION_TEXT_WIDTH = 11,
    CAPTION_TEXT_LINES = 2,
};

/* init_loadCutsceneTextGlyphs: draws the four cutscene caption glyphs.
 * The caption layout index comes from the object returned by
 * unk2037780_getAddress_81312EC. That index selects one of three tables of four halfword glyph
 * codes. Each code becomes a text entry index for the glyph renderer, and each glyph goes to
 * its own slot in the glyph buffer and in VRAM. */
void load_cutscene_text_glyphs(void) {
    Rec_unk_2037780 *caption_obj = call_sub_81312EC_init_loadCutsceneTextGlyphs();

    /* Pick one of the three caption layout tables by the object's layout index. */
    u32 layout = caption_obj->unk_0C;
    u16 *layout_table = off_813154C[layout];

    for (u32 i = 0; i < CAPTION_GLYPH_COUNT; i++) {
        /* Glyph codes start at the first caption glyph and advance in 4-unit steps. */
        u32 glyph_code = layout_table[i];
        u32 entry_index = (glyph_code - CAPTION_FIRST_GLYPH_CODE) >> 2;

        u32 slot = i * CAPTION_GLYPH_SLOT_BYTES;
        call_renderTextGfx_8045F8C(TextScript873EA50,                  /* text script source */
                                   entry_index, A_byte_2019A00 + slot, /* glyph buffer slot */
                                   CAPTION_VRAM_DEST + slot,           /* VRAM slot */
                                   CAPTION_TEXT_WIDTH, CAPTION_TEXT_LINES,
                                   A_textFontGlyphTiles_86A5D60, /* font glyph tiles */
                                   0);                           /* no palette offset */
    }
}

/* init_loadCutsceneTextGlyphs: 081314E4
 * The original pushes and pops r4-r7, so they come back as they were on entry.
 * The renderer wrapper leaves them changed, so save them here and restore them. */
Next init_loadCutsceneTextGlyphs(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_cutscene_text_glyphs();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_copyBgTileBlock11x3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_e_copyBgTileBlock11x3(u32 start_col, u32 start_row, u32 block_index,
                                                                  u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    REDRAW_COLUMN = 0x11, /* destination tile column */
    REDRAW_ROW = 3,       /* destination tile row */
    REDRAW_WIDTH = 8,     /* in tiles */
    REDRAW_HEIGHT = 8     /* in tiles */
};

/* Redraws an 8x8 tile rectangle of background tile block 0 at column 0x11, row 3,
 * using the tile ids at byte_8130884. */
void copy_bg_tile_block_11x3(void) {
    call_CopyBackgroundTiles_e_copyBgTileBlock11x3(REDRAW_COLUMN, REDRAW_ROW, 0, A_byte_8130884, REDRAW_WIDTH,
                                                   REDRAW_HEIGHT);
}

/* e_copyBgTileBlock11x3: takes no arguments and returns nothing. */
Next e_copyBgTileBlock11x3(void) {
    copy_bg_tile_block_11x3();
    RETURN_TO_CALLER();
}

/* ── pet_applyStatModsToCurNavi ── */
void sub_81316D4_head(void);
void set_navi_stats_mode(u8 mode);
void set_navi_stats_byte3_main(void);
void set_navi_stats_byte3_alternate(void);
void set_navi_hp_stats(u16 hp);
GameState *set_current_navi_stats_byte1d(void);
void set_cur_navi_stat_byte60(void);
void set_cur_navi_stat_a_to_max(void);
void set_cur_navi_stat_1c(void);
void set_cur_navi_flag_23(void);
void reset_curnavi_stat_byte07(void);
u32 reset_cur_navi_stat_byte0a(void);
void navi_stat_shared(u8 setting);
void init_default_navi_stats(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);
Rec_unk_2037780 *unk_2037780_address(void);

enum {
    STAT_MOD_NONE = 0xFFFF,
    NAVI_RULE_FIRST = 0, /* the three tables of off_8131600 */
    NAVI_RULE_SECOND = 1,
    NAVI_RULE_THIRD = 2
};

/* Prepare the Navi's stats for the rules that were chosen, with the folder's regular and tag chips. */
void apply_stat_mods_to_cur_navi(void) {
    init_default_navi_stats();
    if (unk_2037700.unk_1C != STAT_MOD_NONE) {
        store_navi_stats_byte_SetNaviStats203CCE0Byte(offsetof(NaviStats, Folder1Reg), unk_2037700.unk_1C);
    }
    if (unk_2037700.unk_5C != STAT_MOD_NONE) {
        store_navi_stats_byte_SetNaviStats203CCE0Byte(offsetof(NaviStats, Folder1Tag1), unk_2037700.unk_5C);
        store_navi_stats_byte_SetNaviStats203CCE0Byte(offsetof(NaviStats, Folder1Tag2), unk_2037700.unk_60);
    }

    switch (unk_2037780_address()->unk_0C) {
    case NAVI_RULE_FIRST:
        set_cur_navi_flag_23();
        set_current_navi_stats_byte1d();
        reset_cur_navi_stat_byte0a();
        sub_81316D4_head();
        set_navi_stats_mode(NAVI_STATS_MODE_FIRST);
        set_navi_stats_byte3_main();
        set_navi_hp_stats(PET_HP_ENTRY_A);
        break;
    case NAVI_RULE_SECOND:
        set_cur_navi_flag_23();
        set_cur_navi_stat_a_to_max();
        set_cur_navi_stat_1c();
        navi_stat_shared(NAVI_STATS_SETTING_ALTERNATE);
        set_navi_stats_mode(NAVI_STATS_MODE_SECOND);
        set_navi_stats_byte3_alternate();
        set_navi_hp_stats(PET_HP_ENTRY_B);
        break;
    case NAVI_RULE_THIRD:
        set_cur_navi_stat_a_to_max();
        set_cur_navi_stat_byte60();
        reset_curnavi_stat_byte07();
        navi_stat_shared(NAVI_STATS_SETTING_ALTERNATE);
        set_navi_stats_mode(NAVI_STATS_MODE_SECOND);
        set_navi_stats_byte3_alternate();
        set_navi_hp_stats(PET_HP_ENTRY_C);
        break;
    default: /* past the three tables */
        break;
    }
}

/* pet_applyStatModsToCurNavi() */
Next pet_applyStatModsToCurNavi(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    apply_stat_mods_to_cur_navi();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviFlag23 ── */
enum {
    PET_NAVI_FLAG_OFFSET = 0x23, /* flag byte in the navi stats block that this function sets */
    PET_NAVI_FLAG_SET = 1,
};

CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

/* pet_setCurNaviFlag23: set the PET navi flag byte in the navi stats block to 1.
 * The current navi is read but not used; the game state pointer from that read
 * is passed back along with the stats block address and the stored value. */
void set_cur_navi_flag_23(void) {
    read_cur_pet_navi();
    store_navi_stats_byte_SetNaviStats203CCE0Byte(PET_NAVI_FLAG_OFFSET, PET_NAVI_FLAG_SET);
}

/* pet_setCurNaviFlag23(): no arguments. Leaves the stats block address, the
 * stored value and the game state pointer behind, as the original does. */
Next pet_setCurNaviFlag23(void) {
    set_cur_navi_flag_23();
    RETURN_TO_CALLER();
}

/* ── pet_resetCurNaviStatByte0A_8131674 ── */
CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

enum {
    RESET_STAT_OFFSET = 0x0A, /* byte of the navi stat block that is reset */
    RESET_STAT_VALUE = 6,     /* what that byte is reset to */
};

/* Reset one byte of the current PET navi's stat block. The navi looked up
 * is not used; returns the game state pointer the lookup provides. */
u32 reset_cur_navi_stat_byte0a(void) {
    CurPETNaviInfo info = read_cur_pet_navi();
    store_navi_stats_byte_SetNaviStats203CCE0Byte(RESET_STAT_OFFSET, RESET_STAT_VALUE);
    return info.game_state;
}

/* pet_resetCurNaviStatByte0A_8131674: no arguments; leaves the stat block
 * address, the stat value and the game state pointer for the caller. */
Next pet_resetCurNaviStatByte0A_8131674(void) {
    u32 game_state = reset_cur_navi_stat_byte0a();
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviStatAto7 ── */
CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

enum {
    PET_NAVI_STAT_A_OFFSET = 0xA, /* offset of stat A in the navi stats record */
    PET_NAVI_STAT_A_MAX = 7       /* value the game uses for maximum */
};

/* Sets the active PET navi's stat A to its maximum. The selected navi itself is
 * not needed here; only the game state address from that lookup is passed on,
 * along with the stats block address and the value written. */
void set_cur_navi_stat_a_to_max(void) {
    read_cur_pet_navi();
    store_navi_stats_byte_SetNaviStats203CCE0Byte(PET_NAVI_STAT_A_OFFSET, PET_NAVI_STAT_A_MAX);
}

/* pet_setCurNaviStatAto7() */
Next pet_setCurNaviStatAto7(void) {
    set_cur_navi_stat_a_to_max();
    RETURN_TO_CALLER();
}

/* ── pet_resetCurNaviStatByte07_8131694 ── */
CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

enum {
    NAVI_STAT_RESET_OFFSET = 7,  /* navi stats byte that gets reset */
    NAVI_STAT_RESET_VALUE = 0x3B /* value it is reset to */
};

/* Reset navi stat byte 0x07 of the current PET navi to 0x3B. */
void reset_curnavi_stat_byte07(void) {
    read_cur_pet_navi();
    store_navi_stats_byte_SetNaviStats203CCE0Byte(NAVI_STAT_RESET_OFFSET, NAVI_STAT_RESET_VALUE);
}

/* pet_resetCurNaviStatByte07_8131694: no arguments. */
Next pet_resetCurNaviStatByte07_8131694(void) {
    reset_curnavi_stat_byte07();
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviStat1c ── */
CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

enum {
    CUR_PET_NAVI_FLAG_OFFSET = 0x1C, /* byte of the navi stats block that this function sets */
    CUR_PET_NAVI_FLAG_SET = 1,
};

/* pet_setCurNaviStat1c: 081316A4-081316B4 THUMB, bn6f asm36.s:3107.
 * Reads the current PET navi (only the game state pointer of that result is
 * passed on), then sets the flag byte in the navi stats block to 1. */
void set_cur_navi_stat_1c(void) {
    read_cur_pet_navi();
    store_navi_stats_byte_SetNaviStats203CCE0Byte(CUR_PET_NAVI_FLAG_OFFSET, CUR_PET_NAVI_FLAG_SET);
}

/* pet_setCurNaviStat1c(): no arguments. Leaves the stats block address, the
 * stored value and the game state pointer behind, as the original does. */
Next pet_setCurNaviStat1c(void) {
    set_cur_navi_stat_1c();
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviStatsByte1D ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline void call_GetCurPETNavi_pet_setCurNaviStatsByte1D(void) {
    read_cur_pet_navi();
}

void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);
/* generated wrapper: SetNaviStats203CCE0Byte calls its typed function store_navi_stats_byte_SetNaviStats203CCE0Byte directly (C values, no guest registers) */
static inline void call_SetNaviStats203CCE0Byte_pet_setCurNaviStatsByte1D(u32 offset, u32 value) {
    store_navi_stats_byte_SetNaviStats203CCE0Byte(offset, (u8)value);
}

enum {
    PET_NAVI_STATS_FLAG_OFFSET = 0x1D, /* flag byte in the navi stats block that this function sets */
    PET_NAVI_STATS_FLAG_SET = 1        /* value stored in that byte */
};

/* pet_setCurNaviStatsByte1D (0x081316B4): fetch the current PET navi and set its
 * flag byte in the navi stats block. Returns the game state, which the original
 * leaves behind from the navi lookup. */
GameState *set_current_navi_stats_byte1d(void) {
    call_GetCurPETNavi_pet_setCurNaviStatsByte1D();
    call_SetNaviStats203CCE0Byte_pet_setCurNaviStatsByte1D(PET_NAVI_STATS_FLAG_OFFSET, PET_NAVI_STATS_FLAG_SET);
    return eToolkit.GameStatePtr;
}

/* Thin adapter: also hands back the stored value and the game state pointer,
 * as the original leaves them. */
Next pet_setCurNaviStatsByte1D(void) {
    GameState *game_state = set_current_navi_stats_byte1d();
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviStatByte60_81316C4 ── */
CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

enum {
    PET_NAVI_STAT_FLAG_OFFSET = 0x60, /* byte of the navi stats block that this function sets */
    PET_NAVI_STAT_FLAG_SET = 1,       /* value stored in that byte */
};

/* Sets the PET navi stat flag.
 * Which navi is selected is not needed here. */
void set_cur_navi_stat_byte60(void) {
    read_cur_pet_navi();

    store_navi_stats_byte_SetNaviStats203CCE0Byte(PET_NAVI_STAT_FLAG_OFFSET, PET_NAVI_STAT_FLAG_SET);
}

/* pet_setCurNaviStatByte60_81316C4 */
Next pet_setCurNaviStatByte60_81316C4(void) {
    set_cur_navi_stat_byte60();
    RETURN_TO_CALLER();
}

/* ── pet_setNaviStatByte1To1_81316D4 ── */
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

/* Byte 1 of the navi stats block at 0x203CCE0, and the two settings these entries store in it. */
/* Shared body of both entries: store the chosen setting in the navi stats block. */
void navi_stat_shared(u8 setting) {
    store_navi_stats_byte_SetNaviStats203CCE0Byte(NAVI_STATS_SETTING_OFFSET, setting);
}

/* Head of pet_setNaviStatByte1To1_81316D4: pick the primary setting, then run the shared body. */
void sub_81316D4_head(void) {
    navi_stat_shared(NAVI_STATS_SETTING_PRIMARY);
}

/* pet_setNaviStatByte1To1_81316D4: set navi stats byte 1 to 1. */
Next pet_setNaviStatByte1To1_81316D4(void) {
    sub_81316D4_head();
    RETURN_TO_CALLER();
}

/* loc_81316DA: second entry, sets navi stats byte 1 to 2. */
Next loc_81316DA(void) {
    navi_stat_shared(NAVI_STATS_SETTING_ALTERNATE);
    RETURN_TO_CALLER();
}

/* ── pet_setNaviStatByte2To1_81316EC ── */
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

/* Shared body of pet_setNaviStatByte2To1_81316EC and loc_81316F2: store the mode byte in the navi stats. */
void set_navi_stats_mode(u8 mode) {
    store_navi_stats_byte_SetNaviStats203CCE0Byte(NAVI_STATS_MODE_OFFSET, mode);
}

/* pet_setNaviStatByte2To1_81316EC: set the navi stats mode byte to the first mode. */
Next pet_setNaviStatByte2To1_81316EC(void) {
    set_navi_stats_mode(NAVI_STATS_MODE_FIRST);
    RETURN_TO_CALLER();
}

/* loc_81316F2: set the navi stats mode byte to the second mode. */
Next loc_81316F2(void) {
    set_navi_stats_mode(NAVI_STATS_MODE_SECOND);
    RETURN_TO_CALLER();
}

/* ── pet_setNaviStatByte3_8131704 ── */
void store_navi_stats_byte_SetNaviStats203CCE0Byte(u32 offset, u8 value);

enum {
    NAVI_STATS_UNK_03_OFFSET = 3,    /* byte of the navi stats block that both entry points set */
    UNK_03_VALUE_MAIN_ENTRY = 1,     /* stored by pet_setNaviStatByte3_8131704 */
    UNK_03_VALUE_ALTERNATE_ENTRY = 2 /* stored by loc_813170A */
};

/* Shared body of pet_setNaviStatByte3_8131704 and loc_813170A: set byte 3 of the navi stats. */
static void set_navi_stats_byte3(u8 value) {
    store_navi_stats_byte_SetNaviStats203CCE0Byte(NAVI_STATS_UNK_03_OFFSET, value);
}

/* pet_setNaviStatByte3_8131704: the main entry into the shared body. */
void set_navi_stats_byte3_main(void) {
    set_navi_stats_byte3(UNK_03_VALUE_MAIN_ENTRY);
}

/* loc_813170A: the alternate entry into the shared body. */
void set_navi_stats_byte3_alternate(void) {
    set_navi_stats_byte3(UNK_03_VALUE_ALTERNATE_ENTRY);
}

/* pet_setNaviStatByte3_8131704 */
Next pet_setNaviStatByte3_8131704(void) {
    set_navi_stats_byte3_main();
    RETURN_TO_CALLER();
}

/* loc_813170A */
Next loc_813170A(void) {
    set_navi_stats_byte3_alternate();
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviHp ── */
CurPETNaviInfo read_cur_pet_navi(void);
void store_navi_stats_hword(u32 offset, u16 value);

/* Set both max HP and current HP of the navi selected on the PET to hp.
 * The navi is looked up again before each write. */
void set_navi_hp_stats(u16 hp) {
    read_cur_pet_navi();
    store_navi_stats_hword(STATS_MAX_HP, hp);
    read_cur_pet_navi();
    store_navi_stats_hword(STATS_CUR_HP, hp);
}

/* Entry from the top: 800 HP. */
Next pet_setCurNaviHp(void) {
    set_navi_hp_stats(PET_HP_ENTRY_A);
    RETURN_TO_CALLER();
}

/* Second entry point: 1000 HP. */
Next loc_8131722(void) {
    set_navi_hp_stats(PET_HP_ENTRY_B);
    RETURN_TO_CALLER();
}

/* Third entry point: 1200 HP. */
Next loc_8131728(void) {
    set_navi_hp_stats(PET_HP_ENTRY_C);
    RETURN_TO_CALLER();
}

/* ── submenu_setStateTo8 ── */
enum {
    /* submenu state that the Beast SP text sequence switches to */
    SUBMENU_STATE_FROM_BEAST_SP_TEXT = 8
};

/* submenu_setStateTo8: 08131754-0813175C THUMB, bn6f asm36.s:3237
 * Sets the submenu state field (sSubmenu + 0x26). */
void submenu_set_state_to_8(void) {
    sSubmenu.CursorBPrev = SUBMENU_STATE_FROM_BEAST_SP_TEXT;
}

/* submenu_setStateTo8(lr = return address) -> none */
Next submenu_setStateTo8(void) {
    submenu_set_state_to_8();
    RETURN_TO_CALLER();
}

/* ── submenu_setUnk26 ── */
/* Store the 16-bit value into sSubmenu.unk_26 (offset 0x26 of the submenu state). */
void submenu_store_unk26(u16 value) {
    sSubmenu.CursorBPrev = value;
}

/* submenu_setUnk26(r0 = value) -> nothing; r1 is clobbered */
Next submenu_setUnk26(void) {
    submenu_store_unk26((u16)R0);
    RETURN_TO_CALLER();
}

/* ── e_linkMatchObjectStateExit ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    EXIT_TIMER_2A_VALUE = 0xFEDC,    /* stored in the second timer field on exit */
    EXIT_SUBMENU_TEXT_SCRIPT = 0x68, /* closing script of the link-match submenu */
    OBJECT_EXITED_FLAG = 0x20        /* bit set in the object's flag byte once it has left */
};

/* Leave the link-match submenu for one object: reset its timer fields, play the exit
 * sound, run the closing script, then set the exit bit of the object's flag byte. */
void exit_link_match_state(Rec_exit_link_match_state_obj *obj, u32 sound_param) {
    obj->unk_26 = 0;
    obj->unk_2A = EXIT_TIMER_2A_VALUE;

    play_sound_effect(SOUND_EXIT_SUBMENU, sound_param);
    run_chatbox_text_script(EXIT_SUBMENU_TEXT_SCRIPT);

    /* the flag byte lies in the same object as the timer fields */
    ((Rec_exit_link_match_state_target *)obj)->unk_1B |= OBJECT_EXITED_FLAG;
}

/* e_linkMatchObjectStateExit: inputs r2, r4, r5; outputs r10 (unchanged). */
Next e_linkMatchObjectStateExit(void) {
    exit_link_match_state(G(Rec_exit_link_match_state_obj, R5), R2);
    RETURN_TO_CALLER();
}

/* ── e_linkMatchShowScript67 ── */
u32 run_chatbox_text_script(u32 script_idx);

enum {
    LINK_MATCH_TEXT_SCRIPT = 0x67, /* script in eTextScript201BA20 */
    LINK_MATCH_STATE_SCRIPT_SHOWN = 0x0C,
    LINK_MATCH_DELAY_TIMER = 0xFEDA
};

/* Show the link match text script in the chatbox, then advance the link match
 * object to its next state with a fresh delay timer. The link match object is
 * the submenu state, sSubmenu. */
void link_match_show_script67(void) {
    run_chatbox_text_script(LINK_MATCH_TEXT_SCRIPT);

    sSubmenu.JumpOffset02 = LINK_MATCH_STATE_SCRIPT_SHOWN;
    sSubmenu.JumpOffset03 = 0;
    sSubmenu.ListRow = LINK_MATCH_DELAY_TIMER;
}

/* e_linkMatchShowScript67(r4, r5) -> no results */
Next e_linkMatchShowScript67(void) {
    link_match_show_script67();
    RETURN_TO_CALLER();
}

/* ── link_resetBuffersAndCopyTableWithSum_81317A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_81317A8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clear two buffers, copy the 30-halfword table at unk_20251A0 into the
 * snapshot at unk_202523C while summing it, store the sum after the copy,
 * and reset three fields of the object at obj. Returns obj unchanged. */
Rec_reset_and_snapshot_table_obj *reset_and_snapshot_table(Rec_reset_and_snapshot_table_obj *obj) {
    enum { CLEARED_BUFFER_BYTES = 0x40, TABLE_HALFWORDS = 30, UNK_34_RESET_VALUE = 0x40 };
    /* the table is read as halfwords */
    const u16 *table = (const u16 *)unk_20251A0;
    u32 sum = 0;

    call_ZeroFillByWord_sub_81317A8(A_unk_202527C, CLEARED_BUFFER_BYTES);
    call_ZeroFillByWord_sub_81317A8(A_unk_20252BC, CLEARED_BUFFER_BYTES);

    for (u32 i = 0; i < TABLE_HALFWORDS; i++) {
        u16 value = table[i];
        unk_202523C[i] = value;
        sum += value;
    }
    /* one 32-bit store right after the copied entries */
    *(u32 *)&unk_202523C[TABLE_HALFWORDS] = sum;

    obj->unk_34 = UNK_34_RESET_VALUE;
    obj->unk_40 = 0;
    obj->unk_3C = 0;
    return obj;
}

Next link_resetBuffersAndCopyTableWithSum_81317A8(void) {
    R5 = (u32)(uintptr_t)reset_and_snapshot_table(G(Rec_reset_and_snapshot_table_obj, R5));
    RETURN_TO_CALLER();
}

/* ── link_writeTableHalfwordAndTag_81317F0 ── */
/* Sprite-info tag base: the halfword written to dest+0xA is this plus obj's halfword at 0x2E. */
#define SPRITE_TAG_BASE 0xFEDA

/* Fills the two sprite-info halfwords at dest+0x8 and dest+0xA from obj.
 * dest+0x8 is 0 when obj's fields at 0x40 and 0x34 match. Otherwise it is the
 * halfword in the table unk_202523C, indexed by obj's field at 0x40.
 * dest+0xA is SPRITE_TAG_BASE plus obj's halfword at 0x2E.
 * Returns obj unchanged (the original leaves r5 alone). */
Rec_write_sprite_fields_sub_81317F0_obj *write_sprite_fields_sub_81317F0(Rec_write_sprite_fields_sub_81317F0_dest *dest,
                                                                         Rec_write_sprite_fields_sub_81317F0_obj *obj) {
    u32 tableIndex = obj->unk_40;
    u32 compareValue = obj->unk_34;

    if (tableIndex == compareValue) {
        dest->unk_08 = 0;
    } else {
        /* The field at 0x40 is a byte offset into the u16 table. The halfword load
         * ignores bit 0 of the offset, so the element is offset / 2 (offset >> 1). */
        dest->unk_08 = unk_202523C[tableIndex >> 1];
    }

    /* Read after the first store, as the original does, in case the regions overlap. */
    u16 tagValue = SPRITE_TAG_BASE + obj->unk_2E;
    dest->unk_0A = tagValue;

    return obj;
}

/* link_writeTableHalfwordAndTag_81317F0(r0 = dest, r5 = obj) -> r5 */
Next link_writeTableHalfwordAndTag_81317F0(void) {
    R5 = (u32)(uintptr_t)write_sprite_fields_sub_81317F0(G(Rec_write_sprite_fields_sub_81317F0_dest, R0),
                                                         G(Rec_write_sprite_fields_sub_81317F0_obj, R5));
    RETURN_TO_CALLER();
}

/* ── link_appendHalfwordAndVerifySum_8131824 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DialogFlags npc_show_dialog_state24(SubMenu *npc);
/* generated wrapper: npc_eventShowDialogState24 calls its typed function npc_show_dialog_state24 directly (C values, no guest registers) */
static inline void call_npc_eventShowDialogState24_sub_8131824(SubMenu *r5) {
    npc_show_dialog_state24(r5);
}

void set_state_and_fade_screen(SubMenu *state);
/* generated wrapper: t3_setStateAndFadeScreen calls its typed function set_state_and_fade_screen directly (C values, no guest registers) */
static inline void call_t3_setStateAndFadeScreen(SubMenu *state) {
    set_state_and_fade_screen(state);
}

enum {
    BYTES_PER_HALFWORD = 2,
    CHECKSUMMED_BYTES = 0x3C, /* data covered by the checksum; the stored sum follows it */
    CHECKSUMMED_HALFWORDS = CHECKSUMMED_BYTES / BYTES_PER_HALFWORD, /* the same data counted in halfwords */
    CHECKSUM_HALFWORD = CHECKSUMMED_HALFWORDS,                      /* index of the stored sum's low halfword */
};

/* Append one received halfword to the transfer buffer. Once the whole transfer
 * has arrived, check its checksum: on a match, advance the state and fade the
 * screen; on a mismatch, switch to the dialog state for the failure. */
void receive_transfer_halfword(Rec_receive_transfer_halfword_packet *packet, SubMenu *state) {
    u32 received = state->CodeIndex;

    /* The byte offset is stored as a halfword index: the halfword store ignores
     * the low address bit, so received / 2 names the same halfword. */
    unk_202527C[received / BYTES_PER_HALFWORD] = packet->unk_08;
    received += BYTES_PER_HALFWORD;
    state->CodeIndex = received;

    if ((s32)received < (s32)state->CodeLimit) {
        return;
    }

    u32 sum = 0;
    for (u32 i = 0; i < CHECKSUMMED_HALFWORDS; i++) {
        sum += unk_202527C[i];
    }

    /* The stored sum is a little-endian 32-bit value across two halfwords. */
    u32 stored_sum = unk_202527C[CHECKSUM_HALFWORD] | (unk_202527C[CHECKSUM_HALFWORD + 1] << 16);

    if (stored_sum != sum) {
        call_npc_eventShowDialogState24_sub_8131824(state);
    } else {
        call_t3_setStateAndFadeScreen(state);
    }
}

/* link_appendHalfwordAndVerifySum_8131824(r0 = packet, r5 = transfer state) */
Next link_appendHalfwordAndVerifySum_8131824(void) {
    u32 saved_r4 = R4; /* the dialog-state call takes the buffer in r4 */
    receive_transfer_halfword(G(Rec_receive_transfer_halfword_packet, R0), G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_initMessageState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_initMessageState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_chatbox_initMessageState(void) {
    hide_chatbox_visible();
}

enum { CHATBOX_MESSAGE_BUFFER_SIZE = 0x80, MENU_FLAG_MESSAGE_INIT = 1 << 3 };

/* Reset the message buffer and hide the chatbox for a new message. */
void init_message_state(SubMenu *chatbox) {
    call_ZeroFillByWord_chatbox_initMessageState(A_unk_2037700, CHATBOX_MESSAGE_BUFFER_SIZE);

    byte_203770C = 0;
    byte_2037770 = 1;

    chatbox->MenuFlags |= MENU_FLAG_MESSAGE_INIT;
    call_chatbox_8040818_chatbox_initMessageState();
}

Next chatbox_initMessageState(void) {
    init_message_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setFlag40AndDispatchUpdate ── */
void dispatch_battle_update(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg);

enum { MENU_FLAG_40 = 0x40 };

/* Set or clear flag 0x40 of the menu, then run one frame of the menu state at unk_2037700. */
void set_battle_object_flag40_and_dispatch(bool set_flag, SubMenu *menu, u32 sound_param, u32 b_press_arg,
                                           u32 panel_arg) {
    if (set_flag) {
        menu->MenuFlags |= MENU_FLAG_40;
    } else {
        menu->MenuFlags &= ~MENU_FLAG_40;
    }
    dispatch_battle_update((SubMenu *)&unk_2037700, sound_param, b_press_arg, panel_arg);
}

/* battleObject_setFlag40AndDispatchUpdate(r0 = set the flag, r2 = sound parameter, r4, r5 = menu, r6) */
Next battleObject_setFlag40AndDispatchUpdate(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    R5 = A_unk_2037700; /* the state handlers that still take the menu in a register find it here */
    set_battle_object_flag40_and_dispatch(R0 != 0, G(SubMenu, menu), R2, saved_r4, saved_r6);
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_resetOrWaitAndSwitchState_81318B0 ── */
JumpOffsetResult read_jump_offset00(void);
void reset_comm_hardware(void);
u32 init_wait_timer(S200BC50 *self, u32 *status);

enum {
    LINK_FOLLOWUP_STATE_OFFSET = 0x24, /* submenu state entered after the link reset or wait setup */
};

/* Link state step: if the jump offset is zero, reset the link hardware and buffers;
 * otherwise start the wait timer. Then remember the current submenu state, switch to
 * the follow-up state and clear the sub-state bytes. */
void link_resetOrWaitAndSwitchState(SubMenu *menu, S200BC50 *wait_timer) {
    if (read_jump_offset00().offset_byte == 0) {
        reset_comm_hardware();
    } else {
        u32 timer_status;
        init_wait_timer(wait_timer, &timer_status);
    }

    /* Save the previous state byte, then set the new state and clear the counters. */
    menu->Unk_16 = menu->JumpOffset02;
    menu->JumpOffset02 = LINK_FOLLOWUP_STATE_OFFSET;
    menu->SubStateOffset = 0;
    menu->JumpOffset03 = 0;
}

/* link_resetOrWaitAndSwitchState_81318B0(r5 = submenu, r7 = wait timer).
 * r0 is saved on entry and restored on return, as the original's push {r0,lr} / pop {r0,pc} does. */
Next link_resetOrWaitAndSwitchState_81318B0(void) {
    u32 entryR0 = R0;
    link_resetOrWaitAndSwitchState(G(SubMenu, R5), G(S200BC50, R7));
    R0 = entryR0;
    RETURN_TO_CALLER();
}

/* ── e_linkDispatchSubStateTick_8131C04 ── */
void build_shuffled_pointer_list(void);
void fill_random_record_set(void);
void pick_random_record_set_b(void);
Rec_unk_2037780 *unk_2037780_address(void);

/* Selectors of off_8131C20 (an index; the ROM words, in order: 0x08131c2d, 0x08131cad, 0x08131d81). */
enum {
    RUN_E_LINK_SHUFFLE_ROW_POINTER_TABLE = 0,
    RUN_RNG_PICK_RANDOM_RECORD_SET_A = 1,
    RUN_RNG_PICK_RANDOM_RECORD_SET_B = 2,
};

/* Fill the record list of the link state's current sub state. */
void tick_sub_state(void) {
    switch (unk_2037780_address()->unk_0C) {
    case RUN_E_LINK_SHUFFLE_ROW_POINTER_TABLE:
        build_shuffled_pointer_list();
        break;
    case RUN_RNG_PICK_RANDOM_RECORD_SET_A:
        fill_random_record_set();
        break;
    case RUN_RNG_PICK_RANDOM_RECORD_SET_B:
        pick_random_record_set_b();
        break;
    default: /* past the handler table */
        break;
    }
}

/* e_linkDispatchSubStateTick_8131C04(no arguments) */
Next e_linkDispatchSubStateTick_8131C04(void) {
    tick_sub_state();
    RETURN_TO_CALLER();
}

/* ── e_linkShuffleRowPointerTable_8131C2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStepResult advance_secondary_rng_GetRNGSecondary(void);
/* generated wrapper: GetRNGSecondary calls its typed function advance_secondary_rng_GetRNGSecondary directly (C values, no guest registers) */
static inline u32 call_GetRNGSecondary(void) {
    return advance_secondary_rng_GetRNGSecondary().new_seed;
}

FillRowsResult fill_random_rows(void);
/* generated wrapper: e_linkFillThreeRandomRows_8131E70 calls its typed function fill_random_rows directly (C values, no guest registers) */
static inline void call_sub_8131E70(void) {
    fill_random_rows();
}

#define SHUFFLE_SLOTS 16
#define SHUFFLE_SWAPS 9

/* Copy the 16 ROM data pointers into RAM, lightly shuffle them by swapping
 * random neighbouring slots (the last slot wraps to the first), then run
 * e_linkFillThreeRandomRows_8131E70. Its r0-r3 and flags are what this function leaves behind. */
void build_shuffled_pointer_list(void) {
    for (u32 slot = 0; slot < SHUFFLE_SLOTS; slot++) {
        dword_202522C[slot] = off_8131C6C[slot];
    }

    for (u32 swap = 0; swap < SHUFFLE_SWAPS; swap++) {
        u32 slot = call_GetRNGSecondary() & (SHUFFLE_SLOTS - 1);
        u32 next_slot = (slot + 1) % SHUFFLE_SLOTS;

        u32 *entry_addr = &dword_202522C[slot];
        u32 *next_addr = &dword_202522C[next_slot];

        u32 entry = *entry_addr;
        *entry_addr = *next_addr;
        *next_addr = entry;
    }

    call_sub_8131E70();
}

/* e_linkShuffleRowPointerTable_8131C2C() */
Next e_linkShuffleRowPointerTable_8131C2C(void) {
    build_shuffled_pointer_list();
    RETURN_TO_CALLER();
}

/* ── rng_pickRandomRecordSetA_8131CAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStepResult advance_secondary_rng_GetRNGSecondary(void);
/* generated wrapper: GetRNGSecondary calls its typed function advance_secondary_rng_GetRNGSecondary directly (C values, no guest registers) */
static inline u32 call_GetRNGSecondary_rng_pickRandomRecordSetA_8131CAC(void) {
    return advance_secondary_rng_GetRNGSecondary().new_seed;
}

GatherResult gather_rows(void);

/* rng_pickRandomRecordSetA_8131CAC: fills the 3-entry record set at dword_202522C.
 * Two entries come from table off_8131CFC, one from table off_8131D40. The second
 * pick from the first table never repeats the first one. The set is then copied
 * into one buffer. */

enum {
    RECORD_TABLE_ENTRIES = 16, /* entries in each of the two record tables */
    FIRST_TABLE_PICKS = 2,     /* record set slots filled from the first table */
    SECOND_TABLE_SLOT = FIRST_TABLE_PICKS,
    NO_PICK = -1 /* no previous pick: never matches a real index */
};

/* Roll a random record table index, re-rolling while it equals avoid_index. */
static s32 roll_record_index(s32 avoid_index) {
    s32 index;
    do {
        index = call_GetRNGSecondary_rng_pickRandomRecordSetA_8131CAC() & (RECORD_TABLE_ENTRIES - 1);
    } while (index == avoid_index);
    return index;
}

void fill_random_record_set(void) {
    s32 previous = NO_PICK;
    s32 slot;

    /* Two entries from the first table, each different from the one before. */
    for (slot = 0; slot < FIRST_TABLE_PICKS; slot++) {
        previous = roll_record_index(previous);
        dword_202522C[slot] = off_8131CFC[previous];
    }

    /* Third entry from the second table, no repeat check. */
    dword_202522C[SECOND_TABLE_SLOT] = off_8131D40[roll_record_index(NO_PICK)];

    /* Copy the three picked records back to back into the record buffer. */
    gather_rows();
}

/* Adapter: the function has no results of its own. */
Next rng_pickRandomRecordSetA_8131CAC(void) {
    fill_random_record_set();
    RETURN_TO_CALLER();
}

/* ── rng_pickRandomRecordSetB_8131D80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStepResult advance_secondary_rng_GetRNGSecondary(void);
GatherResult gather_rows(void);

/* generated wrapper: GetRNGSecondary calls its typed function advance_secondary_rng_GetRNGSecondary directly (C values, no guest registers) */
static inline u32 call_GetRNGSecondary_rng_pickRandomRecordSetB_8131D80(void) {
    return advance_secondary_rng_GetRNGSecondary().new_seed;
}

enum {
    SIXTEEN_ENTRY_TABLE_MASK = 0xF,
    EIGHT_ENTRY_TABLE_MASK = 0x7,
};

/* which of the three record slots each table's pick goes into */
enum {
    SLOT_FIRST_TABLE = 0,
    SLOT_SECOND_TABLE = 1,
    SLOT_THIRD_TABLE = 2,
};

/* Fill the three record slots at dword_202522C with pointers picked at random:
 * two from the 16-entry tables and one from the 8-entry table, then copy the
 * three picked records into one buffer. */
void pick_random_record_set_b(void) {
    u32 *slots = dword_202522C;

    u32 first_roll = call_GetRNGSecondary_rng_pickRandomRecordSetB_8131D80();
    slots[SLOT_FIRST_TABLE] = off_8131DC8[(first_roll & SIXTEEN_ENTRY_TABLE_MASK)];

    u32 second_roll = call_GetRNGSecondary_rng_pickRandomRecordSetB_8131D80();
    slots[SLOT_SECOND_TABLE] = off_8131E0C[(second_roll & SIXTEEN_ENTRY_TABLE_MASK)];

    u32 third_roll = call_GetRNGSecondary_rng_pickRandomRecordSetB_8131D80();
    slots[SLOT_THIRD_TABLE] = off_8131E50[(third_roll & EIGHT_ENTRY_TABLE_MASK)];

    gather_rows();
}

/* rng_pickRandomRecordSetB_8131D80: no inputs and no results. */
Next rng_pickRandomRecordSetB_8131D80(void) {
    pick_random_record_set_b();
    RETURN_TO_CALLER();
}

/* ── e_linkFillThreeRandomRows_8131E70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8131E70(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

RngStepResult advance_secondary_rng_GetRNGSecondary(void);
/* generated wrapper: GetRNGSecondary calls its typed function advance_secondary_rng_GetRNGSecondary directly (C values, no guest registers) */
static inline u32 call_GetRNGSecondary_sub_8131E70(void) {
    return advance_secondary_rng_GetRNGSecondary().new_seed;
}

enum {
    ROW_COUNT = 3,
    ROW_HALFWORDS = 10,
    FILL_BYTES = ROW_COUNT * ROW_HALFWORDS * sizeof(u16),
    ROW_TABLE_SLOTS = 16, /* row slots wrap past this */
    ROW_SLOT_MASK = ROW_TABLE_SLOTS - 1
};

/* Clears the row buffer, then copies three rows of halfwords into it.
 * Each row comes from a table of row pointers, starting at a random
 * slot and wrapping within the table. */
FillRowsResult fill_random_rows(void) {
    FillRowsResult res;
    /* the table's words are the addresses of the halfword rows */
    u16 *const *row_table = (u16 *const *)dword_202522C;
    u16 *dst = (u16 *)unk_20251A0;
    u32 start_slot;
    u32 copied = 0;
    u32 row;
    u32 slot;
    const u16 *src = NULL;
    u32 i;
    u32 last = 0;

    call_ZeroFillByWord_sub_8131E70(A_unk_20251A0, FILL_BYTES);
    start_slot = call_GetRNGSecondary_sub_8131E70() & ROW_SLOT_MASK;

    for (row = 0; row < ROW_COUNT; row++) {
        slot = row + start_slot;
        if (slot >= ROW_TABLE_SLOTS) {
            slot -= ROW_TABLE_SLOTS;
        }

        src = row_table[slot];
        for (i = 0; i < ROW_HALFWORDS; i++) {
            last = src[i];
            dst[copied] = last;
            copied++;
        }
    }

    res.last_row_src = (uintptr_t)src;
    res.last_halfword = last;
    res.inner_end = i * sizeof(u16);
    res.bytes_written = copied * sizeof(u16);
    return res;
}

/* e_linkFillThreeRandomRows_8131E70(): fills the buffer. */
Next e_linkFillThreeRandomRows_8131E70(void) {
    FillRowsResult res = fill_random_rows();
    RETURN_TO_CALLER();
}

/* ── copyThreeRecordsToBuffer_20251A0_8131EB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8131EB0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    RECORD_COUNT = 3,
    RECORD_HALFWORDS = 10,
    RECORD_BUFFER_SIZE = RECORD_COUNT * RECORD_HALFWORDS * sizeof(u16),
};

/* Clear the record buffer at unk_20251A0, then copy the three records named by the
 * pointer table at dword_202522C into it, back to back. */

GatherResult gather_rows(void) {
    u16 *buffer = (u16 *)unk_20251A0;
    /* The table's entries are the addresses of the records, each a run of halfwords. */
    const u16 **records = (const u16 **)dword_202522C;
    u32 copied = 0;
    u32 halfword = 0;
    u32 column = 0;

    call_ZeroFillByWord_sub_8131EB0(A_unk_20251A0, RECORD_BUFFER_SIZE);

    for (u32 record = 0; record < RECORD_COUNT; record++) {
        const u16 *source = records[record];

        for (column = 0; column < RECORD_HALFWORDS; column++) {
            halfword = source[column];
            buffer[copied] = halfword;
            copied++;
        }
    }

    GatherResult result;
    result.last_row_ptr = dword_202522C[RECORD_COUNT - 1];
    result.last_halfword = halfword;
    result.last_column_off = column * sizeof(u16);
    result.bytes_written = copied * sizeof(u16);
    return result;
}

/* copyThreeRecordsToBuffer_20251A0_8131EB0: no arguments. */
Next copyThreeRecordsToBuffer_20251A0_8131EB0(void) {
    GatherResult g = gather_rows();
    RETURN_TO_CALLER();
}

/* ── t3_remapIdsViaLookupTable ── */
enum {
    ID_REMAP_COUNT = 4, /* old/new ID pairs in the lookup tables */
    ID_LIST_LENGTH = 30 /* IDs in the list being remapped */
};

/* Maps one 16-bit ID through the lookup table: if it matches an entry of the
 * key table at byte_8131BF4, returns the paired entry from byte_8131BFC,
 * otherwise returns the ID unchanged. */
static u16 remap_one_id(u16 id) {
    for (u32 i = 0; i < ID_REMAP_COUNT; i++) {
        if (id == byte_8131BF4[i]) {
            return byte_8131BFC[i];
        }
    }
    return id;
}

/* Copies the 30-entry ID list at unk_202527C to unk_20251A0, remapping each ID. */
void t3_remap_ids_via_lookup_table(void) {
    /* the destination is written one halfword ID at a time */
    u16 *remapped_ids = (u16 *)unk_20251A0;

    for (u32 i = 0; i < ID_LIST_LENGTH; i++) {
        u16 id = unk_202527C[i];
        remapped_ids[i] = remap_one_id(id);
    }
}

/* t3_remapIdsViaLookupTable: no register outputs or flags. */
Next t3_remapIdsViaLookupTable(void) {
    t3_remap_ids_via_lookup_table();
    RETURN_TO_CALLER();
}

/* ── linkScene_dispatchStateHandler_8131F20 ── */
/* Calls one link-scene state handler through the table at A_off_8131F34.
 * The handler gets r1 = state offset and r5 = scene object. */
static void call_link_scene_state_handler(
    u32 handlerAddr, u32 stateOffset,
    u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R1 = stateOffset;
    R5 = obj;
    GUEST_CALL_ADDR(handlerAddr);
}

/* Looks up the handler for the scene's current state (halfword at obj+0x24)
 * and runs it. Index 0 is startLinkSceneSetup, index 4 is eStruct200BC30_dispatchByFirstByte. */
static void dispatch_link_scene_state(Rec_dispatch_link_scene_state_obj *obj) {
    u32 stateOffset = obj->unk_24;
    u32 handlerAddr = off_8131F34[stateOffset / sizeof(*off_8131F34)];
    call_link_scene_state_handler(handlerAddr, stateOffset, (u32)(uintptr_t)obj);
}

/* linkScene_dispatchStateHandler_8131F20: 08131F20-08131F3C THUMB.
 * inputs: r5 = scene object; outputs: none. */
Next linkScene_dispatchStateHandler_8131F20(void) {
    dispatch_link_scene_state(G(Rec_dispatch_link_scene_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── startLinkSceneSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    bool z;
} call_IsScreenFadeActive_result_startLinkSceneSetup;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_startLinkSceneSetup call_IsScreenFadeActive_startLinkSceneSetup(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_startLinkSceneSetup){result, (u32)result == (u32)1};
}

void set_byte_200BC57(u8 value);
/* generated wrapper: link_setS200BC50Byte7_813D90C calls its typed function set_byte_200BC57 directly (C values, no guest registers) */
static inline void call_sub_813D90C_startLinkSceneSetup(u32 value) {
    set_byte_200BC57((u8)value);
}

void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3);
/* generated wrapper: link_initStateFromRecord_803DCE8 calls its typed function camera_init_sub_803DCE8 directly (C values, no guest registers) */
static inline void call_sub_803DCE8_startLinkSceneSetup(u32 ptr, u32 layout_ix, u32 r2, u32 r3) {
    camera_init_sub_803DCE8(ptr, layout_ix, r2, r3);
}

void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E);
/* generated wrapper: setLinkStateFields_803DCD8 calls its typed function store_link_state_fields directly (C values, no guest registers) */
static inline void call_setLinkStateFields_803DCD8_startLinkSceneSetup(u32 word_1C, u32 half_0A, u32 half_0E) {
    store_link_state_fields(word_1C, (u16)half_0A, (u16)half_0E);
}

void run_class_dispatch(SubMenu *menu);

void zero_fill_after_setup(void);
/* generated wrapper: link_clearBuffer_803EF60 calls its typed function zero_fill_after_setup directly (C values, no guest registers) */
static inline void call_sub_803EF60_startLinkSceneSetup(void) {
    zero_fill_after_setup();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_startLinkSceneSetup(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

/* startLinkSceneSetup: 08131F3C-08131F80 THUMB, bn6f asm36.s:4035. Starts the link battle scene: if no
 * screen fade is running, sets up link state and the scene's screen fade, then
 * marks the object as being in scene step 4. */

enum {
    LINK_STATE_CLEAR_BYTES = 0xC,  /* bytes zero-filled at each of the link record's two buffers */
    LINK_STATE_LAYOUT_RECORD = 3,  /* record of the link state layout table */
    LINK_STATE_INIT_PARAM = 2,     /* third argument of the link state setup for this scene */
    LINK_STATE_TAG = 0x42523545,   /* magic written to the link state block */
    LINK_STATE_FLAGS = 0x2000,     /* flags written to the link state block */
    LINK_SCENE_FADE_TYPE = 8,      /* screen fade type of this scene */
    LINK_SCENE_FADE_STEP = 0x10,   /* screen fade step per update */
    LINK_SCENE_STEP_SETUP_DONE = 4 /* scene step stored once setup is finished */
};

static void start_link_scene_setup(SubMenu *link_obj) {
    call_IsScreenFadeActive_result_startLinkSceneSetup fade = call_IsScreenFadeActive_startLinkSceneSetup();

    if (fade.z) {
        return;
    }

    call_sub_813D90C_startLinkSceneSetup(1);
    call_sub_803DCE8_startLinkSceneSetup(LINK_STATE_CLEAR_BYTES, LINK_STATE_LAYOUT_RECORD, LINK_STATE_INIT_PARAM, 0);
    call_setLinkStateFields_803DCD8_startLinkSceneSetup(LINK_STATE_TAG, LINK_STATE_FLAGS, 0);

    /* Run the object's method for its current state. */
    run_class_dispatch(link_obj);

    call_sub_803EF60_startLinkSceneSetup();
    call_SetScreenFade_startLinkSceneSetup(LINK_SCENE_FADE_TYPE, LINK_SCENE_FADE_STEP);

    /* Mark the object as having finished setup. */
    link_obj->CursorB = LINK_SCENE_STEP_SETUP_DONE;
}

Next startLinkSceneSetup(void) {
    start_link_scene_setup(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_dispatchByFirstByte ── */
JumpOffsetResult read_jump_offset00(void);
void dispatch_submenu_state(Rec_dispatch_submenu_state_object *object);

enum { LINK_MENU_OFFSET_SUBMENU = 8 /* the only entry of byte_8131F94 that is no null pointer */ };

/* Run the link scene's submenu when the eStruct200BC30 record asks for it. */
static void run_link_scene_submenu(Rec_dispatch_submenu_state_object *object) {
    if (read_jump_offset00().offset_byte == LINK_MENU_OFFSET_SUBMENU) {
        dispatch_submenu_state(object);
    }
}

/* eStruct200BC30_dispatchByFirstByte(r5 = submenu) */
Next eStruct200BC30_dispatchByFirstByte(void) {
    u32 saved_r7 = R7;
    run_link_scene_submenu(G(Rec_dispatch_submenu_state_object, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchStateHandler ── */
/* submenu state dispatch: 08131FA0-08131FC4 THUMB, bn6f asm36.s:4092.
 * Runs the handler for the submenu's current state. The state byte is a byte offset
 * into the four-entry handler table. */

enum { STEP_SETUP_SCENE = 0, STEP_TICK_E290 = 4, STEP_LINK_MENU = 8, STEP_LINK_RESULT = 12 };

void setup_e5rb_scene_after_fade(SubMenu *submenu);
void tick_subsystem_E290(void);
void step_link_submenu(SubMenu *menu);
void handle_link_result(void);

/* Runs the handler selected by the submenu's jump offset. */
static void run_submenu_state(SubMenu *submenu) {
    switch (submenu->JumpOffset03) {
    case STEP_SETUP_SCENE:
        setup_e5rb_scene_after_fade(submenu);
        break;
    case STEP_TICK_E290:
        tick_subsystem_E290();
        break;
    case STEP_LINK_MENU:
        step_link_submenu(submenu);
        break;
    case STEP_LINK_RESULT:
        handle_link_result();
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* Runs the object's current submenu state. */
void dispatch_submenu_state(Rec_dispatch_submenu_state_object *object) {
    run_submenu_state((SubMenu *)object);
}

Next submenu_dispatchStateHandler(void) {
    u32 saved_r7 = R7;
    u32 return_addr = LR; /* the original pushes lr on entry and pops it back to pc */
    run_submenu_state(G(SubMenu, R5));
    LR = return_addr;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_setupE5rbSceneAfterFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
    bool c;
    bool v;
} call_IsScreenFadeActive_result_e_setupE5rbSceneAfterFade;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_e_setupE5rbSceneAfterFade
call_IsScreenFadeActive_e_setupE5rbSceneAfterFade(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_e_setupE5rbSceneAfterFade){
        result, 1, (u32)result == (u32)1, (u32)result >= (u32)1,
        ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0};
}

void set_byte_200BC57(u8 value);
/* generated wrapper: link_setS200BC50Byte7_813D90C calls its typed function set_byte_200BC57 directly (C values, no guest registers) */
static inline void call_sub_813D90C(u32 value) {
    set_byte_200BC57((u8)value);
}

void init_link_hardware(void);
/* generated wrapper: rfu_initLinkSession_8147F98 calls its typed function init_link_hardware directly (C values, no guest registers) */
static inline void call_sub_8147F98(void) {
    init_link_hardware();
}

void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3);
/* generated wrapper: link_initStateFromRecord_803DCE8 calls its typed function camera_init_sub_803DCE8 directly (C values, no guest registers) */
static inline void call_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3) {
    camera_init_sub_803DCE8(ptr, layout_ix, r2, r3);
}

void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E);
/* generated wrapper: setLinkStateFields_803DCD8 calls its typed function store_link_state_fields directly (C values, no guest registers) */
static inline void call_setLinkStateFields_803DCD8(u32 word_1C, u32 half_0A, u32 half_0E) {
    store_link_state_fields(word_1C, (u16)half_0A, (u16)half_0E);
}

void run_class_dispatch(SubMenu *menu);

void zero_fill_after_setup(void);
/* generated wrapper: link_clearBuffer_803EF60 calls its typed function zero_fill_after_setup directly (C values, no guest registers) */
static inline void call_sub_803EF60(void) {
    zero_fill_after_setup();
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags(u32 mask) {
    rfu_or_flags(mask);
}

InitSaveStateResult init_save_state_block(u32 entry_value);
/* generated wrapper: initSaveStateBlock_8048F9C calls its typed function init_save_state_block directly (C values, no guest registers) */
static inline void call_initSaveStateBlock_8048F9C(u32 entry_value) {
    init_save_state_block(entry_value);
}

enum {
    LINK_RECORD_CLEAR_BYTES = 0xC, /* bytes zero-filled at each of the link record's two buffers */
    E5RB_LINK_RECORD_INDEX = 3,    /* link state record used by this scene */
    E5RB_LINK_INIT_SETTING = 2,    /* third setting of the link state initialisation */
    E5RB_LINK_TAG = 0x42523545,    /* the characters 'E5RB' */
    E5RB_LINK_FIELD_0A = 0x2000,   /* halfword stored in the link state with the tag */
    PHASE_AFTER_SCENE_SETUP = 4,
    MAIN_JUMPTABLE_E5RB_SCENE = 0x28
};

/* Waits for the screen fade to finish, then sets up the link session for the E5RB scene, moves the
 * submenu to its next phase and switches the main jumptable to the scene. */
void setup_e5rb_scene_after_fade(SubMenu *submenu) {
    call_IsScreenFadeActive_result_e_setupE5rbSceneAfterFade fade = call_IsScreenFadeActive_e_setupE5rbSceneAfterFade();
    if (fade.z) {
        /* Fade still running. */
        return;
    }

    call_sub_813D90C(1);
    call_sub_8147F98();
    call_sub_803DCE8(LINK_RECORD_CLEAR_BYTES, E5RB_LINK_RECORD_INDEX, E5RB_LINK_INIT_SETTING, 0);
    call_setLinkStateFields_803DCD8(E5RB_LINK_TAG, E5RB_LINK_FIELD_0A, 0);

    run_class_dispatch(submenu);
    call_sub_803EF60();

    submenu->JumpOffset03 = PHASE_AFTER_SCENE_SETUP;
    submenu->SubStateOffset = 0;
    call_rfu_orFlags(1);

    call_initSaveStateBlock_8048F9C(0);

    /* Replaces the jumptable index that the save state setup has just written. */
    *eToolkit.MainJumptableIndexPtr = MAIN_JUMPTABLE_E5RB_SCENE;
}

Next e_setupE5rbSceneAfterFade(void) {
    setup_e5rb_scene_after_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── t4_tickSubsystemE290 ── */
void step_screen_E290(void);

/* Tick the subsystem whose state block is eS200A290. */
void tick_subsystem_E290(void) {
    step_screen_E290();
}

/* t4_tickSubsystemE290: call cb_8048FD4 on eS200A290, then return. */
Next t4_tickSubsystemE290(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    tick_subsystem_E290();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_step ── */
LinkStateResult step_link_state(void);
FlagByteRead read_eS200BC50_flag_byte(void);
LinkCommandChange end_rfu_link_state(void);
void rfu_tick_connection_state(void);
void cancel_or_jack_in_start(SubMenu *menu, u32 *inputStatus, u32 *rfuState);
void update_jack_in_menu(SubMenu *menu, u32 passedThrough1, u32 passedThrough2);
void init_or_restart_session(SubMenu *r5, u32 r8, u32 r9);
void update_object_state(Rec_update_object_state_obj *obj);

/* SubMenu.SubStateOffset in the link menu: a byte offset into off_8132070. */
enum {
    LINK_MENU_STATE_START = 0,
    LINK_MENU_STATE_CHOOSE = 4,
    LINK_MENU_STATE_SESSION = 8,
    LINK_MENU_STATE_LEAVE = 0xC,
    LINK_MENU_STATE_NO_LINK = 0x10, /* behind the end of the table */
};

enum { LINK_REQUEST_END = 1 };

/* Step the link, then the link menu's own state. */
void step_link_submenu(SubMenu *menu) {
    LinkStateResult link = step_link_state();
    if (link.busy == 0) {
        if (link.request == LINK_REQUEST_END) {
            end_rfu_link_state();
        } else if (read_eS200BC50_flag_byte().value == 0) {
            menu->SubStateOffset = LINK_MENU_STATE_NO_LINK;
        }
    }
    rfu_tick_connection_state();

    u32 pressed = 0;
    u32 wireless_state = 0;
    switch (menu->SubStateOffset) {
    case LINK_MENU_STATE_START:
        cancel_or_jack_in_start(menu, &pressed, &wireless_state);
        break;
    case LINK_MENU_STATE_CHOOSE:
        update_jack_in_menu(menu, 0, 0);
        break;
    case LINK_MENU_STATE_SESSION:
        init_or_restart_session(menu, 0, 0);
        break;
    case LINK_MENU_STATE_LEAVE:
        update_object_state((Rec_update_object_state_obj *)menu);
        break;
    default:
        /* LINK_MENU_STATE_NO_LINK: the original reads its handler from the code behind the table */
        break;
    }
}

Next submenu_step(void) {
    u32 caller_r4 = R4, caller_r5 = R5, caller_r6 = R6, caller_r7 = R7, caller_r8 = R8, caller_r9 = R9;
    step_link_submenu(&sSubmenu);
    R4 = caller_r4, R5 = caller_r5, R6 = caller_r6, R7 = caller_r7;
    R8 = caller_r8, R9 = caller_r9;
    RETURN_TO_CALLER();
}

/* ── linkMenu_stepCancelOrJackInStart_8132080 ── */
void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded(void) {
    set_rfu_state_ended();
}

u32 read_pressed_buttons(void);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 read_jack_in_flag(void);

enum {
    MENU_STATE_JACK_IN = 4,   /* link menu state: start jack-in */
    MENU_STATE_CANCEL = 0xC,  /* link menu state: link cancelled */
    RFU_STATUS_LINK_READY = 2 /* wireless status bit needed before jack-in */
};

/* Result of one step of the link menu. */

/* Link menu step: B cancels the link. Otherwise, if the link is ready and the
 * jack-in flag is set, start jack-in.
 * inputStatus receives the pressed buttons, then the wireless status word once it
 * has been tested; rfuState receives the wireless state from that test. Ending the
 * link session may replace both, so neither is written after it. */
void cancel_or_jack_in_start(SubMenu *menu, u32 *inputStatus, u32 *rfuState) {
    u32 pressed = read_pressed_buttons();
    *inputStatus = pressed;

    /* B pressed: end the link session and move the menu to the cancel state */
    if ((JOYPAD_B & pressed) != 0) {
        call_rfu_setStateEnded();
        menu->SubStateOffset = MENU_STATE_CANCEL;
        return;
    }

    /* B not pressed: continue only if the link status flag is set */
    u32 status, state;
    u32 matched = test_rfu_status_flags(RFU_STATUS_LINK_READY, &status, &state);
    *inputStatus = status;
    *rfuState = state;
    if (matched == 0) {
        return;
    }

    /* Jack-in must be flagged on the overworld side */
    u32 jackInFlag = read_jack_in_flag();
    if (jackInFlag == 0) {
        return;
    }

    /* Start jack-in with the yes/no cursor reset */
    menu->SubStateOffset = MENU_STATE_JACK_IN;
    menu->YesNoCursor = 0;
}

Next linkMenu_stepCancelOrJackInStart_8132080(void) {
    cancel_or_jack_in_start(G(SubMenu, R5), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── submenu_moveCursorOrSetStateByGlobalState_81320AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_sub_81320AC(void) {
    return read_jack_in_flag();
}

u32 get_global_state(u32 *state_base);
typedef struct {
    u32 state;
    u32 stateBase;
} call_get_globalState_result;
/* generated wrapper: get_globalState calls its typed function get_global_state directly (C values, no guest registers) */
static inline call_get_globalState_result call_get_globalState(void) {
    u32 state_base;
    u32 result = get_global_state(&state_base);
    return (call_get_globalState_result){result, state_base};
}

CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
typedef struct {
    u32 index;
    u32 limit;
    u32 options;
    u32 optionCount;
    u32 menuAddress;
} call_menu_moveCursorUpDown_811FA22_result_sub_81320AC;
/* generated wrapper: menu_moveCursorUpDown_811FA22 calls its typed function move_cursor_up_down directly (C values, no guest registers) */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_81320AC call_menu_moveCursorUpDown_811FA22_sub_81320AC(
    u32 keys, u32 count, u32 options, u32 index, u32 r4, u32 r5, u32 unused_r6, u32 unused_r7) {
    CursorMove result = move_cursor_up_down(keys, count, options, index);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_81320AC){result.index, result.item_count,
                                                                   result.wrap_or_sound, r4, r5};
}

enum {
    /* global states that override the cursor handling */
    GLOBAL_STATE_FIRST_OVERRIDE = 4,
    GLOBAL_STATE_SECOND_OVERRIDE = 8,

    /* values of the jack-in menu's state */
    MENU_STATE_CLOSED = 0x00,
    MENU_STATE_FIRST_OVERRIDE = 0x08,
    MENU_STATE_SECOND_OVERRIDE = 0x0C
};

/* Update the jack-in menu: close it if the jack-in flag is clear, switch menu
 * state for the two overriding global states, otherwise move the cursor up/down.
 * The entry values are passed in because some paths leave them unchanged. */
void update_jack_in_menu(SubMenu *menu, u32 passedThrough1, u32 passedThrough2) {
    u32 optionCount = call_ow_checkJackInFlag_sub_81320AC();
    u32 loopEnd = optionCount;
    u32 spins;

    if (optionCount == 0) {
        menu->SubStateOffset = MENU_STATE_CLOSED;
        return; /* value 0 */
    }

    call_get_globalState_result global = call_get_globalState();

    if (global.state == GLOBAL_STATE_FIRST_OVERRIDE) {
        menu->SubStateOffset = MENU_STATE_FIRST_OVERRIDE;
    } else {
        global = call_get_globalState();

        if (global.state == GLOBAL_STATE_SECOND_OVERRIDE) {
            menu->SubStateOffset = MENU_STATE_SECOND_OVERRIDE;
            return;
        }

        u32 pressed = eToolkit.JoypadPtr->Pressed;
        u32 oldCursor = menu->YesNoCursor;
        call_menu_moveCursorUpDown_811FA22_result_sub_81320AC moved = call_menu_moveCursorUpDown_811FA22_sub_81320AC(
            pressed, optionCount, 1, oldCursor, optionCount, (uintptr_t)menu, passedThrough1, passedThrough2);
        if (moved.index != oldCursor) {
            menu->YesNoCursor = moved.index;
        }

        loopEnd = moved.optionCount;
    }

    /* Empty count-up loop in the original; only its final compare is visible. */
    spins = 0;
    do {
        spins++;
    } while (spins < loopEnd);

    /* flags of (spins - loopEnd); loopEnd is nonzero here */
}

/* submenu_moveCursorOrSetStateByGlobalState_81320AC(r5 = menu state) */
Next submenu_moveCursorOrSetStateByGlobalState_81320AC(void) {
    update_jack_in_menu(G(SubMenu, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── rfu_initOrRestartSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_rfu_initOrRestartSession(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

u32 rfu_cancel_pressed(void);
/* generated wrapper: rfu_checkLinkCancelPressed_803C330 calls its typed function rfu_cancel_pressed directly (C values, no guest registers) */
static inline bool call_rfu_checkLinkCancelPressed_803C330_rfu_initOrRestartSession(void) {
    u32 result = rfu_cancel_pressed();
    return result == 0;
}

void rfu_set_flag_08(void);
/* generated wrapper: rfu_setFlag8_803C2A0 calls its typed function rfu_set_flag_08 directly (C values, no guest registers) */
static inline void call_sub_803C2A0_rfu_initOrRestartSession(void) {
    rfu_set_flag_08();
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_initOrRestartSession(u32 mask) {
    rfu_or_flags(mask);
}

void mode_dispatch(void);
/* generated wrapper: link_dispatchModeHandlerByByte_803EA78 calls its typed function mode_dispatch directly (C values, no guest registers) */
static inline void call_link_dispatchModeHandlerByByte_803EA78(void) {
    mode_dispatch();
}

u32 submenu_reset_state(SubMenu *submenu);
/* generated wrapper: submenu_resetState calls its typed function submenu_reset_state directly (C values, no guest registers) */
static inline void call_submenu_resetState(SubMenu *submenu) {
    submenu_reset_state(submenu);
}

u8 rfu_should_restart_wireless_link(void);
/* generated wrapper: rfu_shouldRestartWirelessLink calls its typed function rfu_should_restart_wireless_link directly (C values, no guest registers) */
static inline u32 call_rfu_shouldRestartWirelessLink(void) {
    return rfu_should_restart_wireless_link();
}

void init_rfu_comm_state(void);
/* generated wrapper: rfu_initCommStateCall calls its typed function init_rfu_comm_state directly (C values, no guest registers) */
static inline void call_rfu_initCommStateCall_rfu_initOrRestartSession(void) {
    init_rfu_comm_state();
}

u32 init_wireless_session(u32 entry_r8, u32 entry_r9);
/* generated wrapper: rfu_initWirelessSession calls its typed function init_wireless_session directly (C values, no guest registers) */
static inline void call_rfu_initWirelessSession(u32 r8, u32 r9) {
    init_wireless_session(r8, r9);
}

typedef struct {
    u32 r0, r1;
} call_sub_813D5D0_result;
/* register form: generated wrapper: sub_813D5D0 has no typed C interface yet */
static inline call_sub_813D5D0_result call_sub_813D5D0(void) {
    GUEST_CALL(sub_813D5D0);
    return (call_sub_813D5D0_result){R0, R1};
}

u32 get_rfu_global_state_ptr(void);
/* generated wrapper: getRfuGlobalStatePtr calls its typed function get_rfu_global_state_ptr directly (C values, no guest registers) */
static inline void call_getRfuGlobalStatePtr(void) {
    get_rfu_global_state_ptr();
}

u32 unk_2010150_address(void);
/* generated wrapper: sub_81469E8 calls its typed function unk_2010150_address directly (C values, no guest registers) */
static inline u32 call_sub_81469E8(void) {
    return unk_2010150_address();
}

#define SESSION_STATE_RESTART 0xC

void init_or_restart_session(SubMenu *r5, u32 r8, u32 r9) {
    /* Status flag 0x8 set: go straight to the restart state. */
    if (!call_rfu_testStatusFlags_rfu_initOrRestartSession(0x8)) {
        r5->SubStateOffset = SESSION_STATE_RESTART;
    } else if (!call_rfu_checkLinkCancelPressed_803C330_rfu_initOrRestartSession()) {
        /* Link cancel was pressed: clean up, request flag 0x20, then restart. */
        call_sub_803C2A0_rfu_initOrRestartSession();
        call_rfu_orFlags_rfu_initOrRestartSession(0x20);
        r5->SubStateOffset = SESSION_STATE_RESTART;
    } else if (!call_rfu_testStatusFlags_rfu_initOrRestartSession(0x10)) {
        /* Flag 0x10 set: reset the mode and start a new session. */
        call_link_dispatchModeHandlerByByte_803EA78();
        call_submenu_resetState(r5);
        r5->JumpOffset03 = SESSION_STATE_RESTART;
        if (call_rfu_shouldRestartWirelessLink() != 0) {
            call_rfu_initWirelessSession(r8, r9);
        } else {
            call_rfu_initCommStateCall_rfu_initOrRestartSession();
        }
    }

    /* Spin until the counter from sub_813D5D0 reaches 1 (signed). */
    u32 spin = call_sub_813D5D0().r0;
    do {
        spin++;
    } while ((s32)spin < 1);

    call_getRfuGlobalStatePtr();
    call_sub_81469E8();
}

Next rfu_initOrRestartSession(void) {
    init_or_restart_session(G(SubMenu, R5), R8, R9);
    RETURN_TO_CALLER();
}

/* ── submenu_setState8FromByteTables_8132168 ── */
FlagByteRead read_eS200BC50_flag_byte(void);
TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
u32 lookup_table_byte_sub_81325E4(u32 index);

enum {
    SUBMENU_NEXT_STATE = 8,    /* state the submenu advances to */
    SUBMENU_INITIAL_UNK_03 = 4 /* starting value of the byte at 0x03 */
};

/* Unless the eS200BC50 flag byte is set, advance the submenu to its next state
 * and look up the byte at 0x02 from one of two tables, chosen by the mode. */
void update_object_state(Rec_update_object_state_obj *obj) {
    FlagByteRead flag = read_eS200BC50_flag_byte();

    if (flag.value != 0) {
        /* Flag set: write nothing and hand back the flag byte. */
        return;
    }

    obj->unk_01 = SUBMENU_NEXT_STATE;

    u32 mode = obj->unk_0E;
    if (mode == 0) {
        /* Mode 0: look up by the byte at 0x12. */
        TableLookup_sub_81325F4 lookup = lookup_table_byte_sub_81325F4(obj->unk_12);
        obj->unk_02 = lookup.value;
    } else {
        /* Other modes: the mode byte itself is the index. */
        obj->unk_02 = lookup_table_byte_sub_81325E4(mode);
    }
    obj->unk_03 = SUBMENU_INITIAL_UNK_03;
}

Next submenu_setState8FromByteTables_8132168(void) {
    update_object_state(G(Rec_update_object_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_linkResultHandler ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 dispatch_menu_state(SubMenu *menu);
TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);

RollResult roll_table_entry(u32 index);
typedef struct {
    u32 element;
    u32 bias;
} call_battle_pickElementAndBias_81209DC_result;
/* generated wrapper: battle_pickElementAndBias_81209DC calls its typed function roll_table_entry directly (C values, no guest registers) */
static inline call_battle_pickElementAndBias_81209DC_result call_battle_pickElementAndBias_81209DC(u32 index) {
    RollResult result = roll_table_entry(index);
    return (call_battle_pickElementAndBias_81209DC_result){result.element, result.bias};
}

/* submenu_linkResultHandler: 08132194-08132280 THUMB, bn6f asm36.s:4377 */

enum {
    RECORD_COUNT_submenu_linkResultHandler = 2,
    MATCH_SCORE_START = 8, /* halved per record, and again when its link mode id matches ours */
    STEP_LINK_ENDED = 0x34,
    STEP_BOTH_MATCHED = 0x14,
    STEP_ONE_MATCHED = 0x38,
    SUBSTEP_NO_ROLL = 4,
    TEXT_PARAM_ONE_MATCHED = 2,
    SCRIPT_BOTH_MATCHED = 0x1E,
    SCRIPT_ONE_MATCHED = 0x1F,
    SEND_STATE_ONE_MATCHED = 0x10,
    LINK_MODE_ONE_MATCHED = 0x2000,
    MENU_RESULT_ROLL_FIRST = 0x18,
    MENU_RESULT_ROLL_SECOND = 0x1C,
    ROW_VALUE_FIRST_POOL = 0x14, /* a row with this table value rolls from pool 0, any other from pool 1 */
    BIAS_SHIFT = 8
};

/* Compare the peers' link records with our link state, then pick the next menu step and its network text. */
void handle_link_result(void) {
    SubMenu *submenu = &sSubmenu;

    submenu->TextParam = 0;
    u32 status = link_dispatch_mode_handler().status;
    if (status == LINK_FRAME_FAILED) {
        submenu->JumpOffset01 = STEP_LINK_ENDED;
        submenu->JumpOffset02 = 0;
        submenu->JumpOffset03 = 0;
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }

    submenu->TextParam = 1;
    u32 frame_flags = 1;
    if (!(frame_flags & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        submenu->CursorBPrev = 0;
        outgoing->State = 0;
    }
    if (frame_flags & LINK_FRAME_SKIP_CHECK) {
        return;
    }

    const LinkState *own_state = eLinkState_address();
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), submenu, &counter);
    if (records == NULL) {
        return;
    }

    /* Both records must carry our link word; each matching link mode id lowers the score further. */
    u32 score = MATCH_SCORE_START;
    for (u32 i = 0; i < RECORD_COUNT_submenu_linkResultHandler; i++) {
        if (records[i].unk_04 != own_state->Unk_1c) {
            return;
        }
        score >>= 1;
        if (records[i].LinkModeId == own_state->LinkModeId) {
            score >>= 1;
        }
    }

    if (score != 0) {
        if (score > 1) {
            return; /* neither link mode id matches */
        }

        /* Only one link mode id matches. */
        submenu->TextParam = TEXT_PARAM_ONE_MATCHED;
        run_chatbox_script_for_state(SCRIPT_ONE_MATCHED, frame_flags);
        submenu->JumpOffset01 = STEP_ONE_MATCHED;
        submenu->JumpOffset02 = 0;
        submenu->CursorBPrev = SEND_STATE_ONE_MATCHED;
        eLinkState_address()->LinkModeId = LINK_MODE_ONE_MATCHED;
        return;
    }

    /* Both link mode ids match: open the next menu state. */
    submenu->JumpOffset01 = STEP_BOTH_MATCHED;
    submenu->JumpOffset02 = 0;
    submenu->ExitFlags = 0;
    u32 menu_result = dispatch_menu_state(submenu);

    u32 script_context = frame_flags;
    if (menu_result == MENU_RESULT_ROLL_FIRST || menu_result == MENU_RESULT_ROLL_SECOND) {
        /* Roll the element and bias for the result text. */
        script_context = 0;
        if (lookup_table_byte_sub_81325F4(submenu->RowIndex).value != ROW_VALUE_FIRST_POOL) {
            script_context = 1;
        }
        call_battle_pickElementAndBias_81209DC_result pick = call_battle_pickElementAndBias_81209DC(script_context);
        submenu->ListRow = pick.element | (pick.bias << BIAS_SHIFT);
    } else {
        submenu->JumpOffset02 = SUBSTEP_NO_ROLL;
    }
    submenu->JumpOffset03 = 0;
    run_chatbox_script_for_state(SCRIPT_BOTH_MATCHED, script_context);
}

/* submenu_linkResultHandler: r4 to r7 end as they were. */
Next submenu_linkResultHandler(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    handle_link_result();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C_on_eTextScript201BA20 ── */
u32 run_script_from_top(u32 archive, u32 script_index);

/* Run script `script_idx` of the eTextScript201BA20 archive from the top.
 * The callers' script context and object are not arguments of the script runner.
 * Returns script_from_top, from run_script_from_top(). */
u32 run_chatbox_text_script(u32 script_idx) {
    return run_script_from_top(A_eTextScript201BA20, script_idx);
}

/* chatbox_runScript_803FD9C_on_eTextScript201BA20(r0 = script index, r4 = script context, r5 = object) */
Next chatbox_runScript_803FD9C_on_eTextScript201BA20(void) {
    R3 = run_chatbox_text_script(R0);
    RETURN_TO_CALLER();
}

/* ── menu_dispatchStateHandler ── */
u32 lookup_menu_state_entry(const u8 *menu);
TableLookup_menu_lookupStateTableByte_81322C8 lookup_table_byte(SubMenu *object);
TableLookupResult lookup_table_byte_sub_81322D8(const BattleObject *object, const u8 *table);

/* Selectors of jt_81322AC (an index; the ROM words, in order: 0x081322b9, 0x081322c9, 0x081322d9). */
enum {
    RUN_MENU_LOOKUP_STATE_TABLE_ENTRY = 0,
    RUN_MENU_LOOKUP_STATE_TABLE_BYTE = 1,
    RUN_MENU_LOOKUP_SUB_INDEX_TABLE_BYTE = 2,
};

/* Look up the table entry for the current palette step of the menu. */
u32 dispatch_menu_state(SubMenu *menu) {
    switch (menu->PaletteStep) {
    case RUN_MENU_LOOKUP_STATE_TABLE_ENTRY:
        return lookup_menu_state_entry((u8 *)menu);
    case RUN_MENU_LOOKUP_STATE_TABLE_BYTE:
        return lookup_table_byte(menu).value;
    case RUN_MENU_LOOKUP_SUB_INDEX_TABLE_BYTE:
        return lookup_table_byte_sub_81322D8((BattleObject *)menu, (const u8 *)(uintptr_t)A_byte_81322E4).entry;
    default: /* past the handler table */
        break;
    }
    return 0;
}

/* menu_dispatchStateHandler(r5 = menu) */
Next menu_dispatchStateHandler(void) {
    u32 saved_r5 = R5;
    R0 = dispatch_menu_state(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── menu_lookupStateTableEntry_81322B8 ── */
enum { MENU_STATE_INDEX_OFFSET = 0x12 };

u32 lookup_menu_state_entry(const u8 *menu) {
    u8 stateIndex = menu[MENU_STATE_INDEX_OFFSET];
    return byte_81322C4[stateIndex];
}

Next menu_lookupStateTableEntry_81322B8(void) {
    R0 = lookup_menu_state_entry(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── menu_lookupStateTableByte_81322C8 ── */

TableLookup_menu_lookupStateTableByte_81322C8 lookup_table_byte(SubMenu *object) {
    TableLookup_menu_lookupStateTableByte_81322C8 result;
    const u8 *table = byte_81322D4;
    u32 index = object->RowIndex;

    result.table = (uintptr_t)table;
    result.value = table[index];
    return result;
}

Next menu_lookupStateTableByte_81322C8(void) {
    TableLookup_menu_lookupStateTableByte_81322C8 lookup = lookup_table_byte(G(SubMenu, R5));
    R0 = lookup.value;
    RETURN_TO_CALLER();
}

/* ── menu_lookupSubIndexTableByte_81322D8 ── */

TableLookupResult lookup_table_byte_sub_81322D8(const BattleObject *object, const u8 *table) {
    u8 sub_index = object->PanelX;
    TableLookupResult result;

    result.entry = table[sub_index];
    result.table_address = A_byte_81322E4;
    return result;
}

Next menu_lookupSubIndexTableByte_81322D8(void) {
    TableLookupResult result = lookup_table_byte_sub_81322D8(G(BattleObject, R5), G(u8, A_byte_81322E4));
    R0 = result.entry;
    RETURN_TO_CALLER();
}

/* ── dispatchObjectMethod_81322E8 ── */
void dispatch_menu_handler(SubMenu *menu, LinkState *dest);
void store_table_value(LinkState *object_addr, SubMenu *source_addr);
void store_table_value_sub_8132380(SubMenu *obj, LinkState *dest);

/* Selectors of off_8132304 (an index; the ROM words, in order: 0x08132311, 0x0813236d, 0x08132381). */
enum {
    RUN_SUB = 0,
    RUN_SUB_1 = 1,
    RUN_STORE_HALFWORD_FROM_TABLE_BY_BYTE12 = 2,
};

/* Run the state handler of the link menu that MENU->PaletteStep selects. */
void run_class_dispatch(SubMenu *menu) {
    switch (menu->PaletteStep) {
    case RUN_SUB:
        dispatch_menu_handler(menu, eLinkState_address());
        break;
    case RUN_SUB_1:
        store_table_value(eLinkState_address(), menu);
        break;
    case RUN_STORE_HALFWORD_FROM_TABLE_BY_BYTE12:
        store_table_value_sub_8132380(menu, eLinkState_address());
        break;
    default: /* past the handler table */
        break;
    }
}

/* dispatchObjectMethod_81322E8(r5 = menu) */
Next dispatchObjectMethod_81322E8(void) {
    run_class_dispatch(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8132310 ── */
/* Menu state dispatcher: the sub-menu's byte at 0x12 picks which handler
 * stores a halfword into the destination record. */

void store_menu_choice_flag(Chatbox *dest, const Chatbox *src);
void copy_menu_phase(const BattleObject *object, BattleObject *dest);
void copy_table_halfword(BattleObject *obj, BattleObject *dest);

enum { HANDLER_STORE_CHOICE_FLAG = 0, HANDLER_COPY_MENU_PHASE = 1, HANDLER_COPY_TABLE_HALFWORD = 2 };

/* The handlers view the sub-menu and the destination through their own types. */
void dispatch_menu_handler(SubMenu *menu, LinkState *dest) {
    switch (menu->RowIndex) {
    case HANDLER_STORE_CHOICE_FLAG:
        store_menu_choice_flag((Chatbox *)dest, (const Chatbox *)menu);
        break;
    case HANDLER_COPY_MENU_PHASE:
        copy_menu_phase((const BattleObject *)menu, (BattleObject *)dest);
        break;
    case HANDLER_COPY_TABLE_HALFWORD:
        copy_table_halfword((BattleObject *)menu, (BattleObject *)dest);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* sub_8132310(r2 = destination record, r5 = sub-menu) */
Next sub_8132310(void) {
    dispatch_menu_handler(G(SubMenu, R5), G(LinkState, R2));
    RETURN_TO_CALLER();
}

/* ── sub_8132330 ── */
/* Store the selected menu flag across the two bytes starting at ChoiceNumOptions. */
void store_menu_choice_flag(Chatbox *dest, const Chatbox *src) {
    u16 flag = byte_8132340[src->ChoiceCursorPos];
    __builtin_memcpy(&dest->ChoiceNumOptions, &flag, sizeof(flag));
}

Next sub_8132330(void) {
    store_menu_choice_flag(G(Chatbox, R2), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── sub_storeTableHalfwordByByte13_8132344 ── */
/* The phase entry spans CurPhase and the following byte. */
void copy_menu_phase(const BattleObject *object, BattleObject *dest) {
    u16 phase = byte_8132354[object->PanelY];
    __builtin_memcpy(&dest->CurPhase, &phase, sizeof(phase));
}

Next sub_storeTableHalfwordByByte13_8132344(void) {
    copy_menu_phase(G(BattleObject, R5), G(BattleObject, R2));
    RETURN_TO_CALLER();
}

/* ── storeHalfwordFromTableByByte13_8132358 ── */
/* Select the phase by panel row and copy both bytes starting at CurPhase. */
void copy_table_halfword(BattleObject *obj, BattleObject *dest) {
    u16 phase = byte_8132368[obj->PanelY];
    __builtin_memcpy(&dest->CurPhase, &phase, sizeof(phase));
}

Next storeHalfwordFromTableByByte13_8132358(void) {
    copy_table_halfword(G(BattleObject, R5), G(BattleObject, R2));
    RETURN_TO_CALLER();
}

/* ── sub_813236C ── */
/* Select the phase from the low byte of the held chip index. */
void store_table_value(LinkState *object_addr, SubMenu *source_addr) {
    BattleObject *object = (BattleObject *)(uintptr_t)object_addr;
    const BattleState *source = (const BattleState *)(uintptr_t)source_addr;
    u8 chip_index;
    u16 phase;

    /* Only the low byte of HeldChipIndex selects the table entry. */
    __builtin_memcpy(&chip_index, &source->HeldChipIndex, sizeof(chip_index));
    phase = byte_813237C[chip_index];

    /* The phase update spans CurPhase and the following byte. */
    __builtin_memcpy(&object->CurPhase, &phase, sizeof(phase));
}

Next sub_813236C(void) {
    store_table_value(G(LinkState, R2), G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── storeHalfwordFromTableByByte12_8132380 ── */
/* Look up a 16-bit value in a small table, indexed by the byte at obj+0x12
 * (two bytes per entry), and store it at dest+0xA. */
void store_table_value_sub_8132380(SubMenu *obj, LinkState *dest) {
    u32 index = obj->RowIndex;
    u16 value = byte_8132390[index];
    dest->LinkModeId = value;
}

/* storeHalfwordFromTableByByte12_8132380(r2 = dest, r5 = object) -> no outputs */
Next storeHalfwordFromTableByByte12_8132380(void) {
    store_table_value_sub_8132380(G(SubMenu, R5), G(LinkState, R2));
    RETURN_TO_CALLER();
}

/* ── submenu_resetState ── */
void zero_fill_by_eight_words(u32 dest, u32 size);

enum {
    SUBMENU_WORK_BUFFER_SIZE = 0x200,
};

/* Clears the submenu work buffer at unk_2033800 and zeroes the submenu's
 * counter/state byte. Always returns 1. */
u32 submenu_reset_state(SubMenu *submenu) {
    zero_fill_by_eight_words(A_unk_2033800, SUBMENU_WORK_BUFFER_SIZE);
    submenu->FrameCounter = 0;
    return 1;
}

Next submenu_resetState(void) {
    submenu_reset_state(G(SubMenu, R5));
    cpu.c = false;
    cpu.v = false;
    RETURN_TO_CALLER();
}

/* ── link_storeRecordsAndGetCounterSlot_81323B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* link_storeRecordsAndGetCounterSlot_81323B0: copy each valid one of the two received records into its half of the slot
 * its id names. Then look at the slot the menu's counter names: when both halves carry the counter as their id, the two
 * players' records belong together. Returns the first of them (the second follows it), or NULL. The counter advances
 * on a match and when the second record is invalid. */

enum {
    RECORD_VALID_BITS = 0xFC, /* all set in the first byte of a valid record */
    SLOT_INDEX_MASK = 0x0F,   /* 16 slots */
    FIRST_HALF = 0,
    SECOND_HALF = 1,
};

#define NO_PAIR_FOUND 0xFFFFFFFFu /* what the original returns for "no pair" */

static bool record_is_valid(const LinkSyncRecord *record) {
    return (record->Header & RECORD_VALID_BITS) == RECORD_VALID_BITS;
}

/* Copy a record into the given half of the slot named by its id. */
static void store_record(const LinkSyncRecord *record, u32 half) {
    LinkSyncRecord *stored = &unk_2033800[record->Id & SLOT_INDEX_MASK].Half[half];

    copy_words_CopyWords((uintptr_t)record, (uintptr_t)stored, sizeof(LinkSyncRecord));
}

/* counter_looked_up: the counter whose slot it looked at; unchanged when the second record is invalid. */
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up) {
    if (record_is_valid(&records[FIRST_HALF])) {
        store_record(&records[FIRST_HALF], FIRST_HALF);
    }
    if (!record_is_valid(&records[SECOND_HALF])) {
        menu->FrameCounter++;
        return NULL;
    }
    store_record(&records[SECOND_HALF], SECOND_HALF);

    u32 counter = menu->FrameCounter;
    *counter_looked_up = counter;
    LinkSyncRecordPair *slot = &unk_2033800[counter & SLOT_INDEX_MASK];
    if (slot->Half[FIRST_HALF].Id != counter || slot->Half[SECOND_HALF].Id != counter) {
        return NULL;
    }
    menu->FrameCounter++;
    return slot->Half;
}

LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu) {
    u32 counter = 0;
    return scan_with_counter(records, menu, &counter);
}

/* What the original returns for the pair found: its address, or NO_PAIR_FOUND. */
static u32 pair_address(const LinkSyncRecord *found) {
    return found ? (uintptr_t)found : NO_PAIR_FOUND;
}

/* r0 = the two received records, r5 = the menu -> r0 = the pair found or NO_PAIR_FOUND, r3 = the counter looked up */
Next link_storeRecordsAndGetCounterSlot_81323B0(void) {
    u32 counter = R3;
    LinkSyncRecord *found = scan_with_counter(G(LinkSyncRecord, R0), G(SubMenu, R5), &counter);
    R0 = pair_address(found);
    R3 = counter;
    RETURN_TO_CALLER();
}

/* ── e_compareLinkStates ── */
/* e_compareLinkStates: ranks the states of two adjacent link entries. */

ModeCheckResult check_mode_or_link_state(void);

enum {
    LINK_ENTRY_COUNT = 2,
    LINK_STATE_BUSY_ABOVE = 2, /* a state above this value counts as busy */
    LINK_STATE_PAIRED = 4,     /* ranks only for the non-priority side, or for both sides */
    LINK_STATE_TOP = 8         /* outranks every other state */
};

/* Ranks the two states, the priority side's first. */
static u32 classify_link_pair(u32 priority_state, u32 other_state) {
    if (priority_state == LINK_STATE_TOP) {
        return LINK_RANK_PRIORITY_TOP;
    }
    if (other_state == LINK_STATE_TOP) {
        return LINK_RANK_OTHER_TOP;
    }
    if (other_state == LINK_STATE_PAIRED) {
        if (priority_state == LINK_STATE_PAIRED) {
            return LINK_RANK_BOTH_PAIRED;
        }
        return LINK_RANK_OTHER_PAIRED;
    }
    return LINK_NO_RESULT;
}

/* Returns the rank of the two records' states, or LINK_NO_RESULT. */
u32 compare_link_states(const LinkSyncRecord *records) {
    u32 busy = 0;

    for (s32 i = 0; i < LINK_ENTRY_COUNT; i++) {
        if (records[i].State > LINK_STATE_BUSY_ABOVE) {
            busy++;
        }
    }

    if (busy == 0) {
        return LINK_NO_RESULT;
    }

    u32 first_state = records[0].State;
    u32 second_state = records[1].State;
    if (check_mode_or_link_state().is_set != 0) {
        return classify_link_pair(first_state, second_state);
    }
    return classify_link_pair(second_state, first_state);
}

Next e_compareLinkStates(void) {
    R0 = compare_link_states(G(LinkSyncRecord, R0));
    RETURN_TO_CALLER();
}

/* ── link_getEntryPairCode_81324A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ModeCheckResult check_mode_or_link_state(void);
typedef struct {
    u32 is_set;
    u32 decided_by;
} call_sub_803DD60_result_sub_81324A8;
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline call_sub_803DD60_result_sub_81324A8 call_sub_803DD60_sub_81324A8(void) {
    ModeCheckResult result = check_mode_or_link_state();
    return (call_sub_803DD60_result_sub_81324A8){result.is_set, result.decided_by};
}

/* Looks at two adjacent 0x10-byte link entries and turns their types into one
 * pair code. If neither type is active, the code is PAIR_NONE and no mode check
 * is made. Otherwise the mode/link check decides which entry leads.
 *
 * Besides the code, the result carries a second value (the second entry's type
 * when no check is made, else what the check was decided by) and the number of
 * active entries. */

enum {
    LAST_INACTIVE_TYPE = 2, /* types above this count as active */
    ENTRY_TYPE_MINOR = 4,
    ENTRY_TYPE_MAJOR = 8
};

enum {
    PAIR_ONLY_LEAD_MAJOR = 1,
    PAIR_ONLY_OTHER_MAJOR = 2,
    PAIR_OTHER_MINOR = 3,
    PAIR_BOTH_MINOR = 4,
    PAIR_BOTH_MAJOR = 8,
    PAIR_NONE = 0xFF
};

/* Pair code for two entry types, the leading one checked first. */
static u32 pair_code(u32 lead_type, u32 other_type) {
    if (lead_type == ENTRY_TYPE_MAJOR) {
        return (other_type == ENTRY_TYPE_MAJOR) ? PAIR_BOTH_MAJOR : PAIR_ONLY_LEAD_MAJOR;
    }
    if (other_type == ENTRY_TYPE_MAJOR) {
        return PAIR_ONLY_OTHER_MAJOR;
    }
    if (other_type == ENTRY_TYPE_MINOR) {
        return (lead_type == ENTRY_TYPE_MINOR) ? PAIR_BOTH_MINOR : PAIR_OTHER_MINOR;
    }
    return PAIR_NONE;
}

SlotScan scan_slots_sub_81324A8(const LinkSyncRecord *records) {
    u32 type_a = records[0].State;
    u32 type_b = records[1].State;
    u32 active = 0;

    if (type_a > LAST_INACTIVE_TYPE) {
        active++;
    }
    if (type_b > LAST_INACTIVE_TYPE) {
        active++;
    }

    if (active == 0) {
        /* Nothing active: no check, the second value is the last type loaded. */
        return (SlotScan){PAIR_NONE, type_b, active};
    }

    call_sub_803DD60_result_sub_81324A8 check = call_sub_803DD60_sub_81324A8();
    u32 code;
    if (check.is_set != 0) {
        code = pair_code(type_a, type_b);
    } else {
        code = pair_code(type_b, type_a);
    }
    return (SlotScan){code, check.decided_by, active};
}

/* link_getEntryPairCode_81324A8: thin adapter */
Next link_getEntryPairCode_81324A8(void) {
    SlotScan scan = scan_slots_sub_81324A8(G(LinkSyncRecord, R0));
    R0 = scan.result;
    RETURN_TO_CALLER();
}

/* ── link_classifyRecordPairStates_8132538 ── */
/* link_classifyRecordPairStates_8132538: looks at the states of two adjacent 0x10-byte records.
 * The states above STATE_COUNTED_ABOVE are counted; if there are none, the result is NO_MATCH_RESULT.
 * Otherwise the link mode check picks which record is examined first, and the result comes from the
 * pair of states. */
enum {
    STATE_COUNTED_ABOVE = 2,
    STATE_PRIMARY = 8,
    STATE_ALT_A = 0x84,
    STATE_ALT_B = 4,

    RESULT_FIRST_PRIMARY = 1,
    RESULT_SECOND_PRIMARY = 2,
    RESULT_SECOND_ALT = 3,
    RESULT_BOTH_ALT = 4,
    NO_MATCH_RESULT = 0xFF
};

ModeCheckResult check_mode_or_link_state(void);

static bool is_alt_state(u32 state) {
    return state == STATE_ALT_A || state == STATE_ALT_B;
}

/* first: state checked first, second: state checked second. */
static u32 classify_pair(u32 first, u32 second) {
    if (first == STATE_PRIMARY) {
        return RESULT_FIRST_PRIMARY;
    }
    if (second == STATE_PRIMARY) {
        return RESULT_SECOND_PRIMARY;
    }
    if (is_alt_state(second)) {
        return is_alt_state(first) ? RESULT_BOTH_ALT : RESULT_SECOND_ALT;
    }
    return NO_MATCH_RESULT;
}

/* Returns the classification and the number of states that were counted. */
ScanResult scan_entry_pair(const LinkSyncRecord *records) {
    u32 count = 0;

    if (records[0].State > STATE_COUNTED_ABOVE) {
        count++;
    }
    if (records[1].State > STATE_COUNTED_ABOVE) {
        count++;
    }

    if (count == 0) {
        return (ScanResult){NO_MATCH_RESULT, count};
    }

    /* The mode check runs before the states are read again. */
    ModeCheckResult mode = check_mode_or_link_state();
    u32 state_a = records[0].State;
    u32 state_b = records[1].State;

    if (mode.is_set != 0) {
        return (ScanResult){classify_pair(state_a, state_b), count};
    }
    return (ScanResult){classify_pair(state_b, state_a), count};
}

Next link_classifyRecordPairStates_8132538(void) {
    /* The original holds NO_MATCH_RESULT in r7 while the mode check runs, and its pop restores the
     * caller's r7. */
    u32 caller_r7 = R7;
    R7 = NO_MATCH_RESULT;
    ScanResult res = scan_entry_pair(G(LinkSyncRecord, R0));
    R7 = caller_r7;
    R0 = res.pair_state;
    RETURN_TO_CALLER();
}

/* ── camera_readLinkConnectionType ── */
/* Reads the two link-connection halfwords from a camera entry. The second
 * record sits 0x10 bytes further on, and r2 is left pointing at it. */

LinkConnectionTypes read_link_connection_type(const LinkSyncRecord *base) {
    LinkConnectionTypes result;
    const LinkSyncRecord *second_base = base + 1;

    result.first = base->State;
    result.cursor = (uintptr_t)second_base;
    result.second = second_base->State;
    return result;
}

/* camera_readLinkConnectionType(r0 = entry) -> r0, r1, r2; flags clobbered */
Next camera_readLinkConnectionType(void) {
    LinkConnectionTypes types = read_link_connection_type(G(LinkSyncRecord, R0));

    R0 = types.first;
    R1 = types.second;
    R2 = types.cursor;
    RETURN_TO_CALLER();
}

/* ── camera_copyLinkStateToEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8(void) {
    return eLinkState_address();
}

LinkSyncRecord *read_link_state_word_34(void);

/* Copy the two fields that the players' records must agree on from the link state into the record to send.
 * Returns that record. */
LinkSyncRecord *copy_link_state_to_end(void) {
    LinkState *link_state = call_link_getELinkStateAddress_803E8F8();
    LinkSyncRecord *outgoing = read_link_state_word_34();

    outgoing->unk_04 = link_state->Unk_1c;
    outgoing->LinkModeId = link_state->LinkModeId;
    return outgoing;
}

/* camera_copyLinkStateToEnd() -> r0 = destination record; flags describe that address */
Next camera_copyLinkStateToEnd(void) {
    R0 = (u32)(uintptr_t)copy_link_state_to_end();
    RETURN_TO_CALLER();
}

/* ── sub_81325E4 ── */
/* Returns the byte at table[index], zero-extended, as the original's ldrb does.
 * The table data is the bytes 0x08 0x0C 0x10 0x00. */
u32 lookup_table_byte_sub_81325E4(u32 index) {
    return dword_81325F0[index];
}

Next sub_81325E4(void) {
    R0 = lookup_table_byte_sub_81325E4(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81325F4 ── */
/* Byte lookup table at byte_8132600 (0x14, 0x18, 0x1C, 0x00, 0x01, ...). */

/* Result of the lookup: the byte at table[index] and the table's address. */

/* Reads one byte of the table at byte_8132600, indexed by 'index'. */
TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index) {
    TableLookup_sub_81325F4 result;
    result.table = byte_8132600;
    result.value = result.table[index];
    return result;
}

Next sub_81325F4(void) {
    TableLookup_sub_81325F4 lookup = lookup_table_byte_sub_81325F4(R0);
    R0 = lookup.value;
    RETURN_TO_CALLER();
}

/* ── sub_8132614 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_eStruct200BC30_block(void);
/* generated wrapper: sub_803EBB8 calls its typed function clear_eStruct200BC30_block directly (C values, no guest registers) */
static inline void call_sub_803EBB8(void) {
    clear_eStruct200BC30_block();
}

u32 dispatch_menu_state(SubMenu *menu);
TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);

/* Named values of the menu sub-state logic. */
enum {
    MENU_OBJECT_INDEX_SET = 8,      /* Index written before the dispatch */
    MENU_OBJECT_LIST_INDEX_SET = 4, /* ListIndex written last */
    MENU_RESULT_VALUE = 4,          /* return value of the sub-state update */
    MENU_STATE_LOOKUP_FIRST = 0x18, /* states that use the table lookup */
    MENU_STATE_LOOKUP_SECOND = 0x1C,
    MENU_STATE_ALT_CODE_A = 0x20, /* state that gets the alternate code */
    MENU_STATE_ALT_CODE_B = 0x24, /* state that gets the alternate code */
    SUB_STATE_CODE_ALT = 0x0C,    /* Type written for the alternate states */
    SUB_STATE_CODE_DEFAULT = 0x10 /* Type written for all other states */
};

/* Sets the menu object's sub-state codes and returns the flag operands.
 * Index is set to 8 before the dispatch. After it, Type gets a code chosen by the dispatch
 * state: 0x0C for states 0x20 and 0x24, the table lookup for states 0x18 and 0x1C, and 0x10
 * otherwise. ListIndex is set to 4 last. The result also carries the menu object's address. */
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object) {
    SubMenu *menu = (SubMenu *)object;
    u32 state;
    u32 subCode;
    SubStateResult result;

    call_sub_803EBB8();
    object->Index = MENU_OBJECT_INDEX_SET;

    state = dispatch_menu_state(menu);

    if (state == MENU_STATE_LOOKUP_FIRST || state == MENU_STATE_LOOKUP_SECOND) {
        subCode = lookup_table_byte_sub_81325F4(object->PanelX).value;
        result.cmpLhs = state;
        result.cmpRhs = MENU_STATE_LOOKUP_FIRST;
    } else if (state == MENU_STATE_ALT_CODE_A) {
        subCode = SUB_STATE_CODE_ALT;
        result.cmpLhs = state;
        result.cmpRhs = MENU_STATE_ALT_CODE_A;
    } else {
        /* Both the 0x24 case and the default case end on the same compare. */
        if (state == MENU_STATE_ALT_CODE_B) {
            subCode = SUB_STATE_CODE_ALT;
        } else {
            subCode = SUB_STATE_CODE_DEFAULT;
        }
        result.cmpLhs = state;
        result.cmpRhs = MENU_STATE_ALT_CODE_B;
    }

    object->Type = subCode;
    object->ListIndex = MENU_OBJECT_LIST_INDEX_SET;

    result.value = MENU_RESULT_VALUE;
    result.objectAddr = menu;
    return result;
}

/* sub_8132614: input is the menu object address; output is the value 4 and the object address written
 * back. */
Next sub_8132614(void) {
    SubStateResult result = update_menu_sub_state(R5, G(BattleObject, R5));
    R5 = (u32)(uintptr_t)result.objectAddr;
    RETURN_TO_CALLER();
}

/* ── submenu_resetCursor ── */
u32 submenu_reset_state(SubMenu *submenu);
void mode_dispatch(void);

/* Value written to sSubmenu's first jump offset to reset the submenu cursor. */
enum { SUBMENU_CURSOR_RESET_JUMP_OFFSET = 0x10 };

/* Reset the submenu cursor: run the current link mode handler, set the
 * cursor fields in sSubmenu, then reset the submenu state. */
void reset_submenu_cursor(void) {
    mode_dispatch();

    sSubmenu.JumpOffset01 = SUBMENU_CURSOR_RESET_JUMP_OFFSET;
    sSubmenu.JumpOffset02 = 0;

    submenu_reset_state(&sSubmenu);
}

/* submenu_resetCursor: the original pushes and pops r5, so the caller's r5
 * is saved on entry and restored before returning. */
Next submenu_resetCursor(void) {
    u32 callerR5 = R5;
    u32 return_addr = LR;
    reset_submenu_cursor();
    R5 = callerR5;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── e_refreshPackScreenNaviId_8132664 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 pack_screen_navi_id(void);
/* generated wrapper: e_packScreenNaviId calls its typed function pack_screen_navi_id directly (C values, no guest registers) */
static inline u32 call_e_packScreenNaviId(void) {
    return pack_screen_navi_id();
}

void set_pack_screen_navi_id(u8 navi_id);
/* generated wrapper: e_setPackScreenNaviId calls its typed function set_pack_screen_navi_id directly (C values, no guest registers) */
static inline void call_e_setPackScreenNaviId(u32 navi_id) {
    set_pack_screen_navi_id((u8)navi_id);
}

/* Re-read the current pack-screen navi id and write it back through the setter.
 * Takes no arguments: the toolkit is fixed at A_eToolkit. */
void refresh_pack_screen_navi_id(void) {
    u32 navi_id = call_e_packScreenNaviId();
    call_e_setPackScreenNaviId(navi_id);
}

/* e_refreshPackScreenNaviId_8132664(void): no register inputs or outputs beyond the callee effects. */
Next e_refreshPackScreenNaviId_8132664(void) {
    refresh_pack_screen_navi_id();
    RETURN_TO_CALLER();
}

/* ── e_packScreenNaviId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_e_packScreenNaviId(void) {
    return eLinkState_address();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_e_packScreenNaviId(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_e_packScreenNaviId(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum {
    SCREEN_KEY_COUNT = 11,    /* entries in the screen key table */
    NAVI_GATE_EVENT_HIGH = 1, /* event flag 0x163, passed as two bytes */
    NAVI_GATE_EVENT_LOW = 0x63
};

/* e_packScreenNaviId helpers (bn6f 08132670).
 * Looks the key up in the table of halfword keys at byte_81326B0 and returns
 * the matching slot index shifted into bits 4..7. If nothing matches, the
 * slot is one past the last entry. */
static u32 find_screen_slot(u16 key) {
    u32 slot = 0;
    while (slot < SCREEN_KEY_COUNT && byte_81326B0[slot] != key) {
        slot++;
    }
    return slot << 4;
}

/* Packs the current PET navi id with the screen slot. The navi id is kept only
 * when event flag 0x163 is set; otherwise it is zeroed. */
u32 pack_screen_navi_id(void) {
    LinkState *link_state = call_link_getELinkStateAddress_803E8F8_e_packScreenNaviId();
    u16 screen_key = link_state->LinkModeId;
    u32 slot_bits = find_screen_slot(screen_key);

    u32 navi = call_GetCurPETNavi_e_packScreenNaviId();
    /* the wrapper returns true when the event flag is clear */
    if (call_TestEventFlagFromImmediate_e_packScreenNaviId(NAVI_GATE_EVENT_HIGH, NAVI_GATE_EVENT_LOW)) {
        navi = 0;
    }

    return slot_bits | navi;
}

/* e_packScreenNaviId: no inputs beyond the toolkit; returns the packed value. */
Next e_packScreenNaviId(void) {
    R0 = pack_screen_navi_id();
    RETURN_TO_CALLER();
}
