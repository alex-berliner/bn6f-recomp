/*
 * dat34.c: readable functions of bn6f dat34.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── commMenu_runStateAndUpdateSprites_812DAE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_812DAE4;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_812DAE4 call_entity_runAllUpdateHandlers_80465BC_sub_812DAE4(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_812DAE4){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_sub_812DAE4;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_812DAE4 call_battle_updateEStructSprites_80465F8_sub_812DAE4(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_812DAE4){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812DAE4;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812DAE4 call_eStruct200BC30_getJumpOffset00_sub_812DAE4(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812DAE4){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812DAE4;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812DAE4 call_battleObject_setupCustomChipCursorState_803C59C_sub_812DAE4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812DAE4){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* commMenu_runStateAndUpdateSprites_812DAE4 (0812DAE4): update the entity record in r5.
 * Byte +2 of the record selects a handler from the table at A_off_812DB10.
 * The selector is used as a raw byte offset into the table, as the original does.
 * Returns the jump offset, which the adapter needs to set the flags. */

/* Calls the selected handler through its code address. r0 = handler, r1 = selector. */
static void run_selected_handler(u32 handler, u32 selector) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = selector;
    GUEST_CALL_ADDR(handler);
}

static u32 update_selected_record(Rec_update_selected_record_record *record) {
    u32 selector = record->unk_02;
    u32 handler = off_812DB10[selector / sizeof(*off_812DB10)];
    run_selected_handler(handler, selector);

    call_entity_runAllUpdateHandlers_80465BC_sub_812DAE4();
    call_battle_updateEStructSprites_80465F8_sub_812DAE4();

    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_sub_812DAE4().r0;
    if (jump_offset != 0) {
        /* Reset the custom chip cursor state. Its own flags are not reproduced:
         * the adapter sets flags from the jump offset compare (Z is exact). */
        call_battleObject_setupCustomChipCursorState_803C59C_sub_812DAE4(0, 0);
    }
    return jump_offset;
}

