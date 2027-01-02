/*
 * battle/objects/vanish_and_panel_patterns.c
 * UNSURE: A navi that vanishes and appears, random-panel shots and panel patterns; most of this code never runs.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x53_80E680C ── */
void object_timefreeze_begin(BattleObject *obj);
u32 update_dim_screen_sequence(BattleObject *obj);
u32 end_time_freeze(BattleObject *obj);

/* Time freeze update: run the handler for the battle object's current state
 * (begin, screen dim sequence, end). Returns the object address as the handler leaves it;
 * the begin handler keeps the one passed in. */
static u32 update_time_freeze(BattleObject *battle_object, u32 object_address) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE: /* time freeze state begin */
        object_timefreeze_begin(battle_object);
        break;
    case CUR_STATE_UPDATE: /* time freeze state dim screen */
        object_address = update_dim_screen_sequence(battle_object);
        break;
    case CUR_STATE_DESTROY:
        object_address = end_time_freeze(battle_object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return object_address;
}

/* t4_0x53_80E680C(r5 = battle object) -> r5 as the state handler leaves it */
Next t4_0x53_80E680C(void) {
    R5 = update_time_freeze(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchDimScreenSequence_80E682C ── */
/* the handlers of off_80E6840 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void step_wait_and_signal(BattleObject *obj, u32 signalValue);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E6840 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e6851, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E682C = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E682C = 4,
    RUN_BATTLE_STEP_WAIT_AND_SIGNAL_RELATED = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E682C = 12,
};

/* Dispatch on the object's current action through the handler table:
 * dim screen -> draw chip name -> wait and signal -> undim screen.
 * CurAction is already a byte offset into the table (0, 4, 8, 12). */
u32 update_dim_screen_sequence(BattleObject *obj) {
    u32 action = obj->CurAction;

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E682C:
        update_dim_screen(obj);
        return (uintptr_t)obj;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E682C:
        chip_name_dispatch(obj);
        return (uintptr_t)obj;
    case RUN_BATTLE_STEP_WAIT_AND_SIGNAL_RELATED:
        step_wait_and_signal(obj, 0);
        return (uintptr_t)obj;
    case RUN_OBJECT_UNDIM_SCREEN_80E682C:
        return undim_battle_object(obj);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)obj;
    }
}

