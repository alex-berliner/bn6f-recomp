/*
 * battle/battle_state.c
 * Pause, time stop, alive actors, win and loss flags, and the folder and hand at the start of a battle.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── fifo_resetWriteCounter_800A01C ── */
/* Clear the FIFO write counter at byte_3000EA8. Returns 0, the value the
 * original leaves behind (its mov of #0). */
u32 fifo_clearWriteCounter(void) {
    byte_3000EA8 = 0;
    return 0;
}

Next fifo_resetWriteCounter_800A01C(void) {
    fifo_clearWriteCounter();
    RETURN_TO_CALLER();
}

/* ── PauseBattle ── */
/* Set the battle-paused flag in the game state. */

PauseBattleResult pause_battle(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattlePaused = 1;
    PauseBattleResult result = {1, (uintptr_t)game_state};
    return result;
}

Next PauseBattle(void) {
    PauseBattleResult result = pause_battle();
    RETURN_TO_CALLER();
}

/* ── UnpauseBattle ── */
/* Clears the battle-paused flag in the game state that the toolkit points to. */
void clear_battle_paused(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattlePaused = 0;
}

/* UnpauseBattle: r10 = toolkit pointer. No outputs; r0/r1 and the flags are clobbered. */
Next UnpauseBattle(void) {
    clear_battle_paused();
    RETURN_TO_CALLER();
}

/* ── battle_isPaused ── */
/* Result of reading the battle pause flag from the game state. */

/* Read the paused byte of the current game state. */
BattlePauseQuery query_battle_paused(void) {
    BattlePauseQuery q;
    q.game_state = eToolkit.GameStatePtr;
    q.paused = q.game_state->BattlePaused;
    return q;
}

/* battle_isPaused() -> r0 = paused flag, r1 = game state; flags NZ from r0 */
Next battle_isPaused(void) {
    BattlePauseQuery q = query_battle_paused();
    R0 = q.paused;
    R1 = (u32)(uintptr_t)q.game_state; /* guest address of the game state, for the caller */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_checkFlowAdvanceFlags_800A046 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
typedef struct {
    u32 BattleOver;
    u32 AuxValue;
} call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046
call_battle_isBattleOver_battle_checkFlowAdvanceFlags_800A046(void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046){result.result,
                                                                                  (u32)(uintptr_t)result.battleState};
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStop_battle_checkFlowAdvanceFlags_800A046(void) {
    return battle_time_stop_flag();
}

/* Ready flag in the battle work halfwords: bit 3. */
enum { FLOW_READY_FLAG = 8 };

/* Result value when the gate is closed (battle over, time stopped, or neither ready flag set). */
enum { FLOW_GATE_CLOSED = 0xFF };

/* battle_checkFlowAdvanceFlags_800A046: returns FLOW_GATE_CLOSED if the battle is over or time is stopped.
 * Otherwise returns 0 if the ready flag is set in the halfword at 0x2036824, 1 if it is set in
 * the halfword at 0x203682C, and FLOW_GATE_CLOSED if neither is set.
 * On the early-exit paths the flag bit keeps the caller's value. */

FlowAdvanceResult check_flow_advance_flags(u32 closed_gate_value) {
    call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046 over =
        call_battle_isBattleOver_battle_checkFlowAdvanceFlags_800A046();
    /* Early exits keep the values the callees left behind. */
    FlowAdvanceResult res = {FLOW_GATE_CLOSED, closed_gate_value, over.AuxValue};

    if (over.BattleOver != 0) { /* battle is over */
        return res;
    }
    if (call_battle_isTimeStop_battle_checkFlowAdvanceFlags_800A046() != 0) { /* time is stopped */
        return res;
    }

    res.WorkAddr = A_dword_2036820;
    res.FlagBit = FLOW_READY_FLAG;

    if (dword_2036824.unk_00_u16 & FLOW_READY_FLAG) {
        res.Value = 0;
        return res;
    }
    if (dword_203682C.unk_00_u16 & FLOW_READY_FLAG) {
        res.Value = 1;
    }
    return res;
}

/* battle_checkFlowAdvanceFlags_800A046: thin adapter over check_flow_advance_flags. */
Next battle_checkFlowAdvanceFlags_800A046(void) {
    FlowAdvanceResult res = check_flow_advance_flags(R2);
    R0 = res.Value;
    R2 = res.FlagBit;
    R3 = res.WorkAddr;
    RETURN_TO_CALLER();
}

/* ── getRecordFlagBit3 ── */
/* getRecordFlagBit3: 0800A07C-0800A098 THUMB, bn6f asm00_1.s:15991 */

enum {
    RECORD_SIZE = 8,          /* bytes per record entry */
    RECORD_FLAG_BIT3 = 1 << 3 /* the tested bit of the record's flag halfword */
};

/* Look up one record entry and test bit 3 of its flag halfword. */
RecordFlagRead read_record_flag(u32 index) {
    RecordFlagRead rd;
    rd.entry_offset = index * RECORD_SIZE;
    rd.entry = (Rec_RecordFlagRead_entry *)&dword_2036820[index];
    rd.flags = rd.entry->unk_04;
    rd.bit3_set = (rd.flags & RECORD_FLAG_BIT3) != 0;
    return rd;
}

/* getRecordFlagBit3(r0 = record index) -> r0 = 1 if bit 3 is set, else 0. */
Next getRecordFlagBit3(void) {
    RecordFlagRead rd = read_record_flag(R0);
    R0 = rd.bit3_set;
    R2 = RECORD_FLAG_BIT3;
    R3 = (u32)(uintptr_t)rd.entry;
    RETURN_TO_CALLER();
}

/* ── battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Battle flag bit that marks the battle as blocked, tested by this check. */
enum { PAUSE_FLAGS_BLOCK_BIT = 0x20 };

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4
call_battle_isTimeStop_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4){4, result == 0};
}

BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 paused_flag;
    u32 value;
} call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4
call_battle_isPaused_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4){
        result.paused, (u32)(uintptr_t)result.game_state};
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    return battle_get_flags();
}

/* Result of the pause/flags check: blocked = 1 if the battle is time-stopped, paused,
 * or has the blocking flag set, else 0. secondary is the value left by the last call
 * (or the blocking mask on the flag-test path). */

PauseFlagCheckResult battle_pause_flag_check(void) {
    PauseFlagCheckResult out;

    /* Time stop active (Z clear): the battle counts as blocked. */
    call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 time_stop =
        call_battle_isTimeStop_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4();
    if (!time_stop.z) {
        out.blocked = 1;
        out.secondary = time_stop.value;
        return out;
    }

    /* Not paused: the check passes with no block. */
    call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 paused =
        call_battle_isPaused_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4();
    if (paused.paused_flag == 0) {
        out.blocked = 1;
        out.secondary = paused.value;
        return out;
    }

    /* Blocked only if the blocking flag bit is set. The bit is also the secondary value on this path. */
    u32 flags = call_battle_getFlags_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4();
    out.secondary = PAUSE_FLAGS_BLOCK_BIT;
    out.blocked = (flags & PAUSE_FLAGS_BLOCK_BIT) ? 1 : 0;
    return out;
}

Next battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    PauseFlagCheckResult res = battle_pause_flag_check();
    R0 = res.blocked;
    RETURN_TO_CALLER();
}

/* ── clearBattleCounters_800A0C6 ── */
/* Clear the two 64-bit battle counter pairs: dword_2036820/24 and dword_2036828/2C.
 * The second pair sits directly after the first. */
void clear_battle_counters(void) {
    dword_2036820[0].unk_00 = 0;
    dword_2036824.unk_00 = 0;

    Rec_clear_battle_counters_second_pair *second_pair = &((Rec_clear_battle_counters_second_pair *)dword_2036820)[1];
    second_pair->unk_00 = 0;
    second_pair->unk_04 = 0;
}

/* clearBattleCounters_800A0C6: no register arguments, returns through lr. */
Next clearBattleCounters_800A0C6(void) {
    clear_battle_counters();
    RETURN_TO_CALLER();
}

/* ── input_recordStateChangeForEntry_800A0D6 ── */
/* Input state record for one entry (8 bytes each, in dword_2036820).
 * Halfword +2 holds the current state, +4 the newly pressed bits, +6 the newly released bits. */

InputStateChange record_state_change(u32 entry_index, u32 new_state) {
    InputStateChange result;
    /* the header's record for this table has padding at +4 and +6, so use the full 8-byte layout */
    Rec_record_state_change_entry *entry = (Rec_record_state_change_entry *)dword_2036820 + entry_index;
    u32 old_state = entry->unk_02;
    u32 pressed = ~old_state & new_state;
    u32 released = old_state & ~new_state;

    entry->unk_02 = new_state;
    entry->unk_04 = pressed;
    entry->unk_06 = released;

    result.released = released;
    result.entry = (uintptr_t)entry;
    return result;
}

/* input_recordStateChangeForEntry_800A0D6(r0 = entry index, r1 = new state) -> r2 = released, r3 = entry
 * C and V come from the ADDS that forms the entry address. */
Next input_recordStateChangeForEntry_800A0D6(void) {
    u32 entry_index = R0;
    InputStateChange change = record_state_change(entry_index, R1);
    R2 = change.released;
    R3 = change.entry;
    SET_FLAGS_ADD(A_dword_2036820, entry_index << 3);
    RETURN_TO_CALLER();
}

/* ── getT3Entry ── */
/*
 * getT3Entry: Returns a pointer into a global table for the indexed T3-related object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A0F4-0800A104
 * THUMB, bn6f asm00_1.s:16329). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is getT3Entry_typed) */
