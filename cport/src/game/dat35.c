/*
 * dat35.c: readable functions of bn6f dat35.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812EFE4_callUnlessEntry6Byte1Is1E_812EFE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_getStructFrom2008450_result_sub_812EFE4;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sub_812EFE4 call_getStructFrom2008450(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sub_812EFE4){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void restore_saved_registers_and_return(void);
/* generated wrapper: nullsub_812EFD4 calls its typed function restore_saved_registers_and_return directly (C values, no guest registers) */
static inline void call_sub_812EFD4_sub_812EFE4(void) {
    restore_saved_registers_and_return();
}

enum {
    STRUCT_2008450_INDEX = 6,
    STATE_1D = 0x1D,
    STATE_1E = 0x1E,
};

/* Looks up entry 6 of the 2008450 structs. If the lookup succeeds (Z set),
 * runs nullsub_812EFD4 unless the entry's state byte (offset 1) is 0x1E.
 * Returns the lookup's r0 on failure, else the state byte. */
/* register form: the exit flags are either the lookup's own (left untouched on
 * failure) or those of the state compare, so they must be set here, on that path only */
static u32 run_unless_state_1e(void) {
    call_getStructFrom2008450_result_sub_812EFE4 entry = call_getStructFrom2008450(STRUCT_2008450_INDEX);
    if (!entry.z)
        return entry.r0;

    u32 state = LD8(entry.r1 + 1);
    if (state == STATE_1D) {
        SET_FLAGS_CMP(state, STATE_1D);
    } else {
        SET_FLAGS_CMP(state, STATE_1E);
        if (state == STATE_1E)
            return state;
    }
    call_sub_812EFD4_sub_812EFE4();
    return state;
}

