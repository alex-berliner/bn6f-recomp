/*
 * battle/objects/suction_and_aim_marks.c
 * The suction of WindBox, DustMan and Falzar, the Piranha sight, and a Colonel strike.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x41_80E5244 ── */
/* the handlers of off_80E5258 (typed functions, called directly) */
void finish_state_phase(BattleObject *obj, u32 sound_param);
void dispatch_phase_unless_related_busy(BattleObject *object);
void destroy_battle_object_sub_80E5314(BattleObject *object);
/* t4_0x41_80E5244: dispatch a battle object's current-state handler.
 * r5 points to the battle object; its CurState byte selects an entry from
 * a jump table at off_80E5258 (the original indexes with the raw byte).
 * The handler is invoked with
 *   r0  = CurState
 *   r1  = handler address (the original's bx r1 leaves the table entry in r1)
 *   r2  = argument passed through from this function's caller
 *   r10 = argument passed through from this function's caller
 * The call is linked (mov lr, pc), so the handler returns into this
 * function, which then returns to its own caller. The handler's register
 * results (r5, r8-r12) are this function's outputs and are simply left
 * in the guest register file by the call. */

static void update_t4_0x41_80E5244(BattleObject *obj) {
    u32 state = obj->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        finish_state_phase(obj, 0);
        break;
    case CUR_STATE_UPDATE:
        dispatch_phase_unless_related_busy(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_sub_80E5314(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b500) */
        break;
    }
}

