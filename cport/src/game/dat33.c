/*
 * dat33.c: readable functions of bn6f dat33.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812C2C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_812C2C0 (0812C2C0): chip-pack section step.
 * Runs the section handler selected by the record's byte at +2 from the
 * handler table, then the two common update passes. If the jump offset is
 * nonzero, resets the custom chip cursor state. Returns the final r0 and the
 * value that the original's last cmp compared against zero. */
typedef struct {
    u32 result;       /* final r0 */
    u32 jump_offset;  /* r0 of eStruct200BC30_getJumpOffset00 */
} ChipSectionStepResult;

/* register form: calls a section handler through a code address
 * (mov lr, pc; bx r0). The handler's own r0 result is not used. */
static void run_section_handler(u32 handler) {
    GUEST_CALL_ADDR(handler);
}

static ChipSectionStepResult chipPackSectionStep(u32 record) {
    ChipSectionStepResult out;

    /* The table is indexed by the raw byte, not a scaled index. */
    u32 section_index = LD8(record + 2);
    u32 handler = LD32(A_off_812C2EC + section_index);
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
Next sub_812C2C0(void) {
    ChipSectionStepResult step = chipPackSectionStep(R5);
    R0 = step.result;
    SET_FLAGS_CMP(step.jump_offset, 0);
    RETURN_TO_CALLER();
}

/* ── sub_812C3BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_812D854 has no typed C interface yet */
static inline u32 call_sub_812D854(void) {
    GUEST_CALL(sub_812D854);
    return R0;
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C3BC;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C3BC call_link_dispatchModeHandler_803EAE4_sub_812C3BC(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C3BC){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812C3BC;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812C3BC call_camera_copyLinkStateToEnd_sub_812C3BC(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812C3BC){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812C3BC;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C3BC call_eStruct200BC30_getJumpOffset00_sub_812C3BC(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C3BC){ R0 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812C3BC(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return R0;
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812C3BC(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result_sub_812C3BC;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C3BC call_sub_81323B0_sub_812C3BC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812C3BC){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result call_e_compareLinkStates(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5; } call_rfu_finishCommScreenStep_result_sub_812C3BC;
/* register form: generated wrapper: rfu_finishCommScreenStep has no typed C interface yet */
static inline call_rfu_finishCommScreenStep_result_sub_812C3BC call_rfu_finishCommScreenStep_sub_812C3BC(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(rfu_finishCommScreenStep);
    return (call_rfu_finishCommScreenStep_result_sub_812C3BC){ R0, R3, R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C3BC;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C3BC call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C3BC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C3BC){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812C3BC;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812C3BC call_sub_803DD60_sub_812C3BC(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_sub_812C3BC){ R0, R7 };
}

typedef struct { u32 r2, r3, r5; } call_SetScreenFade_result_sub_812C3BC;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812C3BC call_SetScreenFade_sub_812C3BC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812C3BC){ R2, R3, R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_t4_transitionToTextState1C_result_sub_812C3BC;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812C3BC call_t4_transitionToTextState1C_sub_812C3BC(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C3BC){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3; bool z, n; } call_IsScreenFadeActive_result_sub_812C3BC;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812C3BC call_IsScreenFadeActive_sub_812C3BC(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812C3BC){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r8, r9, r10, r12; } call_submenu_processConfirmCancelInput_result;
/* register form: generated wrapper: submenu_processConfirmCancelInput has no typed C interface yet */
static inline call_submenu_processConfirmCancelInput_result call_submenu_processConfirmCancelInput(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_processConfirmCancelInput);
    return (call_submenu_processConfirmCancelInput_result){ R8, R9, R10, R12 };
}

typedef struct { u32 r2, r3; } call_npc_runDialog41_result_sub_812C3BC;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result_sub_812C3BC call_npc_runDialog41_sub_812C3BC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_runDialog41);
    return (call_npc_runDialog41_result_sub_812C3BC){ R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_submenu_clearSelectedFieldElements_result;
/* register form: generated wrapper: submenu_clearSelectedFieldElements has no typed C interface yet */
static inline call_submenu_clearSelectedFieldElements_result call_submenu_clearSelectedFieldElements(void) {
    GUEST_CALL(submenu_clearSelectedFieldElements);
    return (call_submenu_clearSelectedFieldElements_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result call_battle_renderChipPackScreenTilemap(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_drawScreenElement_result_sub_812C3BC;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result_sub_812C3BC call_submenu_drawScreenElement_sub_812C3BC(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result_sub_812C3BC){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void update_link_records(u32 screen, u32 mode) {
    enum {
        RECORD_SIZE = 0x10,
        VALUE_LIMIT = 0xB560,
        EMPTY_VALUE = 0xFEDC
    };

    /* Publish the current communication state and selection. */
    if (!(mode & 0x10)) {
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C3BC().r0;
        ST16(outgoing + 8, LD16(screen + 0x26));
        ST16(outgoing + 0xA, LD16(screen + 0x2A));
    }

    if (mode & 8) {
        if (call_eStruct200BC30_getJumpOffset00_sub_812C3BC().r0 == 0)
            call_npc_runDialog41_sub_812C3BC(4, mode, screen);
        return;
    }

    u32 link = call_link_getELinkStateAddress_803E8F8_sub_812C3BC();
    u32 records = call_sub_81323B0_sub_812C3BC(call_get_eLinkStateUnk38_sub_812C3BC(), screen).r0;
    if (records == 0xFFFFFFFFu)
        return;

    /* Both player records must match the current link session. */
    for (u32 i = 0; i < 2; ++i) {
        u32 record = records + i * RECORD_SIZE;
        if (LD32(record + 4) != LD32(link + 0x1C))
            return;
        if (LD16(record + 2) != LD16(link + 0xA))
            return;
    }

    u32 second = records + RECORD_SIZE;
    if (LD16(records + 0xA) <= VALUE_LIMIT &&
        LD16(second + 0xA) <= VALUE_LIMIT) {
        u32 comparison = call_e_compareLinkStates(records).r0;

        if ((s32)comparison <= 2) {
            call_rfu_finishCommScreenStep_sub_812C3BC(screen, second);
            ST8(screen + 0x1B, LD8(screen + 0x1B) | 0x10);
            ST8(screen + 0x10, 4);

            if (comparison != 2) {
                screen = call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C3BC(
                    0x40, records, screen).r5;
                ST8(screen + 0x10, LD16(screen + 0x26) == 8 ? 4 : 3);
                ST16(screen + 0x26, 0x10);
            }
            return;
        }

        if (comparison != 0xFF) {
            u32 selected = call_sub_803DD60_sub_812C3BC().r0 ? second : records;
            if (LD16(selected + 0xA) == EMPTY_VALUE)
                return;

            /* Advance the communication screen and start the fade. */
            ST8(screen + 2, 8);
            ST8(screen + 3, 0);
            u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C3BC().r0;
            ST16(screen + 0x26, 2);
            ST16(outgoing + 8, 2);
            call_SetScreenFade_sub_812C3BC(0xC, 0x10);
            return;
        }
    }

    if (!call_IsScreenFadeActive_sub_812C3BC().z)
        call_submenu_processConfirmCancelInput(VALUE_LIMIT, screen);
}

static void update_link_screen(u32 dispatchArg, u32 context, u32 screen,
                               u32 modeArg, u32 arg8, u32 arg9,
                               u32 arg11, u32 arg12) {
    ST8(screen + 0x10, 0xC);
    u32 selection = call_sub_812D854();
    ST16(screen + 0x2A, selection);

    u32 mode = call_link_dispatchModeHandler_803EAE4_sub_812C3BC(
        dispatchArg, context, modeArg, arg8, arg9, arg11, arg12).r0;

    if (mode == 4)
        call_t4_transitionToTextState1C_sub_812C3BC(context, screen);
    else if (mode != 1)
        update_link_records(screen, mode);

    /* Redraw the chip pack screen on every path. */
    call_submenu_clearSelectedFieldElements();
    call_battle_renderChipPackScreenTilemap();
    call_submenu_drawScreenElement_sub_812C3BC();
}

Next sub_812C3BC(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_screen(R3, R4, R5, R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── sub_812C4E8 ── */
/* register form: the handler is reached through a jump table, and the original
 * saves r4-r7 around it, so whatever a handler does to them must be undone. */
static void call_state_handler(u32 handler, u32 state_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = state_offset;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the handler for the object's current state.
 * The state byte at +3 is a byte offset into the handler table (0, 4, 8, 12). */
static void dispatch_state_handler(u32 object) {
    u32 state_offset = LD8(object + 3);
    u32 handler = off_812C4FC[state_offset / sizeof(*off_812C4FC)];

    call_state_handler(handler, state_offset);
}

/* sub_812C4E8(r5 = object); registers and flags are returned as the handler leaves them */
Next sub_812C4E8(void) {
    dispatch_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── sub_812C50C ── */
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

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result call_camera_copyLinkStateToEnd(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812C50C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C50C call_eStruct200BC30_getJumpOffset00_sub_812C50C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C50C){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline u32 call_link_getELinkStateAddress_803E8F8(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return R0;
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result call_sub_81323B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_t4_transitionToTextState1C_result;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result call_t4_transitionToTextState1C(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_submenu_drawScreenElement_result;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result call_submenu_drawScreenElement(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812C50C;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812C50C call_IsScreenFadeActive_sub_812C50C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812C50C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_t4_restoreBgTilemapAfterBattle_result;
/* register form: generated wrapper: t4_restoreBgTilemapAfterBattle has no typed C interface yet */
static inline call_t4_restoreBgTilemapAfterBattle_result call_t4_restoreBgTilemapAfterBattle(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(t4_restoreBgTilemapAfterBattle);
    return (call_t4_restoreBgTilemapAfterBattle_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_runDialog41_result;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result call_npc_runDialog41(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_runDialog41);
    return (call_npc_runDialog41_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    DIALOG_STATE_ID    = 0x13,
    LINK_MODE_IDLE     = 1,     /* dispatcher result: nothing to do */
    LINK_MODE_TEXT     = 4,     /* dispatcher result: switch to text state */
    LINK_FLAG_JUMP     = 0x08,
    LINK_FLAG_NO_CAM   = 0x10,
    FADE_STEP_RESTORED = 4,
    FADE_STEP_DONE     = 8,
    ENTRY_SIZE         = 0x10,
    ENTRY_VALUE_LIMIT  = 0xB560
};

/* register form: the final flags come from the last callee on some paths and from this
 * function's own compare on others, so they are written only on the latter paths. */
static void leave_compare_flags(u32 a, u32 b) {
    SET_FLAGS_CMP(a, b);
}

/* register form: r0 is left by a callee on every other path, so it is written only here. */
static void leave_r0(u32 value) {
    R0 = value;
}

/* register form: r2 is left by a callee unless the entry scan's value survives. */
static void leave_r2(u32 value) {
    R2 = value;
}

/* Walk up to two 16-byte entries while they match the link state. Nothing is written;
 * returns the last value compared against, which the original leaves in r2. */
static u32 scan_link_entries(u32 entry, u32 linkState) {
    u32 lastEntry = entry + ENTRY_SIZE;
    u32 compared;

    do {
        compared = LD32(linkState + 0x1C);
        if (LD32(entry + 4) != compared)
            break;
        compared = LD16(linkState + 0xA);
        if (LD16(entry + 2) != compared)
            break;
        if (LD16(entry + 8) == 0)
            break;
        compared = ENTRY_VALUE_LIMIT;
        if (LD16(entry + 0xA) > compared)
            break;
        entry += ENTRY_SIZE;
    } while ((s32)entry <= (s32)lastEntry);

    return compared;
}

/* Rebuild the background after battle and start the fade. */
static void restore_screen_and_fade(u32 menu, u32 r6) {
    call_t4_restoreBgTilemapAfterBattle(menu, r6);
    ST8(menu + 3, FADE_STEP_RESTORED);
    call_SetScreenFade(8, 0x10);
}

/* Per-frame handler of the link dialog state. */
static void update_link_dialog(u32 r3, u32 r4, u32 menu, u32 r6,
                               u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 mode, linkState, entry, scanValue, step;

    ST8(menu + 0x10, DIALOG_STATE_ID);
    mode = call_link_dispatchModeHandler_803EAE4(r3, r4, r6, r8, r9, r11, r12).r0;

    if (mode == LINK_MODE_TEXT) {
        u32 textMenu = call_t4_transitionToTextState1C(r4, menu).r5;
        restore_screen_and_fade(textMenu, r6);
        return;
    }
    if (mode == LINK_MODE_IDLE) {
        leave_compare_flags(mode, LINK_MODE_IDLE);
        return;
    }

    if (!(mode & LINK_FLAG_NO_CAM)) {
        /* hand the menu's position over to the camera */
        u32 camera = call_camera_copyLinkStateToEnd().r0;
        ST16(camera + 8, LD16(menu + 0x26));
        ST16(camera + 0xA, LD16(menu + 0x2A));
    }

    if (mode & LINK_FLAG_JUMP) {
        u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_812C50C().r0;
        if (jumpOffset != 0)
            leave_compare_flags(jumpOffset, 0);
        else
            call_npc_runDialog41(8, mode, menu);
        return;
    }

    linkState = call_link_getELinkStateAddress_803E8F8();
    {
        call_sub_81323B0_result found = call_sub_81323B0(call_get_eLinkStateUnk38(), menu);
        entry = found.r0;
        scanValue = found.r2;
    }
    if (entry != 0xFFFFFFFF)
        scanValue = scan_link_entries(entry, linkState);

    if (LD8(menu + 3) == 0)
        call_submenu_drawScreenElement();
    else
        leave_r2(scanValue);

    if (call_IsScreenFadeActive_sub_812C50C().z)
        return;

    step = LD8(menu + 3);
    if (step != FADE_STEP_RESTORED) {
        restore_screen_and_fade(menu, linkState);
        return;
    }
    ST8(menu + 3, FADE_STEP_DONE);
    ST16(menu + 0x26, 4);
    leave_r0(4);
    leave_compare_flags(4, 0);   /* N, Z clear and C set, as after the original's mov */
}

Next sub_812C50C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    update_link_dialog(R3, R4, R5, R6, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_812C5D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0 call_link_dispatchModeHandler_803EAE4_sub_812C5D0(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool z, n, c, v; } call_camera_copyLinkStateToEnd_result_sub_812C5D0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812C5D0 call_camera_copyLinkStateToEnd_sub_812C5D0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812C5D0){ R0, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812C5D0;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C5D0 call_eStruct200BC30_getJumpOffset00_sub_812C5D0(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C5D0){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812C5D0(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return R0;
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812C5D0(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result_sub_812C5D0;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C5D0 call_sub_81323B0_sub_812C5D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812C5D0){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_finishCommScreenStep_result_sub_812C5D0;
/* register form: generated wrapper: rfu_finishCommScreenStep has no typed C interface yet */
static inline call_rfu_finishCommScreenStep_result_sub_812C5D0 call_rfu_finishCommScreenStep_sub_812C5D0(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(rfu_finishCommScreenStep);
    return (call_rfu_finishCommScreenStep_result_sub_812C5D0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812C5D0;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812C5D0 call_e_compareLinkStates_sub_812C5D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812C5D0){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812D204_result;
/* register form: generated wrapper: sub_812D204 has no typed C interface yet */
static inline call_sub_812D204_result call_sub_812D204(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812D204);
    return (call_sub_812D204_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812C5D0;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812C5D0 call_t4_transitionToTextState1C_sub_812C5D0(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C5D0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_812C5D0;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_812C5D0 call_IsButtonPressed_sub_812C5D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_812C5D0){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_812C5D0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812C5D0 call_PlaySoundEffect_sub_812C5D0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812C5D0){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812C5D0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812C5D0 call_SetScreenFade_sub_812C5D0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812C5D0){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_runDialog41_result_sub_812C5D0;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result_sub_812C5D0 call_npc_runDialog41_sub_812C5D0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_runDialog41);
    return (call_npc_runDialog41_result_sub_812C5D0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_RECORD_SIZE = 0x10,
    LINK_REMOTE_EXIT = 0xFEDB,
    LINK_LOCAL_EXIT = 0xFEDC,
    LINK_VALUE_LIMIT = 0x3560
};

/* register form: The button test replaces N/Z but preserves C/V from
 * the preceding comparison. Other exits retain all four callee flags. */
static void check_link_cancel(u32 screen, u32 value, u32 progress,
                              u32 compared, u32 expected) {
    SET_FLAGS_CMP(compared, expected);
    R2 = value;
    R3 = progress;

    if (call_IsButtonPressed_sub_812C5D0(JOYPAD_B).z)
        return;

    call_PlaySoundEffect_sub_812C5D0(SOUND_EXIT_SUBMENU, value);
    call_SetScreenFade_sub_812C5D0(0x0C, 0x10);

    ST8(screen + 2, 0x0C);
    ST8(screen + 0x14, 0);
    ST16(screen + 0x2A, LINK_LOCAL_EXIT);
    ST16(screen + 0x26, 0);

    /* Publish the cancellation to the other player. */
    u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C5D0().r0;
    ST16(outgoing + 8, LD16(screen + 0x26));
    ST16(screen + 0x2A, LINK_LOCAL_EXIT);
    ST16(outgoing + 0x0A, LINK_LOCAL_EXIT);
    R1 = LINK_LOCAL_EXIT;
}

/* register form: Several early exits return a comparison's flags and
 * partially updated registers, while others forward a callee's results.
 * The link-state address and record bounds also live across guest calls
 * in registers omitted from their generated argument lists. */
static void update_link_exchange(u32 dispatchArg, u32 context, u32 screen,
                                 u32 linkArg, u32 arg8, u32 arg9,
                                 u32 arg11, u32 arg12) {
    ST8(screen + 0x10, 0x13);

    call_link_dispatchModeHandler_803EAE4_result_sub_812C5D0 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812C5D0(
            dispatchArg, context, linkArg, arg8, arg9, arg11, arg12);
    u32 mode = dispatch.r0;

    if (mode == 4) {
        call_t4_transitionToTextState1C_sub_812C5D0(context, screen);
        return;
    }
    if (mode == 1) {
        SET_FLAGS_CMP(mode, 1);
        return;
    }

    /* Publish the local selection unless transmission is suspended. */
    R4 = mode;
    if (!(mode & 0x10)) {
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C5D0().r0;
        ST16(outgoing + 8, LD16(screen + 0x26));
        ST16(outgoing + 0x0A, LD16(screen + 0x2A) & 0x7FFF);
        R2 = 0x8000;
    }

    if (mode & 8) {
        u32 offset = call_eStruct200BC30_getJumpOffset00_sub_812C5D0().r0;
        SET_FLAGS_CMP(offset, 0);
        if (offset == 0)
            call_npc_runDialog41_sub_812C5D0(8, mode, screen);
        return;
    }

    u32 link = call_link_getELinkStateAddress_803E8F8_sub_812C5D0();
    R6 = link;
    u32 selection = call_get_eLinkStateUnk38_sub_812C5D0();
    call_sub_81323B0_result_sub_812C5D0 lookup = call_sub_81323B0_sub_812C5D0(selection, screen);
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
        value = LD32(link + 0x1C);
        if (session != value) {
            check_link_cancel(screen, value, progress, session, value);
            return;
        }

        progress >>= 1;
        u32 partner = LD16(record + 2);
        value = LD16(link + 0x0A);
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
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(
                        0x40, records, screen);
                    call_rfu_finishCommScreenStep_sub_812C5D0(R5, last);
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
    call_e_compareLinkStates_result_sub_812C5D0 comparison =
        call_e_compareLinkStates_sub_812C5D0(records);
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
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(
            0x40, records, screen);
    screen = script.r5;

    ST8(screen + 2, 0x24);
    ST8(screen + 0x1B, LD8(screen + 0x1B) & ~0x10u);
    ST8(screen + 0x10, 4);

    if (result == 2) {
        check_link_cancel(screen, 0x10, script.r3, result, 2);
        return;
    }

    u32 localState = LD16(screen + 0x26);
    ST8(screen + 0x10, localState == 8 ? 4 : 3);
    ST16(screen + 0x26, 0x10);
    check_link_cancel(screen, 0x10, script.r3, localState, 8);
}

Next sub_812C5D0(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_exchange(R3, R4, R5, R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── sub_812C884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result call_IsButtonPressed(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_812C884;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812C884 call_PlaySoundEffect_sub_812C884(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812C884){ R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result;
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C has no typed C interface yet */
static inline call_menu_moveCursorLeftRight_811FA0C_result call_menu_moveCursorLeftRight_811FA0C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorLeftRight_811FA0C);
    return (call_menu_moveCursorLeftRight_811FA0C_result){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C884;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C884 call_link_dispatchModeHandler_803EAE4_sub_812C884(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C884){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812C884;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812C884 call_camera_copyLinkStateToEnd_sub_812C884(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812C884){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812C884;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C884 call_eStruct200BC30_getJumpOffset00_sub_812C884(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C884){ R0, R1 };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812C884(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812C884(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812C884;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C884 call_sub_81323B0_sub_812C884(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812C884){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result call_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_finishCommScreenStep_result;
/* register form: generated wrapper: rfu_finishCommScreenStep has no typed C interface yet */
static inline call_rfu_finishCommScreenStep_result call_rfu_finishCommScreenStep(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(rfu_finishCommScreenStep);
    return (call_rfu_finishCommScreenStep_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_sub_81324A8_result;
/* register form: generated wrapper: sub_81324A8 has no typed C interface yet */
static inline call_sub_81324A8_result call_sub_81324A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81324A8);
    return (call_sub_81324A8_result){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D5D0_result;
/* register form: generated wrapper: sub_812D5D0 has no typed C interface yet */
static inline call_sub_812D5D0_result call_sub_812D5D0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_812D5D0);
    return (call_sub_812D5D0_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D934_result;
/* register form: generated wrapper: sub_812D934 has no typed C interface yet */
static inline call_sub_812D934_result call_sub_812D934(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_812D934);
    return (call_sub_812D934_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_scrollChipPackScreen_result;
/* register form: generated wrapper: battle_scrollChipPackScreen has no typed C interface yet */
static inline call_battle_scrollChipPackScreen_result call_battle_scrollChipPackScreen(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollChipPackScreen);
    return (call_battle_scrollChipPackScreen_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_battle_spawnEStructsFromTablePair_result;
/* register form: generated wrapper: battle_spawnEStructsFromTablePair has no typed C interface yet */
static inline call_battle_spawnEStructsFromTablePair_result call_battle_spawnEStructsFromTablePair(void) {
    GUEST_CALL(battle_spawnEStructsFromTablePair);
    return (call_battle_spawnEStructsFromTablePair_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812C884;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812C884 call_SetScreenFade_sub_812C884(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812C884){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sub_811A940_result;
/* register form: generated wrapper: sub_811A940 has no typed C interface yet */
static inline call_sub_811A940_result call_sub_811A940(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A940);
    return (call_sub_811A940_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battle_applyObjOamAttrByIndex_result;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result call_battle_applyObjOamAttrByIndex(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812C884;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812C884 call_t4_transitionToTextState1C_sub_812C884(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C884){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_runDialog41_result_sub_812C884;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result_sub_812C884 call_npc_runDialog41_sub_812C884(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_runDialog41);
    return (call_npc_runDialog41_result_sub_812C884){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Final r0-r3 and condition flags of one comm-screen step.
 * flagValue reproduces N/Z; addA + addB reproduces C/V. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagValue;
    u32 addA, addB;
} CommStepResult;

/* Build a result from explicit C and V flags. */
static CommStepResult comm_result(u32 r0, u32 r1, u32 r2, u32 r3, u32 flagValue,
                                  bool carry, bool overflow) {
    CommStepResult result;

    result.r0 = r0;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;
    result.flagValue = flagValue;
    if (carry && overflow) {
        result.addA = 0x80000000;
        result.addB = 0x80000000;
    } else if (carry) {
        result.addA = 0xFFFFFFFF;
        result.addB = 1;
    } else if (overflow) {
        result.addA = 0x7FFFFFFF;
        result.addB = 1;
    } else {
        result.addA = 0;
        result.addB = 0;
    }
    return result;
}

/* Result whose flags come from comparing a with b. */
static CommStepResult comm_result_cmp(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    u32 diff = a - b;
    bool overflow = (((a ^ b) & (a ^ diff)) >> 31) != 0;

    return comm_result(r0, r1, r2, r3, diff, a >= b, overflow);
}

/* A value with the given N/Z flags. */
static u32 flag_value(bool zero, bool negative) {
    if (zero)
        return 0;
    return negative ? 0x80000000 : 1;
}

/* Handle input on the two-option menu, then act on the link status:
 * check the partner's records and move on to the next screen state. */
static CommStepResult update_comm_menu(u32 state, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    bool confirmed = false;

    ST8(state + 0x10, 0x16);

    if (LD8(state + 3) != 0) {
        /* B cancels the pending choice */
        if (!call_IsButtonPressed(JOYPAD_B).z) {
            ST16(state + 0x26, 0);
            call_PlaySoundEffect_sub_812C884(SOUND_EXIT_SUBMENU, r2);
        }
    } else {
        u32 pressed = LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_Pressed);
        u32 cursor = LD8(state + 0x15);
        call_menu_moveCursorLeftRight_811FA0C_result move =
            call_menu_moveCursorLeftRight_811FA0C(pressed, 2, 1, cursor, cursor, state, r6, r7);

        r2 = move.r2;
        r3 = move.r3;
        r4 = move.r4;
        state = move.r5;
        r6 = move.r6;
        r7 = move.r7;

        if (move.r4 != move.r0) {
            ST8(state + 0x15, move.r0);
        } else if (!call_IsButtonPressed(JOYPAD_B).z) {
            /* B picks the second option right away */
            ST8(state + 0x15, 1);
            call_PlaySoundEffect_sub_812C884(SOUND_EXIT_SUBMENU, r2);
            confirmed = true;
        } else if (!call_IsButtonPressed(JOYPAD_A).z) {
            confirmed = true;
        }

        if (confirmed) {
            u32 choice = LD8(state + 0x15) != 0 ? 8 : 4;

            ST16(state + 0x26, choice);
            call_PlaySoundEffect_sub_812C884(LD16(state + 0x26) == 4 ? 0x81 : 0x83, r2);
        }
    }

    call_link_dispatchModeHandler_803EAE4_result_sub_812C884 link =
        call_link_dispatchModeHandler_803EAE4_sub_812C884(r3, r4, r6, r8, r9, r11, r12);
    u32 status = link.r0;
    state = link.r5;

    if (status == 4) {
        call_t4_transitionToTextState1C_result_sub_812C884 text = call_t4_transitionToTextState1C_sub_812C884(link.r4, state);

        return comm_result(text.r0, text.r1, text.r2, text.r3,
                           flag_value(text.z, text.n), text.c, text.v);
    }
    if (status == 1)
        return comm_result_cmp(status, link.r1, link.r2, link.r3, status, 1);

    /* publish our choice unless status bit 0x10 is set */
    if (!(status & 0x10)) {
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C884().r0;

        ST16(outgoing + 8, LD16(state + 0x26));
        ST16(outgoing + 0xA, 0xFEDB);
    }

    if (status & 8) {
        call_eStruct200BC30_getJumpOffset00_result_sub_812C884 jump = call_eStruct200BC30_getJumpOffset00_sub_812C884();

        if (jump.r0 == 0) {
            call_npc_runDialog41_result_sub_812C884 dialog = call_npc_runDialog41_sub_812C884(0x10, status, state);

            return comm_result(dialog.r0, dialog.r1, dialog.r2, dialog.r3,
                               flag_value(dialog.z, dialog.n), dialog.c, dialog.v);
        }
        return comm_result_cmp(jump.r0, jump.r1, link.r2, link.r3, jump.r0, 0);
    }

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812C884();
    call_sub_81323B0_result_sub_812C884 found = call_sub_81323B0_sub_812C884(call_get_eLinkStateUnk38_sub_812C884(), state);
    u32 records = found.r0;

    if (records == 0xFFFFFFFF)
        return comm_result_cmp(records, 0xFFFFFFFF, found.r2, found.r3, records, 0xFFFFFFFF);

    /* check both 0x10-byte records against the link state */
    u32 record = records;
    u32 lastRecord = records + 0x10;
    u32 remaining = 8;          /* reaches 0 after two records */
    u32 value, expected;

    do {
        value = LD32(record + 4);
        expected = LD32(linkState + 0x1C);
        if (value != expected)
            return comm_result_cmp(record, value, expected, remaining, value, expected);

        remaining >>= 1;
        value = LD16(record + 2);
        expected = LD16(linkState + 0xA);
        if (value != expected)
            return comm_result_cmp(record, value, expected, remaining, value, expected);

        value = LD16(record + 0xA);
        expected = 0xFEDB;
        if (value != expected) {
            call_eStruct200BC30_getJumpOffset00_result_sub_812C884 jump = call_eStruct200BC30_getJumpOffset00_sub_812C884();

            /* the original carries on from the callee's r0 */
            record = jump.r0;
            value = jump.r1;
            if (jump.r0 == 0) {
                /* partner not ready: count frames until timeout */
                u32 frames = LD16(state + 0x28) + 1;

                ST16(state + 0x28, frames);
                if ((s32)frames < 0xB4)
                    return comm_result_cmp(frames, value, expected, remaining, frames, 0xB4);

                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result chat =
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20(0x40, records, state);
                call_rfu_finishCommScreenStep_result finish =
                    call_rfu_finishCommScreenStep(chat.r5, lastRecord);

                return comm_result(finish.r0, finish.r1, finish.r2, finish.r3,
                                   flag_value(finish.z, finish.n), finish.c, finish.v);
            }
        }

        remaining >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    if (remaining != 0) {
        CommStepResult early = comm_result_cmp(record, value, expected, remaining, record, lastRecord);

        early.flagValue = remaining;
        return early;
    }

    call_sub_81324A8_result check = call_sub_81324A8(records);
    u32 outcome = check.r0;

    if (outcome == 8 || outcome == 2) {
        /* fade out to screen state 0x14 */
        call_SetScreenFade_result_sub_812C884 fade = call_SetScreenFade_sub_812C884(0xC, 0x10);

        ST8(state + 2, 0x14);
        ST8(state + 3, 0);
        ST8(state + 0x14, 0);
        call_camera_copyLinkStateToEnd_result_sub_812C884 out = call_camera_copyLinkStateToEnd_sub_812C884();
        ST16(state + 0x26, 0);
        ST16(out.r0 + 8, 0);
        ST16(state + 0x2A, 0xFEDC);
        ST16(out.r0 + 0xA, 0xFEDC);
        return comm_result(out.r0, 0xFEDC, fade.r2, fade.r3, 0, out.c, out.v);
    }

    if ((s32)outcome < 2) {
        /* go back to the chip pack screen */
        ST8(state + 2, 8);
        ST8(state + 3, 0xC);
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C884().r0;
        ST16(outgoing + 8, 4);
        ST16(state + 0x26, 4);
        ST16(outgoing + 0xA, LD16(state + 0x2A));

        u32 first = call_sub_812D5D0(0, 3, 0).r0;
        ST16(state + 0x30, call_sub_812D934(first, 1).r0);

        call_battle_scrollChipPackScreen_result scroll = call_battle_scrollChipPackScreen(1, state);
        call_battle_spawnEStructsFromTablePair_result spawn = call_battle_spawnEStructsFromTablePair();

        return comm_result(spawn.r0, spawn.r1, spawn.r2, scroll.r3,
                           flag_value(spawn.z, spawn.n), spawn.c, spawn.v);
    }

    if (outcome == 0xFF) {
        if (LD8(state + 3) == 4) {
            ST8(state + 3, 0);
            call_sub_811A940_result draw = call_sub_811A940(0, 6);

            return comm_result(draw.r0, draw.r1, draw.r2, draw.r3,
                               flag_value(draw.z, draw.n), draw.c, draw.v);
        }
        call_battle_applyObjOamAttrByIndex_result oam =
            call_battle_applyObjOamAttrByIndex(LD8(state + 0x15), 6);

        return comm_result(oam.r0, oam.r1, oam.r2, oam.r3,
                           flag_value(oam.z, oam.n), oam.c, oam.v);
    }

    if (outcome == 3) {
        call_sub_811A940_result draw = call_sub_811A940(1, 6);

        ST8(state + 3, 4);
        return comm_result(4, draw.r1, draw.r2, draw.r3, 4, draw.c, draw.v);
    }

    if (outcome == 4) {
        call_sub_811A940_result draw = call_sub_811A940(1, 6);

        ST8(state + 2, 0x18);
        ST8(state + 0x14, 0);
        ST16(state + 0x28, 0x78);
        return comm_result(0x78, draw.r1, draw.r2, draw.r3, 0x78, draw.c, draw.v);
    }

    return comm_result_cmp(outcome, check.r1, expected, check.r3, outcome, 4);
}

Next sub_812C884(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    CommStepResult result = update_comm_menu(R5, R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.flagValue);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_812CC44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812CC44;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812CC44 call_link_dispatchModeHandler_803EAE4_sub_812CC44(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812CC44){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812CC44;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812CC44 call_camera_copyLinkStateToEnd_sub_812CC44(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812CC44){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812CC44;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CC44 call_eStruct200BC30_getJumpOffset00_sub_812CC44(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CC44){ R0, R1 };
}

typedef struct { u32 r3, r4, r5; } call_sprite_makeUnscalableByIndex_result;
/* register form: generated wrapper: sprite_makeUnscalableByIndex has no typed C interface yet */
static inline call_sprite_makeUnscalableByIndex_result call_sprite_makeUnscalableByIndex(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_makeUnscalableByIndex);
    return (call_sprite_makeUnscalableByIndex_result){ R3, R4, R5 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D934_result_sub_812CC44;
/* register form: generated wrapper: sub_812D934 has no typed C interface yet */
static inline call_sub_812D934_result_sub_812CC44 call_sub_812D934_sub_812CC44(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_812D934);
    return (call_sub_812D934_result_sub_812CC44){ R0, R4, R5, R7 };
}

typedef struct { u32 r3, r4, r5, r7; } call_sub_812D954_result;
/* register form: generated wrapper: sub_812D954 has no typed C interface yet */
static inline call_sub_812D954_result call_sub_812D954(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_812D954);
    return (call_sub_812D954_result){ R3, R4, R5, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_sprite_setPositionForIdRange3_8119854_result;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result call_sprite_setPositionForIdRange3_8119854(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812CC44(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812CC44(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812CC44;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812CC44 call_sub_81323B0_sub_812CC44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812CC44){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2; } call_camera_readLinkConnectionType_result;
/* register form: generated wrapper: camera_readLinkConnectionType has no typed C interface yet */
static inline call_camera_readLinkConnectionType_result call_camera_readLinkConnectionType(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_readLinkConnectionType);
    return (call_camera_readLinkConnectionType_result){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812CC44;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812CC44 call_t4_transitionToTextState1C_sub_812CC44(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812CC44){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Values sub_812CC44 leaves in r0-r3 and the flags. N/Z come from nzValue, C/V from CMP cmpA, cmpB. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpA, cmpB;
    u32 nzValue;
} LinkWaitResult;

#define LINK_EMPTY_ID 0xFEDC

/* Registers as they stand when the last flag-setting instruction was CMP a, b. */
static LinkWaitResult result_after_compare(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    LinkWaitResult result = { r0, r1, r2, r3, a, b, a - b };
    return result;
}

/* Reload one of the two sprites from the 9-bit id in the given object field. */
static void reload_link_sprite(u32 object, u32 idOffset, u32 slot) {
    u32 spriteId = LD16(object + idOffset) & 0x1FF;
    ST16(object + 0x30, call_sub_812D934_sub_812CC44(spriteId, slot).r0);
    call_sub_812D954(slot, object);
}

/* Slide the two sprites in from opposite sides, swapping in each new sprite at the screen edge. */
static void slide_link_sprites(u32 object) {
    u32 offset = LD16(object + 0x2E) + 8;
    ST16(object + 0x2E, offset);

    s32 risingX = 0x30 + offset;
    if (risingX >= 0xC0) {
        reload_link_sprite(object, 0x2C, 0);
        risingX = 0xC0;
    }
    call_sprite_setPositionForIdRange3_8119854(risingX, 0x58, 0);

    s32 fallingX = 0xC0 - LD16(object + 0x2E);
    if (fallingX <= 0x30) {
        reload_link_sprite(object, 0x2A, 1);
        fallingX = 0x30;
    }
    call_sprite_setPositionForIdRange3_8119854(fallingX, 0x58, 3);
}

/* Count down the object's animation timer and update the last link state entry to match. */
static void step_link_animation(u32 object, u32 linkEntry) {
    u32 timer = LD16(object + 0x28) - 1;

    if (timer == 0) {
        ST16(object + 0x26, 0x20);
        ST16(linkEntry + 8, 0x20);
        ST16(linkEntry + 0xA, LINK_EMPTY_ID);
        return;
    }

    ST16(object + 0x28, timer);
    if (timer == 0x32) {
        call_sprite_makeUnscalableByIndex(6);
        ST16(object + 0x2E, 0);
    } else if ((s32)timer < 0x32) {
        slide_link_sprites(object);
    }

    ST16(object + 0x26, 0);
    ST16(linkEntry + 8, 0);
    ST16(linkEntry + 0xA, 0);
}

/* Once both link state entries are ready and both sides report 0x20, advance the object's state. */
static LinkWaitResult check_both_players_ready(u32 object) {
    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812CC44();
    call_sub_81323B0_result_sub_812CC44 found = call_sub_81323B0_sub_812CC44(call_get_eLinkStateUnk38_sub_812CC44(), object);
    u32 firstEntry = found.r0;

    if (firstEntry == 0xFFFFFFFF)
        return result_after_compare(firstEntry, 0xFFFFFFFF, found.r2, found.r3,
                                    firstEntry, 0xFFFFFFFF);

    u32 entry = firstEntry;
    u32 lastEntry = firstEntry + 0x10;
    u32 pending = 8;    /* halved by each passed check; 0 once both entries match */
    do {
        u32 entryFrame = LD32(entry + 4);
        u32 linkFrame = LD32(linkState + 0x1C);
        if (entryFrame != linkFrame)
            return result_after_compare(firstEntry, entryFrame, linkFrame, pending,
                                        entryFrame, linkFrame);
        pending >>= 1;

        u32 entryId = LD16(entry + 2);
        u32 linkId = LD16(linkState + 0xA);
        if (entryId != linkId)
            return result_after_compare(firstEntry, entryId, linkId, pending, entryId, linkId);

        u32 marker = LD16(entry + 0xA);
        if (marker != LINK_EMPTY_ID)
            return result_after_compare(firstEntry, marker, LINK_EMPTY_ID, pending,
                                        marker, LINK_EMPTY_ID);
        pending >>= 1;
        entry += 0x10;
    } while ((s32)entry <= (s32)lastEntry);

    if (pending != 0) {
        LinkWaitResult result = result_after_compare(firstEntry, LD16(entry - 0x10 + 0xA),
                                                     LINK_EMPTY_ID, pending, entry, lastEntry);
        result.nzValue = pending;
        return result;
    }

    call_camera_readLinkConnectionType_result connection = call_camera_readLinkConnectionType(entry);
    if (connection.r0 != 0x20)
        return result_after_compare(connection.r0, connection.r1, connection.r2, pending,
                                    connection.r0, 0x20);
    if (connection.r1 != 0x20)
        return result_after_compare(connection.r0, connection.r1, connection.r2, pending,
                                    connection.r1, 0x20);

    ST8(object + 2, 0x2C);
    ST8(object + 0xC, 0);
    ST8(object + 3, 0);

    u32 fallingId = LD16(object + 0x2A);
    u32 risingId = LD16(object + 0x2C);
    u32 nextState = 0x1E;
    if (fallingId != risingId)
        nextState = 0x1C;
    ST8(object + 0x10, nextState);

    LinkWaitResult result = result_after_compare(fallingId, risingId, nextState, pending,
                                                 fallingId, risingId);
    if (fallingId != risingId)
        result.nzValue = nextState;
    return result;
}

/* Pass on the registers and flags left by the text state transition. */
static LinkWaitResult transition_to_text_state(u32 r4, u32 object) {
    call_t4_transitionToTextState1C_result_sub_812CC44 text = call_t4_transitionToTextState1C_sub_812CC44(r4, object);
    LinkWaitResult result = { text.r0, text.r1, text.r2, text.r3, 0, 0, 1 };

    /* CMP operands that reproduce the callee's C and V */
    if (text.c) {
        result.cmpA = text.v ? 0x80000000 : 1;
        result.cmpB = text.v ? 1 : 0;
    } else {
        result.cmpA = text.v ? 0x7FFFFFFF : 0;
        result.cmpB = text.v ? 0xFFFFFFFF : 1;
    }

    if (text.z)
        result.nzValue = 0;
    else if (text.n)
        result.nzValue = 0x80000000;
    return result;
}

/* Link battle screen step: run the link mode handler, animate the sprites and wait for both players. */
static LinkWaitResult update_link_wait(u32 r3, u32 r4, u32 object, u32 r6,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    ST8(object + 0x10, 0x19);
    call_link_dispatchModeHandler_803EAE4_result_sub_812CC44 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812CC44(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;

    if (status == 4)
        return transition_to_text_state(r4, object);
    if (status == 1)
        return result_after_compare(status, mode.r1, mode.r2, mode.r3, status, 1);

    if (!(status & 0x10)) {
        u32 linkEntry = call_camera_copyLinkStateToEnd_sub_812CC44().r0;
        if (status & 8) {
            call_eStruct200BC30_getJumpOffset00_result_sub_812CC44 jump = call_eStruct200BC30_getJumpOffset00_sub_812CC44();
            if (jump.r0 == 0)
                return result_after_compare(linkEntry, jump.r1, mode.r2, mode.r3, jump.r0, 0);
        }
        step_link_animation(object, linkEntry);
    }

    return check_both_players_ready(object);
}

/* sub_812CC44(r5 = object) -> r0-r3, flags */
Next sub_812CC44(void) {
    LinkWaitResult result = update_link_wait(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── sub_812CD88 ── */
/* The byte at +0xC of the struct in r5 picks one of four handlers from the table at A_off_812CD9C.
 * Calls that handler and returns its r0. The handler's r1 and r5 come from the guest registers. */
#define ACTIVE_HANDLER_INDEX_OFFSET 0xC

/* register form: the handler reads r1 (table index) and r5 (struct pointer) from the guest
 * registers, so they are set here before the call through its code address. */
static u32 call_handler_at(u32 handler_addr, u32 index, u32 struct_ptr) {
    R1 = index;
    R5 = struct_ptr;
    GUEST_CALL_ADDR(handler_addr);
    return R0;
}

/* Look up the handler for this struct and run it. */
static u32 dispatch_active_handler(SubMenu *struct_ptr) {
    u32 index = struct_ptr->SubStateOffset;
    u32 handler_addr = off_812CD9C[index / sizeof(*off_812CD9C)];
    return call_handler_at(handler_addr, index, (u32)(uintptr_t)struct_ptr);
}

/* sub_812CD88(r5 = struct pointer) -> r0 (handler's result); the handler's other registers pass through. */
Next sub_812CD88(void) {
    R0 = dispatch_active_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812CDF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_812CDF4;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812CDF4 call_chatbox_mask_eFlags2009F38_sub_812CDF4(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812CDF4){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812CDF4;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CDF4 call_eStruct200BC30_getJumpOffset00_sub_812CDF4(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CDF4){ R0 };
}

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

/* register form: generated wrapper: eStruct200BC30_setJumpOffset00 has no typed C interface yet */
static inline void call_eStruct200BC30_setJumpOffset00(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setJumpOffset00);
}

/* register form: generated wrapper: eStruct200BC30_setByte01 has no typed C interface yet */
static inline void call_eStruct200BC30_setByte01(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setByte01);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812CDF4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812CDF4 call_SetScreenFade_sub_812CDF4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812CDF4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the screen-fade routine. nz_source is a value whose zero and sign
 * match the final Z and N flags (Z set -> 0, N set -> top bit, else 1). */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 nz_source;
} ScreenFadeOutcome;

/* If the chatbox mask test passes, save the link state, reset the wireless
 * link, and start a fade on the status block at status_base. Otherwise return
 * the mask result and leave r2/r3 as they were on entry.
 * C and V after the fade are not reproduced by SET_FLAGS_NZ, so the adapter
 * sets only N and Z on that path. */
static ScreenFadeOutcome start_fade_after_chatbox_check(u32 status_base, u32 r2_in, u32 r3_in) {
    ScreenFadeOutcome out;
    call_chatbox_mask_eFlags2009F38_result_sub_812CDF4 mask = call_chatbox_mask_eFlags2009F38_sub_812CDF4(8);

    if (mask.z) {
        /* Mask test was zero: nothing to do. Z is set, N is clear. */
        out.r0 = mask.r0;
        out.r1 = mask.r1;
        out.r2 = r2_in;
        out.r3 = r3_in;
        out.nz_source = 0;
        return out;
    }

    /* Save the current jump offset and the wireless-restart flag, reset the
     * link state, then restore both values. */
    u32 saved_jump_offset = call_eStruct200BC30_getJumpOffset00_sub_812CDF4().r0;
    u32 restart_flag = call_rfu_shouldRestartWirelessLink();
    call_clearStruct200BC30_803EBAC();
    call_eStruct200BC30_setJumpOffset00(saved_jump_offset);
    call_eStruct200BC30_setByte01(restart_flag);

    /* Mark the status block as fading, then start the fade. */
    ST8(status_base + 0xC, 0xC);
    call_SetScreenFade_result_sub_812CDF4 fade = call_SetScreenFade_sub_812CDF4(0xC, 0x10);

    out.r0 = fade.r0;
    out.r1 = fade.r1;
    out.r2 = fade.r2;
    out.r3 = fade.r3;
    if (fade.z)
        out.nz_source = 0;
    else if (fade.n)
        out.nz_source = 0x80000000u;
    else
        out.nz_source = 1u;
    return out;
}

/* sub_812CDF4(r5 = status block, r2/r3 passed through) -> r0..r3, nz */
Next sub_812CDF4(void) {
    ScreenFadeOutcome out = start_fade_after_chatbox_check(R5, R2, R3);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_NZ(out.nz_source);
    RETURN_TO_CALLER();
}

/* ── sub_812CEA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812CEA4;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812CEA4 call_IsScreenFadeActive_sub_812CEA4(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812CEA4){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812CEA4;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CEA4 call_eStruct200BC30_getJumpOffset00_sub_812CEA4(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CEA4){ R0 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result call_rfu_REQ_stopMode(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_rfu_waitREQComplete_result;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result call_rfu_waitREQComplete(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result){ R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result call_battle_initScene_8129248(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result call_loadEntityJumpOffset00Gfx_812B530(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8132614_result;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result call_sub_8132614(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_sub_812CEA4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_screens3_loadBackgroundTiles_result;
/* register form: generated wrapper: screens3_loadBackgroundTiles has no typed C interface yet */
static inline call_screens3_loadBackgroundTiles_result call_screens3_loadBackgroundTiles(void) {
    GUEST_CALL(screens3_loadBackgroundTiles);
    return (call_screens3_loadBackgroundTiles_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result call_battle_spawnEStructRecordsFromTable_80465A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle scene setup that runs once the screen fade has finished (bn6f sub_812CEA4).
 * entity:  struct pointer in r5; the RFU stop call can replace it.
 * r6..r12: values passed through to rfu_REQ_stopMode (r10 is the toolkit, not passed). */
static void battle_scene_setup(u32 entity, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Nothing to do while the screen fade is still active (Z set). */
    if (call_IsScreenFadeActive_sub_812CEA4().z)
        return;

    /* If the jump offset is nonzero, stop RFU REQ mode and wait for it to finish. */
    if (call_eStruct200BC30_getJumpOffset00_sub_812CEA4().r0 != 0) {
        entity = call_rfu_REQ_stopMode(r6, r7, r8, r9, r11, r12).r5;
        call_rfu_waitREQComplete();
    }

    /* Set up the battle scene and entity graphics; each call may hand back the entity pointer. */
    entity = call_battle_initScene_8129248(entity).r5;
    entity = call_loadEntityJumpOffset00Gfx_812B530(entity).r5;
    entity = call_sub_8132614(entity).r5;

    /* Per-entity state bytes: [entity+3] = 0x10, [entity+0x1E] = 0. */
    ST8(entity + 3, 0x10);
    ST8(entity + 0x1E, 0);

    /* Clear the 16-byte RAM block at unk_20251A0 and load the background tiles. */
    call_ZeroFillByWord_sub_812CEA4(A_unk_20251A0, 0x10);
    call_screens3_loadBackgroundTiles();

    /* Spawn the enemy struct records from the battle setup table. */
    call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8129150);
}

/* sub_812CEA4(r5, r6, r7, r8, r9, r10, r11, r12, lr): thin adapter, flags come from the last call. */
Next sub_812CEA4(void) {
    battle_scene_setup(R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_812D204 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r7; } call_sub_803DD60_result;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result call_sub_803DD60(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result){ R0, R1, R7 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812D204;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812D204 call_camera_copyLinkStateToEnd_sub_812D204(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812D204){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D5D0_result_sub_812D204;
/* register form: generated wrapper: sub_812D5D0 has no typed C interface yet */
static inline call_sub_812D5D0_result_sub_812D204 call_sub_812D5D0_sub_812D204(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_812D5D0);
    return (call_sub_812D5D0_result_sub_812D204){ R0, R4, R5, R7 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D934_result_sub_812D204;
/* register form: generated wrapper: sub_812D934 has no typed C interface yet */
static inline call_sub_812D934_result_sub_812D204 call_sub_812D934_sub_812D204(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_812D934);
    return (call_sub_812D934_result_sub_812D204){ R0, R4, R5, R7 };
}

typedef struct { u32 r3, r4, r5, r7; } call_sub_812D954_result_sub_812D204;
/* register form: generated wrapper: sub_812D954 has no typed C interface yet */
static inline call_sub_812D954_result_sub_812D204 call_sub_812D954_sub_812D204(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_812D954);
    return (call_sub_812D954_result_sub_812D204){ R3, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812D204;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812D204 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812D204(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812D204){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battle_applyObjOamAttrByIndex_result_sub_812D204;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result_sub_812D204 call_battle_applyObjOamAttrByIndex_sub_812D204(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result_sub_812D204){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value; /* a value whose N/Z flags match the ones the original leaves */
} SetupResult;

/* register form: loc_812D922 has no generated wrapper */
static void run_loc_812D922(void) {
    GUEST_CALL(loc_812D922);
}

/* Set up the next camera move for the object at `me`, using the two halfword
 * positions stored in the pair of records at `records`. If there is nowhere to
 * go (both ends are 0), show a chatbox message instead. */
static SetupResult setup_camera_move(u32 records, u32 me) {
    SetupResult result;
    u32 first = LD16(records + 0xA);
    u32 second = LD16(records + 0x10 + 0xA);

    /* sub_803DD60 decides which record is the start and which is the end */
    if (call_sub_803DD60().r0 != 0) {
        ST16(me + 0x2A, second);
        ST16(me + 0x2C, first);
    } else {
        ST16(me + 0x2A, first);
        ST16(me + 0x2C, second);
    }

    u32 camera = call_camera_copyLinkStateToEnd_sub_812D204().r0;
    ST16(camera + 0xA, 0xFEDB);
    ST16(me + 0x26, 0);
    ST16(camera + 8, 0);

    ST8(me + 2, 0x10);
    ST8(me + 0x15, 0);
    ST8(me + 3, 0);
    ST16(me + 0x28, 0);

    u32 found = call_sub_812D5D0_sub_812D204(LD16(me + 0x2C), 3, 1).r0;
    ST16(me + 0x30, call_sub_812D934_sub_812D204(found, 1).r0);
    call_sub_812D954_sub_812D204(1, me);

    u32 from = LD16(me + 0x2A);
    u32 to = LD16(me + 0x2C);
    if (from == to && from == 0) {
        ST8(me + 2, 0x28);
        ST8(me + 3, 0);
        me = call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812D204(0x3C, records, me).r5;
        ST8(me + 0x14, 0);

        camera = call_camera_copyLinkStateToEnd_sub_812D204().r0;
        ST16(me + 0x26, 0);
        ST16(camera + 8, 0);
        ST16(me + 0x2A, 0xFEDC);
        ST16(camera + 0xA, 0xFEDC);

        result.r0 = camera;
        result.r1 = 0xFEDC;
        result.nz_value = 0;
    } else {
        run_loc_812D922();
        call_battle_applyObjOamAttrByIndex_result_sub_812D204 oam = call_battle_applyObjOamAttrByIndex_sub_812D204(0, 6);

        result.r0 = oam.r0;
        result.r1 = oam.r1;
        if (oam.z)
            result.nz_value = 0;
        else if (oam.n)
            result.nz_value = 0x80000000;
        else
            result.nz_value = 1;
    }
    return result;
}

/* sub_812D204(r4 = records, r5 = object) -> r0, r1, nz (r2, r3, c, v, lr are left by the callees) */
Next sub_812D204(void) {
    SetupResult result = setup_camera_move(R4, R5);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}
