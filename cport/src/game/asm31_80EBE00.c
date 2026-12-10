/*
 * asm31_80EBE00.c: readable functions of bn6f asm31.s, from 0x080EBE00, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── megamanChargeShotAiAttack_80EBE00 ── */
/* megamanChargeShotAttackAiAttack_80EBE00: dispatch one charge-shot AI attack step.
 *
 * Reads the phase byte at offset 0 of the AI attack state (r7) and tail-calls
 * the corresponding charge shot attack routine through the table off_80EBE14:
 *   +0 -> battle_aiAttackWindupTick, +4 -> battle_aiBusterAttackTick_80EBE54, +8 -> battleObject_aiAttackTickCharge_80EBEB2
 *
 * Note the original indexes the table with the raw byte (`ldr r1, [r1, r0]`),
 * so the stored phase values are byte offsets (0, 4, 8), not entry indices.
 * The tail call ("mov lr, pc; bx r1" + "pop {pc}") means the chosen routine
 * returns straight to our caller, so its register results and flags pass
 * through unchanged.
 *
 * Incoming-register artifacts kept for exactness: R0 = the phase byte (the
 * ldrb overwrites the incoming r0), and R1 = the callee's thumb entry word
 * (e.g. battle_aiAttackWindupTick+1), an artifact of loading the branch target into r1.
 */
#define CHARGE_ATTACK_TABLE 0x080EBE14

Next megamanChargeShotAiAttack_80EBE00(void) {
    u32 phase = LD8(R7 + oAIAttackVars_HitElement);

    switch (phase) {
    case 0:
        R0 = phase;
        R1 = LD32(CHARGE_ATTACK_TABLE + 0); /* battle_aiAttackWindupTick (thumb) */
        GUEST_CALL(battle_aiAttackWindupTick);
        break;
    case 4:
        R0 = phase;
        R1 = LD32(CHARGE_ATTACK_TABLE + 4); /* battle_aiBusterAttackTick_80EBE54 (thumb) */
        GUEST_CALL(battle_aiBusterAttackTick_80EBE54);
        break;
    case 8:
        R0 = phase;
        R1 = LD32(CHARGE_ATTACK_TABLE + 8); /* battleObject_aiAttackTickCharge_80EBEB2 (thumb) */
        GUEST_CALL(battleObject_aiAttackTickCharge_80EBEB2);
        break;
    default:
        /* Any other byte would make the original branch to a word read out
         * of the table (i.e. into code/garbage); the game never stores one.
         * Mirror the register state the original would leave behind. */
        R0 = phase;
        R1 = LD32(CHARGE_ATTACK_TABLE + phase);
        break;
    }

    /* Tail call: the callee's registers and flags go straight to our caller. */
    RETURN_TO_CALLER();
}

#undef CHARGE_ATTACK_TABLE

/* ── battle_aiAttackWindupTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_aiAttackWindupTick;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_aiAttackWindupTick call_object_getFrontDirection_battle_aiAttackWindupTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_aiAttackWindupTick){ R0 };
}

/* register form: generated wrapper: nullsub_12 has no typed C interface yet */
static inline void call_nullsub_12(void) {
    GUEST_CALL(nullsub_12);
}

typedef struct { u32 r1, r3, r5, r8, r9, r10; } call_battle_aiBusterAttackTick_80EBE54_result;
/* register form: generated wrapper: battle_aiBusterAttackTick_80EBE54 has no typed C interface yet */
static inline call_battle_aiBusterAttackTick_80EBE54_result call_battle_aiBusterAttackTick_80EBE54(u32 r2, u32 r5, u32 r7) {
    R2 = r2;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiBusterAttackTick_80EBE54);
    return (call_battle_aiBusterAttackTick_80EBE54_result){ R1, R3, R5, R8, R9, R10 };
}

/* battle_aiAttackWindupTick: 080EBE20-080EBE54 THUMB
 * Counts down the windup before a buster attack. On the first tick it arms the
 * timer, marks the attack as wound up, and then fires the buster attack once the
 * countdown reaches zero.
 *
 * Registers: r1 and r3 are passed in because the original leaves them unchanged
 * on some paths. The buster attack's outputs are written back as well (see below).
 */

/* Results written back to the guest registers r1 and r3. */
typedef struct {
    u32 r1;
    u32 r3;
} WindupRegs;

static WindupRegs attack_windup_tick(u32 r1, u32 r2, u32 r3, u32 r5, u32 r7) {
    WindupRegs regs = { r1, r3 };
    u32 attack_element = LD8(r7 + oAIAttackVars_AttackElement);

    /* First tick: arm the timer and mark the attack as wound up. */
    if (attack_element == 0) {
        ST16(r7 + oAIAttackVars_StepTimer, 5);
        call_object_getFrontDirection_battle_aiAttackWindupTick(r5);  /* direction feeds only the no-op call below */
        regs.r1 = LD8(r5 + oBattleObject_PanelY);
        r2 = 10;
        regs.r3 = 8;
        call_nullsub_12();
        ST8(r7 + oAIAttackVars_AttackElement, 4);
    }

    /* Count down. The original uses a signed "greater than" test on the
     * decremented value, so a timer that reaches zero (or was already zero)
     * fires the attack. */
    s32 timer_after = (s32)LD16(r7 + oAIAttackVars_StepTimer) - 1;
    ST16(r7 + oAIAttackVars_StepTimer, (u16)timer_after);
    if (timer_after > 0)
        return regs;

    /* Time is up: set the hit element and fire the buster attack. The callee
     * returns r1 and r3 as the original leaves them after that call. */
    ST16(r7 + oAIAttackVars_HitElement, 4);
    call_battle_aiBusterAttackTick_80EBE54_result fired =
        call_battle_aiBusterAttackTick_80EBE54(r2, r5, r7);
    regs.r1 = fired.r1;
    regs.r3 = fired.r3;
    return regs;
}

/* Thin adapter for the guest entry point. */
Next battle_aiAttackWindupTick(void) {
    WindupRegs regs = attack_windup_tick(R1, R2, R3, R5, R7);
    R1 = regs.r1;
    R3 = regs.r3;
    RETURN_TO_CALLER();
}

/* ── battle_aiBusterAttackTick_80EBE54 ── */
/* register form: calls object_setAnimation outside this file, which has no typed C interface yet */
static void set_object_animation(u32 animation) {
    R0 = animation;
    GUEST_CALL(object_setAnimation);
}

/* register form: calls ai_clearAttackVar outside this file, which has no typed C interface yet */
static void run_charge_handler_80EB562(void) {
    GUEST_CALL(ai_clearAttackVar);
}

/* register form: calls object_setFlag1 outside this file, which has no typed C interface yet */
static void set_object_flag1(u32 mask) {
    R0 = mask;
    GUEST_CALL(object_setFlag1);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls battle_SpawnObjectOnFrontPanel_800FAAC outside this file, which has no typed C interface yet */
static u32 spawn_object_on_front_panel(u32 element, u32 damage, u32 unk_r3) {
    R0 = element;
    R1 = damage;
    R3 = unk_r3;    /* r2 is deliberately left as the caller left it, as in the original */
    GUEST_CALL(battle_SpawnObjectOnFrontPanel_800FAAC);
    return R0;
}

/* register form: spawn_t1_0x5_tempAttackObject_80B8E30 takes the template id in r0,
 * a template value in r4 and a pointer in r7; r4/r7 are restored afterwards,
 * matching the original's push/pop of r7 and its saved r4 */
static void spawn_temp_attack_object(u32 template_id, u32 template_r4, u32 target_r7,
                                     u32 saved_r4, u32 saved_r7) {
    R0 = template_id;
    R4 = template_r4;
    R7 = target_r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    R4 = saved_r4;
    R7 = saved_r7;
}

/* Offsets within the AI attack-vars struct that game.h does not name:
 *   +0x00 = state (u16, oAIAttackVars_HitElement)
 *   +0x01 = charge-phase byte (oAIAttackVars_AttackElement)
 *   +0x08 = damage (u16, oAIAttackVars_Damage)       */
#define AIATTACK_STATE_OFFSET      0u
#define AIATTACK_PHASE_OFFSET      1u
#define AIATTACK_DAMAGE_OFFSET     8u

/* One tick of the AI buster attack state machine for the oAIAttackVars struct at `atk`.
 * On the warm-up tick it starts the charge animation; on tick 1 it fires the buster
 * shot on the panel in front plus the muzzle-flash temp object; each tick advances
 * the fire timer, and once it passes 4 the attack state resets to 8 (idle).
 * Returns the value the original leaves in r0. */
static u32 ai_buster_attack_tick(u32 atk, u32 r4_in, u32 r5) {
    if (LD8(atk + AIATTACK_PHASE_OFFSET) == 0) {
        /* charge-up tick: animation, per-object hook, then mark the shot as charging */
        set_object_animation(0xE);
        run_charge_handler_80EB562();
        ST8(atk + AIATTACK_PHASE_OFFSET, 4);
        set_object_flag1(1u << 22 /* OBJECT_FLAGS_UNK_BIT_22_BIT */);
        ST16(atk + oAIAttackVars_StepTimer, 0);
    }

    if (LD16(atk + oAIAttackVars_StepTimer) == 1) {
        /* fire tick: buster sound, shot object on the front panel, muzzle flash */
        play_sound(SOUND_BUSTER_6A);
        u32 shot = spawn_object_on_front_panel(
            LD8(atk + oAIAttackVars_AttackBoost2),
            LD16(atk + AIATTACK_DAMAGE_OFFSET),
            0x180000u);
        ST16(atk + oAIAttackVars_ChargeCycles, shot);
        spawn_temp_attack_object(0, 5, r5 + 0x4C, r4_in, atk);
    }

    u32 ticks = LD16(atk + oAIAttackVars_StepTimer) + 1;
    ST16(atk + oAIAttackVars_StepTimer, ticks);
    if (ticks > 4) {
        /* fired all shots: reset the AI attack state */
        ST16(atk + AIATTACK_STATE_OFFSET, 8);
        return 8;
    }
    return ticks;
}

/* battle_aiBusterAttackTick_80EBE54(r7 = AI attack vars, r4/r5 = caller context used by the spawn helper) -> r0
 * The final flags always come from "cmp <counter>, #4" (the mov r0,#8 on the reset path
 * only overwrites n/z, which cmp already leaves as 0/non-zero for counter > 4), so a
 * single CMP of the returned r0 reproduces n/c/v on every path. */
Next battle_aiBusterAttackTick_80EBE54(void) {
    R0 = ai_buster_attack_tick(R7, R4, R5);
    SET_FLAGS_CMP(R0, 4);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiAttackTickCharge_80EBEB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r6, r7; bool c, v; } call_object_exitAttackState_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battleObject_aiAttackTickCharge_80EBEB2 call_object_exitAttackState_battleObject_aiAttackTickCharge_80EBEB2(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battleObject_aiAttackTickCharge_80EBEB2){ R1, R2, R3, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r4; bool z, n, c, v; } call_object_canMove_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_battleObject_aiAttackTickCharge_80EBEB2 call_object_canMove_battleObject_aiAttackTickCharge_80EBEB2(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_battleObject_aiAttackTickCharge_80EBEB2){ R0, R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r6, r7; } call_playerObject_checkDirectionButtons_800FA54_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: playerObject_checkDirectionButtons_800FA54 has no typed C interface yet */
static inline call_playerObject_checkDirectionButtons_800FA54_result_battleObject_aiAttackTickCharge_80EBEB2 call_playerObject_checkDirectionButtons_800FA54_battleObject_aiAttackTickCharge_80EBEB2(u32 r5) {
    R5 = r5;
    GUEST_CALL(playerObject_checkDirectionButtons_800FA54);
    return (call_playerObject_checkDirectionButtons_800FA54_result_battleObject_aiAttackTickCharge_80EBEB2){ R0, R1, R2, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: battleObject_tryGetNextPanelInFacingDirection_800F964 has no typed C interface yet */
static inline call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battleObject_aiAttackTickCharge_80EBEB2 call_battleObject_tryGetNextPanelInFacingDirection_800F964_battleObject_aiAttackTickCharge_80EBEB2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_tryGetNextPanelInFacingDirection_800F964);
    return (call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battleObject_aiAttackTickCharge_80EBEB2){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r6; } call_battle_getCrossNaviTableByte_8010332_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: battle_getCrossNaviTableByte_8010332 has no typed C interface yet */
static inline call_battle_getCrossNaviTableByte_8010332_result_battleObject_aiAttackTickCharge_80EBEB2 call_battle_getCrossNaviTableByte_8010332_battleObject_aiAttackTickCharge_80EBEB2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getCrossNaviTableByte_8010332);
    return (call_battle_getCrossNaviTableByte_8010332_result_battleObject_aiAttackTickCharge_80EBEB2){ R0, R6 };
}

typedef struct { u32 r0, r6; } call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: battle_GetAllianceFactionFromBattleObject_80103A8 has no typed C interface yet */
static inline call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battleObject_aiAttackTickCharge_80EBEB2 call_battle_GetAllianceFactionFromBattleObject_80103A8_battleObject_aiAttackTickCharge_80EBEB2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_GetAllianceFactionFromBattleObject_80103A8);
    return (call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battleObject_aiAttackTickCharge_80EBEB2){ R0, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_aiAttack_initVarsAndStart_80116AE_result_battleObject_aiAttackTickCharge_80EBEB2;
/* register form: generated wrapper: aiAttack_initVarsAndStart_80116AE has no typed C interface yet */
static inline call_aiAttack_initVarsAndStart_80116AE_result_battleObject_aiAttackTickCharge_80EBEB2 call_aiAttack_initVarsAndStart_80116AE_battleObject_aiAttackTickCharge_80EBEB2(u32 r0, u32 r1, u32 r2, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(aiAttack_initVarsAndStart_80116AE);
    return (call_aiAttack_initVarsAndStart_80116AE_result_battleObject_aiAttackTickCharge_80EBEB2){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Ends the current attack: clears the object's related-object link and the AI's temp
 * attack-object pointer, then runs the attack-exit routine. Returns the attack-vars
 * pointer (r7) that routine leaves behind. */
static u32 aiAttack_endAttackState(u32 battleObj, u32 exitR6, u32 attackVars) {
    ST32(battleObj + oBattleObject_RelatedObject1Ptr, 0);
    u32 aiData = LD32(battleObj + oBattleObject_AIDataPtr);
    ST32(aiData + oAIData_TempAttackObjectPtr, 0);
    return call_object_exitAttackState_battleObject_aiAttackTickCharge_80EBEB2(battleObj, exitR6, attackVars).r7;
}

/* Charge-attack tick for an AI object. Counts the step timer down; when it runs out,
 * the attack ends. Otherwise, if the object can move and a facing direction gives a
 * valid next panel, the charge ends and the attack starts toward that panel. */
static void aiAttack_tickCharge(u32 battleObj, u32 entryR6, u32 attackVars) {
    /* First tick of a charge: load the timer from the charge length */
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        ST16(attackVars + oAIAttackVars_StepTimer, LD16(attackVars + oAIAttackVars_ChargeCycles));
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
    }

    /* Count down; the timer has expired when it was already 0 */
    s32 stepTimer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)stepTimer);
    if (stepTimer < 0) {
        attackVars = aiAttack_endAttackState(battleObj, entryR6, attackVars);
    }

    /* Only act while the object is free to move */
    if (call_object_canMove_battleObject_aiAttackTickCharge_80EBEB2(battleObj).z)
        return;

    /* Read the held direction; no direction means no attack yet */
    call_playerObject_checkDirectionButtons_800FA54_result_battleObject_aiAttackTickCharge_80EBEB2 dir =
        call_playerObject_checkDirectionButtons_800FA54_battleObject_aiAttackTickCharge_80EBEB2(battleObj);
    attackVars = dir.r7;
    if (dir.r0 == 0)
        return;
    u32 direction = dir.r0;

    /* The panel in that direction must exist */
    call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battleObject_aiAttackTickCharge_80EBEB2 panel =
        call_battleObject_tryGetNextPanelInFacingDirection_800F964_battleObject_aiAttackTickCharge_80EBEB2(direction, battleObj);
    attackVars = panel.r7;
    if (panel.r0 == 0)
        return;

    /* End the charge and start the attack */
    attackVars = aiAttack_endAttackState(battleObj, direction, attackVars);

    u32 crossNaviByte = call_battle_getCrossNaviTableByte_8010332_battleObject_aiAttackTickCharge_80EBEB2(battleObj).r0;
    call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battleObject_aiAttackTickCharge_80EBEB2 faction =
        call_battle_GetAllianceFactionFromBattleObject_80103A8_battleObject_aiAttackTickCharge_80EBEB2(battleObj);
    call_aiAttack_initVarsAndStart_80116AE_battleObject_aiAttackTickCharge_80EBEB2(faction.r6, crossNaviByte, faction.r0, battleObj, faction.r6);
}

Next battleObject_aiAttackTickCharge_80EBEB2(void) {
    aiAttack_tickCharge(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackHandlerDispatch_80EBF10 ── */
/* Dispatches an AI attack step through a 3-entry jump table indexed by the
 * attack-type byte at oAIAttackVars_HitElement (offset 0) within the vars block.
 * Sets r0 = type, r1 = handler address (table entry), lr = return point,
 * then calls the handler. All other registers pass through to the callee. */

/* register form: looks up AI attack jump table and calls the selected handler */
static void call_ai_attack_handler(u32 vars_ptr) {
    u32 attack_type = (u32)LD8(vars_ptr + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EBF24 + attack_type);
    R0 = attack_type;
    R1 = handler;
    LR = 0x080EBF1C;
    if (attack_type == 0)
        GUEST_CALL(aiAttack_genericSpawnAndCountdown_80EBF30);
    else if (attack_type == 4)
        GUEST_CALL(ai_attackChargedRepeatSpawner);
    else
        GUEST_CALL(battle_aiWindRackAttackStep_80EBFF4);
}

/* battle_aiAttackHandlerDispatch_80EBF10(r7 = AI attack vars ptr, lr = caller return addr)
 * Preserves all caller registers except those the handler modifies. */
Next battle_aiAttackHandlerDispatch_80EBF10(void) {
    u32 saved_lr = LR;
    call_ai_attack_handler(R7);
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_genericSpawnAndCountdown_80EBF30 ── */
/* aiAttack_genericSpawnAndCountdown_80EBF30: per-tick update of an AI-driven attack (r4 = owning battle
 * object, r7 = oAIAttackVars state block). On the first tick (Unk_01 == 0)
 * it plays the attack animation, spawns the actual attack object from the
 * AI's attack data, flags the object and marks the attack as started; every
 * tick it then counts the Unk_10 timer down and, once it goes negative,
 * switches back to AI state 4 (Unk_00).
 *
 * Note: game.h has no macros for the oAIAttackVars fields at offsets 0/1,
 * nor for the object flag bit, so their numeric offsets are used here. */
Next aiAttack_genericSpawnAndCountdown_80EBF30(void) {
    u32 self = R4;   /* battle object running this attack */
    u32 state = R7;  /* oAIAttackVars block for this attack */

    if (LD8(state + 1) == 0) { /* oAIAttackVars_AttackElement: attack not started yet */
        /* First tick: start the attack. */
        R0 = 10; /* attack animation id */
        GUEST_CALL(object_setAnimation);
        /* object_setAnimation returns the object in r0, which
         * object_setDefaultCounterTime then takes as its argument. */
        GUEST_CALL(object_setDefaultCounterTime);

        /* Spawn the attack object: r4 = attack id 0xD,
         * r7 = attack parameters inside the AI data block. */
        R4 = 0xD;
        R7 = LD32(R5 + oBattleObject_AIDataPtr) + 0x68;
        GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
        R7 = state;

        R0 = 1u << 22; /* OBJECT_FLAGS_UNK_BIT_22_BIT */
        GUEST_CALL(object_setFlag1);

        ST8(state + 1, 4);   /* Unk_01 = 4: attack is now started */
        ST16(state + oAIAttackVars_StepTimer, 1); /* one tick of attack left */
    }

    /* Count the attack timer down; when it goes negative, return to state 4. */
    u32 timer = LD16(state + oAIAttackVars_StepTimer);
    SET_FLAGS_CMP(timer, 1); /* flags of timer - 1 */
    R0 = timer - 1;
    ST16(state + oAIAttackVars_StepTimer, R0);

    if ((s32)R0 < 0) {
        R0 = 4;
        ST16(state, R0); /* oAIAttackVars_HitElement = 4: back to AI state 4 */
        SET_FLAGS_NZ(R0); /* n/z from the new state, c/v from the subtract */
    }

    R4 = self;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargedRepeatSpawner ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_setAnimation_result_ai_attackChargedRepeatSpawner;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_ai_attackChargedRepeatSpawner call_object_setAnimation_ai_attackChargedRepeatSpawner(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_ai_attackChargedRepeatSpawner){ R1 };
}

typedef struct { u32 r0, r2, r7; } call_GetPositiveSignedRNG_result_ai_attackChargedRepeatSpawner;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_ai_attackChargedRepeatSpawner call_GetPositiveSignedRNG_ai_attackChargedRepeatSpawner(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_ai_attackChargedRepeatSpawner){ R0, R2, R7 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackChargedRepeatSpawner;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackChargedRepeatSpawner call_object_getFrontDirection_ai_attackChargedRepeatSpawner(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackChargedRepeatSpawner){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_spawn_t3_0x12_80C6ADA_result_ai_attackChargedRepeatSpawner;
/* register form: generated wrapper: spawn_t3_0x12_80C6ADA has no typed C interface yet */
static inline call_spawn_t3_0x12_80C6ADA_result_ai_attackChargedRepeatSpawner call_spawn_t3_0x12_80C6ADA_ai_attackChargedRepeatSpawner(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(spawn_t3_0x12_80C6ADA);
    return (call_spawn_t3_0x12_80C6ADA_result_ai_attackChargedRepeatSpawner){ R1, R2, R3, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r7, r10; } call_PlaySoundEffect_result_ai_attackChargedRepeatSpawner;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_attackChargedRepeatSpawner call_PlaySoundEffect_ai_attackChargedRepeatSpawner(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_attackChargedRepeatSpawner){ R1, R2, R3, R5, R7, R10 };
}

/* Entry r4/r6 go back to the caller unchanged. The original restores them from its
 * push/pop, and r7 is the attack-vars pointer, so it is returned as well. */
typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} ChargedSpawnerSavedRegs;

/* One spawn tick of the charged attack: pick a random facing, fire a spawn in front of
 * the boss, play the charge sound, and count down the charge. When the charge runs out,
 * set the hit element. */
static void fire_charged_spawn(u32 battleObj, u32 attackVars) {
    u32 dirIndex = call_GetPositiveSignedRNG_ai_attackChargedRepeatSpawner().r0 & 3;
    u32 spawnParam = (u32)LD8(A_dword_80EBFF0 + dirIndex) << 16;

    u32 column = call_object_getFrontDirection_ai_attackChargedRepeatSpawner(battleObj).r0
               + LD8(battleObj + oBattleObject_PanelX);
    u32 row = LD8(battleObj + oBattleObject_PanelY);
    u32 attackBoost2 = LD32(attackVars + oAIAttackVars_AttackBoost2);
    u32 damage = LD32(attackVars + oAIAttackVars_Damage)
               + LD16(attackVars + oAIAttackVars_AttackBoost);
    u32 initFlag = LD8(attackVars + oAIAttackVars_InitFlag);

    call_spawn_t3_0x12_80C6ADA_result_ai_attackChargedRepeatSpawner spawned =
        call_spawn_t3_0x12_80C6ADA_ai_attackChargedRepeatSpawner(column, row, initFlag, spawnParam,
                                   attackBoost2, battleObj, damage);

    /* PlaySoundEffect reads r2 as the spawn left it. */
    call_PlaySoundEffect_ai_attackChargedRepeatSpawner(0xB9, spawned.r2);

    s32 chargeLeft = (s32)LD16(attackVars + oAIAttackVars_ChargeCycles) - 1;
    ST16(attackVars + oAIAttackVars_ChargeCycles, chargeLeft);
    if (chargeLeft <= 0)
        ST16(attackVars + oAIAttackVars_HitElement, 8);
}

/* Charged repeat attack: on the first tick, load the charge length for the difficulty
 * tier and start the charge animation. Every time the step timer runs out, reset it to
 * 10 and fire one spawn. */
static ChargedSpawnerSavedRegs ai_chargedRepeatSpawner(u32 battleObj, u32 attackVars,
                                                       u32 entryR4, u32 entryR6) {
    ChargedSpawnerSavedRegs saved;

    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        u8 difficultyTier = LD8(attackVars + oAIAttackVars_AiDifficultyTier);
        ST16(attackVars + oAIAttackVars_ChargeCycles, LD8(A_dword_80EBFEC + difficultyTier));

        /* Bump the counter at +0x10 of the temp attack object. */
        u32 tempAttack = LD32(LD32(battleObj + oBattleObject_AIDataPtr)
                              + oAIData_TempAttackObjectPtr);
        ST8(tempAttack + 0x10, LD8(tempAttack + 0x10) + 1);

        call_object_setAnimation_ai_attackChargedRepeatSpawner(0xD, battleObj);
        ST16(attackVars + oAIAttackVars_StepTimer, 0);
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
    }

    /* Count the step timer down; it is negative when this tick should fire. */
    s32 stepTimer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, stepTimer);
    if (stepTimer < 0) {
        ST16(attackVars + oAIAttackVars_StepTimer, 10);
        fire_charged_spawn(battleObj, attackVars);
    }

    saved.r4 = entryR4;
    saved.r6 = entryR6;
    saved.r7 = attackVars;
    return saved;
}

Next ai_attackChargedRepeatSpawner(void) {
    ChargedSpawnerSavedRegs saved = ai_chargedRepeatSpawner(R5, R7, R4, R6);
    R4 = saved.r4;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiWindRackAttackStep_80EBFF4 ── */
/* battle_aiWindRackAttackStep_80EBFF4(r5 = battle object, r7 = AI attack vars):
 * Wind-rack attack AI step. On the first run (attack state byte at r7+1 == 0)
 * it starts the attack animation (10), bumps the counter at
 * oAIData_TempAttackObjectPtr->0x10, sets the timer oAIAttackVars_StepTimer to 10 and marks
 * the attack as started (state byte = 4). Every run then counts Unk_10 down;
 * while it is still >= 0 the attack continues. When it expires, the related
 * object reference is cleared, the pointer at oAIData_TempAttackObjectPtr is reset to NULL
 * and the object leaves its attack state.
 * Flags/r0 on return: those of the timer decrement (SUBS) if the attack is
 * still running; otherwise whatever object_exitAttackState leaves. */
Next battle_aiWindRackAttackStep_80EBFF4(void) {
    if (LD8(R7 + 1 /* oAIAttackVars_AttackElement */) == 0) {
        /* First tick of the attack: play animation 10 and init state. */
        u32 aiData = LD32(R5 + oBattleObject_AIDataPtr);
        u32 counterBlock = LD32(aiData + oAIData_TempAttackObjectPtr);

        R1 = LD8(counterBlock + 0x10) + 1;
        ST8(counterBlock + 0x10, R1);

        R0 = 10;
        GUEST_CALL(object_setAnimation);

        ST16(R7 + oAIAttackVars_StepTimer, 10);
        ST8(R7 + 1 /* oAIAttackVars_AttackElement */, 4);
    }

    /* Count the attack timer down. */
    u32 timer = LD16(R7 + oAIAttackVars_StepTimer);
    u32 remaining = timer - 1;
    ST16(R7 + oAIAttackVars_StepTimer, remaining);
    SET_FLAGS_CMP(timer, 1);

    if ((s32)remaining >= 0) {
        /* Still active: keep going next frame. */
        R0 = remaining;
        RETURN_TO_CALLER();
    }

    /* Timer expired: detach and exit the attack state. */
    ST32(R5 + oBattleObject_RelatedObject1Ptr, 0);
    u32 aiData = LD32(R5 + oBattleObject_AIDataPtr);
    ST32(aiData + oAIData_TempAttackObjectPtr, 0);

    R0 = 0;
    GUEST_CALL(object_exitAttackState);

    RETURN_TO_CALLER();
}

/* ── sub_80EC350 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r10; } call_sub_80E192C_result;
/* register form: generated wrapper: sub_80E192C has no typed C interface yet */
static inline call_sub_80E192C_result call_sub_80E192C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E192C);
    return (call_sub_80E192C_result){ R0, R3, R4, R5, R6, R10 };
}

typedef struct { u32 r0; } call_byte_203CF00_getEntryPtr_800BF5C_result;
/* register form: generated wrapper: byte_203CF00_getEntryPtr_800BF5C has no typed C interface yet */
static inline call_byte_203CF00_getEntryPtr_800BF5C_result call_byte_203CF00_getEntryPtr_800BF5C(u32 r0) {
    R0 = r0;
    GUEST_CALL(byte_203CF00_getEntryPtr_800BF5C);
    return (call_byte_203CF00_getEntryPtr_800BF5C_result){ R0 };
}

typedef struct { u32 r2, r3, r4; } call_battle_queueEffectRequest_result;
/* register form: generated wrapper: battle_queueEffectRequest has no typed C interface yet */
static inline call_battle_queueEffectRequest_result call_battle_queueEffectRequest(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_queueEffectRequest);
    return (call_battle_queueEffectRequest_result){ R2, R3, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80EC350;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80EC350 call_object_exitAttackState_sub_80EC350(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80EC350){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80EC350: begin an attack and leave the attack state.
 * Chip IDs at or above CHIP_ID_PRIORITY_THRESHOLD queue with high priority (1),
 * others with 0. The callee wrappers overwrite r4 and r6, so the adapter restores them. */
#define CHIP_ID_PRIORITY_THRESHOLD 0x170

static void begin_attack_and_exit(u32 battle_object, u32 attack_vars) {
    u32 init_flag = LD8(attack_vars + oAIAttackVars_InitFlag);
    u32 difficulty_tier = LD8(attack_vars + oAIAttackVars_AiDifficultyTier);
    u32 attack_boost2 = LD32(attack_vars + oAIAttackVars_AttackBoost2);
    u32 damage = LD32(attack_vars + oAIAttackVars_Damage);

    /* Chip ID in the low half-word, attack boost in the high half-word. */
    u32 boost = (u32)LD16(attack_vars + oAIAttackVars_AttackBoost) << 16;
    u32 chip_and_boost = (u32)LD16(attack_vars + oAIAttackVars_ChipID) + boost;

    u32 panel_x = LD8(battle_object + oBattleObject_PanelX);
    u32 panel_y = LD8(battle_object + oBattleObject_PanelY);

    call_sub_80E192C_result setup = call_sub_80E192C(panel_x, panel_y, init_flag,
                                                     difficulty_tier, attack_boost2,
                                                     battle_object, damage, chip_and_boost);
    u32 setup_result = setup.r0;

    /* Look up the battle entry for this object's alliance. */
    u32 alliance = LD8(setup.r5 + oBattleObject_Alliance);
    u32 entry = call_byte_203CF00_getEntryPtr_800BF5C(alliance).r0;

    /* Queue an effect request only when the entry's flag word is zero. */
    if (LD32(entry + 8) == 0) {
        u32 high_priority = 0;
        if ((s32)LD16(attack_vars + oAIAttackVars_ChipID) >= CHIP_ID_PRIORITY_THRESHOLD)
            high_priority = 1;

        call_battle_queueEffectRequest(LD8(setup.r5 + oBattleObject_Alliance),
                                       high_priority, setup_result,
                                       setup.r4, setup.r5);
    }

    call_object_exitAttackState_sub_80EC350(setup.r5, setup.r6, attack_vars);
}

/* sub_80EC350: thin adapter. */
Next sub_80EC350(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    begin_attack_and_exit(R5, R7);
    /* register form: the callee wrappers overwrite r4 and r6 with their return values,
     * while the original pops its entry values back from the stack */
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── sub_80EC39C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80EC39C;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80EC39C call_object_exitAttackState_sub_80EC39C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80EC39C){ R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls one AI attack handler through its code address. The handler takes
 * r0 panelX, r1 panelY, r2 initFlag, r3 z, r4 attackBoost2, r5 object, r6 damage.
 * The original's push {r4,r6} / pop {r4,r6,pc} restores the caller's r4 and r6
 * after the handler, and r4 is not an input, so this helper reads r4 itself,
 * sets the handler's arguments, makes the call, then writes r4 and r6 back. */
/* register form: calls through a code address, and must restore the caller's r4 and r6 */
static void call_attack_handler_sub_80EC39C(u32 handler, u32 panelX, u32 panelY, u32 initFlag,
                                u32 z, u32 attackBoost2, u32 obj, u32 damage,
                                u32 entryR6) {
    u32 entryR4 = R4;
    R0 = panelX;
    R1 = panelY;
    R2 = initFlag;
    R3 = z;
    R4 = attackBoost2;
    R5 = obj;
    R6 = damage;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = entryR4;
    R6 = entryR6;
}

/* object_exitAttackState loads r6 with its argument and leaves it there, but the
 * original restores the caller's r6 with pop {r4,r6,pc}. Write the entry value back. */
/* register form: the exit wrapper leaves r6 set to its argument; restore the caller's r6 */
static void restore_r6(u32 value) {
    R6 = value;
}

/* Per-frame step of an AI attack. On the first step it runs the difficulty-tier
 * attack handler, then counts StepTimer down and leaves the attack state when it
 * reaches zero. Tier 0x14 gets a fixed 8-step timer after the handler runs.
 * entryR6 is the caller's r6, which the original restores on every path. */
static void attack_step_sub_80EC39C(u32 obj, u32 entryR6, u32 vars) {
    /* r6 as the original holds it when it reaches the exit call */
    u32 r6AtExit = entryR6;

    if (LD8(vars + oAIAttackVars_HitElement) == 0) {
        ST8(vars + oAIAttackVars_HitElement, 1);

        u32 tier = LD8(vars + oAIAttackVars_AiDifficultyTier);
        u32 handler = LD32(A_off_80EC3F0 + tier * 4);
        r6AtExit = LD32(vars + oAIAttackVars_Damage) + LD8(vars + oAIAttackVars_AttackBoost);

        call_attack_handler_sub_80EC39C(handler,
                            LD8(obj + oBattleObject_PanelX),
                            LD8(obj + oBattleObject_PanelY),
                            LD8(vars + oAIAttackVars_InitFlag),
                            LD32(obj + oBattleObject_Z),
                            LD32(vars + oAIAttackVars_AttackBoost2),
                            obj,
                            r6AtExit,
                            entryR6);

        /* Tiers other than 0x14 leave the attack state right after the handler. */
        if (LD8(vars + oAIAttackVars_AiDifficultyTier) != 0x14) {
            call_object_exitAttackState_sub_80EC39C(obj, r6AtExit, vars);
            restore_r6(entryR6);
            return;
        }
        ST16(vars + oAIAttackVars_StepTimer, 8);
    }

    /* Count the step timer down; leave the attack state when it hits zero. */
    u32 stepTimer = LD16(vars + oAIAttackVars_StepTimer);
    ST16(vars + oAIAttackVars_StepTimer, stepTimer - 1);
    if (stepTimer == 0) {
        call_object_exitAttackState_sub_80EC39C(obj, r6AtExit, vars);
        restore_r6(entryR6);
    }
}

/* sub_80EC39C: r5 = battle object, r6 = caller's r6 (restored), r7 = AI attack vars */
Next sub_80EC39C(void) {
    attack_step_sub_80EC39C(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC call_GetAIData_Unk_44_Flag_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_ai_useChipAttack_result;
/* register form: generated wrapper: ai_useChipAttack has no typed C interface yet */
static inline call_ai_useChipAttack_result call_ai_useChipAttack(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_useChipAttack);
    return (call_ai_useChipAttack_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC: 080EC5BC-080EC5EC THUMB, bn6f asm31.s:118626
 * Calls the hit-element handler from a jump table, then gets the AI flags. If flag 0x8600
 * is set, runs ai_useChipAttack with r1 and r2 cleared.
 *
 * Assumption: the handler is called through the register-form helper, which returns only R0.
 * Any changes the handler makes to r5 and r8-r12 are not seen here. Check this against the
 * tests if they fail. */

typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} HandleAttackVarsResult;

/* Calls an AI handler through its code address (a jump table entry with the Thumb bit set).
 * The handler expects the hit element in r0 and the attack vars pointer in r7. */
static void call_hit_element_handler_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC(u32 handler, u32 hitElement, u32 attackVars) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
}

/* Parameters r4..r12 are named by register because their meaning is not known from this function. */
static HandleAttackVarsResult battle_aiHandleAttackVarsSubtypeAndAction(u32 attackVars, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    HandleAttackVarsResult result;

    /* The handler is picked by the attack's hit element, indexed as a byte offset into the table. */
    u32 hitElement = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EC5E0 + hitElement);
    call_hit_element_handler_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC(handler, hitElement, attackVars);

    call_GetAIData_Unk_44_Flag_result_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC aiFlags = call_GetAIData_Unk_44_Flag_battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC(r5);
    if ((aiFlags.r0 & 0x8600) == 0) {
        /* No chip-attack flag: r1 holds the mask and everything else is unchanged. */
        result.r1 = 0x8600;
        result.r3 = aiFlags.r3;
        result.r5 = r5;
        result.r8 = r8;
        result.r9 = r9;
        result.r10 = r10;
        result.r11 = r11;
        result.r12 = r12;
        return result;
    }

    /* Flag set: run the chip attack with r1 = 0 and r2 = 0. */
    call_ai_useChipAttack_result chip = call_ai_useChipAttack(aiFlags.r0, 0, 0, r4, r5, r6, r8, r9, r11, r12);
    result.r1 = chip.r1;
    result.r3 = chip.r3;
    result.r5 = chip.r5;
    result.r8 = chip.r8;
    result.r9 = chip.r9;
    result.r10 = chip.r10;
    result.r11 = chip.r11;
    result.r12 = chip.r12;
    return result;
}

Next battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC(void) {
    HandleAttackVarsResult out = battle_aiHandleAttackVarsSubtypeAndAction(R7, R4, R5, R6, R8, R9, R10, R11, R12);
    R1 = out.r1, R3 = out.r3, R5 = out.r5, R8 = out.r8, R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── ai_beastStrikeStep_80EC5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_sub_80EC5EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: battle_resetObjectPhaseCounter_80B8E58 has no typed C interface yet */
static inline void call_sub_80B8E58(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetObjectPhaseCounter_80B8E58);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; bool v; } call_ai_clearAttackVar_result_sub_80EC5EC;
/* register form: generated wrapper: ai_clearAttackVar has no typed C interface yet */
static inline call_ai_clearAttackVar_result_sub_80EC5EC call_ai_clearAttackVar_sub_80EC5EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearAttackVar);
    return (call_ai_clearAttackVar_result_sub_80EC5EC){ R3, R4, R5, R6, R7, R8, R9, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80EC5EC;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80EC5EC call_object_setFlag1_sub_80EC5EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80EC5EC){ R1, R2 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80EC5EC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80EC5EC call_PlaySoundEffect_sub_80EC5EC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80EC5EC){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r5, r6, r7; } call_ai_placeBeastStrikeEffects_result;
/* register form: generated wrapper: ai_placeBeastStrikeEffects has no typed C interface yet */
static inline call_ai_placeBeastStrikeEffects_result call_ai_placeBeastStrikeEffects(u32 r0, u32 r1, u32 r3, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_placeBeastStrikeEffects);
    return (call_ai_placeBeastStrikeEffects_result){ R5, R6, R7 };
}

/* Advance the Beast Strike (Soul Cross) attack through its init → charge cycle → done steps.
 * Called each frame while this attack is active.
 *   battle_obj  – the AI-controlled NetNavi/BattleObject (r5)
 *   attack_vars – the AIAttackVars record for the current attack (r7)
 *   r2_val      – forwarded to PlaySoundEffect (sound channel/ID param)
 *   r10_val     – forwarded to ai_clearAttackVar (stays in R10) */
static void beast_strike_step(u32 r2_val, u32 battle_obj, u32 attack_vars, u32 r10_val) {
    u8 element = LD8(attack_vars + oAIAttackVars_AttackElement);

    /* --- First frame: kick off the attack animation and clear stale pointers --- */
    if (element == 0) {
        call_object_setAnimation_sub_80EC5EC(0xE, battle_obj);

        u32 related2 = LD32(battle_obj + oBattleObject_RelatedObject2Ptr);
        ST8(related2 + oBattleObject_CurAnimCopy, 0);
        ST32(battle_obj + oBattleObject_RelatedObject1Ptr, 0);

        u32 ai_data = LD32(battle_obj + oBattleObject_AIDataPtr);
        if (ai_data != 0) {
            u32 temp_obj = LD32(ai_data + oAIData_TempAttackObjectPtr);
            call_sub_80B8E58(temp_obj);
            ST32(ai_data + oAIData_TempAttackObjectPtr, 0);
        }

        call_ai_clearAttackVar_sub_80EC5EC(battle_obj);

        u32 flag_mask = 1 << OBJECT_FLAGS_UNK_BIT_22_BIT;
        call_object_setFlag1_sub_80EC5EC(flag_mask, battle_obj);

        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0);
    }

    /* --- Beast Strike hit step (StepTimer == 1): play SFX and place effects --- */
    if (LD16(attack_vars + oAIAttackVars_StepTimer) == 1) {
        call_PlaySoundEffect_sub_80EC5EC(0xB3, r2_val);

        /* OAM layer priority: byte from effect-pool table, shifted into upper halfword.
         * If the object has a Z-depth, switch to the "above background" effect type
         * and add Z for sorting. */
        u32 pool_base = A_dword_80EC70C;
        u32 layer = (u32)LD8(pool_base) << 16;

        u32 z = LD32(battle_obj + oBattleObject_Z);
        u32 effect_type;
        if (z != 0) {
            effect_type = 0x10003;
            layer += z;
        } else {
            effect_type = 3;
        }

        u32 damage = LD32(attack_vars + oAIAttackVars_Damage)
                   + LD16(attack_vars + oAIAttackVars_AttackBoost);

        call_ai_placeBeastStrikeEffects(effect_type, damage, layer,
                                        battle_obj, attack_vars);

        /* Cycle through the three sub-steps (0, 1, 2) of the multi-hit charge. */
        u32 sub_step = (u32)LD8(attack_vars + oAIAttackVars_SubStepIndex) + 1;
        if (sub_step >= 3)
            sub_step = 0;

        ST16(attack_vars + oAIAttackVars_ChargeCycles, 2);
        ST8(attack_vars + oAIAttackVars_SubStepIndex, sub_step);
    }

    /* --- Always: tick the step timer and end the attack after four frames --- */
    u32 timer = LD16(attack_vars + oAIAttackVars_StepTimer) + 1;   /* asm: ldrh; add; cmp on 32 bits (0xFFFF + 1 > 4) */
    ST16(attack_vars + oAIAttackVars_StepTimer, timer);

    if ((s32)timer > 4)
        ST16(attack_vars + oAIAttackVars_HitElement, 4);
}

/* ai_beastStrikeStep_80EC5EC(r2 = sound param, r5 = battle obj, r7 = attack vars, r10 = ai extra) -> void
 * Outputs r4-r6, r8-r10 come from callees (wrappers already set them). */
Next ai_beastStrikeStep_80EC5EC(void) {
    beast_strike_step(R2, R5, R7, R10);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackVarsTryResetAndProcessAction_80EC67E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R1, R6 };
}

typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_GetAIData_Unk_44_Flag_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R3 };
}

typedef struct { u32 r6; } call_ai_clearTempAttack_result;
/* register form: generated wrapper: ai_clearTempAttack has no typed C interface yet */
static inline call_ai_clearTempAttack_result call_ai_clearTempAttack(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ai_clearTempAttack);
    return (call_ai_clearTempAttack_result){ R6 };
}

typedef struct { u32 r0, r1, r4; bool z, n, c, v; } call_object_canMove_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_object_canMove_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r7; } call_playerObject_checkDirectionButtons_800FA54_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: playerObject_checkDirectionButtons_800FA54 has no typed C interface yet */
static inline call_playerObject_checkDirectionButtons_800FA54_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_playerObject_checkDirectionButtons_800FA54_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r5) {
    R5 = r5;
    GUEST_CALL(playerObject_checkDirectionButtons_800FA54);
    return (call_playerObject_checkDirectionButtons_800FA54_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R1, R2, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: battleObject_tryGetNextPanelInFacingDirection_800F964 has no typed C interface yet */
static inline call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_battleObject_tryGetNextPanelInFacingDirection_800F964_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_tryGetNextPanelInFacingDirection_800F964);
    return (call_battleObject_tryGetNextPanelInFacingDirection_800F964_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r6; } call_battle_getCrossNaviTableByte_8010332_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: battle_getCrossNaviTableByte_8010332 has no typed C interface yet */
static inline call_battle_getCrossNaviTableByte_8010332_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_battle_getCrossNaviTableByte_8010332_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getCrossNaviTableByte_8010332);
    return (call_battle_getCrossNaviTableByte_8010332_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R6 };
}

typedef struct { u32 r0, r6; } call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: battle_GetAllianceFactionFromBattleObject_80103A8 has no typed C interface yet */
static inline call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_battle_GetAllianceFactionFromBattleObject_80103A8_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_GetAllianceFactionFromBattleObject_80103A8);
    return (call_battle_GetAllianceFactionFromBattleObject_80103A8_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_aiAttack_initVarsAndStart_80116AE_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E;
/* register form: generated wrapper: aiAttack_initVarsAndStart_80116AE has no typed C interface yet */
static inline call_aiAttack_initVarsAndStart_80116AE_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E call_aiAttack_initVarsAndStart_80116AE_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(u32 r0, u32 r1, u32 r2, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(aiAttack_initVarsAndStart_80116AE);
    return (call_aiAttack_initVarsAndStart_80116AE_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E){ R0, R1, R2, R3, R5, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define NAVI_STAT_2C             0x2C     /* navi stats byte checked before repeating */
#define NAVI_STAT_2C_NO_REPEAT   0x18     /* this value always ends the attack */
#define AI_FLAG_44_NO_REPEAT     0x10000
#define ACTOR_TYPE_PLAYER        2
#define JOYPAD_B                 0x0002
#define CHARGE_STARTED           4

/* True if a player is still holding B and nothing forbids repeating the attack. */
static bool wants_to_repeat_attack(u32 object, u32 *navi_stats_r6) {
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiAttackVarsTryResetAndProcessAction_80EC67E stat =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(NAVI_STAT_2C, object);
    *navi_stats_r6 = stat.r6;   /* left in r6 for ai_clearTempAttack */
    if (stat.r0 == NAVI_STAT_2C_NO_REPEAT)
        return false;
    if (call_GetAIData_Unk_44_Flag_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(object).r0 & AI_FLAG_44_NO_REPEAT)
        return false;

    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);
    if (LD8(ai_data + oAIData_ActorType) != ACTOR_TYPE_PLAYER)
        return false;
    return (LD16(ai_data + oAIData_JoypadHeld) & JOYPAD_B) != 0;
}

/* Cancel the current attack and start a move if a direction is pressed
 * and the panel that way can be entered. */
static void try_move_out_of_attack(u32 object, u32 attack_vars) {
    if (call_object_canMove_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(object).z)
        return;

    u32 direction = call_playerObject_checkDirectionButtons_800FA54_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(object).r0;
    if (direction == 0)
        return;

    if (call_battleObject_tryGetNextPanelInFacingDirection_800F964_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(direction, object).r0 == 0)
        return;

    /* the direction is held in r6 across the next calls and starts the move */
    u32 move_direction = call_ai_clearTempAttack(object, direction, attack_vars).r6;
    u32 cross_byte = call_battle_getCrossNaviTableByte_8010332_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(object).r0;
    u32 faction = call_battle_GetAllianceFactionFromBattleObject_80103A8_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(object).r0;
    call_aiAttack_initVarsAndStart_80116AE_battle_aiAttackVarsTryResetAndProcessAction_80EC67E(move_direction, cross_byte, faction,
                                           object, move_direction);
}

/* Per-frame update of a charged, repeatable attack. While the step timer runs,
 * the player may move out of it. When it expires, either flag another cycle
 * (forced cycles remaining, or B still held) or clear the attack. */
static void update_repeatable_attack(u32 object, u32 attack_vars) {
    /* first frame: load the step timer */
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST16(attack_vars + oAIAttackVars_StepTimer,
             LD16(attack_vars + oAIAttackVars_ChargeCycles));
        ST8(attack_vars + oAIAttackVars_AttackElement, CHARGE_STARTED);
    }

    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, step_timer);
    if (step_timer >= 0) {
        try_move_out_of_attack(object, attack_vars);
        return;
    }

    bool repeat = false;
    u32 cycles = LD8(attack_vars + oAIAttackVars_TimerOrCycles);
    if (cycles != 0) {
        cycles--;
        ST8(attack_vars + oAIAttackVars_TimerOrCycles, cycles);
        repeat = cycles != 0;
    }

    u32 navi_stats_r6 = 0;
    if (!repeat)
        repeat = wants_to_repeat_attack(object, &navi_stats_r6);

    if (repeat) {
        ST32(attack_vars + oAIAttackVars_ScratchVar, 4);
        ST16(attack_vars + oAIAttackVars_HitElement, 0);
    } else {
        call_ai_clearTempAttack(object, navi_stats_r6, attack_vars);
    }
}

/* battle_aiAttackVarsTryResetAndProcessAction_80EC67E(r5 = battle object, r7 = attack vars);
 * r4 and r6 are preserved */
Next battle_aiAttackVarsTryResetAndProcessAction_80EC67E(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_repeatable_attack(R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_placeBeastStrikeEffects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_placeBeastStrikeEffects;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_placeBeastStrikeEffects call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_placeBeastStrikeEffects(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_placeBeastStrikeEffects){ R0, R6 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_placeBeastStrikeEffects;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_placeBeastStrikeEffects call_object_getFrontDirection_ai_placeBeastStrikeEffects(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_placeBeastStrikeEffects){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects call_object_getCoordinatesForPanels_ai_placeBeastStrikeEffects(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects){ R0, R1 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_object_spawnLinkedType3_result;
/* register form: generated wrapper: object_spawnLinkedType3 has no typed C interface yet */
static inline call_object_spawnLinkedType3_result call_object_spawnLinkedType3(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnLinkedType3);
    return (call_object_spawnLinkedType3_result){ R2, R3, R4, R5, R6, R7 };
}

/* Beast-strike effect spawns. Two offsets are in 16.16 fixed point. */
#define BEAST_STRIKE_STEP_X 0x1E0000u /* x step per facing unit */
#define BEAST_STRIKE_BACK_Y 0x180000u /* y offset for the back-row effects */
#define BEAST_STRIKE_FWD_Y  0x300000u /* y offset applied after BACK_Y */
#define BEAST_STRIKE_Z_STEP 0x0C0000u /* z offset (0xC << 16) */

/* Spawns the strike effects on the panel in front of the attacker.
 * spawnFlags: base spawn flags; the owner's alliance byte goes into bits 24..31.
 * battleObj:  the attacking battle object.
 * attackVars: AI attack vars; a nonzero SubStepIndex adds two more effects.
 * extraArg:   passed to every spawn as its r3 (and as r7 for the first one).
 * Returns the battle object pointer as the last spawn left it. */
static u32 place_beast_strike_effects(u32 spawnFlags, u32 battleObj, u32 attackVars, u32 extraArg) {
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_placeBeastStrikeEffects navi;
    call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects coords;
    call_object_spawnLinkedType3_result spawn;
    u32 flags, facing, panelX, panelY, x, y, xShifted;
    u32 aux6, aux7;   /* r6/r7 as left by the previous call */

    /* Alliance byte from the table goes into the top byte of the spawn flags. */
    navi = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_placeBeastStrikeEffects(0x2C, battleObj);
    flags = spawnFlags | ((u32)LD8(A_byte_80EC784 + (navi.r0 - 0xB)) << 24);
    aux6 = navi.r6;
    aux7 = extraArg;

    /* Target panel: one panel in front of the attacker. */
    facing = call_object_getFrontDirection_ai_placeBeastStrikeEffects(battleObj).r0;
    panelX = LD8(battleObj + oBattleObject_PanelX);
    panelY = LD8(battleObj + oBattleObject_PanelY);
    coords = call_object_getCoordinatesForPanels_ai_placeBeastStrikeEffects(facing + panelX, panelY);
    x = coords.r0;
    y = coords.r1;

    /* Effect 1 sits on the target panel. */
    spawn = call_object_spawnLinkedType3(x, y, extraArg, flags + 0, battleObj, aux6, aux7);
    battleObj = spawn.r5;
    aux6 = spawn.r6;
    aux7 = spawn.r7;
    flags = spawn.r4 + 2;

    /* Shift x back by one step per facing unit (facing is re-read from the moved object). */
    facing = call_object_getFrontDirection_ai_placeBeastStrikeEffects(battleObj).r0;
    xShifted = x - facing * BEAST_STRIKE_STEP_X;

    /* Later sub-steps add two more effects around the shifted position. */
    if (LD8(attackVars + oAIAttackVars_SubStepIndex) != 0) {
        spawn = call_object_spawnLinkedType3(xShifted, y - BEAST_STRIKE_BACK_Y, extraArg,
                                             flags, battleObj, aux6, aux7);
        battleObj = spawn.r5;
        aux6 = spawn.r6;
        aux7 = spawn.r7;
        flags = spawn.r4;

        spawn = call_object_spawnLinkedType3(xShifted,
                                             y - BEAST_STRIKE_BACK_Y + BEAST_STRIKE_FWD_Y,
                                             extraArg - BEAST_STRIKE_Z_STEP,
                                             flags, battleObj, aux6, aux7);
        battleObj = spawn.r5;
    }

    return battleObj;
}

/* ai_placeBeastStrikeEffects: r0 = spawn flags, r3 = extra arg, r5 = battle object,
 * r7 = AI attack vars. Writes r5 back; r4, r6 and r7 are restored to their entry values
 * (the original pops them). */
Next ai_placeBeastStrikeEffects(void) {
    u32 keepR4 = R4, keepR6 = R6, keepR7 = R7;
    R6 = R1;   /* mov r6, r1: the alliance lookup passes r6 through, so it must be the input r1 */
    R5 = place_beast_strike_effects(R0, R5, keepR7, R3);
    R4 = keepR4; R6 = keepR6; R7 = keepR7;
    RETURN_TO_CALLER();
}

/* ── ai_clearTempAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_resetObjectPhaseCounter_80B8E58 has no typed C interface yet */
static inline void call_battle_resetObjectPhaseCounter_80B8E58(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetObjectPhaseCounter_80B8E58);
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_clearTempAttack;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_clearTempAttack call_object_exitAttackState_ai_clearTempAttack(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_clearTempAttack){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the AI's temp-attack link on this battle object, then exits its attack state.
 * The exit call receives r5 (the object) plus r6 and r7 unchanged. Returns the r6 result
 * of object_exitAttackState. */
static u32 clear_temp_attack(u32 battle_object, u32 exit_arg6, u32 exit_arg7) {
    ST32(battle_object + oBattleObject_RelatedObject1Ptr, 0);

    u32 ai_data = LD32(battle_object + oBattleObject_AIDataPtr);
    u32 temp_attack_object = LD32(ai_data + oAIData_TempAttackObjectPtr);
    call_battle_resetObjectPhaseCounter_80B8E58(temp_attack_object);

    call_object_exitAttackState_result_ai_clearTempAttack exit = call_object_exitAttackState_ai_clearTempAttack(battle_object, exit_arg6, exit_arg7);
    return exit.r6;
}

/* ai_clearTempAttack(r5 = battle object, r6, r7) -> r6 */
Next ai_clearTempAttack(void) {
    R6 = clear_temp_attack(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80EC7A6 ── */
/* AI attack dispatch, sub_80EC7A6.
 *
 * r7 points at the AI's attack-variable block; the byte at
 * oAIAttackVars_HitElement selects an entry of the two-word jump table at
 * off_80EC7B8. The original does `mov lr, pc; bx r1` into the selected
 * handler, so the whole function behaves as a tail call: the registers the
 * handler leaves behind (r1, r5, r8-r12) are this function's outputs, and
 * they come back from the dispatched call itself. The push {lr} / pop {pc}
 * pair only saves and restores the return address, which the port's calling
 * convention handles around the call.
 */

/* register form: performs the original's `mov lr, pc; bx r1` call through the
 * jump table. The target is loaded from a table in guest memory, so no
 * generated wrapper covers it, and the handler's register outputs have to be
 * left in the guest registers for this function's caller. */
static void run_ai_attack_handler(u32 ai_vars) {
    u32 selector = LD8(ai_vars + oAIAttackVars_HitElement);
    u32 target = LD32(A_off_80EC7B8 + selector);

    R0 = selector;    /* the selector byte, as the original passes it on */
    R1 = target;      /* the original still holds the table entry in r1 */

    GUEST_CALL_ADDR(target);
}

/* inputs: r5 r6 r7 r10 lr -> outputs: r1 r5 r8 r9 r10 r11 r12 */
Next sub_80EC7A6(void) {
    run_ai_attack_handler(R7);
    RETURN_TO_CALLER();
}

/* ── sub_80EC7C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_sub_80EC7C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_ai_clearAttackVar_result_sub_80EC7C0;
/* register form: generated wrapper: ai_clearAttackVar has no typed C interface yet */
static inline call_ai_clearAttackVar_result_sub_80EC7C0 call_ai_clearAttackVar_sub_80EC7C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearAttackVar);
    return (call_ai_clearAttackVar_result_sub_80EC7C0){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3; bool v; } call_object_setDefaultCounterTime_result_sub_80EC7C0;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_sub_80EC7C0 call_object_setDefaultCounterTime_sub_80EC7C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_sub_80EC7C0){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80EC7C0;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80EC7C0 call_object_setFlag1_sub_80EC7C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80EC7C0){ R1, R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_spawnThunderObjectMaybe_80c954c_result;
/* register form: generated wrapper: spawnThunderObjectMaybe_80c954c has no typed C interface yet */
static inline call_spawnThunderObjectMaybe_80c954c_result call_spawnThunderObjectMaybe_80c954c(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawnThunderObjectMaybe_80c954c);
    return (call_spawnThunderObjectMaybe_80c954c_result){ R1, R2, R3, R4, R5, R6 };
}

/* Thunder attack state machine, one step per frame.
 * Step 0 (AttackElement == 0): start the attack animation, clear the attack
 * variables, set the object's flag, and mark the attack as active.
 * Step 1: spawn the thunder objects.
 * Every call: advance the step timer, and mark the hit element once it passes 4.
 * Returns the attack vars pointer (r7), which the original restores. */
static u32 thunder_attack_step(u32 object, u32 attack) {
    if (LD8(attack + oAIAttackVars_AttackElement) == 0) {
        call_object_setAnimation_sub_80EC7C0(0x0E, object);
        call_ai_clearAttackVar_result_sub_80EC7C0 cleared = call_ai_clearAttackVar_sub_80EC7C0(object);
        object = cleared.r5;
        attack = cleared.r7;
        call_object_setDefaultCounterTime_sub_80EC7C0(object);
        call_object_setFlag1_sub_80EC7C0(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        ST8(attack + oAIAttackVars_AttackElement, 4);
        ST16(attack + oAIAttackVars_StepTimer, 0);
    }

    if (LD16(attack + oAIAttackVars_StepTimer) == 1) {
        /* Spawn position: the panel column is offset by the facing direction. */
        u32 direction = call_object_getFrontDirection(object).r0;
        u32 column = direction + LD8(object + oBattleObject_PanelX);
        u32 row = LD8(object + oBattleObject_PanelY);
        u32 initFlag = LD8(attack + oAIAttackVars_InitFlag);
        u32 boost2 = LD32(attack + oAIAttackVars_AttackBoost2);
        u32 damage = LD32(attack + oAIAttackVars_Damage)
                   + LD16(attack + oAIAttackVars_AttackBoost);
        call_spawnThunderObjectMaybe_80c954c(column, row, initFlag,
                                             10u << 16, boost2, object, damage, 0);
    }

    /* Advance the step timer; the hit element is set once it passes 4. */
    s32 stepTimer = (s32)LD16(attack + oAIAttackVars_StepTimer) + 1;
    ST16(attack + oAIAttackVars_StepTimer, stepTimer);
    if (stepTimer > 4)
        ST16(attack + oAIAttackVars_HitElement, 4);

    return attack;
}

/* sub_80EC7C0: r5 = battle object, r7 = attack vars. */
Next sub_80EC7C0(void) {
    R7 = thunder_attack_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80EC81E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80EC81E;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80EC81E call_object_exitAttackState_sub_80EC81E(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80EC81E){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Counts down the attack step timer. When it runs out, detach the attack object
 * from the battle object and leave the attack state. The original leaves r1 and
 * r3 untouched on the early-return path, and the adapter never writes them, so
 * they keep their entry values there; on the exit path the callee wrapper leaves
 * its own r1/r3/r6/r7 results in the guest registers. */
static void attack_step_countdown(u32 battle_obj, u32 r6, u32 attack_vars) {
    /* First step of this attack: arm the timer and set the attack element to 4. */
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x1E);
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
    }

    /* Tick the timer down by one. The timer is a 16-bit value, so a result below
     * zero is stored as 0xFFFF and the exit test below is done on the signed value. */
    s32 timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)timer);
    if (timer >= 0)
        return;

    /* Timer expired: clear the battle object's links to the attack and leave the state. */
    ST32(battle_obj + oBattleObject_RelatedObject1Ptr, 0);
    u32 ai_data = LD32(battle_obj + oBattleObject_AIDataPtr);
    ST32(ai_data + oAIData_TempAttackObjectPtr, 0);
    call_object_exitAttackState_sub_80EC81E(battle_obj, r6, attack_vars);
}

/* sub_80EC81E: r5 = battle object, r6 passed through, r7 = attack vars. */
Next sub_80EC81E(void) {
    attack_step_countdown(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80EC844 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r10; } call_battleObject_applyHPAndHandleSpecial_800E2FC_result;
/* register form: generated wrapper: battleObject_applyHPAndHandleSpecial_800E2FC has no typed C interface yet */
static inline call_battleObject_applyHPAndHandleSpecial_800E2FC_result call_battleObject_applyHPAndHandleSpecial_800E2FC(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_applyHPAndHandleSpecial_800E2FC);
    return (call_battleObject_applyHPAndHandleSpecial_800E2FC_result){ R0, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3; } call_tableAddSaturatedByte_800AB46_result;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result call_tableAddSaturatedByte_800AB46(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80EC844;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80EC844 call_object_exitAttackState_sub_80EC844(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80EC844){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Wind down an AI attack: apply this difficulty tier's amount from the table to the
 * battle object, bump the alliance's saturated counter, then leave the attack state.
 * The original keeps its own r6 and r4 as they were on entry; r6 is overwritten by the
 * first callee before it is read, so it is not an input here. */
static void finish_ai_attack(u32 battleObject, u32 aiVars) {
    /* Table of u16 amounts indexed by difficulty tier (tier * 2 bytes per entry). */
    u32 tier = LD8(aiVars + oAIAttackVars_AiDifficultyTier);
    u32 entryAddr = A_byte_80EC870 + tier * 2;
    u16 amount = LD16(entryAddr);

    /* The callee also takes the table entry address in r4. Its returned r5, r6 and r7
     * are the values the rest of the routine works with. */
    call_battleObject_applyHPAndHandleSpecial_800E2FC_result hit =
        call_battleObject_applyHPAndHandleSpecial_800E2FC(amount, 1, entryAddr, battleObject);
    u32 target = hit.r5;
    u32 attackPos = hit.r6;
    u32 attackVars = hit.r7;

    /* Saturating counter for the target's alliance. */
    u32 alliance = LD8(target + oBattleObject_Alliance);
    call_tableAddSaturatedByte_800AB46(alliance, 5, 1);

    call_object_exitAttackState_sub_80EC844(target, attackPos, attackVars);
}

/* sub_80EC844: inputs r5 (battle object), r7 (AI attack vars); r6 is not read.
 * register form: the callee wrappers leave r4 holding the table entry address, but the
 * original restores the caller's r4 from its saved stack copy, so r4 is put back here. */
Next sub_80EC844(void) {
    u32 callerR4 = R4;
    finish_ai_attack(R5, R7);
    R4 = callerR4;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStateDispatch_80EC884 ── */
/* The disassembly names the mode byte at offset 0 of the AI attack-vars block
 * oAIAttackVars_Unk_00_sub_80EC884; the shared header only carries the later fields, so
 * supply the offset-0 name here if it is missing. */
enum { oAIAttackVars_Unk_00_sub_80EC884 = 0 };

/* battle_aiAttackStateDispatch_80EC884 (r7 = AI attack-vars block):
 * Trampoline that dispatches to one of the AI attack-state handlers based on
 * the mode byte at oAIAttackVars_Unk_00_sub_80EC884, then returns straight to our caller.
 * The handler is entered with r0 = mode byte and r1 = its own table entry
 * (the thumb entry address loaded from off_80EC898), exactly as the original's
 * "ldr r1, [r1,r0]; mov lr, pc; bx r1; pop {pc}" tail-call leaves things:
 * whatever registers and condition flags the handler leaves behind become
 * this function's outputs. Only mode values 0 and 1 are valid; the jump
 * table has two entries. */
Next battle_aiAttackStateDispatch_80EC884(void) {
    u32 mode = LD8(R7 + oAIAttackVars_Unk_00_sub_80EC884);

    /* The handler also receives the table word (its own thumb entry address)
     * in r1, as the original's ldr r1, [r1, r0] leaves it there. */
    R0 = mode;
    R1 = LD32(A_off_80EC898 + mode);

    if (mode == 0)
        GUEST_CALL(sub_80EC8A0);
    else
        GUEST_CALL(ai_attackTickDelayTimer_80EC90E);

    RETURN_TO_CALLER();
}

/* ── sub_80EC8A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_sub_80EC8A0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3; bool v; } call_object_setDefaultCounterTime_result_sub_80EC8A0;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_sub_80EC8A0 call_object_setDefaultCounterTime_sub_80EC8A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_sub_80EC8A0){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_80EC8A0;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80EC8A0 call_object_setFlag1_sub_80EC8A0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80EC8A0){ R2 };
}

typedef struct { u32 r0, r1; } call_ai_getAttackVariant_result;
/* register form: generated wrapper: ai_getAttackVariant has no typed C interface yet */
static inline call_ai_getAttackVariant_result call_ai_getAttackVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_getAttackVariant);
    return (call_ai_getAttackVariant_result){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EC8A0;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EC8A0 call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80EC8A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EC8A0){ R1, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80EC8A0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80EC8A0 call_PlaySoundEffect_sub_80EC8A0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80EC8A0){ R1, R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80EC8A0;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80EC8A0 call_object_getFrontDirection_sub_80EC8A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80EC8A0){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_battle_SpawnAndInitObjectType3_80C4FFE_result;
/* register form: generated wrapper: battle_SpawnAndInitObjectType3_80C4FFE has no typed C interface yet */
static inline call_battle_SpawnAndInitObjectType3_80C4FFE_result call_battle_SpawnAndInitObjectType3_80C4FFE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_SpawnAndInitObjectType3_80C4FFE);
    return (call_battle_SpawnAndInitObjectType3_80C4FFE_result){ R1, R2, R3, R5, R6, R7 };
}

/* Registers that the attack step leaves behind for the caller: r1 and r3. */
typedef struct {
    u32 r1;
    u32 r3;
} AIAttackRegs;

/* Attack not started yet (AttackElement == 0): play the windup, spawn the
 * attack object and sound effect, and mark the attack as in progress.
 * r1/r3 are the values left by the last callee, as the original leaves them. */
static AIAttackRegs start_attack(u32 obj, u32 vars) {
    call_object_setAnimation_sub_80EC8A0(9, obj);
    call_object_setDefaultCounterTime_result_sub_80EC8A0 counter = call_object_setDefaultCounterTime_sub_80EC8A0(obj);
    ST16(vars + oAIAttackVars_StepTimer, 0);

    call_object_setFlag1_result_sub_80EC8A0 flag = call_object_setFlag1_sub_80EC8A0(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);

    call_ai_getAttackVariant_result variant = call_ai_getAttackVariant(obj);
    u32 spawnId = (variant.r0 << 8) + 0x13;
    u32 spawnVars = LD32(obj + oBattleObject_AIDataPtr) + 0x68;
    call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EC8A0 spawned =
        call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80EC8A0(variant.r0, variant.r1, flag.r2,
                                                   counter.r3, spawnId, obj, spawnVars);

    call_PlaySoundEffect_result_sub_80EC8A0 sound = call_PlaySoundEffect_sub_80EC8A0(0xAF, spawned.r2);

    ST8(vars + oAIAttackVars_AttackElement, 4);
    return (AIAttackRegs){ sound.r1, sound.r3 };
}

/* Attack already in progress: on step 5 spawn the hitbox object, then advance
 * the step timer and set HitElement when it reaches 10.
 * r1 and r3 pass through unchanged unless the hitbox is spawned. */
static AIAttackRegs advance_attack(u32 r1_in, u32 r3_in, u32 obj, u32 vars) {
    AIAttackRegs out = { r1_in, r3_in };

    if (LD16(vars + oAIAttackVars_StepTimer) == 5) {
        call_object_getFrontDirection_result_sub_80EC8A0 front = call_object_getFrontDirection_sub_80EC8A0(obj);
        u32 panelX = LD8(obj + oBattleObject_PanelX);
        u32 panelY = LD8(obj + oBattleObject_PanelY);
        u32 boost2 = LD32(vars + oAIAttackVars_AttackBoost2);
        u32 damage = LD32(vars + oAIAttackVars_Damage);
        u32 boost = LD16(vars + oAIAttackVars_AttackBoost);

        call_battle_SpawnAndInitObjectType3_80C4FFE_result hitbox =
            call_battle_SpawnAndInitObjectType3_80C4FFE(front.r0 + panelX, panelY, boost,
                                                        0x18u << 16, boost2, obj,
                                                        damage + boost);
        out.r1 = hitbox.r1;
        out.r3 = hitbox.r3;
    }

    u32 timer = LD16(vars + oAIAttackVars_StepTimer) + 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);
    if (timer == 10)
        ST16(vars + oAIAttackVars_HitElement, 4);

    return out;
}

/* r1_in/r3_in: entry r1/r3; obj: battle object (r5); vars: AI attack vars (r7). */
static AIAttackRegs ai_attack_step_sub_80EC8A0(u32 r1_in, u32 r3_in, u32 obj, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0)
        return start_attack(obj, vars);
    return advance_attack(r1_in, r3_in, obj, vars);
}

/* sub_80EC8A0: adapter. R1 is read so it can be passed through when the
 * original leaves it unchanged. Flags are clobbered, so none are set.
 * register form: the spawn wrappers overwrite the argument registers r4 and r7
 * with their arguments; the original restores them with pop {r4,r7,pc}, so they
 * are saved on entry and written back here. */
Next sub_80EC8A0(void) {
    u32 savedR4 = R4, savedR7 = R7;
    AIAttackRegs out = ai_attack_step_sub_80EC8A0(R1, R3, R5, R7);
    R1 = out.r1;
    R3 = out.r3;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackTickDelayTimer_80EC90E ── */
/* ai_attackTickDelayTimer_80EC90E(r5 = battle object, r7 = AI attack vars):
 * Countdown for a delayed AI attack. On the first tick it starts a 10-frame
 * timer and marks the attack as pending; once the timer runs out it detaches
 * the related object, clears the AI data flag and leaves the attack state.
 * Flags and r0 reflect the decremented timer when it is still positive. */
Next ai_attackTickDelayTimer_80EC90E(void) {
    /* First activation: initialize the timer and its state byte. */
    if (LD8(R7 + 1 /* oAIAttackVars_AttackElement */) == 0) {
        ST16(R7 + oAIAttackVars_StepTimer, 10);
        ST8(R7 + 1, 4);
    }

    u32 timer = LD16(R7 + oAIAttackVars_StepTimer);
    SET_FLAGS_CMP(timer, 1); /* flags of SUBS timer, #1 */
    timer = timer - 1;
    ST16(R7 + oAIAttackVars_StepTimer, timer);

    if ((s32)timer >= 0) {
        R0 = timer;
        RETURN_TO_CALLER();
    }

    /* Timer expired: detach the object we were tracking and exit. */
    ST32(R5 + oBattleObject_RelatedObject1Ptr, 0);
    u32 aiData = LD32(R5 + oBattleObject_AIDataPtr);
    ST32(aiData + oAIData_TempAttackObjectPtr, 0);

    R0 = 0;
    R1 = aiData;
    GUEST_CALL(object_exitAttackState);

    RETURN_TO_CALLER();
}

/* ── ai_getAttackVariant ── */
/* Read the attack variant for an AI-driven battle object.
 * The variant is the byte at table[AIIndex], where the table is the
 * one at A_off_80EC944. Returns the variant and the table address. */
typedef struct {
    u32 variant;
    u32 table;
} AttackVariantResult;

static AttackVariantResult read_attack_variant(u32 battleObject) {
    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    u32 aiIndex = LD8(aiData + oAIData_AIIndex);
    u32 table = A_off_80EC944;

    AttackVariantResult result;
    result.variant = LD8(table + aiIndex);
    result.table = table;
    return result;
}

/* ai_getAttackVariant: inputs r5 (battle object), outputs r0 (variant), r1 (table address) */
Next ai_getAttackVariant(void) {
    AttackVariantResult result = read_attack_variant(R5);
    R0 = result.variant;
    R1 = result.table;
    RETURN_TO_CALLER();
}

/* ── sub_80EC960 ── */
/* AI attack state-machine dispatcher (sub_80EC960).
 *
 * Reads the attack state byte from the AI attack vars block, uses it as a
 * raw byte offset into the two-entry jump table at off_80EC974, and calls
 * the handler it finds there with r0 = state byte.  Everything the caller
 * cares about (r1, r5, r8..r12) is simply whatever the handler leaves
 * behind, so the call flows straight through. */

/* register form: the handler target is computed at runtime by indexing the
 * jump table with the state byte, so no compile-time function name can be
 * used and no generated wrapper covers this call site. */
static void call_attack_handler_sub_80EC960(u32 handler, u32 state) {
    R0 = state;         /* handler argument: current attack state */
    R1 = handler;       /* the original enters the callee with r1 = table word */
    GUEST_CALL_ADDR(handler);
}

/* One step of the AI attack: pick and run the handler for the state byte.
 * Note the table is indexed by the byte itself, not scaled by 4. */
static void run_ai_attack_step_sub_80EC960(u32 attack_vars) {
    u32 state   = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EC974 + state);
    call_attack_handler_sub_80EC960(handler, state);
}

/* sub_80EC960(r7 = AI attack vars block)
 * inputs: r2 r5 r6 r7 r10 lr; outputs: r1 r5 r8 r9 r10 r11 r12 (from callee) */
Next sub_80EC960(void) {
    run_ai_attack_step_sub_80EC960(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickTimerAndExitWhenDone_80ECA0C ── */
/* aiAttack_tickTimerAndExitWhenDone_80ECA0C: tick down the AI attack timer in the object's AIAttackVars.
 * When the counter (oAIAttackVars_StepTimer) drops below zero, leave the attack
 * state. Flags reflect the decrement (SUBS r0, #1) when the callee is not
 * taken; otherwise whatever object_exitAttackState leaves is fine. */
Next aiAttack_tickTimerAndExitWhenDone_80ECA0C(void) {
    u32 count = LD16(R7 + oAIAttackVars_StepTimer);
    u32 remaining = count - 1;

    SET_FLAGS_CMP(count, 1);
    ST16(R7 + oAIAttackVars_StepTimer, (u16)remaining);
    R0 = remaining;

    if ((s32)remaining < 0)
        GUEST_CALL(object_exitAttackState);

    RETURN_TO_CALLER();
}

/* ── sub_80ECA34 ── */
/* register form: an indirect call through a code address loaded from a table
 * (mov lr, pc; bx r1). The original pushes the caller's lr, calls the handler with
 * r0 = hit element and r1 = handler address, then pops the saved return address into pc.
 * Here the push and pop go through the same stack slot, and LR is restored to the
 * popped value so the adapter can return to the original caller. */
static void call_hit_handler_sub_80ECA34(u32 hit_element, u32 handler, u32 caller_lr) {
    SP -= 4;
    ST32(SP, caller_lr);
    R0 = hit_element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    LR = LD32(SP);
    SP += 4;
}

/* Dispatch on the attack's hit element: the byte at oAIAttackVars_HitElement is used
 * as a byte offset into a two-entry table of handler addresses, and that handler runs. */
static void dispatch_hit_element(u32 ai_vars, u32 caller_lr) {
    u32 hit_element = LD8(ai_vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80ECA48 + hit_element);
    call_hit_handler_sub_80ECA34(hit_element, handler, caller_lr);
}

/* sub_80ECA34(r7 = AI attack vars, lr = caller's return address).
 * The handler's results (r1, r3-r12) are left in place by the call. */
Next sub_80ECA34(void) {
    dispatch_hit_element(R7, LR);
    RETURN_TO_CALLER();
}

/* ── sub_80ECA50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_sub_80EB562_result;
/* register form: generated wrapper: ai_clearAttackVar has no typed C interface yet */
static inline call_sub_80EB562_result call_sub_80EB562(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearAttackVar);
    return (call_sub_80EB562_result){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r1, r2, r3; } call_object_setDefaultCounterTime_result;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result call_object_setDefaultCounterTime(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80ECA50;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80ECA50 call_PlaySoundEffect_sub_80ECA50(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80ECA50){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80ECA50;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80ECA50 call_object_getFrontDirection_sub_80ECA50(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80ECA50){ R0 };
}

typedef struct { u32 r1, r5, r7; } call_sub_80C9184_result;
/* register form: generated wrapper: sub_80C9184 has no typed C interface yet */
static inline call_sub_80C9184_result call_sub_80C9184(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(sub_80C9184);
    return (call_sub_80C9184_result){ R1, R5, R7 };
}

/* sub_80ECA50: AI buster-shot attack sequence.
 * State machine: on first call it starts the fire animation and seeds a frame timer;
 * on the next call (timer == 1) it plays the impact sound and spawns the damage
 * projectile; every call advances the small timer and caps the parent state word. */

struct sub_80ECA50_result {
    u32 r1, r5, r7, r8, r9, r10;
};

static struct sub_80ECA50_result buster_shot_attack(u32 r1, u32 r2, u32 r5,
                                                   u32 r7, u32 r8, u32 r9, u32 r10) {
    struct sub_80ECA50_result res;

    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        /* First entry: begin fire animation, init the counter, seed timer to 0. */
        call_object_setAnimation(0xE, r5);

        call_sub_80EB562_result eb = call_sub_80EB562(r5);
        r5 = eb.r5;
        r7 = eb.r7;   /* r7 may differ; every later [r7,#…] uses it */

        call_object_setDefaultCounterTime_result cd =
            call_object_setDefaultCounterTime(r5);

        ST8(r7 + oAIAttackVars_AttackElement, 4);
        ST16(r7 + oAIAttackVars_StepTimer, 0);

        res.r1  = cd.r1;
        res.r5  = r5;
        res.r7  = r7;
        res.r8  = eb.r8;
        res.r9  = eb.r9;
        res.r10 = r10;
    } else if (LD16(r7 + oAIAttackVars_StepTimer) == 1) {
        /* Frame 1 of the timer: fire the buster sound and projectile. */
        call_PlaySoundEffect_result_sub_80ECA50 ps = call_PlaySoundEffect_sub_80ECA50(SOUND_BUSTER_6A, r2);
        r5 = ps.r5;
        r7 = ps.r7;

        call_object_getFrontDirection_result_sub_80ECA50 fd = call_object_getFrontDirection_sub_80ECA50(r5);
        /* fd.r1 is discarded: sub_80C9184 gets panel-Y instead. */

        u32 unk_0c   = LD32(r7 + oAIAttackVars_AttackBoost2);
        u32 boost    = LD16(r7 + oAIAttackVars_AttackBoost);
        u32 damage   = LD32(r7 + oAIAttackVars_Damage) + boost;
        u32 unk_02   = LD8(r7  + oAIAttackVars_InitFlag);
        u32 panel_x  = LD8(r5  + oBattleObject_PanelX);
        u32 panel_y  = LD8(r5  + oBattleObject_PanelY);

        call_sub_80C9184_result c91 = call_sub_80C9184(
            fd.r0 + panel_x, panel_y, unk_02, 0, unk_0c, damage);

        res.r1  = c91.r1;
        res.r5  = c91.r5;
        res.r7  = c91.r7;
        res.r8  = r8;
        res.r9  = r9;
        res.r10 = ps.r10;
    } else {
        /* Neither init nor projectile frame: everything passes through. */
        res.r1  = r1;
        res.r5  = r5;
        res.r7  = r7;
        res.r8  = r8;
        res.r9  = r9;
        res.r10 = r10;
    }

    /* Advance the per-attack frame timer; once past 4, signal completion. */
    u32 t = (u32)((s32)LD16(res.r7 + oAIAttackVars_StepTimer) + 1);
    ST16(res.r7 + oAIAttackVars_StepTimer, t);
    if ((s32)t > 4)
        ST16(res.r7 + oAIAttackVars_HitElement, 4);

    return res;
}

Next sub_80ECA50(void) {
    struct sub_80ECA50_result res = buster_shot_attack(R1, R2, R5, R7, R8, R9, R10);
    R1  = res.r1;
    R5  = res.r5;
    R7  = res.r7;
    R8  = res.r8;
    R9  = res.r9;
    R10 = res.r10;
    RETURN_TO_CALLER();
}

/* ── sub_80ECAA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80ECAA4;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80ECAA4 call_object_exitAttackState_sub_80ECAA4(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80ECAA4){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame step of an AI attack. Once the attack element is set up, count the
 * step timer down. When it runs out, detach the attack from the object and
 * leave the attack state. The exit call sets r1 r3 r6 r7 on that path; on the
 * fast path this function touches only memory. */
static void tick_attack_step(u32 object, u32 attack_arg, u32 attack_vars) {
    /* First frame of the attack: start the timer and set the element phase. */
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST16(attack_vars + oAIAttackVars_StepTimer, 10);
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
    }

    /* Count the timer down. The original branches on the sign of (timer - 1),
     * which is negative only when the timer was already 0. */
    u16 timer = LD16(attack_vars + oAIAttackVars_StepTimer);
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)(timer - 1));
    if (timer != 0)
        return;

    /* Timer expired: clear the object's links to this attack and exit the attack state. */
    ST32(object + oBattleObject_RelatedObject1Ptr, 0);
    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);
    ST32(ai_data + oAIData_TempAttackObjectPtr, 0);
    call_object_exitAttackState_sub_80ECAA4(object, attack_arg, attack_vars);
}

/* sub_80ECAA4(r5 = object, r6 = attack arg, r7 = attack vars) */
Next sub_80ECAA4(void) {
    tick_attack_step(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── bubbleShotAttack_80ECBB0 ── */
/* bubbleShotAttack_80ECBB0 — trampoline for the "bubble shot" AI attack.
 *
 * This routine only selects a follow-up handler based on the element the
 * attack last hit (the HitElement byte in the AI attack vars) and tail-calls
 * it with r0 = that element and r1 = the selected handler address. The
 * handler runs and returns straight to bubbleShotAttack's caller, leaving
 * its results in r1, r5 and r8-r12.
 *
 * Handler table at off_80ECBC4, indexed by the HitElement byte:
 *   +0 -> ai_attackFrontStrikeStep   (struck an enemy: step in and strike)
 *   +4 -> ai_attackHoldTimeoutUpdate (attack timed out while holding the shot)
 */

/* Helper for the one call no wrapper covers: the jump through the table word.
 * The original enters the handler with r0 = HitElement and r1 = handler
 * address; every other register (r2 r3 r5 r6 r7 r10) passes through as it
 * was on entry, and the handler's register results stay in place. */
static void call_hit_element_handler_bubbleShotAttack_80ECBB0(u32 element, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = element; /* ldrb r0, [r7, #oAIAttackVars_HitElement] before the branch */
    R1 = handler; /* ldr r1, [table, r0] gives the Thumb handler address */
    GUEST_CALL_ADDR(handler);
}

/* Look up the follow-up handler for the element that was hit and jump to it.
 * attackVars (r7 in the original) points at the AI attack vars; the handler
 * receives the untouched r2/r3/r5/r6/r10 and leaves its results in the
 * output registers for bubbleShotAttack's caller. */
static void dispatch_hit_element_handler(u32 attackVars) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80ECBC4 + element);
    call_hit_element_handler_bubbleShotAttack_80ECBB0(element, handler);
}

Next bubbleShotAttack_80ECBB0(void) {
    dispatch_hit_element_handler(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontStrikeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_attackFrontStrikeStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r2, r3; } call_object_setDefaultCounterTime_result_ai_attackFrontStrikeStep;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_ai_attackFrontStrikeStep call_object_setDefaultCounterTime_ai_attackFrontStrikeStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_ai_attackFrontStrikeStep){ R2, R3 };
}

/* register form: generated wrapper: battle_getAIHandlerSlot_80ECC86 has no typed C interface yet */
static inline u32 call_sub_80ECC86(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAIHandlerSlot_80ECC86);
    return R0;
}

typedef struct { u32 r3, r4, r5, r6; bool v; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result call_spawn_t1_0x5_tempAttackObject_80B8E30(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result){ R3, R4, R5, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackFrontStrikeStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackFrontStrikeStep call_object_setFlag1_ai_attackFrontStrikeStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackFrontStrikeStep){ R1, R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ai_attackFrontStrikeStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_attackFrontStrikeStep call_PlaySoundEffect_ai_attackFrontStrikeStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_attackFrontStrikeStep){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackFrontStrikeStep;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackFrontStrikeStep call_object_getFrontDirection_ai_attackFrontStrikeStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackFrontStrikeStep){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_spawn_t3_0x12_80C6ADA_result;
/* register form: generated wrapper: spawn_t3_0x12_80C6ADA has no typed C interface yet */
static inline call_spawn_t3_0x12_80C6ADA_result call_spawn_t3_0x12_80C6ADA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(spawn_t3_0x12_80C6ADA);
    return (call_spawn_t3_0x12_80C6ADA_result){ R1, R2, R3, R5, R7 };
}

/* AI front-strike step:
 * First invocation (AttackElement==0): spawn the attack object, set element flag,
 * zero the step timer → returns after a 1-frame hold.
 * Subsequent invocations (timer > 1): increment hit counter, play sound,
 * spawn the damage projectile. */

#define SOUND_FRONT_STRIKE    0xAF
#define ANIM_FRONT_STRIKE     0xB
#define ELEMENT_FRONT         4
#define HIT_COUNTER_OFFSET    0x10
#define OBJECT_FLAGS_UNK_BIT_22_BIT_ai_attackFrontStrikeStep  22

typedef struct {
    u32 r1;
} FrontStrikeResult;

static FrontStrikeResult front_strike_step(u32 battleObj, u32 aiVars,
                                           u32 r1_in, u32 r2_in)
{
    if (LD8(aiVars + oAIAttackVars_AttackElement) == 0) {
        /* Setup phase: configure animation, counter, and temp attack object */
        call_object_setAnimation_ai_attackFrontStrikeStep(ANIM_FRONT_STRIKE, battleObj);
        call_object_setDefaultCounterTime_result_ai_attackFrontStrikeStep counter =
            call_object_setDefaultCounterTime_ai_attackFrontStrikeStep(battleObj);

        u32 attackParam = call_sub_80ECC86(battleObj) << 8;
        u32 tier = LD8(aiVars + oAIAttackVars_AiDifficultyTier);
        attackParam += LD8(A_dword_80ECC54 + tier);

        u32 objRef = LD32(battleObj + oBattleObject_AIDataPtr)
                     + oAIData_TempAttackObjectPtr;

        /* register form: spawn_t1 takes R7 as argument and may clobber it;
         * the original preserves R7 across this call via push {r7}/pop {r7} */
        u32 saved_r7 = R7;
        call_spawn_t1_0x5_tempAttackObject_80B8E30(
            attackParam, A_dword_80ECC54,
            counter.r2, counter.r3,
            attackParam, battleObj, objRef);
        R7 = saved_r7;

        r1_in = call_object_setFlag1_ai_attackFrontStrikeStep(1u << OBJECT_FLAGS_UNK_BIT_22_BIT_ai_attackFrontStrikeStep,
                                     battleObj).r1;

        ST8(aiVars + oAIAttackVars_AttackElement, ELEMENT_FRONT);
        ST16(aiVars + oAIAttackVars_StepTimer, 0);
    }

    /* Advance per-step timer (runs every invocation) */
    u32 timer = LD16(aiVars + oAIAttackVars_StepTimer) + 1;
    ST16(aiVars + oAIAttackVars_StepTimer, timer);

    if ((s32)timer <= 1) {
        /* 1-frame hold after setup, or wraparound edge: return current r1 */
        return (FrontStrikeResult){ .r1 = r1_in };
    }

    /* Attack frame: increment hit counter, play sound, spawn damage projectile */
    u32 tempObj = LD32(LD32(battleObj + oBattleObject_AIDataPtr)
                       + oAIData_TempAttackObjectPtr);
    ST8(tempObj + HIT_COUNTER_OFFSET, LD8(tempObj + HIT_COUNTER_OFFSET) + 1);

    call_PlaySoundEffect_ai_attackFrontStrikeStep(SOUND_FRONT_STRIKE, r2_in);

    u32 dir = call_object_getFrontDirection_ai_attackFrontStrikeStep(battleObj).r0;
    u32 targetX = dir + LD8(battleObj + oBattleObject_PanelX);

    u32 tier2 = LD8(aiVars + oAIAttackVars_AiDifficultyTier);
    u32 speedShift = LD8(A_dword_80ECC5C + tier2) << 16;

    u32 panelY = LD8(battleObj + oBattleObject_PanelY);
    u32 boost2 = LD32(aiVars + oAIAttackVars_AttackBoost2);
    u32 damage = LD32(aiVars + oAIAttackVars_Damage)
                 + LD16(aiVars + oAIAttackVars_AttackBoost);
    u32 initFlag = LD8(aiVars + oAIAttackVars_InitFlag);

    u32 r1_out = call_spawn_t3_0x12_80C6ADA(
        targetX, panelY, initFlag, speedShift,
        boost2, battleObj, damage).r1;

    ST16(aiVars + oAIAttackVars_HitElement, ELEMENT_FRONT);

    return (FrontStrikeResult){ .r1 = r1_out };
}

/* ai_attackFrontStrikeStep(r2, r3, r5=battleObj, r7=aiVars, r10, lr) -> r1 */
Next ai_attackFrontStrikeStep(void) {
    R1 = front_strike_step(R5, R7, R1, R2).r1;
    RETURN_TO_CALLER();
}

/* ── ai_attackHoldTimeoutUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackHoldTimeoutUpdate;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackHoldTimeoutUpdate call_object_exitAttackState_ai_attackHoldTimeoutUpdate(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackHoldTimeoutUpdate){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_attackHoldTimeoutUpdate: per-frame timeout for the AI's held-attack state.
 * r5 = battle object, r6 = pass-through argument for object_exitAttackState,
 * r7 = this attack's variable block.
 * Returns the r1 value the original leaves for its caller: on the early path
 * it is untouched (passed through), after the exit-state call it is whatever
 * object_exitAttackState left there. */
static u32 attackHoldTimeoutUpdate(u32 r1_in, u32 battleObject, u32 r6, u32 attackVars) {
    /* First tick of the attack: no element assigned yet, so start a
     * 20-frame hold and mark the attack as element 4. */
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        ST16(attackVars + oAIAttackVars_StepTimer, 0x14);
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
    }

    /* Count the hold down; while frames remain, nothing else happens. */
    u32 timer = LD16(attackVars + oAIAttackVars_StepTimer);
    timer -= 1;
    ST16(attackVars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer >= 0)
        return r1_in;   /* hold still active */

    /* Hold expired: drop the temporary attack object and leave the attack state. */
    ST32(battleObject + oBattleObject_RelatedObject1Ptr, 0);
    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    ST32(aiData + oAIData_TempAttackObjectPtr, 0);

    call_object_exitAttackState_result_ai_attackHoldTimeoutUpdate result =
        call_object_exitAttackState_ai_attackHoldTimeoutUpdate(battleObject, r6, attackVars);
    return result.r1;
}

Next ai_attackHoldTimeoutUpdate(void) {
    R1 = attackHoldTimeoutUpdate(R1, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_getAIHandlerSlot_80ECC86 ── */
/* Map a battle object's AI index to its AI behavior slot.
 * Reads the object's AI data pointer, takes the AI index from it, and looks the
 * index up in a small table (0 = no special AI, 2 = custom AI handler).
 * Returns the table byte in r0; lr is the return address and r5 the object. */

/* AI index -> handler slot table at 0x080ECC94 */
#define AI_SLOT_TABLE A_off_80ECC94

static u32 ai_index_to_slot(u32 battle_object) {
    u32 ai_data = LD32(battle_object + oBattleObject_AIDataPtr);
    u32 ai_index = LD8(ai_data + oAIData_AIIndex);
    return LD8(AI_SLOT_TABLE + ai_index);
}

Next battle_getAIHandlerSlot_80ECC86(void) {
    R0 = ai_index_to_slot(R5);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchElementSlashAttack ── */
/* Call one slash-attack handler through its address, with r0 and r1 as the
 * original leaves them at the call (table offset and handler address). */
static void call_slash_handler(u32 tableOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = tableOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the slash-attack routine selected by the attack's HitElement byte.
 * The byte is a byte offset into the handler table:
 *   0 = ai_walkSlashAttackStep, 4 = ai_attackObjectTimerUpdate. */
static void dispatch_element_slash_attack(u32 attackVars) {
    u32 tableOffset = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80ECE10 + tableOffset);

    call_slash_handler(tableOffset, handler);
}

/* ai_dispatchElementSlashAttack(r7 = AI attack vars; r5, r6, r10 pass to the handler) */
Next ai_dispatchElementSlashAttack(void) {
    dispatch_element_slash_attack(R7);
    RETURN_TO_CALLER();
}

/* ── ai_walkSlashAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_walkSlashAttackStep call_object_getFrontDirection_ai_walkSlashAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_walkSlashAttackStep){ R0 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_walkSlashAttackStep call_GetAllianceDependentPanelParamArgs_ai_walkSlashAttackStep(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_walkSlashAttackStep){ R2, R3 };
}

typedef struct { u32 r0, r3, r4, r5; } call_object_checkPanelParameters_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_ai_walkSlashAttackStep call_object_checkPanelParameters_ai_walkSlashAttackStep(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_ai_walkSlashAttackStep){ R0, R3, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_ai_spawnAttackHitboxAtPanel_result;
/* register form: generated wrapper: ai_spawnAttackHitboxAtPanel has no typed C interface yet */
static inline call_ai_spawnAttackHitboxAtPanel_result call_ai_spawnAttackHitboxAtPanel(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_spawnAttackHitboxAtPanel);
    return (call_ai_spawnAttackHitboxAtPanel_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; } call_object_setDefaultCounterTime_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_ai_walkSlashAttackStep call_object_setDefaultCounterTime_ai_walkSlashAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_ai_walkSlashAttackStep){ R0, R1, R2, R3 };
}

typedef struct { u32 r3, r4, r5, r6; bool v; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_ai_walkSlashAttackStep call_spawn_t1_0x5_tempAttackObject_80B8E30_ai_walkSlashAttackStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_ai_walkSlashAttackStep){ R3, R4, R5, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_walkSlashAttackStep call_object_setFlag1_ai_walkSlashAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_walkSlashAttackStep){ R1, R2 };
}

typedef struct { u32 r2, r3, r5, r7, r10; } call_PlaySoundEffect_result_ai_walkSlashAttackStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_walkSlashAttackStep call_PlaySoundEffect_ai_walkSlashAttackStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_walkSlashAttackStep){ R2, R3, R5, R7, R10 };
}

#define WALK_SLASH_ANIM          0x0A
#define WALK_SLASH_SWING_FRAMES  0x18
#define WALK_SLASH_SFX           0x18A
#define WALK_SLASH_STARTED       4
#define WALK_SLASH_EFFECT_KIND   0x17

typedef struct {
    u32 r1, r3;
} WalkSlashRegs;

/* Spawn a hitbox on each panel ahead of the attacker that passes the panel check,
 * stopping at the first one that fails. The value passed with each hitbox drops
 * by 4 per panel (0x10, 0x0C, ...). */
static void spawn_hitboxes_ahead(u32 object, u32 attack_vars) {
    u32 direction = call_object_getFrontDirection_ai_walkSlashAttackStep(object).r0;
    u32 panel_x = LD8(object + oBattleObject_PanelX);
    u32 panel_y = LD8(object + oBattleObject_PanelY);
    u32 hit_param = 0x14;

    for (;;) {
        panel_x += direction;
        hit_param -= 4;

        call_GetAllianceDependentPanelParamArgs_result_ai_walkSlashAttackStep params =
            call_GetAllianceDependentPanelParamArgs_ai_walkSlashAttackStep(A_byte_80ECEAC, object);
        if (call_object_checkPanelParameters_ai_walkSlashAttackStep(panel_x, panel_y, params.r2, params.r3).r0 == 0)
            break;

        call_ai_spawnAttackHitboxAtPanel(panel_x, panel_y, hit_param, object, attack_vars);
    }
}

/* register form: the spawn takes arguments in r4 and r7, which this function's
 * callers expect to be preserved, so they are saved and restored around the call.
 * Returns the r3 left by the spawn. */
static u32 spawn_slash_effect(u32 r0, u32 r1, u32 r2, u32 r3, u32 object, u32 effect_slot) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    u32 result_r3 = call_spawn_t1_0x5_tempAttackObject_80B8E30_ai_walkSlashAttackStep(
        r0, r1, r2, r3, WALK_SLASH_EFFECT_KIND, object, effect_slot).r3;
    R4 = saved_r4;
    R7 = saved_r7;
    return result_r3;
}

/* One frame of the walking slash attack. The first frame sets up the hitboxes and
 * the slash effect object; once the step timer reaches the swing time, the attacker's
 * own panel is hit as well.
 * r1 and r3 are returned unchanged on frames that make no calls. */
static WalkSlashRegs walk_slash_attack_step(u32 object, u32 attack_vars, u32 r1, u32 r3) {
    WalkSlashRegs regs = { r1, r3 };

    /* AttackElement doubles as the "already set up" marker */
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        u32 boost = LD16(attack_vars + oAIAttackVars_AttackBoost);
        u32 damage = LD32(attack_vars + oAIAttackVars_Damage) + boost;
        ST32(attack_vars + oAIAttackVars_Damage, damage);

        spawn_hitboxes_ahead(object, attack_vars);

        ST8(object + oBattleObject_CurAnim, WALK_SLASH_ANIM);
        call_object_setDefaultCounterTime_result_ai_walkSlashAttackStep counter =
            call_object_setDefaultCounterTime_ai_walkSlashAttackStep(object);

        /* the effect object's pointer is kept in the attacker's AI data */
        u32 effect_slot = LD32(object + oBattleObject_AIDataPtr) + 0x68;
        regs.r3 = spawn_slash_effect(counter.r0, counter.r1, counter.r2, counter.r3,
                                     object, effect_slot);

        regs.r1 = call_object_setFlag1_ai_walkSlashAttackStep(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).r1;

        ST16(attack_vars + oAIAttackVars_StepTimer, 0);
        ST8(attack_vars + oAIAttackVars_AttackElement, WALK_SLASH_STARTED);
    }

    u32 timer = LD16(attack_vars + oAIAttackVars_StepTimer) + 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer < WALK_SLASH_SWING_FRAMES)
        return regs;

    u32 panel_x = LD8(object + oBattleObject_PanelX);
    u32 panel_y = LD8(object + oBattleObject_PanelY);
    call_ai_spawnAttackHitboxAtPanel_result hitbox =
        call_ai_spawnAttackHitboxAtPanel(panel_x, panel_y, 0, object, attack_vars);
    regs.r3 = call_PlaySoundEffect_ai_walkSlashAttackStep(WALK_SLASH_SFX, hitbox.r2).r3;

    /* advance the effect object's state byte */
    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);
    u32 effect = LD32(ai_data + oAIData_TempAttackObjectPtr);
    regs.r1 = LD8(effect + 0x10) + 1;
    ST8(effect + 0x10, regs.r1);

    ST16(attack_vars + oAIAttackVars_HitElement, 4);
    return regs;
}

/* ai_walkSlashAttackStep(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next ai_walkSlashAttackStep(void) {
    WalkSlashRegs regs = walk_slash_attack_step(R5, R7, R1, R3);
    R1 = regs.r1;
    R3 = regs.r3;
    RETURN_TO_CALLER();
}

/* ── ai_attackObjectTimerUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackObjectTimerUpdate;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackObjectTimerUpdate call_object_exitAttackState_ai_attackObjectTimerUpdate(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackObjectTimerUpdate){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_attackObjectTimerUpdate: 080ECEBC-080ECF00 THUMB, bn6f asm31.s:119955
 *
 * Attack state machine for an attack object. Element 0 starts the wind-up
 * (timer 15, element 1). Element 1 waits for the attack's frame flag 0x80,
 * then counts one hit on the temp attack object and moves to element 2.
 * The step timer counts down every frame; when it runs out, the battle
 * object leaves its attack state.
 *
 * r1 is returned as the value the original leaves in it: the entry value,
 * 0x80 (flag not set), the incremented hit byte, or the callee's r1 on exit. */
static u32 ai_attack_timer_update(u32 battle_obj, u32 exit_r6, u32 attack_vars, u32 entry_r1) {
    u32 r1 = entry_r1;
    u8 element = LD8(attack_vars + oAIAttackVars_AttackElement);

    if (element == 1) {
        /* Wait for the attack's frame flag 0x80 before counting a hit. */
        u32 frame_flags = call_sprite_getFrameParameters(battle_obj).r0;
        r1 = 0x80;
        if (frame_flags & 0x80) {
            u32 ai_data = LD32(battle_obj + oBattleObject_AIDataPtr);
            u32 temp_obj = LD32(ai_data + oAIData_TempAttackObjectPtr);
            r1 = LD8(temp_obj + 0x10) + 1;      /* count one hit */
            ST8(temp_obj + 0x10, (u8)r1);
            ST8(attack_vars + oAIAttackVars_AttackElement, 2);
        }
    } else if (element != 2) {
        /* Start the wind-up: 15-frame timer, then wait for the flag. */
        ST16(attack_vars + oAIAttackVars_StepTimer, 0xF);
        ST8(attack_vars + oAIAttackVars_AttackElement, 1);
    }

    /* Count the step timer down. It is signed, so it runs out at 0. */
    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)step_timer);
    if (step_timer >= 0)
        return r1;

    /* Timer ran out: detach from the attack and leave the attack state. */
    ST32(battle_obj + oBattleObject_RelatedObject1Ptr, 0);
    u32 ai_data = LD32(battle_obj + oBattleObject_AIDataPtr);
    ST32(ai_data + oAIData_TempAttackObjectPtr, 0);
    return call_object_exitAttackState_ai_attackObjectTimerUpdate(battle_obj, exit_r6, attack_vars).r1;
}

/* ai_attackObjectTimerUpdate(r5 = battle object, r6, r7 = attack vars, r1) -> r1 r3
 * r3 is only written by object_exitAttackState, so it is not set here. */
Next ai_attackObjectTimerUpdate(void) {
    R1 = ai_attack_timer_update(R5, R6, R7, R1);
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackHitboxAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_ai_spawnAttackHitboxAtPanel;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_ai_spawnAttackHitboxAtPanel call_object_getCoordinatesForPanels_ai_spawnAttackHitboxAtPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_ai_spawnAttackHitboxAtPanel){ R0, R1 };
}

typedef struct { u32 r1, r4, r5; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R1, R4, R5 };
}

typedef struct { u32 r2, r3, r5, r7; } call_object_spawnLinkedType3_result_ai_spawnAttackHitboxAtPanel;
/* register form: generated wrapper: object_spawnLinkedType3 has no typed C interface yet */
static inline call_object_spawnLinkedType3_result_ai_spawnAttackHitboxAtPanel call_object_spawnLinkedType3_ai_spawnAttackHitboxAtPanel(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnLinkedType3);
    return (call_object_spawnLinkedType3_result_ai_spawnAttackHitboxAtPanel){ R2, R3, R5, R7 };
}

#define HITBOX_ARM_POSITION_KIND 0x17

/* Spawn an attack hitbox object over the given panel, owned by the attacker and
 * carrying the attack's damage. Its height comes from the attacker's arm position.
 *
 * register form: the hitbox parameters must be in R4 while the arm position is
 * looked up. That routine may leave r4 untouched or change it, its wrapper has no
 * r4 parameter, and the spawn takes whatever r4 holds afterwards. */
static void spawn_attack_hitbox_at_panel(u32 panelX, u32 panelY, u32 hitboxType,
                                         u32 attacker, u32 attackVars) {
    R4 = (hitboxType << 8) + 2;

    call_object_getCoordinatesForPanels_result_ai_spawnAttackHitboxAtPanel panel =
        call_object_getCoordinatesForPanels_ai_spawnAttackHitboxAtPanel(panelX, panelY);
    u32 x = panel.r0;
    u32 y = panel.r1 - 0x10000;   /* one pixel (16.16) before the panel centre */

    call_getBattleArmPositionMaybe_8018810_result arm =
        call_getBattleArmPositionMaybe_8018810(
            LD16(attacker + oBattleObject_NameID),
            HITBOX_ARM_POSITION_KIND,
            LD8(attacker + oBattleObject_Alliance),
            LD8(attacker + oBattleObject_DirectionFlip));
    u32 z = arm.r1 << 16;

    u32 damage = LD32(attackVars + oAIAttackVars_Damage);
    call_object_spawnLinkedType3_ai_spawnAttackHitboxAtPanel(x, y, z, arm.r4, arm.r5, damage, attackVars);
}

/* ai_spawnAttackHitboxAtPanel(r0 = panel X, r1 = panel Y, r2 = hitbox type,
 * r5 = attacker, r7 = attack vars). r0, r1, r4 and r6 are preserved;
 * r2 and r3 are left as the spawn routine leaves them. */
Next ai_spawnAttackHitboxAtPanel(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR4 = R4, savedR6 = R6;
    spawn_attack_hitbox_at_panel(R0, R1, R2, R5, R7);
    R0 = savedR0;
    R1 = savedR1;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── sub_80ECF2E ── */
/* sub_80ECF2E: AI attack-state dispatcher.
 *
 * Reads the current attack-state byte from the AI attack variable block
 * (r7) and calls the matching handler through the table at off_80ECF40:
 *   state 0 -> sub_80ECF48
 *   state 1 -> sub_80ECF8E
 * The state byte is passed in r0, the handler's own table address in r1
 * (exactly as the original leaves them before `bx r1`).  Everything the
 * handler leaves behind — r1, r5, r8-r12 — is this function's result;
 * r0/r2/r3/r4/r6/r7/lr are scratch. */

/* register form: indirect call through the AI attack-state jump table
 * (mov lr, pc; bx r1 with the table entry); no wrapper covers it */
static u32 call_attack_handler_sub_80ECF2E(u32 state, u32 handler) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Look up the handler for the current attack state and call it. */
static void ai_attack_dispatch(u32 vars) {
    u32 state = LD8(vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80ECF40 + state);
    call_attack_handler_sub_80ECF2E(state, handler);
}

Next sub_80ECF2E(void) {
    ai_attack_dispatch(R7);
    RETURN_TO_CALLER();
}

/* ── sub_80ECF48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_battle_findFilteredPanelCountAhead_result;
/* register form: generated wrapper: battle_findFilteredPanelCountAhead has no typed C interface yet */
static inline call_battle_findFilteredPanelCountAhead_result call_battle_findFilteredPanelCountAhead(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_findFilteredPanelCountAhead);
    return (call_battle_findFilteredPanelCountAhead_result){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; } call_object_setDefaultCounterTime_result_sub_80ECF48;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_sub_80ECF48 call_object_setDefaultCounterTime_sub_80ECF48(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_sub_80ECF48){ R0, R1, R2, R3 };
}

typedef struct { u32 r3, r4, r5, r6; bool v; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ECF48;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ECF48 call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80ECF48(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ECF48){ R3, R4, R5, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80ECF48;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80ECF48 call_object_setFlag1_sub_80ECF48(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80ECF48){ R1, R2 };
}

enum {
    ATTACK_ANIM         = 0xA,
    ATTACK_TARGET_ROW   = 3,
    TEMP_ATTACK_KIND    = 0x1D,
    ATTACK_NEXT_SUBSTEP = 9,
    ATTACK_HIT_ELEMENT  = 4,
    AI_DATA_SPAWN_ARG   = 0x68   /* offset into AI data handed to the spawned object */
};

/* Caller's registers that the spawner overwrites and this routine must give back. */
typedef struct {
    u32 r4, r6, r7;
} AttackSavedRegs;

/* Start an AI attack: add the attack boost to the damage, pick the target panel,
 * play the attack animation, spawn the temporary attack object and set up the
 * attack's next sub-step. */
static AttackSavedRegs start_temp_object_attack(u32 object, u32 attack_vars,
                                                u32 caller_r4, u32 caller_r6) {
    u32 boost = LD16(attack_vars + oAIAttackVars_AttackBoost);
    u32 damage = LD32(attack_vars + oAIAttackVars_Damage);
    ST32(attack_vars + oAIAttackVars_Damage, damage + boost);

    u32 target_x = call_battle_findFilteredPanelCountAhead(object).r0;
    ST8(attack_vars + oAIAttackVars_TargetPanelX, target_x);
    ST8(attack_vars + oAIAttackVars_TargetPanelY, ATTACK_TARGET_ROW);

    ST8(object + oBattleObject_CurAnim, ATTACK_ANIM);

    /* the spawner takes r0-r3 exactly as the counter-time setup leaves them */
    call_object_setDefaultCounterTime_result_sub_80ECF48 counter = call_object_setDefaultCounterTime_sub_80ECF48(object);
    u32 spawn_data = LD32(object + oBattleObject_AIDataPtr) + AI_DATA_SPAWN_ARG;
    call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80ECF48(counter.r0, counter.r1, counter.r2, counter.r3,
                                               TEMP_ATTACK_KIND, object, spawn_data);

    call_object_setFlag1_sub_80ECF48(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    ST8(attack_vars + oAIAttackVars_SubStepIndex, ATTACK_NEXT_SUBSTEP);
    ST32(attack_vars + oAIAttackVars_ScratchVar, 0xFFFFFFFFu);
    ST16(attack_vars + oAIAttackVars_HitElement, ATTACK_HIT_ELEMENT);

    AttackSavedRegs saved = { caller_r4, caller_r6, attack_vars };
    return saved;
}

/* sub_80ECF48(r5 = battle object, r7 = AI attack vars); r1 and r3 are left by the callees,
 * r4, r6 and r7 are preserved */
Next sub_80ECF48(void) {
    AttackSavedRegs saved = start_temp_object_attack(R5, R7, R4, R6);
    R4 = saved.r4;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── sub_80ECF8E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_sub_80ECF8E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3, r5, r6, r7; } call_sub_80C5F2C_result;
/* register form: generated wrapper: sub_80C5F2C has no typed C interface yet */
static inline call_sub_80C5F2C_result call_sub_80C5F2C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80C5F2C);
    return (call_sub_80C5F2C_result){ R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3, r5, r6, r7; } call_battle_findFilteredPanelCountAhead_result_sub_80ECF8E;
/* register form: generated wrapper: battle_findFilteredPanelCountAhead has no typed C interface yet */
static inline call_battle_findFilteredPanelCountAhead_result_sub_80ECF8E call_battle_findFilteredPanelCountAhead_sub_80ECF8E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_findFilteredPanelCountAhead);
    return (call_battle_findFilteredPanelCountAhead_result_sub_80ECF8E){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80ECF8E;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80ECF8E call_object_exitAttackState_sub_80ECF8E(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80ECF8E){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack step for the attack object (r5) using its attack vars (r7).
 * in_r1 is the r1 value on entry; the original leaves r1 holding the last
 * value computed on each path. Returns r1 and r5; the adapter writes both.
 * r3 is left by the callees' wrapper calls and needs no adapter write.
 * aux_r6 tracks r6 as the last callee left it (it is an input to exitAttackState). */

#define AI_ATTACK_PHASE_WAIT         1     /* counting down the step timer */
#define AI_ATTACK_PHASE_LAUNCH       2     /* next sub-hit: launch without the windup */
#define AI_ATTACK_STEP_TICKS         8     /* step timer value after each launch */
#define AI_ATTACK_WINDUP_ANIM        0xD   /* object_setAnimation id for the windup */
#define AI_ATTACK_EFFECT_SPAWN_ID    0x2F  /* spawn_t1_0x0_EffectObject effect id */
#define AI_ATTACK_BOOST_FLAG         0x10000

typedef struct {
    u32 r1;   /* value the original leaves in r1 */
    u32 r5;   /* attack object */
} AttackStepResult;

static AttackStepResult ai_attack_step_sub_80ECF8E(u32 in_r1, u32 obj, u32 vars, u32 aux_r6) {
    u32 r1 = in_r1;
    u32 phase = LD8(vars + oAIAttackVars_AttackElement);

    if (phase != AI_ATTACK_PHASE_WAIT) {
        if (phase != AI_ATTACK_PHASE_LAUNCH) {
            /* First hit: play the windup on the temporary attack object. */
            u32 ai_data_ptr = LD32(obj + oBattleObject_AIDataPtr);
            u32 temp_obj = LD32(ai_data_ptr + oAIData_TempAttackObjectPtr);
            ST8(temp_obj + 0x10, 1);
            call_object_setAnimation_sub_80ECF8E(AI_ATTACK_WINDUP_ANIM, obj);
        }

        /* Launch the hit: set the wait phase and step timer, then aim and spawn the effect. */
        ST8(vars + oAIAttackVars_AttackElement, AI_ATTACK_PHASE_WAIT);
        ST16(vars + oAIAttackVars_StepTimer, AI_ATTACK_STEP_TICKS);
        u32 boost = (LD32(vars + oAIAttackVars_AttackBoost2) & 0xFFFF) | AI_ATTACK_BOOST_FLAG;
        call_sub_80C5F2C_result aim = call_sub_80C5F2C(
            LD8(vars + oAIAttackVars_TargetPanelX),
            LD8(vars + oAIAttackVars_TargetPanelY),
            LD8(vars + oAIAttackVars_InitFlag),
            0, boost, obj,
            LD32(vars + oAIAttackVars_Damage));
        obj = aim.r5;
        vars = aim.r7;
        aux_r6 = aim.r6;

        /* Effect goes on the target panel's screen position. */
        call_object_getCoordinatesForPanels_result panel_pos =
            call_object_getCoordinatesForPanels(
                LD8(vars + oAIAttackVars_TargetPanelX),
                LD8(vars + oAIAttackVars_TargetPanelY));
        call_spawn_t1_0x0_EffectObject_result fx = call_spawn_t1_0x0_EffectObject(
            panel_pos.r0, panel_pos.r1, 0, AI_ATTACK_EFFECT_SPAWN_ID);
        obj = fx.r5;
        vars = fx.r7;
        aux_r6 = fx.r6;
        r1 = fx.r1;
        if (fx.r0 != 0) {
            /* Effect spawned: give it the attack's timer; that value is left in r1. */
            u32 timer = LD8(vars + oAIAttackVars_TimerOrCycles);
            ST16(fx.r0 + oBattleObject_Timer, timer);
            r1 = timer;
        }
    }

    /* Countdown: act only when the step timer runs out. */
    u32 ticks = LD16(vars + oAIAttackVars_StepTimer);
    ST16(vars + oAIAttackVars_StepTimer, ticks - 1);
    if (ticks != 0)
        return (AttackStepResult){ r1, obj };

    /* Timer expired: move the target. Try a vertical step first (Y stays in 1..3).
     * If that is blocked, flip the scratch direction and step X toward the target column. */
    s32 scratch = (s32)LD32(vars + oAIAttackVars_ScratchVar);
    s32 new_y = (s32)LD8(vars + oAIAttackVars_TargetPanelY) + scratch;
    r1 = (u32)new_y;
    if (new_y >= 1 && new_y <= 3) {
        ST8(vars + oAIAttackVars_TargetPanelY, (u32)new_y);
    } else {
        ST32(vars + oAIAttackVars_ScratchVar, (u32)(-scratch));
        call_battle_findFilteredPanelCountAhead_result_sub_80ECF8E ahead =
            call_battle_findFilteredPanelCountAhead_sub_80ECF8E(obj);
        obj = ahead.r5;
        vars = ahead.r7;
        aux_r6 = ahead.r6;
        s32 ahead_count = (s32)ahead.r0;
        s32 panel_x = (s32)LD8(vars + oAIAttackVars_TargetPanelX);

        if (ahead_count == panel_x) {
            /* Already in the target column: move Y by the flipped scratch. */
            s32 y = (s32)LD8(vars + oAIAttackVars_TargetPanelY)
                  + (s32)LD32(vars + oAIAttackVars_ScratchVar);
            r1 = (u32)y;
            ST8(vars + oAIAttackVars_TargetPanelY, (u32)y);
        } else {
            /* Step X one panel toward the ahead count. */
            s32 step_x = (ahead_count > panel_x) ? 1 : -1;
            r1 = (u32)(panel_x + step_x);
            ST8(vars + oAIAttackVars_TargetPanelX, (u32)(panel_x + step_x));
        }
    }

    /* One sub-hit done: count down the sub-steps. Launch the next one if any remain. */
    u32 sub_steps_left = (u32)LD8(vars + oAIAttackVars_SubStepIndex) - 1;
    ST8(vars + oAIAttackVars_SubStepIndex, sub_steps_left);
    if (sub_steps_left != 0) {
        ST8(vars + oAIAttackVars_AttackElement, AI_ATTACK_PHASE_LAUNCH);
        return (AttackStepResult){ r1, obj };
    }

    /* Attack finished: detach it from the object and leave the attack state. */
    ST32(obj + oBattleObject_RelatedObject1Ptr, 0);
    u32 ai_data_end = LD32(obj + oBattleObject_AIDataPtr);
    ST32(ai_data_end + oAIData_TempAttackObjectPtr, 0);
    call_object_exitAttackState_result_sub_80ECF8E done = call_object_exitAttackState_sub_80ECF8E(obj, aux_r6, vars);
    return (AttackStepResult){ done.r1, obj };
}

/* sub_80ECF8E: thin adapter. */
Next sub_80ECF8E(void) {
    /* register form: the callee wrappers overwrite r4 and r6, which the original
     * restores from its push/pop. Save them on entry and write them back. */
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    AttackStepResult res = ai_attack_step_sub_80ECF8E(R1, R5, R7, entry_r6);
    R1 = res.r1;
    R5 = res.r5;
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_findFilteredPanelCountAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getFrontDirection_result_battle_findFilteredPanelCountAhead;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_findFilteredPanelCountAhead call_object_getFrontDirection_battle_findFilteredPanelCountAhead(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_findFilteredPanelCountAhead){ R0, R1 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_findFilteredPanelCountAhead;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_findFilteredPanelCountAhead call_GetAllianceDependentPanelParamArgs_battle_findFilteredPanelCountAhead(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_findFilteredPanelCountAhead){ R2, R3 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_object_getPanelsInColumnFiltered_result_battle_findFilteredPanelCountAhead;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_battle_findFilteredPanelCountAhead call_object_getPanelsInColumnFiltered_battle_findFilteredPanelCountAhead(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_battle_findFilteredPanelCountAhead){ R0, R2, R3, R4, R5, R6 };
}

#define FIELD_LAST_COLUMN  6
#define FIELD_FIRST_COLUMN 1

typedef struct {
    u32 column; /* first column ahead with a matching panel, else the far edge column */
    u32 found;  /* 1 if a matching panel was found, else 0 */
} PanelColumnSearch;

/* register form: object_getPanelsInColumnFiltered writes its panel list to a
 * stack buffer whose guest address it takes in r7. */
static u32 count_filtered_panels_in_column(u32 column, u32 filter_r2, u32 filter_r3) {
    u32 saved_r7 = R7;
    u32 count;

    SP -= 20; /* 4-byte panel list, below the original's 16 bytes of saved registers */
    count = call_object_getPanelsInColumnFiltered_battle_findFilteredPanelCountAhead(column, filter_r2, filter_r3, SP).r0;
    SP += 20;
    R7 = saved_r7;
    return count;
}

/* Walk the columns in front of a battle object, nearest first, and stop at the
 * first one holding a panel that passes the alliance-dependent filter. */
static PanelColumnSearch find_filtered_panel_column_ahead(u32 object) {
    u32 step = call_object_getFrontDirection_battle_findFilteredPanelCountAhead(object).r0;
    u32 column = LD8(object + oBattleObject_PanelX) + step;
    PanelColumnSearch result;

    while (column != 0 && (s32)column < FIELD_LAST_COLUMN + 1) {
        call_GetAllianceDependentPanelParamArgs_result_battle_findFilteredPanelCountAhead filter =
            call_GetAllianceDependentPanelParamArgs_battle_findFilteredPanelCountAhead(A_byte_80ED080, object);

        if (count_filtered_panels_in_column(column, filter.r2, filter.r3) != 0) {
            result.column = column;
            result.found = 1;
            return result;
        }
        column += step;
    }

    /* nothing found: report the edge of the field in the facing direction */
    result.column = (s32)step > 0 ? FIELD_LAST_COLUMN : FIELD_FIRST_COLUMN;
    result.found = 0;
    return result;
}

/* battle_findFilteredPanelCountAhead(r5 = battle object) -> r0 = column, r1 = found */
Next battle_findFilteredPanelCountAhead(void) {
    PanelColumnSearch result = find_filtered_panel_column_ahead(R5);
    R0 = result.column;
    R1 = result.found;
    RETURN_TO_CALLER();
}

/* ── ai_attack_dispatch_80ED13E ── */
/* register form: calls battle_object_aiSnakeArmUpdate_80ED154 outside this file, which has no typed C interface yet */
static void call_attack_type_handler(u32 idx, u32 target, u32 ai_vars,
                                     u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                     u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    R0  = idx;
    R1  = target;
    R7  = ai_vars;
    R2  = r2;  R3  = r3;  R4  = r4;  R5  = r5;  R6  = r6;
    R8  = r8;  R9  = r9;  R10 = r10; R11 = r11; R12 = r12;
    GUEST_CALL(battle_object_aiSnakeArmUpdate_80ED154);
}

/* Read the AI attack-type index from the attack variables and dispatch to the
 * matching handler via the single-entry jump table at off_80ED150. */
static void ai_attack_dispatch_sub_80ED13E(u32 ai_vars,
                               u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                               u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    u32 idx = LD8(ai_vars + oAIAttackVars_HitElement);
    u32 target = LD32(A_off_80ED150 + idx);
    call_attack_type_handler(idx, target, ai_vars,
                             r2, r3, r4, r5, r6, r8, r9, r10, r11, r12);
}

/* ai_attack_dispatch_80ED13E(r7 = AI attack variables, r2..r6/r8..r12 = context) -> all regs */
Next ai_attack_dispatch_80ED13E(void) {
    ai_attack_dispatch_sub_80ED13E(R7, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_object_aiSnakeArmUpdate_80ED154 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_getBattleArmPositionMaybe_8018810_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result_battle_object_aiSnakeArmUpdate_80ED154 call_getBattleArmPositionMaybe_8018810_battle_object_aiSnakeArmUpdate_80ED154(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result_battle_object_aiSnakeArmUpdate_80ED154){ R0, R1, R5, R6 };
}

typedef struct { u32 r3, r4, r5; } call_battle_spawnLinkedObjectType2B_80C97E0_result;
/* register form: generated wrapper: battle_spawnLinkedObjectType2B_80C97E0 has no typed C interface yet */
static inline call_battle_spawnLinkedObjectType2B_80C97E0_result call_battle_spawnLinkedObjectType2B_80C97E0(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedObjectType2B_80C97E0);
    return (call_battle_spawnLinkedObjectType2B_80C97E0_result){ R3, R4, R5 };
}

typedef struct { u32 r2; } call_object_setFlag1_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battle_object_aiSnakeArmUpdate_80ED154 call_object_setFlag1_battle_object_aiSnakeArmUpdate_80ED154(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battle_object_aiSnakeArmUpdate_80ED154){ R2 };
}

typedef struct { u32 r0; } call_object_setAnimation_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_battle_object_aiSnakeArmUpdate_80ED154 call_object_setAnimation_battle_object_aiSnakeArmUpdate_80ED154(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_battle_object_aiSnakeArmUpdate_80ED154){ R0 };
}

typedef struct { u32 r1; bool c, v; } call_sub_80101D4_result;
/* register form: generated wrapper: sub_80101D4 has no typed C interface yet */
static inline call_sub_80101D4_result call_sub_80101D4(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_80101D4);
    return (call_sub_80101D4_result){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_object_aiSnakeArmUpdate_80ED154 call_object_getFrontDirection_battle_object_aiSnakeArmUpdate_80ED154(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_object_aiSnakeArmUpdate_80ED154){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_sub_80C9CDA_result;
/* register form: generated wrapper: sub_80C9CDA has no typed C interface yet */
static inline call_sub_80C9CDA_result call_sub_80C9CDA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80C9CDA);
    return (call_sub_80C9CDA_result){ R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_object_aiSnakeArmUpdate_80ED154 call_PlaySoundEffect_battle_object_aiSnakeArmUpdate_80ED154(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_object_aiSnakeArmUpdate_80ED154){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5, r6, r7; } call_battle_SpawnAndInitObjectType3_80C4FFE_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: battle_SpawnAndInitObjectType3_80C4FFE has no typed C interface yet */
static inline call_battle_SpawnAndInitObjectType3_80C4FFE_result_battle_object_aiSnakeArmUpdate_80ED154 call_battle_SpawnAndInitObjectType3_80C4FFE_battle_object_aiSnakeArmUpdate_80ED154(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_SpawnAndInitObjectType3_80C4FFE);
    return (call_battle_SpawnAndInitObjectType3_80C4FFE_result_battle_object_aiSnakeArmUpdate_80ED154){ R2, R3, R5, R6, R7 };
}

typedef struct { u32 r2; } call_object_clearFlag_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battle_object_aiSnakeArmUpdate_80ED154 call_object_clearFlag_battle_object_aiSnakeArmUpdate_80ED154(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battle_object_aiSnakeArmUpdate_80ED154){ R2 };
}

typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_object_exitAttackState_result_battle_object_aiSnakeArmUpdate_80ED154;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battle_object_aiSnakeArmUpdate_80ED154 call_object_exitAttackState_battle_object_aiSnakeArmUpdate_80ED154(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battle_object_aiSnakeArmUpdate_80ED154){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Output registers as the original leaves them on return. Values that come from a
 * callee are passed back here, because the adapter writes them unconditionally. */
typedef struct {
    u32 r1, r3, r4, r5, r6, r7;
} SnakeArmRegs;

/* Body of battle_object_aiSnakeArmUpdate_80ED154. entry_r3, entry_r4 and entry_r6 are the
 * caller's register values. obj is the battle object (r5) and ai the AI attack vars (r7). */
static SnakeArmRegs snake_arm_attack_update(u32 entry_r3, u32 entry_r4, u32 entry_r6, u32 obj, u32 ai)
{
    SnakeArmRegs out;
    u32 last_r3 = entry_r3;  /* r3 as the latest step left it */
    u32 last_r6 = entry_r6;  /* r6 as the latest step left it (argument of the exit call) */
    u32 tier, direction, mask, hit_mask, collision;
    u32 front, panel_x, panel_y, panel_col, damage;
    u32 step_timer, attack_boost2;

    /* The original pops r4 and r6 on return, so they always come back unchanged. */
    out.r4 = entry_r4;
    out.r6 = entry_r6;

    if (LD8(ai + oAIAttackVars_AttackElement) == 0) {
        /* Attack just started: spawn the arm object and set up the attack state. */
        call_getBattleArmPositionMaybe_8018810_result_battle_object_aiSnakeArmUpdate_80ED154 arm = call_getBattleArmPositionMaybe_8018810_battle_object_aiSnakeArmUpdate_80ED154(
            LD16(obj + oBattleObject_NameID), 6,
            LD8(obj + oBattleObject_Alliance), LD8(obj + oBattleObject_DirectionFlip));
        call_battle_spawnLinkedObjectType2B_80C97E0_result spawned = call_battle_spawnLinkedObjectType2B_80C97E0(
            arm.r0 << 16, 0, arm.r1 << 16, LD32(ai + oAIAttackVars_AttackBoost2),
            arm.r5, arm.r5 + 0x4C);
        call_object_setAnimation_result_battle_object_aiSnakeArmUpdate_80ED154 animation;
        call_sub_80101D4_result sub;

        obj = spawned.r5;
        call_object_setFlag1_battle_object_aiSnakeArmUpdate_80ED154(OBJECT_FLAGS_GUARD, obj);
        call_object_setFlag1_battle_object_aiSnakeArmUpdate_80ED154(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
        animation = call_object_setAnimation_battle_object_aiSnakeArmUpdate_80ED154(0, obj);
        sub = call_sub_80101D4(animation.r0, spawned.r4, obj);

        ST32(ai + oAIAttackVars_ScratchVar, 0);
        ST8(ai + oAIAttackVars_AttackElement, 4);
        ST16(ai + oAIAttackVars_StepTimer, 0);

        out.r1 = sub.r1;
        out.r3 = spawned.r3;
        out.r5 = obj;
        out.r7 = ai;
        return out;
    }

    /* Attack in progress. */
    tier = LD8(ai + oAIAttackVars_AiDifficultyTier);
    if (tier != 3) {
        collision = LD32(obj + oBattleObject_CollisionDataPtr);
        direction = LD8(obj + oBattleObject_DirectionFlip);
        /* A register shift of 32 or more gives 0 on the GBA. */
        mask = (direction >= 32) ? 0u : (1u << direction);
        hit_mask = LD8(collision + oCollisionData_HitFlagMask);

        if ((mask & hit_mask) != 0) {
            if ((LD32(collision + oCollisionData_FlagsFromCollision) & 2) != 0) {
                /* Blocked: detach from the target and clear the attack flag. */
                ST32(obj + oBattleObject_RelatedObject1Ptr, 0);
                ST32(LD32(obj + oBattleObject_AIDataPtr) + oAIData_TempAttackObjectPtr, 0);
                call_object_clearFlag_battle_object_aiSnakeArmUpdate_80ED154(1, obj);
            } else if (LD32(ai + oAIAttackVars_ScratchVar) == 0) {
                /* Strike once per attack. */
                ST32(ai + oAIAttackVars_ScratchVar, 1);
                front = call_object_getFrontDirection_battle_object_aiSnakeArmUpdate_80ED154(obj).r0;
                panel_x = LD8(obj + oBattleObject_PanelX);
                panel_col = front + panel_x;
                panel_y = LD8(obj + oBattleObject_PanelY);
                damage = LD32(ai + oAIAttackVars_Damage) + LD16(ai + oAIAttackVars_AttackBoost);
                last_r3 = 0;
                last_r6 = damage;

                if (tier <= 2) {
                    call_sub_80C9CDA_result shot = call_sub_80C9CDA(
                        panel_col, panel_y, 2, 0x10u << 16, 0, obj, damage);
                    call_PlaySoundEffect_result_battle_object_aiSnakeArmUpdate_80ED154 sound = call_PlaySoundEffect_battle_object_aiSnakeArmUpdate_80ED154(0xC5, shot.r2);
                    obj = sound.r5;
                    ai = sound.r7;
                    last_r3 = sound.r3;
                    last_r6 = sound.r6;
                } else if (tier == 4) {
                    call_battle_SpawnAndInitObjectType3_80C4FFE_result_battle_object_aiSnakeArmUpdate_80ED154 spawn =
                        call_battle_SpawnAndInitObjectType3_80C4FFE_battle_object_aiSnakeArmUpdate_80ED154(
                            panel_col, panel_y, 2, 0x14u << 16, 6, obj, damage);
                    obj = spawn.r5;
                    ai = spawn.r7;
                    last_r3 = spawn.r3;
                    last_r6 = spawn.r6;
                }
            }
        }
    }

    /* Advance the step timer. Once it passes AttackBoost2, the attack ends. */
    step_timer = LD16(ai + oAIAttackVars_StepTimer) + 1;
    ST16(ai + oAIAttackVars_StepTimer, step_timer);
    attack_boost2 = LD8(ai + oAIAttackVars_AttackBoost2);
    if (step_timer <= attack_boost2) {
        out.r1 = attack_boost2;
        out.r3 = last_r3;
        out.r5 = obj;
        out.r7 = ai;
        return out;
    }

    ST32(obj + oBattleObject_RelatedObject1Ptr, 0);
    ST32(LD32(obj + oBattleObject_AIDataPtr) + oAIData_TempAttackObjectPtr, 0);
    call_object_clearFlag_battle_object_aiSnakeArmUpdate_80ED154(1, obj);
    {
        /* r1, r3 and r7 are what exitAttackState left behind. */
        call_object_exitAttackState_result_battle_object_aiSnakeArmUpdate_80ED154 exit_state = call_object_exitAttackState_battle_object_aiSnakeArmUpdate_80ED154(obj, last_r6, ai);
        out.r1 = exit_state.r1;
        out.r3 = exit_state.r3;
        out.r5 = obj;
        out.r7 = exit_state.r7;
    }
    return out;
}

Next battle_object_aiSnakeArmUpdate_80ED154(void) {
    SnakeArmRegs out = snake_arm_attack_update(R3, R4, R6, R5, R7);
    R1 = out.r1;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battle_elementHitDispatcher ── */
/* battle_elementHitDispatcher (0x080ED374).
 *
 * Trampoline: it picks one of three AI attack handlers from the jump table at
 * off_80ED388 using the hit-element byte stored in the AI attack vars, then
 * jumps to it (mov lr, pc / bx r1, so the handler returns through pop {pc}
 * straight back to the dispatcher's caller). The handler is entered with
 * r0 = HitElement byte and r1 = its own table entry address; r3, r5, r6, r7
 * and r10 pass through untouched. Everything the dispatcher "outputs"
 * (r1, r5, r8-r12) is simply whatever the chosen handler leaves behind, so
 * nothing needs to be copied through return values here. */

/* register form: the call target is read from the game's jump table at
 * off_80ED388, and the callee both consumes live guest registers
 * (r3, r5, r6, r7, r10) and produces the dispatcher's live outputs
 * (r1, r5, r8-r12), so this call cannot be typed. */
static void element_hit_dispatch(u32 r3, u32 r5, u32 r6, u32 r7, u32 r10) {
    u32 element = LD8(r7 + oAIAttackVars_HitElement);

    /* ldr with a register offset is not scaled: the byte already holds the
     * byte offset into the table (0, 4 or 8). */
    u32 handler = LD32(A_off_80ED388 + element);

    R0 = element;   /* handler sees the hit-element byte in r0 */
    R1 = handler;   /* ...and its own table entry address in r1 */
    R3 = r3;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;

    GUEST_CALL_ADDR(handler);

    /* On return r1, r5, r8, r9, r10, r11, r12 hold the handler's results;
     * those are exactly the dispatcher's outputs, left in place. */
}

Next battle_elementHitDispatcher(void) {
    element_hit_dispatch(R3, R5, R6, R7, R10);
    RETURN_TO_CALLER();
}

/* ── aiAttackStepTick_80ED394 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5, r10; } call_sub_80ED3B6_result;
/* register form: generated wrapper: sub_80ED3B6 has no typed C interface yet */
static inline call_sub_80ED3B6_result call_sub_80ED3B6(u32 r3, u32 r5, u32 r7) {
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_80ED3B6);
    return (call_sub_80ED3B6_result){ R1, R5, R10 };
}

/* AI attack step handler. Each tick it decrements the attack step timer;
 * on the very first tick (attack element still 0) it seeds the timer with
 * 10 ticks and marks the element as armed (4). When the countdown expires
 * it stores the hit element and hands control to the follow-up routine,
 * which produces the outgoing r1/r5/r10 state. */
struct AiAttackTickResult {
    u32 r1;
    u32 r5;
    u32 r10;
};

static struct AiAttackTickResult ai_attack_tick_sub_80ED394(u32 r1, u32 r3, u32 r5, u32 r7, u32 r10) {
    /* Arm a freshly selected attack: set the countdown and attack element. */
    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        ST16(r7 + oAIAttackVars_StepTimer, 10);
        ST8(r7 + oAIAttackVars_AttackElement, 4);
    }

    /* Count the step timer down; while it is still positive, wait. */
    u32 timer = LD16(r7 + oAIAttackVars_StepTimer) - 1;
    ST16(r7 + oAIAttackVars_StepTimer, timer);
    if ((s32)timer > 0)
        return (struct AiAttackTickResult){ r1, r5, r10 };

    /* Timer expired: record the hit element and run the attack. */
    ST16(r7 + oAIAttackVars_HitElement, 4);
    call_sub_80ED3B6_result next = call_sub_80ED3B6(r3, r5, r7);
    return (struct AiAttackTickResult){ next.r1, r5, r10 };
}

/* aiAttackStepTick_80ED394: in r3 r5 r7 r10, out r1 r5 r10 (r5/r10 pass through unchanged) */
Next aiAttackStepTick_80ED394(void) {
    struct AiAttackTickResult res = ai_attack_tick_sub_80ED394(R1, R3, R5, R7, R10);
    R1 = res.r1;
    R5 = res.r5;
    R10 = res.r10;
    RETURN_TO_CALLER();
}

/* ── sub_80ED3B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag1_result_sub_80ED3B6;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80ED3B6 call_object_setFlag1_sub_80ED3B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80ED3B6){ R2 };
}

typedef struct { u32 r1; } call_object_setAnimation_result_sub_80ED3B6;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_sub_80ED3B6 call_object_setAnimation_sub_80ED3B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_sub_80ED3B6){ R1 };
}

typedef struct { u32 r1, r5; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ED3B6;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ED3B6 call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80ED3B6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ED3B6){ R1, R5 };
}

typedef struct { u32 r3, r4, r5, r6; } call_sub_80D2B8E_result;
/* register form: generated wrapper: sub_80D2B8E has no typed C interface yet */
static inline call_sub_80D2B8E_result call_sub_80D2B8E(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80D2B8E);
    return (call_sub_80D2B8E_result){ R3, R4, R5, R6 };
}

typedef struct { u32 r1, r2, r3; } call_object_setDefaultCounterTime_result_sub_80ED3B6;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_sub_80ED3B6 call_object_setDefaultCounterTime_sub_80ED3B6(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_sub_80ED3B6){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80ED3B6;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80ED3B6 call_PlaySoundEffect_sub_80ED3B6(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80ED3B6){ R1, R2, R3, R5, R6, R7, R10 };
}

/* Battle-object AI attack step (sub_80ED3B6).
 * On the first tick of an attack (AttackElement == 0), it shows the attack, spawns the hit object,
 * sets up the attack's boost and counter, plays the sound and marks the attack as started.
 * Every tick it counts the step timer down and sets HitElement to 8 once the timer runs out. */
typedef struct {
    u32 r4;   /* entry r4, restored on exit (the original pops it) */
    u32 r7;   /* attack-vars pointer, restored on exit */
} AttackRestore;

static AttackRestore update_ai_attack(u32 attack_vars, u32 battle_object,
                                      u32 entry_r3, u32 entry_r4) {
    AttackRestore restore;
    restore.r4 = entry_r4;
    restore.r7 = attack_vars;

    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        /* Start the attack: flag the object, set its animation, spawn the hit object. */
        call_object_setFlag1_result_sub_80ED3B6 flag =
            call_object_setFlag1_sub_80ED3B6(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battle_object);
        call_object_setAnimation_result_sub_80ED3B6 anim =
            call_object_setAnimation_sub_80ED3B6(0xA, battle_object);

        u32 difficulty_tier = LD8(attack_vars + oAIAttackVars_AiDifficultyTier);
        u32 battery_ai = LD32(battle_object + oBattleObject_AIDataPtr);
        call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80ED3B6 spawn =
            call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80ED3B6(
                difficulty_tier, anim.r1, flag.r2, entry_r3,
                (1u << 8) + 0x20, battle_object, battery_ai + 0x68);

        /* Apply the attack boost: damage plus the boost, with the attack's second boost. */
        u32 init_flag = LD8(attack_vars + oAIAttackVars_InitFlag);
        u32 attack_boost2 = LD32(attack_vars + oAIAttackVars_AttackBoost2);
        u32 total_damage = LD32(attack_vars + oAIAttackVars_Damage)
                         + LD16(attack_vars + oAIAttackVars_AttackBoost);
        call_sub_80D2B8E_result boost =
            call_sub_80D2B8E(spawn.r1, init_flag, 0x10u << 16, attack_boost2,
                             spawn.r5, total_damage, spawn.r5 + 0x4C);

        /* Set the counter and start the step timer from the attack's cycle count. */
        call_object_setDefaultCounterTime_result_sub_80ED3B6 counter =
            call_object_setDefaultCounterTime_sub_80ED3B6(boost.r5);
        ST16(attack_vars + oAIAttackVars_StepTimer,
             LD8(attack_vars + oAIAttackVars_TimerOrCycles) + 0xA);

        call_PlaySoundEffect_sub_80ED3B6(0xF0, counter.r2);

        /* Mark the attack as started so the next ticks skip this block. */
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
    }

    /* Count the step timer down; when it reaches zero, set the hit element to 8. */
    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, step_timer);
    if (step_timer <= 0)
        ST16(attack_vars + oAIAttackVars_HitElement, 8);

    return restore;
}

/* sub_80ED3B6: r7 = attack vars, r5 = battle object, r3 = spawn list arg, r4 = saved (restored) */
Next sub_80ED3B6(void) {
    AttackRestore restored = update_ai_attack(R7, R5, R3, R4);
    R4 = restored.r4;
    R7 = restored.r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnTimedTempObject ── */
/* AI attack step: drive the temporary attack object spawned by an AI attack.
 *
 * r5 holds the acting BattleObject, r7 this attack's variable block. While
 * oAIAttackVars_AttackElement is still zero the temp attack object's
 * animation is (re)started, the step timer is armed (10 steps) and the attack
 * element moves to its countdown phase (4). Every call after that decrements
 * the timer; once it reaches zero the attack is torn down: the "in progress"
 * flag is cleared, the temp object reference is dropped from both the battle
 * object and the AI data, and the object leaves its attack state.
 *
 * r1 on exit is never computed by this code: it is either the entry value
 * (early paths) or whatever the last callee left behind, so the adapter does
 * not write it. */

/* register form: direct bl calls to functions that have no generated wrapper */
static void guest_battle_setObjectAnim(u32 object, u32 anim) {
    R0 = object;
    R1 = anim;
    GUEST_CALL(battle_setObjectAnim);
}

static void guest_object_clearFlag(u32 flags) { /* register form: calls object_clearFlag, which has no typed C interface yet (noted by the tool) */
    R0 = flags;
    GUEST_CALL(object_clearFlag);
}

static void guest_object_exitAttackState(u32 arg, u32 aiData) { /* register form: calls object_exitAttackState, which has no typed C interface yet (noted by the tool) */
    /* r1 holds the AI data pointer across the call in the original */
    R0 = arg;
    R1 = aiData;
    GUEST_CALL(object_exitAttackState);
}

static void run_attackSpawnTimedTempObject(u32 object, u32 r6_unused, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        u32 tempObject = LD32(LD32(object + oBattleObject_AIDataPtr)
                              + oAIData_TempAttackObjectPtr);
        guest_battle_setObjectAnim(tempObject, 0);
        ST16(vars + oAIAttackVars_StepTimer, 10);
        ST8(vars + oAIAttackVars_AttackElement, 4);
    }

    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer > 0)
        return;                                 /* still counting down */

    guest_object_clearFlag(1u << 22);           /* temp-object attack flag */
    ST32(object + oBattleObject_RelatedObject1Ptr, 0);
    u32 aiData = LD32(object + oBattleObject_AIDataPtr);
    ST32(aiData + oAIData_TempAttackObjectPtr, 0);
    guest_object_exitAttackState(0, aiData);
}

Next ai_attackSpawnTimedTempObject(void) {
    run_attackSpawnTimedTempObject(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackTickDispatchByHitElement ── */
/* Hit-element tick table: the HitElement byte is used directly as a byte
 * offset into this word table, so valid elements are 0 and 4. */

/* Calls the per-element tick handler. R0 = hit element, R1 = handler address.
 * The handler's results are left in the registers for the caller. */
static void call_hit_element_handler_ai_attackTickDispatchByHitElement(u32 handler, u32 hitElement) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the tick handler for this attack's hit element and runs it. */
static void dispatch_attack_tick(u32 attackVars) {
    u32 hitElement = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80ED6F8 + hitElement);
    call_hit_element_handler_ai_attackTickDispatchByHitElement(handler, hitElement);
}

/* ai_attackTickDispatchByHitElement: 080ED6E6-080ED700 THUMB, bn6f asm31.s:121158
 * inputs: r3 r5 r6 r7 r10 lr; outputs: r1 r3 r5 r8 r9 r10 r11 r12 (left by the handler) */
Next ai_attackTickDispatchByHitElement(void) {
    dispatch_attack_tick(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackPeriodicTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_attackPeriodicTick(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3; bool v; } call_object_setDefaultCounterTime_result_ai_attackPeriodicTick;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_ai_attackPeriodicTick call_object_setDefaultCounterTime_ai_attackPeriodicTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_ai_attackPeriodicTick){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackPeriodicTick;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackPeriodicTick call_object_setFlag1_ai_attackPeriodicTick(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackPeriodicTick){ R1, R2 };
}

typedef struct { u32 r1, r3, r5, r7; } call_battle_spawnHitObject_result;
/* register form: generated wrapper: battle_spawnHitObject has no typed C interface yet */
static inline call_battle_spawnHitObject_result call_battle_spawnHitObject(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnHitObject);
    return (call_battle_spawnHitObject_result){ R1, R3, R5, R7 };
}

/* Attack timer tick. On the first tick (AttackElement == 0) it starts the attack:
 * sets the animation, sets the counter time and flag, and arms the step timer.
 * When the step timer reaches 0xD it spawns the hit object. Then it counts the
 * timer down, and when the count passes zero it re-arms the timer and sets HitElement.
 * r1_in and r3_in are the entry values of r1 and r3. The setup calls replace them
 * with the callee results the spawn call receives. */
static void attack_periodic_tick(u32 r1_in, u32 r3_in, u32 object, u32 vars) {
    u32 spawn_r1 = r1_in;
    u32 spawn_r3 = r3_in;

    /* First tick: start the attack. */
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        call_object_setAnimation_ai_attackPeriodicTick(0xC, object);
        spawn_r3 = call_object_setDefaultCounterTime_ai_attackPeriodicTick(object).r3;
        spawn_r1 = call_object_setFlag1_ai_attackPeriodicTick(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).r1;
        ST16(vars + oAIAttackVars_StepTimer, 0xF);
        ST8(vars + oAIAttackVars_AttackElement, 4);
    }

    /* Fire the hit object at step 0xD. Damage includes the attack boost. */
    if (LD16(vars + oAIAttackVars_StepTimer) == 0xD) {
        u32 damage = LD32(vars + oAIAttackVars_Damage) + LD16(vars + oAIAttackVars_AttackBoost);
        u32 init_flag = LD8(vars + oAIAttackVars_InitFlag);
        u32 boost2 = LD32(vars + oAIAttackVars_AttackBoost2);
        call_battle_spawnHitObject(spawn_r1, init_flag, spawn_r3, boost2, object, damage);
    }

    /* Count the step timer down. If it went below zero (it was 0 before), re-arm it
     * and set HitElement to 4. */
    {
        u32 timer = (u32)LD16(vars + oAIAttackVars_StepTimer) - 1;
        ST16(vars + oAIAttackVars_StepTimer, timer);
        if ((s32)timer < 0) {
            ST16(vars + oAIAttackVars_StepTimer, 0xF);
            ST16(vars + oAIAttackVars_HitElement, 4);
        }
    }
}

/* ai_attackPeriodicTick: inputs r1 r3 r5 r7; outputs r1 r3 r5 (set by the callee wrappers) */
Next ai_attackPeriodicTick(void) {
    /* The original pushes and pops r4 and r6, so they must come back as they went in,
     * even though the callees and the spawn call's argument setup overwrite them. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    attack_periodic_tick(R1, R3, R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchByHitElement ── */
/* aiAttack_dispatchByHitElement — dispatch the AI attack handler for the element that
 * was just hit. The two-entry table at off_80ED75C is indexed by the raw HitElement
 * byte of the AI vars block (r7): entry 0 is the default handler, the other entry is
 * the walk-forward-then-attack handler. The chosen handler runs with the caller's
 * state (r2, r5, r6, r7, r10 pass through untouched) and leaves this routine's only
 * outputs — r1, r5, r8-r12 — in the guest registers; r0-r4/r6/r7 and the flags are
 * free to clobber. */

/* register form: the handler address is fetched from a jump table at run time, and the
 * handler produces this function's outputs (r1, r5, r8-r12) directly in the guest
 * registers, so they must flow through unmodified to our caller. */
static void call_attack_element_handler(u32 handler, u32 element) {
    R0 = element;
    R1 = handler;           /* the original's table load leaves the target in r1 */
    GUEST_CALL_ADDR(handler);
}

/* Read the hit element, pick the matching handler from the table, and call it. */
static void dispatch_by_hit_element(u32 aiVars) {
    u32 element = LD8(aiVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80ED75C + element);
    call_attack_element_handler(handler, element);
}

Next aiAttack_dispatchByHitElement(void) {
    dispatch_by_hit_element(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackTelegraphStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_attackTelegraphStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; bool v; } call_ai_clearAttackVar_result;
/* register form: generated wrapper: ai_clearAttackVar has no typed C interface yet */
static inline call_ai_clearAttackVar_result call_ai_clearAttackVar(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearAttackVar);
    return (call_ai_clearAttackVar_result){ R3, R4, R5, R6, R7, R8, R9, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackTelegraphStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackTelegraphStep call_object_setFlag1_ai_attackTelegraphStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackTelegraphStep){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_ai_attackTelegraphStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_attackTelegraphStep call_PlaySoundEffect_ai_attackTelegraphStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_attackTelegraphStep){ R1, R2, R3, R5, R6, R7, R10 };
}

/* Telegraph phase of an enemy AI attack. r7 points at the acting object's
 * AI attack variable block, r5 at the object itself.
 *
 * While no attack element is queued (AttackElement == 0) this starts the
 * wind-up once: play the charge animation, clear the AI attack state, raise
 * the object's "charging attack" flag, reset the step timer and mark the
 * attack as telegraphing (AttackElement = 4). Every frame afterwards the
 * step timer ticks; the charge sound plays on its first tick, and once more
 * than 4 ticks have elapsed the hit element is armed so the next step can
 * fire the attack. */
static void ai_attackTelegraphStep_run(u32 vars, u32 object, u32 soundArg2) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        call_object_setAnimation_ai_attackTelegraphStep(0xE, object);
        call_ai_clearAttackVar(object);
        call_object_setFlag1_ai_attackTelegraphStep(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        ST16(vars + oAIAttackVars_StepTimer, 0);
        ST8(vars + oAIAttackVars_AttackElement, 4);
    }

    u32 timer = LD16(vars + oAIAttackVars_StepTimer);
    if (timer == 1)
        call_PlaySoundEffect_ai_attackTelegraphStep(0xF8, soundArg2);

    timer += 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer > 4)
        ST16(vars + oAIAttackVars_HitElement, 4);
}

Next ai_attackTelegraphStep(void) {
    ai_attackTelegraphStep_run(R7, R5, R2);
    RETURN_TO_CALLER();
}

/* ── airspinAttack_80EDCC0 ── */
/* airspinAttack_80EDCC0 -- AI "air spin" attack dispatcher.
 *
 * r7 points at the AI attack variable block.  The byte at
 * oAIAttackVars_HitElement selects an entry in the jump table at
 * off_80EDCD4 (ai_beastSpAttackStep for the neutral element,
 * ai_attack_stepTick_80EDD5C otherwise).  The selected handler is called with the
 * element in r0.  Because the original loads the handler address into
 * r1 immediately before `bx r1` and the handlers preserve r1, the
 * table entry must also be left in r1 across the call; the handler's
 * register results (r1, r5, r8-r12) are this function's outputs. */

/* register form: the handler is reached through a computed code
 * address, and its register results (r1, r5, r8-r12) must stay in the
 * guest register file, so this call cannot be an ordinary typed
 * wrapper. */
static void call_element_handler(u32 handler, u32 element) {
    R0 = element;
    R1 = handler;               /* r1 holds the table entry across the call */
    GUEST_CALL_ADDR(handler);
}

/* Look up the per-element handler for the last hit and run it. */
static void run_airspin_attack(u32 attackVars) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EDCD4 + element);
    call_element_handler(handler, element);
}

/* inputs: r7 = AI attack variable block; r5, r6, r10 are passed
 * through to the handler (r5/r8-r12 are its outputs, r6/r7 and the
 * flags are scratch). */
Next airspinAttack_80EDCC0(void) {
    run_airspin_attack(R7);
    RETURN_TO_CALLER();
}

/* ── ai_beastSpAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_beastSpAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_object_setDefaultCounterTime_result_ai_beastSpAttackStep;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_ai_beastSpAttackStep call_object_setDefaultCounterTime_ai_beastSpAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_ai_beastSpAttackStep){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_beastSpAttackStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_beastSpAttackStep call_object_setFlag1_ai_beastSpAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_beastSpAttackStep){ R1, R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_beastSpAttackStep;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_beastSpAttackStep call_object_getFrontDirection_ai_beastSpAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_beastSpAttackStep){ R0 };
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_ai_beastSpAttackStep;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_ai_beastSpAttackStep call_object_clearFlag_ai_beastSpAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_ai_beastSpAttackStep){ R1, R2 };
}

/* Jump-table base for difficulty-tier-dependent Beast attack functions */
#define SP_ATTACK_TABLE  A_off_80EDD54

/* register form: indirect call through difficulty-tier jump table;
 * r4, r6, r7 must be saved and restored because the outer function's
 * contract preserves them, and the callee's push/pop (r7) and
 * argument setup (r4, r6) overwrite them. */
static u32 sp_attack_fire(u32 funcPtr, u32 x, u32 y, u32 initFlag,
                          u32 boost2, u32 obj, u32 damage) {
    u32 sv4 = R4, sv6 = R6, sv7 = R7;
    R0 = x; R1 = y; R2 = initFlag; R3 = 0;
    R4 = boost2; R5 = obj; R6 = damage; R7 = funcPtr;
    GUEST_CALL_ADDR(funcPtr);
    u32 result = R1;
    R4 = sv4; R6 = sv6; R7 = sv7;
    return result;
}

/* Advance one step of Beast's special-attack AI state machine.
 * obj = battle object pointer, vars = AI attack variables block.
 * Returns r1 (the only output the function body computes). */
static u32 beast_sp_attack_step(u32 obj, u32 vars, u32 r10, u32 r1) {
    /* First frame: assign the element, set animation, start the countdown */
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        call_object_setAnimation_ai_beastSpAttackStep(0xc, obj);
        call_object_setDefaultCounterTime_ai_beastSpAttackStep(obj);
        r1 = call_object_setFlag1_ai_beastSpAttackStep(0x400040, obj).r1;
        ST16(vars + oAIAttackVars_StepTimer, 0xf);
        ST8(vars + oAIAttackVars_AttackElement, 4);
    }

    /* Timer reaches 13: fire the directional attack via jump table */
    if (LD16(vars + oAIAttackVars_StepTimer) == 0xd) {
        u8 tier    = LD8(vars + oAIAttackVars_AiDifficultyTier);
        u32 target = LD32(SP_ATTACK_TABLE + tier * 4);
        u32 front  = call_object_getFrontDirection_ai_beastSpAttackStep(obj).r0;
        u8  panelX = LD8(obj + oBattleObject_PanelX);
        u8  panelY = LD8(obj + oBattleObject_PanelY);
        u32 dmg    = LD32(vars + oAIAttackVars_Damage)
                   + LD16(vars + oAIAttackVars_AttackBoost);
        u32 boost2 = LD32(vars + oAIAttackVars_AttackBoost2);
        u8  initFl = LD8(vars + oAIAttackVars_InitFlag);

        r1 = sp_attack_fire(target, front + panelX, panelY, initFl,
                            boost2, obj, dmg);
    }

    /* Decrement step timer; if it wraps past zero, clear flag and set hit element */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer);
    ST16(vars + oAIAttackVars_StepTimer, timer - 1);

    if ((s32)(timer - 1) < 0) {
        r1 = call_object_clearFlag_ai_beastSpAttackStep(0x40, obj).r1;
        ST16(vars + oAIAttackVars_HitElement, 4);
    }

    return r1;
}

/* ai_beastSpAttackStep(r5=obj, r7=vars, r10, lr) -> r1; preserves r4,r6,r7;
 * r5,r8-r12 pass through unchanged. */
Next ai_beastSpAttackStep(void) {
    R1 = beast_sp_attack_step(R5, R7, R10, R1);
    RETURN_TO_CALLER();
}

/* ── ai_attack_stepTick_80EDD5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80EDD5C;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80EDD5C call_object_exitAttackState_sub_80EDD5C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80EDD5C){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack step handler (r7 = AI attack vars block, r5/r6 = object pointers).
 *
 * If no attack element is queued yet, seed the step timer with 5 frames and
 * mark the attack as element 4. Then count the step timer down; when it runs
 * out, hand the object back to object_exitAttackState.
 *
 * r1 is only ever written by object_exitAttackState, so it passes through
 * unchanged on the frames where that call does not happen. */
static u32 ai_attack_step_tick(u32 r1, u32 r5, u32 r6, u32 r7) {
    /* Element 0 means "nothing chosen yet": start a fresh attack step. */
    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        ST16(r7 + oAIAttackVars_StepTimer, 5);
        ST8(r7 + oAIAttackVars_AttackElement, 4);
    }

    /* Tick the step timer down one frame. */
    u32 timer = LD16(r7 + oAIAttackVars_StepTimer) - 1;
    ST16(r7 + oAIAttackVars_StepTimer, timer & 0xFFFF);

    /* Timer still counting (result non-negative): nothing else to do. */
    if ((s32)timer >= 0)
        return r1;

    /* Step finished: leave the attack state and take its r1. */
    return call_object_exitAttackState_sub_80EDD5C(r5, r6, r7).r1;
}

/* ai_attack_stepTick_80EDD5C(r5, r6, r7, lr) -> r1 (r1 untouched unless the exit call runs) */
Next ai_attack_stepTick_80EDD5C(void) {
    R1 = ai_attack_step_tick(R1, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackVarsTickOrExit_80EDF0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){ R0, R3 };
}

typedef struct { u32 r1, r4, r5, r6, r7; } call_battleObject_refreshSpriteAndArm_800F2C6_result;
/* register form: generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 has no typed C interface yet */
static inline call_battleObject_refreshSpriteAndArm_800F2C6_result call_battleObject_refreshSpriteAndArm_800F2C6(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_refreshSpriteAndArm_800F2C6);
    return (call_battleObject_refreshSpriteAndArm_800F2C6_result){ R1, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_battleRefreshTrackedObjectArmPos_801DBD4_result;
/* register form: generated wrapper: battleRefreshTrackedObjectArmPos_801DBD4 has no typed C interface yet */
static inline call_battleRefreshTrackedObjectArmPos_801DBD4_result call_battleRefreshTrackedObjectArmPos_801DBD4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleRefreshTrackedObjectArmPos_801DBD4);
    return (call_battleRefreshTrackedObjectArmPos_801DBD4_result){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_battle_aiAttackVarsTickOrExit_80EDF0C;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battle_aiAttackVarsTickOrExit_80EDF0C call_object_exitAttackState_battle_aiAttackVarsTickOrExit_80EDF0C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battle_aiAttackVarsTickOrExit_80EDF0C){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields and constants of the AI attack state. */
#define ATTACK_ELEMENT_TICKING   4       /* element value after the first tick */
#define AI_FLAG_FLIP_OFF         0x1000  /* AI flag: direction flip off */
#define AI_FLAG_FLIP_ON          0x2000  /* AI flag: direction flip on */
#define AI_FLAGS_FLIP_MASK       0x3000  /* both flip bits, cleared when the attack ends */

/* Advance the attack step timer for one tick of the AI attack. When the timer
 * runs out, apply the requested direction flip, refresh the sprite and arm,
 * and exit the attack state. Returns the object pointer (r5) afterwards.
 * The r1 and r3 results come from the exit call's wrapper, and r1 and r3 are
 * untouched on the early-return path, so the adapter does not write them. */
static u32 aiAttackVarsTick(u32 objectPtr, u32 objectR6, u32 attackVarsPtr) {
    /* First tick of a new attack: start the timer and mark the element. */
    if (LD8(attackVarsPtr + oAIAttackVars_AttackElement) == 0) {
        ST16(attackVarsPtr + oAIAttackVars_StepTimer, 1);
        ST8(attackVarsPtr + oAIAttackVars_AttackElement, ATTACK_ELEMENT_TICKING);
    }

    /* Count the timer down; keep going only once it has reached zero. */
    s32 timer = (s32)LD16(attackVarsPtr + oAIAttackVars_StepTimer) - 1;
    ST16(attackVarsPtr + oAIAttackVars_StepTimer, (u16)timer);
    if (timer >= 0)
        return objectPtr;

    /* Timer expired: check whether the AI requested a direction flip. */
    u32 aiFlags = call_GetAIData_Unk_44_Flag(objectPtr).r0;
    bool applyFlip = false;
    u32 flip = 0;
    if (aiFlags & AI_FLAG_FLIP_OFF) {
        applyFlip = true;
        flip = 0;
    } else if (aiFlags & AI_FLAG_FLIP_ON) {
        applyFlip = true;
        flip = 1;
    }

    /* Apply the flip and refresh the sprite and arm. The refresh calls change
     * r5, r6 and r7, so keep their latest values for the calls that follow. */
    if (applyFlip) {
        ST8(objectPtr + oBattleObject_DirectionFlip, flip);

        call_battleObject_refreshSpriteAndArm_800F2C6_result sprite =
            call_battleObject_refreshSpriteAndArm_800F2C6(objectPtr);
        objectPtr = sprite.r5;
        objectR6 = sprite.r6;
        attackVarsPtr = sprite.r7;

        call_battleRefreshTrackedObjectArmPos_801DBD4_result arm =
            call_battleRefreshTrackedObjectArmPos_801DBD4(objectPtr);
        objectPtr = arm.r5;
        objectR6 = arm.r6;
        attackVarsPtr = arm.r7;
    }

    /* Clear the flip request bits and leave the attack state. */
    call_ClearAIData_Unk_44_Flag(AI_FLAGS_FLIP_MASK, objectPtr);
    call_object_exitAttackState_battle_aiAttackVarsTickOrExit_80EDF0C(objectPtr, objectR6, attackVarsPtr);
    return objectPtr;
}

/* battle_aiAttackVarsTickOrExit_80EDF0C: r5 r6 r7 -> r5 */
Next battle_aiAttackVarsTickOrExit_80EDF0C(void) {
    R5 = aiAttackVarsTick(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitAttackByElement_80EEC70 ── */
/* ai_dispatchHitAttackByElement_80EEC70 — dispatch the AI's pending attack.
 *
 * The attack-state struct reached through r7 holds the element of the hit
 * that triggered this attack. That element selects an entry in a small jump
 * table at off_80EEC84:
 *   entry 0 -> aiAttack_windupTick_80EEC90
 *   entry 1 -> ai_frontPanelSlashAttack
 *   entry 2 -> ai_attackWaitThenCleanup
 * Note the original indexes the word table with the raw element byte
 * (`ldr r1, [r1, r0]`, no shift), so the offset is the element itself.
 *
 * The handler is entered with r0 = hit element and r1 = its own entry
 * address (the word just loaded from the table), exactly as the original's
 * `mov lr, pc; bx r1` sequence leaves them; r2, r5, r6, r7 and r10 reach it
 * untouched. Everything the handler leaves in r1, r5, r8-r12 is this
 * function's result — those registers simply stay as the call left them —
 * and the function then returns to its own caller. */

/* register form: the attack handler is reached through a code address read
 * from the jump table (the original's `mov lr, pc; bx r1`), so no typed
 * wrapper exists for it. */
static void call_hit_handler(u32 handler, u32 element) {
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void run_hit_attack(u32 attackVars) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    /* The table is indexed with the raw element byte, matching the
     * original's unshifted `ldr r1, [r1, r0]`. */
    u32 handler = LD32(A_off_80EEC84 + element);
    call_hit_handler(handler, element);
}

Next ai_dispatchHitAttackByElement_80EEC70(void) {
    run_hit_attack(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupTick_80EEC90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_setAnimation_result;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result call_object_setAnimation_sub_80EEC90(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result){ R1 };
}

typedef struct { u32 r3; bool v; } call_object_setDefaultCounterTime_result_sub_80EEC90;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_sub_80EEC90 call_object_setDefaultCounterTime_sub_80EEC90(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_sub_80EEC90){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80EEC90;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80EEC90 call_object_setFlag1_sub_80EEC90(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80EEC90){ R1, R2 };
}

/* Enemy AI attack tick (bn6f asm31.s:121661).
 *
 * r5 is the battle object, r7 the AI attack-variable block, r10 the toolkit
 * battle state (only read inside object_setDefaultCounterTime).
 *
 * While AttackElement is still 0 the attack is winding up: play the charge
 * animation, reset the counter to the default, mark the "charging" flag bit,
 * and set AttackElement to 4 (charged).  While charged, the step timer counts
 * down once per tick; when it expires the release animation (0x13) plays, the
 * timer reloads to 0x15, and the hit element becomes 4.
 *
 * r1 on exit is whatever the last called game function left there (the
 * original never sets it itself), so the typed function returns nothing and
 * the adapter leaves R1 untouched.
 */
static void ai_attack_windup_tick_sub_80EEC90(u32 obj, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* Not charged yet: start the charge-up sequence. */
        call_object_setAnimation_sub_80EEC90(0x12, obj);
        call_object_setDefaultCounterTime_sub_80EEC90(obj);
        call_object_setFlag1_sub_80EEC90(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
        ST16(vars + oAIAttackVars_StepTimer, 0xE);
        ST8(vars + oAIAttackVars_AttackElement, 4);
    } else {
        /* Charged: count the step timer down and fire when it runs out. */
        u32 timer = LD16(vars + oAIAttackVars_StepTimer);
        ST16(vars + oAIAttackVars_StepTimer, timer - 1);
        if ((s32)(timer - 1) >= 0)
            return;
        call_object_setAnimation_sub_80EEC90(0x13, obj);
        ST16(vars + oAIAttackVars_StepTimer, 0x15);
        ST16(vars + oAIAttackVars_HitElement, 4);
    }
}

/* aiAttack_windupTick_80EEC90(r5 = object, r7 = AI attack vars, r10 = battle state) -> r1 */
Next aiAttack_windupTick_80EEC90(void) {
    ai_attack_windup_tick_sub_80EEC90(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_frontPanelSlashAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r7, r10; } call_PlaySoundEffect_result_ai_frontPanelSlashAttack;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_frontPanelSlashAttack call_PlaySoundEffect_ai_frontPanelSlashAttack(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_frontPanelSlashAttack){ R2, R3, R5, R7, R10 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_frontPanelSlashAttack;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_frontPanelSlashAttack call_object_getFrontDirection_ai_frontPanelSlashAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_frontPanelSlashAttack){ R0 };
}

typedef struct { u32 r2, r3, r4, r5, r6; bool c, v; } call_object_spawnCollisionRegion_result_ai_frontPanelSlashAttack;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_ai_frontPanelSlashAttack call_object_spawnCollisionRegion_ai_frontPanelSlashAttack(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_ai_frontPanelSlashAttack){ R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_ai_frontPanelSlashAttack;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_ai_frontPanelSlashAttack call_object_getCoordinatesForPanels_ai_frontPanelSlashAttack(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_ai_frontPanelSlashAttack){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_spawn_t1_0x0_EffectObject_result_ai_frontPanelSlashAttack;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_ai_frontPanelSlashAttack call_spawn_t1_0x0_EffectObject_ai_frontPanelSlashAttack(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_ai_frontPanelSlashAttack){ R1, R2, R3, R5, R7 };
}

/* ai_frontPanelSlashAttack: 080EECCC-080EED30 THUMB, bn6f asm31.s:124322.
 * Windup on StepTimer == 0xC spawns the slash; the timer then counts down,
 * and at zero the attack object is released and HitElement is reset. */

#define SLASH_SOUND_EFFECT        0x10A        /* 0xB + 0xFF */
#define SLASH_COLLISION_FLAGS     0x705FF11u   /* r4 for object_spawnCollisionRegion */
#define SLASH_EFFECT_Z_ARG        0x00100000u  /* 0x10 << 16 */
#define SLASH_WINDUP_TIMER        0xC
#define SLASH_HIT_ELEMENT_DONE    8

typedef struct {
    u32 r1, r3, r4, r6, r7;
} SlashAttackRegs;

/* The callee-clobbered argument registers r4, r6 and r7 are restored by the
 * caller, and r1/r3 keep the values the original leaves for each path. */
static SlashAttackRegs slash_attack_step(u32 entry_r1, u32 r2, u32 entry_r3, u32 entry_r4,
                                         u32 obj, u32 entry_r6, u32 vars) {
    SlashAttackRegs out = { entry_r1, entry_r3, entry_r4, entry_r6, vars };

    /* Windup frame: play the sound and spawn the slash collision and effect */
    if (LD16(vars + oAIAttackVars_StepTimer) == SLASH_WINDUP_TIMER) {
        u32 damage, dir, panel_x, panel_y, flip;
        call_object_getCoordinatesForPanels_result_ai_frontPanelSlashAttack coords;
        call_spawn_t1_0x0_EffectObject_result_ai_frontPanelSlashAttack spawned;

        call_PlaySoundEffect_ai_frontPanelSlashAttack(SLASH_SOUND_EFFECT, r2);
        damage = LD32(vars + oAIAttackVars_Damage);
        dir = call_object_getFrontDirection_ai_frontPanelSlashAttack(obj).r0;
        panel_x = dir + LD8(obj + oBattleObject_PanelX);
        panel_y = LD8(obj + oBattleObject_PanelY);
        call_object_spawnCollisionRegion_ai_frontPanelSlashAttack(panel_x, panel_y, 4, 0,
                                         SLASH_COLLISION_FLAGS, obj, damage, 1);
        flip = call_object_getFlip(obj).r0;
        coords = call_object_getCoordinatesForPanels_ai_frontPanelSlashAttack(panel_x, panel_y);
        spawned = call_spawn_t1_0x0_EffectObject_ai_frontPanelSlashAttack(coords.r0, coords.r1,
                                                 SLASH_EFFECT_Z_ARG, (flip << 8) + 0x33);
        out.r1 = spawned.r1;
        out.r3 = spawned.r3;
    }

    /* Count the timer down; when it runs out, detach the attack object */
    {
        s32 timer = (s32)LD16(vars + oAIAttackVars_StepTimer) - 1;
        ST16(vars + oAIAttackVars_StepTimer, (u16)timer);
        if (timer < 0) {
            u32 ai_data;
            ST32(obj + oBattleObject_RelatedObject1Ptr, 0);
            ai_data = LD32(obj + oBattleObject_AIDataPtr);
            ST32(ai_data + oAIData_TempAttackObjectPtr, 0);
            ST16(vars + oAIAttackVars_HitElement, SLASH_HIT_ELEMENT_DONE);
            out.r1 = ai_data;
        }
    }

    return out;
}

Next ai_frontPanelSlashAttack(void) {
    SlashAttackRegs out = slash_attack_step(R1, R2, R3, R4, R5, R6, R7);
    R1 = out.r1;
    R3 = out.r3;
    R4 = out.r4;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitThenCleanup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackWaitThenCleanup;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackWaitThenCleanup call_object_exitAttackState_ai_attackWaitThenCleanup(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackWaitThenCleanup){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack state: count down the step timer, and once it runs out clear the
 * temp attack object references and hand the object back to its idle state.
 *
 * object      = battle object (r5, passed through to exitAttackState)
 * auxParam    = r6, passed through to exitAttackState untouched
 * attackVars  = per-object AI attack state block (r7)
 *
 * r1 out: on the cleanup path it is the AI data pointer left behind by the
 * callee chain; on the early path the original leaves it untouched, so the
 * adapter never writes it.
 */
static void attack_wait_then_cleanup(u32 object, u32 auxParam, u32 attackVars)
{
    /* First entry into this state: seed the timer and mark the element. */
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        ST16(attackVars + oAIAttackVars_StepTimer, 5);
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
    }

    /* Tick the timer; a signed underflow (0 -> -1) means time is up. */
    s32 timer = LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, timer);
    if (timer >= 0)
        return;

    /* Drop the reference to the attack object and exit the attack state. */
    ST32(object + oBattleObject_RelatedObject1Ptr, 0);
    u32 aiData = LD32(object + oBattleObject_AIDataPtr);
    ST32(aiData + oAIData_TempAttackObjectPtr, 0);
    call_object_exitAttackState_ai_attackWaitThenCleanup(object, auxParam, attackVars);
}

Next ai_attackWaitThenCleanup(void) {
    attack_wait_then_cleanup(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatchByHitElement_80EF534 ── */
/* battle_aiAttackDispatchByHitElement_80EF534: dispatch one AI attack step based on the element the attack hit
 * with. r7 points at the AI attack vars; the HitElement byte indexes a
 * two-entry handler table (SnakeArm attack-part step / plain attack tick-down),
 * and the selected handler is tail-called with r0 = element and r1 = handler
 * address (the original does mov lr,pc / bx r1, so the handler's return lands
 * back in this function's caller). Everything listed as output (r1, r4-r12) is
 * simply whatever the handler leaves behind. */

/* Helper for the indirect tail call: sets r0/r1 the way the original does,
 * then jumps to the handler address. Register form: the callee is reached
 * through a code address, not a known function name. */
static u32 call_attack_element_handler_sub_80EF534(u32 element, u32 handler)
{
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Load the hit element from the AI attack vars and run the matching handler. */
static void run_ai_attack_element_step(u32 aiVars)
{
    u32 element = LD8(aiVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EF548 + element);

    call_attack_element_handler_sub_80EF534(element, handler);
}

/* battle_aiAttackDispatchByHitElement_80EF534(r5, r6, r7 = AI attack vars, r10, lr): tail-calls the element's
 * attack handler; no results of its own besides what the handler leaves. */
Next battle_aiAttackDispatchByHitElement_80EF534(void)
{
    run_ai_attack_element_step(R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_runSnakeArmAttackPart_80EF550 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag1_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_runSnakeArmAttackPart_80EF550 call_object_setFlag1_battleObject_runSnakeArmAttackPart_80EF550(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_runSnakeArmAttackPart_80EF550){ R2 };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_battleObject_runSnakeArmAttackPart_80EF550(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r2, r3; } call_object_setDefaultCounterTime_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_battleObject_runSnakeArmAttackPart_80EF550 call_object_setDefaultCounterTime_battleObject_runSnakeArmAttackPart_80EF550(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_battleObject_runSnakeArmAttackPart_80EF550){ R2, R3 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_runSnakeArmAttackPart_80EF550 call_PlaySoundEffect_battleObject_runSnakeArmAttackPart_80EF550(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_runSnakeArmAttackPart_80EF550){ R2, R3, R5, R6, R7, R10 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_runSnakeArmAttackPart_80EF550 call_object_getFrontDirection_battleObject_runSnakeArmAttackPart_80EF550(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_runSnakeArmAttackPart_80EF550){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_runSnakeArmAttackPart_80EF550 call_object_getCoordinatesForPanels_battleObject_runSnakeArmAttackPart_80EF550(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_runSnakeArmAttackPart_80EF550){ R0, R1 };
}

typedef struct { u32 r2, r3, r5, r7; } call_spawn_t1_0x0_EffectObject_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_runSnakeArmAttackPart_80EF550 call_spawn_t1_0x0_EffectObject_battleObject_runSnakeArmAttackPart_80EF550(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_runSnakeArmAttackPart_80EF550){ R2, R3, R5, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_spawnCollisionRegion_result_battleObject_runSnakeArmAttackPart_80EF550;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_battleObject_runSnakeArmAttackPart_80EF550 call_object_spawnCollisionRegion_battleObject_runSnakeArmAttackPart_80EF550(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_battleObject_runSnakeArmAttackPart_80EF550){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results of the snake arm attack step. The original pops r4, r6 and r7 back to
 * their entry values, so they are returned unchanged. r1 is the pointer loaded
 * on the early-return path, or the collision region's r1 when the region spawns. */
typedef struct {
    u32 r1;
    u32 r4;
    u32 r6;
    u32 r7;
} SnakeArmResult;

/* One frame of the snake arm's attack. The first frame of an attack sets the
 * attack state, starts the step timer and plays the animation. Each frame counts
 * the timer down. When it runs out, the arm plays its sound, spawns the hit effect
 * at the panel in front of the object, and spawns the damaging collision region. */
static SnakeArmResult snake_arm_attack_part(u32 obj, u32 entry_vars, u32 entry_r1,
                                            u32 entry_r4, u32 entry_r6) {
    u32 vars = entry_vars;
    u32 out_r1 = entry_r1;

    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* First frame of the attack. */
        call_object_setFlag1_battleObject_runSnakeArmAttackPart_80EF550(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
        ST8(vars + oAIAttackVars_AttackElement, 1);
        ST16(vars + oAIAttackVars_StepTimer, 3);
        call_object_setAnimation_battleObject_runSnakeArmAttackPart_80EF550(0xC, obj);

        out_r1 = LD32(obj + oBattleObject_RelatedObject2Ptr);
        if (out_r1 != 0)
            ST16(out_r1 + oBattleObject_CurAnimAndCurAnimCopy, 0xC);
    }

    /* Count the step timer down. Keep going while it is still positive. */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);

    if ((s32)timer <= 0) {
        /* Timer ran out: fire the attack. */
        ST16(vars + oAIAttackVars_StepTimer, 0xC);
        call_object_setDefaultCounterTime_result_battleObject_runSnakeArmAttackPart_80EF550 counter = call_object_setDefaultCounterTime_battleObject_runSnakeArmAttackPart_80EF550(obj);

        /* asm: strh r0, [r7,#oAIAttackVars_HitElement] */
        ST16(vars + oAIAttackVars_HitElement, 4);

        /* Full charge (ChargeCycles == 2) plays 0x1C5, otherwise 0x1C6. */
        u32 sound_id;
        if (LD8(vars + oAIAttackVars_ChargeCycles) == 2)
            sound_id = 0x1C5;
        else
            sound_id = 0x1C6;
        call_PlaySoundEffect_result_battleObject_runSnakeArmAttackPart_80EF550 sound = call_PlaySoundEffect_battleObject_runSnakeArmAttackPart_80EF550(sound_id, counter.r2);
        obj = sound.r5;
        vars = sound.r7;

        /* Hit effect on the panel in front of the object. */
        u32 charge = LD8(vars + oAIAttackVars_ChargeCycles);
        u32 effect_r4 = LD8(A_byte_80EF606 + (2u - charge))
                        | (LD8(obj + oBattleObject_Alliance) << 8);
        u32 front = call_object_getFrontDirection_battleObject_runSnakeArmAttackPart_80EF550(obj).r0;
        u32 panel_x = LD8(obj + oBattleObject_PanelX);
        u32 panel_y = LD8(obj + oBattleObject_PanelY);
        call_object_getCoordinatesForPanels_result_battleObject_runSnakeArmAttackPart_80EF550 cell =
            call_object_getCoordinatesForPanels_battleObject_runSnakeArmAttackPart_80EF550(front + panel_x, panel_y);
        call_spawn_t1_0x0_EffectObject_result_battleObject_runSnakeArmAttackPart_80EF550 effect =
            call_spawn_t1_0x0_EffectObject_battleObject_runSnakeArmAttackPart_80EF550(cell.r0, cell.r1, 0x10u << 16, effect_r4);
        obj = effect.r5;
        vars = effect.r7;

        /* Damaging collision region in front of the object. */
        u32 damage = LD32(vars + oAIAttackVars_Damage);
        u32 region_index = 2u - LD8(vars + oAIAttackVars_ChargeCycles);
        u32 region_r7 = LD8(A_byte_80EF604 + region_index);
        u32 region_r4 = LD32(A_byte_80EF5FC + (region_index << 2));
        u32 front2 = call_object_getFrontDirection_battleObject_runSnakeArmAttackPart_80EF550(obj).r0;
        u32 region_x = front2 + LD8(obj + oBattleObject_PanelX);
        u32 region_y = LD8(obj + oBattleObject_PanelY);
        call_object_spawnCollisionRegion_result_battleObject_runSnakeArmAttackPart_80EF550 region =
            call_object_spawnCollisionRegion_battleObject_runSnakeArmAttackPart_80EF550(region_x, region_y, 0, 0, region_r4, obj, damage, region_r7);
        out_r1 = region.r1;
    }

    return (SnakeArmResult){ out_r1, entry_r4, entry_r6, entry_vars };
}

Next battleObject_runSnakeArmAttackPart_80EF550(void) {
    SnakeArmResult res = snake_arm_attack_part(R5, R7, R1, R4, R6);
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackTickDown_80EF608 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_clearFlag_result;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result call_object_clearFlag_battle_aiAttackTickDown_80EF608(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result){ R2 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_exitAttackState_result_battle_aiAttackTickDown_80EF608;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battle_aiAttackTickDown_80EF608 call_object_exitAttackState_battle_aiAttackTickDown_80EF608(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battle_aiAttackTickDown_80EF608){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tick down an in-progress AI attack (r7 = AI attack state, r5/r6 = battle
 * object pointers passed through to the object helpers).
 *
 * Each call decrements the attack's step timer; while it is still positive
 * there is nothing more to do this tick. Once it reaches zero, the charge
 * cycle counter is decremented too: as long as charge remains, the stored hit
 * element is reset, and on the tick where the charge runs out the object's
 * "elemental hit" flag bit is cleared and the object leaves its attack state.
 *
 * Returns the r1 value the original leaves behind: whatever
 * object_exitAttackState produced, or the incoming r1 on the early paths. */
static u32 ai_attack_tick_down(u32 r1_in, u32 object, u32 obj_state, u32 vars)
{
    u32 step_timer = LD16(vars + oAIAttackVars_StepTimer);
    step_timer -= 1;
    ST16(vars + oAIAttackVars_StepTimer, step_timer);
    if ((s32)step_timer > 0)
        return r1_in;                       /* still stepping through the attack */

    u32 charge = LD16(vars + oAIAttackVars_ChargeCycles);
    charge -= 1;
    ST16(vars + oAIAttackVars_ChargeCycles, charge);
    if (charge != 0) {
        /* Charge not spent yet: just forget the hit element for this cycle. */
        ST16(vars + oAIAttackVars_HitElement, 0);
        return r1_in;
    }

    /* Charge spent: clear the flag bit and return to the idle state. */
    call_object_clearFlag_battle_aiAttackTickDown_80EF608(1u << 22, object);
    call_object_exitAttackState_result_battle_aiAttackTickDown_80EF608 exit_state =
        call_object_exitAttackState_battle_aiAttackTickDown_80EF608(object, obj_state, vars);
    return exit_state.r1;
}

/* battle_aiAttackTickDown_80EF608
 * inputs: r5 r6 r7 lr   outputs: r1 r4 r6 r7   (r4/r6/r7 pass through) */
Next battle_aiAttackTickDown_80EF608(void) {
    /* r6 and r7 come back as they were: the original pushes and pops r4, r6 and r7, and
     * object_exitAttackState changes r6 and r7 */
    u32 saved_r6 = R6, saved_r7 = R7;
    R1 = ai_attack_tick_down(R1, R5, R6, R7);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_setWoodCharge ── */
/* Element code stored in the attack's hit data. */
#define WOOD_HIT_ELEMENT 4

/* Set up an AI's Wood charge attack: one charge cycle, Wood-element hit.
 * Returns the AI's difficulty tier. The original compares the tier with 0, but
 * every tier gets the same single charge cycle. */
static u32 set_wood_charge(u32 attack_vars) {
    u32 difficulty_tier = LD8(attack_vars + oAIAttackVars_AiDifficultyTier);

    ST16(attack_vars + oAIAttackVars_ChargeCycles, 1);
    ST16(attack_vars + oAIAttackVars_HitElement, WOOD_HIT_ELEMENT);
    return difficulty_tier;
}

/* ai_setWoodCharge(r7 = AI attack vars) -> r0 = hit element, r1 = difficulty tier */
Next ai_setWoodCharge(void) {
    u32 difficulty_tier = set_wood_charge(R7);
    R0 = WOOD_HIT_ELEMENT;
    R1 = difficulty_tier;
    SET_FLAGS_CMP(difficulty_tier, 0); /* C and V come from the tier check */
    SET_FLAGS_NZ(WOOD_HIT_ELEMENT);    /* N and Z from loading the element */
    RETURN_TO_CALLER();
}

/* ── battle_aiAttack_checkMysteryDataUnk_80F02A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result_battle_aiAttack_checkMysteryDataUnk_80F02A2;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_battle_aiAttack_checkMysteryDataUnk_80F02A2 call_GetAIDataUnk0x48Flag_battle_aiAttack_checkMysteryDataUnk_80F02A2(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_battle_aiAttack_checkMysteryDataUnk_80F02A2){ R0, R3 };
}

/* battle_aiAttack_checkMysteryDataUnk_80F02A2 (080F02A2-080F0354, THUMB).
 * Returns 1 (pass) by default. Returns 0 if the attack's timer/cycle counter is
 * nonzero and GetAIDataUnk0x48Flag's result has the mystery-data bit (0x8000) set.
 * r1 is 0x8000 if the flag was read, otherwise the entry value.
 *
 * Final flags: the original ends with `mov r0, r4` (Thumb ADDS r0, r4, #0), so C and V
 * are cleared and N/Z follow the verdict. */
#define MYSTERY_DATA_FLAG 0x8000u

typedef struct {
    u32 verdict;
    u32 r1;
} MysteryCheckResult;

static MysteryCheckResult check_mystery_data(u32 ai_data, u32 attack_vars, u32 entry_r1) {
    MysteryCheckResult out;
    out.verdict = 1;
    out.r1 = entry_r1;

    /* No timer or cycles left: nothing to check, the default verdict stands. */
    u8 timer = LD8(attack_vars + oAIAttackVars_TimerOrCycles);
    if (timer == 0)
        return out;

    /* The flag read leaves 0x8000 in r1 for the original. */
    call_GetAIDataUnk0x48Flag_result_battle_aiAttack_checkMysteryDataUnk_80F02A2 flag = call_GetAIDataUnk0x48Flag_battle_aiAttack_checkMysteryDataUnk_80F02A2(ai_data);
    out.r1 = MYSTERY_DATA_FLAG;
    if (flag.r0 & MYSTERY_DATA_FLAG)
        out.verdict = 0;
    return out;
}

/* sub_80F02A2(r5 = AI data, r7 = attack vars) -> r0 = verdict, r1 as above, C = V = 0 */
Next battle_aiAttack_checkMysteryDataUnk_80F02A2(void) {
    MysteryCheckResult res = check_mystery_data(R5, R7, R1);
    R0 = res.verdict;
    R1 = res.r1;
    SET_FLAGS_ADD(res.verdict, 0);
    RETURN_TO_CALLER();
}

/* ── playerAI_sub_80F0354 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){ R0, R1, R2 };
}

typedef struct { u32 r0, r2; } call_battle_canAllianceAct_800A772_result;
/* register form: generated wrapper: battle_canAllianceAct_800A772 has no typed C interface yet */
static inline call_battle_canAllianceAct_800A772_result call_battle_canAllianceAct_800A772(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_canAllianceAct_800A772);
    return (call_battle_canAllianceAct_800A772_result){ R0, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_SetAIDataUnk0x48Flag_result_playerAI_sub_80F0354;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result_playerAI_sub_80F0354 call_SetAIDataUnk0x48Flag_playerAI_sub_80F0354(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result_playerAI_sub_80F0354){ R3 };
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_playerAI_sub_80F0354;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_playerAI_sub_80F0354 call_ClearAIDataUnk0x48Flag_playerAI_sub_80F0354(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_playerAI_sub_80F0354){ R3 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R6 };
}

typedef struct { u32 r0, r1, r3, r5, r6, r8, r9, r10, r11, r12; } call_ai_tickPlayerCustomState_result;
/* register form: generated wrapper: ai_tickPlayerCustomState has no typed C interface yet */
static inline call_ai_tickPlayerCustomState_result call_ai_tickPlayerCustomState(u32 r2, u32 r3, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_tickPlayerCustomState);
    return (call_ai_tickPlayerCustomState_result){ R0, R1, R3, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2; } call_getCurChipInBattleHand_8010004_result;
/* register form: generated wrapper: getCurChipInBattleHand_8010004 has no typed C interface yet */
static inline call_getCurChipInBattleHand_8010004_result call_getCurChipInBattleHand_8010004(u32 r5) {
    R5 = r5;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    return (call_getCurChipInBattleHand_8010004_result){ R0, R2 };
}

typedef struct { u32 r2, r3; } call_battleObject_tickAITimerFlags_802E4E4_result;
/* register form: generated wrapper: battleObject_tickAITimerFlags_802E4E4 has no typed C interface yet */
static inline call_battleObject_tickAITimerFlags_802E4E4_result call_battleObject_tickAITimerFlags_802E4E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickAITimerFlags_802E4E4);
    return (call_battleObject_tickAITimerFlags_802E4E4_result){ R2, R3 };
}

typedef struct { u32 r0, r7; } call_battle_getAllianceEntryStatus_802E4B8_result;
/* register form: generated wrapper: battle_getAllianceEntryStatus_802E4B8 has no typed C interface yet */
static inline call_battle_getAllianceEntryStatus_802E4B8_result call_battle_getAllianceEntryStatus_802E4B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAllianceEntryStatus_802E4B8);
    return (call_battle_getAllianceEntryStatus_802E4B8_result){ R0, R7 };
}

typedef struct { u32 r1, r3; } call_sub_802F068_result;
/* register form: generated wrapper: sub_802F068 has no typed C interface yet */
static inline call_sub_802F068_result call_sub_802F068(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_802F068);
    return (call_sub_802F068_result){ R1, R3 };
}

typedef struct { u32 r0; } call_getEntryPtr_2036120_1D0_802E070_result;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result call_getEntryPtr_2036120_1D0_802E070(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result){ R0 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_playerAI_sub_80F0354;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_playerAI_sub_80F0354 call_object_setAttack0_playerAI_sub_80F0354(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_playerAI_sub_80F0354){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5, r6, r8, r9, r10, r11, r12; } call_sub_802D4C6_result;
/* register form: generated wrapper: sub_802D4C6 has no typed C interface yet */
static inline call_sub_802D4C6_result call_sub_802D4C6(u32 r2, u32 r3, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_802D4C6);
    return (call_sub_802D4C6_result){ R0, R1, R3, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354 call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354){ R0, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; bool c, v; } call_ai_useChipAttack_result_playerAI_sub_80F0354;
/* register form: generated wrapper: ai_useChipAttack has no typed C interface yet */
static inline call_ai_useChipAttack_result_playerAI_sub_80F0354 call_ai_useChipAttack_playerAI_sub_80F0354(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_useChipAttack);
    return (call_ai_useChipAttack_result_playerAI_sub_80F0354){ R1, R2, R3, R5, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6; } call_battle_lowHPTileTrigger_8010660_result;
/* register form: generated wrapper: battle_lowHPTileTrigger_8010660 has no typed C interface yet */
static inline call_battle_lowHPTileTrigger_8010660_result call_battle_lowHPTileTrigger_8010660(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_lowHPTileTrigger_8010660);
    return (call_battle_lowHPTileTrigger_8010660_result){ R0, R1, R3, R4, R5, R6 };
}

typedef struct { u32 r1; } call_object_setAttack1_result;
/* register form: generated wrapper: object_setAttack1 has no typed C interface yet */
static inline call_object_setAttack1_result call_object_setAttack1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack1);
    return (call_object_setAttack1_result){ R1 };
}

typedef struct { u32 r0, r3, r5, r8, r9, r10, r11, r12; } call_calledOnBAtkProbInit_8011764_result;
/* register form: generated wrapper: calledOnBAtkProbInit_8011764 has no typed C interface yet */
static inline call_calledOnBAtkProbInit_8011764_result call_calledOnBAtkProbInit_8011764(u32 r5) {
    R5 = r5;
    GUEST_CALL(calledOnBAtkProbInit_8011764);
    return (call_calledOnBAtkProbInit_8011764_result){ R0, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3, r5, r6, r8, r9, r10, r11, r12; } call_battle_dispatchBusterAtkHandler_result;
/* register form: generated wrapper: battle_dispatchBusterAtkHandler has no typed C interface yet */
static inline call_battle_dispatchBusterAtkHandler_result call_battle_dispatchBusterAtkHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchBusterAtkHandler);
    return (call_battle_dispatchBusterAtkHandler_result){ R0, R3, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; } call_object_setAttack2_result;
/* register form: generated wrapper: object_setAttack2 has no typed C interface yet */
static inline call_object_setAttack2_result call_object_setAttack2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack2);
    return (call_object_setAttack2_result){ R1 };
}

typedef struct { u32 r0, r3, r5, r8, r9, r10, r11, r12; } call_ai_dispatchBLeftAbility_result;
/* register form: generated wrapper: ai_dispatchBLeftAbility has no typed C interface yet */
static inline call_ai_dispatchBLeftAbility_result call_ai_dispatchBLeftAbility(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_dispatchBLeftAbility);
    return (call_ai_dispatchBLeftAbility_result){ R0, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; } call_object_setAttack3_result;
/* register form: generated wrapper: object_setAttack3 has no typed C interface yet */
static inline call_object_setAttack3_result call_object_setAttack3(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack3);
    return (call_object_setAttack3_result){ R1 };
}

typedef struct { u32 r0, r3, r5, r8, r9, r10, r11, r12; } call_battle_dispatchNaviBonusHandler_result;
/* register form: generated wrapper: battle_dispatchNaviBonusHandler has no typed C interface yet */
static inline call_battle_dispatchNaviBonusHandler_result call_battle_dispatchNaviBonusHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchNaviBonusHandler);
    return (call_battle_dispatchNaviBonusHandler_result){ R0, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_playerAI_tryExecuteAttackChip_800FB54_result;
/* register form: generated wrapper: playerAI_tryExecuteAttackChip_800FB54 has no typed C interface yet */
static inline call_playerAI_tryExecuteAttackChip_800FB54_result call_playerAI_tryExecuteAttackChip_800FB54(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(playerAI_tryExecuteAttackChip_800FB54);
    return (call_playerAI_tryExecuteAttackChip_800FB54_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r6, r7; } call_playerObject_checkDirectionButtons_800FA54_result;
/* register form: generated wrapper: playerObject_checkDirectionButtons_800FA54 has no typed C interface yet */
static inline call_playerObject_checkDirectionButtons_800FA54_result call_playerObject_checkDirectionButtons_800FA54(u32 r5) {
    R5 = r5;
    GUEST_CALL(playerObject_checkDirectionButtons_800FA54);
    return (call_playerObject_checkDirectionButtons_800FA54_result){ R0, R1, R2, R6, R7 };
}

typedef struct { u32 r0, r4, r6; } call_battle_getCrossNaviTableByte_8010332_result;
/* register form: generated wrapper: battle_getCrossNaviTableByte_8010332 has no typed C interface yet */
static inline call_battle_getCrossNaviTableByte_8010332_result call_battle_getCrossNaviTableByte_8010332(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getCrossNaviTableByte_8010332);
    return (call_battle_getCrossNaviTableByte_8010332_result){ R0, R4, R6 };
}

typedef struct { u32 r0, r6; } call_battle_GetAllianceFactionFromBattleObject_80103A8_result;
/* register form: generated wrapper: battle_GetAllianceFactionFromBattleObject_80103A8 has no typed C interface yet */
static inline call_battle_GetAllianceFactionFromBattleObject_80103A8_result call_battle_GetAllianceFactionFromBattleObject_80103A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_GetAllianceFactionFromBattleObject_80103A8);
    return (call_battle_GetAllianceFactionFromBattleObject_80103A8_result){ R0, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r8, r9, r10, r11, r12; bool z, n, c, v; } call_aiAttack_initVarsAndStart_80116AE_result;
/* register form: generated wrapper: aiAttack_initVarsAndStart_80116AE has no typed C interface yet */
static inline call_aiAttack_initVarsAndStart_80116AE_result call_aiAttack_initVarsAndStart_80116AE(u32 r0, u32 r1, u32 r2, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(aiAttack_initVarsAndStart_80116AE);
    return (call_aiAttack_initVarsAndStart_80116AE_result){ R0, R1, R2, R3, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack4_result;
/* register form: generated wrapper: object_setAttack4 has no typed C interface yet */
static inline call_object_setAttack4_result call_object_setAttack4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack4);
    return (call_object_setAttack4_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_aiAttack_startBoostedAttack_result;
/* register form: generated wrapper: aiAttack_startBoostedAttack has no typed C interface yet */
static inline call_aiAttack_startBoostedAttack_result call_aiAttack_startBoostedAttack(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(aiAttack_startBoostedAttack);
    return (call_aiAttack_startBoostedAttack_result){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3, r5, r6, r7; } call_battle_applyInvisibleClear_80106C0_result;
/* register form: generated wrapper: battle_applyInvisibleClear_80106C0 has no typed C interface yet */
static inline call_battle_applyInvisibleClear_80106C0_result call_battle_applyInvisibleClear_80106C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_applyInvisibleClear_80106C0);
    return (call_battle_applyInvisibleClear_80106C0_result){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r3, r6, r7; bool c, v; } call_object_exitAttackState_result_playerAI_sub_80F0354;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_playerAI_sub_80F0354 call_object_exitAttackState_playerAI_sub_80F0354(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_playerAI_sub_80F0354){ R3, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_battleObject_stealChipFromEnemyNavi_8010740_result;
/* register form: generated wrapper: battleObject_stealChipFromEnemyNavi_8010740 has no typed C interface yet */
static inline call_battleObject_stealChipFromEnemyNavi_8010740_result call_battleObject_stealChipFromEnemyNavi_8010740(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stealChipFromEnemyNavi_8010740);
    return (call_battleObject_stealChipFromEnemyNavi_8010740_result){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2; } call_getChip8021DA8_result_playerAI_sub_80F0354;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_playerAI_sub_80F0354 call_getChip8021DA8_playerAI_sub_80F0354(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_playerAI_sub_80F0354){ R0, R2 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_submenu_refreshChipListLine_result;
/* register form: generated wrapper: submenu_refreshChipListLine has no typed C interface yet */
static inline call_submenu_refreshChipListLine_result call_submenu_refreshChipListLine(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_refreshChipListLine);
    return (call_submenu_refreshChipListLine_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool c, v; } call_battle_drawCardToHand_800FC7C_result;
/* register form: generated wrapper: battle_drawCardToHand_800FC7C has no typed C interface yet */
static inline call_battle_drawCardToHand_800FC7C_result call_battle_drawCardToHand_800FC7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawCardToHand_800FC7C);
    return (call_battle_drawCardToHand_800FC7C_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Register mirror used while the function runs. The callees take and return
 * values in guest registers, so the current value of each one is tracked here. */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r11, r12;
} AiRegs;

typedef struct {
    u32 result;   /* 1 = acted this frame, 0 = nothing (callers ignore r0) */
    u32 r1;
    u32 r3;
    u32 r4;       /* entry values of the registers the original saves and restores */
    u32 r6;
    u32 r7;
} PlayerAiResult;

/* Does the alliance of the current battle object count as "network inverted"? */
static bool is_network_inverted(AiRegs *s) {
    call_battle_networkInvert_result r =
        call_battle_networkInvert(LD8(s->r5 + oBattleObject_Alliance));
    s->r1 = r.r1;
    s->r2 = r.r2;
    return r.r0 != 0;
}

static void dispatch_801DA48_flags(AiRegs *s, u32 flags) {
    call_dispatch_801DA48_result r = call_dispatch_801DA48(flags);
    s->r1 = r.r1; s->r2 = r.r2; s->r3 = r.r3; s->r4 = r.r4; s->r5 = r.r5;
    s->r8 = r.r8; s->r9 = r.r9; s->r11 = r.r11; s->r12 = r.r12;
}

static void dispatch_801DACC_flags(AiRegs *s, u32 flags) {
    call_dispatch_801DACC_result r = call_dispatch_801DACC(flags);
    s->r1 = r.r1; s->r2 = r.r2; s->r3 = r.r3; s->r4 = r.r4; s->r5 = r.r5;
    s->r8 = r.r8; s->r9 = r.r9; s->r11 = r.r11; s->r12 = r.r12;
}

static void set_ai_flag48(AiRegs *s, u32 flag) {
    s->r3 = call_SetAIDataUnk0x48Flag_playerAI_sub_80F0354(flag, s->r5).r3;
}

static void clear_ai_flag48(AiRegs *s, u32 flag) {
    s->r3 = call_ClearAIDataUnk0x48Flag_playerAI_sub_80F0354(flag, s->r5).r3;
}

/* Clear flag 0x40 on the dispatcher unless the alliance is network inverted. */
static void release_player_hook(AiRegs *s) {
    if (!is_network_inverted(s))
        dispatch_801DACC_flags(s, 0x40);
}

/* Drop the 0x10 flag and release the hook (common start of every attack choice). */
static void clear_charge_and_release(AiRegs *s) {
    clear_ai_flag48(s, 0x10);
    release_player_hook(s);
}

/* Normal attack: attack type comes from the buster attack probability init. */
static u32 start_prob_attack(AiRegs *s) {
    clear_charge_and_release(s);
    call_calledOnBAtkProbInit_8011764_result p = call_calledOnBAtkProbInit_8011764(s->r5);
    s->r3 = p.r3; s->r5 = p.r5; s->r8 = p.r8; s->r9 = p.r9; s->r11 = p.r11; s->r12 = p.r12;
    s->r1 = call_object_setAttack1(p.r0, s->r5).r1;
    return 1;
}

static void exit_attack_state_playerAI_sub_80F0354(AiRegs *s) {
    s->r3 = call_object_exitAttackState_playerAI_sub_80F0354(s->r5, s->r6, s->r7).r3;
}

/* Use the chip in chipWord: handle invisible clear / chip stealing, mark the AI
 * flags, refresh the chip list line, draw a card, then release the hook. */
static u32 use_chip(AiRegs *s, u32 chipWord) {
    s->r7 = chipWord;

    call_battle_applyInvisibleClear_80106C0_result inv =
        call_battle_applyInvisibleClear_80106C0(chipWord, s->r5);
    s->r3 = inv.r3; s->r5 = inv.r5;

    if (inv.r0 != 0) {
        exit_attack_state_playerAI_sub_80F0354(s);
    } else {
        call_battleObject_stealChipFromEnemyNavi_8010740_result steal =
            call_battleObject_stealChipFromEnemyNavi_8010740(s->r7, s->r5);
        s->r2 = steal.r2; s->r3 = steal.r3; s->r4 = steal.r4; s->r5 = steal.r5;

        if (steal.r0 != 0) {
            exit_attack_state_playerAI_sub_80F0354(s);
        } else {
            u32 chipId = (s->r7 << 17) >> 17;
            call_getChip8021DA8_result_playerAI_sub_80F0354 cd = call_getChip8021DA8_playerAI_sub_80F0354(chipId);
            u32 chipData = cd.r0;
            s->r2 = cd.r2;
            s->r4 = chipData;

            clear_ai_flag48(s, 0x10);
            set_ai_flag48(s, 0x40);

            s->r1 = 1;
            if ((LD8(chipData + 9) & 1) == 0 && is_network_inverted(s)) {
                s->r3 = s->r6 + 0xA0;
                u32 attackChip = LD16(s->r3 + oAIAttackVars_ChipID);
                if (attackChip != 0 && attackChip != 0x185) {
                    s->r1 = LD16(s->r3 + oAIAttackVars_Damage);
                    s->r2 = LD16(s->r3 + oAIAttackVars_AttackBoost);
                    call_submenu_refreshChipListLine_result l =
                        call_submenu_refreshChipListLine(attackChip, s->r1, s->r2);
                    s->r4 = l.r4; s->r5 = l.r5; s->r8 = l.r8; s->r9 = l.r9;
                    s->r11 = l.r11; s->r12 = l.r12;
                }
            }

            s->r3 = s->r6 + 0xA0;
            if (LD8(s->r3 + oAIAttackVars_IsInvincible) == 0
                && LD8(s->r3 + oAIAttackVars_Unk_1c) != 5) {
                s->r3 = call_battle_drawCardToHand_800FC7C(s->r5).r3;
            }
        }
    }

    release_player_hook(s);
    return 1;
}

/* Custom-state AI (stats byte >= 0x17). */
static u32 ai_handle_custom_state(AiRegs *s) {
    call_ai_tickPlayerCustomState_result t =
        call_ai_tickPlayerCustomState(s->r2, s->r3, s->r4, s->r5, s->r8, s->r9, s->r11, s->r12);
    s->r1 = t.r1; s->r3 = t.r3; s->r5 = t.r5;
    s->r8 = t.r8; s->r9 = t.r9; s->r11 = t.r11; s->r12 = t.r12;

    if (t.r0 == 1) {
        call_getCurChipInBattleHand_8010004_result c = call_getCurChipInBattleHand_8010004(s->r5);
        s->r2 = c.r2;
        return use_chip(s, c.r0);
    }
    if (t.r0 == 2)
        return start_prob_attack(s);
    return t.r0 == 0 ? 0 : 1;
}

/* Regular AI turn (stats byte < 0x17). */
static u32 ai_handle_normal_turn(AiRegs *s) {
    call_battleObject_tickAITimerFlags_802E4E4_result tm =
        call_battleObject_tickAITimerFlags_802E4E4(s->r5);
    s->r2 = tm.r2;
    s->r3 = tm.r3;

    u32 status = call_battle_getAllianceEntryStatus_802E4B8(s->r5).r0;

    if (status == 0xD) {
        u32 entry = call_getEntryPtr_2036120_1D0_802E070(LD8(s->r5 + oBattleObject_Alliance)).r0;
        s->r1 = LD16(entry + 0x30);
        if (s->r1 == 0) {
            ST8(entry + 0x54, 0);
            call_object_setAttack0_result_playerAI_sub_80F0354 a = call_object_setAttack0_playerAI_sub_80F0354(0x59, s->r5);
            s->r1 = a.r1;
            s->r2 = a.r2;
            return 1;
        }

        call_sub_802D4C6_result r =
            call_sub_802D4C6(s->r2, s->r3, s->r4, s->r5, s->r8, s->r9, s->r11, s->r12);
        s->r1 = r.r1; s->r3 = r.r3; s->r5 = r.r5;
        s->r8 = r.r8; s->r9 = r.r9; s->r11 = r.r11; s->r12 = r.r12;

        if (r.r0 == 1) {
            s->r3 = s->r6 + 0xA0;
            return use_chip(s, LD16(s->r3 + oAIAttackVars_ChipID));
        }
        if (r.r0 == 2)
            return start_prob_attack(s);
        return r.r0 == 0 ? 0 : 1;
    }

    if (status == 9) {
        call_sub_802F068_result f = call_sub_802F068(s->r5);
        s->r1 = f.r1;
        s->r3 = f.r3;
        return 1;
    }

    /* Decide what to do from the AI flag word. */
    call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354 fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(s->r5);
    u32 flags = fl.r0;
    s->r3 = fl.r3;
    s->r1 = 0x600;

    if (flags & 0x600) {
        s->r1 = 0;
        s->r2 = 0;
        call_ai_useChipAttack_result_playerAI_sub_80F0354 u =
            call_ai_useChipAttack_playerAI_sub_80F0354(flags, 0, 0, s->r4, s->r5, s->r6, s->r8, s->r9, s->r11, s->r12);
        s->r1 = u.r1; s->r2 = u.r2; s->r3 = u.r3; s->r5 = u.r5;
        s->r8 = u.r8; s->r9 = u.r9; s->r11 = u.r11; s->r12 = u.r12;
        return 1;
    }

    call_battle_lowHPTileTrigger_8010660_result lh = call_battle_lowHPTileTrigger_8010660(s->r5);
    s->r1 = lh.r1; s->r3 = lh.r3; s->r4 = lh.r4; s->r5 = lh.r5;
    if (lh.r0 != 0)
        return 1;

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(s->r5);
    flags = fl.r0;
    s->r3 = fl.r3;

    s->r1 = 0x20;
    if (flags & 0x20) {
        clear_charge_and_release(s);
        s->r1 = call_object_setAttack1(0x16, s->r5).r1;
        return 1;
    }

    s->r1 = 1;
    if (flags & 1)
        return start_prob_attack(s);

    s->r1 = 2;
    if (flags & 2) {
        /* Buster attack */
        clear_charge_and_release(s);
        call_battle_dispatchBusterAtkHandler_result b = call_battle_dispatchBusterAtkHandler(s->r5);
        s->r3 = b.r3; s->r5 = b.r5; s->r8 = b.r8; s->r9 = b.r9; s->r11 = b.r11; s->r12 = b.r12;
        u32 power = LD8(s->r6 + oAIData_BPwrAtk);
        s->r1 = power;
        if (power >= 0x21 && power <= 0x26)
            s->r1 = call_object_setAttack2(b.r0, s->r5).r1;
        else
            s->r1 = call_object_setAttack1(b.r0, s->r5).r1;
        return 1;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(s->r5);
    flags = fl.r0;
    s->r3 = fl.r3;
    s->r1 = 0x10;
    if (flags & 0x10) {
        /* B+Left ability */
        clear_charge_and_release(s);
        call_ai_dispatchBLeftAbility_result b =
            call_ai_dispatchBLeftAbility(s->r2, s->r3, s->r4, s->r5, s->r6,
                                         s->r8, s->r9, s->r11, s->r12);
        s->r3 = b.r3; s->r5 = b.r5; s->r8 = b.r8; s->r9 = b.r9; s->r11 = b.r11; s->r12 = b.r12;
        s->r1 = call_object_setAttack3(b.r0, s->r5).r1;
        return 1;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(s->r5);
    flags = fl.r0;
    s->r3 = fl.r3;
    s->r1 = 0x10000000;
    if (flags & 0x10000000) {
        /* Navi bonus */
        clear_charge_and_release(s);
        call_battle_dispatchNaviBonusHandler_result b = call_battle_dispatchNaviBonusHandler(s->r5);
        s->r3 = b.r3; s->r5 = b.r5; s->r8 = b.r8; s->r9 = b.r9; s->r11 = b.r11; s->r12 = b.r12;
        s->r1 = call_object_setAttack1(b.r0, s->r5).r1;
        return 1;
    }

    /* Try to play an attack chip from the hand; 0xFFFF means none was chosen. */
    call_playerAI_tryExecuteAttackChip_800FB54_result ex =
        call_playerAI_tryExecuteAttackChip_800FB54(s->r5, s->r8, s->r9, s->r11, s->r12);
    s->r2 = ex.r2; s->r4 = ex.r4; s->r5 = ex.r5;
    s->r8 = ex.r8; s->r9 = ex.r9; s->r11 = ex.r11; s->r12 = ex.r12;
    s->r3 = 0xFFFF;
    if (ex.r0 != 0xFFFF)
        return use_chip(s, ex.r0);

    call_playerObject_checkDirectionButtons_800FA54_result dir =
        call_playerObject_checkDirectionButtons_800FA54(s->r5);
    s->r1 = dir.r1;
    s->r2 = dir.r2;

    if (dir.r0 != 0) {
        call_battle_getCrossNaviTableByte_8010332_result cross =
            call_battle_getCrossNaviTableByte_8010332(s->r5);
        s->r4 = cross.r4;
        call_battle_GetAllianceFactionFromBattleObject_80103A8_result fac =
            call_battle_GetAllianceFactionFromBattleObject_80103A8(s->r5);
        s->r1 = cross.r0;
        s->r2 = fac.r0;
        call_aiAttack_initVarsAndStart_80116AE_result st =
            call_aiAttack_initVarsAndStart_80116AE(dir.r0, cross.r0, fac.r0, s->r5, s->r6);
        s->r1 = st.r1; s->r2 = st.r2; s->r3 = st.r3; s->r5 = st.r5;
        s->r8 = st.r8; s->r9 = st.r9; s->r11 = st.r11; s->r12 = st.r12;
        return st.r0;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(s->r5);
    flags = fl.r0;
    s->r3 = fl.r3;
    s->r1 = 0x3000;
    if (flags & 0x3000) {
        call_object_setAttack4_result a = call_object_setAttack4(0x3B, s->r5);
        s->r1 = a.r1;
        s->r2 = a.r2;
        return a.r0;
    }

    u32 teardown = LD8(s->r6 + oAIData_AttackTeardownScratch);
    if (teardown != 0) {
        call_battle_getCrossNaviTableByte_8010332_result cross =
            call_battle_getCrossNaviTableByte_8010332(s->r5);
        s->r4 = cross.r4;
        s->r1 = cross.r0;
        call_aiAttack_startBoostedAttack_result bo =
            call_aiAttack_startBoostedAttack(teardown, cross.r0, s->r4, s->r5, s->r6);
        s->r1 = bo.r1; s->r3 = bo.r3; s->r5 = bo.r5;
        s->r8 = bo.r8; s->r9 = bo.r9; s->r11 = bo.r11; s->r12 = bo.r12;
    }
    return 0;
}

static PlayerAiResult playerAI_sub_80F0354_typed(u32 r3, u32 r4, u32 r5, u32 r8,
                                                  u32 r9, u32 r11, u32 r12,
                                                  u32 r6, u32 r7) {
    AiRegs regs = { 0, 0, r3, r4, r5, 0, 0, r8, r9, r11, r12 };
    AiRegs *s = &regs;
    u32 result;

    s->r6 = LD32(s->r5 + oBattleObject_AIDataPtr);

    /* Keep the dispatcher hook in sync with the alliance. */
    if (!is_network_inverted(s)) {
        call_battle_canAllianceAct_800A772_result act =
            call_battle_canAllianceAct_800A772(LD8(s->r5 + oBattleObject_Alliance), s->r5);
        s->r2 = act.r2;
        if (act.r0 != 0)
            dispatch_801DA48_flags(s, 0x40);
        else
            dispatch_801DACC_flags(s, 0x40);
    }

    /* Idle phase: set up once, then count down the timer. */
    if (LD8(s->r5 + oBattleObject_CurPhase) == 0) {
        if (LD8(s->r5 + oBattleObject_PhaseInitialized) == 0) {
            dispatch_801DA48_flags(s, 2);
            ST16(s->r5 + oBattleObject_Timer, 0xA);
            set_ai_flag48(s, 0x10);
            clear_ai_flag48(s, 0x40);
            ST8(s->r5 + oBattleObject_PhaseInitialized, 4);
        }
        u32 timer = LD16(s->r5 + oBattleObject_Timer) - 1;
        ST16(s->r5 + oBattleObject_Timer, timer);
        if ((s32)timer <= 0)
            ST16(s->r5 + oBattleObject_CurPhaseAndPhaseInitialized, 4);
    }

    s->r1 = 0x2C;
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result stats =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, s->r5);

    if ((s32)stats.r0 >= 0x17)
        result = ai_handle_custom_state(s);
    else
        result = ai_handle_normal_turn(s);

    /* r4, r6, r7 are saved/restored by the original: hand back their entry values. */
    PlayerAiResult out = { result, s->r1, s->r3, r4, r6, r7 };
    return out;
}

/* playerAI_sub_80F0354(r3, r4, r5 = battle object, r8, r9, r11, r12) -> r1, r3 (r5/r8/r9/r10/r11/r12 left by callees) */
Next playerAI_sub_80F0354(void) {
    PlayerAiResult out = playerAI_sub_80F0354_typed(R3, R4, R5, R8, R9, R11, R12, R6, R7);
    R1 = out.r1;
    R3 = out.r3;
    R4 = out.r4;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_104 ── */
/* nullsub_104 does nothing; it exists only to fill a call slot in its caller. */
static void nullsub_104_noop(void) {
}

Next nullsub_104(void) {
    nullsub_104_noop();
    RETURN_TO_CALLER();
}

/* ── battleObject_aiHandleChipsAndFlinchZ_80F0608 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_aiHandleChipsAndFlinchZ_80F0608;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_aiHandleChipsAndFlinchZ_80F0608 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_aiHandleChipsAndFlinchZ_80F0608(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_aiHandleChipsAndFlinchZ_80F0608){ R0, R1, R6 };
}

typedef struct { u32 r0; } call_battle_getObjectAllianceTeam_800F49E_result;
/* register form: generated wrapper: battle_getObjectAllianceTeam_800F49E has no typed C interface yet */
static inline call_battle_getObjectAllianceTeam_800F49E_result call_battle_getObjectAllianceTeam_800F49E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getObjectAllianceTeam_800F49E);
    return (call_battle_getObjectAllianceTeam_800F49E_result){ R0 };
}

typedef struct { u32 r0; } call_getBattleHandAddr_8010018_result;
/* register form: generated wrapper: getBattleHandAddr_8010018 has no typed C interface yet */
static inline call_getBattleHandAddr_8010018_result call_getBattleHandAddr_8010018(u32 r0) {
    R0 = r0;
    GUEST_CALL(getBattleHandAddr_8010018);
    return (call_getBattleHandAddr_8010018_result){ R0 };
}

typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_aiHandleChipsAndFlinchZ_80F0608(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* battleObject_aiHandleChipsAndFlinchZ_80F0608: 080F0608-080F06CE THUMB, bn6f asm31.s:127677
 * Entry r5 = battle object. Chip AI charges a power-up counter when the battle is not
 * paused; then the flinch/Z logic runs. r4 and r6 are restored by the original's pop, and
 * nothing here changes flags that callers read. */

#define NAVI_STAT_CHIP_GATE    0x29   /* stat byte gating chip charging */
#define NAVI_STAT_FLINCH_GATE  0x2C   /* stat byte gating the flinch/Z logic */
#define ALLIANCE_TEAM_CHECK    5      /* alliance value treated as the chip-AI team */
#define CHIP_FLAG_USABLE       0x02   /* chip flag bit: chip may be charged */
#define CHIP_KIND_CHARGEABLE   1      /* chip type byte that allows charging */
#define CHARGE_READY_TIME      15     /* minimum charge time before a power attack fires */
#define CHARGE_RESET_TIME      10     /* charge time written after a power attack */
#define DEFAULT_CHARGE_LIMIT   100
#define FLINCH_Z_MATCH         0x18   /* stat value that snaps Z to the high value */
#define FLINCH_Z_HIGH          0x140000
#define CUR_ACTION_HOLD        0x50
#define OBJECT_FLAG_BIT_31     0x80000000u

/* Finds the power-counter slot this navi may charge. Returns false when no charge applies.
 * On success, *slot is the 16-bit counter address and *limit is the value it must stay below. */
static bool find_charge_slot(u32 obj, u32 *slot, u32 *limit) {
    u32 charge_limit = DEFAULT_CHARGE_LIMIT;

    u32 gate_a = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_aiHandleChipsAndFlinchZ_80F0608(NAVI_STAT_CHIP_GATE, obj).r0;
    if (gate_a == ALLIANCE_TEAM_CHECK) {
        u32 team = call_battle_getObjectAllianceTeam_800F49E(obj).r0;
        if (team == 0xFF)
            return false;
        if ((s32)team < (s32)LD32(A_byte_8021300))
            return false;
        charge_limit = LD8(A_powerChargeLimitTable_802136D + team);
    } else {
        u32 gate_b = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_aiHandleChipsAndFlinchZ_80F0608(NAVI_STAT_FLINCH_GATE, obj).r0;
        if (gate_b != ALLIANCE_TEAM_CHECK && gate_b != 0x11)
            return false;
    }

    /* Look up the chip in this object's hand. */
    u32 hand = call_getBattleHandAddr_8010018(LD8(obj + oBattleObject_Alliance)).r0;
    u32 chip_id = LD16(hand + (LD8(hand) << 1) + 2);
    u32 chip = call_getChip8021DA8(chip_id).r0;
    if ((LD8(chip + 9) & CHIP_FLAG_USABLE) == 0)
        return false;
    if (LD8(chip + 4) != CHIP_KIND_CHARGEABLE)
        return false;

    /* Counter slot for this hand entry. */
    u32 counter = hand + (LD8(hand) << 1) + 0x26;
    if ((s32)LD16(counter) >= (s32)charge_limit)
        return false;

    *slot = counter;
    *limit = charge_limit;
    return true;
}

/* Charges the chip power counter (or clears it when the AI is not holding the button). */
static void charge_chip_power(u32 obj) {
    u32 slot, limit;
    if (!find_charge_slot(obj, &slot, &limit))
        return;

    u32 ai = LD32(obj + oBattleObject_AIDataPtr);
    if (LD8(ai + oAIData_PwrAtkButton) != 1) {
        ST16(slot, 0);
        return;
    }
    if ((s32)LD8(ai + oAIData_PwrAtkCurChargeTime) < CHARGE_READY_TIME)
        return;

    ST8(ai + oAIData_PwrAtkCurChargeTime, CHARGE_RESET_TIME);
    ST16(slot, LD16(slot) + 1);
}

/* Sets the object's Z from the flinch gates. */
static void update_flinch_z(u32 obj) {
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_aiHandleChipsAndFlinchZ_80F0608(NAVI_STAT_CHIP_GATE, obj).r0 != 0)
        return;

    u32 flinch_stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_aiHandleChipsAndFlinchZ_80F0608(NAVI_STAT_FLINCH_GATE, obj).r0;
    if (flinch_stat == FLINCH_Z_MATCH) {
        ST32(obj + oBattleObject_Z, FLINCH_Z_HIGH);
        return;
    }
    if (LD8(obj + oBattleObject_CurAction) == CUR_ACTION_HOLD)
        return;
    if (call_object_getFlag_battleObject_aiHandleChipsAndFlinchZ_80F0608(obj) & OBJECT_FLAG_BIT_31)
        return;

    ST32(obj + oBattleObject_Z, 0);
}

static void battleObject_aiHandleChipsAndFlinchZ(u32 obj) {
    /* The chip charge runs only when battle_isPaused leaves Z set. */
    if (call_battle_isPaused().z)
        charge_chip_power(obj);
    update_flinch_z(obj);
}

Next battleObject_aiHandleChipsAndFlinchZ_80F0608(void) {
    battleObject_aiHandleChipsAndFlinchZ(R5);
    RETURN_TO_CALLER();
}

/* ── battle_EndRelatedObject2Anim_80F06CE ── */
/* battle_EndRelatedObject2Anim_80F06CE(r4, r5 = battle object):
 * If the battle object has a secondary ("related object 2") sprite attached,
 * end its current animation. Flags reflect the animation-end call when it runs,
 * or the null-check test otherwise. */
Next battle_EndRelatedObject2Anim_80F06CE(void) {
    u32 related = LD32(R5 + oBattleObject_RelatedObject2Ptr);

    R0 = related;
    if (related != 0) {
        GUEST_CALL(battle_EndObjectCurrentAnim_80C44D2);
    } else {
        SET_FLAGS_NZ(related);
    }

    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_80F153C ── */
/* ai_dispatchAttackStep_80F153C -- AI attack dispatcher (bn6f asm31.s).
 *
 * Reads the routine selector from the AI attack-vars block pointed to by r7
 * and jumps to one of the two handlers in the table at off_80F1550.  The
 * handler is entered with r0 = selector byte, r1 = its own address and
 * r3/r5/r6/r7 passed through untouched; the values it leaves behind in
 * r1, r5 and r8-r12 are ai_dispatchAttackStep_80F153C's outputs, so they never pass through
 * C values here -- the guest call leaves them in the guest registers directly. */

/* register form: the call target comes from the dispatch table, and the
 * handler's outputs live in guest registers, not in C return values. */
static void run_attack_handler(u32 selector, u32 handler,
                               u32 passR3, u32 passR5, u32 passR6, u32 varsPtr) {
    /* The original pushes r7 before the call and pops it afterwards, so the
     * attack-vars pointer survives even if the handler clobbers r7. */
    u32 savedR7 = R7;

    R0 = selector;   /* handler's argument: the selector byte */
    R1 = handler;    /* as in the original, r1 holds the target address */
    R3 = passR3;
    R5 = passR5;
    R6 = passR6;
    R7 = varsPtr;

    GUEST_CALL_ADDR(handler);

    R7 = savedR7;
}

/* Typed body of ai_dispatchAttackStep_80F153C: pick the handler for the current AI attack
 * step and run it. */
static void dispatch_ai_attack_sub_80F153C(u32 varsPtr, u32 passR3, u32 passR5, u32 passR6) {
    u32 selector = LD8(varsPtr + oAIAttackVars_HitElement);
    u32 handler  = LD32(A_off_80F1550 + selector);   /* table is byte-indexed */
    run_attack_handler(selector, handler, passR3, passR5, passR6, varsPtr);
}

/* ai_dispatchAttackStep_80F153C(r3, r5, r6, r7 = attack vars) -> r1 r5 r8 r9 r10 r11 r12 */
Next ai_dispatchAttackStep_80F153C(void) {
    dispatch_ai_attack_sub_80F153C(R7, R3, R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_80F1558 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_t3_spawnAttackObjectWithSource_result;
/* register form: generated wrapper: t3_spawnAttackObjectWithSource has no typed C interface yet */
static inline call_t3_spawnAttackObjectWithSource_result call_t3_spawnAttackObjectWithSource(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(t3_spawnAttackObjectWithSource);
    return (call_t3_spawnAttackObjectWithSource_result){ R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; } call_object_getFlip_result_sub_80F1558;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_sub_80F1558 call_object_getFlip_sub_80F1558(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_sub_80F1558){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_80F1558;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_80F1558 call_spawn_t1_0x0_EffectObject_sub_80F1558(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_80F1558){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80F1558;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80F1558 call_PlaySoundEffect_sub_80F1558(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80F1558){ R1, R2, R3, R5, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-object AI step (bn6f sub_80F1558).
 * While the step timer runs, count it down. When it expires, cast the attack,
 * spawn its effect and play the hit sound. The callees leave the object and
 * attack-vars pointers in the registers their results name, and later steps
 * read those returned values. */
static void attack_ai_step(u32 obj, u32 vars, u32 r3_in) {
    /* First frame: arm the attack and start the countdown. */
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(obj + oBattleObject_CurAnim, 0x13);
        ST16(vars + oAIAttackVars_StepTimer, 8);
        return;
    }

    /* Count down. Keep waiting while the timer is still positive (signed 32-bit
     * compare, as the original's bgt after SUBS). */
    s32 timer = (s32)LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, (u16)timer);
    if (timer > 0)
        return;

    /* Timer expired: play the attack animation and spawn the attack object. */
    ST8(obj + oBattleObject_CurAnim, 0x14);
    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    u32 init_flag = LD8(vars + oAIAttackVars_InitFlag);
    u32 damage = LD32(vars + oAIAttackVars_Damage);
    call_t3_spawnAttackObjectWithSource_result spawn =
        call_t3_spawnAttackObjectWithSource(panel_x, panel_y, init_flag, r3_in, 2, obj, damage);
    obj = spawn.r5;
    vars = spawn.r7;

    /* Effect at the object's position. Its parameter carries the facing in bits 8 and up. */
    call_object_getFlip_result_sub_80F1558 flip = call_object_getFlip_sub_80F1558(obj);
    u32 effect_param = 0x2A | (flip.r0 << 8);
    u32 pos_x = LD32(obj + oBattleObject_X);
    u32 pos_y = LD32(obj + oBattleObject_Y);
    call_spawn_t1_0x0_EffectObject_result_sub_80F1558 effect =
        call_spawn_t1_0x0_EffectObject_sub_80F1558(pos_x, pos_y, 0, effect_param);

    /* Hit sound effect (0x2E + 0xFF), using the r2 that the effect spawn returned. */
    call_PlaySoundEffect_result_sub_80F1558 sound = call_PlaySoundEffect_sub_80F1558(0x2E + 0xFF, effect.r2);
    vars = sound.r7;

    /* Mark the hit element. */
    ST16(vars + oAIAttackVars_HitElement, 4);
}

/* sub_80F1558: inputs r3, r5 = battle object, r7 = attack vars.
 * The callee wrappers overwrite r4 and r6 (their argument registers), and the
 * original pops the caller's values back, so save them on entry and restore them. */
Next sub_80F1558(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    attack_ai_step(R5, R7, R3);
    /* register form: the callee wrappers take r4/r6 as arguments and leave them
     * changed; the original's pop restores the entry values, which no typed result carries. */
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackWaitEnd;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackWaitEnd call_object_exitAttackState_ai_attackWaitEnd(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackWaitEnd){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_attackWaitEnd (080F15AA): attack wait step.
 * First call: set the attack element to 4 and arm a 30-frame wait timer.
 * Later calls: count the timer down. When it runs out, clear the object's
 * animation and leave the attack state. r1 and r3 are returned unchanged
 * unless the exit call runs, which overwrites them. */

#define ATTACK_ELEMENT_WAIT_END 4
#define ATTACK_WAIT_FRAMES      0x1E

typedef struct {
    u32 r1;
    u32 r3;
} AttackWaitResult;

static AttackWaitResult ai_attackWaitEnd_body(u32 r1, u32 r3, u32 battleObject,
                                              u32 r6, u32 attackVars) {
    AttackWaitResult out = { r1, r3 };
    u32 element = LD8(attackVars + oAIAttackVars_AttackElement);

    if (element == 0) {
        /* Start the wait: switch to the wait-end element and arm the timer. */
        ST8(attackVars + oAIAttackVars_AttackElement, ATTACK_ELEMENT_WAIT_END);
        ST16(attackVars + oAIAttackVars_StepTimer, ATTACK_WAIT_FRAMES);
        return out;
    }

    /* Count the timer down; the stored value is 16 bits, the branch test is signed. */
    s32 remaining = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)remaining);
    if (remaining > 0)
        return out;

    /* Timer expired: stop the animation and leave the attack state. */
    ST8(battleObject + oBattleObject_CurAnim, 0);
    call_object_exitAttackState_result_ai_attackWaitEnd exitResult =
        call_object_exitAttackState_ai_attackWaitEnd(battleObject, r6, attackVars);
    out.r1 = exitResult.r1;
    out.r3 = exitResult.r3;
    return out;
}

/* ai_attackWaitEnd: r5 = battle object, r6 = extra argument, r7 = attack vars
 * -> r1, r3 (r1/r3 are passed through unless the exit call runs) */
Next ai_attackWaitEnd(void) {
    AttackWaitResult out = ai_attackWaitEnd_body(R1, R3, R5, R6, R7);
    R1 = out.r1;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_80F15CE ── */
/* AI attack dispatcher. The AI attack vars struct holds a selector byte; this
 * routine reads it, looks up one of seven attack handlers in the table at
 * off_80F15E0, and calls it with r0 = selector and r1 = handler address (the
 * original's "mov lr, pc / bx r1"). The handler returns straight back here,
 * and everything it leaves in r1 and r5, r8-r12 passes through to this
 * routine's caller; r7 (the attack vars pointer) is preserved. */

/* Calls an attack handler through its code address, mirroring the original's
 * "mov lr, pc; bx r1" dispatch.
 * Register form: the call goes through a computed code address, and the
 * handler's results must stay in the guest registers (r1, r5, r8-r12) so
 * they reach ai_dispatchAttackStep_80F15CE's caller untouched. */
static u32 call_attack_handler_sub_80F15CE(u32 handler, u32 attackIndex) {
    R0 = attackIndex;   /* selector byte, as the original passes it */
    R1 = handler;       /* the table entry is still live in r1 at the call */
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the attack selector from the AI attack vars and run the matching
 * handler. The handler leaves its results in r1/r5/r8-r12, which stay in the
 * guest registers for the caller of ai_dispatchAttackStep_80F15CE. */
static void run_ai_attack_sub_80F15CE(u32 attackVars) {
    u32 attackIndex = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80F15E0 + attackIndex);
    call_attack_handler_sub_80F15CE(handler, attackIndex);
}

/* ai_dispatchAttackStep_80F15CE(r5, r6, r7 = AI attack vars) -> r1 r5 r8 r9 r10 r11 r12
 * The outputs are exactly what the dispatched handler leaves behind, so the
 * adapter computes nothing itself. */
Next ai_dispatchAttackStep_80F15CE(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_ai_attack_sub_80F15CE(R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWood ── */
/* Wood attack AI step. The first call arms the attack. Later calls count the
 * step timer down, switch the battle object's animation at the midpoint, and
 * set the hit element once the timer has run out.
 * Register contract: inputs r5 (battle object), r7 (attack vars); flags and r0 clobbered. */

enum {
    ELEMENT_WOOD = 4,
    ANIM_WOOD_START = 0x11,
    ANIM_WOOD_MIDPOINT = 0x12,
    WOOD_STEP_TIMER_START = 0x23,
    WOOD_STEP_TIMER_MIDPOINT = 0x1E,
};

static void ai_attack_step_wood(u32 battleObj, u32 attackVars) {
    u32 timer;

    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        /* First call: arm the attack and start the animation and timer. */
        ST8(attackVars + oAIAttackVars_AttackElement, ELEMENT_WOOD);
        ST8(battleObj + oBattleObject_CurAnim, ANIM_WOOD_START);
        ST16(attackVars + oAIAttackVars_StepTimer, WOOD_STEP_TIMER_START);
        return;
    }

    /* Count down. The comparisons use the full 32-bit result, so a timer
     * of 0 wraps to -1 and takes the hit path below. */
    timer = (u32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, timer);

    if (timer == WOOD_STEP_TIMER_MIDPOINT) {
        ST8(battleObj + oBattleObject_CurAnim, ANIM_WOOD_MIDPOINT);
        return;
    }
    if ((s32)timer > 0)
        return;

    /* Timer exhausted: mark the hit element. The original stores to
     * [r7, #oAIAttackVars_HitElement]; the machine C dropped that offset. */
    ST16(attackVars + oAIAttackVars_HitElement, ELEMENT_WOOD);
}

Next ai_attackStepWood(void) {
    ai_attack_step_wood(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_lungeForwardThreePanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_ai_lungeForwardThreePanels;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_ai_lungeForwardThreePanels call_object_canMove_ai_lungeForwardThreePanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_ai_lungeForwardThreePanels){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_lungeForwardThreePanels;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_lungeForwardThreePanels call_object_getFrontDirection_ai_lungeForwardThreePanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_lungeForwardThreePanels){ R0 };
}

typedef struct { u32 r0, r2, r3, r4, r5; bool c, v; } call_object_checkPanelParameters_result_ai_lungeForwardThreePanels;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_ai_lungeForwardThreePanels call_object_checkPanelParameters_ai_lungeForwardThreePanels(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_ai_lungeForwardThreePanels){ R0, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; bool c, v; } call_object_reservePanel_result_ai_lungeForwardThreePanels;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_ai_lungeForwardThreePanels call_object_reservePanel_ai_lungeForwardThreePanels(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_ai_lungeForwardThreePanels){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_ai_lungeForwardThreePanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_lungeForwardThreePanels;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_lungeForwardThreePanels call_object_setFlag1_ai_lungeForwardThreePanels(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_lungeForwardThreePanels){ R1, R2 };
}

/* AI lunge: attempt to move the battle object 3 panels forward.
 *
 * If the object can't move (object_canMove sets Z), or if the candidate panel
 * fails validation (checkPanelParameters returns 0), we record a "stall" status
 * in the AI vars and return.
 *
 * On success we record the target panel, reserve both the target and the
 * object's current panel, clear the collision region, and mark the object
 * as CANNOT_SLIDE so the engine won't try to reposition it again.
 *
 * Returns the final value of r1 (which comes from object_canMove on the
 * can't-move path, panelY on the invalid-panel path, or object_setFlag1
 * on the success path).  R5 is preserved unchanged. */
static u32 ai_lunge_forward(u32 obj, u32 ai_vars) {
    call_object_canMove_result_ai_lungeForwardThreePanels cm = call_object_canMove_ai_lungeForwardThreePanels(obj);
    if (cm.z) {
        /* Object cannot move this tick — record a no-action step. */
        ST16(ai_vars + oAIAttackVars_StepTimer, 2);
        ST16(ai_vars + oAIAttackVars_HitElement, 0xC);
        return cm.r1;
    }

    /* Candidate panel: X = currentX + frontDirection*3, Y unchanged. */
    u32 target_x = call_object_getFrontDirection_ai_lungeForwardThreePanels(obj).r0 * 3u
                 + (u32)LD8(obj + oBattleObject_PanelX);
    u32 target_y = (u32)LD8(obj + oBattleObject_PanelY);

    /* Validate the candidate against the stored panel parameters. */
    u32 param_lo = LD32(A_dword_80F168C);
    u32 param_hi = LD32(A_dword_80F1690);
    call_object_checkPanelParameters_result_ai_lungeForwardThreePanels check =
        call_object_checkPanelParameters_ai_lungeForwardThreePanels(target_x, target_y, param_lo, param_hi);

    if (check.r0 == 0) {
        /* Invalid panel — same stall status, but r1 holds the Y we saved
         * on the stack (the original's pop restores it after the call). */
        ST16(ai_vars + oAIAttackVars_StepTimer, 2);
        ST16(ai_vars + oAIAttackVars_HitElement, 0xC);
        return target_y;
    }

    /* Panel is valid: record the target, then reserve both target and current. */
    ST8(ai_vars + oAIAttackVars_TargetPanelX, target_x);
    ST8(ai_vars + oAIAttackVars_TargetPanelY, target_y);
    call_object_reservePanel_ai_lungeForwardThreePanels(target_x, target_y, obj);

    u32 cur_x = (u32)LD8(obj + oBattleObject_PanelX);
    u32 cur_y = (u32)LD8(obj + oBattleObject_PanelY);
    ST8(obj + oBattleObject_FuturePanelX, cur_x);
    ST8(obj + oBattleObject_FuturePanelY, cur_y);
    call_object_reservePanel_ai_lungeForwardThreePanels(cur_x, cur_y, obj);

    /* Drop the old collision footprint and lock the object in place. */
    call_object_clearCollisionRegion_ai_lungeForwardThreePanels(obj);
    call_object_setFlag1_result_ai_lungeForwardThreePanels sf =
        call_object_setFlag1_ai_lungeForwardThreePanels(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Success: 2-step animation with hit element 8; r1 comes from setFlag1. */
    ST16(ai_vars + oAIAttackVars_StepTimer, 2);
    ST16(ai_vars + oAIAttackVars_HitElement, 8);
    return sf.r1;
}

Next ai_lungeForwardThreePanels(void) {
    R1 = ai_lunge_forward(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_stepMoveAttackToTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_stepMoveAttackToTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_stepMoveAttackToTargetPanel;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_stepMoveAttackToTargetPanel call_object_updateCollisionPanels_ai_stepMoveAttackToTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_stepMoveAttackToTargetPanel){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_stepMoveAttackToTargetPanel (080F1694): count down the attack's step timer.
 * While the timer is still running (more than 1 before this step), do nothing.
 * When it runs out, snap the attacker onto the target panel, refresh its
 * position and collision panels, and set its hit element to 0x10.
 * Outputs r1 and r3 are whatever the collision update leaves; the branch that
 * skips the update leaves them untouched. */
static void step_move_attack_to_target_panel(u32 attackerObj, u32 attackVars) {
    /* Decrement the timer as a signed 32-bit value so 0 becomes -1, as the
     * original's SUBS does. The branch is taken only when the result is > 0. */
    s32 stepTimerLeft = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)stepTimerLeft);
    if (stepTimerLeft > 0)
        return;

    /* Read both target coordinates before writing, as the original does. */
    u8 targetX = LD8(attackVars + oAIAttackVars_TargetPanelX);
    u8 targetY = LD8(attackVars + oAIAttackVars_TargetPanelY);
    ST8(attackerObj + oBattleObject_PanelX, targetX);
    ST8(attackerObj + oBattleObject_PanelY, targetY);

    call_object_setCoordinatesFromPanels_ai_stepMoveAttackToTargetPanel(attackerObj);
    call_object_updateCollisionPanels_ai_stepMoveAttackToTargetPanel(attackerObj);

    /* The disassembly stores 0x10 at oAIAttackVars_HitElement. */
    ST16(attackVars + oAIAttackVars_HitElement, 0x10);
}

/* ai_stepMoveAttackToTargetPanel(r5 = attacker object, r7 = attack vars) */
Next ai_stepMoveAttackToTargetPanel(void) {
    step_move_attack_to_target_panel(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackPhaseStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackPhaseStep;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackPhaseStep call_object_exitAttackState_ai_attackPhaseStep(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackPhaseStep){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Decrements the step timer and stores it back. Returns true while the timer is still
 * running, i.e. the original's "bgt" after the subtract (signed result > 0). */
static bool tick_step_timer_ai_attackPhaseStep(u32 attackVars) {
    s32 remaining = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)remaining);
    return remaining > 0;
}

/* Attack-phase step. The wind-up element (0) runs its timer, then switches the object to
 * animation 3, reloads the timer to 8 and advances to element 4. Any other element runs
 * its timer and, when it expires, leaves the attack state. callee_r6 is passed through
 * to object_exitAttackState unchanged. */
static void ai_attack_phase_tick(u32 battleObj, u32 callee_r6, u32 attackVars) {
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        if (tick_step_timer_ai_attackPhaseStep(attackVars))
            return;
        ST8(battleObj + oBattleObject_CurAnim, 3);
        ST16(attackVars + oAIAttackVars_StepTimer, 8);
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
        return;
    }
    if (tick_step_timer_ai_attackPhaseStep(attackVars))
        return;
    call_object_exitAttackState_ai_attackPhaseStep(battleObj, callee_r6, attackVars);
}

/* ai_attackPhaseStep: inputs r5 (battle object), r6, r7 (attack vars). */
Next ai_attackPhaseStep(void) {
    ai_attack_phase_tick(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_80F16E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_sub_80C92CC_result_sub_80F16E0;
/* register form: generated wrapper: sub_80C92CC has no typed C interface yet */
static inline call_sub_80C92CC_result_sub_80F16E0 call_sub_80C92CC_sub_80F16E0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80C92CC);
    return (call_sub_80C92CC_result_sub_80F16E0){ R5, R7 };
}

/*
 * AI attack state-machine step.
 *
 * If AttackElement == 0 (first activation): set element to 4, fold AttackBoost
 * into Damage, spawn a hit-effect via sub_80C92CC at the attacker's panel, and
 * start the step timer at 0x5A (4 × 0xA × 2 + 0xA).
 *
 * Otherwise: decrement the step timer.  When it reaches 0 or below (signed),
 * reset HitElement to 0x14.
 *
 * r4 and r6 are saved by the adapter because the wrapper for sub_80C92CC
 * overwrites them; the original restores them via push/pop.
 */

/* sub_80C92CC argument encoding for the effect spawn:
 *   r3 = 0x000A0000  (type nibble 0xA shifted to bits 16-19)
 *   r4 = 0x000A0204  (layer 4 | sub-type 0x200 | type 0xA0000)
 */
#define EFFECT_TYPE_SHIFTED  0xA0000u
#define EFFECT_ATTR          0xA0204u

/* Initial step timer: 4 * 10 * 2 + 10 = 90 = 0x5A */
#define STEP_TIMER_INIT      0x5Au
/* Hit element written when the countdown expires */
#define HIT_ELEMENT_DEFAULT  0x14u

/*
 * panel  – pointer to the BattleObject holding the attacker's panel coords
 * attack – pointer to the AI attack variables block
 * r1_in  – current R1 (unchanged on the countdown path, returned as-is)
 *
 * Returns the new value for R1 (0x5A on the init path, r1_in otherwise).
 */
static u32 ai_attack_step_sub_80F16E0(u32 panel, u32 attack, u32 r1_in)
{
    if (LD8(attack + oAIAttackVars_AttackElement) != 0) {
        /* Countdown path: decrement the step timer. */
        u32 timer = LD16(attack + oAIAttackVars_StepTimer) - 1;
        ST16(attack + oAIAttackVars_StepTimer, timer);

        /* bgt: skip the HitElement reset while timer > 0 (signed). */
        if ((s32)timer > 0)
            return r1_in;

        /* Timer expired – reset the hit element to default. */
        ST16(attack + oAIAttackVars_HitElement, HIT_ELEMENT_DEFAULT);
        return r1_in;
    }

    /* First activation: set element and accumulate boost into damage. */
    ST8(attack + oAIAttackVars_AttackElement, 4);
    ST16(attack + oAIAttackVars_Damage,
         LD16(attack + oAIAttackVars_Damage) + LD16(attack + oAIAttackVars_AttackBoost));

    /* Spawn a hit-effect at the attacker's panel position. */
    call_sub_80C92CC_sub_80F16E0(
        LD8(panel  + oBattleObject_PanelX),
        LD8(panel  + oBattleObject_PanelY),
        LD8(attack + oAIAttackVars_InitFlag),
        EFFECT_TYPE_SHIFTED,
        EFFECT_ATTR,
        panel,
        LD32(attack + oAIAttackVars_Damage)
    );

    /* Start the step timer: 4 × 0xA × 2 + 0xA = 0x5A */
    ST16(attack + oAIAttackVars_StepTimer, STEP_TIMER_INIT);
    return STEP_TIMER_INIT;
}

/* battle_aiAttackStep_80F16E0(r5 = panel, r7 = attack vars) -> r1 = timer value, r5 unchanged */
Next battle_aiAttackStep_80F16E0(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = ai_attack_step_sub_80F16E0(R5, R7, R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_beastSpikeTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_beastSpikeTick;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_beastSpikeTick call_object_setFlag1_ai_beastSpikeTick(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_beastSpikeTick){ R1, R2 };
}

/* Beast spike AI tick.
 * First tick: arm the attack (element 4, animation 4, cannot slide) and start a 6-tick timer.
 * Later ticks: count the timer down. When it reaches zero, set the hit element to 0x18. */
#define BEAST_SPIKE_ELEMENT      4
#define BEAST_SPIKE_ANIM         4
#define BEAST_SPIKE_TIMER_START  6
#define BEAST_SPIKE_HIT_ELEMENT  0x18

static void beast_spike_tick_impl(u32 object, u32 attackVars) {
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        /* First tick: arm the attack and stop the object from sliding. */
        ST8(attackVars + oAIAttackVars_AttackElement, BEAST_SPIKE_ELEMENT);
        ST8(object + oBattleObject_CurAnim, BEAST_SPIKE_ANIM);
        call_object_setFlag1_ai_beastSpikeTick(OBJECT_FLAGS_CANNOT_SLIDE, object);
        ST16(attackVars + oAIAttackVars_StepTimer, BEAST_SPIKE_TIMER_START);
        return;
    }

    /* Count down. The original compares the 32-bit result signed, so a timer
     * of 0 becomes -1 and is treated as expired. */
    s32 timer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)timer);
    if (timer > 0)
        return;

    ST16(attackVars + oAIAttackVars_HitElement, BEAST_SPIKE_HIT_ELEMENT);
}

/* ai_beastSpikeTick(r5 = object, r7 = attack vars); r1 is left by object_setFlag1. */
Next ai_beastSpikeTick(void) {
    beast_spike_tick_impl(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackBlinkStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_attackBlinkStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackBlinkStep call_object_removePanelReserve_ai_attackBlinkStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackBlinkStep){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_attackBlinkStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_attackBlinkStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_attackBlinkStep call_object_updateCollisionPanels_ai_attackBlinkStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_attackBlinkStep){ R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline void call_object_setCollisionRegion_ai_attackBlinkStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_ai_attackBlinkStep;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_ai_attackBlinkStep call_object_clearFlag_ai_attackBlinkStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_ai_attackBlinkStep){ R1, R2 };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_ai_attackBlinkStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackBlinkStep;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackBlinkStep call_object_exitAttackState_ai_attackBlinkStep(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackBlinkStep){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_attackBlinkStep: 080F1756-080F17C4 THUMB, bn6f asm31.s:130235
 *
 * Attack-blink AI step. On the first step, claim the attack element, play
 * animation 3, move the object from its current panel to its future panel,
 * and arm an 8-frame timer. On later steps, count the timer down and end the
 * attack once it runs out.
 *
 * r6Arg is only passed through to object_exitAttackState.
 */
static void attack_blink_step(u32 battleObject, u32 r6Arg, u32 attackVars) {
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        /* First step: mark the element as claimed and start animation 3. */
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
        ST8(battleObject + oBattleObject_CurAnim, 3);

        /* Release the current panel reservation. */
        u8 panelX = LD8(battleObject + oBattleObject_PanelX);
        u8 panelY = LD8(battleObject + oBattleObject_PanelY);
        call_object_removePanelReserve_ai_attackBlinkStep(panelX, panelY, battleObject);

        /* Move onto the future panel and release its reservation. */
        u8 futureX = LD8(battleObject + oBattleObject_FuturePanelX);
        u8 futureY = LD8(battleObject + oBattleObject_FuturePanelY);
        ST8(battleObject + oBattleObject_PanelX, futureX);
        ST8(battleObject + oBattleObject_PanelY, futureY);
        call_object_removePanelReserve_ai_attackBlinkStep(futureX, futureY, battleObject);

        /* Refresh the object's position and collision state. */
        call_object_setCoordinatesFromPanels_ai_attackBlinkStep(battleObject);
        call_object_updateCollisionPanels_ai_attackBlinkStep(battleObject);
        call_object_setCollisionRegion_ai_attackBlinkStep(1, battleObject);

        /* Update the object's movement flags. */
        call_object_clearFlag_ai_attackBlinkStep(0x40, battleObject);
        call_object_setFlag1_ai_attackBlinkStep(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObject);
        call_object_clearFlag_ai_attackBlinkStep(1u << 0x16, battleObject);

        /* Arm the step timer. */
        ST16(attackVars + oAIAttackVars_StepTimer, 8);
    } else {
        /* Later steps: count the timer down; end the attack when it reaches zero. */
        u16 timer = LD16(attackVars + oAIAttackVars_StepTimer);
        s32 remaining = (s32)timer - 1;
        ST16(attackVars + oAIAttackVars_StepTimer, (u16)remaining);
        if (remaining <= 0)
            call_object_exitAttackState_ai_attackBlinkStep(battleObject, r6Arg, attackVars);
    }
}

/* ai_attackBlinkStep(r5 = battle object, r6 = pass-through, r7 = attack vars) */
Next ai_attackBlinkStep(void) {
    attack_blink_step(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiDispatchAttack_80F17C4 ── */
/*
 * AI attack dispatch for a battle object.
 *
 * The object's "hit element" byte selects one of three attack handlers from
 * the table at off_80F17D8 via an unscaled word load (ldr r1, [table, element]),
 * so valid element bytes step through the table in 4-byte strides exactly as
 * the original does. The handler is then called (not tail-called: the original
 * returns here first and pops r7/pc). It is entered with
 *   r0 = hit element
 *   r1 = its own entry address (left over from the table load)
 *   r2/r5/r6/r7 = untouched from this dispatch's caller,
 * and whatever it leaves in r1/r5/r8-r12 is this function's output state.
 */

/* Call the attack handler at `handler` exactly as the original dispatch does:
 * r0 = hit element, r1 = the handler's own address; the other argument
 * registers (r2/r5/r6/r7) still hold the values this dispatch was entered
 * with. Returns the handler's r0. */
static u32 call_attack_handler(u32 self, u32 handler, u32 hitElement) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R7 = self;                /* the original's pop {r7} restores the caller's r7 */
    return R0;
}

/* Look up and invoke the attack handler for the object's current hit element. */
static void dispatch_attack(u32 self) {
    u32 hitElement = LD8(self + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80F17D8 + hitElement);
    call_attack_handler(self, handler, hitElement);
}

Next battleObject_aiDispatchAttack_80F17C4(void) {
    dispatch_attack(R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupStepWood_80F17E4 ── */
/* AI attack step handler (r5 = battle object, r7 = AI attack vars).
 *
 * First invocation (AttackElement == 0): initialize the attack — pick element
 * 4, play animation 0xF on the object, and load the step timer from the
 * attack's boost byte.
 * Later invocations: count the step timer down; once it reaches 0, write
 * element 4 into HitElement to mark the attack's hit phase. */
static void step_ai_attack(u32 obj, u32 atk) {
    if (LD8(atk + oAIAttackVars_AttackElement) == 0) {
        /* Wind-up not started yet: begin the attack. */
        ST8(atk + oAIAttackVars_AttackElement, 4);
        ST8(obj + oBattleObject_CurAnim, 0xF);
        ST16(atk + oAIAttackVars_StepTimer, LD8(atk + oAIAttackVars_AttackBoost2));
    } else {
        /* Tick the step timer; on expiry, the attack connects. */
        u32 timer = LD16(atk + oAIAttackVars_StepTimer);
        timer -= 1;
        ST16(atk + oAIAttackVars_StepTimer, timer);
        if ((s32)timer <= 0)
            ST16(atk + oAIAttackVars_HitElement, 4);
    }
}

/* battle_aiAttackWindupStepWood_80F17E4(r5 = battle object, r7 = AI attack vars) -> nothing */
Next battle_aiAttackWindupStepWood_80F17E4(void) {
    step_ai_attack(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiSpawnSnakeArmAttack_80F1808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_aiSpawnSnakeArmAttack_80F1808;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_aiSpawnSnakeArmAttack_80F1808 call_PlaySoundEffect_battleObject_aiSpawnSnakeArmAttack_80F1808(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_aiSpawnSnakeArmAttack_80F1808){ R1, R2, R3, R5, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_aiSpawnSnakeArmAttack_80F1808;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_aiSpawnSnakeArmAttack_80F1808 call_object_getFrontDirection_battleObject_aiSpawnSnakeArmAttack_80F1808(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_aiSpawnSnakeArmAttack_80F1808){ R0 };
}

typedef struct { u32 r2, r3, r4, r5, r6; bool c, v; } call_object_spawnCollisionRegion_result_battleObject_aiSpawnSnakeArmAttack_80F1808;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_battleObject_aiSpawnSnakeArmAttack_80F1808 call_object_spawnCollisionRegion_battleObject_aiSpawnSnakeArmAttack_80F1808(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_battleObject_aiSpawnSnakeArmAttack_80F1808){ R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_aiSpawnSnakeArmAttack_80F1808;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_aiSpawnSnakeArmAttack_80F1808 call_object_getFlip_battleObject_aiSpawnSnakeArmAttack_80F1808(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_aiSpawnSnakeArmAttack_80F1808){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_aiSpawnSnakeArmAttack_80F1808;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_aiSpawnSnakeArmAttack_80F1808 call_object_getCoordinatesForPanels_battleObject_aiSpawnSnakeArmAttack_80F1808(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_aiSpawnSnakeArmAttack_80F1808){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_spawn_t1_0x0_EffectObject_result_battleObject_aiSpawnSnakeArmAttack_80F1808;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_aiSpawnSnakeArmAttack_80F1808 call_spawn_t1_0x0_EffectObject_battleObject_aiSpawnSnakeArmAttack_80F1808(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_aiSpawnSnakeArmAttack_80F1808){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_aiSpawnSnakeArmAttack_80F1808 (bn6f, 080F1808-080F1888)
 *
 * Snake-arm attack AI step. If the attack is not armed yet, arm it, set the
 * windup animation, play the arm sound and start the step timer. Once armed,
 * count the timer down: at 0x14 spawn the snake-arm collision region and
 * effect; when the timer runs out (<= 0), set the hit element.
 *
 * Registers: the wrappers used below overwrite r4, r6 and r7 with their own
 * arguments. The original restores them (push/pop), so the adapter puts the
 * entry values back. r1, r3 and r10 are left as the callees leave them. */

#define SNAKE_ARM_ATTACK_ELEMENT_ARMED   4
#define SNAKE_ARM_ANIM_WINDUP            0x10
#define SNAKE_ARM_SOUND                  0x10A
#define SNAKE_ARM_STEP_TIMER_START       0x1E
#define SNAKE_ARM_STEP_TIMER_SPAWN       0x14
#define SNAKE_ARM_HIT_ELEMENT_ON         8
#define SNAKE_ARM_REGION_FLAGS           0x0700FF11
#define SNAKE_ARM_EFFECT_FLIP_BITS       0x33
#define SNAKE_ARM_EFFECT_PARAM           0x00100000

/* Spawn the collision region and the effect for the snake-arm attack. */
static void spawn_snake_arm_attack(u32 battle_obj, u32 attack_vars) {
    u32 front = call_object_getFrontDirection_battleObject_aiSpawnSnakeArmAttack_80F1808(battle_obj).r0;
    u32 panel_x = LD8(battle_obj + oBattleObject_PanelX);
    u32 panel_y = LD8(battle_obj + oBattleObject_PanelY);
    u32 init_flag = LD8(attack_vars + oAIAttackVars_InitFlag);
    u32 damage = LD32(attack_vars + oAIAttackVars_Damage);
    u32 attack_boost = LD16(attack_vars + oAIAttackVars_AttackBoost);

    /* Collision region at the panel in front of the attacker. */
    call_object_spawnCollisionRegion_battleObject_aiSpawnSnakeArmAttack_80F1808(front + panel_x, panel_y, init_flag, 0,
                                     SNAKE_ARM_REGION_FLAGS, battle_obj,
                                     attack_boost + damage, 1);

    /* Effect at the panel in front of the attacker, flip bits in the flags. */
    u32 flip = call_object_getFlip_battleObject_aiSpawnSnakeArmAttack_80F1808(battle_obj).r0;
    u32 effect_flags = (flip << 8) + SNAKE_ARM_EFFECT_FLIP_BITS;

    u32 target_x = call_object_getFrontDirection_battleObject_aiSpawnSnakeArmAttack_80F1808(battle_obj).r0
                 + LD8(battle_obj + oBattleObject_PanelX);
    u32 target_y = LD8(battle_obj + oBattleObject_PanelY);
    call_object_getCoordinatesForPanels_result_battleObject_aiSpawnSnakeArmAttack_80F1808 coords =
        call_object_getCoordinatesForPanels_battleObject_aiSpawnSnakeArmAttack_80F1808(target_x, target_y);

    call_spawn_t1_0x0_EffectObject_battleObject_aiSpawnSnakeArmAttack_80F1808(coords.r0, coords.r1,
                                   SNAKE_ARM_EFFECT_PARAM, effect_flags);
}

static void snake_arm_ai_step(u32 entry_r2, u32 battle_obj, u32 attack_vars) {
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        /* Not armed yet: start the windup and the step timer. */
        ST8(attack_vars + oAIAttackVars_AttackElement, SNAKE_ARM_ATTACK_ELEMENT_ARMED);
        ST8(battle_obj + oBattleObject_CurAnim, SNAKE_ARM_ANIM_WINDUP);
        call_PlaySoundEffect_battleObject_aiSpawnSnakeArmAttack_80F1808(SNAKE_ARM_SOUND, entry_r2);
        ST16(attack_vars + oAIAttackVars_StepTimer, SNAKE_ARM_STEP_TIMER_START);
        return;
    }

    /* Armed: count the timer down. The 32-bit result is kept so that a
     * timer of 0 gives -1 in the signed test below, as the original does. */
    u32 timer = (u32)(LD16(attack_vars + oAIAttackVars_StepTimer) - 1);
    ST16(attack_vars + oAIAttackVars_StepTimer, timer);

    if (timer == SNAKE_ARM_STEP_TIMER_SPAWN) {
        spawn_snake_arm_attack(battle_obj, attack_vars);
        return;
    }
    if ((s32)timer > 0)
        return;

    /* Timer expired: set the hit element. */
    ST16(attack_vars + oAIAttackVars_HitElement, SNAKE_ARM_HIT_ELEMENT_ON);
}

Next battleObject_aiSpawnSnakeArmAttack_80F1808(void) {
    /* register form: the wrapper calls overwrite r4, r6 and r7; the original
     * restores them, so save the entry values and write them back. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    snake_arm_ai_step(R2, R5, saved_r7);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_attackVars_tickExitTimer_80F1888 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_battleObject_attackVars_tickExitTimer_80F1888;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battleObject_attackVars_tickExitTimer_80F1888 call_object_exitAttackState_battleObject_attackVars_tickExitTimer_80F1888(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battleObject_attackVars_tickExitTimer_80F1888){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tick an AI attack's exit timer.
 *
 * r5 = battle object, r6 = object context passed through to exitAttackState,
 * r7 = AI attack vars. While an attack is winding down its exit element has
 * not been chosen yet (AttackElement == 0): choose element 4, switch the
 * object to anim 7 and load the step timer with the attack's cycle count.
 * Otherwise the step timer counts down each tick; when it expires the object
 * is handed back to object_exitAttackState.
 *
 * Returns the value the original leaves in r1: unchanged when
 * object_exitAttackState is not called, otherwise whatever that call leaves
 * in r1. Flags are clobbered either way and callers ignore them. */
static u32 battleObject_attackVars_tickExitTimer(u32 r1_out, u32 object, u32 ctx, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* First tick of the exit: set up the exit element, anim and timer. */
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 7);
        ST16(vars + oAIAttackVars_StepTimer, LD8(vars + oAIAttackVars_TimerOrCycles));
        return r1_out;
    }

    /* Count the step timer down one tick and store the new value. */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer & 0xFFFF);

    /* bgt: still counting down, nothing else to do this tick. */
    if ((s32)timer > 0)
        return r1_out;

    /* Timer expired: let the object leave its attack state. */
    return call_object_exitAttackState_battleObject_attackVars_tickExitTimer_80F1888(object, ctx, vars).r1;
}

/* battleObject_attackVars_tickExitTimer_80F1888
 * (r5 = battle object, r6 = context, r7 = AI attack vars) -> r1 */
Next battleObject_attackVars_tickExitTimer_80F1888(void) {
    R1 = battleObject_attackVars_tickExitTimer(R1, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80F2330 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_sub_80F2330;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_sub_80F2330 call_object_updateSprite_sub_80F2330(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_sub_80F2330){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object per-state update: dispatch to the handler selected by the
 * object's CurState byte, then run the shared sprite update on the object. */

/* Register values the CurState handler leaves behind that the rest of this
 * function (and its callers) go on to use. */
typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} AfterStateHandler;

/* register form: the per-state handler is reached through the jump table at
 * off_80F2348 with the original's `mov lr, pc; bx r1` idiom, so no generated
 * wrapper covers it. The handler runs with the registers exactly as the
 * original leaves them at the bx: r0 = CurState, r1 = table entry (still live
 * in r1), r5 = battle object, r2-r4/r6-r12 = the caller's values. It may
 * clobber anything; the r5 it leaves feeds object_updateSprite and its
 * r8-r12 are this function's outputs, so they are read back here. */
static AfterStateHandler call_curState_handler(u32 state, u32 handler)
{
    AfterStateHandler left;

    R0 = state;   /* CurState byte, as the original passes it */
    R1 = handler; /* the table entry is still live in r1 at the bx */
    GUEST_CALL_ADDR(handler);

    left.r5 = R5;
    left.r8 = R8;
    left.r9 = R9;
    left.r10 = R10;
    left.r11 = R11;
    left.r12 = R12;
    return left;
}

/* Final register results of one object update. */
typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} BattleObjectUpdate;

static BattleObjectUpdate battle_object_update_sub_80F2330(u32 object)
{
    BattleObjectUpdate out;

    /* CurState indexes the handler table byte-wise, exactly as the
     * original's `ldrb r0` / `ldr r1, [r1, r0]` does. */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80F2348 + state);

    AfterStateHandler left = call_curState_handler(state, handler);

    /* object_updateSprite runs on the object pointer the handler left in
     * r5; the wrapper leaves r10 as it currently is, i.e. as the handler
     * left it, matching the original. It preserves r8-r12, so the handler's
     * values pass straight through to this function's outputs. */
    call_object_updateSprite_result_sub_80F2330 sprite = call_object_updateSprite_sub_80F2330(left.r5);

    out.r5 = sprite.r5;
    out.r8 = left.r8;
    out.r9 = left.r9;
    out.r10 = left.r10;
    out.r11 = left.r11;
    out.r12 = left.r12;
    return out;
}

/* sub_80F2330(r4 r5 r6 r7 r8 r9 r10 r11 r12 lr in; r5 r8 r9 r10 r11 r12 out) */
Next sub_80F2330(void)
{
    BattleObjectUpdate out = battle_object_update_sub_80F2330(R5);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── sub_80F2354 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r3; } call_sub_800E9FA_result;
/* register form: generated wrapper: sub_800E9FA has no typed C interface yet */
static inline call_sub_800E9FA_result call_sub_800E9FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_800E9FA);
    return (call_sub_800E9FA_result){ R3 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_ai_eventuallyRunsAIAttack_801AF44_result;
/* register form: generated wrapper: ai_eventuallyRunsAIAttack_801AF44 has no typed C interface yet */
static inline call_ai_eventuallyRunsAIAttack_801AF44_result call_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_eventuallyRunsAIAttack_801AF44);
    return (call_ai_eventuallyRunsAIAttack_801AF44_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8; bool z, n, c, v; } call_object_presentCollisionData_result_sub_80F2354;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_sub_80F2354 call_object_presentCollisionData_sub_80F2354(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_sub_80F2354){ R0, R1, R2, R3, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offset of this enemy's entries in the per-AI routine tables. */
static u32 ai_table_offset(u32 object) {
    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);
    return (u32)LD8(ai_data + oAIData_AIIndex) << 2;
}

/* Call a per-AI routine through its address (mov lr, pc; bx r0).
 * The original enters it with r0 = routine address and r4 = table offset. */
static void call_routine_at(u32 routine, u32 table_offset) {
    R0 = routine;
    /* register form: the table routines are entered with r4 = this AI's
     * table offset, which they may read; no wrapper covers a computed address */
    R4 = table_offset;
    GUEST_CALL_ADDR(routine);
}

/* Per-frame update of a table-driven enemy AI:
 * run its two pre-attack routines, the extra Battle Mode 10 step, the attack
 * driver with this AI's attack data, its post-attack routine, count down the
 * chip lockout timer, then present the collision data. */
static void update_table_driven_ai(u32 object, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 offset = ai_table_offset(object);

    call_routine_at(LD32(A_off_80F2410 + offset), offset);
    call_routine_at(LD32(A_off_80F2474 + offset), offset);

    if (call_GetBattleMode() == 10)
        call_sub_800E9FA(object);

    u32 attack_data = LD32(A_off_80F23AC + offset);
    call_ai_eventuallyRunsAIAttack_801AF44_result attack =
        call_ai_eventuallyRunsAIAttack_801AF44(attack_data, offset, object,
                                               r8, r9, r11, r12);

    call_routine_at(LD32(A_off_80F25A0 + offset), offset);

    /* Count the chip lockout timer down to zero. */
    u32 ai_data = LD32(attack.r5 + oBattleObject_AIDataPtr);
    u8 lockout = LD8(ai_data + oAIData_ChipLockoutTimer);
    if (lockout != 0)
        ST8(ai_data + oAIData_ChipLockoutTimer, (u8)(lockout - 1));

    call_object_presentCollisionData_sub_80F2354(ai_data, attack.r5, attack.r8);
}

/* sub_80F2354(r5 = battle object, r8/r9/r11/r12 passed to the attack driver) */
Next sub_80F2354(void) {
    /* register form: the original pushes/pops r4 around calls that clobber it */
    u32 saved_r4 = R4;
    update_table_driven_ai(R5, R8, R9, R11, R12);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── nullsub_106 ── */
/* Empty function: just returns to the caller. The typed helper exists only
 * to give the thin adapter something to call without touching registers. */
static void nullsub_106_impl(void) {
    /* no-op */
}

/* nullsub_106: empty function that just returns to caller.
 * inputs: lr
 * outputs: -
 * clobbers: -
 * preserved: - */
Next nullsub_106(void) {
    nullsub_106_impl();
    RETURN_TO_CALLER();
}

/* ── ai_attackNoop ── */
/* Reset the attack variables for the "do nothing" attack.
 * Returns the value stored last (4), which callers see in r0 and the flags. */
static u32 init_noop_attack_vars(u32 attackVars) {
    ST8(attackVars + oAIAttackVars_TimerOrCycles, 0);
    ST32(attackVars + oAIAttackVars_ScratchVar, 0);
    ST16(attackVars + oAIAttackVars_HitElement, 4);
    return 4;
}

/* ai_attackNoop(r7 = AI attack vars) -> r0, nz */
Next ai_attackNoop(void) {
    R0 = init_noop_attack_vars(R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_performPanelEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r7; } call_sub_80D5EB0_result;
/* register form: generated wrapper: sub_80D5EB0 has no typed C interface yet */
static inline call_sub_80D5EB0_result call_sub_80D5EB0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80D5EB0);
    return (call_sub_80D5EB0_result){ R3, R5, R7 };
}

/* Run the attack's panel effect, using the setup stored in the AI's attack variables
 * (init flag, difficulty tier and damage). The other arguments are passed through. */
static void perform_panel_effect(u32 arg0, u32 arg1, u32 arg3, u32 object, u32 attack_vars) {
    u8 init_flag = LD8(attack_vars + oAIAttackVars_InitFlag);
    u8 difficulty_tier = LD8(attack_vars + oAIAttackVars_AiDifficultyTier);
    u32 damage = LD32(attack_vars + oAIAttackVars_Damage);

    call_sub_80D5EB0(arg0, arg1, init_flag, arg3, difficulty_tier, object, damage);
}

/* ai_performPanelEffect(r0, r1, r3, r5 = object, r7 = attack vars) -> r3, r5, r7 from the callee;
 * r4 and r6 are kept. */
Next ai_performPanelEffect(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    perform_panel_effect(R0, R1, R3, R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_abortAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_abortAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r4, r6, r7; } call_sub_801DC7C_result_ai_abortAttack;
/* register form: generated wrapper: battle_statusListClaimSlot_801DC7C has no typed C interface yet */
static inline call_sub_801DC7C_result_ai_abortAttack call_sub_801DC7C_ai_abortAttack(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_statusListClaimSlot_801DC7C);
    return (call_sub_801DC7C_result_ai_abortAttack){ R4, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r6, r7; bool c, v; } call_object_updateCollisionData_result_ai_abortAttack;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result_ai_abortAttack call_object_updateCollisionData_ai_abortAttack(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result_ai_abortAttack){ R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline void call_object_setCollisionRegion(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_removePanelReserve_result_ai_abortAttack;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_abortAttack call_object_removePanelReserve_ai_abortAttack(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_abortAttack){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_abortAttack: 080F76F4-080F7732 THUMB, bn6f asm31.s:142610.
 * Cancels the battle object's pending attack: clears its attack flag, resets its
 * collision setup, copies its damage-counter disabler into the collision data, and
 * releases the reservation on the target panel.
 * r5 = battle object. Flags and r0-r3 are left by the last callee, as in the original. */
static void abort_attack(u32 battleObject) {
    u32 collisionData;
    u32 aiAttackVars;
    u32 disabler;

    call_object_clearFlag_ai_abortAttack(0x40, battleObject);
    call_sub_801DC7C_ai_abortAttack(0, 0, battleObject);
    call_object_updateCollisionData_ai_abortAttack(1, 2, 3, battleObject);
    call_object_setCollisionRegion(1, battleObject);

    /* Copy the disabler into the collision data: 16 bits to SelfDamage, low 8 bits to the counter disabler. */
    disabler = LD32(battleObject + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    collisionData = LD32(battleObject + oBattleObject_CollisionDataPtr);
    ST16(collisionData + oCollisionData_SelfDamage, (u16)disabler);
    ST8(collisionData + oCollisionData_StaminaDamageCounterDisabler, (u8)disabler);

    /* Release the reservation on the target panel (AI attack vars sit at AIDataPtr + 0xA0). */
    aiAttackVars = LD32(battleObject + oBattleObject_AIDataPtr) + 0xA0;
    call_object_removePanelReserve_ai_abortAttack(LD8(aiAttackVars + oAIAttackVars_TargetPanelX),
                                   LD8(aiAttackVars + oAIAttackVars_TargetPanelY),
                                   battleObject);
}

/* ai_abortAttack(r5 = battle object) */
Next ai_abortAttack(void) {
    abort_attack(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80F7732 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80F7732;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80F7732 call_sub_800FE28_sub_80F7732(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80F7732){ R0, R2 };
}

/* sub_80F7732: run sub_800FE28 on the fixed parameter block at dword_80F7740,
 * passing the caller's r5 through untouched, and hand back its result.
 * (The block's words 0x1212181E are configuration data consumed by the callee.) */
static u32 sub_80F7732_run(u32 param_r5) {
    return call_sub_800FE28_sub_80F7732(A_dword_80F7740, param_r5).r0;
}

Next sub_80F7732(void) {
    R0 = sub_80F7732_run(R5);
    RETURN_TO_CALLER();
}

/* ── getFlaggedSubId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_getFlaggedSubId;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_getFlaggedSubId call_sub_800FE28_getFlaggedSubId(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_getFlaggedSubId){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_getFlaggedSubId(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* getFlaggedSubId: 080F7744-080F7768 THUMB, bn6f asm31.s:142659
 * Returns the sub id of the object's slot, shifted by 0x3C when the object's flag mask is set.
 * sub_800FE28(r0 = A_dword_80F7764, r5 = object) -> r0 = base sub id
 * object_getFlag(r5 = object) -> r0 = flag word */

#define FLAG_MASK_A000 0xA000u
#define FLAGGED_SUB_ID_OFFSET 0x3Cu

static u32 get_flagged_sub_id(u32 object) {
    u32 sub_id = call_sub_800FE28_getFlaggedSubId(A_dword_80F7764, object).r0;
    u32 flags = call_object_getFlag_getFlaggedSubId(object);

    /* Flagged objects use the second block of sub ids */
    if (flags & FLAG_MASK_A000)
        sub_id += FLAGGED_SUB_ID_OFFSET;
    return sub_id;
}

/* getFlaggedSubId(r5 = object) -> r0 */
Next getFlaggedSubId(void) {
    R0 = get_flagged_sub_id(R5);
    RETURN_TO_CALLER();
}

/* ── ai_findObjectWithFlagVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_findObjectWithFlagVariant;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_findObjectWithFlagVariant call_sub_800FE28_ai_findObjectWithFlagVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_findObjectWithFlagVariant){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_ai_findObjectWithFlagVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* ai_findObjectWithFlagVariant: 080F7768-080F778C THUMB, bn6f asm31.s:142684 */
/* Looks up the object via sub_800FE28 (keyed by the table at dword_80F7788).
 * If the object's flag word has any of the 0xA000 bits set, returns the
 * found pointer plus 0x3C (the variant's offset); otherwise returns it unchanged. */

#define VARIANT_FLAG_MASK 0xA000u
#define VARIANT_OFFSET    0x3Cu

static u32 find_object_with_flag_variant(u32 owner) {
    u32 found = call_sub_800FE28_ai_findObjectWithFlagVariant(A_dword_80F7788, owner).r0;
    u32 flags = call_object_getFlag_ai_findObjectWithFlagVariant(owner);

    if (flags & VARIANT_FLAG_MASK)
        found += VARIANT_OFFSET;
    return found;
}

/* ai_findObjectWithFlagVariant(r5 = owner) -> r0 */
Next ai_findObjectWithFlagVariant(void) {
    R0 = find_object_with_flag_variant(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getSpoutManAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_getSpoutManAttackParams;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_getSpoutManAttackParams call_sub_800FE28_ai_getSpoutManAttackParams(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_getSpoutManAttackParams){ R0, R2 };
}

/* Attack parameters for the SpoutMan AI: two bytes-table lookups, each
 * through sub_800FE28 with the same r5 argument. The first result is
 * returned in r0 and the second in r1. */
typedef struct {
    u32 first;
    u32 second;
} SpoutManAttackParams;

static SpoutManAttackParams get_spoutman_attack_params(u32 r5) {
    SpoutManAttackParams params;

    /* First entry of the table, byte_80F77A8[0]. */
    params.first = call_sub_800FE28_ai_getSpoutManAttackParams(A_byte_80F77A8, r5).r0;
    /* Second entry, byte_80F77A8[4]. */
    params.second = call_sub_800FE28_ai_getSpoutManAttackParams(A_byte_80F77A8 + 4, r5).r0;

    return params;
}

/* ai_getSpoutManAttackParams: inputs r5; outputs r0 r1 */
Next ai_getSpoutManAttackParams(void) {
    SpoutManAttackParams params = get_spoutman_attack_params(R5);
    R0 = params.first;
    R1 = params.second;
    RETURN_TO_CALLER();
}

/* ── battle_getChargeAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_battle_getChargeAttackDuration;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_battle_getChargeAttackDuration call_sub_800FE28_battle_getChargeAttackDuration(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_battle_getChargeAttackDuration){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_getChargeAttackDuration(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* battle_getChargeAttackDuration: returns the charge-attack duration for an object.
 * The base duration comes from the table at 0x080F77D0 via sub_800FE28. It is
 * increased by 0x3C when the object's flags have bit 0xA000 set. */
static u32 charge_attack_duration(u32 object) {
    u32 duration = call_sub_800FE28_battle_getChargeAttackDuration(A_dword_80F77D0, object).r0;
    if (call_object_getFlag_battle_getChargeAttackDuration(object) & 0xA000)
        duration += 0x3C;
    return duration;
}

/* battle_getChargeAttackDuration(r5 = object) -> r0 = duration */
Next battle_getChargeAttackDuration(void) {
    R0 = charge_attack_duration(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80F77D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80F77D4;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80F77D4 call_sub_800FE28_sub_80F77D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80F77D4){ R0, R2 };
}

/* sub_80F77D4: calls sub_800FE28 with the fixed pointer dword_80F77E4 (0x03030302)
 * and this function's r5, returning sub_800FE28's r0 to the caller. */
static u32 sub_80F77D4_impl(u32 arg5) {
    return call_sub_800FE28_sub_80F77D4(A_dword_80F77E4, arg5).r0;
}

Next sub_80F77D4(void) {
    R0 = sub_80F77D4_impl(R5);
    RETURN_TO_CALLER();
}

/* ── battle_checkAlliancePanelPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5; bool c, v; } call_object_checkPanelParameters_result_battle_checkAlliancePanelPair;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_checkAlliancePanelPair call_object_checkPanelParameters_battle_checkAlliancePanelPair(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_checkAlliancePanelPair){ R0, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel (x, y) pairs to try, two per alliance */
#define PANELS_PER_ALLIANCE 2
#define PANEL_ENTRY_SIZE    2

typedef struct {
    u32 x;
    u32 y;
} AlliancePanel;

/* Check the object's alliance's two candidate panels, in order, against the
 * panel parameters. Returns the first panel that passes, or the second panel
 * if neither does. */
static AlliancePanel check_alliance_panel_pair(u32 object) {
    AlliancePanel panel;
    u32 i;

    for (i = 0; i < PANELS_PER_ALLIANCE; i++) {
        u32 alliance = LD8(object + oBattleObject_Alliance);
        u32 entry = A_byte_80F7828
                  + alliance * (PANELS_PER_ALLIANCE * PANEL_ENTRY_SIZE)
                  + i * PANEL_ENTRY_SIZE;

        panel.x = LD8(entry);
        panel.y = LD8(entry + 1);

        /* the two parameter words: required and forbidden panel flags */
        u32 required = LD32(A_dword_80F781C);
        u32 forbidden = LD32(A_dword_80F7820);

        if (call_object_checkPanelParameters_battle_checkAlliancePanelPair(panel.x, panel.y, required, forbidden).r0 != 0)
            break;
    }
    return panel;
}

/* battle_checkAlliancePanelPair(r5 = battle object) -> r0 = panel X, r1 = panel Y
 * (r3 is left as the last panel check returned it) */
Next battle_checkAlliancePanelPair(void) {
    AlliancePanel panel = check_alliance_panel_pair(R5);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── sub_80F78FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80F78FA;
/* register form: generated wrapper: battle_aiGetVersionedTableEntry_800FE12 has no typed C interface yet */
static inline call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80F78FA call_battle_aiGetVersionedTableEntry_800FE12_sub_80F78FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return (call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80F78FA){ R0, R2 };
}

/* Builds a packed damage value from two table lookups and stores it into the AI attack
 * variables of the battle object. Low half comes from byte_80F7934[index], high half from
 * byte_80F7958[index]. Returns the AIAttackVars pointer (the original leaves it in r3).
 * r6 is not an output: the original's pop restores its entry value on return. */
static u32 store_ai_damage_pair(u32 index, u32 battle_object) {
    /* Each table entry is 8 bytes per index. */
    u32 low_entry = A_byte_80F7934 + index * 8;
    u32 low_half = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F78FA(low_entry, battle_object).r0;

    u32 high_entry = A_byte_80F7958 + index * 8;
    u32 high_half = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F78FA(high_entry, battle_object).r0;

    u32 damage = low_half | (high_half << 16);

    /* The AI attack variables sit at offset 0xA0 inside the battle object's AI data. */
    u32 ai_data = LD32(battle_object + oBattleObject_AIDataPtr);
    u32 attack_vars = ai_data + 0xA0;
    ST32(attack_vars + oAIAttackVars_Damage, damage);

    return attack_vars;
}

/* sub_80F78FA(r0 = table index, r5 = battle object) -> r3 = attack vars pointer */
Next sub_80F78FA(void) {
    R3 = store_ai_damage_pair(R0, R5);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDispatch_80F79F0 ── */
/* AI attack step dispatcher (0x080F79F0).
 *
 * r7 points to the AI attack vars; the byte at oAIAttackVars_HitElement selects
 * one of three handlers through the table at off_80F7A04. The original loads
 * r0 with the selector byte and r1 with the handler's table entry (its thumb
 * address), then jumps to it with lr = 0x080F79FC. The handler returns here,
 * and its results stay in the guest registers (r1, r5, r8-r12), which this
 * function's caller then reads. */

/* register form: dispatch through a handler address taken from the table.
 * The callee's outputs (r1, r5, r8-r12) live in the guest register file, so
 * no typed return value could carry them; the call must be made in register
 * form with the arguments placed directly in r0/r1. */
static void call_ai_handler(u32 selector, u32 handler) {
    R0 = selector;      /* handler's argument: the selected attack index */
    R1 = handler;       /* the original leaves the table entry in r1 across the call */
    GUEST_CALL_ADDR(handler);
}

/* Read the attack selector from the AI vars and run the matching handler. */
static void run_ai_attack_sub_80F79F0(u32 vars) {
    u32 selector = LD8(vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80F7A04 + selector);
    call_ai_handler(selector, handler);
}

/* ai_attackStepDispatch_80F79F0(r7 = AI attack vars; r5/r6 pass through to the handler).
 * The handler's results are already in the guest registers when it returns,
 * so the adapter reads only the vars pointer and writes nothing itself. */
Next ai_attackStepDispatch_80F79F0(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_ai_attack_sub_80F79F0(R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80F7A98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_80F7A98(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80F7A98;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80F7A98 call_object_setFlag1_sub_80F7A98(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80F7A98){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80F7A98;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80F7A98 call_object_exitAttackState_sub_80F7A98(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80F7A98){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance one AI attack by a frame. Attack element 0 is the wind-up phase: when
 * its timer runs out, the object stops its current animation, clears flag 0x40,
 * starts moving, and the attack moves to element 4 with the attack's full
 * duration loaded. Any other element is the active phase: when its timer runs
 * out, the attack is exited. The extra argument is the caller's r6, passed
 * through to object_exitAttackState unchanged. */
static void ai_attack_step_sub_80F7A98(u32 object, u32 extraArg, u32 attackVars) {
    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        /* Wind-up phase */
        s32 timer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
        ST16(attackVars + oAIAttackVars_StepTimer, (u32)timer);
        if (timer > 0)
            return;

        ST8(object + oBattleObject_CurAnim, 0);
        call_object_clearFlag_sub_80F7A98(0x40, object);
        call_object_setFlag1_sub_80F7A98(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        ST16(attackVars + oAIAttackVars_StepTimer,
             LD16(attackVars + oAIAttackVars_AttackDuration));
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
    } else {
        /* Active phase */
        s32 timer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
        ST16(attackVars + oAIAttackVars_StepTimer, (u32)timer);
        if (timer > 0)
            return;

        call_object_exitAttackState_sub_80F7A98(object, extraArg, attackVars);
    }
}

/* sub_80F7A98(r5 = battle object, r6 = extra arg, r7 = attack vars) */
Next sub_80F7A98(void) {
    ai_attack_step_sub_80F7A98(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackState_80F7AD2 ── */
/* AI attack dispatcher (ai_dispatchAttackState_80F7AD2).
 *
 * r7 points at the AI attack state (oAIAttackVars). The byte at offset
 * oAIAttackVars_HitElement is used directly as a BYTE offset into the handler
 * table at off_80F7AE4 (the stored values are pre-multiplied by 4), selecting
 * one of six handlers. The handler is entered with:
 *   r0 = the selector byte
 *   r1 = the handler's own address
 * and every other register (r2, r3, r5, r6, r10, ...) exactly as this
 * trampoline received it.
 *
 * The original is a pure trampoline: it pushes {r7,lr}, calls the handler with
 * lr pointing at its own pop, and the pop restores r7 and returns straight to
 * this function's caller. So r7 must come back unchanged even though the
 * handler may clobber it, and r1/r5/r8-r12 pass through as the handler left
 * them (they are this function's outputs).
 */

/* Register form: the handler address comes from the dispatch table at run
 * time and no generated wrapper covers the six possible targets, so the call
 * has to go through the code address, like the original's `mov lr, pc; bx r1`. */
static void call_attack_handler_sub_80F7AD2(u32 selector, u32 handler)
{
    R0 = selector;   /* selector byte in r0 */
    R1 = handler;    /* handler's own address in r1 */
    GUEST_CALL_ADDR(handler);
}

static void dispatch_ai_attack_sub_80F7AD2(u32 vars)
{
    u32 selector = LD8(vars + oAIAttackVars_HitElement);
    u32 handler  = LD32(A_off_80F7AE4 + selector);  /* byte offset, not index */

    call_attack_handler_sub_80F7AD2(selector, handler);
}

Next ai_dispatchAttackState_80F7AD2(void)
{
    u32 vars = R7;

    dispatch_ai_attack_sub_80F7AD2(vars);

    R7 = vars;   /* pop {r7}: r7 is preserved across the dispatched handler */
    RETURN_TO_CALLER();
}

/* ── sub_80F7AFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_sub_80F7AFC;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80F7AFC call_object_canMove_sub_80F7AFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80F7AFC){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80F7AFC;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80F7AFC call_object_reservePanel_sub_80F7AFC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80F7AFC){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80F7AFC;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80F7AFC call_object_setFlag1_sub_80F7AFC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80F7AFC){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80F7AFC;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80F7AFC call_object_exitAttackState_sub_80F7AFC(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80F7AFC){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80F7AFC: picks a panel for the AI attack step. Returns the r1 and r3 the
 * original leaves behind on each path. */
typedef struct { u32 r1; u32 r3; } attack_out_t;
typedef struct { u32 r0; u32 r1; } panel_choice_t;

/* register form: the choose-panel callback is reached through a code address
 * (mov lr, pc; bx r1). It returns the panel as X in r0 and Y in r1, so both
 * must be read right after the call. */
static panel_choice_t guest_panel_choose(u32 target, u32 callback, u32 setup_x, u32 setup_y) {
    panel_choice_t choice;
    R0 = target;
    R1 = callback;
    R2 = setup_x;
    R3 = setup_y;
    GUEST_CALL_ADDR(callback);
    choice.r0 = R0;
    choice.r1 = R1;
    return choice;
}

/* Give up the attack: clear HasMoved and leave the attack state. */
static attack_out_t leave_attack(u32 obj, u32 ai, u32 r6) {
    call_object_exitAttackState_result_sub_80F7AFC ex;
    attack_out_t out;

    ST8(ai + oAIAttackVars_HasMoved, 0);
    ex = call_object_exitAttackState_sub_80F7AFC(obj, r6, ai);
    out.r1 = ex.r1;
    out.r3 = ex.r3;
    return out;
}

static attack_out_t attack_panel_step(u32 obj, u32 ai, u32 r6) {
    attack_out_t out;
    u32 setup, target, choose_cb, panel_x, panel_y;
    panel_choice_t choice;
    call_object_reservePanel_result_sub_80F7AFC res;
    call_object_setFlag1_result_sub_80F7AFC flag;

    if (call_object_canMove_sub_80F7AFC(obj).z)
        return leave_attack(obj, ai, r6);

    /* Per-alliance setup words (table at byte_80F7B60, 8 bytes per entry). */
    setup = A_byte_80F7B60 + ((u32)LD8(obj + oBattleObject_Alliance) << 3);
    target = LD32(ai + oAIAttackVars_TargetObjectPtr);
    choose_cb = LD32(ai + oAIAttackVars_PanelChooseCallback);
    choice = guest_panel_choose(target, choose_cb, LD32(setup), LD32(setup + 4));

    if (choice.r0 == 0)
        return leave_attack(obj, ai, r6);

    panel_x = LD8(obj + oBattleObject_PanelX);
    panel_y = LD8(obj + oBattleObject_PanelY);

    if (choice.r0 == panel_x && choice.r1 == panel_y) {
        /* Already on the chosen panel: no move needed. */
        ST8(ai + oAIAttackVars_HasMoved, 1);
        ST16(ai + oAIAttackVars_HitElement, 0xC);
        out.r1 = choice.r1;   /* r3 holds the panel Y loaded for the compare */
        out.r3 = panel_y;
        return out;
    }

    /* Reserve the new panel and start the move animation. */
    ST8(obj + oBattleObject_FuturePanelX, choice.r0);
    ST8(obj + oBattleObject_FuturePanelY, choice.r1);
    res = call_object_reservePanel_sub_80F7AFC(choice.r0, choice.r1, obj);
    flag = call_object_setFlag1_sub_80F7AFC(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    ST8(obj + oBattleObject_CurAnim, 4);
    ST16(ai + oAIAttackVars_StepTimer, 6);
    ST8(ai + oAIAttackVars_HasMoved, 1);
    ST16(ai + oAIAttackVars_HitElement, 4);

    /* r1 comes from object_setFlag1 and r3 from object_reservePanel. */
    out.r1 = flag.r1;
    out.r3 = res.r3;
    return out;
}

Next sub_80F7AFC(void) {
    attack_out_t regs = attack_panel_step(R5, R7, R6);
    R1 = regs.r1;
    R3 = regs.r3;
    RETURN_TO_CALLER();
}

/* ── sub_80F7B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_80F7B70;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80F7B70 call_object_removePanelReserve_sub_80F7B70(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80F7B70){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80F7B70(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_80F7B70;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_80F7B70 call_object_updateCollisionPanels_sub_80F7B70(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_80F7B70){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result registers of the step: r1 and r3 as the caller expects them. */
typedef struct {
    u32 r1;
    u32 r3;
} AttackStepResult_sub_80F7B70;

/* Tick the attack's step timer. While time remains, nothing else happens and
 * r1/r3 pass through unchanged. When the timer runs out, the object moves onto
 * its reserved panel, plays animation 3, refreshes its collision panels, and
 * re-arms the timer and the hit element (both to 8). */
static AttackStepResult_sub_80F7B70 attack_step_tick(u32 object, u32 attack, u32 entry_r1, u32 entry_r3) {
    /* The timer is a signed 16-bit counter. The store keeps the low 16 bits,
     * and the expiry test is "result > 0", as the original's bgt after SUBS. */
    s32 timer = (s32)LD16(attack + oAIAttackVars_StepTimer) - 1;
    ST16(attack + oAIAttackVars_StepTimer, (u16)timer);

    AttackStepResult_sub_80F7B70 out = { entry_r1, entry_r3 };
    if (timer > 0)
        return out;

    /* Timer expired: switch to animation 3 and commit the future panel. */
    ST8(object + oBattleObject_CurAnim, 3);
    u32 panelX = LD8(object + oBattleObject_FuturePanelX);
    u32 panelY = LD8(object + oBattleObject_FuturePanelY);
    ST8(object + oBattleObject_PanelX, panelX);
    ST8(object + oBattleObject_PanelY, panelY);

    /* Release the old panel reservation, snap the object to its panels,
     * then refresh the collision panels. */
    call_object_removePanelReserve_sub_80F7B70(panelX, panelY, object);
    call_object_setCoordinatesFromPanels_sub_80F7B70(object);
    call_object_updateCollisionPanels_result_sub_80F7B70 collision = call_object_updateCollisionPanels_sub_80F7B70(object);

    /* Re-arm the timer and hit element. The assembly stores HitElement at
     * oAIAttackVars_HitElement; the machine-translated version used offset 0. */
    ST16(attack + oAIAttackVars_StepTimer, 8);
    ST16(attack + oAIAttackVars_HitElement, 8);

    out.r1 = collision.r1;
    out.r3 = collision.r3;
    return out;
}

/* sub_80F7B70(r5 = object, r7 = attack vars, r1/r3 passed through) -> r1, r3 */
Next sub_80F7B70(void) {
    AttackStepResult_sub_80F7B70 result = attack_step_tick(R5, R7, R1, R3);
    R1 = result.r1;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── sub_80F7BBE ── */
/* Advances the attack's element setup. If no element is set yet, choose element 4
 * and arm the step timer to 30. Otherwise count the timer down. Once the timer
 * is no longer positive (signed, so a timer already at 0 also fires), set the
 * hit element to 0x10. */
static void tick_attack_element(u32 attack_vars) {
    u8 element = LD8(attack_vars + oAIAttackVars_AttackElement);
    if (element == 0) {
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x1E);
        return;
    }

    /* The subtraction is 32-bit, so the timer is compared as a signed value. */
    s32 timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u32)timer);
    if (timer > 0)
        return;

    ST16(attack_vars + oAIAttackVars_HitElement, 0x10);
}

/* sub_80F7BBE(r7 = attack vars) -> nothing; r0 and the flags are clobbered. */
Next sub_80F7BBE(void) {
    tick_attack_element(R7);
    RETURN_TO_CALLER();
}

/* ── ai_chooseAttackPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_ai_chooseAttackPanel;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_ai_chooseAttackPanel call_object_canMove_ai_chooseAttackPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_ai_chooseAttackPanel){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_ai_chooseAttackPanel;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_ai_chooseAttackPanel call_object_reservePanel_ai_chooseAttackPanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_ai_chooseAttackPanel){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_chooseAttackPanel;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_chooseAttackPanel call_object_setFlag1_ai_chooseAttackPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_chooseAttackPanel){ R1, R2 };
}

/* Per-alliance panel-selector table: two 8-byte entries at byte_80F7CE0.
 *   [r0] = selector argument 2
 *   [r0+4] = selector argument 3
 * Indexed by alliance * 8. */

/* register form: indirect call through a function pointer loaded from AI vars
 * (original: `mov lr, pc; bx r1`). The callback receives r0 = target object,
 * r1 = its own address, r2/r3 from the per-alliance table, and returns
 * r0 = chosen panel X (0 means "decline"), r1 = chosen panel Y. */
static void call_panel_selector(u32 addr, u32 target,
                                u32 r2_val, u32 r3_val,
                                u32 *out_x, u32 *out_y) {
    R0 = target;
    R1 = addr;
    R2 = r2_val;
    R3 = r3_val;
    GUEST_CALL_ADDR(addr);
    *out_x = R0;
    *out_y = R1;
}

/* AI attack-step handler for the current battle object (r5) and its AI
 * state block (r7).
 *
 * If the object can move, invoke the alliance-specific panel selector via
 * its function pointer; on success, stamp the chosen panel on the object,
 * reserve it, set CANNOT_SLIDE, and start the step animation (CurAnim = 4,
 * 6-frame step timer, HitElement = 4).
 *
 * On failure (object can't move, or selector declines) fall back to a
 * short wait: AttackDuration = 0x1E, 1-frame step timer, HitElement = 0x18. */
static void ai_choose_attack_panel(u32 r5, u32 r7) {
    /* Can this object move at all? */
    if (call_object_canMove_ai_chooseAttackPanel(r5).z) {
        /* No — 30-frame wait, one-step timer, hit element 0x18. */
        ST16(r7 + oAIAttackVars_AttackDuration, 0x1E);
        ST16(r7 + oAIAttackVars_StepTimer, 1);
        ST16(r7 + oAIAttackVars_HitElement, 0x18);
        return;
    }

    /* Pick the selector function and its two extra arguments from the
     * per-alliance table (8 bytes per entry: arg2 at +0, arg3 at +4). */
    u32 alliance  = LD8(r5 + oBattleObject_Alliance);
    u32 sel_entry = A_byte_80F7CE0 + (alliance << 3);
    u32 sel_arg2  = LD32(sel_entry);
    u32 sel_arg3  = LD32(sel_entry + 4);

    /* Invoke the selector: returns panel X (0 = decline) and panel Y. */
    u32 callback_addr = LD32(r7 + oAIAttackVars_PanelChooseCallback);
    u32 target_obj    = LD32(r7 + oAIAttackVars_TargetObjectPtr);
    u32 panel_x, panel_y;
    call_panel_selector(callback_addr, target_obj, sel_arg2, sel_arg3,
                        &panel_x, &panel_y);

    if (panel_x == 0) {
        /* Selector declined — same fallback as "cannot move". */
        ST16(r7 + oAIAttackVars_AttackDuration, 0x1E);
        ST16(r7 + oAIAttackVars_StepTimer, 1);
        ST16(r7 + oAIAttackVars_HitElement, 0x18);
        return;
    }

    /* Stamp the chosen panel and lock it against sliding. */
    ST8(r5 + oBattleObject_FuturePanelX, panel_x);
    ST8(r5 + oBattleObject_FuturePanelY, panel_y);
    call_object_reservePanel_ai_chooseAttackPanel(panel_x, panel_y, r5);
    call_object_setFlag1_ai_chooseAttackPanel(OBJECT_FLAGS_CANNOT_SLIDE, r5);

    /* Begin the step animation (anim 4) and advance the AI turn state. */
    ST8(r5 + oBattleObject_CurAnim, 4);
    ST16(r7 + oAIAttackVars_StepTimer, 6);
    ST8(r7 + oAIAttackVars_HasMoved, 1);
    ST16(r7 + oAIAttackVars_HitElement, 4);
}

/* 0x080F7C8C — inputs: r5, r7, lr; outputs: r1, r5, r8–r12.
 * r5 is unchanged; r8–r12 are untouched (callees preserve them);
 * r1 is left in place by whichever callee ran last
 * (object_canMove / the selector / object_setFlag1). */
Next ai_chooseAttackPanel(void) {
    ai_choose_attack_panel(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_commitPanelStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_battle_commitPanelStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battle_commitPanelStep call_object_removePanelReserve_battle_commitPanelStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battle_commitPanelStep){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_commitPanelStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battle_commitPanelStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battle_commitPanelStep call_object_updateCollisionPanels_battle_commitPanelStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battle_commitPanelStep){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_commitPanelStep (080F7CF0): when the panel-step timer runs out, commit the
 * object's future panel as its current panel, reserve it, update its coordinates and
 * collision panels, then restart the timer and hit element.
 * Returns the r1/r3 that updateCollisionPanels leaves, or the entry values if the timer
 * has not run out yet. */
#define PANEL_STEP_HOLD_FRAMES 8

typedef struct {
    u32 r1;
    u32 r3;
} panel_commit_regs;

static panel_commit_regs battle_commitPanelStep_impl(u32 r1_in, u32 r3_in, u32 obj, u32 attack) {
    /* Count the step timer down; keep waiting while it is still positive. */
    s32 timer = (s32)LD16(attack + oAIAttackVars_StepTimer) - 1;
    ST16(attack + oAIAttackVars_StepTimer, (u16)timer);
    if (timer > 0) {
        panel_commit_regs unchanged = { r1_in, r3_in };
        return unchanged;
    }

    /* Timer expired: move the object onto its future panel. */
    ST8(obj + oBattleObject_CurAnim, 3);
    u32 future_x = LD8(obj + oBattleObject_FuturePanelX);
    u32 future_y = LD8(obj + oBattleObject_FuturePanelY);
    ST8(obj + oBattleObject_PanelX, future_x);
    ST8(obj + oBattleObject_PanelY, future_y);

    call_object_removePanelReserve_battle_commitPanelStep(future_x, future_y, obj);
    call_object_setCoordinatesFromPanels_battle_commitPanelStep(obj);
    call_object_updateCollisionPanels_result_battle_commitPanelStep collision = call_object_updateCollisionPanels_battle_commitPanelStep(obj);

    /* Restart the step timer and the hit element. */
    ST16(attack + oAIAttackVars_StepTimer, PANEL_STEP_HOLD_FRAMES);
    ST16(attack + oAIAttackVars_HitElement, PANEL_STEP_HOLD_FRAMES);

    panel_commit_regs out = { collision.r1, collision.r3 };
    return out;
}

/* battle_commitPanelStep: inputs r5 r7 lr; outputs r1 r3 */
Next battle_commitPanelStep(void) {
    panel_commit_regs out = battle_commitPanelStep_impl(R1, R3, R5, R7);
    R1 = out.r1;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── sub_80F7D1C ── */
/* Count down the attack's step timer. When the new value is not positive, end the
 * current step: stop the object's animation, restart the sub-step sequence, and set
 * the hit element to 0xC. */
static void tick_attack_step_timer_sub_80F7D1C(u32 battle_object, u32 ai_vars) {
    s32 remaining = (s32)LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
    ST16(ai_vars + oAIAttackVars_StepTimer, (u16)remaining);
    if (remaining > 0)
        return;
    ST8(battle_object + oBattleObject_CurAnim, 0);
    ST8(ai_vars + oAIAttackVars_SubStepIndex, 0);
    ST16(ai_vars + oAIAttackVars_HitElement, 0xC);
}

/* sub_80F7D1C(r5 = battle object, r7 = AI attack vars) */
Next sub_80F7D1C(void) {
    tick_attack_step_timer_sub_80F7D1C(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80F7DBA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_setCounterTime_result_sub_80F7DBA;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_80F7DBA call_object_setCounterTime_sub_80F7DBA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_80F7DBA){ R1, R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80F7DBA;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80F7DBA call_PlaySoundEffect_sub_80F7DBA(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80F7DBA){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_sub_80C6EE0_result;
/* register form: generated wrapper: sub_80C6EE0 has no typed C interface yet */
static inline call_sub_80C6EE0_result call_sub_80C6EE0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80C6EE0);
    return (call_sub_80C6EE0_result){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80F7DBA: AI attack step. Runs one of two phases for the current attack:
 *   - AttackElement == 0: start the attack (set animation, play the sound, arm the
 *     step timer, and call sub_80C6EE0 with the packed step parameters).
 *   - otherwise: count down the step timer; when it runs out, switch the animation
 *     and set HitElement from the remaining boost count.
 * Outputs: r1, r3, r5 (r10 is never written by this function or its callees).
 * r1 and r3 are only meaningful on the start path, so the count-down path returns
 * them unchanged. r4 and r6 are preserved: the callees use them for arguments, so
 * the adapter restores their entry values, as the original's push/pop does. */

typedef struct {
    u32 r1, r3, r5;
} attack_step_out;

/* First phase: begin the attack. */
static attack_step_out start_attack_sub_80F7DBA(u32 obj, u32 ai) {
    ST8(ai + oAIAttackVars_AttackElement, 4);
    ST8(obj + oBattleObject_CurAnim, 0x15);

    call_object_setCounterTime_result_sub_80F7DBA timing = call_object_setCounterTime_sub_80F7DBA(0x12, obj);
    call_PlaySoundEffect_sub_80F7DBA(0x189, timing.r2);   /* 0x8A + 0xFF */

    u32 sub_step = (u32)LD8(ai + oAIAttackVars_SubStepIndex) + 1;
    ST8(ai + oAIAttackVars_SubStepIndex, sub_step);

    /* Step timer comes from a per-difficulty table, indexed by the difficulty tier. */
    u32 tier = LD8(ai + oAIAttackVars_AiDifficultyTier);
    u32 timer = LD8(A_dword_80F7E2C + tier);
    ST16(ai + oAIAttackVars_StepTimer, timer);

    /* Pack tier, timer and target panel X into one argument word. */
    u32 target_panel_x_shifted = (u32)LD8(ai + oAIAttackVars_TargetPanelX) << 16;
    u32 packed = tier | (timer << 8) | target_panel_x_shifted;

    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    u32 init_flag = LD8(ai + oAIAttackVars_InitFlag);
    u32 damage = LD32(ai + oAIAttackVars_Damage);

    call_sub_80C6EE0_result placed = call_sub_80C6EE0(
        panel_x, panel_y, init_flag, target_panel_x_shifted, packed, obj, damage);

    attack_step_out out = { placed.r1, placed.r3, placed.r5 };
    return out;
}

/* Later phase: count the step timer down; when it expires, advance the attack. */
static attack_step_out count_down_attack(u32 obj, u32 ai, u32 r1, u32 r3) {
    attack_step_out out = { r1, r3, obj };

    s32 remaining = (s32)LD16(ai + oAIAttackVars_StepTimer) - 1;
    ST16(ai + oAIAttackVars_StepTimer, (u32)remaining);
    if (remaining > 0)
        return out;

    ST8(obj + oBattleObject_CurAnim, 0x10);

    u32 boost = (u32)LD8(ai + oAIAttackVars_AttackBoost2) - 1;
    ST8(ai + oAIAttackVars_AttackBoost2, boost);
    if (boost == 0)
        ST16(ai + oAIAttackVars_HitElement, 0x18);
    else
        ST16(ai + oAIAttackVars_HitElement, 0x14);

    return out;
}

static attack_step_out advance_attack_step_sub_80F7DBA(u32 obj, u32 ai, u32 r1, u32 r3) {
    if (LD8(ai + oAIAttackVars_AttackElement) == 0)
        return start_attack_sub_80F7DBA(obj, ai);
    return count_down_attack(obj, ai, r1, r3);
}

/* sub_80F7DBA(r5 = battle object, r7 = AI attack vars, r1/r3 pass-through) -> r1 r3 r5 */
Next sub_80F7DBA(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    attack_step_out out = advance_attack_step_sub_80F7DBA(R5, R7, R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.r5;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchStep_80F7EA6 ── */
/*
 * ai_attackDispatchStep_80F7EA6 -- AI attack dispatcher.
 *
 * Reads the selected attack slot from the AI variable block in r7
 * ([r7 + oAIAttackVars_HitElement]) and calls the matching handler from the
 * jump table at off_80F7EB8. The original tail-calls the handler
 * (mov lr,pc / bx r1), so the handler's register state, except r7, is
 * exactly what this function leaves behind for its caller: the only thing
 * that runs after the handler is the pop {r7,pc}.
 *
 * Note the table is indexed by the raw byte value -- the original adds it
 * to the table base as a plain byte offset, with no *4 scaling.
 */

/* register form: performs the one indirect call to the handler with
 * the register state the original sets up (r0 = attack slot, r1 = table
 * entry, r5/r6/r7/r10 passed through), then reloads r7 the way the
 * original's pop {r7,pc} does, so the handler may clobber it freely.
 * Every other register the handler leaves (r1, r5, r8..r12, flags) stays in
 * the guest registers and is ai_attackDispatchStep_80F7EA6's own result. */
static u32 call_attack_handler_sub_80F7EA6(u32 handler, u32 slot, u32 r5, u32 r6, u32 r7, u32 r10)
{
    R0 = slot;      /* the handlers take the selected attack slot in r0 */
    R1 = handler;   /* the original also leaves the table entry in r1 */
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;

    GUEST_CALL_ADDR(handler);

    R7 = r7;        /* pop {r7,pc}: r7 must survive the handler unchanged */
    return R0;
}

/* Pick the handler for the current attack slot and run it. The incoming lr
 * is only the return address consumed by the original's pop {r7,pc}; the
 * caller return is handled by the adapter, so it is not an argument here. */
static void dispatch_ai_attack_sub_80F7EA6(u32 r5, u32 r6, u32 r7, u32 r10)
{
    u32 slot = LD8(r7 + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80F7EB8 + slot);

    call_attack_handler_sub_80F7EA6(handler, slot, r5, r6, r7, r10);
}

/* ai_attackDispatchStep_80F7EA6(r5, r6, r7 = AI vars ptr, r10) -- results: r1 r5 r8 r9 r10 r11 r12
 * all come straight from the attack handler, so there is nothing to write here. */
Next ai_attackDispatchStep_80F7EA6(void)
{
    dispatch_ai_attack_sub_80F7EA6(R5, R6, R7, R10);
    RETURN_TO_CALLER();
}

/* ── aiAttack_selectPanelTick_80F7ED8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_highlightPanel_result_sub_80F7ED8;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result_sub_80F7ED8 call_object_highlightPanel_sub_80F7ED8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result_sub_80F7ED8){ R1, R2, R3 };
}

/* Advance the AI "select panel" highlight state machine one tick.
 * r7 = AIAttackVars block, r5 = battle object.
 * On first call (AttackElement == 0) it arms the sequence; afterwards it
 * ticks the counter, optionally repaints via object_highlightPanel, and
 * drives the step timer toward release/done animations. */
static u32 tick_select_panel(u32 r5_battle, u32 r7_aivars, u32 in_r1) {
    u8 attack_element = LD8(r7_aivars + oAIAttackVars_AttackElement);

    if (attack_element == 0) {
        /* First tick: initialize the highlight sequence. */
        ST8(r7_aivars + oAIAttackVars_AttackElement, 4);
        ST8(r5_battle + oBattleObject_CurAnim, 0x11);
        ST16(r7_aivars + oAIAttackVars_StepTimer, 0x23);
        ST16(r7_aivars + oAIAttackVars_ChargeCycles, 0);
        return in_r1;
    }

    /* Increment the per-tick charge counter. */
    u16 cycles = LD16(r7_aivars + oAIAttackVars_ChargeCycles) + 1;
    ST16(r7_aivars + oAIAttackVars_ChargeCycles, cycles);

    /* lsr #3 puts bit 2 into C; bcs skips highlight when C is set. */
    u32 out_r1 = in_r1;
    if ((cycles & 0x4) == 0) {
        u8 px = LD8(r7_aivars + oAIAttackVars_TargetPanelX);
        u8 py = LD8(r7_aivars + oAIAttackVars_TargetPanelY);
        out_r1 = call_object_highlightPanel_sub_80F7ED8(px, py).r1;
    }

    /* Decrement the step timer; signed cmp drives the two endings. */
    u32 timer = LD16(r7_aivars + oAIAttackVars_StepTimer) - 1;
    ST16(r7_aivars + oAIAttackVars_StepTimer, timer);

    if (timer == 0x1E) {
        /* bgt 0x1E → release animation */
        ST8(r5_battle + oBattleObject_CurAnim, 0x12);
    } else if ((s32)timer <= 0) {
        /* not bgt 0 → mark the hit element */
        ST16(r7_aivars + oAIAttackVars_HitElement, 4);
    }
    /* timer in (1..0x1D): just keep waiting, no state change */

    return out_r1;
}

/* aiAttack_selectPanelTick_80F7ED8(r5 = battle obj, r7 = AIAttackVars) -> r1 */
Next aiAttack_selectPanelTick_80F7ED8(void) {
    R1 = tick_select_panel(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── sub_80F7F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_setCounterTime_result_sub_80F7F7C;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_80F7F7C call_object_setCounterTime_sub_80F7F7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_80F7F7C){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80F7F7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_80F7F7C;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_80F7F7C call_object_updateCollisionPanels_sub_80F7F7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_80F7F7C){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Counts down the attack's step timer. While it is still above 1 the step is
 * over. When it runs out, re-arms the counter (0x18), snaps the object onto the
 * target panel, refreshes its collision panels and sets the hit element to 0xC.
 * r1 and r3 are left by the callees on the active path and untouched on the
 * early-exit path, so the adapter does not write them. */
static void advance_attack_step_sub_80F7F7C(u32 obj, u32 attack_vars) {
    /* The original subtracts 1 in 32 bits and branches on signed > 0, so the
     * step continues whenever the stored timer was 2 or more. */
    s32 remaining = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)remaining);
    if (remaining > 0)
        return;

    call_object_setCounterTime_sub_80F7F7C(0x18, obj);

    u8 target_x = LD8(attack_vars + oAIAttackVars_TargetPanelX);
    u8 target_y = LD8(attack_vars + oAIAttackVars_TargetPanelY);
    ST8(obj + oBattleObject_PanelX, target_x);
    ST8(obj + oBattleObject_PanelY, target_y);

    call_object_setCoordinatesFromPanels_sub_80F7F7C(obj);
    call_object_updateCollisionPanels_sub_80F7F7C(obj);

    ST16(attack_vars + oAIAttackVars_HitElement, 0xC);
}

/* sub_80F7F7C(r5 = object, r7 = attack vars); outputs r1 r3 are left by callees */
Next sub_80F7F7C(void) {
    advance_attack_step_sub_80F7F7C(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80F7FA2 ── */
/* Counts down the attack step timer. When the timer is zero, starts the
 * attack step: sets the element to 4 and the timer to 20. Otherwise it
 * ticks the timer down, and once the timer runs out it sets the hit
 * element to 0x10. */
static void update_attack_step_timer_sub_80F7FA2(u32 attack_vars) {
    u8 element = LD8(attack_vars + oAIAttackVars_AttackElement);

    if (element == 0) {
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x14);
        return;
    }

    u32 timer = LD16(attack_vars + oAIAttackVars_StepTimer);
    u32 remaining = timer - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)remaining);

    /* Still counting: the timer is positive as a signed 32-bit value. */
    if ((s32)remaining > 0)
        return;

    /* The assembly stores at attack_vars + HitElement, not at the struct base. */
    ST16(attack_vars + oAIAttackVars_HitElement, 0x10);
}

/* sub_80F7FA2(r7 = attack vars) */
Next sub_80F7FA2(void) {
    update_attack_step_timer_sub_80F7FA2(R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackFormationTick_80F7FC2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_sub_80C92CC_result_sub_80F7FC2;
/* register form: generated wrapper: sub_80C92CC has no typed C interface yet */
static inline call_sub_80C92CC_result_sub_80F7FC2 call_sub_80C92CC_sub_80F7FC2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80C92CC);
    return (call_sub_80C92CC_result_sub_80F7FC2){ R5, R7 };
}

/* AI attack state machine tick result: r1 = step timer (or pass-through), r5 = battle object. */
struct attack_tick_result {
    u32 r1;
    u32 r5;
};

/* One tick of the AI attack formation timer.
 * First call (AttackElement == 0): initializes element, packs difficulty/boost into
 * registers, calls sub_80C92CC for formation/damage setup, computes a 16-bit step timer.
 * Subsequent calls: decrements the timer; when it reaches zero, transitions to hit phase. */
static struct attack_tick_result ai_attack_tick(u32 battle_obj, u32 vars, u32 r1_in) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* Mark this attack as active (element 4). */
        ST8(vars + oAIAttackVars_AttackElement, 4);

        /* Gather formation parameters. */
        u32 panel_x = LD8(battle_obj + oBattleObject_PanelX);
        u32 panel_y = LD8(battle_obj + oBattleObject_PanelY);
        u32 init    = LD8(vars + oAIAttackVars_InitFlag);
        u32 tier    = LD8(vars + oAIAttackVars_AiDifficultyTier);
        u32 lookup  = LD8(A_dword_80F8010 + tier);
        u32 boost2  = LD8(vars + oAIAttackVars_AttackBoost2);
        u32 damage  = LD32(vars + oAIAttackVars_Damage);

        /* Pack difficulty params into r3/r4 as the original's orr sequence does:
         *   r3 = boost2 << 8
         *   r4 = tier | (lookup << 16) | (boost2 << 8) */
        u32 packed_r3 = boost2 << 8;
        u32 packed_r4 = tier | (lookup << 16) | (boost2 << 8);

        call_sub_80C92CC_sub_80F7FC2(panel_x, panel_y, init, packed_r3, packed_r4, battle_obj, damage);

        /* Step timer = 4 * lookup[tier] * boost2 + lookup[tier], stored as u16. */
        u32 tier2   = LD8(vars + oAIAttackVars_AiDifficultyTier);
        u32 lookup2 = LD8(A_dword_80F8010 + tier2);
        u32 boost2b = LD8(vars + oAIAttackVars_AttackBoost2);
        u32 timer   = 4u * lookup2 * boost2b + lookup2;

        ST16(vars + oAIAttackVars_StepTimer, timer);

        return (struct attack_tick_result){ timer, battle_obj };
    }

    /* Timer tick: decrement step counter (16-bit field, 32-bit arithmetic). */
    u32 count = (u32)LD16(vars + oAIAttackVars_StepTimer);
    count -= 1;
    ST16(vars + oAIAttackVars_StepTimer, count);

    /* When the timer expires (result <= 0 signed), enter the hit phase. */
    if ((s32)count <= 0) {
        ST16(vars + oAIAttackVars_HitElement, 0x14);
    }

    return (struct attack_tick_result){ r1_in, battle_obj };
}

/* battle_aiAttackFormationTick_80F7FC2(r5 = battle object, r7 = AI attack vars, r1 = pass-through) -> r1, r5 */
Next battle_aiAttackFormationTick_80F7FC2(void) {
    /* register form: r4 and r6 are push/pop-saved in the original (used as locals for
     * sub_80C92CC arguments); reproduce the preservation here. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    struct attack_tick_result result = ai_attack_tick(R5, R7, R1);
    R1 = result.r1;
    R5 = result.r5;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sub_80F8014 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80F8014;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80F8014 call_object_setFlag1_sub_80F8014(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80F8014){ R1, R2 };
}

/* Per-frame step of the AI attack state machine.
 * battleObj: the battle object (r5). attackVars: the AI attack variables (r7).
 *
 * First call (AttackElement == 0): set the element to 4, switch the object to
 * anim 4, block sliding, and start a 6-frame step timer.
 * Later calls: count the timer down. When it reaches zero (or goes below),
 * set HitElement to 0x18. */
static void ai_attack_step_sub_80F8014(u32 battleObj, u32 attackVars) {
    u32 remaining;

    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
        ST8(battleObj + oBattleObject_CurAnim, 4);
        call_object_setFlag1_sub_80F8014(OBJECT_FLAGS_CANNOT_SLIDE, battleObj);
        ST16(attackVars + oAIAttackVars_StepTimer, 6);
        return;
    }

    /* Timer is a zero-extended u16, so the 32-bit subtraction cannot overflow;
     * the signed test below matches the original's bgt. */
    remaining = (u32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, remaining);
    if ((s32)remaining > 0)
        return;

    /* The original writes HitElement (strh [r7,#oAIAttackVars_HitElement]). */
    ST16(attackVars + oAIAttackVars_HitElement, 0x18);
}

/* sub_80F8014: r5 = battle object, r7 = AI attack vars. Clobbers only flags and
 * r0/r2; r1 is written only by the object_setFlag1 call on the first-step path. */
Next sub_80F8014(void) {
    ai_attack_step_sub_80F8014(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiStepPanelMove_80F803E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_80F803E;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80F803E call_object_removePanelReserve_sub_80F803E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80F803E){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80F803E(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_80F803E;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_80F803E call_object_updateCollisionPanels_sub_80F803E(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_80F803E){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_sub_80F803E;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_sub_80F803E call_object_clearFlag_sub_80F803E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_sub_80F803E){ R1, R2 };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_sub_80F803E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* AI attack step handler for a battle object.
 * When AttackElement == 0 (first entry): kick off a panel move — mark the
 * element as active, switch to the moving animation, release the panel
 * reservation at the old coords, copy future-panel coords into active-panel
 * storage, release the reservation at the new coords, recompute screen position
 * and collision, then toggle flags and seed the step timer to 8.
 * When AttackElement != 0: tick down the step timer; on expiry (timer <= 0)
 * advance the next-state element to 0x1C.
 * Returns the R1 output (from the final clearFlag on the kickoff path,
 * or the input value unchanged on the tick path). */
static u32 ai_attack_step_sub_80F803E(u32 obj, u32 ai_vars, u32 r1_in) {
    if (LD8(ai_vars + oAIAttackVars_AttackElement) != 0) {
        /* Tick down the per-step cooldown */
        u32 timer = (u32)LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
        ST16(ai_vars + oAIAttackVars_StepTimer, (u16)timer);
        if ((s32)timer <= 0) {
            /* Cooldown expired: advance to hit-state element */
            ST16(ai_vars + oAIAttackVars_HitElement, 0x1C);
        }
        return r1_in;
    }

    /* First entry: begin the panel move */
    ST8(ai_vars + oAIAttackVars_AttackElement, 4);
    ST8(obj + oBattleObject_CurAnim, 3);

    /* Release reservation at the current panel */
    call_object_removePanelReserve_sub_80F803E(
        LD8(obj + oBattleObject_PanelX),
        LD8(obj + oBattleObject_PanelY),
        obj);

    /* Commit future-panel coords and release reservation at the new panel */
    ST8(obj + oBattleObject_PanelX, LD8(obj + oBattleObject_FuturePanelX));
    ST8(obj + oBattleObject_PanelY, LD8(obj + oBattleObject_FuturePanelY));

    call_object_removePanelReserve_sub_80F803E(
        LD8(obj + oBattleObject_PanelX),
        LD8(obj + oBattleObject_PanelY),
        obj);

    /* Recompute screen-space position and collision data */
    call_object_setCoordinatesFromPanels_sub_80F803E(obj);
    call_object_updateCollisionPanels_sub_80F803E(obj);

    /* Clear movement-pending flag, set "currently moving", clear another flag */
    call_object_clearFlag_sub_80F803E(0x40, obj);
    call_object_setFlag1_sub_80F803E(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    u32 r1 = call_object_clearFlag_sub_80F803E(1u << 0x16, obj).r1;

    /* Seed the step timer for subsequent ticks */
    ST16(ai_vars + oAIAttackVars_StepTimer, 8);
    return r1;
}

Next battle_aiStepPanelMove_80F803E(void) {
    R1 = ai_attack_step_sub_80F803E(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── sub_80F8094 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80F8094;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80F8094 call_object_exitAttackState_sub_80F8094(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80F8094){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack-step timer. On the first step (AttackElement == 0), latch element 4,
 * clear the animation, and load the attack's duration into the step timer.
 * Otherwise count the timer down, and once it runs out, leave the attack state. */
static void ai_attack_step_sub_80F8094(u32 obj, u32 state_arg, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(obj + oBattleObject_CurAnim, 0);
        ST16(vars + oAIAttackVars_StepTimer, LD16(vars + oAIAttackVars_AttackDuration));
        return;
    }

    /* Signed compare: the timer is a 16-bit value that may go to -1 when it is 0. */
    s32 timer = (s32)LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, (u16)timer);
    if (timer > 0)
        return;

    /* Timer expired: the callee sets r1/r3 itself, so nothing else is returned here. */
    call_object_exitAttackState_sub_80F8094(obj, state_arg, vars);
}

/* sub_80F8094(r5 = object, r6 = state arg, r7 = attack vars).
 * Outputs r1 and r3 are left as the callee (or the untouched path) leaves them. */
Next sub_80F8094(void) {
    ai_attack_step_sub_80F8094(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── object_pickRandomAdjacentPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_object_pickRandomAdjacentPanel;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_pickRandomAdjacentPanel call_object_checkPanelParameters_object_pickRandomAdjacentPanel(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_pickRandomAdjacentPanel){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_object_pickRandomAdjacentPanel;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_object_pickRandomAdjacentPanel call_GetPositiveSignedRNG_object_pickRandomAdjacentPanel(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_object_pickRandomAdjacentPanel){ R0, R2, R3, R7 };
}

/* (delta-x, delta-y) byte pairs: panels adjacent to the object's own panel,
 * in up / down / left / right order. */
#define PANEL_ADJ_TABLE     A_byte_80F81B8
#define PANEL_ADJ_STRIDE    2

/* Layout of the guest stack frame the adapter carves out: saved arguments
 * plus the two candidate byte lists. */
#define FRAME_SIZE          0x14
#define FRAME_TARGET_PTR    0x00
#define FRAME_CHECK_P2      0x04
#define FRAME_CHECK_P3      0x08
#define FRAME_NORMAL_LIST   0x0C  /* valid off-row candidates (up to four) */
#define FRAME_ROW_LIST      0x10  /* valid same-row candidates (up to four) */
#define DESCRIPTOR_ROW      0x13  /* the battle object's own panel row */

/* register form: BIOS service — dividend in r0, divisor in r1, result left
 * in r1, exactly as the original's "svc 6" modulo step. */
static u32 swi6_pick_index(u32 random_value, u32 count) {
    R0 = random_value;
    R1 = count;
    swi_call(6);
    return R1;
}

/* Pick one of the four panels adjacent to the battle object obj.
 * Each neighbour is checked with object_checkPanelParameters; valid ones are
 * packed as (row << 4 | column) into one of two lists: same row as the
 * object's own row (descriptor byte 0x13) or a different row.
 * A random entry is drawn from the off-row list first, falling back to the
 * same-row list; with no candidates at all the column is 0 and the row is
 * the last one tested, mirroring the original's leftover r1.
 * frame is the guest stack block that holds the lists and saved arguments. */
static u32 pick_random_adjacent_panel(u32 descriptor, u32 check_p2, u32 check_p3,
                                      u32 obj, u32 frame, u32 *out_row) {
    ST32(frame + FRAME_TARGET_PTR, descriptor);
    ST32(frame + FRAME_CHECK_P2, check_p2);
    ST32(frame + FRAME_CHECK_P3, check_p3);

    u32 normal_count = 0;   /* entries in the off-row list */
    u32 row_count = 0;      /* entries in the same-row list */
    u32 last_row = 0;       /* last adjacent row tested (r1 after the loop) */

    for (u32 dir = 0; dir < 4; dir++) {
        /* signed (dx, dy) of this neighbour */
        u32 entry = PANEL_ADJ_TABLE + dir * PANEL_ADJ_STRIDE;
        u32 column = LD8(obj + oBattleObject_PanelX) + (u32)LDS8(entry);
        last_row   = LD8(obj + oBattleObject_PanelY) + (u32)LDS8(entry + 1);

        if (call_object_checkPanelParameters_object_pickRandomAdjacentPanel(column, last_row, check_p2, check_p3).r0 == 0)
            continue;       /* panel is not walkable */

        u32 own_row = LD8(descriptor + DESCRIPTOR_ROW);
        u32 packed = (column | (last_row << 4));

        if (last_row == own_row) {
            ST8(frame + FRAME_ROW_LIST + row_count, packed);
            row_count++;
        } else {
            ST8(frame + FRAME_NORMAL_LIST + normal_count, packed);
            normal_count++;
        }
    }

    u32 list;
    u32 index;
    if (normal_count != 0) {
        index = swi6_pick_index(call_GetPositiveSignedRNG_object_pickRandomAdjacentPanel().r0, normal_count);
        list = frame + FRAME_NORMAL_LIST;
    } else if (row_count != 0) {
        index = swi6_pick_index(call_GetPositiveSignedRNG_object_pickRandomAdjacentPanel().r0, row_count);
        list = frame + FRAME_ROW_LIST;
    } else {
        *out_row = last_row;
        return 0;
    }

    u32 packed = LD8(list + index);
    *out_row = packed >> 4;               /* high nibble: panel row */
    return (packed << 29) >> 29;          /* low bits: panel column */
}

/* object_pickRandomAdjacentPanel(r0 = battle object descriptor,
 *                                r2 r3 = panel-check parameters, r5 = battle object)
 *                            -> r0 = panel column, r1 = panel row */
Next object_pickRandomAdjacentPanel(void) {
    /* register form: the candidate lists are guest memory whose addresses
     * depend on the guest stack (the original stores/loads through SP and the
     * BIOS index service may read them), so the frame block is created here
     * and its base passed to the typed routine. */
    u32 row;
    SP -= FRAME_SIZE;
    u32 column = pick_random_adjacent_panel(R0, R2, R3, R5, SP, &row);
    R0 = column;
    R1 = row;
    SP += FRAME_SIZE;
    RETURN_TO_CALLER();
}

/* ── sub_80F81C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getEnemyDirection_result_sub_80F81C0;
/* register form: generated wrapper: object_getEnemyDirection has no typed C interface yet */
static inline call_object_getEnemyDirection_result_sub_80F81C0 call_object_getEnemyDirection_sub_80F81C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getEnemyDirection);
    return (call_object_getEnemyDirection_result_sub_80F81C0){ R0 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_sub_80F81C0;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_80F81C0 call_object_checkPanelParameters_sub_80F81C0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_80F81C0){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r7; } call_object_getPanelsExceptCurrentFiltered_result_sub_80F81C0;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result_sub_80F81C0 call_object_getPanelsExceptCurrentFiltered_sub_80F81C0(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result_sub_80F81C0){ R0, R1, R2, R3, R4, R7 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_sub_80F81C0;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80F81C0 call_GetPositiveSignedRNG_sub_80F81C0(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80F81C0){ R0, R2, R3 };
}

/* Result registers of pick_random_panel_sub_80F81C0. r7 is the entry value, passed through because the
 * original's pop restores it. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r5;
    u32 r7;
} PanelPick_sub_80F81C0;

/* The GBA BIOS Div (SWI 6): the quotient and remainder truncate toward zero and the remainder
 * takes the dividend's sign. absQuotient is |quotient|, which the BIOS leaves in r3. */
typedef struct {
    u32 remainder;
    u32 absQuotient;
} DivResult;

static DivResult bios_div_sub_80F81C0(u32 num, u32 den) {
    bool numNeg = (num & 0x80000000u) != 0;
    bool denNeg = (den & 0x80000000u) != 0;
    u32 numMag = numNeg ? 0u - num : num;
    u32 denMag = denNeg ? 0u - den : den;
    u32 qMag = numMag / denMag;
    u32 rMag = numMag % denMag;
    DivResult d;
    d.absQuotient = qMag;
    d.remainder = numNeg ? 0u - rMag : rMag;
    return d;
}

/* Collects the panels 2 and 3 steps back from the object that pass the check, then picks one
 * at random. Each list byte packs x in the low nibble and y in the high nibble.
 * frame is the guest address of this function's stack frame; the list starts 0x10 above it. */
static PanelPick_sub_80F81C0 pick_random_panel_sub_80F81C0(u32 obj, u32 arg2, u32 arg3, u32 r5, u32 r7, u32 frame) {
    u32 buf = frame + 0x10;
    u32 baseX = LD8(obj + 0x12);
    u32 baseY = LD8(obj + 0x13);
    u32 count = 0;
    u32 distance;
    PanelPick_sub_80F81C0 out;

    /* Frame locals the original stores before anything else. */
    ST32(frame + 0, baseX);
    ST32(frame + 4, baseY);
    ST32(frame + 8, arg2);
    ST32(frame + 0xC, arg3);

    /* Candidates two and three steps back along the enemy direction. */
    for (distance = 2; distance <= 3; distance++) {
        u32 dir = call_object_getEnemyDirection_sub_80F81C0(r5).r0;
        u32 candidateX = baseX - distance * dir;
        call_object_checkPanelParameters_result_sub_80F81C0 check;

        /* The original spills candidateX and baseY to the stack around the call. */
        ST32(frame - 8, candidateX);
        ST32(frame - 4, baseY);
        check = call_object_checkPanelParameters_sub_80F81C0(candidateX, baseY, arg2, arg3);
        r5 = check.r5;   /* the check may change r5; the next lookup uses it */

        if (check.r0 != 0) {
            ST8(buf + count, candidateX | (baseY << 4));
            count++;
        }
    }

    /* No candidate passed: fall back to the filtered panel list. */
    if (count == 0) {
        call_object_getPanelsExceptCurrentFiltered_result_sub_80F81C0 panels =
            call_object_getPanelsExceptCurrentFiltered_sub_80F81C0(arg2, arg3, r5, buf);
        count = panels.r0;
        if (count == 0) {
            out.r0 = 0;
            out.r1 = panels.r1;
            out.r3 = panels.r3;
            out.r5 = r5;
            out.r7 = r7;
            return out;
        }
    }

    /* Pick a random entry: index = rng % count, using the BIOS Div semantics above. */
    {
        u32 rng = call_GetPositiveSignedRNG_sub_80F81C0().r0;
        DivResult d = bios_div_sub_80F81C0(rng, count);
        u32 picked = LD8(buf + d.remainder);

        out.r0 = picked & 7;
        out.r1 = picked >> 4;
        out.r3 = d.absQuotient;
        out.r5 = r5;
        out.r7 = r7;
        return out;
    }
}

/* sub_80F81C0(r0 = object, r2 = arg2, r3 = arg3, r5) -> r0 r1 r3 r5 (r6 and r7 unchanged) */
Next sub_80F81C0(void) {
    /* register form: the candidate list is a byte buffer in this function's stack frame
     * (the original does sub sp,#0x28 after its push). Its guest address is passed to the
     * callees, so SP is moved down for the frame during the call and restored after it. */
    SP -= 0x38;
    PanelPick_sub_80F81C0 pick = pick_random_panel_sub_80F81C0(R0, R2, R3, R5, R7, SP);
    SP += 0x38;
    R0 = pick.r0;
    R1 = pick.r1;
    R3 = pick.r3;
    R5 = pick.r5;
    R7 = pick.r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickPanel_80F8256 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5; bool c, v; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_object_getPanelsInColumnFiltered_result;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result call_object_getPanelsInColumnFiltered(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_sub_80F8256;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80F8256 call_GetPositiveSignedRNG_sub_80F8256(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80F8256){ R0, R2, R3 };
}

/* battle_pickPanel_80F8256: pick a panel column for a battle object.
 *
 * Reads the object's column-preference byte at [r5+0x16], looks up a
 * two-byte entry in a table, validates the panel via checkPanelParameters,
 * and on success enumerates valid panels in that column with
 * getPanelsInColumnFiltered, then randomly selects one using the game RNG
 * and the BIOS Mod service.  Returns the chosen panel's column (lower
 * nibble) in r0 and row (upper nibble) in r1.
 *
 * If checkPanelParameters rejects the panel the function returns the raw
 * table bytes.  If no panels pass the column filter it returns 0 in r0.
 */

typedef struct {
    u32 col;   /* lower nibble (column) or table byte 0 on reject */
    u32 row;   /* upper nibble (row)    or table byte 1 on reject */
} pick_panel_result;

/* GBA BIOS SWI 6 (Mod): R0 = dividend, R1 = divisor → R0 = quotient, R1 = remainder. */
static u32 gba_swi6_mod(u32 dividend, u32 divisor) {
    /* register form: BIOS Mod puts the remainder in R1, which swi_call does not return */
    R0 = dividend;
    R1 = divisor;
    (void)swi_call(6);
    return R1;
}

static pick_panel_result pick_panel(u32 r2_in, u32 r3_in, u32 r5_in) {
    pick_panel_result res;

    /* Look up this object's preferred panel coordinates in the two-byte table. */
    u32 flag     = LD8(r5_in + 0x16);
    u32 entry    = A_dword_80F82AC + (flag << 1);
    u32 want_col = LD8(entry);
    u32 want_row = LD8(entry + 1);

    /* Reject if checkPanelParameters returns non-zero. */
    call_object_checkPanelParameters_result chk =
        call_object_checkPanelParameters(want_col, want_row, r2_in, r3_in);

    if (chk.r0 != 0) {
        res.col = want_col;
        res.row = want_row;
        return res;
    }

    /* Allocate a stack buffer for the filtered panel list (0x20 bytes, matching
     * the original's sub sp, #0x20 after the saved-register push). */
    /* register form: getPanelsInColumnFiltered writes into a buffer whose address
     * is passed as R7 at a guest stack location, so we must carve out SP space */
    SP -= 0x30;
    ST32(SP, r2_in);       /* keep the saved-r2 slot (original reloads it after check) */
    ST32(SP + 4, r3_in);   /* keep the saved-r3 slot */
    u32 buffer = SP + 8;

    /* Enumerate panels in the chosen column, passing want_col as r0 (the original
     * uses the table byte that was just popped into r0). */
    call_object_getPanelsInColumnFiltered_result filt =
        call_object_getPanelsInColumnFiltered(want_col, r2_in, r3_in, buffer);

    u32 count = filt.r0;

    if (count == 0) {
        res.col = 0;
        res.row = filt.r1;
        SP += 0x30;
        return res;
    }

    /* Pick a random index into the panel list via the game RNG and BIOS modulo. */
    call_GetPositiveSignedRNG_result_sub_80F8256 rng = call_GetPositiveSignedRNG_sub_80F8256();
    u32 index = gba_swi6_mod(rng.r0, count);

    /* Read the packed byte: lower nibble = column, upper nibble = row. */
    u32 byte   = LD8(buffer + index);
    res.row    = byte >> 4;
    res.col    = byte & 0xF;

    SP += 0x30;
    return res;
}

Next battle_pickPanel_80F8256(void) {
    u32 saved_r7 = R7;
    pick_panel_result r = pick_panel(R2, R3, R5);
    R0 = r.col;
    R1 = r.row;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80F82E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80F82E2;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80F82E2 call_object_getFrontDirection_sub_80F82E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80F82E2){ R0 };
}

/* Returns the target panel byte (target+0x12) when the offset from the target
 * line is not positive. Otherwise returns 6 for an object with Alliance 0 and 1
 * for any other alliance. The original leaves r2 as the loaded byte on the
 * first path, and r0 and r2 always hold the returned value on exit. */
static u32 ai_attack_target_value(u32 battleObject, u32 attackVars) {
    u32 frontDirection = call_object_getFrontDirection_sub_80F82E2(battleObject).r0;
    u32 targetObject = LD32(attackVars + oAIAttackVars_TargetObjectPtr);
    u32 targetPanel = LD8(targetObject + 0x12);
    u32 offset = LD8(battleObject + oBattleObject_PanelX) + frontDirection - targetPanel;
    s32 product = (s32)(frontDirection * offset);

    if (product <= 0)
        return targetPanel;
    if (LD8(battleObject + oBattleObject_Alliance) == 0)
        return 6;
    return 1;
}

/* sub_80F82E2(r5 = battle object, r7 = AI attack vars) -> r0, r2 */
Next sub_80F82E2(void) {
    R0 = ai_attack_target_value(R5, R7);
    R2 = R0;
    RETURN_TO_CALLER();
}

/* ── sub_80F8540 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_getAiDifficultyTier_800FE36_result_sub_80F8540;
/* register form: generated wrapper: battle_getAiDifficultyTier_800FE36 has no typed C interface yet */
static inline call_battle_getAiDifficultyTier_800FE36_result_sub_80F8540 call_battle_getAiDifficultyTier_800FE36_sub_80F8540(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAiDifficultyTier_800FE36);
    return (call_battle_getAiDifficultyTier_800FE36_result_sub_80F8540){ R0, R2 };
}

typedef struct { u32 r0, r2, r4, r5; } call_battle_findPlayer_result_sub_80F8540;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_sub_80F8540 call_battle_findPlayer_sub_80F8540(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_sub_80F8540){ R0, R2, R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5, r8; } call_battle_spawnLinkedLaserShot_result;
/* register form: generated wrapper: battle_spawnLinkedLaserShot has no typed C interface yet */
static inline call_battle_spawnLinkedLaserShot_result call_battle_spawnLinkedLaserShot(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_spawnLinkedLaserShot);
    return (call_battle_spawnLinkedLaserShot_result){ R2, R3, R4, R5, R8 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r8; bool z, n, c, v; } call_battle_spawnSpecies41ObjectAtPanelWithAlliance_result;
/* register form: generated wrapper: battle_spawnSpecies41ObjectAtPanelWithAlliance has no typed C interface yet */
static inline call_battle_spawnSpecies41ObjectAtPanelWithAlliance_result call_battle_spawnSpecies41ObjectAtPanelWithAlliance(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(battle_spawnSpecies41ObjectAtPanelWithAlliance);
    return (call_battle_spawnSpecies41ObjectAtPanelWithAlliance_result){ R0, R1, R2, R3, R5, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Starting panel (x, y) of the shot, one pair per alliance: (1, 2) and (6, 2). */
#define SHOT_PANEL_TABLE A_byte_80F8578

/* Offset into the attacker object of the area handed to the laser spawner. */
#define ATTACKER_LASER_WORK_OFFSET 0x60

/* Fire a linked laser shot at the opposing player from the attacker's side,
 * then spawn a species 0x41 object at the same starting panel.
 * r3 and r8 are not set here; they are passed on to the spawners.
 * The result registers and flags are the ones the last spawner leaves behind. */
static void spawn_laser_attack(u32 attacker, u32 r3, u32 r8) {
    u32 difficulty_tier = call_battle_getAiDifficultyTier_800FE36_sub_80F8540(attacker).r0;

    u32 opponent_alliance = LD8(attacker + oBattleObject_Alliance) ^ 1;
    /* register form: findPlayer's wrapper takes no r4, yet the tier must be in r4
     * across that call, whose r4 result goes to the laser spawner */
    R4 = difficulty_tier;
    call_battle_findPlayer_result_sub_80F8540 opponent = call_battle_findPlayer_sub_80F8540(opponent_alliance);

    u32 panel = SHOT_PANEL_TABLE + (LD8(attacker + oBattleObject_Alliance) << 1);
    u32 panel_x = LD8(panel);
    u32 panel_y = LD8(panel + 1);

    call_battle_spawnLinkedLaserShot_result laser = call_battle_spawnLinkedLaserShot(
        panel_x, panel_y, opponent.r2, r3, opponent.r4, opponent.r5,
        opponent.r0, opponent.r5 + ATTACKER_LASER_WORK_OFFSET, r8);

    call_battle_spawnSpecies41ObjectAtPanelWithAlliance(
        panel_x, panel_y, laser.r2, laser.r3, laser.r4, laser.r5, laser.r8);
}

/* sub_80F8540(r3, r5 = attacker, r8); r4, r6 and r7 are preserved */
Next sub_80F8540(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_laser_attack(R5, R3, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiGetAttackIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_battle_aiGetAttackIndex;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_battle_aiGetAttackIndex call_sub_800FE28_battle_aiGetAttackIndex(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_battle_aiGetAttackIndex){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_aiGetAttackIndex(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* battle_aiGetAttackIndex: pick the attack the AI wants to use.
 * sub_800FE28 looks up the base attack index from the AI config data
 * (dword_80F85D0 holds a pointer to it); if the battle object's flag word
 * has bits 15 or 13 set, the alternate attack (base index + 60) is used. */
static u32 ai_pick_attack(u32 config, u32 object) {
    u32 index = call_sub_800FE28_battle_aiGetAttackIndex(config, object).r0;
    u32 flags = call_object_getFlag_battle_aiGetAttackIndex(object);

    if (flags & 0xA000)
        index += 0x3C;
    return index;
}

/* battle_aiGetAttackIndex(r5 = battle object) -> r0 */
Next battle_aiGetAttackIndex(void) {
    R0 = ai_pick_attack(A_dword_80F85D0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80F85D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80F85D4;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80F85D4 call_sub_800FE28_sub_80F85D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80F85D4){ R0, R2 };
}

/* sub_80F85D4: pass the flag table at dword_80F85E4 to sub_800FE28 and return its result.
 * r5 is forwarded untouched; r1/r2 and the flags are clobbered by the callee. */
static u32 sub_80F85D4_body(u32 r5) {
    return call_sub_800FE28_sub_80F85D4(A_dword_80F85E4, r5).r0;
}

Next sub_80F85D4(void) {
    R0 = sub_80F85D4_body(R5);
    RETURN_TO_CALLER();
}

/* ── battle_getSignedDistanceToOpposingBattler_80F8610 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_battle_findPlayer_result_sub_80F8610;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_sub_80F8610 call_battle_findPlayer_sub_80F8610(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_sub_80F8610){ R0, R5 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_getClosestPanelMatchingRowFiltered_result_sub_80F8610;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result_sub_80F8610 call_object_getClosestPanelMatchingRowFiltered_sub_80F8610(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result_sub_80F8610){ R0, R2, R3, R4, R5 };
}

/* Per-side parameters for the closest-panel lookup (byte_80F864C), indexed
 * by alliance with an 8-byte stride: side 0 -> {0, 0x20},
 * side 1 -> {0x20, 0}. */

/* Signed horizontal distance between the battler fighting from the opposite
 * side of the field and the closest panel in that battler's row, searched
 * with this object's side's parameters. Returns 0 when no panel was found
 * (the original simply leaves the callee's 0 in r0). The sign of the result
 * depends on which side this object is on. */
static u32 distance_to_opposing_battler(u32 self) {
    /* Find the battler on the other side of the field. */
    u32 foe_alliance = LD8(self + oBattleObject_Alliance) ^ 1;
    u32 foe = call_battle_findPlayer_sub_80F8610(foe_alliance).r0;
    u32 foe_x = LD8(foe + oBattleObject_PanelX);
    u32 foe_y = LD8(foe + oBattleObject_PanelY);

    /* This object's own side, re-read after the lookup as the original does. */
    u32 alliance = LD8(self + oBattleObject_Alliance);
    u32 params = A_byte_80F864C + (alliance << 3);

    u32 found = call_object_getClosestPanelMatchingRowFiltered_sub_80F8610(
        alliance, foe_y, LD32(params), LD32(params + 4)).r0;

    if (found == 0)
        return 0;               /* no panel found: result is the callee's 0 */
    if (alliance == 0)
        return foe_x - found;   /* foe sits to the right of the panel */
    else
        return found - foe_x;   /* foe sits to the left of the panel */
}

/* battle_getSignedDistanceToOpposingBattler_80F8610(r5 = this BattleObject, r10 = battle state) -> r0, r5 (unchanged) */
Next battle_getSignedDistanceToOpposingBattler_80F8610(void) {
    u32 self = R5;
    R0 = distance_to_opposing_battler(self);
    R5 = self;                  /* output r5: the original leaves it unchanged */
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadAttackVarsFromTables ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_aiGetVersionedTableEntry_800FE12_result_battle_aiLoadAttackVarsFromTables;
/* register form: generated wrapper: battle_aiGetVersionedTableEntry_800FE12 has no typed C interface yet */
static inline call_battle_aiGetVersionedTableEntry_800FE12_result_battle_aiLoadAttackVarsFromTables call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackVarsFromTables(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return (call_battle_aiGetVersionedTableEntry_800FE12_result_battle_aiLoadAttackVarsFromTables){ R0, R2 };
}

/* Load the AI attack parameters for one battle object from the two
 * versioned data tables (low and high half of the damage word, entries
 * are 8 bytes apart) and store the combined value at offset 0xA0 in the
 * object's AI data block. */
static void load_attack_vars(u32 entryIndex, u32 battleObject) {
    u32 lowWord  = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackVarsFromTables(
                       entryIndex * 8 + A_byte_80F86BC, battleObject).r0;
    u32 highWord = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackVarsFromTables(
                       entryIndex * 8 + A_byte_80F86E0, battleObject).r0;
    u32 damage   = lowWord | (highWord << 16);

    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    ST32(aiData + 0xA0 + oAIAttackVars_Damage, damage);
}

/* battle_aiLoadAttackVarsFromTables(r0 = table entry index, r5 = battle object) */
Next battle_aiLoadAttackVarsFromTables(void) {
    load_attack_vars(R0, R5);
    RETURN_TO_CALLER();
}

/* ── ai_attack_dispatchByHitElement_80F870C ── */
/* ai_attack_dispatchByHitElement_80F870C -- AI attack dispatcher.
 *
 * Reads the HitElement byte from the AI attack vars (r7) and calls one of
 * three element handlers through the table at off_80F8720:
 *   entry 0 -> battle_aiAttackStep_80F872C
 *   entry 1 -> ai_attackStepWindupAnim3Hit8
 *   entry 2 -> ai_tickAttackWindup_80F87DA
 * The raw HitElement byte is used directly as the BYTE offset into the
 * table (the game stores it already scaled to 0/4/8), and the handler is
 * entered with r0 = that same element value and r1 = its own table entry.
 * r5/r6 and the other live registers simply stay live for the handler;
 * whatever it leaves in r1 and r8-r12 is what this function leaves for its
 * caller, and r7 comes back as it was on entry (the original wraps the
 * call in push {r7,lr}/pop {r7,pc}).
 */

/* register form: indirect call through the element handler table; the
   table holds thumb addresses, and r7 must be restored after the handler
   returns just as the original's pop {r7,pc} does. */
static void call_element_handler_sub_80F870C(u32 handler, u32 element) {
    u32 saved_r7 = R7;
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R7 = saved_r7;
}

/* Look up the handler for the current hit element and run it. */
static void dispatch_element_attack(u32 attack_vars) {
    u32 element = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80F8720 + element); /* byte offset, not word index */
    call_element_handler_sub_80F870C(handler, element);
}

/* ai_attack_dispatchByHitElement_80F870C(r5/r6 pass through, r7 = AI attack vars, lr = return address)
 * -> r1 r5 r8 r9 r10 r11 r12 as left by the handler, r7 preserved. */
Next ai_attack_dispatchByHitElement_80F870C(void) {
    dispatch_element_attack(R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_80F872C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_sub_80F872C;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80F872C call_object_canMove_sub_80F872C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80F872C){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80F872C;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80F872C call_object_reservePanel_sub_80F872C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80F872C){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80F872C;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80F872C call_object_setFlag1_sub_80F872C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80F872C){ R1, R2 };
}

/* battle_aiAttackStep_80F872C: AI attack step logic – chooses a panel, reserves it, and
 * advances the attack state machine for one battle object. */

/* Table indexed by alliance * 8 (two u32 entries per alliance). */
/* A_byte_80F8784 is provided as an assembler constant macro. */

/* ---- helper: invoke the panel-choose callback via bx r0 ---- */

typedef struct { u32 r0; u32 r1; } PanelChooseResult;

/* register form: call through a function pointer stored in AI vars (mov lr,pc; bx r0) */
static PanelChooseResult invoke_panel_callback_sub_80F872C(u32 func_addr,
                                               u32 tbl_base,
                                               u32 tbl_val0,
                                               u32 tbl_val1)
{
    R0 = func_addr;
    R1 = tbl_base;
    R2 = tbl_val0;
    R3 = tbl_val1;
    GUEST_CALL_ADDR(func_addr);
    PanelChooseResult res;
    res.r0 = R0;
    res.r1 = R1;
    return res;
}

/* ---- main typed body ---- */

/* Returns the value that should appear in R1 on exit.
 * object  = R5 (battle object pointer)
 * ai_vars = R7 (AI attack variables pointer)
 * r1_in   = R1 carried through on paths that never write it */
static u32 ai_attack_step_sub_80F872C(u32 object, u32 ai_vars, u32 r1_in)
{
    u8 elem = LD8(ai_vars + oAIAttackVars_AttackElement);

    /* --- AttackElement already set: tick the step timer --- */
    if (elem != 0) {
        s32 timer = (s32)LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
        ST16(ai_vars + oAIAttackVars_StepTimer, (u16)timer);
        if (timer > 0)
            return r1_in;                 /* still waiting; r1 unchanged */
        ST16(ai_vars + oAIAttackVars_HitElement, 4);
        return r1_in;
    }

    /* --- First tick: begin the attack --- */
    ST8(ai_vars + oAIAttackVars_AttackElement, 4);

    call_object_canMove_result_sub_80F872C move_res = call_object_canMove_sub_80F872C(object);
    r1_in = move_res.r1;                 /* canMove writes R1 */

    if (move_res.z) {
        /* Cannot move – cancel the attack with a fixed duration. */
        ST16(ai_vars + oAIAttackVars_AttackDuration, 0x50);
        ST16(ai_vars + oAIAttackVars_HitElement, 8);
        return r1_in;
    }

    /* --- Move possible: pick a panel via the alliance callback --- */
    u32 alliance = LD8(object + oBattleObject_Alliance);
    u32 entry_addr = A_byte_80F8784 + (alliance << 3);
    u32 tbl_val0 = LD32(entry_addr);
    u32 tbl_val1 = LD32(entry_addr + 4);
    u32 callback_addr = LD32(ai_vars + oAIAttackVars_PanelChooseCallback);

    PanelChooseResult panel = invoke_panel_callback_sub_80F872C(callback_addr,
                                                    A_byte_80F8784,
                                                    tbl_val0,
                                                    tbl_val1);

    /* Store chosen panel coordinates into the object. */
    ST8(object + oBattleObject_FuturePanelX, panel.r0);
    ST8(object + oBattleObject_FuturePanelY, panel.r1);

    call_object_reservePanel_sub_80F872C(panel.r0, panel.r1, object);

    call_object_setFlag1_result_sub_80F872C flag_res =
        call_object_setFlag1_sub_80F872C(OBJECT_FLAGS_CANNOT_SLIDE, object);
    /* object_setFlag1 outputs r1 */
    u32 r1_out = flag_res.r1;

    /* Begin the slide animation. */
    ST8(object + oBattleObject_CurAnim, 4);
    ST16(ai_vars + oAIAttackVars_StepTimer, 3);

    return r1_out;
}

/* ---- thin adapter ---- */

/* battle_aiAttackStep_80F872C(r5 = battle object, r7 = AI attack vars, lr, r1 [pass-through])
 * -> r1;  clobbers r0 r2-r4 r6 r7 lr flags; preserves r5, r8-r12 */
Next battle_aiAttackStep_80F872C(void)
{
    R1 = ai_attack_step_sub_80F872C(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWindupAnim3Hit8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_attackStepWindupAnim3Hit8;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackStepWindupAnim3Hit8 call_object_removePanelReserve_ai_attackStepWindupAnim3Hit8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackStepWindupAnim3Hit8){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepWindupAnim3Hit8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_attackStepWindupAnim3Hit8;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_attackStepWindupAnim3Hit8 call_object_updateCollisionPanels_ai_attackStepWindupAnim3Hit8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_attackStepWindupAnim3Hit8){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_attackStepWindupAnim3Hit8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackStepWindupAnim3Hit8;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackStepWindupAnim3Hit8 call_object_setFlag1_ai_attackStepWindupAnim3Hit8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackStepWindupAnim3Hit8){ R1, R2 };
}

/* AI attack step "windup -> anim 3 -> 8-frame hit".
 *
 * r5 = battle object, r7 = this attack's variable block.
 *
 * First entry (AttackElement == 0): switch the attack element to 4, play
 * animation 3, commit the planned future panel as the current panel, refresh
 * the panel reservation / coordinates / collision, clear the 0x40 flag, set
 * the "currently moving" flag and reload the step timer with 3.
 *
 * Later entries (AttackElement != 0): count the step timer down; while it is
 * still positive nothing else happens.  When it reaches zero (or wraps from
 * 0), store hit element 8 to end the wind-up.
 *
 * r1 on exit: on the first-entry path it is whatever object_setFlag1 left in
 * r1 (the last wrapper call leaves it there); on the countdown path the
 * original never touches r1.  The nz/c/v flags are clobbered freely. */
static void ai_attackStepWindupAnim3Hit8_run(u32 object, u32 vars) {
    u32 element = LD8(vars + oAIAttackVars_AttackElement);

    if (element != 0) {
        /* Winding up: tick the step timer, start the hit when it expires. */
        u32 timer = LD16(vars + oAIAttackVars_StepTimer);

        timer -= 1;
        ST16(vars + oAIAttackVars_StepTimer, timer);

        if ((s32)timer > 0)
            return;

        ST16(vars + oAIAttackVars_HitElement, 8);
        return;
    }

    /* First step of the attack: begin the wind-up animation and move onto
     * the panel that was planned for this attack. */
    ST8(vars + oAIAttackVars_AttackElement, 4);
    ST8(object + oBattleObject_CurAnim, 3);

    u32 futureX = LD8(object + oBattleObject_FuturePanelX);
    u32 futureY = LD8(object + oBattleObject_FuturePanelY);
    ST8(object + oBattleObject_PanelX, futureX);
    ST8(object + oBattleObject_PanelY, futureY);

    call_object_removePanelReserve_ai_attackStepWindupAnim3Hit8(futureX, futureY, object);
    call_object_setCoordinatesFromPanels_ai_attackStepWindupAnim3Hit8(object);
    call_object_updateCollisionPanels_ai_attackStepWindupAnim3Hit8(object);

    call_object_clearFlag_ai_attackStepWindupAnim3Hit8(0x40, object);
    call_object_setFlag1_ai_attackStepWindupAnim3Hit8(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    ST16(vars + oAIAttackVars_StepTimer, 3);
}

/* ai_attackStepWindupAnim3Hit8(r5 = battle object, r7 = attack vars) -> r1 */
Next ai_attackStepWindupAnim3Hit8(void) {
    ai_attackStepWindupAnim3Hit8_run(R5, R7);
    /* r1 needs no write here: on the wind-up path the object_setFlag1 wrapper
     * already left its r1 result in place, and on the countdown path the
     * original leaves r1 as it came in. */
    RETURN_TO_CALLER();
}

/* ── ai_tickAttackWindup_80F87DA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80F87DA;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80F87DA call_object_exitAttackState_sub_80F87DA(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80F87DA){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack tick (ai_tickAttackWindup_80F87DA).
 *
 * r7 points at the AI's attack variables, r5 at the battle object, r6 is
 * passed through to the state-exit helper. When AttackElement is still
 * unset (zero) this is the first tick of the attack: lock in element 4,
 * switch the object to animation 0 and start the step timer from the
 * attack duration. Otherwise count the step timer down; once it expires
 * (or was already 0), hand control back via object_exitAttackState.
 *
 * r1 is untouched on the early paths (it is only set as a side effect of
 * the exit routine), so it is passed in and returned unchanged there. */
static u32 ai_attack_tick_sub_80F87DA(u32 r1, u32 object, u32 passthrough, u32 attack) {
    if (LD8(attack + oAIAttackVars_AttackElement) == 0) {
        /* First tick: choose the attack element and initialise the timer. */
        ST8(attack + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 0);
        ST16(attack + oAIAttackVars_StepTimer,
             LD16(attack + oAIAttackVars_AttackDuration));
        return r1;
    }

    /* Later ticks: decrement the step timer, staying in this state while
     * it is still positive (the "gt" test is signed, so 0 wraps past it). */
    u32 timer = LD16(attack + oAIAttackVars_StepTimer) - 1;
    ST16(attack + oAIAttackVars_StepTimer, timer);
    if ((s32)timer > 0)
        return r1;

    /* Timer expired: leave the attack state; r1 comes from the callee. */
    call_object_exitAttackState_result_sub_80F87DA exit =
        call_object_exitAttackState_sub_80F87DA(object, passthrough, attack);
    return exit.r1;
}

/* ai_tickAttackWindup_80F87DA(r5 = object, r6 = passthrough, r7 = AI attack vars) -> r1 */
Next ai_tickAttackWindup_80F87DA(void) {
    R1 = ai_attack_tick_sub_80F87DA(R1, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_setHitElementIfScratchClear ── */
/* If the word the attack's scratch pointer refers to is zero, set the
 * attack's hit element to 0x18; otherwise leave it alone. */
static void set_hit_element_if_scratch_clear(u32 attack_vars) {
    u32 scratch_ptr = LD32(attack_vars + oAIAttackVars_ScratchVar);

    if (LD32(scratch_ptr) == 0)
        ST16(attack_vars + oAIAttackVars_HitElement, 0x18);
}

/* ai_setHitElementIfScratchClear(r7 = AI attack vars) */
Next ai_setHitElementIfScratchClear(void) {
    set_hit_element_if_scratch_clear(R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_80F8996 ── */
/* AI attack-state dispatcher.
 *
 * The battle AI keeps its current attack state in a per-object variable block;
 * the byte at oAIAttackVars_HitElement selects one of six attack step handlers
 * from a jump table. This routine is a pure trampoline: it reads the selector,
 * loads the handler address, and tail-calls it with r0 = selector (and r1 =
 * the handler address, as the original leaves them). Everything callers see
 * afterwards — r1, r5, r8-r12 — is whatever the chosen handler leaves behind,
 * which the guest call below produces directly. */

/* Jump table indexed by the HitElement byte (one handler per element/state). */
#define AI_ATTACK_HANDLER_TABLE A_off_80F89A8

/* Call the selected attack step handler through its address.
 * Sets r0 = element and r1 = handler exactly as the original's `mov lr, pc;
 * bx r1` sequence does; the handler's register results (r1, r5, r8-r12) stay
 * in the guest register file for the caller. Returns the handler's r0. */
static u32 call_ai_attack_handler_sub_80F8996(u32 handler, u32 element) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Look up the handler for the current attack element and run it. */
static void dispatch_ai_attack_step(u32 attackVars) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(AI_ATTACK_HANDLER_TABLE + element);
    call_ai_attack_handler_sub_80F8996(handler, element);
}

/* ai_dispatchAttackStep_80F8996(r5 r6 r7 r10 lr; r7 = attack variable block) */
Next ai_dispatchAttackStep_80F8996(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    dispatch_ai_attack_step(R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackPanelMove_80F89C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_sub_80F89C0;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80F89C0 call_object_canMove_sub_80F89C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80F89C0){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80F89C0;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80F89C0 call_object_reservePanel_sub_80F89C0(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80F89C0){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80F89C0;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80F89C0 call_object_setFlag1_sub_80F89C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80F89C0){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80F89C0;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80F89C0 call_object_exitAttackState_sub_80F89C0(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80F89C0){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: panel-choose callback is invoked through a code address (bx rN);
 * R1-R3 hold its arguments, R0 returns panel X, R1 returns panel Y. */
static u32 invoke_panel_callback_sub_80F89C0(u32 callback_addr, u32 r1_val, u32 r2_val, u32 r3_val, u32 *out_panel_y) {
    R1 = r1_val;
    R2 = r2_val;
    R3 = r3_val;
    GUEST_CALL_ADDR(callback_addr);
    *out_panel_y = R1;
    return R0;
}

/* AI attack: choose a target panel via the per-alliance callback and initiate the move,
 * or exit the attack state if the object cannot move / no valid panel was returned. */
static void ai_attack_panel_move(u32 object, u32 r6, u32 ai_vars) {
    if (!call_object_canMove_sub_80F89C0(object).z) {
        /* Index into the panel-data table by alliance (8 bytes per entry) */
        u32 alliance = LD8(object + oBattleObject_Alliance);
        u32 table_entry = (alliance << 3) + A_byte_80F8A0C;
        u32 param1 = LD32(table_entry);
        u32 param2 = LD32(table_entry + 4);
        u32 callback = LD32(ai_vars + oAIAttackVars_PanelChooseCallback);

        u32 panel_y;
        u32 panel_x = invoke_panel_callback_sub_80F89C0(callback, A_byte_80F8A0C, param1, param2, &panel_y);

        if (panel_x != 0) {
            ST8(object + oBattleObject_FuturePanelX, panel_x);
            ST8(object + oBattleObject_FuturePanelY, panel_y);
            call_object_reservePanel_sub_80F89C0(panel_x, panel_y, object);
            call_object_setFlag1_sub_80F89C0(OBJECT_FLAGS_CANNOT_SLIDE, object);

            ST8(object + oBattleObject_CurAnim, 4);
            ST16(ai_vars + oAIAttackVars_StepTimer, 3);
            ST8(ai_vars + oAIAttackVars_HasMoved, 1);
            ST16(ai_vars + oAIAttackVars_HitElement, 4);
            return;
        }
    }

    /* Cannot move or no valid panel chosen: reset and exit */
    ST8(ai_vars + oAIAttackVars_HasMoved, 0);
    call_object_exitAttackState_sub_80F89C0(object, r6, ai_vars);
}

/* battle_aiAttackPanelMove_80F89C0(r5=object, r6=?, r7=AI-attack-vars) -> r1 from callee */
Next battle_aiAttackPanelMove_80F89C0(void) {
    ai_attack_panel_move(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepLand ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_attackStepLand;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackStepLand call_object_removePanelReserve_ai_attackStepLand(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackStepLand){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepLand(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_attackStepLand;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_attackStepLand call_object_updateCollisionPanels_ai_attackStepLand(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_attackStepLand){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack-step landing handler (0x080F8A1C).
 *
 * Runs once per frame while an NPC is stepping toward the panel it plans to
 * attack from.  Counts the step timer down; while it is still positive there
 * is nothing else to do (r1 passes through untouched).  When it expires the
 * object arrives: switch to the landing animation, move onto the planned
 * panel, refresh the panel reservation and collision data, then restart the
 * step timer and set the hit element for the landing hit.
 *
 * object: the stepping battle object (r5)
 * vars:   the object's AI attack variable block (r7)
 * r1_in:  incoming r1, returned unchanged while the timer is still running
 * returns: outgoing r1 (object_updateCollisionPanels' result once landed)
 */
static u32 attack_step_land(u32 object, u32 vars, u32 r1_in) {
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);

    if ((s32)timer > 0)                  /* still stepping: GT on timer - 1 */
        return r1_in;

    ST8(object + oBattleObject_CurAnim, 3);   /* landing animation */

    /* Arrive on the panel the AI planned to attack from. */
    u32 nextX = LD8(object + oBattleObject_FuturePanelX);
    u32 nextY = LD8(object + oBattleObject_FuturePanelY);
    ST8(object + oBattleObject_PanelX, nextX);
    ST8(object + oBattleObject_PanelY, nextY);

    call_object_removePanelReserve_ai_attackStepLand(nextX, nextY, object);
    call_object_setCoordinatesFromPanels_ai_attackStepLand(object);
    call_object_updateCollisionPanels_result_ai_attackStepLand collision =
        call_object_updateCollisionPanels_ai_attackStepLand(object);

    ST16(vars + oAIAttackVars_StepTimer, 3);   /* restart the step timer */
    ST16(vars + oAIAttackVars_HitElement, 8);  /* element of the landing hit */
    return collision.r1;
}

/* ai_attackStepLand(r5 = object, r7 = AI attack vars) -> r1 */
Next ai_attackStepLand(void) {
    R1 = attack_step_land(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_attackTimerStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackTimerStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackTimerStep call_object_setFlag1_ai_attackTimerStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackTimerStep){ R1, R2 };
}

/* Advance the AI's attack-step timer by one tick.
 *
 * r7 points to the AI attack vars, r5 to the owning battle object. When the
 * decremented timer is still positive the tick is done. When it runs out
 * (0 or underflowed), the attack sequence finishes: the 0x40 attack flag is
 * cleared, the "currently moving" flag is set on the object, and the hit
 * element is reset to 0xC.
 *
 * Returns r1 as the original leaves it: unchanged on the early path, and on
 * the reset path whatever object_setFlag1 left behind. */
static u32 ai_attack_timer_step(u32 object, u32 vars, u32 r1) {
    u32 timer = LD16(vars + oAIAttackVars_StepTimer);

    timer -= 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);

    if ((s32)timer > 0)
        return r1;

    /* Attack step finished: reset the attack state. */
    call_object_clearFlag_ai_attackTimerStep(0x40, object);
    call_object_setFlag1_result_ai_attackTimerStep flags =
        call_object_setFlag1_ai_attackTimerStep(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    ST16(vars + oAIAttackVars_HitElement, 0xC);

    return flags.r1;
}

/* ai_attackTimerStep(r5 = object, r7 = AI attack vars) -> r1 */
Next ai_attackTimerStep(void) {
    R1 = ai_attack_timer_step(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── battle_aiChargeAttackTick_80F8A66 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_sub_80F8EAA_result;
/* register form: generated wrapper: battle_highlightFrontPanel has no typed C interface yet */
static inline call_sub_80F8EAA_result call_sub_80F8EAA(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_highlightFrontPanel);
    return (call_sub_80F8EAA_result){ R1 };
}

/* AI attack charge handler (r5 = battle object, r7 = AI attack vars).
 *
 * While the attack element is unset, this starts the charge-up: picks the
 * attack element, plays the charge animation, and arms the step timer.
 * Once charging, it counts charge cycles (calling battle_highlightFrontPanel on three of
 * every four cycles) and counts down the step timer; when it runs out the
 * hit element is set and the attack fires. */
static u32 ai_attack_charge(u32 object, u32 vars, u32 r1) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* First tick of the attack: set element, animation and timers. */
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 0xF);
        ST16(vars + oAIAttackVars_StepTimer, 0x18);
        ST16(vars + oAIAttackVars_ChargeCycles, 0);
        return r1;
    }

    /* Count this charge cycle; every fourth cycle (bit 2 set) skips the call. */
    u32 cycles = LD16(vars + oAIAttackVars_ChargeCycles) + 1;
    ST16(vars + oAIAttackVars_ChargeCycles, cycles);
    if ((cycles & 4) == 0)
        r1 = call_sub_80F8EAA(object).r1;

    /* Step the charge timer; when it expires, mark the hit element. */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer <= 0)
        ST16(vars + oAIAttackVars_HitElement, 0x10);

    return r1;
}

/* battle_aiChargeAttackTick_80F8A66(r5 = battle object, r7 = AI attack vars) -> r1
 * r1 comes from battle_highlightFrontPanel when it runs, and is left as on entry otherwise. */
Next battle_aiChargeAttackTick_80F8A66(void) {
    R1 = ai_attack_charge(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackNextStep_80F8A9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_setCounterTime_result_sub_80F8A9C;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_80F8A9C call_object_setCounterTime_sub_80F8A9C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_80F8A9C){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80F8A9C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80F8A9C call_PlaySoundEffect_sub_80F8A9C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80F8A9C){ R1, R2, R3, R5, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80F8A9C;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80F8A9C call_object_getFrontDirection_sub_80F8A9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80F8A9C){ R0 };
}

typedef struct { u32 r2, r3, r4, r5, r6; bool c, v; } call_object_spawnCollisionRegion_result_sub_80F8A9C;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_sub_80F8A9C call_object_spawnCollisionRegion_sub_80F8A9C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_sub_80F8A9C){ R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_sub_80F8A9C;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_sub_80F8A9C call_object_getFlip_sub_80F8A9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_sub_80F8A9C){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_sub_80F8A9C;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_sub_80F8A9C call_object_getCoordinatesForPanels_sub_80F8A9C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_sub_80F8A9C){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_spawn_t1_0x0_EffectObject_result_sub_80F8A9C;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_80F8A9C call_spawn_t1_0x0_EffectObject_sub_80F8A9C(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_80F8A9C){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack step: drives one frame of a scripted battle attack.
 * First frame sets up the attack; subsequent frames count down; at the
 * impact tick (timer == 0x14) a damage collision region and a hit spark
 * effect object are spawned. */

/* Collision region type for panel-targeted attacks */
#define COLLISION_TYPE_PANEL   0x700FF11
/* Collision region category argument (passed as r7 to spawn) */
#define COLLISION_CATEGORY     3
/* Flags word for the hit-spawn effect object (0x10 << 16) */
#define HIT_EFFECT_FLAGS       0x100000
/* Animation id set on the battle object at attack start */
#define HIT_ANIM_ID            0x10
/* Counter-time value passed to object_setCounterTime */
#define COUNTER_TIME_VALUE     0xC
/* Sound-effect id: 0xb + 0xff == 0x10a */
#define HIT_SOUND_EFFECT       0x10A
/* Step timer loaded at first-frame init */
#define INITIAL_STEP_TIMER     0x1E
/* Timer value at which the impact collision + spark are spawned */
#define IMPACT_TICK            0x14
/* Default attack element chosen when uninitialized */
#define DEFAULT_ELEMENT        4
/* Hit element stored when the countdown expires without impact */
#define HIT_ELEMENT_VALUE      0x14
/* Sprite attribute base added to (flip << 8) */
#define FLIP_ATTR_BASE         0x33

typedef struct {
    u32 r1;
    u32 r5;
    u32 r10;
} Sub80F8A9CResult;

static Sub80F8A9CResult ai_attack_step_sub_80F8A9C(u32 r1_in, u32 battleObj, u32 aiVars, u32 r10_in) {
    Sub80F8A9CResult result = { r1_in, battleObj, r10_in };

    if (LD8(aiVars + oAIAttackVars_AttackElement) == 0) {
        /* First frame: pick default element, set hit animation, start timer */
        ST8(aiVars + oAIAttackVars_AttackElement, DEFAULT_ELEMENT);
        ST8(battleObj + oBattleObject_CurAnim, HIT_ANIM_ID);

        call_object_setCounterTime_result_sub_80F8A9C ctr =
            call_object_setCounterTime_sub_80F8A9C(COUNTER_TIME_VALUE, battleObj);
        call_PlaySoundEffect_result_sub_80F8A9C snd =
            call_PlaySoundEffect_sub_80F8A9C(HIT_SOUND_EFFECT, ctr.r2);
        result.r1  = snd.r1;
        result.r5  = snd.r5;
        result.r10 = snd.r10;

        ST16(aiVars + oAIAttackVars_StepTimer, INITIAL_STEP_TIMER);
        return result;
    }

    /* Countdown: decrement the step timer by one frame */
    s32 timer = (s32)LD16(aiVars + oAIAttackVars_StepTimer) - 1;
    ST16(aiVars + oAIAttackVars_StepTimer, timer);

    if (timer != IMPACT_TICK) {
        if (timer > 0)
            return result;               /* still counting down */
        /* Timer expired without reaching impact: record hit element */
        ST16(aiVars + oAIAttackVars_HitElement, HIT_ELEMENT_VALUE);
        return result;
    }

    /* Impact tick: spawn damage collision region and hit spark.
     * register form: original push {r4,r6} at entry and inner push {r7} /
     * pop {r7} protect these across calls whose wrappers set them as
     * argument registers (spawnCollisionRegion uses r4,r6,r7; effectObject
     * uses r4). Typed C has no way to avoid the wrapper register writes. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    /* Build collision region arguments from object and attack state */
    u32 dir      = call_object_getFrontDirection_sub_80F8A9C(battleObj).r0;
    u32 panelX   = dir + LD8(battleObj + oBattleObject_PanelX);
    u32 panelY   = LD8(battleObj + oBattleObject_PanelY);
    u32 initFlag = LD8(aiVars + oAIAttackVars_InitFlag);
    u32 damage   = LD32(aiVars + oAIAttackVars_Damage);

    call_object_spawnCollisionRegion_sub_80F8A9C(panelX, panelY, initFlag, 0,
                                     COLLISION_TYPE_PANEL, battleObj,
                                     damage, COLLISION_CATEGORY);

    /* register form: pop {r7} -- restore before subsequent getFlip */
    R7 = saved_r7;

    /* Sprite attribute for the hit spark: (flip << 8) + 0x33 */
    u32 flip     = call_object_getFlip_sub_80F8A9C(battleObj).r0;
    u32 flipAttr = (flip << 8) + FLIP_ATTR_BASE;

    /* World position of the impact panel for the effect object */
    u32 dir2     = call_object_getFrontDirection_sub_80F8A9C(battleObj).r0;
    u32 panelX2  = dir2 + LD8(battleObj + oBattleObject_PanelX);
    u32 panelY2  = LD8(battleObj + oBattleObject_PanelY);
    call_object_getCoordinatesForPanels_result_sub_80F8A9C coords =
        call_object_getCoordinatesForPanels_sub_80F8A9C(panelX2, panelY2);

    call_spawn_t1_0x0_EffectObject_result_sub_80F8A9C eff =
        call_spawn_t1_0x0_EffectObject_sub_80F8A9C(coords.r0, coords.r1,
                                       HIT_EFFECT_FLAGS, flipAttr);
    result.r1  = eff.r1;
    result.r5  = eff.r5;
    result.r10 = r10_in;

    /* register form: pop {r4,r6} at function exit restores caller values
     * that the wrapper argument writes clobbered */
    R4 = saved_r4;
    R6 = saved_r6;

    return result;
}

/* ai_attackNextStep_80F8A9C(r5 = battle object, r7 = AI attack vars, r10) -> r1, r5, r10 */
Next ai_attackNextStep_80F8A9C(void) {
    Sub80F8A9CResult result = ai_attack_step_sub_80F8A9C(R1, R5, R7, R10);
    R1  = result.r1;
    R5  = result.r5;
    R10 = result.r10;
    RETURN_TO_CALLER();
}

/* ── ai_updateAttackHoldState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_updateAttackHoldState;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_updateAttackHoldState call_object_exitAttackState_ai_updateAttackHoldState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_updateAttackHoldState){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance one frame of an AI attack hold.
 *
 * r7 points at the AI attack variables, r5 at the owning battle object, and
 * r6 is an opaque parameter passed through to object_exitAttackState.
 *
 * If no attack is in progress (AttackElement == 0), start one: mark the attack
 * as active, switch the object to its attack animation, and load the hold
 * timer with the attack's duration. Otherwise count the hold timer down; when
 * it reaches zero, hand the object back to object_exitAttackState.
 *
 * Returns the value the caller should see in r1: on the paths that return
 * early the original never touches r1, so it passes through unchanged; on the
 * path that calls object_exitAttackState, r1 is whatever that call left. */
static u32 ai_update_attack_hold_state(u32 r1, u32 obj, u32 r6, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* Begin the attack hold: state 4, attack animation, timer = duration. */
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(obj + oBattleObject_CurAnim, 7);
        ST16(vars + oAIAttackVars_StepTimer,
             LD16(vars + oAIAttackVars_AttackDuration));
        return r1;
    }

    /* Hold in progress: tick the timer down (16-bit counter, 32-bit compare). */
    u32 timer = (u32)LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer > 0)
        return r1;                        /* still holding */

    /* Timer expired: leave the attack state and propagate its r1. */
    return call_object_exitAttackState_ai_updateAttackHoldState(obj, r6, vars).r1;
}

/* ai_updateAttackHoldState(r5 = battle object, r6 = pass-through,
 *                          r7 = AI attack vars) -> r1 */
Next ai_updateAttackHoldState(void) {
    R1 = ai_update_attack_hold_state(R1, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_getRandomFilteredPanel_80F8CF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_getPanelsIgnoreColumnFiltered_result_sub_80F8CF8;
/* register form: generated wrapper: object_getPanelsIgnoreColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsIgnoreColumnFiltered_result_sub_80F8CF8 call_object_getPanelsIgnoreColumnFiltered_sub_80F8CF8(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsIgnoreColumnFiltered);
    return (call_object_getPanelsIgnoreColumnFiltered_result_sub_80F8CF8){ R0, R4, R5 };
}

typedef struct { u32 r0, r2, r3, r4, r7; } call_object_getPanelsExceptCurrentFiltered_result;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result call_object_getPanelsExceptCurrentFiltered(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result){ R0, R2, R3, R4, R7 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_sub_80F8CF8;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80F8CF8 call_GetPositiveSignedRNG_sub_80F8CF8(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80F8CF8){ R0, R2, R3 };
}

/* register form: SWI 6 (divide) puts quotient in R0 and remainder in R1; swi_call only returns R0. */
static u32 divide_get_remainder(u32 dividend, u32 divisor) {
    R0 = dividend;
    R1 = divisor;
    swi_call(6);
    return R1;
}

/* Pick a random panel from a column-filtered list; fall back to except-current list;
 * if both are empty, read row/column bytes directly from the battle-state object.
 * Outputs: *out_r0 = panel index (bits 0-2), *out_r1 = row nibble (bits 4-7). */
static void sub_80F8CF8_body(u32 col_filter, u32 row_filter, u32 battle_state,
                             u32 *out_r0, u32 *out_r1) {
    /* register form: 0x20-byte panel buffer whose guest address is passed to callees */
    SP -= 0x20;
    ST32(SP, col_filter);
    ST32(SP + 4, row_filter);
    u32 buf = SP + 8;

    u32 mode_byte = LD8(battle_state + 0x13);

    /* Try column-filtered panel list first. */
    u32 count = call_object_getPanelsIgnoreColumnFiltered_sub_80F8CF8(mode_byte, col_filter, row_filter, buf).r0;

    if (count == 0) {
        /* Fall back to the "except current" filtered list. */
        count = call_object_getPanelsExceptCurrentFiltered(col_filter, row_filter, battle_state, buf).r0;
    }

    if (count == 0) {
        /* No filtered panels available – read row/column directly from battle state. */
        *out_r0 = LD8(battle_state + 0x12);
        *out_r1 = LD8(battle_state + 0x13);
    } else {
        /* Choose a random panel from the buffer via unsigned remainder. */
        u32 rng = call_GetPositiveSignedRNG_sub_80F8CF8().r0;
        u32 idx = divide_get_remainder(rng, count);
        u32 panel = LD8(buf + idx);
        *out_r0 = panel & 0x7;     /* bits 0-2: panel index within column */
        *out_r1 = panel >> 4;      /* bits 4-7: row / type nibble */
    }

    SP += 0x20;
}

/* battle_getRandomFilteredPanel_80F8CF8(r2 = col_filter, r3 = row_filter, r5 = battle_state) -> r0, r1 */
Next battle_getRandomFilteredPanel_80F8CF8(void) {
    u32 saved_r7 = R7;
    u32 out_r0, out_r1;
    sub_80F8CF8_body(R2, R3, R5, &out_r0, &out_r1);
    R0 = out_r0;
    R1 = out_r1;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelInFrontColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_pickRandomPanelInFrontColumn;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_pickRandomPanelInFrontColumn call_object_getFrontDirection_battle_pickRandomPanelInFrontColumn(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_pickRandomPanelInFrontColumn){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_object_getPanelsInColumnFiltered_result_battle_pickRandomPanelInFrontColumn;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_battle_pickRandomPanelInFrontColumn call_object_getPanelsInColumnFiltered_battle_pickRandomPanelInFrontColumn(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_battle_pickRandomPanelInFrontColumn){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_battle_pickRandomPanelInFrontColumn;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_pickRandomPanelInFrontColumn call_GetPositiveSignedRNG_battle_pickRandomPanelInFrontColumn(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_pickRandomPanelInFrontColumn){ R0, R2, R3 };
}

enum {
    FIRST_COLUMN = 1,
    LAST_COLUMN = 6,
    PICK_FRAME_SIZE = 0x28,  /* the original's saved registers plus locals */
    PICK_PANEL_LIST = 0x0C,  /* offset of the panel list within that frame */
    SWI_DIV = 6
};

typedef struct {
    u32 x;
    u32 y;
} PickedPanel;

/* BIOS Div: returns the remainder of numerator / denominator. */
static u32 bios_div_remainder_battle_pickRandomPanelInFrontColumn(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc SWI_DIV) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(SWI_DIV);
    return R1;
}

/* Starting at the far end of the field and stepping against the object's front
 * direction, find the first column with panels that pass the filters, and pick
 * one of them at random.
 * Returns x = 0 if no column has a match; y is then whatever the last column
 * search left in r1. */
/* register form: the panel list is a stack buffer whose guest address is passed
 * to the callee in r7, which must then be restored */
static PickedPanel pick_random_panel_in_front_column(u32 object, u32 filter_required,
                                                     u32 filter_forbidden) {
    u32 saved_r7 = R7;
    PickedPanel picked;

    SP -= PICK_FRAME_SIZE;
    u32 panel_list = SP + PICK_PANEL_LIST;

    s32 column_step = -(s32)call_object_getFrontDirection_battle_pickRandomPanelInFrontColumn(object).r0;
    s32 column = LD8(object + oBattleObject_Alliance) != 0 ? FIRST_COLUMN : LAST_COLUMN;

    u32 panel_count;
    do {
        call_object_getPanelsInColumnFiltered_result_battle_pickRandomPanelInFrontColumn search =
            call_object_getPanelsInColumnFiltered_battle_pickRandomPanelInFrontColumn(column, filter_required,
                                                  filter_forbidden, panel_list);
        panel_count = search.r0;
        picked.y = search.r1;
        column += column_step;
    } while (panel_count == 0 && column >= FIRST_COLUMN && column <= LAST_COLUMN);

    if (panel_count != 0) {
        u32 index = bios_div_remainder_battle_pickRandomPanelInFrontColumn(call_GetPositiveSignedRNG_battle_pickRandomPanelInFrontColumn().r0, panel_count);
        u32 panel = LD8(panel_list + index);  /* packed as (y << 4) | x */
        picked.x = panel & 7;
        picked.y = panel >> 4;
    } else {
        picked.x = 0;
    }

    SP += PICK_FRAME_SIZE;
    R7 = saved_r7;
    return picked;
}

/* battle_pickRandomPanelInFrontColumn(r2, r3 = panel filters, r5 = object)
 * -> r0 = panel X (0 if none), r1 = panel Y */
Next battle_pickRandomPanelInFrontColumn(void) {
    PickedPanel picked = pick_random_panel_in_front_column(R5, R2, R3);
    R0 = picked.x;
    R1 = picked.y;
    RETURN_TO_CALLER();
}

/* ── battle_highlightFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_highlightFrontPanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_highlightFrontPanel call_object_getFrontDirection_battle_highlightFrontPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_highlightFrontPanel){ R0 };
}

typedef struct { u32 r1, r2, r3, r4; } call_object_highlightPanelRegion_result_battle_highlightFrontPanel;
/* register form: generated wrapper: object_highlightPanelRegion has no typed C interface yet */
static inline call_object_highlightPanelRegion_result_battle_highlightFrontPanel call_object_highlightPanelRegion_battle_highlightFrontPanel(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelRegion);
    return (call_object_highlightPanelRegion_result_battle_highlightFrontPanel){ R1, R2, R3, R4 };
}

/* battle_highlightFrontPanel: highlight the region in front of a battle object.
 * The object's front panel is its panel position shifted by its facing direction.
 * The highlight call leaves r1 and r3 as its results; the adapter returns them unchanged.
 * Arguments: object (guest address of the battle object) */
static void battle_highlightFrontPanel_body(u32 object) {
    u32 frontOffset = call_object_getFrontDirection_battle_highlightFrontPanel(object).r0;
    u32 panelX = LD8(object + oBattleObject_PanelX);
    u32 panelY = LD8(object + oBattleObject_PanelY);
    u32 flipFlags = LD16(object + oBattleObject_AllianceAndDirectionFlip);

    call_object_highlightPanelRegion_battle_highlightFrontPanel(frontOffset + panelX, panelY, 0x11, flipFlags);
}

/* battle_highlightFrontPanel: r5 = battle object -> (r1, r3) left by object_highlightPanelRegion */
Next battle_highlightFrontPanel(void) {
    battle_highlightFrontPanel_body(R5);
    RETURN_TO_CALLER();
}

/* ── ai_tenguRollAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_tenguRollAttackDuration;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_tenguRollAttackDuration call_sub_800FE28_ai_tenguRollAttackDuration(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_tenguRollAttackDuration){ R0, R2 };
}

/* Look up the duration of TenguMan's Tengu Roll attack for this battle object.
 * sub_800FE28 does the lookup, using the table list at off_80F9128. */
static u32 tengu_roll_attack_duration(u32 obj) {
    return call_sub_800FE28_ai_tenguRollAttackDuration(A_off_80F9128, obj).r0;
}

/* ai_tenguRollAttackDuration(r5 = battle object) -> r0 */
Next ai_tenguRollAttackDuration(void) {
    R0 = tengu_roll_attack_duration(R5);
    RETURN_TO_CALLER();
}

/* ── ai_tenguRollAttackBoost ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_tenguRollAttackBoost;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_tenguRollAttackBoost call_sub_800FE28_ai_tenguRollAttackBoost(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_tenguRollAttackBoost){ R0, R2 };
}

/* Tengu Roll attack boost: let sub_800FE28 work out the boost for this attacker
 * from Tengu Roll's 4-byte table (0x1E, 0x1A, 0x16, 0x12). */
static u32 tengu_roll_attack_boost(u32 battle_object) {
    return call_sub_800FE28_ai_tenguRollAttackBoost(A_dword_80F913C, battle_object).r0;
}

/* ai_tenguRollAttackBoost(r5 = battle object) -> r0 */
Next ai_tenguRollAttackBoost(void) {
    R0 = tengu_roll_attack_boost(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getPanelAttackTurnBoost ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_sub_800FE28_result_ai_getPanelAttackTurnBoost;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_getPanelAttackTurnBoost call_sub_800FE28_ai_getPanelAttackTurnBoost(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_getPanelAttackTurnBoost){ R0 };
}

/* Panel attack turn boost for the battle object at `obj`: sub_800FE28 picks the
 * value using this attack's 4-byte boost table (bytes 0x18, 0x14, 0x12, 0x10). */
static u32 get_panel_attack_turn_boost(u32 obj) {
    return call_sub_800FE28_ai_getPanelAttackTurnBoost(A_dword_80F9EA0, obj).r0;
}

/* ai_getPanelAttackTurnBoost(r5 = battle object) -> r0 */
Next ai_getPanelAttackTurnBoost(void) {
    R0 = get_panel_attack_turn_boost(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getAttackBoost2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_getAttackBoost2;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_getAttackBoost2 call_sub_800FE28_ai_getAttackBoost2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_getAttackBoost2){ R0, R2 };
}

/* Look up an AI attack boost for the actor, using the four-byte table
 * {20, 16, 14, 12} at dword_80FBDDC. sub_800FE28 picks the value. */
static u32 get_attack_boost2(u32 actor) {
    return call_sub_800FE28_ai_getAttackBoost2(A_dword_80FBDDC, actor).r0;
}

/* ai_getAttackBoost2(r5 = actor) -> r0 */
Next ai_getAttackBoost2(void) {
    R0 = get_attack_boost2(R5);
    RETURN_TO_CALLER();
}

/* ── ai_rollAttackTimerCycles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_rollAttackTimerCycles;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_rollAttackTimerCycles call_sub_800FE28_ai_rollAttackTimerCycles(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_rollAttackTimerCycles){ R0, R2 };
}

/* Roll the number of attack-timer cycles for this AI.
 * sub_800FE28 picks the value for `obj` from the 4-byte table at dword_80FBDF0
 * (bytes 2, 4, 4, 4). */
static u32 roll_attack_timer_cycles(u32 obj) {
    return call_sub_800FE28_ai_rollAttackTimerCycles(A_dword_80FBDF0, obj).r0;
}

/* ai_rollAttackTimerCycles(r5 = battle object) -> r0 = cycle count */
Next ai_rollAttackTimerCycles(void) {
    R0 = roll_attack_timer_cycles(R5);
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitSetHitElement ── */
/* Count down the attack's step timer; when it runs out, set the attack's hit element.
 * The timer is stored as 16 bits, but the expiry test uses the signed result of the
 * subtraction, so a timer that was already 0 also counts as expired. */
static void wait_then_set_hit_element(u32 attackVars) {
    s32 timeLeft = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;

    ST16(attackVars + oAIAttackVars_StepTimer, timeLeft);
    if (timeLeft <= 0)
        ST16(attackVars + oAIAttackVars_HitElement, 0xC);
}

/* ai_attackWaitSetHitElement(r7 = AI attack vars) */
Next ai_attackWaitSetHitElement(void) {
    wait_then_set_hit_element(R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD240 ── */
/* sub_80FD240: a bare return stub. The original pushes LR and pops it into PC,
 * so it does nothing except return to its caller. */
static void return_to_caller_only(void) {
    /* Nothing to do: the return itself is handled by RETURN_TO_CALLER(). */
}

/* sub_80FD240(lr = return address) -> (no outputs) */
Next sub_80FD240(void) {
    return_to_caller_only();
    RETURN_TO_CALLER();
}

/* ── sub_80FD27A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FD27A;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FD27A call_sub_800FE28_sub_80FD27A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FD27A){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FD27A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* sub_80FD27A: 080FD27A-080FD29C THUMB, bn6f asm31.s:154838.
 * Returns the result of sub_800FE28 for the fixed table entry, plus 0x3C
 * when the object's flag word has either bit 0xA000 set. */
#define OBJECT_FLAG_MASK 0xA000u
#define OFFSET_IF_FLAGGED 0x3Cu

static u32 pick_offset_by_flag(u32 object) {
    u32 base = call_sub_800FE28_sub_80FD27A(A_dword_80FD298, object).r0;
    u32 flags = call_object_getFlag_sub_80FD27A(object);
    if ((flags & OBJECT_FLAG_MASK) != 0)
        base += OFFSET_IF_FLAGGED;
    return base;
}

/* sub_80FD27A(r5 = object) -> r0 */
Next sub_80FD27A(void) {
    R0 = pick_offset_by_flag(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD29C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FD29C;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FD29C call_sub_800FE28_sub_80FD29C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FD29C){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FD29C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* Mask on object_getFlag's result that selects the alternate offset. */
#define OBJECT_FLAG_MASK_A000  0xA000u
/* Added to the base value when the mask bits are set. */
#define ALT_OFFSET_STEP        0x3Cu

/* Returns the base value from sub_800FE28 for this object, plus
 * ALT_OFFSET_STEP when the object's flags have any bit of OBJECT_FLAG_MASK_A000 set. */
static u32 select_offset_by_flag(u32 object) {
    u32 offset = call_sub_800FE28_sub_80FD29C(A_dword_80FD2BC, object).r0;
    u32 flags = call_object_getFlag_sub_80FD29C(object);

    if ((flags & OBJECT_FLAG_MASK_A000) != 0)
        offset += ALT_OFFSET_STEP;
    return offset;
}

/* sub_80FD29C: r5 (object) -> r0 */
Next sub_80FD29C(void) {
    R0 = select_offset_by_flag(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD2C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FD2C0;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FD2C0 call_sub_800FE28_sub_80FD2C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FD2C0){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FD2C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* Calls sub_800FE28 on the constant at dword_80FD2E0 and keeps its result.
 * If object_getFlag reports any of the 0xA000 bits for this object, adds 0x3C. */
static u32 compute_flagged_offset(u32 object) {
    u32 base = call_sub_800FE28_sub_80FD2C0(A_dword_80FD2E0, object).r0;
    u32 flags = call_object_getFlag_sub_80FD2C0(object);

    if (flags & 0xA000)
        base += 0x3C;
    return base;
}

/* sub_80FD2C0(r5 = object) -> r0 */
Next sub_80FD2C0(void) {
    R0 = compute_flagged_offset(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD2E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_sub_800FE28_result_sub_80FD2E4;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FD2E4 call_sub_800FE28_sub_80FD2E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FD2E4){ R0 };
}

/* Passes the address of the constant table dword_80FD2F4 and the caller's r5
 * to sub_800FE28. Returns the callee's r0. */
static u32 run_table_80FD2F4(u32 context) {
    return call_sub_800FE28_sub_80FD2E4(A_dword_80FD2F4, context).r0;
}

/* sub_80FD2E4(r5 = context) -> r0 */
Next sub_80FD2E4(void) {
    R0 = run_table_80FD2F4(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD31C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_battle_findPlayer_result;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result call_battle_findPlayer(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result){ R0, R5 };
}

typedef struct { u32 r0; } call_object_getEnemyDirection_result;
/* register form: generated wrapper: object_getEnemyDirection has no typed C interface yet */
static inline call_object_getEnemyDirection_result call_object_getEnemyDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getEnemyDirection);
    return (call_object_getEnemyDirection_result){ R0 };
}

/* Scan the BattleState's Unk_a0 slot array for a live 0xD2-type attack object
 * on the opposing player's panel row whose horizontal offset, multiplied by
 * the enemy's facing direction, equals 1 — i.e. the attack points at the player.
 *
 * player_obj: the local player's BattleObject* (entry r5)
 * toolkit:    the Toolkit*          (entry r10)
 * Returns 1 if such a threat is found, 0 otherwise. */
static u32 detect_enemy_attack(u32 player_obj, u32 toolkit) {
    /* battle_findPlayer returns the BattleObject of the opposing alliance. */
    u32 opp_alliance = LD8(player_obj + oBattleObject_Alliance) ^ 1u;
    u32 enemy_obj = call_battle_findPlayer(opp_alliance).r0;

    u32 enemy_panel_x = LD8(enemy_obj + oBattleObject_PanelX);
    u32 enemy_panel_y = LD8(enemy_obj + oBattleObject_PanelY);

    /* Base of the 7-slot (step 4, up to 0x1C) Unk_a0 array in BattleState. */
    u32 slot_base = LD32(toolkit + oToolkit_BattleStatePtr) + oBattleState_BattleObjectList;

    for (s32 idx = 0; idx <= 0x1C; idx += 4) {
        u32 obj = LD32(slot_base + idx);
        if (obj == 0)
            continue;

        /* Must be a 0xD2-type attack (halfword at offset 0x28). */
        if (LD16(obj + 0x28) != 0xD2)
            continue;

        /* Must be on the same panel row (byte 0x13) as the opposing player. */
        if (LD8(obj + 0x13) != enemy_panel_y)
            continue;

        /* Horizontal distance: enemy_x - obj_x (unsigned wrap matches ldrb/sub). */
        u32 dx = enemy_panel_x - (u32)LD8(obj + 0x12);

        /* Facing direction sign returned for the player's BattleObject. */
        u32 dir = call_object_getEnemyDirection(player_obj).r0;

        /* dx * dir == 1 ⇒ attack points directly at the enemy's position. */
        if (dx * dir == 1)
            return 1;
    }

    return 0;
}

/* sub_80FD31C(r5 = player BattleObject*, r10 = Toolkit*) -> r0 = threat flag; r5, r6 preserved */
Next sub_80FD31C(void) {
    R0 = detect_enemy_attack(R5, R10);
    RETURN_TO_CALLER();
}

/* ── sub_80FD3CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80FD3CC;
/* register form: generated wrapper: battle_aiGetVersionedTableEntry_800FE12 has no typed C interface yet */
static inline call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80FD3CC call_battle_aiGetVersionedTableEntry_800FE12_sub_80FD3CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return (call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80FD3CC){ R0, R2 };
}

/* Table entries for attack slot `index`: two 8-byte records, one per table.
 * The low half of the damage word comes from the first table entry, the
 * high half from the second. Stores the packed damage into the battle
 * object's AI attack vars and returns that block's address (left in r3). */
static u32 store_attack_damage(u32 index, u32 battleObj) {
    u32 lowEntry = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FD3CC(
                       A_byte_80FD408 + index * 8, battleObj).r0;
    u32 highEntry = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FD3CC(
                        A_byte_80FD42C + index * 8, battleObj).r0;

    u32 damage = lowEntry | (highEntry << 16);

    /* AI attack vars live at +0xA0 inside the battle object's AI data */
    u32 attackVars = LD32(battleObj + oBattleObject_AIDataPtr) + 0xA0;
    ST32(attackVars + oAIAttackVars_Damage, damage);
    return attackVars;
}

/* sub_80FD3CC(r0 = attack index, r5 = battle object) -> r3 */
Next sub_80FD3CC(void) {
    R3 = store_attack_damage(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD4C8 ── */
/* Enemy AI attack dispatcher. The AI state block holds an attack index in
 * its oAIAttackVars_HitElement byte; that index selects an entry of the jump
 * table at off_80FD4DC and this function calls the matching attack routine.
 * Everything the caller sees afterwards (r1, r5, r8-r12) is simply whatever
 * the dispatched handler left behind; r7 survives the call, matching the
 * original's push {r7} / pop {r7} pair. */

/* Call the selected attack routine by address.
 * register form: the dispatch goes through a jump table (ldr r1,[table,off];
 * bx r1), so no generated wrapper covers it. The callee must see exactly the
 * registers the original gives it: the attack index in r0 and the raw table
 * entry (the handler's own address) still in r1 at the moment of the call. */
static u32 call_attack_handler_sub_80FD4C8(u32 attack_index, u32 table_entry) {
    R0 = attack_index;
    R1 = table_entry;
    GUEST_CALL_ADDR(table_entry);
    return R0;
}

/* Read the attack index from the AI state block and run the handler it
 * selects. All results flow through from the handler untouched. */
static void run_ai_attack(u32 state) {
    u32 attack_index = LD8(state + oAIAttackVars_HitElement);
    u32 table_entry = LD32(A_off_80FD4DC + attack_index);
    call_attack_handler_sub_80FD4C8(attack_index, table_entry);
}

/* sub_80FD4C8(r7 = AI attack state block).
 * outputs r1 r5 r8 r9 r10 r11 r12 come from the dispatched handler and are
 * already in the registers when the handler returns, so the adapter writes
 * none of them. */
Next sub_80FD4C8(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_ai_attack(R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80FD4E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_sub_80FD4E8;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80FD4E8 call_object_canMove_sub_80FD4E8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80FD4E8){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80FD4E8;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80FD4E8 call_object_reservePanel_sub_80FD4E8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80FD4E8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FD4E8;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FD4E8 call_object_setFlag1_sub_80FD4E8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FD4E8){ R1, R2 };
}

/* Indirect call through a guest code address (mov lr, pc; bx rN).
 * Returns r0 and r1 after the callee completes. */
typedef struct { u32 r0; u32 r1; } indirect_call_result;

/* register form: indirect call through guest code address (bx rN pattern) */
static indirect_call_result call_indirect(u32 a0, u32 a1, u32 a2, u32 a3, u32 target) {
    R0 = a0; R1 = a1; R2 = a2; R3 = a3;
    GUEST_CALL_ADDR(target);
    return (indirect_call_result){ R0, R1 };
}

/* Write the "cannot reach destination" cooldown values into AI attack vars. */
static void set_fail_timers(u32 ai_vars) {
    ST16(ai_vars + oAIAttackVars_AttackDuration, 0x50);
    ST16(ai_vars + oAIAttackVars_StepTimer, 1);
    ST16(ai_vars + oAIAttackVars_HitElement, 8);
}

/* Write the "slide animation + success timer" values into object and AI vars. */
static void set_success_timers(u32 object, u32 ai_vars) {
    ST8(object + oBattleObject_CurAnim, 4);
    ST16(ai_vars + oAIAttackVars_StepTimer, 3);
    ST16(ai_vars + oAIAttackVars_HitElement, 4);
}

/* One AI attack-move step for a battle object.
 * If the object can move, look up its alliance's move-descriptor (two u32's
 * per alliance at byte_80FD538), indirect-call the alliance's target-search
 * routine, and on success commit the future panel + reserve + slide flag.
 * Returns the final value of r1 (the only computed output; other output
 * registers pass through unchanged). */
static u32 do_attack_move(u32 object, u32 ai_vars) {
    call_object_canMove_result_sub_80FD4E8 can_move = call_object_canMove_sub_80FD4E8(object);
    if (can_move.z) {
        set_fail_timers(ai_vars);
        return can_move.r1;
    }

    /* Fetch the alliance's 8-byte descriptor: two u32 arguments for the indirect call. */
    u32 alliance = LD8(object + oBattleObject_Alliance);
    u32 desc = A_byte_80FD538 + (alliance << 3);
    u32 a2 = LD32(desc);
    u32 a3 = LD32(desc + 4);

    /* Call the alliance's target-search routine at [ai_vars + oAIAttackVars_PanelChooseCallback]. */
    u32 a0 = LD32(ai_vars + oAIAttackVars_TargetObjectPtr);
    u32 target = LD32(ai_vars + oAIAttackVars_PanelChooseCallback);
    indirect_call_result move = call_indirect(a0, target, a2, a3, target);

    if (move.r0 == 0) {
        set_fail_timers(ai_vars);
        return move.r1;
    }

    /* Destination found – commit the future panel, reserve it, mark cannot-slide. */
    ST8(object + oBattleObject_FuturePanelX, move.r0);
    ST8(object + oBattleObject_FuturePanelY, move.r1);
    call_object_reservePanel_sub_80FD4E8(move.r0, move.r1, object);
    call_object_setFlag1_result_sub_80FD4E8 sf = call_object_setFlag1_sub_80FD4E8(OBJECT_FLAGS_CANNOT_SLIDE, object);

    set_success_timers(object, ai_vars);
    return sf.r1;
}

/* sub_80FD4E8(r5 = battle object, r7 = AI attack vars) -> r1 */
Next sub_80FD4E8(void) {
    R1 = do_attack_move(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD548 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_80FD548;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80FD548 call_object_removePanelReserve_sub_80FD548(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80FD548){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80FD548(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_80FD548;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_80FD548 call_object_updateCollisionPanels_sub_80FD548(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_80FD548){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Counts down the attack step timer. While it is still positive, nothing happens.
 * When it runs out, the object snaps onto its reserved panel, refreshes its
 * position and collision, and the timer and hit element are reloaded.
 * r1/r3 are left by the last wrapper call on the expired path, and are
 * untouched on the early path. */
static void tick_attack_step_sub_80FD548(u32 battle_object, u32 attack_vars) {
    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)step_timer);
    if (step_timer > 0)
        return;

    /* Switch to the animation for the step and move onto the reserved panel. */
    ST8(battle_object + oBattleObject_CurAnim, 3);
    u8 future_x = LD8(battle_object + oBattleObject_FuturePanelX);
    u8 future_y = LD8(battle_object + oBattleObject_FuturePanelY);
    ST8(battle_object + oBattleObject_PanelX, future_x);
    ST8(battle_object + oBattleObject_PanelY, future_y);

    call_object_removePanelReserve_sub_80FD548(future_x, future_y, battle_object);
    call_object_setCoordinatesFromPanels_sub_80FD548(battle_object);
    call_object_updateCollisionPanels_sub_80FD548(battle_object);

    /* Reload the step timer and the hit element for the next step. */
    ST16(attack_vars + oAIAttackVars_StepTimer, 4);
    ST16(attack_vars + oAIAttackVars_HitElement, 8);
}

Next sub_80FD548(void) {
    tick_attack_step_sub_80FD548(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_80FD574(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FD574;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FD574 call_object_setFlag1_sub_80FD574(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FD574){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80FD574;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80FD574 call_object_exitAttackState_sub_80FD574(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80FD574){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80FD574: AI attack-state step, run once per frame.
 * Counts down the step timer. When it runs out, a fresh attack (element 0)
 * starts its active phase, and an active attack (element != 0) ends. */

/* Decrements StepTimer and stores it back. Returns true while time remains. */
static bool tick_step_timer(u32 attack_vars) {
    s32 timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)timer);
    return timer > 0;
}

/* object: r5 (battle object), aux: r6 (passed through to object_exitAttackState),
 * attack_vars: r7 (AI attack variables). */
static void attack_step(u32 object, u32 aux, u32 attack_vars) {
    if (LD8(attack_vars + oAIAttackVars_AttackElement) != 0) {
        /* Attack is active: when the timer runs out, leave the attack state. */
        if (!tick_step_timer(attack_vars))
            call_object_exitAttackState_sub_80FD574(object, aux, attack_vars);
        return;
    }

    /* Attack is idle: wait until the timer runs out, then start the active phase. */
    if (tick_step_timer(attack_vars))
        return;

    ST8(object + oBattleObject_CurAnim, 0);
    call_object_clearFlag_sub_80FD574(0x40, object);
    call_object_setFlag1_sub_80FD574(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    u16 duration = LD16(attack_vars + oAIAttackVars_AttackDuration);
    ST16(attack_vars + oAIAttackVars_StepTimer, duration);
    ST8(attack_vars + oAIAttackVars_AttackElement, 4);
}

/* Thin adapter: r5 = object, r6 = aux, r7 = attack vars. */
Next sub_80FD574(void) {
    attack_step(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD5AE ── */
/* AI attack command dispatcher.
 *
 * r7 points to an AI attack variable block; the byte at
 * oAIAttackVars_HitElement is a raw byte offset into the handler table at
 * off_80FD5C0. The selected handler is entered with the dispatcher's live
 * register state (r0 = command byte, r1 = handler address, the caller's
 * r3/r5/r6/r7/r10 untouched, SP shifted down by the push {r7,lr}) and
 * returns straight through the dispatcher's pop {r7,pc} to the dispatcher's
 * caller, so this behaves as a tail call that additionally restores r7.
 * Everything the caller sees afterwards (r1/r5/r8-r12, flags) is whatever
 * the handler left in the guest register file. */

/* register form: the handler is reached through a jump-table address and
 * must see the dispatcher's exact register state (r0/r1 set here, r3/r5/r6/
 * r7/r10 passed through, SP lowered by the dispatcher's push {r7,lr}); its
 * results stay in the guest register file (r1/r5/r8-r12), which typed C
 * values cannot carry out of the call. */
static void call_attack_handler_sub_80FD5AE(u32 handler, u32 cmd, u32 r3, u32 r5, u32 r6,
                                u32 r7, u32 r10, u32 ret_lr) {
    SP -= 8;                        /* push {r7,lr} */
    ST32(SP, r7);
    ST32(SP + 4, ret_lr);
    R0 = cmd;                       /* command byte, as at the original bx */
    R1 = handler;                   /* the original leaves the handler in r1 */
    R3 = r3;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    SP += 8;                        /* pop {r7,pc} */
    R7 = r7;                        /* ...restores the incoming r7 */
}

/* Typed body: pick the handler for the command byte and run it. */
static void dispatch_ai_attack(u32 vars, u32 r3, u32 r5, u32 r6, u32 r10,
                               u32 ret_lr) {
    u32 cmd = LD8(vars + oAIAttackVars_HitElement);
    /* The table is indexed by the raw byte value, not by entry number. */
    u32 handler = LD32(A_off_80FD5C0 + cmd);
    call_attack_handler_sub_80FD5AE(handler, cmd, r3, r5, r6, vars, r10, ret_lr);
}

Next sub_80FD5AE(void) {
    dispatch_ai_attack(R7, R3, R5, R6, R10, LR);
    RETURN_TO_CALLER();
}

/* ── sub_80FD5D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_sub_80FD5D8;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80FD5D8 call_object_canMove_sub_80FD5D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80FD5D8){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80FD5D8;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80FD5D8 call_object_reservePanel_sub_80FD5D8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80FD5D8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FD5D8;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FD5D8 call_object_setFlag1_sub_80FD5D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FD5D8){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80FD5D8;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80FD5D8 call_object_exitAttackState_sub_80FD5D8(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80FD5D8){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80FD5D8: try to pick a panel for the attack and reserve it.
 * Inputs: r5 = object, r6 = exit context (passed through to object_exitAttackState),
 * r7 = attack vars. Results left by the callees in r1/r3 are kept as they are. */

typedef struct {
    u32 x;
    u32 y;
} PanelChoice;

/* Calls the panel-choose callback through its code address with
 * r0 = target object, r1 = callback, r2/r3 = alliance table entry.
 * Returns its results: r0 = panel x, r1 = panel y.
 * register form: the callback's second result comes back in r1 and is needed. */
static PanelChoice call_panel_choose_callback_sub_80FD5D8(u32 target, u32 callback,
                                              u32 tableA, u32 tableB) {
    R0 = target;
    R1 = callback;
    R2 = tableA;
    R3 = tableB;
    GUEST_CALL_ADDR(callback);
    PanelChoice choice = { R0, R1 };
    return choice;
}

/* Give up on this attack step: clear HasMoved and leave the attack state. */
static void abandon_attack(u32 object, u32 exitContext, u32 attackVars) {
    ST8(attackVars + oAIAttackVars_HasMoved, 0);
    call_object_exitAttackState_sub_80FD5D8(object, exitContext, attackVars);
}

static void choose_and_reserve_panel(u32 object, u32 exitContext, u32 attackVars) {
    /* Only continue if the object is allowed to move. */
    if (call_object_canMove_sub_80FD5D8(object).z) {
        abandon_attack(object, exitContext, attackVars);
        return;
    }

    /* Alliance selects a 8-byte entry in a small table of values for the callback. */
    u32 table = A_byte_80FD628 + (LD8(object + oBattleObject_Alliance) << 3);

    PanelChoice choice = call_panel_choose_callback_sub_80FD5D8(
        LD32(attackVars + oAIAttackVars_TargetObjectPtr),
        LD32(attackVars + oAIAttackVars_PanelChooseCallback),
        LD32(table),
        LD32(table + 4));

    /* The callback returned no panel: give up. */
    if (choice.x == 0) {
        abandon_attack(object, exitContext, attackVars);
        return;
    }

    /* Remember the chosen panel and reserve it. */
    ST8(object + oBattleObject_FuturePanelX, choice.x);
    ST8(object + oBattleObject_FuturePanelY, choice.y);
    call_object_reservePanel_sub_80FD5D8(choice.x, choice.y, object);
    call_object_setFlag1_sub_80FD5D8(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Start the attack animation and timers. */
    ST8(object + oBattleObject_CurAnim, 4);
    ST16(attackVars + oAIAttackVars_StepTimer, 3);
    ST8(attackVars + oAIAttackVars_HasMoved, 1);
    ST16(attackVars + oAIAttackVars_HitElement, 4);
}

/* sub_80FD5D8 */
Next sub_80FD5D8(void) {
    choose_and_reserve_panel(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD638 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_80FD638;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80FD638 call_object_removePanelReserve_sub_80FD638(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80FD638){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80FD638(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_80FD638;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_80FD638 call_object_updateCollisionPanels_sub_80FD638(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_80FD638){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Count down the attack's step timer. While it stays positive, do nothing.
 * When it reaches zero, snap the object onto its future panel, reserve and
 * update the panels, then reset the timer to 4 and set the hit element to 8.
 * The original stores HitElement at [r7,#oAIAttackVars_HitElement]; the old
 * translation omitted the offset, so this uses the offset from the assembly. */
static void advance_attack_step(u32 attackVars, u32 object) {
    s32 stepTimer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)stepTimer);
    if (stepTimer > 0)
        return;

    ST8(object + oBattleObject_CurAnim, 3);

    u32 futureX = LD8(object + oBattleObject_FuturePanelX);
    u32 futureY = LD8(object + oBattleObject_FuturePanelY);
    ST8(object + oBattleObject_PanelX, futureX);
    ST8(object + oBattleObject_PanelY, futureY);

    call_object_removePanelReserve_sub_80FD638(futureX, futureY, object);
    call_object_setCoordinatesFromPanels_sub_80FD638(object);
    call_object_updateCollisionPanels_sub_80FD638(object);

    ST16(attackVars + oAIAttackVars_StepTimer, 4);
    ST16(attackVars + oAIAttackVars_HitElement, 8);
}

/* sub_80FD638(r5 = object, r7 = attack vars) -> r1 r3 (unchanged unless the step fires) */
Next sub_80FD638(void) {
    advance_attack_step(R7, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD664 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_80FD664(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FD664;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FD664 call_object_setFlag1_sub_80FD664(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FD664){ R1, R2 };
}

/* Count down the attack step timer. While it stays above zero, do nothing more.
 * When it runs out, clear the object's flag, mark it as currently moving and
 * set the hit element to 0xC. */
static void attack_step_timer_tick(u32 attack_vars, u32 object) {
    u16 timer = LD16(attack_vars + oAIAttackVars_StepTimer);
    s32 remaining = (s32)timer - 1;

    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)remaining);
    if (remaining > 0)          /* bgt: timer still running */
        return;

    call_object_clearFlag_sub_80FD664(0x40, object);
    call_object_setFlag1_sub_80FD664(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    /* The assembly stores at oAIAttackVars_HitElement (the machine translation wrote offset 0). */
    ST16(attack_vars + oAIAttackVars_HitElement, 0xC);
}

/* sub_80FD664(r5 = object, r7 = attack vars); returns nothing, r1 comes from the callee */
Next sub_80FD664(void) {
    attack_step_timer_tick(R7, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FD682 ── */
/* Attack-step sequencing for the AI attack. Element 0 means "not started": switch to the
 * attacking element, stop the owner's animation, and arm a 30-frame step timer. Otherwise
 * count the timer down, and once it runs out, arm the hit element. */
#define ATTACK_ELEMENT_IDLE       0x00
#define ATTACK_ELEMENT_ATTACKING  0x04
#define ATTACK_TIMER_FRAMES       0x1E
#define HIT_ELEMENT_ARMED         0x10

static void update_attack_step(u32 battleObject, u32 attackVars) {
    if (LD8(attackVars + oAIAttackVars_AttackElement) == ATTACK_ELEMENT_IDLE) {
        ST8(attackVars + oAIAttackVars_AttackElement, ATTACK_ELEMENT_ATTACKING);
        ST8(battleObject + oBattleObject_CurAnim, 0);
        ST16(attackVars + oAIAttackVars_StepTimer, ATTACK_TIMER_FRAMES);
        return;
    }

    /* The timer is a zero-extended halfword; the original's signed "greater than" test
     * after the decrement is equivalent to checking the new value as a signed number. */
    s32 timer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, timer);
    if (timer > 0)
        return;

    ST16(attackVars + oAIAttackVars_HitElement, HIT_ELEMENT_ARMED);
}

/* sub_80FD682(r5 = battle object, r7 = AI attack vars); no register outputs. */
Next sub_80FD682(void) {
    update_attack_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD6A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result call_object_setCounterTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80FD6A6;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80FD6A6 call_object_getFrontDirection_sub_80FD6A6(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80FD6A6){ R0 };
}

typedef struct { u32 r1, r5, r7; } call_sub_80C81A6_result;
/* register form: generated wrapper: sub_80C81A6 has no typed C interface yet */
static inline call_sub_80C81A6_result call_sub_80C81A6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(sub_80C81A6);
    return (call_sub_80C81A6_result){ R1, R5, R7 };
}

/* AI attack step machine for a battle object.
 * Path 1 (var01==0): enter windup – set animation 5, arm a 0x18-tick counter.
 * Path 2 (var10 > 0): count down the windup timer.
 * Path 3 (timer expired): fire at the panel directly in front of the object. */

/* Direction → attack-ID table (indexed by var03). */
/* A_byte_80FD6F0 holds {0xE, 0xC, 0xA, 0x8} */

typedef struct { u32 r1, r5; } sub_80FD6A6_result;

static sub_80FD6A6_result ai_attack_step(u32 r1, u32 r3, u32 r5, u32 r7) {
    /* --- First tick: begin windup --- */
    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        ST8(r7 + oAIAttackVars_AttackElement, 4);
        ST8(r5 + oBattleObject_CurAnim, 5);
        call_object_setCounterTime_result sc =
            call_object_setCounterTime(0x12, r5);
        ST16(r7 + oAIAttackVars_StepTimer, 0x18);
        return (sub_80FD6A6_result){ sc.r1, r5 };
    }

    /* --- Subsequent ticks: decrement windup counter --- */
    u32 remaining = LD16(r7 + oAIAttackVars_StepTimer) - 1;
    ST16(r7 + oAIAttackVars_StepTimer, remaining);
    if ((s32)remaining > 0)
        return (sub_80FD6A6_result){ r1, r5 };

    /* --- Timer expired: fire the attack forward --- */
    /* Build attack ID: lower byte = direction index, upper byte = table value */
    u32 dir_idx = LD8(r7 + oAIAttackVars_AiDifficultyTier);
    u32 attack_id = dir_idx | ((u32)LD8(A_byte_80FD6F0 + dir_idx) << 8);

    /* Get the panel offset directly in front of this object */
    call_object_getFrontDirection_result_sub_80FD6A6 front =
        call_object_getFrontDirection_sub_80FD6A6(r5);

    u32 target_x = front.r0 + LD8(r5 + oBattleObject_PanelX);
    u32 target_y = LD8(r5 + oBattleObject_PanelY);
    u32 atk_type = LD8(r7 + oAIAttackVars_InitFlag);
    u32 damage   = LD32(r7 + oAIAttackVars_Damage);

    /* Spawn the attack hit at the computed position */
    call_sub_80C81A6_result fired =
        call_sub_80C81A6(target_x, target_y, atk_type, r3, attack_id, damage);

    /* Transition to "recovery" state (var00 = 0x14) */
    ST16(fired.r7 + oAIAttackVars_HitElement, 0x14);

    return (sub_80FD6A6_result){ fired.r1, fired.r5 };
}

/* sub_80FD6A6(r1, r3, r5, r7) -> r1, r5  [preserves r4, r6] */
Next sub_80FD6A6(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    sub_80FD6A6_result res = ai_attack_step(R1, R3, R5, R7);
    R1 = res.r1;
    R5 = res.r5;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sub_80FD6F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80FD6F4;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80FD6F4 call_object_exitAttackState_sub_80FD6F4(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80FD6F4){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the attack's step timer. On the first frame of an attack (AttackElement
 * is 0) mark it as active and load the duration. Afterwards count the timer down,
 * and when it runs out clear the battle object's animation and leave the attack state. */
static void tick_attack_step_sub_80FD6F4(u32 battleObj, u32 r6, u32 aiVars) {
    if (LD8(aiVars + oAIAttackVars_AttackElement) == 0) {
        ST8(aiVars + oAIAttackVars_AttackElement, 4);
        ST16(aiVars + oAIAttackVars_StepTimer,
             LD16(aiVars + oAIAttackVars_AttackDuration));
        return;
    }

    s32 stepTimer = (s32)LD16(aiVars + oAIAttackVars_StepTimer) - 1;
    ST16(aiVars + oAIAttackVars_StepTimer, (u16)stepTimer);
    if (stepTimer > 0)
        return;

    ST8(battleObj + oBattleObject_CurAnim, 0);
    call_object_exitAttackState_sub_80FD6F4(battleObj, r6, aiVars);
}

/* sub_80FD6F4(r5 = battle object, r6, r7 = AI attack vars) -> r1 r3 (from the exit call) */
Next sub_80FD6F4(void) {
    tick_attack_step_sub_80FD6F4(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD718 ── */
/* sub_80FD718 — AI attack-script step dispatcher.
 *
 * r7 points to an AIAttackVars block; the byte at oAIAttackVars_HitElement holds
 * the current step, stored as a byte offset into the handler table at
 * off_80FD72C. The word at that offset is the thumb address of the handler
 * for this step. The handler is entered with the caller's registers intact
 * except r0 = step and r1 = its own table entry (the original's
 * "ldr r1,[r1,r0]; mov lr,pc; bx r1" sequence), and whatever it leaves in
 * r1/r5/r8-r12 is this function's result. Afterwards r7 is restored to the
 * block pointer, matching the original's push/pop {r7} around the call. */

/* register form: the handler address comes from the runtime table at
 * off_80FD72C, so this call has to go through the address (mov lr,pc; bx). */
static u32 call_attack_handler_sub_80FD718(u32 handler, u32 step, u32 table_entry,
                               u32 arg_r3, u32 arg_r5, u32 arg_r6, u32 arg_r10)
{
    R0 = step;          /* ldrb r0,[r7,#oAIAttackVars_HitElement] */
    R1 = table_entry;   /* ldr r1,[r1,r0] */
    R3 = arg_r3;
    R5 = arg_r5;
    R6 = arg_r6;
    R10 = arg_r10;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static void dispatch_attack_step(u32 vars, u32 arg_r3, u32 arg_r5,
                                 u32 arg_r6, u32 arg_r10)
{
    u32 saved_vars = vars;                     /* push {r7} */
    u32 step = LD8(vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80FD72C + step);  /* ldr r1,[r1,r0] */

    call_attack_handler_sub_80FD718(handler, step, handler, arg_r3, arg_r5, arg_r6, arg_r10);

    /* register form: the handler ran on the live guest register file and may
     * have clobbered r7; the original's pop {r7} puts the block pointer back,
     * which can only be expressed by writing the guest register itself. */
    R7 = saved_vars;
}

Next sub_80FD718(void) {
    dispatch_attack_step(R7, R3, R5, R6, R10);
    RETURN_TO_CALLER();
}

/* ── sub_80FD748 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_sub_80FD748;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80FD748 call_object_canMove_sub_80FD748(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80FD748){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80FD748;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80FD748 call_object_reservePanel_sub_80FD748(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80FD748){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FD748;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FD748 call_object_setFlag1_sub_80FD748(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FD748){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result call_object_exitAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: indirect call through the target-finding function stored in AI vars */
static u32 call_ai_panel_target(u32 arg0, u32 func_addr, u32 arg2, u32 arg3,
                                u32 *out_panel_y) {
    R0 = arg0; R1 = func_addr; R2 = arg2; R3 = arg3;
    GUEST_CALL_ADDR(func_addr);
    *out_panel_y = R1;
    return R0;
}

/* AI attack panel selection for an enemy object.
 * Query movement ability; if able to move, call the alliance-indexed
 * target-finder to get a future panel, reserve it, lock sliding and
 * start the slide animation.  If movement is disallowed or the target
 * finder returns 0, clear the AI flag and exit the attack state. */
static void ai_attack_select_panel(u32 obj, u32 r6, u32 ai_vars) {
    call_object_canMove_result_sub_80FD748 can_move = call_object_canMove_sub_80FD748(obj);
    if (can_move.z) {
        ST8(ai_vars + oAIAttackVars_HasMoved, 0);
        call_object_exitAttackState(obj, r6, ai_vars);
        return;
    }

    /* Alliance byte selects an 8-byte table entry (two u32 args) */
    u32 alliance = LD8(obj + oBattleObject_Alliance);
    u32 tbl_base = A_byte_80FD798 + (alliance << 3);
    u32 arg2 = LD32(tbl_base);
    u32 arg3 = LD32(tbl_base + 4);
    u32 arg0 = LD32(ai_vars + oAIAttackVars_TargetObjectPtr);
    u32 target_fn = LD32(ai_vars + oAIAttackVars_PanelChooseCallback);

    u32 panel_y;
    u32 panel_x = call_ai_panel_target(arg0, target_fn, arg2, arg3, &panel_y);

    if (panel_x == 0) {
        ST8(ai_vars + oAIAttackVars_HasMoved, 0);
        call_object_exitAttackState(obj, r6, ai_vars);
        return;
    }

    /* Commit the chosen panel and lock the object into slide state */
    ST8(obj + oBattleObject_FuturePanelX, panel_x);
    ST8(obj + oBattleObject_FuturePanelY, panel_y);
    call_object_reservePanel_sub_80FD748(panel_x, panel_y, obj);
    call_object_setFlag1_sub_80FD748(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    ST8(obj + oBattleObject_CurAnim, 4);                  /* slide animation */
    ST16(ai_vars + oAIAttackVars_StepTimer, 3);
    ST8(ai_vars + oAIAttackVars_HasMoved, 1);
    ST16(ai_vars + oAIAttackVars_HitElement, 4);
}

/* sub_80FD748(r5 = battle object, r6 = AI arg, r7 = AI attack vars)
 * -> r1 from last callee; r5/r8-r12 unchanged */
Next sub_80FD748(void) {
    ai_attack_select_panel(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD7A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_80FD7A8;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80FD7A8 call_object_removePanelReserve_sub_80FD7A8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80FD7A8){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80FD7A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result call_object_updateCollisionPanels_sub_80FD7A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reload value for the step timer after each action step. */
#define ATTACK_STEP_TIMER_RELOAD 4
/* Value written to the hit element field once the step fires. */
#define ATTACK_HIT_ELEMENT_ARMED 8
/* CurAnim value for the attack animation. */
#define BATTLE_ANIM_ATTACK 3

/* Count down the attack step timer. When it reaches zero, snap the object to its
 * queued panel, reserve that panel, refresh its coordinates and collision, then
 * reload the timer and arm the hit element. Otherwise do nothing.
 * The callees leave r1 and r3 behind, so this returns nothing. */
static void update_attack_step_timer(u32 battle_object, u32 attack_vars) {
    s32 timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u32)timer);
    if (timer > 0)
        return;

    ST8(battle_object + oBattleObject_CurAnim, BATTLE_ANIM_ATTACK);

    u32 future_x = LD8(battle_object + oBattleObject_FuturePanelX);
    u32 future_y = LD8(battle_object + oBattleObject_FuturePanelY);
    ST8(battle_object + oBattleObject_PanelX, future_x);
    ST8(battle_object + oBattleObject_PanelY, future_y);

    call_object_removePanelReserve_sub_80FD7A8(future_x, future_y, battle_object);
    call_object_setCoordinatesFromPanels_sub_80FD7A8(battle_object);
    call_object_updateCollisionPanels_sub_80FD7A8(battle_object);

    ST16(attack_vars + oAIAttackVars_StepTimer, ATTACK_STEP_TIMER_RELOAD);
    ST16(attack_vars + oAIAttackVars_HitElement, ATTACK_HIT_ELEMENT_ARMED);
}

/* sub_80FD7A8: r5 = battle object, r7 = AI attack vars. No register outputs of its own. */
Next sub_80FD7A8(void) {
    update_attack_step_timer(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FD7D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_80FD7D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result call_object_setFlag1_sub_80FD7D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result){ R1, R2 };
}

/* sub_80FD7D4 (080FD7D4): tick the attack's step timer. While it is still
 * running (timer was >= 2 before this tick), do nothing. When it expires,
 * clear the object's 0x40 flag, set the currently-moving flag, and reset the
 * hit element to 0xC. Returns r1 (the callee's r1 on the expiry path, else
 * unchanged). */
static u32 tick_attack_step_timer(u32 attack_vars, u32 object, u32 r1) {
    s32 remaining = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)remaining);

    if (remaining > 0)
        return r1;

    call_object_clearFlag_sub_80FD7D4(0x40, object);
    call_object_setFlag1_result set_result =
        call_object_setFlag1_sub_80FD7D4(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    ST16(attack_vars + oAIAttackVars_HitElement, 0xC);
    return set_result.r1;
}

/* sub_80FD7D4(r7 = attack vars, r5 = object) -> r1 */
Next sub_80FD7D4(void) {
    R1 = tick_attack_step_timer(R7, R5, R1);
    RETURN_TO_CALLER();
}

/* ── sub_80FD7F2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_sub_80FDCA4_result;
/* register form: generated wrapper: sub_80FDCA4 has no typed C interface yet */
static inline call_sub_80FDCA4_result call_sub_80FDCA4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_80FDCA4);
    return (call_sub_80FDCA4_result){ R1, R3 };
}

/* sub_80FD7F2: AI attack step. Runs once per frame for the attacking object.
 * Element 0 means the attack is not started yet: set it up and wait 10 steps.
 * Otherwise, every step whose timer bit 2 is clear fires the boost attack
 * (sub_80FDCA4). The timer then counts down, and at zero the hit element is set to 0x10.
 * Passes r1/r3 through unchanged on paths where the callee does not run. */
typedef struct {
    u32 r1;
    u32 r3;
} AiAttackRegs;

static AiAttackRegs ai_attack_step_sub_80FD7F2(u32 battle_obj, u32 attack_vars, u32 in_r1, u32 in_r3) {
    AiAttackRegs out = { in_r1, in_r3 };

    /* First frame: start the attack and wait 10 steps */
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST8(battle_obj + oBattleObject_CurAnim, 0);
        ST16(attack_vars + oAIAttackVars_StepTimer, 10);
        return out;
    }

    /* Fire the boost attack unless bit 2 of the step timer is set */
    if ((LD16(attack_vars + oAIAttackVars_StepTimer) & 4) == 0) {
        u32 boost = LD8(attack_vars + oAIAttackVars_AttackBoost2);
        call_sub_80FDCA4_result fired = call_sub_80FDCA4(boost, battle_obj);
        out.r1 = fired.r1;
        out.r3 = fired.r3;
    }

    /* Count the timer down; when it reaches zero, set the hit element */
    s32 next_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)next_timer);
    if (next_timer <= 0)
        ST16(attack_vars + oAIAttackVars_HitElement, 0x10);

    return out;
}

/* sub_80FD7F2(r5 = battle object, r7 = attack vars) -> r1 r3 */
Next sub_80FD7F2(void) {
    AiAttackRegs out = ai_attack_step_sub_80FD7F2(R5, R7, R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── sub_80FD822 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_sub_80FDCA4_result_sub_80FD822;
/* register form: generated wrapper: sub_80FDCA4 has no typed C interface yet */
static inline call_sub_80FDCA4_result_sub_80FD822 call_sub_80FDCA4_sub_80FD822(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_80FDCA4);
    return (call_sub_80FDCA4_result_sub_80FD822){ R1, R3 };
}

/* sub_80FD822: 080FD822-080FD852 THUMB, bn6f asm31.s:155665
 * r5 = battle object, r7 = AI attack vars.
 * Returns r1/r3; they stay unchanged unless the sub_80FDCA4 call runs. */
typedef struct {
    u32 r1;
    u32 r3;
} AttackStepRegs;

static AttackStepRegs ai_attack_step_sub_80FD822(u32 battleObj, u32 aiVars, u32 r1, u32 r3) {
    AttackStepRegs out = { r1, r3 };
    s32 newTimer;

    if (LD8(aiVars + oAIAttackVars_AttackElement) == 0) {
        /* First step: switch to the attack and start its timer. */
        ST8(aiVars + oAIAttackVars_AttackElement, 4);
        ST8(battleObj + oBattleObject_CurAnim, 7);
        ST16(aiVars + oAIAttackVars_StepTimer, 0x1E);
        return out;
    }

    /* Run the per-step attack routine unless timer bit 2 is set
     * (the bit that lsr #3 leaves in the carry flag). */
    if ((LD16(aiVars + oAIAttackVars_StepTimer) & 4) == 0) {
        call_sub_80FDCA4_result_sub_80FD822 called =
            call_sub_80FDCA4_sub_80FD822(LD8(aiVars + oAIAttackVars_AttackBoost2), battleObj);
        out.r1 = called.r1;
        out.r3 = called.r3;
    }

    /* Count the timer down; when it reaches zero or below, set HitElement to 0x14. */
    newTimer = (s32)LD16(aiVars + oAIAttackVars_StepTimer) - 1;
    ST16(aiVars + oAIAttackVars_StepTimer, (u16)newTimer);
    if (newTimer <= 0)
        ST16(aiVars + oAIAttackVars_HitElement, 0x14);

    return out;
}

/* sub_80FD822(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next sub_80FD822(void) {
    AttackStepRegs out = ai_attack_step_sub_80FD822(R5, R7, R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── sub_80FD852 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_setCounterTime_result_sub_80FD852;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_80FD852 call_object_setCounterTime_sub_80FD852(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_80FD852){ R3 };
}

typedef struct { u32 r2, r3, r5, r7; } call_sub_80C82A8_result;
/* register form: generated wrapper: sub_80C82A8 has no typed C interface yet */
static inline call_sub_80C82A8_result call_sub_80C82A8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80C82A8);
    return (call_sub_80C82A8_result){ R2, R3, R5, R7 };
}

typedef struct { u32 r2, r3, r5, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R5, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result registers of the attack step. Each field is the value the original
 * leaves in that register. r4 and r6 are restored to their entry values
 * because the callee wrappers leave them holding their argument values. */
typedef struct {
    u32 r1, r3, r4, r5, r6, r10;
} AiAttackStepRegs;

/* Attack step for the AI's attack routine.
 * First run (AttackElement == 0): start the attack, set the battle object's
 * animation, fire the attack setup, play the sound, and load StepTimer from the
 * per-difficulty byte table.
 * Later runs: count StepTimer down and set HitElement to 0x18 once it reaches zero. */
static AiAttackStepRegs ai_attack_step_sub_80FD852(u32 battle_object, u32 attack_vars,
                                       u32 r1_in, u32 r3_in, u32 r4_in,
                                       u32 r6_in, u32 r10_in) {
    AiAttackStepRegs out = { .r1 = r1_in, .r3 = r3_in, .r4 = r4_in,
                             .r5 = battle_object, .r6 = r6_in, .r10 = r10_in };

    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        /* Start the attack and set the object's animation. */
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        u32 counter_r3 = call_object_setCounterTime_sub_80FD852(0x18, battle_object).r3;
        ST8(battle_object + oBattleObject_CurAnim, 9);

        /* Pack difficulty tier, table byte and boost into one argument. */
        u32 tier = LD8(attack_vars + oAIAttackVars_AiDifficultyTier);
        u32 table_byte = LD8(A_dword_80FD8AC + tier);
        u32 boost2 = LD8(attack_vars + oAIAttackVars_AttackBoost2);
        u32 packed = tier | (table_byte << 8) | (boost2 << 16);

        call_sub_80C82A8_result placed = call_sub_80C82A8(
            LD8(battle_object + oBattleObject_PanelX),
            LD8(battle_object + oBattleObject_PanelY),
            LD8(attack_vars + oAIAttackVars_InitFlag),
            counter_r3,
            packed,
            battle_object,
            LD32(attack_vars + oAIAttackVars_Damage));

        call_PlaySoundEffect_result sound = call_PlaySoundEffect(0x17E, placed.r2);

        /* Re-read the tier: the calls above may have changed memory. */
        u32 tier_now = LD8(attack_vars + oAIAttackVars_AiDifficultyTier);
        ST16(attack_vars + oAIAttackVars_StepTimer,
             LD8(A_dword_80FD8AC + tier_now));

        /* The original leaves the table address in r1 and the sound call's
         * results in r3, r5 and r10. */
        out.r1 = A_dword_80FD8AC;
        out.r3 = sound.r3;
        out.r5 = sound.r5;
        out.r10 = sound.r10;
        return out;
    }

    /* Countdown: decrement StepTimer, and mark the hit when it runs out. */
    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)step_timer);
    if (step_timer <= 0)
        ST16(attack_vars + oAIAttackVars_HitElement, 0x18);
    return out;
}

/* sub_80FD852: thin adapter. */
Next sub_80FD852(void) {
    AiAttackStepRegs out = ai_attack_step_sub_80FD852(R5, R7, R1, R3, R4, R6, R10);
    R1 = out.r1;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R10 = out.r10;
    RETURN_TO_CALLER();
}

/* ── sub_80FD8B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80FD8B0;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80FD8B0 call_object_exitAttackState_sub_80FD8B0(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80FD8B0){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-state tick for a battle object. The first call sets the attack's
 * element to 4, stops the current animation, and loads the step timer from
 * the attack duration. Later calls count the timer down, and when it reaches
 * zero or below, the object leaves the attack state.
 * r6 is not used here; it is passed through unchanged to object_exitAttackState. */
static void tick_attack_state(u32 battle_object, u32 r6_passthrough, u32 attack_vars) {
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        /* First tick: start the attack and load its duration. */
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST8(battle_object + oBattleObject_CurAnim, 0);
        ST16(attack_vars + oAIAttackVars_StepTimer,
             LD16(attack_vars + oAIAttackVars_AttackDuration));
        return;
    }

    /* Count the step timer down. The signed result matches the original's bgt test. */
    s32 remaining = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)remaining);
    if (remaining > 0)
        return;

    /* Timer expired: leave the attack state. */
    call_object_exitAttackState_sub_80FD8B0(battle_object, r6_passthrough, attack_vars);
}

/* sub_80FD8B0(r5 = battle object, r6 = pass-through, r7 = attack vars) */
Next sub_80FD8B0(void) {
    tick_attack_state(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FDA62 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

typedef struct { u32 r0, r4, r5; } call_object_getPanelsIgnoreColumnFiltered_result;
/* register form: generated wrapper: object_getPanelsIgnoreColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsIgnoreColumnFiltered_result call_object_getPanelsIgnoreColumnFiltered(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsIgnoreColumnFiltered);
    return (call_object_getPanelsIgnoreColumnFiltered_result){ R0, R4, R5 };
}

typedef struct { u32 r0, r1, r4, r5, r7; } call_object_getPanelsInRowFiltered_result;
/* register form: generated wrapper: object_getPanelsInRowFiltered has no typed C interface yet */
static inline call_object_getPanelsInRowFiltered_result call_object_getPanelsInRowFiltered(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInRowFiltered);
    return (call_object_getPanelsInRowFiltered_result){ R0, R1, R4, R5, R7 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3, R7 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_object_removePanelReserve_result;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result call_object_removePanelReserve_sub_80FDA62(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80FDA62 - pick a random panel for a panel-targeting AI action.
 *
 * The actor (r5) reserves its panel slot, then the candidate panels matching
 * the requested filters are gathered into a list on the stack: first with the
 * "ignore column" filter, falling back to the "same row" filter when that
 * list comes back empty.  One entry is chosen with the BIOS random number
 * (svc 6 Div remainder), its byte is decoded as column = high nibble and
 * row = low 3 bits, and the reservation is released.  With no candidate the
 * result is row 0 and r1 whatever the row-filter call left behind.
 *
 * Inputs:  r0 = target object, r2/r3 = filter parameters, r5 = actor object,
 *          lr = return address.  r4-r7 are preserved (r6/r7 via push/pop).
 * Outputs: r0 = row, r1 = column, r5/r6/r7 as on entry. */

typedef struct {
    u32 row;      /* r0: low 3 bits of the chosen panel byte */
    u32 column;   /* r1: high nibble of the chosen panel byte */
    u32 actor;    /* r5, passed through unchanged */
    u32 savedR6;  /* r6, restored (the original pops it) */
    u32 savedR7;  /* r7, restored (the original pops it) */
} PanelPick;

/* BIOS Div (swi 6): quotient in r0, remainder in r1. */
/* register form: swi 6 returns its remainder in r1, which no wrapper-style
 * single return value can carry, so this helper reads R1 after the call. */
static u32 bios_div_remainder(u32 dividend, u32 divisor) {
    R0 = dividend;
    R1 = divisor;
    swi_call(6);
    return R1;
}

static PanelPick pick_random_panel(u32 object, u32 filterA, u32 filterB,
                                   u32 actor, u32 entryR6, u32 entryR7,
                                   u32 entryLR) {
    PanelPick result;

    /* register form: the panel list is filled by the callees through its
     * guest address, so the original's exact stack frame is reproduced. */
    SP -= 12;                            /* push {r6,r7,lr} */
    ST32(SP, entryR6);
    ST32(SP + 4, entryR7);
    ST32(SP + 8, entryLR);
    SP -= 0x24;                          /* three spills + 0x18-byte panel list */
    ST32(SP, object);
    ST32(SP + 4, filterA);
    ST32(SP + 8, filterB);
    u32 panelList = SP + 0xC;

    /* Hold the actor's panel reservation while searching. */
    call_object_reservePanel(LD8(actor + 0x12), LD8(actor + 0x13), actor);

    /* Candidate panels: ignore the object's column first, else use its row. */
    u32 count = call_object_getPanelsIgnoreColumnFiltered(
        LD8(object + 0x13), filterA, filterB, panelList).r0;
    u32 emptyRowListR1 = 0;
    if (count == 0) {
        call_object_getPanelsInRowFiltered_result rowList =
            call_object_getPanelsInRowFiltered(
                LD8(object + 0x13), filterA, filterB, panelList);
        count = rowList.r0;
        emptyRowListR1 = rowList.r1;     /* the r1 the original leaves behind */
    }

    if (count != 0) {
        u32 panel = LD8(panelList +
                        bios_div_remainder(call_GetPositiveSignedRNG().r0, count));
        result.column = panel >> 4;          /* high nibble */
        result.row = (panel << 29) >> 29;    /* low 3 bits */
    } else {
        result.row = 0;
        result.column = emptyRowListR1;
    }

    /* Release the reservation; the original saves r0/r1 across this call. */
    SP -= 8;
    ST32(SP, result.row);
    ST32(SP + 4, result.column);
    call_object_removePanelReserve_sub_80FDA62(LD8(actor + 0x12), LD8(actor + 0x13), actor);
    SP += 8;

    SP += 0x24;                          /* drop the local frame ... */
    SP += 12;                            /* ... and pop {r6,r7,pc} */

    result.actor = actor;
    result.savedR6 = entryR6;
    result.savedR7 = entryR7;
    return result;
}

Next sub_80FDA62(void) {
    PanelPick result = pick_random_panel(R0, R2, R3, R5, R6, R7, LR);
    R0 = result.row;
    R1 = result.column;
    R5 = result.actor;
    R6 = result.savedR6;
    R7 = result.savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_80FDAC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel_sub_80FDAC4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_sub_80FDAC4;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_80FDAC4 call_object_checkPanelParameters_sub_80FDAC4(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_80FDAC4){ R0, R4, R5 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_object_getPanelsInColumnFiltered_result_sub_80FDAC4;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_sub_80FDAC4 call_object_getPanelsInColumnFiltered_sub_80FDAC4(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_sub_80FDAC4){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_80FDAC4;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80FDAC4 call_GetPositiveSignedRNG_sub_80FDAC4(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80FDAC4){ R0, R2, R3, R7 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_object_removePanelReserve_result_sub_80FDAC4;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80FDAC4 call_object_removePanelReserve_sub_80FDAC4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80FDAC4){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80FDAC4 (bn6f 080FDAC4): reserves the battle object's own panel, picks the
 * panel to reserve in its place from the candidates for its alliance, then releases
 * the own-panel reservation.
 * Inputs: r0 = parameter block, r2/r3 = extra arguments, r5 = battle object.
 * Outputs: r0/r1 = chosen panel (x, y). r5, r6, r7 come back as they went in. */

typedef struct {
    u32 panelX;
    u32 panelY;
    u32 battle;     /* r5, unchanged */
    u32 savedR6;    /* restored by the original's pop */
    u32 savedR7;    /* restored by the original's pop */
} ReservedPanel;

/* Panel type at list index i for the battle object's alliance (two entries per alliance). */
static u32 alliance_panel_type(u32 battle, u32 i) {
    u32 alliance = LD8(battle + oBattleObject_Alliance);
    return LD8(A_byte_80FDB80 + alliance * 2 + i);
}

/* True when the object's own panel is one of its alliance's panels in the parameter row. */
static bool own_panel_listed(u32 battle, u32 paramsPtr) {
    u32 panelX = LD8(battle + oBattleObject_PanelX);
    u32 panelY = LD8(battle + oBattleObject_PanelY);
    u32 i;

    if (panelY != LD8(paramsPtr + 0x13))
        return false;
    for (i = 0; i < 2; i++) {
        if (panelX == alliance_panel_type(battle, i))
            return true;
    }
    return false;
}

static ReservedPanel pick_reserved_panel(u32 paramsPtr, u32 arg2, u32 arg3,
                                         u32 battle, u32 savedR6, u32 savedR7) {
    ReservedPanel result;
    u32 frame;
    u32 count = 0;   /* candidate entries, stored at frame + 0xC */
    u32 chosenX;
    u32 chosenY;
    u32 i;

    /* register form: the candidate list lives in the guest stack frame and its
     * address is passed to object_getPanelsInColumnFiltered, so SP is lowered for
     * the frame's lifetime, as in the original. */
    SP -= 0x34;
    frame = SP;
    ST32(frame, paramsPtr);
    ST32(frame + 4, arg2);
    ST32(frame + 8, arg3);

    call_object_reservePanel_sub_80FDAC4(LD8(battle + oBattleObject_PanelX),
                             LD8(battle + oBattleObject_PanelY),
                             battle);

    /* Queue each alliance panel that passes the parameter check.
     * Each entry packs the panel type (low bits) with the parameter nibble (high bits). */
    for (i = 0; i < 2; i++) {
        u32 panelType = alliance_panel_type(battle, i);
        u32 paramByte = LD8(paramsPtr + 0x13);

        if (call_object_checkPanelParameters_sub_80FDAC4(panelType, paramByte, arg2, arg3).r0 != 0) {
            ST8(frame + 0xC + count, panelType | (paramByte << 4));
            count++;
        }
    }

    /* Nothing queued: gather candidates from the columns, unless the own panel
     * already qualifies (then the own panel is used directly). */
    if (count == 0 && !own_panel_listed(battle, paramsPtr)) {
        for (i = 0; i < 2; i++) {
            u32 panelType = alliance_panel_type(battle, i);
            u32 added = call_object_getPanelsInColumnFiltered_sub_80FDAC4(panelType, arg2, arg3,
                                                              frame + 0xC + count).r0;
            count += added;
        }
    }

    if (count == 0) {
        /* No candidates: keep the object's own panel. */
        chosenX = LD8(battle + oBattleObject_PanelX);
        chosenY = LD8(battle + oBattleObject_PanelY);
    } else {
        /* Choose a random candidate: index = rng % count (BIOS Div remainder). */
        u32 rng = call_GetPositiveSignedRNG_sub_80FDAC4().r0;
        s32 index = (s32)rng % (s32)count;
        u32 entry = LD8(frame + 0xC + (u32)index);

        chosenX = entry & 7;
        chosenY = entry >> 4;
    }

    /* Release the reservation on the object's own panel. */
    call_object_removePanelReserve_sub_80FDAC4(LD8(battle + oBattleObject_PanelX),
                                   LD8(battle + oBattleObject_PanelY),
                                   battle);

    /* register form: restores SP for the frame reserved above */
    SP += 0x34;

    result.panelX = chosenX;
    result.panelY = chosenY;
    result.battle = battle;
    result.savedR6 = savedR6;
    result.savedR7 = savedR7;
    return result;
}

Next sub_80FDAC4(void) {
    ReservedPanel picked = pick_reserved_panel(R0, R2, R3, R5, R6, R7);
    R0 = picked.panelX;
    R1 = picked.panelY;
    R5 = picked.battle;
    R6 = picked.savedR6;
    R7 = picked.savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_80FDB84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool c, v; } call_object_getClosestPanelMatchingRowFiltered_result_sub_80FDB84;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result_sub_80FDB84 call_object_getClosestPanelMatchingRowFiltered_sub_80FDB84(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result_sub_80FDB84){ R0, R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r6; } call_object_getPanelsExceptCurrentFiltered_result_sub_80FDB84;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result_sub_80FDB84 call_object_getPanelsExceptCurrentFiltered_sub_80FDB84(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result_sub_80FDB84){ R0, R2, R3, R4, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_80FDB84;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80FDB84 call_GetPositiveSignedRNG_sub_80FDB84(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80FDB84){ R0, R2, R3, R7 };
}

/* Values that sub_80FDB84 leaves in its output registers. */
typedef struct {
    u32 r0, r1, r3, r5, r6, r7;
} PanelPickResult;

/* Pick a panel for the row, or fall back to the object's stored pair.
 *   1. Ask for the closest matching panel in the row. If one is found, use it.
 *   2. Otherwise collect the other panels in the row into a stack list.
 *      If the list is empty, return the object's fallback bytes at +0x12/+0x13.
 *   3. Otherwise choose one list entry (RNG value modulo the count) and unpack
 *      its low 3 bits and high nibble.
 * r6 and r7 are passed in and returned unchanged on paths that do not write them. */
static PanelPickResult pick_row_panel(u32 srcPtr, u32 arg2, u32 arg3, u32 objPtr,
                                      u32 r6In, u32 r7In) {
    PanelPickResult out;
    call_object_getClosestPanelMatchingRowFiltered_result_sub_80FDB84 closest;
    call_object_getPanelsExceptCurrentFiltered_result_sub_80FDB84 others;
    call_GetPositiveSignedRNG_result_sub_80FDB84 rng;
    s32 dividend, divisor, quotient;
    u32 slot, entry, listBuf;

    /* register form: the callee writes its panel list into a buffer on the guest
     * stack and is given that buffer's guest address, so the frame lives in SP. */
    SP -= 0x2C;
    listBuf = SP + 0x0C;

    closest = call_object_getClosestPanelMatchingRowFiltered_sub_80FDB84(LD8(objPtr + 0x16),
                                                             LD8(srcPtr + 0x13),
                                                             arg2, arg3);
    out.r6 = r6In;
    out.r7 = r7In;

    if (closest.r0 != 0) {
        /* A matching panel was found. */
        out.r0 = closest.r0;
        out.r1 = closest.r1;
        out.r3 = closest.r3;
        out.r5 = closest.r5;
    } else {
        /* The object pointer is now the one the first lookup returned. */
        others = call_object_getPanelsExceptCurrentFiltered_sub_80FDB84(arg2, arg3, closest.r5, listBuf);
        out.r5 = closest.r5;
        out.r6 = others.r6;

        if (others.r0 == 0) {
            /* No other panels: use the object's stored pair. */
            out.r0 = LD8(closest.r5 + 0x12);
            out.r1 = LD8(closest.r5 + 0x13);
            out.r3 = others.r3;
        } else {
            /* Pick one list entry at random. The remainder of the RNG value
             * divided by the divisor (the r7 the RNG call left) is the index. */
            rng = call_GetPositiveSignedRNG_sub_80FDB84();
            dividend = (s32)rng.r0;
            divisor = (s32)rng.r7;
            quotient = dividend / divisor;
            slot = (u32)(dividend % divisor);

            entry = LD8(listBuf + slot);
            out.r0 = entry & 7;          /* low 3 bits */
            out.r1 = entry >> 4;         /* high nibble */
            /* r3 gets the magnitude of the quotient, as the BIOS Div call does. */
            out.r3 = (quotient < 0) ? (0u - (u32)quotient) : (u32)quotient;
        }
    }

    SP += 0x2C;
    return out;
}

/* sub_80FDB84(r0 = source ptr, r2, r3, r5 = object, r6, r7) -> r0 r1 r3 r5 r6 r7 */
Next sub_80FDB84(void) {
    PanelPickResult res = pick_row_panel(R0, R2, R3, R5, R6, R7);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── sub_80FDCA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80FDCA4;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80FDCA4 call_object_getFrontDirection_sub_80FDCA4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80FDCA4){ R0 };
}

typedef struct { u32 r1, r2, r3; } call_object_highlightPanel_result_sub_80FDCA4;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result_sub_80FDCA4 call_object_highlightPanel_sub_80FDCA4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result_sub_80FDCA4){ R1, R2, R3 };
}

/* Highlight one panel per step, from step 1 through last_step (inclusive), each one
 * step further along the object's facing direction from its own panel position.
 * The last highlightPanel call leaves r1 and r3 as the original does, so the caller
 * sees them unchanged by this code. */
static void highlight_front_panels(u32 object, s32 last_step) {
    u32 step = 1;
    do {
        u32 direction = call_object_getFrontDirection_sub_80FDCA4(object).r0;
        u32 panel_x = LD8(object + oBattleObject_PanelX);
        u32 panel_y = LD8(object + oBattleObject_PanelY);
        u32 column = direction * step + panel_x;
        call_object_highlightPanel_sub_80FDCA4(column, panel_y);
        step++;
    } while ((s32)step <= last_step);
}

/* sub_80FDCA4(r0 = last step, r5 = object) -> r1, r3 are left by highlightPanel */
Next sub_80FDCA4(void) {
    highlight_front_panels(R5, (s32)R0);
    RETURN_TO_CALLER();
}

/* ── sub_80FDEC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_getAiDifficultyTier_800FE36_result;
/* register form: generated wrapper: battle_getAiDifficultyTier_800FE36 has no typed C interface yet */
static inline call_battle_getAiDifficultyTier_800FE36_result call_battle_getAiDifficultyTier_800FE36(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAiDifficultyTier_800FE36);
    return (call_battle_getAiDifficultyTier_800FE36_result){ R0 };
}

typedef struct { u32 r0, r4; } call_sub_80FE05C_result;
/* register form: generated wrapper: sub_80FE05C has no typed C interface yet */
static inline call_sub_80FE05C_result call_sub_80FE05C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_80FE05C);
    return (call_sub_80FE05C_result){ R0, R4 };
}

typedef struct { u32 r0, r1, r4, r5, r6; } call_battle_findPlayer_result_sub_80FDEC4;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_sub_80FDEC4 call_battle_findPlayer_sub_80FDEC4(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_sub_80FDEC4){ R0, R1, R4, R5, R6 };
}

typedef struct { u32 r2, r3, r5; bool v; } call_sub_80CAC58_result;
/* register form: generated wrapper: sub_80CAC58 has no typed C interface yet */
static inline call_sub_80CAC58_result call_sub_80CAC58(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80CAC58);
    return (call_sub_80CAC58_result){ R2, R3, R5, OVERFLOW_FLAG() };
}

#define ATTACK_KIND 2            /* argument to both sub_80FE05C and sub_80CAC58 */
#define ATTACK_WORK_OFFSET 0x60  /* work area in the attacker, passed in r7 */

typedef struct {
    u32 packed_panel;     /* PanelX | PanelY << 4 */
    u32 shifted_panel_y;  /* PanelY << 4 */
} PanelRecord;

/* Start an attack aimed at the opposing player, scaled by the AI difficulty
 * tier, then clear one state word and remember the attacker's panel. */
/* register form: the tier (r4) and sub_80FE05C's result (r6) must be live in
 * those registers across calls whose wrappers do not take them, because they
 * are handed on to sub_80CAC58; r4, r6 and r7 are restored afterwards. */
static PanelRecord start_attack_on_opponent(u32 self, u32 r3) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R4 = call_battle_getAiDifficultyTier_800FE36(self).r0;
    R6 = call_sub_80FE05C(ATTACK_KIND, self).r0;

    u32 opponent_alliance = LD8(self + oBattleObject_Alliance) ^ 1;
    call_battle_findPlayer_result_sub_80FDEC4 opponent = call_battle_findPlayer_sub_80FDEC4(opponent_alliance);

    call_sub_80CAC58(opponent.r0, opponent.r1, ATTACK_KIND, r3,
                     opponent.r4, opponent.r5, opponent.r6,
                     self + ATTACK_WORK_OFFSET);

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;

    ST32(self + (oBattleObject_ExtraVars + 4), 0);

    u32 panel_x = LD8(self + oBattleObject_PanelX);
    u32 panel_y = LD8(self + oBattleObject_PanelY);
    PanelRecord record;
    record.shifted_panel_y = panel_y << 4;
    record.packed_panel = panel_x | record.shifted_panel_y;
    ST32(self + (oBattleObject_ExtraVars + 8), record.packed_panel);
    return record;
}

/* sub_80FDEC4(r3, r5 = attacking battle object) -> r0, r1, flags */
Next sub_80FDEC4(void) {
    PanelRecord record = start_attack_on_opponent(R5, R3);
    R0 = record.packed_panel;
    R1 = record.shifted_panel_y;
    SET_FLAGS_ADD(R0, 0);   /* N/Z from the packed panel, carry clear */
    RETURN_TO_CALLER();
}

/* ── sub_80FDEFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result call_GetAIDataUnk0x48Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result){ R0, R3 };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_sub_80FDEFC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* Keep the object's cached panel position in sync with its current panel.
 * ExtraVars+8 holds the cached panel as (y << 4) | x, with x in the low 3 bits.
 * When the panel has moved, the old cache goes to ExtraVars+4 and the
 * current position is written to ExtraVars+8. */
static void update_panel_cache(u32 obj) {
    u32 cached = LD32(obj + oBattleObject_ExtraVars + 8);
    u32 cached_x = cached & 7;
    u32 cached_y = cached >> 4;
    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);

    if (cached_x == panel_x && cached_y == panel_y)
        return;

    ST32(obj + oBattleObject_ExtraVars + 4, cached_x | (cached_y << 4));
    ST32(obj + oBattleObject_ExtraVars + 8, panel_x | (panel_y << 4));
}

/* If the AI data has flag 0x20 set, give the object its UNK_4 flag,
 * then refresh the panel-position cache. */
static void sync_object_panel(u32 obj) {
    if (call_GetAIDataUnk0x48Flag(obj).r0 & 0x20)
        call_object_setFlag1_sub_80FDEFC(OBJECT_FLAGS_UNK_4, obj);

    update_panel_cache(obj);
}

/* sub_80FDEFC(r5 = object), no results */
Next sub_80FDEFC(void) {
    sync_object_panel(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FDF4C ── */
/* sub_80FDF4C: fetch the address of the dword_80FDF5C work area and pass it
 * to sub_800FE28, which does the real work. Its results (r0, r2) are ours. */
Next sub_80FDF4C(void) {
    R0 = A_dword_80FDF5C;
    GUEST_CALL(sub_800FE28);
    RETURN_TO_CALLER();
}

/* ── sub_80FDF60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FDF60;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FDF60 call_sub_800FE28_sub_80FDF60(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FDF60){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FDF60(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* Flag bit tested on the object by object_getFlag. */
#define OBJECT_FLAG_MASK_sub_80FDF60     0xA000u
/* Added to the looked-up base when the flag bit is set. */
#define FLAG_SET_OFFSET      0x3Cu

/* Base comes from sub_800FE28 over the table at A_off_80FDF80. Adds
 * FLAG_SET_OFFSET when the object's flags include OBJECT_FLAG_MASK_sub_80FDF60. */
static u32 offset_by_object_flag(u32 object) {
    u32 base = call_sub_800FE28_sub_80FDF60(A_off_80FDF80, object).r0;
    u32 flags = call_object_getFlag_sub_80FDF60(object);
    if ((flags & OBJECT_FLAG_MASK_sub_80FDF60) != 0)
        base += FLAG_SET_OFFSET;
    return base;
}

/* sub_80FDF60(r5 = object) -> r0 */
Next sub_80FDF60(void) {
    R0 = offset_by_object_flag(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FDF84 ── */
/* sub_80FDF84: calls the helper sub_800FE28 with the constant data table
 * dword_80FDF94 (a single word, 0x02020202) as its argument; the helper's
 * results in r0/r2 are passed straight through to the caller. */
Next sub_80FDF84(void) {
    R0 = A_dword_80FDF94; /* &dword_80FDF94 (== 0x080FDF94, .word 0x02020202) */
    GUEST_CALL(sub_800FE28);
    RETURN_TO_CALLER();
}

/* ── sub_80FDF98 ── */
/* sub_80FDF98: call sub_800FE28 with a pointer to the ROM constant
 * dword_80FDFA8 (word 0x181E242A); returns sub_800FE28's result in r0. */
Next sub_80FDF98(void) {
    R0 = A_dword_80FDFA8;
    GUEST_CALL(sub_800FE28);
    RETURN_TO_CALLER();
}

/* ── sub_80FDFAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FDFAC;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FDFAC call_sub_800FE28_sub_80FDFAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FDFAC){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FDFAC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* Object flag bits that add 0x3C to the value returned by sub_800FE28. */
#define OBJECT_FLAG_MASK_A000_sub_80FDFAC 0xA000u
#define OFFSET_IF_FLAGGED_sub_80FDFAC     0x3Cu

/* Base value from sub_800FE28 (table at A_dword_80FDFCC), plus 0x3C when the
 * object's flags have any bit of 0xA000 set. */
static u32 select_sprite_offset(u32 object) {
    u32 base = call_sub_800FE28_sub_80FDFAC(A_dword_80FDFCC, object).r0;
    u32 flags = call_object_getFlag_sub_80FDFAC(object);

    if ((flags & OBJECT_FLAG_MASK_A000_sub_80FDFAC) != 0)
        base += OFFSET_IF_FLAGGED_sub_80FDFAC;
    return base;
}

/* sub_80FDFAC(r5 = object) -> r0 */
Next sub_80FDFAC(void) {
    R0 = select_sprite_offset(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FDFD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_sub_800FE28_result_sub_80FDFD0;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FDFD0 call_sub_800FE28_sub_80FDFD0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FDFD0){ R0 };
}

/* sub_80FDFD0: hand sub_800FE28 the address of the constant table at
 * dword_80FDFE0 (0x14141414) along with the value already in r5.
 * Inputs arrive in r5; the result is r0 from the callee. */
static u32 run_with_config_table(u32 arg5) {
    return call_sub_800FE28_sub_80FDFD0(A_dword_80FDFE0, arg5).r0;
}

Next sub_80FDFD0(void) {
    R0 = run_with_config_table(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setAIAttackDamage_80FDFE4 ── */
#define AI_TABLE_STRIDE 8
#define AI_DAMAGE_BLOCK_OFFSET 0xA0

/* register form: calls battle_aiGetVersionedTableEntry_800FE12 outside this file, which has no typed C interface yet */
static u32 get_ai_table_entry(u32 entry_addr, u32 table_start, u32 stride) {
    R0 = entry_addr;
    R1 = table_start;
    R2 = stride;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return R0;
}

/* Write the versioned 32-bit damage value (low 16 from damage table, high 16 from
 * modifier table) into the BattleObject's AI attack data block.
 * index: row into the per-version damage tables.
 * battle_obj: pointer to the BattleObject (r5).
 * Returns the damage sub-block pointer, which the original leaves in r3. */
static u32 store_ai_damage(u32 index, u32 battle_obj) {
    u32 dmg_lo = get_ai_table_entry(index * AI_TABLE_STRIDE + A_byte_80FE020,
                                     A_byte_80FE020, AI_TABLE_STRIDE);
    u32 dmg_hi = get_ai_table_entry(index * AI_TABLE_STRIDE + A_byte_80FE044,
                                     A_byte_80FE044, AI_TABLE_STRIDE);
    u32 combined = (dmg_hi << 16) | dmg_lo;

    u32 ai_base = LD32(battle_obj + oBattleObject_AIDataPtr) + AI_DAMAGE_BLOCK_OFFSET;
    ST32(ai_base + oAIAttackVars_Damage, combined);
    return ai_base;
}

/* battle_setAIAttackDamage_80FDFE4(r0 = table index, r5 = BattleObject ptr) -> r3 = damage sub-block ptr; r2 from callee; r4,r6 preserved */
Next battle_setAIAttackDamage_80FDFE4(void) {
    R3 = store_ai_damage(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FE05C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80FE05C;
/* register form: generated wrapper: battle_aiGetVersionedTableEntry_800FE12 has no typed C interface yet */
static inline call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80FE05C call_battle_aiGetVersionedTableEntry_800FE12_sub_80FE05C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return (call_battle_aiGetVersionedTableEntry_800FE12_result_sub_80FE05C){ R0, R2 };
}

/* Each versioned table entry is 8 bytes (the original scales the index by 8). */
#define AI_ENTRY_SIZE 8

/* Looks up the entry for `index` in two parallel tables and packs the results:
 * the first table's full word goes in the low half, the second table's
 * low halfword goes in the high half. */
static u32 ai_lookup_packed(u32 index, u32 mode) {
    u32 first = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FE05C(
        A_byte_80FE090 + index * AI_ENTRY_SIZE, mode).r0;
    u32 second = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FE05C(
        A_byte_80FE0B4 + index * AI_ENTRY_SIZE, mode).r0;
    return (second << 16) | first;
}

/* sub_80FE05C(r0 = index, r5 = mode) -> r0. r4 is saved and restored by the
 * original, so it is left untouched here. */
Next sub_80FE05C(void) {
    R0 = ai_lookup_packed(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchAttackPhase_80FE0D4 ── */
/* Register form: pure jump-table trampoline for AI attack-phase dispatch.
 * The only "computation" is an indexed table load followed by a tail-call to one
 * of four handlers that receive/return all guest registers; no typed C interface
 * can express that flow. */
static void ai_attack_phase_dispatch(u32 r7) {
    u32 index = LD8(r7 + oAIAttackVars_HitElement);
    R0 = index;                                        /* byte the callee may inspect */
    R1 = LD32(A_off_80FE0E8 + index);                  /* Thumb function-pointer from table */

    switch (index) {
    case 0:  GUEST_CALL(sub_80FE0F8);                       break;
    case 4:  GUEST_CALL(sub_80FE130);                       break;
    case 8:  GUEST_CALL(battle_aiAttack_stepGlide_80FE1B4);                       break;
    case 12: GUEST_CALL(battle_aiTickAttackTimer_80FE1FE);  break;
    }

    R7 = r7;   /* original pop {r7,pc} restores the caller's r7 */
}

/* battle_aiDispatchAttackPhase_80FE0D4 – dispatch one of four AI attack-phase handlers by jump table.
 * r7 = AIAttackVars pointer; index byte read from oAIAttackVars_HitElement. */
Next battle_aiDispatchAttackPhase_80FE0D4(void) {
    ai_attack_phase_dispatch(R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FE0F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result_sub_80FE0F8;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_sub_80FE0F8 call_GetAIDataUnk0x48Flag_sub_80FE0F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_sub_80FE0F8){ R0, R3 };
}

typedef struct { u32 r1, r3; } call_SetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result call_SetAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result){ R1, R3 };
}

/* sub_80FE0F8: AI attack step. Chooses the attack element once, sets the
 * AI flag and the animation/step timer on the first pass, then counts the
 * timer down. When the timer runs out, it sets the hit element.
 *
 * The register contract lists only r5 and r7 as inputs, but the path that
 * skips all of the work (element already set, timer still running) returns
 * r1 and r3 unchanged. So r1 and r3 are passed in and handed back on that
 * path. */

#define AI_DATA_UNK48_FLAG 0x20u   /* bit tested and set in the AI data flags */

typedef struct {
    u32 r1;
    u32 r3;
} AttackStepResult_sub_80FE0F8;

/* Sets the hit element for the attack, as the timer-expired path does. */
static void set_hit_element(u32 attack_vars) {
    ST16(attack_vars + oAIAttackVars_HitElement, 4);
}

static AttackStepResult_sub_80FE0F8 attack_element_step(u32 battle_obj, u32 attack_vars,
                                            u32 r1_in, u32 r3_in) {
    AttackStepResult_sub_80FE0F8 out = { r1_in, r3_in };

    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        /* First pass: pick the attack element. */
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);

        call_GetAIDataUnk0x48Flag_result_sub_80FE0F8 got = call_GetAIDataUnk0x48Flag_sub_80FE0F8(battle_obj);
        if (got.r0 & AI_DATA_UNK48_FLAG) {
            /* Flag already set: skip straight to the hit element. */
            out.r1 = AI_DATA_UNK48_FLAG;
            out.r3 = got.r3;
            set_hit_element(attack_vars);
            return out;
        }

        /* Flag clear: set it, start the attack animation and the step timer. */
        call_SetAIDataUnk0x48Flag_result set =
            call_SetAIDataUnk0x48Flag(AI_DATA_UNK48_FLAG, battle_obj);
        ST8(battle_obj + oBattleObject_CurAnim, 8);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0xE);
        out.r1 = set.r1;
        out.r3 = set.r3;
        return out;
    }

    /* Element already chosen: count the step timer down. */
    s32 timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)timer);
    if (timer > 0)
        return out;

    /* Timer expired: set the hit element. */
    set_hit_element(attack_vars);
    return out;
}

/* sub_80FE0F8(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next sub_80FE0F8(void) {
    AttackStepResult_sub_80FE0F8 res = attack_element_step(R5, R7, R1, R3);
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── sub_80FE130 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_sub_80FE130;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80FE130 call_object_canMove_sub_80FE130(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80FE130){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel_sub_80FE130(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

typedef struct { u32 r0, r1, r2; } call_battleObject_panelToPixelOffset_80FE5C0_result;
/* register form: generated wrapper: battleObject_panelToPixelOffset_80FE5C0 has no typed C interface yet */
static inline call_battleObject_panelToPixelOffset_80FE5C0_result call_battleObject_panelToPixelOffset_80FE5C0(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_panelToPixelOffset_80FE5C0);
    return (call_battleObject_panelToPixelOffset_80FE5C0_result){ R0, R1, R2 };
}

typedef struct { u32 r3, r5; } call_battle_aiAttack_stepGlide_80FE1B4_result;
/* register form: generated wrapper: battle_aiAttack_stepGlide_80FE1B4 has no typed C interface yet */
static inline call_battle_aiAttack_stepGlide_80FE1B4_result call_battle_aiAttack_stepGlide_80FE1B4(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_stepGlide_80FE1B4);
    return (call_battle_aiAttack_stepGlide_80FE1B4_result){ R3, R5 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FE130;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FE130 call_object_setFlag1_sub_80FE130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FE130){ R1, R2 };
}

/* Glide a battle object to the panel the AI chooses, then hand it the slide-disable flag.
 * Sets HitElement to 8 on success and to 0xC when no move is possible or no panel is chosen. */

/* Calls the AI's panel-choice callback through its code address.
 * Passes the callback the target object (r0), the two table words (r2, r3) and the scratch
 * value (r6). Returns panel X in r0 and writes panel Y to *panelY. Restores r6 afterwards,
 * because the original function preserves it. */
/* register form: the callback takes its arguments in r0, r2, r3 and r6, and returns
 * panel X in r0 and panel Y in r1; the guest r6 must be saved and restored around the call */
static u32 choose_panel_via_callback(u32 callback, u32 targetObj, u32 tableWord0,
                                     u32 tableWord1, u32 scratch, u32 *panelY) {
    u32 savedR6 = R6;
    R0 = targetObj;
    R2 = tableWord0;
    R3 = tableWord1;
    R6 = scratch;
    GUEST_CALL_ADDR(callback);
    *panelY = R1;
    R6 = savedR6;
    return R0;
}

static void glide_to_chosen_panel(u32 obj, u32 ai) {
    /* Animation 3 is set while the object is handled here */
    ST8(obj + oBattleObject_CurAnim, 3);

    /* Z set: the object cannot move, so take the failure path */
    if (call_object_canMove_sub_80FE130(obj).z) {
        ST16(ai + oAIAttackVars_HitElement, 0xC);
        return;
    }

    /* Pick the two-word table entry for this object's alliance */
    u32 alliance = LD8(obj + oBattleObject_Alliance);
    u32 tableEntry = A_byte_80FE190 + (alliance << 3);
    u32 tableWord0 = LD32(tableEntry);
    u32 tableWord1 = LD32(tableEntry + 4);

    u32 targetObj = LD32(ai + oAIAttackVars_TargetObjectPtr);
    u32 scratch = LD32(ai + oAIAttackVars_ScratchVar);
    u32 callback = LD32(ai + oAIAttackVars_PanelChooseCallback);

    u32 panelY = 0;
    u32 panelX = choose_panel_via_callback(callback, targetObj, tableWord0, tableWord1,
                                           scratch, &panelY);

    /* No panel chosen: take the failure path */
    if (panelX == 0) {
        ST16(ai + oAIAttackVars_HitElement, 0xC);
        return;
    }

    /* Reserve the panel and remember where the object is heading */
    ST8(obj + oBattleObject_FuturePanelX, panelX);
    ST8(obj + oBattleObject_FuturePanelY, panelY);
    call_object_reservePanel_sub_80FE130(panelX, panelY, obj);

    /* Convert the reserved panel to a pixel offset, using the difficulty-tier table */
    panelX = LD8(obj + oBattleObject_FuturePanelX);
    panelY = LD8(obj + oBattleObject_FuturePanelY);
    u32 difficultyTier = LD8(ai + oAIAttackVars_AiDifficultyTier);
    u32 difficultyWord = LD32(A_byte_80FE1A4 + (difficultyTier << 2));
    call_battleObject_panelToPixelOffset_80FE5C0_result offset =
        call_battleObject_panelToPixelOffset_80FE5C0(panelX, panelY, difficultyWord, obj);
    ST32(obj + oBattleObject_XVelocity, offset.r0);
    ST32(obj + oBattleObject_YVelocity, offset.r1);
    ST16(ai + oAIAttackVars_StepTimer, offset.r2);

    /* The glide may change which object register holds, so use the value it returns */
    call_battle_aiAttack_stepGlide_80FE1B4_result glide =
        call_battle_aiAttack_stepGlide_80FE1B4(obj, ai);
    obj = glide.r5;

    call_object_setFlag1_sub_80FE130(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    ST16(ai + oAIAttackVars_HitElement, 8);
}

/* sub_80FE130(r5 = battle object, r7 = AI attack vars); no results to return */
Next sub_80FE130(void) {
    glide_to_chosen_panel(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttack_stepGlide_80FE1B4 ── */
/* register form: calls object_setPanelsFromCoordinates outside this file, which has no typed C interface yet */
static void call_object_setPanelsFromCoordinates(u32 r0_val, u32 r1_val) {
    R0 = r0_val;
    R1 = r1_val;
    GUEST_CALL(object_setPanelsFromCoordinates);
}

/* register form: calls object_updateCollisionPanels outside this file, which has no typed C interface yet */
static void call_object_updateCollisionPanels(void) {
    GUEST_CALL(object_updateCollisionPanels);
}

/* register form: calls object_removePanelReserve outside this file, which has no typed C interface yet */
static void call_object_removePanelReserve(u32 r0_val, u32 r1_val) {
    R0 = r0_val;
    R1 = r1_val;
    GUEST_CALL(object_removePanelReserve);
}

/* register form: calls object_setCoordinatesFromPanels outside this file, which has no typed C interface yet */
static void call_object_setCoordinatesFromPanels(void) {
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: calls object_setCollisionPanelsToCurrent outside this file, which has no typed C interface yet */
static void call_object_setCollisionPanelsToCurrent(void) {
    GUEST_CALL(object_setCollisionPanelsToCurrent);
}

/* register form: calls object_clearFlag outside this file, which has no typed C interface yet */
static void call_object_clearFlag(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_clearFlag);
}

/* register form: calls object_setFlag1 outside this file, which has no typed C interface yet */
static void call_object_setFlag1(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_setFlag1);
}

typedef struct {
    u32 r0;
    u32 add_a;
    u32 add_b;
} MotionStepResult;

/* Advance the battle object by its velocity, refresh its panels, and count
 * down the in-flight move timer (Unk_10). While the timer stays non-negative
 * the object is still gliding (early return). Once it underflows the move
 * commits: the future panel becomes the current panel, reservations are
 * released, coordinates and collision panels are recomputed, the post-move
 * flag bits are updated, and the attack state machine advances to substate
 * 0x0C.
 *
 * Returns r0 plus ADD operands that reproduce the terminal flag pattern:
 *   - early return: `subs r0, #1` -> ADD(orig_timer, 0xFFFFFFFF) (same NZCV,
 *     since ADD(a,-1) is arithmetically SUB(a,1) and the carry/overflow
 *     agree for non-zero a);
 *   - fall-through: terminal flags are N=Z=C=V=0 (LSL sets C=0, nothing else
 *     touches flags before return) -> ADD(1, 0). */
static MotionStepResult step_battle_object_motion(u32 object, u32 ai_vars) {
    u32 x = LD32(object + oBattleObject_X);
    u32 y = LD32(object + oBattleObject_Y);
    u32 vx = LD32(object + oBattleObject_XVelocity);
    u32 vy = LD32(object + oBattleObject_YVelocity);

    ST32(object + oBattleObject_X, x + vx);
    ST32(object + oBattleObject_Y, y + vy);

    /* Original passes r0 = y+vy and r1 = vy into object_setPanelsFromCoordinates. */
    call_object_setPanelsFromCoordinates(y + vy, vy);
    call_object_updateCollisionPanels();

    u32 orig_timer = (u32)LD16(ai_vars + oAIAttackVars_StepTimer);
    u32 timer = orig_timer - 1u;
    ST16(ai_vars + oAIAttackVars_StepTimer, (u16)timer);

    if ((s32)timer >= 0) {
        /* Still gliding. Emulate `subs r0, #1` via ADD(orig_timer, -1). */
        return (MotionStepResult){ timer, orig_timer, 0xFFFFFFFFu };
    }

    /* Landing: future panel becomes the current panel. */
    u8 fx = LD8(object + oBattleObject_FuturePanelX);
    u8 fy = LD8(object + oBattleObject_FuturePanelY);
    ST8(object + oBattleObject_PanelX, fx);
    ST8(object + oBattleObject_PanelY, fy);

    /* Original passes r0 = fx and r1 = fy into object_removePanelReserve. */
    call_object_removePanelReserve(fx, fy);
    call_object_setCoordinatesFromPanels();
    call_object_setCollisionPanelsToCurrent();

    /* End-of-move cleanup + transition to the next attack substate. */
    call_object_clearFlag(0x40);
    call_object_setFlag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT);

    u32 next_state = 0x0C;
    ST16(ai_vars + oAIAttackVars_HitElement, (u16)next_state);

    /* Terminal flags on fall-through: N=Z=C=V=0. ADD(1,0) yields exactly that. */
    return (MotionStepResult){ next_state, 1u, 0u };
}

Next battle_aiAttack_stepGlide_80FE1B4(void) {
    MotionStepResult s = step_battle_object_motion(R5, R7);
    R0 = s.r0;
    SET_FLAGS_ADD(s.add_a, s.add_b);
    RETURN_TO_CALLER();
}

/* ── battle_aiTickAttackTimer_80FE1FE ── */
/* battle_aiTickAttackTimer_80FE1FE: AI attack driver for one oAIAttackVars block (r7).
 *
 * The byte at offset oAIAttackVars_AttackElement (offset 1) is the attack's armed
 * flag:
 *  - 0: the attack hasn't been started yet. Arm it: store 4 into the flag
 *       and copy the attack's charge time (Unk_18) into the countdown Unk_10.
 *  - nonzero: count Unk_10 down by one; once it drops to zero (or wraps),
 *       call object_exitAttackState_801171C to actually perform the attack.
 *
 * The caller inspects r0 and the nz/c/v flags afterwards, so they are left
 * exactly as the original instruction stream leaves them; r5/r6/r7 pass
 * through untouched. */
Next battle_aiTickAttackTimer_80FE1FE(void) {
    if (LD8(R7 + 1) == 0) {
        /* start-up: arm the attack and load its countdown */
        ST8(R7 + 1, 4);
        u32 timer = LD16(R7 + oAIAttackVars_AttackDuration);
        ST16(R7 + oAIAttackVars_StepTimer, timer);
        SET_FLAGS_NZ(4);        /* flags of the original's `mov r0,#4` */
        R0 = timer;             /* r0 ends holding the value written to Unk_10 */
    } else {
        /* armed: tick the countdown */
        u32 left = LD16(R7 + oAIAttackVars_StepTimer);
        u32 timer = left - 1;
        ST16(R7 + oAIAttackVars_StepTimer, timer);
        SET_FLAGS_CMP(left, 1); /* flags of the original's `subs r0,#1` */
        R0 = timer;
        if ((s32)timer <= 0)    /* bgt not taken: countdown expired */
            GUEST_CALL(object_exitAttackState_801171C);
    }
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackPhaseDispatch_80FE21E ── */
/* register form: calls sub_80FE240, AI attack phase 0 handler */
static void call_attack_phase0(u32 state, u32 entry, u32 vars) {
    R0 = state; R1 = entry; R7 = vars;
    GUEST_CALL(sub_80FE240);
    R7 = vars;                       /* original restores r7 via pop {r7,pc} */
}

/* register form: calls battle_aiAttackWindupTick_80FE284, AI attack phase 1 handler */
static void call_attack_phase1(u32 state, u32 entry, u32 vars) {
    R0 = state; R1 = entry; R7 = vars;
    GUEST_CALL(battle_aiAttackWindupTick_80FE284);
    R7 = vars;
}

/* register form: calls ai_stepAttackSpawnNext, AI attack phase 2 handler */
static void call_attack_phase2(u32 state, u32 entry, u32 vars) {
    R0 = state; R1 = entry; R7 = vars;
    GUEST_CALL(ai_stepAttackSpawnNext);
    R7 = vars;
}

/* register form: calls battle_aiAttackCountdownTick_80FE30C, AI attack phase 3 handler */
static void call_attack_phase3(u32 state, u32 entry, u32 vars) {
    R0 = state; R1 = entry; R7 = vars;
    GUEST_CALL(battle_aiAttackCountdownTick_80FE30C);
    R7 = vars;
}

/* Tail-dispatch to the current AI attack phase handler.
 * The state byte at [vars+oAIAttackVars_HitElement] is the table offset (0,4,8,12);
 * it indexes off_80FE230 to pick one of four handlers, each receiving the state
 * in r0 and its own entry address in r1. */
static void ai_attack_dispatch_sub_80FE21E(u32 vars) {
    u32 state = LD8(vars + oAIAttackVars_HitElement);
    u32 entry = LD32(A_off_80FE230 + state);

    switch (state) {
        case 0:  call_attack_phase0(state, entry, vars); break;
        case 4:  call_attack_phase1(state, entry, vars); break;
        case 8:  call_attack_phase2(state, entry, vars); break;
        case 12: call_attack_phase3(state, entry, vars); break;
        default: break;
    }
}

Next battle_aiAttackPhaseDispatch_80FE21E(void) {
    ai_attack_dispatch_sub_80FE21E(R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FE240 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result_sub_80FE240;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_sub_80FE240 call_GetAIDataUnk0x48Flag_sub_80FE240(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_sub_80FE240){ R0, R3 };
}

typedef struct { u32 r1, r3; } call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){ R1, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80FE240;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80FE240 call_PlaySoundEffect_sub_80FE240(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80FE240){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80FE240: per-frame attack-step logic for the AI.
 *  - If the attack has already started (AttackElement set), count the step timer
 *    down. When it runs out, mark HitElement.
 *  - Otherwise start the attack: reset the target panel, then check the unk48 ready
 *    bit. If it is clear, mark HitElement and stop. If it is set, clear it, play the
 *    start animation and sound, and arm the step timer.
 * Returns the value r1 holds on exit. */

/* Note: the disassembly stores HitElement with `strh r0, [r7,#oAIAttackVars_HitElement]`.
 * The machine-translated C wrote to offset 0 of r7 instead. This port follows the
 * disassembly. */

#define AI_UNK48_FLAG_MASK        0x20u  /* bit tested and cleared in GetAIDataUnk0x48Flag */
#define AI_ATTACK_ELEMENT_START   4      /* value stored for AttackElement and HitElement */
#define AI_START_ANIM             7      /* CurAnim set when the attack starts */
#define AI_START_SOUND            0xE1   /* sound effect played when the attack starts */
#define AI_STEP_TIMER_START       0x13   /* frames until the attack step expires */

static u32 ai_attack_step_sub_80FE240(u32 attackVars, u32 battleObj, u32 r1, u32 r2) {
    if (LD8(attackVars + oAIAttackVars_AttackElement) != 0) {
        /* Attack already running: count down the step timer. */
        s32 timer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
        ST16(attackVars + oAIAttackVars_StepTimer, (u16)timer);
        if (timer <= 0)
            ST16(attackVars + oAIAttackVars_HitElement, AI_ATTACK_ELEMENT_START);
        return r1;
    }

    /* Attack not started yet: reset the target panel and mark the attack as started. */
    ST8(attackVars + oAIAttackVars_AttackElement, AI_ATTACK_ELEMENT_START);
    ST8(attackVars + oAIAttackVars_TargetPanelX, 0);
    ST8(attackVars + oAIAttackVars_TargetPanelY, 0);

    u32 unk48 = call_GetAIDataUnk0x48Flag_sub_80FE240(battleObj).r0;
    if ((unk48 & AI_UNK48_FLAG_MASK) == 0) {
        /* Ready bit not set: nothing to start. r1 still holds the mask from the test. */
        ST16(attackVars + oAIAttackVars_HitElement, AI_ATTACK_ELEMENT_START);
        return AI_UNK48_FLAG_MASK;
    }

    /* Ready bit set: consume it and start the attack. */
    call_ClearAIDataUnk0x48Flag_result cleared =
        call_ClearAIDataUnk0x48Flag(AI_UNK48_FLAG_MASK, battleObj);
    ST8(battleObj + oBattleObject_CurAnim, AI_START_ANIM);
    call_PlaySoundEffect_sub_80FE240(AI_START_SOUND, r2);
    ST16(attackVars + oAIAttackVars_StepTimer, AI_STEP_TIMER_START);
    return cleared.r1;
}

/* sub_80FE240(r1 = unused on entry, r2, r5 = battle object, r7 = attack vars) -> r1 */
Next sub_80FE240(void) {
    R1 = ai_attack_step_sub_80FE240(R7, R5, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupTick_80FE284 ── */
/* battle_aiAttackWindupTick_80FE284: AI attack state machine tick.
 * r5 = battle object, r7 = AI attack vars.
 * If the AI is idle (Unk_01 == 0), switch it to its wind-up state (Unk_01 = 4),
 * reset the object animation and start a 30-frame countdown.
 * Otherwise tick the countdown; when it expires, enter the attack state
 * (Unk_00 = 8).
 * Leaves R0 and the NZCV flags as the original's last flag-setting
 * instruction does. */
Next battle_aiAttackWindupTick_80FE284(void) {
    if (LD8(R7 + 1 /* oAIAttackVars_AttackElement */) == 0) {
        /* Begin the wind-up phase. */
        ST8(R7 + 1 /* oAIAttackVars_AttackElement */, 4);
        ST8(R5 + oBattleObject_CurAnim, 0);
        R0 = 0x1E;
        ST16(R7 + oAIAttackVars_StepTimer, R0);
        SET_FLAGS_NZ(R0);
    } else {
        /* Count the wind-up timer down; once it hits zero, attack. */
        u32 remaining = LD16(R7 + oAIAttackVars_StepTimer);
        u32 left = remaining - 1;
        ST16(R7 + oAIAttackVars_StepTimer, left);
        SET_FLAGS_CMP(remaining, 1);
        if ((s32)left > 0) {
            R0 = left;
            RETURN_TO_CALLER();
        }
        R0 = 8;
        ST16(R7 /* oAIAttackVars_HitElement */, R0);
        SET_FLAGS_NZ(R0);
    }
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCountdownTick_80FE30C ── */
/* Countdown phase: when first entered, copy Unk_18 to Unk_10 and start the timer.
 * Each subsequent tick decrements Unk_10; when it reaches zero, clear the attack
 * animation and exit the attack state.
 * r7 = AI attack vars pointer, r5 = battle object pointer. */
static void ai_attack_countdown_tick(u32 battle_object, u32 ai_attack_vars) {
    u8 phase = LD8(ai_attack_vars + oAIAttackVars_AttackElement);
    if (phase == 0) {
        ST8(ai_attack_vars + oAIAttackVars_AttackElement, 4);
        ST16(ai_attack_vars + oAIAttackVars_StepTimer,
             LD16(ai_attack_vars + oAIAttackVars_AttackDuration));
        return;
    }
    u32 timer = LD16(ai_attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(ai_attack_vars + oAIAttackVars_StepTimer, (u16)timer);
    if ((s32)timer > 0)
        return;
    ST8(battle_object + oBattleObject_CurAnim, 0);
    /* register form: calls object_exitAttackState outside this file, which has no typed C interface yet */
    GUEST_CALL(object_exitAttackState);
}

Next battle_aiAttackCountdownTick_80FE30C(void) {
    ai_attack_countdown_tick(R5, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80FE330 ── */
/* Call one per-element attack step through its code address. The step receives the
 * table offset in r0 and its own address in r1, as the original leaves them.
 * register form: the call goes through a code address, and r7 (the attack vars
 * pointer) must survive the step because the original saves and restores it. */
static void call_element_step(u32 tableOffset, u32 step) {
    u32 attackVars = R7;

    R0 = tableOffset;
    R1 = step;
    GUEST_CALL_ADDR(step);
    R7 = attackVars;
}

/* Run the attack step that matches the attack's hit element. The table at
 * off_80FE344 holds, in order: wood windup, charge shake, DiveMan wave and
 * attack-state timer steps. HitElement is used directly as a byte offset into it. */
static void run_hit_element_step(u32 attackVars) {
    u32 tableOffset = LD8(attackVars + oAIAttackVars_HitElement);
    u32 step = LD32(A_off_80FE344 + tableOffset);

    call_element_step(tableOffset, step);
}

/* sub_80FE330(r7 = AI attack vars); the other registers pass through to the step */
Next sub_80FE330(void) {
    run_hit_element_step(R7);
    RETURN_TO_CALLER();
}

/* ── ai_chargeShakeUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result call_camera_initShakeEffect_80302a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result){ R2 };
}

typedef struct { u32 r1, r5, r7; } call_battle_highlightTargetColumns_result;
/* register form: generated wrapper: battle_highlightTargetColumns has no typed C interface yet */
static inline call_battle_highlightTargetColumns_result call_battle_highlightTargetColumns(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_highlightTargetColumns);
    return (call_battle_highlightTargetColumns_result){ R1, R5, R7 };
}

/* ai_chargeShakeUpdate (0x080fe394): drives one frame of the charge/shake attack animation.
 * Initializes the animation on first call, then each frame ticks the camera shake countdown,
 * occasionally re-rolls the battle state via battle_highlightTargetColumns, and advances to
 * the next animation phase when the duration expires. */
static void ai_charge_shake_update(u32 battle_obj, u32 ai_vars) {
    if (LD8(ai_vars + oAIAttackVars_AttackElement) == 0) {
        /* First entry: initialize the attack animation state. */
        ST8(ai_vars + oAIAttackVars_AttackElement, 4);
        ST8(battle_obj + oBattleObject_CurAnim, 4);
        ST16(ai_vars + oAIAttackVars_StepTimer, LD8(ai_vars + oAIAttackVars_AttackBoost2));
        ST8(ai_vars + oAIAttackVars_TimerOrCycles, 0);
        call_camera_initShakeEffect_80302a8(0, 0xA);
        ST16(ai_vars + oAIAttackVars_ChargeCycles, 0xA);
        return;
    }

    /* Decrement shake cycle counter; restart shake effect when expired. */
    u32 shake = LD16(ai_vars + oAIAttackVars_ChargeCycles) - 1;
    ST16(ai_vars + oAIAttackVars_ChargeCycles, shake);
    if ((s32)shake <= 0) {
        call_camera_initShakeEffect_80302a8(0, 0xA);
        ST16(ai_vars + oAIAttackVars_ChargeCycles, 0xA);
    }

    /* Increment step counter; re-roll target columns unless bit 2 of the value is set
     * (the original does lsr #3 and skips the call on carry). */
    u32 step = (u32)(LD8(ai_vars + oAIAttackVars_TimerOrCycles) + 1);
    ST8(ai_vars + oAIAttackVars_TimerOrCycles, step);
    if (((step >> 2) & 1) == 0)
        call_battle_highlightTargetColumns(battle_obj);

    /* Countdown animation duration; advance to next phase when finished. */
    u32 ticks = LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
    ST16(ai_vars + oAIAttackVars_StepTimer, ticks);
    if ((s32)ticks <= 0)
        ST16(ai_vars + oAIAttackVars_HitElement, 8);
}

/* ai_chargeShakeUpdate(r5 = battle obj, r7 = AI attack vars, r10, lr) -> r1, r5 (via callee wrappers) */
Next ai_chargeShakeUpdate(void) {
    ai_charge_shake_update(R5, R7);
    RETURN_TO_CALLER();
}

/* ── aiAttackDispatchHandler_80FE452 ── */
/* aiAttackDispatchHandler_80FE452: AI attack command dispatcher.
 *
 * r7 points to the AI attack state block. The byte at offset 0
 * (oAIAttackVars_HitElement) indexes the handler table at off_80FE464:
 *     entry 0 -> ai_stageWoodAttackHit
 *     entry 1 -> aiAttackState_tickTimer_sub_80FE4AC
 * Note the original indexes with the raw byte (ldr r1, [r1, r0]), so a
 * selector of 4 selects the second entry; in practice the field only ever
 * holds one of those two values.
 *
 * The handler is entered with r0 = selector byte and r1 = the table word
 * that was jumped through (the original never clears r1 after the load),
 * so both are set explicitly here. The call runs, returns to this wrapper,
 * and this function then returns to its own caller with r7 restored
 * (push/pop {r7} in the original). Everything else, including the flags,
 * passes through the handler untouched. */
Next aiAttackDispatchHandler_80FE452(void) {
    u32 saved_r7 = R7;                   /* push {r7,lr}: the tick-timer handler changes r7 */
    u32 selector = LD8(R7);              /* byte at oAIAttackVars_HitElement (offset 0) */

    R0 = selector;
    if (selector == 0) {
        R1 = LD32(A_off_80FE464);        /* .word ai_stageWoodAttackHit+1 */
        GUEST_CALL(ai_stageWoodAttackHit);
    } else {
        R1 = LD32(A_off_80FE464 + 4);    /* .word aiAttackState_tickTimer_sub_80FE4AC+1 */
        GUEST_CALL(aiAttackState_tickTimer_sub_80FE4AC);
    }

    R7 = saved_r7;                       /* pop {r7,pc} */
    RETURN_TO_CALLER();
}

/* ── aiAttackState_tickTimer_sub_80FE4AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_aiAttackState_tickTimer_sub_80FE4AC;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_aiAttackState_tickTimer_sub_80FE4AC call_object_exitAttackState_aiAttackState_tickTimer_sub_80FE4AC(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_aiAttackState_tickTimer_sub_80FE4AC){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* aiAttackState_tickTimer_sub_80FE4AC: 080FE4AC-080FE4D0 THUMB, bn6f asm31.s:157398
 *
 * AI attack-state tick. If the attack has not started yet (element == 0), mark it
 * started, clear the object's animation, and load the step timer from the attack's
 * duration. Otherwise count the step timer down, and when it reaches zero or below,
 * exit the attack state.
 */
static void tick_attack_timer(u32 object, u32 r6, u32 attackVars) {
    u8 element = LD8(attackVars + oAIAttackVars_AttackElement);

    if (element == 0) {
        /* Start the attack: mark the element as active, reset the animation,
         * and load the step timer from the attack's duration. */
        ST8(attackVars + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 0);
        u16 duration = LD16(attackVars + oAIAttackVars_AttackDuration);
        ST16(attackVars + oAIAttackVars_StepTimer, duration);
        return;
    }

    /* Count the step timer down by one. The original compares the 32-bit result
     * as signed, so keep it signed here. */
    u16 timer = LD16(attackVars + oAIAttackVars_StepTimer);
    s32 remaining = (s32)timer - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)remaining);

    if (remaining > 0)
        return;

    /* Timer expired: leave the attack state. */
    call_object_exitAttackState_aiAttackState_tickTimer_sub_80FE4AC(object, r6, attackVars);
}

/* aiAttackState_tickTimer_sub_80FE4AC(r5 = object, r6, r7 = attack vars) */
Next aiAttackState_tickTimer_sub_80FE4AC(void) {
    tick_attack_timer(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_pickAdjacentPanel_80FE4D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5; bool c, v; } call_object_checkPanelParameters_result_battle_pickAdjacentPanel_80FE4D0;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_pickAdjacentPanel_80FE4D0 call_object_checkPanelParameters_battle_pickAdjacentPanel_80FE4D0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_pickAdjacentPanel_80FE4D0){ R0, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_battle_pickAdjacentPanel_80FE4D0;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_pickAdjacentPanel_80FE4D0 call_GetPositiveSignedRNG_battle_pickAdjacentPanel_80FE4D0(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_pickAdjacentPanel_80FE4D0){ R0, R2, R3, R7 };
}

/* Panel pick result: r0 = column, r1 = row. */
typedef struct {
    u32 r0;
    u32 r1;
} PanelPick_battle_pickAdjacentPanel_80FE4D0;

/* Adjacent-panel offsets in search order: left, up, right, down (dx, dy). */
static const s8 kAdjacentOffsets[4][2] = {
    {-1, 0}, {0, -1}, {1, 0}, {0, 1},
};

/* Packs a panel into one byte: row in bits 4 and up, column in bits 0-2. */
static u8 packPanel(u32 column, u32 row) {
    return (u8)(column | (row << 4));
}

static PanelPick_battle_pickAdjacentPanel_80FE4D0 unpackPanel(u8 packed) {
    PanelPick_battle_pickAdjacentPanel_80FE4D0 panel;
    panel.r0 = packed & 7;
    panel.r1 = packed >> 4;
    return panel;
}

/* register form: BIOS Div (SWI 6): r0 = numerator, r1 = denominator; returns the quotient in r0.
 * The BIOS also leaves r3 = |quotient|, which the register state carries forward as in the original. */
static u32 bios_Div_quotient(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Random index in [0, count). Remainder has the sign of the dividend, as the BIOS Div does. */
static u32 random_index(u32 count) {
    u32 rng = call_GetPositiveSignedRNG_battle_pickAdjacentPanel_80FE4D0().r0;
    u32 quotient = bios_Div_quotient(rng, count);
    s32 remainder = (s32)rng - (s32)quotient * (s32)count;
    return (u32)remainder;
}

static PanelPick_battle_pickAdjacentPanel_80FE4D0 pickAdjacentPanel(u32 ownerPtr, u32 battleObj, u32 panelArg2, u32 panelArg3, u32 startPacked) {
    u32 startColumn = startPacked & 7;
    u32 startRow = startPacked >> 4;
    u8 offRowPicks[4];
    u8 sameRowPicks[4];
    u32 offRowCount = 0;
    u32 sameRowCount = 0;
    u32 dir;

    /* Collect valid neighbours, split by whether they share the owner's reserved row (+0x13). */
    for (dir = 0; dir < 4; dir++) {
        u32 column = LD8(battleObj + oBattleObject_PanelX) + (u32)(s32)kAdjacentOffsets[dir][0];
        u32 row = LD8(battleObj + oBattleObject_PanelY) + (u32)(s32)kAdjacentOffsets[dir][1];

        if (call_object_checkPanelParameters_battle_pickAdjacentPanel_80FE4D0(column, row, panelArg2, panelArg3).r0 == 0)
            continue;                       /* not a valid panel */
        if (column == startColumn && row == startRow)
            continue;                       /* the start panel itself */

        if (row == LD8(ownerPtr + 0x13))
            sameRowPicks[sameRowCount++] = packPanel(column, row);
        else
            offRowPicks[offRowCount++] = packPanel(column, row);
    }

    /* Prefer a random pick from the other-row list, then the same-row list. */
    if (offRowCount != 0)
        return unpackPanel(offRowPicks[random_index(offRowCount)]);
    if (sameRowCount != 0)
        return unpackPanel(sameRowPicks[random_index(sameRowCount)]);

    /* No neighbour: fall back to the start panel if it is valid, else column 0. */
    if (call_object_checkPanelParameters_battle_pickAdjacentPanel_80FE4D0(startColumn, startRow, panelArg2, panelArg3).r0 != 0) {
        PanelPick_battle_pickAdjacentPanel_80FE4D0 start;
        start.r0 = startColumn;
        start.r1 = startRow;
        return start;
    }
    {
        PanelPick_battle_pickAdjacentPanel_80FE4D0 none;
        none.r0 = 0;
        none.r1 = startRow;
        return none;
    }
}

/* sub_80FE4D0(r0 = owner, r2, r3, r5 = battle object, r6 = packed start panel) -> r0 = column, r1 = row */
Next battle_pickAdjacentPanel_80FE4D0(void) {
    PanelPick_battle_pickAdjacentPanel_80FE4D0 panel = pickAdjacentPanel(R0, R5, R2, R3, R6);
    R0 = panel.r0;
    R1 = panel.r1;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelToPixelOffset_80FE5C0 ── */
/* register form: BIOS SVC 6: scale (R0) by fixed-point count (R1). Returns R0. */
static u32 bios_svc6_scale(u32 scale, u32 count) {
    R0 = scale;
    R1 = count;
    swi_call(6);
    return R0;
}

/* Pick the X or Y delta, multiply by the input multiplier, scale, then invoke
 * the BIOS scale helper. Returns the four output registers the original writes. */
static void panel_to_pixel_offset(u32 in_r0, u32 in_r1, u32 in_r2, u32 obj_addr,
                                  u32 *out_r0, u32 *out_r1, u32 *out_r2, u32 *out_r3) {
    u32 r0_val, r1_val, scale;

    if (in_r0 != LD8(obj_addr + oBattleObject_PanelX)) {
        /* X mismatch path: X-delta scaled by in_r2, Y zero, scale 0x00280000. */
        r0_val = (in_r0 - LD8(obj_addr + oBattleObject_PanelX)) * in_r2;
        r1_val = 0;
        scale  = 0x28u << 16;
    } else {
        /* X match path: load PanelY, Y-delta scaled by in_r2, X zero, scale 0x00180000. */
        r1_val = (in_r1 - LD8(obj_addr + oBattleObject_PanelY)) * in_r2;
        r0_val = 0;
        scale  = 0x18u << 16;
    }

    /* The original sets up r0/r1, then overwrites them with the SVC inputs/clears,
     * runs SVC 6, captures the result in r2, restores r0/r1 from the saved pair,
     * and pops PC. r3 keeps the pre-SVC `mov r0,r3` value of the scale all the way
     * out (it is never overwritten after the branch setup). */
    *out_r0 = r0_val;
    *out_r1 = r1_val;
    *out_r3 = scale;
    *out_r2 = bios_svc6_scale(scale, in_r2);
}

Next battleObject_panelToPixelOffset_80FE5C0(void) {
    u32 in_r0 = R0, in_r1 = R1, in_r2 = R2, in_r5 = R5;
    u32 out_r0, out_r1, out_r2, out_r3;

    panel_to_pixel_offset(in_r0, in_r1, in_r2, in_r5,
                          &out_r0, &out_r1, &out_r2, &out_r3);

    R0 = out_r0;
    R1 = out_r1;
    R2 = out_r2;
    R3 = out_r3;
    RETURN_TO_CALLER();
}

/* ── nav_pickAdjacentPanel_80FE5EE ── */
/* register form: calls object_checkPanelParameters outside this file,
 * which has no typed C interface yet */
static u32 check_panel(u32 x, u32 y, u32 b1, u32 b2) {
    R0 = x; R1 = y; R2 = b1; R3 = b2;
    GUEST_CALL(object_checkPanelParameters);
    return R0;
}

/* register form: calls object_getPanelsIgnoreRowFiltered outside this file,
 * which has no typed C interface yet; r7 = candidate buffer, callee may clobber it */
static void get_panels_filtered(u32 x, u32 y, u32 b1, u32 b2, u32 buf,
                                u32 *out_count, u32 *out_r1) {
    u32 saved_r7 = R7;
    R0 = x; R1 = y; R2 = b1; R3 = b2; R7 = buf;
    GUEST_CALL(object_getPanelsIgnoreRowFiltered);
    *out_count = R0;
    *out_r1 = R1;
    R7 = saved_r7;
}

/* register form: calls GetPositiveSignedRNG outside this file,
 * which has no typed C interface yet */
static u32 positive_rng(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return R0;
}

/* register form: calls swi_call(6) (ARM_DivMod) for BIOS; returns remainder */
static u32 divmod_remainder(u32 dividend, u32 divisor) {
    R0 = dividend; R1 = divisor;
    swi_call(6);
    return R1;
}

/* Alliance-boundary table: each entry is two u32s at byte_80FE6B8 + alliance*8 */
#define oPanel_XCoord      0x12
#define oPanel_YCoord      0x13

/* Cardinal directions: left, up, right, down (s8 dx/dy pairs from byte_80FE6AC) */
static const s8 NEIGHBOR_DX[4] = {-1,  0,  1,  0};
static const s8 NEIGHBOR_DY[4] = { 0, -1,  0,  1};

/* Select a random walkable panel adjacent to the current tile.
 * Returns the chosen (x, y) packed into *out_x, *out_y.
 * On the fallback-empty path, *out_x = 0 and *out_y carries the callee's r1. */
static void select_panel(u32 target_x, u32 target_y, u32 panel_ptr, u32 battle_obj,
                         u32 *out_x, u32 *out_y) {
    u32 panel_x = LD8(panel_ptr + oPanel_XCoord);
    u32 panel_y = LD8(panel_ptr + oPanel_YCoord);

    u32 alliance = LD8(battle_obj + oBattleObject_Alliance);
    u32 table = A_byte_80FE6B8 + (alliance << 3);
    u32 bound1 = LD32(table);
    u32 bound2 = LD32(table + 4);

    /* register form: stack buffer whose guest address is passed to callees (r7) */
    SP -= 0x30;
    u32 buf = SP + 0x18;

    /* If the target tile differs from the current one, verify the current
     * panel is still passable; if so, stay here. */
    if (target_x != panel_x || target_y != panel_y) {
        if (check_panel(panel_x, panel_y, bound1, bound2) != 0) {
            *out_x = panel_x;
            *out_y = panel_y;
            SP += 0x30;
            return;
        }
    }

    /* Collect up to 4 valid cardinal neighbours into the candidate buffer */
    u32 count = 0;
    for (u32 dir = 0; dir < 4; dir++) {
        u32 nx = (u32)((s32)NEIGHBOR_DX[dir] + (s32)panel_x);
        u32 ny = (u32)((s32)NEIGHBOR_DY[dir] + (s32)panel_y);

        /* Skip if this neighbour is the destination (no need to walk there) */
        if (nx == target_x && ny == target_y)
            continue;

        if (check_panel(nx, ny, bound1, bound2) == 0)
            continue;

        /* Pack: low 5 bits = x, upper bits = y (y shifted left 4) */
        ST8(buf + count, nx | (ny << 4));
        count++;
    }

    /* Fallback: ask the row-filtered panel list when no neighbour qualified */
    if (count == 0) {
        u32 callee_r1;
        /* r1 is panel_y + 1, carried from the last loop iteration (dir 3, dy +1) */
        count = 0;
        get_panels_filtered(target_x, panel_y + 1, bound1, bound2, buf,
                            &count, &callee_r1);
        if (count == 0) {
            /* No valid panels at all; return (0, callee_r1) matching the original */
            *out_x = 0;
            *out_y = callee_r1;
            SP += 0x30;
            return;
        }
    }

    /* Randomly select one candidate: index = RNG % count */
    u32 rng = positive_rng();
    u32 idx = divmod_remainder(rng, count);

    u32 packed = LD8(buf + idx);
    *out_x = (packed << 29) >> 29;   /* packed & 7 – low bits of x */
    *out_y = packed >> 4;

    SP += 0x30;
}

/* nav_pickAdjacentPanel_80FE5EE(r0=target_x, r1=target_y, r2=panel_ptr, r5=battle_obj) -> r0,r1
 * Outputs r3, r5, r7: r3 is left by callees/SWI; r5 and r7 are preserved. */
Next nav_pickAdjacentPanel_80FE5EE(void) {
    u32 x, y;
    select_panel(R0, R1, R2, R5, &x, &y);
    R0 = x;
    R1 = y;
    RETURN_TO_CALLER();
}

/* ── battle_highlightTargetColumns ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_getClosestPanelMatchingRowFiltered_result_battle_highlightTargetColumns;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result_battle_highlightTargetColumns call_object_getClosestPanelMatchingRowFiltered_battle_highlightTargetColumns(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result_battle_highlightTargetColumns){ R0, R1, R2, R3, R4, R5 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_battle_highlightTargetColumns;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_highlightTargetColumns call_object_checkPanelParameters_battle_highlightTargetColumns(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_highlightTargetColumns){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4; } call_object_highlightPanelRegion_result_battle_highlightTargetColumns;
/* register form: generated wrapper: object_highlightPanelRegion has no typed C interface yet */
static inline call_object_highlightPanelRegion_result_battle_highlightTargetColumns call_object_highlightPanelRegion_battle_highlightTargetColumns(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelRegion);
    return (call_object_highlightPanelRegion_result_battle_highlightTargetColumns){ R1, R2, R3, R4 };
}

/* Per-alliance filter masks for object_getClosestPanelMatchingRowFiltered (8 bytes each). */
#define CLOSEST_PANEL_FILTERS   A_byte_80FE780
/* Per-alliance panel parameters for object_checkPanelParameters (8 bytes each). */
#define CHECK_PANEL_PARAMS      A_byte_80FE794

#define FIRST_ROW 1
#define LAST_ROW  3

/* For each battlefield row, find the closest matching panel for this object's side.
 * If that panel passes the parameter check, highlight a region there.
 * Returns the r1 the original leaves behind after the last row: the panel's r1
 * (restored after the check), or object_highlightPanelRegion's r1 if it ran. */
static u32 highlight_target_columns(u32 object) {
    u32 last_r1 = 0;
    for (u32 row = FIRST_ROW; row <= LAST_ROW; row++) {
        u32 alliance = LD8(object + oBattleObject_Alliance);
        u32 filters = CLOSEST_PANEL_FILTERS + alliance * 8;
        call_object_getClosestPanelMatchingRowFiltered_result_battle_highlightTargetColumns panel =
            call_object_getClosestPanelMatchingRowFiltered_battle_highlightTargetColumns(alliance, row,
                                                           LD32(filters), LD32(filters + 4));
        last_r1 = panel.r1;
        if (panel.r0 == 0)
            continue;                       /* no panel found in this row */

        alliance = LD8(object + oBattleObject_Alliance);
        u32 params = CHECK_PANEL_PARAMS + alliance * 8;
        if (call_object_checkPanelParameters_battle_highlightTargetColumns(panel.r0, panel.r1,
                                             LD32(params), LD32(params + 4)).r0 == 0)
            continue;                       /* panel rejected (r1 restored from stack) */

        last_r1 = call_object_highlightPanelRegion_battle_highlightTargetColumns(panel.r0, panel.r1, 6,
                                                   LD16(object + oBattleObject_AllianceAndDirectionFlip)).r1;
    }
    return last_r1;
}

/* battle_highlightTargetColumns(r5 = battle object) -> r1 */
Next battle_highlightTargetColumns(void) {
    R1 = highlight_target_columns(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FE950 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5; } call_battle_endRelatedObjectAnims_result_sub_80FE950;
/* register form: generated wrapper: battle_endRelatedObjectAnims has no typed C interface yet */
static inline call_battle_endRelatedObjectAnims_result_sub_80FE950 call_battle_endRelatedObjectAnims_sub_80FE950(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_endRelatedObjectAnims);
    return (call_battle_endRelatedObjectAnims_result_sub_80FE950){ R3, R4, R5 };
}

/* register form: this function has no epilogue of its own. It pushes the caller's
 * return address and branches into the code at loc_80FE95A, which consumes that
 * stack word when it returns, so the push has to be done on the guest stack. */
static void end_related_anims_then_continue(u32 object) {
    SP -= 4;
    ST32(SP, LR);

    /* stop the animations of the objects tied to this one */
    call_battle_endRelatedObjectAnims_sub_80FE950(object);

    /* shared remainder of the routine; it pops the word pushed above */
    GUEST_CALL(loc_80FE95A);
}

/* sub_80FE950(r5 = battle object) */
Next sub_80FE950(void) {
    end_related_anims_then_continue(R5);
    RETURN_TO_CALLER();
}

/* ── ai_circusManPickAttackOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result call_sub_800FE28(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* CircusMan AI: choose the offset (in the attack table) of the attack to use.
 *
 * Two weighted random picks are made through sub_800FE28 over the weight table
 * byte_80FE9DC ({14,14,14,14,0,0,0,0}): the first pick (entries 0-3) gives a
 * base offset, the second (entries 4-7) gives a value multiplied by the
 * object's ExtraVars[8] counter. If the object's flag bits 0xA000 are set
 * (some CircusMan state), 60 is added to shift to the alternate attack set.
 */
#define CIRCUSMAN_EXTRA_ATTACK_DELTA 0x3C
#define CIRCUSMAN_FLAG_MASK          0xA000

static u32 circusman_pick_attack_offset(u32 object)
{
    u32 weight_table = A_byte_80FE9DC;
    u32 offset;

    /* First pick: base attack offset from the first half of the weight table. */
    offset = call_sub_800FE28(weight_table, object).r0;

    /* Second pick: scaled by ExtraVars[8] and added to the base offset. */
    u32 pick = call_sub_800FE28(weight_table + 4, object).r0;
    u32 extra = LD32(object + (oBattleObject_ExtraVars + 8));
    offset += pick * extra;

    /* Flag bits 0xA000 select the alternate attack group. */
    if (call_object_getFlag(object) & CIRCUSMAN_FLAG_MASK)
        offset += CIRCUSMAN_EXTRA_ATTACK_DELTA;

    return offset;
}

/* ai_circusManPickAttackOffset(r5 = battle object) -> r0 */
Next ai_circusManPickAttackOffset(void) {
    R0 = circusman_pick_attack_offset(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FEA08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FEA08;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FEA08 call_sub_800FE28_sub_80FEA08(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FEA08){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FEA08(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* sub_80FEA08 — compute a value for a battle object (r5):
 * - look up two table entries via sub_800FE28, one at byte_80FEA34 and one at +4,
 * - scale the second by the object's ExtraVars counter at +0xC,
 * - add them, then add 0x3C if the object's flag bits 0xA000 are set.
 * Returns the total in r0; flags and r1/r2 are scratch. r4 is preserved. */
static u32 sub_80FEA08_compute(u32 obj) {
    u32 table = A_byte_80FEA34;

    u32 first = call_sub_800FE28_sub_80FEA08(table, obj).r0;
    u32 second = call_sub_800FE28_sub_80FEA08(table + 4, obj).r0;

    u32 count = LD32(obj + (oBattleObject_ExtraVars + 0xC));
    u32 total = first + second * count;

    if (call_object_getFlag_sub_80FEA08(obj) & 0xA000)
        total += 0x3C;

    return total;
}

/* sub_80FEA08(r5 = battle object) -> r0 */
Next sub_80FEA08(void) {
    R0 = sub_80FEA08_compute(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FEA3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FEA3C;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FEA3C call_sub_800FE28_sub_80FEA3C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FEA3C){ R0, R2 };
}

/* Three related values live as consecutive entries in a small table at
 * byte_80FEA68. sub_800FE28 resolves one entry (its pointer in r0, context
 * in r5); this routine fetches entries 0, 1 and 2 and returns them in
 * r0, r1 and r2. */
#define BYTE_TABLE A_byte_80FEA68

static void fetch_table_triple(u32 table, u32 r5, u32 out[3]) {
    out[0] = call_sub_800FE28_sub_80FEA3C(table + 0, r5).r0;
    out[1] = call_sub_800FE28_sub_80FEA3C(table + 4, r5).r0;
    out[2] = call_sub_800FE28_sub_80FEA3C(table + 8, r5).r0;
}

/* sub_80FEA3C(r5 = context) -> r0, r1, r2 */
Next sub_80FEA3C(void) {
    u32 results[3];
    fetch_table_triple(BYTE_TABLE, R5, results);
    R0 = results[0];
    R1 = results[1];
    R2 = results[2];
    RETURN_TO_CALLER();
}

/* ── ai_circusManLoadAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_aiGetVersionedTableEntry_800FE12_result;
/* register form: generated wrapper: battle_aiGetVersionedTableEntry_800FE12 has no typed C interface yet */
static inline call_battle_aiGetVersionedTableEntry_800FE12_result call_battle_aiGetVersionedTableEntry_800FE12(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return (call_battle_aiGetVersionedTableEntry_800FE12_result){ R0, R2 };
}

/* CircusMan AI: read the version-dependent damage and attack-id bytes for the
 * custom attack whose index arrives in r0, pack them as one 32-bit pair and
 * store them into this object's AI attack variables. */

/* battle_aiGetVersionedTableEntry_800FE12: (r0 = table entry index, r5 = battle
 * object) -> r0 = first halfword of the entry, r2 = second halfword. */
static u32 circ_attack_value(u32 attackId, u32 baseTable, u32 battleObject)
{
    call_battle_aiGetVersionedTableEntry_800FE12_result entry =
        call_battle_aiGetVersionedTableEntry_800FE12(attackId * 8 + baseTable, battleObject);
    return entry.r0;
}

static void ai_circusManLoadAttackParams_typed(u32 attackId, u32 battleObject)
{
    u32 damage    = circ_attack_value(attackId, A_byte_80FEC44, battleObject);
    u32 attackId2 = circ_attack_value(attackId, A_byte_80FEC68, battleObject);

    u32 packed = damage | (attackId2 << 16);

    u32 attackVars = LD32(battleObject + oBattleObject_AIDataPtr) + 0xA0;
    ST32(attackVars + oAIAttackVars_Damage, packed);
}

Next ai_circusManLoadAttackParams(void)
{
    ai_circusManLoadAttackParams_typed(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepDispatch_80FEE14 ── */
/* AI attack-step dispatcher: r7 points to the attacker's AIAttackVars.
 * The HitElement byte indexes the 7-entry jump table at off_80FEE28
 * (entries are addressed by byte offset, not scaled).  The selected
 * handler is tail-called with r0 = HitElement and r1 = its own code
 * address; the handler's live-out registers (r1, r5, r8–r12) become
 * this function's outputs for its caller. */

/* register form: jump-table tail call; the handler's r1, r5, r8-r12
 * flow back to battle_aiAttackStepDispatch_80FEE14's caller unchanged, and the call target
 * is only known at run time, so plain C cannot express the dispatch. */
static void ai_attack_step_dispatch(u32 attackVars) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80FEE28 + element);
    R0 = element;          /* r0 = HitElement, as the original's ldrb leaves it */
    R1 = handler;          /* r1 = handler code address from the table entry */
    GUEST_CALL_ADDR(handler);
}

Next battle_aiAttackStepDispatch_80FEE14(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    ai_attack_step_dispatch(R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttackStepChooseMovePanel_80FEE44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_sub_80FEE44;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80FEE44 call_object_canMove_sub_80FEE44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80FEE44){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80FEE44;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80FEE44 call_object_reservePanel_sub_80FEE44(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80FEE44){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_80FEE44;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FEE44 call_object_setFlag1_sub_80FEE44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FEE44){ R2 };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_sub_80FEE44;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_sub_80FEE44 call_object_clearCollisionRegion_sub_80FEE44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_sub_80FEE44){ R1 };
}

/* aiAttackStepChooseMovePanel_80FEE44: AI attack step handler.
 *
 * r5 = BattleObject*, r7 = AIAttackVars* of the acting object.
 * If no attack element is queued yet, the object is marked as attacking and
 * mobility is checked: a mobile object asks the AI callback which panel to
 * move to, reserves it and starts the move animation; an immobile one falls
 * back to a stationary attack. If an element is already queued, the step
 * timer counts down and the hit element fires once it reaches zero.
 *
 * r1 on exit: on the timer path the original never touches r1 (it stays as
 * on entry); on the other paths it is the last callee's r1. r5/r8-r12 pass
 * through untouched. */

#define ANIM_IDLE          4     /* written to AttackElement, CurAnim, HitElement */
#define HIT_ELEMENT_SHOCK  0x18
#define ATTACK_DURATION    0x3C
#define STEP_TIMER_RELOAD  5

struct panel_choice {
    u32 x;
    u32 y;
};

/* register form: indirect call through the AI's panel-choose callback
 * (mov lr, pc; bx r1). On entry the callback sees its own address in r1,
 * the target object in r0 and two per-alliance parameters in r2/r3. */
static struct panel_choice call_panel_choose_sub_80FEE44(u32 callback, u32 target, u32 data0, u32 data1) {
    R0 = target;
    R1 = callback;
    R2 = data0;
    R3 = data1;
    GUEST_CALL_ADDR(callback);
    struct panel_choice ret = { R0, R1 };
    return ret;
}

/* Stationary attack fallback: fixed duration and hit element. */
static void stationary_attack(u32 ai) {
    ST16(ai + oAIAttackVars_AttackDuration, ATTACK_DURATION);
    ST16(ai + oAIAttackVars_HitElement, HIT_ELEMENT_SHOCK);
}

static u32 sub_80FEE44_step(u32 obj, u32 ai, u32 r1_out) {
    u32 element = LD8(ai + oAIAttackVars_AttackElement);

    /* Attack element already queued: tick the timer, fire when it runs out. */
    if (element != 0) {
        u32 timer = LD16(ai + oAIAttackVars_StepTimer) - 1;
        ST16(ai + oAIAttackVars_StepTimer, timer);
        if ((s32)timer <= 0)               /* BGT after SUBS: taken only while > 0 */
            ST16(ai + oAIAttackVars_HitElement, ANIM_IDLE);
        return r1_out;
    }

    /* New attack: remember we are attacking, then check if we can move. */
    ST8(ai + oAIAttackVars_AttackElement, ANIM_IDLE);

    call_object_canMove_result_sub_80FEE44 can = call_object_canMove_sub_80FEE44(obj);
    if (can.z) {                           /* beq: cannot move */
        stationary_attack(ai);
        return can.r1;
    }

    /* Ask the AI which panel to move to; parameters come from a small
     * per-alliance table. */
    u32 table = A_byte_80FEEA8 + (LD8(obj + oBattleObject_Alliance) << 3);
    struct panel_choice pick = call_panel_choose_sub_80FEE44(
        LD32(ai + oAIAttackVars_PanelChooseCallback),
        LD32(ai + oAIAttackVars_TargetObjectPtr),
        LD32(table),
        LD32(table + 4));

    if (pick.x == 0) {                     /* tst r0,r0 / beq: no panel chosen */
        stationary_attack(ai);
        return pick.y;
    }

    /* Commit the chosen panel and start the move. */
    ST8(obj + oBattleObject_FuturePanelX, pick.x);
    ST8(obj + oBattleObject_FuturePanelY, pick.y);
    call_object_reservePanel_sub_80FEE44(pick.x, pick.y, obj);

    ST8(obj + oBattleObject_CurAnim, ANIM_IDLE);
    call_object_setFlag1_sub_80FEE44(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    call_object_clearCollisionRegion_result_sub_80FEE44 clr = call_object_clearCollisionRegion_sub_80FEE44(obj);

    ST16(ai + oAIAttackVars_StepTimer, STEP_TIMER_RELOAD);
    return clr.r1;
}

/* aiAttackStepChooseMovePanel_80FEE44(r5 = BattleObject*, r7 = AIAttackVars*) -> r1 */
Next aiAttackStepChooseMovePanel_80FEE44(void) {
    R1 = sub_80FEE44_step(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_throwArcingMoveUpdate_80FEEB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_object_getCoordinatesForPanels_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_math_getThrowSpeeds_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: math_getThrowSpeeds has no typed C interface yet */
static inline call_math_getThrowSpeeds_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_math_getThrowSpeeds_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(math_getThrowSpeeds);
    return (call_math_getThrowSpeeds_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_object_setPanelsFromCoordinates_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R5, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_object_updateCollisionPanels_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_object_removePanelReserve_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r2; } call_object_setFlag1_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_object_setFlag1_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R2 };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_battleObject_throwArcingMoveUpdate_80FEEB8 call_object_setCollisionRegion_battleObject_throwArcingMoveUpdate_80FEEB8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_battleObject_throwArcingMoveUpdate_80FEEB8){ R1 };
}

/* Result registers of battleObject_throwArcingMoveUpdate_80FEEB8. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;   /* battle object pointer, unchanged on every path */
} ThrowArcUpdateResult;

#define THROW_GRAVITY_battleObject_throwArcingMoveUpdate_80FEEB8 0xFFFF6000u   /* added to Z velocity each frame */

/* One frame of an arcing throw. The first frame (AttackElement == 0) aims the throw
 * and sets its velocities. Later frames integrate position and velocity, count down
 * the step timer, and finish the throw when the timer runs out. */
static ThrowArcUpdateResult throw_arcing_move_update(u32 battle_object, u32 attack_vars) {
    ThrowArcUpdateResult out = { 0, 0, battle_object };

    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        /* First frame: start the throw with a 30-frame flight time. */
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST16(attack_vars + oAIAttackVars_StepTimer, 30);

        u32 future_x = LD8(battle_object + oBattleObject_FuturePanelX);
        u32 future_y = LD8(battle_object + oBattleObject_FuturePanelY);
        call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8 target =
            call_object_getCoordinatesForPanels_battleObject_throwArcingMoveUpdate_80FEEB8(future_x, future_y);

        call_math_getThrowSpeeds_result_battleObject_throwArcingMoveUpdate_80FEEB8 speeds = call_math_getThrowSpeeds_battleObject_throwArcingMoveUpdate_80FEEB8(
            battle_object + 0x34, target.r0, target.r1, 0, 30, THROW_GRAVITY_battleObject_throwArcingMoveUpdate_80FEEB8);

        ST32(battle_object + oBattleObject_XVelocity, speeds.r0);
        ST32(battle_object + oBattleObject_YVelocity, speeds.r1);
        ST32(battle_object + oBattleObject_ZVelocity, speeds.r2);

        out.r1 = speeds.r1;
        out.r3 = speeds.r3;
        return out;
    }

    /* Mid-flight: move the object by its velocity and apply gravity to Z velocity. */
    u32 x_velocity = LD32(battle_object + oBattleObject_XVelocity);
    ST32(battle_object + oBattleObject_X, LD32(battle_object + oBattleObject_X) + x_velocity);

    u32 y_velocity = LD32(battle_object + oBattleObject_YVelocity);
    ST32(battle_object + oBattleObject_Y, LD32(battle_object + oBattleObject_Y) + y_velocity);

    u32 z_velocity = LD32(battle_object + oBattleObject_ZVelocity);
    ST32(battle_object + oBattleObject_Z, LD32(battle_object + oBattleObject_Z) + z_velocity);
    ST32(battle_object + oBattleObject_ZVelocity, z_velocity + THROW_GRAVITY_battleObject_throwArcingMoveUpdate_80FEEB8);

    call_object_setPanelsFromCoordinates_battleObject_throwArcingMoveUpdate_80FEEB8(battle_object);
    call_object_updateCollisionPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8 panels =
        call_object_updateCollisionPanels_battleObject_throwArcingMoveUpdate_80FEEB8(battle_object);
    out.r1 = panels.r1;
    out.r3 = panels.r3;

    /* Count the step timer down. The branch is taken while the timer stays non-negative. */
    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)step_timer);
    if (step_timer >= 0)
        return out;

    /* Timer expired: land on the target panel and finish the throw. */
    u32 future_x = LD8(battle_object + oBattleObject_FuturePanelX);
    u32 future_y = LD8(battle_object + oBattleObject_FuturePanelY);
    ST8(battle_object + oBattleObject_PanelX, future_x);
    ST8(battle_object + oBattleObject_PanelY, future_y);

    call_object_removePanelReserve_battleObject_throwArcingMoveUpdate_80FEEB8(future_x, future_y, battle_object);
    call_object_setCoordinatesFromPanels_battleObject_throwArcingMoveUpdate_80FEEB8(battle_object);
    ST16(battle_object + oBattleObject_Z16, 0);

    call_object_updateCollisionPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8 landed_panels =
        call_object_updateCollisionPanels_battleObject_throwArcingMoveUpdate_80FEEB8(battle_object);
    /* r3 after the three calls below is their leftover. This assumes they leave r3
     * as updateCollisionPanels returned it. */
    out.r3 = landed_panels.r3;

    call_object_clearFlag_battleObject_throwArcingMoveUpdate_80FEEB8(0x40, battle_object);
    call_object_setFlag1_battleObject_throwArcingMoveUpdate_80FEEB8(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_object);
    call_object_setCollisionRegion_result_battleObject_throwArcingMoveUpdate_80FEEB8 region =
        call_object_setCollisionRegion_battleObject_throwArcingMoveUpdate_80FEEB8(1, battle_object);
    out.r1 = region.r1;

    /* The disassembly stores HitElement at attack_vars + oAIAttackVars_HitElement. */
    ST16(attack_vars + oAIAttackVars_HitElement, 8);
    return out;
}

/* battleObject_throwArcingMoveUpdate_80FEEB8(r5 = battle object, r7 = attack vars) -> r1 r3 r5
 * The original pushes and pops r4 and r6, so they must end as they started. The wrapper
 * calls above overwrite them, so save them on entry and restore them before returning. */
Next battleObject_throwArcingMoveUpdate_80FEEB8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ThrowArcUpdateResult res = throw_arcing_move_update(R5, R7);
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_resetAIAttackStepState_80FEF50 ── */
/* Reset an AI attack's per-step state: no sub-step, no panel param flags,
 * and the hit element back to its default (0xC). */

static void reset_attack_step_state(u32 vars)
{
    ST8(vars + oAIAttackVars_SubStepIndex, 0);
    ST32(vars + oAIAttackVars_PanelParamFlags2, 0);
    ST16(vars + oAIAttackVars_HitElement, 0xC);
}

/* battle_resetAIAttackStepState_80FEF50(r7 = AIAttackVars pointer) */
Next battle_resetAIAttackStepState_80FEF50(void) {
    reset_attack_step_state(R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_80FEF60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; } call_object_highlightPanelRegion_result_sub_80FEF60;
/* register form: generated wrapper: object_highlightPanelRegion has no typed C interface yet */
static inline call_object_highlightPanelRegion_result_sub_80FEF60 call_object_highlightPanelRegion_sub_80FEF60(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelRegion);
    return (call_object_highlightPanelRegion_result_sub_80FEF60){ R1, R2, R3, R4 };
}

/* AI attack step handler: manages charge cycles, panel highlighting, and
 * the per-attack timer.  r5 = battle object, r7 = AI attack variables. */
static u32 ai_attack_step_sub_80FEF60(u32 battle_obj, u32 attack_vars, u32 r1_in) {
    u8 element = LD8(attack_vars + oAIAttackVars_AttackElement);

    if (element == 0) {
        /* First cycle: initialize attack state, pick element and animation */
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
        ST8(battle_obj + oBattleObject_CurAnim, 7);
        ST16(attack_vars + oAIAttackVars_StepTimer,
             LD8(attack_vars + oAIAttackVars_AttackBoost2));
        ST16(attack_vars + oAIAttackVars_ChargeCycles, 0);

        u32 target = LD32(attack_vars + oAIAttackVars_TargetObjectPtr);
        ST8(attack_vars + oAIAttackVars_AttackStepIndex, LD8(target + 0x12));
        return r1_in;
    }

    /* Subsequent cycles: advance charge counter */
    u32 charge = LD16(attack_vars + oAIAttackVars_ChargeCycles) + 1;
    ST16(attack_vars + oAIAttackVars_ChargeCycles, charge);

    /* Highlight panel region every cycle where bit 2 of charge is clear
     * (LSR #3 carry was not set) */
    if ((charge & 4) == 0) {
        call_object_highlightPanelRegion_result_sub_80FEF60 hl =
            call_object_highlightPanelRegion_sub_80FEF60(
                LD8(attack_vars + oAIAttackVars_AttackStepIndex),
                2, 4,
                LD16(battle_obj + oBattleObject_AllianceAndDirectionFlip));
        r1_in = hl.r1;
    }

    /* Decrement step timer; on expiry (signed <= 0) set the hit element */
    s32 new_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, new_timer);
    if (new_timer <= 0)
        ST16(attack_vars + oAIAttackVars_HitElement, 0x10);

    return r1_in;
}

/* battle_aiAttackStep_80FEF60(r5 = battle object, r7 = AI attack vars) -> r1 */
Next battle_aiAttackStep_80FEF60(void) {
    R1 = ai_attack_step_sub_80FEF60(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepTargetReady_80FEFA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5; } call_sub_80FF680_result;
/* register form: generated wrapper: aiAttack_runStepTwice_80FF680 has no typed C interface yet */
static inline call_sub_80FF680_result call_sub_80FF680(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(aiAttack_runStepTwice_80FF680);
    return (call_sub_80FF680_result){ R1, R5 };
}

/* AI attack sub-step handler: checks whether the target is ready,
 * advances the sub-step counter, and selects a hit element. */

struct AiStepResult {
    u32 r1;
    u32 r5;
};

static struct AiStepResult ai_attack_step_sub_80FEFA4(u32 r1_in, u32 r5, u32 r7) {
    /* First invocation: initialize attack element, set animation, delegate to helper */
    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        ST8(r7 + oAIAttackVars_AttackElement, 4);
        ST8(r5 + oBattleObject_CurAnim, 8);
        call_sub_80FF680_result res = call_sub_80FF680(r5, r7);
        return (struct AiStepResult){res.r1, res.r5};
    }

    /* Check scratch target: "ready" when byte at +6 is non-zero */
    u32 scratch = LD32(LD32(r7 + oAIAttackVars_ScratchVar));
    if (scratch != 0 && LD8(scratch + 6) != 0) {
        ST32(r7 + oAIAttackVars_PanelParamFlags2, 1);
        return (struct AiStepResult){r1_in, r5};
    }

    /* Check AI attack param pointer */
    u32 param = LD32(LD32(r7 + oAIAttackVars_AiAttackParam));
    if (param != 0) {
        if (LD8(param + 6) != 0) {
            ST32(r7 + oAIAttackVars_PanelParamFlags2, 1);
        }
        /* Whether set or not, r1 passes through unchanged */
        return (struct AiStepResult){r1_in, r5};
    }

    /* param == 0: advance sub-step and choose hit element */
    u32 substep = (u32)LD8(r7 + oAIAttackVars_SubStepIndex) + 1;
    ST8(r7 + oAIAttackVars_SubStepIndex, substep);
    u32 cycles = LD8(r7 + oAIAttackVars_TimerOrCycles);

    /* 0xC while cycling and not flagged; 0x14 once done or already flagged */
    if (substep >= cycles || LD32(r7 + oAIAttackVars_PanelParamFlags2) != 0) {
        ST16(r7 + oAIAttackVars_HitElement, 0x14);
    } else {
        ST16(r7 + oAIAttackVars_HitElement, 0xC);
    }

    return (struct AiStepResult){cycles, r5};
}

/* aiAttack_stepTargetReady_80FEFA4(r5, r7) -> r1, r5 */
Next aiAttack_stepTargetReady_80FEFA4(void) {
    struct AiStepResult out = ai_attack_step_sub_80FEFA4(R1, R5, R7);
    R1 = out.r1;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupTick_80FEFFA ── */
/* AI attack wind-up tick for one battle object.
 * If no attack element has been chosen yet, start the attack: element 4,
 * animation 9, and a step timer of 0x17. Otherwise count the step timer
 * down; once it expires, record hit element 0x18. */
static void ai_attack_windup_tick_sub_80FEFFA(u32 object, u32 vars) {
    u32 attack_element = LD8(vars + oAIAttackVars_AttackElement);

    if (attack_element == 0) {
        /* Begin the wind-up: choose element, play the charge animation, start the timer. */
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 9);
        ST16(vars + oAIAttackVars_StepTimer, 0x17);
    } else {
        u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
        ST16(vars + oAIAttackVars_StepTimer, timer);
        if ((s32)timer <= 0)            /* timer expired (GT branch not taken) */
            ST16(vars + oAIAttackVars_HitElement, 0x18);
    }
}

/* battle_aiAttackWindupTick_80FEFFA(r5 = battle object, r7 = AI attack vars) -> nothing */
Next battle_aiAttackWindupTick_80FEFFA(void) {
    ai_attack_windup_tick_sub_80FEFFA(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackHandler_80FF042 ── */
/* AI attack dispatcher (ai_dispatchAttackHandler_80FF042).
 *
 * Reads the HitElement byte from the AI attack block pointed to by r7 and uses
 * it directly as a byte offset into the handler table at off_80FF054 (valid
 * element values are already multiples of 4 in memory):
 *
 *   0x00 -> battle_aiAttackStepWalk_80FF068
 *   0x04 -> battleObject_moveAlongThrow_80FF0DC
 *   0x08 -> ai_attackChargeHandler
 *   0x0C -> sub_80FF1A2
 *   0x10 -> ai_runAttackTimer
 *
 * It enters the handler with r0 = HitElement and r1 = the table entry, and
 * when the handler returns, this function returns straight back to its own
 * caller. The handler's register state (r1, r5, r8-r12) is what the callers
 * of this function see as its outputs, so it must stay live in the guest
 * register file untouched.
 */

/* register form: the dispatch target is a runtime address taken from the jump
 * table (no wrapper exists for it), and the handler's register results must
 * survive in the guest register file, so this call cannot be expressed as an
 * ordinary typed call. */
static void call_attack_handler_sub_80FF042(u32 target, u32 element, u32 r3)
{
    R0 = element;   /* handler entry state: r0 = HitElement */
    R1 = target;    /* the original leaves the table entry in r1 */
    R3 = r3;        /* r3 passes through to the handler unchanged */

    GUEST_CALL_ADDR(target);
}

static void run_attack_state_handler(u32 attackVars, u32 r3)
{
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 target  = LD32(A_off_80FF054 + element);

    call_attack_handler_sub_80FF042(target, element, r3);
}

/* ai_dispatchAttackHandler_80FF042(r7 = AI attack vars, r3/r5/r10/lr pass through) ->
 * handler results in r1 r5 r8 r9 r10 r11 r12 */
Next ai_dispatchAttackHandler_80FF042(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_attack_state_handler(R7, R3);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepWalk_80FF068 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_sub_80FF068;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_80FF068 call_object_canMove_sub_80FF068(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_80FF068){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_80FF068;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80FF068 call_object_reservePanel_sub_80FF068(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80FF068){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_80FF068;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FF068 call_object_setFlag1_sub_80FF068(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FF068){ R2 };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_sub_80FF068;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_sub_80FF068 call_object_clearCollisionRegion_sub_80FF068(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_sub_80FF068){ R1 };
}

/* AI attack step handler (r5 = battle object, r7 = AIAttackVars).
 *
 * First frame (AttackElement == 0): mark the attack as walking, check that
 * the object can move, then ask the AI's panel-choose callback (given two
 * context words from a per-alliance table) which panel to step to, and start
 * the walk.  If the object cannot move or the callback finds no panel, the
 * attack is cancelled (AttackDuration = 0x3C, HitElement = 0x10).
 * Later frames (AttackElement != 0): count StepTimer down; when it expires,
 * set HitElement = 4 to trigger the hit.
 *
 * r1 on return: the entry r1 on the countdown paths, otherwise whatever the
 * last callee (object_canMove / the callback / object_clearCollisionRegion)
 * left there.  r5 and r8-r12 are untouched. */

#define AI_ELEM_WALKING          4   /* AttackElement value while walking */
#define WALK_ANIM                4   /* oBattleObject_CurAnim while walking */
#define STEP_TIMER_WALK          5   /* StepTimer set when the walk starts */
#define HIT_ELEM_STEP_EXPIRED    4   /* HitElement when the step timer runs out */
#define ATTACK_DURATION_CANCEL   0x3C
#define HIT_ELEM_CANCELLED       0x10

/* Cancel the attack: long duration and the default hit element. */
static void cancel_attack(u32 vars)
{
    ST16(vars + oAIAttackVars_AttackDuration, ATTACK_DURATION_CANCEL);
    ST16(vars + oAIAttackVars_HitElement, HIT_ELEM_CANCELLED);
}

/* Invoke the AI's panel-choose callback through its function pointer
 * (mov lr, pc; bx r1) and report the panel it chose (r0 = X, r1 = Y).
 * register form: the callback address is a runtime value and no generated
 * wrapper covers this call, so the arguments must be placed in R0-R3 by
 * hand (R1 also carries the callback address itself, as in the original)
 * and both result registers R0 and R1 must be read back afterwards. */
static u32 call_panel_choose_sub_80FF068(u32 callback, u32 target, u32 arg2, u32 arg3,
                             u32 *chosen_y)
{
    R0 = target;
    R1 = callback;
    R2 = arg2;
    R3 = arg3;
    GUEST_CALL_ADDR(callback);
    *chosen_y = R1;
    return R0;
}

/* Typed body; returns the r1 value the original leaves behind. */
static u32 ai_attack_step_sub_80FF068(u32 object, u32 vars, u32 r1_in)
{
    /* Attack already under way: run the step countdown. */
    if (LD8(vars + oAIAttackVars_AttackElement) != 0) {
        s32 timer = (s32)LD16(vars + oAIAttackVars_StepTimer) - 1;
        ST16(vars + oAIAttackVars_StepTimer, (u16)timer);
        if (timer > 0)
            return r1_in;
        /* Timer expired: trigger the hit. */
        ST16(vars + oAIAttackVars_HitElement, HIT_ELEM_STEP_EXPIRED);
        return r1_in;
    }

    /* First frame: flag the attack as walking and check movement. */
    ST8(vars + oAIAttackVars_AttackElement, AI_ELEM_WALKING);

    call_object_canMove_result_sub_80FF068 can = call_object_canMove_sub_80FF068(object);
    if (can.z) {                        /* Z set: object cannot move */
        cancel_attack(vars);
        return can.r1;
    }

    /* Ask the callback which panel to walk to; the per-alliance table
     * at byte_80FF0CC supplies two words of context for it. */
    u32 alliance    = LD8(object + oBattleObject_Alliance);
    u32 table_entry = A_byte_80FF0CC + (alliance << 3);
    u32 target      = LD32(vars + oAIAttackVars_TargetObjectPtr);
    u32 callback    = LD32(vars + oAIAttackVars_PanelChooseCallback);

    u32 chosen_y;
    u32 chosen_x = call_panel_choose_sub_80FF068(callback, target,
                                     LD32(table_entry), LD32(table_entry + 4),
                                     &chosen_y);
    if (chosen_x == 0) {                /* no panel chosen: cancel */
        cancel_attack(vars);
        return chosen_y;
    }

    /* Commit the chosen panel and start the walk. */
    ST8(object + oBattleObject_FuturePanelX, (u8)chosen_x);
    ST8(object + oBattleObject_FuturePanelY, (u8)chosen_y);
    call_object_reservePanel_sub_80FF068(chosen_x, chosen_y, object);

    ST8(object + oBattleObject_CurAnim, WALK_ANIM);
    call_object_setFlag1_sub_80FF068(OBJECT_FLAGS_CANNOT_SLIDE, object);
    call_object_clearCollisionRegion_result_sub_80FF068 cleared =
        call_object_clearCollisionRegion_sub_80FF068(object);
    ST16(vars + oAIAttackVars_StepTimer, STEP_TIMER_WALK);
    return cleared.r1;
}

/* battle_aiAttackStepWalk_80FF068(r5 = battle object, r7 = AI attack vars) -> r1
 * r5 and r8-r12 leave the function exactly as they entered. */
Next battle_aiAttackStepWalk_80FF068(void)
{
    R1 = ai_attack_step_sub_80FF068(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_moveAlongThrow_80FF0DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_moveAlongThrow_80FF0DC;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_moveAlongThrow_80FF0DC call_object_getCoordinatesForPanels_battleObject_moveAlongThrow_80FF0DC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_moveAlongThrow_80FF0DC){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_math_getThrowSpeeds_result;
/* register form: generated wrapper: math_getThrowSpeeds has no typed C interface yet */
static inline call_math_getThrowSpeeds_result call_math_getThrowSpeeds(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(math_getThrowSpeeds);
    return (call_math_getThrowSpeeds_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_moveAlongThrow_80FF0DC;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_moveAlongThrow_80FF0DC call_object_setPanelsFromCoordinates_battleObject_moveAlongThrow_80FF0DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_moveAlongThrow_80FF0DC){ R5, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battleObject_moveAlongThrow_80FF0DC;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_moveAlongThrow_80FF0DC call_object_updateCollisionPanels_battleObject_moveAlongThrow_80FF0DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_moveAlongThrow_80FF0DC){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_moveAlongThrow_80FF0DC;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_moveAlongThrow_80FF0DC call_object_removePanelReserve_battleObject_moveAlongThrow_80FF0DC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_moveAlongThrow_80FF0DC){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_moveAlongThrow_80FF0DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_moveAlongThrow_80FF0DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r2; } call_object_setFlag1_result_battleObject_moveAlongThrow_80FF0DC;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_moveAlongThrow_80FF0DC call_object_setFlag1_battleObject_moveAlongThrow_80FF0DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_moveAlongThrow_80FF0DC){ R2 };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result call_object_setCollisionRegion_battleObject_moveAlongThrow_80FF0DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result){ R1 };
}

/* Throw arc for a battle object. On the first frame (AttackElement == 0) the
 * attack computes launch velocities toward the target panel and arms the
 * flight timer. Later frames integrate position under gravity, and when the
 * timer runs out the object lands on its target panel. */

#define THROW_ATTACK_ELEMENT    4          /* AttackElement while the throw is in flight */
#define THROW_FLIGHT_FRAMES     0x1E       /* StepTimer value at launch */
#define THROW_GRAVITY           0xFFFF6000u /* added to ZVelocity each frame */
#define THROW_FLAG_CLEAR        0x40       /* object flag cleared on landing */
#define THROW_LANDED_HIT        8          /* HitElement set on landing */
#define THROW_SUBOBJECT_OFFSET  0x34       /* sub-structure that receives the throw solution */

/* First frame: aim at the target panel and set the launch velocities. */
static void start_throw(u32 obj, u32 attack) {
    ST8(attack + oAIAttackVars_AttackElement, THROW_ATTACK_ELEMENT);
    ST16(attack + oAIAttackVars_StepTimer, THROW_FLIGHT_FRAMES);

    u8 panel_x = LD8(obj + oBattleObject_FuturePanelX);
    u8 panel_y = LD8(obj + oBattleObject_FuturePanelY);
    call_object_getCoordinatesForPanels_result_battleObject_moveAlongThrow_80FF0DC target =
        call_object_getCoordinatesForPanels_battleObject_moveAlongThrow_80FF0DC(panel_x, panel_y);

    u32 flight_frames = LD16(attack + oAIAttackVars_StepTimer);
    call_math_getThrowSpeeds_result speeds =
        call_math_getThrowSpeeds(obj + THROW_SUBOBJECT_OFFSET, target.r0, target.r1, 0,
                                 flight_frames, THROW_GRAVITY);
    ST32(obj + oBattleObject_XVelocity, speeds.r0);
    ST32(obj + oBattleObject_YVelocity, speeds.r1);
    ST32(obj + oBattleObject_ZVelocity, speeds.r2);
}

/* One flight step: move by the velocities, then apply gravity to Z velocity. */
static void integrate_throw_step(u32 obj) {
    ST32(obj + oBattleObject_X,
         LD32(obj + oBattleObject_X) + LD32(obj + oBattleObject_XVelocity));
    ST32(obj + oBattleObject_Y,
         LD32(obj + oBattleObject_Y) + LD32(obj + oBattleObject_YVelocity));

    u32 z_velocity = LD32(obj + oBattleObject_ZVelocity);
    ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + z_velocity);
    ST32(obj + oBattleObject_ZVelocity, z_velocity + THROW_GRAVITY);
}

/* Flight frames after launch. The timer counts down; the object lands when it
 * goes below zero. The timer is stored as 16 bits, so 0 wraps to 0xFFFF. */
static void advance_throw(u32 obj, u32 attack) {
    integrate_throw_step(obj);
    call_object_setPanelsFromCoordinates_battleObject_moveAlongThrow_80FF0DC(obj);
    call_object_updateCollisionPanels_battleObject_moveAlongThrow_80FF0DC(obj);

    s32 timer = (s32)LD16(attack + oAIAttackVars_StepTimer) - 1;
    ST16(attack + oAIAttackVars_StepTimer, (u16)timer);
    if (timer >= 0)
        return;

    /* Timer expired: land on the target panel. */
    u8 panel_x = LD8(obj + oBattleObject_FuturePanelX);
    u8 panel_y = LD8(obj + oBattleObject_FuturePanelY);
    ST8(obj + oBattleObject_PanelX, panel_x);
    ST8(obj + oBattleObject_PanelY, panel_y);
    call_object_removePanelReserve_battleObject_moveAlongThrow_80FF0DC(panel_x, panel_y, obj);
    call_object_setCoordinatesFromPanels_battleObject_moveAlongThrow_80FF0DC(obj);
    ST16(obj + oBattleObject_Z16, 0);
    call_object_updateCollisionPanels_battleObject_moveAlongThrow_80FF0DC(obj);
    call_object_clearFlag_battleObject_moveAlongThrow_80FF0DC(THROW_FLAG_CLEAR, obj);
    call_object_setFlag1_battleObject_moveAlongThrow_80FF0DC(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    call_object_setCollisionRegion_battleObject_moveAlongThrow_80FF0DC(1, obj);
    ST16(attack + oAIAttackVars_HitElement, THROW_LANDED_HIT);
}

static void battle_object_move_along_throw(u32 obj, u32 attack) {
    if (LD8(attack + oAIAttackVars_AttackElement) == 0)
        start_throw(obj, attack);
    else
        advance_throw(obj, attack);
}

/* battleObject_moveAlongThrow_80FF0DC: r5 = battle object, r7 = AI attack vars.
 * Outputs (r1, r3, r5) are left by the last generated wrapper call, as in the
 * original. r4 and r6 are preserved by the original's push/pop, so they are
 * restored here after the wrappers overwrite them. */
Next battleObject_moveAlongThrow_80FF0DC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    battle_object_move_along_throw(R5, R7);
    /* register form: restores preserved r4/r6 that the generated wrappers overwrite */
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_ai_attackChargeHandler;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_ai_attackChargeHandler call_object_setCounterTime_ai_attackChargeHandler(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_ai_attackChargeHandler){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI charge-attack handler: drives the "charging up" phase of an enemy attack.
 * r5 = battle object, r7 = the AI's attack variables.
 * While the attack element is unset (0), start charging: pick element 4, play
 * animation 10 and arm the step timer from the attack-boost value. While
 * charging, count the timer down; when it runs out, reset the step index,
 * ask the object layer for an 18-frame counter delay and record hit element 12.
 * r1 is only ever set by the object_setCounterTime call; on every other path
 * the original leaves it alone, so it is passed through unchanged. */
static u32 ai_charge_attack_step(u32 r1_out, u32 object, u32 ai) {
    if (LD8(ai + oAIAttackVars_AttackElement) == 0) {
        /* Not charging yet: begin the charge. */
        ST8(ai + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 0xA);
        ST16(ai + oAIAttackVars_StepTimer,
             LD8(ai + oAIAttackVars_AttackBoost2));
        return r1_out;
    }

    /* Charging: tick the step timer down. */
    u32 timer = LD16(ai + oAIAttackVars_StepTimer) - 1;
    ST16(ai + oAIAttackVars_StepTimer, timer);
    if ((s32)timer > 0)
        return r1_out;                      /* still counting */

    /* Timer expired: charge released. */
    ST8(ai + oAIAttackVars_AttackStepIndex, 0);
    u32 r1 = call_object_setCounterTime_ai_attackChargeHandler(0x12, object).r1;
    ST16(ai + oAIAttackVars_HitElement, 0xC);
    return r1;
}

Next ai_attackChargeHandler(void) {
    R1 = ai_charge_attack_step(R1, R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_chargedPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r5; } call_battle_findForwardUsableAttackPanel_result;
/* register form: generated wrapper: battle_findForwardUsableAttackPanel has no typed C interface yet */
static inline call_battle_findForwardUsableAttackPanel_result call_battle_findForwardUsableAttackPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_findForwardUsableAttackPanel);
    return (call_battle_findForwardUsableAttackPanel_result){ R0, R1, R2, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_battle_endRelatedObjectAnims_result;
/* register form: generated wrapper: battle_endRelatedObjectAnims has no typed C interface yet */
static inline call_battle_endRelatedObjectAnims_result call_battle_endRelatedObjectAnims(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_endRelatedObjectAnims);
    return (call_battle_endRelatedObjectAnims_result){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ai_chargedPanelAttack;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_chargedPanelAttack call_PlaySoundEffect_ai_chargedPanelAttack(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_chargedPanelAttack){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r5; } call_sub_80FF7A4_result;
/* register form: generated wrapper: aiAttackForwardToType5E_80FF7A4 has no typed C interface yet */
static inline call_sub_80FF7A4_result call_sub_80FF7A4(u32 r0, u32 r1, u32 r3, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(aiAttackForwardToType5E_80FF7A4);
    return (call_sub_80FF7A4_result){ R1, R5 };
}

typedef struct { u32 r1, r5; } call_ai_runAttackFromVars_result;
/* register form: generated wrapper: ai_runAttackFromVars has no typed C interface yet */
static inline call_ai_runAttackFromVars_result call_ai_runAttackFromVars(u32 r0, u32 r1, u32 r3, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_runAttackFromVars);
    return (call_ai_runAttackFromVars_result){ R1, R5 };
}

/* Result of one charged-panel-attack AI step: the values the original
 * leaves behind in r1, r5 and r10. */
struct ai_charge_step_result {
    u32 r1;
    u32 r5;
    u32 r10;
};

/* Charged panel attack, one AI tick.
 *
 * aux   - r3 context passed through to the attack helpers
 * obj   - r5 battle object
 * vars  - r7 AI attack state (oAIAttackVars_*)
 * r10   - r10 context passed through to battle_findForwardUsableAttackPanel
 *
 * When AttackElement is 0 the attack starts: the element is marked as
 * charging (4), a usable panel ahead of the object is picked, the charge
 * pose (anim 0xB / copy 0xFF) is started, related object animations are
 * stopped, sound 0xBF plays, and StepTimer/ChargeCycles are both set to
 * TimerOrCycles + 12.
 *
 * While charging, the step timer counts down.  Hitting ChargeCycles -
 * AttackBoost2 boosts the target panel (aiAttackForwardToType5E_80FF7A4); hitting ChargeCycles -
 * TimerOrCycles fires the attack (ai_runAttackFromVars).  If the timer
 * reaches 0 without either milestone, the attack step index advances; once
 * it reaches SubStepIndex the attack is finished off with HitElement 0x10,
 * otherwise AttackElement is cleared so the next tick charges again. */
static struct ai_charge_step_result ai_charge_step(u32 aux, u32 obj, u32 vars, u32 r10)
{
    struct ai_charge_step_result res;

    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        /* ---- begin a new charge ---- */
        ST8(vars + oAIAttackVars_AttackElement, 4);

        call_battle_findForwardUsableAttackPanel_result panel =
            call_battle_findForwardUsableAttackPanel(obj);
        obj = panel.r5;

        if (panel.r0 == 0) {
            /* Nothing usable ahead: flag a plain hit instead. */
            ST16(vars + oAIAttackVars_HitElement, 0x10);
            res.r1 = panel.r1;
            res.r5 = obj;
            res.r10 = r10;
            return res;
        }

        ST8(vars + oAIAttackVars_TargetPanelX, panel.r0);
        ST8(vars + oAIAttackVars_TargetPanelY, panel.r1);

        /* Charge pose on the object, and stop related object animations. */
        ST8(obj + oBattleObject_CurAnim, 0xB);
        ST8(obj + oBattleObject_CurAnimCopy, 0xFF);

        call_battle_endRelatedObjectAnims_result ended =
            call_battle_endRelatedObjectAnims(obj);
        obj = ended.r5;

        call_PlaySoundEffect_result_ai_chargedPanelAttack sound = call_PlaySoundEffect_ai_chargedPanelAttack(0xBF, ended.r2);
        obj = sound.r5;
        vars = sound.r7;
        r10 = sound.r10;

        /* Both the step timer and the charge cycle counter get the full
         * charge time: the base value plus 12 ticks. */
        u32 charge_time = LD8(vars + oAIAttackVars_TimerOrCycles) + 0xC;
        ST16(vars + oAIAttackVars_StepTimer, charge_time);
        ST16(vars + oAIAttackVars_ChargeCycles, charge_time);

        res.r1 = sound.r1;
        res.r5 = obj;
        res.r10 = r10;
        return res;
    }

    /* ---- charge in progress: count the step timer down ---- */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);

    /* Milestone 1: boost the target panel one cycle before the shot. */
    u32 boost_time = LD16(vars + oAIAttackVars_ChargeCycles)
                   - LD8(vars + oAIAttackVars_AttackBoost2);
    if (timer == boost_time) {
        call_sub_80FF7A4_result boost = call_sub_80FF7A4(
            LD8(vars + oAIAttackVars_TargetPanelX),
            LD8(vars + oAIAttackVars_TargetPanelY),
            aux, obj, vars);
        res.r1 = boost.r1;
        res.r5 = boost.r5;
        res.r10 = r10;
        return res;
    }

    /* Milestone 2: charge complete, fire the attack on the target panel. */
    u32 fire_time = LD16(vars + oAIAttackVars_ChargeCycles)
                  - LD8(vars + oAIAttackVars_TimerOrCycles);
    if (timer == fire_time) {
        call_ai_runAttackFromVars_result attack = call_ai_runAttackFromVars(
            LD8(vars + oAIAttackVars_TargetPanelX),
            LD8(vars + oAIAttackVars_TargetPanelY),
            aux, obj, vars);
        res.r1 = attack.r1;
        res.r5 = attack.r5;
        res.r10 = r10;
        return res;
    }

    /* Timer still counting down - nothing else happens this tick. */
    if ((s32)timer > 0) {
        res.r1 = fire_time;
        res.r5 = obj;
        res.r10 = r10;
        return res;
    }

    /* Timer ran out: move on to the next attack step. */
    u32 step = LD8(vars + oAIAttackVars_AttackStepIndex) + 1;
    ST8(vars + oAIAttackVars_AttackStepIndex, step);

    u32 substeps = LD8(vars + oAIAttackVars_SubStepIndex);
    if ((s32)step >= (s32)substeps) {
        /* All sub-steps done: flag a plain hit and finish. */
        ST16(vars + oAIAttackVars_HitElement, 0x10);
    } else {
        /* More sub-steps queued: clear the element so the next tick
         * starts a fresh charge. */
        ST8(vars + oAIAttackVars_AttackElement, 0);
    }
    res.r1 = substeps;
    res.r5 = obj;
    res.r10 = r10;
    return res;
}

/* ai_chargedPanelAttack (0x080ff1a2): r3 r5 r7 r10 in, r1 r5 r10 out. */
Next ai_chargedPanelAttack(void) {
    struct ai_charge_step_result res = ai_charge_step(R3, R5, R7, R10);
    R1 = res.r1;
    R5 = res.r5;
    R10 = res.r10;
    RETURN_TO_CALLER();
}

/* ── sub_80FF614 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_getPanelsInColumnIgnoreRowFiltered_result;
/* register form: generated wrapper: object_getPanelsInColumnIgnoreRowFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnIgnoreRowFiltered_result call_object_getPanelsInColumnIgnoreRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnIgnoreRowFiltered);
    return (call_object_getPanelsInColumnIgnoreRowFiltered_result){ R0, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_object_getPanelsInColumnFiltered_result_sub_80FF614;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_sub_80FF614 call_object_getPanelsInColumnFiltered_sub_80FF614(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_sub_80FF614){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_sub_80FF614;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80FF614 call_GetPositiveSignedRNG_sub_80FF614(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80FF614){ R0, R2, R3 };
}

/* sub_80FF614: picks one panel from the column at (r2, r3) for the battle object in r5.
 * Filters by the object's alliance, falling back to a second query if the first finds nothing.
 * Outputs: r0 = low 3 bits of the picked list byte (0 if none), r1 = its high nibble,
 * r3 = |RNG / count| (or the second query's r3 when nothing was found), r5 = the object pointer
 * as the last callee left it, r7 = entry value (the original restores it with its pop). */

typedef struct {
    u32 r0, r1, r3, r5, r7;
} PanelPickResult_sub_80FF614;

/* Picks a random entry from a list of `count` packed bytes.
 * The index is RNG % count and the sign-correct quotient goes to r3, as the BIOS Div (SWI 6) does. */
static PanelPickResult_sub_80FF614 pick_random_list_entry(u32 list, u32 count) {
    PanelPickResult_sub_80FF614 out;
    s32 number = (s32)call_GetPositiveSignedRNG_sub_80FF614().r0;
    s32 divisor = (s32)count;
    s32 quotient = number / divisor;
    s32 remainder = number % divisor;
    u32 packed = LD8(list + (u32)remainder);

    out.r0 = packed & 0x7;
    out.r1 = packed >> 4;
    out.r3 = (u32)(quotient < 0 ? -quotient : quotient);
    return out;
}

static PanelPickResult_sub_80FF614 pick_random_panel_in_column(u32 column_r2, u32 column_r3,
                                                   u32 battle_obj, u32 entry_r7) {
    PanelPickResult_sub_80FF614 out;
    call_object_getPanelsInColumnIgnoreRowFiltered_result first;
    call_object_getPanelsInColumnFiltered_result_sub_80FF614 second;
    u32 list, filter, count;
    u32 obj = battle_obj;

    /* register form: the callees write their list into this stack frame through a guest pointer,
     * so the frame must stay allocated while they run */
    SP -= 0x20;
    ST32(SP, column_r2);
    ST32(SP + 4, column_r3);
    list = SP + 8;

    filter = LD8(A_dword_80FF664 + LD8(obj + oBattleObject_Alliance));
    first = call_object_getPanelsInColumnIgnoreRowFiltered(
        filter, LD8(obj + oBattleObject_PanelY), column_r2, column_r3, list);
    count = first.r0;
    obj = first.r5;

    if (count != 0) {
        out = pick_random_list_entry(list, count);
    } else {
        /* the second query reads the alliance through the r5 the first callee returned */
        filter = LD8(A_dword_80FF664 + LD8(obj + oBattleObject_Alliance));
        second = call_object_getPanelsInColumnFiltered_sub_80FF614(filter, column_r2, column_r3, list);
        count = second.r0;
        obj = second.r5;
        if (count != 0) {
            out = pick_random_list_entry(list, count);
        } else {
            out.r0 = second.r0;
            out.r1 = second.r1;
            out.r3 = second.r3;
        }
    }

    out.r5 = obj;
    out.r7 = entry_r7;

    /* register form: release the stack frame */
    SP += 0x20;
    return out;
}

Next sub_80FF614(void) {
    /* r7 is read on entry so the adapter can restore it, as the original's pop does */
    PanelPickResult_sub_80FF614 res = pick_random_panel_in_column(R2, R3, R5, R7);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_endRelatedObjectAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_battle_EndObjectCurrentAnim_80C44D2_result;
/* register form: generated wrapper: battle_EndObjectCurrentAnim_80C44D2 has no typed C interface yet */
static inline call_battle_EndObjectCurrentAnim_80C44D2_result call_battle_EndObjectCurrentAnim_80C44D2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_EndObjectCurrentAnim_80C44D2);
    return (call_battle_EndObjectCurrentAnim_80C44D2_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_endRelatedObjectAnims: end the current animation of the battle object's
 * related object and of its "extra vars" object, skipping either one when its
 * pointer is NULL. r5 on entry is the battle object.
 *
 * Outputs r1-r5: battle_EndObjectCurrentAnim_80C44D2 leaves its own r1-r5 behind,
 * and that is what callers of this routine see; when no call runs, r1-r5 pass
 * through unchanged (r4/r5 are preserved on every path). */
typedef struct {
    u32 r1, r2, r3, r4, r5;
} EndRelatedAnimsResult;

static EndRelatedAnimsResult battle_end_related_object_anims(u32 obj, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    EndRelatedAnimsResult out = { r1, r2, r3, r4, r5 };

    u32 related = LD32(obj + oBattleObject_RelatedObject2Ptr);
    if (related != 0) {
        call_battle_EndObjectCurrentAnim_80C44D2_result res = call_battle_EndObjectCurrentAnim_80C44D2(related);
        out.r1 = res.r1;
        out.r2 = res.r2;
        out.r3 = res.r3;
        out.r4 = res.r4;
        out.r5 = res.r5;
    }

    u32 extra = LD32(obj + oBattleObject_ExtraVars);
    if (extra != 0) {
        call_battle_EndObjectCurrentAnim_80C44D2_result res = call_battle_EndObjectCurrentAnim_80C44D2(extra);
        out.r1 = res.r1;
        out.r2 = res.r2;
        out.r3 = res.r3;
        out.r4 = res.r4;
        out.r5 = res.r5;
    }

    return out;
}

/* inputs: r5 (battle object), lr; outputs: r1 r2 r3 r4 r5; clobbers: nz c v r0 lr */
Next battle_endRelatedObjectAnims(void) {
    EndRelatedAnimsResult out = battle_end_related_object_anims(R5, R1, R2, R3, R4, R5);
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runStepTwice_80FF680 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5; } call_sub_80D01C8_result;
/* register form: generated wrapper: object_spawnElemWithParent has no typed C interface yet */
static inline call_sub_80D01C8_result call_sub_80D01C8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnElemWithParent);
    return (call_sub_80D01C8_result){ R1, R5 };
}

/* AI attack step executor: feeds the shared attack runner (object_spawnElemWithParent) twice.
 *
 * Both passes read the fields of the AI attack variable block (vars) fresh,
 * so any changes object_spawnElemWithParent makes to the block during pass 1 are picked up
 * by pass 2, exactly as in the original:
 *   r0 = AttackStepIndex, r1 = 2 (command type), r2 = InitFlag,
 *   r3 = TargetObjectPtr, r4 = AiDifficultyTier with a mode bit OR-ed into
 *   the upper byte (0 for pass 1, 0x100 for pass 2), r5 = the caller's r5
 *   passed through, r6 = Damage, r7 = a data word taken from the block:
 *   ScratchVar on pass 1, AiAttackParam on pass 2.
 * The runner's r1/r5 results after pass 2 are this function's outputs; the
 * pass 1 results are simply overwritten.
 */
static call_sub_80D01C8_result run_attack_step_sub_80FF680(u32 vars, u32 pass_r5, u32 mode_bit, u32 step_word) {
    u32 step_index = LD8(vars + oAIAttackVars_AttackStepIndex);
    u32 init_flag  = LD8(vars + oAIAttackVars_InitFlag);
    u32 tier       = LD8(vars + oAIAttackVars_AiDifficultyTier) | mode_bit;
    u32 target     = LD32(vars + oAIAttackVars_TargetObjectPtr);
    u32 damage     = LD32(vars + oAIAttackVars_Damage);

    return call_sub_80D01C8(step_index, 2, init_flag, target, tier, pass_r5, damage, step_word);
}

static call_sub_80D01C8_result run_attack_steps(u32 vars, u32 pass_r5) {
    /* Pass 1: step data comes from the scratch word. */
    run_attack_step_sub_80FF680(vars, pass_r5, 0x000, LD32(vars + oAIAttackVars_ScratchVar));

    /* Pass 2: step data comes from the AI attack parameter word. */
    return run_attack_step_sub_80FF680(vars, pass_r5, 0x100, LD32(vars + oAIAttackVars_AiAttackParam));
}

/* aiAttack_runStepTwice_80FF680(r5 = pass-through, r7 = AI attack vars) -> r1, r5 */
Next aiAttack_runStepTwice_80FF680(void) {
    u32 vars = R7, pass_r5 = R5, saved_r4 = R4, saved_r6 = R6;
    call_sub_80D01C8_result res = run_attack_steps(vars, pass_r5);
    R1 = res.r1;
    R5 = res.r5;
    /* The original pushes r4, r6 and r7 around the calls and pops them on
     * the way out, so these preserved registers must end as they began.
     * The wrapper call leaves object_spawnElemWithParent's own register values behind
     * (it clobbers r4/r6/r7), so restore the entry values here. */
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── battle_findForwardUsableAttackPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_battle_findPlayer_result_battle_findForwardUsableAttackPanel;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_findForwardUsableAttackPanel call_battle_findPlayer_battle_findForwardUsableAttackPanel(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_findForwardUsableAttackPanel){ R0, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_getClosestPanelMatchingRowFiltered_result;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result call_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result){ R0, R1, R2, R3, R4, R5 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_findForwardUsableAttackPanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_findForwardUsableAttackPanel call_object_getFrontDirection_battle_findForwardUsableAttackPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_findForwardUsableAttackPanel){ R0 };
}

typedef struct { u32 r0, r2, r3, r4, r5; bool c, v; } call_object_checkPanelParameters_result_battle_findForwardUsableAttackPanel;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_findForwardUsableAttackPanel call_object_checkPanelParameters_battle_findForwardUsableAttackPanel(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_findForwardUsableAttackPanel){ R0, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Find the closest usable panel directly in front of the attacker that the
 * opponent occupies. Two-stage search: first the opponent's current row/panel,
 * then a dedicated attack-panel filter; adjacent rows must be clear.
 * Returns (panel_x, panel_y, r2, self).  r0=0 means a usable panel was found. */

typedef struct {
    u32 panel_x;   /* output r0 (0 = success) */
    u32 panel_y;   /* output r1 */
    u32 extra_r2;  /* output r2 – own panel X or callee data */
    u32 self;      /* output r5 – passed through unchanged */
} ForwardPanelResult;

static ForwardPanelResult find_forward_usable_attack_panel(u32 self) {
    u32 alliance = LD8(self + oBattleObject_Alliance);

    /* Opponent's BattleObject → their current row. */
    u32 opponent = call_battle_findPlayer_battle_findForwardUsableAttackPanel(alliance ^ 1).r0;
    u32 opponent_row = LD8(opponent + oBattleObject_PanelY);

    /* --- First search: standard filter table (byte_80FF780) --- */
    u32 f1 = A_byte_80FF780 + (alliance << 3);
    call_object_getClosestPanelMatchingRowFiltered_result s1 =
        call_object_getClosestPanelMatchingRowFiltered(
            alliance, opponent_row, LD32(f1), LD32(f1 + 4));

    if (s1.r0 != 0) {
        u32 self_x = LD8(self + oBattleObject_PanelX);
        u32 self_y = LD8(self + oBattleObject_PanelY);

        /* Panel must be in our row. */
        if (s1.r1 != self_y)
            return (ForwardPanelResult){ s1.r0, s1.r1, self_x, self };

        /* Panel must be behind us (offset × front-direction ≤ 0). */
        u32 dx = s1.r0 - self_x;
        u32 front = call_object_getFrontDirection_battle_findForwardUsableAttackPanel(self).r0;
        if ((s32)(dx * front) > 0)
            return (ForwardPanelResult){ s1.r0, s1.r1, self_x, self };
    }

    /* --- Second search: attack-panel filter table (byte_80FF794) --- */
    u32 f2 = A_byte_80FF794 + (alliance << 3);
    call_object_getClosestPanelMatchingRowFiltered_result s2 =
        call_object_getClosestPanelMatchingRowFiltered(
            alliance, opponent_row, LD32(f2), LD32(f2 + 4));

    if (s2.r0 == 0)
        return (ForwardPanelResult){ 0, s2.r1, s2.r2, self };

    u32 panel_x = s2.r0;
    u32 panel_y = s2.r1;

    /* Check both adjacent rows (±1) using the standard filter. */
    u32 fc = A_byte_80FF780 + (alliance << 3);
    u32 cf2 = LD32(fc);
    u32 cf3 = LD32(fc + 4);

    call_object_checkPanelParameters_result_battle_findForwardUsableAttackPanel chk_up =
        call_object_checkPanelParameters_battle_findForwardUsableAttackPanel(panel_x, panel_y + 1, cf2, cf3);
    if (chk_up.r0 != 0)
        return (ForwardPanelResult){ panel_x, panel_y + 1, chk_up.r2, self };

    /* Second check: the original re-reads r4/r6 after the first callee.
     * checkPanelParameters outputs r4 (and preserves r6 = panel_y). */
    call_object_checkPanelParameters_result_battle_findForwardUsableAttackPanel chk_dn =
        call_object_checkPanelParameters_battle_findForwardUsableAttackPanel(panel_x, panel_y - 1, cf2, cf3);  /* asm: mov r0, r4 (= panel_x); the callee restores r4, so chk_up.r4 is the stale R4 */
    if (chk_dn.r0 != 0)
        return (ForwardPanelResult){ panel_x, panel_y - 1, chk_dn.r2, self };

    /* Both adjacent rows clear → usable attack panel found. */
    return (ForwardPanelResult){ 0, panel_y - 1, chk_dn.r2, self };
}

/* battle_findForwardUsableAttackPanel(r5 = self, r10, lr) -> r0 r1 r2 r5 */
Next battle_findForwardUsableAttackPanel(void) {
    ForwardPanelResult res = find_forward_usable_attack_panel(R5);
    R0 = res.panel_x;
    R1 = res.panel_y;
    R2 = res.extra_r2;
    R5 = res.self;
    RETURN_TO_CALLER();
}

/* ── aiAttackForwardToType5E_80FF7A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5; } call_sub_80D036C_result;
/* register form: generated wrapper: spawnType5ELinkedToObject has no typed C interface yet */
static inline call_sub_80D036C_result call_sub_80D036C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawnType5ELinkedToObject);
    return (call_sub_80D036C_result){ R1, R5 };
}

/* AI attack-state helper: read the attack's init flag and cycle timer from the
 * AI attack-vars block (r7) and hand them, together with the caller's other
 * arguments, to spawnType5ELinkedToObject.  Its results in r1 and r5 (the updated attack
 * fields) are this function's outputs.
 *
 * Note on r4: the original wraps the call in push {r4} / pop {r4}, because
 * spawnType5ELinkedToObject runs as guest code and clobbers the register.  The adapter saves
 * and restores it around the call so the preserved-register contract holds. */
static call_sub_80D036C_result forward_attack_update(u32 r0, u32 r1, u32 r3, u32 r5, u32 attack_vars)
{
    u32 init_flag = LD8(attack_vars + oAIAttackVars_InitFlag);
    u32 timer     = LD8(attack_vars + oAIAttackVars_TimerOrCycles);

    return call_sub_80D036C(r0, r1, init_flag, r3, timer, r5);
}

Next aiAttackForwardToType5E_80FF7A4(void)
{
    u32 saved_r4 = R4;   /* spawnType5ELinkedToObject clobbers r4; original push/pop preserves it */
    call_sub_80D036C_result res = forward_attack_update(R0, R1, R3, R5, R7);
    R4 = saved_r4;
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── ai_runAttackFromVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5; } call_sub_80D04DA_result;
/* register form: generated wrapper: battle_spawnObject5FAtPanel_80D04DA has no typed C interface yet */
static inline call_sub_80D04DA_result call_sub_80D04DA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject5FAtPanel_80D04DA);
    return (call_sub_80D04DA_result){ R1, R5 };
}

/* Pull the AI attack-vars (init flag, difficulty tier, damage) out of the
 * block pointed to by r7, then forward everything through to the attack
 * runner battle_spawnObject5FAtPanel_80D04DA, which returns the updated turn state in r1 and r5. */
static call_sub_80D04DA_result run_attack_from_vars(u32 arg0, u32 arg1,
                                                     u32 arg3, u32 arg5,
                                                     u32 vars)
{
    u32 initFlag       = LD8(vars + oAIAttackVars_InitFlag);
    u32 difficultyTier = LD8(vars + oAIAttackVars_AiDifficultyTier);
    u32 damage         = LD32(vars + oAIAttackVars_Damage);

    return call_sub_80D04DA(arg0, arg1, initFlag, arg3,
                            difficultyTier, arg5, damage);
}

/* ai_runAttackFromVars(r0, r1, r3, r5, r7) -> r1, r5; r4/r6 preserved */
Next ai_runAttackFromVars(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    call_sub_80D04DA_result result = run_attack_from_vars(R0, R1, R3, R5, R7);
    R1 = result.r1;
    R5 = result.r5;
    R4 = saved_r4;   /* original pushed/popped these around the call */
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── stub_noop_80FFA1A ── */
/* stub_noop_80FFA1A: an empty stub — it returns immediately to its caller
 * (push {lr} / pop {pc}, i.e. a plain return with no effect). */

static void sub_80FFA1A_body(void) {
    /* nothing happens */
}

/* stub_noop_80FFA1A() -> no outputs */
Next stub_noop_80FFA1A(void) {
    sub_80FFA1A_body();
    RETURN_TO_CALLER();
}

/* ── object_initCollisionSelfDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_object_initCollisionSelfDamage(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r4, r6, r7; } call_sub_801DC7C_result;
/* register form: generated wrapper: battle_statusListClaimSlot_801DC7C has no typed C interface yet */
static inline call_sub_801DC7C_result call_sub_801DC7C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_statusListClaimSlot_801DC7C);
    return (call_sub_801DC7C_result){ R4, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r6, r7; bool c, v; } call_object_updateCollisionData_result;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result call_object_updateCollisionData(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result){ R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline void call_object_setCollisionRegion_object_initCollisionSelfDamage(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
}

struct init_self_damage_result {
    u32 r0;
    u32 r1;
    u32 r2;
    bool carry;
};

/* Initialise collision data for self-damage on a battle object.
 * Clears a flag, resets battle_statusListClaimSlot_801DC7C state, updates collision regions,
 * then writes the object's own damage/stamina-counter field into its
 * collision-data block (low halfword → SelfDamage, low byte → Stamina
 * counter disabler). */
static struct init_self_damage_result object_initCollisionSelfDamage_impl(u32 battleObj) {
    call_object_clearFlag_object_initCollisionSelfDamage(0x40, battleObj);
    call_sub_801DC7C(0, 0, battleObj);
    call_object_updateCollisionData(1, 2, 3, battleObj);
    call_object_setCollisionRegion_object_initCollisionSelfDamage(1, battleObj);

    /* Split the 32-bit field: low 16 → halfword store, high 16 → remaining value */
    u32 field  = LD32(battleObj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    u32 low16  = field & 0xFFFF;
    u32 high16 = field >> 16;
    u32 colPtr = LD32(battleObj + oBattleObject_CollisionDataPtr);

    ST16(colPtr + oCollisionData_SelfDamage, low16);
    /* strb stores the low byte of the halfword, i.e. field & 0xFF */
    ST8(colPtr + oCollisionData_StaminaDamageCounterDisabler, low16);

    struct init_self_damage_result res;
    res.r0    = low16;
    res.r1    = high16;
    res.r2    = colPtr;
    /* Carry from the final LSR #16: bit 15 of the pre-shift 32-bit value */
    res.carry = (field >> 15) & 1;
    return res;
}

/* object_initCollisionSelfDamage(r5 = battleObject) -> r0 r1 r2 r3 r4 r6 r7 nz c v */
Next object_initCollisionSelfDamage(void) {
    struct init_self_damage_result r = object_initCollisionSelfDamage_impl(R5);
    R0 = r.r0;
    R1 = r.r1;
    R2 = r.r2;
    SET_FLAGS_NZ(r.r1);
    cpu.c = r.carry;
    RETURN_TO_CALLER();
}

/* ── sub_80FFA54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FFA54;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FFA54 call_sub_800FE28_sub_80FFA54(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FFA54){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FFA54(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* sub_800FE28 computes a base value from the data table at dword_80FFA74
 * (palette-like entries 0x12,0x18,0x1E,0x24) and the object in r5.
 * If the object's flag has bits 13 or 15 set (0xA000), 60 is added.
 * Returns the adjusted value in r0. */
static u32 sub_80FFA54_typed(u32 object) {
    u32 value = call_sub_800FE28_sub_80FFA54(A_dword_80FFA74, object).r0;

    if (call_object_getFlag_sub_80FFA54(object) & 0xA000)
        value += 0x3C;

    return value;
}

/* sub_80FFA54(r5 = object) -> r0 */
Next sub_80FFA54(void) {
    R0 = sub_80FFA54_typed(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FFA78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FFA78;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FFA78 call_sub_800FE28_sub_80FFA78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FFA78){ R0, R2 };
}

/* sub_80FFA78: tail helper that hands the constant table at dword_80FFA88
 * (a 0xC101216 word) to sub_800FE28 along with the caller's r5, and passes
 * the callee's r0 back to the caller. r2 is also left as sub_800FE28 set it,
 * but r2 is a clobber for every caller, so it is not carried through. */
static u32 sub_80FFA78_body(u32 r5) {
    return call_sub_800FE28_sub_80FFA78(A_dword_80FFA88, r5).r0;
}

/* sub_80FFA78(r5) -> r0 */
Next sub_80FFA78(void) {
    R0 = sub_80FFA78_body(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FFA8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FFA8C;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FFA8C call_sub_800FE28_sub_80FFA8C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FFA8C){ R0, R2 };
}

/* sub_80FFA8C: hands sub_800FE28 the address of a small 4-entry data table
 * (byte_80FFA9C) together with the caller's r5, and returns its result.
 * r5 is only forwarded; the original lets the callee have it. */
static u32 sub_80FFA8C_body(u32 arg_r5) {
    return call_sub_800FE28_sub_80FFA8C(A_byte_80FFA9C, arg_r5).r0;
}

/* sub_80FFA8C(r5) -> r0 */
Next sub_80FFA8C(void) {
    R0 = sub_80FFA8C_body(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FFAA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FFAA0;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FFAA0 call_sub_800FE28_sub_80FFAA0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FFAA0){ R0, R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80FFAA0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* sub_80FFAA0 - look up a value through sub_800FE28 (given the data table at
 * dword_80FFAC0 and the caller's r5), then add 0x3C if the object's 0xA000
 * status flag is set. Returns the resulting value in r0. */
static u32 sub_80FFAA0_body(u32 r5) {
    u32 value = call_sub_800FE28_sub_80FFAA0(A_dword_80FFAC0, r5).r0;

    /* object_getFlag: bit set means Z clear, so a nonzero result adds the bonus */
    if (call_object_getFlag_sub_80FFAA0(r5) & 0xA000u)
        value += 0x3C;

    return value;
}

Next sub_80FFAA0(void) {
    R0 = sub_80FFAA0_body(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80FFAC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_sub_80FFAC4;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_sub_80FFAC4 call_sub_800FE28_sub_80FFAC4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_sub_80FFAC4){ R0, R2 };
}

/* Loads the address of the 4-byte value 0x12181E24 (a packed list of four
 * flag/event IDs) and hands it, along with r5, to sub_800FE28, returning
 * that call's result. Effectively "check the flag list at dword_80FFAD4". */

static u32 sub_80FFAC4_body(u32 r5_value) {
    return call_sub_800FE28_sub_80FFAC4(A_dword_80FFAD4, r5_value).r0;
}

/* sub_80FFAC4(r5) -> r0 */
Next sub_80FFAC4(void) {
    R0 = sub_80FFAC4_body(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectHasExtraVars ── */
/* Does the battle object carry any extra-variables bits?
 * (reads oBattleObject_ExtraVars; yields 1 when nonzero, else 0) */
static u32 battle_object_has_extra_vars(u32 object) {
    return LD32(object + oBattleObject_ExtraVars) != 0;
}

/* battle_objectHasExtraVars(r5 = object) -> r0 */
Next battle_objectHasExtraVars(void) {
    R0 = battle_object_has_extra_vars(R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadAttackParamPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battle_aiGetVersionedTableEntry_800FE12_result_battle_aiLoadAttackParamPair;
/* register form: generated wrapper: battle_aiGetVersionedTableEntry_800FE12 has no typed C interface yet */
static inline call_battle_aiGetVersionedTableEntry_800FE12_result_battle_aiLoadAttackParamPair call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParamPair(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_aiGetVersionedTableEntry_800FE12);
    return (call_battle_aiGetVersionedTableEntry_800FE12_result_battle_aiLoadAttackParamPair){ R0, R2 };
}

/* battle_aiLoadAttackParamPair: 080FFAF8-080FFB26 THUMB, bn6f asm31.s:160396
 * Looks up the two halves of an attack's damage parameters (one table entry per
 * half, indexed by attack number), packs them into one word with the second half
 * in the high 16 bits, and stores it in the AI attack-vars block.
 * Returns that attack-vars block. */
static u32 ai_load_attack_damage_pair(u32 attackIndex, u32 battleObject) {
    u32 firstEntry, secondEntry, damage, attackVars;

    /* Each table entry is 8 bytes, so scale the index. */
    firstEntry = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParamPair(
        attackIndex * 8 + A_byte_80FFB54, battleObject).r0;
    secondEntry = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParamPair(
        attackIndex * 8 + A_byte_80FFB6C, battleObject).r0;

    damage = firstEntry | (secondEntry << 16);

    /* Attack vars live at a fixed offset inside the object's AI data block. */
    attackVars = LD32(battleObject + oBattleObject_AIDataPtr) + 0xA0;
    ST32(attackVars + oAIAttackVars_Damage, damage);
    return attackVars;
}

/* battle_aiLoadAttackParamPair(r0 = attack index, r5 = battle object) -> r3 = attack-vars block */
Next battle_aiLoadAttackParamPair(void) {
    R3 = ai_load_attack_damage_pair(R0, R5);
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchByHitElement_80FFB88 ── */
/* ai_attackDispatchByHitElement_80FFB88 -- AI attack dispatch by hit element.
 *
 * r7 points to the AI attack variables; the HitElement byte selects one of
 * three handler routines through the table at off_80FFB9C:
 *   +0: ai_attackStepReservePanel   +4: ai_attackStrikeStep   +8: ai_attackStepTick_80FFC5E
 * The index is used unscaled (the original's `ldr r1,[r1,r0]` does not shift
 * it), so HitElement already holds a byte offset into the table. The handler
 * is entered with r0 = element and r1 = its own table entry, exactly as the
 * original leaves them after `ldrb r0` / `ldr r1,[r1,r0]`.
 *
 * The original is a tail call: it pushes {r7,lr}, calls the handler with
 * lr = 0x80FFB94 (the following `pop {r7,pc}`), and that pop both restores
 * r7 and jumps straight to this function's caller. So the handler's results
 * in r1 and r5/r8-r12 must flow through untouched, r7 must come back as it
 * came in, and the return goes to the incoming lr. Nothing here touches any
 * of those registers: they still hold their entry values when the guest call
 * runs, and RETURN_TO_CALLER() uses the incoming lr.
 */

/* register form: the callee address comes from the element jump table at
 * run time, so there is no single callee to have a generated wrapper; the
 * call must also run in the guest registers so the handler's r1/r5/r8-r12
 * results are left standing for this function's caller. */
static void dispatch_hit_element_handler_sub_80FFB88(u32 attackVars) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80FFB9C + element);

    R0 = element;   /* handler argument: the hit element byte */
    R1 = handler;   /* the original still holds the target address in r1 */
    GUEST_CALL_ADDR(handler);
}

/* ai_attackDispatchByHitElement_80FFB88(r4, r5, r6, r7 = AI attack vars, lr) -> r1 r5 r8 r9 r10 r11 r12 */
Next ai_attackDispatchByHitElement_80FFB88(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    dispatch_hit_element_handler_sub_80FFB88(R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepReservePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result_ai_attackStepReservePanel;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_ai_attackStepReservePanel call_object_canMove_ai_attackStepReservePanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_ai_attackStepReservePanel){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_ai_attackStepReservePanel;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_ai_attackStepReservePanel call_object_reservePanel_ai_attackStepReservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_ai_attackStepReservePanel){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackStepReservePanel;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackStepReservePanel call_object_setFlag1_ai_attackStepReservePanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackStepReservePanel){ R1, R2 };
}

/* Result of the indirect panel-choose callback (X coordinate, Y coordinate). */
typedef struct { u32 panel_x, panel_y; } panel_choose_result;

/*
 * Call the panel-choose callback through its runtime function pointer.
 * register form: indirect call via GUEST_CALL_ADDR on the callback address;
 * after the call R0 holds the X coordinate and R1 holds the Y coordinate.
 */
static panel_choose_result call_panel_choose_callback_ai_attackStepReservePanel(u32 target, u32 callback, u32 tbl0, u32 tbl1) {
    panel_choose_result res;
    R0 = target;
    R1 = callback;
    R2 = tbl0;
    R3 = tbl1;
    GUEST_CALL_ADDR(callback);
    res.panel_x = R0;
    res.panel_y = R1;
    return res;
}

/*
 * AI attack step: reserve a panel for the attacker.
 *
 * On the first call (AttackElement == 0) the step initializes the element,
 * asks object_canMove whether the attacker can slide, and if so uses an
 * alliance-keyed table plus a PanelChooseCallback to pick a target panel.
 * The chosen panel is stored and reserved, sliding is disabled, and the
 * attack animation (CurAnim 4) is started with a 2-frame step timer.
 *
 * On subsequent calls the step timer is decremented; when it hits zero or
 * below, HitElement is set to 4 (fire the attack hitbox).
 *
 * r4, r6, lr are unused inputs kept for convention; r5 is the attacker's
 * battle object, r7 is the AI attack variables struct.
 */
static void ai_attack_step_reserve_panel(u32 r4, u32 r5, u32 r6, u32 r7, u32 lr) {
    (void)r4; (void)r6; (void)lr;

    if (LD8(r7 + oAIAttackVars_AttackElement) != 0) {
        /* Timer is active: count it down each frame. */
        s32 timer = (s32)LD16(r7 + oAIAttackVars_StepTimer) - 1;
        ST16(r7 + oAIAttackVars_StepTimer, (u32)timer);
        if (timer > 0)
            return;
        /* Timer expired: mark the hit element. */
        ST16(r7 + oAIAttackVars_HitElement, 4);
        return;
    }

    /* First invocation: initialize the attack element. */
    ST8(r7 + oAIAttackVars_AttackElement, 4);

    if (call_object_canMove_ai_attackStepReservePanel(r5).z) {
        /* Cannot move: abandon with a long duration and hit element 8. */
        ST16(r7 + oAIAttackVars_AttackDuration, 0x3C);
        ST16(r7 + oAIAttackVars_HitElement, 8);
        return;
    }

    /* Look up the panel-search range for this alliance (two u32 per entry). */
    u32 alliance = LD8(r5 + oBattleObject_Alliance);
    u32 entry = A_byte_80FFC08 + (alliance << 3);
    u32 tbl0 = LD32(entry);
    u32 tbl1 = LD32(entry + 4);

    /* Invoke the panel-choose callback with target object and range info. */
    u32 target = LD32(r7 + oAIAttackVars_TargetObjectPtr);
    u32 callback = LD32(r7 + oAIAttackVars_PanelChooseCallback);
    panel_choose_result pick = call_panel_choose_callback_ai_attackStepReservePanel(target, callback, tbl0, tbl1);

    if (pick.panel_x == 0) {
        /* Callback found no valid panel: abandon. */
        ST16(r7 + oAIAttackVars_AttackDuration, 0x3C);
        ST16(r7 + oAIAttackVars_HitElement, 8);
        return;
    }

    /* Store the chosen panel and reserve it for the attacker. */
    ST8(r5 + oBattleObject_FuturePanelX, pick.panel_x);
    ST8(r5 + oBattleObject_FuturePanelY, pick.panel_y);
    call_object_reservePanel_ai_attackStepReservePanel(pick.panel_x, pick.panel_y, r5);

    /* Disable sliding, begin attack animation, set 2-frame step timer. */
    call_object_setFlag1_ai_attackStepReservePanel(OBJECT_FLAGS_CANNOT_SLIDE, r5);
    ST8(r5 + oBattleObject_CurAnim, 4);
    ST16(r7 + oAIAttackVars_StepTimer, 2);
}

Next ai_attackStepReservePanel(void) {
    ai_attack_step_reserve_panel(R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── ai_attackStrikeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_attackStrikeStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackStrikeStep call_object_removePanelReserve_ai_attackStrikeStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackStrikeStep){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_attackStrikeStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_attackStrikeStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_attackStrikeStep call_object_updateCollisionPanels_ai_attackStrikeStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_attackStrikeStep){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_attackStrikeStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_attackStrikeStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackStrikeStep call_object_setFlag1_ai_attackStrikeStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackStrikeStep){ R1, R2 };
}

/* ai_attackStrikeStep — one AI step of the "strike" attack.
 *
 * r5 = battle object, r7 = the object's AI attack variables.
 *
 * While AttackElement is still 0 the strike has not begun: pick the strike
 * element, play the attack animation, move the object onto the panel that was
 * reserved in advance (freeing the reservation), refresh its coordinates and
 * collision panels, mark it as currently moving, and start a 2-frame step
 * timer.  Afterwards the step timer counts down; when it reaches zero the hit
 * element is recorded so the strike connects on the next damage step.
 *
 * r1 on exit is simply whatever object_setFlag1 left behind on the frames
 * where it runs (the original never computes an r1 result itself); on the
 * countdown frames r1 is untouched, exactly as in the original. */
#define AI_STRIKE_ELEMENT       4u  /* AttackElement value while striking  */
#define AI_STRIKE_START_TIMER   2u  /* initial StepTimer after starting    */
#define AI_STRIKE_HIT_ELEMENT   8u  /* HitElement stored when timer lapses */

static void ai_attack_strike_step(u32 obj, u32 vars) {
    u32 element = LD8(vars + oAIAttackVars_AttackElement);

    if (element != 0) {
        /* Strike already underway: tick the timer down, and once it expires
           record the hit element (bgt: keep waiting only while it is > 0). */
        u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
        ST16(vars + oAIAttackVars_StepTimer, timer);
        if ((s32)timer > 0)
            return;
        ST16(vars + oAIAttackVars_HitElement, AI_STRIKE_HIT_ELEMENT);
        return;
    }

    /* Begin the strike: switch element and animation, then step onto the
       panel reserved on the previous frames. */
    ST8(vars + oAIAttackVars_AttackElement, AI_STRIKE_ELEMENT);
    ST8(obj + oBattleObject_CurAnim, 3);

    u32 nextX = LD8(obj + oBattleObject_FuturePanelX);
    u32 nextY = LD8(obj + oBattleObject_FuturePanelY);
    ST8(obj + oBattleObject_PanelX, nextX);
    ST8(obj + oBattleObject_PanelY, nextY);

    call_object_removePanelReserve_ai_attackStrikeStep(nextX, nextY, obj);
    call_object_setCoordinatesFromPanels_ai_attackStrikeStep(obj);
    call_object_updateCollisionPanels_ai_attackStrikeStep(obj);
    call_object_clearFlag_ai_attackStrikeStep(0x40, obj);
    call_object_setFlag1_ai_attackStrikeStep(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    ST16(vars + oAIAttackVars_StepTimer, AI_STRIKE_START_TIMER);
}

/* inputs: r5 r7 lr; outputs: r1 (via the object_setFlag1 callee on the
 * start path); clobbers: nz c v r0 r2 r3 lr; preserved: r4 r6 */
Next ai_attackStrikeStep(void) {
    ai_attack_strike_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTick_80FFC5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80FFC5E;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80FFC5E call_object_exitAttackState_sub_80FFC5E(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80FFC5E){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance one AI attack step for an object.
 *
 * r7 points at the object's AI attack vars, r5 at the battle object, r6 is a
 * companion pointer passed through to the exit routine.
 *
 * If no attack element is queued yet, start one: set the element to 4, put the
 * object into animation 0 and load the step timer from the attack duration.
 * Otherwise count the step timer down; when it reaches zero, hand the attack
 * state back to object_exitAttackState, which also produces the r1 result.
 * On the paths that skip the call, r1 passes through unchanged.
 */
static u32 ai_attack_step_sub_80FFC5E(u32 object, u32 companion, u32 vars, u32 out_r1) {
    u32 element = LD8(vars + oAIAttackVars_AttackElement);

    if (element == 0) {
        /* No attack queued: begin a new one. */
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST8(object + oBattleObject_CurAnim, 0);
        ST16(vars + oAIAttackVars_StepTimer,
             LD16(vars + oAIAttackVars_AttackDuration));
        return out_r1;
    }

    /* Attack in progress: tick the timer and exit the attack state at zero. */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);

    if ((s32)timer > 0)
        return out_r1;

    return call_object_exitAttackState_sub_80FFC5E(object, companion, vars).r1;
}

/* ai_attackStepTick_80FFC5E(r5 = object, r6 = companion, r7 = AI attack vars) -> r1 */
Next ai_attackStepTick_80FFC5E(void) {
    R1 = ai_attack_step_sub_80FFC5E(R5, R6, R7, R1);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchElementAttackStep_80FFC82 ── */
/* AI attack dispatcher (ai_dispatchElementAttackStep_80FFC82).
 *
 * r7 points at the AI's attack variables; the hitElement byte stored there
 * selects one of five attack step routines from the jump table at
 * off_80FFC94:
 *   0 ai_panelTargetAttackStep   1 ai_attackStep_80FFD20      2 ai_chargeAttack_step_80FFD6A
 *   3 ai_chargeShotAttackStep    4 ai_chipAttackTick
 * The chosen step runs with the element in r0, its own table entry in r1 and
 * the rest of the incoming state (r2 r3 r5 r6 r7 r10) unchanged. r7 is
 * preserved for the caller: the original pushes it before the call and pops
 * it afterwards. */

/* register form: the step routine is picked at run time through the game's
 * jump table, so it can only be invoked by address. The pass-through state
 * (r2 r3 r5 r6 r7 r10) is set explicitly so the step sees exactly what the
 * original would have handed it, and r7 is restored after the call just as
 * the original's pop {r7} does. */
static void dispatch_attack_step_sub_80FFC82(u32 element, u32 hitVars, u32 r2, u32 r3,
                                 u32 r5, u32 r6, u32 r10) {
    u32 target = LD32(A_off_80FFC94 + element);

    R0 = element;
    R1 = target;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R6 = r6;
    R7 = hitVars;
    R10 = r10;
    GUEST_CALL_ADDR(target);
    R7 = hitVars;   /* pop {r7}: hand the caller its r7 back */
}

/* Look up the step for the current hit element and run it. */
static void element_attack_step(u32 hitVars, u32 r2, u32 r3, u32 r5, u32 r6, u32 r10) {
    u32 element = LD8(hitVars + oAIAttackVars_HitElement);
    dispatch_attack_step_sub_80FFC82(element, hitVars, r2, r3, r5, r6, r10);
}

/* ai_dispatchElementAttackStep_80FFC82(r2, r3, r5, r6, r7 = AIAttackVars, r10) -> r1 r5 r8 r9 r10 r11 r12
 * All outputs are whatever the dispatched step leaves behind. */
Next ai_dispatchElementAttackStep_80FFC82(void) {
    element_attack_step(R7, R2, R3, R5, R6, R10);
    RETURN_TO_CALLER();
}

/* ── ai_panelTargetAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_ai_panelTargetAttackStep;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_ai_panelTargetAttackStep call_object_canMove_ai_panelTargetAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_ai_panelTargetAttackStep){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_ai_panelTargetAttackStep;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_ai_panelTargetAttackStep call_object_reservePanel_ai_panelTargetAttackStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_ai_panelTargetAttackStep){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_panelTargetAttackStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_panelTargetAttackStep call_object_setFlag1_ai_panelTargetAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_panelTargetAttackStep){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_panelTargetAttackStep;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_panelTargetAttackStep call_object_exitAttackState_ai_panelTargetAttackStep(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_panelTargetAttackStep){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the alliance's panel-choose routine is reached through
 * `bx r1` with the address loaded from oAIAttackVars_PanelChooseCallback,
 * so no generated wrapper covers it. It is called as
 *   r0 = target object, r1 = the callback address itself,
 *   r2/r3 = the alliance's panel-table entry,
 * and it returns the chosen panel in r0 (x coordinate) and r1 (y coordinate),
 * so both registers must be read back after the call. */
static void call_panel_choose_callback(u32 callback, u32 target,
                                       u32 entry_lo, u32 entry_hi,
                                       u32 *out_x, u32 *out_y) {
    R0 = target;
    R1 = callback;
    R2 = entry_lo;
    R3 = entry_hi;
    GUEST_CALL_ADDR(callback);
    *out_x = R0;
    *out_y = R1;
}

/* One step of the AI's "walk to the target's panel and strike" attack.
 *
 * r5 = battle object, r6 = attack phase argument, r7 = AI attack variables.
 *
 * First invocation (AttackElement == 0): latch the element id, make sure the
 * object is able to move, then ask the alliance's panel-choose callback for a
 * destination panel. If one is chosen, store it as the future panel, reserve
 * it, forbid sliding and start the wind-up animation with a 2-frame timer.
 * If the object cannot move or no panel was chosen, abandon the attack.
 * Later invocations (AttackElement != 0): tick the step timer down once per
 * call; when it runs out, record the hit element so the attack itself fires
 * on the next step. */
static void ai_panel_target_attack_step(u32 object, u32 phase, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackElement) != 0) {
        /* Wind-up in progress: decrement the timer; the original compares the
         * full 32-bit decremented value with bgt, so only a timer of 0 or 1
         * counts as expired. */
        u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
        ST16(vars + oAIAttackVars_StepTimer, timer);
        if ((s32)timer > 0)
            return;
        ST16(vars + oAIAttackVars_HitElement, 4);
        return;
    }

    /* First activation: remember the element so later steps take the timer
     * path above. */
    ST8(vars + oAIAttackVars_AttackElement, 4);

    if (call_object_canMove_ai_panelTargetAttackStep(object).z) {
        /* Object cannot move: give up and leave the attack state. */
        ST8(vars + oAIAttackVars_HasMoved, 0);
        call_object_exitAttackState_ai_panelTargetAttackStep(object, phase, vars);
        return;
    }

    /* The panel-choose routine descriptors are looked up per alliance
     * (one 8-byte entry each: a pair of words passed in r2/r3). */
    u32 entry = A_byte_80FFD10 + (LD8(object + oBattleObject_Alliance) << 3);
    u32 entry_lo = LD32(entry);
    u32 entry_hi = LD32(entry + 4);

    u32 pick_x, pick_y;
    call_panel_choose_callback(LD32(vars + oAIAttackVars_PanelChooseCallback),
                               LD32(vars + oAIAttackVars_TargetObjectPtr),
                               entry_lo, entry_hi, &pick_x, &pick_y);

    if (pick_x == 0) {
        /* Callback found no usable panel: give up and leave the attack state. */
        ST8(vars + oAIAttackVars_HasMoved, 0);
        call_object_exitAttackState_ai_panelTargetAttackStep(object, phase, vars);
        return;
    }

    /* Move to the chosen panel and lock the object in place. */
    ST8(object + oBattleObject_FuturePanelX, pick_x);
    ST8(object + oBattleObject_FuturePanelY, pick_y);
    call_object_reservePanel_ai_panelTargetAttackStep(pick_x, pick_y, object);
    call_object_setFlag1_ai_panelTargetAttackStep(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Begin the wind-up: attack animation, clear scratch, mark as moved and
     * start the 2-frame step timer. */
    ST8(object + oBattleObject_CurAnim, 4);
    ST32(vars + oAIAttackVars_ScratchVar, 0);
    ST8(vars + oAIAttackVars_HasMoved, 1);
    ST16(vars + oAIAttackVars_StepTimer, 2);
}

/* ai_panelTargetAttackStep: r5 = battle object, r6 = attack phase,
 * r7 = AI attack variables. Outputs r1/r5/r8-r12 are left exactly as the
 * original leaves them (r1 and r5 come back from the callees themselves),
 * and the flags are clobbered, so nothing needs to be written here. */
Next ai_panelTargetAttackStep(void) {
    ai_panel_target_attack_step(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackStep_80FFD20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_80FFD20;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80FFD20 call_object_removePanelReserve_sub_80FFD20(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80FFD20){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_80FFD20(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_80FFD20;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_80FFD20 call_object_updateCollisionPanels_sub_80FFD20(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_80FFD20){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_80FFD20(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80FFD20;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80FFD20 call_object_setFlag1_sub_80FFD20(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80FFD20){ R1, R2 };
}

/* AI attack step: first frame reserves panels and starts the attack animation;
 * subsequent frames tick a countdown timer and finish the attack when it expires. */
static void ai_attack_step_sub_80FFD20(u32 battle_obj, u32 ai_vars) {
    if (LD8(ai_vars + oAIAttackVars_AttackElement) != 0) {
        /* Countdown path: decrement timer, end attack when it reaches 0. */
        s32 new_timer = (s32)(u32)LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
        ST16(ai_vars + oAIAttackVars_StepTimer, (u16)new_timer);
        if (new_timer > 0)
            return;
        ST8(battle_obj + oBattleObject_CurAnim, 0);
        ST16(ai_vars + oAIAttackVars_HitElement, 8);
        return;
    }

    /* Init path: choose element, play attack anim, commit panel destination. */
    ST8(ai_vars + oAIAttackVars_AttackElement, 4);
    ST8(battle_obj + oBattleObject_CurAnim, 3);

    u8 panel_x = LD8(battle_obj + oBattleObject_FuturePanelX);
    u8 panel_y = LD8(battle_obj + oBattleObject_FuturePanelY);
    ST8(battle_obj + oBattleObject_PanelX, panel_x);
    ST8(battle_obj + oBattleObject_PanelY, panel_y);

    call_object_removePanelReserve_sub_80FFD20(panel_x, panel_y, battle_obj);
    call_object_setCoordinatesFromPanels_sub_80FFD20(battle_obj);
    call_object_updateCollisionPanels_sub_80FFD20(battle_obj);

    /* Clear panel-occupied flag, set "currently moving" flag (also sets R1 output). */
    call_object_clearFlag_sub_80FFD20(0x40, battle_obj);
    call_object_setFlag1_sub_80FFD20(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_obj);

    ST16(ai_vars + oAIAttackVars_StepTimer, 2);
}

/* ai_attackStep_80FFD20(r5 = battle object, r7 = AI attack vars) -> r1 */
Next ai_attackStep_80FFD20(void) {
    ai_attack_step_sub_80FFD20(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttack_step_80FFD6A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80FFD6A;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80FFD6A call_object_getFrontDirection_sub_80FFD6A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80FFD6A){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r4; bool z, n, c, v; } call_object_highlightPanelRegion_result_sub_80FFD6A;
/* register form: generated wrapper: object_highlightPanelRegion has no typed C interface yet */
static inline call_object_highlightPanelRegion_result_sub_80FFD6A call_object_highlightPanelRegion_sub_80FFD6A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelRegion);
    return (call_object_highlightPanelRegion_result_sub_80FFD6A){ R0, R1, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * AI attack-step logic: manages the charge timer, cycles, and panel highlight
 * for the current attack. Called each frame while an attack is in progress.
 *
 * r5 = battle object, r7 = AI attack vars; returns r1 (from highlight, or passthrough).
 */
static u32 ai_attack_step_sub_80FFD6A(u32 battleObj, u32 aiVars, u32 r1In) {
    u8 element = LD8(aiVars + oAIAttackVars_AttackElement);

    if (element == 0) {
        /* First invocation: initialize attack element, timer, and cycle counter. */
        ST8(aiVars + oAIAttackVars_AttackElement, 4);
        ST16(aiVars + oAIAttackVars_StepTimer, LD8(aiVars + oAIAttackVars_AttackBoost2));
        ST16(aiVars + oAIAttackVars_ChargeCycles, 0);
        return r1In;
    }

    /* Tick down the step timer. */
    s32 timer = (s32)LD16(aiVars + oAIAttackVars_StepTimer) - 1;
    ST16(aiVars + oAIAttackVars_StepTimer, timer);
    if (timer <= 0) {
        /* Timer expired: record the hit element and stop. */
        ST16(aiVars + oAIAttackVars_HitElement, 0xC);
        return r1In;
    }

    /* Advance the charge cycle counter; skip highlight on every 4th tick. */
    u32 newCycles = LD16(aiVars + oAIAttackVars_ChargeCycles) + 1;
    ST16(aiVars + oAIAttackVars_ChargeCycles, newCycles);
    if ((newCycles >> 2) & 1)
        return r1In;

    /* Highlight the panel directly in front of the battle object. */
    u32 dir = call_object_getFrontDirection_sub_80FFD6A(battleObj).r0;
    u32 x = dir + LD8(battleObj + oBattleObject_PanelX);
    u32 y = LD8(battleObj + oBattleObject_PanelY);
    u16 alliance = LD16(battleObj + oBattleObject_AllianceAndDirectionFlip);

    call_object_highlightPanelRegion_result_sub_80FFD6A hl = call_object_highlightPanelRegion_sub_80FFD6A(x, y, 6, alliance);
    return hl.r1;
}

/* ai_chargeAttack_step_80FFD6A(r5 = battleObj, r7 = aiVars) -> r1 */
Next ai_chargeAttack_step_80FFD6A(void) {
    R1 = ai_attack_step_sub_80FFD6A(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── ai_chargeShotAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_battle_spawnRelatedType4Object_result;
/* register form: generated wrapper: battle_spawnRelatedType4Object has no typed C interface yet */
static inline call_battle_spawnRelatedType4Object_result call_battle_spawnRelatedType4Object(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnRelatedType4Object);
    return (call_battle_spawnRelatedType4Object_result){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; } call_object_setCounterTime_result_ai_chargeShotAttackStep;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_ai_chargeShotAttackStep call_object_setCounterTime_ai_chargeShotAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_ai_chargeShotAttackStep){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r5; } call_ai_attackSpawnThreeAhead_result;
/* register form: generated wrapper: ai_attackSpawnThreeAhead has no typed C interface yet */
static inline call_ai_attackSpawnThreeAhead_result call_ai_attackSpawnThreeAhead(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackSpawnThreeAhead);
    return (call_ai_attackSpawnThreeAhead_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_ai_chargeShotAttackStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_chargeShotAttackStep call_PlaySoundEffect_ai_chargeShotAttackStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_chargeShotAttackStep){ R1, R2, R3, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHARGE_ELEMENT_ARMED   4
#define CHARGE_ANIM_CHARGING   6
#define CHARGE_ANIM_FIRING     7
#define CHARGE_SOUND_FIRE      0xBA
#define CHARGE_COUNTER_TIME    0xC
#define CHARGE_TIMER_BIAS      0xF
#define CHARGE_HIT_ELEMENT     0x10

/* r1 is the value the step leaves in r1. r4 is the caller's value, which the
 * original's push/pop restores on every path. */
typedef struct {
    u32 r1;
    u32 r4;
} charge_step_result;

/* Charge-shot attack step. Uses the same AI attack vars as the other attack steps.
 * Arming happens on the first step. Later steps count the 16-bit step timer down
 * and fire when it reaches the cycle count. */
static charge_step_result ai_charge_shot_attack_step(u32 spawnArg1, u32 spawnArg2, u32 spawnArg3,
                                                     u32 entryR4, u32 battleObj, u32 attackVars)
{
    charge_step_result res;
    res.r4 = entryR4;

    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        /* First step: arm the charge, spawn the charge effect, start the countdown. */
        ST8(attackVars + oAIAttackVars_AttackElement, CHARGE_ELEMENT_ARMED);
        ST8(battleObj + oBattleObject_CurAnim, CHARGE_ANIM_CHARGING);

        call_battle_spawnRelatedType4Object_result spawn =
            call_battle_spawnRelatedType4Object(spawnArg1, spawnArg2, spawnArg3, 0, battleObj);
        battleObj = spawn.r5;
        attackVars = spawn.r7;
        ST32(attackVars + oAIAttackVars_ScratchVar, spawn.r0);

        call_object_setCounterTime_result_ai_chargeShotAttackStep counter =
            call_object_setCounterTime_ai_chargeShotAttackStep(CHARGE_COUNTER_TIME, battleObj);

        u32 cycles = LD8(attackVars + oAIAttackVars_TimerOrCycles);
        ST16(attackVars + oAIAttackVars_StepTimer, cycles + CHARGE_TIMER_BIAS);
        res.r1 = counter.r1;
        return res;
    }

    /* Later steps: count the 16-bit step timer down. A zero timer wraps to
     * 0xFFFFFFFF in the original's 32-bit register, so keep the same width here. */
    u32 stepTimer = (u32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, stepTimer);
    u32 cycles = LD8(attackVars + oAIAttackVars_TimerOrCycles);

    if (stepTimer == cycles) {
        /* Countdown reached the cycle count: fire the shot. */
        call_ai_attackSpawnThreeAhead_result ahead =
            call_ai_attackSpawnThreeAhead(battleObj, attackVars);
        battleObj = ahead.r5;
        ST8(battleObj + oBattleObject_CurAnim, CHARGE_ANIM_FIRING);

        call_PlaySoundEffect_result_ai_chargeShotAttackStep sound = call_PlaySoundEffect_ai_chargeShotAttackStep(CHARGE_SOUND_FIRE, ahead.r2);
        res.r1 = sound.r1;
        return res;
    }

    if ((s32)stepTimer > 0) {
        res.r1 = cycles;
        return res;
    }

    /* Countdown ran out without reaching the cycle count: set the hit element. */
    ST16(attackVars + oAIAttackVars_HitElement, CHARGE_HIT_ELEMENT);
    res.r1 = cycles;
    return res;
}

/* ai_chargeShotAttackStep(r1, r2, r3, r4 (preserved), r5 = battle object, r7 = attack vars) -> r1 */
Next ai_chargeShotAttackStep(void) {
    /* register form: the spawn wrapper overwrites r4 and the original restores it with pop,
     * so the entry value is passed in and written back after the call. */
    charge_step_result res = ai_charge_shot_attack_step(R1, R2, R3, R4, R5, R7);
    R1 = res.r1;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── ai_chipAttackTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_sub_80E71B8_result;
/* register form: generated wrapper: battle_markObjectDead_80E71B8 has no typed C interface yet */
static inline call_sub_80E71B8_result call_sub_80E71B8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_markObjectDead_80E71B8);
    return (call_sub_80E71B8_result){ R1 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_chipAttackTick;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_chipAttackTick call_object_exitAttackState_ai_chipAttackTick(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_chipAttackTick){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One tick of the AI's chip-attack state (r5 = battle object, r6 = context
 * passed through to the exit routine, r7 = AI attack vars).
 *
 * When the attack element is still unset this is the first tick: pick the
 * element, switch to the wind-up animation and start the step timer at 40.
 * Otherwise count the timer down each tick and leave the attack state once
 * it reaches zero.
 *
 * r1 is the function's only live output; it comes from whichever callee runs
 * and passes through untouched on ticks that call nothing. */
static u32 chip_attack_tick_impl(u32 r1, u32 obj, u32 aux, u32 ai) {
    u32 element = LD8(ai + oAIAttackVars_AttackElement);

    if (element == 0) {
        /* First tick: arm the attack (element 4, idle anim, 40-tick timer). */
        ST8(ai + oAIAttackVars_AttackElement, 4);
        ST8(obj + oBattleObject_CurAnim, 0);
        ST16(ai + oAIAttackVars_StepTimer, 0x28);

        u32 scratch = LD32(ai + oAIAttackVars_ScratchVar);
        if (scratch != 0)
            return call_sub_80E71B8(scratch).r1;
        return r1;
    } else {
        /* Later ticks: tick the timer down; exit the attack when it hits 0. */
        u32 timer = LD16(ai + oAIAttackVars_StepTimer) - 1;
        ST16(ai + oAIAttackVars_StepTimer, timer);
        if ((s32)timer > 0)
            return r1;
        return call_object_exitAttackState_ai_chipAttackTick(obj, aux, ai).r1;
    }
}

/* ai_chipAttackTick(r5 = battle object, r6, r7 = AI attack vars) -> r1 */
Next ai_chipAttackTick(void) {
    R1 = chip_attack_tick_impl(R1, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackHitElementBranchTable ── */
/*
 * AI "attack hit" state dispatch. The AI work area's HitElement byte selects
 * one of four state handlers from the table at off_80FFE38; the original
 * tail-calls it (mov lr,pc / bx r1, with its epilogue pop {r7,pc} returning
 * straight to this function's caller), so r1/r5/r8/r9/r10/r11/r12 end up
 * holding whatever the chosen handler leaves behind.
 */

/* register form: the call goes through the branch table at off_80FFE38 (no
 * wrapper exists for the four handlers) and the handlers keep their working
 * state in r5-r12, so the guest registers must be live across the call;
 * typed C cannot express this call. */
static void call_hit_element_handler(u32 handler, u32 hit_element,
                                     u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = hit_element;      /* the original leaves HitElement in r0 for the handler */
    R1 = handler;          /* the table entry is still in r1 at the branch */
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    R7 = r7;               /* pop {r7,pc}: r7 is preserved across the handler */
}

/* Look up the handler for the current HitElement and run it. */
static void ai_hit_element_branch(u32 r5, u32 r6, u32 r7, u32 r10) {
    u32 hit_element = LD8(r7 + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80FFE38 + hit_element);   /* table index is a byte offset */
    call_hit_element_handler(handler, hit_element, r5, r6, r7, r10);
}

/* ai_attackHitElementBranchTable(r5, r6, r7 = AI attack vars, r10):
 * tail-call the handler selected by HitElement. */
Next ai_attackHitElementBranchTable(void) {
    ai_hit_element_branch(R5, R6, R7, R10);
    RETURN_TO_CALLER();
}

/* ── ai_attackDelayHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_sub_80D29B2_result;
/* register form: generated wrapper: sub_80D29B2 has no typed C interface yet */
static inline call_sub_80D29B2_result call_sub_80D29B2(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80D29B2);
    return (call_sub_80D29B2_result){ R1 };
}

/* AI attack state "delay before the hit lands".
 * r7 points to the enemy AI's attack variables. On the first call with no
 * element queued yet it starts the attack (element 4, 5-step timer) and, if
 * the AI's scratch flag says so, notifies sub_80D29B2. Every call then counts
 * the timer down; once it reaches zero the hit element is set to 4, i.e. the
 * hit actually comes out.
 *
 * Returns the value the caller should see in r1: unchanged on entry except on
 * the path that runs sub_80D29B2, where it is that call's r1 result. */
static u32 ai_attack_delay_hit(u32 r1, u32 vars) {
    /* First entry: arm the attack. */
    if (LD8(vars + oAIAttackVars_AttackElement) == 0) {
        ST8(vars + oAIAttackVars_AttackElement, 4);
        ST16(vars + oAIAttackVars_StepTimer, 5);

        u32 notify = LD32(LD32(vars + oAIAttackVars_ScratchVar));
        if (notify != 0)
            r1 = call_sub_80D29B2(notify).r1;
    }

    /* Count the delay down; the hit lands when it expires. */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) - 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer <= 0)
        ST16(vars + oAIAttackVars_HitElement, 4);

    return r1;
}

/* ai_attackDelayHit(r7 = AI attack vars) -> r1 (flags clobbered, unused by callers) */
Next ai_attackDelayHit(void) {
    R1 = ai_attack_delay_hit(R1, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80FFE72 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_battle_getPanelBehindScanHit_result;
/* register form: generated wrapper: battle_getPanelBehindScanHit has no typed C interface yet */
static inline call_battle_getPanelBehindScanHit_result call_battle_getPanelBehindScanHit(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getPanelBehindScanHit);
    return (call_battle_getPanelBehindScanHit_result){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_sub_80FFE72;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_80FFE72 call_object_setCounterTime_sub_80FFE72(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_80FFE72){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; } call_ai_highlightTargetPanel_result;
/* register form: generated wrapper: ai_highlightTargetPanel has no typed C interface yet */
static inline call_ai_highlightTargetPanel_result call_ai_highlightTargetPanel(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_highlightTargetPanel);
    return (call_ai_highlightTargetPanel_result){ R1, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_80FFE72;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_80FFE72 call_object_exitAttackState_sub_80FFE72(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_80FFE72){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-phase AI for one battle object. battle_obj is the object (r5) and attack_vars
 * its AI attack-variable block (r7). The first pass arms the attack: it picks the target
 * panel and starts the counter. Later passes count down the step timer and, on some
 * charge cycles, re-highlight the target panel. */
static void ai_attack_tick_sub_80FFE72(u32 battle_obj, u32 attack_vars) {
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);

        /* The callee may change r5/r6/r7, so use the values it returns. */
        call_battle_getPanelBehindScanHit_result hit =
            call_battle_getPanelBehindScanHit(battle_obj);
        ST8(hit.r7 + oAIAttackVars_TargetPanelX, hit.r0);

        if (hit.r0 == 0) {
            /* No panel found: leave the attack state. */
            call_object_exitAttackState_sub_80FFE72(hit.r5, hit.r6, hit.r7);
            return;
        }

        ST8(hit.r5 + oBattleObject_CurAnim, 5);
        call_object_setCounterTime_sub_80FFE72(0x12, hit.r5);
        ST16(hit.r7 + oAIAttackVars_StepTimer, LD8(hit.r7 + oAIAttackVars_AttackBoost2));
        ST16(hit.r7 + oAIAttackVars_ChargeCycles, 0);
        return;
    }

    /* Attack already armed: count down the step timer. */
    s32 step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)step_timer);
    if (step_timer <= 0) {
        ST16(attack_vars + oAIAttackVars_HitElement, 8);
        return;
    }

    u32 charge_cycles = LD16(attack_vars + oAIAttackVars_ChargeCycles) + 1;
    ST16(attack_vars + oAIAttackVars_ChargeCycles, (u16)charge_cycles);

    /* The original shifts right by 3 and skips when the carry-out (bit 2) is set. */
    if ((charge_cycles & 4) == 0)
        call_ai_highlightTargetPanel(battle_obj, attack_vars);
}

/* sub_80FFE72(r5 = battle object, r7 = attack vars) -> r1 r3 r5 (set by the callees) */
Next sub_80FFE72(void) {
    ai_attack_tick_sub_80FFE72(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_findClosestPanelOnObjectRow_8100070 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_getClosestPanelMatchingRowFiltered_result_sub_8100070;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result_sub_8100070 call_object_getClosestPanelMatchingRowFiltered_sub_8100070(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result_sub_8100070){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel lookup result: object_getClosestPanelMatchingRowFiltered reports the
 * panel it picked in r0/r1 (position/coordinates as the battle engine uses). */
typedef struct { u32 r0, r1; } closest_panel_result;

/* Find the panel closest to (x, y) on the row taken from row_src's byte at
 * +0x13, considering only panels that match self_obj's alliance. */
static closest_panel_result find_closest_panel(u32 row_src, u32 x, u32 y, u32 self_obj) {
    u32 row      = LD8(row_src + 0x13);
    u32 alliance = LD8(self_obj + oBattleObject_Alliance);

    call_object_getClosestPanelMatchingRowFiltered_result_sub_8100070 res =
        call_object_getClosestPanelMatchingRowFiltered_sub_8100070(alliance, row, x, y);

    closest_panel_result out;
    out.r0 = res.r0;
    out.r1 = res.r1;
    return out;
}

/* battle_findClosestPanelOnObjectRow_8100070(r0 = row source object, r2/r3 = x/y position, r5 = asking object)
 * -> r0/r1 = closest matching panel, r5 passed through unchanged.
 * The callee leaves r2/r3/r4/r5 alone, so r5 needs no re-write here. */
Next battle_findClosestPanelOnObjectRow_8100070(void) {
    closest_panel_result res = find_closest_panel(R0, R2, R3, R5);
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnThreeAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackSpawnThreeAhead;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackSpawnThreeAhead call_object_getFrontDirection_ai_attackSpawnThreeAhead(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackSpawnThreeAhead){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_object_spawnCollisionRegion_result;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result call_object_spawnCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result){ R1, R2, R3, R4, R5, R6 };
}

/*
 * AI attack action: lays down a line of collision regions one, two and three
 * panels in front of the acting battle object, re-reading the object's facing
 * direction before each spawn.
 *
 * The attribute word (r4) and the damage value (r6) are only loaded as call
 * arguments here; the original keeps them in saved registers and pops them
 * back before returning, so their entry values are threaded through the typed
 * function and written back by the adapter alongside the real results.
 */

/* r4 argument for object_spawnCollisionRegion: the region's attribute word. */
#define AHEAD_REGION_ATTR   0x4050301u
/* r7 argument for object_spawnCollisionRegion: the region's length in panels. */
#define AHEAD_REGION_LENGTH 3u

/* Everything the adapter must write back: the final spawn's r1/r2 results plus
 * the registers the original restores from its stack frame on the way out. */
struct AttackSpawnResult {
    u32 r1;
    u32 r2;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
};

/* Spawn one collision region `step` panels in front of battleObj, configured
 * from the attack parameters in attackVars. Returns the spawn call's result
 * registers (only the final spawn's r1/r2 are used by the caller). */
static call_object_spawnCollisionRegion_result spawn_ahead_panel(
        u32 battleObj, u32 attackVars, u32 step) {
    u32 direction = call_object_getFrontDirection_ai_attackSpawnThreeAhead(battleObj).r0;
    u32 x = direction * step + LD8(battleObj + oBattleObject_PanelX);
    u32 y = LD8(battleObj + oBattleObject_PanelY);
    u32 initFlag = LD8(attackVars + oAIAttackVars_InitFlag);
    u32 damage = LD32(attackVars + oAIAttackVars_Damage);
    return call_object_spawnCollisionRegion(x, y, initFlag, 0, AHEAD_REGION_ATTR,
                                            battleObj, damage, AHEAD_REGION_LENGTH);
}

/* Spawn the three-panel line ahead of the object. r4Entry/r6Entry are the
 * entry values of r4/r6, which the original pops back before returning. */
static struct AttackSpawnResult ai_attackSpawnThreeAhead_impl(
        u32 battleObj, u32 attackVars, u32 r4Entry, u32 r6Entry) {
    struct AttackSpawnResult out;
    call_object_spawnCollisionRegion_result last;

    (void)spawn_ahead_panel(battleObj, attackVars, 1);   /* one panel ahead   */
    (void)spawn_ahead_panel(battleObj, attackVars, 2);   /* two panels ahead  */
    last = spawn_ahead_panel(battleObj, attackVars, 3);  /* three panels ahead */

    out.r1 = last.r1;       /* result registers of the final spawn call     */
    out.r2 = last.r2;
    out.r4 = r4Entry;       /* saved registers the original pops on return  */
    out.r5 = battleObj;
    out.r6 = r6Entry;
    out.r7 = attackVars;
    return out;
}

/* ai_attackSpawnThreeAhead(r5 = battle object, r7 = attack vars) -> r1 r2 r5 */
Next ai_attackSpawnThreeAhead(void) {
    u32 r4Entry = R4, r6Entry = R6;
    struct AttackSpawnResult out = ai_attackSpawnThreeAhead_impl(R5, R7, r4Entry, r6Entry);
    R1 = out.r1, R2 = out.r2, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battle_getPanelBehindScanHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5, r6, r7; } call_battle_scanPanelsInFront_800D58C_result;
/* register form: generated wrapper: battle_scanPanelsInFront_800D58C has no typed C interface yet */
static inline call_battle_scanPanelsInFront_800D58C_result call_battle_scanPanelsInFront_800D58C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_scanPanelsInFront_800D58C);
    return (call_battle_scanPanelsInFront_800D58C_result){ R0, R1, R3, R5, R6, R7 };
}

typedef struct { u32 r0; } call_object_getEnemyDirection_result_battle_getPanelBehindScanHit;
/* register form: generated wrapper: object_getEnemyDirection has no typed C interface yet */
static inline call_object_getEnemyDirection_result_battle_getPanelBehindScanHit call_object_getEnemyDirection_battle_getPanelBehindScanHit(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getEnemyDirection);
    return (call_object_getEnemyDirection_result_battle_getPanelBehindScanHit){ R0 };
}

/* battle_getPanelBehindScanHit: scan the panels in front. If a hit is found,
 * return it minus the enemy's direction (the panel behind the hit). Otherwise
 * return the scan result unchanged (0). */
static u32 get_panel_behind_scan_hit(u32 scan_arg_r5) {
    call_battle_scanPanelsInFront_800D58C_result scan =
        call_battle_scanPanelsInFront_800D58C(scan_arg_r5);
    u32 hit = scan.r0;

    if (hit == 0)
        return hit;

    /* The enemy direction query takes r5 as left by the scan. */
    u32 enemy_direction = call_object_getEnemyDirection_battle_getPanelBehindScanHit(scan.r5).r0;
    return hit - enemy_direction;
}

/* battle_getPanelBehindScanHit(r5 = scan argument) -> r0 */
Next battle_getPanelBehindScanHit(void) {
    R0 = get_panel_behind_scan_hit(R5);
    RETURN_TO_CALLER();
}

/* ── ai_highlightTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; bool z, n, c, v; } call_object_highlightPanelRegion_result;
/* register form: generated wrapper: object_highlightPanelRegion has no typed C interface yet */
static inline call_object_highlightPanelRegion_result call_object_highlightPanelRegion(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelRegion);
    return (call_object_highlightPanelRegion_result){ R0, R1, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Highlight the panel the AI is currently targeting.
 * r5 = battle object (its alliance/flip word selects the highlight side),
 * r7 = AI attack state (TargetPanelX is the column to flash),
 * constants 2 and 5 give the highlight region its width and height.
 * Returns whatever object_highlightPanelRegion left in r1 (the only output callers use). */
static u32 highlight_target_panel(u32 objectPtr, u32 attackVarsPtr) {
    u32 panelX   = LD8(attackVarsPtr + oAIAttackVars_TargetPanelX);
    u32 alliance = LD16(objectPtr + oBattleObject_AllianceAndDirectionFlip);

    return call_object_highlightPanelRegion(panelX, 2, 5, alliance).r1;
}

/* ai_highlightTargetPanel(r5 = battle object, r7 = AI attack vars) -> r1 */
Next ai_highlightTargetPanel(void) {
    R1 = highlight_target_panel(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnObject8dAtPanelWithDamage_result;
/* register form: generated wrapper: battle_spawnObject8dAtPanelWithDamage has no typed C interface yet */
static inline call_battle_spawnObject8dAtPanelWithDamage_result call_battle_spawnObject8dAtPanelWithDamage(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject8dAtPanelWithDamage);
    return (call_battle_spawnObject8dAtPanelWithDamage_result){ R1, R2, R3, R5, R7 };
}

/* Spawn the attack's damaging object (type 8d) on the AI's target panel.
 * r3 is handed through to the spawn routine untouched; owner is the attacking object (r5).
 * The spawn routine leaves the output registers (r1, r3, r5, r7) behind itself. */
static void attack_target_panel(u32 spawn_arg, u32 owner, u32 attack_vars) {
    u32 panel_x = LD8(attack_vars + oAIAttackVars_TargetPanelX);
    u32 panel_y = LD8(attack_vars + oAIAttackVars_TargetPanelY);
    u32 init_flag = LD8(attack_vars + oAIAttackVars_InitFlag);
    u32 damage = LD32(attack_vars + oAIAttackVars_Damage);

    call_battle_spawnObject8dAtPanelWithDamage(panel_x, panel_y, init_flag, spawn_arg,
                                               0, owner, damage);
}

/* ai_attackTargetPanel(r3 = spawn argument, r5 = attacking object, r7 = AI attack vars) */
Next ai_attackTargetPanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    attack_target_panel(R3, R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_colonelPanelAttackSetTimers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_colonelPanelAttackSetTimers;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_colonelPanelAttackSetTimers call_sub_800FE28_ai_colonelPanelAttackSetTimers(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_colonelPanelAttackSetTimers){ R0, R2 };
}

/* Set the timers for Colonel's panel attack: pass the packed timer table
 * (four bytes of 0x1E, i.e. 30 each) to sub_800FE28 and return its r0.
 * actor is the r5 context that sub_800FE28 works on. */
static u32 colonel_panel_attack_set_timers(u32 actor) {
    return call_sub_800FE28_ai_colonelPanelAttackSetTimers(A_dword_81014BC, actor).r0;
}

/* ai_colonelPanelAttackSetTimers(r5 = actor) -> r0 */
Next ai_colonelPanelAttackSetTimers(void) {
    R0 = colonel_panel_attack_set_timers(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getColonelAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_getColonelAttackDuration;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_getColonelAttackDuration call_sub_800FE28_ai_getColonelAttackDuration(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_getColonelAttackDuration){ R0, R2 };
}

/* Colonel's attack duration: sub_800FE28 picks this attacker's entry from the
 * duration data (0x0A0C1014, one byte per entry: 0x14, 0x10, 0x0C, 0x0A).
 * r5 is the AI's battle object, which the lookup reads. */
static u32 get_colonel_attack_duration(u32 battle_object) {
    return call_sub_800FE28_ai_getColonelAttackDuration(A_dword_810150C, battle_object).r0;
}

/* ai_getColonelAttackDuration(r5 = battle object) -> r0 = duration */
Next ai_getColonelAttackDuration(void) {
    R0 = get_colonel_attack_duration(R5);
    RETURN_TO_CALLER();
}

/* ── ai_colonelPanelAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_colonelPanelAttackParams;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_colonelPanelAttackParams call_sub_800FE28_ai_colonelPanelAttackParams(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_colonelPanelAttackParams){ R0, R2 };
}

/* Pick Colonel's panel attack parameter from his four-entry table
 * (30, 24, 16, 12). sub_800FE28 chooses the entry for this battle object. */
static u32 colonel_panel_attack_params(u32 battle_object) {
    return call_sub_800FE28_ai_colonelPanelAttackParams(A_byte_8101580, battle_object).r0;
}

/* ai_colonelPanelAttackParams(r5 = battle object) -> r0 */
Next ai_colonelPanelAttackParams(void) {
    R0 = colonel_panel_attack_params(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getOpponentNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_result;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result){ R0, R1, R6 };
}

/* Offset of the byte read from the opposing navi's battle stats. */
#define OPPONENT_NAVI_STAT_OFFSET 0x20

/* Return byte 0x20 of the battle stats of the navi on the other side from `object`.
 * r1 and r6 are left as GetBattleNaviStatsByte leaves them. */
static u32 get_opponent_navi_stats_byte(u32 object) {
    u32 opponent_alliance = LD8(object + oBattleObject_Alliance) ^ 1;

    return call_GetBattleNaviStatsByte(opponent_alliance, OPPONENT_NAVI_STAT_OFFSET).r0;
}

/* ai_getOpponentNaviStatsByte(r5 = battle object) -> r0 */
Next ai_getOpponentNaviStatsByte(void) {
    R0 = get_opponent_navi_stats_byte(R5);
    RETURN_TO_CALLER();
}

/* ── ai_invokeAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5; } call_battle_initObjectType54_result;
/* register form: generated wrapper: battle_initObjectType54 has no typed C interface yet */
static inline call_battle_initObjectType54_result call_battle_initObjectType54(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initObjectType54);
    return (call_battle_initObjectType54_result){ R3, R5 };
}

/* Spawn the attack object for an AI-controlled attacker, using the parameters
 * held in its attack variables (init flag, difficulty tier, damage, target).
 * r0, r1, r3 and the attacker object are handed on to the spawner untouched. */
static void invoke_attack(u32 arg0, u32 arg1, u32 arg3, u32 attacker, u32 attackVars) {
    u32 initFlag = LD8(attackVars + oAIAttackVars_InitFlag);
    u32 difficultyTier = LD8(attackVars + oAIAttackVars_AiDifficultyTier);
    u32 damage = LD32(attackVars + oAIAttackVars_Damage);
    u32 target = LD32(attackVars + oAIAttackVars_TargetObjectPtr);

    call_battle_initObjectType54(arg0, arg1, initFlag, arg3,
                                 difficultyTier, attacker, damage, target);
}

/* ai_invokeAttack(r0, r1, r3, r5 = attacker, r7 = attack vars) -> r3, r5 from the spawner.
 * r4, r6 and r7 are returned to the caller unchanged. */
Next ai_invokeAttack(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    invoke_attack(R0, R1, R3, R5, R7);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_actionParalyzeSetAnim14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battleObject_actionParalyze_80175B8_result;
/* register form: generated wrapper: battleObject_actionParalyze_80175B8 has no typed C interface yet */
static inline call_battleObject_actionParalyze_80175B8_result call_battleObject_actionParalyze_80175B8(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_actionParalyze_80175B8);
    return (call_battleObject_actionParalyze_80175B8_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { PARALYZE_ANIM = 0x14 };

/* Run the shared paralyze action step, then show the paralyze animation (0x14)
 * on the battle object. Returns the animation number, which the original leaves in r0. */
static u32 paralyze_and_set_anim(u32 state, u32 object, u32 r7, u32 r8) {
    /* The shared step hands back r5, the object the animation is written to. */
    u32 updated_object = call_battleObject_actionParalyze_80175B8(state, object, r7, r8).r5;

    ST8(updated_object + oBattleObject_CurAnim, PARALYZE_ANIM);
    return PARALYZE_ANIM;
}

/* battleObject_actionParalyzeSetAnim14(r4, r5 = battle object, r7, r8) -> r0, NZ;
 * the other registers and C/V are as the shared paralyze step leaves them. */
Next battleObject_actionParalyzeSetAnim14(void) {
    R0 = paralyze_and_set_anim(R4, R5, R7, R8);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_applyAttackDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5, r7; } call_battle_spawnObjectBDFromTemplate_result;
/* register form: generated wrapper: battle_spawnObjectBDFromTemplate has no typed C interface yet */
static inline call_battle_spawnObjectBDFromTemplate_result call_battle_spawnObjectBDFromTemplate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObjectBDFromTemplate);
    return (call_battle_spawnObjectBDFromTemplate_result){ R1, R3, R5, R7 };
}

/* Spawn the BD battle object that deals this attack's damage on the target panel.
 * r3, r4 and r5 are passed through unchanged from the caller to the spawner.
 * The spawner's r1/r3/r5/r7 results stay in place for our caller. */
static void apply_attack_damage(u32 attackVars, u32 spawnArg3, u32 spawnArg4, u32 attacker) {
    u32 panelX = LD8(attackVars + oAIAttackVars_TargetPanelX);
    u32 panelY = LD8(attackVars + oAIAttackVars_TargetPanelY);
    u32 initFlag = LD8(attackVars + oAIAttackVars_InitFlag);
    u32 damage = LD32(attackVars + oAIAttackVars_Damage);

    call_battle_spawnObjectBDFromTemplate(panelX, panelY, initFlag, spawnArg3,
                                          spawnArg4, attacker, damage);
}

/* ai_applyAttackDamage(r3, r4, r5, r7 = attack vars) -> r1, r3, r5, r7 (from the spawner) */
Next ai_applyAttackDamage(void) {
    u32 callerR6 = R6;   /* the spawner takes the damage in r6; our caller keeps its own */
    apply_attack_damage(R7, R3, R4, R5);
    R6 = callerR6;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sub_800FE28_result_ai_getAttackDuration;
/* register form: generated wrapper: sub_800FE28 has no typed C interface yet */
static inline call_sub_800FE28_result_ai_getAttackDuration call_sub_800FE28_ai_getAttackDuration(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800FE28);
    return (call_sub_800FE28_result_ai_getAttackDuration){ R0, R2 };
}

/* Look up how long this AI's attack lasts. sub_800FE28 picks the value for the
 * battle object from the table list at off_8106B54 (a single entry, byte_8080C0C). */
static u32 get_attack_duration(u32 battle_object) {
    return call_sub_800FE28_ai_getAttackDuration(A_off_8106B54, battle_object).r0;
}

/* ai_getAttackDuration(r5 = battle object) -> r0 = attack duration */
Next ai_getAttackDuration(void) {
    R0 = get_attack_duration(R5);
    RETURN_TO_CALLER();
}

/* ── ai_attackSweepTick ── */
/* Value left in r0 when the sweep ends (also stored as the next HitElement halfword). */
#define SWEEP_END_VALUE 0xC

/* Count down the sweep attack's step timer. When it runs out, put the attacker back on
 * animation 0 and write the end-of-sweep value to the attack variables.
 * *timerBefore receives the timer's value from before this tick (for the flags).
 * Returns the new timer while it is still running, else SWEEP_END_VALUE. */
static u32 tick_attack_sweep(u32 object, u32 attackVars, u32 *timerBefore) {
    u32 timer = LD16(attackVars + oAIAttackVars_StepTimer);
    u32 remaining = timer - 1;

    *timerBefore = timer;
    ST16(attackVars + oAIAttackVars_StepTimer, remaining);
    if ((s32)remaining > 0)
        return remaining;

    ST8(object + oBattleObject_CurAnim, 0);
    ST16(attackVars + oAIAttackVars_HitElement, SWEEP_END_VALUE);
    return SWEEP_END_VALUE;
}

/* ai_attackSweepTick(r5 = battle object, r7 = AI attack vars) -> r0, flags */
Next ai_attackSweepTick(void) {
    u32 timerBefore;

    R0 = tick_attack_sweep(R5, R7, &timerBefore);
    SET_FLAGS_CMP(timerBefore, 1);  /* C and V come from the timer decrement */
    SET_FLAGS_NZ(R0);               /* N and Z match r0 on both paths */
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerClearHitElement ── */
/* Count down the current attack step. When the timer runs out, put the user back
 * into animation 0 and set the attack's hit element to 0xC.
 * *oldTimer receives the timer value from before the decrement (for the flags).
 * Returns the new timer while it is still running, else the hit element written. */
static u32 step_timer_clear_hit_element(u32 object, u32 attackVars, u32 *oldTimer) {
    u32 timer = LD16(attackVars + oAIAttackVars_StepTimer);
    u32 remaining = timer - 1;
    u32 hitElement = 0xC;

    *oldTimer = timer;
    ST16(attackVars + oAIAttackVars_StepTimer, remaining);
    if ((s32)remaining > 0)
        return remaining;

    ST8(object + oBattleObject_CurAnim, 0);
    ST16(attackVars + oAIAttackVars_HitElement, hitElement);
    return hitElement;
}

/* ai_attackStepTimerClearHitElement(r5 = battle object, r7 = AI attack vars) -> r0, flags */
Next ai_attackStepTimerClearHitElement(void) {
    u32 oldTimer;
    R0 = step_timer_clear_hit_element(R5, R7, &oldTimer);
    SET_FLAGS_CMP(oldTimer, 1);   /* C and V come from the timer decrement */
    SET_FLAGS_NZ(R0);             /* N and Z match r0 on both paths */
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatch_8108F50 ── */
/* Jump table at 0x08108F68 is indexed by the state byte directly (byte offsets 0, 4, 8
 * into the 3-entry pointer array).  Each handler is called with the full register file
 * intact, matching the original mov-lr / bx-r1 dispatch pattern. */

/* register form: dispatches to the battle-state handler identified by its byte-offset
 * in the 3-entry jump table (0 = battleObject_initNaviObject_8016F56, 4 = battle_8108F74, 8 = battleObject_destroy_8016C4E). */
static void call_battle_state_handler(u32 state) {
    if (state == 0)
        GUEST_CALL(battleObject_initNaviObject_8016F56);
    else if (state == 4)
        GUEST_CALL(battle_8108F74);
    else /* state == 8 */
        GUEST_CALL(battleObject_destroy_8016C4E);
}

/* register form: calls battleObject_updateSprite_8016E64 outside this file, which has no typed C interface yet
 * (post-dispatch update that drives enemy attack animations). */
static void call_post_dispatch_update(void) {
    GUEST_CALL(battleObject_updateSprite_8016E64);
}

/* Dispatch a battle object to the handler for its current state, then run the
 * post-dispatch animation/processing step.  Both callees may modify the full
 * register file, so results flow through R0–R12 and flags transparently. */
static void battle_object_dispatch(u32 battle_obj) {
    u32 state = LD8(battle_obj + oBattleObject_CurState);
    call_battle_state_handler(state);
    call_post_dispatch_update();
}

/* battleObject_dispatch_8108F50(r5 = BattleObject ptr) -> all regs + flags */
Next battleObject_dispatch_8108F50(void) {
    battle_object_dispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battle_8108F74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_enemy_applyVersionChange_81095D0_result;
/* register form: generated wrapper: enemy_applyVersionChange_81095D0 has no typed C interface yet */
static inline call_enemy_applyVersionChange_81095D0_result call_enemy_applyVersionChange_81095D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(enemy_applyVersionChange_81095D0);
    return (call_enemy_applyVersionChange_81095D0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_battleObject_processCollisionResultsForEnemy_801ABB8_result;
/* register form: generated wrapper: battleObject_processCollisionResultsForEnemy_801ABB8 has no typed C interface yet */
static inline call_battleObject_processCollisionResultsForEnemy_801ABB8_result call_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_processCollisionResultsForEnemy_801ABB8);
    return (call_battleObject_processCollisionResultsForEnemy_801ABB8_result){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3; } call_battle_clearObjectStatusFlagsAndTimers_801A264_result;
/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline call_battle_clearObjectStatusFlagsAndTimers_801A264_result call_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
    return (call_battle_clearObjectStatusFlagsAndTimers_801A264_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_8108F74;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_8108F74 call_PlaySoundEffect_battle_8108F74(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_8108F74){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_battle_clearCollisionQueue_result;
/* register form: generated wrapper: battle_clearCollisionQueue has no typed C interface yet */
static inline call_battle_clearCollisionQueue_result call_battle_clearCollisionQueue(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearCollisionQueue);
    return (call_battle_clearCollisionQueue_result){ R3 };
}

typedef struct { u32 r0, r2, r3, r4; } call_battle_slowTickTimers_result;
/* register form: generated wrapper: battle_slowTickTimers has no typed C interface yet */
static inline call_battle_slowTickTimers_result call_battle_slowTickTimers(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_slowTickTimers);
    return (call_battle_slowTickTimers_result){ R0, R2, R3, R4 };
}

/* register form: generated wrapper: ai_setExtraVar24 has no typed C interface yet */
static inline void call_ai_setExtraVar24(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_setExtraVar24);
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_battleObject_applyHPAndHandleSpecial_800E2FC_result_battle_8108F74;
/* register form: generated wrapper: battleObject_applyHPAndHandleSpecial_800E2FC has no typed C interface yet */
static inline call_battleObject_applyHPAndHandleSpecial_800E2FC_result_battle_8108F74 call_battleObject_applyHPAndHandleSpecial_800E2FC_battle_8108F74(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_applyHPAndHandleSpecial_800E2FC);
    return (call_battleObject_applyHPAndHandleSpecial_800E2FC_result_battle_8108F74){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3; } call_battle_recoverFromHit_result;
/* register form: generated wrapper: battle_recoverFromHit has no typed C interface yet */
static inline call_battle_recoverFromHit_result call_battle_recoverFromHit(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_recoverFromHit);
    return (call_battle_recoverFromHit_result){ R3 };
}

/* register form: generated wrapper: sub_811060A has no typed C interface yet */
static inline void call_sub_811060A(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_811060A);
}

/* register form: generated wrapper: battle_clearObjByte67 has no typed C interface yet */
static inline void call_battle_clearObjByte67(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjByte67);
}

typedef struct { u32 r3; } call_battle_settleCollisionCounters_result;
/* register form: generated wrapper: battle_settleCollisionCounters has no typed C interface yet */
static inline call_battle_settleCollisionCounters_result call_battle_settleCollisionCounters(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_settleCollisionCounters);
    return (call_battle_settleCollisionCounters_result){ R3 };
}

/* register form: generated wrapper: battle_setByte67ToOne has no typed C interface yet */
static inline void call_battle_setByte67ToOne(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_setByte67ToOne);
}

typedef struct { u32 r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_801B1C4_result;
/* register form: generated wrapper: battle_801B1C4 has no typed C interface yet */
static inline call_battle_801B1C4_result call_battle_801B1C4(u32 r0, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_801B1C4);
    return (call_battle_801B1C4_result){ R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8; } call_object_presentCollisionData_result;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result call_object_presentCollisionData(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result){ R1, R2, R3, R5, R6, R7, R8 };
}

/* Registers a virus AI hook may leave behind for object_presentCollisionData. */
typedef struct {
    u32 r1, r5, r8;
} AiHookRegs;

/* Run the per-virus collision hook from off_81091D0 (the original's `mov lr, pc; bx r0`).
 * register form: the hook is reached through a code address, and whatever it leaves in
 * r1/r5/r8 feeds object_presentCollisionData, so those registers are read back here.
 * r4 (the hook's view of the AI index * 4) is put back afterwards. */
static AiHookRegs run_virus_ai_hook(u32 hook, u32 index4, u32 obj) {
    u32 saved_r4 = R4;
    R0 = hook;
    R4 = index4;
    R5 = obj;
    GUEST_CALL_ADDR(hook);
    AiHookRegs out = { R1, R5, R8 };
    R4 = saved_r4;
    return out;
}

/* Per-virus reactions to this frame's collision results, chosen by the virus's NameID.
 * r4 is the value the collision pass left in r4; the HP-refill call receives it.
 * Returns the object pointer as the callees leave it. */
static u32 apply_virus_collision_reactions(u32 obj, u32 r4) {
    u32 name = LD16(obj + oBattleObject_NameID);

    if (name == 0x49) {
        u32 coll = LD32(obj + oBattleObject_CollisionDataPtr);
        if (LD16(coll + 0x84) != 0)
            return obj;
        if (LD16(coll + 0x80) != 0) {
            u32 r2 = call_battle_clearObjectStatusFlagsAndTimers_801A264(obj).r2;
            obj = call_PlaySoundEffect_battle_8108F74(0x6E, r2).r5;
        }
        call_battle_clearCollisionQueue(obj);
        return obj;
    }

    /* Value compared against the 0x61..0x66 range: the NameID, or the
     * slow-tick result when the 0xA3..0xA8 branch falls through. */
    s32 kind = (s32)name;

    if ((s32)name >= 0xA3 && (s32)name <= 0xA8) {
        u32 coll = LD32(obj + oBattleObject_CollisionDataPtr);
        if (LD32(coll + oCollisionData_FlagsFromCollision) & 2)
            ST16(obj + oBattleObject_HP, 0);   /* instant KO flag */
        if ((s32)LD16(coll + 0x80) <= 1)
            return obj;
        call_battle_slowTickTimers_result tick = call_battle_slowTickTimers(obj);
        r4 = tick.r4;
        if (tick.r0 == 0) {
            call_ai_setExtraVar24(obj);
            obj = call_PlaySoundEffect_battle_8108F74(0xCC + 0xFF, tick.r2).r5;
            return obj;
        }
        kind = (s32)tick.r0;
    }

    if (kind >= 0x61 && kind <= 0x66) {
        u32 coll = LD32(obj + oBattleObject_CollisionDataPtr);
        if (LD16(coll + 0x88) == 0)
            return obj;
        /* Refill HP to max and recover from the hit. */
        obj = call_battleObject_applyHPAndHandleSpecial_800E2FC_battle_8108F74(
                  LD16(obj + oBattleObject_MaxHP), 0, r4, obj).r5;
        call_battle_recoverFromHit(obj);
        call_sub_811060A(obj);
        return obj;
    }

    name = LD16(obj + oBattleObject_NameID);
    if ((s32)name >= 0x43 && (s32)name <= 0x48) {
        call_battle_clearObjByte67(obj);
        u32 coll = LD32(obj + oBattleObject_CollisionDataPtr);
        if (LD16(coll + 0x84) != 0) {
            call_battle_settleCollisionCounters(obj);
            call_battle_setByte67ToOne(obj);
        }
    }
    return obj;
}

/* Main per-frame update of a virus enemy: version change, collision handling,
 * the AI action table and hook for its AI index, then collision presentation.
 * Returns the final object pointer. */
static u32 virus_update(u32 obj, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_enemy_applyVersionChange_81095D0_result ver = call_enemy_applyVersionChange_81095D0(obj);
    call_battleObject_processCollisionResultsForEnemy_801ABB8_result col =
        call_battleObject_processCollisionResultsForEnemy_801ABB8(ver.r4, ver.r5);

    obj = apply_virus_collision_reactions(col.r5, col.r4);

    /* Run the AI with this virus family's action table. */
    u32 index4 = (u32)LD8(LD32(obj + oBattleObject_AIDataPtr) + oAIData_AIIndex) << 2;
    call_battle_801B1C4_result ai = call_battle_801B1C4(
        LD32(A_off_8109050 + index4), index4, obj, r8, r9, r11, r12);

    /* Per-family collision hook (mostly nullsub_13). */
    u32 hook = LD32(A_off_81091D0 + ai.r4);
    AiHookRegs h = run_virus_ai_hook(hook, ai.r4, ai.r5);

    obj = call_object_presentCollisionData(h.r1, h.r5, h.r8).r5;

    /* Remember the height unless the object is in action 7. */
    if (LD8(obj + oBattleObject_CurAction) != 7) {
        u32 aiData = LD32(obj + oBattleObject_AIDataPtr);
        ST16(aiData + oAIData_SavedZ16, LD16(obj + oBattleObject_Z16));
    }
    return obj;
}

/* battle_8108F74(r5 = virus battle object); r4 is preserved (the original pushes/pops it). */
Next battle_8108F74(void) {
    u32 saved_r4 = R4;
    R5 = virus_update(R5, R8, R9, R11, R12);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── enemy_applyVersionChange_81095D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_enemy_applyVersionChange_81095D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r0, r3, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_enemy_applyVersionChange_81095D0;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_enemy_applyVersionChange_81095D0 call_spawn_t1_0x0_EffectObject_enemy_applyVersionChange_81095D0(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_enemy_applyVersionChange_81095D0){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r0; } call_enemy_getStruct2_result;
/* register form: generated wrapper: enemy_getStruct2 has no typed C interface yet */
static inline call_enemy_getStruct2_result call_enemy_getStruct2(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getStruct2);
    return (call_enemy_getStruct2_result){ R0 };
}

/* Apply a version change to an enemy battle object: update palette,
 * spawn a transition effect, shift the name ID, and reload stats. */
static void apply_version_change(u32 battle_obj) {
    u32 ai_data = LD32(battle_obj + oBattleObject_AIDataPtr);
    u32 version_16 = LD8(ai_data + oAIData_Version_16);
    u32 version_17 = LD8(ai_data + oAIData_Version_17);

    /* Nothing to do when the tracked version already matches. */
    if (version_16 == version_17)
        return;

    /* Record the new version. */
    ST8(ai_data + oAIData_Version_17, version_16);

    /* Recolour the sprite: palette index = version * per-AI factor. */
    u32 palette = version_16 * LD8(ai_data + oAIData_VersionVariant);
    call_sprite_setPalette_enemy_applyVersionChange_81095D0(palette, battle_obj);

    /* Spawn a transition effect using three parameter words stored
     * at battle_obj + 0x34/0x38/0x3C, with effect type 0x26. */
    u32 eff_x = LD32(battle_obj + 0x34);
    u32 eff_y = LD32(battle_obj + 0x38);
    u32 eff_z = LD32(battle_obj + 0x3C);
    call_spawn_t1_0x0_EffectObject_result_enemy_applyVersionChange_81095D0 eff =
        call_spawn_t1_0x0_EffectObject_enemy_applyVersionChange_81095D0(eff_x, eff_y, eff_z, 0x26);

    /* Set "invisible" flag bit (0x04) on the spawned effect object. */
    u32 flags = LD8(eff.r0 + oObjectHeader_Flags);
    ST8(eff.r0 + oObjectHeader_Flags, flags | 4);

    /* Shift the name ID by the version difference to pick the new model. */
    u32 name_delta = version_16 - version_17;
    u32 new_name_id = LD16(battle_obj + oBattleObject_NameID) + name_delta;
    ST16(battle_obj + oBattleObject_NameID, new_name_id);

    /* Fetch the enemy data struct for the new name and copy stats. */
    call_enemy_getStruct2_result es = call_enemy_getStruct2(new_name_id);
    u32 struct_ptr = es.r0;
    u32 collision = LD32(battle_obj + oBattleObject_CollisionDataPtr);

    /* Damage: u16 at struct+4. */
    u32 damage = LD16(struct_ptr + 4);
    ST16(battle_obj + oBattleObject_Damage, damage);
    ST16(collision + oCollisionData_SelfDamage, damage);

    /* HP and element are packed in the u16 at struct+0:
     *   bits  0–11 = current/max HP
     *   bits 12–15 = element */
    u32 hp_elem = LD16(struct_ptr);
    u32 hp = (hp_elem << 20) >> 20;   /* low 12 bits */
    u32 element = hp_elem >> 12;       /* high 4 bits */

    ST16(battle_obj + oBattleObject_HP, hp);
    ST16(battle_obj + oBattleObject_MaxHP, hp);
    ST8(battle_obj + oBattleObject_Element, element);
    ST8(collision + oCollisionData_PrimaryElement, element);
}

/* enemy_applyVersionChange_81095D0(r5 = battle object ptr)
 * Preserves r4, r5, r6, r7 (original pushes/pops them);
 * wrappers for spawn clobber r4/r6/r7 so the adapter restores them. */
Next enemy_applyVersionChange_81095D0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    apply_version_change(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_13 ── */
/* nullsub_13: does nothing; kept as a placeholder for an empty hook point. */
Next nullsub_13(void) {
    RETURN_TO_CALLER();
}

/* ── FindBattleActorsWithNonzeroParam_ReturnCountAndSum ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_object_getEnemyByNameRange_result;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result call_object_getEnemyByNameRange(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result){ R0, R3, R4, R5, R6, R7 };
}

/* FindBattleActorsWithNonzeroParam_ReturnCountAndSum (0x08109630)
 * Counts the nonzero parameter slots of the enemy actors found by object_getEnemyByNameRange
 * and sums them. Returns the count (r0) and the sum (r1). The original pops r4, r6 and r7
 * from its frame on return, so the caller's values are restored. */

typedef struct {
    u32 count;          /* r0 */
    u32 sum;            /* r1 */
    u32 restored_r4;    /* caller's r4, restored by the original's pop */
    u32 restored_r6;    /* caller's r6, restored by the original's pop */
    u32 restored_r7;    /* caller's r7, restored by the original's pop */
} NonzeroParamSum;

/* offset:       r0, byte offset of the parameter inside each actor
 * sum_in:       r1, returned unchanged when no actors are found
 * r2_in:        r2, passed through to the lookup
 * battle_object: r5, its Alliance selects which enemies are searched
 * entry_r4/6/7: the caller's values, returned unchanged */
static NonzeroParamSum find_nonzero_params(u32 offset, u32 sum_in, u32 r2_in,
                                           u32 battle_object, u32 entry_r4,
                                           u32 entry_r6, u32 entry_r7) {
    NonzeroParamSum result;
    call_object_getEnemyByNameRange_result found;
    u32 alliance;
    u32 buffer;
    u32 count;
    u32 sum;
    u32 cursor;
    u32 i;

    alliance = LD8(battle_object + oBattleObject_Alliance);

    /* register form: the lookup writes an actor pointer list into a 0x10-byte stack buffer
     * whose guest address is passed in r0, so the buffer is carved from SP for the call */
    SP -= 0x20;
    buffer = SP;
    found = call_object_getEnemyByNameRange(buffer, sum_in, r2_in, alliance, 0,
                                            battle_object, offset, buffer);

    /* The lookup returns the actor count in r0 and the pointer-list base in r7.
     * The original counts from the returned r4 value. */
    count = found.r4;
    sum = sum_in;

    if ((s32)found.r0 > 0) {
        sum = 0;                    /* the scan path starts the sum at zero */
        cursor = found.r7;
        for (i = 0; i < found.r0; i++) {
            u32 actor_ptr = LD32(cursor);
            u32 value = LD32(actor_ptr + found.r6);
            if (value != 0) {
                count++;
                sum += value;
            }
            cursor += 4;
        }
    }

    /* register form: release the stack buffer carved above */
    SP += 0x20;

    result.count = count;
    result.sum = sum;
    result.restored_r4 = entry_r4;
    result.restored_r6 = entry_r6;
    result.restored_r7 = entry_r7;
    return result;
}

/* Thin adapter: r0 = offset, r1 = sum in, r2 = r2 in, r5 = battle object. */
Next FindBattleActorsWithNonzeroParam_ReturnCountAndSum(void) {
    NonzeroParamSum result = find_nonzero_params(R0, R1, R2, R5, R4, R6, R7);
    R0 = result.count;
    R1 = result.sum;
    R4 = result.restored_r4;
    R6 = result.restored_r6;
    R7 = result.restored_r7;
    SET_FLAGS_ADD(R0, 0);   /* original's last flag setter: mov r0, r4 (ADDS r4, #0), so C = 0 */
    RETURN_TO_CALLER();
}

/* ── highlightPanelIfSomeCondition_8109660 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_highlightPanel_result;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result call_object_highlightPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result){ R1, R2, R3 };
}

/* Panel offset list: pairs of signed bytes (dx, dy), ended by 0x7F. Each pair names a
 * panel at (baseCol + dx * columnScale, baseRow + dy), where columnScale is +1 for
 * direction 0 and -1 otherwise. Only cells on the 6x3 grid (cols 1..6, rows 1..3) are
 * highlighted. Returns the final r1, r2, r3 the original leaves behind, which may come
 * from the last highlight call. */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} PanelListRegs;

static PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction) {
    PanelListRegs regs;
    u32 columnScale = 1u - (direction << 1);   /* +1 or -1, as in the original (1 - 2*direction) */
    u32 listPtr = LD32(A_PanelOffsetListsPointerTable + (listIndex << 2));

    /* Register values before the first list entry is read. */
    regs.r1 = baseRow;
    regs.r2 = listIndex << 2;
    regs.r3 = direction;

    for (;;) {
        s32 dx = (s32)LDS8(listPtr);
        if (dx == 0x7F)
            break;

        u32 col = (u32)dx * columnScale + baseCol;
        s32 dy = (s32)LDS8(listPtr + 1);
        u32 row = (u32)dy + baseRow;
        regs.r1 = row;

        /* Highlight only panels that lie on the 6x3 grid. */
        if ((s32)col >= 1 && (s32)col <= 6 && (s32)row >= 1 && (s32)row <= 3) {
            call_object_highlightPanel_result hl = call_object_highlightPanel(col, row);
            regs.r1 = hl.r1;
            regs.r2 = hl.r2;
            regs.r3 = hl.r3;
        }
        listPtr += 2;
    }
    return regs;
}

/* highlightPanelIfSomeCondition_8109660(r0 = baseCol, r1 = baseRow, r2 = list index,
 * r3 = direction) -> r0 = 0x7F, flags as after cmp r0, #0x7F */
Next highlightPanelIfSomeCondition_8109660(void) {
    PanelListRegs regs = highlight_panels_in_list(R0, R1, R2, R3);
    R0 = 0x7F;   /* the loop always exits with the terminator in r0 */
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    SET_FLAGS_CMP(0x7F, 0x7F);   /* final cmp r0, #0x7F: Z and C set */
    RETURN_TO_CALLER();
}

/* ── GetAllianceDependentPanelParamArgs ── */
/* GetAllianceDependentPanelParamArgs(r3 = panel param table base,
 *                                    r5 = battle object):
 * Reads the two words of the panel param entry selected by the object's
 * alliance (each alliance row is 8 bytes). Returns r2 = first word (param),
 * r3 = second word (args pointer), with flags from "row + 4". */
Next GetAllianceDependentPanelParamArgs(void) {
    u32 alliance = LD8(R5 + oBattleObject_Alliance);
    u32 row = R3 + (alliance << 3);   /* entry is 8 bytes per alliance */

    R2 = LD32(row);
    R3 = LD32(row + 4);
    SET_FLAGS_ADD(row, 4);
    RETURN_TO_CALLER();
}

/* ── sub_8109708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; } call_GetRandomRelativePanelFiltered_result;
/* register form: generated wrapper: GetRandomRelativePanelFiltered has no typed C interface yet */
static inline call_GetRandomRelativePanelFiltered_result call_GetRandomRelativePanelFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(GetRandomRelativePanelFiltered);
    return (call_GetRandomRelativePanelFiltered_result){ R0, R1, R2, R3, R5, R7 };
}

/* Registers the original keeps across this routine: r4 and r6 are pushed on entry
 * and popped on exit, so the caller sees their entry values again. */
typedef struct {
    u32 r4;
    u32 r6;
} panel_preserved_regs;

/* Looks up the alliance-dependent panel parameters for a battle object, then picks a
 * random panel relative to the caller's position using those parameters.
 * caller_r2 is the original r2 (saved in r4 by the routine). */
static panel_preserved_regs pick_random_panel_for_object(u32 r0, u32 r1, u32 caller_r2,
                                                         u32 object, u32 saved_r4,
                                                         u32 saved_r6) {
    u32 alliance = LD8(object + oBattleObject_Alliance);
    call_GetAllianceDependentPanelParamArgs_result params =
        call_GetAllianceDependentPanelParamArgs(A_off_8109784, object);

    call_GetRandomRelativePanelFiltered(r0, r1, params.r2, params.r3, caller_r2, alliance);

    panel_preserved_regs preserved = { saved_r4, saved_r6 };
    return preserved;
}

/* sub_8109708(r0, r1, r2, r5 = battle object) -> r0..r3, r5, r7 left by the random-panel call.
 * r4 and r6 are passed in and restored from the return value. */
Next sub_8109708(void) {
    panel_preserved_regs preserved =
        pick_random_panel_for_object(R0, R1, R2, R5, R4, R6);
    R4 = preserved.r4;
    R6 = preserved.r6;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRowObjectFields_810971A ── */
/* battle_pickRandomRowObjectFields_810971A: pick a random object from the row selected by the current
 * alliance-dependent panel parameters and split its entry byte into two
 * fields:
 *   r0 = low 3 bits of the entry byte,
 *   r1 = upper 4 bits (bit 3 of the byte is discarded by the shifts),
 * with nz taken from the final r0.
 * If the row is empty, r0 stays 0 and the flags come from the count
 * comparison. r2/r3 are left as the helpers left them; r4-r7 preserved. */
Next battle_pickRandomRowObjectFields_810971A(void) {
    u32 savedR7 = R7;

    /* The original pushes {r7,lr} and then reserves 8 more bytes; the list
     * of objects that object_getPanelsInRowFiltered fills in lives at SP. */
    SP -= 16;
    u32 rowObjects = SP;

    /* Work out which panel parameters apply for the attacker's alliance. */
    R3 = A_off_8109784;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);

    /* Collect every object standing in that row into the stack buffer. */
    R7 = rowObjects;
    GUEST_CALL(object_getPanelsInRowFiltered);

    u32 count = R0;
    if (count == 0) {
        /* Nothing to choose from: r0 stays 0, flags from the comparison. */
        SET_FLAGS_CMP(R0, 0);
    } else {
        /* Roll a random number and reduce it modulo the row size. */
        R7 = count;
        GUEST_CALL(GetPositiveSignedRNG);

        R1 = count;
        swi_call(6); /* BIOS Div: r0 = rng / count, r1 = rng % count */

        u8 entry = LD8(rowObjects + R1);
        R1 = entry >> 4;  /* upper 4 bits of the entry */
        R0 = entry & 7;   /* low 3 bits (bit 3 is dropped) */
        SET_FLAGS_NZ(R0);
    }

    SP += 16;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_8109794 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_object_crackPanel_result;
/* register form: generated wrapper: object_crackPanel has no typed C interface yet */
static inline call_object_crackPanel_result call_object_crackPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_crackPanel);
    return (call_object_crackPanel_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Bit in the panel parameters that marks the panel as not crackable. */
#define PANEL_PARAM_NO_CRACK 0x40

/* Crack the panel at (panel, arg) unless its parameters carry the no-crack bit.
 * Returns arg unchanged when the panel is skipped, else the r1 value left by crackPanel.
 * object_getPanelParameters clobbers r2/r3, and crackPanel sets the rest, so
 * the wrappers leave those registers in place for the caller. */
static u32 crack_panel_unless_flagged(u32 panel, u32 arg) {
    call_object_getPanelParameters_result params = call_object_getPanelParameters(panel, arg);
    if (params.r0 & PANEL_PARAM_NO_CRACK)
        return arg;
    return call_object_crackPanel(panel, arg).r1;
}

/* sub_8109794(r0 = panel, r1 = arg) -> r1 (r2, r4-r7, r10 left by the callees) */
Next sub_8109794(void) {
    R1 = crack_panel_unless_flagged(R0, R1);
    RETURN_TO_CALLER();
}

/* ── genericAI_exitAttackStateAffterDelay_81097B4 ── */
/* register form: no wrapper is generated for these two callees, and the original
 * calls them with r6 holding the variant flag (1 or 0), restoring the caller's r6
 * afterwards. r5 (object) and r7 (attack vars) pass straight through. */
static void exit_attack_state(bool use_801171C_variant) {
    u32 saved_r6 = R6;

    R6 = use_801171C_variant;
    if (use_801171C_variant) {
        GUEST_CALL(object_exitAttackState_801171C);
    } else {
        GUEST_CALL(object_exitAttackState);
    }
    R6 = saved_r6;
}

/* Count down the AI attack's step timer; once it runs out, leave the attack state. */
static void exit_attack_state_after_delay(u32 attack_vars, bool use_801171C_variant) {
    s32 time_left = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;

    ST16(attack_vars + oAIAttackVars_StepTimer, time_left);
    if (time_left < 0)
        exit_attack_state(use_801171C_variant);
}

/* genericAI_exitAttackStateAffterDelay_81097B4(r5 = object, r7 = attack vars) */
Next genericAI_exitAttackStateAffterDelay_81097B4(void) {
    exit_attack_state_after_delay(R7, true);
    RETURN_TO_CALLER();
}

/* ── sub_81097D6 ── */
/* sub_81097D6: push {r6, lr}; mov r6, #1; b loc_81097E0 (tail branch).
 * loc_81097E0 is entered with the new frame in place. Its pop returns to the caller,
 * so the adapter does not need to restore anything itself.
 * Output registers r1 r3 r5 r8 r9 r10 r11 r12 are left to loc_81097E0, as in the original.
 * The address is the label's address 0x081097E0 from the disassembly. */

/* register form: the frame is written at the guest SP, and loc_81097E0 is entered through
 * its code address with R6 = 1. The original branches there, so a plain call is not possible. */
static void push_frame_and_enter_loc_81097E0(u32 caller_lr) {
    u32 frame = SP - 8;
    SP = frame;
    ST32(frame, R6);            /* push r6 */
    ST32(frame + 4, caller_lr); /* push lr */
    R6 = 1;                     /* mov r6, #1 */
    GUEST_CALL_ADDR(0x081097E0);
}

/* Thin adapter: sub_81097D6 pushes its frame and enters loc_81097E0. */
Next sub_81097D6(void) {
    push_frame_and_enter_loc_81097E0(LR);
    RETURN_TO_CALLER();
}

/* ── sub_8109804 ── */
/*
 * AI-attack tail-call dispatch thunk (0x08109804).
 *
 * Reads a selector byte from the AI attack-vars block (r7), looks up a
 * handler address in the two-entry table at off_8109818 (indexed by the
 * raw byte, no ×4 scaling), and branches into it.  The handler sees
 * R0 = selector, R1 = handler address; every register and flag it
 * writes on return IS this thunk's result (the original simply
 * "pop {pc}" back to the caller).
 */

/* register form: tail call through a jump table whose target is only
 * known at runtime; no generated call_* wrapper exists for this
 * pattern, so GUEST_CALL_ADDR performs the original's "mov lr, pc; bx r1". */
static void ai_attack_dispatch_sub_8109804(void) {
    /* selector byte from the attack-vars block */
    R0 = LD8(R7 + oAIAttackVars_HitElement);
    /* table entry (4 bytes wide, indexed by raw selector as in ldr r1,[r1,r0]) */
    R1 = LD32(A_off_8109818 + R0);
    /* branch to handler; on return every guest register and flag holds
     * whatever the callee left behind – that is our output. */
    GUEST_CALL_ADDR(R1);
}

/* inputs: r5 r6 r7 lr; outputs: all regs + flags (pass-through from handler) */
Next sub_8109804(void) {
    ai_attack_dispatch_sub_8109804();
    RETURN_TO_CALLER();
}

/* ── sub_8109820 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result call_object_canMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_sub_8109820;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_8109820 call_object_checkPanelParameters_sub_8109820(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_8109820){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel_sub_8109820(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_8109820;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_8109820 call_object_setFlag1_sub_8109820(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_8109820){ R2 };
}

typedef struct { u32 r3; } call_sub_81098C4_result;
/* register form: generated wrapper: sub_81098C4 has no typed C interface yet */
static inline call_sub_81098C4_result call_sub_81098C4(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_81098C4);
    return (call_sub_81098C4_result){ R3 };
}

typedef struct { u32 r3; } call_sub_810990E_result;
/* register form: generated wrapper: sub_810990E has no typed C interface yet */
static inline call_sub_810990E_result call_sub_810990E(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_810990E);
    return (call_sub_810990E_result){ R3 };
}

typedef struct { u32 r1, r3, r5; } call_battleObject_advanceAIStepMove_810986E_result;
/* register form: generated wrapper: battleObject_advanceAIStepMove_810986E has no typed C interface yet */
static inline call_battleObject_advanceAIStepMove_810986E_result call_battleObject_advanceAIStepMove_810986E(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_advanceAIStepMove_810986E);
    return (call_battleObject_advanceAIStepMove_810986E_result){ R1, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_exitAttackState_801171C_result;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result call_object_exitAttackState_801171C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack step, bn6f sub_8109820.
 * If the object can move and the target panel checks out, claim that panel,
 * set up the attack and advance the AI step move. Otherwise clear HasMoved
 * and exit the attack state. */

/* Registers the step leaves behind: r1, r3, r5, r6. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
    u32 r6;
} AiAttackStepResult;

/* Clear HasMoved and leave the attack state. */
static AiAttackStepResult end_ai_attack(u32 object, u32 aux, u32 attack_vars) {
    AiAttackStepResult result;
    call_object_exitAttackState_801171C_result exit_result;

    ST8(attack_vars + oAIAttackVars_HasMoved, 0);
    exit_result = call_object_exitAttackState_801171C(object, aux, attack_vars);
    result.r1 = exit_result.r1;
    result.r3 = exit_result.r3;
    result.r5 = object;
    result.r6 = aux;
    return result;
}

static AiAttackStepResult ai_attack_step_sub_8109820(u32 object, u32 aux, u32 attack_vars) {
    call_object_canMove_result can_move;
    call_object_checkPanelParameters_result_sub_8109820 check;
    call_battleObject_advanceAIStepMove_810986E_result advance;
    AiAttackStepResult result;
    u32 target_x, target_y;

    can_move = call_object_canMove(object);
    if (can_move.z)
        return end_ai_attack(object, aux, attack_vars);

    check = call_object_checkPanelParameters_sub_8109820(
        LD8(attack_vars + oAIAttackVars_TargetPanelX),
        LD8(attack_vars + oAIAttackVars_TargetPanelY),
        LD32(attack_vars + oAIAttackVars_AiAttackParam),
        LD32(attack_vars + oAIAttackVars_PanelParamFlags2));
    object = check.r5;                  /* callee returns the object pointer in r5 */
    if (check.r0 == 0)
        return end_ai_attack(object, aux, attack_vars);

    /* Claim the target panel for this object. */
    target_x = LD8(attack_vars + oAIAttackVars_TargetPanelX);
    ST8(object + oBattleObject_FuturePanelX, target_x);
    target_y = LD8(attack_vars + oAIAttackVars_TargetPanelY);
    ST8(object + oBattleObject_FuturePanelY, target_y);
    call_object_reservePanel_sub_8109820(target_x, target_y, object);
    call_object_setFlag1_sub_8109820(OBJECT_FLAGS_CANNOT_SLIDE, object);
    ST16(attack_vars + oAIAttackVars_HitElement, 4);

    /* Difficulty tier 0 uses one setup routine, higher tiers use the other. */
    if (LD8(attack_vars + oAIAttackVars_AiDifficultyTier) != 0)
        call_sub_81098C4(object, attack_vars);
    else
        call_sub_810990E(object, attack_vars);

    advance = call_battleObject_advanceAIStepMove_810986E(object, aux, attack_vars);
    result.r1 = advance.r1;
    result.r3 = advance.r3;
    result.r5 = advance.r5;
    result.r6 = aux;
    return result;
}

/* sub_8109820(r5 = object, r6 = aux, r7 = attack vars) -> r1 r3 r5 r6 */
Next sub_8109820(void) {
    AiAttackStepResult out = ai_attack_step_sub_8109820(R5, R6, R7);
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── sub_81098C4 ── */
/* BIOS Div (SWI 6): signed quotient numerator / denominator, returned as R0.
 * The BIOS also leaves R1 = remainder and R3 = |quotient|. */
static u32 bios_div(s32 numerator, s32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(6);
    return R0;
}

/* One step of the attack's approach: aim the battle object toward the target panel
 * at the given speed, then set the step timer and charge cycles from the travel time.
 * Vertical movement is preferred; horizontal is used when already on the target row. */
static void step_toward_target(u32 battleObject, u32 attackVars) {
    u32 speed = LD32(attackVars + oAIAttackVars_ScratchVar);
    u32 rowDelta = (u32)LD8(attackVars + oAIAttackVars_TargetPanelY)
                 - (u32)LD8(battleObject + oBattleObject_PanelY);
    u32 yVelocity = speed * rowDelta;
    u32 travelTime;

    if (yVelocity != 0) {
        /* Not on the target row: move vertically, 24.0 in 16.16 fixed point as the time base. */
        ST32(battleObject + oBattleObject_YVelocity, yVelocity);
        ST32(battleObject + oBattleObject_XVelocity, 0);
        travelTime = bios_div(0x18 << 16, speed);
    } else {
        /* On the target row: move horizontally, or stop if already on the target panel. */
        u32 columnDelta = (u32)LD8(attackVars + oAIAttackVars_TargetPanelX)
                        - (u32)LD8(battleObject + oBattleObject_PanelX);
        u32 xVelocity = speed * columnDelta;

        if (xVelocity == 0) {
            /* Already on the target panel: stop and reset the timers to 1. */
            ST32(battleObject + oBattleObject_XVelocity, 0);
            ST32(battleObject + oBattleObject_YVelocity, 0);
            ST16(attackVars + oAIAttackVars_StepTimer, 1);
            ST16(attackVars + oAIAttackVars_ChargeCycles, 1);
            return;
        }

        ST32(battleObject + oBattleObject_XVelocity, xVelocity);
        ST32(battleObject + oBattleObject_YVelocity, 0);
        travelTime = bios_div(0x28 << 16, speed);
    }

    /* The step timer is the travel time; charge cycles are half of it. */
    ST16(attackVars + oAIAttackVars_StepTimer, travelTime);
    ST16(attackVars + oAIAttackVars_ChargeCycles, travelTime >> 1);
}

/* sub_81098C4(r5 = battle object, r7 = AI attack vars) */
Next sub_81098C4(void) {
    step_toward_target(R5, R7);
    RETURN_TO_CALLER();
}

/* ── genericAI_movementRelated_8109952 ── */
/* Mega Man Battle Network 6 — generic AI movement/attack dispatcher (08109952).
 *
 * Reads the current state byte from the AI attack-vars block, indexes a jump
 * table of per-state handlers (advance, attack, wander, exit-attack-delay),
 * and calls the selected handler through a computed address.  The handler's
 * output registers and flags pass through directly; the only thing this
 * function guarantees is that control returns to the *original* caller
 * (replacing the push{lr}/pop{pc} idiom used to temporarily hijack LR for
 * the inner call).
 */

/* register form: the handler address is fetched from a jump table at runtime,
 * so the call must go through a computed code address; the guest LR must hold
 * 0x0810995E (the pop {pc} site) before `bx r1`, exactly as `mov lr, pc` does. */
static u32 call_attack_state_handler(u32 handler, u32 state) {
    R0 = state;
    R1 = handler;
    LR = 0x0810995E;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static u32 genericAI_movementRelated(u32 ai_vars_addr) {
    u32 state   = LD8(ai_vars_addr + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_8109964 + state);
    return call_attack_state_handler(handler, state);
}

/* genericAI_movementRelated_8109952(r7 = AI attack-vars pointer) -> r0
 * lr = caller's return address; r5, r6, r10 are ambient context. */
Next genericAI_movementRelated_8109952(void) {
    u32 saved_lr = LR;                /* preserve caller's return address (push {lr}) */
    R0 = genericAI_movementRelated(R7);
    LR = saved_lr;                    /* restore it (pop {pc}) */
    RETURN_TO_CALLER();
}

/* ── battle_attackTimerTick_8109CBC ── */
/* battle_attackTimerTick_8109CBC (r5 = battle object, r7 = this attack's variable block):
 * Per-frame tick for an AI attack. Counts the attack's remaining-frames
 * counter (oAIAttackVars_StepTimer) down by one; while it is still non-negative
 * the attack simply stays active for another frame. Once the counter runs out,
 * the attack's teardown helpers are run on the object's extra var, its state
 * word (pointed to by oAIAttackVars_ScratchVar) is cleared, and the object leaves
 * the attack state. */
Next battle_attackTimerTick_8109CBC(void) {
    /* Decrement the attack countdown (halfword), keeping the SUBS flags for
     * the early-out path. */
    u32 timer = LD16(R7 + oAIAttackVars_StepTimer);
    SET_FLAGS_CMP(timer, 1);            /* sub r0, #1 */
    timer -= 1;
    R0 = timer;
    ST16(R7 + oAIAttackVars_StepTimer, timer);
    if ((s32)timer >= 0)                /* bge: attack still has frames left */
        RETURN_TO_CALLER();

    /* Timer expired. If the attack still owns a state word, run its two
     * cleanup helpers on the object's extra var, then zero the word. */
    u32 statePtr = LD32(R7 + oAIAttackVars_ScratchVar);
    R0 = LD32(statePtr);
    if (R0 != 0) {
        R0 = LD32(R5 + oBattleObject_ExtraVars + 4);
        GUEST_CALL(battleObject_removeFromNextList_800AA40);
        R0 = LD32(R5 + oBattleObject_ExtraVars + 4);
        GUEST_CALL(list_tryAddUniqueEntry_800AA1A);
        R0 = 0;
        R1 = statePtr;
        ST32(R1, 0);
    }

    /* Leave the attack state either way. */
    GUEST_CALL(object_exitAttackState);
    RETURN_TO_CALLER();
}

/* ── sub_8109CE6 ── */
/* AI attack state-machine dispatcher (bn6f asm31.s).
 *
 * Reads the AI attack sub-state byte from the AIAttackVars struct pointed to
 * by r7 and jumps to its handler through the table at off_8109CF8:
 *   0x00 -> sub_8109D08
 *   0x04 -> ai_commitStepMove
 *   0x08 -> aiAttackVars_countdownSub_8109D98
 *   0x0c -> ai_attackTickDown_timerEndExit_8109DBA
 * The handler is entered with r0 = sub-state index and r1 = its own table
 * entry (mov lr, pc; bx r1), and the results it leaves in r1/r5/r8-r12 are
 * this routine's outputs, so register state flows straight through to
 * sub_8109CE6's caller. */

/* register form: the dispatch target comes from the jump table at
 * off_8109CF8, so this is a mov lr, pc / bx rN call that no generated
 * wrapper covers. The handler must run on the live register file (r0 =
 * sub-state index, r1 = its table entry, r5/r6/r7/r10 passed through
 * untouched) and leaves the outputs r1/r5/r8-r12 in place; those values
 * cannot be round-tripped through C locals or a result struct. */
static u32 dispatch_ai_attack_handler(u32 handler, u32 index, u32 tableEntry) {
    R0 = index;
    R1 = tableEntry;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the sub-state index from the AI attack vars, look up its handler in
 * the dispatch table and run it. */
static u32 run_ai_attack_step_sub_8109CE6(u32 attackVars) {
    u32 index = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_8109CF8 + index);
    return dispatch_ai_attack_handler(handler, index, handler);
}

Next sub_8109CE6(void) {
    run_ai_attack_step_sub_8109CE6(R7);
    RETURN_TO_CALLER();
}

/* ── sub_8109D08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_sub_8109D08;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_8109D08 call_object_canMove_sub_8109D08(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_8109D08){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_8109D08;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_8109D08 call_object_reservePanel_sub_8109D08(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_8109D08){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_sub_8109D08(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r1, r2, r3, r5, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_sub_8109D08;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_8109D08 call_spawn_t1_0x0_EffectObject_sub_8109D08(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_8109D08){ R1, R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_exitAttackState_result_sub_8109D08;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_8109D08 call_object_exitAttackState_sub_8109D08(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_8109D08){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the attack's panel-choose callback as the original does: r0 = target object,
 * r1 = callback code address, r2/r3 = the alliance table entry. Returns the chosen panel
 * X (r0). The callback returns the chosen panel Y in r1, which is written to *panel_y. */
static u32 call_panel_chooser(u32 callback, u32 target, u32 table0, u32 table1, u32 *panel_y) {
    /* register form: the callback returns panel X in r0 and panel Y in r1 */
    R0 = target;
    R1 = callback;
    R2 = table0;
    R3 = table1;
    GUEST_CALL_ADDR(callback);
    *panel_y = R1;
    return R0;
}

/* Ends the attack without a move: clear HasMoved, then run the exit routine. */
static void end_attack(u32 obj, u32 exit_arg, u32 attack_vars) {
    ST8(attack_vars + oAIAttackVars_HasMoved, 0);
    call_object_exitAttackState_sub_8109D08(obj, exit_arg, attack_vars);
}

/* If the object can move, ask the attack for a panel. If one is chosen, reserve it,
 * fire the attack effect, and set the step timer and hit element. Otherwise end the attack. */
static void start_panel_attack(u32 obj, u32 exit_arg, u32 attack_vars) {
    if (call_object_canMove_sub_8109D08(obj).z) {
        end_attack(obj, exit_arg, attack_vars);
        return;
    }

    /* Per-alliance table entry: 8 bytes per alliance. */
    u32 entry = A_byte_8109D60 + ((u32)LD8(obj + oBattleObject_Alliance) << 3);
    u32 panel_y;
    u32 panel_x = call_panel_chooser(
        LD32(attack_vars + oAIAttackVars_PanelChooseCallback),
        LD32(attack_vars + oAIAttackVars_TargetObjectPtr),
        LD32(entry),
        LD32(entry + 4),
        &panel_y);

    if (panel_x == 0) {
        end_attack(obj, exit_arg, attack_vars);
        return;
    }

    /* Remember the chosen panel, reserve it, and stop the object from sliding. */
    ST8(obj + oBattleObject_FuturePanelX, panel_x);
    ST8(obj + oBattleObject_FuturePanelY, panel_y);
    call_object_reservePanel_sub_8109D08(panel_x, panel_y, obj);
    call_object_setFlag1_sub_8109D08(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Spawn the effect from the object's position words at +0x34, with the third word
     * offset by 8 (in 16.16 fixed point) and effect parameter 0x14. The original keeps
     * using r7 after the spawn, so take the r7 the spawn leaves behind. */
    attack_vars = call_spawn_t1_0x0_EffectObject_sub_8109D08(
        LD32(obj + 0x34),
        LD32(obj + 0x38),
        LD32(obj + 0x3C) + (8u << 16),
        0x14).r7;

    ST16(attack_vars + oAIAttackVars_StepTimer, 3);
    ST16(attack_vars + oAIAttackVars_HitElement, 4);
}

/* sub_8109D08(r5 = object, r6 = exit argument, r7 = attack vars) */
Next sub_8109D08(void) {
    /* register form: the wrappers above may leave r4, r6 and r7 changed; the original
     * restores them from its push/pop, so put back the values they had on entry. */
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    start_panel_attack(R5, R6, R7);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttackVars_countdownSub_8109D98 ── */
/* register form: calls object_clearFlag outside this file, which has no typed C interface yet */
static void call_object_clear_flag(u32 bitfield) {
    R0 = bitfield;
    GUEST_CALL(object_clearFlag);
}

/* register form: calls object_setFlag1 outside this file, which has no typed C interface yet */
static void call_object_set_flag1(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_setFlag1);
}

/* register form: sets SUBS flags for the countdown decrement; typed C cannot express
   cpu flags, and the callee path below will overwrite them via GUEST_CALL if taken. */
static void set_subs_flags_for_decrement(u32 loaded) {
    SET_FLAGS_CMP(loaded, 1);
}

/* Decrement the AI-attack timer at Unk_10.
 * When it reaches zero, mark the object as currently-moving (clear idle flag 0x40,
 * set OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT), reload the timer from Unk_18,
 * and advance the phase at Unk_00 to 0xC.
 * Sets SUBS flags for the non-zero path; on the zero path the callee flags
 * (from GUEST_CALL) overwrite them, which matches the original. */
static u32 ai_attack_countdown(u32 vars) {
    u32 loaded = LD16(vars + oAIAttackVars_StepTimer);
    u32 counter = loaded - 1;
    ST16(vars + oAIAttackVars_StepTimer, counter);
    set_subs_flags_for_decrement(loaded);

    if (counter != 0)
        return counter;

    call_object_clear_flag(0x40);
    call_object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT);

    ST16(vars + oAIAttackVars_StepTimer, LD16(vars + oAIAttackVars_AttackDuration));
    ST16(vars + oAIAttackVars_HitElement, 0xC);
    return 0xC;
}

/* aiAttackVars_countdownSub_8109D98(r7 = AIAttackVars) -> r0, nzcv, r1, r2, lr */
Next aiAttackVars_countdownSub_8109D98(void) {
    R0 = ai_attack_countdown(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackTickDown_timerEndExit_8109DBA ── */
/* ai_attackTickDown_timerEndExit_8109DBA (r5 = battle object, r7 = AI attack vars):
 * Tick down the attack timer at oAIAttackVars_StepTimer; the decremented
 * count is left in r0 (and the flags reflect the subtraction). While the
 * timer is still counting, nothing else happens. When it reaches zero,
 * reset the object's current animation, mark the attack as finished
 * (Unk_1a = 1) and call object_exitAttackState with r0 = 1. */
Next ai_attackTickDown_timerEndExit_8109DBA(void) {
    u32 timer = LD16(R7 + oAIAttackVars_StepTimer);

    SET_FLAGS_CMP(timer, 1);   /* SUBS timer, #1 */
    timer -= 1;
    ST16(R7 + oAIAttackVars_StepTimer, timer);
    R0 = timer;                /* r0 holds the decremented timer on return */

    if (timer != 0)
        RETURN_TO_CALLER();

    ST8(R5 + oBattleObject_CurAnim, 0);
    ST8(R7 + oAIAttackVars_HasMoved, 1);

    R0 = 1;
    GUEST_CALL(object_exitAttackState);

    RETURN_TO_CALLER();
}

/* ── aiAttackDispatch_8109DD2 ── */
/* AI attack dispatch: selects one of two handlers using the attack-var type
 * byte stored at the head of the AIAttackVars struct referenced by self. */

/* register form: full-register virtual dispatch — both handlers (aiAttackVars_runKeyItemTrapStep_8109DEC
 * and aiAttackTimer_tick_8109E4A) receive and return every CPU register, so C parameter
 * passing cannot express the call. */
static void ai_attack_dispatch_sub_8109DD2(u32 self) {
    u8 idx = LD8(self + oAIAttackVars_HitElement);
    u32 handler_addr = LD32(A_off_8109DE4 + idx);
    R0 = idx;
    R1 = handler_addr;
    u32 saved_r6 = R6;
    if (idx == 0)
        GUEST_CALL(aiAttackVars_runKeyItemTrapStep_8109DEC);
    else
        GUEST_CALL(aiAttackTimer_tick_8109E4A);
    R6 = saved_r6;
}

Next aiAttackDispatch_8109DD2(void) {
    ai_attack_dispatch_sub_8109DD2(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttackVars_runKeyItemTrapStep_8109DEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag1_result_aiAttackVars_runKeyItemTrapStep_8109DEC;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_aiAttackVars_runKeyItemTrapStep_8109DEC call_object_setFlag1_aiAttackVars_runKeyItemTrapStep_8109DEC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_aiAttackVars_runKeyItemTrapStep_8109DEC){ R1, R2 };
}

typedef struct { u32 r1, r2, r3; } call_object_setCounterTime_result_aiAttackVars_runKeyItemTrapStep_8109DEC;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_aiAttackVars_runKeyItemTrapStep_8109DEC call_object_setCounterTime_aiAttackVars_runKeyItemTrapStep_8109DEC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_aiAttackVars_runKeyItemTrapStep_8109DEC){ R1, R2, R3 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_aiAttackVars_runKeyItemTrapStep_8109DEC;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_aiAttackVars_runKeyItemTrapStep_8109DEC call_object_getFrontDirection_aiAttackVars_runKeyItemTrapStep_8109DEC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_aiAttackVars_runKeyItemTrapStep_8109DEC){ R0 };
}

typedef struct { u32 r2, r3, r5, r7; } call_battle_spawnBasicObjectKind0x16_80C6CE4_result_aiAttackVars_runKeyItemTrapStep_8109DEC;
/* register form: generated wrapper: battle_spawnBasicObjectKind0x16_80C6CE4 has no typed C interface yet */
static inline call_battle_spawnBasicObjectKind0x16_80C6CE4_result_aiAttackVars_runKeyItemTrapStep_8109DEC call_battle_spawnBasicObjectKind0x16_80C6CE4_aiAttackVars_runKeyItemTrapStep_8109DEC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnBasicObjectKind0x16_80C6CE4);
    return (call_battle_spawnBasicObjectKind0x16_80C6CE4_result_aiAttackVars_runKeyItemTrapStep_8109DEC){ R2, R3, R5, R7 };
}

typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} KeyItemTrapStepResult;

#define KEY_ITEM_TRAP_START_TIMER   0x40
#define KEY_ITEM_TRAP_COUNTER_FRAME 0x32
#define KEY_ITEM_TRAP_SPAWN_FRAME   0x1B

/* Key item trap attack step: on the first call set up the animation and timer,
 * then count the timer down. Set the counter time at frame 0x32, spawn the trap
 * object at frame 0x1B, and end the step when the timer reaches zero.
 * r1 and r3 are returned as the original leaves them (passed in, changed only
 * by the callees on the paths that call them). */
static KeyItemTrapStepResult run_key_item_trap_step(u32 r1, u32 r2, u32 r3, u32 r5, u32 r7) {
    KeyItemTrapStepResult out;
    u32 timer;

    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        /* First call: mark as started, flag the object, start the animation. */
        ST8(r7 + oAIAttackVars_AttackElement, 1);
        r1 = call_object_setFlag1_aiAttackVars_runKeyItemTrapStep_8109DEC(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, r5).r1;
        ST8(r5 + oBattleObject_CurAnim, 1);
        ST8(r5 + oBattleObject_CurAnimCopy, 0xFF);
        ST16(r7 + oAIAttackVars_StepTimer, KEY_ITEM_TRAP_START_TIMER);
    }

    timer = LD16(r7 + oAIAttackVars_StepTimer);
    if (timer == KEY_ITEM_TRAP_COUNTER_FRAME) {
        call_object_setCounterTime_result_aiAttackVars_runKeyItemTrapStep_8109DEC t = call_object_setCounterTime_aiAttackVars_runKeyItemTrapStep_8109DEC(0x1E, r5);
        r1 = t.r1;
        r3 = t.r3;
    } else if (timer == KEY_ITEM_TRAP_SPAWN_FRAME) {
        /* Spawn the trap object in front of the player. */
        u32 front = call_object_getFrontDirection_aiAttackVars_runKeyItemTrapStep_8109DEC(r5).r0;
        u32 x = front + LD8(r5 + oBattleObject_PanelX);
        u32 y = LD8(r5 + oBattleObject_PanelY);
        u32 boost = LD8(r7 + oAIAttackVars_AttackBoost2);
        u32 damage = LD32(r7 + oAIAttackVars_Damage);
        call_battle_spawnBasicObjectKind0x16_80C6CE4_result_aiAttackVars_runKeyItemTrapStep_8109DEC s =
            call_battle_spawnBasicObjectKind0x16_80C6CE4_aiAttackVars_runKeyItemTrapStep_8109DEC(x, y, r2, 0, boost, r5, damage);
        r3 = s.r3;
        r5 = s.r5;
        r7 = s.r7;
        /* Tell the caller the trap has been spawned. */
        r1 = LD32(r7 + oAIAttackVars_ScratchVar);
        ST32(r1, 1);
    }

    timer = (u16)(LD16(r7 + oAIAttackVars_StepTimer) - 1);
    ST16(r7 + oAIAttackVars_StepTimer, timer);
    if (timer == 0) {
        /* Timer expired: stop the animation and finish the step. */
        ST8(r5 + oBattleObject_CurAnim, 0);
        ST16(r7 + oAIAttackVars_HitElement, 4);
    }

    out.r1 = r1;
    out.r3 = r3;
    out.r5 = r5;
    return out;
}

/* aiAttackVars_runKeyItemTrapStep_8109DEC(r2, r5 = object, r7 = attack vars) -> r1, r3, r5
 * r4 and r6 are pushed/popped by the original, so restore them after the callee wrappers. */
Next aiAttackVars_runKeyItemTrapStep_8109DEC(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    KeyItemTrapStepResult res = run_key_item_trap_step(R1, R2, R3, R5, R7);
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttackTimer_tick_8109E4A ── */
/* register form: calls battleObject_removeFromNextList_800AA40 outside this file, which has no typed C interface yet */
static void ai_recalc(u32 extra_vars) {
    R0 = extra_vars;
    GUEST_CALL(battleObject_removeFromNextList_800AA40);
}

/* register form: calls list_tryAddUniqueEntry_800AA1A outside this file, which has no typed C interface yet */
static void ai_add_unique(u32 extra_vars) {
    R0 = extra_vars;
    GUEST_CALL(list_tryAddUniqueEntry_800AA1A);
}

/* register form: calls object_exitAttackState outside this file, which has no typed C interface yet */
static u32 ai_exit_attack(u32 r0_val, u32 r1_val) {
    R0 = r0_val;
    R1 = r1_val;
    GUEST_CALL(object_exitAttackState);
    return R0;
}

#define oAIAttackVars_AttackElement 0x01
#define oAIAttackVars_Unk_10_sub_8109E4A 0x10
#define oAIAttackVars_Unk_30_sub_8109E4A 0x30
#define AI_ATTACK_TIMER_INIT 0x28

/* Tick one AI attack countdown.
 * Initialises the timer on first call; decrements each frame.
 * When the timer reaches zero the attack is cleaned up: the extra-vars list
 * is recalculated and updated, the attack pointer is cleared, and the object
 * exits its attack state.
 * Returns the post-decrement timer (path 1) or the callee's r0 (path 2). */
static u32 tick_ai_attack_timer(u32 r5, u32 r7) {
    if (LD8(r7 + oAIAttackVars_AttackElement) == 0) {
        ST8(r7 + oAIAttackVars_AttackElement, 1);
        ST16(r7 + oAIAttackVars_Unk_10_sub_8109E4A, AI_ATTACK_TIMER_INIT);
    }

    u32 timer = LD16(r7 + oAIAttackVars_Unk_10_sub_8109E4A);
    u32 remaining = timer - 1;
    ST16(r7 + oAIAttackVars_Unk_10_sub_8109E4A, remaining);

    if (remaining != 0)
        return remaining;

    /* Timer expired – tear down the attack. */
    u32 extra = LD32(r5 + oBattleObject_ExtraVars + 4);
    ai_recalc(extra);

    extra = LD32(r5 + oBattleObject_ExtraVars + 4);
    ai_add_unique(extra);

    u32 attack_ptr = LD32(r7 + oAIAttackVars_Unk_30_sub_8109E4A);
    ST32(attack_ptr, 0);

    u32 callee_r0 = ai_exit_attack(0, attack_ptr);
    return callee_r0;
}

/* aiAttackTimer_tick_8109E4A(r4, r5, r6, r7, lr) -> nz c v r0 r1 r2 r3 r4 r6 r7 lr */
Next aiAttackTimer_tick_8109E4A(void) {
    R0 = tick_ai_attack_timer(R5, R7);
    SET_FLAGS_CMP(R0 + 1, 1);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatch_8109E7A ── */
/* AI attack dispatch (08109E7A). The AI attack variable block is pointed to by
 * r7; its first byte selects one of three handlers in the table at
 * off_8109E8C. The selected handler runs with r0 = slot index, r1 = its own
 * address and r5/r6/r7 unchanged. When it returns, its register state is what
 * battle_aiAttackDispatch_8109E7A leaves behind (r1, r5, r8-r12), with r6 restored by the
 * original's pop {r6,pc}. */

/* register form: dispatch through the AI attack jump table with
 * GUEST_CALL_ADDR; no wrapper covers the three handlers, and their register
 * state (r1, r5, r8-r12) is battle_aiAttackDispatch_8109E7A's output, so it is left in the guest
 * register file for the adapter's caller. */
static void dispatch_ai_attack_handler_sub_8109E7A(u32 vars_ptr, u32 in_r5, u32 in_r6)
{
    u32 slot    = LD8(vars_ptr + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_8109E8C + slot);

    R0 = slot;      /* the handler receives the slot index in r0 */
    R1 = handler;   /* ...and its own address in r1 */
    R5 = in_r5;
    R6 = in_r6;
    R7 = vars_ptr;

    GUEST_CALL_ADDR(handler);

    R6 = in_r6;     /* pop {r6,pc}: r6 is preserved across the dispatch */
}

/* battle_aiAttackDispatch_8109E7A(r5, r6, r7 = AI attack vars): run the selected attack handler. */
Next battle_aiAttackDispatch_8109E7A(void) {
    dispatch_ai_attack_handler_sub_8109E7A(R7, R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_8109E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_8109E98;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_8109E98 call_object_setFlag1_sub_8109E98(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_8109E98){ R1, R2 };
}

/* sub_8109E98: AI attack step. On the first call the attack is armed (attack element = 1,
 * object animation 2, timer 0x22). Every call counts the timer down. When it reaches zero,
 * the object switches to animation 3, gets the guard flag, and the hit element is set to 4.
 * r1 is passed in and returned unchanged unless the guard flag call runs (its r1 is returned).
 * Note: the disassembly stores HitElement at [r7 + oAIAttackVars_HitElement]; the machine
 * translation used offset 0, which was a translation error. This port follows the assembly. */
static u32 ai_attack_step_sub_8109E98(u32 obj, u32 attack_vars, u32 r1_in) {
    u16 timer;
    call_object_setFlag1_result_sub_8109E98 flag_result;

    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST8(attack_vars + oAIAttackVars_AttackElement, 1);
        ST8(obj + oBattleObject_CurAnim, 2);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x22);
    }

    timer = LD16(attack_vars + oAIAttackVars_StepTimer);
    timer--;
    ST16(attack_vars + oAIAttackVars_StepTimer, timer);
    if (timer != 0)
        return r1_in;

    ST8(obj + oBattleObject_CurAnim, 3);
    flag_result = call_object_setFlag1_sub_8109E98(OBJECT_FLAGS_GUARD, obj);
    ST16(attack_vars + oAIAttackVars_HitElement, 4);
    return flag_result.r1;
}

/* sub_8109E98(r5 = object, r7 = attack vars, r1 passed through) -> r1 */
Next sub_8109E98(void) {
    R1 = ai_attack_step_sub_8109E98(R5, R7, R1);
    RETURN_TO_CALLER();
}

/* ── battle_attackTimerExpireExit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_battle_attackTimerExpireExit;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battle_attackTimerExpireExit call_object_exitAttackState_battle_attackTimerExpireExit(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battle_attackTimerExpireExit){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results of battle_attackTimerExpireExit: the two output registers. */
typedef struct {
    u32 r1;
    u32 r3;
} AttackTimerExpireResult;

/* Count down the attack step timer. When it reaches zero, end the current
 * attack state. r1 and r3 pass through unchanged unless the attack exits. */
static AttackTimerExpireResult attack_timer_expire_exit(u32 r1, u32 r3, u32 r5, u32 r6, u32 r7) {
    AttackTimerExpireResult out = { r1, r3 };

    /* Decrement the 16-bit step timer and store it back. */
    u32 stepTimer = (u32)LD16(r7 + oAIAttackVars_StepTimer) - 1u;
    ST16(r7 + oAIAttackVars_StepTimer, stepTimer);

    /* Timer still running: nothing else to do. */
    if (stepTimer != 0)
        return out;

    /* Timer expired: leave the current attack state. */
    call_object_exitAttackState_result_battle_attackTimerExpireExit exitResult = call_object_exitAttackState_battle_attackTimerExpireExit(r5, r6, r7);
    out.r1 = exitResult.r1;
    out.r3 = exitResult.r3;
    return out;
}

/* battle_attackTimerExpireExit (0x08109EE4): r5 r6 r7 -> r1 r3 */
Next battle_attackTimerExpireExit(void) {
    AttackTimerExpireResult result = attack_timer_expire_exit(R1, R3, R5, R6, R7);
    R1 = result.r1;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── battle_objFirstPhaseInitAndCommonUpdate_8109F4C ── */
/* battle_objFirstPhaseInitAndCommonUpdate_8109F4C(r5 = battle object):
 * Per-frame update for a battle object. While the object is still in its
 * first phase (CurPhase == 0), initialize its ExtraVars word (offset 0x64)
 * to Alliance ^ DirectionFlip (alignment adjusted by facing flip), run
 * list_tryAddUniqueEntry_800AA1A with that value, and clear the byte at offset 0x07;
 * this setup runs only once. Afterwards, run the object's common update
 * routine battle_ResetObjectActionState_80165B8 in both cases.
 *
 * Flag contract: battle_ResetObjectActionState_80165B8 only updates the NZ flags, so C/V at return
 * are whatever the `cmp r0, #0` on CurPhase left (C=1, V=0), except on the
 * taken path where list_tryAddUniqueEntry_800AA1A's C/V win. The cmp is therefore reproduced
 * explicitly before the branch. */
Next battle_objFirstPhaseInitAndCommonUpdate_8109F4C(void) {
    u32 phase = LD8(R5 + oBattleObject_CurPhase);

    /* cmp r0, #0 (r0 = CurPhase): byte is unsigned, so never borrows */
    SET_FLAGS_CMP(phase, 0);

    if (phase == 0) {
        u32 side = LD8(R5 + oBattleObject_Alliance) ^ LD8(R5 + oBattleObject_DirectionFlip);

        ST32(R5 + oBattleObject_ExtraVars + 4, side);

        /* list_tryAddUniqueEntry_800AA1A(r0 = alliance ^ facing flip, r1 = facing flip) */
        R0 = side;
        R1 = LD8(R5 + oBattleObject_DirectionFlip);
        GUEST_CALL(list_tryAddUniqueEntry_800AA1A);

        ST8(R5 + 0x07, 0);
    }

    GUEST_CALL(battle_ResetObjectActionState_80165B8);
    RETURN_TO_CALLER();
}

/* ── battle_objectTickWithExtraHandler_8109F6A ── */
/* battle_objectTickWithExtraHandler_8109F6A: per-frame update for one battle object (r5 = object).
 * While the object is still in phase 0, run the handler pointed to by
 * its second extra variable first; the phase tick (battle_objectUpdateDispatchPhase_80165C2) always
 * runs afterwards, with r0 carrying the phase byte / handler result. */
Next battle_objectTickWithExtraHandler_8109F6A(void) {
    if (LD8(R5 + oBattleObject_CurPhase) == 0) {
        R0 = LD32(R5 + oBattleObject_ExtraVars + 4);
        GUEST_CALL(battleObject_removeFromNextList_800AA40);
    }
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatcher_8109F7E ── */
/* battleObject_runAIDispatcher_8109F7E: call the two init steps in sequence (battleObject_initAndRunAI_8016B02, then
 * battle_object_onAction8EndClearExtraVars_8109FA2) and return; results are whatever the callees leave behind. */
Next battleObject_runAIDispatcher_8109F7E(void) {
    GUEST_CALL(battleObject_initAndRunAI_8016B02);
    GUEST_CALL(battle_object_onAction8EndClearExtraVars_8109FA2);
    RETURN_TO_CALLER();
}

/* ── battle_object_onAction8EndClearExtraVars_8109FA2 ── */
/* battle_object_onAction8EndClearExtraVars_8109FA2(r5 = battle object):
 * When an object has just finished action 8 and still holds extra variable
 * state, run the two cleanup handlers on the ExtraVars[1] pointer, then
 * clear the extra-vars pointer and Param4.
 * Leaves r0 = the last value compared on the early-exit paths (CurAction,
 * or ExtraVars when it was zero), and r0/r1/r3 from the last callee
 * otherwise. Flags match the original's last compare/mov. */
Next battle_object_onAction8EndClearExtraVars_8109FA2(void) {
    /* r0 = oBattleObject_CurAction (offset 9); early out unless action 8 */
    R0 = LD8(R5 + 9);
    if ((s32)R0 != 8) {
        SET_FLAGS_CMP(R0, 8);
        RETURN_TO_CALLER();
    }

    /* Must still be tracking extra vars */
    R0 = LD32(R5 + oBattleObject_ExtraVars);
    if (R0 == 0) {
        SET_FLAGS_CMP(R0, 0);
        RETURN_TO_CALLER();
    }

    /* Free/release whatever the extra vars point at, then delete the
     * object list it references (the pointer is reloaded in case the
     * first call modified it). */
    R0 = LD32(R5 + oBattleObject_ExtraVars + 4);
    GUEST_CALL(battleObject_removeFromNextList_800AA40);

    R0 = LD32(R5 + oBattleObject_ExtraVars + 4);
    GUEST_CALL(list_tryAddUniqueEntry_800AA1A);

    /* Clear the extra-vars pointer and Param4 (offset 7) */
    R0 = 0;
    SET_FLAGS_NZ(R0);
    ST32(R5 + oBattleObject_ExtraVars, R0);
    ST8(R5 + 7 /* oBattleObject_Param4 */, R0);

    RETURN_TO_CALLER();
}

/* ── battle_object_updatePhaseTick_8109FC4 ── */
/* battle_object_updatePhaseTick_8109FC4: advance a battle object's phase bookkeeping.
 * If the object (r5) is still in phase 0, initialize its Param4 byte
 * (struct offset 7) to 0 as well; then run the shared per-object
 * update battleObjectStateDispatcher_8016CE8, which also produces the final flags. */
Next battle_object_updatePhaseTick_8109FC4(void) {
    if (LD8(R5 + oBattleObject_CurPhase) == 0)
        ST8(R5 + 7 /* oBattleObject_Param4 */, 0);

    GUEST_CALL(battleObjectStateDispatcher_8016CE8);

    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchByState_8109FD6 ── */
/* Call a script handler through its code address.
 * register form: the handlers read r4 (AI data) and r6 (AI state) set up by the
 * dispatcher, plus r0/r1 as left by the original. The original pops r4, r6 and r7
 * after the call, so they are saved here and restored (the handler may change them). */
static void call_script_handler_battle_aiDispatchByState_8109FD6(u32 handler, u32 aiData, u32 aiState, u32 scriptId) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    R0 = scriptId;
    R1 = handler;
    R4 = aiData;
    R6 = aiState;
    GUEST_CALL_ADDR(handler);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the AI handler selected by the current script id of this battle object's AI state. */
static void ai_dispatch_by_state(u32 battleObject) {
    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    u32 aiState = aiData + 0x80;
    u32 scriptId = LD8(aiState + oAIState_ScriptId);   /* already a byte offset into the table */
    u32 handler = LD32(A_off_8109FF0 + scriptId);

    call_script_handler_battle_aiDispatchByState_8109FD6(handler, aiData, aiState, scriptId);
}

/* battle_aiDispatchByState_8109FD6(r5 = battle object) */
Next battle_aiDispatchByState_8109FD6(void) {
    ai_dispatch_by_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_810A004 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_battleObject_isCurrentTurnBattleObject_800AA06_result;
/* register form: generated wrapper: battleObject_isCurrentTurnBattleObject_800AA06 has no typed C interface yet */
static inline call_battleObject_isCurrentTurnBattleObject_800AA06_result call_battleObject_isCurrentTurnBattleObject_800AA06(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_isCurrentTurnBattleObject_800AA06);
    return (call_battleObject_isCurrentTurnBattleObject_800AA06_result){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_sub_810A004;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810A004 call_object_setAttack0_sub_810A004(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810A004){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810A004(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810A004;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810A004 call_battleObject_findClosestEnemyBattleObject_80103F8_sub_810A004(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810A004){ R0, R2, R3, R4, R5, R6, R7 };
}

/* One pass of the enemy-turn attack AI (sub_810A004). Returns the value r1 holds on exit. */
static u32 enemy_turn_attack_step(u32 ai_data, u32 battle_object, u32 ai_state, u32 attack_vars) {
    call_battleObject_isCurrentTurnBattleObject_800AA06_result turn;
    call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810A004 closest;
    u32 flags, target_row;

    turn = call_battleObject_isCurrentTurnBattleObject_800AA06(
        LD32(battle_object + oBattleObject_ExtraVars + 4), battle_object);

    if (turn.r0 == 0) {
        /* Not this object's turn: fire attack 0xC only if the AI version is set. */
        if (LD8(ai_data + oAIData_Version_16) == 0)
            return turn.r1;
        return call_object_setAttack0_sub_810A004(0xC, battle_object).r1;
    }

    if (LD8(battle_object + oBattleObject_Param4) == 0) {
        /* First frame of the turn: arm the step timer and scratch pointer, fire attack 9. */
        ST8(battle_object + oBattleObject_Param4, 0x1E);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x1E);
        ST32(attack_vars + oAIAttackVars_ScratchVar, battle_object + 0x60);
        return call_object_setAttack0_sub_810A004(9, battle_object).r1;
    }

    /* Attack in progress: wait while flag bit 14 is set. */
    flags = call_object_getFlag_sub_810A004(battle_object);
    if (flags & 0x4000)
        return 0x4000;

    /* Flags 0xA000 set: switch the AI to script 8. */
    if (flags & 0xA000) {
        ST8(ai_state + oAIState_ScriptId, 8);
        ST16(ai_state + oAIState_SubState, 0);
        return 0xA000;
    }

    /* Otherwise aim at the nearest enemy and pick the script by panel row. */
    closest = call_battleObject_findClosestEnemyBattleObject_80103F8_sub_810A004(
        LD8(battle_object + oBattleObject_Alliance) ^ 1, battle_object);
    target_row = LD8(closest.r0 + 0x13);

    if (LD8(closest.r5 + oBattleObject_PanelY) == target_row) {
        ST8(closest.r6 + oAIState_ScriptId, 0x0C);
    } else {
        ST8(closest.r6 + oAIState_ScriptId, 4);
    }
    ST16(closest.r6 + oAIState_SubState, 0);
    return target_row;
}

Next sub_810A004(void) {
    R1 = enemy_turn_attack_step(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackStateStep_810A080 ── */
/* ai_attackStateStep_810A080: per-frame step of an AI opponent's attack state.
 * r4 = AI data block (owner), r6 = AI state struct, r7 = AI attack variables.
 *
 * Behavior:
 *  - On the first tick (state subfield at +2 == 0) the attack is initialized:
 *    the per-attack step handler (battle_findApproachPanelTowardEnemy) is installed in Unk_28, the
 *    attack id for this game version (byte_8109F46 indexed by version) is
 *    stored in Unk_18, object_setAttack0(10) starts the attack, and the
 *    substate counter is set to 4.
 *  - On later ticks the attack's own handler has already run; when its
 *    phase flag Unk_1a is clear the AI moves to state 12 (attack finished
 *    but something still pending), otherwise the whole AI state is reset
 *    to 0 so a new action can be chosen.
 * Leaves r0 = 4 (init path) or 0 (teardown paths) with nz reflecting it. */
Next ai_attackStateStep_810A080(void) {
    if (LD8(R6 + 2) == 0) {
        /* Begin the attack: install handler and version-specific attack id. */
        ST32(R7 + oAIAttackVars_PanelChooseCallback, A_battle_findApproachPanelTowardEnemy | 1);
        ST16(R7 + oAIAttackVars_AttackDuration,
             LD8(LD8(R4 + oAIData_Version_16) + A_byte_8109F46));

        R0 = 0xA;
        GUEST_CALL(object_setAttack0);

        ST8(R6 + 2, 4);
        R0 = 4;
        SET_FLAGS_NZ(R0);
    } else if (LD8(R7 + oAIAttackVars_HasMoved) == 0) {
        /* Attack phase not done yet: hand control to AI state 12. */
        ST8(R6 + 0, 0xC);
        ST16(R6 + 2, 0);
        R0 = 0;
        SET_FLAGS_NZ(R0);
    } else {
        /* Attack fully finished: clear the AI state. */
        ST8(R6 + 0, 0);
        ST16(R6 + 2, 0);
        R0 = 0;
        SET_FLAGS_NZ(R0);
    }
    RETURN_TO_CALLER();
}

/* ── sub_810A1B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_object_getEnemyByNameRange_result_sub_810A1B4;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result_sub_810A1B4 call_object_getEnemyByNameRange_sub_810A1B4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result_sub_810A1B4){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_sub_810A1B4;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810A1B4 call_GetPositiveSignedRNG_sub_810A1B4(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810A1B4){ R0, R7 };
}

/* Enemy search limit passed to object_getEnemyByNameRange (0x7fffffff in the original). */
#define ENEMY_SEARCH_LIMIT 0x7FFFFFFF
/* Starting pick threshold: 1 << 16, above any HP value, so the first candidate always wins. */
#define PICK_THRESHOLD_INIT (1u << 16)

/* best:      r0 result (the chosen object, or the scan's r6 if no enemy qualifies)
 * threshold: r3 result (the HP threshold, or the scan's r3 if no enemy qualifies)
 * saved_r6:  r6 at entry, restored by the original's pop
 * saved_r7:  r7 at entry, restored by the original's pop */
typedef struct {
    u32 best;
    u32 threshold;
    u32 saved_r6;
    u32 saved_r7;
} EnemyPick;

/* Finds the enemy on the other side with the lowest HP among those at or below a quarter
 * of their max HP. Ties on HP are broken by a coin flip from the RNG. */
static EnemyPick pick_weakest_enemy(u32 scan_buf, u32 r4_in, u32 self_obj, u32 r6_in, u32 r7_in) {
    /* Fill the scan buffer with every enemy on the opposing side. */
    u32 alliance = LD8(self_obj + oBattleObject_Alliance);
    call_object_getEnemyByNameRange_result_sub_810A1B4 scan = call_object_getEnemyByNameRange_sub_810A1B4(
        scan_buf, 0, ENEMY_SEARCH_LIMIT, alliance, r4_in, self_obj, 0, scan_buf);

    u32 cursor = scan.r7;
    u32 best = scan.r6;
    u32 threshold = scan.r3;      /* kept as the scan left it when there are no enemies */
    s32 remaining = (s32)scan.r0;

    if (remaining <= 0)
        return (EnemyPick){ best, threshold, r6_in, r7_in };

    threshold = PICK_THRESHOLD_INIT;
    for (; remaining > 0; remaining--, cursor += 4) {
        u32 obj = LD32(cursor);
        u32 hp = LD16(obj + oBattleObject_HP);
        u32 quarter_max_hp = LD16(obj + oBattleObject_MaxHP) >> 2;

        if ((s32)hp > (s32)quarter_max_hp)
            continue;                       /* not weak enough */
        if ((s32)hp > (s32)threshold)
            continue;                       /* worse than the current pick */

        bool take;
        if ((s32)hp < (s32)threshold) {
            take = true;
        } else {
            /* Same HP as the current pick: the RNG decides. */
            call_GetPositiveSignedRNG_result_sub_810A1B4 rng = call_GetPositiveSignedRNG_sub_810A1B4();
            cursor = rng.r7;
            take = (rng.r0 & 1) != 0;
        }

        if (take) {
            threshold = hp;
            best = obj;
        }
    }
    return (EnemyPick){ best, threshold, r6_in, r7_in };
}

/* sub_810A1B4(r4, r5 = battle object) -> r0 = chosen enemy, r3 = its HP threshold */
Next sub_810A1B4(void) {
    /* register form: the scan buffer lives in guest stack memory and its address is passed
     * to the callee. 0x20 = the original's 16-byte push plus its 16-byte buffer, so the
     * buffer sits at the same guest address. */
    SP -= 0x20;
    EnemyPick pick = pick_weakest_enemy(SP, R4, R5, R6, R7);
    SP += 0x20;
    R0 = pick.best;
    R3 = pick.threshold;
    R6 = pick.saved_r6;
    R7 = pick.saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_aiAdvanceSubstate_810A204 ── */
/* Advance the AI actor's sub-state counter; when it reaches 0x28, switch to
 * script 0x0C and reset the counter for the next phase. (r6 = AI state block) */
static void advance_ai_substate(u32 statePtr) {
    u32 subState = LD8(statePtr + oAIState_SubState) + 1;
    ST8(statePtr + oAIState_SubState, subState);

    if ((s32)subState >= 0x28) {
        ST8(statePtr + oAIState_ScriptId, 0x0C);
        ST16(statePtr + oAIState_SubState, 0);
    }
}

/* npc_aiAdvanceSubstate_810A204(r6 = AI state block) -> nothing */
Next npc_aiAdvanceSubstate_810A204(void) {
    advance_ai_substate(R6);
    RETURN_TO_CALLER();
}

/* ── battle_findApproachPanelTowardEnemy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r7; } call_battleObject_findClosestEnemyBattleObject_80103F8_result;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result call_battleObject_findClosestEnemyBattleObject_80103F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result){ R0, R2, R3, R5, R7 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_findApproachPanelTowardEnemy;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_findApproachPanelTowardEnemy call_GetAllianceDependentPanelParamArgs_battle_findApproachPanelTowardEnemy(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_findApproachPanelTowardEnemy){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_checkPanelParameters_result_battle_findApproachPanelTowardEnemy;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_findApproachPanelTowardEnemy call_object_checkPanelParameters_battle_findApproachPanelTowardEnemy(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_findApproachPanelTowardEnemy){ R0, R1, R2, R3, R4, R5 };
}

/* battle_findApproachPanelTowardEnemy: 0810A21A-0810A254 THUMB, bn6f asm31.s:183329
 *
 * Finds the panel one row up or down from the object, toward the row of its closest
 * enemy (same column). Returns {x, y} of that panel, or {0, y} if the enemy is on the
 * same row or the candidate panel fails checkPanelParameters.
 */
typedef struct {
    u32 x;
    u32 y;
} ApproachPanel;

static ApproachPanel find_approach_panel_toward_enemy(u32 object) {
    ApproachPanel result;

    /* Closest enemy belongs to the opposite alliance. The callee may change r5,
     * so later reads use the r5 it returns. */
    u32 enemy_alliance_flag = LD8(object + oBattleObject_Alliance) ^ 1;
    call_battleObject_findClosestEnemyBattleObject_80103F8_result enemy =
        call_battleObject_findClosestEnemyBattleObject_80103F8(enemy_alliance_flag, object);
    u32 enemy_row = LD8(enemy.r0 + 0x13);
    u32 obj = enemy.r5;
    u32 own_row = LD8(obj + oBattleObject_PanelY);

    /* Enemy on our row: nothing to approach. */
    if (enemy_row == own_row) {
        result.x = 0;
        result.y = own_row;
        return result;
    }

    /* Step one row toward the enemy (signed compare, as in the original blt). */
    u32 new_row;
    if ((s32)enemy_row < (s32)own_row)
        new_row = own_row - 1;
    else
        new_row = own_row + 1;

    u32 panel_x = LD8(obj + oBattleObject_PanelX);

    /* Panel parameters depend on alliance; check that the candidate panel is usable. */
    call_GetAllianceDependentPanelParamArgs_result_battle_findApproachPanelTowardEnemy params =
        call_GetAllianceDependentPanelParamArgs_battle_findApproachPanelTowardEnemy(A_byte_810A290, obj);
    call_object_checkPanelParameters_result_battle_findApproachPanelTowardEnemy check =
        call_object_checkPanelParameters_battle_findApproachPanelTowardEnemy(panel_x, new_row, params.r2, params.r3);

    if (check.r0 == 0) {
        /* Invalid panel: return the checker's r0 and r1 unchanged. */
        result.x = check.r0;
        result.y = check.r1;
        return result;
    }

    result.x = panel_x;
    result.y = new_row;
    return result;
}

/* The original's push/pop of r4/r6/lr is not reproduced; those registers are left as the
 * callees leave them, matching the register contract. */
Next battle_findApproachPanelTowardEnemy(void) {
    ApproachPanel panel = find_approach_panel_toward_enemy(R5);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackVars_dispatch_810A3AC ── */
/* Call one attack-step handler from the jump table.
 * r0 holds the table offset and r1 the handler address, as in the original,
 * so a handler that leaves them alone passes the same values back. */
static void call_attack_step_handler(u32 table_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = table_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of an AI attack. The first byte of the attack vars is
 * a byte offset into off_810A3C0 (0, 4, 8, ...), which selects the handler. */
static void run_ai_attack_step(u32 attack_vars) {
    u32 step_offset = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_810A3C0 + step_offset);

    call_attack_step_handler(step_offset, handler);
}

/* battle_aiAttackVars_dispatch_810A3AC(r7 = AI attack vars); the handler's
 * register results go straight back to the caller. */
Next battle_aiAttackVars_dispatch_810A3AC(void) {
    run_ai_attack_step(R7);
    RETURN_TO_CALLER();
}

/* ── sub_810A3DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5, r7; } call_battle_countActorsWithParamAt0x68_810A534_result;
/* register form: generated wrapper: battle_countActorsWithParamAt0x68_810A534 has no typed C interface yet */
static inline call_battle_countActorsWithParamAt0x68_810A534_result call_battle_countActorsWithParamAt0x68_810A534(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_countActorsWithParamAt0x68_810A534);
    return (call_battle_countActorsWithParamAt0x68_810A534_result){ R0, R1, R3, R5, R7 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810A3DC;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810A3DC call_sprite_getFrameParameters_sub_810A3DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810A3DC){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_810A3DC;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_810A3DC call_object_getFrontDirection_sub_810A3DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_810A3DC){ R0 };
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_spawnObject42LinkedToSource_result;
/* register form: generated wrapper: battle_spawnObject42LinkedToSource has no typed C interface yet */
static inline call_battle_spawnObject42LinkedToSource_result call_battle_spawnObject42LinkedToSource(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnObject42LinkedToSource);
    return (call_battle_spawnObject42LinkedToSource_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_810A3DC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810A3DC call_PlaySoundEffect_sub_810A3DC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810A3DC){ R1, R2, R3, R5, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results the AI attack routine hands back to its caller.
 * r1, r3 and r5 are the outputs of sub_810A3DC. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 actor;   /* r5: battle object, possibly reloaded from a callee */
} AttackStepResult_sub_810A3DC;

/* Attack state 0: count the matching actors and pick the next animation.
 * The scan call returns its own r5/r7, and the original stores through those. */
static AttackStepResult_sub_810A3DC attack_begin(u32 actor, u32 attack_vars) {
    AttackStepResult_sub_810A3DC out;
    call_battle_countActorsWithParamAt0x68_810A534_result scan =
        call_battle_countActorsWithParamAt0x68_810A534(actor);

    actor = scan.r5;
    attack_vars = scan.r7;
    out.r1 = scan.r1;
    out.r3 = scan.r3;

    if (scan.r0 != 0) {
        /* Matching actors found: start the attack animation and timers. */
        ST8(actor + oBattleObject_CurAnim, 3);
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x14);
        ST16(attack_vars + oAIAttackVars_HitElement, 0xC);
    } else {
        /* Nothing found: advance the attack element and idle animation. */
        ST8(attack_vars + oAIAttackVars_AttackElement, 1);
        ST8(actor + oBattleObject_CurAnim, 1);
    }

    out.actor = actor;
    return out;
}

/* Attack state 1: wait for the frame flag, then spawn the linked object and
 * play the sound effect. spawn_context is passed through to the spawn call. */
static AttackStepResult_sub_810A3DC attack_frame(u32 spawn_context, u32 actor, u32 attack_vars) {
    AttackStepResult_sub_810A3DC out;
    call_sprite_getFrameParameters_result_sub_810A3DC frame = call_sprite_getFrameParameters_sub_810A3DC(actor);

    /* The original sets r1 = 0x80 before testing, so it is visible on early exit. */
    out.r1 = 0x80;
    out.r3 = frame.r3;
    out.actor = actor;

    if ((frame.r0 & 0x80) == 0)
        return out;   /* frame flag not set yet */

    ST8(actor + oBattleObject_CurAnim, 2);
    ST16(attack_vars + oAIAttackVars_HitElement, 4);

    /* Spawn position: panel plus the facing direction. */
    {
        u32 front = call_object_getFrontDirection_sub_810A3DC(actor).r0;
        u32 spawn_x = front + LD8(actor + oBattleObject_PanelX);
        u32 spawn_y = LD8(actor + oBattleObject_PanelY);
        u32 scratch = LD32(attack_vars + oAIAttackVars_ScratchVar);
        call_battle_spawnObject42LinkedToSource_result spawn =
            call_battle_spawnObject42LinkedToSource(spawn_x, spawn_y, scratch,
                                                    0x10u << 16, spawn_context,
                                                    actor, actor + 0x60);

        /* Sound effect 0x84 + 0xFF; r2 comes from the spawn call. */
        call_PlaySoundEffect_result_sub_810A3DC sfx = call_PlaySoundEffect_sub_810A3DC(0x84 + 0xFF, spawn.r2);

        out.r1 = sfx.r1;
        out.r3 = sfx.r3;
        out.actor = sfx.r5;
    }

    return out;
}

/* Choose the attack state from the element byte in the AI attack vars. */
static AttackStepResult_sub_810A3DC attack_step_sub_810A3DC(u32 spawn_context, u32 actor, u32 attack_vars) {
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0)
        return attack_begin(actor, attack_vars);
    return attack_frame(spawn_context, actor, attack_vars);
}

/* sub_810A3DC(r4 = spawn context, r5 = battle object, r7 = attack vars) -> r1, r3, r5
 * r7 is preserved across the call (the original pops it), so the value it had on
 * entry is written back after the callees have left their own value in it. */
Next sub_810A3DC(void) {
    u32 entry_r7 = R7;
    AttackStepResult_sub_810A3DC out = attack_step_sub_810A3DC(R4, R5, entry_r7);
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.actor;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810A438 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5, r7; } call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438;
/* register form: generated wrapper: battle_countActorsWithParamAt0x68_810A534 has no typed C interface yet */
static inline call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438 call_battle_countActorsWithParamAt0x68_810A534_sub_810A438(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_countActorsWithParamAt0x68_810A534);
    return (call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438){ R0, R1, R3, R5, R7 };
}

/* sub_810A438: start-of-attack state for the battle object in r5, with AI vars in r7.
 * Inputs: r5 (actor), r7 (AI attack vars). Outputs: r1 r3 r5, all as the callee left them.
 * Clobbers: nz c v r0 r2 lr. Preserved: r4 r5 r6 r7. */

enum {
    ANIM_ATTACK_START = 3,
    STEP_TIMER_INITIAL = 0x14,
    HIT_ELEMENT_INITIAL = 0x0C,
    HIT_ELEMENT_FALLBACK = 0x08,
};

static void set_attack_state(u32 actor, u32 vars) {
    call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438 found =
        call_battle_countActorsWithParamAt0x68_810A534_sub_810A438(actor);

    /* The original keeps using r5 and r7 as the callee left them. */
    actor = found.r5;
    vars = found.r7;

    /* If the counted actors matched, start the attack with the long timer. */
    if (found.r0 != 0) {
        ST8(actor + oBattleObject_CurAnim, ANIM_ATTACK_START);
        ST16(vars + oAIAttackVars_StepTimer, STEP_TIMER_INITIAL);
        ST16(vars + oAIAttackVars_HitElement, HIT_ELEMENT_INITIAL);
    }

    /* With no extra-vars pointer, start the attack using the stored duration. */
    if (LD32(actor + oBattleObject_ExtraVars) == 0) {
        ST8(actor + oBattleObject_CurAnim, ANIM_ATTACK_START);
        ST16(vars + oAIAttackVars_StepTimer, LD16(vars + oAIAttackVars_AttackDuration));
        ST16(vars + oAIAttackVars_HitElement, HIT_ELEMENT_FALLBACK);
    }
}

Next sub_810A438(void) {
    set_attack_state(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_810A4D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810A4D0;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810A4D0 call_sprite_getFrameParameters_sub_810A4D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810A4D0){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_810A4D0;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_810A4D0 call_object_getFrontDirection_sub_810A4D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_810A4D0){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_80CE7EE_result;
/* register form: generated wrapper: sub_80CE7EE has no typed C interface yet */
static inline call_sub_80CE7EE_result call_sub_80CE7EE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80CE7EE);
    return (call_sub_80CE7EE_result){ R1, R2, R3, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_810A4D0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810A4D0 call_PlaySoundEffect_sub_810A4D0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810A4D0){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-frame effect for sub_810A4D0.
 * Returns the r1 value the original leaves behind: 0x80 on the early exit,
 * otherwise whatever the sound effect call leaves in r1.
 * r3, r5 and r10 are left by the callee wrappers, so the adapter does not set them. */
static u32 update_attack_frame(u32 battle_obj, u32 ai_vars) {
    call_sprite_getFrameParameters_result_sub_810A4D0 frame = call_sprite_getFrameParameters_sub_810A4D0(battle_obj);

    /* Bail out with r1 = 0x80 unless the frame parameters have bit 7 set. */
    if ((frame.r0 & 0x80) == 0)
        return 0x80;

    u32 front = call_object_getFrontDirection_sub_810A4D0(battle_obj).r0;
    u32 panel_x = LD8(battle_obj + oBattleObject_PanelX);
    u32 panel_y = LD8(battle_obj + oBattleObject_PanelY);
    u32 attack_param = LD32(ai_vars + oAIAttackVars_AiAttackParam);
    u32 damage = LD32(ai_vars + oAIAttackVars_Damage);

    /* Spawn the attack at the panel in front of the object. */
    call_sub_80CE7EE_result hit = call_sub_80CE7EE(front + panel_x, panel_y,
                                                   attack_param, 0x18u << 16, 0,
                                                   battle_obj, damage);

    /* Play sound 0xAF; the callee's r2 is passed through as its input. */
    call_PlaySoundEffect_result_sub_810A4D0 sound = call_PlaySoundEffect_sub_810A4D0(0xAF, hit.r2);

    /* Reset the extra timer, set the attack animation, and load the AI timers. */
    ST32(battle_obj + oBattleObject_ExtraVars + 8, 0);
    ST8(battle_obj + oBattleObject_CurAnim, 5);
    ST16(ai_vars + oAIAttackVars_StepTimer, LD16(ai_vars + oAIAttackVars_AttackDuration));
    ST16(ai_vars + oAIAttackVars_HitElement, 0x14);

    return sound.r1;
}

/* sub_810A4D0: 0810A4D0-0810A50C THUMB, bn6f asm31.s:183618
 * inputs: r5 r7 lr; outputs: r1 r3 r5 r10; clobbers: nz c v r0 r2 r4 r6 lr */
Next sub_810A4D0(void) {
    R1 = update_attack_frame(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_810A50C ── */
/* Count down the attack's step timer. When it reaches zero, set the battle
 * object's animation to 6 and the attack's hit element to 0x18.
 * Note: the machine-translated C stored HitElement at offset 0; the disassembly
 * stores it at oAIAttackVars_HitElement, which is what this follows. */
static void tick_attack_step_timer_sub_810A50C(u32 battle_object, u32 ai_vars) {
    u16 timer = (u16)(LD16(ai_vars + oAIAttackVars_StepTimer) - 1);
    ST16(ai_vars + oAIAttackVars_StepTimer, timer);
    if (timer != 0)
        return;
    ST8(battle_object + oBattleObject_CurAnim, 6);
    ST16(ai_vars + oAIAttackVars_HitElement, 0x18);
}

/* sub_810A50C(r5 = battle object, r7 = AI attack vars); r0, flags clobbered. */
Next sub_810A50C(void) {
    tick_attack_step_timer_sub_810A50C(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_checkAttackAnimEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd call_sprite_getFrameParameters_battle_checkAttackAnimEnd(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_battle_checkAttackAnimEnd;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battle_checkAttackAnimEnd call_object_exitAttackState_battle_checkAttackAnimEnd(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battle_checkAttackAnimEnd){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_checkAttackAnimEnd: 0810A51E-0810A534 THUMB, bn6f asm31.s:183667
 *
 * Checks the current frame's parameters. If the animation-end bit (0x80) is
 * set, clears the object's current animation and exits the attack state.
 * Returns r1 and r3 as the original leaves them: r1 = 0x80 when the bit is
 * clear, otherwise r1 from object_exitAttackState; r3 comes from the call
 * that produced it on each path.
 */

#define FRAME_ANIM_END 0x80u

typedef struct {
    u32 r1;
    u32 r3;
} CheckAttackAnimEndResult;

static CheckAttackAnimEndResult check_attack_anim_end(u32 obj, u32 r6, u32 r7) {
    CheckAttackAnimEndResult out;
    call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd frame = call_sprite_getFrameParameters_battle_checkAttackAnimEnd(obj);

    if (!(frame.r0 & FRAME_ANIM_END)) {
        out.r1 = FRAME_ANIM_END;
        out.r3 = frame.r3;
        return out;
    }

    /* Animation has ended: clear the current animation and leave the attack state. */
    ST8(obj + oBattleObject_CurAnim, 0);
    call_object_exitAttackState_result_battle_checkAttackAnimEnd exited = call_object_exitAttackState_battle_checkAttackAnimEnd(obj, r6, r7);
    out.r1 = exited.r1;
    out.r3 = exited.r3;
    return out;
}

Next battle_checkAttackAnimEnd(void) {
    CheckAttackAnimEndResult res = check_attack_anim_end(R5, R6, R7);
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battle_countActorsWithParamAt0x68_810A534 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result){ R0, R1, R3, R4, R5, R6, R7 };
}

/* battle_countActorsWithParamAt0x68_810A534: scan the battle for actors whose per-actor parameter at offset
 * 0x68 is nonzero.  Fixed search parameters: field offset 0x68, actor kind 7,
 * up to 12 actors.  Returns the number of matches (r0), their parameter sum
 * (r1), and the matching actors' data in r5-r7 as produced by the callee; the
 * search runs with the caller's r5 (search context) and r10. */
static call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result
find_actors_with_nonzero_param_0x68(u32 search_context)
{
    return call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum(0x68, 7, 0xC, search_context);
}

/* battle_countActorsWithParamAt0x68_810A534() -> r0 r1 r5 r6 r7 */
Next battle_countActorsWithParamAt0x68_810A534(void) {
    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result result =
        find_actors_with_nonzero_param_0x68(R5);
    R0 = result.r0;
    R1 = result.r1;
    R5 = result.r5;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateClearExtraVarsThenDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateClearExtraVarsThenDispatch;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateClearExtraVarsThenDispatch call_battle_objectUpdateDispatchPhase_80165C2_battle_objectUpdateClearExtraVarsThenDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateClearExtraVarsThenDispatch){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the two extra-variable words when the object is in phase 0, then run the
 * phase dispatcher. Its results (r0-r12, flags) are left in the guest registers by the call. */
static void clear_extra_vars_then_dispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                           u32 r8, u32 r9, u32 r11, u32 r12) {
    if (LD8(r5 + oBattleObject_CurPhase) == 0) {
        ST32(r5 + oBattleObject_ExtraVars, 0u);
        ST32(r5 + oBattleObject_ExtraVars + 4, 0u);
    }
    call_battle_objectUpdateDispatchPhase_80165C2_battle_objectUpdateClearExtraVarsThenDispatch(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
}

/* battle_objectUpdateClearExtraVarsThenDispatch: 0810A5C2. Inputs r2-r9, r11, r12 (r10 untouched).
 * Outputs come from the dispatcher call, so nothing is written here. */
Next battle_objectUpdateClearExtraVarsThenDispatch(void) {
    clear_extra_vars_then_dispatch(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseStepInitExtraVars_810A5D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battleObject_initAndRunAI_8016B02_result;
/* register form: generated wrapper: battleObject_initAndRunAI_8016B02 has no typed C interface yet */
static inline call_battleObject_initAndRunAI_8016B02_result call_battleObject_initAndRunAI_8016B02(u32 r4, u32 r5, u32 r8) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(battleObject_initAndRunAI_8016B02);
    return (call_battleObject_initAndRunAI_8016B02_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objectPhaseStepInitExtraVars_810A5D6: one step of a battle object's per-phase AI (bn6f asm31.s:179874).
 *
 * On the first entry into this phase (PhaseInitialized == 0) the object's two
 * extra phase variables are cleared; then the shared "init and run AI" handler
 * runs for the object.
 *
 * r4/r5/r8 are the arguments the handler expects (r10 is preserved by it).
 * Everything in r1/r5/r8/r9/r10/r11/r12 that callers see is what the handler
 * leaves behind, so the wrapper call leaves the guest registers in their final
 * state and nothing needs to be passed back through the adapter. */

static void object_phase_step(u32 obj_r4, u32 obj_r5, u32 obj_r8)
{
    /* First entry into this phase: reset the object's extra variables. */
    if (LD8(obj_r5 + oBattleObject_PhaseInitialized) == 0) {
        ST32(obj_r5 + oBattleObject_ExtraVars, 0);
        ST32(obj_r5 + oBattleObject_ExtraVars + 4, 0);
    }

    /* battleObject_initAndRunAI_8016B02(r4, r5, r8); r10 stays as on entry.
     * Its register results (r1, r5, r8, r9, r10, r11, r12) are caller-visible
     * outputs and are already in place after this call. */
    call_battleObject_initAndRunAI_8016B02(obj_r4, obj_r5, obj_r8);
}

/* battle_objectPhaseStepInitExtraVars_810A5D6(r4 = object, r5 = object, r8 = object) */
Next battle_objectPhaseStepInitExtraVars_810A5D6(void) {
    object_phase_step(R4, R5, R8);
    RETURN_TO_CALLER();
}

/* ── ai_actorStepTryAttackOrScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_useSelectedChipIfReady_810A6F4_result;
/* register form: generated wrapper: battle_useSelectedChipIfReady_810A6F4 has no typed C interface yet */
static inline call_battle_useSelectedChipIfReady_810A6F4_result call_battle_useSelectedChipIfReady_810A6F4(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_useSelectedChipIfReady_810A6F4);
    return (call_battle_useSelectedChipIfReady_810A6F4_result){ R0, R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Call a script handler through its code address. The original leaves the
 * script id in r0 and the table entry in r1 before the call, so set them. */
static void call_script_handler(u32 handler, u32 script_id) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = script_id;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* AI actor step: use the selected chip if it is ready; otherwise run the
 * actor's current attack script (one of three handlers in the script table). */
static void ai_actor_step_try_attack_or_script(u32 r4, u32 r5, u32 ai_state, u32 r7) {
    call_battle_useSelectedChipIfReady_810A6F4_result res =
        call_battle_useSelectedChipIfReady_810A6F4(r4, r5, r7);
    if (res.r0 != 0)
        return;                                   /* a chip was used this step */

    u32 script_id = LD8(ai_state + oAIState_ScriptId);  /* byte offset into the table */
    u32 handler = LD32(A_off_810A604 + script_id);
    call_script_handler(handler, script_id);
}

/* ai_actorStepTryAttackOrScript(r4, r5, r6 = AI state, r7)
 * r4 and r6 are saved and restored around the work, as the original's push/pop does. */
Next ai_actorStepTryAttackOrScript(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ai_actor_step_try_attack_or_script(saved_r4, R5, saved_r6, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCycle_810A648 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810A648(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_810A648;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810A648 call_GetPositiveSignedRNG_sub_810A648(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810A648){ R0, R2, R3, R7 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_sub_810A648;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810A648 call_object_setAttack0_sub_810A648(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810A648){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* BIOS SVC 6: signed 32-bit divide. R0 / R1 → R0 = quotient, R1 = remainder. */
static u32 swi_signed_divide(u32 dividend, u32 divisor) {
    R0 = dividend; /* register form: SVC 6 reads dividend from R0 */
    R1 = divisor;  /* register form: SVC 6 reads divisor from R1 */
    swi_call(6);
    return R1; /* register form: SVC 6 leaves remainder in R1 */
}

/* Decide the next AI attack cycle for a battle object.
 * Reads object flags, cycles an AI state counter mod 2 or mod 3, consults a
 * lookup table, optionally does a mod-3 RNG gate, then either arms the attack
 * (store 100 to Unk_10, call setAttack0(9), clear Unk_00) or skips (Unk_00=8).
 * Returns the value that must appear in R1 at function exit (the original
 * leaves different incidental values in R1 depending on the path taken). */
static u32 choose_ai_attack(u32 obj, u32 ai_state, u32 attack_vars) {
    u32 flags = call_object_getFlag_sub_810A648(obj);

    bool skip = false;
    u32 r1_on_skip; /* what R1 holds if we take the skip exit */

    if (flags & (1u << 15)) {
        /* Cycle Unk_05 modulo 3, index byte_810A6BA. */
        u8 cur = LD8(ai_state + oAIState_AttackCounter);
        u8 nxt = cur + 1;
        if (nxt >= 3)
            nxt = 0;
        ST8(ai_state + oAIState_AttackCounter, nxt);

        u32 table = A_byte_810A6BA;
        u8 action = LD8(table + (u32)cur);   /* asm: ldrb r0, [r1, r0] indexes with the old counter (r0), not r1 */

        if (action == 1) {
            skip = true;
            r1_on_skip = table;
        } else if (action != 0) {
            /* action is neither 0 nor 1: gate on random % 3 == 0 */
            u32 rand = call_GetPositiveSignedRNG_sub_810A648().r0;
            u32 rem = swi_signed_divide(rand, 3);
            if (rem == 0) {
                skip = true;
                r1_on_skip = 0;
            }
        }
        /* action == 0 → fall through to arm (R1 overwritten by setAttack0) */
    } else if (flags & (1u << 13)) {
        /* Cycle Unk_04 modulo 2, index byte_810A6B8. */
        u8 cur = LD8(ai_state + oAIState_TurnCounter);
        u8 nxt = cur + 1;
        if (nxt >= 2)
            nxt = 0;
        ST8(ai_state + oAIState_TurnCounter, nxt);

        u32 table = A_byte_810A6B8;
        u8 action = LD8(table + (u32)cur);   /* asm: ldrb r0, [r1, r0] indexes with the old counter (r0), not r1 */

        if (action == 1) {
            skip = true;
            r1_on_skip = table;
        } else if (action != 0) {
            u32 rand = call_GetPositiveSignedRNG_sub_810A648().r0;
            u32 rem = swi_signed_divide(rand, 3);
            if (rem == 0) {
                skip = true;
                r1_on_skip = 0;
            }
        }
    } else {
        /* Neither flag set: skip immediately, R1 still holds the bit-13 mask. */
        skip = true;
        r1_on_skip = 1u << 13;
    }

    if (skip) {
        ST8(ai_state + oAIState_ScriptId, 8);
        return r1_on_skip;
    }

    /* Arm the attack. */
    ST16(attack_vars + oAIAttackVars_StepTimer, 0x64);
    u32 r1_from_set = call_object_setAttack0_sub_810A648(9, obj).r1;
    ST8(ai_state + oAIState_ScriptId, 0);
    return r1_from_set;
}

/* battle_aiAttackCycle_810A648(r5 = obj, r6 = ai_state, r7 = attack_vars) -> r1 */
Next battle_aiAttackCycle_810A648(void) {
    R1 = choose_ai_attack(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_useSelectedChipIfReady_810A6F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChipIfReady_810A6F4;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChipIfReady_810A6F4 call_battle_getSelectedChipForUse_800ED90_battle_useSelectedChipIfReady_810A6F4(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChipIfReady_810A6F4){ R0, R1, R2, R3, R5, R6, R7 };
}

/* register form: generated wrapper: battle_getStateUnk40_800A704 has no typed C interface yet */
static inline u32 call_battle_getStateUnk40_800A704_battle_useSelectedChipIfReady_810A6F4(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result_battle_useSelectedChipIfReady_810A6F4;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_useSelectedChipIfReady_810A6F4 call_somethingWriteChipParams_80126E4_battle_useSelectedChipIfReady_810A6F4(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_useSelectedChipIfReady_810A6F4){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_object_setAttack0_result_battle_useSelectedChipIfReady_810A6F4;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_useSelectedChipIfReady_810A6F4 call_object_setAttack0_battle_useSelectedChipIfReady_810A6F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_useSelectedChipIfReady_810A6F4){ R1, R2 };
}

/* register form: generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 has no typed C interface yet */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChipIfReady_810A6F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_decrementChipHeldAndClearChip_800F322);
}

/* Battle state value that must be reached before a chip can be used (compared as signed). */
#define MIN_STATE_UNK40 0x12C
/* Chip id is the low 9 bits of the selection result. */
#define CHIP_ID_MASK 0x1FF

/* r0 is the return value. r4 and r6 come back as they were on entry, because the
 * original pops them off the stack before returning. */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r6;
} use_chip_result;

/* Uses the selected chip if one is ready and the battle state allows it.
 * Returns 1 if the chip was used. Otherwise returns the r6 the selection call
 * left behind, which is what the original leaves in r0 on those paths. */
static u32 try_use_selected_chip_battle_useSelectedChipIfReady_810A6F4(u32 object, u32 entry_r4) {
    call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChipIfReady_810A6F4 sel =
        call_battle_getSelectedChipForUse_800ED90_battle_useSelectedChipIfReady_810A6F4(object, entry_r4, 0);

    /* No chip selected. */
    if (sel.r3 == 0)
        return sel.r6;

    u32 chip_id = sel.r0 & CHIP_ID_MASK;

    /* Battle state not far enough along yet. */
    if ((s32)call_battle_getStateUnk40_800A704_battle_useSelectedChipIfReady_810A6F4() < MIN_STATE_UNK40)
        return sel.r6;

    /* Write the chip's parameters, set its attack, then consume it from the held slot. */
    call_somethingWriteChipParams_80126E4_result_battle_useSelectedChipIfReady_810A6F4 write =
        call_somethingWriteChipParams_80126E4_battle_useSelectedChipIfReady_810A6F4(chip_id, sel.r5, sel.r7);
    call_object_setAttack0_battle_useSelectedChipIfReady_810A6F4(write.r0, write.r5);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChipIfReady_810A6F4(write.r5);
    return 1;
}

/* Wraps the result and restores the entry values of r4 and r6. */
static use_chip_result use_selected_chip_if_ready(u32 object, u32 entry_r4, u32 entry_r6) {
    use_chip_result out;
    out.r0 = try_use_selected_chip_battle_useSelectedChipIfReady_810A6F4(object, entry_r4);
    out.r4 = entry_r4;
    out.r6 = entry_r6;
    return out;
}

/* battle_useSelectedChipIfReady_810A6F4(r4, r5, r6) -> r0 */
Next battle_useSelectedChipIfReady_810A6F4(void) {
    use_chip_result res = use_selected_chip_if_ready(R5, R4, R6);
    R0 = res.r0;
    R4 = res.r4;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sub_810A724 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel_sub_810A724(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

typedef struct { u32 r0, r4, r5; } call_battle_getUnoccupiedRowMask_result;
/* register form: generated wrapper: battle_getUnoccupiedRowMask has no typed C interface yet */
static inline call_battle_getUnoccupiedRowMask_result call_battle_getUnoccupiedRowMask(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_getUnoccupiedRowMask);
    return (call_battle_getUnoccupiedRowMask_result){ R0, R4, R5 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_sub_810A724;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810A724 call_GetAllianceDependentPanelParamArgs_sub_810A724(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810A724){ R2, R3 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_sub_810A724;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_810A724 call_object_checkPanelParameters_sub_810A724(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_810A724){ R0, R4, R5 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_object_getPanelsInColumnFiltered_result_sub_810A724;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_sub_810A724 call_object_getPanelsInColumnFiltered_sub_810A724(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_sub_810A724){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_810A724;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810A724 call_GetPositiveSignedRNG_sub_810A724(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810A724){ R0, R2, R3, R7 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_object_removePanelReserve_result_sub_810A724;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_810A724 call_object_removePanelReserve_sub_810A724(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_810A724){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define STACK_FRAME_SIZE 0x28   /* candidate list (0x18) plus the original's saved registers */

typedef struct {
    u32 x;
    u32 y;
} PanelPos;

/* BIOS Div (svc 6): returns the remainder of value / divisor. */
static u32 bios_mod(u32 value, u32 divisor) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = value;
    R1 = divisor;
    swi_call(6);
    return R1;
}

/* Choose a destination panel for the object at `obj`.
 * First choice: a random one of the valid panels in the object's column, among the
 * unoccupied rows 1-3. Otherwise the column's panel on the row stored at ai+0x13.
 * Otherwise a random panel from a column-wide search, else the current panel. */
/* register form: the candidate list is a guest stack buffer whose address is passed to
 * object_getPanelsInColumnFiltered in r7, which must be restored afterwards. */
static PanelPos pick_destination_panel(u32 ai, u32 obj, u32 r6_in) {
    PanelPos dest;
    u32 saved_r7 = R7;
    u32 candidates;
    u32 count = 0;
    u32 row_mask;
    u32 row;

    SP -= STACK_FRAME_SIZE;
    candidates = SP;        /* one byte per panel: row << 4 | column */

    /* keep the current panel reserved while searching */
    call_object_reservePanel_sub_810A724(LD8(obj + oBattleObject_PanelX), LD8(obj + oBattleObject_PanelY), obj);

    row_mask = call_battle_getUnoccupiedRowMask(obj, r6_in).r0;
    for (row = 1; row <= 3; row++, row_mask >>= 1) {
        if (row_mask & 1) {
            u32 column = LD8(obj + oBattleObject_PanelX);
            call_GetAllianceDependentPanelParamArgs_result_sub_810A724 params =
                call_GetAllianceDependentPanelParamArgs_sub_810A724(A_byte_810A7D0, obj);

            if (call_object_checkPanelParameters_sub_810A724(column, row, params.r2, params.r3).r0 != 0) {
                ST8(candidates + count, column | (row << 4));
                count++;
            }
        }
    }

    if (count == 0) {
        /* fallback: the row remembered in the AI data */
        u32 column = LD8(obj + oBattleObject_PanelX);
        u32 saved_row = LD8(ai + 0x13);
        call_GetAllianceDependentPanelParamArgs_result_sub_810A724 params =
            call_GetAllianceDependentPanelParamArgs_sub_810A724(A_byte_810A7D0, obj);

        if (call_object_checkPanelParameters_sub_810A724(column, saved_row, params.r2, params.r3).r0 != 0) {
            dest.x = column;
            dest.y = saved_row;
        } else {
            column = LD8(obj + oBattleObject_PanelX);
            params = call_GetAllianceDependentPanelParamArgs_sub_810A724(A_byte_810A7D0, obj);
            count = call_object_getPanelsInColumnFiltered_sub_810A724(column, params.r2, params.r3, candidates).r0;
            if (count == 0) {
                /* nowhere to go: stay put */
                dest.x = LD8(obj + oBattleObject_PanelX);
                dest.y = LD8(obj + oBattleObject_PanelY);
            }
        }
    }

    if (count != 0) {
        /* pick one of the candidates at random */
        u32 random = call_GetPositiveSignedRNG_sub_810A724().r0;
        u32 entry = LD8(candidates + bios_mod(random, count));
        dest.x = entry & 7;
        dest.y = entry >> 4;
    }

    call_object_removePanelReserve_sub_810A724(LD8(obj + oBattleObject_PanelX), LD8(obj + oBattleObject_PanelY), obj);

    SP += STACK_FRAME_SIZE;
    R7 = saved_r7;
    return dest;
}

/* sub_810A724(r0 = AI data, r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next sub_810A724(void) {
    PanelPos dest = pick_destination_panel(R0, R5, R6);
    R0 = dest.x;
    R1 = dest.y;
    RETURN_TO_CALLER();
}

/* ── battle_getUnoccupiedRowMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r7; } call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask call_object_getEnemyByNameRange_battle_getUnoccupiedRowMask(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask){ R0, R4, R5, R7 };
}

/* Bit for a panel row, as ARM's "lsl r2, r1" computes it: the shift is the low byte of (row - 1),
 * and shift amounts of 32 or more give 0. */
static u32 row_bit(u8 panelRow) {
    u32 shift = (u8)(panelRow - 1);
    if (shift >= 32)
        return 0;
    return 1u << shift;
}

typedef struct {
    u32 mask;   /* r0 on return */
    u32 r4;     /* restored entry value (the original pops r4) */
    u32 r5;     /* as left by the enemy-range search */
    u32 r7;     /* restored entry value (the original pops r7) */
} RowMaskResult;

/* Builds the mask of panel rows with no enemy in the range: starts from the all-rows value
 * the search returns and clears the row of every enemy found. */
static RowMaskResult get_unoccupied_row_mask(u32 battleObj, u32 savedR4, u32 savedR6,
                                             u32 savedR7, u32 buf) {
    u32 alliance = LD8(battleObj + oBattleObject_Alliance);
    call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask found =
        call_object_getEnemyByNameRange_battle_getUnoccupiedRowMask(buf, 7, 12, alliance, 7, battleObj, savedR6, buf);

    u32 mask = found.r4;
    s32 count = (s32)found.r0;

    for (s32 i = 0; i < count; i++) {
        u32 unit = LD32(found.r7 + 4u * (u32)i);
        u8 panelY = LD8(unit + oBattleObject_PanelY);
        u8 curAction = LD8(unit + oBattleObject_CurAction);

        /* An enemy that is mid-move (action 0xA) occupies its destination row instead. */
        if (curAction == 0xA)
            panelY = LD8(unit + oBattleObject_FuturePanelY);

        mask &= ~row_bit(panelY);
    }

    RowMaskResult result = { mask, savedR4, found.r5, savedR7 };
    return result;
}

Next battle_getUnoccupiedRowMask(void) {
    /* register form: the 16-byte scratch buffer for the enemy list lives on the stack,
     * and its guest address is passed to the callee */
    SP -= 0x10;
    RowMaskResult res = get_unoccupied_row_mask(R5, R4, R6, R7, SP);
    SP += 0x10;
    R0 = res.mask;
    R4 = res.r4;
    R5 = res.r5;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDispatchSubStep ── */
/* AI attack step sub-step dispatcher (0x0810AF30).
 * Reads the sub-step byte offset from the AI attack variable block at r7,
 * looks it up in a three-entry jump table, and calls the handler.
 * The handler sees the sub-step byte in r0 and the handler address in r1;
 * all other registers pass through from the caller unchanged. */

/* register form: indirect call through the sub-step jump table
 * (mov lr, pc; bx r1) – no generated wrapper covers this.
 * The computed r0/r1 and the pass-through registers must be live in the
 * guest register file at the moment GUEST_CALL_ADDR fires. */
static void dispatch_attack_substep(void)
{
    u32 substep = LD8(R7 + oAIAttackVars_SubStepIndex);
    u32 target  = LD32(A_off_810AF44 + substep);   /* byte offset into .word table */

    R0 = substep;
    R1 = target;

    GUEST_CALL_ADDR(target);
}

Next ai_attackStepDispatchSubStep(void)
{
    dispatch_attack_substep();
    RETURN_TO_CALLER();
}

/* ── ai_attackStepPlayIntroAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag1_result_ai_attackStepPlayIntroAnim;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_attackStepPlayIntroAnim call_object_setFlag1_ai_attackStepPlayIntroAnim(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_attackStepPlayIntroAnim){ R2 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_attackStepPlayIntroAnim;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_attackStepPlayIntroAnim call_sprite_getFrameParameters_ai_attackStepPlayIntroAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_attackStepPlayIntroAnim){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_ai_attackStepPlayIntroAnim;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_ai_attackStepPlayIntroAnim call_object_setCounterTime_ai_attackStepPlayIntroAnim(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_ai_attackStepPlayIntroAnim){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack state machine: play the intro animation of an attack.
 * object (r5) is the battle object, vars (r7) is this attack's variable block.
 *
 * First call (AttackStepIndex == 0): start the intro animation - set the
 * object flag, clear the scratch word and select the intro animation slot
 * for the current AI difficulty tier (tier * 3 + 1).
 * Later calls: wait until the animation reports its end frame (bit 7 of the
 * sprite frame parameters), then advance the object's animation, start a
 * 30-frame counter and move the attack to sub-step 4.
 *
 * Returns the value the original leaves in r1 on each path:
 *   first-call path   -> 3    (the multiplier from "tier * 3 + 1")
 *   still waiting     -> 0x80 (the mask from the TST)
 *   animation done    -> r1 as left by object_setCounterTime.
 * r2/r3 on exit are whatever the last called routine left there; the
 * wrappers reproduce that, so nothing needs to be written back explicitly. */
static u32 ai_attack_step_play_intro_anim(u32 object, u32 vars) {
    if (LD8(vars + oAIAttackVars_AttackStepIndex) == 0) {
        /* First entry: kick off the intro animation. */
        ST8(vars + oAIAttackVars_AttackStepIndex, 1);
        ST32(vars + oAIAttackVars_ScratchVar, 0);
        call_object_setFlag1_ai_attackStepPlayIntroAnim(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        ST8(object + oBattleObject_CurAnim,
            LD8(vars + oAIAttackVars_AiDifficultyTier) * 3 + 1);
        return 3;
    }

    u32 frameParams = call_sprite_getFrameParameters_ai_attackStepPlayIntroAnim(object).r0;
    if ((frameParams & 0x80) == 0)
        return 0x80;    /* intro animation not finished yet */

    /* Intro animation reached its end frame: advance the animation and arm
     * the attack counter. */
    ST8(object + oBattleObject_CurAnim, LD8(object + oBattleObject_CurAnim) + 1);
    call_object_setCounterTime_result_ai_attackStepPlayIntroAnim counter =
        call_object_setCounterTime_ai_attackStepPlayIntroAnim(0x1E, object);
    ST16(vars + oAIAttackVars_SubStepIndex, 4);
    return counter.r1;
}

/* ai_attackStepPlayIntroAnim: inputs r5 r7 r10 lr; r10 passes through to
 * object_setCounterTime untouched, lr is only the return address. */
Next ai_attackStepPlayIntroAnim(void) {
    R1 = ai_attack_step_play_intro_anim(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_810AF90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_810AF90;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_810AF90 call_object_getFrontDirection_sub_810AF90(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_810AF90){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_highlightPanelIfSomeCondition_8109660_result;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result call_highlightPanelIfSomeCondition_8109660(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_810AF90;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810AF90 call_PlaySoundEffect_sub_810AF90(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810AF90){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance one step of the AI attack sub-sequence for a battle object.
 * Periodically (when bit 2 of the step timer is set) highlights the panel in
 * front of the object, then decrements the step timer.  When the timer hits
 * zero the attack animation advances, the impact sound plays, and the timer
 * resets to the attack's total duration. */
static void ai_attack_step_sub_810AF90(u32 object_ptr, u32 ai_vars_ptr, u32 input_r2) {
    u16 timer = LD16(ai_vars_ptr + oAIAttackVars_StepTimer);

    /* r2 value to forward to PlaySoundEffect if the timer expires */
    u32 sound_r2 = input_r2;

    /* When bit 2 of the step timer is set, highlight the front panel */
    if (timer & 4) {
        u32 front_dir = call_object_getFrontDirection_sub_810AF90(object_ptr).r0;
        u32 panel_x = LD8(object_ptr + oBattleObject_PanelX);
        u32 target_x = front_dir + panel_x;

        u32 alliance = LD8(object_ptr + oBattleObject_Alliance);
        u32 dir_flip = LD8(object_ptr + oBattleObject_DirectionFlip) ^ alliance;

        /* Difficulty tier selects the highlight range: 0 → 4, otherwise → 2 */
        u32 range = (LD8(ai_vars_ptr + oAIAttackVars_AiDifficultyTier) != 0) ? 2 : 4;
        u32 panel_y = LD8(object_ptr + oBattleObject_PanelY);

        call_highlightPanelIfSomeCondition_8109660_result hl =
            call_highlightPanelIfSomeCondition_8109660(target_x, panel_y, range, dir_flip);
        sound_r2 = hl.r2;
    }

    /* Decrement the step timer (reload in case a callee touched it) */
    timer = LD16(ai_vars_ptr + oAIAttackVars_StepTimer);
    timer = timer - 1;
    ST16(ai_vars_ptr + oAIAttackVars_StepTimer, timer);
    if (timer != 0)
        return;

    /* Timer expired: advance animation, play attack sound, reset timer */
    ST8(object_ptr + oBattleObject_CurAnim,
        LD8(object_ptr + oBattleObject_CurAnim) + 1);

    call_PlaySoundEffect_sub_810AF90(0xB0, sound_r2);

    ST16(ai_vars_ptr + oAIAttackVars_StepTimer,
         LD16(ai_vars_ptr + oAIAttackVars_AttackDuration));
    ST16(ai_vars_ptr + oAIAttackVars_SubStepIndex, 8);
}

/* battle_aiAttackStep_810AF90(r2 = sound param, r5 = object, r7 = ai vars, lr) -> r1 r2 r3 r4 r5 r6 r7 r10 lr */
Next battle_aiAttackStep_810AF90(void) {
    ai_attack_step_sub_810AF90(R5, R7, R2);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepExitOnScratch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ai_attackStepDispatchSubStep_result_ai_attackStepExitOnScratch;
/* register form: generated wrapper: ai_attackStepDispatchSubStep has no typed C interface yet */
static inline call_ai_attackStepDispatchSubStep_result_ai_attackStepExitOnScratch call_ai_attackStepDispatchSubStep_ai_attackStepExitOnScratch(u32 r2, u32 r5, u32 r7) {
    R2 = r2;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackStepDispatchSubStep);
    return (call_ai_attackStepDispatchSubStep_result_ai_attackStepExitOnScratch){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackStepExitOnScratch;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackStepExitOnScratch call_object_exitAttackState_ai_attackStepExitOnScratch(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackStepExitOnScratch){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* r0 and the condition flags as the step leaves them. The flags are carried as
 * operands: a compare that yields C and V, then a value that yields N and Z. */
typedef struct {
    u32 r0;
    u32 cmp_a, cmp_b;
    u32 nz_value;
} AttackStepExit;

/* Run the current attack sub-step; once it has set the scratch variable,
 * leave the attack state. */
static AttackStepExit attack_step_exit_on_scratch(u32 r2, u32 obj, u32 attack_vars) {
    /* indexed by [carry][overflow]: operands of a CMP that produces them */
    static const u32 cmp_operands[2][2][2] = {
        { { 0, 1 }, { 0x7FFFFFFF, 0xFFFFFFFF } },
        { { 0, 0 }, { 0x80000000, 1 } },
    };
    AttackStepExit out;
    call_ai_attackStepDispatchSubStep_result_ai_attackStepExitOnScratch step =
        call_ai_attackStepDispatchSubStep_ai_attackStepExitOnScratch(r2, obj, attack_vars);
    u32 scratch = LD32(step.r7 + oAIAttackVars_ScratchVar);

    if (scratch == 0) {
        /* keep attacking: flags are those of comparing 0 with 0 */
        out.r0 = scratch;
        out.cmp_a = 0;
        out.cmp_b = 0;
        out.nz_value = 0;
    } else {
        call_object_exitAttackState_result_ai_attackStepExitOnScratch done =
            call_object_exitAttackState_ai_attackStepExitOnScratch(step.r5, step.r6, step.r7);
        out.r0 = done.r0;
        out.cmp_a = cmp_operands[done.c][done.v][0];
        out.cmp_b = cmp_operands[done.c][done.v][1];
        out.nz_value = done.z ? 0 : done.n ? 0x80000000 : 1;
    }
    return out;
}

Next ai_attackStepExitOnScratch(void) {
    AttackStepExit result = attack_step_exit_on_scratch(R2, R5, R7);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAttackByHitElement_810B06A ── */
/* Hit-element jump table (off_810B07C), indexed by the HitElement byte
 * of the AI attack vars:
 *   0: ai_slideLungeAttackStart              (no-op / default for unknown element)
 *   1: ai_lungeTowardTargetPanel
 *   2: ai_setAttackTargetPanel
 *   3: ai_lungeTowardTargetPanel
 *   4: ai_endAttackIntoMove
 */

/* register form: dispatch to the selected handler through the jump-table
 * address (ldr r1,[off_810B07C,element]; bx r1).  The original pushes
 * {r6,lr} so the handler can read the caller's return address and r6 at
 * fixed offsets below SP, and pops them back to restore r6 and the true
 * caller lr before returning.  GUEST_CALL_ADDR cannot replace the push/
 * pop because the saved lr must be placed in the caller's stack frame. */
static void dispatch_handler(u32 handler_addr, u32 element) {
    SP -= 8;
    ST32(SP, R6);
    ST32(SP + 4, LR);

    R0 = element;
    R1 = handler_addr;
    GUEST_CALL_ADDR(handler_addr);

    /* pop {r6,pc} equivalent: restore r6 from the stack and reload the
     * original caller return address into LR for the adapter's
     * RETURN_TO_CALLER. */
    R6 = LD32(SP);
    LR = LD32(SP + 4);
    SP += 8;
}

/* Read HitElement from the AI attack vars and dispatch the corresponding
 * attack-action handler from the jump table. */
static void run_attack_action(u32 attack_vars) {
    u32 element = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 handler_addr = LD32(A_off_810B07C + element);
    dispatch_handler(handler_addr, element);
}

/* battle_dispatchAttackByHitElement_810B06A (r7 = AI attack vars) -> r1 r5 r8 r9 r10 r11 r12 */
Next battle_dispatchAttackByHitElement_810B06A(void) {
    run_attack_action(R7);
    RETURN_TO_CALLER();
}

/* ── ai_setAttackTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ai_attackStepDispatchSubStep_result;
/* register form: generated wrapper: ai_attackStepDispatchSubStep has no typed C interface yet */
static inline call_ai_attackStepDispatchSubStep_result call_ai_attackStepDispatchSubStep(u32 r2, u32 r5, u32 r7) {
    R2 = r2;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackStepDispatchSubStep);
    return (call_ai_attackStepDispatchSubStep_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* ai_setAttackTargetPanel: runs one attack-step dispatch, then if the
 * dispatch set the scratch flag, unpacks the target panel (X,Y) from
 * Unk_40 and writes them plus hit-element 0xC into the AI attack vars.
 *   X = Unk_40 & 0x7   (lsl #29; lsr #29)
 *   Y = Unk_40 >> 4   (full value stays in r1; strb truncates for memory)
 * Output r1 is the dispatch's r1 when scratch is zero, otherwise Y. */
static u32 ai_set_attack_target_panel(u32 r2, u32 r5, u32 r7) {
    call_ai_attackStepDispatchSubStep_result step =
        call_ai_attackStepDispatchSubStep(r2, r5, r7);

    /* r7 may have been rewritten by the dispatch */
    u32 vars = step.r7;
    u32 r1   = step.r1;

    if (LD32(vars + oAIAttackVars_ScratchVar) != 0) {
        u32 packed  = LD32(vars + oAIAttackVars_Unk_40);
        u32 panel_x = packed & 0x7;        /* keep low 3 bits */
        u32 panel_y = packed >> 4;         /* full shifted value for r1 */
        ST8(vars + oAIAttackVars_TargetPanelX, panel_x);
        ST8(vars + oAIAttackVars_TargetPanelY, panel_y);
        ST16(vars + oAIAttackVars_HitElement, 0xC);
        r1 = panel_y;
    }

    return r1;
}

/* ai_setAttackTargetPanel (0x0810b13e)
 * inputs: r2 r5 r7 | outputs: r1 r5 r8 r9 r10 r11 r12 */
Next ai_setAttackTargetPanel(void) {
    R1 = ai_set_attack_target_panel(R2, R5, R7);
    RETURN_TO_CALLER();
}

/* ── spawn_allyWithRandomDir_810B30C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_spawn_t1_0x47_probablyGeneric_80C468C_result;
/* register form: generated wrapper: spawn_t1_0x47_probablyGeneric_80C468C has no typed C interface yet */
static inline call_spawn_t1_0x47_probablyGeneric_80C468C_result call_spawn_t1_0x47_probablyGeneric_80C468C(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    return (call_spawn_t1_0x47_probablyGeneric_80C468C_result){ R0, R4, R5, R6, R7 };
}

/* register form: generated wrapper: battle_setObjectExtraFlagC_80C46C6 has no typed C interface yet */
static inline void call_sub_80C46C6(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setObjectExtraFlagC_80C46C6);
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_810B30C;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810B30C call_GetPositiveSignedRNG_sub_810B30C(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810B30C){ R0, R2, R3, R7 };
}

/* Spawn a generic type-1 ally for a battle object, pick a random movement
 * direction (−1 or +1 from RNG bit 0), and clear a status halfword at 0x6C.
 * Returns the operand fed to the final SUBS so the adapter can set flags. */
static u32 init_battle_obj(u32 caller_arg, u32 obj) {
    /* Spawn with descriptor 0x7000404, extra args (0, 0xFF). */
    call_spawn_t1_0x47_probablyGeneric_80C468C_result spawn =
        call_spawn_t1_0x47_probablyGeneric_80C468C(caller_arg, 0, 0xFF, 0x7000404, obj);
    ST32(obj + oBattleObject_ExtraVars, spawn.r0);

    /* Post-spawn hook. */
    call_sub_80C46C6(spawn.r0);

    /* Direction: bit 0 of positive RNG → (0 or 2) - 1 = −1 or +1. */
    call_GetPositiveSignedRNG_result_sub_810B30C rng = call_GetPositiveSignedRNG_sub_810B30C();
    u32 subs_operand = (rng.r0 & 1u) << 1;
    ST32(obj + (oBattleObject_ExtraVars + 8), subs_operand - 1);

    /* Clear the status halfword. */
    ST16(obj + 0x6C, 0);

    return subs_operand;
}

/* spawn_allyWithRandomDir_810B30C(r1 = caller_arg, r5 = battle_object) -> r0 r1 r2 r3 r4 nzcv
 * r2/r3/r4 are already in the guest registers from the wrapper calls;
 * r5/r6/r7 preserved. */
Next spawn_allyWithRandomDir_810B30C(void) {
    u32 subs_operand = init_battle_obj(R1, R5);
    R0 = 0x6C;
    R1 = 0;
    SET_FLAGS_CMP(subs_operand, 1);   /* C and V from the SUBS r0, #1 */
    SET_FLAGS_NZ(0);                  /* MOV r1, #0 overwrites N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateExtraVarsCall ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_setObjectStateActionPhase8 has no typed C interface yet */
static inline void call_battle_setObjectStateActionPhase8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setObjectStateActionPhase8);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateExtraVarsCall;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateExtraVarsCall call_battle_objectUpdateDispatchPhase_80165C2_battle_objectUpdateExtraVarsCall(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateExtraVarsCall){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objectUpdateExtraVarsCall: 0810B338-0810B350 THUMB, bn6f asm31.s:185489.
 * If the object is in phase 0 and has extra vars, run its state action once,
 * then always run the phase dispatcher. Results come from the dispatcher's
 * registers, so nothing is computed here. */
static void update_object_extra_vars_and_dispatch(u32 r2, u32 r3, u32 r4, u32 object,
                                                  u32 r6, u32 r7, u32 r8, u32 r9,
                                                  u32 r11, u32 r12) {
    u8 curPhase = LD8(object + oBattleObject_CurPhase);
    if (curPhase == 0) {
        u32 extraVars = LD32(object + oBattleObject_ExtraVars);
        if (extraVars != 0)
            call_battle_setObjectStateActionPhase8(extraVars);
    }
    call_battle_objectUpdateDispatchPhase_80165C2_battle_objectUpdateExtraVarsCall(r2, r3, r4, object, r6, r7, r8, r9, r11, r12);
}

/* Thin adapter. r10 is left alone by the dispatcher wrapper. */
Next battle_objectUpdateExtraVarsCall(void) {
    update_object_extra_vars_and_dispatch(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_tryUseSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result_battle_tryUseSelectedChip;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_tryUseSelectedChip call_battle_getSelectedChipForUse_800ED90_battle_tryUseSelectedChip(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_tryUseSelectedChip){ R0, R1, R2, R3, R5, R6, R7 };
}

/* register form: generated wrapper: battle_getStateUnk40_800A704 has no typed C interface yet */
static inline u32 call_battle_getStateUnk40_800A704_battle_tryUseSelectedChip(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

typedef struct { u32 r0, r4, r6; } call_sub_810B584_result;
/* register form: generated wrapper: sub_810B584 has no typed C interface yet */
static inline call_sub_810B584_result call_sub_810B584(void) {
    GUEST_CALL(sub_810B584);
    return (call_sub_810B584_result){ R0, R4, R6 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result_battle_tryUseSelectedChip;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_tryUseSelectedChip call_somethingWriteChipParams_80126E4_battle_tryUseSelectedChip(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_tryUseSelectedChip){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_object_setAttack0_result_battle_tryUseSelectedChip;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_tryUseSelectedChip call_object_setAttack0_battle_tryUseSelectedChip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_tryUseSelectedChip){ R1, R2 };
}

/* register form: generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 has no typed C interface yet */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battle_tryUseSelectedChip(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_decrementChipHeldAndClearChip_800F322);
}

#define BATTLE_STATE_MIN  0x12C   /* battle state counter must reach this value */
#define GATE_MIN_VALUE    3       /* sub_810B584 must return at least this */

/* Uses the selected chip if the lookup found one, the battle state is high enough,
 * and the gate routine passes. On success it writes the chip's parameters, sets its
 * attack, and clears the chip from the held slot.
 * Returns 1 if the chip was used, else the r6 value left by the last call made.
 * (r4 and r6 are restored by the adapter.) */
static u32 try_use_selected_chip(u32 caller_r4, u32 caller_r5) {
    call_battle_getSelectedChipForUse_800ED90_result_battle_tryUseSelectedChip sel =
        call_battle_getSelectedChipForUse_800ED90_battle_tryUseSelectedChip(caller_r5, caller_r4, 0);
    call_sub_810B584_result gate;
    call_somethingWriteChipParams_80126E4_result_battle_tryUseSelectedChip written;

    /* No chip selected. */
    if (sel.r3 == 0)
        return sel.r6;

    /* Battle state counter must be high enough. */
    if ((s32)call_battle_getStateUnk40_800A704_battle_tryUseSelectedChip() < BATTLE_STATE_MIN)
        return sel.r6;

    /* Gate routine must pass. Its r4 result is the chip id passed on in r0. */
    gate = call_sub_810B584();
    if ((s32)gate.r0 < GATE_MIN_VALUE)
        return gate.r6;

    /* Use the chip. */
    written = call_somethingWriteChipParams_80126E4_battle_tryUseSelectedChip(gate.r4, sel.r5, sel.r7);
    call_object_setAttack0_battle_tryUseSelectedChip(written.r0, written.r5);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battle_tryUseSelectedChip(written.r5);

    return 1;
}

/* battle_tryUseSelectedChip: r4 r5 -> r0 (r4 and r6 are preserved, as the
 * original's push/pop restores them) */
Next battle_tryUseSelectedChip(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R0 = try_use_selected_chip(R4, R5);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_checkPanelReachMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7; } call_sub_8109708_result;
/* register form: generated wrapper: sub_8109708 has no typed C interface yet */
static inline call_sub_8109708_result call_sub_8109708(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_8109708);
    return (call_sub_8109708_result){ R0, R2, R4, R5, R6, R7 };
}

/* Build a bitmask indicating whether the panel (given by r0/r1) is
 * reachable along two specific AI paths (r2=4 and r2=2) according
 * to sub_8109708.  Bit 0 set = path-4 reachable, bit 1 set = path-2
 * reachable.  r5 is the current AI context passed to the helper. */
static u32 ai_checkPanelReachMask_impl(u32 panelData, u32 panelInfo, u32 aiContext) {
    u32 mask = 0;

    /* Probe reachability for path type 4. */
    call_sub_8109708_result first = call_sub_8109708(panelData, panelInfo, 4, aiContext);
    if (first.r0 != 0)
        mask = 1;

    /* Probe reachability for path type 2. */
    call_sub_8109708_result second = call_sub_8109708(panelData, panelInfo, 2, aiContext);
    if (second.r0 != 0)
        mask |= 2;

    return mask;
}

/* ai_checkPanelReachMask(r0 = panel data, r1 = panel info, r5 = ai context) -> r0 = reach mask */
Next ai_checkPanelReachMask(void) {
    R0 = ai_checkPanelReachMask_impl(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── battle_getFrontPanelParamChecked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_getFrontPanelParamChecked;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_getFrontPanelParamChecked call_object_getFrontDirection_battle_getFrontPanelParamChecked(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_getFrontPanelParamChecked){ R0 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked call_GetAllianceDependentPanelParamArgs_battle_getFrontPanelParamChecked(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked){ R2, R3 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battle_getFrontPanelParamChecked;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_getFrontPanelParamChecked call_object_checkPanelParameters_battle_getFrontPanelParamChecked(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_getFrontPanelParamChecked){ R0, R4, R5 };
}

/* Result of the checked front-panel lookup: the panel coordinates to return,
 * plus r4/r5 which the original leaves exactly as it found them. */
typedef struct {
    u32 r0, r1, r4, r5;
} FrontPanelCheckedResult;

/* battle_getFrontPanelParamChecked body.
 * Looks up the panel in front of the object (direction offset + PanelX/Y),
 * validates it against the alliance-dependent panel parameters, and returns
 * the coordinates. If the parameter check fails, x is forced to 0 while the
 * y coordinate is still returned unchanged, matching the original.
 * r4/r5 are pass-through outputs: the original never modifies them. */
static FrontPanelCheckedResult getFrontPanelParamChecked(u32 obj, u32 r4, u32 r5) {
    u32 direction = call_object_getFrontDirection_battle_getFrontPanelParamChecked(obj).r0;
    u32 x = direction + LD8(obj + oBattleObject_PanelX);
    u32 y = LD8(obj + oBattleObject_PanelY);

    call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked params =
        call_GetAllianceDependentPanelParamArgs_battle_getFrontPanelParamChecked(A_byte_810B6E0, obj);

    u32 valid = call_object_checkPanelParameters_battle_getFrontPanelParamChecked(x, y, params.r2, params.r3).r0;
    if (valid == 0)
        x = 0;

    FrontPanelCheckedResult res;
    res.r0 = x;
    res.r1 = y;
    res.r4 = r4;
    res.r5 = r5;
    return res;
}

/* battle_getFrontPanelParamChecked(r5 = object) -> r0 = x, r1 = y, r4/r5 unchanged */
Next battle_getFrontPanelParamChecked(void) {
    FrontPanelCheckedResult res = getFrontPanelParamChecked(R5, R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── ai_swordyTryStepOrFlipDir ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5; bool z, n; } call_battle_checkAlliancePanelAtObjectPos_result;
/* register form: generated wrapper: battle_checkAlliancePanelAtObjectPos has no typed C interface yet */
static inline call_battle_checkAlliancePanelAtObjectPos_result call_battle_checkAlliancePanelAtObjectPos(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkAlliancePanelAtObjectPos);
    return (call_battle_checkAlliancePanelAtObjectPos_result){ R0, R1, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Result of a panel/alliance check, as the callee leaves it in the registers
 * the callers of ai_swordyTryStepOrFlipDir observe. */
typedef struct { u32 r0, r1, r4, r5; } PanelCheckResult;

/* Swordy AI, step attempt: battle_checkAlliancePanelAtObjectPos examines the
 * panel the object would move onto using its stored step offset
 * (oBattleObject_ExtraVars+8) and returns nonzero (Z clear) when that panel is
 * open to the object's alliance. If the current direction is blocked, the step
 * offset is negated (direction flipped) and the check runs again; when both
 * directions are blocked, r0 reports 0. r1/r4 always carry the last check's
 * values, r5 the object pointer (unchanged). */
static PanelCheckResult swordy_try_step_or_flip_dir(u32 obj)
{
    call_battle_checkAlliancePanelAtObjectPos_result check =
        call_battle_checkAlliancePanelAtObjectPos(obj);

    /* Panel in the current direction is usable: report the check's result. */
    if (!check.z)
        return (PanelCheckResult){ check.r0, check.r1, check.r4, check.r5 };

    /* Blocked: flip the stored step offset and try the other direction. */
    u32 step_offset = LD32(obj + oBattleObject_ExtraVars + 8);
    ST32(obj + oBattleObject_ExtraVars + 8, 0 - step_offset);

    check = call_battle_checkAlliancePanelAtObjectPos(obj);
    if (!check.z)
        return (PanelCheckResult){ check.r0, check.r1, check.r4, check.r5 };

    /* Opposite direction is blocked too: no step possible. */
    return (PanelCheckResult){ 0, check.r1, check.r4, check.r5 };
}

/* ai_swordyTryStepOrFlipDir(r5 = battle object) -> r0 r1 r4 r5 */
Next ai_swordyTryStepOrFlipDir(void) {
    PanelCheckResult res = swordy_try_step_or_flip_dir(R5);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_checkAlliancePanelAtObjectPos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_checkAlliancePanelAtObjectPos;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_checkAlliancePanelAtObjectPos call_GetAllianceDependentPanelParamArgs_battle_checkAlliancePanelAtObjectPos(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_checkAlliancePanelAtObjectPos){ R2, R3 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_battle_checkAlliancePanelAtObjectPos;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_checkAlliancePanelAtObjectPos call_object_checkPanelParameters_battle_checkAlliancePanelAtObjectPos(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_checkAlliancePanelAtObjectPos){ R0, R2, R3, R4, R5 };
}

/* Check whether the panel a battle object occupies is valid for its side.
 *
 * The panel position is (PanelX, PanelY + ExtraVars[2]); the alliance-dependent
 * panel parameter table byte_810B6E0 supplies the limits via
 * GetAllianceDependentPanelParamArgs, and object_checkPanelParameters validates
 * the position against them. Returns the panel coordinates in r0/r1 with Z
 * clear when the check passed. r0/r1 are the coordinates, not the check's
 * result: the original pushes them before the calls and pops them back over
 * the callee's r0/r1 right after reading the flags. r4/r5 end exactly as
 * object_checkPanelParameters leaves them, as in the original. */

typedef struct {
    u32 panel_x;   /* -> r0 */
    u32 panel_y;   /* -> r1 */
    u32 check_r0;  /* object_checkPanelParameters' result, feeds the NZ flags */
} PanelCheckResult_battle_checkAlliancePanelAtObjectPos;

static PanelCheckResult_battle_checkAlliancePanelAtObjectPos check_alliance_panel_at_object(u32 object) {
    PanelCheckResult_battle_checkAlliancePanelAtObjectPos result;

    result.panel_x = LD8(object + oBattleObject_PanelX);
    result.panel_y = LD8(object + oBattleObject_PanelY)
                   + LD32(object + (oBattleObject_ExtraVars + 8));

    call_GetAllianceDependentPanelParamArgs_result_battle_checkAlliancePanelAtObjectPos params =
        call_GetAllianceDependentPanelParamArgs_battle_checkAlliancePanelAtObjectPos(A_byte_810B6E0, object);

    result.check_r0 = call_object_checkPanelParameters_battle_checkAlliancePanelAtObjectPos(
        result.panel_x, result.panel_y, params.r2, params.r3).r0;
    return result;
}

/* battle_checkAlliancePanelAtObjectPos(r5 = object) -> nz r0 r1 (r4 r5 pass through) */
Next battle_checkAlliancePanelAtObjectPos(void) {
    PanelCheckResult_battle_checkAlliancePanelAtObjectPos result = check_alliance_panel_at_object(R5);
    R0 = result.panel_x;
    R1 = result.panel_y;
    SET_FLAGS_NZ(result.check_r0);
    RETURN_TO_CALLER();
}

/* ── battle_configureAiAttack_810B6F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r7; } call_GetPositiveSignedRNG_result_sub_810B6F0;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810B6F0 call_GetPositiveSignedRNG_sub_810B6F0(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810B6F0){ R0, R3, R7 };
}

/* Select difficulty (fixed or random coin-flip), then fill AIAttackVars from the
 * version-indexed damage/timing tables and arm the BattleObject extra-var flag.
 * r3 is an output: set by GetPositiveSignedRNG on the random path, unchanged otherwise. */
static u32 configure_ai_attack(u32 mode, u32 ai_data, u32 battle_obj,
                               u32 ai_attack_vars, u32 r3_in) {
    u32 tier;
    u32 damage_table;
    u32 r3_out = r3_in;

    if (mode == 1) {
        tier = 0;
        damage_table = A_byte_810B740;
    } else if (mode == 2) {
        tier = 1;
        damage_table = A_byte_810B746;
    } else {
        /* Random difficulty: flip bit 0 of the RNG result */
        call_GetPositiveSignedRNG_result_sub_810B6F0 rng = call_GetPositiveSignedRNG_sub_810B6F0();
        r3_out = rng.r3;
        if (rng.r0 & 1) {
            tier = 1;
            damage_table = A_byte_810B746;
        } else {
            tier = 0;
            damage_table = A_byte_810B740;
        }
    }

    ST8(ai_attack_vars + oAIAttackVars_AiDifficultyTier, tier);
    ST16(ai_attack_vars + oAIAttackVars_ExtraDamage, 0xA);

    u32 version = LD8(ai_data + oAIData_Version_16);
    ST16(ai_attack_vars + oAIAttackVars_Damage,         LD8(damage_table + version));
    ST16(ai_attack_vars + oAIAttackVars_StepTimer,      LD8(A_byte_810B74C + version));
    ST16(ai_attack_vars + oAIAttackVars_AttackDuration, LD8(A_byte_810B752 + version));
    ST16(ai_attack_vars + oAIAttackVars_SubStepIndex, 0);

    /* Signal that AI attack data is ready in the battle object's extra vars */
    ST32(battle_obj + oBattleObject_ExtraVars + 4, 1);

    return r3_out;
}

/* battle_configureAiAttack_810B6F0(r0 = mode, r4 = AIData*, r5 = BattleObject*, r7 = AIAttackVars*) -> r3, r7 (preserved) */
Next battle_configureAiAttack_810B6F0(void) {
    R3 = configure_ai_attack(R0, R4, R5, R7, R3);
    RETURN_TO_CALLER();
}

/* ── battle_tryUseChipAction_810BC44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R0, R1, R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_tryUseChipAction_810BC44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_tryStartChipAttack_810BDC4_result;
/* register form: generated wrapper: battle_tryStartChipAttack_810BDC4 has no typed C interface yet */
static inline call_battle_tryStartChipAttack_810BDC4_result call_battle_tryStartChipAttack_810BDC4(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_tryStartChipAttack_810BDC4);
    return (call_battle_tryStartChipAttack_810BDC4_result){ R0, R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Battle AI: one step of the chip-use decision for the current object.
 * Field offsets and handler table come from the bn6f disassembly. */

#define OBJ_PENDING_BYTE    0x7C    /* byte cleared at the start of each step */
#define OBJ_ANIM_CHIP_ATTK  1       /* CurAnim set while the chip-attack flag is active */
#define OBJ_LINK_FIELD_88   0x88    /* halfword zeroed when entering the killrEye script */
#define OBJ_FLAG_MASK_A000  0xA000u /* object flags that route to the script path */
#define AI_SCRIPT_KILLREYE  8u      /* ScriptId that the flag path switches to */

/* register form: the handler is a code address read from a jump table and
 * called as `mov lr, pc; bx r1` with the script id in r0. */
static void run_ai_script_handler(u32 handler, u32 script_id) {
    R0 = script_id;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Returns nothing; all results come from the callees' register state. */
static void try_use_chip_action(u32 obj, u32 ai, u32 r4, u32 r7) {
    /* Nothing to do once the battle has ended. */
    if (call_battle_isBattleOver().r0 != 0)
        return;

    /* Clear the pending byte if it is set. */
    if (LD8(obj + OBJ_PENDING_BYTE) != 0)
        ST8(obj + OBJ_PENDING_BYTE, 0);

    if ((call_object_getFlag_battle_tryUseChipAction_810BC44(obj) & OBJ_FLAG_MASK_A000) != 0) {
        /* Flagged object: switch to the killrEye script unless already on it. */
        if (LD8(ai + oAIState_ScriptId) != AI_SCRIPT_KILLREYE) {
            ST8(obj + oBattleObject_CurAnim, OBJ_ANIM_CHIP_ATTK);
            ST8(ai + oAIState_ScriptId, AI_SCRIPT_KILLREYE);
            ST16(obj + OBJ_LINK_FIELD_88, 0);
        }
    } else {
        /* Otherwise try to start a chip attack; stop if it refused. */
        if (call_battle_tryStartChipAttack_810BDC4(r4, obj, r7).r0 != 0)
            return;
    }

    /* Run the handler for the current script id (reloaded, since it may have changed). */
    {
        u32 script_id = LD8(ai + oAIState_ScriptId);
        run_ai_script_handler(LD32(A_off_810BC94 + script_id), script_id);
    }
}

Next battle_tryUseChipAction_810BC44(void) {
    try_use_chip_action(R5, R6, R4, R7);
    RETURN_TO_CALLER();
}

/* ── ai_waitThenScript4 ── */
/* ai_waitThenScript4 — AI state handler that counts a delay, then hands control
 * to script 4. r4 = AI data (holds the version byte selecting the delay table),
 * r6 = AI state (timer + script id).
 *
 * Each call increments the state's timer. Once the timer reaches the per-version
 * threshold from byte_810BBD8, the timer is reset to 0 and the AI's script id is
 * set to 4. r1 always carries the threshold value on return (the original never
 * rewrites it after the table load); flags and r0/r2 are clobbered freely. */
static u32 wait_then_script4(u32 ai_data, u32 ai_state) {
    u32 timer = LD16(ai_state + oAIState_Timer) + 1;
    ST16(ai_state + oAIState_Timer, timer);

    u32 threshold = LD8(A_byte_810BBD8 + LD8(ai_data + oAIData_Version_16));

    if ((s32)timer >= (s32)threshold) {
        ST16(ai_state + oAIState_Timer, 0);
        ST8(ai_state + oAIState_ScriptId, 4);
    }
    return threshold;
}

Next ai_waitThenScript4(void) {
    R1 = wait_then_script4(R4, R6);
    RETURN_TO_CALLER();
}

/* ── battle_tryStartChipAttack_810BDC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result call_battle_getSelectedChipForUse_800ED90(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result){ R0, R1, R2, R3, R5, R6, R7 };
}

/* register form: generated wrapper: battle_getStateUnk40_800A704 has no typed C interface yet */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result call_somethingWriteChipParams_80126E4(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){ R1, R2 };
}

/* register form: generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 has no typed C interface yet */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_decrementChipHeldAndClearChip_800F322);
}

/* Low 9 bits of the selected-chip value form the chip code sent to the attack writer. */
#define CHIP_CODE_MASK 0x1FF

/* Battle phase counter below which a chip attack is not yet permitted. */
#define CHIP_ATTACK_STATE_THRESHOLD 0x12C

/* Result of the chip-attack attempt: the "started" flag in r0 and the final r1. */
typedef struct { u32 r0; u32 r1; } chip_attack_result;

/*
 * Attempt to begin a chip attack for the currently-selected chip.
 * Returns 1 in r0 on success; on failure returns the chip-selection helper's
 * status value (r6) instead.  r1 carries the last value written by callees
 * or, on the phase-check failure path, the threshold constant.
 */
static chip_attack_result battle_tryStartChipAttack(u32 r4, u32 r5, u32 r7) {
    /* Look up which chip the player selected (battle object ptr in r5, r4 is
     * a secondary context register, r6=0 means "not yet committed"). */
    call_battle_getSelectedChipForUse_800ED90_result sel =
        call_battle_getSelectedChipForUse_800ED90(r5, r4, 0);

    /* r3 is the validity flag: zero means no usable chip was found. */
    if (sel.r3 == 0)
        return (chip_attack_result){ sel.r6, sel.r1 };

    /* Mask the full chip value down to the 9-bit chip code. */
    u32 chip_code = sel.r0 & CHIP_CODE_MASK;

    /* The battle phase counter must have passed the selection window. */
    u32 phase = call_battle_getStateUnk40_800A704();
    if ((s32)phase < (s32)CHIP_ATTACK_STATE_THRESHOLD)
        return (chip_attack_result){ sel.r6, CHIP_ATTACK_STATE_THRESHOLD };

    /* Write the chip's attack parameters (damage, hitbox, etc.) into the
     * battle object, keyed by the 9-bit code. */
    call_somethingWriteChipParams_80126E4_result wp =
        call_somethingWriteChipParams_80126E4(chip_code, sel.r5, sel.r7);

    /* Attach the assembled attack descriptor to the player's object. */
    call_object_setAttack0_result atk =
        call_object_setAttack0(wp.r0, wp.r5);

    /* Consume one held copy of the chip and clear the selection slot. */
    call_battleObject_decrementChipHeldAndClearChip_800F322(wp.r5);

    return (chip_attack_result){ 1, atk.r1 };
}

/*
 * battle_tryStartChipAttack_810BDC4(r4, r5, r7, r10) -> r0, r1
 * r4 and r6 are preserved (the original saves/restores them via push/pop);
 * r7 is passed through the wrappers unchanged.
 */
Next battle_tryStartChipAttack_810BDC4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    chip_attack_result res = battle_tryStartChipAttack(R4, R5, R7);
    R0 = res.r0;
    R1 = res.r1; /* register form: r1 is set by a plain ldr (threshold constant)
                    on the phase-check failure path; no wrapper produces it. */
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_assignPanelAttack_810BE2A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R3, R7 };
}

/* battle_assignPanelAttack_810BE2A: 0810BE2A-0810BE74 THUMB, bn6f asm31.s:183015 */
/*   inputs:  r5 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r7 lr
 *   clobbers (unused by callers): -
 *   preserved: r4 r7 */

/* Offsets for the cached panel-position fields in the battle-object struct. */
#define BATTLE_OBJECT_CACHE_X    0x60
#define BATTLE_OBJECT_CACHE_Y    0x61
#define BATTLE_OBJECT_CACHE_ATK  0x62
#define BATTLE_OBJECT_FLAG_63    0x63

/* Result of the panel-attack lookup routine: the stored byte plus the
 * shifted table index so the adapter can reconstruct the LSL carry flag. */
typedef struct {
    u32 result;      /* the byte written to [obj+0x62] */
    u32 shifted_idx; /* (PanelY - 1) << 2, encodes C for SET_FLAGS_ADD */
} PanelLookup;

static PanelLookup panel_attack_lookup(u32 obj) {
    PanelLookup out;

    /* Mark this object's battle-action field as occupied. */
    ST8(obj + BATTLE_OBJECT_FLAG_63, 1);

    /* Cache the current panel coordinates. */
    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    ST8(obj + BATTLE_OBJECT_CACHE_X, panel_x);
    ST8(obj + BATTLE_OBJECT_CACHE_Y, panel_y);

    /* Pick a random column (0–3) for the lookup table. */
    u32 rng_col = call_GetRNG().r0 & 3;

    /* Row index = (PanelY - 1), scaled by 4 to select a pointer from the
     * row-pointer table at off_810BE5C. */
    u32 row_index = (panel_y - 1) << 2;   /* LSL sets C = bit 29 of panel_y-1 */
    u32 row_ptr   = LD32(A_off_810BE5C + row_index);
    u32 value     = LD8(row_ptr + rng_col);

    ST8(obj + BATTLE_OBJECT_CACHE_ATK, value);

    out.result      = value;
    out.shifted_idx = row_index;
    return out;
}

Next battle_assignPanelAttack_810BE2A(void) {
    PanelLookup res = panel_attack_lookup(R5);
    R0 = res.result;
    R1 = 0x62;
    R2 = A_off_810BE5C;
    SET_FLAGS_ADD(0x62, res.shifted_idx);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateInitOnce ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_ai_attackHitClearState8_result;
/* register form: generated wrapper: ai_attackHitClearState8 has no typed C interface yet */
static inline call_ai_attackHitClearState8_result call_ai_attackHitClearState8(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_attackHitClearState8);
    return (call_ai_attackHitClearState8_result){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_ai_attackFreeAuxObjects_result;
/* register form: generated wrapper: ai_attackFreeAuxObjects has no typed C interface yet */
static inline call_ai_attackFreeAuxObjects_result call_ai_attackFreeAuxObjects(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_attackFreeAuxObjects);
    return (call_ai_attackFreeAuxObjects_result){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result call_battle_objectUpdateDispatchPhase_80165C2(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objectUpdateInitOnce: run an battle object's once-per-spawn initialisation
 * (when its CurPhase is still 0: clear its attack hit state and release its aux
 * objects), then hand the object on to the phase dispatcher.
 *
 * Register notes:
 *  - ai_attackHitClearState8 returns the (possibly updated) object pointer in r5,
 *    which ai_attackFreeAuxObjects consumes and refreshes in r4-r7; those updated
 *    r4-r7 are what the phase dispatcher receives on the init path.
 *  - The dispatcher preserves r10 (and so do the two init helpers), so R10 leaves
 *    this function exactly as it entered and the adapter never touches it.
 *  - All flags are clobbered; callers do not branch on them after this call.
 */
typedef struct {
    u32 r1;
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
} object_update_init_once_result;

static object_update_init_once_result object_update_init_once(
    u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
    u32 r8, u32 r9, u32 r11, u32 r12)
{
    /* First update of this object: reset its attack state before dispatching. */
    if (LD8(r5 + oBattleObject_CurPhase) == 0) {
        /* Attack-state pointer lives at offset 0x64 in the object. */
        u32 attackState = LD32(r5 + 0x64);
        u32 cleared = call_ai_attackHitClearState8(attackState).r5;

        call_ai_attackFreeAuxObjects_result aux = call_ai_attackFreeAuxObjects(cleared);
        r4 = aux.r4;
        r5 = aux.r5;
        r6 = aux.r6;
        r7 = aux.r7;
    }

    call_battle_objectUpdateDispatchPhase_80165C2_result dispatch =
        call_battle_objectUpdateDispatchPhase_80165C2(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);

    object_update_init_once_result out;
    out.r1  = dispatch.r1;
    out.r5  = dispatch.r5;
    out.r8  = dispatch.r8;
    out.r9  = dispatch.r9;
    out.r11 = dispatch.r11;
    out.r12 = dispatch.r12;
    return out;
}

/* battle_objectUpdateInitOnce: object update entry (r5 = object, r2-r4/r6-r9/r11/r12 = dispatch state) */
Next battle_objectUpdateInitOnce(void) {
    object_update_init_once_result out =
        object_update_init_once(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    R1 = out.r1;
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatch_810BFB8 ── */
/* battle_aiAttackDispatch_810BFB8: 0810BFB8-0810BFE0 THUMB.
 * Picks the attack-step routine for the attack's HitElement from a table of
 * code addresses and calls it. The routine's register results are left as is.
 * The return address is restored afterwards so the adapter can return to the
 * original caller. */

/* Calls the guest routine at `handler` as `mov lr, pc; bx r1` does:
 * r0 = hit element, r1 = routine address. r7 and the other registers are untouched. */
static void call_attack_handler_battle_aiAttackDispatch_810BFB8(u32 handler, u32 hitElement) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* attackVars is the AI attack-variables block (r7). The table entry is found at
 * A_off_810BFCC + HitElement, as in the original's byte-offset ldr. */
static void run_attack_dispatch(u32 attackVars) {
    u8 hitElement = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_810BFCC + hitElement);
    call_attack_handler_battle_aiAttackDispatch_810BFB8(handler, hitElement);
}

/* battle_aiAttackDispatch_810BFB8: inputs r7 (lr = return address). The callee
 * clobbers lr, so it is saved and restored before returning to the caller. */
Next battle_aiAttackDispatch_810BFB8(void) {
    u32 returnAddress = LR;
    run_attack_dispatch(R7);
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCountdownTick_810C05C ── */
/* Tick the AI attack countdown for one battle object.
 * The half-word at Unk_10 counts down each tick. While it stays non-negative
 * after the decrement nothing else happens; once it goes negative the timer is
 * reloaded from Unk_0c (the attack's repeat interval) and Unk_00 is set to 8,
 * marking the attack as ready to fire.
 * Note the original loads the half-word with ldrh (unsigned): a stored 0xFFFF
 * decrements to a large positive value and keeps the branch taken, so the load
 * must be zero-extending, not sign-extending. The bge tests the result signed. */
static void ai_attack_tick_sub_810C05C(u32 vars) {
    u32 countdown = LD16(vars + oAIAttackVars_StepTimer);

    countdown -= 1;
    ST16(vars + oAIAttackVars_StepTimer, (u16)countdown);

    if ((s32)countdown >= 0)
        return;

    ST16(vars + oAIAttackVars_StepTimer, (u16)LD8(vars + oAIAttackVars_AttackBoost2));
    ST16(vars + oAIAttackVars_HitElement, 8);
}

/* battle_aiAttackCountdownTick_810C05C(r7 = AI attack vars) -> nothing (r0 and flags are clobbered) */
Next battle_aiAttackCountdownTick_810C05C(void) {
    ai_attack_tick_sub_810C05C(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackJumpStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_clearCollisionRegion_result;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result call_object_clearCollisionRegion_ai_attackJumpStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result){ R1 };
}

/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline void call_object_setCollisionRegion_ai_attackJumpStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionPanels_result_ai_attackJumpStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_attackJumpStep call_object_updateCollisionPanels_ai_attackJumpStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_attackJumpStep){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_attackJumpStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackJumpStep call_object_removePanelReserve_ai_attackJumpStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackJumpStep){ R3 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setCoordinatesFromPanels_result_ai_attackJumpStep;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_ai_attackJumpStep call_object_setCoordinatesFromPanels_ai_attackJumpStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_ai_attackJumpStep){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the jumping object along its velocity, manage its collision region
 * while airborne or landed, and finalize the hop when the timer expires.
 * Returns r1: either the threshold 0x100000 or the value left by the
 * collision/coordinate update call that actually ran. */
static u32 ai_attack_jump_step(u32 obj, u32 ai) {
    /* Integrate velocity into position on each axis. */
    u32 xv = LD32(obj + oBattleObject_XVelocity);
    u32 new_x = LD32(obj + oBattleObject_X) + xv;
    ST32(obj + oBattleObject_X, new_x);

    u32 yv = LD32(obj + oBattleObject_YVelocity);
    u32 new_y = LD32(obj + oBattleObject_Y) + yv;
    ST32(obj + oBattleObject_Y, new_y);

    u32 zv = LD32(obj + oBattleObject_ZVelocity);
    u32 new_z = LD32(obj + oBattleObject_Z) + zv;
    ST32(obj + oBattleObject_Z, new_z);

    /* Damp vertical velocity by the AI hop deceleration value. */
    u32 zdamp = LD32(ai + oAIAttackVars_Unk_40);
    ST32(obj + oBattleObject_ZVelocity, zv - zdamp);

    u32 cd_ptr = LD32(obj + oBattleObject_CollisionDataPtr);
    u32 region = LD8(cd_ptr + oCollisionData_Region);

    u32 r1 = (u32)0x10 << 16;  /* landing threshold: 0x100000 */

    if ((s32)new_z < (s32)r1) {
        /* Still airborne: activate collision if not yet set. */
        if (region == 0) {
            call_object_setCollisionRegion_ai_attackJumpStep(1, obj);
            ST8(obj + oBattleObject_PanelX,
                LD8(obj + oBattleObject_FuturePanelX));
            ST8(obj + oBattleObject_PanelY,
                LD8(obj + oBattleObject_FuturePanelY));
            r1 = call_object_updateCollisionPanels_ai_attackJumpStep(obj).r1;
        }
    } else {
        /* At/above landing height: deactivate collision if active. */
        if (region != 0) {
            r1 = call_object_clearCollisionRegion_ai_attackJumpStep(obj).r1;
        }
    }

    /* Decrement the hop step timer. */
    u32 timer = LD16(ai + oAIAttackVars_StepTimer);
    u32 next_timer = timer - 1;
    ST16(ai + oAIAttackVars_StepTimer, next_timer);

    if ((s32)next_timer < 0) {
        /* Hop complete: snap to destination panel and enter landing state. */
        u32 fx = LD8(obj + oBattleObject_FuturePanelX);
        u32 fy = LD8(obj + oBattleObject_FuturePanelY);
        ST8(obj + oBattleObject_PanelX, fx);
        ST8(obj + oBattleObject_PanelY, fy);

        call_object_removePanelReserve_ai_attackJumpStep(fx, fy, obj);
        r1 = call_object_setCoordinatesFromPanels_ai_attackJumpStep(obj).r1;

        ST32(obj + oBattleObject_Z, 0);
        ST16(ai + oAIAttackVars_StepTimer, 0);
        ST8(obj + oBattleObject_CurAnim, 2);
        ST16(ai + oAIAttackVars_HitElement, 0xC);
    }

    return r1;
}

/* ai_attackJumpStep(r5 = obj, r7 = ai) -> r1 */
Next ai_attackJumpStep(void) {
    R1 = ai_attack_jump_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── beastsp_executeAttackStep_810C0E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_beastsp_executeAttackStep_810C0E4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_beastsp_executeAttackStep_810C0E4 call_PlaySoundEffect_beastsp_executeAttackStep_810C0E4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_beastsp_executeAttackStep_810C0E4){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result_beastsp_executeAttackStep_810C0E4;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result_beastsp_executeAttackStep_810C0E4 call_camera_initShakeEffect_80302a8_beastsp_executeAttackStep_810C0E4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result_beastsp_executeAttackStep_810C0E4){ R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_beastsp_executeAttackStep_810C0E4;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_beastsp_executeAttackStep_810C0E4 call_object_getFrontDirection_beastsp_executeAttackStep_810C0E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_beastsp_executeAttackStep_810C0E4){ R0 };
}

typedef struct { u32 r5, r7; } call_battle_spawnBasicObjectKind0x16_80C6CE4_result;
/* register form: generated wrapper: battle_spawnBasicObjectKind0x16_80C6CE4 has no typed C interface yet */
static inline call_battle_spawnBasicObjectKind0x16_80C6CE4_result call_battle_spawnBasicObjectKind0x16_80C6CE4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnBasicObjectKind0x16_80C6CE4);
    return (call_battle_spawnBasicObjectKind0x16_80C6CE4_result){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_battle_spawnCollisionRegionAtObjectPanel_810C14A_result;
/* register form: generated wrapper: battle_spawnCollisionRegionAtObjectPanel_810C14A has no typed C interface yet */
static inline call_battle_spawnCollisionRegionAtObjectPanel_810C14A_result call_battle_spawnCollisionRegionAtObjectPanel_810C14A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnCollisionRegionAtObjectPanel_810C14A);
    return (call_battle_spawnCollisionRegionAtObjectPanel_810C14A_result){ R5, R7 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_beastsp_executeAttackStep_810C0E4;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_beastsp_executeAttackStep_810C0E4 call_sprite_getFrameParameters_beastsp_executeAttackStep_810C0E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_beastsp_executeAttackStep_810C0E4){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_beastsp_executeAttackStep_810C0E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_beastsp_executeAttackStep_810C0E4;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_beastsp_executeAttackStep_810C0E4 call_object_setFlag1_beastsp_executeAttackStep_810C0E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_beastsp_executeAttackStep_810C0E4){ R1, R2 };
}

/* Beast-spirit attack step. The step timer ticks each frame; when it reaches 2 the
 * step fires: play the sound, shake the camera, and spawn the hit objects on the panel
 * in front of the object. Once the sprite reports the attack finished (frame flag 0x80),
 * the object stops animating, starts moving, and the next step is armed.
 * Returns the value the original leaves in r1 (0x80 unless the attack ends this frame). */
static u32 beastsp_execute_attack_step(u32 sound_param, u32 obj, u32 vars) {
    /* ldrh/add/strh: advance the step timer and check for the firing frame */
    u32 timer = LD16(vars + oAIAttackVars_StepTimer) + 1;
    ST16(vars + oAIAttackVars_StepTimer, timer);

    if (timer == 2) {
        call_PlaySoundEffect_result_beastsp_executeAttackStep_810C0E4 sound = call_PlaySoundEffect_beastsp_executeAttackStep_810C0E4(0xC0, sound_param);
        obj = sound.r5;
        vars = sound.r7;

        u32 timer_or_cycles = LD8(vars + oAIAttackVars_TimerOrCycles);
        if (timer_or_cycles != 0) {
            call_camera_initShakeEffect_80302a8_result_beastsp_executeAttackStep_810C0E4 shake =
                call_camera_initShakeEffect_80302a8_beastsp_executeAttackStep_810C0E4(2, timer_or_cycles);

            /* Spawn position: the panel in front of the object */
            u32 front = call_object_getFrontDirection_beastsp_executeAttackStep_810C0E4(obj).r0;
            u32 spawn_x = front + LD8(obj + oBattleObject_PanelX);
            u32 spawn_y = LD8(obj + oBattleObject_PanelY);
            u32 difficulty = LD8(vars + oAIAttackVars_AiDifficultyTier);
            u32 damage = LD32(vars + oAIAttackVars_Damage);

            call_battle_spawnBasicObjectKind0x16_80C6CE4_result spawned =
                call_battle_spawnBasicObjectKind0x16_80C6CE4(spawn_x, spawn_y, shake.r2, 0,
                                                             difficulty, obj, damage);
            obj = spawned.r5;
            vars = spawned.r7;

            /* Optional collision region for attacks that have a sub-step */
            if (LD8(vars + oAIAttackVars_SubStepIndex) != 0) {
                call_battle_spawnCollisionRegionAtObjectPanel_810C14A_result region =
                    call_battle_spawnCollisionRegionAtObjectPanel_810C14A(obj);
                obj = region.r5;
                vars = region.r7;
            }
        }
    }

    /* Runs on every frame, whether or not the step fired */
    call_sprite_getFrameParameters_result_beastsp_executeAttackStep_810C0E4 frame = call_sprite_getFrameParameters_beastsp_executeAttackStep_810C0E4(obj);
    if ((frame.r0 & 0x80) == 0)
        return 0x80;   /* original leaves r1 = 0x80 from its mov before the tst */

    /* Attack finished: stop the animation, start moving, and arm the next step */
    ST8(obj + oBattleObject_CurAnim, 0);
    call_object_clearFlag_beastsp_executeAttackStep_810C0E4(0x40, obj);
    call_object_setFlag1_result_beastsp_executeAttackStep_810C0E4 moving =
        call_object_setFlag1_beastsp_executeAttackStep_810C0E4((u32)1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    ST8(vars + oAIAttackVars_HasMoved, 1);
    ST16(vars + oAIAttackVars_StepTimer, LD16(vars + oAIAttackVars_AttackDuration));
    ST16(vars + oAIAttackVars_HitElement, 0x10);
    return moving.r1;
}

Next beastsp_executeAttackStep_810C0E4(void) {
    /* register form: the spawn wrapper sets r4/r6 to its arguments and the callee does not
     * hand them back; the original pops the entry values, so they are saved here and restored. */
    u32 entry_r4 = R4, entry_r6 = R6;
    R1 = beastsp_execute_attack_step(R2, R5, R7);
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionRegionAtObjectPanel_810C14A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_object_spawnCollisionRegion_result_sub_810C14A;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_sub_810C14A call_object_spawnCollisionRegion_sub_810C14A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_sub_810C14A){ R5 };
}

/* Spawn the standard collision region in front of a battle object.
 *
 * r5 on entry points at the battle object whose panel coordinates seed the
 * region. Everything else the callee needs is constant for every caller of
 * this helper: the shape/extent word 0x3205FF83 (bytes 83 FF 05 32 at
 * byte_810C164), region width 5, offset 0, no extra object, and the
 * 0x4600 kind/mode word built in the asm (mov r7,#0x46; lsl r7,#8).
 *
 * object_spawnCollisionRegion answers with the updated object pointer in r5,
 * which this routine passes through to its own caller. r7 is likewise passed
 * through unchanged (it is listed as an output but the original's push/pop
 * restores the entry value), and r4/r6 are preserved the same way - the
 * callee wrapper leaves the call arguments (0x3205FF83 / 0) in guest r4/r6,
 * so the adapter restores the entry values after the call.
 */

/* Result registers of battle_spawnCollisionRegionAtObjectPanel_810C14A: updated object pointer, plus the
 * pass-through values for the registers the original leaves untouched. */
typedef struct {
    u32 object;   /* r5 out - object pointer as updated by the callee */
    u32 r4;       /* preserved: entry value */
    u32 r6;       /* preserved: entry value */
    u32 r7;       /* r7 out - entry value (the 0x4600 constant lives only inside the call) */
} CollisionRegionSpawn;

static CollisionRegionSpawn spawn_collision_region_for_object(u32 object,
                                                              u32 savedR4,
                                                              u32 savedR6,
                                                              u32 savedR7)
{
    /* Panel position of the object the region is spawned for. */
    u32 panelX = LD8(object + oBattleObject_PanelX);
    u32 panelY = LD8(object + oBattleObject_PanelY);

    call_object_spawnCollisionRegion_result_sub_810C14A spawned =
        call_object_spawnCollisionRegion_sub_810C14A(panelX, panelY, 5, 0,
                                         0x3205FF83, object, 0, 0x4600);

    CollisionRegionSpawn out;
    out.object = spawned.r5;
    out.r4 = savedR4;
    out.r6 = savedR6;
    out.r7 = savedR7;
    return out;
}

/* battle_spawnCollisionRegionAtObjectPanel_810C14A(r5 = object) -> r5 = updated object, r7 unchanged (r4/r6 preserved) */
Next battle_spawnCollisionRegionAtObjectPanel_810C14A(void) {
    CollisionRegionSpawn out = spawn_collision_region_for_object(R5, R4, R6, R7);
    R4 = out.r4;
    R5 = out.object;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tryBeastOutChipAttack_810C282 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryBeastOutChipAttack_810C282;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryBeastOutChipAttack_810C282 call_battle_getSelectedChipForUse_800ED90_battleObject_tryBeastOutChipAttack_810C282(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryBeastOutChipAttack_810C282){ R0, R1, R2, R3, R5, R6, R7 };
}

/* register form: generated wrapper: battle_getStateUnk40_800A704 has no typed C interface yet */
static inline u32 call_battle_getStateUnk40_800A704_battleObject_tryBeastOutChipAttack_810C282(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result_battleObject_tryBeastOutChipAttack_810C282;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battleObject_tryBeastOutChipAttack_810C282 call_somethingWriteChipParams_80126E4_battleObject_tryBeastOutChipAttack_810C282(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battleObject_tryBeastOutChipAttack_810C282){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_object_setAttack0_result_battleObject_tryBeastOutChipAttack_810C282;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battleObject_tryBeastOutChipAttack_810C282 call_object_setAttack0_battleObject_tryBeastOutChipAttack_810C282(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battleObject_tryBeastOutChipAttack_810C282){ R1, R2 };
}

/* register form: generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 has no typed C interface yet */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battleObject_tryBeastOutChipAttack_810C282(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_decrementChipHeldAndClearChip_800F322);
}

/* Chip id is the low 9 bits of the selected chip word. */
#define BEAST_OUT_CHIP_ID_MASK 0x1FFu
/* Battle state must be at least this (signed) to beast out. */
#define BEAST_OUT_MIN_STATE    0x12Cu

/* Beast out the object's selected chip if one is selected and the battle state is high enough.
 * Returns 1 if the attack was started, else 0. */
static u32 try_beast_out_chip_attack(u32 object, u32 callerR4) {
    /* The original starts with r6 = 0 as the failure result. */
    call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryBeastOutChipAttack_810C282 selected =
        call_battle_getSelectedChipForUse_800ED90_battleObject_tryBeastOutChipAttack_810C282(object, callerR4, 0);
    if (selected.r3 == 0)
        return 0;

    u32 chipId = selected.r0 & BEAST_OUT_CHIP_ID_MASK;
    if ((s32)call_battle_getStateUnk40_800A704_battleObject_tryBeastOutChipAttack_810C282() < (s32)BEAST_OUT_MIN_STATE)
        return 0;

    call_somethingWriteChipParams_80126E4_result_battleObject_tryBeastOutChipAttack_810C282 written =
        call_somethingWriteChipParams_80126E4_battleObject_tryBeastOutChipAttack_810C282(chipId, selected.r5, selected.r7);
    call_object_setAttack0_battleObject_tryBeastOutChipAttack_810C282(written.r0, written.r5);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battleObject_tryBeastOutChipAttack_810C282(written.r5);
    return 1;
}

/* battleObject_tryBeastOutChipAttack_810C282: r5 = object, r4 = caller's r4 -> r0 = result */
Next battleObject_tryBeastOutChipAttack_810C282(void) {
    /* The original pops r4 and r6 back to their entry values on return. */
    u32 entryR4 = R4;
    u32 entryR6 = R6;
    R0 = try_beast_out_chip_attack(R5, entryR4);
    R4 = entryR4;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── sub_810C2B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_sub_810C2B2;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810C2B2 call_GetAllianceDependentPanelParamArgs_sub_810C2B2(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810C2B2){ R2, R3 };
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_object_getPanelsInRowFiltered_result_sub_810C2B2;
/* register form: generated wrapper: object_getPanelsInRowFiltered has no typed C interface yet */
static inline call_object_getPanelsInRowFiltered_result_sub_810C2B2 call_object_getPanelsInRowFiltered_sub_810C2B2(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInRowFiltered);
    return (call_object_getPanelsInRowFiltered_result_sub_810C2B2){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r6; bool z, n, c, v; } call_sub_8015C48_result;
/* register form: generated wrapper: sub_8015C48 has no typed C interface yet */
static inline call_sub_8015C48_result call_sub_8015C48(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8015C48);
    return (call_sub_8015C48_result){ R0, R1, R2, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_810C2B2;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810C2B2 call_GetPositiveSignedRNG_sub_810C2B2(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810C2B2){ R0, R2, R3, R7 };
}

/* Panel-list layout: each entry byte holds the row in the high nibble and the column in its low 3 bits. */
#define PANEL_LIST_BYTES 0x18
#define SAVED_REGS_BYTES 12   /* the original's push {r4,r7,lr}, kept so the list sits at the same guest address */

typedef struct {
    u32 x;        /* r0: column, or sub_8015C48's r0 */
    u32 y;        /* r1: row, or sub_8015C48's r1 */
    u32 saved_r7; /* r7: restored by the original's pop */
} PanelPick_sub_810C2B2;

/* Collect the matching panels in the object's row; if there are none, try the rows
 * above and below it. Pick one of them at random and return its coordinates. If no
 * row has a match, fall back to sub_8015C48. */
static PanelPick_sub_810C2B2 pick_random_panel_near_row(u32 obj, u32 actor, u32 entry_r7) {
    PanelPick_sub_810C2B2 out;
    out.saved_r7 = entry_r7;

    /* register form: object_getPanelsInRowFiltered fills a stack buffer at a guest address */
    SP -= SAVED_REGS_BYTES + PANEL_LIST_BYTES;
    u32 list = SP;

    u32 row = LD8(obj + 0x13);
    call_GetAllianceDependentPanelParamArgs_result_sub_810C2B2 args =
        call_GetAllianceDependentPanelParamArgs_sub_810C2B2(A_byte_810C310, actor);
    u32 count = call_object_getPanelsInRowFiltered_sub_810C2B2(row, args.r2, args.r3, list).r0;

    if (count == 0) {
        /* Nothing in this row: gather the row above, then append the row below. */
        args = call_GetAllianceDependentPanelParamArgs_sub_810C2B2(A_byte_810C310, actor);
        u32 count_above = call_object_getPanelsInRowFiltered_sub_810C2B2(row - 1, args.r2, args.r3, list).r0;

        args = call_GetAllianceDependentPanelParamArgs_sub_810C2B2(A_byte_810C310, actor);
        u32 count_below = call_object_getPanelsInRowFiltered_sub_810C2B2(row + 1, args.r2, args.r3,
                                                             list + count_above).r0;
        count = count_below + count_above;

        if (count == 0) {
            call_sub_8015C48_result fallback = call_sub_8015C48(actor);
            out.x = fallback.r0;
            out.y = fallback.r1;
            SP += SAVED_REGS_BYTES + PANEL_LIST_BYTES;
            return out;
        }
    }

    /* Pick a random entry from the list (BIOS Div: random % count). */
    u32 rng = call_GetPositiveSignedRNG_sub_810C2B2().r0;
    u32 index = (u32)((s32)rng % (s32)count);
    u32 entry = LD8(list + index);
    out.y = entry >> 4;
    out.x = entry & 7;

    SP += SAVED_REGS_BYTES + PANEL_LIST_BYTES;
    return out;
}

/* sub_810C2B2(r0 = object, r5 = actor) -> r0 = x, r1 = y */
Next sub_810C2B2(void) {
    PanelPick_sub_810C2B2 pick = pick_random_panel_near_row(R0, R5, R7);
    R0 = pick.x;
    R1 = pick.y;
    R7 = pick.saved_r7;
    RETURN_TO_CALLER();
}