Next t4_0x41_80E5244(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_t4_0x41_80E5244(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_finishActionToStateUpdate_80E5264 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void dispatch_phase_unless_related_busy(BattleObject *object);

enum {
    ACTION_FINISHED_SOUND = 0xAD /* sound played when the object's action ends */
};

/* Shared tail of the state handler: the object has finished its current action, so
 * set the extra timer word to "wait", play the end-of-action sound, switch to the
 * "update" state and continue into the phase dispatcher. */
void finish_state_phase(BattleObject *obj, u32 sound_param) {
    obj->ExtraWord6c = BATTLE_OBJ_EXTRA_TIMER_WAIT;
    call_PlaySoundEffect(ACTION_FINISHED_SOUND, sound_param);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    dispatch_phase_unless_related_busy(obj);
}

Next battle_finishActionToStateUpdate_80E5264(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    finish_state_phase(G(BattleObject, R5), R2);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_condDispatchRelatedPhase_80E527A ── */
void dispatch_phase_handler_object_dispatchPhaseHandler(BattleObject *object);

/* Collision flags of the related object that hold back the phase handler. */
#define RELATED_PHASE_BLOCK_FLAGS 0x80010000

/* Run the battle object's phase handler, unless its related object is in the
 * wait-for-animation action or has one of the blocking collision flags. */
void dispatch_phase_unless_related_busy(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    if (related->CurAction == CUR_ACTION_WAIT_ANIM) {
        return;
    }

    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & RELATED_PHASE_BLOCK_FLAGS) {
        return;
    }

    dispatch_phase_handler_object_dispatchPhaseHandler(object);
}

/* battle_condDispatchRelatedPhase_80E527A(r5 = object)
 * r5 and r8-r12 are left as the phase handler leaves them, or untouched if it is skipped. */
Next battle_condDispatchRelatedPhase_80E527A(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    dispatch_phase_unless_related_busy(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_dispatchPhaseHandler ── */
/* the handlers of off_80E52A8 (typed functions, called directly) */
void scan_panel_run_end(BattleObject *obj);
void battle_phaseWaitTimer2_impl(BattleObject *obj);
/* object_dispatchPhaseHandler — hand a battle object to the handler for the
 * phase it is currently in.
 *
 * The original reads the object's CurPhase byte, uses it to index the
 * two-entry handler table at off_80E52A8, and calls the handler found there. */

/* Selectors of off_80E52A8 (a byte offset; the ROM words, in order: 0x080e52b1, 0x080e5305). */
enum {
    RUN_BATTLE_SCAN_PANEL_RUN_END = 0,
    RUN_BATTLE_PHASE_WAIT_TIMER2 = 4,
};

/* Read the object's current phase, look up its handler in the jump table and
 * run it. */
void dispatch_phase_handler_object_dispatchPhaseHandler(BattleObject *object) {
    u32 phase = object->CurPhase;
    switch (phase) {
    case RUN_BATTLE_SCAN_PANEL_RUN_END:
        scan_panel_run_end(object);
        break;
    case RUN_BATTLE_PHASE_WAIT_TIMER2:
        battle_phaseWaitTimer2_impl(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x79a8b5d0) */
        break;
    }
}

/* object_dispatchPhaseHandler(r5 = battle object) */
Next object_dispatchPhaseHandler(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    dispatch_phase_handler_object_dispatchPhaseHandler(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelRunEnd ── */
RunEndResult find_matching_panel_run_end(BattleObject *battle_object, u32 row);
SpawnObject49Outcome spawn_object49(u32 panel_x, u32 panel_y, u32 alliance, u32 spawn_z, u32 spawn_params, u32 damage,
                                    u8 *spawned_flag, BattleObject *owner);

enum {
    PANEL_RUN_ROWS = 3,
    PANEL_RUN_WAIT_FRAMES = 0xC,
    PANEL_RUN_WAIT_PHASE = 4 /* stored with PhaseInitialized = 0 */
};

/* The drop entries inside the battle state, one for each side. */
typedef struct {
    u8 pad_00[oBattleState_Drop];
    u32 Id[2];
} BattleSideDrops;

/* Spawn object 49 where the panel run of a row ends, and then wait. Each call takes the next row, from the last to the
 * first. At most two of these objects are alive: each holds one of the two flags in the extra bytes.
 * With Param3 set, nothing is spawned while the side has a drop. */
void scan_panel_run_end(BattleObject *obj) {
    const BattleSideDrops *drops = (const BattleSideDrops *)eToolkit.BattleStatePtr;
    if (obj->Param3 != 0 && drops->Id[obj->Alliance] != 0) {
        return;
    }
    u8 *alive_flag = (u8 *)&obj->ExtraWord60;
    if (*alive_flag != 0) {
        alive_flag++;
        if (*alive_flag != 0) {
            return;
        }
    }

    obj->ExtraWord6c--;
    if (obj->ExtraWord6c == 0) {
        obj->ExtraWord6c = PANEL_RUN_ROWS;
    }
    u32 row = obj->ExtraWord6c;
    RunEndResult run_end = find_matching_panel_run_end(obj, row);
    if (run_end.column == 0) {
        return;
    }
    spawn_object49(run_end.column, row, obj->AllianceAndDirectionFlip, run_end.last_check, obj->Param1, 0, alive_flag,
                   obj);
    obj->Timer2 = PANEL_RUN_WAIT_FRAMES;
    obj->CurPhaseAndPhaseInitialized = PANEL_RUN_WAIT_PHASE;
}

/* battle_scanPanelRunEnd(r5 = battle object) */
Next battle_scanPanelRunEnd(void) {
    scan_panel_run_end(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitTimer2 ── */
/* Tick down a battle object's phase-wait timer; when it reaches zero, reset the
 * object's current phase (clearing the "phase initialized" bit with it). */
void battle_phaseWaitTimer2_impl(BattleObject *obj) {
    if (--obj->Timer2 != 0) {
        return;
    }

    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_phaseWaitTimer2(r5 = battle object) -> nothing */
Next battle_phaseWaitTimer2(void) {
    battle_phaseWaitTimer2_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroyObject_80E5314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_drop_entry_by_id(u32 dropId);
/* generated wrapper: battle_clearDropEntryById calls its typed function clear_drop_entry_by_id directly (C values, no guest registers) */
static inline void call_battle_clearDropEntryById(u32 dropId) {
    clear_drop_entry_by_id(dropId);
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Tear down a battle object: optionally clear its drop entry, zero its
 * extra-variable block, then return its memory to the object pool.
 * r5 = object; r5 ends unchanged (object_freeMemory preserves it). */
void destroy_battle_object_sub_80E5314(BattleObject *object) {
    /* Objects whose Param3 is still zero were never assigned a drop,
     * so their drop entry (if any) must be released first. */
    if (object->Param3 == 0) {
        call_battle_clearDropEntryById((uintptr_t)object);
    }

    object->ExtraWord60 = 0;
    call_object_freeMemory(object);
}

/* battle_destroyObject_80E5314(r5 = object, r10 = context) -> r5 preserved */
Next battle_destroyObject_80E5314(void) {
    destroy_battle_object_sub_80E5314(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedType41Helper ── */
DropEntry get_battle_drop_entry(u32 index);
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
SetDropEntryResult set_drop_entry(BattleObject *object, u32 alliance, u32 dropFlag);

enum {
    LINKED_HELPER_OBJECT_INDEX = 0x41, /* type-4 battle object spawned as the helper */
};

/* Spawns a type-41 child linked to `owner` when the battle drop table allows it.
 * The result's object is 0 when nothing was spawned; its other values are the
 * working values left for the caller. */
SpawnedBattleObject spawn_linked_type41_object(u32 spawnZ, u32 spawnParams, BattleObject *owner) {
    DropEntry drop = get_battle_drop_entry(owner->Alliance);

    /* A present drop entry with level below 1 means there is nothing to spawn. */
    if (drop.word0 != 0 && (s32)drop.word8 < 1) {
        return (SpawnedBattleObject){0, drop.word8, (uintptr_t)drop.entry_addr, spawnZ, 0, 0, 0};
    }

    SpawnedBattleObject spawn =
        spawn_type4(LINKED_HELPER_OBJECT_INDEX, drop.word8, (uintptr_t)drop.entry_addr, spawnZ, spawnParams);
    if (spawn.object == NULL) {
        return spawn;
    }

    /* Link the child to the owner: same alliance and a back-pointer. */
    BattleObject *child = spawn.object;
    u8 alliance = owner->Alliance;
    child->Alliance = alliance;
    child->RelatedObject1Ptr = owner;
    child->Flags &= ~OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    SetDropEntryResult dropSet = set_drop_entry(child, alliance, 1);
    return (SpawnedBattleObject){(uintptr_t)spawn.object,
                                 dropSet.offsetOrResetValue,
                                 1,
                                 (uintptr_t)dropSet.oldObject,
                                 spawn.object,
                                 spawn.flag_a,
                                 spawn.flag_b};
}

Next object_spawnLinkedType41Helper(void) {
    u32 owner = R5;
    SpawnedBattleObject result = spawn_linked_type41_object(R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.list_head_or_slot_map;
    R2 = result.neighbor_or_slot_mask;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj41SetAllianceFromParam2_80E5368 ── */
/*
 * battle_spawnType4Obj41SetAllianceFromParam2_80E5368: Proposed name: battle_spawnAllianceObjectType41_80E5368. Spawns a type 41 battle object, gives
 * it the alliance from its parameter, and clears its header flag 0x10.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E5368-080E5386 THUMB, bn6f asm31.s:106267). Contract: inputs r1 r2 r3 r4 lr; outputs nz c v r0 r1 r2 r3
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E5368_typed) */
static Next L_battle_spawnType4Obj41SetAllianceFromParam2_80E5368(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E5368: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E536A: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080E536C: mov r0, #0x41 */
    r0 = 0x41;
    /* 080E536E: bl object_spawnType4 */
    {
        R0 = r0;
        LR = (u32)0x80E5372 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E5372);
        r1 = R1;
        r2 = R2;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E5372);
    }
    /* 080E5372: mov r0, r5 */
    r0 = ADDS(r5, 0);
    nz = r0;
    /* 080E5374: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080E5376: beq locret_80E5384 */
    if (COND_EQ) {
        goto L_080E5384;
    }
    /* 080E5378: ldrb r1, [r0,#oBattleObject_Param2] */
    r1 = LD8(r0 + oBattleObject_Param2);
    /* 080E537A: strb r1, [r0,#oBattleObject_Alliance] */
    ST8(r0 + oBattleObject_Alliance, r1);
    /* 080E537C: ldrb r1, [r0,#oObjectHeader_Flags] */
    r1 = LD8(r0);
    /* 080E537E: mov r2, #0x10 */
    r2 = 0x10;
    /* 080E5380: bic r1, r2 */
    r1 = r1 & ~r2;
    nz = r1;
    /* 080E5382: strb r1, [r0,#oObjectHeader_Flags] */
    ST8(r0, r1);
L_080E5384:;
    /* 080E5384: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r4, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E5368_typed(u32 a1, u32 a2, u32 a3, u32 a4) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    u32 return_address = LR;
    run(L_battle_spawnType4Obj41SetAllianceFromParam2_80E5368);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnType4Obj41SetAllianceFromParam2_80E5368(r1 = a1, r2 = a2, r3 = a3, r4 = a4) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_spawnType4Obj41SetAllianceFromParam2_80E5368(void) {
    R0 = sub_80E5368_typed(R1, R2, R3, R4);
    return DONE;
}

/* ── object_findMatchingPanelRunEnd ── */
u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection(u32 a, u32 b) {
    return flip_direction(a, b);
}

PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
PanelQuery query_panel(u32 panelX, u32 panelY);

/* object_findMatchingPanelRunEnd: 080E5386-080E5410 THUMB
 * Finds the far end of a run of panels, starting from the panel in the given row
 * that is closest to the object and matches its side's search key. The run keeps
 * the run flag of its first panel and stops at a blocked panel, at the edge of
 * the row, or where the run flag changes. Returns column 0 if the first panel is
 * blocked. */

#define PANEL_BLOCKED_BIT 0x800000u /* panel parameter bit that blocks a run */
#define PANEL_RUN_FLAG    0x20u     /* panel parameter bit a run must keep constant */
#define PANEL_ROW_LENGTH  6         /* panels per row */

RunEndResult find_matching_panel_run_end(BattleObject *battle_object, u32 row) {
    /* Two 8-byte rows of search keys, one per alliance. */
    u32 alliance = battle_object->Alliance;
    u32 dir_flip = battle_object->DirectionFlip;
    const Rec_byte_80E5400 *search_key = &byte_80E5400[alliance];

    /* Find the closest panel in this row that matches the search key. */
    PanelSearchWithCompare closest = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        alliance ^ dir_flip ^ 1, row, search_key->unk_00, search_key->unk_04, 0, battle_object);
    u32 column = closest.search.position;

    /* A blocked first panel means there is no run. */
    PanelQuery first = query_panel(column, row);
    if (first.lookup.flags & PANEL_BLOCKED_BIT) {
        return (RunEndResult){0, first.checkedIndex};
    }

    /* Objects with no run length stop at the closest panel. */
    if (battle_object->Param1 == 0) {
        return (RunEndResult){column, first.checkedIndex};
    }

    /* Walk direction depends on the object's alliance and facing. */
    u32 step = call_object_getFlipDirection(battle_object->Alliance ^ battle_object->DirectionFlip,
                                            battle_object->DirectionFlip);

    /* The run flag of the starting panel must stay the same along the run. */
    PanelQuery start = query_panel(column, row);
    u32 run_flag = start.lookup.flags & PANEL_RUN_FLAG;
    u32 last_check = start.checkedIndex;

    /* Walk along the row while the panels keep matching. */
    for (;;) {
        column += step;
        if (column - 1 >= PANEL_ROW_LENGTH) { /* unsigned: walked off the edge of the row */
            break;
        }

        PanelQuery panel = query_panel(column, row);
        last_check = panel.checkedIndex;
        if (panel.lookup.flags & PANEL_BLOCKED_BIT) {
            break;
        }

        u32 panel_flag = panel.lookup.flags & PANEL_RUN_FLAG;
        last_check = panel_flag; /* the masked flag replaces the checked index */
        if (panel_flag != run_flag) {
            break;
        }
    }

    /* The walk overshot by one step; the run ends on the previous panel. */
    return (RunEndResult){column - step, last_check};
}

/* Thin adapter. The row, the object and r4 keep their entry values. */
Next object_findMatchingPanelRunEnd(void) {
    u32 row = R1, object = R5, saved_r4 = R4;
    RunEndResult res = find_matching_panel_run_end(G(BattleObject, object), row);
    R0 = res.column;
    R1 = row;
    R3 = res.last_check;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── entity_resetTimerAndCounter_80E5410 ── */
enum { ENTITY_INITIAL_TIMER = 8 };

/* Reset the entity's timer and clear its counter. */
u32 reset_entity_fields(BattleObject *entity) {
    entity->CurStateActionPhaseAndPhaseInitialized = ENTITY_INITIAL_TIMER;
    entity->ExtraWord60 = 0;
    return 0;
}

/* entity_resetTimerAndCounter_80E5410(r0 = entity) -> r1 */
Next entity_resetTimerAndCounter_80E5410(void) {
    R1 = reset_entity_fields(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_setDropEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_entity_fields(BattleObject *entity);
/* generated wrapper: entity_resetTimerAndCounter_80E5410 calls its typed function reset_entity_fields directly (C values, no guest registers) */
static inline u32 call_entity_resetTimerAndCounter_80E5410(BattleObject *entity) {
    return reset_entity_fields(entity);
}

/* battle_setDropEntry: 080E541A-080E543C THUMB, bn6f asm31.s:102863
 *
 * Records an object and its drop flag in the battle state's drop entry for one
 * alliance. An object already in that entry is reset first through
 * entity_resetTimerAndCounter.
 */

enum { ALLIANCE_COUNT = 2 };

/* The battle state's drop entries, one per alliance; layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_Drop];
    BattleObject *Object[ALLIANCE_COUNT];
    u32 Flag[ALLIANCE_COUNT];
} BattleStateDrops;

SetDropEntryResult set_drop_entry(BattleObject *object, u32 alliance, u32 dropFlag) {
    SetDropEntryResult out;

    BattleStateDrops *drops = (BattleStateDrops *)eToolkit.BattleStatePtr;
    u32 entryOffset = (u8 *)&drops->Object[alliance] - (u8 *)drops;
    BattleObject *oldObject = drops->Object[alliance];

    /* Reset the previous object if one is present */
    out.offsetOrResetValue = entryOffset;
    if (oldObject != NULL) {
        out.offsetOrResetValue = call_entity_resetTimerAndCounter_80E5410(oldObject);
    }

    drops->Object[alliance] = object;
    drops->Flag[alliance] = dropFlag;

    out.oldObject = oldObject;
    out.entry = &drops->Object[alliance];
    out.stateAddress = (uintptr_t)drops;
    out.entryOffset = entryOffset;
    return out;
}

/* battle_setDropEntry(r0 = object, r1 = alliance, r2 = drop flag) */
Next battle_setDropEntry(void) {
    SetDropEntryResult res = set_drop_entry(G(BattleObject, R0), R1, R2);
    R1 = res.offsetOrResetValue;
    RETURN_TO_CALLER();
}

/* ── getBattleDropEntry ── */
/* The drop table inside the battle state (layout as this function uses it):
 * one word per drop index. */
typedef struct {
    u8 pad_00[oBattleState_Drop];
    u32 Drop[];
} BattleDropTable;

/* Looks up drop entry `index` in the battle state that the toolkit points to.
 * Returns the entry's own word, the word 8 bytes after it, and where the entry is. */
DropEntry get_battle_drop_entry(u32 index) {
    DropEntry entry;
    BattleDropTable *table = (BattleDropTable *)eToolkit.BattleStatePtr;

    entry.entry_addr = (Rec_DropEntry_entry_addr *)&table->Drop[index];
    entry.word0 = entry.entry_addr->unk_00;
    entry.word8 = entry.entry_addr->unk_08;
    return entry;
}

/* r0 = drop index -> r0, r1 = drop words, r2 = entry address */
Next getBattleDropEntry(void) {
    DropEntry entry = get_battle_drop_entry(R0);

    R0 = entry.word0;
    R1 = entry.word8;
    R2 = (u32)(uintptr_t)entry.entry_addr;
    RETURN_TO_CALLER();
}

/* ── battle_clearDropEntryById ── */
enum { DROP_SLOT_COUNT = 2 };

/* Layout of the battle state's drop table as this function uses it:
 * the id words of both slots, followed by the paired word of each slot. */
typedef struct {
    u8 pad_00[oBattleState_Drop];
    u32 Id[DROP_SLOT_COUNT];
    u32 Paired[DROP_SLOT_COUNT];
} BattleStateDropTable;

/* Clear the drop entry whose id matches, in the battle state's drop table.
 *
 * The drop table is part of the battle state, reached through the toolkit.
 * Matching entries get both their id word and paired word zeroed.
 *
 * Returns the id word last read from the second slot (0 if the second slot
 * matched and was cleared). */
u32 clear_drop_entry_by_id(u32 dropId) {
    BattleStateDropTable *drops = (BattleStateDropTable *)eToolkit.BattleStatePtr;
    u32 lastId = 0;

    for (u32 slot = 0; slot < DROP_SLOT_COUNT; slot++) {
        u32 entryId = drops->Id[slot];
        if (entryId == dropId) {
            drops->Id[slot] = 0;
            drops->Paired[slot] = 0;
            entryId = 0;
        }
        lastId = entryId;
    }

    return lastId;
}

/* battle_clearDropEntryById(r0 = drop id) -> r3 */
Next battle_clearDropEntryById(void) {
    R3 = clear_drop_entry_by_id(R0);
    RETURN_TO_CALLER();
}

/* ── t4_0x42_80E5470 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 init_panel_mover(BattleObject *object);
void run_battle_action_handler(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* t4_0x42_80E5470 -- per-tick update for a type-0x42 battle object.
 *
 * The object's state selects a handler that runs first (the state-specific
 * behaviour), and afterwards the shared sprite update runs on the same object.
 */

/* Run this object's state handler, then its sprite update. */
static void t4_0x42_tick(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_mover(object);
        break;
    case CUR_STATE_UPDATE:
        run_battle_action_handler(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* past the end of the handler table: not a valid state */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* The object is passed in and handed back to the caller unchanged. */
Next t4_0x42_80E5470(void) {
    u32 object = R5;
    t4_0x42_tick(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initPanelMover ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initPanelMover(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    MOVER_SPRITE_LOAD_FLAGS = 0x80,
    MOVER_SPRITE_CATEGORY = 4,
    MOVER_SPRITE_INDEX = 2,
    MOVER_SPRITE_PALETTE = 0,
    MOVER_TRAVEL_DISTANCE = 0x280000 /* divided by the speed to get the travel time */
};

/* Snaps the object onto its panel, loads and starts its sprite, then sets its
 * horizontal speed from the facing direction and a countdown timer. */
u32 init_panel_mover(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    call_object_setCoordinatesFromPanels_battle_initPanelMover(object);

    load_object_sprite_sprite_load(MOVER_SPRITE_LOAD_FLAGS, MOVER_SPRITE_CATEGORY, MOVER_SPRITE_INDEX, header);
    object->CurAnim = CUR_ANIM_WINDUP;
    set_sprite_animation_sprite_setAnimation(header, CUR_ANIM_WINDUP);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(MOVER_SPRITE_PALETTE, header);

    /* X velocity = facing direction * speed */
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 speed = object->ExtraWord60;
    object->XVelocity = direction * speed;

    /* Timer = travel distance / speed (BIOS Div) */
    object->Timer2 = bios_divide(MOVER_TRAVEL_DISTANCE, speed).quotient;

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Store the object pointer into the slot its creator passed in */
    u32 *owner_slot = object->ExtraWords6c;
    *owner_slot = (uintptr_t)object;

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* battle_initPanelMover(r5 = object) -> r5 */
Next battle_initPanelMover(void) {
    R5 = init_panel_mover(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectAction_80E54DC ── */
void slide_x_and_check_panel(BattleObject *obj);
BattleObject *intro_anim_phase_handler(BattleObject *battleObject);
void object_destroy_if_extra_var_target_null(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { SLIDER_MOVE = 0, SLIDER_INTRO = 4, SLIDER_LEAVE = 8 };

/* Runs the current action of an object that slides in, shows its intro and leaves with its owner. */
void run_battle_action_handler(BattleObject *object) {
    switch (object->CurAction) {
    case SLIDER_MOVE:
        slide_x_and_check_panel(object);
        break;
    case SLIDER_INTRO:
        intro_anim_phase_handler(object);
        break;
    case SLIDER_LEAVE:
        object_destroy_if_extra_var_target_null(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchObjectAction_80E54DC(r5 = battle object) */
Next battle_dispatchObjectAction_80E54DC(void) {
    u32 saved_r5 = R5;
    run_battle_action_handler(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_slideXAndCheckPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_slideXAndCheckPanel(BattleObject *obj) {
    set_panels_from_object(obj);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_object_slideXAndCheckPanel(BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_object_slideXAndCheckPanel(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Move the object along X by its X velocity and refresh the panel under it.
 * If the object has no valid panel, or the link word that ExtraWord6c points to
 * is already zero, that word is cleared and the object is destroyed. Otherwise
 * check the panel's flag for this object's side and, if it is set, switch the
 * object to action 4. */

enum {
    PANEL_HIT_FLAG_ALLIANCE_0 = 0x4000000,    /* panel flag that affects alliance 0 objects */
    PANEL_HIT_FLAG_OTHER_ALLIANCE = 0x8000000 /* panel flag that affects all other objects */
};

/* The word the object is linked to through ExtraWord6c. */
static u32 *link_word(BattleObject *obj) {
    return obj->ExtraWords6c;
}

/* Destroy: zero the link word and set the state to CUR_STATE_DESTROY. */
static void destroy_after_slide(BattleObject *obj) {
    *link_word(obj) = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Alliance 0 and other objects react to different bits of the panel parameters.
 * A hit switches the object to action 4, from its first phase. */
static void apply_panel_hit(BattleObject *obj) {
    u8 panel_x = obj->PanelX;
    u8 panel_y = obj->PanelY;
    u32 panel_params = call_object_getPanelParameters_object_slideXAndCheckPanel(panel_x, panel_y);

    u32 side_mask = PANEL_HIT_FLAG_ALLIANCE_0;
    if (obj->Alliance != 0) {
        side_mask = PANEL_HIT_FLAG_OTHER_ALLIANCE;
    }
    if ((panel_params & side_mask) == 0) {
        return;
    }

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

void slide_x_and_check_panel(BattleObject *obj) {
    /* X += XVelocity, then update the panel the object is standing on. */
    u32 new_x = obj->XCoord + obj->XVelocity;
    obj->XCoord = new_x;
    call_object_setPanelsFromCoordinates_object_slideXAndCheckPanel(obj);

    /* Destroy if there is no valid panel or the link word is already zero.
     * The word is read only when the panel is valid. */
    bool panel_valid = call_object_isCurrentPanelValid_object_slideXAndCheckPanel(obj) != 0;
    if (!panel_valid || *link_word(obj) == 0) {
        destroy_after_slide(obj);
        return;
    }

    apply_panel_hit(obj);
}

/* r5 = object; r5 is unchanged, so the adapter does not write it back. */
Next object_slideXAndCheckPanel(void) {
    slide_x_and_check_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_introAnimPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_introAnimPhaseHandler(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

enum { INTRO_ANIM_LAST_FRAME = 0x80 };

/* Start the intro on the object's panel, then signal the related object
 * when the animation reaches its last frame. */
BattleObject *intro_anim_phase_handler(BattleObject *battleObject) {
    if (battleObject->CurPhase == 0) {
        battleObject->CurPhase = 1;
        call_object_setCoordinatesFromPanels_battle_introAnimPhaseHandler(battleObject);
        battleObject->CurAnim = CUR_ANIM_DELAY;
        return battleObject;
    }

    u32 frameParams = call_sprite_getFrameParameters((ObjectHeader *)battleObject);
    if ((frameParams & INTRO_ANIM_LAST_FRAME) == 0) {
        return battleObject;
    }

    battleObject->CurAnim = CUR_ANIM_READY;
    BattleObject *relatedObject = battleObject->RelatedObject1Ptr;
    relatedObject->ExtraWord68 = 1;
    battleObject->CurAction = CUR_ACTION_DELAY_WAIT;
    battleObject->CurPhaseAndPhaseInitialized = 0;
    return battleObject;
}

/* battle_introAnimPhaseHandler(r5 = battle object) -> r5 */
Next battle_introAnimPhaseHandler(void) {
    R5 = (u32)(uintptr_t)intro_anim_phase_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_destroyIfExtraVarTargetNull ── */
/* Layout of the battle object's ExtraVars block as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 *Target; /* the watched value; the object lives while it is nonzero */
} DestroyWatchExtraVars;

/* Destroy a battle object once the value its ExtraVars target pointer points to is 0:
 * the object's state is set to CUR_STATE_DESTROY. */
void object_destroy_if_extra_var_target_null(BattleObject *battle_object) {
    DestroyWatchExtraVars *extra_vars = (DestroyWatchExtraVars *)battle_object->ExtraVars;
    if (*extra_vars->Target == 0) {
        battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* object_destroyIfExtraVarTargetNull(r5 = battle object) -> nothing; returns via lr */
Next object_destroyIfExtraVarTargetNull(void) {
    object_destroy_if_extra_var_target_null(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject42LinkedToSource ── */
/* battle_spawnObject42LinkedToSource: spawns an object of type 0x42 and links it to the source
 * object (panel position, alliance/direction flip, extra vars, related-object pointer). */

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_TYPE4_INDEX = 0x42, /* which type 4 object is spawned */
    LINKED_OBJECT_CLEARED_FLAG = 0x10 /* object header flag turned off on the new object */
};

/* The three values handed back to the caller besides the source object. */

Type42SourceLinkResult spawn_linked_object42(u32 panelX, u32 panelY, u32 extraVar, u32 spawnZ, u32 spawnParams,
                                             u32 linkedWord, BattleObject *sourceObj) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_OBJECT_TYPE4_INDEX, panelY, extraVar, spawnZ, spawnParams);
    BattleObject *obj = spawned.object;

    if (obj == NULL) {
        return (Type42SourceLinkResult){panelX, panelY, extraVar};
    }

    /* Copy position and link the new object to its source */
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    obj->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    obj->ExtraWord60 = extraVar;
    obj->RelatedObject1Ptr = sourceObj;
    obj->ExtraWord6c = linkedWord;

    u8 flags = obj->Flags & ~OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    obj->Flags = flags;

    return (Type42SourceLinkResult){flags, LINKED_OBJECT_CLEARED_FLAG, extraVar};
}

Next battle_spawnObject42LinkedToSource(void) {
    u32 source = R5;
    Type42SourceLinkResult out = spawn_linked_object42(R0, R1, R2, R3, R4, R7, G(BattleObject, source));
    R1 = out.panelXOrFlags;
    R2 = out.panelYOrFlagBit;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── t4_0x43_80E55C0 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 update_region_attack_object(BattleObject *obj, BattleObject *object_address);
u32 hold_panel_target(BattleObject *object);

/* Run the handler for the battle object's current state: start a time freeze,
 * run the delayed region attack, or hold the target on its panel.
 * Returns the object address left behind by the handler. */
static u32 run_attack_object_state(BattleObject *object, BattleObject *object_address) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        return update_region_attack_object(object, object_address);
    case CUR_STATE_DESTROY:
        return hold_panel_target(object);
    default: /* past the end of the handler table: not a valid state */
        break;
    }
    return (uintptr_t)object_address;
}

/* t4_0x43_80E55C0(r5 = battle object) -> r5 */
Next t4_0x43_80E55C0(void) {
    R5 = run_attack_object_state(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateRegionAttackObject ── */
void wait_screen_fade_end(BattleObject *obj);
void update_delayed_region_attack(BattleObject *obj);
u32 fade_and_update_related_object(BattleObject *object);

/* Actions of a region attack object (byte offsets into its handler table). */
enum { ACTION_WAIT_SCREEN_FADE = 0, ACTION_DELAYED_ATTACK = 4, ACTION_FADE_AND_UPDATE_RELATED = 8 };

/* Per-frame update of a region attack object: dispatch on its current action.
 * object_address is the guest address of the same object. Returns the object
 * address to keep using, which the last action's handler may supply. */
u32 update_region_attack_object(BattleObject *obj, BattleObject *object_address) {
    switch (obj->CurAction) {
    case ACTION_WAIT_SCREEN_FADE:
        wait_screen_fade_end(object_address);
        break;
    case ACTION_DELAYED_ATTACK:
        update_delayed_region_attack(obj);
        break;
    case ACTION_FADE_AND_UPDATE_RELATED:
        return fade_and_update_related_object(obj);
    default:
        break; /* no handler: an action past the table is out of domain */
    }
    return (uintptr_t)object_address;
}

/* battle_updateRegionAttackObject(r5 = attack object) -> r5 */
Next battle_updateRegionAttackObject(void) {
    R5 = update_region_attack_object(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateDelayedRegionAttackObject ── */
void reset_entity_records(void);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object);
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battle_updateDelayedRegionAttackObject (080E5600): a delayed region attack.
 * Phase 0: arm the attack and start the countdown.
 * Armed: tick the countdown, show the warning, then play the chime;
 * once the timer reaches 0 or below, spawn the dimming collision region. */
enum {
    DELAYED_PHASE_ARMED = 4,
    DELAYED_TIMER_START = 0x28,
    DELAYED_TIMER_REVEAL = 0x1E,
    DELAYED_TIMER_CHIME = 0x19,
    DELAYED_WARNING_ENTRY_KIND = 0x34,
    DELAYED_SOUND_CHIME = 0xCE,
    DELAYED_ACTION_AFTER_SPAWN = 8,
    DELAYED_DIMMING_MODE = 3
};

/* Show the warning over the target: project the related object's position to the
 * screen and set up its overlay table entry. */
static void delayed_region_show_emotion(BattleObject *obj) {
    Rec_draw_and_refresh_hp_gauges_position *target =
        (Rec_draw_and_refresh_hp_gauges_position *)&obj->RelatedObject1Ptr->XCoord;
    u32 screen_pos = project_object_to_screen(target).y;
    init_emotion_table_entry(DELAYED_WARNING_ENTRY_KIND, 0, screen_pos);
}

/* Spawn the dimming collision region from the object's extra-vars settings, then
 * move the object on to its after-spawn action and clear its phase. */
static void delayed_region_spawn(BattleObject *obj) {
    BattleObject *extra = obj->ExtraObject60;
    spawn_dimming_region(extra->PanelX, extra->PanelY, obj->Element, 0, A_byte_805FF01, obj,
                         obj->DamageAndStaminaDamageCounterDisabler, DELAYED_DIMMING_MODE);
    obj->CurAction = DELAYED_ACTION_AFTER_SPAWN;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* One frame of the attack; sound_param is the second argument of the chime. */
static void run_delayed_region_attack(BattleObject *obj, u32 sound_param) {
    /* First frame: arm the attack and start the countdown. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = DELAYED_PHASE_ARMED;
        reset_entity_records();
        obj->Timer = DELAYED_TIMER_START;
        return;
    }

    /* Armed: run the per-frame updates, then tick the timer. */
    run_all_update_handlers();
    update_estruct_sprites();

    /* The timer is compared as a 32-bit signed value, as the original does. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == DELAYED_TIMER_REVEAL) {
        delayed_region_show_emotion(obj);
        return;
    }
    if (timer == DELAYED_TIMER_CHIME) {
        play_sound_effect(DELAYED_SOUND_CHIME, sound_param);
        return;
    }
    if (timer > 0) {
        return;
    }

    delayed_region_spawn(obj);
}

void update_delayed_region_attack(BattleObject *obj) {
    run_delayed_region_attack(obj, 0);
}

/* Thin adapter. The registers the original preserves are restored after the callees. */
Next battle_updateDelayedRegionAttackObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    run_delayed_region_attack(G(BattleObject, R5), R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_fadeDestroyAndPlaceRelatedObject_80E566C ── */
void fade_screen_wait_destroy(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
BattleObject *update_related_object2_sprite(BattleObject *obj);

/* Fade out the object, then refresh its related object: copy the panel position
 * from this object's params onto the related object, set its animation to 0x0B,
 * update the related object's sprite and timestop state, then update this object's
 * related object 2 sprite. Returns the object pointer that the last update gives back. */
u32 fade_and_update_related_object(BattleObject *object) {
    fade_screen_wait_destroy(object);

    u8 panelX = object->Param1;
    u8 panelY = object->Param2;
    BattleObject *related = object->RelatedObject1Ptr;

    related->PanelX = panelX;
    related->PanelY = panelY;
    set_coordinates_from_panels(related);

    related->CurAnim = CUR_ANIM_WAIT;
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)related, (ObjectHeader *)related, related);

    return (uintptr_t)update_related_object2_sprite(object);
}

/* battle_fadeDestroyAndPlaceRelatedObject_80E566C(r5 = object) -> r5 */
Next battle_fadeDestroyAndPlaceRelatedObject_80E566C(void) {
    u32 object = R5;
    fade_and_update_related_object(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_holdPanelTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *update_related_object2_sprite(BattleObject *obj_addr);
/* generated wrapper: object_updateRelatedObject2Sprite calls its typed function update_related_object2_sprite directly (C values, no guest registers) */
static inline BattleObject *call_object_updateRelatedObject2Sprite(BattleObject *obj_addr) {
    return update_related_object2_sprite(obj_addr);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_holdPanelTarget(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 end_time_freeze(BattleObject *obj_addr);
/* generated wrapper: object_timefreezeEnd calls its typed function end_time_freeze directly (C values, no guest registers) */
static inline u32 call_object_timefreezeEnd(BattleObject *obj_addr) {
    return end_time_freeze(obj_addr);
}

/* Hold the target on its panel until the timer expires, then end the time freeze. */
u32 hold_panel_target(BattleObject *object) {
    /* Start the one-second hold on the first frame. */
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
    }

    object = call_object_updateRelatedObject2Sprite(object);

    /* Keep the target on the chosen panel and update its pixel coordinates. */
    u8 panelX = object->Param1;
    u8 panelY = object->Param2;
    BattleObject *related = object->RelatedObject1Ptr;
    related->PanelX = panelX;
    related->PanelY = panelY;
    call_object_setCoordinatesFromPanels_battle_holdPanelTarget(related);

    /* Test the countdown before truncation to the timer field's width. */
    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining > 0) {
        return (uintptr_t)object;
    }

    return call_object_timefreezeEnd(object);
}

/* battle_holdPanelTarget: 080E569C-080E56D0 THUMB */
Next battle_holdPanelTarget(void) {
    hold_panel_target(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Object0x43OnPanel_80E56D0 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE4_INDEX_PANEL_OBJECT = 0x43 /* type 4 object that this function places on a panel */
};

/* Spawn type 4 object 0x43 on a panel, linked to a related object.
 *
 * When extraVars is 0, nothing is spawned and panelX and the related object come back unchanged.
 * If the spawn fails, the returned object is 0.
 * On success, the new object is set up from the arguments and takes the related object's
 * alliance and direction flip. */
SpawnOnPanelResult_80E56D0 spawn_object_on_panel_sub_80E56D0(u32 panelX, u32 panelY, u32 element, u32 extraVars,
                                                             u32 spawnParams, BattleObject *relatedObject,
                                                             u32 damageWord, u32 chipIdWord) {
    if (extraVars == 0) {
        return (SpawnOnPanelResult_80E56D0){panelX, relatedObject};
    }

    BattleObject *newObject = spawn_type4(TYPE4_INDEX_PANEL_OBJECT, panelY, element, extraVars, spawnParams).object;
    if (newObject == NULL) {
        return (SpawnOnPanelResult_80E56D0){0, relatedObject};
    }

    /* Same store order as the original. */
    newObject->PanelX = panelX;
    newObject->PanelY = panelY;
    newObject->Element = element;
    newObject->RelatedObject1Ptr = relatedObject;
    newObject->ExtraWord60 = extraVars;
    newObject->AllianceAndDirectionFlip = relatedObject->AllianceAndDirectionFlip;
    newObject->DamageAndStaminaDamageCounterDisabler = damageWord;
    newObject->ChipIDAndZ16Save = chipIdWord;
    return (SpawnOnPanelResult_80E56D0){(uintptr_t)newObject, relatedObject};
}

/* battle_spawnType4Object0x43OnPanel_80E56D0(r0 .. r7) -> r0, r5; r3 is restored to its entry value */
Next battle_spawnType4Object0x43OnPanel_80E56D0(void) {
    u32 extraVars = R3;
    SpawnOnPanelResult_80E56D0 res =
        spawn_object_on_panel_sub_80E56D0(R0, R1, R2, extraVars, R4, G(BattleObject, R5), R6, R7);
    R0 = res.object;
    R3 = extraVars;
    R5 = (u32)(uintptr_t)res.relatedObject;
    RETURN_TO_CALLER();
}

/* ── object_updateRelatedObject2Sprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
/* generated wrapper: object_updateSpriteTimestop calls its typed function update_sprite_timestop_object_updateSpriteTimestop directly (C values, no guest registers) */
static inline void call_object_updateSpriteTimestop_object_updateRelatedObject2Sprite(u32 r5) {
    update_sprite_timestop_object_updateSpriteTimestop(G(ObjectHeader, r5), G(ObjectHeader, r5), G(BattleObject, r5));
}

/* Update the sprite (timestop-aware) of the object linked two steps away:
 * obj -> RelatedObject1 -> RelatedObject2, if that second link is set.
 * Returns obj, which the caller keeps as its current object. */
BattleObject *update_related_object2_sprite(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    BattleObject *target = related->RelatedObject2Ptr;

    if (target != 0) {
        call_object_updateSpriteTimestop_object_updateRelatedObject2Sprite((uintptr_t)target);
    }

    return obj;
}

/* object_updateRelatedObject2Sprite(r5 = battle object) -> r5 unchanged */
Next object_updateRelatedObject2Sprite(void) {
    R5 = (u32)(uintptr_t)update_related_object2_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
