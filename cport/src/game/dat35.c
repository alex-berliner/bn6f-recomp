/*
 * dat35.c: readable functions of bn6f dat35.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812F094 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_812F094;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_812F094 call_entity_runAllUpdateHandlers_80465BC_sub_812F094(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_812F094){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_sub_812F094;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_812F094 call_battle_updateEStructSprites_80465F8_sub_812F094(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_812F094){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812F094;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812F094 call_eStruct200BC30_getJumpOffset00_sub_812F094(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812F094){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812F094;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812F094 call_battleObject_setupCustomChipCursorState_803C59C_sub_812F094(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812F094){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands x, y for which CMP x, y leaves the given N, Z, C, V flags. Used to
 * reproduce flags left by a callee. Combinations no compare can produce map to 0, 0. */
typedef struct { u32 a; u32 b; } CmpOperands_sub_812F094;

static CmpOperands_sub_812F094 cmp_operands_for_flags_sub_812F094(bool z, bool n, bool c, bool v) {
    CmpOperands_sub_812F094 ops = {0, 0};                /* Z=1 N=0 C=1 V=0 */
    if (z)
        return ops;
    if (c && !v)
        return n ? (CmpOperands_sub_812F094){0x80000001u, 1u} : (CmpOperands_sub_812F094){1u, 0u};
    if (!c && !v)
        return n ? (CmpOperands_sub_812F094){0u, 1u} : (CmpOperands_sub_812F094){0u, 0x80000001u};
    if (c && v && !n)
        return (CmpOperands_sub_812F094){0x80000000u, 1u};
    if (!c && v && n)
        return (CmpOperands_sub_812F094){0x7FFFFFFFu, 0xFFFFFFFFu};
    return ops;                              /* unreachable with CMP */
}

/* Calls a dispatch-table routine through its code address (mov lr, pc; bx r0).
 * r0 = routine address from the table, r1 = byte offset of its table entry. */
static void run_table_routine(u32 routine, u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = routine;
    R1 = offset;
    GUEST_CALL_ADDR(routine);
}

/* Runs the routine selected by the entity's byte at +2, then the per-frame
 * updates. If the jump offset is nonzero, resets the custom chip cursor.
 * Returns the operands whose CMP gives the flags the original leaves behind. */
static CmpOperands_sub_812F094 dispatch_entity_and_update(u32 entity) {
    u32 offset = LD8(entity + 2);
    u32 routine = LD32(A_off_812F0C0 + offset);
    run_table_routine(routine, offset);

    call_entity_runAllUpdateHandlers_80465BC_sub_812F094();
    call_battle_updateEStructSprites_80465F8_sub_812F094();

    call_eStruct200BC30_getJumpOffset00_result_sub_812F094 jump = call_eStruct200BC30_getJumpOffset00_sub_812F094();
    if (jump.r0 == 0)
        return (CmpOperands_sub_812F094){jump.r0, 0};    /* flags from cmp r0, #0 */

    call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812F094 cursor =
        call_battleObject_setupCustomChipCursorState_803C59C_sub_812F094(0, 0);
    return cmp_operands_for_flags_sub_812F094(cursor.z, cursor.n, cursor.c, cursor.v);
}

/* sub_812F094: dispatch the entity's handler, update sprites, reset the cursor if needed. */
Next sub_812F094(void) {
    CmpOperands_sub_812F094 ops = dispatch_entity_and_update(R5);
    SET_FLAGS_CMP(ops.a, ops.b);
    RETURN_TO_CALLER();
}

/* ── sub_812F2AC ── */
/* sub_812F2AC: dispatch to a handler picked from the second handler table.
 * The routine index is the byte at object+3, used as a raw byte offset into the
 * table at A_off_812F2C0 (as the original does), so it is not scaled by 4.
 * The handler's own results and flags are left in place, as the original does.
 * Proposed name: dispatchHandlerTablePtrTwo_812F2BC. */

/* register form: the handler is a code address read from a table, so the call
 * goes through GUEST_CALL_ADDR. The original pops r4-r7 after the call, so
 * they are restored here. */
static void call_table_handler(u32 handler) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

static void dispatch_second_table(SubMenu *object) {
    u32 routine_index = object->JumpOffset03;
    u32 handler = off_812F2C0[routine_index / sizeof(*off_812F2C0)];
    call_table_handler(handler);
}

