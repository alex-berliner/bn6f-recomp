/*
 * engine/object_pools.c
 * The object lists of battle and overworld: spawn, link, run and free objects by type.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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
            if (!timeStopped ||
                /* The battle-paused gate and the time-stop gate select which objects continue updating */
                (flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP) !=
                    0) { /* The battle-paused gate and the time-stop gate select which objects continue updating */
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
BattleObjectSpawn spawn_battle_object_from_words(u32 obj_type, u32 init0, u32 init1, u32 init2, u32 init3, u32 init4);
BattleObjectLink append_battle_object(BattleObjectsLinkedListSentinel *linkField);

enum { SPAWN_TYPE3 = 3 /* object pool: attacks and hazards */ };

/* Spawn a type 3 battle object and append it to the battle object list, when the pool was not full. */
AppendedBattleObject spawn_type3_at_list_end(u32 index, u32 x, u32 y, u32 z, u32 params) {
    BattleObjectSpawn spawned = spawn_battle_object_from_words(SPAWN_TYPE3, index, x, y, z, params);

    if (spawned.object_address != 0) {
        append_battle_object((BattleObjectsLinkedListSentinel *)(uintptr_t)spawned.object_address);
    }
    return (AppendedBattleObject){(BattleObject *)(uintptr_t)spawned.object_address, spawned.z_or_pool_end};
}

/* battleObject_spawnType3AndLink_8003374(r0 = index, r1..r3 = position, r4 = parameters) -> r3, r5 = the new object or 0 */
Next battleObject_spawnType3AndLink_8003374(void) {
    AppendedBattleObject spawned = spawn_type3_at_list_end(R0, R1, R2, R3, R4);
    R3 = spawned.z_or_pool_end;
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
 * object itself in memory. */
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
    R2 = res.flag_word;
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

/* InitializeT4BattleObjectStructs(lr) */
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

/* InitializeOverworldNPCObjectStructs(lr) */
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
OWPlayerObject *spawn_ow_player_object(u32 type, u32 x, u32 y, u32 z, u32 param, bool overflow_in);
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);
OverworldNPCObject *spawn_overworld_npc(u32 index, u32 x, u32 y, u32 z, u32 movement);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

enum {
    SPAWN_LIST_END = 0xFF, /* type byte that terminates a spawn list */

    /* entry types: which spawner creates the object */
    SPAWN_OW_PLAYER = 0,
    SPAWN_BATTLE_TYPE1 = 1,
    SPAWN_OW_NPC = 2,
    SPAWN_BATTLE_TYPE3 = 3,
    SPAWN_BATTLE_TYPE4 = 4,
    SPAWN_OW_MAP_OBJECT = 5,
};

/* layout as this function uses it: the first byte of a spawn list entry */
typedef struct {
    u8 type;
} SpawnEntryHeader;

/* Spawn every map object in the list and count the ones created.
 * `object` is the caller's current object; each spawner replaces it with its new one (0 if none).
 * The two "last" values are returned unchanged for an empty list. */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end) {
    SpawnListResult result = {0, last_y_or_neighbor, last_z_or_pool_end};

    for (;;) {
        u32 type = ((const SpawnEntryHeader *)entry)->type;
        if (type == SPAWN_LIST_END) {
            break;
        }

        switch (type) {
        case SPAWN_OW_PLAYER: {
            u32 index = entry->unk_01;
            u32 x = entry->unk_04;
            u32 y = entry->unk_08;
            u32 z = entry->unk_0C;
            u32 params = entry->unk_10;

            object = (uintptr_t)spawn_ow_player_object(index, x, y, z, params, false);
            result.last_y_or_neighbor = y;
            result.last_z_or_pool_end = z;
            break;
        }
        case SPAWN_BATTLE_TYPE1: {
            SpawnedBattleObject spawned =
                spawn_type1(entry->unk_01, entry->unk_04, entry->unk_08, entry->unk_0C, entry->unk_10);

            object = (uintptr_t)spawned.object;
            result.last_y_or_neighbor = spawned.neighbor_or_slot_mask;
            result.last_z_or_pool_end = spawned.z_or_pool_end;
            break;
        }
        case SPAWN_OW_NPC: {
            u32 index = entry->unk_01;
            u32 x = entry->unk_04;
            u32 y = entry->unk_08;
            u32 z = entry->unk_0C;
            u32 movement = entry->unk_10;

            object = (uintptr_t)spawn_overworld_npc(index, x, y, z, movement);
            result.last_y_or_neighbor = y;
            result.last_z_or_pool_end = z;
            break;
        }
        case SPAWN_BATTLE_TYPE3: {
            SpawnedBattleObject spawned =
                spawn_type3(entry->unk_01, entry->unk_04, entry->unk_08, entry->unk_0C, entry->unk_10);

            object = (uintptr_t)spawned.object;
            result.last_y_or_neighbor = spawned.neighbor_or_slot_mask;
            result.last_z_or_pool_end = spawned.z_or_pool_end;
            break;
        }
        case SPAWN_BATTLE_TYPE4: {
            SpawnedBattleObject spawned =
                spawn_type4(entry->unk_01, entry->unk_04, entry->unk_08, entry->unk_0C, entry->unk_10);

            object = (uintptr_t)spawned.object;
            result.last_y_or_neighbor = spawned.neighbor_or_slot_mask;
            result.last_z_or_pool_end = spawned.z_or_pool_end;
            break;
        }
        case SPAWN_OW_MAP_OBJECT: {
            u32 index = entry->unk_01;
            u32 x = entry->unk_04;
            u32 y = entry->unk_08;
            u32 z = entry->unk_0C;
            u32 object_id = entry->unk_10;
            /* the end-of-list compare leaves no signed overflow */
            MapObjectSpawn spawned = spawn_overworld_map_object(index, x, y, z, object_id, 0);

            object = (uintptr_t)spawned.object;
            result.last_y_or_neighbor = y;
            result.last_z_or_pool_end = z;
            break;
        }
        default:
            break; /* not a spawner type: outside the table */
        }

        if (object != 0) {
            result.count++;
        }

        entry++;
    }
    return result;
}