Next commMenu_runStateAndUpdateSprites_812DAE4(void) {
    u32 jump_offset = update_selected_record(G(Rec_update_selected_record_record, R5));
    SET_FLAGS_CMP(jump_offset, 0);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsThenLoadSubmenu_812DB44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812DB44;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812DB44 call_link_dispatchModeHandler_803EAE4_sub_812DB44(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812DB44){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812DB44;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812DB44 call_camera_copyLinkStateToEnd(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812DB44){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812DB44(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812DB44;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812DB44 call_sub_81323B0_sub_812DB44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812DB44){ R0, R2, R3, R6 };
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool n; bool c; bool v; } call_IsScreenFadeActive_result_sub_812DB44;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812DB44 call_IsScreenFadeActive_sub_812DB44(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812DB44){ result, 1, 0, (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_sub_812E9AC_result;
/* register form: generated wrapper: submenu_initScreen_812E9AC has no typed C interface yet */
static inline call_sub_812E9AC_result call_sub_812E9AC(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_initScreen_812E9AC);
    return (call_sub_812E9AC_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_loadSelectedEntry_result;
/* register form: generated wrapper: submenu_loadSelectedEntry has no typed C interface yet */
static inline call_submenu_loadSelectedEntry_result call_submenu_loadSelectedEntry(void) {
    GUEST_CALL(submenu_loadSelectedEntry);
    return (call_submenu_loadSelectedEntry_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812DB44;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812DB44 call_sub_812ED58_sub_812DB44(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812DB44){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Status returned by the link mode handler */
enum {
    LINK_STATUS_IDLE = 1,
    LINK_STATUS_DONE = 4,
    LINK_STATUS_KEEP_STATE = 0x10, /* bit: don't reset the link state copy */
    LINK_STATUS_BUSY = 8           /* bit: nothing more to do this frame */
};

#define LINK_ENTRY_TAG   0xFEDC
#define LINK_ENTRY_SIZE  0x10
#define NO_LINK_ENTRY    0xFFFFFFFF

/* r0-r3 plus the flags, the latter encoded as operands the adapter can apply directly */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 carryA, carryB; /* an ADD of these gives the wanted C and V */
    u32 nzValue;        /* a value with the wanted N and Z */
} LinkWaitResult;

static LinkWaitResult link_wait_result(u32 r0, u32 r1, u32 r2, u32 r3, u32 nzValue, bool c, bool v) {
    LinkWaitResult result;
    result.r0 = r0;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;
    result.carryA = c ? (v ? 0x80000000 : 0xFFFFFFFF) : (v ? 0x7FFFFFFF : 0);
    result.carryB = c ? (v ? 0x80000000 : 1) : (v ? 1 : 0);
    result.nzValue = nzValue;
    return result;
}

/* Result whose flags are those of CMP a, b */
static LinkWaitResult link_wait_compared(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    u32 diff = a - b;
    bool overflow = (((a ^ b) & (a ^ diff)) >> 31) != 0;
    return link_wait_result(r0, r1, r2, r3, diff, a >= b, overflow);
}

/* A value with the given N and Z flags */
static u32 link_wait_nz_value(bool n, bool z) {
    return z ? 0 : (n ? 0x80000000 : 1);
}

/* Run the link mode handler for a menu. Once both received link entries match
 * this console's state and no screen fade is running, load the selected entry. */
static LinkWaitResult update_link_wait(SubMenu *menu, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9,
                                       u32 r11, u32 r12) {
    menu->MenuFlags = 0;
    menu->TextParam = 0xC;

    call_link_dispatchModeHandler_803EAE4_result_sub_812DB44 handler =
        call_link_dispatchModeHandler_803EAE4_sub_812DB44(r3, r4, r6, r8, r9, r11, r12);
    u32 status = handler.r0;

    if (status == LINK_STATUS_DONE) {
        call_sub_812ED58_result_sub_812DB44 done = call_sub_812ED58_sub_812DB44(handler.r4, menu);
        return link_wait_result(done.r0, done.r1, done.r2, done.r3,
                                link_wait_nz_value(done.n, done.z), done.c, done.v);
    }
    if (status == LINK_STATUS_IDLE)
        return link_wait_compared(status, handler.r1, handler.r2, handler.r3,
                                  status, LINK_STATUS_IDLE);

    u32 r0 = status;
    u32 r1 = LINK_STATUS_KEEP_STATE;
    bool carry = false;
    bool overflow = false;

    if (!(status & LINK_STATUS_KEEP_STATE)) {
        /* reset the copy of the link state */
        call_camera_copyLinkStateToEnd_result_sub_812DB44 copy = call_camera_copyLinkStateToEnd();
        menu->CursorBPrev = 0;
        ST16(copy.result + 8, 0);
        ST16(copy.result + 0xA, LINK_ENTRY_TAG);
        r0 = copy.result;
        r1 = LINK_ENTRY_TAG;
        carry = copy.c;
        overflow = copy.v;
    }

    if (status & LINK_STATUS_BUSY)
        return link_wait_result(r0, LINK_STATUS_BUSY, handler.r2, handler.r3,
                                status & LINK_STATUS_BUSY, carry, overflow);

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812DB44();
    call_sub_81323B0_result_sub_812DB44 found = call_sub_81323B0_sub_812DB44(call_get_eLinkStateUnk38(), (uintptr_t)menu);
    u32 entries = found.r0;

    if (entries == NO_LINK_ENTRY)
        return link_wait_compared(entries, NO_LINK_ENTRY, found.r2, found.r3,
                                  entries, NO_LINK_ENTRY);

    /* both entries must agree with the local link state */
    u32 entry = entries;
    u32 lastEntry = entries + LINK_ENTRY_SIZE;
    u32 remaining = 8;
    do {
        u32 theirs = LD32(entry + 4);
        u32 ours = linkState->Unk_1c;
        if (theirs != ours)
            return link_wait_compared(entries, theirs, ours, remaining, theirs, ours);
        remaining >>= 1;

        theirs = LD16(entry + 2);
        ours = linkState->LinkModeId;
        if (theirs != ours)
            return link_wait_compared(entries, theirs, ours, remaining, theirs, ours);

        theirs = LD16(entry + 0xA);
        if (theirs != LINK_ENTRY_TAG)
            return link_wait_compared(entries, theirs, LINK_ENTRY_TAG, remaining,
                                      theirs, LINK_ENTRY_TAG);
        remaining >>= 1;

        entry += LINK_ENTRY_SIZE;
    } while ((s32)entry <= (s32)lastEntry);

    if (remaining != 0) {
        /* C and V are left over from the loop's final pointer comparison */
        bool loopOverflow = (((entry ^ lastEntry) & (entry ^ (entry - lastEntry))) >> 31) != 0;
        return link_wait_result(entries, LINK_ENTRY_TAG, LINK_ENTRY_TAG, remaining,
                                remaining, entry >= lastEntry, loopOverflow);
    }

    call_IsScreenFadeActive_result_sub_812DB44 fade = call_IsScreenFadeActive_sub_812DB44();
    if (fade.z)
        return link_wait_result(fade.result, fade.value, LINK_ENTRY_TAG, fade.value2,
                                link_wait_nz_value(fade.n, fade.z), fade.c, fade.v);

    menu->JumpOffset02 = 4;
    menu->PetSlot = 0;
    menu->ListRow = LINK_ENTRY_TAG;
    call_sub_812E9AC(entry, (uintptr_t)menu, (uintptr_t)linkState);

    call_submenu_loadSelectedEntry_result loaded = call_submenu_loadSelectedEntry();
    return link_wait_result(loaded.r0, loaded.r1, loaded.r2, loaded.r3,
                            link_wait_nz_value(loaded.n, loaded.z), loaded.c, loaded.v);
}

/* link_checkRecordsThenLoadSubmenu_812DB44(r5 = menu; r3 r4 r6 r8 r9 r11 r12 passed on to the mode handler) -> r0-r3, nzcv
 * r4 and r6 are restored because the calls made along the way overwrite them. */
Next link_checkRecordsThenLoadSubmenu_812DB44(void) {
    u32 savedR4 = R4, savedR6 = R6;
    LinkWaitResult result = update_link_wait(G(SubMenu, R5), R3, savedR4, savedR6, R8, R9, R11, R12);
    R4 = savedR4, R6 = savedR6;
    R0 = result.r0, R1 = result.r1;
    R2 = result.r2, R3 = result.r3;
    SET_FLAGS_ADD(result.carryA, result.carryB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── submenu_linkCheckSelection_812DBE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: submenu_getSelectedTile has no typed C interface yet */
static inline u32 call_submenu_getSelectedTile(void) {
    GUEST_CALL(submenu_getSelectedTile);
    return R0;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812DBE0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812DBE0 call_link_dispatchModeHandler_803EAE4_sub_812DBE0(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812DBE0){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_check_partner_records_cameraState *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812DBE0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812DBE0 call_camera_copyLinkStateToEnd_sub_812DBE0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812DBE0){ G(Rec_check_partner_records_cameraState, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812DBE0;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812DBE0 call_eStruct200BC30_getJumpOffset00_sub_812DBE0(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812DBE0){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812DBE0(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812DBE0(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result_sub_812DBE0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812DBE0 call_sub_81323B0_sub_812DBE0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812DBE0){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812DBE0;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812DBE0 call_e_compareLinkStates_sub_812DBE0(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812DBE0){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_sub_812F014_result_sub_812DBE0;
/* register form: generated wrapper: commMenu_resetLinkOrStartWaitAndSetState1C_812F014 has no typed C interface yet */
static inline call_sub_812F014_result_sub_812DBE0 call_sub_812F014_sub_812DBE0(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(commMenu_resetLinkOrStartWaitAndSetState1C_812F014);
    return (call_sub_812F014_result_sub_812DBE0){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812DBE0;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812DBE0 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812DBE0(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812DBE0){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result call_sub_803DD60(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result){ R0, R7 };
}

typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result_sub_812DBE0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812DBE0 call_SetScreenFade_sub_812DBE0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812DBE0){ R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_812ED58_result_sub_812DBE0;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812DBE0 call_sub_812ED58_sub_812DBE0(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812DBE0){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r3; bool z, n; } call_IsScreenFadeActive_result_sub_812DBE0;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812DBE0 call_IsScreenFadeActive_sub_812DBE0(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812DBE0){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_sub_812ECAC_result;
/* register form: generated wrapper: submenu_handleCursorAndABInput_812ECAC has no typed C interface yet */
static inline call_sub_812ECAC_result call_sub_812ECAC(u32 r2, SubMenu *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_handleCursorAndABInput_812ECAC);
    return (call_sub_812ECAC_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; } call_sub_812F000_result_sub_812DBE0;
/* register form: generated wrapper: chatbox_runScript41AndSetState30_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812DBE0 call_sub_812F000_sub_812DBE0(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript41AndSetState30_812F000);
    return (call_sub_812F000_result_sub_812DBE0){ R1, R2, R3 };
}

void load_selected_entry(void);
/* generated wrapper: submenu_loadSelectedEntry calls its typed function load_selected_entry directly (C values, no guest registers) */
static inline void call_submenu_loadSelectedEntry_sub_812DBE0(void) {
    load_selected_entry();
}

void restore_saved_registers_and_return(void);
/* generated wrapper: nullsub_812EFD4 calls its typed function restore_saved_registers_and_return directly (C values, no guest registers) */
static inline void call_sub_812EFD4(void) {
    restore_saved_registers_and_return();
}

#define PARTNER_RECORD_SIZE   0x10
#define PARTNER_RECORD_COUNT  2
#define NO_PARTNER_RECORDS    0xFFFFFFFF
#define PARTNER_ID_LIMIT      0x814C
#define PARTNER_ID_UNSET      0xFEDC

/* True if both partner records agree with the local link state. */
static bool partner_records_match(u32 records, Rec_partner_records_match_linkState *linkState) {
    u32 i;

    for (i = 0; i < PARTNER_RECORD_COUNT; i++) {
        Rec_partner_records_match_record *record = G(Rec_partner_records_match_record, records + i * PARTNER_RECORD_SIZE);

        if (record->unk_04 != linkState->unk_1C)
            return false;
        if (record->unk_02 != linkState->unk_0A)
            return false;
    }
    return true;
}

/* If the screen fade check reports nonzero, run the follow-up step. */
static void finish_after_fade(SubMenu *menu) {
    if (!call_IsScreenFadeActive_sub_812DBE0().z)
        call_sub_812ECAC(PARTNER_ID_LIMIT, menu);    /* r2 still holds the ID limit here */
}

/* Compare the two partners' records and advance the menu accordingly. */
static void check_partner_records(SubMenu *menu) {
    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812DBE0();
    u32 records = call_sub_81323B0_sub_812DBE0(call_get_eLinkStateUnk38_sub_812DBE0(), (uintptr_t)menu).r0;
    u32 lastRecord;
    u32 comparison;

    if (records == NO_PARTNER_RECORDS)
        return;

    lastRecord = records + PARTNER_RECORD_SIZE;
    if (!partner_records_match(records, G(Rec_partner_records_match_linkState, linkState)))
        return;

    if (LD16(records + 0xA) > PARTNER_ID_LIMIT || LD16(lastRecord + 0xA) > PARTNER_ID_LIMIT) {
        finish_after_fade(menu);
        return;
    }

    comparison = call_e_compareLinkStates_sub_812DBE0(records).r0;

    if ((s32)comparison <= 2) {
        u32 result = call_sub_812F014_sub_812DBE0((uintptr_t)menu, lastRecord).r0;

        menu->Unk_16 = 1;
        menu->TextParam = 4;
        if (result != 2) {
            u32 nextState = 3;

            menu = G(SubMenu, call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812DBE0(0x40, records, (uintptr_t)menu).r5);
            if (menu->CursorBPrev == 8)
                nextState = 4;
            menu->TextParam = nextState;
            menu->CursorBPrev = 0x10;
        }
    } else if (comparison == 0xFF) {
        finish_after_fade(menu);
    } else {
        u32 record = records;

        if (call_sub_803DD60().r0 != 0)
            record += PARTNER_RECORD_SIZE;

        if (LD16(record + 0xA) != PARTNER_ID_UNSET) {
            Rec_check_partner_records_cameraState *cameraState;

            menu->JumpOffset02 = 8;
            menu->JumpOffset03 = 0;
            cameraState = call_camera_copyLinkStateToEnd_sub_812DBE0().r0;
            menu->CursorBPrev = 2;
            cameraState->unk_08 = 2;
            call_SetScreenFade_sub_812DBE0(0xC, 0x10);
        }
    }
}

/* Act on the link mode handler's result: 4, 1, or otherwise a set of bits. */
static void handle_link_mode(u32 mode, u32 r4AfterDispatch, SubMenu *menu) {
    if (mode == 4) {
        call_sub_812ED58_sub_812DBE0(r4AfterDispatch, menu);
        return;
    }
    if (mode == 1)
        return;

    /* Unless bit 0x10 is set, publish the menu state and selected tile. */
    if (!(mode & 0x10)) {
        Rec_check_partner_records_cameraState *cameraState = call_camera_copyLinkStateToEnd_sub_812DBE0().r0;

        cameraState->unk_08 = menu->CursorBPrev;
        cameraState->unk_0A = menu->ListRow;
    }

    if (mode & 8) {
        if (call_eStruct200BC30_getJumpOffset00_sub_812DBE0().r0 == 0)
            call_sub_812F000_sub_812DBE0(4, mode, menu);
        return;
    }

    check_partner_records(menu);
}

/* One update of the link submenu: record the selected tile, run the link mode
 * handler, act on its result, then reload the selected entry. */
static void update_link_submenu(u32 r3, u32 r4, SubMenu *menu, u32 r6,
                                u32 r8, u32 r9, u32 r11, u32 r12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_812DBE0 dispatch;

    menu->TextParam = 0xC;
    menu->ListRow = call_submenu_getSelectedTile();

    dispatch = call_link_dispatchModeHandler_803EAE4_sub_812DBE0(r3, r4, r6, r8, r9, r11, r12);
    handle_link_mode(dispatch.r0, dispatch.r4, menu);

    call_submenu_loadSelectedEntry_sub_812DBE0();
    call_sub_812EFD4();
}

Next submenu_linkCheckSelection_812DBE0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    update_link_submenu(R3, r4, G(SubMenu, r5), r6, R8, R9, R11, R12);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByJumpOffset03_812DD08 ── */
/* Handler jump table: the byte at object+3 is an unscaled byte offset into the table. */

/* What the original leaves behind: r0 from the handler, r4-r7 and lr restored from the
 * entry values by its pop {r4-r7,pc}, r5 still the object pointer. */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 lr;
} HandlerReturn;

/* register form: a call through a code address (the original's mov lr, pc; bx r0).
 * Sets r0 to the handler address and r1 to the index byte, then returns the handler's r0. */
static u32 call_handler(u32 target, u32 index) {
    R0 = target;
    R1 = index;
    GUEST_CALL_ADDR(target);
    return R0;
}

/* Calls the handler selected by object+3, then yields the registers the original restores. */
static HandlerReturn dispatch_handler(u32 saved_r4, SubMenu *object, u32 saved_r6,
                                      u32 saved_r7, u32 saved_lr) {
    u32 index = object->JumpOffset03;
    u32 target = off_812DD1C[index / sizeof(*off_812DD1C)];
    HandlerReturn out;

    out.r0 = call_handler(target, index);
    out.r4 = saved_r4;   /* entry values, as the pop restores them */
    out.r5 = (uintptr_t)object;
    out.r6 = saved_r6;
    out.r7 = saved_r7;
    out.lr = saved_lr;   /* the return address the pop jumps to */
    return out;
}

/* submenu_dispatchByJumpOffset03_812DD08(r4-r7, lr, r5 = object) -> r0; other registers are left as the handler leaves them. */
Next submenu_dispatchByJumpOffset03_812DD08(void) {
    HandlerReturn ret = dispatch_handler(R4, G(SubMenu, R5), R6, R7, LR);
    R0 = ret.r0;
    R4 = ret.r4;
    R5 = ret.r5;
    R6 = ret.r6;
    R7 = ret.r7;
    LR = ret.lr;
    RETURN_TO_CALLER();
}

/* ── link_runModeHandlerAndFadeStep_812DD2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C call_link_dispatchModeHandler_803EAE4_sub_812DD2C(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812DD2C(void) {
    return (u32)(uintptr_t)copy_link_state_to_end();
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C call_eStruct200BC30_getJumpOffset00_sub_812DD2C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C){ R0, R1 };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812DD2C(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812DD2C(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r6, r7; } call_sub_81323B0_result_sub_812DD2C;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812DD2C call_sub_81323B0_sub_812DD2C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812DD2C){ R0, R2, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_812ED58_result;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result call_sub_812ED58(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812DD2C;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812DD2C call_IsScreenFadeActive_sub_812DD2C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812DD2C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; SubMenu *r5; } call_battle_restoreMapBackground_result;
/* register form: generated wrapper: battle_restoreMapBackground has no typed C interface yet */
static inline call_battle_restoreMapBackground_result call_battle_restoreMapBackground(SubMenu *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battle_restoreMapBackground);
    return (call_battle_restoreMapBackground_result){ R2, G(SubMenu, R5) };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812DD2C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812DD2C call_SetScreenFade_sub_812DD2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812DD2C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F000_result;
/* register form: generated wrapper: chatbox_runScript41AndSetState30_812F000 has no typed C interface yet */
static inline call_sub_812F000_result call_sub_812F000(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript41AndSetState30_812F000);
    return (call_sub_812F000_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* link_runModeHandlerAndFadeStep_812DD2C: screen-fade step of the link mode handler (bn6f 0812DD2C-0812DDE8).
 *
 * Inputs r3 r4 r5 r6 r8 r9 r11 r12. The original pushes and pops r4-r7, so r4-r6
 * are returned as they came in. The exit flags come from the last flag-setting
 * instruction on each path, which is either a compare made here or a callee's flags.
 * Both are expressed as compare operands, so the adapter sets N,Z,C,V without branching. */

/* Operands for a CMP that reproduces the given N, Z, C, V. */
typedef struct { u32 a; u32 b; } FlagOps;

static FlagOps flags_for(bool z, bool n, bool c, bool v) {
    FlagOps op;
    if (z) {
        /* Equal operands: Z=1, C=1, N=0, V=0. */
        op.a = 1;
        op.b = 1;
    } else if (!v) {
        if (!n && !c)      { op.a = 0;           op.b = 0x80000001u; }
        else if (!n && c)  { op.a = 2;           op.b = 1; }
        else if (n && !c)  { op.a = 0;           op.b = 1; }
        else               { op.a = 0xFFFFFFFFu; op.b = 0; }
    } else {
        /* Signed overflow: the sign of the difference is opposite to the true sign. */
        if (c) { op.a = 0x80000000u; op.b = 1; }
        else   { op.a = 1;           op.b = 0x80000001u; }
    }
    return op;
}

typedef struct { u32 r0; u32 r2; FlagOps flags; } FadeFlow;
typedef struct { u32 r0; u32 r2; u32 r4; u32 r5; u32 r6; FlagOps flags; } FadeExit;

static FadeFlow fade_flow_result(u32 r0, u32 r2, FlagOps flags) {
    FadeFlow f;
    f.r0 = r0;
    f.r2 = r2;
    f.flags = flags;
    return f;
}

/* Walk the entries first, first+0x10, up to first+0x10 (two entries), checking each
 * against the link state at 'link'. Returns the value r2 holds where the walk stops:
 * the failing operand, or 0x814C if every check passes. Reads only. */
static u32 scan_entries(u32 first, Rec_scan_entries_link *link) {
    u32 p = first;
    u32 last = first + 0x10;
    do {
        u32 r2 = link->unk_1C;
        if (LD32(p + 4) != r2)
            return r2;
        r2 = link->unk_0A;
        if (LD16(p + 2) != r2)
            return r2;
        if (LD16(p + 8) == 0)
            return r2;
        r2 = 0x814C;
        if (LD16(p + 0xA) > r2)
            return r2;
        p += 0x10;
    } while ((s32)p <= (s32)last);
    return 0x814C;
}

/* Restore the map background, set the fade step to 4 and start the screen fade. */
static FadeFlow restore_map_and_fade(SubMenu *r5, u32 r6) {
    call_battle_restoreMapBackground_result b = call_battle_restoreMapBackground(r5, r6);
    b.r5->JumpOffset03 = 4;
    call_SetScreenFade_result_sub_812DD2C f = call_SetScreenFade_sub_812DD2C(8, 0x10);
    return fade_flow_result(f.r0, f.r2, flags_for(f.z, f.n, f.c, f.v));
}

static FadeFlow fade_flow(u32 r3, u32 r4, SubMenu *r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    r5->TextParam = 0x13;
    call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C d =
        call_link_dispatchModeHandler_803EAE4_sub_812DD2C(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = d.r0;
    r4 = d.r4;
    r5 = d.r5;
    r6 = d.r6;

    if (mode == 4) {
        /* Mode 4: submenu_setState1cAndRunScript_812ED58 first, then restore the map and fade. r6 is the value
         * submenu_setState1cAndRunScript_812ED58 leaves. */
        call_sub_812ED58_result s = call_sub_812ED58(r4, r5);
        return restore_map_and_fade(G(SubMenu, s.r5), s.r6);
    }
    if (mode == 1)
        return fade_flow_result(mode, d.r2, flags_for(true, false, true, false));

    /* Neither 4 nor 1: the mode bits decide the rest. */
    u32 bits = mode;
    if ((bits & 0x10) == 0) {
        /* Copy the link-state rectangle into the camera's end entry.
         * The mode bits are unaffected by this call. */
        u32 cam = call_camera_copyLinkStateToEnd_sub_812DD2C();
        ST16(cam + 8, r5->CursorBPrev);
        ST16(cam + 0xA, r5->ListRow);
    }
    if ((bits & 8) != 0) {
        call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C jump = call_eStruct200BC30_getJumpOffset00_sub_812DD2C();
        if (jump.r0 == 0) {
            call_sub_812F000_result f = call_sub_812F000(8, bits, r5);
            return fade_flow_result(f.r0, f.r2, flags_for(f.z, f.n, f.c, f.v));
        }
    }

    /* The link-state address is kept as 'link'. It is the r6 the original uses from
     * here on, since link_storeRecordsAndGetCounterSlot_81323B0 does not change it. */
    LinkState *link = call_link_getELinkStateAddress_803E8F8_sub_812DD2C();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812DD2C();
    call_sub_81323B0_result_sub_812DD2C s = call_sub_81323B0_sub_812DD2C(unk38, (uintptr_t)r5);

    u32 r2_at_check;
    if (s.r0 == 0xFFFFFFFFu) {
        r2_at_check = s.r2;
    } else {
        r2_at_check = scan_entries(s.r0, G(Rec_scan_entries_link, link));
    }

    /* Fade check. */
    call_IsScreenFadeActive_result_sub_812DD2C fade = call_IsScreenFadeActive_sub_812DD2C();
    if (fade.z)
        return fade_flow_result(fade.r0, r2_at_check, flags_for(fade.z, fade.n, fade.c, fade.v));

    if (r5->JumpOffset03 == 4) {
        r5->JumpOffset03 = 8;
        r5->CursorBPrev = 4;
        /* Last flag-setting op is MOVS r0,#4 (N=0, Z=0); C=1 from CMP(4,4) earlier. */
        return fade_flow_result(4, r2_at_check, flags_for(false, false, true, false));
    }
    return restore_map_and_fade(r5, (uintptr_t)link);
}

static FadeExit fade_dispatch(u32 r3, u32 r4, SubMenu *r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    FadeFlow f = fade_flow(r3, r4, r5, r6, r8, r9, r11, r12);
    FadeExit e;
    e.r0 = f.r0;
    e.r2 = f.r2;
    e.r4 = r4;   /* restored by the original's pop */
    e.r5 = (uintptr_t)r5;
    e.r6 = r6;
    e.flags = f.flags;
    return e;
}

/* link_runModeHandlerAndFadeStep_812DD2C(r3 r4 r5 r6 r8 r9 r11 r12) -> r0 r2 r4 r5 r6 nz c v */
Next link_runModeHandlerAndFadeStep_812DD2C(void) {
    FadeExit res = fade_dispatch(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = res.r0;
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsCompareOrExit_812DDE8 ── */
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

typedef struct { Rec_update_link_menu_sub_812DDE8_outgoing *r0; u32 r4; bool z, n, c, v; } call_camera_copyLinkStateToEnd_result_sub_812DDE8;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812DDE8 call_camera_copyLinkStateToEnd_sub_812DDE8(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812DDE8){ G(Rec_update_link_menu_sub_812DDE8_outgoing, R0), R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812DDE8;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812DDE8 call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812DDE8){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812DDE8(void) {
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

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812DDE8;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812DDE8 call_e_compareLinkStates_sub_812DDE8(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812DDE8){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result call_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result){ R2, R3, R4, G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812E910_result;
/* register form: generated wrapper: link_storeValuePairAndShowWindow_812E910 has no typed C interface yet */
static inline call_sub_812E910_result call_sub_812E910(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(link_storeValuePairAndShowWindow_812E910);
    return (call_sub_812E910_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812DDE8;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812DDE8 call_sub_812ED58_sub_812DDE8(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812DDE8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_812DDE8;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_812DDE8 call_IsButtonPressed(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_812DDE8){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_812DDE8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812DDE8 call_PlaySoundEffect_sub_812DDE8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812DDE8){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5; bool c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F000_result_sub_812DDE8;
/* register form: generated wrapper: chatbox_runScript41AndSetState30_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812DDE8 call_sub_812F000_sub_812DDE8(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript41AndSetState30_812F000);
    return (call_sub_812F000_result_sub_812DDE8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_RECORD_SIZE_sub_812DDE8 = 0x10,
    LINK_VALUE_LIMIT_sub_812DDE8 = 0x14C,
    LINK_CANCEL_VALUE = 0xFEDC
};

/* register form: Some exits return a local comparison and record fields,
 * while others inherit all four registers and flags from the last callee.
 * The generated wrappers provide no conditional output or flag restore. */
static void update_link_menu_sub_812DDE8(u32 dispatchArg, u32 context, SubMenu *menu,
                             u32 linkArg, u32 arg8, u32 arg9,
                             u32 arg11, u32 arg12) {
    ST8((u32)(uintptr_t)menu + 0x10, 0x13);
    u32 mode = call_link_dispatchModeHandler_803EAE4(
        dispatchArg, context, linkArg, arg8, arg9, arg11, arg12).r0;

    if (mode == 4) {
        call_sub_812ED58_sub_812DDE8(context, menu);
        return;
    }

    if (mode == 1) {
        SET_FLAGS_CMP(mode, 1);
        return;
    }

    /* Publish the local selection unless the link handler suppresses it. */
    if (!(mode & 0x10)) {
        Rec_update_link_menu_sub_812DDE8_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812DDE8().r0;
        ST16((u32)(uintptr_t)outgoing + 8, LD16((u32)(uintptr_t)menu + 0x26));
        ST16((u32)(uintptr_t)outgoing + 0xA, LD16((u32)(uintptr_t)menu + 0x2A) & 0x7FFF);
        R2 = 0x8000;
    }

    if ((mode & 8) && call_eStruct200BC30_getJumpOffset00().r0 == 0) {
        call_sub_812F000_sub_812DDE8(8, mode, menu);
        return;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8();
    u32 linkData = call_get_eLinkStateUnk38_sub_812DDE8();
    call_sub_81323B0_result lookup = call_sub_81323B0(linkData, (u32)(uintptr_t)menu);
    u32 records = lookup.r0;
    u32 expected = lookup.r2;
    u32 remaining = lookup.r3;

    SET_FLAGS_CMP(records, 0xFFFFFFFFu);
    if (records != 0xFFFFFFFFu) {
        u32 record = records;
        u32 lastRecord = records + LINK_RECORD_SIZE_sub_812DDE8;
        remaining = 8;

        /* Both players must match the current link session. */
        do {
            u32 session = LD32(record + 4);
            expected = LD32((u32)(uintptr_t)linkState + 0x1C);
            SET_FLAGS_CMP(session, expected);
            if (session != expected)
                break;

            remaining >>= 1;
            u32 identifier = LD16(record + 2);
            expected = LD16((u32)(uintptr_t)linkState + 0xA);
            SET_FLAGS_CMP(identifier, expected);
            if (identifier != expected)
                break;

            u32 selection = LD16(record + 8);
            if (selection == 2) {
                /* Wait without accepting cancellation this frame. */
                R0 = record;
                R1 = selection;
                R2 = expected;
                R3 = remaining;
                SET_FLAGS_CMP(selection, 2);
                return;
            }

            if (selection != 8) {
                SET_FLAGS_CMP(selection, 4);
                if (selection != 4)
                    break;

                u32 value = LD16(record + 0xA);
                expected = LINK_VALUE_LIMIT_sub_812DDE8;
                SET_FLAGS_CMP(value, expected);
                if (value > expected)
                    break;
            }

            remaining >>= 1;
            record += LINK_RECORD_SIZE_sub_812DDE8;
        } while ((s32)record <= (s32)lastRecord);

        if (remaining == 0) {
            call_e_compareLinkStates_result_sub_812DDE8 comparison =
                call_e_compareLinkStates_sub_812DDE8(records);
            u32 result = comparison.r0;
            remaining = comparison.r3;

            if ((s32)result <= 2) {
                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result chat =
                    call_chatbox_runScript_803FD9C_on_eTextScript201BA20(
                        0x40, records, (u32)(uintptr_t)menu);
                expected = chat.r2;
                remaining = chat.r3;
                menu = chat.r5;

                ST8((u32)(uintptr_t)menu + 2, 0x24);
                ST8((u32)(uintptr_t)menu + 0x16, 0);
                ST8((u32)(uintptr_t)menu + 0x10, 4);
                SET_FLAGS_CMP(result, 2);

                if (result != 2) {
                    u32 selection = LD16((u32)(uintptr_t)menu + 0x26);
                    SET_FLAGS_CMP(selection, 8);
                    ST8((u32)(uintptr_t)menu + 0x10, selection == 8 ? 4 : 3);
                    ST16((u32)(uintptr_t)menu + 0x26, 0x10);
                }
            } else {
                SET_FLAGS_CMP(result, 0xFF);
                if (result != 0xFF) {
                    call_sub_812E910(records, (u32)(uintptr_t)menu);
                    return;
                }
            }
        }
    }

    R2 = expected;
    R3 = remaining;
    if (call_IsButtonPressed(JOYPAD_B).z)
        return;

    /* Cancel the selection and send the cancellation marker to the peer. */
    call_PlaySoundEffect_sub_812DDE8(SOUND_EXIT_SUBMENU, expected);
    call_SetScreenFade(0xC, 0x10);
    ST8((u32)(uintptr_t)menu + 2, 0xC);
    ST8((u32)(uintptr_t)menu + 0x14, 0);
    ST16((u32)(uintptr_t)menu + 0x2A, LINK_CANCEL_VALUE);
    ST16((u32)(uintptr_t)menu + 0x26, 0);

    Rec_update_link_menu_sub_812DDE8_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812DDE8().r0;
    ST16((u32)(uintptr_t)outgoing + 8, LD16((u32)(uintptr_t)menu + 0x26));
    ST16((u32)(uintptr_t)menu + 0x2A, LINK_CANCEL_VALUE);
    ST16((u32)(uintptr_t)outgoing + 0xA, LINK_CANCEL_VALUE);
    R1 = LINK_CANCEL_VALUE;
}

Next link_checkRecordsCompareOrExit_812DDE8(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_menu_sub_812DDE8(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── link_checkTwoRecordsForState8_812DF00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812DF00;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812DF00 call_link_dispatchModeHandler_803EAE4_sub_812DF00(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812DF00){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812DF00(void) {
    return (u32)(uintptr_t)copy_link_state_to_end();
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_812DF00(void) {
    return read_jump_offset00().offset_byte;
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812DF00(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812DF00(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812DF00;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812DF00 call_sub_81323B0_sub_812DF00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812DF00){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812DF00;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812DF00 call_sub_812ED58_sub_812DF00(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812DF00){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F000_result_sub_812DF00;
/* register form: generated wrapper: chatbox_runScript41AndSetState30_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812DF00 call_sub_812F000_sub_812DF00(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript41AndSetState30_812F000);
    return (call_sub_812F000_result_sub_812DF00){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Values left in r0-r4 and the flags on return; callers branch on the flags.
 * flagLeft + flagRight is an addition that produces the wanted N, Z, C and V. */
typedef struct {
    u32 r0, r1, r2, r3, r4;
    u32 flagLeft, flagRight;
} LinkWaitResult_sub_812DF00;

static void set_result_flags(LinkWaitResult_sub_812DF00 *result, bool negative, bool zero,
                             bool carry, bool overflow) {
    u32 left;
    u32 right;

    if (overflow) {
        if (zero) {
            left = 0x80000000u;
            right = 0x80000000u;
        } else if (negative) {
            left = 0x7FFFFFFFu;
            right = 1;
        } else {
            left = 0x80000000u;
            right = 0x80000001u;
        }
    } else if (carry) {
        right = 0xFFFFFFFFu;
        if (negative)
            left = 0xFFFFFFFFu;
        else if (zero)
            left = 1;
        else
            left = 2;
    } else {
        right = 0;
        if (negative)
            left = 0x80000000u;
        else if (zero)
            left = 0;
        else
            left = 1;
    }
    result->flagLeft = left;
    result->flagRight = right;
}

/* Flags of "cmp a, b" */
static void set_compare_flags_sub_812DF00(LinkWaitResult_sub_812DF00 *result, u32 a, u32 b) {
    u32 difference = a - b;
    bool overflow = (((a ^ b) & (a ^ difference)) >> 31) != 0;
    set_result_flags(result, (difference >> 31) != 0, difference == 0, a >= b, overflow);
}

/* Compare the two 0x10-byte link entries against the local link state.
 * If both match, raise the object's state byte at +3 to 8. */
static void check_link_entries(SubMenu *state, Rec_check_link_entries_linkState *linkState, u32 entry, LinkWaitResult_sub_812DF00 *result) {
    u32 lastEntry = entry + 0x10;
    u32 remaining = 8;

    result->r0 = entry;
    do {
        result->r1 = LD32(result->r0 + 4);
        result->r2 = linkState->unk_1C;
        result->r3 = remaining;
        if (result->r1 != result->r2) {
            set_compare_flags_sub_812DF00(result, result->r1, result->r2);
            return;
        }
        remaining >>= 1;
        result->r3 = remaining;

        result->r1 = LD16(result->r0 + 2);
        result->r2 = linkState->unk_0A;
        if (result->r1 != result->r2) {
            set_compare_flags_sub_812DF00(result, result->r1, result->r2);
            return;
        }

        result->r1 = LD16(result->r0 + 0xA);
        result->r2 = 0x814C;
        if ((s32)result->r1 > (s32)result->r2) {
            set_compare_flags_sub_812DF00(result, result->r1, result->r2);
            return;
        }
        remaining >>= 1;
        result->r3 = remaining;
        result->r0 += 0x10;
    } while ((s32)result->r0 <= (s32)lastEntry);

    /* the flags of the loop's last pointer compare also fit the store path */
    set_compare_flags_sub_812DF00(result, result->r0, lastEntry);
    if (remaining == 0) {
        result->r0 = 8;
        state->JumpOffset03 = 8;
    }
}

/* Link battle wait step: run the link mode handler and react to its status bits. */
static LinkWaitResult_sub_812DF00 update_link_wait_sub_812DF00(SubMenu *state, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9,
                                       u32 r11, u32 r12) {
    LinkWaitResult_sub_812DF00 result;
    result.r4 = r4; /* returned unchanged on every path */

    state->TextParam = 0x13;
    call_link_dispatchModeHandler_803EAE4_result_sub_812DF00 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812DF00(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;

    if (status == 4) {
        call_sub_812ED58_result_sub_812DF00 next = call_sub_812ED58_sub_812DF00(r4, state);
        result.r0 = next.r0;
        result.r1 = next.r1;
        result.r2 = next.r2;
        result.r3 = next.r3;
        set_result_flags(&result, next.n, next.z, next.c, next.v);
        return result;
    }

    result.r0 = status;
    result.r1 = mode.r1;
    result.r2 = mode.r2;
    result.r3 = mode.r3;
    if (status == 1) {
        set_compare_flags_sub_812DF00(&result, status, 1);
        return result;
    }

    if (!(status & 0x10)) {
        /* copy the object's two halfwords to the end of the camera's link state */
        u32 camera = call_camera_copyLinkStateToEnd_sub_812DF00();
        ST16(camera + 8, state->CursorBPrev);
        ST16(camera + 0xA, state->ListRow & ~0x8000u);
    }

    if (status & 8) {
        u32 jump = call_eStruct200BC30_getJumpOffset00_sub_812DF00();
        if (jump == 0) {
            call_sub_812F000_result_sub_812DF00 abort = call_sub_812F000_sub_812DF00(8, status, state);
            result.r0 = abort.r0;
            result.r1 = abort.r1;
            result.r2 = abort.r2;
            result.r3 = abort.r3;
            set_result_flags(&result, abort.n, abort.z, abort.c, abort.v);
            return result;
        }
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812DF00();
    call_sub_81323B0_result_sub_812DF00 found = call_sub_81323B0_sub_812DF00(call_get_eLinkStateUnk38_sub_812DF00(), (u32)(uintptr_t)state);
    u32 entry = found.r0;

    if (entry == 0xFFFFFFFFu) {
        result.r0 = entry;
        result.r1 = 0xFFFFFFFFu;
        result.r2 = found.r2;
        result.r3 = found.r3;
        set_compare_flags_sub_812DF00(&result, entry, 0xFFFFFFFFu);
        return result;
    }

    check_link_entries(state, G(Rec_check_link_entries_linkState, linkState), entry, &result);
    return result;
}

Next link_checkTwoRecordsForState8_812DF00(void) {
    LinkWaitResult_sub_812DF00 result = update_link_wait_sub_812DF00(G(SubMenu, R5), R3, R4, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R4 = result.r4;
    SET_FLAGS_ADD(result.flagLeft, result.flagRight);
    RETURN_TO_CALLER();
}

/* ── link_updateCursorAndCheckRecords_812DFAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result call_menu_moveCursorUpDown_811FA22(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812DFAC;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812DFAC call_link_dispatchModeHandler_803EAE4_sub_812DFAC(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812DFAC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_link_submenu_sub_812DFAC_outgoing *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result call_camera_copyLinkStateToEnd_sub_812DFAC(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result){ G(Rec_update_link_submenu_sub_812DFAC_outgoing, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00_sub_812DFAC(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812DFAC(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812DFAC(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812DFAC;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812DFAC call_sub_81323B0_sub_812DFAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812DFAC){ R0, R2, R3, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812DFAC;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812DFAC call_e_compareLinkStates_sub_812DFAC(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812DFAC){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812DFAC;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812DFAC call_sub_803DD60_sub_812DFAC(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812DFAC){ R0, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_SetScreenFade_result_sub_812DFAC;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812DFAC call_SetScreenFade_sub_812DFAC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812DFAC){ R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_812EE78_result_sub_812DFAC;
/* register form: generated wrapper: bg_call3005EBAByIndex_812EE78 has no typed C interface yet */
static inline call_sub_812EE78_result_sub_812DFAC call_sub_812EE78_sub_812DFAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(bg_call3005EBAByIndex_812EE78);
    return (call_sub_812EE78_result_sub_812DFAC){ R1, R2, R3, R4, R5, R6, R7 };
}

void render_selected_window(u32 result_block);
/* generated wrapper: submenu_renderSelectedWindow calls its typed function render_selected_window directly (C values, no guest registers) */
static inline void call_submenu_renderSelectedWindow(u32 result_block) {
    render_selected_window(result_block);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

typedef struct { u32 r5; } call_submenu_initEntryTable_result;
/* register form: generated wrapper: submenu_initEntryTable has no typed C interface yet */
static inline call_submenu_initEntryTable_result call_submenu_initEntryTable(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(submenu_initEntryTable);
    return (call_submenu_initEntryTable_result){ R5 };
}

void spawn_submenu_estruct_records(void);
/* generated wrapper: submenu_spawnEStructRecordsFromTable calls its typed function spawn_submenu_estruct_records directly (C values, no guest registers) */
static inline void call_submenu_spawnEStructRecordsFromTable(void) {
    spawn_submenu_estruct_records();
}

void copy_background_tiles_from_buffer(void);
/* generated wrapper: CopyBackgroundTiles812EAAC calls its typed function copy_background_tiles_from_buffer directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles812EAAC(void) {
    copy_background_tiles_from_buffer();
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812DFAC;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812DFAC call_sub_812ED58_sub_812DFAC(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812DFAC){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F000_result_sub_812DFAC;
/* register form: generated wrapper: chatbox_runScript41AndSetState30_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812DFAC call_sub_812F000_sub_812DFAC(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript41AndSetState30_812F000);
    return (call_sub_812F000_result_sub_812DFAC){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The link handlers return different sets of live registers
 * and flags. Preserve their results on direct exits, including carry and
 * overflow when the final instruction only updates N and Z. */
static void update_link_submenu_sub_812DFAC(SubMenu *menu, u32 arg6, u32 arg7,
                                u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    const u32 record_size = 0x10;
    const u32 unset_id = 0xFEDC;

    /* Update the cursor before processing the current link mode. */
    ST8((u32)(uintptr_t)menu + 0x10, 0x13);
    Joypad *joypad = G(Joypad, LD32(A_eToolkit + oToolkit_JoypadPtr));
    u32 pressed = LD16((u32)(uintptr_t)joypad + oJoypad_Pressed);
    u32 selection = LD8((u32)(uintptr_t)menu + 0x14);
    call_menu_moveCursorUpDown_811FA22_result cursor =
        call_menu_moveCursorUpDown_811FA22(pressed, 7, 1, selection,
                                          selection, (u32)(uintptr_t)menu, arg6, arg7);
    if (cursor.r0 != selection)
        ST8((u32)(uintptr_t)menu + 0x14, cursor.r0);

    SET_FLAGS_CMP(selection, cursor.r0);
    call_link_dispatchModeHandler_803EAE4_result_sub_812DFAC dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812DFAC(cursor.r3, selection, arg6,
                                             arg8, arg9, arg11, arg12);
    u32 mode = dispatch.r0;

    if (mode == 4) {
        SET_FLAGS_CMP(mode, 4);
        call_sub_812ED58_sub_812DFAC(selection, menu);
        return;
    }
    if (mode == 1) {
        SET_FLAGS_CMP(mode, 1);
        return;
    }

    /* Publish the menu's two values in the outgoing link record. */
    if (!(mode & 0x10)) {
        Rec_update_link_submenu_sub_812DFAC_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812DFAC().r0;
        ST16((u32)(uintptr_t)outgoing + 8, LD16((u32)(uintptr_t)menu + 0x26));
        ST16((u32)(uintptr_t)outgoing + 0xA, LD16((u32)(uintptr_t)menu + 0x2A));
    }

    if ((mode & 8) && call_eStruct200BC30_getJumpOffset00_sub_812DFAC().r0 == 0) {
        SET_FLAGS_CMP(0, 0);
        call_sub_812F000_sub_812DFAC(0xC, mode, menu);
        return;
    }

    LinkState *link_state = call_link_getELinkStateAddress_803E8F8_sub_812DFAC();
    u32 link_value = call_get_eLinkStateUnk38_sub_812DFAC();
    u32 records = call_sub_81323B0_sub_812DFAC(link_value, (u32)(uintptr_t)menu).r0;
    if (records == 0xFFFFFFFFu) {
        R1 = 0xFFFFFFFFu;
        SET_FLAGS_CMP(records, 0xFFFFFFFFu);
        return;
    }

    /* Both players' records must agree with the current link state.
     * Each successful field comparison advances the check mask. */
    u32 last_record = records + record_size;
    u32 record = records;
    u32 check_mask = 8;
    do {
        u32 actual = LD32(record + 4);
        u32 expected = LD32((u32)(uintptr_t)link_state + 0x1C);
        if (actual != expected) {
            R0 = record;
            R1 = actual;
            R2 = expected;
            R3 = check_mask;
            SET_FLAGS_CMP(actual, expected);
            return;
        }
        check_mask >>= 1;

        actual = LD16(record + 2);
        expected = LD16((u32)(uintptr_t)link_state + 0xA);
        if (actual != expected) {
            R0 = record;
            R1 = actual;
            R2 = expected;
            R3 = check_mask;
            SET_FLAGS_CMP(actual, expected);
            return;
        }
        check_mask >>= 1;
        record += record_size;
    } while ((s32)record <= (s32)last_record);

    call_e_compareLinkStates_sub_812DFAC(records);

    /* Check the selected player's ID before starting the transition. */
    u32 player = call_sub_803DD60_sub_812DFAC().r0;
    u32 selected_record = player ? last_record : records;
    u32 id = LD16(selected_record + 0xA);
    R1 = id;
    R2 = unset_id;
    SET_FLAGS_CMP(id, unset_id);
    if (id != unset_id)
        return;

    if (call_IsScreenFadeActive().z)
        return;

    /* Rebuild the submenu and its sprites for the next state. */
    call_SetScreenFade_sub_812DFAC(8, 0x10);
    call_sub_812EE78_sub_812DFAC(0, (u32)(uintptr_t)menu);
    call_submenu_renderSelectedWindow((u32)(uintptr_t)menu);
    call_battle_resetEStructRecords_8046664();
    call_submenu_initEntryTable(selected_record, (u32)(uintptr_t)menu, (u32)(uintptr_t)link_state, last_record);
    call_submenu_spawnEStructRecordsFromTable();
    call_CopyBackgroundTiles812EAAC();

    ST8((u32)(uintptr_t)menu + 2, 4);
    R0 = 4;
    SET_FLAGS_NZ(4);
}

/* register form: The generated wrappers overwrite the callee-saved
 * registers used by this routine and its caller's return address. */
Next link_updateCursorAndCheckRecords_812DFAC(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7, saved_lr = LR;
    update_link_submenu_sub_812DFAC(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── link_state16TwoChoiceInput_812E08C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_812E08C;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_812E08C call_IsButtonPressed_sub_812E08C(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_812E08C){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_812E08C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812E08C call_PlaySoundEffect_sub_812E08C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812E08C){ R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result_sub_812E08C;
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C has no typed C interface yet */
static inline call_menu_moveCursorLeftRight_811FA0C_result_sub_812E08C call_menu_moveCursorLeftRight_811FA0C_sub_812E08C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorLeftRight_811FA0C);
    return (call_menu_moveCursorLeftRight_811FA0C_result_sub_812E08C){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E08C;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E08C call_link_dispatchModeHandler_803EAE4_sub_812E08C(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E08C){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E08C;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E08C call_camera_copyLinkStateToEnd_sub_812E08C(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E08C){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812E08C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812E08C call_eStruct200BC30_getJumpOffset00_sub_812E08C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812E08C){ R0, R1 };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812E08C(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E08C(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_slot_type_slot *r0; u32 r2, r3, r6; } call_sub_81323B0_result_sub_812E08C;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E08C call_sub_81323B0_sub_812E08C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812E08C){ G(Rec_slot_type_slot, R0), R2, R3, R6 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E08C;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E08C call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E08C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E08C){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F014_result;
/* register form: generated wrapper: commMenu_resetLinkOrStartWaitAndSetState1C_812F014 has no typed C interface yet */
static inline call_sub_812F014_result call_sub_812F014(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(commMenu_resetLinkOrStartWaitAndSetState1C_812F014);
    return (call_sub_812F014_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_sub_81324A8_result_sub_812E08C;
/* register form: generated wrapper: link_getEntryPairCode_81324A8 has no typed C interface yet */
static inline call_sub_81324A8_result_sub_812E08C call_sub_81324A8_sub_812E08C(u32 r0) {
    R0 = r0;
    GUEST_CALL(link_getEntryPairCode_81324A8);
    return (call_sub_81324A8_result_sub_812E08C){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r4, r5; } call_battleSetSelectedWindow_result;
/* register form: generated wrapper: battleSetSelectedWindow has no typed C interface yet */
static inline call_battleSetSelectedWindow_result call_battleSetSelectedWindow(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleSetSelectedWindow);
    return (call_battleSetSelectedWindow_result){ R0, R4, R5 };
}

typedef struct { u32 r0, r4, r5; } call_t3_renderTextByWindowId_result;
/* register form: generated wrapper: t3_renderTextByWindowId has no typed C interface yet */
static inline call_t3_renderTextByWindowId_result call_t3_renderTextByWindowId(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(t3_renderTextByWindowId);
    return (call_t3_renderTextByWindowId_result){ R0, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_812EE78_result;
/* register form: generated wrapper: bg_call3005EBAByIndex_812EE78 has no typed C interface yet */
static inline call_sub_812EE78_result call_sub_812EE78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(bg_call3005EBAByIndex_812EE78);
    return (call_sub_812EE78_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_battle_spawnSceneEStructRecords_812EDE4_result;
/* register form: generated wrapper: battle_spawnSceneEStructRecords_812EDE4 has no typed C interface yet */
static inline call_battle_spawnSceneEStructRecords_812EDE4_result call_battle_spawnSceneEStructRecords_812EDE4(void) {
    GUEST_CALL(battle_spawnSceneEStructRecords_812EDE4);
    return (call_battle_spawnSceneEStructRecords_812EDE4_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812E08C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812E08C call_SetScreenFade_sub_812E08C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812E08C){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sub_811A940_result_sub_812E08C;
/* register form: generated wrapper: sprite_startAnimationNoShadow_811A940 has no typed C interface yet */
static inline call_sub_811A940_result_sub_812E08C call_sub_811A940_sub_812E08C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_startAnimationNoShadow_811A940);
    return (call_sub_811A940_result_sub_812E08C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battle_applyObjOamAttrByIndex_result_sub_812E08C;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result_sub_812E08C call_battle_applyObjOamAttrByIndex_sub_812E08C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result_sub_812E08C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E08C;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E08C call_sub_812ED58_sub_812E08C(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E08C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F000_result_sub_812E08C;
/* register form: generated wrapper: chatbox_runScript41AndSetState30_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812E08C call_sub_812F000_sub_812E08C(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript41AndSetState30_812F000);
    return (call_sub_812F000_result_sub_812E08C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define UNSET_ID_FEDB 0xFEDBu
#define UNSET_ID_FEDC 0xFEDCu
#define LOOKUP_NOT_FOUND 0xFFFFFFFFu
#define LINK_WAIT_LIMIT 0xB4

/* Exit values of the menu step: r0-r3, the value that determines N/Z,
 * and an addition operand pair that reproduces carry and overflow. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagResult;
    u32 addA, addB;
} LinkMenuExit;

static LinkMenuExit menu_exit(u32 r0, u32 r1, u32 r2, u32 r3, u32 flagResult,
                              bool carry, bool overflow) {
    LinkMenuExit out;

    out.r0 = r0;
    out.r1 = r1;
    out.r2 = r2;
    out.r3 = r3;
    out.flagResult = flagResult;
    if (carry) {
        out.addA = overflow ? 0x80000000u : 0xFFFFFFFFu;
        out.addB = overflow ? 0x80000000u : 1u;
    } else {
        out.addA = overflow ? 0x40000000u : 0u;
        out.addB = out.addA;
    }
    return out;
}

/* Exit whose flags come from comparing a with b. */
static LinkMenuExit menu_exit_cmp(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    u32 diff = a - b;
    bool overflow = (((a ^ b) & (a ^ diff)) >> 31) != 0;

    return menu_exit(r0, r1, r2, r3, diff, a >= b, overflow);
}

/* A value whose N/Z match a callee's flags. */
static u32 flag_value_sub_812E08C(bool negative, bool zero) {
    if (negative)
        return 0x80000000u;
    return zero ? 0u : 1u;
}

/* One frame of the link menu: handle the player's input, run the link handler,
 * then compare both linked records and act on the agreed choice. */
static LinkMenuExit update_link_menu(u32 r2, u32 r3, u32 r4, SubMenu *state, u32 r6, u32 r7,
                                     u32 r8, u32 r9, u32 r11, u32 r12) {
    state->TextParam = 0x16;

    if (state->JumpOffset03 != 0) {
        /* waiting: B cancels */
        if (!call_IsButtonPressed_sub_812E08C(JOYPAD_B).z) {
            state->CursorBPrev = 0;
            call_PlaySoundEffect_sub_812E08C(SOUND_EXIT_SUBMENU, r2);
        }
    } else {
        /* choosing: move the two-entry cursor, or confirm/cancel */
        u32 pressed = eToolkit.JoypadPtr->Pressed;
        u32 cursor = state->ByteTimer;
        call_menu_moveCursorLeftRight_811FA0C_result_sub_812E08C moved =
            call_menu_moveCursorLeftRight_811FA0C_sub_812E08C(pressed, 2, 1, cursor, cursor, (uintptr_t)state, r6, r7);

        r2 = moved.r2;
        r3 = moved.r3;
        r4 = moved.r4;
        r6 = moved.r6;

        if (moved.r4 != moved.r0) {
            state->ByteTimer = moved.r0;
        } else {
            bool confirmed = false;

            if (!call_IsButtonPressed_sub_812E08C(JOYPAD_B).z) {
                state->ByteTimer = 1;
                call_PlaySoundEffect_sub_812E08C(SOUND_EXIT_SUBMENU, r2);
                confirmed = true;
            } else if (!call_IsButtonPressed_sub_812E08C(JOYPAD_A).z) {
                confirmed = true;
            }

            if (confirmed) {
                u32 choice = state->ByteTimer != 0 ? 8 : 4;

                state->CursorBPrev = choice;
                call_PlaySoundEffect_sub_812E08C(choice == 4 ? SOUND_MENU_SELECT : SOUND_EXIT_SUBMENU, r2);
            }
        }
    }

    call_link_dispatchModeHandler_803EAE4_result_sub_812E08C link =
        call_link_dispatchModeHandler_803EAE4_sub_812E08C(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = link.r0;

    if (mode == 4) {
        call_sub_812ED58_result_sub_812E08C end = call_sub_812ED58_sub_812E08C(link.r4, state);

        return menu_exit(end.r0, end.r1, end.r2, end.r3, flag_value_sub_812E08C(end.n, end.z),
                         end.c, end.v);
    }
    if (mode == 1)
        return menu_exit_cmp(link.r0, link.r1, link.r2, link.r3, mode, 1);

    if (!(mode & 0x10)) {
        /* publish our choice to the other side */
        u32 record = call_camera_copyLinkStateToEnd_sub_812E08C().r0;

        ST16(record + 8, state->CursorBPrev);
        ST16(record + 0xA, UNSET_ID_FEDB);
    }

    if (mode & 8) {
        call_eStruct200BC30_getJumpOffset00_result_sub_812E08C jump = call_eStruct200BC30_getJumpOffset00_sub_812E08C();

        if (jump.r0 != 0)
            return menu_exit_cmp(jump.r0, jump.r1, link.r2, link.r3, jump.r0, 0);

        call_sub_812F000_result_sub_812E08C end = call_sub_812F000_sub_812E08C(0x10, mode, state);

        return menu_exit(end.r0, end.r1, end.r2, end.r3, flag_value_sub_812E08C(end.n, end.z),
                         end.c, end.v);
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812E08C();
    call_sub_81323B0_result_sub_812E08C found = call_sub_81323B0_sub_812E08C(call_get_eLinkStateUnk38_sub_812E08C(), (uintptr_t)state);
    u32 records = (uintptr_t)found.r0;

    if (records == LOOKUP_NOT_FOUND)
        return menu_exit_cmp(records, LOOKUP_NOT_FOUND, found.r2, found.r3,
                             records, LOOKUP_NOT_FOUND);

    /* both players' records must match this frame and carry the 0xFEDB marker */
    for (u32 i = 0; i < 2; i++) {
        u32 record = records + i * 0x10;
        u32 remaining = 8u >> (2 * i);
        u32 theirs = LD32(record + 4);
        u32 ours = linkState->Unk_1c;

        if (theirs != ours)
            return menu_exit_cmp(record, theirs, ours, remaining, theirs, ours);

        remaining >>= 1;
        theirs = LD16(record + 2);
        ours = linkState->LinkModeId;
        if (theirs != ours)
            return menu_exit_cmp(record, theirs, ours, remaining, theirs, ours);

        u32 marker = LD16(record + 0xA);
        if (marker != UNSET_ID_FEDB) {
            /* other side not ready: give up after too many frames */
            u32 frames = (u32)state->PieceXOrCount + 1;

            state->PieceXOrCount = frames;
            if (frames < LINK_WAIT_LIMIT)
                return menu_exit_cmp(frames, marker, UNSET_ID_FEDB, remaining,
                                     frames, LINK_WAIT_LIMIT);

            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E08C chat =
                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E08C(0x40, records, (uintptr_t)state);
            /* r7 still holds the address of the second record */
            call_sub_812F014_result end = call_sub_812F014(chat.r5, records + 0x10);

            return menu_exit(end.r0, end.r1, end.r2, end.r3, flag_value_sub_812E08C(end.n, end.z),
                             end.c, end.v);
        }
    }

    call_sub_81324A8_result_sub_812E08C verdict = call_sub_81324A8_sub_812E08C(records);
    u32 kind = verdict.r0;

    if (kind == 8 || kind == 2) {
        /* fade out and leave the menu */
        call_SetScreenFade_result_sub_812E08C fade = call_SetScreenFade_sub_812E08C(0xC, 0x10);

        state->JumpOffset02 = 0x14;
        state->JumpOffset03 = 0;
        state->PetSlot = 0;

        call_camera_copyLinkStateToEnd_result_sub_812E08C cam = call_camera_copyLinkStateToEnd_sub_812E08C();

        state->CursorBPrev = 0;
        ST16(cam.r0 + 8, 0);
        state->ListRow = UNSET_ID_FEDC;
        ST16(cam.r0 + 0xA, UNSET_ID_FEDC);
        return menu_exit(cam.r0, UNSET_ID_FEDC, fade.r2, fade.r3, 0, cam.c, cam.v);
    }

    if ((s32)kind < 2) {
        /* open the follow-up window */
        state->JumpOffset02 = 8;
        state->JumpOffset03 = 0xC;

        u32 record = call_camera_copyLinkStateToEnd_sub_812E08C().r0;

        ST16(record + 8, 4);
        state->CursorBPrev = 4;
        ST16(record + 0xA, state->ListRow);

        call_battleSetSelectedWindow_result window = call_battleSetSelectedWindow(0x90, 1, 4);
        call_t3_renderTextByWindowId_result text = call_t3_renderTextByWindowId(window.r0, 1);

        state->PageScroll = text.r0;

        call_sub_812EE78_result setup = call_sub_812EE78(1, (uintptr_t)state);
        call_battle_spawnSceneEStructRecords_812EDE4_result scene =
            call_battle_spawnSceneEStructRecords_812EDE4();

        return menu_exit(scene.r0, scene.r1, scene.r2, setup.r3, flag_value_sub_812E08C(scene.n, scene.z),
                         scene.c, scene.v);
    }

    if (kind == 0xFF) {
        if (state->JumpOffset03 == 4) {
            state->JumpOffset03 = 0;
            call_sub_811A940_result_sub_812E08C anim = call_sub_811A940_sub_812E08C(0, 6);

            return menu_exit(anim.r0, anim.r1, anim.r2, anim.r3, flag_value_sub_812E08C(anim.n, anim.z),
                             anim.c, anim.v);
        }

        call_battle_applyObjOamAttrByIndex_result_sub_812E08C oam =
            call_battle_applyObjOamAttrByIndex_sub_812E08C(state->ByteTimer, 6);

        return menu_exit(oam.r0, oam.r1, oam.r2, oam.r3, flag_value_sub_812E08C(oam.n, oam.z),
                         oam.c, oam.v);
    }

    if (kind == 3) {
        call_sub_811A940_result_sub_812E08C anim = call_sub_811A940_sub_812E08C(1, 6);

        state->JumpOffset03 = 4;
        return menu_exit(4, anim.r1, anim.r2, anim.r3, 4, anim.c, anim.v);
    }

    if (kind == 4) {
        call_sub_811A940_result_sub_812E08C anim = call_sub_811A940_sub_812E08C(1, 6);

        state->JumpOffset02 = 0x18;
        state->PetSlot = 0;
        state->PieceXOrCount = 0x78;
        return menu_exit(0x78, anim.r1, anim.r2, anim.r3, 0x78, anim.c, anim.v);
    }

    /* r2 still holds the marker from the record check */
    return menu_exit_cmp(kind, verdict.r1, UNSET_ID_FEDB, verdict.r3, kind, 4);
}

/* link_state16TwoChoiceInput_812E08C(r5 = menu state) */
Next link_state16TwoChoiceInput_812E08C(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkMenuExit out = update_link_menu(R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_ADD(out.addA, out.addB);
    SET_FLAGS_NZ(out.flagResult);
    RETURN_TO_CALLER();
}

/* ── link_dispatchByByte3_812E264 ── */
/* Calls the table handler selected by the byte at record+3. The byte is used as a
 * raw byte offset into the table, not as an entry index, so entries sit at offsets 0 and 4. */

/* register form: calls a guest code address (mov lr, pc; bx rN) with R0 = entry and R1 = index,
 * matching the original's register state at the bx. */
static void call_code_address(u32 entry, u32 index) {
    GUEST_CALL_ADDR(entry);
}

static void call_selected_handler(SubMenu *record) {
    u32 index = LD8((u32)(uintptr_t)record + 3);
    u32 entry = LD32(A_off_812E278 + index);
    call_code_address(entry, index);
}

/* link_dispatchByByte3_812E264(r5 = record) -> handler's registers, flags and lr as the handler leaves them */
Next link_dispatchByByte3_812E264(void) {
    call_selected_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_linkCheckFedbFedcRecords_812E280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E280;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E280 call_link_dispatchModeHandler_803EAE4_sub_812E280(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E280){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812E280;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812E280 call_camera_copyLinkStateToEnd_sub_812E280(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812E280){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812E280(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E280(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E280;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E280 call_sub_81323B0_sub_812E280(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812E280){ R0, R2, R3, R6 };
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812E280(void) {
    return check_mode_or_link_state().is_set;
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool n; bool c; bool v; } call_IsScreenFadeActive_result_sub_812E280;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812E280 call_IsScreenFadeActive_sub_812E280(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812E280){ result, 1, 0, (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_sub_812E280;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812E280 call_SetScreenFade_sub_812E280(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812E280){ G(SubMenu, R5) };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_812EE78_result_sub_812E280;
/* register form: generated wrapper: bg_call3005EBAByIndex_812EE78 has no typed C interface yet */
static inline call_sub_812EE78_result_sub_812E280 call_sub_812EE78_sub_812E280(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(bg_call3005EBAByIndex_812EE78);
    return (call_sub_812EE78_result_sub_812E280){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_sub_812E280;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_sub_812E280 call_battle_resetEStructRecords_8046664_sub_812E280(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_sub_812E280){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_submenu_initEntryTable_result_sub_812E280;
/* register form: generated wrapper: submenu_initEntryTable has no typed C interface yet */
static inline call_submenu_initEntryTable_result_sub_812E280 call_submenu_initEntryTable_sub_812E280(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(submenu_initEntryTable);
    return (call_submenu_initEntryTable_result_sub_812E280){ R5 };
}

typedef struct { u32 r5; } call_submenu_spawnEStructRecordsFromTable_result_sub_812E280;
/* register form: generated wrapper: submenu_spawnEStructRecordsFromTable has no typed C interface yet */
static inline call_submenu_spawnEStructRecordsFromTable_result_sub_812E280 call_submenu_spawnEStructRecordsFromTable_sub_812E280(void) {
    GUEST_CALL(submenu_spawnEStructRecordsFromTable);
    return (call_submenu_spawnEStructRecordsFromTable_result_sub_812E280){ R5 };
}

void render_selected_window(u32 result_block);
/* generated wrapper: submenu_renderSelectedWindow calls its typed function render_selected_window directly (C values, no guest registers) */
static inline void call_submenu_renderSelectedWindow_sub_812E280(u32 result_block) {
    render_selected_window(result_block);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles812EAAC_result_sub_812E280;
/* register form: generated wrapper: CopyBackgroundTiles812EAAC has no typed C interface yet */
static inline call_CopyBackgroundTiles812EAAC_result_sub_812E280 call_CopyBackgroundTiles812EAAC_sub_812E280(void) {
    GUEST_CALL(CopyBackgroundTiles812EAAC);
    return (call_CopyBackgroundTiles812EAAC_result_sub_812E280){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; Rec_e_compareLinkStates_result_sub_812CA84_r5 *r5; } call_e_compareLinkStates_result_sub_812E280;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812E280 call_e_compareLinkStates_sub_812E280(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812E280){ R0, R1, R3, G(Rec_e_compareLinkStates_result_sub_812CA84_r5, R5) };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E280;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E280 call_sub_812ED58_sub_812E280(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E280){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define LINK_RECORD_SIZE      0x10
#define LINK_RECORD_EMPTY     0xFEDB
#define LINK_RECORD_EXPECTED  0xFEDC

/* r0-r3 and the condition flags as this routine leaves them.
 * flagValue has the wanted N/Z; cvA + cvB is an addition with the wanted C/V. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagValue;
    u32 cvA, cvB;
} LinkWaitResult_sub_812E280;

static LinkWaitResult_sub_812E280 link_wait_result_sub_812E280(u32 r0, u32 r1, u32 r2, u32 r3,
                                       bool negative, bool zero,
                                       bool carry, bool overflow) {
    LinkWaitResult_sub_812E280 result;

    result.r0 = r0;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;
    result.flagValue = zero ? 0 : (negative ? 0x80000000u : 1);
    if (carry && overflow) {
        result.cvA = 0x80000000u;
        result.cvB = 0x80000000u;
    } else if (carry) {
        result.cvA = 0xFFFFFFFFu;
        result.cvB = 1;
    } else if (overflow) {
        result.cvA = 0x7FFFFFFFu;
        result.cvB = 1;
    } else {
        result.cvA = 0;
        result.cvB = 0;
    }
    return result;
}

/* Result for a path whose last flag-setting instruction is "cmp a, b". */
static LinkWaitResult_sub_812E280 link_wait_compared_sub_812E280(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    u32 diff = a - b;

    return link_wait_result_sub_812E280(r0, r1, r2, r3,
                            (diff >> 31) != 0, diff == 0, a >= b,
                            (((a ^ b) & (a ^ diff)) >> 31) != 0);
}

/* Submenu step that waits on the link: runs the link mode handler, checks that both
 * link records agree with our link state, then either starts the next screen
 * or arms the closing timer. */
static LinkWaitResult_sub_812E280 submenu_wait_for_link_records(SubMenu *menu, u32 r3, u32 r4, u32 r6,
                                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    menu->TextParam = 0x13;

    call_link_dispatchModeHandler_803EAE4_result_sub_812E280 link =
        call_link_dispatchModeHandler_803EAE4_sub_812E280(r3, r4, r6, r8, r9, r11, r12);
    u32 status = link.r0;
    menu = link.r5;

    if (status == 4) {
        call_sub_812ED58_result_sub_812E280 next = call_sub_812ED58_sub_812E280(link.r4, menu);
        return link_wait_result_sub_812E280(next.r0, next.r1, next.r2, next.r3,
                                next.n, next.z, next.c, next.v);
    }
    if (status == 1)
        return link_wait_compared_sub_812E280(status, link.r1, link.r2, link.r3, status, 1);

    u32 handlerValue = status;
    /* carry and overflow of the "status == 1" test, unless the camera copy runs */
    bool carry = status >= 1;
    bool overflow = status == 0x80000000u;
    if ((status & 0x10) == 0) {
        /* save the menu's position into the camera's copy of the link state */
        call_camera_copyLinkStateToEnd_result_sub_812E280 camera = call_camera_copyLinkStateToEnd_sub_812E280();
        ST16(camera.result + 8, menu->CursorBPrev);
        ST16(camera.result + 0xA, menu->ListRow);
        handlerValue = camera.result;
        carry = camera.c;
        overflow = camera.v;
    }
    if (status & 8)
        return link_wait_result_sub_812E280(handlerValue, 8, link.r2, link.r3,
                                false, false, carry, overflow);

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812E280();
    call_sub_81323B0_result_sub_812E280 found = call_sub_81323B0_sub_812E280(call_get_eLinkStateUnk38_sub_812E280(), (uintptr_t)menu);
    u32 records = found.r0;
    if (records == 0xFFFFFFFFu)
        return link_wait_compared_sub_812E280(records, 0xFFFFFFFFu, found.r2, found.r3,
                                  records, 0xFFFFFFFFu);

    /* both records must match the link state */
    u32 secondRecord = records + LINK_RECORD_SIZE;
    u32 record = records;
    u32 pending = 8;            /* halved by every passed check; 0 after all four */
    for (int i = 0; i < 2; i++) {
        u32 recordWord = LD32(record + 4);
        u32 stateWord = linkState->Unk_1c;
        if (recordWord != stateWord)
            return link_wait_compared_sub_812E280(record, recordWord, stateWord, pending,
                                      recordWord, stateWord);
        pending >>= 1;

        u32 recordHalf = LD16(record + 2);
        u32 stateHalf = linkState->LinkModeId;
        if (recordHalf != stateHalf)
            return link_wait_compared_sub_812E280(record, recordHalf, stateHalf, pending,
                                      recordHalf, stateHalf);
        pending >>= 1;
        record += LINK_RECORD_SIZE;
    }

    if (LD16(records + 0xA) == LINK_RECORD_EMPTY
            && LD16(secondRecord + 0xA) == LINK_RECORD_EMPTY) {
        call_e_compareLinkStates_result_sub_812E280 compare = call_e_compareLinkStates_sub_812E280(records);
        if (compare.r0 != 4)
            return link_wait_compared_sub_812E280(compare.r0, compare.r1, LINK_RECORD_EMPTY, compare.r3,
                                      compare.r0, 4);
        compare.r5->unk_02 = 0x18;
        compare.r5->unk_14 = 0;
        compare.r5->unk_28 = 0x78;
        /* flags: N/Z from loading 0x78, C/V from the equal compare */
        return link_wait_result_sub_812E280(0x78, compare.r1, LINK_RECORD_EMPTY, compare.r3,
                                false, false, true, false);
    }

    u32 side = call_sub_803DD60_sub_812E280();
    u32 ownRecord = records;
    if (side != 0)
        ownRecord = secondRecord;

    u32 key = LD16(ownRecord + 0xA);
    if (key != LINK_RECORD_EXPECTED)
        return link_wait_compared_sub_812E280(side, key, LINK_RECORD_EXPECTED, pending,
                                  key, LINK_RECORD_EXPECTED);

    call_IsScreenFadeActive_result_sub_812E280 fade = call_IsScreenFadeActive_sub_812E280();
    if (fade.z)
        return link_wait_result_sub_812E280(fade.result, fade.value, LINK_RECORD_EXPECTED, fade.value2,
                                fade.n, fade.z, fade.c, fade.v);

    /* fade out and build the next screen */
    call_SetScreenFade_result_sub_812E280 screenFade = call_SetScreenFade_sub_812E280(8, 0x10);
    screenFade.r5->JumpOffset03 = 4;
    call_sub_812EE78_result_sub_812E280 firstSetup = call_sub_812EE78_sub_812E280(0, (uintptr_t)screenFade.r5);
    call_sub_812EE78_sub_812E280(1, firstSetup.r5);
    call_battle_resetEStructRecords_8046664_result_sub_812E280 reset =
        call_battle_resetEStructRecords_8046664_sub_812E280();
    call_submenu_initEntryTable_sub_812E280(reset.r4, reset.r5, reset.r6, reset.r7);
    call_submenu_spawnEStructRecordsFromTable_result_sub_812E280 spawned =
        call_submenu_spawnEStructRecordsFromTable_sub_812E280();
    call_submenu_renderSelectedWindow_sub_812E280(spawned.r5);
    call_CopyBackgroundTiles812EAAC_result_sub_812E280 tiles = call_CopyBackgroundTiles812EAAC_sub_812E280();
    return link_wait_result_sub_812E280(tiles.r0, tiles.r1, tiles.r2, tiles.r3,
                            tiles.n, tiles.z, tiles.c, tiles.v);
}

/* submenu_linkCheckFedbFedcRecords_812E280(r5 = submenu state; r3 r4 r6 r8 r9 r11 r12 go to the link handler)
 * r4-r7 are saved and restored around the call. */
Next submenu_linkCheckFedbFedcRecords_812E280(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    LinkWaitResult_sub_812E280 result = submenu_wait_for_link_records(G(SubMenu, R5), R3, R4, R6, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_ADD(result.cvA, result.cvB);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_checkTwoRecordsAndSetState_812E370 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E370;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E370 call_link_dispatchModeHandler_803EAE4_sub_812E370(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E370){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812E370;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812E370 call_camera_copyLinkStateToEnd_sub_812E370(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812E370){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812E370(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E370(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E370;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E370 call_sub_81323B0_sub_812E370(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812E370){ R0, R2, R3, R6 };
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812E370(void) {
    return check_mode_or_link_state().is_set;
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool n; bool c; bool v; } call_IsScreenFadeActive_result_sub_812E370;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812E370 call_IsScreenFadeActive_sub_812E370(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812E370){ result, 1, 0, (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

typedef struct { u32 r0, r1, r3, r5; } call_e_compareLinkStates_result;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result call_e_compareLinkStates(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E370;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E370 call_sub_812ED58_sub_812E370(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E370){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* dispatchModeHandler results (bit values besides the two special codes) */
enum {
    MODE_WAIT       = 1,     /* nothing to do this frame */
    MODE_HAND_OFF   = 4,     /* handled entirely by submenu_setState1cAndRunScript_812ED58 */
    MODE_ABORT_BIT  = 8,     /* skip the link-state check */
    MODE_KEEP_CAMERA_BIT = 0x10  /* do not copy the positions to the camera link state */
};

#define RECORD_SIZE        0x10
#define RECORD_TAG_A       0xFEDB
#define RECORD_TAG_B       0xFEDC
#define NO_LINK_RECORDS    0xFFFFFFFF

/* r0-r3 and the flags left behind: C/V come from CMP cmpA, cmpB; N/Z from flagValue. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpA, cmpB;
    u32 flagValue;
} LinkWaitExit;

/* Flags of a CMP a, b. */
static void exit_compare(LinkWaitExit *e, u32 a, u32 b) {
    e->cmpA = a;
    e->cmpB = b;
    e->flagValue = a - b;
}

/* Pick CMP operands that produce the given carry and overflow. */
static void exit_carry_overflow(LinkWaitExit *e, bool carry, bool overflow) {
    if (carry) {
        e->cmpA = overflow ? 0x80000000 : 0;
        e->cmpB = overflow ? 1 : 0;
    } else {
        e->cmpA = overflow ? 0x7FFFFFFF : 0;
        e->cmpB = overflow ? 0xFFFFFFFF : 1;
    }
}

/* A value with the zero/sign properties reported by a callee. */
static u32 zero_sign_value(bool zero, bool negative) {
    if (zero)
        return 0;
    return negative ? 0x80000000 : 1;
}

static LinkWaitExit exit_regs(u32 r0, u32 r1, u32 r2, u32 r3) {
    LinkWaitExit e;
    e.r0 = r0;
    e.r1 = r1;
    e.r2 = r2;
    e.r3 = r3;
    e.cmpA = 0;
    e.cmpB = 0;
    e.flagValue = 0;
    return e;
}

/* Link-battle wait state: run the link mode handler, then check that both players'
 * link records match this console's state and advance the object's state accordingly. */
static LinkWaitExit update_link_wait_state(u32 r3, u32 r4, SubMenu *obj, u32 r6, u32 r8, u32 r9,
                                           u32 r11, u32 r12) {
    LinkWaitExit e;

    obj->TextParam = 0x13;
    call_link_dispatchModeHandler_803EAE4_result_sub_812E370 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812E370(r3, r4, r6, r8, r9, r11, r12);
    obj = mode.r5;

    if (mode.r0 == MODE_HAND_OFF) {
        call_sub_812ED58_result_sub_812E370 handled = call_sub_812ED58_sub_812E370(mode.r4, obj);
        e = exit_regs(handled.r0, handled.r1, handled.r2, handled.r3);
        exit_carry_overflow(&e, handled.c, handled.v);
        e.flagValue = zero_sign_value(handled.z, handled.n);
        return e;
    }
    if (mode.r0 == MODE_WAIT) {
        e = exit_regs(mode.r0, mode.r1, mode.r2, mode.r3);
        exit_compare(&e, mode.r0, MODE_WAIT);
        return e;
    }

    u32 modeBits = mode.r0;
    u32 lastR0 = mode.r0;
    bool carry = false;
    bool overflow = false;
    if (!(modeBits & MODE_KEEP_CAMERA_BIT)) {
        call_camera_copyLinkStateToEnd_result_sub_812E370 camera = call_camera_copyLinkStateToEnd_sub_812E370();
        ST16(camera.result + 8, obj->CursorBPrev);
        ST16(camera.result + 0xA, obj->ListRow);
        lastR0 = camera.result;
        carry = camera.c;
        overflow = camera.v;
    }
    if (modeBits & MODE_ABORT_BIT) {
        e = exit_regs(lastR0, MODE_ABORT_BIT, mode.r2, mode.r3);
        exit_carry_overflow(&e, carry, overflow);
        e.flagValue = modeBits & MODE_ABORT_BIT;
        return e;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812E370();
    call_sub_81323B0_result_sub_812E370 found = call_sub_81323B0_sub_812E370(call_get_eLinkStateUnk38_sub_812E370(), (uintptr_t)obj);
    u32 records = found.r0;
    if (records == NO_LINK_RECORDS) {
        e = exit_regs(records, NO_LINK_RECORDS, found.r2, found.r3);
        exit_compare(&e, records, NO_LINK_RECORDS);
        return e;
    }

    /* both players' records must agree with our link state */
    u32 record = records;
    u32 lastRecord = records + RECORD_SIZE;
    u32 unmatched = 8;
    do {
        u32 theirs = LD32(record + 4);
        u32 ours = linkState->Unk_1c;
        if (theirs != ours) {
            e = exit_regs(record, theirs, ours, unmatched);
            exit_compare(&e, theirs, ours);
            return e;
        }
        unmatched >>= 1;

        theirs = LD16(record + 2);
        ours = linkState->LinkModeId;
        if (theirs != ours) {
            e = exit_regs(record, theirs, ours, unmatched);
            exit_compare(&e, theirs, ours);
            return e;
        }
        unmatched >>= 1;
        record += RECORD_SIZE;
    } while ((s32)record <= (s32)lastRecord);

    if (unmatched != 0) {
        e = exit_regs(record, linkState->LinkModeId, linkState->LinkModeId, unmatched);
        exit_compare(&e, record, lastRecord);
        e.flagValue = unmatched;
        return e;
    }

    /* both records tagged A: compare the two link states */
    if (LD16(records + 0xA) == RECORD_TAG_A &&
        LD16(records + RECORD_SIZE + 0xA) == RECORD_TAG_A) {
        call_e_compareLinkStates_result compared = call_e_compareLinkStates(records);
        e = exit_regs(compared.r0, compared.r1, RECORD_TAG_A, compared.r3);
        exit_compare(&e, compared.r0, 4);
        if (compared.r0 == 4) {
            obj->JumpOffset02 = 0x18;
            obj->PetSlot = 0;
            obj->PieceXOrCount = 0x3C;
            e.r0 = 0x3C;
            e.flagValue = 0x3C;
        }
        return e;
    }

    /* otherwise the selected record must be tagged B, followed by a screen fade check */
    u32 side = call_sub_803DD60_sub_812E370();
    u32 selected = records;
    if (side != 0)
        selected += RECORD_SIZE;

    u32 tag = LD16(selected + 0xA);
    if (tag != RECORD_TAG_B) {
        e = exit_regs(side, tag, RECORD_TAG_B, unmatched);
        exit_compare(&e, tag, RECORD_TAG_B);
        return e;
    }

    call_IsScreenFadeActive_result_sub_812E370 fade = call_IsScreenFadeActive_sub_812E370();
    if (fade.z) {
        e = exit_regs(fade.result, fade.value, RECORD_TAG_B, fade.value2);
        exit_carry_overflow(&e, fade.c, fade.v);
        e.flagValue = zero_sign_value(fade.z, fade.n);
        return e;
    }

    obj->JumpOffset02 = 4;
    obj->PetSlot = 0;
    call_camera_copyLinkStateToEnd_result_sub_812E370 camera = call_camera_copyLinkStateToEnd_sub_812E370();
    obj->CursorBPrev = 0;
    ST16(camera.result + 8, 0);
    obj->ListRow = RECORD_TAG_B;
    ST16(camera.result + 0xA, RECORD_TAG_B);
    e = exit_regs(camera.result, RECORD_TAG_B, RECORD_TAG_B, fade.value2);
    exit_carry_overflow(&e, camera.c, camera.v);
    e.flagValue = 0;
    return e;
}

Next link_checkTwoRecordsAndSetState_812E370(void) {
    LinkWaitExit result = update_link_wait_state(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_countdownAndCrossSlideSprites_812E440 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E440;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E440 call_link_dispatchModeHandler_803EAE4_sub_812E440(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E440){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_animate_link_intro_link *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E440;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E440 call_camera_copyLinkStateToEnd_sub_812E440(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E440){ G(Rec_animate_link_intro_link, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812E440;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812E440 call_eStruct200BC30_getJumpOffset00_sub_812E440(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812E440){ R0, R1 };
}

typedef struct { u32 r3, r4, r5; } call_sprite_makeUnscalableByIndex_result_sub_812E440;
/* register form: generated wrapper: sprite_makeUnscalableByIndex has no typed C interface yet */
static inline call_sprite_makeUnscalableByIndex_result_sub_812E440 call_sprite_makeUnscalableByIndex_sub_812E440(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_makeUnscalableByIndex);
    return (call_sprite_makeUnscalableByIndex_result_sub_812E440){ R3, R4, R5 };
}

typedef struct { u32 r0, r4, r5; } call_t3_renderTextByWindowId_result_sub_812E440;
/* register form: generated wrapper: t3_renderTextByWindowId has no typed C interface yet */
static inline call_t3_renderTextByWindowId_result_sub_812E440 call_t3_renderTextByWindowId_sub_812E440(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(t3_renderTextByWindowId);
    return (call_t3_renderTextByWindowId_result_sub_812E440){ R0, R4, R5 };
}

typedef struct { u32 r3, r4, r5; } call_sprite_setCoordinatesIfEntityExists_result;
/* register form: generated wrapper: sprite_setCoordinatesIfEntityExists has no typed C interface yet */
static inline call_sprite_setCoordinatesIfEntityExists_result call_sprite_setCoordinatesIfEntityExists(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setCoordinatesIfEntityExists);
    return (call_sprite_setCoordinatesIfEntityExists_result){ R3, R4, R5 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812E440(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812E440(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { Rec_link_players_ready_records *r0; u32 r2, r3, r6; } call_sub_81323B0_result_sub_812E440;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E440 call_sub_81323B0_sub_812E440(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812E440){ G(Rec_link_players_ready_records, R0), R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2; } call_camera_readLinkConnectionType_result_sub_812E440;
/* register form: generated wrapper: camera_readLinkConnectionType has no typed C interface yet */
static inline call_camera_readLinkConnectionType_result_sub_812E440 call_camera_readLinkConnectionType_sub_812E440(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_readLinkConnectionType);
    return (call_camera_readLinkConnectionType_result_sub_812E440){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E440;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E440 call_sub_812ED58_sub_812E440(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E440){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the handler: final r0-r3, plus the data for the flags.
 * C and V are those of CMP flagA, flagB; N and Z are those of the value signZero. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 signZero;
    u32 flagA, flagB;
} LinkWaitResult_sub_812E440;

#define UNSET_ID 0xFEDC

/* register form: loc_812EE38 has no generated wrapper (r5 still holds the menu object) */
static void call_link_drawNameSprite(u32 side) {
    R0 = side;
    GUEST_CALL(loc_812EE38);
}

/* Flags as left by CMP a, b. */
static LinkWaitResult_sub_812E440 result_of_cmp(u32 r0, u32 r1, u32 r2, u32 r3, u32 a, u32 b) {
    LinkWaitResult_sub_812E440 res = { r0, r1, r2, r3, a - b, a, b };
    return res;
}

/* Count down the intro timer and slide the two name sprites towards each other.
 * `link` is the copy of the link state whose ready/id fields are updated. */
static void animate_link_intro(SubMenu *obj, Rec_animate_link_intro_link *link) {
    s32 timer = obj->PieceXOrCount - 1;

    if (timer == 0) {
        /* intro finished: announce ready with no id chosen */
        obj->CursorBPrev = 0x20;
        link->unk_08 = 0x20;
        link->unk_0A = UNSET_ID;
        return;
    }
    obj->PieceXOrCount = timer;

    if (timer == 0x32) {
        call_sprite_makeUnscalableByIndex_sub_812E440(6);
        obj->ListTop = 0;
    } else if (timer < 0x32) {
        u32 slide = obj->ListTop + 8;
        s32 x;

        obj->ListTop = slide;

        /* sprite coming from the left stops at 0xB4 and gets its text */
        x = 0x3C + slide;
        if (x >= 0xB4) {
            u32 textId = obj->PieceY & 0x7FFF;
            obj->PageScroll = call_t3_renderTextByWindowId_sub_812E440(textId, 0).r0;
            call_link_drawNameSprite(0);
            x = 0xB4;
        }
        call_sprite_setCoordinatesIfEntityExists(x, 0x44, 0);

        /* sprite coming from the right stops at 0x3C and gets its text */
        x = 0xB4 - obj->ListTop;
        if (x <= 0x3C) {
            u32 textId = obj->ListRow & 0x7FFF;
            obj->PageScroll = call_t3_renderTextByWindowId_sub_812E440(textId, 1).r0;
            call_link_drawNameSprite(1);
            x = 0x3C;
        }
        call_sprite_setCoordinatesIfEntityExists(x, 0x44, 1);
    }

    obj->CursorBPrev = 0;
    link->unk_08 = 0;
    link->unk_0A = 0;
}

/* Once both received link packets agree with our state, advance the menu. */
static LinkWaitResult_sub_812E440 check_partner_ready(SubMenu *obj) {
    LinkState *state = call_link_getELinkStateAddress_803E8F8_sub_812E440();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812E440();
    call_sub_81323B0_result_sub_812E440 found = call_sub_81323B0_sub_812E440(unk38, (uintptr_t)obj);
    Rec_link_players_ready_records *first = found.r0;
    u32 entry = (uintptr_t)first;
    u32 end;
    u32 remaining = 8;

    if (first == 0xFFFFFFFF)    /* no packets found */
        return result_of_cmp((uintptr_t)first, 0xFFFFFFFF, found.r2, found.r3, (uintptr_t)first, 0xFFFFFFFF);

    /* two 0x10-byte packets must both match */
    end = (uintptr_t)first + 0x10;
    do {
        u32 ours, theirs;

        theirs = LD32(entry + 4);
        ours = state->Unk_1c;
        if (theirs != ours)
            return result_of_cmp((uintptr_t)first, theirs, ours, remaining, theirs, ours);
        remaining >>= 1;

        theirs = LD16(entry + 2);
        ours = state->LinkModeId;
        if (theirs != ours)
            return result_of_cmp((uintptr_t)first, theirs, ours, remaining, theirs, ours);

        theirs = LD16(entry + 0xA);
        if (theirs != UNSET_ID)
            return result_of_cmp((uintptr_t)first, theirs, UNSET_ID, remaining, theirs, UNSET_ID);
        remaining >>= 1;
        entry += 0x10;
    } while ((s32)entry <= (s32)end);

    if (remaining != 0) {
        LinkWaitResult_sub_812E440 res = { (uintptr_t)first, LD16(entry - 0x10 + 0xA), UNSET_ID, remaining,
                               remaining, entry, end };
        return res;
    }

    call_camera_readLinkConnectionType_result_sub_812E440 conn = call_camera_readLinkConnectionType_sub_812E440(entry);
    if (conn.r0 != 0x20)
        return result_of_cmp(conn.r0, conn.r1, conn.r2, remaining, conn.r0, 0x20);
    if (conn.r1 != 0x20)
        return result_of_cmp(conn.r0, conn.r1, conn.r2, remaining, conn.r1, 0x20);

    obj->JumpOffset02 = 0x2C;
    obj->SubStateOffset = 0;
    obj->JumpOffset03 = 0;

    u32 idA = obj->ListRow;
    u32 idB = obj->PieceY;
    u32 message = 0x1E;
    if (idA != idB)
        message = 0x1C;
    obj->TextParam = message;

    LinkWaitResult_sub_812E440 res = result_of_cmp(idA, idB, message, remaining, idA, idB);
    if (idA != idB)
        res.signZero = message;
    return res;
}

/* Link menu step: run the link mode handler, then animate the intro and wait for the partner. */
static LinkWaitResult_sub_812E440 update_link_wait_sub_812E440(u32 r3, u32 r4, SubMenu *obj, u32 r6,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    obj->TextParam = 0x19;
    call_link_dispatchModeHandler_803EAE4_result_sub_812E440 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812E440(r3, r4, r6, r8, r9, r11, r12);

    if (mode.r0 == 4) {
        call_sub_812ED58_result_sub_812E440 sub = call_sub_812ED58_sub_812E440(mode.r4, obj);
        /* re-encode the callee's C and V as a comparison that produces them */
        u32 a = sub.v ? (sub.c ? 0x80000000 : 0x7FFFFFFF) : 0;
        u32 b = sub.v ? (sub.c ? 1 : 0xFFFFFFFF) : (sub.c ? 0 : 1);
        LinkWaitResult_sub_812E440 res = { sub.r0, sub.r1, sub.r2, sub.r3,
                               sub.z ? 0 : (sub.n ? 0x80000000 : 1), a, b };
        return res;
    }
    if (mode.r0 == 1)
        return result_of_cmp(mode.r0, mode.r1, mode.r2, mode.r3, mode.r0, 1);

    if (!(mode.r0 & 0x10)) {
        Rec_animate_link_intro_link *link = call_camera_copyLinkStateToEnd_sub_812E440().r0;

        if (mode.r0 & 8) {
            call_eStruct200BC30_getJumpOffset00_result_sub_812E440 jump = call_eStruct200BC30_getJumpOffset00_sub_812E440();
            if (jump.r0 == 0)
                return result_of_cmp((uintptr_t)link, jump.r1, mode.r2, mode.r3, jump.r0, 0);
        }
        animate_link_intro(obj, link);
    }
    return check_partner_ready(obj);
}

Next link_countdownAndCrossSlideSprites_812E440(void) {
    LinkWaitResult_sub_812E440 res = update_link_wait_sub_812E440(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.flagA, res.flagB);
    SET_FLAGS_NZ(res.signZero);
    RETURN_TO_CALLER();
}

/* ── dispatchStateByte0C_812E584 ── */
/* Object state byte at +0xC selects one of four handlers. The table is indexed
 * by the raw byte value, so each entry is read at offset `state`, not `state * 4`. */
#define OBJECT_STATE_OFFSET 0xC

/* Calls the handler with r0 = handler address and r1 = state index.
 * Returns r0 as the handler left it. */
static u32 call_state_handler(u32 handler, u32 state_index) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state_index;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Runs the state handler for the object at `object`. Returns r0 as the handler left it. */
static u32 dispatch_object_state(Rec_dispatch_object_state_object_6 *object) {
    u32 state_index = object->unk_0C;
    u32 handler = off_812E598[state_index / sizeof(*off_812E598)];
    return call_state_handler(handler, state_index);
}

/* dispatchStateByte0C_812E584(r5 = object) -> r0..r12, lr as the handler left them */
Next dispatchStateByte0C_812E584(void) {
    R0 = dispatch_object_state(G(Rec_dispatch_object_state_object_6, R5));
    RETURN_TO_CALLER();
}

/* ── naviCustTrade_exchangePrograms_812E5A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_NaviCustTarget_object *r0; } call_battleObject_getByIndex_813B780_result;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result call_battleObject_getByIndex_813B780(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result){ G(Rec_NaviCustTarget_object, R0) };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_TakeNaviCustPrograms_result;
/* register form: generated wrapper: TakeNaviCustPrograms has no typed C interface yet */
static inline call_TakeNaviCustPrograms_result call_TakeNaviCustPrograms(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeNaviCustPrograms);
    return (call_TakeNaviCustPrograms_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GiveNaviCustPrograms_result;
/* register form: generated wrapper: GiveNaviCustPrograms has no typed C interface yet */
static inline call_GiveNaviCustPrograms_result call_GiveNaviCustPrograms(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveNaviCustPrograms);
    return (call_GiveNaviCustPrograms_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_803F798_result_sub_812E5A8;
/* register form: generated wrapper: enterLoc803F7A2WithR4Zero_803F798 has no typed C interface yet */
static inline call_sub_803F798_result_sub_812E5A8 call_sub_803F798_sub_812E5A8(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_sub_803F798_result_sub_812E5A8){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E5A8;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E5A8 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E5A8(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E5A8){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; Rec_PlaySoundEffect_result_sub_812E5A8_r5 *r5; u32 r6, r10; bool c, v; } call_PlaySoundEffect_result_sub_812E5A8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812E5A8 call_PlaySoundEffect_sub_812E5A8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812E5A8){ R1, R2, R3, R4, G(Rec_PlaySoundEffect_result_sub_812E5A8_r5, R5), R6, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Register values the original carries from one call to the next. */
typedef struct {
    u32 r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r11, r12;
} NaviRegs;

/* Object ids are offset by 0x90; an id field equal to this means "no entry". */
#define ID_BASE 0x90

/* A record's id field (15 significant bits) names a battle object entry.
 * slot:   id rounded down to a multiple of 4 (argument to Take/Give)
 * object: battle object that holds the entry
 * amount: byte at object + 0x10 * (id % 4) + 3 */
typedef struct {
    u32 slot;
    Rec_NaviCustTarget_object *object;
    u32 amount;
} NaviCustTarget;

static NaviCustTarget resolve_navi_cust_target(u32 id_field) {
    NaviCustTarget target;
    u32 id = id_field & 0x7FFF;

    target.slot = (id / 4) * 4;
    target.object = call_battleObject_getByIndex_813B780(target.slot - ID_BASE).r0;
    target.amount = target.object[(id % 4)].unk_03;
    return target;
}

static u32 transfer_navi_cust_programs(NaviRegs regs) {
    /* Record id at +0x2A: take programs from its entry, if the id is set. */
    u32 take_id = regs.r5->ListRow;
    if ((take_id & 0x7FFF) != ID_BASE) {
        NaviCustTarget target = resolve_navi_cust_target(take_id);
        call_TakeNaviCustPrograms_result taken =
            call_TakeNaviCustPrograms(target.slot, target.amount, 1);
        regs.r2 = taken.r2;
        regs.r3 = taken.r3;
        regs.r4 = taken.r4;
        regs.r5 = G(SubMenu, taken.r5);
        regs.r6 = taken.r6;
        regs.r7 = taken.r7;
    }

    /* Record id at +0x2C: give programs to its entry, if the id is set.
     * The original always leaves the raw id in r1. */
    u32 give_id = regs.r5->PieceY;
    regs.r1 = give_id;
    if ((give_id & 0x7FFF) != ID_BASE) {
        NaviCustTarget target = resolve_navi_cust_target(give_id);
        call_GiveNaviCustPrograms_result given =
            call_GiveNaviCustPrograms(target.slot, target.amount, 1,
                                      (uintptr_t)regs.r5, (uintptr_t)target.object,
                                      regs.r9, regs.r11, regs.r12);
        regs.r1 = given.r1;
        regs.r2 = given.r2;
        regs.r3 = given.r3;
        regs.r4 = given.r4;
        regs.r5 = G(SubMenu, given.r5);
        regs.r6 = given.r6;
        regs.r7 = given.r7;
        regs.r8 = given.r8;
        regs.r9 = given.r9;
        regs.r11 = given.r11;
        regs.r12 = given.r12;
    }

    /* Hook call takes the full register set; then show text script 0x3D and play the sound. */
    call_sub_803F798_result_sub_812E5A8 hook = call_sub_803F798_sub_812E5A8(regs.r1, regs.r2, regs.r3, regs.r4,
                                                    (uintptr_t)regs.r5, regs.r6, regs.r7, regs.r8,
                                                    regs.r9, regs.r11, regs.r12);
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E5A8 text =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E5A8(0x3D, hook.r4, hook.r5);
    call_PlaySoundEffect_result_sub_812E5A8 sound = call_PlaySoundEffect_sub_812E5A8(SOUND_UNK_73, text.r2);

    /* Mark the record as done (state 8), using the record pointer left by the last call. */
    sound.r5->unk_0C = 8;
    return 8;
}

Next naviCustTrade_exchangePrograms_812E5A8(void) {
    u32 saved_r7 = R7;
    NaviRegs regs = { .r2 = R2, .r3 = R3, .r4 = R4, .r5 = G(SubMenu, R5), .r6 = R6,
                      .r7 = R7, .r8 = R8, .r9 = R9, .r11 = R11, .r12 = R12 };
    u32 result = transfer_navi_cust_programs(regs);
    R7 = saved_r7;
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── clearStruct200BC30AndFadeOnFlag8_812E61C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_812E61C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812E61C call_chatbox_mask_eFlags2009F38_sub_812E61C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812E61C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812E61C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812E61C call_eStruct200BC30_getJumpOffset00_sub_812E61C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812E61C){ R0 };
}

/* register form: generated wrapper: rfu_shouldRestartWirelessLink has no typed C interface yet */
static inline u32 call_rfu_shouldRestartWirelessLink_sub_812E61C(void) {
    GUEST_CALL(rfu_shouldRestartWirelessLink);
    return R0;
}

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC_sub_812E61C(void) {
    clear_eStruct200BC30();
}

/* register form: generated wrapper: eStruct200BC30_setJumpOffset00 has no typed C interface yet */
static inline void call_eStruct200BC30_setJumpOffset00_sub_812E61C(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setJumpOffset00);
}

/* register form: generated wrapper: eStruct200BC30_setByte01 has no typed C interface yet */
static inline void call_eStruct200BC30_setByte01_sub_812E61C(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setByte01);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812E61C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812E61C call_SetScreenFade_sub_812E61C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812E61C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the wireless link state and start a screen fade, unless flag 8 is set.
 * ctx is the caller's struct pointer (r5); its byte at +0xC is set to 0xC. */
static void reset_link_and_fade(Rec_reset_link_and_fade_ctx *ctx) {
    if (call_chatbox_mask_eFlags2009F38_sub_812E61C(8).z)
        return;

    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_812E61C().r0;
    u32 shouldRestart = call_rfu_shouldRestartWirelessLink_sub_812E61C();
    call_clearStruct200BC30_803EBAC_sub_812E61C();
    call_eStruct200BC30_setJumpOffset00_sub_812E61C(jumpOffset);
    call_eStruct200BC30_setByte01_sub_812E61C(shouldRestart);

    ctx->unk_0C = 0xC;
    call_SetScreenFade_sub_812E61C(0xC, 0x10);
}

/* Thin adapter. Flags and r0..r3 are left by the last wrapper call that ran
 * (chatbox_mask on the early exit, SetScreenFade otherwise). */
Next clearStruct200BC30AndFadeOnFlag8_812E61C(void) {
    reset_link_and_fade(G(Rec_reset_link_and_fade_ctx, R5));
    RETURN_TO_CALLER();
}

/* ── dispatchByte0CThenCall812EFE4_812E650 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_sub_812EFE4_result;
/* register form: generated wrapper: sub_812EFE4_callUnlessEntry6Byte1Is1E_812EFE4 has no typed C interface yet */
static inline call_sub_812EFE4_result call_sub_812EFE4(void) {
    GUEST_CALL(sub_812EFE4_callUnlessEntry6Byte1Is1E_812EFE4);
    return (call_sub_812EFE4_result){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void call_alt_state_handler(u32 handler, u32 stateOffset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = stateOffset;
    GUEST_CALL_ADDR(handler);
}

static void update_alt_state(Rec_update_alt_state_state *state) {
    /* The state byte is already a byte offset into the handler table. */
    u8 stateOffset = state->unk_0C;
    u32 handler = off_812E668[stateOffset / sizeof(*off_812E668)];

    call_alt_state_handler(handler, stateOffset);
    call_sub_812EFE4();
}

Next dispatchByte0CThenCall812EFE4_812E650(void) {
    update_alt_state(G(Rec_update_alt_state_state, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_stopAdapterOrResetAndFadeState_812E678 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_812E678;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812E678 call_chatbox_mask_eFlags2009F38_sub_812E678(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812E678){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline u32 call_eStruct200BC30_getRef_sub_812E678(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return R0;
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

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result call_rfu_waitREQComplete(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812E678;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812E678 call_eStruct200BC30_getJumpOffset00_sub_812E678(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812E678){ R0 };
}

/* register form: generated wrapper: rfu_shouldRestartWirelessLink has no typed C interface yet */
static inline u32 call_rfu_shouldRestartWirelessLink(void) {
    GUEST_CALL(rfu_shouldRestartWirelessLink);
    return R0;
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

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812E678;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812E678 call_SetScreenFade_sub_812E678(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812E678){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the link state and fade out. The original reads the jump offset, checks
 * whether the link should restart, clears the link state, stores the offset and
 * restart flag, then fades. */
static void reset_link_and_fade_sub_812E678(Rec_reset_link_and_fade_sub_812E678_state *state) {
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_812E678().r0;
    u32 restartLink = call_rfu_shouldRestartWirelessLink();
    call_clearStruct200BC30_803EBAC();
    call_eStruct200BC30_setJumpOffset00(jumpOffset);
    call_eStruct200BC30_setByte01(restartLink);
    state->unk_0C = 8;
    call_SetScreenFade_sub_812E678(0xC, 0x10);
}

/* Per-frame chatbox check for the wireless link. Flags are left by the last
 * callee, as in the original's final flag-setting call. */
static void wireless_chatbox_update(Rec_reset_link_and_fade_sub_812E678_state *state, u32 reqArg6, u32 reqArg7,
                                    u32 reqArg8, u32 reqArg9,
                                    u32 reqArg11, u32 reqArg12) {
    /* Flag 0x80 clear: reset the link and fade. */
    if (call_chatbox_mask_eFlags2009F38_sub_812E678(0x80).z) {
        reset_link_and_fade_sub_812E678(state);
        return;
    }
    /* Flag 0x08 clear: nothing to do. */
    if (call_chatbox_mask_eFlags2009F38_sub_812E678(8).z)
        return;
    /* Link mode must be 2 to stop it cleanly; otherwise reset and fade. */
    if (LD8(call_eStruct200BC30_getRef_sub_812E678() + 0xE) != 2) {
        reset_link_and_fade_sub_812E678(state);
        return;
    }
    state->unk_0C = 0xC;
    call_rfu_REQ_stopMode(reqArg6, reqArg7, reqArg8, reqArg9, reqArg11, reqArg12);
    call_rfu_waitREQComplete();
}

/* Thin adapter: r5 = state block, r6-r9/r11/r12 = request arguments (r10 is the toolkit).
 * The stop-mode wrapper reports r4-r7 as outputs, but the original pops them back to
 * their entry values, so the adapter saves them on entry and restores them on return. */
Next rfu_stopAdapterOrResetAndFadeState_812E678(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    wireless_chatbox_update(G(Rec_reset_link_and_fade_sub_812E678_state, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved[0]; R5 = saved[1]; R6 = saved[2]; R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── battle_stateInitSceneAfterFade_812E6CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812E6CC;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812E6CC call_IsScreenFadeActive_sub_812E6CC(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812E6CC){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812E6CC;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812E6CC call_eStruct200BC30_getJumpOffset00_sub_812E6CC(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812E6CC){ R0 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812E6CC;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812E6CC call_rfu_REQ_stopMode_sub_812E6CC(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812E6CC){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_rfu_waitREQComplete_result_sub_812E6CC;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_812E6CC call_rfu_waitREQComplete_sub_812E6CC(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_812E6CC){ R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result_sub_812E6CC;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result_sub_812E6CC call_battle_initScene_8129248_sub_812E6CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result_sub_812E6CC){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_sub_812E6CC;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_sub_812E6CC call_loadEntityJumpOffset00Gfx_812B530_sub_812E6CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_sub_812E6CC){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8132614_result_sub_812E6CC;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_sub_812E6CC call_sub_8132614_sub_812E6CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_sub_812E6CC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_sub_812E6CC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_screens3_loadBackgroundTiles_result_sub_812E6CC;
/* register form: generated wrapper: screens3_loadBackgroundTiles has no typed C interface yet */
static inline call_screens3_loadBackgroundTiles_result_sub_812E6CC call_screens3_loadBackgroundTiles_sub_812E6CC(void) {
    GUEST_CALL(screens3_loadBackgroundTiles);
    return (call_screens3_loadBackgroundTiles_result_sub_812E6CC){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812E6CC;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812E6CC call_battle_spawnEStructRecordsFromTable_80465A0_sub_812E6CC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812E6CC){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_stateInitSceneAfterFade_812E6CC: once the screen fade has finished, set up the battle scene.
 * If the link-play jump offset is nonzero, first stop RFU request mode.
 * Then init the scene, load entity graphics, and clear the 16-byte work buffer.
 * Finally, spawn the enemy records from the battle table.
 * Flags and result registers are left as the last callee set them, as in the original. */
static void battle_initSceneAfterFade(SubMenu *scene, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Z set means the fade check failed, so leave the scene alone */
    if (call_IsScreenFadeActive_sub_812E6CC().z)
        return;

    if (call_eStruct200BC30_getJumpOffset00_sub_812E6CC().r0 != 0) {
        /* Link play active: stop RFU request mode and wait for it to finish */
        scene = G(SubMenu, call_rfu_REQ_stopMode_sub_812E6CC(r6, r7, r8, r9, r11, r12).r5);
        call_rfu_waitREQComplete_sub_812E6CC();
    }

    scene = G(SubMenu, call_battle_initScene_8129248_sub_812E6CC((uintptr_t)scene).r5);
    scene = G(SubMenu, call_loadEntityJumpOffset00Gfx_812B530_sub_812E6CC((uintptr_t)scene).r5);
    scene = G(SubMenu, call_sub_8132614_sub_812E6CC((uintptr_t)scene).r5);

    /* Reset the scene state bytes at +3 and +0x1E of the scene object */
    scene->JumpOffset03 = 0x10;
    scene->NextIndex = 0;

    /* Clear the 16-byte battle work buffer (pointer is a fixed ROM literal) */
    call_ZeroFillByWord_sub_812E6CC(A_unk_20251A0, 0x10);
    call_screens3_loadBackgroundTiles_sub_812E6CC();

    /* Spawn the enemy records from the battle spawn table (fixed ROM literal) */
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_812E6CC(A_byte_8129150);
}

/* battle_stateInitSceneAfterFade_812E6CC: thin adapter. Flags come from the last wrapper call, as in the original. */
Next battle_stateInitSceneAfterFade_812E6CC(void) {
    battle_initSceneAfterFade(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── noop_812E714 ── */
/* This stub returns without doing anything. */
static void sub_812E714_impl(void) {
}

Next noop_812E714(void) {
    sub_812E714_impl();
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsThenSetState1C_812E718 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E718;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E718 call_link_dispatchModeHandler_803EAE4_sub_812E718(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E718){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_link_connection_outgoing *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E718;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E718 call_camera_copyLinkStateToEnd_sub_812E718(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E718){ G(Rec_update_link_connection_outgoing, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812E718(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812E718(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { Rec_link_players_ready_records *r0; u32 r2, r3, r6, r7; } call_sub_81323B0_result_sub_812E718;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E718 call_sub_81323B0_sub_812E718(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812E718){ G(Rec_link_players_ready_records, R0), R2, R3, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812E718;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812E718 call_sub_803DD60_sub_812E718(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812E718){ R0, R7 };
}

typedef struct { u32 r0, r1, r2; } call_camera_readLinkConnectionType_result_sub_812E718;
/* register form: generated wrapper: camera_readLinkConnectionType has no typed C interface yet */
static inline call_camera_readLinkConnectionType_result_sub_812E718 call_camera_readLinkConnectionType_sub_812E718(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_readLinkConnectionType);
    return (call_camera_readLinkConnectionType_result_sub_812E718){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_812ED58_result_sub_812E718;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E718 call_sub_812ED58_sub_812E718(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E718){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The link handlers return different sets of live registers
 * and flags. Several exits preserve carry and overflow from an earlier call
 * or comparison while replacing only N/Z. */
static void update_link_connection(u32 dispatchArg, u32 mode, u32 state,
                                   u32 link, u32 arg8, u32 arg9,
                                   u32 arg11, u32 arg12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_812E718 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812E718(dispatchArg, mode, link,
                                              arg8, arg9, arg11, arg12);
    u32 status = dispatch.r0;

    if (status == 4) {
        call_sub_812ED58_sub_812E718(mode, G(SubMenu, state));
        return;
    }

    SET_FLAGS_CMP(status, 1);
    if (status == 1)
        return;

    R4 = status;
    SET_FLAGS_ADD(status, 0);

    /* Publish the local connection settings when the link is ready. */
    if (!(status & 0x10)) {
        Rec_update_link_connection_outgoing *outgoing = call_camera_copyLinkStateToEnd_sub_812E718().r0;
        ST16(state + 0x0A, LD16(state + 0x2A));
        ST16((u32)(uintptr_t)outgoing + 8, LD16(state + 0x26));
    }

    R1 = 8;
    SET_FLAGS_NZ(status & 8);
    if (status & 8)
        return;

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812E718();
    R6 = (u32)(uintptr_t)linkState;

    u32 linkData = call_get_eLinkStateUnk38_sub_812E718();
    Rec_link_players_ready_records *records = call_sub_81323B0_sub_812E718(linkData, state).r0;
    R4 = (u32)(uintptr_t)records;
    R1 = 0xFFFFFFFFu;
    SET_FLAGS_CMP((u32)(uintptr_t)records, 0xFFFFFFFFu);
    if ((u32)(uintptr_t)records == 0xFFFFFFFFu)
        return;

    /* Both records must match the link ID, and at least one must
     * also match the halfword at linkState + 0x0A. */
    u32 lastRecord = (u32)(uintptr_t)records + 0x10;
    u32 record = (u32)(uintptr_t)records;
    u32 remaining = 8;
    R7 = lastRecord;

    do {
        u32 recordId = LD32(record + 4);
        u32 linkId = LD32((u32)(uintptr_t)linkState + 0x1C);
        if (recordId != linkId) {
            R0 = record;
            R1 = recordId;
            R2 = linkId;
            R3 = remaining;
            SET_FLAGS_CMP(recordId, linkId);
            return;
        }

        remaining >>= 1;
        u32 recordValue = LD16(record + 2);
        u32 linkValue = LD16((u32)(uintptr_t)linkState + 0x0A);
        if (recordValue == linkValue)
            remaining >>= 1;

        R1 = recordValue;
        R2 = linkValue;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    R0 = record;
    R3 = remaining;
    SET_FLAGS_CMP(record, lastRecord);
    SET_FLAGS_NZ(remaining);
    if (remaining)
        return;

    u32 localType = LD16(state + 0x26);
    R1 = localType;
    if (localType != 0x10 && localType != 8) {
        SET_FLAGS_CMP(localType, 8);
        return;
    }

    /* The local player's position determines which connection type
     * belongs to each side. At least one side must use type 0x10. */
    bool secondPlayer = call_sub_803DD60_sub_812E718().r0 != 0;
    call_camera_readLinkConnectionType_result_sub_812E718 types =
        call_camera_readLinkConnectionType_sub_812E718((u32)(uintptr_t)records);
    u32 ownType = secondPlayer ? types.r1 : types.r0;
    u32 peerType = secondPlayer ? types.r0 : types.r1;

    if (localType == 0x10) {
        SET_FLAGS_CMP(ownType, 0x10);
        if (ownType != 0x10)
            return;

        SET_FLAGS_CMP(peerType, 0x10);
        if (peerType != 0x10) {
            SET_FLAGS_CMP(peerType, 8);
            if (peerType != 8)
                return;
        }
    } else {
        SET_FLAGS_CMP(peerType, 0x10);
        if (peerType != 0x10)
            return;

        SET_FLAGS_CMP(ownType, 8);
        if (ownType != 8)
            return;
    }

    /* Advance to the next link state and reset its counters. */
    ST8(state + 2, 0x1C);
    ST8(state + 0x0C, 0);
    ST8(state + 3, 0);
    R0 = 0;
    SET_FLAGS_NZ(0);
}

Next link_checkRecordsThenSetState1C_812E718(void) {
    update_link_connection(R3, R4, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsThenStartFade_812E7F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E7F4;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E7F4 call_link_dispatchModeHandler_803EAE4_sub_812E7F4(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E7F4){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812E7F4;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812E7F4 call_camera_copyLinkStateToEnd_sub_812E7F4(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812E7F4){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812E7F4(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E7F4(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E7F4;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E7F4 call_sub_81323B0_sub_812E7F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812E7F4){ R0, R2, R3, R6 };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; } call_chatbox_mask_eFlags2009F38_result_sub_812E7F4;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812E7F4 call_chatbox_mask_eFlags2009F38_sub_812E7F4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812E7F4){ result, result == 0 };
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812E7F4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812E7F4 call_SetScreenFade_sub_812E7F4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812E7F4){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E7F4;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E7F4 call_sub_812ED58_sub_812E7F4(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E7F4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the screen/menu state block passed in r5 */
enum {
    MENU_STATE = 0x02,
    MENU_SUBSTATE = 0x03,
    MENU_LINK_MODE = 0x10,
    MENU_FLAG_14 = 0x14,
    MENU_CAMERA_X = 0x26,
    MENU_CAMERA_Y = 0x2A
};

/* Final r0-r3 and flags. The flags are described as an ADDS pair (C and V)
 * followed by a value that gives N and Z. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cv_lhs, cv_rhs;
    u32 nz_value;
} LinkWaitResult_sub_812E7F4;

static void set_carry_overflow(LinkWaitResult_sub_812E7F4 *out, bool c, bool v) {
    out->cv_lhs = v ? (c ? 0x80000000u : 0x7FFFFFFFu) : (c ? 0xFFFFFFFFu : 0);
    out->cv_rhs = v ? (c ? 0x80000000u : 1) : (c ? 1 : 0);
}

/* Flags as left by CMP a, b */
static void set_compare_flags(LinkWaitResult_sub_812E7F4 *out, u32 a, u32 b) {
    u32 difference = a - b;
    set_carry_overflow(out, a >= b, (((a ^ b) & (a ^ difference)) >> 31) != 0);
    out->nz_value = difference;
}

/* Run the link mode handler, then react to its status. Once both players'
 * link records match the local link state, start a screen fade, move to menu
 * state 0x14 and reset the camera target. */
static LinkWaitResult_sub_812E7F4 update_link_wait_sub_812E7F4(u32 r3, u32 r4, SubMenu *menu, u32 r6,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkWaitResult_sub_812E7F4 out;

    menu->TextParam = 0x13;
    call_link_dispatchModeHandler_803EAE4_result_sub_812E7F4 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812E7F4(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;

    out.r0 = status;
    out.r1 = mode.r1;
    out.r2 = mode.r2;
    out.r3 = mode.r3;

    if (status == 4) {
        call_sub_812ED58_result_sub_812E7F4 next = call_sub_812ED58_sub_812E7F4(r4, menu);
        out.r0 = next.r0;
        out.r1 = next.r1;
        out.r2 = next.r2;
        out.r3 = next.r3;
        set_carry_overflow(&out, next.c, next.v);
        out.nz_value = next.z ? 0 : (next.n ? 0x80000000u : 1);
        return out;
    }

    set_compare_flags(&out, status, 1);
    if (status == 1)
        return out;

    if (!(status & 0x10)) {
        /* send the camera to the saved X position */
        call_camera_copyLinkStateToEnd_result_sub_812E7F4 camera = call_camera_copyLinkStateToEnd_sub_812E7F4();
        ST16(camera.result + 8, menu->CursorBPrev);
        ST16(camera.result + 0xA, 0x800);
        out.r0 = camera.result;
        set_carry_overflow(&out, false, camera.v);
    }

    out.r1 = 8;
    if (status & 8) {
        out.nz_value = status & 8;
        return out;
    }

    LinkState *link_state = call_link_getELinkStateAddress_803E8F8_sub_812E7F4();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812E7F4();
    call_sub_81323B0_result_sub_812E7F4 found = call_sub_81323B0_sub_812E7F4(unk38, (uintptr_t)menu);
    u32 records = found.r0;

    out.r0 = records;
    out.r1 = 0xFFFFFFFF;
    out.r2 = found.r2;
    out.r3 = found.r3;
    if (records == 0xFFFFFFFF) {
        set_compare_flags(&out, records, 0xFFFFFFFF);
        return out;
    }

    /* check the two 0x10-byte records; each passed test halves the counter */
    u32 record = records;
    u32 last_record = records + 0x10;
    u32 checks_left = 8;
    do {
        out.r0 = record;
        out.r1 = LD32(record + 4);
        out.r2 = link_state->Unk_1c;
        out.r3 = checks_left;
        if (out.r1 != out.r2) {
            set_compare_flags(&out, out.r1, out.r2);
            return out;
        }
        checks_left >>= 1;

        out.r1 = LD16(record + 2);
        out.r2 = link_state->LinkModeId;
        out.r3 = checks_left;
        if (out.r1 != out.r2) {
            set_compare_flags(&out, out.r1, out.r2);
            return out;
        }
        checks_left >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)last_record);

    out.r0 = record;
    out.r3 = checks_left;
    set_compare_flags(&out, record, last_record);   /* C and V stay from this compare */
    if (checks_left != 0) {
        out.nz_value = checks_left;
        return out;
    }

    /* the flag test leaves r1 as it was (the last halfword compared) */
    call_chatbox_mask_eFlags2009F38_result_sub_812E7F4 chat = call_chatbox_mask_eFlags2009F38_sub_812E7F4(8);
    out.r0 = chat.result;
    if (chat.z) {
        out.nz_value = 0;
        return out;
    }

    call_chatbox_8040818();
    call_SetScreenFade_result_sub_812E7F4 fade = call_SetScreenFade_sub_812E7F4(0xC, 0x10);
    menu->JumpOffset02 = 0x14;
    menu->JumpOffset03 = 0;
    menu->PetSlot = 0;

    call_camera_copyLinkStateToEnd_result_sub_812E7F4 camera = call_camera_copyLinkStateToEnd_sub_812E7F4();
    menu->CursorBPrev = 0;
    ST16(camera.result + 8, 0);
    menu->ListRow = 0xFEDC;
    ST16(camera.result + 0xA, 0xFEDC);

    out.r0 = camera.result;
    out.r1 = 0xFEDC;
    out.r2 = fade.r2;
    out.r3 = fade.r3;
    set_carry_overflow(&out, camera.c, camera.v);
    out.nz_value = 0;
    return out;
}

Next link_checkRecordsThenStartFade_812E7F4(void) {
    LinkWaitResult_sub_812E7F4 out = update_link_wait_sub_812E7F4(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_ADD(out.cv_lhs, out.cv_rhs);
    SET_FLAGS_NZ(out.nz_value);
    RETURN_TO_CALLER();
}

/* ── submenu_handleLinkResult_812E898 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; Rec_update_link_menu_sub_812E898_menu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E898;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812E898 call_link_dispatchModeHandler_803EAE4_sub_812E898(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E898){ R0, R1, R2, R3, R4, G(Rec_update_link_menu_sub_812E898_menu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812E898(void) {
    return (u32)(uintptr_t)copy_link_state_to_end();
}

u8 read_link_state(void);
/* generated wrapper: getLinkState calls its typed function read_link_state directly (C values, no guest registers) */
static inline u32 call_getLinkState_sub_812E898(void) {
    return read_link_state();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sub_812E898(void) {
    hide_chatbox_visible();
}

typedef struct { u32 r1, r2, r3, r4; Rec_update_link_menu_sub_812E898_menu *r5; u32 r6, r7; } call_sub_812ED58_result_sub_812E898;
/* register form: generated wrapper: submenu_setState1cAndRunScript_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E898 call_sub_812ED58_sub_812E898(u32 r4, Rec_update_link_menu_sub_812E898_menu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_setState1cAndRunScript_812ED58);
    return (call_sub_812ED58_result_sub_812E898){ R1, R2, R3, R4, G(Rec_update_link_menu_sub_812E898_menu, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_loadSelectedEntry_result_sub_812E898;
/* register form: generated wrapper: submenu_loadSelectedEntry has no typed C interface yet */
static inline call_submenu_loadSelectedEntry_result_sub_812E898 call_submenu_loadSelectedEntry_sub_812E898(void) {
    GUEST_CALL(submenu_loadSelectedEntry);
    return (call_submenu_loadSelectedEntry_result_sub_812E898){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void restore_saved_registers_and_return(void);
/* generated wrapper: nullsub_812EFD4 calls its typed function restore_saved_registers_and_return directly (C values, no guest registers) */
static inline void call_sub_812EFD4_sub_812E898(void) {
    restore_saved_registers_and_return();
}

/* Register results of one update, plus the values that recreate the final condition flags. */
typedef struct {
    u32 r0, r1, r4;
    u32 add_lhs, add_rhs;   /* an addition that yields the final C and V flags */
    u32 nz_value;           /* a value that yields the final N and Z flags */
} LinkMenuResult_sub_812E898;

/* Record the flags the routine ends with. */
static void set_result_flags_sub_812E898(LinkMenuResult_sub_812E898 *result, u32 nz_value, bool carry, bool overflow) {
    result->nz_value = nz_value;
    if (carry && overflow) {
        result->add_lhs = 0x80000000;
        result->add_rhs = 0x80000000;
    } else if (carry) {
        result->add_lhs = 0xFFFFFFFF;
        result->add_rhs = 1;
    } else if (overflow) {
        result->add_lhs = 0x7FFFFFFF;
        result->add_rhs = 1;
    } else {
        result->add_lhs = 0;
        result->add_rhs = 0;
    }
}

/* Run the link mode handler, then react to its result: keep the link state up to date
 * while waiting, and load the selected submenu entry once the menu reaches state 4. */
static LinkMenuResult_sub_812E898 update_link_menu_sub_812E898(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_812E898 handler =
        call_link_dispatchModeHandler_803EAE4_sub_812E898(r3, r4, r6, r8, r9, r11, r12);
    LinkMenuResult_sub_812E898 result;
    Rec_update_link_menu_sub_812E898_menu *menu = handler.r5;
    u32 mode = handler.r0;

    result.r0 = mode;
    result.r1 = handler.r1;
    result.r4 = handler.r4;

    if (mode == 4) {
        call_sub_812ED58_result_sub_812E898 next = call_sub_812ED58_sub_812E898(handler.r4, handler.r5);
        result.r1 = next.r1;
        result.r4 = next.r4;
        menu = next.r5;
    } else if (mode != 1) {
        /* here the handler result is a set of flag bits */
        result.r4 = mode;

        if (!(mode & 0x10)) {
            /* copy the menu's two coordinates into the camera's link state */
            u32 link_end = call_camera_copyLinkStateToEnd_sub_812E898();
            ST16(link_end + 8, menu->unk_26);
            ST16(link_end + 0xA, menu->unk_2A);
            result.r0 = link_end;
        }

        result.r1 = 8;
        if (!(mode & 8)) {
            u32 timer = menu->unk_28;
            if (timer != 0) {
                timer--;
                menu->unk_28 = timer;
                result.r0 = timer;
            } else {
                result.r0 = call_getLinkState_sub_812E898();
                if (result.r0 != 0xC) {
                    u32 next_state = menu->unk_1F;
                    if (next_state == 0x10) {
                        result.r1 = 0;
                        menu->unk_28 = 0;
                    }
                    menu->unk_02 = next_state;
                    result.r0 = next_state;
                    call_chatbox_8040818_sub_812E898();
                }
            }
        }
    }

    u32 state = menu->unk_1F;
    if (state == 4) {
        call_submenu_loadSelectedEntry_result_sub_812E898 entry = call_submenu_loadSelectedEntry_sub_812E898();
        call_sub_812EFD4_sub_812E898();
        result.r0 = entry.r0;
        result.r1 = entry.r1;
        set_result_flags_sub_812E898(&result, entry.z ? 0 : (entry.n ? 0x80000000 : 1), entry.c, entry.v);
    } else {
        result.r0 = state;
        set_result_flags_sub_812E898(&result, state - 4, state >= 4, false);
    }
    return result;
}

Next submenu_handleLinkResult_812E898(void) {
    LinkMenuResult_sub_812E898 result = update_link_menu_sub_812E898(R3, R4, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R4 = result.r4;
    SET_FLAGS_ADD(result.add_lhs, result.add_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── link_storeValuePairAndShowWindow_812E910 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r7; } call_sub_803DD60_result_sub_812E910;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812E910 call_sub_803DD60_sub_812E910(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812E910){ R0, R1, R7 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E910;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E910 call_camera_copyLinkStateToEnd_sub_812E910(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E910){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4, r5; } call_battleSetSelectedWindow_result_sub_812E910;
/* register form: generated wrapper: battleSetSelectedWindow has no typed C interface yet */
static inline call_battleSetSelectedWindow_result_sub_812E910 call_battleSetSelectedWindow_sub_812E910(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleSetSelectedWindow);
    return (call_battleSetSelectedWindow_result_sub_812E910){ R0, R4, R5 };
}

typedef struct { u32 r0, r4, r5; } call_t3_renderTextByWindowId_result_sub_812E910;
/* register form: generated wrapper: t3_renderTextByWindowId has no typed C interface yet */
static inline call_t3_renderTextByWindowId_result_sub_812E910 call_t3_renderTextByWindowId_sub_812E910(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(t3_renderTextByWindowId);
    return (call_t3_renderTextByWindowId_result_sub_812E910){ R0, R4, R5 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E910;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E910 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E910(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E910){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8046696_result;
/* register form: generated wrapper: sprite_clearSlotByte0AndMakeUnscalable_8046696 has no typed C interface yet */
static inline call_sub_8046696_result call_sub_8046696(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_clearSlotByte0AndMakeUnscalable_8046696);
    return (call_sub_8046696_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battle_applyObjOamAttrByIndex_result_sub_812E910;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result_sub_812E910 call_battle_applyObjOamAttrByIndex_sub_812E910(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result_sub_812E910){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;   /* a value with the N/Z flags the original ends with */
} sub_812E910_result;

/* register form: loc_812EE38 has no generated wrapper; it takes its argument in r0 */
static void run_loc_812EE38(u32 arg) {
    R0 = arg;
    GUEST_CALL(loc_812EE38);
}

/* register form: loc_812EDEA has no generated wrapper */
static void run_loc_812EDEA(void) {
    GUEST_CALL(loc_812EDEA);
}

/* Set up the battle window selection from the two halfwords at source+0x0A and source+0x1A,
 * and reset the camera scroll.  If both selections are 0x90, switch straight to state 0x28
 * and start the text script instead of drawing the selection. */
static sub_812E910_result setup_window_selection(Rec_setup_window_selection_source *source, SubMenu *state) {
    sub_812E910_result result;
    u16 firstValue = source->unk_0A;
    u16 secondValue = source->unk_1A;

    /* the two values swap places depending on link_checkModeByteOrStateBits_803DD60 */
    if (call_sub_803DD60_sub_812E910().r0 != 0) {
        state->ListRow = secondValue;
        state->PieceY = firstValue;
    } else {
        state->ListRow = firstValue;
        state->PieceY = secondValue;
    }

    u32 camera = call_camera_copyLinkStateToEnd_sub_812E910().r0;
    ST16(camera + 0xA, 0xFEDB);
    state->CursorBPrev = 0;
    ST16(camera + 8, 0);

    state->JumpOffset02 = 0x10;
    state->ByteTimer = 0;
    state->JumpOffset03 = 0;
    state->PieceXOrCount = 0;

    u32 window = call_battleSetSelectedWindow_sub_812E910(state->PieceY, 1, 4).r0;
    u32 textResult = call_t3_renderTextByWindowId_sub_812E910(window, 1).r0;
    state->PageScroll = textResult;
    run_loc_812EE38(1);

    u16 shownValue = state->ListRow;
    u16 selectedValue = state->PieceY;

    if (shownValue == selectedValue && shownValue == 0x90) {
        state->JumpOffset02 = 0x28;
        state->JumpOffset03 = 0;
        u32 stateAfterScript =
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E910(0x3C, (uintptr_t)source, (uintptr_t)state).r5;
        u32 stateAfterCall = call_sub_8046696(6).r5;
        (void)stateAfterScript;
        ST8(stateAfterCall + 0x14, 0);

        camera = call_camera_copyLinkStateToEnd_sub_812E910().r0;
        ST16(stateAfterCall + 0x26, 0);
        ST16(camera + 8, 0);
        ST16(stateAfterCall + 0x2A, 0xFEDC);
        ST16(camera + 0xA, 0xFEDC);

        result.r0 = camera;
        result.r1 = 0xFEDC;
        result.nzValue = 0;   /* last flag-setting instruction is mov r1, #0 */
    } else {
        run_loc_812EDEA();
        call_battle_applyObjOamAttrByIndex_result_sub_812E910 oam = call_battle_applyObjOamAttrByIndex_sub_812E910(0, 6);

        result.r0 = oam.r0;
        result.r1 = oam.r1;
        result.nzValue = oam.z ? 0 : (oam.n ? 0x80000000u : 1);
    }
    return result;
}

/* link_storeValuePairAndShowWindow_812E910(r4 = source, r5 = state) -> r0, r1, flags */
Next link_storeValuePairAndShowWindow_812E910(void) {
    sub_812E910_result result = setup_window_selection(G(Rec_setup_window_selection_source, R4), G(SubMenu, R5));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── submenu_initScreen_812E9AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_state_address(void);
/* generated wrapper: submenu_getStatePtr calls its typed function submenu_state_address directly (C values, no guest registers) */
static inline u32 call_submenu_getStatePtr(void) {
    return (u32)(uintptr_t)submenu_state_address();
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sub_812E9AC(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_sub_812E9AC(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_sub_812E9AC(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_sub_812E9AC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_812E9AC(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sub_812E9AC(void) {
    hide_chatbox_visible();
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_812E9AC(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_collectUnassignedKeyPresses_result;
/* register form: generated wrapper: battle_collectUnassignedKeyPresses has no typed C interface yet */
static inline call_battle_collectUnassignedKeyPresses_result call_battle_collectUnassignedKeyPresses(void) {
    GUEST_CALL(battle_collectUnassignedKeyPresses);
    return (call_battle_collectUnassignedKeyPresses_result){ R4, R5, R6, R7 };
}

void load_gui_sprite_graphics(void);
/* generated wrapper: submenu_loadScreenAssets_812EA44 calls its typed function load_gui_sprite_graphics directly (C values, no guest registers) */
static inline void call_sub_812EA44(void) {
    load_gui_sprite_graphics();
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_CopyBackgroundTiles812EAAC_result_sub_812E9AC;
/* register form: generated wrapper: CopyBackgroundTiles812EAAC has no typed C interface yet */
static inline call_CopyBackgroundTiles812EAAC_result_sub_812E9AC call_CopyBackgroundTiles812EAAC_sub_812E9AC(void) {
    GUEST_CALL(CopyBackgroundTiles812EAAC);
    return (call_CopyBackgroundTiles812EAAC_result_sub_812E9AC){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_submenu_initEntryTable_result_sub_812E9AC;
/* register form: generated wrapper: submenu_initEntryTable has no typed C interface yet */
static inline call_submenu_initEntryTable_result_sub_812E9AC call_submenu_initEntryTable_sub_812E9AC(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(submenu_initEntryTable);
    return (call_submenu_initEntryTable_result_sub_812E9AC){ R5 };
}

typedef struct { u32 r5; } call_submenu_spawnEStructRecordsFromTable_result_sub_812E9AC;
/* register form: generated wrapper: submenu_spawnEStructRecordsFromTable has no typed C interface yet */
static inline call_submenu_spawnEStructRecordsFromTable_result_sub_812E9AC call_submenu_spawnEStructRecordsFromTable_sub_812E9AC(void) {
    GUEST_CALL(submenu_spawnEStructRecordsFromTable);
    return (call_submenu_spawnEStructRecordsFromTable_result_sub_812E9AC){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_submenu_renderSelectedWindow_result_sub_812E9AC;
/* register form: generated wrapper: submenu_renderSelectedWindow has no typed C interface yet */
static inline call_submenu_renderSelectedWindow_result_sub_812E9AC call_submenu_renderSelectedWindow_sub_812E9AC(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_renderSelectedWindow);
    return (call_submenu_renderSelectedWindow_result_sub_812E9AC){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812E9AC;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812E9AC call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_812E9AC(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812E9AC){ result.index, result.byte };
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_812E9AC(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

#define SUBMENU_STATE_SIZE   0x80
#define SUBMENU_DISPCNT      0xBF40

/* Set up the submenu screen: wipe graphics, configure the display and windows,
 * reset the submenu state, build and draw the menu, then start the fade.
 * r8-r12 are left as submenu_renderSelectedWindow leaves them. */
void init_submenu_screen(void) {
    u32 state = call_submenu_getStatePtr();

    /* clear graphics, palettes, effect records and the chatbox */
    call_zeroFillVRAM_sub_812E9AC();
    call_ZeroFill_byte_3001960_sub_812E9AC();
    call_ZeroFillGFX30025c0_sub_812E9AC();
    call_toolkit_applyOverlayPalette_80015FC_sub_812E9AC(0x10);
    call_battle_resetEStructRecords_8046664_sub_812E9AC();
    call_chatbox_8040818_sub_812E9AC();

    /* display control, then zero the six halfwords at 0x10..0x1A */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = SUBMENU_DISPCNT;
    for (u32 offset = 0x10; offset <= 0x1A; offset += 2)
        ST16((uintptr_t)render_info + offset, 0);

    /* window settings */
    S200F3A0 *window_regs = eToolkit.Unk200f3a0_Ptr;
    window_regs->Window0InsideLayers = 0x2F;
    window_regs->OutsideWindowLayers = 0x3F;
    ST8((uintptr_t)window_regs + 1, 0x10);
    ST8((uintptr_t)window_regs + 5, 0);
    ST8(window_regs, 0xF0);
    ST8((uintptr_t)window_regs + 4, 0xE);

    call_ZeroFillByEightWords_sub_812E9AC(state, SUBMENU_STATE_SIZE);
    call_battle_collectUnassignedKeyPresses();
    call_sub_812EA44();

    /* build the entry table and draw the selected window */
    call_CopyBackgroundTiles812EAAC_result_sub_812E9AC tiles = call_CopyBackgroundTiles812EAAC_sub_812E9AC();
    call_submenu_initEntryTable_sub_812E9AC(tiles.r4, tiles.r5, tiles.r6, tiles.r7);
    call_submenu_spawnEStructRecordsFromTable_result_sub_812E9AC spawned =
        call_submenu_spawnEStructRecordsFromTable_sub_812E9AC();
    call_submenu_renderSelectedWindow_result_sub_812E9AC window =
        call_submenu_renderSelectedWindow_sub_812E9AC(spawned.r5);

    /* store the starting animation values twice in the object the window left in r5 */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812E9AC anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_812E9AC(0, dword_8129180);
    ST8(window.r5 + 0x17, anim.index);
    ST8(window.r5 + 0x18, anim.byte);
    ST8(window.r5 + 0x19, anim.index);
    ST8(window.r5 + 0x1A, anim.byte);

    call_SetScreenFade_sub_812E9AC(8, 0x10);
}

/* submenu_initScreen_812E9AC() -> r8-r12 (left by the callees); r7 is preserved */
Next submenu_initScreen_812E9AC(void) {
    u32 saved_r7 = R7;
    init_submenu_screen();
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_loadScreenAssets_812EA44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_load_init_refs(void);
/* generated wrapper: decomp_buildInitRefTable_812AF3C calls its typed function build_and_load_init_refs directly (C values, no guest registers) */
static inline void call_decomp_buildInitRefTable_812AF3C_sub_812EA44(void) {
    build_and_load_init_refs();
}

void load_decompressed_asset(void);
/* generated wrapper: loadDecompressedAsset_812AF78 calls its typed function load_decompressed_asset directly (C values, no guest registers) */
static inline void call_loadDecompressedAsset_812AF78_sub_812EA44(void) {
    load_decompressed_asset();
}

void decomp_init_refs(void);
/* generated wrapper: sprite_decompInitRefs_812AF98 calls its typed function decomp_init_refs directly (C values, no guest registers) */
static inline void call_sprite_decompInitRefs_812AF98(void) {
    decomp_init_refs();
}

CopyListResult process_copy_list(u32 entry, u32 r1, u32 r3);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_sub_812EA44(u32 entry) {
    process_copy_list(entry, 0, 0);
}

/* Load the GUI sprite graphics: build the init-reference tables, load the
 * decompressed assets, init the sprite refs, then decompress and copy the
 * GUI sprite data using the init-reference list at gfxTransferList_812EA60. The original
 * loads that address through the literal word at off_812EA5C, which holds
 * &gfxTransferList_812EA60, so the list address is passed directly. Results in r4-r7 are
 * whatever the last callee leaves, so nothing is set here. */
void load_gui_sprite_graphics(void) {
    call_decomp_buildInitRefTable_812AF3C_sub_812EA44();
    call_loadDecompressedAsset_812AF78_sub_812EA44();
    call_sprite_decompInitRefs_812AF98();
    call_decompAndCopyData_sub_812EA44(A_gfxTransferList_812EA60);
}

/* submenu_loadScreenAssets_812EA44: no arguments, no flags; r4-r7 are left as the last callee leaves them. */
Next submenu_loadScreenAssets_812EA44(void) {
    load_gui_sprite_graphics();
    RETURN_TO_CALLER();
}
