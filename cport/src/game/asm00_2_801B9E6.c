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
typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} call_battle_runPwrAtkStep_result;
/* register form: generated wrapper: battle_runPwrAtkStep has no typed C interface yet */
static inline call_battle_runPwrAtkStep_result call_battle_runPwrAtkStep(u32 r2, u32 r4, u32 r5, u32 r6,
                                                                         AIAttackVars *r7, u32 r8, u32 r9, u32 r11,
                                                                         u32 r12) {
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
    return (call_battle_runPwrAtkStep_result){R1, R3, R5, R8, R9, R10, R11, R12};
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
static AIAttackRegs call_attack_handler(u32 handler, u32 tableOffset, u32 r2Value, u32 aiData, u32 aiState,
                                        u32 attackVars, u32 savedR4, u32 savedR6, u32 savedR7) {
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
    return (AIAttackRegs){R1, R3, R5, R8, R9, R10, R11, R12};
}

static AIAttackRegs run_ai_attack(u32 entryR0, u32 entryR2, BattleObject *battle, u32 r8, u32 r9, u32 r11, u32 r12,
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
            return (AIAttackRegs){step.r1, step.r3, step.r5, step.r8, step.r9, step.r10, step.r11, step.r12};
        }
        /* Actions 0x10 and up use the second half of the jump table */
        tableBase = A_AIAttackJumptable;
        tableIndex = curAction - 0x10;
        handlerR2 = pwrAtkState;
    }

    return call_attack_handler(LD32(tableBase + tableIndex * 4), tableIndex << 2, handlerR2, (uintptr_t)aiData, aiState,
                               (uintptr_t)attackVars, savedR4, savedR6, savedR7);
}

/* RunAIAttack entry point: thin adapter over run_ai_attack */
Next RunAIAttack(void) {
    AIAttackRegs out = run_ai_attack(R0, R2, G(BattleObject, R5), R8, R9, R11, R12, R4, R6, R7);
    R1 = out.r1, R3 = out.r3, R5 = out.r5, R8 = out.r8, R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12;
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

typedef struct {
    u32 r0, r1, r2;
} call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){R0, R1, R2};
}

typedef struct {
    u32 r1, r2;
    bool z, n;
} call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){R1, R2, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_applyDamageToPlayer_801ba12;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_applyDamageToPlayer_801ba12 call_PlaySoundEffect_applyDamageToPlayer_801ba12(
    u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_applyDamageToPlayer_801ba12){R2, R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r2, r3;
} call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){R2, R3};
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

typedef struct {
    u32 r2;
} call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){R2};
}

typedef struct {
    u32 r2, r3, r5, r6;
} call_sub_801A200_result;
/* register form: generated wrapper: battleObject_onCollision_801A200 has no typed C interface yet */
static inline call_sub_801A200_result call_sub_801A200(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_onCollision_801A200);
    return (call_sub_801A200_result){R2, R3, R5, R6};
}

/* Apply pending collision damage to the player object: record in AI tally, check
 * the undershirt (shield) flag, subtract HP, play the hurt SFX (or its dark-network
 * variant), flash the sprite white if still alive, then always subtract the collision
 * HP-bar value and handle death flags. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void apply_damage_to_player_inner(BattleObject *player, CollisionData *collision, u32 r10_val) {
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
        u32 subtract_res = call_object_subtractHP(damage, player);
        u32 hp_remaining = subtract_res;

        /* Pick the hurt sound: default 0x6D, or 0x6B for a dark-network navi. */
        u16 name_id = LD16((u32)(uintptr_t)player + oBattleObject_NameID);
        call_unpackVerActorTyAndAIIdx_800F29C_result unpack_res = call_unpackVerActorTyAndAIIdx_800F29C(name_id);

        if (unpack_res.r0 == 2) {
            u8 alliance = LD8((u32)(uintptr_t)player + oBattleObject_Alliance);
            call_battle_networkInvert_result invert_res = call_battle_networkInvert(alliance);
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
            u32 ai_res = call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(player);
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

        u32 ai_res = call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(player);
        if (ai_res != 0) {
            call_SetAIData_Unk_44_Flag(A__text, player);
        } else {
            call_object_setFlag2(1, (u32)(uintptr_t)player);
        }

        call_sub_801A200((u32)(uintptr_t)player);
    }
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void apply_damage_to_player(BattleObject *player, CollisionData *collision, u32 r10_val) {
    u32 kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)player;
    R6 = (u32)(uintptr_t)collision;
    apply_damage_to_player_inner(player, collision, r10_val);
    R5 = kept_r5;
    R6 = kept_r6;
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
    OBJECT_FLAG2_HOLD_CLEAR = 1u << 14, /* while set, nothing is cleared */
    OBJECT_FLAG2_CLEAR_READY = 1u << 1  /* must be set for the clear to happen */
};

enum {
    POST_ACTION4_CHECKED_ACTION = 4 /* the only action during which the clear can happen */
};

enum { POST_ACTION4_NOT_IN_ACTION = 0, POST_ACTION4_NOT_CLEARED = 1, POST_ACTION4_CLEARED = 2 };

/* Post-action 4 check. Does nothing unless the object's current action is the checked one.
 * During that action, its flags and collision counter are cleared once the
 * ready flag is set and the hold flag is not.
 * object_ref is the address of obj, handed to the callees and back to the caller
 * through object_out. leftover_value is replaced only when the clear runs. */
u32 battle_object_postAction4CheckClearFlags(BattleObject *obj, BattleObject *object_ref, u32 *object_out,
                                             u32 *leftover_value) {
    *object_out = (uintptr_t)object_ref;

    if (obj->CurAction != POST_ACTION4_CHECKED_ACTION) {
        return POST_ACTION4_NOT_IN_ACTION;
    }

    if (call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(object_ref) & OBJECT_FLAG2_HOLD_CLEAR) {
        return POST_ACTION4_NOT_CLEARED;
    }

    if (!(call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(object_ref) &
          OBJECT_FLAG2_CLEAR_READY)) {
        return POST_ACTION4_NOT_CLEARED;
    }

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
u32 clear_hit_flags(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object) {
    return get_object_flags2(object);
}

enum {
    HIT_CLEAR_REQUIRED_ACTION = 6,
    ACTION6_CLEAR_HIT_MASK = 0x02,
    ACTION6_INACTIVE = 0,
    ACTION6_FLAG_CLEAR = 1,
    ACTION6_HIT_CLEARED = 2
};

/* Clear the object's hit state when action 6 has the required collision flag.
 * hitClearResult is what clearing the hit state returned, else the value passed in. */
CheckObjectAction6Result check_object_action6_flag(BattleObject *object, u32 hitClearResult) {
    CheckObjectAction6Result result = {ACTION6_INACTIVE, hitClearResult};

    if (object->CurAction != HIT_CLEAR_REQUIRED_ACTION) {
        return result;
    }

    u32 flags = call_object_getFlag2(object);
    if ((flags & ACTION6_CLEAR_HIT_MASK) == 0) {
        result.state = ACTION6_FLAG_CLEAR;
        return result;
    }

    result.hitClearResult = clear_hit_flags(object);
    result.state = ACTION6_HIT_CLEARED;
    return result;
}

Next battle_checkObjectAction6Flag_801BABE(void) {
    CheckObjectAction6Result result = check_object_action6_flag(G(BattleObject, R5), R3);
    R0 = result.state;
    R3 = result.hitClearResult;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearCollisionIfHitAction_801BADE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battleObject_resetCollisionState(BattleObject *object_addr);
/* generated wrapper: battleObject_resetCollisionState_801A2B0 calls its typed function battleObject_resetCollisionState directly (C values, no guest registers) */
static inline void call_battleObject_resetCollisionState_801A2B0(BattleObject *object_addr) {
    battleObject_resetCollisionState(object_addr);
}

/* The one current action in which a landed hit clears the object's collision state. */
#define ACTION_HIT_CLEAR 7

/* Clears collision state for a battle object whose current action is ACTION_HIT_CLEAR
 * when its collision data holds a non-zero final damage. */
void battleObject_clearCollisionIfHitAction(BattleObject *battleObject, const CollisionData *collision) {
    /* Only the one action triggers the reset. */
    if (battleObject->CurAction != ACTION_HIT_CLEAR) {
        return;
    }

    /* Nothing to clear unless some damage landed. */
    if (collision->FinalDamage == 0) {
        return;
    }

    call_battleObject_resetCollisionState_801A2B0(battleObject);
}

Next battleObject_clearCollisionIfHitAction_801BADE(void) {
    battleObject_clearCollisionIfHitAction(G(BattleObject, R5), G(CollisionData, R6));
    RETURN_TO_CALLER();
}

/* ── object_reservePanel ── */
/* Flag bits, named by what they record. */
enum {
    PANEL_FLAG_RESERVED = 0x80,            /* panel has a reserver */
    OBJECT_FLAG_HAS_RESERVED_PANEL = 0x20, /* object has reserved a panel */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
    u32 aux_a;
    u32 aux_b;
    u32 aux_c;
    bool carry;
    bool overflow;
} call_object_getPanelDataOffset_result_object_reservePanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_reservePanel
call_object_getPanelDataOffset_object_reservePanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_reservePanel){
        R0 == 0 ? NULL : G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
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
    call_object_getPanelDataOffset_result_object_reservePanel found =
        call_object_getPanelDataOffset_object_reservePanel(panel_x, panel_y);
    reserve_panel_result res;
    PanelData *panel;
    BattleObject *reserver;

    res.result = 0;
    res.object_flags = found.aux_a;
    res.panel_flags_or_reserver = found.aux_b;
    if (found.panel == NULL) { /* no panel here */
        return res;
    }
    panel = found.panel;

    reserver = panel->ReserverObjectPtr;
    res.panel_flags_or_reserver = (uintptr_t)reserver; /* the reserver's address as a value */
    if (reserver != NULL) {                            /* already reserved by someone */
        return res;
    }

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
    RETURN_TO_CALLER();
}

/* ── object_removePanelReserve ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *r0;
    u32 r1, r2, r3;
    bool c, v;
} call_object_getPanelDataOffset_result_object_removePanelReserve;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_removePanelReserve
call_object_getPanelDataOffset_object_removePanelReserve(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_removePanelReserve){G(PanelData, R0), R1, R2, R3, CARRY_FLAG(),
                                                                             OVERFLOW_FLAG()};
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
    if (c && !v) { /* 1 - 0: no borrow, no overflow */
        *a = 1;
        *b = 0;
    } else if (!c && !v) { /* 0 - 1: borrow, no overflow */
        *a = 0;
        *b = 1;
    } else if (c && v) { /* 0x80000000 - 1: no borrow, overflow */
        *a = 0x80000000u;
        *b = 1;
    } else { /* 0x7FFFFFFF - (-1): borrow, overflow */
        *a = 0x7FFFFFFFu;
        *b = 0xFFFFFFFFu;
    }
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver) {
    call_object_getPanelDataOffset_result_object_removePanelReserve lookup =
        call_object_getPanelDataOffset_object_removePanelReserve(gridX, gridY);
    RemovePanelReserveResult res;
    PanelData *panel = lookup.r0;

    if (panel == 0) {
        /* No panel here: flags are the lookup's own. */
        res.released = 0;
        res.panel_flags_or_owner = lookup.r1;
        res.reserve_flag_or_lookup_address = lookup.r2;
        cmp_operands_for_cv(lookup.c, lookup.v, &res.cmp_a, &res.cmp_b);
        return res;
    }

    BattleObject *reserverPtr = G(BattleObject, G(PanelData, panel)->ReserverObjectPtr);
    if (reserverPtr != reserver) {
        /* Another object holds the panel: compare flags as the original does. */
        res.released = 0;
        res.panel_flags_or_owner = (uintptr_t)reserverPtr;
        res.reserve_flag_or_lookup_address = lookup.r2;
        res.cmp_a = (uintptr_t)reserverPtr;
        res.cmp_b = reserver;
        return res;
    }

    /* Release the reservation and clear the 0x80 flag bit. */
    ST32((u32)(uintptr_t)panel + oPanelData_ReserverObjectPtr, 0);
    u32 flags = panel->Flags & ~0x80u;
    panel->Flags = flags;

    res.released = 1;
    res.panel_flags_or_owner = flags;
    res.reserve_flag_or_lookup_address = 0x80;
    res.cmp_a = (uintptr_t)reserverPtr; /* equal operands: C = 1, V = 0 */
    res.cmp_b = reserver;
    return res;
}

/* object_removePanelReserve(r0 = grid x, r1 = grid y, r5 = reserving object) -> r0 */
Next object_removePanelReserve(void) {
    RemovePanelReserveResult res = remove_panel_reserve(R0, R1, R5);
    R0 = res.released;
    R1 = res.panel_flags_or_owner;
    R2 = res.reserve_flag_or_lookup_address;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 0801BB6A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801BB6C: bl object_getPanelDataOffset */
    {
        LR = (u32)0x801BB70 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x801BB70);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801BB70);
    }
    /* 0801BB70: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0801BB76;
    }
    /* 0801BB72: beq locret_801BB76 */
    /* 0801BB74: ldr r0, [r0,#0x1c] */
    r0 = LD32(r0 + 0x1C);
L_0801BB76:;
    /* 0801BB76: pop {pc} */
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
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result){result.panelData};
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
    if (!(object->Flags & OBJECT_FLAG_UNK_20)) {
        return;
    }

    for (u32 y = LAST_PANEL_Y; y != 0; y--) {
        for (u32 x = LAST_PANEL_X; x != 0; x--) {
            PanelData *panel = call_object_getPanelDataOffset(x, y).panel;

            if (panel != 0 && (uintptr_t)panel->ReserverObjectPtr == (uintptr_t)object) {
                call_object_removePanelReserve(x, y, (uintptr_t)object);
            }
        }
    }
}

/* RemoveBattleObjectPanelReserves(r5 = battle object); r6 and r7 are left unchanged */
Next RemoveBattleObjectPanelReserves(void) {
    remove_battle_object_panel_reserves(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateSprite ── */
BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    OBJFLAG_UPDATE_ENABLE = 0x01,
    OBJFLAG_NO_SPRITE_TICK = 0x08,
    OBJFLAG_SKIP_TIMESTOP = 0x10,
    BATTLE_TIME_STOP_MASK = 0x04
};

/* SpriteUpdateResult layout with names for the frame and palette data. */
typedef struct {
    u32 resource_offset;
    u32 palette_row;
    u32 palette_record;
    u32 frame_data;
    u32 carry_overflow;
} SpriteFrameData;

typedef struct {
    struct updateSprite_out result;
    u32 palette_record;
    u32 frame_data;
    u32 carry_overflow;
} ObjectSpriteUpdate;

/* Tick the sprite unless the battle or the object's flags prevent updates. */
static ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                                     u32 carry_overflow) {
    ObjectSpriteUpdate update = {
        .palette_record = palette_record, .frame_data = frame_data, .carry_overflow = carry_overflow};

    BattlePauseQuery pause = query_battle_paused();
    if (pause.paused != 0) {
        update.result = (struct updateSprite_out){pause.paused, (uintptr_t)pause.game_state, pause.paused};
        return update;
    }

    u8 flags = obj->Flags;
    if ((flags & OBJFLAG_UPDATE_ENABLE) == 0) {
        update.result = (struct updateSprite_out){flags, OBJFLAG_UPDATE_ENABLE, flags & OBJFLAG_UPDATE_ENABLE};
        return update;
    }

    if (flags & OBJFLAG_NO_SPRITE_TICK) {
        update.result = (struct updateSprite_out){flags, OBJFLAG_NO_SPRITE_TICK, flags & OBJFLAG_NO_SPRITE_TICK};
        return update;
    }

    u32 time_stop_mask = OBJFLAG_SKIP_TIMESTOP;
    if ((flags & OBJFLAG_SKIP_TIMESTOP) == 0) {
        u32 stopped = battle_time_stop_flag();
        time_stop_mask = BATTLE_TIME_STOP_MASK;
        if (stopped != 0) {
            update.result = (struct updateSprite_out){stopped, time_stop_mask, stopped};
            return update;
        }
    }

    /* With collision data linked, PreventAnim freezes the sprite. */
    if (obj->CollisionDataPtr != 0) {
        u8 prevent_anim = obj->PreventAnim;
        if (prevent_anim != 0) {
            update.result = (struct updateSprite_out){prevent_anim, time_stop_mask, prevent_anim};
            return update;
        }
    }

    ObjectHeader *header = (ObjectHeader *)obj;

    /* Reload the animation only when its index changes. */
    u8 animation = obj->CurAnim;
    if (animation != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, animation);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        obj->CurAnimCopy = obj->CurAnim;
    }

    /* Advance the sprite and collect the resulting frame and palette data. */
    SpriteUpdateResult result = sprite_update_frame(header);
    SpriteFrameData frame;
    __builtin_memcpy(&frame, &result, sizeof(frame));

    update.result = (struct updateSprite_out){frame.resource_offset, frame.palette_row, frame.palette_row};
    update.palette_record = frame.palette_record;
    update.frame_data = frame.frame_data;
    update.carry_overflow = frame.carry_overflow;
    return update;
}

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj) {
    return update_object_sprite_frame(obj, 0, 0, 0).result;
}

Next object_updateSprite(void) {
    ObjectSpriteUpdate update = update_object_sprite_frame(
        G(BattleObject, R5), R2, R3, ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    R0 = update.result.r0;
    R1 = update.result.next_collision_accumulator;
    R2 = update.palette_record;
    R3 = update.frame_data;
    SET_FLAGS_ADD(update.carry_overflow, update.carry_overflow);
    SET_FLAGS_NZ(update.result.zn_operand);
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteTimestop ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
BattlePauseQuery query_battle_paused(void);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* object_updateSpriteTimestop (0801BBF4): advance a battle object's sprite unless the
 * battle is paused or the object's header flags say to skip it.
 * The object must be active and must not have the skip bit (bit 3) set. */
#define HEADER_FLAG_SKIP 0x08 /* bit 3 */

/* What one update hands back: the public result, plus the values and carry/overflow
 * flags that only the entry point passes on. */

/* The palette record, last value, carry and overflow passed in are returned unchanged
 * when the sprite is not advanced. */
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow) {
    /* Battle paused: the result is the pause check's. */
    BattlePauseQuery query = query_battle_paused();
    if (query.paused != 0) {
        return (SpriteTimestopOutcome){
            {query.paused, (uintptr_t)query.game_state, query.paused}, palette_record, last_value, carry, overflow};
    }

    /* Header flags: the result is the flag byte, the tested mask and the outcome of the bit test. */
    u32 headerFlags = header->Flags;
    if ((headerFlags & OBJECT_FLAG_ACTIVE) == 0) {
        return (SpriteTimestopOutcome){{headerFlags, OBJECT_FLAG_ACTIVE, headerFlags & OBJECT_FLAG_ACTIVE},
                                       palette_record,
                                       last_value,
                                       carry,
                                       overflow};
    }
    if (headerFlags & HEADER_FLAG_SKIP) {
        return (SpriteTimestopOutcome){{headerFlags, HEADER_FLAG_SKIP, headerFlags & HEADER_FLAG_SKIP},
                                       palette_record,
                                       last_value,
                                       carry,
                                       overflow};
    }

    /* Switch animation if the requested one differs from the one on screen. */
    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(objectAddr, anim);
        load_sprite_animation_data_sprite_loadAnimationData(objectAddr);
        obj->CurAnimCopy = obj->CurAnim;
    }

    /* Advance the sprite. Its values and flags are the result of this path:
     * carry and overflow are those of adding carry_overflow to itself. */
    SpriteUpdateResult update = sprite_update_frame(objectAddr);
    u32 addend = update.carry_overflow;
    return (SpriteTimestopOutcome){{update.sub_frame_offset, update.palette_row, update.palette_row},
                                   update.palette_record,
                                   update.last_sub_frame,
                                   (addend >> 31) != 0,
                                   ((addend ^ (addend + addend)) >> 31) != 0};
}

TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj) {
    return advance_sprite_timestop(objectAddr, header, obj, 0, 0, false, false).timestop;
}

/* object_updateSpriteTimestop(r5 = obj) -> r0 r1 r2 r3 nz c v */
Next object_updateSpriteTimestop(void) {
    SpriteTimestopOutcome result = advance_sprite_timestop(G(ObjectHeader, R5), G(ObjectHeader, R5),
                                                           G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.timestop.status, R1 = result.timestop.detail;
    R2 = result.palette_record, R3 = result.last_value;
    SET_FLAGS_NZ(result.timestop.nz_source);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickSpriteAnim_801BC24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24
call_battle_isPaused_battleObject_tickSpriteAnim_801BC24(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24){(u32)(uintptr_t)result.game_state,
                                                                             result.paused == 0};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24
call_battle_isTimeStop_battleObject_tickSpriteAnim_801BC24(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24){4, result == 0};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_tickSpriteAnim_801BC24(u32 animationIndex,
                                                                                ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_battleObject_tickSpriteAnim_801BC24(ObjectHeader *object) {
    return load_sprite_animation_data_sprite_loadAnimationData(object).palette_row;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline u32 call_sprite_update(ObjectHeader *header) {
    return sprite_update_frame(header).palette_row;
}

#define OBJ_FLAG_HIDDEN            0x08 /* this bit set: the object is not animated */
#define OBJ_FLAG_IGNORES_TIME_STOP 0x10 /* object keeps animating during time stop */

/* Advance a battle object's sprite animation for this frame, unless the battle
 * is paused, the object is inactive or hidden, or time is stopped for an object
 * that does not ignore it.
 * Returns the flag bit that rejected the object, or else the value handed back
 * by the last game function called. */
u32 tick_battle_object_sprite_anim(BattleObject *obj) {
    call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24 paused =
        call_battle_isPaused_battleObject_tickSpriteAnim_801BC24();
    if (!paused.z) {
        return paused.value;
    }

    u8 flags = obj->Flags;
    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        return OBJECT_FLAG_ACTIVE;
    }
    if (flags & OBJ_FLAG_HIDDEN) {
        return OBJ_FLAG_HIDDEN;
    }

    if (!(flags & OBJ_FLAG_IGNORES_TIME_STOP)) {
        call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24 timeStop =
            call_battle_isTimeStop_battleObject_tickSpriteAnim_801BC24();
        if (!timeStop.z) {
            return timeStop.value;
        }
    }

    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        /* The animation changed: load the new one and remember it. */
        call_sprite_setAnimation_battleObject_tickSpriteAnim_801BC24(anim, (ObjectHeader *)obj);
        u32 loaded = call_sprite_loadAnimationData_battleObject_tickSpriteAnim_801BC24((ObjectHeader *)obj);
        obj->CurAnimCopy = obj->CurAnim;
        return loaded;
    }

    /* Same animation: advance it. */
    return call_sprite_update((ObjectHeader *)obj);
}

/* battleObject_tickSpriteAnim_801BC24(r5 = battle object) -> r1 */
Next battleObject_tickSpriteAnim_801BC24(void) {
    R1 = tick_battle_object_sprite_anim(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectSprite ── */
u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TIME_STOP_BATTLE_FLAG = 4, /* battle flags bit 2: a time stop is freezing the battle */
};

/* UpdateBattleObjectSprite: advance one battle object's sprite for this frame.
 *
 * The update is skipped when the object is inactive, has sprite updates disabled,
 * is caught by an active time stop (unless flagged to keep updating through it),
 * or has collision data with its animation locked (PreventAnim set). A changed
 * CurAnim is applied and cached in CurAnimCopy before the sprite is advanced.
 *
 * The result has the layout of sprite_update's. When the update is skipped, it
 * carries the last flag mask tested as the palette row, and the two values passed
 * in unchanged. */
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value) {
    u8 flags = obj->Flags;

    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        return (SpriteUpdateResult){0, OBJECT_FLAG_ACTIVE, kept_palette_record, kept_last_value, 0};
    }
    if (flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        return (SpriteUpdateResult){0, OBJECT_FLAG_STOP_SPRITE_UPDATE, kept_palette_record, kept_last_value, 0};
    }

    /* The last mask tested, which callers can still see if the update is skipped. */
    u32 tested_mask = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    if (!(flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP)) {
        u32 battle_flags = battle_time_stop_flag();
        tested_mask = TIME_STOP_BATTLE_FLAG;
        if (battle_flags & TIME_STOP_BATTLE_FLAG) {
            return (SpriteUpdateResult){0, tested_mask, kept_palette_record, kept_last_value, 0};
        }
    }

    /* Objects with collision data and a locked animation do not animate. */
    if (obj->CollisionDataPtr != 0 && obj->PreventAnim != 0) {
        return (SpriteUpdateResult){0, tested_mask, kept_palette_record, kept_last_value, 0};
    }

    /* Apply a newly chosen animation, then advance the sprite one frame. */
    ObjectHeader *header = (ObjectHeader *)obj;
    u8 cur_anim = obj->CurAnim;
    if (cur_anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, cur_anim);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        /* re-read CurAnim: the animation calls may have changed it */
        obj->CurAnimCopy = obj->CurAnim;
    }
    return sprite_update_frame(header);
}

/* UpdateBattleObjectSprite(r5 = battle object) -> r1, r2, r3 */
Next UpdateBattleObjectSprite(void) {
    SpriteUpdateResult result = update_battle_object_sprite_UpdateBattleObjectSprite(G(BattleObject, R5), R2, R3);
    R1 = result.palette_row;
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_updateSpritePaused ── */

u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TIME_STOP_BATTLE_FLAG_object_updateSpritePaused = 0x4 /* battle flags bit 2: a time-stop holds the battle */
};

#define NZ_FROM_WHOLE_VALUE 0xFFFFFFFF

/* The operand whose doubling produces the given carry and overflow. */
static u32 carry_overflow_operand(bool carry, bool overflow) {
    u32 operand = 0;
    if (carry) {
        operand |= 1u << 31;
    }
    if (carry != overflow) {
        operand |= 1u << 30;
    }
    return operand;
}

/* Step the sprite of a battle object whose logic is paused: adopt a newly selected
 * animation, then advance the sprite one frame. Inactive objects, and the whole
 * battle while a time-stop is active, leave memory untouched. */
PausedSpriteResult step_paused_sprite(BattleObject *obj, u32 entry_palette_record, u32 entry_last_value, bool carry,
                                      bool overflow) {
    u8 flags = obj->Flags;
    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        SpriteUpdateResult skipped = {flags, OBJECT_FLAG_ACTIVE, entry_palette_record, entry_last_value,
                                      carry_overflow_operand(carry, overflow)};
        return (PausedSpriteResult){skipped, 0};
    }

    u32 battle_flags = battle_time_stop_flag();
    if (battle_flags & TIME_STOP_BATTLE_FLAG_object_updateSpritePaused) {
        SpriteUpdateResult frozen = {battle_flags, TIME_STOP_BATTLE_FLAG_object_updateSpritePaused,
                                     entry_palette_record, entry_last_value, carry_overflow_operand(carry, overflow)};
        return (PausedSpriteResult){frozen, battle_flags};
    }

    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        /* re-read CurAnim, as the original does: the animation calls may adjust it */
        obj->CurAnimCopy = obj->CurAnim;
    }

    SpriteUpdateResult updated = sprite_update_frame((ObjectHeader *)obj);
    return (PausedSpriteResult){updated, NZ_FROM_WHOLE_VALUE};
}

void update_paused_object_sprite(BattleObject *obj) {
    step_paused_sprite(obj, 0, 0, false, false);
}

Next object_updateSpritePaused(void) {
    PausedSpriteResult result = step_paused_sprite(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteAnimIfChanged_801BCD0 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* battleObject_updateSpriteAnimIfChanged_801BCD0: 0801BCD0-0801BCF4 THUMB, bn6f asm00_2.s:27348
 *
 * If the object's header flag bit 3 is set, skip the animation work. Otherwise, when the
 * current animation differs from the last one applied, load the new animation, remember it,
 * and then update the sprite.
 */

#define OBJECT_FLAG_SKIP_ANIM 0x08       /* header flag bit: skip the animation update */
#define ADDEND_CARRY_BIT      (1u << 31) /* x + x carries out when this bit of x is set */
#define ADDEND_SIGN_BIT       (1u << 30) /* this bit of x becomes the sign of x + x */

/* what the sprite update reports, member for member the layout of SpriteUpdateResult */
typedef struct {
    u32 resourceOffset; /* sub-frame resource offset */
    u32 paletteRow;     /* palette row index, also the source of N and Z */
    u32 paletteRecord;  /* address of the palette record */
    u32 lastValue;      /* last value the sprite update leaves */
    u32 carryAddend;    /* x such that x + x gives the C and V it leaves */
} SpriteFrameInfo;

/* obj and objAddr are the same object: obj for its fields, objAddr for the sprite calls.
 * The palette record, last value, carry and overflow passed in are kept when skipping. */
SpriteAnimRefresh refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
    BattleObject *obj, ObjectHeader *objAddr, u32 paletteRecord, u32 lastUpdateValue, bool carry, bool overflow) {
    SpriteAnimRefresh res;
    u8 objFlags = obj->Flags;

    /* Skip path: the flag test left a nonzero result, and C and V stay as they were. */
    if (objFlags & OBJECT_FLAG_SKIP_ANIM) {
        res.update.firstValue = objFlags;
        res.update.secondValue = OBJECT_FLAG_SKIP_ANIM;
        res.update.flagResult = OBJECT_FLAG_SKIP_ANIM;
        res.paletteRecord = paletteRecord;
        res.lastUpdateValue = lastUpdateValue;
        res.carryAddend = (carry ? ADDEND_CARRY_BIT : 0) | (carry != overflow ? ADDEND_SIGN_BIT : 0);
        return res;
    }

    /* Apply the new animation only when it differs from the last one applied. */
    u8 curAnim = obj->CurAnim;
    u8 curAnimCopy = obj->CurAnimCopy;
    if (curAnim != curAnimCopy) {
        set_sprite_animation_sprite_setAnimation(objAddr, curAnim);
        load_sprite_animation_data_sprite_loadAnimationData(objAddr);
        obj->CurAnimCopy = obj->CurAnim;
    }

    SpriteUpdateResult frame;
    frame = sprite_update_frame(objAddr);
    res.update.firstValue = frame.sub_frame_offset;
    res.update.secondValue = frame.palette_row;
    res.update.flagResult = frame.palette_row;
    res.paletteRecord = frame.palette_record;
    res.lastUpdateValue = frame.last_sub_frame;
    res.carryAddend = frame.carry_overflow;
    return res;
}

AnimUpdateResult battleObject_updateSpriteAnimIfChanged(BattleObject *obj, ObjectHeader *objAddr) {
    return refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(obj, objAddr, 0, 0, false, false)
        .update;
}

/* battleObject_updateSpriteAnimIfChanged_801BCD0(r5 = object) -> r0 r1 r2 r3 nz c v */
Next battleObject_updateSpriteAnimIfChanged_801BCD0(void) {
    SpriteAnimRefresh res = refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
        G(BattleObject, R5), G(ObjectHeader, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = res.update.firstValue;
    R1 = res.update.secondValue;
    R2 = res.paletteRecord;
    R3 = res.lastUpdateValue;
    SET_FLAGS_ADD(res.carryAddend, res.carryAddend);
    SET_FLAGS_NZ(res.update.flagResult);
    RETURN_TO_CALLER();
}

/* ── battleObject_animationAndSpriteUpdate_801BCF4 ── */
/* Bits of oObjectHeader_Flags that gate the per-frame sprite update. */
enum {
    OBJF_HAS_SPRITE = 0x01,      /* clear: this object's sprite is not animated */
    OBJF_FROZEN = 0x08,          /* set: sprite update disabled entirely */
    OBJF_IGNORE_TIMESTOP = 0x10, /* set: keeps animating while time is stopped */
};

BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Per-frame sprite update for one battle object: load a new animation if the
 * object's current one changed, then advance the sprite. Skipped while the
 * battle is paused or time is stopped (unless the object's flags exempt it),
 * for objects without an animated sprite or with updates frozen, and for
 * collidable objects whose current animation is locked. */
void battle_object_update_sprite_battleObject_animationAndSpriteUpdate_801BCF4(BattleObject *obj) {
    if (query_battle_paused().paused != 0) {
        return;
    }

    u8 flags = obj->Flags;
    if (!(flags & OBJF_HAS_SPRITE)) {
        return;
    }
    if (flags & OBJF_FROZEN) {
        return;
    }
    if (!(flags & OBJF_IGNORE_TIMESTOP) && battle_time_stop_flag() != 0) {
        return;
    }

    /* Only objects with collision data can lock their animation. */
    if (obj->CollisionDataPtr != 0 && obj->PreventAnim != 0) {
        return;
    }

    ObjectHeader *header = (ObjectHeader *)obj;
    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, anim);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        /* Re-read CurAnim: the sprite calls may have touched it. */
        obj->CurAnimCopy = obj->CurAnim;
    }

    sprite_update_frame(header);
}

/* battleObject_animationAndSpriteUpdate_801BCF4(r5 = battle object) -> r5 (unchanged) */
Next battleObject_animationAndSpriteUpdate_801BCF4(void) {
    u32 object = R5;
    battle_object_update_sprite_battleObject_animationAndSpriteUpdate_801BCF4(G(BattleObject, object));
    R5 = object;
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
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    PANEL_LIST_END = 0x7F,        /* terminator of a panel offset list */
    PANEL_SPEC_ALL_PANELS = 0x80, /* spec bit 7: scan the whole field by panel flags */
    PANEL_SPEC_INDEX = 0x7F,      /* spec bits 0-6: offset list or flag filter index */
    PANEL_OFFSET_PAIR_BYTES = 2,  /* one list entry: signed dx, then signed dy */
    FIELD_COLUMNS = 6,
    FIELD_ROWS = 3
};

/* Spawn an effect object at the screen position of a panel. */
static void spawn_effect_on_panel(u32 panelX, u32 panelY, u32 spawnArg, u32 effect) {
    call_object_getCoordinatesForPanels_result pos = call_object_getCoordinatesForPanels(panelX, panelY);
    spawn_effect_object_0(pos.x, pos.y, spawnArg, effect);
}

/* Spawn `effect` on a set of panels chosen by `spec`:
 *  - bit 7 clear, index 0: nothing;
 *  - bit 7 clear: each valid panel of an offset list around (panelX, panelY),
 *    with X offsets mirrored to the object's alliance;
 *  - bit 7 set: every panel of the field that passes a panel flag filter. */
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result) {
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
                u32 y = panelY + list[offset + 1];
                offset += PANEL_OFFSET_PAIR_BYTES;

                if (call_object_isValidPanel(x, y) != 0) {
                    spawn_effect_on_panel(x, y, listSpawnArg, effect);
                }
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
                if (call_object_checkPanelParameters(x, y, required, forbidden) != 0) {
                    spawn_effect_on_panel(x, y, 0, effect);
                }
            }
        }
        result->panelY = 0;
        result->effectOrRequired = required;
        result->specOrForbidden = forbidden;
    }
}

/* Spawn the panel effects and return the values left for the caller. */
PanelEffectsResult panel_effects_values(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg) {
    PanelEffectsResult result;
    spawn_panel_effects(panelX, panelY, effect, spec, object, listSpawnArg, &result);
    return result;
}

/* battleObject_spawnPanelEffects_801BD3C(r0 = panel X, r1 = panel Y, r2 = effect, r3 = panel spec,
 *             r4 = object, r7 = spawn argument for list effects) */
Next battleObject_spawnPanelEffects_801BD3C(void) {
    u32 object = R4, caller_r5 = R5; /* spawning can change these; the caller gets them back */
    PanelEffectsResult result = panel_effects_values(R0, R1, R2, R3, object, R7);
    R1 = result.panelY;
    R2 = result.effectOrRequired;
    R3 = result.specOrForbidden;
    R4 = object;
    R5 = caller_r5;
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

VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d) {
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
    if (from > to) {
        return greaterBit;
    }
    if (from < to) {
        return lessBit;
    }
    return 0;
}

/* Returns an 8-direction bitmask pointing from (fromX, fromY) toward (toX, toY).
 * Bits combine for diagonals. */
u32 calc8DirBitmaskTowardsPoint(s32 fromX, s32 fromY, s32 toX, s32 toY) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r6 = R6, r7 = R7, lr = LR, c = cpu.c;
    /* 0801BE2A: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE3C | 1u;
        CALL_LEAF(sprite_load, 0x801BE3C);
        SYNC_CHECK(0x801BE3C, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801BE3C);
    }
    /* 0801BE3C: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE40 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x801BE40);
        SYNC_CHECK(0x801BE40, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801BE40);
    }
    /* 0801BE40: lsr r0, r6, #0x18 */
    r0 = (r6 >> 24);
    /* 0801BE42: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0801BE4C;
    }
    /* 0801BE44: beq loc_801BE4C */
    /* 0801BE46: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE4A | 1u;
        CALL_LEAF(sprite_hasShadow, 0x801BE4A);
        SYNC_CHECK(0x801BE4A, R2, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801BE4A);
    }
    /* 0801BE4A: b loc_801BE50 */
    goto L_0801BE50;
