/*
 * asm01.c: readable functions of bn6f asm01.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_resetPrinterState_801FE00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

enum {
    NO_CHARACTER_SLOT = 0xFF,
    LINK_TRANSFER_BUFFER_BYTES = 0x200,
    BUFFER_203CBE0_BYTES = 0x100
};

/* Reset the chatbox printer state: clear the pending word at eStruct203F7D8 and
 * the printer flags, mark the character slot as empty, then zero-fill the link
 * transfer buffer and the buffer at dword_203CBE0. */
static void reset_printer_state(void) {
    /* the four bytes of the struct are cleared with a single word write */
    *(u32 *)&eStruct203F7D8 = 0;
    eFlags2036782 = 0;
    byte_2036784 = NO_CHARACTER_SLOT;
    call_ZeroFillByEightWords(A_battleLinkTransferBuffer, LINK_TRANSFER_BUFFER_BYTES);
    call_ZeroFillByEightWords(A_dword_203CBE0, BUFFER_203CBE0_BYTES);
}

Next chatbox_resetPrinterState_801FE00(void) {
    reset_printer_state();
    RETURN_TO_CALLER();
}

/* ── battle_startOrRestartEffectsOverlay_801FE24 ── */
/* Arguments of the link setup made by start_link_session. */
enum {
    LINK_CLEAR_BYTES = 0x10,         /* bytes the link setup zero-fills in each of its two buffers */
    EFFECTS_LINK_SETTING = 2,        /* third setup argument; meaning not yet known */
    EFFECT_BIT_RECONFIGURE = 8,      /* battle effect bit: reconfigure without a link reset */
    EFFECTS_MODE_START = 5,          /* setup mode: fresh start after a link reset */
};

void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

void reset_link_state_for_new_use(u32 value);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88(u32 value) {
    reset_link_state_for_new_use(value);
}

/* Starts or restarts the battle-effects overlay's link session. The three state
 * values (camera state block and two buffers) go back out unchanged. */
SessionState start_link_session(u32 camera_state, u32 buffer_a, u32 buffer_b) {
    SessionState out = { camera_state, buffer_a, buffer_b };

    if (call_GetBattleEffects() & EFFECT_BIT_RECONFIGURE) {
        /* Reconfigure in place, keeping the link state (restart mode 0). */
        camera_init_sub_803DCE8(LINK_CLEAR_BYTES, 0, EFFECTS_LINK_SETTING, 0);
    } else {
        /* Nothing to do unless the link-state check reports a nonzero result. */
        if (call_notZero_eByte200AD04())
            return out;
        call_eLinkState_ResetForNewUse_803DE88(0);
        camera_init_sub_803DCE8(LINK_CLEAR_BYTES, 0, EFFECTS_LINK_SETTING, EFFECTS_MODE_START);
    }

    /* Mark the session as started. */
    eStruct203F7D8.Unk_00 = 1;
    return out;
}

/* battle_startOrRestartEffectsOverlay_801FE24: the three state values in, the same three out. */
Next battle_startOrRestartEffectsOverlay_801FE24(void) {
    SessionState state = start_link_session(R5, R6, R7);
    R5 = state.camera_state;
    R6 = state.buffer_a;
    R7 = state.buffer_b;
    RETURN_TO_CALLER();
}

/* ── battle_getSubstateFinishedFlag_801FE5E ── */
/* battle_getSubstateFinishedFlag_801FE5E: 0801FE5E-0801FE64 THUMB, bn6f asm01.s:66
 * Returns the substate-finished byte and the address of its struct.
 * Flags and other registers are not touched. */

SubstateFinishedRead read_substate_finished_flag(void) {
    SubstateFinishedRead read;
    read.struct_addr = A_eStruct203F7D8;
    read.finished = eStruct203F7D8.Unk_00;
    return read;
}

