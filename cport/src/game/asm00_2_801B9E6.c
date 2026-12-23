/*
 * asm00_2_801B9E6.c: readable functions of bn6f asm00_2.s, from 0x0801B9E6, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── RunAIAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_battle_runPwrAtkStep_result;
/* register form: generated wrapper: battle_runPwrAtkStep has no typed C interface yet */
static inline call_battle_runPwrAtkStep_result call_battle_runPwrAtkStep(u32 r2, u32 r4, u32 r5, u32 r6, AIAttackVars *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runPwrAtkStep);
    return (call_battle_runPwrAtkStep_result){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

/* RunAIAttack: 0801B9E6-0801BA12 THUMB, bn6f asm00_2.s:26847
 *
 * Runs the current AI attack. Actions 0x10 and up use the power attack step
 * while its state is 1; otherwise the handler is taken from the attack jump
 * table. Actions below 0x10 index the table that r0 points to on entry.
 * r4, r6 and r7 are restored to their entry values, as the original's
 * push/pop does. */

typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} AIAttackRegs;

/* register form: the calls above leave the AI pointers in r4, r6 and r7.
 * The original's pop puts the entry values back, so they are written back here. */
static void restore_pointer_regs(u32 entryR4, u32 entryR6, u32 entryR7) {
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
}

/* Calls one AI attack handler through its code address. The handler sees
 * r0 = its address, r1 = table offset, r2 = r2Value, r4/r6/r7 = AI pointers,
 * the flags of the offset shift, and the other registers as on entry.
 * Restores r4, r6, r7 afterwards.
 * register form: the handler call takes its arguments in guest registers. */
static AIAttackRegs call_attack_handler(u32 handler, u32 tableOffset, u32 r2Value,
                                        u32 aiData, u32 aiState, u32 attackVars,
                                        u32 savedR4, u32 savedR6, u32 savedR7) {
    R0 = handler;
    R1 = tableOffset;
    R2 = r2Value;
    R4 = aiData;
    R6 = aiState;
    R7 = attackVars;
    /* N/Z from the offset, C = V = 0 (the offset is at most 0x3FC) */
    SET_FLAGS_ADD(tableOffset, 0);
    GUEST_CALL_ADDR(handler);
    restore_pointer_regs(savedR4, savedR6, savedR7);
    return (AIAttackRegs){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

static AIAttackRegs run_ai_attack(u32 entryR0, u32 entryR2, BattleObject *battle,
                                  u32 r8, u32 r9, u32 r11, u32 r12,
                                  u32 savedR4, u32 savedR6, u32 savedR7) {
    AIData *aiData = battle->AIDataPtr;
    u32 aiState = (uintptr_t)aiData + oAIData_AIState;
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)aiData + oAIData_AttackVars);
    u32 curAction = battle->CurAction;

    /* Below 0x10 the table is the one r0 pointed to on entry */
    u32 tableBase = entryR0;
    u32 tableIndex = curAction;
    u32 handlerR2 = entryR2;

    if (curAction >= CUR_ACTION_PLAY_ANIM_WAIT) {
        u32 pwrAtkState = attackVars->PwrAtkState;
        if (pwrAtkState == 1) {
            /* Power attack in progress: run its step instead */
            call_battle_runPwrAtkStep_result step = call_battle_runPwrAtkStep(
                pwrAtkState, (uintptr_t)aiData, (u32)(uintptr_t)battle, aiState, attackVars, r8, r9, r11, r12);
            restore_pointer_regs(savedR4, savedR6, savedR7);
            return (AIAttackRegs){ step.r1, step.r3, step.r5, step.r8,
                                   step.r9, step.r10, step.r11, step.r12 };
        }
        /* Actions 0x10 and up use the second half of the jump table */
        tableBase = A_AIAttackJumptable;
        tableIndex = curAction - 0x10;
        handlerR2 = pwrAtkState;
    }

    return call_attack_handler(LD32(tableBase + tableIndex * 4),
                               tableIndex << 2, handlerR2,
                               (uintptr_t)aiData, aiState, (uintptr_t)attackVars,
                               savedR4, savedR6, savedR7);
}

/* RunAIAttack entry point: thin adapter over run_ai_attack */
Next RunAIAttack(void) {
    AIAttackRegs out = run_ai_attack(R0, R2, G(BattleObject, R5), R8, R9, R11, R12, R4, R6, R7);
    R1 = out.r1, R3 = out.r3, R5 = out.r5, R8 = out.r8,
    R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── applyDamageToPlayer_801ba12 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_total_damage_taken(BattleObject *battleObject_addr, u32 damage);
/* generated wrapper: battle_aiAddTotalDamageTaken_8010548 calls its typed function add_total_damage_taken directly (C values, no guest registers) */
static inline void call_battle_aiAddTotalDamageTaken_8010548(u32 damage, BattleObject *battleObject_addr) {
    add_total_damage_taken(battleObject_addr, damage);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_applyDamageToPlayer_801ba12(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
/* generated wrapper: object_subtractHP calls its typed function subtract_object_hp directly (C values, no guest registers) */
static inline u32 call_object_subtractHP(u32 damage, BattleObject *object) {
    return subtract_object_hp(object, damage).new_hp;
}

typedef struct { u32 r0, r1, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){ R0, R1, R2 };
}

typedef struct { u32 r1, r2; bool z, n; } call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_applyDamageToPlayer_801ba12;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_applyDamageToPlayer_801ba12 call_PlaySoundEffect_applyDamageToPlayer_801ba12(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_applyDamageToPlayer_801ba12){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3; } call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){ R2, R3 };
}

AllianceAiResult battle_alliance_ai_check(BattleObject *battleObjectAddr);
/* generated wrapper: battle_isAllianceActiveAndAiFlag0x4000_802DD2A calls its typed function battle_alliance_ai_check directly (C values, no guest registers) */
static inline u32 call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(BattleObject *battleObjectAddr) {
    return battle_alliance_ai_check(battleObjectAddr).activeAndFlagged;
}

AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIData_Unk_44_Flag calls its typed function set_ai_data_flags directly (C values, no guest registers) */
static inline void call_SetAIData_Unk_44_Flag(u32 flag_bits, BattleObject *battle_object) {
    set_ai_data_flags(flag_bits, battle_object);
}

typedef struct { u32 r2; } call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){ R2 };
}

typedef struct { u32 r2, r3, r5, r6; } call_sub_801A200_result;
/* register form: generated wrapper: battleObject_onCollision_801A200 has no typed C interface yet */
static inline call_sub_801A200_result call_sub_801A200(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_onCollision_801A200);
    return (call_sub_801A200_result){ R2, R3, R5, R6 };
}

/* Apply pending collision damage to the player object: record in AI tally, check
 * the undershirt (shield) flag, subtract HP, play the hurt SFX (or its dark-network
 * variant), flash the sprite white if still alive, then always subtract the collision
 * HP-bar value and handle death flags. */
static void apply_damage_to_player(BattleObject *player, CollisionData *collision, u32 r10_val) {
    u16 damage = LD16((u32)(uintptr_t)collision + oCollisionData_FinalDamage);

    if (damage != 0) {
        /* Add this hit to the AI's running damage tally. */
        call_battle_aiAddTotalDamageTaken_8010548(damage, player);

        /* Undershirt / navi-shield protection: if the object has the
         * shield flag (bit 0x40000) and the incoming damage would
         * kill it outright, clamp damage so HP stays at 1. */
        u16 hp = LD16((u32)(uintptr_t)player + oBattleObject_HP);
        if ((s32)hp > 1) {
            u32 obj_flags = call_object_getFlag_applyDamageToPlayer_801ba12(player);
            if ((obj_flags & 0x40000) != 0) {
                hp = LD16((u32)(uintptr_t)player + oBattleObject_HP);
                if ((s32)hp <= (s32)damage) {
                    damage = hp - 1;
                }
            }
        }

        /* Subtract the (possibly clamped) damage from the player object. */
        u32 subtract_res =
            call_object_subtractHP(damage, player);
        u32 hp_remaining = subtract_res;

        /* Pick the hurt sound: default 0x6D, or 0x6B for a dark-network navi. */
        u16 name_id = LD16((u32)(uintptr_t)player + oBattleObject_NameID);
        call_unpackVerActorTyAndAIIdx_800F29C_result unpack_res =
            call_unpackVerActorTyAndAIIdx_800F29C(name_id);

        if (unpack_res.r0 == 2) {
            u8 alliance = LD8((u32)(uintptr_t)player + oBattleObject_Alliance);
            call_battle_networkInvert_result invert_res =
                call_battle_networkInvert(alliance);
            if (invert_res.z) {
                /* Network result is zero → dark-network hurt sound. */
                unpack_res.r0 = 0x6B;
            } else {
                unpack_res.r0 = 0x6D;
            }
        } else {
            unpack_res.r0 = 0x6D;
        }
        u32 sfx_id = unpack_res.r0;

        /* register form: r2 for PlaySoundEffect comes from the previous
         * unpack/invert calls as a register side-effect of the original. */
        R2 = unpack_res.r2;
        call_PlaySoundEffect_applyDamageToPlayer_801ba12(sfx_id, unpack_res.r2);

        /* r10_val is used only by the trailing battleObject_onCollision_801A200 wrapper below. */
        (void)r10_val;

        if (hp_remaining != 0) {
            /* Flash the sprite white, then fall through to the
             * collision-HP-bar subtraction. */
            call_sprite_forceWhitePalette((u32)(uintptr_t)player);
            u16 col_val = LD16((u32)(uintptr_t)collision + 0x8C);
            call_object_subtractHP(col_val, player);

            if (LD16((u32)(uintptr_t)player + oBattleObject_HP) != 0) {
                call_sub_801A200((u32)(uintptr_t)player);
                return;
            }
        } else {
            /* HP hit zero on the first subtract: skip white flash and the
             * second HP subtraction entirely (original beq loc_801BA76). */
        }

        /* Death handling (reached from both paths when HP reaches zero). */
        {
            u32 ai_res =
                call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(player);
            if (ai_res != 0) {
                /* AI side active: flag 0x8000000 in AI data. */
                call_SetAIData_Unk_44_Flag(A__text, player);
            } else {
                /* Normal object: set death flag. */
                call_object_setFlag2(1, (u32)(uintptr_t)player);
            }
        }

        call_sub_801A200((u32)(uintptr_t)player);
        return;
    }

    /* damage == 0: skip directly to the collision HP-bar subtraction. */
    {
        u16 col_val = LD16((u32)(uintptr_t)collision + 0x8C);
        call_object_subtractHP(col_val, player);

        if (LD16((u32)(uintptr_t)player + oBattleObject_HP) != 0) {
            call_sub_801A200((u32)(uintptr_t)player);
            return;
        }

        u32 ai_res =
            call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(player);
        if (ai_res != 0) {
            call_SetAIData_Unk_44_Flag(A__text, player);
        } else {
            call_object_setFlag2(1, (u32)(uintptr_t)player);
        }

        call_sub_801A200((u32)(uintptr_t)player);
    }
}

Next applyDamageToPlayer_801ba12(void) {
    apply_damage_to_player(G(BattleObject, R5), G(CollisionData, R6), R10);
    RETURN_TO_CALLER();
}

/* ── battle_object_postAction4CheckClearFlags_801BA92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(BattleObject *object) {
    return get_object_flags2(object);
}

u32 clear_flags_and_reset_status_timer(BattleObject *battleObject_addr);
/* generated wrapper: battle_object_clearFlagsAndCollisionCounter_801A284 calls its typed function clear_flags_and_reset_status_timer directly (C values, no guest registers) */
static inline u32 call_battle_object_clearFlagsAndCollisionCounter_801A284(BattleObject *battleObject_addr) {
    return clear_flags_and_reset_status_timer(battleObject_addr);
}

enum {
    OBJECT_FLAG2_HOLD_CLEAR = 1u << 14,  /* while set, nothing is cleared */
    OBJECT_FLAG2_CLEAR_READY = 1u << 1   /* must be set for the clear to happen */
};

enum {
    POST_ACTION4_CHECKED_ACTION = 4      /* the only action during which the clear can happen */
};

enum {
    POST_ACTION4_NOT_IN_ACTION = 0,
    POST_ACTION4_NOT_CLEARED = 1,
    POST_ACTION4_CLEARED = 2
};

/* Post-action 4 check. Does nothing unless the object's current action is the checked one.
 * During that action, its flags and collision counter are cleared once the
 * ready flag is set and the hold flag is not.
 * object_ref is the address of obj, handed to the callees and back to the caller
 * through object_out. leftover_value is replaced only when the clear runs. */
static u32 battle_object_postAction4CheckClearFlags(BattleObject *obj, BattleObject *object_ref,
                                                    u32 *object_out, u32 *leftover_value) {
    *object_out = (uintptr_t)object_ref;

    if (obj->CurAction != POST_ACTION4_CHECKED_ACTION)
        return POST_ACTION4_NOT_IN_ACTION;

    if (call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(object_ref) & OBJECT_FLAG2_HOLD_CLEAR)
        return POST_ACTION4_NOT_CLEARED;

    if (!(call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(object_ref) & OBJECT_FLAG2_CLEAR_READY))
        return POST_ACTION4_NOT_CLEARED;

    *leftover_value = call_battle_object_clearFlagsAndCollisionCounter_801A284(object_ref);
    return POST_ACTION4_CLEARED;
}

/* battle_object_postAction4CheckClearFlags_801BA92(r5 = object) -> r0, r3.
 * The original pops r4 on return, so r4 is left as it was on entry.
 * r3 changes only when the clear-flags call runs. */
Next battle_object_postAction4CheckClearFlags_801BA92(void) {
    u32 object;
    u32 leftover_value = R3;
    R0 = battle_object_postAction4CheckClearFlags(G(BattleObject, R5), G(BattleObject, R5), &object, &leftover_value);
    R5 = object;
    R3 = leftover_value;
    RETURN_TO_CALLER();
}

/* ── battle_checkObjectAction6Flag_801BABE ── */
u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object) {
    return get_object_flags2(object);
}

typedef struct {
    u32 hitState;
} call_battleObject_clearHitFlags_801A29A_result;

/* register form: generated wrapper: battleObject_clearHitFlags_801A29A has no typed C interface yet */
static inline call_battleObject_clearHitFlags_801A29A_result call_battleObject_clearHitFlags_801A29A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearHitFlags_801A29A);
    return (call_battleObject_clearHitFlags_801A29A_result){ R3 };
}

enum {
    HIT_CLEAR_REQUIRED_ACTION = 6,
    ACTION6_CLEAR_HIT_MASK = 0x02,
    ACTION6_INACTIVE = 0,
    ACTION6_FLAG_CLEAR = 1,
    ACTION6_HIT_CLEARED = 2
};

/* Clear the object's hit state when action 6 has the required collision flag. */
static u32 check_object_action6_flag(BattleObject *object, BattleObject *objectAddress,
                                     u32 *returnedObject) {
    *returnedObject = (uintptr_t)objectAddress;

    if (object->CurAction != HIT_CLEAR_REQUIRED_ACTION)
        return ACTION6_INACTIVE;

    u32 flags = call_object_getFlag2(objectAddress);
    if ((flags & ACTION6_CLEAR_HIT_MASK) == 0)
        return ACTION6_FLAG_CLEAR;

    call_battleObject_clearHitFlags_801A29A((uintptr_t)objectAddress);
    return ACTION6_HIT_CLEARED;
}

Next battle_checkObjectAction6Flag_801BABE(void) {
    u32 returnedObject;
    R0 = check_object_action6_flag(G(BattleObject, R5), G(BattleObject, R5), &returnedObject);
    R5 = returnedObject;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearCollisionIfHitAction_801BADE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battleObject_resetCollisionState(BattleObject *object_addr);
/* generated wrapper: battleObject_resetCollisionState_801A2B0 calls its typed function battleObject_resetCollisionState directly (C values, no guest registers) */
static inline void call_battleObject_resetCollisionState_801A2B0(BattleObject *object_addr) {
    battleObject_resetCollisionState(object_addr);
}

/* Clears collision state for a battle object whose current action is 7 when its
 * collision data holds a non-zero final damage.
 * Returns 1 if the collision state was reset, else 0.
 * On a reset, objectAddr receives the address of the object that was reset;
 * otherwise it is left as it was. */
#define ACTION_HIT_CLEAR 7

static u32 battleObject_clearCollisionIfHitAction(BattleObject *battleObject, const CollisionData *collision,
                                                  u32 *objectAddr) {
    /* Only the one action triggers the reset. */
    if (battleObject->CurAction != ACTION_HIT_CLEAR)
        return 0;

    /* Nothing to clear unless some damage landed. */
    if (collision->FinalDamage == 0)
        return 0;

    *objectAddr = (uintptr_t)battleObject;
    call_battleObject_resetCollisionState_801A2B0(G(BattleObject, *objectAddr));
    return 1;
}

/* battleObject_clearCollisionIfHitAction_801BADE: r5 = battle object, r6 = collision data -> r0 = 0/1.
 * The original pushes and pops r4, so r4 is the same on exit as on entry. */
Next battleObject_clearCollisionIfHitAction_801BADE(void) {
    u32 saved_r4 = R4;
    u32 object_addr = R5;
    R0 = battleObject_clearCollisionIfHitAction(G(BattleObject, R5), G(CollisionData, R6), &object_addr);
    R5 = object_addr;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_reservePanel ── */
/* Flag bits, named by what they record. */
enum {
    PANEL_FLAG_RESERVED = 0x80,              /* panel has a reserver */
    OBJECT_FLAG_HAS_RESERVED_PANEL = 0x20,   /* object has reserved a panel */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *panel; u32 aux_a; u32 aux_b; u32 aux_c; bool carry; bool overflow; } call_object_getPanelDataOffset_result_object_reservePanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_reservePanel call_object_getPanelDataOffset_object_reservePanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_reservePanel){
        R0 == 0 ? NULL : G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of reserve_panel. The adapter writes its three output values from it.
 * result: 1 if the panel was reserved, else 0.
 * object_flags: OBJECT_FLAG_HAS_RESERVED_PANEL when reserved, else the callee's aux_a.
 * panel_flags_or_reserver: the panel's existing reserver when already reserved,
 *   PANEL_FLAG_RESERVED when reserved now, else the callee's aux_b. */

/* Reserve the panel for an object. The panel must exist and have no reserver yet.
 * On success the panel records the object as its reserver and gets PANEL_FLAG_RESERVED,
 * and the object gets OBJECT_FLAG_HAS_RESERVED_PANEL. */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    call_object_getPanelDataOffset_result_object_reservePanel found = call_object_getPanelDataOffset_object_reservePanel(panel_x, panel_y);
    reserve_panel_result res;
    PanelData *panel;
    BattleObject *reserver;

    res.result = 0;
    res.object_flags = found.aux_a;
    res.panel_flags_or_reserver = found.aux_b;
    if (found.panel == NULL)               /* no panel here */
        return res;
    panel = found.panel;

    reserver = panel->ReserverObjectPtr;
    res.panel_flags_or_reserver = (uintptr_t)reserver;   /* the reserver's address as a value */
    if (reserver != NULL)                  /* already reserved by someone */
        return res;

    panel->ReserverObjectPtr = (BattleObject *)object;
    panel->Flags |= PANEL_FLAG_RESERVED;
    object->Flags |= OBJECT_FLAG_HAS_RESERVED_PANEL;

    res.result = 1;
    res.object_flags = OBJECT_FLAG_HAS_RESERVED_PANEL;
    res.panel_flags_or_reserver = PANEL_FLAG_RESERVED;
    return res;
}

/* object_reservePanel(x, y, object) -> 1 if reserved, else 0 */
Next object_reservePanel(void) {
    reserve_panel_result res = reserve_panel(R0, R1, G(ObjectHeader, R5));
    R0 = res.result;
    R1 = res.object_flags;
    R2 = res.panel_flags_or_reserver;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_removePanelReserve ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_removePanelReserve;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_removePanelReserve call_object_getPanelDataOffset_object_removePanelReserve(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_removePanelReserve){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_removePanelReserve: clears the reservation on a panel if the given
 * object holds it. Returns 1 if released, else 0.
 *
 * Register notes (from the original's flag and register behavior):
 *   - r1 holds the panel flags after a release, the reserver pointer on a
 *     mismatch, and the lookup's r1 when there is no panel.
 *   - r2 is 0x80 after a release, and the lookup's r2 otherwise.
 *   - r3 and lr are left behind by the lookup call; nothing here writes them.
 *   - C and V come from the lookup when there is no panel, and from the
 *     reserver compare otherwise. The adapter reproduces them with a CMP.
 */


/* Picks CMP operands that set C and V to the given values. Z and N are set
 * separately by the adapter. */
static void cmp_operands_for_cv(bool c, bool v, u32 *a, u32 *b) {
    if (c && !v) {          /* 1 - 0: no borrow, no overflow */
        *a = 1;          *b = 0;
    } else if (!c && !v) {  /* 0 - 1: borrow, no overflow */
        *a = 0;          *b = 1;
    } else if (c && v) {    /* 0x80000000 - 1: no borrow, overflow */
        *a = 0x80000000u; *b = 1;
    } else {                /* 0x7FFFFFFF - (-1): borrow, overflow */
        *a = 0x7FFFFFFFu; *b = 0xFFFFFFFFu;
    }
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver) {
    call_object_getPanelDataOffset_result_object_removePanelReserve lookup = call_object_getPanelDataOffset_object_removePanelReserve(gridX, gridY);
    RemovePanelReserveResult res;
    PanelData *panel = lookup.r0;

    if (panel == 0) {
        /* No panel here: flags are the lookup's own. */
        res.r0 = 0;
        res.r1 = lookup.r1;
        res.r2 = lookup.r2;
        cmp_operands_for_cv(lookup.c, lookup.v, &res.cmp_a, &res.cmp_b);
        return res;
    }

    BattleObject *reserverPtr = G(BattleObject, G(PanelData, panel)->ReserverObjectPtr);
    if (reserverPtr != reserver) {
        /* Another object holds the panel: compare flags as the original does. */
        res.r0 = 0;
        res.r1 = (uintptr_t)reserverPtr;
        res.r2 = lookup.r2;
        res.cmp_a = (uintptr_t)reserverPtr;
        res.cmp_b = reserver;
        return res;
    }

    /* Release the reservation and clear the 0x80 flag bit. */
    ST32((u32)(uintptr_t)panel + oPanelData_ReserverObjectPtr, 0);
    u32 flags = panel->Flags & ~0x80u;
    panel->Flags = flags;

    res.r0 = 1;
    res.r1 = flags;
    res.r2 = 0x80;
    res.cmp_a = (uintptr_t)reserverPtr;   /* equal operands: C = 1, V = 0 */
    res.cmp_b = reserver;
    return res;
}

/* object_removePanelReserve(r0 = grid x, r1 = grid y, r5 = reserving object) -> r0 */
Next object_removePanelReserve(void) {
    RemovePanelReserveResult res = remove_panel_reserve(R0, R1, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_getPanelDataField1C ── */
/*
 * object_getPanelDataField1C: Returns the word at offset 0x1C of the panel data for the given panel, or 0 if
 * there is none.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801BB6A-0801BB78
 * THUMB, bn6f asm00_2.s:27694). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_getPanelDataField1C_typed) */
static Next L_object_getPanelDataField1C(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 0801BB6A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801BB6C: bl object_getPanelDataOffset */
    {   LR = (u32)0x801BB70 | 1u; CALL_LEAF(object_getPanelDataOffset, 0x801BB70);  r0 = R0; lr = LR; RET_ASSERT(0x801BB70); }
    /* 0801BB70: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_0801BB76;
    /* 0801BB72: beq locret_801BB76 */
    /* 0801BB74: ldr r0, [r0,#0x1c] */
    r0 = LD32(r0 + 0x1C);
L_0801BB76:;
    /* 0801BB76: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void object_getPanelDataField1C_typed(u32 a0, u32 arguments_forwarded) {
    R0 = a0;
    R1 = arguments_forwarded;
    u32 return_address = LR;
    run(L_object_getPanelDataField1C);
    LR = return_address;
}

/*
 * object_getPanelDataField1C(r0 = a0, r1 = arguments_forwarded) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_getPanelDataField1C(void) {
    object_getPanelDataField1C_typed(R0, R1);
    return DONE;
}

/* ── RemoveBattleObjectPanelReserves ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r2, r3; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ G(PanelData, R0), R2, R3 };
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

/* Object header flag: only objects with this bit set are checked for panel reservations. */

/* The battle field's playable panels are numbered from 1. */
#define LAST_PANEL_X 7
#define LAST_PANEL_Y 4

/* Release every panel on the battle field that is reserved by this object. */
void remove_battle_object_panel_reserves(ObjectHeader *object) {
    if (!(object->Flags & OBJECT_FLAG_UNK_20))
        return;

    for (u32 y = LAST_PANEL_Y; y != 0; y--) {
        for (u32 x = LAST_PANEL_X; x != 0; x--) {
            PanelData *panel = call_object_getPanelDataOffset(x, y).r0;

            if (panel != 0 && (uintptr_t)panel->ReserverObjectPtr == (uintptr_t)object)
                call_object_removePanelReserve(x, y, (uintptr_t)object);
        }
    }
}

/* RemoveBattleObjectPanelReserves(r5 = battle object); r6 and r7 are left unchanged */
Next RemoveBattleObjectPanelReserves(void) {
    remove_battle_object_panel_reserves(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_updateSprite;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateSprite call_sprite_update_object_updateSprite(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateSprite){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Header-flag bits tested by object_updateSprite. */
#define OBJFLAG_UPDATE_ENABLE  0x01u /* clear: object does not tick its sprite */
#define OBJFLAG_NO_SPRITE_TICK 0x08u /* set: skip the sprite update entirely */
#define OBJFLAG_SKIP_TIMESTOP  0x10u /* set: keep ticking even while time is stopped */

/* Encode an N/Z pair as a value for SET_FLAGS_NZ (result 0 -> Z set, bit 31 -> N set). */
static u32 zn_operand(bool zero, bool negative) {
    if (zero) return 0u;
    if (negative) return 0x80000000u;
    return 1u;
}

/* What the adapter must write back: r0/r1 and the N/Z operand.
 * C and V are deliberately never set here: on every exit path the original
 * leaves them as the last called routine (battle_isPaused, battle_isTimeStop
 * or sprite_update) did, and the wrapper calls already left exactly that
 * state behind. Thumb TST (all the in-function tests) preserves C/V too. */

/* Tick one battle object's sprite: reload its animation if it changed, then
 * advance it, unless the battle state forbids updates this frame. */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj) {
    struct updateSprite_out out;

    call_battle_isPaused_result paused = call_battle_isPaused();
    if (!paused.z) {                       /* bne -> battle paused, nothing to do */
        out.r0 = paused.r0;
        out.r1 = paused.r1;
        out.zn_operand = zn_operand(paused.z, paused.n);
        return out;
    }

    u32 flags = obj->Flags;

    if ((flags & OBJFLAG_UPDATE_ENABLE) == 0) {      /* tst flags,#1 / beq */
        out.r0 = flags;
        out.r1 = OBJFLAG_UPDATE_ENABLE;
        out.zn_operand = flags & OBJFLAG_UPDATE_ENABLE;
        return out;
    }
    if ((flags & OBJFLAG_NO_SPRITE_TICK) != 0) {     /* tst flags,#8 / bne */
        out.r0 = flags;
        out.r1 = OBJFLAG_NO_SPRITE_TICK;
        out.zn_operand = flags & OBJFLAG_NO_SPRITE_TICK;
        return out;
    }

    /* Value the original still holds in its tail register here:
     * 0x10 if the time-stop check was skipped, else battle_isTimeStop's. */
    u32 tailValue;
    if ((flags & OBJFLAG_SKIP_TIMESTOP) == 0) {      /* tst flags,#0x10 falls through */
        call_battle_isTimeStop_result stopped = call_battle_isTimeStop();
        if (!stopped.z) {                            /* bne -> time stopped, leave as is */
            out.r0 = stopped.r0;
            out.r1 = stopped.r1;
            out.zn_operand = zn_operand(stopped.z, stopped.n);
            return out;
        }
        tailValue = stopped.r1;
    } else {
        tailValue = OBJFLAG_SKIP_TIMESTOP;           /* mov tail,#0x10 stays live */
    }

    /* With collision data linked, a nonzero PreventAnim byte blocks the reload. */
    if (obj->CollisionDataPtr != 0) {
        u32 preventAnim = obj->PreventAnim;
        if (preventAnim != 0) {                      /* tst preventAnim / bne */
            out.r0 = preventAnim;
            out.r1 = tailValue;
            out.zn_operand = preventAnim;            /* byte value: N=0, Z=0 */
            return out;
        }
    }

    /* Restart the animation only when the loaded one is not the current one. */
    u32 curAnim = obj->CurAnim;
    if (curAnim != obj->CurAnimCopy) {
        call_sprite_setAnimation(curAnim, (uintptr_t)obj);
        call_sprite_loadAnimationData((uintptr_t)obj);
        obj->CurAnimCopy = obj->CurAnim;
    }

    /* Advance the sprite; the callee defines r0-r5 and all four flags. */
    call_sprite_update_result_object_updateSprite tick = call_sprite_update_object_updateSprite(obj);
    out.r0 = tick.r0;
    out.r1 = tick.r1;
    out.zn_operand = zn_operand(tick.z, tick.n);
    return out;
}

/* object_updateSprite(r5 = battle object, r10 = battle state) ->
 * r0 r1 r2 r3 r4 r5 nz c v. r2-r5 and C/V are not written: like the original,
 * they are simply what the last executed callee left behind. */
Next object_updateSprite(void) {
    struct updateSprite_out out = update_object_sprite_object_updateSprite(G(BattleObject, R5));
    R0 = out.r0;
    R1 = out.r1;
    SET_FLAGS_NZ(out.zn_operand);
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteTimestop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 pauseState, pauseDetail; bool z, n; } call_battle_isPaused_result_object_updateSpriteTimestop;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_object_updateSpriteTimestop call_battle_isPaused_object_updateSpriteTimestop(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_object_updateSpriteTimestop){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_updateSpriteTimestop(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 animData, object; } call_sprite_loadAnimationData_result_object_updateSpriteTimestop;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_updateSpriteTimestop call_sprite_loadAnimationData_object_updateSpriteTimestop(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_updateSpriteTimestop){ R4, R5 };
}

typedef struct { u32 status, detail, scratchA, scratchB, spriteData, object; bool z, n, c, v; } call_sprite_update_result_object_updateSpriteTimestop;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateSpriteTimestop call_sprite_update_object_updateSpriteTimestop(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateSpriteTimestop){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_updateSpriteTimestop (0801BBF4): advance a battle object's sprite unless the
 * battle is paused or the object's header flags say to skip it.
 * Header flag bits: bit 0 must be set, bit 3 must be clear. */
#define HEADER_FLAG_ACTIVE 0x01 /* bit 0 */
#define HEADER_FLAG_SKIP   0x08 /* bit 3 */

/* A value with only the sign bit set, which reads as negative and non-zero. */
#define NEGATIVE_NZ_SOURCE 0x80000000u

/* Value for SET_FLAGS_NZ that gives the requested N/Z:
 * 0 sets Z, the sign bit sets N, 1 sets neither. */
static u32 nz_source(bool isZero, bool isNegative) {
    if (isZero)
        return 0;
    return isNegative ? NEGATIVE_NZ_SOURCE : 1u;
}


TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj) {
    /* Battle paused: return the pause check's values and flags.
     * The adapter cannot tell the paths apart, so callee results are carried through here. */
    call_battle_isPaused_result_object_updateSpriteTimestop paused = call_battle_isPaused_object_updateSpriteTimestop();
    if (!paused.z)
        return (TimestopResult){ paused.pauseState, paused.pauseDetail, nz_source(paused.z, paused.n) };

    /* Header flags: the bit tests give the flags, and the flag byte and mask are returned. */
    u32 headerFlags = header->Flags;
    if ((headerFlags & HEADER_FLAG_ACTIVE) == 0)
        return (TimestopResult){ headerFlags, HEADER_FLAG_ACTIVE, headerFlags & HEADER_FLAG_ACTIVE };
    if (headerFlags & HEADER_FLAG_SKIP)
        return (TimestopResult){ headerFlags, HEADER_FLAG_SKIP, headerFlags & HEADER_FLAG_SKIP };

    /* Switch animation if the requested one differs from the one on screen. */
    u32 anim = obj->CurAnim;
    u32 animCopy = obj->CurAnimCopy;
    if (anim != animCopy) {
        call_sprite_setAnimation_object_updateSpriteTimestop(anim, objectAddr);
        call_sprite_loadAnimationData_object_updateSpriteTimestop((uintptr_t)objectAddr);
        obj->CurAnimCopy = obj->CurAnim;
    }

    /* Advance the sprite. Its values and flags are the result of this path. */
    call_sprite_update_result_object_updateSpriteTimestop updated = call_sprite_update_object_updateSpriteTimestop(objectAddr);
    return (TimestopResult){ updated.status, updated.detail, nz_source(updated.z, updated.n) };
}

/* object_updateSpriteTimestop(r5 = obj) -> r0 r1 nz (r2-r5 and c/v come from the callees) */
Next object_updateSpriteTimestop(void) {
    TimestopResult result = update_sprite_timestop_object_updateSpriteTimestop(G(ObjectHeader, R5), G(ObjectHeader, R5), G(BattleObject, R5));
    R0 = result.status;
    R1 = result.detail;
    SET_FLAGS_NZ(result.nz_source);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickSpriteAnim_801BC24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 pausedFlag, flagsPtr; bool z, n; } call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24 call_battle_isPaused_battleObject_tickSpriteAnim_801BC24(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 battleFlags, timeStopMask; bool z, n; } call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24 call_battle_isTimeStop_battleObject_tickSpriteAnim_801BC24(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_tickSpriteAnim_801BC24(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 animDataPtr, dataOffset, animSlot, scratch, objAddr; bool z, n, c, v; } call_sprite_loadAnimationData_result_battleObject_tickSpriteAnim_801BC24;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_tickSpriteAnim_801BC24 call_sprite_loadAnimationData_battleObject_tickSpriteAnim_801BC24(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_tickSpriteAnim_801BC24){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 status, spriteSlot, frameIndex, frameTimer, spriteOffset, objAddr; bool z, n, c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJ_FLAG_ACTIVE            0x01  /* object animates only when this bit is set */
#define OBJ_FLAG_HIDDEN            0x08  /* hidden objects are not animated */
#define OBJ_FLAG_IGNORES_TIME_STOP 0x10  /* skips the time-stop check */

/* How one tick ended. The two flag exits leave the flag test behind in the
 * registers; the callee exits and the advance path leave what the last callee
 * left; the changed path also leaves the current animation number in r0. */
typedef enum {
    ANIM_SKIP_NOT_ACTIVE,  /* object's active bit is clear */
    ANIM_SKIP_HIDDEN,      /* object's hidden bit is set */
    ANIM_SKIP_CALLEE,      /* paused or time-stopped: nothing else was done */
    ANIM_CHANGED,          /* new animation loaded */
    ANIM_ADVANCED          /* same animation: advanced one step */
} AnimTickOutcome;

typedef struct {
    AnimTickOutcome outcome;
    u8 flags;              /* the object's flags byte, read before the tests */
    u8 loadedAnim;         /* animation number recorded on the changed path */
} AnimTickResult;

/* Advance a battle object's sprite animation unless the battle is paused,
 * the object is inactive or hidden, or time is stopped for an object that
 * does not ignore it. */
static AnimTickResult tick_object_sprite_anim(BattleObject *obj, BattleObject *objAddr) {
    AnimTickResult result;
    u8 flags;
    u8 curAnim;
    u8 lastAnim;

    result.outcome = ANIM_SKIP_CALLEE;
    result.flags = 0;
    result.loadedAnim = 0;

    /* Nothing animates while the battle is paused. */
    if (!call_battle_isPaused_battleObject_tickSpriteAnim_801BC24().z)
        return result;

    flags = obj->Flags;
    result.flags = flags;
    if (!(flags & OBJ_FLAG_ACTIVE)) {
        result.outcome = ANIM_SKIP_NOT_ACTIVE;
        return result;
    }
    if (flags & OBJ_FLAG_HIDDEN) {
        result.outcome = ANIM_SKIP_HIDDEN;
        return result;
    }

    /* Ordinary objects freeze during time stop. */
    if (!(flags & OBJ_FLAG_IGNORES_TIME_STOP)) {
        if (!call_battle_isTimeStop_battleObject_tickSpriteAnim_801BC24().z)
            return result;
    }

    curAnim = obj->CurAnim;
    lastAnim = obj->CurAnimCopy;
    if (curAnim != lastAnim) {
        /* Animation changed: load the new one and remember it as current. */
        call_sprite_setAnimation_battleObject_tickSpriteAnim_801BC24(curAnim, (u32)(uintptr_t)objAddr);
        call_sprite_loadAnimationData_battleObject_tickSpriteAnim_801BC24((u32)(uintptr_t)objAddr);
        result.loadedAnim = obj->CurAnim;
        obj->CurAnimCopy = result.loadedAnim;
        result.outcome = ANIM_CHANGED;
    } else {
        /* Same animation: just advance it. */
        call_sprite_update(objAddr);
        result.outcome = ANIM_ADVANCED;
    }
    return result;
}

/* register form: the two flag exits must leave the flags byte in R0, the
 * tested bit in R1 and the NZ flags of the test, which no single C value gives
 * for every exit. The changed path leaves the animation number in R0. The
 * other exits keep what the callees left in the registers. */
Next battleObject_tickSpriteAnim_801BC24(void) {
    AnimTickResult tick = tick_object_sprite_anim(G(BattleObject, R5), G(BattleObject, R5));

    if (tick.outcome == ANIM_SKIP_NOT_ACTIVE) {
        R0 = tick.flags;
        R1 = OBJ_FLAG_ACTIVE;
        SET_FLAGS_NZ(tick.flags & OBJ_FLAG_ACTIVE);
    } else if (tick.outcome == ANIM_SKIP_HIDDEN) {
        R0 = tick.flags;
        R1 = OBJ_FLAG_HIDDEN;
        SET_FLAGS_NZ(tick.flags & OBJ_FLAG_HIDDEN);
    } else if (tick.outcome == ANIM_CHANGED) {
        R0 = tick.loadedAnim;
    }
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectSprite ── */
/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool battle_time_is_stopped(u32 *leftover_r1) {
    GUEST_CALL(battle_isTimeStop);
    *leftover_r1 = R1;   /* the caller can still read r1, which this call leaves behind */
    return !ZERO_FLAG(); /* the original branches with bne: Z clear means time is stopped */
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void set_sprite_animation(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void load_sprite_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void update_sprite_UpdateBattleObjectSprite(void) {
    GUEST_CALL(sprite_update);
}

/* register form: the original's early exits return right after a tst, leaving its own
 * r0/r1 and N/Z for the caller (C/V untouched); on the paths that end in a call, those
 * same registers must stay exactly as the last callee left them, and the entry adapter
 * may not branch between the two behaviors, so plain C cannot express this. */
static void return_early_without_update(u32 r0, u32 r1, u32 tst_result) {
    R0 = r0;
    R1 = r1;
    SET_FLAGS_NZ(tst_result);
}

/* UpdateBattleObjectSprite: advance one battle object's sprite for this frame.
 *
 * The update is skipped when the object is inactive, has sprite updates disabled,
 * is caught by an active time stop (unless flagged to keep updating through it),
 * or has collision data with its animation locked (PreventAnim set). A changed
 * CurAnim is applied and cached in CurAnimCopy before the sprite is advanced. */
static void update_battle_object_sprite(BattleObject *obj) {
    u8 flags = obj->Flags;

    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        return_early_without_update(flags, OBJECT_FLAG_ACTIVE, flags & OBJECT_FLAG_ACTIVE);
        return;
    }
    if (flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        return_early_without_update(flags, OBJECT_FLAG_STOP_SPRITE_UPDATE,
                                    flags & OBJECT_FLAG_STOP_SPRITE_UPDATE);
        return;
    }

    /* What the original holds in r1 if it exits at the PreventAnim check below:
     * either the flag constant from its last mov, or battle_isTimeStop's leftover
     * r1 when that call was made (the caller can read r1 in both cases). */
    u32 r1_if_anim_locked = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    if (!(flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP)
        && battle_time_is_stopped(&r1_if_anim_locked))
        return; /* time stopped: the caller sees battle_isTimeStop's own results */

    /* Objects with collision data and a locked animation do not animate. */
    if (obj->CollisionDataPtr != 0) {
        u8 prevent_anim = obj->PreventAnim;
        if (prevent_anim != 0) {
            return_early_without_update(prevent_anim, r1_if_anim_locked, prevent_anim);
            return;
        }
    }

    /* Apply a newly chosen animation, then advance the sprite one frame. */
    u8 cur_anim = obj->CurAnim;
    if (cur_anim != obj->CurAnimCopy) {
        set_sprite_animation(cur_anim);
        load_sprite_animation_data();
        /* re-read CurAnim: the animation calls may have changed it */
        obj->CurAnimCopy = obj->CurAnim;
    }
    update_sprite_UpdateBattleObjectSprite();
}

/* UpdateBattleObjectSprite(r5 = battle object) */
Next UpdateBattleObjectSprite(void) {
    update_battle_object_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateSpritePaused ── */
/* object_updateSpritePaused: 0801BCA6-0801BCD0 THUMB (bn6f asm00_2.s:25827)
 *   inputs:  r5 r10 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 lr
 *   clobbers (unused by callers): -
 *   preserved: r4 r5 */

/* oObjectHeader_Flags bit 0: only objects with this bit keep stepping their sprite here. */
#define OBJ_FLAG_SPRITE_UPDATES 0x01

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool time_stop_active(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG();       /* answers in Z: clear while a time-stop holds the battle */
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_animation_object_updateSpritePaused(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data_object_updateSpritePaused(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void sprite_update_frame(void) {
    GUEST_CALL(sprite_update);
}

/* register form: the early-out at the flag check must leave this function's own
 * results in the guest registers (r0 = flags byte, r1 = 1, Z set by the tst),
 * while every other path must keep the last callee's leftover registers and flags.
 * The adapter may not branch, so it can never choose between the two, and plain C
 * cannot read the callees' register/flag leftovers back to route them through a
 * return value. */
static void set_skip_result(u8 flags) {
    R0 = flags;
    R1 = 1;
    SET_FLAGS_NZ(flags & OBJ_FLAG_SPRITE_UPDATES);  /* the tst result: bit clear, so Z set */
}

/* Step the sprite of a battle object whose logic is paused: adopt a newly selected
 * animation, then advance the sprite one frame. Unflagged objects, and the whole
 * battle while a time-stop is active, leave memory and the register file untouched. */
void update_paused_object_sprite(BattleObject *obj) {
    u8 flags = obj->Flags;
    if (!(flags & OBJ_FLAG_SPRITE_UPDATES)) {
        set_skip_result(flags);
        return;
    }

    if (time_stop_active())
        return;    /* frozen: battle_isTimeStop's register/flag leftovers stand as the result */

    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        sprite_set_animation_object_updateSpritePaused(anim);
        sprite_load_animation_data_object_updateSpritePaused();
        /* re-read CurAnim, as the original does: the animation calls may adjust it */
        obj->CurAnimCopy = obj->CurAnim;
    }

    sprite_update_frame();
}

Next object_updateSpritePaused(void) {
    update_paused_object_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteAnimIfChanged_801BCD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 spriteDataPtr, objAddr; } call_sprite_loadAnimationData_result_battleObject_updateSpriteAnimIfChanged_801BCD0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_updateSpriteAnimIfChanged_801BCD0 call_sprite_loadAnimationData_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 objAddr) {
    R5 = objAddr;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_updateSpriteAnimIfChanged_801BCD0){ R4, R5 };
}

typedef struct { u32 value0, value1, value2, value3, value4, value5; bool zeroFlag, negativeFlag, carryFlag, overflowFlag; } call_sprite_update_result_battleObject_updateSpriteAnimIfChanged_801BCD0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateSpriteAnimIfChanged_801BCD0 call_sprite_update_battleObject_updateSpriteAnimIfChanged_801BCD0(ObjectHeader *objAddr) {
    R5 = (u32)(uintptr_t)objAddr;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateSpriteAnimIfChanged_801BCD0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_updateSpriteAnimIfChanged_801BCD0: 0801BCD0-0801BCF4 THUMB, bn6f asm00_2.s:27348
 *
 * If the object's header flag bit 3 is set, skip the animation work. Otherwise, when the
 * current animation differs from the last one applied, load the new animation, remember it,
 * and then update the sprite.
 *
 * Returns two values and a flagResult whose N and Z match the last flag-setting instruction.
 * C and V are not set here: the early path leaves them as they were on entry, and the update
 * path leaves them as sprite_update left them.
 */

#define OBJECT_FLAG_SKIP_ANIM 0x08  /* header flag bit: skip the animation update */
#define NEGATIVE_BIT 0x80000000u    /* bit 31: the N flag of a result */


/* obj and objAddr are the same object: obj for its fields, objAddr for the sprite calls */
AnimUpdateResult battleObject_updateSpriteAnimIfChanged(BattleObject *obj, ObjectHeader *objAddr) {
    AnimUpdateResult res;
    u8 objFlags = obj->Flags;

    /* Skip path: the flag test left a nonzero result (bit 3 set), so N=0 and Z=0. */
    if (objFlags & OBJECT_FLAG_SKIP_ANIM) {
        res.firstValue = objFlags;
        res.secondValue = OBJECT_FLAG_SKIP_ANIM;
        res.flagResult = OBJECT_FLAG_SKIP_ANIM;
        return res;
    }

    /* Apply the new animation only when it differs from the last one applied. */
    u8 curAnim = obj->CurAnim;
    u8 curAnimCopy = obj->CurAnimCopy;
    if (curAnim != curAnimCopy) {
        call_sprite_setAnimation_battleObject_updateSpriteAnimIfChanged_801BCD0(curAnim, objAddr);
        call_sprite_loadAnimationData_battleObject_updateSpriteAnimIfChanged_801BCD0((uintptr_t)objAddr);
        obj->CurAnimCopy = obj->CurAnim;
    }

    call_sprite_update_result_battleObject_updateSpriteAnimIfChanged_801BCD0 upd = call_sprite_update_battleObject_updateSpriteAnimIfChanged_801BCD0(objAddr);
    res.firstValue = upd.value0;
    res.secondValue = upd.value1;
    /* Encode N and Z of the sprite_update result so SET_FLAGS_NZ reproduces them:
     * N set gives bit 31; Z set gives zero; neither gives a nonzero value with bit 31 clear. */
    if (upd.negativeFlag)
        res.flagResult = NEGATIVE_BIT;
    else if (upd.zeroFlag)
        res.flagResult = 0;
    else
        res.flagResult = 1;
    return res;
}

/* battleObject_updateSpriteAnimIfChanged_801BCD0(r5 = object) -> r0 r1 nz c v */
Next battleObject_updateSpriteAnimIfChanged_801BCD0(void) {
    AnimUpdateResult res = battleObject_updateSpriteAnimIfChanged(G(BattleObject, R5), G(ObjectHeader, R5));
    R0 = res.firstValue;
    R1 = res.secondValue;
    SET_FLAGS_NZ(res.flagResult);
    RETURN_TO_CALLER();
}

/* ── battleObject_animationAndSpriteUpdate_801BCF4 ── */
/* Bits of oObjectHeader_Flags that gate the per-frame sprite update. */
enum {
    OBJF_HAS_SPRITE      = 0x01, /* clear: this object's sprite is not animated */
    OBJF_FROZEN          = 0x08, /* set: sprite update disabled entirely */
    OBJF_IGNORE_TIMESTOP = 0x10, /* set: keeps animating while time is stopped */
};

/* register form: calls battle_isPaused outside this file, which has no typed C interface yet */
static bool battle_is_paused(void) {
    GUEST_CALL(battle_isPaused);
    return !ZERO_FLAG(); /* nonzero result means the battle is paused */
}

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool time_is_stopped(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG(); /* nonzero result means time stop is active */
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_animation_sub_801BCF4(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data_sub_801BCF4(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void update_sprite_sub_801BCF4(void) {
    GUEST_CALL(sprite_update);
}

/* Per-frame sprite update for one battle object: load a new animation if the
 * object's current one changed, then advance the sprite. Skipped while the
 * battle is paused or time is stopped (unless the object's flags exempt it),
 * for objects without an animated sprite or with updates frozen, and for
 * collidable objects whose current animation is locked.
 * Returns obj unchanged, as the original preserves r5. */
static u32 battle_object_update_sprite(BattleObject *obj) {
    if (battle_is_paused())
        return (uintptr_t)obj;

    u8 flags = obj->Flags;
    if (!(flags & OBJF_HAS_SPRITE))
        return (uintptr_t)obj;
    if (flags & OBJF_FROZEN)
        return (uintptr_t)obj;
    if (!(flags & OBJF_IGNORE_TIMESTOP) && time_is_stopped())
        return (uintptr_t)obj;

    /* Only objects with collision data can lock their animation. */
    if (obj->CollisionDataPtr != 0
        && obj->PreventAnim != 0)
        return (uintptr_t)obj;

    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        sprite_set_animation_sub_801BCF4(anim);
        sprite_load_animation_data_sub_801BCF4();
        /* Re-read CurAnim: the sprite calls may have touched it. */
        obj->CurAnimCopy = obj->CurAnim;
    }

    update_sprite_sub_801BCF4();
    return (uintptr_t)obj;
}

/* battleObject_animationAndSpriteUpdate_801BCF4(r5 = battle object) -> r5 (unchanged) */
Next battleObject_animationAndSpriteUpdate_801BCF4(void) {
    R5 = battle_object_update_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelEffects_801BD3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct { u32 x; u32 y; } call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){ result.x, result.y };
}

typedef struct { u32 r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R4, R5, R6, R7 };
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

#define PANEL_LIST_END        0x7F  /* terminator of a panel offset list */
#define PANEL_SPEC_ALL_PANELS 0x80  /* spec bit 7: scan the whole field by panel flags */
#define PANEL_SPEC_INDEX      0x7F  /* spec bits 0-6: offset list or flag filter index */
#define FIELD_COLUMNS         6
#define FIELD_ROWS            3

/* Values the original leaves in r1, r2 and r3. */
typedef struct {
    u32 panelY;
    u32 effectOrRequired;
    u32 specOrForbidden;
} PanelEffectsResult;

/* Spawn an effect object at the screen position of a panel. */
static void spawn_effect_on_panel(u32 panelX, u32 panelY, u32 spawnArg, u32 effect) {
    call_object_getCoordinatesForPanels_result pos = call_object_getCoordinatesForPanels(panelX, panelY);
    call_spawn_t1_0x0_EffectObject(pos.x, pos.y, spawnArg, effect);
}

/* Spawn `effect` on a set of panels chosen by `spec`:
 *  - bit 7 clear, index 0: nothing;
 *  - bit 7 clear: each valid panel of an offset list around (panelX, panelY),
 *    with X offsets mirrored to the object's alliance;
 *  - bit 7 set: every panel of the field that passes a panel flag filter. */
static void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object,
                                u32 listSpawnArg, PanelEffectsResult *result) {
    u32 direction = call_object_getAllianceDirection(object);
    u32 index = spec & PANEL_SPEC_INDEX;

    result->panelY = panelY;
    result->effectOrRequired = effect;

    if (!(spec & PANEL_SPEC_ALL_PANELS)) {
        u32 offset = 0;

        if (index != 0) {
            /* list of signed (dx, dy) pairs */
            s8 *list = PanelOffsetListsPointerTable[index];
            s32 dx;

            while ((dx = list[offset]) != PANEL_LIST_END) {
                u32 x = panelX + dx * direction;
                u32 y = panelY + (u32)list[offset + 1];
                offset += 2;

                if (call_object_isValidPanel(x, y) != 0)
                    spawn_effect_on_panel(x, y, listSpawnArg, effect);
            }
        }
        result->specOrForbidden = offset;
    } else {
        /* 8-byte filter entry: required and forbidden panel flags */
        const Rec_byte_8019C34 *filter = &byte_8019C34[index];
        u32 required = filter->unk_00;
        u32 forbidden = filter->unk_04;
        u32 x, y;

        for (y = FIELD_ROWS; y != 0; y--) {
            for (x = FIELD_COLUMNS; x != 0; x--) {
                if (call_object_checkPanelParameters(x, y, required, forbidden) != 0)
                    spawn_effect_on_panel(x, y, 0, effect);
            }
        }
        result->panelY = 0;
        result->effectOrRequired = required;
        result->specOrForbidden = forbidden;
    }
}

/* battleObject_spawnPanelEffects_801BD3C(r0 = panel X, r1 = panel Y, r2 = effect, r3 = panel spec,
 *             r4 = object, r7 = spawn argument for list effects) */
Next battleObject_spawnPanelEffects_801BD3C(void) {
    u32 object = R4;    /* spawning overwrites r4; the caller gets it back */
    PanelEffectsResult result;
    spawn_panel_effects(R0, R1, R2, R3, object, R7, &result);
    R1 = result.panelY;
    R2 = result.effectOrRequired;
    R3 = result.specOrForbidden;
    R4 = object;
    RETURN_TO_CALLER();
}

/* ── AddRandomVarianceToTwoCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

/* Jitter two coordinates by a random amount whose range is set by mask.
 * The RNG value is ANDed with mask (low half for x, high half for y), and
 * half of mask is subtracted, so each offset lies in [-(mask>>1), mask-(mask>>1)].
 * Each offset is shifted into the high 16 bits before it is added.
 * The four kept values are passed in and returned unchanged, because the
 * GetRNG call may leave the caller's values modified. */
typedef struct {
    u32 x;
    u32 y;
    u32 kept_a;
    u32 kept_b;
    u32 kept_c;
    u32 kept_d;
} VarianceResult;

static VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask,
                                                        u32 kept_a, u32 kept_b,
                                                        u32 kept_c, u32 kept_d) {
    u32 rng = call_GetRNG();
    u32 half = mask >> 1;

    VarianceResult out;
    out.x = x + ((((rng & mask) - half)) << 16);
    out.y = y + ((((((rng >> 16) & mask) - half)) << 16));
    out.kept_a = kept_a;
    out.kept_b = kept_b;
    out.kept_c = kept_c;
    out.kept_d = kept_d;
    return out;
}

/* AddRandomVarianceToTwoCoords: r0 = mask, r1 = x, r3 = y -> r1 = x', r3 = y' */
Next AddRandomVarianceToTwoCoords(void) {
    VarianceResult v = add_random_variance_to_two_coords(R1, R3, R0, R2, R4, R6, R7);
    R1 = v.x;
    R2 = v.kept_a;
    R3 = v.y;
    R4 = v.kept_b;
    R6 = v.kept_c;
    R7 = v.kept_d;
    RETURN_TO_CALLER();
}

/* ── calc8DirBitmaskTowardsPoint_801BE04 ── */
/* Direction bits of the 8-way mask: one bit per step along each axis. */
static const u32 DIR_PLUS_X_BIT = 0x08;
static const u32 DIR_MINUS_X_BIT = 0x04;
static const u32 DIR_PLUS_Y_BIT = 0x02;
static const u32 DIR_MINUS_Y_BIT = 0x01;

/* Direction helper: compares one axis and returns the bit for "greater",
 * the bit for "less", or 0 when equal. Signed, like the original's bgt/blt. */
static u32 axis_direction_bits(s32 from, s32 to, u32 greaterBit, u32 lessBit) {
    if (from > to)
        return greaterBit;
    if (from < to)
        return lessBit;
    return 0;
}

/* Returns an 8-direction bitmask pointing from (fromX, fromY) toward (toX, toY).
 * Bits combine for diagonals. */
static u32 calc8DirBitmaskTowardsPoint(s32 fromX, s32 fromY, s32 toX, s32 toY) {
    u32 horizontalBits = axis_direction_bits(fromX, toX, DIR_PLUS_X_BIT, DIR_MINUS_X_BIT);
    u32 verticalBits = axis_direction_bits(fromY, toY, DIR_PLUS_Y_BIT, DIR_MINUS_Y_BIT);
    return horizontalBits | verticalBits;
}

/* calc8DirBitmaskTowardsPoint_801BE04(r0 = fromX, r1 = fromY, r2 = toX, r3 = toY) -> r0 */
Next calc8DirBitmaskTowardsPoint_801BE04(void) {
    R0 = calc8DirBitmaskTowardsPoint((s32)R0, (s32)R1, (s32)R2, (s32)R3);
    RETURN_TO_CALLER();
}

/* ── nullsub_10 ── */
/* nullsub_10 (0801BE28): empty routine. The original is just "mov pc, lr",
 * so it leaves every register and flag unchanged and returns to the caller. */
void nullsub_10_body(void) {
    /* Nothing to do. */
}

/* nullsub_10: no inputs, no outputs. */
Next nullsub_10(void) {
    nullsub_10_body();
    RETURN_TO_CALLER();
}

/* ── battle_setupObjectSpriteAnim ── */
/*
 * battle_setupObjectSpriteAnim: Loads a sprite and its animation data onto the battle object in r5 from a
 * packed word argument, then applies the shadow flag and current facing flip.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801BE2A-0801BE70 THUMB, bn6f asm00_2.s:28169). Contract: inputs r0 r5 lr; outputs v r2 r3 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setupObjectSpriteAnim_typed) */
static Next L_battle_setupObjectSpriteAnim(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R6 = r6; R7 = r7; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r5 = R5; r6 = R6; r7 = R7; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r6 = R6, r7 = R7, lr = LR, c = cpu.c;
    /* 0801BE2A: push {r6,r7,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r6);
      ST32(a + 4, r7);
      ST32(a + 8, lr);
    }
    /* 0801BE2C: mov r6, r0 */
    r6 = r0;
    /* 0801BE2E: mov r0, #0x80 */
    r0 = 0x80;
    /* 0801BE30: lsl r1, r6, #0x10 */
    r1 = (r6 << 16);
    /* 0801BE32: lsr r1, r1, #0x18 */
    r1 = (r1 >> 24);
    /* 0801BE34: lsl r2, r6, #0x18 */
    r2 = (r6 << 24);
    /* 0801BE36: lsr r2, r2, #0x18 */
    r2 = (r2 >> 24);
    /* 0801BE38: bl sprite_load // (int a1, int a2, int a3) -> */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE3C | 1u; CALL_LEAF(sprite_load, 0x801BE3C); SYNC_CHECK(0x801BE3C, R5, R6, R7); lr = LR; RET_ASSERT(0x801BE3C); }
    /* 0801BE3C: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE40 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x801BE40); SYNC_CHECK(0x801BE40, R5, R6, R7); r2 = R2; lr = LR; RET_ASSERT(0x801BE40); }
    /* 0801BE40: lsr r0, r6, #0x18 */
    r0 = (r6 >> 24);
    /* 0801BE42: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_0801BE4C;
    /* 0801BE44: beq loc_801BE4C */
    /* 0801BE46: bl sprite_hasShadow */
    {  SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE4A | 1u; CALL_LEAF(sprite_hasShadow, 0x801BE4A); SYNC_CHECK(0x801BE4A, R2, R5, R6, R7); lr = LR; RET_ASSERT(0x801BE4A); }
    /* 0801BE4A: b loc_801BE50 */
    goto L_0801BE50;
L_0801BE4C:;
    /* 0801BE4C: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE50 | 1u; CALL_LEAF(sprite_noShadow, 0x801BE50); SYNC_CHECK(0x801BE50, R2, R5, R6, R7); lr = LR; RET_ASSERT(0x801BE50); }
L_0801BE50:;
    /* 0801BE50: lsl r0, r6, #8 */
    r0 = (r6 << 8);
    /* 0801BE52: lsr r0, r0, #0x18 */
    { u32 t = (r0 >> 24); c = ((r0 >> 23) & 1); r0 = t; }
    /* 0801BE54: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 0801BE56: mov r0, #0xff */
    r0 = 0xFF;
    /* 0801BE58: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 0801BE5A: bl object_getFlip // () -> int */
    {  SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE5E | 1u; CALL_LEAF(object_getFlip, 0x801BE5E); SYNC_CHECK(0x801BE5E, R2, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801BE5E); }
    /* 0801BE5E: bl sprite_setFlip */
    {  SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE62 | 1u; CALL_LEAF(sprite_setFlip, 0x801BE62); SYNC_CHECK(0x801BE62, R5, R6, R7); r2 = R2; lr = LR; RET_ASSERT(0x801BE62); }
    /* 0801BE62: mov r0, #1 */
    r0 = 1;
    /* 0801BE64: pop {r6,r7,pc} */
    { u32 a = SP;
      r6 = LD32(a);
      r7 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_setupObjectSpriteAnim_typed(u32 packed_byte0, u32 a5) {
    R0 = packed_byte0;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_setupObjectSpriteAnim);
    LR = return_address;
}

/*
 * battle_setupObjectSpriteAnim(r0 = packed_byte0, r5 = a5) -> nothing. The other results its contract lists (v
 * r2 r3 r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_setupObjectSpriteAnim(void) {
    battle_setupObjectSpriteAnim_typed(R0, R5);
    return DONE;
}

/* ── resetBattleBuffers_801BE70 ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_sub_801BE70(u32 addr, u32 num_bytes) {
    zero_fill_by_word(addr, num_bytes);
}

/* Zero a battery of battle-related RAM blocks and initialise their first fields. */
void reset_battle_buffers(void) {
    /* Zero the main 0x60-byte battle state struct. */
    call_zero_fill_by_word_sub_801BE70(A_eStruct2035280, 0x60);

    /* Initialise its count/total fields. */
    ST16(A_eStruct2035280 + 0x22, 0x20);
    ST16(A_eStruct2035280 + 0x26, 0 - 1);   /* 0xFFFF */

    /* Zero the 0x30-byte and 0x50-byte sibling buffers. */
    call_zero_fill_by_word_sub_801BE70(A_dword_20352E0, 0x30);
    call_zero_fill_by_word_sub_801BE70(A_byte_203EB50, 0x50);

    /* Clear the two dword slots. */
    dword_203CA48.unk_00 = 0;
    dword_203CA48.unk_04 = 0;
    dword_20367E0.unk_00_u32 = 0;
}

Next resetBattleBuffers_801BE70(void) {
    reset_battle_buffers();
    RETURN_TO_CALLER();
}

/* ── flagSetBits_eStruct2035280_801BEB8 ── */
/* Sets the bits in `flag_bits` in eStruct2035280.UnkFlags_44 (dword_20352C4).
 * Returns the updated word. */
static u32 set_status_bits(u32 flag_bits) {
    u32 updated_flags = eStruct2035280.UnkFlags_44 | flag_bits;
    eStruct2035280.UnkFlags_44 = updated_flags;
    return updated_flags;
}

/* flagSetBits_eStruct2035280_801BEB8(r0 = bits) -> r1 = eStruct2035280 address, r2 = updated flags word; N/Z from r2 */
Next flagSetBits_eStruct2035280_801BEB8(void) {
    R2 = set_status_bits(R0);
    R1 = A_eStruct2035280;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── flags_clearBits_20352C4_801BEC2 ── */
/* Clear the bits in `clear_mask` from the flag word of eStruct2035280.
 * Returns the updated word. */
u32 clear_flag_bits(u32 clear_mask) {
    u32 flags = eStruct2035280.UnkFlags_44 & ~clear_mask;
    eStruct2035280.UnkFlags_44 = flags;
    return flags;
}

/* flags_clearBits_20352C4_801BEC2(r0 = mask) -> r1 = eStruct2035280, r2 = updated flags, N/Z from r2 */
Next flags_clearBits_20352C4_801BEC2(void) {
    R2 = clear_flag_bits(R0);
    R1 = A_eStruct2035280;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_SetRequestBits_801BECC ── */
/* eStruct2035280 keeps a request-bit word at offset 0x40. Sets the bits in
 * request_bits in that word and returns the struct's address (r1) and the
 * updated word (r2). */

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits) {
    SetRequestBitsResult result;
    result.base = A_eStruct2035280;
    result.bits = LD32(result.base + 0x40) | request_bits;
    ST32(result.base + 0x40, result.bits);
    return result;
}

/* eStruct2035280_SetRequestBits_801BECC(r0 = request bits) -> r1 = base, r2 = updated word */
Next eStruct2035280_SetRequestBits_801BECC(void) {
    SetRequestBitsResult result = set_request_bits_eStruct2035280_SetRequestBits_801BECC(R0);
    R1 = result.base;
    R2 = result.bits;
    RETURN_TO_CALLER();
}

/* ── flags_clearBits_eStruct2035280_801BED6 ── */
/* Result of clearing bits in the eStruct2035280 flags word.
 * r1 = address of the struct, r2 = the new flags value (also the NZ source). */

#define ESTRUCT2035280_FLAGS_OFFSET 0x40   /* dword_20352C0 - 0x2035280 */

/* Clear the bits in `mask` in the eStruct2035280 flags word and store it back.
 * Returns the struct address and the updated flags value. */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask) {
    FlagsClearResult result;
    u32 flags = LD32(A_eStruct2035280 + ESTRUCT2035280_FLAGS_OFFSET);

    flags &= ~mask;
    ST32(A_eStruct2035280 + ESTRUCT2035280_FLAGS_OFFSET, flags);

    result.struct_addr = A_eStruct2035280;
    result.new_flags = flags;
    return result;
}

/* flags_clearBits_eStruct2035280_801BED6(r0 = mask) -> r1 = struct address, r2 = new flags; NZ from r2 */
Next flags_clearBits_eStruct2035280_801BED6(void) {
    FlagsClearResult result = flags_clear_bits_eStruct2035280(R0);
    R1 = result.struct_addr;
    R2 = result.new_flags;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchFlaggedUpdates_801BEE0 ── */
/* Offset in eStruct2035280 of the bitmask of battle updates to run this frame. */
#define BATTLE_UPDATE_FLAGS_OFFSET 0x40

/* Call one update handler through its code address (r0 holds that address, as in the original). */
static void call_update_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler in off_801BF04 for every set bit of the update mask, lowest bit first. */
/* register form: the handlers are entered with r5 = eStruct2035280, and r5-r7 stay live from one
 * handler to the next (r6 = current table entry, r7 = remaining mask bits). */
void dispatch_flagged_updates(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R5 = A_eStruct2035280;
    R6 = A_off_801BF04;
    R7 = LD32(R5 + BATTLE_UPDATE_FLAGS_OFFSET);

    while (R7 != 0) {
        bool requested = (R7 & 1) != 0;
        R7 >>= 1;
        if (requested)
            call_update_handler(LD32(R6));
        R6 += 4;
    }

    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* battle_dispatchFlaggedUpdates_801BEE0(r4, r10 are passed on to the handlers) */
Next battle_dispatchFlaggedUpdates_801BEE0(void) {
    dispatch_flagged_updates();
    RETURN_TO_CALLER();
}

/* ── runFlaggedCallbacks_801BF64 ── */
/* Calls one callback through its Thumb code address. The original keeps the loop
 * cursor in r6 and the remaining mask in r7 across the call, and the callback may read
 * them, so they are set for the call. The original's pop restores the caller's r5-r7
 * and lr, so they are saved and put back here.
 * register form: the callee reads r5-r7 and lr as the original leaves them, so the
 * guest registers are set and restored around GUEST_CALL_ADDR. */
static void call_callback(u32 code_address, u32 eStruct, u32 cursor, u32 mask_bits) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    R5 = eStruct;
    R6 = cursor;
    R7 = mask_bits;
    GUEST_CALL_ADDR(code_address);
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
}

/* Walks the flag mask at eStruct2035280+0x44 from bit 0 upward. Each set bit calls the
 * callback at entry i of the table at off_801BF88. The walk stops once the remaining
 * mask is zero. */
static void run_flagged_callbacks(void) {
    u32 mask = eStruct2035280.UnkFlags_44;
    const u32 *entry = off_801BF88;

    for (;;) {
        u32 bit = mask & 1u;
        mask >>= 1;
        if (bit) {
            call_callback(*entry, A_eStruct2035280, (u32)(uintptr_t)entry, mask);
            entry += 1;
        } else if (mask == 0) {
            return;
        } else {
            entry += 1;
        }
    }
}

/* runFlaggedCallbacks_801BF64: the last flag-setting instruction is the lsr that
 * shifted out a zero bit, so C is clear on return. V is whatever the last callback left
 * in the original; SET_FLAGS_CMP(0, 1) clears V, which is a known gap. */
Next runFlaggedCallbacks_801BF64(void) {
    run_flagged_callbacks();
    SET_FLAGS_CMP(0, 1);
    RETURN_TO_CALLER();
}

/* ── nullsub_58 ── */
/* nullsub_58 (0801BFEC): empty stub. Does nothing; callers rely on it returning. */
static void nullsub_58_body(void) {
}

/* nullsub_58(lr) -> nothing. Just returns to the caller. */
Next nullsub_58(void) {
    nullsub_58_body();
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxInit_801BFEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 preview_slot, load_flags, table_index, gfx_index; } call_battle_loadChipPreviewGfxFromHandTable_801C002_result_battle_loadChipPreviewGfxInit_801BFEE;
/* register form: generated wrapper: battle_loadChipPreviewGfxFromHandTable_801C002 has no typed C interface yet */
static inline call_battle_loadChipPreviewGfxFromHandTable_801C002_result_battle_loadChipPreviewGfxInit_801BFEE call_battle_loadChipPreviewGfxFromHandTable_801C002_battle_loadChipPreviewGfxInit_801BFEE(u32 r0, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_loadChipPreviewGfxFromHandTable_801C002);
    return (call_battle_loadChipPreviewGfxFromHandTable_801C002_result_battle_loadChipPreviewGfxInit_801BFEE){ R4, R5, R6, R7 };
}

/* Loads chip-preview graphics from the hand table, selector 1 (open chip preview).
 * Returns the callee's four result words unchanged. */
static call_battle_loadChipPreviewGfxFromHandTable_801C002_result_battle_loadChipPreviewGfxInit_801BFEE
load_chip_preview_gfx_from_hand(u32 preview_slot, u32 table_index, u32 gfx_index) {
    /* Selector 1 opens the chip preview; the other inputs pass through unchanged. */
    return call_battle_loadChipPreviewGfxFromHandTable_801C002_battle_loadChipPreviewGfxInit_801BFEE(1, preview_slot, table_index, gfx_index);
}

/* battle_loadChipPreviewGfxInit_801BFEE: preview slot, table index and GFX index in, the same four words out. */
Next battle_loadChipPreviewGfxInit_801BFEE(void) {
    call_battle_loadChipPreviewGfxFromHandTable_801C002_result_battle_loadChipPreviewGfxInit_801BFEE res =
        load_chip_preview_gfx_from_hand(R4, R6, R7);
    R4 = res.preview_slot;
    R5 = res.load_flags;
    R6 = res.table_index;
    R7 = res.gfx_index;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxDefault_801BFF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 slot; u32 gfx_a; u32 gfx_b; u32 gfx_c; } call_battle_loadChipPreviewGfxFromHandTable_801C002_result;
/* register form: generated wrapper: battle_loadChipPreviewGfxFromHandTable_801C002 has no typed C interface yet */
static inline call_battle_loadChipPreviewGfxFromHandTable_801C002_result call_battle_loadChipPreviewGfxFromHandTable_801C002(u32 r0, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_loadChipPreviewGfxFromHandTable_801C002);
    return (call_battle_loadChipPreviewGfxFromHandTable_801C002_result){ R4, R5, R6, R7 };
}

/* Load the chip preview graphics using hand-table entry 0 (the default).
 * The slot and the two graphics arguments pass through unchanged; returns the
 * callee's values unchanged. */
static call_battle_loadChipPreviewGfxFromHandTable_801C002_result
load_chip_preview_gfx_default(u32 slot, u32 gfx_b, u32 gfx_c) {
    return call_battle_loadChipPreviewGfxFromHandTable_801C002(0, slot, gfx_b, gfx_c);
}

/* battle_loadChipPreviewGfxDefault_801BFF8: 0801BFF8-0801C002 THUMB
 * inputs: r4 r6 r7 r10 lr; outputs: r4 r5 r6 r7 */
Next battle_loadChipPreviewGfxDefault_801BFF8(void) {
    call_battle_loadChipPreviewGfxFromHandTable_801C002_result res =
        load_chip_preview_gfx_default(R4, R6, R7);
    R4 = res.slot;
    R5 = res.gfx_a;
    R6 = res.gfx_b;
    R7 = res.gfx_c;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxFromHandTable_801C002 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002 call_battle_getSelectedChipForUse_800ED90_battle_loadChipPreviewGfxFromHandTable_801C002(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_load_chip_preview_gfx_from_hand_table_chipData *call_getChip8021DA8_battle_loadChipPreviewGfxFromHandTable_801C002(u32 which_chip) {
    return G(Rec_load_chip_preview_gfx_from_hand_table_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_loadChipPreviewGfxFromHandTable_801C002;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_loadChipPreviewGfxFromHandTable_801C002 call_QueueEightWordAlignedGFXTransfer_battle_loadChipPreviewGfxFromHandTable_801C002(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_loadChipPreviewGfxFromHandTable_801C002){ R3, R4, R5, R6, R7 };
}

/* Each hand slot has its own preview graphics area in VRAM. */
static void load_chip_preview_gfx_from_hand_table(u32 alliance) {
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 dest = 0x06016A00;

    for (u32 remaining = 6; remaining != 0; --remaining, entry += 1, dest += 0x80) {
        if (!entry->unk_00_u8 || entry->unk_03 != alliance)
            continue;

        call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002 selected =
            call_battle_getSelectedChipForUse_800ED90_battle_loadChipPreviewGfxFromHandTable_801C002((u32)(uintptr_t)entry->unk_04, (uintptr_t)entry, remaining);
        if (!selected.r3)
            continue;

        u32 gfx;
        if (alliance == 1 && call_GetBattleMode_battle_loadChipPreviewGfxFromHandTable_801C002() != 1 && (call_GetBattleEffects_battle_loadChipPreviewGfxFromHandTable_801C002() & 8)) {
            /* Hide the opposing side's chip preview. */
            gfx = A_dword_872CE94;
        } else {
            u32 chipId = selected.r0 == 0xFFFF ? 0 : selected.r0 & 0x1FF;
            Rec_load_chip_preview_gfx_from_hand_table_chipData *chipData = call_getChip8021DA8_battle_loadChipPreviewGfxFromHandTable_801C002(chipId);
            gfx = chipData->unk_20;
        }

        call_QueueEightWordAlignedGFXTransfer_battle_loadChipPreviewGfxFromHandTable_801C002(gfx, dest, 0x80);
    }
}

Next battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    load_chip_preview_gfx_from_hand_table(R0);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_RequestEndBattle_801C06E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result_a; /* callee result, meaning not yet known */
    u32 result_b; /* callee result, meaning not yet known */
    u32 result_c; /* callee result, meaning not yet known */
    u32 result_d; /* callee result, meaning not yet known */
    u32 result_e; /* callee result, meaning not yet known */
} call_battle_drawChipCountsOAM_801C082_result;
/* register form: generated wrapper: battle_drawChipCountsOAM_801C082 has no typed C interface yet */
static inline call_battle_drawChipCountsOAM_801C082_result call_battle_drawChipCountsOAM_801C082(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_drawChipCountsOAM_801C082);
    return (call_battle_drawChipCountsOAM_801C082_result){ R3, R4, R5, R6, R7 };
}

/* Request the end of battle: the chip-count drawing routine is called with
 * mode 1, and the four values passed in are forwarded unchanged. The callee's
 * results are left as they are. */
static void request_end_battle(u32 passthrough_a, u32 passthrough_b, u32 passthrough_c, u32 passthrough_d) {
    call_battle_drawChipCountsOAM_801C082(1, passthrough_a, passthrough_b, passthrough_c, passthrough_d);
}

/* battle_RequestEndBattle_801C06E: no own results; the outputs come from the callee. */
Next battle_RequestEndBattle_801C06E(void) {
    request_end_battle(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_drawChipCountsOAMWithRetvalZero_801C078 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first_out, second_out, third_out, fourth_out, fifth_out; } call_battle_drawChipCountsOAM_801C082_result_battle_drawChipCountsOAMWithRetvalZero_801C078;
/* register form: generated wrapper: battle_drawChipCountsOAM_801C082 has no typed C interface yet */
static inline call_battle_drawChipCountsOAM_801C082_result_battle_drawChipCountsOAMWithRetvalZero_801C078 call_battle_drawChipCountsOAM_801C082_battle_drawChipCountsOAMWithRetvalZero_801C078(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_drawChipCountsOAM_801C082);
    return (call_battle_drawChipCountsOAM_801C082_result_battle_drawChipCountsOAMWithRetvalZero_801C078){ R3, R4, R5, R6, R7 };
}

/* battle_drawChipCountsOAMWithRetvalZero_801C078: draw the chip-count OAM with a
 * zero first argument. The four inputs are passed through unchanged (the summary
 * does not name them); the drawer's results stay in the guest registers. */
static void battle_drawChipCountsOAMWithZeroArg(u32 input_a, u32 input_b, u32 input_c, u32 input_d) {
    call_battle_drawChipCountsOAM_801C082_battle_drawChipCountsOAMWithRetvalZero_801C078(0, input_a, input_b, input_c, input_d);
}

/* 0801C078: calls the chip-count OAM drawer with a zero first argument and returns */
Next battle_drawChipCountsOAMWithRetvalZero_801C078(void) {
    battle_drawChipCountsOAMWithZeroArg(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_drawChipCountsOAM_801C082 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result call_GetAIDataUnk0x48Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result_battle_drawChipCountsOAM_801C082;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_drawChipCountsOAM_801C082 call_battle_getSelectedChipForUse_800ED90_battle_drawChipCountsOAM_801C082(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_drawChipCountsOAM_801C082){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection_battle_drawChipCountsOAM_801C082(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection(u32 a, u32 b) {
    return flip_direction(a, b);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_projectObjectToScreen_800362C_result;
/* register form: generated wrapper: projectObjectToScreen_800362C has no typed C interface yet */
static inline call_projectObjectToScreen_800362C_result call_projectObjectToScreen_800362C(u32 r0) {
    R0 = r0;
    GUEST_CALL(projectObjectToScreen_800362C);
    return (call_projectObjectToScreen_800362C_result){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_battle_drawChipCountsOAM_801C082;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_battle_drawChipCountsOAM_801C082 call_sprite_queueOamEntryThunk_802FE28_battle_drawChipCountsOAM_801C082(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_battle_drawChipCountsOAM_801C082){ R4, R5, R6, R7 };
}

/* Draw a stack of chip icons for each active object on the requested side. */
static void draw_chip_counts_oam(u32 side) {
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 attr2 = 0xAB50;

    for (u32 remaining = 6; remaining != 0; --remaining, entry += 1, attr2 += 4) {
        if (!entry->unk_00_u8 || entry->unk_03 != side)
            continue;

        if (call_GetAIDataUnk0x48Flag((u32)(uintptr_t)entry->unk_04).r0 & 0x100000)
            continue;

        u32 count = call_battle_getSelectedChipForUse_800ED90_battle_drawChipCountsOAM_801C082(
            (u32)(uintptr_t)entry->unk_04, (uintptr_t)entry, remaining).r3;
        if (count == 0)
            continue;

        BattleState *battleState = eToolkit.BattleStatePtr;
        u32 direction = call_object_getAllianceDirection_battle_drawChipCountsOAM_801C082(
            battleState->PlayerSide);

        BattleObject *object = entry->unk_04;
        u32 flip = call_object_getFlipDirection(
            object->Alliance, object->DirectionFlip);

        call_projectObjectToScreen_800362C_result screen =
            call_projectObjectToScreen_800362C((u32)(uintptr_t)entry->unk_04 + 0x34);
        if (!screen.r2)
            continue;

        /* Mirror the horizontal offset for the player's side. */
        u32 x = (screen.r0 + ((s8)entry->unk_01 - 1) * direction - 8) & 0x1FF;
        u32 y = (screen.r1 + (s8)entry->unk_02) & 0xFF;
        u32 xStep = 2 * direction * flip;

        /* Stack the icons diagonally, wrapping Y independently of X. */
        for (; count != 0; --count) {
            u32 attr01 = 0x40000000 + (x << 16) + y;
            call_sprite_queueOamEntryThunk_802FE28_battle_drawChipCountsOAM_801C082(
                attr01, attr2, 2, 0xD0 + count);
            x -= xStep;
            y = (y - 2) & 0xFF;
        }
    }
}

Next battle_drawChipCountsOAM_801C082(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    draw_chip_counts_oam(R0);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHPMeters_801C168 ── */
enum {
    HP_METER_COUNT = 4,
    HP_METER_SIZE = 0x14,
    HP_METER_RESET = 0x0B0B0B0B
};

/* register form: The indirect HP adjustment routines receive the meter
 * and remaining slot count in the caller's preserved registers. */
static u32 call_hp_adjustment(u32 address, u32 displayedHP, u32 actualHP,
                              u32 meter, u32 remaining) {
    u32 savedMeter = R4;
    u32 savedRemaining = R6;

    R0 = displayedHP;
    R1 = actualHP;
    R2 = address;
    R3 = A_off_801C33C;
    R4 = meter;
    R6 = remaining;
    GUEST_CALL_ADDR(address);
    R4 = savedMeter;
    R6 = savedRemaining;
    return R0;
}

/* Update the four battle HP meters and their display timers. */
static void update_hp_meters(void) {
    Rec_byte_203EB50 *meter = byte_203EB50;

    for (u32 remaining = HP_METER_COUNT; remaining != 0;
         --remaining, meter += 1) {
        if (!(meter->unk_00 & 1))
            continue;

        Rec_update_hp_meters_object *object = meter->unk_0C;
        u32 displayedHP = meter->unk_02;
        u32 actualHP = object->unk_24;

        if (actualHP == 0) {
            /* Disable the meter when its owner runs out of HP. */
            displayedHP = 0;
            meter->unk_00 = 0;
        } else if (displayedHP != actualHP) {
            /* Select the increasing or decreasing HP routine. */
            u32 offset = displayedHP < actualHP ? 0 : 4;
            u32 adjustment = off_801C33C[offset / sizeof(*off_801C33C)];
            displayedHP = call_hp_adjustment(adjustment, displayedHP,
                                              actualHP, (uintptr_t)meter, remaining);
            meter->unk_10 = HP_METER_RESET;
        } else {
            Rec_update_hp_meters_state *state = G(Rec_update_hp_meters_state, object->unk_54);

            if (state->unk_08 != 0) {
                /* Keep the meter effect active for two more frames. */
                meter->unk_08 = 1;
                meter->unk_09 = 2;
            } else {
                u32 timer = meter->unk_09;
                if (timer == 0)
                    continue;

                --timer;
                meter->unk_09 = timer;
                if (timer == 0) {
                    meter->unk_08 = 0;
                    meter->unk_10 = HP_METER_RESET;
                }
            }
        }

        meter->unk_02 = displayedHP;
    }
}

Next battleObject_updateHPMeters_801C168(void) {
    update_hp_meters();
    RETURN_TO_CALLER();
}

/* ── easeStepTowardTarget_801C1D0 ── */
/* Snap a value toward a target by 1/8 of the remaining distance (plus 2),
 * and record "state 2, counter 10" in the battle object.
 * Returns the adjusted value, clamped so it never passes the target. */
static u32 step_toward_target(u32 value, u32 target, BattleObject *object) {
    /* The struct is inferred from the summary (a battle object with a state
     * byte and a counter byte). The counter byte is at the CurAction offset. */
    object->CurState = BATTLE_OBJECT_CUR_STATE_EASING_TOWARD_TARGET;   /* state = 2 */
    object->CurAction = CUR_ACTION_STEP_TOWARD; /* counter = 10 */

    s32 diff = target - value;
    u32 result = value + ((diff >> 3) + 2);

    if ((s32)result > (s32)target)
        result = target;
    return result;
}

/* easeStepTowardTarget_801C1D0(value, target, object) -> adjusted value */
Next easeStepTowardTarget_801C1D0(void) {
    R0 = step_toward_target(R0, R1, G(BattleObject, R4));
    RETURN_TO_CALLER();
}

/* ── easeValueTowardTarget_801C1EA ── */
/* Minimum amount the value moves toward the target each call. */
enum { EASE_FIXED_STEP = 2 };

/* Moves value one eighth of the way toward target, plus a fixed step,
 * without ever going below target. Also sets the object's state and action
 * to 1. Returns the new value. */
static u32 ease_value_toward_target(u32 value, u32 target, BattleObject *object) {
    object->CurState = 1;
    object->CurAction = 1;

    s32 distance = value - target;
    s32 step = (distance >> 3) + EASE_FIXED_STEP;
    u32 eased = value - step;

    if ((s32)eased >= (s32)target)
        return eased;
    return target;
}

/* easeValueTowardTarget_801C1EA(r0 = value, r1 = target, r4 = object) -> r0 */
Next easeValueTowardTarget_801C1EA(void) {
    R0 = ease_value_toward_target(R0, R1, G(BattleObject, R4));
    RETURN_TO_CALLER();
}

/* ── battle_renderHpOverlays_801C202 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r6, r7; } call_renderHpDigits_801C296_result;
/* register form: generated wrapper: renderHpDigits_801C296 has no typed C interface yet */
static inline call_renderHpDigits_801C296_result call_renderHpDigits_801C296(u32 r4, u32 r7) {
    R4 = r4;
    R7 = r7;
    GUEST_CALL(renderHpDigits_801C296);
    return (call_renderHpDigits_801C296_result){ R3, R4, R6, R7 };
}

void decompress_portrait_tiles(Rec_decompress_portrait_tiles_r4 *r4, u32 r5, u8 *r7);
/* generated wrapper: chatbox_uploadFrameTileGFX_801C304 calls its typed function decompress_portrait_tiles directly (C values, no guest registers) */
static inline void call_chatbox_uploadFrameTileGFX_801C304(Rec_decompress_portrait_tiles_r4 *r4, u32 r5, u8 *r7) {
    decompress_portrait_tiles(r4, r5, r7);
}

ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object, Toolkit *toolkit);
typedef struct { u32 x; u32 y; u32 visible; } call_projectObjectToScreen_800362C_result_battle_renderHpOverlays_801C202;
/* generated wrapper: projectObjectToScreen_800362C calls its typed function project_object_to_screen directly (C values, no guest registers) */
static inline call_projectObjectToScreen_800362C_result_battle_renderHpOverlays_801C202 call_projectObjectToScreen_800362C_battle_renderHpOverlays_801C202(Rec_draw_and_refresh_hp_gauges_position *object) {
    ScreenProjection result = project_object_to_screen(object, &eToolkit);
    return (call_projectObjectToScreen_800362C_result_battle_renderHpOverlays_801C202){ result.x, result.y, result.visible };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_battle_renderHpOverlays_801C202;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_battle_renderHpOverlays_801C202 call_sprite_queueOamEntryThunk_802FE28_battle_renderHpOverlays_801C202(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_battle_renderHpOverlays_801C202){ R0, R4, R5, R6, R7 };
}

enum {
    HP_OVERLAY_ACTIVE = 0x02,
    HP_OVERLAY_FIXED_POSITION = 0x04,
    HP_OVERLAY_NO_X_ADJUSTMENT = 0x08,
    HP_OVERLAY_COUNT = 4,
    HP_OVERLAY_SIZE = 0x14
};

static void queue_hp_overlay(Rec_queue_hp_overlay_overlay *overlay, Rec_queue_hp_overlay_digits *digits, u32 tileOffset) {
    u32 x, y;

    if (overlay->unk_00 & HP_OVERLAY_FIXED_POSITION) {
        Camera *camera = eToolkit.CameraPtr;
        s32 cameraY = (s32)camera->Y >> 16;

        x = overlay->unk_04 + digits->unk_04;
        y = overlay->unk_05 - cameraY;
    } else {
        /* Follow the battle object using signed pixel offsets. */
        u32 object = overlay->unk_0C;
        call_projectObjectToScreen_800362C_result_battle_renderHpOverlays_801C202 position =
            call_projectObjectToScreen_800362C_battle_renderHpOverlays_801C202(G(Rec_draw_and_refresh_hp_gauges_position, object + 0x34));

        if (!position.visible)
            return;

        x = position.x + (s8)overlay->unk_04 + digits->unk_04;
        y = position.y + (s8)overlay->unk_05;
    }

    u32 attr01 = (((x << 16) | y) & 0x01FF00FF) | 0x80004000;
    call_sprite_queueOamEntryThunk_802FE28_battle_renderHpOverlays_801C202(attr01, 0xEB30 + tileOffset, 2, 0xDF);
}

/* register form: Both digit routines share a guest stack buffer. Preserve
 * the caller's registers across wrappers that use them for arguments. */
static u32 render_hp_overlays(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 overlay = A_byte_203EB50;
    u32 tileVram = 0x06016600;
    u32 tileOffset = 0;

    SP -= 28;
    Rec_queue_hp_overlay_digits *digits = G(Rec_queue_hp_overlay_digits, SP);

    /* Each overlay reserves eight tiles, even when inactive. */
    for (u32 i = 0; i < HP_OVERLAY_COUNT; i++) {
        if (LD8(overlay) & HP_OVERLAY_ACTIVE) {
            call_renderHpDigits_801C296(overlay, (u32)(uintptr_t)digits);
            call_chatbox_uploadFrameTileGFX_801C304(G(Rec_decompress_portrait_tiles_r4, overlay), tileVram, G(u8, digits));

            if (LD8(overlay) & HP_OVERLAY_NO_X_ADJUSTMENT)
                ST32((u32)(uintptr_t)digits + 4, 0);

            SP -= 4;
            ST32(SP, tileOffset);
            queue_hp_overlay(G(Rec_queue_hp_overlay_overlay, overlay), digits, tileOffset);
            tileOffset = LD32(SP);
            SP += 4;
        }

        overlay += HP_OVERLAY_SIZE;
        tileVram += 0x100;
        tileOffset += 8;
    }

    SP += 28;
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    return tileOffset;
}

Next battle_renderHpOverlays_801C202(void) {
    R3 = render_hp_overlays();
    RETURN_TO_CALLER();
}

/* ── renderHpDigits_801C296 ── */
/* register form: calls memory_bcdConvert outside this file, which has no typed C interface yet */
static u32 bcd_convert(u32 value) {
    R0 = value;
    GUEST_CALL(memory_bcdConvert);
    return R0;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

/* Render an HP-style 4-nibble readout derived from the object at src_obj
 * into the struct at dst_readout.
 *
 * The function preserves r3 (it is both an input and an output of the
 * original), so the typed wrapper takes it and returns it unchanged. r4,
 * r6 and r7 are also preserved by the original; they are passed in for the
 * memory operands but not modified by the typed code.
 *
 * Source object (r4):
 *   +0    u8  flags; bit 4 set => use "max - current" mode
 *   +2    u16 current HP (always read)
 *   +0xC  ptr whose +0x26 (u16) is the max-HP reference
 *   +0x10 u32 previously-rendered nibbles (snapshot for diff)
 *
 * Destination readout (r7):
 *   +0..+3  four nibble bytes (one 4-bit glyph each)
 *   +4      s32 pre-blit x-pixel offset from the digit count */
static u32 render_hp_digits(u32 r3_in, Rec_render_hp_digits_r4 *r4, u32 r6, u32 r7) {
    (void)r6;
    u32 flags = r4->unk_00;
    u32 hp    = r4->unk_02;

    u32 bcd_in = hp;
    if (flags & 0x10) {
        Rec_render_hp_digits_ref *ref = r4->unk_0C;
        u32 max_hp = ref->unk_26;
        bcd_in = max_hp - hp;
    }

    u32 bcd = bcd_convert(bcd_in);

    ST8(r7 + 0, bcd & 0xF);
    ST8(r7 + 1, (bcd >> 4)  & 0xF);
    ST8(r7 + 2, (bcd >> 8)  & 0xF);
    ST8(r7 + 3, (bcd >> 12) & 0xF);

    u32 digits = call_count_hex_digits(bcd);
    s32 x_offset = -(0x20 - (digits << 2));
    ST32(r7 + 4, x_offset);

    /* Right-justify: blank the high (leftmost) nibble positions with 0xA. */
    for (u32 i = digits; i < 4; i++) {
        ST8(r7 + i, 0xA);
    }

    /* Snapshot the previous value first, store the new value, then diff. */
    u32 prev = r4->unk_10;
    u32 cur  = LD32(r7);
    r4->unk_10 = cur;

    for (u32 i = 0; i < 4; i++) {
        u32 cur_nib = cur  & 0xF;
        u32 old_nib = prev & 0xF;
        u32 out = (cur_nib == old_nib) ? 0xB : cur_nib;
        ST8(r7 + i, out);
        cur  >>= 8;
        prev >>= 8;
    }

    return r3_in;
}

/* renderHpDigits_801C296(r3, r4=source object, r6, r7=destination readout) -> r3 r4 r6 r7 */
Next renderHpDigits_801C296(void) {
    R3 = render_hp_digits(R3, G(Rec_render_hp_digits_r4, R4), R6, R7);
    RETURN_TO_CALLER();
}

/* ── chatbox_uploadFrameTileGFX_801C304 ── */
/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_two_tiles(u32 src, u32 dst) {
    R0 = src;
    R1 = dst;
    R2 = 0x20;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    R0 = R0 + R2;
    R1 = R1 + 0x80;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* Decompress tiles for a battle portrait-style effect into VRAM.
 * The effect index comes from the byte at r4+8 and selects one of three
 * source-pointer tables. r7 points to four tile-index bytes; we walk them
 * from offset 3 down to 0. For each tile index != 0xB we look up its base
 * source pointer and queue two 0x20-byte DMA copies (the first to the
 * current dst, the next to dst + 0x80). After each iteration (skip or not),
 * dst advances by 0x20. */
void decompress_portrait_tiles(Rec_decompress_portrait_tiles_r4 *r4, u32 r5, u8 *r7) {
    u8 effect = r4->unk_08;
    u32 *src_table = off_801C34C[effect];
    u32 dst = r5;
    for (s32 i = 3; i >= 0; i--) {
        u8 tile_index = r7[i];
        if (tile_index != 0xB) {
            u32 base_src = src_table[tile_index];
            queue_two_tiles(base_src, dst);
        }
        dst += 0x20;
    }
}

Next chatbox_uploadFrameTileGFX_801C304(void) {
    /* R3-R7 are inputs that the original preserves across the call (push/pop
     * restores them). R4, R5, R6, R7 are written by the function body, so we
     * write them back explicitly; R3 is never modified and must be preserved. */
    u32 r3 = R3;
    decompress_portrait_tiles(G(Rec_decompress_portrait_tiles_r4, R4), R5, G(u8, R7));
    R3 = r3;
    RETURN_TO_CALLER();
}

/* ── battle_drawSideCounters ── */
/*
 * battle_drawSideCounters: Renders two right-aligned 3-digit counters (one per slot 0/1) for the current battle
 * side into VRAM tile buffers and records them in work-RAM digit buffers.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C368-0801C3A4 THUMB, bn6f asm00_2.s:28971). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawSideCounters_typed) */
static Next L_battle_drawSideCounters(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR;
L_0801C368:;
    /* 0801C368: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801C36A: mov r0, r10 */
    r0 = r10;
    /* 0801C36C: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801C36E: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801C370: bl battle_getSideCounterValue_802D1B4 */
    { R0 = r0; SYNC_SNAP(R2, R10) LR = (u32)0x801C374 | 1u; CALL_LEAF(battle_getSideCounterValue_802D1B4, 0x801C374); SYNC_CHECK(0x801C374, R2, R10); r0 = R0; lr = LR; RET_ASSERT(0x801C374); }
    /* 0801C374: ldr r1, dword_801C444 // =0x600c980 */
    r1 = 0x600C980;
    /* 0801C376: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0801C378: bl sprite_drawRightAligned3DigitNumber */
    { R1 = r1; SYNC_SNAP(R10) LR = (u32)0x801C37C | 1u; CALL_LEAF(sprite_drawRightAligned3DigitNumber, 0x801C37C); SYNC_CHECK(0x801C37C, R10); lr = LR; RET_ASSERT(0x801C37C); }
    /* 0801C37C: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0801C37E: ldr r1, off_801C454 // =byte_3001670 */
    r1 = A_byte_3001670;
    /* 0801C380: mov r2, #0 */
    r2 = 0;
    /* 0801C382: bl sub_801C3EE */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R10) LR = (u32)0x801C386 | 1u; CALL_LEAF(sub_801C3EE, 0x801C386); SYNC_CHECK(0x801C386, R10); r2 = R2; lr = LR; RET_ASSERT(0x801C386); }
    /* 0801C386: mov r0, r10 */
    r0 = r10;
    /* 0801C388: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801C38A: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801C38C: bl getBattleSideCounter */
    { R0 = r0; SYNC_SNAP(R2, R10) LR = (u32)0x801C390 | 1u; CALL_LEAF(getBattleSideCounter, 0x801C390); SYNC_CHECK(0x801C390, R2, R10); r0 = R0; lr = LR; RET_ASSERT(0x801C390); }
    /* 0801C390: ldr r1, dword_801C448 // =0x600ca40 */
    r1 = 0x600CA40;
    /* 0801C392: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0801C394: bl sprite_drawRightAligned3DigitNumber */
    { R1 = r1; SYNC_SNAP(R10) LR = (u32)0x801C398 | 1u; CALL_LEAF(sprite_drawRightAligned3DigitNumber, 0x801C398); SYNC_CHECK(0x801C398, R10); lr = LR; RET_ASSERT(0x801C398); }
    /* 0801C398: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0801C39A: ldr r1, off_801C458 // =word_3001684 */
    r1 = A_word_3001684;
    /* 0801C39C: mov r2, #1 */
    r2 = 1;
    /* 0801C39E: bl sub_801C3EE */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R10) LR = (u32)0x801C3A2 | 1u; CALL_LEAF(sub_801C3EE, 0x801C3A2); SYNC_CHECK(0x801C3A2, R10); r0 = R0; r2 = R2; lr = LR; RET_ASSERT(0x801C3A2); }
    /* 0801C3A2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_drawSideCounters_typed(void) {
    u32 return_address = LR;
    run(L_battle_drawSideCounters);
    LR = return_address;
    return R0;
}

/*
 * battle_drawSideCounters() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_drawSideCounters(void) {
    R0 = battle_drawSideCounters_typed();
    return DONE;
}

/* ── sprite_drawRightAligned3DigitNumber ── */
/*
 * sprite_drawRightAligned3DigitNumber: Renders a value (0–100) as a right-aligned 3-digit number of 8x16 tiles
 * into a graphics buffer, with leading blank tiles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C3A4-0801C3EE THUMB, bn6f asm00_2.s:29003). Contract: inputs r0 r1 lr; outputs r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_drawRightAligned3DigitNumber_typed) */
static Next L_sprite_drawRightAligned3DigitNumber(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R6 = r6; R7 = r7; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r6 = R6; r7 = R7; lr = LR; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, c = cpu.c, v = cpu.v;
    /* 0801C3A4: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0801C3A6: mov r6, r1 */
    r6 = r1;
    /* 0801C3A8: cmp r0, #0x64 */
    if (r0 != 0x64) goto L_0801C3B2;
    /* 0801C3AA: bne loc_801C3B2 */
    /* 0801C3AC: mov r0, #1 */
    r0 = 1;
    /* 0801C3AE: lsl r0, r0, #8 */
    r0 = (r0 << 8);
    /* 0801C3B0: b loc_801C3C8 */
    goto L_0801C3C8;
L_0801C3B2:;
    /* 0801C3B2: cmp r0, #0xa */
    if ((s32)r0 >= (s32)0xA) goto L_0801C3BE;
    /* 0801C3B4: bge loc_801C3BE */
    /* 0801C3B6: mov r1, #0xaa */
    r1 = 0xAA;
    /* 0801C3B8: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0801C3BA: orr r0, r1 */
    r0 = r0 | r1;
    /* 0801C3BC: b loc_801C3C8 */
    goto L_0801C3C8;
L_0801C3BE:;
    /* 0801C3BE: bl memory_bcdConvert */
    {  SYNC_SNAP(R4, R6, R7) LR = (u32)0x801C3C2 | 1u; CALL_LEAF(memory_bcdConvert, 0x801C3C2); SYNC_CHECK(0x801C3C2, R4, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801C3C2); }
    /* 0801C3C2: mov r1, #0xa */
    r1 = 0xA;
    /* 0801C3C4: lsl r1, r1, #8 */
    r1 = (r1 << 8);
    /* 0801C3C6: orr r0, r1 */
    r0 = r0 | r1;
L_0801C3C8:;
    /* 0801C3C8: mov r4, r0 */
    r4 = r0;
    /* 0801C3CA: mov r7, #3 */
    r7 = 3;
L_0801C3CC:;
    /* 0801C3CC: sub r1, r7, #1 */
    r1 = r7 - 1;
    /* 0801C3CE: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0801C3D0: mov r0, r4 */
    r0 = ADDS(r4, 0);
    /* 0801C3D2: lsr r0, r1 */
    r0 = LSR_REG(r0, (r1 & 0xFF));
    /* 0801C3D4: mov r1, #0xf */
    r1 = 0xF;
    /* 0801C3D6: and r0, r1 */
    r0 = r0 & r1;
    /* 0801C3D8: ldr r1, off_801C44C // =off_801D8D8 */
    r1 = A_off_801D8D8;
    /* 0801C3DA: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0801C3DC: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0801C3DE: mov r1, r6 */
    r1 = r6;
    /* 0801C3E0: mov r2, #0x40 */
    r2 = 0x40;
    /* 0801C3E2: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R6 = r6; R7 = r7;  LR = (u32)0x801C3E6 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801C3E6);  lr = LR; RET_ASSERT(0x801C3E6); }
    /* 0801C3E6: add r6, #0x40 */
    r6 = r6 + 0x40;
    /* 0801C3E8: sub r7, #1 */
    { u32 a = r7, b = 1; r7 = a - b;
      if (a != b) goto L_0801C3CC; }
    /* 0801C3EA: bne loc_801C3CC */
    /* 0801C3EC: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void sprite_drawRightAligned3DigitNumber_typed(u32 value, u32 dest_tile_buffer) {
    R0 = value;
    R1 = dest_tile_buffer;
    u32 return_address = LR;
    run(L_sprite_drawRightAligned3DigitNumber);
    LR = return_address;
}

/*
 * sprite_drawRightAligned3DigitNumber(r0 = value, r1 = dest_tile_buffer) -> nothing. The other results its
 * contract lists (r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next sprite_drawRightAligned3DigitNumber(void) {
    sprite_drawRightAligned3DigitNumber_typed(R0, R1);
    return DONE;
}

/* ── sub_801C3EE ── */
/*
 * sub_801C3EE: Proposed name: battle_queueCounterDigitGfxTransfer_801C3EE. Picks a counter digit tile graphic
 * from a table by value and queues its word-aligned VRAM transfer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C3EE-0801C416 THUMB, bn6f asm00_2.s:29048). Contract: inputs r0 r1 r2 lr; outputs nz c v r0 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801C3EE_typed) */
static Next L_sub_801C3EE(void) {
#define SAVE do { R0 = r0; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r2 = R2; r3 = R3; r4 = R4; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0801C3EE: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0801C3F0: mov r3, #0 */
    r3 = 0;
    /* 0801C3F2: cmp r0, #0x3c */
    if ((s32)r0 > (s32)0x3C) goto L_0801C3FE;
    /* 0801C3F4: bgt loc_801C3FE */
    /* 0801C3F6: add r3, #4 */
    r3 = r3 + 4;
    /* 0801C3F8: cmp r0, #0x19 */
    if ((s32)r0 > (s32)0x19) goto L_0801C3FE;
    /* 0801C3FA: bgt loc_801C3FE */
    /* 0801C3FC: add r3, #4 */
    r3 = r3 + 4;
L_0801C3FE:;
    /* 0801C3FE: mov r0, #0xc */
    r0 = 0xC;
    /* 0801C400: mul r0, r2 */
    r0 = r0 * r2;
    /* 0801C402: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0801C404: ldr r0, off_801C46C // =off_801D92C */
    r0 = A_off_801D92C;
    /* 0801C406: ldr r0, [r0,r3] */
    r0 = LD32(r0 + r3);
    /* 0801C408: mov r2, #0x14 */
    r2 = 0x14;
    /* 0801C40A: cmp r3, #0xc */
    if ((s32)r3 < (s32)0xC) goto L_0801C410;
    /* 0801C40C: blt loc_801C410 */
    /* 0801C40E: sub r2, #8 */
    r2 = r2 - 8;
L_0801C410:;
    /* 0801C410: bl QueueWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R2 = r2; SYNC_SNAP(R4, R6, R7) LR = (u32)0x801C414 | 1u; CALL_DIRECT(QueueWordAlignedGFXTransfer); SYNC_CHECK(0x801C414, R4, R6, R7); r3 = R3; lr = LR; RET_ASSERT(0x801C414); }
    /* 0801C414: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801C3EE_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_sub_801C3EE);
    LR = return_address;
    return R0;
}

/*
 * sub_801C3EE(r0 = a0, r1 = a1, r2 = a2) -> r0. The other results its contract lists (nz c v r2 r3 r4 r5 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sub_801C3EE(void) {
    R0 = sub_801C3EE_typed(R0, R1, R2);
    return DONE;
}

/* ── battle_initStripTilesAndOam_801C416 ── */
/*
 * battle_initStripTilesAndOam_801C416: Proposed name: battle_initStripTilesAndOam_801C416. Copies a fixed 10 by
 * 2 block of background tiles from a fixed tile id table, then queues two fixed OAM sprite entries for the
 * battle screen.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C416-0801C470 THUMB, bn6f asm00_2.s:29075). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initStripTilesAndOam_801C416_typed) */
static Next L_battle_initStripTilesAndOam_801C416(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR;
L_0801C416:;
    /* 0801C416: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0801C418: mov r0, #0x11 */
    r0 = 0x11;
    /* 0801C41A: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801C41C: mov r2, #0 */
    r2 = 0;
    /* 0801C41E: ldr r3, tileIds // =byte_801D904 */
    r3 = A_byte_801D904;
    /* 0801C420: mov r4, #0xa */
    r4 = 0xA;
    /* 0801C422: mov r5, #2 */
    r5 = 2;
    /* 0801C424: bl CopyBackgroundTiles // (j: u32, i: u32, which_tile_block_32x32: u32, tile_ids: *const u16, j_size: u32, i_size: u32 ) -> () */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5;  LR = (u32)0x801C428 | 1u; CALL_LEAF(CopyBackgroundTiles, 0x801C428);  r4 = R4; r5 = R5; lr = LR; RET_ASSERT(0x801C428); }
    /* 0801C428: ldr r0, dword_801C45C // =0x40780090 */
    r0 = 0x40780090;
    /* 0801C42A: ldr r1, dword_801C460 // =0x9768 */
    r1 = 0x9768;
    /* 0801C42C: mov r2, #1 */
    r2 = 1;
    /* 0801C42E: mov r3, #0 */
    r3 = 0;
    /* 0801C430: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5) LR = (u32)0x801C434 | 1u; CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801C434); SYNC_CHECK(0x801C434, R4, R5); lr = LR; RET_ASSERT(0x801C434); }
    /* 0801C434: ldr r0, dword_801C464 // =0x40a80090 */
    r0 = 0x40A80090;
    /* 0801C436: ldr r1, dword_801C468 // =0x976c */
    r1 = 0x976C;
    /* 0801C438: mov r2, #1 */
    r2 = 1;
    /* 0801C43A: mov r3, #0 */
    r3 = 0;
    /* 0801C43C: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5) LR = (u32)0x801C440 | 1u; CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801C440); SYNC_CHECK(0x801C440, R4, R5); r0 = R0; lr = LR; RET_ASSERT(0x801C440); }
    /* 0801C440: pop {r4,r5,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initStripTilesAndOam_801C416_typed(void) {
    u32 return_address = LR;
    run(L_battle_initStripTilesAndOam_801C416);
    LR = return_address;
    return R0;
}

/*
 * battle_initStripTilesAndOam_801C416() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initStripTilesAndOam_801C416(void) {
    R0 = battle_initStripTilesAndOam_801C416_typed();
    return DONE;
}

/* ── battleObject_tickCustomGauge_801C470 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battleObject_tickCustomGauge_801C470(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battleObject_tickCustomGauge_801C470(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags(void) {
    return battle_get_flags();
}

typedef struct { u32 ending, extra_a, extra_b; } call_battle_IsBattleEnding_800A97A_result;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result call_battle_IsBattleEnding_800A97A(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result){ R0, R1, R3 };
}

BattleFlagsResult set_battle_flags(Toolkit *toolkit, u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline u32 call_battle_setFlags(u32 flagBits) {
    return set_battle_flags(&eToolkit, flagBits).flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Battle object custom gauge tick (0x801C470).
 * Each tick adds the rate in the object's Timer2 field to the gauge in its Timer
 * field. Once the sum reaches GAUGE_MAX the gauge is clamped there, and unless the
 * battle is ending, flag GAUGE_FLAG is set and the gauge-full sound plays. Nothing
 * happens while the battle is paused, time-stopped, or GAUGE_FLAG is already set. */

#define GAUGE_MAX       0x4000
#define GAUGE_FLAG      2
#define SFX_GAUGE_FULL  0x8F    /* sound ID: gauge full (no name yet) */

static void tick_custom_gauge(BattleObject *obj) {
    /* Z is set while the battle is not paused: return while it is. */
    if (!call_battle_isPaused_battleObject_tickCustomGauge_801C470())
        return;
    /* Z is set while the battle is not time-stopped: return while it is. */
    if (!call_battle_isTimeStop_battleObject_tickCustomGauge_801C470())
        return;
    if (call_battle_getFlags() & GAUGE_FLAG)
        return;

    u32 rate = obj->Timer2;
    u32 gauge = obj->Timer;
    u32 sum = rate + gauge;
    obj->Timer = sum;

    /* The comparison uses the unclamped sum, as the original does. */
    if (sum < GAUGE_MAX)
        return;

    obj->Timer = GAUGE_MAX;

    /* Nonzero while the battle is in its end sequence. */
    if (call_battle_IsBattleEnding_800A97A().ending != 0)
        return;

    u32 flags = call_battle_setFlags(GAUGE_FLAG);
    call_PlaySoundEffect(SFX_GAUGE_FULL, flags);
}

/* battleObject_tickCustomGauge_801C470: r5 = battle object -> (no results) */
Next battleObject_tickCustomGauge_801C470(void) {
    tick_custom_gauge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_drawTimerTiles_801C4E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_IsBattleEnding_800A97A_result_battle_drawTimerTiles_801C4E4;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_drawTimerTiles_801C4E4 call_battle_IsBattleEnding_800A97A_battle_drawTimerTiles_801C4E4(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_drawTimerTiles_801C4E4){ R0, R1, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_call_sub_3005EBA_result_battle_drawTimerTiles_801C4E4;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battle_drawTimerTiles_801C4E4 call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battle_drawTimerTiles_801C4E4){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r7; } call_bg_writeTileIdRow_80018E0_result_battle_drawTimerTiles_801C4E4;
/* register form: generated wrapper: bg_writeTileIdRow_80018E0 has no typed C interface yet */
static inline call_bg_writeTileIdRow_80018E0_result_battle_drawTimerTiles_801C4E4 call_bg_writeTileIdRow_80018E0_battle_drawTimerTiles_801C4E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(bg_writeTileIdRow_80018E0);
    return (call_bg_writeTileIdRow_80018E0_result_battle_drawTimerTiles_801C4E4){ R0, R1, R2, R3, R7 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_bgmap_WriteTileIdAtBlock_800187C_result;
/* register form: generated wrapper: bgmap_WriteTileIdAtBlock_800187C has no typed C interface yet */
static inline call_bgmap_WriteTileIdAtBlock_800187C_result call_bgmap_WriteTileIdAtBlock_800187C_battle_drawTimerTiles_801C4E4(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bgmap_WriteTileIdAtBlock_800187C);
    return (call_bgmap_WriteTileIdAtBlock_800187C_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The gauge is 16 tiles wide on BG map 3, starting at block (7, 1).
 * Each tile holds 0x400 units, in 8 steps of 0x80. */
#define GAUGE_X            7
#define GAUGE_Y            1
#define GAUGE_BG           3
#define GAUGE_WIDTH        16
#define GAUGE_FULL         0x4000

#define GAUGE_TILE_PARTIAL 0x9222   /* +0..7: partly filled tile (+0 = empty) */
#define GAUGE_TILE_FILLED  0x922A   /* completely filled tile */
#define GAUGE_TILE_FLASH   0x9232   /* +0..3: flashing colours of a full gauge */

#define FULL_ANIM_FRAMES   0x70

/* BIOS Div: numerator / denominator. */
static u32 bios_div(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Full gauge: cycle its colour every 7 frames and switch the 4-tile
 * label in the middle every 8 frames. */
static void draw_full_gauge(Rec_draw_full_gauge_gauge *gauge) {
    u32 frame = (u32)gauge->unk_00 + 1;
    if (frame >= FULL_ANIM_FRAMES)
        frame = 0;
    gauge->unk_00 = frame;

    u32 colour = bios_div(frame, 7) & 3;
    call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_FLASH + colour,
                          GAUGE_WIDTH, 1);

    u32 label_tiles = A_byte_801C6C0 + (frame & 8);
    call_bg_writeTileIdRow_80018E0_battle_drawTimerTiles_801C4E4(13, GAUGE_Y, GAUGE_BG, label_tiles, 4);
}

/* Filling gauge: clear the bar, draw the whole filled tiles, then the
 * partly filled tile that follows them. */
static void draw_filling_gauge(u32 value) {
    call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_PARTIAL,
                          GAUGE_WIDTH, 1);

    u32 filled_tiles = value >> 10;
    if (filled_tiles != 0)
        call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_FILLED,
                              filled_tiles, 1);

    u32 partial_step = (value >> 7) & 7;
    call_bgmap_WriteTileIdAtBlock_800187C_battle_drawTimerTiles_801C4E4(GAUGE_X + filled_tiles, GAUGE_Y, GAUGE_BG,
                                          GAUGE_TILE_PARTIAL + partial_step);
}

/* Draw the battle's timer gauge, unless the battle is ending.
 * gauge: byte 0 = full-gauge animation frame, halfword 0x20 = gauge value. */
static void draw_timer_tiles(Rec_draw_full_gauge_gauge *gauge) {
    if (call_battle_IsBattleEnding_800A97A_battle_drawTimerTiles_801C4E4().r0 != 0)
        return;

    u32 value = gauge->unk_20;
    if (value >= GAUGE_FULL)
        draw_full_gauge(gauge);
    else
        draw_filling_gauge(value);
}

/* battle_drawTimerTiles_801C4E4(r5 = gauge state); r4-r6 are preserved */
Next battle_drawTimerTiles_801C4E4(void) {
    u32 saved_r4 = R4, gauge = R5, saved_r6 = R6;
    draw_timer_tiles(G(Rec_draw_full_gauge_gauge, gauge));
    R4 = saved_r4;
    R5 = gauge;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_playCounterHitSound_801C5F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_playCounterHitSound_801C5F4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Thresholds for the hit counter that determine the sound level. */
#define HIT_COUNTER_LV1  0x1500
#define HIT_COUNTER_LV2  0x2A00
#define HIT_COUNTER_LV3  0x4000

/* Jump-table index indicating we are in the counter-hit sequence. */
#define JUMP_INDEX_COUNTER 0x50

/* Battle-object field offsets (relative to r5). */
#define oBattleObj_HitSfxLevel    0x18
#define oBattleObj_PrevSfxLevel   0x19
#define oBattleObj_HitCounter     0x20

/*
 * Play a counter-hit sound when the hit counter has crossed into a higher
 * threshold than the previous call.  The level (0–3) is stored in the battle
 * object; a sound ID is selected from a u16 table only when the level
 * actually increased and the active-counter flag is set.
 */
static void playCounterHitSound(Rec_playCounterHitSound_battleObj *battleObj, Toolkit *toolkit) {
    /* Bail out if the game isn't in the counter-hit phase. */
    u8 *indexPtr = G(u8, toolkit->MainJumptableIndexPtr);
    if (*indexPtr == JUMP_INDEX_COUNTER)
        return;

    /* Shift current level → previous level slot. */
    u32 prevLevel = battleObj->unk_18;
    battleObj->unk_19 = prevLevel;

    /* Map the 16-bit hit counter to a new level 0–3. */
    u32 counter = battleObj->unk_20;
    u32 level = 0;
    if (counter >= HIT_COUNTER_LV1) {
        level = 1;
        if (counter >= HIT_COUNTER_LV2) {
            level = 2;
            if (counter == HIT_COUNTER_LV3)
                level = 3;
        }
    }
    battleObj->unk_18 = level;

    /* Proceed only when the "active counter" flag reads back as 1. */
    if (call_battle_testFlag0x40_800A8F8() != 1)
        return;

    /* Play a sound only when the level went up compared to the saved previous. */
    u32 newLevel  = battleObj->unk_18;
    u32 oldLevel  = battleObj->unk_19;
    if (newLevel <= oldLevel)
        return;

    /* Look up the sound ID: u16 table at byte_801C6E8 indexed by (level-1)*2. */
    u32 soundId = byte_801C6E8[(newLevel - 1)];
    call_PlaySoundEffect_battle_playCounterHitSound_801C5F4(soundId, level);
}

/* battle_playCounterHitSound_801C5F4(r5 = battleObj, r10 = toolkit) */
Next battle_playCounterHitSound_801C5F4(void) {
    playCounterHitSound(G(Rec_playCounterHitSound_battleObj, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_drawOrderBGSelectionArrows_801C640 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_IsBattleEnding_800A97A_result_battle_drawOrderBGSelectionArrows_801C640;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_drawOrderBGSelectionArrows_801C640 call_battle_IsBattleEnding_800A97A_battle_drawOrderBGSelectionArrows_801C640(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_drawOrderBGSelectionArrows_801C640){ R0, R1, R3 };
}

typedef struct { u32 r4, r6, r7; } call_call_sub_3005EBA_result_battle_drawOrderBGSelectionArrows_801C640;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battle_drawOrderBGSelectionArrows_801C640 call_call_sub_3005EBA_battle_drawOrderBGSelectionArrows_801C640(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battle_drawOrderBGSelectionArrows_801C640){ R4, R6, R7 };
}

/* register form: generated wrapper: bgmap_WriteTileIdAtBlock_800187C has no typed C interface yet */
static inline void call_bgmap_WriteTileIdAtBlock_800187C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bgmap_WriteTileIdAtBlock_800187C);
}

typedef struct { u32 r3, r7; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_battle_drawOrderBGSelectionArrows_801C640;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_drawOrderBGSelectionArrows_801C640 call_QueueEightWordAlignedGFXTransfer_battle_drawOrderBGSelectionArrows_801C640(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_drawOrderBGSelectionArrows_801C640){ R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Callee-saved registers that the original restores from its push/pop frame. */
typedef struct {
    u32 r4; Struct2035280 *r5; u32 r6;
} SavedRegs;

/* Draws the order-BG selection arrows for the battle object in r5.
 * Returns r4-r6 unchanged, since the original pops them back on every path. */
static SavedRegs draw_order_bg_selection_arrows(SavedRegs saved) {
    u32 obj = (u32)(uintptr_t)saved.r5;
    u32 bits;
    u32 shifted;
    u32 column;
    u32 row;
    s32 index;

    /* Nothing to draw while the battle is ending. */
    if (call_battle_IsBattleEnding_800A97A_battle_drawOrderBGSelectionArrows_801C640().r0 != 0)
        return saved;

    /* Arrow tile for the first cursor position. */
    call_call_sub_3005EBA_battle_drawOrderBGSelectionArrows_801C640(7, 1, 3, 0x9222, 0x10, 1);

    /* Object state: bits 10+ select a second arrow, and bits 7-9 and 10+ pick the BG tile. */
    bits = LD16(obj + 0x20);
    shifted = bits >> 10;
    if (shifted != 0)
        call_call_sub_3005EBA_battle_drawOrderBGSelectionArrows_801C640(7, 1, 3, 0x922A, shifted, 1);

    /* 0x4000 means no tile needs to be written. */
    if (bits != 0x4000) {
        column = 7 & (bits >> 7);
        row = 7 + (bits >> 10);
        call_bgmap_WriteTileIdAtBlock_800187C(row, 1, 3, 0x9222 + column);
    }

    /* Pick the arrow block for the current order-list entry (0 is treated as -2). */
    index = LD8(obj + 0x18);
    if (index == 0)
        index -= 2;
    index -= 1;

    /* Queue the 0x20-byte tile block for this entry. */
    call_QueueEightWordAlignedGFXTransfer_battle_drawOrderBGSelectionArrows_801C640(
        A_battleOrderBgTileIdBlocks + (index * 0x20),
        A_iGfxTransferBuffer,
        0x20);

    return saved;
}

Next battle_drawOrderBGSelectionArrows_801C640(void) {
    SavedRegs regs = {R4, G(Struct2035280, R5), R6};
    regs = draw_order_bg_selection_arrows(regs);
    R4 = regs.r4;
    R5 = (u32)(uintptr_t)regs.r5;
    R6 = regs.r6;
    RETURN_TO_CALLER();
}

/* ── battle_drawSelectedChipNameAndDamage_801C6EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; } call_call_sub_3005EBA_result_battle_drawSelectedChipNameAndDamage_801C6EE;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battle_drawSelectedChipNameAndDamage_801C6EE call_call_sub_3005EBA_battle_drawSelectedChipNameAndDamage_801C6EE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battle_drawSelectedChipNameAndDamage_801C6EE){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_battle_getSelectedChipForUse_800ED90_result;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result call_battle_getSelectedChipForUse_800ED90(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result){ R0, R1, R2, R3, R5 };
}

NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct { u32 text_table; u32 index; } call_chip_SelectNameTextTable_8027D10_result;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result call_chip_SelectNameTextTable_8027D10(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result){ result.text_table, result.index };
}

typedef struct { u32 r0, r5, r6, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_battle_drawSelectedChipNameAndDamage_801C6EE;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_battle_drawSelectedChipNameAndDamage_801C6EE call_renderTextGfx_8045F8C_battle_drawSelectedChipNameAndDamage_801C6EE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_battle_drawSelectedChipNameAndDamage_801C6EE){ R0, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r6, r7; } call_bg_writeTileIdRow_80018E0_result;
/* register form: generated wrapper: bg_writeTileIdRow_80018E0 has no typed C interface yet */
static inline call_bg_writeTileIdRow_80018E0_result call_bg_writeTileIdRow_80018E0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(bg_writeTileIdRow_80018E0);
    return (call_bg_writeTileIdRow_80018E0_result){ R3, R6, R7 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_draw_selected_chip_text_chipData *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_draw_selected_chip_text_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r2, r3, r7; } call_memory_bcdConvert_result;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result call_memory_bcdConvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result){ R0, R2, R3, R7 };
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

typedef struct { u32 r1, r6, r7; } call_battle_aiClassifyChipCategory_8012A38_result;
/* register form: generated wrapper: battle_aiClassifyChipCategory_8012A38 has no typed C interface yet */
static inline call_battle_aiClassifyChipCategory_8012A38_result call_battle_aiClassifyChipCategory_8012A38(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_aiClassifyChipCategory_8012A38);
    return (call_battle_aiClassifyChipCategory_8012A38_result){ R1, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_battle_drawSelectedChipNameAndDamage_801C6EE;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_drawSelectedChipNameAndDamage_801C6EE call_CopyBackgroundTiles_battle_drawSelectedChipNameAndDamage_801C6EE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_drawSelectedChipNameAndDamage_801C6EE){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHIP_DATA_FLAGS        9       /* byte offset in the chip data entry */
#define CHIP_FLAG_SHOW_DAMAGE  2

#define SAVED_REGS_SIZE        20      /* room of the original's push {r4-r7,lr} */
#define LOCALS_SIZE            0x30
#define LOCAL_CHIP_ID          0
#define LOCAL_DAMAGE           4
#define LOCAL_BONUS            8
#define LOCAL_TILES            0xC     /* 9x2 tile ids for the damage text */
#define TILE_ROW_BYTES_battle_drawSelectedChipNameAndDamage_801C6EE         0x12    /* 9 tiles of 2 bytes */

#define TILE_DIGIT_0           0xD1B8  /* each glyph is a top tile and a bottom tile */
#define TILE_PLUS              0xD1CE
#define TILE_MARK              0xD1D2  /* two glyph columns wide */

typedef struct {
    u32 r4, r5, r6, r7;
} ChipTextSavedRegs;

/* Write a BCD number's glyphs right to left, ending at lastCell.
 * Returns the cell just left of the number. */
static u32 write_damage_digits(u32 lastCell, u32 bcd, u32 digitCount) {
    u32 cell = lastCell;

    do {
        u32 tile = TILE_DIGIT_0 + (bcd & 0xF) * 2;
        ST16(cell, tile);
        ST16(cell + TILE_ROW_BYTES_battle_drawSelectedChipNameAndDamage_801C6EE, tile + 1);
        cell -= 2;
        bcd >>= 4;
    } while (--digitCount != 0);

    return cell;
}

/* Build the "damage + bonus" tiles in the frame and copy them to the background
 * at the given column. */
static void draw_chip_damage(u32 frame, u32 column) {
    u32 tiles = frame + LOCAL_TILES;

    u32 damageBcd = call_memory_bcdConvert(LD32(frame + LOCAL_DAMAGE)).r0;
    u32 cellCount = call_countHexDigits_8000C5C(damageBcd);
    u32 cursor = write_damage_digits(tiles + cellCount * 2 - 2, damageBcd, cellCount);

    u32 bonus = LD32(frame + LOCAL_BONUS);
    if (bonus != 0) {
        u32 bonusBcd = call_memory_bcdConvert(bonus).r0;
        u32 bonusDigits = call_countHexDigits_8000C5C(bonusBcd);
        Rec_draw_chip_damage_plusCell *plusCell = G(Rec_draw_chip_damage_plusCell, tiles + cellCount * 2);

        plusCell->unk_00 = TILE_PLUS;
        plusCell->unk_12 = TILE_PLUS + 1;
        cursor = write_damage_digits((u32)(uintptr_t)plusCell + bonusDigits * 2, bonusBcd, bonusDigits);
        cellCount += bonusDigits + 1;
    }

    /* the classifier also receives the digit cursor in r2 */
    u32 category = call_battle_aiClassifyChipCategory_8012A38(
        LD32(A_eStruct2035280 + 0x48), LD32(frame + LOCAL_CHIP_ID), cursor, 0).r1;
    if (category != 0) {
        Rec_draw_chip_damage_markCell *markCell = G(Rec_draw_chip_damage_markCell, tiles + cellCount * 2);
        markCell->unk_00 = TILE_MARK;
        markCell->unk_12 = TILE_MARK + 1;
        markCell->unk_02 = TILE_MARK + 2;
        markCell->unk_14 = TILE_MARK + 3;
    }

    call_CopyBackgroundTiles_battle_drawSelectedChipNameAndDamage_801C6EE(column, 0x12, 3, tiles, 9, 2);
}

/* Clear the chip text area, then draw the selected chip's name and, for
 * damaging chips, its damage. */
static void draw_selected_chip_text(u32 frame) {
    for (u32 offset = 0; offset < LOCALS_SIZE; offset += 4)
        ST32(frame + offset, 0);

    call_call_sub_3005EBA_result_battle_drawSelectedChipNameAndDamage_801C6EE cleared = call_call_sub_3005EBA_battle_drawSelectedChipNameAndDamage_801C6EE(0, 0x12, 3, 0, 0x11, 2);

    call_battle_getSelectedChipForUse_800ED90_result chip =
        call_battle_getSelectedChipForUse_800ED90(
            LD32(A_eStruct2035280 + 0x48), cleared.r4, cleared.r6);
    if (chip.r3 == 0)
        return;

    ST32(frame + LOCAL_CHIP_ID, chip.r0);
    ST32(frame + LOCAL_DAMAGE, chip.r1);
    ST32(frame + LOCAL_BONUS, chip.r2);

    /* render the name; the result is its width in tiles */
    call_chip_SelectNameTextTable_8027D10_result name =
        call_chip_SelectNameTextTable_8027D10(chip.r0);
    u32 nameWidth = call_renderTextGfx_8045F8C_battle_drawSelectedChipNameAndDamage_801C6EE(
        name.text_table, name.index, A_byte_203EBA0, 0x600CB00, 8, 1, A_dword_86B7AE0, 0).r0;

    call_bg_writeTileIdRow_80018E0(0, 0x12, 3, A_byte_801D944, nameWidth);
    call_bg_writeTileIdRow_80018E0(0, 0x13, 3, A_byte_801D954, nameWidth);

    Rec_draw_selected_chip_text_chipData *chipData = call_getChip8021DA8(LD32(frame + LOCAL_CHIP_ID));
    if (chipData->unk_09 & CHIP_FLAG_SHOW_DAMAGE)
        draw_chip_damage(frame, nameWidth);
}

/* register form: the tile buffer lives on the guest stack and its guest address is
 * passed to CopyBackgroundTiles. r4-r7 are handed back unchanged. */
static ChipTextSavedRegs draw_selected_chip_text_on_stack(ChipTextSavedRegs saved) {
    SP -= SAVED_REGS_SIZE + LOCALS_SIZE;
    draw_selected_chip_text(SP);
    SP += SAVED_REGS_SIZE + LOCALS_SIZE;
    return saved;
}

/* battle_drawSelectedChipNameAndDamage_801C6EE(): r4-r7 preserved */
Next battle_drawSelectedChipNameAndDamage_801C6EE(void) {
    ChipTextSavedRegs kept =
        draw_selected_chip_text_on_stack((ChipTextSavedRegs){ R4, R5, R6, R7 });
    R4 = kept.r4;
    R5 = kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── battle_tickLowHpWarning_801C840 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_tickLowHpWarning_801C840(void) {
    return get_battle_mode();
}

BattleOverResult check_battle_over(Toolkit *toolkit);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_tickLowHpWarning_801C840(void) {
    return check_battle_over(&eToolkit).result;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_tickLowHpWarning_801C840(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_tickLowHpWarning_801C840(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

static void tick_low_hp_warning(Rec_tick_low_hp_warning_hpDisplay *hpDisplay) {
    Rec_tick_low_hp_warning_actor *actor = hpDisplay->unk_48;

    if (call_GetBattleMode_battle_tickLowHpWarning_801C840() == 6) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        actor = G(Rec_tick_low_hp_warning_actor, LD32((uintptr_t)battleState + oBattleState_AlivePlayerActors));
        if (!actor)
            return;
    }

    /* Sound the warning every 45 active ticks at or below one-quarter HP. */
    if (!call_battle_isBattleOver_battle_tickLowHpWarning_801C840() && call_battle_isPaused_battle_tickLowHpWarning_801C840()) {
        u32 hp = actor->unk_24;
        u32 lowHpThreshold = actor->unk_26 >> 2;

        if (hp <= lowHpThreshold) {
            u32 warningTimer = (u32)hpDisplay->unk_06 + 1;
            hpDisplay->unk_06 = warningTimer;
            if (warningTimer >= 45) {
                hpDisplay->unk_06 = 0;
                call_PlaySoundEffect_battle_tickLowHpWarning_801C840(SOUND_LOW_HP, lowHpThreshold);
            }
        }
    }

    /* Snap to the actor's HP when requested. */
    if (hpDisplay->unk_1C) {
        hpDisplay->unk_24 = actor->unk_24;
    }

    /* An explicit HP override bypasses the counting animation. */
    s32 targetHp = hpDisplay->unk_26;
    s32 displayedHp;
    if (targetHp != 0xFFFF) {
        displayedHp = hpDisplay->unk_26;
        hpDisplay->unk_24 = displayedHp;
    } else {
        targetHp = actor->unk_24;
        displayedHp = hpDisplay->unk_24;
    }

    /* Count toward the target faster when the HP difference is larger. */
    if (targetHp != displayedHp) {
        if (targetHp < displayedHp) {
            hpDisplay->unk_03 = 2;
            displayedHp -= ((displayedHp - targetHp) >> 3) + 4;
            if (displayedHp < targetHp)
                displayedHp = targetHp;
        } else {
            hpDisplay->unk_03 = 1;
            displayedHp += ((targetHp - displayedHp) >> 3) + 4;
            if (displayedHp > targetHp)
                displayedHp = targetHp;
        }

        hpDisplay->unk_24 = displayedHp;
        hpDisplay->unk_05 = 15;
        return;
    }

    /* Keep the HP change indicator for 15 ticks after counting stops. */
    u32 changeTimer = hpDisplay->unk_05;
    if (changeTimer) {
        --changeTimer;
        hpDisplay->unk_05 = changeTimer;
        if (changeTimer)
            return;
    }

    /* Keep the low-HP indicator active unless HP is overridden. */
    if (hpDisplay->unk_26 == 0xFFFF &&
        targetHp <= (s32)(actor->unk_26 >> 2)) {
        hpDisplay->unk_03 = 2;
    } else {
        hpDisplay->unk_03 = 0;
    }
}

Next battle_tickLowHpWarning_801C840(void) {
    tick_low_hp_warning(G(Rec_tick_low_hp_warning_hpDisplay, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_drawHPNumber_801C906 ── */
/* Tile id of the first small digit glyph. Each digit is two vertically stacked tiles
 * (top at DIGIT_GLYPH_TILES + digit*2, bottom one below it), so a nibble indexes its
 * glyph directly; nibble 0xA is the blank used to pad short numbers. */
#define DIGIT_GLYPH_TILES  0xD1A0
#define BLANK_TILE_NIBBLES 0xAAAA

/* register form: calls memory_bcdConvert outside this file, which has no typed C interface yet */
static u32 to_packed_bcd(u16 value) {
    R0 = value;
    GUEST_CALL(memory_bcdConvert);
    return R0;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits_sub_801C906(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_background_tiles_sub_801C906(u32 j, u32 i, u32 which_tile_block_32x32, u16 *tile_ids,
                                  u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = which_tile_block_32x32;
    R3 = (u32)(uintptr_t)tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_gfx_transfer(u32 queued_src, u32 mut_queued_dest, u32 queued_size) {
    R0 = queued_src;
    R1 = mut_queued_dest;
    R2 = queued_size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* The original pushes r4-r7 on entry and pops them on return (r5 comes back via the
 * mid-function pop and the last callee preserving it), so these must reach the caller
 * with their entry values even though the gfx callees clobber the live registers. */
struct PreservedRegisters {
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
};

/* Redraw an object's four-digit decimal readout (its HP shown on the field):
 * convert the value at +0x24 into decimal digits, stamp them right-aligned with the
 * digit glyphs into background tile block 3 at the object's map position, and queue
 * the 32-byte companion tile selected by the index at +3 for VRAM upload.
 * The preserved registers ride through unchanged, as the original's push/pop guarantees. */
static struct PreservedRegisters draw_number_label(u32 obj, struct PreservedRegisters preserved) {
    /* One decimal digit per nibble; shifting 0xAAAA past the significant digits fills the
     * unused high positions with 0xA, so the number comes out right-aligned and blank-padded. */
    u32 packed = to_packed_bcd(LD16(obj + 0x24));
    packed |= BLANK_TILE_NIBBLES << (call_count_hex_digits_sub_801C906(packed) * 4);

    /* register form: the 4x2 tile-id buffer must live at a guest stack address,
     * since that address is handed to CopyBackgroundTiles */
    SP -= 0x10;
    u16 *tile_ids = G(u16, SP);

    /* Fill the 4x2 tile grid from the right: each nibble picks a digit glyph
     * (its top tile plus the tile directly beneath it). */
    for (int column = 3; column >= 0; column--) {
        u32 top_tile = DIGIT_GLYPH_TILES + (packed & 0xF) * 2;
        ST16((u32)(uintptr_t)tile_ids + column * 2, top_tile);
        ST16((u32)(uintptr_t)tile_ids + 8 + column * 2, top_tile + 1);
        packed >>= 4;
    }

    /* Draw the 4-wide, 2-tall block one tile right of the stored map position. */
    copy_background_tiles_sub_801C906(LD8(obj + 1) + 1, LD8(obj + 2), 3, tile_ids, 4, 2);

    SP += 0x10;

    /* Queue the companion tile: 32 bytes of ROM gfx chosen by the object's index,
     * described by the {source, destination, size} table at off_801C970. */
    Rec_off_801C970 *upload = &off_801C970;
    queue_gfx_transfer(LD32((u32)(uintptr_t)upload) + LD8(obj + 3) * 0x20, LD32((u32)(uintptr_t)upload + 4), LD32((u32)(uintptr_t)upload + 8));

    return preserved;
}

/* chatbox_drawHPNumber_801C906(r5 = label object) -> r3 (leftover from the gfx transfer call),
 * r4-r7 restored to their entry values */
Next chatbox_drawHPNumber_801C906(void) {
    struct PreservedRegisters preserved = { R4, R5, R6, R7 };
    struct PreservedRegisters out = draw_number_label(R5, preserved);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectStoryFlags_801C984 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 story_flag_from_battle_state(u32 caller_value, Toolkit *toolkit);
/* generated wrapper: battle_getStoryFlagFromBattleState_802CE60 calls its typed function story_flag_from_battle_state directly (C values, no guest registers) */
static inline u32 call_battle_getStoryFlagFromBattleState_802CE60(u32 caller_value) {
    return story_flag_from_battle_state(caller_value, G(Toolkit, A_eToolkit));
}

/* battle_initObjectStoryFlags_801C984: sets the AI data's first story-flag byte
 * to 1 if battle story flag 0 is set, else 0, then does the same for flag 1
 * into the second byte. */
static void init_object_story_flags(AIData *aiData) {
    u32 firstFlag = call_battle_getStoryFlagFromBattleState_802CE60(0);
    aiData->BPwrAtk = (firstFlag != 0) ? 1 : 0;

    u32 secondFlag = call_battle_getStoryFlagFromBattleState_802CE60(1);
    aiData->PoisonTickCounter = (secondFlag != 0) ? 1 : 0;
}

/* battle_initObjectStoryFlags_801C984(r5 = AI data) -> no registers or flags */
Next battle_initObjectStoryFlags_801C984(void) {
    init_object_story_flags(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── syncCurrentFieldsAndNotify_801C9A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; Struct2035280 *r5; u32 r6, r7; } call_background_drawPresetTileBlock_801C9C8_result;
/* register form: generated wrapper: background_drawPresetTileBlock_801C9C8 has no typed C interface yet */
static inline call_background_drawPresetTileBlock_801C9C8_result call_background_drawPresetTileBlock_801C9C8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(background_drawPresetTileBlock_801C9C8);
    return (call_background_drawPresetTileBlock_801C9C8_result){ R3, R4, G(Struct2035280, R5), R6, R7 };
}

/* syncCurrentFieldsAndNotify_801C9A4: 0801C9A4-0801C9C8 THUMB, bn6f asm00_2.s:29262.
 * Field layout at the pointer in r5:
 *   +7 / +8  : latest value / value last notified (tile block 6)
 *   +9 / +10 : latest value / value last notified (tile block 0x1A)
 * When a pair differs, the last-notified byte is updated and the tile block
 * is redrawn. The callee's r3..r7 results are kept, and r3/r4/r6/r7 pass
 * through unchanged when nothing is notified. */

typedef struct {
    u32 r3, r4; Struct2035280 *r5; u32 r6, r7;
} SyncRegs;

#define SYNC_TILE_BLOCK_A 6
#define SYNC_TILE_BLOCK_B 0x1A

static SyncRegs sync_current_fields_and_notify(SyncRegs regs)
{
    /* regs.r5 is the fields pointer on entry. */
    u32 fields = (u32)(uintptr_t)regs.r5;

    /* First pair: +7 (latest) against +8 (last notified). */
    u8 latestA = LD8(fields + 7);
    if (LD8(fields + 8) != latestA) {
        ST8(fields + 8, latestA);
        call_background_drawPresetTileBlock_801C9C8_result res =
            call_background_drawPresetTileBlock_801C9C8(SYNC_TILE_BLOCK_A, latestA);
        regs = (SyncRegs){ res.r3, res.r4, res.r5, res.r6, res.r7 };
    }

    /* The second pair is read through the r5 value the callee left behind. */
    fields = (u32)(uintptr_t)regs.r5;

    /* Second pair: +9 (latest) against +10 (last notified). */
    u8 latestB = LD8(fields + 9);
    if (LD8(fields + 10) != latestB) {
        ST8(fields + 10, latestB);
        call_background_drawPresetTileBlock_801C9C8_result res =
            call_background_drawPresetTileBlock_801C9C8(SYNC_TILE_BLOCK_B, latestB);
        regs = (SyncRegs){ res.r3, res.r4, res.r5, res.r6, res.r7 };
    }

    return regs;
}

/* Thin adapter: registers in, one typed call, registers out. */
Next syncCurrentFieldsAndNotify_801C9A4(void) {
    SyncRegs out = sync_current_fields_and_notify((SyncRegs){ R3, R4, G(Struct2035280, R5), R6, R7 });
    R3 = out.r3;
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── background_drawPresetTileBlock_801C9C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 copy_result_a, copy_result_b, copy_result_c, copy_end_ptr, kept_value_a, kept_value_b;
    bool z, n, c, v;
} call_CopyBackgroundTiles_result_background_drawPresetTileBlock_801C9C8;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_background_drawPresetTileBlock_801C9C8 call_CopyBackgroundTiles_background_drawPresetTileBlock_801C9C8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_background_drawPresetTileBlock_801C9C8){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Preset tile block layout: drawn in one fixed tile row, in one tile block,
 * and 4 tiles wide by 2 tiles tall. */
enum {
    PRESET_BLOCK_ROW = 2,
    PRESET_BLOCK_TILE_BLOCK = 3,
    PRESET_BLOCK_WIDTH_TILES = 4,
    PRESET_BLOCK_HEIGHT_TILES = 2,
};

/* Draws one preset 32x32 tile block. Each preset is a 16-byte record in the
 * tile-id table; preset_index selects the record. The original restores the
 * two caller values from the stack on return, so they come back as they went in. */
typedef struct {
    u32 copy_end_ptr, caller_value_a; Struct2035280 *caller_value_b; u32 kept_value_a, kept_value_b;
} DrawPresetTileBlockResult;

static DrawPresetTileBlockResult draw_preset_tile_block(u32 column, u32 preset_index,
                                                        u32 caller_value_a, Struct2035280 *caller_value_b) {
    u32 tile_ids = A_byte_801D964 + (preset_index << 4);
    call_CopyBackgroundTiles_result_background_drawPresetTileBlock_801C9C8 copied =
        call_CopyBackgroundTiles_background_drawPresetTileBlock_801C9C8(column, PRESET_BLOCK_ROW, PRESET_BLOCK_TILE_BLOCK, tile_ids, PRESET_BLOCK_WIDTH_TILES, PRESET_BLOCK_HEIGHT_TILES);

    DrawPresetTileBlockResult out;
    out.copy_end_ptr = copied.copy_end_ptr;
    out.caller_value_a = caller_value_a;
    out.caller_value_b = caller_value_b;
    out.kept_value_a = copied.kept_value_a;
    out.kept_value_b = copied.kept_value_b;
    return out;
}

/* Adapter: column and preset index in; copy end, caller values and kept values out. */
Next background_drawPresetTileBlock_801C9C8(void) {
    DrawPresetTileBlockResult out = draw_preset_tile_block(R0, R1, R4, G(Struct2035280, R5));
    R3 = out.copy_end_ptr;
    R4 = out.caller_value_a;
    R5 = (u32)(uintptr_t)out.caller_value_b;
    R6 = out.kept_value_a;
    R7 = out.kept_value_b;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result;
void forward_to_sprite_queueOamEntry(void);
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 runs its typed function forward_to_sprite_queueOamEntry directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    forward_to_sprite_queueOamEntry();
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue the two OAM entries that make up the pair. The entry attributes are fixed
 * constants; the thunk is called once for each entry. */
#define OAM_PAIR_FIRST_ATTR01   0x8064403Fu
#define OAM_PAIR_FIRST_ATTR2    0xE370u
#define OAM_PAIR_SECOND_ATTR01  0x0084803Fu
#define OAM_PAIR_SECOND_ATTR2   0xE378u
#define OAM_PAIR_LAYER          0u
#define OAM_PAIR_POSITION       6

static void queue_oam_pair(void) {
    /* The thunk leaves r2/r3 unchanged, so the second entry uses the same layer and position. */
    call_sprite_queueOamEntryThunk_802FE28(OAM_PAIR_FIRST_ATTR01, OAM_PAIR_FIRST_ATTR2,
                                           OAM_PAIR_LAYER, OAM_PAIR_POSITION);
    call_sprite_queueOamEntryThunk_802FE28(OAM_PAIR_SECOND_ATTR01, OAM_PAIR_SECOND_ATTR2,
                                           OAM_PAIR_LAYER, OAM_PAIR_POSITION);
}

/* sprite_queueOamPair(): no register results or flags are computed here; the callee
 * wrappers leave r3-r7 and the flags as the original does. */
Next sprite_queueOamPair(void) {
    queue_oam_pair();
    RETURN_TO_CALLER();
}

/* ── object_countdownTimer_801CA0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_object_countdownTimer_801CA0C(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

typedef struct { u32 leftover_0, leftover_1, leftover_2, leftover_3, leftover_4, leftover_5, leftover_6, leftover_7, leftover_8, leftover_9, leftover_10, leftover_11, leftover_12; bool z, n, c, v; } call_dispatch_801DACC_result_object_countdownTimer_801CA0C;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_object_countdownTimer_801CA0C call_dispatch_801DACC_object_countdownTimer_801CA0C(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_object_countdownTimer_801CA0C){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_countdownTimer_801CA0C: 0801CA0C-0801CA28 THUMB, bn6f asm00_2.s:29337
 *
 * Counts down the object's timer byte. While it is still above zero, nothing
 * else happens. When it reaches zero, clears the expiry bit in the flags word
 * and dispatches the battle screen update for that same bit. */
#define TIMER_EXPIRED_UPDATE_BIT 0x100

static void tick_countdown_timer(BattleObject *obj) {
    /* this byte serves as the countdown here */
    if (--obj->PhaseInitialized != 0)
        return;

    /* the condition flags left by the clear are not needed: the dispatch
     * overwrites them, and callers of this function do not read them */
    call_flags_clearBits_eStruct2035280_801BED6_object_countdownTimer_801CA0C(TIMER_EXPIRED_UPDATE_BIT);
    call_dispatch_801DACC_object_countdownTimer_801CA0C(TIMER_EXPIRED_UPDATE_BIT);
}

/* object_countdownTimer_801CA0C: r5 = object; the object pointer is preserved */
Next object_countdownTimer_801CA0C(void) {
    tick_countdown_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801CA28 ── */
/* Mask that wraps the counter back to 0 after 63: the original keeps the value in 6 bits. */
#define COUNTER_WRAP_MASK 0x3F

/* Advance a byte frame counter by one, wrapping at 64. Returns the new value. */
static u32 advance_wrapping_counter(u8 *counter) {
    u32 next = (*counter + 1) & COUNTER_WRAP_MASK;
    *counter = next;
    return next;
}

/* sub_801CA28(r5 = counter address, lr = return address)
 * Outputs: r0 = new counter value, r1 = wrap mask, flags from the masked result.
 * The carry and overflow flags come from the original ADDS of a byte plus 1,
 * which can never carry or overflow, so both are clear. SET_FLAGS_ADD(x, 0)
 * sets N and Z from x and clears C and V, matching that. */
Next sub_801CA28(void) {
    R0 = advance_wrapping_counter(G(u8, R5));
    R1 = COUNTER_WRAP_MASK;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── ow_drawTilePatchByState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_CopyBackgroundTiles_result_ow_drawTilePatchByState;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_ow_drawTilePatchByState call_CopyBackgroundTiles_ow_drawTilePatchByState(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_ow_drawTilePatchByState){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r7; bool z, n, c, v; } call_call_sub_3005EBA_result_ow_drawTilePatchByState;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_ow_drawTilePatchByState call_call_sub_3005EBA_ow_drawTilePatchByState(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_ow_drawTilePatchByState){ R0, R1, R2, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_drawTilePatchByState (0801CA34): draws a 32x32 block of background tiles for an
 * overworld object whose state byte is on a 32-pixel boundary.
 * r4 and r6 are restored to their entry values (the original pops them), and r5 is
 * the object pointer, returned unchanged. */

typedef struct {
    u32 r0;        /* result for r0 */
    u32 r1;        /* result for r1 */
    u32 r4;        /* entry value, restored */
    u32 r5;        /* object pointer, restored */
    u32 r6;        /* entry value, restored */
    u32 nz_value;  /* SET_FLAGS_NZ(nz_value) reproduces the N/Z flags */
} TilePatchResult;

/* Re-encode a callee's Z and N flags so that SET_FLAGS_NZ reproduces them. */
static u32 nz_value_from_flags(bool z, bool n) {
    if (z) return 0;
    if (n) return 0x80000000u;
    return 1;
}

static TilePatchResult draw_tile_patch(Rec_draw_tile_patch_obj *obj, u32 entry_r4, u32 entry_r6) {
    u8 state = obj->unk_00;
    /* Table at dword_801CA7C indexed by the byte at obj+0xB. */
    u8 tile_group = dword_801CA7C[obj->unk_0B];
    u32 j = 0x16 - tile_group;
    u32 j_size = 8 + tile_group;
    TilePatchResult res;

    /* The original restores r4, r5 and r6 on every path. */
    res.r4 = entry_r4;
    res.r5 = (u32)(uintptr_t)obj;
    res.r6 = entry_r6;

    if ((state & 0x1F) != 0) {
        /* Not on a 32-pixel boundary: nothing is drawn. The AND leaves
         * r0 = state and r1 = state & 0x1F, and sets N/Z from r1. */
        res.r0 = state;
        res.r1 = state & 0x1F;
        res.nz_value = res.r1;
        return res;
    }

    if (state < 0x20) {
        call_CopyBackgroundTiles_result_ow_drawTilePatchByState r =
            call_CopyBackgroundTiles_ow_drawTilePatchByState(j, 4, 3, A_byte_801D984, j_size, 2);
        res.r0 = r.r0;
        res.r1 = r.r1;
        res.nz_value = nz_value_from_flags(r.z, r.n);
        return res;
    }

    call_call_sub_3005EBA_result_ow_drawTilePatchByState s = call_call_sub_3005EBA_ow_drawTilePatchByState(j, 4, 3, 0, j_size, 2);
    res.r0 = s.r0;
    res.r1 = s.r1;
    res.nz_value = nz_value_from_flags(s.z, s.n);
    return res;
}

Next ow_drawTilePatchByState(void) {
    TilePatchResult res = draw_tile_patch(G(Rec_draw_tile_patch_obj, R5), R4, R6);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── background_drawTileStrips_801CA80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r6; } call_CopyBackgroundTiles_result_background_drawTileStrips_801CA80;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_background_drawTileStrips_801CA80 call_CopyBackgroundTiles_background_drawTileStrips_801CA80(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_background_drawTileStrips_801CA80){ R0, R2, R3, R6 };
}

#define NAME_ROWS_END    8       /* screen row after the last label (4 labels, 2 rows each) */
#define LABEL_WIDTH      9       /* tiles per label row */
#define LABEL_HEIGHT     2
#define LABEL_LIST       0x28    /* object offset: one u16 width/offset per label */
#define LABEL_LIST_END   0xFF
#define LABEL_FIRST_TILE 0xD1DA  /* tilemap entry of the first label's top-left tile */
#define SCREEN_COLUMNS   0x1E

/* Draw up to four 9x2-tile labels, stacked from the top of the background. Each
 * list entry says how many columns from the right screen edge its label starts;
 * 0xFF ends the list.
 * register form: the tile map is built in a guest stack buffer whose address is
 * passed to CopyBackgroundTiles. */
static void draw_right_aligned_labels(u32 object) {
    u32 entry = object + LABEL_LIST;

    SP -= 0x3C;
    u16 *tile_ids = G(u16, SP + 4);

    for (u32 row = 0; row != NAME_ROWS_END; row += LABEL_HEIGHT, entry += 2) {
        u32 columns_from_right = LD16(entry);
        if (columns_from_right == LABEL_LIST_END)
            break;

        /* each label's tiles are stored column by column: top, then bottom */
        u32 first_tile = LABEL_FIRST_TILE + LABEL_WIDTH * row;
        for (u32 x = 0; x != LABEL_WIDTH; x++)
            ST16((u32)(uintptr_t)tile_ids + x * 2, first_tile + x * 2);
        for (u32 x = 0; x != LABEL_WIDTH; x++)
            ST16((u32)(uintptr_t)tile_ids + (LABEL_WIDTH + x) * 2, first_tile + 1 + x * 2);

        call_CopyBackgroundTiles_background_drawTileStrips_801CA80(SCREEN_COLUMNS - columns_from_right, row, 0,
                                 tile_ids, LABEL_WIDTH, LABEL_HEIGHT);
    }

    SP += 0x3C;
}

/* background_drawTileStrips_801CA80(r5 = object); r4-r6 are preserved, r3 is left as the last tile copy left it */
Next background_drawTileStrips_801CA80(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    draw_right_aligned_labels(object);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateAnimAndState_801CADC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC call_GetBattleNaviStatsByte_battleObject_updateAnimAndState_801CADC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC){ R0, R6 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_battleObject_loadBeastOutFormGfx_801CC34_result;
/* register form: generated wrapper: battleObject_loadBeastOutFormGfx_801CC34 has no typed C interface yet */
static inline call_battleObject_loadBeastOutFormGfx_801CC34_result call_battleObject_loadBeastOutFormGfx_801CC34(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_loadBeastOutFormGfx_801CC34);
    return (call_battleObject_loadBeastOutFormGfx_801CC34_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_battle_updateObjectAnim_801CB38_result;
/* register form: generated wrapper: battle_updateObjectAnim_801CB38 has no typed C interface yet */
static inline call_battle_updateObjectAnim_801CB38_result call_battle_updateObjectAnim_801CB38(u32 r4, Struct2035280 *r5, u32 r6) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battle_updateObjectAnim_801CB38);
    return (call_battle_updateObjectAnim_801CB38_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_ai_tickPwrAtkPresses_801CC94_result;
/* register form: generated wrapper: battle_ai_tickPwrAtkPresses_801CC94 has no typed C interface yet */
static inline call_battle_ai_tickPwrAtkPresses_801CC94_result call_battle_ai_tickPwrAtkPresses_801CC94(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ai_tickPwrAtkPresses_801CC94);
    return (call_battle_ai_tickPwrAtkPresses_801CC94_result){ R4, R5, R6, R7 };
}

/* battleObject_updateAnimAndState_801CADC: 0801CADC-0801CB38 THUMB, bn6f asm00_2.s:29480 */

/* Registers the function returns: r4..r7 as left by the final tick call. */
typedef struct {
    u32 reg4, reg5, reg6, reg7;
} ObjectAnimRegs;

/* Object fields used here:
 *   +0x14 anim countdown (frames until the shown form is refreshed)
 *   +0x15 shown form id
 *   +0x17 requested form id (0xFF = none, use the player navi's stats)
 *   +0x1F beast-out flag */
static ObjectAnimRegs battleObject_updateAnimAndState(u32 reg4, u32 obj, u32 reg6, Toolkit *toolkit) {
    u32 form_id = LD8(obj + 0x17);
    u32 anim_countdown;
    u32 gfx_arg;
    bool load_beast_gfx;
    u32 anim_result;

    /* No form requested: fall back to the player navi's stats byte. */
    if (form_id == 0xFF) {
        BattleState *battle_state = toolkit->BattleStatePtr;
        call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC nav =
            call_GetBattleNaviStatsByte_battleObject_updateAnimAndState_801CADC(battle_state->PlayerSide, 0x29);
        form_id = nav.r0;
        reg6 = nav.r6;
    }

    /* Decide between the beast-out gfx loader and the plain animation update. */
    gfx_arg = form_id;
    anim_countdown = LD8(obj + 0x14);
    if (anim_countdown == 0) {
        /* Idle: when the requested form differs from the shown one, start a 10-frame countdown. */
        u32 shown_form = LD8(obj + 0x15);
        if (form_id != shown_form && shown_form != 0xFF)
            ST8(obj + 0x14, 0x0A);
        load_beast_gfx = (form_id != 0);
    } else {
        anim_countdown -= 1;
        ST8(obj + 0x14, anim_countdown);
        if (anim_countdown == 0) {
            /* Countdown finished: show the requested form now. */
            ST8(obj + 0x15, form_id);
            load_beast_gfx = (form_id != 0);
        } else if (anim_countdown & 2) {
            /* Mid-countdown, bit 1 set: the beast-out flag decides. */
            u32 beast_flag = LD8(obj + 0x1F);
            gfx_arg = beast_flag;
            load_beast_gfx = (beast_flag != 0);
        } else {
            load_beast_gfx = (form_id != 0);
        }
    }

    /* Run the chosen routine and store the r0 it leaves as the shown form. */
    if (load_beast_gfx) {
        call_battleObject_loadBeastOutFormGfx_801CC34_result gfx =
            call_battleObject_loadBeastOutFormGfx_801CC34(gfx_arg, reg4, obj, reg6);
        anim_result = gfx.r0;
        reg4 = gfx.r4;
        obj = gfx.r5;
        reg6 = gfx.r6;
    } else {
        call_battle_updateObjectAnim_801CB38_result anim =
            call_battle_updateObjectAnim_801CB38(reg4, G(Struct2035280, obj), reg6);
        /* The original keeps its own r0 (0 on this path) across this call;
         * the wrapper does not set r0, so anim.r0 is not that value. */
        anim_result = gfx_arg;
        reg4 = anim.r4;
        obj = anim.r5;
        reg6 = anim.r6;
    }
    ST8(obj + 0x15, anim_result);

    /* Finish with the power-attack press tracking; its registers are the result. */
    call_battle_ai_tickPwrAtkPresses_801CC94_result tick =
        call_battle_ai_tickPwrAtkPresses_801CC94(obj);
    return (ObjectAnimRegs){ tick.r4, tick.r5, tick.r6, tick.r7 };
}

/* Thin adapter: registers in, typed function, registers out. */
Next battleObject_updateAnimAndState_801CADC(void) {
    ObjectAnimRegs out = battleObject_updateAnimAndState(R4, R5, R6, G(Toolkit, R10));
    R4 = out.reg4;
    R5 = out.reg5;
    R6 = out.reg6;
    R7 = out.reg7;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectAnim_801CB38 ── */
/* Object animation state-machine offsets */
#define OBJ_PREV_FRAME       0x0D
#define OBJ_FRAME            0x0E
#define OBJ_ANIM_STATE       0x10
#define OBJ_PREV_ANIM_STATE  0x11
#define OBJ_ANIM_COUNTER     0x13
#define OBJ_ANIM_LOCKED      0x14
#define OBJ_FLAG_16          0x16
#define OBJ_FLAG_17          0x17
#define OBJ_BUSY_FLAG        0x4C

/* VRAM and buffer addresses */
#define VRAM_OBJ_TILE        0x6017680u
#define VRAM_OBJ_TILE_ALT    0x6017780u
#define TILE_BANK_SIZE       0x100u
#define TILE_ROW_SIZE        0x80u
#define PATTERN_SIZE         0x20u

/* register form: calls battleObject_resolveEmotionPalette_801E6A8 outside this file, which has no typed C interface yet */
static void compute_advance_frame(u32 *state, u32 *frame) {
    GUEST_CALL(battleObject_resolveEmotionPalette_801E6A8);
    *state = R0;
    *frame = R1;
}

/* register form: calls battleObject_resolveEmotionPaletteAltEntry outside this file, which has no typed C interface yet */
static void compute_hold_frame(u32 *state, u32 *frame) {
    GUEST_CALL(battleObject_resolveEmotionPaletteAltEntry);
    *state = R0;
    *frame = R1;
}

/* register form: calls battle_shouldUseSimpleAnimMode_801D814 outside this file, which has no typed C interface yet */
static bool gfx_transfer_done(void) {
    GUEST_CALL(battle_shouldUseSimpleAnimMode_801D814);
    return R0 != 0;
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_gfx_transfer_sub_801CB38(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/*
 * Advance the sprite/animation state of a battle object pointed to by obj,
 * then queue the corresponding tile-bitmap and pattern transfers to VRAM.
 *
 * The state machine tracks: anim_state (which animation), frame (which cell),
 * and a countdown counter that gates frame changes.  When the counter's bit 1
 * is set, alternate prev/prev_frame fields are consulted.
 */
static void update_object_animation(u32 obj) {
    u32 state, frame;
    u32 counter_at_check = 0; /* mirrors r7: snapshot of counter used for frame selection */

    u8 counter = LD8(obj + OBJ_ANIM_COUNTER);

    if (counter == 0xFF) {
        /* Uninitialised: reset and seed a fresh animation sequence */
        ST8(obj + OBJ_ANIM_COUNTER, 0);
        compute_advance_frame(&state, &frame);
        ST8(obj + OBJ_ANIM_STATE, state);
        ST8(obj + OBJ_PREV_ANIM_STATE, state);
        ST8(obj + OBJ_FRAME, frame);
        ST8(obj + OBJ_PREV_FRAME, frame);
    } else if (LD8(obj + OBJ_BUSY_FLAG) != 0) {
        /* Busy flag active: hold current stored animation */
        state = LD8(obj + OBJ_BUSY_FLAG);
        frame = LD8(obj + OBJ_FRAME);
    } else {
        /* Normal update: pick next state from sub-state info */
        if (LD8(obj + OBJ_FLAG_17) == 0 || LD8(obj + OBJ_FLAG_16) != 0) {
            compute_hold_frame(&state, &frame);
        } else {
            compute_advance_frame(&state, &frame);
        }

        if (LD8(obj + OBJ_ANIM_LOCKED) != 0) {
            ST8(obj + OBJ_ANIM_STATE, state);
        } else {
            u8 prev_state = LD8(obj + OBJ_ANIM_STATE);
            if (state != prev_state) {
                ST8(obj + OBJ_PREV_ANIM_STATE, prev_state);
                ST8(obj + OBJ_PREV_FRAME, LD8(obj + OBJ_FRAME));
                ST8(obj + OBJ_ANIM_STATE, state);
                ST8(obj + OBJ_FRAME, frame);
                ST8(obj + OBJ_ANIM_COUNTER, 0xC);
            } else if (frame != LD8(obj + OBJ_FRAME)) {
                ST8(obj + OBJ_PREV_FRAME, LD8(obj + OBJ_FRAME));
                ST8(obj + OBJ_FRAME, frame);
            }
        }
    }

    /* Countdown and alternate-state selection (skipped for terminal states 3,5+) */
    if ((s32)state < 5 && state != 3) {
        counter = LD8(obj + OBJ_ANIM_COUNTER);
        counter_at_check = counter;
        if (counter != 0) {
            ST8(obj + OBJ_ANIM_COUNTER, counter - 1);
            if (counter & 2) {
                state = LD8(obj + OBJ_PREV_ANIM_STATE);
            }
        }
    }

    /* Transfer state tile-sheet to VRAM at 0x6017680 */
    u32 tile_src = off_801CD08[state];
    queue_gfx_transfer_sub_801CB38(tile_src, VRAM_OBJ_TILE, TILE_BANK_SIZE);

    /* Transfer cell-pattern tile to VRAM at 0x6017780 */
    if (gfx_transfer_done()) {
        u32 cell = LD8(obj + OBJ_FRAME);
        if (counter_at_check & 2) {
            cell = LD8(obj + OBJ_PREV_FRAME);
        }
        u32 src = A_blankBattleObjectGFXTransferChunks + (0xA - cell) * TILE_ROW_SIZE;
        queue_gfx_transfer_sub_801CB38(src, VRAM_OBJ_TILE_ALT, TILE_ROW_SIZE);
    } else {
        queue_gfx_transfer_sub_801CB38(A_dword_872D914, VRAM_OBJ_TILE_ALT, TILE_ROW_SIZE);
    }

    /* Transfer character/pattern row to SRAM work buffer (0x30016D0) */
    u32 pattern_src = A_battleObjectAnimPalettes_872F114 + (state << 5);
    if (LD8(obj + OBJ_ANIM_STATE) == 3) {
        u8 c = LD8(obj + OBJ_ANIM_COUNTER);
        if (c != 0) {
            ST8(obj + OBJ_ANIM_COUNTER, c - 1);
            if (c & 2) {
                pattern_src = A_byte_801CD80;
            }
        }
    }
    queue_gfx_transfer_sub_801CB38(pattern_src, A_byte_30016D0, PATTERN_SIZE);
}

/* battle_updateObjectAnim_801CB38(obj: r5) -- updates animation state and queues GFX transfers */
Next battle_updateObjectAnim_801CB38(void) {
    u32 saved_r0 = R0;
    update_object_animation(R5);
    R0 = saved_r0;
    RETURN_TO_CALLER();
}

/* ── battleObject_loadBeastOutFormGfx_801CC34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battleObject_loadBeastOutFormGfx_801CC34;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battleObject_loadBeastOutFormGfx_801CC34 call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battleObject_loadBeastOutFormGfx_801CC34){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0; Rec_load_beast_outform_gfx_new_r5 *r5; u32 r6; } call_battleObject_resolveEmotionPalette_801E6A8_result;
/* register form: generated wrapper: battleObject_resolveEmotionPalette_801E6A8 has no typed C interface yet */
static inline call_battleObject_resolveEmotionPalette_801E6A8_result call_battleObject_resolveEmotionPalette_801E6A8(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_resolveEmotionPalette_801E6A8);
    return (call_battleObject_resolveEmotionPalette_801E6A8_result){ R0, G(Rec_load_beast_outform_gfx_new_r5, R5), R6 };
}

/* Load a Beast Out Form's tile and emotion-palette GFX into the DMA queue.
 * object_id indexes a u8 palette-table at byte_801CDDC; r5 points at the
 * object struct (fields: 0x10 anim-refresh flag, 0x15 current form, 0x17 emotion-pending).
 * The original saves the object_id on the stack and restores it via pop, so
 * the return value is always the input object_id unchanged. */
static u32 load_beast_outform_gfx(u32 object_id, u32 r4, Rec_load_beast_outform_gfx_r5 *r5, u32 r6) {
    /* Look up palette index from the per-object table (byte_801CDDC) */
    u32 palette_idx = byte_801CDDC[(object_id - 1)];

    /* Queue tile and palette GFX only if the form index differs from object_id */
    u32 current_form = r5->unk_15;
    if (object_id != current_form) {
        u32 tile_src = A_beastOutFormTiles_872D094 + palette_idx * 0x100;
        /* 0x100 bytes of tile data -> VRAM 0x6017680 */
        (void)call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(tile_src, 0x6017680, 0x100);
        /* 0x80 bytes of sprite palette -> VRAM just past the tile block */
        (void)call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(A_byte_872D014, 0x6017780, 0x80);
        /* Mark the object's GFX as needing a refresh */
        r5->unk_10 = 0xFF;
    }

    /* Resolve the emotion palette (updates r5, r6 in place) */
    call_battleObject_resolveEmotionPalette_801E6A8_result emo =
        call_battleObject_resolveEmotionPalette_801E6A8(r4, (uintptr_t)r5, r6);
    Rec_load_beast_outform_gfx_new_r5 *new_r5 = emo.r5;
    u32 emotion_state = emo.r0;

    /* If the emotion-pending flag is set and the state is 3, select sub-palette 1 */
    u32 anim_sub = 0;
    if (new_r5->unk_17 == 0xFF && emotion_state == 3)
        anim_sub = 1;

    /* Old flag is read (discarded) then replaced – mirrors the ldrb / strb pair */
    u32 old_flag = new_r5->unk_10;
    (void)old_flag;
    new_r5->unk_10 = anim_sub;

    /* Queue the emotion palette GFX: 0x20 bytes at beastOutEmotionPaletteGfx_872D694 + idx*0x40 + sub*0x20 */
    u32 pal_src = A_beastOutEmotionPaletteGfx_872D694 + palette_idx * 0x40 + anim_sub * 0x20;
    (void)call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(pal_src, A_byte_30016D0, 0x20);

    /* Return the original object_id (the pop {r0,…} restored it from the stack) */
    return object_id;
}

/* battleObject_loadBeastOutFormGfx_801CC34:
 *   in: r0 r4 r5 r6 r10   out: r0 r4 r5 r6 r7 */
Next battleObject_loadBeastOutFormGfx_801CC34(void) {
    R0 = load_beast_outform_gfx(R0, R4, G(Rec_load_beast_outform_gfx_r5, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_ai_tickPwrAtkPresses_801CC94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PlayerLookupResult find_player_object(void);
/* generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC calls its typed function find_player_object directly (C values, no guest registers) */
static inline BattleObject *call_battle_preUpdateAndGetPlayerObject_80103EC(void) {
    return find_player_object().object;
}

u32 count_active_navi_bonuses(BattleObject *r5_in);
/* generated wrapper: countActiveNaviBonuses_800FE52 calls its typed function count_active_navi_bonuses directly (C values, no guest registers) */
static inline u32 call_countActiveNaviBonuses_800FE52(BattleObject *r5_in) {
    return count_active_navi_bonuses(r5_in);
}

u32 advance_secondary_rng(void);
/* generated wrapper: GetPositiveSignedRNGSecondary calls its typed function advance_secondary_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNGSecondary(void) {
    return advance_secondary_rng();
}

typedef struct { u32 r3, r4, r5, r6, r7; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_battle_ai_tickPwrAtkPresses_801CC94;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_ai_tickPwrAtkPresses_801CC94 call_QueueEightWordAlignedGFXTransfer_battle_ai_tickPwrAtkPresses_801CC94(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_ai_tickPwrAtkPresses_801CC94){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PWRATK_PRESS_FRAMES   0x0C   /* frames per press */
#define PWRATK_CHECK_INTERVAL 0x14   /* frames between "start pressing?" checks */

/* Battle AI: simulate the 1-2 button presses of a power attack.
 * While idle, every PWRATK_CHECK_INTERVAL frames decide whether to start pressing
 * (always when charge allowed, or when the player has navi bonuses), choosing
 * 1 or 2 presses at random. While pressing, count down each press and flash
 * a palette slot via a blank GFX transfer.
 * Returns the value r5 must hold afterwards (the object, or what the transfer left). */
static u32 tick_pwr_atk_presses(Rec_tick_pwr_atk_presses_obj *obj) {
    u8 pressesLeft = obj->unk_1D;

    if (pressesLeft == 0) {
        u32 timer = (u16)((u32)obj->unk_38 - 1);
        if (timer == 0) {
            bool startPressing;
            if (obj->unk_15 != 0) {
                startPressing = (obj->unk_17 == 0xFF)
                    && call_countActiveNaviBonuses_800FE52(
                           call_battle_preUpdateAndGetPlayerObject_80103EC()) != 0;
            } else if (obj->unk_1E != 0) {
                startPressing = true;
            } else {
                startPressing = call_countActiveNaviBonuses_800FE52(
                                    call_battle_preUpdateAndGetPlayerObject_80103EC()) != 0;
            }
            if (startPressing) {
                u32 rng = call_GetPositiveSignedRNGSecondary();
                obj->unk_1D = (rng & 1) + 1;
                obj->unk_0F = PWRATK_PRESS_FRAMES;
            }
            timer = PWRATK_CHECK_INTERVAL;
        }
        obj->unk_38 = timer;
        return (u32)(uintptr_t)obj;
    }

    /* Currently pressing: count down this press */
    u8 pressTimer = obj->unk_0F;
    obj->unk_0F = pressTimer - 1;
    if ((pressTimer - 1) == 0) {
        obj->unk_1D = pressesLeft - 1;
        obj->unk_0F = PWRATK_PRESS_FRAMES;
    }
    if (pressTimer & 2)
        return call_QueueEightWordAlignedGFXTransfer_battle_ai_tickPwrAtkPresses_801CC94(A_byte_801CDA4, A_byte_30016D0, 0x20).r5;
    return (u32)(uintptr_t)obj;
}

/* battle_ai_tickPwrAtkPresses_801CC94(r5 = battle object) */
Next battle_ai_tickPwrAtkPresses_801CC94(void) {
    R5 = tick_pwr_atk_presses(G(Rec_tick_pwr_atk_presses_obj, R5));
    RETURN_TO_CALLER();
}

/* ── palette_QueueObjectPalettePair_801CDEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 QueueResult, Scratch4, Scratch5, Scratch6, Scratch7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_palette_QueueObjectPalettePair_801CDEC;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_palette_QueueObjectPalettePair_801CDEC call_sprite_queueOamEntryThunk_802FE28_palette_QueueObjectPalettePair_801CDEC(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_palette_QueueObjectPalettePair_801CDEC){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object contact states whose palette transfers are skipped. */
static const u8 PALETTE_SKIP_CONTACT_STATE_A = 5;
static const u8 PALETTE_SKIP_CONTACT_STATE_B = 6;

/* Packed attribute words and attribute2 values for the two palette transfers. */
static const u32 PALETTE_PAIR_ATTR01_A = 0x80004012;
static const u32 PALETTE_PAIR_ATTR01_B = 0x40200012;
static const u32 PALETTE_PAIR_ATTR2_A = 0xCBB4;
static const u32 PALETTE_PAIR_ATTR2_B = 0xCBBC;

/* Queue the two palette-update entries for an object, unless its contact state is 5 or 6.
 * The palette slot comes from the object's panel X, shifted into bits 16..23. */
static void queue_object_palette_pair(BattleObject *object) {
    u8 contactState = object->ContactState;
    if (contactState == PALETTE_SKIP_CONTACT_STATE_B || contactState == PALETTE_SKIP_CONTACT_STATE_A)
        return;

    u32 paletteSlot = object->PanelX << 16;
    call_sprite_queueOamEntryThunk_802FE28_palette_QueueObjectPalettePair_801CDEC(PALETTE_PAIR_ATTR01_A + paletteSlot, PALETTE_PAIR_ATTR2_A, 0, 0);
    call_sprite_queueOamEntryThunk_802FE28_palette_QueueObjectPalettePair_801CDEC(PALETTE_PAIR_ATTR01_B + paletteSlot, PALETTE_PAIR_ATTR2_B, 0, 0);
}

/* palette_QueueObjectPalettePair_801CDEC(r5 = object) -> nothing; r3..r7 are left by the last call. */
Next palette_QueueObjectPalettePair_801CDEC(void) {
    queue_object_palette_pair(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── stateMachine_stepDispatch_801CE28 ── */
/* stateMachine_stepDispatch_801CE28: 0801CE28-0801CE6C THUMB, bn6f asm00_2.s:29901 */

/* Calls the state handler at `target` the way `mov lr, pc; bx r1` does. The handler gets
 * r0 = state and r5 = byte_2036840 (its state block). The original pops r5 after the call,
 * so r5 is restored to its entry value. */
static void call_state_handler(u32 state, u32 target, u32 entry_r5) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = target;
    R5 = A_byte_2036840;
    GUEST_CALL_ADDR(target);
    R5 = entry_r5;
}

/* Advances the step counter at byte_2036847, then runs the handler for the state byte at
 * byte_2036840. The counter holds at 5 while the state is 4 and byte_2036848 is 2 or 4
 * (the original then skips the store). */
static void step_state_and_run_handler(u32 entry_r5) {
    u32 state = byte_2036840.unk_00;
    u32 next_count = (u32)byte_2036847 + 1;

    bool hold = false;
    if (next_count == 5 && state == 4) {
        u32 flag = byte_2036848;
        hold = (flag == 2 || flag == 4);
    }
    if (!hold)
        byte_2036847 = next_count;

    /* The original indexes the table by the raw state byte (no *4), so the port does too.
     * The unaligned load matches the original's ldr. */
    u32 handler = off_801CE5C[state / sizeof(*off_801CE5C)];
    call_state_handler(state, handler, entry_r5);
}

/* stateMachine_stepDispatch_801CE28: no arguments are used. Preserves r5 and returns to the caller. */
Next stateMachine_stepDispatch_801CE28(void) {
    step_state_and_run_handler(R5);
    RETURN_TO_CALLER();
}

/* ── screenFadeOutStepTick_801CE6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_screenFadeOutStepTick_801CE6C(u32 tag, u32 raw_x, u32 raw_y, u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

/* Fade-out tuning values. */
enum {
    FADE_SCROLL_START = 0xE0,   /* vertical position at step 0 */
    FADE_SCROLL_STEP = 0x20,    /* vertical position change per step */
    FADE_AFFINE_RAW_X = 0x40,   /* raw x passed to the affine setup */
    FADE_STEPS_TO_FINISH = 5,   /* step count at which the fade is complete */
    FADE_STATE_DONE = 4         /* work block state after the fade completes */
};

/* screenFadeOutStepTick_801CE6C: advance a screen fade-out by one step.
 * `fade` is the fade object: byte +7 is the step counter, byte +6 is a
 * parameter passed to the affine setup. The callee's register results are
 * left in the guest registers by the wrapper, so nothing is returned here. */
static void screen_fade_out_step_tick(Rec_screen_fade_out_step_tick_fade *fade) {
    u32 step = fade->unk_07;
    u32 scroll = FADE_SCROLL_START - step * FADE_SCROLL_STEP;  /* vertical position shrinks with each step */
    u32 param = fade->unk_06;

    call_sprite_setAffineTransform_802FE7A_screenFadeOutStepTick_801CE6C(0, FADE_AFFINE_RAW_X, scroll, param);

    /* Re-read the step counter: the call may have changed memory. */
    if (fade->unk_07 < FADE_STEPS_TO_FINISH)
        return;

    /* Fade finished: move to the done state and restart the step counter. */
    fade->unk_00 = FADE_STATE_DONE;
    fade->unk_07 = 0;
}

Next screenFadeOutStepTick_801CE6C(void) {
    screen_fade_out_step_tick(G(Rec_screen_fade_out_step_tick_fade, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_stepTextPrinter_801CE92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_chatbox_stepTextPrinter_801CE92(u32 tag, u32 raw_x, u32 raw_y, u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

/* Affine sprite sizes used for the cursor while the text printer runs. */
enum {
    CURSOR_SIZE_SMALL = 0x34,
    CURSOR_SIZE_MEDIUM = 0x38,
    CURSOR_SIZE_LARGE = 0x40,
};

/* Text printer states (chatbox byte +7). Each group of states selects one cursor size. */
enum {
    PRINTER_STATE_SMALL_A = 1,
    PRINTER_STATE_MEDIUM_A = 2,
    PRINTER_STATE_LARGE_A = 3,
    PRINTER_STATE_SMALL_B = 0x2F,
    PRINTER_STATE_MEDIUM_B = 0x2E,
    /* At or above this state the printer is finished. */
    PRINTER_STATE_FINISHED = 0x30,
};

/* Chatbox object state (chatbox byte +0) that means idle. */
enum {
    CHATBOX_STATE_IDLE = 8,
};

/* Raw x passed to the cursor's affine setup. */
#define CURSOR_AFFINE_RAW_X 0x40

/* Maps the text printer state (byte +7 of the chatbox) to the affine sprite size
 * it uses. Returns 0 when the state has no sprite. */
static u32 printer_sprite_size(u8 printer_state) {
    switch (printer_state) {
    case PRINTER_STATE_SMALL_A:
    case PRINTER_STATE_SMALL_B:
        return CURSOR_SIZE_SMALL;
    case PRINTER_STATE_MEDIUM_A:
    case PRINTER_STATE_MEDIUM_B:
        return CURSOR_SIZE_MEDIUM;
    case PRINTER_STATE_LARGE_A:
    case PRINTER_STATE_FINISHED:
        return CURSOR_SIZE_LARGE;
    default:
        return 0;
    }
}

/* One step of the chatbox text printer. Refreshes the cursor's affine sprite for
 * the current printer state; once the state reaches PRINTER_STATE_FINISHED or above,
 * the printer finishes and the chatbox returns to idle. */
static void chatbox_step_text_printer(Rec_chatbox_step_text_printer_chatbox *chatbox) {
    u32 sprite_size = printer_sprite_size(chatbox->unk_07);

    if (sprite_size != 0)
        call_sprite_setAffineTransform_802FE7A_chatbox_stepTextPrinter_801CE92(0, CURSOR_AFFINE_RAW_X, sprite_size, chatbox->unk_06);

    /* Re-read the state: the sprite call may have changed it. */
    if (chatbox->unk_07 >= PRINTER_STATE_FINISHED) {
        chatbox->unk_00 = CHATBOX_STATE_IDLE;
        chatbox->unk_07 = 0;
    }
}

/* Entry point. r4, r6 and r7 are left as the sprite call leaves them. */
Next chatbox_stepTextPrinter_801CE92(void) {
    chatbox_step_text_printer(G(Rec_chatbox_step_text_printer_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── flags_clearWordSlicesTaskStep_801CED2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_flags_clearWordSlicesTaskStep_801CED2(u32 tag, u32 raw_x, u32 raw_y, u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

typedef struct { u32 r1, r2, r3; bool c; } call_flags_clearFlagWordBit_802FE6A_result;
/* register form: generated wrapper: flags_clearFlagWordBit_802FE6A has no typed C interface yet */
static inline call_flags_clearFlagWordBit_802FE6A_result call_flags_clearFlagWordBit_802FE6A(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearFlagWordBit_802FE6A);
    return (call_flags_clearFlagWordBit_802FE6A_result){ R1, R2, R3, CARRY_FLAG() };
}

/* Clear one word-slice row of the task's affine transform, and once the row index
 * reaches 5, clear the matching flag word bit and mark the task as finished (0x0C).
 * The original's push/pop of lr is replaced by RETURN_TO_CALLER in the adapter. */
static void clear_word_slices_step(Rec_clear_word_slices_step_task *task) {
    u32 row = task->unk_07;
    u32 slot = task->unk_06;

    /* Affine transform at (0, 0x40) with destination offset 0x40 + row * 0x20. */
    call_sprite_setAffineTransform_802FE7A_flags_clearWordSlicesTaskStep_801CED2(0, 0x40, 0x40 + row * 0x20, slot);

    /* Re-read both bytes: the call above may have changed memory. */
    if (task->unk_07 >= 5) {
        call_flags_clearFlagWordBit_802FE6A(task->unk_06);
        task->unk_00 = 0x0C;
    }
}

/* flags_clearWordSlicesTaskStep_801CED2(r5 = task). No results; r4, r6, r7 are left as the callee leaves them. */
Next flags_clearWordSlicesTaskStep_801CED2(void) {
    clear_word_slices_step(G(Rec_clear_word_slices_step_task, R5));
    RETURN_TO_CALLER();
}

/* ── event_raiseFlag8000AndDispatch_801CEFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_event_raiseFlag8000AndDispatch_801CEFA(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_event_raiseFlag8000AndDispatch_801CEFA;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_event_raiseFlag8000AndDispatch_801CEFA call_dispatch_801DACC_event_raiseFlag8000AndDispatch_801CEFA(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_event_raiseFlag8000AndDispatch_801CEFA){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag 0x8000 (bit 15 of the 32-bit event flags word). */
#define EVENT_FLAG_8000 (1u << 15)

/* Clear the flag bit, then run the event dispatcher with the same bit.
 * Neither call's results are used here: the wrappers leave the callee's
 * registers in place, which is what the caller expects. */
static void raise_flag_8000_and_dispatch(void) {
    call_flags_clearBits_eStruct2035280_801BED6_event_raiseFlag8000AndDispatch_801CEFA(EVENT_FLAG_8000);
    call_dispatch_801DACC_event_raiseFlag8000AndDispatch_801CEFA(EVENT_FLAG_8000);
}

/* event_raiseFlag8000AndDispatch_801CEFA: no arguments of its own, and it
 * returns to the caller (LR) when done. */
Next event_raiseFlag8000AndDispatch_801CEFA(void) {
    raise_flag_8000_and_dispatch();
    RETURN_TO_CALLER();
}

/* ── state_dispatchHandler_801CF0E ── */
/* Handler table: entry i holds the Thumb address (low bit set) of the handler for state i. */

/* Returns the address of the handler for the current state byte, from the table. */
static u32 state_handler_address(void) {
    u8 state = byte_2036848;
    return off_801CF28[state];
}

/* register form: the handler expects r7 = state block base (A_byte_2036840) and r1 = the
 * table address, as the original sets them before bx. The dispatcher's own r7 is
 * preserved for its caller, so it is read here and restored after the call. */
static void call_state_handler_state_dispatchHandler_801CF0E(u32 handler_address) {
    u32 caller_r7 = R7;
    R7 = A_byte_2036840;
    R1 = A_off_801CF28;
    GUEST_CALL_ADDR(handler_address);
    R7 = caller_r7;
}

/* Calls the handler for the current state byte. */
static void dispatch_current_state(void) {
    call_state_handler_state_dispatchHandler_801CF0E(state_handler_address());
}

/* state_dispatchHandler_801CF0E: 0801CF0E-0801CF3C THUMB, bn6f asm00_2.s:30058
 * Calls the handler for the current state byte, then returns to the caller. */
Next state_dispatchHandler_801CF0E(void) {
    dispatch_current_state();
    RETURN_TO_CALLER();
}

/* ── dmaFillMapTiles_801CF3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sub_802FE28_result_sub_801CF3C;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sub_802FE28_result_sub_801CF3C call_sub_802FE28_sub_801CF3C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sub_802FE28_result_sub_801CF3C){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tile/BG-map DMA fill driver, parameter block at r7:
 *   r7+2: high byte of tile column     r7+3: low byte of tile column
 *   r7+4: high byte of BG-map column   r7+5: low byte of BG-map column
 *   r7+6: fill control byte (bits 31:25 of source address)
 *   r7+8: if 1, additionally queue one BG-map fill
 * Tile fill is split into 5 sub-fills (count += 8, addr += 0x20<<16 each). */

#define TILE_SRC_BASE     0x80004100u
#define TILE_FILL_FIRST   0xB370u
#define TILE_ROW_ADVANCE  (0x20u << 16)
#define TILE_FILL_STEP    8
#define TILE_FILL_ITERS   5
#define BGMAP_SRC_BASE    0x40000100u
/* 32-bit LDR from word_801CF9C (a .hword 0xB398 definition): reads 4 bytes
 * and yields 0xB570B398 because the preceding dword_801CF94 (0xB370)
 * supplies the upper halfword on little-endian GBA memory layout. */
#define BGMAP_FILL        0xB570B398u

/* Compose fill source address: base | (hi_byte << 16) | lo_byte | (control << 25) */
static u32 build_fill_src(u8 *r7, u32 base, u32 hi_off, u32 lo_off) {
    return base
         | ((u32)r7[hi_off] << 16)
         |  r7[lo_off]
         | ((u32)r7[6] << 25);
}

/* Run the five tile fills and optionally the BG-map fill.
 * Returns the final r1 (fill count) left at function exit. */
static u32 queue_map_fills(Rec_queue_map_fills_r7 *r7_addr) {
    Rec_queue_map_fills_r7 *r7 = r7_addr;
    u32 addr  = build_fill_src(G(u8, r7_addr), TILE_SRC_BASE, 2, 3);
    u32 count = TILE_FILL_FIRST;

    for (int i = 0; i < TILE_FILL_ITERS; i++) {
        call_sub_802FE28_sub_801CF3C(addr, count, 0, 0);
        addr  += TILE_ROW_ADVANCE;
        count += TILE_FILL_STEP;
    }

    if (r7->unk_08 != 1)
        return count;  /* 0xB398 after five +8 increments */

    /* Conditional BG-map fill */
    u32 bg_addr = build_fill_src(G(u8, r7_addr), BGMAP_SRC_BASE, 4, 5);
    call_sub_802FE28_sub_801CF3C(bg_addr, BGMAP_FILL, 0, 0);
    return BGMAP_FILL;  /* r1 = 0xB570B398, preserved across the call */
}

/* dmaFillMapTiles_801CF3C(r7 = parameter block) -> r1, r2 = 0, r3 = 0 */
Next dmaFillMapTiles_801CF3C(void) {
    R1 = queue_map_fills(G(Rec_queue_map_fills_r7, R7));
    R2 = 0;
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── sprite_queueObjectOamParts_801CF9E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_sub_801CF9E;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sub_801CF9E call_sprite_queueOamEntryThunk_802FE28_sub_801CF9E(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sub_801CF9E){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers the original restores on return: r4, r5, r6. */
typedef struct { u32 r4, r5, r6; } queue_regs;

/* Queues the sprite parts of the object at obj (the original's r7): a run of
 * parts stepping the position by 0x80000, then up to three extra parts chosen
 * by the bytes at +0xA, +0xB and +0xC. The queue thunk preserves r4-r7 and
 * r3, so r4-r6 come back as they went in. */
static queue_regs queue_object_sprites(Rec_queue_object_sprites_obj *obj, u32 entry_r4, u32 entry_r5, u32 entry_r6) {
    queue_regs out = { entry_r4, entry_r5, entry_r6 };
    u32 attr = (0x8100u + ((u32)obj->unk_02 << 16) + (u32)obj->unk_03)
             | ((u32)obj->unk_06 << 25);
    u32 tile = 0xB370u;
    u32 parts = obj->unk_09;
    u32 extra;

    /* Base run: one entry per part, stepping the position by 0x80000. */
    do {
        call_sprite_queueOamEntryThunk_802FE28_sub_801CF9E(attr, tile, 0, 6);
        attr += 0x00080000u;
        tile += 2;
    } while (--parts != 0);

    /* Extra part 1: placed from the count at +0xA (4 - n, in 0x80000 steps). */
    extra = obj->unk_0A;
    if (extra != 0) {
        attr = attr - 0x8100u - ((4u - extra) << 19) + 0x80004100u;
        call_sprite_queueOamEntryThunk_802FE28_sub_801CF9E(attr, 0xB380u, 0, 6);
        attr += 0x00200000u;

        /* Extra part 2: same placement rule, keyed by +0xB. */
        extra = obj->unk_0B;
        if (extra != 0) {
            attr -= (4u - extra) << 19;
            call_sprite_queueOamEntryThunk_802FE28_sub_801CF9E(attr, 0xB388u, 0, 6);
            attr += 0x00200000u;
        }

        /* Extra part 3: attribute bits 14-15 and bit 8 are replaced, keyed by +0xC. */
        if (obj->unk_0C != 0) {
            attr = (attr & ~0xC000C000u) | 0x40000100u;
            call_sprite_queueOamEntryThunk_802FE28_sub_801CF9E(attr, 0xB390u, 0, 6);
        }
    }
    return out;
}

/* sprite_queueObjectOamParts_801CF9E: inputs r7 lr; outputs r3 r4 r5 r6; r3 is left by the queue thunk
 * (always 6), r7 is unchanged, and the adapter restores r4-r6 to their entry values. */
Next sprite_queueObjectOamParts_801CF9E(void) {
    queue_regs regs = queue_object_sprites(G(Rec_queue_object_sprites_obj, R7), R4, R5, R6);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    RETURN_TO_CALLER();
}

/* ── eBgCounterDrawStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6; Rec_queue_map_fills_r7 *r7; } call_dmaFillMapTiles_801CF3C_result;
/* register form: generated wrapper: dmaFillMapTiles_801CF3C has no typed C interface yet */
static inline call_dmaFillMapTiles_801CF3C_result call_dmaFillMapTiles_801CF3C(Rec_queue_map_fills_r7 *r7) {
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(dmaFillMapTiles_801CF3C);
    return (call_dmaFillMapTiles_801CF3C_result){ R1, R2, R3, R4, R5, R6, G(Rec_queue_map_fills_r7, R7) };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_call_sub_3005EBA_result_eBgCounterDrawStep;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_eBgCounterDrawStep call_call_sub_3005EBA_eBgCounterDrawStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_eBgCounterDrawStep){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_eBgCounterDrawStep;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_eBgCounterDrawStep call_renderTextGfx_8045F8C_eBgCounterDrawStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_eBgCounterDrawStep){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r6, r7; bool z, n, c, v; } call_CopyBackgroundTiles_result_eBgCounterDrawStep;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_eBgCounterDrawStep call_CopyBackgroundTiles_eBgCounterDrawStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_eBgCounterDrawStep){ R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_eBgCounterBuildHexTileIds_result;
/* register form: generated wrapper: eBgCounterBuildHexTileIds has no typed C interface yet */
static inline call_eBgCounterBuildHexTileIds_result call_eBgCounterBuildHexTileIds(u32 r0, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(eBgCounterBuildHexTileIds);
    return (call_eBgCounterBuildHexTileIds_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; } call_countHexDigits_8000C5C_result;
/* register form: generated wrapper: countHexDigits_8000C5C has no typed C interface yet */
static inline call_countHexDigits_8000C5C_result call_countHexDigits_8000C5C_eBgCounterDrawStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(countHexDigits_8000C5C);
    return (call_countHexDigits_8000C5C_result){ R0 };
}

/* Left-align the significant hex digits in both rows of the tile map. */
static void align_counter_digits(Rec_align_counter_digits_addr *tiles, u32 digits) {
    if (digits == 4)
        return;

    for (u32 row = 0; row < 2; ++row) {
        Rec_align_counter_digits_addr *addr = G(Rec_align_counter_digits_addr, (u32)(uintptr_t)tiles + row * 8);
        u32 right = addr->unk_04;

        switch (digits) {
        case 3:
            addr->unk_00 = (addr->unk_00 >> 16) | (right << 16);
            addr->unk_04 = right >> 16;
            break;
        case 2:
            addr->unk_00 = right;
            addr->unk_04 = 0;
            break;
        default:
            addr->unk_00 = right >> 16;
            addr->unk_04 = 0;
            break;
        }
    }
}

/* register form: The tile builder pushes each 4x2 tile map onto the guest
 * stack. CopyBackgroundTiles consumes its guest address, and the final
 * pop returns the second map's four words in the argument registers.
 * The saved frame also preserves the caller's registers across drawing. */
static u32 draw_bg_counter_step(u32 counter) {
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, counter);
    ST32(SP + 16, LR);

    call_dmaFillMapTiles_801CF3C_result fill =
        call_dmaFillMapTiles_801CF3C(G(Rec_queue_map_fills_r7, counter));
    counter = (u32)(uintptr_t)fill.r7;

    u32 result;
    if (LD8(counter) >= 8) {
        /* Clear the counter area once when the display becomes inactive. */
        u32 cleared = LD8(counter + 0xE);
        if (cleared) {
            result = cleared;
            SET_FLAGS_CMP(cleared, 0);
        } else {
            ST8(counter + 0xE, 1);
            result = call_call_sub_3005EBA_eBgCounterDrawStep(9, 5, 3, 0, 12, 2).r0;
        }
    } else {
        /* Draw the separator between the two hexadecimal values. */
        SP -= 16;
        ST32(SP, fill.r4);
        ST32(SP + 4, fill.r5);
        ST32(SP + 8, fill.r6);
        ST32(SP + 12, counter);

        call_renderTextGfx_8045F8C_result_eBgCounterDrawStep text =
            call_renderTextGfx_8045F8C_eBgCounterDrawStep(A_TextScript86F0374, 2,
                                      A_byte_203C4E0, 0x06009360,
                                      2, 1, A_dword_86B7AE0, 0);
        call_CopyBackgroundTiles_eBgCounterDrawStep(14, 5, 3, A_byte_801D190, 2, 2);

        R4 = LD32(SP);
        R5 = LD32(SP + 4);
        R6 = LD32(SP + 8);
        R7 = LD32(SP + 12);
        SP += 16;

        /* Build the right-hand value first and remove leading blanks. */
        call_eBgCounterBuildHexTileIds_result right =
            call_eBgCounterBuildHexTileIds(LD16(counter + 0xC), R5,
                                           text.r8, text.r9,
                                           text.r11, text.r12);
        R7 = A_byte_2036840;
        u32 digits = call_countHexDigits_8000C5C_eBgCounterDrawStep(LD16(A_word_203684C)).r0;
        align_counter_digits(G(Rec_align_counter_digits_addr, SP), digits);

        /* The left-hand value occupies all four digit positions. */
        call_eBgCounterBuildHexTileIds(LD16(A_word_203684A), right.r5,
                                       right.r8, right.r9,
                                       right.r11, right.r12);

        call_CopyBackgroundTiles_eBgCounterDrawStep(9, 5, 3, SP, 4, 2);
        SP += 16;

        call_CopyBackgroundTiles_eBgCounterDrawStep(17, 5, 3, SP, 4, 2);
        result = LD32(SP);
        R1 = LD32(SP + 4);
        R2 = LD32(SP + 8);
        R3 = LD32(SP + 12);
        SP += 16;
    }

    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP += 20;
    return result;
}

Next eBgCounterDrawStep(void) {
    R0 = draw_bg_counter_step(R7);
    RETURN_TO_CALLER();
}

/* ── req_countdownDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_req_countdownDispatch;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_req_countdownDispatch call_flags_clearBits_eStruct2035280_801BED6_req_countdownDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_req_countdownDispatch){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_req_countdownDispatch;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_req_countdownDispatch call_dispatch_801DACC_req_countdownDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_req_countdownDispatch){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* req_countdownDispatch: 0801D1D8-0801D1F6 THUMB, bn6f asm00_2.s:31062.
 * Decrements the countdown byte at byte_2036857. When it reaches zero, it clears
 * the event bit (1 << 16) and dispatches with that bit set.
 * r0 is the decremented count while the countdown runs, otherwise dispatch's r0.
 * N/Z/C/V are the decrement's while the countdown runs, otherwise whatever
 * dispatch_801DACC leaves. */

#define COUNTDOWN_EVENT_BIT (1u << 16)

typedef struct {
    u32 r0;      /* value for r0 */
} CountdownStep;

/* register form: the decrement's flags must be set before the calls, so that
 * they remain while the countdown runs and the callee's flags replace them when
 * it dispatches */
static CountdownStep countdown_tick_and_dispatch(void) {
    CountdownStep step;
    u32 before = byte_2036857;
    u32 remaining = before - 1;
    byte_2036857 = remaining;
    SET_FLAGS_CMP(before, 1);
    if (remaining != 0) {
        step.r0 = remaining;
        return step;
    }
    /* Countdown finished: clear the event bit, then dispatch with it set. */
    call_flags_clearBits_eStruct2035280_801BED6_req_countdownDispatch(COUNTDOWN_EVENT_BIT);
    step.r0 = call_dispatch_801DACC_req_countdownDispatch(COUNTDOWN_EVENT_BIT).r0;
    return step;
}

Next req_countdownDispatch(void) {
    /* The original loads the countdown block pointer into r3 first. On the
     * still-running path r3 keeps this value; on the dispatch path the wrappers
     * overwrite it with the callee's end state. */
    R3 = A_unk_2036850;
    CountdownStep step = countdown_tick_and_dispatch();
    R0 = step.r0;
    RETURN_TO_CALLER();
}

/* ── sub_801D1F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_sub_801D1F6;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sub_801D1F6 call_sprite_queueOamEntryThunk_802FE28_sub_801D1F6(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sub_801D1F6){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* State block of the on-screen gauge (byte offsets from A_unk_2036850) */
#define GAUGE_X_sub_801D1F6           0x2   /* screen X of the first body tile */
#define GAUGE_Y_sub_801D1F6           0x3   /* screen Y */
#define GAUGE_BODY_TILES  0x9   /* number of 8px body sprites (at least 1) */
#define GAUGE_BAR1_UNITS  0xA   /* 0..4: visible 8px units of the first 32px bar, 0 = none */
#define GAUGE_BAR2_UNITS  0xB   /* same for the second bar */
#define GAUGE_HAS_CAP     0xC   /* nonzero: draw the end cap */

/* OAM attr0 | attr1 << 16 fields */
#define ATTR01_TALL             0x8000u       /* shape of a body sprite */
#define ATTR01_BAR_SHAPE_SIZE   0x80004000u   /* wide, size 2 (32x8) */
#define ATTR01_SHAPE_SIZE_MASK  0xC000C000u
#define ATTR01_CAP_SHAPE_SIZE   0x40000000u   /* square, size 1 (16x16) */
#define ATTR01_X(px)            ((u32)(px) << 16)

#define GAUGE_BODY_ATTR2  0xB394
#define GAUGE_BAR1_ATTR2  0xB3A4
#define GAUGE_BAR2_ATTR2  0xB3AC
#define GAUGE_CAP_ATTR2   0xB390

#define GAUGE_LAYER       0
#define GAUGE_LIST_POS    6

/* What the function leaves in r0, r1 and the condition flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;        /* a value whose N/Z are the final N/Z */
    u32 addLhs, addRhs; /* an addition whose C/V are the final C/V */
} GaugeDrawResult;

static GaugeDrawResult gauge_result(u32 r0, u32 r1, bool n, bool z, bool c, bool v) {
    GaugeDrawResult result;

    result.r0 = r0;
    result.r1 = r1;
    result.nzValue = z ? 0 : (n ? 0x80000000u : 1);
    if (v) {
        result.addLhs = c ? 0x80000000u : 0x40000000u;
        result.addRhs = result.addLhs;
    } else {
        result.addLhs = c ? 0xFFFFFFFFu : 0;
        result.addRhs = c ? 1 : 0;
    }
    return result;
}

/* Queue the gauge's sprites from left to right: body tiles, up to two
 * partially visible bars, then the end cap. */
static GaugeDrawResult draw_gauge(void) {
    u32 attr01 = ATTR01_TALL + ATTR01_X(unk_2036850.unk_02)
               + (u32)unk_2036850.unk_03;
    u32 attr2 = GAUGE_BODY_ATTR2;
    u32 tilesLeft = unk_2036850.unk_09;
    u32 units;

    do {
        call_sprite_queueOamEntryThunk_802FE28_sub_801D1F6(attr01, attr2, GAUGE_LAYER, GAUGE_LIST_POS);
        attr01 += ATTR01_X(8);
        attr2 += 2;
        tilesLeft--;
    } while (tilesLeft != 0);

    units = unk_2036850.unk_0A;
    if (units == 0)
        return gauge_result(attr01, units, false, true, true, false); /* flags of cmp 0, 0 */

    /* switch to the bar shape; the hidden part of a bar is shifted left, under what precedes it */
    attr01 = attr01 - ATTR01_TALL - ATTR01_X((4 - units) * 8) + ATTR01_BAR_SHAPE_SIZE;
    call_sprite_queueOamEntryThunk_802FE28_sub_801D1F6(attr01, GAUGE_BAR1_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
    attr01 += ATTR01_X(32);

    units = unk_2036850.unk_0B;
    if (units != 0) {
        attr01 -= ATTR01_X((4 - units) * 8);
        call_sprite_queueOamEntryThunk_802FE28_sub_801D1F6(attr01, GAUGE_BAR2_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
        attr01 += ATTR01_X(32);
    }

    units = unk_2036850.unk_0C;
    if (units == 0)
        return gauge_result(attr01, units, false, true, true, false); /* flags of cmp 0, 0 */

    attr01 = (attr01 & ~ATTR01_SHAPE_SIZE_MASK) | ATTR01_CAP_SHAPE_SIZE;
    call_sprite_queueOamEntryThunk_802FE28_result_sub_801D1F6 queued =
        call_sprite_queueOamEntryThunk_802FE28_sub_801D1F6(attr01, GAUGE_CAP_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
    return gauge_result(queued.r0, GAUGE_CAP_ATTR2, queued.n, queued.z, queued.c, queued.v);
}

/* sub_801D1F6() -> r0, r1, flags (r2/r3 are left by the sprite calls) */
Next sub_801D1F6(void) {
    GaugeDrawResult result = draw_gauge();
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.addLhs, result.addRhs); /* C and V */
    SET_FLAGS_NZ(result.nzValue);                /* then N and Z */
    RETURN_TO_CALLER();
}

/* ── sub_801D2A0 ── */
/*
 * sub_801D2A0: Proposed name: battle_skipFlaggedUpdate_801D2A0. Does nothing and returns at once. It acts as an
 * empty slot in the battle flagged update dispatch.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D2A0-0801D2A4 THUMB, bn6f asm00_2.s:31173). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801D2A0_typed) */
static Next L_sub_801D2A0(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0801D2A0:;
    /* 0801D2A0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801D2A2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801D2A0_typed(void) {
    u32 return_address = LR;
    run(L_sub_801D2A0);
    LR = return_address;
}

/*
 * sub_801D2A0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801D2A0(void) {
    sub_801D2A0_typed();
    return DONE;
}

/* ── copy_updateAnimatedStrip ── */
/*
 * copy_updateAnimatedStrip: Loads context via [caller_r5+0x48]; copies a 28x2 tile strip from byte_801D9B4 into
 * BG block 0 at (0,0x12), then uploads three tilemap chunks (0,0x280→0x200,0x500→0x400) bracketed by
 * sub_802E440/44A/454 calls. Increments a frame counter and every 32 frames redraws a 9x2 segment at y=0x12
 * using segment index (state-1)*10+1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D2A4-0801D344 THUMB, bn6f asm00_2.s:31183). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is copy_updateAnimatedStrip_typed) */
static Next L_copy_updateAnimatedStrip(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0801D2A4:;
    /* 0801D2A4: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0801D2A6: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0801D2A8: push {r5} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r5);
    }
    /* 0801D2AA: mov r0, #1 */
    r0 = 1;
    /* 0801D2AC: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801D2AE: mov r2, #0 */
    r2 = 0;
    /* 0801D2B0: ldr r3, off_801D340 // =byte_801D9B4 */
    r3 = A_byte_801D9B4;
    /* 0801D2B2: mov r4, #0x1c */
    r4 = 0x1C;
    /* 0801D2B4: mov r5, #2 */
    r5 = 2;
    /* 0801D2B6: bl CopyBackgroundTiles // (j: u32, i: u32, which_tile_block_32x32: u32, tile_ids: *const u16, j_size: u32, i_size: u32 ) -> () */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; SYNC_SNAP(R6, R7) LR = (u32)0x801D2BA | 1u; CALL_LEAF(CopyBackgroundTiles, 0x801D2BA); SYNC_CHECK(0x801D2BA, R6, R7); r2 = R2; r3 = R3; r4 = R4; lr = LR; RET_ASSERT(0x801D2BA); }
    /* 0801D2BA: pop {r5} */
    { u32 a = SP;
      r5 = LD32(a);
      SP = a + 4;
    }
    /* 0801D2BC: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2BE: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2C0: bl copy_readEntryHalfword28_802E066 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2C4 | 1u; CALL_LEAF(copy_readEntryHalfword28_802E066, 0x801D2C4); SYNC_CHECK(0x801D2C4, R2, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D2C4); }
    /* 0801D2C4: str r0, [sp] */
    ST32(SP, r0);
    /* 0801D2C6: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2C8: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2CA: bl bg_getParam0 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2CE | 1u; CALL_LEAF(bg_getParam0, 0x801D2CE); SYNC_CHECK(0x801D2CE, R2, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D2CE); }
    /* 0801D2CE: mov r1, #0 */
    r1 = 0;
    /* 0801D2D0: mov r2, #0 */
    r2 = 0;
    /* 0801D2D2: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2D4: bl battle_uploadChipNameTextGfx_801D344 */
    { R1 = r1; R2 = r2; R3 = r3; R5 = r5; SYNC_SNAP(R4, R6, R7) LR = (u32)0x801D2D8 | 1u; CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2D8); SYNC_CHECK(0x801D2D8, R4, R6, R7); r3 = R3; lr = LR; RET_ASSERT(0x801D2D8); }
    /* 0801D2D8: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2DA: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2DC: bl bg_getParam1 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2E0 | 1u; CALL_LEAF(bg_getParam1, 0x801D2E0); SYNC_CHECK(0x801D2E0, R2, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D2E0); }
    /* 0801D2E0: ldr r1, dword_801D330 // =0x280 */
    r1 = 0x280;
    /* 0801D2E2: ldr r2, dword_801D334 // =0x200 */
    r2 = 0x200;
    /* 0801D2E4: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2E6: bl battle_uploadChipNameTextGfx_801D344 */
    { R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D2EA | 1u; CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2EA); SYNC_CHECK(0x801D2EA, R4, R5, R6, R7); r3 = R3; lr = LR; RET_ASSERT(0x801D2EA); }
    /* 0801D2EA: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2EC: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2EE: bl battle_readRecordHalfword4_802E454 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2F2 | 1u; CALL_LEAF(battle_readRecordHalfword4_802E454, 0x801D2F2); SYNC_CHECK(0x801D2F2, R2, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D2F2); }
    /* 0801D2F2: ldr r1, dword_801D338 // =0x500 */
    r1 = 0x500;
    /* 0801D2F4: ldr r2, dword_801D33C // =0x400 */
    r2 = 0x400;
    /* 0801D2F6: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2F8: bl battle_uploadChipNameTextGfx_801D344 */
    { R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D2FC | 1u; CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2FC); SYNC_CHECK(0x801D2FC, R4, R5, R6, R7); r1 = R1; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x801D2FC); }
    /* 0801D2FC: ldrb r0, [r5,#0x1a] */
    r0 = LD8(r5 + 0x1A);
    /* 0801D2FE: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 0801D300: beq loc_801D32A */
    if (COND_EQ) goto L_0801D32A;
    /* 0801D302: ldrh r0, [r5,#0x30] */
    r0 = LD16(r5 + 0x30);
    /* 0801D304: add r0, #1 */
    r0 = ADDS(r0, 1);
    /* 0801D306: strh r0, [r5,#0x30] */
    ST16(r5 + 0x30, r0);
    /* 0801D308: mov r1, #0x20 */
    r1 = 0x20;
    /* 0801D30A: and r0, r1 */
    r0 = r0 & r1;
    nz = r0;
    /* 0801D30C: beq loc_801D32A */
    if (COND_EQ) goto L_0801D32A;
    /* 0801D30E: push {r5} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r5);
    }
    /* 0801D310: ldrb r0, [r5,#0x1a] */
    r0 = LD8(r5 + 0x1A);
    /* 0801D312: sub r0, #1 */
    r0 = r0 - 1;
    /* 0801D314: mov r1, #0xa */
    r1 = 0xA;
    /* 0801D316: mul r0, r1 */
    r0 = r0 * r1;
    /* 0801D318: add r0, #1 */
    r0 = r0 + 1;
    /* 0801D31A: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801D31C: mov r2, #0 */
    r2 = 0;
    /* 0801D31E: mov r3, #0 */
    r3 = 0;
    /* 0801D320: mov r4, #9 */
    r4 = 9;
    /* 0801D322: mov r5, #2 */
    r5 = 2;
    /* 0801D324: bl call_sub_3005EBA */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; SYNC_SNAP(R6, R7) LR = (u32)0x801D328 | 1u; CALL_LEAF(call_sub_3005EBA, 0x801D328); SYNC_CHECK(0x801D328, R6, R7); r1 = R1; r2 = R2; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x801D328); }
    /* 0801D328: pop {r5} */
    { u32 a = SP;
      r5 = LD32(a);
      SP = a + 4;
    }
L_0801D32A:;
    /* 0801D32A: add sp, sp, #4 */
    SP = SP + 4;
    /* 0801D32C: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
static u32 copy_updateAnimatedStrip_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_copy_updateAnimatedStrip);
    LR = return_address;
    return R0;
}

/*
 * copy_updateAnimatedStrip(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8
 * r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next copy_updateAnimatedStrip(void) {
    R0 = copy_updateAnimatedStrip_typed(R5);
    return DONE;
}

/* ── battle_uploadChipNameTextGfx_801D344 ── */
/*
 * battle_uploadChipNameTextGfx_801D344: Proposed name: battle_uploadChipNameTextGfx_801D344. Uploads a battle
 * chip's icon graphics (0x280 bytes) and renders its name text into VRAM, or uploads a blank icon and a fixed
 * text script when the chip id is 0x1FF.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D344-0801D3F8 THUMB, bn6f asm00_2.s:31265). Contract: inputs r0 r1 r2 r3 r10 lr; outputs r1 r2 r3 r5 r8
 * r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_uploadChipNameTextGfx_801D344_typed) */
static Next L_battle_uploadChipNameTextGfx_801D344(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0801D344: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0801D346: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 0801D348: lsl r0, r0, #0x17 */
    r0 = (r0 << 23);
    /* 0801D34A: lsr r0, r0, #0x17 */
    r0 = (r0 >> 23);
    /* 0801D34C: str r0, [sp] */
    ST32(SP, r0);
    /* 0801D34E: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0801D350: str r2, [sp,#8] */
    ST32(SP + 8, r2);
    /* 0801D352: str r3, [sp,#0xc] */
    ST32(SP + 0xC, r3);
    /* 0801D354: ldr r1, dword_801D3E4 // =0x1ff */
    r1 = 0x1FF;
    /* 0801D356: cmp r0, r1 */
    if (r0 != r1) goto L_0801D36C;
    /* 0801D358: bne loc_801D36C */
    /* 0801D35A: ldr r1, dword_801D3D0 // =0x600c940 */
    r1 = 0x600C940;
    /* 0801D35C: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 0801D35E: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D360: mov r3, #0xa */
    r3 = 0xA;
    /* 0801D362: bl sprite_queueZeroedGfxBlocks */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D366 | 1u; CALL_LEAF(sprite_queueZeroedGfxBlocks, 0x801D366); SYNC_CHECK(0x801D366, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x801D366); }
    /* 0801D366: ldr r0, off_801D3F4 // =TextScript86F0300 */
    r0 = A_TextScript86F0300;
    /* 0801D368: mov r1, #0x1c */
    r1 = 0x1C;
    /* 0801D36A: b loc_801D3A2 */
    goto L_0801D3A2;
L_0801D36C:;
    /* 0801D36C: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    { R0 = r0; SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x801D370 | 1u; CALL_LEAF(getChip8021DA8, 0x801D370); SYNC_CHECK(0x801D370, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D370); }
    /* 0801D370: ldrb r3, [r0,#7] */
    r3 = LD8(r0 + 7);
    /* 0801D372: cmp r3, #2 */
    if ((s32)r3 <= (s32)2) goto L_0801D378;
    /* 0801D374: ble loc_801D378 */
    /* 0801D376: mov r3, #0 */
    r3 = 0;
L_0801D378:;
    /* 0801D378: lsl r3, r3, #2 */
    r3 = (r3 << 2);
    /* 0801D37A: ldr r0, off_801D3BC // =off_801D3C0 */
    r0 = A_off_801D3C0;
    /* 0801D37C: ldr r0, [r0,r3] */
    r0 = LD32(r0 + r3);
    /* 0801D37E: ldr r1, off_801D3D4 // =off_801D3D8 */
    r1 = A_off_801D3D8;
    /* 0801D380: ldr r1, [r1,r3] */
    r1 = LD32(r1 + r3);
    /* 0801D382: ldr r2, [sp,#0xc] */
    r2 = LD32(SP + 0xC);
    /* 0801D384: cmp r2, r1 */
    if ((s32)r2 >= (s32)r1) goto L_0801D390;
    /* 0801D386: bge loc_801D390 */
    /* 0801D388: mov r1, #0x20 */
    r1 = 0x20;
    /* 0801D38A: mov r2, #0x14 */
    r2 = 0x14;
    /* 0801D38C: mul r1, r2 */
    r1 = r1 * r2;
    /* 0801D38E: add r0, r0, r1 */
    r0 = r0 + r1;
L_0801D390:;
    /* 0801D390: ldr r1, dword_801D3D0 // =0x600c940 */
    r1 = 0x600C940;
    /* 0801D392: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 0801D394: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D396: ldr r2, off_801D3CC // =0x280 */
    r2 = 0x280;
    /* 0801D398: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D39C | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D39C); SYNC_CHECK(0x801D39C, R4, R5, R6, R7); r3 = R3; lr = LR; RET_ASSERT(0x801D39C); }
    /* 0801D39C: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801D39E: bl chip_SelectNameTextTable_8027D10 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D3A2 | 1u; CALL_LEAF(chip_SelectNameTextTable_8027D10, 0x801D3A2); SYNC_CHECK(0x801D3A2, R2, R3, R4, R5, R6, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x801D3A2); }
L_0801D3A2:;
    /* 0801D3A2: ldr r2, off_801D3E8 // =unk_203A380 */
    r2 = A_unk_203A380;
    /* 0801D3A4: ldr r3, dword_801D3EC // =0x600d0c0 */
    r3 = 0x600D0C0;
    /* 0801D3A6: ldr r4, [sp,#8] */
    r4 = LD32(SP + 8);
    /* 0801D3A8: add r2, r2, r4 */
    r2 = r2 + r4;
    /* 0801D3AA: add r3, r3, r4 */
    r3 = r3 + r4;
    /* 0801D3AC: mov r4, #8 */
    r4 = 8;
    /* 0801D3AE: mov r5, #1 */
    r5 = 1;
    /* 0801D3B0: ldr r6, off_801D3F0 // =dword_86B7AE0 */
    r6 = A_dword_86B7AE0;
    /* 0801D3B2: mov r7, #0 */
    r7 = 0;
    /* 0801D3B4: bl renderTextGfx_8045F8C */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7;  LR = (u32)0x801D3B8 | 1u; CALL_LEAF(renderTextGfx_8045F8C, 0x801D3B8);  r1 = R1; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x801D3B8); }
    /* 0801D3B8: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 0801D3BA: pop {r4-r7,pc} */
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
 * r1, r2, r3, and LR is kept as GUEST_CALL keeps it
 */
static void battle_uploadChipNameTextGfx_801D344_typed(u32 a0, u32 a1, u32 a2, u32 a3) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    u32 return_address = LR;
    run(L_battle_uploadChipNameTextGfx_801D344);
    LR = return_address;
}

/*
 * battle_uploadChipNameTextGfx_801D344(r0 = a0, r1 = a1, r2 = a2, r3 = a3) -> nothing. The other results its
 * contract lists (r1 r2 r3 r5 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them.
 * The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_uploadChipNameTextGfx_801D344(void) {
    battle_uploadChipNameTextGfx_801D344_typed(R0, R1, R2, R3);
    return DONE;
}

/* ── sprite_queueZeroedGfxBlocks ── */
/*
 * sprite_queueZeroedGfxBlocks: Queues repeated 0x40-byte transfers of zeros from a static buffer, clearing
 * consecutive blocks of palette/GFX memory.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D3F8-0801D450 THUMB, bn6f asm00_2.s:31359). Contract: inputs r1 r3 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_queueZeroedGfxBlocks_typed) */
static Next L_sprite_queueZeroedGfxBlocks(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0801D3F8: push {r0-r4,lr} */
    { u32 a = SP - 24; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r4);
      ST32(a + 20, lr);
    }
    /* 0801D3FA: ldr r0, off_801D40C // =byte_801D410 */
    r0 = A_byte_801D410;
    /* 0801D3FC: mov r4, r3 */
    r4 = r3;
    /* 0801D3FE: mov r2, #0x40 */
    r2 = 0x40;
L_0801D400:;
    /* 0801D400: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; R4 = r4;  LR = (u32)0x801D404 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D404);  lr = LR; RET_ASSERT(0x801D404); }
    /* 0801D404: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D406: sub r4, #1 */
    { u32 a = r4, b = 1; r4 = a - b;
      if (a != b) goto L_0801D400; }
    /* 0801D408: bne loc_801D400 */
    /* 0801D40A: pop {r0-r4,pc} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r3 = LD32(a + 12);
      r4 = LD32(a + 16);
      u32 t = LD32(a + 20);
      SP = a + 24;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r3, and LR is kept as GUEST_CALL keeps it
 */
static void sprite_queueZeroedGfxBlocks_typed(u32 destination_address, u32 block_count) {
    R1 = destination_address;
    R3 = block_count;
    u32 return_address = LR;
    run(L_sprite_queueZeroedGfxBlocks);
    LR = return_address;
}

/*
 * sprite_queueZeroedGfxBlocks(r1 = destination_address, r3 = block_count) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next sprite_queueZeroedGfxBlocks(void) {
    sprite_queueZeroedGfxBlocks_typed(R1, R3);
    return DONE;
}

/* ── battle_advanceAnimCounters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct { u32 paused; u32 value; } call_battle_isPaused_result_battle_advanceAnimCounters;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battle_advanceAnimCounters call_battle_isPaused_battle_advanceAnimCounters(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battle_advanceAnimCounters){ result.paused, (u32)(uintptr_t)result.game_state };
}

u32 battle_time_stop_flag(void);
typedef struct { u32 result; u32 value; bool z; bool n; } call_battle_isTimeStop_result_battle_advanceAnimCounters;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_advanceAnimCounters call_battle_isTimeStop_battle_advanceAnimCounters(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_advanceAnimCounters){ result, 4, result == 0, (s32)result < 0 };
}

/* r0/r1 as the original leaves them, plus what its flags come from. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value;      /* value that N and Z reflect */
    bool compared;     /* true if a counter was compared with 6 (which sets C and V) */
    u32 compared_value;
} AnimCounterResult;

/* Advance the six-frame animation cycle every six active battle ticks. */
static AnimCounterResult advance_anim_counters(Rec_advance_anim_counters_battle *battle) {
    call_battle_isPaused_result_battle_advanceAnimCounters paused = call_battle_isPaused_battle_advanceAnimCounters();
    if (paused.paused != 0)
        return (AnimCounterResult){ paused.paused, paused.value, paused.paused, false, 0 };

    call_battle_isTimeStop_result_battle_advanceAnimCounters timeStop = call_battle_isTimeStop_battle_advanceAnimCounters();
    if (!timeStop.z) {
        u32 nz_value = timeStop.n ? 0x80000000u : 1u;
        return (AnimCounterResult){ timeStop.result, timeStop.value, nz_value, false, 0 };
    }

    u32 ticks = (u32)battle->unk_34 + 1;
    if (ticks < 6) {
        battle->unk_34 = ticks;
        return (AnimCounterResult){ ticks, timeStop.value, ticks - 6, true, ticks };
    }

    u32 next_frame = (u32)battle->unk_36 + 1;
    u32 frame = next_frame;
    if (frame >= 6)
        frame = 0;

    battle->unk_36 = frame;
    battle->unk_34 = 0;
    return (AnimCounterResult){ 0, frame, 0, true, next_frame };
}

/* register form: C and V must stay untouched on the paused and time-stop paths
 * and come from the last counter comparison otherwise, which needs a branch. */
Next battle_advanceAnimCounters(void) {
    AnimCounterResult result = advance_anim_counters(G(Rec_advance_anim_counters_battle, R5));
    R0 = result.r0;
    R1 = result.r1;
    if (result.compared)
        SET_FLAGS_CMP(result.compared_value, 6);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_drawPlayerSideSpriteSet ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_drawPlayerSideSpriteSet;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_drawPlayerSideSpriteSet call_QueueEightWordAlignedGFXTransfer_battle_drawPlayerSideSpriteSet(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_drawPlayerSideSpriteSet){ R3, R4, R5, R6, R7 };
}

EntrySlotAddr entry_slot_address(u32 index, u32 table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_draw_player_side_sprite_set_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_draw_player_side_sprite_set_entry, entry_slot_address(index, A_unk_2036120).sum);
}

typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_battle_drawPlayerSideSpriteSet;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_battle_drawPlayerSideSpriteSet call_sprite_queueOamEntryThunk_802FE28_battle_drawPlayerSideSpriteSet(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_battle_drawPlayerSideSpriteSet){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void draw_player_side_sprite_set(Rec_draw_player_side_sprite_set_spriteSet *spriteSet) {
    /* Alternate between the two tile frames. */
    u32 frame = spriteSet->unk_36 & 1u;
    call_QueueEightWordAlignedGFXTransfer_battle_drawPlayerSideSpriteSet(
        A_playerSideSpriteTiles + frame * 0x40, 0x06017900, 0x40);

    BattleState *battleState = eToolkit.BattleStatePtr;
    u32 playerSide = battleState->PlayerSide;
    Rec_draw_player_side_sprite_set_entry *entry = call_getEntryPtr_2036120_1D0_802E070(playerSide);
    u32 xOffset = (0x50u * (u32)entry->unk_3E) << 16;

    /* Both halves of the animation share the same vertical offsets. */
    u32 phase = spriteSet->unk_36;
    if (phase >= 3)
        phase -= 3;

    u32 yOffset = dword_801D510[phase];
    u32 center = 0x80044080u + yOffset + xOffset + (0x14u << 16);
    call_sprite_queueOamEntryThunk_802FE28_battle_drawPlayerSideSpriteSet(center, 0xC3C0, 3, 0);

    /* Draw the two ends, flipping the right one horizontally. */
    u32 left = 0x8090u + xOffset;
    u32 right = (left + (0x48u << 16)) | (1u << 28);
    call_sprite_queueOamEntryThunk_802FE28_battle_drawPlayerSideSpriteSet(left, 0xC3C8, 3, 0);
    call_sprite_queueOamEntryThunk_802FE28_battle_drawPlayerSideSpriteSet(right, 0xC3C8, 3, 0);
}

Next battle_drawPlayerSideSpriteSet(void) {
    draw_player_side_sprite_set(G(Rec_draw_player_side_sprite_set_spriteSet, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801D514 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_sub_801D514;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_sub_801D514 call_flags_clearBits_eStruct2035280_801BED6_sub_801D514(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_sub_801D514){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DA48_result_sub_801D514;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_sub_801D514 call_dispatch_801DA48_sub_801D514(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_sub_801D514){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_sub_801D514;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_801D514 call_dispatch_801DACC_sub_801D514(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_801D514){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Alternate the effect every 16 ticks and clear its flag when the timer expires. */
static u32 update_timed_effect(u32 object) {
    const u32 effectFlag = 0x100000;
    u32 previousTicks = LD16(object + 0x32);
    u32 ticks = previousTicks - 1;
    ST16(object + 0x32, ticks);

    /* register form: the flags are outputs that come from the decrement and bit
     * tests on the early return, but from the callees on the other paths. */
    SET_FLAGS_CMP(previousTicks, 1);

    if (ticks == 0) {
        call_flags_clearBits_eStruct2035280_801BED6_sub_801D514(effectFlag);
    } else {
        u32 phase = ticks & 0xF;
        SET_FLAGS_NZ(phase);
        if (phase) {
            /* register form: r1 is an output, and only r0 is returned. */
            R1 = phase;
            return ticks;
        }

        /* register form: Both dispatchers can leave r1 and the flags unchanged, and their
         * generated wrappers have no parameter for the incoming values. */
        R1 = 0x10;
        SET_FLAGS_NZ(ticks & 0x10);
        if (ticks & 0x10) {
            call_dispatch_801DA48_result_sub_801D514 shown = call_dispatch_801DA48_sub_801D514(effectFlag);
            return shown.r0;
        }
    }

    call_dispatch_801DACC_result_sub_801D514 hidden = call_dispatch_801DACC_sub_801D514(effectFlag);
    return hidden.r0;
}

Next sub_801D514(void) {
    R0 = update_timed_effect(R5);
    RETURN_TO_CALLER();
}

/* ── object_countdownDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_object_countdownDispatch;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_object_countdownDispatch call_flags_clearBits_eStruct2035280_801BED6_object_countdownDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_object_countdownDispatch){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_object_countdownDispatch;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_object_countdownDispatch call_dispatch_801DACC_object_countdownDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_object_countdownDispatch){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the SUB's flags must be set before the calls; setting them in the adapter would overwrite dispatch_801DACC's flags on the expiry path */
static void set_countdown_flags(u32 timer) {
    SET_FLAGS_CMP(timer, 1);
}

/* Clear and dispatch the countdown flag when the object's timer expires.
 * Returns the decremented timer while it is running, else dispatch_801DACC's r0. */
static u32 tick_object_countdown(Rec_tick_object_countdown_object *object) {
    const u32 countdown_flag = 1u << 21;
    u32 timer = object->unk_1B;
    u32 remaining = timer - 1;
    object->unk_1B = remaining;
    set_countdown_flags(timer);

    if (remaining != 0)
        return remaining;

    call_flags_clearBits_eStruct2035280_801BED6_object_countdownDispatch(countdown_flag);
    return call_dispatch_801DACC_object_countdownDispatch(countdown_flag).r0;
}

Next object_countdownDispatch(void) {
    R0 = tick_object_countdown(G(Rec_tick_object_countdown_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueFixedOamPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueFixedOamPair;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueFixedOamPair call_sprite_queueOamEntryThunk_802FE28_sprite_queueFixedOamPair(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueFixedOamPair){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue both fixed sprites on layer 0 at the front of the OAM list. */
static void queue_fixed_oam_pair(void) {
    call_sprite_queueOamEntryThunk_802FE28_sprite_queueFixedOamPair(0x406C0000, 0xD368, 0, 0);
    call_sprite_queueOamEntryThunk_802FE28_sprite_queueFixedOamPair(0x007C8000, 0xD36C, 0, 0);
}

Next sprite_queueFixedOamPair(void) {
    u32 saved[] = { R4, R5, R6, R7, LR };
    queue_fixed_oam_pair();
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    LR = saved[4];
    RETURN_TO_CALLER();
}

/* ── battle_queueCounterDigitGfx ── */
/*
 * battle_queueCounterDigitGfx: Queues VRAM tile graphics rendering a 3-digit BCD counter from the player's
 * battle entity into the battle UI tile area.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D590-0801D61A THUMB, bn6f asm00_2.s:31577). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_queueCounterDigitGfx_typed) */
static Next L_battle_queueCounterDigitGfx(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r6 = R6; r7 = R7; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0801D590:;
    /* 0801D590: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0801D592: mov r0, r10 */
    r0 = r10;
    /* 0801D594: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801D596: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801D598: bl getEntryPtr_2036120_1D0_802E070 */
    { R0 = r0; SYNC_SNAP(R2, R4, R6, R7, R10) LR = (u32)0x801D59C | 1u; CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x801D59C); SYNC_CHECK(0x801D59C, R2, R4, R6, R7, R10); r0 = R0; lr = LR; RET_ASSERT(0x801D59C); }
    /* 0801D59C: ldrh r1, [r0,#0x36] */
    r1 = LD16(r0 + 0x36);
    /* 0801D59E: cmp r1, #0 */
    if (r1 != 0) goto L_0801D5AC;
    /* 0801D5A0: bne loc_801D5AC */
    /* 0801D5A2: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0801D5A4: cmp r1, #0 */
    nz = SUBS(r1, 0);
    /* 0801D5A6: beq locret_801D618 */
    if (COND_EQ) goto L_0801D618;
    /* 0801D5A8: ldr r0, off_801D630 // =dword_86E960C */
    r0 = A_dword_86E960C;
    /* 0801D5AA: b loc_801D5BA */
    goto L_0801D5BA;
L_0801D5AC:;
    /* 0801D5AC: ldr r0, off_801D62C // =dword_86E958C */
    r0 = A_dword_86E958C;
    /* 0801D5AE: push {r1} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r1);
    }
    /* 0801D5B0: ldr r1, dword_801D638 // =0x6017680 */
    r1 = 0x6017680;
    /* 0801D5B2: mov r2, #0x80 */
    r2 = 0x80;
    /* 0801D5B4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5B8 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5B8); SYNC_CHECK(0x801D5B8, R4, R6, R7, R10); lr = LR; RET_ASSERT(0x801D5B8); }
    /* 0801D5B8: b loc_801D5CE */
    goto L_0801D5CE;
L_0801D5BA:;
    /* 0801D5BA: push {r1} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r1);
    }
    /* 0801D5BC: ldr r1, dword_801D638 // =0x6017680 */
    r1 = 0x6017680;
    /* 0801D5BE: mov r2, #0x60 */
    r2 = 0x60;
    /* 0801D5C0: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5C4 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5C4); SYNC_CHECK(0x801D5C4, R4, R6, R7, R10); lr = LR; RET_ASSERT(0x801D5C4); }
    /* 0801D5C4: ldr r0, off_801D650 // =textFontGlyphTiles_86A5D60 */
    r0 = A_textFontGlyphTiles_86A5D60;
    /* 0801D5C6: ldr r1, dword_801D63C // =0x60176e0 */
    r1 = 0x60176E0;
    /* 0801D5C8: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D5CA: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5CE | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5CE); SYNC_CHECK(0x801D5CE, R4, R6, R7, R10); lr = LR; RET_ASSERT(0x801D5CE); }
L_0801D5CE:;
    /* 0801D5CE: ldr r0, off_801D654 // =battleCounterDigitTileBase_86E966C */
    r0 = A_battleCounterDigitTileBase_86E966C;
    /* 0801D5D0: ldr r1, dword_801D640 // =0x6017700 */
    r1 = 0x6017700;
    /* 0801D5D2: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D5D4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5D8 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5D8); SYNC_CHECK(0x801D5D8, R4, R6, R7, R10); lr = LR; RET_ASSERT(0x801D5D8); }
    /* 0801D5D8: mov r4, #0 */
    r4 = 0;
    /* 0801D5DA: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0801D5DC: bl memory_bcdConvert */
    { R0 = r0; R4 = r4; SYNC_SNAP(R6, R7, R10) LR = (u32)0x801D5E0 | 1u; CALL_LEAF(memory_bcdConvert, 0x801D5E0); SYNC_CHECK(0x801D5E0, R6, R7, R10); r0 = R0; lr = LR; RET_ASSERT(0x801D5E0); }
    /* 0801D5E0: mov r7, #0xf */
    r7 = 0xF;
    /* 0801D5E2: and r7, r0 */
    r7 = r7 & r0;
    /* 0801D5E4: lsr r0, r0, #4 */
    r0 = (r0 >> 4);
    /* 0801D5E6: mov r6, #0xf */
    r6 = 0xF;
    /* 0801D5E8: and r6, r0 */
    r6 = r6 & r0;
    /* 0801D5EA: lsr r0, r0, #4 */
    r0 = (r0 >> 4);
    /* 0801D5EC: ldr r1, dword_801D644 // =0x6017720 */
    r1 = 0x6017720;
    /* 0801D5EE: cmp r0, #0 */
    if (r0 == 0) goto L_0801D5FA;
    /* 0801D5F0: beq loc_801D5FA */
    /* 0801D5F2: add r4, #1 */
    r4 = r4 + 1;
    /* 0801D5F4: bl battle_queueDigitTileGfx */
    { R0 = r0; R1 = r1; R4 = r4; R6 = r6; R7 = r7; SYNC_SNAP(R10) LR = (u32)0x801D5F8 | 1u; CALL_LEAF(battle_queueDigitTileGfx, 0x801D5F8); SYNC_CHECK(0x801D5F8, R10); lr = LR; RET_ASSERT(0x801D5F8); }
    /* 0801D5F8: add r1, #0x20 */
    r1 = r1 + 0x20;
L_0801D5FA:;
    /* 0801D5FA: mov r0, r6 */
    r0 = r6;
    /* 0801D5FC: bl battle_queueDigitTileGfx */
    { R0 = r0; R1 = r1; R6 = r6; R7 = r7; SYNC_SNAP(R4, R10) LR = (u32)0x801D600 | 1u; CALL_LEAF(battle_queueDigitTileGfx, 0x801D600); SYNC_CHECK(0x801D600, R4, R10); lr = LR; RET_ASSERT(0x801D600); }
    /* 0801D600: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 0801D602: mov r0, r7 */
    r0 = r7;
    /* 0801D604: bl battle_queueDigitTileGfx */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D608 | 1u; CALL_LEAF(battle_queueDigitTileGfx, 0x801D608); SYNC_CHECK(0x801D608, R4, R6, R7, R10); r0 = R0; r2 = R2; lr = LR; RET_ASSERT(0x801D608); }
    /* 0801D608: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 0801D60A: cmp r4, #0 */
    nz = SUBS(r4, 0);
    /* 0801D60C: bne locret_801D618 */
    if (COND_NE) goto L_0801D618;
    /* 0801D60E: ldr r0, off_801D650 // =textFontGlyphTiles_86A5D60 */
    r0 = A_textFontGlyphTiles_86A5D60;
    /* 0801D610: ldr r1, dword_801D64C // =0x6017760 */
    r1 = 0x6017760;
    /* 0801D612: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D614: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D618 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D618); SYNC_CHECK(0x801D618, R4, R6, R7, R10); lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x801D618); }
L_0801D618:;
    /* 0801D618: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_queueCounterDigitGfx_typed(void) {
    u32 return_address = LR;
    run(L_battle_queueCounterDigitGfx);
    LR = return_address;
    return R0;
}

/*
 * battle_queueCounterDigitGfx() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_queueCounterDigitGfx(void) {
    R0 = battle_queueCounterDigitGfx_typed();
    return DONE;
}

/* ── battle_queueDigitTileGfx ── */
/*
 * battle_queueDigitTileGfx: Queues a single 32-byte (one 8x8 4bpp tile) graphics copy from a ROM tile table
 * into VRAM, used to render one digit of the battle counter UI.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D61A-0801D65C THUMB, bn6f asm00_2.s:31649). Contract: inputs r0 r1 lr; outputs r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_queueDigitTileGfx_typed) */
static Next L_battle_queueDigitTileGfx(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0801D61A: push {r1,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r1);
      ST32(a + 4, lr);
    }
    /* 0801D61C: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D61E: mul r0, r2 */
    r0 = r0 * r2;
    /* 0801D620: ldr r3, off_801D634 // =battleCounterDigitTiles_86E968C */
    r3 = A_battleCounterDigitTiles_86E968C;
    /* 0801D622: add r0, r0, r3 */
    r0 = r0 + r3;
    /* 0801D624: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R2 = r2; SYNC_SNAP(R1) LR = (u32)0x801D628 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D628); SYNC_CHECK(0x801D628, R1); r3 = R3; lr = LR; RET_ASSERT(0x801D628); }
    /* 0801D628: pop {r1,pc} */
    { u32 a = SP;
      r1 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_queueDigitTileGfx_typed(u32 tile_index, u32 vram_destination_pointer) {
    R0 = tile_index;
    R1 = vram_destination_pointer;
    u32 return_address = LR;
    run(L_battle_queueDigitTileGfx);
    LR = return_address;
    return R0;
}

/*
 * battle_queueDigitTileGfx(r0 = tile_index, r1 = vram_destination_pointer) -> r0. The other results its
 * contract lists (r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_queueDigitTileGfx(void) {
    R0 = battle_queueDigitTileGfx_typed(R0, R1);
    return DONE;
}

/* ── battle_drawHandEmptySlotMarker ── */
/*
 * battle_drawHandEmptySlotMarker: Draws a fixed two-tile OAM marker at the object's projected screen position
 * when its battle hand slot is empty (0xFFFF) and the linked 0x2036120 record has either of two marker
 * halfwords set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D65C-0801D6D8 THUMB, bn6f asm00_2.s:31687). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawHandEmptySlotMarker_typed) */
static Next L_battle_drawHandEmptySlotMarker(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0801D65C:;
    /* 0801D65C: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0801D65E: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D660: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D662: bl getBattleHandAddr_8010018 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D666 | 1u; CALL_LEAF(getBattleHandAddr_8010018, 0x801D666); SYNC_CHECK(0x801D666, R2, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D666); }
    /* 0801D666: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 0801D668: add r1, #1 */
    r1 = r1 + 1;
    /* 0801D66A: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 0801D66C: ldrh r0, [r0,r1] */
    r0 = LD16(r0 + r1);
    /* 0801D66E: ldr r1, dword_801D6D4 // =0xffff */
    r1 = 0xFFFF;
    /* 0801D670: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 0801D672: bne locret_801D6C8 */
    if (COND_NE) goto L_0801D6C8;
    /* 0801D674: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D676: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D678: bl getEntryPtr_2036120_1D0_802E070 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D67C | 1u; CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x801D67C); SYNC_CHECK(0x801D67C, R2, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801D67C); }
    /* 0801D67C: ldrh r1, [r0,#0x36] */
    r1 = LD16(r0 + 0x36);
    /* 0801D67E: cmp r1, #0 */
    if (r1 != 0) goto L_0801D688;
    /* 0801D680: bne loc_801D688 */
    /* 0801D682: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0801D684: cmp r1, #0 */
    nz = SUBS(r1, 0);
    /* 0801D686: beq locret_801D6C8 */
    if (COND_EQ) goto L_0801D6C8;
L_0801D688:;
    /* 0801D688: ldr r1, [r5,#0x48] */
    r1 = LD32(r5 + 0x48);
    /* 0801D68A: mov r0, #0x34 */
    r0 = 0x34;
    /* 0801D68C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0801D68E: bl projectObjectToScreen_800362C */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D692 | 1u; CALL_LEAF(projectObjectToScreen_800362C, 0x801D692); SYNC_CHECK(0x801D692, R4, R5, R6, R7); r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x801D692); }
    /* 0801D692: cmp r2, #0 */
    nz = SUBS(r2, 0);
    /* 0801D694: beq locret_801D6C8 */
    if (COND_EQ) goto L_0801D6C8;
    /* 0801D696: bl battle_applyNaviStatsXYOffset */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D69A | 1u; CALL_LEAF(battle_applyNaviStatsXYOffset, 0x801D69A); SYNC_CHECK(0x801D69A, R4, R5, R6, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x801D69A); }
    /* 0801D69A: mov r2, #0xff */
    r2 = 0xFF;
    /* 0801D69C: add r2, r2, r2 */
    r2 = r2 + r2;
    /* 0801D69E: add r2, #1 */
    r2 = r2 + 1;
    /* 0801D6A0: and r0, r2 */
    r0 = r0 & r2;
    /* 0801D6A2: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 0801D6A4: mov r2, #0xff */
    r2 = 0xFF;
    /* 0801D6A6: and r1, r2 */
    r1 = r1 & r2;
    /* 0801D6A8: add r6, r0, r1 */
    r6 = r0 + r1;
    /* 0801D6AA: ldr r1, dword_801D6D0 // =0xc7b4 */
    r1 = 0xC7B4;
    /* 0801D6AC: ldr r0, dword_801D6CC // =0x40004000 */
    r0 = 0x40004000;
    /* 0801D6AE: add r0, r0, r6 */
    r0 = r0 + r6;
    /* 0801D6B0: mov r2, #2 */
    r2 = 2;
    /* 0801D6B2: mov r3, #0 */
    r3 = 0;
    /* 0801D6B4: push {r0,r1} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
    }
    /* 0801D6B6: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R6 = r6; SYNC_SNAP(R4, R5, R7) LR = (u32)0x801D6BA | 1u; CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801D6BA); SYNC_CHECK(0x801D6BA, R4, R5, R7); lr = LR; RET_ASSERT(0x801D6BA); }
    /* 0801D6BA: pop {r0,r1} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      SP = a + 8;
    }
    /* 0801D6BC: add r0, #9 */
    r0 = r0 + 9;
    /* 0801D6BE: add r1, #4 */
    r1 = r1 + 4;
    /* 0801D6C0: mov r2, #2 */
    r2 = 2;
    /* 0801D6C2: mov r3, #0 */
    r3 = 0;
    /* 0801D6C4: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D6C8 | 1u; CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801D6C8); SYNC_CHECK(0x801D6C8, R4, R5, R6, R7); r0 = R0; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x801D6C8); }
L_0801D6C8:;
    /* 0801D6C8: pop {r4-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_drawHandEmptySlotMarker_typed(u32 context_struct) {
    R5 = context_struct;
    u32 return_address = LR;
    run(L_battle_drawHandEmptySlotMarker);
    LR = return_address;
    return R0;
}

/*
 * battle_drawHandEmptySlotMarker(r5 = context_struct) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_drawHandEmptySlotMarker(void) {
    R0 = battle_drawHandEmptySlotMarker_typed(R5);
    return DONE;
}

/* ── battle_applyNaviStatsXYOffset ── */
/*
 * battle_applyNaviStatsXYOffset: Adjusts an (x,y) coordinate pair by a per-entry offset selected from a small
 * table using byte 0x16 of the battle NaviStats record.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D6D8-0801D71A THUMB, bn6f asm00_2.s:31753). Contract: inputs r0 r1 r5 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_applyNaviStatsXYOffset_typed) */
static Next L_battle_applyNaviStatsXYOffset(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
    /* 0801D6D8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801D6DA: push {r0,r1} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
    }
    /* 0801D6DC: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D6DE: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D6E0: mov r1, #0x29 */
    r1 = 0x29;
    /* 0801D6E2: bl GetBattleNaviStatsByte */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R3, R5) LR = (u32)0x801D6E6 | 1u; CALL_LEAF(GetBattleNaviStatsByte, 0x801D6E6); SYNC_CHECK(0x801D6E6, R2, R3, R5); r0 = R0; lr = LR; RET_ASSERT(0x801D6E6); }
    /* 0801D6E6: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 0801D6E8: ldr r3, off_801D6FC // =dword_801D700 */
    r3 = A_dword_801D700;
    /* 0801D6EA: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0801D6EC: pop {r0,r1} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      SP = a + 8;
    }
    /* 0801D6EE: mov r2, #0 */
    r2 = 0;
    /* 0801D6F0: ldrsb r2, [r3,r2] */
    r2 = LDS8(r3 + r2);
    /* 0801D6F2: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0801D6F4: mov r2, #1 */
    r2 = 1;
    /* 0801D6F6: ldrsb r2, [r3,r2] */
    r2 = LDS8(r3 + r2);
    /* 0801D6F8: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D6FA: pop {pc} */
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
 * r1, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_applyNaviStatsXYOffset_typed(u32 base_x, u32 base_y, u32 battle_side_struct) {
    R0 = base_x;
    R1 = base_y;
    R5 = battle_side_struct;
    u32 return_address = LR;
    run(L_battle_applyNaviStatsXYOffset);
    LR = return_address;
    return R0;
}

/*
 * battle_applyNaviStatsXYOffset(r0 = base_x, r1 = base_y, r5 = battle_side_struct) -> r0. The other results its
 * contract lists (r1) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_applyNaviStatsXYOffset(void) {
    R0 = battle_applyNaviStatsXYOffset_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_stepOpponentHpReadout_801D71A ── */
/* Fields of the HP readout object (r5). */
enum {
    HP_READOUT_SHOWN = 0x50,  /* u16: HP value currently displayed */
    HP_READOUT_COLOR = 0x52,  /* u8:  colour of the number */
    HP_READOUT_HOLD  = 0x54   /* u8:  frames left before the colour settles */
};

enum {
    HP_COLOR_NORMAL  = 0,
    HP_COLOR_RISING  = 1,
    HP_COLOR_FALLING = 2,     /* also used for low HP */
    HP_HOLD_FRAMES   = 15
};

typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagValue;             /* value that determines the N and Z flags */
    u32 compareLeft;           /* comparison that determines the C and V flags */
    u32 compareRight;
} HpReadoutResult;

/* Roll the displayed HP of the first living opponent toward its real HP, and
 * pick the colour of the number. r1-r3 are returned unchanged where unused. */
static HpReadoutResult update_opponent_hp_readout(Rec_update_opponent_hp_readout_readout *readout, Toolkit *toolkit,
                                                  u32 r1, u32 r2, u32 r3) {
    HpReadoutResult res;
    BattleState *battleState = toolkit->BattleStatePtr;
    BattleObject *opponent = G(BattleObject, LD32((uintptr_t)battleState + oBattleState_AliveOpponentActors));

    res.r1 = r1;
    res.r2 = r2;
    res.r3 = r3;

    if (opponent == 0) {
        res.r0 = oBattleState_AliveOpponentActors;
        res.flagValue = 0;
        res.compareLeft = 0;      /* C and V clear */
        res.compareRight = 1;
        return res;
    }

    u32 hp = opponent->HP;
    u32 shown = readout->unk_50;
    res.r1 = hp;
    res.r3 = shown;

    if (hp != shown) {
        u32 step, next;
        bool overshot;

        if (hp < shown) {
            readout->unk_52 = HP_COLOR_FALLING;
            step = ((s32)(shown - hp) >> 3) + 4;
            next = shown - step;
            overshot = (s32)next < (s32)hp;
        } else {
            readout->unk_52 = HP_COLOR_RISING;
            step = ((s32)(hp - shown) >> 3) + 4;
            next = shown + step;
            overshot = (s32)next > (s32)hp;
        }

        /* C and V come from the overshoot check, and are clear after clamping. */
        res.compareLeft = next;
        res.compareRight = hp;
        if (overshot) {
            next = hp;
            res.compareLeft = 0;
            res.compareRight = 1;
        }

        readout->unk_50 = next;
        readout->unk_54 = HP_HOLD_FRAMES;
        res.r0 = HP_HOLD_FRAMES;
        res.r2 = step;
        res.r3 = next;
        res.flagValue = HP_READOUT_HOLD;
        return res;
    }

    u32 hold = readout->unk_54;
    if (hold != 0) {
        /* Only count down; the colour settles on a later frame. */
        readout->unk_54 = hold - 1;
        res.r0 = hold - 1;
        res.flagValue = HP_READOUT_HOLD;
        res.compareLeft = hold;
        res.compareRight = 1;
        return res;
    }

    u32 lowHp = opponent->MaxHP >> 2;
    u32 color = hp <= lowHp ? HP_COLOR_FALLING : HP_COLOR_NORMAL;
    readout->unk_52 = color;

    res.r0 = color;
    res.r2 = lowHp;
    res.flagValue = HP_READOUT_COLOR;
    res.compareLeft = hp;
    res.compareRight = lowHp;
    return res;
}

/* battle_stepOpponentHpReadout_801D71A(r5 = HP readout object, r10 = toolkit) -> r0-r3, flags */
Next battle_stepOpponentHpReadout_801D71A(void) {
    HpReadoutResult res = update_opponent_hp_readout(G(Rec_update_opponent_hp_readout_readout, R5), G(Toolkit, R10), R1, R2, R3);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.compareLeft, res.compareRight);
    SET_FLAGS_NZ(res.flagValue);
    RETURN_TO_CALLER();
}

/* ── ui_drawNumericCounter_801D792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r7; } call_memory_bcdConvert_result_sub_801D792;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result_sub_801D792 call_memory_bcdConvert_sub_801D792(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result_sub_801D792){ R0, R3, R4, R7 };
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_sub_801D792(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_sub_801D792;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_801D792 call_CopyBackgroundTiles_sub_801D792(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_801D792){ R6, R7 };
}

typedef struct { u32 r3, r5; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_sub_801D792;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_801D792 call_QueueEightWordAlignedGFXTransfer_sub_801D792(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_801D792){ R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    COUNTER_VALUE_OFFSET = 0x50,    /* u16: number to display */
    COUNTER_GFX_OFFSET = 0x52,      /* u8: which 0x20-byte graphic to load */

    COUNTER_DIGITS = 4,
    COUNTER_DIGIT_TILE = 0xC1A0,    /* top tile of digit 0; each digit is a top/bottom pair */
    COUNTER_BLANK_DIGITS = 0xAAAA,  /* digit 0xA in every position */
    COUNTER_TILE_X = 0x19,
    COUNTER_TILE_Y = 0,
    COUNTER_TILE_BLOCK = 3
};

/* Draw the structure's number as 8x16 digits on the background and queue its graphic. */
/* register form: the digit tilemap is built in a guest stack buffer whose address is
 * passed to CopyBackgroundTiles */
static void draw_counter(u32 counter) {
    u32 digits, shift; u16 *tiles; u16 *bottom_row; u32 gfx_src;
    s32 column;

    SP -= 0x20;                     /* saved-register area + 0x10-byte tile buffer */
    tiles = G(u16, SP);
    bottom_row = G(u16, (u32)(uintptr_t)tiles + COUNTER_DIGITS * 2);

    /* BCD digits of the value, with every unused leading position set to blank */
    digits = call_memory_bcdConvert_sub_801D792(LD16(counter + COUNTER_VALUE_OFFSET)).r0;
    shift = (call_countHexDigits_8000C5C_sub_801D792(digits) << 2) & 0xFF;
    if (shift < 32)
        digits |= (u32)COUNTER_BLANK_DIGITS << shift;

    /* fill the 4x2 tilemap from the rightmost digit leftwards */
    for (column = COUNTER_DIGITS - 1; column >= 0; column--) {
        u32 tile = COUNTER_DIGIT_TILE + (digits & 0xF) * 2;
        ST16((u32)(uintptr_t)tiles + column * 2, tile);
        ST16((u32)(uintptr_t)bottom_row + column * 2, tile + 1);
        digits >>= 4;
    }

    SP -= 4;
    ST32(SP, counter);
    call_CopyBackgroundTiles_sub_801D792(COUNTER_TILE_X, COUNTER_TILE_Y, COUNTER_TILE_BLOCK,
                             tiles, COUNTER_DIGITS, 2);
    R5 = LD32(SP);                  /* the transfer routine runs with r5 = the structure again */
    SP += 4;

    gfx_src = (LD8(counter + COUNTER_GFX_OFFSET) << 5) + LD32(A_off_801D800);
    call_QueueEightWordAlignedGFXTransfer_sub_801D792(gfx_src, LD32(A_off_801D804), LD32(A_dword_801D808));

    SP += 0x20;
}

/* ui_drawNumericCounter_801D792(r5 = structure holding the counter) */
Next ui_drawNumericCounter_801D792(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    draw_counter(r5);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── battle_shouldUseSimpleAnimMode_801D814 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_shouldUseSimpleAnimMode_801D814(void) {
    return get_battle_mode();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { bool z, n; } call_TestBattleFlag_0x40_result;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result call_TestBattleFlag_0x40(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* Decide whether battle animations should use the simple mode.
 * Returns 1 for simple mode, 0 otherwise. */
static u32 battle_should_use_simple_anim_mode(void) {
    u32 mode = call_GetBattleMode_battle_shouldUseSimpleAnimMode_801D814();

    if (mode == 1)
        return 0;
    if (mode == 5)
        return 1;                                   /* mode 5 always uses simple mode */

    if (!call_TestEventFlagFromImmediate(1, 0x63))  /* EVENT_163 set: normal mode */
        return 0;
    if (!call_TestBattleFlag_0x40().z)                /* battle flag 0x40 set: normal mode */
        return 0;
    if (call_GetBattleEffects() & 0x200000)           /* this battle effect is active: normal mode */
        return 0;

    /* EVENT_E0 must be set for simple mode */
    if (call_TestEventFlagFromImmediate(0, 0xE0))
        return 0;
    return 1;
}

/* battle_shouldUseSimpleAnimMode_801D814() -> r0 (r4 is saved and restored by the original) */
Next battle_shouldUseSimpleAnimMode_801D814(void) {
    R0 = battle_should_use_simple_anim_mode();
    RETURN_TO_CALLER();
}

/* ── battle_sceneFrameSetup_801DA24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_battle_sceneFrameSetup_801DA24(u32 list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, list));
}

PlayerLookupResult find_player_object(void);
/* generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC calls its typed function find_player_object directly (C values, no guest registers) */
static inline u32 call_battle_preUpdateAndGetPlayerObject_80103EC_battle_sceneFrameSetup_801DA24(void) {
    return (u32)(uintptr_t)find_player_object().object;
}

/* Set the battle scene's display control bits, queue its GFX transfers, and
 * store the player object pointer in the battle struct for later frames. */
void battle_setupSceneFrame(Toolkit *toolkit) {
    RenderInfo *renderInfo = toolkit->RenderInfoPtr;
    renderInfo->DisplayControlBits = 0x1F09;

    call_QueueGFXTransfersInList_battle_sceneFrameSetup_801DA24(A_battleSceneGfxTransferList);

    u32 playerObject = call_battle_preUpdateAndGetPlayerObject_80103EC_battle_sceneFrameSetup_801DA24();
    ST32(A_eStruct2035280 + 0x48, playerObject);
}

/* battle_sceneFrameSetup_801DA24: inputs r10; outputs r3 r5 (left by the GFX queue call) */
Next battle_sceneFrameSetup_801DA24(void) {
    battle_setupSceneFrame(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── dispatch_801DA48 ── */
/* Size of the dispatcher's stack frame (r5-r7 and lr). */
#define DISPATCH_FRAME_SIZE 16

/* Size of one entry (a code address) in the routine table. */
#define ROUTINE_TABLE_ENTRY_SIZE 4

/* Run one routine from the table. Each routine expects eStruct2035280 in r5. */
/* register form: the routines take their context in r5 (with the table cursor and
 * remaining mask live in r6/r7), and the dispatcher must leave r5-r7 as it found them.
 * They also run below the dispatcher's stack frame: some leave stack addresses in
 * registers that are returned to the caller, so SP must match.
 * The routine address is read from the table here (no struct: routine address table). */
static void call_table_routine(u32 *entry, u32 remaining_mask) {
    u32 routine = LD32((u32)(uintptr_t)entry);
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    SP -= DISPATCH_FRAME_SIZE;
    R0 = routine;
    R5 = A_eStruct2035280;
    R6 = (u32)(uintptr_t)entry;
    R7 = remaining_mask;
    /* routines see the flags of the mask shift: C set, Z if no bits remain, N and V clear */
    SET_FLAGS_CMP(remaining_mask, 0);
    GUEST_CALL_ADDR(routine);
    SP += DISPATCH_FRAME_SIZE;

    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run every routine of off_801DA6C whose bit is set in the mask, from bit 0 upward. */
static void run_selected_routines(u32 mask) {
    const u32 *entry = off_801DA6C;

    while (mask != 0) {
        bool selected = mask & 1;
        mask >>= 1;
        if (selected)
            call_table_routine(&*entry, mask);
        entry += 1;
    }
}

/* dispatch_801DA48(r0 = routine bit mask) */
Next dispatch_801DA48(void) {
    run_selected_routines(R0);
    SET_FLAGS_ADD(0, 0);   /* the loop always ends with Z set, N, C and V clear */
    RETURN_TO_CALLER();
}

/* ── dispatch_801DACC ── */
typedef struct {
    u32 r0;             /* r0 left by the last handler, or the input mask if none ran */
    u32 overflow_seed;  /* SET_FLAGS_ADD operand that reproduces the final V flag */
} DispatchResult;

/* register form: the handlers take the HUD state in r5, and the dispatcher's
 * table cursor and remaining bits are live in r6/r7; r5-r7 are restored afterwards.
 * They are entered with the flags of the bit test: C set, Z/N from the remaining bits. */
static u32 call_update_handler_dispatch_801DACC(u32 handler, u32 table_entry, u32 remaining,
                                                bool overflow) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = handler;
    R5 = A_eStruct2035280;
    R6 = table_entry;
    R7 = remaining;
    if (overflow)
        SET_FLAGS_CMP(0x80000000, 1); /* C = 1, V = 1 */
    else
        SET_FLAGS_CMP(0, 0);          /* C = 1, V = 0 */
    SET_FLAGS_NZ(remaining);
    GUEST_CALL_ADDR(handler);

    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Run the update handler for every requested bit that is also enabled in
 * eStruct2035280's flags, lowest bit first (these redraw parts of the battle
 * and custom-screen graphics). */
static DispatchResult run_update_handlers(u32 requested, bool entry_overflow) {
    u32 pending = eStruct2035280.UnkFlags_44 & requested;
    DispatchResult result;

    result.r0 = requested;
    /* V is untouched when nothing is pending, and cleared otherwise.
     * 0x7FFFFFFF + 1 overflows without carry; 0 + 0 does neither. */
    result.overflow_seed = (pending == 0 && entry_overflow) ? 0x7FFFFFFF : 0;

    for (u32 entry = A_off_801DAF0; pending != 0; entry += 4) {
        bool wanted = (pending & 1) != 0;

        pending >>= 1;
        if (wanted) {
            /* only the first table entry still sees the caller's V; advancing the cursor clears it */
            bool overflow = entry == A_off_801DAF0 && entry_overflow;

            result.r0 = call_update_handler_dispatch_801DACC(LD32(entry), entry, pending, overflow);
        }
    }
    return result;
}

/* dispatch_801DACC(r0 = flags) */
Next dispatch_801DACC(void) {
    DispatchResult result = run_update_handlers(R0, OVERFLOW_FLAG());
    R0 = result.r0;
    SET_FLAGS_ADD(result.overflow_seed, result.overflow_seed & 1); /* C = 0, V */
    SET_FLAGS_NZ(0);                                               /* Z set, N clear */
    RETURN_TO_CALLER();
}

/* ── flags_clearBitMaskOne_801DB54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_flags_clearBitMaskOne_801DB54;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_flags_clearBitMaskOne_801DB54 call_flags_clearBits_20352C4_801BEC2_flags_clearBitMaskOne_801DB54(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_flags_clearBitMaskOne_801DB54){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* flags_clearBitMaskOne_801DB54: clear bit 0 of the flags word at 0x0801DB54.
 * Calls flags_clearBits_20352C4_801BEC2 with mask 1 (mov r0,#1; lsl #0 is a no-op).
 * The callee returns r1, r2 and the flags. r0 keeps the mask (1), since the callee
 * does not write r0. LR is left as the bl return address (0x0801DB5F), as in the original.
 * The original's push {lr} / pop {pc} pair is the RETURN_TO_CALLER() below. */

/* Typed core: run the clear with mask 1 and hand back the callee's results. */
static call_flags_clearBits_20352C4_801BEC2_result_flags_clearBitMaskOne_801DB54 clear_bit0_flags(void) {
    return call_flags_clearBits_20352C4_801BEC2_flags_clearBitMaskOne_801DB54(1);
}

/* flags_clearBitMaskOne_801DB54: no arguments. Outputs r0 r1 r2 lr. nz is clobbered, so no flags are set. */
Next flags_clearBitMaskOne_801DB54(void) {
    call_flags_clearBits_20352C4_801BEC2_result_flags_clearBitMaskOne_801DB54 result = clear_bit0_flags();
    R0 = 1;
    R1 = result.r1;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── battle_setUnkFlagBit0_eStruct2035280_801DB60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_battle_setUnkFlagBit0_eStruct2035280_801DB60;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_battle_setUnkFlagBit0_eStruct2035280_801DB60 call_flagSetBits_eStruct2035280_801BEB8_battle_setUnkFlagBit0_eStruct2035280_801DB60(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_battle_setUnkFlagBit0_eStruct2035280_801DB60){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Set bit 0 (mask 0x1) of the eStruct2035280 flag word by calling flagSetBits.
 * The callee's r1, r2 and flags are left in the registers by the wrapper call. */
static void set_unk_flag_bit0_eStruct2035280(void) {
    call_flagSetBits_eStruct2035280_801BEB8_battle_setUnkFlagBit0_eStruct2035280_801DB60(1u);
}

/* battle_setUnkFlagBit0_eStruct2035280_801DB60: lr -> r0 r1 r2 lr */
Next battle_setUnkFlagBit0_eStruct2035280_801DB60(void) {
    set_unk_flag_bit0_eStruct2035280();
    RETURN_TO_CALLER();
}

/* ── flags_clearBitMaskTwo_801DB6C ── */
/* Bit 1 (value 0x2) of the battle flag word at eStruct2035280+0x44. */
enum { FLAG_BIT1_MASK = 0x2 };

/* Results of flags_clearBits_20352C4_801BEC2: the mask it was given, and the two
 * values it leaves behind (their game meaning is not known yet). */
typedef struct {
    u32 mask_result;
    u32 result_word;
    u32 result_extra;
} FlagsClearResult_flags_clearBitMaskTwo_801DB6C;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline FlagsClearResult_flags_clearBitMaskTwo_801DB6C call_clear_flags_mask(u32 mask) {
    u32 outcome = clear_flag_bits(mask);
    FlagsClearResult_flags_clearBitMaskTwo_801DB6C result = { mask, A_eStruct2035280, outcome };
    return result;
}

/* Clear bit 1 in the battle flag word. The callee leaves the mask unchanged. */
static FlagsClearResult_flags_clearBitMaskTwo_801DB6C clear_battle_flag_bit1(void) {
    return call_clear_flags_mask(FLAG_BIT1_MASK);
}

/* flags_clearBitMaskTwo_801DB6C: clears bit 1, writes the callee's results back to
 * the registers, then returns to the caller (the original pops LR into PC). */
Next flags_clearBitMaskTwo_801DB6C(void) {
    FlagsClearResult_flags_clearBitMaskTwo_801DB6C result = clear_battle_flag_bit1();
    R0 = result.mask_result;
    R1 = result.result_word;
    R2 = result.result_extra;
    RETURN_TO_CALLER();
}

/* ── flags_setBitMaskTwo_801DB78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_sub_801DB78;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_sub_801DB78 call_flagSetBits_eStruct2035280_801BEB8_sub_801DB78(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_sub_801DB78){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* flags_setBitMaskTwo_801DB78: calls flagSetBits with r0 = 1 << 1 (= 2). The callee's results
 * (r1, r2, flags) stay in the guest registers, so nothing is written here. */
static void set_flag_bits_bit1(void) {
    call_flagSetBits_eStruct2035280_801BEB8_sub_801DB78(1u << 1);
}

/* flags_setBitMaskTwo_801DB78() -> (callee's r1, r2; lr restored by the return) */
Next flags_setBitMaskTwo_801DB78(void) {
    set_flag_bits_bit1();
    RETURN_TO_CALLER();
}

/* ── battleObject_registerCustomArm_801DB84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InvertResult battle_network_invert(u32 value, Toolkit *toolkit);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battleObject_registerCustomArm_801DB84(u32 value) {
    return battle_network_invert(value, &eToolkit).result;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_getBattleArmPositionMaybe_8018810_result_battleObject_registerCustomArm_801DB84;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result_battleObject_registerCustomArm_801DB84 call_getBattleArmPositionMaybe_8018810_battleObject_registerCustomArm_801DB84(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result_battleObject_registerCustomArm_801DB84){ R0, R1, R2, R3, R4, R5 };
}

/* battleObject_registerCustomArm_801DB84: 0801DB84-0801DBD4 THUMB, bn6f asm00_2.s:31640 */

#define ARM_SLOT_COUNT   6
#define ARM_SLOT_SIZE    8
#define ARM_SLOT_ACTIVE  0   /* u8: nonzero while the slot is in use */
#define ARM_SLOT_POS     1   /* u8: first result of getBattleArmPositionMaybe_8018810 */
#define ARM_SLOT_OFFSET  2   /* u8: -(second result) - 8 */
#define ARM_SLOT_INVERT  3   /* u8: result of battle_networkInvert */
#define ARM_SLOT_OBJECT  4   /* u32: battle object that owns the slot */

typedef struct {
    u32 r3;   /* value r3 holds when the original returns */
    u32 r4;   /* entry r4, restored by the original's pop */
} ArmRegisterResult;

static ArmRegisterResult register_custom_arm(BattleObject *battleObject, u32 entryR4) {
    ArmRegisterResult result;
    u32 invert;
    u32 index;
    Rec_dword_20352E0 *slot;
    call_getBattleArmPositionMaybe_8018810_result_battleObject_registerCustomArm_801DB84 arm;

    result.r4 = entryR4;
    invert = call_battle_networkInvert_battleObject_registerCustomArm_801DB84(battleObject->Alliance);

    /* Already registered: report where the search stopped (r3 counts down from 6). */
    for (index = 0; index < ARM_SLOT_COUNT; index++) {
        slot = &dword_20352E0[index];
        if (slot->unk_00_u8 != 0 &&
            slot->unk_04 == battleObject) {
            result.r3 = ARM_SLOT_COUNT - index;
            return result;
        }
    }

    /* Not registered: claim the first free slot. */
    for (index = 0; index < ARM_SLOT_COUNT; index++) {
        slot = &dword_20352E0[index];
        if (slot->unk_00_u8 == 0) {
            slot->unk_03 = invert;
            arm = call_getBattleArmPositionMaybe_8018810_battleObject_registerCustomArm_801DB84(
                battleObject->NameID, 3,
                battleObject->Alliance,
                battleObject->DirectionFlip);
            slot->unk_01 = arm.r0;
            slot->unk_02 = 0u - arm.r1 - 8u;
            slot->unk_04 = battleObject;
            slot->unk_00_u8 = 1;
            result.r3 = arm.r3;
            return result;
        }
    }

    /* Pool full: the search loop leaves r3 at zero. */
    result.r3 = 0;
    return result;
}

Next battleObject_registerCustomArm_801DB84(void) {
    ArmRegisterResult out = register_custom_arm(G(BattleObject, R5), R4);
    R3 = out.r3;
    R4 = out.r4;
    RETURN_TO_CALLER();
}

/* ── battleRefreshTrackedObjectArmPos_801DBD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R0, R1, R2, R3, R4, R5 };
}

/* battleRefreshTrackedObjectArmPos_801DBD4: 0801DBD4-0801DC06 THUMB, bn6f asm00_2.s:31691
 *
 * Looks up the object in the 6-slot arm-tracking table (8 bytes per slot:
 * u8 in_use at +0, u32 object at +4, arm bytes written at +1 and +2).
 * If found, recomputes the arm position for that slot. If not, leaves the slot table alone.
 */
#define ARM_TRACK_SLOT_COUNT 6
#define ARM_TRACK_SLOT_SIZE  8

typedef struct {
    u32 r1;       /* final r1 */
    u32 r2;       /* final r2 */
    u32 r3;       /* final r3 */
    u32 cmp_lhs;  /* operands of the last SUBS/CMP, which set the final C and V */
    u32 cmp_rhs;
} ArmRefreshResult;

static ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in) {
    ArmRefreshResult res;
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 slot;
    u8 flag = 0;
    bool found = false;

    /* Find the slot that tracks this object. Only slots in use are compared. */
    for (slot = 0; slot < ARM_TRACK_SLOT_COUNT; slot++) {
        flag = entry->unk_00_u8;
        if (flag != 0 && entry->unk_04 == object) {
            found = true;
            break;
        }
        entry += 1;
    }

    if (!found) {
        /* r1 passes through, r2 keeps the last slot's flag byte, r3 ends at 0.
         * The final SUBS r3, #1 computes 1 - 1. */
        res.r1 = r1_in;
        res.r2 = flag;
        res.r3 = 0;
        res.cmp_lhs = 1;
        res.cmp_rhs = 1;
        return res;
    }

    /* Ask the arm-position routine for this object's values. */
    {
        call_getBattleArmPositionMaybe_8018810_result pos =
            call_getBattleArmPositionMaybe_8018810(
                object->NameID,
                3,
                object->Alliance,
                object->DirectionFlip);

        /* Store the arm X byte and the negated, offset Y byte into the slot. */
        u32 negated = 0u - pos.r1;
        u32 arm_y = negated - 8;
        entry->unk_01 = pos.r0;
        entry->unk_02 = arm_y;

        /* r2 and r3 are left as the callee set them. */
        res.r1 = arm_y;
        res.r2 = pos.r2;
        res.r3 = pos.r3;
        res.cmp_lhs = negated;   /* the final SUBS is negated - 8 */
        res.cmp_rhs = 8;
    }
    return res;
}

/* Thin adapter: r5 = object, r1 = passed-through value, outputs r1 r2 r3 and C/V. */
Next battleRefreshTrackedObjectArmPos_801DBD4(void) {
    ArmRefreshResult res = refresh_tracked_arm_pos(G(BattleObject, R5), R1);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── battleObject_setCustomGaugeBarAnimate_801DC06 ── */
/* Gauge-bar animation slot table at dword_20352E0: 6 slots of 8 bytes.
 * Slot layout: +0 u8 in-use flag, +1 u8 param A, +2 u8 param B, +4 u32 key. */
#define GAUGE_ANIM_TABLE        A_dword_20352E0
#define GAUGE_ANIM_SLOT_COUNT   6
#define GAUGE_ANIM_SLOT_SIZE    8
#define GAUGE_ANIM_OFF_IN_USE   0
#define GAUGE_ANIM_OFF_PARAM_A  1
#define GAUGE_ANIM_OFF_PARAM_B  2
#define GAUGE_ANIM_OFF_KEY      4


/* Find the slot in use for `key`. If found, store param A and (param B - 8)
 * into it. If not found, change nothing. */
GaugeAnimResult set_gauge_anim_for_key(u32 param_a, u32 param_b, u32 key) {
    GaugeAnimResult res;
    u8 in_use = 0;
    u32 i;

    for (i = 0; i < GAUGE_ANIM_SLOT_COUNT; i++) {
        Rec_dword_20352E0 *slot = G(Rec_dword_20352E0, GAUGE_ANIM_TABLE + i * GAUGE_ANIM_SLOT_SIZE);
        in_use = slot->unk_00_u8;
        if (in_use != 0 && (u32)(uintptr_t)slot->unk_04 == key) {
            slot->unk_01 = param_a;
            slot->unk_02 = param_b - 8;
            res.r1 = param_b - 8;
            res.r2 = in_use;
            res.r3 = GAUGE_ANIM_SLOT_COUNT - i;
            /* Last flag-setting op was SUBS r1, #8 */
            res.flags_a = param_b;
            res.flags_b = 8;
            return res;
        }
    }

    /* Not found: r1 is unchanged, r2 holds the last slot's flag, r3 ends at 0.
     * Last flag-setting op was SUBS r3, #1 (1 - 1). */
    res.r1 = param_b;
    res.r2 = in_use;
    res.r3 = 0;
    res.flags_a = 1;
    res.flags_b = 1;
    return res;
}

/* sub_801DC06(r0 = param A, r1 = param B, r5 = key) -> r1, r2, r3, C, V
 * r0 is clobbered and r4, r6, r7 are restored by the original's pop. */
Next battleObject_setCustomGaugeBarAnimate_801DC06(void) {
    GaugeAnimResult res = set_gauge_anim_for_key(R0, R1, R5);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}

/* ── releaseSlotByValue_801DC36 ── */
enum { SLOT_COUNT = 6 };

typedef struct {
    u32 status;
    u32 last_flag;
    u32 remaining;
} SlotReleaseResult;

/* Free the first occupied slot with a matching value. */
SlotReleaseResult release_slot_by_value(u32 value) {
    Rec_dword_20352E0 *slot = dword_20352E0;
    u32 remaining = SLOT_COUNT;
    u32 flag = 0;

    while (remaining != 0) {
        flag = slot->unk_00_u8;
        if (flag != 0 && slot->unk_04 == value) {
            /* Clear both words of the occupied slot. */
            slot->unk_00 = 0;
            slot->unk_04 = 0;
            return (SlotReleaseResult){
                .status = 0,
                .last_flag = flag,
                .remaining = remaining
            };
        }
        ++slot;
        --remaining;
    }

    return (SlotReleaseResult){
        .status = 1,
        .last_flag = flag,
        .remaining = 0
    };
}

Next releaseSlotByValue_801DC36(void) {
    SlotReleaseResult result = release_slot_by_value(R5);
    R0 = result.status;
    R2 = result.last_flag;
    R3 = result.remaining;
    RETURN_TO_CALLER();
}

/* ── battleClearFlagBit2 ── */
/* Values left in the guest result registers by the flag routine, as the adapter hands them back. */
typedef struct {
    u32 cleared_mask;   /* the value the flag routine leaves as its first result */
    u32 flag_out_1;     /* second result of the flag routine */
    u32 flag_out_2;     /* third result of the flag routine */
} FlagClearResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline FlagClearResult call_clear_flag_bits_raw(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (FlagClearResult){ mask, A_eStruct2035280, result };
}

#define BATTLE_FLAG_BIT2 (1u << 2)

/* Clear bit 2 of the battle flags and return what the flag routine left behind. */
static FlagClearResult clear_battle_flag_bit2(void) {
    return call_clear_flag_bits_raw(BATTLE_FLAG_BIT2);
}

/* battleClearFlagBit2() -> r0 = cleared mask; r1, r2 as left by the flag routine */
Next battleClearFlagBit2(void) {
    FlagClearResult result = clear_battle_flag_bit2();
    R0 = result.cleared_mask;
    R1 = result.flag_out_1;
    R2 = result.flag_out_2;
    RETURN_TO_CALLER();
}

/* ── battle_setFlag0x04_eStruct2035280_801DC6E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_battle_setFlag0x04_eStruct2035280_801DC6E;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_battle_setFlag0x04_eStruct2035280_801DC6E call_flagSetBits_eStruct2035280_801BEB8_battle_setFlag0x04_eStruct2035280_801DC6E(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_battle_setFlag0x04_eStruct2035280_801DC6E){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Sets flag bit 0x04 (bit 2) via flagSetBits_eStruct2035280_801BEB8.
 * The original sets r0 = 1 << 2 and calls the routine. The callee leaves
 * r1, r2 and the flags behind, so nothing is returned here. */
static void set_flag_bit_0x04(void) {
    const u32 flag_bit = 1u << 2;   /* 0x04 */
    call_flagSetBits_eStruct2035280_801BEB8_battle_setFlag0x04_eStruct2035280_801DC6E(flag_bit);
}

/* battle_setFlag0x04_eStruct2035280_801DC6E: 0801DC6E-0801DC7C THUMB
 *   inputs:  c lr
 *   outputs: r0 r1 r2 lr
 *   clobbers: nz c
 *   preserved: - */
Next battle_setFlag0x04_eStruct2035280_801DC6E(void) {
    set_flag_bit_0x04();
    RETURN_TO_CALLER();
}

/* ── battle_statusListClaimSlot_801DC7C ── */
/* ---------------------------------------------------------------------------
 * Object status list: four 0x14-byte slots at byte_203EB50.  A slot is free
 * when its kind byte is zero; a claimed slot caches a battle object's name
 * ID and HP (shown by the battle UI) together with the object pointer.
 * ------------------------------------------------------------------------- */
#define STATUS_LIST       A_byte_203EB50
#define STATUS_SLOTS      4
#define STATUS_SLOT_SIZE  0x14

/* fields of one 0x14-byte slot */
#define oStatus_Kind      0x0   /* u8:  0 = free, else a STATUS_KIND_* value */
#define oStatus_HP        0x2   /* u16: object's current HP */
#define oStatus_Param0    0x4   /* u8:  caller byte passed in r0 */
#define oStatus_Param1    0x5   /* u8:  caller byte passed in r1 */
#define oStatus_NameID    0x6   /* u16: object's name ID */
#define oStatus_Unk08     0x8   /* u8:  cleared when the slot is claimed */
#define oStatus_Unk09     0x9   /* u8:  cleared when the slot is claimed */
#define oStatus_Object    0xC   /* u32: owning battle object */
#define oStatus_Unk10     0x10  /* u32: 0x0B0B0B0B stamp written on claim */

#define STATUS_KIND_FREE    0
#define STATUS_KIND_NORMAL  3
#define STATUS_KIND_SPECIAL 0x1B

#define STATUS_UI_REQUEST  4   /* request bit that refreshes the status readouts */

/* register form: calls eStruct2035280_SetRequestBits_801BECC outside this file, which has no typed C interface yet */
static u32 request_status_ui_refresh(u32 bits) {
    R0 = bits;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return R2;    /* the callee's leftover r2; the original's caller sees it in r2 */
}

/* Everything battle_statusListClaimSlot_801DC7C leaves in its output registers.  r2, r3 and the c/v
 * flags differ per path, so the typed function reports them for the adapter.
 * r1 and lr are not here: they are either untouched or pure callee leftovers
 * that the GUEST_CALL above already left sitting in the guest registers. */
typedef struct {
    u32 added;   /* r0: 0 = slot claimed, 1 = already listed or list full */
    u32 r2;      /* duplicate/full: object field of the slot the scan stopped on;
                    claim: the SetRequestBits callee's leftover r2 */
    u32 r3;      /* duplicate/full: slots left in the scan; claim: the new kind */
    u32 cmp_a;   /* the adapter runs SET_FLAGS_CMP(cmp_a, cmp_b) to restore c/v */
    u32 cmp_b;
} AddStatusResult;

/* Claim a status slot for `object` (guest address of a battle object),
 * storing the two caller bytes beside it.  The first free slot wins; if the
 * object already owns a slot, or all four slots are taken, nothing is
 * written.  A successful claim pokes request bit 4 so the UI rebuilds. */
static AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object)
{
    AddStatusResult out;
    u32 slot = STATUS_LIST;
    u32 slots_left = STATUS_SLOTS;   /* the countdown the original keeps in r3 */
    u32 owner = 0;                   /* object field of the slot the scan stops on */
    bool duplicate = false;

    while (LD8(slot + oStatus_Kind) != STATUS_KIND_FREE) {
        owner = LD32(slot + oStatus_Object);
        if (owner == object) {       /* the object already has a slot */
            duplicate = true;
            break;
        }
        slot += STATUS_SLOT_SIZE;
        slots_left--;
        if (slots_left == 0)         /* all four slots are in use */
            break;
    }

    if (duplicate || slots_left == 0) {
        out.added = 1;
        out.r2 = owner;              /* the slot's object field the scan stopped on */
        out.r3 = slots_left;         /* 0 when the list was full */
        out.cmp_a = 0;               /* last flag op was an equal cmp / a 1-1 sub: C=1, V=0 */
        out.cmp_b = 0;
        return out;
    }

    u16 name_id = object->NameID;
    u8 kind = STATUS_KIND_NORMAL;
    if (name_id == BATTLE_OBJECT_NAME_ID_STATUS_LIST_MEMBER || (name_id >= BATTLE_OBJECT_NAME_ID_BLOCK_FIRST && name_id <= BATTLE_OBJECT_NAME_ID_BLOCK_LAST))
        kind = STATUS_KIND_SPECIAL;  /* a few special name IDs use the other kind */

    ST16(slot + oStatus_NameID, name_id);
    ST8(slot + oStatus_Kind, kind);
    ST8(slot + oStatus_Param0, param0);
    ST8(slot + oStatus_Param1, param1);
    ST16(slot + oStatus_HP, object->HP);
    ST32(slot + oStatus_Unk10, 0x0B0B0B0B);
    ST32(slot + oStatus_Object, object);
    ST8(slot + oStatus_Unk08, 0);
    ST8(slot + oStatus_Unk09, 0);

    out.added = 0;
    out.r2 = request_status_ui_refresh(STATUS_UI_REQUEST);
    out.r3 = kind;                   /* r3 still holds the kind across the call */
    out.cmp_a = name_id;             /* the name-ID compares are the last flag setters */
    out.cmp_b = 0x4E;
    return out;
}

/* battle_statusListClaimSlot_801DC7C(r0 = param0, r1 = param1, r5 = battle object) -> r0.
 * r1 and lr are never written back: the original returns via
 * pop {r4,r6,r7,pc}, so on a claim the caller sees the SetRequestBits
 * callee's leftover r1/lr (which the GUEST_CALL already left in place),
 * and on the other paths both registers are simply unchanged. */
Next battle_statusListClaimSlot_801DC7C(void) {
    AddStatusResult out = status_list_add(R0, R1, G(BattleObject, R5));
    R0 = out.added;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_CMP(out.cmp_a, out.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_setOwnedSlotValues_801DCCC ── */
/* Table of 4 records at byte_203EB50, 0x14 bytes each. */
#define OWNED_SLOT_COUNT   4
#define OWNED_SLOT_SIZE    0x14
#define oOwnedSlot_Flags   0x00
#define oOwnedSlot_Value4  0x04
#define oOwnedSlot_Value5  0x05
#define oOwnedSlot_Owner   0x0C
#define OWNED_SLOT_ACTIVE  1


/* Set the two value bytes of the active slot belonging to `owner`. */
SetSlotResult set_owned_slot_values(u32 value4, u32 value5, u32 owner) {
    SetSlotResult result;
    Rec_byte_203EB50 *slot = byte_203EB50;
    u32 slotsLeft;

    result.activeMask = OWNED_SLOT_ACTIVE;
    for (slotsLeft = OWNED_SLOT_COUNT; slotsLeft != 0; slotsLeft--) {
        if ((slot->unk_00 & OWNED_SLOT_ACTIVE)
                && slot->unk_0C == owner) {
            slot->unk_04 = value4;
            slot->unk_05 = value5;
            result.notFound = 0;
            result.slot = (uintptr_t)slot;
            result.slotsLeft = slotsLeft;
            return result;
        }
        slot += 1;
    }

    result.notFound = 1;
    result.slot = (uintptr_t)slot;
    result.slotsLeft = 0;
    return result;
}

/* battle_setOwnedSlotValues_801DCCC(r0 = value4, r1 = value5, r5 = owner)
 *   -> r0 = not found, r1 = 1, r2 = slot, r3 = slots left; flags as r0 - 0 */
Next battle_setOwnedSlotValues_801DCCC(void) {
    SetSlotResult result = set_owned_slot_values(R0, R1, R5);
    R0 = result.notFound;
    R1 = result.activeMask;
    R2 = result.slot;
    R3 = result.slotsLeft;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_801DCFC ── */
/*
 * sub_801DCFC: Proposed name: battle_storeTwoBytesInMatchingSlot_801DCFC. Scans four active entries for one
 * whose key matches a register value, stores two byte arguments in it, and flags it, returning 0 on success or
 * 1 if none matched.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DCFC-0801DD34 THUMB, bn6f asm00_2.s:32539). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801DCFC_typed) */
static Next L_sub_801DCFC(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
    /* 0801DCFC: sub sp, sp, #8 */
    SP = SP - 8;
    /* 0801DCFE: str r0, [sp] */
    ST32(SP, r0);
    /* 0801DD00: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0801DD02: ldr r2, off_801DD58 // =byte_203EB50 */
    r2 = A_byte_203EB50;
    /* 0801DD04: mov r3, #4 */
    r3 = 4;
    /* 0801DD06: mov r1, #1 */
    r1 = 1;
L_0801DD08:;
    /* 0801DD08: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 0801DD0A: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0801DD28;
    /* 0801DD0C: beq loc_801DD28 */
    /* 0801DD0E: ldr r0, [r2,#0xc] */
    r0 = LD32(r2 + 0xC);
    /* 0801DD10: cmp r0, r5 */
    if (r0 != r5) goto L_0801DD28;
    /* 0801DD12: bne loc_801DD28 */
    /* 0801DD14: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801DD16: strb r0, [r2,#4] */
    ST8(r2 + 4, r0);
    /* 0801DD18: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 0801DD1A: strb r0, [r2,#5] */
    ST8(r2 + 5, r0);
    /* 0801DD1C: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 0801DD1E: mov r1, #4 */
    r1 = 4;
    /* 0801DD20: orr r0, r1 */
    r0 = r0 | r1;
    /* 0801DD22: strb r0, [r2] */
    ST8(r2, r0);
    /* 0801DD24: mov r0, #0 */
    r0 = 0;
    /* 0801DD26: b loc_801DD30 */
    goto L_0801DD30;
L_0801DD28:;
    /* 0801DD28: add r2, #0x14 */
    r2 = r2 + 0x14;
    /* 0801DD2A: sub r3, #1 */
    { u32 a = r3, b = 1; r3 = a - b;
      if (a != b) goto L_0801DD08; }
    /* 0801DD2C: bne loc_801DD08 */
    /* 0801DD2E: mov r0, #1 */
    r0 = 1;
L_0801DD30:;
    /* 0801DD30: add sp, sp, #8 */
    SP = SP + 8;
    /* 0801DD32: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801DCFC_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_801DCFC);
    LR = return_address;
}

/*
 * sub_801DCFC(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_801DCFC(void) {
    sub_801DCFC_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_statusListReleaseSlot_801DD34 ── */
enum {
    STATUS_SLOT_COUNT = 4,
    STATUS_SLOT_ACTIVE = 1
};

/* Release the first active slot with the requested ID.
 * On failure, the slot pointer ends just past the table. */
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out) {
    Rec_byte_203EB50 *slot = byte_203EB50;
    u32 remaining = STATUS_SLOT_COUNT;

    while (remaining != 0) {
        if ((slot->unk_00 & STATUS_SLOT_ACTIVE) && slot->unk_0C == target) {
            slot->unk_00 = 0;
            *slot_out = (uintptr_t)slot;
            *remaining_out = remaining;
            return 0;
        }
        ++slot;
        --remaining;
    }

    *slot_out = (uintptr_t)slot;
    *remaining_out = 0;
    return 1;
}

Next battle_statusListReleaseSlot_801DD34(void) {
    u32 slot, remaining;
    R0 = release_matching_slot(R5, &slot, &remaining);
    R1 = 1;
    R2 = slot;
    R3 = remaining;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_801DD60 ── */
/*
 * sub_801DD60: Proposed name: battle_clearFlagAndDrawBgTiles_801DD60. Clears one battle flag bit and then draws
 * a block of background tiles through the shared BG tile routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD60-0801DD7C THUMB, bn6f asm00_2.s:32609). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801DD60_typed) */
static Next L_sub_801DD60(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801DD60:;
    /* 0801DD60: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0801DD62: mov r0, #1 */
    r0 = 1;
    /* 0801DD64: lsl r0, r0, #3 */
    { u32 t = (r0 << 3); c = ((r0 >> 29) & 1); r0 = t; }
    /* 0801DD66: bl flags_clearBits_20352C4_801BEC2 */
    { R0 = r0; SYNC_SNAP(R3, R4, R5) LR = (u32)0x801DD6A | 1u; CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801DD6A); SYNC_CHECK(0x801DD6A, R3, R4, R5); lr = LR; RET_ASSERT(0x801DD6A); }
    /* 0801DD6A: mov r0, #0x11 */
    r0 = 0x11;
    /* 0801DD6C: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801DD6E: mov r2, #0 */
    r2 = 0;
    /* 0801DD70: mov r3, #0 */
    r3 = 0;
    /* 0801DD72: mov r4, #0xc */
    r4 = 0xC;
    /* 0801DD74: mov r5, #2 */
    r5 = 2;
    /* 0801DD76: bl call_sub_3005EBA */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5;  LR = (u32)0x801DD7A | 1u; CALL_LEAF(call_sub_3005EBA, 0x801DD7A);  r1 = R1; r2 = R2; lr = LR; c = cpu.c; RET_ASSERT(0x801DD7A); }
    /* 0801DD7A: pop {r4,r5,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801DD60_typed(void) {
    u32 return_address = LR;
    run(L_sub_801DD60);
    LR = return_address;
    return R0;
}

/*
 * sub_801DD60() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801DD60(void) {
    R0 = sub_801DD60_typed();
    return DONE;
}

/* ── battle_setSceneFlagBit3_801DD7C ── */
/*
 * battle_setSceneFlagBit3_801DD7C: Proposed name: battle_setSceneFlagBit3_801DD7C. Sets flag bit 3 (0x8) in the
 * battle flag word at eStruct2035280+0x44 by calling flagSetBits, as one step of the scene setup routines run
 * by dispatch_801DA48.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD7C-0801DD88 THUMB, bn6f asm00_2.s:32627). Contract: inputs lr; outputs nz c r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setSceneFlagBit3_801DD7C_typed) */
static Next L_battle_setSceneFlagBit3_801DD7C(void) {
#define SAVE do { R0 = r0; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, lr = LR, c = cpu.c;
L_0801DD7C:;
    /* 0801DD7C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801DD7E: mov r0, #1 */
    r0 = 1;
    /* 0801DD80: lsl r0, r0, #3 */
    { u32 t = (r0 << 3); c = ((r0 >> 29) & 1); r0 = t; }
    /* 0801DD82: bl flagSetBits_eStruct2035280_801BEB8 */
    { R0 = r0;  LR = (u32)0x801DD86 | 1u; CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801DD86);  lr = LR; RET_ASSERT(0x801DD86); }
    /* 0801DD86: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_setSceneFlagBit3_801DD7C_typed(void) {
    u32 return_address = LR;
    run(L_battle_setSceneFlagBit3_801DD7C);
    LR = return_address;
    return R0;
}

/*
 * battle_setSceneFlagBit3_801DD7C() -> r0. The other results its contract lists (nz c r1 r2 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setSceneFlagBit3_801DD7C(void) {
    R0 = battle_setSceneFlagBit3_801DD7C_typed();
    return DONE;
}

/* ── sprite_queueGfxBatchAndDispatch ── */
/*
 * sprite_queueGfxBatchAndDispatch: Queues a fixed batch of four graphics transfer requests (two VRAM tiles
 * blocks, one palette/buffer block, one small block), sets request bit 8 in the eStruct2035280 request dword,
 * and dispatches pending transfers.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD88-0801DDD8 THUMB, bn6f asm00_2.s:32639). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_queueGfxBatchAndDispatch_typed) */
static Next L_sprite_queueGfxBatchAndDispatch(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 0801DD88: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801DD8A: ldr r0, off_801DDA0 // =off_801DDA4 */
    r0 = A_off_801DDA4;
    /* 0801DD8C: bl QueueGFXTransfersInList // (u32 *dataRefs) -> void */
    { R0 = r0;  LR = (u32)0x801DD90 | 1u; CALL_LEAF(QueueGFXTransfersInList, 0x801DD90);  lr = LR; RET_ASSERT(0x801DD90); }
    /* 0801DD90: mov r0, #8 */
    r0 = 8;
    /* 0801DD92: bl eStruct2035280_SetRequestBits_801BECC */
    { R0 = r0;  LR = (u32)0x801DD96 | 1u; CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801DD96);  lr = LR; RET_ASSERT(0x801DD96); }
    /* 0801DD96: mov r0, #8 */
    r0 = 8;
    /* 0801DD98: bl dispatch_801DA48 */
    { R0 = r0;  LR = (u32)0x801DD9C | 1u; CALL_LEAF(dispatch_801DA48, 0x801DD9C);  lr = LR; RET_ASSERT(0x801DD9C); }
    /* 0801DD9C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sprite_queueGfxBatchAndDispatch_typed(void) {
    u32 return_address = LR;
    run(L_sprite_queueGfxBatchAndDispatch);
    LR = return_address;
}

/*
 * sprite_queueGfxBatchAndDispatch() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_queueGfxBatchAndDispatch(void) {
    sprite_queueGfxBatchAndDispatch_typed();
    return DONE;
}

/* ── sub_801DDD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_first, result_second, result_third, result_fourth; bool carry, overflow; } call_call_sub_3005EBA_result_sub_801DDD8;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_801DDD8 call_call_sub_3005EBA_sub_801DDD8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_801DDD8){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 result_first, result_second; bool zero, negative; } call_flags_clearBits_20352C4_801BEC2_result_sub_801DDD8;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801DDD8 call_flags_clearBits_20352C4_801BEC2_sub_801DDD8(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801DDD8){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Window setup call with fixed dimensions, then clear bit 4 (0x10) of the flag word.
 * Returns that bit mask, which the original leaves in the first argument register. */
static u32 setup_and_clear_flag_bit4(void) {
    call_call_sub_3005EBA_sub_801DDD8(6, 0, 3, 0, 0x12, 2);
    u32 flag_mask = 1u << 4;
    call_flags_clearBits_20352C4_801BEC2_sub_801DDD8(flag_mask);
    return flag_mask;
}

/* sub_801DDD8: performs the setup call and the flag clear, then returns the mask as the first result.
 * The callee overwrites two saved registers, so the adapter restores the caller's values. */
Next sub_801DDD8(void) {
    u32 caller_r4 = R4;
    u32 caller_r5 = R5;
    R0 = setup_and_clear_flag_bit4();
    R4 = caller_r4;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── setupBattleBackground_801DDF6 ── */
/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_gfx_transfer_sub_801DDF6(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
void copy_bg_tiles(u32 j, u32 i, u32 block, u32 tile_ids, u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = block;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* register form: calls flagSetBits_eStruct2035280_801BEB8 outside this file, which has no typed C interface yet */
static void set_flag_bits(u32 mask) {
    R0 = mask;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
}

enum {
    BATTLE_BG_GFX_SIZE = 0x20,
    BATTLE_BG_STAMP_X = 6,
    BATTLE_BG_STAMP_Y = 0,
    BATTLE_BG_STAMP_BLOCK = 3,
    BATTLE_BG_STAMP_WIDTH = 18,
    BATTLE_BG_STAMP_HEIGHT = 2,
    BATTLE_BG_ENABLE_FLAG = 1 << 4
};

/* Queue the battle background graphics, stamp the tilemap, and enable the background. */
static void setup_battle_background(void) {
    queue_gfx_transfer_sub_801DDF6(A_dword_86E1C78, A_iGfxTransferBuffer,
                                  BATTLE_BG_GFX_SIZE);
    copy_bg_tiles(BATTLE_BG_STAMP_X, BATTLE_BG_STAMP_Y, BATTLE_BG_STAMP_BLOCK,
                  A_battleBgStampTileIds_801ED6C,
                  BATTLE_BG_STAMP_WIDTH, BATTLE_BG_STAMP_HEIGHT);
    set_flag_bits(BATTLE_BG_ENABLE_FLAG);
}

Next setupBattleBackground_801DDF6(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    setup_battle_background();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_runSetupAndClearFlag_801DE64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_call_sub_3005EBA_result_sub_801DE64;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_801DE64 call_call_sub_3005EBA_sub_801DE64(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_801DE64){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_sub_801DE64;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801DE64 call_flags_clearBits_20352C4_801BEC2_sub_801DE64(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801DE64){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Parameters given to the setup routine (0x3005EBA). Their game meaning is not known yet. */
enum {
    SETUP_PARAM_A = 6,
    SETUP_PARAM_B = 0,
    SETUP_PARAM_C = 3,
    SETUP_PARAM_D = 0,
    SETUP_PARAM_E = 0x12,
    SETUP_PARAM_F = 2,
};

/* Flag bit cleared once the setup call has been made. */
#define SUB_801DE64_CLEARED_FLAG (1u << 0x11)

typedef struct {
    u32 preserved_first;      /* caller's first word, handed back unchanged */
    u32 preserved_second;     /* caller's second word, handed back unchanged */
    u32 cleared_flag_mask;    /* the flag mask, left as the result of the flag clear */
    u32 nz_value;             /* a value with the N/Z flags left by the flag clear */
    bool v;                   /* V flag left by the setup call */
} Sub801DE64Result;

/* Run the 0x3005EBA routine with a fixed set of parameters, then clear flag bit 17. */
static Sub801DE64Result setup_and_clear_flag(u32 preserved_first, u32 preserved_second) {
    Sub801DE64Result result;

    call_call_sub_3005EBA_result_sub_801DE64 setup = call_call_sub_3005EBA_sub_801DE64(
        SETUP_PARAM_A, SETUP_PARAM_B, SETUP_PARAM_C,
        SETUP_PARAM_D, SETUP_PARAM_E, SETUP_PARAM_F);
    call_flags_clearBits_20352C4_801BEC2_result_sub_801DE64 cleared =
        call_flags_clearBits_20352C4_801BEC2_sub_801DE64(SUB_801DE64_CLEARED_FLAG);

    result.preserved_first = preserved_first;
    result.preserved_second = preserved_second;
    result.cleared_flag_mask = SUB_801DE64_CLEARED_FLAG;
    result.nz_value = (cleared.n << 31) | (u32)!cleared.z;
    result.v = setup.v;
    return result;
}

Next battle_runSetupAndClearFlag_801DE64(void) {
    Sub801DE64Result result = setup_and_clear_flag(R4, R5);
    R4 = result.preserved_first;
    R5 = result.preserved_second;
    R0 = result.cleared_flag_mask;
    /* C = 0 (from the original's lsl) and V as the setup call left it, then N/Z. */
    SET_FLAGS_ADD((u32)result.v * 0x7FFFFFFFu, (u32)result.v);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_loadBgTileset_801DE82 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles_sub_801DE82(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_sub_801DE82;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_sub_801DE82 call_flagSetBits_eStruct2035280_801BEB8_sub_801DE82(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_sub_801DE82){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Load background tileset graphics into VRAM and mark the page as loaded.
 * The tileset page is selected by the byte at offset 0x18 of the scene struct (r5). */
static void load_background_tileset(Rec_load_background_tileset_scene *scene) {
    u32 page = scene->unk_18;

    /* Page 0 is invalid; subtract 2 so the later (page-1)*32 yields a wrapped
       negative offset into the tileset table. */
    if (page == 0)
        page -= 2;

    /* Queue one 32-byte row from the page table into the tile transfer buffer. */
    u32 src = (page - 1) * 0x20 + A_battleOrderBgTileIdBlocks;
    call_QueueEightWordAlignedGFXTransfer(src, A_iGfxTransferBuffer, 0x20);

    /* Blit a 6×2 grid of 32×32 tile blocks into VRAM block 3. */
    call_CopyBackgroundTiles_sub_801DE82(6, 0, 3, A_battleBgStampTileIdsAlt_801EDB4, 0x12, 2);

    /* Record that tileset page 17 has been loaded. */
    call_flagSetBits_eStruct2035280_801BEB8_sub_801DE82(1u << 0x11);
}

/* battle_loadBgTileset_801DE82(r5 = scene struct pointer) -> preserves r4, r5; sets r0-r3, r6, r7 via callees */
Next battle_loadBgTileset_801DE82(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    load_background_tileset(G(Rec_load_background_tileset_scene, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── custGauge_Init_801DED0 ── */
/* Customization gauge constants. */
#define CUST_GAUGE_VRAM_ADDR       0x0600C440  /* VRAM address of the gauge tiles */
#define CUST_GAUGE_TILES_BYTES     0x380       /* size of the gauge tile data in bytes */
#define CUST_GAUGE_REQUEST_BITS    0x10        /* request bit that marks the gauge for update */
#define CUST_GAUGE_DISPATCH_MASK   0x10        /* setup-routine mask for the gauge scene */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge_custGauge_Init_801DED0(void) {
    clear_cust_gauge();
}

typedef struct { u32 queue_entry, source, dest, size, copy_type; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_custGauge_Init_801DED0;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_custGauge_Init_801DED0 call_QueueEightWordAlignedGFXTransfer_custGauge_Init_801DED0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_custGauge_Init_801DED0){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_custGauge_Init_801DED0(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

typedef struct { u32 work_a, work_b, battle_state, work_c, work_d, work_e, work_f, toolkit, work_g, work_h; bool v; } call_dispatch_801DA48_result_custGauge_Init_801DED0;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_custGauge_Init_801DED0 call_dispatch_801DA48_custGauge_Init_801DED0(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_custGauge_Init_801DED0){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Reload the customization gauge: clear its state, upload its tiles to VRAM,
 * then request the gauge update and dispatch it. */
void custGauge_Init(void) {
    call_ClearCustGauge_custGauge_Init_801DED0();

    /* Copy the gauge tiles into VRAM. */
    call_QueueEightWordAlignedGFXTransfer_custGauge_Init_801DED0(A_custGaugeGfxTiles, CUST_GAUGE_VRAM_ADDR, CUST_GAUGE_TILES_BYTES);

    call_eStruct2035280_SetRequestBits_801BECC_custGauge_Init_801DED0(CUST_GAUGE_REQUEST_BITS);
    call_dispatch_801DA48_custGauge_Init_801DED0(CUST_GAUGE_DISPATCH_MASK);
}

/* custGauge_Init_801DED0: no register results. The callees leave r4-r12 as the
 * original does, so this adapter only needs to run the typed function and return. */
Next custGauge_Init_801DED0(void) {
    custGauge_Init();
    RETURN_TO_CALLER();
}

/* ── battle_customGaugeResetForNewTurn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge(void) {
    clear_cust_gauge();
}

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList(u32 list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, list));
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline u32 call_eStruct2035280_SetRequestBits_801BECC_battle_customGaugeResetForNewTurn(u32 request_bits) {
    return set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits).base;
}

typedef struct { u32 r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool v; } call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn call_dispatch_801DA48_battle_customGaugeResetForNewTurn(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn){ R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Start-of-turn reset of the custom gauge:
 *   - empty the gauge,
 *   - queue the graphics transfers that redraw the gauge GUI,
 *   - raise the gauge-refill request bit (0x20000) twice: once via the
 *     request setter and once through the 0x801DA48 dispatcher,
 *   - clear the two gauge state bytes in eStruct2035280.
 * Everything visible to callers (r1..r12) is just what the callees leave
 * behind, so the typed function relays those register values. */

typedef struct {
    u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12;
} GaugeResetOutputs;

static GaugeResetOutputs reset_custom_gauge_for_new_turn(void) {
    GaugeResetOutputs out;

    /* Empty the custom gauge. */
    call_ClearCustGauge();

    /* Queue the data list that redraws the gauge display. */
    call_QueueGFXTransfersInList(A_off_801DF60);

    /* Set request bit 17 (0x20000) on eStruct2035280; its r1 survives
     * everything after it, so keep it for the caller. */
    out.r1 = call_eStruct2035280_SetRequestBits_801BECC_battle_customGaugeResetForNewTurn(1u << 17);

    /* Dispatch the same request bit. */
    call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn dispatched = call_dispatch_801DA48_battle_customGaugeResetForNewTurn(1u << 17);

    /* Reset the gauge byte counters. */
    ST8(A_eStruct2035280 + 0x18, 0);    /* byte_2035298 */
    ST8(A_eStruct2035280 + 0x19, 0);    /* byte_2035299 */

    out.r2 = dispatched.r2, out.r3 = dispatched.r3, out.r4 = dispatched.r4,
    out.r5 = dispatched.r5, out.r6 = dispatched.r6, out.r7 = dispatched.r7,
    out.r8 = dispatched.r8, out.r9 = dispatched.r9, out.r10 = dispatched.r10,
    out.r11 = dispatched.r11, out.r12 = dispatched.r12;
    return out;
}

Next battle_customGaugeResetForNewTurn(void) {
    GaugeResetOutputs out = reset_custom_gauge_for_new_turn();
    R1 = out.r1, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = (u32)(uintptr_t)out.r5,
    R6 = out.r6, R7 = out.r7, R8 = out.r8, R9 = out.r9, R10 = out.r10,
    R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_loadCustGaugeGfx ── */
/*
 * battle_loadCustGaugeGfx: Resets the in-battle custom gauge and loads its tile graphics and 16-color palette,
 * then flags the palette for upload.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DF32-0801DF8C THUMB, bn6f asm00_2.s:32898). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_loadCustGaugeGfx_typed) */
static Next L_battle_loadCustGaugeGfx(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR, c = cpu.c;
    /* 0801DF32: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801DF34: bl ClearCustGauge */
    {   LR = (u32)0x801DF38 | 1u; CALL_LEAF(ClearCustGauge, 0x801DF38);  r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801DF38); }
    /* 0801DF38: ldr r0, off_801DF5C // =off_801DF60 */
    r0 = A_off_801DF60;
    /* 0801DF3A: bl QueueGFXTransfersInList // (u32 *dataRefs) -> void */
    { R0 = r0;  LR = (u32)0x801DF3E | 1u; CALL_LEAF(QueueGFXTransfersInList, 0x801DF3E);  lr = LR; RET_ASSERT(0x801DF3E); }
    /* 0801DF3E: ldr r0, off_801DF80 // =dword_86E1C78 */
    r0 = A_dword_86E1C78;
    /* 0801DF40: ldr r1, off_801DF84 // =byte_3001B00 */
    r1 = A_byte_3001B00;
    /* 0801DF42: ldr r2, dword_801DF88 // =0x20 */
    r2 = 0x20;
    /* 0801DF44: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2;  LR = (u32)0x801DF48 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801DF48);  lr = LR; RET_ASSERT(0x801DF48); }
    /* 0801DF48: mov r0, #1 */
    r0 = 1;
    /* 0801DF4A: lsl r0, r0, #0x11 */
    { u32 t = (r0 << 17); c = ((r0 >> 15) & 1); r0 = t; }
    /* 0801DF4C: bl eStruct2035280_SetRequestBits_801BECC */
    { R0 = r0;  LR = (u32)0x801DF50 | 1u; CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801DF50);  r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801DF50); }
    /* 0801DF50: mov r0, #1 */
    r0 = 1;
    /* 0801DF52: lsl r0, r0, #0x11 */
    r0 = (r0 << 17);
    /* 0801DF54: bl dispatch_801DA48 */
    { R0 = r0;  LR = (u32)0x801DF58 | 1u; CALL_LEAF(dispatch_801DA48, 0x801DF58);  lr = LR; RET_ASSERT(0x801DF58); }
    /* 0801DF58: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_loadCustGaugeGfx_typed(void) {
    u32 return_address = LR;
    run(L_battle_loadCustGaugeGfx);
    LR = return_address;
}

/*
 * battle_loadCustGaugeGfx() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_loadCustGaugeGfx(void) {
    battle_loadCustGaugeGfx_typed();
    return DONE;
}

/* ── battle_setEnemyCountFromNaviStats_801DF8C ── */
/* Store the enemy count halfword at eStruct2035280 + 0x22 (word_20352A2).
 * The original also loads the struct base into r1; r1 is a clobber, so it is not reproduced. */
void battle_setEnemyCount(u16 enemyCount) {
    ST16(A_eStruct2035280 + 0x22, enemyCount);
}

/* battle_setEnemyCountFromNaviStats_801DF8C(r0 = enemy count) -> nothing */
Next battle_setEnemyCountFromNaviStats_801DF8C(void) {
    battle_setEnemyCount((u16)R0);
    RETURN_TO_CALLER();
}

/* ── ClearCustGauge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_clear_flags(u32 flags_to_clear, Toolkit *toolkit);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear, &eToolkit);
}

/* ClearCustGauge: zero the 16-bit custom-gauge field at eStruct2035280+0x20,
 * then clear battle flags 0x12. */
void clear_cust_gauge(void) {
    ST16(A_eStruct2035280 + 0x20, 0);
    call_battle_clearFlags(0x12);
}

/* Entry point. Takes no arguments and returns nothing; the original leaves
 * no outputs or flags for callers. */
Next ClearCustGauge(void) {
    clear_cust_gauge();
    RETURN_TO_CALLER();
}

/* ── SetCustGauge ── */
/* SetCustGauge: clamp the customization gauge to 0x4000 (signed compare) and
 * store it as a halfword at eStruct2035280 + 0x20. Returns the stored value. */
static u32 set_cust_gauge(u32 requested) {
    u32 gauge = requested;
    if ((s32)requested > 0x4000)
        gauge = 0x4000;
    ST16(A_eStruct2035280 + 0x20, gauge);
    return gauge;
}

/* The flags come from the last flag-setting instruction. On the clamp path that
 * is the MOV of 0x4000, which leaves C clear and V clear. The compare pair below
 * reproduces those flags with SET_FLAGS_CMP: (0x4000 - 0x4001) gives C = 0, V = 0.
 * On the normal path the flags are those of cmp(requested, 0x4000). */
typedef struct {
    u32 lhs;
    u32 rhs;
} CustGaugeFlagOperands;

static CustGaugeFlagOperands cust_gauge_flag_operands(u32 requested) {
    CustGaugeFlagOperands ops;
    if ((s32)requested > 0x4000) {
        ops.lhs = 0x4000;
        ops.rhs = 0x4001;
    } else {
        ops.lhs = requested;
        ops.rhs = 0x4000;
    }
    return ops;
}

/* SetCustGauge(r0 = gauge) -> r0 = stored gauge; flags C/V as above.
 * r1 is left as the original leaves it (restored from the stack). */
Next SetCustGauge(void) {
    u32 requested = R0;
    CustGaugeFlagOperands flags = cust_gauge_flag_operands(requested);
    R0 = set_cust_gauge(requested);
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── AddCustGauge ── */
/* The Custom Gauge: a halfword at eStruct2035280+0x20, full at 0x4000 */
#define CUST_GAUGE_OFFSET 0x20
#define CUST_GAUGE_FULL   0x4000

/* Add amount to the Custom Gauge, capping it at full. There is no lower clamp:
 * the limit check is signed, and only the low halfword of the sum is stored.
 * Returns the base of the gauge's struct, which callers receive in r2. */
static u32 add_cust_gauge(u32 amount) {
    s32 gauge = amount + LD16(A_eStruct2035280 + CUST_GAUGE_OFFSET);

    if (gauge > CUST_GAUGE_FULL)
        gauge = CUST_GAUGE_FULL;

    ST16(A_eStruct2035280 + CUST_GAUGE_OFFSET, gauge);
    return A_eStruct2035280;
}

/* AddCustGauge(r0 = amount) -> r2 = eStruct2035280 */
Next AddCustGauge(void) {
    R2 = add_cust_gauge(R0);
    RETURN_TO_CALLER();
}

/* ── SubtractCustGauge ── */
/*
 * SubtractCustGauge: Subtracts r0 from the custom gauge (eStruct2035280+0x20), clamping at zero.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801DFD0-0801DFE4
 * THUMB, bn6f asm00_2.s:33006). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is SubtractCustGauge_typed) */
static Next L_SubtractCustGauge(void) {
#define SAVE do { R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0801DFD0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801DFD2: ldr r2, off_801E0D8 // =eStruct2035280 */
    r2 = A_eStruct2035280;
    /* 0801DFD4: ldrh r1, [r2,#0x20] // (word_20352A0 - 0x2035280) */
    r1 = LD16(r2 + 0x20);
    /* 0801DFD6: sub r1, r1, r0 */
    { u32 a = r1, b = r0; r1 = a - b;
      if ((s32)a >= (s32)b) goto L_0801DFDC; }
    /* 0801DFD8: bge loc_801DFDC */
    /* 0801DFDA: mov r1, #0 */
    r1 = 0;
L_0801DFDC:;
    /* 0801DFDC: strh r1, [r2,#0x20] // (word_20352A0 - 0x2035280) */
    ST16(r2 + 0x20, r1);
    /* 0801DFDE: pop {pc} */
    { u32 a = SP;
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
static void SubtractCustGauge_typed(u32 amount) {
    R0 = amount;
    u32 return_address = LR;
    run(L_SubtractCustGauge);
    LR = return_address;
}

/*
 * SubtractCustGauge(r0 = amount) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next SubtractCustGauge(void) {
    SubtractCustGauge_typed(R0);
    return DONE;
}

/* ── GetCustGauge ── */
/* The custom gauge (0 to 0x4000), kept as a halfword at +0x20 of the battle
 * HUD struct (2035280). */
u16 getCustGauge(void) {
    return LD16(A_eStruct2035280 + 0x20);
}

/* getCustGauge() -> r0 */
Next GetCustGauge(void) {
    R0 = getCustGauge();
    RETURN_TO_CALLER();
}

/* ── chatbox_openMessageWindow_801DFEA ── */
/* Window layout: 18 x 3 cells at the screen origin, box style 0x11 on layer 2. */
enum {
    MESSAGE_WINDOW_WIDTH_CELLS = 18,
    MESSAGE_WINDOW_HEIGHT_CELLS = 3,
    /* Box style of the standard dialogue window. */
    MESSAGE_WINDOW_BOX_STYLE = 0x11,
    /* Layer the dialogue window is drawn on. */
    MESSAGE_WINDOW_LAYER = 2,
    /* Bit 6 of the flag word, the window-active mode bit. */
    MESSAGE_WINDOW_ACTIVE_FLAG = 1u << 6,
};

/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet.
 * Draws a box at the given origin with the given size, style and layer.
 * The callee's results are left in the guest registers. */
static inline void call_sub_3005EBA_draw_box(u32 origin_x, u32 width_cells, u32 height_cells,
                                             u32 origin_y, u32 box_style, u32 layer) {
    R0 = origin_x;
    R1 = width_cells;
    R2 = height_cells;
    R3 = origin_y;
    R4 = box_style;
    R5 = layer;
    GUEST_CALL(call_sub_3005EBA);
}

/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet.
 * Clears the flag bits given in mask. The callee's results are left in the guest registers. */
static inline void flags_clearBits_mask(u32 mask) {
    R0 = mask;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
}

/* Open the standard dialogue window: draw the box, then clear the window-active bit
 * in the flag word, in the original's call order. */
static void open_message_window(void) {
    call_sub_3005EBA_draw_box(0, MESSAGE_WINDOW_WIDTH_CELLS, MESSAGE_WINDOW_HEIGHT_CELLS,
                              0, MESSAGE_WINDOW_BOX_STYLE, MESSAGE_WINDOW_LAYER);
    flags_clearBits_mask(MESSAGE_WINDOW_ACTIVE_FLAG);
}

/* 0801DFEA: push {r4,r5,lr} ... pop {r4,r5,pc}.
 * The adapter restores r4/r5 and the return address, as the original's pop does. */
Next chatbox_openMessageWindow_801DFEA(void) {
    u32 return_lr = LR;
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    open_message_window();
    R4 = saved_r4;
    R5 = saved_r5;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_setUnkFlags44_0x40_801E006 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch, updated_flags; bool zero, negative; } call_flagSetBits_eStruct2035280_801BEB8_result_battle_setUnkFlags44_0x40_801E006;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_battle_setUnkFlags44_0x40_801E006 call_flagSetBits_eStruct2035280_801BEB8_battle_setUnkFlags44_0x40_801E006(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_battle_setUnkFlags44_0x40_801E006){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Set bit 6 (1 << 6) in the battle flag word through flagSetBits_eStruct2035280_801BEB8.
 * The callee's results are not used here, so nothing else is written. */
static void battle_set_unk_flag_0x40(void) {
    call_flagSetBits_eStruct2035280_801BEB8_battle_setUnkFlags44_0x40_801E006(1 << 6);
}

/* battle_setUnkFlags44_0x40_801E006: inputs lr; outputs r0 r1 r2 lr; clobbers nz c */
Next battle_setUnkFlags44_0x40_801E006(void) {
    battle_set_unk_flag_0x40();
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_requestBit40AndDispatch ── */
/*
 * eStruct2035280_requestBit40AndDispatch: Sets request bit 0x40 in the eStruct2035280 request dword and
 * immediately dispatches pending requests.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801E012-0801E022 THUMB, bn6f asm00_2.s:33066). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct2035280_requestBit40AndDispatch_typed) */
static Next L_eStruct2035280_requestBit40AndDispatch(void) {
#define SAVE do { R0 = r0; R4 = r4; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0801E012: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0801E014: mov r0, #0x40 */
    r0 = 0x40;
    /* 0801E016: bl eStruct2035280_SetRequestBits_801BECC */
    { R0 = r0; SYNC_SNAP(R4, R6, R7) LR = (u32)0x801E01A | 1u; CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801E01A); SYNC_CHECK(0x801E01A, R4, R6, R7); lr = LR; RET_ASSERT(0x801E01A); }
    /* 0801E01A: mov r0, #0x40 */
    r0 = 0x40;
    /* 0801E01C: bl dispatch_801DA48 */
    { R0 = r0; SYNC_SNAP(R6, R7) LR = (u32)0x801E020 | 1u; CALL_LEAF(dispatch_801DA48, 0x801E020); SYNC_CHECK(0x801E020, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x801E020); }
    /* 0801E020: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 eStruct2035280_requestBit40AndDispatch_typed(void) {
    u32 return_address = LR;
    run(L_eStruct2035280_requestBit40AndDispatch);
    LR = return_address;
    return R0;
}

/*
 * eStruct2035280_requestBit40AndDispatch() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next eStruct2035280_requestBit40AndDispatch(void) {
    R0 = eStruct2035280_requestBit40AndDispatch_typed();
    return DONE;
}

/* ── battle_spawnObjectFromRecord_801E022 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool v; } call_call_sub_3005EBA_result_battle_spawnObjectFromRecord_801E022;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battle_spawnObjectFromRecord_801E022 call_call_sub_3005EBA_battle_spawnObjectFromRecord_801E022(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battle_spawnObjectFromRecord_801E022){ R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_battle_spawnObjectFromRecord_801E022;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_battle_spawnObjectFromRecord_801E022 call_flags_clearBits_20352C4_801BEC2_battle_spawnObjectFromRecord_801E022(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_battle_spawnObjectFromRecord_801E022){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battle_spawnObjectFromRecord_801E022: 0801E022-0801E03E THUMB, bn6f asm00_2.s:32435
 * Spawns the object described by the record at r5: bytes 1 and 2 go to the spawner
 * with fixed parameters, then flag 0x80 is cleared. */

/* Values the original restores with its pop: r4 is the caller's own value and
 * r5 is the record pointer, both unchanged by this function. */
typedef struct {
    u32 r4;
    u32 r5;
} SpawnObjectRestore;

static SpawnObjectRestore spawn_object_from_record(Rec_spawn_object_from_record_record *record, u32 saved_r4) {
    /* Spawn parameters taken from the record. */
    u32 first_byte = record->unk_01;
    u32 second_byte = record->unk_02;

    call_call_sub_3005EBA_battle_spawnObjectFromRecord_801E022(first_byte, second_byte, 3, 0, 6, 2);

    /* Clear flag bit 0x80 (mov #1 / lsl #7). */
    call_flags_clearBits_20352C4_801BEC2_battle_spawnObjectFromRecord_801E022(0x80);

    SpawnObjectRestore restored = { saved_r4, (uintptr_t)record };
    return restored;
}

/* Thin adapter: the entry registers r4 and r5 are read up front and restored after the calls. */
Next battle_spawnObjectFromRecord_801E022(void) {
    SpawnObjectRestore restored = spawn_object_from_record(G(Rec_spawn_object_from_record_record, R5), R4);
    R4 = restored.r4;
    R5 = restored.r5;
    RETURN_TO_CALLER();
}

/* ── background_applyFixedTilePatch_801E03E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_CopyBackgroundTiles_result_background_applyFixedTilePatch_801E03E;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_background_applyFixedTilePatch_801E03E call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_background_applyFixedTilePatch_801E03E){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_background_applyFixedTilePatch_801E03E;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_background_applyFixedTilePatch_801E03E call_flagSetBits_eStruct2035280_801BEB8_background_applyFixedTilePatch_801E03E(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_background_applyFixedTilePatch_801E03E){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* background_applyFixedTilePatch_801E03E: 0801E03E-0801E060 THUMB, bn6f asm00_2.s:32455
 * Copies the 6x2 tile block at (j, i) of eStruct2035280 from hudFixedTileBlock_801EDFC, then sets
 * flag bit 0x80 via flagSetBits. The caller's r4 and r5 are restored on return. */

typedef struct {
    u32 r4;
    u32 r5;
} SavedTilePatchRegs;

static SavedTilePatchRegs apply_fixed_tile_patch(u32 saved_r4, u32 saved_r5) {
    /* j and i are the tile-block coordinates stored in eStruct2035280. */
    u32 j = LD8(A_eStruct2035280 + 0x1);
    u32 i = LD8(A_eStruct2035280 + 0x2);

    /* Tile block index 3, 6 x 2 tiles, ids from hudFixedTileBlock_801EDFC. */
    call_CopyBackgroundTiles(j, i, 3, A_hudFixedTileBlock_801EDFC, 6, 2);

    /* Set bit 7 in the patch flag word. */
    call_flagSetBits_eStruct2035280_801BEB8_background_applyFixedTilePatch_801E03E(1u << 7);

    /* The original pops r4 and r5 back to their entry values. */
    SavedTilePatchRegs restored = { saved_r4, saved_r5 };
    return restored;
}

Next background_applyFixedTilePatch_801E03E(void) {
    SavedTilePatchRegs regs = apply_fixed_tile_patch(R4, R5);
    R4 = regs.r4;
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── battle_hudRedrawClearFlag_801E060 ── */
/* battle_hudRedrawClearFlag_801E060 (0x0801E060)
 * Calls call_sub_3005EBA with fixed arguments, then clears battle flag bit 23.
 * The caller's values are handed back unchanged by the adapter. The flag result is
 * returned as nzValue and written to the N/Z flags by the adapter.
 * call_sub_3005EBA and flags_clearBits_20352C4_801BEC2 have no typed interface yet,
 * so their wrappers stay in register form. */

#define SUB_801E060_CLEAR_BITS (1u << 23)          /* battle flag bit 23 */
#define SUB_801E060_OVERFLOW_ADDEND (1u << 30)     /* x + x overflows: V set, C clear */
#define SUB_801E060_NEGATIVE_VALUE (1u << 31)      /* sign bit: N set */
#define HUD_REDRAW_ARG_FIRST 0x18                  /* first argument of call_sub_3005EBA (meaning not yet known) */
#define HUD_REDRAW_ARG_THIRD 3                     /* third argument of call_sub_3005EBA (meaning not yet known) */
#define HUD_REDRAW_ARG_FIFTH 6                     /* fifth argument of call_sub_3005EBA (meaning not yet known) */
#define HUD_REDRAW_ARG_SIXTH 2                     /* sixth argument of call_sub_3005EBA (meaning not yet known) */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 outputA, outputB, outputC, outputD; bool overflow; } call_call_sub_3005EBA_result_sub_801E060;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_801E060 call_call_sub_3005EBA_sub_801E060(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_801E060){ R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 resultA, resultB; bool zero, negative; } call_flags_clearBits_20352C4_801BEC2_result_sub_801E060;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801E060 call_flags_clearBits_20352C4_801BEC2_sub_801E060(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801E060){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 callerValueA;   /* the caller's first saved value, handed back unchanged */
    u32 callerValueB;   /* the caller's second saved value, handed back unchanged */
    u32 cvAddend;       /* x + x gives C and V as left by the first call */
    u32 nzValue;        /* value whose N/Z match the result of the flag clear */
} Sub801E060Result;

/* Run call_sub_3005EBA with its fixed arguments, then clear flag bit 23. */
static Sub801E060Result sub_801E060_run(u32 callerValueA, u32 callerValueB) {
    Sub801E060Result result;

    call_call_sub_3005EBA_result_sub_801E060 first = call_call_sub_3005EBA_sub_801E060(
        HUD_REDRAW_ARG_FIRST, 0, HUD_REDRAW_ARG_THIRD, 0, HUD_REDRAW_ARG_FIFTH, HUD_REDRAW_ARG_SIXTH);
    call_flags_clearBits_20352C4_801BEC2_result_sub_801E060 cleared =
        call_flags_clearBits_20352C4_801BEC2_sub_801E060(SUB_801E060_CLEAR_BITS);

    result.callerValueA = callerValueA;
    result.callerValueB = callerValueB;
    result.cvAddend = first.overflow ? SUB_801E060_OVERFLOW_ADDEND : 0u;

    if (cleared.zero)
        result.nzValue = 0;
    else if (cleared.negative)
        result.nzValue = SUB_801E060_NEGATIVE_VALUE;
    else
        result.nzValue = 1;

    return result;
}

Next battle_hudRedrawClearFlag_801E060(void) {
    Sub801E060Result result = sub_801E060_run(R4, R5);
    R4 = result.callerValueA;
    R5 = result.callerValueB;
    SET_FLAGS_ADD(result.cvAddend, result.cvAddend);  /* C and V */
    SET_FLAGS_NZ(result.nzValue);                     /* N and Z */
    RETURN_TO_CALLER();
}

/* ── e_copyHudTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 tile_cursor, rows_left, cols_left, kept_first, kept_second; bool v; } call_CopyBackgroundTiles_result_e_copyHudTiles;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_e_copyHudTiles call_CopyBackgroundTiles_e_copyHudTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_e_copyHudTiles){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 aux, flags; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_e_copyHudTiles;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_e_copyHudTiles call_flagSetBits_eStruct2035280_801BEB8_e_copyHudTiles(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_e_copyHudTiles){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define HUD_FLAG_TILES_DRAWN 0x800000u   /* bit 23 of the eStruct2035280 flags */

/* Top-left corner of the HUD block in background block 3, and its size in tiles. */
#define HUD_TILE_COLUMN      24
#define HUD_TILE_ROW         0
#define HUD_BG_BLOCK         3
#define HUD_TILE_WIDTH       6
#define HUD_TILE_HEIGHT      2

/* Final condition flags, encoded as operands for the adapter. */
typedef struct {
    u32 nz_value;    /* has the N and Z left by the flag update */
    u32 v_operand;   /* adding this to itself gives C = 0 and the tile copy's V */
} HudCopyFlags;

/* Draw the fixed 6x2 HUD tile block at column 24, row 0 of background block 3,
 * then mark it in the HUD flags. */
static HudCopyFlags copy_hud_tiles(void) {
    HudCopyFlags flags;

    call_CopyBackgroundTiles_result_e_copyHudTiles copy =
        call_CopyBackgroundTiles_e_copyHudTiles(HUD_TILE_COLUMN, HUD_TILE_ROW, HUD_BG_BLOCK,
                                                A_hudFixedTileBlock_801EDFC,
                                                HUD_TILE_WIDTH, HUD_TILE_HEIGHT);
    call_flagSetBits_eStruct2035280_801BEB8_result_e_copyHudTiles set =
        call_flagSetBits_eStruct2035280_801BEB8_e_copyHudTiles(HUD_FLAG_TILES_DRAWN);

    flags.nz_value = (set.n << 31) | (u32)!set.z;
    flags.v_operand = copy.v << 30;
    return flags;
}

Next e_copyHudTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    HudCopyFlags flags = copy_hud_tiles();
    R4 = saved_r4;
    R5 = saved_r5;
    SET_FLAGS_ADD(flags.v_operand, flags.v_operand);   /* C and V */
    SET_FLAGS_NZ(flags.nz_value);                      /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_eStruct2035280_postEvent_801E0A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result call_eStruct2035280_SetRequestBits_801BECC_battle_eStruct2035280_postEvent_801E0A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48_battle_eStruct2035280_postEvent_801E0A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Stores the two event parameters into the battle event struct, copies
 * a halfword from the linked block into the struct, then posts request
 * bits 0x80 and dispatches. */
void post_battle_event(u32 event_kind, u32 event_arg) {
    Rec_post_battle_event_linked *linked = G(Rec_post_battle_event_linked, LD32(A_eStruct2035280 + 0x48));

    /* Copy the linked block's halfword at +0x24 into the struct's +0x24. */
    ST16(A_eStruct2035280 + 0x24, linked->unk_24);

    ST8(A_eStruct2035280 + 0x1, event_kind);
    ST8(A_eStruct2035280 + 0x2, event_arg);

    call_eStruct2035280_SetRequestBits_801BECC_battle_eStruct2035280_postEvent_801E0A0(0x80);
    call_dispatch_801DA48_battle_eStruct2035280_postEvent_801E0A0(0x80);
}

/* battle_eStruct2035280_postEvent_801E0A0(r0 = event kind, r1 = event arg) */
Next battle_eStruct2035280_postEvent_801E0A0(void) {
    post_battle_event(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_syncHudShownHp ── */
/* Note on the last check: it reported no mismatch, but all 8 captured calls were
 * out of domain, so nothing was compared. This code is therefore still unverified.
 * The report does not give the cause. One possibility is that the tracked-object
 * pointer is not a valid RAM address in those snapshots, which should be checked
 * in the harness or with snapshots taken during a battle. No guard is added here,
 * because the original reads through the pointer unconditionally. */

/* Fields of the battle HUD state at eStruct2035280. */
#define HUD_SHOWN_HP       0x24  /* u16: HP value the HUD displays */
#define HUD_TRACKED_OBJECT 0x48  /* address of the battle object whose HP is shown */

/* Snap the HUD's displayed HP to the tracked battle object's current HP. */
void sync_hud_shown_hp(void) {
    BattleObject *object = G(BattleObject, LD32(A_eStruct2035280 + HUD_TRACKED_OBJECT));
    u16 hp = object->HP;

    ST16(A_eStruct2035280 + HUD_SHOWN_HP, hp);
}

Next battle_syncHudShownHp(void) {
    sync_hud_shown_hp();
    RETURN_TO_CALLER();
}

/* ── setStruct2035280Field26_801E0C8 ── */
/* Store a halfword into eStruct2035280 at +0x26 (word_20352A6).
 * The original saves and restores r5, so it is left unchanged. */
void set_struct2035280_field26(u16 value) {
    ST16(A_eStruct2035280 + 0x26, value);
}

/* setStruct2035280Field26_801E0C8(r0 = value) -> nothing (r5 preserved) */
Next setStruct2035280Field26_801E0C8(void) {
    set_struct2035280_field26((u16)R0);
    RETURN_TO_CALLER();
}

/* ── sub_801E0D0 ── */
void set_struct2035280_byte_1c(u8 value) {
    ST8(A_eStruct2035280 + 0x1C, value);
}

Next sub_801E0D0(void) {
    set_struct2035280_byte_1c((u8)R0);
    RETURN_TO_CALLER();
}

/* ── event_markStepDoneAndPlayFinishEffects_801E0DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out_a, out_b, out_c, out_d; bool v; } call_call_sub_3005EBA_result_event_markStepDoneAndPlayFinishEffects_801E0DC;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_event_markStepDoneAndPlayFinishEffects_801E0DC call_call_sub_3005EBA_event_markStepDoneAndPlayFinishEffects_801E0DC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_event_markStepDoneAndPlayFinishEffects_801E0DC){ R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 first_out, second_out; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_event_markStepDoneAndPlayFinishEffects_801E0DC;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_event_markStepDoneAndPlayFinishEffects_801E0DC call_flags_clearBits_20352C4_801BEC2_event_markStepDoneAndPlayFinishEffects_801E0DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_event_markStepDoneAndPlayFinishEffects_801E0DC){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Fixed arguments of the finish effect draw call, and the effect ids. */
enum {
    FINISH_EFFECT_ARG1 = 2,
    FINISH_EFFECT_ARG2 = 3,
    FINISH_EFFECT_ARG3 = 0,
    FINISH_EFFECT_ARG4 = 4,
    FINISH_EFFECT_ARG5 = 2,
    FINISH_EFFECT_FIRST_ID = 6,
    FINISH_EFFECT_SECOND_ID = 0x1A,
    STEP_DONE_MARK = 0xFF,
    CLEAR_FLAG_EVENT_BIT = 10,
};

/* Plays one finish effect with the fixed arguments. */
static void play_finish_effect(u32 effect_id) {
    call_call_sub_3005EBA_event_markStepDoneAndPlayFinishEffects_801E0DC(
        effect_id, FINISH_EFFECT_ARG1, FINISH_EFFECT_ARG2, FINISH_EFFECT_ARG3,
        FINISH_EFFECT_ARG4, FINISH_EFFECT_ARG5);
}

/* Marks the step as done (state and phase set to the done mark), plays the
 * two finish effects, then clears the event flag bit.
 * Returns what the flag-clearing call leaves for the caller. */
static call_flags_clearBits_20352C4_801BEC2_result_event_markStepDoneAndPlayFinishEffects_801E0DC
mark_step_done_and_play_finish_effects(BattleObject *step) {
    step->CurState = STEP_DONE_MARK;
    step->CurPhase = STEP_DONE_MARK;
    play_finish_effect(FINISH_EFFECT_FIRST_ID);
    play_finish_effect(FINISH_EFFECT_SECOND_ID);
    return call_flags_clearBits_20352C4_801BEC2_event_markStepDoneAndPlayFinishEffects_801E0DC(1u << CLEAR_FLAG_EVENT_BIT);
}

/* Entry point. The original restores the step pointer and the saved
 * register from its push/pop pair, so they are written back after the call. */
Next event_markStepDoneAndPlayFinishEffects_801E0DC(void) {
    u32 step_addr = R5;
    u32 saved_r4 = R4;
    call_flags_clearBits_20352C4_801BEC2_result_event_markStepDoneAndPlayFinishEffects_801E0DC res =
        mark_step_done_and_play_finish_effects(G(BattleObject, step_addr));
    R1 = res.first_out;
    R2 = res.second_out;
    R4 = saved_r4;
    R5 = step_addr;
    RETURN_TO_CALLER();
}

/* ── battle_loadModeGfx_801E10E ── */
/* Battle mode ID whose GFX is not queued, the transfer size, and the flag bit used below. */
enum {
    BATTLE_MODE_NO_GFX_QUEUE = 6,    /* battle mode ID 6: its GFX is not queued */
    MODE_GFX_TRANSFER_BYTES = 0x20,  /* size of the GFX transfer: 32 bytes */
    GFX_PREPARED_FLAG = 0x400        /* flag bit 10: GFX prepared */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 temp3, temp4, temp5, temp6, temp7; bool overflow; } call_QueueEightWordAlignedGFXTransfer_result_battle_loadModeGfx_801E10E;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_loadModeGfx_801E10E call_QueueEightWordAlignedGFXTransfer_battle_loadModeGfx_801E10E(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_loadModeGfx_801E10E){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 temp1, flagWord; bool zero, negative; } call_flagSetBits_eStruct2035280_801BEB8_result_battle_loadModeGfx_801E10E;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_battle_loadModeGfx_801E10E call_flagSetBits_eStruct2035280_801BEB8_battle_loadModeGfx_801E10E(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_battle_loadModeGfx_801E10E){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Queue the 32-byte GFX transfer unless the battle is in the no-GFX mode, then set
 * the GFX-prepared flag bit. Callers do not read the flags or the scratch values
 * left by the wrappers, so those pass through as the original leaves them. */
static void load_mode_gfx(void) {
    if (call_GetBattleMode() != BATTLE_MODE_NO_GFX_QUEUE)
        call_QueueEightWordAlignedGFXTransfer_battle_loadModeGfx_801E10E(A_dword_86E1C78, A_iGfxTransferBuffer, MODE_GFX_TRANSFER_BYTES);
    call_flagSetBits_eStruct2035280_801BEB8_battle_loadModeGfx_801E10E(GFX_PREPARED_FLAG);
}

/* battle_loadModeGfx_801E10E (0x0801E10E): no results of its own; the wrappers
 * leave the other registers as the original does, and the flags are clobbered. */
Next battle_loadModeGfx_801E10E(void) {
    load_mode_gfx();
    RETURN_TO_CALLER();
}

/* ── engineFlags_clearBit9Request_801E138 ── */
/* Clear bit 9 (0x200) of the engine flag word at 0x20352C4, then return to the caller.
 *
 * Caveat: flags_clearBits_20352C4_801BEC2 has no typed C interface, so the guest call
 * below stays in one register-form helper. The generated wrapper is removed, and the
 * helper returns the callee's r0, r1 and r2 so the adapter can write them. The meanings
 * of r1 and r2 are not in the symbols database, so FlagWord and Status are provisional. */

#define CLEAR_FLAG_BIT_MASK 0x200

typedef struct {
    u32 ReturnValue;   /* r0 after the callee */
    u32 FlagWord;      /* r1 after the callee: flag word state (provisional name) */
    u32 Status;        /* r2 after the callee (provisional name) */
} ClearFlagBitsResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline ClearFlagBitsResult call_clear_engine_flag_bits(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (ClearFlagBitsResult){ mask, A_eStruct2035280, result };
}

/* Clears the bit-9 engine flag and returns the callee's results. */
static ClearFlagBitsResult clear_bit9_flag(void) {
    return call_clear_engine_flag_bits(CLEAR_FLAG_BIT_MASK);
}

/* engineFlags_clearBit9Request_801E138 (engineFlags_clearBit9Request_801E138): clears bit 9 of the flags word, then returns. */
Next engineFlags_clearBit9Request_801E138(void) {
    ClearFlagBitsResult cleared = clear_bit9_flag();
    R0 = cleared.ReturnValue;
    R1 = cleared.FlagWord;
    R2 = cleared.Status;
    RETURN_TO_CALLER();
}

/* ── battle_setFlagBits200_801E144 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result call_flagSetBits_eStruct2035280_801BEB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battle_setFlagBits200_801E144: turn on flag bit group 0x200 (bit 9) in the battle-state flag set
 * (flagSetBits_eStruct2035280_801BEB8) and return immediately.
 *
 * Register contract notes:
 *   - r0 is set to 0x200 before the call and the callee preserves it, so it is
 *     still 0x200 on return; the adapter sets it just like the original's
 *     "mov r0,#1; lsl r0,#9" does.
 *   - r1/r2 (and the N/Z flags) are whatever the callee leaves behind; the
 *     wrapper's call already puts them in the guest registers, so nothing is
 *     passed through or written back here.
 *   - lr is left by the callee's own bl return-address bookkeeping, likewise
 *     already in place.
 */

/* Bit group handed to flagSetBits_eStruct2035280_801BEB8: 1 << 9. */
#define SUB_801E144_FLAG_BITS 0x200u

static void set_battle_flag_bits_200(void) {
    call_flagSetBits_eStruct2035280_801BEB8(SUB_801E144_FLAG_BITS);
}

Next battle_setFlagBits200_801E144(void) {
    R0 = SUB_801E144_FLAG_BITS;
    set_battle_flag_bits_200();
    RETURN_TO_CALLER();
}

/* ── battle_playBeastOutSequence_801E15C ── */
/* battle_playBeastOutSequence_801E15C: 0801E15C-0801E1A4 THUMB.
 * Takes no arguments; returns to LR.
 *
 * Not applied from the register-free request:
 * - The callees have no typed C interface yet, so their call wrappers stay. A
 *   wrapper is the only call form that reaches them without a register note.
 * - flags_clearBits' result is not written to the output register. The later
 *   PlaySoundEffect call sets the flags and the output register that the entry
 *   leaves, so writing flags_clearBits' value there would change the results.
 */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Result1, Result2; } call_flags_clearBits_eStruct2035280_801BED6_result;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result call_flags_clearBits_eStruct2035280_801BED6(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result){ R1, R2 };
}

typedef struct { u32 Result1, Result2, Result3, Result4, Result5, Result6, Result7, Result8, Result9, Result10, Result11, Result12; } call_dispatch_801DACC_result_battle_playBeastOutSequence_801E15C;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_playBeastOutSequence_801E15C call_dispatch_801DACC_battle_playBeastOutSequence_801E15C(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_playBeastOutSequence_801E15C){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 Result1, Result2, Result3, Result4, Result5, Result6, Result7; } call_QueueGFXTransfersInList_result_battle_playBeastOutSequence_801E15C;
/* register form: generated wrapper: QueueGFXTransfersInList has no typed C interface yet */
static inline call_QueueGFXTransfersInList_result_battle_playBeastOutSequence_801E15C call_QueueGFXTransfersInList_battle_playBeastOutSequence_801E15C(u32 r0) {
    R0 = r0;
    GUEST_CALL(QueueGFXTransfersInList);
    return (call_QueueGFXTransfersInList_result_battle_playBeastOutSequence_801E15C){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 Result1, Result2, Result3, Result4, Result5, Result6, Result7, Result8, Result9, Result10, Result11, Result12; } call_dispatch_801DA48_result_battle_playBeastOutSequence_801E15C;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_playBeastOutSequence_801E15C call_dispatch_801DA48_battle_playBeastOutSequence_801E15C(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_playBeastOutSequence_801E15C){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 Result1, Result2, Result3, Result4, Result5, Result6, Result7, Result8; bool Zero, Negative, Carry, Overflow; } call_PlaySoundEffect_result_battle_playBeastOutSequence_801E15C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_playBeastOutSequence_801E15C call_PlaySoundEffect_battle_playBeastOutSequence_801E15C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_playBeastOutSequence_801E15C){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sound effect played as a beast comes out. */
#define SOUND_BEAST_OUT 0x9F

/* Starts the beast-out sequence: sets the two bit flags, queues the GFX transfers,
 * then plays the beast-out sound. The final call's flags are left for the caller. */
void play_beast_out_sequence(void) {
    call_flags_clearBits_eStruct2035280_801BED6(1u << 16);
    call_dispatch_801DACC_battle_playBeastOutSequence_801E15C(1u << 16);
    call_QueueGFXTransfersInList_battle_playBeastOutSequence_801E15C(A_off_801E188);

    /* The sound call's second argument is the second result of the dispatch
     * that runs just before it. */
    call_dispatch_801DA48_result_battle_playBeastOutSequence_801E15C dispatch = call_dispatch_801DA48_battle_playBeastOutSequence_801E15C(1u << 9);
    call_PlaySoundEffect_battle_playBeastOutSequence_801E15C(SOUND_BEAST_OUT, dispatch.Result2);
}

/* battle_playBeastOutSequence_801E15C adapter: takes no arguments; returns to LR. */
Next battle_playBeastOutSequence_801E15C(void) {
    play_beast_out_sequence();
    RETURN_TO_CALLER();
}

/* ── battle_redrawCommandMenuWindow_801E1A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool v; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_20352C4_801BEC2_result;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result call_flags_clearBits_20352C4_801BEC2(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result){ R2 };
}

typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R0, R1, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DA48_result_battle_redrawCommandMenuWindow_801E1A4;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_redrawCommandMenuWindow_801E1A4 call_dispatch_801DA48_battle_redrawCommandMenuWindow_801E1A4(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_redrawCommandMenuWindow_801E1A4){ R0, R1, R2, R3, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define MENU_STATE_OFFSET     0x0C  /* byte in the menu struct that selects the layout */
#define MENU_STATE_NARROW     2
#define NARROW_COLUMN_SHIFT   6     /* columns trimmed from the window in that state */

#define COMMAND_WINDOW_CLEARED_FLAG   0x100
#define COMMAND_WINDOW_DISPATCH_FLAG  0x400

/* Redraw the area of the battle command menu window. In menu state 2 the area
 * is 6 tiles narrower and starts 3 tiles further right. */
static void redraw_command_menu_window(Rec_redraw_command_menu_window_menu *menu) {
    u32 trim = (menu->unk_0C == MENU_STATE_NARROW) ? NARROW_COLUMN_SHIFT : 0;

    call_call_sub_3005EBA(7 + (trim >> 1), 2, 3, 0, 0x11 - trim, 2);
    call_flags_clearBits_20352C4_801BEC2(COMMAND_WINDOW_CLEARED_FLAG);

    /* Only the full-width window needs the extra update, and only mid-battle */
    if (call_battle_isBattleOver().r0 != 1 && trim == 0)
        call_dispatch_801DA48_battle_redrawCommandMenuWindow_801E1A4(COMMAND_WINDOW_DISPATCH_FLAG);
}

/* battle_redrawCommandMenuWindow_801E1A4(r5 = menu struct); r4 and r5 are preserved */
Next battle_redrawCommandMenuWindow_801E1A4(void) {
    u32 saved_r4 = R4;
    u32 menu = R5;
    redraw_command_menu_window(G(Rec_redraw_command_menu_window_menu, menu));
    R4 = saved_r4;
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── drawWindowBackdrop_801E1E4 ── */
/* drawWindowBackdrop_801E1E4: redraw the backdrop strip of an on-screen window object.
 * r5 points at the owning object; the byte at +0xC selects the layout:
 *   2          -> narrow strip, and the dispatcher is NOT notified
 *   anything   -> dispatcher gets flag 0x400 first, then the full-width strip
 * Afterwards bit 0x100 is set in the flag word kept for the struct at
 * 0x2035280 (marks the background as drawn/dirty). */

/* register form: calls dispatch_801DACC outside this file, which has no typed C interface yet.
 * r4-r6 are put back afterwards: the original keeps them in a single push/pop
 * frame for its whole body, so their entry values must cross every guest call. */
static void dispatch_notify(u32 flags) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = flags;
    GUEST_CALL(dispatch_801DACC);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet.
 * Its last two operands (j_size, i_size) travel in r4/r5 rather than on the
 * stack, so r4-r6 are restored around the call exactly the way the original's
 * push {r4-r6} ... pop {r4-r6} frame does. */
static void copy_background_tiles_sub_801E1E4(u32 j, u32 i, u32 tile_block_32x32,
                                  const u16 *tile_ids, u32 j_size, u32 i_size) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = j;
    R1 = i;
    R2 = tile_block_32x32;
    R3 = (u32)tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
}

/* register form: calls flagSetBits_eStruct2035280_801BEB8 outside this file, which has no typed C interface yet.
 * It leaves r3-r6 alone, and being the final guest call of the function, its
 * leftovers in r0-r3 and lr are precisely the outputs callers observe. */
static void set_flag_bits_sub_801E1E4(u32 bits) {
    R0 = bits;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
}

/* Draw the two-row backdrop strip for the window object at `self`.
 *
 * State byte +0xC == 2 keeps the narrow strip: 8 tiles wide starting at
 * column 11, tile table windowBackdropNarrowTileIds_801EE58. Any other value first hands flag 0x400
 * to dispatch_801DACC, then draws the full 17-tile strip from column 7 with
 * tile table windowBackdropFullTileIds_801EE14. Either way, finish by setting bit 0x100 in the
 * flag word of the struct at 0x2035280. */
static void draw_window_backdrop(Rec_draw_window_backdrop_self *self) {
    const u16 *tile_ids;
    u32 tiles_cut = 9;               /* narrow layout drops 9 of the 17 tiles */

    if (self->unk_0C != 2) {
        tiles_cut = 0;               /* full-width layout */
        dispatch_notify(1u << 10);   /* flag 0x400 */
        tile_ids = (const u16 *)A_windowBackdropFullTileIds_801EE14;
    } else {
        tile_ids = (const u16 *)A_windowBackdropNarrowTileIds_801EE58;
    }

    copy_background_tiles_sub_801E1E4(7 + tiles_cut / 2,  /* left edge column j    */
                          2,                  /* top edge row i        */
                          3,                  /* which 32x32 tile block */
                          (u16 *)tile_ids,
                          17 - tiles_cut,     /* width in tiles        */
                          2);                 /* height in tiles       */

    set_flag_bits_sub_801E1E4(1u << 8);          /* bit 0x100 */
}

/* drawWindowBackdrop_801E1E4(r5 = window object) -> r0-r3 and lr carry the last callee's
 * leftovers; r4-r12 are returned unchanged. */
Next drawWindowBackdrop_801E1E4(void) {
    draw_window_backdrop(G(Rec_draw_window_backdrop_self, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_DrawMessageMode_801E228 ── */
/* register form: calls dispatch_801DACC outside this file, which has no typed C interface yet */
static void call_dispatch_801DACC(u32 flags) {
    R0 = flags;
    GUEST_CALL(dispatch_801DACC);
}

/* register form: calls renderTextGfx_8045F8C outside this file, which has no typed C interface yet */
static void call_renderTextGfx_8045F8C(u32 text, u32 a1, u32 dest, u32 attr) {
    R0 = text;
    R1 = a1;
    R2 = dest;
    R3 = attr;
    R4 = 0x11;
    R5 = 1;
    R6 = A_dword_86B7AE0;
    R7 = 0;
    GUEST_CALL(renderTextGfx_8045F8C);
}

/* register form: calls eStruct2035280_SetRequestBits_801BECC outside this file, which has no typed C interface yet */
static void call_eStruct2035280_SetRequestBits_801BECC(u32 bits) {
    R0 = bits;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
}

/* register form: calls dispatch_801DA48 outside this file, which has no typed C interface yet */
static void call_dispatch_801DA48(u32 bits) {
    R0 = bits;
    GUEST_CALL(dispatch_801DA48);
}

/* preserved are passed in and returned so the adapter can restore guest R4-R7 on exit. */
static u32 sub_801E228_logic(u32 mode, u32 r4_in, u32 r5_in, u32 r6_in, u32 r7_in) {
    if (mode == 2)
        mode = 0x13;

    u32 const bit8 = 1u << 8;

    if (LD32(A_eStruct2035280 + 0x40) & bit8)
        call_dispatch_801DACC(bit8);

    ST8(A_eStruct2035280 + 0xB, 0x3C);
    ST8(A_eStruct2035280 + 0xC, 0);

    call_renderTextGfx_8045F8C(A_TextScript86F0374, mode, A_byte_203C4E0, 0x6009560);

    call_eStruct2035280_SetRequestBits_801BECC(bit8);
    call_dispatch_801DA48(bit8);

    /* Mark which preserved reg to restore: pack into a single u32 via a struct out-param? */
    (void)r4_in; (void)r5_in; (void)r6_in; (void)r7_in;
    return 0;
}

Next eStruct2035280_DrawMessageMode_801E228(void) {
    u32 r4_save = R4, r5_save = R5, r6_save = R6, r7_save = R7;
    sub_801E228_logic(R0, r4_save, r5_save, r6_save, r7_save);
    R4 = r4_save;
    R5 = r5_save;
    R6 = r6_save;
    R7 = r7_save;
    RETURN_TO_CALLER();
}

/* ── window_updatePanelTimerAndText_801E270 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result_sub_801E270;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_801E270 call_dispatch_801DACC_sub_801E270(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_801E270){ R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C_sub_801E270(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R3, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_sub_801E270;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_sub_801E270 call_eStruct2035280_SetRequestBits_801BECC_sub_801E270(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_sub_801E270){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_sub_801E270;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_sub_801E270 call_dispatch_801DA48_sub_801E270(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_sub_801E270){ R0, R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Window panel handler for the eStruct2035280 game state.
 *
 * If request bit 8 is pending in the state dword at offset 0x40 and the
 * "visible" flag byte (offset 0xC) is still nonzero (panel not yet
 * dismissed), dispatch the open request first.  On every path except the
 * early bail-out, set the panel timer byte to 0x3C, mark visible, render
 * the script text into the window VRAM region, register the request bit,
 * and dispatch the display update.
 *
 * Returns 0 on the early bail-out, else the final r0 from dispatch_801DA48. */
static u32 handle_window_panel(void) {

    /* Check if engine request bit 8 (0x100) is pending */
    if (LD32(A_eStruct2035280 + 0x40) & (1u << 8)) {
        /* If the visible flag is already cleared, the panel was dismissed – bail */
        if (LD8(A_eStruct2035280 + 0xC) == 0)
            return 0;
        /* Notify the engine that the window-open request was processed */
        call_dispatch_801DACC_sub_801E270(1u << 8);
    }

    /* Set the panel countdown timer (byte_203528B) and re-mark as visible */
    ST8(A_eStruct2035280 + 0xB, 0x3C);
    ST8(A_eStruct2035280 + 0xC, 1);

    /* Render text script 86F0374 into the window VRAM area at 0x6009560 */
    call_renderTextGfx_8045F8C_sub_801E270(A_TextScript86F0374,  /* source text       */
                               0xE,                  /* render kind       */
                               A_byte_203C4E0,       /* glyph output buf  */
                               0x6009560,            /* VRAM tile dest    */
                               0x11,                 /* palette index     */
                               1,                    /* tile row count    */
                               A_dword_86B7AE0,      /* tile pattern src  */
                               0);                   /* layer (BG0)       */

    /* Register the window request bit in the engine request structure */
    call_eStruct2035280_SetRequestBits_801BECC_sub_801E270(1u << 8);

    /* Dispatch the display update – its r0 is the function's final result */
    return call_dispatch_801DA48_sub_801E270(1u << 8).r0;
}

/* window_updatePanelTimerAndText_801E270() – window panel update, called from the main loop.
 * Preserves r4-r7 (the original push/pop); outputs r0, r2, r5, r7,
 * r8-r12 from the final dispatch call. */
Next window_updatePanelTimerAndText_801E270(void) {
    u32 sv4 = R4, sv5 = R5, sv6 = R6, sv7 = R7;
    u32 result = handle_window_panel();
    R0 = result;
    R4 = sv4;
    R5 = sv5;
    R6 = sv6;
    R7 = sv7;
    RETURN_TO_CALLER();
}

/* ── sub_801E2BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result_sub_801E2BA;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_801E2BA call_dispatch_801DACC_sub_801E2BA(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_801E2BA){ R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result_sub_801E2BA;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_sub_801E2BA call_renderTextGfx_8045F8C_sub_801E2BA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_sub_801E2BA){ R3, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_sub_801E2BA;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_sub_801E2BA call_eStruct2035280_SetRequestBits_801BECC_sub_801E2BA(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_sub_801E2BA){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_sub_801E2BA;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_sub_801E2BA call_dispatch_801DA48_sub_801E2BA(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_sub_801E2BA){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

static void show_timed_message(u32 value) {
    const u32 request = 1u << 8;
    const u32 state = A_eStruct2035280;

    if (LD32(state + 0x40) & request) {
        /* A type 0 message cannot be interrupted. */
        if (LD8(state + 0xC) == 0)
            return;
        call_dispatch_801DACC_sub_801E2BA(request);
    }

    ST8(state + 0xB, 60);
    ST8(state + 0xC, 2);

    S200A220 *messageData = eToolkit.Unk200a220_Ptr;
    messageData->Unk_08 = value;

    u32 script = value != 0 ? 0xF : 0x10;
    call_renderTextGfx_8045F8C_sub_801E2BA(A_TextScript86F0374, script,
                                A_byte_203C4E0, 0x06009560,
                                10, 1, A_dword_86B7AE0, 0);

    call_eStruct2035280_SetRequestBits_801BECC_sub_801E2BA(request);
    call_dispatch_801DA48_sub_801E2BA(request);
}

Next sub_801E2BA(void) {
    u32 value = R0, saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    show_timed_message(value);
    R0 = value;
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── sub_801E35A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool v; } call_call_sub_3005EBA_result_sub_801E35A;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_801E35A call_call_sub_3005EBA_sub_801E35A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_801E35A){ R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_eStruct2035280_801BED6_result_sub_801E35A;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_sub_801E35A call_flags_clearBits_eStruct2035280_801BED6_sub_801E35A(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_sub_801E35A){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

static void update_and_clear_flag_11(void) {
    call_call_sub_3005EBA_sub_801E35A(11, 0, 3, 0, 8, 2);
    call_flags_clearBits_eStruct2035280_801BED6_sub_801E35A(1u << 11);
}

Next sub_801E35A(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    update_and_clear_flag_11();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_drawBgTilesSetDrawnFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_CopyBackgroundTiles_result_ow_drawBgTilesSetDrawnFlag;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_ow_drawBgTilesSetDrawnFlag call_CopyBackgroundTiles_ow_drawBgTilesSetDrawnFlag(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_ow_drawBgTilesSetDrawnFlag){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_ow_drawBgTilesSetDrawnFlag;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_ow_drawBgTilesSetDrawnFlag call_flagSetBits_eStruct2035280_801BEB8_ow_drawBgTilesSetDrawnFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_ow_drawBgTilesSetDrawnFlag){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Draw the 8x2 overworld tilemap patch and mark it as drawn. */
static void draw_bg_tiles_and_set_drawn_flag(void) {
    call_CopyBackgroundTiles_ow_drawBgTilesSetDrawnFlag(11, 0, 3, A_owBgTilemapPatchA_801EE78, 8, 2);
    call_flagSetBits_eStruct2035280_801BEB8_ow_drawBgTilesSetDrawnFlag(1u << 11);
}

Next ow_drawBgTilesSetDrawnFlag(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_bg_tiles_and_set_drawn_flag();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── req_sendTextScriptGfx800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result_req_sendTextScriptGfx800;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_req_sendTextScriptGfx800 call_renderTextGfx_8045F8C_req_sendTextScriptGfx800(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_req_sendTextScriptGfx800){ R3, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_req_sendTextScriptGfx800;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_req_sendTextScriptGfx800 call_eStruct2035280_SetRequestBits_801BECC_req_sendTextScriptGfx800(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_req_sendTextScriptGfx800){ R1, R2 };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_req_sendTextScriptGfx800;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_req_sendTextScriptGfx800 call_dispatch_801DA48_req_sendTextScriptGfx800(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_req_sendTextScriptGfx800){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Render the selected text and dispatch its graphics update. */
static void send_text_script_gfx(u32 textIndex) {
    const u32 requestBit = 0x800;

    call_renderTextGfx_8045F8C_req_sendTextScriptGfx800(A_TextScript86F0374, textIndex + 3,
                               A_byte_203C4E0, 0x06009560,
                               8, 1, A_dword_86B7AE0, 0);
    call_eStruct2035280_SetRequestBits_801BECC_req_sendTextScriptGfx800(requestBit);
    call_dispatch_801DA48_req_sendTextScriptGfx800(requestBit);
}

Next req_sendTextScriptGfx800(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    send_text_script_gfx(R0);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_801E3C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_call_sub_3005EBA_result_sub_801E3C4;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_801E3C4 call_call_sub_3005EBA_sub_801E3C4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_801E3C4){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_sub_801E3C4;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801E3C4 call_flags_clearBits_20352C4_801BEC2_sub_801E3C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801E3C4){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

static void clear_battle_display_region(void) {
    call_call_sub_3005EBA_sub_801E3C4(11, 16, 3, 0, 8, 2);
    call_flags_clearBits_20352C4_801BEC2_sub_801E3C4(0x100000);
}

Next sub_801E3C4(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    clear_battle_display_region();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_drawBackgroundTilePatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_CopyBackgroundTiles_result_ow_drawBackgroundTilePatch;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_ow_drawBackgroundTilePatch call_CopyBackgroundTiles_ow_drawBackgroundTilePatch(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_ow_drawBackgroundTilePatch){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_ow_drawBackgroundTilePatch;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_ow_drawBackgroundTilePatch call_flagSetBits_eStruct2035280_801BEB8_ow_drawBackgroundTilePatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_ow_drawBackgroundTilePatch){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Draw the 8x2 overworld tile patch and mark the background for refresh. */
static void draw_background_tile_patch(void) {
    call_CopyBackgroundTiles_ow_drawBackgroundTilePatch(11, 16, 3, A_owBgTilemapPatchB_801EF10, 8, 2);
    call_flagSetBits_eStruct2035280_801BEB8_ow_drawBackgroundTilePatch(0x100000);
}

Next ow_drawBackgroundTilePatch(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    draw_background_tile_patch();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_hudDrawTextScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result_battle_hudDrawTextScript;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_battle_hudDrawTextScript call_renderTextGfx_8045F8C_battle_hudDrawTextScript(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_battle_hudDrawTextScript){ R3, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_hudDrawTextScript;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_hudDrawTextScript call_eStruct2035280_SetRequestBits_801BECC_battle_hudDrawTextScript(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_hudDrawTextScript){ R1, R2 };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_battle_hudDrawTextScript;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_hudDrawTextScript call_dispatch_801DA48_battle_hudDrawTextScript(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_hudDrawTextScript){ R2, R3, R8, R9, R10, R11, R12 };
}

static void draw_hud_text_script(void) {
    const u32 requestBit = 1u << 20;

    ST16(A_eStruct2035280 + 0x32, 0x32);

    /* Render script 0x12 into the battle HUD tiles. */
    call_renderTextGfx_8045F8C_battle_hudDrawTextScript(A_TextScript86F0374, 0x12,
                               A_byte_203C4E0, 0x60098E0,
                               10, 1, A_dword_86B7AE0, 0);

    call_eStruct2035280_SetRequestBits_801BECC_battle_hudDrawTextScript(requestBit);
    call_dispatch_801DA48_battle_hudDrawTextScript(requestBit);
}

Next battle_hudDrawTextScript(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    draw_hud_text_script();
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_801E44C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool v; } call_call_sub_3005EBA_result_sub_801E44C;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_801E44C call_call_sub_3005EBA_sub_801E44C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_801E44C){ R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_sub_801E44C;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801E44C call_flags_clearBits_20352C4_801BEC2_sub_801E44C(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801E44C){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Bit cleared in the flag word handled by flags_clearBits_20352C4_801BEC2. */
#define SUB_801E44C_FLAG (1u << 12)

/* Flags the function leaves for its caller (C is always clear). */
typedef struct {
    bool v;     /* left by sub_3005EBA */
    bool z, n;  /* left by the flag clear */
} Sub801E44CFlags;

/* Run sub_3005EBA on a fixed block (apparently position (0x13, 4), size 0xB x 2),
 * then clear flag 0x1000. */
static Sub801E44CFlags refresh_block_and_clear_flag(void) {
    Sub801E44CFlags flags;
    flags.v = call_call_sub_3005EBA_sub_801E44C(0x13, 4, 3, 0, 0xB, 2).v;

    call_flags_clearBits_20352C4_801BEC2_result_sub_801E44C cleared =
        call_flags_clearBits_20352C4_801BEC2_sub_801E44C(SUB_801E44C_FLAG);
    flags.z = cleared.z;
    flags.n = cleared.n;
    return flags;
}

/* sub_801E44C() */
Next sub_801E44C(void) {
    /* r4 and r5 carry arguments to sub_3005EBA, but the caller's values must survive. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    Sub801E44CFlags flags = refresh_block_and_clear_flag();
    R4 = saved_r4;
    R5 = saved_r5;
    /* C clear, V as recorded: 0x7FFFFFFF + 1 overflows without carry, 0 + 0 does neither. */
    SET_FLAGS_ADD((u32)flags.v * 0x7FFFFFFFu, (u32)flags.v);
    /* Then N and Z as recorded; this keeps C and V. */
    SET_FLAGS_NZ(((u32)flags.n << 31) | (u32)!flags.z);
    RETURN_TO_CALLER();
}

/* ── sub_801E468 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E468;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E468 call_flagSetBits_eStruct2035280_801BEB8_sub_801E468(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E468){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* flagSetBits_eStruct2035280_801BEB8 takes a bit mask; this is bit 12. */
#define STRUCT2035280_FLAG_BIT12 (1u << 12)

/* Set flag bit 12 in eStruct2035280. */
static void set_struct2035280_flag_bit12(void) {
    call_flagSetBits_eStruct2035280_801BEB8_sub_801E468(STRUCT2035280_FLAG_BIT12);
}

/* register form: the original's `lsl` leaves carry clear without writing V. SET_FLAGS_ADD and
 * SET_FLAGS_CMP also overwrite V, and SET_FLAGS_NZ cannot set carry, so carry is written alone. */
/* sub_801E468() -> r0 = the mask, r1/r2 and N/Z as flagSetBits leaves them, carry clear */
Next sub_801E468(void) {
    cpu.c = 0; /* carry out of building the mask; flagSetBits keeps it */
    set_struct2035280_flag_bit12();
    RETURN_TO_CALLER();
}

/* ── battle_setHudVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_battle_setHudVariant(u32 list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, list));
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_battle_setHudVariant(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_battle_setHudVariant;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_setHudVariant call_dispatch_801DA48_battle_setHudVariant(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_setHudVariant){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* battle_setHudVariant (0801E474): select a HUD variant.
 * Stores the variant index, queues that variant's GFX transfer list,
 * marks the HUD state byte, then requests and dispatches the update. */

#define HUD_VARIANT_BYTE_OFFSET 0xB  /* variant index byte inside eStruct2035280 (byte_203528B) */
#define HUD_STATE_IDLE_BYTE     0x3F /* value written to byte_2035280 before the requests */
#define HUD_REQUEST_BITS        0x1000 /* 1 << 12 */

static void set_hud_variant(u32 variant) {
    u32 gfx_list;

    ST8(A_eStruct2035280 + HUD_VARIANT_BYTE_OFFSET, variant);

    /* Each variant indexes a 4-byte pointer in the table of GFX transfer lists. */
    gfx_list = off_801E4A0[variant];
    call_QueueGFXTransfersInList_battle_setHudVariant(gfx_list);

    ST8(A_eStruct2035280, HUD_STATE_IDLE_BYTE);

    call_eStruct2035280_SetRequestBits_801BECC_battle_setHudVariant(HUD_REQUEST_BITS);
    call_dispatch_801DA48_battle_setHudVariant(HUD_REQUEST_BITS);
}

/* battle_setHudVariant(r0 = variant) */
Next battle_setHudVariant(void) {
    set_hud_variant(R0);
    RETURN_TO_CALLER();
}

/* ── sub_801E4B0 ── */
/* sub_801E4B0: scan the four u16 slots at +0x28 of the struct passed in r5
 * (0xFF marks the end of the used slots; values above 8 count as 8). Each
 * filled slot is handed to the IWRAM handler call_sub_3005EBA twice - first
 * with mode 0 and a five-word parameter block on the stack, then with mode 3,
 * keeping only the saved slot offset on the stack. Afterwards bit 0x2000 is
 * cleared in the state flag word at 0x20352C4; r0-r3 end up as that flag
 * helper leaves them, exactly like the original. */

#define SLOT_TABLE_OFFSET 0x28   /* four u16 slots in the struct from r5 */
#define SLOT_TABLE_ENTRIES 4
#define SLOT_EMPTY 0xFF

/* register form: calls call_sub_3005EBA outside this file, which has no typed C
 * interface yet. It is invoked twice per slot: besides r0-r3 it is handed
 * further values in r4-r6 and reads a parameter block that the original builds
 * by hand on the guest stack, with the slot offset saved just above that block
 * so the second call finds it as its only stack word - so the whole call
 * sequence, including the SP pushes, is staged here. */
static void dispatch_slot_pair(u32 pos, u32 slot_offset, u32 level, u32 slot_addr) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;

    SP -= 24;                        /* parameter block plus saved slot offset */
    ST32(SP, pos);
    ST32(SP + 4, slot_offset);
    ST32(SP + 8, 0);
    ST32(SP + 12, level + 1);
    ST32(SP + 16, 2);
    ST32(SP + 20, slot_offset);

    R0 = pos;                        /* first call: mode 0 */
    R1 = slot_offset;
    R2 = 0;
    R3 = 0;
    R4 = level + 1;
    R5 = 2;
    R6 = slot_addr;
    GUEST_CALL(call_sub_3005EBA);

    SP += 20;                        /* drop the block, keep the saved offset */
    R0 = pos;                        /* second call: mode 3 */
    R1 = slot_offset;
    R2 = 3;
    R3 = 0;
    R4 = level + 1;
    R5 = 2;
    R6 = slot_addr;
    GUEST_CALL(call_sub_3005EBA);

    SP += 4;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
}

/* register form: calls flags_clearBits_20352C4_801BEC2 outside this file,
 * which has no typed C interface yet. */
static void clear_state_flag_bits(u32 bits) {
    R0 = bits;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
}

/* Fire the handler for every filled slot of the table, then clear the flag
 * bit that gates this whole feature. */
static void run_slot_table(u32 owner) {
    u32 slot_addr = owner + SLOT_TABLE_OFFSET;
    for (u32 slot_offset = 0; slot_offset < SLOT_TABLE_ENTRIES * 2;
         slot_offset += 2, slot_addr += 2) {
        u32 value = LD16(slot_addr);
        if (value == SLOT_EMPTY)
            break;                   /* first unused slot ends the scan */
        u32 level = value;
        if (level >= 9)
            level = 8;               /* slot values are meant to stay in 0..8 */
        dispatch_slot_pair(0x1D - level, slot_offset, level, slot_addr);
    }
    clear_state_flag_bits(1u << 13);
}

/* sub_801E4B0(r5 = owner struct; lr is the return address, r10 passes through,
 * r0-r3 are whatever the flag helper last left in them). */
Next sub_801E4B0(void) {
    run_slot_table(R5);
    RETURN_TO_CALLER();
}

/* ── submenuDrawHpGauges ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7; } call_CopyBackgroundTiles_result_submenuDrawHpGauges;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_submenuDrawHpGauges call_CopyBackgroundTiles_submenuDrawHpGauges(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_submenuDrawHpGauges){ R3, R5, R6, R7 };
}

typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_submenuDrawHpGauges;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_submenuDrawHpGauges call_flagSetBits_eStruct2035280_801BEB8_submenuDrawHpGauges(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_submenuDrawHpGauges){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define HP_GAUGE_SLOTS_OFFSET 0x28   /* u16 gauge lengths in the submenu struct */
#define HP_GAUGE_SLOTS        4
#define HP_GAUGE_LIST_END     0xFF
#define HP_GAUGE_MAX_LENGTH   8

#define HP_GAUGE_CAP_TOP      0xD1D6
#define HP_GAUGE_CAP_BOTTOM   0xD1D7
#define HP_GAUGE_BODY_TOP     0xD1D8
#define HP_GAUGE_BODY_BOTTOM  0xD1D9

/* Build a two-row gauge tilemap. Lengths up to 8 get an end cap followed by
 * `length` body tiles per row; longer ones are 9 body tiles with no cap. */
static void build_hp_gauge_tiles(u32 tiles, u32 length) {
    u32 top = tiles;
    u32 bottom;
    u32 body_count;

    if (length > HP_GAUGE_MAX_LENGTH) {
        body_count = HP_GAUGE_MAX_LENGTH + 1;
        bottom = tiles + body_count * 2;
    } else {
        body_count = length;
        bottom = tiles + (length + 1) * 2;
        ST16(top, HP_GAUGE_CAP_TOP);
        ST16(bottom, HP_GAUGE_CAP_BOTTOM);
        top += 2;
        bottom += 2;
    }

    for (u32 i = 0; i < body_count; i++) {
        ST16(top + i * 2, HP_GAUGE_BODY_TOP);
        ST16(bottom + i * 2, HP_GAUGE_BODY_BOTTOM);
    }
}

/* Draw the submenu's HP gauges, right-aligned, one every two tile rows.
 * register form: the tile buffer lives on the guest stack and its address is
 * passed to CopyBackgroundTiles; r4-r7, which that call's arguments and
 * results overwrite, are restored afterwards. */
static void draw_hp_gauges(u32 submenu) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    SP -= 20 + 0x28;                 /* saved registers + tile buffer */
    u32 tiles = SP;

    for (u32 slot = 0; slot < HP_GAUGE_SLOTS; slot++) {
        Rec_draw_hp_gauges_entry *entry = G(Rec_draw_hp_gauges_entry, submenu + HP_GAUGE_SLOTS_OFFSET + slot * 2);
        u32 length = LD16((u32)(uintptr_t)entry);

        if (length == HP_GAUGE_LIST_END)
            break;
        if (length == 0)
            continue;

        build_hp_gauge_tiles(tiles, length);

        /* the on-screen width is taken from the low byte of the entry */
        u32 shown = LD8((u32)(uintptr_t)entry);
        if (shown > HP_GAUGE_MAX_LENGTH)
            shown = HP_GAUGE_MAX_LENGTH;

        SP -= 4;
        call_CopyBackgroundTiles_submenuDrawHpGauges(0x1D - shown, slot * 2, 3, tiles, shown + 1, 2);
        SP += 4;
    }

    call_flagSetBits_eStruct2035280_801BEB8_submenuDrawHpGauges(1 << 13);

    SP += 20 + 0x28;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* submenuDrawHpGauges(r5 = submenu struct) */
Next submenuDrawHpGauges(void) {
    draw_hp_gauges(R5);
    RETURN_TO_CALLER();
}

/* ── RetrieveAndRenderEnemyVirusNamesInBattle_801E574 ── */
/* One rendered name, as returned by selectVirusOrNaviNamesAndWhich_800EC56 in
 * r0/r1: the text script holding the name, and which variant of the name to draw. */
typedef struct {
    u32 text_script;
    u32 name_variant;
} VirusNameText;

/* register form: calls LoadVirusNameIDsForUpToFourSlots_800A998 outside this file, which has no typed C interface yet */
static u32 load_virus_name_ids(u32 name_id_arr) {
    R0 = name_id_arr;
    R4 = name_id_arr; /* the original holds the slot array pointer in r4 across this call */
    GUEST_CALL(LoadVirusNameIDsForUpToFourSlots_800A998);
    return R0;
}

ChipNameSelection select_chip_name_table(u32 selector);
/* generated wrapper: selectVirusOrNaviNamesAndWhich_800EC56 calls its typed function select_chip_name_table directly (C values, no guest registers) */
static inline VirusNameText call_select_virus_or_navi_name(u32 name_id) {
    VirusNameText name;
    ChipNameSelection result = select_chip_name_table(name_id);
    name.text_script = result.textScript;
    name.name_variant = result.chipIndex;
    return name;
}

/* register form: calls renderTextGfx_8045F8C outside this file, which has no typed C interface yet */
static u32 render_virus_name_text(u32 text_script, u32 name_variant, u32 text_dst, u32 gfx_dst, u32 font_gfx) {
    R0 = text_script;
    R1 = name_variant;
    R2 = text_dst;
    R3 = gfx_dst;
    R4 = 9;       /* name box is nine tiles wide */
    R5 = 1;
    R6 = font_gfx;
    R7 = 0;
    GUEST_CALL(renderTextGfx_8045F8C);
    return R0;
}

/* register form: calls dispatch_801DA48 outside this file, which has no typed C interface yet.
 * Runs inside the entry frame the original still has pushed ({r4,r5,r7,lr}, done by the
 * caller of this helper); dispatch leaves an SP-derived pointer in r3 and its own r2/r3/r6.
 * The original pops r4/r5/r7 right after this call, so the helper restores them here. */
static void dispatch_name_gfx_update(u32 event, u32 stride, u32 text_dst_end, u32 gfx_dst_end,
                                     u32 slot_ptr_end, u32 font_gfx, u32 last_written,
                                     u32 entry_r4, u32 entry_r5, u32 entry_r7) {
    R0 = event;
    R1 = stride;
    R2 = text_dst_end;
    R3 = gfx_dst_end;
    R4 = slot_ptr_end;
    R6 = font_gfx;
    R7 = last_written;
    GUEST_CALL(dispatch_801DA48);
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
}

/* Fill the four enemy virus name slots for the current battle, render each name into its
 * own 0x240-byte slice of the text buffer (byte_203EBA0) and tile buffer (0x600BB40), and
 * hand the buffers to the VRAM update dispatcher.
 * The caller's r4/r5/r7 pass through unchanged; r2/r3/r6 end up as dispatch_801DA48 left them. */
static void retrieve_and_render_enemy_virus_names(u32 entry_r4, u32 entry_r5, u32 entry_r7, u32 entry_lr) {
    /* register form: the original's entry push {r4,r5,r7,lr} stays live until the final
     * dispatch_801DA48 call (and every callee in between), and dispatch leaves an
     * SP-derived pointer in r3 — so the frame must exist in guest memory, not just in C. */
    SP -= 16;
    ST32(SP + 0, entry_r4);
    ST32(SP + 4, entry_r5);
    ST32(SP + 8, entry_r7);
    ST32(SP + 12, entry_lr);

    u16 *name_id_arr = G(u16, A_eStruct2035280 + oStruct2035280_VirusNameIdxU16Arr);

    /* Mark all four slots empty (0xFF = no name) before asking the battle state
     * which viruses are actually present. */
    ST16((u32)(uintptr_t)name_id_arr + 0, 0xFF);
    ST16((u32)(uintptr_t)name_id_arr + 2, 0xFF);
    ST16((u32)(uintptr_t)name_id_arr + 4, 0xFF);
    ST16((u32)(uintptr_t)name_id_arr + 6, 0xFF);

    u32 slot_count = load_virus_name_ids((u32)(uintptr_t)name_id_arr);

    u32 text_dst = A_byte_203EBA0;
    u32 gfx_dst = 0x600BB40;
    u32 slot_ptr = (u32)(uintptr_t)name_id_arr;
    u32 last_written = 0;
    u32 remaining = slot_count;

    do {
        u32 name_id = LD16(slot_ptr);
        VirusNameText name = call_select_virus_or_navi_name(name_id);
        last_written = render_virus_name_text(name.text_script, name.name_variant,
                                              text_dst, gfx_dst, A_dword_86B7AE0);
        /* Remember the drawn name's id in the slot it was read from. */
        ST16(slot_ptr, last_written);
        slot_ptr += 2;
        text_dst += 0x240;
        gfx_dst += 0x240;
    } while (--remaining != 0);

    /* 0x2000 (bit 13) tells the dispatcher to upload the freshly rendered name tiles. */
    dispatch_name_gfx_update(0x2000, 0x240, text_dst, gfx_dst, slot_ptr, A_dword_86B7AE0,
                             last_written, entry_r4, entry_r5, entry_r7);

    SP += 16;
}

Next RetrieveAndRenderEnemyVirusNamesInBattle_801E574(void) {
    retrieve_and_render_enemy_virus_names(R4, R5, R7, LR);
    /* r2/r3/r6 already hold dispatch_801DA48's results and r8-r12 pass through untouched. */
    RETURN_TO_CALLER();
}

/* ── flags_clearBit14Thunk_801E5E0 ── */
/* Result of clearing flag bits: the mask that was passed in, plus the two
 * values the flag-clearing routine leaves behind. */
typedef struct {
    u32 mask;
    u32 flags_after;
    u32 secondary;
} ClearBitsResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline ClearBitsResult call_clear_flag_bits_raw_flags_clearBit14Thunk_801E5E0(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (ClearBitsResult){ mask, A_eStruct2035280, result };
}

/* Clears bit 14 (0x4000) in the flag word and returns the routine's results. */
static ClearBitsResult clear_flag_bit_14(void) {
    return call_clear_flag_bits_raw_flags_clearBit14Thunk_801E5E0(1u << 14);
}

/* flags_clearBit14Thunk_801E5E0(lr) -> r0 r1 r2: clears bit 14 of the flag word and returns. */
Next flags_clearBit14Thunk_801E5E0(void) {
    ClearBitsResult res = clear_flag_bit_14();
    R0 = res.mask;
    R1 = res.flags_after;
    R2 = res.secondary;
    RETURN_TO_CALLER();
}

/* ── flags_setBit14Thunk_801E5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first_result, updated_flags; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E5EC;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E5EC call_flagSetBits_eStruct2035280_801BEB8_sub_801E5EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E5EC){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Flag bit 14 (0x4000) of the flag word in eStruct2035280. */
#define FLAG_BIT_14 0x4000

/* The two results of the flagSetBits_eStruct2035280_801BEB8 call that this function passes through. */
typedef struct {
    u32 first_result;
    u32 updated_flags;
} FlagSetBitsResult;

/* Sets FLAG_BIT_14 via flagSetBits_eStruct2035280_801BEB8 and passes on its two results.
 * The other registers are left as the callee leaves them. */
static FlagSetBitsResult set_flag_bit_14(void) {
    call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E5EC res =
        call_flagSetBits_eStruct2035280_801BEB8_sub_801E5EC(FLAG_BIT_14);
    FlagSetBitsResult out;
    out.first_result = res.first_result;
    out.updated_flags = res.updated_flags;
    return out;
}

/* flags_setBit14Thunk_801E5EC: tail-style call that sets flag bit 14, then returns to the caller.
 * Outputs: the two results from the callee; the other registers are left as the callee leaves them. */
Next flags_setBit14Thunk_801E5EC(void) {
    FlagSetBitsResult res = set_flag_bit_14();
    R1 = res.first_result;
    R2 = res.updated_flags;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneStart_801E5F8 ── */
/* ------------------------------------------------------------------ *
 * Battle scene start-up (battle_initSceneStart_801E5F8)
 *
 * Resets the per-battle work area at eStruct2035280 and hands control
 * to the scene dispatcher: the navi-status fields are cleared, the
 * "special rule" flag byte_203529E is decided from the battle effects,
 * the battle mode and a helper check, and then request bit 0x4000 is
 * raised and dispatched.
 * ------------------------------------------------------------------ */

#define SCENE_REQUEST_BIT       (1u << 14) /* 0x4000: (re)start the battle scene */
#define EFFECTS_NO_SPECIAL_RULE 0x200000   /* effects bit that forces the plain path */

/* ---- register-form helpers for game functions with no typed C interface yet ---- */

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_read_battle_effects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_read_battle_mode(void) {
    return get_battle_mode();
}

u32 check_gate_flag(void);
/* generated wrapper: eventFlag1720IsSet_813BF1C calls its typed function check_gate_flag directly (C values, no guest registers) */
static inline u32 call_sub_813BF1C_result_zero(void) {
    u32 result = check_gate_flag();
    return (result == 0);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_set_request_bits(u32 bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(bits);
}

/* register form: calls dispatch_801DA48 outside this file, which has no typed C interface yet */
static void dispatch_request(u32 bits) {
    R0 = bits;
    GUEST_CALL(dispatch_801DA48);
}

/* Battle modes 1-5 and 8 (the multiplayer / special battle modes) skip the
 * extra rule check and always take the plain path. */
static u32 mode_forces_plain_path(u32 mode) {
    return (mode >= 1 && mode <= 5) || mode == 8;
}

/* Reset the battle state block and start the battle scene. */
void init_battle_scene_battle_initSceneStart_801E5F8(void) {

    ST8(A_eStruct2035280 + 0x12, 0x00);          /* byte_2035292 */
    ST8(A_eStruct2035280 + 0x13, 0xFF);          /* byte_2035293 */
    eStruct2035280.NaviStatusGfxIdx = 0xFF;          /* eStruct2035280_NaviStatusGfxIdx17 */
    ST8(A_eStruct2035280 + 0x15, 0xFF);          /* byte_2035295 */
    ST16(A_eStruct2035280 + 0x38, 0x78);         /* word_20352B8 */

    /* byte_203529E becomes 1 only when none of the "plain battle" conditions
     * hold: the effects bit being set, a special battle mode, or the
     * eventFlag1720IsSet_813BF1C check answering zero each force it to 0.  The checks must
     * run in this order and stop as soon as one succeeds (they have side
     * effects), so each is nested instead of merged into one condition. */
    u32 special_rule = 0;
    if ((call_read_battle_effects() & EFFECTS_NO_SPECIAL_RULE) == 0) {
        u32 mode = call_read_battle_mode();
        if (!mode_forces_plain_path(mode)) {
            if (!call_sub_813BF1C_result_zero())
                special_rule = 1;
        }
    }
    ST8(A_eStruct2035280 + 0x1E, special_rule);  /* byte_203529E */

    call_set_request_bits(SCENE_REQUEST_BIT);
    dispatch_request(SCENE_REQUEST_BIT);
}

/* battle_initSceneStart_801E5F8() -> r2..r12 all pass through unchanged (r4/r5 are saved and
 * restored by the original's push/pop, the rest are never touched); the
 * flags and r0/r1/lr are clobbers. */
Next battle_initSceneStart_801E5F8(void) {
    init_battle_scene_battle_initSceneStart_801E5F8();
    RETURN_TO_CALLER();
}

/* ── battle_clearHudFlag ── */
/* The HUD flag byte is at 0x1E of eStruct2035280, which is inside pad_18
 * (pad_18 starts at 0x18), so it is index 6 of that array. */
#define HUD_FLAG_INDEX (0x1E - 0x18)

/* Clear the battle HUD flag. */
void clear_battle_hud_flag(void) {
    eStruct2035280.pad_18[HUD_FLAG_INDEX] = 0;
}

/* battle_clearHudFlag() */
Next battle_clearHudFlag(void) {
    clear_battle_hud_flag();
    RETURN_TO_CALLER();
}

/* ── battle_getEmotionAdjustedBaseValue_801E660 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){ R0, R3, R4, R5, R6 };
}

/* Emotion bonus on the slot's base value (battle_getEmotionAdjustedBaseValue_801E660).
 * Slots 0x0B and 0x0C add 1 when the emotion table entry is 3.
 * Slots 1..10 add 5 when the entry is 2. Other slots add nothing.
 * The bonus depends on the alliance's current emotion, read from the object at +0x48.
 * Returns the adjusted value and the callee's r3 (the original leaves it in r1). */

typedef struct {
    u32 value;
    u32 r1;
} emotion_bonus_result;

static emotion_bonus_result emotion_bonus(u32 slot, Rec_emotion_bonus_object *object) {
    /* Base value for this slot, taken from the lookup table. */
    u32 value = byte_801E700[slot];

    /* Look up the alliance from the object and query its emotion state. */
    u32 alliance = object->unk_48->unk_16;
    call_callPossiblyGetBattleEmotion_8015B54_result emotion =
        call_callPossiblyGetBattleEmotion_8015B54(alliance);

    if (slot == 0x0B || slot == 0x0C) {
        if (byte_801E6F4[emotion.r0] == 3)
            value += 1;
    } else if (slot >= 1 && slot <= 10) {
        if (byte_801E6F4[emotion.r0] == 2)
            value += 5;
    }

    /* The original's pop restores r6 on exit, so the caller's r6 is left unchanged here.
     * Only r0 and r1 are written below. r3 and r5 are left by the wrapper call. */
    return (emotion_bonus_result){ value, emotion.r3 };
}

/* battle_getEmotionAdjustedBaseValue_801E660(r0 = slot, r5 = object) -> r0 = adjusted value, r1 = callee r3 */
Next battle_getEmotionAdjustedBaseValue_801E660(void) {
    emotion_bonus_result out = emotion_bonus(R0, G(Rec_emotion_bonus_object, R5));
    R0 = out.value;
    R1 = out.r1;
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveEmotionPaletteAltEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5; } call_battle_getPlayerEmotionPriorityThunk_8015B5C_result;
/* register form: generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C has no typed C interface yet */
static inline call_battle_getPlayerEmotionPriorityThunk_8015B5C_result call_battle_getPlayerEmotionPriorityThunk_8015B5C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerEmotionPriorityThunk_8015B5C);
    return (call_battle_getPlayerEmotionPriorityThunk_8015B5C_result){ R0, R1, R3, R5 };
}

/* register form: The shared palette resolver pops this entry's saved
 * registers and return address from the guest stack. */
static void prepare_emotion_palette_alt(u32 object, u32 savedR4,
                                        u32 savedR6, u32 returnAddress) {
    SP -= 12;
    ST32(SP, savedR4);
    ST32(SP + 4, savedR6);
    ST32(SP + 8, returnAddress);

    Rec_prepare_emotion_palette_alt_playerData *playerData = G(Rec_prepare_emotion_palette_alt_playerData, LD32(object + 0x48));
    u8 playerIndex = LD8((u32)(uintptr_t)playerData + 0x16);
    call_battle_getPlayerEmotionPriorityThunk_8015B5C(playerIndex);
}

/* register form: Continue in the shared palette resolver, which owns
 * the epilogue and consumes the emotion priority results directly. */
Next battleObject_resolveEmotionPaletteAltEntry(void) {
    prepare_emotion_palette_alt(R5, R4, R6, LR);
    return loc_801E6B2();
}

/* ── battleObject_resolveEmotionPalette_801E6A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5; } call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8 call_callPossiblyGetBattleEmotion_8015B54_battleObject_resolveEmotionPalette_801E6A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8){ R0, R1, R3, R5 };
}

/* Result of the emotion palette lookup: the palette index and the mood, which passes through unchanged. */
typedef struct {
    u32 palette;
    u32 mood;
} EmotionPaletteResult;

/* Palette for a base emotion result, from the ROM table byte_801E6F4. */
static u32 palette_for_result(u32 result) {
    return byte_801E6F4[result];
}

/* Shared tail of battleObject_resolveEmotionPalette_801E6A8 (entered at loc_801E6B2).
 * result:         res0 from callPossiblyGetBattleEmotion (r0)
 * transformation: transformation from callPossiblyGetBattleEmotion (r1)
 * mood:           mood from callPossiblyGetBattleEmotion (r3), passed through */
static EmotionPaletteResult resolve_emotion_palette(u32 result, u32 transformation, u32 mood) {
    EmotionPaletteResult out;
    out.mood = mood;

    /* No transformation: palette comes straight from the result. */
    if (transformation == 0) {
        out.palette = palette_for_result(result);
        return out;
    }

    /* Transformed: start from the per-transformation palette, then adjust it. */
    u32 palette = byte_801E700[transformation];
    if (transformation == 0xB || transformation == 0xC) {
        if (palette_for_result(result) == 3)
            palette += 1;
    } else if (transformation >= 1 && transformation <= 0xA) {
        if (palette_for_result(result) == 2)
            palette += 5;
    }
    out.palette = palette;
    return out;
}

/* Head of battleObject_resolveEmotionPalette_801E6A8: look up the battle object's
 * alliance, ask for its current emotion, then resolve the palette. */
static EmotionPaletteResult resolve_emotion_palette_for_object(Rec_load_beast_outform_gfx_r5 *battleObject) {
    u32 alliance = battleObject->unk_48->Alliance;
    call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8 emotion =
        call_callPossiblyGetBattleEmotion_8015B54_battleObject_resolveEmotionPalette_801E6A8(alliance);
    return resolve_emotion_palette(emotion.r0, emotion.r1, emotion.r3);
}

/* battleObject_resolveEmotionPalette_801E6A8 entry: r5 = battle object.
 * Returns r0 = palette, r1 = mood. */
Next battleObject_resolveEmotionPalette_801E6A8(void) {
    EmotionPaletteResult out = resolve_emotion_palette_for_object(G(Rec_load_beast_outform_gfx_r5, R5));
    R0 = out.palette;
    R1 = out.mood;
    RETURN_TO_CALLER();
}

/* loc_801E6B2 entry: r0, r1, r3 are the callPossiblyGetBattleEmotion results.
 * The caller's {r4,r6,lr} are on the guest stack and are popped here. */
Next loc_801E6B2(void) {
    EmotionPaletteResult out = resolve_emotion_palette(R0, R1, R3);
    R0 = out.palette;
    R1 = out.mood;
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── battle_setNaviStatusGfx_801E71C ── */
/* Store the navi status graphics byte in the battle state struct
 * (eStruct2035280 + 0x12, i.e. byte_2035292). */
void set_navi_status_gfx(u8 status_gfx) {
    ST8(A_eStruct2035280 + 0x12, status_gfx);
}

/* battle_setNaviStatusGfx_801E71C(r0 = status gfx) -> no outputs; r1 is preserved */
Next battle_setNaviStatusGfx_801E71C(void) {
    set_navi_status_gfx((u8)R0);
    RETURN_TO_CALLER();
}

/* ── naviStatus_SetGfxAndStatus_801E724 ── */
/* Stores the navi's graphics index and status, and returns the graphics index
 * that was on display before. If the current index is 0xFF (none), the saved
 * index at +0x15 is used instead. The original also sets the display-index
 * byte at +0x1F to that value. Stores happen in the original's order. */
static u8 set_navi_gfx_and_status(u8 gfx_idx, u8 status) {
    u8 shown_gfx = eStruct2035280.NaviStatusGfxIdx;

    if (shown_gfx == 0xFF)
        shown_gfx = LD8(A_eStruct2035280 + 0x15);

    ST8(A_eStruct2035280 + 0x1F, shown_gfx);
    ST8(A_eStruct2035280 + 0x16, status);
    eStruct2035280.NaviStatusGfxIdx = gfx_idx;
    ST8(A_eStruct2035280 + 0x13, 0xFF);
    return shown_gfx;
}

/* naviStatus_SetGfxAndStatus_801E724(r0 = gfx index, r1 = status) -> r2
 * r5 is not an output: the original pushes and pops it, so the caller's r5 is
 * restored unchanged. Writing R5 here would break that. */
Next naviStatus_SetGfxAndStatus_801E724(void) {
    R2 = set_navi_gfx_and_status((u8)R0, (u8)R1);
    R0 = 0xFF;  /* the original leaves r0 = 0xFF; r0 is a clobber, kept for fidelity */
    RETURN_TO_CALLER();
}

/* ── sub_801E73C ── */
/* Flag bit 15 (mask 0x8000) in the flag word at eStruct2035280+0x44. */
enum { FLAG_BIT15_MASK = 0x8000u };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* FlagWord: r1 after the clear (name guessed); Aux: r2, not identified */
typedef struct { u32 FlagWord, Aux; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_sub_801E73C;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801E73C call_flags_clearBits_20352C4_801BEC2_sub_801E73C(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801E73C){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Clears flag bit 15 in the flag word. The callee's flags and registers are left as it sets them. */
static void clear_flag_bit15(void) {
    call_flags_clearBits_20352C4_801BEC2_sub_801E73C(FLAG_BIT15_MASK);
}

/* sub_801E73C(): no inputs beyond lr. Clears flag bit 15 and returns to the caller. */
Next sub_801E73C(void) {
    clear_flag_bit15();
    RETURN_TO_CALLER();
}

/* ── flags_setBit15_801E748 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 aux_result; u32 flag_word; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E748;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E748 call_flagSetBits_eStruct2035280_801BEB8_sub_801E748(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_sub_801E748){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum { FLAG_MASK_BIT15 = 0x8000 };

/* Sets bit 15 in the flag word of eStruct2035280. The callee's results,
 * flags included, are left in place for the caller. */
static void set_flag_bit_15(void) {
    call_flagSetBits_eStruct2035280_801BEB8_sub_801E748(FLAG_MASK_BIT15);
}

/* flags_setBit15_801E748: set flag bit 15, then return to the caller.
 * inputs: lr, outputs: r0 r1 r2 lr, clobbers: nz c */
Next flags_setBit15_801E748(void) {
    set_flag_bit_15();
    RETURN_TO_CALLER();
}

/* ── comm_checkCrossNetBattleReady_801E754 ── */
#define CROSS_NET_ACTIVE_FLAG (1u << 15)

enum {
    CROSS_NET_INACTIVE = 0,  /* the cross-net flag is clear */
    CROSS_NET_NOT_READY = 1,
    CROSS_NET_READY = 2
};

typedef struct {
    u32 status;
    /* operands of the comparison that leaves the caller-visible C and V flags */
    u32 cmp_lhs;
    u32 cmp_rhs;
} CrossNetCheck;

/* Report whether a cross-net battle is ready to start. */
static CrossNetCheck check_cross_net_battle_ready(bool overflow_in) {
    CrossNetCheck result;

    if (!(LD32(A_eStruct2035280 + 0x40) & CROSS_NET_ACTIVE_FLAG)) {
        /* This path ends with carry clear and overflow as it was on entry,
         * so pick comparison operands that produce exactly that. */
        result.status = CROSS_NET_INACTIVE;
        result.cmp_lhs = overflow_in ? 0x7FFFFFFFu : 0;
        result.cmp_rhs = overflow_in ? 0xFFFFFFFFu : 1;
        return result;
    }

    result.status = CROSS_NET_NOT_READY;

    u32 remote_state = byte_2036840.unk_08;
    if (remote_state != 4 && remote_state != 2) {
        result.cmp_lhs = remote_state;
        result.cmp_rhs = 2;
        return result;
    }

    u32 local_state = byte_2036840.unk_00;
    if (local_state == 4)
        result.status = CROSS_NET_READY;
    result.cmp_lhs = local_state;
    result.cmp_rhs = 4;
    return result;
}

/* comm_checkCrossNetBattleReady_801E754() -> r0 = status, C/V */
Next comm_checkCrossNetBattleReady_801E754(void) {
    CrossNetCheck result = check_cross_net_battle_ready(OVERFLOW_FLAG());
    R0 = result.status;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── object_readStateSetMarker_801E780 ── */
/* Block states that get the marker (2 and 4). Their game meaning is not named yet. */
enum {
    MARKED_STATE_A = 2,
    MARKED_STATE_B = 4,
};

/* Marker value written to the byte just before the block (block + 7). */
#define STATE_MARKER_VALUE 0x2D

/* If the state byte of the block at byte_2036840 is MARKED_STATE_A or MARKED_STATE_B,
 * set the byte just before it (unk_07) to STATE_MARKER_VALUE. Returns the state byte that was read. */
static u8 set_byte_2036847_for_state(Rec_set_byte_2036847_for_state_block *block) {
    u8 state = block->unk_08;

    if (state == MARKED_STATE_A || state == MARKED_STATE_B)
        block->unk_07 = STATE_MARKER_VALUE;

    return state;
}

/* object_readStateSetMarker_801E780() -> r1 = state byte, r2 = address of the block */
Next object_readStateSetMarker_801E780(void) {
    R1 = set_byte_2036847_for_state(G(Rec_set_byte_2036847_for_state_block, A_byte_2036840));
    R2 = A_byte_2036840;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchKindEffect_801E792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_battle_allocateActorIndex_802FE48_result;
/* register form: generated wrapper: battle_allocateActorIndex_802FE48 has no typed C interface yet */
static inline call_battle_allocateActorIndex_802FE48_result call_battle_allocateActorIndex_802FE48(void) {
    GUEST_CALL(battle_allocateActorIndex_802FE48);
    return (call_battle_allocateActorIndex_802FE48_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r5, r7; } call_sprite_setAffineTransform_802FE7A_result;
/* register form: generated wrapper: sprite_setAffineTransform_802FE7A has no typed C interface yet */
static inline call_sprite_setAffineTransform_802FE7A_result call_sprite_setAffineTransform_802FE7A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_setAffineTransform_802FE7A);
    return (call_sprite_setAffineTransform_802FE7A_result){ R5, R7 };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792 call_eStruct2035280_SetRequestBits_801BECC_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792 call_dispatch_801DA48_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define KIND_EFFECT_BUSY_BIT   (1u << 15)  /* set while a kind effect is already running */
#define KIND_EFFECT_NO_ACTOR   0xFF
#define KIND_WITH_EXTRA_FLAGS  0x24

typedef struct {
    u32 status;        /* 0 = effect started, 1 = not started */
    u32 r3;            /* value left in r3 */
    u32 cmpA, cmpB;    /* a compare that reproduces the final C and V flags */
} KindEffectResult;

/* Run the setup handler for this effect kind. The handlers also expect the
 * kind's data record in r4 and the effect state block in r5. */
static void call_kind_setup_handler(u32 handler, u32 kind, u32 arg1, u32 arg2, u32 arg3,
                                    u32 record, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = kind;
    R1 = arg1;
    R2 = arg2;
    R3 = arg3;
    R4 = record;
    R5 = state;
    R6 = handler;
    GUEST_CALL_ADDR(handler);
}

/* register form: dispatch_801DACC can pass V through to its caller, so it must
 * see the flags of the kind comparison that precedes it. */
static void set_kind_compare_flags(u32 kind) {
    SET_FLAGS_CMP(kind, KIND_WITH_EXTRA_FLAGS);
}

/* Pick compare operands that yield the given carry and overflow flags. */
static KindEffectResult kind_effect_result(u32 status, u32 r3, bool carry, bool overflow) {
    KindEffectResult result;
    result.status = status;
    result.r3 = r3;
    if (overflow) {
        result.cmpA = carry ? 0x80000000u : 0x7FFFFFFFu;
        result.cmpB = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmpA = 0;
        result.cmpB = carry ? 0u : 1u;
    }
    return result;
}

/* Start the battle effect of the given kind, unless one is already running or
 * no actor slot is free. */
static KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3,
                                             bool entryOverflow) {
    u32 state = A_byte_2036840;
    u32 requestFlags = LD32(A_eStruct2035280 + 0x40);

    if (requestFlags & KIND_EFFECT_BUSY_BIT)
        return kind_effect_result(1, requestFlags, false, entryOverflow);

    ST8(state + (A_byte_2036847 - A_byte_2036840), 0);
    ST8(state, 0);

    call_battle_allocateActorIndex_802FE48_result actor = call_battle_allocateActorIndex_802FE48();
    if (actor.r0 == KIND_EFFECT_NO_ACTOR)
        return kind_effect_result(1, actor.r3, true, false);

    ST8(state + (A_byte_2036846 - A_byte_2036840), actor.r0);
    call_sprite_setAffineTransform_802FE7A(0, 0x40, 0xE0, actor.r0);

    /* kind 0 with a nonzero second argument is treated as kind 0x30 */
    if (kind == 0 && arg1 != 0)
        kind = 0x30;
    ST8(state + (A_byte_2036841 - A_byte_2036840), kind);

    /* the kind is a byte offset into the table of effect records */
    Rec_dispatch_kind_effect_record *record = pt_801EF84[kind / sizeof(*pt_801EF84)];
    ST16(state + (A_word_2036842 - A_byte_2036840), record->unk_00);
    u32 handlerIndex = record->unk_02;
    ST8(state + (A_byte_2036848 - A_byte_2036840), handlerIndex);

    u32 handler = off_801E944[handlerIndex];
    call_kind_setup_handler(handler, kind, arg1, arg2, arg3, (u32)(uintptr_t)record, state);

    call_eStruct2035280_SetRequestBits_801BECC_battle_dispatchKindEffect_801E792(KIND_EFFECT_BUSY_BIT);
    call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792 shown = call_dispatch_801DA48_battle_dispatchKindEffect_801E792(KIND_EFFECT_BUSY_BIT);

    u32 storedKind = LD8(state + (A_byte_2036841 - A_byte_2036840));
    if (storedKind == KIND_WITH_EXTRA_FLAGS) {
        set_kind_compare_flags(storedKind);
        call_dispatch_801DACC_result extra = call_dispatch_801DACC_battle_dispatchKindEffect_801E792(1u << 8);
        return kind_effect_result(0, extra.r3, extra.c, extra.v);
    }
    return kind_effect_result(0, shown.r3, storedKind >= KIND_WITH_EXTRA_FLAGS, false);
}

/* battle_dispatchKindEffect_801E792(r0 = kind, r1, r2, r3 = handler arguments) -> r0 */
Next battle_dispatchKindEffect_801E792(void) {
    /* r5-r7 are preserved; r4 comes back as the entry r3, because the original
     * stores r3 over its own saved r4 slot */
    u32 arg3 = R3, saved5 = R5, saved6 = R6, saved7 = R7;
    KindEffectResult result = dispatch_kind_effect(R0, R1, R2, arg3, OVERFLOW_FLAG());
    R0 = result.status;
    R3 = result.r3;
    R4 = arg3, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    RETURN_TO_CALLER();
}

/* ── setByteFieldCapped99_801E828 ── */
/* typed function of the game this part calls directly (battle_queueScoreAndTiles_801E838) */
void queue_tile_and_score(u32 tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state);

/* Largest value stored in the object's score-related byte field. */
enum { BYTE_FIELD_CAP = 99 };

/* Store value into object->unk_09, capped at BYTE_FIELD_CAP (signed compare), then
 * queue the score and tile transfers for the object. The original leaves r4 unchanged
 * through the callee, so the tile list is returned for the adapter to write back. */
static u32 set_byte_field_capped99(u32 value, Rec_prepare_and_queue_score_tiles_entry *object, u32 tile_list) {
    s32 capped = value;
    if (capped > BYTE_FIELD_CAP)
        capped = BYTE_FIELD_CAP;
    object->unk_09 = capped;
    queue_tile_and_score(tile_list, object);
    return tile_list;
}

/* setByteFieldCapped99_801E828(r1 = value, r4 = tile list, r5 = object) -> r4; r3 r5 left by the callee */
Next setByteFieldCapped99_801E828(void) {
    R4 = set_byte_field_capped99(R1, G(Rec_prepare_and_queue_score_tiles_entry, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_queueScoreAndTiles_801E838 ── */
#define TILE_SIZE              0x20
#define VRAM_OBJ_TILE_BASE     0x6016E00
#define VRAM_SCORE_DIGIT_BASE  0x6017300
#define OBJ_TILE_STRIDE        0x80
#define BG_TILE_SIZE           0x20

/* Battle state field offsets (pointer r5) */
#define BS_SCORE_DATA          4   /* u16: tile-data offset for score graphic */
#define BS_DISPLAY_MODE        8   /* u8:  1 = show score digits */
#define BS_BCD_SCORE           9   /* u8:  packed-BCD score (tens<<4 | ones) */

/* External data symbols */
#define NULL_TILE_MARKER       A_byte_801FDC0
#define DIGIT_TILE_TABLE       digitTileGfxTable
#define FIXED_BG_SRC           A_beastOutPaletteSet_86F2900
#define FIXED_BG_DST           A_gfxIWRAMTransferBuffer

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_gfx_transfer_sub_801E838(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* register form: calls memory_bcdConvert outside this file, which has no typed C interface yet */
static u32 bcd_to_binary(u8 bcd) {
    R0 = bcd;
    GUEST_CALL(memory_bcdConvert);
    return R0;
}

/* Queue OBJ tile transfers from a source list, optionally draw a 2-digit BCD
 * score at the score-digit VRAM region, and always copy a fixed background tile.
 *
 * tile_list   – pointer to an array of u32 source tile pointers (terminated by
 *               the null-tile marker; read from tile_list+4 onward).
 * battle_state – pointer to the per-battle state block (score, mode, BCD value).
 *
 * Registers r0-r3 and NZCV flags on return are whatever the final
 * QueueEightWordAlignedGFXTransfer call leaves behind. */
void queue_tile_and_score(u32 tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state) {
    /* --- 5 groups × 4 tiles = 20 tile-pair transfers ---------------- */
    u32 list_cursor = tile_list + 4;          /* r7: next entry in source list */
    s32 groups_remaining = 5;                  /* r4 */
    u32 vram = VRAM_OBJ_TILE_BASE;            /* r1: OBJ tile VRAM write position */
    const u32 null_tile = NULL_TILE_MARKER;

    while (groups_remaining != 0) {
        s32 tiles_in_group = 4;                /* r6 */

        while (tiles_in_group != 0) {
            u32 src = LD32(list_cursor);

            /* If the entry is not the null marker, advance the list cursor.
             * (Null entries are "used in place" – cursor stays.) */
            if (src != null_tile)
                list_cursor += 4;

            /* First row of the 8×8 tile (32 bytes) */
            queue_gfx_transfer_sub_801E838(src, vram, TILE_SIZE);

            /* Second row: source + 0x20, dest + 0x80 */
            queue_gfx_transfer_sub_801E838(src + TILE_SIZE, vram + OBJ_TILE_STRIDE, TILE_SIZE);

            /* Advance VRAM by one tile-row slot (0x20) */
            vram += TILE_SIZE;
            tiles_in_group--;
        }

        /* Jump VRAM past the current group */
        vram += OBJ_TILE_STRIDE;
        groups_remaining--;
    }

    /* --- Optional 2-digit score display (mode == 1) ------------------ */
    if (battle_state->unk_08 == 1) {
        u32 entry = LD32(list_cursor);

        /* Skip the null marker if the tile list ended here */
        if (entry == null_tile)
            list_cursor += 4;

        /* Store a 16-bit score-data word into the battle state */
        battle_state->unk_04 = LD16(list_cursor);

        /* Convert the BCD score byte to binary, split into decimal digits */
        u32 binary_score = bcd_to_binary(battle_state->unk_09);
        u32 ones  = binary_score & 0xF;
        u32 tens  = binary_score >> 4;

        if (tens == 0) {
            /* Single-digit score: show "0" for tens, shift graphic left by 4 px */
            tens = 10;                         /* digit table index 10 → blank/zero tile */
            u8 lo = battle_state->unk_04_u8;
            battle_state->unk_04_u8 = lo - 4;
        }

        /* Look up tile-source pointers from the digit table (u32 array) */
        u32 tens_src = DIGIT_TILE_TABLE[tens];
        u32 ones_src = DIGIT_TILE_TABLE[ones];

        /* Queue 4 transfers: tens row0, ones row0, tens row1, ones row1 */
        u32 dv = VRAM_SCORE_DIGIT_BASE;
        queue_gfx_transfer_sub_801E838(tens_src,                dv, TILE_SIZE);
        dv += TILE_SIZE;
        queue_gfx_transfer_sub_801E838(ones_src,                dv, TILE_SIZE);
        dv += TILE_SIZE;
        queue_gfx_transfer_sub_801E838(tens_src + TILE_SIZE,    dv, TILE_SIZE);
        dv += TILE_SIZE;
        queue_gfx_transfer_sub_801E838(ones_src + TILE_SIZE,    dv, TILE_SIZE);
    }

    /* --- Fixed background tile (always queued) ----------------------- */
    queue_gfx_transfer_sub_801E838(FIXED_BG_SRC, FIXED_BG_DST, BG_TILE_SIZE);
}

/* battle_queueScoreAndTiles_801E838(r4 = tile_list, r5 = battle_state)
 * Preserves r4–r7; outputs r0–r3 and flags from the last GFX transfer call. */
Next battle_queueScoreAndTiles_801E838(void) {
    queue_tile_and_score(R4, G(Rec_prepare_and_queue_score_tiles_entry, R5));
    RETURN_TO_CALLER();
}

/* ── chip_renderEntryAndDecrementCounter_801E8CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; Rec_render_list_entry_chip *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_chip_renderListEntry_result;
/* register form: generated wrapper: chip_renderListEntry has no typed C interface yet */
static inline call_chip_renderListEntry_result call_chip_renderListEntry(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chip_renderListEntry);
    return (call_chip_renderListEntry_result){ R3, G(Rec_render_list_entry_chip, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* chip_renderEntryAndDecrementCounter_801E8CC: 0801E8CC-0801E8EA THUMB, bn6f asm00_2.s:33831
 *
 * Calls chip_renderListEntry with r4 = 0, then, if the entry code (the r0 value
 * passed in) is 0x50 and the object's byte at +0xC is nonzero, lowers the byte
 * at +2 by 0x10. The object pointer is the r5 the callee returns, since the
 * callee can change it. The original restores the caller's r4 on return. */
static void adjust_object_after_render(u32 entry_code, u32 r1, u32 r2, u32 r3, u32 object) {
    call_chip_renderListEntry_result rendered = call_chip_renderListEntry(r1, r2, r3, 0, object);
    Rec_render_list_entry_chip *obj = rendered.r5;

    if (entry_code != 0x50)
        return;
    if (obj->unk_0C == 0)
        return;

    obj->unk_02 = (u32)obj->unk_02 - 0x10;
}

/* chip_renderEntryAndDecrementCounter_801E8CC(r0 = entry code, r1, r2, r3, r5 = object) */
Next chip_renderEntryAndDecrementCounter_801E8CC(void) {
    u32 caller_r4 = R4;
    adjust_object_after_render(R0, R1, R2, R3, R5);
    R4 = caller_r4; /* register form: the callee wrapper leaves guest r4 at 0; the original's pop {r4} restores the caller's value, which only a guest-register write can do */
    RETURN_TO_CALLER();
}

/* ── sub_801E8EA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_sub_801E8FA_result;
/* register form: generated wrapper: sub_801E8FA has no typed C interface yet */
static inline call_sub_801E8FA_result call_sub_801E8FA(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_801E8FA);
    return (call_sub_801E8FA_result){ R4, R7 };
}

void queue_tile_and_score(u32 tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state);
/* generated wrapper: battle_queueScoreAndTiles_801E838 calls its typed function queue_tile_and_score directly (C values, no guest registers) */
static inline void call_battle_queueScoreAndTiles_801E838_sub_801E8EA(u32 tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state) {
    queue_tile_and_score(tile_list, battle_state);
}

/* Reset the entry before preparing and queuing its score and tiles. */
static void prepare_and_queue_score_tiles(u32 x, u32 y, Rec_prepare_and_queue_score_tiles_entry *entry) {
    entry->unk_0E = 0;

    call_sub_801E8FA_result prepared = call_sub_801E8FA(x, y, (u32)(uintptr_t)entry);
    call_battle_queueScoreAndTiles_801E838_sub_801E8EA(prepared.r4, entry);
}

Next sub_801E8EA(void) {
    prepare_and_queue_score_tiles(R1, R2, G(Rec_prepare_and_queue_score_tiles_entry, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801E8FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sub_801EAEC_result;
/* register form: generated wrapper: sub_801EAEC has no typed C interface yet */
static inline call_sub_801EAEC_result call_sub_801EAEC(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_801EAEC);
    return (call_sub_801EAEC_result){ R1, R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r7; bool z, n, c, v; } call_memory_bcdConvert_result_sub_801E8FA;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result_sub_801E8FA call_memory_bcdConvert_sub_801E8FA(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result_sub_801E8FA){ R0, R1, R2, R3, R4, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Convert the two values to BCD and store their display fields. */
static void store_bcd_fields(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display) {
    call_sub_801EAEC_result values = call_sub_801EAEC(first, second);

    call_memory_bcdConvert_result_sub_801E8FA first_bcd = call_memory_bcdConvert_sub_801E8FA(values.r1);
    display->unk_0A = first_bcd.r0;

    call_memory_bcdConvert_result_sub_801E8FA second_bcd = call_memory_bcdConvert_sub_801E8FA(values.r2);
    display->unk_0C = second_bcd.r2;
}

Next sub_801E8FA(void) {
    store_bcd_fields(R1, R2, G(Rec_prepare_and_queue_score_tiles_entry, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801E914 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_sub_801E8FA_result_sub_801E914;
/* register form: generated wrapper: sub_801E8FA has no typed C interface yet */
static inline call_sub_801E8FA_result_sub_801E914 call_sub_801E8FA_sub_801E914(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_801E8FA);
    return (call_sub_801E8FA_result_sub_801E914){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Apply the requested operation to the shared field buffer. */
void update_shared_field(u32 operation, u32 value) {
    call_sub_801E8FA_sub_801E914(operation, value, A_byte_2036840);
}

Next sub_801E914(void) {
    u32 saved_r5 = R5;
    update_shared_field(R0, R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chip_renderListEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct { u32 text_table; u32 index; } call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry call_chip_SelectNameTextTable_8027D10_chip_renderListEntry(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry){ result.text_table, result.index };
}

typedef struct { u32 r2, r3; } call_selectPlayerSide_801EA5A_result;
/* register form: generated wrapper: selectPlayerSide_801EA5A has no typed C interface yet */
static inline call_selectPlayerSide_801EA5A_result call_selectPlayerSide_801EA5A(void) {
    GUEST_CALL(selectPlayerSide_801EA5A);
    return (call_selectPlayerSide_801EA5A_result){ R2, R3 };
}

typedef struct { u32 r0, r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_chip_renderListEntry;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_chip_renderListEntry call_renderTextGfx_8045F8C_chip_renderListEntry(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_chip_renderListEntry){ R0, R6, R7, R8, R9, R10, R11, R12 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_render_list_entry_chipData *call_getChip8021DA8_chip_renderListEntry(u32 which_chip) {
    return G(Rec_render_list_entry_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r2, r3, r7; } call_memory_bcdConvert_result_chip_renderListEntry;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result_chip_renderListEntry call_memory_bcdConvert_chip_renderListEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result_chip_renderListEntry){ R0, R2, R3, R7 };
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_chip_renderListEntry(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

void queue_four_digit_gfx(u32 dest, u32 packed_digits);
/* generated wrapper: chip_queueFourDigitGlyphTransfers_801EA34 calls its typed function queue_four_digit_gfx directly (C values, no guest registers) */
static inline void call_sub_801EA34(u32 dest, u32 packed_digits) {
    queue_four_digit_gfx(dest, packed_digits);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_chip_renderListEntry;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chip_renderListEntry call_QueueEightWordAlignedGFXTransfer_chip_renderListEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chip_renderListEntry){ R3, R4, R5, R6, R7 };
}

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_chip_renderListEntry(u32 list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, list));
}

/* chip_renderListEntry: 0801E95C-0801EA34 THUMB, bn6f asm00_2.s:33913 */

/* Chip entry fields (offsets from the entry pointer). */
#define RLE_OFF_CLEAR_A     0x0   /* cleared on entry */
#define RLE_OFF_CLEAR_B     0x1   /* cleared on entry */
#define RLE_OFF_LAYOUT      0x2   /* layout offset, updated last */
#define RLE_OFF_ID          0x4   /* chip id halfword */
#define RLE_OFF_CLEAR_C     0x7   /* cleared on entry */
#define RLE_OFF_RESULT      0x9   /* low byte of the name render result */
#define RLE_OFF_DIGITS_A    0xA   /* digit count of the first number (halfword with 0xB, cleared) */
#define RLE_OFF_DIGITS_B    0xB   /* digit count of the second number, plus 1 */
#define RLE_OFF_MARK        0xC   /* set to 1 when bit 15 of the value is set */

/* Chip data (returned by getChip8021DA8). */
#define RLE_CHIP_FLAGS_OFF  0x9   /* flags byte */
#define RLE_FLAG_NUMBERS    0x2   /* chip draws its numbers */

#define RLE_BIT_MARK        0x8000u
#define RLE_MASK_DIGITS     0x7800u

/* Entry values that the original restores with its pop. */
typedef struct {
    u32 r4; Rec_render_list_entry_chip *r5; u32 r6, r7;
} RenderListEntryRegs;

/* ARM LSL by register: uses the shift amount as given; 32 or more gives 0. */
static u32 rle_lsl_by_register(u32 value, u32 shift) {
    if (shift >= 32)
        return 0;
    return value << shift;
}

/* BCD value combined with a glyph pattern shifted by the digit count. */
static u32 rle_glyph_word(u32 bcd, u32 digits, u32 pattern) {
    u32 shift = (digits << 2) & 0xFF;   /* register shifts use the low byte */
    return bcd | rle_lsl_by_register(pattern, shift);
}

static RenderListEntryRegs render_list_entry(u32 value, u32 tailValue, u32 chipId,
                                             u32 listPos, Rec_render_list_entry_chip *chip,
                                             u32 entryR6, u32 entryR7) {
    /* Table index for the glyph tables. */
    u32 tableOffset = listPos << 2;

    /* Reset the entry and store the chip id. */
    chip->unk_00 = 0;
    chip->unk_01 = 0;
    chip->unk_07 = 0;
    chip->unk_0A = 0;
    chip->unk_0C = 0;
    chip->unk_04 = chipId;

    /* Draw the chip name and keep its result byte. */
    u32 id = chip->unk_04;
    call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry nameTable =
        call_chip_SelectNameTextTable_8027D10_chip_renderListEntry(id);
    call_selectPlayerSide_801EA5A_result side = call_selectPlayerSide_801EA5A();
    u32 renderResult = call_renderTextGfx_8045F8C_chip_renderListEntry(nameTable.text_table, nameTable.index,
                                                  side.r2, side.r3,
                                                  8, 1, A_dword_86B7AE0, 0).r0;
    chip->unk_09 = renderResult;

    /* Numbers are drawn only when the chip's data enables them. */
    Rec_render_list_entry_chipData *chipData = call_getChip8021DA8_chip_renderListEntry(chip->unk_04);
    if (chipData->unk_09 & RLE_FLAG_NUMBERS) {
        /* Bit 15 marks the entry and is then removed from the value. */
        if (value & RLE_BIT_MARK) {
            value &= ~RLE_BIT_MARK;
            chip->unk_0C = 1;
        }
        value &= ~RLE_MASK_DIGITS;

        if (value != 0) {
            /* First number, glyph pattern 0xAAAA. */
            u32 bcdA = call_memory_bcdConvert_chip_renderListEntry(value).r0;
            u32 digitsA = call_countHexDigits_8000C5C_chip_renderListEntry(bcdA);
            chip->unk_0A_u8 = digitsA;
            call_sub_801EA34(dword_801EA7C[tableOffset / sizeof(*dword_801EA7C)],
                             rle_glyph_word(bcdA, digitsA, 0xAAAA));

            /* Second number from the tail value, glyph pattern 0xAAAB. */
            u32 secondValue = tailValue & ~RLE_MASK_DIGITS;
            if (secondValue != 0) {
                u32 bcdB = call_memory_bcdConvert_chip_renderListEntry(secondValue).r0;
                u32 digitsB = call_countHexDigits_8000C5C_chip_renderListEntry(bcdB);
                chip->unk_0B = digitsB + 1;
                call_sub_801EA34(dword_801EA88[tableOffset / sizeof(*dword_801EA88)],
                                 rle_glyph_word(bcdB, digitsB, 0xAAAB));
            }
        }
    }

    /* Layout offset from the total digit width and the mark. */
    u32 digitTotal = chip->unk_09
                   + (u32)chip->unk_0A_u8
                   + chip->unk_0B;
    u32 layout = ((0xF - digitTotal) << 2)
               - ((chip->unk_0C << 4) * listPos)
               + chip->unk_02;
    chip->unk_02 = layout;

    /* Queue the glyph graphics. */
    call_QueueEightWordAlignedGFXTransfer_chip_renderListEntry(A_dword_86E1C78, A_gfxIWRAMTransferBuffer, 0x20);
    call_QueueGFXTransfersInList_chip_renderListEntry(A_off_801EAB0);

    /* Restore the registers the original pops back. */
    RenderListEntryRegs out = { listPos, chip, entryR6, entryR7 };
    return out;
}

Next chip_renderListEntry(void) {
    RenderListEntryRegs out = render_list_entry(R1, R2, R3, R4, G(Rec_render_list_entry_chip, R5), R6, R7);
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── chip_queueFourDigitGlyphTransfers_801EA34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratchA, queueWritePtr, queueEntryPtr, queueEndPtr, queueCount; } call_QueueEightWordAlignedGFXTransfer_result_sub_801EA34;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_801EA34 call_QueueEightWordAlignedGFXTransfer_sub_801EA34(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_801EA34){ R3, R4, R5, R6, R7 };
}

#define DIGIT_COUNT            4      /* nibbles taken from the packed value */
#define DIGIT_NIBBLE_MASK      0xF    /* one digit per nibble */
#define GLYPH_TABLE_ENTRY_SIZE 4      /* each table entry is a 32-bit glyph graphics pointer */
#define TILE_BYTES             0x20   /* one 8x8 4bpp tile */
#define TILE_ROW_BYTES         0x80   /* VRAM offset from a digit's top tile to its bottom tile */

/* Queue the graphics for a four-digit number packed one digit per nibble.
 * Each digit is two tiles (top and bottom). The lowest digit goes at `dest`,
 * and each higher digit goes one tile to the left. */
void queue_four_digit_gfx(u32 dest, u32 packed_digits) {
    for (int i = 0; i < DIGIT_COUNT; i++) {
        /* ROM table of digit glyph graphics pointers */
        u32 glyph = fourDigitGlyphGfxTable_801FD90[(packed_digits & DIGIT_NIBBLE_MASK)];

        call_QueueEightWordAlignedGFXTransfer_sub_801EA34(glyph, dest, TILE_BYTES);
        call_QueueEightWordAlignedGFXTransfer_sub_801EA34(glyph + TILE_BYTES, dest + TILE_ROW_BYTES, TILE_BYTES);

        dest -= TILE_BYTES;
        packed_digits >>= 4;
    }
}

/* chip_queueFourDigitGlyphTransfers_801EA34(r1 = VRAM destination of the lowest digit, r4 = packed digits) */
Next chip_queueFourDigitGlyphTransfers_801EA34(void) {
    queue_four_digit_gfx(R1, R4);
    RETURN_TO_CALLER();
}

/* ── selectPlayerSide_801EA5A ── */
/* Palette-byte bases of the two player sides (VRAM addresses). */
enum {
    PLAYER_1_PAL_BASE = 0x6016E00,
    PLAYER_2_PAL_BASE = 0x6017280,
};

/* register form: reads the side-select word the caller stashed at sp+8.
 * No typed interface exists for the raw sp access, so we keep it in a
 * tiny register-form helper. */
static u32 side_select_word(void) {
    return LD32(SP + 8);
}

/* Pick which side (player 1 or player 2) to use based on a parameter stashed
 * by the caller at sp+8. When that word is 1 we hand back the second side's
 * VRAM/palette base pair; otherwise the first side's. The "base" is a guest
 * address provided by the disassembly's A_ label, so it must stay as a u32. */
static void select_player_side(u32 *out_base, u32 *out_pal_base) {
    u32 side = side_select_word();
    if (side == 1) {
        *out_base = A_eBattleState_PanelDamage;
        *out_pal_base = PLAYER_2_PAL_BASE;
    } else {
        *out_base = A_byte_203EDA0;
        *out_pal_base = PLAYER_1_PAL_BASE;
    }
}

Next selectPlayerSide_801EA5A(void) {
    u32 vram_base, palette_base;
    select_player_side(&vram_base, &palette_base);
    R2 = vram_base;
    R3 = palette_base;
    RETURN_TO_CALLER();
}

/* ── sub_801EAEC ── */
typedef struct {
    s32 first;
    s32 second;
    s32 limit;
} CappedValues;

/* Cap both values at 9999, leaving negative values unchanged. */
static CappedValues cap_four_digit_values(s32 first, s32 second) {
    const s32 limit = 9999;

    if (first > limit)
        first = limit;
    if (second > limit)
        second = limit;

    return (CappedValues){ first, second, limit };
}

Next sub_801EAEC(void) {
    CappedValues result = cap_four_digit_values((s32)R1, (s32)R2);
    R1 = result.first;
    R2 = result.second;
    R3 = result.limit;
    RETURN_TO_CALLER();
}

/* ── sub_801EB00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_sub_801EB00;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801EB00 call_flags_clearBits_20352C4_801BEC2_sub_801EB00(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801EB00){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Event-flag style bit mask: bit 16 is the one this function clears. */
#define CLEARED_FLAG_BIT (1u << 16)

/* Clear flag bit 16. The clearing routine leaves r0-r2 and N/Z as this function returns them. */
static void clear_flag_bit16(void) {
    call_flags_clearBits_20352C4_801BEC2_sub_801EB00(CLEARED_FLAG_BIT);
}

/* sub_801EB00() -> r0-r2, nz from the clear; c = 0, v untouched */
Next sub_801EB00(void) {
    clear_flag_bit16();
    /* register form: the original's `lsl r0, r0, #16` clears C and leaves V alone.
     * SET_FLAGS_ADD/CMP would overwrite V, and SET_FLAGS_NZ cannot clear C, so none of
     * the documented flag macros can express this. This direct carry write is a
     * deliberate exception to the "no cpu.c" convention and needs reviewer approval
     * (or a carry-only macro in cpu.h). */
    cpu.c = 0;
    RETURN_TO_CALLER();
}

/* ── e_setFlagBit16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_e_setFlagBit16;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_e_setFlagBit16 call_flagSetBits_eStruct2035280_801BEB8_e_setFlagBit16(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_e_setFlagBit16){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define STRUCT2035280_FLAG_BIT16 (1u << 16)

typedef struct {
    u32 mask;       /* the bit that was set */
    u32 flag_value; /* a value with the same N/Z as the flag setter left */
} SetFlagBit16Result;

/* Set flag bit 16 in eStruct2035280. */
static SetFlagBit16Result set_flag_bit16(void) {
    SetFlagBit16Result result;
    call_flagSetBits_eStruct2035280_801BEB8_result_e_setFlagBit16 flags;

    flags = call_flagSetBits_eStruct2035280_801BEB8_e_setFlagBit16(STRUCT2035280_FLAG_BIT16);

    result.mask = STRUCT2035280_FLAG_BIT16;
    if (flags.z)
        result.flag_value = 0;
    else if (flags.n)
        result.flag_value = 0x80000000u;
    else
        result.flag_value = 1;
    return result;
}

/* e_setFlagBit16() -> r0 = bit mask; r1, r2 and N/Z from the flag setter; C clear */
Next e_setFlagBit16(void) {
    SetFlagBit16Result result = set_flag_bit16();
    R0 = result.mask;
    SET_FLAGS_NZ(result.flag_value);
    cpu.c = 0; /* carry out of the original's 1 << 16; V is not written */
    RETURN_TO_CALLER();
}

/* ── submenu_refreshChipListLine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; Rec_render_list_entry_chip *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_chip_renderListEntry_result_submenu_refreshChipListLine;
/* register form: generated wrapper: chip_renderListEntry has no typed C interface yet */
static inline call_chip_renderListEntry_result_submenu_refreshChipListLine call_chip_renderListEntry_submenu_refreshChipListLine(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chip_renderListEntry);
    return (call_chip_renderListEntry_result_submenu_refreshChipListLine){ R3, G(Rec_render_list_entry_chip, R5), R6, R7, R8, R9, R10, R11, R12 };
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_submenu_refreshChipListLine(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

typedef struct { u32 r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_submenu_refreshChipListLine;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_submenu_refreshChipListLine call_dispatch_801DA48_submenu_refreshChipListLine(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_submenu_refreshChipListLine){ R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

/* Registers the original restores from its stack frame before returning.
 * Callers see r4 and r5 exactly as they were on entry. */
typedef struct {
    u32 r4;
    BattleObject *r5;
} ChipLineSavedRegs;

/* Copies the chip-list line record into the line state buffer, renders the
 * line, sets the line's trailing byte, then requests the render and dispatch
 * update. The callees leave r3 and r6-r12 with their results. */
static ChipLineSavedRegs refresh_chip_list_line(u32 entryIndex, u32 renderArg1,
                                                u32 renderArg2, u32 savedR4,
                                                BattleObject *savedR5) {
    /* Pointer table entry at pt_801EFD4 (pt_801EF84 + 0x50). */
    Rec_refresh_chip_list_line_recordPtr *recordPtr = G(Rec_refresh_chip_list_line_recordPtr, LD32(A_pt_801EF84 + 0x50));
    u32 lineState = A_unk_2036850;

    /* Copy the record's halfword and trailing byte into the line state. */
    word_2036852 = recordPtr->unk_00;
    byte_2036858 = recordPtr->unk_02;

    /* Render the line. Keep the returned r5 as the line state base,
     * since the callee's output is what the original sees afterwards. */
    lineState = (u32)(uintptr_t)call_chip_renderListEntry_submenu_refreshChipListLine(renderArg1, renderArg2, entryIndex, 1, lineState).r5;
    ST8(lineState + 7, 0x3C);

    /* Request the update and dispatch it. Both take 0x10000 (1 << 16). */
    call_eStruct2035280_SetRequestBits_801BECC_submenu_refreshChipListLine(1u << 16);
    call_dispatch_801DA48_submenu_refreshChipListLine(1u << 16);

    /* The original pops r4 and r5 back to their entry values. */
    ChipLineSavedRegs result = { savedR4, savedR5 };
    return result;
}

/* submenu_refreshChipListLine (0x0801EB18): thin adapter. */
Next submenu_refreshChipListLine(void) {
    ChipLineSavedRegs saved = refresh_chip_list_line(R0, R1, R2, R4, G(BattleObject, R5));
    R4 = saved.r4;
    R5 = (u32)(uintptr_t)saved.r5;
    RETURN_TO_CALLER();
}

/* ── sub_801EB50 ── */
/*
 * sub_801EB50: Proposed name: battle_clearBgTileRegionAndFlag_801EB50. Clears a background tile region twice
 * with the tile drawing routine, then clears the 0x40000 redraw flag bit.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EB50-0801EB7C THUMB, bn6f asm00_2.s:34871). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EB50_typed) */
static Next L_sub_801EB50(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EB50:;
    /* 0801EB50: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0801EB52: mov r0, #0 */
    r0 = 0;
    /* 0801EB54: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801EB56: mov r2, #3 */
    r2 = 3;
    /* 0801EB58: mov r3, #0 */
    r3 = 0;
    /* 0801EB5A: mov r4, #0x1e */
    r4 = 0x1E;
    /* 0801EB5C: mov r5, #2 */
    r5 = 2;
    /* 0801EB5E: bl call_sub_3005EBA */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5;  LR = (u32)0x801EB62 | 1u; CALL_LEAF(call_sub_3005EBA, 0x801EB62);  lr = LR; RET_ASSERT(0x801EB62); }
    /* 0801EB62: mov r0, #0 */
    r0 = 0;
    /* 0801EB64: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801EB66: mov r2, #0 */
    r2 = 0;
    /* 0801EB68: mov r3, #0 */
    r3 = 0;
    /* 0801EB6A: mov r4, #0x1e */
    r4 = 0x1E;
    /* 0801EB6C: mov r5, #2 */
    r5 = 2;
    /* 0801EB6E: bl call_sub_3005EBA */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5;  LR = (u32)0x801EB72 | 1u; CALL_LEAF(call_sub_3005EBA, 0x801EB72);  r4 = R4; r5 = R5; lr = LR; RET_ASSERT(0x801EB72); }
    /* 0801EB72: mov r0, #1 */
    r0 = 1;
    /* 0801EB74: lsl r0, r0, #0x12 */
    { u32 t = (r0 << 18); c = ((r0 >> 14) & 1); r0 = t; }
    /* 0801EB76: bl flags_clearBits_20352C4_801BEC2 */
    { R0 = r0; SYNC_SNAP(R3, R4, R5) LR = (u32)0x801EB7A | 1u; CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801EB7A); SYNC_CHECK(0x801EB7A, R3, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801EB7A); }
    /* 0801EB7A: pop {r4,r5,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801EB50_typed(void) {
    u32 return_address = LR;
    run(L_sub_801EB50);
    LR = return_address;
    return R0;
}

/*
 * sub_801EB50() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801EB50(void) {
    R0 = sub_801EB50_typed();
    return DONE;
}

/* ── ow_patchBackgroundStrip ── */
/*
 * ow_patchBackgroundStrip: Draws a fixed 30x2 tile strip (tile block 3) into the background map at (0,0x12) and
 * sets the matching bit 18 in the area flags word, marking that region changed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EB7C-0801EB9C THUMB, bn6f asm00_2.s:34897). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_patchBackgroundStrip_typed) */
static Next L_ow_patchBackgroundStrip(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EB7C:;
    /* 0801EB7C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801EB7E: mov r0, #0 */
    r0 = 0;
    /* 0801EB80: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801EB82: mov r2, #3 */
    r2 = 3;
    /* 0801EB84: ldr r3, off_801EB98 // =owBgTilemapStrip30x2_801EE98 */
    r3 = A_owBgTilemapStrip30x2_801EE98;
    /* 0801EB86: mov r4, #0x1e */
    r4 = 0x1E;
    /* 0801EB88: mov r5, #2 */
    r5 = 2;
    /* 0801EB8A: bl CopyBackgroundTiles // (j: u32, i: u32, which_tile_block_32x32: u32, tile_ids: *const u16, j_size: u32, i_size: u32 ) -> () */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5;  LR = (u32)0x801EB8E | 1u; CALL_LEAF(CopyBackgroundTiles, 0x801EB8E);  r3 = R3; r4 = R4; r5 = R5; lr = LR; RET_ASSERT(0x801EB8E); }
    /* 0801EB8E: mov r0, #1 */
    r0 = 1;
    /* 0801EB90: lsl r0, r0, #0x12 */
    { u32 t = (r0 << 18); c = ((r0 >> 14) & 1); r0 = t; }
    /* 0801EB92: bl flagSetBits_eStruct2035280_801BEB8 */
    { R0 = r0; SYNC_SNAP(R3, R4, R5) LR = (u32)0x801EB96 | 1u; CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801EB96); SYNC_CHECK(0x801EB96, R3, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801EB96); }
    /* 0801EB96: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ow_patchBackgroundStrip_typed(void) {
    u32 return_address = LR;
    run(L_ow_patchBackgroundStrip);
    LR = return_address;
    return R0;
}

/*
 * ow_patchBackgroundStrip() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next ow_patchBackgroundStrip(void) {
    R0 = ow_patchBackgroundStrip_typed();
    return DONE;
}

/* ── sub_801EB9C ── */
/*
 * sub_801EB9C: Proposed name: battle_loadPaletteAndDispatchSetup_801EB9C. Copies 32 bytes of graphics into a
 * work buffer, sets the 0x40000 request bit, runs its battle setup routine, and resets a state byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801EB9C-0801EBC8
 * THUMB, bn6f asm00_2.s:34923). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EB9C_typed) */
static Next L_sub_801EB9C(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R6 = r6; R7 = r7; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r6 = R6; r7 = R7; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, c = cpu.c;
    /* 0801EB9C: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0801EB9E: ldr r0, off_801EBC0 // =dword_86EA92C */
    r0 = A_dword_86EA92C;
    /* 0801EBA0: ldr r1, off_801EBC4 // =unk_3001AC0 */
    r1 = A_unk_3001AC0;
    /* 0801EBA2: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801EBA4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R6, R7) LR = (u32)0x801EBA8 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801EBA8); SYNC_CHECK(0x801EBA8, R4, R6, R7); lr = LR; RET_ASSERT(0x801EBA8); }
    /* 0801EBA8: mov r0, #1 */
    r0 = 1;
    /* 0801EBAA: lsl r0, r0, #0x12 */
    { u32 t = (r0 << 18); c = ((r0 >> 14) & 1); r0 = t; }
    /* 0801EBAC: bl eStruct2035280_SetRequestBits_801BECC */
    { R0 = r0; SYNC_SNAP(R4, R6, R7) LR = (u32)0x801EBB0 | 1u; CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801EBB0); SYNC_CHECK(0x801EBB0, R4, R6, R7); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801EBB0); }
    /* 0801EBB0: mov r0, #1 */
    r0 = 1;
    /* 0801EBB2: lsl r0, r0, #0x12 */
    r0 = (r0 << 18);
    /* 0801EBB4: bl dispatch_801DA48 */
    { R0 = r0; SYNC_SNAP(R6, R7) LR = (u32)0x801EBB8 | 1u; CALL_LEAF(dispatch_801DA48, 0x801EBB8); SYNC_CHECK(0x801EBB8, R6, R7); lr = LR; RET_ASSERT(0x801EBB8); }
    /* 0801EBB8: mov r0, #0 */
    r0 = 0;
    /* 0801EBBA: ldr r1, off_801ECB0 // =eStruct2035280 */
    r1 = A_eStruct2035280;
    /* 0801EBBC: strb r0, [r1,#0x1a] // (byte_203529A - 0x2035280) */
    ST8(r1 + 0x1A, r0);
    /* 0801EBBE: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801EB9C_typed(void) {
    u32 return_address = LR;
    run(L_sub_801EB9C);
    LR = return_address;
}

/*
 * sub_801EB9C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801EB9C(void) {
    sub_801EB9C_typed();
    return DONE;
}

/* ── sub_801EBC8 ── */
/*
 * sub_801EBC8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801EBC8-0801EBD2
 * THUMB, bn6f asm00_2.s:34949). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EBC8_typed) */
static Next L_sub_801EBC8(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0801EBC8: ldr r1, off_801ECB0 // =eStruct2035280 */
    r1 = A_eStruct2035280;
    /* 0801EBCA: strb r0, [r1,#0x1a] // (byte_203529A - 0x2035280) */
    ST8(r1 + 0x1A, r0);
    /* 0801EBCC: mov r0, #0 */
    r0 = 0;
    /* 0801EBCE: strh r0, [r1,#0x30] // (word_20352B0 - 0x2035280) */
    ST16(r1 + 0x30, r0);
    /* 0801EBD0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_801EBC8_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_801EBC8);
    LR = return_address;
}

/*
 * sub_801EBC8(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801EBC8(void) {
    sub_801EBC8_typed(R0);
    return DONE;
}

/* ── sub_801EBD2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flags_clearBits_20352C4_801BEC2_result_sub_801EBD2;
/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline call_flags_clearBits_20352C4_801BEC2_result_sub_801EBD2 call_flags_clearBits_20352C4_801BEC2_sub_801EBD2(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
    return (call_flags_clearBits_20352C4_801BEC2_result_sub_801EBD2){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Clear bit 19 of the game flags. */
static void clear_game_flag_19(void) {
    call_flags_clearBits_20352C4_801BEC2_sub_801EBD2(1u << 19);
}

Next sub_801EBD2(void) {
    clear_game_flag_19();
    RETURN_TO_CALLER();
}

/* ── sub_801EBDE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_QueueEightWordAlignedGFXTransfer_result_sub_801EBDE;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_801EBDE call_QueueEightWordAlignedGFXTransfer_sub_801EBDE(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_801EBDE){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_sub_801EBDE;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_sub_801EBDE call_flagSetBits_eStruct2035280_801BEB8_sub_801EBDE(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_sub_801EBDE){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Queue the sprite graphics for VRAM and set their corresponding flag. */
static void queue_sprite_graphics(void) {
    call_QueueEightWordAlignedGFXTransfer_sub_801EBDE(A_dword_86E97CC, 0x06017800, 0x100);
    call_flagSetBits_eStruct2035280_801BEB8_sub_801EBDE(1u << 19);
}

Next sub_801EBDE(void) {
    queue_sprite_graphics();
    RETURN_TO_CALLER();
}

/* ── battle_setSceneFlagBit21_801EC38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_flagSetBits_eStruct2035280_801BEB8_result_battle_setSceneFlagBit21_801EC38;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_battle_setSceneFlagBit21_801EC38 call_flagSetBits_eStruct2035280_801BEB8_battle_setSceneFlagBit21_801EC38(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_battle_setSceneFlagBit21_801EC38){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

static void set_battle_scene_flag_bit21(void) {
    call_flagSetBits_eStruct2035280_801BEB8_battle_setSceneFlagBit21_801EC38(1u << 21);
}

Next battle_setSceneFlagBit21_801EC38(void) {
    set_battle_scene_flag_bit21();
    RETURN_TO_CALLER();
}

/* ── battle_hudQueueGfxLoadAndStartTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_QueueEightWordAlignedGFXTransfer_result_battle_hudQueueGfxLoadAndStartTimer;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_hudQueueGfxLoadAndStartTimer call_QueueEightWordAlignedGFXTransfer_battle_hudQueueGfxLoadAndStartTimer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_hudQueueGfxLoadAndStartTimer){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_hudQueueGfxLoadAndStartTimer;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_hudQueueGfxLoadAndStartTimer call_eStruct2035280_SetRequestBits_801BECC_battle_hudQueueGfxLoadAndStartTimer(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_hudQueueGfxLoadAndStartTimer){ R1, R2 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_dispatch_801DA48_result_battle_hudQueueGfxLoadAndStartTimer;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_hudQueueGfxLoadAndStartTimer call_dispatch_801DA48_battle_hudQueueGfxLoadAndStartTimer(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_hudQueueGfxLoadAndStartTimer){ R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

static void queue_battle_hud_gfx_and_start_timer(void) {
    const u32 hudRequest = 1u << 21;

    /* Queue the HUD tiles and supporting graphics data. */
    call_QueueEightWordAlignedGFXTransfer_battle_hudQueueGfxLoadAndStartTimer(A_battleHudGfxTiles, 0x06016D00, 0xC0);
    call_QueueEightWordAlignedGFXTransfer_battle_hudQueueGfxLoadAndStartTimer(A_dword_86E9A0C, A_gfxDecompressWorkBuffer, 0x20);

    /* Activate the HUD request and start its 60-frame timer. */
    call_eStruct2035280_SetRequestBits_801BECC_battle_hudQueueGfxLoadAndStartTimer(hudRequest);
    call_dispatch_801DA48_battle_hudQueueGfxLoadAndStartTimer(hudRequest);
    ST8(A_eStruct2035280 + 0x1B, 60);
}

Next battle_hudQueueGfxLoadAndStartTimer(void) {
    queue_battle_hud_gfx_and_start_timer();
    RETURN_TO_CALLER();
}

/* ── sub_801EC84 ── */
/*
 * sub_801EC84: Proposed name: battle_hudClearRefreshFlagBit22_801EC84. Clears battle flag bit 22 so the HUD
 * refresh request it stands for is marked as done.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EC84-0801EC90 THUMB, bn6f asm00_2.s:35070). Contract: inputs lr; outputs nz c r0 r1 r2 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EC84_typed) */
static Next L_sub_801EC84(void) {
#define SAVE do { R0 = r0; R4 = r4; R5 = r5; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EC84:;
    /* 0801EC84: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0801EC86: mov r0, #1 */
    r0 = 1;
    /* 0801EC88: lsl r0, r0, #0x16 */
    { u32 t = (r0 << 22); c = ((r0 >> 10) & 1); r0 = t; }
    /* 0801EC8A: bl flags_clearBits_20352C4_801BEC2 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x801EC8E | 1u; CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801EC8E); SYNC_CHECK(0x801EC8E, R4, R5); lr = LR; RET_ASSERT(0x801EC8E); }
    /* 0801EC8E: pop {r4,r5,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801EC84_typed(void) {
    u32 return_address = LR;
    run(L_sub_801EC84);
    LR = return_address;
    return R0;
}

/*
 * sub_801EC84() -> r0. The other results its contract lists (nz c r1 r2 r4 r5 lr) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801EC84(void) {
    R0 = sub_801EC84_typed();
    return DONE;
}

/* ── e_requestPaletteLoad ── */
/*
 * e_requestPaletteLoad: Queues a 32-byte palette for copy into an IWRAM buffer and sets a flag word bit to
 * trigger the actual upload.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EC90-0801FE00 THUMB, bn6f asm00_2.s:35082). Contract: inputs lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_requestPaletteLoad_typed) */
static Next L_e_requestPaletteLoad(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R5 = r5; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r5 = R5; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EC90:;
    /* 0801EC90: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0801EC92: ldr r0, off_801ECA8 // =dword_86E9A0C */
    r0 = A_dword_86E9A0C;
    /* 0801EC94: ldr r1, off_801ECAC // =byte_30016D0 */
    r1 = A_byte_30016D0;
    /* 0801EC96: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801EC98: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5) LR = (u32)0x801EC9C | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801EC9C); SYNC_CHECK(0x801EC9C, R4, R5); lr = LR; RET_ASSERT(0x801EC9C); }
    /* 0801EC9C: mov r0, #1 */
    r0 = 1;
    /* 0801EC9E: lsl r0, r0, #0x16 */
    { u32 t = (r0 << 22); c = ((r0 >> 10) & 1); r0 = t; }
    /* 0801ECA0: bl flagSetBits_eStruct2035280_801BEB8 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x801ECA4 | 1u; CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801ECA4); SYNC_CHECK(0x801ECA4, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801ECA4); }
    /* 0801ECA4: pop {r4,r5,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 e_requestPaletteLoad_typed(void) {
    u32 return_address = LR;
    run(L_e_requestPaletteLoad);
    LR = return_address;
    return R0;
}

/*
 * e_requestPaletteLoad() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next e_requestPaletteLoad(void) {
    R0 = e_requestPaletteLoad_typed();
    return DONE;
}