/* Spawn every map object in the list and return how many were created. */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object) {
    return spawn_listed_objects(entry, object, 0, 0).count;
}

Next SpawnObjectsFromList(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpawnListResult result = spawn_listed_objects(G(Rec_spawner_entry, R0), R5, R2, R3);
    R0 = result.count;
    R1 = SPAWN_LIST_END;
    R2 = result.last_y_or_neighbor;
    R3 = result.last_z_or_pool_end;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── FreeAllObjectsOfSpecifiedTypes ── */
UnscalableResult release_ow_player_object(ObjectHeader *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
UnscalableResult free_overworld_npc_object_FreeOverworldNPCObject(OverworldNPCObject *object);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Object types, in the order of the per-type object tables (bit n of a type mask = type n). */
enum {
    FREED_TYPE_OW_PLAYER = 0,
    FREED_TYPE_BATTLE_T1 = 1,
    FREED_TYPE_OW_NPC = 2,
    FREED_TYPE_BATTLE_T3 = 3,
    FREED_TYPE_BATTLE_T4 = 4,
    FREED_TYPE_OW_MAP = 5,

    BITS_PER_WORD_FreeAllObjectsOfSpecifiedTypes = 32
};

/* The active bitfields are filled from the most significant bit down. */
#define FIRST_ACTIVE_BIT 0x80000000u

/* Releases one object with the free routine of its type. */
static void free_object_of_type(u32 type, u8 *object) {
    switch (type) {
    case FREED_TYPE_OW_PLAYER:
        release_ow_player_object((ObjectHeader *)object);
        break;
    case FREED_TYPE_BATTLE_T1:
    case FREED_TYPE_BATTLE_T3:
    case FREED_TYPE_BATTLE_T4:
        release_battle_object_memory((BattleObject *)object);
        break;
    case FREED_TYPE_OW_NPC:
        free_overworld_npc_object_FreeOverworldNPCObject((OverworldNPCObject *)object);
        break;
    case FREED_TYPE_OW_MAP:
        free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
        break;
    default:
        break; /* no such object type */
    }
}

/* Frees every active object of one type. The tables are re-read every iteration,
 * as in the original. The loop body runs at least once. */
static void free_all_objects_of_type(u32 type) {
    u32 index = 0;
    u8 *object = (u8 *)ObjectMemoryPointers[type];

    do {
        u32 *bitfield = ActiveObjectBitfieldPointers[type];
        u32 word = bitfield[index / BITS_PER_WORD_FreeAllObjectsOfSpecifiedTypes];
        u32 active_bit = FIRST_ACTIVE_BIT >> (index % BITS_PER_WORD_FreeAllObjectsOfSpecifiedTypes);

        if (word & active_bit) {
            free_object_of_type(type, object);
        }

        object += ObjectMemorySizes[type];
        index++;
    } while ((s32)index < (s32)MaxAmountOfObjects[type]);
}

/* Frees all objects of every type whose bit is set in type_mask (bit n = type n).
 * Returns the byte offset of the table entries after the last bit consumed. */
u32 free_object_types(u32 type_mask) {
    u32 type = 0;

    while (type_mask != 0) {
        if (type_mask & 1) {
            free_all_objects_of_type(type);
        }
        type_mask >>= 1;
        type++;
    }
    return type * sizeof(u32);
}

/* FreeAllObjectsOfSpecifiedTypes: r0 = type mask. Outputs: r1-r3 = table cursors. LR is restored to
 * the caller's return address, since the free routines may overwrite it and the return needs it. */
Next FreeAllObjectsOfSpecifiedTypes(void) {
    u32 caller_lr = LR;
    u32 slot = free_object_types(R0);

    R1 = A_FreeObjectJumptable + slot;
    R2 = A_ObjectMemoryPointers + slot;
    R3 = A_ActiveObjectBitfieldPointers + slot;
    LR = caller_lr;
    RETURN_TO_CALLER();
}