static Next L_getT3Entry(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800A0F4: mov r1, #8 */
    r1 = 8;
    /* 0800A0F6: mul r0, r1 */
    r0 = r0 * r1;
    /* 0800A0F8: ldr r1, off_800A100 // =dword_2036820 */
    r1 = A_dword_2036820;
    /* 0800A0FA: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0800A0FC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void getT3Entry_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_getT3Entry);
    LR = return_address;
}

/*
 * getT3Entry(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getT3Entry(void) {
    getT3Entry_typed(R0);
    return DONE;
}

/* ── battle_DecrementAllianceCounterSlot4_800A104 ── */
/* Battle state, layout as this function uses it: one count of actors per alliance. */
typedef struct {
    u8 pad_00[4];
    u8 ActorCount[2];
} BattleStateActorCounts;

/* Take one off the actor count of the object's alliance, unless the object's
 * AI data marks it as an uncounted actor. The count is a byte, so 0 wraps to 0xFF. */
void decrement_alliance_counter_slot4(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    if (ai_data->IsUncountedActor != 0) {
        return;
    }

    BattleStateActorCounts *counts = (BattleStateActorCounts *)eToolkit.BattleStatePtr;
    counts->ActorCount[battle_object->Alliance]--;
}

/* battle_DecrementAllianceCounterSlot4_800A104(r5 = battle object, r10 = toolkit) */
Next battle_DecrementAllianceCounterSlot4_800A104(void) {
    decrement_alliance_counter_slot4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── relatedToIsBattleOver_800A11C ── */
/* Remove a battle object from the battle state: decrement its alliance's alive
 * count, then clear every AliveBattleActors slot that holds it.
 * Returns the slot count scanned, which the original leaves behind for its caller. */
#define BATTLE_ACTOR_SLOTS 8

/* The alive-actor list inside BattleState, layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_AliveBattleActors];
    BattleObject *AliveBattleActors[BATTLE_ACTOR_SLOTS];
} BattleAliveActorList;

u32 remove_actor_from_battle(BattleObject *battle_object) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 alliance = battle_object->Alliance;

    /* One fewer living actor in this alliance (byte counter per alliance, wraps like the original) */
    (&battle_state->Alliance0AliveCount)[alliance]--;

    /* Clear this object from the alive-actor list */
    BattleAliveActorList *actor_list = (BattleAliveActorList *)battle_state;
    u32 slot;
    for (slot = 0; slot < BATTLE_ACTOR_SLOTS; slot++) {
        if (actor_list->AliveBattleActors[slot] == battle_object) {
            actor_list->AliveBattleActors[slot] = NULL;
        }
    }
    return slot;
}

/* relatedToIsBattleOver_800A11C(r5 = battle object, r10 = toolkit) -> r2 */
Next relatedToIsBattleOver_800A11C(void) {
    R2 = remove_actor_from_battle(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_decEntityTimer ── */
/*
 * battle_decEntityTimer: Decrements a per-entity byte counter stored in the battle state, indexed by a field of
 * the entity.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A142-0800A152
 * THUMB, bn6f asm00_1.s:16394). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_decEntityTimer_typed) */
static Next L_battle_decEntityTimer(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, lr = LR;
    /* 0800A142: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0800A144: add r0, #0x12 */
    r0 = r0 + 0x12;
    /* 0800A146: mov r1, r10 */
    r1 = r10;
    /* 0800A148: ldr r1, [r1,#oToolkit_BattleStatePtr] */
    r1 = LD32(r1 + oToolkit_BattleStatePtr);
    /* 0800A14A: ldrb r2, [r1,r0] */
    r2 = LD8(r1 + r0);
    /* 0800A14C: sub r2, #1 */
    r2 = r2 - 1;
    /* 0800A14E: strb r2, [r1,r0] */
    ST8(r1 + r0, r2);
    /* 0800A150: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_decEntityTimer_typed(u32 entity_object_pointer) {
    R5 = entity_object_pointer;
    u32 return_address = LR;
    run(L_battle_decEntityTimer);
    LR = return_address;
}

/*
 * battle_decEntityTimer(r5 = entity_object_pointer) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_decEntityTimer(void) {
    battle_decEntityTimer_typed(R5);
    return DONE;
}

/* ── battle_getPhaseMode_800A152 ── */
u32 battle_time_stop_flag(void);

/* Phase modes returned by battle_getPhaseMode_800A152.
 * Values 1 and 2 are the two side-dependent results; 7 means the battle is over. */
enum {
    PHASE_MODE_NONE = 0,        /* time stopped, or no phase applies */
    PHASE_MODE_SIDE_FIRST = 1,  /* the player-side or opponent-side phase, see below */
    PHASE_MODE_SIDE_SECOND = 2, /* the other side's phase */
    PHASE_MODE_BATTLE_OVER = 7, /* battle-over condition flag is set */

    TIME_STOP_BATTLE_FLAG = 4, /* battle flags bit 2: time is stopped */
};

/* The phase mode, the last value examined to decide it, and the player's side
 * (all three are handed back to the caller). */

/* Picks the side-dependent mode: the player side (side == 0) gets `on_player_side`,
 * the other side gets the other mode. */
static u32 mode_for_side(u32 player_side, u32 on_player_side, u32 on_other_side) {
    return (player_side == 0) ? on_player_side : on_other_side;
}

/* Derives the battle phase mode from the battle state. `incoming_side` is handed
 * back untouched when time is stopped, because the side is not read then. */
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side) {
    BattlePhaseModeInfo info;

    /* While time is stopped there is no phase. */
    if (battle_time_stop_flag() != 0) {
        info.mode = PHASE_MODE_NONE;
        info.last_checked = TIME_STOP_BATTLE_FLAG;
        info.player_side = incoming_side;
        return info;
    }

    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 player_side = battle_state->PlayerSide;
    u32 alive_turn = battle_state->AliveActorTurnIndex;
    info.player_side = player_side;
    info.last_checked = alive_turn;

    if (alive_turn == 0) {
        /* Our side's turn: the side picks which of the two phases applies. */
        info.mode = mode_for_side(player_side, PHASE_MODE_SIDE_SECOND, PHASE_MODE_SIDE_FIRST);
        return info;
    }

    u32 opponent_alive = battle_state->OpponentAliveCount;
    info.last_checked = opponent_alive;

    if (opponent_alive == 0) {
        /* No opponents left: the other ordering of the two phases applies. */
        info.mode = mode_for_side(player_side, PHASE_MODE_SIDE_FIRST, PHASE_MODE_SIDE_SECOND);
        return info;
    }

    u32 battle_over = battle_state->BattleOverConditionFlag;
    info.last_checked = battle_over;
    info.mode = (battle_over != 0) ? PHASE_MODE_BATTLE_OVER : PHASE_MODE_NONE;
    return info;
}

/* battle_getPhaseMode_800A152: r2 = entry r2 -> r0 r1 r2 */
Next battle_getPhaseMode_800A152(void) {
    BattlePhaseModeInfo info = get_battle_phase_mode(R2);
    R0 = info.mode;
    R1 = info.last_checked;
    R2 = info.player_side;
    RETURN_TO_CALLER();
}

/* ── battle_isBattleOver ── */
/* Result of the battle-over check. The original leaves r1 holding the last byte it
 * tested and r3 holding the battle state pointer, so both are returned as well. */

/* The battle is over when no alliance is alive, or the secondary flag is clear,
 * or the battle-over condition flag is set. */
BattleOverResult check_battle_over(void) {
    BattleOverResult out;

    out.battleState = eToolkit.BattleStatePtr;

    /* No alive alliances: still "running" from the caller's point of view. */
    out.lastByte = out.battleState->Alliance0AliveCount;
    out.result = 1;
    if (out.lastByte == 0) {
        return out;
    }

    out.lastByte = out.battleState->Alliance1AliveCount;
    if (out.lastByte == 0) {
        return out;
    }

    out.lastByte = out.battleState->BattleOverConditionFlag;
    if (out.lastByte != 0) {
        return out;
    }

    /* Battle is over. The condition flag tested above was zero, so lastByte is already 0. */
    out.result = 0;
    return out;
}

/* battle_isBattleOver(r10 = toolkit) -> r0 = result, r1 = last byte, r3 = battle state; flags from r1 */
Next battle_isBattleOver(void) {
    BattleOverResult check = check_battle_over();
    R0 = check.result;
    R1 = check.lastByte;
    R3 = (u32)(uintptr_t)check.battleState;
    SET_FLAGS_NZ(check.lastByte);
    RETURN_TO_CALLER();
}

/* ── battle_isRareEventRollSuccess ── */
/*
 * battle_isRareEventRollSuccess: Returns whether this frame's rare-event roll in battle state hit, gated on no
 * time-stop and the battle still running.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A1AA-0800A1D0
 * THUMB, bn6f asm00_1.s:16476). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_isRareEventRollSuccess_typed) */
static Next L_battle_isRareEventRollSuccess(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800A1AA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800A1AC: bl battle_isTimeStop */
    {
        LR = (u32)0x800A1B0 | 1u;
        CALL_LEAF(battle_isTimeStop, 0x800A1B0);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x800A1B0);
    }
    /* 0800A1B0: bne loc_800A1C8 */
    if (COND_NE) {
        goto L_0800A1C8;
    }
    /* 0800A1B2: bl battle_isBattleOver */
    {
        LR = (u32)0x800A1B6 | 1u;
        CALL_LEAF(battle_isBattleOver, 0x800A1B6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A1B6);
    }
    /* 0800A1B6: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0800A1C8;
    }
    /* 0800A1B8: bne loc_800A1C8 */
    /* 0800A1BA: bl battle_getRareEventRoll */
    {
        SYNC_SNAP(R1) LR = (u32)0x800A1BE | 1u;
        CALL_LEAF(battle_getRareEventRoll, 0x800A1BE);
        SYNC_CHECK(0x800A1BE, R1);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A1BE);
    }
    /* 0800A1BE: ldr r1, off_800A1CC // =0x2d0 */
    r1 = 0x2D0;
    /* 0800A1C0: cmp r0, r1 */
    if ((s32)r0 < (s32)r1) {
        goto L_0800A1C8;
    }
    /* 0800A1C2: blt loc_800A1C8 */
    /* 0800A1C4: mov r0, #1 */
    r0 = 1;
    /* 0800A1C6: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0800A1C8:;
    /* 0800A1C8: mov r0, #0 */
    r0 = 0;
    /* 0800A1CA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_isRareEventRollSuccess_typed(void) {
    u32 return_address = LR;
    run(L_battle_isRareEventRollSuccess);
    LR = return_address;
}

/*
 * battle_isRareEventRollSuccess() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_isRareEventRollSuccess(void) {
    battle_isRareEventRollSuccess_typed();
    return DONE;
}

/* ── battle_checkNaviFreeze_800A1D0 ── */
u32 battle_time_stop_flag(void);
BattleOverResult check_battle_over(void);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
u32 battle_get_flags(void);

enum {
    /* Battle flag bit that the time-stop query tests; the query leaves it behind. */
    TIME_STOP_QUERY_MASK = 4,

    /* NaviStats byte holding the navi's status, and the two freeze/slowdown values. */
    NAVI_STAT_STATUS_OFFSET = 0x2C,
    NAVI_STATUS_FREEZE_1 = 0x17,
    NAVI_STATUS_FREEZE_2 = 0x18,

    /* Battle flag bits that confirm the effect is in force. */
    BATTLE_FLAG_FREEZE = 2,
    BATTLE_FLAG_SLOWDOWN = 0x10
};

/* Is a time-stop effect freezing the battle? Also reports the mask the query used. */
bool time_is_stopped(u32 *last_byte_out) {
    u32 stopped = battle_time_stop_flag();
    *last_byte_out = TIME_STOP_QUERY_MASK;
    return stopped != 0;
}

/* Determine whether the battle navi freeze/slowdown condition is active.
 * Checks the player's and enemy's status byte, then verifies the corresponding battle flag bit.
 * The battle state address is updated only when the battle-over check runs. */
struct FreezeResult check_navi_freeze(u32 *battle_state_address) {
    u32 last_value;

    /* If time is stopped, the freeze check is irrelevant. */
    if (time_is_stopped(&last_value)) {
        return (struct FreezeResult){0, last_value};
    }

    /* Only continue when the battle-over check gives 0. */
    BattleOverResult check = check_battle_over();
    *battle_state_address = (uintptr_t)check.battleState;
    if (check.result != 0) {
        return (struct FreezeResult){0, check.lastByte};
    }

    /* The player navi (side 0) is looked at first, the enemy navi (side 1) only if needed. */
    u32 player_status = get_navi_stats_byte_GetBattleNaviStatsByte(0, NAVI_STAT_STATUS_OFFSET);
    bool any_freeze = (player_status == NAVI_STATUS_FREEZE_1 || player_status == NAVI_STATUS_FREEZE_2);

    if (!any_freeze) {
        u32 enemy_status = get_navi_stats_byte_GetBattleNaviStatsByte(1, NAVI_STAT_STATUS_OFFSET);
        any_freeze = (enemy_status == NAVI_STATUS_FREEZE_1 || enemy_status == NAVI_STATUS_FREEZE_2);
    }

    /* With a freeze status, the freeze flag confirms it. */
    if (any_freeze) {
        if (battle_get_flags() & BATTLE_FLAG_FREEZE) {
            return (struct FreezeResult){1, BATTLE_FLAG_FREEZE};
        }
    }

    /* Otherwise the slowdown flag decides. */
    if (battle_get_flags() & BATTLE_FLAG_SLOWDOWN) {
        return (struct FreezeResult){1, BATTLE_FLAG_SLOWDOWN};
    }

    return (struct FreezeResult){0, BATTLE_FLAG_SLOWDOWN};
}

Next battle_checkNaviFreeze_800A1D0(void) {
    u32 battle_state_address = R3;
    struct FreezeResult res = check_navi_freeze(&battle_state_address);
    R0 = res.active;
    R3 = battle_state_address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_isCustGaugeFull_800A21C ── */
u32 battle_time_stop_flag(void);
BattleOverResult check_battle_over(void);
u16 getCustGauge(void);

enum {
    CUST_GAUGE_FULL_VALUE = 0x4000,
    TIME_STOP_BATTLE_FLAG_battle_isCustGaugeFull_800A21C = 4 /* battle flags bit 2: time stop */
};

/* Reports whether the Cust gauge is full (0x4000) while neither the time-stop
 * nor the battle-over check reports true. isFull is 1 when the gauge is full,
 * else 0. gaugeValue is 0x4000 once the gauge is read; on early exits it holds
 * what the time-stop or battle-over check left. */
CustGaugeReport report_cust_gauge(u32 battleStateAddress) {
    if (battle_time_stop_flag() != 0) { /* time stop active: not full */
        return (CustGaugeReport){{0, TIME_STOP_BATTLE_FLAG_battle_isCustGaugeFull_800A21C}, battleStateAddress};
    }

    BattleOverResult over = check_battle_over();
    u32 overBattleState = (uintptr_t)over.battleState;
    if (over.result != 0) { /* the battle-over check reports true: not full */
        return (CustGaugeReport){{0, over.lastByte}, overBattleState};
    }

    cust_gauge_check check;
    if (getCustGauge() == CUST_GAUGE_FULL_VALUE) {
        check.isFull = 1;
    } else {
        check.isFull = 0;
    }
    check.gaugeValue = CUST_GAUGE_FULL_VALUE;
    return (CustGaugeReport){check, overBattleState};
}

cust_gauge_check check_cust_gauge_full(void) {
    return report_cust_gauge(0).check;
}

Next battle_isCustGaugeFull_800A21C(void) {
    CustGaugeReport report = report_cust_gauge(R3);
    R0 = report.check.isFull;
    R3 = report.battleStateAddress;
    RETURN_TO_CALLER();
}

/* ── battle_getGatedIndexMask_800A244 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8_sub_800A244(void) {
    return is_battle_flag_0x40_set();
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_sub_800A244(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_800A244(void) {
    return get_battle_effects_GetBattleEffects();
}

BattleOverResult check_battle_over(void);
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
EntryBitResult check_entry_bit(u32 index);

enum {
    EFFECT_INCLUDE_SECOND_ENTRY = 0x8, /* battle-effects bit: entry 1's bit counts too */
    ENTRY_BIT_TEST_FLAGS = 0x300       /* flag bits the per-entry check tests once it reads its table */
};

/* Reads the status byte of battle entry `entry_index`. */
static u32 entry_status_byte(u32 entry_index) {
    Rec_entry_status_byte_entry *entry =
        (Rec_entry_status_byte_entry *)entry_slot_address(entry_index, (u8 *)&unk_2036120).sum;
    return entry->unk_50;
}

/* Gives no flag bits when the battle is not in a state where they apply (flag 0x40
 * not exactly 1, time stopped, battle over, or either entry busy). Otherwise gives
 * entry 0's bit, OR'd with entry 1's bit when the battle effects ask for it.
 * The test mask and state pointer are returned as passed in unless a check replaces them. */
GatedFlagsResult check_gated_flags(u32 tested_flags, BattleState *battle_state) {
    GatedFlagsResult result = {0, tested_flags, battle_state};
    BattleOverResult battle;
    EntryBitResult entry_bit;
    u32 status0;
    u32 status1;

    if (call_battle_testFlag0x40_800A8F8_sub_800A244() != 1) {
        return result;
    }
    if (!call_battle_isTimeStop_sub_800A244()) {
        return result;
    }

    battle = check_battle_over();
    result.battle_state = battle.battleState;
    if (battle.result != 0) {
        return result;
    }

    status0 = entry_status_byte(0);
    status1 = entry_status_byte(1);
    if ((status0 | status1) != 0) {
        return result;
    }

    entry_bit = check_entry_bit(0);
    result.flags = entry_bit.bit;
    if (entry_bit.table_read) {
        result.tested_flags = ENTRY_BIT_TEST_FLAGS;
    }

    if (call_GetBattleEffects_sub_800A244() & EFFECT_INCLUDE_SECOND_ENTRY) {
        entry_bit = check_entry_bit(1);
        result.flags |= entry_bit.bit;
        if (entry_bit.table_read) {
            result.tested_flags = ENTRY_BIT_TEST_FLAGS;
        }
    }
    return result;
}

/* battle_getGatedIndexMask_800A244(r10 = toolkit) -> r0 = flags, nz from r0 */
Next battle_getGatedIndexMask_800A244(void) {
    u32 saved_r4 = R4;
    GatedFlagsResult result = check_gated_flags(R2, G(BattleState, R3));
    R0 = result.flags;
    R2 = result.tested_flags;
    R3 = (u32)(uintptr_t)result.battle_state;
    R4 = saved_r4;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getIndexBitIfHalf28AndFlags300_800A29A ── */
/* Entry-ready check for one slot. bit is 1 << index when the entry is ready and its
 * flag word has 0x300 set, else 0. table_read is true when the flag table was read,
 * which is when the original also leaves the flag mask behind for its caller. */

#define ENTRY_READY_MIN 0x2900
#define ENTRY_FLAG_MASK 0x300
#define BIT_COUNT       32

/* One per-slot record of the flag table, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 flags;
    u8 pad_06[2];
} SlotFlagRecord;

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);

EntryBitResult check_entry_bit(u32 index) {
    EntryBitResult out = {0, false};

    /* The entry's status halfword must have reached the ready threshold. */
    Rec_check_entry_bit_entry *entry = (Rec_check_entry_bit_entry *)entry_slot_address(index, (u8 *)&unk_2036120).sum;
    if (entry->unk_28 < ENTRY_READY_MIN) {
        return out;
    }

    /* Per-slot flags, one record per index. */
    const SlotFlagRecord *records = (const SlotFlagRecord *)dword_2036820;
    u32 flags = records[index].flags;
    out.table_read = true;
    if ((flags & ENTRY_FLAG_MASK) == 0) {
        return out;
    }

    /* ARM LSL by register uses the low byte of the amount; 32 or more gives 0. */
    if ((index & 0xFF) < BIT_COUNT) {
        out.bit = 1u << (index & 0xFF);
    }
    return out;
}

/* battle_getIndexBitIfHalf28AndFlags300_800A29A(r0 = index) -> r0 = bit or 0; r2 = 0x300 when the flag table was read,
 * otherwise r2 is left as it was. */
Next battle_getIndexBitIfHalf28AndFlags300_800A29A(void) {
    EntryBitResult res = check_entry_bit(R0);
    R0 = res.bit;
    /* Select without branching: r2 = mask when the table was read, else keep R2. */
    u32 mask = 0u - res.table_read;
    R2 = (ENTRY_FLAG_MASK & mask) | (R2 & ~mask);
    RETURN_TO_CALLER();
}

/* ── battle_setStateFlags ── */
/*
 * battle_setStateFlags: Sets the 16-bit battle state flags word to the given value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A2D0-0800A2D8
 * THUMB, bn6f asm00_1.s:16648). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setStateFlags_typed) */
static Next L_battle_setStateFlags(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR;
    /* 0800A2D0: mov r1, r10 */
    r1 = r10;
    /* 0800A2D2: ldr r1, [r1,#oToolkit_BattleStatePtr] */
    r1 = LD32(r1 + oToolkit_BattleStatePtr);
    /* 0800A2D4: strh r0, [r1,#oBattleState_BattleStateFlags] */
    ST16(r1 + oBattleState_BattleStateFlags, r0);
    /* 0800A2D6: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_setStateFlags_typed(u32 new_flags_value) {
    R0 = new_flags_value;
    u32 return_address = LR;
    run(L_battle_setStateFlags);
    LR = return_address;
}

/*
 * battle_setStateFlags(r0 = new_flags_value) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_setStateFlags(void) {
    battle_setStateFlags_typed(R0);
    return DONE;
}

/* ── battle_setFlags ── */
/* Battle-state flags are kept in the battle state struct, which the toolkit points to. The flags are
 * OR-ed with the full 32-bit argument, and only the low 16 bits are stored. */

BattleFlagsResult set_battle_flags(u32 flagBits) {
    BattleFlagsResult result;
    result.battleState = eToolkit.BattleStatePtr;
    result.flags = result.battleState->BattleStateFlags | flagBits;
    result.battleState->BattleStateFlags = result.flags;
    return result;
}

Next battle_setFlags(void) {
    BattleFlagsResult result = set_battle_flags(R0);
    R2 = result.flags;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlags ── */
/* Clear the given bits in the battle state's flag halfword. toolkit: the toolkit pointer (r10); its
 * BattleStatePtr field points to the battle state. */
u32 battle_clear_flags(u32 flags_to_clear) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 flags = battle_state->BattleStateFlags;
    flags &= ~flags_to_clear;
    battle_state->BattleStateFlags = flags;
    return flags;
}

Next battle_clearFlags(void) {
    battle_clear_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initTypeAndFieldFromSettings_800A2F8 ── */
/* NaviStats byte that falls in a gap of the header struct; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2B];
    u8 MaxBaseHPHundreds;
} NaviStatsHpHundreds;

enum { HP_PER_HUNDRED = 100 };

/* At battle start: stores the navi's max base HP in hundreds in the navi stats,
 * then copies the battle type and battlefield from the battle settings into the
 * battle state. */
void battle_init_type_and_field(void) {
    NaviStats *navi_stats = eToolkit.NaviStatsPtr;
    ((NaviStatsHpHundreds *)navi_stats)->MaxBaseHPHundreds =
        bios_divide(navi_stats->MaxBaseHP, HP_PER_HUNDRED).quotient;

    BattleState *battle_state = eToolkit.BattleStatePtr;
    BattleSettingsRecord *settings = battle_state->BattleSettings;
    battle_state->BattleType = settings->BattleType;
    battle_state->BattleField = settings->BattleField;
}

Next battle_initTypeAndFieldFromSettings_800A2F8(void) {
    battle_init_type_and_field();
    RETURN_TO_CALLER();
}

/* ── battle_setupBattleFolder ── */
/*
 * battle_setupBattleFolder: Builds the battle's shuffled folder: picks a source folder (preset, battle-mode
 * table, or the player's folder keyed by current navi), copies 30 packed chips into eBattleFolder,
 * decrypts/inserts navi-chip swaps when special battle effects are active, then shuffles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800A318-0800A3E4 THUMB, bn6f asm00_1.s:16729). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setupBattleFolder_typed) */
static Next L_battle_setupBattleFolder(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
    /* 0800A318: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0800A31A: mov r7, #0 */
    r7 = 0;
    /* 0800A31C: bl GetBattleEffects // () -> int */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800A320 | 1u;
        CALL_LEAF(GetBattleEffects, 0x800A320);
        SYNC_CHECK(0x800A320, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A320);
    }
    /* 0800A320: mov r4, r0 */
    r4 = ADDS(r0, 0);
    /* 0800A322: ldr r1, dword_800A564 // =0x200000 */
    r1 = 0x200000;
    /* 0800A324: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0800A32C;
    }
    /* 0800A326: beq loc_800A32C */
    /* 0800A328: ldr r0, off_800A568 // =unk_2039AA0 */
    r0 = A_unk_2039AA0;
    /* 0800A32A: b loc_800A33E */
    goto L_0800A33E;
L_0800A32C:;
    /* 0800A32C: bl GetBattleMode */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800A330 | 1u;
        CALL_LEAF(GetBattleMode, 0x800A330);
        SYNC_CHECK(0x800A330, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A330);
    }
    /* 0800A330: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0800A332: ldr r1, off_800A3DC // =battleModeFolderPtrs */
    r1 = A_battleModeFolderPtrs;
    /* 0800A334: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0800A336: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0800A33E;
    }
    /* 0800A338: bne loc_800A33E */
    /* 0800A33A: mov r0, r10 */
    r0 = r10;
    /* 0800A33C: ldr r0, [r0,#oToolkit_S_Chip_2002178_Ptr] */
    r0 = LD32(r0 + oToolkit_S_Chip_2002178_Ptr);
L_0800A33E:;
    /* 0800A33E: mov r1, r10 */
    r1 = r10;
    /* 0800A340: ldr r1, [r1,#oToolkit_S_Chip_2002178_Ptr] */
    r1 = LD32(r1 + oToolkit_S_Chip_2002178_Ptr);
    /* 0800A342: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 0800A344: bne loc_800A35C */
    if (COND_NE) {
        goto L_0800A35C;
    }
    /* 0800A346: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0800A348: bl GetCurPETNavi // () -> u8 */
    {
        SYNC_SNAP(R1, R2, R4, R5, R6, R7) LR = (u32)0x800A34C | 1u;
        CALL_LEAF(GetCurPETNavi, 0x800A34C);
        SYNC_CHECK(0x800A34C, R1, R2, R4, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x800A34C);
    }
    /* 0800A34C: mov r1, #0x2d */
    r1 = 0x2D;
    /* 0800A34E: bl battle_getNaviStatsByte_800A540 */
    {
        R1 = r1;
        R4 = r4;
        SYNC_SNAP(R2, R5, R6, R7, R10) LR = (u32)0x800A352 | 1u;
        CALL_LEAF(battle_getNaviStatsByte_800A540, 0x800A352);
        SYNC_CHECK(0x800A352, R2, R5, R6, R7, R10);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x800A352);
    }
    /* 0800A352: mov r2, #0x3c */
    r2 = 0x3C;
    /* 0800A354: mul r2, r0 */
    r2 = r2 * r0;
    /* 0800A356: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0800A358: add r0, r0, r2 */
    r0 = ADDS(r0, r2);
    /* 0800A35A: mov r7, #1 */
    r7 = 1;
L_0800A35C:;
    /* 0800A35C: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0800A35E: ldr r1, off_800A3E0 // =eBattleFolder */
    r1 = A_eBattleFolder;
    /* 0800A360: mov r2, #0x3c */
    r2 = 0x3C;
    /* 0800A362: bl CopyHalfwords // (u16 *src, u16 *dest, int halfwordCount) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R3, R4, R5, R6, R7, R10) LR = (u32)0x800A366 | 1u;
        CALL_LEAF(CopyHalfwords, 0x800A366);
        SYNC_CHECK(0x800A366, R3, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x800A366);
    }
    /* 0800A366: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0800A368: tst r7, r7 */
    if ((r7 & r7) != 0) {
        goto L_0800A370;
    }
    /* 0800A36A: bne loc_800A370 */
    /* 0800A36C: bl encryption_decryptPackTable30_800a7ea */
    {
        R0 = r0;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R3, R5, R6, R10) LR = (u32)0x800A370 | 1u;
        CALL_LEAF(encryption_decryptPackTable30_800a7ea, 0x800A370);
        SYNC_CHECK(0x800A370, R3, R5, R6, R10);
        r1 = R1;
        r2 = R2;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x800A370);
    }
L_0800A370:;
    /* 0800A370: mov r0, #0x80 */
    r0 = 0x80;
    /* 0800A372: tst r0, r4 */
    if ((r0 & r4) == 0) {
        goto L_0800A3D8;
    }
    /* 0800A374: beq locret_800A3D8 */
    /* 0800A376: mov r7, #0 */
    r7 = 0;
    /* 0800A378: bl pet_getCurNaviChainedLookup_800A4E0 */
    {
        R4 = r4;
        SYNC_SNAP(R2, R5, R6, R7, R10) LR = (u32)0x800A37C | 1u;
        CALL_LEAF(pet_getCurNaviChainedLookup_800A4E0, 0x800A37C);
        SYNC_CHECK(0x800A37C, R2, R5, R6, R7, R10);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x800A37C);
    }
    /* 0800A37C: add r3, r0, r0 */
    r3 = r0 + r0;
    /* 0800A37E: cmp r0, #0xff */
    nz = SUBS(r0, 0xFF);
    /* 0800A380: beq loc_800A394 */
    if (COND_EQ) {
        goto L_0800A394;
    }
    /* 0800A382: ldr r0, off_800A3E0 // =eBattleFolder */
    r0 = A_eBattleFolder;
    /* 0800A384: ldrh r4, [r0] */
    r4 = LD16(r0);
    /* 0800A386: ldrh r5, [r0,r3] */
    r5 = LD16(r0 + r3);
    /* 0800A388: strh r5, [r0] */
    ST16(r0, r5);
    /* 0800A38A: strh r4, [r0,r3] */
    ST16(r0 + r3, r4);
    /* 0800A38C: mov r3, r10 */
    r3 = r10;
    /* 0800A38E: ldr r3, [r3,#oToolkit_BattleStatePtr] */
    r3 = LD32(r3 + oToolkit_BattleStatePtr);
    /* 0800A390: mov r7, #1 */
    r7 = 1;
    /* 0800A392: strb r7, [r3,#0x17] */
    ST8(r3 + 0x17, r7);
