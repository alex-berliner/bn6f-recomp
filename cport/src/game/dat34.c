/*
 * dat34.c: readable functions of bn6f dat34.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812DAE4 ── */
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

/* sub_812DAE4 (0812DAE4): update the entity record in r5.
 * Byte +2 of the record selects a handler from the table at A_off_812DB10.
 * The selector is used as a raw byte offset into the table, as the original does.
 * Returns the jump offset, which the adapter needs to set the flags. */

/* Calls the selected handler through its code address. r0 = handler, r1 = selector. */
static void run_selected_handler(u32 handler, u32 selector) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = selector;
    GUEST_CALL_ADDR(handler);
}

static u32 update_selected_record(u32 record) {
    u32 selector = LD8(record + 2);
    u32 handler = LD32(A_off_812DB10 + selector);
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

Next sub_812DAE4(void) {
    u32 jump_offset = update_selected_record(R5);
    SET_FLAGS_CMP(jump_offset, 0);
    RETURN_TO_CALLER();
}

/* ── sub_812DD08 ── */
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
    out.r5 = (u32)(uintptr_t)object;
    out.r6 = saved_r6;
    out.r7 = saved_r7;
    out.lr = saved_lr;   /* the return address the pop jumps to */
    return out;
}

/* sub_812DD08(r4-r7, lr, r5 = object) -> r0; other registers are left as the handler leaves them. */
Next sub_812DD08(void) {
    HandlerReturn ret = dispatch_handler(R4, G(SubMenu, R5), R6, R7, LR);
    R0 = ret.r0;
    R4 = ret.r4;
    R5 = ret.r5;
    R6 = ret.r6;
    R7 = ret.r7;
    LR = ret.lr;
    RETURN_TO_CALLER();
}

