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
 * list becomes an empty chain: the start node points forward to the sentinel, and
 * the sentinel points back to the start node. Neither end links any further. */
void clear_battle_object_linked_lists(void) {

    eUnkBattleObjectLinkedList.Prev = NULL;                                 /* unk list: empty */
    eBattleObjectsLinkedListStart.Prev = NULL;                              /* start: no previous node */
    eBattleObjectsLinkedListStart.Next = &eBattleObjectsLinkedListSentinel; /* start -> sentinel */
    eBattleObjectsLinkedListSentinel.Prev = &eBattleObjectsLinkedListStart; /* sentinel -> start */
    eBattleObjectsLinkedListSentinel.Next = NULL;                           /* sentinel: no next node */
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
static void call_object_update_routine(u32 updateRoutine, u32 indexTimes4, u8 flags, u32 objectCore, u32 gameState,
                                       u32 node) {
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

    R0 = savedR0;
    R1 = savedR1;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
}

/* Run one frame of battle object logic. For each node of eBattleObjectsLinkedListStart walk the
 * inner linked list until the sentinel. For every non-sentinel node call the routine chosen by
 * its type and index through the per-type jumptable, then call object_800372A on it. While
 * the battle is paused (menu open) only objects flagged PAUSE_UPDATE keep updating; while
 * time is stopped only objects flagged UPDATE_WHILE_TIME_STOPPED do. The original zeroes a
 * never-read stack slot each frame, which is omitted. */
void run_battle_object_logic(void) {
    clear_object_scratch_bytes();

    BattleObject *node = G(BattleObject, LD32(A_eBattleObjectsLinkedListStart + oBattleObject_LinkedList_Next));
    for (;;) {
        if (node == A_eBattleObjectsLinkedListSentinel_Prev) {
            break;
        }

        eUnkBattleObjectLinkedList.Prev = (BattleObjectsLinkedListSentinel *)node;

        BattleObject *objectCore =
            G(BattleObject, (uintptr_t)node + 0x10); /* the object's own fields start 0x10 into the node */
        u8 flags = objectCore->Flags;
        GameState *gameState = eToolkit.GameStatePtr;
        bool paused = gameState->BattlePaused != 0;

        /* while paused, only PAUSE_UPDATE objects run; outside pause, all objects are candidates */
        bool shouldRun = !paused || (flags & OBJECT_FLAG_PAUSE_UPDATE) != 0;

        /* while time is stopped, only objects flagged UPDATE_WHILE_TIME_STOPPED run */
        if (shouldRun) {
            bool timeStopped = battle_is_time_stopped();
            if (!timeStopped || (flags & OBJECT_FLAG_UPDATE_WHILE_TIME_STOPPED) != 0) {
                /* dispatch: outer index is the low 4 bits of Type, inner index is Index */
                u8 type = objectCore->Type & 0xF;
                u32 *typeJumptable =
                    G(u32, LD32(A_RunBattleObjectLogic_BattleObjectFunctionJumptableTable + (u32)type * 4));
                u32 index = objectCore->Index;
                u32 updateRoutine = typeJumptable[index];
                /* the original uses index*4 in the second LDR, and reads index directly with
                 * LSL #2; reusing index*4 here keeps the dispatch identical */
                call_object_update_routine(updateRoutine, index * 4, flags, (uintptr_t)objectCore, (uintptr_t)gameState,
                                           (uintptr_t)node);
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
    run_battle_object_logic(); /* r10 = toolkit pointer on entry */
    RETURN_TO_CALLER();
}

/* ── SpawnBattleObjectCommon ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
typedef struct {
    bool c;
    bool v;
} call_ZeroFillByWord_result_SpawnBattleObjectCommon;
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline call_ZeroFillByWord_result_SpawnBattleObjectCommon call_ZeroFillByWord_SpawnBattleObjectCommon(u32 dest,
                                                                                                             u32 size) {
    zero_fill_by_word(dest, size);
    return (call_ZeroFillByWord_result_SpawnBattleObjectCommon){false, false};
}

enum {
    OBJECT_TYPE_MASK_SpawnBattleObjectCommon = 0xF, /* bits of the object type that select the pool */
    LIST_NODE_SIZE = 0x10                           /* linked-list header in front of every pooled object */
};

#define SIGN_BIT     (1u << 31)
#define TOP_TWO_BITS (3u << 30)
#define ALL_BITS     (~0u)

/* Encode a (c, v) pair into operands for SET_FLAGS_CMP so that the resulting
 * CMP produces the same carry and overflow flags. */
static void encode_cv_for_cmp(bool c, bool v, u32 *a, u32 *b) {
    if (c && !v) {
        *a = 1;
        *b = 0;
    } else if (!c && !v) {
        *a = 0;
        *b = 1;
    } else if (c && v) {
        *a = SIGN_BIT;
        *b = 1;
    } else {
        *a = 1;
        *b = SIGN_BIT;
    }
}

/* Take a free slot from the pool of OBJ_TYPE and set up the object's header from the five initial words.
 * Returns the object, or NULL if the pool is full; RES receives the values the spawn leaves behind. */
static BattleObject *allocate_battle_object(u32 obj_type, u32 init0, u32 init1, u32 init2, u32 init3, u32 init4,
                                            BattleObjectSpawn *res) {
    u32 type = obj_type & OBJECT_TYPE_MASK_SpawnBattleObjectCommon;
    const Rec_dword_80032D0 *desc = &dword_80032D0[type];

    u32 *active_bits = desc->ActiveBits;
    u8 *node = (u8 *)desc->unk_04;
    u32 pool_end = desc->unk_08;
    u32 stride = desc->unk_0C;
    u32 user_size = desc->unk_0D;
    u32 flags = desc->unk_0E;

    u32 mask = SIGN_BIT;
    u32 bits = *active_bits;

    /* Scan the active-object bitfield from MSB to LSB for a free slot. */
    while (bits & mask) {
        mask >>= 1;
        node += stride;
        if (node < pool_end) {
            continue;
        }
        /* Pool exhausted: no object. */
        res->index_or_descriptor_offset = type << 4;
        res->x_or_bitfield_address = (uintptr_t)active_bits;
        res->y_or_slot_mask = mask;
        res->z_or_pool_end = pool_end;
        res->object_address = 0;
        /* The last compare found the node at or past the pool end: C=1, V=0. */
        encode_cv_for_cmp(true, false, &res->cmp_a, &res->cmp_b);
        return NULL;
    }

    /* Mark the slot active and advance past the linked-list header. */
    *active_bits = bits | mask;
    BattleObject *object = (BattleObject *)(node + LIST_NODE_SIZE);

    /* Zero the user data, which starts after the object header. */
    call_ZeroFillByWord_result_SpawnBattleObjectCommon zfw =
        call_ZeroFillByWord_SpawnBattleObjectCommon((uintptr_t)&object->Params, user_size);
    encode_cv_for_cmp(zfw.c, zfw.v, &res->cmp_a, &res->cmp_b);

    /* Default flags of this object type. */
    object->Flags = flags;

    /* The five words of the caller's init record. */
    object->Index = init0;
    object->XCoord = init1;
    object->YCoord = init2;
    object->ZCoord = init3;
    object->Params = init4;

    res->index_or_descriptor_offset = init0;
    res->x_or_bitfield_address = init1;
    res->y_or_slot_mask = init2;
    res->z_or_pool_end = init3;
    res->object_address = (uintptr_t)object;
    return object;
}

BattleObjectSpawn spawn_battle_object_from_words(u32 obj_type, u32 init0, u32 init1, u32 init2, u32 init3, u32 init4) {
    BattleObjectSpawn res;
    allocate_battle_object(obj_type, init0, init1, init2, init3, init4, &res);
    return res;
}

/* Spawn a battle object of OBJ_TYPE from a record of five words in memory. */
BattleObjectSpawn spawn_battle_object_from_record(u32 obj_type, const Rec_spawn_battle_object_ctx_stack *record) {
    return spawn_battle_object_from_words(obj_type, record->unk_00, record->unk_04, record->unk_08, record->unk_0C,
                                          record->unk_10);
}

Next SpawnBattleObjectCommon(void) {
    BattleObjectSpawn res = spawn_battle_object_from_record(R0, G(Rec_spawn_battle_object_ctx_stack, R1));
    R0 = res.index_or_descriptor_offset;
    R1 = res.x_or_bitfield_address;
    R2 = res.y_or_slot_mask;
    R3 = res.z_or_pool_end;
    R5 = res.object_address;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

AttachOutcome attach_or_update(BattleObjectsLinkedListSentinel *object_base);

/* Operands of an addition whose result has the N and Z of NZ_VALUE and whose carry is that of the compare CMP_A, CMP_B.
 * V is clear: both compares are of two addresses in the same memory region. */
static void set_spawn_flags(SpawnedBattleObject *out, u32 nz_value, u32 cmp_a, u32 cmp_b) {
    u32 result = nz_value == 0 ? 0u : ((s32)nz_value < 0 ? SIGN_BIT : 1u);
    out->flag_a = cmp_a < cmp_b ? 0u : (result == SIGN_BIT ? TOP_TWO_BITS : ALL_BITS);
    out->flag_b = result - out->flag_a;
}

/* Spawn a battle object of OBJ_TYPE from the five words of its record and attach it to the linked list, if a slot was free. */
SpawnedBattleObject spawn_and_attach_battle_object(u32 obj_type, u32 index, u32 x, u32 y, u32 z, u32 params) {
    BattleObjectSpawn spawned;
    BattleObject *object = allocate_battle_object(obj_type, index, x, y, z, params, &spawned);
    SpawnedBattleObject out = {.index_or_descriptor_offset = spawned.index_or_descriptor_offset,
                               .list_head_or_slot_map = spawned.x_or_bitfield_address,
                               .neighbor_or_slot_mask = spawned.y_or_slot_mask,
                               .z_or_pool_end = spawned.z_or_pool_end,
                               .object = object};

    if (object == NULL) {
        set_spawn_flags(&out, 0, spawned.cmp_a, spawned.cmp_b);
    } else {
        AttachOutcome attached = attach_or_update((BattleObjectsLinkedListSentinel *)object);
        out.index_or_descriptor_offset = attached.object_or_node;
        out.list_head_or_slot_map = attached.value_or_list_head;
        out.neighbor_or_slot_mask = attached.mask_or_next_node;
        set_spawn_flags(&out, attached.nz_value, attached.cmp_a, attached.cmp_b);
    }
    return out;
}

/* ── object_spawnType1 ── */
SpawnedBattleObject spawn_and_attach_battle_object(u32 obj_type, u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type 1 battle object. */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return spawn_and_attach_battle_object(1, index, x, y, z, params);
}

/* object_spawnType1(r0 = index, r1 = x, r2 = y, r3 = z, r4 = params) -> r5 = object or 0, r0-r3, flags */
Next object_spawnType1(void) {
    SpawnedBattleObject out = spawn_type1(R0, R1, R2, R3, R4);
    R0 = out.index_or_descriptor_offset;
    R1 = out.list_head_or_slot_map;
    R2 = out.neighbor_or_slot_mask;
    R3 = out.z_or_pool_end;
    R5 = (u32)(uintptr_t)out.object;
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 0800333C: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 0800333E: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 08003340: mov r7, sp */
    r7 = SP;
    /* 08003342: stmia r7!, {r0-r4} */
    {
        u32 a = r7;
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
    {
        R0 = r0;
        R1 = r1;
        R7 = r7;
        SYNC_SNAP(R4) LR = (u32)0x800334C | 1u;
        CALL_LEAF(SpawnBattleObjectCommon, 0x800334C);
        SYNC_CHECK(0x800334C, R4);
        r3 = R3;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x800334C);
    }
    /* 0800334C: tst r5, r5 */
    if ((r5 & r5) == 0) {
        goto L_08003354;
    }
    /* 0800334E: beq loc_8003354 */
    /* 08003350: bl UpdateBattleObjectLinkedList */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x8003354 | 1u;
        CALL_LEAF(UpdateBattleObjectLinkedList, 0x8003354);
        SYNC_CHECK(0x8003354, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x8003354);
    }
L_08003354:;
    /* 08003354: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 08003356: pop {r7,pc} */
    {
        u32 a = SP;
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
SpawnedBattleObject spawn_and_attach_battle_object(u32 obj_type, u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object pool used by this spawner (battle object type 3: attacks and hazards). */
enum { ATTACK_OBJECT_TYPE = 3 };

/* Spawn a type 3 battle object. */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return spawn_and_attach_battle_object(ATTACK_OBJECT_TYPE, index, x, y, z, params);
}

Next object_spawnType3(void) {
    SpawnedBattleObject out = spawn_type3(R0, R1, R2, R3, R4);
    R1 = out.list_head_or_slot_map;
    R2 = out.neighbor_or_slot_mask;
    R3 = out.z_or_pool_end;
    R5 = (u32)(uintptr_t)out.object;
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3AndLink_8003374 ── */
BattleObjectSpawn spawn_battle_object_from_record(u32 obj_type, const Rec_spawn_battle_object_ctx_stack *record);
BattleObjectLink append_battle_object(BattleObjectsLinkedListSentinel *linkField);

typedef struct {
    u32 leftover;
    BattleObjectsLinkedListSentinel *object;
} call_SpawnBattleObjectCommon_result;
/* Direct call of the spawn that names the two results used here: the value it
 * leaves for this function's caller, and the new object (0 when the pool is full). */
static inline call_SpawnBattleObjectCommon_result call_SpawnBattleObjectCommon(
    u32 obj_type, const Rec_spawn_battle_object_ctx_stack *record) {
    BattleObjectSpawn spawned = spawn_battle_object_from_record(obj_type, (Rec_spawn_battle_object_ctx_stack *)record);
    return (call_SpawnBattleObjectCommon_result){spawned.z_or_pool_end,
                                                 G(BattleObjectsLinkedListSentinel, spawned.object_address)};
}

/* Battle-object spawn helper: stores the five spawn words (object index,
 * position and parameters) in the record, spawns an object of type
 * SPAWN_OBJ_TYPE from it, and appends the new object to the battle object list
 * when the pool was not full. */
#define SPAWN_OBJ_TYPE 3u /* obj_type argument of spawn_battle_object_from_record */

static call_SpawnBattleObjectCommon_result spawn_battle_object_from_args(u32 index, u32 x, u32 y, u32 z, u32 params,
                                                                         Rec_spawn_battle_object_ctx_stack *record) {
    record->unk_00 = index;
    record->unk_04 = x;
    record->unk_08 = y;
    record->unk_0C = z;
    record->unk_10 = params;

    call_SpawnBattleObjectCommon_result spawned = call_SpawnBattleObjectCommon(SPAWN_OBJ_TYPE, record);
    if (spawned.object != 0) {
        append_battle_object(spawned.object);
    }
    return spawned;
}

/* battleObject_spawnType3AndLink_8003374: spawn a type 3 battle object and link it if non-null.
 * The new object (or 0) and the spawn's leftover value are handed back to the caller. */
Next battleObject_spawnType3AndLink_8003374(void) {
    /* register form: the argument frame is a guest-stack buffer whose address is
     * passed to the callee, so SP is moved down for the call and restored after it. */
    SP -= 0x1C;
    call_SpawnBattleObjectCommon_result spawned =
        spawn_battle_object_from_args(R0, R1, R2, R3, R4, G(Rec_spawn_battle_object_ctx_stack, SP));
    SP += 0x1C;
    R3 = spawned.leftover;
    R5 = (u32)(uintptr_t)spawned.object;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 08003390: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 08003392: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 08003394: mov r7, sp */
    r7 = SP;
    /* 08003396: stmia r7!, {r0-r4} */
    {
        u32 a = r7;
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
    {
        R0 = r0;
        R1 = r1;
        R7 = r7;
        SYNC_SNAP(R4) LR = (u32)0x80033A0 | 1u;
        CALL_LEAF(SpawnBattleObjectCommon, 0x80033A0);
        SYNC_CHECK(0x80033A0, R4);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80033A0);
    }
    /* 080033A0: tst r5, r5 */
    if ((r5 & r5) == 0) {
        goto L_080033A8;
    }
    /* 080033A2: beq loc_80033A8 */
    /* 080033A4: bl battle_objectListPushFront */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80033A8 | 1u;
        CALL_LEAF(battle_objectListPushFront, 0x80033A8);
        SYNC_CHECK(0x80033A8, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80033A8);
    }
L_080033A8:;
    /* 080033A8: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 080033AA: pop {r7,pc} */
    {
        u32 a = SP;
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
SpawnedBattleObject spawn_and_attach_battle_object(u32 obj_type, u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    T4_BATTLE_OBJECT_TYPE = 4 /* object type that selects the type 4 battle objects */
};

/* Spawn a type 4 battle object. */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return spawn_and_attach_battle_object(T4_BATTLE_OBJECT_TYPE, index, x, y, z, params);
}

/* object_spawnType4(r0 = index, r1 = x, r2 = y, r3 = z, r4 = params) -> r5 = object or 0, r0-r3, flags */
Next object_spawnType4(void) {
    SpawnedBattleObject out = spawn_type4(R0, R1, R2, R3, R4);
    R0 = out.index_or_descriptor_offset;
    R1 = out.list_head_or_slot_map;
    R2 = out.neighbor_or_slot_mask;
    R3 = out.z_or_pool_end;
    R5 = (u32)(uintptr_t)out.object;
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 080033C8: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080033CA: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 080033CC: mov r7, sp */
    r7 = SP;
    /* 080033CE: stmia r7!, {r0-r4} */
    {
        u32 a = r7;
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
    {
        R0 = r0;
        R1 = r1;
        R7 = r7;
        SYNC_SNAP(R4) LR = (u32)0x80033D8 | 1u;
        CALL_LEAF(SpawnBattleObjectCommon, 0x80033D8);
        SYNC_CHECK(0x80033D8, R4);
        r3 = R3;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80033D8);
    }
    /* 080033D8: tst r5, r5 */
    if ((r5 & r5) == 0) {
        goto L_080033E0;
    }
    /* 080033DA: beq loc_80033E0 */
    /* 080033DC: bl UpdateBattleObjectLinkedList */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80033E0 | 1u;
        CALL_LEAF(UpdateBattleObjectLinkedList, 0x80033E0);
        SYNC_CHECK(0x80033E0, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80033E0);
    }
L_080033E0:;
    /* 080033E0: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 080033E2: pop {r7,pc} */
    {
        u32 a = SP;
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
BattleObjectSpawn spawn_battle_object_from_record(u32 obj_type, const Rec_spawn_battle_object_ctx_stack *record);
/* wrapper: SpawnBattleObjectCommon calls its typed function spawn_battle_object_from_record directly and returns
 * the new object, or 0 if the pool is full (C values, no guest registers) */
static inline BattleObject *call_SpawnBattleObjectCommon_spawnBattleObjectTypeFour(
    u32 obj_type, const Rec_spawn_battle_object_ctx_stack *record) {
    return G(BattleObject,
             spawn_battle_object_from_record(obj_type, (Rec_spawn_battle_object_ctx_stack *)record).object_address);
}

void push_battle_object_front(BattleObjectsLinkedListSentinel *battleObject);
/* generated wrapper: battle_objectListPushFront calls its typed function push_battle_object_front directly (C values, no guest registers) */
static inline void call_battle_objectListPushFront(u32 battleObject) {
    push_battle_object_front(G(BattleObjectsLinkedListSentinel, battleObject));
}

#define OBJECT_TYPE_FOUR 4

/* Link a freshly spawned object at the front of the active object list, if a
 * slot was free. Returns the object unchanged. */
static BattleObject *link_spawned_battle_object(BattleObject *battleObject) {
    if (battleObject != 0) {
        call_battle_objectListPushFront((uintptr_t)battleObject);
    }
    return battleObject;
}

/* Spawn a type-4 battle object from the five-word spawn record and link it at
 * the front of the active object list. Returns the object (0 if none was free). */
BattleObject *spawn_battle_object_type_four(u32 index, u32 x, u32 y, u32 z, u32 params) {
    Rec_spawn_battle_object_ctx_stack record = {index, x, y, z, params};
    BattleObject *battleObject = call_SpawnBattleObjectCommon_spawnBattleObjectTypeFour(OBJECT_TYPE_FOUR, &record);

    return link_spawned_battle_object(battleObject);
}

/* spawnBattleObjectTypeFour(r0 = index, r1 = x, r2 = y, r3 = z, r4 = params) -> r5 = object */
Next spawnBattleObjectTypeFour(void) {
    R5 = (u32)(uintptr_t)spawn_battle_object_type_four(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── object_attachToEUnkBattleObjectLinkedList_8003400 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObjectLink append_battle_object(BattleObjectsLinkedListSentinel *linkField);
typedef struct {
    u32 object;
    u32 value;
    u32 value2;
    bool z;
    bool n;
    bool c;
    bool v;
} call_UpdateBattleObjectLinkedList_result;
/* generated wrapper: UpdateBattleObjectLinkedList calls its typed function append_battle_object directly (C values, no guest registers) */
static inline call_UpdateBattleObjectLinkedList_result
call_UpdateBattleObjectLinkedList_object_attachToEUnkBattleObjectLinkedList_8003400(
    BattleObjectsLinkedListSentinel *linkField) {
    BattleObjectLink result = append_battle_object(linkField);
    return (call_UpdateBattleObjectLinkedList_result){
        (u32)(uintptr_t)result.object,
        (u32)(uintptr_t)result.sentinel,
        (u32)(uintptr_t)result.prev,
        (u32)(u32)(uintptr_t)linkField == (u32)oBattleObject_LinkedList_Size,
        (s32)((u32)(u32)(uintptr_t)linkField - (u32)oBattleObject_LinkedList_Size) < 0,
        (u32)(u32)(uintptr_t)linkField >= (u32)oBattleObject_LinkedList_Size,
        ((((u32)(u32)(uintptr_t)linkField ^ (u32)oBattleObject_LinkedList_Size) &
          ((u32)(u32)(uintptr_t)linkField ^ ((u32)(u32)(uintptr_t)linkField - (u32)oBattleObject_LinkedList_Size))) >>
         31) != 0};
}

/* object_attachToEUnkBattleObjectLinkedList_8003400 (08003400). Inserts this object's linked-list node
 * after the head of eUnkBattleObjectLinkedList. The node sits just before the BattleObject payload. If
 * the node is already the head, or the list is empty, the original instead calls
 * UpdateBattleObjectLinkedList(object_base) and keeps its results and flags. */

#define MOST_NEGATIVE_WORD 0x80000000u /* only the sign bit set */
#define MOST_POSITIVE_WORD 0x7FFFFFFFu

/* The room the list node takes in front of an object's payload (layout as this function uses it). */
typedef struct {
    u8 pad_00[oBattleObject_LinkedList_Size];
} ListNodeSlot;

typedef struct {
    u32 a;
    u32 b;
} CompareOperands;

static CompareOperands compare_operands_for_cv(bool c, bool v) {
    CompareOperands ops;
    if (c) {
        if (v) { /* most negative - 1: no borrow, signed overflow */
            ops.a = MOST_NEGATIVE_WORD;
            ops.b = 1;
        } else { /* 1 - 0: no borrow, no overflow */
            ops.a = 1;
            ops.b = 0;
        }
    } else {
        if (v) { /* most positive - (-1): borrow, signed overflow */
            ops.a = MOST_POSITIVE_WORD;
            ops.b = -1;
        } else { /* 0 - 1: borrow, no overflow */
            ops.a = 0;
            ops.b = 1;
        }
    }
    return ops;
}

AttachOutcome attach_or_update(BattleObjectsLinkedListSentinel *object_base) {
    BattleObjectsLinkedListSentinel *node = object_base - 1;
    BattleObjectsLinkedListSentinel *head = eUnkBattleObjectLinkedList.Prev;

    /* Node is already the head, or the list is empty: refresh via the update routine. */
    if (node == head || head == NULL) {
        call_UpdateBattleObjectLinkedList_result update =
            call_UpdateBattleObjectLinkedList_object_attachToEUnkBattleObjectLinkedList_8003400(object_base);
        CompareOperands cv = compare_operands_for_cv(update.c, update.v);
        u32 nz_value = update.z ? 0 : (update.n ? MOST_NEGATIVE_WORD : 1);

        return (AttachOutcome){update.object, update.value, update.value2, cv.a, cv.b, nz_value};
    }

    /* Splice the node in between the head and its old successor. */
    BattleObjectsLinkedListSentinel *next = head->Next;

    node->Prev = head;
    head->Next = node;
    node->Next = next;
    next->Prev = node;

    /* The inserted node, the head, the old successor. */
    return (AttachOutcome){(uintptr_t)node, (uintptr_t)head, (uintptr_t)next,
                           (uintptr_t)node, (uintptr_t)head, (uintptr_t)head};
}

/* object_attachToEUnkBattleObjectLinkedList_8003400(r5 = object base) -> r0, r1, r2, flags */
Next object_attachToEUnkBattleObjectLinkedList_8003400(void) {
    AttachOutcome out = attach_or_update(G(BattleObjectsLinkedListSentinel, R5));
    R0 = out.object_or_node;
    R1 = out.value_or_list_head;
    R2 = out.mask_or_next_node;
    SET_FLAGS_CMP(out.cmp_a, out.cmp_b);
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectLinkedList ── */
/* Result of linking a battle object: the object's list node, the sentinel,
 * and the node that was last before it. */

/* Appends a battle object to the end of the battle object list, just before the
 * sentinel. linkField is the address right after the object's list node. */
BattleObjectLink append_battle_object(BattleObjectsLinkedListSentinel *linkField) {
    BattleObjectLink link;
    BattleObjectsLinkedListSentinel *last;

    /* The list node is the header immediately before linkField. The shared
     * interface passes linkField as a number, so it is converted here. */
    link.object = linkField - 1;
    link.sentinel = &eBattleObjectsLinkedListSentinel;

    /* The current last element is the sentinel's previous pointer. */
    last = link.sentinel->Prev;
    link.prev = (BattleObject *)last;

    /* Splice the object in: last <-> object <-> sentinel. */
    last->Next = link.object;
    link.object->Prev = last;
    link.object->Next = link.sentinel;
    link.sentinel->Prev = link.object;

    return link;
}

/* UpdateBattleObjectLinkedList: r5 = link field of the object to append.
 * Outputs r0 = object, r1 = sentinel, r2 = previous last element.
 * Flags are those of the original SUBS r0, r5, #Size (r5 - Size). */
Next UpdateBattleObjectLinkedList(void) {
    BattleObjectLink link = append_battle_object(G(BattleObjectsLinkedListSentinel, R5));
    R0 = (u32)(uintptr_t)link.object;
    R1 = (u32)(uintptr_t)link.sentinel;
    R2 = (u32)(uintptr_t)link.prev;
    SET_FLAGS_CMP(R5, oBattleObject_LinkedList_Size);
    RETURN_TO_CALLER();
}

/* ── battle_objectListPushFront ── */
/* Insert a battle object at the front of the battle object list, right after the
 * list head. Each object's list node (prev/next links) sits just before the
 * object itself in memory.
 * The interface shared with other files passes the object as a u32 address, so
 * finding its list node still needs one address-to-pointer conversion. That
 * conversion can only go once the parameter and its callers use a pointer type. */
void push_battle_object_front(BattleObjectsLinkedListSentinel *battleObject) {
    BattleObjectsLinkedListSentinel *node = battleObject - 1;
    BattleObjectsLinkedListSentinel *oldFirst = eBattleObjectsLinkedListStart.Next;

    /* head -> node -> old first */
    eBattleObjectsLinkedListStart.Next = node;
    node->Next = oldFirst;

    /* head <- node <- old first */
    node->Prev = &eBattleObjectsLinkedListStart;
    oldFirst->Prev = node;
}

/* battle_objectListPushFront(r5 = battle object) */
Next battle_objectListPushFront(void) {
    push_battle_object_front(G(BattleObjectsLinkedListSentinel, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeMemory ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

#define FIRST_SLOT_BIT 0x80000000u /* slot 0 is the most significant bit of the active bitfield */

enum {
    ACTIVE_LIST_TYPE_MASK = 0xF,
    SLOTS_PER_BITFIELD = 32,
    LIST_NODE_PAD_SIZE = oBattleObject_LinkedList_Size - 8 /* node bytes after the two links */
};

/* The list node directly in front of each battle object; layout as this function uses it. */
typedef struct ActiveListNode ActiveListNode;
struct ActiveListNode {
    ActiveListNode *Prev;
    ActiveListNode *Next;
    u8 pad_08[LIST_NODE_PAD_SIZE];
};

/* Clears a battle object's active flag and its bit in the per-type active
 * bitfield, then unlinks it from its object list. Returns the address of the
 * following list node, which is handed on to the sprite call. */
static u32 unlink_battle_object(BattleObject *obj) {
    u32 typeIndex;
    u32 *bitfieldPtr;
    u32 listIndex;
    u32 bitMask;
    ActiveListNode *node;
    ActiveListNode *prev;
    ActiveListNode *next;

    /* Mark the object as inactive. */
    obj->Flags = 0;

    /* Find this object type's active bitfield word. */
    typeIndex = obj->Type & ACTIVE_LIST_TYPE_MASK;
    bitfieldPtr = ActiveObjectBitfieldPointers[typeIndex];

    /* Build this object's bit (MSB-first) and clear it. A shift past the
     * word width yields zero on the GBA. */
    listIndex = obj->ListIndex;
    if (listIndex < SLOTS_PER_BITFIELD) {
        bitMask = FIRST_SLOT_BIT >> listIndex;
    } else {
        bitMask = 0;
    }
    *bitfieldPtr &= ~bitMask;

    /* Unlink the object's list node from its neighbours. */
    node = (ActiveListNode *)obj - 1;
    prev = node->Prev;
    next = node->Next;
    prev->Next = next;
    next->Prev = prev;

    return (uintptr_t)next;
}

/* Unlink a battle object and make its sprite unscalable. The following list node's address comes back when the sprite is not scaled. */
UnscalableResult release_battle_object_memory(BattleObject *obj) {
    u32 next = unlink_battle_object(obj);
    return sprite_makeUnscalable_body(((ObjectHeader *)obj), next);
}

/* object_freeMemory(r5 = battle object) -> r0-r3 and the flags, as sprite_makeUnscalable leaves them */
Next object_freeMemory(void) {
    UnscalableResult res = release_battle_object_memory(G(BattleObject, R5));
    R0 = res.value;
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}

/* ── InitializeStructsOfObjectType ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_InitializeStructsOfObjectType(u32 dst, u32 byte_count) {
    zero_fill_by_word(dst, byte_count);
}

enum { BITS_PER_WORD = 32, LOG2_BITS_PER_WORD = 5 };

/* Zero and initialize the object pool for one object type:
 * clears the active-object bitfield, clears the whole object array, then writes
 * each object's type/sprite byte and its index into the object header. */
InitStructsResult initialize_structs_of_object_type(u32 object_type) {
    const Rec_InitializeStructsOfObjectType_ObjectInitializationTable *table_entry =
        &InitializeStructsOfObjectType_ObjectInitializationTable[object_type];

    /* Clear the active-object bitfield: one bit per object, rounded up to whole words. */
    u32 bitfield_words = (table_entry->unk_0C + BITS_PER_WORD - 1) >> LOG2_BITS_PER_WORD;
    u32 bitfield_base = (uintptr_t)ActiveObjectBitfieldPointers[object_type];
    call_zero_fill_by_word_InitializeStructsOfObjectType(bitfield_base, bitfield_words * sizeof(u32));

    /* Clear the entire object array for this type. */
    u32 linked_list_base = table_entry->unk_00;
    u32 array_size = table_entry->unk_08;
    call_zero_fill_by_word_InitializeStructsOfObjectType(linked_list_base, array_size);

    BattleObject *cursor = table_entry->unk_04;
    u32 sprite_data = table_entry->unk_0A;
    u32 object_size = table_entry->unk_0B;
    s32 object_count = table_entry->unk_0C;

    /* The count is tested only after the first object is written, so one object
     * is initialized even when the count is zero. */
    s32 index = 0;
    do {
        /* Only the header bytes shared by all object types are written. */
        BattleObject *object = cursor;
        object->Type = sprite_data;
        object->ListIndex = index;
        cursor = (BattleObject *)((u8 *)cursor + object_size);
        index++;
    } while (index < object_count);

    InitStructsResult result;
    result.cursor = (uintptr_t)cursor;
    result.counter = index;
    result.sprite_data = sprite_data;
    result.object_count = object_count;
    return result;
}

Next InitializeStructsOfObjectType(void) {
    InitStructsResult result = initialize_structs_of_object_type(R0);
    RETURN_TO_CALLER();
}

/* ── InitializeOWPlayerObjectStruct ── */
InitStructsResult initialize_structs_of_object_type(u32 object_type);

/* InitializeOWPlayerObjectStruct (08003534): initialize the overworld player object's structs.
 * Returns the generic initializer's results unchanged. */
InitStructsResult init_ow_player_object_struct(void) {
    return initialize_structs_of_object_type(OVERWORLD_PLAYER_OBJECT);
}

/* InitializeOWPlayerObjectStruct: inputs lr */
Next InitializeOWPlayerObjectStruct(void) {
    InitStructsResult result = init_ow_player_object_struct();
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
#define SPAWN_LIST_END    0xFF /* type byte that terminates a spawn list */
#define SPAWN_ENTRY_SIZE  0x14
#define SPAWN_ENTRY_TYPE  0x00 /* u8: index into SpawnObjectJumptable */
#define SPAWN_ENTRY_PARAM 0x01 /* u8 */
#define SPAWN_ENTRY_ARG1  0x04
#define SPAWN_ENTRY_ARG2  0x08
#define SPAWN_ENTRY_ARG3  0x0C
#define SPAWN_ENTRY_ARG4  0x10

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
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object) {
    u32 spawned_count = 0;

    for (;;) {
        u32 type = LD8((u32)(uintptr_t)entry + SPAWN_ENTRY_TYPE);
        if (type == SPAWN_LIST_END) {
            break;
        }

        u32 spawner = SpawnObjectJumptable[type];
        object = call_spawner(spawner, entry, object);
        if (object != 0) {
            spawned_count++;
        }

        entry = (Rec_spawner_entry *)((u8 *)entry + SPAWN_ENTRY_SIZE);
    }
    return spawned_count;
}

Next SpawnObjectsFromList(void) {
    spawn_objects_from_list(G(Rec_spawner_entry, R0), R5);
    R1 = SPAWN_LIST_END;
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
    u32 object = (u32)(uintptr_t)ObjectMemoryPointers[type_slot / sizeof(*ObjectMemoryPointers)];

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
u32 free_object_types(u32 type_mask) {
    u32 type_slot = 0;

    while (type_mask != 0) {
        if (type_mask & 1) {
            free_all_objects_of_type(type_slot);
        }
        type_mask >>= 1;
        type_slot += 4;
    }
    return type_slot;
}

/* FreeAllObjectsOfSpecifiedTypes: r0 = type mask. Outputs: r1-r3 = table cursors. LR is restored to
 * the caller's return address, since the free routine calls overwrite it and the return needs it. */
Next FreeAllObjectsOfSpecifiedTypes(void) {
    u32 caller_lr = LR;
    u32 slot = free_object_types(R0);

    R1 = A_FreeObjectJumptable + slot;
    R2 = A_ObjectMemoryPointers + slot;
    R3 = A_ActiveObjectBitfieldPointers + slot;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── projectObjectToScreen_800362C ── */
/* The 240x160 screen: its centre, the clip bounds with a margin around it, and
 * the position reported for points outside those bounds. */
enum {
    SCREEN_CENTER_X = 0x78,
    SCREEN_CENTER_Y = 0x50,
    SCREEN_CLIP_MIN_X = -0x20,
    SCREEN_CLIP_MAX_X = 0xF0 + 0x20,
    SCREEN_CLIP_MIN_Y = -0x20,
    SCREEN_CLIP_MAX_Y = 0xA0 + 0x40,
    CLIP_FALLBACK_X = 0xA0,
    CLIP_FALLBACK_Y = 0x50
};

/* eCamera layout as this function uses it: only the mirror-x flag byte. */
typedef struct {
    u8 pad_00[0x4C];
    u8 MirrorX;
} CameraMirrorView;

/* Project the world position of `object` into screen space, relative to the
 * camera's next-frame scroll. When the camera's mirror flag is set the x axis
 * is mirrored. Points outside the clip bounds collapse to the fixed fallback
 * position with the visible flag cleared. */
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object) {
    ScreenProjection out;
    Camera *camera = eToolkit.CameraPtr;

    s32 x = (u32)object->unk_02 - ((s32)camera->nextX_3c >> 16);
    if (((const CameraMirrorView *)&eCamera)->MirrorX != 0) {
        x = -x;
    }
    x += SCREEN_CENTER_X; /* centre horizontally on the screen */

    s32 y = object->unk_06 - ((s32)camera->nextY_40 >> 16);
    y += SCREEN_CENTER_Y; /* centre vertically on the screen */
    s32 depth = object->unk_0A - ((s32)camera->nextZ_44 >> 16);
    y -= depth; /* height shifts with Z distance */

    if (x >= SCREEN_CLIP_MIN_X && x < SCREEN_CLIP_MAX_X && y >= SCREEN_CLIP_MIN_Y && y < SCREEN_CLIP_MAX_Y) {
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

Next projectObjectToScreen_800362C(void) {
    ScreenProjection out = project_object_to_screen(G(Rec_draw_and_refresh_hp_gauges_position, R0));
    R0 = out.x;
    R1 = out.y;
    R2 = out.visible;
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

#define VIEWPORT_X_MIN  (-0x20)
#define VIEWPORT_X_MAX  0x110
#define VIEWPORT_Y_MIN  (-0x20)
#define VIEWPORT_Y_MAX  0xE0
#define SCREEN_X_OFFSET 0x78 /* half-width of the 240-pixel GBA screen */
#define SCREEN_Y_OFFSET 0x52 /* baseline offset for floor Y */
#define DEPTH_BIAS      0x800000u
#define DRAW_Z_OFFSET   0x60

ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr) {
    Camera *camera = eToolkit.CameraPtr;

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
    res.screen_x = screen_x;
    res.screen_y = screen_y;
    res.visible = inside ? 1 : 0;
    res.depth_raw = depth_raw;
    res.depth_final = depth_raw + DRAW_Z_OFFSET;
    return res;
}

Next cameraProjectObject_8003694(void) {
    ProjectionResult p = project_object_to_screen_sub_8003694(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, R0));
    R0 = p.screen_x;
    R1 = p.screen_y;
    R2 = p.visible;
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
enum { OBJECT_TYPE_MASK = 0xF };

typedef struct {
    u8 *count_ptr;
    u32 slot_offset;
} SlotInfo;

/* Append the object to the slot list selected by its type nibble. */
static SlotInfo register_object_in_slot(BattleObject *object) {
    u8 type = object->Type;
    const Rec_object_PtrPairs_800374C *pair = &object_PtrPairs_800374C[type & OBJECT_TYPE_MASK];
    u32 *slots = (u32 *)(uintptr_t)pair->unk_00; /* pointer field unk_00 is still u32 */
    u8 *count_ptr = pair->unk_04;
    u8 count = *count_ptr;

    slots[count] = (uintptr_t)object;
    *count_ptr = count + 1;

    return (SlotInfo){count_ptr, count << 2};
}

Next object_800372A(void) {
    SlotInfo info = register_object_in_slot(G(BattleObject, R5));
    R2 = (u32)(uintptr_t)info.count_ptr;
    R3 = info.slot_offset;
    RETURN_TO_CALLER();
}

/* ── ZeroFillObjectInteractionAreas_800378C ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Size in bytes of the overworld object interaction area table. */
enum { OW_OBJECT_INTERACTION_AREAS_SIZE = 0x280 };

/* Clear the overworld object interaction area table and reset its entry count to 0. */
void zero_fill_object_interaction_areas(void) {
    zero_fill_by_word(A_eOWObjectInteractionAreas, OW_OBJECT_INTERACTION_AREAS_SIZE);
    eNumOWObjectInteractionAreas = 0;
}

/* ZeroFillObjectInteractionAreas_800378C(): no register arguments. */
Next ZeroFillObjectInteractionAreas_800378C(void) {
    zero_fill_object_interaction_areas();
    RETURN_TO_CALLER();
}

/* ── createOWObjectInteractionArea_80037ac ── */
#define MAX_OW_OBJECT_INTERACTION_AREAS 0x20

/* One half in 16.16 fixed point, added before truncating so the value rounds. */
enum { FIXED_POINT_HALF = 0x8000 };

/* Round a 16.16 fixed-point coordinate to the nearest integer. */
static u32 round_fixed_coord(u32 coord) {
    return (coord + FIXED_POINT_HALF) >> 16;
}

/* Append an overworld object interaction area. The request is dropped if the
 * list is already full. The packed words are returned either way. */
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                        u32 interactionFlagMask, u32 *interactionFlags) {
    u32 xyPacked = (round_fixed_coord(y) << 16) | round_fixed_coord(x);
    InteractionAreaPacked packed;
    packed.radiusReach = radiusAndReach << 16;
    packed.zRadiusReach = round_fixed_coord(z) | packed.radiusReach;

    u32 count = eNumOWObjectInteractionAreas;
    if ((s32)count >= MAX_OW_OBJECT_INTERACTION_AREAS) {
        return packed;
    }

    OWObjectInteractionArea *area = &eOWObjectInteractionAreas[count];
    area->xyPacked_00 = xyPacked;
    area->Z_Radius_ZReachAmount = packed.zRadiusReach;
    area->Flags = flags;
    area->InteractionFlagMask = interactionFlagMask;
    area->InteractionFlagsPtr = interactionFlags;

    eNumOWObjectInteractionAreas++;
    return packed;
}

/* createOWObjectInteractionArea_80037ac(r0 = x, r1 = y, r2 = z, r3 = radius/reach,
 *     r4 = flags, r5 = interaction flag mask, r6 = interaction flags) -> r2, r3 */
Next createOWObjectInteractionArea_80037ac(void) {
    InteractionAreaPacked packed = create_ow_object_interaction_area(R0, R1, R2, R3, R4, R5, G(u32, R6));
    R2 = packed.zRadiusReach;
    R3 = packed.radiusReach;
    RETURN_TO_CALLER();
}

/* ── checkOWObjectInteractions_80037f4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 overlap, scratch;
} call_checkOWObjectInteractionAreasOverlap_8003894_result;
AreaOverlap check_interaction_areas_overlap(OWObjectInteractionArea *areaA, OWObjectInteractionArea *areaB);
/* generated wrapper: checkOWObjectInteractionAreasOverlap_8003894 calls its typed function check_interaction_areas_overlap directly (C values, no guest registers) */
static inline call_checkOWObjectInteractionAreasOverlap_8003894_result
call_checkOWObjectInteractionAreasOverlap_8003894(OWObjectInteractionArea *r0, OWObjectInteractionArea *r1) {
    AreaOverlap result = check_interaction_areas_overlap(r0, r1);
    return (call_checkOWObjectInteractionAreasOverlap_8003894_result){result.overlap, result.scratch};
}

/* Scan all ordered pairs of OW interaction areas registered for this frame.
 * When an area's interaction mask shares bits with the other area's flags AND their
 * hitboxes overlap, OR the shared bits into each area's event-flag word, and if the
 * first area carries the snap-player flag, copy the other area's X/Y/Z to the player.
 * Clears the area count before returning.
 * Also hands back the last "other" area visited, the outer pass count and the final
 * inner index; all three are the values passed in when there is no pair to scan. */
OWPairResult scan_ow_pairs(u32 last_other_in, u32 passes_in, u32 other_index_in) {
    u32 count = eNumOWObjectInteractionAreas;
    if ((s32)count <= 1) {
        eNumOWObjectInteractionAreas = 0;
        OWPairResult untouched = {last_other_in, passes_in, other_index_in};
        return untouched;
    }

    u32 last_other = last_other_in;
    u32 passes = 0;
    u32 last_other_index = other_index_in;

    for (u32 i = 0; i < count; i++) {
        OWObjectInteractionArea *area = &eOWObjectInteractionAreas[i];

        u32 j;
        for (j = 0; j < count; j++) {
            if (i == j) {
                continue;
            }
            OWObjectInteractionArea *other = &eOWObjectInteractionAreas[j];
            last_other = (uintptr_t)other;

            /* quick reject: no shared interaction bits */
            u32 area_mask = area->InteractionFlagMask;
            u32 other_flags = other->Flags;
            if ((area_mask & other_flags) == 0) {
                continue;
            }

            /* full hitbox overlap test */
            if (call_checkOWObjectInteractionAreasOverlap_8003894(area, other).overlap == 0) {
                continue;
            }

            u32 *area_events = area->InteractionFlagsPtr;
            *area_events |= area_mask & other_flags;

            u32 area_flags = area->Flags;
            if (area_flags & OW_OBJECT_INTERACTION_AREA_FLAG_0x200000) {
                /* snap-player area: record the touched object's position */
                eOWPlayerObject.TouchedX = other->X;
                eOWPlayerObject.TouchedY = other->Y;
                eOWPlayerObject.Unk_76 = other->Z;
            }

            u32 other_mask = other->InteractionFlagMask;
            u32 *other_events = other->InteractionFlagsPtr;
            *other_events |= area_flags & other_mask;
        }

        passes = i + 1;
        last_other_index = j;
    }

    eNumOWObjectInteractionAreas = 0;
    OWPairResult scanned = {last_other, passes, last_other_index};
    return scanned;
}

/* checkOWObjectInteractions_80037f4() -> r4 r6 r7 (r5 preserved) */
Next checkOWObjectInteractions_80037f4(void) {
    OWPairResult result = scan_ow_pairs(R4, R6, R7);
    R4 = result.r4;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── checkOWObjectInteractionAreasOverlap_8003894 ── */

/* Test whether two overworld objects' interaction areas overlap.
 * In the X/Y plane this is a circle-circle test. On the Z axis, the lower
 * object reaches upward by its Z reach amount toward the higher one.
 * The exported signature passes both areas as u32 addresses, which its other
 * callers rely on, so they are converted to area pointers here. Typing the
 * parameters as OWObjectInteractionArea * requires changing those callers too. */
AreaOverlap check_interaction_areas_overlap(OWObjectInteractionArea *areaA, OWObjectInteractionArea *areaB) {
    AreaOverlap result;
    const OWObjectInteractionArea *a = areaA;
    const OWObjectInteractionArea *b = areaB;

    u32 dx = (s16)a->X - (s16)b->X;
    u32 dy = (s16)a->Y - (s16)b->Y;
    u32 distanceSquared = dx * dx + dy * dy;

    s32 radiusSum = a->Radius + b->Radius;

    if ((s32)distanceSquared >= radiusSum * radiusSum) {
        result.overlap = 0;
        result.scratch = distanceSquared;
        return result;
    }

    s32 zA = (s16)a->Z;
    s32 zB = (s16)b->Z;

    if (zA < zB) {
        /* A is lower, so A reaches toward B */
        s32 reachA = zA + a->ZReachAmount;
        result.overlap = zB <= reachA;
        result.scratch = reachA;
    } else {
        /* B is lower or level, so B reaches toward A */
        s32 reachB = zB + b->ZReachAmount;
        result.overlap = zA <= reachB;
        result.scratch = zA;
    }
    return result;
}

/* checkOWObjectInteractionAreasOverlap_8003894(r0 = area A, r1 = area B) -> r0, r2 */
Next checkOWObjectInteractionAreasOverlap_8003894(void) {
    AreaOverlap result =
        check_interaction_areas_overlap(G(OWObjectInteractionArea, R0), G(OWObjectInteractionArea, R1));
    R0 = result.overlap;
    R2 = result.scratch;
    RETURN_TO_CALLER();
}

/* ── Clear_eStruct2000780 ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Zero the 0x48-byte scenario effect state block (eScenarioEffectState2000780),
 * resetting every scenario effect field to its default. */
void clear_scenario_effect_state_Clear_eStruct2000780(void) {
    zero_fill_by_word(A_eScenarioEffectState2000780, ZERO_FILL_SCENARIO_EFFECT_STATE);
}

/* Clear_eStruct2000780(lr) -> r4 r5 r7 (unchanged from entry) */
Next Clear_eStruct2000780(void) {
    clear_scenario_effect_state_Clear_eStruct2000780();
    RETURN_TO_CALLER();
}

/* ── initScenarioEffect_8003914 ── */
void zero_fill_by_word(u32 dest, u32 size);

/* layout as this function uses it; the whole block is zeroed when an effect starts */
typedef struct {
    u8 Active;
    u8 EffectId;
    u8 unk_02;
    u8 unk_03;
    u32 unk_04;
    u8 pad_08[0x40];
} ScenarioEffectState;

/* Reset the scenario effect state and start the effect `effect_id`, loading its
 * initial values from the effect table. Returns the byte offset of the effect's
 * table entry. */
u32 init_scenario_effect(u32 effect_id) {
    ScenarioEffectState *state = (ScenarioEffectState *)eScenarioEffectState2000780;
    /* the table's entries have the layout of this record */
    const Rec_init_scenario_effect_entry *entries = (const Rec_init_scenario_effect_entry *)jt_80038E8;
    u32 table_index;
    const Rec_init_scenario_effect_entry *entry;

    zero_fill_by_word(A_eScenarioEffectState2000780, sizeof(ScenarioEffectState));
    state->EffectId = effect_id;

    table_index = state->EffectId;
    entry = &entries[table_index];

    state->unk_04 = entry->unk_08;
    state->unk_02 = entry->unk_0C;

    state->Active = 1;
    state->unk_03 = 1;

    return table_index * sizeof(Rec_init_scenario_effect_entry);
}

Next initScenarioEffect_8003914(void) {
    init_scenario_effect(R0);
    R1 = sizeof(Rec_init_scenario_effect_entry);
    RETURN_TO_CALLER();
}

/* ── endScenarioEffectMaybe_8003940 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
    bool c, v;
} call_ZeroFillByWord_result_endScenarioEffectMaybe_8003940;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_endScenarioEffectMaybe_8003940
call_ZeroFillByWord_endScenarioEffectMaybe_8003940(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_endScenarioEffectMaybe_8003940){R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* endScenarioEffectMaybe_8003940: 08003940-08003962 THUMB, bn6f asm00_1.s:1496 */

#define SCENARIO_EFFECT_ENTRY_SIZE   0x10 /* bytes per jump-table entry */
#define SCENARIO_EFFECT_ENTRY_END_FN 4    /* offset of the custom end-function pointer */
#define SCENARIO_EFFECT_STATE_SIZE   0x48 /* bytes of scenario-effect state to clear */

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

    if (custom_end != 0) {
        call_custom_end_function(custom_end);
    }

    call_ZeroFillByWord_endScenarioEffectMaybe_8003940(A_eScenarioEffectState2000780, SCENARIO_EFFECT_STATE_SIZE);
}

/* Thin adapter for the original entry point. */
Next endScenarioEffectMaybe_8003940(void) {
    end_scenario_effect();
    RETURN_TO_CALLER();
}

/* ── scenario_initEffectState_8003962 ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Scenario effect state block; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 KeepContents; /* 0x02: while clear, the block is zero-filled */
    u8 Active;       /* 0x03 */
    u8 pad_04[0x44];
} ScenarioEffectState_scenario_initEffectState_8003962;

/* Carry and overflow as they stand after initializing the block. */

/* Clear the effect state block unless its contents are to be kept, then mark it active.
 * A zero fill leaves carry and overflow clear; otherwise they stay as passed in. */
EffectInitFlags init_effect_state_with_flags(bool carry, bool overflow) {
    ScenarioEffectState_scenario_initEffectState_8003962 *state =
        (ScenarioEffectState_scenario_initEffectState_8003962 *)eScenarioEffectState2000780;
    EffectInitFlags flags = {carry, overflow};

    if (!state->KeepContents) {
        zero_fill_by_word(A_eScenarioEffectState2000780, sizeof(ScenarioEffectState_scenario_initEffectState_8003962));
        flags.carry = false;
        flags.overflow = false;
    }

    state->Active = 1;
    return flags;
}

/* scenario_initEffectState_8003962: initialize the scenario effect state block. */
void init_effect_state(void) {
    init_effect_state_with_flags(false, false);
}

/* scenario_initEffectState_8003962(lr = return address) -> c, v */
Next scenario_initEffectState_8003962(void) {
    EffectInitFlags r = init_effect_state_with_flags(CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── sub_800397ASetScenarioEffectStateByte3_800397A ── */
/*
 * sub_800397ASetScenarioEffectStateByte3_800397A: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800397A-08003984
 * THUMB, bn6f asm00_1.s:1554). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800397A_typed) */
static Next L_sub_800397ASetScenarioEffectStateByte3_800397A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0800397A: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800397A_typed(void) {
    u32 return_address = LR;
    run(L_sub_800397ASetScenarioEffectStateByte3_800397A);
    LR = return_address;
}

/*
 * sub_800397ASetScenarioEffectStateByte3_800397A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800397ASetScenarioEffectStateByte3_800397A(void) {
    sub_800397A_typed();
    return DONE;
}

/* ── pet_setEffectStateFlagIfActive_8003984 ── */
enum { SCENARIO_EFFECT_STATE_HIGH_BIT = 0x80 };

/* Set the top bit only when a scenario effect is active. */
u32 set_effect_bit_if_active(u32 caller_value) {
    u8 *state = eScenarioEffectState2000780;

    if (*state == 0) {
        return caller_value;
    }

    *state |= SCENARIO_EFFECT_STATE_HIGH_BIT;
    return SCENARIO_EFFECT_STATE_HIGH_BIT;
}

Next pet_setEffectStateFlagIfActive_8003984(void) {
    set_effect_bit_if_active(R1);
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
void dispatch_scenario_effect_scenario_runEffectStateJumptable_80039AA(u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9,
                                                                       u32 r10, u32 r11, u32 r12) {
    (void)r2;
    (void)r3;
    (void)r4;
    (void)r6;
    (void)r8;
    (void)r9;
    (void)r10;
    (void)r11;
    (void)r12;
    u32 status = eScenarioEffectState2000780[0];
    if (status == 0 || (status & 0x80)) {
        return;
    }
    u32 sub = eScenarioEffectState2000780[1];
    const Rec_jt_80038E8 *entry = &jt_80038E8[sub];
    u32 handler = entry->unk_00;
    call_effect_handler(handler, A_eScenarioEffectState2000780, (uintptr_t)entry);
}

/* scenario_runEffectStateJumptable_80039AA: scenario-effect dispatcher.
 * Outputs: r2-r12. Preserved: r4-r7. Clobbers: nz c v r0 r1 lr. */
Next scenario_runEffectStateJumptable_80039AA(void) {
    u32 lr_save = LR;
    dispatch_scenario_effect_scenario_runEffectStateJumptable_80039AA(R2, R3, R4, R6, R8, R9, R10, R11, R12);
    LR = lr_save;
    RETURN_TO_CALLER();
}

/* ── Is_eScenarioEffectState2000780_Initialized ── */
/* First byte of the scenario effect state: nonzero once the effect has been initialized. */
u32 scenario_effect_initialized_flag(void) {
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
u32 scenario_effect_initialized_flag(void);

/* True (1) if the scenario effect state is initialized and its ID byte equals id. */
u32 scenario_effect_state_id_is(u32 id) {
    if (scenario_effect_initialized_flag() == 0) { /* no effect state active */
        return 0;
    }

    /* byte 1 of eScenarioEffectState2000780 is the effect's ID */
    return byte_2000781 == id;
}

/* e_scenarioEffectStateIdIs(r0 = effect ID) -> Z clear if that effect state is active
 * (r1 is left holding the effect state's address, as the initialized check sets it) */
Next e_scenarioEffectStateIdIs(void) {
    R0 = scenario_effect_state_id_is(R0);
    R1 = A_eScenarioEffectState2000780;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_ClearEStruct2001010_8003A58 ── */
/* Size of the battle work area eStruct2001010, in bytes. */
enum { ESTRUCT2001010_SIZE_BYTES = 0x48 };

void zero_fill_by_word(u32 dest, u32 size);

/* Clear the battle work area eStruct2001010 by zero-filling it word by word. */
void clear_battle_estruct2001010(void) {
    zero_fill_by_word(A_eStruct2001010, ESTRUCT2001010_SIZE_BYTES);
}

/* battle_ClearEStruct2001010_8003A58(lr) -> (r4, r5, r7 unchanged) */
Next battle_ClearEStruct2001010_8003A58(void) {
    clear_battle_estruct2001010();
    RETURN_TO_CALLER();
}

/* ── initMinigameEffect_8003a64 ── */
/* initMinigameEffect_8003a64: clears the effect state block, stores the effect index (low byte of the
 * argument), and copies two fields of that effect's 16-byte table entry into it. */
void zero_fill_by_word(u32 dest, u32 size);

enum {
    EFFECT_BLOCK_SIZE = 0x48, /* bytes cleared at the start of an effect */
    EFFECT_ACTIVE = 1
};

MinigameEffectResult init_minigame_effect(u32 effect_arg) {
    u8 effect_index = effect_arg;
    /* the effect table, viewed as its 16-byte entries */
    const Rec_init_minigame_effect_table_entry *effect_table =
        (const Rec_init_minigame_effect_table_entry *)off_80039F8;
    u32 table_offset;

    zero_fill_by_word(A_eStruct2001010, EFFECT_BLOCK_SIZE);

    eStruct2001010.Unk_01 = effect_index;

    /* the index is read back from the effect block */
    effect_index = eStruct2001010.Unk_01;
    table_offset = effect_index * sizeof(Rec_init_minigame_effect_table_entry);
    eStruct2001010.Unk_04 = effect_table[effect_index].unk_08;
    eStruct2001010.Unk_02 = effect_table[effect_index].unk_0C;
    eStruct2001010.Unk_00 = EFFECT_ACTIVE;
    eStruct2001010.Unk_03 = EFFECT_ACTIVE;

    /* the active flag, the entry size, and the two operands of the table address sum */
    return (MinigameEffectResult){EFFECT_ACTIVE, sizeof(Rec_init_minigame_effect_table_entry), A_off_80039F8,
                                  table_offset};
}

Next initMinigameEffect_8003a64(void) {
    MinigameEffectResult res = init_minigame_effect(R0);
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── endMinigameEffectMaybe_8003a90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_ZeroFillByWord_result_endMinigameEffectMaybe_8003a90;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_endMinigameEffectMaybe_8003a90
call_ZeroFillByWord_endMinigameEffectMaybe_8003a90(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_endMinigameEffectMaybe_8003a90){R1, R2, R3};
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void end_minigame_effect(u32 entry_r2, u32 entry_r3, u32 entry_r4, u32 entry_r6, u32 entry_r8, u32 entry_r9,
                         u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R3 = entry_r3;
    R4 = entry_r4;
    R6 = entry_r6;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    u32 slot = eStruct2001010.Unk_01;
    const Rec_off_80039F8 *table_entry = &off_80039F8[slot];
    u32 end_handler = table_entry->unk_04;
    Struct2001010 *clear_base = &eStruct2001010;

    if (end_handler != 0) {
        clear_base = call_custom_end_handler(end_handler, A_eStruct2001010, (uintptr_t)table_entry);
    }

    call_ZeroFillByWord_endMinigameEffectMaybe_8003a90((uintptr_t)clear_base, 0x48);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* endMinigameEffectMaybe_8003a90: 08003A90-08003AB2 THUMB, bn6f asm00_1.s:1695
 * The original's push/pop of r4-r7 is not reproduced; the helper restores those registers. */
Next endMinigameEffectMaybe_8003a90(void) {
    end_minigame_effect(R2, R3, R4, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── zeroFill_8003AB2 ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Size in bytes of the work area at eStruct2001010. */
#define STRUCT_2001010_SIZE 0x48

/* Carry and overflow flags as they stand after the initialization. */

/* Clear the eStruct2001010 work area, unless its byte Unk_02 is already nonzero,
 * then set its byte Unk_03.
 * The fill leaves carry and overflow clear; if the clear is skipped they stay as passed in. */
InitStruct2001010Flags init_work_area(bool carry, bool overflow) {
    InitStruct2001010Flags flags = {carry, overflow};

    if (eStruct2001010.Unk_02 == 0) {
        zero_fill_by_word(A_eStruct2001010, STRUCT_2001010_SIZE);
        flags.carry = false;
        flags.overflow = false;
    }

    eStruct2001010.Unk_03 = 1;
    return flags;
}

/* Initialize the eStruct2001010 work area, for callers that do not use the flags. */
void init_struct_2001010(void) {
    init_work_area(false, false);
}

/* zeroFill_8003AB2() -> c, v */
Next zeroFill_8003AB2(void) {
    InitStruct2001010Flags r = init_work_area(CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08003ACA: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
u32 set_flag2001010_bit7(u32 current_value) {
    u8 flags = eStruct2001010.Unk_00;
    if (flags == 0) {
        return current_value;
    }
    eStruct2001010.Unk_00 = flags | FLAG2001010_BIT7;
    return FLAG2001010_BIT7;
}

/* The original's pop restores the caller's fifth register, so the adapter does not write it. */
Next e_setFlag2001010Bit7(void) {
    set_flag2001010_bit7(R1);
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
    if (state == 0 || (state & 0x80) != 0) {
        return;
    }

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
u32 read_eStruct2001010_init_flag(void) {
    return eStruct2001010.Unk_00;
}

Next Is_eStruct2001010_Initialized(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08003B24: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8003B2E | 1u;
        CALL_LEAF(Is_eStruct2001010_Initialized, 0x8003B2E);
        SYNC_CHECK(0x8003B2E, R4, R5, R6, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8003B2E);
    }
    /* 08003B2E: beq loc_8003B3A */
    if (COND_EQ) {
        goto L_08003B3A;
    }
    /* 08003B30: ldr r0, off_8003B40 // =eStruct2001010 */
    r0 = A_eStruct2001010;
    /* 08003B32: ldrb r0, [r0,#0x1] // (byte_2001011 - 0x2001010) */
    r0 = LD8(r0 + (A_byte_2001011 - 0x2001010));
    /* 08003B34: cmp r0, r7 */
    if (r0 != r7) {
        goto L_08003B3A;
    }
    /* 08003B36: bne loc_8003B3A */
    /* 08003B38: mov r4, #1 */
    r4 = 1;
L_08003B3A:;
    /* 08003B3A: mov r0, r4 */
    r0 = r4;
    /* 08003B3C: tst r0, r0 */
    /* 08003B3E: pop {r4-r7,pc} */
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
#define OW_PLAYER_OBJECT_INUSE   9           /* header flags of a freshly spawned object */
#define OW_PLAYER_FIRST_SLOT_BIT 0x80000000u /* bit of slot 0 in the active-object bitfield */

/* Words of an overworld player object after its header bytes; layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 Param;
    u32 State;
} OWPlayerSpawnRecord;

/* Claim the first free overworld player object slot and initialize it with its
 * type, parameter word and position. Slot n is marked by bit (31 - n) of the
 * active-object bitfield. Returns NULL if the pool is full. */
OWPlayerObject *spawn_ow_player_object(u32 type, u32 x, u32 y, u32 z, u32 param, bool overflow_in) {
    u32 active = eActiveOWPlayerObjectBitfield;
    u32 slot_bit = OW_PLAYER_FIRST_SLOT_BIT;
    OWPlayerObject *object = &eOWPlayerObject;

    while (active & slot_bit) {
        slot_bit >>= 1;
        object++;
        if (object >= &eOWPlayerObjectEnd) {
            return NULL;
        }
    }

    eActiveOWPlayerObjectBitfield = active | slot_bit;

    object->Flags = OW_PLAYER_OBJECT_INUSE;
    object->Index = type;
    object->X = x;
    object->Y = y;
    object->Z = z;

    OWPlayerSpawnRecord *record = (OWPlayerSpawnRecord *)object;
    record->Param = param;
    record->State = 0; /* reset the object's state */

    return object;
}

Next SpawnOWPlayerObject(void) {
    OWPlayerObject *spawn = spawn_ow_player_object(R0, R1, R2, R3, R4, OVERFLOW_FLAG() != 0);
    R5 = (u32)(uintptr_t)spawn;
    RETURN_TO_CALLER();
}

/* ── FreeOWPlayerObject ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

#define FIRST_SLOT_BIT_FreeOWPlayerObject 0x80000000u /* bit of slot 0 in the active-object bitmask */

enum {
    SLOT_BIT_COUNT = 32 /* slots from this index on have no bit in the bitmask */
};

/* Release an overworld player object: free its slot in the active-object
 * bitmask, clear its header flags and make its sprite unscalable.
 * `object` is the address of the object's header. Returns what making the
 * sprite unscalable leaves behind. */
static UnscalableResult release_ow_player_object(ObjectHeader *object) {
    /* NOT LEVEL 1: the exported free_ow_player_object takes the header's address
     * as a number. This cast can only go once that prototype and its callers
     * take ObjectHeader *. */
    ObjectHeader *header = object;

    /* Slot N owns bit (31 - N); an index past the bitmask clears no bit. */
    u8 list_index = header->ListIndex;
    u32 slot_bit = list_index < SLOT_BIT_COUNT ? FIRST_SLOT_BIT_FreeOWPlayerObject >> list_index : 0;
    u32 active_objects = eActiveOWPlayerObjectBitfield & ~slot_bit;

    eActiveOWPlayerObjectBitfield = active_objects;
    header->Flags = 0;

    /* The new bitmask is the value the sprite routine can pass through. */
    return sprite_makeUnscalable_body(header, active_objects);
}

void free_ow_player_object(ObjectHeader *object) {
    release_ow_player_object(object);
}

/* FreeOWPlayerObject(r5 = player object header) */
Next FreeOWPlayerObject(void) {
    UnscalableResult res = release_ow_player_object(G(ObjectHeader, R5));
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void try_update_ow_players(u32 entryR8, u32 entryR12, u32 entry_r9, u32 entry_r11) {
    u32 kept_r8 = R8, kept_r9 = R9;
    /* the guest calls below take these registers from here */
    R8 = entryR8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entryR12;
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
            GameState *gameState = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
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
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    R8 = savedR8;
    R9 = savedR9;
    R12 = savedR12;
    R8 = kept_r8;
    R9 = kept_r9;
}

/* TryUpdateEachOWPlayerObject_8003BA2(r8, r9, r10 = toolkit, r11, r12) -> ()
 * Returns with R8/R9/R12 restored to entry, R4-R7 preserved, R0/R1/R3/LR clobbered,
 * R2/R10/R11 passed through from callees. */
Next TryUpdateEachOWPlayerObject_8003BA2(void) {
    try_update_ow_players(R8, R12, R9, R11);
    RETURN_TO_CALLER();
}

/* ── owMapObject_renderAll_8003BF4 ── */
/* Overworld object layout (offsets as in the original asm). */
#define OWOBJ_STRIDE    0xC8 /* bytes per entry in the overworld object list        */
#define OWOBJ_POSITION  0x1C /* world position, input to the sprite projection      */
#define OWOBJ_SPRITE    0x90 /* sprite/OAM state that follows each object           */
#define OWOBJ_QUEUE_CNT 0x24 /* +0x24 into the sprite state: queued OAM piece count */

#define OW_FLAG_ACTIVE  0x01 /* object is taking part (bit 0 of the flag byte)      */
#define OW_FLAG_VISIBLE 0x02 /* OBJECT_FLAG_VISIBLE in the disassembly's enum       */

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

    for (u32 i = 0; i < 1; i++, object += OWOBJ_STRIDE) { /* count hard-coded to 1 */
        u8 flags = LD8(object);

        if (flags & OW_FLAG_VISIBLE) {
            sprite_project_and_cull(object + OWOBJ_POSITION, G(OWPlayerObject, object));
            sprite_ensure_gfx_resident(0, G(OWPlayerObject, object));
            sprite_queue_frame_pieces(2, 0x60, object + OWOBJ_SPRITE); /* original's draw arguments */
        } else {
            /* Hidden: drop anything still queued for this object. */
            ST32(object + OWOBJ_SPRITE + OWOBJ_QUEUE_CNT, 0);

            if (flags & OW_FLAG_ACTIVE) {
                sprite_project_and_cull(object + OWOBJ_POSITION, G(OWPlayerObject, object));
            }
        }
    }

    /* object now points just past the walked list, as the original's r5 does here. */
    call_commit_sprite_queue(0, object);
}

/* owMapObject_renderAll_8003BF4(): no results in registers. r4-r7 and r8/r9/r12 are returned exactly as
 * the caller left them (the original pushes and pops them); save them here because the
 * guest calls above pass hidden arguments through r5 and may clobber the set. */
Next owMapObject_renderAll_8003BF4(void) {
    u32 keep_r4 = R4, keep_r5 = R5, keep_r6 = R6, keep_r7 = R7, keep_r8 = R8, keep_r9 = R9, keep_r12 = R12;
    update_overworld_player_sprites();
    R4 = keep_r4, R5 = keep_r5, R6 = keep_r6, R7 = keep_r7, R8 = keep_r8, R9 = keep_r9, R12 = keep_r12;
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

/* ── ow_playerObjectClearWordB4_8003C7A ── */
/*
 * ow_playerObjectClearWordB4_8003C7A: Proposed name: ow_playerObject_clearSlotField_8003C7A. Clears a word field at offset 0xB4 in the
 * overworld player object slot array.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08003C7A-08003E18 THUMB, bn6f asm00_1.s:2086). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8003C7A_typed) */
static Next L_ow_playerObjectClearWordB4_8003C7A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    if ((s32)r0 < (s32)1) {
        goto L_08003C7E;
    }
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
    run(L_ow_playerObjectClearWordB4_8003C7A);
    LR = return_address;
}

/*
 * ow_playerObjectClearWordB4_8003C7A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_playerObjectClearWordB4_8003C7A(void) {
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
            call_project_and_cull((uintptr_t)object + 0x34, (uintptr_t)object); /* 0x34: transform */
            call_ensure_gfx_resident((uintptr_t)object);
            call_queue_frame_pieces((uintptr_t)object + 0x90); /* 0x90: piece list */
        } else {
            /* not drawn: clear the queued piece count (piece list + 0x24).
               No oBattleObject_ name for this offset was in the supplied list,
               so it stays a named address; replace with the field name if one exists. */
            u32 *piece_count_addr = G(u32, object + 0x90 + 0x24);
            *piece_count_addr = 0;
            /* if bit 0 still set, keep its transform projected/culled */
            if (status_flags & 1) {
                call_project_and_cull((uintptr_t)object + 0x34, (uintptr_t)object);
            }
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

    R4 = keep_4;
    R5 = keep_5;
    R6 = keep_6;
    R7 = keep_7;
    R8 = keep_8;
    R9 = keep_9;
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
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_scene_perFrame_paletteGroupRecordInit_8003E98(
    u32 slot) {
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
#define OBJ_FLAG_VISIBLE  0x02 /* fully drawn: project, load gfx, queue frame pieces */
#define OBJ_FLAG_PROJECT  0x01 /* hidden but still projected/culled */
#define OBJ_SPRITE_OFFSET 0x34 /* projection data inside the object */
#define OBJ_FRAME_OFFSET  0x90 /* frame/piece data inside the object */
#define FRAME_PIECE_PTR   0x24 /* cleared when the object is not drawn */

/* Save/restore of the registers the original's epilogue restores (r4-r9, r12). */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} SavedRegs;

static SavedRegs save_regs(void) {
    /* register form: snapshot of the callee-saved registers the original restores on exit */
    SavedRegs s = {R4, R5, R6, R7, R8, R9, R12};
    return s;
}

static void restore_regs(SavedRegs s) {
    /* register form: the original pops these back, undoing whatever the callees left there */
    R4 = s.r4;
    R5 = s.r5;
    R6 = s.r6;
    R7 = s.r7;
    R8 = s.r8;
    R9 = s.r9;
    R12 = s.r12;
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
            r3 = draw_visible_object((uintptr_t)obj, flags);
        } else {
            /* not drawn this frame: drop its queued frame pieces */
            obj->unk_B4 = 0;
            r3 = 1;
            if (flags & OBJ_FLAG_PROJECT) {
                r3 = project_and_cull((uintptr_t)obj, flags, 1);
            }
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
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finalizeBattleSpriteGroupQueue_8004298(
    u32 slot) {
    record_palette_count(slot);
}

/* Byte slot of the battle sprite group's palette count in the per-group counter array. */
enum { BATTLE_GROUP_PALETTE_COUNT_SLOT = 3 };

/* Queues the battle sprite group's palette count into its slot and finishes the queue. */
void finalize_battle_sprite_group_queue(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finalizeBattleSpriteGroupQueue_8004298(
        BATTLE_GROUP_PALETTE_COUNT_SLOT);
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
/* One battle-object slot, 0xD8 bytes; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xB4];
    u32 unk_B4;
    u8 pad_B8[0x20];
} BattleObjectSlot;

enum { BATTLE_OBJECT_SLOT_COUNT = 0x20 };

/* Clear the 0xB4 word of the battle-object slots from index `index` up to the last one,
 * `slot` pointing at the first of them. Always clears at least one slot. */
static void clear_battle_object_field(u32 index, BattleObjectSlot *slot) {
    do {
        slot->unk_B4 = 0;
        slot++;
        index++;
    } while ((s32)index < BATTLE_OBJECT_SLOT_COUNT);
}

/* sub_80042A6(r0 = first slot index, r3 = first slot) -> no outputs */
Next sub_80042A6(void) {
    clear_battle_object_field(R0, G(BattleObjectSlot, R3));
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
#define BATTLE_SPRITE_COUNT byte_2036830
#define BATTLE_SPRITE_LIST  byte_203F750

/* Bits of the sprite's first byte */
#define SPRITE_FLAG_PROJECT 0x01 /* only project/cull the sprite */
#define SPRITE_FLAG_DRAW    0x02 /* project, load gfx and queue the frame pieces */

#define SPRITE_FRAME_OFFSET      0x80 /* frame-piece block inside the sprite */
#define SPRITE_POSITION_OFFSET   0x34 /* projection data inside the sprite */
#define FRAME_PIECE_COUNT_OFFSET 0x24 /* within the frame-piece block */

/* register form: sprite_projectAndCull is reached through a code address (bx r1) and reads
 * r5 = sprite; r4-r9 and r12 are restored as the original's push/pop restores them. */
static void project_and_cull_battle_updateSprites_8004510(u32 sprite) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s8 = R8, s9 = R9, s12 = R12;
    R0 = sprite + SPRITE_POSITION_OFFSET;
    R5 = sprite;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    R8 = s8;
    R9 = s9;
    R12 = s12;
}

/* register form: sprite_ensureGfxResident is reached through a code address (bx r1) and
 * reads r5 = sprite; r4-r9 and r12 are restored as the original's push/pop does. */
static void ensure_gfx_resident(u32 sprite) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s8 = R8, s9 = R9, s12 = R12;
    R0 = 4;
    R5 = sprite;
    GUEST_CALL_ADDR(A_sprite_ensureGfxResident + 1);
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    R8 = s8;
    R9 = s9;
    R12 = s12;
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
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    R8 = s8;
    R9 = s9;
    R12 = s12;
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

    if (last_was_skipped) {
        leave_r3(SPRITE_FLAG_PROJECT);
    }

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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    if ((s32)r0 < (s32)0x20) {
        goto L_0800459E;
    }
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
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_SpawnOverworldNPCObject(u32 address, u32 byte_count) {
    zero_fill_by_word(address, byte_count);
}

#define FIRST_SLOT_BIT_SpawnOverworldNPCObject 0x80000000u /* slot 0 owns the top bit of the active bitfield */

enum {
    NPC_CLEAR_BYTES = 0x9C /* bytes wiped from the movement word onward */
};

/* Claim the first free slot in the overworld NPC table (one bit per object in
 * eActiveOverworldNPCObjectsBitfield, scanned from slot 0 = top bit), clear the
 * object's state and fill in its placement: index, x, y, z and the movement
 * word (speed/timer bytes). Returns the claimed object's address, or 0 when
 * every slot is already in use. */
OverworldNPCObject *spawn_overworld_npc(u32 index, u32 x, u32 y, u32 z, u32 movement) {
    u32 active = eActiveOverworldNPCObjectsBitfield;
    u32 slotBit = FIRST_SLOT_BIT_SpawnOverworldNPCObject;
    OverworldNPCObject *npc = &eOverworldNPCObject0;

    while (active & slotBit) { /* skip objects that are spawned */
        slotBit >>= 1;
        npc++;
        if (npc >= byte_2006530) { /* walked past the table: it is full */
            return NULL;
        }
    }

    eActiveOverworldNPCObjectsBitfield = active | slotBit;

    /* wipe everything from the movement byte to the end of the object,
     * then fill in the header and the placement fields */
    call_zero_fill_by_word_SpawnOverworldNPCObject((uintptr_t)&npc->MovementSpeed_MovementTimer_Undetected_06_Unk_07,
                                                   NPC_CLEAR_BYTES);
    npc->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_STOP_SPRITE_UPDATE;
    npc->Index = index;
    /* each coordinate is stored as a whole word */
    *(u32 *)&npc->X = x;
    *(u32 *)&npc->Y = y;
    *(u32 *)&npc->Z = z;
    npc->MovementSpeed_MovementTimer_Undetected_06_Unk_07 = movement;
    return npc;
}

/* SpawnOverworldNPCObject(r0 = index, r1 = x, r2 = y, r3 = z, r4 = movement)
 * -> r5 = new object (0 if the table is full); r0-r4 come back unchanged. */
Next SpawnOverworldNPCObject(void) {
    u32 index = R0, x = R1, y = R2, z = R3, movement = R4;
    R5 = (u32)(uintptr_t)spawn_overworld_npc(index, x, y, z, movement);
    R0 = index, R1 = x, R2 = y, R3 = z; /* r0-r3 die in ZeroFillByWord, r4 survives it */
    RETURN_TO_CALLER();
}

/* ── FreeOverworldNPCObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
/* generated wrapper: sprite_makeUnscalable calls its typed function sprite_makeUnscalable_body directly (C values, no guest registers) */
static inline void call_sprite_makeUnscalable_FreeOverworldNPCObject(ObjectHeader *object) {
    sprite_makeUnscalable_body(object, 0);
}

/* Clears this object's bit in the active-NPC bitfield, marks the object slot free,
 * then makes its sprite unscalable. The bit is 0x80000000 >> list index; indices of 32 or more clear it. */
void free_overworld_npc_object_FreeOverworldNPCObject(OverworldNPCObject *object) {
    u32 list_index = LD8((u32)(uintptr_t)object + oObjectHeader_ListIndex);
    u32 slot_bit = 0;
    if (list_index < 32) {
        slot_bit = 0x80000000u >> list_index;
    }

    u32 active_bits = LD32(A_eActiveOverworldNPCObjectsBitfield) & ~slot_bit;
    ST32(A_eActiveOverworldNPCObjectsBitfield, active_bits);
    ST8((u32)(uintptr_t)object + oObjectHeader_Flags, 0);

    /* register form: sprite_makeUnscalable reads the updated bitfield from r2 on entry,
     * and no wrapper parameter carries it, so r2 is set before the call. */
    R2 = active_bits;
    call_sprite_makeUnscalable_FreeOverworldNPCObject((ObjectHeader *)object);
}

/* FreeOverworldNPCObject: r5 = object. The original pops the saved lr at the end,
 * so the caller's return address is restored after the call clobbers LR. */
Next FreeOverworldNPCObject(void) {
    u32 return_address = LR;
    free_overworld_npc_object_FreeOverworldNPCObject(G(OverworldNPCObject, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOverworldNPCObject_800461E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
    bool z, n, v;
} call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E
call_TestEventFlagFromImmediate_TryUpdateEachOverworldNPCObject_800461E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E){
        R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_overworld_npcs(u32 entry_r2) {
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    if (!call_TestEventFlagFromImmediate_TryUpdateEachOverworldNPCObject_800461E(EVENT_NPC_OBJECTS_DISABLED >> 8,
                                                                                 EVENT_NPC_OBJECTS_DISABLED & 0xFF)
             .z) {
        return;
    }

    for (u32 npc = A_eOverworldNPCObjects; npc < A_byte_2006530; npc += oOverworldNPCObject_Size) {
        u32 flags = LD8(npc + oObjectHeader_Flags);
        if (!(flags & OBJECT_FLAG_ACTIVE)) {
            continue;
        }

        u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
        if (LD8(game_state + oGameState_BattlePaused) && !(flags & OBJECT_FLAG_PAUSE_UPDATE)) {
            continue;
        }

        /* the byte after the flags is the object's index into the handler table */
        u32 table_offset = LD8(npc + 1) << 2;
        u32 handler = LD32(A_off_80045BC + table_offset);
        run_npc_handler(handler, table_offset, npc, game_state);
    }
}

Next TryUpdateEachOverworldNPCObject_800461E(void) {
    update_overworld_npcs(R2);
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
    NPC_DRAW_SLOTS = 0x10,      /* overworld NPC objects in the pool */
    NPC_DRAW_ACTIVE = 0x01,     /* object flag: slot is in use */
    NPC_DRAW_VISIBLE = 0x02,    /* object flag: sprite is shown */
    NPC_DRAW_POSITION = 0x24,   /* object offset of the position to project */
    NPC_DRAW_PIECE_MASK = 0x24, /* sprite offset of the on-screen piece mask */
    NPC_DRAW_GFX_GROUP = 2,     /* NPC graphics / palette group */
    NPC_DRAW_LAYER = 2,         /* sprite layer the NPCs are queued on */
    NPC_DRAW_LIST_BIAS = 0x60
};

/* Call a sprite routine through its code address, with the object or sprite in r5.
 * The caller's saved registers are kept across the call. */
static void call_npc_sprite_routine(
    u32 address, u32 r0, u32 r1,
    u32 object) { /* register form: calls through a guest code address (noted by the tool) */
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
    call_npc_sprite_routine(A_sprite_projectAndCull + 1, npc + NPC_DRAW_POSITION, A_sprite_projectAndCull + 1, npc);
}

/* Draw the overworld NPCs. A visible NPC is projected, has its graphics made
 * resident and has its frame's pieces queued. An invisible one has its piece
 * mask cleared, but is still projected if its slot is active. */
void draw_npc_sprites(void) {
    u32 npc = A_eOverworldNPCObjects;

    for (s32 slot = 0; slot < NPC_DRAW_SLOTS; slot++, npc += oOverworldNPCObject_Size) {
        u32 flags = LD8(npc);
        u32 sprite = npc + oOverworldNPCObject_SizeBeforeObjectSprite;

        if (flags & NPC_DRAW_VISIBLE) {
            project_npc(npc);
            call_npc_sprite_routine(A_sprite_ensureGfxResident + 1, NPC_DRAW_GFX_GROUP, A_sprite_ensureGfxResident + 1,
                                    npc);
            call_npc_sprite_routine(A_sprite_queueFramePieces + 1, NPC_DRAW_LAYER, NPC_DRAW_LIST_BIAS, sprite);
        } else {
            ST32(sprite + NPC_DRAW_PIECE_MASK, 0);
            if (flags & NPC_DRAW_ACTIVE) {
                project_npc(npc);
            }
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
    NPC_SLOT_COUNT = 16,
    NPC_SLOT_WORDS = 0xD8 / 4,        /* one overworld NPC object: 54 u32 words */
    NPC_SLOT_BASE_WORD = 0xA0 / 4,    /* word index of the per-slot base (slot + 0xA0) */
    NPC_ACTIVE_WORD_DELTA = 0x24 / 4, /* active word lies this many words past that base */
};

/* Values the typed worker hands back to the adapter. */

/* Clear the active/behavior word of all NPC_SLOT_COUNT overworld NPC slots. */
NpcResetResult clear_overworld_npc_active_words(void) {
    u32 tableBase = A_eOverworldNPCObjects;
    u32 lastSlotBaseWord = 0;

    for (u32 slot = 0; slot < NPC_SLOT_COUNT; slot++) {
        u32 slotFirstWord = slot * NPC_SLOT_WORDS;

        lastSlotBaseWord = slotFirstWord + NPC_SLOT_BASE_WORD;
        eOverworldNPCObjects[lastSlotBaseWord + NPC_ACTIVE_WORD_DELTA] = 0; /* clear active word */
    }

    NpcResetResult result;
    result.count = NPC_SLOT_COUNT;
    result.lastSlotBaseAddr = tableBase + lastSlotBaseWord * sizeof(u32);
    result.storedValue = 0;
    result.tableEnd = tableBase + NPC_SLOT_COUNT * NPC_SLOT_WORDS * sizeof(u32);
    return result;
}

/* npc_clearOverworldNpcStateWord_8004702() -> r0..r3, nz c v (no inputs) */
Next npc_clearOverworldNpcStateWord_8004702(void) {
    NpcResetResult result = clear_overworld_npc_active_words();

    R0 = result.count;
    R1 = result.lastSlotBaseAddr;
    R3 = result.tableEnd;

    /* The loop's final compare of the count against the slot count sets the flags. */
    RETURN_TO_CALLER();
}

/* ── SpawnOverworldMapObject ── */

static const u32 FIRST_MAP_OBJECT_SLOT_MASK = 0x80000000u;
static const u32 MAP_SPAWN_OVERFLOW_ADDEND = 0x7FFFFFFFu;
static const u32 MAP_SPAWN_CARRY_ADDEND = 0xFFFFFFFFu;

/* Claim the first free overworld map object slot and initialize it. */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn) {
    MapObjectSpawn result;
    u32 slotMask = FIRST_MAP_OBJECT_SLOT_MASK;

    for (u32 slot = 0; slot < NUM_OVERWORLD_MAP_OBJECTS; slot++) {
        u32 *activeWord = &eActiveOverworldMapObjectsBitfield[slot >> 5];
        u32 activeBits = *activeWord;

        if ((activeBits & slotMask) == 0) {
            Rec_eOverworldMapObjects *record = &eOverworldMapObjects[slot];
            OverworldMapObject *object = (OverworldMapObject *)record;
            bool preserveOverflow = slot == 0 && overflowIn;

            *activeWord = activeBits | slotMask;
            object->Flags = OBJECT_FLAG_STOP_SPRITE_UPDATE | OBJECT_FLAG_ACTIVE;
            object->Index = index;
            object->X = x;
            object->Y = y;
            object->Z = z;
            object->SpawnParams = objectId;
            object->ObjectPtr = 0;

            result.resultIndex = 0;
            result.object = record;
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
    R5 = (u32)(uintptr_t)spawn.object;
    RETURN_TO_CALLER();
}

/* ── map_allocObject_8004822 ── */
/* Allocate an overworld map object: scan the 56-slot pool from slot 55 down to 0
 * for a slot whose bit is clear in eActiveOverworldMapObjectsBitfield.  If one
 * is found, claim the bit, initialise the object and return its address.  If
 * every slot is taken, return 0.
 *
 * The header (flags, index, parameter word, state word) matches the battle
 * object layout.  The three words after it are taken to be the map position.
 * All values stored are the caller's originals. */
enum { LAST_MAP_OBJECT_SLOT = 55, SLOT_BIT_INDEX_MASK = 31 };

#define FIRST_SLOT_BIT_map_allocObject_8004822 0x80000000u

/* Overworld map object, layout as this function uses it (one 0x78-byte pool slot). */
typedef struct {
    u8 Flags; /* 0x00 */
    u8 Index; /* 0x01 */
    u8 pad_02[2];
    u32 Params;    /* 0x04 */
    u32 StateWord; /* 0x08 */
    u32 PosX;      /* 0x0C */
    u32 PosY;      /* 0x10 */
    u32 PosZ;      /* 0x14 */
    u8 pad_18[0x60];
} MapObjectRecord;

u32 alloc_overworld_map_object(u32 object_index, u32 pos_x, u32 pos_y, u32 pos_z, u32 param) {
    for (s32 slot = LAST_MAP_OBJECT_SLOT; slot >= 0; slot--) {
        u32 slot_mask = FIRST_SLOT_BIT_map_allocObject_8004822 >> (slot & SLOT_BIT_INDEX_MASK);
        s32 word_index = slot >> 5;
        u32 used_slots = eActiveOverworldMapObjectsBitfield[word_index];

        if ((used_slots & slot_mask) == 0) {
            /* Claim the slot */
            eActiveOverworldMapObjectsBitfield[word_index] = used_slots | slot_mask;

            /* Slot 55 is the anchor; each lower slot is one object earlier */
            MapObjectRecord *object = (MapObjectRecord *)&eOverworldMapObject55 - (LAST_MAP_OBJECT_SLOT - slot);

            object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_STOP_SPRITE_UPDATE;
            object->Index = object_index;
            object->Params = param;
            object->StateWord = 0;
            object->PosX = pos_x;
            object->PosY = pos_y;
            object->PosZ = pos_z;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.c = c;                                                                                                     \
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
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, c = cpu.c;
    /* 08004864: push {r0-r4,r6,lr} */
    {
        u32 a = SP - 28;
        SP = a;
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
    {
        u32 t = (r1 << 24);
        c = ((r1 >> 8) & 1);
        r1 = t;
    }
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
    {
        u32 t = (r3 << 2);
        c = ((r3 >> 30) & 1);
        r3 = t;
    }
    /* 08004880: ldr r2, [r0,r3] */
    r2 = LD32(r0 + r3);
    /* 08004882: tst r2, r1 */
    if ((r2 & r1) == 0) {
        goto L_08004894;
    }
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
    if ((s32)r6 >= (s32)0x38) {
        goto L_080048AE;
    }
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
    {
        u32 a = SP;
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
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080048AE:;
    /* 080048AE: mov r5, #0 */
    r5 = 0;
    /* 080048B0: pop {r0-r4,r6,pc} */
    {
        u32 a = SP;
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
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

#define FIRST_SLOT_BIT_FreeOverworldMapObject 0x80000000u /* slot 0 of a bitfield word is its top bit */

enum {
    SLOTS_PER_WORD = 32 /* slots covered by each word of the active-objects bitfield */
};

/* Free an overworld map object's slot: clear its bit in the active-objects
 * bitfield (indexed by ListIndex), zero the object's flags to mark the slot free,
 * then make its sprite unscalable. */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object) {
    ObjectHeader *header = object;
    u32 list_index = header->ListIndex;
    u32 slot_bit = FIRST_SLOT_BIT_FreeOverworldMapObject >> (list_index % SLOTS_PER_WORD);

    eActiveOverworldMapObjectsBitfield[list_index / SLOTS_PER_WORD] &= ~slot_bit;

    header->Flags = 0;

    /* The bitfield's address is passed through: it is returned when the sprite is not scaled. */
    return sprite_makeUnscalable_body(header, A_eActiveOverworldMapObjectsBitfield);
}

Next FreeOverworldMapObject(void) {
    UnscalableResult res = free_overworld_map_object_FreeOverworldMapObject(G(ObjectHeader, R5));
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOverworldMapObject_80048D2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 flag_value;
    bool z, n, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

/* EVENT_NON_NPC_ANIMATION_LOCKED, given as two bytes */
enum { NON_NPC_ANIMATION_LOCKED_FLAG_HI = 0x17, NON_NPC_ANIMATION_LOCKED_FLAG_LO = 2 };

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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_overworld_map_objects(u32 entry_r2) {
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    /* EVENT_NON_NPC_ANIMATION_LOCKED: Z clear when the flag is set */
    if (!call_TestEventFlagFromImmediate(NON_NPC_ANIMATION_LOCKED_FLAG_HI, NON_NPC_ANIMATION_LOCKED_FLAG_LO).z) {
        return;
    }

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
                u32 handler =
                    OverworldMapObjectUpdateJumptable[type_offset / sizeof(*OverworldMapObjectUpdateJumptable)];

                object = (ObjectHeader *)(uintptr_t)run_map_object_update(handler, type_offset, (u32)(uintptr_t)object,
                                                                          (u32)(uintptr_t)game_state);
            }
        }

        object = (ObjectHeader *)((u8 *)object + sizeof(OverworldMapObject));
    } while ((s32)(uintptr_t)object < (s32)A_dword_2013920); /* end of the object array */
}

/* TryUpdateEachOverworldMapObject_80048D2() */
Next TryUpdateEachOverworldMapObject_80048D2(void) {
    update_overworld_map_objects(R2);
    RETURN_TO_CALLER();
}

/* ── owMapObject_queueSprites_8004934 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2;
} call_sprite_recordPaletteCountToGroupSlot_80028C0_result_owMapObject_queueSprites_8004934;
/* register form: generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 has no typed C interface yet */
static inline call_sprite_recordPaletteCountToGroupSlot_80028C0_result_owMapObject_queueSprites_8004934
call_sprite_recordPaletteCountToGroupSlot_80028C0_owMapObject_queueSprites_8004934(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_recordPaletteCountToGroupSlot_80028C0);
    return (call_sprite_recordPaletteCountToGroupSlot_80028C0_result_owMapObject_queueSprites_8004934){R2};
}

#define OW_MAP_OBJECT_COUNT    0x38
#define OW_MAP_OBJECT_SIZE     0x78
#define OW_MAP_OBJECT_SPRITE   0x40 /* embedded sprite data block */
#define OW_MAP_OBJECT_POSITION 0x0C /* world coordinates for projection */

#define OW_FLAG_ACTIVE_owMapObject_queueSprites_8004934  0x01 /* object exists: keep its screen projection updated */
#define OW_FLAG_VISIBLE_owMapObject_queueSprites_8004934 0x02 /* object is drawn: project, load gfx and queue pieces */

#define OW_SPRITE_GROUP 5

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} PreservedRegs;

/* register form: the original pushes r4-r9/r12 at entry and pops them at exit,
 * because the callees reached through `bx` freely overwrite them */
static PreservedRegs save_preserved_regs(void) {
    PreservedRegs saved = {R4, R5, R6, R7, R8, R9, R12};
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
            project_and_cull_owMapObject_queueSprites_8004934((uintptr_t)object + OW_MAP_OBJECT_POSITION,
                                                              (uintptr_t)object);
            ensure_gfx_resident_owMapObject_queueSprites_8004934(OW_SPRITE_GROUP);
            queue_frame_pieces_owMapObject_queueSprites_8004934(2, 0x60, (uintptr_t)object + OW_MAP_OBJECT_SPRITE);
        } else {
            object->unk_64 = 0;
            if (flags & OW_FLAG_ACTIVE_owMapObject_queueSprites_8004934) {
                project_and_cull_owMapObject_queueSprites_8004934((uintptr_t)object + OW_MAP_OBJECT_POSITION,
                                                                  (uintptr_t)object);
            }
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    if ((s32)r0 < (s32)0x38) {
        goto L_080049BE;
    }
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
    /* 080049E0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080049E2: ldr r0, off_8004D2C // =byte_2006848 */
    r0 = A_byte_2006848;
    /* 080049E4: ldr r1, off_80049F4 // =0x400 */
    r1 = 0x400;
    /* 080049E6: bl ZeroFillByEightWords // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x80049EA | 1u;
        CALL_LEAF(ZeroFillByEightWords, 0x80049EA);
        lr = LR;
        RET_ASSERT(0x80049EA);
    }
    /* 080049EA: ldr r0, off_8004D28 // =tileStreamCursor */
    r0 = A_tileStreamCursor;
    /* 080049EC: ldr r1, off_8004D2C // =byte_2006848 */
    r1 = A_byte_2006848;
    /* 080049EE: str r1, [r0] */
    ST32(r0, r1);
    /* 080049F0: pop {pc} */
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

/* ── sub_80049F8_emptyStub_80049F8 ── */
/*
 * sub_80049F8_emptyStub_80049F8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049F8-080049FC
 * THUMB, bn6f asm00_1.s:3597). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80049F8_typed) */
static Next L_sub_80049F8_emptyStub_80049F8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080049F8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080049FA: pop {pc} */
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
static void sub_80049F8_typed(void) {
    u32 return_address = LR;
    run(L_sub_80049F8_emptyStub_80049F8);
    LR = return_address;
}

/*
 * sub_80049F8_emptyStub_80049F8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80049F8_emptyStub_80049F8(void) {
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
        R8 = r8;                                                                                                       \
        LR = lr;                                                                                                       \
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
        r8 = R8;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
    /* 080049FC: push {r0-r7} */
    {
        u32 a = SP - 32;
        SP = a;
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
    if ((s32)r1 >= (s32)r5) {
        goto L_08004AB0;
    }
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
    if (r2 == r3) {
        goto L_08004AA6;
    }
    /* 08004A3A: beq loc_8004AA6 */
    /* 08004A3C: mov r3, #0xa */
    r3 = 0xA;
    /* 08004A3E: cmp r2, r3 */
    if (r2 != r3) {
        goto L_08004A4A;
    }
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
    if ((s32)r2 < (s32)r3) {
        goto L_08004AA2;
    }
    /* 08004A4E: blt loc_8004AA2 */
    /* 08004A50: mov r3, #0x60 */
    r3 = 0x60;
    /* 08004A52: cmp r2, r3 */
    if ((s32)r2 >= (s32)r3) {
        goto L_08004AA2;
    }
    /* 08004A54: bge loc_8004AA2 */
    /* 08004A56: cmp r1, r5 */
    if ((s32)r1 >= (s32)r5) {
        goto L_08004AA6;
    }
    /* 08004A58: bge loc_8004AA6 */
    /* 08004A5A: mov r3, #0x25 */
    r3 = 0x25;
    /* 08004A5C: cmp r2, r3 */
    if (r2 != r3) {
        goto L_08004A9C;
    }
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
    if (r4 == 0) {
        goto L_08004AA2;
    }
    /* 08004A6E: beq loc_8004AA2 */
    /* 08004A70: cmp r2, r4 */
    if (r2 == r4) {
        goto L_08004A78;
    }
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
    {
        u32 t = (r3 >> 2);
        c = ((r3 >> 1) & 1);
        r3 = t;
    }
    nz = r3;
    /* 08004A92: mov lr, pc */
    lr = 0x8004A96;
    /* 08004A94: bx r4 */
    {
        u32 x_ = r4;
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R7 = r7;
        R8 = r8;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r4 = R4;
        r5 = R5;
        r6 = R6;
        r7 = R7;
        r8 = R8;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8004A96, 0)) {
            RET_MISMATCH(0x8004A96);
        }
    }
    /* 08004A96: cmp r4, #0 */
    if (r4 == 0) {
        goto L_08004A64;
    }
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
    {
        u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, r7, r8, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void text_formatStringToTileStream_80049FC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                                                        u32 a8, u32 a9, u32 a11, u32 a12) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08004B28: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    if (r5 == 0) {
        goto L_08004B6A;
    }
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
    if (r3 == 0xFF) {
        goto L_08004B3A;
    }
    /* 08004B50: beq loc_8004B3A */
    /* 08004B52: cmp r3, #0xfe */
    if (r3 != 0xFE) {
        goto L_08004B5C;
    }
    /* 08004B54: bne loc_8004B5C */
    /* 08004B56: mov r0, r6 */
    r0 = r6;
    /* 08004B58: add r1, #1 */
    r1 = r1 + 1;
    /* 08004B5A: b loc_8004B48 */
    goto L_08004B48;
L_08004B5C:;
    /* 08004B5C: push {r0-r7} */
    {
        u32 a = SP - 32;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8004B64 | 1u;
        CALL_LEAF(bgmap_WriteTileIdAtBlock_800187C, 0x8004B64);
        SYNC_CHECK(0x8004B64, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8004B64);
    }
    /* 08004B64: pop {r0-r7} */
    {
        u32 a = SP;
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

/* ── text_formatSignedDecimal_8004B72 ── */
/*
 * text_formatSignedDecimal_8004B72: Proposed name: text_formatSignedDecimalToTiles_8004B72. Writes a signed 32-bit integer as
 * decimal digit tiles, emitting a leading sign tile when the value is negative.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004B72-08004BC8 THUMB, bn6f asm00_1.s:3794). Contract: inputs r1 r2 r3 r5 r8 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004B72_typed) */
static Next L_text_formatSignedDecimal_8004B72(void) {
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_08004B72:;
    /* 08004B72: push {r0,r5-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08004B74: cmp r2, #0 */
    if ((s32)r2 >= (s32)0) {
        goto L_08004B8E;
    }
    /* 08004B76: bge loc_8004B8E */
    /* 08004B78: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004B7A: bge loc_8004B96 */
    if (COND_GE) {
        goto L_08004B96;
    }
    /* 08004B7C: push {r3} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        u32 a = SP;
        r3 = LD32(a);
        SP = a + 4;
    }
L_08004B8E:;
    /* 08004B8E: ldr r0, off_8004B9C // =byte_8004BA0 */
    r0 = A_byte_8004BA0;
    /* 08004B90: mov r6, #0xa */
    r6 = 0xA;
    /* 08004B92: bl text_formatNumberDigits_8004BFC */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x8004B96 | 1u;
        CALL_LEAF(text_formatNumberDigits_8004BFC, 0x8004B96);
        SYNC_CHECK(0x8004B96, R5);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8004B96);
    }
L_08004B96:;
    /* 08004B96: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004B98: pop {r0,r5-r7,pc} */
    {
        u32 a = SP;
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
    run(L_text_formatSignedDecimal_8004B72);
    LR = return_address;
    return R0;
}

/*
 * text_formatSignedDecimal_8004B72(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next text_formatSignedDecimal_8004B72(void) {
    R0 = sub_8004B72_typed(R1, R2, R3, R5, R8);
    return DONE;
}

/* ── text_formatHex_8004BC8 ── */
/*
 * text_formatHex_8004BC8: Proposed name: text_formatHex8DigitsToTiles_8004BC8. Writes a 32-bit value as eight hexadecimal
 * digit tiles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004BC8-08004BFC THUMB, bn6f asm00_1.s:3829). Contract: inputs r1 r2 r3 r5 r8 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004BC8_typed) */
static Next L_text_formatHex_8004BC8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_08004BC8:;
    /* 08004BC8: push {r0,r5-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    /* 08004BD0: bl text_formatNumberDigits_8004BFC */
    {
        R0 = r0;
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x8004BD4 | 1u;
        CALL_LEAF(text_formatNumberDigits_8004BFC, 0x8004BD4);
        SYNC_CHECK(0x8004BD4, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8004BD4);
    }
    /* 08004BD4: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004BD6: pop {r0,r5-r7,pc} */
    {
        u32 a = SP;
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
    run(L_text_formatHex_8004BC8);
    LR = return_address;
    return R0;
}

/*
 * text_formatHex_8004BC8(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next text_formatHex_8004BC8(void) {
    R0 = sub_8004BC8_typed(R1, R2, R3, R5, R8);
    return DONE;
}

/* ── text_formatNumberDigits_8004BFC ── */
/*
 * text_formatNumberDigits_8004BFC: Proposed name: text_formatNumberDigits_8004BFC. Splits a value into decimal digits by repeated
 * subtraction and writes each digit as a glyph halfword into an output buffer, with width padding.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004BFC-08004C62 THUMB, bn6f asm00_1.s:3848). Contract: inputs r0 r1 r2 r3 r5 r6 r8 lr; outputs c v r1 r2
 * r3 r8.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004BFC_typed) */
static Next L_text_formatNumberDigits_8004BFC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        R8 = r8;                                                                                                       \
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
        r8 = R8;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
    /* 08004BFC: mov r7, r8 */
    r7 = r8;
    /* 08004BFE: cmp r7, #0 */
    if (r7 == 0) {
        goto L_08004C06;
    }
    /* 08004C00: beq loc_8004C06 */
    /* 08004C02: cmp r7, r6 */
    if ((s32)r7 < (s32)r6) {
        goto L_08004C08;
    }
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
    if ((s32)r2 < (s32)0) {
        goto L_08004C20;
    }
    /* 08004C14: blt loc_8004C20 */
    /* 08004C16: cmp r2, r4 */
    if ((s32)r2 < (s32)r4) {
        goto L_08004C2A;
    }
    /* 08004C18: blt loc_8004C2A */
    /* 08004C1A: sub r2, r2, r4 */
    r2 = r2 - r4;
    /* 08004C1C: add r3, #1 */
    r3 = r3 + 1;
    /* 08004C1E: b loc_8004C12 */
    goto L_08004C12;
L_08004C20:;
    /* 08004C20: cmp r2, r4 */
    if ((s32)r2 >= (s32)r4) {
        goto L_08004C2A;
    }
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
    if (r6 == 0) {
        goto L_08004C36;
    }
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
    if (r6 != 0) {
        goto L_08004C44;
    }
    /* 08004C3A: bne loc_8004C44 */
    /* 08004C3C: cmp r4, #1 */
    if (r4 == 1) {
        goto L_08004C44;
    }
    /* 08004C3E: beq loc_8004C44 */
    /* 08004C40: cmp r3, #0 */
    if (r3 == 0) {
        goto L_08004C5A;
    }
    /* 08004C42: beq loc_8004C5A */
L_08004C44:;
    /* 08004C44: mov r6, #1 */
    r6 = 1;
    /* 08004C46: orr r7, r6 */
    r7 = r7 | r6;
    /* 08004C48: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004C4A: bge locret_8004C60 */
    if (COND_GE) {
        goto L_08004C60;
    }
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
    if (COND_NE) {
        goto L_08004C0E;
    }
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
    run(L_text_formatNumberDigits_8004BFC);
    LR = return_address;
}

/*
 * text_formatNumberDigits_8004BFC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r5 = a5, r6 = a6, r8 = a8) -> nothing. The other results its
 * contract lists (c v r1 r2 r3 r8) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next text_formatNumberDigits_8004BFC(void) {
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
        R8 = r8;                                                                                                       \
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
        r8 = R8;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
L_08004C62:;
    /* 08004C62: push {r0,r5-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08004C64: mov r7, r8 */
    r7 = r8;
    /* 08004C66: cmp r7, #0 */
    if (r7 != 0) {
        goto L_08004C6E;
    }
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
    if (COND_EQ) {
        goto L_08004C8C;
    }
    /* 08004C74: sub r6, #1 */
    r6 = r6 - 1;
    /* 08004C76: mov r8, r6 */
    r8 = r6;
    /* 08004C78: ldrb r3, [r2] */
    r3 = LD8(r2);
    /* 08004C7A: cmp r3, #0 */
    nz = SUBS(r3, 0);
    /* 08004C7C: beq loc_8004C8C */
    if (COND_EQ) {
        goto L_08004C8C;
    }
    /* 08004C7E: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004C80: bge loc_8004C8C */
    if (COND_GE) {
        goto L_08004C8C;
    }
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
    {
        u32 a = SP;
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

/* ── text_writeBinary32_8004CBE ── */
/*
 * text_writeBinary32_8004CBE: Proposed name: text_writeDigitsSpacePadded_8004CBE. Writes a number's digits into the text
 * buffer, using a space glyph in place of leading zeros.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004CBE-08004CCC THUMB, bn6f asm00_1.s:3986). Contract: inputs r1 r2 r3 r5 r8 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004CBE_typed) */
static Next L_text_writeBinary32_8004CBE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_08004CBE:;
    /* 08004CBE: push {r0,r5-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    /* 08004CC4: bl text_writeBinaryGlyphs_8004CCC */
    {
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R0, R5) LR = (u32)0x8004CC8 | 1u;
        CALL_LEAF(text_writeBinaryGlyphs_8004CCC, 0x8004CC8);
        SYNC_CHECK(0x8004CC8, R0, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8004CC8);
    }
    /* 08004CC8: mov r4, #1 */
    r4 = 1;
    nz = r4;
    /* 08004CCA: pop {r0,r5-r7,pc} */
    {
        u32 a = SP;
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
    run(L_text_writeBinary32_8004CBE);
    LR = return_address;
    return R0;
}

/*
 * text_writeBinary32_8004CBE(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next text_writeBinary32_8004CBE(void) {
    R0 = sub_8004CBE_typed(R1, R2, R3, R5, R8);
    return DONE;
}

/* ── text_writeBinaryGlyphs_8004CCC ── */
/*
 * text_writeBinaryGlyphs_8004CCC: Proposed name: text_writeDigitGlyphsToBuffer_8004CCC. Writes a number as a run of digit glyph
 * codes into a text buffer, skipping leading zeros and stopping at the buffer limit.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08004CCC-08004D48 THUMB, bn6f asm00_1.s:3998). Contract: inputs r1 r2 r3 r5 r6 r8 lr; outputs c v r1 r2 r3
 * r8.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004CCC_typed) */
static Next L_text_writeBinaryGlyphs_8004CCC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        R8 = r8;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r8 = R8;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 08004CCC: mov r7, r8 */
    r7 = r8;
    /* 08004CCE: cmp r7, #0 */
    if (r7 == 0) {
        goto L_08004CD6;
    }
    /* 08004CD0: beq loc_8004CD6 */
    /* 08004CD2: cmp r7, r6 */
    if ((s32)r7 < (s32)r6) {
        goto L_08004CD8;
    }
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
    if ((r2 & r4) == 0) {
        goto L_08004CEE;
    }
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
    if (r6 == 0) {
        goto L_08004CFA;
    }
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
    if (r6 != 0) {
        goto L_08004D08;
    }
    /* 08004CFE: bne loc_8004D08 */
    /* 08004D00: cmp r4, #1 */
    if (r4 == 1) {
        goto L_08004D08;
    }
    /* 08004D02: beq loc_8004D08 */
    /* 08004D04: cmp r3, #0 */
    if (r3 == 0) {
        goto L_08004D1E;
    }
    /* 08004D06: beq loc_8004D1E */
L_08004D08:;
    /* 08004D08: mov r6, #1 */
    r6 = 1;
    /* 08004D0A: orr r7, r6 */
    r7 = r7 | r6;
    /* 08004D0C: cmp r1, r5 */
    nz = SUBS(r1, r5);
    /* 08004D0E: bge locret_8004D24 */
    if (COND_GE) {
        goto L_08004D24;
    }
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
    if (COND_NE) {
        goto L_08004CE2;
    }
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
    run(L_text_writeBinaryGlyphs_8004CCC);
    LR = return_address;
}

/*
 * text_writeBinaryGlyphs_8004CCC(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r6 = a6, r8 = a8) -> nothing. The other results its contract
 * lists (c v r1 r2 r3 r8) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next text_writeBinaryGlyphs_8004CCC(void) {
    sub_8004CCC_typed(R1, R2, R3, R5, R6, R8);
    return DONE;
}

/* ── scenario_prepareEnterMap_8004D48 ── */
enum {
    ENTER_MAP_FADE_TYPE = 8,
    ENTER_MAP_FADE_PARAM = 0x10,
    OVERWORLD_DEFAULT_BGM_INDICATOR = 0x63,
    MAP_TRACKING_SENTINEL = 0xFF
};

/* Map transition tracking layout relative to eStruct200ace0. */
typedef struct {
    u8 unk_00;
    u8 pad_01[0x17];
    u32 unk_18;
    u8 unk_1C;
    u8 pad_1D[3];
    u32 unk_20;
    u8 pad_24[0x470C];
    u8 TransitionState;
} MapTransitionTracking;

/* Camera interaction state as used when entering a map. */
typedef struct {
    u8 pad_00[0x4C];
    u8 InteractionFlag;
} MapEntryCameraState;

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

u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline u32 call_sub_803C3E0(u32 gs) {
    return read_status_byte();
}

void shop_copyItemTableToShopData(void);
/* generated wrapper: shop_copyItemTableToShopData_8048C98 calls its typed function shop_copyItemTableToShopData directly (C values, no guest registers) */
static inline void call_shop_copy_item_table(u32 gs) {
    shop_copyItemTableToShopData();
}

/* Reset per-location state and prepare the player to enter the new map. */
void reset_state_for_new_location(void) {
    GameState *gs = eToolkit.GameStatePtr;
    MapTransitionTracking *tracking = (MapTransitionTracking *)&eStruct200ace0;
    MapEntryCameraState *camera = (MapEntryCameraState *)&eCamera;

    /* Start EnterMap with its default fade and clear interaction state. */
    gs->SubsystemIndex = 0;
    gs->EnterMapFadeType = ENTER_MAP_FADE_TYPE;
    gs->EnterMapFadeParam2 = ENTER_MAP_FADE_PARAM;
    gs->CoordInteractionValue = 0;
    gs->LastInteractionValue = 0;
    gs->LMessageScriptIndex = 0;
    gs->BattlePaused = 0;
    gs->AntiTamperFlags = 0;
    gs->BGMusicIndicator = OVERWORLD_DEFAULT_BGM_INDICATOR;
    gs->CoordInteractionTriggered = 0;
    gs->OWPlayerBusyOrCutscene = 0;

    /* Reset map-transition tracking. */
    tracking->TransitionState = 0;
    tracking->unk_00 = 0;
    tracking->unk_18 = 0;
    tracking->unk_20 = 0;
    tracking->unk_1C = MAP_TRACKING_SENTINEL;

    /* Restore player movement and reset the camera and overworld NPCs. */
    call_set_player_can_move(0);
    camera->InteractionFlag = 0;
    eRenderDirtyFlags = 0;
    call_sub_8004702(0);

    /* Clear navigation and interaction flags. */
    call_evt_clear(EVENT_1703);
    call_evt_clear(EVENT_171B);
    call_evt_clear(EVENT_EVENT_CUR_DIR_LOCKED);
    call_evt_clear(EVENT_172D);

    /* Reset scenario effects and the PET menu, then reapply encryption packs. */
    call_clear_effect_active(0);
    call_ack_new_flag_byte(0);
    call_pet_clear_menu(0);
    call_encryption_apply_pack(0);

    /* Keep the transition pending only when the submenu reports a result. */
    call_evt_clear(EVENT_91);
    if (call_sub_803C3E0(0) != 0) {
        call_evt_set(EVENT_91);
    }

    /* Refresh shop inventory from the item table. */
    call_shop_copy_item_table(0);
}

Next scenario_prepareEnterMap_8004D48(void) {
    reset_state_for_new_location();
    RETURN_TO_CALLER();
}

/* ── initNewGameData_8004DF0 ── */
/* initNewGameData: sets all game state to fresh-start values and fires one-time init on subsystems */

#define INITIAL_MAP_GROUP 0x100
#define DEFAULT_FACING    4
#define CHIP_RECORD_BYTES (0x3C * 3)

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
static void call_clear_all_event_flags(void) {
    GUEST_CALL(toolkit_ClearAllEventFlags_802F0C4);
}

/* register form: calls encryption_initAll_8006d00 outside this file, which has no typed C interface yet */
static void call_encryption_init(void) {
    GUEST_CALL(encryption_initAll_8006d00);
}

/* register form: calls keyItems_ResetInventoryAndGrantScenarioItems_803CD74 outside this file, which has no typed C interface yet */
static void call_reset_key_items(void) {
    GUEST_CALL(keyItems_ResetInventoryAndGrantScenarioItems_803CD74);
}

/* register form: calls resetPaletteScratch_802F2C8 outside this file, which has no typed C interface yet */
static void call_sub_802F2C8(void) {
    GUEST_CALL(resetPaletteScratch_802F2C8);
}

/* register form: calls gameState_resetModeSevenPhaseFour_81284A4 outside this file, which has no typed C interface yet */
static void call_sub_81284A4(void) {
    GUEST_CALL(gameState_resetModeSevenPhaseFour_81284A4);
}

/* register form: calls owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2 outside this file, which has no typed C interface yet */
static void call_owplayer_init(void) {
    GUEST_CALL(owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2);
}

/* register form: calls SetDefaultOWPlayerNaviColorShader outside this file, which has no typed C interface yet */
static void call_owplayer_shader(void) {
    GUEST_CALL(SetDefaultOWPlayerNaviColorShader);
}

/* register form: calls ow_clearByte2000AA3_809E304 outside this file, which has no typed C interface yet */
static void call_sub_809E304(void) {
    GUEST_CALL(ow_clearByte2000AA3_809E304);
}

/* register form: calls ZeroOWPlayerNaviPaletteIndex outside this file, which has no typed C interface yet */
static void call_owplayer_palette_idx(void) {
    GUEST_CALL(ZeroOWPlayerNaviPaletteIndex);
}

/* register form: calls owPlayer_zeroS2000AA0Param0x4_809e312 outside this file, which has no typed C interface yet */
static void call_owplayer_zero4(void) {
    GUEST_CALL(owPlayer_zeroS2000AA0Param0x4_809e312);
}

/* register form: calls ow_player_clearStateByte_809E3AA outside this file, which has no typed C interface yet */
static void call_sub_809E3AA(void) {
    GUEST_CALL(ow_player_clearStateByte_809E3AA);
}

/* register form: calls resetStruct2000aa0State_809E3B2 outside this file, which has no typed C interface yet */
static void call_reset_2000aa0(void) {
    GUEST_CALL(resetStruct2000aa0State_809E3B2);
}

/* register form: calls Clear_eStruct2000780 outside this file, which has no typed C interface yet */
static void call_clear_e2000780(void) {
    GUEST_CALL(Clear_eStruct2000780);
}

/* register form: calls battle_ClearEStruct2001010_8003A58 outside this file, which has no typed C interface yet */
static void call_battle_clear_2001010(void) {
    GUEST_CALL(battle_ClearEStruct2001010_8003A58);
}

/* register form: calls zeroFill_e2004348 outside this file, which has no typed C interface yet */
static void call_zero_fill_e2004348(void) {
    GUEST_CALL(zeroFill_e2004348);
}

/* register form: calls mysteryData_InitMapGroupTables_809FAF4 outside this file, which has no typed C interface yet */
static void call_mystery_init(void) {
    GUEST_CALL(mysteryData_InitMapGroupTables_809FAF4);
}

/* register form: calls mysteryData_processMapGroups_809F9DC outside this file, which has no typed C interface yet */
static void call_sub_809F9DC(void) {
    GUEST_CALL(mysteryData_processMapGroups_809F9DC);
}

/* register form: calls chatbox_initTextLineBuffer_8049CF8 outside this file, which has no typed C interface yet */
static void call_sub_8049CF8(void) {
    GUEST_CALL(chatbox_initTextLineBuffer_8049CF8);
}

/* register form: calls textScript_buildFolderNameBuffers_804A17A outside this file, which has no typed C interface yet */
static void call_sub_804A17A(void) {
    GUEST_CALL(textScript_buildFolderNameBuffers_804A17A);
}

/* register form: calls clearS2001c04Byte6_811FB78 outside this file, which has no typed C interface yet */
static void call_clear_s2001c04_b6(void) {
    GUEST_CALL(clearS2001c04Byte6_811FB78);
}

/* register form: calls shop_resetStockTable_8048C68 outside this file, which has no typed C interface yet */
static void call_shop_reset(void) {
    GUEST_CALL(shop_resetStockTable_8048C68);
}

/* register form: calls clearSetFlags_80355a8 outside this file, which has no typed C interface yet */
static void call_clear_set_flags(void) {
    GUEST_CALL(clearSetFlags_80355a8);
}

/* register form: calls memBlock_ClearWorkArea_802D638 outside this file, which has no typed C interface yet */
static void call_memblock_clear(void) {
    GUEST_CALL(memBlock_ClearWorkArea_802D638);
}

/* register form: calls clearWorkBuffer_2000DC0_80356EC outside this file, which has no typed C interface yet */
static void call_clear_work_2000dc0(void) {
    GUEST_CALL(clearWorkBuffer_2000DC0_80356EC);
}

/* register form: calls initGameProgressBuffer_803532c outside this file, which has no typed C interface yet */
static void call_init_progress_buf(void) {
    GUEST_CALL(initGameProgressBuffer_803532c);
}

/* register form: calls initRamBuffers_8021D36 outside this file, which has no typed C interface yet */
static void call_sub_8021D36(void) {
    GUEST_CALL(initRamBuffers_8021D36);
}

/* register form: calls zeroFill_e2002230 outside this file, which has no typed C interface yet */
static void call_zero_fill_e2002230(void) {
    GUEST_CALL(zeroFill_e2002230);
}

/* register form: calls clearToolkitUnk2002230RecordFields_81376E8 outside this file, which has no typed C interface yet */
static void call_clear_record_fields(void) {
    GUEST_CALL(clearToolkitUnk2002230RecordFields_81376E8);
}

/* register form: calls timer_setNoTimeout_8137700 outside this file, which has no typed C interface yet */
static void call_timer_no_timeout(void) {
    GUEST_CALL(timer_setNoTimeout_8137700);
}

/* register form: calls clearChipGiftRecordAndTakeChipsSlot0_8137808 outside this file, which has no typed C interface yet */
static void call_clear_chip_gift(void) {
    GUEST_CALL(clearChipGiftRecordAndTakeChipsSlot0_8137808);
}

/* register form: calls battle_initSlotsOrderPhaseB_80133EC outside this file, which has no typed C interface yet */
static void call_battle_init_slots(void) {
    GUEST_CALL(battle_initSlotsOrderPhaseB_80133EC);
}

/* register form: calls toolkit_resetToolState_813B768 outside this file, which has no typed C interface yet */
static void call_reset_tool_state(void) {
    GUEST_CALL(toolkit_resetToolState_813B768);
}

/* register form: calls zeroFill_813B934 outside this file, which has no typed C interface yet */
static void call_zero_fill_813B934(void) {
    GUEST_CALL(zeroFill_813B934);
}

/* register form: calls eraseMem_ClearBuffer_813C324 outside this file, which has no typed C interface yet */
static void call_erase_clear(void) {
    GUEST_CALL(eraseMem_ClearBuffer_813C324);
}

/* register form: calls clearWorkArea_200DCF0_8121144 outside this file, which has no typed C interface yet */
static void call_clear_work_200dcf0(void) {
    GUEST_CALL(clearWorkArea_200DCF0_8121144);
}

/* register form: calls initNewGame_clearFirstEntryPair_800AAF2 outside this file, which has no typed C interface yet */
static void call_sub_800AAF2(void) {
    GUEST_CALL(initNewGame_clearFirstEntryPair_800AAF2);
}

/* register form: calls clearWorkArea_2000FA0_800AB22 outside this file, which has no typed C interface yet */
static void call_clear_work_2000fa0(void) {
    GUEST_CALL(clearWorkArea_2000FA0_800AB22);
}

/* register form: calls reqBBS_813E616 outside this file, which has no typed C interface yet */
static void call_reqbbs_1(void) {
    GUEST_CALL(reqBBS_813E616);
}

/* register form: calls reqBBS_initMemory_813F9DA outside this file, which has no typed C interface yet */
static void call_reqbbs_init_mem(void) {
    GUEST_CALL(reqBBS_initMemory_813F9DA);
}

/* register form: calls reqBBS_8140984 outside this file, which has no typed C interface yet */
static void call_reqbbs_2(void) {
    GUEST_CALL(reqBBS_8140984);
}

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

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void init_new_game_data(u32 entry_r4, u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    GameState *gs = eToolkit.GameStatePtr;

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
    gs->CopyBotSpotIndex = 0xFF;

    /* Zero out / set initial S2001c04 (scenario-state) fields */
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    s2001c04->GameTimeFrames = 0;
    ST8((uintptr_t)s2001c04 + 5, 1);
    s2001c04->EncounterStepAccumulator = 0;
    s2001c04->LastEncounterCheckSteps = 0;
    s2001c04->LastLockableBattlePtr = 0;
    ST16((uintptr_t)s2001c04 + 0x8, 0);
    ST16((uintptr_t)s2001c04 + 0xA, 0);
    ST16((uintptr_t)s2001c04 + 0xC, 0);
    ST16((uintptr_t)s2001c04 + 0x10, 0);
    ST32(s2001c04 + 0x0, 0);
    ST32((uintptr_t)s2001c04 + 0x30, 0);
    s2001c04->SneakRunStepsLeft = 0;
    s2001c04->EncounterGateFlag = 0;
    s2001c04->MapMusic = 0x63;
    ST16((uintptr_t)s2001c04 + 0x16, 0);

    /* Clear event flags, init encryption, reset key items */
    call_clear_all_event_flags();
    call_encryption_init();
    call_reset_key_items();

    gs->SeenListEntryCount = 0;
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

    set_event_flag(0, 0x38); /* EVENT_38 */
    set_event_flag(0, 0x39); /* EVENT_39 */
    set_event_flag(0, 0x11); /* EVENT_11 */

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
    gs->PlayerFacingDirection = DEFAULT_FACING;
    gs->SavedRealWorldFacingDirection = DEFAULT_FACING;
    gs->SavedInternetFacingDirection = DEFAULT_FACING;

    /* Game progress buffer + chip/battle/tool init */
    call_init_progress_buf();
    call_sub_8021D36();

    /* Zero chip record table */
    u32 chip_mem = (u32)(uintptr_t)eToolkit.S_Chip_2002178_Ptr;
    call_zero_fill_word(chip_mem, CHIP_RECORD_BYTES);

    call_zero_fill_e2002230();
    call_schip_load_record(A_newGameDefaultFolder_80213AC, 0);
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
    clear_event_flag(0x17, 0x3A); /* EVENT_173A */
    clear_event_flag(0x17, 0x3D); /* EVENT_IN_SLIPRUN_STATE */
    clear_event_flag(0x17, 0x3E); /* EVENT_173E */
    clear_event_flag(0x17, 0x3F); /* EVENT_173F */

    call_reqbbs_2();
    R4 = kept_r4;
    R7 = kept_r7;
}

/* initNewGameData_8004DF0() -> (r2, r4-r12 preserved/callee-side-effects) */
Next initNewGameData_8004DF0(void) {
    init_new_game_data(R4, R7, R9, R11, R12);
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
    case 0x00:
        GUEST_CALL(EnterMap);
        break;
    case 0x04:
        GUEST_CALL(gamestate_OnMapUpdate_8005268);
        break;
    case 0x08:
        GUEST_CALL(battle_init_80052D8);
        break;
    case 0x0C:
        GUEST_CALL(HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap);
        break;
    case 0x10:
        GUEST_CALL(overworld_owMap_renderAndTickSubsystems_800536E);
        break;
    case 0x14:
        GUEST_CALL(scene_nextOrUpdate_80053E4);
        break;
    case 0x18:
        GUEST_CALL(pet_menuUpdateAndHandleExit_8005462);
        break;
    case 0x1C:
        GUEST_CALL(gameState_runFrameAndTeardownOnFadeEnd_800555A);
        break;
    case 0x20:
        GUEST_CALL(scenario_finalizeFrameOrRestart_8005642);
        break;
    case 0x24:
        GUEST_CALL(gameState_tickFrameAndHandleFadeTransition);
        break;
    case 0x28:
        GUEST_CALL(start_reloadDuringFadeTick);
        break;
    case 0x2C:
        GUEST_CALL(pet_tickSceneAndReloadOnFade);
        break;
    case 0x30:
        GUEST_CALL(gamestate_runOverworldSceneStep_80055CE);
        break;
    case 0x34:
        GUEST_CALL(mainState_runFrame_8005814);
        break;
    case 0x38:
        GUEST_CALL(pet_perFrameTickWithFadeReset);
        break;
    }
}

/* Run the active game state subsystem, then advance both RNG counters. */
static void game_state_update(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 subsystem = game_state->SubsystemIndex;

    call_subsystem_handler(subsystem, (uintptr_t)game_state);
    call_GetRNG();
    call_GetRNGSecondary();
}

/* cbGameState_80050EC (r10 = toolkit) */
Next cbGameState_80050EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    game_state_update();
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

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static struct FadeCheck_EnterMap check_screen_fade_EnterMap(void) {
    struct FadeCheck_EnterMap fade;
    GUEST_CALL(IsScreenFadeActive);
    fade.fade_active = ZERO_FLAG(); /* Z set: a fade is still running */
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
    return !ZERO_FLAG(); /* Z clear: the flag is set */
}

/* register form: calls battle_resetStateForNewBattle_803F6B0 outside this file, which has no typed C interface yet */
static void call_sub_803F6B0(u32 arg) {
    R0 = arg;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
}

/* register form: calls setHalfword200AD06To180_803F500 outside this file, which has no typed C interface yet */
static void call_sub_803F500(void) {
    GUEST_CALL(setHalfword200AD06To180_803F500);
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
struct EnterMapExit enter_map(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r8, u32 entry_r9,
                              u32 entry_r11, u32 entry_r12) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    struct EnterMapExit out;

    /* While a screen fade is running, leave everything alone: the caller sees
     * the callee's registers and flags unchanged. */
    struct FadeCheck_EnterMap fade = check_screen_fade_EnterMap();
    if (fade.fade_active) {
        out.r0 = fade.leftover_r0;
        out.r1 = fade.leftover_r1;
        out.nz_value = 0; /* boolean answer: N clear, Z set */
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

    clear_event_flag_EnterMap(0x1731); /* EVENT_1731 */

    call_sub_803F6B0(0);
    call_sub_803F500();
    randomize_extra_toolkit_pointers();

    /* Re-read the current navi's stat boosts unless EVENT_1741 suppresses it. */
    if (!event_flag_test(0x1741)) {
        reload_cur_navi_stat_boosts_EnterMap();
    }

    GameState *game_state = eToolkit.GameStatePtr;

    init_map_state_8000FAC((uintptr_t)game_state);
    call_sub_80355EC();
    call_sub_8001172(0);

    /* Clear leftover interaction/coordination state from the previous map. */
    game_state->LMessageScriptIndex = 0;
    game_state->CoordInteractionValue = 0;
    game_state->LastInteractionValue = 0;
    game_state->FrameCountdown = 0;

    /* Drop all the temporary mode flags a cutscene/battle may have left set. */
    clear_event_flag_EnterMap(0x1719); /* EVENT_1719 */
    clear_event_flag_EnterMap(0x1701); /* EVENT_NPC_OBJECTS_DISABLED */
    clear_event_flag_EnterMap(0x1702); /* EVENT_NON_NPC_ANIMATION_LOCKED */
    clear_event_flag_EnterMap(0x1700); /* EVENT_1700 */
    clear_event_flag_EnterMap(0x1707); /* EVENT_PET_DISABLED */
    clear_event_flag_EnterMap(0x1739); /* EVENT_1739 */
    clear_event_flag_EnterMap(0x1732); /* EVENT_1732 */
    clear_event_flag_EnterMap(0x01BB); /* EVENT_1BB */

    trigger_update_for_internet_or_real_world();
    set_render_info_lcd_control(0x1740);

    /* Load the destination map's graphics and per-map tables. The group/number
     * bytes are re-read before each call, as the original does. */
    u8 map_group = game_state->MapGroup;
    u8 map_number = game_state->MapNumber;
    load_gfx_anims_for_map_group(map_group, map_number);

    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    map_lookup_map_id_by_group_and_number(map_group, map_number);

    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    call_map_8034B4C(map_group, map_number);

    map_group = game_state->MapGroup;
    enter_map_run_map_group(map_group);

    /* Leaving a map ends SlipRun mode and its follow-up flags. */
    clear_event_flag_EnterMap(0x173D); /* EVENT_IN_SLIPRUN_STATE */
    clear_event_flag_EnterMap(0x173E); /* EVENT_173E */
    clear_event_flag_EnterMap(0x173F); /* EVENT_173F */

    /* Start the fade-in from the parameters the caller stored, then reset them
     * for the next transition. */
    set_screen_fade_EnterMap(game_state->EnterMapFadeType, game_state->EnterMapFadeParam2);

    game_state->EnterMapFadeType = 8;
    game_state->EnterMapFadeParam2 = 0x10;

    /* Clear the warp-state byte. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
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
    struct EnterMapExit out = enter_map(R4, R5, R6, R7, R8, R9, R11, R12);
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void map_update_body(GameState *game_state, u32 entry_r4, u32 entry_r6, u32 entry_r7, u32 entry_r8, u32 entry_r9,
                     u32 entry_r11, u32 entry_r12) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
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
    map_update_body(G(GameState, R5), R4, R6, R7, R8, R9, R11, R12);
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void do_battle_init(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r8, u32 entry_r9, u32 entry_r11,
                    u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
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
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
}

Next battle_init_80052D8(void) {
    do_battle_init(R4, R5, R6, R7, R8, R9, R11, R12);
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
void finish_battle_and_enter_map(void) {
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
BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7);

/* HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap: 08005360-0800536E THUMB
 *   inputs:  r2 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 r6 r7 lr
 *   preserved: r4 r5 */

/* Runs one battle tick. While the tick reports a nonzero value the battle is
 * still going and nothing changes. On zero (battle over), sets the GameState
 * subsystem index to 0 so the game moves to the EnterMap subsystem next.
 * The battle_arg values are only carried through to the battle tick. */
void run_battle_step_and_maybe_enter_map(u32 battle_arg_2, u32 battle_arg_4, GameState *game_state, u32 battle_arg_6,
                                         u32 battle_arg_7, u32 battle_arg_8, u32 battle_arg_9, u32 battle_arg_11,
                                         u32 battle_arg_12) {
    BattleMainResult battle_step = battle_main((uintptr_t)game_state, battle_arg_8, battle_arg_9, battle_arg_11,
                                               battle_arg_12, battle_arg_2, battle_arg_4, battle_arg_6, battle_arg_7);
    if (battle_step.pauseFlag != 0) {
        return;
    }
    game_state->SubsystemIndex = 0; /* subsystem: enter map */
}

/* Thin adapter: the battle tick can leave the two preserved registers changed,
 * so they are held across the call. */
Next HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    run_battle_step_and_maybe_enter_map(R2, R4, G(GameState, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── overworld_owMap_renderAndTickSubsystems_800536E ── */
/* Sound ids for the early warp cue, selected by the GameState byte at +5
 * (ROM table hword_80053E0: 0xE7, 0xEC). */
static const u16 warp_entry_cues[2] = {0xE7, 0xEC};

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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void game_state_tick_inner(GameState *self, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    run_overworld_updates();

    if (!screen_fade_active()) {
        return;
    }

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
        if (variant <= 1) {
            play_sound_effect_sub_800536E(warp_entry_cues[variant]);
        }
    }
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void game_state_tick(GameState *self, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    game_state_tick_inner(self, entry_r4, entry_r6, entry_r7);
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
}

/* overworld_owMap_renderAndTickSubsystems_800536E(r5 = self) -> r8..r12 (left by the callees) */
Next overworld_owMap_renderAndTickSubsystems_800536E(void) {
    game_state_tick(G(GameState, R5), R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── scene_nextOrUpdate_80053E4 ── */
/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_dispatch(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA_sub_80053E4(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA_sub_80053E4(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4_sub_80053E4(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C_sub_80053E4(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4_sub_80053E4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98_sub_80053E4(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npc_draw_sprites(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298_sub_80053E4(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590_sub_80053E4(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934_sub_80053E4(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_event_callback(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool is_screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG(); /* Z set → fade active → original takes beq */
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_chatbox(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
static void call_free_objects(u32 type) {
    R0 = type;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls clearWorkBuffer_2011A40_80341AA outside this file, which has no typed C interface yet */
static void call_clear_work_buffer(void) {
    GUEST_CALL(clearWorkBuffer_2011A40_80341AA);
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void call_reset_all_graphics(u32 toolkit) {
    R7 = toolkit;
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void call_run_setup_step(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_sub_80053E4(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void call_zero_fill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void call_init_effect_state(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void call_zero_fill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void call_randomize_pointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void call_reload_navi_boosts(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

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
#define LCD_CTRL_32BIT 0xB5800040u

/* Per-frame scene update for the GameState dispatch table.
 * Runs NPC/sprite/event updates each frame; if a screen fade is active it
 * returns early. Otherwise it performs a full scene-transition reset:
 * frees objects, clears work buffers, sets the main jump table to step 8,
 * resets graphics, and configures the LCD for the next scene.
 *
 * Returns the final r5 value: the original gamestate pointer on the
 * fade-active path, or toolkit->gameStatePtr on the reset path. */
static u32 scene_update(u32 gamestate) {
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

    if (is_screen_fade_active()) {
        return gamestate;
    }

    /* Scene transition: clear the old scene and prepare the next */
    call_chatbox();
    call_free_objects(0x25);
    call_clear_work_buffer();

    /* Set main jump table index to 8 (next scene) */
    ST8((u32)(uintptr_t)eToolkit.MainJumptableIndexPtr, 8);

    call_reset_all_graphics((uintptr_t)&eToolkit);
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
    return (uintptr_t)eToolkit.GameStatePtr;
}

/* scene_nextOrUpdate_80053E4(r5 = gamestate, r10 = toolkit) -> r5 */
Next scene_nextOrUpdate_80053E4(void) {
    R5 = scene_update(R5);
    RETURN_TO_CALLER();
}

/* ── pet_menuUpdateAndHandleExit_8005462 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_map_name_sequence(void);
/* generated wrapper: mapName_runSequence_811EC50 calls its typed function run_map_name_sequence directly (C values, no guest registers) */
static inline void call_mapName_runSequence_811EC50(void) {
    run_map_name_sequence();
}

void dispatch_pet_menu_scene(void);
/* generated wrapper: dispatch_80339CC calls its typed function dispatch_pet_menu_scene directly (C values, no guest registers) */
static inline void call_dispatch_80339CC_pet_menuUpdateAndHandleExit_8005462(void) {
    dispatch_pet_menu_scene();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462
call_scenario_runEffectStateJumptable_80039AA_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_menuUpdateAndHandleExit_8005462){
        R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void dispatch_object_by_type(void);
/* generated wrapper: object_dispatchByType_8003AFA calls its typed function dispatch_object_by_type directly (C values, no guest registers) */
static inline void call_object_dispatchByType_8003AFA_pet_menuUpdateAndHandleExit_8005462(u32 unused_r4,
                                                                                          u32 unused_r6) {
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_menuUpdateAndHandleExit_8005462
call_owMapObject_renderAll_8003BF4_pet_menuUpdateAndHandleExit_8005462(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_menuUpdateAndHandleExit_8005462){R4, R5,  R6,  R7, R8,
                                                                                           R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_menuUpdateAndHandleExit_8005462(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_pet_menuUpdateAndHandleExit_8005462(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462
call_owMapObject_queueSprites_8004934_pet_menuUpdateAndHandleExit_8005462(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462){R2, R4, R5,  R6,  R7,
                                                                                              R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462
call_event_runArmedCallback_80024AE_pet_menuUpdateAndHandleExit_8005462(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462){R2, R4,  R5,  R6, R8,
                                                                                            R9, R10, R11, R12};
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

u32 zero_fill_toolkit_buffer(void);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e2009740(void) {
    zero_fill_toolkit_buffer();
}

void zero_fill_unk200f3a0_block(void);
/* generated wrapper: zeroFill_e200F3A0 calls its typed function zero_fill_unk200f3a0_block directly (C values, no guest registers) */
static inline void call_zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block();
}

typedef struct {
    u32 r4, r5;
} call_pet_prepareMenuOnReturn_811F6C0_result;
void prepare_menu_on_return(void);
/* register form: generated wrapper: pet_prepareMenuOnReturn_811F6C0 runs its typed function prepare_menu_on_return directly (the adapter's statements, no GUEST_CALL) */
static inline call_pet_prepareMenuOnReturn_811F6C0_result call_pet_prepareMenuOnReturn_811F6C0(void) {
    prepare_menu_on_return();
    return (call_pet_prepareMenuOnReturn_811F6C0_result){R4, R5};
}

typedef struct {
    u32 r3, r5, r8, r9, r10, r11, r12;
} call_mainState_resetGameAndGoto28_8005524_result_pet_menuUpdateAndHandleExit_8005462;
u32 reset_game_and_goto_main_state(u32 r4, u32 r5, u32 r6, u32 r7);
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 runs its typed function reset_game_and_goto_main_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_mainState_resetGameAndGoto28_8005524_result_pet_menuUpdateAndHandleExit_8005462
call_mainState_resetGameAndGoto28_8005524_pet_menuUpdateAndHandleExit_8005462(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9,
                                                                              u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    R1 = reset_game_and_goto_main_state(R4, R5, R6, R7);
    return (call_mainState_resetGameAndGoto28_8005524_result_pet_menuUpdateAndHandleExit_8005462){R3,  R5,  R8, R9,
                                                                                                  R10, R11, R12};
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

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_menuUpdateAndHandleExit_8005462(void) {
    hide_chatbox_visible();
}

typedef struct {
    GameState *r5;
    u32 r7, r8, r9, r10, r11, r12;
} call_ho_811ED1C_result;
/* register form: generated wrapper: ho_811ED1C has no typed C interface yet */
static inline call_ho_811ED1C_result call_ho_811ED1C(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ho_811ED1C);
    return (call_ho_811ED1C_result){G(GameState, R5), R7, R8, R9, R10, R11, R12};
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_pet_menuUpdateAndHandleExit_8005462(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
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

#define PETMENU_STATE_CLOSING    4 /* menu is closing: fade out, then go back to the overworld */
#define PETMENU_STATE_EXIT       8 /* menu is done: hand control back to the game state */
#define GAMESTATE_MODE_OVERWORLD 4

/* ClearEventFlagFromImmediate takes the flag split into a high byte (r0) and a low byte (r1) */
static void clear_event_flag_pet_menuUpdateAndHandleExit_8005462(u32 flag) {
    call_ClearEventFlagFromImmediate_pet_menuUpdateAndHandleExit_8005462(flag >> 8, flag & 0xFF);
}

/* One frame of the PET menu: run the menu, update and draw the world behind it,
 * then deal with the menu closing or exiting. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void pet_menu_update_and_handle_exit_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r9, u32 entry_r11,
                                                  u32 entry_r12) {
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
    call_owMapObject_queueSprites_8004934_result_pet_menuUpdateAndHandleExit_8005462 queued =
        call_owMapObject_queueSprites_8004934_pet_menuUpdateAndHandleExit_8005462();
    call_event_runArmedCallback_80024AE_result_pet_menuUpdateAndHandleExit_8005462 ev =
        call_event_runArmedCallback_80024AE_pet_menuUpdateAndHandleExit_8005462(queued.r4, queued.r6, queued.r7);

    u32 menuState = ePETMenuData[(A_byte_200DF21 - 0x200DF20)];

    /* Closing and the fade has finished (IsScreenFadeActive clears Z): reset and leave */
    if (menuState == PETMENU_STATE_CLOSING && !call_IsScreenFadeActive_pet_menuUpdateAndHandleExit_8005462()) {
        call_copyMemory_8001850_pet_menuUpdateAndHandleExit_8005462();
        call_zeroFill_e2009740();
        call_zeroFill_e200F3A0();
        call_pet_prepareMenuOnReturn_811F6C0_result ret = call_pet_prepareMenuOnReturn_811F6C0();
        call_mainState_resetGameAndGoto28_8005524_pet_menuUpdateAndHandleExit_8005462(
            ret.r4, ret.r5, ev.r6, A_ePETMenuData, ev.r9, ev.r11, ev.r12);
        call_TerminateGFXAnim(0x11);
        call_battle_resetEStructRecords_8046664_pet_menuUpdateAndHandleExit_8005462();
        call_chatbox_8040818_pet_menuUpdateAndHandleExit_8005462();
        return;
    }

    /* Run the menu itself */
    call_ho_811ED1C_result menu = call_ho_811ED1C(ev.r4, ev.r6, A_ePETMenuData);

    menuState = ePETMenuData[(A_byte_200DF21 - 0x200DF20)];
    if (menuState == PETMENU_STATE_CLOSING) {
        call_SetScreenFade_pet_menuUpdateAndHandleExit_8005462(0xC, 0x10); /* start the fade out */
        return;
    }
    if (menuState != PETMENU_STATE_EXIT) {
        return;
    }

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

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void pet_menu_update_and_handle_exit(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r9, u32 entry_r11,
                                     u32 entry_r12) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    pet_menu_update_and_handle_exit_inner(entry_r4, entry_r5, entry_r6, entry_r9, entry_r11, entry_r12);
    R5 = kept_r5;
}

/* pet_menuUpdateAndHandleExit_8005462(r5 = game state); r8-r12 are left as the callees set them.
 * The original pushes/pops r7, so it is restored here after the callees changed it. */
Next pet_menuUpdateAndHandleExit_8005462(void) {
    u32 saved_r7 = R7;
    pet_menu_update_and_handle_exit(R4, R5, R6, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── mainState_resetGameAndGoto28_8005524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5,
                                                                                             u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_mainState_resetGameAndGoto28_8005524(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result
call_RandomizeExtraToolkitPointers_mainState_resetGameAndGoto28_8005524(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result){R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 r4, u32 r5, u32 r6,
                                                                                               u32 r7, u32 r9, u32 r11,
                                                                                               u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){
        R2, R3, R4, R5, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Object types freed by the reset (passed in r0 by the original). */
#define OBJECT_TYPES_TO_FREE 0x21
/* Main jumptable index for the state the game moves to after a reset. */
#define MAIN_STATE_AFTER_RESET 0x28

/* Resets object, graphics, scenario and effect state, then points the main jumptable index at
 * MAIN_STATE_AFTER_RESET. The other output registers are left by the callees' wrappers, so they are
 * not returned here. */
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
    call_reloadCurNaviStatBoosts_813c3ac_result reloaded = call_reloadCurNaviStatBoosts_813c3ac(
        randomized.r4, randomized.r5, randomized.r6, randomized.r7, freed.r9, freed.r11, freed.r12);

    /* Write the next main state through the toolkit's jumptable index pointer. */
    Toolkit *toolkit = reloaded.r10;
    u8 *jumptable_index_ptr = toolkit->MainJumptableIndexPtr;
    *jumptable_index_ptr = MAIN_STATE_AFTER_RESET;

    return MAIN_STATE_AFTER_RESET;
}

/* mainState_resetGameAndGoto28_8005524 (0x08005524): thin adapter. */
Next mainState_resetGameAndGoto28_8005524(void) {
    reset_game_and_goto_main_state(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── gameState_runFrameAndTeardownOnFadeEnd_800555A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_sub_800555A;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_sub_800555A call_dispatch_80339CC_sub_800555A(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A
call_scenario_runEffectStateJumptable_80039AA_sub_800555A(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result_sub_800555A;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_sub_800555A call_object_dispatchByType_8003AFA_sub_800555A(
    u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_sub_800555A;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_sub_800555A call_owMapObject_renderAll_8003BF4_sub_800555A(
    void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_sub_800555A(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_sub_800555A(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_sub_800555A;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_sub_800555A
call_owMapObject_queueSprites_8004934_sub_800555A(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_sub_800555A){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_sub_800555A;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_sub_800555A call_event_runArmedCallback_80024AE_sub_800555A(
    u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_sub_800555A){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_800555A(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r5;
} call_chatbox_8040818_result_sub_800555A;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_800555A call_chatbox_8040818_sub_800555A(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_800555A){R5};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A call_FreeAllObjectsOfSpecifiedTypes_sub_800555A(
    u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_sub_800555A;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_sub_800555A call_RandomizeExtraToolkitPointers_sub_800555A(
    void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_sub_800555A){R1, R2, R4,           R5,
                                                                   R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9, r10, r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_sub_800555A;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_sub_800555A call_reloadCurNaviStatBoosts_813c3ac_sub_800555A(
    u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_sub_800555A){
        R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Main jumptable state entered once the overworld has been torn down. */
#define MAIN_STATE_AFTER_TEARDOWN 0x24
/* Argument to FreeAllObjectsOfSpecifiedTypes: which object types to free. */
#define TEARDOWN_OBJECT_TYPES 0x21

/* One frame of this game state: run the scenario, objects and sprite drawing.
 * While IsScreenFadeActive leaves Z clear, also free the scene and switch the
 * main jumptable to its next state. r8-r12 are left as the callees leave them. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void update_frame_and_teardown_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                            u32 entry_r11, u32 entry_r12) {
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

    if (call_IsScreenFadeActive_sub_800555A()) {
        return;
    }

    /* Tear down the scene and reset its systems. */
    call_chatbox_8040818_result_sub_800555A chatbox = call_chatbox_8040818_sub_800555A();
    call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A freed = call_FreeAllObjectsOfSpecifiedTypes_sub_800555A(
        TEARDOWN_OBJECT_TYPES, event.r4, chatbox.r5, event.r6, event.r7);
    call_npc_clearOverworldNpcStateWord_8004702_sub_800555A();
    call_resetAllGraphicsState_8005F40_sub_800555A();
    call_runSetupStepAndClearWorkArea_8005F6C_sub_800555A();
    call_sprite_initBattleFadeGfxState_80027C4_sub_800555A();
    call_zeroFill_80024A2_sub_800555A();
    call_scenario_initEffectState_8003962_sub_800555A();
    call_zeroFill_8003AB2_sub_800555A();
    call_RandomizeExtraToolkitPointers_result_sub_800555A randomized = call_RandomizeExtraToolkitPointers_sub_800555A();
    call_reloadCurNaviStatBoosts_813c3ac_sub_800555A(randomized.r4, randomized.r5, randomized.r6, randomized.r7,
                                                     freed.r9, freed.r11, freed.r12);

    ST8((u32)(uintptr_t)eToolkit.MainJumptableIndexPtr, MAIN_STATE_AFTER_TEARDOWN);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_frame_and_teardown(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                               u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    update_frame_and_teardown_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

Next gameState_runFrameAndTeardownOnFadeEnd_800555A(void) {
    update_frame_and_teardown(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── gamestate_runOverworldSceneStep_80055CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE
call_dispatch_80339CC_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE){R4, R5,  R6,  R7, R8,
                                                                                  R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE
call_scenario_runEffectStateJumptable_80039AA_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE){
        R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result_gamestate_runOverworldSceneStep_80055CE;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result_gamestate_runOverworldSceneStep_80055CE
call_object_dispatchByType_8003AFA_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result_gamestate_runOverworldSceneStep_80055CE){R4, R5,  R6,  R7, R8,
                                                                                               R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE
call_owMapObject_renderAll_8003BF4_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE){R4, R5,  R6,  R7, R8,
                                                                                               R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_gamestate_runOverworldSceneStep_80055CE(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_gamestate_runOverworldSceneStep_80055CE(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE
call_owMapObject_queueSprites_8004934_gamestate_runOverworldSceneStep_80055CE(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE){
        R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE
call_event_runArmedCallback_80024AE_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE){R2, R4, R5,  R6,  R7,
                                                                                                R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gamestate_runOverworldSceneStep_80055CE(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r5;
} call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE
call_chatbox_8040818_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE){R5};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE
call_FreeAllObjectsOfSpecifiedTypes_gamestate_runOverworldSceneStep_80055CE(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE){R4, R5,  R6,  R7, R8,
                                                                                                R9, R10, R11, R12};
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE
call_RandomizeExtraToolkitPointers_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE
call_reloadCurNaviStatBoosts_813c3ac_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9,
                                                                             u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE){
        R2, R3, R4, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Overworld scene step: run the per-frame update and draw chain, then, unless the
 * screen-fade check sets Z (beq locret), reset the scene and set the main
 * jumptable state to 0x44. Returns the r8..r12 the original leaves behind. */

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static OverworldStepRegs overworld_scene_step_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7,
                                                    u32 entry_r9, u32 entry_r11, u32 entry_r12) {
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
    armed =
        call_event_runArmedCallback_80024AE_gamestate_runOverworldSceneStep_80055CE(queued.r4, queued.r6, queued.r7);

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
    freed = call_FreeAllObjectsOfSpecifiedTypes_gamestate_runOverworldSceneStep_80055CE(0x21, armed.r4, chatbox.r5,
                                                                                        armed.r6, armed.r7);
    call_npc_clearOverworldNpcStateWord_8004702_gamestate_runOverworldSceneStep_80055CE();
    call_resetAllGraphicsState_8005F40_gamestate_runOverworldSceneStep_80055CE();
    call_runSetupStepAndClearWorkArea_8005F6C_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_initBattleFadeGfxState_80027C4_gamestate_runOverworldSceneStep_80055CE();
    call_zeroFill_80024A2_gamestate_runOverworldSceneStep_80055CE();
    call_scenario_initEffectState_8003962_gamestate_runOverworldSceneStep_80055CE();
    call_zeroFill_8003AB2_gamestate_runOverworldSceneStep_80055CE();
    extra = call_RandomizeExtraToolkitPointers_gamestate_runOverworldSceneStep_80055CE();
    reloaded = call_reloadCurNaviStatBoosts_813c3ac_gamestate_runOverworldSceneStep_80055CE(
        extra.r4, extra.r5, extra.r6, extra.r7, freed.r9, freed.r11, freed.r12);

    /* Set the main jumptable state to 0x44 through the toolkit's pointer.
     * (The original's load of the game-state pointer into r5 is dead and omitted.) */
    toolkit = reloaded.r10;
    ST8((u32)(uintptr_t)toolkit->MainJumptableIndexPtr, 0x44);

    out.r8 = reloaded.r8;
    out.r9 = reloaded.r9;
    out.r10 = (u32)(uintptr_t)reloaded.r10;
    out.r11 = reloaded.r11;
    out.r12 = reloaded.r12;
    return out;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
OverworldStepRegs overworld_scene_step(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                       u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    OverworldStepRegs closed_result =
        overworld_scene_step_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
    return closed_result;
}

Next gamestate_runOverworldSceneStep_80055CE(void) {
    OverworldStepRegs out = overworld_scene_step(R4, R5, R6, R7, R9, R11, R12);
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static struct ScenarioRestartResult restart_scenario_inner(u32 r5_in, u32 r7_in, u32 entry_r4, u32 entry_r6,
                                                           u32 entry_r9, u32 entry_r11, u32 entry_r12) {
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
    GameState *game_state = eToolkit.GameStatePtr;
    u32 main_jumptable_index = (u32)(uintptr_t)eToolkit.MainJumptableIndexPtr;
    ST8(main_jumptable_index, MAIN_STATE_SCENARIO_RESTART);

    res.r0 = main_jumptable_index;
    res.r1 = MAIN_STATE_SCENARIO_RESTART;
    res.r5 = (uintptr_t)game_state;
    res.r7 = (u32)(uintptr_t)&eToolkit;
    res.nz_operand = MAIN_STATE_SCENARIO_RESTART; /* mov r1,#0x2C leaves N clear, Z clear */
    return res;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
struct ScenarioRestartResult restart_scenario(u32 r5_in, u32 r7_in, u32 entry_r4, u32 entry_r6, u32 entry_r9,
                                              u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = r5_in;
    R6 = entry_r6;
    R7 = r7_in;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    struct ScenarioRestartResult closed_result =
        restart_scenario_inner(r5_in, r7_in, entry_r4, entry_r6, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
    return closed_result;
}

/* scenario_finalizeFrameOrRestart_8005642: (r10 = toolkit, r5/r7 = live across the call) -> r0 r1 r5 r7, nz */
Next scenario_finalizeFrameOrRestart_8005642(void) {
    struct ScenarioRestartResult res = restart_scenario(R5, R7, R4, R6, R9, R11, R12);
    R0 = res.r0;
    R1 = res.r1;
    R5 = res.r5;
    R7 = res.r7;
    SET_FLAGS_NZ(res.nz_operand);
    RETURN_TO_CALLER();
}

/* ── gameState_tickFrameAndHandleFadeTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition
call_dispatch_80339CC_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition
call_scenario_runEffectStateJumptable_80039AA_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition){
        R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result_gameState_tickFrameAndHandleFadeTransition;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result_gameState_tickFrameAndHandleFadeTransition
call_object_dispatchByType_8003AFA_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result_gameState_tickFrameAndHandleFadeTransition){R4, R5,  R6,  R7, R8,
                                                                                                  R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition
call_owMapObject_renderAll_8003BF4_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition){R4, R5,  R6,  R7, R8,
                                                                                                  R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_gameState_tickFrameAndHandleFadeTransition(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_gameState_tickFrameAndHandleFadeTransition(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition
call_owMapObject_queueSprites_8004934_gameState_tickFrameAndHandleFadeTransition(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition){
        R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition
call_event_runArmedCallback_80024AE_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition){
        R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gameState_tickFrameAndHandleFadeTransition(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r5;
} call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition
call_chatbox_8040818_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition){R5};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition
call_FreeAllObjectsOfSpecifiedTypes_gameState_tickFrameAndHandleFadeTransition(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition){R4, R5,  R6,  R7, R8,
                                                                                                   R9, R10, R11, R12};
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition
call_RandomizeExtraToolkitPointers_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition
call_reloadCurNaviStatBoosts_813c3ac_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9,
                                                                                u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition){
        R2, R3, R4, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define OBJECT_TYPES_TO_FREE_gameState_tickFrameAndHandleFadeTransition 0x21
#define MAIN_STATE_AFTER_FADE                                           0x34

/* Run one overworld frame (effects, objects, NPCs, sprites, armed event callback).
 * When the screen fade check reports Z clear, tear down the overworld and
 * graphics state and move the main jumptable on to its next state. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void tick_frame_and_handle_fade_transition_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7,
                                                        u32 entry_r9, u32 entry_r11, u32 entry_r12) {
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

    if (call_IsScreenFadeActive_gameState_tickFrameAndHandleFadeTransition()) {
        return;
    }

    /* Tear down objects, NPC state, graphics and effect work areas. */
    call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition chatbox =
        call_chatbox_8040818_gameState_tickFrameAndHandleFadeTransition();
    call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition freed =
        call_FreeAllObjectsOfSpecifiedTypes_gameState_tickFrameAndHandleFadeTransition(
            OBJECT_TYPES_TO_FREE_gameState_tickFrameAndHandleFadeTransition, event.r4, chatbox.r5, event.r6, event.r7);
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
        call_reloadCurNaviStatBoosts_813c3ac_gameState_tickFrameAndHandleFadeTransition(
            randomized.r4, randomized.r5, randomized.r6, randomized.r7, freed.r9, freed.r11, freed.r12);

    /* Switch the main loop to the post-fade state. */
    u8 *main_index_ptr = reloaded.r10->MainJumptableIndexPtr;
    *main_index_ptr = MAIN_STATE_AFTER_FADE;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void tick_frame_and_handle_fade_transition(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                           u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    tick_frame_and_handle_fade_transition_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

Next gameState_tickFrameAndHandleFadeTransition(void) {
    tick_frame_and_handle_fade_transition(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── start_reloadDuringFadeTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_start_reloadDuringFadeTick call_dispatch_80339CC_start_reloadDuringFadeTick(
    void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_start_reloadDuringFadeTick){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick
call_scenario_runEffectStateJumptable_80039AA_start_reloadDuringFadeTick(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                             R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_start_reloadDuringFadeTick
call_object_dispatchByType_8003AFA_start_reloadDuringFadeTick(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                  R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick
call_owMapObject_renderAll_8003BF4_start_reloadDuringFadeTick(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                  R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_start_reloadDuringFadeTick(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_start_reloadDuringFadeTick(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick
call_owMapObject_queueSprites_8004934_start_reloadDuringFadeTick(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick){R2, R4, R5,  R6,  R7,
                                                                                     R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick
call_event_runArmedCallback_80024AE_start_reloadDuringFadeTick(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_start_reloadDuringFadeTick){R2, R4, R5,  R6,  R7,
                                                                                   R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
} call_IsScreenFadeActive_result_start_reloadDuringFadeTick;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_start_reloadDuringFadeTick
call_IsScreenFadeActive_start_reloadDuringFadeTick(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_start_reloadDuringFadeTick){result, 1, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_start_reloadDuringFadeTick(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick
call_FreeAllObjectsOfSpecifiedTypes_start_reloadDuringFadeTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                   R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_start_reloadDuringFadeTick(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_start_reloadDuringFadeTick(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick
call_RandomizeExtraToolkitPointers_start_reloadDuringFadeTick(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9, r10, r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_start_reloadDuringFadeTick
call_reloadCurNaviStatBoosts_813c3ac_start_reloadDuringFadeTick(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11,
                                                                u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_start_reloadDuringFadeTick){
        R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Per-frame update during a screen fade. The fade is checked after the scene update.
 * If the fade is not active, the tick ends early. Otherwise the battle graphics and
 * the toolkit's main-jumptable index are reset to 0x3C. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void reload_during_fade_tick_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                          u32 entry_r11, u32 entry_r12) {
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
    call_event_runArmedCallback_80024AE_start_reloadDuringFadeTick(queued.r4, queued.r6, queued.r7);

    /* Stop here unless the screen fade is inactive (Z set). */
    call_IsScreenFadeActive_result_start_reloadDuringFadeTick fade =
        call_IsScreenFadeActive_start_reloadDuringFadeTick();
    if (fade.z) {
        /* Z is set and N is taken as clear, as for a zero compare. */
        return;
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
    call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick extra =
        call_RandomizeExtraToolkitPointers_start_reloadDuringFadeTick();
    call_reloadCurNaviStatBoosts_813c3ac_start_reloadDuringFadeTick(extra.r4, extra.r5, extra.r6, extra.r7, freed.r9,
                                                                    freed.r11, freed.r12);

    /* Read the toolkit's game state and jumptable index, then set the index to 0x3C. */
    u32 mainJumptableIndexPtr = (u32)(uintptr_t)eToolkit.MainJumptableIndexPtr;
    ST8(mainJumptableIndexPtr, 0x3C);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void reload_during_fade_tick(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                             u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    reload_during_fade_tick_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* start_reloadDuringFadeTick: 0800572C-080057A0 THUMB, bn6f asm00_1.s:5227 */
Next start_reloadDuringFadeTick(void) {
    reload_during_fade_tick(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── pet_tickSceneAndReloadOnFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade
call_dispatch_80339CC_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade
call_scenario_runEffectStateJumptable_80039AA_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                               R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_pet_tickSceneAndReloadOnFade
call_object_dispatchByType_8003AFA_pet_tickSceneAndReloadOnFade(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                    R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade
call_owMapObject_renderAll_8003BF4_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                    R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_tickSceneAndReloadOnFade(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_pet_tickSceneAndReloadOnFade(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade
call_owMapObject_queueSprites_8004934_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade){R2, R4, R5,  R6,  R7,
                                                                                       R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade
call_event_runArmedCallback_80024AE_pet_tickSceneAndReloadOnFade(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_pet_tickSceneAndReloadOnFade){R2, R4, R5,  R6,  R7,
                                                                                     R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
} call_IsScreenFadeActive_result;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive_pet_tickSceneAndReloadOnFade(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result){result, 1, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_tickSceneAndReloadOnFade(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade
call_FreeAllObjectsOfSpecifiedTypes_pet_tickSceneAndReloadOnFade(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_pet_tickSceneAndReloadOnFade(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_pet_tickSceneAndReloadOnFade(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade
call_RandomizeExtraToolkitPointers_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9, r10, r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_pet_tickSceneAndReloadOnFade
call_reloadCurNaviStatBoosts_813c3ac_pet_tickSceneAndReloadOnFade(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11,
                                                                  u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_pet_tickSceneAndReloadOnFade){
        R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Runs one frame of the pet scene. Once the screen fade is in progress,
 * resets the scene state and reloads it through the main jumptable. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void tick_scene_and_reload_on_fade_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                                u32 entry_r11, u32 entry_r12) {
    call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade scenario;
    call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade queue;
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
    call_event_runArmedCallback_80024AE_pet_tickSceneAndReloadOnFade(queue.r4, queue.r6, queue.r7);

    /* Z set: no fade in progress, so nothing to reload this frame. */
    fade = call_IsScreenFadeActive_pet_tickSceneAndReloadOnFade();
    if (fade.z) {
        return;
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
    call_reloadCurNaviStatBoosts_813c3ac_pet_tickSceneAndReloadOnFade(
        toolkit_extra.r4, toolkit_extra.r5, toolkit_extra.r6, toolkit_extra.r7, freed.r9, freed.r11, freed.r12);

    jumptable_index_ptr = LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr);
    ST8(jumptable_index_ptr, 0x40);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void tick_scene_and_reload_on_fade(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                                   u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    tick_scene_and_reload_on_fade_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* pet_tickSceneAndReloadOnFade: r10 = toolkit, no other inputs read. */
Next pet_tickSceneAndReloadOnFade(void) {
    tick_scene_and_reload_on_fade(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── mainState_runFrame_8005814 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result call_dispatch_80339CC_mainState_runFrame_8005814(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result call_scenario_runEffectStateJumptable_80039AA(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result call_object_dispatchByType_8003AFA(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result call_owMapObject_renderAll_8003BF4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98(void) {
    init_frame_palette_group_record();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_npc_drawSprites_800467C_result;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result call_npc_drawSprites_800467C_mainState_runFrame_8005814(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result;
u32 queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result call_owMapObject_queueSprites_8004934(void) {
    R2 = queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result call_event_runArmedCallback_80024AE_mainState_runFrame_8005814(
    u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5;
} call_sub_811F6E0_result;
void init_pet_menu(void);
/* register form: generated wrapper: petMenu_openSubmenuAndSaveMapGroup_811F6E0 runs its typed function init_pet_menu directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_811F6E0_result call_sub_811F6E0(void) {
    init_pet_menu();
    return (call_sub_811F6E0_result){R4, R5};
}

typedef struct {
    u32 r1, r2, r3, r5, r8, r9, r10, r11, r12;
} call_mainState_resetGameAndGoto28_8005524_result;
u32 reset_game_and_goto_main_state(u32 r4, u32 r5, u32 r6, u32 r7);
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 runs its typed function reset_game_and_goto_main_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_mainState_resetGameAndGoto28_8005524_result call_mainState_resetGameAndGoto28_8005524(
    u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    R1 = reset_game_and_goto_main_state(R4, R5, R6, R7);
    return (call_mainState_resetGameAndGoto28_8005524_result){R1, R2, R3, R5, R8, R9, R10, R11, R12};
}

/* Registers the frame loop hands back to its caller. */

/* One frame of the main state. Each callee's returned registers are carried
 * into the next call, as the original leaves them in r4-r12. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static FrameRegs mainState_runFrame_inner(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r10, u32 r11, u32 r12) {
    u32 r8 = 0; /* not an input; every full-return call below sets it */

    /* Update the world, effects, and objects. */
    {
        call_dispatch_80339CC_result s = call_dispatch_80339CC_mainState_runFrame_8005814();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    {
        call_scenario_runEffectStateJumptable_80039AA_result s = call_scenario_runEffectStateJumptable_80039AA();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    {
        call_object_dispatchByType_8003AFA_result s = call_object_dispatchByType_8003AFA(r4, r6);
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }

    /* Render the map and sprites for this frame. */
    call_sprite_setRenderFlushState_80027B4();
    call_sprite_resetPaletteCount_800286C();
    {
        call_owMapObject_renderAll_8003BF4_result s = call_owMapObject_renderAll_8003BF4();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    call_scene_perFrame_paletteGroupRecordInit_8003E98();
    {
        call_npc_drawSprites_800467C_result s = call_npc_drawSprites_800467C_mainState_runFrame_8005814();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    call_sprite_finalizeBattleSpriteGroupQueue_8004298();
    call_sprite_finishGroup_8004590();
    {
        call_owMapObject_queueSprites_8004934_result s = call_owMapObject_queueSprites_8004934();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    {
        call_event_runArmedCallback_80024AE_result s =
            call_event_runArmedCallback_80024AE_mainState_runFrame_8005814(r4, r6, r7);
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }

    /* While a screen fade runs, the chatbox and the map-reset path also run. */
    if (!call_IsScreenFadeActive()) {
        call_chatbox_8040818();
        {
            call_sub_811F6E0_result s = call_sub_811F6E0();
            r4 = s.r4;
            r5 = s.r5;
        }
        {
            call_mainState_resetGameAndGoto28_8005524_result s =
                call_mainState_resetGameAndGoto28_8005524(r4, r5, r6, r7, r9, r11, r12);
            r8 = s.r8;
            r9 = s.r9;
            r10 = s.r10;
            r11 = s.r11;
            r12 = s.r12;
        }
    }

    return (FrameRegs){r8, r9, r10, r11, r12};
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
FrameRegs mainState_runFrame(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r10, u32 r11, u32 r12) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    FrameRegs closed_result = mainState_runFrame_inner(r4, r5, r6, r7, r9, r10, r11, r12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    return closed_result;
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
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset
call_dispatch_80339CC_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset
call_scenario_runEffectStateJumptable_80039AA_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                                R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline call_object_dispatchByType_8003AFA_result_pet_perFrameTickWithFadeReset
call_object_dispatchByType_8003AFA_pet_perFrameTickWithFadeReset(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
    return (call_object_dispatchByType_8003AFA_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset
call_owMapObject_renderAll_8003BF4_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_perFrameTickWithFadeReset(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_pet_perFrameTickWithFadeReset(void) {
    draw_npc_sprites();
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

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset
call_owMapObject_queueSprites_8004934_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset){R2, R4, R5,  R6,  R7,
                                                                                        R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset
call_event_runArmedCallback_80024AE_pet_perFrameTickWithFadeReset(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_pet_perFrameTickWithFadeReset){R2, R4, R5,  R6,  R7,
                                                                                      R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
} call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset
call_IsScreenFadeActive_pet_perFrameTickWithFadeReset(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset){result, 1, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_perFrameTickWithFadeReset(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset
call_FreeAllObjectsOfSpecifiedTypes_pet_perFrameTickWithFadeReset(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                      R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_pet_perFrameTickWithFadeReset(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_pet_perFrameTickWithFadeReset(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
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

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset
call_RandomizeExtraToolkitPointers_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9, r10, r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_pet_perFrameTickWithFadeReset
call_reloadCurNaviStatBoosts_813c3ac_pet_perFrameTickWithFadeReset(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11,
                                                                   u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_pet_perFrameTickWithFadeReset){
        R2, R3, R4, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Object-type mask freed when a screen fade resets the scene (FreeAllObjectsOfSpecifiedTypes argument). */
#define FADE_RESET_OBJECT_TYPES 0x21u
/* Main jumptable index written when a fade reset finishes. */
#define FADE_RESET_MAIN_STATE 0x50u

/* Values the adapter writes back. */

/* Runs one frame of the overworld/battle pipeline. Otherwise it resets the scene and graphics state
 * and requests the fade-reset main state. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void pet_tickWithFadeReset_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                        u32 entry_r11, u32 entry_r12) {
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
    call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset queued =
        call_owMapObject_queueSprites_8004934_pet_perFrameTickWithFadeReset();
    call_event_runArmedCallback_80024AE_pet_perFrameTickWithFadeReset(queued.r4, queued.r6, queued.r7);

    /* Nothing more to do unless a screen fade is running. */
    call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset fade =
        call_IsScreenFadeActive_pet_perFrameTickWithFadeReset();
    if (fade.z) {
        return;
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
    call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset extra =
        call_RandomizeExtraToolkitPointers_pet_perFrameTickWithFadeReset();
    call_reloadCurNaviStatBoosts_813c3ac_pet_perFrameTickWithFadeReset(extra.r4, extra.r5, extra.r6, extra.r7, freed.r9,
                                                                       freed.r11, freed.r12);

    /* Ask the main state machine to switch to the fade-reset state. */
    u32 jumptableIndexPtr = (u32)(uintptr_t)eToolkit.MainJumptableIndexPtr;
    ST8(jumptableIndexPtr, FADE_RESET_MAIN_STATE);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void pet_tickWithFadeReset(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                           u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    pet_tickWithFadeReset_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* pet_perFrameTickWithFadeReset: 0800585A-080058D0 THUMB */
Next pet_perFrameTickWithFadeReset(void) {
    pet_tickWithFadeReset(R4, R5, R6, R7, R9, R11, R12);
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
 * handler matching the warp's type is started.
 *
 * The warp's type byte is a byte offset into the handler table, so warp types
 * 0,4,8,...,0x20 select its nine entries:
 *   0x00 fade to black warp
 *   0x04 fade to white warp
 *   0x08 jack out anim, fade to black, fade from black, jack in anim,
 *        walk in direction
 *   0x0C jack out anim, auto camera scroll to another area in the same map,
 *        jack in anim, walk in direction
 *   0x10 jack out warp
 *   0x14 levbus warp
 *   0x18 underground warp
 *   0x1C like 0x00, but with a delay + plays a hardcoded sound
 *   0x20 same as above, different delay
 * ------------------------------------------------------------------------- */

OwBusyQuery owPlayer_queryBusy(void);
u32 read_warp_state(void);
PetMenuFlagTest test_pet_menu_flag(u32 mask);
u32 screen_fade_active_flag(void);
u32 cutscene_script_position(void);
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);
EventFlagByte story_flag_test(u32 flag);
void gameState_beginEndingSequence(GameState *game_state);
void set_event_flags_and_fade_out(u8 *game_state);
void start_map_warp_cutscene(void);
void start_in_map_warp_cutscene(void);
void ow_startJackOutMapEnterCutscene_impl(void);
void start_beast_sp_cutscene(void);
void start_cutscene_with_flag_swap(void);
void start_events_and_fade_body(GameState *state);
void fade_to_overworld_after_event(GameState *state);

enum {
    /* oGameState_SubsystemIndex value while the map update gamestate is running. */
    SUBSYSTEM_ON_MAP_UPDATE = 4,
    /* Highest warp trigger value the coordinate check may report. */
    WARP_TRIGGER_MAX = 0xF,
    /* PET menu data flag that must be clear for a warp to start. */
    PET_MENU_FLAG_BLOCKS_WARP = 1
};

/* Warp types: byte offsets of the handlers in the warp cutscene table. */
enum {
    WARP_TYPE_ENDING_SEQUENCE = 0x00,
    WARP_TYPE_FADE_TO_WHITE = 0x04,
    WARP_TYPE_ON_MAP = 0x08,
    WARP_TYPE_IN_MAP = 0x0C,
    WARP_TYPE_JACK_OUT = 0x10,
    WARP_TYPE_LEVBUS = 0x14,
    WARP_TYPE_UNDERGROUND = 0x18,
    WARP_TYPE_DELAYED_FADE_WITH_SOUND = 0x1C,
    WARP_TYPE_FADE_AFTER_EVENT = 0x20
};

/* Start the cutscene that belongs to a warp type. */
static void start_warp_cutscene(u32 warp_type, GameState *game_state) {
    switch (warp_type) {
    case WARP_TYPE_ENDING_SEQUENCE:
        gameState_beginEndingSequence(game_state);
        break;
    case WARP_TYPE_FADE_TO_WHITE:
        set_event_flags_and_fade_out((u8 *)game_state);
        break;
    case WARP_TYPE_ON_MAP:
        start_map_warp_cutscene();
        break;
    case WARP_TYPE_IN_MAP:
        start_in_map_warp_cutscene();
        break;
    case WARP_TYPE_JACK_OUT:
        ow_startJackOutMapEnterCutscene_impl();
        break;
    case WARP_TYPE_LEVBUS:
        start_beast_sp_cutscene();
        break;
    case WARP_TYPE_UNDERGROUND:
        start_cutscene_with_flag_swap();
        break;
    case WARP_TYPE_DELAYED_FADE_WITH_SOUND:
        start_events_and_fade_body(game_state);
        break;
    case WARP_TYPE_FADE_AFTER_EVENT:
        fade_to_overworld_after_event(game_state);
        break;
    default: /* not a warp type in the table */
        break;
    }
}

/* Check the player's position against the map's warp triggers and start the matching warp
 * cutscene when one fires. */
static void check_map_warp_start(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    /* Warp triggers are only honoured while the on-map-update gamestate is active. */
    if (game_state->SubsystemIndex != SUBSYSTEM_ON_MAP_UPDATE) {
        return;
    }

    /* Bail out while anything else rules out starting a warp. */
    if (owPlayer_queryBusy().busy != 0) {
        return;
    }
    if (read_warp_state() != 0) {
        return;
    }
    if (test_pet_menu_flag(PET_MENU_FLAG_BLOCKS_WARP).result != 0) {
        return;
    }
    if (screen_fade_active_flag() == 1) {
        return;
    }
    if (cutscene_script_position() != 0) {
        return;
    }

    /* Which warp trigger, if any, is the player standing on? */
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    s32 warp_index = find_coordinate_trigger((Rec_check_player_interaction_coords *)&player->Coords).result;
    if (warp_index < 1 || warp_index > WARP_TRIGGER_MAX) {
        return;
    }

    /* Each trigger has a "warp seen" flag; ignore warps already taken. */
    EventFlagByte seen = story_flag_test(EVENT_16F0 + warp_index);
    if ((seen.value & seen.mask) != 0) {
        return;
    }

    /* Arm the warp in the shared warp state block. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    warp->WarpState = 1;
    warp->WarpIndex = warp_index;
    warp->MapGroupTransitionType = 0;

    /* Hand control to the cutscene for this warp's type.  Triggers count from 1. */
    WarpDataEntry *warp_data = &warp->WarpDataPtr[warp_index - 1];
    start_warp_cutscene(warp_data->header.unk_02, game_state);
}

/* owMap_checkWarpTrigger_80058D0(r10 = toolkit)
 * r5 is preserved, and r8, r9 and r12 end as they were at entry. */
Next owMap_checkWarpTrigger_80058D0(void) {
    u32 object = R5, high8 = R8, high9 = R9, high12 = R12;
    check_map_warp_start();
    R5 = object;
    R8 = high8;
    R9 = high9;
    R12 = high12;
    RETURN_TO_CALLER();
}

/* ── gameState_beginEndingSequence_800596C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0, 0, 0);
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

#define SUBSYSTEM_OVERWORLD_RENDER 0x10 /* picked up by cbGameState_80050EC */
#define FADE_ARG_0                 0xC
#define FADE_ARG_1                 0x10

/* Event flags are passed as two bytes: a shared high byte and a per-event low byte. */
#define ENDING_EVENT_HIGH_BYTE 0x17
#define EVENT_1703_LOW_BYTE    3
#define EVENT_1738_LOW_BYTE    0x38

void gameState_beginEndingSequence(GameState *game_state) {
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
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_gamestate_setEventFlagsAndFadeOut(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738_gamestate_setEventFlagsAndFadeOut(void) {
    tick_countdown_table();
}

enum {
    /* The two story flags set on leaving for the overworld map, each given as high and low byte. */
    WARP_EVENT_FLAG_HIGH = 0x17,
    WARP_EVENT_FLAG_FIRST_LOW = 0x03,
    WARP_EVENT_FLAG_SECOND_LOW = 0x38,

    /* Screen fade-out started here: fade type and step per frame. */
    WARP_FADE_OUT_TYPE = 4,
    WARP_FADE_OUT_STEP = 0x10,

    /* Subsystem index for the overworld map (run by overworld_owMap_renderAndTickSubsystems_800536E). */
    OVERWORLD_MAP_SUBSYSTEM = 0x10
};

/* Set two event flags, start the screen fade-out, tick the countdown-timer table, and switch the game state
 * to the overworld map subsystem. */
void set_event_flags_and_fade_out(u8 *game_state) {
    call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(WARP_EVENT_FLAG_HIGH, WARP_EVENT_FLAG_FIRST_LOW);
    call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(WARP_EVENT_FLAG_HIGH, WARP_EVENT_FLAG_SECOND_LOW);
    call_SetScreenFade_gamestate_setEventFlagsAndFadeOut(WARP_FADE_OUT_TYPE, WARP_FADE_OUT_STEP);
    call_timer_tickCountdownTable_8035738_gamestate_setEventFlagsAndFadeOut();
    *game_state = OVERWORLD_MAP_SUBSYSTEM;
}

/* gamestate_setEventFlagsAndFadeOut: r5 = GameState pointer. */
Next gamestate_setEventFlagsAndFadeOut(void) {
    set_event_flags_and_fade_out(G(u8, R5));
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

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_map_onMapWarpCutscene_80059B4(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Map-warp cutscene setup: clear EVENT_1703, set EVENT_1738, then start the
 * on-warp cutscene script with param 0. Returns nothing. */
#define EVENT_1703_HI 0x17 /* movflag EVENT_1703: r0 */
#define EVENT_1703_LO 3    /* movflag EVENT_1703: r1 */
#define EVENT_1738_HI 0x17 /* movflag EVENT_1738: r0 */
#define EVENT_1738_LO 0x38 /* movflag EVENT_1738: r1 */

void start_map_warp_cutscene(void) {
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

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_startInMapWarpCutscene_80059D0(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Event flag ids for the two flags set on an in-map warp.
 * The original sets them with movflag, which loads the flag bank
 * into r0 and the bit into r1. */
#define WARP_FLAG_BANK       0x17
#define WARP_FLAG_EVENT_1703 3    /* EVENT_1703 */
#define WARP_FLAG_EVENT_1738 0x38 /* EVENT_1738 */

/* Mark the in-map warp flags, then start the warp cutscene script with param 0. */
void start_in_map_warp_cutscene(void) {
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

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Play the "jack-out finished" map-enter cutscene: first clear event flag 0x1703
 * (the flag that triggered the jack-out sequence), then start the cutscene script
 * CutsceneScriptOnMapEnterAfterJackOut with no parameter. */
void ow_startJackOutMapEnterCutscene_impl(void) {
    call_ClearEventFlagFromImmediate_ow_startJackOutMapEnterCutscene(EVENT_1703 >> 8,
                                                                     EVENT_1703 & 0xFF); /* group 0x17, mask 3 */
    call_StartCutscene(A_CutsceneScriptOnMapEnterAfterJackOut_8098a2e, 0);
}

/* ow_startJackOutMapEnterCutscene() -> () */
Next ow_startJackOutMapEnterCutscene(void) {
    ow_startJackOutMapEnterCutscene_impl();
    RETURN_TO_CALLER();
}

/* ── startBeastSpCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_startBeastSpCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Start the beast SP cutscene (CutsceneScript_809b5ad, parameter 0).
 * The cutscene's results are not used, and the function returns nothing. */
void start_beast_sp_cutscene(void) {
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

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_start_cutsceneWithFlagSwap(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Swap the story event flags (clear 1703, set 1738), then start the cutscene
 * that goes with the new state. */
void start_cutscene_with_flag_swap(void) {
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

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade_start_setEventsAndFade(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0, 0, 0);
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

#define FADE_MODE  0xC
#define FADE_PARAM 0x10

#define FRAME_COUNTDOWN_START 60
#define SUBSYSTEM_OVERWORLD   0x10

/* Set the story flags and begin the transition to the overworld. */
void start_events_and_fade_body(GameState *state) {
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

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade_gameState_fadeToOverworldAfterEvent(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0, 0, 0);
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
void fade_to_overworld_after_event(GameState *state) {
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
 * The high byte is the flag bank, the low byte the index within it. */
#define EVENT_FLAG_PLAYER_ADVANCE_FORWARD 0x1717
#define EVENT_FLAG_1700                   0x1700
#define EVENT_FLAG_173E                   0x173E

enum {
    SUBSYSTEM_FIELD = 4,                /* game subsystem: walking around the overworld */
    CHATBOX_FLAG_BLOCKS_BATTLE = 0x80,  /* chatbox flag that holds back the battle */
    SCREEN_FADE_FLAG_BLOCKS_BATTLE = 1, /* first fade slot's flag value that holds back the battle */
    BATTLE_START_FADE = 0x2C,           /* fade id used going into a battle */
    BATTLE_START_FADE_TIMER = 0x10
};

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
OwBusyQuery owPlayer_queryBusy(void);
u32 read_warp_state(void);
PetMenuFlagTest test_pet_menu_flag(u32 mask);
u32 screen_fade_active_flag(void);
u32 cutscene_script_position(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
EncounterResult try_encounter(u32 entry_r2);
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);

static bool event_flag_set_checkThenStartBattle_8005A8C(u16 flag) {
    EventFlagByte state = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return (state.value & state.mask) != 0;
}

/* While in the field, start the queued battle with a fade if every guard passes. */
static void check_then_start_battle(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    if (game_state->SubsystemIndex != SUBSYSTEM_FIELD) {
        return;
    }

    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_PLAYER_ADVANCE_FORWARD)) {
        return; /* player is stepping forward */
    }
    if (owPlayer_queryBusy().busy) {
        return; /* player is busy or in a cutscene */
    }
    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_1700)) {
        return;
    }
    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_173E)) {
        return;
    }
    if (read_warp_state() != 0) {
        return; /* a warp is in progress */
    }

    PetMenuFlagTest pet_menu = test_pet_menu_flag(1);
    if (pet_menu.result != 0) {
        return; /* a PET menu is open */
    }
    if (screen_fade_active_flag() == SCREEN_FADE_FLAG_BLOCKS_BATTLE) {
        return;
    }
    if (cutscene_script_position() != 0) {
        return; /* a cutscene script is running */
    }
    if (chatbox_mask_eFlags(CHATBOX_FLAG_BLOCKS_BATTLE) != 0) {
        return;
    }

    /* Everything is clear: take the pending battle settings and start the fight. */
    EncounterResult encounter = try_encounter(pet_menu.base);
    if (encounter.result == 0) {
        return; /* no battle queued */
    }

    /* the encounter lookup hands back the settings address as a number */
    start_battle_StartBattle(encounter.result, 1, encounter.out_r2);

    /* Fade out into the battle. The two zero arguments are only handed back
     * when no fade starts, and this fade id always starts one. */
    set_screen_fade(BATTLE_START_FADE, BATTLE_START_FADE_TIMER, 0, (uintptr_t)game_state, 0);
}

/* checkThenStartBattle_8005A8C: checks the field-state guards and, if all pass,
 * starts the queued battle and fades the screen. */
Next checkThenStartBattle_8005A8C(void) {
    u32 saved_object = R5;
    check_then_start_battle();
    R5 = saved_object;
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
typedef struct {
    u32 base;
    bool z;
} call_TestPETMenuDataFlag_result;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result){result.base, result.result == 0};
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

void init_pet_menu_pet_initMenu_811EC10(void);
/* generated wrapper: pet_initMenu_811EC10 calls its typed function init_pet_menu_pet_initMenu_811EC10 directly (C values, no guest registers) */
static inline void call_pet_initMenu_811EC10(void) {
    init_pet_menu_pet_initMenu_811EC10();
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

enum {
    PET_MENU_FLAG_BANK = 0x17, /* high part of every event flag checked here */
    SUBSYSTEM_OVERWORLD_gamestate_openPetMenuOnStartPress_8005AF4 = 4,
    SUBSYSTEM_PET_MENU = 0x18,
    CHATBOX_INPUT_BLOCK_MASK = 0x80 /* chatbox flag that blocks opening the menu */
};

/* TestEventFlagFromImmediate: Z clear when the flag is set. */
static bool pet_menu_flag_is_set(u32 flag) {
    return !call_TestEventFlagFromImmediate_gamestate_openPetMenuOnStartPress_8005AF4(PET_MENU_FLAG_BANK, flag);
}

/* Opens the PET menu when Start is pressed on the overworld and nothing blocks it.
 * If the PET menu data flag is already set, only the subsystem index changes. */
void open_pet_menu_on_start(void) {
    GameState *gamestate = eToolkit.GameStatePtr;

    if (gamestate->SubsystemIndex != SUBSYSTEM_OVERWORLD_gamestate_openPetMenuOnStartPress_8005AF4) {
        return;
    }
    if (pet_menu_flag_is_set(EVENT_1717_PLAYER_ADVANCE_FORWARD)) {
        return;
    }
    if (pet_menu_flag_is_set(EVENT_IN_SLIPRUN_STATE)) {
        return;
    }
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462()) { /* player busy */
        return;
    }
    if (!call_warp_LoadCurrentAndReadUnk10_8005F28()) { /* warp in progress */
        return;
    }

    call_TestPETMenuDataFlag_result menu = call_TestPETMenuDataFlag(1);
    if (!menu.z) {
        /* PET menu data is already set up: go straight to the PET menu state. */
        gamestate->SubsystemIndex = SUBSYSTEM_PET_MENU;
        return;
    }

    if (call_IsScreenFadeActive_gamestate_openPetMenuOnStartPress_8005AF4()) { /* screen fade running */
        return;
    }
    if (!call_IsCutsceneScriptNonNull()) { /* cutscene running */
        return;
    }
    if (!call_chatbox_mask_eFlags2009F38(CHATBOX_INPUT_BLOCK_MASK)) { /* chatbox blocking input */
        return;
    }
    if (call_IsButtonPressed(JOYPAD_START)) { /* Start not pressed */
        return;
    }
    if (pet_menu_flag_is_set(EVENT_PET_DISABLED)) {
        return;
    }

    /* The sound parameter is the value the PET menu data flag test left behind,
     * as in the original. */
    call_PlaySoundEffect_gamestate_openPetMenuOnStartPress_8005AF4(SOUND_SELECT_79, menu.base);
    call_updatePlayerGameState_800107A_gamestate_openPetMenuOnStartPress_8005AF4();
    call_pet_initMenu_811EC10();
    call_scenario_initEffectState_8003962_gamestate_openPetMenuOnStartPress_8005AF4();

    call_zeroFill_8003AB2_gamestate_openPetMenuOnStartPress_8005AF4();
    gamestate->SubsystemIndex = SUBSYSTEM_PET_MENU;
}

/* gamestate_openPetMenuOnStartPress_8005AF4(r10 = toolkit) */
Next gamestate_openPetMenuOnStartPress_8005AF4(void) {
    open_pet_menu_on_start();
    RETURN_TO_CALLER();
}

/* ── nullsub_8005B6A ── */
/* nullsub_8005B6A: does nothing. The push {r5,lr} / pop {r5,pc} pair saves
 * r5 and lr, then restores r5 and returns through lr, so r5 and the stack
 * are unchanged on exit. Only the return remains. */
void nullsub_8005B6A_body(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r10 = R10;                                                                                                     \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08005B6E: mov r5, r10 */
    r5 = r10;
    /* 08005B70: ldr r5, [r5,#oToolkit_GameStatePtr] */
    r5 = LD32(r5 + oToolkit_GameStatePtr);
    /* 08005B72: ldrb r0, [r5,#oGameState_SubsystemIndex] */
    r0 = LD8(r5);
    /* 08005B74: cmp r0, #4 */
    if (r0 != 4) {
        goto L_08005BC6;
    }
    /* 08005B76: bne locret_8005BC6 */
    /* 08005B78: movflag EVENT_1717_PLAYER_ADVANCE_FORWARD */
    r0 = 0x17;
    /* 08005B7A: movs r1, #23 */
    r1 = 0x17;
    /* 08005B7C: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B80 | 1u;
        CALL_DIRECT(TestEventFlagFromImmediate);
        SYNC_CHECK(0x8005B80, R2, R5, R10);
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8005B80);
    }
    /* 08005B80: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B82: bl owPlayer_isBusyOrCutsceneActive_809E462 */
    {
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B86 | 1u;
        CALL_LEAF(owPlayer_isBusyOrCutsceneActive_809E462, 0x8005B86);
        SYNC_CHECK(0x8005B86, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005B86);
    }
    /* 08005B86: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B88: bl warp_LoadCurrentAndReadUnk10_8005F28 */
    {
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B8C | 1u;
        CALL_LEAF(warp_LoadCurrentAndReadUnk10_8005F28, 0x8005B8C);
        SYNC_CHECK(0x8005B8C, R2, R5, R10);
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8005B8C);
    }
    /* 08005B8C: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B8E: mov r0, #1 */
    r0 = 1;
    /* 08005B90: bl TestPETMenuDataFlag */
    {
        R0 = r0;
        SYNC_SNAP(R5, R10) LR = (u32)0x8005B94 | 1u;
        CALL_LEAF(TestPETMenuDataFlag, 0x8005B94);
        SYNC_CHECK(0x8005B94, R5, R10);
        r2 = R2;
        nz = cpu.nz;
        RET_ASSERT(0x8005B94);
    }
    /* 08005B94: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B96: bl IsScreenFadeActive // () -> zf */
    {
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B9A | 1u;
        CALL_DIRECT(IsScreenFadeActive);
        SYNC_CHECK(0x8005B9A, R2, R5, R10);
        r1 = R1;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8005B9A);
    }
    /* 08005B9A: beq locret_8005BC6 */
    if (COND_EQ) {
        goto L_08005BC6;
    }
    /* 08005B9C: bl IsCutsceneScriptNonNull // () -> !zf */
    {
        SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x8005BA0 | 1u;
        CALL_LEAF(IsCutsceneScriptNonNull, 0x8005BA0);
        SYNC_CHECK(0x8005BA0, R1, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005BA0);
    }
    /* 08005BA0: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005BA2: mov r0, #0x80 */
    r0 = 0x80;
    /* 08005BA4: bl chatbox_mask_eFlags2009F38 // (int flag) -> int */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x8005BA8 | 1u;
        CALL_LEAF(chatbox_mask_eFlags2009F38, 0x8005BA8);
        SYNC_CHECK(0x8005BA8, R1, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005BA8);
    }
    /* 08005BA8: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005BAA: movflag EVENT_1739 */
    r0 = 0x17;
    /* 08005BAC: movs r1, #57 */
    r1 = 0x39;
    /* 08005BAE: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005BB2 | 1u;
        CALL_DIRECT(TestEventFlagFromImmediate);
        SYNC_CHECK(0x8005BB2, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005BB2);
    }
    /* 08005BB2: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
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
    if ((r0 & r2) == 0) {
        goto L_08005BC6;
    }
    /* 08005BC0: beq locret_8005BC6 */
    /* 08005BC2: bl ow_startWarpTransition */
    {
        R5 = r5;
        SYNC_SNAP(R10) LR = (u32)0x8005BC6 | 1u;
        CALL_LEAF(ow_startWarpTransition, 0x8005BC6);
        SYNC_CHECK(0x8005BC6, R10);
        RET_ASSERT(0x8005BC6);
    }
L_08005BC6:;
    /* 08005BC6: pop {r5,pc} */
    {
        u32 a = SP;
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

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BATTLE_EFFECT_LOCKABLE_BATTLE = 0x4000, /* battle effects bit: remember this battle's data */
    BATTLE_SUBSYSTEM_INDEX = 8              /* game state subsystem that runs the battle init */
};

/* StartBattle (0x08005BC8, bn6f asm00_1.s:5821).
 * Records the battle data pointer, copies the map group into the last-map
 * slot, optionally refreshes the player state, then starts the battle
 * subsystem with its music and the battle-start sound effect. */
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param) {
    GameState *game_state = eToolkit.GameStatePtr;
    S2001c04 *lockable_record = eToolkit.S2001c04_Ptr;

    game_state->CurBattleDataPtr = (BattleState *)battle_data;

    /* A lockable battle is also remembered in the S2001c04 block. */
    if (call_GetBattleEffectsFromBattleSettings(battle_data) & BATTLE_EFFECT_LOCKABLE_BATTLE) {
        lockable_record->LastLockableBattlePtr = (uintptr_t)game_state->CurBattleDataPtr;
    }

    /* Map group and map number are copied together as one halfword. */
    *(u16 *)&game_state->LastMapGroup = game_state->MapId;

    if (update_player_state != 0) {
        call_updatePlayerGameState_800107A();
    }

    /* Hand control to the battle init subsystem. */
    game_state->SubsystemIndex = BATTLE_SUBSYSTEM_INDEX;
    call_musicGameState_8000784(BATTLE_SUBSYSTEM_INDEX, sound_param);

    play_sound_effect(SOUND_BATTLE_START, sound_param);
}

/* StartBattle: r0 = battle data, r1 = update player state flag,
 * r2 passed through to the music and sound calls. */
Next StartBattle(void) {
    u32 sound_param = R2;
    start_battle_StartBattle(G(Rec_get_battle_effects_from_settings_settings, R0), R1, sound_param);
    R2 = sound_param;
    RETURN_TO_CALLER();
}