L_0800A394:;
    /* 0800A394: mov r6, #0 */
    r6 = 0;
    /* 0800A396: bl pet_getCurNaviStatusPair_800A506 */
    {
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R2, R5, R7, R10) LR = (u32)0x800A39A | 1u;
        CALL_LEAF(pet_getCurNaviStatusPair_800A506, 0x800A39A);
        SYNC_CHECK(0x800A39A, R2, R5, R7, R10);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x800A39A);
    }
    /* 0800A39A: add r2, r0, r0 */
    r2 = r0 + r0;
    /* 0800A39C: add r3, r1, r1 */
    r3 = r1 + r1;
    /* 0800A39E: cmp r0, #0xff */
    if (r0 == 0xFF) {
        goto L_0800A3CE;
    }
    /* 0800A3A0: beq loc_800A3CE */
    /* 0800A3A2: ldr r0, off_800A3E0 // =eBattleFolder */
    r0 = A_eBattleFolder;
    /* 0800A3A4: cmp r3, #0x38 */
    if (r3 == 0x38) {
        goto L_0800A3B2;
    }
    /* 0800A3A6: beq loc_800A3B2 */
    /* 0800A3A8: ldrh r4, [r0,#0x38] // (word_203CDE8 - 0x203cdb0) */
    r4 = LD16(r0 + (A_word_203CDE8 - 0x203CDB0));
    /* 0800A3AA: ldrh r5, [r0,r2] */
    r5 = LD16(r0 + r2);
    /* 0800A3AC: strh r5, [r0,#0x38] // (word_203CDE8 - 0x203cdb0) */
    ST16(r0 + (A_word_203CDE8 - 0x203CDB0), r5);
    /* 0800A3AE: strh r4, [r0,r2] */
    ST16(r0 + r2, r4);
    /* 0800A3B0: b loc_800A3BC */
    goto L_0800A3BC;
L_0800A3B2:;
    /* 0800A3B2: ldrh r4, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    r4 = LD16(r0 + (A_byte_203CDEA - 0x203CDB0));
    /* 0800A3B4: ldrh r5, [r0,r2] */
    r5 = LD16(r0 + r2);
    /* 0800A3B6: strh r5, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    ST16(r0 + (A_byte_203CDEA - 0x203CDB0), r5);
    /* 0800A3B8: strh r4, [r0,r2] */
    ST16(r0 + r2, r4);
    /* 0800A3BA: b loc_800A3C4 */
    goto L_0800A3C4;
L_0800A3BC:;
    /* 0800A3BC: ldrh r4, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    r4 = LD16(r0 + (A_byte_203CDEA - 0x203CDB0));
    /* 0800A3BE: ldrh r5, [r0,r3] */
    r5 = LD16(r0 + r3);
    /* 0800A3C0: strh r5, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    ST16(r0 + (A_byte_203CDEA - 0x203CDB0), r5);
    /* 0800A3C2: strh r4, [r0,r3] */
    ST16(r0 + r3, r4);
L_0800A3C4:;
    /* 0800A3C4: mov r3, r10 */
    r3 = r10;
    /* 0800A3C6: ldr r3, [r3,#oToolkit_BattleStatePtr] */
    r3 = LD32(r3 + oToolkit_BattleStatePtr);
    /* 0800A3C8: mov r6, #1 */
    r6 = 1;
    /* 0800A3CA: mov r2, #0x44 */
    r2 = 0x44;
    /* 0800A3CC: strb r6, [r3,r2] */
    ST8(r3 + r2, r6);
L_0800A3CE:;
    /* 0800A3CE: ldr r0, off_800A3E0 // =eBattleFolder */
    r0 = A_eBattleFolder;
    /* 0800A3D0: mov r1, r7 */
    r1 = r7;
    /* 0800A3D2: mov r2, r6 */
    r2 = r6;
    /* 0800A3D4: bl shuffleFolder_800A570 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R10) LR = (u32)0x800A3D8 | 1u;
        CALL_LEAF(shuffleFolder_800A570, 0x800A3D8);
        SYNC_CHECK(0x800A3D8, R10);
        lr = LR;
        RET_ASSERT(0x800A3D8);
    }
L_0800A3D8:;
    /* 0800A3D8: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_setupBattleFolder_typed(void) {
    u32 return_address = LR;
    run(L_battle_setupBattleFolder);
    LR = return_address;
}

/*
 * battle_setupBattleFolder() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setupBattleFolder(void) {
    battle_setupBattleFolder_typed();
    return DONE;
}

/* ── battle_populateBattleFolder_800A3E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_populateBattleFolder_800A3E4(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_populateBattleFolder_800A3E4(void) {
    return get_battle_mode();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex);
/* generated wrapper: battle_getNaviStatsByte_800A540 calls its typed function battle_getNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatsByte_800A540(u32 naviSlot, u32 statIndex) {
    return battle_getNaviStatsByte(naviSlot, statIndex);
}

u32 get_cur_navi_chained_stat(void);
/* generated wrapper: pet_getCurNaviChainedLookup_800A4E0 calls its typed function get_cur_navi_chained_stat directly (C values, no guest registers) */
static inline u32 call_pet_getCurNaviChainedLookup_800A4E0(void) {
    return get_cur_navi_chained_stat();
}

struct navi_status_pair get_navi_status_pair(void);
typedef struct {
    u32 low;
    u32 high;
} call_pet_getCurNaviStatusPair_800A506_result;
/* generated wrapper: pet_getCurNaviStatusPair_800A506 calls its typed function get_navi_status_pair directly (C values, no guest registers) */
static inline call_pet_getCurNaviStatusPair_800A506_result call_pet_getCurNaviStatusPair_800A506(void) {
    struct navi_status_pair result = get_navi_status_pair();
    return (call_pet_getCurNaviStatusPair_800A506_result){result.low, result.high};
}

void decrypt_pack_table30(u16 *table);
/* generated wrapper: encryption_decryptPackTable30_800a7ea calls its typed function decrypt_pack_table30 directly (C values, no guest registers) */
static inline void call_encryption_decryptPackTable30_800a7ea(u16 *table) {
    decrypt_pack_table30(table);
}

void shuffle_folder(u16 *folder_ptr, u32 reg_flag, u32 tag_flag);
/* generated wrapper: shuffleFolder_800A570 calls its typed function shuffle_folder directly (C values, no guest registers) */
static inline void call_shuffleFolder_800A570(u16 *folder_ptr, u32 reg_flag, u32 tag_flag) {
    shuffle_folder(folder_ptr, reg_flag, tag_flag);
}

/* Battle folder fill. The folder holds 30 chips, each a 2-byte id.
 * The Regular chip and the tag chip pair go to fixed slots; the rest fill in order. */
enum {
    FOLDER_CHIP_COUNT = 30,
    FOLDER_SIZE_BYTES = 0x3C,
    FOLDER_REGULAR_SLOT = 0,
    FOLDER_TAG_SLOT_A = 28,
    FOLDER_TAG_SLOT_B = 29,
    FOLDER_NO_CHIP = 0xFF,
    FOLDER_EFFECT_SHUFFLE = 0x80,    /* battle-effect bit: Regular/tag chips and shuffle */
    FOLDER_EFFECT_PRESET = 0x200000, /* battle-effect bit: use the preset folder buffer */
    FOLDER_NAVI_STAT_EQUIPPED = 0x2D /* navi stat: which folder is equipped */
};

void populate_battle_folder(void) {
    u32 effects = call_GetBattleEffects_battle_populateBattleFolder_800A3E4();
    u16 *source;
    u16 *folderAddress;
    u32 regularChip = FOLDER_NO_CHIP;
    u32 tagChipA = FOLDER_NO_CHIP;
    u32 tagChipB = FOLDER_NO_CHIP;
    bool equippedFolder = false;
    u32 chip;
    u32 fillSlot;

    /* Pick the source: the preset buffer if the effect bit is set, else the per-mode
     * table, else the toolkit's own folders. */
    if (effects & FOLDER_EFFECT_PRESET) {
        source = unk_2039AA0;
    } else {
        source = battleModeFolderPtrs[call_GetBattleMode_battle_populateBattleFolder_800A3E4()];
        if (source == 0) {
            source = (u16 *)eToolkit.S_Chip_2002178_Ptr;
        }
    }

    /* Own folders: select the one the current navi has equipped. */
    folderAddress = source;
    if (source == eToolkit.S_Chip_2002178_Ptr) {
        u32 navi = call_GetCurPETNavi();
        u32 folderIndex = call_battle_getNaviStatsByte_800A540(navi, FOLDER_NAVI_STAT_EQUIPPED);
        folderAddress = (u16 *)((u8 *)source + FOLDER_SIZE_BYTES * folderIndex);
        equippedFolder = true;
    }

    /* Look up the Regular chip and the tag chip pair. */
    if (effects & FOLDER_EFFECT_SHUFFLE) {
        u32 regular = call_pet_getCurNaviChainedLookup_800A4E0();
        if (regular != FOLDER_NO_CHIP) {
            regularChip = regular;
            eToolkit.BattleStatePtr->RegularChipPending = 1;
        }

        {
            call_pet_getCurNaviStatusPair_800A506_result tags = call_pet_getCurNaviStatusPair_800A506();
            if (tags.low != FOLDER_NO_CHIP) {
                tagChipA = tags.low;
                tagChipB = tags.high;
                eToolkit.BattleStatePtr->HasTagChipPair = 1;
            }
        }
    }

    /* Copy the 30 source chips into the battle folder. The special chips go to their
     * fixed slots; the rest fill in order after the Regular chip's slot (if any). */
    fillSlot = 0;
    if (regularChip != FOLDER_NO_CHIP) {
        fillSlot = 1;
    }
    for (chip = 0; chip < FOLDER_CHIP_COUNT; chip++) {

        u16 card = folderAddress[chip];
        if (chip == regularChip) {
            eBattleFolder[FOLDER_REGULAR_SLOT] = card;
        } else if (chip == tagChipA) {
            eBattleFolder[FOLDER_TAG_SLOT_A] = card;
        } else if (chip == tagChipB) {
            eBattleFolder[FOLDER_TAG_SLOT_B] = card;
        } else {
            eBattleFolder[fillSlot] = card;
            fillSlot++;
        }
    }

    /* Decrypt the source unless it is the navi's equipped folder. */
    if (!equippedFolder) {
        call_encryption_decryptPackTable30_800a7ea(folderAddress);
    }

    /* Shuffle the folder, telling it about the Regular chip and the tag pair. */
    if (effects & FOLDER_EFFECT_SHUFFLE) {
        BattleState *state = eToolkit.BattleStatePtr;
        call_shuffleFolder_800A570(eBattleFolder, state->RegularChipPending, state->HasTagChipPair);
    }
}

/* battle_populateBattleFolder_800A3E4: the original restores every saved register,
 * so no output registers are written here. */
Next battle_populateBattleFolder_800A3E4(void) {
    populate_battle_folder();
    RETURN_TO_CALLER();
}

/* ── pet_getCurNaviChainedLookup_800A4E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_pet_getCurNaviChainedLookup_800A4E0(void) {
    return get_battle_mode();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_getCurNaviChainedLookup_800A4E0(void) {
    return read_cur_pet_navi().navi;
}

u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex);
/* generated wrapper: battle_getNaviStatsByte_800A540 calls its typed function battle_getNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatsByte_pet_getCurNaviChainedLookup_800A4E0(u32 naviSlot, u32 statIndex) {
    return battle_getNaviStatsByte(naviSlot, statIndex);
}

/* Battle mode value in which the current navi lookup is skipped. */
#define BATTLE_MODE_NO_NAVI_LOOKUP 1
/* Result when no navi lookup is done. */
#define NAVI_LOOKUP_NONE 0xFF
/* Navi stats byte holding the offset of the chained entry. */
#define NAVI_STAT_CHAIN_OFFSET 0x2D
/* Base index of the chained stats bytes. */
#define NAVI_STAT_CHAIN_BASE 0x2E

/* Chained stats lookup for the navi currently set in the PET:
 * stat[0x2E + stat[0x2D]].
 * Returns 0xFF instead when the battle mode is 1. */
u32 get_cur_navi_chained_stat(void) {
    if (call_GetBattleMode_pet_getCurNaviChainedLookup_800A4E0() == BATTLE_MODE_NO_NAVI_LOOKUP) {
        return NAVI_LOOKUP_NONE;
    }

    u32 navi = call_GetCurPETNavi_pet_getCurNaviChainedLookup_800A4E0();
    u32 chainOffset = call_battle_getNaviStatsByte_pet_getCurNaviChainedLookup_800A4E0(navi, NAVI_STAT_CHAIN_OFFSET);
    return call_battle_getNaviStatsByte_pet_getCurNaviChainedLookup_800A4E0(navi, NAVI_STAT_CHAIN_BASE + chainOffset);
}

/* pet_getCurNaviChainedLookup_800A4E0() -> r0 */
Next pet_getCurNaviChainedLookup_800A4E0(void) {
    R0 = get_cur_navi_chained_stat();
    RETURN_TO_CALLER();
}

/* ── pet_getCurNaviStatusPair_800A506 ── */
u32 get_battle_mode(void);
CurPETNaviInfo read_cur_pet_navi(void);
u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex);

/* pet_getCurNaviStatusPair_800A506: 0800A506-0800A540 THUMB, bn6f asm00_1.s:16760. In battle mode 1
 * both status bytes are 0xFF. Otherwise it reads which status pair the current PET navi has selected
 * and returns that pair's two stat bytes. C is set and V clear in battle mode 1; both are clear on the
 * other path. */

enum {
    BATTLE_MODE_SPECIAL = 1,
    NO_NAVI_STAT = 0xFF,
    STAT_INDEX_SLOT = 0x2D,   /* which status pair the navi has selected */
    STAT_INDEX_PAIR_A = 0x56, /* first byte of pair 0 */
    STAT_INDEX_PAIR_B = 0x57  /* second byte of pair 0 */
};

/* game_state receives the game state pointer as soon as the PET navi lookup
 * returns it, before the stat reads; it is left alone when no lookup is made. */
static struct navi_status_pair read_navi_status_pair(u32 *game_state) {
    struct navi_status_pair pair;

    pair.battle_mode = get_battle_mode();
    if (pair.battle_mode == BATTLE_MODE_SPECIAL) {
        pair.low = NO_NAVI_STAT;
        pair.high = NO_NAVI_STAT;
        return pair;
    }

    CurPETNaviInfo info = read_cur_pet_navi();
    *game_state = info.game_state;

    u32 navi = info.navi;
    u32 slot = battle_getNaviStatsByte(navi, STAT_INDEX_SLOT);
    u32 offset = slot << 1; /* each slot holds two stat bytes */

    pair.low = battle_getNaviStatsByte(navi, STAT_INDEX_PAIR_A + offset);
    pair.high = battle_getNaviStatsByte(navi, STAT_INDEX_PAIR_B + offset);
    return pair;
}

struct navi_status_pair get_navi_status_pair(void) {
    u32 unused_game_state = 0;
    return read_navi_status_pair(&unused_game_state);
}

/* pet_getCurNaviStatusPair_800A506(r10 = context) -> r0, r1, r3; flags from r1 */
Next pet_getCurNaviStatusPair_800A506(void) {
    struct navi_status_pair pair = read_navi_status_pair(&R3);
    R0 = pair.low;
    R1 = pair.high;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStatsByte_800A540 ── */
u32 get_battle_effects_GetBattleEffects(void);
u32 navi_stats_203cce0_byte(u32 index);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);

/* Battle effect bit that selects the alternate navi-stat source. */
#define BATTLE_EFFECT_BIT_200000 0x200000u

/* Navi stat lookup. If the battle effect bit is set, read the stat from the
 * navi stats block at 0x203CCE0 (stat index only). Otherwise read it from the
 * current PET's navi stats for the given slot. The entry address is replaced
 * only by the PET read; the other source hands back the value passed in. */
NaviStatLookup look_up_navi_stat(u32 naviSlot, u32 statIndex, u32 statsEntry) {
    NaviStatLookup lookup = {0, statsEntry};
    u32 battleEffects = get_battle_effects_GetBattleEffects();

    if (battleEffects & BATTLE_EFFECT_BIT_200000) {
        lookup.statByte = navi_stats_203cce0_byte(statIndex);
    } else {
        NaviStatsByteResult petStat = find_curpet_navi_stats_byte(naviSlot, statIndex);
        lookup.statByte = petStat.value;
        lookup.statsEntry = petStat.entry;
    }
    return lookup;
}

/* Returns one byte of the current navi's stats. */
u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex) {
    return look_up_navi_stat(naviSlot, statIndex, 0).statByte;
}

/* Adapter: naviSlot and statIndex come in the argument registers, the stat byte
 * goes back in the result register, along with the PET stats entry address. */
Next battle_getNaviStatsByte_800A540(void) {
    NaviStatLookup lookup = look_up_navi_stat(R0, R1, R3);
    R0 = lookup.statByte;
    RETURN_TO_CALLER();
}

/* ── shuffleFolder_800A570 ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 shuffle_hword_list(u16 *entries, u32 count, u32 divisor);
u32 get_battle_mode(void);
u32 advance_secondary_rng(void);
u32 insert_folder_entry(u16 *folder, u32 unchanged_result, s32 length, u32 chip, s32 insert_index);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

/* Shuffle a folder of 30 battle chips: separate into gigas and non-gigas, shuffle each
 * temporary list, insert gigas at random positions into the non-giga list, optionally
 * swap a random chip pair into the last two slots, then write the result back.
 * The non-giga list is built in dword_2033000, the giga list in word_2033040. */

enum {
    FOLDER_SIZE = 30,
    FOLDER_BYTES = FOLDER_SIZE * sizeof(u16),
    CHIP_ID_MASK = 0x1FF,
    CHIP_LIBRARY_GIGA = 2,
    TAG_CHIP_COUNT = 2,               /* chips left out of the shuffle for a tag pair */
    NORMAL_GIGA_RANGE_REDUCTION = 12, /* random range = list length - this */
    NORMAL_GIGA_FIRST_POSITION = 10,
    CROSSOVER_GIGA_RANGE = 11,
    CROSSOVER_GIGA_FIRST_POSITION = 8,
    TAG_PAIR_RANGE = 19,
    TAG_FIRST_SLOT = FOLDER_SIZE - 2,
    TAG_SECOND_SLOT = FOLDER_SIZE - 1
};

/* Chip data record, layout as this function uses it: only the library (standard/mega/giga). */
typedef struct {
    u8 pad_00[0x7];
    u8 library;
} FolderChipRecord;

void shuffle_folder(u16 *folder_ptr, u32 reg_flag, u32 tag_flag) {
    u32 non_giga_count = 0;
    u32 giga_count = 0;

    /* Scan all 30 folder entries, split into non-giga and giga temporary lists */
    for (u32 i = 0; i < FOLDER_SIZE; i++) {
        u32 chip_id = folder_ptr[i] & CHIP_ID_MASK;
        const FolderChipRecord *chip = (const FolderChipRecord *)chip_data_ptr_getChip8021DA8(chip_id).addr;

        if (chip->library == CHIP_LIBRARY_GIGA) {
            word_2033040[giga_count] = folder_ptr[i];
            giga_count++;
        } else {
            dword_2033000[non_giga_count] = folder_ptr[i];
            non_giga_count++;
        }
    }

    /* Shuffle the non-giga list, honoring the regular chip and tag pair flags */
    if (non_giga_count != 0) {
        u16 *list_start = dword_2033000;
        u32 shuffle_len = non_giga_count;

        if (reg_flag != 0) {
            /* the first entry stays in place */
            list_start++;
            shuffle_len--;
        }
        if (tag_flag != 0) {
            shuffle_len -= TAG_CHIP_COUNT;
        }

        shuffle_hword_list(list_start, shuffle_len, shuffle_len);
    }

    /* Shuffle the giga list, then insert each giga at a random position */
    if (giga_count != 0) {
        shuffle_hword_list(word_2033040, giga_count, giga_count);

        bool is_crossover = get_battle_mode() == BATTLE_MODE_CROSSOVER;

        for (u32 i = 0; i < giga_count; i++) {
            u32 random = advance_secondary_rng();
            u32 insert_pos;

            if (is_crossover) {
                u32 offset = bios_divide(random, CROSSOVER_GIGA_RANGE).remainder;
                insert_pos = CROSSOVER_GIGA_FIRST_POSITION + offset;
            } else {
                u32 range = non_giga_count - NORMAL_GIGA_RANGE_REDUCTION;
                u32 offset = bios_divide(random, range).remainder;
                insert_pos = NORMAL_GIGA_FIRST_POSITION + offset;
            }

            non_giga_count =
                insert_folder_entry(dword_2033000, A_dword_2033000, non_giga_count, word_2033040[i], insert_pos);
        }
    }

    /* With a tag pair, swap a random consecutive pair into the last two slots */
    if (tag_flag != 0) {
        u32 random = advance_secondary_rng();
        u32 offset = bios_divide(random, TAG_PAIR_RANGE).remainder;
        u32 pair_index = offset + 1;

        /* Record the chosen index in the battle state */
        eToolkit.BattleStatePtr->TagChipFolderIndex = pair_index;

        u16 last_first = dword_2033000[TAG_FIRST_SLOT];
        u16 chosen_first = dword_2033000[pair_index];
        dword_2033000[TAG_FIRST_SLOT] = chosen_first;
        dword_2033000[pair_index] = last_first;

        u16 last_second = dword_2033000[TAG_SECOND_SLOT];
        u16 chosen_second = dword_2033000[pair_index + 1];
        dword_2033000[TAG_SECOND_SLOT] = chosen_second;
        dword_2033000[pair_index + 1] = last_second;
    }

    /* Write the final folder back to the caller's original buffer */
    copy_halfwords_CopyHalfwords(A_dword_2033000, (uintptr_t)folder_ptr, FOLDER_BYTES);
}