/* battleObject_dispatchDimScreenSequence_80E682C(the battle object in the fifth argument register) */
Next battleObject_dispatchDimScreenSequence_80E682C(void) {
    R5 = update_dim_screen_sequence(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepWaitAndSignalRelated ── */

void step_wait_and_signal(BattleObject *obj, u32 signalValue) {
    /* Signal the related object once and start the one-second wait. */
    if (obj->PhaseInitialized == 0) {
        BattleObject *related = obj->RelatedObject1Ptr;
        signalValue = 1;
        related->Param3 = signalValue;
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the first frame too, keeping the full subtraction result. */
    u32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining == 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battle_stepWaitAndSignalRelated(void) {
    step_wait_and_signal(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnVanishPanelEffect_80E6878 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { VANISH_PANEL_EFFECT_OBJECT_INDEX = 0x53 };

/* Spawn the vanish-panel effect object for the given panel, owned by `parent` and on the same side,
 * carrying the given damage word and chip ID.
 * Returns the new object, or 0 if none could be spawned. */
u32 spawn_object_53(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                    u32 damage, u32 chip_id) {
    /* the spawner takes the panel row and the element as its first two coordinates */
    SpawnedBattleObject spawned =
        spawn_type4(VANISH_PANEL_EFFECT_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->Alliance = parent->Alliance;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chip_id;
    }
    return (uintptr_t)spawned.object;
}

/* battleObject_spawnVanishPanelEffect_80E6878(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object, r6 = damage,
 * r7 = chip ID) -> r0 = new object or 0; r5 unchanged */
Next battleObject_spawnVanishPanelEffect_80E6878(void) {
    u32 parent = R5;
    R0 = spawn_object_53(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, R7);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x54_80E689C ── */
/*
 * t4_0x54_80E689C: Same kind of state dispatcher for a time-freeze battle object. The middle step runs the
 * screen-dim action handler.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E689C-080E68BC THUMB, bn6f asm31.s:109623). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x54_80E689C_typed) */
static Next L_t4_0x54_80E689C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E689C:;
    /* 080E689C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E689E: ldr r1, off_80E68AC // =off_80E68B0 */
    r1 = A_off_80E68B0;
    /* 080E68A0: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E68A2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E68A4: mov lr, pc */
    lr = 0x80E68A8;
    /* 080E68A6: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E68A8, 0)) {
            RET_MISMATCH(0x80E68A8);
        }
    }
    /* 080E68A8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x54_80E689C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x54_80E689C);
    LR = return_address;
    return R0;
}

/*
 * t4_0x54_80E689C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x54_80E689C(void) {
    R0 = t4_0x54_80E689C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_dispatchScreenDimAction ── */
/*
 * object_dispatchScreenDimAction: Dispatches to a battle object's screen-dim/undim action handler based on its
 * CurAction field
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E68BC-080E68DC THUMB, bn6f asm31.s:109645). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_dispatchScreenDimAction_typed) */
static Next L_object_dispatchScreenDimAction(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E68BC:;
    /* 080E68BC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E68BE: ldr r1, off_80E68CC // =off_80E68D0 */
    r1 = A_off_80E68D0;
    /* 080E68C0: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E68C2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E68C4: mov lr, pc */
    lr = 0x80E68C8;
    /* 080E68C6: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E68C8, 0)) {
            RET_MISMATCH(0x80E68C8);
        }
    }
    /* 080E68C8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 object_dispatchScreenDimAction_typed(u32 a2, u32 a3, u32 a4, u32 battle_object_pointer, u32 a6, u32 a7,
                                                u32 a8, u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object_pointer;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_dispatchScreenDimAction);
    LR = return_address;
    return R0;
}

/*
 * object_dispatchScreenDimAction(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object_pointer, r6 = a6, r7 = a7, r8 =
 * a8, r9 = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_dispatchScreenDimAction(void) {
    R0 = object_dispatchScreenDimAction_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_objPhaseDispatch ── */
/*
 * battle_objPhaseDispatch: Dispatches execution to a per-phase handler based on the battle object's current
 * phase index.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E68DC-080E68F8 THUMB, bn6f asm31.s:109667). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objPhaseDispatch_typed) */
static Next L_battle_objPhaseDispatch(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E68DC:;
    /* 080E68DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E68DE: ldr r1, off_80E68EC // =off_80E68F0 */
    r1 = A_off_80E68F0;
    /* 080E68E0: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080E68E2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E68E4: mov lr, pc */
    lr = 0x80E68E8;
    /* 080E68E6: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E68E8, 0)) {
            RET_MISMATCH(0x80E68E8);
        }
    }
    /* 080E68E8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 battle_objPhaseDispatch_typed(u32 a2, u32 a3, u32 a4, u32 battleobject, u32 a6, u32 a7, u32 a8, u32 a9,
                                         u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battleobject;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battle_objPhaseDispatch);
    LR = return_address;
    return R0;
}

/*
 * battle_objPhaseDispatch(r2 = a2, r3 = a3, r4 = a4, r5 = battleobject, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11
 * = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objPhaseDispatch(void) {
    R0 = battle_objPhaseDispatch_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_objPhaseRunChatboxScript ── */
/*
 * battle_objPhaseRunChatboxScript: Battle-object phase step that displays a text script once (keyed by
 * Param2+0x1E) and waits until the chatbox closes before ending the phase.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E68F8-080E6924 THUMB, bn6f asm31.s:109688). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objPhaseRunChatboxScript_typed) */
static Next L_battle_objPhaseRunChatboxScript(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E68F8:;
    /* 080E68F8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E68FA: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E68FC: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E6910;
    }
    /* 080E68FE: bne loc_80E6910 */
    /* 080E6900: mov r0, #4 */
    r0 = 4;
    /* 080E6902: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080E6904: ldr r0, off_80E6920 // =TextScript8736D74 */
    r0 = A_TextScript8736D74;
    /* 080E6906: ldrb r1, [r5,#oBattleObject_Param2] */
    r1 = LD8(r5 + oBattleObject_Param2);
    /* 080E6908: add r1, #0x1e */
    r1 = r1 + 0x1E;
    /* 080E690A: bl chatbox_runScript // (archive: *const TextScriptArchive, script_idx: u8) -> () */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E690E | 1u;
        CALL_LEAF(chatbox_runScript, 0x80E690E);
        SYNC_CHECK(0x80E690E, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E690E);
    }
    /* 080E690E: b locret_80E691E */
    goto L_080E691E;
L_080E6910:;
    /* 080E6910: mov r0, #0x80 */
    r0 = 0x80;
    /* 080E6912: bl chatbox_mask_eFlags2009F38 // (int flag) -> int */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x80E6916 | 1u;
        CALL_LEAF(chatbox_mask_eFlags2009F38, 0x80E6916);
        SYNC_CHECK(0x80E6916, R1, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E6916);
    }
    /* 080E6916: tst r0, r0 */
    nz = r0 & r0;
    /* 080E6918: bne locret_80E691E */
    if (COND_NE) {
        goto L_080E691E;
    }
    /* 080E691A: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080E691C: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E691E:;
    /* 080E691E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objPhaseRunChatboxScript_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_objPhaseRunChatboxScript);
    LR = return_address;
    return R0;
}

/*
 * battle_objPhaseRunChatboxScript(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_objPhaseRunChatboxScript(void) {
    R0 = battle_objPhaseRunChatboxScript_typed(R5);
    return DONE;
}

/* ── battleSpawnTimedAttackProjectile ── */
/*
 * battleSpawnTimedAttackProjectile: Initializes a battle object, conditionally spawns configured projectile
 * object type 0x77, then advances a 30-frame lifetime and ends the object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6924-080E696C THUMB, bn6f asm31.s:109718). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleSpawnTimedAttackProjectile_typed) */
static Next L_battleSpawnTimedAttackProjectile(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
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
    u32 r0 = R0, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E6924:;
    /* 080E6924: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080E6926: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E6928: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E6956;
    }
    /* 080E692A: bne loc_80E6956 */
    /* 080E692C: mov r0, #4 */
    r0 = 4;
    /* 080E692E: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080E6930: bl battle_pickRandomPanelInRows1And3_80E698E */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E6934 | 1u;
        CALL_LEAF(battle_pickRandomPanelInRows1And3_80E698E, 0x80E6934);
        SYNC_CHECK(0x80E6934, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E6934);
    }
    /* 080E6934: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E6962;
    }
    /* 080E6936: beq loc_80E6962 */
    /* 080E6938: ldrh r4, [r5,#oBattleObject_Param1] */
    r4 = LD16(r5 + oBattleObject_Param1);
    /* 080E693A: lsl r2, r2, #0x10 */
    r2 = (r2 << 16);
    /* 080E693C: orr r4, r2 */
    r4 = r4 | r2;
    /* 080E693E: ldrb r2, [r5,#oBattleObject_Element] */
    r2 = LD8(r5 + oBattleObject_Element);
    /* 080E6940: ldr r3, [r5,#oBattleObject_ExtraVars+4] */
    r3 = LD32(r5 + (oBattleObject_ExtraVars + 4));
    /* 080E6942: ldr r6, [r5,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    r6 = LD32(r5 + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    /* 080E6944: ldr r7, [r5,#oBattleObject_ExtraVars] */
    r7 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E6946: bl battle_spawnAndConfigure77 */
    {
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80E694A | 1u;
        CALL_LEAF(battle_spawnAndConfigure77, 0x80E694A);
        SYNC_CHECK(0x80E694A, R5);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E694A);
    }
    /* 080E694A: str r0, [r5,#oBattleObject_ExtraVars+8] */
    ST32(r5 + (oBattleObject_ExtraVars + 8), r0);
    /* 080E694C: mov r0, #0x94 */
    r0 = 0x94;
    /* 080E694E: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80E6952 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80E6952);
        SYNC_CHECK(0x80E6952, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80E6952);
    }
    /* 080E6952: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080E6954: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
L_080E6956:;
    /* 080E6956: bl battleObject_tickLinkedSprite_80E6A7C */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E695A | 1u;
        CALL_LEAF(battleObject_tickLinkedSprite_80E6A7C, 0x80E695A);
        SYNC_CHECK(0x80E695A, R4, R5, R6, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E695A);
    }
    /* 080E695A: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E695C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E695E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6960: bgt locret_80E696A */
    if (COND_GT) {
        goto L_080E696A;
    }
L_080E6962:;
    /* 080E6962: mov r0, #8 */
    r0 = 8;
    /* 080E6964: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E6966: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E6968: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E696A:;
    /* 080E696A: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleSpawnTimedAttackProjectile_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battleSpawnTimedAttackProjectile);
    LR = return_address;
    return R0;
}

/*
 * battleSpawnTimedAttackProjectile(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleSpawnTimedAttackProjectile(void) {
    R0 = battleSpawnTimedAttackProjectile_typed(R5);
    return DONE;
}

/* ── battle_initChildType54FromParent ── */
/*
 * battle_initChildType54FromParent: Spawns a child battle object (type 0x54 via object_spawnType4) and, on
 * success, copies the caller’s r0..r2 plus a pointer/scalar set (r5) and parent-derived halfword (+0x16) into
 * the new object’s +0x60/+0x64/+0xE/+0x4C/+0x16 slots, with r6/r7 stored at +0x2C/+0x30.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E696C-080E698E
 * THUMB, bn6f asm31.s:109761). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initChildType54FromParent_typed) */
static Next L_battle_initChildType54FromParent(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E696C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E696E: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E6970: mov r0, #0x54 */
    r0 = 0x54;
    /* 080E6972: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x80E6976 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E6976);
        SYNC_CHECK(0x80E6976, R6, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E6976);
    }
    /* 080E6976: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E6978: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E697A: beq locret_80E698C */
    if (COND_EQ) {
        goto L_080E698C;
    }
    /* 080E697C: str r1, [r0,#0x64] */
    ST32(r0 + 0x64, r1);
    /* 080E697E: str r2, [r0,#0x60] */
    ST32(r0 + 0x60, r2);
    /* 080E6980: strb r3, [r0,#0xe] */
    ST8(r0 + 0xE, r3);
    /* 080E6982: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E6984: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080E6986: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080E6988: str r6, [r0,#0x2c] */
    ST32(r0 + 0x2C, r6);
    /* 080E698A: str r7, [r0,#0x30] */
    ST32(r0 + 0x30, r7);
L_080E698C:;
    /* 080E698C: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void battle_initChildType54FromParent_typed(u32 a0, u32 a1, u32 a2, u32 spawn_params, u32 a4, u32 source_object,
                                                   u32 a6, u32 extra_values) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = spawn_params;
    R4 = a4;
    R5 = source_object;
    R6 = a6;
    R7 = extra_values;
    u32 return_address = LR;
    run(L_battle_initChildType54FromParent);
    LR = return_address;
}

/*
 * battle_initChildType54FromParent(r0 = a0, r1 = a1, r2 = a2, r3 = spawn_params, r4 = a4, r5 = source_object,
 * r6 = a6, r7 = extra_values) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_initChildType54FromParent(void) {
    battle_initChildType54FromParent_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── battle_pickRandomPanelInRows1And3_80E698E ── */
/*
 * battle_pickRandomPanelInRows1And3_80E698E: Proposed name: battle_pickRandomSpawnPanel_80E698E. Collects the valid target panels for a spawn
 * in front of the object, then picks one at random and returns its packed position.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E698E-080E6A7C THUMB, bn6f asm31.s:109784). Contract: inputs r5 lr; outputs c v r0 r1 r2 r3 r5 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E698E_typed) */
static Next L_battle_pickRandomPanelInRows1And3_80E698E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
    /* 080E698E: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E6990: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 080E6992: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E6994: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 080E6996: ldr r1, off_80E6A68 // =byte_80E6A6C */
    r1 = A_byte_80E6A6C;
    /* 080E6998: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E699A: ldr r1, [r0] */
    r1 = LD32(r0);
    /* 080E699C: ldr r2, [r0,#4] */
    r2 = LD32(r0 + 4);
    /* 080E699E: str r1, [sp] */
    ST32(SP, r1);
    /* 080E69A0: str r2, [sp,#4] */
    ST32(SP + 4, r2);
    /* 080E69A2: mov r4, #0 */
    r4 = 0;
    /* 080E69A4: mov r6, #0 */
    r6 = 0;
L_080E69A6:;
    /* 080E69A6: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E69A8: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 080E69AA: mov r1, r4 */
    r1 = r4;
    /* 080E69AC: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 080E69AE: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E69B0: ldr r0, off_80E6A5C // =byte_80E6A60 */
    r0 = A_byte_80E6A60;
    /* 080E69B2: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E69B4: ldrb r0, [r1] */
    r0 = LD8(r1);
    /* 080E69B6: ldrb r1, [r1,#1] */
    r1 = LD8(r1 + 1);
    /* 080E69B8: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080E69BA: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 080E69BC: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E69BE: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E69C2 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80E69C2);
        SYNC_CHECK(0x80E69C2, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E69C2);
    }
    /* 080E69C2: tst r0, r0 */
    nz = r0 & r0;
    /* 080E69C4: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E69C6: beq loc_80E69DA */
    if (COND_EQ) {
        goto L_080E69DA;
    }
    /* 080E69C8: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 080E69CA: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E69CC: add r1, sp, #8 */
    r1 = SP + 8;
    /* 080E69CE: mov r2, r6 */
    r2 = r6;
    /* 080E69D0: lsl r2, r2, #1 */
    r2 = (r2 << 1);
    /* 080E69D2: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080E69D4: strb r0, [r1] */
    ST8(r1, r0);
    /* 080E69D6: strb r4, [r1,#1] */
    ST8(r1 + 1, r4);
    /* 080E69D8: add r6, #1 */
    r6 = r6 + 1;
L_080E69DA:;
    /* 080E69DA: add r4, #1 */
    r4 = r4 + 1;
    /* 080E69DC: cmp r4, #2 */
    if ((s32)r4 < (s32)2) {
        goto L_080E69A6;
    }
    /* 080E69DE: blt loc_80E69A6 */
    /* 080E69E0: mov r7, #1 */
    r7 = 1;
L_080E69E2:;
    /* 080E69E2: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80E69E6 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80E69E6, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E69E6);
    }
    /* 080E69E6: mov r4, r0 */
    r4 = r0;
    /* 080E69E8: mov r0, #1 */
    r0 = 1;
    /* 080E69EA: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080E69EC: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E69F2;
    }
    /* 080E69EE: beq loc_80E69F2 */
    /* 080E69F0: mov r0, #6 */
    r0 = 6;
L_080E69F2:;
    /* 080E69F2: mov r1, r7 */
    r1 = r7;
    /* 080E69F4: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 080E69F6: ldr r2, dword_80E6A8C // =0xf880080 */
    r2 = 0xF880080;
    /* 080E69F8: sub r3, r3, r2 */
    r3 = r3 - r2;
    /* 080E69FA: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080E69FC: bl object_getFirstPanelInDirectionFiltered */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E6A00 | 1u;
        CALL_LEAF(object_getFirstPanelInDirectionFiltered, 0x80E6A00);
        SYNC_CHECK(0x80E6A00, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E6A00);
    }
    /* 080E6A00: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E6A2E;
    }
    /* 080E6A02: beq loc_80E6A2E */
    /* 080E6A04: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080E6A06: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 080E6A08: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E6A0A: bl object_checkPanelParameters */
    {
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E6A0E | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80E6A0E);
        SYNC_CHECK(0x80E6A0E, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E6A0E);
    }
    /* 080E6A0E: tst r0, r0 */
    nz = r0 & r0;
    /* 080E6A10: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E6A12: beq loc_80E6A2E */
    if (COND_EQ) {
        goto L_080E6A2E;
    }
    /* 080E6A14: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 080E6A16: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E6A18: add r1, sp, #8 */
    r1 = SP + 8;
    /* 080E6A1A: mov r2, r6 */
    r2 = r6;
    /* 080E6A1C: lsl r2, r2, #1 */
    r2 = (r2 << 1);
    /* 080E6A1E: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080E6A20: strb r0, [r1] */
    ST8(r1, r0);
    /* 080E6A22: mov r2, #3 */
    r2 = 3;
    /* 080E6A24: cmp r7, #1 */
    if (r7 == 1) {
        goto L_080E6A2A;
    }
    /* 080E6A26: beq loc_80E6A2A */
    /* 080E6A28: mov r2, #2 */
    r2 = 2;
L_080E6A2A:;
    /* 080E6A2A: strb r2, [r1,#1] */
    ST8(r1 + 1, r2);
    /* 080E6A2C: add r6, #1 */
    r6 = r6 + 1;
L_080E6A2E:;
    /* 080E6A2E: add r7, #2 */
    r7 = r7 + 2;
    /* 080E6A30: cmp r7, #3 */
    nz = SUBS(r7, 3);
    /* 080E6A32: ble loc_80E69E2 */
    if (COND_LE) {
        goto L_080E69E2;
    }
    /* 080E6A34: tst r6, r6 */
    if ((r6 & r6) == 0) {
        goto L_080E6A56;
    }
    /* 080E6A36: beq loc_80E6A56 */
    /* 080E6A38: bl GetPositiveSignedRNG */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80E6A3C | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x80E6A3C);
        SYNC_CHECK(0x80E6A3C, R4, R5, R6);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E6A3C);
    }
    /* 080E6A3C: mov r1, r6 */
    r1 = r6;
    /* 080E6A3E: svc 6 */
    SWI(6);
    /* 080E6A40: add r0, sp, #8 */
    r0 = SP + 8;
    /* 080E6A42: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 080E6A44: add r2, r1, r0 */
    r2 = ADDS(r1, r0);
    /* 080E6A46: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 080E6A48: push {r2} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r2);
    }
    /* 080E6A4A: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 080E6A4C: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 080E6A4E: lsr r0, r0, #0x1d */
    {
        u32 t = (r0 >> 29);
        c = ((r0 >> 28) & 1);
        r0 = t;
    }
    /* 080E6A50: pop {r2} */
    {
        u32 a = SP;
        r2 = LD32(a);
        SP = a + 4;
    }
    /* 080E6A52: ldrb r2, [r2,#1] */
    r2 = LD8(r2 + 1);
    /* 080E6A54: b loc_80E6A58 */
    goto L_080E6A58;
L_080E6A56:;
    /* 080E6A56: mov r0, #0 */
    r0 = 0;
L_080E6A58:;
    /* 080E6A58: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 080E6A5A: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E698E_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_pickRandomPanelInRows1And3_80E698E);
    LR = return_address;
    return R0;
}

/*
 * battle_pickRandomPanelInRows1And3_80E698E(r5 = a5) -> r0. The other results its contract lists (c v r1 r2 r3 r5 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_pickRandomPanelInRows1And3_80E698E(void) {
    R0 = sub_80E698E_typed(R5);
    return DONE;
}

/* ── battleObject_tickLinkedSprite_80E6A7C ── */
/*
 * battleObject_tickLinkedSprite_80E6A7C: Proposed name: battleObject_tickLinkedSprite_80E6A7C. If the object's
 * ExtraVars+8 field holds a linked object pointer, advances that linked object's sprite animation through
 * object_updateSpriteTimestop, which respects pause and time stop.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6A7C-080E6A90 THUMB, bn6f asm31.s:109906). Contract: inputs r5 r10 lr; outputs r1 r2 r3 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_tickLinkedSprite_80E6A7C_typed) */
static Next L_battleObject_tickLinkedSprite_80E6A7C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, c = cpu.c, v = cpu.v;
    /* 080E6A7C: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080E6A7E: ldr r0, [r5,#oBattleObject_ExtraVars+8] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 8));
    /* 080E6A80: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E6A8A;
    }
    /* 080E6A82: beq locret_80E6A8A */
    /* 080E6A84: mov r5, r0 */
    r5 = ADDS(r0, 0);
    /* 080E6A86: bl object_updateSpriteTimestop */
    {
        R5 = r5;
        LR = (u32)0x80E6A8A | 1u;
        CALL_LEAF(object_updateSpriteTimestop, 0x80E6A8A);
        lr = LR;
        RET_ASSERT(0x80E6A8A);
    }
L_080E6A8A:;
    /* 080E6A8A: pop {r5,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_tickLinkedSprite_80E6A7C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_tickLinkedSprite_80E6A7C);
    LR = return_address;
}

/*
 * battleObject_tickLinkedSprite_80E6A7C(r5 = a5) -> nothing. The other results its contract lists (r1 r2 r3 r5
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_tickLinkedSprite_80E6A7C(void) {
    battleObject_tickLinkedSprite_80E6A7C_typed(R5);
    return DONE;
}

/* ── t4_0x55_80E6A90 ── */
/*
 * t4_0x55_80E6A90: State dispatcher for a time-freeze battle object. Its middle step is a separate handler,
 * battleObject_dispatchDimAppearUndim_80E6AB0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6A90-080E6AB0 THUMB, bn6f asm31.s:109923). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x55_80E6A90_typed) */
static Next L_t4_0x55_80E6A90(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E6A90:;
    /* 080E6A90: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6A92: ldr r1, off_80E6AA0 // =off_80E6AA4 */
    r1 = A_off_80E6AA4;
    /* 080E6A94: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E6A96: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E6A98: mov lr, pc */
    lr = 0x80E6A9C;
    /* 080E6A9A: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E6A9C, 0)) {
            RET_MISMATCH(0x80E6A9C);
        }
    }
    /* 080E6A9C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x55_80E6A90_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x55_80E6A90);
    LR = return_address;
    return R0;
}

/*
 * t4_0x55_80E6A90(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x55_80E6A90(void) {
    R0 = t4_0x55_80E6A90_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_dispatchDimAppearUndim_80E6AB0 ── */
/*
 * battleObject_dispatchDimAppearUndim_80E6AB0: Proposed name: battleObject_dispatchScreenFadeAction_80E6AB0. Runs the screen fade step that
 * matches the object's current action: dim, appear phase, or undim.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6AB0-080E6AD0 THUMB, bn6f asm31.s:109943). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E6AB0_typed) */
static Next L_battleObject_dispatchDimAppearUndim_80E6AB0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E6AB0:;
    /* 080E6AB0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6AB2: ldr r1, off_80E6AC0 // =off_80E6AC4 */
    r1 = A_off_80E6AC4;
    /* 080E6AB4: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E6AB6: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E6AB8: mov lr, pc */
    lr = 0x80E6ABC;
    /* 080E6ABA: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E6ABC, 0)) {
            RET_MISMATCH(0x80E6ABC);
        }
    }
    /* 080E6ABC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_80E6AB0_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchDimAppearUndim_80E6AB0);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchDimAppearUndim_80E6AB0(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchDimAppearUndim_80E6AB0(void) {
    R0 = sub_80E6AB0_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_appearPhaseDispatch ── */
/*
 * battle_appearPhaseDispatch: Dispatches a battle object's phase state machine: calls one of three handlers
 * (spawn appear effect, white wait, next phase) based on the object's CurPhase.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6AD0-080E6AF0 THUMB, bn6f asm31.s:109965). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_appearPhaseDispatch_typed) */
static Next L_battle_appearPhaseDispatch(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E6AD0:;
    /* 080E6AD0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6AD2: ldr r1, off_80E6AE0 // =off_80E6AE4 */
    r1 = A_off_80E6AE4;
    /* 080E6AD4: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080E6AD6: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E6AD8: mov lr, pc */
    lr = 0x80E6ADC;
    /* 080E6ADA: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E6ADC, 0)) {
            RET_MISMATCH(0x80E6ADC);
        }
    }
    /* 080E6ADC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 battle_appearPhaseDispatch_typed(u32 a2, u32 a3, u32 a4, u32 battle_object, u32 a6, u32 a7, u32 a8, u32 a9,
                                            u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battle_appearPhaseDispatch);
    LR = return_address;
    return R0;
}

/*
 * battle_appearPhaseDispatch(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_appearPhaseDispatch(void) {
    R0 = battle_appearPhaseDispatch_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_spawnAppearEffect ── */
/*
 * battle_spawnAppearEffect: First-tick handler of a battle object's phase: spawns a facing-dependent effect at
 * a related object's panel, plays the 'log in' sound, then waits 20 frames before advancing the phase.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6AF0-080E6B36 THUMB, bn6f asm31.s:109986). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnAppearEffect_typed) */
static Next L_battle_spawnAppearEffect(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E6AF0:;
    /* 080E6AF0: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080E6AF2: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E6AF4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E6B28;
    }
    /* 080E6AF6: bne loc_80E6B28 */
    /* 080E6AF8: mov r0, #4 */
    r0 = 4;
    /* 080E6AFA: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080E6AFC: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5) LR = (u32)0x80E6B00 | 1u;
        CALL_LEAF(object_getFlip, 0x80E6B00);
        SYNC_CHECK(0x80E6B00, R2, R3, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E6B00);
    }
    /* 080E6B00: lsl r4, r0, #8 */
    r4 = (r0 << 8);
    /* 080E6B02: mov r0, #3 */
    r0 = 3;
    /* 080E6B04: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080E6B06: ldr r1, [r5,#oBattleObject_RelatedObject1Ptr] */
    r1 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E6B08: ldrb r0, [r1,#oBattleObject_PanelX] */
    r0 = LD8(r1 + oBattleObject_PanelX);
    /* 080E6B0A: ldrb r1, [r1,#oBattleObject_PanelY] */
    r1 = LD8(r1 + oBattleObject_PanelY);
    /* 080E6B0C: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x80E6B10 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80E6B10);
        SYNC_CHECK(0x80E6B10, R3, R4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E6B10);
    }
    /* 080E6B10: mov r2, r1 */
    r2 = r1;
    /* 080E6B12: mov r1, r0 */
    r1 = r0;
    /* 080E6B14: mov r3, #0x20 */
    r3 = 0x20;
    /* 080E6B16: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080E6B18: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80E6B1C | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80E6B1C);
        SYNC_CHECK(0x80E6B1C, R5);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E6B1C);
    }
    /* 080E6B1C: mov r0, #SOUND_LOG_IN_77 */
    r0 = SOUND_LOG_IN_77;
    /* 080E6B1E: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R3, R4, R5) LR = (u32)0x80E6B22 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80E6B22);
        SYNC_CHECK(0x80E6B22, R1, R2, R3, R4, R5);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E6B22);
    }
    /* 080E6B22: mov r0, #0x14 */
    r0 = 0x14;
    nz = r0;
    /* 080E6B24: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6B26: b locret_80E6B34 */
    goto L_080E6B34;
L_080E6B28:;
    /* 080E6B28: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E6B2A: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E6B2C: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6B2E: bgt locret_80E6B34 */
    if (COND_GT) {
        goto L_080E6B34;
    }
    /* 080E6B30: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080E6B32: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E6B34:;
    /* 080E6B34: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_spawnAppearEffect_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_spawnAppearEffect);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnAppearEffect(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_spawnAppearEffect(void) {
    R0 = battle_spawnAppearEffect_typed(R5);
    return DONE;
}

/* ── battle_whiteWaitPhaseUpdate ── */
/*
 * battle_whiteWaitPhaseUpdate: Battle-object phase handler that holds a related object fully white for 10
 * frames, then runs a follow-up routine and advances the object to phase 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6B36-080E6B64 THUMB, bn6f asm31.s:110026). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_whiteWaitPhaseUpdate_typed) */
static Next L_battle_whiteWaitPhaseUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E6B36:;
    /* 080E6B36: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6B38: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E6B3A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E6B48;
    }
    /* 080E6B3C: bne loc_80E6B48 */
    /* 080E6B3E: mov r0, #4 */
    r0 = 4;
    /* 080E6B40: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080E6B42: mov r0, #0xa */
    r0 = 0xA;
    /* 080E6B44: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6B46: b loc_80E6B58 */
    goto L_080E6B58;
L_080E6B48:;
    /* 080E6B48: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E6B4A: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E6B4C: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6B4E: bgt loc_80E6B58 */
    if (COND_GT) {
        goto L_080E6B58;
    }
    /* 080E6B50: bl battle_setRelatedSpritePaletteByParam1 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E6B54 | 1u;
        CALL_LEAF(battle_setRelatedSpritePaletteByParam1, 0x80E6B54);
        SYNC_CHECK(0x80E6B54, R5);
        lr = LR;
        RET_ASSERT(0x80E6B54);
    }
    /* 080E6B54: mov r0, #8 */
    r0 = 8;
    /* 080E6B56: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E6B58:;
    /* 080E6B58: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080E6B5A: ldr r5, [r5,#oBattleObject_RelatedObject1Ptr] */
    r5 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E6B5C: bl sprite_forceWhitePalette */
    {
        R5 = r5;
        LR = (u32)0x80E6B60 | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x80E6B60);
        r0 = R0;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E6B60);
    }
    /* 080E6B60: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080E6B62: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_whiteWaitPhaseUpdate_typed(u32 battle_object_ptr) {
    R5 = battle_object_ptr;
    u32 return_address = LR;
    run(L_battle_whiteWaitPhaseUpdate);
    LR = return_address;
    return R0;
}

/*
 * battle_whiteWaitPhaseUpdate(r5 = battle_object_ptr) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_whiteWaitPhaseUpdate(void) {
    R0 = battle_whiteWaitPhaseUpdate_typed(R5);
    return DONE;
}

/* ── battle_objectWait20FramesUpdate ── */
/*
 * battle_objectWait20FramesUpdate: Battle-object phase handler that waits 20 frames, then ends the object's
 * action (CurAction=8) and clears its phase.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6B64-080E6B88 THUMB, bn6f asm31.s:110056). Contract: inputs r5 lr; outputs nz c v r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectWait20FramesUpdate_typed) */
static Next L_battle_objectWait20FramesUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E6B64:;
    /* 080E6B64: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6B66: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E6B68: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E6B76;
    }
    /* 080E6B6A: bne loc_80E6B76 */
    /* 080E6B6C: mov r0, #4 */
    r0 = 4;
    /* 080E6B6E: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080E6B70: mov r0, #0x14 */
    r0 = 0x14;
    nz = r0;
    /* 080E6B72: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6B74: b locret_80E6B86 */
    goto L_080E6B86;
L_080E6B76:;
    /* 080E6B76: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E6B78: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E6B7A: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6B7C: bgt locret_80E6B86 */
    if (COND_GT) {
        goto L_080E6B86;
    }
    /* 080E6B7E: mov r0, #8 */
    r0 = 8;
    /* 080E6B80: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E6B82: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E6B84: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E6B86:;
    /* 080E6B86: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectWait20FramesUpdate_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_objectWait20FramesUpdate);
    LR = return_address;
    return R0;
}

/*
 * battle_objectWait20FramesUpdate(r5 = battle_object) -> r0. The other results its contract lists (nz c v) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_objectWait20FramesUpdate(void) {
    R0 = battle_objectWait20FramesUpdate_typed(R5);
    return DONE;
}

/* ── object_spawnType4WithOwnerLink ── */
/*
 * object_spawnType4WithOwnerLink: Calls object_spawnType4 with type-code 0x55 and r0-r2 from the caller; if the
 * r5 owner pointer is non-null, back-links it at +0x4C, copies its +0x16 halfword, zeroes +0x2C, and stores the
 * caller's r7 at +0x30.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E6B88-080E6BA6
 * THUMB, bn6f asm31.s:110084). Contract: inputs r0 r1 r2 r3 r4 r5 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnType4WithOwnerLink_typed) */
static Next L_object_spawnType4WithOwnerLink(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E6B88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6B8A: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E6B8C: mov r0, #0x55 */
    r0 = 0x55;
    /* 080E6B8E: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80E6B92 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E6B92);
        SYNC_CHECK(0x80E6B92, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E6B92);
    }
    /* 080E6B92: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E6B94: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E6B96: beq locret_80E6BA4 */
    if (COND_EQ) {
        goto L_080E6BA4;
    }
    /* 080E6B98: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E6B9A: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080E6B9C: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080E6B9E: mov r1, #0 */
    r1 = 0;
    /* 080E6BA0: str r1, [r0,#0x2c] */
    ST32(r0 + 0x2C, r1);
    /* 080E6BA2: str r7, [r0,#0x30] */
    ST32(r0 + 0x30, r7);
L_080E6BA4:;
    /* 080E6BA4: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r7, and LR is kept as GUEST_CALL keeps it
 */
static void object_spawnType4WithOwnerLink_typed(u32 a0, u32 a1, u32 a2, u32 spawn_params, u32 a4,
                                                 u32 owner_source_struct, u32 value_stored) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = spawn_params;
    R4 = a4;
    R5 = owner_source_struct;
    R7 = value_stored;
    u32 return_address = LR;
    run(L_object_spawnType4WithOwnerLink);
    LR = return_address;
}

/*
 * object_spawnType4WithOwnerLink(r0 = a0, r1 = a1, r2 = a2, r3 = spawn_params, r4 = a4, r5 =
 * owner_source_struct, r7 = value_stored) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next object_spawnType4WithOwnerLink(void) {
    object_spawnType4WithOwnerLink_typed(R0, R1, R2, R3, R4, R5, R7);
    return DONE;
}

/* ── battle_setRelatedSpritePaletteByParam1 ── */
/*
 * battle_setRelatedSpritePaletteByParam1: Iterates a 4-entry (Param1, palette) table at
 * paletteByParam1_80E6BD4; on the first match with r5's oBattleObject_Param1, calls sprite_setPalette with the
 * paired palette byte on r5's oBattleObject_RelatedObject1Ptr, otherwise returns.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6BA6-080E6BDC THUMB, bn6f asm31.s:110107). Contract: inputs r5 lr; outputs r5.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setRelatedSpritePaletteByParam1_typed) */
static Next L_battle_setRelatedSpritePaletteByParam1(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
    /* 080E6BA6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6BA8: mov r3, #0 */
    r3 = 0;
L_080E6BAA:;
    /* 080E6BAA: mov r0, r3 */
    r0 = r3;
    /* 080E6BAC: lsl r0, r0, #1 */
    r0 = (r0 << 1);
    /* 080E6BAE: ldr r1, off_80E6BD0 // =paletteByParam1_80E6BD4 */
    r1 = A_paletteByParam1_80E6BD4;
    /* 080E6BB0: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E6BB2: ldrb r0, [r1,#1] */
    r0 = LD8(r1 + 1);
    /* 080E6BB4: ldrb r1, [r1] */
    r1 = LD8(r1);
    /* 080E6BB6: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E6BB8: cmp r1, r2 */
    if (r1 != r2) {
        goto L_080E6BC8;
    }
    /* 080E6BBA: bne loc_80E6BC8 */
    /* 080E6BBC: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080E6BBE: ldr r5, [r5,#oBattleObject_RelatedObject1Ptr] */
    r5 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E6BC0: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        R5 = r5;
        SYNC_SNAP(R1, R2) LR = (u32)0x80E6BC4 | 1u;
        CALL_LEAF(sprite_setPalette, 0x80E6BC4);
        SYNC_CHECK(0x80E6BC4, R1, R2);
        lr = LR;
        RET_ASSERT(0x80E6BC4);
    }
    /* 080E6BC4: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080E6BC6: b locret_80E6BCE */
    goto L_080E6BCE;
L_080E6BC8:;
    /* 080E6BC8: add r3, #1 */
    r3 = r3 + 1;
    /* 080E6BCA: cmp r3, #3 */
    if ((s32)r3 <= (s32)3) {
        goto L_080E6BAA;
    }
    /* 080E6BCC: ble loc_80E6BAA */
L_080E6BCE:;
    /* 080E6BCE: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_setRelatedSpritePaletteByParam1_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_setRelatedSpritePaletteByParam1);
    LR = return_address;
}

/*
 * battle_setRelatedSpritePaletteByParam1(r5 = battle_object) -> nothing. The other results its contract lists
 * (r5) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_setRelatedSpritePaletteByParam1(void) {
    battle_setRelatedSpritePaletteByParam1_typed(R5);
    return DONE;
}

/* ── t4_0x56_80E6BDC ── */
/*
 * t4_0x56_80E6BDC: State dispatcher for a battle object: starts a time freeze, runs a screen dim/undim step, or
 * ends the time freeze, based on the object's current state byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6BDC-080E6BFC THUMB, bn6f asm31.s:110146). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x56_80E6BDC_typed) */
static Next L_t4_0x56_80E6BDC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E6BDC:;
    /* 080E6BDC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6BDE: ldr r1, off_80E6BEC // =off_80E6BF0 */
    r1 = A_off_80E6BF0;
    /* 080E6BE0: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E6BE2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E6BE4: mov lr, pc */
    lr = 0x80E6BE8;
    /* 080E6BE6: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E6BE8, 0)) {
            RET_MISMATCH(0x80E6BE8);
        }
    }
    /* 080E6BE8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x56_80E6BDC_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x56_80E6BDC);
    LR = return_address;
    return R0;
}

/*
 * t4_0x56_80E6BDC(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x56_80E6BDC(void) {
    R0 = t4_0x56_80E6BDC_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_dimStateUpdate ── */
/*
 * object_dimStateUpdate: Per-frame state handler for a battle object, dispatching on its current action to dim
 * the screen, run a middle state, or undim the screen
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6BFC-080E6C1C THUMB, bn6f asm31.s:110168). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_dimStateUpdate_typed) */
static Next L_object_dimStateUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E6BFC:;
    /* 080E6BFC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6BFE: ldr r1, off_80E6C0C // =off_80E6C10 */
    r1 = A_off_80E6C10;
    /* 080E6C00: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E6C02: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E6C04: mov lr, pc */
    lr = 0x80E6C08;
    /* 080E6C06: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E6C08, 0)) {
            RET_MISMATCH(0x80E6C08);
        }
    }
    /* 080E6C08: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 object_dimStateUpdate_typed(u32 a2, u32 a3, u32 a4, u32 battle_object, u32 a6, u32 a7, u32 a8, u32 a9,
                                       u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_dimStateUpdate);
    LR = return_address;
    return R0;
}

/*
 * object_dimStateUpdate(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11
 * = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_dimStateUpdate(void) {
    R0 = object_dimStateUpdate_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_dispatchPanelPatternDelay_80E6C1C ── */
/*
 * battleObject_dispatchPanelPatternDelay_80E6C1C: Proposed name:
 * battleObject_dispatchPanelPatternDelay_80E6C1C. Runs the current phase handler of a battle object by indexing
 * a one-entry table with CurPhase, which here is battle_panelPatternDelayUpdate.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6C1C-080E6C34 THUMB, bn6f asm31.s:110188). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchPanelPatternDelay_80E6C1C_typed) */
static Next L_battleObject_dispatchPanelPatternDelay_80E6C1C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E6C1C:;
    /* 080E6C1C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6C1E: ldr r1, off_80E6C2C // =off_80E6C30 */
    r1 = A_off_80E6C30;
    /* 080E6C20: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080E6C22: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E6C24: mov lr, pc */
    lr = 0x80E6C28;
    /* 080E6C26: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E6C28, 0)) {
            RET_MISMATCH(0x80E6C28);
        }
    }
    /* 080E6C28: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 battleObject_dispatchPanelPatternDelay_80E6C1C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                                u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                                u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchPanelPatternDelay_80E6C1C);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchPanelPatternDelay_80E6C1C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8,
 * r9 = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchPanelPatternDelay_80E6C1C(void) {
    R0 = battleObject_dispatchPanelPatternDelay_80E6C1C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c,
                                                              cpu.v);
    return DONE;
}

/* ── battle_panelPatternDelayUpdate ── */
/*
 * battle_panelPatternDelayUpdate: Phase step for a battle object that waits ~2 seconds, then stamps its
 * panel-type pattern onto the field at the halfway point and finishes, playing a per-variant sound effect.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6C34-080E6C8C THUMB, bn6f asm31.s:110209). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_panelPatternDelayUpdate_typed) */
static Next L_battle_panelPatternDelayUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E6C34:;
    /* 080E6C34: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080E6C36: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E6C38: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E6C46;
    }
    /* 080E6C3A: bne loc_80E6C46 */
    /* 080E6C3C: mov r0, #4 */
    r0 = 4;
    /* 080E6C3E: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080E6C40: mov r0, #0x78 */
    r0 = 0x78;
    nz = r0;
    /* 080E6C42: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6C44: b locret_80E6C70 */
    goto L_080E6C70;
L_080E6C46:;
    /* 080E6C46: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E6C48: sub r0, #1 */
    r0 = r0 - 1;
    /* 080E6C4A: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E6C4C: cmp r0, #0x3c */
    if (r0 == 0x3C) {
        goto L_080E6C5E;
    }
    /* 080E6C4E: beq loc_80E6C5E */
    /* 080E6C50: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080E6C52: bgt locret_80E6C70 */
    if (COND_GT) {
        goto L_080E6C70;
    }
    /* 080E6C54: mov r0, #8 */
    r0 = 8;
    /* 080E6C56: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E6C58: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E6C5A: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E6C5C: b locret_80E6C70 */
    goto L_080E6C70;
L_080E6C5E:;
    /* 080E6C5E: bl battle_applyPanelPattern */
    {
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80E6C62 | 1u;
        CALL_LEAF(battle_applyPanelPattern, 0x80E6C62);
        SYNC_CHECK(0x80E6C62, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x80E6C62);
    }
    /* 080E6C62: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080E6C64: lsr r0, r0, #1 */
    r0 = (r0 >> 1);
    /* 080E6C66: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 080E6C68: ldr r1, off_80E6C74 // =byte_80E6C78 */
    r1 = A_byte_80E6C78;
    /* 080E6C6A: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 080E6C6C: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80E6C70 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80E6C70);
        SYNC_CHECK(0x80E6C70, R4, R5, R6);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E6C70);
    }
L_080E6C70:;
    /* 080E6C70: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_panelPatternDelayUpdate_typed(u32 battle_object_self, u32 a7) {
    R5 = battle_object_self;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_panelPatternDelayUpdate);
    LR = return_address;
    return R0;
}

/*
 * battle_panelPatternDelayUpdate(r5 = battle_object_self, r7 = a7) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_panelPatternDelayUpdate(void) {
    R0 = battle_panelPatternDelayUpdate_typed(R5, R7);
    return DONE;
}

/* ── battleObject_spawnType4Obj56WithParent_80E6C8C ── */
/*
 * battleObject_spawnType4Obj56WithParent_80E6C8C: Proposed name: battleObject_spawnType4LinkedChild_80E6C8C. Spawns a type 4 battle object tied to
 * the calling object, copying its position field and storing a link back to the parent.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E6C8C-080E6CAA
 * THUMB, bn6f asm31.s:110253). Contract: inputs r0 r1 r2 r3 r4 r5 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E6C8C_typed) */
static Next L_battleObject_spawnType4Obj56WithParent_80E6C8C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E6C8C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E6C8E: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E6C90: mov r0, #0x56 */
    r0 = 0x56;
    /* 080E6C92: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80E6C96 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E6C96);
        SYNC_CHECK(0x80E6C96, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E6C96);
    }
    /* 080E6C96: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E6C98: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E6C9A: beq locret_80E6CA8 */
    if (COND_EQ) {
        goto L_080E6CA8;
    }
    /* 080E6C9C: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E6C9E: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080E6CA0: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080E6CA2: mov r1, #0 */
    r1 = 0;
    /* 080E6CA4: str r1, [r0,#0x2c] */
    ST32(r0 + 0x2C, r1);
    /* 080E6CA6: str r7, [r0,#0x30] */
    ST32(r0 + 0x30, r7);
L_080E6CA8:;
    /* 080E6CA8: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E6C8C_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battleObject_spawnType4Obj56WithParent_80E6C8C);
    LR = return_address;
}

/*
 * battleObject_spawnType4Obj56WithParent_80E6C8C(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r7 = a7) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnType4Obj56WithParent_80E6C8C(void) {
    sub_80E6C8C_typed(R0, R1, R2, R3, R4, R5, R7);
    return DONE;
}

/* ── battle_applyPanelPattern ── */
/*
 * battle_applyPanelPattern: Stamps a per-attack 3x6 panel-type pattern (from a table indexed by Param1 and
 * Alliance) onto battle panels whose flags match a required state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6CAA-080E6DFC THUMB, bn6f asm31.s:110276). Contract: inputs r5 r7 r10 lr; outputs r2 r3 r5 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_applyPanelPattern_typed) */
static Next L_battle_applyPanelPattern(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E6CAA: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080E6CAC: sub sp, sp, #4 */
    SP = SP - 4;
    /* 080E6CAE: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080E6CB0: mov r2, #0xc */
    r2 = 0xC;
    /* 080E6CB2: mul r0, r2 */
    r0 = r0 * r2;
    /* 080E6CB4: ldr r1, off_80E6E40 // =byte_80E6D0C */
    r1 = A_byte_80E6D0C;
    /* 080E6CB6: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E6CB8: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080E6CBA: mov r3, #0xa */
    r3 = 0xA;
    /* 080E6CBC: mul r1, r3 */
    r1 = r1 * r3;
    /* 080E6CBE: mul r1, r2 */
    r1 = r1 * r2;
    /* 080E6CC0: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E6CC2: str r0, [sp] */
    ST32(SP, r0);
    /* 080E6CC4: mov r6, #1 */
    r6 = 1;
L_080E6CC6:;
    /* 080E6CC6: mov r4, #1 */
    r4 = 1;
L_080E6CC8:;
    /* 080E6CC8: mov r0, r4 */
    r0 = r4;
    /* 080E6CCA: mov r1, r6 */
    r1 = r6;
    /* 080E6CCC: mov r2, #0x10 */
    r2 = 0x10;
    /* 080E6CCE: mov r3, #0x40 */
    r3 = 0x40;
    /* 080E6CD0: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E6CD2: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6) LR = (u32)0x80E6CD6 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80E6CD6);
        SYNC_CHECK(0x80E6CD6, R5, R6);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E6CD6);
    }
    /* 080E6CD6: tst r0, r0 */
    nz = r0 & r0;
    /* 080E6CD8: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E6CDA: beq loc_80E6CFA */
    if (COND_EQ) {
        goto L_080E6CFA;
    }
    /* 080E6CDC: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080E6CDE: sub r3, r6, #1 */
    r3 = r6 - 1;
    /* 080E6CE0: lsl r3, r3, #2 */
    r3 = (r3 << 2);
    /* 080E6CE2: ldr r2, [r3,r2] */
    r2 = LD32(r3 + r2);
    /* 080E6CE4: sub r3, r4, #1 */
    r3 = r4 - 1;
    /* 080E6CE6: lsl r3, r3, #2 */
    {
        u32 t = (r3 << 2);
        c = ((r3 >> 30) & 1);
        r3 = t;
    }
    /* 080E6CE8: lsr r2, r3 */
    r2 = LSR_REG(r2, (r3 & 0xFF));
    /* 080E6CEA: mov r3, #0xf */
    r3 = 0xF;
    /* 080E6CEC: and r2, r3 */
    r2 = r2 & r3;
    /* 080E6CEE: push {r0-r2} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
    }
    /* 080E6CF0: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E6CF4 | 1u;
        CALL_LEAF(object_setPanelType, 0x80E6CF4);
        SYNC_CHECK(0x80E6CF4, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E6CF4);
    }
    /* 080E6CF4: pop {r0-r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        SP = a + 12;
    }
    /* 080E6CF6: bl battle_spawnPanelEffectById */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80E6CFA | 1u;
        CALL_LEAF(battle_spawnPanelEffectById, 0x80E6CFA);
        SYNC_CHECK(0x80E6CFA, R4, R5, R6);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E6CFA);
    }
L_080E6CFA:;
    /* 080E6CFA: add r4, #1 */
    r4 = r4 + 1;
    /* 080E6CFC: cmp r4, #6 */
    if ((s32)r4 <= (s32)6) {
        goto L_080E6CC8;
    }
    /* 080E6CFE: ble loc_80E6CC8 */
    /* 080E6D00: mov r4, #1 */
    r4 = 1;
    /* 080E6D02: add r6, #1 */
    r6 = r6 + 1;
    /* 080E6D04: cmp r6, #3 */
    if ((s32)r6 <= (s32)3) {
        goto L_080E6CC6;
    }
    /* 080E6D06: ble loc_80E6CC6 */
    /* 080E6D08: add sp, sp, #4 */
    SP = SP + 4;
    /* 080E6D0A: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, and LR is kept as GUEST_CALL keeps it
 */
static void battle_applyPanelPattern_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_applyPanelPattern);
    LR = return_address;
}

/*
 * battle_applyPanelPattern(r5 = a5, r7 = a7) -> nothing. The other results its contract lists (r2 r3 r5 r7)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_applyPanelPattern(void) {
    battle_applyPanelPattern_typed(R5, R7);
    return DONE;
}

/* ── battle_spawnPanelEffectById ── */
/*
 * battle_spawnPanelEffectById: Spawns an effect object at a caller-given battle panel only when the id in r2
 * matches one of five entries in a lookup table, using the matched entry's byte as a spawn parameter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E6DFC-080E6E44 THUMB, bn6f asm31.s:110359). Contract: inputs r0 r1 r2 lr; outputs r2 r3 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnPanelEffectById_typed) */
static Next L_battle_spawnPanelEffectById(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, lr = LR;
    /* 080E6DFC: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080E6DFE: mov r4, #0 */
    r4 = 0;
L_080E6E00:;
    /* 080E6E00: mov r3, r4 */
    r3 = r4;
    /* 080E6E02: lsl r3, r3, #1 */
    r3 = (r3 << 1);
    /* 080E6E04: ldr r6, off_80E6E30 // =byte_80E6E34 */
    r6 = A_byte_80E6E34;
    /* 080E6E06: add r6, r6, r3 */
    r6 = r6 + r3;
    /* 080E6E08: ldrb r3, [r6] */
    r3 = LD8(r6);
    /* 080E6E0A: ldrb r6, [r6,#1] */
    r6 = LD8(r6 + 1);
    /* 080E6E0C: cmp r2, r3 */
    if (r2 != r3) {
        goto L_080E6E26;
    }
    /* 080E6E0E: bne loc_80E6E26 */
    /* 080E6E10: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        SYNC_SNAP(R3, R4, R6) LR = (u32)0x80E6E14 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80E6E14);
        SYNC_CHECK(0x80E6E14, R3, R4, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E6E14);
    }
    /* 080E6E14: mov r2, r1 */
    r2 = r1;
    /* 080E6E16: mov r1, r0 */
    r1 = r0;
    /* 080E6E18: mov r3, #8 */
    r3 = 8;
    /* 080E6E1A: mov r4, #2 */
    r4 = 2;
    /* 080E6E1C: lsl r6, r6, #0x10 */
    r6 = (r6 << 16);
    /* 080E6E1E: orr r4, r6 */
    r4 = r4 | r6;
    /* 080E6E20: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        LR = (u32)0x80E6E24 | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80E6E24);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E6E24);
    }
    /* 080E6E24: b locret_80E6E2C */
    goto L_080E6E2C;
L_080E6E26:;
    /* 080E6E26: add r4, #1 */
    r4 = r4 + 1;
    /* 080E6E28: cmp r4, #5 */
    if ((s32)r4 < (s32)5) {
        goto L_080E6E00;
    }
    /* 080E6E2A: blt loc_80E6E00 */
L_080E6E2C:;
    /* 080E6E2C: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, and LR is kept as GUEST_CALL keeps it
 */
static void battle_spawnPanelEffectById_typed(u32 panel_column, u32 panel_row, u32 id) {
    R0 = panel_column;
    R1 = panel_row;
    R2 = id;
    u32 return_address = LR;
    run(L_battle_spawnPanelEffectById);
    LR = return_address;
}

/*
 * battle_spawnPanelEffectById(r0 = panel_column, r1 = panel_row, r2 = id) -> nothing. The other results its
 * contract lists (r2 r3 r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnPanelEffectById(void) {
    battle_spawnPanelEffectById_typed(R0, R1, R2);
    return DONE;
}
