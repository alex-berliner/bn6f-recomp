/*
 * asm00_1.c: readable functions of bn6f asm00_1.s, up to 0x08005C04, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── clearBattleObjectLinkedLists_800318C ── */
/* Reset the battle object linked lists. The unk list head is cleared. The main
 * list becomes an empty ring: its head points forward to the sentinel, and the
 * sentinel points back to the head. Each node's link is its LinkedList_Next field. */
void clear_battle_object_linked_lists(void) {

    eUnkBattleObjectLinkedList.Prev = NULL;                                          /* unk list: empty */
    eBattleObjectsLinkedListStart.Prev = NULL;                                              /* head: no previous node */
    eBattleObjectsLinkedListStart.Next = &eBattleObjectsLinkedListSentinel;  /* head -> sentinel */
    eBattleObjectsLinkedListSentinel.Prev = &eBattleObjectsLinkedListStart;                                       /* sentinel -> head */
    ST32(A_eBattleObjectsLinkedListSentinel + oBattleObject_LinkedList_Next, 0);               /* sentinel: no next node */
}

/* clearBattleObjectLinkedLists_800318C() -> () */
Next clearBattleObjectLinkedLists_800318C(void) {
    clear_battle_object_linked_lists();
    RETURN_TO_CALLER();
}

/* ── RunBattleObjectLogic ── */
/* The battle-paused gate and the time-stop gate select which objects continue updating.
 * PAUSE_UPDATE (0x4) is predefined. The disassembly's `tst r4, #0x10` while in time-stop is the
 * "update while time is stopped" flag. */
#define OBJECT_FLAG_UPDATE_WHILE_TIME_STOPPED 0x10

/* register form: object_Clear3RAMBytes_800371A is a leaf defined elsewhere with no typed C
 * interface yet. It is called once per frame to reset the per-frame object scratch area. */
static void clear_object_scratch_bytes(void) {
    GUEST_CALL(object_Clear3RAMBytes_800371A);
}

/* register form: battle_isTimeStop has no typed C interface yet; it returns its answer in Z
 * (Z set = time is flowing). */
static bool battle_is_time_stopped(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG();
}

/* register form: object_800372A has no typed C interface yet; it takes the object core in r5.
 * r5 is saved and restored because the original keeps the caller's r5 across its call. */
static void run_object_post_update(u32 objectCore) {
    u32 savedR5 = R5;
    R5 = objectCore;
    GUEST_CALL(object_800372A);
    R5 = savedR5;
}

/* register form: the per-object update routine is reached at run time via a 2-level
 * jumptable in ROM, so there is no fixed symbol for GUEST_CALL. The original does
 * `push {r7}; mov lr, pc; bx r0; pop {r7}`. The pushed r7 must be live again on return,
 * and r4..r7 / LR must be preserved across the call exactly as the original's push/pop
 * does, so the adapter sets LR to the return site and the dispatch returns to it. */
static void call_object_update_routine(u32 updateRoutine, u32 indexTimes4,
                                       u8 flags, u32 objectCore,
                                       u32 gameState, u32 node) {
    u32 savedR0 = R0, savedR1 = R1;
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 savedLR = LR;

    R0 = updateRoutine;
    R1 = indexTimes4;
    R4 = flags;
    R5 = objectCore;
    R6 = gameState;
    R7 = node;
    /* dispatch returns through LR; setting it to the address of the original `pop {r7}` makes
     * the guest pop r7 back off the stack, exactly matching the disassembly. */
    LR = 0x08003200 | 1u;
    /* handlers see the flags of `lsl r1, r1, #2`: N/Z from index*4, C and V clear */
    SET_FLAGS_ADD(indexTimes4, 0);
    GUEST_CALL_ADDR(updateRoutine);

    R0 = savedR0; R1 = savedR1;
    R4 = savedR4; R5 = savedR5; R6 = savedR6; R7 = savedR7;
    LR = savedLR;
}

/* Run one frame of battle object logic. For each node of eBattleObjectsLinkedListStart walk the
 * inner linked list until the sentinel. For every non-sentinel node call the routine chosen by
 * its type and index through the per-type jumptable, then call object_800372A on it. While
 * the battle is paused (menu open) only objects flagged PAUSE_UPDATE keep updating; while
 * time is stopped only objects flagged UPDATE_WHILE_TIME_STOPPED do. The original zeroes a
 * never-read stack slot each frame, which is omitted. */
void run_battle_object_logic(Toolkit *toolkit) {
    clear_object_scratch_bytes();

    BattleObject *node = G(BattleObject, LD32(A_eBattleObjectsLinkedListStart + oBattleObject_LinkedList_Next));
    for (;;) {
        if (node == A_eBattleObjectsLinkedListSentinel_Prev)
            break;

        eUnkBattleObjectLinkedList.Prev = G(BattleObjectsLinkedListSentinel, (uintptr_t)node);

        BattleObject *objectCore = G(BattleObject, (uintptr_t)node + 0x10); /* the object's own fields start 0x10 into the node */
        u8 flags = objectCore->Flags;
        GameState *gameState = toolkit->GameStatePtr;
        bool paused = gameState->BattlePaused != 0;

        /* while paused, only PAUSE_UPDATE objects run; outside pause, all objects are candidates */
        bool shouldRun = !paused || (flags & OBJECT_FLAG_PAUSE_UPDATE) != 0;

        /* while time is stopped, only objects flagged UPDATE_WHILE_TIME_STOPPED run */
        if (shouldRun) {
            bool timeStopped = battle_is_time_stopped();
            if (!timeStopped || (flags & OBJECT_FLAG_UPDATE_WHILE_TIME_STOPPED) != 0) {
                /* dispatch: outer index is the low 4 bits of Type, inner index is Index */
                u8 type = objectCore->Type & 0xF;
                u32 *typeJumptable = G(u32, LD32(A_RunBattleObjectLogic_BattleObjectFunctionJumptableTable + (u32)type * 4));
                u32 index = objectCore->Index;
                u32 updateRoutine = typeJumptable[index];
                /* the original uses index*4 in the second LDR, and reads index directly with
                 * LSL #2; reusing index*4 here keeps the dispatch identical */
                call_object_update_routine(updateRoutine, index * 4,
                                           flags, (uintptr_t)objectCore, (uintptr_t)gameState, (uintptr_t)node);
            }
        }

        run_object_post_update((uintptr_t)objectCore);

        /* advance the walk: read the current node's `next` again, matching the original's
         * `ldr r7, [r7, #oBattleObject_LinkedList_Next]` at the top of the loop body */
        node = G(BattleObject, LD32((uintptr_t)node + oBattleObject_LinkedList_Next));
    }

    eUnkBattleObjectLinkedList.Prev = NULL;
}

/* RunBattleObjectLogic() -> () */
Next RunBattleObjectLogic(void) {
    run_battle_object_logic(G(Toolkit, R10)); /* r10 = toolkit pointer on entry */
    RETURN_TO_CALLER();
}

/* ── SpawnBattleObjectCommon ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_ZeroFillByWord_result_SpawnBattleObjectCommon;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_SpawnBattleObjectCommon call_ZeroFillByWord_SpawnBattleObjectCommon(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_SpawnBattleObjectCommon){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Descriptor field offsets within the 16-byte type entry at dword_80032D0 */
#define DESC_ACTIVE_BITFIELD   0x00
#define DESC_LINKED_LIST       0x04
#define DESC_LINKED_LIST_END   0x08
#define DESC_OBJECT_SIZE       0x0c
#define DESC_USER_SIZE         0x0d
#define DESC_UNK_0E            0x0e

typedef struct {
    u32 r0, r1, r2, r3, r5;
    u32 cmp_a, cmp_b;
} SpawnResult;

/* Encode an (c, v) pair into operands for SET_FLAGS_CMP so that the resulting
 * CMP produces the same carry and overflow flags. */
static void encode_cv_for_cmp(bool c, bool v, u32 *a, u32 *b) {
    if (c && !v)        { *a = 1;          *b = 0; }
    else if (!c && !v)  { *a = 0;          *b = 1; }
    else if (c && v)    { *a = 0x80000000u; *b = 1; }
    else                { *a = 1;          *b = 0x80000000u; }
}

static SpawnResult spawn_battle_object(u32 obj_type, Rec_spawn_battle_object_ctx_stack *ctx_stack) {
    SpawnResult res;

    u32 type = obj_type & 0xF;
    const Rec_dword_80032D0 *desc = &dword_80032D0[type];

    u32 active_addr = desc->unk_00;
    BattleObject *linked_list = desc->unk_04;
    u32 pool_end    = desc->unk_08;
    u32 stride      = desc->unk_0C;
    u32 user_size   = desc->unk_0D;
    u32 unk_0e      = desc->unk_0E;

    u32 mask   = 1u << 31;
    u32 bits   = LD32(active_addr);
    u32 cursor = (u32)(uintptr_t)linked_list;

    /* Scan the active-object bitfield from MSB to LSB for a free slot. */
    while (bits & mask) {
        mask >>= 1;
        cursor += stride;
        if (cursor < pool_end)
            continue;
        /* Pool exhausted – return NULL object. */
        res.r0 = type << 4;
        res.r1 = active_addr;
        res.r2 = mask;
        res.r3 = pool_end;
        res.r5 = 0;
        /* CMP cursor, pool_end at exit: cursor >= pool_end unsigned (GBA
         * addresses < 0x08000000), so C=1, V=0. */
        encode_cv_for_cmp(true, false, &res.cmp_a, &res.cmp_b);
        return res;
    }

    /* Mark the slot active and advance past the 16-byte linked-list header. */
    bits |= mask;
    ST32(active_addr, bits);
    cursor += 0x10;   /* object pointer (r5 in the original) */

    /* Zero the user data fields (skip the first word: linked-list pointer). */
    call_ZeroFillByWord_result_SpawnBattleObjectCommon zfw = call_ZeroFillByWord_SpawnBattleObjectCommon(cursor + 4, user_size);
    encode_cv_for_cmp(zfw.c, zfw.v, &res.cmp_a, &res.cmp_b);

    /* Write the default sub-type byte at the start of the object. */
    ST8(cursor, unk_0e);

    /* Copy the 5-word init record from the caller's stack frame. */
    u32 init0 = ctx_stack->unk_00;
    u32 init1 = ctx_stack->unk_04;
    u32 init2 = ctx_stack->unk_08;
    u32 init3 = ctx_stack->unk_0C;
    u32 init4 = ctx_stack->unk_10;

    G(BattleObject, cursor)->Index = init0;
    G(BattleObject, cursor)->XCoord = init1;
    G(BattleObject, cursor)->YCoord = init2;
    G(BattleObject, cursor)->ZCoord = init3;
    G(BattleObject, cursor)->Params = init4;

    res.r0 = init0;
    res.r1 = init1;
    res.r2 = init2;
    res.r3 = init3;
    res.r5 = cursor;
    return res;
}

Next SpawnBattleObjectCommon(void) {
    SpawnResult res = spawn_battle_object(R0, G(Rec_spawn_battle_object_ctx_stack, R1));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── object_spawnType1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch0, scratch1, scratch2, scratch3, scratch4, object, scratch6; bool c, v; } call_SpawnBattleObjectCommon_result_object_spawnType1;
/* register form: generated wrapper: SpawnBattleObjectCommon has no typed C interface yet */
static inline call_SpawnBattleObjectCommon_result_object_spawnType1 call_SpawnBattleObjectCommon_object_spawnType1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SpawnBattleObjectCommon);
    return (call_SpawnBattleObjectCommon_result_object_spawnType1){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 scratch0, scratch1, scratch2; bool z, n, c, v; } call_object_attachToEUnkBattleObjectLinkedList_8003400_result;
/* register form: generated wrapper: object_attachToEUnkBattleObjectLinkedList_8003400 has no typed C interface yet */
static inline call_object_attachToEUnkBattleObjectLinkedList_8003400_result call_object_attachToEUnkBattleObjectLinkedList_8003400(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_attachToEUnkBattleObjectLinkedList_8003400);
    return (call_object_attachToEUnkBattleObjectLinkedList_8003400_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operand values used to rebuild a flag state. */
#define SIGN_BIT         0x80000000u
#define ALL_BITS_SET     0xFFFFFFFFu
#define LARGEST_POSITIVE 0x7FFFFFFFu

/* Word slots of the record that SpawnBattleObjectCommon initialises the object header from. */
enum {
    SPAWN_ARG_OBJECT_INDEX,
    SPAWN_ARG_X,
    SPAWN_ARG_Y,
    SPAWN_ARG_Z,
    SPAWN_ARG_PARAMS
};

/* Operands that reproduce a given N/Z/C/V state. An ADDS of add_lhs and add_rhs sets C and V;
 * a MOVS-style result of zn_value then sets N and Z and leaves C and V alone. */
typedef struct {
    u32 add_lhs;
    u32 add_rhs;
    u32 zn_value;
} spawn_flag_operands;

static spawn_flag_operands operands_for_flags(bool zero, bool negative, bool carry, bool overflow) {
    spawn_flag_operands ops;

    /* Addends whose sum has exactly this carry and overflow. */
    if (carry && overflow) {
        ops.add_lhs = SIGN_BIT;
        ops.add_rhs = SIGN_BIT;
    } else if (carry) {
        ops.add_lhs = ALL_BITS_SET;
        ops.add_rhs = 1;
    } else if (overflow) {
        ops.add_lhs = LARGEST_POSITIVE;
        ops.add_rhs = 1;
    } else {
        ops.add_lhs = 0;
        ops.add_rhs = 0;
    }

    /* A result value with this zero and negative state. */
    if (zero)
        ops.zn_value = 0;
    else if (negative)
        ops.zn_value = SIGN_BIT;
    else
        ops.zn_value = 1;

    return ops;
}

/* Fills the five-word spawn record, spawns a type 1 battle object from it, and attaches
 * the object to the linked list if one came back. spawn_args_addr is the guest address of
 * spawn_args. Returns the flag state the original leaves behind. */
static spawn_flag_operands spawn_object_type1_body(u32 obj_idx, u32 x, u32 y, u32 z_pos,
                                                   u32 params, u32 *spawn_args,
                                                   u32 spawn_args_addr) {
    spawn_args[SPAWN_ARG_OBJECT_INDEX] = obj_idx;
    spawn_args[SPAWN_ARG_X] = x;
    spawn_args[SPAWN_ARG_Y] = y;
    spawn_args[SPAWN_ARG_Z] = z_pos;
    spawn_args[SPAWN_ARG_PARAMS] = params;

    call_SpawnBattleObjectCommon_result_object_spawnType1 spawned =
        call_SpawnBattleObjectCommon_object_spawnType1(1, spawn_args_addr);

    /* Pool full: the null test leaves Z set and N clear; C and V are still those of the spawn. */
    if (spawned.object == 0)
        return operands_for_flags(true, false, spawned.c, spawned.v);

    call_object_attachToEUnkBattleObjectLinkedList_8003400_result attached =
        call_object_attachToEUnkBattleObjectLinkedList_8003400(spawned.object);
    return operands_for_flags(attached.z, attached.n, attached.c, attached.v);
}

/* object_spawnType1 (0x08003320): the original's saving of registers on the stack is not
 * reproduced. The argument block sits 0x1C below the entry SP, which is where the original
 * builds it. */
Next object_spawnType1(void) {
    /* register form: the callee reads its argument block through r1, so the block must sit at
     * a real guest address. SP is moved down to it for the call and restored afterwards. */
    SP -= 0x1C;
    spawn_flag_operands ops = spawn_object_type1_body(R0, R1, R2, R3, R4, G(u32, SP), SP);
    SP += 0x1C;
    SET_FLAGS_ADD(ops.add_lhs, ops.add_rhs);
    SET_FLAGS_NZ(ops.zn_value);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1AndLink_800333C ── */
/*
 * battleObject_spawnType1AndLink_800333C: Proposed name: battleObject_spawnType1AndLink_800333C. Spawns a type
 * 1 battle object from a 5-word stack record and, if the spawn returns a non-null object, appends it to the
 * battle object linked list.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800333C-08003358 THUMB, bn6f asm00_1.s:337). Contract: inputs r0 r1 r2 r3 r4 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_spawnType1AndLink_800333C_typed) */
static Next L_battleObject_spawnType1AndLink_800333C(void) {
#define SAVE do { R0 = r0; R1 = r1; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 0800333C: push {r7,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r7);
      ST32(a + 4, lr);
    }
    /* 0800333E: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 08003340: mov r7, sp */
    r7 = SP;
    /* 08003342: stmia r7!, {r0-r4} */
    { u32 a = r7;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      r7 = a + 20;
    }
    /* 08003344: mov r0, #1 */
    r0 = 1;
    /* 08003346: mov r1, sp */
    r1 = SP;
    /* 08003348: bl SpawnBattleObjectCommon // (obj_type: u8, ctx_stack: * ()) -> * BattleObject $r5 */
    { R0 = r0; R1 = r1; R7 = r7; SYNC_SNAP(R4) LR = (u32)0x800334C | 1u; CALL_LEAF(SpawnBattleObjectCommon, 0x800334C); SYNC_CHECK(0x800334C, R4); r3 = R3; r5 = R5; lr = LR; RET_ASSERT(0x800334C); }
    /* 0800334C: tst r5, r5 */
    if ((r5 & r5) == 0) goto L_08003354;
    /* 0800334E: beq loc_8003354 */
    /* 08003350: bl UpdateBattleObjectLinkedList */
    {  SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x8003354 | 1u; CALL_LEAF(UpdateBattleObjectLinkedList, 0x8003354); SYNC_CHECK(0x8003354, R3, R4, R5, R7); lr = LR; RET_ASSERT(0x8003354); }
L_08003354:;
    /* 08003354: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 08003356: pop {r7,pc} */
    { u32 a = SP;
      r7 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_spawnType1AndLink_800333C_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    u32 return_address = LR;
    run(L_battleObject_spawnType1AndLink_800333C);
    LR = return_address;
}

/*
 * battleObject_spawnType1AndLink_800333C(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnType1AndLink_800333C(void) {
    battleObject_spawnType1AndLink_800333C_typed(R0, R1, R2, R3, R4);
    return DONE;
}

/* ── object_spawnType3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 unused0, unused1, unused2, unused3, unused4, object, unused6; bool c, v; } call_SpawnBattleObjectCommon_result_object_spawnType3;
/* register form: generated wrapper: SpawnBattleObjectCommon has no typed C interface yet */
static inline call_SpawnBattleObjectCommon_result_object_spawnType3 call_SpawnBattleObjectCommon_object_spawnType3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SpawnBattleObjectCommon);
    return (call_SpawnBattleObjectCommon_result_object_spawnType3){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 scratch0, scratch1, scratch2; bool z, n, c, v; } call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType3;
/* register form: generated wrapper: object_attachToEUnkBattleObjectLinkedList_8003400 has no typed C interface yet */
static inline call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType3 call_object_attachToEUnkBattleObjectLinkedList_8003400_object_spawnType3(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_attachToEUnkBattleObjectLinkedList_8003400);
    return (call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType3){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_spawnType3: 08003358-08003374 THUMB
 *   inputs:  r0 r1 r2 r3 r4 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr
 *   preserved: r4 r6 r7
 *
 * Spawns a battle object of type 3 from a 5-word record on the stack. If the
 * spawn returns a non-null object, it is attached to the battle object list.
 * Returns the N/Z result that the original's last flag-setting instruction
 * produces: 0 (Z set) when nothing was attached, otherwise the flags left by
 * the attach call. The adapter applies it with SET_FLAGS_NZ. */

#define SPAWN_FRAME_SIZE   0x1C   /* saved registers (8 bytes) + spawn record (0x14), as the original's push and sub */
#define SPAWN_OBJECT_TYPE  3      /* battle object type spawned here */
#define NZ_RESULT_NEGATIVE 0x80000000u /* value whose sign bit sets the N flag */

/* Offsets of the five words in the stack spawn record. */
enum {
    SPAWN_RECORD_WORD0 = 0,
    SPAWN_RECORD_WORD1 = 4,
    SPAWN_RECORD_WORD2 = 8,
    SPAWN_RECORD_WORD3 = 12,
    SPAWN_RECORD_WORD4 = 16
};

/* Build the N/Z result for SET_FLAGS_NZ: N is bit 31 and Z is value == 0. */
static u32 nz_result(bool z, bool n) {
    if (n)
        return NZ_RESULT_NEGATIVE;
    if (z)
        return 0;
    return 1;
}

/* Spawn a type 3 battle object from the five spawn arguments and attach it if it exists. */
static u32 spawn_type3(u32 spawnArg0, u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4) {
    /* register form: the spawn record is a stack buffer whose guest address is passed to
     * SpawnBattleObjectCommon (no struct for it), so the stack pointer is moved here and the
     * return address is saved because the calls clobber it. */
    u32 return_addr = LR;
    SP -= SPAWN_FRAME_SIZE;
    Rec_spawn_battle_object_ctx_stack *record = G(Rec_spawn_battle_object_ctx_stack, SP);

    ST32((u32)(uintptr_t)record + SPAWN_RECORD_WORD0, spawnArg0);
    ST32((u32)(uintptr_t)record + SPAWN_RECORD_WORD1, spawnArg1);
    ST32((u32)(uintptr_t)record + SPAWN_RECORD_WORD2, spawnArg2);
    ST32((u32)(uintptr_t)record + SPAWN_RECORD_WORD3, spawnArg3);
    ST32((u32)(uintptr_t)record + SPAWN_RECORD_WORD4, spawnArg4);

    call_SpawnBattleObjectCommon_result_object_spawnType3 spawn =
        call_SpawnBattleObjectCommon_object_spawnType3(SPAWN_OBJECT_TYPE, (u32)(uintptr_t)record);

    u32 nz_value;
    if (spawn.object == 0) {
        /* No object was spawned: the test leaves Z set and N clear. */
        nz_value = nz_result(true, false);
    } else {
        /* Attach the new object; its call leaves the flags. */
        call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType3 attach =
            call_object_attachToEUnkBattleObjectLinkedList_8003400_object_spawnType3(spawn.object);
        nz_value = nz_result(attach.z, attach.n);
    }

    SP += SPAWN_FRAME_SIZE;
    LR = return_addr;
    return nz_value;
}

/* object_spawnType3 entry point */
Next object_spawnType3(void) {
    u32 nz_value = spawn_type3(R0, R1, R2, R3, R4);
    SET_FLAGS_NZ(nz_value);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3AndLink_8003374 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6; } call_SpawnBattleObjectCommon_result;
/* register form: generated wrapper: SpawnBattleObjectCommon has no typed C interface yet */
static inline call_SpawnBattleObjectCommon_result call_SpawnBattleObjectCommon(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SpawnBattleObjectCommon);
    return (call_SpawnBattleObjectCommon_result){ R3, R4, R5, R6 };
}

/* register form: generated wrapper: UpdateBattleObjectLinkedList has no typed C interface yet */
static inline void call_UpdateBattleObjectLinkedList(u32 r5) {
    R5 = r5;
    GUEST_CALL(UpdateBattleObjectLinkedList);
}

/* Battle-object spawn helper: stores the five argument words r0..r4 in the
 * guest frame at `args`, spawns an object of type SPAWN_OBJ_TYPE with that
 * frame as context, and relinks it when the spawn returned a non-null object.
 * The original's push/pop of r7/lr is not reproduced; its stack frame ends
 * up at the same address as before. */
#define SPAWN_OBJ_TYPE 3u   /* obj_type argument of SpawnBattleObjectCommon */

static void spawn_battle_object_from_args(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_spawn_battle_object_ctx_stack *args) {
    args->unk_00 = r0;
    args->unk_04 = r1;
    args->unk_08 = r2;
    args->unk_0C = r3;
    args->unk_10 = r4;

    /* The callee leaves r3, r4 and r6 in the registers, so only the object pointer is needed here. */
    call_SpawnBattleObjectCommon_result spawned = call_SpawnBattleObjectCommon(SPAWN_OBJ_TYPE, (uintptr_t)args);
    if (spawned.r5 != 0)
        call_UpdateBattleObjectLinkedList(spawned.r5);
}

/* battleObject_spawnType3AndLink_8003374: spawn a battle object from r0..r4 and relink it if non-null.
 * The original's r7 is restored by its pop, so it is not written here. */
Next battleObject_spawnType3AndLink_8003374(void) {
    /* register form: the argument frame is a guest-stack buffer whose address is
     * passed to the callee, so SP is moved down for the call and restored after it. */
    SP -= 0x1C;
    spawn_battle_object_from_args(R0, R1, R2, R3, R4, G(Rec_spawn_battle_object_ctx_stack, SP));
    SP += 0x1C;
    RETURN_TO_CALLER();
}

/* ── spawnBattleObjectType3 ── */
/*
 * spawnBattleObjectType3: Spawns and prepends a type-3 battle object using a caller-supplied initialization
 * context.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08003390-080033AC THUMB, bn6f asm00_1.s:401). Contract: inputs r0 r1 r2 r3 r4 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is spawnBattleObjectType3_typed) */
static Next L_spawnBattleObjectType3(void) {
#define SAVE do { R0 = r0; R1 = r1; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 08003390: push {r7,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r7);
      ST32(a + 4, lr);
    }
    /* 08003392: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 08003394: mov r7, sp */
    r7 = SP;
    /* 08003396: stmia r7!, {r0-r4} */
    { u32 a = r7;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      r7 = a + 20;
    }
    /* 08003398: mov r0, #3 */
    r0 = 3;
    /* 0800339A: mov r1, sp */
    r1 = SP;
    /* 0800339C: bl SpawnBattleObjectCommon // (obj_type: u8, ctx_stack: * ()) -> * BattleObject $r5 */
    { R0 = r0; R1 = r1; R7 = r7; SYNC_SNAP(R4) LR = (u32)0x80033A0 | 1u; CALL_LEAF(SpawnBattleObjectCommon, 0x80033A0); SYNC_CHECK(0x80033A0, R4); r5 = R5; lr = LR; RET_ASSERT(0x80033A0); }
    /* 080033A0: tst r5, r5 */
    if ((r5 & r5) == 0) goto L_080033A8;
    /* 080033A2: beq loc_80033A8 */
    /* 080033A4: bl battle_objectListPushFront */
    {  SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80033A8 | 1u; CALL_LEAF(battle_objectListPushFront, 0x80033A8); SYNC_CHECK(0x80033A8, R3, R4, R5, R7); lr = LR; RET_ASSERT(0x80033A8); }
L_080033A8:;
    /* 080033A8: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 080033AA: pop {r7,pc} */
    { u32 a = SP;
      r7 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, and LR is kept as GUEST_CALL keeps it
 */
static void spawnBattleObjectType3_typed(u32 context_passed, u32 a1, u32 a2, u32 a3, u32 a4) {
    R0 = context_passed;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    u32 return_address = LR;
    run(L_spawnBattleObjectType3);
    LR = return_address;
}

/*
 * spawnBattleObjectType3(r0 = context_passed, r1 = a1, r2 = a2, r3 = a3, r4 = a4) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next spawnBattleObjectType3(void) {
    spawnBattleObjectType3_typed(R0, R1, R2, R3, R4);
    return DONE;
}

/* ── object_spawnType4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_SpawnBattleObjectCommon_result_object_spawnType4;
/* register form: generated wrapper: SpawnBattleObjectCommon has no typed C interface yet */
static inline call_SpawnBattleObjectCommon_result_object_spawnType4 call_SpawnBattleObjectCommon_object_spawnType4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SpawnBattleObjectCommon);
    return (call_SpawnBattleObjectCommon_result_object_spawnType4){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType4;
/* register form: generated wrapper: object_attachToEUnkBattleObjectLinkedList_8003400 has no typed C interface yet */
static inline call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType4 call_object_attachToEUnkBattleObjectLinkedList_8003400_object_spawnType4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_attachToEUnkBattleObjectLinkedList_8003400);
    return (call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType4){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn a type-4 battle object. The entry registers r0..r4 are copied to a
 * 20-byte scratch buffer at ctx_stack, which is passed to
 * SpawnBattleObjectCommon along with obj_type 4. If a non-null object came
 * back, it is attached to the linked list.
 * Returns a value whose N and Z match the flags the original leaves behind.
 * C and V are left as the last call set them. */
static u32 spawn_type4_object(u32 in_r0, u32 in_r1, u32 in_r2, u32 in_r3, u32 in_r4, Rec_spawn_type4_object_ctx_stack *ctx_stack) {
    ctx_stack->unk_00 = in_r0;
    ctx_stack->unk_04 = in_r1;
    ctx_stack->unk_08 = in_r2;
    ctx_stack->unk_0C = in_r3;
    ctx_stack->unk_10 = in_r4;

    call_SpawnBattleObjectCommon_result_object_spawnType4 spawned = call_SpawnBattleObjectCommon_object_spawnType4(4, (uintptr_t)ctx_stack);
    u32 battle_object = spawned.r5;

    /* tst r5, r5: a null object skips the attach, leaving N clear and Z set. */
    if (battle_object == 0)
        return 0;

    call_object_attachToEUnkBattleObjectLinkedList_8003400_result_object_spawnType4 attached =
        call_object_attachToEUnkBattleObjectLinkedList_8003400_object_spawnType4(battle_object);

    /* The attach call set the flags last. Return a value with the same N and Z.
     * One value cannot carry both Z and N set, so Z takes priority there. */
    if (attached.z)
        return 0;
    if (attached.n)
        return 0x80000000u;
    return 1;
}

/* object_spawnType4 (0x080033AC): thin adapter. Reserves the 28-byte frame that
 * the original builds with push {r7,lr} and sub sp, #0x14, so the scratch buffer
 * sits at the same guest address as in the original. The push itself is not
 * reproduced. */
Next object_spawnType4(void) {
    SP -= 0x1C;   /* register form: the scratch buffer's guest address (SP) is passed to the callee */
    u32 flag_source = spawn_type4_object(R0, R1, R2, R3, R4, G(Rec_spawn_type4_object_ctx_stack, SP));
    SP += 0x1C;   /* register form: release the frame */
    SET_FLAGS_NZ(flag_source);
    RETURN_TO_CALLER();
}

/* ── spawnBattleObject4 ── */
/*
 * spawnBattleObject4: Thin wrapper that spawns a battle object of type 4 from a 5-word caller context and links
 * it into the battle object list.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080033C8-080033E4 THUMB, bn6f asm00_1.s:443). Contract: inputs r0 r1 r2 r3 r4 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is spawnBattleObject4_typed) */
static Next L_spawnBattleObject4(void) {
#define SAVE do { R0 = r0; R1 = r1; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 080033C8: push {r7,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r7);
      ST32(a + 4, lr);
    }
    /* 080033CA: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 080033CC: mov r7, sp */
    r7 = SP;
    /* 080033CE: stmia r7!, {r0-r4} */
    { u32 a = r7;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      r7 = a + 20;
    }
    /* 080033D0: mov r0, #4 */
    r0 = 4;
    /* 080033D2: mov r1, sp */
    r1 = SP;
    /* 080033D4: bl SpawnBattleObjectCommon // (obj_type: u8, ctx_stack: * ()) -> * BattleObject $r5 */
    { R0 = r0; R1 = r1; R7 = r7; SYNC_SNAP(R4) LR = (u32)0x80033D8 | 1u; CALL_LEAF(SpawnBattleObjectCommon, 0x80033D8); SYNC_CHECK(0x80033D8, R4); r3 = R3; r5 = R5; lr = LR; RET_ASSERT(0x80033D8); }
    /* 080033D8: tst r5, r5 */
    if ((r5 & r5) == 0) goto L_080033E0;
    /* 080033DA: beq loc_80033E0 */
    /* 080033DC: bl UpdateBattleObjectLinkedList */
    {  SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80033E0 | 1u; CALL_LEAF(UpdateBattleObjectLinkedList, 0x80033E0); SYNC_CHECK(0x80033E0, R3, R4, R5, R7); lr = LR; RET_ASSERT(0x80033E0); }
L_080033E0:;
    /* 080033E0: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 080033E2: pop {r7,pc} */
    { u32 a = SP;
      r7 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, and LR is kept as GUEST_CALL keeps it
 */
static void spawnBattleObject4_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 spawn_record_fields) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = spawn_record_fields;
    u32 return_address = LR;
    run(L_spawnBattleObject4);
    LR = return_address;
}

/*
 * spawnBattleObject4(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = spawn_record_fields) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next spawnBattleObject4(void) {
    spawnBattleObject4_typed(R0, R1, R2, R3, R4);
    return DONE;
}

/* ── spawnBattleObjectTypeFour ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratchA, battleObject, scratchB; } call_SpawnBattleObjectCommon_result_spawnBattleObjectTypeFour;
/* register form: generated wrapper: SpawnBattleObjectCommon has no typed C interface yet.
 * Its r4 and r6 results are scratch values this part does not use (scratchA, scratchB). */
static inline call_SpawnBattleObjectCommon_result_spawnBattleObjectTypeFour call_SpawnBattleObjectCommon_spawnBattleObjectTypeFour(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SpawnBattleObjectCommon);
    return (call_SpawnBattleObjectCommon_result_spawnBattleObjectTypeFour){ R4, R5, R6 };
}

void push_battle_object_front(u32 battleObject);
/* generated wrapper: battle_objectListPushFront calls its typed function push_battle_object_front directly (C values, no guest registers) */
static inline void call_battle_objectListPushFront(u32 battleObject) {
    push_battle_object_front(battleObject);
}

#define OBJECT_TYPE_FOUR 4
#define SPAWN_ARGS_SIZE 0x14
#define SPAWN_FRAME_SIZE_spawnBattleObjectTypeFour (8 + SPAWN_ARGS_SIZE) /* saved registers and return address, then the argument block */

/* Link a freshly spawned object at the front of the active object list, if a
 * slot was free. Returns the object unchanged. */
static u32 link_spawned_battle_object(u32 battleObject) {
    if (battleObject != 0)
        call_battle_objectListPushFront(battleObject);
    return battleObject;
}

/* Spawn a type-4 battle object and link it at the front of the active object list.
 * Returns the object (0 if none was free).
 * register form: the spawn arguments are a record on the guest stack, and the
 * callee SpawnBattleObjectCommon takes its guest address. The stack pointer must
 * be moved and the words written at addresses derived from it, so no C form
 * exists without changing the signature or the memory written. The link must also
 * run while the stack pointer still points at the record, so it stays in this
 * function. Left as it is. */
static BattleObject *spawn_battle_object_type_four(u32 index, u32 x, u32 y, u32 z, u32 params) {
    u32 entry_sp = SP;
    Rec_spawn_battle_object_ctx_stack *args = G(Rec_spawn_battle_object_ctx_stack, entry_sp - SPAWN_FRAME_SIZE_spawnBattleObjectTypeFour);

    SP = (u32)(uintptr_t)args;
    ST32((u32)(uintptr_t)args, index);
    ST32((u32)(uintptr_t)args + 4, x);
    ST32((u32)(uintptr_t)args + 8, y);
    ST32((u32)(uintptr_t)args + 12, z);
    ST32((u32)(uintptr_t)args + 16, params);

    BattleObject *battleObject = G(BattleObject, call_SpawnBattleObjectCommon_spawnBattleObjectTypeFour(OBJECT_TYPE_FOUR, (u32)(uintptr_t)args).battleObject);
    battleObject = G(BattleObject, link_spawned_battle_object((u32)(uintptr_t)battleObject));

    SP = entry_sp;
    return battleObject;
}

/* spawnBattleObjectTypeFour(r0 = index, r1 = x, r2 = y, r3 = z, r4 = params) -> r5 = object */
Next spawnBattleObjectTypeFour(void) {
    R5 = (u32)(uintptr_t)spawn_battle_object_type_four(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── object_attachToEUnkBattleObjectLinkedList_8003400 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_UpdateBattleObjectLinkedList_result;
/* register form: generated wrapper: UpdateBattleObjectLinkedList has no typed C interface yet */
static inline call_UpdateBattleObjectLinkedList_result call_UpdateBattleObjectLinkedList_object_attachToEUnkBattleObjectLinkedList_8003400(u32 r5) {
    R5 = r5;
    GUEST_CALL(UpdateBattleObjectLinkedList);
    return (call_UpdateBattleObjectLinkedList_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_attachToEUnkBattleObjectLinkedList_8003400 (08003400)
 *
 * Inserts this object's linked-list node after the head of eUnkBattleObjectLinkedList.
 * The node sits just before the BattleObject payload at object_base - oBattleObject_LinkedList_Size.
 * If the node is already the head, or the list is empty, the original instead calls
 * UpdateBattleObjectLinkedList(object_base) and keeps its results and flags.
 *
 * Flags: the adapter applies SET_FLAGS_CMP(cmp_a, cmp_b) and then SET_FLAGS_NZ(nz_value).
 * That leaves C and V from the compare and N and Z from nz_value, which is how the
 * original's cmp followed by tst (attach path) or the callee's own flags (update path) look.
 */

typedef struct {
    u32 a;
    u32 b;
} CompareOperands;

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 cmp_a;     /* operands for SET_FLAGS_CMP: sets C and V */
    u32 cmp_b;
    u32 nz_value;  /* value for SET_FLAGS_NZ: sets N and Z */
} AttachOutcome;

/* Returns CMP operands (a, b) whose subtraction a - b has C = c and V = v. */
static CompareOperands compare_operands_for_cv(bool c, bool v) {
    CompareOperands ops;
    if (c) {
        if (v) {                       /* 0x80000000 - 1: no borrow, signed overflow */
            ops.a = 0x80000000u;
            ops.b = 1u;
        } else {                       /* 1 - 0: no borrow, no overflow */
            ops.a = 1u;
            ops.b = 0u;
        }
    } else {
        if (v) {                       /* 0x7FFFFFFF - (-1): borrow, signed overflow */
            ops.a = 0x7FFFFFFFu;
            ops.b = 0xFFFFFFFFu;
        } else {                       /* 0 - 1: borrow, no overflow */
            ops.a = 0u;
            ops.b = 1u;
        }
    }
    return ops;
}

static AttachOutcome attach_or_update(u32 object_base) {
    AttachOutcome out;
    BattleObject *node = G(BattleObject, object_base - oBattleObject_LinkedList_Size);
    BattleObjectsLinkedListSentinel *head = eUnkBattleObjectLinkedList.Prev;

    /* Node is already the head, or the list is empty: refresh via the update routine. */
    if (node == head || head == 0) {
        call_UpdateBattleObjectLinkedList_result upd = call_UpdateBattleObjectLinkedList_object_attachToEUnkBattleObjectLinkedList_8003400(object_base);
        CompareOperands cv = compare_operands_for_cv(upd.c, upd.v);

        out.r0 = upd.r0;
        out.r1 = upd.r1;
        out.r2 = upd.r2;
        out.cmp_a = cv.a;
        out.cmp_b = cv.b;
        out.nz_value = upd.z ? 0u : (upd.n ? 0x80000000u : 1u);
        return out;
    }

    /* Splice the node in between the head and its old successor. */
    BattleObjectsLinkedListSentinel *next = head->Next;

    ST32(node + oBattleObject_LinkedList_Prev, head);    /* node.prev = head */
    ST32((uintptr_t)head + oUnkBattleObjectLinkedList_Next, node);  /* head.next = node */
    ST32((uintptr_t)node + oBattleObject_LinkedList_Next, (u32)(uintptr_t)next);    /* node.next = old next */
    ST32((u32)(uintptr_t)next + oBattleObject_LinkedList_Prev, node);    /* next.prev = node */

    /* Flags as left by the original: cmp(node, head), then tst(head, head). */
    out.r0 = (uintptr_t)node;
    out.r1 = (uintptr_t)head;
    out.r2 = (u32)(uintptr_t)next;
    out.cmp_a = (uintptr_t)node;
    out.cmp_b = (uintptr_t)head;
    out.nz_value = (uintptr_t)head;
    return out;
}

/* object_attachToEUnkBattleObjectLinkedList_8003400(r5 = object base) -> r0, r1, r2, flags */
Next object_attachToEUnkBattleObjectLinkedList_8003400(void) {
    AttachOutcome out = attach_or_update(R5);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    SET_FLAGS_CMP(out.cmp_a, out.cmp_b);
    SET_FLAGS_NZ(out.nz_value);
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectLinkedList ── */
/* Result of linking a battle object: the object itself (r0), the sentinel (r1),
 * and the object that was last before it (r2). */

/* Appends the object whose LinkedList field is at linkField to the end of the
 * battle object list, just before the sentinel. */
BattleObjectLink append_battle_object(u32 linkField) {
    BattleObjectLink link;

    /* The object's base address is the link field minus the field's offset. */
    link.object = linkField - oBattleObject_LinkedList_Size;
    link.sentinel = &eBattleObjectsLinkedListSentinel;

    /* The current last element is the sentinel's previous pointer. */
    link.prev = G(BattleObject, (u32)(uintptr_t)link.sentinel->Prev);

    /* Splice the object in: prev <-> object <-> sentinel. */
    ST32((u32)(uintptr_t)link.prev + oBattleObject_LinkedList_Next, link.object);
    ST32(link.object + oBattleObject_LinkedList_Prev, (u32)(uintptr_t)link.prev);
    ST32(link.object + oBattleObject_LinkedList_Next, (u32)(uintptr_t)link.sentinel);
    ST32((u32)(uintptr_t)link.sentinel + oBattleObjectsLinkedListSentinel_Prev, link.object);

    return link;
}

/* UpdateBattleObjectLinkedList: r5 = link field of the object to append.
 * Outputs r0 = object, r1 = sentinel, r2 = previous last element.
 * Flags are those of the original SUBS r0, r5, #Size (r5 - Size). */
Next UpdateBattleObjectLinkedList(void) {
    BattleObjectLink link = append_battle_object(R5);
    R0 = link.object;
    R1 = (u32)(uintptr_t)link.sentinel;
    R2 = (u32)(uintptr_t)link.prev;
    SET_FLAGS_CMP(R5, oBattleObject_LinkedList_Size);
    RETURN_TO_CALLER();
}

/* ── battle_objectListPushFront ── */
/* Insert a battle object at the front of the battle object list, right after the
 * list head. Each object's list node (prev/next links) sits just before the
 * object itself in memory. */
void push_battle_object_front(u32 battleObject) {
    BattleObject *node = G(BattleObject, battleObject - oBattleObject_LinkedList_Size);
    BattleObjectsLinkedListSentinel *oldFirst = eBattleObjectsLinkedListStart.Next;

    /* head -> node -> old first */
    eBattleObjectsLinkedListStart.Next = G(BattleObjectsLinkedListSentinel, (uintptr_t)node);
    ST32((uintptr_t)node + oBattleObject_LinkedList_Next, (u32)(uintptr_t)oldFirst);

    /* head <- node <- old first */
    ST32(node + oBattleObject_LinkedList_Prev, A_eBattleObjectsLinkedListStart);
    ST32((u32)(uintptr_t)oldFirst + oBattleObject_LinkedList_Prev, node);
}

/* battle_objectListPushFront(r5 = battle object) */
Next battle_objectListPushFront(void) {
    push_battle_object_front(R5);
    RETURN_TO_CALLER();
}

/* ── object_freeMemory ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears a battle object's active flag and its bit in the per-type active
 * bitfield, then unlinks it from its object list. Returns the old next
 * pointer, which the original leaves in r2 for the callee. */
static u32 unlink_battle_object(BattleObject *obj) {
    u32 typeIndex;
    u32 *bitfieldPtr;
    u32 listIndex;
    u32 bitMask;
    BattleObject *node;
    BattleObject *prev;
    BattleObject *next;

    /* Mark the object as inactive. */
    obj->Flags = 0;

    /* Find this object type's active bitfield word. */
    typeIndex = obj->Type & 0xF;
    bitfieldPtr = ActiveObjectBitfieldPointers[typeIndex];

    /* Build this object's bit (MSB-first) and clear it. A register shift
     * of 32 or more yields zero on the GBA. */
    listIndex = obj->ListIndex;
    if (listIndex < 32)
        bitMask = 0x80000000u >> listIndex;
    else
        bitMask = 0;
    *bitfieldPtr = *bitfieldPtr & ~bitMask;

    /* Unlink the object's list node from its neighbours. */
    node = G(BattleObject, (u32)(uintptr_t)obj - oBattleObject_LinkedList_Size);
    prev = G(BattleObject, LD32(node + oBattleObject_LinkedList_Prev));
    next = G(BattleObject, LD32((uintptr_t)node + oBattleObject_LinkedList_Next));
    ST32((uintptr_t)prev + oBattleObject_LinkedList_Next, next);
    ST32(next + oBattleObject_LinkedList_Prev, prev);

    return (uintptr_t)next;
}

/* object_freeMemory: r5 = battle object. The original sets r2 to the old
 * next pointer before calling sprite_makeUnscalable, which leaves r2 as it
 * found it, so r2 is written before the call. Results and flags come from
 * sprite_makeUnscalable. */
Next object_freeMemory(void) {
    R2 = unlink_battle_object(G(BattleObject, R5));
    call_sprite_makeUnscalable(R5);
    RETURN_TO_CALLER();
}

/* ── InitializeStructsOfObjectType ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(u32 dst, u32 byte_count) {
    R0 = dst;
    R1 = byte_count;
    GUEST_CALL(ZeroFillByWord);
}

/* Values the original leaves in r0..r3 on return; the adapter also derives the
 * exit flags from the final CMP of the init loop. */

/* Zero and initialize the object pool for one object type (r0 = table index):
 * clears the active-object bitfield, clears the whole object array, then for
 * each object writes the sprite-data byte at +2 and the object's index at +3. */
InitStructsResult initialize_structs_of_object_type(u32 object_type) {
    Rec_InitializeStructsOfObjectType_ObjectInitializationTable *table_entry = G(Rec_InitializeStructsOfObjectType_ObjectInitializationTable, A_InitializeStructsOfObjectType_ObjectInitializationTable + object_type * 16);

    /* Clear the active-object bitfield: one bit per object, rounded up to whole words. */
    u32 bitfield_words = ((u32)table_entry->unk_0C + 0x1F) >> 5;
    u32 bitfield_base = (u32)(uintptr_t)ActiveObjectBitfieldPointers[object_type];
    zero_fill_by_word(bitfield_base, bitfield_words * 4);

    /* Clear the entire object array for this type. */
    u32 linked_list_base = table_entry->unk_00;
    u32 array_size = table_entry->unk_08;
    zero_fill_by_word(linked_list_base, array_size);

    /* Per-object header: sprite-data byte at +2, objects are object_size apart. */
    u32 cursor = table_entry->unk_04;
    u32 sprite_data = table_entry->unk_0A;
    u32 object_size = table_entry->unk_0B;
    u32 object_count = table_entry->unk_0C;

    /* Each object's +3 byte gets the loop counter (its index), not a constant.
     * The original tests the counter only after the first object is written
     * (do/while), so one object is initialized even when the count is zero. */
    u32 counter = 0;
    do {
        ST8(cursor + 2, sprite_data);
        ST8(cursor + 3, counter);
        cursor += object_size;
        counter++;
    } while ((s32)counter < (s32)object_count);

    InitStructsResult result;
    result.cursor = cursor;
    result.counter = counter;
    result.sprite_data = sprite_data;
    result.object_count = object_count;
    return result;
}

/* InitializeStructsOfObjectType(r0 = object type) -> r0..r3, flags from the loop's final CMP */
Next InitializeStructsOfObjectType(void) {
    InitStructsResult result = initialize_structs_of_object_type(R0);
    R0 = result.cursor;
    R1 = result.counter;
    R2 = result.sprite_data;
    R3 = result.object_count;
    SET_FLAGS_CMP(R1, R3);
    RETURN_TO_CALLER();
}

/* ── InitializeOWPlayerObjectStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r7; bool z, n, c, v; } call_InitializeStructsOfObjectType_result;
/* register form: generated wrapper: InitializeStructsOfObjectType has no typed C interface yet */
static inline call_InitializeStructsOfObjectType_result call_InitializeStructsOfObjectType(u32 r0) {
    R0 = r0;
    GUEST_CALL(InitializeStructsOfObjectType);
    return (call_InitializeStructsOfObjectType_result){ R0, R1, R2, R3, R4, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* InitializeOWPlayerObjectStruct (08003534): initialize the overworld player object's structs.
 * The callee's bl overwrites LR, so the caller's return address is carried through
 * and restored before returning. The callee leaves r0-r4, r7 and the flags as its own results. */
static u32 init_ow_player_object_struct(u32 return_addr) {
    call_InitializeStructsOfObjectType(OVERWORLD_PLAYER_OBJECT);
    return return_addr;
}

/* InitializeOWPlayerObjectStruct: inputs lr; outputs nz c v r0 r1 r2 r3 r4 r7 lr */
Next InitializeOWPlayerObjectStruct(void) {
    LR = init_ow_player_object_struct(LR);
    RETURN_TO_CALLER();
}

/* ── InitializeT1BattleObjectStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InitStructsResult initialize_structs_of_object_type(u32 object_type);
/* generated wrapper: InitializeStructsOfObjectType calls its typed function initialize_structs_of_object_type directly (C values, no guest registers) */
static inline void call_InitializeStructsOfObjectType_InitializeT1BattleObjectStructs(u32 object_type) {
    initialize_structs_of_object_type(object_type);
}

/* Initialize the object structs of the T1 battle object type.
 * The wrapper leaves r2, r3, r4 and r7 as its own call sets them. */
void initialize_t1_battle_objects(void) {
    call_InitializeStructsOfObjectType_InitializeT1BattleObjectStructs(T1_BATTLE_OBJECT);
}

/* InitializeT1BattleObjectStructs: no arguments, no results of its own.
 * The original tail-returns to the caller after the callee runs. */
Next InitializeT1BattleObjectStructs(void) {
    initialize_t1_battle_objects();
    RETURN_TO_CALLER();
}

/* ── InitializeT3BattleObjectStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InitStructsResult initialize_structs_of_object_type(u32 object_type);
/* generated wrapper: InitializeStructsOfObjectType calls its typed function initialize_structs_of_object_type directly (C values, no guest registers) */
static inline void call_InitializeStructsOfObjectType_InitializeT3BattleObjectStructs(u32 object_type) {
    initialize_structs_of_object_type(object_type);
}

/* Initialize the battle object structs for the T3 object type.
 * The callee's r2, r3, r4 and r7 results are left in place, as the original does. */
void init_t3_battle_object_structs(void) {
    call_InitializeStructsOfObjectType_InitializeT3BattleObjectStructs(T3_BATTLE_OBJECT);
}

/* InitializeT3BattleObjectStructs: 08003548-08003552 */
Next InitializeT3BattleObjectStructs(void) {
    init_t3_battle_object_structs();
    RETURN_TO_CALLER();
}

/* ── InitializeT4BattleObjectStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InitStructsResult initialize_structs_of_object_type(u32 object_type);
/* generated wrapper: InitializeStructsOfObjectType calls its typed function initialize_structs_of_object_type directly (C values, no guest registers) */
static inline void call_InitializeStructsOfObjectType_InitializeT4BattleObjectStructs(u32 object_type) {
    initialize_structs_of_object_type(object_type);
}

/* InitializeT4BattleObjectStructs: resets the battle-object structs of the T4 object type.
 * Takes no arguments. The callee's r7 result is left in place, so the adapter writes no outputs. */
void init_t4_battle_object_structs(void) {
    call_InitializeStructsOfObjectType_InitializeT4BattleObjectStructs(T4_BATTLE_OBJECT);
}

/* InitializeT4BattleObjectStructs(lr) -> r7 (left by the callee) */
Next InitializeT4BattleObjectStructs(void) {
    init_t4_battle_object_structs();
    RETURN_TO_CALLER();
}

/* ── InitializeOverworldNPCObjectStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InitStructsResult initialize_structs_of_object_type(u32 object_type);
/* generated wrapper: InitializeStructsOfObjectType calls its typed function initialize_structs_of_object_type directly (C values, no guest registers) */
static inline void call_InitializeStructsOfObjectType_InitializeOverworldNPCObjectStructs(u32 object_type) {
    initialize_structs_of_object_type(object_type);
}

/* InitializeOverworldNPCObjectStructs: 0800355C-08003566 THUMB, bn6f asm00_1.s:794.
 * Initializes the structs of every overworld NPC object. The callee leaves r7
 * (and r2-r4) set, so r7 needs no explicit write here. */
void init_overworld_npc_object_structs(void) {
    call_InitializeStructsOfObjectType_InitializeOverworldNPCObjectStructs(OVERWORLD_NPC_OBJECT);
}

/* InitializeOverworldNPCObjectStructs(lr) -> r7 (left by the callee) */
Next InitializeOverworldNPCObjectStructs(void) {
    init_overworld_npc_object_structs();
    RETURN_TO_CALLER();
}

/* ── InitializeOverworldMapObjectStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InitStructsResult initialize_structs_of_object_type(u32 object_type);
/* generated wrapper: InitializeStructsOfObjectType calls its typed function initialize_structs_of_object_type directly (C values, no guest registers) */
static inline void call_InitializeStructsOfObjectType_InitializeOverworldMapObjectStructs(u32 object_type) {
    initialize_structs_of_object_type(object_type);
}

/* Clear the overworld map object pool by initializing the structs of the
 * overworld map object type. */
void initialize_overworld_map_object_structs_InitializeOverworldMapObjectStructs(void) {
    call_InitializeStructsOfObjectType_InitializeOverworldMapObjectStructs(OVERWORLD_MAP_OBJECT);
}

/* InitializeOverworldMapObjectStructs: no inputs used, no results. The callee
 * leaves r4 and r7 as they are needed by callers. */
Next InitializeOverworldMapObjectStructs(void) {
    initialize_overworld_map_object_structs_InitializeOverworldMapObjectStructs();
    RETURN_TO_CALLER();
}

/* ── SpawnObjectsFromList ── */
#define SPAWN_LIST_END        0xFF   /* type byte that terminates a spawn list */
#define SPAWN_ENTRY_SIZE      0x14
#define SPAWN_ENTRY_TYPE      0x00   /* u8: index into SpawnObjectJumptable */
#define SPAWN_ENTRY_PARAM     0x01   /* u8 */
#define SPAWN_ENTRY_ARG1      0x04
#define SPAWN_ENTRY_ARG2      0x08
#define SPAWN_ENTRY_ARG3      0x0C
#define SPAWN_ENTRY_ARG4      0x10

/* Run one type-specific spawner on a list entry. Returns the object it leaves
 * in r5 (0 if nothing was spawned). */
/* register form: the spawner takes its arguments in r0-r4 and hands the new object back in r5;
 * r4-r7 are restored because this function's caller expects them unchanged */
static u32 call_spawner(u32 spawner, Rec_spawner_entry *entry, u32 object) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 spawned;

    R0 = LD8((u32)(uintptr_t)entry + SPAWN_ENTRY_PARAM);
    R1 = LD32((u32)(uintptr_t)entry + SPAWN_ENTRY_ARG1);
    R2 = LD32((u32)(uintptr_t)entry + SPAWN_ENTRY_ARG2);
    R3 = LD32((u32)(uintptr_t)entry + SPAWN_ENTRY_ARG3);
    R4 = LD32((u32)(uintptr_t)entry + SPAWN_ENTRY_ARG4);
    R5 = object;
    R6 = spawner;
    R7 = (u32)(uintptr_t)entry;
    GUEST_CALL_ADDR(spawner);
    spawned = R5;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return spawned;
}

/* Spawn every map object in the list and return how many were created.
 * `object` is the caller's current object pointer; each spawner receives the one
 * left by the previous spawner. */
static u32 spawn_objects_from_list(u32 entry, u32 object) {
    u32 spawned_count = 0;

    for (;;) {
        u32 type = LD8(entry + SPAWN_ENTRY_TYPE);
        if (type == SPAWN_LIST_END)
            break;

        u32 spawner = SpawnObjectJumptable[type];
        object = call_spawner(spawner, G(Rec_spawner_entry, entry), object);
        if (object != 0)
            spawned_count++;

        entry += SPAWN_ENTRY_SIZE;
    }
    return spawned_count;
}

/* SpawnObjectsFromList(r0 = spawn list, r5 = current object) -> r0 = objects spawned
 * r1 is left holding the list terminator. */
Next SpawnObjectsFromList(void) {
    R0 = spawn_objects_from_list(R0, R5);
    R1 = SPAWN_LIST_END;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── FreeAllObjectsOfSpecifiedTypes ── */
/* Calls one object's free routine the way the original does: r0 = routine address,
 * r1 = byte offset of this index's bitfield word, r2-r4 = this type's table cursors,
 * r5 = object, r6 = index, r7 = active bit. The original does not restore r4-r7 here,
 * but its own exit pops them, so they are put back to the caller's values. */
/* register form: calls through a code address */
static void call_object_free_routine(u32 routine, u32 object, u32 index, u32 type_slot) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;

    R0 = routine;
    R1 = (index >> 5) << 2;
    R2 = A_ObjectMemoryPointers + type_slot;
    R3 = A_ActiveObjectBitfieldPointers + type_slot;
    R4 = A_ObjectMemorySizes + type_slot;
    R5 = object;
    R6 = index;
    R7 = 0x80000000u >> (index & 31);
    GUEST_CALL_ADDR(routine);

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
}

/* Frees every active object of one type. Each table is a single pointer chain:
 * the table entry holds the base address. The tables are re-read every iteration,
 * as in the original, because a free routine may change them. The loop body runs
 * at least once once the type's bit is set, as the original's do-while does. */
static void free_all_objects_of_type(u32 type_slot) {
    u32 index = 0;
    u32 object = ObjectMemoryPointers[type_slot / sizeof(*ObjectMemoryPointers)];

    do {
        u32 *bitfield = ActiveObjectBitfieldPointers[type_slot / sizeof(*ActiveObjectBitfieldPointers)];
        u32 word = bitfield[(index >> 5)];
        u32 active_bit = 0x80000000u >> (index & 31);

        if (word & active_bit) {
            u32 routine = FreeObjectJumptable[type_slot / sizeof(*FreeObjectJumptable)];
            call_object_free_routine(routine, object, index, type_slot);
        }

        object += ObjectMemorySizes[type_slot / sizeof(*ObjectMemorySizes)];
        index++;
    } while ((s32)index < (s32)MaxAmountOfObjects[type_slot / sizeof(*MaxAmountOfObjects)]);
}

/* Frees all objects of every type whose bit is set in type_mask (bit n = type n).
 * Returns the byte offset of the table cursors after the last bit consumed
 * (4 per loop iteration), which is what the original leaves in r1-r3. */
static u32 free_object_types(u32 type_mask) {
    u32 type_slot = 0;

    while (type_mask != 0) {
        if (type_mask & 1)
            free_all_objects_of_type(type_slot);
        type_mask >>= 1;
        type_slot += 4;
    }
    return type_slot;
}

/* FreeAllObjectsOfSpecifiedTypes: r0 = type mask.
 * Outputs: r1-r3 = table cursors. Flags come from the original's last ADDS
 * (C = 0, V = 0 for any non-empty mask). LR is restored to the caller's return
 * address, since the free routine calls overwrite it and the return needs it.
 * With an empty mask the original keeps the caller's C and V; the port cannot
 * read those, so they are set to 0 here. */
Next FreeAllObjectsOfSpecifiedTypes(void) {
    u32 caller_lr = LR;
    u32 slot = free_object_types(R0);

    R1 = A_FreeObjectJumptable + slot;
    R2 = A_ObjectMemoryPointers + slot;
    R3 = A_ActiveObjectBitfieldPointers + slot;
    SET_FLAGS_ADD(A_MaxAmountOfObjects + slot - 4, 4);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── projectObjectToScreen_800362C ── */
/* Address of the mirror-x flag (eCamera.unk_4C = eCamera + 0x4C). */
#define CAMERA_MIRROR_FLAG 0x20099CCu

/* Offsets into the object struct holding its world position (halfwords). */
#define OBJ_POS_X 2
#define OBJ_POS_Y 6
#define OBJ_POS_Z 0xA

/* Visible window: a 240x160 screen centred at (120, 80), clipped with a margin. */
#define SCREEN_CLIP_MIN_X (-0x20)
#define SCREEN_CLIP_MAX_X 0x110   /* 0xF0 + 0x20 */
#define SCREEN_CLIP_MIN_Y (-0x20)
#define SCREEN_CLIP_MAX_Y 0xE0    /* 0xA0 + 0x40 */
#define CLIP_FALLBACK_X   0xA0
#define CLIP_FALLBACK_Y   0x50

/* Projection result, in the layout the original leaves in the registers.
 * r4-r7 are preserved by the original (push/pop), so they are never touched. */

/* Project the world position of the object at `object` into screen space,
 * relative to the camera's next-frame scroll. When eCamera.unk_4C is set the
 * x axis is mirrored. Points outside the clip bounds collapse to the fixed
 * fallback position with the visible flag cleared. */
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object, Toolkit *toolkit)
{
    ScreenProjection out;
    Camera *camera = toolkit->CameraPtr;

    s32 x = (u32)object->unk_02 - ((s32)camera->nextX_3c >> 16);
    if (LD8(CAMERA_MIRROR_FLAG) != 0)   /* eCamera.unk_4C: mirror-x flag */
        x = -x;
    x += 0x78;                      /* centre horizontally on the screen */

    s32 y = (u32)object->unk_06 - ((s32)camera->nextY_40 >> 16);
    y += 0x50;                      /* centre vertically on the screen */
    s32 depth = (u32)object->unk_0A - ((s32)camera->nextZ_44 >> 16);
    y -= depth;                     /* height shifts with Z distance */

    if (x >= SCREEN_CLIP_MIN_X && x < SCREEN_CLIP_MAX_X &&
        y >= SCREEN_CLIP_MIN_Y && y < SCREEN_CLIP_MAX_Y) {
        out.x = x;
        out.y = y;
        out.visible = 1;
    } else {
        out.x = CLIP_FALLBACK_X;
        out.y = CLIP_FALLBACK_Y;
        out.visible = 0;
    }
    out.camera = (uintptr_t)camera;
    return out;
}

/* projectObjectToScreen_800362C(r0 = object ptr, r10 = toolkit) -> r0 = screen x, r1 = screen y,
 * r2 = visible flag, r3 = camera ptr; r4-r7 preserved. */
Next projectObjectToScreen_800362C(void) {
    ScreenProjection out = project_object_to_screen(G(Rec_draw_and_refresh_hp_gauges_position, R0), G(Toolkit, R10));
    R0 = out.x;
    R1 = out.y;
    R2 = out.visible;
    R3 = out.camera;
    RETURN_TO_CALLER();
}

/* ── cameraProjectObject_8003694 ── */
/* Project a world-space object position through the camera into screen
 * coordinates and depth, then clip against the visible viewport.
 *
 * obj_ptr  : pointer to object (u32 x, u32 y, u32 z at offsets 0, 4, 8)
 * toolkit  : pointer to the toolkit struct (used to fetch camera pointer)
 *
 * Returns screen_x, screen_y, visibility flag, and a depth word.
 * Flags (nzcv) come from the depth word + 0x60 addition. */

#define VIEWPORT_X_MIN   (-0x20)
#define VIEWPORT_X_MAX    0x110
#define VIEWPORT_Y_MIN   (-0x20)
#define VIEWPORT_Y_MAX    0xE0
#define SCREEN_X_OFFSET   0x78   /* half-width of the 240-pixel GBA screen */
#define SCREEN_Y_OFFSET   0x52   /* baseline offset for floor Y */
#define DEPTH_BIAS        0x800000u
#define DRAW_Z_OFFSET     0x60


ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr, Toolkit *toolkit_ptr) {
    Camera *camera = toolkit_ptr->CameraPtr;

    /* World-to-camera offsets */
    u32 dx = obj_ptr->unk_00 - camera->nextX_3c;
    u32 dy = obj_ptr->unk_04 - camera->nextY_40;

    /* Screen X: average of the two offsets, shifted down, then centered */
    u32 screen_x = (u32)((s32)(dx + dy) >> 16) + SCREEN_X_OFFSET;

    /* Half-difference of Y and X offsets: a depth-like intermediate */
    u32 half_diff = (s32)(dy - dx) >> 1;

    /* Depth Z: camera Z biased + 0x800000, plus the half-difference */
    u32 cam_z = camera->nextZ_44;
    u32 depth_raw = (s32)(cam_z + DEPTH_BIAS + half_diff) >> 16;

    /* Screen Y: half_diff minus object Z plus camera Z, shifted down */
    u32 obj_z = obj_ptr->unk_08;
    u32 screen_y = (u32)((s32)(half_diff - obj_z + cam_z) >> 16) + SCREEN_Y_OFFSET;

    /* Clip test against viewport bounds (signed comparisons) */
    bool inside = (s32)screen_x >= VIEWPORT_X_MIN && (s32)screen_x < VIEWPORT_X_MAX &&
                  (s32)screen_y >= VIEWPORT_Y_MIN && (s32)screen_y < VIEWPORT_Y_MAX;

    ProjectionResult res;
    res.screen_x   = screen_x;
    res.screen_y   = screen_y;
    res.visible    = inside ? 1 : 0;
    res.depth_raw  = depth_raw;
    res.depth_final = depth_raw + DRAW_Z_OFFSET;
    return res;
}

/* cameraProjectObject_8003694(r0 = obj_ptr, r10 = toolkit) -> r0..r3, nzcv */
Next cameraProjectObject_8003694(void) {
    ProjectionResult p = project_object_to_screen_sub_8003694(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, R0), G(Toolkit, R10));
    R0 = p.screen_x;
    R1 = p.screen_y;
    R2 = p.visible;
    R3 = p.depth_final;
    SET_FLAGS_ADD(p.depth_raw, DRAW_Z_OFFSET);
    RETURN_TO_CALLER();
}

/* ── object_Clear3RAMBytes_800371A ── */
/* Clear three one-byte game variables (byte_2036778, dword_203CA7C, byte_2036830). Each store is a
 * single byte, even though dword_203CA7C is named as a dword. Takes no arguments and returns nothing. */
static void clear_three_ram_bytes(void) {
    byte_2036778 = 0;
    dword_203CA7C = 0;
    byte_2036830 = 0;
}

/* 0800371A: no inputs or outputs. */
Next object_Clear3RAMBytes_800371A(void) {
    clear_three_ram_bytes();
    RETURN_TO_CALLER();
}

/* ── object_800372A ── */
/* Read the slot table's count pointer and slot byte offset (r2/r3 in the original).
 * Registers the object pointer at the slot selected by its Type nibble. */
typedef struct {
    u32 count_ptr;
    u32 slot_offset;
} SlotInfo;

static SlotInfo register_object_in_slot(BattleObject *object) {
    u8 type = object->Type;
    const Rec_object_PtrPairs_800374C *pair_addr = &object_PtrPairs_800374C[(type & 0xF)];
    u32 slot_base = pair_addr->unk_00;
    u8 *count_ptr = pair_addr->unk_04;
    u8 count = *count_ptr;
    u32 slot_offset = count << 2;
    ST32(slot_base + slot_offset, (u32)(uintptr_t)object);
    *count_ptr = count + 1;
    SlotInfo info;
    info.count_ptr = (u32)(uintptr_t)count_ptr;
    info.slot_offset = slot_offset;
    return info;
}

Next object_800372A(void) {
    SlotInfo info = register_object_in_slot(G(BattleObject, R5));
    R2 = info.count_ptr;
    R3 = info.slot_offset;
    RETURN_TO_CALLER();
}

/* ── ZeroFillObjectInteractionAreas_800378C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratchA, scratchB; bool v; } call_ZeroFillByWord_result_ZeroFillObjectInteractionAreas_800378C;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_ZeroFillObjectInteractionAreas_800378C call_ZeroFillByWord_ZeroFillObjectInteractionAreas_800378C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_ZeroFillObjectInteractionAreas_800378C){ R2, R3, OVERFLOW_FLAG() };
}

/* Size in bytes of the overworld object interaction area table. */
enum { OW_OBJECT_INTERACTION_AREAS_SIZE = 0x280 };

/* Clear the overworld object interaction area table and reset its entry count to 0.
 * The ZeroFillByWord call leaves its scratch outputs as the callee sets them, and the adapter does not touch them. */
static void zero_fill_object_interaction_areas(void) {
    call_ZeroFillByWord_ZeroFillObjectInteractionAreas_800378C(A_eOWObjectInteractionAreas, OW_OBJECT_INTERACTION_AREAS_SIZE);
    eNumOWObjectInteractionAreas = 0;
}

/* ZeroFillObjectInteractionAreas_800378C(): no register arguments. */
Next ZeroFillObjectInteractionAreas_800378C(void) {
    zero_fill_object_interaction_areas();
    RETURN_TO_CALLER();
}

/* ── checkOWObjectInteractions_80037f4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_checkOWObjectInteractionAreasOverlap_8003894_result;
/* register form: generated wrapper: checkOWObjectInteractionAreasOverlap_8003894 has no typed C interface yet */
static inline call_checkOWObjectInteractionAreasOverlap_8003894_result call_checkOWObjectInteractionAreasOverlap_8003894(OWObjectInteractionArea *r0, OWObjectInteractionArea *r1) {
    R0 = (u32)(uintptr_t)r0;
    R1 = (u32)(uintptr_t)r1;
    GUEST_CALL(checkOWObjectInteractionAreasOverlap_8003894);
    return (call_checkOWObjectInteractionAreasOverlap_8003894_result){ R0, R2 };
}

/* Scan all ordered pairs (i, j) of OW interaction areas registered for this frame.
 * When areas i and j have overlapping mask bits AND their hitboxes overlap,
 * OR the combined bits into each area's event-flag word, and if area i carries
 * the snap-player flag (0x200000 in Unk_08), copy area j's X/Y/Z to the player.
 * Clears eNumOWObjectInteractionAreas to 0 before returning. */

typedef struct { u32 r4; u32 r6; u32 r7; } OWPairResult;

static OWPairResult scan_ow_pairs(u32 r4_in, u32 r6_in, u32 r7_in) {
    u32 num = eNumOWObjectInteractionAreas;
    if ((s32)num <= 1) {
        eNumOWObjectInteractionAreas = 0;
        OWPairResult passthrough = { r4_in, r6_in, r7_in };
        return passthrough;
    }

    u32 base = A_eOWObjectInteractionAreas;
    u32 r4 = r4_in;
    u32 r6 = 0;
    u32 r7 = r7_in;

    /* Outer loop: i = 0 .. num-1 */
    for (u32 i = 0; i < num; i++) {
        OWObjectInteractionArea *outer = G(OWObjectInteractionArea, base + i * sizeof(OWObjectInteractionArea));

        /* Inner loop: j = 0 .. num-1, skip j == i */
        u32 j;
        for (j = 0; j < num; j++) {
            if (i == j)
                continue;
            OWObjectInteractionArea *inner = G(OWObjectInteractionArea, base + j * sizeof(OWObjectInteractionArea));
            r4 = (uintptr_t)inner;

            /* Quick reject: shared bits between outer Unk_0c and inner Unk_08 */
            u32 outer_mask = outer->InteractionFlagMask;
            u32 inner_mask = inner->Flags;
            if ((outer_mask & inner_mask) == 0)
                continue;

            /* Full hitbox overlap test */
            OWPairResult dummy; /* not used, just for type; actual call below */
            (void)dummy;
            call_checkOWObjectInteractionAreasOverlap_8003894_result ov =
                call_checkOWObjectInteractionAreasOverlap_8003894(outer, inner);
            if (ov.r0 == 0)
                continue;

            /* OR combined mask into outer area's event-flag word (*Unk_10) */
            u32 combined = outer_mask & inner_mask;
            u32 *outer_evt = G(u32, outer->InteractionFlags);
            *outer_evt = combined | *outer_evt;

            /* If outer has the snap-player flag, copy inner coords to player */
            u32 outer_unk08 = outer->Flags;
            if (outer_unk08 & OW_OBJECT_INTERACTION_AREA_FLAG_0x200000) {
                eOWPlayerObject.Unk_72 = inner->X;
                eOWPlayerObject.Unk_74 = inner->Y;
                eOWPlayerObject.Unk_76 = inner->Z;
            }

            /* OR (outer Unk_08) & (inner Unk_0c) into inner area's event word */
            u32 inner_mask2 = inner->InteractionFlagMask;
            u32 combined2 = outer_unk08 & inner_mask2;
            u32 *inner_evt = G(u32, inner->InteractionFlags);
            *inner_evt = combined2 | *inner_evt;
        }

        r6 = i + 1;
        r7 = j;     /* r7 is left holding the inner index after its last pass */
    }

    eNumOWObjectInteractionAreas = 0;
    OWPairResult out = { r4, r6, r7 };
    return out;
}

/* checkOWObjectInteractions_80037f4() -> r4 r6 r7 (r5 preserved) */
Next checkOWObjectInteractions_80037f4(void) {
    u32 saved_r5 = R5;
    OWPairResult result = scan_ow_pairs(R4, R6, R7);
    R4 = result.r4;
    R5 = saved_r5;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── checkOWObjectInteractionAreasOverlap_8003894 ── */
typedef struct {
    u32 overlap;  /* 1 if the two interaction areas touch, else 0 */
    u32 scratch;  /* what the original leaves in r2; differs per exit path */
} AreaOverlap;

/* Test whether two overworld objects' interaction areas overlap.
 * In the X/Y plane this is a circle-circle test. On the Z axis, the lower
 * object reaches upward by its Z reach amount toward the higher one. */
static AreaOverlap check_interaction_areas_overlap(u32 areaA, u32 areaB) {
    AreaOverlap result;

    /* u32 so that the squares wrap like the original MUL/ADD */
    u32 dx = (u32)(LDS16(areaA + oOWObjectInteractionArea_X)
                   - LDS16(areaB + oOWObjectInteractionArea_X));
    u32 dy = (u32)(LDS16(areaA + oOWObjectInteractionArea_Y)
                   - LDS16(areaB + oOWObjectInteractionArea_Y));
    u32 distanceSquared = dx * dx + dy * dy;

    u32 radiusSum = LD8(areaA + oOWObjectInteractionArea_Radius)
                    + LD8(areaB + oOWObjectInteractionArea_Radius);

    if ((s32)distanceSquared >= (s32)(radiusSum * radiusSum)) {
        result.overlap = 0;
        result.scratch = distanceSquared;
        return result;
    }

    s32 zA = LDS16(areaA + oOWObjectInteractionArea_Z);
    s32 zB = LDS16(areaB + oOWObjectInteractionArea_Z);

    if (zA < zB) {
        /* A is lower, so A reaches toward B */
        s32 reachA = zA + (s32)LD8(areaA + oOWObjectInteractionArea_ZReachAmount);
        result.overlap = zB <= reachA;
        result.scratch = (u32)reachA;
    } else {
        /* B is lower or level, so B reaches toward A */
        s32 reachB = zB + (s32)LD8(areaB + oOWObjectInteractionArea_ZReachAmount);
        result.overlap = zA <= reachB;
        result.scratch = (u32)zA;
    }
    return result;
}

/* checkOWObjectInteractionAreasOverlap_8003894(r0 = area A, r1 = area B) -> r0, r2 */
Next checkOWObjectInteractionAreasOverlap_8003894(void) {
    AreaOverlap result = check_interaction_areas_overlap(R0, R1);
    R0 = result.overlap;
    R2 = result.scratch;
    RETURN_TO_CALLER();
}

/* ── Clear_eStruct2000780 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2, R3 };
}

/* Zero the 0x48-byte scenario effect state block (eScenarioEffectState2000780).
 * r4-r7 and lr are restored by the original's pop, so they need no handling here. */
static void clear_scenario_effect_state(void) {
    call_ZeroFillByWord(A_eScenarioEffectState2000780, ZERO_FILL_SCENARIO_EFFECT_STATE);
}

/* Clear_eStruct2000780(lr) -> r4 r5 r7 (unchanged from entry) */
Next Clear_eStruct2000780(void) {
    clear_scenario_effect_state();
    RETURN_TO_CALLER();
}

/* ── initScenarioEffect_8003914 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result_initScenarioEffect_8003914;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_initScenarioEffect_8003914 call_ZeroFillByWord_initScenarioEffect_8003914(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_initScenarioEffect_8003914){ R2, R3 };
}

#define SCENARIO_EFFECT_STATE_SIZE_initScenarioEffect_8003914 0x48
#define SCENARIO_EFFECT_ENTRY_SIZE_initScenarioEffect_8003914 0x10   /* size of one jt_80038E8 entry */

/* Offsets into eScenarioEffectState2000780 */
enum {
    SCENARIO_EFFECT_ACTIVE = 0x0,
    SCENARIO_EFFECT_ID     = 0x1,
    SCENARIO_EFFECT_BYTE_2 = 0x2,   /* initialised from the table entry's word at 0xC */
    SCENARIO_EFFECT_BYTE_3 = 0x3,
    SCENARIO_EFFECT_WORD_4 = 0x4    /* initialised from the table entry's word at 0x8 */
};

/* Reset the scenario effect state and start the effect `effect_id`, loading its
 * initial values from the effect table. Returns the byte offset of the effect's
 * table entry, which determines the carry and overflow flags on exit. */
static u32 init_scenario_effect(u32 effect_id) {
    const u32 state = A_eScenarioEffectState2000780;
    u32 entry_offset; Rec_init_scenario_effect_entry *entry;

    call_ZeroFillByWord_initScenarioEffect_8003914(state, SCENARIO_EFFECT_STATE_SIZE_initScenarioEffect_8003914);
    ST8(state + SCENARIO_EFFECT_ID, effect_id);

    entry_offset = LD8(state + SCENARIO_EFFECT_ID) * SCENARIO_EFFECT_ENTRY_SIZE_initScenarioEffect_8003914;
    entry = G(Rec_init_scenario_effect_entry, A_jt_80038E8 + entry_offset);

    ST32(state + SCENARIO_EFFECT_WORD_4, entry->unk_08);
    ST8(state + SCENARIO_EFFECT_BYTE_2, entry->unk_0C);

    ST8(state + SCENARIO_EFFECT_ACTIVE, 1);
    ST8(state + SCENARIO_EFFECT_BYTE_3, 1);

    return entry_offset;
}

/* initScenarioEffect_8003914(r0 = effect id) -> r0 = 1, r1 = table entry size */
Next initScenarioEffect_8003914(void) {
    u32 entry_offset = init_scenario_effect(R0);
    R0 = 1;
    R1 = SCENARIO_EFFECT_ENTRY_SIZE_initScenarioEffect_8003914;
    SET_FLAGS_ADD(A_jt_80038E8, entry_offset);   /* C and V come from the entry address sum */
    SET_FLAGS_NZ(R0);                            /* N and Z come from the final mov */
    RETURN_TO_CALLER();
}

/* ── endScenarioEffectMaybe_8003940 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_ZeroFillByWord_result_endScenarioEffectMaybe_8003940;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_endScenarioEffectMaybe_8003940 call_ZeroFillByWord_endScenarioEffectMaybe_8003940(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_endScenarioEffectMaybe_8003940){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* endScenarioEffectMaybe_8003940: 08003940-08003962 THUMB, bn6f asm00_1.s:1496 */

#define SCENARIO_EFFECT_ENTRY_SIZE   0x10  /* bytes per jump-table entry */
#define SCENARIO_EFFECT_ENTRY_END_FN 4     /* offset of the custom end-function pointer */
#define SCENARIO_EFFECT_STATE_SIZE   0x48  /* bytes of scenario-effect state to clear */

/* Jump-table entry for the scenario effect currently in the state block. */
static u32 current_scenario_effect_entry(void) {
    u32 effect_index = byte_2000781;
    return A_jt_80038E8 + effect_index * SCENARIO_EFFECT_ENTRY_SIZE;
}

/* Calls the custom end function `function`, which expects the registers and
 * flags the original leaves in place: r0 = the function, r1 = entry size,
 * r5 = state block, r7 = jump-table entry, C/V from the entry address addition
 * and N/Z from testing the function pointer. The original pushes r4-r7 and lr
 * before the call and pops r4-r7 after it, so the stack frame and the restored
 * registers are reproduced here.
 * Register form: the callee reads guest registers that C cannot pass as
 * parameters, and the stack frame is set up with SP. */
static void call_custom_end_function(u32 function) {
    u32 entry;

    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);

    entry = current_scenario_effect_entry();
    R0 = function;
    R1 = SCENARIO_EFFECT_ENTRY_SIZE;
    R5 = A_eScenarioEffectState2000780;
    R7 = entry;
    SET_FLAGS_ADD(A_jt_80038E8, entry - A_jt_80038E8);
    SET_FLAGS_NZ(function);
    GUEST_CALL_ADDR(function);

    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    SP += 20;
}

/* Runs the current scenario effect's custom end function, if it has one,
 * then clears the effect state. */
static void end_scenario_effect(void) {
    u32 entry = current_scenario_effect_entry();
    u32 custom_end = LD32(entry + SCENARIO_EFFECT_ENTRY_END_FN);

    if (custom_end != 0)
        call_custom_end_function(custom_end);

    call_ZeroFillByWord_endScenarioEffectMaybe_8003940(A_eScenarioEffectState2000780, SCENARIO_EFFECT_STATE_SIZE);
}

/* Thin adapter for the original entry point. */
Next endScenarioEffectMaybe_8003940(void) {
    end_scenario_effect();
    RETURN_TO_CALLER();
}

/* ── scenario_initEffectState_8003962 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_ZeroFillByWord_result_scenario_initEffectState_8003962;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_scenario_initEffectState_8003962 call_ZeroFillByWord_scenario_initEffectState_8003962(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_scenario_initEffectState_8003962){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* scenario_initEffectState_8003962: clear the effect state block once, then mark it initialized.
 * The block is zero-filled only when its first flag byte (+2) is clear. The ZeroFillByWord call
 * leaves r2, r3, c and v as the callee sets them. On the skip path those flags are untouched.
 * Byte +3 is set to 1 on both paths. */
void init_effect_state(void) {
    u8 *state = eScenarioEffectState2000780;

    if (state[2] == 0)
        call_ZeroFillByWord_scenario_initEffectState_8003962((u32)(uintptr_t)state, 0x48);

    state[3] = 1;
}

/* scenario_initEffectState_8003962(lr = return address) */
Next scenario_initEffectState_8003962(void) {
    init_effect_state();
    RETURN_TO_CALLER();
}

/* ── sub_800397A ── */
/*
 * sub_800397A: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800397A-08003984
 * THUMB, bn6f asm00_1.s:1554). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800397A_typed) */
static Next L_sub_800397A(void) {
#define SAVE do { R0 = r0; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0800397A: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0800397C: ldr r5, off_80039F0 // =eScenarioEffectState2000780 */
    r5 = A_eScenarioEffectState2000780;
    /* 0800397E: mov r0, #1 */
    r0 = 1;
    /* 08003980: strb r0, [r5,#0x3] // (byte_2000783 - 0x2000780) */
    ST8(r5 + (A_byte_2000783 - 0x2000780), r0);
    /* 08003982: pop {r4-r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800397A_typed(void) {
    u32 return_address = LR;
    run(L_sub_800397A);
    LR = return_address;
}

/*
 * sub_800397A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800397A(void) {
    sub_800397A_typed();
    return DONE;
}

/* ── pet_setEffectStateFlagIfActive_8003984 ── */
enum { SCENARIO_EFFECT_STATE_HIGH_BIT = 0x80 };

/* Set the top bit only when a scenario effect is active. */
static u32 set_effect_bit_if_active(u32 caller_value) {
    u8 *state = eScenarioEffectState2000780;

    if (*state == 0)
        return caller_value;

    *state |= SCENARIO_EFFECT_STATE_HIGH_BIT;
    return SCENARIO_EFFECT_STATE_HIGH_BIT;
}

Next pet_setEffectStateFlagIfActive_8003984(void) {
    R1 = set_effect_bit_if_active(R1);
    RETURN_TO_CALLER();
}

/* ── scenario_ClearEffectActiveFlag_800399A ── */
enum { SCENARIO_EFFECT_ID_MASK = 0x7F };

/* Deactivate the scenario effect while preserving its ID. */
void clear_effect_active_flag(void) {
    eScenarioEffectState2000780[0] &= SCENARIO_EFFECT_ID_MASK;
}

/* scenario_ClearEffectActiveFlag_800399A(lr) -> none */
Next scenario_ClearEffectActiveFlag_800399A(void) {
    clear_effect_active_flag();
    RETURN_TO_CALLER();
}

/* ── scenario_runEffectStateJumptable_80039AA ── */
/* Indirect-dispatch helper for scenario_runEffectStateJumptable_80039AA.
 * The original sets r5=eScenarioEffectState, r7=jt-entry, r1=16, r0=handler,
 * then bx r0. The handler may clobber r2-r12; r4-r7 are saved/restored here. */
static u32 call_effect_handler(u32 handler, u32 status_addr, u32 entry_addr) {
    /* register form: bx through a runtime-computed handler address */
    SP -= 16;
    ST32(SP + 0, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);

    R0 = handler;
    R1 = 16;
    R5 = status_addr;
    R7 = entry_addr;

    GUEST_CALL_ADDR(handler);

    R4 = LD32(SP + 0);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    SP += 16;
    return R0;
}

/* If the scenario effect is active and incomplete, call its jump-table handler.
 * The handler's modifications to r2-r12 are the outputs; r4-r7 are preserved. */
static void dispatch_scenario_effect(u32 r2, u32 r3, u32 r4, u32 r6,
                                     u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    (void)r2; (void)r3; (void)r4; (void)r6;
    (void)r8; (void)r9; (void)r10; (void)r11; (void)r12;
    u32 status = eScenarioEffectState2000780[0];
    if (status == 0 || (status & 0x80))
        return;
    u32 sub  = eScenarioEffectState2000780[1];
    const Rec_jt_80038E8 *entry = &jt_80038E8[sub];
    u32 handler = entry->unk_00;
    call_effect_handler(handler, A_eScenarioEffectState2000780, (u32)(uintptr_t)entry);
}

/* scenario_runEffectStateJumptable_80039AA: scenario-effect dispatcher.
 * Outputs: r2-r12. Preserved: r4-r7. Clobbers: nz c v r0 r1 lr. */
Next scenario_runEffectStateJumptable_80039AA(void) {
    u32 lr_save = LR;
    dispatch_scenario_effect(R2, R3, R4, R6, R8, R9, R10, R11, R12);
    LR = lr_save;
    RETURN_TO_CALLER();
}

/* ── Is_eScenarioEffectState2000780_Initialized ── */
/* First byte of the scenario effect state: nonzero once the effect has been initialized. */
static u32 scenario_effect_initialized_flag(void) {
    return eScenarioEffectState2000780[0];
}

/* Is_eScenarioEffectState2000780_Initialized() -> Z set if not initialized,
 * r1 = address of the scenario effect state */
Next Is_eScenarioEffectState2000780_Initialized(void) {
    u32 initialized = scenario_effect_initialized_flag();
    R1 = A_eScenarioEffectState2000780;
    SET_FLAGS_NZ(initialized);
    RETURN_TO_CALLER();
}

/* ── e_scenarioEffectStateIdIs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_Is_eScenarioEffectState2000780_Initialized_result;
/* register form: generated wrapper: Is_eScenarioEffectState2000780_Initialized has no typed C interface yet */
static inline call_Is_eScenarioEffectState2000780_Initialized_result call_Is_eScenarioEffectState2000780_Initialized(void) {
    GUEST_CALL(Is_eScenarioEffectState2000780_Initialized);
    return (call_Is_eScenarioEffectState2000780_Initialized_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* True (1) if the scenario effect state is initialized and its ID byte equals id. */
static u32 scenario_effect_state_id_is(u32 id) {
    if (call_Is_eScenarioEffectState2000780_Initialized().z)    /* Z set: no effect state active */
        return 0;

    /* byte 1 of eScenarioEffectState2000780 is the effect's ID */
    return byte_2000781 == id;
}

/* e_scenarioEffectStateIdIs(r0 = effect ID) -> Z clear if that effect state is active
 * (r1 is left as Is_eScenarioEffectState2000780_Initialized sets it) */
Next e_scenarioEffectStateIdIs(void) {
    R0 = scenario_effect_state_id_is(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_ClearEStruct2001010_8003A58 ── */
/* Size of the battle work area eStruct2001010, in bytes. */
enum { ESTRUCT2001010_SIZE_BYTES = 0x48 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 EndPointer; u32 Remaining; } call_ZeroFillByWord_result_battle_ClearEStruct2001010_8003A58;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_battle_ClearEStruct2001010_8003A58 call_ZeroFillByWord_battle_ClearEStruct2001010_8003A58(u32 buffer_addr, u32 size_bytes) {
    R0 = buffer_addr;
    R1 = size_bytes;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_battle_ClearEStruct2001010_8003A58){ R2, R3 };
}

/* Clear the battle state struct eStruct2001010 by zero-filling it word by word.
 * The original preserves r4-r7 and lr, so this function writes no result registers. */
static void clear_battle_estruct2001010(void) {
    call_ZeroFillByWord_battle_ClearEStruct2001010_8003A58(A_eStruct2001010, ESTRUCT2001010_SIZE_BYTES);
}

/* battle_ClearEStruct2001010_8003A58(lr) -> (r4, r5, r7 unchanged) */
Next battle_ClearEStruct2001010_8003A58(void) {
    clear_battle_estruct2001010();
    RETURN_TO_CALLER();
}

/* ── initMinigameEffect_8003a64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result_initMinigameEffect_8003a64;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_initMinigameEffect_8003a64 call_ZeroFillByWord_initMinigameEffect_8003a64(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_initMinigameEffect_8003a64){ R2, R3 };
}

/* initMinigameEffect_8003a64: clears the effect state block, stores the effect index
 * (low byte of the argument), and copies that effect's 16-byte table entry into it.
 * The final ADD sets C and V, so its operands are returned for the adapter. */

MinigameEffectResult init_minigame_effect(u32 effect_arg) {
    u8 effect_index = effect_arg;
    u32 table_offset = effect_index * 0x10;
    Rec_init_minigame_effect_table_entry *table_entry;
    MinigameEffectResult res;

    call_ZeroFillByWord_initMinigameEffect_8003a64(A_eStruct2001010, 0x48);

    eStruct2001010.Unk_01 = effect_index;

    table_entry = G(Rec_init_minigame_effect_table_entry, A_off_80039F8 + table_offset);
    eStruct2001010.Unk_04 = table_entry->unk_08;
    eStruct2001010.Unk_02 = table_entry->unk_0C;
    eStruct2001010.Unk_00 = 1;
    eStruct2001010.Unk_03 = 1;

    res.r0 = 1;
    res.r1 = 0x10;
    res.add_lhs = A_off_80039F8;
    res.add_rhs = table_offset;
    return res;
}

/* initMinigameEffect_8003a64: r0 = effect argument; returns r0 = 1, r1 = 0x10.
 * Flags: C and V come from the ADD, N and Z from the MOV of 1. */
Next initMinigameEffect_8003a64(void) {
    MinigameEffectResult res = init_minigame_effect(R0);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_ADD(res.add_lhs, res.add_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── endMinigameEffectMaybe_8003a90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByWord_result_endMinigameEffectMaybe_8003a90;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_endMinigameEffectMaybe_8003a90 call_ZeroFillByWord_endMinigameEffectMaybe_8003a90(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_endMinigameEffectMaybe_8003a90){ R1, R2, R3 };
}

/* Calls a minigame's custom end handler (guest code at `handler`). The original sets
 * r0 = handler, r1 = 0x10, r5 = state base and r7 = table entry before the call, with C/V
 * from adding the entry offset to the table base and N/Z from testing the handler. Returns
 * the r5 the handler leaves behind, because the original clears memory at that pointer next.
 * The original's pop restores r4-r7 afterwards, so they are put back here. */
/* register form: the handler is guest code that reads r0, r1, r5, r7 and the flags as
 * inputs, and the original restores r4-r7 when the function returns */
static Struct2001010 *call_custom_end_handler(u32 handler, u32 state_base, u32 table_entry) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = 0x10;
    R5 = state_base;
    R7 = table_entry;
    SET_FLAGS_ADD(A_off_80039F8, table_entry - A_off_80039F8);
    SET_FLAGS_NZ(handler);
    GUEST_CALL_ADDR(handler);

    Struct2001010 *handler_r5 = G(Struct2001010, R5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return handler_r5;
}

/* Runs the minigame's custom end handler from its table entry (if it has one), then
 * clears the minigame state block. The block pointer is whatever r5 the handler left. */
static void end_minigame_effect(void) {
    u32 slot = eStruct2001010.Unk_01;
    const Rec_off_80039F8 *table_entry = &off_80039F8[slot];
    u32 end_handler = table_entry->unk_04;
    Struct2001010 *clear_base = &eStruct2001010;

    if (end_handler != 0)
        clear_base = call_custom_end_handler(end_handler, A_eStruct2001010, (uintptr_t)table_entry);

    call_ZeroFillByWord_endMinigameEffectMaybe_8003a90((uintptr_t)clear_base, 0x48);
}

/* endMinigameEffectMaybe_8003a90: 08003A90-08003AB2 THUMB, bn6f asm00_1.s:1695
 * The original's push/pop of r4-r7 is not reproduced; the helper restores those registers. */
Next endMinigameEffectMaybe_8003a90(void) {
    end_minigame_effect();
    RETURN_TO_CALLER();
}

/* ── zeroFill_8003AB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 dest_after_fill, control_after_fill, scratch_after_fill; bool c, v; } call_ZeroFillByWord_result_zeroFill_8003AB2;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_8003AB2 call_ZeroFillByWord_zeroFill_8003AB2(u32 dest, u32 byte_count) {
    R0 = dest;
    R1 = byte_count;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_8003AB2){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size in bytes of the work area at eStruct2001010. */
#define STRUCT_2001010_SIZE 0x48

/* Clear the eStruct2001010 work area, unless its byte Unk_02 is already nonzero,
 * then set its byte Unk_03.
 * The C/V flags and the fill's leftover values are left as the fill leaves them
 * (or untouched if the clear is skipped). */
void init_struct_2001010(void) {
    if (eStruct2001010.Unk_02 == 0)
        call_ZeroFillByWord_zeroFill_8003AB2(A_eStruct2001010, STRUCT_2001010_SIZE);

    eStruct2001010.Unk_03 = 1;
}

/* zeroFill_8003AB2() */
Next zeroFill_8003AB2(void) {
    init_struct_2001010();
    RETURN_TO_CALLER();
}

/* ── e_setFlag3 ── */
/*
 * e_setFlag3: Sets flag byte 3 in the event/state structure.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08003ACA-08003AD4
 * THUMB, bn6f asm00_1.s:1763). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_setFlag3_typed) */
static Next L_e_setFlag3(void) {
#define SAVE do { R0 = r0; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08003ACA: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08003ACC: ldr r5, off_8003B40 // =eStruct2001010 */
    r5 = A_eStruct2001010;
    /* 08003ACE: mov r0, #1 */
    r0 = 1;
    /* 08003AD0: strb r0, [r5,#0x3] // (byte_2001013 - 0x2001010) */
    ST8(r5 + (A_byte_2001013 - 0x2001010), r0);
    /* 08003AD2: pop {r4-r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void e_setFlag3_typed(void) {
    u32 return_address = LR;
    run(L_e_setFlag3);
    LR = return_address;
}

/*
 * e_setFlag3() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next e_setFlag3(void) {
    e_setFlag3_typed();
    return DONE;
}

/* ── e_setFlag2001010Bit7 ── */
/* Bit 7 of the status byte at eStruct2001010. */
enum { FLAG2001010_BIT7 = 0x80 };

/* Set bit 7 of the flag byte at eStruct2001010 if the byte is nonzero.
 * Returns FLAG2001010_BIT7 after setting the bit. If the byte is zero, nothing is written
 * and current_value is returned unchanged. */
static u32 set_flag2001010_bit7(u32 current_value) {
    u8 flags = eStruct2001010.Unk_00;
    if (flags == 0)
        return current_value;
    eStruct2001010.Unk_00 = flags | FLAG2001010_BIT7;
    return FLAG2001010_BIT7;
}

/* e_setFlag2001010Bit7(lr = return address) -> r1 = r1 or 0x80.
 * The original's pop restores the caller's fifth register, so the adapter does not write it. */
Next e_setFlag2001010Bit7(void) {
    R1 = set_flag2001010_bit7(R1);
    RETURN_TO_CALLER();
}

/* ── event_ackNewFlagByte_8003AEA ── */
/* Mask that clears the new-flag bit (bit 7) of the flag byte. */
#define NEW_FLAG_ACK_MASK 0x7F

/* Acknowledge the new-flag event: clear bit 7 of the flag byte at eStruct2001010.
 * Returns the mask used, which the original leaves in r1. */
u32 ack_new_flag_byte(void) {
    u8 flags = eStruct2001010.Unk_00;
    eStruct2001010.Unk_00 = flags & NEW_FLAG_ACK_MASK;
    return NEW_FLAG_ACK_MASK;
}

/* event_ackNewFlagByte_8003AEA(lr) -> r1 */
Next event_ackNewFlagByte_8003AEA(void) {
    R1 = ack_new_flag_byte();
    RETURN_TO_CALLER();
}

/* ── object_dispatchByType_8003AFA ── */
/* Calls through a code address read from a table. C cannot express the
 * guest-level indirect branch (mov lr, pc; bx rN), so the guest registers
 * are set here. The original pops r4-r7 on every path, so their entry
 * values are restored after the callee returns. */
/* register form: indirect call through a code address; saves and restores r4-r7 */
static void call_dispatch_entry(u32 entry, u32 table_entry, u32 struct_addr) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = entry;
    R1 = 0x10;
    R5 = struct_addr;
    R7 = table_entry;
    GUEST_CALL_ADDR(entry);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* If the object-dispatch state byte is non-zero and bit 7 is clear, call the
 * handler for the current object type. Each type table entry is 0x10 bytes
 * and begins with the handler's code address. */
void dispatch_object_by_type(void) {
    u8 state = eStruct2001010.Unk_00;
    if (state == 0 || (state & 0x80) != 0)
        return;

    u8 object_type = byte_2001011;
    const Rec_off_80039F8 *table_entry = &off_80039F8[object_type];
    u32 handler = table_entry->unk_00;

    call_dispatch_entry(handler, (u32)(uintptr_t)table_entry, A_eStruct2001010);
}

/* object_dispatchByType_8003AFA (0x08003AFA): dispatch the current object's handler */
Next object_dispatchByType_8003AFA(void) {
    dispatch_object_by_type();
    RETURN_TO_CALLER();
}

/* ── Is_eStruct2001010_Initialized ── */
/* Returns the init flag byte of eStruct2001010 (0 means not yet initialized). */
static u32 read_eStruct2001010_init_flag(void) {
    return eStruct2001010.Unk_00;
}

/* Is_eStruct2001010_Initialized: r1 = &eStruct2001010, r0 = init flag, nz = flag test.
 * Returns the address in r1 and sets flags from the flag byte (TST r0, r0). */
Next Is_eStruct2001010_Initialized(void) {
    R1 = A_eStruct2001010;
    R0 = read_eStruct2001010_init_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_isIdMatch ── */
/*
 * e_isIdMatch: Returns TRUE only if eStruct2001010 is initialized and its byte at offset 1 equals the given id.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08003B24-08003B4C THUMB, bn6f asm00_1.s:1847). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_isIdMatch_typed) */
static Next L_e_isIdMatch(void) {
#define SAVE do { R0 = r0; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08003B24: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08003B26: mov r7, r0 */
    r7 = ADDS(r0, 0);
    /* 08003B28: mov r4, #0 */
    r4 = 0;
    /* 08003B2A: bl Is_eStruct2001010_Initialized */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8003B2E | 1u; CALL_LEAF(Is_eStruct2001010_Initialized, 0x8003B2E); SYNC_CHECK(0x8003B2E, R4, R5, R6, R7); lr = LR; nz = cpu.nz; RET_ASSERT(0x8003B2E); }
    /* 08003B2E: beq loc_8003B3A */
    if (COND_EQ) goto L_08003B3A;
    /* 08003B30: ldr r0, off_8003B40 // =eStruct2001010 */
    r0 = A_eStruct2001010;
    /* 08003B32: ldrb r0, [r0,#0x1] // (byte_2001011 - 0x2001010) */
    r0 = LD8(r0 + (A_byte_2001011 - 0x2001010));
    /* 08003B34: cmp r0, r7 */
    if (r0 != r7) goto L_08003B3A;
    /* 08003B36: bne loc_8003B3A */
    /* 08003B38: mov r4, #1 */
    r4 = 1;
L_08003B3A:;
    /* 08003B3A: mov r0, r4 */
    r0 = r4;
    /* 08003B3C: tst r0, r0 */
    /* 08003B3E: pop {r4-r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void e_isIdMatch_typed(u32 id) {
    R0 = id;
    u32 return_address = LR;
    run(L_e_isIdMatch);
    LR = return_address;
}

/*
 * e_isIdMatch(r0 = id) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next e_isIdMatch(void) {
    e_isIdMatch_typed(R0);
    return DONE;
}

/* ── SpawnOWPlayerObject ── */
#define OW_PLAYER_OBJECT_SIZE  0xC8
#define OW_PLAYER_OBJECT_INUSE 9    /* header flags of a freshly spawned object */

typedef struct {
    u32 r0;          /* 0 if spawned, else the type argument unchanged */
    OWPlayerObject *object;      /* address of the new object, or 0 if every slot is taken */
    u32 cv_lhs;      /* operands of an addition that yields the final C and V flags */
    u32 cv_rhs;
} OWPlayerSpawn;

/* Claim the first free overworld player object slot and initialize it with its
 * type, parameter word and position. Slot n is marked by bit (31 - n) of the
 * active-object bitfield. */
static OWPlayerSpawn spawn_ow_player_object(u32 type, u32 x, u32 y, u32 z, u32 param,
                                            bool overflow_in) {
    u32 active = eActiveOWPlayerObjectBitfield;
    u32 slot_bit = 0x80000000u;
    u32 object = A_eOWPlayerObject;

    while (active & slot_bit) {
        slot_bit >>= 1;
        object += OW_PLAYER_OBJECT_SIZE;
        if (object >= A_eOWPlayerObjectEnd) {
            /* No free slot: C set, V clear */
            OWPlayerSpawn full = { type, 0, 0xFFFFFFFFu, 1 };
            return full;
        }
    }

    eActiveOWPlayerObjectBitfield = active | slot_bit;
    ST8(object, OW_PLAYER_OBJECT_INUSE);
    ST8(object + 1, type);
    ST32(object + 0x1C, x);
    ST32(object + 0x20, y);
    ST32(object + 0x24, z);
    ST32(object + 4, param);
    ST32(object + 8, 0);            /* reset the object's state */

    /* C is clear. V is left as it was if the first slot was free (no bounds
     * compare ran), and is clear otherwise. */
    OWPlayerSpawn spawned = { 0, G(OWPlayerObject, object), 0, 0 };
    if (object == A_eOWPlayerObject) {
        spawned.cv_lhs = 0x7FFFFFFFu;    /* adding 1 to this overflows, adding 0 does not */
        spawned.cv_rhs = overflow_in;
    }
    return spawned;
}

/* SpawnOWPlayerObject(r0 = type, r1 = x, r2 = y, r3 = z, r4 = param) -> r5 = object, r0, flags */
Next SpawnOWPlayerObject(void) {
    OWPlayerSpawn spawn = spawn_ow_player_object(R0, R1, R2, R3, R4, OVERFLOW_FLAG() != 0);
    R0 = spawn.r0;
    R5 = (u32)(uintptr_t)spawn.object;
    SET_FLAGS_ADD(spawn.cv_lhs, spawn.cv_rhs);   /* C and V */
    SET_FLAGS_NZ(0);                             /* both paths end on a MOV of 0 */
    RETURN_TO_CALLER();
}

/* ── FreeOWPlayerObject ── */
/* register form: the generated wrapper of sprite_makeUnscalable sets only r5, but
 * the new bitmask must be in r2 at the call, because the callee can leave it there
 * as this function's r2 result. r0 and r1 also hold the original's values. */
static void make_sprite_unscalable_with_regs(u32 object, u32 slot_bit, u32 active_objects) {
    R0 = slot_bit;
    R1 = 0;
    R2 = active_objects;
    R5 = object;
    GUEST_CALL(sprite_makeUnscalable);
}

/* Release an overworld player object: free its slot in the active-object
 * bitmask, clear its header flags and make its sprite unscalable.
 * `object` is the address of the object's header. */
static void free_ow_player_object(u32 object) {
    /* Slot N owns bit (31 - N). The original's register shift yields 0 for
     * counts of 32 or more, so no slot bit is cleared then. */
    u8 list_index = LD8(object + oObjectHeader_ListIndex);
    u32 slot_bit = list_index < 32 ? 0x80000000u >> list_index : 0;
    u32 active_objects = LD32(A_eActiveOWPlayerObjectBitfield) & ~slot_bit;

    ST32(A_eActiveOWPlayerObjectBitfield, active_objects);
    ST8(object + oObjectHeader_Flags, 0);

    make_sprite_unscalable_with_regs(object, slot_bit, active_objects);
}

/* FreeOWPlayerObject(r5 = player object header) */
Next FreeOWPlayerObject(void) {
    free_ow_player_object(R5);
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOWPlayerObject_8003BA2 ── */
/* Iterate over every OW player object slot (eOWPlayerObject array).
 * Active slots run their update routine through the off_8003B48 jump table, selected
 * by the routine-id byte at object+1. While the battle is paused (gameState flag),
 * only objects carrying OBJECT_FLAG_PAUSE_UPDATE keep updating.
 *
 * register form: the routines are dispatched through a jump table (`ldr r0,[table,id*4];
 * bx r0`) so no typed wrapper exists. They are raw GBA code that reads its arguments
 * (function ptr, table offset, object pointer, game state ptr, alliance ptr, misc ptr)
 * directly from R0-R7 of the guest register file. R4/R6 are set once from the caller's
 * R8/R12 before the loop (matching the prologue's movs) and flow through to callees.
 * All callee-saved registers and the caller's R8/R9/R12 are restored before returning,
 * replicating the original's push {r4-r6} … pop sequence. */
static void try_update_ow_players(Toolkit *toolkit, u32 entryR8, u32 entryR12) {
    /* Save the registers that the loop and callees will modify */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 savedR8 = R8, savedR9 = R9, savedR12 = R12;

    u32 object = A_eOWPlayerObject;
    u32 tableAddr = A_off_8003B48;
    u32 endAddr = A_eOWPlayerObjectEnd;

    /* Park the caller's R8/R12 in R4/R6 for the callees (matches `mov r4,r8; mov r6,r12`) */
    R4 = entryR8;
    R6 = entryR12;

    while (object < endAddr) {
        u8 flags = LD8(object + oObjectHeader_Flags);

        if (flags & OBJECT_FLAG_ACTIVE) {
            GameState *gameState = G(GameState, LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr));
            bool paused = (LD8((u32)(uintptr_t)gameState + oGameState_BattlePaused) != 0);

            /* Skip if battle is paused and object doesn't opt into pause-update */
            if (!paused || (flags & OBJECT_FLAG_PAUSE_UPDATE)) {
                u8 routineId = LD8(object + 1);        /* update-routine id at +0x1 */
                u32 tableOffset = (u32)routineId << 2; /* byte offset into word table */
                u32 funcPtr = LD32(tableAddr + tableOffset);

                /* Set up callee's register-file arguments */
                R0 = funcPtr;
                R1 = tableOffset;
                R5 = object;
                R7 = (u32)(uintptr_t)gameState;
                /* R4, R6 retain their current values (callee-saved pass-through) */

                GUEST_CALL_ADDR(funcPtr);
            }
        }

        object += oOWPlayerObject_Size;
    }

    /* Restore callee-saved registers and the caller's R8/R9/R12 (the original's
     * pop {r4-r6}; mov r8,r4; mov r9,r5; mov r12,r6; pop {r4-r7,pc}) */
    R4 = savedR4; R5 = savedR5; R6 = savedR6; R7 = savedR7;
    R8 = savedR8; R9 = savedR9; R12 = savedR12;
}

/* TryUpdateEachOWPlayerObject_8003BA2(r8, r9, r10 = toolkit, r11, r12) -> ()
 * Returns with R8/R9/R12 restored to entry, R4-R7 preserved, R0/R1/R3/LR clobbered,
 * R2/R10/R11 passed through from callees. */
Next TryUpdateEachOWPlayerObject_8003BA2(void) {
    try_update_ow_players(G(Toolkit, R10), R8, R12);
    RETURN_TO_CALLER();
}

/* ── owMapObject_renderAll_8003BF4 ── */
/* Overworld object layout (offsets as in the original asm). */
#define OWOBJ_STRIDE    0xC8  /* bytes per entry in the overworld object list        */
#define OWOBJ_POSITION  0x1C  /* world position, input to the sprite projection      */
#define OWOBJ_SPRITE    0x90  /* sprite/OAM state that follows each object           */
#define OWOBJ_QUEUE_CNT 0x24  /* +0x24 into the sprite state: queued OAM piece count */

#define OW_FLAG_ACTIVE  0x01  /* object is taking part (bit 0 of the flag byte)      */
#define OW_FLAG_VISIBLE 0x02  /* OBJECT_FLAG_VISIBLE in the disassembly's enum       */

/* register form: calls sprite_projectAndCull outside this file, which has no typed C interface yet.
 * The owning object is also passed in r5, which the original keeps live across the call. */
static void sprite_project_and_cull(u32 position, OWPlayerObject *object) {
    R0 = position;
    R5 = (u32)(uintptr_t)object;
    GUEST_CALL(sprite_projectAndCull);
}

/* register form: calls sprite_ensureGfxResident outside this file, which has no typed C interface yet.
 * It also reads the owning object from r5, as in the original. */
static void sprite_ensure_gfx_resident(u32 slot, OWPlayerObject *object) {
    R0 = slot;
    R5 = (u32)(uintptr_t)object;
    GUEST_CALL(sprite_ensureGfxResident);
}

/* register form: calls sprite_queueFramePieces outside this file, which has no typed C interface yet.
 * The sprite state to queue from is a hidden argument in r5 (the original does
 * `add r5, #0x90` immediately before the call); r0/r1 carry the other two arguments. */
static void sprite_queue_frame_pieces(u32 a, u32 b, u32 sprite) {
    R0 = a;
    R1 = b;
    R5 = sprite;
    GUEST_CALL(sprite_queueFramePieces);
}

u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_commit_sprite_queue(u32 arg, u32 list_end) {
    record_palette_count(arg);
}

/* Per-frame sprite update for the overworld object list that starts at the player.
 * The original walks r0 = 1 entry, i.e. the player object only. A visible object is
 * projected to the screen, its graphics kept in VRAM and its OAM pieces queued; a
 * hidden object forgets its queued pieces and is only re-projected while it is still
 * active (flag bit 0), so its screen position stays fresh. The pieces queued this
 * frame are committed at the end. */
void update_overworld_player_sprites(void) {
    u32 object = A_eOWPlayerObject;

    for (u32 i = 0; i < 1; i++, object += OWOBJ_STRIDE) {  /* count hard-coded to 1 */
        u8 flags = LD8(object);

        if (flags & OW_FLAG_VISIBLE) {
            sprite_project_and_cull(object + OWOBJ_POSITION, G(OWPlayerObject, object));
            sprite_ensure_gfx_resident(0, G(OWPlayerObject, object));
            sprite_queue_frame_pieces(2, 0x60, object + OWOBJ_SPRITE);  /* original's draw arguments */
        } else {
            /* Hidden: drop anything still queued for this object. */
            ST32(object + OWOBJ_SPRITE + OWOBJ_QUEUE_CNT, 0);

            if (flags & OW_FLAG_ACTIVE)
                sprite_project_and_cull(object + OWOBJ_POSITION, G(OWPlayerObject, object));
        }
    }

    /* object now points just past the walked list, as the original's r5 does here. */
    call_commit_sprite_queue(0, object);
}

/* owMapObject_renderAll_8003BF4(): no results in registers. r4-r7 and r8/r9/r12 are returned exactly as
 * the caller left them (the original pushes and pops them); save them here because the
 * guest calls above pass hidden arguments through r5 and may clobber the set. */
Next owMapObject_renderAll_8003BF4(void) {
    u32 keep_r4 = R4, keep_r5 = R5, keep_r6 = R6, keep_r7 = R7, keep_r8 = R8,
        keep_r9 = R9, keep_r12 = R12;
    update_overworld_player_sprites();
    R4 = keep_r4, R5 = keep_r5, R6 = keep_r6, R7 = keep_r7, R8 = keep_r8,
        R9 = keep_r9, R12 = keep_r12;
    RETURN_TO_CALLER();
}

/* ── battle_resetSpritePaletteCount_8003C70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_resetSpritePaletteCount_8003C70(u32 slot) {
    record_palette_count(slot);
}

/* Reset the sprite palette count for group slot 0.
 * The original calls sprite_recordPaletteCountToGroupSlot with r0 = 0. */
void reset_sprite_palette_count(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_resetSpritePaletteCount_8003C70(0);
}

/* battle_resetSpritePaletteCount_8003C70(lr) -> - */
Next battle_resetSpritePaletteCount_8003C70(void) {
    reset_sprite_palette_count();
    RETURN_TO_CALLER();
}

/* ── sub_8003C7A ── */
/*
 * sub_8003C7A: Proposed name: ow_playerObject_clearSlotField_8003C7A. Clears a word field at offset 0xB4 in the
 * overworld player object slot array.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08003C7A-08003E18 THUMB, bn6f asm00_1.s:2086). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8003C7A_typed) */
static Next L_sub_8003C7A(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 08003C7A: mov r0, #0 */
    r0 = 0;
    /* 08003C7C: ldr r3, off_8003C94 // =eOWPlayerObject */
    r3 = A_eOWPlayerObject;
L_08003C7E:;
    /* 08003C7E: mov r1, r3 */
    r1 = r3;
    /* 08003C80: add r1, #0x90 */
    r1 = r1 + 0x90;
    /* 08003C82: mov r2, #0 */
    r2 = 0;
    /* 08003C84: str r2, [r1,#0x24] */
    ST32(r1 + 0x24, r2);
    /* 08003C86: add r3, #0xc8 */
    r3 = r3 + 0xC8;
    /* 08003C88: add r0, #1 */
    r0 = r0 + 1;
    /* 08003C8A: cmp r0, #1 */
    if ((s32)r0 < (s32)1) goto L_08003C7E;
    /* 08003C8C: blt loc_8003C7E */
    /* 08003C8E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8003C7A_typed(void) {
    u32 return_address = LR;
    run(L_sub_8003C7A);
    LR = return_address;
}

/*
 * sub_8003C7A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8003C7A(void) {
    sub_8003C7A_typed();
    return DONE;
}

/* ── battleObject_projectAndQueueSprites_8003E18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sub_80028C0(u32 slot) {
    record_palette_count(slot);
}

/* Sprite update pass over the battle object list.
 *
 * byte_2036778: number of object slots to visit.
 * object_PtrPairs: address of an array of object pointers.
 *
 * For each object, status byte at offset 0:
 *   bit 1 set -> fully drawn: project/cull (transform at +0x34), ensure gfx resident,
 *                 queue frame pieces (piece list at +0x90).
 *   bit 1 clear -> zero the piece counter (+0x90+0x24); if bit 0 is set, still
 *                 project/cull so its transform stays up to date.
 * After the loop, the palette count is recorded for group slot 1 to finalize the frame. */

/* --- Helpers for sprite calls through literal-pool addresses --- */

static void call_project_and_cull(u32 transform_ptr, u32 obj) {
    /* register form: sprite_projectAndCull has no generated wrapper;
       args passed in R0 and R5 via GUEST_CALL_ADDR */
    R0 = transform_ptr;
    R5 = obj;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);
}

static void call_ensure_gfx_resident(u32 obj) {
    /* register form: sprite_ensureGfxResident has no generated wrapper;
       args passed in R0 and R5 via GUEST_CALL_ADDR */
    R0 = 1;
    R5 = obj;
    GUEST_CALL_ADDR(A_sprite_ensureGfxResident + 1);
}

static void call_queue_frame_pieces(u32 piece_list) {
    /* register form: sprite_queueFramePieces has no generated wrapper;
       args passed in R0, R1 and R5 via GUEST_CALL_ADDR */
    R0 = 2;
    R1 = 0x40;
    R5 = piece_list;
    GUEST_CALL_ADDR(A_sprite_queueFramePieces + 1);
}

/* --- Main logic --- */

/* Register-free pass over the object table: project and queue each object
 * according to its status bits, then finalize the frame. */
static void sprite_update_pass(void) {
    u32 object_count = byte_2036778;
    u32 *slot_addr = object_PtrPairs;

    for (u32 i = 0; i < object_count; i++) {
        u8 *object = G(u8, *slot_addr);
        u32 status_flags = *object;
        slot_addr += 1;

        if (status_flags & 2) {
            /* fully visible: project, load gfx, queue sprite pieces */
            call_project_and_cull((u32)(uintptr_t)object + 0x34, (u32)(uintptr_t)object);      /* 0x34: transform */
            call_ensure_gfx_resident((u32)(uintptr_t)object);
            call_queue_frame_pieces((u32)(uintptr_t)object + 0x90);            /* 0x90: piece list */
        } else {
            /* not drawn: clear the queued piece count (piece list + 0x24).
               No oBattleObject_ name for this offset was in the supplied list,
               so it stays a named address; replace with the field name if one exists. */
            u32 *piece_count_addr = G(u32, (u32)(uintptr_t)object + 0x90 + 0x24);
            *piece_count_addr = 0;
            /* if bit 0 still set, keep its transform projected/culled */
            if (status_flags & 1)
                call_project_and_cull((u32)(uintptr_t)object + 0x34, (u32)(uintptr_t)object);
        }
    }

    /* finalize this update pass */
    call_sub_80028C0(1);
}

void update_sprites(void) {
    /* register form: the sprite callees clobber r4-r9 and r12, but the caller expects
       them unchanged, so they are saved here and restored after the pass. This
       preservation has no C form, so this function stays a register-form function. */
    u32 keep_4 = R4, keep_5 = R5, keep_6 = R6, keep_7 = R7;
    u32 keep_8 = R8, keep_9 = R9, keep_12 = R12;

    sprite_update_pass();

    R4  = keep_4;
    R5  = keep_5;
    R6  = keep_6;
    R7  = keep_7;
    R8  = keep_8;
    R9  = keep_9;
    R12 = keep_12;
}

/* battleObject_projectAndQueueSprites_8003E18 -> (void); clobbers r0-r2, r3, flags, lr; preserves r4-r9, r10-r12 */
Next battleObject_projectAndQueueSprites_8003E18(void) {
    update_sprites();
    RETURN_TO_CALLER();
}

/* ── scene_perFrame_paletteGroupRecordInit_8003E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_scene_perFrame_paletteGroupRecordInit_8003E98(u32 slot) {
    record_palette_count(slot);
}

/* Record the current sprite palette count in group slot 1 for this frame. */
void init_frame_palette_group_record(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_scene_perFrame_paletteGroupRecordInit_8003E98(1);
}

Next scene_perFrame_paletteGroupRecordInit_8003E98(void) {
    init_frame_palette_group_record();
    RETURN_TO_CALLER();
}

/* ── battle_renderObjectSprites_8004218 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 has no typed C interface yet */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_renderObjectSprites_8004218(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_recordPaletteCountToGroupSlot_80028C0);
}

/* Object table walked by the battle renderer: a count byte and a list of object pointers. */
#define OBJ_FLAG_VISIBLE     0x02   /* fully drawn: project, load gfx, queue frame pieces */
#define OBJ_FLAG_PROJECT     0x01   /* hidden but still projected/culled */
#define OBJ_SPRITE_OFFSET    0x34   /* projection data inside the object */
#define OBJ_FRAME_OFFSET     0x90   /* frame/piece data inside the object */
#define FRAME_PIECE_PTR      0x24   /* cleared when the object is not drawn */

/* Save/restore of the registers the original's epilogue restores (r4-r9, r12). */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r12; } SavedRegs;

static SavedRegs save_regs(void) {
    /* register form: snapshot of the callee-saved registers the original restores on exit */
    SavedRegs s = { R4, R5, R6, R7, R8, R9, R12 };
    return s;
}

static void restore_regs(SavedRegs s) {
    /* register form: the original pops these back, undoing whatever the callees left there */
    R4 = s.r4; R5 = s.r5; R6 = s.r6; R7 = s.r7; R8 = s.r8; R9 = s.r9; R12 = s.r12;
}

/* Project/cull a hidden object. Returns r3 as the callee leaves it. */
static u32 project_and_cull(u32 obj, u32 flags, u32 r3) {
    /* register form: called through a code address, takes the object in r5 and its
       r3 result survives to the caller's outputs */
    SavedRegs saved = save_regs();
    R0 = obj + OBJ_SPRITE_OFFSET;
    R1 = A_sprite_projectAndCull + 1;
    R2 = flags;
    R3 = r3;
    R5 = obj;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);
    u32 r3_out = R3;
    restore_regs(saved);
    return r3_out;
}

/* Fully draw a visible object: project it, make its graphics resident and queue its
 * frame pieces. Returns r3 as the last callee leaves it. */
static u32 draw_visible_object(u32 obj, u32 flags) {
    /* register form: called through code addresses, the object is passed in r5 (kept
       across the first two calls) and the final r3 survives to the caller's outputs */
    SavedRegs saved = save_regs();
    R0 = obj + OBJ_SPRITE_OFFSET;
    R1 = A_sprite_projectAndCull + 1;
    R2 = flags;
    R3 = 2;
    R5 = obj;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);

    R0 = 3;
    R1 = A_sprite_ensureGfxResident + 1;
    GUEST_CALL_ADDR(A_sprite_ensureGfxResident + 1);

    R0 = 2;
    R1 = 0x40;
    R2 = A_sprite_queueFramePieces + 1;
    R5 = obj + OBJ_FRAME_OFFSET;
    GUEST_CALL_ADDR(A_sprite_queueFramePieces + 1);
    u32 r3_out = R3;
    restore_regs(saved);
    return r3_out;
}

/* Render every battle object in the list, then record the palette count for group 3.
 * Returns the r3 value the original leaves behind (entry r3 if the list is empty). */
u32 render_object_sprites(u32 r3) {
    s32 count = dword_203CA7C;
    u32 *entry = dword_203A010;

    for (s32 i = 0; i < count; i++, entry += 1) {
        Rec_render_object_sprites_obj *obj = G(Rec_render_object_sprites_obj, *entry);
        u32 flags = obj->unk_00;

        if (flags & OBJ_FLAG_VISIBLE) {
            r3 = draw_visible_object((u32)(uintptr_t)obj, flags);
        } else {
            /* not drawn this frame: drop its queued frame pieces */
            obj->unk_B4 = 0;
            r3 = 1;
            if (flags & OBJ_FLAG_PROJECT)
                r3 = project_and_cull((u32)(uintptr_t)obj, flags, 1);
        }
    }

    call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_renderObjectSprites_8004218(3);
    return r3;
}

/* battle_renderObjectSprites_8004218(r3 passed through if no objects) -> r3 */
Next battle_renderObjectSprites_8004218(void) {
    R3 = render_object_sprites(R3);
    RETURN_TO_CALLER();
}

/* ── sprite_finalizeBattleSpriteGroupQueue_8004298 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finalizeBattleSpriteGroupQueue_8004298(u32 slot) {
    record_palette_count(slot);
}

/* Byte slot of the battle sprite group's palette count in the per-group counter array. */
enum { BATTLE_GROUP_PALETTE_COUNT_SLOT = 3 };

/* Queues the battle sprite group's palette count into its slot and finishes the queue. */
void finalize_battle_sprite_group_queue(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finalizeBattleSpriteGroupQueue_8004298(BATTLE_GROUP_PALETTE_COUNT_SLOT);
}

/* sprite_finalizeBattleSpriteGroupQueue_8004298: 08004298-080042A6 THUMB
 *   inputs:  lr
 *   outputs: -
 *   clobbers: nz r0 r1 r2 lr
 *   preserved: - */
Next sprite_finalizeBattleSpriteGroupQueue_8004298(void) {
    finalize_battle_sprite_group_queue();
    RETURN_TO_CALLER();
}

/* ── sub_80042A6 ── */
/* Clear the 0x24 field of up to 0x20 battle-object slots, starting at slot `slot`.
 * Each slot is 0xD8 bytes; the field sits at base + 0x90 + 0x24. Always runs at least once. */
static void clear_battle_object_field(u32 slot, u32 base) {
    do {
        ST32(base + 0x90 + 0x24, 0);
        base += 0xD8;
        slot++;
    } while ((s32)slot < 0x20);
}

/* sub_80042A6(r0 = first slot, r3 = slot array base) -> no outputs */
Next sub_80042A6(void) {
    clear_battle_object_field(R0, R3);
    RETURN_TO_CALLER();
}

/* ── battle_updateSprites_8004510 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_updateSprites_8004510(u32 slot) {
    record_palette_count(slot);
}

/* Sprite list of the battle scene: a count byte and an array of sprite pointers. */
#define BATTLE_SPRITE_COUNT      byte_2036830
#define BATTLE_SPRITE_LIST       byte_203F750

/* Bits of the sprite's first byte */
#define SPRITE_FLAG_PROJECT      0x01   /* only project/cull the sprite */
#define SPRITE_FLAG_DRAW         0x02   /* project, load gfx and queue the frame pieces */

#define SPRITE_FRAME_OFFSET      0x80   /* frame-piece block inside the sprite */
#define SPRITE_POSITION_OFFSET   0x34   /* projection data inside the sprite */
#define FRAME_PIECE_COUNT_OFFSET 0x24   /* within the frame-piece block */

/* register form: sprite_projectAndCull is reached through a code address (bx r1) and reads
 * r5 = sprite; r4-r9 and r12 are restored as the original's push/pop restores them. */
static void project_and_cull_battle_updateSprites_8004510(u32 sprite) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s8 = R8, s9 = R9, s12 = R12;
    R0 = sprite + SPRITE_POSITION_OFFSET;
    R5 = sprite;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7; R8 = s8; R9 = s9; R12 = s12;
}

/* register form: sprite_ensureGfxResident is reached through a code address (bx r1) and
 * reads r5 = sprite; r4-r9 and r12 are restored as the original's push/pop does. */
static void ensure_gfx_resident(u32 sprite) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s8 = R8, s9 = R9, s12 = R12;
    R0 = 4;
    R5 = sprite;
    GUEST_CALL_ADDR(A_sprite_ensureGfxResident + 1);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7; R8 = s8; R9 = s9; R12 = s12;
}

/* register form: sprite_queueFramePieces is reached through a code address (bx r2) and
 * reads r5 = the sprite's frame-piece block; r4-r9 and r12 are restored as the
 * original's push/pop does. */
static void queue_frame_pieces(u32 sprite) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s8 = R8, s9 = R9, s12 = R12;
    R0 = 2;
    R1 = 0x40;
    R5 = sprite + SPRITE_FRAME_OFFSET;
    GUEST_CALL_ADDR(A_sprite_queueFramePieces + 1);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7; R8 = s8; R9 = s9; R12 = s12;
}

/* register form: r3 is an output of this function; when the last sprite was neither drawn
 * nor projected, the original leaves the flag mask it last tested (1) there. */
static void leave_r3(u32 value) {
    R3 = value;
}

/* Walk the battle sprite list: drawable sprites are projected, loaded and queued for OAM;
 * the others get their frame-piece count cleared and are only projected if asked to.
 * Finally records the palette count for group slot 4. */
void update_battle_sprites(void) {
    s32 remaining = BATTLE_SPRITE_COUNT;
    u32 *entry = BATTLE_SPRITE_LIST;
    bool last_was_skipped = false;

    while (--remaining >= 0) {
        Rec_update_battle_sprites_sprite *sprite = G(Rec_update_battle_sprites_sprite, *entry);
        u32 flags = sprite->unk_00;

        if (flags & SPRITE_FLAG_DRAW) {
            project_and_cull_battle_updateSprites_8004510((u32)(uintptr_t)sprite);
            ensure_gfx_resident((u32)(uintptr_t)sprite);
            queue_frame_pieces((u32)(uintptr_t)sprite);
            last_was_skipped = false;
        } else {
            sprite->unk_A4 = 0;
            if (flags & SPRITE_FLAG_PROJECT) {
                project_and_cull_battle_updateSprites_8004510((u32)(uintptr_t)sprite);
                last_was_skipped = false;
            } else {
                last_was_skipped = true;
            }
        }
        entry += 1;
    }

    if (last_was_skipped)
        leave_r3(SPRITE_FLAG_PROJECT);

    call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_updateSprites_8004510(4);
}

/* battle_updateSprites_8004510() */
Next battle_updateSprites_8004510(void) {
    update_battle_sprites();
    RETURN_TO_CALLER();
}

/* ── sprite_finishGroup_8004590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finishGroup_8004590(u32 slot) {
    record_palette_count(slot);
}

/* Slot argument that sprite_finishGroup passes to the record routine. */
#define FINISH_GROUP_SLOT 4

/* Record the finished palette count for the group slot. */
void finish_sprite_group(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finishGroup_8004590(FINISH_GROUP_SLOT);
}

/* sprite_finishGroup_8004590(lr = return address) -> - */
Next sprite_finishGroup_8004590(void) {
    finish_sprite_group();
    RETURN_TO_CALLER();
}

/* ── dead_800459A ── */
/*
 * dead_800459A: Clears one word at offset 0xA4 in each of the 32 entries of the eT4BattleObject0 table, which
 * looks like a battle object reset loop.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800459A-080045C0 THUMB, bn6f asm00_1.s:2877). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_800459A_typed) */
static Next L_dead_800459A(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0800459A: mov r0, #0 */
    r0 = 0;
    /* 0800459C: ldr r3, off_80045B0 // =eT4BattleObject0 */
    r3 = A_eT4BattleObject0;
L_0800459E:;
    /* 0800459E: mov r1, r3 */
    r1 = r3;
    /* 080045A0: add r1, #0x80 */
    r1 = r1 + 0x80;
    /* 080045A2: mov r2, #0 */
    r2 = 0;
    /* 080045A4: str r2, [r1,#0x24] */
    ST32(r1 + 0x24, r2);
    /* 080045A6: add r3, #0xc8 */
    r3 = r3 + 0xC8;
    /* 080045A8: add r0, #1 */
    r0 = r0 + 1;
    /* 080045AA: cmp r0, #0x20 */
    if ((s32)r0 < (s32)0x20) goto L_0800459E;
    /* 080045AC: blt loc_800459E */
    /* 080045AE: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void dead_800459A_typed(void) {
    u32 return_address = LR;
    run(L_dead_800459A);
    LR = return_address;
}

/*
 * dead_800459A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_800459A(void) {
    dead_800459A_typed();
    return DONE;
}

/* ── SpawnOverworldNPCObject ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word_SpawnOverworldNPCObject(u32 address, u32 byte_count) {
    R0 = address;
    R1 = byte_count;
    GUEST_CALL(ZeroFillByWord);
}

/* Claim the first free slot in the overworld NPC table (one bit per object in
 * eActiveOverworldNPCObjectsBitfield, scanned from slot 0 = top bit), clear the
 * object's state and fill in its placement: index, x, y, z and the movement
 * word (speed/timer bytes). Returns the claimed object's address, or 0 when
 * every slot is already in use. */
static u32 spawn_overworld_npc(u32 index, u32 x, u32 y, u32 z, u32 movement) {
    u32 active = eActiveOverworldNPCObjectsBitfield;
    u32 slotBit = 0x80000000;             /* slot 0 owns the top bit */
    u32 npc = A_eOverworldNPCObject0_Flags;
    const u32 tableEnd = A_byte_2006530;  /* one past the last NPC object */

    while (active & slotBit) {            /* skip objects that are spawned */
        slotBit >>= 1;
        npc += sizeof(OverworldNPCObject);
        if (npc >= tableEnd)    /* walked past the table: it is full */
            return 0;
    }

    eActiveOverworldNPCObjectsBitfield = active | slotBit;

    /* wipe everything from the movement byte to the end of the object,
     * then fill in the header and the placement fields */
    zero_fill_by_word_SpawnOverworldNPCObject(npc + oOverworldNPCObject_MovementSpeed_MovementTimer_Undetected_06_Unk_07, 0x9C);
    ST8(npc, OBJECT_FLAG_ACTIVE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
    G(OverworldNPCObject, npc)->Index = index;
    ST32(npc + oOverworldNPCObject_X, x);
    ST32(npc + oOverworldNPCObject_Y, y);
    ST32(npc + oOverworldNPCObject_Z, z);
    G(OverworldNPCObject, npc)->MovementSpeed_MovementTimer_Undetected_06_Unk_07 = movement;
    return npc;
}

/* SpawnOverworldNPCObject(r0 = index, r1 = x, r2 = y, r3 = z, r4 = movement)
 * -> r5 = new object (0 if the table is full); r0-r4 come back unchanged. */
Next SpawnOverworldNPCObject(void) {
    u32 index = R0, x = R1, y = R2, z = R3, movement = R4;
    /* A full table returns with C/V left over from the original's
     * "slot vs. table end" compare (equal: C=1, V=0). Prime them here; a
     * successful spawn overwrites every flag inside ZeroFillByWord. */
    SET_FLAGS_CMP(0, 0);
    R5 = spawn_overworld_npc(index, x, y, z, movement);
    R0 = index, R1 = x, R2 = y, R3 = z;   /* r0-r3 die in ZeroFillByWord, r4 survives it */
    SET_FLAGS_NZ(R5);                     /* success clears Z, a full table sets it */
    RETURN_TO_CALLER();
}

/* ── FreeOverworldNPCObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_makeUnscalable_result_FreeOverworldNPCObject;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_FreeOverworldNPCObject call_sprite_makeUnscalable_FreeOverworldNPCObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_FreeOverworldNPCObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears this object's bit in the active-NPC bitfield, marks the object slot free,
 * then makes its sprite unscalable. The bit is 0x80000000 >> list index; indices of 32 or more clear it. */
static void free_overworld_npc_object(OverworldNPCObject *object) {
    u32 list_index = LD8((u32)(uintptr_t)object + oObjectHeader_ListIndex);
    u32 slot_bit = 0;
    if (list_index < 32)
        slot_bit = 0x80000000u >> list_index;

    u32 active_bits = LD32(A_eActiveOverworldNPCObjectsBitfield) & ~slot_bit;
    ST32(A_eActiveOverworldNPCObjectsBitfield, active_bits);
    ST8((u32)(uintptr_t)object + oObjectHeader_Flags, 0);

    /* register form: sprite_makeUnscalable reads the updated bitfield from r2 on entry,
     * and no wrapper parameter carries it, so r2 is set before the call. */
    R2 = active_bits;
    call_sprite_makeUnscalable_FreeOverworldNPCObject((u32)(uintptr_t)object);
}

/* FreeOverworldNPCObject: r5 = object. The original pops the saved lr at the end,
 * so the caller's return address is restored after the call clobbers LR. */
Next FreeOverworldNPCObject(void) {
    u32 return_address = LR;
    free_overworld_npc_object(G(OverworldNPCObject, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOverworldNPCObject_800461E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, v; } call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E call_TestEventFlagFromImmediate_TryUpdateEachOverworldNPCObject_800461E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the NPC update handler is reached through a jump table and takes
 * the object in r5 (and the game state in r7). A handler may overwrite the
 * registers this function has to preserve, so they are saved around the call. */
static void run_npc_handler(u32 handler, u32 table_offset, u32 npc, u32 game_state) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = handler;
    R1 = table_offset;
    R5 = npc;
    R7 = game_state;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* Run the update handler of every active overworld NPC. Nothing is updated while
 * NPC objects are disabled by their event flag. While battle-paused, only NPCs
 * marked to update during a pause are run. */
static void update_overworld_npcs(void) {
    if (!call_TestEventFlagFromImmediate_TryUpdateEachOverworldNPCObject_800461E(EVENT_NPC_OBJECTS_DISABLED >> 8,
                                         EVENT_NPC_OBJECTS_DISABLED & 0xFF).z)
        return;

    for (u32 npc = A_eOverworldNPCObjects; (s32)npc < (s32)A_byte_2006530;
         npc += oOverworldNPCObject_Size) {
        u32 flags = LD8(npc + oObjectHeader_Flags);
        if (!(flags & OBJECT_FLAG_ACTIVE))
            continue;

        u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
        if (LD8(game_state + oGameState_BattlePaused) && !(flags & OBJECT_FLAG_PAUSE_UPDATE))
            continue;

        /* the byte after the flags is the object's index into the handler table */
        u32 table_offset = (u32)LD8(npc + 1) << 2;
        u32 handler = LD32(A_off_80045BC + table_offset);
        run_npc_handler(handler, table_offset, npc, game_state);
    }
}

Next TryUpdateEachOverworldNPCObject_800461E(void) {
    update_overworld_npcs();
    RETURN_TO_CALLER();
}

/* ── npc_drawSprites_800467C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 has no typed C interface yet */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_npc_drawSprites_800467C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_recordPaletteCountToGroupSlot_80028C0);
}

enum {
    NPC_DRAW_SLOTS       = 0x10,  /* overworld NPC objects in the pool */
    NPC_DRAW_ACTIVE      = 0x01,  /* object flag: slot is in use */
    NPC_DRAW_VISIBLE     = 0x02,  /* object flag: sprite is shown */
    NPC_DRAW_POSITION    = 0x24,  /* object offset of the position to project */
    NPC_DRAW_PIECE_MASK  = 0x24,  /* sprite offset of the on-screen piece mask */
    NPC_DRAW_GFX_GROUP   = 2,     /* NPC graphics / palette group */
    NPC_DRAW_LAYER       = 2,     /* sprite layer the NPCs are queued on */
    NPC_DRAW_LIST_BIAS   = 0x60
};

/* Call a sprite routine through its code address, with the object or sprite in r5.
 * The caller's saved registers are kept across the call. */
static void call_npc_sprite_routine(u32 address, u32 r0, u32 r1, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9, saved12 = R12;
    R0 = r0;
    R1 = r1;
    R5 = object;
    GUEST_CALL_ADDR(address);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    R8 = saved8;
    R9 = saved9;
    R12 = saved12;
}

/* Cull the NPC against the camera and work out where it lands on screen. */
static void project_npc(u32 npc) {
    call_npc_sprite_routine(A_sprite_projectAndCull + 1, npc + NPC_DRAW_POSITION,
                            A_sprite_projectAndCull + 1, npc);
}

/* Draw the overworld NPCs. A visible NPC is projected, has its graphics made
 * resident and has its frame's pieces queued. An invisible one has its piece
 * mask cleared, but is still projected if its slot is active. */
static void draw_npc_sprites(void) {
    u32 npc = A_eOverworldNPCObjects;

    for (s32 slot = 0; slot < NPC_DRAW_SLOTS; slot++, npc += oOverworldNPCObject_Size) {
        u32 flags = LD8(npc);
        u32 sprite = npc + oOverworldNPCObject_SizeBeforeObjectSprite;

        if (flags & NPC_DRAW_VISIBLE) {
            project_npc(npc);
            call_npc_sprite_routine(A_sprite_ensureGfxResident + 1, NPC_DRAW_GFX_GROUP,
                                    A_sprite_ensureGfxResident + 1, npc);
            call_npc_sprite_routine(A_sprite_queueFramePieces + 1, NPC_DRAW_LAYER,
                                    NPC_DRAW_LIST_BIAS, sprite);
        } else {
            ST32(sprite + NPC_DRAW_PIECE_MASK, 0);
            if (flags & NPC_DRAW_ACTIVE)
                project_npc(npc);
        }
    }

    call_sprite_recordPaletteCountToGroupSlot_80028C0_npc_drawSprites_800467C(NPC_DRAW_GFX_GROUP);
}

Next npc_drawSprites_800467C(void) {
    draw_npc_sprites();
    RETURN_TO_CALLER();
}

/* ── gameMode_switchToMode2_80046F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_gameMode_switchToMode2_80046F8(u32 slot) {
    record_palette_count(slot);
}

/* Index of the palette-count group slot that the mode 2 switch records into. */
enum { PALETTE_GROUP_SLOT_MODE2 = 2 };

/* Switch the game to mode 2 by recording the palette count into its group slot. */
void switch_to_mode2(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_gameMode_switchToMode2_80046F8(PALETTE_GROUP_SLOT_MODE2);
}

/* gameMode_switchToMode2_80046F8: inputs lr, no outputs */
Next gameMode_switchToMode2_80046F8(void) {
    switch_to_mode2();
    RETURN_TO_CALLER();
}

/* ── npc_clearOverworldNpcStateWord_8004702 ── */
/* ---------------------------------------------------------------------------
 * npc_clearOverworldNpcStateWord_8004702 — reset one state word of every overworld NPC object.
 *
 * Walks the fixed slots of the overworld NPC object table and clears the
 * active/behavior word (slot + 0xC4) of each one, before the overworld map
 * is (re)loaded. The per-slot base used for the store is slot + 0xA0.
 * ------------------------------------------------------------------------- */

enum {
    NPC_SLOT_COUNT        = 16,
    NPC_SLOT_WORDS        = 0xD8 / 4,      /* one overworld NPC object: 54 u32 words */
    NPC_SLOT_BASE_WORD    = 0xA0 / 4,      /* word index of the per-slot base (slot + 0xA0) */
    NPC_ACTIVE_WORD_DELTA = 0x24 / 4,      /* active word lies this many words past that base */
};

/* Values the typed worker hands back to the adapter. */

/* Clear the active/behavior word of all NPC_SLOT_COUNT overworld NPC slots. */
NpcResetResult clear_overworld_npc_active_words(void)
{
    u32 tableBase = A_eOverworldNPCObjects;
    u32 lastSlotBaseWord = 0;

    for (u32 slot = 0; slot < NPC_SLOT_COUNT; slot++) {
        u32 slotFirstWord = slot * NPC_SLOT_WORDS;

        lastSlotBaseWord = slotFirstWord + NPC_SLOT_BASE_WORD;
        eOverworldNPCObjects[lastSlotBaseWord + NPC_ACTIVE_WORD_DELTA] = 0;  /* clear active word */
    }

    NpcResetResult result;
    result.count            = NPC_SLOT_COUNT;
    result.lastSlotBaseAddr = tableBase + lastSlotBaseWord * sizeof(u32);
    result.storedValue      = 0;
    result.tableEnd         = tableBase + NPC_SLOT_COUNT * NPC_SLOT_WORDS * sizeof(u32);
    return result;
}

/* npc_clearOverworldNpcStateWord_8004702() -> r0..r3, nz c v (no inputs) */
Next npc_clearOverworldNpcStateWord_8004702(void)
{
    NpcResetResult result = clear_overworld_npc_active_words();

    R0 = result.count;
    R1 = result.lastSlotBaseAddr;
    R2 = result.storedValue;
    R3 = result.tableEnd;

    /* The loop's final compare of the count against the slot count sets the flags. */
    SET_FLAGS_CMP(R0, NPC_SLOT_COUNT);
    RETURN_TO_CALLER();
}

/* ── SpawnOverworldMapObject ── */
typedef struct {
    u32 resultIndex;  /* 0 on success, else the index argument unchanged */
    Rec_eOverworldMapObjects *object;       /* spawned map object, or 0 if every slot is taken */
    u32 flagAddendA;
    u32 flagAddendB;
} MapObjectSpawn;

static const u32 FIRST_MAP_OBJECT_SLOT_MASK = 0x80000000u;
static const u32 MAP_SPAWN_OVERFLOW_ADDEND = 0x7FFFFFFFu;
static const u32 MAP_SPAWN_CARRY_ADDEND = 0xFFFFFFFFu;

/* Claim the first free overworld map object slot and initialize it. */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z,
                                         u32 objectId, u32 overflowIn) {
    MapObjectSpawn result;
    u32 slotMask = FIRST_MAP_OBJECT_SLOT_MASK;

    for (u32 slot = 0; slot < NUM_OVERWORLD_MAP_OBJECTS; slot++) {
        u32 *activeWord = &eActiveOverworldMapObjectsBitfield[slot >> 5];
        u32 activeBits = *activeWord;

        if ((activeBits & slotMask) == 0) {
            OverworldMapObject *object = (OverworldMapObject *)&eOverworldMapObjects[slot];
            bool preserveOverflow = slot == 0 && overflowIn;

            *activeWord = activeBits | slotMask;
            object->Flags = OBJECT_FLAG_STOP_SPRITE_UPDATE | OBJECT_FLAG_ACTIVE;
            object->Index = index;
            object->X = x;
            object->Y = y;
            object->Z = z;
            object->ObjectID = objectId;
            object->ObjectPtr = 0;

            result.resultIndex = 0;
            result.object = G(Rec_eOverworldMapObjects, A_eOverworldMapObjects + slot * sizeof(OverworldMapObject));
            /* Only the first slot preserves incoming overflow. */
            result.flagAddendA = preserveOverflow ? MAP_SPAWN_OVERFLOW_ADDEND : 0;
            result.flagAddendB = preserveOverflow ? 1 : 0;
            return result;
        }

        /* Slots run from the high bit to the low bit of each word. */
        slotMask = (slotMask >> 1) | (slotMask << 31);
    }

    /* The pool is full. Return the original index and set carry. */
    result.resultIndex = index;
    result.object = 0;
    result.flagAddendA = MAP_SPAWN_CARRY_ADDEND;
    result.flagAddendB = 1;
    return result;
}

/* SpawnOverworldMapObject(r0 = index, r1 = x, r2 = y, r3 = z, r4 = object ID) -> r5 = object */
Next SpawnOverworldMapObject(void) {
    MapObjectSpawn spawn = spawn_overworld_map_object(R0, R1, R2, R3, R4, OVERFLOW_FLAG());
    R0 = spawn.resultIndex;
    R5 = (u32)(uintptr_t)spawn.object;
    SET_FLAGS_ADD(spawn.flagAddendA, spawn.flagAddendB);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── map_allocObject_8004822 ── */
/* Allocate an overworld map object: scan the 56-slot pool from slot 55 down to 0
 * for a slot whose bit is clear in eActiveOverworldMapObjectsBitfield.  If one
 * is found, claim the bit, initialise the 0x78-byte object and return its
 * address.  If every slot is taken, return 0.
 *
 * The header (flags, index, parameter word, state word) matches the battle
 * object layout.  The three words after it are taken to be the map position;
 * they are addressed with the battle object names for the same offsets, which
 * do not describe what a map object keeps there.
 * All values stored are the caller's originals. */
static u32 alloc_overworld_map_object(u32 object_index, u32 pos_x,
                                      u32 pos_y, u32 pos_z,
                                      u32 param) {
    u32 bitfield = A_eActiveOverworldMapObjectsBitfield;

    for (s32 slot = 0x37; slot >= 0; slot--) {
        u32 slot_mask   = 0x80000000u >> (slot & 0x1F);
        u32 word_offset = (slot >> 5) * 4;
        u32 used_slots  = LD32(bitfield + word_offset);

        if ((used_slots & slot_mask) == 0) {
            /* Claim the slot */
            ST32(bitfield + word_offset, used_slots | slot_mask);

            /* Slot 55 is the anchor; each lower slot is 0x78 bytes earlier */
            BattleObject *object = G(BattleObject, A_eOverworldMapObject55
                         - (0x37 - slot) * 0x78);

            object->Flags = 9;
            object->Index = object_index;
            object->Params = param;
            object->CurStateActionPhaseAndPhaseInitialized = 0;
            ST32((uintptr_t)object + oBattleObject_DirectionAngle, pos_x); /* map x position */
            ST32((uintptr_t)object + oBattleObject_CurAnim, pos_y);        /* map y position */
            ST32((uintptr_t)object + oBattleObject_FuturePanelX, pos_z);   /* map z position */
            return (uintptr_t)object;
        }
    }

    return 0;
}

/* map_allocObject_8004822(r0..r4 = init data) -> r5 = object address or 0 */
Next map_allocObject_8004822(void) {
    R5 = alloc_overworld_map_object(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── sub_8004864 ── */
/*
 * sub_8004864: Proposed name: ow_allocMapObjectSlot_8004864. Finds a free overworld map object slot in the
 * active bitfield, claims it, and initializes its fields.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08004864-080048B2
 * THUMB, bn6f asm00_1.s:3322). Contract: inputs r0 r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004864_typed) */
static Next L_sub_8004864(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, c = cpu.c;
    /* 08004864: push {r0-r4,r6,lr} */
    { u32 a = SP - 28; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      ST32(a + 20, r6);
      ST32(a + 24, lr);
    }
    /* 08004866: mov r1, #0x80 */
    r1 = 0x80;
    /* 08004868: lsl r1, r1, #0x18 */
    { u32 t = (r1 << 24); c = ((r1 >> 8) & 1); r1 = t; }
    /* 0800486A: mov r6, #0x1f */
    r6 = 0x1F;
    /* 0800486C: and r6, r5 */
    r6 = r6 & r5;
    /* 0800486E: lsr r1, r6 */
    r1 = LSR_REG(r1, (r6 & 0xFF));
    /* 08004870: mov r6, r5 */
    r6 = r5;
    /* 08004872: ldr r5, off_80049D4 // =eOverworldMapObjects */
    r5 = A_eOverworldMapObjects;
    /* 08004874: mov r3, #0x78 */
    r3 = 0x78;
    /* 08004876: mul r3, r6 */
    r3 = r3 * r6;
    /* 08004878: add r5, r5, r3 */
    r5 = r5 + r3;
L_0800487A:;
    /* 0800487A: ldr r0, off_80049D0 // =eActiveOverworldMapObjectsBitfield */
    r0 = A_eActiveOverworldMapObjectsBitfield;
    /* 0800487C: lsr r3, r6, #5 */
    r3 = (r6 >> 5);
    /* 0800487E: lsl r3, r3, #2 */
    { u32 t = (r3 << 2); c = ((r3 >> 30) & 1); r3 = t; }
    /* 08004880: ldr r2, [r0,r3] */
    r2 = LD32(r0 + r3);
    /* 08004882: tst r2, r1 */
    if ((r2 & r1) == 0) goto L_08004894;
    /* 08004884: beq loc_8004894 */
    /* 08004886: mov r2, #1 */
    r2 = 1;
    /* 08004888: ror r1, r2 */
    r1 = ROR_REG(r1, (r2 & 0xFF));
    /* 0800488A: add r5, #0x78 */
    r5 = r5 + 0x78;
    /* 0800488C: add r6, #1 */
    r6 = r6 + 1;
    /* 0800488E: cmp r6, #0x38 */
    if ((s32)r6 >= (s32)0x38) goto L_080048AE;
    /* 08004890: bge loc_80048AE */
    /* 08004892: b loc_800487A */
    goto L_0800487A;
L_08004894:;
    /* 08004894: orr r2, r1 */
    r2 = r2 | r1;
    /* 08004896: str r2, [r0,r3] */
    ST32(r0 + r3, r2);
    /* 08004898: mov r0, #9 */
    r0 = 9;
    /* 0800489A: strb r0, [r5] */
    ST8(r5, r0);
    /* 0800489C: pop {r0-r4,r6} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r3 = LD32(a + 12);
      r4 = LD32(a + 16);
      r6 = LD32(a + 20);
      SP = a + 24;
    }
    /* 0800489E: strb r0, [r5,#1] */
    ST8(r5 + 1, r0);
    /* 080048A0: str r1, [r5,#0xc] */
    ST32(r5 + 0xC, r1);
    /* 080048A2: str r2, [r5,#0x10] */
    ST32(r5 + 0x10, r2);
    /* 080048A4: str r3, [r5,#0x14] */
    ST32(r5 + 0x14, r3);
    /* 080048A6: str r4, [r5,#4] */
    ST32(r5 + 4, r4);
    /* 080048A8: mov r0, #0 */
    r0 = 0;
    /* 080048AA: str r0, [r5,#8] */
    ST32(r5 + 8, r0);
    /* 080048AC: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
L_080048AE:;
    /* 080048AE: mov r5, #0 */
    r5 = 0;
    /* 080048B0: pop {r0-r4,r6,pc} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r3 = LD32(a + 12);
      r4 = LD32(a + 16);
      r6 = LD32(a + 20);
      u32 t = LD32(a + 24);
      SP = a + 28;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8004864_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8004864);
    LR = return_address;
}

/*
 * sub_8004864(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next sub_8004864(void) {
    sub_8004864_typed(R0, R1, R2, R3, R4, R5);
    return DONE;
}

/* ── FreeOverworldMapObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_makeUnscalable_result_FreeOverworldMapObject;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_FreeOverworldMapObject call_sprite_makeUnscalable_FreeOverworldMapObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_FreeOverworldMapObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free an overworld map object's slot: clear its bit in the active-objects
 * bitfield (bit = ListIndex, 32 bits per word), zero the object's first byte,
 * then make its sprite unscalable. */
static void free_overworld_map_object(OverworldMapObject *object) {
    u32 list_index = LD8((u32)(uintptr_t)object + oOverworldMapObject_ListIndex);

    /* Bit for this slot: the top bit rotated right by list_index (mod 32) */
    u32 bit = 1u << (31u - (list_index & 31u));

    /* Each 32-bit word of the bitfield covers 32 slots */
    u32 *word_addr = &eActiveOverworldMapObjectsBitfield[list_index >> 5];
    u32 word = LD32((u32)(uintptr_t)word_addr) & ~bit;
    ST32((u32)(uintptr_t)word_addr, word);

    ST8((u32)(uintptr_t)object, 0);

    /* register form: sprite_makeUnscalable's wrapper only sets r5, but the
     * callee sees r0-r3 as the original leaves them at the bl (r0 = bit,
     * r1 = 0, r2 = bitfield base, r3 = updated word), so set those first. */
    R0 = bit;
    R1 = 0;
    R2 = A_eActiveOverworldMapObjectsBitfield;
    R3 = word;
    call_sprite_makeUnscalable_FreeOverworldMapObject((u32)(uintptr_t)object);
}

Next FreeOverworldMapObject(void) {
    free_overworld_map_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOverworldMapObject_80048D2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flag_value; bool z, n, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

/* EVENT_NON_NPC_ANIMATION_LOCKED, given as two bytes */
enum {
    NON_NPC_ANIMATION_LOCKED_FLAG_HI = 0x17,
    NON_NPC_ANIMATION_LOCKED_FLAG_LO = 2
};

/* Run one map object's update routine. The routine takes the object in r5 and
 * the game state in r7.
 * Returns r5 as the routine leaves it, which the caller's loop continues from.
 *
 * register form: the routine takes its arguments in r5/r7 and may overwrite
 * r4-r9 and r12, which this function's callers expect to be preserved. */
static ObjectHeader *run_map_object_update(u32 handler, u32 type_offset, u32 object, u32 game_state) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = handler;
    R1 = type_offset;
    R5 = object;
    R7 = game_state;
    GUEST_CALL_ADDR(handler);
    ObjectHeader *object_after = G(ObjectHeader, R5);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    return object_after;
}

/* Update every active overworld map object, unless non-NPC animation is locked.
 * While the game is paused, only objects flagged to keep updating are run. */
static void update_overworld_map_objects(void) {
    /* EVENT_NON_NPC_ANIMATION_LOCKED: Z clear when the flag is set */
    if (!call_TestEventFlagFromImmediate(NON_NPC_ANIMATION_LOCKED_FLAG_HI,
                                         NON_NPC_ANIMATION_LOCKED_FLAG_LO).z)
        return;

    ObjectHeader *object = (ObjectHeader *)(uintptr_t)A_eOverworldMapObjects;
    do {
        u32 flags = object->Flags;

        if (flags & OBJECT_FLAG_ACTIVE) {
            GameState *game_state = eToolkit.GameStatePtr;
            bool paused = game_state->BattlePaused != 0;

            if (!paused || (flags & OBJECT_FLAG_PAUSE_UPDATE)) {
                /* dispatch on the object's type byte */
                u32 type_offset = (u32)object->Index << 2;
                /* Overworld map object update jump table (ROM) */
                u32 handler = OverworldMapObjectUpdateJumptable[type_offset / sizeof(*OverworldMapObjectUpdateJumptable)];

                object = (ObjectHeader *)(uintptr_t)run_map_object_update(
                    handler, type_offset, (u32)(uintptr_t)object, (u32)(uintptr_t)game_state);
            }
        }

        object = (ObjectHeader *)((u8 *)object + sizeof(OverworldMapObject));
    } while ((s32)(uintptr_t)object < (s32)A_dword_2013920);   /* end of the object array */
}

/* TryUpdateEachOverworldMapObject_80048D2() */
Next TryUpdateEachOverworldMapObject_80048D2(void) {
    update_overworld_map_objects();
    RETURN_TO_CALLER();
}

/* ── owMapObject_queueSprites_8004934 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sprite_recordPaletteCountToGroupSlot_80028C0_result_owMapObject_queueSprites_8004934;
/* register form: generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 has no typed C interface yet */
static inline call_sprite_recordPaletteCountToGroupSlot_80028C0_result_owMapObject_queueSprites_8004934 call_sprite_recordPaletteCountToGroupSlot_80028C0_owMapObject_queueSprites_8004934(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_recordPaletteCountToGroupSlot_80028C0);
    return (call_sprite_recordPaletteCountToGroupSlot_80028C0_result_owMapObject_queueSprites_8004934){ R2 };
}

#define OW_MAP_OBJECT_COUNT     0x38
#define OW_MAP_OBJECT_SIZE      0x78
#define OW_MAP_OBJECT_SPRITE    0x40   /* embedded sprite data block */
#define OW_MAP_OBJECT_POSITION  0x0C   /* world coordinates for projection */

#define OW_FLAG_ACTIVE_owMapObject_queueSprites_8004934   0x01   /* object exists: keep its screen projection updated */
#define OW_FLAG_VISIBLE_owMapObject_queueSprites_8004934  0x02   /* object is drawn: project, load gfx and queue pieces */

#define OW_SPRITE_GROUP  5

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} PreservedRegs;

/* register form: the original pushes r4-r9/r12 at entry and pops them at exit,
 * because the callees reached through `bx` freely overwrite them */
static PreservedRegs save_preserved_regs(void) {
    PreservedRegs saved = { R4, R5, R6, R7, R8, R9, R12 };
    return saved;
}

/* register form: write back the registers saved at entry (the original's pops) */
static void restore_preserved_regs(PreservedRegs saved) {
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    R8 = saved.r8;
    R9 = saved.r9;
    R12 = saved.r12;
}

/* register form: indirect call `mov lr, pc; bx r1` to sprite_projectAndCull,
 * which takes r0 = position and r5 = owning object */
static void project_and_cull_owMapObject_queueSprites_8004934(u32 position, u32 object) {
    R0 = position;
    R5 = object;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);
}

/* register form: indirect call `mov lr, pc; bx r1` to sprite_ensureGfxResident (r0 = group) */
static void ensure_gfx_resident_owMapObject_queueSprites_8004934(u32 group) {
    R0 = group;
    GUEST_CALL_ADDR(A_sprite_ensureGfxResident + 1);
}

/* register form: indirect call `mov lr, pc; bx r2` to sprite_queueFramePieces,
 * which takes r0 = mode, r1 = priority bits and r5 = sprite data */
static void queue_frame_pieces_owMapObject_queueSprites_8004934(u32 mode, u32 priority, u32 sprite) {
    R0 = mode;
    R1 = priority;
    R5 = sprite;
    GUEST_CALL_ADDR(A_sprite_queueFramePieces + 1);
}

/* Walk every overworld map object. Visible ones are projected to the screen,
 * have their graphics made resident and their frame pieces queued. Hidden
 * ones get their sprite field at +0x24 cleared, and if they are still active
 * their projection is updated anyway. Finally records the palette count for
 * sprite group 5. Returns r2 as left by that last call. */
u32 queue_overworld_map_object_sprites(void) {
    PreservedRegs saved = save_preserved_regs();
    Rec_eOverworldMapObjects *object = eOverworldMapObjects;

    for (int i = 0; i < OW_MAP_OBJECT_COUNT; i++, object += 1) {
        u8 flags = object->unk_00;
        if (flags & OW_FLAG_VISIBLE_owMapObject_queueSprites_8004934) {
            project_and_cull_owMapObject_queueSprites_8004934((uintptr_t)object + OW_MAP_OBJECT_POSITION, (uintptr_t)object);
            ensure_gfx_resident_owMapObject_queueSprites_8004934(OW_SPRITE_GROUP);
            queue_frame_pieces_owMapObject_queueSprites_8004934(2, 0x60, (uintptr_t)object + OW_MAP_OBJECT_SPRITE);
        } else {
            object->unk_64 = 0;
            if (flags & OW_FLAG_ACTIVE_owMapObject_queueSprites_8004934)
                project_and_cull_owMapObject_queueSprites_8004934((uintptr_t)object + OW_MAP_OBJECT_POSITION, (uintptr_t)object);
        }
    }

    u32 result = call_sprite_recordPaletteCountToGroupSlot_80028C0_owMapObject_queueSprites_8004934(OW_SPRITE_GROUP).r2;
    restore_preserved_regs(saved);
    return result;
}

/* owMapObject_queueSprites_8004934() -> r2 */
Next owMapObject_queueSprites_8004934(void) {
    R2 = queue_overworld_map_object_sprites();
    RETURN_TO_CALLER();
}

/* ── battleObject_finishQueuedSpriteGroup_80049B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0(u32 slot) {
    record_palette_count(slot);
}

/* Index of the per-group palette count slot that a finished queued sprite group records into. */
enum { PALETTE_COUNT_SLOT_QUEUED_GROUP = 5 };

/* Finishes a queued sprite group by recording its palette count in group slot 5.
 * The result is left in r2 by the callee, so the adapter writes nothing itself. */
void finish_queued_sprite_group(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0(PALETTE_COUNT_SLOT_QUEUED_GROUP);
}

/* battleObject_finishQueuedSpriteGroup_80049B0(lr) -> r2 (set by sprite_recordPaletteCountToGroupSlot_80028C0) */
Next battleObject_finishQueuedSpriteGroup_80049B0(void) {
    finish_queued_sprite_group();
    RETURN_TO_CALLER();
}

/* ── ow_clearMapObjectsField64 ── */
/*
 * ow_clearMapObjectsField64: Clears the word at offset 0x64 of all 56 overworld map objects (likely a
 * per-object counter/timer reset).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049BA-080049E0
 * THUMB, bn6f asm00_1.s:3550). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_clearMapObjectsField64_typed) */
static Next L_ow_clearMapObjectsField64(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 080049BA: mov r0, #0 */
    r0 = 0;
    /* 080049BC: ldr r3, off_80049D4 // =eOverworldMapObjects */
    r3 = A_eOverworldMapObjects;
L_080049BE:;
    /* 080049BE: mov r1, r3 */
    r1 = r3;
    /* 080049C0: add r1, #0x40 */
    r1 = r1 + 0x40;
    /* 080049C2: mov r2, #0 */
    r2 = 0;
    /* 080049C4: str r2, [r1,#0x24] */
    ST32(r1 + 0x24, r2);
    /* 080049C6: add r3, #0x78 */
    r3 = r3 + 0x78;
    /* 080049C8: add r0, #1 */
    r0 = r0 + 1;
    /* 080049CA: cmp r0, #0x38 */
    if ((s32)r0 < (s32)0x38) goto L_080049BE;
    /* 080049CC: blt loc_80049BE */
    /* 080049CE: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void ow_clearMapObjectsField64_typed(void) {
    u32 return_address = LR;
    run(L_ow_clearMapObjectsField64);
    LR = return_address;
}

/*
 * ow_clearMapObjectsField64() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_clearMapObjectsField64(void) {
    ow_clearMapObjectsField64_typed();
    return DONE;
}

/* ── init_zeroWorkBuffer ── */
/*
 * init_zeroWorkBuffer: Zero-fills a 0x400-byte work buffer and publishes its address through a global pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049E0-080049F8
 * THUMB, bn6f asm00_1.s:3580). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_zeroWorkBuffer_typed) */
static Next L_init_zeroWorkBuffer(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080049E0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080049E2: ldr r0, off_8004D2C // =byte_2006848 */
    r0 = A_byte_2006848;
    /* 080049E4: ldr r1, off_80049F4 // =0x400 */
    r1 = 0x400;
    /* 080049E6: bl ZeroFillByEightWords // (int a1, int a2) -> void */
    { R0 = r0; R1 = r1;  LR = (u32)0x80049EA | 1u; CALL_LEAF(ZeroFillByEightWords, 0x80049EA);  lr = LR; RET_ASSERT(0x80049EA); }
    /* 080049EA: ldr r0, off_8004D28 // =tileStreamCursor */
    r0 = A_tileStreamCursor;
    /* 080049EC: ldr r1, off_8004D2C // =byte_2006848 */
    r1 = A_byte_2006848;
    /* 080049EE: str r1, [r0] */
    ST32(r0, r1);
    /* 080049F0: pop {pc} */
    { u32 a = SP;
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
static void init_zeroWorkBuffer_typed(void) {
    u32 return_address = LR;
    run(L_init_zeroWorkBuffer);
    LR = return_address;
}

/*
 * init_zeroWorkBuffer() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next init_zeroWorkBuffer(void) {
    init_zeroWorkBuffer_typed();
    return DONE;
}

/* ── sub_80049F8 ── */
/*
 * sub_80049F8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049F8-080049FC
 * THUMB, bn6f asm00_1.s:3597). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80049F8_typed) */
static Next L_sub_80049F8(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
    /* 080049F8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080049FA: pop {pc} */
    { u32 a = SP;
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
static void sub_80049F8_typed(void) {
    u32 return_address = LR;
    run(L_sub_80049F8);
    LR = return_address;
}

/*
 * sub_80049F8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80049F8(void) {
    sub_80049F8_typed();
    return DONE;
}

/* ── text_formatStringToTileStream_80049FC ── */
/*
 * text_formatStringToTileStream_80049FC: Proposed name: text_formatStringToTileStream_80049FC. Writes a
 * NUL-terminated string into the font tile stream at tileStreamCursor, mapping characters to font tile indices
 * and expanding % escapes through a 19-entry dispatch table, then ends the stream with 0xFF.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080049FC-08004B28 THUMB, bn6f asm00_1.s:3605). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12;
 * outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is text_formatStringToTileStream_80049FC_typed) */
static Next L_text_formatStringToTileStream_80049FC(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R8 = r8; LR = lr; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r8 = R8; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080049FC: push {r0-r7} */
    { u32 a = SP - 32; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      ST32(a + 20, r5);
      ST32(a + 24, r6);
      ST32(a + 28, r7);
    }
    /* 080049FE: sub sp, sp, #0x24 */
    SP = SP - 0x24;
    /* 08004A00: str r1, [sp] */
    ST32(SP, r1);
    /* 08004A02: str r2, [sp,#4] */
    ST32(SP + 4, r2);
    /* 08004A04: str r3, [sp,#8] */
    ST32(SP + 8, r3);
    /* 08004A06: str r4, [sp,#0xc] */
    ST32(SP + 0xC, r4);
    /* 08004A08: str r5, [sp,#0x10] */
    ST32(SP + 0x10, r5);
    /* 08004A0A: str r6, [sp,#0x14] */
    ST32(SP + 0x14, r6);
    /* 08004A0C: str r7, [sp,#0x18] */
    ST32(SP + 0x18, r7);
    /* 08004A0E: mov r7, #0 */
    r7 = 0;
    /* 08004A10: str r7, [sp,#0x1c] */
    ST32(SP + 0x1C, r7);
    /* 08004A12: mov r7, r8 */
    r7 = r8;
    /* 08004A14: str r7, [sp,#0x20] */
    ST32(SP + 0x20, r7);
    /* 08004A16: ldr r5, off_8004B0C // =unk_2006C46 */
    r5 = A_unk_2006C46;
    /* 08004A18: mov r1, #0 */
    r1 = 0;
    /* 08004A1A: mov r8, r1 */
    r8 = r1;
    /* 08004A1C: ldr r1, off_8004D28 // =tileStreamCursor */
    r1 = A_tileStreamCursor;
    /* 08004A1E: ldr r1, [r1] */
    r1 = LD32(r1);
    /* 08004A20: cmp r1, r5 */
    if ((s32)r1 >= (s32)r5) goto L_08004AB0;
    /* 08004A22: bge loc_8004AB0 */
    /* 08004A24: ldrb r2, [r0] */
    r2 = LD8(r0);
    /* 08004A26: strb r2, [r1] */
    ST8(r1, r2);
    /* 08004A28: add r0, #1 */
    r0 = r0 + 1;
    /* 08004A2A: add r1, #1 */
    r1 = r1 + 1;
    /* 08004A2C: ldrb r2, [r0] */
    r2 = LD8(r0);
    /* 08004A2E: strb r2, [r1] */
    ST8(r1, r2);
    /* 08004A30: add r0, #1 */
    r0 = r0 + 1;
    /* 08004A32: add r1, #1 */
    r1 = r1 + 1;
L_08004A34:;
    /* 08004A34: ldrb r2, [r0] */
    r2 = LD8(r0);
    /* 08004A36: mov r3, #0 */
    r3 = 0;
    /* 08004A38: cmp r2, r3 */
    if (r2 == r3) goto L_08004AA6;
    /* 08004A3A: beq loc_8004AA6 */
    /* 08004A3C: mov r3, #0xa */
    r3 = 0xA;
    /* 08004A3E: cmp r2, r3 */
    if (r2 != r3) goto L_08004A4A;
    /* 08004A40: bne loc_8004A4A */
    /* 08004A42: mov r3, #0xfe */
    r3 = 0xFE;
    /* 08004A44: strh r3, [r1] */
    ST16(r1, r3);
    /* 08004A46: add r1, #2 */
    r1 = r1 + 2;
    /* 08004A48: b loc_8004AA2 */
    goto L_08004AA2;
L_08004A4A:;
    /* 08004A4A: mov r3, #0x20 */
    r3 = 0x20;
    /* 08004A4C: cmp r2, r3 */
    if ((s32)r2 < (s32)r3) goto L_08004AA2;
    /* 08004A4E: blt loc_8004AA2 */
    /* 08004A50: mov r3, #0x60 */
    r3 = 0x60;
    /* 08004A52: cmp r2, r3 */
    if ((s32)r2 >= (s32)r3) goto L_08004AA2;
    /* 08004A54: bge loc_8004AA2 */
    /* 08004A56: cmp r1, r5 */
    if ((s32)r1 >= (s32)r5) goto L_08004AA6;
    /* 08004A58: bge loc_8004AA6 */
    /* 08004A5A: mov r3, #0x25 */
    r3 = 0x25;
    /* 08004A5C: cmp r2, r3 */
    if (r2 != r3) goto L_08004A9C;
    /* 08004A5E: bne loc_8004A9C */
    /* 08004A60: mov r3, #0 */
    r3 = 0;
    /* 08004A62: mov r8, r3 */
    r8 = r3;
L_08004A64:;
    /* 08004A64: add r0, #1 */
    r0 = r0 + 1;
    /* 08004A66: ldrb r2, [r0] */
    r2 = LD8(r0);
    /* 08004A68: ldr r3, off_8004B10 // =byte_8004B14 */
    r3 = A_byte_8004B14;
L_08004A6A:;
    /* 08004A6A: ldrb r4, [r3] */
    r4 = LD8(r3);
    /* 08004A6C: cmp r4, #0 */
    if (r4 == 0) goto L_08004AA2;
    /* 08004A6E: beq loc_8004AA2 */
    /* 08004A70: cmp r2, r4 */
    if (r2 == r4) goto L_08004A78;
    /* 08004A72: beq loc_8004A78 */
    /* 08004A74: add r3, #1 */
    r3 = r3 + 1;
    /* 08004A76: b loc_8004A6A */
    goto L_08004A6A;
L_08004A78:;
    /* 08004A78: ldr r2, [sp,#0x1c] */
    r2 = LD32(SP + 0x1C);
    /* 08004A7A: mov r4, r2 */
    r4 = r2;
    /* 08004A7C: add r4, #4 */
    r4 = r4 + 4;
    /* 08004A7E: str r4, [sp,#0x1c] */
    ST32(SP + 0x1C, r4);
    /* 08004A80: add r2, sp */
    r2 = r2 + SP;
    /* 08004A82: ldr r2, [r2] */
    r2 = LD32(r2);
    /* 08004A84: ldr r4, off_8004B10 // =byte_8004B14 */
    r4 = A_byte_8004B14;
    /* 08004A86: sub r3, r3, r4 */
    r3 = r3 - r4;
    /* 08004A88: lsl r3, r3, #2 */
    r3 = (r3 << 2);
    /* 08004A8A: ldr r4, off_8004ABC // =off_8004AC0 */
    r4 = A_off_8004AC0;
    /* 08004A8C: add r4, r4, r3 */
    r4 = ADDS(r4, r3);
    /* 08004A8E: ldr r4, [r4] */
    r4 = LD32(r4);
    /* 08004A90: lsr r3, r3, #2 */
    { u32 t = (r3 >> 2); c = ((r3 >> 1) & 1); r3 = t; }
    nz = r3;
    /* 08004A92: mov lr, pc */
    lr = 0x8004A96;
    /* 08004A94: bx r4 */
    { u32 x_ = r4; R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R7 = r7; R8 = r8; LR = lr; cpu.nz = nz; cpu.c = c; cpu.v = v;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r8 = R8; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; if (__builtin_expect(cpu.ret != (u32)0x8004A96, 0)) {  RET_MISMATCH(0x8004A96); } }
    /* 08004A96: cmp r4, #0 */
    if (r4 == 0) goto L_08004A64;
    /* 08004A98: beq loc_8004A64 */
    /* 08004A9A: b loc_8004AA2 */
    goto L_08004AA2;
L_08004A9C:;
    /* 08004A9C: sub r2, #0x20 */
    r2 = r2 - 0x20;
    /* 08004A9E: strh r2, [r1] */
    ST16(r1, r2);
    /* 08004AA0: add r1, #2 */
    r1 = r1 + 2;
L_08004AA2:;
    /* 08004AA2: add r0, #1 */
    r0 = r0 + 1;
    /* 08004AA4: b loc_8004A34 */
    goto L_08004A34;
L_08004AA6:;
    /* 08004AA6: mov r2, #0xff */
    r2 = 0xFF;
    /* 08004AA8: strh r2, [r1] */
    ST16(r1, r2);
    /* 08004AAA: add r1, #2 */
    r1 = r1 + 2;
    /* 08004AAC: ldr r0, off_8004D28 // =tileStreamCursor */
    r0 = A_tileStreamCursor;
    /* 08004AAE: str r1, [r0] */
    ST32(r0, r1);
L_08004AB0:;
    /* 08004AB0: ldr r7, [sp,#0x20] */
    r7 = LD32(SP + 0x20);
    /* 08004AB2: mov r8, r7 */
    r8 = r7;
    /* 08004AB4: add sp, sp, #0x24 */
    SP = SP + 0x24;
    /* 08004AB6: pop {r0-r7} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r3 = LD32(a + 12);
      r4 = LD32(a + 16);
      r5 = LD32(a + 20);
      r6 = LD32(a + 24);
      r7 = LD32(a + 28);
      SP = a + 32;
    }
    /* 08004AB8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, r7, r8, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void text_formatStringToTileStream_80049FC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                                        u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_text_formatStringToTileStream_80049FC);
    LR = return_address;
}

/*
 * text_formatStringToTileStream_80049FC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7,
 * r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next text_formatStringToTileStream_80049FC(void) {
    text_formatStringToTileStream_80049FC_typed(R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── bgmap_drawTilesFromStream ── */
/*
 * bgmap_drawTilesFromStream: Renders an encoded tile stream (byte_2006848) into the BG map as a run of tile
 * writes, then resets the stream pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08004B28-08004B72
 * THUMB, bn6f asm00_1.s:3748). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is bgmap_drawTilesFromStream_typed) */
static Next L_bgmap_drawTilesFromStream(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08004B28: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08004B2A: ldr r4, off_8004D2C // =byte_2006848 */
    r4 = A_byte_2006848;
    /* 08004B2C: mov r7, #0xf2 */
    r7 = 0xF2;
    /* 08004B2E: lsl r7, r7, #8 */
    r7 = (r7 << 8);
    /* 08004B30: add r7, #0xa0 */
    r7 = r7 + 0xA0;
    /* 08004B32: ldr r5, off_8004D28 // =tileStreamCursor */
    r5 = A_tileStreamCursor;
    /* 08004B34: ldr r5, [r5] */
    r5 = LD32(r5);
    /* 08004B36: sub r5, r5, r4 */
    r5 = r5 - r4;
    /* 08004B38: mov r2, #0 */
    r2 = 0;
L_08004B3A:;
    /* 08004B3A: cmp r5, #0 */
    if (r5 == 0) goto L_08004B6A;
    /* 08004B3C: beq loc_8004B6A */
    /* 08004B3E: ldrb r6, [r4] */
    r6 = LD8(r4);
    /* 08004B40: mov r0, r6 */
    r0 = r6;
    /* 08004B42: ldrb r1, [r4,#1] */
    r1 = LD8(r4 + 1);
    /* 08004B44: add r4, #2 */
    r4 = r4 + 2;
    /* 08004B46: sub r5, #2 */
    r5 = r5 - 2;
L_08004B48:;
    /* 08004B48: ldrb r3, [r4] */
    r3 = LD8(r4);
    /* 08004B4A: add r4, #2 */
    r4 = r4 + 2;
    /* 08004B4C: sub r5, #2 */
    r5 = r5 - 2;
    /* 08004B4E: cmp r3, #0xff */
    if (r3 == 0xFF) goto L_08004B3A;
    /* 08004B50: beq loc_8004B3A */
    /* 08004B52: cmp r3, #0xfe */
    if (r3 != 0xFE) goto L_08004B5C;
    /* 08004B54: bne loc_8004B5C */
    /* 08004B56: mov r0, r6 */
    r0 = r6;
    /* 08004B58: add r1, #1 */
    r1 = r1 + 1;
    /* 08004B5A: b loc_8004B48 */
    goto L_08004B48;
L_08004B5C:;
    /* 08004B5C: push {r0-r7} */
    { u32 a = SP - 32; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      ST32(a + 20, r5);
      ST32(a + 24, r6);
      ST32(a + 28, r7);
    }
    /* 08004B5E: add r3, r3, r7 */
    r3 = r3 + r7;
    /* 08004B60: bl bgmap_WriteTileIdAtBlock_800187C */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8004B64 | 1u; CALL_LEAF(bgmap_WriteTileIdAtBlock_800187C, 0x8004B64); SYNC_CHECK(0x8004B64, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8004B64); }
    /* 08004B64: pop {r0-r7} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r3 = LD32(a + 12);
      r4 = LD32(a + 16);
      r5 = LD32(a + 20);
      r6 = LD32(a + 24);
      r7 = LD32(a + 28);
      SP = a + 32;
    }
    /* 08004B66: add r0, #1 */
    r0 = r0 + 1;
    /* 08004B68: b loc_8004B48 */
    goto L_08004B48;
L_08004B6A:;
    /* 08004B6A: ldr r4, off_8004D28 // =tileStreamCursor */
    r4 = A_tileStreamCursor;
    /* 08004B6C: ldr r1, off_8004D2C // =byte_2006848 */
    r1 = A_byte_2006848;
    /* 08004B6E: str r1, [r4] */
    ST32(r4, r1);
    /* 08004B70: pop {r4-r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void bgmap_drawTilesFromStream_typed(void) {
    u32 return_address = LR;
    run(L_bgmap_drawTilesFromStream);
    LR = return_address;
}

/*
 * bgmap_drawTilesFromStream() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next bgmap_drawTilesFromStream(void) {
    bgmap_drawTilesFromStream_typed();
    return DONE;
}

/* ── sub_8004B72 ── */
/*
 * sub_8004B72: Proposed name: text_formatSignedDecimalToTiles_8004B72. Writes a signed 32-bit integer as
 * decimal digit tiles, emitting a leading sign tile when the value is negative.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004B72-08004BC8 THUMB, bn6f asm00_1.s:3794). Contract: inputs r1 r2 r3 r5 r8 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004B72_typed) */
static Next L_sub_8004B72(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08004B72:;
    /* 08004B72: push {r0,r5-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r0);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08004B74: cmp r2, #0 */
    if ((s32)r2 >= (s32)0) goto L_08004B8E;
    /* 08004B76: bge loc_8004B8E */
    /* 08004B78: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004B7A: bge loc_8004B96 */
    if (COND_GE) goto L_08004B96;
    /* 08004B7C: push {r3} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r3);
    }
    /* 08004B7E: mov r3, #0xd */
    r3 = 0xD;
    /* 08004B80: strh r3, [r1] */
    ST16(r1, r3);
    /* 08004B82: add r1, #2 */
    r1 = r1 + 2;
    /* 08004B84: mov r3, #0 */
    r3 = 0;
    /* 08004B86: mvn r3, r3 */
    r3 = ~r3;
    /* 08004B88: eor r2, r3 */
    r2 = r2 ^ r3;
    /* 08004B8A: add r2, #1 */
    r2 = r2 + 1;
    /* 08004B8C: pop {r3} */
    { u32 a = SP;
      r3 = LD32(a);
      SP = a + 4;
    }
L_08004B8E:;
    /* 08004B8E: ldr r0, off_8004B9C // =byte_8004BA0 */
    r0 = A_byte_8004BA0;
    /* 08004B90: mov r6, #0xa */
    r6 = 0xA;
    /* 08004B92: bl sub_8004BFC */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R6 = r6; SYNC_SNAP(R5) LR = (u32)0x8004B96 | 1u; CALL_LEAF(sub_8004BFC, 0x8004B96); SYNC_CHECK(0x8004B96, R5); r1 = R1; r2 = R2; r3 = R3; lr = LR; c = cpu.c; v = cpu.v; RET_ASSERT(0x8004B96); }
L_08004B96:;
    /* 08004B96: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004B98: pop {r0,r5-r7,pc} */
    { u32 a = SP;
      r0 = LD32(a);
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r5, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8004B72_typed(u32 a1, u32 a2, u32 a3, u32 a5, u32 a8) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R8 = a8;
    u32 return_address = LR;
    run(L_sub_8004B72);
    LR = return_address;
    return R0;
}

/*
 * sub_8004B72(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next sub_8004B72(void) {
    R0 = sub_8004B72_typed(R1, R2, R3, R5, R8);
    return DONE;
}

/* ── sub_8004BC8 ── */
/*
 * sub_8004BC8: Proposed name: text_formatHex8DigitsToTiles_8004BC8. Writes a 32-bit value as eight hexadecimal
 * digit tiles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004BC8-08004BFC THUMB, bn6f asm00_1.s:3829). Contract: inputs r1 r2 r3 r5 r8 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004BC8_typed) */
static Next L_sub_8004BC8(void) {
#define SAVE do { R0 = r0; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_08004BC8:;
    /* 08004BC8: push {r0,r5-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r0);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08004BCA: sub r3, #2 */
    r3 = r3 - 2;
    /* 08004BCC: ldr r0, off_8004BD8 // =dword_8004BDC */
    r0 = A_dword_8004BDC;
    /* 08004BCE: mov r6, #8 */
    r6 = 8;
    /* 08004BD0: bl sub_8004BFC */
    { R0 = r0; R3 = r3; R6 = r6; SYNC_SNAP(R5) LR = (u32)0x8004BD4 | 1u; CALL_LEAF(sub_8004BFC, 0x8004BD4); SYNC_CHECK(0x8004BD4, R5); r3 = R3; lr = LR; RET_ASSERT(0x8004BD4); }
    /* 08004BD4: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004BD6: pop {r0,r5-r7,pc} */
    { u32 a = SP;
      r0 = LD32(a);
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r5, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8004BC8_typed(u32 a1, u32 a2, u32 a3, u32 a5, u32 a8) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R8 = a8;
    u32 return_address = LR;
    run(L_sub_8004BC8);
    LR = return_address;
    return R0;
}

/*
 * sub_8004BC8(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next sub_8004BC8(void) {
    R0 = sub_8004BC8_typed(R1, R2, R3, R5, R8);
    return DONE;
}

/* ── sub_8004BFC ── */
/*
 * sub_8004BFC: Proposed name: text_formatNumberDigits_8004BFC. Splits a value into decimal digits by repeated
 * subtraction and writes each digit as a glyph halfword into an output buffer, with width padding.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004BFC-08004C62 THUMB, bn6f asm00_1.s:3848). Contract: inputs r0 r1 r2 r3 r5 r6 r8 lr; outputs c v r1 r2
 * r3 r8.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004BFC_typed) */
static Next L_sub_8004BFC(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; R8 = r8; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r8 = R8; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08004BFC: mov r7, r8 */
    r7 = r8;
    /* 08004BFE: cmp r7, #0 */
    if (r7 == 0) goto L_08004C06;
    /* 08004C00: beq loc_8004C06 */
    /* 08004C02: cmp r7, r6 */
    if ((s32)r7 < (s32)r6) goto L_08004C08;
    /* 08004C04: blt loc_8004C08 */
L_08004C06:;
    /* 08004C06: mov r7, r6 */
    r7 = r6;
L_08004C08:;
    /* 08004C08: sub r6, r6, r7 */
    r6 = r6 - r7;
    /* 08004C0A: mov r8, r6 */
    r8 = r6;
    /* 08004C0C: mov r7, r3 */
    r7 = r3;
L_08004C0E:;
    /* 08004C0E: mov r3, #0 */
    r3 = 0;
    /* 08004C10: ldr r4, [r0] */
    r4 = LD32(r0);
L_08004C12:;
    /* 08004C12: cmp r2, #0 */
    if ((s32)r2 < (s32)0) goto L_08004C20;
    /* 08004C14: blt loc_8004C20 */
    /* 08004C16: cmp r2, r4 */
    if ((s32)r2 < (s32)r4) goto L_08004C2A;
    /* 08004C18: blt loc_8004C2A */
    /* 08004C1A: sub r2, r2, r4 */
    r2 = r2 - r4;
    /* 08004C1C: add r3, #1 */
    r3 = r3 + 1;
    /* 08004C1E: b loc_8004C12 */
    goto L_08004C12;
L_08004C20:;
    /* 08004C20: cmp r2, r4 */
    if ((s32)r2 >= (s32)r4) goto L_08004C2A;
    /* 08004C22: bge loc_8004C2A */
    /* 08004C24: sub r2, r2, r4 */
    r2 = r2 - r4;
    /* 08004C26: add r3, #1 */
    r3 = r3 + 1;
    /* 08004C28: b loc_8004C12 */
    goto L_08004C12;
L_08004C2A:;
    /* 08004C2A: mov r6, r8 */
    r6 = r8;
    /* 08004C2C: cmp r6, #0 */
    if (r6 == 0) goto L_08004C36;
    /* 08004C2E: beq loc_8004C36 */
    /* 08004C30: sub r6, #1 */
    r6 = r6 - 1;
    /* 08004C32: mov r8, r6 */
    r8 = r6;
    /* 08004C34: b loc_8004C5A */
    goto L_08004C5A;
L_08004C36:;
    /* 08004C36: mov r6, #1 */
    r6 = 1;
    /* 08004C38: and r6, r7 */
    r6 = r6 & r7;
    if (r6 != 0) goto L_08004C44;
    /* 08004C3A: bne loc_8004C44 */
    /* 08004C3C: cmp r4, #1 */
    if (r4 == 1) goto L_08004C44;
    /* 08004C3E: beq loc_8004C44 */
    /* 08004C40: cmp r3, #0 */
    if (r3 == 0) goto L_08004C5A;
    /* 08004C42: beq loc_8004C5A */
L_08004C44:;
    /* 08004C44: mov r6, #1 */
    r6 = 1;
    /* 08004C46: orr r7, r6 */
    r7 = r7 | r6;
    /* 08004C48: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004C4A: bge locret_8004C60 */
    if (COND_GE) goto L_08004C60;
    /* 08004C4C: ldr r6, off_8004D30 // =byte_8004D34 */
    r6 = A_byte_8004D34;
    /* 08004C4E: add r6, r6, r3 */
    r6 = r6 + r3;
    /* 08004C50: ldrb r3, [r6] */
    r3 = LD8(r6);
    /* 08004C52: sub r3, #0x20 */
    r3 = r3 - 0x20;
    /* 08004C54: strh r3, [r1] */
    ST16(r1, r3);
    /* 08004C56: mov r3, #0 */
    r3 = 0;
    /* 08004C58: add r1, #2 */
    r1 = r1 + 2;
L_08004C5A:;
    /* 08004C5A: add r0, #4 */
    r0 = r0 + 4;
    /* 08004C5C: cmp r4, #1 */
    nz = SUBS(r4, 1);
    /* 08004C5E: bne loc_8004C0E */
    if (COND_NE) goto L_08004C0E;
L_08004C60:;
    /* 08004C60: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r5, r6, r8, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8004BFC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a5, u32 a6, u32 a8) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R6 = a6;
    R8 = a8;
    u32 return_address = LR;
    run(L_sub_8004BFC);
    LR = return_address;
}

/*
 * sub_8004BFC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r5 = a5, r6 = a6, r8 = a8) -> nothing. The other results its
 * contract lists (c v r1 r2 r3 r8) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8004BFC(void) {
    sub_8004BFC_typed(R0, R1, R2, R3, R5, R6, R8);
    return DONE;
}

/* ── copyStringToFontTiles ── */
/*
 * copyStringToFontTiles: Converts a NUL-terminated ASCII string at r2 into 16-bit font tile indices (byte -
 * 0x20) stored as halfwords at r1, looping up to r5 entries or 0xFF iterations, leaving r4=1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004C62-08004C90 THUMB, bn6f asm00_1.s:3917). Contract: inputs r1 r2 r5 r8 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 r8.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is copyStringToFontTiles_typed) */
static Next L_copyStringToFontTiles(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R8 = r8; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r8 = R8; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08004C62:;
    /* 08004C62: push {r0,r5-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r0);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08004C64: mov r7, r8 */
    r7 = r8;
    /* 08004C66: cmp r7, #0 */
    if (r7 != 0) goto L_08004C6E;
    /* 08004C68: bne loc_8004C6E */
    /* 08004C6A: mov r6, #0xff */
    r6 = 0xFF;
    /* 08004C6C: mov r8, r6 */
    r8 = r6;
L_08004C6E:;
    /* 08004C6E: mov r6, r8 */
    r6 = r8;
    /* 08004C70: cmp r6, #0 */
    nz = SUBS(r6, 0);
    /* 08004C72: beq loc_8004C8C */
    if (COND_EQ) goto L_08004C8C;
    /* 08004C74: sub r6, #1 */
    r6 = r6 - 1;
    /* 08004C76: mov r8, r6 */
    r8 = r6;
    /* 08004C78: ldrb r3, [r2] */
    r3 = LD8(r2);
    /* 08004C7A: cmp r3, #0 */
    nz = SUBS(r3, 0);
    /* 08004C7C: beq loc_8004C8C */
    if (COND_EQ) goto L_08004C8C;
    /* 08004C7E: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004C80: bge loc_8004C8C */
    if (COND_GE) goto L_08004C8C;
    /* 08004C82: sub r3, #0x20 */
    r3 = r3 - 0x20;
    /* 08004C84: strh r3, [r1] */
    ST16(r1, r3);
    /* 08004C86: add r1, #2 */
    r1 = r1 + 2;
    /* 08004C88: add r2, #1 */
    r2 = r2 + 1;
    /* 08004C8A: b loc_8004C6E */
    goto L_08004C6E;
L_08004C8C:;
    /* 08004C8C: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004C8E: pop {r0,r5-r7,pc} */
    { u32 a = SP;
      r0 = LD32(a);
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r5, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 copyStringToFontTiles_typed(u32 dest_halfword_buffer, u32 source_string, u32 max_entries, u32 a8) {
    R1 = dest_halfword_buffer;
    R2 = source_string;
    R5 = max_entries;
    R8 = a8;
    u32 return_address = LR;
    run(L_copyStringToFontTiles);
    LR = return_address;
    return R0;
}

/*
 * copyStringToFontTiles(r1 = dest_halfword_buffer, r2 = source_string, r5 = max_entries, r8 = a8) -> r0. The
 * other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next copyStringToFontTiles(void) {
    R0 = copyStringToFontTiles_typed(R1, R2, R5, R8);
    return DONE;
}

/* ── sub_8004CBE ── */
/*
 * sub_8004CBE: Proposed name: text_writeDigitsSpacePadded_8004CBE. Writes a number's digits into the text
 * buffer, using a space glyph in place of leading zeros.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004CBE-08004CCC THUMB, bn6f asm00_1.s:3986). Contract: inputs r1 r2 r3 r5 r8 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004CBE_typed) */
static Next L_sub_8004CBE(void) {
#define SAVE do { R0 = r0; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_08004CBE:;
    /* 08004CBE: push {r0,r5-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r0);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08004CC0: sub r3, #0x11 */
    r3 = r3 - 0x11;
    /* 08004CC2: mov r6, #0x20 */
    r6 = 0x20;
    /* 08004CC4: bl sub_8004CCC */
    { R3 = r3; R6 = r6; SYNC_SNAP(R0, R5) LR = (u32)0x8004CC8 | 1u; CALL_LEAF(sub_8004CCC, 0x8004CC8); SYNC_CHECK(0x8004CC8, R0, R5); r3 = R3; lr = LR; RET_ASSERT(0x8004CC8); }
    /* 08004CC8: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004CCA: pop {r0,r5-r7,pc} */
    { u32 a = SP;
      r0 = LD32(a);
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r5, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8004CBE_typed(u32 a1, u32 a2, u32 a3, u32 a5, u32 a8) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R8 = a8;
    u32 return_address = LR;
    run(L_sub_8004CBE);
    LR = return_address;
    return R0;
}

/*
 * sub_8004CBE(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next sub_8004CBE(void) {
    R0 = sub_8004CBE_typed(R1, R2, R3, R5, R8);
    return DONE;
}

/* ── sub_8004CCC ── */
/*
 * sub_8004CCC: Proposed name: text_writeDigitGlyphsToBuffer_8004CCC. Writes a number as a run of digit glyph
 * codes into a text buffer, skipping leading zeros and stopping at the buffer limit.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004CCC-08004D48 THUMB, bn6f asm00_1.s:3998). Contract: inputs r1 r2 r3 r5 r6 r8 lr; outputs c v r1 r2 r3
 * r8.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004CCC_typed) */
static Next L_sub_8004CCC(void) {
#define SAVE do { R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; R8 = r8; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r8 = R8; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08004CCC: mov r7, r8 */
    r7 = r8;
    /* 08004CCE: cmp r7, #0 */
    if (r7 == 0) goto L_08004CD6;
    /* 08004CD0: beq loc_8004CD6 */
    /* 08004CD2: cmp r7, r6 */
    if ((s32)r7 < (s32)r6) goto L_08004CD8;
    /* 08004CD4: blt loc_8004CD8 */
L_08004CD6:;
    /* 08004CD6: mov r7, r6 */
    r7 = r6;
L_08004CD8:;
    /* 08004CD8: sub r6, r6, r7 */
    r6 = r6 - r7;
    /* 08004CDA: mov r8, r6 */
    r8 = r6;
    /* 08004CDC: mov r7, r3 */
    r7 = r3;
    /* 08004CDE: mov r4, #0x80 */
    r4 = 0x80;
    /* 08004CE0: lsl r4, r4, #0x18 */
    r4 = (r4 << 24);
L_08004CE2:;
    /* 08004CE2: mov r3, #0 */
    r3 = 0;
L_08004CE4:;
    /* 08004CE4: tst r2, r4 */
    if ((r2 & r4) == 0) goto L_08004CEE;
    /* 08004CE6: beq loc_8004CEE */
    /* 08004CE8: bic r2, r4 */
    r2 = r2 & ~r4;
    /* 08004CEA: add r3, #1 */
    r3 = r3 + 1;
    /* 08004CEC: b loc_8004CE4 */
    goto L_08004CE4;
L_08004CEE:;
    /* 08004CEE: mov r6, r8 */
    r6 = r8;
    /* 08004CF0: cmp r6, #0 */
    if (r6 == 0) goto L_08004CFA;
    /* 08004CF2: beq loc_8004CFA */
    /* 08004CF4: sub r6, #1 */
    r6 = r6 - 1;
    /* 08004CF6: mov r8, r6 */
    r8 = r6;
    /* 08004CF8: b loc_8004D1E */
    goto L_08004D1E;
L_08004CFA:;
    /* 08004CFA: mov r6, #1 */
    r6 = 1;
    /* 08004CFC: and r6, r7 */
    r6 = r6 & r7;
    if (r6 != 0) goto L_08004D08;
    /* 08004CFE: bne loc_8004D08 */
    /* 08004D00: cmp r4, #1 */
    if (r4 == 1) goto L_08004D08;
    /* 08004D02: beq loc_8004D08 */
    /* 08004D04: cmp r3, #0 */
    if (r3 == 0) goto L_08004D1E;
    /* 08004D06: beq loc_8004D1E */
L_08004D08:;
    /* 08004D08: mov r6, #1 */
    r6 = 1;
    /* 08004D0A: orr r7, r6 */
    r7 = r7 | r6;
    /* 08004D0C: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004D0E: bge locret_8004D24 */
    if (COND_GE) goto L_08004D24;
    /* 08004D10: ldr r6, off_8004D30 // =byte_8004D34 */
    r6 = A_byte_8004D34;
    /* 08004D12: add r6, r6, r3 */
    r6 = r6 + r3;
    /* 08004D14: ldrb r3, [r6] */
    r3 = LD8(r6);
    /* 08004D16: sub r3, #0x20 */
    r3 = r3 - 0x20;
    /* 08004D18: strh r3, [r1] */
    ST16(r1, r3);
    /* 08004D1A: mov r3, #0 */
    r3 = 0;
    /* 08004D1C: add r1, #2 */
    r1 = r1 + 2;
L_08004D1E:;
    /* 08004D1E: lsr r4, r4, #1 */
    r4 = (r4 >> 1);
    /* 08004D20: cmp r4, #0 */
    nz = SUBS(r4, 0);
    /* 08004D22: bne loc_8004CE2 */
    if (COND_NE) goto L_08004CE2;
L_08004D24:;
    /* 08004D24: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r5, r6, r8, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8004CCC_typed(u32 a1, u32 a2, u32 a3, u32 a5, u32 a6, u32 a8) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R6 = a6;
    R8 = a8;
    u32 return_address = LR;
    run(L_sub_8004CCC);
    LR = return_address;
}

/*
 * sub_8004CCC(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r6 = a6, r8 = a8) -> nothing. The other results its contract
 * lists (c v r1 r2 r3 r8) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next sub_8004CCC(void) {
    sub_8004CCC_typed(R1, R2, R3, R5, R6, R8);
    return DONE;
}

/* ── scenario_prepareEnterMap_8004D48 ── */
/* Event flag identifiers (page<<8 | bit) */
#define EVT_1703  0x1703u
#define EVT_171B  0x171Bu
#define EVT_1715  0x1715u   /* EVENT_EVENT_CUR_DIR_LOCKED */
#define EVT_172D  0x172Du
#define EVT_0091  0x0091u

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_evt_clear(u16 flag) {
    story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_evt_set(u16 flag) {
    story_flag_set_from_immediate(flag >> 8, flag & 0xFF);
}

void set_player_can_move_event_flag(void);
/* generated wrapper: SetPlayerCanMoveEventFlag calls its typed function set_player_can_move_event_flag directly (C values, no guest registers) */
static inline void call_set_player_can_move(u32 gs) {
    set_player_can_move_event_flag();
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_sub_8004702(u32 gs) {
    clear_overworld_npc_active_words();
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_clear_effect_active(u32 gs) {
    clear_effect_active_flag();
}

u32 ack_new_flag_byte(void);
/* generated wrapper: event_ackNewFlagByte_8003AEA calls its typed function ack_new_flag_byte directly (C values, no guest registers) */
static inline void call_ack_new_flag_byte(u32 gs) {
    ack_new_flag_byte();
}

void clear_pet_menu_data(void);
/* generated wrapper: pet_ClearMenuData_811EC00 calls its typed function clear_pet_menu_data directly (C values, no guest registers) */
static inline void call_pet_clear_menu(u32 gs) {
    clear_pet_menu_data();
}

void encryption_applyPackList(void);
/* generated wrapper: encryption_applyPackList_800B110 calls its typed function encryption_applyPackList directly (C values, no guest registers) */
static inline void call_encryption_apply_pack(u32 gs) {
    encryption_applyPackList();
}

/* register form: calls submenu_readResultFlagByte_803C3E0 outside this file, which has no typed C interface yet.
 * Returns R0; caller branches on Z (beq). */
u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline u32 call_sub_803C3E0(u32 gs) {
    return read_status_byte();
}

void shop_copyItemTableToShopData(Toolkit *toolkit);
/* generated wrapper: shop_copyItemTableToShopData_8048C98 calls its typed function shop_copyItemTableToShopData directly (C values, no guest registers) */
static inline void call_shop_copy_item_table(u32 gs) {
    shop_copyItemTableToShopData(&eToolkit);
}

/* Reset game state for entering a new map location.
 * Clears the game-state struct, resets auxiliary tracking data and event flags,
 * allows player movement, and refreshes the shop item table. */
void reset_state_for_new_location(Toolkit *toolkit) {
    GameState *gs = toolkit->GameStatePtr;

    /* EnterMap subsystem: clear index, set fade params, zero interaction fields */
    gs->SubsystemIndex = 0;
    gs->EnterMapFadeParam1 = 8;
    gs->EnterMapFadeParam2 = 0x10;
    gs->CoordInteractionValue = 0;
    gs->ChipDescDirtyFlag = 0;  /* Unk_03 */
    gs->SavedByte = 0;
    gs->BattlePaused = 0;
    gs->AntiTamperFlags = 0;

    /* Default BGM indicator for overworld */
    gs->BGMusicIndicator = 0x63;

    /* Clear per-map interaction flags */
    gs->CoordInteractionTriggered = 0;
    gs->OWPlayerBusyOrCutscene = 0;

    /* Map-transition tracking byte */
    ST8(0x200F410, 0);

    /* Auxiliary struct at 0x200ACE0: clear, set sentinel in byte_200ACFC */
    ST8(0x200ACE0,          0);
    ST32(0x200ACE0 + 0x18,  0);
    ST32(0x200ACE0 + 0x20,  0);
    ST8(0x200ACE0 + 0x1C,   0xFF);

    /* Allow the player to move in the new location */
    call_set_player_can_move((uintptr_t)gs);

    /* Camera interaction flag and global transition byte */
    ST8(0x20099CC, 0);  /* eCamera + 0x4C */
    ST8(0x20096D0, 0);  /* eRenderDirtyFlags */

    call_sub_8004702((uintptr_t)gs);

    /* Clear navigation / interaction event flags */
    call_evt_clear(EVT_1703);
    call_evt_clear(EVT_171B);
    call_evt_clear(EVT_1715);  /* CUR_DIR_LOCKED */
    call_evt_clear(EVT_172D);

    /* Reset scenario effects, ack flag bytes, pet menu, encryption pack list */
    call_clear_effect_active((uintptr_t)gs);
    call_ack_new_flag_byte((uintptr_t)gs);
    call_pet_clear_menu((uintptr_t)gs);
    call_encryption_apply_pack((uintptr_t)gs);

    /* Clear "transition pending" (EVENT_91) */
    call_evt_clear(EVT_0091);

    /* Re-set EVENT_91 if transition-check returns non-zero (original beq skips the set) */
    if (call_sub_803C3E0((uintptr_t)gs) != 0)
        call_evt_set(EVT_0091);

    /* Refresh shop inventory from item table */
    call_shop_copy_item_table((uintptr_t)gs);
}

/* scenario_prepareEnterMap_8004D48(r10 = Toolkit) — preserves r4-r7; r2/r3 from callees are free */
Next scenario_prepareEnterMap_8004D48(void) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    reset_state_for_new_location(G(Toolkit, R10));
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    RETURN_TO_CALLER();
}

/* ── initNewGameData_8004DF0 ── */
/* initNewGameData: sets all game state to fresh-start values and fires one-time init on subsystems */

#define INITIAL_MAP_GROUP   0x100
#define DEFAULT_FACING      4
#define CHIP_RECORD_BYTES   (0x3C * 3)

/* ---------- event-flag helpers ---------- */

/* register form: calls SetEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag(u8 entry_idx, u8 byte_idx) {
    R0 = entry_idx;
    R1 = byte_idx;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: calls SetEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_range(u8 entry_idx, u8 byte_idx, u32 count) {
    R0 = entry_idx;
    R1 = byte_idx;
    R2 = count;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag(u8 entry_idx, u8 byte_idx) {
    R0 = entry_idx;
    R1 = byte_idx;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* ---------- subsystem init helpers (no args) ---------- */

/* register form: calls toolkit_ClearAllEventFlags_802F0C4 outside this file, which has no typed C interface yet */
static void call_clear_all_event_flags(void) { GUEST_CALL(toolkit_ClearAllEventFlags_802F0C4); }

/* register form: calls encryption_initAll_8006d00 outside this file, which has no typed C interface yet */
static void call_encryption_init(void) { GUEST_CALL(encryption_initAll_8006d00); }

/* register form: calls keyItems_ResetInventoryAndGrantScenarioItems_803CD74 outside this file, which has no typed C interface yet */
static void call_reset_key_items(void) { GUEST_CALL(keyItems_ResetInventoryAndGrantScenarioItems_803CD74); }

/* register form: calls resetPaletteScratch_802F2C8 outside this file, which has no typed C interface yet */
static void call_sub_802F2C8(void) { GUEST_CALL(resetPaletteScratch_802F2C8); }

/* register form: calls gameState_resetModeSevenPhaseFour_81284A4 outside this file, which has no typed C interface yet */
static void call_sub_81284A4(void) { GUEST_CALL(gameState_resetModeSevenPhaseFour_81284A4); }

/* register form: calls owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2 outside this file, which has no typed C interface yet */
static void call_owplayer_init(void) { GUEST_CALL(owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2); }

/* register form: calls SetDefaultOWPlayerNaviColorShader outside this file, which has no typed C interface yet */
static void call_owplayer_shader(void) { GUEST_CALL(SetDefaultOWPlayerNaviColorShader); }

/* register form: calls sub_809E304 outside this file, which has no typed C interface yet */
static void call_sub_809E304(void) { GUEST_CALL(sub_809E304); }

/* register form: calls ZeroOWPlayerNaviPaletteIndex outside this file, which has no typed C interface yet */
static void call_owplayer_palette_idx(void) { GUEST_CALL(ZeroOWPlayerNaviPaletteIndex); }

/* register form: calls owPlayer_zeroS2000AA0Param0x4_809e312 outside this file, which has no typed C interface yet */
static void call_owplayer_zero4(void) { GUEST_CALL(owPlayer_zeroS2000AA0Param0x4_809e312); }

/* register form: calls ow_player_clearStateByte_809E3AA outside this file, which has no typed C interface yet */
static void call_sub_809E3AA(void) { GUEST_CALL(ow_player_clearStateByte_809E3AA); }

/* register form: calls resetStruct2000aa0State_809E3B2 outside this file, which has no typed C interface yet */
static void call_reset_2000aa0(void) { GUEST_CALL(resetStruct2000aa0State_809E3B2); }

/* register form: calls Clear_eStruct2000780 outside this file, which has no typed C interface yet */
static void call_clear_e2000780(void) { GUEST_CALL(Clear_eStruct2000780); }

/* register form: calls battle_ClearEStruct2001010_8003A58 outside this file, which has no typed C interface yet */
static void call_battle_clear_2001010(void) { GUEST_CALL(battle_ClearEStruct2001010_8003A58); }

/* register form: calls zeroFill_e2004348 outside this file, which has no typed C interface yet */
static void call_zero_fill_e2004348(void) { GUEST_CALL(zeroFill_e2004348); }

/* register form: calls mysteryData_InitMapGroupTables_809FAF4 outside this file, which has no typed C interface yet */
static void call_mystery_init(void) { GUEST_CALL(mysteryData_InitMapGroupTables_809FAF4); }

/* register form: calls mysteryData_processMapGroups_809F9DC outside this file, which has no typed C interface yet */
static void call_sub_809F9DC(void) { GUEST_CALL(mysteryData_processMapGroups_809F9DC); }

/* register form: calls chatbox_initTextLineBuffer_8049CF8 outside this file, which has no typed C interface yet */
static void call_sub_8049CF8(void) { GUEST_CALL(chatbox_initTextLineBuffer_8049CF8); }

/* register form: calls textScript_buildFolderNameBuffers_804A17A outside this file, which has no typed C interface yet */
static void call_sub_804A17A(void) { GUEST_CALL(textScript_buildFolderNameBuffers_804A17A); }

/* register form: calls clearS2001c04Byte6_811FB78 outside this file, which has no typed C interface yet */
static void call_clear_s2001c04_b6(void) { GUEST_CALL(clearS2001c04Byte6_811FB78); }

/* register form: calls shop_resetStockTable_8048C68 outside this file, which has no typed C interface yet */
static void call_shop_reset(void) { GUEST_CALL(shop_resetStockTable_8048C68); }

/* register form: calls clearSetFlags_80355a8 outside this file, which has no typed C interface yet */
static void call_clear_set_flags(void) { GUEST_CALL(clearSetFlags_80355a8); }

/* register form: calls memBlock_ClearWorkArea_802D638 outside this file, which has no typed C interface yet */
static void call_memblock_clear(void) { GUEST_CALL(memBlock_ClearWorkArea_802D638); }

/* register form: calls clearWorkBuffer_2000DC0_80356EC outside this file, which has no typed C interface yet */
static void call_clear_work_2000dc0(void) { GUEST_CALL(clearWorkBuffer_2000DC0_80356EC); }

/* register form: calls initGameProgressBuffer_803532c outside this file, which has no typed C interface yet */
static void call_init_progress_buf(void) { GUEST_CALL(initGameProgressBuffer_803532c); }

/* register form: calls sub_8021D36 outside this file, which has no typed C interface yet */
static void call_sub_8021D36(void) { GUEST_CALL(sub_8021D36); }

/* register form: calls zeroFill_e2002230 outside this file, which has no typed C interface yet */
static void call_zero_fill_e2002230(void) { GUEST_CALL(zeroFill_e2002230); }

/* register form: calls clearToolkitUnk2002230RecordFields_81376E8 outside this file, which has no typed C interface yet */
static void call_clear_record_fields(void) { GUEST_CALL(clearToolkitUnk2002230RecordFields_81376E8); }

/* register form: calls timer_setNoTimeout_8137700 outside this file, which has no typed C interface yet */
static void call_timer_no_timeout(void) { GUEST_CALL(timer_setNoTimeout_8137700); }

/* register form: calls clearChipGiftRecordAndTakeChipsSlot0_8137808 outside this file, which has no typed C interface yet */
static void call_clear_chip_gift(void) { GUEST_CALL(clearChipGiftRecordAndTakeChipsSlot0_8137808); }

/* register form: calls battle_initSlotsOrderPhaseB_80133EC outside this file, which has no typed C interface yet */
static void call_battle_init_slots(void) { GUEST_CALL(battle_initSlotsOrderPhaseB_80133EC); }

/* register form: calls toolkit_resetToolState_813B768 outside this file, which has no typed C interface yet */
static void call_reset_tool_state(void) { GUEST_CALL(toolkit_resetToolState_813B768); }

/* register form: calls zeroFill_813B934 outside this file, which has no typed C interface yet */
static void call_zero_fill_813B934(void) { GUEST_CALL(zeroFill_813B934); }

/* register form: calls eraseMem_ClearBuffer_813C324 outside this file, which has no typed C interface yet */
static void call_erase_clear(void) { GUEST_CALL(eraseMem_ClearBuffer_813C324); }

/* register form: calls clearWorkArea_200DCF0_8121144 outside this file, which has no typed C interface yet */
static void call_clear_work_200dcf0(void) { GUEST_CALL(clearWorkArea_200DCF0_8121144); }

/* register form: calls initNewGame_clearFirstEntryPair_800AAF2 outside this file, which has no typed C interface yet */
static void call_sub_800AAF2(void) { GUEST_CALL(initNewGame_clearFirstEntryPair_800AAF2); }

/* register form: calls clearWorkArea_2000FA0_800AB22 outside this file, which has no typed C interface yet */
static void call_clear_work_2000fa0(void) { GUEST_CALL(clearWorkArea_2000FA0_800AB22); }

/* register form: calls reqBBS_813E616 outside this file, which has no typed C interface yet */
static void call_reqbbs_1(void) { GUEST_CALL(reqBBS_813E616); }

/* register form: calls reqBBS_initMemory_813F9DA outside this file, which has no typed C interface yet */
static void call_reqbbs_init_mem(void) { GUEST_CALL(reqBBS_initMemory_813F9DA); }

/* register form: calls reqBBS_8140984 outside this file, which has no typed C interface yet */
static void call_reqbbs_2(void) { GUEST_CALL(reqBBS_8140984); }

/* ---------- parameterized helpers ---------- */

/* register form: calls copyOamEntry_80AA004 outside this file, which has no typed C interface yet */
static void call_sub_80aa004(u32 table_idx) {
    R0 = table_idx;
    GUEST_CALL(copyOamEntry_80AA004);
}

/* register form: calls palette_copyTableRow_80AA104 outside this file, which has no typed C interface yet */
static void call_palette_copy_row(u32 table_idx) {
    R0 = table_idx;
    GUEST_CALL(palette_copyTableRow_80AA104);
}

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void call_zero_fill_word(u32 mem, u32 num_bytes) {
    R0 = mem;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: calls sChip_loadRecordIntoSlot_8021AB4 outside this file, which has no typed C interface yet */
static void call_schip_load_record(u32 src, u32 slot) {
    R0 = src;
    R1 = slot;
    GUEST_CALL(sChip_loadRecordIntoSlot_8021AB4);
}

/* register form: calls loadIndexedPaletteToBuffer_802E240 outside this file, which has no typed C interface yet */
static void call_load_indexed_palette(u32 idx) {
    R0 = idx;
    GUEST_CALL(loadIndexedPaletteToBuffer_802E240);
}

/* ---------- main typed function ---------- */

static void init_new_game_data(Toolkit *toolkit) {
    GameState *gs = toolkit->GameStatePtr;

    /* Zero out / set initial GameState fields */
    gs->Ptr_20 = 0;
    ST16((uintptr_t)gs + oGameState_LastMapGroup, 0xFFFF);
    gs->ProtectedZenny = 0;
    gs->ProtectedBugfrags = 0;
    gs->AntiTamperFlags = 0;
    gs->ZennyChecksumMirror = 0xFFFFFFFF;
    gs->ProtectedBugfragsObfuscated = 0xFFFFFFFF;
    ST32((uintptr_t)gs + oGameState_CurBattleDataPtr, 0);
    gs->SavedChipDescByte = 0;
    gs->CurPETNavi = 0;
    gs->LastMapChangeCounter = 0xFF;

    /* Zero out / set initial S2001c04 (scenario-state) fields */
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    s2001c04->GameTimeFrames = 0;
    ST8((uintptr_t)s2001c04 + 5, 1);
    s2001c04->EncounterStepAccumulator = 0;
    s2001c04->EncounterRollValue = 0;
    s2001c04->Unk_1c = 0;
    ST16((uintptr_t)s2001c04 + 0x8, 0);
    ST16((uintptr_t)s2001c04 + 0xA, 0);
    ST16((uintptr_t)s2001c04 + 0xC, 0);
    ST16((uintptr_t)s2001c04 + 0x10, 0);
    ST32(s2001c04 + 0x0, 0);
    ST32((uintptr_t)s2001c04 + 0x30, 0);
    s2001c04->EncounterGate = 0;
    s2001c04->EncounterGateFlag = 0;
    s2001c04->MapMusic = 0x63;
    ST16((uintptr_t)s2001c04 + 0x16, 0);

    /* Clear event flags, init encryption, reset key items */
    call_clear_all_event_flags();
    call_encryption_init();
    call_reset_key_items();

    gs->PendingByte = 0;
    gs->Unk_78 = 0;

    /* Overworld player / struct reset */
    call_sub_802F2C8();
    call_sub_81284A4();
    call_owplayer_init();
    call_owplayer_shader();
    call_sub_809E304();
    call_owplayer_palette_idx();
    call_owplayer_zero4();
    call_sub_809E3AA();
    call_reset_2000aa0();
    call_clear_e2000780();
    call_battle_clear_2001010();
    call_zero_fill_e2004348();

    /* Mystery data, shop */
    call_mystery_init();
    call_sub_809F9DC();
    call_sub_8049CF8();
    call_sub_804A17A();
    call_clear_s2001c04_b6();
    call_shop_reset();

    /* Set scenario event flags */
    set_event_flag(0x17, 0x1D);          /* EVENT_PET_NAVI_ACTIVE */
    set_event_flag(4, 1);                /* EVENT_401 */
    set_event_flag_range(4, 0xE7, 2);    /* EVENT_4E7–4E8 */
    set_event_flag(4, 0x6D);             /* EVENT_46D */
    set_event_flag(4, 0x83);             /* EVENT_483 */
    set_event_flag_range(0, 1, 3);       /* EVENT_1–3 */
    set_event_flag(0, 4);                /* EVENT_4 */
    set_event_flag_range(0, 6, 8);       /* EVENT_6–D */
    set_event_flag_range(0, 0xF, 2);     /* EVENT_F–10 */
    set_event_flag_range(5, 0xEE, 3);    /* EVENT_5EE–5F0 */
    set_event_flag_range(0, 0x31, 2);    /* EVENT_31–32 */
    set_event_flag_range(0, 0x3B, 3);    /* EVENT_3B–3D */
    set_event_flag(0, 0x72);             /* EVENT_72 */
    set_event_flag_range(0, 0x73, 7);    /* EVENT_73–79 */
    set_event_flag_range(9, 0xF6, 9);    /* EVENT_9F6–9FE */
    set_event_flag(0, 0x87);             /* EVENT_87 */
    set_event_flag(0, 0x89);             /* EVENT_89 */
    set_event_flag(8, 0x7D);             /* EVENT_87D */
    set_event_flag(0xA, 0x99);           /* EVENT_A99 */
    set_event_flag_range(0xB, 0xFD, 3);  /* EVENT_BFD–BFF */
    set_event_flag(0, 0x70);             /* EVENT_70 */
    set_event_flag(0, 0x8A);             /* EVENT_8A */
    set_event_flag_range(0xC, 0xD7, 4);  /* EVENT_CD7–CD9 */
    set_event_flag(0, 0x8C);             /* EVENT_8C */
    set_event_flag(0xC, 0xE6);           /* EVENT_CE6 */
    set_event_flag_range(0xF, 0xF9, 7);  /* EVENT_FF9–FFF */
    set_event_flag(1, 0x36);             /* EVENT_136 */
    set_event_flag_range(1, 0x38, 2);    /* EVENT_138–139 */
    set_event_flag(1, 0x3A);             /* EVENT_13A */
    set_event_flag_range(1, 0x64, 0x19); /* EVENT_164–17C */
    set_event_flag(0, 0x7B);             /* EVENT_7B */
    set_event_flag(0, 0x7F);             /* EVENT_7F */
    set_event_flag(0, 0x81);             /* EVENT_81 */
    set_event_flag_range(1, 0x8E, 9);    /* EVENT_18E–196 */
    set_event_flag(0, 0x86);             /* EVENT_86 */
    set_event_flag_range(1, 0xCE, 6);    /* EVENT_1CE–1D3 */
    set_event_flag(0x10, 1);             /* EVENT_1001 */
    set_event_flag(6, 0x8E);             /* EVENT_68E */
    clear_event_flag(6, 0x8F);           /* EVENT_68F */
    set_event_flag_range(0, 0x82, 2);    /* EVENT_82–83 */
    set_event_flag(0, 0x85);             /* EVENT_85 */

    call_clear_set_flags();

    set_event_flag(0, 0x38);             /* EVENT_38 */
    set_event_flag(0, 0x39);             /* EVENT_39 */
    set_event_flag(0, 0x11);             /* EVENT_11 */

    /* Palette / memory work-area init */
    call_sub_80aa004(0);
    call_palette_copy_row(0);
    call_memblock_clear();
    call_clear_work_2000dc0();

    /* Set initial map / location / facing */
    gs->MapId = INITIAL_MAP_GROUP;
    gs->SavedRealWorldMapId = INITIAL_MAP_GROUP;
    gs->SavedInternetMapId = INITIAL_MAP_GROUP;
    gs->GameProgress = 0;
    gs->MapSubArea = 0;
    gs->ChatboxMessageSlot = 0;
    gs->PlayerX = 0;
    gs->SavedRealWorldX = 0;
    gs->SavedInternetX = 0;
    gs->PlayerY = 0;
    gs->SavedRealWorldY = 0;
    gs->SavedInternetY = 0;
    gs->PlayerZ = 0;
    gs->SavedRealWorldZ = 0;
    gs->SavedInternetZ = 0;
    gs->FacingDirectionAfterWarp = DEFAULT_FACING;
    gs->SavedRealWorldFacingDirection = DEFAULT_FACING;
    gs->SavedInternetFacingDirection = DEFAULT_FACING;

    /* Game progress buffer + chip/battle/tool init */
    call_init_progress_buf();
    call_sub_8021D36();

    /* Zero chip record table */
    u32 chip_mem = toolkit->S_Chip_2002178_Ptr;
    call_zero_fill_word(chip_mem, CHIP_RECORD_BYTES);

    call_zero_fill_e2002230();
    call_schip_load_record(A_byte_80213AC, 0);
    call_clear_record_fields();
    call_timer_no_timeout();
    call_clear_chip_gift();
    call_battle_init_slots();
    call_reset_tool_state();
    call_zero_fill_813B934();
    call_erase_clear();
    call_clear_work_200dcf0();
    call_sub_800AAF2();
    call_clear_work_2000fa0();

    /* Palette + reqBBS init */
    call_load_indexed_palette(1);
    call_reqbbs_1();
    call_reqbbs_init_mem();

    /* Clear late-game flags */
    clear_event_flag(0x17, 0x3A);         /* EVENT_173A */
    clear_event_flag(0x17, 0x3D);         /* EVENT_IN_SLIPRUN_STATE */
    clear_event_flag(0x17, 0x3E);         /* EVENT_173E */
    clear_event_flag(0x17, 0x3F);         /* EVENT_173F */

    call_reqbbs_2();
}

/* initNewGameData_8004DF0() -> (r2, r4-r12 preserved/callee-side-effects) */
Next initNewGameData_8004DF0(void) {
    init_new_game_data(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── cbGameState_80050EC ── */
/*
 * cbGameState_80050EC — one tick of the top-level game state machine.
 *
 * Reads the current GameState from the toolkit, runs the subsystem handler
 * selected by its SubsystemIndex through GameStateJumptable, then ticks both
 * hardware RNGs. All registers the original leaves behind (r0-r3 and the
 * flags) come straight out of the last callee; r4-r7 are restored to the
 * caller's values, exactly as the original's push/pop does.
 */

/* register form: calls GetRNG outside this file, which has no typed C interface yet.
 * The result is discarded by the caller, so R0 is left as GetRNG leaves it. */
static void call_GetRNG(void) {
    GUEST_CALL(GetRNG);
}

/* register form: calls GetRNGSecondary outside this file, which has no typed C
 * interface yet. R0/R1 and the flags are left exactly as the callee leaves them,
 * since they are this function's observable outputs. */
static void call_GetRNGSecondary(void) {
    GUEST_CALL(GetRNGSecondary);
}

/* register form: the subsystem handler is selected at run time from
 * GameStateJumptable, so the call has no single typed C interface to wrap.
 * Call state matches the original `mov lr, pc / bx r0`: R0 holds the handler's
 * own address (left over from the table load), R1 the raw subsystem index byte,
 * and R5 the GameState pointer the handlers use as their self. */
static void call_subsystem_handler(u32 index, u32 game_state) {
    R0 = LD32(A_GameStateJumptable + index);
    R1 = index;
    R5 = game_state;
    switch (index) {
    case 0x00: GUEST_CALL(EnterMap); break;
    case 0x04: GUEST_CALL(gamestate_OnMapUpdate_8005268); break;
    case 0x08: GUEST_CALL(battle_init_80052D8); break;
    case 0x0C: GUEST_CALL(HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap); break;
    case 0x10: GUEST_CALL(overworld_owMap_renderAndTickSubsystems_800536E); break;
    case 0x14: GUEST_CALL(scene_nextOrUpdate_80053E4); break;
    case 0x18: GUEST_CALL(pet_menuUpdateAndHandleExit_8005462); break;
    case 0x1C: GUEST_CALL(gameState_runFrameAndTeardownOnFadeEnd_800555A); break;
    case 0x20: GUEST_CALL(scenario_finalizeFrameOrRestart_8005642); break;
    case 0x24: GUEST_CALL(gameState_tickFrameAndHandleFadeTransition); break;
    case 0x28: GUEST_CALL(start_reloadDuringFadeTick); break;
    case 0x2C: GUEST_CALL(pet_tickSceneAndReloadOnFade); break;
    case 0x30: GUEST_CALL(gamestate_runOverworldSceneStep_80055CE); break;
    case 0x34: GUEST_CALL(mainState_runFrame_8005814); break;
    case 0x38: GUEST_CALL(pet_perFrameTickWithFadeReset); break;
    }
}

/* Run the active game state subsystem, then advance both RNG counters. */
static void game_state_update(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    u32 subsystem  = game_state->SubsystemIndex;

    call_subsystem_handler(subsystem, (uintptr_t)game_state);
    call_GetRNG();
    call_GetRNGSecondary();
}

/* cbGameState_80050EC (r10 = toolkit) */
Next cbGameState_80050EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    game_state_update(G(Toolkit, R10));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── EnterMap ── */
/* EnterMap — map-entry gamestate routine (0x08005148).
 *
 * Prepares everything needed to walk around on the overworld: resets graphics
 * state, rebuilds the map object structs, clears scenario/event/cutscene state,
 * loads the destination map's graphics, then hands control to the on-map update
 * subsystem. While a screen fade is still running it does nothing and returns
 * to its caller immediately.
 */

/* IsScreenFadeActive answers in Z (set = a fade is running). When it does,
 * EnterMap returns straight to its caller, so the callee's leftover r0/r1 are
 * part of EnterMap's observable result and must be handed back untouched. */
struct FadeCheck_EnterMap {
    bool fade_active;
    u32 leftover_r0;
    u32 leftover_r1;
};

/* What the adapter has to write back. nz_value is the value whose N/Z the
 * adapter reproduces: on the normal path the original's last flag write is
 * `movs r0, #4` (N clear, Z clear); on the fade-active early return the
 * callee's boolean answer (Z set, N clear) is reproduced by 0. */
struct EnterMapExit {
    u32 r0;
    u32 r1;
    u32 nz_value;
};

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static struct FadeCheck_EnterMap check_screen_fade_EnterMap(void) {
    struct FadeCheck_EnterMap fade;
    GUEST_CALL(IsScreenFadeActive);
    fade.fade_active = ZERO_FLAG();   /* Z set: a fade is still running */
    fade.leftover_r0 = R0;
    fade.leftover_r1 = R1;
    return fade;
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void reset_all_graphics_state(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void run_setup_step_and_clear_work_area(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_EnterMap(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls InitializeOverworldMapObjectStructs outside this file, which has no typed C interface yet */
static void initialize_overworld_map_object_structs(void) {
    GUEST_CALL(InitializeOverworldMapObjectStructs);
}

/* register form: calls copy_8002668 outside this file, which has no typed C interface yet */
static void call_copy_8002668(void) {
    GUEST_CALL(copy_8002668);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void zero_fill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void scenario_init_effect_state(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void zero_fill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls eventflags_ClearTwoHalfwordsAt2DE_802F0D8 outside this file, which has no typed C interface yet */
static void eventflags_clear_two_halfwords_at_2DE(void) {
    GUEST_CALL(eventflags_ClearTwoHalfwordsAt2DE_802F0D8);
}

/* register form: calls eventFlags_ClearRangeAt2C8_802F0F4 outside this file, which has no typed C interface yet */
static void eventflags_clear_range_at_2C8(void) {
    GUEST_CALL(eventFlags_ClearRangeAt2C8_802F0F4);
}

/* register form: calls cutscene_forceEndCurrent_8036EFE outside this file, which has no typed C interface yet */
static void cutscene_force_end_current(void) {
    GUEST_CALL(cutscene_forceEndCurrent_8036EFE);
}

/* register form: calls clearCutsceneScriptPosIfMagicValue0x1_8036F24 outside this file, which has no typed C interface yet */
static void clear_cutscene_script_pos_if_magic_value_1(void) {
    GUEST_CALL(clearCutsceneScriptPosIfMagicValue0x1_8036F24);
}

/* register form: calls clearBattleStateIfEvent1708Pending_809F90C outside this file, which has no typed C interface yet */
static void call_sub_809F90C(void) {
    GUEST_CALL(clearBattleStateIfEvent1708Pending_809F90C);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_EnterMap(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_test(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();          /* Z clear: the flag is set */
}

/* register form: calls battle_resetStateForNewBattle_803F6B0 outside this file, which has no typed C interface yet */
static void call_sub_803F6B0(u32 arg) {
    R0 = arg;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
}

/* register form: calls sub_803F500 outside this file, which has no typed C interface yet */
static void call_sub_803F500(void) {
    GUEST_CALL(sub_803F500);
}

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void randomize_extra_toolkit_pointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_cur_navi_stat_boosts_EnterMap(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* register form: calls battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC outside this file, which has no typed C interface yet;
 * it takes the game state in r5 */
static void init_map_state_8000FAC(u32 game_state) {
    R5 = game_state;
    GUEST_CALL(battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC);
}

/* register form: calls navi_updateRealWorldMapFlag_80355EC outside this file, which has no typed C interface yet */
static void call_sub_80355EC(void) {
    GUEST_CALL(navi_updateRealWorldMapFlag_80355EC);
}

/* register form: calls gameState_setUnk09_8001172 outside this file, which has no typed C interface yet */
static void call_sub_8001172(u32 arg) {
    R0 = arg;
    GUEST_CALL(gameState_setUnk09_8001172);
}

/* register form: calls triggerSomeUpdateForInternetOrRealWorld_8033948 outside this file, which has no typed C interface yet */
static void trigger_update_for_internet_or_real_world(void) {
    GUEST_CALL(triggerSomeUpdateForInternetOrRealWorld_8033948);
}

/* register form: calls SetRenderInfoLCDControl outside this file, which has no typed C interface yet */
static void set_render_info_lcd_control(u16 value) {
    R0 = value;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* register form: calls LoadGFXAnimsForMapGroup outside this file, which has no typed C interface yet */
static void load_gfx_anims_for_map_group(u8 map_group, u8 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(LoadGFXAnimsForMapGroup);
}

/* register form: calls map_lookupMapIdByGroupAndNumber_8001708 outside this file, which has no typed C interface yet */
static void map_lookup_map_id_by_group_and_number(u8 map_group, u8 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(map_lookupMapIdByGroupAndNumber_8001708);
}

/* register form: calls map_8034B4C outside this file, which has no typed C interface yet */
static void call_map_8034B4C(u8 map_group, u8 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(map_8034B4C);
}

/* register form: calls EnterMap_RunMapGroupAsmFunction_8030A00 outside this file, which has no typed C interface yet */
static void enter_map_run_map_group(u8 map_group) {
    R0 = map_group;
    GUEST_CALL(EnterMap_RunMapGroupAsmFunction_8030A00);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade_EnterMap(u32 param1, u32 param2) {
    R0 = param1;
    R1 = param2;
    GUEST_CALL(SetScreenFade);
}

/* Body of EnterMap. `toolkit` is the r10 toolkit base the caller provides;
 * the game state pointer is read from it. */
static struct EnterMapExit enter_map(Toolkit *toolkit) {
    struct EnterMapExit out;

    /* While a screen fade is running, leave everything alone: the caller sees
     * the callee's registers and flags unchanged. */
    struct FadeCheck_EnterMap fade = check_screen_fade_EnterMap();
    if (fade.fade_active) {
        out.r0 = fade.leftover_r0;
        out.r1 = fade.leftover_r1;
        out.nz_value = 0;         /* boolean answer: N clear, Z set */
        return out;
    }

    reset_all_graphics_state();
    run_setup_step_and_clear_work_area();
    call_sub_80027C4_EnterMap();
    initialize_overworld_map_object_structs();
    call_copy_8002668();
    zero_fill_80024A2();
    scenario_init_effect_state();
    zero_fill_8003AB2();
    eventflags_clear_two_halfwords_at_2DE();
    eventflags_clear_range_at_2C8();
    cutscene_force_end_current();
    clear_cutscene_script_pos_if_magic_value_1();
    call_sub_809F90C();

    clear_event_flag_EnterMap(0x1731);     /* EVENT_1731 */

    call_sub_803F6B0(0);
    call_sub_803F500();
    randomize_extra_toolkit_pointers();

    /* Re-read the current navi's stat boosts unless EVENT_1741 suppresses it. */
    if (!event_flag_test(0x1741))
        reload_cur_navi_stat_boosts_EnterMap();

    GameState *game_state = toolkit->GameStatePtr;

    init_map_state_8000FAC((uintptr_t)game_state);
    call_sub_80355EC();
    call_sub_8001172(0);

    /* Clear leftover interaction/coordination state from the previous map. */
    game_state->SavedByte = 0;
    game_state->CoordInteractionValue = 0;
    game_state->ChipDescDirtyFlag = 0;
    game_state->FrameCountdown = 0;

    /* Drop all the temporary mode flags a cutscene/battle may have left set. */
    clear_event_flag_EnterMap(0x1719);     /* EVENT_1719 */
    clear_event_flag_EnterMap(0x1701);     /* EVENT_NPC_OBJECTS_DISABLED */
    clear_event_flag_EnterMap(0x1702);     /* EVENT_NON_NPC_ANIMATION_LOCKED */
    clear_event_flag_EnterMap(0x1700);     /* EVENT_1700 */
    clear_event_flag_EnterMap(0x1707);     /* EVENT_PET_DISABLED */
    clear_event_flag_EnterMap(0x1739);     /* EVENT_1739 */
    clear_event_flag_EnterMap(0x1732);     /* EVENT_1732 */
    clear_event_flag_EnterMap(0x01BB);     /* EVENT_1BB */

    trigger_update_for_internet_or_real_world();
    set_render_info_lcd_control(0x1740);

    /* Load the destination map's graphics and per-map tables. The group/number
     * bytes are re-read before each call, as the original does. */
    u8 map_group  = game_state->MapGroup;
    u8 map_number = game_state->MapNumber;
    load_gfx_anims_for_map_group(map_group, map_number);

    map_group  = game_state->MapGroup;
    map_number = game_state->MapNumber;
    map_lookup_map_id_by_group_and_number(map_group, map_number);

    map_group  = game_state->MapGroup;
    map_number = game_state->MapNumber;
    call_map_8034B4C(map_group, map_number);

    map_group = game_state->MapGroup;
    enter_map_run_map_group(map_group);

    /* Leaving a map ends SlipRun mode and its follow-up flags. */
    clear_event_flag_EnterMap(0x173D);     /* EVENT_IN_SLIPRUN_STATE */
    clear_event_flag_EnterMap(0x173E);     /* EVENT_173E */
    clear_event_flag_EnterMap(0x173F);     /* EVENT_173F */

    /* Start the fade-in from the parameters the caller stored, then reset them
     * for the next transition. */
    set_screen_fade_EnterMap(game_state->EnterMapFadeParam1,
                    game_state->EnterMapFadeParam2);

    game_state->EnterMapFadeParam1 = 8;
    game_state->EnterMapFadeParam2 = 0x10;

    /* Clear the warp-state byte. */
    Warp2011bb0 *warp = toolkit->Warp2011bb0_Ptr;
    warp->WarpState = 0;

    /* Hand control to the on-map update subsystem (gamestate_OnMapUpdate). */
    game_state->SubsystemIndex = 4;

    out.r0 = 4;
    out.r1 = 0;
    out.nz_value = 4;
    return out;
}

/* EnterMap(r10 = toolkit) -> r0 = 4, r1 = 0, r5 = game state, flags from `movs r0, #4`.
 * r2/r3 and r4–r12 are whatever the last callee left behind, which the guest
 * calls already placed in the registers, so the adapter leaves them alone. */
Next EnterMap(void) {
    struct EnterMapExit out = enter_map(G(Toolkit, R10));
    R0 = out.r0;
    R1 = out.r1;
    SET_FLAGS_NZ(out.nz_value);
    RETURN_TO_CALLER();
}

/* ── gamestate_OnMapUpdate_8005268 ── */
/* register form: calls clearCutsceneScriptPosIfMagicValue0x1_8036F24 outside this file, which has no typed C interface yet */
static void call_clearCutsceneScriptPos(void) {
    GUEST_CALL(clearCutsceneScriptPosIfMagicValue0x1_8036F24);
}

/* register form: calls cutscene_8034BB8 outside this file, which has no typed C interface yet */
static void call_cutsceneUpdate(void) {
    GUEST_CALL(cutscene_8034BB8);
}

/* register form: calls ZeroFillObjectInteractionAreas_800378C outside this file, which has no typed C interface yet */
static void call_zeroFillInteractionAreas(void) {
    GUEST_CALL(ZeroFillObjectInteractionAreas_800378C);
}

/* register form: calls TryUpdateEachOWPlayerObject_8003BA2 outside this file, which has no typed C interface yet */
static void call_updatePlayerObjects(void) {
    GUEST_CALL(TryUpdateEachOWPlayerObject_8003BA2);
}

/* register form: calls TryUpdateEachOverworldNPCObject_800461E outside this file, which has no typed C interface yet */
static void call_updateNpcObjects(void) {
    GUEST_CALL(TryUpdateEachOverworldNPCObject_800461E);
}

/* register form: calls TryUpdateEachOverworldMapObject_80048D2 outside this file, which has no typed C interface yet */
static void call_updateMapObjects(void) {
    GUEST_CALL(TryUpdateEachOverworldMapObject_80048D2);
}

/* register form: calls npc_checkProximityDiamond_809F942 outside this file, which has no typed C interface yet */
static void call_sub_809F942(void) {
    GUEST_CALL(npc_checkProximityDiamond_809F942);
}

/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_eventDispatch(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls checkOWObjectInteractions_80037f4 outside this file, which has no typed C interface yet */
static void call_checkObjectInteractions(void) {
    GUEST_CALL(checkOWObjectInteractions_80037f4);
}

/* register form: calls camera_802FFF4 outside this file, which has no typed C interface yet */
static void call_updateCamera(void) {
    GUEST_CALL(camera_802FFF4);
}

/* register form: calls scrollBGTileMapToCamera_8030580 outside this file, which has no typed C interface yet */
static void call_scrollBGTileMap(void) {
    GUEST_CALL(scrollBGTileMapToCamera_8030580);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npcDrawSprites(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_runArmedCallback(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls owMap_checkWarpTrigger_80058D0 outside this file, which has no typed C interface yet */
static void call_sub_80058D0(void) {
    GUEST_CALL(owMap_checkWarpTrigger_80058D0);
}

/* register form: calls checkThenStartBattle_8005A8C outside this file, which has no typed C interface yet */
static void call_checkThenStartBattle(void) {
    GUEST_CALL(checkThenStartBattle_8005A8C);
}

/* register form: calls nullsub_8005B6A outside this file, which has no typed C interface yet */
static void call_nullsub_8005B6A(void) {
    GUEST_CALL(nullsub_8005B6A);
}

/* register form: calls gamestate_openPetMenuOnStartPress_8005AF4 outside this file, which has no typed C interface yet */
static void call_sub_8005AF4(void) {
    GUEST_CALL(gamestate_openPetMenuOnStartPress_8005AF4);
}

/* Per-frame overworld map update: cutscene, object movement, interactions,
 * camera, tile scroll, sprite drawing, events, and battle check. */
static void map_update_body(GameState *game_state) {
    /* Clear any pending cutscene scripting position marker */
    call_clearCutsceneScriptPos();

    /* Advance active cutscene state machine */
    call_cutsceneUpdate();

    /* Reset coordinate-interaction flag for this frame */
    game_state->CoordInteractionValue = 0;

    /* Wipe interaction areas (collision zones around objects) */
    call_zeroFillInteractionAreas();

    /* Update player, NPC, and map object positions/animation */
    call_updatePlayerObjects();
    call_updateNpcObjects();
    call_updateMapObjects();

    /* Miscellaneous state poll */
    call_sub_809F942();

    /* Process dispatched events */
    call_eventDispatch();

    /* Per-object update passes */
    call_sub_80039AA_gamestate_OnMapUpdate_8005268();
    call_sub_8003AFA_gamestate_OnMapUpdate_8005268();

    /* Check whether the player touched an interactive object */
    call_checkObjectInteractions();

    /* Update camera position toward the player */
    call_updateCamera();

    /* Scroll the BG tile map to match the camera */
    call_scrollBGTileMap();

    /* Additional overworld subsystems */
    call_sub_80027B4_gamestate_OnMapUpdate_8005268();
    call_sub_800286C_gamestate_OnMapUpdate_8005268();
    call_sub_8003BF4_gamestate_OnMapUpdate_8005268();
    call_sub_8003E98_gamestate_OnMapUpdate_8005268();

    /* Render NPC sprites into OAM */
    call_npcDrawSprites();

    /* Further sprite/object drawing passes */
    call_sub_8004298_gamestate_OnMapUpdate_8005268();
    call_sub_8004590_gamestate_OnMapUpdate_8005268();
    call_sub_8004934_gamestate_OnMapUpdate_8005268();

    /* Fire any armed event callback for this frame */
    call_runArmedCallback();

    /* Miscellaneous map-state update */
    call_sub_80058D0();

    /* Random encounter check → possibly start a battle */
    call_checkThenStartBattle();

    /* Stub (placeholder for a future feature) */
    call_nullsub_8005B6A();

    /* Final per-frame housekeeping */
    call_sub_8005AF4();
}

/* gamestate_OnMapUpdate_8005268(r5 = GameState*) */
Next gamestate_OnMapUpdate_8005268(void) {
    map_update_body(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_init_80052D8 ── */
/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_dispatch_80339CC(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npc_drawSprites_800467C(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_event_runArmedCallback_80024AE(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls tickCountdownGate_803F530 outside this file, which has no typed C interface yet.
 * Returns true when the countdown has finished (Z set). */
static bool tick_countdown_gate_done(void) {
    GUEST_CALL(tickCountdownGate_803F530);
    return ZERO_FLAG();
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet.
 * Returns true while a screen fade is in progress (Z clear). */
static bool is_screen_fade_active_battle_init_80052D8(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();
}

/* register form: calls endBattleAndEnterMap_800531C outside this file, which has no typed C interface yet */
static void call_sub_800531C(void) {
    GUEST_CALL(endBattleAndEnterMap_800531C);
}

/* Battle scene init: runs the per-frame dispatch and the various sub-systems, then, once the
 * start countdown has finished and the screen fade is still in progress, hands control to the
 * battle main loop (endBattleAndEnterMap_800531C). */
static void do_battle_init(void) {
    call_dispatch_80339CC();
    call_sub_80039AA();
    call_sub_8003AFA();
    call_sub_80027B4();
    call_sub_800286C();
    call_sub_8003BF4();
    call_sub_8003E98();
    call_npc_drawSprites_800467C();
    call_sub_8004298();
    call_sub_8004590();
    call_sub_8004934();
    call_event_runArmedCallback_80024AE();

    if (tick_countdown_gate_done() && is_screen_fade_active_battle_init_80052D8()) {
        call_sub_800531C();
    }
}

Next battle_init_80052D8(void) {
    do_battle_init();
    RETURN_TO_CALLER();
}

/* ── endBattleAndEnterMap_800531C ── */
/* Object type bits freed at the end of a battle (the battle object types). */
#define BATTLE_OBJECT_TYPE_MASK 0x21

/* Subsystem index of the map entry handler that cbGameState_80050EC triggers. */
#define SUBSYSTEM_MAP_ENTRY 0xC

/* Fill word for the logo screen state block, written at the end of a battle. */
#define LOGO_SCREEN_STATE_FILL_WORD 0x2180

/* Register-form helpers: every callee in this sequence is a game function that
 * has no typed C interface yet, so each is invoked through the guest registers. */

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_chatbox_8040818_sub_800531C(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
void free_objects_of_type(u32 typeBits) {
    R0 = typeBits;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls npc_clearOverworldNpcStateWord_8004702 outside this file, which has no typed C interface yet */
static void call_sub_8004702_sub_800531C(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void call_zero_fill_80024A2_sub_800531C(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void call_scenario_initEffectState(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void call_zero_fill_8003AB2_sub_800531C(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void call_randomize_extra_toolkit_pointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
}

/* register form: calls initBattleStructsAndVram_80071D4 outside this file, which has no typed C interface yet */
static void init_battle_structs_and_vram(u32 battleData, u32 gameState) {
    R0 = battleData;
    R5 = gameState;
    GUEST_CALL(initBattleStructsAndVram_80071D4);
}

/* register form: calls WordFill outside this file, which has no typed C interface yet */
void word_fill(u32 dst, u32 word, u32 count) {
    R0 = dst;
    R1 = word;
    R2 = count;
    GUEST_CALL(WordFill);
}

/* End-of-battle teardown: free the chatbox and all battle objects, reset the
 * misc state blocks, then switch the game state to the map entry subsystem
 * (the handler cbGameState_80050EC waits for battle main to end and then
 * triggers the map entry), rebuild the battle structures/VRAM one last time,
 * and fill the logo screen state buffer with the logo fill word. */
static void finish_battle_and_enter_map(void) {
    call_chatbox_8040818_sub_800531C();
    free_objects_of_type(BATTLE_OBJECT_TYPE_MASK);
    call_sub_8004702_sub_800531C();
    call_zero_fill_80024A2_sub_800531C();
    call_scenario_initEffectState();
    call_zero_fill_8003AB2_sub_800531C();
    call_randomize_extra_toolkit_pointers();

    GameState *gameState = eToolkit.GameStatePtr;

    /* queue the enter-map transition */
    gameState->SubsystemIndex = SUBSYSTEM_MAP_ENTRY;

    init_battle_structs_and_vram((uintptr_t)gameState->CurBattleDataPtr, (uintptr_t)gameState);

    word_fill(A_eLogoScreenState, LOGO_SCREEN_STATE_FILL_WORD, ~0u);
}

Next endBattleAndEnterMap_800531C(void) {
    finish_battle_and_enter_map();
    RETURN_TO_CALLER();
}

/* ── HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 state_nibbles;        /* battle_main result r0: state-byte nibbles */
    u32 active_effect_count;  /* battle_main result r1: active-effect count */
    u32 spare_2, spare_3, spare_4, spare_5, spare_6, spare_7, spare_8, spare_9, spare_10, spare_11, spare_12; /* not used by callers */
    bool z, n, c, v;
} call_battle_main_8007800_result;
/* register form: generated wrapper: battle_main_8007800 has no typed C interface yet */
static inline call_battle_main_8007800_result call_battle_main_8007800(u32 r2, u32 r4, GameState *r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_main_8007800);
    return (call_battle_main_8007800_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap: 08005360-0800536E THUMB
 *   inputs:  r2 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 r6 r7 lr
 *   preserved: r4 r5 */

/* Runs one battle_main step. If it returns with Z clear (battle still going),
 * nothing changes. If Z is set (battle over), sets the GameState subsystem
 * index to 0 so the game moves to the EnterMap subsystem next. */
static void run_battle_step_and_maybe_enter_map(u32 battle_arg_2, u32 battle_arg_4, GameState *game_state, u32 battle_arg_6,
                                                u32 battle_arg_7, u32 battle_arg_8, u32 battle_arg_9, u32 battle_arg_11, u32 battle_arg_12) {
    call_battle_main_8007800_result battle_step =
        call_battle_main_8007800(battle_arg_2, battle_arg_4, game_state, battle_arg_6,
                                 battle_arg_7, battle_arg_8, battle_arg_9, battle_arg_11, battle_arg_12);
    if (!battle_step.z)
        return;
    game_state->SubsystemIndex = 0;
}

/* Thin adapter: the callee's register results are already left in the guest
 * registers by the wrapper, so only the call is needed. */
Next HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap(void) {
    run_battle_step_and_maybe_enter_map(R2, R4, G(GameState, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── overworld_owMap_renderAndTickSubsystems_800536E ── */
/* Sound ids for the early warp cue, selected by the GameState byte at +5
 * (ROM table hword_80053E0: 0xE7, 0xEC). */
static const u16 warp_entry_cues[2] = { 0xE7, 0xEC };

/* register form: calls the overworld per-frame update/draw routines
 * (dispatch_80339CC, scenario_runEffectStateJumptable_80039AA, object_dispatchByType_8003AFA, sprite_setRenderFlushState_80027B4, sprite_resetPaletteCount_800286C,
 * owMapObject_renderAll_8003BF4, scene_perFrame_paletteGroupRecordInit_8003E98, npc_drawSprites_800467C, sprite_finalizeBattleSpriteGroupQueue_8004298,
 * sprite_finishGroup_8004590, owMapObject_queueSprites_8004934, event_runArmedCallback_80024AE) outside this
 * file, which have no typed C interface yet */
static void run_overworld_updates(void) {
    GUEST_CALL(dispatch_80339CC);
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    GUEST_CALL(object_dispatchByType_8003AFA);
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
    GUEST_CALL(sprite_resetPaletteCount_800286C);
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
    GUEST_CALL(npc_drawSprites_800467C);
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
    GUEST_CALL(sprite_finishGroup_8004590);
    GUEST_CALL(owMapObject_queueSprites_8004934);
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG(); /* answers in Z: set when no fade is running */
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect_sub_800536E(u32 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void run_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls map_triggerEnterMapOnWarp_8005C04 outside this file, which has no typed C interface yet */
static void map_trigger_enter_on_warp(void) {
    GUEST_CALL(map_triggerEnterMapOnWarp_8005C04);
}

/* GameState::Tick (self in r5): run every overworld subsystem's frame update,
 * then, while a screen fade is running, step the warp countdown in
 * oGameState_FrameCountdown — play cue sounds at fixed steps and, once it expires,
 * finish the warp via the chatbox and the map's on-warp-enter event. */
static void game_state_tick(GameState *self) {
    run_overworld_updates();

    if (!screen_fade_active())
        return;

    s32 countdown = self->FrameCountdown - 1;
    if (countdown < 0) {
        /* Timer ran out (field is still 0 on disk): complete the map warp. */
        run_chatbox_8040818();
        map_trigger_enter_on_warp();
        return;
    }
    self->FrameCountdown = countdown;

    if (countdown == 0x29) {
        play_sound_effect_sub_800536E(0x171); /* late warp cue */
    } else if (countdown == 0x9E) {
        u32 variant = self->MapNumber; /* GameState byte at +5 picks the cue */
        if (variant <= 1)
            play_sound_effect_sub_800536E(warp_entry_cues[variant]);
    }
}

/* overworld_owMap_renderAndTickSubsystems_800536E(r5 = self) -> r8..r12 (left by the callees) */
Next overworld_owMap_renderAndTickSubsystems_800536E(void) {
    game_state_tick(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── scene_nextOrUpdate_80053E4 ── */
/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_dispatch(void) { GUEST_CALL(dispatch_80339CC); }

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA_sub_80053E4(void) { GUEST_CALL(scenario_runEffectStateJumptable_80039AA); }

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA_sub_80053E4(void) { GUEST_CALL(object_dispatchByType_8003AFA); }

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4_sub_80053E4(void) { GUEST_CALL(sprite_setRenderFlushState_80027B4); }

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C_sub_80053E4(void) { GUEST_CALL(sprite_resetPaletteCount_800286C); }

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4_sub_80053E4(void) { GUEST_CALL(owMapObject_renderAll_8003BF4); }

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98_sub_80053E4(void) { GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98); }

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npc_draw_sprites(void) { GUEST_CALL(npc_drawSprites_800467C); }

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298_sub_80053E4(void) { GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298); }

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590_sub_80053E4(void) { GUEST_CALL(sprite_finishGroup_8004590); }

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934_sub_80053E4(void) { GUEST_CALL(owMapObject_queueSprites_8004934); }

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_event_callback(void) { GUEST_CALL(event_runArmedCallback_80024AE); }

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool is_screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG();  /* Z set → fade active → original takes beq */
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_chatbox(void) { GUEST_CALL(chatbox_8040818); }

/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
static void call_free_objects(u32 type) {
    R0 = type;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls clearWorkBuffer_2011A40_80341AA outside this file, which has no typed C interface yet */
static void call_clear_work_buffer(void) { GUEST_CALL(clearWorkBuffer_2011A40_80341AA); }

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void call_reset_all_graphics(u32 toolkit) {
    R7 = toolkit;
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void call_run_setup_step(void) { GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C); }

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_sub_80053E4(void) { GUEST_CALL(sprite_initBattleFadeGfxState_80027C4); }

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void call_zero_fill_80024A2(void) { GUEST_CALL(zeroFill_80024A2); }

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void call_init_effect_state(void) { GUEST_CALL(scenario_initEffectState_8003962); }

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void call_zero_fill_8003AB2(void) { GUEST_CALL(zeroFill_8003AB2); }

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void call_randomize_pointers(void) { GUEST_CALL(RandomizeExtraToolkitPointers); }

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void call_reload_navi_boosts(void) { GUEST_CALL(reloadCurNaviStatBoosts_813c3ac); }

/* register form: calls SetRenderInfoLCDControl outside this file, which has no typed C interface yet */
static void call_set_render_info(u32 value) {
    R0 = value;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* The 32-bit LDR of the literal pool entry word_8005460: the pool holds the
 * hword 0x0040, but ldr reads 4 bytes so the upper half picks up the adjacent
 * instruction encoding (push {r7,lr} = 0xB580), giving 0xB5800040.
 * The callee SetRenderInfoLCDControl uses the low 16 bits; the full word
 * remains in r0 on return and is an observable output. */
#define LCD_CTRL_32BIT  0xB5800040u

/* Per-frame scene update for the GameState dispatch table.
 * Runs NPC/sprite/event updates each frame; if a screen fade is active it
 * returns early. Otherwise it performs a full scene-transition reset:
 * frees objects, clears work buffers, sets the main jump table to step 8,
 * resets graphics, and configures the LCD for the next scene.
 *
 * Returns the final r5 value: the original gamestate pointer on the
 * fade-active path, or toolkit->gameStatePtr on the reset path. */
static u32 scene_update(u32 gamestate, Toolkit *toolkit) {
    /* Per-frame updates: dispatch, NPC AI, sprites, events */
    call_dispatch();
    call_sub_80039AA_sub_80053E4();
    call_sub_8003AFA_sub_80053E4();
    call_sub_80027B4_sub_80053E4();
    call_sub_800286C_sub_80053E4();
    call_sub_8003BF4_sub_80053E4();
    call_sub_8003E98_sub_80053E4();
    call_npc_draw_sprites();
    call_sub_8004298_sub_80053E4();
    call_sub_8004590_sub_80053E4();
    call_sub_8004934_sub_80053E4();
    call_event_callback();

    if (is_screen_fade_active())
        return gamestate;

    /* Scene transition: clear the old scene and prepare the next */
    call_chatbox();
    call_free_objects(0x25);
    call_clear_work_buffer();

    /* Set main jump table index to 8 (next scene) */
    ST8(toolkit->MainJumptableIndexPtr, 8);

    call_reset_all_graphics((uintptr_t)toolkit);
    call_run_setup_step();
    call_sub_80027C4_sub_80053E4();
    call_zero_fill_80024A2();
    call_init_effect_state();
    call_zero_fill_8003AB2();
    call_randomize_pointers();
    call_reload_navi_boosts();

    /* Configure LCD rendering for the new scene */
    call_set_render_info(LCD_CTRL_32BIT);

    /* r5 ends as the game state pointer from the toolkit */
    return (uintptr_t)toolkit->GameStatePtr;
}

/* scene_nextOrUpdate_80053E4(r5 = gamestate, r10 = toolkit) -> r5 */
Next scene_nextOrUpdate_80053E4(void) {
    R5 = scene_update(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── pet_menuUpdateAndHandleExit_8005462 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_map_name_sequence(void);
/* generated wrapper: mapName_runSequence_811EC50 calls its typed function run_map_name_sequence directly (C values, no guest registers) */
static inline void call_mapName_runSequence_811EC50(void) {
    run_map_name_sequence();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_menuUpdateAndHandleExit_8005462 call_dispatch_80339CC_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_menuUpdateAndHandleExit_8005462){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462 call_scenario_runEffectStateJumptable_80039AA_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void dispatch_object_by_type(void);
/* generated wrapper: object_dispatchByType_8003AFA calls its typed function dispatch_object_by_type directly (C values, no guest registers) */
static inline void call_object_dispatchByType_8003AFA_pet_menuUpdateAndHandleExit_8005462(u32 unused_r4, u32 unused_r6) {
    dispatch_object_by_type();
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_pet_menuUpdateAndHandleExit_8005462(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_pet_menuUpdateAndHandleExit_8005462(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_menuUpdateAndHandleExit_8005462 call_owMapObject_renderAll_8003BF4_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_menuUpdateAndHandleExit_8005462){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_pet_menuUpdateAndHandleExit_8005462 call_npc_drawSprites_800467C_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_pet_menuUpdateAndHandleExit_8005462){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_menuUpdateAndHandleExit_8005462(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_pet_menuUpdateAndHandleExit_8005462(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462 call_owMapObject_queueSprites_8004934_pet_menuUpdateAndHandleExit_8005462(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462 call_event_runArmedCallback_80024AE_pet_menuUpdateAndHandleExit_8005462(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462){ R2, R4, R5, R6, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_pet_menuUpdateAndHandleExit_8005462(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_pet_menuUpdateAndHandleExit_8005462(void) {
    copy_init_data_blocks();
}

u32 zero_fill_toolkit_buffer(Toolkit *toolkit);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e2009740(void) {
    zero_fill_toolkit_buffer(&eToolkit);
}

void zero_fill_unk200f3a0_block(Toolkit *toolkit);
/* generated wrapper: zeroFill_e200F3A0 calls its typed function zero_fill_unk200f3a0_block directly (C values, no guest registers) */
static inline void call_zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block(&eToolkit);
}

typedef struct { u32 r4, r5; } call_pet_prepareMenuOnReturn_811F6C0_result;
void prepare_menu_on_return(Toolkit *toolkit);
/* register form: generated wrapper: pet_prepareMenuOnReturn_811F6C0 runs its typed function prepare_menu_on_return directly (the adapter's statements, no GUEST_CALL) */
static inline call_pet_prepareMenuOnReturn_811F6C0_result call_pet_prepareMenuOnReturn_811F6C0(void) {
    prepare_menu_on_return(G(Toolkit, R10));
    return (call_pet_prepareMenuOnReturn_811F6C0_result){ R4, R5 };
}

typedef struct { u32 r3, r5, r8, r9, r10, r11, r12; } call_mainState_resetGameAndGoto28_8005524_result_pet_menuUpdateAndHandleExit_8005462;
u32 reset_game_and_goto_main_state(u32 r4, u32 r5, u32 r6, u32 r7);
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 runs its typed function reset_game_and_goto_main_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_mainState_resetGameAndGoto28_8005524_result_pet_menuUpdateAndHandleExit_8005462 call_mainState_resetGameAndGoto28_8005524_pet_menuUpdateAndHandleExit_8005462(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    R1 = reset_game_and_goto_main_state(R4, R5, R6, R7);
    return (call_mainState_resetGameAndGoto28_8005524_result_pet_menuUpdateAndHandleExit_8005462){ R3, R5, R8, R9, R10, R11, R12 };
}

call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_pet_menuUpdateAndHandleExit_8005462(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_menuUpdateAndHandleExit_8005462(void) {
    hide_chatbox_visible(&eToolkit);
}

typedef struct { GameState *r5; u32 r7, r8, r9, r10, r11, r12; } call_ho_811ED1C_result;
/* register form: generated wrapper: ho_811ED1C has no typed C interface yet */
static inline call_ho_811ED1C_result call_ho_811ED1C(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ho_811ED1C);
    return (call_ho_811ED1C_result){ G(GameState, R5), R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_pet_menuUpdateAndHandleExit_8005462 call_SetScreenFade_pet_menuUpdateAndHandleExit_8005462(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_pet_menuUpdateAndHandleExit_8005462){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_owplayer_state_bytes(void);
/* generated wrapper: owPlayer_ClearStateBytes_D_E_F_809E04C calls its typed function clear_owplayer_state_bytes directly (C values, no guest registers) */
static inline void call_owPlayer_ClearStateBytes_D_E_F_809E04C(void) {
    clear_owplayer_state_bytes();
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_pet_menuUpdateAndHandleExit_8005462(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

#define PETMENU_STATE_CLOSING    4   /* menu is closing: fade out, then go back to the overworld */
#define PETMENU_STATE_EXIT       8   /* menu is done: hand control back to the game state */
#define GAMESTATE_MODE_OVERWORLD 4

/* ClearEventFlagFromImmediate takes the flag split into a high byte (r0) and a low byte (r1) */
static void clear_event_flag_pet_menuUpdateAndHandleExit_8005462(u32 flag) {
    call_ClearEventFlagFromImmediate_pet_menuUpdateAndHandleExit_8005462(flag >> 8, flag & 0xFF);
}

/* One frame of the PET menu: run the menu, update and draw the world behind it,
 * then deal with the menu closing or exiting. */
static void pet_menu_update_and_handle_exit(void) {
    /* On the menu's first frame, start the map name sequence */
    if (ePETMenuData[(A_byte_200DF28 - 0x200DF20)] == 0) {
        ePETMenuData[(A_byte_200DF28 - 0x200DF20)] = 1;
        call_mapName_runSequence_811EC50();
    }

    /* Update the scene and objects, then queue the sprites to draw */
    call_dispatch_80339CC_pet_menuUpdateAndHandleExit_8005462();
    call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462 scenario =
        call_scenario_runEffectStateJumptable_80039AA_pet_menuUpdateAndHandleExit_8005462();
    call_object_dispatchByType_8003AFA_pet_menuUpdateAndHandleExit_8005462(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_pet_menuUpdateAndHandleExit_8005462();
    call_sprite_resetPaletteCount_800286C_pet_menuUpdateAndHandleExit_8005462();
    call_owMapObject_renderAll_8003BF4_pet_menuUpdateAndHandleExit_8005462();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_menuUpdateAndHandleExit_8005462();
    call_npc_drawSprites_800467C_pet_menuUpdateAndHandleExit_8005462();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_menuUpdateAndHandleExit_8005462();
    call_sprite_finishGroup_8004590_pet_menuUpdateAndHandleExit_8005462();
    call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462 queued = call_owMapObject_queueSprites_8004934_pet_menuUpdateAndHandleExit_8005462();
    call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462 ev =
        call_event_runArmedCallback_80024AE_pet_menuUpdateAndHandleExit_8005462(queued.r4, queued.r6, queued.r7);

    u32 menuState = ePETMenuData[(A_byte_200DF21 - 0x200DF20)];

    /* Closing and the fade has finished (IsScreenFadeActive clears Z): reset and leave */
    if (menuState == PETMENU_STATE_CLOSING && !call_IsScreenFadeActive_pet_menuUpdateAndHandleExit_8005462()) {
        call_copyMemory_8001850_pet_menuUpdateAndHandleExit_8005462();
        call_zeroFill_e2009740();
        call_zeroFill_e200F3A0();
        call_pet_prepareMenuOnReturn_811F6C0_result ret = call_pet_prepareMenuOnReturn_811F6C0();
        call_mainState_resetGameAndGoto28_8005524_pet_menuUpdateAndHandleExit_8005462(ret.r4, ret.r5, ev.r6, A_ePETMenuData,
                                                  ev.r9, ev.r11, ev.r12);
        call_TerminateGFXAnim(0x11);
        call_battle_resetEStructRecords_8046664_pet_menuUpdateAndHandleExit_8005462();
        call_chatbox_8040818_pet_menuUpdateAndHandleExit_8005462();
        return;
    }

    /* Run the menu itself */
    call_ho_811ED1C_result menu = call_ho_811ED1C(ev.r4, ev.r6, A_ePETMenuData);

    menuState = ePETMenuData[(A_byte_200DF21 - 0x200DF20)];
    if (menuState == PETMENU_STATE_CLOSING) {
        call_SetScreenFade_pet_menuUpdateAndHandleExit_8005462(0xC, 0x10);          /* start the fade out */
        return;
    }
    if (menuState != PETMENU_STATE_EXIT)
        return;

    /* Exit to the overworld; r5 is the game state that ho_811ED1C leaves behind */
    GameState *gameState = menu.r5;
    gameState->SubsystemIndex = GAMESTATE_MODE_OVERWORLD;
    gameState->CoordInteractionValue = 0;
    call_owPlayer_ClearStateBytes_D_E_F_809E04C();
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(0x742);
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(0x743);
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(0x962);
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(0x963);
}

/* pet_menuUpdateAndHandleExit_8005462(r5 = game state); r8-r12 are left as the callees set them.
 * The original pushes/pops r7, so it is restored here after the callees changed it. */
Next pet_menuUpdateAndHandleExit_8005462(void) {
    u32 saved_r7 = R7;
    pet_menu_update_and_handle_exit();
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── mainState_resetGameAndGoto28_8005524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_npc_clearOverworldNpcStateWord_8004702_result;
/* register form: generated wrapper: npc_clearOverworldNpcStateWord_8004702 has no typed C interface yet */
static inline call_npc_clearOverworldNpcStateWord_8004702_result call_npc_clearOverworldNpcStateWord_8004702(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
    return (call_npc_clearOverworldNpcStateWord_8004702_result){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_resetAllGraphicsState_8005F40_result;
/* register form: generated wrapper: resetAllGraphicsState_8005F40 has no typed C interface yet */
static inline call_resetAllGraphicsState_8005F40_result call_resetAllGraphicsState_8005F40_mainState_resetGameAndGoto28_8005524(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
    return (call_resetAllGraphicsState_8005F40_result){ R4, R5, R6, R7 };
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_mainState_resetGameAndGoto28_8005524(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_mainState_resetGameAndGoto28_8005524(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_mainState_resetGameAndGoto28_8005524(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_mainState_resetGameAndGoto28_8005524(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result call_RandomizeExtraToolkitPointers_mainState_resetGameAndGoto28_8005524(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9; Toolkit *r10; u32 r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R2, R3, R4, R5, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object types freed by the reset (passed in r0 by the original). */
#define OBJECT_TYPES_TO_FREE 0x21
/* Main jumptable index for the state the game moves to after a reset. */
#define MAIN_STATE_AFTER_RESET 0x28

/* Resets object, graphics, scenario and effect state, then points the main
 * jumptable index at MAIN_STATE_AFTER_RESET. Returns the value written, which
 * the adapter places in r1. The other output registers are left by the
 * callees' wrappers, so they are not returned here. */
u32 reset_game_and_goto_main_state(u32 r4, u32 r5, u32 r6, u32 r7) {
    call_FreeAllObjectsOfSpecifiedTypes_result freed =
        call_FreeAllObjectsOfSpecifiedTypes(OBJECT_TYPES_TO_FREE, r4, r5, r6, r7);

    call_npc_clearOverworldNpcStateWord_8004702();
    call_resetAllGraphicsState_8005F40_mainState_resetGameAndGoto28_8005524();
    call_runSetupStepAndClearWorkArea_8005F6C_mainState_resetGameAndGoto28_8005524();
    call_sprite_initBattleFadeGfxState_80027C4();
    call_zeroFill_80024A2_mainState_resetGameAndGoto28_8005524();
    call_scenario_initEffectState_8003962_mainState_resetGameAndGoto28_8005524();
    call_zeroFill_8003AB2_mainState_resetGameAndGoto28_8005524();

    call_RandomizeExtraToolkitPointers_result randomized =
        call_RandomizeExtraToolkitPointers_mainState_resetGameAndGoto28_8005524();

    /* r9, r11 and r12 were last set by FreeAllObjectsOfSpecifiedTypes. */
    call_reloadCurNaviStatBoosts_813c3ac_result reloaded =
        call_reloadCurNaviStatBoosts_813c3ac(randomized.r4, randomized.r5,
                                             randomized.r6, randomized.r7,
                                             freed.r9, freed.r11, freed.r12);

    /* Write the next main state through the toolkit's jumptable index pointer. */
    Toolkit *toolkit = reloaded.r10;
    u8 *jumptable_index_ptr = G(u8, toolkit->MainJumptableIndexPtr);
    *jumptable_index_ptr = MAIN_STATE_AFTER_RESET;

    return MAIN_STATE_AFTER_RESET;
}

/* mainState_resetGameAndGoto28_8005524 (0x08005524): thin adapter. */
Next mainState_resetGameAndGoto28_8005524(void) {
    R1 = reset_game_and_goto_main_state(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── gameState_runFrameAndTeardownOnFadeEnd_800555A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_sub_800555A;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_sub_800555A call_dispatch_80339CC_sub_800555A(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_sub_800555A){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A call_scenario_runEffectStateJumptable_80039AA_sub_800555A(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result_sub_800555A;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_sub_800555A call_object_dispatchByType_8003AFA_sub_800555A(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_sub_800555A){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_sub_800555A(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_sub_800555A(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_sub_800555A;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_sub_800555A call_owMapObject_renderAll_8003BF4_sub_800555A(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_sub_800555A){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_sub_800555A(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_sub_800555A;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_sub_800555A call_npc_drawSprites_800467C_sub_800555A(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_sub_800555A){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_sub_800555A(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_sub_800555A(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_sub_800555A;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_sub_800555A call_owMapObject_queueSprites_8004934_sub_800555A(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_sub_800555A){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_sub_800555A;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_sub_800555A call_event_runArmedCallback_80024AE_sub_800555A(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_sub_800555A){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_800555A(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r5; } call_chatbox_8040818_result_sub_800555A;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_800555A call_chatbox_8040818_sub_800555A(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_800555A){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A call_FreeAllObjectsOfSpecifiedTypes_sub_800555A(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_sub_800555A(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_sub_800555A(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_sub_800555A(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_sub_800555A(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_sub_800555A(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_sub_800555A(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_sub_800555A(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result_sub_800555A;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_sub_800555A call_RandomizeExtraToolkitPointers_sub_800555A(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_sub_800555A){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r6, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_sub_800555A;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_sub_800555A call_reloadCurNaviStatBoosts_813c3ac_sub_800555A(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_sub_800555A){ R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Main jumptable state entered once the overworld has been torn down. */
#define MAIN_STATE_AFTER_TEARDOWN 0x24
/* Argument to FreeAllObjectsOfSpecifiedTypes: which object types to free. */
#define TEARDOWN_OBJECT_TYPES 0x21

/* One frame of this game state: run the scenario, objects and sprite drawing.
 * While IsScreenFadeActive leaves Z clear, also free the scene and switch the
 * main jumptable to its next state. r8-r12 are left as the callees leave them. */
static void update_frame_and_teardown(Toolkit *toolkit) {
    call_dispatch_80339CC_sub_800555A();
    call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A scenario =
        call_scenario_runEffectStateJumptable_80039AA_sub_800555A();
    call_object_dispatchByType_8003AFA_sub_800555A(scenario.r4, scenario.r6);

    /* Build this frame's sprites. */
    call_sprite_setRenderFlushState_80027B4_sub_800555A();
    call_sprite_resetPaletteCount_800286C_sub_800555A();
    call_owMapObject_renderAll_8003BF4_sub_800555A();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_sub_800555A();
    call_npc_drawSprites_800467C_sub_800555A();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_sub_800555A();
    call_sprite_finishGroup_8004590_sub_800555A();
    call_owMapObject_queueSprites_8004934_result_sub_800555A queued =
        call_owMapObject_queueSprites_8004934_sub_800555A();

    call_event_runArmedCallback_80024AE_result_sub_800555A event =
        call_event_runArmedCallback_80024AE_sub_800555A(queued.r4, queued.r6, queued.r7);

    if (call_IsScreenFadeActive_sub_800555A())
        return;

    /* Tear down the scene and reset its systems. */
    call_chatbox_8040818_result_sub_800555A chatbox = call_chatbox_8040818_sub_800555A();
    call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A freed =
        call_FreeAllObjectsOfSpecifiedTypes_sub_800555A(TEARDOWN_OBJECT_TYPES,
                                            event.r4, chatbox.r5, event.r6, event.r7);
    call_npc_clearOverworldNpcStateWord_8004702_sub_800555A();
    call_resetAllGraphicsState_8005F40_sub_800555A();
    call_runSetupStepAndClearWorkArea_8005F6C_sub_800555A();
    call_sprite_initBattleFadeGfxState_80027C4_sub_800555A();
    call_zeroFill_80024A2_sub_800555A();
    call_scenario_initEffectState_8003962_sub_800555A();
    call_zeroFill_8003AB2_sub_800555A();
    call_RandomizeExtraToolkitPointers_result_sub_800555A randomized =
        call_RandomizeExtraToolkitPointers_sub_800555A();
    call_reloadCurNaviStatBoosts_813c3ac_sub_800555A(randomized.r4, randomized.r5,
                                         randomized.r6, randomized.r7,
                                         freed.r9, freed.r11, freed.r12);

    ST8(toolkit->MainJumptableIndexPtr, MAIN_STATE_AFTER_TEARDOWN);
}

Next gameState_runFrameAndTeardownOnFadeEnd_800555A(void) {
    update_frame_and_teardown(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── gamestate_runOverworldSceneStep_80055CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE call_dispatch_80339CC_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE call_scenario_runEffectStateJumptable_80039AA_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result_gamestate_runOverworldSceneStep_80055CE;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result_gamestate_runOverworldSceneStep_80055CE call_object_dispatchByType_8003AFA_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result_gamestate_runOverworldSceneStep_80055CE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_gamestate_runOverworldSceneStep_80055CE(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_gamestate_runOverworldSceneStep_80055CE(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE call_owMapObject_renderAll_8003BF4_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_gamestate_runOverworldSceneStep_80055CE call_npc_drawSprites_800467C_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_gamestate_runOverworldSceneStep_80055CE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_gamestate_runOverworldSceneStep_80055CE(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_gamestate_runOverworldSceneStep_80055CE(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE call_owMapObject_queueSprites_8004934_gamestate_runOverworldSceneStep_80055CE(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE call_event_runArmedCallback_80024AE_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gamestate_runOverworldSceneStep_80055CE(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r5; } call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE call_chatbox_8040818_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE call_FreeAllObjectsOfSpecifiedTypes_gamestate_runOverworldSceneStep_80055CE(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_gamestate_runOverworldSceneStep_80055CE(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_gamestate_runOverworldSceneStep_80055CE(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_gamestate_runOverworldSceneStep_80055CE(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_gamestate_runOverworldSceneStep_80055CE(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_gamestate_runOverworldSceneStep_80055CE(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_gamestate_runOverworldSceneStep_80055CE(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_gamestate_runOverworldSceneStep_80055CE(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE call_RandomizeExtraToolkitPointers_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r6, r8, r9; Toolkit *r10; u32 r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE call_reloadCurNaviStatBoosts_813c3ac_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE){ R2, R3, R4, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Overworld scene step: run the per-frame update and draw chain, then, unless the
 * screen-fade check sets Z (beq locret), reset the scene and set the main
 * jumptable state to 0x44. Returns the r8..r12 the original leaves behind. */
typedef struct {
    u32 r8, r9, r10, r11, r12;
} OverworldStepRegs;

static OverworldStepRegs overworld_scene_step(void) {
    OverworldStepRegs out;
    call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE scenario;
    call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE queued;
    call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE armed;
    call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE chatbox;
    call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE freed;
    call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE extra;
    call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE reloaded;
    Toolkit *toolkit;

    /* Per-frame update and draw chain. */
    call_dispatch_80339CC_gamestate_runOverworldSceneStep_80055CE();
    scenario = call_scenario_runEffectStateJumptable_80039AA_gamestate_runOverworldSceneStep_80055CE();
    call_object_dispatchByType_8003AFA_gamestate_runOverworldSceneStep_80055CE(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_resetPaletteCount_800286C_gamestate_runOverworldSceneStep_80055CE();
    call_owMapObject_renderAll_8003BF4_gamestate_runOverworldSceneStep_80055CE();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_gamestate_runOverworldSceneStep_80055CE();
    call_npc_drawSprites_800467C_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_finishGroup_8004590_gamestate_runOverworldSceneStep_80055CE();
    queued = call_owMapObject_queueSprites_8004934_gamestate_runOverworldSceneStep_80055CE();
    armed = call_event_runArmedCallback_80024AE_gamestate_runOverworldSceneStep_80055CE(queued.r4, queued.r6, queued.r7);

    /* Skip the scene reset when the fade check sets Z. */
    if (call_IsScreenFadeActive_gamestate_runOverworldSceneStep_80055CE()) {
        out.r8 = armed.r8;
        out.r9 = armed.r9;
        out.r10 = armed.r10;
        out.r11 = armed.r11;
        out.r12 = armed.r12;
        return out;
    }

    /* Scene reset. */
    chatbox = call_chatbox_8040818_gamestate_runOverworldSceneStep_80055CE();
    freed = call_FreeAllObjectsOfSpecifiedTypes_gamestate_runOverworldSceneStep_80055CE(0x21, armed.r4, chatbox.r5, armed.r6, armed.r7);
    call_npc_clearOverworldNpcStateWord_8004702_gamestate_runOverworldSceneStep_80055CE();
    call_resetAllGraphicsState_8005F40_gamestate_runOverworldSceneStep_80055CE();
    call_runSetupStepAndClearWorkArea_8005F6C_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_initBattleFadeGfxState_80027C4_gamestate_runOverworldSceneStep_80055CE();
    call_zeroFill_80024A2_gamestate_runOverworldSceneStep_80055CE();
    call_scenario_initEffectState_8003962_gamestate_runOverworldSceneStep_80055CE();
    call_zeroFill_8003AB2_gamestate_runOverworldSceneStep_80055CE();
    extra = call_RandomizeExtraToolkitPointers_gamestate_runOverworldSceneStep_80055CE();
    reloaded = call_reloadCurNaviStatBoosts_813c3ac_gamestate_runOverworldSceneStep_80055CE(extra.r4, extra.r5, extra.r6, extra.r7,
                                                    freed.r9, freed.r11, freed.r12);

    /* Set the main jumptable state to 0x44 through the toolkit's pointer.
     * (The original's load of the game-state pointer into r5 is dead and omitted.) */
    toolkit = reloaded.r10;
    ST8(toolkit->MainJumptableIndexPtr, 0x44);

    out.r8 = reloaded.r8;
    out.r9 = reloaded.r9;
    out.r10 = (u32)(uintptr_t)reloaded.r10;
    out.r11 = reloaded.r11;
    out.r12 = reloaded.r12;
    return out;
}

Next gamestate_runOverworldSceneStep_80055CE(void) {
    OverworldStepRegs out = overworld_scene_step();
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── scenario_finalizeFrameOrRestart_8005642 ── */
/* Main-jumptable state that scenario_finalizeFrameOrRestart_8005642 switches into once the scenario restart
 * sequence has run. */
#define MAIN_STATE_SCENARIO_RESTART 0x2C

/* Object-type selection passed to FreeAllObjectsOfSpecifiedTypes. The value is
 * still sitting in r0 when reloadCurNaviStatBoosts is called at the end of the
 * reset sequence, so it is passed on there as well. */
#define RESET_OBJECT_TYPES 0x21

/* IsScreenFadeActive answers in the Z flag, but on the early-exit path its r0/r1
 * leftovers are also caller-visible state, so the helper reports all three. */
struct FadeCheck_sub_8005642 {
    u32 r0;
    u32 r1;
    bool zero;
};

/* Final register values the adapter has to publish. Registers the original only
 * leaves behind from a callee (r2/r3, r8-r12, lr) and the C/V flags are already
 * correct in the guest register file and are left untouched by the adapter. */
struct ScenarioRestartResult {
    u32 r0;
    u32 r1;
    u32 r5;
    u32 r7;
    u32 nz_operand; /* value whose N/Z the adapter publishes, like the original's last flag write */
};

/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_dispatch_80339CC_sub_8005642(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA_sub_8005642(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA_sub_8005642(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4_sub_8005642(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C_sub_8005642(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4_sub_8005642(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98_sub_8005642(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npc_drawSprites_800467C_sub_8005642(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298_sub_8005642(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590_sub_8005642(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934_sub_8005642(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_event_runArmedCallback_80024AE_sub_8005642(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet;
 * r0/r1 are read here because on the early-exit path they are the last caller-visible
 * register state and nothing later in the sequence runs to leave them behind */
static struct FadeCheck_sub_8005642 check_screen_fade_sub_8005642(void) {
    struct FadeCheck_sub_8005642 result;
    GUEST_CALL(IsScreenFadeActive);
    result.r0 = R0;
    result.r1 = R1;
    result.zero = ZERO_FLAG();
    return result;
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_chatbox_8040818_sub_8005642(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
static void free_all_objects_of_specified_types(u32 types) {
    R0 = types;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls npc_clearOverworldNpcStateWord_8004702 outside this file, which has no typed C interface yet */
static void call_sub_8004702_sub_8005642(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void call_resetAllGraphicsState_8005F40(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_sub_8005642(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void call_zeroFill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void call_scenario_initEffectState_8003962(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void call_zeroFill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void call_RandomizeExtraToolkitPointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_cur_navi_stat_boosts_sub_8005642(u32 arg) {
    R0 = arg;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Finish the current frame's scenario bookkeeping, then, unless the screen fade
 * check says to hold off, tear the scenario down and step the main jumptable to
 * state 0x2C. r5_in/r7_in are returned unchanged on the early-exit path, where
 * the original never writes them. */
static struct ScenarioRestartResult restart_scenario(Toolkit *toolkit, u32 r5_in, u32 r7_in) {
    struct ScenarioRestartResult res;

    /* end pending effects and draw the scene one final time */
    call_dispatch_80339CC_sub_8005642();
    call_sub_80039AA_sub_8005642();
    call_sub_8003AFA_sub_8005642();
    call_sub_80027B4_sub_8005642();
    call_sub_800286C_sub_8005642();
    call_sub_8003BF4_sub_8005642();
    call_sub_8003E98_sub_8005642();
    call_npc_drawSprites_800467C_sub_8005642();
    call_sub_8004298_sub_8005642();
    call_sub_8004590_sub_8005642();
    call_sub_8004934_sub_8005642();
    call_event_runArmedCallback_80024AE_sub_8005642();

    /* branch taken on the fade check: nothing to reset, leave the scene as-is */
    struct FadeCheck_sub_8005642 fade = check_screen_fade_sub_8005642();
    if (fade.zero) {
        res.r0 = fade.r0;
        res.r1 = fade.r1;
        res.r5 = r5_in;
        res.r7 = r7_in;
        res.nz_operand = 0; /* Z set and N clear, as the zero result of the check */
        return res;
    }

    /* full scenario reset: drop the chatbox, free objects, clear graphics and
     * work areas, reinitialize scenario state and the current navi's boosts */
    call_chatbox_8040818_sub_8005642();
    free_all_objects_of_specified_types(RESET_OBJECT_TYPES);
    call_sub_8004702_sub_8005642();
    call_resetAllGraphicsState_8005F40();
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sub_80027C4_sub_8005642();
    call_zeroFill_80024A2();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2();
    call_RandomizeExtraToolkitPointers();
    reload_cur_navi_stat_boosts_sub_8005642(RESET_OBJECT_TYPES);

    /* park the game state pointer and step the main jumptable */
    GameState *game_state = toolkit->GameStatePtr;
    u32 main_jumptable_index = toolkit->MainJumptableIndexPtr;
    ST8(main_jumptable_index, MAIN_STATE_SCENARIO_RESTART);

    res.r0 = main_jumptable_index;
    res.r1 = MAIN_STATE_SCENARIO_RESTART;
    res.r5 = (uintptr_t)game_state;
    res.r7 = (u32)(uintptr_t)toolkit;
    res.nz_operand = MAIN_STATE_SCENARIO_RESTART; /* mov r1,#0x2C leaves N clear, Z clear */
    return res;
}

/* scenario_finalizeFrameOrRestart_8005642: (r10 = toolkit, r5/r7 = live across the call) -> r0 r1 r5 r7, nz */
Next scenario_finalizeFrameOrRestart_8005642(void) {
    struct ScenarioRestartResult res = restart_scenario(G(Toolkit, R10), R5, R7);
    R0 = res.r0;
    R1 = res.r1;
    R5 = res.r5;
    R7 = res.r7;
    SET_FLAGS_NZ(res.nz_operand);
    RETURN_TO_CALLER();
}

/* ── gameState_tickFrameAndHandleFadeTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition call_dispatch_80339CC_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition call_scenario_runEffectStateJumptable_80039AA_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result_gameState_tickFrameAndHandleFadeTransition;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result_gameState_tickFrameAndHandleFadeTransition call_object_dispatchByType_8003AFA_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result_gameState_tickFrameAndHandleFadeTransition){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_gameState_tickFrameAndHandleFadeTransition(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_gameState_tickFrameAndHandleFadeTransition(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition call_owMapObject_renderAll_8003BF4_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_gameState_tickFrameAndHandleFadeTransition call_npc_drawSprites_800467C_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_gameState_tickFrameAndHandleFadeTransition){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_gameState_tickFrameAndHandleFadeTransition(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_gameState_tickFrameAndHandleFadeTransition(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition call_owMapObject_queueSprites_8004934_gameState_tickFrameAndHandleFadeTransition(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition call_event_runArmedCallback_80024AE_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gameState_tickFrameAndHandleFadeTransition(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r5; } call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition call_chatbox_8040818_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition call_FreeAllObjectsOfSpecifiedTypes_gameState_tickFrameAndHandleFadeTransition(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_gameState_tickFrameAndHandleFadeTransition(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_gameState_tickFrameAndHandleFadeTransition(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_gameState_tickFrameAndHandleFadeTransition(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_gameState_tickFrameAndHandleFadeTransition(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_gameState_tickFrameAndHandleFadeTransition(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_gameState_tickFrameAndHandleFadeTransition(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_gameState_tickFrameAndHandleFadeTransition(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition call_RandomizeExtraToolkitPointers_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r6, r8, r9; Toolkit *r10; u32 r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition call_reloadCurNaviStatBoosts_813c3ac_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition){ R2, R3, R4, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJECT_TYPES_TO_FREE_gameState_tickFrameAndHandleFadeTransition    0x21
#define MAIN_STATE_AFTER_FADE   0x34

/* Run one overworld frame (effects, objects, NPCs, sprites, armed event callback).
 * When the screen fade check reports Z clear, tear down the overworld and
 * graphics state and move the main jumptable on to its next state. */
static void tick_frame_and_handle_fade_transition(void) {
    /* Per-frame update and sprite drawing. */
    call_dispatch_80339CC_gameState_tickFrameAndHandleFadeTransition();
    call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition effects =
        call_scenario_runEffectStateJumptable_80039AA_gameState_tickFrameAndHandleFadeTransition();
    call_object_dispatchByType_8003AFA_gameState_tickFrameAndHandleFadeTransition(effects.r4, effects.r6);
    call_sprite_setRenderFlushState_80027B4_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_resetPaletteCount_800286C_gameState_tickFrameAndHandleFadeTransition();
    call_owMapObject_renderAll_8003BF4_gameState_tickFrameAndHandleFadeTransition();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_gameState_tickFrameAndHandleFadeTransition();
    call_npc_drawSprites_800467C_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_finishGroup_8004590_gameState_tickFrameAndHandleFadeTransition();
    call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition queued =
        call_owMapObject_queueSprites_8004934_gameState_tickFrameAndHandleFadeTransition();
    call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition event =
        call_event_runArmedCallback_80024AE_gameState_tickFrameAndHandleFadeTransition(queued.r4, queued.r6, queued.r7);

    if (call_IsScreenFadeActive_gameState_tickFrameAndHandleFadeTransition())
        return;

    /* Tear down objects, NPC state, graphics and effect work areas. */
    call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition chatbox = call_chatbox_8040818_gameState_tickFrameAndHandleFadeTransition();
    call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition freed =
        call_FreeAllObjectsOfSpecifiedTypes_gameState_tickFrameAndHandleFadeTransition(OBJECT_TYPES_TO_FREE_gameState_tickFrameAndHandleFadeTransition,
                                            event.r4, chatbox.r5, event.r6, event.r7);
    call_npc_clearOverworldNpcStateWord_8004702_gameState_tickFrameAndHandleFadeTransition();
    call_resetAllGraphicsState_8005F40_gameState_tickFrameAndHandleFadeTransition();
    call_runSetupStepAndClearWorkArea_8005F6C_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_initBattleFadeGfxState_80027C4_gameState_tickFrameAndHandleFadeTransition();
    call_zeroFill_80024A2_gameState_tickFrameAndHandleFadeTransition();
    call_scenario_initEffectState_8003962_gameState_tickFrameAndHandleFadeTransition();
    call_zeroFill_8003AB2_gameState_tickFrameAndHandleFadeTransition();
    call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition randomized =
        call_RandomizeExtraToolkitPointers_gameState_tickFrameAndHandleFadeTransition();
    call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition reloaded =
        call_reloadCurNaviStatBoosts_813c3ac_gameState_tickFrameAndHandleFadeTransition(randomized.r4, randomized.r5,
                                             randomized.r6, randomized.r7,
                                             freed.r9, freed.r11, freed.r12);

    /* Switch the main loop to the post-fade state. */
    u8 *main_index_ptr = G(u8, reloaded.r10->MainJumptableIndexPtr);
    *main_index_ptr = MAIN_STATE_AFTER_FADE;
}

Next gameState_tickFrameAndHandleFadeTransition(void) {
    tick_frame_and_handle_fade_transition();
    RETURN_TO_CALLER();
}

/* ── start_reloadDuringFadeTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_start_reloadDuringFadeTick call_dispatch_80339CC_start_reloadDuringFadeTick(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_start_reloadDuringFadeTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick call_scenario_runEffectStateJumptable_80039AA_start_reloadDuringFadeTick(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_start_reloadDuringFadeTick call_object_dispatchByType_8003AFA_start_reloadDuringFadeTick(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_start_reloadDuringFadeTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_start_reloadDuringFadeTick(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_start_reloadDuringFadeTick(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick call_owMapObject_renderAll_8003BF4_start_reloadDuringFadeTick(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_start_reloadDuringFadeTick(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_start_reloadDuringFadeTick call_npc_drawSprites_800467C_start_reloadDuringFadeTick(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_start_reloadDuringFadeTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_start_reloadDuringFadeTick(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_start_reloadDuringFadeTick(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick call_owMapObject_queueSprites_8004934_start_reloadDuringFadeTick(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick call_event_runArmedCallback_80024AE_start_reloadDuringFadeTick(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_start_reloadDuringFadeTick call_IsScreenFadeActive_start_reloadDuringFadeTick(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_start_reloadDuringFadeTick){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_chatbox_8040818_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_start_reloadDuringFadeTick call_chatbox_8040818_start_reloadDuringFadeTick(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_start_reloadDuringFadeTick){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick call_FreeAllObjectsOfSpecifiedTypes_start_reloadDuringFadeTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_npc_clearOverworldNpcStateWord_8004702_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: npc_clearOverworldNpcStateWord_8004702 has no typed C interface yet */
static inline call_npc_clearOverworldNpcStateWord_8004702_result_start_reloadDuringFadeTick call_npc_clearOverworldNpcStateWord_8004702_start_reloadDuringFadeTick(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
    return (call_npc_clearOverworldNpcStateWord_8004702_result_start_reloadDuringFadeTick){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_resetAllGraphicsState_8005F40_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: resetAllGraphicsState_8005F40 has no typed C interface yet */
static inline call_resetAllGraphicsState_8005F40_result_start_reloadDuringFadeTick call_resetAllGraphicsState_8005F40_start_reloadDuringFadeTick(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
    return (call_resetAllGraphicsState_8005F40_result_start_reloadDuringFadeTick){ R4, R5, R6, R7 };
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_start_reloadDuringFadeTick(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_start_reloadDuringFadeTick(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_start_reloadDuringFadeTick(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_start_reloadDuringFadeTick(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_start_reloadDuringFadeTick(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick call_RandomizeExtraToolkitPointers_start_reloadDuringFadeTick(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r6, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_start_reloadDuringFadeTick call_reloadCurNaviStatBoosts_813c3ac_start_reloadDuringFadeTick(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_start_reloadDuringFadeTick){ R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of one tick: the registers the original leaves behind that this port sets itself,
 * plus the value whose N/Z flags the original's last flag-setting instruction produces. */
typedef struct {
    u32 r0, r1, r5, r7;
    u32 nzResult;
} ReloadResult;

/* Per-frame update during a screen fade. The fade is checked after the scene update.
 * If the fade is not active, the tick ends early. Otherwise the battle graphics and
 * the toolkit's main-jumptable index are reset to 0x3C. */
static ReloadResult reload_during_fade_tick(void) {
    ReloadResult out;

    /* Scene update. Each call's results feed the next call's inputs. */
    call_dispatch_80339CC_start_reloadDuringFadeTick();
    call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick scenario =
        call_scenario_runEffectStateJumptable_80039AA_start_reloadDuringFadeTick();
    call_object_dispatchByType_8003AFA_start_reloadDuringFadeTick(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_start_reloadDuringFadeTick();
    call_sprite_resetPaletteCount_800286C_start_reloadDuringFadeTick();
    call_owMapObject_renderAll_8003BF4_start_reloadDuringFadeTick();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_start_reloadDuringFadeTick();
    call_npc_drawSprites_800467C_start_reloadDuringFadeTick();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_start_reloadDuringFadeTick();
    call_sprite_finishGroup_8004590_start_reloadDuringFadeTick();

    call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick queued =
        call_owMapObject_queueSprites_8004934_start_reloadDuringFadeTick();
    call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick armed =
        call_event_runArmedCallback_80024AE_start_reloadDuringFadeTick(queued.r4, queued.r6, queued.r7);

    /* Stop here unless the screen fade is inactive (Z set). */
    call_IsScreenFadeActive_result_start_reloadDuringFadeTick fade = call_IsScreenFadeActive_start_reloadDuringFadeTick();
    if (fade.z) {
        /* Z is set and N is taken as clear, as for a zero compare. */
        out.r0 = fade.r0;
        out.r1 = fade.r1;
        out.r5 = armed.r5;
        out.r7 = armed.r7;
        out.nzResult = 0;
        return out;
    }

    /* Fade-reset path: clear chatbox, objects and graphics state, then reload. */
    call_chatbox_8040818_start_reloadDuringFadeTick();
    call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick freed =
        call_FreeAllObjectsOfSpecifiedTypes_start_reloadDuringFadeTick(0x21);
    call_npc_clearOverworldNpcStateWord_8004702_start_reloadDuringFadeTick();
    call_resetAllGraphicsState_8005F40_start_reloadDuringFadeTick();
    call_runSetupStepAndClearWorkArea_8005F6C_start_reloadDuringFadeTick();
    call_sprite_initBattleFadeGfxState_80027C4_start_reloadDuringFadeTick();
    call_zeroFill_80024A2_start_reloadDuringFadeTick();
    call_scenario_initEffectState_8003962_start_reloadDuringFadeTick();
    call_zeroFill_8003AB2_start_reloadDuringFadeTick();
    call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick extra = call_RandomizeExtraToolkitPointers_start_reloadDuringFadeTick();
    call_reloadCurNaviStatBoosts_813c3ac_start_reloadDuringFadeTick(extra.r4, extra.r5, extra.r6, extra.r7,
                                         freed.r9, freed.r11, freed.r12);

    /* Read the toolkit's game state and jumptable index, then set the index to 0x3C. */
    GameState *gameStatePtr = eToolkit.GameStatePtr;
    u32 mainJumptableIndexPtr = eToolkit.MainJumptableIndexPtr;
    ST8(mainJumptableIndexPtr, 0x3C);

    out.r0 = mainJumptableIndexPtr;
    out.r1 = 0x3C;
    out.r5 = (u32)(uintptr_t)gameStatePtr;
    out.r7 = A_eToolkit;
    out.nzResult = 0x3C;
    return out;
}

/* start_reloadDuringFadeTick: 0800572C-080057A0 THUMB, bn6f asm00_1.s:5227 */
Next start_reloadDuringFadeTick(void) {
    ReloadResult result = reload_during_fade_tick();
    R0 = result.r0;
    R1 = result.r1;
    R5 = result.r5;
    R7 = result.r7;
    SET_FLAGS_NZ(result.nzResult);
    RETURN_TO_CALLER();
}

/* ── pet_tickSceneAndReloadOnFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade call_dispatch_80339CC_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade call_scenario_runEffectStateJumptable_80039AA_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_pet_tickSceneAndReloadOnFade call_object_dispatchByType_8003AFA_pet_tickSceneAndReloadOnFade(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_pet_tickSceneAndReloadOnFade(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_pet_tickSceneAndReloadOnFade(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade call_owMapObject_renderAll_8003BF4_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_tickSceneAndReloadOnFade(void) {
    init_frame_palette_group_record();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_pet_tickSceneAndReloadOnFade call_npc_drawSprites_800467C_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_tickSceneAndReloadOnFade(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_pet_tickSceneAndReloadOnFade(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade call_owMapObject_queueSprites_8004934_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade call_event_runArmedCallback_80024AE_pet_tickSceneAndReloadOnFade(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; u32 value; bool z; } call_IsScreenFadeActive_result;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive_pet_tickSceneAndReloadOnFade(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result){ result, 1, (u32)result == (u32)1 };
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_tickSceneAndReloadOnFade(void) {
    hide_chatbox_visible(&eToolkit);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade call_FreeAllObjectsOfSpecifiedTypes_pet_tickSceneAndReloadOnFade(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_pet_tickSceneAndReloadOnFade(void) {
    clear_overworld_npc_active_words();
}

typedef struct { u32 r4, r5, r6, r7; } call_resetAllGraphicsState_8005F40_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: resetAllGraphicsState_8005F40 has no typed C interface yet */
static inline call_resetAllGraphicsState_8005F40_result_pet_tickSceneAndReloadOnFade call_resetAllGraphicsState_8005F40_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
    return (call_resetAllGraphicsState_8005F40_result_pet_tickSceneAndReloadOnFade){ R4, R5, R6, R7 };
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_pet_tickSceneAndReloadOnFade(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_pet_tickSceneAndReloadOnFade(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_pet_tickSceneAndReloadOnFade(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_pet_tickSceneAndReloadOnFade(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_pet_tickSceneAndReloadOnFade(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade call_RandomizeExtraToolkitPointers_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r6, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_pet_tickSceneAndReloadOnFade call_reloadCurNaviStatBoosts_813c3ac_pet_tickSceneAndReloadOnFade(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_pet_tickSceneAndReloadOnFade){ R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers and flags the scene tick leaves for the adapter to write back.
 * r0/r1/r5/r7 differ by path: the skip path keeps the values the last callees left,
 * and the reload path sets them explicitly. nz_result_pet_tickSceneAndReloadOnFade is the value whose N/Z flags
 * the original's last flag-setting instruction left. */
typedef struct {
    u32 r0_result;
    u32 r1_result;
    u32 r5_result;
    u32 r7_result;
    u32 nz_result_pet_tickSceneAndReloadOnFade;
} PetTickResult_pet_tickSceneAndReloadOnFade;

/* Runs one frame of the pet scene. Once the screen fade is in progress,
 * resets the scene state and reloads it through the main jumptable. */
static PetTickResult_pet_tickSceneAndReloadOnFade tick_scene_and_reload_on_fade(void) {
    PetTickResult_pet_tickSceneAndReloadOnFade result;
    call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade scenario;
    call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade queue;
    call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade armed;
    call_IsScreenFadeActive_result fade;
    call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade freed;
    call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade toolkit_extra;
    u32 jumptable_index_ptr;

    /* Update and draw the frame. */
    call_dispatch_80339CC_pet_tickSceneAndReloadOnFade();
    scenario = call_scenario_runEffectStateJumptable_80039AA_pet_tickSceneAndReloadOnFade();
    call_object_dispatchByType_8003AFA_pet_tickSceneAndReloadOnFade(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_pet_tickSceneAndReloadOnFade();
    call_sprite_resetPaletteCount_800286C_pet_tickSceneAndReloadOnFade();
    call_owMapObject_renderAll_8003BF4_pet_tickSceneAndReloadOnFade();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_tickSceneAndReloadOnFade();
    call_npc_drawSprites_800467C_pet_tickSceneAndReloadOnFade();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_tickSceneAndReloadOnFade();
    call_sprite_finishGroup_8004590_pet_tickSceneAndReloadOnFade();
    queue = call_owMapObject_queueSprites_8004934_pet_tickSceneAndReloadOnFade();
    armed = call_event_runArmedCallback_80024AE_pet_tickSceneAndReloadOnFade(queue.r4, queue.r6, queue.r7);

    /* Z set: no fade in progress, so nothing to reload this frame.
     * N/Z are passed as value 0 (Z set, N clear); C/V stay from the fade check. */
    fade = call_IsScreenFadeActive_pet_tickSceneAndReloadOnFade();
    if (fade.z) {
        result.r0_result = fade.result;
        result.r1_result = fade.value;
        result.r5_result = armed.r5;
        result.r7_result = armed.r7;
        result.nz_result_pet_tickSceneAndReloadOnFade = 0;
        return result;
    }

    /* Fade in progress: tear down and rebuild the scene state. */
    call_chatbox_8040818_pet_tickSceneAndReloadOnFade();
    freed = call_FreeAllObjectsOfSpecifiedTypes_pet_tickSceneAndReloadOnFade(0x21);
    call_npc_clearOverworldNpcStateWord_8004702_pet_tickSceneAndReloadOnFade();
    call_resetAllGraphicsState_8005F40_pet_tickSceneAndReloadOnFade();
    call_runSetupStepAndClearWorkArea_8005F6C_pet_tickSceneAndReloadOnFade();
    call_sprite_initBattleFadeGfxState_80027C4_pet_tickSceneAndReloadOnFade();
    call_zeroFill_80024A2_pet_tickSceneAndReloadOnFade();
    call_scenario_initEffectState_8003962_pet_tickSceneAndReloadOnFade();
    call_zeroFill_8003AB2_pet_tickSceneAndReloadOnFade();
    toolkit_extra = call_RandomizeExtraToolkitPointers_pet_tickSceneAndReloadOnFade();
    call_reloadCurNaviStatBoosts_813c3ac_pet_tickSceneAndReloadOnFade(toolkit_extra.r4, toolkit_extra.r5,
                                         toolkit_extra.r6, toolkit_extra.r7,
                                         freed.r9, freed.r11, freed.r12);

    /* Set the main jumptable index to 0x40 and leave the toolkit pointers in r5/r7. */
    result.r5_result = LD32(A_eToolkit + oToolkit_GameStatePtr);
    result.r7_result = A_eToolkit;
    jumptable_index_ptr = LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr);
    ST8(jumptable_index_ptr, 0x40);
    result.r0_result = jumptable_index_ptr;
    result.r1_result = 0x40;
    result.nz_result_pet_tickSceneAndReloadOnFade = 0x40;
    return result;
}

/* pet_tickSceneAndReloadOnFade: r10 = toolkit, no other inputs read. */
Next pet_tickSceneAndReloadOnFade(void) {
    PetTickResult_pet_tickSceneAndReloadOnFade result = tick_scene_and_reload_on_fade();
    R0 = result.r0_result;
    R1 = result.r1_result;
    R5 = result.r5_result;
    R7 = result.r7_result;
    SET_FLAGS_NZ(result.nz_result_pet_tickSceneAndReloadOnFade);
    RETURN_TO_CALLER();
}

/* ── mainState_runFrame_8005814 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result call_dispatch_80339CC_mainState_runFrame_8005814(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result call_scenario_runEffectStateJumptable_80039AA(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result call_object_dispatchByType_8003AFA(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result call_owMapObject_renderAll_8003BF4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98(void) {
    init_frame_palette_group_record();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result call_npc_drawSprites_800467C_mainState_runFrame_8005814(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result call_owMapObject_queueSprites_8004934(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result call_event_runArmedCallback_80024AE_mainState_runFrame_8005814(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible(&eToolkit);
}

typedef struct { u32 r4, r5; } call_sub_811F6E0_result;
void init_pet_menu(Toolkit *toolkit);
/* register form: generated wrapper: petMenu_openSubmenuAndSaveMapGroup_811F6E0 runs its typed function init_pet_menu directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_811F6E0_result call_sub_811F6E0(void) {
    init_pet_menu(G(Toolkit, R10));
    return (call_sub_811F6E0_result){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; } call_mainState_resetGameAndGoto28_8005524_result;
u32 reset_game_and_goto_main_state(u32 r4, u32 r5, u32 r6, u32 r7);
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 runs its typed function reset_game_and_goto_main_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_mainState_resetGameAndGoto28_8005524_result call_mainState_resetGameAndGoto28_8005524(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    R1 = reset_game_and_goto_main_state(R4, R5, R6, R7);
    return (call_mainState_resetGameAndGoto28_8005524_result){ R1, R2, R3, R5, R8, R9, R10, R11, R12 };
}

/* Registers the frame loop hands back to its caller. */
typedef struct {
    u32 r8, r9, r10, r11, r12;
} FrameRegs;

/* One frame of the main state. Each callee's returned registers are carried
 * into the next call, as the original leaves them in r4-r12. */
static FrameRegs mainState_runFrame(u32 r4, u32 r5, u32 r6, u32 r7,
                                    u32 r9, u32 r10, u32 r11, u32 r12) {
    u32 r8 = 0;   /* not an input; every full-return call below sets it */

    /* Update the world, effects, and objects. */
    {
        call_dispatch_80339CC_result s = call_dispatch_80339CC_mainState_runFrame_8005814();
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }
    {
        call_scenario_runEffectStateJumptable_80039AA_result s =
            call_scenario_runEffectStateJumptable_80039AA();
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }
    {
        call_object_dispatchByType_8003AFA_result s =
            call_object_dispatchByType_8003AFA(r4, r6);
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }

    /* Render the map and sprites for this frame. */
    call_sprite_setRenderFlushState_80027B4();
    call_sprite_resetPaletteCount_800286C();
    {
        call_owMapObject_renderAll_8003BF4_result s = call_owMapObject_renderAll_8003BF4();
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }
    call_scene_perFrame_paletteGroupRecordInit_8003E98();
    {
        call_npc_drawSprites_800467C_result s = call_npc_drawSprites_800467C_mainState_runFrame_8005814();
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }
    call_sprite_finalizeBattleSpriteGroupQueue_8004298();
    call_sprite_finishGroup_8004590();
    {
        call_owMapObject_queueSprites_8004934_result s = call_owMapObject_queueSprites_8004934();
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }
    {
        call_event_runArmedCallback_80024AE_result s =
            call_event_runArmedCallback_80024AE_mainState_runFrame_8005814(r4, r6, r7);
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7; r8 = s.r8;
        r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
    }

    /* While a screen fade runs, the chatbox and the map-reset path also run. */
    if (!call_IsScreenFadeActive()) {
        call_chatbox_8040818();
        {
            call_sub_811F6E0_result s = call_sub_811F6E0();
            r4 = s.r4; r5 = s.r5;
        }
        {
            call_mainState_resetGameAndGoto28_8005524_result s =
                call_mainState_resetGameAndGoto28_8005524(r4, r5, r6, r7, r9, r11, r12);
            r8 = s.r8; r9 = s.r9; r10 = s.r10; r11 = s.r11; r12 = s.r12;
        }
    }

    return (FrameRegs){ r8, r9, r10, r11, r12 };
}

/* mainState_runFrame_8005814: inputs r4-r7 r9-r12 lr; outputs r8-r12. */
Next mainState_runFrame_8005814(void) {
    FrameRegs out = mainState_runFrame(R4, R5, R6, R7, R9, R10, R11, R12);
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── pet_perFrameTickWithFadeReset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset call_dispatch_80339CC_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset call_scenario_runEffectStateJumptable_80039AA_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_dispatchByType_8003AFA_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_pet_perFrameTickWithFadeReset call_object_dispatchByType_8003AFA_pet_perFrameTickWithFadeReset(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_pet_perFrameTickWithFadeReset(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_pet_perFrameTickWithFadeReset(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset call_owMapObject_renderAll_8003BF4_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_drawSprites_800467C_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result_pet_perFrameTickWithFadeReset call_npc_drawSprites_800467C_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_perFrameTickWithFadeReset(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_pet_perFrameTickWithFadeReset(void) {
    finish_sprite_group();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset call_owMapObject_queueSprites_8004934_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset call_event_runArmedCallback_80024AE_pet_perFrameTickWithFadeReset(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset call_IsScreenFadeActive_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_chatbox_8040818_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_pet_perFrameTickWithFadeReset call_chatbox_8040818_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_pet_perFrameTickWithFadeReset){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset call_FreeAllObjectsOfSpecifiedTypes_pet_perFrameTickWithFadeReset(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_npc_clearOverworldNpcStateWord_8004702_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: npc_clearOverworldNpcStateWord_8004702 has no typed C interface yet */
static inline call_npc_clearOverworldNpcStateWord_8004702_result_pet_perFrameTickWithFadeReset call_npc_clearOverworldNpcStateWord_8004702_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
    return (call_npc_clearOverworldNpcStateWord_8004702_result_pet_perFrameTickWithFadeReset){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_resetAllGraphicsState_8005F40_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: resetAllGraphicsState_8005F40 has no typed C interface yet */
static inline call_resetAllGraphicsState_8005F40_result_pet_perFrameTickWithFadeReset call_resetAllGraphicsState_8005F40_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
    return (call_resetAllGraphicsState_8005F40_result_pet_perFrameTickWithFadeReset){ R4, R5, R6, R7 };
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_pet_perFrameTickWithFadeReset(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_pet_perFrameTickWithFadeReset(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_pet_perFrameTickWithFadeReset(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_pet_perFrameTickWithFadeReset(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_pet_perFrameTickWithFadeReset(void) {
    init_struct_2001010();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset call_RandomizeExtraToolkitPointers_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r6, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_pet_perFrameTickWithFadeReset call_reloadCurNaviStatBoosts_813c3ac_pet_perFrameTickWithFadeReset(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_pet_perFrameTickWithFadeReset){ R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object-type mask freed when a screen fade resets the scene (FreeAllObjectsOfSpecifiedTypes argument). */
#define FADE_RESET_OBJECT_TYPES 0x21u
/* Main jumptable index written when a fade reset finishes. */
#define FADE_RESET_MAIN_STATE 0x50u

/* Values the adapter writes back. lastResult is the value the last flag-setting
 * instruction of the original produced, which SET_FLAGS_NZ uses for N and Z. */
typedef struct {
    u32 r0, r1, r5, r7;
    u32 lastResult;
} PetTickResult;

/* Runs one frame of the overworld/battle pipeline. If no screen fade is active, returns the
 * registers as the last callee left them. Otherwise it resets the scene and graphics state and
 * requests the fade-reset main state. */
static PetTickResult pet_tickWithFadeReset(void) {
    PetTickResult out;

    /* Per-frame update and sprite queueing. */
    call_dispatch_80339CC_pet_perFrameTickWithFadeReset();
    call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset scenario =
        call_scenario_runEffectStateJumptable_80039AA_pet_perFrameTickWithFadeReset();
    call_object_dispatchByType_8003AFA_pet_perFrameTickWithFadeReset(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_pet_perFrameTickWithFadeReset();
    call_sprite_resetPaletteCount_800286C_pet_perFrameTickWithFadeReset();
    call_owMapObject_renderAll_8003BF4_pet_perFrameTickWithFadeReset();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_perFrameTickWithFadeReset();
    call_npc_drawSprites_800467C_pet_perFrameTickWithFadeReset();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_perFrameTickWithFadeReset();
    call_sprite_finishGroup_8004590_pet_perFrameTickWithFadeReset();
    call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset queued = call_owMapObject_queueSprites_8004934_pet_perFrameTickWithFadeReset();
    call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset armed =
        call_event_runArmedCallback_80024AE_pet_perFrameTickWithFadeReset(queued.r4, queued.r6, queued.r7);

    /* Nothing more to do unless a screen fade is running. */
    call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset fade = call_IsScreenFadeActive_pet_perFrameTickWithFadeReset();
    if (fade.z) {
        out.r0 = fade.r0;
        out.r1 = fade.r1;
        out.r5 = armed.r5;
        out.r7 = armed.r7;
        out.lastResult = 0;   /* Z set: the fade check's result was zero */
        return out;
    }

    /* Fade in progress: reset the chatbox, objects, graphics and effect state. */
    call_chatbox_8040818_pet_perFrameTickWithFadeReset();
    call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset freed =
        call_FreeAllObjectsOfSpecifiedTypes_pet_perFrameTickWithFadeReset(FADE_RESET_OBJECT_TYPES);
    call_npc_clearOverworldNpcStateWord_8004702_pet_perFrameTickWithFadeReset();
    call_resetAllGraphicsState_8005F40_pet_perFrameTickWithFadeReset();
    call_runSetupStepAndClearWorkArea_8005F6C_pet_perFrameTickWithFadeReset();
    call_sprite_initBattleFadeGfxState_80027C4_pet_perFrameTickWithFadeReset();
    call_zeroFill_80024A2_pet_perFrameTickWithFadeReset();
    call_scenario_initEffectState_8003962_pet_perFrameTickWithFadeReset();
    call_zeroFill_8003AB2_pet_perFrameTickWithFadeReset();
    call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset extra = call_RandomizeExtraToolkitPointers_pet_perFrameTickWithFadeReset();
    call_reloadCurNaviStatBoosts_813c3ac_pet_perFrameTickWithFadeReset(extra.r4, extra.r5, extra.r6, extra.r7,
                                         freed.r9, freed.r11, freed.r12);

    /* Ask the main state machine to switch to the fade-reset state. */
    GameState *gameStatePtr = eToolkit.GameStatePtr;
    u32 jumptableIndexPtr = eToolkit.MainJumptableIndexPtr;
    ST8(jumptableIndexPtr, FADE_RESET_MAIN_STATE);

    out.r0 = jumptableIndexPtr;
    out.r1 = FADE_RESET_MAIN_STATE;
    out.r5 = (u32)(uintptr_t)gameStatePtr;
    out.r7 = A_eToolkit;
    out.lastResult = FADE_RESET_MAIN_STATE;   /* last flag-setting op: mov r1, #0x50 */
    return out;
}

/* pet_perFrameTickWithFadeReset: 0800585A-080058D0 THUMB */
Next pet_perFrameTickWithFadeReset(void) {
    PetTickResult result = pet_tickWithFadeReset();
    R0 = result.r0;
    R1 = result.r1;
    R5 = result.r5;
    R7 = result.r7;
    SET_FLAGS_NZ(result.lastResult);
    RETURN_TO_CALLER();
}

/* ── owMap_checkWarpTrigger_80058D0 ── */
/* ---------------------------------------------------------------------------
 * owMap_checkWarpTrigger_80058D0 -- overworld warp trigger check
 *
 * Runs from the overworld dispatcher.  While the on-map-update gamestate is
 * active and nothing else owns the screen (no fade, no cutscene, no PET menu
 * state), the player's coordinates are matched against the current map's
 * warp triggers.  When one fires and its "warp seen" event flag is still
 * clear, the warp is armed in the oWarp2011bb0 state block and the cutscene
 * handler matching the warp's type is started via JumpTable8005948.
 *
 * The jump table is indexed by the warp's type *byte* (ldr r0,[r0,r1] with no
 * shift), so warp types 0,4,8,...,0x20 select its nine entries:
 *   0x00 gameState_beginEndingSequence_800596C  fade to black warp
 *   0x04 gamestate_setEventFlagsAndFadeOut                            fade to white warp
 *   0x08 map_onMapWarpCutscene_80059B4          jack out anim, fade to black,
 *                                               fade from black, jack in anim,
 *                                               walk in direction
 *   0x0C startInMapWarpCutscene_80059D0         jack out anim, auto camera
 *                                               scroll to another area in the
 *                                               same map, jack in anim, walk in
 *                                               direction
 *   0x10 ow_startJackOutMapEnterCutscene                            jack out warp
 *   0x14 startBeastSpCutscene                            levbus warp
 *   0x18 start_cutsceneWithFlagSwap                            underground warp
 *   0x1C start_setEventsAndFade                            like 0x00, but with a delay +
 *                                               plays a hardcoded sound
 *   0x20 gameState_fadeToOverworldAfterEvent                            same as above, different delay
 * ------------------------------------------------------------------------- */

/* oGameState_SubsystemIndex value while the map update gamestate is running. */
#define SUBSYSTEM_ON_MAP_UPDATE 4
/* Highest trigger index checkCoordinateTrigger_8031a7a may report. */
#define WARP_TRIGGER_MAX 0xF

/* register form: calls owPlayer_isBusyOrCutsceneActive_809E462 outside this file, which has no typed C interface yet.
 * Answers in flags: Z set means the on-map update is ready for a warp to be checked. */
static bool on_map_update_ready(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return ZERO_FLAG();
}

/* register form: calls warp_LoadCurrentAndReadUnk10_8005F28 outside this file, which has no
 * typed C interface yet.  Answers in flags: Z set means the warp state block is free to arm. */
static bool warp_state_ready(void) {
    GUEST_CALL(warp_LoadCurrentAndReadUnk10_8005F28);
    return ZERO_FLAG();
}

/* register form: calls TestPETMenuDataFlag outside this file, which has no typed C interface yet.
 * Z set if the flag is clear. */
static bool pet_menu_data_flag_set_sub_80058D0(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestPETMenuDataFlag);
    return !ZERO_FLAG();
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet.
 * Answers in flags: Z set while a screen fade is running. */
static bool screen_fade_active_sub_80058D0(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG();
}

/* register form: calls IsCutsceneScriptNonNull outside this file, which has no typed C interface
 * yet.  Answers in flags: Z clear while a cutscene script is running. */
static bool cutscene_script_non_null_sub_80058D0(void) {
    GUEST_CALL(IsCutsceneScriptNonNull);
    return !ZERO_FLAG();
}

/* register form: calls checkCoordinateTrigger_8031a7a outside this file, which has no typed C
 * interface yet.  Returns the trigger index delivered in r1; the original also copies it into
 * r4 (mov r4, r1) and that copy must stay live in guest r4 through later calls and early
 * returns up to the function's exit, which a typed C function cannot express. */
static s32 check_coordinate_trigger(u32 coords) {
    R0 = coords;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    R4 = R1;
    return (s32)R1;
}

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet.
 * Z set if the flag is clear. */
static bool event_flag_set(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();
}

/* register form: the warp cutscene handler is fetched from JumpTable8005948 at runtime and
 * reached through `mov lr, pc; bx r0`, so no typed wrapper exists for it.  Plants the register
 * state the original hands each handler at that call: r0 = handler address, r1 = jump table,
 * r2 = this warp's data entry, r4 = its byte offset into the warp data array, r5 = game state
 * (the handlers' self pointer).  The handler's leftover register state (including r8-r12,
 * which this function outputs) is left in the guest registers by the call itself. */
static u32 start_warp_cutscene(u32 handler, u32 warp_data, u32 data_offset, u32 game_state) {
    R0 = handler;
    R1 = A_JumpTable8005948;
    R2 = warp_data;
    R4 = data_offset;
    R5 = game_state;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Check the player's position against the map's warp triggers and start the matching warp
 * cutscene when one fires.  Returns entry_r5 unchanged; the original's push/pop keeps r5
 * intact across every path, so the adapter writes it back. */
static u32 check_map_warp_start(u32 entry_r5, Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;

    /* Warp triggers are only honoured while the on-map-update gamestate is active. */
    if (game_state->SubsystemIndex != SUBSYSTEM_ON_MAP_UPDATE)
        return entry_r5;

    /* Bail out while anything else rules out starting a warp. */
    if (!on_map_update_ready())
        return entry_r5;
    if (!warp_state_ready())
        return entry_r5;
    if (pet_menu_data_flag_set_sub_80058D0(1)) /* PET menu data flag 1 must be clear */
        return entry_r5;
    if (screen_fade_active_sub_80058D0())
        return entry_r5;
    if (cutscene_script_non_null_sub_80058D0())
        return entry_r5;

    /* Which warp trigger, if any, is the player standing on? */
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    s32 warp_index = check_coordinate_trigger((u32)(uintptr_t)player + oOWPlayerObject_Coords);
    if (warp_index < 1 || warp_index > WARP_TRIGGER_MAX)
        return entry_r5;

    /* Each trigger has a "warp seen" flag; ignore warps already taken. */
    if (event_flag_set(EVENT_16F0 + warp_index))
        return entry_r5;

    /* Arm the warp in the shared warp state block. */
    Warp2011bb0 *warp = toolkit->Warp2011bb0_Ptr;
    warp->WarpState = 1;
    warp->WarpIndex = warp_index;
    warp->MapGroupTransitionType = 0;

    /* Hand control to the cutscene for this warp's type, pointed at its data entry.  The
     * type byte indexes the jump table directly, one 4-byte word per type. */
    u32 data_offset = (warp_index - 1) * oWarpData_Size;
    Rec_check_map_warp_start_warp_data *warp_data = G(Rec_check_map_warp_start_warp_data, warp->WarpDataPtr + data_offset);
    u32 warp_type = warp_data->unk_02;
    u32 handler = JumpTable8005948[warp_type / sizeof(*JumpTable8005948)];
    start_warp_cutscene(handler, (u32)(uintptr_t)warp_data, data_offset, (u32)(uintptr_t)game_state);
    return entry_r5;
}

/* owMap_checkWarpTrigger_80058D0(r10 = toolkit) -> r1..r12; r5 preserved on every path.
 * r1/r2/r3/r4 on exit are whatever the last guest callee left behind (or the armed warp
 * values handed to the cutscene handler), which the GUEST_CALLs above already put in place.
 * r8-r12 are the original's outputs: unchanged on the early paths, and on the warp path
 * whatever the cutscene handler left, which the guest calls already left in place. */
Next owMap_checkWarpTrigger_80058D0(void) {
    R5 = check_map_warp_start(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── gameState_beginEndingSequence_800596C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

typedef struct { u32 entry_addr, fade_table_entry, fade_slot; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R5 };
}

typedef struct {
    u32 remaining_timers, timer_addr, timer_end_addr, timer_step, timer_value;
    bool carry, overflow;
} call_timer_tickCountdownTable_8035738_result_gameState_beginEndingSequence_800596C;
TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738_gameState_beginEndingSequence_800596C(void) {
    tick_countdown_table();
}

/* Begin the ending sequence: set the two ending event flags, start the screen fade,
 * reset the countdown timers, and hand the game state over to the overworld subsystem. */

#define SUBSYSTEM_OVERWORLD_RENDER 0x10   /* picked up by cbGameState_80050EC */
#define FADE_ARG_0                 0xC
#define FADE_ARG_1                 0x10

/* Event flags are passed as two bytes: a shared high byte and a per-event low byte. */
#define ENDING_EVENT_HIGH_BYTE     0x17
#define EVENT_1703_LOW_BYTE        3
#define EVENT_1738_LOW_BYTE        0x38

static void gameState_beginEndingSequence(GameState *game_state) {
    call_SetEventFlagFromImmediate(ENDING_EVENT_HIGH_BYTE, EVENT_1703_LOW_BYTE);
    call_SetEventFlagFromImmediate(ENDING_EVENT_HIGH_BYTE, EVENT_1738_LOW_BYTE);
    call_SetScreenFade(FADE_ARG_0, FADE_ARG_1);
    call_timer_tickCountdownTable_8035738_gameState_beginEndingSequence_800596C();
    game_state->SubsystemIndex = SUBSYSTEM_OVERWORLD_RENDER;
}

Next gameState_beginEndingSequence_800596C(void) {
    gameState_beginEndingSequence(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── gamestate_setEventFlagsAndFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r1, r2, r5; } call_SetScreenFade_result_gamestate_setEventFlagsAndFadeOut;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_gamestate_setEventFlagsAndFadeOut call_SetScreenFade_gamestate_setEventFlagsAndFadeOut(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_gamestate_setEventFlagsAndFadeOut){ R1, R2, R5 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_timer_tickCountdownTable_8035738_result_gamestate_setEventFlagsAndFadeOut;
/* register form: generated wrapper: timer_tickCountdownTable_8035738 has no typed C interface yet */
static inline call_timer_tickCountdownTable_8035738_result_gamestate_setEventFlagsAndFadeOut call_timer_tickCountdownTable_8035738_gamestate_setEventFlagsAndFadeOut(void) {
    GUEST_CALL(timer_tickCountdownTable_8035738);
    return (call_timer_tickCountdownTable_8035738_result_gamestate_setEventFlagsAndFadeOut){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Subsystem index for the overworld map (run by overworld_owMap_renderAndTickSubsystems_800536E). */
#define OVERWORLD_MAP_SUBSYSTEM 0x10

/* Set two event flags, start the screen fade-out, reset the countdown timer,
 * and switch the game state to the overworld map subsystem.
 * Returns the subsystem index written, which the original leaves in r0. */
static u32 set_event_flags_and_fade_out(u8 *game_state) {
    call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(0x17, 3);     /* EVENT_1703 */
    call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(0x17, 0x38);  /* EVENT_1738 */
    call_SetScreenFade_gamestate_setEventFlagsAndFadeOut(4, 0x10);
    call_timer_tickCountdownTable_8035738_gamestate_setEventFlagsAndFadeOut();
    *game_state = OVERWORLD_MAP_SUBSYSTEM;
    return OVERWORLD_MAP_SUBSYSTEM;
}

/* gamestate_setEventFlagsAndFadeOut: r5 = GameState pointer.
 * The final MOVS only sets N and Z; C and V are left by the timer call. */
Next gamestate_setEventFlagsAndFadeOut(void) {
    R0 = set_event_flags_and_fade_out(G(u8, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── map_onMapWarpCutscene_80059B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_map_onMapWarpCutscene_80059B4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_map_onMapWarpCutscene_80059B4(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Map-warp cutscene setup: clear EVENT_1703, set EVENT_1738, then start the
 * on-warp cutscene script with param 0. Returns nothing. */
#define EVENT_1703_HI 0x17   /* movflag EVENT_1703: r0 */
#define EVENT_1703_LO 3      /* movflag EVENT_1703: r1 */
#define EVENT_1738_HI 0x17   /* movflag EVENT_1738: r0 */
#define EVENT_1738_LO 0x38   /* movflag EVENT_1738: r1 */

static void start_map_warp_cutscene(void) {
    call_ClearEventFlagFromImmediate(EVENT_1703_HI, EVENT_1703_LO);
    call_SetEventFlagFromImmediate_map_onMapWarpCutscene_80059B4(EVENT_1738_HI, EVENT_1738_LO);

    /* Disabling this causes warps like in Lan's HP to no longer interact (but they
     * animate). Reproduces in Lan's HP, but not RoboDogComp, likely because it
     * applies to HomePages. */
    call_StartCutscene_map_onMapWarpCutscene_80059B4(A_CutsceneScriptOnMapWarp_8098a02, 0);
}

/* map_onMapWarpCutscene_80059B4 (0x080059B4): no inputs or outputs. */
Next map_onMapWarpCutscene_80059B4(void) {
    start_map_warp_cutscene();
    RETURN_TO_CALLER();
}

/* ── startInMapWarpCutscene_80059D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_startInMapWarpCutscene_80059D0(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_startInMapWarpCutscene_80059D0(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Event flag ids for the two flags set on an in-map warp.
 * The original sets them with movflag, which loads the flag bank
 * into r0 and the bit into r1. */
#define WARP_FLAG_BANK         0x17
#define WARP_FLAG_EVENT_1703   3     /* EVENT_1703 */
#define WARP_FLAG_EVENT_1738   0x38  /* EVENT_1738 */

/* Mark the in-map warp flags, then start the warp cutscene script with param 0. */
static void start_in_map_warp_cutscene(void) {
    call_SetEventFlagFromImmediate_startInMapWarpCutscene_80059D0(WARP_FLAG_BANK, WARP_FLAG_EVENT_1703);
    call_SetEventFlagFromImmediate_startInMapWarpCutscene_80059D0(WARP_FLAG_BANK, WARP_FLAG_EVENT_1738);
    call_StartCutscene_startInMapWarpCutscene_80059D0(A_CutsceneScriptOnInMapWarp_8098a78, 0);
}

/* startInMapWarpCutscene_80059D0: no inputs used, no outputs. */
Next startInMapWarpCutscene_80059D0(void) {
    start_in_map_warp_cutscene();
    RETURN_TO_CALLER();
}

/* ── ow_startJackOutMapEnterCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_startJackOutMapEnterCutscene(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Play the "jack-out finished" map-enter cutscene: first clear event flag 0x1703
 * (the flag that triggered the jack-out sequence), then start the cutscene script
 * CutsceneScriptOnMapEnterAfterJackOut with no parameter. */
static void ow_startJackOutMapEnterCutscene_impl(void) {
    call_ClearEventFlagFromImmediate_ow_startJackOutMapEnterCutscene(EVENT_1703 >> 8, EVENT_1703 & 0xFF); /* group 0x17, mask 3 */
    call_StartCutscene(A_CutsceneScriptOnMapEnterAfterJackOut_8098a2e, 0);
}

/* ow_startJackOutMapEnterCutscene() -> () */
Next ow_startJackOutMapEnterCutscene(void) {
    ow_startJackOutMapEnterCutscene_impl();
    RETURN_TO_CALLER();
}

/* ── startBeastSpCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_startBeastSpCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Start the beast SP cutscene (CutsceneScript_809b5ad, parameter 0).
 * The cutscene's results are not used, and the function returns nothing. */
static void start_beast_sp_cutscene(void) {
    call_StartCutscene_startBeastSpCutscene(A_CutsceneScript_809b5ad, 0);
}

/* startBeastSpCutscene: no register inputs used, no outputs */
Next startBeastSpCutscene(void) {
    start_beast_sp_cutscene();
    RETURN_TO_CALLER();
}

/* ── start_cutsceneWithFlagSwap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_start_cutsceneWithFlagSwap(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_start_cutsceneWithFlagSwap(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_start_cutsceneWithFlagSwap(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Swap the story event flags (clear 1703, set 1738), then start the cutscene
 * that goes with the new state. */
static void start_cutscene_with_flag_swap(void) {
    /* flag ids are passed split into high and low bytes */
    call_ClearEventFlagFromImmediate_start_cutsceneWithFlagSwap(EVENT_1703 >> 8, EVENT_1703 & 0xFF);
    call_SetEventFlagFromImmediate_start_cutsceneWithFlagSwap(EVENT_1738 >> 8, EVENT_1738 & 0xFF);

    call_StartCutscene_start_cutsceneWithFlagSwap(A_CutsceneScript_8098b1c, 0);
}

/* start_cutsceneWithFlagSwap() */
Next start_cutsceneWithFlagSwap(void) {
    start_cutscene_with_flag_swap();
    RETURN_TO_CALLER();
}

/* ── start_setEventsAndFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_start_setEventsAndFade(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

typedef struct {
    u32 fadeParam, fadeData, gameState;
} call_SetScreenFade_result_start_setEventsAndFade;

/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_start_setEventsAndFade call_SetScreenFade_start_setEventsAndFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_start_setEventsAndFade){ R1, R2, R5 };
}

typedef struct {
    u32 timerValue, timerIndex, gameState, timerTable, timerCount;
    bool c, v;
} call_timer_tickCountdownTable_8035738_result_start_setEventsAndFade;

TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738_start_setEventsAndFade(void) {
    tick_countdown_table();
}

#define EVENT_FLAG_GROUP_17 0x17
#define EVENT_1703_BIT      3
#define EVENT_1738_BIT      0x38

#define FADE_MODE           0xC
#define FADE_PARAM          0x10

#define FRAME_COUNTDOWN_START 60
#define SUBSYSTEM_OVERWORLD   0x10

/* Set the story flags and begin the transition to the overworld. */
static void start_events_and_fade_body(GameState *state) {
    call_SetEventFlagFromImmediate_start_setEventsAndFade(EVENT_FLAG_GROUP_17, EVENT_1703_BIT);
    call_SetEventFlagFromImmediate_start_setEventsAndFade(EVENT_FLAG_GROUP_17, EVENT_1738_BIT);
    call_SetScreenFade_start_setEventsAndFade(FADE_MODE, FADE_PARAM);
    call_timer_tickCountdownTable_8035738_start_setEventsAndFade();

    /* Hand off to the overworld with a 60-frame countdown. */
    state->FrameCountdown = FRAME_COUNTDOWN_START;
    state->SubsystemIndex = SUBSYSTEM_OVERWORLD;
}

Next start_setEventsAndFade(void) {
    start_events_and_fade_body(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── gameState_fadeToOverworldAfterEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_gameState_fadeToOverworldAfterEvent(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* SetScreenFade returns three values the caller does not use here. */
typedef struct { u32 fade_slot_data, fade_step_data, fade_table_ptr; } call_SetScreenFade_result_gameState_fadeToOverworldAfterEvent;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_gameState_fadeToOverworldAfterEvent call_SetScreenFade_gameState_fadeToOverworldAfterEvent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_gameState_fadeToOverworldAfterEvent){ R1, R2, R5 };
}

/* timer_tickCountdownTable_8035738 returns the table registers and flags; this function ignores them. */
TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738(void) {
    tick_countdown_table();
}

/* Flag IDs are encoded as word-in-the-high-byte, bit-index-in-the-low-byte;
 * SetEventFlagFromImmediate takes the two halves as separate arguments. */

/* Screen fade and state timing used when leaving the map after an event. */
enum {
    OVERWORLD_FADE_FRAMES_DOWN = 12,        /* frames the fade takes to go down */
    OVERWORLD_FADE_FRAMES_PER_STEP = 16,    /* frames per fade step */
    OVERWORLD_ENTRY_COUNTDOWN_FRAMES = 160, /* state countdown before the overworld starts */
    /* Game state ID for the overworld map subsystem. The name is descriptive, not
     * taken from bn6f_constants.h; check for an existing name there. */
    GAME_SUBSYSTEM_OVERWORLD_MAP = 0x10,
};

/* Fade out and return to the overworld after an event/cutscene finishes:
 * clear the cutscene event flags, start a screen fade, keep the countdown
 * table ticking, then arm the state timer and switch the game state to the
 * overworld map subsystem. */
static void fade_to_overworld_after_event(GameState *state)
{
    /* EVENT_1703: the event/cutscene has finished */
    call_SetEventFlagFromImmediate_gameState_fadeToOverworldAfterEvent(EVENT_1703 >> 8, EVENT_1703 & 0xFF);
    /* EVENT_1738: leaving the map after the event */
    call_SetEventFlagFromImmediate_gameState_fadeToOverworldAfterEvent(EVENT_1738 >> 8, EVENT_1738 & 0xFF);

    call_SetScreenFade_gameState_fadeToOverworldAfterEvent(OVERWORLD_FADE_FRAMES_DOWN, OVERWORLD_FADE_FRAMES_PER_STEP);

    call_timer_tickCountdownTable_8035738();

    state->FrameCountdown = OVERWORLD_ENTRY_COUNTDOWN_FRAMES;

    /* triggers overworld_owMap_renderAndTickSubsystems_800536E via cbGameState_80050EC */
    state->SubsystemIndex = GAME_SUBSYSTEM_OVERWORLD_MAP;
}

/* gameState_fadeToOverworldAfterEvent(r5 = self: * GameState, r10 = flag bank) -> void */
Next gameState_fadeToOverworldAfterEvent(void) {
    fade_to_overworld_after_event(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── checkThenStartBattle_8005A8C ── */
/* Event flags (bank 0x17) that suppress an automatic battle start.
 * TestEventFlagFromImmediate takes the bank byte in r0 and the index byte in r1. */
#define EVENT_FLAG_PLAYER_ADVANCE_FORWARD 0x1717
#define EVENT_FLAG_1700                   0x1700
#define EVENT_FLAG_173E                   0x173E

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static u32 event_flag_set_checkThenStartBattle_8005A8C(u16 flag) {
    R0 = flag >> 8;          /* flag bank */
    R1 = flag & 0xFF;        /* flag index within the bank */
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();     /* NE = flag is set */
}

/* register form: calls owPlayer_isBusyOrCutsceneActive_809E462 outside this file, which has no typed C interface yet */
static u32 sub_809E462_blocks_battle(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return !ZERO_FLAG();     /* NE = the guard trips */
}

/* register form: calls warp_LoadCurrentAndReadUnk10_8005F28 outside this file, which has no typed C interface yet */
static u32 warp_check_blocks_battle(void) {
    GUEST_CALL(warp_LoadCurrentAndReadUnk10_8005F28);
    return !ZERO_FLAG();     /* NE = a warp is in progress */
}

/* register form: calls TestPETMenuDataFlag outside this file, which has no typed C interface yet */
static u32 pet_menu_data_flag_set(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestPETMenuDataFlag);
    return !ZERO_FLAG();     /* NE = flag is set */
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static u32 screen_fade_active_checkThenStartBattle_8005A8C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();     /* NE = a fade is running */
}

/* register form: calls IsCutsceneScriptNonNull outside this file, which has no typed C interface yet */
static u32 cutscene_script_non_null(void) {
    GUEST_CALL(IsCutsceneScriptNonNull);
    return !ZERO_FLAG();     /* NE = a cutscene script is running */
}

/* register form: calls chatbox_mask_eFlags2009F38 outside this file, which has no typed C interface yet */
static u32 chatbox_flag_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return !ZERO_FLAG();     /* NE = any of the masked chatbox flags is set */
}

/* register form: calls battle_tryEncounter_80AA4C0 outside this file, which has no typed C interface yet */
static u32 get_battle_settings(void **settings_out) {
    GUEST_CALL(battle_tryEncounter_80AA4C0);
    *settings_out = (void *)R0;
    return !ZERO_FLAG();     /* NE = pending battle settings are available */
}

/* register form: calls StartBattle outside this file, which has no typed C interface yet */
static void start_battle(void *settings, u32 flag) {
    R0 = (u32)settings;
    R1 = flag;
    GUEST_CALL(StartBattle);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade(u32 kind, u32 param) {
    R0 = kind;
    R1 = param;
    GUEST_CALL(SetScreenFade);
}

/* Every guard for an automatic battle start must pass; the first failing one
 * sends the original straight to its epilogue (the bne/beq to locret_8005AF2),
 * which here is a plain early return. */
static void check_then_start_battle_body(GameState *gameState) {
    if (gameState->SubsystemIndex != 4)     /* oGameState_SubsystemIndex is at offset 0 */
        return;                  /* only while in the field subsystem */

    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_PLAYER_ADVANCE_FORWARD))
        return;                  /* player is stepping forward */
    if (sub_809E462_blocks_battle())
        return;
    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_1700))
        return;
    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_173E))
        return;
    if (warp_check_blocks_battle())
        return;                  /* a warp is in progress */
    if (pet_menu_data_flag_set(1))
        return;                  /* a PET menu is open */
    if (!screen_fade_active_checkThenStartBattle_8005A8C())
        return;                  /* an active fade is required */
    if (cutscene_script_non_null())
        return;                  /* a cutscene is running */
    if (chatbox_flag_set(0x80))
        return;                  /* chatbox text is still on screen */

    /* Everything is clear: take the pending battle settings and start the fight. */
    void *settings;
    if (!get_battle_settings(&settings))
        return;                  /* no battle queued */

    start_battle(settings, 1);
    set_screen_fade(0x2C, 0x10); /* fade out into the battle */
}

static void check_then_start_battle(Toolkit *toolkit) {
    /* register form: the original keeps the game-state pointer in guest r5 across
     * every call below (mov r5,r10; ldr r5,[r5,#oToolkit_GameStatePtr]) and only
     * restores the caller's value with the final pop {r5}, so it has to live in R5
     * while the callees run. */
    u32 savedR5 = R5;
    GameState *gameState = G(GameState, LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr));
    R5 = (u32)(uintptr_t)gameState;

    check_then_start_battle_body(gameState);

    R5 = savedR5;                /* the original's pop {r5} */
}

/* checkThenStartBattle_8005A8C: checks the field-state guards and, if all pass,
 * starts the queued battle and fades the screen. r10 = toolkit. */
Next checkThenStartBattle_8005A8C(void) {
    check_then_start_battle(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── gamestate_openPetMenuOnStartPress_8005AF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_gamestate_openPetMenuOnStartPress_8005AF4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 read_warp_state(void);
/* generated wrapper: warp_LoadCurrentAndReadUnk10_8005F28 calls its typed function read_warp_state directly (C values, no guest registers) */
static inline bool call_warp_LoadCurrentAndReadUnk10_8005F28(void) {
    u32 result = read_warp_state();
    return result == 0;
}

PetMenuFlagTest test_pet_menu_flag(u32 mask);
typedef struct { u32 base; bool z; } call_TestPETMenuDataFlag_result;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result){ result.base, result.result == 0 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_gamestate_openPetMenuOnStartPress_8005AF4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    copy_overworld_player_to_game_state();
}

void init_pet_menu_pet_initMenu_811EC10(Toolkit *toolkit);
/* generated wrapper: pet_initMenu_811EC10 calls its typed function init_pet_menu_pet_initMenu_811EC10 directly (C values, no guest registers) */
static inline void call_pet_initMenu_811EC10(void) {
    init_pet_menu_pet_initMenu_811EC10(G(Toolkit, A_eToolkit));
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    init_struct_2001010();
}

/* Event flag bank passed as r0 to TestEventFlagFromImmediate for every flag checked here. */
#define PET_MENU_FLAG_BANK 0x17

/* TestEventFlagFromImmediate: Z clear when the flag is set. */
static bool pet_menu_flag_is_set(u32 flag) {
    return !call_TestEventFlagFromImmediate_gamestate_openPetMenuOnStartPress_8005AF4(PET_MENU_FLAG_BANK, flag);
}

/* Opens the PET menu when Start is pressed on the overworld (subsystem 4) and nothing
 * blocks it. If the PET menu data flag is already set, only the subsystem index changes.
 * Returns nothing; r10 is preserved. */
static void open_pet_menu_on_start(Toolkit *toolkit) {
    GameState *gamestate = toolkit->GameStatePtr;

    if (gamestate->SubsystemIndex != 4)    /* not on the overworld */
        return;
    if (pet_menu_flag_is_set(EVENT_1717_PLAYER_ADVANCE_FORWARD))
        return;
    if (pet_menu_flag_is_set(EVENT_IN_SLIPRUN_STATE))
        return;
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462())  /* player busy */
        return;
    if (!call_warp_LoadCurrentAndReadUnk10_8005F28())     /* warp in progress */
        return;

    call_TestPETMenuDataFlag_result menu = call_TestPETMenuDataFlag(1);
    if (!menu.z) {
        /* PET menu data is already set up: go straight to the PET menu state. */
        gamestate->SubsystemIndex = 0x18;
        return;
    }

    if (call_IsScreenFadeActive_gamestate_openPetMenuOnStartPress_8005AF4())                         /* screen fade running */
        return;
    if (!call_IsCutsceneScriptNonNull())                   /* cutscene running */
        return;
    if (!call_chatbox_mask_eFlags2009F38(0x80))            /* chatbox blocking input */
        return;
    if (call_IsButtonPressed(JOYPAD_START))                /* Start not pressed */
        return;
    if (pet_menu_flag_is_set(EVENT_PET_DISABLED))
        return;

    /* PlaySoundEffect takes r2 as input. The original passes the r2 that
     * TestPETMenuDataFlag left behind. */
    call_PlaySoundEffect_gamestate_openPetMenuOnStartPress_8005AF4(SOUND_SELECT_79, menu.base);
    call_updatePlayerGameState_800107A_gamestate_openPetMenuOnStartPress_8005AF4();
    call_pet_initMenu_811EC10();
    call_scenario_initEffectState_8003962_gamestate_openPetMenuOnStartPress_8005AF4();

    call_zeroFill_8003AB2_gamestate_openPetMenuOnStartPress_8005AF4();
    gamestate->SubsystemIndex = 0x18;
}

/* gamestate_openPetMenuOnStartPress_8005AF4(r10 = toolkit) */
Next gamestate_openPetMenuOnStartPress_8005AF4(void) {
    open_pet_menu_on_start(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── nullsub_8005B6A ── */
/* nullsub_8005B6A: does nothing. The push {r5,lr} / pop {r5,pc} pair saves
 * r5 and lr, then restores r5 and returns through lr, so r5 and the stack
 * are unchanged on exit. Only the return remains. */
static void nullsub_8005B6A_body(void) {
    /* intentionally empty */
}

/* nullsub_8005B6A: 08005B6A-08005B6E THUMB, bn6f asm00_1.s:5768
 *   inputs:  lr
 *   outputs: -
 *   clobbers: -
 *   preserved: r5 */
Next nullsub_8005B6A(void) {
    nullsub_8005B6A_body();
    RETURN_TO_CALLER();
}

/* ── ow_selectHandlerGuarded ── */
/*
 * ow_selectHandlerGuarded: Per-frame overworld gate that runs the Select-button handler only when no cutscene,
 * fade, busy state, or blocking flag is active.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08005B6E-08005BC8
 * THUMB, bn6f asm00_1.s:5835). Contract: inputs r10; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_selectHandlerGuarded_typed) */
static Next L_ow_selectHandlerGuarded(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R5 = r5; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r5 = R5; r10 = R10; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08005B6E: mov r5, r10 */
    r5 = r10;
    /* 08005B70: ldr r5, [r5,#oToolkit_GameStatePtr] */
    r5 = LD32(r5 + oToolkit_GameStatePtr);
    /* 08005B72: ldrb r0, [r5,#oGameState_SubsystemIndex] */
    r0 = LD8(r5);
    /* 08005B74: cmp r0, #4 */
    if (r0 != 4) goto L_08005BC6;
    /* 08005B76: bne locret_8005BC6 */
    /* 08005B78: movflag EVENT_1717_PLAYER_ADVANCE_FORWARD */
    r0 = 0x17;
    /* 08005B7A: movs r1, #23 */
    r1 = 0x17;
    /* 08005B7C: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B80 | 1u; CALL_DIRECT(TestEventFlagFromImmediate); SYNC_CHECK(0x8005B80, R2, R5, R10); nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x8005B80); }
    /* 08005B80: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005B82: bl owPlayer_isBusyOrCutsceneActive_809E462 */
    {  SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B86 | 1u; CALL_LEAF(owPlayer_isBusyOrCutsceneActive_809E462, 0x8005B86); SYNC_CHECK(0x8005B86, R2, R5, R10); nz = cpu.nz; RET_ASSERT(0x8005B86); }
    /* 08005B86: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005B88: bl warp_LoadCurrentAndReadUnk10_8005F28 */
    {  SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B8C | 1u; CALL_LEAF(warp_LoadCurrentAndReadUnk10_8005F28, 0x8005B8C); SYNC_CHECK(0x8005B8C, R2, R5, R10); nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x8005B8C); }
    /* 08005B8C: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005B8E: mov r0, #1 */
    r0 = 1;
    /* 08005B90: bl TestPETMenuDataFlag */
    { R0 = r0; SYNC_SNAP(R5, R10) LR = (u32)0x8005B94 | 1u; CALL_LEAF(TestPETMenuDataFlag, 0x8005B94); SYNC_CHECK(0x8005B94, R5, R10); r2 = R2; nz = cpu.nz; RET_ASSERT(0x8005B94); }
    /* 08005B94: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005B96: bl IsScreenFadeActive // () -> zf */
    {  SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B9A | 1u; CALL_DIRECT(IsScreenFadeActive); SYNC_CHECK(0x8005B9A, R2, R5, R10); r1 = R1; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x8005B9A); }
    /* 08005B9A: beq locret_8005BC6 */
    if (COND_EQ) goto L_08005BC6;
    /* 08005B9C: bl IsCutsceneScriptNonNull // () -> !zf */
    {  SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x8005BA0 | 1u; CALL_LEAF(IsCutsceneScriptNonNull, 0x8005BA0); SYNC_CHECK(0x8005BA0, R1, R2, R5, R10); nz = cpu.nz; RET_ASSERT(0x8005BA0); }
    /* 08005BA0: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005BA2: mov r0, #0x80 */
    r0 = 0x80;
    /* 08005BA4: bl chatbox_mask_eFlags2009F38 // (int flag) -> int */
    { R0 = r0; SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x8005BA8 | 1u; CALL_LEAF(chatbox_mask_eFlags2009F38, 0x8005BA8); SYNC_CHECK(0x8005BA8, R1, R2, R5, R10); nz = cpu.nz; RET_ASSERT(0x8005BA8); }
    /* 08005BA8: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005BAA: movflag EVENT_1739 */
    r0 = 0x17;
    /* 08005BAC: movs r1, #57 */
    r1 = 0x39;
    /* 08005BAE: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005BB2 | 1u; CALL_DIRECT(TestEventFlagFromImmediate); SYNC_CHECK(0x8005BB2, R2, R5, R10); nz = cpu.nz; RET_ASSERT(0x8005BB2); }
    /* 08005BB2: bne locret_8005BC6 */
    if (COND_NE) goto L_08005BC6;
    /* 08005BB4: mov r0, r10 */
    r0 = r10;
    /* 08005BB6: ldr r0, [r0,#oToolkit_JoypadPtr] */
    r0 = LD32(r0 + oToolkit_JoypadPtr);
    /* 08005BB8: ldrh r1, [r0] */
    r1 = LD16(r0);
    /* 08005BBA: ldrh r0, [r0,#2] */
    r0 = LD16(r0 + 2);
    /* 08005BBC: mov r2, #4 */
    r2 = 4;
    /* 08005BBE: tst r0, r2 */
    if ((r0 & r2) == 0) goto L_08005BC6;
    /* 08005BC0: beq locret_8005BC6 */
    /* 08005BC2: bl ow_startWarpTransition */
    { R5 = r5; SYNC_SNAP(R10) LR = (u32)0x8005BC6 | 1u; CALL_LEAF(ow_startWarpTransition, 0x8005BC6); SYNC_CHECK(0x8005BC6, R10);  RET_ASSERT(0x8005BC6); }
L_08005BC6:;
    /* 08005BC6: pop {r5,pc} */
    { u32 a = SP;
      r5 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void ow_selectHandlerGuarded_typed(void) {
    u32 return_address = LR;
    run(L_ow_selectHandlerGuarded);
    LR = return_address;
}

/*
 * ow_selectHandlerGuarded() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_selectHandlerGuarded(void) {
    ow_selectHandlerGuarded_typed();
    return DONE;
}

/* ── StartBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_from_settings(Rec_get_battle_effects_from_settings_settings *settings);
/* generated wrapper: GetBattleEffectsFromBattleSettings calls its typed function get_battle_effects_from_settings directly (C values, no guest registers) */
static inline u32 call_GetBattleEffectsFromBattleSettings(Rec_get_battle_effects_from_settings_settings *settings) {
    return get_battle_effects_from_settings(settings);
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A(void) {
    copy_overworld_player_to_game_state();
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in, Toolkit *toolkit);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in, &eToolkit);
}

typedef struct { u32 r1, r2, r3, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R10 };
}

/* StartBattle (0x08005BC8, bn6f asm00_1.s:5821).
 * Records the battle data pointer, copies the map group into the last-map
 * slot, optionally refreshes the player state, then starts the battle
 * subsystem with its music and the battle-start sound effect.
 * Returns the r2, r3 and r10 that PlaySoundEffect left behind. The original's
 * pop restores r4-r7, so the adapter leaves them alone. */

typedef struct {
    u32 r2;
    u32 r3;
    u32 r10;
} StartBattleResult;

static StartBattleResult start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                                      u32 r2, Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    call_PlaySoundEffect_result sfx;

    ST32((uintptr_t)game_state + oGameState_CurBattleDataPtr, (u32)(uintptr_t)battle_data);

    /* Flag 0x4000 from the battle settings: also remember the battle data
     * in the S2001c04 block. */
    if (call_GetBattleEffectsFromBattleSettings(battle_data) & 0x4000)
        s2001c04->Unk_1c = (uintptr_t)game_state->CurBattleDataPtr;

    ST16((uintptr_t)game_state + oGameState_LastMapGroup,
         game_state->MapId);

    if (update_player_state != 0)
        call_updatePlayerGameState_800107A();

    /* Hand control to the battle init subsystem (index 8). */
    game_state->SubsystemIndex = 8;
    call_musicGameState_8000784(8, r2);

    sfx = call_PlaySoundEffect(SOUND_BATTLE_START, r2);
    return (StartBattleResult){ sfx.r2, sfx.r3, sfx.r10 };
}

/* StartBattle: r0 = battle data, r1 = update player state flag,
 * r2 passed through, r10 = toolkit base. Outputs r2, r3, r10. */
Next StartBattle(void) {
    StartBattleResult res = start_battle_StartBattle(G(Rec_get_battle_effects_from_settings_settings, R0), R1, R2, G(Toolkit, R10));
    R2 = res.r2;
    R3 = res.r3;
    R10 = res.r10;
    RETURN_TO_CALLER();
}