/* battle_getSubstateFinishedFlag_801FE5E: returns the finished flag and the struct address */
Next battle_getSubstateFinishedFlag_801FE5E(void) {
    SubstateFinishedRead read = read_substate_finished_flag();
    R0 = read.finished;
    R3 = read.struct_addr;
    RETURN_TO_CALLER();
}

/* ── battle_clearSubstateFlag_801FE64 ── */
/* Clear the battle substate flag byte. Returns the flag's address for the caller. */
u32 clear_substate_flag(void) {
    eStruct203F7D8.Unk_00 = 0;
    return A_eStruct203F7D8;
}

Next battle_clearSubstateFlag_801FE64(void) {
    clear_substate_flag();
    RETURN_TO_CALLER();
}

/* ── battle_updateCustomGauge_801FE6C ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 get_battle_effects_GetBattleEffects(void);
TimerEnableRead read_timer_enable_flag(u8 index);
LinkUpdateResult_battle_updateLinkState_803DEB4 update_link_state_battle_updateLinkState_803DEB4(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    STEP_DEFAULT = 2,                  /* not busy; nothing decided yet */
    STEP_BUSY = 4,                     /* a transition step is in flight */
    GAUGE_EVENT_FLAG = 0x172D,         /* event flag that selects the gauge's branch */
    GAUGE_BATTLE_EFFECT = 8,           /* battle-effects bit tested by the gauge */
    SECOND_TIMER_FLAG_INDEX = 3,       /* second timer-enable byte of the handshake */
    DEFAULT_BLOCK_BYTES = 0x10         /* size of each default block copied on first use */
};

/* One step of the Custom Gauge state machine. Saves the previous step, forces STEP_DEFAULT, then
 * either copies the defaults (first time) or picks the next step from the event flag and the
 * battle effects. `flag_address` receives the address of the tested flag byte, or keeps
 * `entry_flag_address` when no flag is tested. `link` receives the link-state update's result;
 * the copy path leaves the block size in its last member. */
static void update_gauge_step(u32 game_state, u32 caller_value_a, u32 caller_value_b,
                              u32 caller_value_c, u32 caller_value_d, u32 entry_flag_address,
                              u32 *flag_address,
                              LinkUpdateResult_battle_updateLinkState_803DEB4 *link) {
    u8 previous_step = eStruct203F7D8.Unk_01;
    eStruct203F7D8.Unk_01 = STEP_DEFAULT;

    if (eStruct203F7D8.Unk_00 == 0) {
        /* First-time init: copy the default block into both per-step buffers. */
        copy_words_CopyWords(A_eStruct2036780, A_unk_20399F0, DEFAULT_BLOCK_BYTES);
        copy_words_CopyWords(A_eStruct2036780, A_unk_2039A00, DEFAULT_BLOCK_BYTES);
        *flag_address = entry_flag_address;
        *link = (LinkUpdateResult_battle_updateLinkState_803DEB4){ 0, 0, DEFAULT_BLOCK_BYTES };
        return;
    }

    EventFlagByte flag = story_flag_test_from_immediate(GAUGE_EVENT_FLAG >> 8, GAUGE_EVENT_FLAG & 0xFF);
    *flag_address = flag.address;

    if ((flag.value & flag.mask) == 0) {
        /* Event flag clear: with the battle effect set, restore the saved step; otherwise the
         * link-state update chooses it. */
        if (get_battle_effects_GetBattleEffects() & GAUGE_BATTLE_EFFECT) {
            eStruct203F7D8.Unk_01 = previous_step;
            (void)eStruct203F7D8.Unk_01;
        } else {
            *link = update_link_state_battle_updateLinkState_803DEB4(
                A_eStruct203F7D8, game_state, caller_value_a, caller_value_b,
                caller_value_c, caller_value_d);
            eStruct203F7D8.Unk_01 = link->status;
        }
        return;
    }

    /* Event flag set: restore the previous step, and only go on from the default step. */
    eStruct203F7D8.Unk_01 = previous_step;
    if (eStruct203F7D8.Unk_01 != STEP_DEFAULT)
        return;

    if (!(get_battle_effects_GetBattleEffects() & GAUGE_BATTLE_EFFECT))
        return;

    /* Unless both timer-enable bytes are 1, commit the busy step. */
    if (read_timer_enable_flag(0).flag_value == 1 &&
        read_timer_enable_flag(SECOND_TIMER_FLAG_INDEX).flag_value == 1)
        return;
    eStruct203F7D8.Unk_01 = STEP_BUSY;
}