/* shuffleFolder_800A570: r0=folder_ptr, r1=reg, r2=tag, r10=toolkit
 * Preserved: r4-r7. Clobbers: r0-r3, lr, flags. No output registers. */
Next shuffleFolder_800A570(void) {
    shuffle_folder(G(u16, R0), R1, R2);
    RETURN_TO_CALLER();
}

/* ── folder_insertChipAtIndex_800A672 ── */
/* Insert a chip into a folder (a list of halfwords) at insert_index, shifting the
 * entries from there to the end up by one slot.
 * Returns the new length. If insert_index is past the end of the list, nothing is
 * written and unchanged_result (the folder's address) is returned, as the original does. */
u32 insert_folder_entry(u16 *folder, u32 unchanged_result, s32 length, u32 chip, s32 insert_index) {
    s32 i;

    if (insert_index > length) {
        return unchanged_result;
    }

    /* Work backwards from the last entry so nothing is overwritten early. */
    for (i = length - 1; i >= insert_index; i--) {
        folder[i + 1] = folder[i];
    }
    folder[insert_index] = chip;

    return length + 1;
}

/* folder_insertChipAtIndex_800A672(r0 = folder, r1 = length, r2 = chip, r3 = insert index) -> r0 */
Next folder_insertChipAtIndex_800A672(void) {
    R0 = insert_folder_entry(G(u16, R0), R0, (s32)R1, R2, (s32)R3);
    RETURN_TO_CALLER();
}

/* ── battle_advanceUnk40IfFlagSet_800A6A6 ── */
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
BattleOverResult check_battle_over(void);
u32 battle_get_flags(void);

enum {
    CHIP_USE_FRAME_LIMIT = 0x8C9F, /* ceiling of the chip-use frame counter */
    BATTLE_FLAG_COUNT_CHIP_USE = 1 /* battle flag that lets the counter run */
};

/* What one step of the chip-use frame counter leaves for its callers. */

/* Advances the battle's chip-use frame counter by one, saturating at
 * CHIP_USE_FRAME_LIMIT. Does nothing if time is stopped, the battle is
 * paused or over, or the battle flag for counting is clear.
 * The limit and the battle state address passed in are returned unchanged
 * on the paths that do not produce them. */
ChipUseFrameStep step_chip_use_frame_counter(u32 frame_limit, u32 battle_state_address) {
    ChipUseFrameStep step = {{false, frame_limit}, battle_state_address};

    if (battle_time_stop_flag() != 0) {
        return step;
    }
    if (query_battle_paused().paused != 0) {
        return step;
    }

    BattleOverResult over_check = check_battle_over();
    step.battle_state_address = (uintptr_t)over_check.battleState;
    if (over_check.lastByte != 0) {
        return step;
    }
    if ((battle_get_flags() & BATTLE_FLAG_COUNT_CHIP_USE) == 0) {
        return step;
    }

    BattleState *state = eToolkit.BattleStatePtr;
    s32 counter = state->ChipUseFrameCounter + 1;
    if (counter >= CHIP_USE_FRAME_LIMIT) {
        counter = CHIP_USE_FRAME_LIMIT;
    }
    state->ChipUseFrameCounter = counter;

    step.advance.reached_frame_limit = true;
    step.advance.frame_limit = CHIP_USE_FRAME_LIMIT;
    return step;
}

ChipUseAdvanceResult advance_chip_use_frame_counter(void) {
    return step_chip_use_frame_counter(0, 0).advance;
}

Next battle_advanceUnk40IfFlagSet_800A6A6(void) {
    ChipUseFrameStep step = step_chip_use_frame_counter(R2, R3);
    R2 = step.advance.frame_limit;
    R3 = step.battle_state_address;
    RETURN_TO_CALLER();
}

/* ── battle_tickRunningFrameCounter_800A6D8 ── */
/*
 * battle_tickRunningFrameCounter_800A6D8: Proposed name: battle_tickRunningFrameCounter_800A6D8. Advances the
 * battle-state halfword at +0x38 by one each frame, but only when the battle is not time-stopped, not paused,
 * not over, and battle flags bit 0 is set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A6D8-0800A704
 * THUMB, bn6f asm00_1.s:17290). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_tickRunningFrameCounter_800A6D8_typed) */
static Next L_battle_tickRunningFrameCounter_800A6D8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800A6D8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800A6DA: bl battle_isTimeStop */
    {
        SYNC_SNAP(R10) LR = (u32)0x800A6DE | 1u;
        CALL_LEAF(battle_isTimeStop, 0x800A6DE);
        SYNC_CHECK(0x800A6DE, R10);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x800A6DE);
    }
    /* 0800A6DE: bne locret_800A702 */
    if (COND_NE) {
        goto L_0800A702;
    }
    /* 0800A6E0: bl battle_isPaused */
    {
        SYNC_SNAP(R10) LR = (u32)0x800A6E4 | 1u;
        CALL_LEAF(battle_isPaused, 0x800A6E4);
        SYNC_CHECK(0x800A6E4, R10);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x800A6E4);
    }
    /* 0800A6E4: bne locret_800A702 */
    if (COND_NE) {
        goto L_0800A702;
    }
    /* 0800A6E6: bl battle_isBattleOver */
    {
        SYNC_SNAP(R10) LR = (u32)0x800A6EA | 1u;
        CALL_LEAF(battle_isBattleOver, 0x800A6EA);
        SYNC_CHECK(0x800A6EA, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A6EA);
    }
    /* 0800A6EA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0800A702;
    }
    /* 0800A6EC: bne locret_800A702 */
    /* 0800A6EE: bl battle_getFlags */
    {
        SYNC_SNAP(R10) LR = (u32)0x800A6F2 | 1u;
        CALL_LEAF(battle_getFlags, 0x800A6F2);
        SYNC_CHECK(0x800A6F2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A6F2);
    }
    /* 0800A6F2: mov r1, #1 */
    r1 = 1;
    /* 0800A6F4: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0800A702;
    }
    /* 0800A6F6: beq locret_800A702 */
    /* 0800A6F8: mov r0, r10 */
    r0 = r10;
    /* 0800A6FA: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800A6FC: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0800A6FE: add r1, #1 */
    r1 = r1 + 1;
    /* 0800A700: strh r1, [r0,#0x38] */
    ST16(r0 + 0x38, r1);
L_0800A702:;
    /* 0800A702: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_tickRunningFrameCounter_800A6D8_typed(void) {
    u32 return_address = LR;
    run(L_battle_tickRunningFrameCounter_800A6D8);
    LR = return_address;
}

/*
 * battle_tickRunningFrameCounter_800A6D8() -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_tickRunningFrameCounter_800A6D8(void) {
    battle_tickRunningFrameCounter_800A6D8_typed();
    return DONE;
}

/* ── battle_getStateUnk40_800A704 ── */
/* Reads the chip-use frame counter from the battle state reached through the toolkit. */
u32 battle_get_chip_use_frame_counter(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    return battle_state->ChipUseFrameCounter;
}

/* battle_getStateUnk40_800A704(r10 = toolkit) -> r0 = chip-use frame counter */
Next battle_getStateUnk40_800A704(void) {
    R0 = battle_get_chip_use_frame_counter();
    RETURN_TO_CALLER();
}

/* ── battle_clearStateHalfword38_800A714 ── */
/*
 * battle_clearStateHalfword38_800A714: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A714-0800A71E
 * THUMB, bn6f asm00_1.s:17337). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800A714_typed) */