L_0801BE4C:;
    /* 0801BE4C: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE50 | 1u;
        CALL_LEAF(sprite_noShadow, 0x801BE50);
        SYNC_CHECK(0x801BE50, R2, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801BE50);
    }
L_0801BE50:;
    /* 0801BE50: lsl r0, r6, #8 */
    r0 = (r6 << 8);
    /* 0801BE52: lsr r0, r0, #0x18 */
    {
        u32 t = (r0 >> 24);
        c = ((r0 >> 23) & 1);
        r0 = t;
    }
    /* 0801BE54: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 0801BE56: mov r0, #0xff */
    r0 = 0xFF;
    /* 0801BE58: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 0801BE5A: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE5E | 1u;
        CALL_LEAF(object_getFlip, 0x801BE5E);
        SYNC_CHECK(0x801BE5E, R2, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801BE5E);
    }
    /* 0801BE5E: bl sprite_setFlip */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE62 | 1u;
        CALL_LEAF(sprite_setFlip, 0x801BE62);
        SYNC_CHECK(0x801BE62, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801BE62);
    }
    /* 0801BE62: mov r0, #1 */
    r0 = 1;
    /* 0801BE64: pop {r6,r7,pc} */
    {
        u32 a = SP;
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

/* The start of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x22];
    u16 unk_22;
    u8 pad_24[2];
    u16 unk_26;
} ResetBattleBuffersRecord;

enum { DWORD_20352E0_BYTES = 0x30, BYTE_203EB50_BYTES = 0x50, UNK_22_INITIAL = 0x20, UNK_26_INITIAL = 0xFFFF };

/* Zero a battery of battle-related RAM blocks and initialise their first fields. */
void reset_battle_buffers(void) {
    ResetBattleBuffersRecord *battle_struct = (ResetBattleBuffersRecord *)&eStruct2035280;

    /* Zero the main battle state struct. */
    call_zero_fill_by_word_sub_801BE70(A_eStruct2035280, sizeof(eStruct2035280));

    /* Initialise its two non-zero fields. */
    battle_struct->unk_22 = UNK_22_INITIAL;
    battle_struct->unk_26 = UNK_26_INITIAL;

    /* Zero the two sibling buffers. */
    call_zero_fill_by_word_sub_801BE70(A_dword_20352E0, DWORD_20352E0_BYTES);
    call_zero_fill_by_word_sub_801BE70(A_byte_203EB50, BYTE_203EB50_BYTES);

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
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits) {
    u32 updated_flags = eStruct2035280.UnkFlags_44 | flag_bits;
    eStruct2035280.UnkFlags_44 = updated_flags;
    return updated_flags;
}

/* flagSetBits_eStruct2035280_801BEB8(r0 = bits) -> r1 = eStruct2035280 address, r2 = updated flags
 * word */
Next flagSetBits_eStruct2035280_801BEB8(void) {
    R2 = set_status_bits_flagSetBits_eStruct2035280_801BEB8(R0);
    R1 = A_eStruct2035280;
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

Next flags_clearBits_20352C4_801BEC2(void) {
    R2 = clear_flag_bits(R0);
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_SetRequestBits_801BECC ── */
/* eStruct2035280 keeps a request-bit word that the header struct leaves as
 * padding. Sets the bits in request_bits in that word and returns the struct's
 * address and the updated word. */

/* eStruct2035280's layout as this function uses it */
typedef struct {
    u8 pad_00[0x40];
    u32 RequestBits;
} Struct2035280Requests;

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits) {
    Struct2035280Requests *requests = (Struct2035280Requests *)&eStruct2035280;
    SetRequestBitsResult result;
    result.base = A_eStruct2035280;
    result.bits = requests->RequestBits | request_bits;
    requests->RequestBits = result.bits;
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

/* The flags word of eStruct2035280, layout as this function uses it
 * (the header struct has only padding there). */
typedef struct {
    u8 pad_00[0x40];
    u32 Flags;
} Struct2035280FlagsLayout;

/* Clear the bits in `mask` in the eStruct2035280 flags word and store it back.
 * Returns the struct address and the updated flags value. */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask) {
    FlagsClearResult result;
    Struct2035280FlagsLayout *block = (Struct2035280FlagsLayout *)&eStruct2035280;
    u32 flags = block->Flags;

    flags &= ~mask;
    block->Flags = flags;

    result.struct_addr = A_eStruct2035280;
    result.new_flags = flags;
    return result;
}

/* flags_clearBits_eStruct2035280_801BED6(r0 = mask) -> r1 = struct address, r2 = new flags; NZ from r2 */
Next flags_clearBits_eStruct2035280_801BED6(void) {
    FlagsClearResult result = flags_clear_bits_eStruct2035280(R0);
    R1 = result.struct_addr;
    R2 = result.new_flags;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchFlaggedUpdates_801BEE0 ── */
/* Offset in eStruct2035280 of the bitmask of battle updates to run this frame. */
#define BATTLE_UPDATE_FLAGS_OFFSET 0x40

/* Call one update handler through its code address (r0 holds that address, as in the original). */
static void call_update_handler(
    u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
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
        if (requested) {
            call_update_handler(LD32(R6));
        }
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void run_flagged_callbacks(u32 entry_r4) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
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

/* V is whatever the last callback left in the original. */
Next runFlaggedCallbacks_801BF64(void) {
    run_flagged_callbacks(R4);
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
void load_chip_preview_gfx_from_hand_table(u32 alliance);

/* Loads the chip icon graphics for the chip-selection preview from the hand table of alliance 1. */
static void load_chip_preview_gfx_init(void) {
    load_chip_preview_gfx_from_hand_table(1);
}

/* battle_loadChipPreviewGfxInit_801BFEE: no arguments of its own and no computed results. */
Next battle_loadChipPreviewGfxInit_801BFEE(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    load_chip_preview_gfx_init();
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxDefault_801BFF8 ── */
void load_chip_preview_gfx_from_hand_table(u32 alliance);

/* Load the chip preview graphics from the default hand table, that of alliance 0. */
static void load_chip_preview_gfx_default(void) {
    load_chip_preview_gfx_from_hand_table(0);
}

/* battle_loadChipPreviewGfxDefault_801BFF8: 0801BFF8-0801C002 THUMB
 * inputs: r4 r6 r7 r10 lr; outputs: r4 r5 r6 r7 */
Next battle_loadChipPreviewGfxDefault_801BFF8(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    load_chip_preview_gfx_default();
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxFromHandTable_801C002 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
} call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002
call_battle_getSelectedChipForUse_800ED90_battle_loadChipPreviewGfxFromHandTable_801C002(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002){
        R0, R1, R2, R3, R4, R5, R6, R7};
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    return get_battle_effects_GetBattleEffects();
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_load_chip_preview_gfx_from_hand_table_chipData *
call_getChip8021DA8_battle_loadChipPreviewGfxFromHandTable_801C002(u32 which_chip) {
    return G(Rec_load_chip_preview_gfx_from_hand_table_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_loadChipPreviewGfxFromHandTable_801C002(u32 src,
                                                                                                        u32 dest,
                                                                                                        u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Each hand slot has its own preview graphics area in VRAM. */
void load_chip_preview_gfx_from_hand_table(u32 alliance) {
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 dest = 0x06016A00;

    for (u32 remaining = 6; remaining != 0; --remaining, entry += 1, dest += 0x80) {
        if (!entry->unk_00_u8 || entry->unk_03 != alliance) {
            continue;
        }

        call_battle_getSelectedChipForUse_800ED90_result_battle_loadChipPreviewGfxFromHandTable_801C002 selected =
            call_battle_getSelectedChipForUse_800ED90_battle_loadChipPreviewGfxFromHandTable_801C002(
                (u32)(uintptr_t)entry->unk_04, (uintptr_t)entry, remaining);
        if (!selected.r3) {
            continue;
        }

        u32 gfx;
        if (alliance == 1 && call_GetBattleMode_battle_loadChipPreviewGfxFromHandTable_801C002() != 1 &&
            (call_GetBattleEffects_battle_loadChipPreviewGfxFromHandTable_801C002() & 8)) {
            /* Hide the opposing side's chip preview. */
            gfx = A_dword_872CE94;
        } else {
            u32 chipId = selected.r0 == 0xFFFF ? 0 : selected.r0 & 0x1FF;
            Rec_load_chip_preview_gfx_from_hand_table_chipData *chipData =
                call_getChip8021DA8_battle_loadChipPreviewGfxFromHandTable_801C002(chipId);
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
void draw_chip_counts_oam(u32 side);

/* Request the end of battle by running the chip-count OAM drawing routine for side 1. */
static void request_end_battle(void) {
    draw_chip_counts_oam(1);
}

/* battle_RequestEndBattle_801C06E: no own results. The caller's values that must
 * survive the call are held across it. */
Next battle_RequestEndBattle_801C06E(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    request_end_battle();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipCountsOAMWithRetvalZero_801C078 ── */
void draw_chip_counts_oam(u32 side);

/* Queue the OAM entries for the selected-chip counts, always passing side 0. */
static void draw_chip_counts_oam_side_zero(void) {
    draw_chip_counts_oam(0);
}

/* 0801C078: calls the chip-count OAM drawer with a zero argument and returns */
Next battle_drawChipCountsOAMWithRetvalZero_801C078(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    draw_chip_counts_oam_side_zero();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipCountsOAM_801C082 ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
u32 alliance_direction_offset(u32 alliance);
u32 flip_direction(u32 a, u32 b);
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    ACTOR_SLOTS = 6,
    FIRST_SLOT_ICON_ATTR2 = 0xAB50, /* tile and palette of the first slot's chip icon */
    ICON_ATTR2_PER_SLOT = 4,        /* each slot has its own icon tiles */
    AI_FLAG_HIDE_CHIP_ICONS = 0x100000,
    ICON_CENTER_OFFSET_X = 8,
    ICON_STACK_STEP_X = 2,
    ICON_STACK_STEP_Y = 2,
    OAM_X_MASK = 0x1FF,
    ICON_OAM_ATTR01 = 0x40000000, /* size bits of the icon sprite */
    ICON_OAM_LAYER = 2,
    ICON_OAM_ORDER_BASE = 0xD0,
};

/* Draw a stack of chip icons for each active object on the requested side. */
void draw_chip_counts_oam(u32 side) {
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 attr2 = FIRST_SLOT_ICON_ATTR2;

    for (u32 remaining = ACTOR_SLOTS; remaining != 0; --remaining, entry += 1, attr2 += ICON_ATTR2_PER_SLOT) {
        if (!entry->unk_00_u8 || entry->unk_03 != side) {
            continue;
        }

        if (read_ai_data_flags_GetAIDataUnk0x48Flag(entry->unk_04).flags & AI_FLAG_HIDE_CHIP_ICONS) {
            continue;
        }

        u32 count = select_chip_for_use(entry->unk_04, (uintptr_t)entry, &eStruct2035280, remaining, attr2).chips_held;
        if (count == 0) {
            continue;
        }

        BattleState *battleState = eToolkit.BattleStatePtr;
        u32 direction = 0u - alliance_direction_offset(battleState->PlayerSide);

        BattleObject *object = entry->unk_04;
        u32 flip = flip_direction(object->Alliance, object->DirectionFlip);

        ScreenProjection screen =
            project_object_to_screen((Rec_draw_and_refresh_hp_gauges_position *)&entry->unk_04->X);
        if (!screen.visible) {
            continue;
        }

        /* Mirror the horizontal offset for the player's side. */
        u32 x = (screen.x + ((s8)entry->unk_01 - 1) * direction - ICON_CENTER_OFFSET_X) & OAM_X_MASK;
        u32 y = (screen.y + (s8)entry->unk_02) & 0xFF;
        u32 xStep = ICON_STACK_STEP_X * direction * flip;

        /* Stack the icons diagonally, wrapping Y independently of X. */
        for (; count != 0; --count) {
            u32 attr01 = ICON_OAM_ATTR01 + (x << 16) + y;
            queue_sprite_oam_entry(attr01, attr2, ICON_OAM_LAYER, ICON_OAM_ORDER_BASE + count);
            x -= xStep;
            y = (y - ICON_STACK_STEP_Y) & 0xFF;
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
u32 step_toward_target_easeStepTowardTarget_801C1D0(u32 value, u32 target, BattleObject *object);
u32 ease_value_toward_target(u32 value, u32 target, BattleObject *object);

/* The actor an HP meter follows; layout as this function uses it. */
typedef struct HpMeterOwner {
    u8 pad_00[0x24];
    u16 HP;
    u8 pad_26[0x2E];
    Rec_update_hp_meters_state *State;
} HpMeterOwner;

enum {
    HP_METER_COUNT = 4,
    HP_METER_ACTIVE = 1,
    /* byte offsets into the HP adjustment handler table */
    HP_STEP_RISING = 0,
    HP_STEP_FALLING = 4,
    METER_EFFECT_HOLD_FRAMES = 2,
    HP_METER_RESET = 0x0B0B0B0B
};

/* Update the four battle HP meters and their display timers. */
static void update_hp_meters(void) {
    Rec_byte_203EB50 *meter = byte_203EB50;

    for (u32 remaining = HP_METER_COUNT; remaining != 0; --remaining, meter++) {
        if (!(meter->unk_00 & HP_METER_ACTIVE)) {
            continue;
        }

        HpMeterOwner *owner = (HpMeterOwner *)meter->unk_0C;
        u32 displayedHP = meter->unk_02;
        u32 actualHP = owner->HP;

        if (actualHP == 0) {
            /* Disable the meter when its owner runs out of HP. */
            displayedHP = 0;
            meter->unk_00 = 0;
        } else if (displayedHP != actualHP) {
            /* Ease the shown HP up or down toward the real HP. */
            u32 step = displayedHP < actualHP ? HP_STEP_RISING : HP_STEP_FALLING;

            switch (step) {
            case HP_STEP_RISING:
                displayedHP =
                    step_toward_target_easeStepTowardTarget_801C1D0(displayedHP, actualHP, (BattleObject *)meter);
                break;
            case HP_STEP_FALLING:
                displayedHP = ease_value_toward_target(displayedHP, actualHP, (BattleObject *)meter);
                break;
            default: /* no other table entries */
                break;
            }
            meter->unk_10 = HP_METER_RESET;
        } else {
            Rec_update_hp_meters_state *state = owner->State;

            if (state->unk_08 != 0) {
                /* Keep the meter effect active for two more frames. */
                meter->unk_08 = 1;
                meter->unk_09 = METER_EFFECT_HOLD_FRAMES;
            } else {
                if (meter->unk_09 == 0) {
                    continue;
                }

                if (--meter->unk_09 == 0) {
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
enum { EASING_STEP_BONUS = 2 };

/* Advance by one eighth of the remaining gap plus a fixed bonus,
 * clamping the result at the target. */
u32 step_toward_target_easeStepTowardTarget_801C1D0(u32 value, u32 target, BattleObject *object) {
    /* Enter the easing state and set its counter. */
    object->CurState = BATTLE_OBJECT_CUR_STATE_EASING_TOWARD_TARGET;
    object->CurAction = CUR_ACTION_STEP_TOWARD;

    s32 gap = target - value;
    u32 result = value + ((gap >> 3) + EASING_STEP_BONUS);

    if ((s32)result > (s32)target) {
        result = target;
    }
    return result;
}

/* easeStepTowardTarget_801C1D0(value, target, object) -> adjusted value */
Next easeStepTowardTarget_801C1D0(void) {
    R0 = step_toward_target_easeStepTowardTarget_801C1D0(R0, R1, G(BattleObject, R4));
    RETURN_TO_CALLER();
}

/* ── easeValueTowardTarget_801C1EA ── */
/* Minimum amount the value moves toward the target each call. */
enum { EASE_FIXED_STEP = 2 };

/* Moves value one eighth of the way toward target, plus a fixed step,
 * without ever going below target. Also sets the object's state and action
 * to 1. Returns the new value. */
u32 ease_value_toward_target(u32 value, u32 target, BattleObject *object) {
    object->CurState = 1;
    object->CurAction = 1;

    s32 distance = value - target;
    s32 step = (distance >> 3) + EASE_FIXED_STEP;
    u32 eased = value - step;

    if ((s32)eased >= (s32)target) {
        return eased;
    }
    return target;
}

/* easeValueTowardTarget_801C1EA(r0 = value, r1 = target, r4 = object) -> r0 */
Next easeValueTowardTarget_801C1EA(void) {
    R0 = ease_value_toward_target(R0, R1, G(BattleObject, R4));
    RETURN_TO_CALLER();
}

/* ── battle_renderHpOverlays_801C202 ── */
void render_hp_digits(Rec_render_hp_digits_r4 *source, u32 *readout);
void decompress_portrait_tiles(Rec_decompress_portrait_tiles_r4 *r4, u32 r5, u8 *r7);
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    HP_OVERLAY_ACTIVE = 0x02,
    HP_OVERLAY_FIXED_POSITION = 0x04,
    HP_OVERLAY_NO_X_ADJUSTMENT = 0x08,
    HP_OVERLAY_COUNT = 4,
    HP_TILES_PER_OVERLAY = 8,
    HP_TILE_VRAM_STRIDE = 0x100,
    HP_SPRITE_LAYER = 2,
    HP_SPRITE_ORDER = 0xDF
};

#define HP_TILE_VRAM_START       0x06016600
#define HP_SPRITE_POSITION_MASK  0x01FF00FF
#define HP_SPRITE_SHAPE_AND_SIZE 0x80004000 /* wide 32x16 sprite */
#define HP_SPRITE_ATTR2_BASE     0xEB30     /* first HP tile, priority and palette */

/* Scratch readout, layout as this function uses it: four digit slots and an x adjustment. */
typedef union {
    u32 words[2];
    struct {
        u8 digits[4];
        u32 xOffset;
    };
} HpReadout;

/* Queue the sprite of one HP readout, unless the object it follows is off screen. */
static void queue_hp_overlay(Rec_queue_hp_overlay_overlay *overlay, Rec_render_hp_digits_r4 *source,
                             const HpReadout *readout, u32 tileOffset) {
    u32 x, y;

    if (overlay->unk_00 & HP_OVERLAY_FIXED_POSITION) {
        Camera *camera = eToolkit.CameraPtr;
        s32 cameraY = (s32)camera->Y >> 16;

        x = overlay->unk_04 + readout->xOffset;
        y = overlay->unk_05 - cameraY;
    } else {
        /* Follow the battle object using signed pixel offsets. */
        BattleObject *object = (BattleObject *)source->unk_0C;
        ScreenProjection position = project_object_to_screen((Rec_draw_and_refresh_hp_gauges_position *)&object->X);

        if (!position.visible) {
            return;
        }

        x = position.x + (s8)overlay->unk_04 + readout->xOffset;
        y = position.y + (s8)overlay->unk_05;
    }

    u32 attr01 = (((x << 16) | y) & HP_SPRITE_POSITION_MASK) | HP_SPRITE_SHAPE_AND_SIZE;
    queue_sprite_oam_entry(attr01, HP_SPRITE_ATTR2_BASE + tileOffset, HP_SPRITE_LAYER, HP_SPRITE_ORDER);
}

/* Draw the floating HP readouts of all active slots. */
static void render_hp_overlays(void) {
    u32 tileVram = HP_TILE_VRAM_START;
    u32 tileOffset = 0;
    HpReadout readout;

    /* Each overlay reserves eight tiles, even when inactive. */
    for (u32 i = 0; i < HP_OVERLAY_COUNT; i++) {
        Rec_queue_hp_overlay_overlay *overlay = (Rec_queue_hp_overlay_overlay *)&byte_203EB50[i];

        if (overlay->unk_00 & HP_OVERLAY_ACTIVE) {
            Rec_render_hp_digits_r4 *source = (Rec_render_hp_digits_r4 *)&byte_203EB50[i];

            render_hp_digits(source, readout.words);
            decompress_portrait_tiles((Rec_decompress_portrait_tiles_r4 *)&byte_203EB50[i], tileVram, readout.digits);

            if (overlay->unk_00 & HP_OVERLAY_NO_X_ADJUSTMENT) {
                readout.xOffset = 0;
            }

            queue_hp_overlay(overlay, source, &readout, tileOffset);
        }

        tileVram += HP_TILE_VRAM_STRIDE;
        tileOffset += HP_TILES_PER_OVERLAY;
    }
}

Next battle_renderHpOverlays_801C202(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    render_hp_overlays();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── renderHpDigits_801C296 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_bcd_convert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

enum {
    HP_FLAG_SHOW_MISSING = 0x10, /* show max HP minus current HP */
    HP_DIGIT_COUNT = 4,
    HP_DIGIT_BITS = 4,
    HP_DIGIT_MASK = 0xF,
    HP_X_OFFSET_BASE = 0x20, /* pixels; each digit adds 4 */
    HP_GLYPH_BLANK = 0xA,
    HP_GLYPH_UNCHANGED = 0xB,
};

/* word indices of the readout buffer */
enum {
    HP_READOUT_GLYPHS_WORD = 0,   /* four glyph bytes */
    HP_READOUT_X_OFFSET_WORD = 1, /* x-pixel offset */
};

/* Render a 4-digit HP readout for `source`.
 * Leading positions are blanked, and digits that match the previous
 * render are marked as unchanged. */
void render_hp_digits(Rec_render_hp_digits_r4 *source, u32 *readout) {
    u8 *glyphs = (u8 *)&readout[HP_READOUT_GLYPHS_WORD];
    u32 flags = source->unk_00;
    u32 current_hp = source->unk_02;

    u32 shown_hp = current_hp;
    if (flags & HP_FLAG_SHOW_MISSING) {
        Rec_render_hp_digits_ref *max_hp_ref = source->unk_0C;
        u32 max_hp = max_hp_ref->unk_26;
        shown_hp = max_hp - current_hp;
    }

    u32 bcd = call_bcd_convert(shown_hp);

    /* one glyph per digit, lowest digit first */
    for (u32 i = 0; i < HP_DIGIT_COUNT; i++) {
        glyphs[i] = (bcd >> (i * HP_DIGIT_BITS)) & HP_DIGIT_MASK;
    }

    u32 digit_count = call_count_hex_digits(bcd);
    s32 x_offset = (digit_count << 2) - HP_X_OFFSET_BASE;
    readout[HP_READOUT_X_OFFSET_WORD] = x_offset;

    /* Right-justify: blank the positions above the highest digit. */
    for (u32 i = digit_count; i < HP_DIGIT_COUNT; i++) {
        glyphs[i] = HP_GLYPH_BLANK;
    }

    /* Read the previous render, save the new one, then compare them. */
    u32 previous = source->unk_10;
    u32 current = readout[HP_READOUT_GLYPHS_WORD];
    source->unk_10 = current;

    for (u32 i = 0; i < HP_DIGIT_COUNT; i++) {
        u32 new_digit = current & HP_DIGIT_MASK;
        u32 old_digit = previous & HP_DIGIT_MASK;
        u32 glyph = (new_digit == old_digit) ? HP_GLYPH_UNCHANGED : new_digit;
        glyphs[i] = glyph;
        current >>= 8;
        previous >>= 8;
    }
}

/* renderHpDigits_801C296(r3, r4=source object, r6, r7=destination readout) -> r3 r4 r6 r7 */
Next renderHpDigits_801C296(void) {
    render_hp_digits(G(Rec_render_hp_digits_r4, R4), G(u32, R7));
    RETURN_TO_CALLER();
}

/* ── chatbox_uploadFrameTileGFX_801C304 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    DIGIT_COUNT_chatbox_uploadFrameTileGFX_801C304 = 4,
    BLANK_DIGIT = 0xB,                                    /* digit slot that draws nothing */
    TILE_BYTES_chatbox_uploadFrameTileGFX_801C304 = 0x20, /* one 4bpp tile */
    LOWER_TILE_OFFSET = 0x80                              /* VRAM distance to a digit's second tile */
};

/* Queue a digit's two consecutive source tiles: one at the destination, the other
 * further into VRAM. */
static void queue_two_tiles(u32 src, u32 dst) {
    queue_eight_word_transfer(src, dst, TILE_BYTES_chatbox_uploadFrameTileGFX_801C304);
    queue_eight_word_transfer(src + TILE_BYTES_chatbox_uploadFrameTileGFX_801C304, dst + LOWER_TILE_OFFSET,
                              TILE_BYTES_chatbox_uploadFrameTileGFX_801C304);
}

/* Upload the tiles of a four-digit battle overlay to VRAM.
 * The record's style byte selects one of the tile source tables. The digits are
 * walked from the last to the first; each non-blank one queues its two tiles.
 * The destination advances by one tile per digit slot, blank or not. */
void decompress_portrait_tiles(Rec_decompress_portrait_tiles_r4 *overlay, u32 tile_vram, u8 *digits) {
    u8 style = overlay->unk_08;
    u32 *tile_sources = off_801C34C[style];
    u32 dest = tile_vram;
    for (s32 i = DIGIT_COUNT_chatbox_uploadFrameTileGFX_801C304 - 1; i >= 0; i--) {
        u8 digit = digits[i];
        if (digit != BLANK_DIGIT) {
            u32 digit_source = tile_sources[digit];
            queue_two_tiles(digit_source, dest);
        }
        dest += TILE_BYTES_chatbox_uploadFrameTileGFX_801C304;
    }
}

Next chatbox_uploadFrameTileGFX_801C304(void) {
    /* R3-R7 are preserved by the original (push/pop restores them). */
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
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR;
L_0801C368:;
    /* 0801C368: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801C36A: mov r0, r10 */
    r0 = r10;
    /* 0801C36C: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801C36E: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801C370: bl battle_getSideCounterValue_802D1B4 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R10) LR = (u32)0x801C374 | 1u;
        CALL_LEAF(battle_getSideCounterValue_802D1B4, 0x801C374);
        SYNC_CHECK(0x801C374, R2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C374);
    }
    /* 0801C374: ldr r1, dword_801C444 // =0x600c980 */
    r1 = 0x600C980;
    /* 0801C376: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0801C378: bl sprite_drawRightAligned3DigitNumber */
    {
        R1 = r1;
        SYNC_SNAP(R10) LR = (u32)0x801C37C | 1u;
        CALL_LEAF(sprite_drawRightAligned3DigitNumber, 0x801C37C);
        SYNC_CHECK(0x801C37C, R10);
        lr = LR;
        RET_ASSERT(0x801C37C);
    }
    /* 0801C37C: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0801C37E: ldr r1, off_801C454 // =byte_3001670 */
    r1 = A_byte_3001670;
    /* 0801C380: mov r2, #0 */
    r2 = 0;
    /* 0801C382: bl battle_queueGfxByThreshold_801C3EE */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R10) LR = (u32)0x801C386 | 1u;
        CALL_LEAF(battle_queueGfxByThreshold_801C3EE, 0x801C386);
        SYNC_CHECK(0x801C386, R10);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801C386);
    }
    /* 0801C386: mov r0, r10 */
    r0 = r10;
    /* 0801C388: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801C38A: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801C38C: bl getBattleSideCounter */
    {
        R0 = r0;
        SYNC_SNAP(R2, R10) LR = (u32)0x801C390 | 1u;
        CALL_LEAF(getBattleSideCounter, 0x801C390);
        SYNC_CHECK(0x801C390, R2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C390);
    }
    /* 0801C390: ldr r1, dword_801C448 // =0x600ca40 */
    r1 = 0x600CA40;
    /* 0801C392: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0801C394: bl sprite_drawRightAligned3DigitNumber */
    {
        R1 = r1;
        SYNC_SNAP(R10) LR = (u32)0x801C398 | 1u;
        CALL_LEAF(sprite_drawRightAligned3DigitNumber, 0x801C398);
        SYNC_CHECK(0x801C398, R10);
        lr = LR;
        RET_ASSERT(0x801C398);
    }
    /* 0801C398: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0801C39A: ldr r1, off_801C458 // =word_3001684 */
    r1 = A_word_3001684;
    /* 0801C39C: mov r2, #1 */
    r2 = 1;
    /* 0801C39E: bl battle_queueGfxByThreshold_801C3EE */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R10) LR = (u32)0x801C3A2 | 1u;
        CALL_LEAF(battle_queueGfxByThreshold_801C3EE, 0x801C3A2);
        SYNC_CHECK(0x801C3A2, R10);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801C3A2);
    }
    /* 0801C3A2: pop {pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, c = cpu.c, v = cpu.v;
    /* 0801C3A4: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801C3A6: mov r6, r1 */
    r6 = r1;
    /* 0801C3A8: cmp r0, #0x64 */
    if (r0 != 0x64) {
        goto L_0801C3B2;
    }
    /* 0801C3AA: bne loc_801C3B2 */
    /* 0801C3AC: mov r0, #1 */
    r0 = 1;
    /* 0801C3AE: lsl r0, r0, #8 */
    r0 = (r0 << 8);
    /* 0801C3B0: b loc_801C3C8 */
    goto L_0801C3C8;
L_0801C3B2:;
    /* 0801C3B2: cmp r0, #0xa */
    if ((s32)r0 >= (s32)0xA) {
        goto L_0801C3BE;
    }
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
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801C3C2 | 1u;
        CALL_LEAF(memory_bcdConvert, 0x801C3C2);
        SYNC_CHECK(0x801C3C2, R4, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C3C2);
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x801C3E6 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801C3E6);
        lr = LR;
        RET_ASSERT(0x801C3E6);
    }
    /* 0801C3E6: add r6, #0x40 */
    r6 = r6 + 0x40;
    /* 0801C3E8: sub r7, #1 */
    {
        u32 a = r7, b = 1;
        r7 = a - b;
        if (a != b) {
            goto L_0801C3CC;
        }
    }
    /* 0801C3EA: bne loc_801C3CC */
    /* 0801C3EC: pop {r4,r6,r7,pc} */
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

/* ── battle_queueGfxByThreshold_801C3EE ── */
/*
 * battle_queueGfxByThreshold_801C3EE: Proposed name: battle_queueCounterDigitGfxTransfer_801C3EE. Picks a counter digit tile graphic
 * from a table by value and queues its word-aligned VRAM transfer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C3EE-0801C416 THUMB, bn6f asm00_2.s:29048). Contract: inputs r0 r1 r2 lr; outputs nz c v r0 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801C3EE_typed) */
static Next L_battle_queueGfxByThreshold_801C3EE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0801C3EE: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801C3F0: mov r3, #0 */
    r3 = 0;
    /* 0801C3F2: cmp r0, #0x3c */
    if ((s32)r0 > (s32)0x3C) {
        goto L_0801C3FE;
    }
    /* 0801C3F4: bgt loc_801C3FE */
    /* 0801C3F6: add r3, #4 */
    r3 = r3 + 4;
    /* 0801C3F8: cmp r0, #0x19 */
    if ((s32)r0 > (s32)0x19) {
        goto L_0801C3FE;
    }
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
    if ((s32)r3 < (s32)0xC) {
        goto L_0801C410;
    }
    /* 0801C40C: blt loc_801C410 */
    /* 0801C40E: sub r2, #8 */
    r2 = r2 - 8;
L_0801C410:;
    /* 0801C410: bl QueueWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801C414 | 1u;
        CALL_DIRECT(QueueWordAlignedGFXTransfer);
        SYNC_CHECK(0x801C414, R4, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801C414);
    }
    /* 0801C414: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801C3EE_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_battle_queueGfxByThreshold_801C3EE);
    LR = return_address;
    return R0;
}

/*
 * battle_queueGfxByThreshold_801C3EE(r0 = a0, r1 = a1, r2 = a2) -> r0. The other results its contract lists (nz c v r2 r3 r4 r5 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_queueGfxByThreshold_801C3EE(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR;
L_0801C416:;
    /* 0801C416: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801C428 | 1u;
        CALL_LEAF(CopyBackgroundTiles, 0x801C428);
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x801C428);
    }
    /* 0801C428: ldr r0, dword_801C45C // =0x40780090 */
    r0 = 0x40780090;
    /* 0801C42A: ldr r1, dword_801C460 // =0x9768 */
    r1 = 0x9768;
    /* 0801C42C: mov r2, #1 */
    r2 = 1;
    /* 0801C42E: mov r3, #0 */
    r3 = 0;
    /* 0801C430: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5) LR = (u32)0x801C434 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801C434);
        SYNC_CHECK(0x801C434, R4, R5);
        lr = LR;
        RET_ASSERT(0x801C434);
    }
    /* 0801C434: ldr r0, dword_801C464 // =0x40a80090 */
    r0 = 0x40A80090;
    /* 0801C436: ldr r1, dword_801C468 // =0x976c */
    r1 = 0x976C;
    /* 0801C438: mov r2, #1 */
    r2 = 1;
    /* 0801C43A: mov r3, #0 */
    r3 = 0;
    /* 0801C43C: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5) LR = (u32)0x801C440 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801C440);
        SYNC_CHECK(0x801C440, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C440);
    }
    /* 0801C440: pop {r4,r5,pc} */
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

BattleEndingCheck check_battle_ending(u32 carried_value);
/* generated wrapper: battle_IsBattleEnding_800A97A calls its typed function check_battle_ending directly (C values, no guest registers) */
static inline u32 call_battle_IsBattleEnding_800A97A(void) {
    return check_battle_ending(0).is_ending;
}

BattleFlagsResult set_battle_flags(u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline u32 call_battle_setFlags(u32 flagBits) {
    return set_battle_flags(flagBits).flags;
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

#define GAUGE_MAX      0x4000
#define GAUGE_FLAG     2
#define SFX_GAUGE_FULL 0x8F /* sound ID: gauge full (no name yet) */

static void tick_custom_gauge(BattleObject *obj) {
    /* Z is set while the battle is not paused: return while it is. */
    if (!call_battle_isPaused_battleObject_tickCustomGauge_801C470()) {
        return;
    }
    /* Z is set while the battle is not time-stopped: return while it is. */
    if (!call_battle_isTimeStop_battleObject_tickCustomGauge_801C470()) {
        return;
    }
    if (call_battle_getFlags() & GAUGE_FLAG) {
        return;
    }

    u32 rate = obj->Timer2;
    u32 gauge = obj->Timer;
    u32 sum = rate + gauge;
    obj->Timer = sum;

    /* The comparison uses the unclamped sum, as the original does. */
    if (sum < GAUGE_MAX) {
        return;
    }

    obj->Timer = GAUGE_MAX;

    /* Nonzero while the battle is in its end sequence. */
    if (call_battle_IsBattleEnding_800A97A() != 0) {
        return;
    }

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
typedef struct {
    u32 r0, r1, r3;
} call_battle_IsBattleEnding_800A97A_result_battle_drawTimerTiles_801C4E4;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_drawTimerTiles_801C4E4
call_battle_IsBattleEnding_800A97A_battle_drawTimerTiles_801C4E4(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_drawTimerTiles_801C4E4){R0, R1, R3};
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_call_sub_3005EBA_result_battle_drawTimerTiles_801C4E4;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battle_drawTimerTiles_801C4E4
call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battle_drawTimerTiles_801C4E4){R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r7;
} call_bg_writeTileIdRow_80018E0_result_battle_drawTimerTiles_801C4E4;
/* register form: generated wrapper: bg_writeTileIdRow_80018E0 has no typed C interface yet */
static inline call_bg_writeTileIdRow_80018E0_result_battle_drawTimerTiles_801C4E4
call_bg_writeTileIdRow_80018E0_battle_drawTimerTiles_801C4E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(bg_writeTileIdRow_80018E0);
    return (call_bg_writeTileIdRow_80018E0_result_battle_drawTimerTiles_801C4E4){R0, R1, R2, R3, R7};
}

typedef struct {
    u32 r0, r1, r2;
    bool z, n, c, v;
} call_bgmap_WriteTileIdAtBlock_800187C_result;
/* register form: generated wrapper: bgmap_WriteTileIdAtBlock_800187C has no typed C interface yet */
static inline call_bgmap_WriteTileIdAtBlock_800187C_result
call_bgmap_WriteTileIdAtBlock_800187C_battle_drawTimerTiles_801C4E4(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bgmap_WriteTileIdAtBlock_800187C);
    return (call_bgmap_WriteTileIdAtBlock_800187C_result){
        R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* The gauge is 16 tiles wide on BG map 3, starting at block (7, 1).
 * Each tile holds 0x400 units, in 8 steps of 0x80. */
#define GAUGE_X     7
#define GAUGE_Y     1
#define GAUGE_BG    3
#define GAUGE_WIDTH 16
#define GAUGE_FULL  0x4000

#define GAUGE_TILE_PARTIAL 0x9222 /* +0..7: partly filled tile (+0 = empty) */
#define GAUGE_TILE_FILLED  0x922A /* completely filled tile */
#define GAUGE_TILE_FLASH   0x9232 /* +0..3: flashing colours of a full gauge */

#define FULL_ANIM_FRAMES 0x70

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
    if (frame >= FULL_ANIM_FRAMES) {
        frame = 0;
    }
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
    call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_PARTIAL, GAUGE_WIDTH, 1);

    u32 filled_tiles = value >> 10;
    if (filled_tiles != 0) {
        call_call_sub_3005EBA_battle_drawTimerTiles_801C4E4(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_FILLED, filled_tiles,
                                                            1);
    }

    u32 partial_step = (value >> 7) & 7;
    call_bgmap_WriteTileIdAtBlock_800187C_battle_drawTimerTiles_801C4E4(GAUGE_X + filled_tiles, GAUGE_Y, GAUGE_BG,
                                                                        GAUGE_TILE_PARTIAL + partial_step);
}

/* Draw the battle's timer gauge, unless the battle is ending.
 * gauge: byte 0 = full-gauge animation frame, halfword 0x20 = gauge value. */
static void draw_timer_tiles(Rec_draw_full_gauge_gauge *gauge) {
    if (call_battle_IsBattleEnding_800A97A_battle_drawTimerTiles_801C4E4().r0 != 0) {
        return;
    }

    u32 value = gauge->unk_20;
    if (value >= GAUGE_FULL) {
        draw_full_gauge(gauge);
    } else {
        draw_filling_gauge(value);
    }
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

enum {
    /* Hit counter values at which each sound level is reached. */
    HIT_COUNTER_LV1 = 0x1500,
    HIT_COUNTER_LV2 = 0x2A00,
    HIT_COUNTER_LV3 = 0x4000,

    /* Sound levels derived from the hit counter. */
    HIT_SFX_LEVEL_NONE = 0,
    HIT_SFX_LEVEL_1 = 1,
    HIT_SFX_LEVEL_2 = 2,
    HIT_SFX_LEVEL_3 = 3,

    /* Main jump-table index during which no level update or sound happens. */
    JUMP_INDEX_COUNTER = 0x50
};

/*
 * Play a counter-hit sound when the hit counter has crossed into a higher
 * threshold than the previous call.  The level (0–3) is stored in the battle
 * object; a sound ID is selected from a u16 table only when the level
 * actually increased and battle flag 0x40 is set.
 */
static void playCounterHitSound(Rec_playCounterHitSound_battleObj *battleObj) {
    /* Bail out while the main jump table is at the excluded index. */
    u8 *indexPtr = eToolkit.MainJumptableIndexPtr;
    if (*indexPtr == JUMP_INDEX_COUNTER) {
        return;
    }

    /* Shift current level → previous level slot. */
    u32 prevLevel = battleObj->unk_18;
    battleObj->unk_19 = prevLevel;

    /* Map the 16-bit hit counter to a new level 0–3. */
    u32 counter = battleObj->unk_20;
    u32 level = HIT_SFX_LEVEL_NONE;
    if (counter >= HIT_COUNTER_LV1) {
        level = HIT_SFX_LEVEL_1;
        if (counter >= HIT_COUNTER_LV2) {
            level = HIT_SFX_LEVEL_2;
            if (counter == HIT_COUNTER_LV3) {
                level = HIT_SFX_LEVEL_3;
            }
        }
    }
    battleObj->unk_18 = level;

    /* Proceed only when battle flag 0x40 reads back as set. */
    if (call_battle_testFlag0x40_800A8F8() != 1) {
        return;
    }

    /* Play a sound only when the level went up compared to the saved previous. */
    u32 newLevel = battleObj->unk_18;
    u32 oldLevel = battleObj->unk_19;
    if (newLevel <= oldLevel) {
        return;
    }

    /* Look up the sound ID: one u16 table entry per level, starting at level 1. */
    u32 soundId = byte_801C6E8[(newLevel - 1)];
    call_PlaySoundEffect_battle_playCounterHitSound_801C5F4(soundId, level);
}

/* battle_playCounterHitSound_801C5F4: update the hit sound level and play its sound if it rose */
Next battle_playCounterHitSound_801C5F4(void) {
    playCounterHitSound(G(Rec_playCounterHitSound_battleObj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_drawOrderBGSelectionArrows_801C640 ── */
BattleEndingCheck check_battle_ending(u32 carried_value);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

TileIdWriteResult write_tile_id_at_block(u32 column, u32 row, u32 screen, u32 tile_id);
/* generated wrapper: bgmap_WriteTileIdAtBlock_800187C calls its typed function write_tile_id_at_block directly (C values, no guest registers) */
static inline void call_bgmap_WriteTileIdAtBlock_800187C(u32 column, u32 row, u32 screen, u32 tile_id) {
    write_tile_id_at_block(column, row, screen, tile_id);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_drawOrderBGSelectionArrows_801C640(u32 src, u32 dest,
                                                                                                   u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

enum {
    GAUGE_COLUMN = 7, /* leftmost tile of the gauge bar */
    GAUGE_ROW = 1,
    GAUGE_BACKGROUND = 3,
    GAUGE_WIDTH_TILES = 16,
    GAUGE_HEIGHT_TILES = 1,
    GAUGE_TILE_EMPTY = 0x9222, /* the partial end tiles follow this one */
    GAUGE_TILE_FULL = 0x922A,
    GAUGE_VALUE_FULL = 0x4000,
    GAUGE_FULL_TILE_SHIFT = 10,   /* value units per whole tile, as a shift */
    GAUGE_PARTIAL_STEP_SHIFT = 7, /* value units per partial step, as a shift */
    GAUGE_PARTIAL_STEP_MASK = 7,
    ORDER_ENTRY_NONE_BLOCK = -2, /* stands in for an order entry of 0 */
    ORDER_TILE_BLOCK_SIZE = 0x20
};

/* Gauge data of the object, layout as this function uses it (padding in Struct2035280). */
typedef struct {
    u8 pad_00[0x18];
    u8 OrderEntry; /* 0x18: selects the tile block to transfer */
    u8 pad_19[0x07];
    u16 GaugeValue; /* 0x20: full at GAUGE_VALUE_FULL */
} OrderGaugeRecord;

/* Draws the gauge bar on the battle background and queues the tile block of the current order entry. */
static void draw_order_bg_selection_arrows(Struct2035280 *object) {
    OrderGaugeRecord *gauge;
    u32 value;
    u32 full_tiles;
    s32 block_index;

    /* Nothing to draw while the battle is ending. */
    if (check_battle_ending(0).is_ending != 0) {
        return;
    }

    /* Lay down the empty bar. */
    fill_background_rect(GAUGE_COLUMN, GAUGE_ROW, GAUGE_BACKGROUND, GAUGE_TILE_EMPTY, GAUGE_WIDTH_TILES,
                         GAUGE_HEIGHT_TILES);

    /* Fill the whole tiles covered by the value. */
    gauge = (OrderGaugeRecord *)object;
    value = gauge->GaugeValue;
    full_tiles = value >> GAUGE_FULL_TILE_SHIFT;
    if (full_tiles != 0) {
        fill_background_rect(GAUGE_COLUMN, GAUGE_ROW, GAUGE_BACKGROUND, GAUGE_TILE_FULL, full_tiles,
                             GAUGE_HEIGHT_TILES);
    }

    /* A gauge at exactly full has no partial end tile. */
    if (value != GAUGE_VALUE_FULL) {
        u32 partial_step = GAUGE_PARTIAL_STEP_MASK & (value >> GAUGE_PARTIAL_STEP_SHIFT);
        u32 end_column = GAUGE_COLUMN + (value >> GAUGE_FULL_TILE_SHIFT);
        call_bgmap_WriteTileIdAtBlock_800187C(end_column, GAUGE_ROW, GAUGE_BACKGROUND, GAUGE_TILE_EMPTY + partial_step);
    }

    /* Pick the tile block for the current order entry. */
    block_index = gauge->OrderEntry;
    if (block_index == 0) {
        block_index = ORDER_ENTRY_NONE_BLOCK;
    }
    block_index -= 1;

    call_QueueEightWordAlignedGFXTransfer_battle_drawOrderBGSelectionArrows_801C640(
        A_battleOrderBgTileIdBlocks + (block_index * ORDER_TILE_BLOCK_SIZE), A_iGfxTransferBuffer,
        ORDER_TILE_BLOCK_SIZE);
}

Next battle_drawOrderBGSelectionArrows_801C640(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    draw_order_bg_selection_arrows(G(Struct2035280, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_drawSelectedChipNameAndDamage_801C6EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);

NameTextTableSelection select_name_text_table(u32 chip_id);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count);
/* generated wrapper: bg_writeTileIdRow_80018E0 calls its typed function bg_write_tile_row directly (C values, no guest registers) */
static inline void call_bg_writeTileIdRow_80018E0(u32 startColumn, u32 row, u32 layer, u16 *src, u32 r4) {
    bg_write_tile_row(startColumn, row, layer, src, (s32)r4);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_draw_selected_chip_text_chipData *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_draw_selected_chip_text_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

ChipCategoryResult classify_chip_category(BattleObject *battleObject, u32 chipId, u32 flags, u32 extra);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

#define CHIP_FLAG_SHOW_DAMAGE 2

enum {
    CHIP_TEXT_ROW = 0x12,     /* top tile row of the chip text */
    CHIP_TEXT_BG = 3,         /* background block the chip text is drawn in */
    CHIP_TEXT_COLUMNS = 0x11, /* width of the cleared chip text area */
    CHIP_TEXT_ROWS = 2,
    NAME_VRAM = 0x600CB00, /* where the name glyphs are rendered */
    NAME_RENDER_WIDTH = 8,
    NAME_RENDER_LINES = 1,
    DAMAGE_COLUMNS = 9, /* size of the damage text's tile buffer */
    TILE_TOP = 0,       /* each glyph is a top tile and a bottom tile */
    TILE_BOTTOM = 1,
    TILES_PER_DIGIT = 2,
    BCD_DIGIT_MASK = 0xF,
    TILE_DIGIT_0 = 0xD1B8,
    TILE_PLUS_TOP = 0xD1CE,
    TILE_PLUS_BOTTOM = 0xD1CF,
    TILE_MARK_LEFT_TOP = 0xD1D2, /* the mark is two glyph columns wide */
    TILE_MARK_LEFT_BOTTOM = 0xD1D3,
    TILE_MARK_RIGHT_TOP = 0xD1D4,
    TILE_MARK_RIGHT_BOTTOM = 0xD1D5
};

/* layout as this function uses it: the battle actor whose selected chip is shown */
typedef struct {
    u8 pad_00[0x48];
    BattleObject *actor;
} ChipTextBattleRecord;

/* Write a BCD number's glyphs right to left, ending at lastColumn. */
static void write_damage_digits(u16 tiles[CHIP_TEXT_ROWS][DAMAGE_COLUMNS], u32 lastColumn, u32 bcd, u32 digitCount) {
    u32 column = lastColumn;

    do {
        u32 tile = TILE_DIGIT_0 + (bcd & BCD_DIGIT_MASK) * TILES_PER_DIGIT;
        tiles[TILE_TOP][column] = tile;
        tiles[TILE_BOTTOM][column] = tile + 1;
        column--;
        bcd >>= 4;
    } while (--digitCount != 0);
}

/* Build the "damage + bonus" tiles and copy them to the background at the
 * given column. */
static void draw_chip_damage(u32 chipId, u32 damage, u32 bonus, u32 column) {
    u16 tiles[CHIP_TEXT_ROWS][DAMAGE_COLUMNS] = {{0}};

    u32 damageBcd = call_memory_bcdConvert(damage);
    u32 cellCount = call_countHexDigits_8000C5C(damageBcd);
    write_damage_digits(tiles, cellCount - 1, damageBcd, cellCount);

    if (bonus != 0) {
        u32 bonusBcd = call_memory_bcdConvert(bonus);
        u32 bonusDigits = call_countHexDigits_8000C5C(bonusBcd);

        tiles[TILE_TOP][cellCount] = TILE_PLUS_TOP;
        tiles[TILE_BOTTOM][cellCount] = TILE_PLUS_BOTTOM;
        write_damage_digits(tiles, cellCount + bonusDigits, bonusBcd, bonusDigits);
        cellCount += bonusDigits + 1;
    }

    u32 category = classify_chip_category(((ChipTextBattleRecord *)&eStruct2035280)->actor, chipId, 0, 0).category;
    if (category != 0) {
        tiles[TILE_TOP][cellCount] = TILE_MARK_LEFT_TOP;
        tiles[TILE_BOTTOM][cellCount] = TILE_MARK_LEFT_BOTTOM;
        tiles[TILE_TOP][cellCount + 1] = TILE_MARK_RIGHT_TOP;
        tiles[TILE_BOTTOM][cellCount + 1] = TILE_MARK_RIGHT_BOTTOM;
    }

    copy_background_tile_block(column, CHIP_TEXT_ROW, CHIP_TEXT_BG, &tiles[TILE_TOP][0], DAMAGE_COLUMNS,
                               CHIP_TEXT_ROWS);
}

/* Clear the chip text area, then draw the selected chip's name and, for
 * damaging chips, its damage. */
static void draw_selected_chip_text(u32 callerContext, u32 callerAddress) {
    fill_background_rect(0, CHIP_TEXT_ROW, CHIP_TEXT_BG, 0, CHIP_TEXT_COLUMNS, CHIP_TEXT_ROWS);

    ChipSelection_battle_getSelectedChipForUse_800ED90 selection = select_chip_for_use(
        ((ChipTextBattleRecord *)&eStruct2035280)->actor, CHIP_TEXT_COLUMNS, NULL, callerContext, callerAddress);
    if (selection.chips_held == 0) {
        return;
    }

    u32 chipId = selection.chip;
    u32 damage = selection.chip_stat;
    u32 bonus = selection.damage;

    /* render the name; the result is its width in tiles */
    NameTextTableSelection name = select_name_text_table(chipId);
    u32 nameWidth = render_text_entry(name.text_table, name.index, A_byte_203EBA0, NAME_VRAM, NAME_RENDER_WIDTH,
                                      NAME_RENDER_LINES, A_dword_86B7AE0, 0)
                        .glyph_count;

    call_bg_writeTileIdRow_80018E0(0, CHIP_TEXT_ROW, CHIP_TEXT_BG, chip_text_top_row_tiles, nameWidth);
    call_bg_writeTileIdRow_80018E0(0, CHIP_TEXT_ROW + 1, CHIP_TEXT_BG, chip_text_bottom_row_tiles, nameWidth);

    Rec_draw_selected_chip_text_chipData *chipData = call_getChip8021DA8(chipId);
    if (chipData->unk_09 & CHIP_FLAG_SHOW_DAMAGE) {
        draw_chip_damage(chipId, damage, bonus, nameWidth);
    }
}

/* battle_drawSelectedChipNameAndDamage_801C6EE(): r4-r7 preserved */
Next battle_drawSelectedChipNameAndDamage_801C6EE(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    draw_selected_chip_text(R6, R7);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── battle_tickLowHpWarning_801C840 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_tickLowHpWarning_801C840(void) {
    return get_battle_mode();
}

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_tickLowHpWarning_801C840(void) {
    return check_battle_over().result;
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

enum {
    BATTLE_MODE_SHOW_ALIVE_PLAYER_HP = 6, /* the gauge follows the first alive player actor */
    LOW_HP_WARNING_INTERVAL_FRAMES = 45,
    HP_OVERRIDE_NONE = 0xFFFF,
    HP_STYLE_NORMAL = 0,
    HP_STYLE_RISING = 1,
    HP_STYLE_FALLING_OR_LOW = 2,
    HP_COUNT_MIN_STEP = 4,
    HP_CHANGE_INDICATOR_FRAMES = 15
};

/* Per-frame HP gauge update: low-HP warning sound, HP count animation and gauge style. */
static void tick_low_hp_warning(Rec_tick_low_hp_warning_hpDisplay *hpDisplay) {
    Rec_tick_low_hp_warning_actor *actor = hpDisplay->unk_48;

    if (call_GetBattleMode_battle_tickLowHpWarning_801C840() == BATTLE_MODE_SHOW_ALIVE_PLAYER_HP) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        /* The first alive-player slot holds a pointer to the actor. */
        actor = *(Rec_tick_low_hp_warning_actor **)battleState->AlivePlayerActors;
        if (!actor) {
            return;
        }
    }

    /* Sound the warning every 45 active ticks at or below one-quarter HP. */
    if (!call_battle_isBattleOver_battle_tickLowHpWarning_801C840() &&
        call_battle_isPaused_battle_tickLowHpWarning_801C840()) {
        u32 hp = actor->unk_24;
        u32 lowHpThreshold = actor->unk_26 >> 2;

        if (hp <= lowHpThreshold) {
            u32 warningTimer = hpDisplay->unk_06 + 1;
            hpDisplay->unk_06 = warningTimer;
            if (warningTimer >= LOW_HP_WARNING_INTERVAL_FRAMES) {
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
    if (targetHp != HP_OVERRIDE_NONE) {
        displayedHp = hpDisplay->unk_26;
        hpDisplay->unk_24 = displayedHp;
    } else {
        targetHp = actor->unk_24;
        displayedHp = hpDisplay->unk_24;
    }

    /* Count toward the target faster when the HP difference is larger. */
    if (targetHp != displayedHp) {
        if (targetHp < displayedHp) {
            hpDisplay->unk_03 = HP_STYLE_FALLING_OR_LOW;
            displayedHp -= ((displayedHp - targetHp) >> 3) + HP_COUNT_MIN_STEP;
            if (displayedHp < targetHp) {
                displayedHp = targetHp;
            }
        } else {
            hpDisplay->unk_03 = HP_STYLE_RISING;
            displayedHp += ((targetHp - displayedHp) >> 3) + HP_COUNT_MIN_STEP;
            if (displayedHp > targetHp) {
                displayedHp = targetHp;
            }
        }

        hpDisplay->unk_24 = displayedHp;
        hpDisplay->unk_05 = HP_CHANGE_INDICATOR_FRAMES;
        return;
    }

    /* Keep the HP change indicator for 15 ticks after counting stops. */
    u32 changeTimer = hpDisplay->unk_05;
    if (changeTimer) {
        --changeTimer;
        hpDisplay->unk_05 = changeTimer;
        if (changeTimer) {
            return;
        }
    }

    /* Keep the low-HP indicator active unless HP is overridden. */
    if (hpDisplay->unk_26 == HP_OVERRIDE_NONE && targetHp <= actor->unk_26 >> 2) {
        hpDisplay->unk_03 = HP_STYLE_FALLING_OR_LOW;
    } else {
        hpDisplay->unk_03 = HP_STYLE_NORMAL;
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

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_to_packed_bcd(u16 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits_sub_801C906(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_background_tiles_sub_801C906(u32 j, u32 i, u32 which_tile_block_32x32, u16 *tile_ids,
                                                          u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, which_tile_block_32x32, G(u16, ((u32)(uintptr_t)tile_ids)), j_size, i_size);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_gfx_transfer(u32 queued_src, u32 mut_queued_dest, u32 queued_size) {
    queue_eight_word_transfer(queued_src, mut_queued_dest, queued_size);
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
    u32 packed = call_to_packed_bcd(LD16(obj + 0x24));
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
    call_copy_background_tiles_sub_801C906(LD8(obj + 1) + 1, LD8(obj + 2), 3, tile_ids, 4, 2);

    SP += 0x10;

    /* Queue the companion tile: 32 bytes of ROM gfx chosen by the object's index,
     * described by the {source, destination, size} table at off_801C970. */
    Rec_off_801C970 *upload = &off_801C970;
    call_queue_gfx_transfer(LD32((u32)(uintptr_t)upload) + LD8(obj + 3) * 0x20, LD32((u32)(uintptr_t)upload + 4),
                            LD32((u32)(uintptr_t)upload + 8));

    return preserved;
}

/* chatbox_drawHPNumber_801C906(r5 = label object) -> r3 (leftover from the gfx transfer call),
 * r4-r7 restored to their entry values */
Next chatbox_drawHPNumber_801C906(void) {
    struct PreservedRegisters preserved = {R4, R5, R6, R7};
    struct PreservedRegisters out = draw_number_label(R5, preserved);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectStoryFlags_801C984 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 story_flag_from_battle_state(u32 caller_value);
/* generated wrapper: battle_getStoryFlagFromBattleState_802CE60 calls its typed function story_flag_from_battle_state directly (C values, no guest registers) */
static inline u32 call_battle_getStoryFlagFromBattleState_802CE60(u32 caller_value) {
    return story_flag_from_battle_state(caller_value);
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
/* syncCurrentFieldsAndNotify_801C9A4: 0801C9A4-0801C9C8 THUMB, bn6f asm00_2.s:29262.
 * Keeps two preset tile blocks on the background in step with their latest
 * preset indices: when an index differs from the one last drawn, it is
 * remembered and that block is redrawn at its column. */

enum { FIRST_PRESET_COLUMN = 6, SECOND_PRESET_COLUMN = 0x1A };

/* layout as this function uses it; lies in a gap of Struct2035280 */
typedef struct {
    u8 pad_00[0x07];
    u8 FirstPreset;
    u8 FirstPresetDrawn;
    u8 SecondPreset;
    u8 SecondPresetDrawn;
} PresetSyncRecord;

DrawPresetTileBlockResult draw_preset_tile_block(u32 column, u32 preset_index, u32 caller_value_a,
                                                 Struct2035280 *caller_value_b);

static void sync_current_fields_and_notify(Struct2035280 *record, u32 copy_end_ptr, u32 caller_value) {
    PresetSyncRecord *presets = (PresetSyncRecord *)record;

    u8 first_preset = presets->FirstPreset;
    if (presets->FirstPresetDrawn != first_preset) {
        presets->FirstPresetDrawn = first_preset;
        copy_end_ptr = draw_preset_tile_block(FIRST_PRESET_COLUMN, first_preset, caller_value, record).copy_end_ptr;
    }

    u8 second_preset = presets->SecondPreset;
    if (presets->SecondPresetDrawn != second_preset) {
        presets->SecondPresetDrawn = second_preset;
        copy_end_ptr = draw_preset_tile_block(SECOND_PRESET_COLUMN, second_preset, caller_value, record).copy_end_ptr;
    }
}

/* Thin adapter: registers in, one typed call, registers out. */
Next syncCurrentFieldsAndNotify_801C9A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    sync_current_fields_and_notify(G(Struct2035280, R5), R3, R4);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── background_drawPresetTileBlock_801C9C8 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Preset tile block layout: drawn in one fixed tile row, in one tile block,
 * and 4 tiles wide by 2 tiles tall. */
enum {
    PRESET_BLOCK_ROW = 2,
    PRESET_BLOCK_TILE_BLOCK = 3,
    PRESET_BLOCK_WIDTH_TILES = 4,
    PRESET_BLOCK_HEIGHT_TILES = 2,
};

/* Draws one preset block of 4x2 tiles at the given column. Each preset is a
 * 16-byte record in the tile-id table; preset_index selects the record. The
 * two caller values come back as they went in. The kept values of the result
 * are not produced here: drawing leaves them untouched. */
DrawPresetTileBlockResult draw_preset_tile_block(u32 column, u32 preset_index, u32 caller_value_a,
                                                 Struct2035280 *caller_value_b) {
    u16 *tile_ids = (u16 *)(byte_801D964 + (preset_index << 4));
    CopyTilesResult copied = copy_background_tile_block(column, PRESET_BLOCK_ROW, PRESET_BLOCK_TILE_BLOCK, tile_ids,
                                                        PRESET_BLOCK_WIDTH_TILES, PRESET_BLOCK_HEIGHT_TILES);

    DrawPresetTileBlockResult out = {0};
    out.copy_end_ptr = copied.tile_ptr;
    out.caller_value_a = caller_value_a;
    out.caller_value_b = caller_value_b;
    return out;
}

/* Adapter: column and preset index in; copy end, caller values and kept values out. */
Next background_drawPresetTileBlock_801C9C8(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    DrawPresetTileBlockResult out = draw_preset_tile_block(R0, R1, R4, G(Struct2035280, R5));
    R4 = out.caller_value_a;
    R5 = (u32)(uintptr_t)out.caller_value_b;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamPair ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Queue the two OAM entries that make up the pair. The entry attributes are fixed
 * constants, and both entries use the same layer and list position. */
#define OAM_PAIR_FIRST_ATTR01  0x8064403Fu
#define OAM_PAIR_FIRST_ATTR2   0xE370u
#define OAM_PAIR_SECOND_ATTR01 0x0084803Fu
#define OAM_PAIR_SECOND_ATTR2  0xE378u
#define OAM_PAIR_LAYER         0u
#define OAM_PAIR_POSITION      6

static void queue_oam_pair(void) {
    queue_sprite_oam_entry(OAM_PAIR_FIRST_ATTR01, OAM_PAIR_FIRST_ATTR2, OAM_PAIR_LAYER, OAM_PAIR_POSITION);
    queue_sprite_oam_entry(OAM_PAIR_SECOND_ATTR01, OAM_PAIR_SECOND_ATTR2, OAM_PAIR_LAYER, OAM_PAIR_POSITION);
}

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

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_object_countdownTimer_801CA0C(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

/* object_countdownTimer_801CA0C: 0801CA0C-0801CA28 THUMB, bn6f asm00_2.s:29337
 *
 * Counts down the object's timer byte. While it is still above zero, nothing
 * else happens. When it reaches zero, clears the expiry bit in the flags word
 * and dispatches the battle screen update for that same bit. */
#define TIMER_EXPIRED_UPDATE_BIT 0x100

static void tick_countdown_timer(BattleObject *obj) {
    /* this byte serves as the countdown here */
    if (--obj->PhaseInitialized != 0) {
        return;
    }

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

/* ── battle_advanceCounterMod64_801CA28 ── */
/* Mask that wraps the counter back to 0 after 63: the original keeps the value in 6 bits. */
#define COUNTER_WRAP_MASK 0x3F

/* Advance a byte frame counter by one, wrapping at 64. */
static void advance_wrapping_counter(u8 *counter) {
    u32 next = (*counter + 1) & COUNTER_WRAP_MASK;
    *counter = next;
}

Next battle_advanceCounterMod64_801CA28(void) {
    advance_wrapping_counter(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── ow_drawTilePatchByState ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* ow_drawTilePatchByState (0801CA34): when an overworld object's state byte is on a
 * 32-step boundary, redraws a two-row patch of background tiles: state 0 copies the
 * patch graphic, any later boundary fills the patch with tile 0. */

enum {
    STATE_BOUNDARY_MASK = 0x1F, /* the patch changes only when these state bits are clear */
    STATE_ERASE_START = 0x20,   /* from this state on, the patch is filled with the blank tile */
    PATCH_RIGHT_COLUMN = 0x16,  /* start column of a patch with no extra width */
    PATCH_BASE_WIDTH = 8,
    PATCH_ROW_ow_drawTilePatchByState = 4,
    PATCH_HEIGHT_ow_drawTilePatchByState = 2,
    PATCH_TILE_BLOCK_ow_drawTilePatchByState = 3,
    PATCH_BLANK_TILE = 0
};

typedef struct {
    u32 column;   /* patch start column; the state byte when nothing is drawn */
    u32 row;      /* row after the drawing loop; the state's low bits when nothing is drawn */
    u32 offset;   /* offset of the last cell drawn */
    u32 tiles;    /* tile source pointer after the copy, or the fill tile */
    u32 nz_value; /* value that gives the final N and Z flags */
    bool carry;
    bool overflow;
} TilePatchResult;

static TilePatchResult draw_tile_patch(Rec_draw_tile_patch_obj *obj, u32 prior_offset, u32 prior_tiles,
                                       bool prior_carry, bool prior_overflow) {
    u8 state = obj->unk_00;
    /* Each patch variant widens the patch to the left by a number of columns. */
    u8 extra_width = dword_801CA7C[obj->unk_0B];
    u32 column = PATCH_RIGHT_COLUMN - extra_width;
    u32 width = PATCH_BASE_WIDTH + extra_width;
    TilePatchResult result;

    if ((state & STATE_BOUNDARY_MASK) != 0) {
        /* Between boundaries: nothing is drawn. */
        result.column = state;
        result.row = state & STATE_BOUNDARY_MASK;
        result.offset = prior_offset;
        result.tiles = prior_tiles;
        result.nz_value = result.row;
        result.carry = prior_carry;
        result.overflow = prior_overflow;
        return result;
    }

    result.column = column;

    if (state < STATE_ERASE_START) {
        CopyTilesResult copy = copy_background_tile_block(column, PATCH_ROW_ow_drawTilePatchByState,
                                                          PATCH_TILE_BLOCK_ow_drawTilePatchByState, byte_801D984, width,
                                                          PATCH_HEIGHT_ow_drawTilePatchByState);
        result.row = copy.row;
        result.offset = copy.offset;
        result.tiles = copy.tile_ptr;
        /* Flags of the copy loop's last row compare. */
        result.nz_value = copy.row - copy.end_row;
        result.carry = copy.row >= copy.end_row;
        result.overflow = (((copy.row ^ copy.end_row) & (copy.row ^ (copy.row - copy.end_row))) >> 31) != 0;
        return result;
    }

    result.offset =
        fill_background_rect(column, PATCH_ROW_ow_drawTilePatchByState, PATCH_TILE_BLOCK_ow_drawTilePatchByState,
                             PATCH_BLANK_TILE, width, PATCH_HEIGHT_ow_drawTilePatchByState);
    result.row = PATCH_ROW_ow_drawTilePatchByState + PATCH_HEIGHT_ow_drawTilePatchByState;
    result.tiles = PATCH_BLANK_TILE;
    /* The fill loop ends on an equal row compare. */
    result.nz_value = 0;
    result.carry = true;
    result.overflow = false;
    return result;
}

Next ow_drawTilePatchByState(void) {
    u32 saved_r4 = R4, object = R5;
    TilePatchResult res = draw_tile_patch(G(Rec_draw_tile_patch_obj, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = res.column, R1 = res.row, R2 = res.offset, R3 = res.tiles;
    R4 = saved_r4, R5 = object;
    SET_FLAGS_NZ(res.nz_value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── background_drawTileStrips_801CA80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r6;
} call_CopyBackgroundTiles_result_background_drawTileStrips_801CA80;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_background_drawTileStrips_801CA80
call_CopyBackgroundTiles_background_drawTileStrips_801CA80(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_background_drawTileStrips_801CA80){R0, R2, R3, R6};
}

#define NAME_ROWS_END    8 /* screen row after the last label (4 labels, 2 rows each) */
#define LABEL_WIDTH      9 /* tiles per label row */
#define LABEL_HEIGHT     2
#define LABEL_LIST       0x28 /* object offset: one u16 width/offset per label */
#define LABEL_LIST_END   0xFF
#define LABEL_FIRST_TILE 0xD1DA /* tilemap entry of the first label's top-left tile */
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
        if (columns_from_right == LABEL_LIST_END) {
            break;
        }

        /* each label's tiles are stored column by column: top, then bottom */
        u32 first_tile = LABEL_FIRST_TILE + LABEL_WIDTH * row;
        for (u32 x = 0; x != LABEL_WIDTH; x++) {
            ST16((u32)(uintptr_t)tile_ids + x * 2, first_tile + x * 2);
        }
        for (u32 x = 0; x != LABEL_WIDTH; x++) {
            ST16((u32)(uintptr_t)tile_ids + (LABEL_WIDTH + x) * 2, first_tile + 1 + x * 2);
        }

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
typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC
call_GetBattleNaviStatsByte_battleObject_updateAnimAndState_801CADC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result_battleObject_updateAnimAndState_801CADC){R0, R6};
}

typedef struct {
    u32 r0, r4, r5, r6, r7;
} call_battleObject_loadBeastOutFormGfx_801CC34_result;
/* register form: generated wrapper: battleObject_loadBeastOutFormGfx_801CC34 has no typed C interface yet */
static inline call_battleObject_loadBeastOutFormGfx_801CC34_result call_battleObject_loadBeastOutFormGfx_801CC34(
    u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_loadBeastOutFormGfx_801CC34);
    return (call_battleObject_loadBeastOutFormGfx_801CC34_result){R0, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r4, r5, r6, r7;
} call_battle_updateObjectAnim_801CB38_result;
/* register form: generated wrapper: battle_updateObjectAnim_801CB38 has no typed C interface yet */
static inline call_battle_updateObjectAnim_801CB38_result call_battle_updateObjectAnim_801CB38(u32 r4,
                                                                                               Struct2035280 *r5,
                                                                                               u32 r6) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battle_updateObjectAnim_801CB38);
    return (call_battle_updateObjectAnim_801CB38_result){R0, R4, R5, R6, R7};
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_battle_ai_tickPwrAtkPresses_801CC94_result;
/* register form: generated wrapper: battle_ai_tickPwrAtkPresses_801CC94 has no typed C interface yet */
static inline call_battle_ai_tickPwrAtkPresses_801CC94_result call_battle_ai_tickPwrAtkPresses_801CC94(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ai_tickPwrAtkPresses_801CC94);
    return (call_battle_ai_tickPwrAtkPresses_801CC94_result){R4, R5, R6, R7};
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
static ObjectAnimRegs battleObject_updateAnimAndState(u32 reg4, u32 obj, u32 reg6) {
    u32 form_id = LD8(obj + 0x17);
    u32 anim_countdown;
    u32 gfx_arg;
    bool load_beast_gfx;
    u32 anim_result;

    /* No form requested: fall back to the player navi's stats byte. */
    if (form_id == 0xFF) {
        BattleState *battle_state = eToolkit.BattleStatePtr;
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
        if (form_id != shown_form && shown_form != 0xFF) {
            ST8(obj + 0x14, 0x0A);
        }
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
    call_battle_ai_tickPwrAtkPresses_801CC94_result tick = call_battle_ai_tickPwrAtkPresses_801CC94(obj);
    return (ObjectAnimRegs){tick.r4, tick.r5, tick.r6, tick.r7};
}

/* Thin adapter: registers in, typed function, registers out. */
Next battleObject_updateAnimAndState_801CADC(void) {
    ObjectAnimRegs out = battleObject_updateAnimAndState(R4, R5, R6);
    R4 = out.reg4;
    R5 = out.reg5;
    R6 = out.reg6;
    R7 = out.reg7;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectAnim_801CB38 ── */
/* Object animation state-machine offsets */
#define OBJ_PREV_FRAME      0x0D
#define OBJ_FRAME           0x0E
#define OBJ_ANIM_STATE      0x10
#define OBJ_PREV_ANIM_STATE 0x11
#define OBJ_ANIM_COUNTER    0x13
#define OBJ_ANIM_LOCKED     0x14
#define OBJ_FLAG_16         0x16
#define OBJ_FLAG_17         0x17
#define OBJ_BUSY_FLAG       0x4C

/* VRAM and buffer addresses */
#define VRAM_OBJ_TILE     0x6017680u
#define VRAM_OBJ_TILE_ALT 0x6017780u
#define TILE_BANK_SIZE    0x100u
#define TILE_ROW_SIZE     0x80u
#define PATTERN_SIZE      0x20u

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
        queue_gfx_transfer_sub_801CB38(A_gfxData_872D914, VRAM_OBJ_TILE_ALT, TILE_ROW_SIZE);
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
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(u32 src, u32 dest,
                                                                                                  u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

EmotionPaletteResult resolve_emotion_palette_for_object(Rec_load_beast_outform_gfx_r5 *battleObject);

enum {
    FORM_TILE_BYTES = 0x100,    /* tile data of one Beast Out form */
    FORM_TILE_VRAM = 0x6017680, /* where the form's tiles go; its sprite palette follows them */
    FORM_SPRITE_PALETTE_BYTES = 0x80,
    ANIM_REFRESH_REQUEST = 0xFF, /* marks the object's GFX as needing a refresh */
    STATUS_GFX_PENDING = 0xFF,
    ALTERNATE_PALETTE_EMOTION = 3, /* emotion that can select the second sub-palette */
    EMOTION_PALETTE_BYTES = 0x20,
    EMOTION_PALETTES_PER_FORM = 2
};

/* Queue the tile, sprite-palette and emotion-palette GFX of a Beast Out form.
 * The tiles and sprite palette are only queued when the object does not show this form yet.
 * Returns the form unchanged. */
u32 load_beast_outform_gfx(u32 form, Rec_load_beast_outform_gfx_r5 *obj) {
    u32 gfx_index = byte_801CDDC[form - 1];

    if (form != obj->unk_15) {
        u32 tile_src = A_beastOutFormTiles_872D094 + gfx_index * FORM_TILE_BYTES;
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(tile_src, FORM_TILE_VRAM,
                                                                                       FORM_TILE_BYTES);
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(
            A_gfxData_872D014, FORM_TILE_VRAM + FORM_TILE_BYTES, FORM_SPRITE_PALETTE_BYTES);
        obj->unk_10 = ANIM_REFRESH_REQUEST;
    }

    EmotionPaletteResult emotion = resolve_emotion_palette_for_object(obj);

    /* A pending status GFX together with that emotion selects the second sub-palette */
    u32 sub_palette = 0;
    if (((Struct2035280 *)obj)->NaviStatusGfxIdx == STATUS_GFX_PENDING &&
        emotion.palette == ALTERNATE_PALETTE_EMOTION) {
        sub_palette = 1;
    }

    /* The old value is loaded and not used before it is replaced */
    (void)obj->unk_10;
    obj->unk_10 = sub_palette;

    u32 palette_src = A_beastOutEmotionPaletteGfx_872D694 +
                      gfx_index * (EMOTION_PALETTES_PER_FORM * EMOTION_PALETTE_BYTES) +
                      sub_palette * EMOTION_PALETTE_BYTES;
    call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(palette_src, A_byte_30016D0,
                                                                                   EMOTION_PALETTE_BYTES);

    return form;
}

/* battleObject_loadBeastOutFormGfx_801CC34:
 *   in: r0 r4 r5 r6 r10   out: r0 r4 r5 r6 r7 */
Next battleObject_loadBeastOutFormGfx_801CC34(void) {
    R0 = load_beast_outform_gfx(R0, G(Rec_load_beast_outform_gfx_r5, R5));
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

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

#define PWRATK_PRESS_FRAMES    0x0C /* frames per press */
#define PWRATK_CHECK_INTERVAL  0x14 /* frames between "start pressing?" checks */
#define PWRATK_UNK17_NONE      0xFF /* the only unk_17 value that lets the bonus check run when unk_15 is set */
#define PWRATK_FLASH_TIMER_BIT 2    /* the blank GFX is queued on frames where the press timer has this bit */
#define PWRATK_BLANK_GFX_SIZE  0x20 /* bytes of blank GFX queued */

/* Battle AI: simulate the 1-2 button presses of a power attack.
 * While idle, every PWRATK_CHECK_INTERVAL frames decide whether to start pressing
 * (always when charge allowed, or when the player has navi bonuses), choosing
 * 1 or 2 presses at random. While pressing, count down each press and flash
 * a palette slot via a blank GFX transfer. */
void tick_pwr_atk_presses(Rec_tick_pwr_atk_presses_obj *obj) {
    u8 pressesLeft = obj->unk_1D;

    if (pressesLeft == 0) {
        u16 timer = obj->unk_38 - 1;
        if (timer == 0) {
            bool startPressing;
            if (obj->unk_15 != 0) {
                startPressing =
                    (obj->unk_17 == PWRATK_UNK17_NONE) &&
                    call_countActiveNaviBonuses_800FE52(call_battle_preUpdateAndGetPlayerObject_80103EC()) != 0;
            } else if (obj->unk_1E != 0) {
                startPressing = true;
            } else {
                startPressing =
                    call_countActiveNaviBonuses_800FE52(call_battle_preUpdateAndGetPlayerObject_80103EC()) != 0;
            }
            if (startPressing) {
                u32 rng = call_GetPositiveSignedRNGSecondary();
                obj->unk_1D = (rng & 1) + 1;
                obj->unk_0F = PWRATK_PRESS_FRAMES;
            }
            timer = PWRATK_CHECK_INTERVAL;
        }
        obj->unk_38 = timer;
        return;
    }

    /* Currently pressing: count down this press */
    u8 pressTimer = obj->unk_0F;
    obj->unk_0F = pressTimer - 1;
    if (pressTimer == 1) {
        obj->unk_1D = pressesLeft - 1;
        obj->unk_0F = PWRATK_PRESS_FRAMES;
    }
    if (pressTimer & PWRATK_FLASH_TIMER_BIT) {
        queue_eight_word_transfer(A_byte_801CDA4, A_byte_30016D0, PWRATK_BLANK_GFX_SIZE);
    }
}

/* battle_ai_tickPwrAtkPresses_801CC94(r5 = battle object) */
Next battle_ai_tickPwrAtkPresses_801CC94(void) {
    u32 object = R5;
    tick_pwr_atk_presses(G(Rec_tick_pwr_atk_presses_obj, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── palette_QueueObjectPalettePair_801CDEC ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Object contact states that get no sprite entries. */
static const u8 PALETTE_SKIP_CONTACT_STATE_A = 5;
static const u8 PALETTE_SKIP_CONTACT_STATE_B = 6;

/* Packed attribute words and attribute2 values for the two sprite entries. */
static const u32 PALETTE_PAIR_ATTR01_A = 0x80004012;
static const u32 PALETTE_PAIR_ATTR01_B = 0x40200012;
static const u32 PALETTE_PAIR_ATTR2_A = 0xCBB4;
static const u32 PALETTE_PAIR_ATTR2_B = 0xCBBC;

/* Queue the pair of sprite entries for an object, unless its contact state is 5 or 6. The object's
 * panel X, shifted into bits 16..23, is added to the horizontal position of both. */
static void queue_object_palette_pair(BattleObject *object) {
    u8 contactState = object->ContactState;
    if (contactState == PALETTE_SKIP_CONTACT_STATE_B || contactState == PALETTE_SKIP_CONTACT_STATE_A) {
        return;
    }

    u32 xOffset = object->PanelX << 16;
    queue_sprite_oam_entry(PALETTE_PAIR_ATTR01_A + xOffset, PALETTE_PAIR_ATTR2_A, 0, 0);
    queue_sprite_oam_entry(PALETTE_PAIR_ATTR01_B + xOffset, PALETTE_PAIR_ATTR2_B, 0, 0);
}

Next palette_QueueObjectPalettePair_801CDEC(void) {
    queue_object_palette_pair(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── stateMachine_stepDispatch_801CE28 ── */
/* stateMachine_stepDispatch_801CE28: 0801CE28-0801CE6C THUMB, bn6f asm00_2.s:29901 */

void screen_fade_out_step_tick(Rec_screen_fade_out_step_tick_fade *fade);
void chatbox_step_text_printer(Rec_chatbox_step_text_printer_chatbox *chatbox);
void clear_word_slices_step(Rec_clear_word_slices_step_task *task);
void raise_flag_8000_and_dispatch(void);

enum {
    /* state byte: byte offset of the handler in the handler table */
    STEP_FADE_OUT = 0x0,
    STEP_TEXT_PRINTER = 0x4,
    STEP_CLEAR_FLAG_SLICES = 0x8,
    STEP_RAISE_FLAG = 0xC,

    /* the step counter stops short of this value while the text printer holds it */
    STEP_COUNT_HOLD = 5,

    /* phases of byte_2036848 in which the text printer holds the counter */
    PRINTER_PHASE_HOLD_EARLY = 2,
    PRINTER_PHASE_HOLD_LATE = 4
};

/* Advances the step counter at byte_2036847, then runs the handler for the state byte at
 * byte_2036840 on that state block. The counter is not advanced to 5 while the text printer
 * state is in phase 2 or 4. */
static void step_state_and_run_handler(void) {
    u32 state = byte_2036840.unk_00;
    u32 next_count = byte_2036847 + 1;

    bool hold = false;
    if (next_count == STEP_COUNT_HOLD && state == STEP_TEXT_PRINTER) {
        u32 phase = byte_2036848;
        hold = (phase == PRINTER_PHASE_HOLD_EARLY || phase == PRINTER_PHASE_HOLD_LATE);
    }
    if (!hold) {
        byte_2036847 = next_count;
    }

    switch (state) {
    case STEP_FADE_OUT:
        screen_fade_out_step_tick((Rec_screen_fade_out_step_tick_fade *)&byte_2036840);
        break;
    case STEP_TEXT_PRINTER:
        chatbox_step_text_printer((Rec_chatbox_step_text_printer_chatbox *)&byte_2036840);
        break;
    case STEP_CLEAR_FLAG_SLICES:
        clear_word_slices_step((Rec_clear_word_slices_step_task *)&byte_2036840);
        break;
    case STEP_RAISE_FLAG:
        raise_flag_8000_and_dispatch();
        break;
    default:
        break; /* outside the handler table: not a valid state */
    }
}

/* stateMachine_stepDispatch_801CE28: no arguments are used. Preserves r5 and returns to the caller. */
Next stateMachine_stepDispatch_801CE28(void) {
    u32 saved_object = R5;
    step_state_and_run_handler();
    R5 = saved_object;
    RETURN_TO_CALLER();
}

/* ── screenFadeOutStepTick_801CE6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_screenFadeOutStepTick_801CE6C(u32 tag, u32 raw_x, u32 raw_y,
                                                                                        u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

/* Fade-out tuning values. */
enum {
    FADE_SCROLL_START = 0xE0, /* vertical position at step 0 */
    FADE_SCROLL_STEP = 0x20,  /* vertical position change per step */
    FADE_AFFINE_RAW_X = 0x40, /* raw x passed to the affine setup */
    FADE_STEPS_TO_FINISH = 5, /* step count at which the fade is complete */
    FADE_STATE_DONE = 4       /* work block state after the fade completes */
};

/* screenFadeOutStepTick_801CE6C: advance a screen fade-out by one step.
 * `fade` is the fade object: byte +7 is the step counter, byte +6 is a
 * parameter passed to the affine setup. The callee's register results are
 * left in the guest registers by the wrapper, so nothing is returned here. */
void screen_fade_out_step_tick(Rec_screen_fade_out_step_tick_fade *fade) {
    u32 step = fade->unk_07;
    u32 scroll = FADE_SCROLL_START - step * FADE_SCROLL_STEP; /* vertical position shrinks with each step */
    u32 param = fade->unk_06;

    call_sprite_setAffineTransform_802FE7A_screenFadeOutStepTick_801CE6C(0, FADE_AFFINE_RAW_X, scroll, param);

    /* Re-read the step counter: the call may have changed memory. */
    if (fade->unk_07 < FADE_STEPS_TO_FINISH) {
        return;
    }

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
static inline void call_sprite_setAffineTransform_802FE7A_chatbox_stepTextPrinter_801CE92(u32 tag, u32 raw_x, u32 raw_y,
                                                                                          u32 index) {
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
void chatbox_step_text_printer(Rec_chatbox_step_text_printer_chatbox *chatbox) {
    u32 sprite_size = printer_sprite_size(chatbox->unk_07);

    if (sprite_size != 0) {
        call_sprite_setAffineTransform_802FE7A_chatbox_stepTextPrinter_801CE92(0, CURSOR_AFFINE_RAW_X, sprite_size,
                                                                               chatbox->unk_06);
    }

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
static inline void call_sprite_setAffineTransform_802FE7A_flags_clearWordSlicesTaskStep_801CED2(u32 tag, u32 raw_x,
                                                                                                u32 raw_y, u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

ClearFlagBitResult clear_flag_word_bit(u32 bit_index);
/* generated wrapper: flags_clearFlagWordBit_802FE6A calls its typed function clear_flag_word_bit directly (C values, no guest registers) */
static inline void call_flags_clearFlagWordBit_802FE6A(u32 bit_index) {
    clear_flag_word_bit(bit_index);
}

enum {
    SLICE_AFFINE_X = 0x40,          /* horizontal affine input, the same on every step */
    SLICE_AFFINE_Y_BASE = 0x40,     /* vertical affine input at step 0 */
    SLICE_AFFINE_Y_PER_STEP = 0x20, /* growth of the vertical input per step */
    SLICE_LAST_STEP = 5,            /* from this step on, the task is done */
    SLICE_TASK_FINISHED = 0x0C      /* task state once the flag bit is cleared */
};

/* Set the affine transform for the current step of the task's slot. From the last
 * step on, also clear the slot's flag word bit and mark the task as finished. */
void clear_word_slices_step(Rec_clear_word_slices_step_task *task) {
    u32 step = task->unk_07;
    u32 slot = task->unk_06;

    call_sprite_setAffineTransform_802FE7A_flags_clearWordSlicesTaskStep_801CED2(
        0, SLICE_AFFINE_X, SLICE_AFFINE_Y_BASE + step * SLICE_AFFINE_Y_PER_STEP, slot);

    /* Both bytes are read again: the call above may have changed memory. */
    if (task->unk_07 >= SLICE_LAST_STEP) {
        call_flags_clearFlagWordBit_802FE6A(task->unk_06);
        task->unk_00 = SLICE_TASK_FINISHED;
    }
}

/* flags_clearWordSlicesTaskStep_801CED2(r5 = task). The adapter writes no results. */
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

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_event_raiseFlag8000AndDispatch_801CEFA(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

/* Event flag 0x8000 (bit 15 of the 32-bit event flags word). */
#define EVENT_FLAG_8000 (1u << 15)

/* Clear the flag bit, then run the event dispatcher with the same bit.
 * Neither call's results are used here: the wrappers leave the callee's
 * registers in place, which is what the caller expects. */
void raise_flag_8000_and_dispatch(void) {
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
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sub_802FE28_sub_801CF3C(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

/* Parameter block of the sprite strip and its extra sprite, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 stripX;
    u8 stripY;
    u8 extraX;
    u8 extraY;
    u8 affineMatrix;
} MapFillParams;

/* OAM attributes 0/1: affine sprites, 32x16 for the strip and 16x16 for the extra one. */
#define STRIP_SPRITE_ATTR01 0x80004100u
#define EXTRA_SPRITE_ATTR01 0x40000100u
/* OAM attribute 2: first tile and palette. */
#define STRIP_SPRITE_ATTR2 0xB370u
/* The original loads a whole word here, so the upper halfword comes along with attribute 2. */
#define EXTRA_SPRITE_ATTR2 0xB570B398u

enum { STRIP_SPRITE_COUNT = 5, STRIP_SPRITE_WIDTH = 32, STRIP_SPRITE_TILES = 8 };

/* Add the position and affine matrix index to a sprite's base attributes 0/1. */
static u32 build_sprite_attr01(u32 base, u32 x, u32 y, u32 matrix) {
    return base | (x << 16) | y | (matrix << 25);
}

/* Queue a strip of five sprites side by side and, if enabled, one extra sprite.
 * Returns the attribute 2 value left over at exit. */
u32 queue_map_fills(Rec_queue_map_fills_r7 *block) {
    const MapFillParams *params = (const MapFillParams *)block;
    u32 attr01 = build_sprite_attr01(STRIP_SPRITE_ATTR01, params->stripX, params->stripY, params->affineMatrix);
    u32 attr2 = STRIP_SPRITE_ATTR2;

    for (int i = 0; i < STRIP_SPRITE_COUNT; i++) {
        call_sub_802FE28_sub_801CF3C(attr01, attr2, 0, 0);
        attr01 += STRIP_SPRITE_WIDTH << 16;
        attr2 += STRIP_SPRITE_TILES;
    }

    if (block->unk_08 != 1) {
        return attr2;
    }

    u32 extra_attr01 = build_sprite_attr01(EXTRA_SPRITE_ATTR01, params->extraX, params->extraY, params->affineMatrix);
    call_sub_802FE28_sub_801CF3C(extra_attr01, EXTRA_SPRITE_ATTR2, 0, 0);
    return EXTRA_SPRITE_ATTR2;
}

Next dmaFillMapTiles_801CF3C(void) {
    queue_map_fills(G(Rec_queue_map_fills_r7, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_queueObjectOamParts_801CF9E ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* OAM attribute words of the parts: attribute 0 in the low half, attribute 1 in the high half. */
#define BASE_PART_SHAPE_ATTR 0x8100u     /* affine, vertical shape */
#define WIDE_PART_SHAPE_ATTR 0x80004100u /* affine, horizontal shape, size 2 */
#define END_PART_SHAPE_MASK  0xC000C000u /* shape and size bits */
#define END_PART_SHAPE_ATTR  0x40000100u /* affine, square shape, size 1 */
#define BASE_PART_STEP_X     0x00080000u /* 8 pixels in the X field */
#define WIDE_PART_WIDTH_X    0x00200000u /* 32 pixels in the X field */

/* Attribute 2 (palette and tile) of each kind of part. */
#define BASE_PART_ATTR2        0xB370u
#define FIRST_WIDE_PART_ATTR2  0xB380u
#define SECOND_WIDE_PART_ATTR2 0xB388u
#define END_PART_ATTR2         0xB390u

enum {
    PART_LAYER = 0,
    PART_LIST_POSITION = 6,
    BASE_PART_TILES = 2,
    WIDE_PART_CELLS = 4 /* 8-pixel cells covered by a full wide part */
};

/* Queues the sprite parts of an object: a run of narrow parts stepping 8 pixels to the right, then up
 * to two wide parts and an end part, chosen by the bytes at +0xA, +0xB and +0xC. A wide part with a
 * count below a full one is moved left by the missing cells. */
static void queue_object_sprites(const Rec_queue_object_sprites_obj *obj) {
    u32 x = obj->unk_02;
    u32 affine_index = obj->unk_06;
    u32 attr01 = (BASE_PART_SHAPE_ATTR + (x << 16) + obj->unk_03) | (affine_index << 25);
    u32 attr2 = BASE_PART_ATTR2;
    u32 parts_left = obj->unk_09;
    u32 cells;

    /* Base run: one entry per part. */
    do {
        queue_sprite_oam_entry(attr01, attr2, PART_LAYER, PART_LIST_POSITION);
        attr01 += BASE_PART_STEP_X;
        attr2 += BASE_PART_TILES;
    } while (--parts_left != 0);

    /* First wide part; without it, no further parts are queued. */
    cells = obj->unk_0A;
    if (cells == 0) {
        return;
    }

    attr01 = attr01 - BASE_PART_SHAPE_ATTR - (WIDE_PART_CELLS - cells) * BASE_PART_STEP_X + WIDE_PART_SHAPE_ATTR;
    queue_sprite_oam_entry(attr01, FIRST_WIDE_PART_ATTR2, PART_LAYER, PART_LIST_POSITION);
    attr01 += WIDE_PART_WIDTH_X;

    /* Second wide part, placed by the same rule. */
    cells = obj->unk_0B;
    if (cells != 0) {
        attr01 -= (WIDE_PART_CELLS - cells) * BASE_PART_STEP_X;
        queue_sprite_oam_entry(attr01, SECOND_WIDE_PART_ATTR2, PART_LAYER, PART_LIST_POSITION);
        attr01 += WIDE_PART_WIDTH_X;
    }

    /* End part: same position, with its own shape and size. */
    if (obj->unk_0C != 0) {
        attr01 = (attr01 & ~END_PART_SHAPE_MASK) | END_PART_SHAPE_ATTR;
        queue_sprite_oam_entry(attr01, END_PART_ATTR2, PART_LAYER, PART_LIST_POSITION);
    }
}

Next sprite_queueObjectOamParts_801CF9E(void) {
    queue_object_sprites(G(Rec_queue_object_sprites_obj, R7));
    RETURN_TO_CALLER();
}

/* ── eBgCounterDrawStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6;
    Rec_queue_map_fills_r7 *r7;
} call_dmaFillMapTiles_801CF3C_result;
/* register form: generated wrapper: dmaFillMapTiles_801CF3C has no typed C interface yet */
static inline call_dmaFillMapTiles_801CF3C_result call_dmaFillMapTiles_801CF3C(Rec_queue_map_fills_r7 *r7) {
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(dmaFillMapTiles_801CF3C);
    return (call_dmaFillMapTiles_801CF3C_result){R1, R2, R3, R4, R5, R6, G(Rec_queue_map_fills_r7, R7)};
}

typedef struct {
    u32 r0, r1, r2;
    bool z, n, c, v;
} call_call_sub_3005EBA_result_eBgCounterDrawStep;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_eBgCounterDrawStep call_call_sub_3005EBA_eBgCounterDrawStep(u32 r0, u32 r1,
                                                                                                       u32 r2, u32 r3,
                                                                                                       u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_eBgCounterDrawStep){
        R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_renderTextGfx_8045F8C_result_eBgCounterDrawStep;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_eBgCounterDrawStep call_renderTextGfx_8045F8C_eBgCounterDrawStep(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_eBgCounterDrawStep){R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r6, r7;
    bool z, n, c, v;
} call_CopyBackgroundTiles_result_eBgCounterDrawStep;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_eBgCounterDrawStep call_CopyBackgroundTiles_eBgCounterDrawStep(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_eBgCounterDrawStep){
        R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} call_eBgCounterBuildHexTileIds_result;
/* register form: generated wrapper: eBgCounterBuildHexTileIds has no typed C interface yet */
static inline call_eBgCounterBuildHexTileIds_result call_eBgCounterBuildHexTileIds(u32 r0, u32 r5, u32 r8, u32 r9,
                                                                                   u32 r11, u32 r12) {
    R0 = r0;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(eBgCounterBuildHexTileIds);
    return (call_eBgCounterBuildHexTileIds_result){R5, R8, R9, R10, R11, R12};
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_eBgCounterDrawStep(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

/* Left-align the significant hex digits in both rows of the tile map. */
static void align_counter_digits(Rec_align_counter_digits_addr *tiles, u32 digits) {
    if (digits == 4) {
        return;
    }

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

    call_dmaFillMapTiles_801CF3C_result fill = call_dmaFillMapTiles_801CF3C(G(Rec_queue_map_fills_r7, counter));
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

        call_renderTextGfx_8045F8C_result_eBgCounterDrawStep text = call_renderTextGfx_8045F8C_eBgCounterDrawStep(
            A_TextScript86F0374, 2, A_byte_203C4E0, 0x06009360, 2, 1, A_dword_86B7AE0, 0);
        call_CopyBackgroundTiles_eBgCounterDrawStep(14, 5, 3, A_byte_801D190, 2, 2);

        R4 = LD32(SP);
        R5 = LD32(SP + 4);
        R6 = LD32(SP + 8);
        R7 = LD32(SP + 12);
        SP += 16;

        /* Build the right-hand value first and remove leading blanks. */
        call_eBgCounterBuildHexTileIds_result right =
            call_eBgCounterBuildHexTileIds(LD16(counter + 0xC), R5, text.r8, text.r9, text.r11, text.r12);
        R7 = A_byte_2036840;
        u32 digits = call_countHexDigits_8000C5C_eBgCounterDrawStep(LD16(A_word_203684C));
        align_counter_digits(G(Rec_align_counter_digits_addr, SP), digits);

        /* The left-hand value occupies all four digit positions. */
        call_eBgCounterBuildHexTileIds(LD16(A_word_203684A), right.r5, right.r8, right.r9, right.r11, right.r12);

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
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_req_countdownDispatch(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline u32 call_dispatch_801DACC_req_countdownDispatch(u32 requested) {
    return run_update_handlers_dispatch_801DACC(requested, false).r0;
}

/* req_countdownDispatch: 0801D1D8-0801D1F6 THUMB, bn6f asm00_2.s:31062.
 * Decrements the countdown byte at byte_2036857. When it reaches zero, it clears
 * the event bit (1 << 16) and dispatches with that bit set.
 * r0 is the decremented count while the countdown runs, otherwise dispatch's r0.
 * N/Z/C/V are the decrement's while the countdown runs, otherwise whatever
 * dispatch_801DACC leaves. */

#define COUNTDOWN_EVENT_BIT (1u << 16)

typedef struct {
    u32 r0; /* value for r0 */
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
    step.r0 = call_dispatch_801DACC_req_countdownDispatch(COUNTDOWN_EVENT_BIT);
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

/* ── sprite_queueSegmentedStrip_801D1F6 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* OAM attr0 | attr1 << 16 fields */
#define ATTR01_TALL            0x8000u     /* shape of a body sprite */
#define ATTR01_BAR_SHAPE_SIZE  0x80004000u /* wide, size 2 (32x8) */
#define ATTR01_SHAPE_SIZE_MASK 0xC000C000u
#define ATTR01_CAP_SHAPE_SIZE  0x40000000u /* square, size 1 (16x16) */
#define ATTR01_X(px)           ((u32)(px) << 16)

#define GAUGE_BODY_ATTR2 0xB394
#define GAUGE_BAR1_ATTR2 0xB3A4
#define GAUGE_BAR2_ATTR2 0xB3AC
#define GAUGE_CAP_ATTR2  0xB390

enum {
    GAUGE_LAYER = 0,
    GAUGE_LIST_POS = 6,
    BODY_WIDTH_PX = 8,  /* each body sprite is one 8px column */
    BODY_TILE_STEP = 2, /* tiles used by one 8x16 body sprite */
    BAR_UNITS = 4,      /* a full bar shows this many units */
    BAR_UNIT_PX = 8,
    BAR_WIDTH_PX = 32
};

/* What drawing the gauge leaves for the caller. */

/* Queue the gauge's sprites from left to right: body tiles, up to two
 * partially visible bars, then the end cap.
 * When it stops before the cap, nextAttr01 receives the position and shape reached;
 * after the cap, it keeps what queuing the cap left there. */
static bool draw_gauge(u32 *nextAttr01) {
    u32 attr01 = ATTR01_TALL + ATTR01_X(unk_2036850.unk_02) + unk_2036850.unk_03;
    u32 attr2 = GAUGE_BODY_ATTR2;
    u32 tilesLeft = unk_2036850.unk_09; /* body sprite count, at least 1 */
    u32 units;

    do {
        queue_sprite_oam_entry(attr01, attr2, GAUGE_LAYER, GAUGE_LIST_POS);
        attr01 += ATTR01_X(BODY_WIDTH_PX);
        attr2 += BODY_TILE_STEP;
        tilesLeft--;
    } while (tilesLeft != 0);

    units = unk_2036850.unk_0A; /* visible units of the first bar */
    if (units == 0) {
        *nextAttr01 = attr01;
        return true;
    }

    /* switch to the bar shape; the hidden part of a bar is shifted left, under what precedes it */
    attr01 = attr01 - ATTR01_TALL - ATTR01_X((BAR_UNITS - units) * BAR_UNIT_PX) + ATTR01_BAR_SHAPE_SIZE;
    queue_sprite_oam_entry(attr01, GAUGE_BAR1_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
    attr01 += ATTR01_X(BAR_WIDTH_PX);

    units = unk_2036850.unk_0B; /* visible units of the second bar */
    if (units != 0) {
        attr01 -= ATTR01_X((BAR_UNITS - units) * BAR_UNIT_PX);
        queue_sprite_oam_entry(attr01, GAUGE_BAR2_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
        attr01 += ATTR01_X(BAR_WIDTH_PX);
    }

    units = unk_2036850.unk_0C; /* nonzero: draw the end cap */
    if (units == 0) {
        *nextAttr01 = attr01;
        return true;
    }

    attr01 = (attr01 & ~ATTR01_SHAPE_SIZE_MASK) | ATTR01_CAP_SHAPE_SIZE;
    queue_sprite_oam_entry(attr01, GAUGE_CAP_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
    return false;
}

/* An early stop gives the flags of comparing an empty count with 0; after the cap, the flags stay as
 * queuing it left them. */
Next sprite_queueSegmentedStrip_801D1F6(void) {
    bool result = draw_gauge(&R0);
    SET_FLAGS_NZ(!result * (((u32)NEGATIVE_FLAG() << 31) | !ZERO_FLAG()));
    cpu.c = result || CARRY_FLAG();
    cpu.v = !result && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── battle_noopFlaggedUpdate_801D2A0 ── */
/*
 * battle_noopFlaggedUpdate_801D2A0: Proposed name: battle_skipFlaggedUpdate_801D2A0. Does nothing and returns at once. It acts as an
 * empty slot in the battle flagged update dispatch.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D2A0-0801D2A4 THUMB, bn6f asm00_2.s:31173). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801D2A0_typed) */
static Next L_battle_noopFlaggedUpdate_801D2A0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0801D2A0:;
    /* 0801D2A0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801D2A2: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801D2A0_typed(void) {
    u32 return_address = LR;
    run(L_battle_noopFlaggedUpdate_801D2A0);
    LR = return_address;
}

/*
 * battle_noopFlaggedUpdate_801D2A0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_noopFlaggedUpdate_801D2A0(void) {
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
L_0801D2A4:;
    /* 0801D2A4: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801D2A6: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0801D2A8: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        SYNC_SNAP(R6, R7) LR = (u32)0x801D2BA | 1u;
        CALL_LEAF(CopyBackgroundTiles, 0x801D2BA);
        SYNC_CHECK(0x801D2BA, R6, R7);
        r2 = R2;
        r3 = R3;
        r4 = R4;
        lr = LR;
        RET_ASSERT(0x801D2BA);
    }
    /* 0801D2BA: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 0801D2BC: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2BE: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2C0: bl copy_readEntryHalfword28_802E066 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2C4 | 1u;
        CALL_LEAF(copy_readEntryHalfword28_802E066, 0x801D2C4);
        SYNC_CHECK(0x801D2C4, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2C4);
    }
    /* 0801D2C4: str r0, [sp] */
    ST32(SP, r0);
    /* 0801D2C6: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2C8: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2CA: bl bg_getParam0 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2CE | 1u;
        CALL_LEAF(bg_getParam0, 0x801D2CE);
        SYNC_CHECK(0x801D2CE, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2CE);
    }
    /* 0801D2CE: mov r1, #0 */
    r1 = 0;
    /* 0801D2D0: mov r2, #0 */
    r2 = 0;
    /* 0801D2D2: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2D4: bl battle_uploadChipNameTextGfx_801D344 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801D2D8 | 1u;
        CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2D8);
        SYNC_CHECK(0x801D2D8, R4, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D2D8);
    }
    /* 0801D2D8: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2DA: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2DC: bl bg_getParam1 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2E0 | 1u;
        CALL_LEAF(bg_getParam1, 0x801D2E0);
        SYNC_CHECK(0x801D2E0, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2E0);
    }
    /* 0801D2E0: ldr r1, dword_801D330 // =0x280 */
    r1 = 0x280;
    /* 0801D2E2: ldr r2, dword_801D334 // =0x200 */
    r2 = 0x200;
    /* 0801D2E4: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2E6: bl battle_uploadChipNameTextGfx_801D344 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D2EA | 1u;
        CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2EA);
        SYNC_CHECK(0x801D2EA, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D2EA);
    }
    /* 0801D2EA: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2EC: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2EE: bl battle_readRecordHalfword4_802E454 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2F2 | 1u;
        CALL_LEAF(battle_readRecordHalfword4_802E454, 0x801D2F2);
        SYNC_CHECK(0x801D2F2, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2F2);
    }
    /* 0801D2F2: ldr r1, dword_801D338 // =0x500 */
    r1 = 0x500;
    /* 0801D2F4: ldr r2, dword_801D33C // =0x400 */
    r2 = 0x400;
    /* 0801D2F6: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2F8: bl battle_uploadChipNameTextGfx_801D344 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D2FC | 1u;
        CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2FC);
        SYNC_CHECK(0x801D2FC, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D2FC);
    }
    /* 0801D2FC: ldrb r0, [r5,#0x1a] */
    r0 = LD8(r5 + 0x1A);
    /* 0801D2FE: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 0801D300: beq loc_801D32A */
    if (COND_EQ) {
        goto L_0801D32A;
    }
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
    if (COND_EQ) {
        goto L_0801D32A;
    }
    /* 0801D30E: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        SYNC_SNAP(R6, R7) LR = (u32)0x801D328 | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801D328);
        SYNC_CHECK(0x801D328, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801D328);
    }
    /* 0801D328: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
L_0801D32A:;
    /* 0801D32A: add sp, sp, #4 */
    SP = SP + 4;
    /* 0801D32C: pop {r4,r6,r7,pc} */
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
    /* 0801D344: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    if (r0 != r1) {
        goto L_0801D36C;
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D366 | 1u;
        CALL_LEAF(sprite_queueZeroedGfxBlocks, 0x801D366);
        SYNC_CHECK(0x801D366, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801D366);
    }
    /* 0801D366: ldr r0, off_801D3F4 // =TextScript86F0300 */
    r0 = A_TextScript86F0300;
    /* 0801D368: mov r1, #0x1c */
    r1 = 0x1C;
    /* 0801D36A: b loc_801D3A2 */
    goto L_0801D3A2;
L_0801D36C:;
    /* 0801D36C: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x801D370 | 1u;
        CALL_LEAF(getChip8021DA8, 0x801D370);
        SYNC_CHECK(0x801D370, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D370);
    }
    /* 0801D370: ldrb r3, [r0,#7] */
    r3 = LD8(r0 + 7);
    /* 0801D372: cmp r3, #2 */
    if ((s32)r3 <= (s32)2) {
        goto L_0801D378;
    }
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
    if ((s32)r2 >= (s32)r1) {
        goto L_0801D390;
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D39C | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D39C);
        SYNC_CHECK(0x801D39C, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D39C);
    }
    /* 0801D39C: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801D39E: bl chip_SelectNameTextTable_8027D10 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D3A2 | 1u;
        CALL_LEAF(chip_SelectNameTextTable_8027D10, 0x801D3A2);
        SYNC_CHECK(0x801D3A2, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801D3A2);
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x801D3B8 | 1u;
        CALL_LEAF(renderTextGfx_8045F8C, 0x801D3B8);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D3B8);
    }
    /* 0801D3B8: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 0801D3BA: pop {r4-r7,pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0801D3F8: push {r0-r4,lr} */
    {
        u32 a = SP - 24;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        LR = (u32)0x801D404 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D404);
        lr = LR;
        RET_ASSERT(0x801D404);
    }
    /* 0801D404: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D406: sub r4, #1 */
    {
        u32 a = r4, b = 1;
        r4 = a - b;
        if (a != b) {
            goto L_0801D400;
        }
    }
    /* 0801D408: bne loc_801D400 */
    /* 0801D40A: pop {r0-r4,pc} */
    {
        u32 a = SP;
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
typedef struct {
    u32 paused;
    u32 value;
} call_battle_isPaused_result_battle_advanceAnimCounters;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battle_advanceAnimCounters call_battle_isPaused_battle_advanceAnimCounters(
    void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battle_advanceAnimCounters){result.paused, (u32)(uintptr_t)result.game_state};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
    bool n;
} call_battle_isTimeStop_result_battle_advanceAnimCounters;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_advanceAnimCounters
call_battle_isTimeStop_battle_advanceAnimCounters(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_advanceAnimCounters){result, 4, result == 0, (s32)result < 0};
}

enum {
    TICKS_PER_FRAME = 6, /* active battle ticks before the frame advances */
    FRAMES_PER_CYCLE = 6 /* frames in the animation cycle */
};

/* layout as this function uses it: the two counters lie in a gap of Struct2035280 */
typedef struct {
    u8 pad_00[0x34];
    u16 Ticks;
    u16 Frame;
} AnimCounterRecord;

typedef struct {
    bool carry;
    bool overflow;
} AnimCounterResult;

/* Advance the six-frame animation cycle every six active battle ticks.
 * Frozen while the battle is paused or time-stopped. Carry and overflow stay as passed in
 * unless a counter is compared with its limit. */
static AnimCounterResult advance_anim_counters(Struct2035280 *battle, bool carry, bool overflow) {
    call_battle_isPaused_result_battle_advanceAnimCounters paused = call_battle_isPaused_battle_advanceAnimCounters();
    if (paused.paused != 0) {
        return (AnimCounterResult){carry, overflow};
    }

    call_battle_isTimeStop_result_battle_advanceAnimCounters time_stop =
        call_battle_isTimeStop_battle_advanceAnimCounters();
    if (!time_stop.z) {
        return (AnimCounterResult){carry, overflow};
    }

    AnimCounterRecord *counters = (AnimCounterRecord *)battle;
    u32 ticks = counters->Ticks + 1;
    if (ticks < TICKS_PER_FRAME) {
        counters->Ticks = ticks;
        u32 difference = ticks - TICKS_PER_FRAME;
        return (AnimCounterResult){ticks >= TICKS_PER_FRAME,
                                   (((ticks ^ TICKS_PER_FRAME) & (ticks ^ difference)) >> 31) != 0};
    }

    u32 next_frame = counters->Frame + 1;
    u32 frame = next_frame;
    if (frame >= FRAMES_PER_CYCLE) {
        frame = 0;
    }

    counters->Frame = frame;
    counters->Ticks = 0;
    u32 difference = next_frame - FRAMES_PER_CYCLE;
    return (AnimCounterResult){next_frame >= FRAMES_PER_CYCLE,
                               (((next_frame ^ FRAMES_PER_CYCLE) & (next_frame ^ difference)) >> 31) != 0};
}

Next battle_advanceAnimCounters(void) {
    AnimCounterResult result = advance_anim_counters(G(Struct2035280, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_drawPlayerSideSpriteSet ── */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_draw_player_side_sprite_set_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_draw_player_side_sprite_set_entry, entry_slot_address(index, (u8 *)&unk_2036120).sum);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

#define TILE_FRAME_BYTES      0x40        /* size of one two-tile frame */
#define SPRITE_TILES_VRAM     0x06017900  /* OBJ VRAM destination of the frame */
#define PLAYER_SIDE_X_SPACING 0x50        /* horizontal shift per unit of the entry's side value */
#define PHASE_COUNT           3           /* length of the vertical bobbing cycle */
#define CENTER_ATTR01         0x80044080u /* OAM attributes 0/1 of the middle sprite */
#define CENTER_X_ADJUST       0x14u       /* extra X of the middle sprite */
#define CENTER_ATTR2          0xC3C0
#define END_ATTR01            0x8090u /* OAM attributes 0/1 of the left end */
#define RIGHT_END_X_DISTANCE  0x48u   /* X distance from the left end to the right end */
#define END_ATTR2             0xC3C8
#define ATTR01_X_SHIFT        16 /* X position within attributes 0/1 */
#define ATTR01_HFLIP          (1u << 28)
#define SPRITE_LAYER          3
#define SPRITE_ORDER          0

/* The queueing arguments of the last sprite, which the caller finds afterwards. */

static void draw_player_side_sprite_set(Rec_draw_player_side_sprite_set_spriteSet *spriteSet) {
    /* Alternate between the two tile frames. */
    u32 frame = spriteSet->unk_36 & 1u;
    queue_eight_word_transfer(A_playerSideSpriteTiles + frame * TILE_FRAME_BYTES, SPRITE_TILES_VRAM, TILE_FRAME_BYTES);

    BattleState *battleState = eToolkit.BattleStatePtr;
    u32 playerSide = battleState->PlayerSide;
    Rec_draw_player_side_sprite_set_entry *entry = call_getEntryPtr_2036120_1D0_802E070(playerSide);
    u32 xOffset = (PLAYER_SIDE_X_SPACING * entry->unk_3E) << ATTR01_X_SHIFT;

    /* Wrap the animation counter into the vertical offset table. */
    u32 phase = spriteSet->unk_36;
    if (phase >= PHASE_COUNT) {
        phase -= PHASE_COUNT;
    }

    u32 yOffset = dword_801D510[phase];
    u32 center = CENTER_ATTR01 + yOffset + xOffset + (CENTER_X_ADJUST << ATTR01_X_SHIFT);
    queue_sprite_oam_entry(center, CENTER_ATTR2, SPRITE_LAYER, SPRITE_ORDER);

    /* Draw the two ends, flipping the right one horizontally. */
    u32 left = END_ATTR01 + xOffset;
    u32 right = (left + (RIGHT_END_X_DISTANCE << ATTR01_X_SHIFT)) | ATTR01_HFLIP;
    queue_sprite_oam_entry(left, END_ATTR2, SPRITE_LAYER, SPRITE_ORDER);
    queue_sprite_oam_entry(right, END_ATTR2, SPRITE_LAYER, SPRITE_ORDER);
}

Next battle_drawPlayerSideSpriteSet(void) {
    draw_player_side_sprite_set(G(Rec_draw_player_side_sprite_set_spriteSet, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickBlinkTimer_801D514 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_sub_801D514(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_dispatch_801DA48_result_sub_801D514;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_sub_801D514 call_dispatch_801DA48_sub_801D514(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_sub_801D514){R0,
                                                      R1,
                                                      R2,
                                                      R3,
                                                      R4,
                                                      R5,
                                                      R6,
                                                      R7,
                                                      R8,
                                                      R9,
                                                      R10,
                                                      R11,
                                                      R12,
                                                      ZERO_FLAG(),
                                                      NEGATIVE_FLAG(),
                                                      CARRY_FLAG(),
                                                      OVERFLOW_FLAG()};
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline u32 call_dispatch_801DACC_sub_801D514(u32 requested) {
    return run_update_handlers_dispatch_801DACC(requested, false).r0;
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

    u32 hidden = call_dispatch_801DACC_sub_801D514(effectFlag);
    return hidden;
}

Next battle_tickBlinkTimer_801D514(void) {
    R0 = update_timed_effect(R5);
    RETURN_TO_CALLER();
}

/* ── object_countdownDispatch ── */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

/* Count down the object's timer; when it expires, clear the countdown flag and run its update handlers. */
static void tick_object_countdown(Rec_tick_object_countdown_object *object) {
    const u32 countdown_flag = 1u << 21;

    if (--object->unk_1B != 0) {
        return;
    }

    flags_clear_bits_eStruct2035280(countdown_flag);
    run_update_handlers_dispatch_801DACC(countdown_flag, false);
}

Next object_countdownDispatch(void) {
    tick_object_countdown(G(Rec_tick_object_countdown_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueFixedOamPair ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* The two fixed sprites, side by side at the top of the screen: OAM attributes 0 and 1 (attr01)
 * and attribute 2 (tile and palette). */
enum {
    SQUARE_SPRITE_ATTR01 = 0x406C0000,
    SQUARE_SPRITE_ATTR2 = 0xD368,
    TALL_SPRITE_ATTR01 = 0x007C8000,
    TALL_SPRITE_ATTR2 = 0xD36C,
    FIXED_PAIR_LAYER = 0,
    FIXED_PAIR_ORDER = 0 /* front of the OAM list */
};

/* Queue both fixed sprites on layer 0 at the front of the OAM list. */
static void queue_fixed_oam_pair(void) {
    queue_sprite_oam_entry(SQUARE_SPRITE_ATTR01, SQUARE_SPRITE_ATTR2, FIXED_PAIR_LAYER, FIXED_PAIR_ORDER);
    queue_sprite_oam_entry(TALL_SPRITE_ATTR01, TALL_SPRITE_ATTR2, FIXED_PAIR_LAYER, FIXED_PAIR_ORDER);
}

Next sprite_queueFixedOamPair(void) {
    u32 return_address = LR;
    queue_fixed_oam_pair();
    LR = return_address;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0801D590:;
    /* 0801D590: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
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
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R6, R7, R10) LR = (u32)0x801D59C | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x801D59C);
        SYNC_CHECK(0x801D59C, R2, R4, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D59C);
    }
    /* 0801D59C: ldrh r1, [r0,#0x36] */
    r1 = LD16(r0 + 0x36);
    /* 0801D59E: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0801D5AC;
    }
    /* 0801D5A0: bne loc_801D5AC */
    /* 0801D5A2: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0801D5A4: cmp r1, #0 */
    nz = SUBS(r1, 0);
    /* 0801D5A6: beq locret_801D618 */
    if (COND_EQ) {
        goto L_0801D618;
    }
    /* 0801D5A8: ldr r0, off_801D630 // =dword_86E960C */
    r0 = A_dword_86E960C;
    /* 0801D5AA: b loc_801D5BA */
    goto L_0801D5BA;
L_0801D5AC:;
    /* 0801D5AC: ldr r0, off_801D62C // =gfxData_86E958C */
    r0 = A_gfxData_86E958C;
    /* 0801D5AE: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0801D5B0: ldr r1, dword_801D638 // =0x6017680 */
    r1 = 0x6017680;
    /* 0801D5B2: mov r2, #0x80 */
    r2 = 0x80;
    /* 0801D5B4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5B8 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5B8);
        SYNC_CHECK(0x801D5B8, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5B8);
    }
    /* 0801D5B8: b loc_801D5CE */
    goto L_0801D5CE;
L_0801D5BA:;
    /* 0801D5BA: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0801D5BC: ldr r1, dword_801D638 // =0x6017680 */
    r1 = 0x6017680;
    /* 0801D5BE: mov r2, #0x60 */
    r2 = 0x60;
    /* 0801D5C0: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5C4 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5C4);
        SYNC_CHECK(0x801D5C4, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5C4);
    }
    /* 0801D5C4: ldr r0, off_801D650 // =textFontGlyphTiles_86A5D60 */
    r0 = A_textFontGlyphTiles_86A5D60;
    /* 0801D5C6: ldr r1, dword_801D63C // =0x60176e0 */
    r1 = 0x60176E0;
    /* 0801D5C8: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D5CA: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5CE | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5CE);
        SYNC_CHECK(0x801D5CE, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5CE);
    }
L_0801D5CE:;
    /* 0801D5CE: ldr r0, off_801D654 // =battleCounterDigitTileBase_86E966C */
    r0 = A_battleCounterDigitTileBase_86E966C;
    /* 0801D5D0: ldr r1, dword_801D640 // =0x6017700 */
    r1 = 0x6017700;
    /* 0801D5D2: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D5D4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5D8 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5D8);
        SYNC_CHECK(0x801D5D8, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5D8);
    }
    /* 0801D5D8: mov r4, #0 */
    r4 = 0;
    /* 0801D5DA: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0801D5DC: bl memory_bcdConvert */
    {
        R0 = r0;
        R4 = r4;
        SYNC_SNAP(R6, R7, R10) LR = (u32)0x801D5E0 | 1u;
        CALL_LEAF(memory_bcdConvert, 0x801D5E0);
        SYNC_CHECK(0x801D5E0, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D5E0);
    }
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
    if (r0 == 0) {
        goto L_0801D5FA;
    }
    /* 0801D5F0: beq loc_801D5FA */
    /* 0801D5F2: add r4, #1 */
    r4 = r4 + 1;
    /* 0801D5F4: bl battle_queueDigitTileGfx */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R10) LR = (u32)0x801D5F8 | 1u;
        CALL_LEAF(battle_queueDigitTileGfx, 0x801D5F8);
        SYNC_CHECK(0x801D5F8, R10);
        lr = LR;
        RET_ASSERT(0x801D5F8);
    }
    /* 0801D5F8: add r1, #0x20 */
    r1 = r1 + 0x20;
L_0801D5FA:;
    /* 0801D5FA: mov r0, r6 */
    r0 = r6;
    /* 0801D5FC: bl battle_queueDigitTileGfx */
    {
        R0 = r0;
        R1 = r1;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R10) LR = (u32)0x801D600 | 1u;
        CALL_LEAF(battle_queueDigitTileGfx, 0x801D600);
        SYNC_CHECK(0x801D600, R4, R10);
        lr = LR;
        RET_ASSERT(0x801D600);
    }
    /* 0801D600: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 0801D602: mov r0, r7 */
    r0 = r7;
    /* 0801D604: bl battle_queueDigitTileGfx */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D608 | 1u;
        CALL_LEAF(battle_queueDigitTileGfx, 0x801D608);
        SYNC_CHECK(0x801D608, R4, R6, R7, R10);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801D608);
    }
    /* 0801D608: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 0801D60A: cmp r4, #0 */
    nz = SUBS(r4, 0);
    /* 0801D60C: bne locret_801D618 */
    if (COND_NE) {
        goto L_0801D618;
    }
    /* 0801D60E: ldr r0, off_801D650 // =textFontGlyphTiles_86A5D60 */
    r0 = A_textFontGlyphTiles_86A5D60;
    /* 0801D610: ldr r1, dword_801D64C // =0x6017760 */
    r1 = 0x6017760;
    /* 0801D612: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D614: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D618 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D618);
        SYNC_CHECK(0x801D618, R4, R6, R7, R10);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801D618);
    }
L_0801D618:;
    /* 0801D618: pop {r4,r6,r7,pc} */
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
    /* 0801D61A: push {r1,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        R2 = r2;
        SYNC_SNAP(R1) LR = (u32)0x801D628 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D628);
        SYNC_CHECK(0x801D628, R1);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D628);
    }
    /* 0801D628: pop {r1,pc} */
    {
        u32 a = SP;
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
L_0801D65C:;
    /* 0801D65C: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D666 | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x801D666);
        SYNC_CHECK(0x801D666, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D666);
    }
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
    if (COND_NE) {
        goto L_0801D6C8;
    }
    /* 0801D674: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D676: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D678: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D67C | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x801D67C);
        SYNC_CHECK(0x801D67C, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D67C);
    }
    /* 0801D67C: ldrh r1, [r0,#0x36] */
    r1 = LD16(r0 + 0x36);
    /* 0801D67E: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0801D688;
    }
    /* 0801D680: bne loc_801D688 */
    /* 0801D682: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0801D684: cmp r1, #0 */
    nz = SUBS(r1, 0);
    /* 0801D686: beq locret_801D6C8 */
    if (COND_EQ) {
        goto L_0801D6C8;
    }
L_0801D688:;
    /* 0801D688: ldr r1, [r5,#0x48] */
    r1 = LD32(r5 + 0x48);
    /* 0801D68A: mov r0, #0x34 */
    r0 = 0x34;
    /* 0801D68C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0801D68E: bl projectObjectToScreen_800362C */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D692 | 1u;
        CALL_LEAF(projectObjectToScreen_800362C, 0x801D692);
        SYNC_CHECK(0x801D692, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D692);
    }
    /* 0801D692: cmp r2, #0 */
    nz = SUBS(r2, 0);
    /* 0801D694: beq locret_801D6C8 */
    if (COND_EQ) {
        goto L_0801D6C8;
    }
    /* 0801D696: bl battle_applyNaviStatsXYOffset */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D69A | 1u;
        CALL_LEAF(battle_applyNaviStatsXYOffset, 0x801D69A);
        SYNC_CHECK(0x801D69A, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801D69A);
    }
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
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 0801D6B6: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801D6BA | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801D6BA);
        SYNC_CHECK(0x801D6BA, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x801D6BA);
    }
    /* 0801D6BA: pop {r0,r1} */
    {
        u32 a = SP;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D6C8 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801D6C8);
        SYNC_CHECK(0x801D6C8, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801D6C8);
    }
L_0801D6C8:;
    /* 0801D6C8: pop {r4-r7,pc} */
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
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
    /* 0801D6D8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801D6DA: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R5) LR = (u32)0x801D6E6 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte, 0x801D6E6);
        SYNC_CHECK(0x801D6E6, R2, R3, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D6E6);
    }
    /* 0801D6E6: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 0801D6E8: ldr r3, off_801D6FC // =dword_801D700 */
    r3 = A_dword_801D700;
    /* 0801D6EA: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0801D6EC: pop {r0,r1} */
    {
        u32 a = SP;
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
enum {
    HP_READOUT_COLOR = 0x52, /* u8:  colour of the number */
    HP_READOUT_HOLD = 0x54   /* u8:  frames left before the colour settles */
};

enum {
    HP_COLOR_NORMAL = 0,
    HP_COLOR_RISING = 1,
    HP_COLOR_FALLING = 2, /* also used for low HP */
    HP_HOLD_FRAMES = 15,
    HP_STEP_SHIFT = 3, /* each frame covers an eighth of the gap... */
    HP_MIN_STEP = 4    /* ...plus this much */
};

/* Roll the displayed HP of the first living opponent toward its real HP, and
 * pick the colour of the number. The incoming opponentHp, change and shownHp
 * are handed back unchanged on paths that do not compute them. */
static void update_opponent_hp_readout(Rec_update_opponent_hp_readout_readout *readout) {
    BattleState *battleState = eToolkit.BattleStatePtr;
    /* The list of living opponents holds object pointers. */
    BattleObject **aliveOpponents = (BattleObject **)battleState->AliveOpponentActors;
    BattleObject *opponent = aliveOpponents[0];

    if (opponent == NULL) {
        offsetof(BattleState, AliveOpponentActors);
        return;
    }

    u32 hp = opponent->HP;
    u32 shown = readout->unk_50;

    if (hp != shown) {
        u32 step, next;
        bool overshot;

        if (hp < shown) {
            readout->unk_52 = HP_COLOR_FALLING;
            step = ((s32)(shown - hp) >> HP_STEP_SHIFT) + HP_MIN_STEP;
            next = shown - step;
            overshot = (s32)next < (s32)hp;
        } else {
            readout->unk_52 = HP_COLOR_RISING;
            step = ((s32)(hp - shown) >> HP_STEP_SHIFT) + HP_MIN_STEP;
            next = shown + step;
            overshot = (s32)next > (s32)hp;
        }

        if (overshot) {
            next = hp;
        }

        readout->unk_50 = next;
        readout->unk_54 = HP_HOLD_FRAMES;
        return;
    }

    u32 hold = readout->unk_54;
    if (hold != 0) {
        /* Only count down; the colour settles on a later frame. */
        readout->unk_54 = hold - 1;
        return;
    }

    u32 lowHp = opponent->MaxHP >> 2;
    u32 color = hp <= lowHp ? HP_COLOR_FALLING : HP_COLOR_NORMAL;
    readout->unk_52 = color;
}

Next battle_stepOpponentHpReadout_801D71A(void) {
    update_opponent_hp_readout(G(Rec_update_opponent_hp_readout_readout, R5));
    RETURN_TO_CALLER();
}

/* ── ui_drawNumericCounter_801D792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert_sub_801D792(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_sub_801D792(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

typedef struct {
    u32 r6, r7;
} call_CopyBackgroundTiles_result_sub_801D792;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_801D792 call_CopyBackgroundTiles_sub_801D792(u32 r0, u32 r1, u32 r2,
                                                                                               u16 *r3, u32 r4,
                                                                                               u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_801D792){R6, R7};
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sub_801D792(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

enum {
    COUNTER_VALUE_OFFSET = 0x50, /* u16: number to display */
    COUNTER_GFX_OFFSET = 0x52,   /* u8: which 0x20-byte graphic to load */

    COUNTER_DIGITS = 4,
    COUNTER_DIGIT_TILE = 0xC1A0,   /* top tile of digit 0; each digit is a top/bottom pair */
    COUNTER_BLANK_DIGITS = 0xAAAA, /* digit 0xA in every position */
    COUNTER_TILE_X = 0x19,
    COUNTER_TILE_Y = 0,
    COUNTER_TILE_BLOCK = 3
};

/* Draw the structure's number as 8x16 digits on the background and queue its graphic. */
/* register form: the digit tilemap is built in a guest stack buffer whose address is
 * passed to CopyBackgroundTiles */
static void draw_counter(u32 counter) {
    u32 digits, shift;
    u16 *tiles;
    u16 *bottom_row;
    u32 gfx_src;
    s32 column;

    SP -= 0x20; /* saved-register area + 0x10-byte tile buffer */
    tiles = G(u16, SP);
    bottom_row = G(u16, (u32)(uintptr_t)tiles + COUNTER_DIGITS * 2);

    /* BCD digits of the value, with every unused leading position set to blank */
    digits = call_memory_bcdConvert_sub_801D792(LD16(counter + COUNTER_VALUE_OFFSET));
    shift = (call_countHexDigits_8000C5C_sub_801D792(digits) << 2) & 0xFF;
    if (shift < 32) {
        digits |= (u32)COUNTER_BLANK_DIGITS << shift;
    }

    /* fill the 4x2 tilemap from the rightmost digit leftwards */
    for (column = COUNTER_DIGITS - 1; column >= 0; column--) {
        u32 tile = COUNTER_DIGIT_TILE + (digits & 0xF) * 2;
        ST16((u32)(uintptr_t)tiles + column * 2, tile);
        ST16((u32)(uintptr_t)bottom_row + column * 2, tile + 1);
        digits >>= 4;
    }

    SP -= 4;
    ST32(SP, counter);
    call_CopyBackgroundTiles_sub_801D792(COUNTER_TILE_X, COUNTER_TILE_Y, COUNTER_TILE_BLOCK, tiles, COUNTER_DIGITS, 2);
    R5 = LD32(SP); /* the transfer routine runs with r5 = the structure again */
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

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

enum {
    ALWAYS_SIMPLE_BATTLE_MODE = 5,
    NORMAL_ANIM_EVENT_LOW = 0x63, /* low byte of event flag 0x163 */
    SIMPLE_ANIM_EVENT_LOW = 0xE0, /* low byte of event flag 0xE0 */
    NORMAL_ANIM_BATTLE_EFFECT = 0x200000
};

/* Decide whether battle animations should use the simple mode.
 * Returns 1 for simple mode, 0 otherwise. */
u32 battle_should_use_simple_anim_mode(void) {
    u32 mode = call_GetBattleMode_battle_shouldUseSimpleAnimMode_801D814();

    if (mode == 1) {
        return 0;
    }
    if (mode == ALWAYS_SIMPLE_BATTLE_MODE) {
        return 1;
    }

    if (!call_TestEventFlagFromImmediate(1, NORMAL_ANIM_EVENT_LOW)) { /* event 0x163 set: normal mode */
        return 0;
    }
    if (!call_TestBattleFlag_0x40()) { /* battle flag 0x40 set: normal mode */
        return 0;
    }
    if (call_GetBattleEffects() & NORMAL_ANIM_BATTLE_EFFECT) { /* this battle effect is active: normal mode */
        return 0;
    }

    /* event 0xE0 must be set for simple mode */
    if (call_TestEventFlagFromImmediate(0, SIMPLE_ANIM_EVENT_LOW)) {
        return 0;
    }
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

enum {
    BATTLE_SCENE_BG3_CONTROL = 0x1F09 /* BG3 control value of the battle scene */
};

/* eStruct2035280 layout as this function uses it: the player's battle object, kept for later frames. */
typedef struct {
    u8 pad_00[0x48];
    u32 PlayerObject;
} BattleScenePlayerRecord;

/* Set the battle scene's BG3 control value, queue its GFX transfers, and
 * store the player object pointer in the battle struct for later frames. */
void battle_setupSceneFrame(void) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG3Control = BATTLE_SCENE_BG3_CONTROL;

    call_QueueGFXTransfersInList_battle_sceneFrameSetup_801DA24(A_battleSceneGfxTransferList);

    u32 playerObject = call_battle_preUpdateAndGetPlayerObject_80103EC_battle_sceneFrameSetup_801DA24();
    ((BattleScenePlayerRecord *)&eStruct2035280)->PlayerObject = playerObject;
}

/* battle_sceneFrameSetup_801DA24: inputs r10; outputs r3 r5 (left by the GFX queue call) */
Next battle_sceneFrameSetup_801DA24(void) {
    battle_setupSceneFrame();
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
void run_selected_routines(u32 mask) {
    const u32 *entry = off_801DA6C;

    while (mask != 0) {
        bool selected = mask & 1;
        mask >>= 1;
        if (selected) {
            call_table_routine((u32 *)&*entry, mask);
        }
        entry += 1;
    }
}

/* dispatch_801DA48(r0 = routine bit mask) */
Next dispatch_801DA48(void) {
    run_selected_routines(R0);
    SET_FLAGS_ADD(0, 0); /* the loop always ends with Z set, N, C and V clear */
    RETURN_TO_CALLER();
}

/* ── dispatch_801DACC ── */

/* register form: the handlers take the HUD state in r5, and the dispatcher's
 * table cursor and remaining bits are live in r6/r7; r5-r7 are restored afterwards.
 * They are entered with the flags of the bit test: C set, Z/N from the remaining bits. */
static u32 call_update_handler_dispatch_801DACC(u32 handler, u32 table_entry, u32 remaining, bool overflow) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = handler;
    R5 = A_eStruct2035280;
    R6 = table_entry;
    R7 = remaining;
    if (overflow) {
        SET_FLAGS_CMP(0x80000000, 1); /* C = 1, V = 1 */
    } else {
        SET_FLAGS_CMP(0, 0); /* C = 1, V = 0 */
    }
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
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow) {
    u32 pending = eStruct2035280.UnkFlags_44 & requested;
    DispatchResult_dispatch_801DACC result;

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
    DispatchResult_dispatch_801DACC result = run_update_handlers_dispatch_801DACC(R0, OVERFLOW_FLAG());
    R0 = result.r0;
    SET_FLAGS_ADD(result.overflow_seed, result.overflow_seed & 1); /* C = 0, V */
    RETURN_TO_CALLER();
}

/* ── flags_clearBitMaskOne_801DB54 ── */
u32 clear_flag_bits(u32 clear_mask);

enum {
    BATTLE_FLAG_BIT_ONE = 1, /* the battle flag bit that this function turns off */
};

/* Turn off bit 0x1 of the battle flag word. Returns what clear_flag_bits returns. */
static u32 clear_battle_flag_bit_one(void) {
    return clear_flag_bits(BATTLE_FLAG_BIT_ONE);
}

/* flags_clearBitMaskOne_801DB54: no arguments. Besides the callee's result, the original
 * leaves the mask and the address of the flag struct behind for its caller. */
Next flags_clearBitMaskOne_801DB54(void) {
    R2 = clear_battle_flag_bit_one();
    R0 = BATTLE_FLAG_BIT_ONE;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_setUnkFlagBit0_eStruct2035280_801DB60 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum { STORY_BATTLE_UNK_FLAG_BIT0 = 1 };

/* Set bit 0 of the story-battle related flag word in eStruct2035280.
 * Returns the updated flag word. */
static u32 set_unk_flag_bit0_eStruct2035280(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STORY_BATTLE_UNK_FLAG_BIT0);
}

/* battle_setUnkFlagBit0_eStruct2035280_801DB60: lr -> r0 r1 r2 lr */
Next battle_setUnkFlagBit0_eStruct2035280_801DB60(void) {
    R2 = set_unk_flag_bit0_eStruct2035280();
    R0 = STORY_BATTLE_UNK_FLAG_BIT0;
    R1 = A_eStruct2035280;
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
    FlagsClearResult_flags_clearBitMaskTwo_801DB6C result = {mask, A_eStruct2035280, outcome};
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
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

typedef struct {
    u32 flag_bits;
    u32 flag_word;
} SetBitMaskTwoResult;

/* Set bit 1 in the battle flag word. Returns the mask that was set and the updated word. */
static SetBitMaskTwoResult set_flag_bits_bit1(void) {
    SetBitMaskTwoResult result;
    result.flag_bits = 1u << 1;
    result.flag_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.flag_bits);
    return result;
}

/* flags_setBitMaskTwo_801DB78() -> (r0 = mask, r1 = flag struct address, r2 = updated flag word) */
Next flags_setBitMaskTwo_801DB78(void) {
    SetBitMaskTwoResult result = set_flag_bits_bit1();
    R0 = result.flag_bits;
    R1 = A_eStruct2035280;
    R2 = result.flag_word;
    RETURN_TO_CALLER();
}

/* ── battleObject_registerCustomArm_801DB84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battleObject_registerCustomArm_801DB84(u32 value) {
    return battle_network_invert(value).result;
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);

/* battleObject_registerCustomArm_801DB84: 0801DB84-0801DBD4 THUMB, bn6f asm00_2.s:31640 */

enum {
    ARM_SLOT_COUNT = 6,  /* entries in the custom-arm table */
    CUSTOM_ARM_POSE = 3, /* pose whose arm attachment point is looked up */
    ARM_HEIGHT_BIAS = 8  /* added to the attachment height before it is negated */
};

/* Register the battle object in the custom-arm table, unless it is already there.
 * searchResult receives the number of slots left in the search if the object is
 * already registered, or 0 if the table is full. When a slot is claimed it is set
 * to the object's DirectionFlip before the position lookup, and then holds
 * whatever that lookup leaves there. */
void register_custom_arm(BattleObject *battleObject, u32 *searchResult) {
    u32 invert;
    u32 index;
    Rec_dword_20352E0 *slot;
    ArmPosition_getBattleArmPositionMaybe_8018810 position;

    invert = call_battle_networkInvert_battleObject_registerCustomArm_801DB84(battleObject->Alliance);

    /* Already registered: report where the search stopped. */
    for (index = 0; index < ARM_SLOT_COUNT; index++) {
        slot = &dword_20352E0[index];
        if (slot->unk_00_u8 != 0 && slot->unk_04 == battleObject) {
            *searchResult = ARM_SLOT_COUNT - index;
            return;
        }
    }

    /* Not registered: claim the first free slot. */
    for (index = 0; index < ARM_SLOT_COUNT; index++) {
        slot = &dword_20352E0[index];
        if (slot->unk_00_u8 == 0) {
            slot->unk_03 = invert;
            *searchResult = battleObject->DirectionFlip;
            position =
                get_battle_arm_position(battleObject->NameID, CUSTOM_ARM_POSE, battleObject->Alliance, *searchResult);
            slot->unk_01 = position.x;
            slot->unk_02 = -position.y - ARM_HEIGHT_BIAS;
            slot->unk_04 = battleObject;
            slot->unk_00_u8 = 1; /* slot in use */
            return;
        }
    }

    /* Table full. */
    *searchResult = 0;
}

Next battleObject_registerCustomArm_801DB84(void) {
    u32 savedR4 = R4;
    register_custom_arm(G(BattleObject, R5), &R3);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleRefreshTrackedObjectArmPos_801DBD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
} call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1,
                                                                                                   u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){R0, R1, R2, R3, R4, R5};
}

/* battleRefreshTrackedObjectArmPos_801DBD4: 0801DBD4-0801DC06 THUMB, bn6f asm00_2.s:31691
 *
 * Looks up the object in the 6-slot arm-tracking table (8 bytes per slot:
 * u8 in_use at +0, u32 object at +4, arm bytes written at +1 and +2).
 * If found, recomputes the arm position for that slot. If not, leaves the slot table alone.
 */
#define ARM_TRACK_SLOT_COUNT 6
#define ARM_TRACK_SLOT_SIZE  8

ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in) {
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
            call_getBattleArmPositionMaybe_8018810(object->NameID, 3, object->Alliance, object->DirectionFlip);

        /* Store the arm X byte and the negated, offset Y byte into the slot. */
        u32 negated = 0u - pos.r1;
        u32 arm_y = negated - 8;
        entry->unk_01 = pos.r0;
        entry->unk_02 = arm_y;

        res.r1 = arm_y;
        res.r2 = pos.r2;
        res.r3 = pos.r3;
        res.cmp_lhs = negated;
        res.cmp_rhs = 8;
    }
    return res;
}

Next battleRefreshTrackedObjectArmPos_801DBD4(void) {
    ArmRefreshResult res = refresh_tracked_arm_pos(G(BattleObject, R5), R1);
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battleObject_setCustomGaugeBarAnimate_801DC06 ── */
/* Custom-gauge bar animation slots: a small table searched by the battle object that owns a slot. */
enum {
    GAUGE_ANIM_SLOT_COUNT = 6,
    GAUGE_ANIM_PANEL_INDEX_BIAS = 8 /* subtracted from the panel index before it is stored */
};

/* Find the slot in use for `key`. If found, store param A and the biased param B
 * into it. If not found, change nothing.
 * The result is filled in declaration order: the adapter's second, third and fourth
 * outputs, then the two operands of the last compare. */
GaugeAnimResult set_gauge_anim_for_key(u32 param_a, u32 param_b, u32 key) {
    u8 in_use = 0;
    u32 i;

    for (i = 0; i < GAUGE_ANIM_SLOT_COUNT; i++) {
        in_use = dword_20352E0[i].unk_00_u8;
        if (in_use != 0 && dword_20352E0[i].unk_04 == key) {
            u32 panel_index = param_b - GAUGE_ANIM_PANEL_INDEX_BIAS;
            u32 slots_left = GAUGE_ANIM_SLOT_COUNT - i;

            dword_20352E0[i].unk_01 = param_a;
            dword_20352E0[i].unk_02 = panel_index;
            /* The flags come from removing the bias from param B. */
            return (GaugeAnimResult){panel_index, in_use, slots_left, param_b, GAUGE_ANIM_PANEL_INDEX_BIAS};
        }
    }

    /* The flags come from the loop count reaching zero (1 - 1). */
    return (GaugeAnimResult){param_b, in_use, 0, 1, 1};
}

/* sub_801DC06(r0 = param A, r1 = param B, r5 = key) -> r1, r2, r3, C, V
 * r0 is clobbered and r4, r6, r7 are restored by the original's pop. */
Next battleObject_setCustomGaugeBarAnimate_801DC06(void) {
    GaugeAnimResult res = set_gauge_anim_for_key(R0, R1, R5);
    R1 = res.panel_index_or_param_b;
    R2 = res.in_use;
    R3 = res.slots_left;
    RETURN_TO_CALLER();
}

/* ── releaseSlotByValue_801DC36 ── */
enum { SLOT_COUNT = 6 };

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
            return (SlotReleaseResult){.status = 0, .last_flag = flag, .remaining = remaining};
        }
        ++slot;
        --remaining;
    }

    return (SlotReleaseResult){.status = 1, .last_flag = flag, .remaining = 0};
}

Next releaseSlotByValue_801DC36(void) {
    SlotReleaseResult result = release_slot_by_value(R5);
    R2 = result.last_flag;
    R3 = result.remaining;
    RETURN_TO_CALLER();
}

/* ── battleClearFlagBit2 ── */
/* Values left in the guest result registers by the flag routine, as the adapter hands them back. */
typedef struct {
    u32 cleared_mask; /* the value the flag routine leaves as its first result */
    u32 flag_out_1;   /* second result of the flag routine */
    u32 flag_out_2;   /* third result of the flag routine */
} FlagClearResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline FlagClearResult call_clear_flag_bits_raw(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (FlagClearResult){mask, A_eStruct2035280, result};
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
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    /* the flag this function raises in the flag word of eStruct2035280 */
    STATUS_FLAG_801DC6E = 1 << 2
};

/* Raises this function's flag in the eStruct2035280 flag word.
 * Returns the updated flag word. */
static u32 set_status_flag_801DC6E(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STATUS_FLAG_801DC6E);
}

/* battle_setFlag0x04_eStruct2035280_801DC6E: 0801DC6E-0801DC7C THUMB
 *   inputs:  c lr
 *   outputs: r0 r1 r2 lr
 *   clobbers: nz c
 *   preserved: - */
Next battle_setFlag0x04_eStruct2035280_801DC6E(void) {
    R2 = set_status_flag_801DC6E();
    R0 = STATUS_FLAG_801DC6E;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_statusListClaimSlot_801DC7C ── */
/* ---------------------------------------------------------------------------
 * Object status list: four slots at byte_203EB50.  A slot is free when its
 * kind byte is zero; a claimed slot caches a battle object's name ID and HP
 * (shown by the battle UI) together with the object pointer.
 *
 * Slot fields: unk_00 kind, unk_02 HP, unk_04 and unk_05 the two caller bytes,
 * offset 6 name ID, unk_08 and unk_09 cleared on claim, unk_0C owning object,
 * unk_10 claim stamp.
 * ------------------------------------------------------------------------- */
enum {
    STATUS_SLOTS = 4,
    STATUS_KIND_FREE = 0,
    STATUS_KIND_NORMAL = 3,
    STATUS_KIND_SPECIAL = 0x1B,
    STATUS_CLAIM_STAMP = 0x0B0B0B0B, /* written to a slot when it is claimed */
    STATUS_UI_REQUEST = 4            /* request bit that refreshes the status readouts */
};

/* Status slot layout as this function uses it: the name ID, which the record type leaves as a gap. */
typedef struct {
    u8 pad_00[6];
    u16 NameID;
    u8 pad_08[12];
} StatusSlotNameRecord;

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

/* The claim's result, plus the address the UI request leaves behind. */

/* Claim a status slot for `object`, storing the two caller bytes beside it.
 * The first free slot wins; if the object already owns a slot, or all four
 * slots are taken, nothing is written.  A successful claim pokes the request
 * bit so the UI rebuilds.
 * The status holds, in order: 1 if nothing was claimed (else 0); the last
 * owner scanned (on a claim, the request word); the number of slots left to
 * scan (on a claim, the slot kind); and the two sides of the last compare. */
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object) {
    u32 slot = 0;
    BattleObject *owner = NULL; /* owner of the last occupied slot looked at */
    bool duplicate = false;

    while (byte_203EB50[slot].unk_00 != STATUS_KIND_FREE) {
        owner = (BattleObject *)byte_203EB50[slot].unk_0C;
        if (owner == object) { /* the object already has a slot */
            duplicate = true;
            break;
        }
        slot++;
        if (slot == STATUS_SLOTS) { /* all slots are in use */
            break;
        }
    }

    if (duplicate || slot == STATUS_SLOTS) {
        /* the last compare on these paths was between equal values */
        StatusSlotClaim refused = {{1, (uintptr_t)owner, STATUS_SLOTS - slot, 0, 0}, param1};
        return refused;
    }

    u16 name_id = object->NameID;
    u8 kind = STATUS_KIND_NORMAL;
    if (name_id == BATTLE_OBJECT_NAME_ID_STATUS_LIST_MEMBER ||
        (name_id >= BATTLE_OBJECT_NAME_ID_BLOCK_FIRST && name_id <= BATTLE_OBJECT_NAME_ID_BLOCK_LAST)) {
        kind = STATUS_KIND_SPECIAL; /* a few special name IDs use the other kind */
    }

    ((StatusSlotNameRecord *)&byte_203EB50[slot])->NameID = name_id;
    byte_203EB50[slot].unk_00 = kind;
    byte_203EB50[slot].unk_04 = param0;
    byte_203EB50[slot].unk_05 = param1;
    byte_203EB50[slot].unk_02 = object->HP;
    byte_203EB50[slot].unk_10 = STATUS_CLAIM_STAMP;
    byte_203EB50[slot].unk_0C = (Rec_update_hp_meters_object *)object;
    byte_203EB50[slot].unk_08 = 0;
    byte_203EB50[slot].unk_09 = 0;

    SetRequestBitsResult request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(STATUS_UI_REQUEST);

    /* the name ID compares are the last to set carry and overflow */
    StatusSlotClaim claimed = {{0, request.bits, kind, name_id, BATTLE_OBJECT_NAME_ID_BLOCK_LAST}, request.base};
    return claimed;
}

AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object) {
    return claim_status_slot(param0, param1, object).status;
}

/* battle_statusListClaimSlot_801DC7C(r0 = param0, r1 = param1, r5 = battle object) -> r0 */
Next battle_statusListClaimSlot_801DC7C(void) {
    StatusSlotClaim out = claim_status_slot(R0, R1, G(BattleObject, R5));
    R0 = out.status.added;
    R1 = out.request_base;
    R3 = out.status.slots_left_or_new_kind;
    SET_FLAGS_CMP(out.status.cmp_a, out.status.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_setOwnedSlotValues_801DCCC ── */
/* Table of 4 records at byte_203EB50, 0x14 bytes each. */
#define OWNED_SLOT_COUNT  4
#define OWNED_SLOT_SIZE   0x14
#define oOwnedSlot_Flags  0x00
#define oOwnedSlot_Value4 0x04
#define oOwnedSlot_Value5 0x05
#define oOwnedSlot_Owner  0x0C
#define OWNED_SLOT_ACTIVE 1

/* Set the two value bytes of the active slot belonging to `owner`. */
SetSlotResult set_owned_slot_values(u32 value4, u32 value5, u32 owner) {
    SetSlotResult result;
    Rec_byte_203EB50 *slot = byte_203EB50;
    u32 slotsLeft;

    result.activeMask = OWNED_SLOT_ACTIVE;
    for (slotsLeft = OWNED_SLOT_COUNT; slotsLeft != 0; slotsLeft--) {
        if ((slot->unk_00 & OWNED_SLOT_ACTIVE) && slot->unk_0C == owner) {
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

Next battle_setOwnedSlotValues_801DCCC(void) {
    SetSlotResult result = set_owned_slot_values(R0, R1, R5);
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
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    if ((r0 & r1) == 0) {
        goto L_0801DD28;
    }
    /* 0801DD0C: beq loc_801DD28 */
    /* 0801DD0E: ldr r0, [r2,#0xc] */
    r0 = LD32(r2 + 0xC);
    /* 0801DD10: cmp r0, r5 */
    if (r0 != r5) {
        goto L_0801DD28;
    }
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
    {
        u32 a = r3, b = 1;
        r3 = a - b;
        if (a != b) {
            goto L_0801DD08;
        }
    }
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
enum { STATUS_SLOT_COUNT = 4, STATUS_SLOT_ACTIVE = 1 };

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
    release_matching_slot(R5, &slot, &remaining);
    R1 = 1;
    R2 = slot;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlag8AndCall3005EBA_801DD60 ── */
/*
 * battle_clearFlag8AndCall3005EBA_801DD60: Proposed name: battle_clearFlagAndDrawBgTiles_801DD60. Clears one battle flag bit and then draws
 * a block of background tiles through the shared BG tile routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD60-0801DD7C THUMB, bn6f asm00_2.s:32609). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801DD60_typed) */
static Next L_battle_clearFlag8AndCall3005EBA_801DD60(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801DD60:;
    /* 0801DD60: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801DD62: mov r0, #1 */
    r0 = 1;
    /* 0801DD64: lsl r0, r0, #3 */
    {
        u32 t = (r0 << 3);
        c = ((r0 >> 29) & 1);
        r0 = t;
    }
    /* 0801DD66: bl flags_clearBits_20352C4_801BEC2 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x801DD6A | 1u;
        CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801DD6A);
        SYNC_CHECK(0x801DD6A, R3, R4, R5);
        lr = LR;
        RET_ASSERT(0x801DD6A);
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801DD7A | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801DD7A);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801DD7A);
    }
    /* 0801DD7A: pop {r4,r5,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801DD60_typed(void) {
    u32 return_address = LR;
    run(L_battle_clearFlag8AndCall3005EBA_801DD60);
    LR = return_address;
    return R0;
}

/*
 * battle_clearFlag8AndCall3005EBA_801DD60() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearFlag8AndCall3005EBA_801DD60(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, lr = LR, c = cpu.c;
L_0801DD7C:;
    /* 0801DD7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DD7E: mov r0, #1 */
    r0 = 1;
    /* 0801DD80: lsl r0, r0, #3 */
    {
        u32 t = (r0 << 3);
        c = ((r0 >> 29) & 1);
        r0 = t;
    }
    /* 0801DD82: bl flagSetBits_eStruct2035280_801BEB8 */
    {
        R0 = r0;
        LR = (u32)0x801DD86 | 1u;
        CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801DD86);
        lr = LR;
        RET_ASSERT(0x801DD86);
    }
    /* 0801DD86: pop {pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 0801DD88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DD8A: ldr r0, off_801DDA0 // =off_801DDA4 */
    r0 = A_off_801DDA4;
    /* 0801DD8C: bl QueueGFXTransfersInList // (u32 *dataRefs) -> void */
    {
        R0 = r0;
        LR = (u32)0x801DD90 | 1u;
        CALL_LEAF(QueueGFXTransfersInList, 0x801DD90);
        lr = LR;
        RET_ASSERT(0x801DD90);
    }
    /* 0801DD90: mov r0, #8 */
    r0 = 8;
    /* 0801DD92: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        LR = (u32)0x801DD96 | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801DD96);
        lr = LR;
        RET_ASSERT(0x801DD96);
    }
    /* 0801DD96: mov r0, #8 */
    r0 = 8;
    /* 0801DD98: bl dispatch_801DA48 */
    {
        R0 = r0;
        LR = (u32)0x801DD9C | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801DD9C);
        lr = LR;
        RET_ASSERT(0x801DD9C);
    }
    /* 0801DD9C: pop {pc} */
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

/* ── battle_call3005EBAAndClearFlag10_801DDD8 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The rectangle of the battle screen that is filled, and the tile used to fill it. */
enum { AREA_X = 6, AREA_Y = 0, AREA_BACKGROUND = 3, AREA_FILL_TILE = 0, AREA_WIDTH = 18, AREA_HEIGHT = 2 };

typedef struct {
    u32 flag_mask;
    u32 clear_result;
    u32 fill_tile;
} AreaClearResult;

/* Fill the area of the background with the blank tile, then clear bit 4 of the flag word. */
static AreaClearResult fill_area_and_clear_flag(void) {
    fill_background_rect(AREA_X, AREA_Y, AREA_BACKGROUND, AREA_FILL_TILE, AREA_WIDTH, AREA_HEIGHT);
    u32 flag_mask = 1u << 4;
    u32 clear_result = clear_flag_bits(flag_mask);
    return (AreaClearResult){flag_mask, clear_result, AREA_FILL_TILE};
}

/* battle_call3005EBAAndClearFlag10_801DDD8: besides the mask, leaves behind the flag struct's address, the flag clear's result
 * and the fill tile, as the original's calls do. */
Next battle_call3005EBAAndClearFlag10_801DDD8(void) {
    AreaClearResult result = fill_area_and_clear_flag();
    R0 = result.flag_mask;
    R1 = A_eStruct2035280;
    R2 = result.clear_result;
    R3 = result.fill_tile;
    RETURN_TO_CALLER();
}

/* ── setupBattleBackground_801DDF6 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    BATTLE_BG_GFX_SIZE = 0x20,
    BATTLE_BG_STAMP_X = 6,
    BATTLE_BG_STAMP_Y = 0,
    BATTLE_BG_STAMP_BLOCK = 3,
    BATTLE_BG_STAMP_WIDTH = 18,
    BATTLE_BG_STAMP_HEIGHT = 2,
    BATTLE_BG_ENABLE_FLAG = 1 << 4
};

/* What the battle background setup hands back to its caller. */
typedef struct {
    u32 enable_flag;   /* the flag bit that was set */
    u32 status_addr;   /* structure that holds the flag word */
    u32 status_flags;  /* flag word after the bit was set */
    u32 tile_ids_end;  /* tile id source position after the stamp */
    u32 caller_first;  /* caller's value, handed back unchanged */
    u32 caller_second; /* caller's value, handed back unchanged */
} BattleBackgroundResult;

/* Queue the battle background graphics, stamp the tilemap, and enable the background. */
static BattleBackgroundResult setup_battle_background(u32 caller_first, u32 caller_second) {
    BattleBackgroundResult result;
    CopyTilesResult stamp;

    queue_eight_word_transfer(A_dword_86E1C78, A_iGfxTransferBuffer, BATTLE_BG_GFX_SIZE);
    stamp = copy_background_tile_block(BATTLE_BG_STAMP_X, BATTLE_BG_STAMP_Y, BATTLE_BG_STAMP_BLOCK,
                                       battleBgStampTileIds_801ED6C, BATTLE_BG_STAMP_WIDTH, BATTLE_BG_STAMP_HEIGHT);
    result.status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_BG_ENABLE_FLAG);

    result.enable_flag = BATTLE_BG_ENABLE_FLAG;
    result.status_addr = A_eStruct2035280;
    result.tile_ids_end = stamp.tile_ptr;
    result.caller_first = caller_first;
    result.caller_second = caller_second;
    return result;
}

Next setupBattleBackground_801DDF6(void) {
    BattleBackgroundResult result = setup_battle_background(R4, R5);
    R0 = result.enable_flag;
    R1 = result.status_addr;
    R2 = result.status_flags;
    R3 = result.tile_ids_end;
    R4 = result.caller_first;
    R5 = result.caller_second;
    RETURN_TO_CALLER();
}

/* ── battle_runSetupAndClearFlag_801DE64 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The background rectangle that is filled: 18 by 2 tiles of tile 0, from column 6 of row 0. */
enum {
    FILL_X = 6,
    FILL_Y = 0,
    FILL_BACKGROUND = 3,
    FILL_TILE = 0,
    FILL_WIDTH = 0x12,
    FILL_HEIGHT = 2,
};

/* Battle flag bit cleared once the rectangle has been filled. */
#define SUB_801DE64_CLEARED_FLAG (1u << 0x11)

/* Fill a fixed rectangle of a background, then clear battle flag bit 17.
 * Returns what clearing the flag bit returns. */
static u32 fill_rect_and_clear_flag(void) {
    fill_background_rect(FILL_X, FILL_Y, FILL_BACKGROUND, FILL_TILE, FILL_WIDTH, FILL_HEIGHT);
    return clear_flag_bits(SUB_801DE64_CLEARED_FLAG);
}

Next battle_runSetupAndClearFlag_801DE64(void) {
    u32 saved_first = R4, saved_second = R5;
    R2 = fill_rect_and_clear_flag();
    R0 = SUB_801DE64_CLEARED_FLAG;
    R1 = A_eStruct2035280;
    R3 = FILL_TILE;
    R4 = saved_first;
    R5 = saved_second;
    RETURN_TO_CALLER();
}

/* ── battle_loadBgTileset_801DE82 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    PAGE_ZERO_STEP_BACK = 2,    /* extra step back applied to page 0 */
    TILE_ID_BLOCK_BYTES = 0x20, /* size of one page's entry in the tile id block table */

    STAMP_START_COLUMN = 6, /* rectangle of the stamp tiles inside the background block */
    STAMP_START_ROW = 0,
    STAMP_TILE_BLOCK = 3,
    STAMP_WIDTH = 0x12,
    STAMP_HEIGHT = 2,

    TILESET_LOADED_FLAG = 1 << 0x11 /* status bit: the battle background tileset is loaded */
};

typedef struct {
    u32 flag_bits;    /* status bit that was set */
    u32 status_flags; /* status flag word after setting it */
    u32 tile_ids_end; /* tile id source pointer after the stamp copy */
} TilesetLoadResult;

/* Load the battle background tileset graphics and mark it as loaded.
 * The tileset page (counted from 1) is selected by the scene's byte at 0x18. */
static TilesetLoadResult load_background_tileset(Rec_load_background_tileset_scene *scene) {
    u32 page = scene->unk_18;

    /* Page 0 is invalid: stepping back makes the table offset below wrap negative. */
    if (page == 0) {
        page -= PAGE_ZERO_STEP_BACK;
    }

    /* Queue the page's tile id block into the graphics transfer buffer. */
    u32 src = (page - 1) * TILE_ID_BLOCK_BYTES + A_battleOrderBgTileIdBlocks;
    queue_eight_word_transfer(src, A_iGfxTransferBuffer, TILE_ID_BLOCK_BYTES);

    /* Stamp the tile rectangle into the background tile block. */
    CopyTilesResult copy = copy_background_tile_block(STAMP_START_COLUMN, STAMP_START_ROW, STAMP_TILE_BLOCK,
                                                      battleBgStampTileIdsAlt_801EDB4, STAMP_WIDTH, STAMP_HEIGHT);

    TilesetLoadResult result;
    result.flag_bits = TILESET_LOADED_FLAG;
    result.status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.flag_bits);
    result.tile_ids_end = copy.tile_ptr;
    return result;
}

/* battle_loadBgTileset_801DE82(r5 = scene struct pointer) -> preserves r4, r5;
 * leaves the flag bit, status struct address, flag word and tile id pointer in r0-r3 */
Next battle_loadBgTileset_801DE82(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    TilesetLoadResult result = load_background_tileset(G(Rec_load_background_tileset_scene, R5));
    R0 = result.flag_bits;
    R1 = A_eStruct2035280;
    R2 = result.status_flags;
    R3 = result.tile_ids_end;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── custGauge_Init_801DED0 ── */
/* Customization gauge constants. */
#define CUST_GAUGE_VRAM_ADDR     0x0600C440 /* VRAM address of the gauge tiles */
#define CUST_GAUGE_TILES_BYTES   0x380      /* size of the gauge tile data in bytes */
#define CUST_GAUGE_REQUEST_BITS  0x10       /* request bit that marks the gauge for update */
#define CUST_GAUGE_DISPATCH_MASK 0x10       /* setup-routine mask for the gauge scene */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge_custGauge_Init_801DED0(void) {
    clear_cust_gauge();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_custGauge_Init_801DED0(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_custGauge_Init_801DED0(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_custGauge_Init_801DED0(u32 mask) {
    run_selected_routines(mask);
}

/* Reload the customization gauge: clear its state, upload its tiles to VRAM,
 * then request the gauge update and dispatch it. */
void custGauge_Init(void) {
    call_ClearCustGauge_custGauge_Init_801DED0();

    /* Copy the gauge tiles into VRAM. */
    call_QueueEightWordAlignedGFXTransfer_custGauge_Init_801DED0(A_custGaugeGfxTiles, CUST_GAUGE_VRAM_ADDR,
                                                                 CUST_GAUGE_TILES_BYTES);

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
static inline void call_QueueGFXTransfersInList(u32 *list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(list);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline u32 call_eStruct2035280_SetRequestBits_801BECC_battle_customGaugeResetForNewTurn(u32 request_bits) {
    return set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits).base;
}

typedef struct {
    u32 r2, r3, r4;
    Rec_winner_countdown_obj *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
    bool v;
} call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn
call_dispatch_801DA48_battle_customGaugeResetForNewTurn(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn){
        R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG()};
}

/* Start-of-turn reset of the custom gauge:
 *   - empty the gauge,
 *   - queue the graphics transfers that redraw the gauge GUI,
 *   - raise the gauge-refill request bit (0x20000) twice: once via the
 *     request setter and once through the 0x801DA48 dispatcher,
 *   - clear the two gauge state bytes in eStruct2035280.
 * Everything visible to callers (r1..r12) is just what the callees leave
 * behind, so the typed function relays those register values. */

GaugeResetOutputs reset_custom_gauge_for_new_turn(void) {
    GaugeResetOutputs out;

    /* Empty the custom gauge. */
    call_ClearCustGauge();

    /* Queue the data list that redraws the gauge display. */
    call_QueueGFXTransfersInList(G(u32, A_off_801DF60));

    /* Set request bit 17 (0x20000) on eStruct2035280; its r1 survives
     * everything after it, so keep it for the caller. */
    out.r1 = call_eStruct2035280_SetRequestBits_801BECC_battle_customGaugeResetForNewTurn(1u << 17);

    /* Dispatch the same request bit. */
    call_dispatch_801DA48_result_battle_customGaugeResetForNewTurn dispatched =
        call_dispatch_801DA48_battle_customGaugeResetForNewTurn(1u << 17);

    /* Reset the gauge byte counters. */
    ST8(A_eStruct2035280 + 0x18, 0); /* byte_2035298 */
    ST8(A_eStruct2035280 + 0x19, 0); /* byte_2035299 */

    out.r2 = dispatched.r2, out.r3 = dispatched.r3, out.r4 = dispatched.r4, out.r5 = dispatched.r5,
    out.r6 = dispatched.r6, out.r7 = dispatched.r7, out.r8 = dispatched.r8, out.r9 = dispatched.r9,
    out.r10 = dispatched.r10, out.r11 = dispatched.r11, out.r12 = dispatched.r12;
    return out;
}

Next battle_customGaugeResetForNewTurn(void) {
    GaugeResetOutputs out = reset_custom_gauge_for_new_turn();
    R1 = out.r1, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = (u32)(uintptr_t)out.r5, R6 = out.r6, R7 = out.r7,
    R8 = out.r8, R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR, c = cpu.c;
    /* 0801DF32: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DF34: bl ClearCustGauge */
    {
        LR = (u32)0x801DF38 | 1u;
        CALL_LEAF(ClearCustGauge, 0x801DF38);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801DF38);
    }
    /* 0801DF38: ldr r0, off_801DF5C // =off_801DF60 */
    r0 = A_off_801DF60;
    /* 0801DF3A: bl QueueGFXTransfersInList // (u32 *dataRefs) -> void */
    {
        R0 = r0;
        LR = (u32)0x801DF3E | 1u;
        CALL_LEAF(QueueGFXTransfersInList, 0x801DF3E);
        lr = LR;
        RET_ASSERT(0x801DF3E);
    }
    /* 0801DF3E: ldr r0, off_801DF80 // =dword_86E1C78 */
    r0 = A_dword_86E1C78;
    /* 0801DF40: ldr r1, off_801DF84 // =byte_3001B00 */
    r1 = A_byte_3001B00;
    /* 0801DF42: ldr r2, dword_801DF88 // =0x20 */
    r2 = 0x20;
    /* 0801DF44: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x801DF48 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801DF48);
        lr = LR;
        RET_ASSERT(0x801DF48);
    }
    /* 0801DF48: mov r0, #1 */
    r0 = 1;
    /* 0801DF4A: lsl r0, r0, #0x11 */
    {
        u32 t = (r0 << 17);
        c = ((r0 >> 15) & 1);
        r0 = t;
    }
    /* 0801DF4C: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        LR = (u32)0x801DF50 | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801DF50);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801DF50);
    }
    /* 0801DF50: mov r0, #1 */
    r0 = 1;
    /* 0801DF52: lsl r0, r0, #0x11 */
    r0 = (r0 << 17);
    /* 0801DF54: bl dispatch_801DA48 */
    {
        R0 = r0;
        LR = (u32)0x801DF58 | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801DF58);
        lr = LR;
        RET_ASSERT(0x801DF58);
    }
    /* 0801DF58: pop {pc} */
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
/* eStruct2035280 layout as this function uses it: the header struct has only padding here. */
typedef struct {
    u8 pad_00[0x22];
    u16 EnemyCount;
} EnemyCountRecord;

/* Store the enemy count for the battle. */
void battle_setEnemyCount(u16 enemyCount) {
    ((EnemyCountRecord *)&eStruct2035280)->EnemyCount = enemyCount;
}

/* battle_setEnemyCountFromNaviStats_801DF8C(r0 = enemy count) -> nothing */
Next battle_setEnemyCountFromNaviStats_801DF8C(void) {
    battle_setEnemyCount((u16)R0);
    RETURN_TO_CALLER();
}

/* ── ClearCustGauge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_clear_flags(u32 flags_to_clear);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear);
}

/* layout as this function uses it: eStruct2035280 has only padding here in the header */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGaugeProgress;
} CustGaugeRecord;

enum {
    CUST_GAUGE_BATTLE_FLAGS = 0x12 /* battle flag bits tied to the custom gauge */
};

/* ClearCustGauge: reset the in-battle custom gauge's progress,
 * then clear its battle flags. */
void clear_cust_gauge(void) {
    ((CustGaugeRecord *)&eStruct2035280)->CustGaugeProgress = 0;
    call_battle_clearFlags(CUST_GAUGE_BATTLE_FLAGS);
}

/* Entry point. Takes no arguments and returns nothing; the original leaves
 * no outputs or flags for callers. */
Next ClearCustGauge(void) {
    clear_cust_gauge();
    RETURN_TO_CALLER();
}

/* ── SetCustGauge ── */
/* The custom gauge is capped at CUST_GAUGE_CAPACITY. */
enum { CUST_GAUGE_CAPACITY = 0x4000 };

/* The part of eStruct2035280 that holds the custom gauge, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGauge;
} CustGaugeRecord_SetCustGauge;

/* Cap the requested custom gauge value (signed compare) and store it as a halfword. */
SetCustGaugeResult set_cust_gauge(u32 requested) {
    SetCustGaugeResult result;

    if ((s32)requested > CUST_GAUGE_CAPACITY) {
        result.gauge = CUST_GAUGE_CAPACITY;
        /* capping leaves C and V clear, as comparing the cap with one above it does */
        result.comparedValue = CUST_GAUGE_CAPACITY;
        result.comparedLimit = CUST_GAUGE_CAPACITY + 1;
    } else {
        result.gauge = requested;
        result.comparedValue = requested;
        result.comparedLimit = CUST_GAUGE_CAPACITY;
    }
    ((CustGaugeRecord_SetCustGauge *)&eStruct2035280)->CustGauge = result.gauge;
    return result;
}

/* r1 is left as the original leaves it (restored from the stack). */
Next SetCustGauge(void) {
    SetCustGaugeResult result = set_cust_gauge(R0);
    SET_FLAGS_CMP(result.comparedValue, result.comparedLimit);
    RETURN_TO_CALLER();
}

/* ── AddCustGauge ── */
/* The Custom Gauge lives in eStruct2035280 */
enum { CUST_GAUGE_FULL = 0x4000 };

/* eStruct2035280, layout as this function uses it */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGauge;
} CustGaugeRecord_AddCustGauge;

/* Add amount to the Custom Gauge, capping it at full. There is no lower clamp:
 * the limit check is signed, and only the low halfword of the sum is stored.
 * Returns the address of the gauge's struct, which callers receive. */
u32 add_cust_gauge(u32 amount) {
    CustGaugeRecord_AddCustGauge *record = (CustGaugeRecord_AddCustGauge *)&eStruct2035280;
    s32 gauge = amount + record->CustGauge;

    if (gauge > CUST_GAUGE_FULL) {
        gauge = CUST_GAUGE_FULL;
    }

    record->CustGauge = gauge;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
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
    /* 0801DFD0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DFD2: ldr r2, off_801E0D8 // =eStruct2035280 */
    r2 = A_eStruct2035280;
    /* 0801DFD4: ldrh r1, [r2,#0x20] // (word_20352A0 - 0x2035280) */
    r1 = LD16(r2 + 0x20);
    /* 0801DFD6: sub r1, r1, r0 */
    {
        u32 a = r1, b = r0;
        r1 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_0801DFDC;
        }
    }
    /* 0801DFD8: bge loc_801DFDC */
    /* 0801DFDA: mov r1, #0 */
    r1 = 0;
L_0801DFDC:;
    /* 0801DFDC: strh r1, [r2,#0x20] // (word_20352A0 - 0x2035280) */
    ST16(r2 + 0x20, r1);
    /* 0801DFDE: pop {pc} */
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
/* The battle HUD struct eStruct2035280, layout as this function uses it: the
 * header struct has only padding where the custom gauge is. */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGauge;
} CustGaugeRecord_GetCustGauge;

/* The custom gauge (0 to 0x4000), kept in the battle HUD struct. */
u16 getCustGauge(void) {
    return ((CustGaugeRecord_GetCustGauge *)&eStruct2035280)->CustGauge;
}

/* getCustGauge() -> r0 */
Next GetCustGauge(void) {
    R0 = getCustGauge();
    RETURN_TO_CALLER();
}

/* ── chatbox_openMessageWindow_801DFEA ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The message window's cell rectangle and the flag bit that is cleared with it. */
enum {
    MESSAGE_RECT_COLUMN = 0,
    MESSAGE_RECT_ROW = 18,
    MESSAGE_RECT_WIDTH_CELLS = 17,
    MESSAGE_RECT_HEIGHT_CELLS = 2,
    MESSAGE_RECT_BACKGROUND = 3,
    MESSAGE_RECT_TILE = 0,
    /* Bit 6 of the flag word. */
    MESSAGE_WINDOW_FLAG = 1u << 6,
};

/* Fill the message window's rectangle with tile 0, then clear its bit in the flag word.
 * Returns what clearing the flag bit returns. */
static u32 open_message_window(void) {
    fill_background_rect(MESSAGE_RECT_COLUMN, MESSAGE_RECT_ROW, MESSAGE_RECT_BACKGROUND, MESSAGE_RECT_TILE,
                         MESSAGE_RECT_WIDTH_CELLS, MESSAGE_RECT_HEIGHT_CELLS);
    return clear_flag_bits(MESSAGE_WINDOW_FLAG);
}

/* 0801DFEA: besides the flag result, the original leaves the cleared mask, the flag
 * struct's address and the tile number behind, and keeps r4/r5. */
Next chatbox_openMessageWindow_801DFEA(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R2 = open_message_window();
    R0 = MESSAGE_WINDOW_FLAG;
    R1 = A_eStruct2035280;
    R3 = MESSAGE_RECT_TILE;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setUnkFlags44_0x40_801E006 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    BATTLE_FLAG_UNK_40 = 1 << 6, /* bit in the battle flag word, meaning not known */
};

/* Set bit 6 in the battle flag word and return the updated word. */
static u32 battle_set_unk_flag_0x40(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_FLAG_UNK_40);
}

/* battle_setUnkFlags44_0x40_801E006: inputs lr; outputs r0 r1 r2 lr; clobbers nz c */
Next battle_setUnkFlags44_0x40_801E006(void) {
    R2 = battle_set_unk_flag_0x40();
    R0 = BATTLE_FLAG_UNK_40;
    R1 = A_eStruct2035280;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0801E012: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801E014: mov r0, #0x40 */
    r0 = 0x40;
    /* 0801E016: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801E01A | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801E01A);
        SYNC_CHECK(0x801E01A, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x801E01A);
    }
    /* 0801E01A: mov r0, #0x40 */
    r0 = 0x40;
    /* 0801E01C: bl dispatch_801DA48 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x801E020 | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801E020);
        SYNC_CHECK(0x801E020, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801E020);
    }
    /* 0801E020: pop {r4,r6,r7,pc} */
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
/* battle_spawnObjectFromRecord_801E022: 0801E022-0801E03E THUMB, bn6f asm00_2.s:32435
 * Fills a small background rectangle with tile 0 at the position held in bytes 1 and 2
 * of the record, then clears flag bit 0x80 in the flag word of eStruct2035280. */

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum { RECT_BACKGROUND = 3, RECT_TILE = 0, RECT_WIDTH = 6, RECT_HEIGHT = 2, RECT_PRESENT_FLAG = 0x80 };

/* What this function leaves behind for its callers. */
typedef struct {
    u32 cleared_mask;
    u32 flags_struct_address;
    u32 flags_result;
    u32 fill_tile;
} SpawnObjectResult;

static SpawnObjectResult spawn_object_from_record(const Rec_spawn_object_from_record_record *record) {
    /* Rectangle position taken from the record. */
    u32 x = record->unk_01;
    u32 y = record->unk_02;

    fill_background_rect(x, y, RECT_BACKGROUND, RECT_TILE, RECT_WIDTH, RECT_HEIGHT);

    u32 flags_result = clear_flag_bits(RECT_PRESENT_FLAG);

    SpawnObjectResult result = {RECT_PRESENT_FLAG, A_eStruct2035280, flags_result, RECT_TILE};
    return result;
}

/* Thin adapter: the record pointer comes in r5. */
Next battle_spawnObjectFromRecord_801E022(void) {
    SpawnObjectResult result = spawn_object_from_record(G(Rec_spawn_object_from_record_record, R5));
    R0 = result.cleared_mask;
    R1 = result.flags_struct_address;
    R2 = result.flags_result;
    R3 = result.fill_tile;
    RETURN_TO_CALLER();
}

/* ── background_applyFixedTilePatch_801E03E ── */
/* background_applyFixedTilePatch_801E03E: 0801E03E-0801E060 THUMB, bn6f asm00_2.s:32455
 * Copies the fixed 6x2 tile patch from hudFixedTileBlock_801EDFC into background tile block 3,
 * at the position stored in eStruct2035280, then flags the background update. */

enum {
    PATCH_TILE_BLOCK_background_applyFixedTilePatch_801E03E = 3,
    PATCH_WIDTH_TILES = 6,
    PATCH_HEIGHT_TILES = 2,
    PATCH_UPDATE_FLAG = 1 << 7
};

/* Start of eStruct2035280, layout as this function uses it: where the tile patch goes. */
typedef struct {
    u8 unk_00;
    u8 PatchColumn;
    u8 PatchRow;
} TilePatchPosition;

typedef struct {
    u32 flag_bits;       /* bits that were set in the flag word */
    u32 status_flags;    /* flag word after setting them */
    u32 tile_source_end; /* tile id source pointer after the copy */
    u32 kept_first;      /* caller's values, handed back unchanged */
    u32 kept_second;
} TilePatchResult_background_applyFixedTilePatch_801E03E;

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

static TilePatchResult_background_applyFixedTilePatch_801E03E apply_fixed_tile_patch(u32 kept_first, u32 kept_second) {
    const TilePatchPosition *position = (const TilePatchPosition *)&eStruct2035280;
    u32 column = position->PatchColumn;
    u32 row = position->PatchRow;

    CopyTilesResult copy =
        copy_background_tile_block(column, row, PATCH_TILE_BLOCK_background_applyFixedTilePatch_801E03E,
                                   hudFixedTileBlock_801EDFC, PATCH_WIDTH_TILES, PATCH_HEIGHT_TILES);

    u32 status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(PATCH_UPDATE_FLAG);

    TilePatchResult_background_applyFixedTilePatch_801E03E result = {PATCH_UPDATE_FLAG, status_flags, copy.tile_ptr,
                                                                     kept_first, kept_second};
    return result;
}

Next background_applyFixedTilePatch_801E03E(void) {
    TilePatchResult_background_applyFixedTilePatch_801E03E patch = apply_fixed_tile_patch(R4, R5);
    R0 = patch.flag_bits;
    R1 = A_eStruct2035280;
    R2 = patch.status_flags;
    R3 = patch.tile_source_end;
    R4 = patch.kept_first;
    R5 = patch.kept_second;
    RETURN_TO_CALLER();
}

/* ── battle_hudRedrawClearFlag_801E060 ── */
/* battle_hudRedrawClearFlag_801E060 (0x0801E060)
 * Fills a small HUD rectangle on a background with tile 0, then clears
 * battle flag bit 23. */

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum {
    HUD_RECT_X = 0x18,
    HUD_RECT_Y = 0,
    HUD_RECT_BACKGROUND = 3,
    HUD_RECT_TILE = 0,
    HUD_RECT_WIDTH = 6,
    HUD_RECT_HEIGHT = 2,
    HUD_REDRAW_FLAG = 1 << 23 /* battle flag bit 23 */
};

/* Fill the HUD rectangle and clear the flag; returns what clear_flag_bits returns. */
static u32 redraw_hud_and_clear_flag(void) {
    fill_background_rect(HUD_RECT_X, HUD_RECT_Y, HUD_RECT_BACKGROUND, HUD_RECT_TILE, HUD_RECT_WIDTH, HUD_RECT_HEIGHT);
    return clear_flag_bits(HUD_REDRAW_FLAG);
}

Next battle_hudRedrawClearFlag_801E060(void) {
    R2 = redraw_hud_and_clear_flag();
    R0 = HUD_REDRAW_FLAG;
    R1 = A_eStruct2035280;
    R3 = HUD_RECT_TILE;
    RETURN_TO_CALLER();
}

/* ── e_copyHudTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

#define HUD_FLAG_TILES_DRAWN 0x800000u /* bit 23 of the eStruct2035280 flags */

/* Top-left corner of the HUD block in background block 3, and its size in tiles. */
#define HUD_TILE_COLUMN 24
#define HUD_TILE_ROW    0
#define HUD_BG_BLOCK    3
#define HUD_TILE_WIDTH  6
#define HUD_TILE_HEIGHT 2

/* What drawing the HUD block leaves for the caller. */
typedef struct {
    u32 flag_bits;    /* the HUD flag that was set */
    u32 flags_struct; /* address of the structure holding the HUD flags */
    u32 flags;        /* HUD flag word after setting the bit */
    u32 tile_ids_end; /* tile id source pointer after the copy */
} HudTilesResult;

/* Draw the fixed 6x2 HUD tile block at column 24, row 0 of background block 3,
 * then mark it in the HUD flags. */
static HudTilesResult copy_hud_tiles(void) {
    CopyTilesResult copy = copy_background_tile_block(HUD_TILE_COLUMN, HUD_TILE_ROW, HUD_BG_BLOCK,
                                                      hudFixedTileBlock_801EDFC, HUD_TILE_WIDTH, HUD_TILE_HEIGHT);
    u32 flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(HUD_FLAG_TILES_DRAWN);
    return (HudTilesResult){HUD_FLAG_TILES_DRAWN, A_eStruct2035280, flags, copy.tile_ptr};
}

Next e_copyHudTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    HudTilesResult hud = copy_hud_tiles();
    R0 = hud.flag_bits;
    R1 = hud.flags_struct;
    R2 = hud.flags;
    R3 = hud.tile_ids_end;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_eStruct2035280_postEvent_801E0A0 ── */
/* eStruct2035280 where the header struct has only padding; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 EventKind;
    u8 EventArg;
    u8 pad_03[0x21];
    u16 unk_24;
    u8 pad_26[0x22];
    Rec_post_battle_event_linked *Linked;
} BattleEventRecord;

enum {
    BATTLE_EVENT_REQUEST_BIT = 0x80 /* request bit and setup routine mask for a posted event */
};

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_battle_eStruct2035280_postEvent_801E0A0(u32 mask) {
    run_selected_routines(mask);
}

/* Stores the two event parameters into the battle event struct, copies
 * a halfword from the linked block into the struct, then posts the event's
 * request bit and runs its setup routine. */
void post_battle_event(u32 event_kind, u32 event_arg) {
    BattleEventRecord *event = (BattleEventRecord *)&eStruct2035280;

    /* Copy the linked block's halfword into the struct's own field. */
    event->unk_24 = event->Linked->unk_24;

    event->EventKind = event_kind;
    event->EventArg = event_arg;

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(BATTLE_EVENT_REQUEST_BIT);
    call_dispatch_801DA48_battle_eStruct2035280_postEvent_801E0A0(BATTLE_EVENT_REQUEST_BIT);
}

/* battle_eStruct2035280_postEvent_801E0A0(r0 = event kind, r1 = event arg) */
Next battle_eStruct2035280_postEvent_801E0A0(void) {
    post_battle_event(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_syncHudShownHp ── */
/* Battle HUD state at eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x24];
    u16 ShownHP; /* HP value the HUD displays */
    u8 pad_26[0x22];
    BattleObject *TrackedObject; /* battle object whose HP is shown */
} BattleHudHpRecord;

/* Snap the HUD's displayed HP to the tracked battle object's current HP. */
void sync_hud_shown_hp(void) {
    BattleHudHpRecord *hud = (BattleHudHpRecord *)&eStruct2035280;

    hud->ShownHP = hud->TrackedObject->HP;
}

Next battle_syncHudShownHp(void) {
    sync_hud_shown_hp();
    RETURN_TO_CALLER();
}

/* ── setStruct2035280Field26_801E0C8 ── */
/* eStruct2035280 layout as this function uses it: a halfword in a gap of the header struct. */
typedef struct {
    u8 pad_00[0x26];
    u16 unk_26;
} Struct2035280Field26;

/* Store a halfword into eStruct2035280 at +0x26 (word_20352A6). */
void set_struct2035280_field26(u16 value) {
    ((Struct2035280Field26 *)&eStruct2035280)->unk_26 = value;
}

/* setStruct2035280Field26_801E0C8(r0 = value) -> nothing (r5 preserved) */
Next setStruct2035280Field26_801E0C8(void) {
    set_struct2035280_field26((u16)R0);
    RETURN_TO_CALLER();
}

/* ── battle_setByte203529C_801E0D0 ── */
/* eStruct2035280, layout as this function uses it (padding in the shared header). */
typedef struct {
    u8 pad_00[0x1C];
    u8 unk_1C;
} Struct2035280Byte1C;

/* Set the battle byte at unk_1C of eStruct2035280. */
void set_struct2035280_byte_1c(u8 value) {
    ((Struct2035280Byte1C *)&eStruct2035280)->unk_1C = value;
}

Next battle_setByte203529C_801E0D0(void) {
    set_struct2035280_byte_1c((u8)R0);
    RETURN_TO_CALLER();
}

/* ── event_markStepDoneAndPlayFinishEffects_801E0DC ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The two tile rectangles filled when the step finishes, and the done marker. */
enum {
    FINISH_RECT_LEFT_X = 6,
    FINISH_RECT_RIGHT_X = 0x1A,
    FINISH_RECT_Y = 2,
    FINISH_RECT_BACKGROUND = 3,
    FINISH_RECT_TILE = 0,
    FINISH_RECT_WIDTH = 4,
    FINISH_RECT_HEIGHT = 2,
    STEP_DONE_MARK = 0xFF,
    CLEAR_FLAG_EVENT_BIT = 10,
};

/* Bytes in the padding at the start of Struct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x8];
    u8 State;
    u8 pad_09[1];
    u8 Phase;
} FinishStepRecord;

typedef struct {
    u32 clear_mask;   /* event flag bits that were cleared */
    u32 flags_result; /* what the flag-clearing call returned */
    u32 fill_tile;    /* tile used by the last rectangle fill */
} FinishStepResult;

/* Fills one finish rectangle on the background, starting at the given column. */
static void fill_finish_rect(u32 x) {
    fill_background_rect(x, FINISH_RECT_Y, FINISH_RECT_BACKGROUND, FINISH_RECT_TILE, FINISH_RECT_WIDTH,
                         FINISH_RECT_HEIGHT);
}

/* Marks the step as done (state and phase set to the done mark), fills the
 * two finish rectangles, then clears the event flag bit. */
static FinishStepResult mark_step_done_and_play_finish_effects(Struct2035280 *event) {
    FinishStepRecord *step = (FinishStepRecord *)event;
    FinishStepResult result;

    step->State = STEP_DONE_MARK;
    step->Phase = STEP_DONE_MARK;
    fill_finish_rect(FINISH_RECT_LEFT_X);
    fill_finish_rect(FINISH_RECT_RIGHT_X);

    result.clear_mask = 1u << CLEAR_FLAG_EVENT_BIT;
    result.flags_result = clear_flag_bits(result.clear_mask);
    result.fill_tile = FINISH_RECT_TILE;
    return result;
}

/* Entry point. */
Next event_markStepDoneAndPlayFinishEffects_801E0DC(void) {
    FinishStepResult res = mark_step_done_and_play_finish_effects(G(Struct2035280, R5));
    R0 = res.clear_mask;
    R1 = A_eStruct2035280;
    R2 = res.flags_result;
    R3 = res.fill_tile;
    RETURN_TO_CALLER();
}

/* ── battle_loadModeGfx_801E10E ── */
/* Battle mode ID whose GFX is not queued, the transfer size, and the flag bit used below. */
enum {
    BATTLE_MODE_NO_GFX_QUEUE = 6,   /* battle mode ID 6: its GFX is not queued */
    MODE_GFX_TRANSFER_BYTES = 0x20, /* size of the GFX transfer: 32 bytes */
    GFX_PREPARED_FLAG = 0x400       /* flag bit 10: GFX prepared */
};

u32 get_battle_mode(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

typedef struct {
    u32 flag_word;                                            /* flag word after the GFX-prepared bit is set */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer; /* what the GFX queue call left behind */
} LoadModeGfxResult;

/* Queue the 32-byte GFX transfer unless the battle is in the no-GFX mode, then set
 * the GFX-prepared flag bit. If nothing is queued, the incoming leftover value of
 * the queue call passes through unchanged. */
static LoadModeGfxResult load_mode_gfx(u32 queue_leftover) {
    LoadModeGfxResult result = {0, {queue_leftover, 0, 0}};

    if (get_battle_mode() != BATTLE_MODE_NO_GFX_QUEUE) {
        result.transfer = queue_eight_word_transfer(A_dword_86E1C78, A_iGfxTransferBuffer, MODE_GFX_TRANSFER_BYTES);
    }
    result.flag_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(GFX_PREPARED_FLAG);
    return result;
}

/* battle_loadModeGfx_801E10E (0x0801E10E): besides the queued transfer and the flag bit,
 * leaves the bit, the flag struct's address, the updated flag word and the queue's leftover. */
Next battle_loadModeGfx_801E10E(void) {
    LoadModeGfxResult result = load_mode_gfx(R3);
    R0 = GFX_PREPARED_FLAG;
    R1 = A_eStruct2035280;
    R2 = result.flag_word;
    R3 = result.transfer.count_address_or_queue_word;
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
    u32 ReturnValue; /* r0 after the callee */
    u32 FlagWord;    /* r1 after the callee: flag word state (provisional name) */
    u32 Status;      /* r2 after the callee (provisional name) */
} ClearFlagBitsResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline ClearFlagBitsResult call_clear_engine_flag_bits(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (ClearFlagBitsResult){mask, A_eStruct2035280, result};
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
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

/* Bit 9 of the flag word in the battle-state flag structure. */
enum { BATTLE_FLAG_BITS_200 = 1 << 9 };

/* Turn on flag bit group 0x200 in the battle-state flag set.
 * Returns the updated flag word. */
static u32 set_battle_flag_bits_200(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_FLAG_BITS_200);
}

Next battle_setFlagBits200_801E144(void) {
    R2 = set_battle_flag_bits_200();
    R1 = A_eStruct2035280;
    R0 = BATTLE_FLAG_BITS_200;
    RETURN_TO_CALLER();
}

/* ── battle_playBeastOutSequence_801E15C ── */
/* battle_playBeastOutSequence_801E15C: 0801E15C-0801E1A4 THUMB.
 * Takes no arguments; returns to LR. */

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
void run_selected_routines(u32 mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_playBeastOutSequence_801E15C(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_battle_playBeastOutSequence_801E15C(u32 list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList((u32 *)(uintptr_t)list);
}

enum {
    BEAST_OUT_UPDATE_FLAG = 1u << 16,  /* flag cleared, then requested from the screen update handlers */
    BEAST_OUT_SCENE_ROUTINE = 1u << 9, /* battle scene setup routine to run */
    SOUND_BEAST_OUT = 0x9F,            /* sound effect played as a beast comes out */
    SOUND_PARAM_NONE = 0
};

/* Starts the beast-out sequence: clears the update flag and runs its handler, queues
 * the GFX transfers, runs the scene setup routine, then plays the beast-out sound. */
void play_beast_out_sequence(void) {
    flags_clear_bits_eStruct2035280(BEAST_OUT_UPDATE_FLAG);
    call_dispatch_801DACC_battle_playBeastOutSequence_801E15C(BEAST_OUT_UPDATE_FLAG);
    call_QueueGFXTransfersInList_battle_playBeastOutSequence_801E15C(A_off_801E188);
    run_selected_routines(BEAST_OUT_SCENE_ROUTINE);

    /* The original passes on whatever the scene setup left over as the sound
     * parameter; it is not a value of this sequence, so none is given here. */
    play_sound_effect(SOUND_BEAST_OUT, SOUND_PARAM_NONE);
}

/* battle_playBeastOutSequence_801E15C adapter: takes no arguments; returns to LR. */
Next battle_playBeastOutSequence_801E15C(void) {
    play_beast_out_sequence();
    RETURN_TO_CALLER();
}

/* ── battle_redrawCommandMenuWindow_801E1A4 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);
BattleOverResult check_battle_over(void);
void run_selected_routines(u32 mask);

enum {
    MENU_STATE_NARROW = 2,   /* menu state that selects the narrow window */
    NARROW_COLUMN_SHIFT = 6, /* columns trimmed from the window in that state */

    COMMAND_WINDOW_X = 7, /* left column of the full-width area */
    COMMAND_WINDOW_Y = 2,
    COMMAND_WINDOW_BACKGROUND = 3,
    COMMAND_WINDOW_WIDTH = 0x11, /* width of the full-width area */
    COMMAND_WINDOW_HEIGHT = 2,

    COMMAND_WINDOW_CLEARED_FLAG = 0x100,  /* battle flag turned off by the redraw */
    COMMAND_WINDOW_SETUP_ROUTINES = 0x400 /* battle scene setup routines to run afterwards */
};

/* Redraw the area of the battle command menu window. In the narrow menu state
 * the area is 6 tiles narrower and starts 3 tiles further right.
 * The four out-parameters receive what the function leaves behind: the battle-over
 * check's results and the value from clearing the flag. They are stored before the
 * setup routines run, so that anything those routines leave there stays. */
static void redraw_command_menu_window(const Rec_redraw_command_menu_window_menu *menu, u32 *battle_running,
                                       u32 *last_tested_byte, u32 *flag_clear_value, u32 *battle_state_address) {
    u32 trim = (menu->unk_0C == MENU_STATE_NARROW) ? NARROW_COLUMN_SHIFT : 0;

    fill_background_rect(COMMAND_WINDOW_X + (trim >> 1), COMMAND_WINDOW_Y, COMMAND_WINDOW_BACKGROUND, 0,
                         COMMAND_WINDOW_WIDTH - trim, COMMAND_WINDOW_HEIGHT);
    u32 cleared = clear_flag_bits(COMMAND_WINDOW_CLEARED_FLAG);
    BattleOverResult check = check_battle_over();

    *battle_running = check.result;
    *last_tested_byte = check.lastByte;
    *flag_clear_value = cleared;
    *battle_state_address = (uintptr_t)check.battleState;

    /* Only the full-width window needs the extra update, and only mid-battle */
    if (check.result != 1 && trim == 0) {
        *battle_running = COMMAND_WINDOW_SETUP_ROUTINES;
        run_selected_routines(COMMAND_WINDOW_SETUP_ROUTINES);
    }
}

/* battle_redrawCommandMenuWindow_801E1A4(r5 = menu struct); r4 and r5 are preserved */
Next battle_redrawCommandMenuWindow_801E1A4(void) {
    u32 saved_r4 = R4;
    u32 menu = R5;
    redraw_command_menu_window(G(Rec_redraw_command_menu_window_menu, menu), &R0, &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── drawWindowBackdrop_801E1E4 ── */
/* drawWindowBackdrop_801E1E4: redraw the two-row backdrop strip of an on-screen window object.
 * The layout byte of the object selects a narrow or a full-width strip; only the full-width one
 * first requests a battle screen update. Afterwards a status flag marks the backdrop as drawn. */

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    BACKDROP_LAYOUT_NARROW = 2,
    BACKDROP_FULL_UPDATE_REQUEST = 1 << 10, /* update handler bit requested by the full-width layout */
    BACKDROP_DRAWN_FLAG = 1 << 8,
    BACKDROP_LEFT_COLUMN = 7,
    BACKDROP_TOP_ROW = 2,
    BACKDROP_TILE_BLOCK = 3,       /* which 32x32 background tile block */
    BACKDROP_FULL_WIDTH = 17,      /* in tiles */
    BACKDROP_NARROW_TILES_CUT = 9, /* tiles the narrow strip drops from the full one */
    BACKDROP_HEIGHT = 2            /* in tiles */
};

typedef struct {
    u32 drawn_flag;   /* the flag bit that was set */
    u32 status_flags; /* the flag word after setting it */
    u32 tile_ids_end; /* tile id source pointer after the copy */
} WindowBackdropResult;

/* Draw the backdrop strip for the window object. The narrow strip is centred within the
 * full-width one and uses its own tile table. */
static WindowBackdropResult draw_window_backdrop(const Rec_draw_window_backdrop_self *window) {
    u16 *tile_ids;
    u32 tiles_cut = BACKDROP_NARROW_TILES_CUT;

    if (window->unk_0C != BACKDROP_LAYOUT_NARROW) {
        tiles_cut = 0;
        /* the layout compare cannot overflow on a byte, so overflow is clear here */
        run_update_handlers_dispatch_801DACC(BACKDROP_FULL_UPDATE_REQUEST, false);
        tile_ids = windowBackdropFullTileIds_801EE14;
    } else {
        tile_ids = windowBackdropNarrowTileIds_801EE58;
    }

    /* half of the cut tiles come off the left side */
    CopyTilesResult copy =
        copy_background_tile_block(BACKDROP_LEFT_COLUMN + (tiles_cut >> 1), BACKDROP_TOP_ROW, BACKDROP_TILE_BLOCK,
                                   tile_ids, BACKDROP_FULL_WIDTH - tiles_cut, BACKDROP_HEIGHT);

    WindowBackdropResult result;
    result.drawn_flag = BACKDROP_DRAWN_FLAG;
    result.status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(BACKDROP_DRAWN_FLAG);
    result.tile_ids_end = copy.tile_ptr;
    return result;
}

/* drawWindowBackdrop_801E1E4(r5 = window object) -> r0-r3 as the last callees leave them;
 * r4-r7 are returned unchanged. */
Next drawWindowBackdrop_801E1E4(void) {
    u32 saved_r4 = R4;
    WindowBackdropResult result = draw_window_backdrop(G(Rec_draw_window_backdrop_self, R5));
    R0 = result.drawn_flag;
    R1 = A_eStruct2035280;
    R2 = result.status_flags;
    R3 = result.tile_ids_end;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_DrawMessageMode_801E228 ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC(u32 flags) {
    run_update_handlers_dispatch_801DACC(flags, false);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48(u32 bits) {
    run_selected_routines(bits);
}

enum {
    MESSAGE_ENTRY_REPLACED = 2,      /* message the caller may ask for ... */
    MESSAGE_ENTRY_SUBSTITUTE = 0x13, /* ... drawn as this entry instead */
    MESSAGE_WINDOW_REQUEST = 1 << 8, /* update/setup bit of the message window */
    MESSAGE_DISPLAY_FRAMES = 60,
    MESSAGE_TEXT_VRAM = 0x6009560, /* tile memory that receives the text */
    MESSAGE_TEXT_WIDTH = 17,
    MESSAGE_TEXT_LINES = 1,
    MESSAGE_PALETTE_OFFSET = 0
};

/* layout of eStruct2035280 as this function uses it */
typedef struct {
    u8 pad_00[0xB];
    u8 MessageTimer;
    u8 unk_0C;
    u8 pad_0D[0x33];
    u32 RequestBits;
} MessageWindowState;

/* Draw one entry of the battle message script into the message window.
 * The preserved values are only kept by the adapter; they are not used here. */
u32 sub_801E228_logic(u32 mode, u32 preserved_a, u32 preserved_b, u32 preserved_c, u32 preserved_d) {
    MessageWindowState *window = (MessageWindowState *)&eStruct2035280;

    if (mode == MESSAGE_ENTRY_REPLACED) {
        mode = MESSAGE_ENTRY_SUBSTITUTE;
    }

    /* a message window is already requested: run its update handler first */
    if (window->RequestBits & MESSAGE_WINDOW_REQUEST) {
        call_dispatch_801DACC(MESSAGE_WINDOW_REQUEST);
    }

    window->MessageTimer = MESSAGE_DISPLAY_FRAMES;
    window->unk_0C = 0;

    /* the text script is a ROM label with no typed declaration, so its address is converted here */
    render_text_entry(TextScript86F0374, mode, A_byte_203C4E0, MESSAGE_TEXT_VRAM, MESSAGE_TEXT_WIDTH,
                      MESSAGE_TEXT_LINES, A_dword_86B7AE0, MESSAGE_PALETTE_OFFSET);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(MESSAGE_WINDOW_REQUEST);
    call_dispatch_801DA48(MESSAGE_WINDOW_REQUEST);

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
/* layout as this function uses it: the window panel bytes and request word of eStruct2035280 */
typedef struct {
    u8 pad_00[0x0B];
    u8 PanelTimer;
    u8 PanelVisible;
    u8 pad_0D[0x33];
    u32 RequestBits;
} WindowPanelRecord;

enum {
    PANEL_REQUEST = 1 << 8, /* request/handler bit of the window panel */
    PANEL_TIMER_FRAMES = 0x3C,
    PANEL_TEXT_ENTRY = 0xE,      /* entry of TextScript86F0374 shown in the panel */
    PANEL_TEXT_VRAM = 0x6009560, /* tile destination of the panel text */
    PANEL_TEXT_WIDTH = 0x11,
    PANEL_TEXT_LINES = 1,
    PANEL_TEXT_PALETTE_OFFSET = 0
};

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

/* Window panel update: handle a pending panel request, restart the panel timer,
 * draw the panel text into VRAM and run the panel's setup routine.
 * Returns 0 if a request is pending but the panel was already dismissed,
 * else the panel request mask. */
u32 handle_window_panel(void) {
    WindowPanelRecord *panel = (WindowPanelRecord *)&eStruct2035280;

    if (panel->RequestBits & PANEL_REQUEST) {
        if (panel->PanelVisible == 0) {
            return 0;
        }
        run_update_handlers_dispatch_801DACC(PANEL_REQUEST, false);
    }

    panel->PanelTimer = PANEL_TIMER_FRAMES;
    panel->PanelVisible = 1;

    render_text_entry(TextScript86F0374, PANEL_TEXT_ENTRY, A_byte_203C4E0, PANEL_TEXT_VRAM, PANEL_TEXT_WIDTH,
                      PANEL_TEXT_LINES, A_dword_86B7AE0, PANEL_TEXT_PALETTE_OFFSET);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(PANEL_REQUEST);
    run_selected_routines(PANEL_REQUEST);

    return PANEL_REQUEST;
}

/* window_updatePanelTimerAndText_801E270() – window panel update, called from the main loop.
 * Preserves r4-r7 (the original push/pop). */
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

/* ── battle_showTextWithValue_801E2BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_sub_801E2BA(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_sub_801E2BA(u32 mask) {
    run_selected_routines(mask);
}

enum {
    REQUEST_TIMED_MESSAGE = 1 << 8,
    TIMED_MESSAGE_FRAMES = 60,
    MESSAGE_TYPE_VALUE = 2, /* a type 0 message cannot be interrupted */
    TEXT_ENTRY_NONZERO_VALUE = 0xF,
    TEXT_ENTRY_ZERO_VALUE = 0x10,
    MESSAGE_TILES_VRAM = 0x06009560,
    MESSAGE_WIDTH = 10
};

/* The message fields of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xB];
    u8 MessageTimer;
    u8 MessageType;
    u8 pad_0D[0x33];
    u32 RequestFlags;
} BattleMessageState;

/* Show a timed battle message about a value, unless a type 0 message is already requested. */
void show_timed_message(u16 *text_archive, u32 value) {
    BattleMessageState *state = (BattleMessageState *)&eStruct2035280;

    if (state->RequestFlags & REQUEST_TIMED_MESSAGE) {
        if (state->MessageType == 0) {
            return;
        }
        call_dispatch_801DACC_sub_801E2BA(REQUEST_TIMED_MESSAGE);
    }

    state->MessageTimer = TIMED_MESSAGE_FRAMES;
    state->MessageType = MESSAGE_TYPE_VALUE;

    S200A220 *messageData = eToolkit.Unk200a220_Ptr;
    messageData->Unk_08 = value;

    u32 entry = value != 0 ? TEXT_ENTRY_NONZERO_VALUE : TEXT_ENTRY_ZERO_VALUE;
    render_text_entry(text_archive, entry, A_byte_203C4E0, MESSAGE_TILES_VRAM, MESSAGE_WIDTH, 1, A_dword_86B7AE0, 0);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(REQUEST_TIMED_MESSAGE);
    call_dispatch_801DA48_sub_801E2BA(REQUEST_TIMED_MESSAGE);
}

Next battle_showTextWithValue_801E2BA(void) {
    u32 value = R0, saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    show_timed_message(G(u16, A_TextScript86F0374), value);
    R0 = value;
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_bgTileCallThenClearFlag800_801E35A ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);

enum {
    HUD_RECT_X_sub_801E35A = 11,
    HUD_RECT_Y_sub_801E35A = 0,
    HUD_RECT_BACKGROUND_sub_801E35A = 3,
    HUD_RECT_BLANK_TILE = 0,
    HUD_RECT_WIDTH_sub_801E35A = 8,
    HUD_RECT_HEIGHT_sub_801E35A = 2,
    HUD_RECT_SHOWN_FLAG = 1 << 11
};

/* Blank the 8x2 tile rectangle at column 11, row 0 of background 3, then clear
 * its flag in the eStruct2035280 flags word. */
static FlagsClearResult erase_hud_rect(void) {
    fill_background_rect(HUD_RECT_X_sub_801E35A, HUD_RECT_Y_sub_801E35A, HUD_RECT_BACKGROUND_sub_801E35A,
                         HUD_RECT_BLANK_TILE, HUD_RECT_WIDTH_sub_801E35A, HUD_RECT_HEIGHT_sub_801E35A);
    return flags_clear_bits_eStruct2035280(HUD_RECT_SHOWN_FLAG);
}

Next battle_bgTileCallThenClearFlag800_801E35A(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    FlagsClearResult cleared = erase_hud_rect();
    R0 = HUD_RECT_SHOWN_FLAG;
    R1 = cleared.struct_addr;
    R2 = cleared.new_flags;
    R3 = HUD_RECT_BLANK_TILE;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_drawBgTilesSetDrawnFlag ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    PATCH_COLUMN = 11,
    PATCH_ROW = 0,
    PATCH_TILE_BLOCK = 3,
    PATCH_WIDTH = 8,
    PATCH_HEIGHT = 2,
    PATCH_DRAWN_BIT = 11
};

typedef struct {
    u32 drawn_flag;   /* bit that marks the patch as drawn */
    u32 status_word;  /* flag word after the bit was set */
    u32 tile_ids_end; /* tile source pointer after the copy */
    u32 held_first;   /* caller's first value, handed back unchanged */
    u32 held_second;  /* caller's second value, handed back unchanged */
} DrawPatchResult;

/* Draw the 8x2 overworld tilemap patch and mark it as drawn. */
static DrawPatchResult draw_bg_tiles_and_set_drawn_flag(u32 held_first, u32 held_second) {
    DrawPatchResult result;
    CopyTilesResult copy = copy_background_tile_block(PATCH_COLUMN, PATCH_ROW, PATCH_TILE_BLOCK,
                                                      owBgTilemapPatchA_801EE78, PATCH_WIDTH, PATCH_HEIGHT);

    result.drawn_flag = 1u << PATCH_DRAWN_BIT;
    result.status_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.drawn_flag);
    result.tile_ids_end = copy.tile_ptr;
    result.held_first = held_first;
    result.held_second = held_second;
    return result;
}

Next ow_drawBgTilesSetDrawnFlag(void) {
    DrawPatchResult result = draw_bg_tiles_and_set_drawn_flag(R4, R5);
    R0 = result.drawn_flag;
    R1 = A_eStruct2035280;
    R2 = result.status_word;
    R3 = result.tile_ids_end;
    R4 = result.held_first;
    R5 = result.held_second;
    RETURN_TO_CALLER();
}

/* ── req_sendTextScriptGfx800 ── */
void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_req_sendTextScriptGfx800(u32 mask) {
    run_selected_routines(mask);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

enum {
    FIRST_TEXT_ENTRY = 3,        /* entry of the script that text index 0 selects */
    TEXT_VRAM_DEST = 0x06009560, /* VRAM tiles that receive the rendered text */
    TEXT_WIDTH = 8,
    TEXT_LINES = 1,
    TEXT_PALETTE_OFFSET = 0,
    TEXT_GFX_REQUEST_BIT = 0x800,
};

/* Render the selected text into VRAM, then request and run its graphics update. */
void send_text_script_gfx(u16 *textBase, u32 textIndex) {
    render_text_entry(textBase, textIndex + FIRST_TEXT_ENTRY, A_byte_203C4E0, TEXT_VRAM_DEST, TEXT_WIDTH, TEXT_LINES,
                      A_dword_86B7AE0, TEXT_PALETTE_OFFSET);
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(TEXT_GFX_REQUEST_BIT);
    call_dispatch_801DA48_req_sendTextScriptGfx800(TEXT_GFX_REQUEST_BIT);
}

Next req_sendTextScriptGfx800(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    send_text_script_gfx(G(u16, A_TextScript86F0374), R0);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_bgTileCallThenClearFlag100000_801E3C4 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum {
    REGION_X = 11,
    REGION_Y = 16,
    REGION_BACKGROUND = 3,
    REGION_TILE = 0,
    REGION_WIDTH = 8,
    REGION_HEIGHT = 2,
    REGION_SHOWN_FLAG = 0x100000, /* bit cleared along with the region */
};

/* The values the region clear leaves for its caller. */
typedef struct {
    u32 cleared_mask;
    u32 flag_result;
    u32 fill_tile;
} ClearRegionResult;

/* Fill the small battle background rectangle with tile 0 and clear its flag bit. */
static ClearRegionResult clear_battle_display_region(void) {
    fill_background_rect(REGION_X, REGION_Y, REGION_BACKGROUND, REGION_TILE, REGION_WIDTH, REGION_HEIGHT);
    u32 flag_result = clear_flag_bits(REGION_SHOWN_FLAG);
    return (ClearRegionResult){REGION_SHOWN_FLAG, flag_result, REGION_TILE};
}

Next battle_bgTileCallThenClearFlag100000_801E3C4(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    ClearRegionResult result = clear_battle_display_region();
    R0 = result.cleared_mask;
    R1 = A_eStruct2035280;
    R2 = result.flag_result;
    R3 = result.fill_tile;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_drawBackgroundTilePatch ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    PATCH_COLUMN_ow_drawBackgroundTilePatch = 11,
    PATCH_ROW_ow_drawBackgroundTilePatch = 16,
    PATCH_TILE_BLOCK_ow_drawBackgroundTilePatch = 3,
    PATCH_WIDTH_ow_drawBackgroundTilePatch = 8,
    PATCH_HEIGHT_ow_drawBackgroundTilePatch = 2,
    PATCH_STATUS_BIT = 0x100000 /* set in the status word once the patch is drawn */
};

typedef struct {
    u32 status_bit;   /* bit that was set in the status word */
    u32 status_flags; /* status word after setting the bit */
    u32 tile_ptr;     /* tile id source pointer after the copy */
} TilePatchResult_ow_drawBackgroundTilePatch;

/* Draw the 8x2 overworld tile patch and mark the background for refresh. */
static TilePatchResult_ow_drawBackgroundTilePatch draw_background_tile_patch(void) {
    CopyTilesResult copy =
        copy_background_tile_block(PATCH_COLUMN_ow_drawBackgroundTilePatch, PATCH_ROW_ow_drawBackgroundTilePatch,
                                   PATCH_TILE_BLOCK_ow_drawBackgroundTilePatch, owBgTilemapPatchB_801EF10,
                                   PATCH_WIDTH_ow_drawBackgroundTilePatch, PATCH_HEIGHT_ow_drawBackgroundTilePatch);
    u32 status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(PATCH_STATUS_BIT);
    return (TilePatchResult_ow_drawBackgroundTilePatch){PATCH_STATUS_BIT, status_flags, copy.tile_ptr};
}

Next ow_drawBackgroundTilePatch(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    TilePatchResult_ow_drawBackgroundTilePatch patch = draw_background_tile_patch();
    R0 = patch.status_bit;
    R1 = A_eStruct2035280;
    R2 = patch.status_flags;
    R3 = patch.tile_ptr;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_hudDrawTextScript ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

/* layout as this function uses it: a halfword of eStruct2035280 that the header leaves as padding */
typedef struct {
    u8 pad_00[0x32];
    u16 unk_32;
} HudTextRecord;

enum {
    HUD_TEXT_UNK_32_START = 0x32,   /* stored in the record before the text is drawn */
    HUD_TEXT_SCRIPT_ENTRY = 0x12,   /* entry of TextScript86F0374 shown on the battle HUD */
    HUD_TEXT_VRAM_DEST = 0x60098E0, /* HUD text tile area in VRAM */
    HUD_TEXT_WIDTH = 10,
    HUD_TEXT_LINES = 1,
    HUD_TEXT_PALETTE_OFFSET = 0,
    HUD_TEXT_REQUEST_BIT = 1 << 20 /* HUD redraw request */
};

/* Draw the fixed battle HUD text, then request and run the HUD redraw.
 * Returns the request word as it is after the redraw bit is set. */
u32 draw_hud_text_script(u16 *text_script) {
    SetRequestBitsResult request;

    ((HudTextRecord *)&eStruct2035280)->unk_32 = HUD_TEXT_UNK_32_START;

    render_text_entry(text_script, HUD_TEXT_SCRIPT_ENTRY, A_byte_203C4E0, HUD_TEXT_VRAM_DEST, HUD_TEXT_WIDTH,
                      HUD_TEXT_LINES, A_dword_86B7AE0, HUD_TEXT_PALETTE_OFFSET);

    request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(HUD_TEXT_REQUEST_BIT);
    run_selected_routines(HUD_TEXT_REQUEST_BIT);
    return request.bits;
}

Next battle_hudDrawTextScript(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R2 = draw_hud_text_script(G(u16, A_TextScript86F0374));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_call3005EBAAndClearFlag1000_801E44C ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The background rectangle that is filled, and the flag that is cleared afterwards. */
enum {
    BLOCK_X = 0x13,
    BLOCK_Y = 4,
    BLOCK_BACKGROUND = 3,
    BLOCK_TILE = 0,
    BLOCK_WIDTH = 0xB,
    BLOCK_HEIGHT = 2,
    /* Bit cleared in the flag word handled by clear_flag_bits. */
    SUB_801E44C_FLAG = 1 << 12
};

/* Fill the fixed background rectangle, then clear the flag.
 * Returns what clear_flag_bits returns. */
static u32 refresh_block_and_clear_flag(void) {
    fill_background_rect(BLOCK_X, BLOCK_Y, BLOCK_BACKGROUND, BLOCK_TILE, BLOCK_WIDTH, BLOCK_HEIGHT);
    return clear_flag_bits(SUB_801E44C_FLAG);
}

/* battle_call3005EBAAndClearFlag1000_801E44C() */
Next battle_call3005EBAAndClearFlag1000_801E44C(void) {
    /* The caller's r4 and r5 must survive the calls. */
    u32 saved_r4 = R4, saved_r5 = R5;
    R2 = refresh_block_and_clear_flag();
    R0 = SUB_801E44C_FLAG;
    R1 = A_eStruct2035280;
    R3 = BLOCK_TILE;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setFlag1000_801E468 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

/* flagSetBits_eStruct2035280_801BEB8 takes a bit mask; this is bit 12. */
#define STRUCT2035280_FLAG_BIT12 (1u << 12)

/* Set flag bit 12 in eStruct2035280 and return the updated flag word. */
static u32 set_struct2035280_flag_bit12(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STRUCT2035280_FLAG_BIT12);
}

/* battle_setFlag1000_801E468() -> r0 = the mask, r1 = eStruct2035280, r2 = the updated flag word */
Next battle_setFlag1000_801E468(void) {
    R2 = set_struct2035280_flag_bit12();
    R0 = STRUCT2035280_FLAG_BIT12;
    R1 = A_eStruct2035280;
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

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_battle_setHudVariant(u32 mask) {
    run_selected_routines(mask);
}

/* battle_setHudVariant (0801E474): select a HUD variant.
 * Stores the variant index, queues that variant's GFX transfer list,
 * marks the HUD dirty, then requests and dispatches the update. */

#define HUD_STATE_DIRTY  0x3F      /* HUD state byte: redraw needed */
#define HUD_REQUEST_BITS (1 << 12) /* scene setup routine to request and run */

/* Start of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 pad_01[0x0A];
    u8 HudVariant;
} HudStateHeader;

void set_hud_variant(u32 variant) {
    HudStateHeader *hud = (HudStateHeader *)&eStruct2035280;
    u32 gfx_list;

    hud->HudVariant = variant;

    /* Each variant indexes a 4-byte pointer in the table of GFX transfer lists. */
    gfx_list = off_801E4A0[variant];
    call_QueueGFXTransfersInList_battle_setHudVariant(gfx_list);

    hud->State = HUD_STATE_DIRTY;

    call_eStruct2035280_SetRequestBits_801BECC_battle_setHudVariant(HUD_REQUEST_BITS);
    call_dispatch_801DA48_battle_setHudVariant(HUD_REQUEST_BITS);
}

/* battle_setHudVariant(r0 = variant) */
Next battle_setHudVariant(void) {
    set_hud_variant(R0);
    RETURN_TO_CALLER();
}

/* ── sub_801E4B0 ── */
/* Erases the right-aligned labels listed in the owner's four halfword slots
 * (0xFF ends the list, values above 8 count as 8): each label's rectangle is
 * blanked on two backgrounds, then the flag that marks the labels as shown is
 * cleared. */

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum {
    LABEL_SLOTS_OFFSET = 0x28, /* position of the slot list in the owner */
    LABEL_SLOT_COUNT = 4,
    LABEL_SLOT_END = 0xFF, /* first unused slot */
    LABEL_MAX_VALUE = 8,
    LABEL_RIGHT_COLUMN = 0x1D,    /* every label ends at this tile column */
    LABEL_HEIGHT_sub_801E4B0 = 2, /* tiles; labels are stacked from row 0 */
    LABEL_FIRST_BACKGROUND = 0,
    LABEL_SECOND_BACKGROUND = 3,
    BLANK_TILE = 0,
    SLOT_LABELS_SHOWN_FLAG = 1 << 13
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[LABEL_SLOTS_OFFSET];
    u16 LabelValues[LABEL_SLOT_COUNT];
} CustomSlotLabels;

typedef struct {
    u32 cleared_mask;
    u32 flag_result;
    u32 last_tile;
} EraseLabelsResult;

/* last_tile is returned unchanged when no label is listed. */
static EraseLabelsResult erase_slot_labels(const Struct2035280 *owner, u32 last_tile) {
    const CustomSlotLabels *labels = (const CustomSlotLabels *)owner;

    for (u32 slot = 0; slot < LABEL_SLOT_COUNT; slot++) {
        u32 value = labels->LabelValues[slot];
        if (value == LABEL_SLOT_END) {
            break;
        }
        if (value > LABEL_MAX_VALUE) {
            value = LABEL_MAX_VALUE;
        }

        u32 column = LABEL_RIGHT_COLUMN - value;
        u32 row = slot * LABEL_HEIGHT_sub_801E4B0;
        u32 width = value + 1;

        last_tile = BLANK_TILE;
        fill_background_rect(column, row, LABEL_FIRST_BACKGROUND, last_tile, width, LABEL_HEIGHT_sub_801E4B0);
        fill_background_rect(column, row, LABEL_SECOND_BACKGROUND, last_tile, width, LABEL_HEIGHT_sub_801E4B0);
    }

    EraseLabelsResult result;
    result.cleared_mask = SLOT_LABELS_SHOWN_FLAG;
    result.flag_result = clear_flag_bits(result.cleared_mask);
    result.last_tile = last_tile;
    return result;
}

/* sub_801E4B0(r5 = owner of the label slots) -> r0 = cleared mask, r1 = flag struct,
 * r2 = flag helper's result, r3 = tile of the last fill (else unchanged) */
Next sub_801E4B0(void) {
    EraseLabelsResult result = erase_slot_labels(G(Struct2035280, R5), R3);
    R0 = result.cleared_mask;
    R1 = A_eStruct2035280;
    R2 = result.flag_result;
    R3 = result.last_tile;
    RETURN_TO_CALLER();
}

/* ── submenuDrawHpGauges ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5, r6, r7;
} call_CopyBackgroundTiles_result_submenuDrawHpGauges;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_submenuDrawHpGauges call_CopyBackgroundTiles_submenuDrawHpGauges(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_submenuDrawHpGauges){R3, R5, R6, R7};
}

typedef struct {
    u32 r1, r2;
    bool z, n;
} call_flagSetBits_eStruct2035280_801BEB8_result_submenuDrawHpGauges;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result_submenuDrawHpGauges
call_flagSetBits_eStruct2035280_801BEB8_submenuDrawHpGauges(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result_submenuDrawHpGauges){R1, R2, ZERO_FLAG(), NEGATIVE_FLAG()};
}

#define HP_GAUGE_SLOTS_OFFSET 0x28 /* u16 gauge lengths in the submenu struct */
#define HP_GAUGE_SLOTS        4
#define HP_GAUGE_LIST_END     0xFF
#define HP_GAUGE_MAX_LENGTH   8

#define HP_GAUGE_CAP_TOP     0xD1D6
#define HP_GAUGE_CAP_BOTTOM  0xD1D7
#define HP_GAUGE_BODY_TOP    0xD1D8
#define HP_GAUGE_BODY_BOTTOM 0xD1D9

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

    SP -= 20 + 0x28; /* saved registers + tile buffer */
    u32 tiles = SP;

    for (u32 slot = 0; slot < HP_GAUGE_SLOTS; slot++) {
        Rec_draw_hp_gauges_entry *entry = G(Rec_draw_hp_gauges_entry, submenu + HP_GAUGE_SLOTS_OFFSET + slot * 2);
        u32 length = LD16((u32)(uintptr_t)entry);

        if (length == HP_GAUGE_LIST_END) {
            break;
        }
        if (length == 0) {
            continue;
        }

        build_hp_gauge_tiles(tiles, length);

        /* the on-screen width is taken from the low byte of the entry */
        u32 shown = LD8((u32)(uintptr_t)entry);
        if (shown > HP_GAUGE_MAX_LENGTH) {
            shown = HP_GAUGE_MAX_LENGTH;
        }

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
    R4 = 9; /* name box is nine tiles wide */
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
static void dispatch_name_gfx_update(u32 event, u32 stride, u32 text_dst_end, u32 gfx_dst_end, u32 slot_ptr_end,
                                     u32 font_gfx, u32 last_written, u32 entry_r4, u32 entry_r5, u32 entry_r7) {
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
        last_written = render_virus_name_text(name.text_script, name.name_variant, text_dst, gfx_dst, A_dword_86B7AE0);
        /* Remember the drawn name's id in the slot it was read from. */
        ST16(slot_ptr, last_written);
        slot_ptr += 2;
        text_dst += 0x240;
        gfx_dst += 0x240;
    } while (--remaining != 0);

    /* 0x2000 (bit 13) tells the dispatcher to upload the freshly rendered name tiles. */
    dispatch_name_gfx_update(0x2000, 0x240, text_dst, gfx_dst, slot_ptr, A_dword_86B7AE0, last_written, entry_r4,
                             entry_r5, entry_r7);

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
    return (ClearBitsResult){mask, A_eStruct2035280, result};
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
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

/* Flag bit 14 (0x4000) of the flag word in eStruct2035280. */
#define FLAG_BIT_14 0x4000

/* Sets FLAG_BIT_14 in the flag word of eStruct2035280 and returns the updated word. */
static u32 set_flag_bit_14(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(FLAG_BIT_14);
}

/* flags_setBit14Thunk_801E5EC: sets flag bit 14, then returns to the caller.
 * Callers also find the bit that was set, the address of eStruct2035280 and the updated flag word. */
Next flags_setBit14Thunk_801E5EC(void) {
    R2 = set_flag_bit_14();
    R0 = FLAG_BIT_14;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneStart_801E5F8 ── */
/* ------------------------------------------------------------------ *
 * Battle scene start-up (battle_initSceneStart_801E5F8)
 *
 * Resets the per-battle work area at eStruct2035280 and hands control
 * to the scene dispatcher: the navi-status fields are cleared, the
 * "special rule" flag is decided from the battle effects, the battle
 * mode and a helper check, and then request bit 0x4000 is raised and
 * dispatched.
 * ------------------------------------------------------------------ */

#define SCENE_REQUEST_BIT       (1u << 14) /* 0x4000: (re)start the battle scene */
#define EFFECTS_NO_SPECIAL_RULE 0x200000   /* effects bit that forces the plain path */

enum {
    FIRST_PLAIN_BATTLE_MODE = 1, /* battle modes in this range take the plain path */
    LAST_PLAIN_BATTLE_MODE = 5,
    OTHER_PLAIN_BATTLE_MODE = 8, /* and so does this one */
    SCENE_BYTE_NONE = 0xFF,      /* reset value of the work area's "nothing yet" bytes */
    SCENE_UNK_38_START = 0x78    /* reset value of the halfword at 0x38 */
};

/* Start of the eStruct2035280 work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x12];
    u8 unk_12;
    u8 unk_13;
    u8 pad_14[1];
    u8 unk_15;
    u8 pad_16[0x08];
    u8 SpecialRule;
    u8 pad_1F[0x19];
    u16 unk_38;
} BattleSceneWork;

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_read_battle_effects(void) {
    return get_battle_effects_GetBattleEffects();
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

void run_selected_routines(u32 mask);

/* Battle modes 1-5 and 8 (the multiplayer / special battle modes) skip the
 * extra rule check and always take the plain path. */
static u32 mode_forces_plain_path(u32 mode) {
    return (mode >= FIRST_PLAIN_BATTLE_MODE && mode <= LAST_PLAIN_BATTLE_MODE) || mode == OTHER_PLAIN_BATTLE_MODE;
}

/* Reset the battle state block and start the battle scene. */
void init_battle_scene_battle_initSceneStart_801E5F8(void) {
    BattleSceneWork *work = (BattleSceneWork *)&eStruct2035280;

    work->unk_12 = 0;
    work->unk_13 = SCENE_BYTE_NONE;
    eStruct2035280.NaviStatusGfxIdx = SCENE_BYTE_NONE;
    work->unk_15 = SCENE_BYTE_NONE;
    work->unk_38 = SCENE_UNK_38_START;

    /* The special rule is on only when none of the "plain battle" conditions
     * hold: the effects bit being set, a special battle mode, or the
     * eventFlag1720IsSet_813BF1C check answering zero each force it off.  The
     * checks must run in this order and stop as soon as one succeeds (they
     * have side effects), so each is nested instead of merged into one
     * condition. */
    u32 special_rule = 0;
    if ((call_read_battle_effects() & EFFECTS_NO_SPECIAL_RULE) == 0) {
        u32 mode = call_read_battle_mode();
        if (!mode_forces_plain_path(mode)) {
            if (!call_sub_813BF1C_result_zero()) {
                special_rule = 1;
            }
        }
    }
    work->SpecialRule = special_rule;

    call_set_request_bits(SCENE_REQUEST_BIT);
    run_selected_routines(SCENE_REQUEST_BIT);
}

/* battle_initSceneStart_801E5F8(): takes no arguments and computes no result;
 * what the scene dispatcher leaves behind is passed on as it is. */
Next battle_initSceneStart_801E5F8(void) {
    u32 kept_r4 = R4;
    init_battle_scene_battle_initSceneStart_801E5F8();
    R4 = kept_r4;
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
typedef struct {
    u32 r0, r3, r4, r5, r6;
} call_callPossiblyGetBattleEmotion_8015B54_result;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){R0, R3, R4, R5, R6};
}

/* Emotion bonus on the slot's base value (battle_getEmotionAdjustedBaseValue_801E660). Slots 0x0B and
 * 0x0C add 1 when the emotion table entry is 3. Slots 1..10 add 5 when the entry is 2. Other slots add
 * nothing. The bonus depends on the alliance's current emotion, read from the object at +0x48. */

u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object) {
    /* Base value for this slot, taken from the lookup table. */
    u32 value = byte_801E700[slot];

    /* Look up the alliance from the object and query its emotion state. */
    u32 alliance = object->unk_48->unk_16;
    call_callPossiblyGetBattleEmotion_8015B54_result emotion = call_callPossiblyGetBattleEmotion_8015B54(alliance);

    if (slot == 0x0B || slot == 0x0C) {
        if (byte_801E6F4[emotion.r0] == 3) {
            value += 1;
        }
    } else if (slot >= 1 && slot <= 10) {
        if (byte_801E6F4[emotion.r0] == 2) {
            value += 5;
        }
    }

    /* The original's pop restores r6 on exit, so the caller's r6 is left unchanged here. r3 and r5 are
     * left by the wrapper call. */
    return value;
}

Next battle_getEmotionAdjustedBaseValue_801E660(void) {
    u32 out = emotion_bonus(R0, G(Rec_emotion_bonus_object, R5));
    R0 = out;
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveEmotionPaletteAltEntry ── */
call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);

/* The record the emotion palette is resolved for; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x48];
    BattleObject *Object;
} EmotionPaletteRecord;

/* Look up the emotion priority of the player on the battle object's side. */
static call_sub_8015BA8_result request_player_emotion_priority(const EmotionPaletteRecord *record) {
    return sub_8015B5C_forward(record->Object->Alliance);
}

/* register form: alternate entry that falls into the shared palette resolver
 * loc_801E6B2, which pops this entry's saved r4, r6 and return address from the
 * guest stack and returns to this function's caller. The adapter builds that frame
 * and leaves the priority lookup's results where the resolver reads them. */
Next battleObject_resolveEmotionPaletteAltEntry(void) {
    ST32(SP - 4, LR);
    ST32(SP - 8, R6);
    ST32(SP -= 12, R4);
    call_sub_8015BA8_result priority = request_player_emotion_priority(G(EmotionPaletteRecord, R5));
    R0 = priority.r0;
    R1 = priority.r1;
    R3 = priority.r3;
    return loc_801E6B2();
}

/* ── battleObject_resolveEmotionPalette_801E6A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3, r5;
} call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8
call_callPossiblyGetBattleEmotion_8015B54_battleObject_resolveEmotionPalette_801E6A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_resolveEmotionPalette_801E6A8){R0, R1, R3,
                                                                                                         R5};
}

/* Result of the emotion palette lookup: the palette index and the mood, which passes through unchanged. */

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
        if (palette_for_result(result) == 3) {
            palette += 1;
        }
    } else if (transformation >= 1 && transformation <= 0xA) {
        if (palette_for_result(result) == 2) {
            palette += 5;
        }
    }
    out.palette = palette;
    return out;
}

/* Head of battleObject_resolveEmotionPalette_801E6A8: look up the battle object's
 * alliance, ask for its current emotion, then resolve the palette. */
EmotionPaletteResult resolve_emotion_palette_for_object(Rec_load_beast_outform_gfx_r5 *battleObject) {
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
/* Start of eStruct2035280, layout as this function uses it: the shared header
 * leaves this byte inside a gap. */
typedef struct {
    u8 pad_00[0x12];
    u8 NaviStatusGfx;
} NaviStatusGfxRecord;

/* Store the navi status graphics byte in eStruct2035280. */
void set_navi_status_gfx(u8 status_gfx) {
    NaviStatusGfxRecord *record = (NaviStatusGfxRecord *)&eStruct2035280;

    record->NaviStatusGfx = status_gfx;
}

/* battle_setNaviStatusGfx_801E71C(r0 = status gfx) -> no outputs; r1 is preserved */
Next battle_setNaviStatusGfx_801E71C(void) {
    set_navi_status_gfx((u8)R0);
    RETURN_TO_CALLER();
}

/* ── naviStatus_SetGfxAndStatus_801E724 ── */
/* Bytes of the navi status block that the header leaves as padding;
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[0x13];
    u8 UpdateFlag;
    u8 pad_14[1];
    u8 SavedGfxIdx;
    u8 Status;
    u8 pad_17[8];
    u8 PreviousGfxIdx;
} NaviStatusRecord;

enum { NAVI_GFX_NONE = 0xFF, NAVI_STATUS_UPDATE_PENDING = 0xFF };

/* Stores the navi's new graphics index and status, flags a pending update and
 * returns the graphics index that was on display before. If the current index
 * is "none", the saved index is used instead. That previous index is also
 * recorded in the status block. */
u8 set_navi_gfx_and_status(u8 gfx_idx, u8 status) {
    NaviStatusRecord *record = (NaviStatusRecord *)&eStruct2035280;
    u8 shown_gfx = eStruct2035280.NaviStatusGfxIdx;

    if (shown_gfx == NAVI_GFX_NONE) {
        shown_gfx = record->SavedGfxIdx;
    }

    record->PreviousGfxIdx = shown_gfx;
    record->Status = status;
    eStruct2035280.NaviStatusGfxIdx = gfx_idx;
    record->UpdateFlag = NAVI_STATUS_UPDATE_PENDING;
    return shown_gfx;
}

/* naviStatus_SetGfxAndStatus_801E724(r0 = gfx index, r1 = status) -> r2
 * r5 is preserved: the original saves and restores it. */
Next naviStatus_SetGfxAndStatus_801E724(void) {
    R2 = set_navi_gfx_and_status((u8)R0, (u8)R1);
    RETURN_TO_CALLER();
}

/* ── sub_801E73C ── */
/* Flag bit 15 in the flag word of eStruct2035280. */
enum { FLAG_BIT15_MASK = 0x8000u };

u32 clear_flag_bits(u32 clear_mask);

/* Clears flag bit 15 in the flag word; hands back what the clearing routine returns. */
static u32 clear_flag_bit15(void) {
    return clear_flag_bits(FLAG_BIT15_MASK);
}

/* sub_801E73C(): no inputs beyond lr. Clears flag bit 15 and returns to the caller. */
Next sub_801E73C(void) {
    R2 = clear_flag_bit15();
    R0 = FLAG_BIT15_MASK;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── flags_setBit15_801E748 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum { FLAG_MASK_BIT15 = 0x8000 };

/* Sets bit 15 in the flag word of eStruct2035280 and returns the updated word. */
static u32 set_flag_bit_15(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(FLAG_MASK_BIT15);
}

/* flags_setBit15_801E748: set flag bit 15, then return to the caller.
 * Callers also get the bit mask, the flag struct's address and the updated flag word.
 * inputs: lr, outputs: r0 r1 r2 lr, clobbers: nz c */
Next flags_setBit15_801E748(void) {
    R2 = set_flag_bit_15();
    R0 = FLAG_MASK_BIT15;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── comm_checkCrossNetBattleReady_801E754 ── */
#define CROSS_NET_ACTIVE_FLAG (1u << 15)
/* left operand of a compare that sets V when the right operand is -1 */
#define LARGEST_POSITIVE_S32 0x7FFFFFFFu

enum {
    CROSS_NET_INACTIVE = 0, /* the cross-net flag is clear */
    CROSS_NET_NOT_READY = 1,
    CROSS_NET_READY = 2
};

/* link session modes checked before the battle can start */
enum {
    SESSION_MODE_PARTNER_ALTERNATE = 2, /* also accepted from the partner */
    SESSION_MODE_EXPECTED = 4
};

/* Start of eStruct2035280, layout as this function uses it: only the flag word is known. */
typedef struct {
    u8 pad_00[0x40];
    u32 Flags;
} CrossNetFlagsRecord;

/* Report whether a cross-net battle is ready to start. */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in) {
    CrossNetCheck result;
    const CrossNetFlagsRecord *cross_net = (const CrossNetFlagsRecord *)&eStruct2035280;

    if (!(cross_net->Flags & CROSS_NET_ACTIVE_FLAG)) {
        /* This path ends with carry clear and overflow as it was on entry,
         * so pick comparison operands that produce exactly that. */
        result.status = CROSS_NET_INACTIVE;
        result.cmp_lhs = overflow_in ? LARGEST_POSITIVE_S32 : 0;
        result.cmp_rhs = overflow_in ? -1 : 1;
        return result;
    }

    result.status = CROSS_NET_NOT_READY;

    u32 remote_state = byte_2036840.unk_08;
    if (remote_state != SESSION_MODE_EXPECTED && remote_state != SESSION_MODE_PARTNER_ALTERNATE) {
        result.cmp_lhs = remote_state;
        result.cmp_rhs = SESSION_MODE_PARTNER_ALTERNATE;
        return result;
    }

    u32 local_state = byte_2036840.unk_00;
    if (local_state == SESSION_MODE_EXPECTED) {
        result.status = CROSS_NET_READY;
    }
    result.cmp_lhs = local_state;
    result.cmp_rhs = SESSION_MODE_EXPECTED;
    return result;
}

/* comm_checkCrossNetBattleReady_801E754() -> r0 = status, C/V */
Next comm_checkCrossNetBattleReady_801E754(void) {
    CrossNetCheck result = check_cross_net_battle_ready(OVERFLOW_FLAG());
    R0 = result.status;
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

/* If the state byte of the block at byte_2036840 is MARKED_STATE_A or MARKED_STATE_B, set the byte
 * just before it (unk_07) to STATE_MARKER_VALUE. */
void set_byte_2036847_for_state(Rec_set_byte_2036847_for_state_block *block) {
    u8 state = block->unk_08;

    if (state == MARKED_STATE_A || state == MARKED_STATE_B) {
        block->unk_07 = STATE_MARKER_VALUE;
    }
}

Next object_readStateSetMarker_801E780(void) {
    set_byte_2036847_for_state(G(Rec_set_byte_2036847_for_state_block, A_byte_2036840));
    R2 = A_byte_2036840;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchKindEffect_801E792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3;
} call_battle_allocateActorIndex_802FE48_result;
/* register form: generated wrapper: battle_allocateActorIndex_802FE48 has no typed C interface yet */
static inline call_battle_allocateActorIndex_802FE48_result call_battle_allocateActorIndex_802FE48(void) {
    GUEST_CALL(battle_allocateActorIndex_802FE48);
    return (call_battle_allocateActorIndex_802FE48_result){R0, R1, R2, R3};
}

typedef struct {
    u32 r5, r7;
} call_sprite_setAffineTransform_802FE7A_result;
/* register form: generated wrapper: sprite_setAffineTransform_802FE7A has no typed C interface yet */
static inline call_sprite_setAffineTransform_802FE7A_result call_sprite_setAffineTransform_802FE7A(u32 r0, u32 r1,
                                                                                                   u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_setAffineTransform_802FE7A);
    return (call_sprite_setAffineTransform_802FE7A_result){R5, R7};
}

typedef struct {
    u32 r1, r2;
} call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792
call_eStruct2035280_SetRequestBits_801BECC_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792){R1, R2};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792
call_dispatch_801DA48_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792){R1, R2, R3, R4,  R5,  R6,
                                                                            R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define KIND_EFFECT_BUSY_BIT  (1u << 15) /* set while a kind effect is already running */
#define KIND_EFFECT_NO_ACTOR  0xFF
#define KIND_WITH_EXTRA_FLAGS 0x24

/* Run the setup handler for this effect kind. The handlers also expect the
 * kind's data record in r4 and the effect state block in r5. */
static void call_kind_setup_handler(
    u32 handler, u32 kind, u32 arg1, u32 arg2, u32 arg3, u32 record,
    u32 state) { /* register form: calls through a guest code address (noted by the tool) */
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
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow) {
    u32 state = A_byte_2036840;
    u32 requestFlags = LD32(A_eStruct2035280 + 0x40);

    if (requestFlags & KIND_EFFECT_BUSY_BIT) {
        return kind_effect_result(1, requestFlags, false, entryOverflow);
    }

    ST8(state + (A_byte_2036847 - A_byte_2036840), 0);
    ST8(state, 0);

    call_battle_allocateActorIndex_802FE48_result actor = call_battle_allocateActorIndex_802FE48();
    if (actor.r0 == KIND_EFFECT_NO_ACTOR) {
        return kind_effect_result(1, actor.r3, true, false);
    }

    ST8(state + (A_byte_2036846 - A_byte_2036840), actor.r0);
    call_sprite_setAffineTransform_802FE7A(0, 0x40, 0xE0, actor.r0);

    /* kind 0 with a nonzero second argument is treated as kind 0x30 */
    if (kind == 0 && arg1 != 0) {
        kind = 0x30;
    }
    ST8(state + (A_byte_2036841 - A_byte_2036840), kind);

    /* the kind is a byte offset into the table of effect records */
    Rec_dispatch_kind_effect_record *record = battleBannerTable_801EF84[kind / sizeof(*battleBannerTable_801EF84)];
    ST16(state + (A_word_2036842 - A_byte_2036840), record->unk_00);
    u32 handlerIndex = record->unk_02;
    ST8(state + (A_byte_2036848 - A_byte_2036840), handlerIndex);

    u32 handler = off_801E944[handlerIndex];
    call_kind_setup_handler(handler, kind, arg1, arg2, arg3, (uintptr_t)record, state);

    call_eStruct2035280_SetRequestBits_801BECC_battle_dispatchKindEffect_801E792(KIND_EFFECT_BUSY_BIT);
    call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792 shown =
        call_dispatch_801DA48_battle_dispatchKindEffect_801E792(KIND_EFFECT_BUSY_BIT);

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
void queue_tile_and_score(const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state);

/* Largest value stored in the object's score-related byte field. */
enum { BYTE_FIELD_CAP = 99 };

/* Store value into object->unk_09, capped at BYTE_FIELD_CAP (signed compare), then
 * queue the score and tile transfers for the object. The original leaves r4 unchanged
 * through the callee, so the tile list is returned for the adapter to write back. */
const TileListEntry *set_byte_field_capped99(u32 value, Rec_prepare_and_queue_score_tiles_entry *object,
                                             const TileListEntry *tile_list) {
    s32 capped = value;
    if (capped > BYTE_FIELD_CAP) {
        capped = BYTE_FIELD_CAP;
    }
    object->unk_09 = capped;
    queue_tile_and_score(tile_list, object);
    return tile_list;
}

/* setByteFieldCapped99_801E828(r1 = value, r4 = tile list, r5 = object) -> r4; r3 r5 left by the callee */
Next setByteFieldCapped99_801E828(void) {
    R4 = (uintptr_t)set_byte_field_capped99(R1, G(Rec_prepare_and_queue_score_tiles_entry, R5), G(TileListEntry, R4));
    RETURN_TO_CALLER();
}

/* ── battle_queueScoreAndTiles_801E838 ── */
#define TILE_SIZE             0x20
#define VRAM_OBJ_TILE_BASE    0x6016E00
#define VRAM_SCORE_DIGIT_BASE 0x6017300
#define OBJ_TILE_STRIDE       0x80
#define BG_TILE_SIZE          0x20

/* Battle state field offsets (pointer r5) */
#define BS_SCORE_DATA   4 /* u16: tile-data offset for score graphic */
#define BS_DISPLAY_MODE 8 /* u8:  1 = show score digits */
#define BS_BCD_SCORE    9 /* u8:  packed-BCD score (tens<<4 | ones) */

/* External data symbols */
#define NULL_TILE_MARKER A_byte_801FDC0
#define DIGIT_TILE_TABLE digitTileGfxTable
#define FIXED_BG_SRC     A_beastOutPaletteSet_86F2900
#define FIXED_BG_DST     A_gfxIWRAMTransferBuffer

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
void queue_tile_and_score(const TileListEntry *tile_list_in, Rec_prepare_and_queue_score_tiles_entry *battle_state) {
    u32 tile_list = (uintptr_t)tile_list_in;
    /* --- 5 groups × 4 tiles = 20 tile-pair transfers ---------------- */
    u32 list_cursor = tile_list + 4; /* r7: next entry in source list */
    s32 groups_remaining = 5;        /* r4 */
    u32 vram = VRAM_OBJ_TILE_BASE;   /* r1: OBJ tile VRAM write position */
    const u32 null_tile = NULL_TILE_MARKER;

    while (groups_remaining != 0) {
        s32 tiles_in_group = 4; /* r6 */

        while (tiles_in_group != 0) {
            u32 src = LD32(list_cursor);

            /* If the entry is not the null marker, advance the list cursor.
             * (Null entries are "used in place" – cursor stays.) */
            if (src != null_tile) {
                list_cursor += 4;
            }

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
        if (entry == null_tile) {
            list_cursor += 4;
        }

        /* Store a 16-bit score-data word into the battle state */
        battle_state->unk_04 = LD16(list_cursor);

        /* Convert the BCD score byte to binary, split into decimal digits */
        u32 binary_score = bcd_to_binary(battle_state->unk_09);
        u32 ones = binary_score & 0xF;
        u32 tens = binary_score >> 4;

        if (tens == 0) {
            /* Single-digit score: show "0" for tens, shift graphic left by 4 px */
            tens = 10; /* digit table index 10 → blank/zero tile */
            u8 lo = battle_state->unk_04_u8;
            battle_state->unk_04_u8 = lo - 4;
        }

        /* Look up tile-source pointers from the digit table (u32 array) */
        u32 tens_src = DIGIT_TILE_TABLE[tens];
        u32 ones_src = DIGIT_TILE_TABLE[ones];

        /* Queue 4 transfers: tens row0, ones row0, tens row1, ones row1 */
        u32 dv = VRAM_SCORE_DIGIT_BASE;
        queue_gfx_transfer_sub_801E838(tens_src, dv, TILE_SIZE);
        dv += TILE_SIZE;
        queue_gfx_transfer_sub_801E838(ones_src, dv, TILE_SIZE);
        dv += TILE_SIZE;
        queue_gfx_transfer_sub_801E838(tens_src + TILE_SIZE, dv, TILE_SIZE);
        dv += TILE_SIZE;
        queue_gfx_transfer_sub_801E838(ones_src + TILE_SIZE, dv, TILE_SIZE);
    }

    /* --- Fixed background tile (always queued) ----------------------- */
    queue_gfx_transfer_sub_801E838(FIXED_BG_SRC, FIXED_BG_DST, BG_TILE_SIZE);
}

/* battle_queueScoreAndTiles_801E838(r4 = tile_list, r5 = battle_state)
 * Preserves r4–r7; outputs r0–r3 and flags from the last GFX transfer call. */
Next battle_queueScoreAndTiles_801E838(void) {
    queue_tile_and_score(G(TileListEntry, R4), G(Rec_prepare_and_queue_score_tiles_entry, R5));
    RETURN_TO_CALLER();
}

/* ── chip_renderEntryAndDecrementCounter_801E8CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
    Rec_render_list_entry_chip *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_chip_renderListEntry_result;
/* register form: generated wrapper: chip_renderListEntry has no typed C interface yet */
static inline call_chip_renderListEntry_result call_chip_renderListEntry(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chip_renderListEntry);
    return (call_chip_renderListEntry_result){R3, G(Rec_render_list_entry_chip, R5), R6, R7, R8, R9, R10, R11, R12};
}

/* chip_renderEntryAndDecrementCounter_801E8CC: 0801E8CC-0801E8EA THUMB, bn6f asm00_2.s:33831
 *
 * Calls chip_renderListEntry with r4 = 0, then, if the entry code (the r0 value
 * passed in) is 0x50 and the object's byte at +0xC is nonzero, lowers the byte
 * at +2 by 0x10. The object pointer is the r5 the callee returns, since the
 * callee can change it. The original restores the caller's r4 on return. */
void adjust_object_after_render(u32 entry_code, u32 r1, u32 r2, u32 r3, u32 object) {
    call_chip_renderListEntry_result rendered = call_chip_renderListEntry(r1, r2, r3, 0, object);
    Rec_render_list_entry_chip *obj = rendered.r5;

    if (entry_code != 0x50) {
        return;
    }
    if (obj->unk_0C == 0) {
        return;
    }

    obj->unk_02 = obj->unk_02 - 0x10;
}

/* chip_renderEntryAndDecrementCounter_801E8CC(r0 = entry code, r1, r2, r3, r5 = object) */
Next chip_renderEntryAndDecrementCounter_801E8CC(void) {
    u32 caller_r4 = R4;
    adjust_object_after_render(R0, R1, R2, R3, R5);
    R4 =
        caller_r4; /* register form: the callee wrapper leaves guest r4 at 0; the original's pop {r4} restores the caller's value, which only a guest-register write can do */
    RETURN_TO_CALLER();
}

/* ── battle_storeNumberPairAndQueueTiles_801E8EA ── */
void store_bcd_fields(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display);

void queue_tile_and_score(const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state);
/* generated wrapper: battle_queueScoreAndTiles_801E838 calls its typed function queue_tile_and_score directly (C values, no guest registers) */
static inline void call_battle_queueScoreAndTiles_801E838_sub_801E8EA(
    const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state) {
    queue_tile_and_score(tile_list, battle_state);
}

/* Reset the entry, store the number pair in it as capped BCD, then queue its score and tiles. */
void prepare_and_queue_score_tiles(u32 first_number, u32 second_number, const TileListEntry *tile_list,
                                   Rec_prepare_and_queue_score_tiles_entry *entry) {
    entry->unk_0E = 0;

    store_bcd_fields(first_number, second_number, entry);
    call_battle_queueScoreAndTiles_801E838_sub_801E8EA(tile_list, entry);
}

Next battle_storeNumberPairAndQueueTiles_801E8EA(void) {
    prepare_and_queue_score_tiles(R1, R2, G(TileListEntry, R4), G(Rec_prepare_and_queue_score_tiles_entry, R5));
    RETURN_TO_CALLER();
}

/* ── digits_storeCappedPairBcd_801E8FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_sub_801EAEC_result;
/* register form: generated wrapper: digits_capPairAt9999_801EAEC has no typed C interface yet */
static inline call_sub_801EAEC_result call_sub_801EAEC(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(digits_capPairAt9999_801EAEC);
    return (call_sub_801EAEC_result){R1, R2, R3};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r7;
    bool z, n, c, v;
} call_memory_bcdConvert_result_sub_801E8FA;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result_sub_801E8FA call_memory_bcdConvert_sub_801E8FA(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result_sub_801E8FA){
        R0, R1, R2, R3, R4, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Convert the two values to BCD and store their display fields. */
void store_bcd_fields(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display) {
    call_sub_801EAEC_result values = call_sub_801EAEC(first, second);

    call_memory_bcdConvert_result_sub_801E8FA first_bcd = call_memory_bcdConvert_sub_801E8FA(values.r1);
    display->unk_0A = first_bcd.r0;

    call_memory_bcdConvert_result_sub_801E8FA second_bcd = call_memory_bcdConvert_sub_801E8FA(values.r2);
    display->unk_0C = second_bcd.r2;
}

Next digits_storeCappedPairBcd_801E8FA(void) {
    store_bcd_fields(R1, R2, G(Rec_prepare_and_queue_score_tiles_entry, R5));
    RETURN_TO_CALLER();
}

/* ── digits_storePairInByte2036840_801E914 ── */
void store_bcd_fields(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display);

/* Store a pair of numbers (the first as BCD) in the digit buffer at byte_2036840. */
void update_shared_field(u32 first, u32 second) {
    store_bcd_fields(first, second, (Rec_prepare_and_queue_score_tiles_entry *)&byte_2036840);
}

Next digits_storePairInByte2036840_801E914(void) {
    u32 saved_r5 = R5;
    R2 = R1; /* the second number is left here unless the callee overwrites it */
    update_shared_field(R0, R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chip_renderListEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct {
    u16 *text_table;
    u32 index;
} call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry
call_chip_SelectNameTextTable_8027D10_chip_renderListEntry(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry){result.text_table, result.index};
}

PlayerSideBases select_player_side(const u32 *side_flag);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline ChipRecord *call_getChip8021DA8_chip_renderListEntry(u32 which_chip) {
    return chip_data_ptr_getChip8021DA8(which_chip).addr;
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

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

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_chip_renderListEntry(u32 *list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(list);
}

/* chip_renderListEntry: 0801E95C-0801EA34 THUMB, bn6f asm00_2.s:33913 */

enum {
    CHIP_FLAG_DRAWS_NUMBERS = 0x2,  /* chip data flag: the entry shows its numbers */
    VALUE_MARK_BIT = 0x8000,        /* bit of the first number that marks the entry */
    VALUE_NON_NUMBER_BITS = 0x7800, /* bits removed from both numbers before drawing */
    NAME_TEXT_WIDTH = 8,
    NAME_TEXT_LINES = 1,
    FIRST_NUMBER_FILL = 0xAAAA,  /* glyph pattern above the first number's digits */
    SECOND_NUMBER_FILL = 0xAAAB, /* glyph pattern above the second number's digits */
    LINE_WIDTH_CHARS = 15,
    GLYPH_TRANSFER_BYTES = 0x20,
    WORD_BITS = 32
};

/* ARM LSL by register: uses the shift amount as given; a word or more gives 0. */
static u32 rle_lsl_by_register(u32 value, u32 shift) {
    if (shift >= WORD_BITS) {
        return 0;
    }
    return value << shift;
}

/* BCD value combined with a glyph pattern shifted by the digit count. */
static u32 rle_glyph_word(u32 bcd, u32 digits, u32 pattern) {
    u32 shift = (digits << 2) & 0xFF; /* register shifts use the low byte */
    return bcd | rle_lsl_by_register(pattern, shift);
}

/* Build and queue the display line of one chip-list entry: the chip name, then its numbers.
 * Returns the result of the last fixed glyph transfer. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer render_chip_list_entry(u32 value, u32 second_value, u32 chip_id,
                                                                       u32 list_pos, Rec_render_list_entry_chip *chip) {
    /* Reset the entry and store the chip id. */
    chip->unk_07 = 0;
    chip->unk_00 = 0;
    chip->unk_01 = 0;
    chip->unk_0A = 0;
    chip->unk_0C = 0;
    chip->unk_04 = chip_id;

    /* Draw the chip name and keep the glyph count. The list position picks the player side. */
    call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry name_table =
        call_chip_SelectNameTextTable_8027D10_chip_renderListEntry(chip->unk_04);
    u32 side_flag = list_pos;
    PlayerSideBases side = select_player_side(&side_flag);
    /* the selector hands back the name table address as a number */
    RenderedText name_text = render_text_entry(name_table.text_table, name_table.index, side.ram_base, side.vram_base,
                                               NAME_TEXT_WIDTH, NAME_TEXT_LINES, A_dword_86B7AE0, 0);
    chip->unk_09 = name_text.glyph_count;

    /* Numbers are drawn only when the chip's data enables them. */
    ChipRecord *chip_data = call_getChip8021DA8_chip_renderListEntry(chip->unk_04);
    if (chip_data->Flags & CHIP_FLAG_DRAWS_NUMBERS) {
        /* The mark bit flags the entry and is then removed from the value. */
        if (value & VALUE_MARK_BIT) {
            value &= ~VALUE_MARK_BIT;
            chip->unk_0C = 1;
        }
        value &= ~VALUE_NON_NUMBER_BITS;

        if (value != 0) {
            /* Table index for the glyph destination tables. */
            u32 table_offset = list_pos << 2;

            /* First number. Only the packed digits of the conversion are used. */
            u32 first_bcd = bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
            u32 first_digits = call_countHexDigits_8000C5C_chip_renderListEntry(first_bcd);
            chip->unk_0A_u8 = first_digits;
            call_sub_801EA34(dword_801EA7C[table_offset / sizeof(*dword_801EA7C)],
                             rle_glyph_word(first_bcd, first_digits, FIRST_NUMBER_FILL));

            /* Second number. */
            u32 second_number = second_value & ~VALUE_NON_NUMBER_BITS;
            if (second_number != 0) {
                u32 second_bcd = bcd_convert_memory_bcdConvert(second_number, 0, 0).packed_digits;
                u32 second_digits = call_countHexDigits_8000C5C_chip_renderListEntry(second_bcd);
                chip->unk_0B = second_digits + 1;
                call_sub_801EA34(dword_801EA88[table_offset / sizeof(*dword_801EA88)],
                                 rle_glyph_word(second_bcd, second_digits, SECOND_NUMBER_FILL));
            }
        }
    }

    /* Layout offset from the total digit width and the mark. */
    u32 digit_total = chip->unk_09 + chip->unk_0A_u8 + chip->unk_0B;
    u32 layout = ((LINE_WIDTH_CHARS - digit_total) << 2) - ((chip->unk_0C << 4) * list_pos) + chip->unk_02;
    chip->unk_02 = layout;

    /* Queue the glyph graphics. */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        queue_eight_word_transfer(A_dword_86E1C78, A_gfxIWRAMTransferBuffer, GLYPH_TRANSFER_BYTES);
    call_QueueGFXTransfersInList_chip_renderListEntry(off_801EAB0);

    return queued;
}

Next chip_renderListEntry(void) {
    u32 list_pos = R4, object = R5, held_a = R6, held_b = R7;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        render_chip_list_entry(R1, R2, R3, list_pos, G(Rec_render_list_entry_chip, object));
    R3 = queued.count_address_or_queue_word;
    R4 = list_pos;
    R5 = object;
    R6 = held_a;
    R7 = held_b;
    RETURN_TO_CALLER();
}

/* ── chip_queueFourDigitGlyphTransfers_801EA34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sub_801EA34(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

#define DIGIT_COUNT            4    /* nibbles taken from the packed value */
#define DIGIT_NIBBLE_MASK      0xF  /* one digit per nibble */
#define GLYPH_TABLE_ENTRY_SIZE 4    /* each table entry is a 32-bit glyph graphics pointer */
#define TILE_BYTES             0x20 /* one 8x8 4bpp tile */
#define TILE_ROW_BYTES         0x80 /* VRAM offset from a digit's top tile to its bottom tile */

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
/* VRAM destinations of the two player sides. */
enum {
    PLAYER_1_VRAM_BASE = 0x6016E00,
    PLAYER_2_VRAM_BASE = 0x6017280,
};

/* The pair of guest addresses that belongs to one player side. */

/* Pick the RAM and VRAM bases of a player side: the second side's when the
 * side flag is 1, otherwise the first side's. */
PlayerSideBases select_player_side(const u32 *side_flag) {
    PlayerSideBases bases;
    if (*side_flag == 1) {
        bases.ram_base = A_eBattleState_PanelDamage;
        bases.vram_base = PLAYER_2_VRAM_BASE;
    } else {
        bases.ram_base = A_byte_203EDA0;
        bases.vram_base = PLAYER_1_VRAM_BASE;
    }
    return bases;
}

Next selectPlayerSide_801EA5A(void) {
    /* the side flag is a stack argument left by the caller */
    PlayerSideBases bases = select_player_side(G(u32, SP + 8));
    R2 = bases.ram_base;
    R3 = bases.vram_base;
    RETURN_TO_CALLER();
}

/* ── digits_capPairAt9999_801EAEC ── */

/* Cap both values at 9999, leaving negative values unchanged. */
CappedValues cap_four_digit_values(s32 first, s32 second) {
    const s32 limit = 9999;

    if (first > limit) {
        first = limit;
    }
    if (second > limit) {
        second = limit;
    }

    return (CappedValues){first, second, limit};
}

Next digits_capPairAt9999_801EAEC(void) {
    CappedValues result = cap_four_digit_values((s32)R1, (s32)R2);
    R1 = result.first;
    R2 = result.second;
    R3 = result.limit;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlagBit16_801EB00 ── */
u32 clear_flag_bits(u32 clear_mask);

/* Event-flag style bit mask: bit 16 is the one this function clears. */
#define CLEARED_FLAG_BIT (1u << 16)

/* Clear bit 16 of the flag word at eStruct2035280+0x44; returns what the clearing routine returns. */
static u32 clear_flag_bit16(void) {
    return clear_flag_bits(CLEARED_FLAG_BIT);
}

/* battle_clearFlagBit16_801EB00() -> r0 = cleared mask, r1 = eStruct2035280, r2 = result of the clear */
Next battle_clearFlagBit16_801EB00(void) {
    R2 = clear_flag_bit16();
    R0 = CLEARED_FLAG_BIT;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── e_setFlagBit16 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

#define STRUCT2035280_FLAG_BIT16 (1u << 16)

/* Set flag bit 16 in eStruct2035280 and return the updated flag word. */
static u32 set_flag_bit16(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STRUCT2035280_FLAG_BIT16);
}

/* e_setFlagBit16() -> r0 = bit mask, r1 = eStruct2035280 address, r2 = updated flag word; C clear */
Next e_setFlagBit16(void) {
    u32 flag_word = set_flag_bit16();
    R0 = STRUCT2035280_FLAG_BIT16;
    R1 = A_eStruct2035280;
    R2 = flag_word;
    cpu.c = 0; /* carry out of the original's 1 << 16; V is not written */
    RETURN_TO_CALLER();
}

/* ── submenu_refreshChipListLine ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer render_chip_list_entry(u32 value, u32 second_value, u32 chip_id,
                                                                       u32 list_pos, Rec_render_list_entry_chip *chip);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

enum {
    CHIP_LINE_RECORD_SLOT = 20,      /* pointer to the line record, just past the banner table (pt_801EFD4) */
    CHIP_LINE_LIST_POS = 1,          /* list position the chip entry is rendered at */
    CHIP_LINE_INITIAL_UNK_07 = 0x3C, /* written to the line state after rendering */
    CHIP_LINE_REQUEST_BIT = 1 << 16  /* requested and then dispatched */
};

/* Loads the line's starting values from its ROM record, renders the list entry
 * for the chip, then requests and runs the matching battle setup routine.
 * Returns the value the chip renderer hands back to the caller. */
u32 refresh_chip_list_line(u32 chip_id, u32 value, u32 second_value) {

    const Rec_refresh_chip_list_line_recordPtr *record =
        ((Rec_refresh_chip_list_line_recordPtr *)battleBannerTable_801EF84[CHIP_LINE_RECORD_SLOT]);

    word_2036852 = record->unk_00;
    byte_2036858 = record->unk_02;

    /* The line state buffer is also the renderer's chip entry. */
    Rec_render_list_entry_chip *line = (Rec_render_list_entry_chip *)&unk_2036850;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        render_chip_list_entry(value, second_value, chip_id, CHIP_LINE_LIST_POS, line);
    line->unk_07 = CHIP_LINE_INITIAL_UNK_07;

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(CHIP_LINE_REQUEST_BIT);
    run_selected_routines(CHIP_LINE_REQUEST_BIT);

    return queued.count_address_or_queue_word;
}

/* submenu_refreshChipListLine (0x0801EB18): thin adapter. */
Next submenu_refreshChipListLine(void) {
    u32 held_a = R4, held_b = R5, held_c = R6, held_d = R7;
    R3 = refresh_chip_list_line(R0, R1, R2);
    R4 = held_a;
    R5 = held_b;
    R6 = held_c;
    R7 = held_d;
    RETURN_TO_CALLER();
}

/* ── battle_drawTilesTwiceAndClearFlag40000_801EB50 ── */
/*
 * battle_drawTilesTwiceAndClearFlag40000_801EB50: Proposed name: battle_clearBgTileRegionAndFlag_801EB50. Clears a background tile region twice
 * with the tile drawing routine, then clears the 0x40000 redraw flag bit.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EB50-0801EB7C THUMB, bn6f asm00_2.s:34871). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EB50_typed) */
static Next L_battle_drawTilesTwiceAndClearFlag40000_801EB50(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EB50:;
    /* 0801EB50: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801EB62 | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801EB62);
        lr = LR;
        RET_ASSERT(0x801EB62);
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801EB72 | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801EB72);
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x801EB72);
    }
    /* 0801EB72: mov r0, #1 */
    r0 = 1;
    /* 0801EB74: lsl r0, r0, #0x12 */
    {
        u32 t = (r0 << 18);
        c = ((r0 >> 14) & 1);
        r0 = t;
    }
    /* 0801EB76: bl flags_clearBits_20352C4_801BEC2 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x801EB7A | 1u;
        CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801EB7A);
        SYNC_CHECK(0x801EB7A, R3, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801EB7A);
    }
    /* 0801EB7A: pop {r4,r5,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801EB50_typed(void) {
    u32 return_address = LR;
    run(L_battle_drawTilesTwiceAndClearFlag40000_801EB50);
    LR = return_address;
    return R0;
}

/*
 * battle_drawTilesTwiceAndClearFlag40000_801EB50() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_drawTilesTwiceAndClearFlag40000_801EB50(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EB7C:;
    /* 0801EB7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801EB8E | 1u;
        CALL_LEAF(CopyBackgroundTiles, 0x801EB8E);
        r3 = R3;
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x801EB8E);
    }
    /* 0801EB8E: mov r0, #1 */
    r0 = 1;
    /* 0801EB90: lsl r0, r0, #0x12 */
    {
        u32 t = (r0 << 18);
        c = ((r0 >> 14) & 1);
        r0 = t;
    }
    /* 0801EB92: bl flagSetBits_eStruct2035280_801BEB8 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x801EB96 | 1u;
        CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801EB96);
        SYNC_CHECK(0x801EB96, R3, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801EB96);
    }
    /* 0801EB96: pop {pc} */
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

/* ── battle_queueGfxRunSetupBit18_801EB9C ── */
/*
 * battle_queueGfxRunSetupBit18_801EB9C: Proposed name: battle_loadPaletteAndDispatchSetup_801EB9C. Copies 32 bytes of graphics into a
 * work buffer, sets the 0x40000 request bit, runs its battle setup routine, and resets a state byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801EB9C-0801EBC8
 * THUMB, bn6f asm00_2.s:34923). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EB9C_typed) */
static Next L_battle_queueGfxRunSetupBit18_801EB9C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, c = cpu.c;
    /* 0801EB9C: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801EB9E: ldr r0, off_801EBC0 // =gfxData_86EA92C */
    r0 = A_gfxData_86EA92C;
    /* 0801EBA0: ldr r1, off_801EBC4 // =unk_3001AC0 */
    r1 = A_unk_3001AC0;
    /* 0801EBA2: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801EBA4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801EBA8 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801EBA8);
        SYNC_CHECK(0x801EBA8, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x801EBA8);
    }
    /* 0801EBA8: mov r0, #1 */
    r0 = 1;
    /* 0801EBAA: lsl r0, r0, #0x12 */
    {
        u32 t = (r0 << 18);
        c = ((r0 >> 14) & 1);
        r0 = t;
    }
    /* 0801EBAC: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801EBB0 | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801EBB0);
        SYNC_CHECK(0x801EBB0, R4, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801EBB0);
    }
    /* 0801EBB0: mov r0, #1 */
    r0 = 1;
    /* 0801EBB2: lsl r0, r0, #0x12 */
    r0 = (r0 << 18);
    /* 0801EBB4: bl dispatch_801DA48 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x801EBB8 | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801EBB8);
        SYNC_CHECK(0x801EBB8, R6, R7);
        lr = LR;
        RET_ASSERT(0x801EBB8);
    }
    /* 0801EBB8: mov r0, #0 */
    r0 = 0;
    /* 0801EBBA: ldr r1, off_801ECB0 // =eStruct2035280 */
    r1 = A_eStruct2035280;
    /* 0801EBBC: strb r0, [r1,#0x1a] // (byte_203529A - 0x2035280) */
    ST8(r1 + 0x1A, r0);
    /* 0801EBBE: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801EB9C_typed(void) {
    u32 return_address = LR;
    run(L_battle_queueGfxRunSetupBit18_801EB9C);
    LR = return_address;
}

/*
 * battle_queueGfxRunSetupBit18_801EB9C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_queueGfxRunSetupBit18_801EB9C(void) {
    sub_801EB9C_typed();
    return DONE;
}

/* ── battle_setByte1AClearHalf30_801EBC8 ── */
/*
 * battle_setByte1AClearHalf30_801EBC8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801EBC8-0801EBD2
 * THUMB, bn6f asm00_2.s:34949). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EBC8_typed) */
static Next L_battle_setByte1AClearHalf30_801EBC8(void) {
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
    run(L_battle_setByte1AClearHalf30_801EBC8);
    LR = return_address;
}

/*
 * battle_setByte1AClearHalf30_801EBC8(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setByte1AClearHalf30_801EBC8(void) {
    sub_801EBC8_typed(R0);
    return DONE;
}

/* ── battle_clearFlagBit19_801EBD2 ── */
u32 clear_flag_bits(u32 clear_mask);

enum { BATTLE_FLAG_19_MASK = 1u << 19 };

/* Clear bit 19 of the battle flag word; returns what clearing the bit yields. */
static u32 clear_battle_flag_19(void) {
    return clear_flag_bits(BATTLE_FLAG_19_MASK);
}

Next battle_clearFlagBit19_801EBD2(void) {
    R2 = clear_battle_flag_19();
    R0 = BATTLE_FLAG_19_MASK;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_queueGfxAndSetFlagBit19_801EBDE ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    SPRITE_GFX_VRAM_DEST = 0x06017800, /* sprite tile slot in VRAM */
    SPRITE_GFX_SIZE = 0x100,           /* bytes to copy */
    SPRITE_GFX_FLAG_SHIFT = 19         /* battle flag bit set once the graphics are queued */
};

typedef struct {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer; /* what the transfer queue hands back */
    u32 flag_bit;                                             /* the bit that was set */
    u32 flag_word;                                            /* the battle flag word after setting it */
} QueueSpriteGraphicsResult;

/* Queue the sprite graphics for VRAM and set their corresponding flag. */
static QueueSpriteGraphicsResult queue_sprite_graphics(void) {
    QueueSpriteGraphicsResult result;

    result.transfer = queue_eight_word_transfer(A_gfxData_86E97CC, SPRITE_GFX_VRAM_DEST, SPRITE_GFX_SIZE);
    result.flag_bit = 1u << SPRITE_GFX_FLAG_SHIFT;
    result.flag_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.flag_bit);
    return result;
}

Next battle_queueGfxAndSetFlagBit19_801EBDE(void) {
    QueueSpriteGraphicsResult result = queue_sprite_graphics();
    R0 = result.flag_bit;
    R1 = A_eStruct2035280;
    R2 = result.flag_word;
    R3 = result.transfer.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlagBit21_801EC2C ── */
u32 clear_flag_bits(u32 clear_mask);

#define FLAG_BIT_21 (1u << 21)

/* Clear bit 21 in the battle flag word of eStruct2035280.
 * Returns what clear_flag_bits returns. */
static u32 clear_flag_bit_21(void) {
    return clear_flag_bits(FLAG_BIT_21);
}

/* battle_clearFlagBit21_801EC2C() -> r0, r1, r2 as left by the flag-clearing call */
Next battle_clearFlagBit21_801EC2C(void) {
    R2 = clear_flag_bit_21();
    R0 = FLAG_BIT_21;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_setSceneFlagBit21_801EC38 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum { BATTLE_SCENE_FLAG_BIT21 = 1u << 21 };

/* Set bit 21 in the battle state flag word and return the updated word. */
static u32 set_battle_scene_flag_bit21(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_SCENE_FLAG_BIT21);
}

Next battle_setSceneFlagBit21_801EC38(void) {
    R2 = set_battle_scene_flag_bit21();
    R0 = BATTLE_SCENE_FLAG_BIT21;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_hudQueueGfxLoadAndStartTimer ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

enum {
    HUD_TILES_VRAM_DEST = 0x06016D00,
    HUD_TILES_SIZE = 0xC0,
    HUD_WORK_DATA_SIZE = 0x20,
    HUD_REQUEST_BIT = 21,
    HUD_TIMER_FRAMES = 60
};

/* eStruct2035280, layout as this function uses it: the HUD request timer. */
typedef struct {
    u8 pad_00[0x1B];
    u8 HudTimer;
} BattleHudTimerRecord;

void queue_battle_hud_gfx_and_start_timer(void) {
    const u32 hud_request = 1u << HUD_REQUEST_BIT;

    /* Queue the HUD tiles and supporting graphics data. */
    queue_eight_word_transfer(A_battleHudGfxTiles, HUD_TILES_VRAM_DEST, HUD_TILES_SIZE);
    queue_eight_word_transfer(A_gfxData_86E9A0C, A_gfxDecompressWorkBuffer, HUD_WORK_DATA_SIZE);

    /* Activate the HUD request and start its timer. */
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(hud_request);
    run_selected_routines(hud_request);
    ((BattleHudTimerRecord *)&eStruct2035280)->HudTimer = HUD_TIMER_FRAMES;
}

Next battle_hudQueueGfxLoadAndStartTimer(void) {
    u32 saved_value = R4;
    queue_battle_hud_gfx_and_start_timer();
    R4 = saved_value;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlagBit22_801EC84 ── */
/*
 * battle_clearFlagBit22_801EC84: Proposed name: battle_hudClearRefreshFlagBit22_801EC84. Clears battle flag bit 22 so the HUD
 * refresh request it stands for is marked as done.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EC84-0801EC90 THUMB, bn6f asm00_2.s:35070). Contract: inputs lr; outputs nz c r0 r1 r2 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EC84_typed) */
static Next L_battle_clearFlagBit22_801EC84(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EC84:;
    /* 0801EC84: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801EC86: mov r0, #1 */
    r0 = 1;
    /* 0801EC88: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 0801EC8A: bl flags_clearBits_20352C4_801BEC2 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x801EC8E | 1u;
        CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801EC8E);
        SYNC_CHECK(0x801EC8E, R4, R5);
        lr = LR;
        RET_ASSERT(0x801EC8E);
    }
    /* 0801EC8E: pop {r4,r5,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801EC84_typed(void) {
    u32 return_address = LR;
    run(L_battle_clearFlagBit22_801EC84);
    LR = return_address;
    return R0;
}

/*
 * battle_clearFlagBit22_801EC84() -> r0. The other results its contract lists (nz c r1 r2 r4 r5 lr) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearFlagBit22_801EC84(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EC90:;
    /* 0801EC90: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801EC92: ldr r0, off_801ECA8 // =gfxData_86E9A0C */
    r0 = A_gfxData_86E9A0C;
    /* 0801EC94: ldr r1, off_801ECAC // =byte_30016D0 */
    r1 = A_byte_30016D0;
    /* 0801EC96: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801EC98: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x801EC9C | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801EC9C);
        SYNC_CHECK(0x801EC9C, R4, R5);
        lr = LR;
        RET_ASSERT(0x801EC9C);
    }
    /* 0801EC9C: mov r0, #1 */
    r0 = 1;
    /* 0801EC9E: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 0801ECA0: bl flagSetBits_eStruct2035280_801BEB8 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x801ECA4 | 1u;
        CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801ECA4);
        SYNC_CHECK(0x801ECA4, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801ECA4);
    }
    /* 0801ECA4: pop {r4,r5,pc} */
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
