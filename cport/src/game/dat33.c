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

/* commMenu_runSubStateAndUpdateSprites_812C2C0 (0812C2C0): chip-pack section step.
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C320;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C320 call_link_dispatchModeHandler_803EAE4_sub_812C320(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C320){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812C320;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812C320 call_camera_copyLinkStateToEnd_sub_812C320(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812C320){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812C320(void) {
    return (u32)(uintptr_t)eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812C320(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812C320;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C320 call_sub_81323B0_sub_812C320(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C320){ R0, R2, R3, R6 };
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool n; bool c; bool v; } call_IsScreenFadeActive_result_sub_812C320;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812C320 call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812C320){ result, 1, 0, (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_sub_812D298_result;
/* register form: generated wrapper: submenu_initChipPackScreen_812D298 has no typed C interface yet */
static inline call_sub_812D298_result call_sub_812D298(u32 r8) {
    R8 = r8;
    GUEST_CALL(submenu_initChipPackScreen_812D298);
    return (call_sub_812D298_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_clearSelectedFieldElements_result_sub_812C320;
/* register form: generated wrapper: submenu_clearSelectedFieldElements has no typed C interface yet */
static inline call_submenu_clearSelectedFieldElements_result_sub_812C320 call_submenu_clearSelectedFieldElements_sub_812C320(void) {
    GUEST_CALL(submenu_clearSelectedFieldElements);
    return (call_submenu_clearSelectedFieldElements_result_sub_812C320){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812C320;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812C320 call_t4_transitionToTextState1C_sub_812C320(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C320){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Halfword value a partner's record must hold at +0xA, also used as the menu's next value. */
#define LINK_READY_CODE 0xFEDC

/* Results of one update: r0-r3 as left for the caller, plus operands that reproduce the flags
 * (SET_FLAGS_ADD(carryA, carryB) gives C and V, then SET_FLAGS_NZ(nzValue) gives N and Z). */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 nzValue;
    u32 carryA, carryB;
} LinkMenuResult;

static void link_menu_set_flags(LinkMenuResult *result, bool n, bool z, bool c, bool v) {
    result->nzValue = n ? 0x80000000u : !z;
    if (c) {
        result->carryA = v ? 0x80000000u : 0xFFFFFFFFu;
        result->carryB = v ? 0x80000000u : 1u;
    } else {
        result->carryA = v ? 0x7FFFFFFFu : 0u;
        result->carryB = v ? 1u : 0u;
    }
}

/* End on a comparison: r1 and r2 hold the two compared values. */
static void link_menu_end_on_compare(LinkMenuResult *result, u32 a, u32 b) {
    u32 diff = a - b;
    result->r1 = a;
    result->r2 = b;
    link_menu_set_flags(result, (diff >> 31) != 0, diff == 0, a >= b,
                        (((a ^ b) & (a ^ diff)) >> 31) != 0);
}

/* Link menu step: run the link mode handler, then, once both link records match this side and
 * no screen fade is running, advance the menu to its next state. */
static LinkMenuResult link_menu_wait_for_partner(u32 r3, u32 r4, u32 menu, u32 r6,
                                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkMenuResult result;

    ST8(menu + 0x1B, 0);
    ST8(menu + 0x10, 0xC);

    call_link_dispatchModeHandler_803EAE4_result_sub_812C320 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812C320(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;
    result.r0 = mode.r0;
    result.r1 = mode.r1;
    result.r2 = mode.r2;
    result.r3 = mode.r3;

    if (status == 4) {
        call_t4_transitionToTextState1C_result_sub_812C320 text =
            call_t4_transitionToTextState1C_sub_812C320(mode.r4, menu);
        result.r0 = text.r0;
        result.r1 = text.r1;
        result.r2 = text.r2;
        result.r3 = text.r3;
        link_menu_set_flags(&result, text.n, text.z, text.c, text.v);
        return result;
    }
    if (status == 1) {
        link_menu_end_on_compare(&result, status, 1);
        result.r1 = mode.r1;
        result.r2 = mode.r2;
        return result;
    }

    bool carry = false;
    bool overflow = false;
    if (!(status & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812C320 camera = call_camera_copyLinkStateToEnd_sub_812C320();
        ST16(menu + 0x26, 0);
        ST16(camera.result + 8, 0);
        ST16(camera.result + 0xA, LINK_READY_CODE);
        result.r0 = camera.result;
        result.r1 = LINK_READY_CODE;
        carry = camera.c;
        overflow = camera.v;
    }
    if (status & 8) {
        result.r1 = 8;
        link_menu_set_flags(&result, false, false, carry, overflow);
        return result;
    }

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812C320();
    call_sub_81323B0_result_sub_812C320 lookup = call_sub_81323B0_sub_812C320(call_get_eLinkStateUnk38_sub_812C320(), menu);
    u32 record = lookup.r0;
    result.r0 = record;
    result.r2 = lookup.r2;
    result.r3 = lookup.r3;
    if (record == 0xFFFFFFFFu) {
        link_menu_end_on_compare(&result, record, 0xFFFFFFFFu);
        result.r2 = lookup.r2;
        return result;
    }

    /* check the two 16-byte link records; `pending` is shifted out by the matches */
    u32 lastRecord = record + 0x10;
    u32 pending = 8;
    do {
        u32 id = LD32(record + 4);
        u32 ownId = LD32(linkState + 0x1C);
        result.r3 = pending;
        if (id != ownId) {
            link_menu_end_on_compare(&result, id, ownId);
            return result;
        }
        pending >>= 1;
        result.r3 = pending;

        u32 value = LD16(record + 2);
        u32 ownValue = LD16(linkState + 0xA);
        if (value != ownValue) {
            link_menu_end_on_compare(&result, value, ownValue);
            return result;
        }

        u32 code = LD16(record + 0xA);
        if (code != LINK_READY_CODE) {
            link_menu_end_on_compare(&result, code, LINK_READY_CODE);
            return result;
        }
        pending >>= 1;
        result.r3 = pending;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    /* C and V stay as the loop's final pointer comparison left them */
    link_menu_end_on_compare(&result, record, lastRecord);
    result.r1 = LD16(record - 0x10 + 0xA);
    result.r2 = LINK_READY_CODE;
    if (pending != 0) {
        u32 diff = record - lastRecord;
        link_menu_set_flags(&result, (pending >> 31) != 0, false, record >= lastRecord,
                            (((record ^ lastRecord) & (record ^ diff)) >> 31) != 0);
        return result;
    }

    call_IsScreenFadeActive_result_sub_812C320 fade = call_IsScreenFadeActive();
    if (fade.z) {
        result.r0 = fade.result;
        result.r1 = fade.value;
        result.r3 = fade.value2;
        link_menu_set_flags(&result, fade.n, fade.z, fade.c, fade.v);
        return result;
    }

    ST8(menu + 2, 4);
    ST8(menu + 0x14, 0);
    ST16(menu + 0x2A, LINK_READY_CODE);
    call_sub_812D298(mode.r8);
    call_submenu_clearSelectedFieldElements_result_sub_812C320 cleared =
        call_submenu_clearSelectedFieldElements_sub_812C320();
    result.r0 = cleared.r0;
    result.r1 = cleared.r1;
    result.r2 = cleared.r2;
    result.r3 = cleared.r3;
    link_menu_set_flags(&result, cleared.n, cleared.z, cleared.c, cleared.v);
    return result;
}

/* link_waitForBothRecordsDcThenInitChipPack_812C320(r3, r4, r5 = menu state, r6, r8, r9, r11, r12) -> r0-r3, nz, c, v */
Next link_waitForBothRecordsDcThenInitChipPack_812C320(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    LinkMenuResult result = link_menu_wait_for_partner(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1;
    R2 = result.r2, R3 = result.r3;
    SET_FLAGS_ADD(result.carryA, result.carryB);
    SET_FLAGS_NZ(result.nzValue);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── submenu_linkSelectionStep_812C3BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: submenu_getRotatedEntryHalfword_812D854 has no typed C interface yet */
static inline u32 call_sub_812D854(void) {
    GUEST_CALL(submenu_getRotatedEntryHalfword_812D854);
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

typedef struct { Rec_update_link_records_outgoing *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812C3BC;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812C3BC call_camera_copyLinkStateToEnd_sub_812C3BC(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812C3BC){ G(Rec_update_link_records_outgoing, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812C3BC;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C3BC call_eStruct200BC30_getJumpOffset00_sub_812C3BC(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C3BC){ R0 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812C3BC(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812C3BC(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { Rec_update_link_records_records *r0; u32 r2, r3, r6, r7; } call_sub_81323B0_result_sub_812C3BC;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C3BC call_sub_81323B0_sub_812C3BC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C3BC){ G(Rec_update_link_records_records, R0), R2, R3, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result call_e_compareLinkStates(Rec_update_link_records_records *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result){ R0, R3, R4, R5, R6, R7 };
}

void finish_comm_screen_step(Rec_finish_comm_screen_step_commScreen *commScreen, S200BC50 *battle);
/* generated wrapper: rfu_finishCommScreenStep calls its typed function finish_comm_screen_step directly (C values, no guest registers) */
static inline void call_rfu_finishCommScreenStep_sub_812C3BC(u32 commScreen, u32 battle) {
    finish_comm_screen_step(G(Rec_finish_comm_screen_step_commScreen, commScreen), G(S200BC50, battle));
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
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812C3BC call_sub_803DD60_sub_812C3BC(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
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

void t4_enterTextState1C(u32 context, SubMenu *menu);
/* generated wrapper: t4_transitionToTextState1C calls its typed function t4_enterTextState1C directly (C values, no guest registers) */
static inline void call_t4_transitionToTextState1C_sub_812C3BC(u32 context, SubMenu *menu) {
    t4_enterTextState1C(context, menu);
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
static inline call_npc_runDialog41_result_sub_812C3BC call_npc_runDialog41_sub_812C3BC(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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

static void update_link_records(SubMenu *screen, u32 mode) {
    enum {
        RECORD_SIZE = 0x10,
        VALUE_LIMIT = 0xB560,
        EMPTY_VALUE = 0xFEDC
    };

    /* Publish the current communication state and selection. */
    if (!(mode & 0x10)) {
        Rec_update_link_records_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812C3BC().r0;
        outgoing->unk_08 = screen->CursorBPrev;
        outgoing->unk_0A = screen->ListRow;
    }

    if (mode & 8) {
        if (call_eStruct200BC30_getJumpOffset00_sub_812C3BC().r0 == 0)
            call_npc_runDialog41_sub_812C3BC(4, mode, screen);
        return;
    }

    LinkState *link = call_link_getELinkStateAddress_803E8F8_sub_812C3BC();
    Rec_update_link_records_records *records = call_sub_81323B0_sub_812C3BC(call_get_eLinkStateUnk38_sub_812C3BC(), (uintptr_t)screen).r0;
    if (records == 0xFFFFFFFFu)
        return;

    /* Both player records must match the current link session. */
    for (u32 i = 0; i < 2; ++i) {
        Rec_update_link_records_record *record = G(Rec_update_link_records_record, (uintptr_t)records + i * RECORD_SIZE);
        if (record->unk_04 != link->Unk_1c)
            return;
        if (record->unk_02 != link->LinkModeId)
            return;
    }

    u32 second = (uintptr_t)records + RECORD_SIZE;
    if (records->unk_0A <= VALUE_LIMIT &&
        LD16(second + 0xA) <= VALUE_LIMIT) {
        u32 comparison = call_e_compareLinkStates(records).r0;

        if ((s32)comparison <= 2) {
            call_rfu_finishCommScreenStep_sub_812C3BC((uintptr_t)screen, second);
            screen->MenuFlags = screen->MenuFlags | 0x10;
            screen->TextParam = 4;

            if (comparison != 2) {
                screen = G(SubMenu, call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C3BC(
                    0x40, (uintptr_t)records, (uintptr_t)screen).r5);
                screen->TextParam = screen->CursorBPrev == 8 ? 4 : 3;
                screen->CursorBPrev = 0x10;
            }
            return;
        }

        if (comparison != 0xFF) {
            Rec_update_link_records_records *selected = call_sub_803DD60_sub_812C3BC().r0 ? G(Rec_update_link_records_records, second) : records;
            if (selected->unk_0A == EMPTY_VALUE)
                return;

            /* Advance the communication screen and start the fade. */
            screen->JumpOffset02 = 8;
            screen->JumpOffset03 = 0;
            Rec_update_link_records_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812C3BC().r0;
            screen->CursorBPrev = 2;
            outgoing->unk_08 = 2;
            call_SetScreenFade_sub_812C3BC(0xC, 0x10);
            return;
        }
    }

    if (!call_IsScreenFadeActive_sub_812C3BC().z)
        call_submenu_processConfirmCancelInput(VALUE_LIMIT, (uintptr_t)screen);
}

static void update_link_screen(u32 dispatchArg, u32 context, SubMenu *screen,
                               u32 modeArg, u32 arg8, u32 arg9,
                               u32 arg11, u32 arg12) {
    screen->TextParam = 0xC;
    u32 selection = call_sub_812D854();
    screen->ListRow = selection;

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

Next submenu_linkSelectionStep_812C3BC(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_screen(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── submenu_runStateHandler_812C4E8 ── */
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
static void dispatch_state_handler(Rec_dispatch_state_handler_object_2 *object) {
    u32 state_offset = object->unk_03;
    u32 handler = off_812C4FC[state_offset / sizeof(*off_812C4FC)];

    call_state_handler(handler, state_offset);
}

/* submenu_runStateHandler_812C4E8(r5 = object); registers and flags are returned as the handler leaves them */
Next submenu_runStateHandler_812C4E8(void) {
    dispatch_state_handler(G(Rec_dispatch_state_handler_object_2, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateLinkFadeState_812C50C ── */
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

typedef struct { Rec_update_link_dialog_camera *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result call_camera_copyLinkStateToEnd(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result){ G(Rec_update_link_dialog_camera, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812C50C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C50C call_eStruct200BC30_getJumpOffset00_sub_812C50C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C50C){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result call_sub_81323B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7; } call_t4_transitionToTextState1C_result;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result call_t4_transitionToTextState1C(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result){ R2, R3, R4, G(SubMenu, R5), R6, R7 };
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
static inline call_t4_restoreBgTilemapAfterBattle_result call_t4_restoreBgTilemapAfterBattle(SubMenu *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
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
static inline call_npc_runDialog41_result call_npc_runDialog41(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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
static u32 scan_link_entries(u32 entry, Rec_scan_link_entries_linkState *linkState) {
    u32 lastEntry = entry + ENTRY_SIZE;
    u32 compared;

    do {
        compared = linkState->unk_1C;
        if (LD32(entry + 4) != compared)
            break;
        compared = linkState->unk_0A;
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
static void restore_screen_and_fade(SubMenu *menu, u32 r6) {
    call_t4_restoreBgTilemapAfterBattle(menu, r6);
    menu->JumpOffset03 = FADE_STEP_RESTORED;
    call_SetScreenFade(8, 0x10);
}

/* Per-frame handler of the link dialog state. */
static void update_link_dialog(u32 r3, u32 r4, SubMenu *menu, u32 r6,
                               u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 mode; LinkState *linkState; u32 entry, scanValue, step;

    menu->TextParam = DIALOG_STATE_ID;
    mode = call_link_dispatchModeHandler_803EAE4(r3, r4, r6, r8, r9, r11, r12).r0;

    if (mode == LINK_MODE_TEXT) {
        SubMenu *textMenu = call_t4_transitionToTextState1C(r4, menu).r5;
        restore_screen_and_fade(textMenu, r6);
        return;
    }
    if (mode == LINK_MODE_IDLE) {
        leave_compare_flags(mode, LINK_MODE_IDLE);
        return;
    }

    if (!(mode & LINK_FLAG_NO_CAM)) {
        /* hand the menu's position over to the camera */
        Rec_update_link_dialog_camera *camera = call_camera_copyLinkStateToEnd().r0;
        camera->unk_08 = menu->CursorBPrev;
        camera->unk_0A = menu->ListRow;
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
        call_sub_81323B0_result found = call_sub_81323B0(call_get_eLinkStateUnk38(), (uintptr_t)menu);
        entry = found.r0;
        scanValue = found.r2;
    }
    if (entry != 0xFFFFFFFF)
        scanValue = scan_link_entries(entry, G(Rec_scan_link_entries_linkState, linkState));

    if (menu->JumpOffset03 == 0)
        call_submenu_drawScreenElement();
    else
        leave_r2(scanValue);

    if (call_IsScreenFadeActive_sub_812C50C().z)
        return;

    step = menu->JumpOffset03;
    if (step != FADE_STEP_RESTORED) {
        restore_screen_and_fade(menu, (uintptr_t)linkState);
        return;
    }
    menu->JumpOffset03 = FADE_STEP_DONE;
    menu->CursorBPrev = 4;
    leave_r0(4);
    leave_compare_flags(4, 0);   /* N, Z clear and C set, as after the original's mov */
}

Next submenu_updateLinkFadeState_812C50C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    update_link_dialog(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordCodesOrCancelStep_812C5D0 ── */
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

typedef struct { Rec_check_link_cancel_outgoing *r0; u32 r4; bool z, n, c, v; } call_camera_copyLinkStateToEnd_result_sub_812C5D0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812C5D0 call_camera_copyLinkStateToEnd_sub_812C5D0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812C5D0){ G(Rec_check_link_cancel_outgoing, R0), R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812C5D0;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812C5D0 call_eStruct200BC30_getJumpOffset00_sub_812C5D0(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812C5D0){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812C5D0(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812C5D0(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result_sub_812C5D0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C5D0 call_sub_81323B0_sub_812C5D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C5D0){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4; SubMenu *r5; u32 r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812C5D0){ R0, R2, R3, R4, G(SubMenu, R5), R6, R7 };
}

void finish_comm_screen_step(Rec_finish_comm_screen_step_commScreen *commScreen, S200BC50 *battle);
/* generated wrapper: rfu_finishCommScreenStep calls its typed function finish_comm_screen_step directly (C values, no guest registers) */
static inline void call_rfu_finishCommScreenStep_sub_812C5D0(u32 commScreen, u32 battle) {
    finish_comm_screen_step(G(Rec_finish_comm_screen_step_commScreen, commScreen), G(S200BC50, battle));
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812C5D0;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812C5D0 call_e_compareLinkStates_sub_812C5D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812C5D0){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812D204_result;
/* register form: generated wrapper: link_initState10FromTwoHalfwords_812D204 has no typed C interface yet */
static inline call_sub_812D204_result call_sub_812D204(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(link_initState10FromTwoHalfwords_812D204);
    return (call_sub_812D204_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void t4_enterTextState1C(u32 context, SubMenu *menu);
/* generated wrapper: t4_transitionToTextState1C calls its typed function t4_enterTextState1C directly (C values, no guest registers) */
static inline void call_t4_transitionToTextState1C_sub_812C5D0(u32 context, SubMenu *menu) {
    t4_enterTextState1C(context, menu);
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
static inline call_npc_runDialog41_result_sub_812C5D0 call_npc_runDialog41_sub_812C5D0(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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
static void check_link_cancel(SubMenu *screen, u32 value, u32 progress,
                              u32 compared, u32 expected) {
    SET_FLAGS_CMP(compared, expected);
    R2 = value;
    R3 = progress;

    if (call_IsButtonPressed_sub_812C5D0(JOYPAD_B).z)
        return;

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
static void update_link_exchange(u32 dispatchArg, u32 context, SubMenu *screen,
                                 u32 linkArg, u32 arg8, u32 arg9,
                                 u32 arg11, u32 arg12) {
    ST8((u32)(uintptr_t)screen + 0x10, 0x13);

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
        Rec_check_link_cancel_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812C5D0().r0;
        ST16((u32)(uintptr_t)outgoing + 8, LD16((u32)(uintptr_t)screen + 0x26));
        ST16((u32)(uintptr_t)outgoing + 0x0A, LD16((u32)(uintptr_t)screen + 0x2A) & 0x7FFF);
        R2 = 0x8000;
    }

    if (mode & 8) {
        u32 offset = call_eStruct200BC30_getJumpOffset00_sub_812C5D0().r0;
        SET_FLAGS_CMP(offset, 0);
        if (offset == 0)
            call_npc_runDialog41_sub_812C5D0(8, mode, screen);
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
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812C5D0(
                        0x40, records, (u32)(uintptr_t)screen);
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
            0x40, records, (u32)(uintptr_t)screen);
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
    update_link_exchange(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── link_stepCheckTwoRecords812C708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C708;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C708 call_link_dispatchModeHandler_803EAE4_sub_812C708(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C708){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812C708(void) {
    return (u32)(uintptr_t)copy_link_state_to_end();
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_812C708(void) {
    return read_jump_offset00().offset_byte;
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812C708(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812C708(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812C708;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C708 call_sub_81323B0_sub_812C708(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C708){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812C708;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812C708 call_t4_transitionToTextState1C_sub_812C708(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C708){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_runDialog41_result_sub_812C708;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result_sub_812C708 call_npc_runDialog41_sub_812C708(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_runDialog41);
    return (call_npc_runDialog41_result_sub_812C708){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Register results, plus the flags described as "CMP cmpLhs, cmpRhs" (gives C and V)
 * followed by a flag-setting result nzValue (gives N and Z). */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpLhs, cmpRhs;
    u32 nzValue;
} LinkStepResult;

enum {
    LINK_MODE_DONE = 1,
    LINK_MODE_TEXT_sub_812C708 = 4,

    LINK_MODE_FLAG_DIALOG = 0x08,
    LINK_MODE_FLAG_SKIP_COPY = 0x10,

    LINK_RECORD_SIZE_sub_812C708 = 0x10,
    LINK_RECORD_LIMIT = 0xB560
};

/* Result of a path that ends on "CMP lhs, rhs". */
static LinkStepResult ended_on_compare(u32 r0, u32 r1, u32 r2, u32 r3, u32 lhs, u32 rhs) {
    LinkStepResult result = { r0, r1, r2, r3, lhs, rhs, lhs - rhs };
    return result;
}

/* Result of a path that ends in a callee: rebuild the callee's N, Z, C and V. */
static LinkStepResult ended_on_callee(u32 r0, u32 r1, u32 r2, u32 r3,
                                      bool z, bool n, bool c, bool v) {
    LinkStepResult result;
    result.r0 = r0;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;
    /* operands whose comparison produces the wanted C and V */
    if (v) {
        result.cmpLhs = c ? 0x80000000u : 0x7FFFFFFFu;
        result.cmpRhs = c ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmpLhs = 0;
        result.cmpRhs = c ? 0u : 1u;
    }
    result.nzValue = n ? 0x80000000u : (z ? 0u : 1u);
    return result;
}

/* One step of the link sequence for the script object at `object`. */
static LinkStepResult run_link_step(u32 r3, u32 r4, SubMenu *object, u32 r6,
                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    object->TextParam = 0x13;

    call_link_dispatchModeHandler_803EAE4_result_sub_812C708 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812C708(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = dispatch.r0;

    if (mode == LINK_MODE_TEXT_sub_812C708) {
        call_t4_transitionToTextState1C_result_sub_812C708 text =
            call_t4_transitionToTextState1C_sub_812C708(dispatch.r4, object);
        return ended_on_callee(text.r0, text.r1, text.r2, text.r3,
                               text.z, text.n, text.c, text.v);
    }
    if (mode == LINK_MODE_DONE)
        return ended_on_compare(mode, dispatch.r1, dispatch.r2, dispatch.r3,
                                mode, LINK_MODE_DONE);

    if (!(mode & LINK_MODE_FLAG_SKIP_COPY)) {
        u32 dest = call_camera_copyLinkStateToEnd_sub_812C708();
        ST16(dest + 8, object->CursorBPrev);
        ST16(dest + 0xA, object->ListRow & ~0x8000u);
    }

    if ((mode & LINK_MODE_FLAG_DIALOG) && call_eStruct200BC30_getJumpOffset00_sub_812C708() == 0) {
        call_npc_runDialog41_result_sub_812C708 dialog = call_npc_runDialog41_sub_812C708(8, mode, object);
        return ended_on_callee(dialog.r0, dialog.r1, dialog.r2, dialog.r3,
                               dialog.z, dialog.n, dialog.c, dialog.v);
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812C708();
    call_sub_81323B0_result_sub_812C708 lookup = call_sub_81323B0_sub_812C708(call_get_eLinkStateUnk38_sub_812C708(), (u32)(uintptr_t)object);
    u32 record = lookup.r0;
    if (record == 0xFFFFFFFFu)
        return ended_on_compare(record, 0xFFFFFFFFu, lookup.r2, lookup.r3,
                                record, 0xFFFFFFFFu);

    /* check both records; `pending` is halved twice per record that passes */
    u32 lastRecord = record + LINK_RECORD_SIZE_sub_812C708;
    u32 pending = 8;
    do {
        u32 recordId = LD32(record + 4);
        u32 linkId = linkState->Unk_1c;
        if (recordId != linkId)
            return ended_on_compare(record, recordId, linkId, pending, recordId, linkId);
        pending >>= 1;

        u32 recordKey = LD16(record + 2);
        u32 linkKey = linkState->LinkModeId;
        if (recordKey != linkKey)
            return ended_on_compare(record, recordKey, linkKey, pending, recordKey, linkKey);

        u32 value = LD16(record + 0xA);
        if ((s32)value > LINK_RECORD_LIMIT)
            return ended_on_compare(record, value, LINK_RECORD_LIMIT, pending,
                                    value, LINK_RECORD_LIMIT);
        pending >>= 1;
        record += LINK_RECORD_SIZE_sub_812C708;
    } while ((s32)record <= (s32)lastRecord);

    /* C and V come from the loop's final compare, N and Z from what follows it */
    LinkStepResult result = ended_on_compare(record, LD16(record - LINK_RECORD_SIZE_sub_812C708 + 0xA),
                                             LINK_RECORD_LIMIT, pending, record, lastRecord);
    result.nzValue = pending;
    if (pending == 0) {
        object->JumpOffset03 = 8;
        result.r0 = 8;
        result.nzValue = 8;
    }
    return result;
}

Next link_stepCheckTwoRecords812C708(void) {
    u32 savedR4 = R4;   /* callees are given their own r4; the caller's is restored */
    LinkStepResult result = run_link_step(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1;
    R2 = result.r2, R3 = result.r3;
    R4 = savedR4;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── link_waitRecordThenShowChipPack_812C7B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
typedef struct { u32 index; u32 value; } call_menu_moveCursorUpDown_811FA22_result;
/* generated wrapper: menu_moveCursorUpDown_811FA22 calls its typed function move_cursor_up_down directly (C values, no guest registers) */
static inline call_menu_moveCursorUpDown_811FA22_result call_menu_moveCursorUpDown_811FA22(u32 keys, u32 count, u32 options, u32 index, u32 unused_r4, u32 unused_r5, u32 unused_r6, u32 unused_r7) {
    CursorMove result = move_cursor_up_down(keys, count, options, index);
    return (call_menu_moveCursorUpDown_811FA22_result){ result.index, result.r3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C7B4;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812C7B4 call_link_dispatchModeHandler_803EAE4_sub_812C7B4(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C7B4){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812C7B4;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812C7B4 call_camera_copyLinkStateToEnd_sub_812C7B4(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812C7B4){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812C7B4(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812C7B4(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812C7B4;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C7B4 call_sub_81323B0_sub_812C7B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C7B4){ R0, R2, R3, R6 };
}

LinkCompareResult compare_link_states(LinkEntry_e_compareLinkStates *list, u32 entry_r7);
/* generated wrapper: e_compareLinkStates calls its typed function compare_link_states directly (C values, no guest registers) */
static inline u32 call_e_compareLinkStates_sub_812C7B4(u32 list) {
    return compare_link_states(G(LinkEntry_e_compareLinkStates, list), 0).r3;
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812C7B4(void) {
    return check_mode_or_link_state().is_set;
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool c; bool v; } call_IsScreenFadeActive_result_sub_812C7B4;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812C7B4 call_IsScreenFadeActive_sub_812C7B4(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812C7B4){ result, 1, 0, (u32)result == (u32)1, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_812C7B4(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

typedef struct { SubMenu *r5; } call_sub_812D528_result;
/* register form: generated wrapper: enterLoc812D532WithR2C6_812D528 has no typed C interface yet */
static inline call_sub_812D528_result call_sub_812D528(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(enterLoc812D532WithR2C6_812D528);
    return (call_sub_812D528_result){ G(SubMenu, R5) };
}

void load_background_tile_blocks(void);
/* generated wrapper: bg_copyTwoRegionsToTileBlock1_812D378 calls its typed function load_background_tile_blocks directly (C values, no guest registers) */
static inline void call_sub_812D378(void) {
    load_background_tile_blocks();
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result_sub_812C7B4;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result_sub_812C7B4 call_battle_renderChipPackScreenTilemap_sub_812C7B4(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result_sub_812C7B4){ R4, R5, R6, R7 };
}

saved_regs draw_submenu_screen_element(u32 r4_entry, u32 r5_entry, u32 r6_entry, u32 r7_entry);
/* generated wrapper: submenu_drawScreenElement calls its typed function draw_submenu_screen_element directly (C values, no guest registers) */
static inline void call_submenu_drawScreenElement_sub_812C7B4(void) {
    draw_submenu_screen_element(0, 0, 0, 0);
}

typedef struct { u32 r1, r2, r3; SubMenu *r5; bool c, v; } call_battle_scrollChipPackScreen_result_sub_812C7B4;
/* register form: generated wrapper: battle_scrollChipPackScreen has no typed C interface yet */
static inline call_battle_scrollChipPackScreen_result_sub_812C7B4 call_battle_scrollChipPackScreen_sub_812C7B4(u32 r0, SubMenu *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_scrollChipPackScreen);
    return (call_battle_scrollChipPackScreen_result_sub_812C7B4){ R1, R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812C7B4;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812C7B4 call_t4_transitionToTextState1C_sub_812C7B4(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C7B4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagValue, compareLeft, compareRight;
} LinkMenuResult_sub_812C7B4;

static LinkMenuResult_sub_812C7B4 link_menu_comparison(u32 value, u32 left, u32 right,
                                           u32 progress) {
    return (LinkMenuResult_sub_812C7B4){
        value, left, right, progress, left - right, left, right
    };
}

/* Reconstruct carry and overflow independently of the final N/Z result. */
static LinkMenuResult_sub_812C7B4 link_menu_flags(u32 value, u32 arg1, u32 arg2, u32 arg3,
                                      u32 flagValue, bool carry, bool overflow) {
    u32 left = overflow ? (carry ? 0x80000000u : 0x7FFFFFFFu) : 0;
    u32 right = overflow ? (carry ? 1u : 0xFFFFFFFFu) : !carry;
    return (LinkMenuResult_sub_812C7B4){
        value, arg1, arg2, arg3, flagValue, left, right
    };
}

static LinkMenuResult_sub_812C7B4 update_link_chip_pack_menu(
    SubMenu *menu, u32 context, u32 list, u32 modeContext, u32 linkContext,
    u32 work, u32 extra) {
    menu->TextParam = 0x13;

    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;
    u32 cursor = menu->PetSlot;
    call_menu_moveCursorUpDown_811FA22_result move =
        call_menu_moveCursorUpDown_811FA22(
            pressed, 7, 1, cursor, cursor, (uintptr_t)menu, context, list);

    if (move.index != cursor)
        menu->PetSlot = move.index;

    call_link_dispatchModeHandler_803EAE4_result_sub_812C7B4 link =
        call_link_dispatchModeHandler_803EAE4_sub_812C7B4(
            move.value, cursor, context, modeContext, linkContext, work, extra);
    u32 status = link.r0;

    if (status == 4) {
        call_t4_transitionToTextState1C_result_sub_812C7B4 text =
            call_t4_transitionToTextState1C_sub_812C7B4(cursor, menu);
        return link_menu_flags(text.r0, text.r1, text.r2, text.r3,
                               text.z ? 0 : text.n ? 0x80000000u : 1,
                               text.c, text.v);
    }

    if (status == 1)
        return link_menu_flags(status, link.r1, link.r2, link.r3,
                               0, true, false);

    /* Publish the local menu selection when the link permits it. */
    if (!(status & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812C7B4 copy =
            call_camera_copyLinkStateToEnd_sub_812C7B4();
        ST16(copy.result + 8, menu->CursorBPrev);
        ST16(copy.result + 0xA, menu->ListRow);

        if (status & 8)
            return link_menu_flags(copy.result, 8, link.r2, link.r3,
                                   8, copy.c, copy.v);
    } else if (status & 8) {
        return link_menu_flags(status, 8, link.r2, link.r3,
                               8, false, false);
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812C7B4();
    u32 stateIndex = call_get_eLinkStateUnk38_sub_812C7B4();
    call_sub_81323B0_result_sub_812C7B4 lookup = call_sub_81323B0_sub_812C7B4(stateIndex, (uintptr_t)menu);
    u32 records = lookup.r0;

    if (records == 0xFFFFFFFFu)
        return link_menu_flags(records, 0xFFFFFFFFu, lookup.r2, lookup.r3,
                               0, true, false);

    /* Both players must match the current link state. */
    u32 lastRecord = records + 0x10;
    u32 record = records;
    u32 progress = 8;
    do {
        u32 received = LD32(record + 4);
        u32 expected = linkState->Unk_1c;
        if (received != expected)
            return link_menu_comparison(record, received, expected, progress);

        progress >>= 1;
        received = LD16(record + 2);
        expected = linkState->LinkModeId;
        if (received != expected)
            return link_menu_comparison(record, received, expected, progress);

        progress >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    u32 comparison = call_e_compareLinkStates_sub_812C7B4(records);
    u32 player = call_sub_803DD60_sub_812C7B4();
    u32 selectedRecord = player ? lastRecord : records;

    /* Wait for the selected player's ready marker and the fade gate. */
    u32 marker = LD16(selectedRecord + 0xA);
    if (marker != 0xFEDC)
        return link_menu_comparison(player, marker, 0xFEDC, comparison);

    call_IsScreenFadeActive_result_sub_812C7B4 fade = call_IsScreenFadeActive_sub_812C7B4();
    if (fade.z)
        return link_menu_flags(fade.result, fade.value, 0xFEDC, fade.value2,
                               0, fade.c, fade.v);

    /* Rebuild the chip pack screen and advance the submenu. */
    call_SetScreenFade_sub_812C7B4(8, 0x10);
    call_battle_resetEStructRecords_8046664();
    call_sub_812D528_result setup =
        call_sub_812D528(selectedRecord, (uintptr_t)menu, (uintptr_t)linkState, lastRecord);
    call_sub_812D378();
    call_battle_renderChipPackScreenTilemap_sub_812C7B4();
    call_submenu_drawScreenElement_sub_812C7B4();

    call_battle_scrollChipPackScreen_result_sub_812C7B4 scroll =
        call_battle_scrollChipPackScreen_sub_812C7B4(0, setup.r5);
    scroll.r5->JumpOffset02 = 4;
    return link_menu_flags(4, scroll.r1, scroll.r2, scroll.r3,
                           4, scroll.c, scroll.v);
}

Next link_waitRecordThenShowChipPack_812C7B4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkMenuResult_sub_812C7B4 result = update_link_chip_pack_menu(
        G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_updateChoiceInput_812C884 ── */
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

typedef struct { u32 r0, r2, r3, r4; SubMenu *r5; u32 r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result;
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
    return (call_menu_moveCursorLeftRight_811FA0C_result){ R0, R2, R3, R4, G(SubMenu, R5), R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812C884;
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
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812C884){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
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

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812C884(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812C884(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_slot_type_slot *r0; u32 r2, r3, r6; } call_sub_81323B0_result_sub_812C884;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812C884 call_sub_81323B0_sub_812C884(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812C884){ G(Rec_slot_type_slot, R0), R2, R3, R6 };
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
/* register form: generated wrapper: link_getEntryPairCode_81324A8 has no typed C interface yet */
static inline call_sub_81324A8_result call_sub_81324A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(link_getEntryPairCode_81324A8);
    return (call_sub_81324A8_result){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D5D0_result;
/* register form: generated wrapper: setThreeTableEntryFieldsFromPacked_812D5D0 has no typed C interface yet */
static inline call_sub_812D5D0_result call_sub_812D5D0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setThreeTableEntryFieldsFromPacked_812D5D0);
    return (call_sub_812D5D0_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D934_result;
/* register form: generated wrapper: chatbox_expandStringFromRamTable_812D934 has no typed C interface yet */
static inline call_sub_812D934_result call_sub_812D934(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_expandStringFromRamTable_812D934);
    return (call_sub_812D934_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_scrollChipPackScreen_result;
/* register form: generated wrapper: battle_scrollChipPackScreen has no typed C interface yet */
static inline call_battle_scrollChipPackScreen_result call_battle_scrollChipPackScreen(u32 r0, SubMenu *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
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
/* register form: generated wrapper: sprite_startAnimationNoShadow_811A940 has no typed C interface yet */
static inline call_sub_811A940_result call_sub_811A940(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_startAnimationNoShadow_811A940);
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
static inline call_t4_transitionToTextState1C_result_sub_812C884 call_t4_transitionToTextState1C_sub_812C884(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812C884){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_runDialog41_result_sub_812C884;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result_sub_812C884 call_npc_runDialog41_sub_812C884(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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
static CommStepResult update_comm_menu(SubMenu *state, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    bool confirmed = false;

    state->TextParam = 0x16;

    if (state->JumpOffset03 != 0) {
        /* B cancels the pending choice */
        if (!call_IsButtonPressed(JOYPAD_B).z) {
            state->CursorBPrev = 0;
            call_PlaySoundEffect_sub_812C884(SOUND_EXIT_SUBMENU, r2);
        }
    } else {
        u32 pressed = eToolkit.JoypadPtr->Pressed;
        u32 cursor = state->ByteTimer;
        call_menu_moveCursorLeftRight_811FA0C_result move =
            call_menu_moveCursorLeftRight_811FA0C(pressed, 2, 1, cursor, cursor, (uintptr_t)state, r6, r7);

        r2 = move.r2;
        r3 = move.r3;
        r4 = move.r4;
        state = move.r5;
        r6 = move.r6;
        r7 = move.r7;

        if (move.r4 != move.r0) {
            state->ByteTimer = move.r0;
        } else if (!call_IsButtonPressed(JOYPAD_B).z) {
            /* B picks the second option right away */
            state->ByteTimer = 1;
            call_PlaySoundEffect_sub_812C884(SOUND_EXIT_SUBMENU, r2);
            confirmed = true;
        } else if (!call_IsButtonPressed(JOYPAD_A).z) {
            confirmed = true;
        }

        if (confirmed) {
            u32 choice = state->ByteTimer != 0 ? 8 : 4;

            state->CursorBPrev = choice;
            call_PlaySoundEffect_sub_812C884(state->CursorBPrev == 4 ? 0x81 : 0x83, r2);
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

        ST16(outgoing + 8, state->CursorBPrev);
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

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812C884();
    call_sub_81323B0_result_sub_812C884 found = call_sub_81323B0_sub_812C884(call_get_eLinkStateUnk38_sub_812C884(), (uintptr_t)state);
    Rec_slot_type_slot *records = found.r0;

    if (records == 0xFFFFFFFF)
        return comm_result_cmp((uintptr_t)records, 0xFFFFFFFF, found.r2, found.r3, (uintptr_t)records, 0xFFFFFFFF);

    /* check both 0x10-byte records against the link state */
    u32 record = (uintptr_t)records;
    u32 lastRecord = (uintptr_t)records + 0x10;
    u32 remaining = 8;          /* reaches 0 after two records */
    u32 value, expected;

    do {
        value = LD32(record + 4);
        expected = linkState->Unk_1c;
        if (value != expected)
            return comm_result_cmp(record, value, expected, remaining, value, expected);

        remaining >>= 1;
        value = LD16(record + 2);
        expected = linkState->LinkModeId;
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
                u32 frames = (u32)state->PieceXOrCount + 1;

                state->PieceXOrCount = frames;
                if (frames < 0xB4)
                    return comm_result_cmp(frames, value, expected, remaining, frames, 0xB4);

                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result chat =
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20(0x40, (uintptr_t)records, (uintptr_t)state);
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

    call_sub_81324A8_result check = call_sub_81324A8((uintptr_t)records);
    u32 outcome = check.r0;

    if (outcome == 8 || outcome == 2) {
        /* fade out to screen state 0x14 */
        call_SetScreenFade_result_sub_812C884 fade = call_SetScreenFade_sub_812C884(0xC, 0x10);

        state->JumpOffset02 = 0x14;
        state->JumpOffset03 = 0;
        state->PetSlot = 0;
        call_camera_copyLinkStateToEnd_result_sub_812C884 out = call_camera_copyLinkStateToEnd_sub_812C884();
        state->CursorBPrev = 0;
        ST16(out.r0 + 8, 0);
        state->ListRow = 0xFEDC;
        ST16(out.r0 + 0xA, 0xFEDC);
        return comm_result(out.r0, 0xFEDC, fade.r2, fade.r3, 0, out.c, out.v);
    }

    if ((s32)outcome < 2) {
        /* go back to the chip pack screen */
        state->JumpOffset02 = 8;
        state->JumpOffset03 = 0xC;
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812C884().r0;
        ST16(outgoing + 8, 4);
        state->CursorBPrev = 4;
        ST16(outgoing + 0xA, state->ListRow);

        u32 first = call_sub_812D5D0(0, 3, 0).r0;
        state->PageScroll = call_sub_812D934(first, 1).r0;

        call_battle_scrollChipPackScreen_result scroll = call_battle_scrollChipPackScreen(1, state);
        call_battle_spawnEStructsFromTablePair_result spawn = call_battle_spawnEStructsFromTablePair();

        return comm_result(spawn.r0, spawn.r1, spawn.r2, scroll.r3,
                           flag_value(spawn.z, spawn.n), spawn.c, spawn.v);
    }

    if (outcome == 0xFF) {
        if (state->JumpOffset03 == 4) {
            state->JumpOffset03 = 0;
            call_sub_811A940_result draw = call_sub_811A940(0, 6);

            return comm_result(draw.r0, draw.r1, draw.r2, draw.r3,
                               flag_value(draw.z, draw.n), draw.c, draw.v);
        }
        call_battle_applyObjOamAttrByIndex_result oam =
            call_battle_applyObjOamAttrByIndex(state->ByteTimer, 6);

        return comm_result(oam.r0, oam.r1, oam.r2, oam.r3,
                           flag_value(oam.z, oam.n), oam.c, oam.v);
    }

    if (outcome == 3) {
        call_sub_811A940_result draw = call_sub_811A940(1, 6);

        state->JumpOffset03 = 4;
        return comm_result(4, draw.r1, draw.r2, draw.r3, 4, draw.c, draw.v);
    }

    if (outcome == 4) {
        call_sub_811A940_result draw = call_sub_811A940(1, 6);

        state->JumpOffset02 = 0x18;
        state->PetSlot = 0;
        state->PieceXOrCount = 0x78;
        return comm_result(0x78, draw.r1, draw.r2, draw.r3, 0x78, draw.c, draw.v);
    }

    return comm_result_cmp(outcome, check.r1, expected, check.r3, outcome, 4);
}

Next link_updateChoiceInput_812C884(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    CommStepResult result = update_comm_menu(G(SubMenu, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.flagValue);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── dispatchByR5Byte3_812CA68 ── */
typedef struct { u32 value, field, expected, matchMask; u32 compareLeft, compareRight; u32 flagValue; } SubMenuHandlerResult;

ChipPackLinkResult update_chip_pack_link(u32 dispatchArg, u32 context, SubMenu *screen, u32 linkArg, u32 arg8, u32 arg9, u32 arg11, u32 arg12);
LinkUpdateResult_sub_812CB74 update_link_exchange_sub_812CB74(u32 modeArg, u32 context, SubMenu *state, u32 linkArg, u32 arg8, u32 arg9, u32 arg11, u32 arg12);

/* Byte offsets into the handler table. */
enum {
    STATE_CHIP_PACK_LINK = 0,
    STATE_LINK_EXCHANGE = 4
};

/* Run the link handler for the submenu's current state. */
static SubMenuHandlerResult dispatch_object_state(u32 dispatchArg, u32 context, SubMenu *screen, u32 linkArg,
                                                  u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    SubMenuHandlerResult result = {0};

    switch (screen->JumpOffset03) {
    case STATE_CHIP_PACK_LINK: {
        ChipPackLinkResult link = update_chip_pack_link(dispatchArg, context, screen, linkArg,
                                                        arg8, arg9, arg11, arg12);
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
        LinkUpdateResult_sub_812CB74 exchange = update_link_exchange_sub_812CB74(dispatchArg, context, screen, linkArg,
                                                                                 arg8, arg9, arg11, arg12);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812CA84;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812CA84 call_link_dispatchModeHandler_803EAE4_sub_812CA84(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812CA84){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812CA84;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812CA84 call_camera_copyLinkStateToEnd_sub_812CA84(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812CA84){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812CA84(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812CA84(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812CA84;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812CA84 call_sub_81323B0_sub_812CA84(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812CA84){ R0, R2, R3, R6 };
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812CA84(void) {
    return check_mode_or_link_state().is_set;
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool n; bool c; bool v; } call_IsScreenFadeActive_result_sub_812CA84;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812CA84 call_IsScreenFadeActive_sub_812CA84(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812CA84){ result, 1, 0, (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_sub_812CA84;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812CA84 call_SetScreenFade_sub_812CA84(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812CA84){ G(SubMenu, R5) };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7; } call_battle_scrollChipPackScreen_result_sub_812CA84;
/* register form: generated wrapper: battle_scrollChipPackScreen has no typed C interface yet */
static inline call_battle_scrollChipPackScreen_result_sub_812CA84 call_battle_scrollChipPackScreen_sub_812CA84(u32 r0, SubMenu *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_scrollChipPackScreen);
    return (call_battle_scrollChipPackScreen_result_sub_812CA84){ R2, R3, R4, G(SubMenu, R5), R6, R7 };
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_812CA84(void) {
    reset_entity_records();
}

typedef struct { u32 r5; } call_sub_812D528_result_sub_812CA84;
/* register form: generated wrapper: enterLoc812D532WithR2C6_812D528 has no typed C interface yet */
static inline call_sub_812D528_result_sub_812CA84 call_sub_812D528_sub_812CA84(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(enterLoc812D532WithR2C6_812D528);
    return (call_sub_812D528_result_sub_812CA84){ R5 };
}

void load_background_tile_blocks(void);
/* generated wrapper: bg_copyTwoRegionsToTileBlock1_812D378 calls its typed function load_background_tile_blocks directly (C values, no guest registers) */
static inline void call_sub_812D378_sub_812CA84(void) {
    load_background_tile_blocks();
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result_sub_812CA84;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result_sub_812CA84 call_battle_renderChipPackScreenTilemap_sub_812CA84(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result_sub_812CA84){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_drawScreenElement_result_sub_812CA84;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result_sub_812CA84 call_submenu_drawScreenElement_sub_812CA84(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result_sub_812CA84){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; Rec_e_compareLinkStates_result_sub_812CA84_r5 *r5; } call_e_compareLinkStates_result_sub_812CA84;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812CA84 call_e_compareLinkStates_sub_812CA84(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812CA84){ R0, R1, R3, G(Rec_e_compareLinkStates_result_sub_812CA84_r5, R5) };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812CA84;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812CA84 call_t4_transitionToTextState1C_sub_812CA84(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812CA84){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_RECORD_SIZE_sub_812CA84 = 0x10,
    LINK_EMPTY_ID_sub_812CA84 = 0xFEDB,
    LINK_CHIP_PACK_ID = 0xFEDC
};


static ChipPackLinkResult link_comparison_result(u32 value, u32 field,
                                                  u32 expected, u32 matchMask,
                                                  u32 left, u32 right) {
    return (ChipPackLinkResult){
        value, field, expected, matchMask, left, right, left - right
    };
}

/* Reproduce the callee's carry and overflow with an equivalent comparison.
 * Sign and zero are restored separately. */
static ChipPackLinkResult link_call_result(u32 value, u32 field, u32 expected,
                                           u32 matchMask, bool zero, bool negative,
                                           bool carry, bool overflow) {
    u32 left = carry ? (overflow ? 0x80000000u : 1u) : 0u;
    u32 right = overflow && !carry ? 0x80000000u : 1u;
    u32 flagValue = zero ? 0u : (negative ? 0x80000000u : 1u);

    return (ChipPackLinkResult){
        value, field, expected, matchMask, left, right, flagValue
    };
}

/* Synchronize the chip pack screen with both players' link records. */
ChipPackLinkResult update_chip_pack_link(u32 dispatchArg, u32 context,
                                                SubMenu *screen, u32 linkArg,
                                                u32 arg8, u32 arg9,
                                                u32 arg11, u32 arg12) {
    screen->TextParam = 0x13;

    call_link_dispatchModeHandler_803EAE4_result_sub_812CA84 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812CA84(dispatchArg, context, linkArg,
                                              arg8, arg9, arg11, arg12);
    u32 status = dispatch.r0;
    screen = dispatch.r5;

    if (status == 4) {
        call_t4_transitionToTextState1C_result_sub_812CA84 text =
            call_t4_transitionToTextState1C_sub_812CA84(dispatch.r4, screen);
        return link_call_result(text.r0, text.r1, text.r2, text.r3,
                                text.z, text.n, text.c, text.v);
    }

    if (status == 1)
        return link_comparison_result(status, dispatch.r1, dispatch.r2,
                                      dispatch.r3, status, 1);

    /* Publish the local selection when the link permits an update. */
    if (!(status & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812CA84 copy =
            call_camera_copyLinkStateToEnd_sub_812CA84();
        ST16(copy.result + 8, screen->CursorBPrev);
        ST16(copy.result + 0xA, screen->ListRow);

        if (status & 8)
            return link_call_result(copy.result, 8, dispatch.r2, dispatch.r3,
                                    false, false, copy.c, copy.v);
    } else if (status & 8) {
        return link_call_result(status, 8, dispatch.r2, dispatch.r3,
                                false, false, false, false);
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812CA84();
    u32 key = call_get_eLinkStateUnk38_sub_812CA84();
    call_sub_81323B0_result_sub_812CA84 lookup = call_sub_81323B0_sub_812CA84(key, (u32)(uintptr_t)screen);
    u32 records = lookup.r0;

    if (records == 0xFFFFFFFFu)
        return link_comparison_result(records, 0xFFFFFFFFu, lookup.r2,
                                      lookup.r3, records, 0xFFFFFFFFu);

    /* Check both session fields for each player's record. */
    u32 matchMask = 8;
    u32 secondRecord = records + LINK_RECORD_SIZE_sub_812CA84;
    u32 record = records;

    do {
        u32 field = LD32(record + 4);
        u32 expected = linkState->Unk_1c;
        if (field != expected)
            return link_comparison_result(record, field, expected, matchMask,
                                          field, expected);
        matchMask >>= 1;

        field = LD16(record + 2);
        expected = linkState->LinkModeId;
        if (field != expected)
            return link_comparison_result(record, field, expected, matchMask,
                                          field, expected);
        matchMask >>= 1;

        record += LINK_RECORD_SIZE_sub_812CA84;
    } while ((s32)record <= (s32)secondRecord);

    if (LD16(records + 0xA) == LINK_EMPTY_ID_sub_812CA84 &&
        LD16(secondRecord + 0xA) == LINK_EMPTY_ID_sub_812CA84) {
        call_e_compareLinkStates_result_sub_812CA84 comparison =
            call_e_compareLinkStates_sub_812CA84(records);

        if (comparison.r0 != 4)
            return link_comparison_result(comparison.r0, comparison.r1,
                                          LINK_EMPTY_ID_sub_812CA84, comparison.r3,
                                          comparison.r0, 4);

        /* Both selections are empty. Enter the timed waiting state. */
        comparison.r5->unk_02 = 0x18;
        comparison.r5->unk_14 = 0;
        comparison.r5->unk_28 = 0x78;

        return (ChipPackLinkResult){
            0x78, comparison.r1, LINK_EMPTY_ID_sub_812CA84, comparison.r3, 4, 4, 0x78
        };
    }

    u32 player = call_sub_803DD60_sub_812CA84();
    u32 playerRecord = player ? secondRecord : records;
    u32 id = LD16(playerRecord + 0xA);

    if (id != LINK_CHIP_PACK_ID)
        return link_comparison_result(player, id, LINK_CHIP_PACK_ID, matchMask,
                                      id, LINK_CHIP_PACK_ID);

    call_IsScreenFadeActive_result_sub_812CA84 fade = call_IsScreenFadeActive_sub_812CA84();
    if (fade.z)
        return link_call_result(fade.result, fade.value, LINK_CHIP_PACK_ID, fade.value2,
                                fade.z, fade.n, fade.c, fade.v);

    /* Start the fade and rebuild both chip pack layers. */
    screen = call_SetScreenFade_sub_812CA84(8, 0x10).r5;
    screen->JumpOffset03 = 4;
    screen = call_battle_scrollChipPackScreen_sub_812CA84(0, screen).r5;
    screen = call_battle_scrollChipPackScreen_sub_812CA84(1, screen).r5;
    call_battle_resetEStructRecords_8046664_sub_812CA84();
    call_sub_812D528_sub_812CA84(playerRecord, (u32)(uintptr_t)screen, (u32)(uintptr_t)linkState, secondRecord);
    call_sub_812D378_sub_812CA84();
    call_battle_renderChipPackScreenTilemap_sub_812CA84();

    call_submenu_drawScreenElement_result_sub_812CA84 draw = call_submenu_drawScreenElement_sub_812CA84();
    return link_call_result(draw.r0, draw.r1, draw.r2, draw.r3,
                            draw.z, draw.n, draw.c, draw.v);
}

Next link_checkRecordIdsUpdateChipPack_812CA84(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    ChipPackLinkResult result =
        update_chip_pack_link(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.value, R1 = result.field,
    R2 = result.expected, R3 = result.matchMask;
    R4 = saved4, R5 = saved5;
    R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_updateState13CheckRecords_812CB74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812CB74;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812CB74 call_link_dispatchModeHandler_803EAE4_sub_812CB74(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812CB74){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812CB74;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812CB74 call_camera_copyLinkStateToEnd_sub_812CB74(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812CB74){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812CB74(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812CB74(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812CB74;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812CB74 call_sub_81323B0_sub_812CB74(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812CB74){ R0, R2, R3, R6 };
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812CB74(void) {
    return check_mode_or_link_state().is_set;
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool c; bool v; } call_IsScreenFadeActive_result_sub_812CB74;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812CB74 call_IsScreenFadeActive_sub_812CB74(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812CB74){ result, 1, 0, (u32)result == (u32)1, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

LinkCompareResult compare_link_states(LinkEntry_e_compareLinkStates *list, u32 entry_r7);
typedef struct { u32 value; u32 value2; u32 value3; } call_e_compareLinkStates_result_sub_812CB74;
/* generated wrapper: e_compareLinkStates calls its typed function compare_link_states directly (C values, no guest registers) */
static inline call_e_compareLinkStates_result_sub_812CB74 call_e_compareLinkStates_sub_812CB74(u32 list) {
    LinkCompareResult result = compare_link_states(G(LinkEntry_e_compareLinkStates, list), 0);
    return (call_e_compareLinkStates_result_sub_812CB74){ result.r0, result.r1, result.r3 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812CB74;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812CB74 call_t4_transitionToTextState1C_sub_812CB74(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812CB74){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_RECORD_SIZE_sub_812CB74 = 0x10,
    LINK_READY = 0xFEDB,
    LINK_RESET = 0xFEDC,
    LINK_NO_RECORDS = 0xFFFFFFFFu
};


/* Return the field comparison that stopped the link update. */
static LinkUpdateResult_sub_812CB74 link_update_comparison(u32 value, u32 actual,
                                               u32 expected, u32 progress) {
    return (LinkUpdateResult_sub_812CB74){
        value, actual, expected, progress,
        actual, expected, actual - expected
    };
}

/* A move or test replaces N/Z while retaining the preceding carry and overflow. */
static LinkUpdateResult_sub_812CB74 link_update_flags(u32 value, u32 actual, u32 expected,
                                         u32 progress, u32 flagValue,
                                         bool carry, bool overflow) {
    u32 left = carry ? 0x80000000u : 0;
    u32 right = overflow ? (carry ? 1u : 0x80000000u)
                         : (carry ? 0u : 1u);

    return (LinkUpdateResult_sub_812CB74){
        value, actual, expected, progress, left, right, flagValue
    };
}

LinkUpdateResult_sub_812CB74 update_link_exchange_sub_812CB74(u32 modeArg, u32 context, SubMenu *state,
                                             u32 linkArg, u32 arg8, u32 arg9,
                                             u32 arg11, u32 arg12) {
    state->TextParam = 0x13;

    call_link_dispatchModeHandler_803EAE4_result_sub_812CB74 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812CB74(modeArg, context, linkArg,
                                             arg8, arg9, arg11, arg12);

    if (mode.r0 == 4) {
        call_t4_transitionToTextState1C_result_sub_812CB74 text =
            call_t4_transitionToTextState1C_sub_812CB74(context, state);
        return link_update_flags(text.r0, text.r1, text.r2, text.r3,
                                 text.z ? 0 : text.n ? 0x80000000u : 1,
                                 text.c, text.v);
    }

    if (mode.r0 == 1)
        return (LinkUpdateResult_sub_812CB74){
            mode.r0, mode.r1, mode.r2, mode.r3, 1, 1, 0
        };

    /* Publish the current selection and link command when allowed. */
    u32 outgoing = mode.r0;
    bool copyCarry = false;
    bool copyOverflow = false;

    if (!(mode.r0 & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812CB74 copy =
            call_camera_copyLinkStateToEnd_sub_812CB74();
        outgoing = copy.result;
        copyCarry = copy.c;
        copyOverflow = copy.v;
        ST16(outgoing + 8, state->CursorBPrev);
        ST16(outgoing + 0xA, state->ListRow);
    }

    if (mode.r0 & 8)
        return link_update_flags(outgoing, 8, mode.r2, mode.r3, 8,
                                 copyCarry, copyOverflow);

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812CB74();
    u32 exchange = call_get_eLinkStateUnk38_sub_812CB74();
    call_sub_81323B0_result_sub_812CB74 received = call_sub_81323B0_sub_812CB74(exchange, (u32)(uintptr_t)state);
    u32 records = received.r0;

    if (records == LINK_NO_RECORDS)
        return (LinkUpdateResult_sub_812CB74){
            records, LINK_NO_RECORDS, received.r2, received.r3,
            records, LINK_NO_RECORDS, 0
        };

    /* Both players' records must match the current link session. */
    u32 progress = 8;
    for (u32 player = 0; player < 2; ++player) {
        u32 record = records + player * LINK_RECORD_SIZE_sub_812CB74;
        u32 actual = LD32(record + 4);
        u32 expected = linkState->Unk_1c;

        if (actual != expected)
            return link_update_comparison(record, actual, expected, progress);
        progress >>= 1;

        actual = LD16(record + 2);
        expected = linkState->LinkModeId;
        if (actual != expected)
            return link_update_comparison(record, actual, expected, progress);
        progress >>= 1;
    }

    if (LD16(records + 0xA) == LINK_READY &&
        LD16(records + LINK_RECORD_SIZE_sub_812CB74 + 0xA) == LINK_READY) {
        call_e_compareLinkStates_result_sub_812CB74 comparison =
            call_e_compareLinkStates_sub_812CB74(records);

        if (comparison.value != 4)
            return (LinkUpdateResult_sub_812CB74){
                comparison.value, comparison.value2, LINK_READY, comparison.value3,
                comparison.value, 4, comparison.value - 4
            };

        /* Both players are ready. Start the 60-frame countdown. */
        state->JumpOffset02 = 0x18;
        state->PetSlot = 0;
        state->PieceXOrCount = 60;
        return (LinkUpdateResult_sub_812CB74){
            60, comparison.value2, LINK_READY, comparison.value3, 4, 4, 60
        };
    }

    /* Check the selected player's reset command. */
    u32 player = call_sub_803DD60_sub_812CB74();
    Rec_update_link_exchange_sub_812CB74_record *record = G(Rec_update_link_exchange_sub_812CB74_record, records + (player ? LINK_RECORD_SIZE_sub_812CB74 : 0));
    u32 command = LD16((u32)(uintptr_t)record + 0xA);

    if (command != LINK_RESET)
        return link_update_comparison(player, command, LINK_RESET, progress);

    call_IsScreenFadeActive_result_sub_812CB74 fade = call_IsScreenFadeActive_sub_812CB74();
    if (fade.z)
        return link_update_flags(fade.result, fade.value, LINK_RESET, fade.value2,
                                 0, fade.c, fade.v);

    /* Reset the selection and acknowledge the command in the outgoing record. */
    state->JumpOffset02 = 4;
    state->PetSlot = 0;
    call_camera_copyLinkStateToEnd_result_sub_812CB74 copy =
        call_camera_copyLinkStateToEnd_sub_812CB74();
    state->CursorBPrev = 0;
    ST16(copy.result + 8, 0);
    state->ListRow = LINK_RESET;
    ST16(copy.result + 0xA, LINK_RESET);

    return link_update_flags(copy.result, LINK_RESET, LINK_RESET, fade.value2,
                             0, copy.c, copy.v);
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

typedef struct { Rec_step_link_animation_linkEntry *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812CC44;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812CC44 call_camera_copyLinkStateToEnd_sub_812CC44(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812CC44){ G(Rec_step_link_animation_linkEntry, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

JumpOffsetResult read_jump_offset00(void);
typedef struct { u32 offset_byte; u32 table_base; } call_eStruct200BC30_getJumpOffset00_result_sub_812CC44;
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CC44 call_eStruct200BC30_getJumpOffset00_sub_812CC44(void) {
    JumpOffsetResult result = read_jump_offset00();
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CC44){ result.offset_byte, result.table_base };
}

typedef struct { u32 r3, r4, r5; } call_sprite_makeUnscalableByIndex_result;
/* register form: generated wrapper: sprite_makeUnscalableByIndex has no typed C interface yet */
static inline call_sprite_makeUnscalableByIndex_result call_sprite_makeUnscalableByIndex(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_makeUnscalableByIndex);
    return (call_sprite_makeUnscalableByIndex_result){ R3, R4, R5 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D934_result_sub_812CC44;
/* register form: generated wrapper: chatbox_expandStringFromRamTable_812D934 has no typed C interface yet */
static inline call_sub_812D934_result_sub_812CC44 call_sub_812D934_sub_812CC44(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_expandStringFromRamTable_812D934);
    return (call_sub_812D934_result_sub_812CC44){ R0, R4, R5, R7 };
}

typedef struct { u32 r3, r4, r5, r7; } call_sub_812D954_result;
/* register form: generated wrapper: submenu_drawTileStrip_812D954 has no typed C interface yet */
static inline call_sub_812D954_result call_sub_812D954(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawTileStrip_812D954);
    return (call_sub_812D954_result){ R3, R4, R5, R7 };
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

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812CC44(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_link_players_ready_records *r0; u32 r2, r3, r6; } call_sub_81323B0_result_sub_812CC44;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812CC44 call_sub_81323B0_sub_812CC44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812CC44){ G(Rec_link_players_ready_records, R0), R2, R3, R6 };
}

LinkConnectionTypes read_link_connection_type(Rec_link_players_ready_records *base);
typedef struct { u32 first; u32 second; u32 cursor; } call_camera_readLinkConnectionType_result;
/* generated wrapper: camera_readLinkConnectionType calls its typed function read_link_connection_type directly (C values, no guest registers) */
static inline call_camera_readLinkConnectionType_result call_camera_readLinkConnectionType(u32 base) {
    LinkConnectionTypes result = read_link_connection_type(G(Rec_link_players_ready_records, base));
    return (call_camera_readLinkConnectionType_result){ result.first, result.second, result.cursor };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812CC44;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812CC44 call_t4_transitionToTextState1C_sub_812CC44(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812CC44){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Values link_updateState19SlideSprites_812CC44 leaves in r0-r3 and the flags. N/Z come from nzValue, C/V from CMP cmpA, cmpB. */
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
static void reload_link_sprite(SubMenu *object, u32 idOffset, u32 slot) {
    u32 spriteId = LD16((uintptr_t)object + idOffset) & 0x1FF;
    object->PageScroll = call_sub_812D934_sub_812CC44(spriteId, slot).r0;
    call_sub_812D954(slot, (uintptr_t)object);
}

/* Slide the two sprites in from opposite sides, swapping in each new sprite at the screen edge. */
static void slide_link_sprites(SubMenu *object) {
    u32 offset = object->ListTop + 8;
    object->ListTop = offset;

    s32 risingX = 0x30 + offset;
    if (risingX >= 0xC0) {
        reload_link_sprite(object, 0x2C, 0);
        risingX = 0xC0;
    }
    call_sprite_setPositionForIdRange3_8119854(risingX, 0x58, 0);

    s32 fallingX = 0xC0 - object->ListTop;
    if (fallingX <= 0x30) {
        reload_link_sprite(object, 0x2A, 1);
        fallingX = 0x30;
    }
    call_sprite_setPositionForIdRange3_8119854(fallingX, 0x58, 3);
}

/* Count down the object's animation timer and update the last link state entry to match. */
static void step_link_animation(SubMenu *object, Rec_step_link_animation_linkEntry *linkEntry) {
    u32 timer = object->PieceXOrCount - 1;

    if (timer == 0) {
        object->CursorBPrev = 0x20;
        linkEntry->unk_08 = 0x20;
        linkEntry->unk_0A = LINK_EMPTY_ID;
        return;
    }

    object->PieceXOrCount = timer;
    if (timer == 0x32) {
        call_sprite_makeUnscalableByIndex(6);
        object->ListTop = 0;
    } else if ((s32)timer < 0x32) {
        slide_link_sprites(object);
    }

    object->CursorBPrev = 0;
    linkEntry->unk_08 = 0;
    linkEntry->unk_0A = 0;
}

/* Once both link state entries are ready and both sides report 0x20, advance the object's state. */
static LinkWaitResult check_both_players_ready(SubMenu *object) {
    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812CC44();
    call_sub_81323B0_result_sub_812CC44 found = call_sub_81323B0_sub_812CC44(call_get_eLinkStateUnk38_sub_812CC44(), (uintptr_t)object);
    Rec_link_players_ready_records *firstEntry = found.r0;

    if (firstEntry == 0xFFFFFFFF)
        return result_after_compare((uintptr_t)firstEntry, 0xFFFFFFFF, found.r2, found.r3,
                                    (uintptr_t)firstEntry, 0xFFFFFFFF);

    u32 entry = (uintptr_t)firstEntry;
    u32 lastEntry = (uintptr_t)firstEntry + 0x10;
    u32 pending = 8;    /* halved by each passed check; 0 once both entries match */
    do {
        u32 entryFrame = LD32(entry + 4);
        u32 linkFrame = linkState->Unk_1c;
        if (entryFrame != linkFrame)
            return result_after_compare((uintptr_t)firstEntry, entryFrame, linkFrame, pending,
                                        entryFrame, linkFrame);
        pending >>= 1;

        u32 entryId = LD16(entry + 2);
        u32 linkId = linkState->LinkModeId;
        if (entryId != linkId)
            return result_after_compare((uintptr_t)firstEntry, entryId, linkId, pending, entryId, linkId);

        u32 marker = LD16(entry + 0xA);
        if (marker != LINK_EMPTY_ID)
            return result_after_compare((uintptr_t)firstEntry, marker, LINK_EMPTY_ID, pending,
                                        marker, LINK_EMPTY_ID);
        pending >>= 1;
        entry += 0x10;
    } while ((s32)entry <= (s32)lastEntry);

    if (pending != 0) {
        LinkWaitResult result = result_after_compare((uintptr_t)firstEntry, LD16(entry - 0x10 + 0xA),
                                                     LINK_EMPTY_ID, pending, entry, lastEntry);
        result.nzValue = pending;
        return result;
    }

    call_camera_readLinkConnectionType_result connection = call_camera_readLinkConnectionType(entry);
    if (connection.first != 0x20)
        return result_after_compare(connection.first, connection.second, connection.cursor, pending,
                                    connection.first, 0x20);
    if (connection.second != 0x20)
        return result_after_compare(connection.first, connection.second, connection.cursor, pending,
                                    connection.second, 0x20);

    object->JumpOffset02 = 0x2C;
    object->SubStateOffset = 0;
    object->JumpOffset03 = 0;

    u32 fallingId = object->ListRow;
    u32 risingId = object->PieceY;
    u32 nextState = 0x1E;
    if (fallingId != risingId)
        nextState = 0x1C;
    object->TextParam = nextState;

    LinkWaitResult result = result_after_compare(fallingId, risingId, nextState, pending,
                                                 fallingId, risingId);
    if (fallingId != risingId)
        result.nzValue = nextState;
    return result;
}

/* Pass on the registers and flags left by the text state transition. */
static LinkWaitResult transition_to_text_state(u32 r4, SubMenu *object) {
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
static LinkWaitResult update_link_wait(u32 r3, u32 r4, SubMenu *object, u32 r6,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    object->TextParam = 0x19;
    call_link_dispatchModeHandler_803EAE4_result_sub_812CC44 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812CC44(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;

    if (status == 4)
        return transition_to_text_state(r4, object);
    if (status == 1)
        return result_after_compare(status, mode.r1, mode.r2, mode.r3, status, 1);

    if (!(status & 0x10)) {
        Rec_step_link_animation_linkEntry *linkEntry = call_camera_copyLinkStateToEnd_sub_812CC44().r0;
        if (status & 8) {
            call_eStruct200BC30_getJumpOffset00_result_sub_812CC44 jump = call_eStruct200BC30_getJumpOffset00_sub_812CC44();
            if (jump.offset_byte == 0)
                return result_after_compare((uintptr_t)linkEntry, jump.table_base, mode.r2, mode.r3, jump.offset_byte, 0);
        }
        step_link_animation(object, linkEntry);
    }

    return check_both_players_ready(object);
}

/* link_updateState19SlideSprites_812CC44(r5 = object) -> r0-r3, flags */
Next link_updateState19SlideSprites_812CC44(void) {
    LinkWaitResult result = update_link_wait(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchSubState_812CD88 ── */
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
    return call_handler_at(handler_addr, index, (uintptr_t)struct_ptr);
}

/* submenu_dispatchSubState_812CD88(r5 = struct pointer) -> r0 (handler's result); the handler's other registers pass through. */
Next submenu_dispatchSubState_812CD88(void) {
    R0 = dispatch_active_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chip_takeAndGivePackedChips_812CDAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r7; } call_TakeChips_result;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result call_TakeChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result){ R3, R4, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_GiveChips_result_sub_812CDAC;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result_sub_812CDAC call_GiveChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result_sub_812CDAC){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_pack_addAllFolderChipsToPack_result_sub_812CDAC;
/* register form: generated wrapper: pack_addAllFolderChipsToPack has no typed C interface yet */
static inline call_pack_addAllFolderChipsToPack_result_sub_812CDAC call_pack_addAllFolderChipsToPack_sub_812CDAC(void) {
    GUEST_CALL(pack_addAllFolderChipsToPack);
    return (call_pack_addAllFolderChipsToPack_result_sub_812CDAC){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_803F798_result;
/* register form: generated wrapper: enterLoc803F7A2WithR4Zero_803F798 has no typed C interface yet */
static inline call_sub_803F798_result call_sub_803F798(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(enterLoc803F7A2WithR4Zero_803F798);
    return (call_sub_803F798_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CDAC;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CDAC call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812CDAC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CDAC){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; u8 *r5; u32 r6, r7, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, G(u8, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Halfword slots in the battle object: bits 0-8 = chip index, bits 9-14 = search item. */
#define OBJ_TAKE_SLOT_OFFSET   0x2A
#define OBJ_GIVE_SLOT_OFFSET   0x2C
#define OBJ_STATE_OFFSET       0x0C
#define CHIP_SLOT_INDEX(v)     ((v) & 0x1FF)
#define CHIP_SLOT_SEARCH(v)    (((v) >> 9) & 0x3F)
#define CHIP_TEXT_SCRIPT       0x3D
#define CHIP_STATE_DONE        8

/* Take and/or give the chips named in the object's slots, rebuild the folder pack,
 * then play the notice text and sound. Returns the state value stored in the object. */
static u32 apply_chip_slots_and_notify(Rec_apply_chip_slots_and_notify_obj *obj, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Take chip: slot at +0x2A, only if the chip index is nonzero. */
    u32 take_slot = obj->unk_2A;
    if (CHIP_SLOT_INDEX(take_slot) != 0)
        call_TakeChips(CHIP_SLOT_INDEX(take_slot), CHIP_SLOT_SEARCH(take_slot), 1);

    /* Give chip: slot at +0x2C, read after the take so any change is seen. */
    u32 give_slot = obj->unk_2C;
    if (CHIP_SLOT_INDEX(give_slot) != 0)
        call_GiveChips(CHIP_SLOT_INDEX(give_slot), CHIP_SLOT_SEARCH(give_slot), 1);

    /* Rebuild the pack from the folder, then refresh the list with its results. */
    call_pack_addAllFolderChipsToPack_result_sub_812CDAC pack = call_pack_addAllFolderChipsToPack_sub_812CDAC();
    call_sub_803F798_result list = call_sub_803F798(pack.r1, pack.r2, pack.r3, pack.r4,
                                                    pack.r5, pack.r6, pack.r7,
                                                    r8, r9, r11, r12);

    /* Show the chip notice text, then play its sound. */
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CDAC text =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812CDAC(CHIP_TEXT_SCRIPT, list.r4, list.r5);
    call_PlaySoundEffect_result snd = call_PlaySoundEffect(SOUND_UNK_73, text.r2);

    /* Mark the battle object as done. */
    snd.r5[12] = CHIP_STATE_DONE;
    return CHIP_STATE_DONE;
}

/* chip_takeAndGivePackedChips_812CDAC: r5 = battle object; r8, r9, r11, r12 pass through unchanged. Returns r0 = 8. */
Next chip_takeAndGivePackedChips_812CDAC(void) {
    R0 = apply_chip_slots_and_notify(G(Rec_apply_chip_slots_and_notify_obj, R5), R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_clearAndFadeIfFlag8_812CDF4 ── */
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
static ScreenFadeOutcome start_fade_after_chatbox_check(SubMenu *status_base, u32 r2_in, u32 r3_in) {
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
    ST8((uintptr_t)status_base + 0xC, 0xC);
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

/* eStruct200BC30_clearAndFadeIfFlag8_812CDF4(r5 = status block, r2/r3 passed through) -> r0..r3, nz */
Next eStruct200BC30_clearAndFadeIfFlag8_812CDF4(void) {
    ScreenFadeOutcome out = start_fade_after_chatbox_check(G(SubMenu, R5), R2, R3);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_NZ(out.nz_source);
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchById ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_drawScreenElementIfUnused_result;
/* register form: generated wrapper: submenu_drawScreenElementIfUnused has no typed C interface yet */
static inline call_submenu_drawScreenElementIfUnused_result call_submenu_drawScreenElementIfUnused(void) {
    GUEST_CALL(submenu_drawScreenElementIfUnused);
    return (call_submenu_drawScreenElementIfUnused_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void call_submenu_handler(u32 handler, u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_submenu_by_id(Rec_dispatch_submenu_by_id_submenu *submenu) {
    /* The submenu ID is already a byte offset into the handler table. */
    u32 offset = submenu->unk_0C;
    u32 handler = off_812CE40[offset / sizeof(*off_812CE40)];

    call_submenu_handler(handler, offset);
    call_submenu_drawScreenElementIfUnused();
}

Next submenu_dispatchById(void) {
    dispatch_submenu_by_id(G(Rec_dispatch_submenu_by_id_submenu, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_stopRfuOrClearAndFade_812CE50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef_sub_812CE50(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return G(Rec_eStruct200BC30, R0);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812CE50;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812CE50 call_rfu_REQ_stopMode_sub_812CE50(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812CE50){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result_sub_812CE50;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_812CE50 call_rfu_waitREQComplete_sub_812CE50(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_812CE50){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812CE50;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CE50 call_eStruct200BC30_getJumpOffset00_sub_812CE50(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CE50){ R0 };
}

/* register form: generated wrapper: rfu_shouldRestartWirelessLink has no typed C interface yet */
static inline u32 call_rfu_shouldRestartWirelessLink_sub_812CE50(void) {
    GUEST_CALL(rfu_shouldRestartWirelessLink);
    return R0;
}

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC_sub_812CE50(void) {
    clear_eStruct200BC30();
}

/* register form: generated wrapper: eStruct200BC30_setJumpOffset00 has no typed C interface yet */
static inline void call_eStruct200BC30_setJumpOffset00_sub_812CE50(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setJumpOffset00);
}

/* register form: generated wrapper: eStruct200BC30_setByte01 has no typed C interface yet */
static inline void call_eStruct200BC30_setByte01_sub_812CE50(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setByte01);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812CE50;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812CE50 call_SetScreenFade_sub_812CE50(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812CE50){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Command byte inside the state block (r5 + 0xC) and related constants. */
#define CHATBOX_FLAG_80        0x80
#define CHATBOX_FLAG_08        0x08
#define SLOT_CMD_OFFSET        0xC
#define SLOT_CMD_STOP_LINK     0xC
#define SLOT_CMD_RESTART       0x8
#define LINK_STATE_OFFSET      0xE   /* byte in the struct returned by eStruct200BC30_getRef */
#define LINK_STATE_ACTIVE      2
#define FADE_ARG_A             0xC
#define FADE_ARG_B             0x10

/* Updates the link state block. If chatbox flag 0x80 is set, flag 0x08 is also
 * set, and the link is active, it stops wireless mode and waits for the request
 * to complete. Otherwise it resets the link: it saves the jump offset and restart
 * flag, clears the struct, sets the restart command and starts a screen fade.
 * The stop-mode arguments are the guest registers r6, r7, r8, r9, r11, r12 as
 * they are on entry. Flags and r0-r3 are left by the last callee, as in the
 * original. */
static void update_link_state(Rec_update_link_state_slot *slot,
                              u32 stop_r6, u32 stop_r7, u32 stop_r8,
                              u32 stop_r9, u32 stop_r11, u32 stop_r12) {
    bool chatbox_80_clear = call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_80).z;

    if (!chatbox_80_clear) {
        if (call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_08).z)
            return;   /* flag 0x08 clear: nothing to do */

        u32 link_state = LD8((u32)(uintptr_t)call_eStruct200BC30_getRef_sub_812CE50() + LINK_STATE_OFFSET);
        if (link_state == LINK_STATE_ACTIVE) {
            slot->unk_0C = SLOT_CMD_STOP_LINK;
            call_rfu_REQ_stopMode_sub_812CE50(stop_r6, stop_r7, stop_r8,
                                  stop_r9, stop_r11, stop_r12);
            call_rfu_waitREQComplete_sub_812CE50();
            return;
        }
    }

    /* Restart path: save the current jump offset and restart flag, then clear. */
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_sub_812CE50().r0;
    u32 restart_flag = call_rfu_shouldRestartWirelessLink_sub_812CE50();
    call_clearStruct200BC30_803EBAC_sub_812CE50();
    call_eStruct200BC30_setJumpOffset00_sub_812CE50(jump_offset);
    call_eStruct200BC30_setByte01_sub_812CE50(restart_flag);
    slot->unk_0C = SLOT_CMD_RESTART;
    call_SetScreenFade_sub_812CE50(FADE_ARG_A, FADE_ARG_B);
}

/* eStruct200BC30_stopRfuOrClearAndFade_812CE50: thin adapter. Its arguments come from r5 (state block) and
 * r6-r9, r11, r12 (stop-mode arguments). The callees' wrappers may change
 * r4-r7, so they are restored from their entry values, as the original's
 * pop {r4-r7} does. */
Next eStruct200BC30_stopRfuOrClearAndFade_812CE50(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_link_state(G(Rec_update_link_state_slot, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneAfterFade_812CEA4 ── */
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

/* Battle scene setup that runs once the screen fade has finished (bn6f battle_initSceneAfterFade_812CEA4).
 * entity:  struct pointer in r5; the RFU stop call can replace it.
 * r6..r12: values passed through to rfu_REQ_stopMode (r10 is the toolkit, not passed). */
static void battle_scene_setup(SubMenu *entity, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Nothing to do while the screen fade is still active (Z set). */
    if (call_IsScreenFadeActive_sub_812CEA4().z)
        return;

    /* If the jump offset is nonzero, stop RFU REQ mode and wait for it to finish. */
    if (call_eStruct200BC30_getJumpOffset00_sub_812CEA4().r0 != 0) {
        entity = G(SubMenu, call_rfu_REQ_stopMode(r6, r7, r8, r9, r11, r12).r5);
        call_rfu_waitREQComplete();
    }

    /* Set up the battle scene and entity graphics; each call may hand back the entity pointer. */
    entity = G(SubMenu, call_battle_initScene_8129248((uintptr_t)entity).r5);
    entity = G(SubMenu, call_loadEntityJumpOffset00Gfx_812B530((uintptr_t)entity).r5);
    entity = G(SubMenu, call_sub_8132614((uintptr_t)entity).r5);

    /* Per-entity state bytes: [entity+3] = 0x10, [entity+0x1E] = 0. */
    entity->JumpOffset03 = 0x10;
    entity->NextIndex = 0;

    /* Clear the 16-byte RAM block at unk_20251A0 and load the background tiles. */
    call_ZeroFillByWord_sub_812CEA4(A_unk_20251A0, 0x10);
    call_screens3_loadBackgroundTiles();

    /* Spawn the enemy struct records from the battle setup table. */
    call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8129150);
}

/* battle_initSceneAfterFade_812CEA4(r5, r6, r7, r8, r9, r10, r11, r12, lr): thin adapter, flags come from the last call. */
Next battle_initSceneAfterFade_812CEA4(void) {
    battle_scene_setup(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── nullsub_812CEEC ── */
static void do_nothing(void) {
}

Next nullsub_812CEEC(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── link_compareRecordsStep_812CEF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812CEF0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812CEF0 call_link_dispatchModeHandler_803EAE4_sub_812CEF0(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812CEF0){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_chip_pack_link_sub_812CEF0_outgoing *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812CEF0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812CEF0 call_camera_copyLinkStateToEnd_sub_812CEF0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812CEF0){ G(Rec_update_chip_pack_link_sub_812CEF0_outgoing, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812CEF0;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812CEF0 call_eStruct200BC30_getJumpOffset00_sub_812CEF0(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812CEF0){ R0 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812CEF0(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812CEF0(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { Rec_chip_pack_link_records_match_record *r0; u32 r2, r3, r6, r7; } call_sub_81323B0_result_sub_812CEF0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812CEF0 call_sub_81323B0_sub_812CEF0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812CEF0){ G(Rec_chip_pack_link_records_match_record, R0), R2, R3, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812CEF0;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812CEF0 call_e_compareLinkStates_sub_812CEF0(Rec_chip_pack_link_records_match_record *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812CEF0){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4; SubMenu *r5; u32 r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CEF0;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CEF0 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812CEF0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CEF0){ R3, R4, G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_submenu_updateCursorAndTiles_result;
/* register form: generated wrapper: submenu_updateCursorAndTiles has no typed C interface yet */
static inline call_submenu_updateCursorAndTiles_result call_submenu_updateCursorAndTiles(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    GUEST_CALL(submenu_updateCursorAndTiles);
    return (call_submenu_updateCursorAndTiles_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_t4_transitionToTextState1C_result_sub_812CEF0;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812CEF0 call_t4_transitionToTextState1C_sub_812CEF0(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812CEF0){ R2, R3, R4, R5, R6, R7 };
}

void render_chip_pack_screen_tiles(u32 screen);
/* generated wrapper: battle_renderChipPackScreenTiles calls its typed function render_chip_pack_screen_tiles directly (C values, no guest registers) */
static inline void call_battle_renderChipPackScreenTiles(u32 screen) {
    render_chip_pack_screen_tiles(screen);
}

typedef struct { u32 r2, r3; } call_npc_runDialog41_result_sub_812CEF0;
/* register form: generated wrapper: npc_runDialog41 has no typed C interface yet */
static inline call_npc_runDialog41_result_sub_812CEF0 call_npc_runDialog41_sub_812CEF0(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_runDialog41);
    return (call_npc_runDialog41_result_sub_812CEF0){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result_sub_812CEF0;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result_sub_812CEF0 call_battle_renderChipPackScreenTilemap_sub_812CEF0(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result_sub_812CEF0){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_drawScreenElement_result_sub_812CEF0;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result_sub_812CEF0 call_submenu_drawScreenElement_sub_812CEF0(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result_sub_812CEF0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Check that both players' records match the current link state. */
static bool chip_pack_link_records_match(Rec_chip_pack_link_records_match_record *records, Rec_chip_pack_link_records_match_linkState *linkState,
                                         u32 *selection) {
    for (u32 i = 0; i < 2; i++) {
        Rec_chip_pack_link_records_match_record *record = G(Rec_chip_pack_link_records_match_record, (u32)(uintptr_t)records + i * 0x10);

        if (record->unk_04 != linkState->unk_1C)
            return false;

        *selection = linkState->unk_0A;
        if (record->unk_02 != *selection)
            return false;
    }

    return true;
}

/* Process the link exchange and update the chip pack submenu. */
static void update_chip_pack_link_sub_812CEF0(SubMenu *menu, u32 status, u32 cursorContext) {
    if (!(status & 0x10)) {
        Rec_update_chip_pack_link_sub_812CEF0_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812CEF0().r0;
        outgoing->unk_08 = menu->CursorBPrev;
        outgoing->unk_0A = menu->ListRow;
    }

    if (status & 8) {
        bool showDialog = call_eStruct200BC30_getJumpOffset00_sub_812CEF0().r0 == 0;
        call_battle_renderChipPackScreenTiles((u32)(uintptr_t)menu);
        if (showDialog)
            call_npc_runDialog41_sub_812CEF0(0x20, status, menu);
        return;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812CEF0();
    Rec_chip_pack_link_records_match_record *records = call_sub_81323B0_sub_812CEF0(call_get_eLinkStateUnk38_sub_812CEF0(), (u32)(uintptr_t)menu).r0;
    u32 selection;

    if ((u32)(uintptr_t)records != 0xFFFFFFFFu &&
        chip_pack_link_records_match(records, G(Rec_chip_pack_link_records_match_linkState, linkState), &selection)) {
        s32 comparison = (s32)call_e_compareLinkStates_sub_812CEF0(records).r0;

        if (comparison <= 2) {
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812CEF0 chat =
                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812CEF0(
                    0x40, (u32)(uintptr_t)records, (u32)(uintptr_t)menu);
            menu = chat.r5;

            /* Enter the message state and mark the exchange as complete. */
            menu->JumpOffset02 = 0x24;
            menu->MenuFlags = menu->MenuFlags | 0x10;
            menu->TextParam = 4;

            if (comparison != 2) {
                menu->TextParam = menu->CursorBPrev == 8 ? 4 : 3;
                menu->CursorBPrev = 0x10;
            }
        } else if (comparison == 0xFF) {
            call_submenu_updateCursorAndTiles(selection, (u32)(uintptr_t)records, (u32)(uintptr_t)menu,
                                              (u32)(uintptr_t)linkState, cursorContext);
            return;
        }
    }

    call_battle_renderChipPackScreenTiles((u32)(uintptr_t)menu);
}

static void update_chip_pack_screen(u32 dispatchArg, u32 context, SubMenu *menu,
                                    u32 linkContext, u32 cursorContext,
                                    u32 arg9, u32 arg11, u32 arg12) {
    menu->ListRow = menu->PetSlot;

    call_link_dispatchModeHandler_803EAE4_result_sub_812CEF0 link =
        call_link_dispatchModeHandler_803EAE4_sub_812CEF0(
            dispatchArg, context, linkContext, cursorContext,
            arg9, arg11, arg12);

    switch (link.r0) {
    case 1:
        break;

    case 4: {
        call_t4_transitionToTextState1C_result_sub_812CEF0 transition =
            call_t4_transitionToTextState1C_sub_812CEF0(context, menu);
        call_battle_renderChipPackScreenTiles(transition.r5);
        break;
    }

    default:
        update_chip_pack_link_sub_812CEF0(menu, link.r0, link.r8);
        break;
    }

    call_battle_renderChipPackScreenTilemap_sub_812CEF0();
    call_submenu_drawScreenElement_sub_812CEF0();
}

Next link_compareRecordsStep_812CEF0(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7, savedLR = LR;
    update_chip_pack_screen(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsSetState1C_812CFD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812CFD4;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812CFD4 call_link_dispatchModeHandler_803EAE4_sub_812CFD4(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812CFD4){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_link_menu_endState *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812CFD4;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812CFD4 call_camera_copyLinkStateToEnd_sub_812CFD4(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812CFD4){ G(Rec_update_link_menu_endState, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812CFD4(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812CFD4(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { Rec_link_players_ready_records *r0; u32 r2, r3, r6, r7; } call_sub_81323B0_result_sub_812CFD4;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812CFD4 call_sub_81323B0_sub_812CFD4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812CFD4){ G(Rec_link_players_ready_records, R0), R2, R3, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812CFD4;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812CFD4 call_sub_803DD60_sub_812CFD4(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812CFD4){ R0, R7 };
}

typedef struct { u32 r0, r1, r2; } call_camera_readLinkConnectionType_result_sub_812CFD4;
/* register form: generated wrapper: camera_readLinkConnectionType has no typed C interface yet */
static inline call_camera_readLinkConnectionType_result_sub_812CFD4 call_camera_readLinkConnectionType_sub_812CFD4(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_readLinkConnectionType);
    return (call_camera_readLinkConnectionType_result_sub_812CFD4){ R0, R1, R2 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7; bool c, v; } call_t4_transitionToTextState1C_result_sub_812CFD4;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812CFD4 call_t4_transitionToTextState1C_sub_812CFD4(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812CFD4){ R2, R3, R4, G(SubMenu, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result_sub_812CFD4;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result_sub_812CFD4 call_battle_renderChipPackScreenTilemap_sub_812CFD4(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result_sub_812CFD4){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_drawScreenElement_result_sub_812CFD4;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result_sub_812CFD4 call_submenu_drawScreenElement_sub_812CFD4(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result_sub_812CFD4){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_TYPE_8 = 8,
    LINK_TYPE_16 = 0x10,
    LINK_RECORD_SIZE_sub_812CFD4 = 0x10,
    LINK_TEXT_STATE = 0x1C
};

typedef struct {
    u32 status;
    SubMenu *menu;
    u32 linkState;
    u32 lastRecord;
    u32 expected;
    u32 matches;
    u32 compareLeft;
    u32 compareRight;
    bool useComparison;
} LinkMenuUpdate;

/* Check both players' records before accepting their connection types. */
static void check_link_records(LinkMenuUpdate *update) {
    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812CFD4();
    u32 linkData = call_get_eLinkStateUnk38_sub_812CFD4();
    call_sub_81323B0_result_sub_812CFD4 records = call_sub_81323B0_sub_812CFD4(linkData, (u32)(uintptr_t)update->menu);
    Rec_link_players_ready_records *firstRecord = records.r0;

    update->status = (u32)(uintptr_t)firstRecord;
    update->linkState = (u32)(uintptr_t)linkState;
    update->lastRecord = records.r7;
    update->expected = records.r2;
    update->matches = records.r3;
    update->useComparison = true;
    update->compareLeft = (u32)(uintptr_t)firstRecord;
    update->compareRight = 0xFFFFFFFFu;

    if ((u32)(uintptr_t)firstRecord == 0xFFFFFFFFu)
        return;

    update->lastRecord = (u32)(uintptr_t)firstRecord + LINK_RECORD_SIZE_sub_812CFD4;
    update->matches = 8;

    /* Each matching field advances the mask by one bit.
     * Both records must match both fields to clear it. */
    u32 record = (u32)(uintptr_t)firstRecord;
    do {
        u32 value = LD32(record + 4);
        update->expected = linkState->Unk_1c;
        update->compareLeft = value;
        update->compareRight = update->expected;
        if (value != update->expected)
            return;

        update->matches >>= 1;
        u32 field = LD16(record + 2);
        update->expected = linkState->LinkModeId;
        if (field == update->expected)
            update->matches >>= 1;

        record += LINK_RECORD_SIZE_sub_812CFD4;
    } while ((s32)record <= (s32)update->lastRecord);

    update->compareLeft = record;
    update->compareRight = update->lastRecord;
    if (update->matches != 0)
        return;

    u32 requestedType = update->menu->CursorBPrev;
    update->compareLeft = requestedType;
    update->compareRight = LINK_TYPE_8;
    if (requestedType != LINK_TYPE_16 && requestedType != LINK_TYPE_8)
        return;

    bool secondPlayer = call_sub_803DD60_sub_812CFD4().r0 != 0;
    call_camera_readLinkConnectionType_result_sub_812CFD4 types =
        call_camera_readLinkConnectionType_sub_812CFD4((u32)(uintptr_t)firstRecord);
    update->expected = types.r2;

    u32 localType = secondPlayer ? types.r1 : types.r0;
    u32 remoteType = secondPlayer ? types.r0 : types.r1;

    /* A type-16 request accepts either partner type.
     * A type-8 request requires a type-16 partner. */
    if (requestedType == LINK_TYPE_16) {
        update->compareLeft = localType;
        update->compareRight = LINK_TYPE_16;
        if (localType != LINK_TYPE_16)
            return;

        update->compareLeft = remoteType;
        if (remoteType != LINK_TYPE_16) {
            update->compareRight = LINK_TYPE_8;
            if (remoteType != LINK_TYPE_8)
                return;
        }
    } else {
        update->compareLeft = remoteType;
        update->compareRight = LINK_TYPE_16;
        if (remoteType != LINK_TYPE_16)
            return;

        update->compareLeft = localType;
        update->compareRight = LINK_TYPE_8;
        if (localType != LINK_TYPE_8)
            return;
    }

    update->menu->JumpOffset02 = LINK_TEXT_STATE;
    update->menu->SubStateOffset = 0;
    update->menu->JumpOffset03 = 0;
}

/* register form: The optional redraw replaces all pending low-register
 * results and flags. Commit them before the redraw so its wrappers can
 * preserve or replace them exactly as the original calls do. */
static void update_link_menu(u32 modeArg, u32 context, u32 menu,
                             u32 linkArg, u32 arg8, u32 arg9,
                             u32 arg11, u32 arg12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_812CFD4 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812CFD4(
            modeArg, context, linkArg, arg8, arg9, arg11, arg12);
    u32 status = dispatch.r0;

    if (status == 4) {
        menu = (u32)(uintptr_t)call_t4_transitionToTextState1C_sub_812CFD4(dispatch.r4, G(SubMenu, menu)).r5;
    } else if (status == 1) {
        SET_FLAGS_CMP(status, 1);
    } else {
        LinkMenuUpdate update = {
            .status = status,
            .menu = G(SubMenu, menu),
            .linkState = dispatch.r6,
            .lastRecord = dispatch.r7,
            .expected = dispatch.r2,
            .matches = dispatch.r3
        };

        if (!(status & 0x10)) {
            Rec_update_link_menu_endState *endState = call_camera_copyLinkStateToEnd_sub_812CFD4().r0;
            ST16(menu + 0xA, LD16(menu + 0x2A));
            ST16((u32)(uintptr_t)endState + 8, LD16(menu + 0x26));
        } else {
            SET_FLAGS_ADD(status, 0);
        }

        if (!(status & 8))
            check_link_records(&update);

        R2 = update.expected;
        R3 = update.matches;
        R4 = update.status;
        R6 = update.linkState;
        R7 = update.lastRecord;
        if (update.useComparison)
            SET_FLAGS_CMP(update.compareLeft, update.compareRight);
    }

    u32 displayFlags = LD8(menu + 0x1B);
    R0 = 0x10;
    R1 = displayFlags;
    SET_FLAGS_NZ(displayFlags & 0x10);

    if (displayFlags & 0x10) {
        call_battle_renderChipPackScreenTilemap_sub_812CFD4();
        call_submenu_drawScreenElement_sub_812CFD4();
    }
}

Next link_checkRecordsSetState1C_812CFD4(void) {
    update_link_menu(R3, R4, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsAndSetState14_812D0C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812D0C0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812D0C0 call_link_dispatchModeHandler_803EAE4_sub_812D0C0(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812D0C0){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812D0C0;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812D0C0 call_camera_copyLinkStateToEnd_sub_812D0C0(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812D0C0){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812D0C0(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812D0C0(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812D0C0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812D0C0 call_sub_81323B0_sub_812D0C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812D0C0){ R0, R2, R3, R6 };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; } call_chatbox_mask_eFlags2009F38_result_sub_812D0C0;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812D0C0 call_chatbox_mask_eFlags2009F38_sub_812D0C0(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812D0C0){ result, result == 0 };
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812D0C0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812D0C0 call_SetScreenFade_sub_812D0C0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812D0C0){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_transitionToTextState1C_result_sub_812D0C0;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812D0C0 call_t4_transitionToTextState1C_sub_812D0C0(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812D0C0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 value;
    u32 field;
    u32 expected;
    u32 checks;
    u32 compareLeft;
    u32 compareRight;
    u32 flagValue;
} LinkCheckResult;

/* Preserve carry and overflow when a later instruction updates only N and Z. */
static void set_link_check_flags(LinkCheckResult *result, u32 value,
                                 bool carry, bool overflow) {
    result->flagValue = value;
    if (overflow) {
        result->compareLeft = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->compareRight = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->compareLeft = 0;
        result->compareRight = carry ? 0 : 1;
    }
}

static LinkCheckResult update_link_check(u32 arg3, u32 context, SubMenu *state,
                                         u32 arg6, u32 arg8, u32 arg9,
                                         u32 arg11, u32 arg12) {
    state->TextParam = 0x13;

    call_link_dispatchModeHandler_803EAE4_result_sub_812D0C0 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812D0C0(arg3, context, arg6, arg8,
                                              arg9, arg11, arg12);
    u32 mode = dispatch.r0;
    LinkCheckResult result = {
        mode, dispatch.r1, dispatch.r2, dispatch.r3,
        mode, 1, mode - 1
    };

    if (mode == 4) {
        call_t4_transitionToTextState1C_result_sub_812D0C0 text =
            call_t4_transitionToTextState1C_sub_812D0C0(context, state);
        result.value = text.r0;
        result.field = text.r1;
        result.expected = text.r2;
        result.checks = text.r3;
        set_link_check_flags(&result, text.z ? 0 : (text.n ? 0x80000000u : 1),
                             text.c, text.v);
        return result;
    }

    if (mode == 1)
        return result;

    /* Publish the current link value unless the mode suppresses it. */
    bool overflow = false;
    if (!(mode & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812D0C0 camera =
            call_camera_copyLinkStateToEnd_sub_812D0C0();
        result.value = camera.result;
        overflow = camera.v;
        ST16(camera.result + 8, state->CursorBPrev);
        ST16(camera.result + 0xA, 0x800);
    }

    result.field = 8;
    if (mode & 8) {
        set_link_check_flags(&result, 8, false, overflow);
        return result;
    }

    LinkState *link = call_link_getELinkStateAddress_803E8F8_sub_812D0C0();
    u32 linkValue = call_get_eLinkStateUnk38_sub_812D0C0();
    call_sub_81323B0_result_sub_812D0C0 lookup = call_sub_81323B0_sub_812D0C0(linkValue, (u32)(uintptr_t)state);
    u32 record = lookup.r0;

    if (record == 0xFFFFFFFFu) {
        result.value = record;
        result.field = 0xFFFFFFFFu;
        result.expected = lookup.r2;
        result.checks = lookup.r3;
        result.compareLeft = record;
        result.compareRight = 0xFFFFFFFFu;
        result.flagValue = 0;
        return result;
    }

    /* Both fields in each of the two link records must match. */
    u32 lastRecord = record + 0x10;
    result.checks = 8;
    do {
        result.value = record;
        result.field = LD32(record + 4);
        result.expected = link->Unk_1c;
        if (result.field != result.expected) {
            result.compareLeft = result.field;
            result.compareRight = result.expected;
            result.flagValue = result.field - result.expected;
            return result;
        }
        result.checks >>= 1;

        result.field = LD16(record + 2);
        result.expected = link->LinkModeId;
        if (result.field != result.expected) {
            result.compareLeft = result.field;
            result.compareRight = result.expected;
            result.flagValue = result.field - result.expected;
            return result;
        }
        result.checks >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    result.value = record;
    result.compareLeft = record;
    result.compareRight = lastRecord;
    result.flagValue = result.checks;
    if (result.checks)
        return result;

    /* The chatbox test preserves the last matching halfword. */
    call_chatbox_mask_eFlags2009F38_result_sub_812D0C0 chat =
        call_chatbox_mask_eFlags2009F38_sub_812D0C0(8);
    if (chat.z) {
        result.value = chat.result;
        return result;
    }

    /* Close the chatbox and start the fade into the next link state. */
    call_chatbox_8040818();
    call_SetScreenFade_result_sub_812D0C0 fade = call_SetScreenFade_sub_812D0C0(0xC, 0x10);
    state->JumpOffset02 = 0x14;
    state->JumpOffset03 = 0;
    state->PetSlot = 0;

    call_camera_copyLinkStateToEnd_result_sub_812D0C0 camera =
        call_camera_copyLinkStateToEnd_sub_812D0C0();
    state->CursorBPrev = 0;
    ST16(camera.result + 8, 0);
    state->ListRow = 0xFEDC;
    ST16(camera.result + 0xA, 0xFEDC);

    result.value = camera.result;
    result.field = 0xFEDC;
    result.expected = fade.r2;
    result.checks = fade.r3;
    set_link_check_flags(&result, 0, camera.c, camera.v);
    return result;
}

Next link_checkRecordsAndSetState14_812D0C0(void) {
    LinkCheckResult result = update_link_check(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.value;
    R1 = result.field;
    R2 = result.expected;
    R3 = result.checks;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_runModeThenAdvanceStateAndDraw_812D164 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812D164;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812D164 call_link_dispatchModeHandler_803EAE4_sub_812D164(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812D164){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_link_battle_text_camera *r0; u32 r4; } call_camera_copyLinkStateToEnd_result_sub_812D164;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812D164 call_camera_copyLinkStateToEnd_sub_812D164(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812D164){ G(Rec_update_link_battle_text_camera, R0), R4 };
}

u8 read_link_state(void);
/* generated wrapper: getLinkState calls its typed function read_link_state directly (C values, no guest registers) */
static inline u32 call_getLinkState(void) {
    return read_link_state();
}

typedef struct { u32 r1, r2, r5; } call_chatbox_8040818_result_sub_812D164;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_812D164 call_chatbox_8040818_sub_812D164(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_812D164){ R1, R2, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_t4_transitionToTextState1C_result_sub_812D164;
/* register form: generated wrapper: t4_transitionToTextState1C has no typed C interface yet */
static inline call_t4_transitionToTextState1C_result_sub_812D164 call_t4_transitionToTextState1C_sub_812D164(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(t4_transitionToTextState1C);
    return (call_t4_transitionToTextState1C_result_sub_812D164){ R1, R2, R3, R4, R5, R6, R7 };
}

/* register form: called through its entry so the guest registers end up as the original leaves them */
static inline void call_copyBgTilesToBlock0_sub_812D164(void) {
    GUEST_CALL(copyBgTilesToBlock0);
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result_sub_812D164;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result_sub_812D164 call_battle_renderChipPackScreenTilemap_sub_812D164(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result_sub_812D164){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_drawScreenElement_result_sub_812D164;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result_sub_812D164 call_submenu_drawScreenElement_sub_812D164(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result_sub_812D164){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_t4_restoreBgTilemapAfterBattle_result_sub_812D164;
/* register form: generated wrapper: t4_restoreBgTilemapAfterBattle has no typed C interface yet */
static inline call_t4_restoreBgTilemapAfterBattle_result_sub_812D164 call_t4_restoreBgTilemapAfterBattle_sub_812D164(SubMenu *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(t4_restoreBgTilemapAfterBattle);
    return (call_t4_restoreBgTilemapAfterBattle_result_sub_812D164){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_selected_field_elements(void);
/* generated wrapper: submenu_clearSelectedFieldElements calls its typed function clear_selected_field_elements directly (C values, no guest registers) */
static inline void call_submenu_clearSelectedFieldElements_sub_812D164(void) {
    clear_selected_field_elements();
}

/* Text-state values kept in the object's byte at +0x1F. */
enum {
    TEXT_STATE_RESTORE_BG = 0x08,
    TEXT_STATE_IDLE       = 0x10,
    TEXT_STATE_FULL_DRAW  = 0x20
};

/* Bits of the link mode handler's status (when it is neither 1 nor 4). */
enum {
    LINK_STATUS_HOLD_TEXT   = 0x08,
    LINK_STATUS_SKIP_CAMERA = 0x10
};

typedef struct {
    u32 r0, r1, r4;   /* values the original leaves in these registers */
} TextUpdateResult;

/* register form: some paths end on this function's own CMP, others must keep the flags of
 * the last drawing call, and the thin adapter cannot branch between the two. */
static void leave_compare_flags_sub_812D164(u32 value, u32 against) {
    SET_FLAGS_CMP(value, against);
}

/* Per-frame update of the battle text box during link play: run the link mode handler,
 * advance the text state (countdown, then copy it to +2 and notify the chatbox), and redraw
 * the screen parts that the current state needs. `work` is the object in r5. */
static TextUpdateResult update_link_battle_text(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9,
                                                u32 r11, u32 r12) {
    TextUpdateResult result;
    call_link_dispatchModeHandler_803EAE4_result_sub_812D164 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812D164(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;
    u32 work = mode.r5;
    u32 bg_arg = mode.r6;

    result.r1 = mode.r1;
    result.r4 = mode.r4;

    if (status == 4) {
        call_t4_transitionToTextState1C_result_sub_812D164 transition =
            call_t4_transitionToTextState1C_sub_812D164(mode.r4, work);
        work = transition.r5;
        bg_arg = transition.r6;
        result.r1 = transition.r1;
        result.r4 = transition.r4;
    } else if (status != 1) {
        result.r4 = status;

        if (!(status & LINK_STATUS_SKIP_CAMERA)) {
            /* copy the object's two positions into the camera's end point */
            Rec_update_link_battle_text_camera *camera = call_camera_copyLinkStateToEnd_sub_812D164().r0;
            camera->unk_08 = LD16(work + 0x26);
            camera->unk_0A = LD16(work + 0x2A);
        }

        result.r1 = LINK_STATUS_HOLD_TEXT;
        if (!(status & LINK_STATUS_HOLD_TEXT)) {
            u32 delay = LD16(work + 0x28);
            if (delay != 0) {
                ST16(work + 0x28, delay - 1);
            } else if (call_getLinkState() != 0xC) {
                u32 state = LD8(work + 0x1F);
                if (state == TEXT_STATE_IDLE) {
                    result.r1 = 0;
                    ST16(work + 0x28, 0);
                }
                ST8(work + 2, state);
                call_chatbox_8040818_sub_812D164();
            }
        }
    }

    result.r0 = LD8(work + 0x1F);

    if (result.r0 == TEXT_STATE_FULL_DRAW) {
        call_copyBgTilesToBlock0_sub_812D164();
        call_battle_renderChipPackScreenTilemap_sub_812D164();
        call_submenu_drawScreenElement_result_sub_812D164 drawn = call_submenu_drawScreenElement_sub_812D164();
        result.r0 = drawn.r0;
        result.r1 = drawn.r1;
    } else if (result.r0 == TEXT_STATE_RESTORE_BG) {
        result.r0 = LD8(work + 3);
        if (result.r0 < 8) {
            call_t4_restoreBgTilemapAfterBattle_result_sub_812D164 restored =
                call_t4_restoreBgTilemapAfterBattle_sub_812D164(G(SubMenu, work), bg_arg);
            result.r0 = restored.r0;
            result.r1 = restored.r1;
        } else {
            leave_compare_flags_sub_812D164(result.r0, 8);
        }
    } else if (result.r0 != TEXT_STATE_IDLE) {
        call_submenu_clearSelectedFieldElements_sub_812D164();
        call_battle_renderChipPackScreenTilemap_sub_812D164();
        call_submenu_drawScreenElement_result_sub_812D164 drawn = call_submenu_drawScreenElement_sub_812D164();
        result.r0 = drawn.r0;
        result.r1 = drawn.r1;
    } else {
        leave_compare_flags_sub_812D164(result.r0, TEXT_STATE_IDLE);
    }

    return result;
}

Next link_runModeThenAdvanceStateAndDraw_812D164(void) {
    TextUpdateResult result = update_link_battle_text(R3, R4, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R4 = result.r4;
    RETURN_TO_CALLER();
}

/* ── link_initState10FromTwoHalfwords_812D204 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r7; } call_sub_803DD60_result;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result call_sub_803DD60(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result){ R0, R1, R7 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812D204;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812D204 call_camera_copyLinkStateToEnd_sub_812D204(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812D204){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D5D0_result_sub_812D204;
/* register form: generated wrapper: setThreeTableEntryFieldsFromPacked_812D5D0 has no typed C interface yet */
static inline call_sub_812D5D0_result_sub_812D204 call_sub_812D5D0_sub_812D204(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setThreeTableEntryFieldsFromPacked_812D5D0);
    return (call_sub_812D5D0_result_sub_812D204){ R0, R4, R5, R7 };
}

typedef struct { u32 r0, r4, r5, r7; } call_sub_812D934_result_sub_812D204;
/* register form: generated wrapper: chatbox_expandStringFromRamTable_812D934 has no typed C interface yet */
static inline call_sub_812D934_result_sub_812D204 call_sub_812D934_sub_812D204(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_expandStringFromRamTable_812D934);
    return (call_sub_812D934_result_sub_812D204){ R0, R4, R5, R7 };
}

typedef struct { u32 r3, r4, r5, r7; } call_sub_812D954_result_sub_812D204;
/* register form: generated wrapper: submenu_drawTileStrip_812D954 has no typed C interface yet */
static inline call_sub_812D954_result_sub_812D204 call_sub_812D954_sub_812D204(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawTileStrip_812D954);
    return (call_sub_812D954_result_sub_812D204){ R3, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4; SubMenu *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812D204;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812D204 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812D204(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812D204){ R1, R2, R3, R4, G(SubMenu, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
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
static SetupResult setup_camera_move(Rec_setup_camera_move_records *records, SubMenu *me) {
    SetupResult result;
    u32 first = records->unk_0A;
    u32 second = records->unk_1A;

    /* link_checkModeByteOrStateBits_803DD60 decides which record is the start and which is the end */
    if (call_sub_803DD60().r0 != 0) {
        me->ListRow = second;
        me->PieceY = first;
    } else {
        me->ListRow = first;
        me->PieceY = second;
    }

    u32 camera = call_camera_copyLinkStateToEnd_sub_812D204().r0;
    ST16(camera + 0xA, 0xFEDB);
    me->CursorBPrev = 0;
    ST16(camera + 8, 0);

    me->JumpOffset02 = 0x10;
    me->ByteTimer = 0;
    me->JumpOffset03 = 0;
    me->PieceXOrCount = 0;

    u32 found = call_sub_812D5D0_sub_812D204(me->PieceY, 3, 1).r0;
    me->PageScroll = call_sub_812D934_sub_812D204(found, 1).r0;
    call_sub_812D954_sub_812D204(1, (uintptr_t)me);

    u32 from = me->ListRow;
    u32 to = me->PieceY;
    if (from == to && from == 0) {
        me->JumpOffset02 = 0x28;
        me->JumpOffset03 = 0;
        me = call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812D204(0x3C, (uintptr_t)records, (uintptr_t)me).r5;
        me->PetSlot = 0;

        camera = call_camera_copyLinkStateToEnd_sub_812D204().r0;
        me->CursorBPrev = 0;
        ST16(camera + 8, 0);
        me->ListRow = 0xFEDC;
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

/* link_initState10FromTwoHalfwords_812D204(r4 = records, r5 = object) -> r0, r1, nz (r2, r3, c, v, lr are left by the callees) */
Next link_initState10FromTwoHalfwords_812D204(void) {
    SetupResult result = setup_camera_move(G(Rec_setup_camera_move_records, R4), G(SubMenu, R5));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── submenu_initChipPackScreen_812D298 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline u32 call_submenu_getWork(void) {
    return (u32)(uintptr_t)submenu_work_address();
}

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

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_812D298(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sub_812D298(void) {
    hide_chatbox_visible();
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_initChipSearchList_result;
/* register form: generated wrapper: battle_initChipSearchList has no typed C interface yet */
static inline call_battle_initChipSearchList_result call_battle_initChipSearchList(u32 r7, u32 r8) {
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_initChipSearchList);
    return (call_battle_initChipSearchList_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

call_decompAndCopyData_result_sub_812D310 run_decomp_init_sequence(void);
/* generated wrapper: submenu_loadChipPackScreenAssets_812D310 calls its typed function run_decomp_init_sequence directly (C values, no guest registers) */
static inline void call_sub_812D310(void) {
    run_decomp_init_sequence();
}

void load_background_tile_blocks(void);
/* generated wrapper: bg_copyTwoRegionsToTileBlock1_812D378 calls its typed function load_background_tile_blocks directly (C values, no guest registers) */
static inline void call_sub_812D378_sub_812D298(void) {
    load_background_tile_blocks();
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderChipPackScreenTilemap_result_sub_812D298;
/* register form: generated wrapper: battle_renderChipPackScreenTilemap has no typed C interface yet */
static inline call_battle_renderChipPackScreenTilemap_result_sub_812D298 call_battle_renderChipPackScreenTilemap_sub_812D298(void) {
    GUEST_CALL(battle_renderChipPackScreenTilemap);
    return (call_battle_renderChipPackScreenTilemap_result_sub_812D298){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_submenu_drawScreenElement_result_sub_812D298;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result_sub_812D298 call_submenu_drawScreenElement_sub_812D298(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result_sub_812D298){ R3, R4, R5, R6, R7 };
}

typedef struct { SubMenu *r5; } call_sub_812D528_result_sub_812D298;
/* register form: generated wrapper: enterLoc812D532WithR2C6_812D528 has no typed C interface yet */
static inline call_sub_812D528_result_sub_812D298 call_sub_812D528_sub_812D298(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(enterLoc812D532WithR2C6_812D528);
    return (call_sub_812D528_result_sub_812D298){ G(SubMenu, R5) };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){ result.index, result.byte };
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_812D298(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

/* Battle screen setup. `buffer` is the work buffer from submenu_getWork and
 * stays the same for the whole function: the original never reloads it, so
 * the fill and the chip search list both use this value. The original's r7
 * is returned so the adapter can restore it on exit. */
#define BATTLE_RENDER_INFO_INIT 0x1F40

u32 init_battle_screen(u32 r8, u32 entry_r7) {
    u32 buffer = call_submenu_getWork();

    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0();
    call_toolkit_applyOverlayPalette_80015FC(0x10);

    call_battle_resetEStructRecords_8046664_sub_812D298();
    call_chatbox_8040818_sub_812D298();

    /* Reset the render info block: one halfword set to the init value,
     * then six halfwords cleared. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = BATTLE_RENDER_INFO_INIT;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    call_ZeroFillByEightWords(buffer, 0x80);
    call_battle_initChipSearchList(buffer, r8);
    call_sub_812D310();
    call_sub_812D378_sub_812D298();
    call_battle_renderChipPackScreenTilemap_sub_812D298();

    /* The screen-element call's r4..r7 are the arguments to enterLoc812D532WithR2C6_812D528. */
    call_submenu_drawScreenElement_result_sub_812D298 draw = call_submenu_drawScreenElement_sub_812D298();
    u32 status_base = (uintptr_t)call_sub_812D528_sub_812D298(draw.r4, draw.r5, draw.r6, draw.r7).r5;

    /* Advance the battle object animation table and store its two result
     * bytes into the status block. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8(0, dword_8129180);
    ST8(status_base + 0x17, anim.index);
    ST8(status_base + 0x18, anim.byte);

    call_SetScreenFade_sub_812D298(8, 0x10);

    /* The original pops its saved r7 on return. */
    return entry_r7;
}

/* submenu_initChipPackScreen_812D298: r8 is an input and is left as the callee wrappers set it.
 * r7 is restored to its entry value. */
Next submenu_initChipPackScreen_812D298(void) {
    R7 = init_battle_screen(R8, R7);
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

CopyListResult process_copy_list(u32 entry, u32 r1, u32 r3);

/* Runs the three init loaders, then decompresses or copies each asset of the chip
 * pack screen's table to its destination. The returned struct carries nothing:
 * it is all zero and callers ignore it. */
call_decompAndCopyData_result_sub_812D310 run_decomp_init_sequence(void) {
    call_decomp_buildInitRefTable_812AF3C();
    call_loadDecompressedAsset_812AF78();
    call_textScript_loadAndRunEmbeddedArchive_812AF84();
    /* The table has entries, so the two incoming scratch values are unused. */
    process_copy_list(A_decompInitRefTable_812D32C, 0, 0);
    return (call_decompAndCopyData_result_sub_812D310){ 0 };
}

/* submenu_loadChipPackScreenAssets_812D310 */
Next submenu_loadChipPackScreenAssets_812D310(void) {
    run_decomp_init_sequence();
    RETURN_TO_CALLER();
}