/* sub_812EFE4_callUnlessEntry6Byte1Is1E_812EFE4() -> r0, flags; r1/r2 and r4-r7 are as the callees leave them */
Next sub_812EFE4_callUnlessEntry6Byte1Is1E_812EFE4(void) {
    R0 = run_unless_state_1e();
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript41AndSetState30_812F000 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F000_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F000;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F000 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812F000(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F000){ R1, R2, R3, R4, G(Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F000_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Enter the dialogue state, run script 0x41 and start the wait timer. */
u32 start_dialogue_wait(u8 value, u32 context, u32 object) {
    ST8(object + 0x1F, value);
    ST8(object + 2, 0x30);

    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F000 script =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812F000(0x41, context, object);

    script.r5->unk_28 = 0xF0;
    return 0xF0;
}

Next chatbox_runScript41AndSetState30_812F000(void) {
    R0 = start_dialogue_wait((u8)R0, R4, R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── commMenu_resetLinkOrStartWaitAndSetState1C_812F014 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeBytes read_screen_fade_bytes(void);
/* generated wrapper: screenFade_80062C8 calls its typed function read_screen_fade_bytes directly (C values, no guest registers) */
static inline u32 call_screenFade_80062C8_sub_812F014(void) {
    return read_screen_fade_bytes().fade_mode;
}

typedef struct { u32 r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_812F014;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812F014 call_SetScreenFade_sub_812F014(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812F014){ R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_812F014(void) {
    return read_jump_offset00().offset_byte;
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result_sub_812F014;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_sub_812F014 call_link_resetHardwareAndClearLinkBuffers_81440D8_sub_812F014(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_sub_812F014){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 init_wait_timer(S200BC50 *self, u32 *status);
/* generated wrapper: battle_initWaitTimer calls its typed function init_wait_timer directly (C values, no guest registers) */
static inline void call_battle_initWaitTimer_sub_812F014(S200BC50 *self) {
    u32 status;
    init_wait_timer(self, &status);
}

/* Operands of a CMP a, b whose C and V match a wanted pair:
 * C = (a >= b unsigned), V = signed overflow of a - b. */

static CmpOperands_sub_812F014 cmpOperandsForCarryOverflow(bool carry, bool overflow) {
    CmpOperands_sub_812F014 ops = {0, 1};                   /* 0 - 1: C=0, V=0 */
    if (carry) {
        if (overflow) {
            ops.a = 0x80000000u;                /* 0x80000000 - 1: C=1, V=1 */
            ops.b = 1;
        } else {
            ops.a = 0;                          /* 0 - 0: C=1, V=0 */
            ops.b = 0;
        }
    } else if (overflow) {
        ops.a = 0x7FFFFFFFu;                    /* 0x7FFFFFFF - 0x80000000: C=0, V=1 */
        ops.b = 0x80000000u;
    }
    return ops;
}

/* Battle eStruct init: fades the screen if it is in the fade-out state, then either
 * resets the link buffers or starts the wait timer, and writes the three state bytes.
 * Returns the CMP operands that reproduce the C and V the original leaves behind. */
CmpOperands_sub_812F014 initBattleEStruct(Rec_initBattleEStruct_eStruct *eStruct, S200BC50 *battleObj) {
    /* Timer path: the last flag setter is cmp r0, #0, so C=1 and V=0. */
    bool carry = true;
    bool overflow = false;

    if (call_screenFade_80062C8_sub_812F014() == 0xC)
        call_SetScreenFade_sub_812F014(8, 0x10);

    if (call_eStruct200BC30_getJumpOffset00_sub_812F014() == 0) {
        call_link_resetHardwareAndClearLinkBuffers_81440D8_result_sub_812F014 link =
            call_link_resetHardwareAndClearLinkBuffers_81440D8_sub_812F014();
        carry = link.c;
        overflow = link.v;
    } else {
        call_battle_initWaitTimer_sub_812F014(battleObj);
    }

    eStruct->unk_02 = 0x1C;
    eStruct->unk_0C = 0;
    eStruct->unk_03 = 0;

    return cmpOperandsForCarryOverflow(carry, overflow);
}

/* commMenu_resetLinkOrStartWaitAndSetState1C_812F014: thin adapter. r5 = battle eStruct, r7 = battle object.
 * The original pushes r0 and pops it back, so r0 is restored after the calls.
 * The final mov r1, #0 sets N and Z only, so C and V stay as the CMP left them. */
Next commMenu_resetLinkOrStartWaitAndSetState1C_812F014(void) {
    u32 entryR0 = R0;
    CmpOperands_sub_812F014 flagOps = initBattleEStruct(G(Rec_initBattleEStruct_eStruct, R5), G(S200BC50, R7));
    R1 = 0;
    SET_FLAGS_CMP(flagOps.a, flagOps.b);
    SET_FLAGS_NZ(0);
    R0 = entryR0;
    RETURN_TO_CALLER();
}

/* ── commMenu_dispatchStateAndUpdateObjects_812F094 ── */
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
static CmpOperands_sub_812F094 dispatch_entity_and_update(Rec_dispatch_entity_and_update_entity *entity) {
    u32 offset = entity->unk_02;
    u32 routine = off_812F0C0[offset / sizeof(*off_812F0C0)];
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

/* commMenu_dispatchStateAndUpdateObjects_812F094: dispatch the entity's handler, update sprites, reset the cursor if needed. */
Next commMenu_dispatchStateAndUpdateObjects_812F094(void) {
    CmpOperands_sub_812F094 ops = dispatch_entity_and_update(G(Rec_dispatch_entity_and_update_entity, R5));
    SET_FLAGS_CMP(ops.a, ops.b);
    RETURN_TO_CALLER();
}

/* ── link_waitBothSendDcThenSceneInit_812F0F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F0F8;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F0F8 call_link_dispatchModeHandler_803EAE4_sub_812F0F8(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F0F8){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_link_wait_sub_812F0F8_link_copy *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812F0F8;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812F0F8 call_camera_copyLinkStateToEnd_sub_812F0F8(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812F0F8){ G(Rec_update_link_wait_sub_812F0F8_link_copy, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F0F8(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812F0F8(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F0F8;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F0F8 call_sub_81323B0_sub_812F0F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F0F8){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812F0F8;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812F0F8 call_IsScreenFadeActive_sub_812F0F8(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812F0F8){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_t4_sceneInit_result;
/* register form: generated wrapper: t4_sceneInit has no typed C interface yet */
static inline call_t4_sceneInit_result call_t4_sceneInit(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(t4_sceneInit);
    return (call_t4_sceneInit_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F0F8;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F0F8 call_npc_startDialogScript_sub_812F0F8(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F0F8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_MODE_DONE_sub_812F0F8      = 1,
    LINK_MODE_DIALOG    = 4,
    LINK_FLAG_BUSY      = 0x08,
    LINK_FLAG_KEEP_SYNC = 0x10,
    LINK_SYNC_MAGIC     = 0xFEDC,
    LINK_RECORD_SIZE_sub_812F0F8    = 0x10
};

/* register form: each exit leaves different r1-r3 and compare flags (other exits keep the
 * callee's), which a branch-free adapter cannot express. */
static void leave_after_compare(u32 r1, u32 r2, u32 r3, u32 lhs, u32 rhs) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    SET_FLAGS_CMP(lhs, rhs);
}

/* register form: C and V come either from the camera call (kept) or are cleared, depending
 * on the path, so the adapter cannot set them without branching. */
static void leave_link_busy(bool keep_carry_overflow) {
    R1 = LINK_FLAG_BUSY;
    if (keep_carry_overflow)
        SET_FLAGS_NZ(LINK_FLAG_BUSY);
    else
        SET_FLAGS_ADD(LINK_FLAG_BUSY, 0);
}

/* register form: only this exit leaves the sync magic in r2; the callee's other registers
 * and flags must stay as they are. */
static void leave_sync_magic_in_r2(void) {
    R2 = LINK_SYNC_MAGIC;
}

/* Run the link mode handler for this object. Once the link is idle, check that both
 * link records match the local link state, then start the next scene. */
static void update_link_wait_sub_812F0F8(SubMenu *object, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9,
                             u32 r11, u32 r12) {
    object->MenuFlags = 0;
    object->TextParam = 0xC;

    call_link_dispatchModeHandler_803EAE4_result_sub_812F0F8 handler =
        call_link_dispatchModeHandler_803EAE4_sub_812F0F8(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = handler.r0;

    if (mode == LINK_MODE_DIALOG) {
        call_npc_startDialogScript_sub_812F0F8(handler.r4, object);
        return;
    }
    if (mode == LINK_MODE_DONE_sub_812F0F8) {
        leave_after_compare(handler.r1, handler.r2, handler.r3, mode, LINK_MODE_DONE_sub_812F0F8);
        return;
    }

    bool refresh_sync = (mode & LINK_FLAG_KEEP_SYNC) == 0;
    if (refresh_sync) {
        Rec_update_link_wait_sub_812F0F8_link_copy *link_copy = call_camera_copyLinkStateToEnd_sub_812F0F8().r0;
        object->CursorBPrev = 0;
        link_copy->unk_08 = 0;
        link_copy->unk_0A = LINK_SYNC_MAGIC;
    }
    if (mode & LINK_FLAG_BUSY) {
        leave_link_busy(refresh_sync);
        return;
    }

    LinkState *link_state = call_link_getELinkStateAddress_803E8F8_sub_812F0F8();
    call_sub_81323B0_result_sub_812F0F8 found = call_sub_81323B0_sub_812F0F8(call_get_eLinkStateUnk38_sub_812F0F8(), (uintptr_t)object);
    u32 record = found.r0;
    if (record == 0xFFFFFFFF) {
        leave_after_compare(0xFFFFFFFF, found.r2, found.r3, record, 0xFFFFFFFF);
        return;
    }

    /* Both records must agree with the local link state. `pending` is halved twice per
     * record, so it reaches zero after the two of them. */
    u32 last_record = record + LINK_RECORD_SIZE_sub_812F0F8;
    u32 pending = 8;
    do {
        u32 record_id = LD32(record + 4);
        u32 local_id = link_state->Unk_1c;
        if (record_id != local_id) {
            leave_after_compare(record_id, local_id, pending, record_id, local_id);
            return;
        }
        pending >>= 1;

        u32 record_half = LD16(record + 2);
        u32 local_half = link_state->LinkModeId;
        if (record_half != local_half) {
            leave_after_compare(record_half, local_half, pending, record_half, local_half);
            return;
        }

        u32 record_magic = LD16(record + 0xA);
        if (record_magic != LINK_SYNC_MAGIC) {
            leave_after_compare(record_magic, LINK_SYNC_MAGIC, pending,
                                record_magic, LINK_SYNC_MAGIC);
            return;
        }
        pending >>= 1;
        record += LINK_RECORD_SIZE_sub_812F0F8;
    } while ((s32)record <= (s32)last_record);

    /* wait for the screen fade before moving on */
    if (call_IsScreenFadeActive_sub_812F0F8().z) {
        leave_sync_magic_in_r2();
        return;
    }

    object->JumpOffset02 = 4;
    object->PetSlot = 0;
    object->ListRow = LINK_SYNC_MAGIC;
    call_t4_sceneInit(record, (uintptr_t)object, (uintptr_t)link_state);
}

/* link_waitBothSendDcThenSceneInit_812F0F8(r5 = object) */
Next link_waitBothSendDcThenSceneInit_812F0F8(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    update_link_wait_sub_812F0F8(G(SubMenu, R5), R3, R4, R6, R8, R9, R11, R12);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── link_exchangeAndCompareStates_812F190 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: t4_getWorkByte0CWithBit15_813040C has no typed C interface yet */
static inline u32 call_sub_813040C(void) {
    GUEST_CALL(t4_getWorkByte0CWithBit15_813040C);
    return R0;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F190;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F190 call_link_dispatchModeHandler_803EAE4_sub_812F190(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F190){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_handle_link_entries_linkStateEnd *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812F190;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812F190 call_camera_copyLinkStateToEnd_sub_812F190(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812F190){ G(Rec_handle_link_entries_linkStateEnd, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F190(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812F190(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result_sub_812F190;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F190 call_sub_81323B0_sub_812F190(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F190){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result call_e_compareLinkStates(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5; } call_link_resetOrStartWaitTimer_8130864_result;
/* register form: generated wrapper: link_resetOrStartWaitTimer_8130864 has no typed C interface yet */
static inline call_link_resetOrStartWaitTimer_8130864_result call_link_resetOrStartWaitTimer_8130864(SubMenu *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(link_resetOrStartWaitTimer_8130864);
    return (call_link_resetOrStartWaitTimer_8130864_result){ R0, R4, R5 };
}

typedef struct { u32 r2, r3, r4; Rec_handle_link_entries_menuAfter *r5; u32 r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F190;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F190 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812F190(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F190){ R2, R3, R4, G(Rec_handle_link_entries_menuAfter, R5), R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812F190;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812F190 call_sub_803DD60_sub_812F190(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812F190){ R0, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool v; } call_SetScreenFade_result_sub_812F190;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812F190 call_SetScreenFade_sub_812F190(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812F190){ R1, R2, R3, R5, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool v; } call_npc_startDialogScript_result_sub_812F190;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F190 call_npc_startDialogScript_sub_812F190(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F190){ R1, R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool z, n, v; } call_IsScreenFadeActive_result_sub_812F190;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812F190 call_IsScreenFadeActive_sub_812F190(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812F190){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

void folder_menu_frame(SubMenu *menu, u32 r4_arg, u32 r6_arg);
/* generated wrapper: t4_folderScreenHandleInput_8130370 calls its typed function folder_menu_frame directly (C values, no guest registers) */
static inline void call_sub_8130370(u32 r4_arg, SubMenu *menu, u32 r6_arg) {
    folder_menu_frame(menu, r4_arg, r6_arg);
}

typedef struct { u32 r4, r5, r6, r7; } call_object_queueChoiceOam_result_sub_812F190;
/* register form: generated wrapper: object_queueChoiceOam has no typed C interface yet */
static inline call_object_queueChoiceOam_result_sub_812F190 call_object_queueChoiceOam_sub_812F190(void) {
    GUEST_CALL(object_queueChoiceOam);
    return (call_object_queueChoiceOam_result_sub_812F190){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_drawPlayerBox_result_sub_812F190;
/* register form: generated wrapper: t4_drawPlayerBox has no typed C interface yet */
static inline call_t4_drawPlayerBox_result_sub_812F190 call_t4_drawPlayerBox_sub_812F190(void) {
    GUEST_CALL(t4_drawPlayerBox);
    return (call_t4_drawPlayerBox_result_sub_812F190){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define ENTRY_NOT_FOUND 0xFFFFFFFFu   /* link_storeRecordsAndGetCounterSlot_81323B0 lookup failed */
#define ENTRY_SIZE      0x10          /* the lookup returns a pair of these */
#define ENTRY_ID_LIMIT  0x8003        /* ids above this only wait for the screen fade */
#define ENTRY_ID_UNSET  0xFEDC

/* Once the screen fade allows it, run t4_folderScreenHandleInput_8130370 on the current entry. */
static void finish_after_fade_sub_812F190(u32 entry, SubMenu *menu, u32 linkState) {
    if (!call_IsScreenFadeActive_sub_812F190().z)
        call_sub_8130370(entry, menu, linkState);
}

/* Both looked-up entries must match the link state's word at 0x1C and halfword at 0xA. */
static bool entry_pair_matches(u32 entry, Rec_entry_pair_matches_linkState *linkState) {
    u32 lastEntry = entry + ENTRY_SIZE;
    u32 cursor = entry;
    u32 remaining = 8;                /* halved per passed check; 0 after two entries */

    do {
        if (LD32(cursor + 4) != linkState->unk_1C)
            return false;
        remaining >>= 1;
        if (LD16(cursor + 2) != linkState->unk_0A)
            return false;
        remaining >>= 1;
        cursor += ENTRY_SIZE;
    } while ((s32)cursor <= (s32)lastEntry);

    return remaining == 0;
}

/* Look up the link partner's entry pair and act on how the link states compare. */
static void handle_link_entries(SubMenu *menu) {
    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812F190();
    u32 entry = call_sub_81323B0_sub_812F190(call_get_eLinkStateUnk38_sub_812F190(), (uintptr_t)menu).r0;

    if (entry == ENTRY_NOT_FOUND)
        return;
    if (!entry_pair_matches(entry, G(Rec_entry_pair_matches_linkState, linkState)))
        return;

    if (LD16(entry + 0xA) > ENTRY_ID_LIMIT || LD16(entry + ENTRY_SIZE + 0xA) > ENTRY_ID_LIMIT) {
        finish_after_fade_sub_812F190(entry, menu, (uintptr_t)linkState);
        return;
    }

    u32 comparison = call_e_compareLinkStates(entry).r0;

    if ((s32)comparison <= 2) {
        call_link_resetOrStartWaitTimer_8130864(menu, entry + ENTRY_SIZE);
        menu->FolderSlotBPrev = 4;
        menu->TextParam = 4;
        if (comparison == 2)
            return;

        /* show text script 0x40; the chatbox call may hand back a different r5 */
        Rec_handle_link_entries_menuAfter *menuAfter = call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812F190(0x40, entry, (uintptr_t)menu).r5;
        u32 nextState = 3;
        if (menuAfter->unk_26 == 8)
            nextState = 4;
        menuAfter->unk_10 = nextState;
        menuAfter->unk_26 = 0x10;
    } else if (comparison == 0xFF) {
        finish_after_fade_sub_812F190(entry, menu, (uintptr_t)linkState);
    } else {
        if (call_sub_803DD60_sub_812F190().r0 != 0)
            entry += ENTRY_SIZE;
        if (LD16(entry + 0xA) == ENTRY_ID_UNSET)
            return;

        menu->JumpOffset02 = 8;
        menu->JumpOffset03 = 0;
        Rec_handle_link_entries_linkStateEnd *linkStateEnd = call_camera_copyLinkStateToEnd_sub_812F190().r0;
        menu->CursorBPrev = 2;
        linkStateEnd->unk_08 = 2;
        call_SetScreenFade_sub_812F190(0xC, 0x10);
    }
}

/* Run the link mode handler for this frame and react to the mode it returns.
 * r3..r12 other than menu are only forwarded to the mode handler. */
static void dispatch_link_menu(u32 r3, u32 r4, SubMenu *menu, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    menu->TextParam = 0xC;
    menu->ListRow = call_sub_813040C();

    call_link_dispatchModeHandler_803EAE4_result_sub_812F190 handler =
        call_link_dispatchModeHandler_803EAE4_sub_812F190(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = handler.r0;
    menu = G(SubMenu, handler.r5);

    if (mode == 4) {
        call_npc_startDialogScript_sub_812F190(handler.r4, menu);
        return;
    }
    if (mode == 1)
        return;

    if (!(mode & 0x10)) {
        Rec_handle_link_entries_linkStateEnd *linkStateEnd = call_camera_copyLinkStateToEnd_sub_812F190().r0;
        linkStateEnd->unk_08 = menu->CursorBPrev;
        linkStateEnd->unk_0A = menu->ListRow;
    }
    if (!(mode & 8))
        handle_link_entries(menu);
}

/* Per-frame update of the link menu, followed by its choice cursor and player box. */
static void update_link_menu_sub_812F190(u32 r3, u32 r4, SubMenu *menu, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    dispatch_link_menu(r3, r4, menu, r6, r8, r9, r11, r12);
    call_object_queueChoiceOam_sub_812F190();
    call_t4_drawPlayerBox_sub_812F190();
}

Next link_exchangeAndCompareStates_812F190(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    update_link_menu_sub_812F190(R3, r4, G(SubMenu, r5), r6, R8, R9, R11, R12);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── link_dispatchSubstate_812F2C0_812F2AC ── */
/* link_dispatchSubstate_812F2C0_812F2AC: dispatch to a handler picked from the second handler table.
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

/* link_dispatchSubstate_812F2C0_812F2AC(r5 = object) -> handler's results (r0-r3, flags, lr left by the callee) */
Next link_dispatchSubstate_812F2C0_812F2AC(void) {
    dispatch_second_table(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_linkFadeStep_812F2D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F2D0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F2D0 call_link_dispatchModeHandler_803EAE4_sub_812F2D0(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F2D0){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812F2D0;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812F2D0 call_camera_copyLinkStateToEnd_sub_812F2D0(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812F2D0){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F2D0(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F2D0(void) {
    return get_link_state_unk38();
}

SlotScanResult_sub_81323B0 scan_and_advance(LinkRecord_sub_81323B0 *record, SubMenu *obj);
typedef struct { u32 result; u32 value; } call_sub_81323B0_result_sub_812F2D0;
/* generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 calls its typed function scan_and_advance directly (C values, no guest registers) */
static inline call_sub_81323B0_result_sub_812F2D0 call_sub_81323B0_sub_812F2D0(u32 record, SubMenu *obj) {
    SlotScanResult_sub_81323B0 result = scan_and_advance(G(LinkRecord_sub_81323B0, record), obj);
    return (call_sub_81323B0_result_sub_812F2D0){ result.result, result.r2 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7; } call_npc_startDialogScript_result_sub_812F2D0;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F2D0 call_npc_startDialogScript_sub_812F2D0(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F2D0){ R2, R3, R4, G(SubMenu, R5), R6, R7 };
}

u32 screen_fade_active_flag(void);
typedef struct { u32 value; u32 value2; bool z; bool c; bool v; } call_IsScreenFadeActive_result_sub_812F2D0;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_812F2D0 call_IsScreenFadeActive_sub_812F2D0(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_812F2D0){ 1, 0, (u32)result == (u32)1, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_queueChoiceOam_result_sub_812F2D0;
/* register form: generated wrapper: object_queueChoiceOam has no typed C interface yet */
static inline call_object_queueChoiceOam_result_sub_812F2D0 call_object_queueChoiceOam_sub_812F2D0(void) {
    GUEST_CALL(object_queueChoiceOam);
    return (call_object_queueChoiceOam_result_sub_812F2D0){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_drawPlayerBox_result_sub_812F2D0;
/* register form: generated wrapper: t4_drawPlayerBox has no typed C interface yet */
static inline call_t4_drawPlayerBox_result_sub_812F2D0 call_t4_drawPlayerBox_sub_812F2D0(void) {
    GUEST_CALL(t4_drawPlayerBox);
    return (call_t4_drawPlayerBox_result_sub_812F2D0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

SubMenu *init_bg_and_layers(SubMenu *context);
/* generated wrapper: battle_initBgAndLayers calls its typed function init_bg_and_layers directly (C values, no guest registers) */
static inline SubMenu *call_battle_initBgAndLayers(SubMenu *context) {
    return init_bg_and_layers(context);
}

typedef struct { u32 r2, r4; SubMenu *r5; u32 r6, r7; } call_sub_8130850_result_sub_812F2D0;
/* register form: generated wrapper: callSub3005EBAWithFixedArgs_8130850 has no typed C interface yet */
static inline call_sub_8130850_result_sub_812F2D0 call_sub_8130850_sub_812F2D0(void) {
    GUEST_CALL(callSub3005EBAWithFixedArgs_8130850);
    return (call_sub_8130850_result_sub_812F2D0){ R2, R4, G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812F2D0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812F2D0 call_SetScreenFade_sub_812F2D0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812F2D0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of one tick: r0-r3 as left behind, plus a pair of addends whose ADDS
 * reproduces the final N/Z/C/V flags (the flags come from a different source on each path). */

static Sub812F2D0Result make_result_sub_812F2D0(u32 r0, u32 r1, u32 r2, u32 r3,
                                    bool n, bool z, bool c, bool v) {
    /* indexed by N:Z:C:V; unlisted combinations cannot come out of an add or subtract */
    static const u32 addends[16][2] = {
        [0x0] = { 0x00000000, 0x00000001 },
        [0x2] = { 0xFFFFFFFF, 0x00000002 },
        [0x3] = { 0x80000000, 0x80000001 },
        [0x4] = { 0x00000000, 0x00000000 },
        [0x6] = { 0xFFFFFFFF, 0x00000001 },
        [0x7] = { 0x80000000, 0x80000000 },
        [0x8] = { 0x80000000, 0x00000000 },
        [0x9] = { 0x7FFFFFFF, 0x00000001 },
        [0xA] = { 0xFFFFFFFF, 0xFFFFFFFF },
    };
    u32 index = (n << 3) | (z << 2) | (c << 1) | v;
    Sub812F2D0Result result = { r0, r1, r2, r3, addends[index][0], addends[index][1] };
    return result;
}

/* Check the (up to two) 0x10-byte link records against the local link state.
 * The check has no effect on what happens next; only the last value it compared
 * against (left in r2) is observable. */
static u32 scan_link_records(u32 record, Rec_scan_link_records_linkState *linkState) {
    u32 lastRecord = record + 0x10;
    u32 compared;

    do {
        compared = linkState->unk_1C;
        if (LD32(record + 4) != compared)
            break;
        compared = linkState->unk_0A;
        if (LD16(record + 2) != compared)
            break;
        if (LD16(record + 8) == 0)
            break;
        compared = 0x8003;
        if (LD16(record + 0xA) > compared)
            break;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    return compared;
}

/* Refresh the background layers and start the screen fade, moving the object to state 4. */
static Sub812F2D0Result start_fade(SubMenu *object) {
    object = call_battle_initBgAndLayers(object);
    object = call_sub_8130850_sub_812F2D0().r5;
    object->JumpOffset03 = 4;

    call_SetScreenFade_result_sub_812F2D0 fade = call_SetScreenFade_sub_812F2D0(8, 0x10);
    return make_result_sub_812F2D0(fade.r0, fade.r1, fade.r2, fade.r3, fade.n, fade.z, fade.c, fade.v);
}

/* One tick of the object's link-mode state: run the link mode handler, then react to its status. */
Sub812F2D0Result update_link_object(SubMenu *object, u32 r3, u32 r4, u32 r6,
                                           u32 r8, u32 r9, u32 r11, u32 r12) {
    object->TextParam = 0x13;
    call_link_dispatchModeHandler_803EAE4_result_sub_812F2D0 link =
        call_link_dispatchModeHandler_803EAE4_sub_812F2D0(r3, r4, r6, r8, r9, r11, r12);
    u32 status = link.r0;
    object = link.r5;

    if (status == 4) {
        object = call_npc_startDialogScript_sub_812F2D0(link.r4, object).r5;
        return start_fade(object);
    }
    if (status == 1)
        return make_result_sub_812F2D0(status, link.r1, link.r2, link.r3, false, true, true, false);

    u32 result0 = status;
    bool carry = false;
    bool overflow = false;
    if (!(status & 0x10)) {
        /* copy the object's position into the link state */
        call_camera_copyLinkStateToEnd_result_sub_812F2D0 camera = call_camera_copyLinkStateToEnd_sub_812F2D0();
        result0 = camera.result;
        carry = camera.c;
        overflow = camera.v;
        ST16(camera.result + 8, object->CursorBPrev);
        ST16(camera.result + 0xA, object->ListRow);
    }
    if (status & 8)
        return make_result_sub_812F2D0(result0, 8, link.r2, link.r3, false, false, carry, overflow);

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812F2D0();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812F2D0();
    call_sub_81323B0_result_sub_812F2D0 lookup = call_sub_81323B0_sub_812F2D0(unk38, object);
    u32 compared = lookup.value;
    if (lookup.result != 0xFFFFFFFF)
        compared = scan_link_records(lookup.result, G(Rec_scan_link_records_linkState, linkState));

    call_IsScreenFadeActive_result_sub_812F2D0 screen = call_IsScreenFadeActive_sub_812F2D0();
    u32 state = object->JumpOffset03;

    if (screen.z) {
        if (state != 0)
            return make_result_sub_812F2D0(state, screen.value, compared, screen.value2,
                               false, false, screen.c, screen.v);
        call_object_queueChoiceOam_sub_812F2D0();
        call_t4_drawPlayerBox_result_sub_812F2D0 box = call_t4_drawPlayerBox_sub_812F2D0();
        return make_result_sub_812F2D0(box.r0, box.r1, box.r2, box.r3, box.n, box.z, box.c, box.v);
    }

    if (state == 4) {
        object->JumpOffset03 = 8;
        object->CursorBPrev = 4;
        return make_result_sub_812F2D0(4, screen.value, compared, screen.value2, false, false, true, false);
    }
    return start_fade(object);
}

Next submenu_linkFadeStep_812F2D0(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    Sub812F2D0Result result =
        update_link_object(G(SubMenu, savedR5), R3, savedR4, savedR6, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1;
    R2 = result.r2, R3 = result.r3;
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── link_checkStateRecordsStep_812F390 ── */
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

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool z; bool n; bool c; bool v; } call_camera_copyLinkStateToEnd_result;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result call_camera_copyLinkStateToEnd(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result){ result, result == 0, (s32)result < 0, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result call_sub_81323B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result){ R0, R2, R3, R6, R7 };
}

LinkCompareResult compare_link_states(LinkEntry_e_compareLinkStates *list, u32 entry_r7);
typedef struct { u32 value; u32 value2; } call_e_compareLinkStates_result_sub_812F390;
/* generated wrapper: e_compareLinkStates calls its typed function compare_link_states directly (C values, no guest registers) */
static inline call_e_compareLinkStates_result_sub_812F390 call_e_compareLinkStates_sub_812F390(u32 list) {
    LinkCompareResult result = compare_link_states(G(LinkEntry_e_compareLinkStates, list), 0);
    return (call_e_compareLinkStates_result_sub_812F390){ result.r0, result.r3 };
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
/* register form: generated wrapper: storeHalfwordPairAndSetState_812FFA0 has no typed C interface yet */
static inline call_sub_812FFA0_result call_sub_812FFA0(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(storeHalfwordPairAndSetState_812FFA0);
    return (call_sub_812FFA0_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F390;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F390 call_npc_startDialogScript_sub_812F390(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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


/* Reproduce a comparison followed by an independent N/Z test. */
static LinkUpdateResult_sub_812F390 link_update_result(u32 value, u32 detail,
                                            u32 expected, u32 progress,
                                            u32 left, u32 right, u32 testValue) {
    return (LinkUpdateResult_sub_812F390){
        value, detail, expected, progress, left, right, testValue
    };
}

/* Encode the flags returned by a dialog or link-state operation. */
static LinkUpdateResult_sub_812F390 link_operation_result(u32 value, u32 detail,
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
static LinkUpdateResult_sub_812F390 check_link_cancel(Rec_check_link_cancel_state *state, u32 expected, u32 progress,
                                           u32 left, u32 right) {
    call_IsButtonPressed_result_sub_812F390 button = call_IsButtonPressed(JOYPAD_B);

    if (button.z)
        return link_update_result(JOYPAD_B, button.result, expected, progress,
                                  left, right, 0);

    state->unk_02 = 0x0C;
    state->unk_14 = 0;
    state->unk_03 = 0;
    state->unk_2A = 0xFEDC;
    state->unk_26 = 0;

    /* Publish the cancellation to the other player. */
    call_camera_copyLinkStateToEnd_result outgoing =
        call_camera_copyLinkStateToEnd();
    ST16(outgoing.result + 8, state->unk_26);
    state->unk_2A = 0xFEDC;
    ST16(outgoing.result + 0x0A, 0xFEDC);

    return link_operation_result(outgoing.result, 0xFEDC, expected, progress,
                                 outgoing.z, outgoing.n, outgoing.c, outgoing.v);
}

LinkUpdateResult_sub_812F390 update_link_dialog_sub_812F390(u32 dispatchArg, u32 dialog,
                                            SubMenu *state, u32 context,
                                            u32 arg8, u32 arg9,
                                            u32 arg11, u32 arg12) {
    state->TextParam = 0x13;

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
        ST16(outgoing.result + 8, state->CursorBPrev);
        ST16(outgoing.result + 0x0A, state->ListRow & 0x7FFF);

        if (mode.r0 & 8)
            return link_operation_result(outgoing.result, 8, 0x8000, mode.r3,
                                         false, false, false, outgoing.v);
    } else if (mode.r0 & 8) {
        return link_update_result(mode.r0, 8, mode.r2, mode.r3, 0, 1, 8);
    }

    LinkState *link = call_link_getELinkStateAddress_803E8F8();
    u32 linkIndex = call_get_eLinkStateUnk38();
    call_sub_81323B0_result lookup = call_sub_81323B0(linkIndex, (uintptr_t)state);
    u32 records = lookup.r0;

    if (records == 0xFFFFFFFFu)
        return check_link_cancel(G(Rec_check_link_cancel_state, state), lookup.r2, lookup.r3,
                                 records, 0xFFFFFFFFu);

    /* Both players must belong to this session and report a valid selection. */
    u32 lastRecord = records + 0x10;
    u32 record = records;
    u32 progress = 8;
    u32 expected;

    do {
        u32 session = LD32(record + 4);
        expected = link->Unk_1c;
        if (session != expected)
            return check_link_cancel(G(Rec_check_link_cancel_state, state), expected, progress, session, expected);

        progress >>= 1;
        u32 identifier = LD16(record + 2);
        expected = link->LinkModeId;
        if (identifier != expected)
            return check_link_cancel(G(Rec_check_link_cancel_state, state), expected, progress,
                                     identifier, expected);

        u32 selection = LD16(record + 8);
        if (selection == 2)
            return link_update_result(record, 2, expected, progress, 2, 2, 0);

        if (selection != 8) {
            if (selection != 4)
                return check_link_cancel(G(Rec_check_link_cancel_state, state), expected, progress,
                                         selection, 4);

            u32 option = LD16(record + 0x0A);
            expected = 3;
            if (option > 3)
                return check_link_cancel(G(Rec_check_link_cancel_state, state), expected, progress, option, 3);
        }

        progress >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    if (progress != 0)
        return check_link_cancel(G(Rec_check_link_cancel_state, state), expected, progress, record, lastRecord);

    call_e_compareLinkStates_result_sub_812F390 comparison =
        call_e_compareLinkStates_sub_812F390(records);
    u32 outcome = comparison.value;

    if ((s32)outcome > 2) {
        if (outcome == 0xFF)
            return check_link_cancel(G(Rec_check_link_cancel_state, state), expected, comparison.value2,
                                     outcome, 0xFF);

        call_sub_812FFA0_result next = call_sub_812FFA0(records, (uintptr_t)state);
        return link_operation_result(next.r0, next.r1, next.r2, next.r3,
                                     next.z, next.n, next.c, next.v);
    }

    /* Save the current dialog state while the link message is displayed. */
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result message =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20(
            0x40, records, (uintptr_t)state);
    state = G(SubMenu, message.r5);

    state->FolderSlotBPrev = state->JumpOffset02;
    state->JumpOffset02 = 0x24;
    state->Unk_16 = 0;
    state->TextParam = 4;

    if (outcome == 2)
        return check_link_cancel(G(Rec_check_link_cancel_state, state), 0x49, message.r3, outcome, 2);

    u32 selection = state->CursorBPrev;
    state->TextParam = selection == 8 ? 4 : 3;
    state->CursorBPrev = 0x10;

    return check_link_cancel(G(Rec_check_link_cancel_state, state), 0x49, message.r3, selection, 8);
}

Next link_checkStateRecordsStep_812F390(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult_sub_812F390 result = update_link_dialog_sub_812F390(
        R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.value, R1 = result.detail;
    R2 = result.expected, R3 = result.progress;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.testValue);
    RETURN_TO_CALLER();
}

/* ── link_checkBothRecordsSetStep8_812F494 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F494;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F494 call_link_dispatchModeHandler_803EAE4_sub_812F494(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F494){ R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool v; } call_camera_copyLinkStateToEnd_result_sub_812F494;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812F494 call_camera_copyLinkStateToEnd_sub_812F494(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812F494){ result, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F494(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F494(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F494;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F494 call_sub_81323B0_sub_812F494(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F494){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F494;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F494 call_npc_startDialogScript_sub_812F494(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F494){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* link_checkBothRecordsSetStep8_812F494 (0812F494-0812F530).
 * Sets the object's mode to 0x13 and dispatches the link mode. Result 4 starts a
 * dialog script. Result 1 ends the routine. Otherwise, if bit 4 is clear, the link
 * state is first copied to the camera record. Then, unless bit 3 is set, the link
 * entry table is searched.
 *
 * The flags the original leaves are rebuilt as a CMP (carry and overflow) plus a
 * value for N and Z, since the adapter can only set flags with SET_FLAGS_*. */

#define LINK_MODE_STATE            0x13u
#define LINK_DISPATCH_DIALOG       4u    /* start a dialog script */
#define LINK_DISPATCH_DONE         1u    /* nothing more to do */
#define LINK_RESULT_BIT_COPY       0x10u /* clear: copy link state to camera first */
#define LINK_RESULT_BIT_STOP       0x8u  /* set: stop without searching */
#define LINK_ENTRY_NOT_FOUND       0xFFFFFFFFu
#define LINK_ENTRY_FIELD_LIMIT     0x8003u


static LinkExit make_exit(u32 r0, u32 r1, u32 r2, u32 r3,
                          u32 cvA, u32 cvB, u32 nzValue) {
    LinkExit e;
    e.r0 = r0; e.r1 = r1; e.r2 = r2; e.r3 = r3;
    e.cvA = cvA; e.cvB = cvB; e.nzValue = nzValue;
    return e;
}

/* Exit right after CMP a, b: r1 = a, r2 = b. */
static LinkExit exit_after_cmp(u32 r0, u32 a, u32 b, u32 r3) {
    return make_exit(r0, a, b, r3, a, b, a - b);
}

/* CMP operands that produce the given carry and overflow flags. */
static u32 cv_operand_a(bool carry, bool overflow) {
    if (carry)
        return overflow ? 0x80000000u : 0u;
    return overflow ? 0x7FFFFFFFu : 0u;
}

static u32 cv_operand_b(bool carry, bool overflow) {
    if (carry)
        return overflow ? 1u : 0u;
    return overflow ? 0xFFFFFFFFu : 1u;
}

static LinkExit exit_with_cv(u32 r0, u32 r1, u32 r2, u32 r3,
                             bool carry, bool overflow, u32 nzValue) {
    return make_exit(r0, r1, r2, r3,
                     cv_operand_a(carry, overflow),
                     cv_operand_b(carry, overflow),
                     nzValue);
}

/* A value whose N and Z match the given flags. */
static u32 nz_value(bool zero, bool negative) {
    if (zero)
        return 0;
    return negative ? 0x80000000u : 1u;
}

/* Look up the link entry table for this object. */
static LinkExit search_link_entries(SubMenu *obj) {
    call_sub_81323B0_result_sub_812F494 found;
    LinkState *linkState; u32 unk, cursor, endAddr, mask, lastHalf;

    /* The original keeps the link state pointer in r6 for the table compare. */
    linkState = call_link_getELinkStateAddress_803E8F8_sub_812F494();
    unk = call_get_eLinkStateUnk38_sub_812F494();
    found = call_sub_81323B0_sub_812F494(unk, (uintptr_t)obj);

    if (found.r0 == LINK_ENTRY_NOT_FOUND)
        return make_exit(found.r0, LINK_ENTRY_NOT_FOUND, found.r2, found.r3,
                         found.r0, LINK_ENTRY_NOT_FOUND, 0);

    cursor = found.r0;
    endAddr = cursor + 0x10;
    mask = 8;
    lastHalf = 0;

    for (;;) {
        u32 entryWord = LD32(cursor + 4);
        u32 refWord = linkState->Unk_1c;
        u32 entryHalf, refHalf;

        if (entryWord != refWord)
            return exit_after_cmp(cursor, entryWord, refWord, mask);
        mask >>= 1;

        entryHalf = LD16(cursor + 2);
        refHalf = linkState->LinkModeId;
        if (entryHalf != refHalf)
            return exit_after_cmp(cursor, entryHalf, refHalf, mask);

        lastHalf = LD16(cursor + 0xA);
        if (lastHalf > LINK_ENTRY_FIELD_LIMIT)
            return exit_after_cmp(cursor, lastHalf, LINK_ENTRY_FIELD_LIMIT, mask);

        mask >>= 1;
        cursor += 0x10;
        if ((s32)cursor > (s32)endAddr)
            break;
    }

    /* Ran off the end of the table. */
    if (mask != 0)
        return make_exit(cursor, lastHalf, LINK_ENTRY_FIELD_LIMIT, mask,
                         cursor, endAddr, mask);

    obj->JumpOffset03 = 8;
    return make_exit(8, lastHalf, LINK_ENTRY_FIELD_LIMIT, 0,
                     cursor, endAddr, 8);
}

/* Mode dispatch and follow-up, with the entry registers as parameters. */
LinkExit dispatch_link_mode(SubMenu *obj, u32 in_r3, u32 in_r4, u32 in_r6,
                                   u32 in_r8, u32 in_r9, u32 in_r11, u32 in_r12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_812F494 d;
    call_camera_copyLinkStateToEnd_result_sub_812F494 cam;
    call_npc_startDialogScript_result_sub_812F494 npc;
    u32 status;

    obj->TextParam = LINK_MODE_STATE;
    d = call_link_dispatchModeHandler_803EAE4_sub_812F494(in_r3, in_r4, in_r6, in_r8,
                                              in_r9, in_r11, in_r12);
    status = d.r0;
    obj = d.r5;   /* r5 as the dispatcher left it */

    if (status == LINK_DISPATCH_DIALOG) {
        npc = call_npc_startDialogScript_sub_812F494(d.r4, obj);
        return exit_with_cv(npc.r0, npc.r1, npc.r2, npc.r3,
                            npc.c, npc.v, nz_value(npc.z, npc.n));
    }

    if (status == LINK_DISPATCH_DONE)
        return make_exit(d.r0, d.r1, d.r2, d.r3,
                         status, LINK_DISPATCH_DONE, status - LINK_DISPATCH_DONE);

    if ((status & LINK_RESULT_BIT_COPY) != 0) {
        if ((status & LINK_RESULT_BIT_STOP) != 0)
            return make_exit(status, LINK_RESULT_BIT_STOP, d.r2, d.r3,
                             status, LINK_DISPATCH_DONE, status & LINK_RESULT_BIT_STOP);
        return search_link_entries(obj);
    }

    /* Bit 4 clear: copy the link state into the camera record. */
    cam = call_camera_copyLinkStateToEnd_sub_812F494();
    ST16(cam.result + 0x8, obj->CursorBPrev);
    ST16(cam.result + 0xA, obj->ListRow & ~0x8000u);

    /* The original tests the status value it kept in r4 across the copy. */
    if ((status & LINK_RESULT_BIT_STOP) != 0)
        return exit_with_cv(cam.result, LINK_RESULT_BIT_STOP, 0x8000u, d.r3,
                            false, cam.v, status & LINK_RESULT_BIT_STOP);
    return search_link_entries(obj);
}

Next link_checkBothRecordsSetStep8_812F494(void) {
    LinkExit ex = dispatch_link_mode(G(SubMenu, R5), R3, R4, R6, R8, R9, R11, R12);
    R0 = ex.r0;
    R1 = ex.r1;
    R2 = ex.r2;
    R3 = ex.r3;
    SET_FLAGS_CMP(ex.cvA, ex.cvB);
    SET_FLAGS_NZ(ex.nzValue);
    RETURN_TO_CALLER();
}

/* ── submenu_linkCursorWaitFedc_812F530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_sub_812F530;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_812F530 call_menu_moveCursorUpDown_811FA22_sub_812F530(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_812F530){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F530;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F530 call_link_dispatchModeHandler_803EAE4_sub_812F530(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F530){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812F530;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812F530 call_camera_copyLinkStateToEnd_sub_812F530(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812F530){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F530(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F530(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F530;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F530 call_sub_81323B0_sub_812F530(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F530){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812F530;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812F530 call_e_compareLinkStates_sub_812F530(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812F530){ R0, R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_camera_beginLinkPan_result;
/* register form: generated wrapper: camera_beginLinkPan has no typed C interface yet */
static inline call_camera_beginLinkPan_result call_camera_beginLinkPan(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(camera_beginLinkPan);
    return (call_camera_beginLinkPan_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812F530;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812F530 call_sub_803DD60_sub_812F530(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812F530){ R0, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_812F530;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812F530 call_PlaySoundEffect_sub_812F530(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812F530){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_812F530;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812F530 call_SetScreenFade_sub_812F530(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812F530){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812F530;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812F530 call_IsScreenFadeActive_sub_812F530(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812F530){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_812F530(void) {
    reset_entity_records();
}

void load_records_and_init_emotions(void);
/* generated wrapper: scene_loadRecordsAndInitEmotions_81301DC calls its typed function load_records_and_init_emotions directly (C values, no guest registers) */
static inline void call_scene_loadRecordsAndInitEmotions_81301DC(void) {
    load_records_and_init_emotions();
}

void render_folder_name_gfx(void);
/* generated wrapper: scene_renderFolderNameGfx_8130208 calls its typed function render_folder_name_gfx directly (C values, no guest registers) */
static inline void call_scene_renderFolderNameGfx_8130208(void) {
    render_folder_name_gfx();
}

choice_oam_regs queue_choice_oam(u32 r4, u32 r5, u32 r6, u32 r7);
/* generated wrapper: object_queueChoiceOam calls its typed function queue_choice_oam directly (C values, no guest registers) */
static inline void call_object_queueChoiceOam_sub_812F530(void) {
    queue_choice_oam(0, 0, 0, 0);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool v; } call_t4_drawPlayerBox_result_sub_812F530;
/* register form: generated wrapper: t4_drawPlayerBox has no typed C interface yet */
static inline call_t4_drawPlayerBox_result_sub_812F530 call_t4_drawPlayerBox_sub_812F530(void) {
    GUEST_CALL(t4_drawPlayerBox);
    return (call_t4_drawPlayerBox_result_sub_812F530){ R1, R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

void draw_folder_screen(void);
/* generated wrapper: battle_drawFolderScreen calls its typed function draw_folder_screen directly (C values, no guest registers) */
static inline void call_battle_drawFolderScreen(void) {
    draw_folder_screen();
}

void load_scene_background(void);
/* generated wrapper: t4_loadSceneBackground calls its typed function load_scene_background directly (C values, no guest registers) */
static inline void call_t4_loadSceneBackground(void) {
    load_scene_background();
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F530;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F530 call_npc_startDialogScript_sub_812F530(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F530){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_RECORD_SIZE_sub_812F530 = 0x10,
    LINK_EXIT_MARKER = 0xFEDC,
    LINK_SKIP_COPY = 0x10,
    LINK_WAIT = 8
};

/* register form: Early exits expose different subsets of the comparison
 * operands and flags. Other exits retain the last callee's registers and
 * flags, including carry and overflow across flag-setting moves. */
static u32 update_link_folder_menu(SubMenu *menu, u32 context6, u32 context7,
                                   u32 context8, u32 context9,
                                   u32 context11, u32 context12) {
    ST8((u32)(uintptr_t)menu + 0x10, 0x13);

    Joypad *joypad = G(Joypad, LD32(A_eToolkit + oToolkit_JoypadPtr));
    u16 pressed = LD16((u32)(uintptr_t)joypad + oJoypad_Pressed);
    u8 selection = LD8((u32)(uintptr_t)menu + 0x14);
    call_menu_moveCursorUpDown_811FA22_result_sub_812F530 cursor =
        call_menu_moveCursorUpDown_811FA22_sub_812F530(pressed, 7, 1, selection,
                                           selection, (u32)(uintptr_t)menu, context6, context7);

    if (cursor.r0 != selection)
        ST8((u32)(uintptr_t)menu + 0x14, cursor.r0);

    call_link_dispatchModeHandler_803EAE4_result_sub_812F530 link =
        call_link_dispatchModeHandler_803EAE4_sub_812F530(cursor.r3, selection, context6,
                                              context8, context9,
                                              context11, context12);
    u32 status = link.r0;

    if (status == 4)
        return call_npc_startDialogScript_sub_812F530(selection, menu).r0;

    if (status == 1) {
        SET_FLAGS_CMP(status, 1);
        return status;
    }

    /* Publish the local selection data unless the link handler blocks it. */
    u32 outgoing = status;
    SET_FLAGS_ADD(status, 0);
    if (!(status & LINK_SKIP_COPY)) {
        outgoing = call_camera_copyLinkStateToEnd_sub_812F530().r0;
        ST16(outgoing + 8, LD16((u32)(uintptr_t)menu + 0x26));
        ST16(outgoing + 0xA, LD16((u32)(uintptr_t)menu + 0x2A));
    }

    if (status & LINK_WAIT) {
        R1 = LINK_WAIT;
        SET_FLAGS_NZ(status & LINK_WAIT);
        return outgoing;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812F530();
    u32 linkData = call_get_eLinkStateUnk38_sub_812F530();
    u32 records = call_sub_81323B0_sub_812F530(linkData, (u32)(uintptr_t)menu).r0;

    if (records == 0xFFFFFFFFu) {
        R1 = 0xFFFFFFFFu;
        SET_FLAGS_CMP(records, 0xFFFFFFFFu);
        return records;
    }

    /* Both players' records must match the current link state. */
    u32 lastRecord = records + LINK_RECORD_SIZE_sub_812F530;
    u32 record = records;
    u32 remainingChecks = 8;
    do {
        u32 actual = LD32(record + 4);
        u32 expected = LD32((u32)(uintptr_t)linkState + 0x1C);
        if (actual != expected) {
            R1 = actual;
            R2 = expected;
            R3 = remainingChecks;
            SET_FLAGS_CMP(actual, expected);
            return record;
        }
        remainingChecks >>= 1;

        actual = LD16(record + 2);
        expected = LD16((u32)(uintptr_t)linkState + 0xA);
        if (actual != expected) {
            R1 = actual;
            R2 = expected;
            R3 = remainingChecks;
            SET_FLAGS_CMP(actual, expected);
            return record;
        }
        remainingChecks >>= 1;
        record += LINK_RECORD_SIZE_sub_812F530;
    } while ((s32)record <= (s32)lastRecord);

    R2 = LD16((u32)(uintptr_t)linkState + 0xA);
    if (call_e_compareLinkStates_sub_812F530(records).r0 == 4)
        return call_camera_beginLinkPan(menu).r0;

    u32 player = call_sub_803DD60_sub_812F530().r0;
    u32 playerRecord = player ? lastRecord : records;
    u16 marker = LD16(playerRecord + 0xA);
    R2 = LINK_EXIT_MARKER;

    if (marker != LINK_EXIT_MARKER) {
        R1 = marker;
        SET_FLAGS_CMP(marker, LINK_EXIT_MARKER);
        return player;
    }

    /* Start the exit fade once, then wait for it to finish. */
    if (!LD8((u32)(uintptr_t)menu + 3)) {
        call_PlaySoundEffect_sub_812F530(SOUND_EXIT_SUBMENU, LINK_EXIT_MARKER);
        call_SetScreenFade_sub_812F530(0xC, 0x10);
        ST8((u32)(uintptr_t)menu + 3, 1);
        SET_FLAGS_NZ(1);
        return 1;
    }

    call_IsScreenFadeActive_result_sub_812F530 fade = call_IsScreenFadeActive_sub_812F530();
    if (fade.z)
        return fade.r0;

    /* Rebuild the folder screen and advance the menu state. */
    call_SetScreenFade_sub_812F530(8, 0x10);
    call_battle_resetEStructRecords_8046664_sub_812F530();
    call_scene_loadRecordsAndInitEmotions_81301DC();
    call_scene_renderFolderNameGfx_8130208();
    call_object_queueChoiceOam_sub_812F530();
    call_t4_drawPlayerBox_sub_812F530();
    call_battle_drawFolderScreen();
    call_t4_loadSceneBackground();
    ST8((u32)(uintptr_t)menu + 2, 4);
    SET_FLAGS_NZ(4);
    return 4;
}

Next submenu_linkCursorWaitFedc_812F530(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = update_link_folder_menu(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── link_chooseOfTwoAndSync_812F628 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_812F628(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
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

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812F628;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812F628 call_camera_copyLinkStateToEnd_sub_812F628(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812F628){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F628(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F628(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_slot_type_slot *r0; u32 r2, r3, r6; } call_sub_81323B0_result_sub_812F628;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F628 call_sub_81323B0_sub_812F628(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F628){ G(Rec_slot_type_slot, R0), R2, R3, R6 };
}

typedef struct { u32 r0, r1, r3, r5; } call_sub_81324A8_result_sub_812F628;
/* register form: generated wrapper: link_getEntryPairCode_81324A8 has no typed C interface yet */
static inline call_sub_81324A8_result_sub_812F628 call_sub_81324A8_sub_812F628(u32 r0) {
    R0 = r0;
    GUEST_CALL(link_getEntryPairCode_81324A8);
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
/* register form: generated wrapper: sprite_startAnimationNoShadow_811A940 has no typed C interface yet */
static inline call_sub_811A940_result_sub_812F628 call_sub_811A940_sub_812F628(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_startAnimationNoShadow_811A940);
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
static inline call_npc_startDialogScript_result call_npc_startDialogScript(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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
static LinkMenuInputRegs handle_menu_input(u32 r2, u32 r3, u32 r4, SubMenu *state, u32 r6, u32 r7) {
    LinkMenuInputRegs regs = { r3, r4, r6 };

    state->TextParam = 0x16;

    if (state->JumpOffset03 != 0) {
        /* B backs out of the current step */
        if (!call_IsButtonPressed_sub_812F628(JOYPAD_B)) {
            state->CursorBPrev = 0;
            call_PlaySoundEffect_result_sub_812F628 sound = call_PlaySoundEffect_sub_812F628(SOUND_EXIT_SUBMENU, r2);
            regs.r3 = sound.r3;
            regs.r4 = sound.r4;
            regs.r6 = sound.r6;
        }
        return regs;
    }

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    u32 cursor = state->ByteTimer;
    call_menu_moveCursorLeftRight_811FA0C_result_sub_812F628 move =
        call_menu_moveCursorLeftRight_811FA0C_sub_812F628(pressed, 2, 1, cursor, cursor, (uintptr_t)state, r6, r7);
    regs.r3 = move.r3;
    regs.r4 = move.r4;
    regs.r6 = move.r6;
    r2 = move.r2;

    if (move.r4 != move.r0) {
        state->ByteTimer = move.r0;
        return regs;
    }

    if (!call_IsButtonPressed_sub_812F628(JOYPAD_B)) {
        /* B jumps to the second option and confirms it */
        state->ByteTimer = 1;
        call_PlaySoundEffect_result_sub_812F628 sound = call_PlaySoundEffect_sub_812F628(SOUND_EXIT_SUBMENU, r2);
        r2 = sound.r2;
        regs.r3 = sound.r3;
        regs.r4 = sound.r4;
        regs.r6 = sound.r6;
    } else if (call_IsButtonPressed_sub_812F628(JOYPAD_A)) {
        return regs;
    }

    /* confirm the selected option */
    u32 choice = 4;
    if (state->ByteTimer != 0)
        choice = 8;
    state->CursorBPrev = choice;

    u32 soundId = 0x81;
    if (state->CursorBPrev != 4)
        soundId = 0x83;
    call_PlaySoundEffect_result_sub_812F628 sound = call_PlaySoundEffect_sub_812F628(soundId, r2);
    regs.r3 = sound.r3;
    regs.r4 = sound.r4;
    regs.r6 = sound.r6;
    return regs;
}

/* Both sides' choices are in: act on the agreed outcome.
 * r2 is the 0xFEDB left over from the entry check. */
static LinkMenuResult apply_link_outcome(u32 found, SubMenu *state, u32 r2) {
    call_sub_81324A8_result_sub_812F628 outcome = call_sub_81324A8_sub_812F628(found);
    u32 mode = outcome.r0;

    if (mode == 8 || mode == 2) {
        /* fade out and leave the menu */
        call_SetScreenFade_result_sub_812F628 fade = call_SetScreenFade_sub_812F628(0xC, 0x10);
        state->JumpOffset02 = 0x14;
        state->JumpOffset03 = 0;
        state->PetSlot = 0;
        call_camera_copyLinkStateToEnd_result_sub_812F628 camera = call_camera_copyLinkStateToEnd_sub_812F628();
        state->CursorBPrev = 0;
        ST16(camera.result + 8, 0);
        state->ListRow = 0xFEDC;
        ST16(camera.result + 0xA, 0xFEDC);
        return make_result(camera.result, 0xFEDC, fade.r2, fade.r3, 0, camera.c, camera.v);
    }

    if ((s32)mode <= 2) {
        state->JumpOffset02 = 8;
        state->JumpOffset03 = 0xC;
        call_camera_copyLinkStateToEnd_result_sub_812F628 camera = call_camera_copyLinkStateToEnd_sub_812F628();
        ST16(camera.result + 8, 4);
        state->CursorBPrev = 4;
        ST16(camera.result + 0xA, state->ListRow);
        call_e_setEntryValue0CWrap(0x80, 1);
        call_e_spawnStructsFromTable_result spawn = call_e_spawnStructsFromTable();
        return callee_result(spawn.r0, spawn.r1, spawn.r2, outcome.r3,
                             spawn.z, spawn.n, spawn.c, spawn.v);
    }

    if (mode == 0xFF) {
        if (state->JumpOffset03 == 4) {
            state->JumpOffset03 = 0;
            call_sub_811A940_result_sub_812F628 anim = call_sub_811A940_sub_812F628(0, 6);
            return callee_result(anim.r0, anim.r1, anim.r2, anim.r3,
                                 anim.z, anim.n, anim.c, anim.v);
        }
        call_battle_applyObjOamAttrByIndex_result_sub_812F628 oam =
            call_battle_applyObjOamAttrByIndex_sub_812F628(state->ByteTimer, 6);
        return callee_result(oam.r0, oam.r1, oam.r2, oam.r3, oam.z, oam.n, oam.c, oam.v);
    }

    if (mode == 3) {
        call_sub_811A940_result_sub_812F628 anim = call_sub_811A940_sub_812F628(1, 6);
        state->JumpOffset03 = 4;
        return make_result(4, anim.r1, anim.r2, anim.r3, 4, anim.c, anim.v);
    }

    if (mode == 4) {
        call_sub_811A940_result_sub_812F628 anim = call_sub_811A940_sub_812F628(1, 6);
        state->JumpOffset02 = 0x18;
        state->PetSlot = 0;
        state->PieceXOrCount = 0x3C;
        return make_result(0x3C, anim.r1, anim.r2, anim.r3, 0x3C, anim.c, anim.v);
    }

    return compare_result(mode, outcome.r1, r2, outcome.r3, mode, 4);
}

/* One frame of the link menu: read input, run the link mode handler, react to its status */
static LinkMenuResult run_link_menu(u32 r2, u32 r3, u32 r4, SubMenu *state, u32 r6, u32 r7,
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
        ST16(camera.result + 8, state->CursorBPrev);
        ST16(camera.result + 0xA, 0xFEDB);
        r0 = camera.result;
        carry = camera.c;
        overflow = camera.v;
    }
    if (status & 8)
        return make_result(r0, 8, link.r2, link.r3, status & 8, carry, overflow);

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812F628();
    u32 key = call_get_eLinkStateUnk38_sub_812F628();
    call_sub_81323B0_result_sub_812F628 search = call_sub_81323B0_sub_812F628(key, (uintptr_t)state);
    Rec_slot_type_slot *found = search.r0;
    if (found == 0xFFFFFFFF)
        return compare_result((uintptr_t)found, 0xFFFFFFFF, search.r2, search.r3, (uintptr_t)found, 0xFFFFFFFF);

    /* both 0x10-byte entries must match this frame and still be unset */
    u32 entry = (uintptr_t)found;
    u32 lastEntry = (uintptr_t)found + 0x10;
    u32 pending = 8;
    u32 value;
    do {
        u32 frame = LD32(entry + 4);
        u32 ourFrame = linkState->Unk_1c;
        if (frame != ourFrame)
            return compare_result(entry, frame, ourFrame, pending, frame, ourFrame);
        pending >>= 1;

        u32 id = LD16(entry + 2);
        u32 ourId = linkState->LinkModeId;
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

    return apply_link_outcome((uintptr_t)found, state, 0xFEDB);
}

Next link_chooseOfTwoAndSync_812F628(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    LinkMenuResult out = run_link_menu(R2, R3, r4, G(SubMenu, r5), r6, r7, R8, R9, R11, R12);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    SET_FLAGS_ADD(out.addLhs, out.addRhs);
    SET_FLAGS_NZ(out.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsFed8ThenRunScript41_812F7C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F7C8;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F7C8 call_link_dispatchModeHandler_803EAE4_sub_812F7C8(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F7C8){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812F7C8;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812F7C8 call_camera_copyLinkStateToEnd_sub_812F7C8(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812F7C8){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F7C8(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F7C8(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F7C8;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F7C8 call_sub_81323B0_sub_812F7C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F7C8){ R0, R2, R3, R6 };
}

typedef struct { u32 r4, r5; } call_battle_packChipEntryRecord_result;
/* register form: generated wrapper: battle_packChipEntryRecord has no typed C interface yet */
static inline call_battle_packChipEntryRecord_result call_battle_packChipEntryRecord(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_packChipEntryRecord);
    return (call_battle_packChipEntryRecord_result){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F7C8;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F7C8 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812F7C8(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F7C8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F7C8;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F7C8 call_npc_startDialogScript_sub_812F7C8(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F7C8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define LINK_MODE_RECORD_UNUSED 0xFFFFFFFF
#define LINK_RECORD_SIZE_sub_812F7C8        0x10
#define LINK_RECORD_MAGIC       0xFED8

/* Final registers and flags. Negative/Zero come from zeroSignValue; Carry/Overflow
 * are those of the addition cvLhs + cvRhs. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 zeroSignValue;
    u32 cvLhs, cvRhs;
} LinkStepResult_sub_812F7C8;

/* Pick an addition that produces the wanted carry and overflow flags. */
static void set_result_cv(LinkStepResult_sub_812F7C8 *res, bool carry, bool overflow) {
    if (carry && overflow) {
        res->cvLhs = 0x80000000;
        res->cvRhs = 0x80000000;
    } else if (carry) {
        res->cvLhs = 0xFFFFFFFF;
        res->cvRhs = 1;
    } else if (overflow) {
        res->cvLhs = 0x7FFFFFFF;
        res->cvRhs = 1;
    } else {
        res->cvLhs = 0;
        res->cvRhs = 0;
    }
}

/* Flags as left by comparing lhs with rhs. */
static void set_result_compare(LinkStepResult_sub_812F7C8 *res, u32 lhs, u32 rhs) {
    u32 diff = lhs - rhs;

    res->zeroSignValue = diff;
    set_result_cv(res, lhs >= rhs, (((lhs ^ rhs) & (lhs ^ diff)) >> 31) != 0);
}

/* Flags as returned by a callee. */
static void set_result_flags_sub_812F7C8(LinkStepResult_sub_812F7C8 *res, bool zero, bool negative,
                             bool carry, bool overflow) {
    res->zeroSignValue = negative ? 0x80000000 : (zero ? 0 : 1);
    set_result_cv(res, carry, overflow);
}

/* One step of a link sequence: run the link mode handler, then react to its status.
 * When both link records match the local link state, pack the chip entry and start
 * the text script. */
static LinkStepResult_sub_812F7C8 run_link_record_step(u32 r3, u32 r4, SubMenu *object, u32 r6,
                                           u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkStepResult_sub_812F7C8 res;

    object->TextParam = 0x16;
    call_link_dispatchModeHandler_803EAE4_result_sub_812F7C8 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812F7C8(r3, r4, r6, r8, r9, r11, r12);
    u32 status = mode.r0;

    if (status == 4) {
        call_npc_startDialogScript_result_sub_812F7C8 dialog = call_npc_startDialogScript_sub_812F7C8(mode.r4, mode.r5);
        res.r0 = dialog.r0;
        res.r1 = dialog.r1;
        res.r2 = dialog.r2;
        res.r3 = dialog.r3;
        set_result_flags_sub_812F7C8(&res, dialog.z, dialog.n, dialog.c, dialog.v);
        return res;
    }

    res.r0 = status;
    res.r1 = mode.r1;
    res.r2 = mode.r2;
    res.r3 = mode.r3;
    set_result_compare(&res, status, 1);
    if (status == 1)
        return res;

    /* keeping a copy of the status clears carry and overflow */
    set_result_cv(&res, false, false);

    /* status bit 0x10 clear: copy the link state to the camera */
    if ((status & 0x10) == 0) {
        call_camera_copyLinkStateToEnd_result_sub_812F7C8 camera = call_camera_copyLinkStateToEnd_sub_812F7C8();
        ST16(camera.result + 8, object->CursorBPrev);
        ST16(camera.result + 0xA, LINK_RECORD_MAGIC);
        res.r0 = camera.result;
        set_result_cv(&res, camera.c, camera.v);
    }

    /* status bit 8 set: nothing more to do this frame */
    if (status & 8) {
        res.r1 = 8;
        res.zeroSignValue = status & 8;
        return res;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812F7C8();
    call_sub_81323B0_result_sub_812F7C8 lookup = call_sub_81323B0_sub_812F7C8(call_get_eLinkStateUnk38_sub_812F7C8(), (uintptr_t)object);
    u32 record = lookup.r0;

    res.r0 = record;
    res.r1 = LINK_MODE_RECORD_UNUSED;
    res.r2 = lookup.r2;
    res.r3 = lookup.r3;
    set_result_compare(&res, record, LINK_MODE_RECORD_UNUSED);
    if (record == LINK_MODE_RECORD_UNUSED)
        return res;

    /* check two consecutive records against the local link state */
    u32 lastRecord = record + LINK_RECORD_SIZE_sub_812F7C8;
    res.r3 = 8;
    do {
        res.r1 = LD32(res.r0 + 4);
        res.r2 = linkState->Unk_1c;
        if (res.r1 != res.r2) {
            set_result_compare(&res, res.r1, res.r2);
            return res;
        }
        res.r3 >>= 1;

        res.r1 = LD16(res.r0 + 2);
        res.r2 = linkState->LinkModeId;
        if (res.r1 != res.r2) {
            set_result_compare(&res, res.r1, res.r2);
            return res;
        }

        res.r1 = LD16(res.r0 + 0xA);
        res.r2 = LINK_RECORD_MAGIC;
        if (res.r1 != res.r2) {
            set_result_compare(&res, res.r1, res.r2);
            return res;
        }
        res.r3 >>= 1;
        res.r0 += LINK_RECORD_SIZE_sub_812F7C8;
    } while ((s32)res.r0 <= (s32)lastRecord);

    set_result_compare(&res, res.r0, lastRecord);
    if (res.r3 != 0) {
        res.zeroSignValue = res.r3;
        return res;
    }

    call_battle_packChipEntryRecord_result packed = call_battle_packChipEntryRecord((uintptr_t)object);
    object->JumpOffset02 = 0x34;
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812F7C8 chat =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812F7C8(0x41, packed.r4, packed.r5);
    res.r0 = chat.r0;
    res.r1 = chat.r1;
    res.r2 = chat.r2;
    res.r3 = chat.r3;
    set_result_flags_sub_812F7C8(&res, chat.z, chat.n, chat.c, chat.v);
    return res;
}

/* link_checkRecordsFed8ThenRunScript41_812F7C8(r3, r4, r5 = object, r6, r8, r9, r11, r12) -> r0-r3 and flags; r4-r7 preserved */
Next link_checkRecordsFed8ThenRunScript41_812F7C8(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    LinkStepResult_sub_812F7C8 res = run_link_record_step(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    SET_FLAGS_ADD(res.cvLhs, res.cvRhs);
    SET_FLAGS_NZ(res.zeroSignValue);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── link_waitBothRecordsThenAdvancePuzzle_812F858 ── */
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

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812F858;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812F858 call_camera_copyLinkStateToEnd_sub_812F858(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812F858){ result, false, false };
}

u32 write_sprite_fields(Rec_write_sprite_fields_dst *dst, SubMenu *obj);
/* generated wrapper: writeTableHalfwordOrZero_81306F0 calls its typed function write_sprite_fields directly (C values, no guest registers) */
static inline u32 call_sub_81306F0(u32 dst, u32 obj) {
    return write_sprite_fields(G(Rec_write_sprite_fields_dst, dst), G(SubMenu, obj));
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812F858(void) {
    LinkState *result = eLinkState_address();
    return result;
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F858(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_npc_verify_code_entry_entry *r0; u32 r2, r3, r6; } call_sub_81323B0_result_sub_812F858;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F858 call_sub_81323B0_sub_812F858(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;      /* handed back when the second record is not valid */
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F858){ G(Rec_npc_verify_code_entry_entry, R0), R2, R3, R6 };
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
static inline call_npc_startDialogScript_result_sub_812F858 call_npc_startDialogScript_sub_812F858(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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
static PuzzleStepResult step_link_code_puzzle(u32 r3, u32 r4, SubMenu *object, u32 r6,
                                              u32 r8, u32 r9, u32 r11, u32 r12) {
    object->TextParam = 0x16;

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
        status = copy.result;
        carried.c = copy.c;
        carried.v = copy.v;
    }
    if (mode & LINK_MODE_BIT_SKIP_PUZZLE) {
        carried.n = false;
        carried.z = false;
        return puzzle_result(status, LINK_MODE_BIT_SKIP_PUZZLE, handler.r2, handler.r3, carried);
    }

    u32 table_position = call_sub_81306F0(status, (uintptr_t)object);
    LinkState *link_state = call_link_getELinkStateAddress_803E8F8_sub_812F858();
    u32 puzzle_id = call_get_eLinkStateUnk38_sub_812F858();
    call_sub_81323B0_result_sub_812F858 lookup = call_sub_81323B0_sub_812F858(puzzle_id, table_position, (uintptr_t)object);

    Rec_npc_verify_code_entry_entry *first_entry = lookup.r0;
    if (first_entry == NO_PUZZLE_ENTRY)
        return puzzle_result((uintptr_t)first_entry, NO_PUZZLE_ENTRY, lookup.r2, lookup.r3,
                             compare_flags((uintptr_t)first_entry, NO_PUZZLE_ENTRY));

    /* Both entries must match the link state and the object's progress. */
    u32 entry = (uintptr_t)first_entry;
    u32 checks_left = 8;
    u32 actual = 0;
    u32 expected = 0;
    for (int i = 0; i < PUZZLE_ENTRY_COUNT; i++) {
        actual = LD32(entry + 4);
        expected = link_state->Unk_1c;
        if (actual != expected)
            return puzzle_result(entry, actual, expected, checks_left,
                                 compare_flags(actual, expected));
        checks_left >>= 1;

        actual = LD16(entry + 2);
        expected = link_state->LinkModeId;
        if (actual != expected)
            return puzzle_result(entry, actual, expected, checks_left,
                                 compare_flags(actual, expected));

        actual = LD16(entry + 0xA);
        expected = 0xFED9 + object->ListTop;
        if (actual != expected)
            return puzzle_result(entry, actual, expected, checks_left,
                                 compare_flags(actual, expected));
        checks_left >>= 1;

        entry += PUZZLE_ENTRY_SIZE;
    }

    /* Solved: advance the script position and the puzzle progress. */
    object->TransferPosition = object->TransferPosition + 2;
    u32 progress = object->ListTop;
    object->ListTop = progress + 1;

    set_verify_passthrough(actual, expected, checks_left, progress);
    call_npc_verifyCodePuzzleEntry_result verify =
        call_npc_verifyCodePuzzleEntry((uintptr_t)first_entry, (uintptr_t)object);
    PuzzleFlags flags = { verify.n, verify.z, verify.c, verify.v };
    return puzzle_result(verify.r0, verify.r1, verify.r2, verify.r3, flags);
}

Next link_waitBothRecordsThenAdvancePuzzle_812F858(void) {
    PuzzleStepResult result = step_link_code_puzzle(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── dispatchByByte3Offset_812F904 ── */
/* Calls one entry of the battle sub-state handler table at off_812F918.
 * The entry is selected by the byte at offset 3 of the object in r5.
 * The table base is A_off_812F918 and each entry is a 32-bit code address. */

/* Register form: the handler reads r1 (the selected index) on entry, and the
 * call must go through a code address, so the call is made with GUEST_CALL_ADDR. */
static void call_substate_handler(u32 handler_addr, u32 index) {
    GUEST_CALL_ADDR(handler_addr);
}

static void dispatch_battle_substate(Rec_dispatch_battle_substate_object *object) {
    u32 index = object->unk_03;                    /* sub-state index stored in the object */
    u32 handler_addr = off_812F918[index / sizeof(*off_812F918)]; /* table entry for that index */
    call_substate_handler(handler_addr, index);
}

/* dispatchByByte3Offset_812F904: r5 = battle object. The handler's results and flags are left in place. */
Next dispatchByByte3Offset_812F904(void) {
    dispatch_battle_substate(G(Rec_dispatch_battle_substate_object, R5));
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsAndOpenFolderScreen_812F920 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812F920;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812F920 call_link_dispatchModeHandler_803EAE4_sub_812F920(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812F920){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 *copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result_sub_812F920;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result_sub_812F920 call_camera_copyLinkStateToEnd_sub_812F920(void) {
    u32 result = (u32)(uintptr_t)copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result_sub_812F920){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812F920(void) {
    return (u32)(uintptr_t)eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812F920(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812F920;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812F920 call_sub_81323B0_sub_812F920(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812F920){ R0, R2, R3, R6 };
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60(void) {
    return check_mode_or_link_state().is_set;
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; u32 value2; bool z; bool n; bool c; bool v; } call_IsScreenFadeActive_result;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result){ result, 1, 0, (u32)result == (u32)1, (s32)((u32)result - (u32)1) < 0, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_812F920(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

void load_records_and_init_emotions(void);
/* generated wrapper: scene_loadRecordsAndInitEmotions_81301DC calls its typed function load_records_and_init_emotions directly (C values, no guest registers) */
static inline void call_scene_loadRecordsAndInitEmotions_81301DC_sub_812F920(void) {
    load_records_and_init_emotions();
}

void render_folder_name_gfx(void);
/* generated wrapper: scene_renderFolderNameGfx_8130208 calls its typed function render_folder_name_gfx directly (C values, no guest registers) */
static inline void call_scene_renderFolderNameGfx_8130208_sub_812F920(void) {
    render_folder_name_gfx();
}

void queue_static_sprite_strip(void);
/* generated wrapper: sprite_queueStaticOamBatch8 calls its typed function queue_static_sprite_strip directly (C values, no guest registers) */
static inline void call_sprite_queueStaticOamBatch8(void) {
    queue_static_sprite_strip();
}

typedef struct { u32 r5, r7; } call_t4_refreshChipPackBuffer_result;
/* register form: generated wrapper: t4_refreshChipPackBuffer has no typed C interface yet */
static inline call_t4_refreshChipPackBuffer_result call_t4_refreshChipPackBuffer(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(t4_refreshChipPackBuffer);
    return (call_t4_refreshChipPackBuffer_result){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_battle_drawFolderScreen_result;
/* register form: generated wrapper: battle_drawFolderScreen has no typed C interface yet */
static inline call_battle_drawFolderScreen_result call_battle_drawFolderScreen_sub_812F920(void) {
    GUEST_CALL(battle_drawFolderScreen);
    return (call_battle_drawFolderScreen_result){ R5, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t4_loadSceneBackground_result;
/* register form: generated wrapper: t4_loadSceneBackground has no typed C interface yet */
static inline call_t4_loadSceneBackground_result call_t4_loadSceneBackground_sub_812F920(void) {
    GUEST_CALL(t4_loadSceneBackground);
    return (call_t4_loadSceneBackground_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_e_compareLinkStates_result_sub_812F920;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812F920 call_e_compareLinkStates_sub_812F920(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812F920){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812F920;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812F920 call_npc_startDialogScript_sub_812F920(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812F920){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 value;
    u32 field;
    u32 expected;
    u32 remaining;
    u32 compareLeft;
    u32 compareRight;
    u32 flagValue;
} LinkSceneResult;

/* Keep the comparison operands so the caller sees the same condition flags. */
static LinkSceneResult link_scene_comparison(u32 value, u32 field,
                                             u32 expected, u32 remaining,
                                             u32 left, u32 right) {
    return (LinkSceneResult){
        value, field, expected, remaining, left, right, left - right
    };
}

/* Reproduce a callee's carry and overflow while retaining its N/Z result. */
static LinkSceneResult link_scene_flags(u32 value, u32 field, u32 expected,
                                        u32 remaining, bool negative, bool zero,
                                        bool carry, bool overflow) {
    u32 left = carry ? 0x80000000u : 0;
    u32 right = overflow ? (carry ? 1u : 0x80000000u)
                         : (carry ? 0u : 1u);
    u32 flagValue = zero ? 0u : (negative ? 0x80000000u : 1u);

    return (LinkSceneResult){
        value, field, expected, remaining, left, right, flagValue
    };
}

static LinkSceneResult update_link_folder_scene(u32 modeArg, u32 context,
                                                u32 scene, u32 linkArg,
                                                u32 arg8, u32 arg9,
                                                u32 arg11, u32 arg12) {
    enum {
        RECORD_SIZE = 0x10,
        UNSET_MARKER = 0xFEDB,
        FOLDER_MARKER = 0xFEDC
    };

    ST8(scene + 0x10, 0x13);
    call_link_dispatchModeHandler_803EAE4_result_sub_812F920 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812F920(
            modeArg, context, linkArg, arg8, arg9, arg11, arg12);
    u32 status = dispatch.r0;

    if (status == 4) {
        call_npc_startDialogScript_result_sub_812F920 dialog =
            call_npc_startDialogScript_sub_812F920(context, scene);
        return link_scene_flags(dialog.r0, dialog.r1, dialog.r2, dialog.r3,
                                dialog.n, dialog.z, dialog.c, dialog.v);
    }

    if (status == 1)
        return link_scene_comparison(status, dispatch.r1, dispatch.r2,
                                     dispatch.r3, status, 1);

    /* Publish this player's selection and link marker unless updates are paused. */
    if (!(status & 0x10)) {
        call_camera_copyLinkStateToEnd_result_sub_812F920 outgoing =
            call_camera_copyLinkStateToEnd_sub_812F920();
        ST16(outgoing.result + 8, LD16(scene + 0x26));
        ST16(outgoing.result + 0xA, LD16(scene + 0x2A));

        if (status & 8)
            return link_scene_flags(outgoing.result, 8, dispatch.r2, dispatch.r3,
                                    false, false, outgoing.c, outgoing.v);
    } else if (status & 8) {
        return link_scene_flags(status, 8, dispatch.r2, dispatch.r3,
                                false, false, false, false);
    }

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812F920();
    u32 linkKey = call_get_eLinkStateUnk38_sub_812F920();
    call_sub_81323B0_result_sub_812F920 lookup = call_sub_81323B0_sub_812F920(linkKey, scene);
    u32 records = lookup.r0;

    if (records == 0xFFFFFFFFu)
        return link_scene_comparison(records, 0xFFFFFFFFu, lookup.r2,
                                     lookup.r3, records, 0xFFFFFFFFu);

    /* Both players' records must match the current link session. */
    u32 remaining = 8;
    u32 second = records + RECORD_SIZE;
    u32 record = records;
    do {
        u32 field = LD32(record + 4);
        u32 expected = LD32(linkState + 0x1C);
        if (field != expected)
            return link_scene_comparison(record, field, expected, remaining,
                                         field, expected);
        remaining >>= 1;

        field = LD16(record + 2);
        expected = LD16(linkState + 0xA);
        if (field != expected)
            return link_scene_comparison(record, field, expected, remaining,
                                         field, expected);
        remaining >>= 1;

        record += RECORD_SIZE;
    } while ((s32)record <= (s32)second);

    if (LD16(records + 0xA) == UNSET_MARKER &&
        LD16(second + 0xA) == UNSET_MARKER) {
        call_e_compareLinkStates_result_sub_812F920 match =
            call_e_compareLinkStates_sub_812F920(records);

        if (match.r0 != 4)
            return link_scene_comparison(match.r0, match.r1, UNSET_MARKER,
                                         match.r3, match.r0, 4);

        /* Advance the scene and start the 60-frame timer. */
        ST8(scene + 2, 0x18);
        ST8(scene + 0x14, 0);
        ST16(scene + 0x28, 60);
        return (LinkSceneResult){
            60, match.r1, UNSET_MARKER, match.r3, 4, 4, 60
        };
    }

    u32 player = call_sub_803DD60();
    u32 selected = player ? second : records;
    u32 marker = LD16(selected + 0xA);
    if (marker != FOLDER_MARKER)
        return link_scene_comparison(player, marker, FOLDER_MARKER, remaining,
                                     marker, FOLDER_MARKER);

    call_IsScreenFadeActive_result fade = call_IsScreenFadeActive();
    if (fade.z)
        return link_scene_flags(fade.result, fade.value, FOLDER_MARKER, fade.value2,
                                fade.n, fade.z, fade.c, fade.v);

    /* Rebuild the folder screen during the fade. */
    call_SetScreenFade_sub_812F920(8, 0x10);
    ST8(scene + 3, 4);
    call_battle_resetEStructRecords_8046664();
    call_scene_loadRecordsAndInitEmotions_81301DC_sub_812F920();
    call_scene_renderFolderNameGfx_8130208_sub_812F920();
    call_sprite_queueStaticOamBatch8();
    call_t4_refreshChipPackBuffer(selected, scene, linkState);
    call_battle_drawFolderScreen_sub_812F920();
    call_t4_loadSceneBackground_result background =
        call_t4_loadSceneBackground_sub_812F920();
    return link_scene_flags(background.r0, background.r1,
                            background.r2, background.r3,
                            background.n, background.z,
                            background.c, background.v);
}

Next link_checkRecordsAndOpenFolderScreen_812F920(void) {
    u32 saved4 = R4, saved6 = R6;
    LinkSceneResult result = update_link_folder_scene(
        R3, R4, R5, R6, R8, R9, R11, R12);
    R4 = saved4, R6 = saved6;
    R0 = result.value, R1 = result.field;
    R2 = result.expected, R3 = result.remaining;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── link_checkRecordsOnFolderScreen_812FA0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
choice_oam_regs queue_choice_oam(u32 r4, u32 r5, u32 r6, u32 r7);
/* generated wrapper: object_queueChoiceOam calls its typed function queue_choice_oam directly (C values, no guest registers) */
static inline void call_object_queueChoiceOam(void) {
    queue_choice_oam(0, 0, 0, 0);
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

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812FA0C(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812FA0C(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812FA0C;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812FA0C call_sub_81323B0_sub_812FA0C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812FA0C){ R0, R2, R3, R6 };
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812FA0C(void) {
    return check_mode_or_link_state().is_set;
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
static inline call_npc_startDialogScript_result_sub_812FA0C call_npc_startDialogScript_sub_812FA0C(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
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
static LinkChoiceResult update_link_choice(u32 context, SubMenu *menu, u32 linkArg,
                                           u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    call_object_queueChoiceOam();
    call_t4_drawPlayerBox_result box = call_t4_drawPlayerBox();
    ST8((u32)(uintptr_t)menu + 0x10, 0x13);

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
        ST16(outgoing + 8, LD16((u32)(uintptr_t)menu + 0x26));
        ST16(outgoing + 0xA, LD16((u32)(uintptr_t)menu + 0x2A));
        result.r0 = outgoing;
    }

    result.r1 = 8;
    if (mode.r0 & 8) {
        SET_FLAGS_NZ(mode.r0 & 8);
        return result;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812FA0C();
    u32 linkData = call_get_eLinkStateUnk38_sub_812FA0C();
    call_sub_81323B0_result_sub_812FA0C records = call_sub_81323B0_sub_812FA0C(linkData, (u32)(uintptr_t)menu);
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
        result.r2 = LD32((u32)(uintptr_t)linkState + 0x1C);
        if (result.r1 != result.r2) {
            SET_FLAGS_CMP(result.r1, result.r2);
            return result;
        }
        result.r3 >>= 1;

        result.r1 = LD16(record + 2);
        result.r2 = LD16((u32)(uintptr_t)linkState + 0xA);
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
            ST8((u32)(uintptr_t)menu + 2, 0x18);
            ST8((u32)(uintptr_t)menu + 0x14, 0);
            ST16((u32)(uintptr_t)menu + 0x28, 60);
            result.r0 = 60;
            SET_FLAGS_NZ(60);
        }
        return result;
    }

    result.r0 = call_sub_803DD60_sub_812FA0C();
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
    ST8((u32)(uintptr_t)menu + 2, 4);
    ST8((u32)(uintptr_t)menu + 0x14, 0);
    u32 outgoing = call_camera_copyLinkStateToEnd_sub_812FA0C().r0;
    ST16((u32)(uintptr_t)menu + 0x26, 0);
    ST16(outgoing + 8, 0);
    ST16((u32)(uintptr_t)menu + 0x2A, LINK_CHOICE_CANCEL);
    ST16(outgoing + 0xA, LINK_CHOICE_CANCEL);

    result.r0 = outgoing;
    result.r1 = LINK_CHOICE_CANCEL;
    SET_FLAGS_NZ(0);
    return result;
}

Next link_checkRecordsOnFolderScreen_812FA0C(void) {
    LinkChoiceResult result = update_link_choice(R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── subMenu_dispatchSubState_812FC2C ── */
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

/* subMenu_dispatchSubState_812FC2C(r5 = object); all results are whatever the handler leaves. */
Next subMenu_dispatchSubState_812FC2C(void) {
    dispatch_by_subtype(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── subMenu_fillFolderSlot26_812FC50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_isFolderSlotInUse_81377EC_result;
/* register form: generated wrapper: isFolderSlotInUse_81377EC has no typed C interface yet */
static inline call_isFolderSlotInUse_81377EC_result call_isFolderSlotInUse_81377EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(isFolderSlotInUse_81377EC);
    return (call_isFolderSlotInUse_81377EC_result){ R0 };
}

typedef struct { u32 r0, r1; } call_split9BitsFromBitfield_8021AE0_result;
/* register form: generated wrapper: split9BitsFromBitfield_8021AE0 has no typed C interface yet */
static inline call_split9BitsFromBitfield_8021AE0_result call_split9BitsFromBitfield_8021AE0(u32 r0) {
    R0 = r0;
    GUEST_CALL(split9BitsFromBitfield_8021AE0);
    return (call_split9BitsFromBitfield_8021AE0_result){ R0, R1 };
}

typedef struct { u32 r2, r3, r4, r7; } call_TakeChips_result_sub_812FC50;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result_sub_812FC50 call_TakeChips_sub_812FC50(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result_sub_812FC50){ R2, R3, R4, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812FC50;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812FC50 call_sub_803DD60_sub_812FC50(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812FC50){ R0, R7 };
}

typedef struct { u32 r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R2, R3 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_chatbox_getTextScriptPointerByIndex_804A24C_result;
/* register form: generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C has no typed C interface yet */
static inline call_chatbox_getTextScriptPointerByIndex_804A24C_result call_chatbox_getTextScriptPointerByIndex_804A24C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return (call_chatbox_getTextScriptPointerByIndex_804A24C_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_GiveChips_result_sub_812FC50;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result_sub_812FC50 call_GiveChips_sub_812FC50(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result_sub_812FC50){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_803F798_result_sub_812FC50;
/* register form: generated wrapper: enterLoc803F7A2WithR4Zero_803F798 has no typed C interface yet */
static inline call_sub_803F798_result_sub_812FC50 call_sub_803F798_sub_812FC50(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_sub_803F798_result_sub_812FC50){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_812FC50;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_812FC50 call_PlaySoundEffect_sub_812FC50(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_812FC50){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3; Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FC50_r5 *r5; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FC50;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FC50 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812FC50(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FC50){ R1, R2, R3, G(Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FC50_r5, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Constants for subMenu_fillFolderSlot26_812FC50 (folder slot lists, the chip request, and the state byte). */
#define OBJ_CHIP_REQUEST       0x2C   /* halfword on the request object; only the low 15 bits matter */
#define OBJ_STATE_BYTE         0x0C   /* state byte, set to OBJ_STATE_DONE when the update finishes */
#define OBJ_STATE_DONE         8
#define FOLDER_SLOT_QUERY      0x22   /* argument to isFolderSlotInUse */
#define FOLDER_SLOT_FALLBACK   3      /* no fixed slot: use the toolkit's next-slot counter */
#define CHIP_SLOT_SIZE         0x3C   /* bytes per chip slot (30 halfword chip entries) */
#define SLOT_MARK_VALUE        0x26   /* byte written into the slot-mark buffer */
#define CHAT_TEXT_INDEX        2      /* text script fetched for the folder copy */
#define CHAT_SCRIPT_INDEX      0x3D   /* chat box script run at the end */

/* Pointer to the chip list of one slot. */
static u32 chip_slot_base(u32 slot) {
    return (u32)(uintptr_t)eToolkit.S_Chip_2002178_Ptr + slot * CHIP_SLOT_SIZE;
}

/* Take every chip listed in one slot. Returns the chip-list pointer the callee left in r7. */
static u32 take_chips_in_slot(u32 slotBase) {
    u32 base = slotBase;
    for (u32 offset = 0; offset < CHIP_SLOT_SIZE; offset += 2) {
        call_split9BitsFromBitfield_8021AE0_result id =
            call_split9BitsFromBitfield_8021AE0(LD16(base + offset));
        base = call_TakeChips_sub_812FC50(id.r0, id.r1, 1).r7;
    }
    return base;
}

/* Give every chip listed in one slot. Returns the state of the last call, which the
 * original continues from (its r1..r7 feed the ending). */
static call_GiveChips_result_sub_812FC50 give_chips_in_slot(u32 slotBase) {
    u32 base = slotBase;
    u32 offset = 0;
    call_GiveChips_result_sub_812FC50 last;
    do {
        call_split9BitsFromBitfield_8021AE0_result id =
            call_split9BitsFromBitfield_8021AE0(LD16(base + offset));
        last = call_GiveChips_sub_812FC50(id.r0, id.r1, 1);
        base = last.r7;
        offset = last.r6 + 2;
    } while ((s32)offset < CHIP_SLOT_SIZE);
    return last;
}

/* Shared ending: enterLoc803F7A2WithR4Zero_803F798 (called with r1..r12 as the original leaves them), the sound,
 * then the chat box script. The state byte is written through the r5 the script call returns,
 * as the original does. */
static u32 finish_chip_update(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                              u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_sub_803F798_result_sub_812FC50 afterSub =
        call_sub_803F798_sub_812FC50(r1, r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
    call_PlaySoundEffect_result_sub_812FC50 sound = call_PlaySoundEffect_sub_812FC50(SOUND_UNK_73, afterSub.r2);
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812FC50 script =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812FC50(CHAT_SCRIPT_INDEX, sound.r4, sound.r5);
    script.r5->unk_0C = OBJ_STATE_DONE;
    return OBJ_STATE_DONE;
}

/* Apply a chip-folder change for the request object: mark a folder slot, move chips between
 * the folder and the chip list, copy the folder and its text, then finish.
 * The entry_* parameters are the registers the original passes through unchanged. */
static u32 update_chip_folder(SubMenu *obj, u32 entry_r2, u32 entry_r3, u32 entry_r4,
                              u32 entry_r6, u32 entry_r7, u32 entry_r8, u32 entry_r9,
                              u32 entry_r11, u32 entry_r12) {
    u32 field = obj->PieceY;
    if ((field & 0x7FFF) == 0)
        return finish_chip_update(field, entry_r2, entry_r3, entry_r4, (uintptr_t)obj,
                                  entry_r6, entry_r7, entry_r8, entry_r9, entry_r11, entry_r12);

    u32 slot = call_isFolderSlotInUse_81377EC(FOLDER_SLOT_QUERY).r0;
    if (slot != FOLDER_SLOT_FALLBACK) {
        unk_20018EC[slot] = SLOT_MARK_VALUE;
        take_chips_in_slot(chip_slot_base(slot));
    } else {
        S2001c04 *counters = eToolkit.S2001c04_Ptr;
        u32 index = LD8((uintptr_t)counters + 5);
        unk_20018EC[index] = SLOT_MARK_VALUE;
        ST8((uintptr_t)counters + 5, index + 1);
    }

    /* Pick the copy buffer from the check result, then copy the chip list into it.
     * The check also returns the chip-list pointer in r7, which the copy uses. */
    call_sub_803DD60_result_sub_812FC50 check = call_sub_803DD60_sub_812FC50();
    u32 buffer = (check.r0 != 0) ? A_unk_20270EC : A_unk_202714C;
    call_CopyWords(buffer + 0x20, check.r7, CHIP_SLOT_SIZE);

    /* Copy the chat box text for the folder into the buffer's second area. */
    call_chatbox_getTextScriptPointerByIndex_804A24C_result text =
        call_chatbox_getTextScriptPointerByIndex_804A24C(CHAT_TEXT_INDEX);
    call_CopyWords(text.r6, text.r0, 0x20);

    call_GiveChips_result_sub_812FC50 last = give_chips_in_slot(text.r7);
    return finish_chip_update(last.r1, last.r2, last.r3, last.r4, last.r5, last.r6, last.r7,
                              entry_r8, entry_r9, entry_r11, entry_r12);
}

/* subMenu_fillFolderSlot26_812FC50(r2..r12 = entry registers, r5 = request object) -> r0.
 * The original pushes and pops r4-r7, so they are restored to their entry values. */
Next subMenu_fillFolderSlot26_812FC50(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    R0 = update_chip_folder(G(SubMenu, entryR5), R2, R3, entryR4, entryR6, entryR7, R8, R9, R11, R12);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_resetKeepBytesAndFadeIfFlag8_812FD10 ── */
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

void eStruct200BC30_store_jump_offset00(u8 offset);
/* generated wrapper: eStruct200BC30_setJumpOffset00 calls its typed function eStruct200BC30_store_jump_offset00 directly (C values, no guest registers) */
static inline void call_eStruct200BC30_setJumpOffset00_sub_812FD10(u32 offset) {
    eStruct200BC30_store_jump_offset00((u8)offset);
}

u32 set_struct_byte_01(u8 value);
/* generated wrapper: eStruct200BC30_setByte01 calls its typed function set_struct_byte_01 directly (C values, no guest registers) */
static inline void call_eStruct200BC30_setByte01_sub_812FD10(u32 value) {
    set_struct_byte_01((u8)value);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_sub_812FD10;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812FD10 call_SetScreenFade_sub_812FD10(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812FD10){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* eStruct200BC30_resetKeepBytesAndFadeIfFlag8_812FD10: if chatbox flag 8 is set, reset the wireless-link jump state and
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

static fade_result restart_link_and_fade(Rec_restart_link_and_fade_object *object) {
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
    object->unk_0C = FADE_STATE_VALUE;
    call_SetScreenFade_result_sub_812FD10 fade = call_SetScreenFade_sub_812FD10(FADE_ARG_A, FADE_ARG_B);
    out.r0 = fade.r0;
    out.r1 = fade.r1;
    return out;
}

/* eStruct200BC30_resetKeepBytesAndFadeIfFlag8_812FD10(r5 = object) -> r0, r1 */
Next eStruct200BC30_resetKeepBytesAndFadeIfFlag8_812FD10(void) {
    fade_result result = restart_link_and_fade(G(Rec_restart_link_and_fade_object, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── t4_dispatchAndUpdateChoiceOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_t4_updateChoiceOamAndPlayerBox_result_t4_dispatchAndUpdateChoiceOam;
/* register form: generated wrapper: t4_updateChoiceOamAndPlayerBox has no typed C interface yet */
static inline call_t4_updateChoiceOamAndPlayerBox_result_t4_dispatchAndUpdateChoiceOam call_t4_updateChoiceOamAndPlayerBox_t4_dispatchAndUpdateChoiceOam(u32 r5) {
    R5 = r5;
    GUEST_CALL(t4_updateChoiceOamAndPlayerBox);
    return (call_t4_updateChoiceOamAndPlayerBox_result_t4_dispatchAndUpdateChoiceOam){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls one T4 sub-type handler through its code address, like `mov lr, pc; bx r0`.
 * Entry: r0 = handler address, r1 = sub-type byte, r5 = T4 object. */
static void call_t4_subtype_handler(u32 handler, u32 subtype, u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = subtype;
    R5 = obj;
    GUEST_CALL_ADDR(handler);
}

/* Runs the handler for this object's sub-type (byte at +0xC), then refreshes the
 * choice OAM and player box. The handler's own return value is not used. */
static void dispatch_t4_subtype_and_update_oam(Rec_dispatch_t4_subtype_and_update_oam_obj *obj) {
    u32 subtype = obj->unk_0C;
    u32 handler = off_812FD5C[subtype / sizeof(*off_812FD5C)];

    call_t4_subtype_handler(handler, subtype, (u32)(uintptr_t)obj);
    call_t4_updateChoiceOamAndPlayerBox_t4_dispatchAndUpdateChoiceOam((u32)(uintptr_t)obj);
}

/* t4_dispatchAndUpdateChoiceOam: 0812FD44-0812FD54 THUMB, bn6f dat35.s:2093.
 * Inputs: r5 = T4 object. The updater's wrapper leaves the final r0-r7 and flags. */
Next t4_dispatchAndUpdateChoiceOam(void) {
    dispatch_t4_subtype_and_update_oam(G(Rec_dispatch_t4_subtype_and_update_oam_obj, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_stopRfuOrResetAndFade_812FD6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_812FD6C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812FD6C call_chatbox_mask_eFlags2009F38_sub_812FD6C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812FD6C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline u32 call_eStruct200BC30_getRef_sub_812FD6C(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return R0;
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812FD6C;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812FD6C call_rfu_REQ_stopMode_sub_812FD6C(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812FD6C){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result_sub_812FD6C;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_812FD6C call_rfu_waitREQComplete_sub_812FD6C(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_812FD6C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812FD6C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812FD6C call_eStruct200BC30_getJumpOffset00_sub_812FD6C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812FD6C){ R0 };
}

/* register form: generated wrapper: rfu_shouldRestartWirelessLink has no typed C interface yet */
static inline u32 call_rfu_shouldRestartWirelessLink_sub_812FD6C(void) {
    GUEST_CALL(rfu_shouldRestartWirelessLink);
    return R0;
}

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC_sub_812FD6C(void) {
    clear_eStruct200BC30();
}

/* register form: generated wrapper: eStruct200BC30_setJumpOffset00 has no typed C interface yet */
static inline void call_eStruct200BC30_setJumpOffset00_sub_812FD6C(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setJumpOffset00);
}

/* register form: generated wrapper: eStruct200BC30_setByte01 has no typed C interface yet */
static inline void call_eStruct200BC30_setByte01_sub_812FD6C(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200BC30_setByte01);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_812FD6C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812FD6C call_SetScreenFade_sub_812FD6C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812FD6C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Restart path: fetch the saved jump offset and restart-flag, clear the link
 * state, restore the offset and flag, then fade the screen out. */
typedef struct {
    u32 r4;   /* jump offset (restart path) or r4 returned by rfu_REQ_stopMode */
    u32 r6;   /* restart flag (restart path) or r6 returned by rfu_REQ_stopMode */
} LinkStateResult;

static LinkStateResult restart_wireless_link(Rec_recover_link_state_state *state) {
    LinkStateResult out;
    out.r4 = call_eStruct200BC30_getJumpOffset00_sub_812FD6C().r0;
    out.r6 = call_rfu_shouldRestartWirelessLink_sub_812FD6C();
    call_clearStruct200BC30_803EBAC_sub_812FD6C();
    call_eStruct200BC30_setJumpOffset00_sub_812FD6C(out.r4);
    call_eStruct200BC30_setByte01_sub_812FD6C(out.r6);
    state->unk_0C = 8;                 /* state byte at +0xC: 8 */
    call_SetScreenFade_sub_812FD6C(0xC, 0x10);
    return out;
}

/* Sequencer step: stop the RFU link if it is in the expected mode, otherwise restart it.
 * Paths that leave r4/r6 alone return them unchanged. */
static LinkStateResult recover_link_state(Rec_recover_link_state_state *state, u32 r4, u32 r6,
                                          u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkStateResult unchanged = { r4, r6 };

    if (call_chatbox_mask_eFlags2009F38_sub_812FD6C(0x80).z)     /* flag 0x80 clear: restart */
        return restart_wireless_link(state);

    if (call_chatbox_mask_eFlags2009F38_sub_812FD6C(8).z)        /* flag 8 clear: nothing to do */
        return unchanged;

    if (LD8(call_eStruct200BC30_getRef_sub_812FD6C() + 0xE) != 2)  /* link not in mode 2: restart */
        return restart_wireless_link(state);

    /* Mode 2: stop the link and wait for the request to complete. */
    state->unk_0C = 0xC;                           /* state byte at +0xC: 0xC */
    call_rfu_REQ_stopMode_result_sub_812FD6C stop =
        call_rfu_REQ_stopMode_sub_812FD6C(r6, r7, r8, r9, r11, r12);
    call_rfu_waitREQComplete_sub_812FD6C();

    LinkStateResult out = { stop.r4, stop.r6 };
    return out;
}

/* eStruct200BC30_stopRfuOrResetAndFade_812FD6C: state machine step for the RFU wireless link.
 * r5 is the state struct (preserved); r4/r6 are returned as the typed function computes them. */
Next eStruct200BC30_stopRfuOrResetAndFade_812FD6C(void) {
    LinkStateResult res = recover_link_state(G(Rec_recover_link_state_state, R5), R4, R6, R7, R8, R9, R11, R12);
    R4 = res.r4;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneAfterFadeCheck_812FDC0 ── */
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
/* register form: generated wrapper: callSub3005EBAWithFixedArgs_8130850 has no typed C interface yet */
static inline call_sub_8130850_result call_sub_8130850(void) {
    GUEST_CALL(callSub3005EBAWithFixedArgs_8130850);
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

/* Choice-state reset (battle_initSceneAfterFadeCheck_812FDC0). Returns early if the fade check says so. If the
 * jump-offset record is non-zero, stops the RFU link first. Then rebuilds the battle scene,
 * clears the work bytes of the object, and spawns the choice E-structs.
 * The callee wrappers leave the guest registers and flags as the original does, so the
 * adapter writes no results of its own. */
#define CHOICE_OBJ_PHASE    0x03    /* byte, set to 0x10 on reset */
#define CHOICE_OBJ_FLAG     0x1E    /* byte, cleared on reset */
#define CHOICE_WORK_BYTES   0x10    /* size of the EWRAM choice work buffer */

static void choice_state_reset(SubMenu *obj, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    obj = G(SubMenu, call_battle_initScene_8129248_sub_812FDC0((uintptr_t)obj).r5);
    obj = G(SubMenu, call_loadEntityJumpOffset00Gfx_812B530_sub_812FDC0((uintptr_t)obj).r5);
    obj = G(SubMenu, call_sub_8132614_sub_812FDC0((uintptr_t)obj).r5);

    obj->JumpOffset03 = 0x10;
    obj->NextIndex = 0;

    /* Zero the choice work buffer in EWRAM. */
    call_ZeroFillByWord_sub_812FDC0(A_unk_20251A0, CHOICE_WORK_BYTES);

    call_screens3_loadBackgroundTiles_sub_812FDC0();

    /* Spawn the choice E-structs from their spawn table. */
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_812FDC0(A_byte_8129150);
}

Next battle_initSceneAfterFadeCheck_812FDC0(void) {
    choice_state_reset(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── t4_noOp_812FE0C ── */
/* t4_noOp_812FE0C: 0812FE0C-0812FE10 THUMB
 * Empty routine: push {lr} / pop {pc} saves the return address and restores it
 * straight back into PC, so the net effect is a plain return with no other
 * memory writes and no register or flag changes. */
static void return_immediately(void) {
    /* Nothing to do: the caller's return is handled by the adapter. */
}

/* t4_noOp_812FE0C(lr) -> nothing */
Next t4_noOp_812FE0C(void) {
    return_immediately();
    RETURN_TO_CALLER();
}

/* ── t4_linkCheckEntriesAndTypes_812FE10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_t4_updateChoiceOamAndPlayerBox_result;
/* register form: generated wrapper: t4_updateChoiceOamAndPlayerBox has no typed C interface yet */
static inline call_t4_updateChoiceOamAndPlayerBox_result call_t4_updateChoiceOamAndPlayerBox(u32 r5) {
    R5 = r5;
    GUEST_CALL(t4_updateChoiceOamAndPlayerBox);
    return (call_t4_updateChoiceOamAndPlayerBox_result){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812FE10;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812FE10 call_link_dispatchModeHandler_803EAE4_sub_812FE10(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812FE10){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_update_link_choice_sub_812FE10_linkEnd *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812FE10;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812FE10 call_camera_copyLinkStateToEnd_sub_812FE10(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812FE10){ G(Rec_update_link_choice_sub_812FE10_linkEnd, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812FE10(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812FE10(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { Rec_link_players_ready_records *r0; u32 r2, r3, r6, r7; } call_sub_81323B0_result_sub_812FE10;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812FE10 call_sub_81323B0_sub_812FE10(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812FE10){ G(Rec_link_players_ready_records, R0), R2, R3, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812FE10;
/* register form: generated wrapper: link_checkModeByteOrStateBits_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812FE10 call_sub_803DD60_sub_812FE10(void) {
    GUEST_CALL(link_checkModeByteOrStateBits_803DD60);
    return (call_sub_803DD60_result_sub_812FE10){ R0, R7 };
}

typedef struct { u32 r0, r1, r2; } call_camera_readLinkConnectionType_result_sub_812FE10;
/* register form: generated wrapper: camera_readLinkConnectionType has no typed C interface yet */
static inline call_camera_readLinkConnectionType_result_sub_812FE10 call_camera_readLinkConnectionType_sub_812FE10(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_readLinkConnectionType);
    return (call_camera_readLinkConnectionType_result_sub_812FE10){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812FE10;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812FE10 call_npc_startDialogScript_sub_812FE10(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812FE10){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The dialog path returns the callee's flags unchanged, while
 * other exits combine TST flags with carry and overflow from earlier calls
 * or comparisons. Several intermediate values also survive across calls
 * whose generated wrappers have no parameters for those registers. */
static void update_link_choice_sub_812FE10(u32 menu, u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    call_t4_updateChoiceOamAndPlayerBox_result choice =
        call_t4_updateChoiceOamAndPlayerBox(menu);
    call_link_dispatchModeHandler_803EAE4_result_sub_812FE10 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812FE10(
            choice.r3, choice.r4, choice.r6, arg8, arg9, arg11, arg12);

    u32 status = dispatch.r0;
    menu = dispatch.r5;

    if (status == 4) {
        call_npc_startDialogScript_sub_812FE10(dispatch.r4, G(SubMenu, menu));
        return;
    }

    SET_FLAGS_CMP(status, 1);
    if (status == 1)
        return;

    R4 = status;
    SET_FLAGS_ADD(status, 0);

    /* Publish the current choice when the link state needs refreshing. */
    if (!(status & 0x10)) {
        Rec_update_link_choice_sub_812FE10_linkEnd *linkEnd = call_camera_copyLinkStateToEnd_sub_812FE10().r0;
        ST16(menu + 0x0A, LD16(menu + 0x2A));
        ST16((u32)(uintptr_t)linkEnd + 8, LD16(menu + 0x26));
    }

    R1 = 8;
    SET_FLAGS_NZ(status & 8);
    if (status & 8)
        return;

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812FE10();
    R6 = (u32)(uintptr_t)linkState;
    u32 linkIndex = call_get_eLinkStateUnk38_sub_812FE10();
    Rec_link_players_ready_records *records = call_sub_81323B0_sub_812FE10(linkIndex, menu).r0;

    R4 = (u32)(uintptr_t)records;
    R1 = 0xFFFFFFFFu;
    SET_FLAGS_CMP((u32)(uintptr_t)records, 0xFFFFFFFFu);
    if ((u32)(uintptr_t)records == 0xFFFFFFFFu)
        return;

    /* Both player records must match both fields of the link state. */
    u32 lastRecord = (u32)(uintptr_t)records + 0x10;
    u32 record = (u32)(uintptr_t)records;
    u32 pending = 8;
    R7 = lastRecord;

    do {
        u32 playerId = LD32(record + 4);
        u32 expectedId = LD32((u32)(uintptr_t)linkState + 0x1C);

        R0 = record;
        R1 = playerId;
        R2 = expectedId;
        R3 = pending;
        SET_FLAGS_CMP(playerId, expectedId);
        if (playerId != expectedId)
            return;

        pending >>= 1;
        u32 playerChoice = LD16(record + 2);
        u32 expectedChoice = LD16((u32)(uintptr_t)linkState + 0x0A);
        if (playerChoice == expectedChoice)
            pending >>= 1;

        R1 = playerChoice;
        R2 = expectedChoice;
        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    R0 = record;
    R3 = pending;
    SET_FLAGS_CMP(record, lastRecord);
    SET_FLAGS_NZ(pending);
    if (pending != 0)
        return;

    u32 requestedType = LD16(menu + 0x26);
    R1 = requestedType;
    SET_FLAGS_CMP(requestedType, 0x10);
    if (requestedType != 0x10) {
        SET_FLAGS_CMP(requestedType, 8);
        if (requestedType != 8)
            return;
    }

    /* The player's side determines the order of the connection types. */
    bool secondPlayer = call_sub_803DD60_sub_812FE10().r0 != 0;
    call_camera_readLinkConnectionType_result_sub_812FE10 types =
        call_camera_readLinkConnectionType_sub_812FE10((u32)(uintptr_t)records);
    u32 localType = secondPlayer ? types.r1 : types.r0;
    u32 remoteType = secondPlayer ? types.r0 : types.r1;

    if (requestedType == 0x10) {
        SET_FLAGS_CMP(localType, 0x10);
        if (localType != 0x10)
            return;

        SET_FLAGS_CMP(remoteType, 0x10);
        if (remoteType != 0x10) {
            SET_FLAGS_CMP(remoteType, 8);
            if (remoteType != 8)
                return;
        }
    } else {
        SET_FLAGS_CMP(remoteType, 0x10);
        if (remoteType != 0x10)
            return;

        SET_FLAGS_CMP(localType, 8);
        if (localType != 8)
            return;
    }

    /* Advance the menu once both connection types are compatible. */
    ST8(menu + 2, 0x1C);
    ST8(menu + 0x0C, 0);
    ST8(menu + 3, 0);
    R0 = 0;
    SET_FLAGS_NZ(0);
}

Next t4_linkCheckEntriesAndTypes_812FE10(void) {
    update_link_choice_sub_812FE10(R5, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── link_waitRecordsAndFlagThenFade_812FEF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812FEF0;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812FEF0 call_link_dispatchModeHandler_803EAE4_sub_812FEF0(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812FEF0){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812FEF0;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812FEF0 call_camera_copyLinkStateToEnd_sub_812FEF0(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812FEF0){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812FEF0(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812FEF0(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812FEF0;
/* register form: generated wrapper: link_storeRecordsAndGetCounterSlot_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812FEF0 call_sub_81323B0_sub_812FEF0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(link_storeRecordsAndGetCounterSlot_81323B0);
    return (call_sub_81323B0_result_sub_812FEF0){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_812FEF0;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812FEF0 call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812FEF0){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r5; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R2, R5 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_npc_startDialogScript_result_sub_812FEF0;
/* register form: generated wrapper: npc_startDialogScript has no typed C interface yet */
static inline call_npc_startDialogScript_result_sub_812FEF0 call_npc_startDialogScript_sub_812FEF0(u32 r4, SubMenu *r5) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_startDialogScript);
    return (call_npc_startDialogScript_result_sub_812FEF0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Link-state result table: two 0x10-byte entries are checked against the local link state */
#define SUB812FEF0_ENTRY_SIZE 0x10

typedef struct {
    u32 r0, r1, r2, r3; /* registers as the routine leaves them */
    u32 flagValue;      /* a value with the final N and Z flags */
    bool carry, overflow;
} Sub812FEF0Result;

/* A value whose sign and zero-ness match the given flags */
static u32 sub_812FEF0_flag_value(bool zero, bool negative) {
    if (zero)
        return 0;
    return negative ? 0x80000000u : 1;
}

/* Set the flags as CMP a, b does */
static void sub_812FEF0_compare(Sub812FEF0Result *out, u32 a, u32 b) {
    out->flagValue = a - b;
    out->carry = a >= b;
    out->overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
}

/* Link menu step: run the link mode handler, then either start the dialog script or, once both
 * table entries agree with the local link state, fade out and move on to the next state. */
static Sub812FEF0Result link_wait_for_matching_entries(u32 r3, u32 r4, SubMenu *menu, u32 r6,
                                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    Sub812FEF0Result out;

    menu->TextParam = 0x13;
    call_link_dispatchModeHandler_803EAE4_result_sub_812FEF0 mode =
        call_link_dispatchModeHandler_803EAE4_sub_812FEF0(r3, r4, r6, r8, r9, r11, r12);
    out.r0 = mode.r0;
    out.r1 = mode.r1;
    out.r2 = mode.r2;
    out.r3 = mode.r3;

    if (mode.r0 == 4) {
        call_npc_startDialogScript_result_sub_812FEF0 script = call_npc_startDialogScript_sub_812FEF0(r4, menu);
        out.r0 = script.r0;
        out.r1 = script.r1;
        out.r2 = script.r2;
        out.r3 = script.r3;
        out.flagValue = sub_812FEF0_flag_value(script.z, script.n);
        out.carry = script.c;
        out.overflow = script.v;
        return out;
    }
    if (mode.r0 == 1) {
        sub_812FEF0_compare(&out, mode.r0, 1);
        return out;
    }

    u32 status = mode.r0;
    out.carry = false;
    out.overflow = false;

    if (!(status & 0x10)) {
        /* copy the link state's position to the camera */
        call_camera_copyLinkStateToEnd_result_sub_812FEF0 camera = call_camera_copyLinkStateToEnd_sub_812FEF0();
        ST16(camera.r0 + 8, menu->CursorBPrev);
        ST16(camera.r0 + 0xA, 0x800);
        out.r0 = camera.r0;
        out.overflow = camera.v;
    }

    out.r1 = 8;
    if (status & 8) {
        out.flagValue = status & 8;
        return out;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812FEF0();
    call_sub_81323B0_result_sub_812FEF0 table = call_sub_81323B0_sub_812FEF0(call_get_eLinkStateUnk38_sub_812FEF0(), (u32)(uintptr_t)menu);
    u32 entry = table.r0;
    out.r0 = entry;
    out.r1 = 0xFFFFFFFF;
    out.r2 = table.r2;
    out.r3 = table.r3;
    if (entry == 0xFFFFFFFF) {
        sub_812FEF0_compare(&out, entry, 0xFFFFFFFF);
        return out;
    }

    /* every entry must match the link state; one bit is shifted out per matching field */
    u32 lastEntry = entry + SUB812FEF0_ENTRY_SIZE;
    u32 unmatched = 8;
    do {
        out.r0 = entry;
        out.r3 = unmatched;
        out.r1 = LD32(entry + 4);
        out.r2 = linkState->Unk_1c;
        if (out.r1 != out.r2) {
            sub_812FEF0_compare(&out, out.r1, out.r2);
            return out;
        }
        unmatched >>= 1;
        out.r3 = unmatched;
        out.r1 = LD16(entry + 2);
        out.r2 = linkState->LinkModeId;
        if (out.r1 != out.r2) {
            sub_812FEF0_compare(&out, out.r1, out.r2);
            return out;
        }
        unmatched >>= 1;
        entry += SUB812FEF0_ENTRY_SIZE;
    } while ((s32)entry <= (s32)lastEntry);

    out.r0 = entry;
    out.r3 = unmatched;
    sub_812FEF0_compare(&out, entry, lastEntry); /* carry and overflow survive from here */
    if (unmatched != 0) {
        out.flagValue = unmatched;
        return out;
    }

    call_chatbox_mask_eFlags2009F38_result_sub_812FEF0 flag = call_chatbox_mask_eFlags2009F38(8);
    if (flag.z) {
        out.r0 = flag.r0;
        out.flagValue = 0;
        return out;
    }

    call_chatbox_8040818();
    call_SetScreenFade_result fade = call_SetScreenFade(0xC, 0x10);
    menu->JumpOffset02 = 0x14;
    menu->JumpOffset03 = 0;
    menu->PetSlot = 0;

    call_camera_copyLinkStateToEnd_result_sub_812FEF0 camera = call_camera_copyLinkStateToEnd_sub_812FEF0();
    menu->CursorBPrev = 0;
    ST16(camera.r0 + 8, 0);
    menu->ListRow = 0xFEDC;
    ST16(camera.r0 + 0xA, 0xFEDC);

    out.r0 = camera.r0;
    out.r1 = 0xFEDC;
    out.r2 = fade.r2;
    out.r3 = fade.r3;
    out.flagValue = 0;
    out.carry = camera.c;
    out.overflow = camera.v;
    return out;
}

Next link_waitRecordsAndFlagThenFade_812FEF0(void) {
    Sub812FEF0Result r = link_wait_for_matching_entries(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R0 = r.r0;
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    SET_FLAGS_NZ(r.flagValue);
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── storeHalfwordPairAndSetState_812FFA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_sub_812FFA0(void) {
    return check_mode_or_link_state().is_set;
}

u8 *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812FFA0(void) {
    return (u32)(uintptr_t)copy_link_state_to_end();
}

u32 set_entry_value0c_wrap(u32 entry_index_raw, u32 value);
/* generated wrapper: e_setEntryValue0CWrap calls its typed function set_entry_value0c_wrap directly (C values, no guest registers) */
static inline void call_e_setEntryValue0CWrap_sub_812FFA0(u32 entry_index_raw, u32 value) {
    set_entry_value0c_wrap(entry_index_raw, value);
}

void run_chatbox_text_script(u32 script_idx, u32 r4_arg, u32 r5_arg);
/* generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 calls its typed function run_chatbox_text_script directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812FFA0(u32 script_idx, u32 r4_arg, u32 r5_arg) {
    run_chatbox_text_script(script_idx, r4_arg, r5_arg);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8046696_result_sub_812FFA0;
/* register form: generated wrapper: sprite_clearSlotByte0AndMakeUnscalable_8046696 has no typed C interface yet */
static inline call_sub_8046696_result_sub_812FFA0 call_sub_8046696_sub_812FFA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_clearSlotByte0AndMakeUnscalable_8046696);
    return (call_sub_8046696_result_sub_812FFA0){ R2, R3, R4, R5, R6, R7 };
}

/* Sprite rest-offset values written by the routine (halfword, -293 and -292 signed). */
#define SPRITE_OFFSET_B 0xFEDB
#define SPRITE_OFFSET_A 0xFEDC

/* Result for the adapter: r0/r1 values, and the operands of the final CMP that sets the flags. */

/* Copy the two link-state halfwords from the source entry into the sprite's
 * pending fields, then either finish the sprite setup or, when both fields
 * are zero, run the link-start script and finish with the other rest offset. */
SpriteSyncResult sync_sprite_offsets(Rec_sync_sprite_offsets_entry *entry, SubMenu *sprite) {
    u32 fieldA = entry->unk_0A;
    u32 fieldB = entry->unk_1A;

    /* Swap the order of the two fields depending on the sub-routine's result. */
    if (call_sub_803DD60_sub_812FFA0() != 0) {
        sprite->ListRow = fieldB;
        sprite->PieceY = fieldA;
    } else {
        sprite->ListRow = fieldA;
        sprite->PieceY = fieldB;
    }

    /* Reset the sprite's offsets and pose. */
    u32 camA = call_camera_copyLinkStateToEnd_sub_812FFA0();
    ST16(camA + 0xA, SPRITE_OFFSET_B);
    sprite->CursorBPrev = 0;
    ST16(camA + 8, 0);
    sprite->JumpOffset02 = 0x30;
    sprite->ByteTimer = 0;
    sprite->JumpOffset03 = 0;
    sprite->ListTop = 0;

    u32 offA = sprite->ListRow;
    u32 offB = sprite->PieceY;

    /* Not both equal to zero: finish here. The CMP is offA against offB when they
     * differ, or against 0 when they are equal and nonzero. */
    if (offA != offB || offA != 0) {
        u32 cmpRhs = (offA == offB) ? 0 : offB;
        return (SpriteSyncResult){ offA, offB, offA, cmpRhs };
    }

    /* Both zero: start the link script, then set the final rest offset. */
    call_e_setEntryValue0CWrap_sub_812FFA0(offB, 1);
    sprite->JumpOffset02 = 0x28;
    sprite->JumpOffset03 = 0;
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812FFA0(0x3C, (uintptr_t)entry, (uintptr_t)sprite);
    call_sub_8046696_sub_812FFA0(6);
    sprite->PetSlot = 0;

    u32 camB = call_camera_copyLinkStateToEnd_sub_812FFA0();
    sprite->CursorBPrev = 0;
    ST16(camB + 8, 0);
    sprite->ListRow = SPRITE_OFFSET_A;
    ST16(camB + 0xA, SPRITE_OFFSET_A);

    /* The original ends with MOVS r1,#0, which sets N=0 and Z=1 and leaves C and V
     * as camera_copyLinkStateToEnd left them. CMP(0,0) gives the same N and Z, but
     * its C is 1 and V is 0. Verify against the original if the caller reads C or V. */
    return (SpriteSyncResult){ camB, SPRITE_OFFSET_A, 0, 0 };
}

/* storeHalfwordPairAndSetState_812FFA0(r4 = entry, r5 = sprite) -> r0, r1; flags from the final compare */
Next storeHalfwordPairAndSetState_812FFA0(void) {
    SpriteSyncResult res = sync_sprite_offsets(G(Rec_sync_sprite_offsets_entry, R4), G(SubMenu, R5));
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmpLhs, res.cmpRhs);
    RETURN_TO_CALLER();
}