/* ── sub_812DD2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C;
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
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812DD2C;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812DD2C call_camera_copyLinkStateToEnd_sub_812DD2C(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812DD2C){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C call_eStruct200BC30_getJumpOffset00_sub_812DD2C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C){ R0, R1 };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812DD2C(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812DD2C(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r6, r7; } call_sub_81323B0_result_sub_812DD2C;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812DD2C call_sub_81323B0_sub_812DD2C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812DD2C){ R0, R2, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_812ED58_result;
/* register form: generated wrapper: sub_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result call_sub_812ED58(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812ED58);
    return (call_sub_812ED58_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812DD2C;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812DD2C call_IsScreenFadeActive_sub_812DD2C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812DD2C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5; } call_battle_restoreMapBackground_result;
/* register form: generated wrapper: battle_restoreMapBackground has no typed C interface yet */
static inline call_battle_restoreMapBackground_result call_battle_restoreMapBackground(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_restoreMapBackground);
    return (call_battle_restoreMapBackground_result){ R2, R5 };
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
/* register form: generated wrapper: sub_812F000 has no typed C interface yet */
static inline call_sub_812F000_result call_sub_812F000(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812F000);
    return (call_sub_812F000_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_812DD2C: screen-fade step of the link mode handler (bn6f 0812DD2C-0812DDE8).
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
static u32 scan_entries(u32 first, u32 link) {
    u32 p = first;
    u32 last = first + 0x10;
    do {
        u32 r2 = LD32(link + 0x1C);
        if (LD32(p + 4) != r2)
            return r2;
        r2 = LD16(link + 0xA);
        if (LD16(p + 2) != r2)
            return r2;
        if (LD16(p + 8) == 0)
            return r2;
        r2 = 0x814C;
        if ((s32)LD16(p + 0xA) > (s32)r2)
            return r2;
        p += 0x10;
    } while ((s32)p <= (s32)last);
    return 0x814C;
}

/* Restore the map background, set the fade step to 4 and start the screen fade. */
static FadeFlow restore_map_and_fade(u32 r5, u32 r6) {
    call_battle_restoreMapBackground_result b = call_battle_restoreMapBackground(r5, r6);
    ST8(b.r5 + 3, 4);
    call_SetScreenFade_result_sub_812DD2C f = call_SetScreenFade_sub_812DD2C(8, 0x10);
    return fade_flow_result(f.r0, f.r2, flags_for(f.z, f.n, f.c, f.v));
}

static FadeFlow fade_flow(u32 r3, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    ST8(r5 + 0x10, 0x13);
    call_link_dispatchModeHandler_803EAE4_result_sub_812DD2C d =
        call_link_dispatchModeHandler_803EAE4_sub_812DD2C(r3, r4, r6, r8, r9, r11, r12);
    u32 mode = d.r0;
    r4 = d.r4;
    r5 = d.r5;
    r6 = d.r6;

    if (mode == 4) {
        /* Mode 4: sub_812ED58 first, then restore the map and fade. r6 is the value
         * sub_812ED58 leaves. */
        call_sub_812ED58_result s = call_sub_812ED58(r4, r5);
        return restore_map_and_fade(s.r5, s.r6);
    }
    if (mode == 1)
        return fade_flow_result(mode, d.r2, flags_for(true, false, true, false));

    /* Neither 4 nor 1: the mode bits decide the rest. */
    u32 bits = mode;
    if ((bits & 0x10) == 0) {
        /* Copy the link-state rectangle into the camera's end entry. */
        call_camera_copyLinkStateToEnd_result_sub_812DD2C cam = call_camera_copyLinkStateToEnd_sub_812DD2C();
        bits = cam.r4;
        ST16(cam.r0 + 8, LD16(r5 + 0x26));
        ST16(cam.r0 + 0xA, LD16(r5 + 0x2A));
    }
    if ((bits & 8) != 0) {
        call_eStruct200BC30_getJumpOffset00_result_sub_812DD2C jump = call_eStruct200BC30_getJumpOffset00_sub_812DD2C();
        if (jump.r0 == 0) {
            call_sub_812F000_result f = call_sub_812F000(8, bits, r5);
            return fade_flow_result(f.r0, f.r2, flags_for(f.z, f.n, f.c, f.v));
        }
    }

    /* The link-state address is kept as 'link'. It is the r6 the original uses from
     * here on, since sub_81323B0 does not change it. */
    u32 link = call_link_getELinkStateAddress_803E8F8_sub_812DD2C();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812DD2C();
    call_sub_81323B0_result_sub_812DD2C s = call_sub_81323B0_sub_812DD2C(unk38, r5);

    u32 r2_at_check;
    if (s.r0 == 0xFFFFFFFFu) {
        r2_at_check = s.r2;
    } else {
        r2_at_check = scan_entries(s.r0, link);
    }

    /* Fade check. */
    call_IsScreenFadeActive_result_sub_812DD2C fade = call_IsScreenFadeActive_sub_812DD2C();
    if (fade.z)
        return fade_flow_result(fade.r0, r2_at_check, flags_for(fade.z, fade.n, fade.c, fade.v));

    if (LD8(r5 + 3) == 4) {
        ST8(r5 + 3, 8);
        ST16(r5 + 0x26, 4);
        /* Last flag-setting op is MOVS r0,#4 (N=0, Z=0); C=1 from CMP(4,4) earlier. */
        return fade_flow_result(4, r2_at_check, flags_for(false, false, true, false));
    }
    return restore_map_and_fade(r5, link);
}

static FadeExit fade_dispatch(u32 r3, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    FadeFlow f = fade_flow(r3, r4, r5, r6, r8, r9, r11, r12);
    FadeExit e;
    e.r0 = f.r0;
    e.r2 = f.r2;
    e.r4 = r4;   /* restored by the original's pop */
    e.r5 = r5;
    e.r6 = r6;
    e.flags = f.flags;
    return e;
}

/* sub_812DD2C(r3 r4 r5 r6 r8 r9 r11 r12) -> r0 r2 r4 r5 r6 nz c v */
Next sub_812DD2C(void) {
    FadeExit res = fade_dispatch(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = res.r0;
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── sub_812DDE8 ── */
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

typedef struct { u32 r0, r4; bool z, n, c, v; } call_camera_copyLinkStateToEnd_result_sub_812DDE8;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812DDE8 call_camera_copyLinkStateToEnd_sub_812DDE8(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812DDE8){ R0, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812DDE8;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812DDE8 call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812DDE8){ R0, R1 };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline u32 call_link_getELinkStateAddress_803E8F8(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return R0;
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812DDE8(void) {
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

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result_sub_812DDE8;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_sub_812DDE8 call_e_compareLinkStates_sub_812DDE8(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_sub_812DDE8){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result call_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812E910_result;
/* register form: generated wrapper: sub_812E910 has no typed C interface yet */
static inline call_sub_812E910_result call_sub_812E910(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812E910);
    return (call_sub_812E910_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812DDE8;
/* register form: generated wrapper: sub_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812DDE8 call_sub_812ED58_sub_812DDE8(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812ED58);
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
/* register form: generated wrapper: sub_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812DDE8 call_sub_812F000_sub_812DDE8(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812F000);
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
static void update_link_menu_sub_812DDE8(u32 dispatchArg, u32 context, u32 menu,
                             u32 linkArg, u32 arg8, u32 arg9,
                             u32 arg11, u32 arg12) {
    ST8(menu + 0x10, 0x13);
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
        u32 outgoing = call_camera_copyLinkStateToEnd_sub_812DDE8().r0;
        ST16(outgoing + 8, LD16(menu + 0x26));
        ST16(outgoing + 0xA, LD16(menu + 0x2A) & 0x7FFF);
        R2 = 0x8000;
    }

    if ((mode & 8) && call_eStruct200BC30_getJumpOffset00().r0 == 0) {
        call_sub_812F000_sub_812DDE8(8, mode, menu);
        return;
    }

    u32 linkState = call_link_getELinkStateAddress_803E8F8();
    u32 linkData = call_get_eLinkStateUnk38_sub_812DDE8();
    call_sub_81323B0_result lookup = call_sub_81323B0(linkData, menu);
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
            expected = LD32(linkState + 0x1C);
            SET_FLAGS_CMP(session, expected);
            if (session != expected)
                break;

            remaining >>= 1;
            u32 identifier = LD16(record + 2);
            expected = LD16(linkState + 0xA);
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
                        0x40, records, menu);
                expected = chat.r2;
                remaining = chat.r3;
                menu = chat.r5;

                ST8(menu + 2, 0x24);
                ST8(menu + 0x16, 0);
                ST8(menu + 0x10, 4);
                SET_FLAGS_CMP(result, 2);

                if (result != 2) {
                    u32 selection = LD16(menu + 0x26);
                    SET_FLAGS_CMP(selection, 8);
                    ST8(menu + 0x10, selection == 8 ? 4 : 3);
                    ST16(menu + 0x26, 0x10);
                }
            } else {
                SET_FLAGS_CMP(result, 0xFF);
                if (result != 0xFF) {
                    call_sub_812E910(records, menu);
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
    ST8(menu + 2, 0xC);
    ST8(menu + 0x14, 0);
    ST16(menu + 0x2A, LINK_CANCEL_VALUE);
    ST16(menu + 0x26, 0);

    u32 outgoing = call_camera_copyLinkStateToEnd_sub_812DDE8().r0;
    ST16(outgoing + 8, LD16(menu + 0x26));
    ST16(menu + 0x2A, LINK_CANCEL_VALUE);
    ST16(outgoing + 0xA, LINK_CANCEL_VALUE);
    R1 = LINK_CANCEL_VALUE;
}

Next sub_812DDE8(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_link_menu_sub_812DDE8(R3, R4, R5, R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── sub_812E08C ── */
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

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812E08C(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E08C(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E08C;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E08C call_sub_81323B0_sub_812E08C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812E08C){ R0, R2, R3, R6 };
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
/* register form: generated wrapper: sub_812F014 has no typed C interface yet */
static inline call_sub_812F014_result call_sub_812F014(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_812F014);
    return (call_sub_812F014_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_sub_81324A8_result_sub_812E08C;
/* register form: generated wrapper: sub_81324A8 has no typed C interface yet */
static inline call_sub_81324A8_result_sub_812E08C call_sub_81324A8_sub_812E08C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81324A8);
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
/* register form: generated wrapper: sub_812EE78 has no typed C interface yet */
static inline call_sub_812EE78_result call_sub_812EE78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_812EE78);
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
/* register form: generated wrapper: sub_811A940 has no typed C interface yet */
static inline call_sub_811A940_result_sub_812E08C call_sub_811A940_sub_812E08C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A940);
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
/* register form: generated wrapper: sub_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E08C call_sub_812ED58_sub_812E08C(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812ED58);
    return (call_sub_812ED58_result_sub_812E08C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812F000_result_sub_812E08C;
/* register form: generated wrapper: sub_812F000 has no typed C interface yet */
static inline call_sub_812F000_result_sub_812E08C call_sub_812F000_sub_812E08C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812F000);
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
static LinkMenuExit update_link_menu(u32 r2, u32 r3, u32 r4, u32 state, u32 r6, u32 r7,
                                     u32 r8, u32 r9, u32 r11, u32 r12) {
    ST8(state + 0x10, 0x16);

    if (LD8(state + 3) != 0) {
        /* waiting: B cancels */
        if (!call_IsButtonPressed_sub_812E08C(JOYPAD_B).z) {
            ST16(state + 0x26, 0);
            call_PlaySoundEffect_sub_812E08C(SOUND_EXIT_SUBMENU, r2);
        }
    } else {
        /* choosing: move the two-entry cursor, or confirm/cancel */
        u32 pressed = LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_Pressed);
        u32 cursor = LD8(state + 0x15);
        call_menu_moveCursorLeftRight_811FA0C_result_sub_812E08C moved =
            call_menu_moveCursorLeftRight_811FA0C_sub_812E08C(pressed, 2, 1, cursor, cursor, state, r6, r7);

        r2 = moved.r2;
        r3 = moved.r3;
        r4 = moved.r4;
        r6 = moved.r6;

        if (moved.r4 != moved.r0) {
            ST8(state + 0x15, moved.r0);
        } else {
            bool confirmed = false;

            if (!call_IsButtonPressed_sub_812E08C(JOYPAD_B).z) {
                ST8(state + 0x15, 1);
                call_PlaySoundEffect_sub_812E08C(SOUND_EXIT_SUBMENU, r2);
                confirmed = true;
            } else if (!call_IsButtonPressed_sub_812E08C(JOYPAD_A).z) {
                confirmed = true;
            }

            if (confirmed) {
                u32 choice = LD8(state + 0x15) != 0 ? 8 : 4;

                ST16(state + 0x26, choice);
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

        ST16(record + 8, LD16(state + 0x26));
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

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812E08C();
    call_sub_81323B0_result_sub_812E08C found = call_sub_81323B0_sub_812E08C(call_get_eLinkStateUnk38_sub_812E08C(), state);
    u32 records = found.r0;

    if (records == LOOKUP_NOT_FOUND)
        return menu_exit_cmp(records, LOOKUP_NOT_FOUND, found.r2, found.r3,
                             records, LOOKUP_NOT_FOUND);

    /* both players' records must match this frame and carry the 0xFEDB marker */
    for (u32 i = 0; i < 2; i++) {
        u32 record = records + i * 0x10;
        u32 remaining = 8u >> (2 * i);
        u32 theirs = LD32(record + 4);
        u32 ours = LD32(linkState + 0x1C);

        if (theirs != ours)
            return menu_exit_cmp(record, theirs, ours, remaining, theirs, ours);

        remaining >>= 1;
        theirs = LD16(record + 2);
        ours = LD16(linkState + 0xA);
        if (theirs != ours)
            return menu_exit_cmp(record, theirs, ours, remaining, theirs, ours);

        u32 marker = LD16(record + 0xA);
        if (marker != UNSET_ID_FEDB) {
            /* other side not ready: give up after too many frames */
            u32 frames = LD16(state + 0x28) + 1;

            ST16(state + 0x28, frames);
            if ((s32)frames < LINK_WAIT_LIMIT)
                return menu_exit_cmp(frames, marker, UNSET_ID_FEDB, remaining,
                                     frames, LINK_WAIT_LIMIT);

            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812E08C chat =
                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E08C(0x40, records, state);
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

        ST8(state + 2, 0x14);
        ST8(state + 3, 0);
        ST8(state + 0x14, 0);

        call_camera_copyLinkStateToEnd_result_sub_812E08C cam = call_camera_copyLinkStateToEnd_sub_812E08C();

        ST16(state + 0x26, 0);
        ST16(cam.r0 + 8, 0);
        ST16(state + 0x2A, UNSET_ID_FEDC);
        ST16(cam.r0 + 0xA, UNSET_ID_FEDC);
        return menu_exit(cam.r0, UNSET_ID_FEDC, fade.r2, fade.r3, 0, cam.c, cam.v);
    }

    if ((s32)kind < 2) {
        /* open the follow-up window */
        ST8(state + 2, 8);
        ST8(state + 3, 0xC);

        u32 record = call_camera_copyLinkStateToEnd_sub_812E08C().r0;

        ST16(record + 8, 4);
        ST16(state + 0x26, 4);
        ST16(record + 0xA, LD16(state + 0x2A));

        call_battleSetSelectedWindow_result window = call_battleSetSelectedWindow(0x90, 1, 4);
        call_t3_renderTextByWindowId_result text = call_t3_renderTextByWindowId(window.r0, 1);

        ST16(state + 0x30, text.r0);

        call_sub_812EE78_result setup = call_sub_812EE78(1, state);
        call_battle_spawnSceneEStructRecords_812EDE4_result scene =
            call_battle_spawnSceneEStructRecords_812EDE4();

        return menu_exit(scene.r0, scene.r1, scene.r2, setup.r3, flag_value_sub_812E08C(scene.n, scene.z),
                         scene.c, scene.v);
    }

    if (kind == 0xFF) {
        if (LD8(state + 3) == 4) {
            ST8(state + 3, 0);
            call_sub_811A940_result_sub_812E08C anim = call_sub_811A940_sub_812E08C(0, 6);

            return menu_exit(anim.r0, anim.r1, anim.r2, anim.r3, flag_value_sub_812E08C(anim.n, anim.z),
                             anim.c, anim.v);
        }

        call_battle_applyObjOamAttrByIndex_result_sub_812E08C oam =
            call_battle_applyObjOamAttrByIndex_sub_812E08C(LD8(state + 0x15), 6);

        return menu_exit(oam.r0, oam.r1, oam.r2, oam.r3, flag_value_sub_812E08C(oam.n, oam.z),
                         oam.c, oam.v);
    }

    if (kind == 3) {
        call_sub_811A940_result_sub_812E08C anim = call_sub_811A940_sub_812E08C(1, 6);

        ST8(state + 3, 4);
        return menu_exit(4, anim.r1, anim.r2, anim.r3, 4, anim.c, anim.v);
    }

    if (kind == 4) {
        call_sub_811A940_result_sub_812E08C anim = call_sub_811A940_sub_812E08C(1, 6);

        ST8(state + 2, 0x18);
        ST8(state + 0x14, 0);
        ST16(state + 0x28, 0x78);
        return menu_exit(0x78, anim.r1, anim.r2, anim.r3, 0x78, anim.c, anim.v);
    }

    /* r2 still holds the marker from the record check */
    return menu_exit_cmp(kind, verdict.r1, UNSET_ID_FEDB, verdict.r3, kind, 4);
}

/* sub_812E08C(r5 = menu state) */
Next sub_812E08C(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkMenuExit out = update_link_menu(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_ADD(out.addA, out.addB);
    SET_FLAGS_NZ(out.flagResult);
    RETURN_TO_CALLER();
}

/* ── sub_812E264 ── */
/* Calls the table handler selected by the byte at record+3. The byte is used as a
 * raw byte offset into the table, not as an entry index, so entries sit at offsets 0 and 4. */

/* register form: calls a guest code address (mov lr, pc; bx rN) with R0 = entry and R1 = index,
 * matching the original's register state at the bx. */
static void call_code_address(u32 entry, u32 index) {
    GUEST_CALL_ADDR(entry);
}

static void call_selected_handler(u32 record) {
    u32 index = LD8(record + 3);
    u32 entry = LD32(A_off_812E278 + index);
    call_code_address(entry, index);
}

/* sub_812E264(r5 = record) -> handler's registers, flags and lr as the handler leaves them */
Next sub_812E264(void) {
    call_selected_handler(R5);
    RETURN_TO_CALLER();
}

/* ── sub_812E370 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812E370;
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
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812E370){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E370;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E370 call_camera_copyLinkStateToEnd_sub_812E370(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E370){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812E370(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E370(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E370;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E370 call_sub_81323B0_sub_812E370(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812E370){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812E370;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812E370 call_sub_803DD60_sub_812E370(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_sub_812E370){ R0, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_812E370;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_812E370 call_IsScreenFadeActive_sub_812E370(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_812E370){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_e_compareLinkStates_result;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result call_e_compareLinkStates(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result){ R0, R1, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E370;
/* register form: generated wrapper: sub_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E370 call_sub_812ED58_sub_812E370(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812ED58);
    return (call_sub_812ED58_result_sub_812E370){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* dispatchModeHandler results (bit values besides the two special codes) */
enum {
    MODE_WAIT       = 1,     /* nothing to do this frame */
    MODE_HAND_OFF   = 4,     /* handled entirely by sub_812ED58 */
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
static LinkWaitExit update_link_wait_state(u32 r3, u32 r4, u32 obj, u32 r6, u32 r8, u32 r9,
                                           u32 r11, u32 r12) {
    LinkWaitExit e;

    ST8(obj + 0x10, 0x13);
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
        ST16(camera.r0 + 8, LD16(obj + 0x26));
        ST16(camera.r0 + 0xA, LD16(obj + 0x2A));
        lastR0 = camera.r0;
        carry = camera.c;
        overflow = camera.v;
    }
    if (modeBits & MODE_ABORT_BIT) {
        e = exit_regs(lastR0, MODE_ABORT_BIT, mode.r2, mode.r3);
        exit_carry_overflow(&e, carry, overflow);
        e.flagValue = modeBits & MODE_ABORT_BIT;
        return e;
    }

    u32 linkState = call_link_getELinkStateAddress_803E8F8_sub_812E370();
    call_sub_81323B0_result_sub_812E370 found = call_sub_81323B0_sub_812E370(call_get_eLinkStateUnk38_sub_812E370(), obj);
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
        u32 ours = LD32(linkState + 0x1C);
        if (theirs != ours) {
            e = exit_regs(record, theirs, ours, unmatched);
            exit_compare(&e, theirs, ours);
            return e;
        }
        unmatched >>= 1;

        theirs = LD16(record + 2);
        ours = LD16(linkState + 0xA);
        if (theirs != ours) {
            e = exit_regs(record, theirs, ours, unmatched);
            exit_compare(&e, theirs, ours);
            return e;
        }
        unmatched >>= 1;
        record += RECORD_SIZE;
    } while ((s32)record <= (s32)lastRecord);

    if (unmatched != 0) {
        e = exit_regs(record, LD16(linkState + 0xA), LD16(linkState + 0xA), unmatched);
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
            ST8(obj + 2, 0x18);
            ST8(obj + 0x14, 0);
            ST16(obj + 0x28, 0x3C);
            e.r0 = 0x3C;
            e.flagValue = 0x3C;
        }
        return e;
    }

    /* otherwise the selected record must be tagged B, followed by a screen fade check */
    call_sub_803DD60_result_sub_812E370 side = call_sub_803DD60_sub_812E370();
    u32 selected = records;
    if (side.r0 != 0)
        selected += RECORD_SIZE;

    u32 tag = LD16(selected + 0xA);
    if (tag != RECORD_TAG_B) {
        e = exit_regs(side.r0, tag, RECORD_TAG_B, unmatched);
        exit_compare(&e, tag, RECORD_TAG_B);
        return e;
    }

    call_IsScreenFadeActive_result_sub_812E370 fade = call_IsScreenFadeActive_sub_812E370();
    if (fade.z) {
        e = exit_regs(fade.r0, fade.r1, RECORD_TAG_B, fade.r3);
        exit_carry_overflow(&e, fade.c, fade.v);
        e.flagValue = zero_sign_value(fade.z, fade.n);
        return e;
    }

    ST8(obj + 2, 4);
    ST8(obj + 0x14, 0);
    call_camera_copyLinkStateToEnd_result_sub_812E370 camera = call_camera_copyLinkStateToEnd_sub_812E370();
    ST16(obj + 0x26, 0);
    ST16(camera.r0 + 8, 0);
    ST16(obj + 0x2A, RECORD_TAG_B);
    ST16(camera.r0 + 0xA, RECORD_TAG_B);
    e = exit_regs(camera.r0, RECORD_TAG_B, RECORD_TAG_B, fade.r3);
    exit_carry_overflow(&e, camera.c, camera.v);
    e.flagValue = 0;
    return e;
}

Next sub_812E370(void) {
    LinkWaitExit result = update_link_wait_state(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── sub_812E440 ── */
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

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E440;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E440 call_camera_copyLinkStateToEnd_sub_812E440(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E440){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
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
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812E440(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return R0;
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_sub_812E440(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E440;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E440 call_sub_81323B0_sub_812E440(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812E440){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r2; } call_camera_readLinkConnectionType_result_sub_812E440;
/* register form: generated wrapper: camera_readLinkConnectionType has no typed C interface yet */
static inline call_camera_readLinkConnectionType_result_sub_812E440 call_camera_readLinkConnectionType_sub_812E440(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_readLinkConnectionType);
    return (call_camera_readLinkConnectionType_result_sub_812E440){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_812ED58_result_sub_812E440;
/* register form: generated wrapper: sub_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E440 call_sub_812ED58_sub_812E440(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812ED58);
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
static void animate_link_intro(u32 obj, u32 link) {
    s32 timer = LD16(obj + 0x28) - 1;

    if (timer == 0) {
        /* intro finished: announce ready with no id chosen */
        ST16(obj + 0x26, 0x20);
        ST16(link + 8, 0x20);
        ST16(link + 0xA, UNSET_ID);
        return;
    }
    ST16(obj + 0x28, timer);

    if (timer == 0x32) {
        call_sprite_makeUnscalableByIndex_sub_812E440(6);
        ST16(obj + 0x2E, 0);
    } else if (timer < 0x32) {
        u32 slide = LD16(obj + 0x2E) + 8;
        s32 x;

        ST16(obj + 0x2E, slide);

        /* sprite coming from the left stops at 0xB4 and gets its text */
        x = 0x3C + slide;
        if (x >= 0xB4) {
            u32 textId = LD16(obj + 0x2C) & 0x7FFF;
            ST16(obj + 0x30, call_t3_renderTextByWindowId_sub_812E440(textId, 0).r0);
            call_link_drawNameSprite(0);
            x = 0xB4;
        }
        call_sprite_setCoordinatesIfEntityExists(x, 0x44, 0);

        /* sprite coming from the right stops at 0x3C and gets its text */
        x = 0xB4 - LD16(obj + 0x2E);
        if (x <= 0x3C) {
            u32 textId = LD16(obj + 0x2A) & 0x7FFF;
            ST16(obj + 0x30, call_t3_renderTextByWindowId_sub_812E440(textId, 1).r0);
            call_link_drawNameSprite(1);
            x = 0x3C;
        }
        call_sprite_setCoordinatesIfEntityExists(x, 0x44, 1);
    }

    ST16(obj + 0x26, 0);
    ST16(link + 8, 0);
    ST16(link + 0xA, 0);
}

/* Once both received link packets agree with our state, advance the menu. */
static LinkWaitResult_sub_812E440 check_partner_ready(u32 obj) {
    u32 state = call_link_getELinkStateAddress_803E8F8_sub_812E440();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812E440();
    call_sub_81323B0_result_sub_812E440 found = call_sub_81323B0_sub_812E440(unk38, obj);
    u32 first = found.r0;
    u32 entry = first;
    u32 end;
    u32 remaining = 8;

    if (first == 0xFFFFFFFF)    /* no packets found */
        return result_of_cmp(first, 0xFFFFFFFF, found.r2, found.r3, first, 0xFFFFFFFF);

    /* two 0x10-byte packets must both match */
    end = first + 0x10;
    do {
        u32 ours, theirs;

        theirs = LD32(entry + 4);
        ours = LD32(state + 0x1C);
        if (theirs != ours)
            return result_of_cmp(first, theirs, ours, remaining, theirs, ours);
        remaining >>= 1;

        theirs = LD16(entry + 2);
        ours = LD16(state + 0xA);
        if (theirs != ours)
            return result_of_cmp(first, theirs, ours, remaining, theirs, ours);

        theirs = LD16(entry + 0xA);
        if (theirs != UNSET_ID)
            return result_of_cmp(first, theirs, UNSET_ID, remaining, theirs, UNSET_ID);
        remaining >>= 1;
        entry += 0x10;
    } while ((s32)entry <= (s32)end);

    if (remaining != 0) {
        LinkWaitResult_sub_812E440 res = { first, LD16(entry - 0x10 + 0xA), UNSET_ID, remaining,
                               remaining, entry, end };
        return res;
    }

    call_camera_readLinkConnectionType_result_sub_812E440 conn = call_camera_readLinkConnectionType_sub_812E440(entry);
    if (conn.r0 != 0x20)
        return result_of_cmp(conn.r0, conn.r1, conn.r2, remaining, conn.r0, 0x20);
    if (conn.r1 != 0x20)
        return result_of_cmp(conn.r0, conn.r1, conn.r2, remaining, conn.r1, 0x20);

    ST8(obj + 2, 0x2C);
    ST8(obj + 0xC, 0);
    ST8(obj + 3, 0);

    u32 idA = LD16(obj + 0x2A);
    u32 idB = LD16(obj + 0x2C);
    u32 message = 0x1E;
    if (idA != idB)
        message = 0x1C;
    ST8(obj + 0x10, message);

    LinkWaitResult_sub_812E440 res = result_of_cmp(idA, idB, message, remaining, idA, idB);
    if (idA != idB)
        res.signZero = message;
    return res;
}

/* Link menu step: run the link mode handler, then animate the intro and wait for the partner. */
static LinkWaitResult_sub_812E440 update_link_wait_sub_812E440(u32 r3, u32 r4, u32 obj, u32 r6,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    ST8(obj + 0x10, 0x19);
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
        u32 link = call_camera_copyLinkStateToEnd_sub_812E440().r0;

        if (mode.r0 & 8) {
            call_eStruct200BC30_getJumpOffset00_result_sub_812E440 jump = call_eStruct200BC30_getJumpOffset00_sub_812E440();
            if (jump.r0 == 0)
                return result_of_cmp(link, jump.r1, mode.r2, mode.r3, jump.r0, 0);
        }
        animate_link_intro(obj, link);
    }
    return check_partner_ready(obj);
}

Next sub_812E440(void) {
    LinkWaitResult_sub_812E440 res = update_link_wait_sub_812E440(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.flagA, res.flagB);
    SET_FLAGS_NZ(res.signZero);
    RETURN_TO_CALLER();
}

/* ── sub_812E584 ── */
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
static u32 dispatch_object_state(u32 object) {
    u32 state_index = LD8(object + OBJECT_STATE_OFFSET);
    u32 handler = off_812E598[state_index / sizeof(*off_812E598)];
    return call_state_handler(handler, state_index);
}

/* sub_812E584(r5 = object) -> r0..r12, lr as the handler left them */
Next sub_812E584(void) {
    R0 = dispatch_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_812E61C ── */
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
static void reset_link_and_fade(u32 ctx) {
    if (call_chatbox_mask_eFlags2009F38_sub_812E61C(8).z)
        return;

    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_812E61C().r0;
    u32 shouldRestart = call_rfu_shouldRestartWirelessLink_sub_812E61C();
    call_clearStruct200BC30_803EBAC_sub_812E61C();
    call_eStruct200BC30_setJumpOffset00_sub_812E61C(jumpOffset);
    call_eStruct200BC30_setByte01_sub_812E61C(shouldRestart);

    ST8(ctx + 0xC, 0xC);
    call_SetScreenFade_sub_812E61C(0xC, 0x10);
}

/* Thin adapter. Flags and r0..r3 are left by the last wrapper call that ran
 * (chatbox_mask on the early exit, SetScreenFade otherwise). */
Next sub_812E61C(void) {
    reset_link_and_fade(R5);
    RETURN_TO_CALLER();
}

/* ── sub_812E6CC ── */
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

/* sub_812E6CC: once the screen fade has finished, set up the battle scene.
 * If the link-play jump offset is nonzero, first stop RFU request mode.
 * Then init the scene, load entity graphics, and clear the 16-byte work buffer.
 * Finally, spawn the enemy records from the battle table.
 * Flags and result registers are left as the last callee set them, as in the original. */
static void battle_initSceneAfterFade(u32 scene, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Z set means the fade check failed, so leave the scene alone */
    if (call_IsScreenFadeActive_sub_812E6CC().z)
        return;

    if (call_eStruct200BC30_getJumpOffset00_sub_812E6CC().r0 != 0) {
        /* Link play active: stop RFU request mode and wait for it to finish */
        scene = call_rfu_REQ_stopMode_sub_812E6CC(r6, r7, r8, r9, r11, r12).r5;
        call_rfu_waitREQComplete_sub_812E6CC();
    }

    scene = call_battle_initScene_8129248_sub_812E6CC(scene).r5;
    scene = call_loadEntityJumpOffset00Gfx_812B530_sub_812E6CC(scene).r5;
    scene = call_sub_8132614_sub_812E6CC(scene).r5;

    /* Reset the scene state bytes at +3 and +0x1E of the scene object */
    ST8(scene + 3, 0x10);
    ST8(scene + 0x1E, 0);

    /* Clear the 16-byte battle work buffer (pointer is a fixed ROM literal) */
    call_ZeroFillByWord_sub_812E6CC(A_unk_20251A0, 0x10);
    call_screens3_loadBackgroundTiles_sub_812E6CC();

    /* Spawn the enemy records from the battle spawn table (fixed ROM literal) */
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_812E6CC(A_byte_8129150);
}

/* sub_812E6CC: thin adapter. Flags come from the last wrapper call, as in the original. */
Next sub_812E6CC(void) {
    battle_initSceneAfterFade(R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_812E7F4 ── */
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

typedef struct { u32 r0, r4; bool c, v; } call_camera_copyLinkStateToEnd_result_sub_812E7F4;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_sub_812E7F4 call_camera_copyLinkStateToEnd_sub_812E7F4(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_sub_812E7F4){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_sub_812E7F4(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812E7F4(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812E7F4;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812E7F4 call_sub_81323B0_sub_812E7F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812E7F4){ R0, R2, R3, R6 };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; } call_chatbox_mask_eFlags2009F38_result_sub_812E7F4;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_sub_812E7F4 call_chatbox_mask_eFlags2009F38_sub_812E7F4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_sub_812E7F4){ result, result == 0 };
}

typedef struct { u32 r2, r5; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R2, R5 };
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
/* register form: generated wrapper: sub_812ED58 has no typed C interface yet */
static inline call_sub_812ED58_result_sub_812E7F4 call_sub_812ED58_sub_812E7F4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_812ED58);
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
static LinkWaitResult_sub_812E7F4 update_link_wait_sub_812E7F4(u32 r3, u32 r4, u32 menu, u32 r6,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkWaitResult_sub_812E7F4 out;

    ST8(menu + MENU_LINK_MODE, 0x13);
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
        ST16(camera.r0 + 8, LD16(menu + MENU_CAMERA_X));
        ST16(camera.r0 + 0xA, 0x800);
        out.r0 = camera.r0;
        set_carry_overflow(&out, false, camera.v);
    }

    out.r1 = 8;
    if (status & 8) {
        out.nz_value = status & 8;
        return out;
    }

    u32 link_state = call_link_getELinkStateAddress_803E8F8_sub_812E7F4();
    u32 unk38 = call_get_eLinkStateUnk38_sub_812E7F4();
    call_sub_81323B0_result_sub_812E7F4 found = call_sub_81323B0_sub_812E7F4(unk38, menu);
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
        out.r2 = LD32(link_state + 0x1C);
        out.r3 = checks_left;
        if (out.r1 != out.r2) {
            set_compare_flags(&out, out.r1, out.r2);
            return out;
        }
        checks_left >>= 1;

        out.r1 = LD16(record + 2);
        out.r2 = LD16(link_state + 0xA);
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
    ST8(menu + MENU_STATE, 0x14);
    ST8(menu + MENU_SUBSTATE, 0);
    ST8(menu + MENU_FLAG_14, 0);

    call_camera_copyLinkStateToEnd_result_sub_812E7F4 camera = call_camera_copyLinkStateToEnd_sub_812E7F4();
    ST16(menu + MENU_CAMERA_X, 0);
    ST16(camera.r0 + 8, 0);
    ST16(menu + MENU_CAMERA_Y, 0xFEDC);
    ST16(camera.r0 + 0xA, 0xFEDC);

    out.r0 = camera.r0;
    out.r1 = 0xFEDC;
    out.r2 = fade.r2;
    out.r3 = fade.r3;
    set_carry_overflow(&out, camera.c, camera.v);
    out.nz_value = 0;
    return out;
}

Next sub_812E7F4(void) {
    LinkWaitResult_sub_812E7F4 out = update_link_wait_sub_812E7F4(R3, R4, R5, R6, R8, R9, R11, R12);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_ADD(out.cv_lhs, out.cv_rhs);
    SET_FLAGS_NZ(out.nz_value);
    RETURN_TO_CALLER();
}

/* ── sub_812E910 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r7; } call_sub_803DD60_result_sub_812E910;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812E910 call_sub_803DD60_sub_812E910(void) {
    GUEST_CALL(sub_803DD60);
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
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result call_sub_8046696(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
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
static sub_812E910_result setup_window_selection(u32 source, u32 state) {
    sub_812E910_result result;
    u16 firstValue = LD16(source + 0xA);
    u16 secondValue = LD16(source + 0x1A);

    /* the two values swap places depending on sub_803DD60 */
    if (call_sub_803DD60_sub_812E910().r0 != 0) {
        ST16(state + 0x2A, secondValue);
        ST16(state + 0x2C, firstValue);
    } else {
        ST16(state + 0x2A, firstValue);
        ST16(state + 0x2C, secondValue);
    }

    u32 camera = call_camera_copyLinkStateToEnd_sub_812E910().r0;
    ST16(camera + 0xA, 0xFEDB);
    ST16(state + 0x26, 0);
    ST16(camera + 8, 0);

    ST8(state + 2, 0x10);
    ST8(state + 0x15, 0);
    ST8(state + 3, 0);
    ST16(state + 0x28, 0);

    u32 window = call_battleSetSelectedWindow_sub_812E910(LD16(state + 0x2C), 1, 4).r0;
    u32 textResult = call_t3_renderTextByWindowId_sub_812E910(window, 1).r0;
    ST16(state + 0x30, textResult);
    run_loc_812EE38(1);

    u16 shownValue = LD16(state + 0x2A);
    u16 selectedValue = LD16(state + 0x2C);

    if (shownValue == selectedValue && shownValue == 0x90) {
        ST8(state + 2, 0x28);
        ST8(state + 3, 0);
        u32 stateAfterScript =
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812E910(0x3C, source, state).r5;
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

/* sub_812E910(r4 = source, r5 = state) -> r0, r1, flags */
Next sub_812E910(void) {
    sub_812E910_result result = setup_window_selection(R4, R5);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}