Next battle_updateCustomGauge_801FE6C(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult_battle_updateLinkState_803DEB4 link = { 0, 0, R2 };
    update_gauge_step(R5, R8, R9, R11, R12, R3, &R3, &link);
    R2 = link.r2;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── eStruct203F7D8_getUnk01 ── */
/* eStruct203F7D8_getUnk01: returns the byte at offset 1 of the eStruct203F7D8 block.
 * Returns the byte zero-extended in r0. */
u32 get_eStruct203F7D8_unk01(void) {
    return eStruct203F7D8.Unk_01;
}

/* eStruct203F7D8_getUnk01(lr) -> r0 */
Next eStruct203F7D8_getUnk01(void) {
    R0 = get_eStruct203F7D8_unk01();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_dispatchStateHandler_801FEEE ── */
JumpOffsetResult read_jump_offset00(void);
void battle_link_exchange(u32 mode);
BattleLinkUpdateResult update_battle_link(S203CBE0 *mode, Struct203F7D8 *link, S203CBE0 *previousSource, u32 previousSlot);

/* byte offsets into the handler jump table */
enum {
    HANDLER_EXCHANGE = 0x0,
    HANDLER_UPDATE = 0x4,
    HANDLER_UPDATE_ALT = 0x8,
    HANDLER_EXCHANGE_ALT = 0xC
};

/* Runs the link handler for the current state of the 200BC30 record: its first byte is the offset into the
 * handler jump table. The mode is passed through. The handler slot receives the address of the selected
 * handler, or the slot value the link update hands back. */
static void run_state_handler(S203CBE0 *mode, Struct203F7D8 *link, u32 *handlerSlot) {
    u32 jumpOffset = read_jump_offset00().offset_byte;
    u32 handler = off_801FF08[jumpOffset / sizeof(*off_801FF08)]; /* Handler jump table */

    *handlerSlot = handler;
    switch (jumpOffset) {
    case HANDLER_EXCHANGE:
    case HANDLER_EXCHANGE_ALT:
        battle_link_exchange((u32)(uintptr_t)mode);
        break;
    case HANDLER_UPDATE:
    case HANDLER_UPDATE_ALT:
        *handlerSlot = update_battle_link(mode, link, (S203CBE0 *)off_801FF08, handler).slot;
        break;
    default: /* past the table: out of domain */
        break;
    }
}

/* Entry for callers that supply only the mode: they have no link record to hand on. */
void dispatch_state_handler(S203CBE0 *ctx) {
    u32 handlerSlot;
    run_state_handler(ctx, NULL, &handlerSlot);
}

/* eStruct200BC30_dispatchStateHandler_801FEEE: r0 = context -> handler runs, r0 clobbered */
Next eStruct200BC30_dispatchStateHandler_801FEEE(void) {
    u32 savedLink = R4, savedPacket = R5;
    run_state_handler(G(S203CBE0, R0), G(Struct203F7D8, R4), &R2);
    R4 = savedLink;
    R5 = savedPacket;
    RETURN_TO_CALLER();
}

/* ── battle_exchangeLinkPackets_801FF18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool v; } call_input_recordStateChangeForEntry_800A0D6_result;
/* register form: generated wrapper: input_recordStateChangeForEntry_800A0D6 has no typed C interface yet */
static inline call_input_recordStateChangeForEntry_800A0D6_result call_input_recordStateChangeForEntry_800A0D6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(input_recordStateChangeForEntry_800A0D6);
    return (call_input_recordStateChangeForEntry_800A0D6_result){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r4, r5; bool c, v; } call_link_getSlotState_803F740_result;
/* register form: generated wrapper: link_getSlotState_803F740 has no typed C interface yet */
static inline call_link_getSlotState_803F740_result call_link_getSlotState_803F740(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;    /* the callee leaves r2 as it was when the link mode has no slot table */
    GUEST_CALL(link_getSlotState_803F740);
    return (call_link_getSlotState_803F740_result){ R0, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 link_is_connected(void);
/* generated wrapper: net_isLinkConnected_803EA2C calls its typed function link_is_connected directly (C values, no guest registers) */
static inline u32 call_net_isLinkConnected_803EA2C(void) {
    return link_is_connected();
}

/* Battle-link per-frame exchange: when the mode is 2, handle both players'
 * received packets, then record our own held buttons, state flags and slot
 * state in the outgoing packet. r2/r3 are left behind by the callees; r2 is
 * the masked state bits (0) when player 1's packet carries none, and
 * link_getSlotState_803F740 keeps it when the link mode has no slot table. */
void battle_link_exchange(u32 mode) {
    Struct203F7D8 *linkState; Rec_unk_20399F0 *recvBase; BattleState *battleState; u32 transferBuf, info, held, idx, counter;
    u32 left_r2 = 0;    /* the original's r2 when it calls link_getSlotState_803F740 */

    if (mode != 2)
        return;

    linkState = &eStruct203F7D8;
    recvBase = unk_20399F0;
    battleState = eToolkit.BattleStatePtr;
    transferBuf = A_battleLinkTransferBuffer;

    /* Packet from player 0 */
    info = recvBase->unk_02;
    if (info & 0xFC00) {
        call_input_recordStateChangeForEntry_800A0D6(0, info);
        battleState->Player0StateFlags = recvBase->unk_06;
        unk_2036120.unk_2C = recvBase->unk_0C;
        idx = recvBase->unk_04;
        if ((s32)idx >= 0)
            ST32(transferBuf + (idx << 2), recvBase->unk_08);
    }

    /* Packet from player 1 */
    recvBase += 1;
    transferBuf = A_dword_203F5A0;
    info = linkState->Unk_00;
    if (info != 0)
        info = recvBase->unk_02;
    if (linkState->Unk_00 == 0 || (info & 0xFC00)) {
        left_r2 = call_input_recordStateChangeForEntry_800A0D6(1, info).r2;
        battleState->PendingFieldChange = recvBase->unk_06;
        unk_20362F0.unk_2C = recvBase->unk_0C;
        idx = recvBase->unk_04;
        if ((s32)idx >= 0)
            ST32(transferBuf + (idx << 2), recvBase->unk_08);
    }

    /* Build our outgoing packet */
    Rec_eStruct2036780 *out = &eStruct2036780;
    held = eToolkit.JoypadPtr->Held;
    out->unk_02 = held;
    out->unk_06 = eToolkit.BattleStatePtr->StateFlags;
    {
        call_link_getSlotState_803F740_result slot = call_link_getSlotState_803F740(4, left_r2);
        out->unk_0C = slot.r0;
    }

    if (linkState->LinkSendFlags & 1) {
        if (call_net_isLinkConnected_803EA2C() != 0)
            return;
        counter = (u32)(s8)linkState->SendCountdown - 1;
        linkState->SendCountdown = counter;
        if ((s32)counter >= 0) {
            /* Send the next queued word */
            out->unk_04 = counter;
            out->unk_08 = LD32(A_dword_203CBE0 + (counter << 2));
            return;
        }
    }

    /* Nothing queued: clear the pending flag and send "no entry" */
    linkState->LinkSendFlags = linkState->LinkSendFlags & ~1u;
    out->unk_04 = 0xFF;
}

/* battle_exchangeLinkPackets_801FF18(r0 = mode, r10 = toolkit pointer) -> r2, r3 (left by the callees) */
Next battle_exchangeLinkPackets_801FF18(void) {
    battle_link_exchange(R0);
    RETURN_TO_CALLER();
}

/* ── sub_801FFD6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_input_recordStateChangeForEntry_800A0D6_result_sub_801FFD6;
/* register form: generated wrapper: input_recordStateChangeForEntry_800A0D6 has no typed C interface yet */
static inline call_input_recordStateChangeForEntry_800A0D6_result_sub_801FFD6 call_input_recordStateChangeForEntry_800A0D6_sub_801FFD6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(input_recordStateChangeForEntry_800A0D6);
    return (call_input_recordStateChangeForEntry_800A0D6_result_sub_801FFD6){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

ModeLookupResult mode_table_lookup(u32 index);
typedef struct { u32 value; u32 value2; bool c; bool v; } call_link_getSlotState_803F740_result_sub_801FFD6;
/* generated wrapper: link_getSlotState_803F740 calls its typed function mode_table_lookup directly (C values, no guest registers) */
static inline call_link_getSlotState_803F740_result_sub_801FFD6 call_link_getSlotState_803F740_sub_801FFD6(u32 index) {
    ModeLookupResult result = mode_table_lookup(index);
    return (call_link_getSlotState_803F740_result_sub_801FFD6){ result.r0, result.r2, (u32)result.entry >= (u32)0xFF, ((((u32)result.entry ^ (u32)0xFF) & ((u32)result.entry ^ ((u32)result.entry - (u32)0xFF))) >> 31) != 0 };
}


/* Apply a player's input and any accompanying transfer word. */
static u32 apply_battle_link_entry(u32 player, Rec_unk_20399F0 *entry, u32 input,
                                   u8 *field, u32 playerState, u32 buffer,
                                   BattleLinkUpdateResult *result) {
    call_input_recordStateChangeForEntry_800A0D6_result_sub_801FFD6 change =
        call_input_recordStateChangeForEntry_800A0D6_sub_801FFD6(player, input);

    ST8((u32)(uintptr_t)field, LD8((u32)(uintptr_t)entry + 6));
    ST16(playerState + 0x2C, LD16((u32)(uintptr_t)entry + 0xC));

    s32 index = LDS8((u32)(uintptr_t)entry + 4);
    u32 offset = (u32)index;
    bool carry = change.c;

    /* The signed branch after TST retains the input routine's overflow. */
    if ((index < 0) == change.v) {
        carry = (offset & 0x40000000u) != 0;
        offset <<= 2;
        ST32(buffer + offset, LD32((u32)(uintptr_t)entry + 8));
    }

    /* Reproduce carry and overflow independently of the final TST. */
    result->compareLeft = change.v ? (carry ? 0x80000000u : 0x7FFFFFFFu)
                                   : (carry ? 1u : 0u);
    result->compareRight = change.v && !carry ? 0xFFFFFFFFu : 1u;
    return offset;
}

BattleLinkUpdateResult update_battle_link(S203CBE0 *mode, Struct203F7D8 *link,
                                                 S203CBE0 *previousSource,
                                                 u32 previousSlot) {
    BattleLinkUpdateResult result = {
        (u32)(uintptr_t)mode, previousSource, previousSlot, (u32)(uintptr_t)mode - 1, (u32)(uintptr_t)mode, 1
    };

    if ((u32)(uintptr_t)mode == 1)
        return result;

    if (!((u32)(uintptr_t)mode & 8)) {
        u32 battle = LD32(A_eToolkit + oToolkit_BattleStatePtr);
        u32 entry = A_unk_20399F0;
        u32 input = LD16(entry + 2);
        link = &eStruct203F7D8;

        if (input & 0xFC00) {
            result.value = apply_battle_link_entry(
                0, G(Rec_unk_20399F0, entry), input, G(u8, battle + oBattleState_Player0StateFlags),
                A_unk_2036120, A_battleLinkTransferBuffer, &result);
        }

        entry += 0x10;
        result.compareLeft = 0;
        result.compareRight = 1;

        /* An inactive link supplies an empty input for player two. */
        bool active = LD8((u32)(uintptr_t)link) != 0;
        input = active ? LD16(entry + 2) : 0;
        if (!active || (input & 0xFC00)) {
            result.value = apply_battle_link_entry(
                1, G(Rec_unk_20399F0, entry), input, G(u8, battle + oBattleState_PendingFieldChange),
                A_unk_20362F0, A_dword_203F5A0, &result);
        }
    }

    if ((u32)(uintptr_t)mode & 0x10) {
        result.source = mode;
        result.slot = 0x10;
        result.flagValue = 0x10;
        return result;
    }

    /* Build the outgoing packet from the local battle state. */
    Rec_eStruct2036780 *packet = &eStruct2036780;
    Joypad *joypad = G(Joypad, LD32(A_eToolkit + oToolkit_JoypadPtr));
    ST16((u32)(uintptr_t)packet + 2, LD16((u32)(uintptr_t)joypad + oJoypad_Held));

    BattleState *battle = G(BattleState, LD32(A_eToolkit + oToolkit_BattleStatePtr));
    ST8((u32)(uintptr_t)packet + 6, LD8((u32)(uintptr_t)battle + oBattleState_StateFlags));

    call_link_getSlotState_803F740_result_sub_801FFD6 slot =
        call_link_getSlotState_803F740_sub_801FFD6(4);
    ST16((u32)(uintptr_t)packet + 0xC, slot.value);
    result.slot = slot.value2;
    result.compareLeft = slot.v ? (slot.c ? 0x80000000u : 0x7FFFFFFFu)
                                : (slot.c ? 1u : 0u);
    result.compareRight = slot.v && !slot.c ? 0xFFFFFFFFu : 1u;

    /* Send queued words in descending index order. */
    if (LD8((u32)(uintptr_t)link + 2) & 1) {
        s32 count = LDS8((u32)(uintptr_t)link + 3);
        s32 index = count - 1;
        ST8((u32)(uintptr_t)link + 3, index);
        result.compareLeft = (u32)count;
        result.compareRight = 1;

        if (index >= 0) {
            ST8((u32)(uintptr_t)packet + 4, index);
            u32 offset = (u32)index * 4;
            result.source = &dword_203CBE0;
            result.value = LD32((u32)(uintptr_t)result.source + offset);
            ST32((u32)(uintptr_t)packet + 8, result.value);
            result.flagValue = offset;
            result.compareLeft = 0;
            return result;
        }
    }

    /* No transfer word remains for this packet. */
    ST8((u32)(uintptr_t)link + 2, LD8((u32)(uintptr_t)link + 2) & ~1u);
    ST8((u32)(uintptr_t)packet + 4, 0xFF);
    result.value = 0xFF;
    result.source = G(S203CBE0, 1);
    result.flagValue = 0xFF;
    return result;
}

Next sub_801FFD6(void) {
    u32 savedLink = R4, savedPacket = R5;
    BattleLinkUpdateResult result = update_battle_link(G(S203CBE0, R0), G(Struct203F7D8, R4), G(S203CBE0, R1), R2);
    R0 = result.value;
    R1 = (u32)(uintptr_t)result.source;
    R2 = result.slot, R4 = savedLink, R5 = savedPacket;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_requestSetBattleMode_80200A4 ── */
/* Set the "value" byte of eStruct203F7D8 and OR the "flags" byte with 1.
 * Returns 1 in r1, leaves r3 pointing at eStruct203F7D8. */
void set_struct_byte_and_flag(u8 value) {
    eStruct203F7D8.SendCountdown = value;
    eStruct203F7D8.LinkSendFlags = eStruct203F7D8.LinkSendFlags | 1;
}

Next battle_requestSetBattleMode_80200A4(void) {
    set_struct_byte_and_flag((u8)R0);
    R1 = 1;
    R3 = A_eStruct203F7D8;
    RETURN_TO_CALLER();
}

/* ── eStruct2038160_clearStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero-fill the eStruct2038160 block: 4 bytes (one word) at its address. */
static void clear_eStruct2038160(void) {
    call_ZeroFillByWord(A_eStruct2038160, ZERO_FILL_ONE_WORD_FIELD);
}

/* eStruct2038160_clearStruct: no inputs or outputs. */
Next eStruct2038160_clearStruct(void) {
    clear_eStruct2038160();
    RETURN_TO_CALLER();
}

/* ── battleObject_checkTerminateFlagAndDispatch_8020140 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline bool call_test0x200bc50_0x5_813D60C(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return result.value == 0;
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_battleObject_checkTerminateFlagAndDispatch_8020140(void) {
    return read_jump_offset00().offset_byte;
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_sub_813D66C_result;
/* register form: generated wrapper: callSub8147B3C_813D66C has no typed C interface yet */
static inline call_sub_813D66C_result call_sub_813D66C(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(callSub8147B3C_813D66C);
    return (call_sub_813D66C_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_803C620_result;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result call_dispatch_803C620(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result){ R0, R2, R3, R4, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value eStruct200BC30_getJumpOffset00 reports while the battle is in its terminate state. */
#define BATTLE_JUMP_OFFSET_TERMINATE 0xC

/* Opaque battle-context registers that callSub8147B3C_813D66C / dispatch_803C620 pass between them. */
typedef struct {
    u32 r4, r5, r6, r8, r9, r11, r12;
} BattleContextRegs;

/* If the battle-terminate flag is set and the battle state is the terminate state,
 * run callSub8147B3C_813D66C, then dispatch_803C620. Store the dispatcher's result in the
 * BattleTerminate01 byte of eStruct2038160.
 * Every other register result is whatever those callees leave behind. */
static void check_terminate_flag_and_dispatch(BattleContextRegs ctx) {
    if (call_test0x200bc50_0x5_813D60C())                  /* terminate flag clear */
        return;
    if (call_eStruct200BC30_getJumpOffset00_battleObject_checkTerminateFlagAndDispatch_8020140() != BATTLE_JUMP_OFFSET_TERMINATE)
        return;

    /* callSub8147B3C_813D66C receives r7 = eStruct2038160 */
    call_sub_813D66C_result prep = call_sub_813D66C(ctx.r4, ctx.r5, ctx.r6, A_eStruct2038160,
                                                    ctx.r8, ctx.r9, ctx.r11, ctx.r12);
    call_dispatch_803C620_result result = call_dispatch_803C620(prep.r2, prep.r4, prep.r5, prep.r6,
                                                                prep.r8, prep.r9, prep.r11, prep.r12);
    eStruct2038160_BattleTerminate01 = result.r0;
}

/* battleObject_checkTerminateFlagAndDispatch_8020140(battle context in r4-r6, r8-r12) */
Next battleObject_checkTerminateFlagAndDispatch_8020140(void) {
    /* register form: the original pushes and pops r7. The callSub8147B3C_813D66C wrapper loads
     * r7 with eStruct2038160, so the caller's r7 must be put back afterwards. */
    u32 saved_r7 = R7;
    check_terminate_flag_and_dispatch((BattleContextRegs){ R4, R5, R6, R8, R9, R11, R12 });
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── eStruct2038160_getBattleTerminate01 ── */
/* Read the battle termination flag. */
static u8 get_battle_terminate_01(void) {
    return eStruct2038160_BattleTerminate01;
}

Next eStruct2038160_getBattleTerminate01(void) {
    R0 = get_battle_terminate_01();
    RETURN_TO_CALLER();
}