static Next L_battle_clearStateHalfword38_800A714(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR;
    /* 0800A714: mov r1, #0 */
    r1 = 0;
    /* 0800A716: mov r0, r10 */
    r0 = r10;
    /* 0800A718: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800A71A: strh r1, [r0,#0x38] */
    ST16(r0 + 0x38, r1);
    /* 0800A71C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800A714_typed(void) {
    u32 return_address = LR;
    run(L_battle_clearStateHalfword38_800A714);
    LR = return_address;
}

/*
 * battle_clearStateHalfword38_800A714() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearStateHalfword38_800A714(void) {
    sub_800A714_typed();
    return DONE;
}

/* ── getBattleSettingsFromList0 ── */
/* Size of one battleSettingsList0 entry, in bytes. */
enum { BATTLE_SETTINGS_LIST0_ENTRY_SIZE = 0x10 };

/* getBattleSettingsFromList0: returns the address of entry `index` in battleSettingsList0.
 * Index arithmetic wraps at 32 bits, as the original mul does. */
Rec_get_battle_effects_from_settings_settings *battle_settings_list0_entry(u32 index) {
    return (Rec_get_battle_effects_from_settings_settings *)(battleSettingsList0 +
                                                             index * BATTLE_SETTINGS_LIST0_ENTRY_SIZE);
}

/* getBattleSettingsFromList0(r0 = index) -> r0 = entry address */
Next getBattleSettingsFromList0(void) {
    R0 = (u32)(uintptr_t)battle_settings_list0_entry(R0);
    RETURN_TO_CALLER();
}

/* ── getBattleSettingsFromList1 ── */
/* One BattleSettings record in BattleSettingsList1 is 0x10 bytes. */
enum { BATTLE_SETTINGS_RECORD_SIZE = 0x10 };

/* Returns the address of entry battleSettingsIdx in BattleSettingsList1. */
u32 get_battle_settings_from_list1(u32 battleSettingsIdx) {
    return A_BattleSettingsList1 + battleSettingsIdx * BATTLE_SETTINGS_RECORD_SIZE;
}

/* (int battleSettingsIdx = r0) -> BattleSettings* in r0 */
Next getBattleSettingsFromList1(void) {
    R0 = get_battle_settings_from_list1(R0);
    RETURN_TO_CALLER();
}

/* ── isSameSubsystem_800A732 ── */
CurSubsystemResult check_cur_subsystem_in_use(void);

/* Bit 1 of the shared subsystem state byte: set while the subsystems count as the same. */
#define SAME_SUBSYSTEM_FLAG (1u << 1)

typedef struct {
    u32 is_same;       /* 1 = TRUE, 0 = FALSE */
    u32 state_address; /* the incoming value, or the address of the shared subsystem state when busy */
} SubsystemCheck;

/* TRUE when nothing is in use, or when the shared subsystem state byte still has
 * the "same subsystem" bit set. */
static SubsystemCheck is_same_subsystem(u32 state_address) {
    CurSubsystemResult current = check_cur_subsystem_in_use();

    if (!current.is_in_use) {
        return (SubsystemCheck){1, state_address};
    }

    bool is_same = (eStruct203F7D8.Unk_01 & SAME_SUBSYSTEM_FLAG) != 0;
    return (SubsystemCheck){is_same, A_eStruct203F7D8};
}

Next isSameSubsystem_800A732(void) {
    SubsystemCheck check = is_same_subsystem(R3);
    R0 = check.is_same;
    R3 = check.state_address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_testStateUnk5cFlag ── */
/*
 * battle_testStateUnk5cFlag: Boolean check on a flag in the battle state's Unk_5c field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A754-0800A772
 * THUMB, bn6f asm00_1.s:17399). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_testStateUnk5cFlag_typed) */
static Next L_battle_testStateUnk5cFlag(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0800A754: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800A756: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0800A758: bl battle_getStateUnk5c_800139A */
    {
        SYNC_SNAP(R1, R2) LR = (u32)0x800A75C | 1u;
        CALL_LEAF(battle_getStateUnk5c_800139A, 0x800A75C);
        SYNC_CHECK(0x800A75C, R1, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A75C);
    }
    /* 0800A75C: pop {r2} */
    {
        u32 a = SP;
        r2 = LD32(a);
        SP = a + 4;
    }
    /* 0800A75E: mov r1, #4 */
    r1 = 4;
    /* 0800A760: tst r2, r2 */
    if ((r2 & r2) == 0) {
        goto L_0800A766;
    }
    /* 0800A762: beq loc_800A766 */
    /* 0800A764: mov r1, #8 */
    r1 = 8;
L_0800A766:;
    /* 0800A766: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0800A76E;
    }
    /* 0800A768: beq loc_800A76E */
    /* 0800A76A: mov r0, #1 */
    r0 = 1;
    /* 0800A76C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0800A76E:;
    /* 0800A76E: mov r0, #0 */
    r0 = 0;
    /* 0800A770: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_testStateUnk5cFlag_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_testStateUnk5cFlag);
    LR = return_address;
}

/*
 * battle_testStateUnk5cFlag(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_testStateUnk5cFlag(void) {
    battle_testStateUnk5cFlag_typed(R0);
    return DONE;
}

/* ── battle_canAllianceAct_800A772 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_canAllianceAct_800A772(void) {
    return read_alliance_permission_flags();
}

enum {
    PERMIT_PLAYER_ALLIANCE = 4,
    PERMIT_OPPONENT_ALLIANCE = 8,
};

CanActResult battle_canAllianceAct(u32 alliance, u32 previous_alliance, BattleObject *battle_obj) {
    AIData *ai_data = battle_obj->AIDataPtr;

    /* Chip lockout prevents acting and skips the alliance permission check. */
    if (ai_data->ChipLockoutTimer != 0) {
        return (CanActResult){0, previous_alliance};
    }

    u32 permission_flags = call_battle_getStateUnk5c_800139A_battle_canAllianceAct_800A772();
    u32 permission_bit = alliance == 0 ? PERMIT_PLAYER_ALLIANCE : PERMIT_OPPONENT_ALLIANCE;

    return (CanActResult){(permission_flags & permission_bit) != 0, alliance};
}

/* battle_canAllianceAct_800A772(r0 = alliance, r2 = pass-through, r5 = battle object) -> r0, r2 */
Next battle_canAllianceAct_800A772(void) {
    CanActResult res = battle_canAllianceAct(R0, R2, G(BattleObject, R5));
    R0 = res.can_act;
    R2 = res.checked_alliance;
    RETURN_TO_CALLER();
}

/* ── sfx_playSfx0C_800A79C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_alliance_permission_flags(u32 flags);
/* generated wrapper: battle_SetStateUnk5c_80013A2 calls its typed function set_alliance_permission_flags directly (C values, no guest registers) */
static inline void call_battle_SetStateUnk5c_80013A2(u32 flags) {
    set_alliance_permission_flags(flags);
}

/* Sound effect request for the battle state routine. The sound ID is kept as
 * the original's literal (no name in the headers yet). */
enum { SFX_PLAY_REQUEST = 0xC };

/* sfx_playSfx0C_800A79C: 0800A79C-0800A7A6 THUMB
 * Requests the sound effect by passing it to the battle state routine. */
void play_sfx_0c(void) {
    call_battle_SetStateUnk5c_80013A2(SFX_PLAY_REQUEST);
}

/* sfx_playSfx0C_800A79C: no inputs used, no outputs. */
Next sfx_playSfx0C_800A79C(void) {
    play_sfx_0c();
    RETURN_TO_CALLER();
}

/* ── battle_countOpponentActorsWithNameIdInRange_800A7A6 ── */
enum { OPPONENT_ACTOR_SLOTS = 4 };

/* Count opponent actors whose NameID lies in [min_id, max_id] (inclusive, signed compare).
 * Scans the four OpponentActors slots; empty slots are skipped. */
u32 count_opponent_actors_in_range(s32 min_id, s32 max_id) {
    /* The OpponentActors bytes hold one actor pointer per slot. */
    BattleObject **actors = (BattleObject **)eToolkit.BattleStatePtr->OpponentActors;
    u32 count = 0;

    for (u32 slot = 0; slot < OPPONENT_ACTOR_SLOTS; slot++) {
        BattleObject *actor = actors[slot];
        if (actor != NULL) {
            s32 name_id = actor->NameID;
            if (name_id >= min_id && name_id <= max_id) {
                count++;
            }
        }
    }
    return count;
}

/* battle_countOpponentActorsWithNameIdInRange_800A7A6(r1 = min NameID, r2 = max NameID) -> r0 = count
 * The original restores r4-r7 from the stack, so they are left untouched here.
 * The loop ends with r3 = 0x10, the byte size of the actor slot table. */
Next battle_countOpponentActorsWithNameIdInRange_800A7A6(void) {
    R0 = count_opponent_actors_in_range((s32)R1, (s32)R2);
    R3 = 0x10;
    RETURN_TO_CALLER();
}

/* ── IsCurSubsystemInUse ── */
/* Result of check_cur_subsystem_in_use: whether the current subsystem is marked in use,
 * the flags word it was read from, and the in-use bit that was tested. */

/* Reports whether the current subsystem is marked in use. */
CurSubsystemResult check_cur_subsystem_in_use(void) {
    CurSubsystemResult check;
    u32 flags = flags32_20093A4;
    u32 in_use_mask = FLAGS_20093A4_CUR_SUBSYSTEM_IN_USE;

    check.is_in_use = FALSE;
    if ((flags & in_use_mask) != 0) {
        check.is_in_use = TRUE;
    }
    check.flags_word = flags;
    check.in_use_bit = in_use_mask;
    return check;
}

/* IsCurSubsystemInUse: 0800A7D0-0800A7E2 THUMB, bn6f asm00_1.s:17244 inputs: lr */
Next IsCurSubsystemInUse(void) {
    CurSubsystemResult check = check_cur_subsystem_in_use();
    R0 = check.is_in_use;
    R2 = check.in_use_bit;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getStateByte0d_800A7E2 ── */
/* Returns the player side of the current battle. The toolkit struct holds a
 * pointer to the battle state, and the side is a byte inside that state. */
u32 battle_player_side(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    return battle_state->PlayerSide;
}

/* battle_getStateByte0d_800A7E2(r10 = toolkit) -> r0 = player side */
Next battle_getStateByte0d_800A7E2(void) {
    R0 = battle_player_side();
    RETURN_TO_CALLER();
}

/* ── encryption_decryptPackTable30_800a7ea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70_encryption_decryptPackTable30_800a7ea(u32 index) {
    encryption_apply_pack_byte(index);
}

enum {
    PACK_TABLE_ENTRIES = 30,
    PACK_INDEX_MASK = 0x1FF /* low 9 bits of a packed entry */
};

/* Walks a table of 30 packed 16-bit entries and applies the pack routine to
 * the index held in the low 9 bits of each one. The upper bits of an entry
 * are not passed on, as the callee does not use them. */
void decrypt_pack_table30(u16 *table) {
    const u16 *entries = table;

    for (u32 entry_no = 0; entry_no < PACK_TABLE_ENTRIES; entry_no++) {
        u32 pack_index = entries[entry_no] & PACK_INDEX_MASK;
        call_encryption_applyPack_8006e70_encryption_decryptPackTable30_800a7ea(pack_index);
    }
}

/* The saved table pointer is restored by the original before it returns, so
 * the adapter writes no result. */
Next encryption_decryptPackTable30_800a7ea(void) {
    decrypt_pack_table30(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── chip_listHasDataByte7Equal2_800A80C ── */
/*
 * chip_listHasDataByte7Equal2_800A80C: Proposed name: battle_scanChipIdsForClassTwo_800A80C. Checks up to ten chip IDs in a list and
 * returns 1 if any chip has class byte value 2, otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A80C-0800A832
 * THUMB, bn6f asm00_1.s:17553). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800A80C_typed) */
static Next L_chip_listHasDataByte7Equal2_800A80C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR;
    /* 0800A80C: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0800A80E: mov r4, r0 */
    r4 = r0;
    /* 0800A810: mov r5, #0 */
    r5 = 0;
L_0800A812:;
    /* 0800A812: ldrh r0, [r4] */
    r0 = LD16(r4);
    /* 0800A814: lsl r0, r0, #0x17 */
    r0 = (r0 << 23);
    /* 0800A816: lsr r0, r0, #0x17 */
    r0 = (r0 >> 23);
    /* 0800A818: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x800A81C | 1u;
        CALL_LEAF(getChip8021DA8, 0x800A81C);
        SYNC_CHECK(0x800A81C, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800A81C);
    }
    /* 0800A81C: ldrb r0, [r0,#7] */
    r0 = LD8(r0 + 7);
    /* 0800A81E: cmp r0, #2 */
    if (r0 == 2) {
        goto L_0800A82E;
    }
    /* 0800A820: beq loc_800A82E */
    /* 0800A822: add r4, #2 */
    r4 = r4 + 2;
    /* 0800A824: add r5, #1 */
    r5 = r5 + 1;
    /* 0800A826: cmp r5, #0xa */
    if ((s32)r5 < (s32)0xA) {
        goto L_0800A812;
    }
    /* 0800A828: blt loc_800A812 */
    /* 0800A82A: mov r0, #0 */
    r0 = 0;
    /* 0800A82C: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
L_0800A82E:;
    /* 0800A82E: mov r0, #1 */
    r0 = 1;
    /* 0800A830: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_800A80C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_chip_listHasDataByte7Equal2_800A80C);
    LR = return_address;
}

/*
 * chip_listHasDataByte7Equal2_800A80C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next chip_listHasDataByte7Equal2_800A80C(void) {
    sub_800A80C_typed(R0);
    return DONE;
}

/* ── battle_getStateByteNibbles_800A832 ── */
#define NIBBLE_MASK 0xF

/* Split the current battle's result byte into its two nibbles. */
BattleResultNibbles get_battle_result_nibbles(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 battle_result = battle_state->BattleResult;
    BattleResultNibbles nibbles;

    nibbles.low = battle_result & NIBBLE_MASK;
    nibbles.high = battle_result >> 4;
    nibbles.mask = NIBBLE_MASK;
    nibbles.carry = (battle_result >> 3) & 1;
    return nibbles;
}

/* battle_getStateByteNibbles_800A832() -> r0 = low nibble, r1 = high nibble, r2 = 0xF, nz, c */
Next battle_getStateByteNibbles_800A832(void) {
    BattleResultNibbles r = get_battle_result_nibbles();
    R0 = r.low;
    R1 = r.high;
    R2 = r.mask;
    cpu.c = r.carry;
    RETURN_TO_CALLER();
}

/* ── setTwoStructs_800A840 ── */
u32 set_battle_result(u32 result);

/* Store the result byte in the current battle state, then run the battle-result routine with the
 * same value. Returns the address that routine hands back (the base of its result record). */
u32 record_battle_result(u32 battle_result) {
    eToolkit.BattleStatePtr->BattleResult = battle_result;
    return set_battle_result(battle_result);
}

/* Record the battle outcome, for callers that do not need the returned address. */
void store_battle_result(u32 battle_result) {
    record_battle_result(battle_result);
}

Next setTwoStructs_800A840(void) {
    record_battle_result(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPhase ── */
/* Read the current battle phase from the toolkit's battle state.
 * Returns the phase byte. */
u32 battle_getPhase_impl(void) {
    BattleState *battleState = eToolkit.BattleStatePtr;
    return battleState->BattlePhase;
}

/* Entry point for the game's battle_getPhase call. */
Next battle_getPhase(void) {
    R0 = battle_getPhase_impl();
    RETURN_TO_CALLER();
}

/* ── battle_getSideFlagBits ── */
/*
 * battle_getSideFlagBits: Builds a 2-bit mask from battle-state bytes 0x12/0x13 (bit set when the byte is 0),
 * which the caller remaps into a battle-result code stored in a table entry.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800A856-0800A86E THUMB, bn6f asm00_1.s:17622). Contract: inputs r10 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getSideFlagBits_typed) */
static Next L_battle_getSideFlagBits(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r10 = R10, lr = LR;
    /* 0800A856: mov r0, #0 */
    r0 = 0;
    /* 0800A858: mov r3, r10 */
    r3 = r10;
    /* 0800A85A: ldr r3, [r3,#oToolkit_BattleStatePtr] */
    r3 = LD32(r3 + oToolkit_BattleStatePtr);
    /* 0800A85C: ldrb r1, [r3,#0x12] */
    r1 = LD8(r3 + 0x12);
    /* 0800A85E: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_0800A864;
    }
    /* 0800A860: bne loc_800A864 */
    /* 0800A862: add r0, #1 */
    r0 = r0 + 1;
L_0800A864:;
    /* 0800A864: ldrb r1, [r3,#0x13] */
    r1 = LD8(r3 + 0x13);
    /* 0800A866: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_0800A86C;
    }
    /* 0800A868: bne locret_800A86C */
    /* 0800A86A: add r0, #2 */
    r0 = r0 + 2;
L_0800A86C:;
    /* 0800A86C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_getSideFlagBits_typed(void) {
    u32 return_address = LR;
    run(L_battle_getSideFlagBits);
    LR = return_address;
    return R0;
}

/*
 * battle_getSideFlagBits() -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getSideFlagBits(void) {
    R0 = battle_getSideFlagBits_typed();
    return DONE;
}

/* ── battle_scanAliveActorsNoWrite_800A86E ── */
/* battle_scanAliveActorsNoWrite_800A86E: 0800A86E-0800A892 THUMB, bn6f asm00_1.s:17389
 *
 * Walks the alive-actor slots of the battle state. For each slot that holds an
 * actor whose AI data has a subordinate slot, the original also loads that
 * actor's HP. No caller uses it, and the function writes no memory, so the scan
 * has no visible effect and the HP load is dropped here.
 */
enum { ALIVE_ACTOR_SLOTS = 8, NO_SUBORDINATE_SLOT = 0xFF };

/* Battle state layout as this function uses it: only the alive-actor list is known here. */
typedef struct {
    u8 pad_00[oBattleState_AliveBattleActors];
    BattleObject *AliveBattleActors[ALIVE_ACTOR_SLOTS];
} BattleAliveActorsRecord;

void scan_alive_battle_actors(void) {
    BattleAliveActorsRecord *battle_state = (BattleAliveActorsRecord *)eToolkit.BattleStatePtr;

    for (s32 slot = 0; slot < ALIVE_ACTOR_SLOTS; slot++) {
        BattleObject *actor = battle_state->AliveBattleActors[slot];
        if (actor == NULL) {
            continue;
        }

        AIData *ai_data = actor->AIDataPtr;
        if (ai_data->AISubordinateSlot == NO_SUBORDINATE_SLOT) {
            continue;
        }
    }
}

/* battle_scanAliveActorsNoWrite_800A86E() -> nothing */
Next battle_scanAliveActorsNoWrite_800A86E(void) {
    scan_alive_battle_actors();
    RETURN_TO_CALLER();
}

/* ── battle_tickCustomScreenEffect_800A892 ── */
u32 get_battle_effects_GetBattleEffects(void);
BattleResultNibbles get_battle_result_nibbles(void);
void battle_setup_sequence_battle_initFullSetup_8005DBE(void);

/* Custom screen-effect tick: if battle effect bit 0x100 is set and bit 0x8 is clear,
 * and the low nibble of the battle state byte is 2, run the full battle setup. */
#define BATTLE_EFFECT_SCREEN_BIT 0x100
#define BATTLE_EFFECT_SKIP_BIT   0x8
#define BATTLE_STATE_TRIGGER     2

void tick_custom_screen_effect(void) {
    u32 effects = get_battle_effects_GetBattleEffects();

    if ((effects & BATTLE_EFFECT_SCREEN_BIT) == 0) {
        return;
    }
    if ((effects & BATTLE_EFFECT_SKIP_BIT) != 0) {
        return;
    }
    if (get_battle_result_nibbles().low != BATTLE_STATE_TRIGGER) {
        return;
    }

    battle_setup_sequence_battle_initFullSetup_8005DBE();
}

/* battle_tickCustomScreenEffect_800A892: no arguments and no computed results. */
Next battle_tickCustomScreenEffect_800A892(void) {
    tick_custom_screen_effect();
    RETURN_TO_CALLER();
}

/* ── battle_getLoserEffectTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_getLoserEffectTimer(void) {
    return battle_player_side();
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

enum {
    NAVI_STATS_LOSER_EFFECT_INDEX_OFFSET = 0x29 /* NaviStats byte that indexes the loser effect timer table */
};

/* Timer for the loser effect: index a per-stat table at byte_800A8C8 with the
 * byte that GetBattleNaviStatsByte returns for the battle state. */
u32 loser_effect_timer(void) {
    u32 alliance = call_battle_getStateByte0d_800A7E2_battle_getLoserEffectTimer();
    u32 timerIndex = get_navi_stats_byte_GetBattleNaviStatsByte(alliance, NAVI_STATS_LOSER_EFFECT_INDEX_OFFSET);
    return byte_800A8C8[timerIndex];
}

/* battle_getLoserEffectTimer() -> r0 = timer byte, r1 = table address.
 * r6 is left as GetBattleNaviStatsByte set it. */
Next battle_getLoserEffectTimer(void) {
    R0 = loser_effect_timer();
    R1 = A_byte_800A8C8;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStat29TableByte_800A8D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_sub_800A8D4(void) {
    return battle_player_side();
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

enum { NAVI_STATS_TABLE_INDEX_OFFSET = 0x29 };

/* Look up the table entry selected by the player's Navi stats. */
navi_table_result read_navi_table_entry(void) {
    u32 alliance = call_battle_getStateByte0d_800A7E2_sub_800A8D4();
    u32 index = call_GetBattleNaviStatsByte(alliance, NAVI_STATS_TABLE_INDEX_OFFSET);
    const u8 *table = byte_800A8EC;

    return (navi_table_result){table[index], (uintptr_t)table};
}

/* battle_getNaviStat29TableByte_800A8D4: returns r0 = table entry, r1 = table base. */
Next battle_getNaviStat29TableByte_800A8D4(void) {
    navi_table_result result = read_navi_table_entry();
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_testFlag0x40_800A8F8 ── */
enum {
    CHECKED_BATTLE_FLAG = 0x40 /* the battle flags bit this function tests */
};

FlagTestResult test_battle_flag_mask(u32 mask);

/* Returns 1 if battle flag 0x40 is set, else 0. */
u32 is_battle_flag_0x40_set(void) {
    if (test_battle_flag_mask(CHECKED_BATTLE_FLAG).masked == 0) {
        return 0;
    }
    return 1;
}

/* battle_testFlag0x40_800A8F8() -> r0 = 0 or 1, with flags set from r0; r1 = the tested mask */
Next battle_testFlag0x40_800A8F8(void) {
    R0 = is_battle_flag_0x40_set();
    R1 = CHECKED_BATTLE_FLAG;
    SET_FLAGS_ADD(R0, 0); /* Thumb `mov r0, r4` is `adds r0, r4, #0`: C and V clear */
    RETURN_TO_CALLER();
}

/* ── clearBattleStateCounter_800A908 ── */
/* Clear the 32-bit battle state counter to 0. */
void clear_battle_state_counter(void) {
    dword_2000B30.unk_00 = 0; /* Bn6f has no global for the battle state counter */
}

Next clearBattleStateCounter_800A908(void) {
    clear_battle_state_counter();
    RETURN_TO_CALLER();
}

/* ── battle_initIdListStructs_800A954 ── */
void init_id_list_struct(IdListStruct *structAddr);

enum { ID_LIST_EMPTY_ENTRY_battle_initIdListStructs_800A954 = 0xFF };

/* Empties the two battle ID list structs. */
void init_both_id_lists(void) {
    init_id_list_struct(byte_20349C0);
    init_id_list_struct(byte_2034A10);
}

/* battle_initIdListStructs_800A954: initialize both ID lists; anything else it leaves behind comes from the callee. */
Next battle_initIdListStructs_800A954(void) {
    init_both_id_lists();
    R2 = ID_LIST_EMPTY_ENTRY_battle_initIdListStructs_800A954; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── initIdListStruct_800A964 ── */
void zero_fill_by_word(u32 dest, u32 size);
void fill_bytes_down(u8 *buffer, u32 count, u8 value);

enum {
    ID_LIST_CAPACITY = 12,      /* entries in the ID list */
    ID_LIST_STRUCT_SIZE = 0x50, /* bytes cleared on initialization */
    ID_LIST_EMPTY_ENTRY = 0xFF  /* marks a free slot of the ID list */
};

/* layout as this function uses it: a cleared block holding a list of IDs */
typedef struct {
    u8 unk_00[2];
    u8 ids[ID_LIST_CAPACITY];
    u8 pad_0E[ID_LIST_STRUCT_SIZE - ID_LIST_CAPACITY - 2];
} IdListLayout;

/* initIdListStruct_800A964: 0800A964-0800A97A THUMB, bn6f asm00_1.s:17549
 * Zero-fill the whole struct, then mark every entry of its ID list as empty. */
void init_id_list_struct(IdListStruct *structAddr) {
    IdListLayout *list = (IdListLayout *)structAddr;

    zero_fill_by_word((uintptr_t)structAddr, ID_LIST_STRUCT_SIZE);
    fill_bytes_down(list->ids, ID_LIST_CAPACITY, ID_LIST_EMPTY_ENTRY);
}

/* initIdListStruct_800A964(r0 = struct address) -> r2 (the empty-entry byte used for the fill) */
Next initIdListStruct_800A964(void) {
    init_id_list_struct(G(IdListStruct, R0));
    R2 = ID_LIST_EMPTY_ENTRY;
    RETURN_TO_CALLER();
}

/* ── battle_IsBattleEnding_800A97A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_IsBattleEnding_800A97A(void) {
    return get_battle_effects_GetBattleEffects();
}

/* Battle-ending check. The battle is ending when the end-of-battle effect flag
 * is set and the battle phase has reached BATTLE_PHASE_ENDING. The original
 * also leaves two values behind (the flag mask or the phase, and the battle
 * state address or the caller's value); callers never read them, but they are
 * reproduced here. */
#define BATTLE_EFFECT_BATTLE_ENDING 0x8u
#define BATTLE_PHASE_ENDING         0xFu

BattleEndingCheck check_battle_ending(u32 carried_value) {
    BattleEndingCheck out;
    u32 effects = call_GetBattleEffects_battle_IsBattleEnding_800A97A();

    /* End-of-battle effect not set: the battle is not ending. */
    if ((effects & BATTLE_EFFECT_BATTLE_ENDING) == 0) {
        out.is_ending = 0;
        out.flag_or_phase = BATTLE_EFFECT_BATTLE_ENDING;
        out.state_address = carried_value;
        return out;
    }

    /* Otherwise check the battle phase from the toolkit's battle state. */
    BattleState *state = eToolkit.BattleStatePtr;
    u32 phase = state->BattlePhase;
    out.flag_or_phase = phase;
    out.state_address = (uintptr_t)state;
    if (phase < BATTLE_PHASE_ENDING) {
        out.is_ending = 0;
    } else {
        out.is_ending = 1;
    }
    return out;
}

Next battle_IsBattleEnding_800A97A(void) {
    BattleEndingCheck ending = check_battle_ending(R3);
    R0 = ending.is_ending;
    R3 = ending.state_address;
    RETURN_TO_CALLER();
}

/* ── LoadVirusNameIDsForUpToFourSlots_800A998 ── */
enum {
    BATTLE_SIDES = 2,
    SIDE_ACTOR_SLOTS = 4 /* alive-actor list entries per battle side */
};

/* BattleState's alive-actor lists, one per side, back to back; layout as this function uses it */
typedef struct {
    u8 pad_00[oBattleState_AliveBattleActors];
    BattleObject *Actors[BATTLE_SIDES][SIDE_ACTOR_SLOTS];
} BattleStateAliveActors;

/* LoadVirusNameIDsForUpToFourSlots_800A998 (0800A998): copies the name IDs of the
 * living actors on the opposing side (the side not selected by PlayerSide) into
 * name_id_arr, skipping empty slots. Returns the number of IDs written. */
u32 load_virus_name_ids(u16 *name_id_arr) {
    BattleState *battle = eToolkit.BattleStatePtr;
    u32 opposing_side = 1 ^ battle->PlayerSide;
    BattleStateAliveActors *alive = (BattleStateAliveActors *)battle;

    u32 stored = 0;
    for (u32 slot = 0; slot < SIDE_ACTOR_SLOTS; slot++) {
        BattleObject *actor = alive->Actors[opposing_side][slot];
        if (actor != NULL) {
            name_id_arr[stored] = actor->NameID;
            stored++;
        }
    }
    return stored;
}

/* LoadVirusNameIDsForUpToFourSlots_800A998(r0 = name_id_arr) -> r0 */
Next LoadVirusNameIDsForUpToFourSlots_800A998(void) {
    R0 = load_virus_name_ids(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── setBattleStateUnk11Flag_800A9CA ── */
/* Set flag bits in the current battle state's StateFlags byte.
 * Returns the battle state that was updated. */
BattleState *set_battle_state_flags(u32 flags) {
    BattleState *state = eToolkit.BattleStatePtr;
    state->StateFlags |= flags;
    return state;
}

/* setBattleStateUnk11Flag_800A9CA(r0 = flags) -> r3 = battle state */
Next setBattleStateUnk11Flag_800A9CA(void) {
    R3 = (uintptr_t)set_battle_state_flags(R0);
    RETURN_TO_CALLER();
}

/* ── clearBattleStateUnk11Flag_800A9D6 ── */
/* Clear the given bits in the current battle state's StateFlags byte.
 * Returns the battle state. */
BattleState *clear_battle_state_flags(u32 clear_mask) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    battle_state->StateFlags &= ~clear_mask;
    return battle_state;
}

/* clearBattleStateUnk11Flag_800A9D6(r0 = clear mask) -> r3 = battle state */
Next clearBattleStateUnk11Flag_800A9D6(void) {
    R3 = (uintptr_t)clear_battle_state_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_GetObjectByteAt14_800A9E2 ── */
/* Read the indexed state flags for the current battle. */
BattleByteResult get_battle_byte_at_14(u32 index) {
    BattleByteResult result;
    result.state_ptr = eToolkit.BattleStatePtr;
    const u8 *state_flags = &result.state_ptr->Player0StateFlags;
    result.value = state_flags[index];
    return result;
}

Next battle_GetObjectByteAt14_800A9E2(void) {
    BattleByteResult res = get_battle_byte_at_14(R0);
    R0 = res.value;
    RETURN_TO_CALLER();
}

/* ── battle_networkInvert ── */
/* battle_networkInvert: 0800A9EC-0800A9F6 THUMB, bn6f asm00_1.s:17678
 * Reads the player side from the battle state reached through the toolkit
 * (r10) and XORs it into r0. Also leaves the battle state pointer in r1 and
 * the side byte in r2, as the original does. */

InvertResult battle_network_invert(u32 value) {
    InvertResult out;
    /* Battle state pointer lives in the toolkit struct. */
    out.battle_state = eToolkit.BattleStatePtr;
    /* Player side is a byte in the battle state. */
    out.player_side = out.battle_state->PlayerSide;
    out.result = value ^ out.player_side;
    return out;
}

/* battle_networkInvert(r0 = value, r10 = toolkit) -> r0, r1, r2; sets NZ from r0 */
Next battle_networkInvert(void) {
    InvertResult res = battle_network_invert(R0);
    R0 = res.result;
    R1 = (u32)(uintptr_t)res.battle_state;
    R2 = res.player_side;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearEnemyFadeinList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);
/* generated wrapper: getNextEntryAddress_800AAAE calls its typed function next_entry_address directly (C values, no guest registers) */
static inline u32 call_getNextEntryAddress_800AAAE_battle_clearEnemyFadeinList(u32 entry_index) {
    return (u32)(uintptr_t)next_entry_address(entry_index).entry_address;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_clearEnemyFadeinList(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero the enemy fade-in list's 0x80-byte block. The block's address is the
 * address of entry 0, as returned by getNextEntryAddress_800AAAE. */
#define ENEMY_FADEIN_LIST_BYTES 0x80

void clear_enemy_fadein_list(void) {
    u32 list_address = call_getNextEntryAddress_800AAAE_battle_clearEnemyFadeinList(0);
    call_ZeroFillByWord_battle_clearEnemyFadeinList(list_address, ENEMY_FADEIN_LIST_BYTES);
}

/* battle_clearEnemyFadeinList: no inputs or outputs */
Next battle_clearEnemyFadeinList(void) {
    clear_enemy_fadein_list();
    RETURN_TO_CALLER();
}

/* ── battleObject_isCurrentTurnBattleObject_800AA06 ── */
NextEntryAddress next_entry_address(u32 entry_index);

/* Entry of the Next array, layout as this function uses it: the first word is
 * the address of a battle object. */
typedef struct {
    u32 object_address;
} TurnEntry;

/* Checks whether the Next entry at entry_index holds the given battle object.
 * Also hands back the base of the Next array from the lookup. */
CurrentTurnCheck check_current_turn(u32 entry_index, u32 object_address) {
    NextEntryAddress lookup = next_entry_address(entry_index);
    const TurnEntry *entry = (const TurnEntry *)lookup.entry_address;
    CurrentTurnCheck check;

    check.is_current = 0;
    if (entry->object_address == object_address) {
        check.is_current = 1;
    }
    check.table_base = lookup.table_base;
    return check;
}

/* Returns 1 if the battle object at the given handle has an entry ID equal to
 * turn_id (the object whose turn it is), else 0. */
u32 is_current_turn_battle_object(u32 object_handle, u32 turn_id) {
    return check_current_turn(object_handle, turn_id).is_current;
}

/* battleObject_isCurrentTurnBattleObject_800AA06(r0 = entry index, r5 = battle object)
 * -> r0 = 0/1, r1 = Next array base. */
Next battleObject_isCurrentTurnBattleObject_800AA06(void) {
    CurrentTurnCheck check = check_current_turn(R0, R5);
    R0 = check.is_current;
    R1 = check.table_base;
    RETURN_TO_CALLER();
}

/* ── list_tryAddUniqueEntry_800AA1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);

enum {
    LIST_ENTRY_COUNT = 8 /* words in one registry list */
};

/* Scan the registry list with this index. Return 0 if value is already present,
 * store it in the first empty (zero) slot and return 1, or return 0 if the list
 * is full. The last word read is returned too. */
UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value) {
    UniqueAddResult res = {0, 0};
    u32 *list = (u32 *)next_entry_address(listArg).entry_address;

    for (u32 slot = 0; slot < LIST_ENTRY_COUNT; slot++) {
        u32 word = list[slot];
        res.lastWord = word;

        if (word == value) { /* already in the list: do not add a duplicate */
            res.stored = 0;
            return res;
        }
        if (word == 0) { /* empty slot: claim it */
            list[slot] = value;
            res.stored = 1;
            return res;
        }
    }

    res.stored = 0; /* list full */
    return res;
}

Next list_tryAddUniqueEntry_800AA1A(void) {
    UniqueAddResult res = list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(R0, R5);
    R1 = res.lastWord;
    RETURN_TO_CALLER();
}

/* ── battleObject_removeFromNextList_800AA40 ── */
NextEntryAddress next_entry_address(u32 entry_index);
CompactWords compact_entry_words(u32 entry_index);

enum {
    NEXT_ENTRY_SLOTS_battleObject_removeFromNextList_800AA40 =
        8 /* 32-bit slots searched in one entry of the Next list */
};

/* Clears every slot of the Next list entry that holds `value`. */
static void remove_value_from_list(u32 *slots, u32 value) {
    for (u32 slot = 0; slot < NEXT_ENTRY_SLOTS_battleObject_removeFromNextList_800AA40; slot++) {
        if (slots[slot] == value) {
            slots[slot] = 0;
        }
    }
}

/* Removes `value` (the battle object) from the Next list entry number `entry`,
 * then compacts that entry. Returns where the compacted words end and where the
 * entry block ends; the last member of the result carries nothing. */
CompactResult remove_from_next_list(u32 entry, u32 value) {
    /* the entry is searched as plain words, compared with the object's address */
    u32 *slots = (u32 *)next_entry_address(entry).entry_address;
    remove_value_from_list(slots, value);

    CompactWords compacted = compact_entry_words(entry);
    CompactResult out = {compacted.write_ptr, compacted.end_ptr};
    return out;
}

/* battleObject_removeFromNextList_800AA40: r0 = entry, r5 = value -> r1, r3; r4 untouched */
Next battleObject_removeFromNextList_800AA40(void) {
    CompactResult res = remove_from_next_list(R0, R5);
    R1 = res.write_address;
    R3 = res.end_address;
    RETURN_TO_CALLER();
}

/* ── compactEntryWords_800AA64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);

/* Compacts the non-zero words of a 7-word entry block to its front, then zero-fills the rest.
 * The block is found by getNextEntryAddress_800AAAE. */
enum { ENTRY_WORDS = 7 };

CompactWords compact_entry_words(u32 entry_index) {
    u32 *block = (u32 *)next_entry_address(entry_index).entry_address;
    u32 *end = block + ENTRY_WORDS;
    u32 *source = block;
    u32 *destination = block;

    /* Copy every non-zero word forward, keeping order. */
    do {
        u32 value = *source;
        if (value != 0) {
            *destination++ = value;
        }
    } while (++source != end);

    /* Zero-fill the freed tail of the block. */
    while (destination != end) {
        *destination++ = 0;
    }

    CompactWords result = {(uintptr_t)destination, (uintptr_t)end};
    return result;
}

/* r4 is preserved by the original's pop, so it is not written here. */
Next compactEntryWords_800AA64(void) {
    CompactWords res = compact_entry_words(R0);
    R1 = res.write_ptr;
    R3 = res.end_ptr;
    RETURN_TO_CALLER();
}

/* ── battle_countAliveNextEntries_800AA92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);
/* generated wrapper: getNextEntryAddress_800AAAE calls its typed function next_entry_address directly (C values, no guest registers) */
static inline u8 *call_getNextEntryAddress_800AAAE_battle_countAliveNextEntries_800AA92(u32 entry_index) {
    return next_entry_address(entry_index).entry_address;
}

enum {
    NEXT_ENTRY_SLOTS = 8 /* words in one entry of the Next array */
};

/* One entry of the Next array, layout as this function uses it: a slot is occupied when non-zero. */
typedef struct {
    u32 Slots[NEXT_ENTRY_SLOTS];
} NextEntryRecord;

/* Counts the occupied slots of one entry of the Next array. */
u32 count_alive_next_entries(u32 entry_index) {
    /* the entry's address is only available as a number from the lookup */
    NextEntryRecord *entry =
        (NextEntryRecord *)call_getNextEntryAddress_800AAAE_battle_countAliveNextEntries_800AA92(entry_index);
    u32 alive_count = 0;

    for (u32 slot = 0; slot < NEXT_ENTRY_SLOTS; slot++) {
        if (entry->Slots[slot] != 0) {
            alive_count++;
        }
    }
    return alive_count;
}

/* battle_countAliveNextEntries_800AA92(r0 = entry index) -> r0 = alive count */
Next battle_countAliveNextEntries_800AA92(void) {
    R0 = count_alive_next_entries(R0);
    RETURN_TO_CALLER();
}

/* ── getNextEntryAddress_800AAAE ── */
/* Each eNextTable entry is 0x20 bytes. Returns the entry's address and the table's
 * base address (the original loads the base as a second result). */

#define NEXT_ENTRY_SIZE 0x20

NextEntryAddress next_entry_address(u32 entry_index) {
    NextEntryAddress result;
    result.entry_address = eNextTable + entry_index * NEXT_ENTRY_SIZE;
    result.table_base = A_eNextTable;
    return result;
}

/* getNextEntryAddress_800AAAE(r0 = entry index) -> r0 = entry address, r1 = eNextTable */
Next getNextEntryAddress_800AAAE(void) {
    NextEntryAddress entry = next_entry_address(R0);
    R0 = (u32)(uintptr_t)entry.entry_address;
    R1 = entry.table_base;
    RETURN_TO_CALLER();
}

/* ── battle_stateGotoPhase14_800AABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_stateGotoPhase14_800AABC(u32 battle_result) {
    store_battle_result(battle_result);
}

/* battle_stateGotoPhase14_800AABC: 0800AABC-0800AAD6 THUMB, bn6f asm00_1.s:17853 Sets the battle state
 * to phase 14 and clears its phase/init flags. The original's r5 load and save/restore are dead and
 * omitted; r5 is left as it was. */

enum {
    PHASE14_BATTLE_RESULT = 4, /* battle result stored on entering this phase */
    BATTLE_STATE_PHASE14 = 0x14
};

u32 battle_state_goto_phase14(void) {
    call_setTwoStructs_800A840_battle_stateGotoPhase14_800AABC(PHASE14_BATTLE_RESULT);

    BattleState *state = eToolkit.BattleStatePtr;
    state->PhaseIndex = BATTLE_STATE_PHASE14;
    state->StatePhaseAndInitFlag = 0;
    return (uintptr_t)state;
}

Next battle_stateGotoPhase14_800AABC(void) {
    battle_state_goto_phase14();
    RETURN_TO_CALLER();
}

/* ── battle_endBattleEscaped ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_state_goto_phase14(void);
/* generated wrapper: battle_stateGotoPhase14_800AABC calls its typed function battle_state_goto_phase14 directly (C values, no guest registers) */
static inline void call_battle_stateGotoPhase14_800AABC_battle_endBattleEscaped(void) {
    battle_state_goto_phase14();
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_endBattleEscaped(u32 battle_result) {
    store_battle_result(battle_result);
}

enum {
    ESCAPED_BATTLE_RESULT = 2 /* battle result code recorded when the player escapes */
};

/* battle_endBattleEscaped (0800AAD6): end the battle after the player escapes.
 * Moves the battle state machine to phase 0x14, then records the escape as the battle result. */
void end_battle_escaped(void) {
    call_battle_stateGotoPhase14_800AABC_battle_endBattleEscaped();
    call_setTwoStructs_800A840_battle_endBattleEscaped(ESCAPED_BATTLE_RESULT);
}

/* battle_endBattleEscaped: r10 lr -> r5 (preserved) */
Next battle_endBattleEscaped(void) {
    end_battle_escaped();
    RETURN_TO_CALLER();
}

/* ── battle_setPendingBattleEndAction1_800AAE8 ── */
/* Mark the battle as ending: sets the pending battle-end action to 1 in the
 * current battle state (reached through the toolkit). */
void request_battle_end(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    battle_state->EscapeRequested = 1;
}

/* battle_setPendingBattleEndAction1_800AAE8: no inputs, no outputs, no flags. */
Next battle_setPendingBattleEndAction1_800AAE8(void) {
    request_battle_end();
    RETURN_TO_CALLER();
}

/* ── initNewGame_clearFirstEntryPair_800AAF2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_index_entry_pair(u32 index);
/* generated wrapper: clearIndexEntryPair_800AAFC calls its typed function clear_index_entry_pair directly (C values, no guest registers) */
static inline void call_clearIndexEntryPair_800AAFC(u32 index) {
    clear_index_entry_pair(index);
}

/* Clears the index entry pair 0 (the original passes r0 = 0 and tail-returns). */
void clear_first_index_entry_pair(void) {
    call_clearIndexEntryPair_800AAFC(0);
}

/* initNewGame_clearFirstEntryPair_800AAF2: clears index entry pair 0, then returns to the caller.
 * Original is push {lr}; mov r0, #0; bl; pop {pc}. */
Next initNewGame_clearFirstEntryPair_800AAF2(void) {
    u32 kept_r3 = R3;
    clear_first_index_entry_pair();
    R3 = kept_r3;
    RETURN_TO_CALLER();
}

/* ── clearIndexEntryPair_800AAFC ── */
void word_fill_WordFill(u32 dest, u32 size, u32 value);

/* Each battle-record slot is 0x28 bytes. */
#define INDEX_ENTRY_SIZE 0x28u
/* Fill value for cleared records: all bits set. */
#define FILL_EMPTY 0xFFFFFFFFu

/* Clear both records for one slot: its index entry and its best-times entry.
 * Each record is INDEX_ENTRY_SIZE bytes, filled with 0xFFFFFFFF words. */
void clear_index_entry_pair(u32 index) {
    u32 entry_offset = index * INDEX_ENTRY_SIZE;
    word_fill_WordFill(A_unk_20018C0 + entry_offset, INDEX_ENTRY_SIZE, FILL_EMPTY);
    word_fill_WordFill(A_battleBestTimes + entry_offset, INDEX_ENTRY_SIZE, FILL_EMPTY);
}

/* clearIndexEntryPair_800AAFC(r0 = index) */
Next clearIndexEntryPair_800AAFC(void) {
    u32 saved_r3 = R3;
    clear_index_entry_pair(R0);
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_2000FA0_800AB22 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Size of the battle work area in halfwords (0x1A halfwords = 52 bytes). */
enum { WORK_AREA_HALFWORDS = 0x1A };

/* Clear the battle work area at word_2000FA0 by zero-filling 0x1A halfwords. */
void clear_work_area(void) {
    call_ZeroFillByHalfword(A_word_2000FA0, WORK_AREA_HALFWORDS);
}

/* clearWorkArea_2000FA0_800AB22: no inputs beyond lr, no outputs.
 * The original's push {lr} / pop {pc} is the return, so RETURN_TO_CALLER() handles it. */
Next clearWorkArea_2000FA0_800AB22(void) {
    clear_work_area();
    RETURN_TO_CALLER();
}

/* ── setIndexedTableByte ── */
enum { INDEXED_TABLE_ROW_SIZE = 16 };

/* Write one byte at the given offset and return the row address. */
u32 set_indexed_table_byte(u32 index, u32 offset, u8 value) {
    u8 *row = &byte_203EAE0[index * INDEXED_TABLE_ROW_SIZE];
    row[offset] = value;
    return (uintptr_t)row;
}

/* setIndexedTableByte(r0 = index, r1 = offset, r2 = value) -> r3 = row address */
Next setIndexedTableByte(void) {
    R3 = set_indexed_table_byte(R0, R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── table_GetByte16Row_203EAE0_800AB3A ── */
/* Row stride of the byte table at byte_203EAE0, in bytes. */
#define BYTE_TABLE_ROW_STRIDE 0x10

/* Result of a table lookup: the byte read, and the start address of its row. */

/* Look up one byte in a 16-byte row of byte_203EAE0. */
ByteRowLookup get_byte_in_row(u32 row, u32 index) {
    ByteRowLookup result;
    result.row_address = &byte_203EAE0[row * BYTE_TABLE_ROW_STRIDE];
    result.byte_value = result.row_address[index];
    return result;
}

/* table_GetByte16Row_203EAE0_800AB3A(r0 = row, r1 = index) -> r0 = byte, r3 = row address */
Next table_GetByte16Row_203EAE0_800AB3A(void) {
    ByteRowLookup lookup = get_byte_in_row(R0, R1);
    R0 = lookup.byte_value;
    R3 = (u32)(uintptr_t)lookup.row_address;
    RETURN_TO_CALLER();
}

/* ── tableAddSaturatedByte_800AB46 ── */
/* Table of 16-byte rows at byte_203EAE0. Adds addend to the byte at (row, column), saturating at 0xFF
 * when the signed sum exceeds 0xFF. */
#define TABLE_ROW_STRIDE     0x10
#define TABLE_SATURATE_LIMIT 0xFF

TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend) {
    TableAddResult result;
    u32 row_offset = row * TABLE_ROW_STRIDE;
    u32 entry_index = row_offset + column;
    u32 sum = byte_203EAE0[entry_index] + addend;
    u32 stored = sum;

    /* Signed comparison, as the original's BLE: clamp anything above 0xFF. */
    if ((s32)sum > TABLE_SATURATE_LIMIT) {
        stored = TABLE_SATURATE_LIMIT;
    }

    byte_203EAE0[entry_index] = stored;

    result.row_base = A_byte_203EAE0 + row_offset;
    result.sum = sum;
    return result;
}

/* tableAddSaturatedByte_800AB46(r0 = row, r1 = column, r2 = addend) -> r3 */
Next tableAddSaturatedByte_800AB46(void) {
    TableAddResult result = add_saturated_table_byte(R0, R1, R2);
    R3 = result.row_base;
    RETURN_TO_CALLER();
}

/* ── sub_800AB5C ── */
/*
 * sub_800AB5C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800AB5C-0800AB70 THUMB, bn6f asm00_1.s:18255). Contract: inputs r0 r1 r2 lr; outputs nz c v r0 r3.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800AB5C_typed) */
static Next L_sub_800AB5C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800AB5C: mov r3, #0x10 */
    r3 = 0x10;
    /* 0800AB5E: mul r0, r3 */
    r0 = r0 * r3;
    /* 0800AB60: ldr r3, off_800AC10 // =byte_203EAE0 */
    r3 = A_byte_203EAE0;
    /* 0800AB62: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0800AB64: ldrb r0, [r3,r1] */
    r0 = LD8(r3 + r1);
    /* 0800AB66: sub r0, r0, r2 */
    r0 = SUBS(r0, r2);
    nz = r0;
    /* 0800AB68: bge loc_800AB6C */
    if (COND_GE) {
        goto L_0800AB6C;
    }
    /* 0800AB6A: mov r0, #0 */
    r0 = 0;
    nz = r0;
L_0800AB6C:;
    /* 0800AB6C: strb r0, [r3,r1] */
    ST8(r3 + r1, r0);
    /* 0800AB6E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_800AB5C_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_sub_800AB5C);
    LR = return_address;
    return R0;
}

/*
 * sub_800AB5C(r0 = a0, r1 = a1, r2 = a2) -> r0. The other results its contract lists (nz c v r3) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800AB5C(void) {
    R0 = sub_800AB5C_typed(R0, R1, R2);
    return DONE;
}

/* ── zeroFill_800AB70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_800AB70(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* zeroFill_800AB70: clears the 0x20-byte block at byte_203EAE0 by calling ZeroFillByWord.
 * ZeroFillByWord leaves r2/r3 as it returns them, and the wrapper call keeps them, so the
 * adapter writes no output registers. */
#define ZERO_FILL_BLOCK_ADDR  A_byte_203EAE0
#define ZERO_FILL_BLOCK_BYTES 0x20

void clear_shared_block_800AB70(void) {
    call_ZeroFillByWord_zeroFill_800AB70(ZERO_FILL_BLOCK_ADDR, ZERO_FILL_BLOCK_BYTES);
}

/* zeroFill_800AB70: no inputs used; returns to the caller in lr. */
Next zeroFill_800AB70(void) {
    clear_shared_block_800AB70();
    RETURN_TO_CALLER();
}

/* ── battle_tickTimeLimitCountdown_800AB7C ── */
/* Time-limit countdown, one tick per frame. The timer is a halfword at word_203CA7A
 * and counts in 1/60 s units. It stops while the battle is paused or time is stopped.
 * While at least 60 units remain it counts down. Below that, time is up and the
 * battle-over condition flag is set. The remaining time is then shown in seconds.
 */
enum {
    COUNTDOWN_UNITS_PER_SECOND = 60,
    TIME_TEXT_UPDATE = 0x800 /* battle screen update bit of the time text graphic */
};

BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
BattleOverResult check_battle_over(void);
void send_text_script_gfx(u16 *textBase, u32 textIndex);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);

/* state_or_flags and state_or_magnitude receive the working values that the countdown leaves for its caller;
 * the screen update code called afterwards may replace them. */
static void run_time_limit_countdown(u32 *state_or_flags, u32 *state_or_magnitude) {
    /* The countdown holds while paused or while time is stopped. */
    bool frozen = query_battle_paused().paused != 0 || battle_time_stop_flag() != 0;

    if (!frozen) {
        BattleOverResult check = check_battle_over();
        if (check.result != 0) {
            /* Battle already over: run the time text update, then clear its request. */
            *state_or_magnitude = (uintptr_t)check.battleState;
            run_update_handlers_dispatch_801DACC(TIME_TEXT_UPDATE, false);
            *state_or_flags = flags_clear_bits_eStruct2035280(TIME_TEXT_UPDATE).new_flags;
            return;
        }

        if (word_203CA7A >= COUNTDOWN_UNITS_PER_SECOND) {
            word_203CA7A--;
        } else {
            /* Time is up: set the battle-over condition flag. */
            BattleState *battle_state = eToolkit.BattleStatePtr;
            battle_state->BattleOverConditionFlag = 1;
            *state_or_flags = (uintptr_t)battle_state;
        }
    }

    /* Show the remaining time in seconds. The text graphic base is a fixed ROM label. */
    BiosDivision seconds = bios_divide(word_203CA7A, COUNTDOWN_UNITS_PER_SECOND);
    *state_or_magnitude = seconds.magnitude;
    send_text_script_gfx(TextScript86F0374, seconds.quotient);
}

void tick_time_limit_countdown(void) {
    u32 state_or_flags;
    u32 state_or_magnitude;
    run_time_limit_countdown(&state_or_flags, &state_or_magnitude);
}

Next battle_tickTimeLimitCountdown_800AB7C(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    run_time_limit_countdown(&R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelEffectWithSound_800ABC6 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PANEL_EFFECT_ID = 0x46,
    PANEL_EFFECT_SOUND = 0xA5,
    PANEL_EFFECT_Y_OFFSET = 0x10 << 16, /* 16 pixels, 16.16 fixed point */
    PANEL_EFFECT_HEIGHT = 0x20 << 16    /* 32 pixels, 16.16 fixed point */
};

/* Spawn effect 0x46 over the given panel, tagged with the player's side, and play its sound. */
SpawnedBattleObject spawn_panel_effect_report(u32 panelX, u32 panelY) {
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelX, panelY);
    u32 playerSide = eToolkit.BattleStatePtr->PlayerSide;

    SpawnedBattleObject spawn = spawn_effect_object_0_report(coords.x, coords.y + PANEL_EFFECT_Y_OFFSET,
                                                             PANEL_EFFECT_HEIGHT, (playerSide << 8) | PANEL_EFFECT_ID);

    /* the sound's second parameter only bears on the flags, which no caller reads */
    play_sound_effect(PANEL_EFFECT_SOUND, 0);
    return spawn;
}

/* The same for callers that do not use the report. */
void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY) {
    spawn_panel_effect_report(panelX, panelY);
}

/* battle_spawnPanelEffectWithSound_800ABC6(r0 = panel x, r1 = panel y, r10 = toolkit) */
Next battle_spawnPanelEffectWithSound_800ABC6(void) {
    u32 savedR4 = R4, savedR5 = R5; /* the caller expects them unchanged across the spawn */
    SpawnedBattleObject spawn = spawn_panel_effect_report(R0, R1);
    R1 = spawn.list_head_or_slot_map, R3 = spawn.z_or_pool_end;
    R4 = savedR4, R5 = savedR5;
    R0 = PANEL_EFFECT_SOUND; /* the sound id is what the original leaves as its result */
    RETURN_TO_CALLER();
}

/* ── battle_computeBustingLevelScore_800AC20 ── */
u32 battle_get_chip_use_frame_counter(void);
struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
ByteRowLookup get_byte_in_row(u32 row, u32 index);
PlayerSearch search_player_actor(u32 alliance, u32 version);

/* What makes up the busting level. SCORE_MASK_LINK lists what counts in score kind 2, SCORE_MASK_DEFAULT what counts in
 * the others. The names with COLUMN say which byte of the side's row in the table at 0x203EAE0 is read. */
enum {
    SCORE_BUSTING_TIME = 1 << 0,
    SCORE_COLUMN_3 = 1 << 1,
    SCORE_COLUMN_4 = 1 << 2,
    SCORE_SELECTED_PANELS = 1 << 3,
    SCORE_REMAINING_HP = 1 << 4,
    SCORE_COLUMN_5 = 1 << 5,
    SCORE_MAX_HP_GAP = 1 << 6,
    SCORE_COLUMN_8 = 1 << 7,
    SCORE_COLUMN_11_ZERO = 1 << 8,
    SCORE_MASK_DEFAULT = 0x18F,
    SCORE_MASK_LINK = 0xF1,

    SCORE_KIND_LINK = 2,
    SCORE_PER_SELECTED_PANEL = 2,
    SCORE_MIN = 1,
    SCORE_MAX = 11
};

/* Base score: in which of this kind's three time brackets the battle ended. */
static s32 score_busting_time(u32 kind, u32 *last_value) {
    enum { TIME_LIMITS_PER_KIND = 3, TIME_SCORES_PER_KIND = 4 };
    s32 time = playtime_to_bcd(battle_get_chip_use_frame_counter(), 0, 0).packed;
    const u32 *limits = &off_800ADDC[kind * TIME_LIMITS_PER_KIND];
    u32 bracket = 0;

    while (bracket < TIME_LIMITS_PER_KIND && time > (s32)limits[bracket]) {
        bracket++;
    }
    *last_value = bracket;
    return byte_800AE00[kind * TIME_SCORES_PER_KIND + bracket];
}

/* One byte of the side's row. */
static s32 battle_count(u32 alliance, u32 column) {
    return get_byte_in_row(alliance, column).byte_value;
}

/* 1 point for a count of 0, and one less for each more, down to -3 */
static s32 score_column_3(u32 alliance) {
    enum { COLUMN = 3, WORST_COUNT = 4 };
    s32 count = battle_count(alliance, COLUMN);
    return 1 - (count < WORST_COUNT ? count : WORST_COUNT);
}

static s32 score_column_4(u32 alliance) {
    enum { COLUMN = 4, GOOD_COUNT = 2 };
    return battle_count(alliance, COLUMN) <= GOOD_COUNT ? 1 : 0;
}

/* 0 points below half of the maximum, 1 below three quarters, 2 below the full amount, 3 at full HP */
static s32 score_remaining_hp(u32 alliance, u32 *last_value) {
    enum { SCORE_THREE_QUARTERS = 2, SCORE_FULL_HP = 3 };
    PlayerSearch search = search_player_actor(alliance, *last_value);
    const BattleObject *player = search.found.actor;

    *last_value = search.version;
    if (player == NULL) {
        return 0;
    }
    s32 hp = player->HP;
    s32 max_hp = player->MaxHP;
    *last_value = hp;

    if (hp < max_hp >> 1) {
        return 0;
    }
    if (hp < (max_hp >> 2) + (max_hp >> 1)) {
        return 1;
    }
    return hp < max_hp ? SCORE_THREE_QUARTERS : SCORE_FULL_HP;
}

/* Costs 1 point for a count of 1, then 2 for each more, up to 4 */
static s32 score_column_5(u32 alliance) {
    enum { COLUMN = 5, WORST_COUNT = 3, POINTS_EACH = 2 };
    s32 count = battle_count(alliance, COLUMN);

    if (count <= 1) {
        return -count;
    }
    return ((count < WORST_COUNT ? count : WORST_COUNT) - 1) * -POINTS_EACH;
}

/* One point for each 100 HP that the opponent's maximum is higher, or the other way round: above 1 only even
 * numbers, up to 4 */
static s32 score_max_hp_gap(u32 alliance, u32 *last_value) {
    enum { HP_PER_POINT = 100, MOST_POINTS = 4 };
    PlayerSearch own = search_player_actor(alliance, *last_value);

    *last_value = own.version;
    if (own.found.actor == NULL) {
        return 0;
    }
    PlayerSearch opponent = search_player_actor(alliance ^ 1, own.version);
    *last_value = opponent.version;
    if (opponent.found.actor == NULL) {
        return 0;
    }

    s32 gap = opponent.found.actor->MaxHP - own.found.actor->MaxHP;
    s32 points = bios_divide(gap < 0 ? -gap : gap, HP_PER_POINT).quotient;
    if (points > 1) {
        points &= ~1;
    }
    if (points > MOST_POINTS) {
        points = MOST_POINTS;
    }
    return gap < 0 ? -points : points;
}

static s32 score_column_8(u32 alliance) {
    enum { COLUMN = 8, MOST_POINTS = 3 };
    s32 count = battle_count(alliance, COLUMN);
    return count < MOST_POINTS ? count : MOST_POINTS;
}

static s32 score_column_11(u32 alliance) {
    enum { COLUMN = 11 };
    return battle_count(alliance, COLUMN) == 0 ? 1 : 0;
}

/* The busting level of a battle, 1 to 11 (11 is S). The second value is the last number that the score looked at. */
BattleScoreResult compute_battle_score(u32 kind, u32 alliance) {
    u32 factors = kind == SCORE_KIND_LINK ? SCORE_MASK_LINK : SCORE_MASK_DEFAULT;
    BattleScoreResult result = {0, factors};
    s32 score = 0;

    if (factors & SCORE_BUSTING_TIME) {
        score = score_busting_time(kind, &result.last_score_factor_value);
    }
    if (factors & SCORE_COLUMN_3) {
        score += score_column_3(alliance);
    }
    if (factors & SCORE_COLUMN_4) {
        score += score_column_4(alliance);
    }
    if (factors & SCORE_SELECTED_PANELS) {
        score += (eToolkit.BattleStatePtr->PanelSelectedCount - 1) * SCORE_PER_SELECTED_PANEL;
    }
    if (factors & SCORE_REMAINING_HP) {
        score += score_remaining_hp(alliance, &result.last_score_factor_value);
    }
    if (factors & SCORE_COLUMN_5) {
        score += score_column_5(alliance);
    }
    if (factors & SCORE_MAX_HP_GAP) {
        score += score_max_hp_gap(alliance, &result.last_score_factor_value);
    }
    if (factors & SCORE_COLUMN_8) {
        score += score_column_8(alliance);
    }
    if (factors & SCORE_COLUMN_11_ZERO) {
        score += score_column_11(alliance);
    }

    if (score < SCORE_MIN) {
        score = SCORE_MIN;
    } else if (score > SCORE_MAX) {
        score = SCORE_MAX;
    }
    result.score = score;
    return result;
}

/* battle_computeBustingLevelScore_800AC20(r0 = score kind, r1 = alliance) -> r0 = score 1..11 */
Next battle_computeBustingLevelScore_800AC20(void) {
    BattleScoreResult result = compute_battle_score(R0, R1);
    R0 = result.score;
    R2 = result.last_score_factor_value;
    RETURN_TO_CALLER();
}

/* ── battle_updatePhaseState_800AE0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_updatePhaseState_800AE0C(void) {
    return get_battle_mode();
}

u32 sub_801E228_logic(u32 mode, u32 r4_in);

enum {
    MULTI_DELETE_FIRST_MESSAGE_COUNT = 2, /* smallest multi-delete that gets a message */
    BATTLE_MODE_WITHOUT_MULTI_DELETE_MESSAGE = 6
};

/* Multi-delete message pacing, run once per frame on the battle state: announces
 * a higher multi-delete count once, then counts down its timer and clears the
 * count when the timer has run out. The last three parameters are handed through
 * to the message drawing routine. */
void update_phase_state_battle_updatePhaseState_800AE0C(void) {
    BattleState *state = eToolkit.BattleStatePtr;
    u8 delete_count = state->MultiDeleteCount;
    u8 announced_count = state->PanelSelectedCount;

    /* A count above the one already recorded is new. */
    if (delete_count > announced_count) {
        state->PanelSelectedCount = delete_count;

        if (delete_count >= MULTI_DELETE_FIRST_MESSAGE_COUNT &&
            call_GetBattleMode_battle_updatePhaseState_800AE0C() != BATTLE_MODE_WITHOUT_MULTI_DELETE_MESSAGE) {
            /* Message modes start at 0 for the smallest multi-delete. */
            sub_801E228_logic(delete_count - MULTI_DELETE_FIRST_MESSAGE_COUNT, (uintptr_t)state);
        }
    }

    /* Count down the message timer, or clear the multi-delete count when it has expired. */
    u8 message_timer = state->MultiDeleteTimer;
    if (message_timer != 0) {
        state->MultiDeleteTimer = message_timer - 1;
    } else {
        state->MultiDeleteCount = 0;
    }
}

/* battle_updatePhaseState_800AE0C: r4-r7 preserved */
Next battle_updatePhaseState_800AE0C(void) {
    u32 caller_r4 = R4, caller_r5 = R5, caller_r6 = R6, caller_r7 = R7;
    update_phase_state_battle_updatePhaseState_800AE0C();
    R4 = caller_r4;
    R5 = caller_r5;
    R6 = caller_r6;
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battle_bumpTimerAndReloadSubcount_800AE44 ── */
enum {
    MESSAGE_TIMER_FRAMES = 10 /* value the phase message timer is reloaded with */
};

/* Advance the phase message delay counter (wrapping at 8 bits) and reload the
 * message timer. Returns the battle state pointer. */
u32 bump_message_delay_and_reload_timer(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 delay_counter = battle_state->MultiDeleteCount;

    battle_state->MultiDeleteCount = delay_counter + 1;
    battle_state->MultiDeleteTimer = MESSAGE_TIMER_FRAMES;

    return (uintptr_t)battle_state;
}

/* battle_bumpTimerAndReloadSubcount_800AE44: r10 = toolkit -> r1 = battle state */
Next battle_bumpTimerAndReloadSubcount_800AE44(void) {
    R1 = bump_message_delay_and_reload_timer();
    RETURN_TO_CALLER();
}

/* ── battle_findStateEntryByTagBytes_800AE54 ── */
/* Battle-state entry lookup.
 *
 * The table at A_dword_800AE8C has one 2-byte record per index: a byte offset
 * into the battle-state object pointer list (low byte), then a count of slots
 * to scan (high byte). Each slot holds a pointer to a battle object (or 0).
 * Returns the first object whose panel X and Y bytes match (panel_x, panel_y);
 * otherwise found is 0 and the cursor is past the last slot. Also returns the
 * remaining count and the cursor position.
 */

BattleEntryScan find_battle_entry(u32 panel_x, u32 panel_y, u32 table_index) {
    BattleEntryScan scan;
    const u16 *record = &dword_800AE8C[table_index];
    /* Both record bytes in one halfword read (little-endian: offset, then count). */
    u32 record_bits = *record;
    /* The record picks which object pointer list of the battle state to scan. */
    BattleObject **slot = (BattleObject **)((u8 *)eToolkit.BattleStatePtr + (record_bits & 0xFF));
    u32 remaining = record_bits >> 8;

    do {
        BattleObject *entry = *slot;
        if (entry != 0 && entry->PanelX == panel_x && entry->PanelY == panel_y) {
            scan.found = entry;
            scan.remaining = remaining;
            scan.cursor = (uintptr_t)slot;
            return scan;
        }
        slot++;
        remaining -= 1;
    } while (remaining != 0);

    scan.found = 0;
    scan.remaining = remaining;
    scan.cursor = (uintptr_t)slot;
    return scan;
}

/* battle_findStateEntryByTagBytes_800AE54: first argument = panel x, second = panel y,
 * third = table index; results: found object, remaining count, cursor. */
Next battle_findStateEntryByTagBytes_800AE54(void) {
    BattleEntryScan scan = find_battle_entry(R0, R1, R2);
    R0 = (u32)(uintptr_t)scan.found;
    RETURN_TO_CALLER();
}

/* ── sprite_queueHpGaugeEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sprite_queueHpGaugeEntry(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
/* generated wrapper: fifo_pushRecord16_8009FF8 calls its typed function fifo_push_record16 directly (C values, no guest registers) */
static inline void call_fifo_pushRecord16_8009FF8(u32 word0, u32 word1, u32 word2, u32 word3) {
    fifo_push_record16(word0, word1, word2, word3);
}

enum {
    HP_GAUGE_SOUND = 0x91,
    HP_GAUGE_SOUND_FRAME_MASK = 0xF, /* the sound plays once every 16 frames */
    HP_GAUGE_BLINK_FRAME_BIT = 8,    /* the tile changes every 8 frames */
    HP_GAUGE_BASE_ATTR2 = 0xD3CA,
    HP_GAUGE_ATTR1_SIZE = 0x4000, /* OAM attribute 1 size bits */
    HP_GAUGE_SCREEN_MARGIN = 0x10,
    HP_GAUGE_X_LIMIT = 0xFF, /* limit for x plus the margin */
    HP_GAUGE_Y_LIMIT = 0xB0  /* limit for y plus the margin */
};

/* Queue the sprite for an HP gauge at screen position (x, y), unless it is off screen.
 * Also plays the gauge's sound once every 16 frames.
 * Returns the two scratch values left over, which differ by exit path: off screen, the
 * shifted coordinate that failed the test and the sound frame mask; otherwise zeros. */
HpGaugeQueueValues queue_hp_gauge(u32 x, u32 y) {

    if ((*eToolkit.CurFramePtr & HP_GAUGE_SOUND_FRAME_MASK) == 0) {
        call_PlaySoundEffect_sprite_queueHpGaugeEntry(HP_GAUGE_SOUND, 0);
    }

    /* Off screen horizontally or vertically (with a 16 pixel margin). */
    u32 shifted_x = x + HP_GAUGE_SCREEN_MARGIN;
    if (shifted_x >= HP_GAUGE_X_LIMIT) {
        return (HpGaugeQueueValues){shifted_x, HP_GAUGE_SOUND_FRAME_MASK};
    }
    u32 shifted_y = y + HP_GAUGE_SCREEN_MARGIN;
    if (shifted_y >= HP_GAUGE_Y_LIMIT) {
        return (HpGaugeQueueValues){shifted_y, HP_GAUGE_SOUND_FRAME_MASK};
    }

    /* The tile alternates every 8 frames: the tile attribute steps by 4. */

    u32 blink = (*eToolkit.CurFramePtr & HP_GAUGE_BLINK_FRAME_BIT) >> 1;
    u32 attr2 = HP_GAUGE_BASE_ATTR2 + blink;
    u32 attr01 = ((x | HP_GAUGE_ATTR1_SIZE) << 16) | y;

    call_fifo_pushRecord16_8009FF8(attr01, attr2, 0, 0);
    return (HpGaugeQueueValues){0, 0};
}

/* sprite_queueHpGaugeEntry(r0 = x, r1 = y, r10 = toolkit); r0 and r1 are preserved */
Next sprite_queueHpGaugeEntry(void) {
    u32 x = R0;
    u32 y = R1;
    HpGaugeQueueValues left = queue_hp_gauge(x, y);
    R0 = x;
    R1 = y;
    R2 = left.shifted_position;
    R3 = left.sound_frame_mask;
    RETURN_TO_CALLER();
}

/* ── handleVariableDamageChip_800AEE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_update_variable_damage_for_side_chip_data *call_getChip8021DA8_handleVariableDamageChip_800AEE8(
    u32 which_chip) {
    return G(Rec_update_variable_damage_for_side_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

ChipEffectResult dispatch_chip_effect(u32 which_chip, u32 alliance, u32 leftover);

enum { CHIP_SELECT_SLOTS = 6, CHIPFLAG_VARIABLE_DAMAGE = 0x80 };

/* One side's chip selection buffer, layout as this function uses it. */
typedef struct {
    u8 current; /* index of the current chip */
    u8 pad_01[1];
    u16 chip_ids[CHIP_SELECT_SLOTS];
    u16 damage[CHIP_SELECT_SLOTS]; /* damage value of each listed chip */
    u8 pad_1A[0x36];
} ChipSelectBuffer;

/* If the side's current chip has variable damage, compute its damage through the
 * chip effect dispatcher and store it in the selection buffer. */
static void update_variable_damage_for_side(u32 side) {
    ChipSelectBuffer *selection = (ChipSelectBuffer *)byte_20349C0 + side;
    u32 index = selection->current;
    u32 chip_id = selection->chip_ids[index];

    Rec_update_variable_damage_for_side_chip_data *chip_data =
        call_getChip8021DA8_handleVariableDamageChip_800AEE8(chip_id);
    if ((chip_data->unk_09 & CHIPFLAG_VARIABLE_DAMAGE) == 0) {
        return;
    }

    /* only the chip's value is used; the dispatcher's scratch value is discarded */
    ChipEffectResult result = dispatch_chip_effect(chip_id, side, 0);
    selection->damage[index] = result.value;
}

/* Refresh the damage of variable-damage chips selected by both sides. */
static void handle_variable_damage_chips(void) {
    update_variable_damage_for_side(0);
    update_variable_damage_for_side(1);
}

/* handleVariableDamageChip_800AEE8(r10 = toolkit) ; r8-r12 are left by the dispatcher,
 * r4-r6 are saved and restored like the original's push/pop. */
Next handleVariableDamageChip_800AEE8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    handle_variable_damage_chips();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_fillCustGauge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

SetCustGaugeResult set_cust_gauge(u32 requested);
u32 add_capped_counter(u32 entryIndex, u32 amount);

enum {
    CUST_GAUGE_FULL = 0x4000,
    CUST_GAUGE_COUNTER_STEP = 0x1555, /* about a third of a full gauge */
    COUNTER_FILL_BATTLE_FLAG = 0x40   /* mask of the battle flag that selects counter filling */
};

/* Fill the Custom Gauge. If the counter-fill battle flag is set, instead add a
 * third of a gauge to the capped counter of the object's alliance.
 * Returns the counter's cap on the counter path, else the mask of the tested flag. */
u32 fill_cust_gauge(BattleObject *battle_object) {
    if (call_battle_testFlag0x40_800A8F8() == 0) {
        set_cust_gauge(CUST_GAUGE_FULL);
        return COUNTER_FILL_BATTLE_FLAG;
    }

    add_capped_counter(battle_object->Alliance, CUST_GAUGE_COUNTER_STEP);
    return CUST_GAUGE_FULL; /* the counter saturates at a full gauge */
}

/* battle_fillCustGauge(battle object in R5) -> R1 */
Next battle_fillCustGauge(void) {
    R1 = fill_cust_gauge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_comparePhaseToCustCharge ── */
enum { STATE4_EVENT_THRESHOLD = 3, CUST_COMPARE_EVENT_THRESHOLD_REACHED = 2 };

/* Compare the battle phase step with the custom gauge charge level.
 * Each state-4 event reduces the allowance between them. */
CustChargeCompare compare_phase_to_cust_charge(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 phase_step = battle_state->RoundsWon;
    u32 cust_charge = battle_state->CustGaugeChargeLevel;
    u32 event_count = battle_state->State4EventCount;
    u32 allowance = STATE4_EVENT_THRESHOLD - event_count;

    CustChargeCompare res;
    res.cust_charge = cust_charge;
    res.event_count = event_count;

    /* The battle phase leads by more than the allowance. */
    u32 phase_limit = cust_charge + allowance;
    if ((s32)phase_step > (s32)phase_limit) {
        res.result = 1;
        res.cmp_lhs = phase_step;
        res.cmp_rhs = phase_limit;
        return res;
    }

    /* The custom gauge leads. Preserve the flags from negating one. */
    u32 charge_limit = phase_step + allowance;
    if ((s32)cust_charge > (s32)charge_limit) {
        res.result = -1;
        res.cmp_lhs = 0;
        res.cmp_rhs = 1;
        return res;
    }

    /* Neither leads beyond the allowance. Check the state-4 event count. */
    res.cmp_lhs = event_count;
    res.cmp_rhs = STATE4_EVENT_THRESHOLD;
    res.result = event_count >= STATE4_EVENT_THRESHOLD ? CUST_COMPARE_EVENT_THRESHOLD_REACHED : 0;
    return res;
}

Next battle_comparePhaseToCustCharge(void) {
    CustChargeCompare res = compare_phase_to_cust_charge();
    R0 = res.result;
    R2 = res.event_count;
    RETURN_TO_CALLER();
}

/* ── battle_bustingLevelCategoryForEffect_800AF84 ── */
u32 get_battle_effects_GetBattleEffects(void);
BattleResultNibbles get_battle_result_nibbles(void);
BattleScoreResult compute_battle_score(u32 kind, u32 alliance);

/* Battle-effect bits, and the score kinds and result nibble this function uses. */
enum {
    EFFECTS_BIT_CATEGORY = 0x1,  /* picks score kind 1 over kind 0 */
    EFFECTS_BIT_SIDE_PATH = 0x8, /* score kind 2, with the side taken from the battle state */
    NIBBLE_PLAYER_SIDE_OK = 1,   /* result nibble that keeps the player side as-is */
    SCORE_KIND_SIDE_PATH = 2
};

/* Pick the busting level score kind and side from the battle effects, then compute the score. */
BattleScoreResult battle_bustingLevelCategoryForEffect(void) {
    u32 effects = get_battle_effects_GetBattleEffects();
    u32 kind;
    u32 side;

    if (effects & EFFECTS_BIT_SIDE_PATH) {
        u32 result_nibble = get_battle_result_nibbles().low;
        side = eToolkit.BattleStatePtr->PlayerSide;
        if (result_nibble != NIBBLE_PLAYER_SIDE_OK) {
            side ^= 1;
        }
        kind = SCORE_KIND_SIDE_PATH;
    } else {
        kind = (effects & EFFECTS_BIT_CATEGORY) ? 1 : 0;
        side = 0;
    }
    return compute_battle_score(kind, side);
}

/* battle_bustingLevelCategoryForEffect_800AF84: busting level score results out */
Next battle_bustingLevelCategoryForEffect_800AF84(void) {
    BattleScoreResult res = battle_bustingLevelCategoryForEffect();
    R0 = res.score;
    R2 = res.last_score_factor_value;
    RETURN_TO_CALLER();
}

/* ── battle_canUseChip_800AFBA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_canUseChip_800AFBA(void) {
    return get_battle_effects_GetBattleEffects();
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline u32 call_TestBattleFlag_0x40_battle_canUseChip_800AFBA(void) {
    return test_battle_flag_mask(0x40u).masked;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_can_use_chip_chip_data *call_getChip8021DA8_battle_canUseChip_800AFBA(u32 which_chip) {
    return G(Rec_can_use_chip_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_canUseChip_800AFBA(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

PackByteCheck check_pack_byte(u32 index);
typedef struct {
    bool z;
    bool n;
} call_encryption_testPack_8006e84_result;
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline call_encryption_testPack_8006e84_result call_encryption_testPack_8006e84(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return (call_encryption_testPack_8006e84_result){result.flag_result == 0, (s32)result.flag_result < 0};
}

/* Chip codes (bits 9+) that skip the per-chip stat limit check */
#define CHIP_CODE_SKIP_LIMIT_A                        0x1B
#define CHIP_CODE_SKIP_LIMIT_B                        0x1C
#define CHIP_ID_MASK_battle_canUseChip_800AFBA        0x1FF
#define CHIP_ID_COUNT                                 0x19B /* ids at or above this skip the pack test */
#define BATTLE_EFFECT_BIT_8_battle_canUseChip_800AFBA 0x08
/* a negative pack check result, as far as the N and Z flags can tell */
#define PACK_CHECK_NEGATIVE 0x80000000u

enum {
    CHIP_CLASS_MEGA = 1,
    CHIP_CLASS_GIGA = 2,
    /* navi stat byte of a limited chip class: this offset plus the class */
    NAVI_STAT_CLASS_LIMIT_BASE = 0xA
};

/* Decide whether the chip (id | code << 9) may be used in battle.
 * Zero (Z set): usable. A Mega or Giga chip is reported usable at once when the
 * navi's stat byte for its class is below the class's value in dword_20367E0.
 * Otherwise chips with an id below 0x19B get the result of the pack test. */
u32 can_use_chip(u32 chip) {
    u32 effect_bits = 0;

    if (call_GetBattleEffects_battle_canUseChip_800AFBA() & BATTLE_EFFECT_BIT_8_battle_canUseChip_800AFBA) {
        effect_bits = 1;
    }
    effect_bits |= call_TestBattleFlag_0x40_battle_canUseChip_800AFBA();

    u32 code = chip >> 9;
    u32 chip_id = chip & CHIP_ID_MASK_battle_canUseChip_800AFBA;

    if (code != CHIP_CODE_SKIP_LIMIT_A && code != CHIP_CODE_SKIP_LIMIT_B) {
        Rec_can_use_chip_chip_data *chip_data = call_getChip8021DA8_battle_canUseChip_800AFBA(chip_id);
        u32 chip_class = chip_data->unk_07;
        if (chip_class == CHIP_CLASS_MEGA || chip_class == CHIP_CLASS_GIGA) {
            BattleState *battle_state = eToolkit.BattleStatePtr;
            u32 side = battle_state->PlayerSide;
            u32 stat =
                call_GetBattleNaviStatsByte_battle_canUseChip_800AFBA(side, NAVI_STAT_CLASS_LIMIT_BASE + chip_class);
            u32 limit = dword_20367E0.unk_00[chip_class];
            if ((s32)limit > (s32)stat) {
                return 0;
            }
        }
    }

    if (chip_id >= CHIP_ID_COUNT) {
        return 0;
    }

    call_encryption_testPack_8006e84_result pack = call_encryption_testPack_8006e84(chip_id);
    return pack.z ? 0u : (pack.n ? PACK_CHECK_NEGATIVE : 1u);
}

/* battle_canUseChip_800AFBA(r0 = chip, r10 = toolkit) -> Z set if usable; r1-r7 preserved */
Next battle_canUseChip_800AFBA(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r6 = R6; /* original pushes/pops r1-r7 */
    u32 result = can_use_chip(R0);
    R1 = saved_r1;
    R2 = saved_r2;
    R6 = saved_r6;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── tooManyGigasMegasAntiCheatHappensHere_800B022 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_tooManyGigasMegasAntiCheatHappensHere_800B022(void) {
    return get_battle_effects_GetBattleEffects();
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline u32 call_TestBattleFlag_0x40_tooManyGigasMegasAntiCheatHappensHere_800B022(void) {
    return test_battle_flag_mask(0x40u).masked;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_check_battle_chip_chipData *call_getChip8021DA8_tooManyGigasMegasAntiCheatHappensHere_800B022(
    u32 which_chip) {
    return G(Rec_check_battle_chip_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_tooManyGigasMegasAntiCheatHappensHere_800B022(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

u32 validate_chip_code(u32 chipIndex, u32 code);
typedef struct {
    bool z;
    bool n;
} call_validateChipCode_8006EE8_result;
/* generated wrapper: validateChipCode_8006EE8 calls its typed function validate_chip_code directly (C values, no guest registers) */
static inline call_validateChipCode_8006EE8_result call_validateChipCode_8006EE8(u32 chipIndex, u32 code) {
    u32 result = validate_chip_code(chipIndex, code);
    return (call_validateChipCode_8006EE8_result){result == 0, (s32)result < 0};
}

enum {
    PACKED_CHIP_ID_MASK = 0x1FF,    /* low bits of a packed chip: chip ID */
    PACKED_CHIP_CODE_SHIFT = 9,     /* the chip code sits above the ID */
    CHIP_CODE_UNLIMITED_ANY = 0x1B, /* skips the class limit, validated as any code */
    CHIP_CODE_UNLIMITED = 0x1C,     /* skips the class limit */
    FIRST_ANY_CODE_CHIP_ID = 0x19B, /* chips from this ID on are validated as any code */
    VALIDATE_ANY_CODE = 0xFF,
    CHIP_CLASS_MEGA_tooManyGigasMegasAntiCheatHappensHere_800B022 = 1,
    CHIP_CLASS_GIGA_tooManyGigasMegasAntiCheatHappensHere_800B022 = 2
};

/* Anti-cheat check of a battle chip: enforces the Mega/Giga chip limits and
 * validates the chip code. Returns 0 if the chip passes, nonzero if not. */
s32 check_battle_chip(u32 packedChip) {
    u32 chipId = packedChip & PACKED_CHIP_ID_MASK;
    u32 code = packedChip >> PACKED_CHIP_CODE_SHIFT;

    /* Both are queried, but neither result affects the check. */
    call_GetBattleEffects_tooManyGigasMegasAntiCheatHappensHere_800B022();
    call_TestBattleFlag_0x40_tooManyGigasMegasAntiCheatHappensHere_800B022();

    /* Special codes bypass the Mega and Giga chip limits. */
    if (code != CHIP_CODE_UNLIMITED_ANY && code != CHIP_CODE_UNLIMITED) {
        Rec_check_battle_chip_chipData *chipData =
            call_getChip8021DA8_tooManyGigasMegasAntiCheatHappensHere_800B022(chipId);
        u8 chipClass = chipData->unk_07;

        if (chipClass == CHIP_CLASS_MEGA_tooManyGigasMegasAntiCheatHappensHere_800B022 ||
            chipClass == CHIP_CLASS_GIGA_tooManyGigasMegasAntiCheatHappensHere_800B022) {
            BattleState *battleState = eToolkit.BattleStatePtr;
            u8 playerSide = battleState->PlayerSide;
            /* The Giga chip limit is the stat right after the Mega chip limit. */
            u32 limitStat = offsetof(NaviStats, MegaChipLimit) +
                            (chipClass - CHIP_CLASS_MEGA_tooManyGigasMegasAntiCheatHappensHere_800B022);
            u32 limit =
                call_GetBattleNaviStatsByte_tooManyGigasMegasAntiCheatHappensHere_800B022(playerSide, limitStat);
            u8 count = dword_20367E0.unk_00[chipClass];

            /* Reject chips that exceed the player's class limit. */
            if (count > (s32)limit) {
                return -1;
            }
        }
    }

    if (code == CHIP_CODE_UNLIMITED_ANY || chipId >= FIRST_ANY_CODE_CHIP_ID) {
        code = VALIDATE_ANY_CODE;
    }

    call_validateChipCode_8006EE8_result check = call_validateChipCode_8006EE8(chipId, code);

    return check.z ? 0 : check.n ? -1 : 1;
}

Next tooManyGigasMegasAntiCheatHappensHere_800B022(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved6 = R6;
    s32 result = check_battle_chip(R0);
    R1 = saved1, R2 = saved2, R3 = saved3, R6 = saved6;
    SET_FLAGS_NZ((u32)result);
    RETURN_TO_CALLER();
}

/* ── someChipHandValidationHappensHere_800B090 ── */
/* someChipHandValidationHappensHere_800B090 -- battle-start hand sanity check.
 *
 * Unless battle flag 0x40 is set, the hand entry selected by the hand's
 * leading byte is inspected and overwritten with the placeholder chip id
 * 0x185 when it is unusable: an empty slot (0xFFFF) is left alone, a chip
 * whose code is rejected by validateChipCode_8006EE8 is blanked, and element
 * chips (elemIdx 1/2) go through a stat-table check in which the original
 * overwrites the fetched stat byte with the hand address before comparing,
 * so the table byte is really compared against the hand pointer.
 *
 * The three values the caller passes in are handed back unchanged. */

enum {
    PLACEHOLDER_CHIP_ID = 0x185,    /* written over an unusable entry */
    EMPTY_CHIP_SLOT = 0xFFFF,       /* hand entry holding no chip */
    ANY_CHIP_CODE = 0xFF,           /* code argument of the chip code check */
    STAT_CHECKED_ELEMENT_FIRST = 1, /* elemIdx values that get the stat-table check */
    STAT_CHECKED_ELEMENT_LAST = 2,
    ELEMENT_STAT_BASE_OFFSET = 0xA /* NaviStats byte read is this plus elemIdx */
};

/* layout as this function uses it: the selected entry's index, then the chip ids */
typedef struct {
    u8 SelectedIndex;
    u8 pad_01[1];
    u16 Chips[];
} BattleHandRecord;

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_test_battle_flag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked != 0;
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline void *call_get_battle_hand_addr(u32 naviId) {
    return get_battle_hand_addr_getBattleHandAddr_8010018(naviId).entry_address;
}

u32 validate_chip_code(u32 chipIndex, u32 code);
/* generated wrapper: validateChipCode_8006EE8 calls its typed function validate_chip_code directly (C values, no guest registers) */
static inline bool call_chip_code_rejected(u32 chipId, u32 codeArg) {
    u32 result = validate_chip_code(chipId, codeArg);
    return !(result == 0);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_get_chip_data_addr_result *call_get_chip_data_addr(u32 chipId) {
    return G(Rec_get_chip_data_addr_result, chip_data_ptr_getChip8021DA8(chipId).addr);
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_get_battle_navi_stats_byte(u32 naviId, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(naviId, offset);
}

/* Inspect the hand slot the hand's leading byte points at; blank it with the
 * placeholder chip when it fails validation. */
CallerRegs_someChipHandValidationHappensHere_800B090 validate_hand_chip(u32 firstKept, u32 secondKept, u32 thirdKept) {
    if (call_test_battle_flag_0x40()) {
        return (CallerRegs_someChipHandValidationHappensHere_800B090){firstKept, secondKept,
                                                                      thirdKept}; /* flag 0x40: hand untouched */
    }

    BattleState *battleState = eToolkit.BattleStatePtr;
    u32 naviId = battleState->PlayerSide;

    /* the hand's leading byte selects the entry under scrutiny */
    BattleHandRecord *hand = call_get_battle_hand_addr(naviId);
    u32 slotIndex = hand->SelectedIndex;
    u16 *entry = &hand->Chips[slotIndex];
    u32 chipId = *entry;

    if (chipId == EMPTY_CHIP_SLOT) { /* empty slot: nothing to check */
        return (CallerRegs_someChipHandValidationHappensHere_800B090){firstKept, secondKept, thirdKept};
    }

    if (call_chip_code_rejected(chipId, ANY_CHIP_CODE)) {
        *entry = PLACEHOLDER_CHIP_ID; /* bad code: blank the entry */
        return (CallerRegs_someChipHandValidationHappensHere_800B090){firstKept, secondKept, thirdKept};
    }

    u32 elemIdx = call_get_chip_data_addr(chipId)->unk_07; /* ChipData.elemIdx */
    if (elemIdx == STAT_CHECKED_ELEMENT_FIRST || elemIdx == STAT_CHECKED_ELEMENT_LAST) {
        /* The stat byte fetched here is immediately overwritten by the hand
         * address in the original, so the comparison below is against the
         * hand pointer, exactly as the game does it. */
        (void)call_get_battle_navi_stats_byte(naviId, ELEMENT_STAT_BASE_OFFSET + elemIdx);
        u32 tableByte = dword_20367E0.unk_00[elemIdx];
        if ((s32)tableByte >= (s32)(uintptr_t)hand) {
            *entry = PLACEHOLDER_CHIP_ID;
        }
    }

    return (CallerRegs_someChipHandValidationHappensHere_800B090){firstKept, secondKept, thirdKept};
}

/* someChipHandValidationHappensHere_800B090
 * inputs: r0-r10, lr -- only r10 is read as data; r8/r9 feed TestBattleFlag_0x40
 * outputs: r0-r9 left exactly as they arrived (the original push/pops them) */
Next someChipHandValidationHappensHere_800B090(void) {
    CallerRegs_someChipHandValidationHappensHere_800B090 keep = validate_hand_chip(R0, R1, R2);
    R0 = keep.r0;
    R1 = keep.r1;
    R2 = keep.r2;
    RETURN_TO_CALLER();
}

/* ── encryption_applyPackList_800B110 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70(u32 index) {
    encryption_apply_pack_byte(index);
}

/* Apply each encryption pack in the zero-terminated halfword list at word_800B128.
 * Each entry is a pack index; the list ends at the first 0 entry. */
void encryption_applyPackList(void) {
    const u16 *entry = word_800B128;

    for (;;) {
        u16 pack_index = *entry;
        if (pack_index == 0) {
            break;
        }
        call_encryption_applyPack_8006e70(pack_index);
        entry += 1;
    }
}

/* encryption_applyPackList_800B110: no arguments or results; r10 and lr pass through. */
Next encryption_applyPackList_800B110(void) {
    encryption_applyPackList();
    RETURN_TO_CALLER();
}