/* sub_812F2AC(r5 = object) -> handler's results (r0-r3, flags, lr left by the callee) */
Next sub_812F2AC(void) {
    dispatch_second_table(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812F390 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result call_link_dispatchModeHandler_803EAE4(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 copy_link_state_to_end(void);
typedef struct { u32 result; bool z; bool n; bool c; bool v; } call_camera_copyLinkStateToEnd_result;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result call_camera_copyLinkStateToEnd(void) {
    u32 result = copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result){ result, result == 0, (s32)result < 0, false, false };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result call_sub_81323B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812F390;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812F390 call_e_compareLinkStates_sub_812F390(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812F390){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result call_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812FFA0_result;
/* register form: generated wrapper: sub_812FFA0 has no typed C interface yet */
static inline call_sub_812FFA0_result call_sub_812FFA0(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812FFA0);
    return (call_sub_812FFA0_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F390;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F390 call_npc_startDialogScript_sub_812F390(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F390){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 read_pressed_buttons(void);
typedef struct { u32 result; bool z; } call_IsButtonPressed_result_sub_812F390;
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline call_IsButtonPressed_result_sub_812F390 call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (call_IsButtonPressed_result_sub_812F390){ result, (r0 & result) == 0 };
}

typedef struct {
    u32 value;
    u32 detail;
    u32 expected;
    u32 progress;
    u32 compareLeft;
    u32 compareRight;
    u32 testValue;
} LinkUpdateResult;

/* Reproduce a comparison followed by an independent N/Z test. */
static LinkUpdateResult link_update_result(u32 value, u32 detail,
                                            u32 expected, u32 progress,
                                            u32 left, u32 right, u32 testValue) {
    return (LinkUpdateResult){
        value, detail, expected, progress, left, right, testValue
    };
}

/* Encode the flags returned by a dialog or link-state operation. */
static LinkUpdateResult link_operation_result(u32 value, u32 detail,
                                               u32 expected, u32 progress,
                                               bool zero, bool negative,
                                               bool carry, bool overflow) {
    u32 left = overflow ? (carry ? 0x80000000u : 0x7FFFFFFFu) : 0;
    u32 right = overflow ? (carry ? 1u : 0xFFFFFFFFu) : !carry;
    u32 testValue = zero ? 0 : (negative ? 0x80000000u : 1);

    return link_update_result(value, detail, expected, progress,
                              left, right, testValue);
}

/* Allow the player to cancel while waiting for matching link states. */
static LinkUpdateResult check_link_cancel(u32 state, u32 expected, u32 progress,
                                           u32 left, u32 right) {
    call_IsButtonPressed_result_sub_812F390 button = call_IsButtonPressed(JOYPAD_B);

    if (button.z)
        return link_update_result(JOYPAD_B, button.result, expected, progress,
                                  left, right, 0);

    ST8(state + 2, 0x0C);
    ST8(state + 0x14, 0);
    ST8(state + 3, 0);
    ST16(state + 0x2A, 0xFEDC);
    ST16(state + 0x26, 0);

    /* Publish the cancellation to the other player. */
    call_camera_copyLinkStateToEnd_result outgoing =
        call_camera_copyLinkStateToEnd();
    ST16(outgoing.result + 8, LD16(state + 0x26));
    ST16(state + 0x2A, 0xFEDC);
    ST16(outgoing.result + 0x0A, 0xFEDC);

    return link_operation_result(outgoing.result, 0xFEDC, expected, progress,
                                 outgoing.z, outgoing.n, outgoing.c, outgoing.v);
}

static LinkUpdateResult update_link_dialog(u32 dispatchArg, u32 dialog,
                                            u32 state, u32 context,
                                            u32 arg8, u32 arg9,
                                            u32 arg11, u32 arg12) {
    ST8(state + 0x10, 0x13);

    call_link_dispatchModeHandler_803EAE4_result mode =
        call_link_dispatchModeHandler_803EAE4(
            dispatchArg, dialog, context, arg8, arg9, arg11, arg12);

    if (mode.r0 == 4) {
        call_npc_startDialogScript_result_sub_812F390 script =
            call_npc_startDialogScript_sub_812F390(dialog, state);
        return link_operation_result(script.r0, script.r1, script.r2, script.r3,
                                     script.z, script.n, script.c, script.v);
    }

    if (mode.r0 == 1)
        return link_update_result(1, mode.r1, mode.r2, mode.r3, 1, 1, 0);

    /* Send the local selection unless the link handler suppresses it. */
    if (!(mode.r0 & 0x10)) {
        call_camera_copyLinkStateToEnd_result outgoing =
            call_camera_copyLinkStateToEnd();
        ST16(outgoing.result + 8, LD16(state + 0x26));
        ST16(outgoing.result + 0x0A, LD16(state + 0x2A) & 0x7FFF);

        if (mode.r0 & 8)
            return link_operation_result(outgoing.result, 8, 0x8000, mode.r3,
                                         false, false, false, outgoing.v);
    } else if (mode.r0 & 8) {
        return link_update_result(mode.r0, 8, mode.r2, mode.r3, 0, 1, 8);
    }

    u32 link = call_link_getELinkStateAddress_803E8F8();
    u32 linkIndex = call_get_eLinkStateUnk38();
    call_sub_81323B0_result lookup = call_sub_81323B0(linkIndex, state);
    u32 records = lookup.r0;

    if (records == 0xFFFFFFFFu)
        return check_link_cancel(state, lookup.r2, lookup.r3,
                                 records, 0xFFFFFFFFu);

    /* Both players must belong to this session and report a valid selection. */
    u32 lastRecord = records + 0x10;
    u32 record = records;
    u32 progress = 8;
    u32 expected;

    do {
        u32 session = LD32(record + 4);
        expected = LD32(link + 0x1C);
        if (session != expected)
            return check_link_cancel(state, expected, progress, session, expected);

        progress >>= 1;
        u32 identifier = LD16(record + 2);
        expected = LD16(link + 0x0A);
        if (identifier != expected)
            return check_link_cancel(state, expected, progress,
                                     identifier, expected);

        u32 selection = LD16(record + 8);
        if (selection == 2)
            return link_update_result(record, 2, expected, progress, 2, 2, 0);

        if (selection != 8) {
            if (selection != 4)
                return check_link_cancel(state, expected, progress,
                                         selection, 4);

            u32 option = LD16(record + 0x0A);
            expected = 3;
            if (option > 3)
                return check_link_cancel(state, expected, progress, option, 3);
        }

        progress >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    if (progress != 0)
        return check_link_cancel(state, expected, progress, record, lastRecord);

    call_e_compareLinkStates_result_sub_812F390 comparison =
        call_e_compareLinkStates_sub_812F390(records);
    u32 outcome = comparison.r0;

    if ((s32)outcome > 2) {
        if (outcome == 0xFF)
            return check_link_cancel(state, expected, comparison.r3,
                                     outcome, 0xFF);

        call_sub_812FFA0_result next = call_sub_812FFA0(records, state);
        return link_operation_result(next.r0, next.r1, next.r2, next.r3,
                                     next.z, next.n, next.c, next.v);
    }

    /* Save the current dialog state while the link message is displayed. */
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result message =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20(
            0x40, records, state);
    state = message.r5;

    ST8(state + 0x49, LD8(state + 2));
    ST8(state + 2, 0x24);
    ST8(state + 0x16, 0);
    ST8(state + 0x10, 4);

    if (outcome == 2)
        return check_link_cancel(state, 0x49, message.r3, outcome, 2);

    u32 selection = LD16(state + 0x26);
    ST8(state + 0x10, selection == 8 ? 4 : 3);
    ST16(state + 0x26, 0x10);

    return check_link_cancel(state, 0x49, message.r3, selection, 8);
}

Next sub_812F390(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult result = update_link_dialog(
        R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = result.value, R1 = result.detail;
    R2 = result.expected, R3 = result.progress;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.testValue);
    RETURN_TO_CALLER();
}

/* ── sub_812F628 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_812F628;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_812F628 call_IsButtonPressed_sub_812F628(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_812F628){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_812F628;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812F628 call_PlaySoundEffect_sub_812F628(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812F628){ R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result_sub_812F628;
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C has no typed C interface yet */
static inline call_menu_moveCursorLeftRight_811FA0C_result_sub_812F628 call_menu_moveCursorLeftRight_811FA0C_sub_812F628(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorLeftRight_811FA0C);
    return (call_menu_moveCursorLeftRight_811FA0C_result_sub_812F628){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F628;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F628 call_link_dispatchModeHandler_803EAE4_sub_812F628(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F628){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812F628;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812F628 call_camera_copyLinkStateToEnd_sub_812F628(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812F628){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812F628(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F628(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F628;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F628 call_sub_81323B0_sub_812F628(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812F628){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r3, r5; } call_sub_81324A8_result_sub_812F628;
/* register form: generated wrapper: sub_81324A8 has no typed C interface yet */
static inline call_sub_81324A8_result_sub_812F628 call_sub_81324A8_sub_812F628(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81324A8);
    return (call_sub_81324A8_result_sub_812F628){ R0, R1, R3, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_e_setEntryValue0CWrap_result;
/* register form: generated wrapper: e_setEntryValue0CWrap has no typed C interface yet */
static inline call_e_setEntryValue0CWrap_result call_e_setEntryValue0CWrap(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(e_setEntryValue0CWrap);
    return (call_e_setEntryValue0CWrap_result){ R1, R2, R4, R5 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_e_spawnStructsFromTable_result;
/* register form: generated wrapper: e_spawnStructsFromTable has no typed C interface yet */
static inline call_e_spawnStructsFromTable_result call_e_spawnStructsFromTable(void) {
    GUEST_CALL(e_spawnStructsFromTable);
    return (call_e_spawnStructsFromTable_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812F628;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812F628 call_SetScreenFade_sub_812F628(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812F628){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sub_811A940_result_sub_812F628;
/* register form: generated wrapper: sub_811A940 has no typed C interface yet */
static inline call_sub_811A940_result_sub_812F628 call_sub_811A940_sub_812F628(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A940);
    return (call_sub_811A940_result_sub_812F628){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battle_applyObjOamAttrByIndex_result_sub_812F628;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result_sub_812F628 call_battle_applyObjOamAttrByIndex_sub_812F628(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result_sub_812F628){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result call_npc_startDialogScript(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Final r0-r3 and flags. C/V are expressed as the operands of an ADDS, N/Z as a result value. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 addLhs, addRhs;
    u32 flagValue;
} LinkMenuResult;

/* Registers that the input handling leaves for the mode handler */
typedef struct {
    u32 r3, r4, r6;
} LinkMenuInputRegs;

static LinkMenuResult make_result(u32 r0, u32 r1, u32 r2, u32 r3, u32 flagValue, bool carry, bool overflow) {
    /* ADDS operand pairs giving each carry/overflow combination, indexed by C + 2*V */
    static const u32 lhs[4] = { 1, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000 };
    static const u32 rhs[4] = { 1, 1, 1, 0x80000000 };
    u32 index = (carry ? 1 : 0) + (overflow ? 2 : 0);
    LinkMenuResult result = { r0, r1, r2, r3, lhs[index], rhs[index], flagValue };
    return result;
}

/* Result of a path that ends on CMP a, b */
static LinkMenuResult compare_result(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    u32 diff = a - b;
    bool overflow = (((a ^ b) & (a ^ diff)) >> 31) != 0;
    return make_result(r0, r1, r2, r3, diff, a >= b, overflow);
}

/* Result of a path that ends on a callee's flags */
static LinkMenuResult callee_result(u32 r0, u32 r1, u32 r2, u32 r3,
                                    bool zero, bool negative, bool carry, bool overflow) {
    u32 flagValue = zero ? 0 : (negative ? 0x80000000 : 1);
    return make_result(r0, r1, r2, r3, flagValue, carry, overflow);
}

/* Cursor movement and A/B handling while the menu accepts input */
static LinkMenuInputRegs handle_menu_input(u32 r2, u32 r3, u32 r4, u32 state, u32 r6, u32 r7) {
    LinkMenuInputRegs regs = { r3, r4, r6 };

    ST8(state + 0x10, 0x16);

    if (LD8(state + 3) != 0) {
        /* B backs out of the current step */
        if (!call_IsButtonPressed_sub_812F628(JOYPAD_B).z) {
            ST16(state + 0x26, 0);
            call_PlaySoundEffect_result_sub_812F628 sound = call_PlaySoundEffect_sub_812F628(SOUND_EXIT_SUBMENU, r2);
            regs.r3 = sound.r3;
            regs.r4 = sound.r4;
            regs.r6 = sound.r6;
        }
        return regs;
    }

    u32 pressed = LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_Pressed);
    u32 cursor = LD8(state + 0x15);
    call_menu_moveCursorLeftRight_811FA0C_result_sub_812F628 move =
        call_menu_moveCursorLeftRight_811FA0C_sub_812F628(pressed, 2, 1, cursor, cursor, state, r6, r7);
    regs.r3 = move.r3;
    regs.r4 = move.r4;
    regs.r6 = move.r6;
    r2 = move.r2;

    if (move.r4 != move.r0) {
        ST8(state + 0x15, move.r0);
        return regs;
    }

    if (!call_IsButtonPressed_sub_812F628(JOYPAD_B).z) {
        /* B jumps to the second option and confirms it */
        ST8(state + 0x15, 1);
        call_PlaySoundEffect_result_sub_812F628 sound = call_PlaySoundEffect_sub_812F628(SOUND_EXIT_SUBMENU, r2);
        r2 = sound.r2;
        regs.r3 = sound.r3;
        regs.r4 = sound.r4;
        regs.r6 = sound.r6;
    } else if (call_IsButtonPressed_sub_812F628(JOYPAD_A).z) {
        return regs;
    }

    /* confirm the selected option */
    u32 choice = 4;
    if (LD8(state + 0x15) != 0)
        choice = 8;
    ST16(state + 0x26, choice);

    u32 soundId = 0x81;
    if (LD16(state + 0x26) != 4)
        soundId = 0x83;
    call_PlaySoundEffect_result_sub_812F628 sound = call_PlaySoundEffect_sub_812F628(soundId, r2);
    regs.r3 = sound.r3;
    regs.r4 = sound.r4;
    regs.r6 = sound.r6;
    return regs;
}

/* Both sides' choices are in: act on the agreed outcome.
 * r2 is the 0xFEDB left over from the entry check. */
static LinkMenuResult apply_link_outcome(u32 found, u32 state, u32 r2) {
    call_sub_81324A8_result_sub_812F628 outcome = call_sub_81324A8_sub_812F628(found);
    u32 mode = outcome.r0;

    if (mode == 8 || mode == 2) {
        /* fade out and leave the menu */
        call_SetScreenFade_result_sub_812F628 fade = call_SetScreenFade_sub_812F628(0xC, 0x10);
        ST8(state + 2, 0x14);
        ST8(state + 3, 0);
        ST8(state + 0x14, 0);
        call_camera_copyLinkStateToEnd_result_sub_812F628 camera = call_camera_copyLinkStateToEnd_sub_812F628();
        ST16(state + 0x26, 0);
        ST16(camera.r0 + 8, 0);
        ST16(state + 0x2A, 0xFEDC);
        ST16(camera.r0 + 0xA, 0xFEDC);
        return make_result(camera.r0, 0xFEDC, fade.r2, fade.r3, 0, camera.c, camera.v);
    }

    if ((s32)mode <= 2) {
        ST8(state + 2, 8);
        ST8(state + 3, 0xC);
        call_camera_copyLinkStateToEnd_result_sub_812F628 camera = call_camera_copyLinkStateToEnd_sub_812F628();
        ST16(camera.r0 + 8, 4);
        ST16(state + 0x26, 4);
        ST16(camera.r0 + 0xA, LD16(state + 0x2A));
        call_e_setEntryValue0CWrap(0x80, 1);
        call_e_spawnStructsFromTable_result spawn = call_e_spawnStructsFromTable();
        return callee_result(spawn.r0, spawn.r1, spawn.r2, outcome.r3,
                             spawn.z, spawn.n, spawn.c, spawn.v);
    }

    if (mode == 0xFF) {
        if (LD8(state + 3) == 4) {
            ST8(state + 3, 0);
            call_sub_811A940_result_sub_812F628 anim = call_sub_811A940_sub_812F628(0, 6);
            return callee_result(anim.r0, anim.r1, anim.r2, anim.r3,
                                 anim.z, anim.n, anim.c, anim.v);
        }
        call_battle_applyObjOamAttrByIndex_result_sub_812F628 oam =
            call_battle_applyObjOamAttrByIndex_sub_812F628(LD8(state + 0x15), 6);
        return callee_result(oam.r0, oam.r1, oam.r2, oam.r3, oam.z, oam.n, oam.c, oam.v);
    }

    if (mode == 3) {
        call_sub_811A940_result_sub_812F628 anim = call_sub_811A940_sub_812F628(1, 6);
        ST8(state + 3, 4);
        return make_result(4, anim.r1, anim.r2, anim.r3, 4, anim.c, anim.v);
    }

    if (mode == 4) {
        call_sub_811A940_result_sub_812F628 anim = call_sub_811A940_sub_812F628(1, 6);
        ST8(state + 2, 0x18);
        ST8(state + 0x14, 0);
        ST16(state + 0x28, 0x3C);
        return make_result(0x3C, anim.r1, anim.r2, anim.r3, 0x3C, anim.c, anim.v);
    }

    return compare_result(mode, outcome.r1, r2, outcome.r3, mode, 4);
}

/* One frame of the link menu: read input, run the link mode handler, react to its status */
static LinkMenuResult run_link_menu(u32 r2, u32 r3, u32 r4, u32 state, u32 r6, u32 r7,
                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkMenuInputRegs input = handle_menu_input(r2, r3, r4, state, r6, r7);
    call_link_dispatchModeHandler_803EAE4_result_sub_812F628 link =
        call_link_dispatchModeHandler_803EAE4_sub_812F628(input.r3, input.r4, input.r6, r8, r9, r11, r12);
    u32 status = link.r0;

    if (status == 4) {
        call_npc_startDialogScript_result dialog = call_npc_startDialogScript(link.r4, state);
        return callee_result(dialog.r0, dialog.r1, dialog.r2, dialog.r3,
                             dialog.z, dialog.n, dialog.c, dialog.v);
    }
    if (status == 1)
        return compare_result(status, link.r1, link.r2, link.r3, status, 1);

    /* unless bit 4 is set, mirror our choice into the link state */
    u32 r0 = status;
    bool carry = false;
    bool overflow = false;
    if (!(status & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812F628 camera = call_camera_copyLinkStateToEnd_sub_812F628();
        ST16(camera.r0 + 8, LD16(state + 0x26));
        ST16(camera.r0 + 0xA, 0xFEDB);
        r0 = camera.r0;
        carry = camera.c;
        overflow = camera.v;
    }
    if (status & 8)
        return make_result(r0, 8, link.r2, link.r3, status & 8, carry, overflow);

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812F628();
    u32 key = call_get_eLinkStateUnk38_sub_812F628();
    call_sub_81323B0_result_sub_812F628 search = call_sub_81323B0_sub_812F628(key, state);
    u32 found = search.r0;
    if (found == 0xFFFFFFFF)
        return compare_result(found, 0xFFFFFFFF, search.r2, search.r3, found, 0xFFFFFFFF);

    /* both 0x10-byte entries must match this frame and still be unset */
    u32 entry = found;
    u32 lastEntry = found + 0x10;
    u32 pending = 8;
    u32 value;
    do {
        u32 frame = LD32(entry + 4);
        u32 ourFrame = LD32(linkState + 0x1C);
        if (frame != ourFrame)
            return compare_result(entry, frame, ourFrame, pending, frame, ourFrame);
        pending >>= 1;

        u32 id = LD16(entry + 2);
        u32 ourId = LD16(linkState + 0xA);
        if (id != ourId)
            return compare_result(entry, id, ourId, pending, id, ourId);

        value = LD16(entry + 0xA);
        if (value != 0xFEDB)
            return compare_result(entry, value, 0xFEDB, pending, value, 0xFEDB);
        pending >>= 1;
        entry += 0x10;
    } while ((s32)entry <= (s32)lastEntry);

    if (pending != 0) {
        u32 diff = entry - lastEntry;
        bool loopOverflow = (((entry ^ lastEntry) & (entry ^ diff)) >> 31) != 0;
        return make_result(entry, value, 0xFEDB, pending, pending, entry >= lastEntry, loopOverflow);
    }

    return apply_link_outcome(found, state, 0xFEDB);
}

Next sub_812F628(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    LinkMenuResult out = run_link_menu(R2, R3, r4, r5, r6, r7, R8, R9, R11, R12);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    SET_FLAGS_ADD(out.addLhs, out.addRhs);
    SET_FLAGS_NZ(out.flagValue);
    RETURN_TO_CALLER();
}

/* ── sub_812F858 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F858;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F858 call_link_dispatchModeHandler_803EAE4_sub_812F858(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F858){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812F858;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812F858 call_camera_copyLinkStateToEnd_sub_812F858(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812F858){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 write_sprite_fields(u32 dst, SubMenu *obj);
/* generated wrapper: sub_81306F0 calls its typed function write_sprite_fields directly (C values, no guest registers) */
static inline void call_sub_81306F0(u32 dst, u32 obj) {
    write_sprite_fields(dst, G(SubMenu, obj));
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812F858(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F858(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F858;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F858 call_sub_81323B0_sub_812F858(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812F858){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_verifyCodePuzzleEntry_result;
/* register form: generated wrapper: npc_verifyCodePuzzleEntry has no typed C interface yet */
static inline call_npc_verifyCodePuzzleEntry_result call_npc_verifyCodePuzzleEntry(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(npc_verifyCodePuzzleEntry);
    return (call_npc_verifyCodePuzzleEntry_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F858;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F858 call_npc_startDialogScript_sub_812F858(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F858){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_MODE_DONE = 1,
    LINK_MODE_START_DIALOG = 4,
    LINK_MODE_BIT_SKIP_PUZZLE = 0x08,
    LINK_MODE_BIT_KEEP_END_STATE = 0x10,

    PUZZLE_ENTRY_COUNT = 2,
    PUZZLE_ENTRY_SIZE = 0x10,
};

#define NO_PUZZLE_ENTRY 0xFFFFFFFFu

/* r0-r3 as the routine leaves them, plus its final flags expressed as the
 * two addends of an ADDS that produces exactly those flags. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flag_lhs, flag_rhs;
} PuzzleStepResult;

typedef struct {
    bool n, z, c, v;
} PuzzleFlags;

/* Flags of CMP a, b. */
static PuzzleFlags compare_flags(u32 a, u32 b) {
    u32 diff = a - b;
    PuzzleFlags flags;

    flags.n = (diff >> 31) != 0;
    flags.z = diff == 0;
    flags.c = a >= b;
    flags.v = (((a ^ b) & (a ^ diff)) >> 31) != 0;
    return flags;
}

static PuzzleStepResult puzzle_result(u32 r0, u32 r1, u32 r2, u32 r3, PuzzleFlags flags) {
    PuzzleStepResult result = { r0, r1, r2, r3, 0, 0 };

    if (flags.z) {
        if (flags.c && flags.v) {
            result.flag_lhs = 0x80000000u;
            result.flag_rhs = 0x80000000u;
        } else if (flags.c) {
            result.flag_lhs = 1;
            result.flag_rhs = 0xFFFFFFFFu;
        }
    } else if (flags.n) {
        if (flags.v) {
            result.flag_lhs = 0x7FFFFFFFu;
            result.flag_rhs = 1;
        } else if (flags.c) {
            result.flag_lhs = 0xFFFFFFFFu;
            result.flag_rhs = 0xFFFFFFFFu;
        } else {
            result.flag_lhs = 0x80000000u;
        }
    } else {
        if (flags.c && flags.v) {
            result.flag_lhs = 0x80000000u;
            result.flag_rhs = 0x80000001u;
        } else if (flags.c) {
            result.flag_lhs = 2;
            result.flag_rhs = 0xFFFFFFFFu;
        } else {
            result.flag_lhs = 1;
        }
    }
    return result;
}

/* register form: npc_verifyCodePuzzleEntry can return r1-r3 (and flags) untouched,
 * and its wrapper only sets r0 and r5, so the values live at the call are set here. */
static void set_verify_passthrough(u32 r1, u32 r2, u32 r3, u32 old_progress) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    SET_FLAGS_ADD(old_progress, 1);
}

/* One step of the link-mode code puzzle for the script object at `object`. */
static PuzzleStepResult step_link_code_puzzle(u32 r3, u32 r4, u32 object, u32 r6,
                                              u32 r8, u32 r9, u32 r11, u32 r12) {
    ST8(object + 0x10, 0x16);

    call_link_dispatchModeHandler_803EAE4_result_sub_812F858 handler =
        call_link_dispatchModeHandler_803EAE4_sub_812F858(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = handler.r0;

    if (mode == LINK_MODE_START_DIALOG) {
        call_npc_startDialogScript_result_sub_812F858 dialog = call_npc_startDialogScript_sub_812F858(handler.r4, object);
        PuzzleFlags flags = { dialog.n, dialog.z, dialog.c, dialog.v };
        return puzzle_result(dialog.r0, dialog.r1, dialog.r2, dialog.r3, flags);
    }
    if (mode == LINK_MODE_DONE)
        return puzzle_result(mode, handler.r1, handler.r2, handler.r3,
                             compare_flags(mode, LINK_MODE_DONE));

    u32 status = mode;
    PuzzleFlags carried = compare_flags(mode, LINK_MODE_DONE);
    if (!(mode & LINK_MODE_BIT_KEEP_END_STATE)) {
        call_camera_copyLinkStateToEnd_result_sub_812F858 copy = call_camera_copyLinkStateToEnd_sub_812F858();
        status = copy.r0;
        carried.c = copy.c;
        carried.v = copy.v;
    }
    if (mode & LINK_MODE_BIT_SKIP_PUZZLE) {
        carried.n = false;
        carried.z = false;
        return puzzle_result(status, LINK_MODE_BIT_SKIP_PUZZLE, handler.r2, handler.r3, carried);
    }

    call_sub_81306F0(status, object);
    u32 link_state = call_link_getELinkStateAddress_803E8F8_sub_812F858();
    u32 puzzle_id = call_get_eLinkStateUnk38_sub_812F858();
    call_sub_81323B0_result_sub_812F858 lookup = call_sub_81323B0_sub_812F858(puzzle_id, object);

    u32 first_entry = lookup.r0;
    if (first_entry == NO_PUZZLE_ENTRY)
        return puzzle_result(first_entry, NO_PUZZLE_ENTRY, lookup.r2, lookup.r3,
                             compare_flags(first_entry, NO_PUZZLE_ENTRY));

    /* Both entries must match the link state and the object's progress. */
    u32 entry = first_entry;
    u32 checks_left = 8;
    u32 actual = 0;
    u32 expected = 0;
    for (int i = 0; i < PUZZLE_ENTRY_COUNT; i++) {
        actual = LD32(entry + 4);
        expected = LD32(link_state + 0x1C);
        if (actual != expected)
            return puzzle_result(entry, actual, expected, checks_left,
                                 compare_flags(actual, expected));
        checks_left >>= 1;

        actual = LD16(entry + 2);
        expected = LD16(link_state + 0xA);
        if (actual != expected)
            return puzzle_result(entry, actual, expected, checks_left,
                                 compare_flags(actual, expected));

        actual = LD16(entry + 0xA);
        expected = 0xFED9 + LD16(object + 0x2E);
        if (actual != expected)
            return puzzle_result(entry, actual, expected, checks_left,
                                 compare_flags(actual, expected));
        checks_left >>= 1;

        entry += PUZZLE_ENTRY_SIZE;
    }

    /* Solved: advance the script position and the puzzle progress. */
    ST32(object + 0x40, LD32(object + 0x40) + 2);
    u32 progress = LD16(object + 0x2E);
    ST16(object + 0x2E, progress + 1);

    set_verify_passthrough(actual, expected, checks_left, progress);
    call_npc_verifyCodePuzzleEntry_result verify =
        call_npc_verifyCodePuzzleEntry(first_entry, object);
    PuzzleFlags flags = { verify.n, verify.z, verify.c, verify.v };
    return puzzle_result(verify.r0, verify.r1, verify.r2, verify.r3, flags);
}

Next sub_812F858(void) {
    PuzzleStepResult result = step_link_code_puzzle(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── sub_812FA0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_queueChoiceOam_result;
/* register form: generated wrapper: object_queueChoiceOam has no typed C interface yet */
static inline call_object_queueChoiceOam_result call_object_queueChoiceOam(void) {
    GUEST_CALL(object_queueChoiceOam);
    return (call_object_queueChoiceOam_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_t4_drawPlayerBox_result;
/* register form: generated wrapper: t4_drawPlayerBox has no typed C interface yet */
static inline call_t4_drawPlayerBox_result call_t4_drawPlayerBox(void) {
    GUEST_CALL(t4_drawPlayerBox);
    return (call_t4_drawPlayerBox_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812FA0C;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812FA0C call_link_dispatchModeHandler_803EAE4_sub_812FA0C(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812FA0C){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812FA0C;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812FA0C call_camera_copyLinkStateToEnd_sub_812FA0C(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812FA0C){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812FA0C(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812FA0C(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812FA0C;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812FA0C call_sub_81323B0_sub_812FA0C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812FA0C){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812FA0C;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812FA0C call_sub_803DD60_sub_812FA0C(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_sub_812FA0C){ R0, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812FA0C;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812FA0C call_IsScreenFadeActive_sub_812FA0C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812FA0C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_e_compareLinkStates_result_sub_812FA0C;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812FA0C call_e_compareLinkStates_sub_812FA0C(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812FA0C){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812FA0C;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812FA0C call_npc_startDialogScript_sub_812FA0C(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812FA0C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_RECORD_SIZE = 0x10,
    LINK_CHOICE_READY = 0xFEDB,
    LINK_CHOICE_CANCEL = 0xFEDC
};

typedef struct {
    u32 r0, r1, r2, r3;
} LinkChoiceResult;

/* register form: Different exits retain callee flags, change only N/Z,
 * or return all four flags from a comparison. */
static LinkChoiceResult update_link_choice(u32 context, u32 menu, u32 linkArg,
                                           u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    call_object_queueChoiceOam();
    call_t4_drawPlayerBox_result box = call_t4_drawPlayerBox();
    ST8(menu + 0x10, 0x13);

    call_link_dispatchModeHandler_803EAE4_result_sub_812FA0C mode =
        call_link_dispatchModeHandler_803EAE4_sub_812FA0C(box.r3, context, linkArg,
                                             arg8, arg9, arg11, arg12);
    LinkChoiceResult result = { mode.r0, mode.r1, mode.r2, mode.r3 };

    if (mode.r0 == 4) {
        call_npc_startDialogScript_result_sub_812FA0C dialog =
            call_npc_startDialogScript_sub_812FA0C(context, menu);
        return (LinkChoiceResult){ dialog.r0, dialog.r1, dialog.r2, dialog.r3 };
    }

    if (mode.r0 == 1) {
        SET_FLAGS_CMP(mode.r0, 1);
        return result;
    }

    /* Publish the current choice unless the link handler suppresses it. */
    SET_FLAGS_ADD(mode.r0, 0);
    if (!(mode.r0 & 0x10)) {
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812FA0C().r0;
        ST16(outgoing + 8, LD16(menu + 0x26));
        ST16(outgoing + 0xA, LD16(menu + 0x2A));
        result.r0 = outgoing;
    }

    result.r1 = 8;
    if (mode.r0 & 8) {
        SET_FLAGS_NZ(mode.r0 & 8);
        return result;
    }

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812FA0C();
    u32 linkData = call_get_eLinkStateUnk38_sub_812FA0C();
    call_sub_81323B0_result_sub_812FA0C records = call_sub_81323B0_sub_812FA0C(linkData, menu);
    u32 first = records.r0;

    result = (LinkChoiceResult){ first, 0xFFFFFFFFu, records.r2, records.r3 };
    if (first == 0xFFFFFFFFu) {
        SET_FLAGS_CMP(first, 0xFFFFFFFFu);
        return result;
    }

    /* Both players' records must match the current link session. */
    u32 second = first + LINK_RECORD_SIZE;
    result.r3 = 8;
    for (u32 record = first; (s32)record <= (s32)second; record += LINK_RECORD_SIZE) {
        result.r0 = record;
        result.r1 = LD32(record + 4);
        result.r2 = LD32(linkState + 0x1C);
        if (result.r1 != result.r2) {
            SET_FLAGS_CMP(result.r1, result.r2);
            return result;
        }
        result.r3 >>= 1;

        result.r1 = LD16(record + 2);
        result.r2 = LD16(linkState + 0xA);
        if (result.r1 != result.r2) {
            SET_FLAGS_CMP(result.r1, result.r2);
            return result;
        }
        result.r3 >>= 1;
    }

    if (LD16(first + 0xA) == LINK_CHOICE_READY &&
        LD16(second + 0xA) == LINK_CHOICE_READY) {
        call_e_compareLinkStates_result_sub_812FA0C comparison = call_e_compareLinkStates_sub_812FA0C(first);
        result = (LinkChoiceResult){
            comparison.r0, comparison.r1, LINK_CHOICE_READY, comparison.r3
        };
        SET_FLAGS_CMP(comparison.r0, 4);
        if (comparison.r0 == 4) {
            /* Both choices agree. Start the 60-frame wait. */
            ST8(menu + 2, 0x18);
            ST8(menu + 0x14, 0);
            ST16(menu + 0x28, 60);
            result.r0 = 60;
            SET_FLAGS_NZ(60);
        }
        return result;
    }

    result.r0 = call_sub_803DD60_sub_812FA0C().r0;
    u32 selected = result.r0 ? second : first;
    result.r1 = LD16(selected + 0xA);
    result.r2 = LINK_CHOICE_CANCEL;
    if (result.r1 != LINK_CHOICE_CANCEL) {
        SET_FLAGS_CMP(result.r1, LINK_CHOICE_CANCEL);
        return result;
    }

    call_IsScreenFadeActive_result_sub_812FA0C fade = call_IsScreenFadeActive_sub_812FA0C();
    result = (LinkChoiceResult){ fade.r0, fade.r1, LINK_CHOICE_CANCEL, fade.r3 };
    if (fade.z)
        return result;

    /* Return to the previous menu state and acknowledge cancellation. */
    ST8(menu + 2, 4);
    ST8(menu + 0x14, 0);
    u32 outgoing = call_camera_copyLinkStateToEnd_sub_812FA0C().r0;
    ST16(menu + 0x26, 0);
    ST16(outgoing + 8, 0);
    ST16(menu + 0x2A, LINK_CHOICE_CANCEL);
    ST16(outgoing + 0xA, LINK_CHOICE_CANCEL);

    result.r0 = outgoing;
    result.r1 = LINK_CHOICE_CANCEL;
    SET_FLAGS_NZ(0);
    return result;
}

Next sub_812FA0C(void) {
    LinkChoiceResult result = update_link_choice(R4, R5, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── sub_812FC2C ── */
/* Byte at this object offset selects the handler. It is already a byte offset
 * into the table of code pointers (0, 4, 8 or 12). */
#define OBJECT_SUBTYPE_OFFSET 0x0C

/* register form: the handler is called through a code address. It is entered with
 * r0 = its own address and r1 = the sub-type offset, as the original leaves them.
 * Its registers and flags pass straight back to our caller. */
static void call_subtype_handler(u32 handler, u32 subtype) {
    R0 = handler;
    R1 = subtype;
    GUEST_CALL_ADDR(handler);
}

/* Run the update handler for this object's sub-type. */
static void dispatch_by_subtype(SubMenu *object) {
    u32 subtype = object->SubStateOffset;
    u32 handler = off_812FC40[subtype / sizeof(*off_812FC40)];

    call_subtype_handler(handler, subtype);
}

/* sub_812FC2C(r5 = object); all results are whatever the handler leaves. */
Next sub_812FC2C(void) {
    dispatch_by_subtype(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812FD10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_812FD10;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812FD10 call_chatbox_mask_eFlags2009F38_sub_812FD10(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812FD10){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812FD10;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812FD10 call_eStruct200BC30_getJumpOffset00_sub_812FD10(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812FD10){ R0 };
}

u8 rfu_should_restart_wireless_link(void);
/* generated wrapper: rfu_shouldRestartWirelessLink calls its typed function rfu_should_restart_wireless_link directly (C values, no guest registers) */
static inline u32 call_rfu_shouldRestartWirelessLink_sub_812FD10(void) {
    return rfu_should_restart_wireless_link();
}

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC_sub_812FD10(void) {
    clear_eStruct200BC30();
}

/* register form: generated wrapper: eStruct200BC30_setJumpOffset00 has no typed C interface yet */
static inline void call_eStruct200BC30_setJumpOffset00_sub_812FD10(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setJumpOffset00);
}

/* register form: generated wrapper: eStruct200BC30_setByte01 has no typed C interface yet */
static inline void call_eStruct200BC30_setByte01_sub_812FD10(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setByte01);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812FD10;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812FD10 call_SetScreenFade_sub_812FD10(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812FD10){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_812FD10: if chatbox flag 8 is set, reset the wireless-link jump state and
 * start the fade, then mark the object's state byte as 0xC.
 * Returns the two result registers (r0, r1) of whichever path ran.
 *
 * KNOWN GAP: the outputs nz/c/v are not set here. The early-exit path leaves the
 * flags of chatbox_mask_eFlags2009F38 (Z = flag clear), and the fade path leaves the
 * flags of SetScreenFade. The available macros only set NZ from a value, and they
 * cannot express the c/v that SetScreenFade's wrapper returns, so this needs a
 * flag-carrying result before the port matches the original. */

#define CHATBOX_MASK_FLAG   8
#define FADE_ARG_A          0xC
#define FADE_ARG_B          0x10
#define CHATBOX_STATE_BYTE  0xC   /* byte offset in the calling object */
#define FADE_STATE_VALUE    0xC

typedef struct {
    u32 r0;
    u32 r1;
} fade_result;

static fade_result restart_link_and_fade(u32 object) {
    fade_result out;
    call_chatbox_mask_eFlags2009F38_result_sub_812FD10 mask =
        call_chatbox_mask_eFlags2009F38_sub_812FD10(CHATBOX_MASK_FLAG);

    /* Flag bit clear: nothing to do, return the mask call's registers. */
    if (mask.z) {
        out.r0 = mask.r0;
        out.r1 = mask.r1;
        return out;
    }

    /* Save the link state, reset the jump offset, and restore the saved values. */
    u32 saved_jump_offset = call_eStruct200BC30_getJumpOffset00_sub_812FD10().r0;
    u32 restart_flag = call_rfu_shouldRestartWirelessLink_sub_812FD10();
    call_clearStruct200BC30_803EBAC_sub_812FD10();
    call_eStruct200BC30_setJumpOffset00_sub_812FD10(saved_jump_offset);
    call_eStruct200BC30_setByte01_sub_812FD10(restart_flag);

    /* Mark the object's state and start the screen fade. */
    ST8(object + CHATBOX_STATE_BYTE, FADE_STATE_VALUE);
    call_SetScreenFade_result_sub_812FD10 fade = call_SetScreenFade_sub_812FD10(FADE_ARG_A, FADE_ARG_B);
    out.r0 = fade.r0;
    out.r1 = fade.r1;
    return out;
}

/* sub_812FD10(r5 = object) -> r0, r1 */
Next sub_812FD10(void) {
    fade_result result = restart_link_and_fade(R5);
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── sub_812FDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812FDC0;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812FDC0 call_IsScreenFadeActive_sub_812FDC0(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812FDC0){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812FDC0;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812FDC0 call_eStruct200BC30_getJumpOffset00_sub_812FDC0(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812FDC0){ R0 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812FDC0;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812FDC0 call_rfu_REQ_stopMode_sub_812FDC0(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812FDC0){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline void call_rfu_waitREQComplete_sub_812FDC0(void) {
    GUEST_CALL(rfu_waitREQComplete);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8130850_result;
/* register form: generated wrapper: sub_8130850 has no typed C interface yet */
static inline call_sub_8130850_result call_sub_8130850(void) {
    GUEST_CALL(sub_8130850);
    return (call_sub_8130850_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result_sub_812FDC0;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result_sub_812FDC0 call_battle_initScene_8129248_sub_812FDC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result_sub_812FDC0){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_sub_812FDC0;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_sub_812FDC0 call_loadEntityJumpOffset00Gfx_812B530_sub_812FDC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_sub_812FDC0){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8132614_result_sub_812FDC0;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_sub_812FDC0 call_sub_8132614_sub_812FDC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_sub_812FDC0){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_sub_812FDC0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_screens3_loadBackgroundTiles_result_sub_812FDC0;
/* register form: generated wrapper: screens3_loadBackgroundTiles has no typed C interface yet */
static inline call_screens3_loadBackgroundTiles_result_sub_812FDC0 call_screens3_loadBackgroundTiles_sub_812FDC0(void) {
    GUEST_CALL(screens3_loadBackgroundTiles);
    return (call_screens3_loadBackgroundTiles_result_sub_812FDC0){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812FDC0;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812FDC0 call_battle_spawnEStructRecordsFromTable_80465A0_sub_812FDC0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812FDC0){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Choice-state reset (sub_812FDC0). Returns early if the fade check says so. If the
 * jump-offset record is non-zero, stops the RFU link first. Then rebuilds the battle scene,
 * clears the work bytes of the object, and spawns the choice E-structs.
 * The callee wrappers leave the guest registers and flags as the original does, so the
 * adapter writes no results of its own. */
#define CHOICE_OBJ_PHASE    0x03    /* byte, set to 0x10 on reset */
#define CHOICE_OBJ_FLAG     0x1E    /* byte, cleared on reset */
#define CHOICE_WORK_BYTES   0x10    /* size of the EWRAM choice work buffer */

static void choice_state_reset(u32 obj, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Bail out when the screen-fade check reports Z set. */
    if (call_IsScreenFadeActive_sub_812FDC0().z)
        return;

    /* Stop the link only when the jump-offset record is non-zero. */
    if (call_eStruct200BC30_getJumpOffset00_sub_812FDC0().r0 != 0) {
        call_rfu_REQ_stopMode_sub_812FDC0(r6, r7, r8, r9, r11, r12);
        call_rfu_waitREQComplete_sub_812FDC0();
    }

    call_sub_8130850();

    /* Each of these returns the (possibly updated) object pointer in r5. */
    obj = call_battle_initScene_8129248_sub_812FDC0(obj).r5;
    obj = call_loadEntityJumpOffset00Gfx_812B530_sub_812FDC0(obj).r5;
    obj = call_sub_8132614_sub_812FDC0(obj).r5;

    ST8(obj + CHOICE_OBJ_PHASE, 0x10);
    ST8(obj + CHOICE_OBJ_FLAG, 0);

    /* Zero the choice work buffer in EWRAM. */
    call_ZeroFillByWord_sub_812FDC0(A_unk_20251A0, CHOICE_WORK_BYTES);

    call_screens3_loadBackgroundTiles_sub_812FDC0();

    /* Spawn the choice E-structs from their spawn table. */
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_812FDC0(A_byte_8129150);
}

Next sub_812FDC0(void) {
    choice_state_reset(R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_812FFA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r7; } call_sub_803DD60_result_sub_812FFA0;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812FFA0 call_sub_803DD60_sub_812FFA0(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_sub_812FFA0){ R0, R1, R7 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812FFA0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812FFA0 call_camera_copyLinkStateToEnd_sub_812FFA0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812FFA0){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5; } call_e_setEntryValue0CWrap_result_sub_812FFA0;
/* register form: generated wrapper: e_setEntryValue0CWrap has no typed C interface yet */
static inline call_e_setEntryValue0CWrap_result_sub_812FFA0 call_e_setEntryValue0CWrap_sub_812FFA0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(e_setEntryValue0CWrap);
    return (call_e_setEntryValue0CWrap_result_sub_812FFA0){ R4, R5 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FFA0;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FFA0 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812FFA0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FFA0){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8046696_result_sub_812FFA0;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result_sub_812FFA0 call_sub_8046696_sub_812FFA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result_sub_812FFA0){ R2, R3, R4, R5, R6, R7 };
}

/* Sprite rest-offset values written by the routine (halfword, -293 and -292 signed). */
#define SPRITE_OFFSET_B 0xFEDB
#define SPRITE_OFFSET_A 0xFEDC

/* Result for the adapter: r0/r1 values, and the operands of the final CMP that sets the flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmpLhs;
    u32 cmpRhs;
} SpriteSyncResult;

/* Copy the two link-state halfwords from the source entry into the sprite's
 * pending fields, then either finish the sprite setup or, when both fields
 * are zero, run the link-start script and finish with the other rest offset. */
static SpriteSyncResult sync_sprite_offsets(u32 entry, u32 sprite) {
    u32 fieldA = LD16(entry + 0xA);
    u32 fieldB = LD16(entry + 0x1A);

    /* Swap the order of the two fields depending on the sub-routine's result. */
    if (call_sub_803DD60_sub_812FFA0().r0 != 0) {
        ST16(sprite + 0x2A, fieldB);
        ST16(sprite + 0x2C, fieldA);
    } else {
        ST16(sprite + 0x2A, fieldA);
        ST16(sprite + 0x2C, fieldB);
    }

    /* Reset the sprite's offsets and pose. */
    u32 camA = call_camera_copyLinkStateToEnd_sub_812FFA0().r0;
    ST16(camA + 0xA, SPRITE_OFFSET_B);
    ST16(sprite + 0x26, 0);
    ST16(camA + 8, 0);
    ST8(sprite + 2, 0x30);
    ST8(sprite + 0x15, 0);
    ST8(sprite + 3, 0);
    ST16(sprite + 0x2E, 0);

    u32 offA = LD16(sprite + 0x2A);
    u32 offB = LD16(sprite + 0x2C);

    /* Not both equal to zero: finish here. The CMP is offA against offB when they
     * differ, or against 0 when they are equal and nonzero. */
    if (offA != offB || offA != 0) {
        u32 cmpRhs = (offA == offB) ? 0 : offB;
        return (SpriteSyncResult){ offA, offB, offA, cmpRhs };
    }

    /* Both zero: start the link script, then set the final rest offset. */
    call_e_setEntryValue0CWrap_sub_812FFA0(offB, 1);
    ST8(sprite + 2, 0x28);
    ST8(sprite + 3, 0);
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812FFA0(0x3C, entry, sprite);
    call_sub_8046696_sub_812FFA0(6);
    ST8(sprite + 0x14, 0);

    u32 camB = call_camera_copyLinkStateToEnd_sub_812FFA0().r0;
    ST16(sprite + 0x26, 0);
    ST16(camB + 8, 0);
    ST16(sprite + 0x2A, SPRITE_OFFSET_A);
    ST16(camB + 0xA, SPRITE_OFFSET_A);

    /* The original ends with MOVS r1,#0, which sets N=0 and Z=1 and leaves C and V
     * as camera_copyLinkStateToEnd left them. CMP(0,0) gives the same N and Z, but
     * its C is 1 and V is 0. Verify against the original if the caller reads C or V. */
    return (SpriteSyncResult){ camB, SPRITE_OFFSET_A, 0, 0 };
}

/* sub_812FFA0(r4 = entry, r5 = sprite) -> r0, r1; flags from the final compare */
Next sub_812FFA0(void) {
    SpriteSyncResult res = sync_sprite_offsets(R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmpLhs, res.cmpRhs);
    RETURN_TO_CALLER();
}
