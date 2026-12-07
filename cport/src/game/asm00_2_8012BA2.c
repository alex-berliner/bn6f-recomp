/*
 * asm00_2_8012BA2.c: readable functions of bn6f asm00_2.s, 0x08012BA2-0x0801728E, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8012C34 ── */
/* sub_8012C34(r0 = value, r1 = flag bits):
 * OR in flag bits selected by r1 into r0. Bit 2 of r1 adds 0x4000,
 * bit 4 adds 0x2000. Returns r0 with the bits applied; r3 is left
 * at 4 as a side effect of the original's scratch register use. */
Next sub_8012C34(void) {
    u32 flags = R1;

    if (flags & 0x2)
        R0 |= 0x4000;
    if (flags & 0x4)
        R0 |= 0x2000;

    R3 = 4;
    RETURN_TO_CALLER();
}

/* ── battle_orChipCrossNaviFlag_8012C4A ── */
/* battle_orChipCrossNaviFlag_8012C4A(r0 = chip slot index, r1 = flags word):
 * Looks up the chip in the given slot and, if it is a chip of the special
 * kind (flags byte has bit 1 set and bit 0 clear, byte 6 == 0x0A) whose
 * battle-navi state byte 0x2C reads 4 or 0x10, ORs the 0x1000 bit into the
 * caller's flags word. Returns the updated flags word in r0.
 * r2 is left holding 2 when the first flag test fails and 1 otherwise,
 * exactly as the original's scratch register ends up; r4/r5/r6 untouched. */
Next battle_orChipCrossNaviFlag_8012C4A(void) {
    u32 result = R1;

    /* R0 (chip slot index) in, R0 (pointer to ChipData) out */
    GUEST_CALL(getChip8021DA8);

    u32 flags = LD8(R0 + 9);
    if (flags & 2) {
        R2 = 1;
        /* bit 0 must be clear, and byte 6 must identify the special kind */
        if (!(flags & 1) && LD8(R0 + 6) == 0x0A) {
            R1 = 0x2C; /* R0 still holds the chip data pointer for the callee */
            GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
            u32 naviState = R0;
            if (naviState == 4 || naviState == 0x10)
                result |= 0x1000;
        }
    } else {
        R2 = 2;
    }

    R0 = result;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviTypeFamilyConstant_8012C7C ── */
/* battle_getNaviTypeFamilyConstant_8012C7C(r0 = battle object):
 * Read the battle object's navi type byte (alliance stats, offset 0x2C) and map it to
 * a constant:
 *   type 0x02 or 0x0E -> 0x4000 if the object pointer is non-null, else 0
 *   type 0x03 or 0x0F -> 0x0028 if the object pointer is non-null, else 0
 *   anything else     -> 0
 * r4 is saved/restored by the original, so it is left untouched for the caller. */
Next battle_getNaviTypeFamilyConstant_8012C7C(void) {
    u32 battleObject = R0;

    R1 = 0x2C;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    u32 naviType = R0;

    u32 result = 0;
    if (naviType == 2 || naviType == 0xE) {
        if (battleObject != 0)
            result = 0x4000;
    } else if (naviType == 3 || naviType == 0xF) {
        if (battleObject != 0)
            result = 0x28;
    }

    R0 = result;
    RETURN_TO_CALLER();
}

/* ── battle_updateNaviAIJoypad_8012DFC ── */
/* Register offsets in the per-navi joypad table (stride 8, based at dword_2036820). */
#define NAVI_JOYPAD_STRIDE  8
#define NAVI_JOYPAD_OFFSET  2

/* register form: calls battle_getPlayerAIData_8010022 outside this file, which has no typed C interface yet */
static u32 get_player_ai_data(u32 *callee_r2) {
    GUEST_CALL(battle_getPlayerAIData_8010022);
    *callee_r2 = R2;
    return R0;
}

/* register form: calls battle_isBattleOver outside this file, which has no typed C interface yet.
 * After the GUEST_CALL the caller does tst r0,r0 which clears C,V and sets N,Z from the result. */
static bool battle_is_over(u32 *callee_r3) {
    GUEST_CALL(battle_isBattleOver);
    *callee_r3 = R3;
    SET_FLAGS_NZ(R0);   /* reproduces tst r0, r0: N,Z from value, C=V=0 */
    return R0 != 0;
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet.
 * The caller's next flag-setting instruction is cmp r0,#0x18 (SUBS stats,0x18). */
static u32 get_navi_stats_byte(u32 navi, u32 field, u32 *callee_r1) {
    R0 = navi;
    R1 = field;
    GUEST_CALL(GetBattleNaviStatsByte);
    *callee_r1 = R1;
    SET_FLAGS_CMP(R0, 0x18);  /* stats,0x18: live for the early-exit path */
    return R0;
}

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet.
 * The callee's flags (NZ) are read by the caller's bne; C,V persist to the return. */
static bool time_stop_active(u32 *callee_r1) {
    GUEST_CALL(battle_isTimeStop);
    *callee_r1 = R1;
    return !ZERO_FLAG();   /* Z clear ⇒ time stop active */
}

typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r7;
} JoypadResult;

/* Advance one AI navi's virtual joypad for a frame.
 * Updates held / released / pressed / up fields from the navi's button state
 * stored in the per-navi table at dword_2036820.  A secondary mirror of the
 * joypad fields (Unk_2a..Unk_30) is zeroed when time-stop is inactive and
 * updated identically when it is active. */
static JoypadResult update_navi_ai_joypad(u32 navi) {
    u32 r2_get;
    u32 ai_data = get_player_ai_data(&r2_get);

    u32 r3_over;
    if (battle_is_over(&r3_over)) {
        ST16(ai_data + oAIData_JoypadHeld,     0);
        ST16(ai_data + oAIData_JoypadReleased, 0);
        ST16(ai_data + oAIData_JoypadPressed,  0);
        ST16(ai_data + oAIData_JoypadUp,       0);
        return (JoypadResult){ 0, r2_get, r3_over, navi };
    }

    u32 r1_stats;
    u32 stats = get_navi_stats_byte(navi, 0x2C, &r1_stats);
    if (stats >= 0x17 && stats <= 0x18)
        return (JoypadResult){ r1_stats, r2_get, r3_over, navi };

    /* Read the navi's current button state from the per-navi table */
    u32 navi_buttons = LD16(A_dword_2036820 + NAVI_JOYPAD_STRIDE * navi + NAVI_JOYPAD_OFFSET);

    /* Main joypad: shift held→released, install new held, derive pressed/up */
    u32 prev_held = LD16(ai_data + oAIData_JoypadHeld);
    ST16(ai_data + oAIData_JoypadReleased, prev_held);
    ST16(ai_data + oAIData_JoypadHeld,     navi_buttons);
    ST16(ai_data + oAIData_JoypadPressed,  (~prev_held) & navi_buttons);
    ST16(ai_data + oAIData_JoypadUp,       (~navi_buttons) & prev_held);

    u32 r1_ts;
    if (!time_stop_active(&r1_ts)) {
        /* Time stop inactive: clear the secondary joypad mirror */
        ST16(ai_data + oAIData_JoypadFrozen, 0);
        ST16(ai_data + oAIData_FrozenJoypadReleased, 0);
        ST16(ai_data + oAIData_TimeStopMirrorHeld, 0);
        ST16(ai_data + oAIData_JoypadHeldPrev, 0);
        return (JoypadResult){ r1_ts, prev_held, navi_buttons, navi };
    }

    /* Time stop active: update secondary joypad mirror with the same edge logic */
    u32 old_unk = LD16(ai_data + oAIData_FrozenJoypadReleased);
    ST16(ai_data + oAIData_JoypadFrozen, old_unk);
    ST16(ai_data + oAIData_FrozenJoypadReleased, navi_buttons);
    ST16(ai_data + oAIData_TimeStopMirrorHeld, (~old_unk) & navi_buttons);
    ST16(ai_data + oAIData_JoypadHeldPrev, (~navi_buttons) & old_unk);
    return (JoypadResult){ r1_ts, old_unk, navi_buttons, navi };
}

/* battle_updateNaviAIJoypad_8012DFC(r0 = navi_index) -> r1, r2, r3, r7, c, v
 * Flags are produced by the last register-form helper on each path
 * (tst-equivalent, cmp-equivalent, or the callee's own flags). */
Next battle_updateNaviAIJoypad_8012DFC(void) {
    JoypadResult r = update_navi_ai_joypad(R0);
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    R7 = r.r7;
    RETURN_TO_CALLER();
}

/* ── returnBoolIfAIDataFlagsAreSet_8012F3E ── */
/* returnBoolIfAIDataFlagsAreSet_8012F3E:
 * Reports whether the "A button held" condition is met for the current AI
 * data. It returns 1 in r0 only when the 0x44 flag word has none of the
 * 0x1000002F bits set, and the 0x48 flag word has the 0x200 bit clear but
 * the 0x10 bit set; otherwise it returns 0. Flags reflect the result. */
Next returnBoolIfAIDataFlagsAreSet_8012F3E(void) {
    u32 result;

    GUEST_CALL(GetAIData_Unk_44_Flag);
    if ((R0 & 0x1000002F) != 0) {
        result = 0;
    } else {
        GUEST_CALL(GetAIDataUnk0x48Flag);
        if ((R0 & 0x200) != 0)
            result = 0;
        else
            result = (R0 & 0x10) != 0 ? 1 : 0;
    }

    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── DeterminePowerAttackChargeTime ── */
/*
 * DeterminePowerAttackChargeTime (0x08012F62)
 *
 * Works out how many frames the navi's charged power attack takes, based on
 * the battle object's AI data. Entry r0 selects the AIData charge field:
 * JOYPAD_B picks oAIData_BPwrAtk directly, anything else picks
 * oAIData_APwrAtk and additionally consults the navi's transformation -- a
 * Beast Over transformation whose current chip is elementless switches to
 * oAIData_BeastOutAPwrAtk instead. r5 holds the battle object whose AIData
 * pointer is read.
 *
 * The original also leaves the charge-table index in r1 (or 0xFF on the
 * "no data" early return) and the powerAttackChargeTimes base address in r2
 * on the paths that load from it; both are part of the register contract, so
 * they are reproduced exactly -- see the register-form helpers below.
 */

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 get_navi_stats_byte_DeterminePowerAttackChargeTime(u32 battleObject, u32 statsOffset) {
    R0 = battleObject;
    R1 = statsOffset;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls getCurChipInBattleHand_8010004 and getChip8021DA8 outside this file, which have no typed C interface yet.
 * The original branches on the Z flag getCurChipInBattleHand_8010004 leaves
 * behind (the disassembly notes that branch can never succeed, since the
 * hand lookup does not set the control codes it seems to test) and feeds its
 * r0 result straight into getChip8021DA8; both behaviours are kept here. */
static u32 current_chip_data(u32 transformation) {
    R0 = transformation;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    if (!ZERO_FLAG())
        GUEST_CALL(getChip8021DA8);   /* r0 still holds the hand chip id */
    return R0;
}

/* register form: the contract lists r2 as an output. On the paths that read
 * the table the original leaves the powerAttackChargeTimes base address in
 * guest r2, while on the 0xFF early return r2 must keep whatever the last
 * callee left behind -- a value that only exists in the guest register file,
 * so the table address has to be placed in r2 exactly where the original's
 * ldr sits, and only on the paths that reach it. */
static u32 load_charge_time(u32 tableIndex) {
    R2 = A_powerAttackChargeTimes_8020404;
    return LD16(R2 + tableIndex);
}

typedef struct {
    u32 chargeTime; /* -> r0: charge frames, or 0xFF when there is no entry */
    u32 r1Value;    /* -> r1: charge-table index, or 0xFF on the early return */
} PowerAttackChargeResult;

static PowerAttackChargeResult determine_power_attack_charge_time(u32 selector, u32 battleObject) {
    PowerAttackChargeResult result;
    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    u32 pwrAtkOffset;
    u32 currentR0 = selector; /* tracks the original's r0 through the lookup chain */

    if (currentR0 == JOYPAD_B) {
        pwrAtkOffset = 7; /* oAIData_BPwrAtk */
    } else {
        pwrAtkOffset = 5; /* oAIData_APwrAtk */

        /* Beast Out transformations may switch to the Beast-Out field,
         * provided the chip currently in the battle hand is elementless. */
        u32 transformation = get_navi_stats_byte_DeterminePowerAttackChargeTime(currentR0, oNaviStats_Transformation);
        currentR0 = transformation;
        if ((s32)transformation >= (s32)TF_GREGARBEAST
                && (s32)transformation <= (s32)TF_FALZARBEASTOVER) {
            u32 chipPtr = current_chip_data(transformation);
            u32 chipElement = LD8(chipPtr + 6 /* oChipData_ChipElement */);
            currentR0 = chipElement;
            if (chipElement == CHIP_ELEM_NONE)
                pwrAtkOffset = oAIData_BeastOutAPwrAtk;
        }
    }

    /* Charge level (navi stats byte 3) picks the row of the charge table. */
    u32 chargeLevelTimes2 = get_navi_stats_byte_DeterminePowerAttackChargeTime(currentR0, 3) * 2;

    u32 pwrAtkStat = LD8(aiData + pwrAtkOffset);
    if (pwrAtkStat == 0xFF) {
        /* No power-attack data: report the maximum charge time. r2 keeps
         * whatever the last callee left behind, as in the original. */
        result.chargeTime = 0xFF;
        result.r1Value = 0xFF;
    } else {
        result.r1Value = pwrAtkStat * 10 + chargeLevelTimes2;
        result.chargeTime = load_charge_time(result.r1Value);
    }
    return result;
}

Next DeterminePowerAttackChargeTime(void) {
    PowerAttackChargeResult out = determine_power_attack_charge_time(R0, R5);
    R0 = out.chargeTime;
    R1 = out.r1Value;
    RETURN_TO_CALLER();
}

/* ── aiTrySelectChipFromHand_801336C ── */
/* aiTrySelectChipFromHand_801336C (r5 = battle object):
 * Decide whether the enemy AI should play the chip currently in its battle
 * hand this frame.  The attack-power hint in the AI data must be unset
 * (0xFF, for both the normal value and the Beast-Out override), the AI
 * condition flags must allow acting, and a real chip must be queued in the
 * hand; otherwise the function bails out with r0 = 0.  When every check
 * passes, ai_tryUseChipFromHand_8013236 performs the actual chip selection and its results
 * (r2/r3, flags) are returned to the caller. */
Next aiTrySelectChipFromHand_801336C(void) {
    /* r1 = the battle object's AI data block */
    R1 = LD32(R5 + oBattleObject_AIDataPtr);

    /* the plain attack-power hint lives at offset 5 (oAIData_APwrAtk) */
    R0 = LD8(R1 + 5);
    SET_FLAGS_CMP(R0, 0xFF);
    if (R0 == 0xFF) {
        /* plain hint not filled in: try the Beast-Out value instead */
        R0 = LD8(R1 + oAIData_BeastOutAPwrAtk);
        SET_FLAGS_CMP(R0, 0xFF);
        if (R0 == 0xFF) {
            /* no attack hint at all: do not select a chip this frame */
            R0 = 0;
            SET_FLAGS_NZ(R0);
            RETURN_TO_CALLER();
        }
    }

    /* ask the AI data whether its condition flags allow acting */
    GUEST_CALL(returnBoolIfAIDataFlagsAreSet_8012F3E); /* answers in Z; the original branches on it */
    if (ZERO_FLAG()) {
        R0 = 0;
        SET_FLAGS_NZ(R0);
        RETURN_TO_CALLER();
    }

    /* act only if a real chip is waiting in the battle hand */
    GUEST_CALL(getCurChipInBattleHand_8010004);
    SET_FLAGS_CMP(R0, 0xFFFF);          /* 0xFFFF = hand is empty */
    if (R0 == 0xFFFF) {
        R0 = 0;
        SET_FLAGS_NZ(R0);
        RETURN_TO_CALLER();
    }

    /* all checks passed: pick the chip (r0 = chip id, r1 = 0xFFFF) */
    R1 = 0xFFFF;
    GUEST_CALL(ai_tryUseChipFromHand_8013236);
    RETURN_TO_CALLER();
}

/* ── aiAttackingBuster_8013396 ── */
/* register form: calls returnBoolIfAIDataFlagsAreSet_8012F3E outside this file,
 * which has no typed C interface yet. Z set => AI data flags are set. */
static bool ai_flags_set(u32 battle_object) {
    R0 = battle_object;
    GUEST_CALL(returnBoolIfAIDataFlagsAreSet_8012F3E);
    return !ZERO_FLAG();
}

/* True when the battle object's AI is using its buster BP/atk:
 * the BPwrAtk slot is not 0xFF (no override) AND the AI buster flags are set.
 * Returns 1 on a buster attack, 0 otherwise. */
static u32 ai_attacking_buster(u32 battle_object) {
    u32 ai_data = LD32(battle_object + oBattleObject_AIDataPtr);
    if (LD8(ai_data + oAIData_BPwrAtk) == 0xFF)
        return 0;
    return ai_flags_set(battle_object) ? 1 : 0;
}

/* aiAttackingBuster_8013396: r5 = battle object, lr = return -> nz c v r0 */
Next aiAttackingBuster_8013396(void) {
    R0 = ai_attacking_buster(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initSlotsOrderPhaseB_80133EC ── */
/* battle_initSlotsOrderPhaseB_80133EC: initialize the seven battle "slot" entries in one of two orders.
 * The pointer table at off_801340C selects the order list; entry 4 points to
 * byte_801341B = { 0, 6, 7, 8, 9, A, B }. For each of the 7 entries it calls
 * init_8013B4E(index, order[index]).
 *
 * r5 and r6 are only scratch here (the original saves/restores them), and
 * r0/r1/LR are clobbered by the calls; everything else passes through. */
Next battle_initSlotsOrderPhaseB_80133EC(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;

    /* order list = off_801340C[4] (points at byte_801341B) */
    u32 orderList = LD32(A_off_801340C + 4);

    for (u32 i = 0; i < 7; i++) {
        R0 = i;
        R1 = LD8(orderList + i);
        GUEST_CALL(init_8013B4E);
    }

    /* restore the caller's r5/r6, as the original's push/pop does */
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_InitNaviStatsByIndex_8013422 ── */
/* battle_InitNaviStatsByIndex_8013422(r0 = navi index):
 * Initialize the stats struct for one BattleNavi: the navi records are 0x64
 * bytes each and start at eBattleNaviStats0, so compute the struct's address
 * and fill it with the default stats.
 * Returns r2 = eBattleNaviStats0 (base of the stats array). */
Next battle_InitNaviStatsByIndex_8013422(void) {
    u32 statsBase = A_eBattleNaviStats0;

    R2 = statsBase;
    R0 = statsBase + R0 * 100; /* &eBattleNaviStats0[index * 0x64] */
    GUEST_CALL(initNaviStats_WithDefaultStatsMaybe_8013438);

    RETURN_TO_CALLER();
}

/* ── initNaviStats_WithDefaultStatsMaybe_8013438 ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(u32 mem, u32 size) {
    R0 = mem;
    R1 = size;
    GUEST_CALL(ZeroFillByWord);
}

/* Initialize a 0x64-byte Navi battle-stats block with default values. */
static void init_navi_stats(u32 stats) {
    zero_fill_by_word(stats, 0x64);

    /* Core battle / alliance flags */
    ST8(stats + 0x05, 1);       /* active */
    ST8(stats + 0x07, 0xFF);    /* sentinel: no alliance override */
    ST8(stats + 0x08, 0);
    ST8(stats + 0x09, 4);       /* element type */
    ST8(stats + 0x0A, 5);       /* attack pattern */
    ST8(stats + 0x0B, 5);       /* defense pattern */
    ST8(stats + 0x0C, 1);
    ST8(stats + 0x0D, 0);
    ST8(stats + 0x0E, 0x99);    /* default attack power */
    ST8(stats + 0x12, 0xFF);    /* unassigned support flag */
    ST8(stats + 0x18, 0);
    ST8(stats + 0x19, 0);

    /* Custom chip slot area */
    ST8(stats + 0x20, 1);       /* slot enabled */
    ST8(stats + 0x21, 3);       /* slot count */
    ST8(stats + 0x26, 0);       /* extra chip count */
    ST8(stats + 0x27, 0x1F);    /* HP cap per chip */
    ST8(stats + 0x28, 0);
    ST8(stats + 0x2C, 0);
    ST8(stats + 0x2D, 0);

    /* Ranged-element slots (0x2E–0x30): 0xFF = none */
    for (u32 off = 0x2E; off <= 0x30; off++)
        ST8(stats + off, 0xFF);

    /* HP (halfword): max = current = remaining = 100 */
    ST16(stats + 0x3E, 0x64);
    ST16(stats + 0x40, 0x64);
    ST16(stats + 0x42, 0x64);

    /* Support-chip IDs (0x56–0x5B): 0xFF = none */
    for (u32 off = 0x56; off <= 0x5B; off++)
        ST8(stats + off, 0xFF);

    /* Re-set slot count after loop (original writes 0x21 last) */
    ST8(stats + 0x21, 3);
}

/* initNaviStats_WithDefaultStatsMaybe_8013438(r0 = Navi stats block address) */
Next initNaviStats_WithDefaultStatsMaybe_8013438(void) {
    init_navi_stats(R0);
    RETURN_TO_CALLER();
}

/* ── initBattleNaviData_8013554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: generated wrapper: GetNaviStatsHword has no typed C interface yet */
static inline u32 call_GetNaviStatsHword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetNaviStatsHword);
    return R0;
}

/* Initialize a Navi/battle-object struct: zero-fill 100 bytes, write default
 * byte fields, query a Navi stat hword into three adjacent slots, then fill
 * two byte ranges with 0xFF sentinel markers.
 * All writes target the block at 'base' (originally r0 held into r4). */
static void init_navi_struct(u32 base) {
    call_ZeroFillByWord(base, 0x64);

    /* Fixed byte fields */
    ST8(base + 0x04, 0x46);   /* navi identity */
    ST8(base + 0x05, 0xFF);
    ST8(base + 0x07, 0xFF);
    ST8(base + 0x08, 0x00);
    ST8(base + 0x09, 0x04);
    ST8(base + 0x0A, 0x05);
    ST8(base + 0x0B, 0x05);
    ST8(base + 0x0C, 0x01);
    ST8(base + 0x0D, 0x00);
    ST8(base + 0x0E, 0x99);
    ST8(base + 0x12, 0xFF);
    ST8(base + 0x18, 0x00);
    ST8(base + 0x19, 0x00);
    ST8(base + 0x26, 0x00);
    ST8(base + 0x27, 0x1F);
    ST8(base + 0x28, 0x00);

    /* One stat query fills three hword slots */
    u32 stat = call_GetNaviStatsHword(1, 0x42);
    ST16(base + 0x40, stat);
    ST16(base + 0x42, stat);
    ST16(base + 0x3E, stat);

    /* Remaining byte fields */
    ST8(base + 0x29, 0x07);
    ST8(base + 0x2C, 0x00);
    ST8(base + 0x2D, 0x00);

    /* Sentinel range 0x2E..0x30 = 0xFF */
    for (u32 off = 0x2E; off <= 0x30; off++)
        ST8(base + off, 0xFF);

    /* Sentinel range 0x56..0x5B = 0xFF */
    for (u32 off = 0x56; off <= 0x5B; off++)
        ST8(base + off, 0xFF);
}

/* initBattleNaviData_8013554(r0 = navi struct base, r10 for stats call) -> preserved r4 */
Next initBattleNaviData_8013554(void) {
    init_navi_struct(R0);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsAddr ── */
/* GetBattleNaviStatsAddr(r0 = navi index):
 * Returns the address of the given navi's entry in the battle navi stats
 * table: eBattleNaviStats0 + index * sizeof(NaviStats). r1 is left holding
 * the table base address, and the flags reflect the final address addition. */
Next GetBattleNaviStatsAddr(void) {
    u32 offset = R0 * oNaviStats_Size;

    R1 = A_eBattleNaviStats0;
    SET_FLAGS_ADD(offset, A_eBattleNaviStats0);
    R0 = offset + A_eBattleNaviStats0;

    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStats2034A60Addr ── */
/* Address of the NaviStats record with the given index in the battle table.
 * Returns eBattleNaviStats2034A60 + index * sizeof(record). */
static u32 battle_navi_stats_addr(u32 index) {
    return A_eBattleNaviStats2034A60 + index * oNaviStats_Size;
}

/* GetBattleNaviStats2034A60Addr(r0 = record index) -> r0 (address of that record) */
Next GetBattleNaviStats2034A60Addr(void) {
    R0 = battle_navi_stats_addr(R0);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsByte ── */
/* SetBattleNaviStatsByte(r0 = alliance flag, r1 = NaviStats field offset,
 *                        r2 = byte value):
 * Writes one byte into the NaviStats record of the requested alliance,
 * e.g. updating a stat after a netbattle. r6/r7 are untouched (the
 * original pushes/pops them around the call). */
Next SetBattleNaviStatsByte(void) {
    u32 offset = R1;
    u32 value = R2;

    /* R0 already holds the alliance flag; returns the NaviStats pointer. */
    GUEST_CALL(GetBattleNaviStatsAddr);

    ST8(R0 + offset, value);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsByte ── */
/* GetBattleNaviStatsByte(r0 = alliance side flag, r1 = NaviStats byte offset):
 * Fetch the NaviStats record for the requested side and return the single
 * byte at the caller-chosen offset. r6 is preserved; r1 comes back unchanged
 * (GetBattleNaviStatsAddr does not touch it). */
Next GetBattleNaviStatsByte(void) {
    u32 offset = R1;

    GUEST_CALL(GetBattleNaviStatsAddr); /* (alliance: bool) -> * NaviStats */

    R0 = LD8(R0 + offset);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsSignedByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetBattleNaviStatsAddr_result;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result call_GetBattleNaviStatsAddr(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result){ R0 };
}

/* Read one signed byte from a NaviStats record.
 * r0 selects which alliance record GetBattleNaviStatsAddr returns,
 * r1 is the byte offset within that record. The value is sign-extended.
 * The original borrows r6 only as scratch and restores it with the pop,
 * so r6 ends the call exactly as it began. */
static s32 get_navi_stats_s8(u32 alliance, u32 offset) {
    u32 stats = call_GetBattleNaviStatsAddr(alliance).r0;
    return LDS8(stats + offset);
}

/* GetBattleNaviStatsSignedByte(r0 = alliance, r1 = offset) -> r0 */
Next GetBattleNaviStatsSignedByte(void) {
    R0 = (u32)get_navi_stats_s8(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsHword ── */
/* GetBattleNaviStatsHword(r0 = alliance, r1 = stat offset, r6 = preserved):
 * fetch a halfword from the current battle navi's NaviStats; r0 = the value.
 * The offset in r1 selects which stat (see NaviStats field layout). */
Next GetBattleNaviStatsHword(void) {
    u32 statOffset = R1;

    /* GetBattleNaviStatsAddr(alliance) -> pointer to the NaviStats struct */
    GUEST_CALL(GetBattleNaviStatsAddr);

    R0 = LD16(R0 + statOffset);
    RETURN_TO_CALLER();
}

/* ── SetNaviStatsByte ── */
/* SetNaviStatsByte(r0 = record index (normalized to 0/1), r1 = field offset,
 * r2 = value, r10 = toolkit):
 * Write r2 into Toolkit->NaviStats[index].field[r1].
 * Leaves r0 = byte offset of the record (index * oNaviStats_Size) and
 * r3 = address of the written byte; c/v from the address addition. */
Next SetNaviStatsByte(void) {
    /* normalize the record index to a clean 0/1 */
    if (R0 != 0)
        R0 = 1;

    /* NaviStats is an array of oNaviStats_Size-byte records */
    R0 = R0 * oNaviStats_Size;
    R3 = LD32(R10 + oToolkit_NaviStatsPtr);

    R3 = R3 + R0;
    SET_FLAGS_ADD(R3, R0);

    ST8(R3 + R1, R2);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsByte ── */
/* GetNaviStatsByte(r0 = record selector (booleanized: any nonzero value
 *                   selects the same record), r1 = field offset within the
 *                   navi stats record, r10 = toolkit):
 * reads one byte from the selected navi stats record; r0 = byte read,
 * r3 = address of that byte. */
Next GetNaviStatsByte(void) {
    u32 record = (R0 != 0) ? 1 : 0;      /* cmp r0, #0 / movne r0, #1 */
    u32 stats = LD32(R10 + oToolkit_NaviStatsPtr) + record * oNaviStats_Size;
    R3 = stats;
    R0 = LD8(stats + R1);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsHword ── */
/* Read a halfword from one of the two Navi stats records.
 * r0 selects the record (0 or anything nonzero -> 1), r1 is the byte offset
 * of the field within oNaviStats, r10 is the toolkit whose NaviStatsPtr
 * points at the base of the records. Returns the halfword at [base + selector*size + r1]. */
static u32 get_navi_stats_hword(u32 record, u32 field_offset, u32 toolkit) {
    if (record != 0)
        record = 1;                       /* any nonzero selector means the second record */

    u32 base = LD32(toolkit + oToolkit_NaviStatsPtr);
    return LD16(base + record * oNaviStats_Size + field_offset);
}

Next GetNaviStatsHword(void) {
    R0 = get_navi_stats_hword(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsByte_AllianceFromBattleObject ── */
/* SetBattleNaviStatsByte_AllianceFromBattleObject(r1 = offset into NaviStats,
 * r2 = byte value, r5 = battle object):
 * Fetches the NaviStats record for the battle object's navi -- choosing
 * between the real one and its ghost copy via the object's alliance flag --
 * and stores one byte at the given offset in that record. */
Next SetBattleNaviStatsByte_AllianceFromBattleObject(void) {
    u32 statsOffset = R1;
    u32 value = R2;

    /* alliance flag (0 = player's own navi, nonzero = linked/ghost side)
     * selects which NaviStats record to edit */
    R0 = LD8(R5 + oBattleObject_Alliance);
    GUEST_CALL(GetBattleNaviStatsAddr); /* r0 = &NaviStats */

    ST8(R0 + statsOffset, value);
    RETURN_TO_CALLER();
}

/* ── SetCurPETNaviStatsByte ── */
/* SetCurPETNaviStatsByte(r0 = stats selector, r1 = field offset, r2 = byte value):
 * Writes one byte into a NaviStats record. r0 is resolved by
 * GetNaviStatsIndexGivenCurPETNavi; the result selects the record
 * (recordOffset = result * oNaviStats_Size is added to the toolkit's
 * NaviStats base pointer), and value is stored at record + fieldOffset.
 * r1 and r2 pass through unchanged; flags reflect the pointer add. */
Next SetCurPETNaviStatsByte(void) {
    u32 fieldOffset = R1; /* byte offset within the NaviStats record */
    u32 value = R2;       /* byte to store */

    /* r0 already holds the caller's selector for the helper. */
    GUEST_CALL(GetNaviStatsIndexGivenCurPETNavi);

    u32 recordOffset = R0 * oNaviStats_Size;
    u32 statsBase = LD32(R10 + oToolkit_NaviStatsPtr);
    u32 record = statsBase + recordOffset;
    SET_FLAGS_ADD(statsBase, recordOffset);

    ST8(record + fieldOffset, value);

    R0 = recordOffset;
    R1 = fieldOffset;
    R2 = value;
    R3 = record;
    RETURN_TO_CALLER();
}

/* ── GetCurPETNaviStatsByte ── */
/* GetCurPETNaviStatsByte(r0 = field offset selector for the PET's current navi):
 * Looks up which navi is currently selected in the PET, indexes the NaviStats
 * array with it, and reads one byte out of that navi's stats struct.
 *   r1 (in/out): byte offset within the NaviStats struct; preserved.
 *   r0 (out): the requested stats byte.
 *   r3 (out): address of the byte that was read.
 *   c, v (out): flags from the address computation (ADDS). */
Next GetCurPETNaviStatsByte(void) {
    u32 fieldOffset = R1;

    /* Ask which navi is active on the PET; returns its index in the stats array. */
    GUEST_CALL(GetNaviStatsIndexGivenCurPETNavi);
    u32 naviIndex = R0;
    R1 = fieldOffset; /* the helper clobbers r1; the original keeps it intact */

    /* Walk to the current navi's entry in the stats array. */
    u32 statsBase = LD32(R10 + oToolkit_NaviStatsPtr);
    u32 entryOffset = naviIndex * oNaviStats_Size;
    R3 = statsBase + entryOffset;
    SET_FLAGS_ADD(statsBase, entryOffset);

    R0 = LD8(R3 + fieldOffset);
    RETURN_TO_CALLER();
}

/* ── SetCurPETNaviStatsHword ── */
/* SetCurPETNaviStatsHword(r0 = navi id, r1 = field offset in oNaviStats, r2 = value,
 * r10 = toolkit):
 * Writes a halfword into the stats struct of the navi currently selected on the
 * PET. The stats array lives at toolkit->NaviStatsPtr; the entry for the current
 * PET navi is picked via GetNaviStatsIndexGivenCurPETNavi.
 * Leaves r0 = offset of that navi's stats entry, r3 = address written to,
 * flags set by the pointer computation (r1, r2 preserved). */
Next SetCurPETNaviStatsHword(void) {
    u32 fieldOffset = R1;
    u32 value = R2;

    /* Which slot in the stats array does the current PET navi occupy?
     * The callee clobbers r1/r2, so the caller saves them around the call. */
    GUEST_CALL(GetNaviStatsIndexGivenCurPETNavi);
    R1 = fieldOffset;
    R2 = value;

    u32 entryOffset = R0 * oNaviStats_Size;

    u32 statsBase = LD32(R10 + oToolkit_NaviStatsPtr);
    u32 entry = statsBase + entryOffset;

    ST16(entry + fieldOffset, value);

    R0 = entryOffset;
    R3 = entry;
    SET_FLAGS_ADD(statsBase, entryOffset);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNaviStatsHword ── */
/* GetCurPETNaviStatsHword(r0 = which_navi, r1 = which_stat) -> r0:
 * Read one u16 stat of the navi currently selected on the PET.
 * Looks up the navi's stats-slot index, then reads the halfword at
 * NaviStatsPtr + index*oNaviStats_Size + which_stat.
 * Also leaves r3 = the address that was read from, and flags from the
 * final address addition (ADDS). */
Next GetCurPETNaviStatsHword(void) {
    u32 which_stat = R1; /* saved across the helper call, as the original does */

    /* r0 = stats index of the navi currently equipped in the PET */
    GUEST_CALL(GetNaviStatsIndexGivenCurPETNavi);
    R1 = which_stat;

    u32 stats_base = LD32(R10 + oToolkit_NaviStatsPtr);
    u32 slot_offset = R0 * oNaviStats_Size;
    u32 stat_addr = stats_base + slot_offset;
    SET_FLAGS_ADD(stats_base, slot_offset);

    R0 = LD16(stat_addr + which_stat);
    R3 = stat_addr;
    RETURN_TO_CALLER();
}

/* ── applyChipAllianceEffect_8013AE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_applyChipAllianceEffect_8013AE4;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_applyChipAllianceEffect_8013AE4 call_GetBattleNaviStatsByte_AllianceFromBattleObject_applyChipAllianceEffect_8013AE4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_applyChipAllianceEffect_8013AE4){ R0, R6 };
}

typedef struct { u32 r6, r7; bool c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result){ R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Collision-data bytes read by the chip-alliance effect. */
#define COLLISION_EFFECT_KIND    0xA4  /* u8: 0 = no effect, 0x18/0x19 = alliance chip */
#define COLLISION_EFFECT_AMOUNT  0xA5  /* u8: amount to add to the alliance */
#define ALLIANCE_MAX             7

/* Adds the collision amount to the battle object's alliance, capped at ALLIANCE_MAX.
 * Only alliance-chip effects (kind 0x18 or 0x19) apply. */
static void apply_chip_alliance_effect(u32 battle_object) {
    u32 collision = LD32(battle_object + oBattleObject_CollisionDataPtr);
    u32 effect_kind = LD8(collision + COLLISION_EFFECT_KIND);

    if (effect_kind == 0)
        return;
    if (effect_kind != 0x18 && effect_kind != 0x19)
        return;

    /* Read the amount before the call, as the original does. */
    u32 amount = LD8(collision + COLLISION_EFFECT_AMOUNT);
    u32 current_alliance =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_applyChipAllianceEffect_8013AE4(effect_kind, battle_object).r0;

    s32 new_alliance = (s32)(amount + current_alliance);
    if (new_alliance > ALLIANCE_MAX)
        new_alliance = ALLIANCE_MAX;

    /* effect_kind is 0x18 or 0x19, always below the original's 0x64 check, so the store is unconditional here. */
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(effect_kind, (u32)new_alliance, battle_object);
}

/* applyChipAllianceEffect_8013AE4(r5 = battle object) */
Next applyChipAllianceEffect_8013AE4(void) {
    apply_chip_alliance_effect(R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiAddCounterFromCollision_8013B20 ── */
/* battle_aiAddCounterFromCollision_8013B20(r5 = battle object):
 * Checks two bytes of the object's collision data. When byte 0xA4 reports the
 * custom-bar/full-custom state (0x18), the AI's byte at oAIData_CounterHitChain is
 * raised by the amount in collision byte 0xA5, saturating at 7.
 * Leaves r3 = collision data pointer; flags come from the last comparison
 * performed (TST on byte 0xA4 when it is zero, otherwise the CMP that decided
 * the exit path). r4 is preserved. */
Next battle_aiAddCounterFromCollision_8013B20(void) {
    u32 collision = LD32(R5 + oBattleObject_CollisionDataPtr);
    u32 ai = LD32(R5 + oBattleObject_AIDataPtr);
    R3 = collision;

    u32 state = LD8(collision + 0xA4);
    SET_FLAGS_NZ(state);
    if (state == 0)
        RETURN_TO_CALLER();

    u32 amount = LD8(collision + 0xA5);
    if (state != 0x18) {
        /* Not the tracked state: just report the amount in r2. */
        SET_FLAGS_CMP(state, 0x18);
        R2 = amount;
        RETURN_TO_CALLER();
    }

    /* Raise the AI counter by the given amount, saturating at 7. */
    u32 counter = amount + LD8(ai + oAIData_CounterHitChain);
    SET_FLAGS_CMP(counter, 7);
    if (counter > 7)
        counter = 7;
    R2 = counter;
    ST8(ai + oAIData_CounterHitChain, counter);
    RETURN_TO_CALLER();
}

/* ── battle_naviAI_tick_8013DA0 ── */
/* register form: calls battle_isPaused outside this file, which has no typed C interface yet */
static bool is_battle_paused(void) {
    GUEST_CALL(battle_isPaused);
    return !ZERO_FLAG();
}

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 get_navi_stat(u32 battle_obj, u32 field) {
    R0 = battle_obj;
    R1 = field;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls battleObject_markUsedAction_80143A6 outside this file, which has no typed C interface yet */
static void ai_action_a(u32 r0_val, u32 r1_val) {
    R0 = r0_val;
    R1 = r1_val;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
}

/* register form: calls ai_clearCounterHitChain outside this file, which has no typed C interface yet */
static void ai_action_b(void) {
    GUEST_CALL(ai_clearCounterHitChain);
}

/* register form: calls GetPositiveSignedRNG outside this file, which has no typed C interface yet */
static u32 get_positive_rng(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return R0;
}

/* register form: SWI 6 computes value % modulus, result left in R1 */
static u32 swi6_mod(u32 value, u32 modulus) {
    R0 = value;
    R1 = modulus;
    swi_call(6);
    return R1;
}

/* register form: calls battle_setPlayerNaviStatsField0E_8015BEC outside this file, which has no typed C interface yet */
static void set_player_navi_field0e(u32 alliance, u32 value) {
    R0 = alliance;
    R1 = value;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
}

/* register form: calls battle_naviAISetFlag2Default outside this file, which has no typed C interface yet */
static void ai_action_c(void) {
    GUEST_CALL(battle_naviAISetFlag2Default);
}

/* register form: calls ai_clearCounterHitChainFlag outside this file, which has no typed C interface yet */
static void ai_action_d(void) {
    GUEST_CALL(ai_clearCounterHitChainFlag);
}

/* AI tick for a battle navi.  Builds a 16-slot probability table from a
 * weight array, picks a new decision state via RNG, and dispatches. */
static void ai_navi_update(u32 battle_obj) {
    if (is_battle_paused())
        return;

    /* Require navis to have three stats present before acting */
    if (!get_navi_stat(battle_obj, 0x24))
        return;
    if (!get_navi_stat(battle_obj, 0x21))
        return;

    u32 stat_2c = get_navi_stat(battle_obj, 0x2C);
    if (stat_2c != 0) {
        /* All stats present and 0x2C non-zero: fire immediate action pair */
        ai_action_a(stat_2c, 0x2C);
        ai_action_b();
        return;
    }

    /* Timer-based decision: increment tick, wait for 60 frames */
    u32 ai_data = LD32(battle_obj + oBattleObject_AIDataPtr);
    u32 timer = (u16)LD16(ai_data + oAIData_ActionRerollFrameCounter) + 1;
    ST16(ai_data + oAIData_ActionRerollFrameCounter, timer);

    if ((s32)timer < (s32)0x3C)
        return;

    /* Timer expired – reset and run action pair before deciding */
    ST16(ai_data + oAIData_ActionRerollFrameCounter, 0);
    ai_action_a(0, 0x2C);
    ai_action_b();

    u32 current_state = LD8(ai_data + oAIData_AIScratchByte);

    /* Build 16-entry mark table:
     *  - weight[i] == current_state && state==0 → mark 1 (stay)
     *  - weight[i] == current_state && state!=0 → mark 0 (stay)
     *  - weight[i] != current_state            → mark = weight (transition) */
    u8 mark[16];
    for (int i = 0; i < 16; i++) {
        u32 weight = LD8(A_byte_8013E44 + i);
        if (weight != current_state) {
            mark[i] = weight;
        } else {
            mark[i] = (current_state == 0) ? 1 : 0;
        }
    }

    /* Random selection via RNG modulo table size */
    u32 rng_val = get_positive_rng();
    u32 index = swi6_mod(rng_val, 16);
    u32 new_state = mark[index];
    ST8(ai_data + oAIData_AIScratchByte, new_state);

    /* Dispatch based on chosen state */
    if (new_state == 2) {
        ai_action_c();
    } else if (new_state == 1) {
        ai_action_d();
    } else {
        /* state 0 or 3+: set player navi field 0E from lookup table */
        u32 field_val = LD8(A_dword_8013E54 + new_state);
        u32 alliance = LD8(battle_obj + oBattleObject_Alliance);
        set_player_navi_field0e(alliance, field_val);
    }
}

/* battle_naviAI_tick_8013DA0(r5 = battle object) – AI tick */
Next battle_naviAI_tick_8013DA0(void) {
    ai_navi_update(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8013E58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_sub_8013E58(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013E58;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013E58 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013E58(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013E58){ R0, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R2, R3, R7 };
}

/* Battle-effect dispatcher (sub_8013E58).
 * Picks a handler from the battle-effect table, based on the NAVI's alliance, and calls it.
 * Input: r5 = battle object. */

/* Index for the handler table. Alliance 9 maps to a random handler in 1..4,
 * alliance 10 to one in 5..8, and any other value is used as the index directly. */
static u32 pick_handler_index(u32 alliance) {
    if (alliance == 9)
        return (call_GetRNG().r0 & 3) + 1;
    if (alliance == 10)
        return (call_GetRNG().r0 & 3) + 5;
    return alliance;
}

/* Calls the handler at table entry `entry`, with r1 = table base as the original sets it.
 * r4 (0 or 4 in the original) is not forwarded here. */
static void call_table_handler(u32 entry, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(entry);
}

static void run_battle_effect_handler(u32 battle_object) {
    u32 effects = call_GetBattleEffects();
    /* Effect bit 8 skips the mode check. Both paths lead to the same call either way. */
    if ((effects & 8) == 0)
        call_GetBattleMode_sub_8013E58();

    u32 alliance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013E58(0x1A, battle_object).r0;
    u32 index = pick_handler_index(alliance);

    /* Table entries are 4-byte code addresses. */
    u32 entry = LD32(A_off_8013E9C + (index << 2));
    call_table_handler(entry, A_off_8013E9C);
}

/* sub_8013E58(r5 = battle object) -> handler's results (no results of its own) */
Next sub_8013E58(void) {
    run_battle_effect_handler(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_45 ── */
/* nullsub_45: does nothing; presumably a stub for a removed feature call. */
Next nullsub_45(void) {
    RETURN_TO_CALLER();
}

/* ── handlePanelDamage_8013F1E ── */
/* Jump table at off_8013F70, indexed by the result of
 * GetBattleNaviStatsByte_AllianceFromBattleObject(r5, 0x16). */
enum {
    DAMAGE_HANDLER_NULL    = 0,  /* nullsub_46  */
    DAMAGE_HANDLER_F82     = 1,  /* object_applyStatusEffect50  */
    DAMAGE_HANDLER_F8C     = 2,  /* battle_setCollisionStatusEffect22  */
    DAMAGE_HANDLER_F96     = 3,  /* battle_incrementNaviStatsCounter  */
};

/* register form: calls object_getFlag2 outside this file, which has no typed C interface yet */
static u32 object_getFlag2_g(u32 obj) {
    R0 = obj;
    GUEST_CALL(object_getFlag2);
    return R0;
}

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file,
 * which has no typed C interface yet */
static u32 get_navi_stats_byte_alliance_g(u32 obj, u32 index) {
    R0 = obj;
    R1 = index;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls object_applyStatusEffect50 outside this file, which has no typed C interface yet */
static void call_sub_8013F82(void)  { GUEST_CALL(object_applyStatusEffect50); }
/* register form: calls battle_setCollisionStatusEffect22 outside this file, which has no typed C interface yet */
static void call_sub_8013F8C(void)  { GUEST_CALL(battle_setCollisionStatusEffect22); }
/* register form: calls battle_incrementNaviStatsCounter outside this file, which has no typed C interface yet */
static void call_sub_8013F96(void)  { GUEST_CALL(battle_incrementNaviStatsCounter); }

/* Run the per-team damage handler selected by the alliance byte of the attacker. */
static void dispatch_damage_handler(u32 handler_index) {
    switch (handler_index) {
        case DAMAGE_HANDLER_NULL: break;
        case DAMAGE_HANDLER_F82:  call_sub_8013F82(); break;
        case DAMAGE_HANDLER_F8C:  call_sub_8013F8C(); break;
        case DAMAGE_HANDLER_F96:  call_sub_8013F96(); break;
        default: break;
    }
}

/* If this navi dealt panel damage this hit, run its per-team damage handler
 * (and stamp the AI "did damage" latch). Called once per successful hit. */
static void handle_panel_damage(u32 obj) {
    /* Bit 0x104 in object_getFlag2 marks "this object can be damaged". */
    if (!(object_getFlag2_g(obj) & 0x104))
        return;

    u32 collision = LD32(obj + oBattleObject_CollisionDataPtr);
    if (LD32(collision + oCollisionData_FlagsFromCollision) == 0)
        return;

    /* Sum the three panel-damage slots (each holds two targets' damage). */
    u32 dmg_base = collision + oCollisionData_PanelDamage1;
    s32 total = (s32)LD32(dmg_base + 0)
              + (s32)LD32(dmg_base + 4)
              + (s32)LD32(dmg_base + 8);
    if (total == 0)
        return;

    u32 ai = LD32(obj + oBattleObject_AIDataPtr);
    u8 prevent_anim = LD8(obj + oBattleObject_PreventAnim);

    /* Update the AI's "we hit something" latch:
     *   normal path  -> reset to 0
     *   anim-locked  -> set to 1, unless it's already 1 (then bail) */
    if (prevent_anim == 0) {
        ST8(ai + oAIData_PanelDamageReactionFlag, 0);
    } else {
        if (LD8(ai + oAIData_PanelDamageReactionFlag) != 0)
            return;
        ST8(ai + oAIData_PanelDamageReactionFlag, 1);
    }

    dispatch_damage_handler(
        get_navi_stats_byte_alliance_g(obj, 0x16));
}

Next handlePanelDamage_8013F1E(void) {
    handle_panel_damage(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_46 ── */
/* nullsub_46: 08013F80 THUMB.
 * Empty stub — the original is just `mov pc, lr`, so it has no effect.
 * Kept because callers still branch here (e.g. an optional hook point). */
Next nullsub_46(void) {
    RETURN_TO_CALLER();
}

/* ── battle_RollNaviStatChance_8013FAE ── */
/* battle_RollNaviStatChance_8013FAE: random success check based on a battle object's navi stat byte
 * (stat id 0x11, via GetBattleNaviStatsByte_AllianceFromBattleObject).
 * Rolls RNG & 7 and returns 1 if the roll is <= (stat - 1), else 0; if the
 * stat is 0 it always fails.
 * Flag outputs: on the stat == 0 exit they come from the flag-setting
 * `mov r4, r0` (NZ only, C/V untouched); otherwise from the final CMP. */
Next battle_RollNaviStatChance_8013FAE(void) {
    R1 = 0x11;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    u32 stat = R0;

    if (stat == 0) {
        /* Fail immediately; R0 already holds the stat (0) from the callee. */
        SET_FLAGS_NZ(stat);
        RETURN_TO_CALLER();
    }

    GUEST_CALL(GetRNG);
    u32 roll = R0 & 7;
    u32 limit = stat - 1;

    SET_FLAGS_CMP(roll, limit);
    R1 = limit;
    R0 = ((s32)roll > (s32)limit) ? 0u : 1u;
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStatDamageTick_8013FF8 ── */
/* battle_applyNaviStatDamageTick_8013FF8 (r5 = battle object): damage tick driven by the object's navi
 * stats. Reads stat byte 0x3D and deals that much damage to the object's HP,
 * but never reduces it below 1 (a stat of 0 means no damage at all).
 * Leaves c/v as the original does: from the callee on the early-out path,
 * from "cmp r1,#1" when returning at 1 HP, and from object_subtractHP
 * otherwise. r4/r6 are preserved; r1/r2 are outputs as in the original. */
Next battle_applyNaviStatDamageTick_8013FF8(void) {
    R1 = 0x3D;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);

    if (R0 != 0) {
        /* Damage cap: stat value - 1, so a weaker object keeps 1 HP. */
        R2 = R0 - 1;
        R1 = LD16(R5 + oBattleObject_HP);

        /* Already at 1 HP: leave it alone. */
        if (R1 == 1) {
            SET_FLAGS_CMP(R1, 1);
            RETURN_TO_CALLER();
        }

        /* If HP exceeds the cap the full stat value hits; otherwise only
         * HP-1 is dealt. R0 already holds the stat value. */
        if ((s32)R1 <= (s32)R2)
            R0 = R1 - 1;

        GUEST_CALL(object_subtractHP);
    }
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsIndexGivenCurPETNavi ── */
/* GetNaviStatsIndexGivenCurPETNavi(r0 = current PET navi ID):
 * Look up which Navi stats slot the currently selected PET navi uses.
 * Megaman maps to index 0, all other navis map to index 1. */
Next GetNaviStatsIndexGivenCurPETNavi(void) {
    R0 = LD8(A_CurPETNaviToNaviStatsIndexTable + R0);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsAddrGivenCurPETNavi ── */
/* GetNaviStatsAddrGivenCurPETNavi(r0 = current PET navi id):
 * returns &Toolkit->naviStatsArray[100 * GetNaviStatsIndexGivenCurPETNavi(navi)],
 * i.e. the NaviStats struct of the navi currently set in the PET. */
Next GetNaviStatsAddrGivenCurPETNavi(void) {
    GUEST_CALL(GetNaviStatsIndexGivenCurPETNavi);
    u32 stats = LD32(R10 + oToolkit_NaviStatsPtr);
    R0 = R0 * 100 + stats;
    RETURN_TO_CALLER();
}

/* ── battle_playerHPRegenTick_8014040 ── */
/* battle_playerHPRegenTick_8014040 (r0 = alliance flag):
 * HP regeneration tick for the battle player on the given alliance side.
 * Skipped when battle effect bit 0x8 is active or the player's navi stat
 * byte 0x36 is not 1. Otherwise the player is healed by ceil(stat 0x3E / 10)
 * HP (BIOS Div for the rounding-up division), the heal effect (kind 6) is
 * spawned from the player's parameter block at +0x34, and SOUND_UNK_8A plays.
 *
 * Register contract: r4/r5 hold entry values on return (the original saves
 * and pops them); r2/r3 end as spawn_t1_0x0_EffectObject leaves them;
 * c/v on return come from the last flag-setting state of each path
 * (PlaySoundEffect, the stat-byte cmp, or the incoming flags respectively). */
Next battle_playerHPRegenTick_8014040(void) {
    u32 savedR4 = R4, savedR5 = R5;

    GUEST_CALL(battle_findPlayer);        /* r0 = alliance flag -> player object */
    u32 player = R0;
    R5 = player;

    GUEST_CALL(GetBattleEffects);
    if (R0 & 8) {                         /* regeneration suppressed this battle */
        R4 = savedR4;
        R5 = savedR5;
        RETURN_TO_CALLER();
    }

    R1 = 0x36;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    if (R0 != 1) {
        SET_FLAGS_CMP(R0, 1);             /* reproduce the original's cmp r0, #1 */
        R4 = savedR4;
        R5 = savedR5;
        RETURN_TO_CALLER();
    }

    /* Heal amount: ceil(navi stat halfword 0x3E / 10). */
    R1 = 0x3E;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    R0 = R0 + 9;
    R1 = 10;
    swi_call(6);                          /* BIOS Div: r0 = (stat+9)/10, r1 = remainder */
    GUEST_CALL(object_addHP);

    /* Spawn the heal effect over the player: it takes the three words of the
     * player's block at +0x34 as parameters plus a pointer just past them
     * (the ldmia writeback), with the effect kind in r4. */
    R1 = LD32(player + 0x34);
    R2 = LD32(player + 0x38);
    R3 = LD32(player + 0x3C);
    R0 = player + 0x40;
    R4 = 6;
    GUEST_CALL(spawn_t1_0x0_EffectObject);

    R0 = SOUND_UNK_8A;
    GUEST_CALL(PlaySoundEffect);

    R4 = savedR4;                         /* pop {r4,r5}: return entry values */
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── getCurNaviStatTier_8014150 ── */
/* getCurNaviStatTier_8014150:
 * Inspect two stat bytes of the currently equipped PET Navi and return a
 * small selector: 2 if stat 0x38 is set, otherwise 1 if stat 0x37 is set,
 * otherwise 0. (r4/r10 are untouched; result in r0.) */
Next getCurNaviStatTier_8014150(void) {
    u32 result = 2;

    GUEST_CALL(GetCurPETNavi);   /* () -> u8: current navi id */
    R1 = 0x38;
    GUEST_CALL(GetCurPETNaviStatsByte); /* (navi, 0x38) -> u8 */

    if (R0 == 0) {
        result = 1;

        GUEST_CALL(GetCurPETNavi);
        R1 = 0x37;
        GUEST_CALL(GetCurPETNaviStatsByte); /* (navi, 0x37) -> u8 */

        if (R0 == 0)
            result = 0;
    }

    R0 = result;
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStatTableEntry_8014178 ── */
/* battle_applyNaviStatTableEntry_8014178: read two stat bytes of the current navi via
 * GetBattleNaviStatsByte(kind, 8), combine them as index = stat1*3 + stat0,
 * look up byte_80141A0[index] (three entries per navi), and hand that byte to
 * battle_setEnemyCountFromNaviStats_801DF8C. r4/r6 are preserved for the caller. */
Next battle_applyNaviStatTableEntry_8014178(void) {
    u32 saved_r4 = R4;

    R0 = 0;                     /* stat 0 of ... */
    R1 = 8;                     /* ... stat kind 8 */
    GUEST_CALL(GetBattleNaviStatsByte);
    u32 stat0 = R0;

    R0 = 1;                     /* stat 1 of the same kind */
    R1 = 8;
    GUEST_CALL(GetBattleNaviStatsByte);

    /* three table entries per value of stat0 */
    u32 index = R0 * 3;
    SET_FLAGS_ADD(index, stat0);
    index += stat0;

    R4 = A_byte_80141A0;        /* table base, as in the original */
    R0 = LD8(A_byte_80141A0 + index);
    GUEST_CALL(battle_setEnemyCountFromNaviStats_801DF8C);

    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── SetBeastOutCounterTo3 ── */
/* SetBeastOutCounterTo3: set the current PET navi's BeastOut counter to 3
 * (re-arms the Beast Out limit, e.g. after a transformation ends). */
Next SetBeastOutCounterTo3(void) {
    GUEST_CALL(GetCurPETNavi); /* -> current navi id in r0 */

    R1 = oNaviStats_BeastOutCounter;
    R2 = 3;
    GUEST_CALL(SetCurPETNaviStatsByte); /* SetCurPETNaviStatsByte(r0, offset, 3) */

    RETURN_TO_CALLER();
}

/* ── battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4 ── */

/* battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4:
 * Decide whether the AI's 0x48 flag needs to be raised. It is skipped when
 * the board uses one of the standard column patterns (default 0x38,
 * disadvantaged 0x30, advantaged 0x3C) or when the battle mode is the
 * Dustman mini game; otherwise the 0x400 bit is passed to
 * SetAIDataUnk0x48Flag. r1/r3 pass through unchanged from the callees. */
Next battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(void) {
    GUEST_CALL(GetBattlePanelColumnPattern);
    u32 pattern = R0;

    if (pattern == 0x38 /* default pattern */
     || pattern == 0x30 /* disadvantaged */
     || pattern == 0x3C /* advantaged */) {
        RETURN_TO_CALLER();
    }

    GUEST_CALL(GetBattleMode);
    if (R0 == BATTLE_MODE_DUSTMAN_MINI_GAME)
        RETURN_TO_CALLER();

    R0 = 0x400;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusTickDamage_80142B0 ── */
/* battle_applyStatusTickDamage_80142B0(r5 = battle object, r10 = ...):
 * If battle effects indicate "confusion"-style damage over time, set the
 * object's pending damage to 10 (fixed damage of 1000 with the usual
 * decimal scaling). */
Next battle_applyStatusTickDamage_80142B0(void) {
    u32 effects = R0;
    GUEST_CALL(GetBattleEffects);

    if (R0 & 8) {
        ST16(R5 + oBattleObject_Damage, 0xA);
    }

    RETURN_TO_CALLER();
}

/* ── battle_applySelfDamageFromBattleEffect_80142C2 ── */
/* battle_applySelfDamageFromBattleEffect_80142C2: called with r5 = battle object. If the current battle effects
 * include the 0x8 flag, write a self-damage of 10 into the object's collision
 * data. Leaves r0 = battle effects (or 10), r1 = 8 (or the collision data
 * pointer), and nz reflecting the last executed instruction. */
Next battle_applySelfDamageFromBattleEffect_80142C2(void) {
    u32 self = R5;

    GUEST_CALL(GetBattleEffects);
    u32 effects = R0;

    R1 = 8;
    if (effects & 8) {
        R0 = 0xA;
        SET_FLAGS_NZ(R0);
        u32 collision = LD32(self + oBattleObject_CollisionDataPtr);
        R1 = collision;
        ST16(collision + oCollisionData_SelfDamage, 0xA);
    } else {
        SET_FLAGS_NZ(effects & 8);
    }

    RETURN_TO_CALLER();
}

/* ── battle_updateAngerTint_80143E4 ── */
/* battle_updateAngerTint_80143E4(r5 = battle object):
 * If the object's AI data records any anger, tint its sprites with color
 * shader 0xF (the "enraged" red flash). Flags pass through to the caller. */
Next battle_updateAngerTint_80143E4(void) {
    u32 aiData = LD32(R5 + oBattleObject_AIDataPtr);
    u32 anger = LD16(aiData + oAIData_Anger);

    /* tst r0, r0 — flags are observable by callers even when returning early */
    SET_FLAGS_NZ(anger);
    if (anger != 0) {
        R0 = 0xF;
        GUEST_CALL(sprite_setColorShader);
    }
    RETURN_TO_CALLER();
}

/* ── battle_runObjectAI_80143FC ── */
/* battle_runObjectAI_80143FC: run one battle object's AI update, unless the battle is frozen.
 *
 * Does nothing while time-stop or the pause menu is active. Otherwise reads the
 * object's flags: if one of the "AI active" bits (0xC00) is set, run the AI
 * handler battle_incrementAIDataUnk4c_8014432; if the object has no AI, clear its AI data field 0x4C.
 *
 * inputs:  r5 (object), r10 (battle context), lr
 * outputs: r1 (whatever the last callee left), v (set only by battle_incrementAIDataUnk4c_8014432)   */
Next battle_runObjectAI_80143FC(void) {
    GUEST_CALL(battle_isTimeStop); /* answers in Z; the original branches on it */
    if (!ZERO_FLAG())
        RETURN_TO_CALLER();

    GUEST_CALL(battle_isPaused); /* answers in Z; the original branches on it */
    if (!ZERO_FLAG())
        RETURN_TO_CALLER();

    GUEST_CALL(object_getFlag);

    R1 = 0xC00;                 /* bits: AI update requested / AI exists */
    if ((R0 & R1) != 0)
        GUEST_CALL(battle_incrementAIDataUnk4c_8014432);
    else
        GUEST_CALL(battle_clearAIDataField4c_8014424);

    RETURN_TO_CALLER();
}

/* ── battle_clearAIDataField4c_8014424 ── */
/* battle_clearAIDataField4c_8014424: clear the AI state field (oAIData_AIScriptCounter) of the battle
 * object's AI data. Returns 0 in r1. */
Next battle_clearAIDataField4c_8014424(void) {
    u32 aiData = LD32(R5 + oBattleObject_AIDataPtr);

    R1 = 0;
    ST32(aiData + oAIData_AIScriptCounter, 0);

    RETURN_TO_CALLER();
}

/* ── ai_clearCounterHitChainFlag ── */
/* Clear the counter-hit chain flag of an AI battle object.
 * Loads the object's AIData pointer (which the original leaves behind in r3),
 * then writes 0xFFFF to its CounterHitChainFlag field.
 *
 * ai_clear_counter_hit_chain_flag(r5 = battle object) -> r3 = AIData pointer */
static u32 ai_clear_counter_hit_chain_flag(u32 battle_object) {
    u32 ai_data = LD32(battle_object + oBattleObject_AIDataPtr);
    ST16(ai_data + oAIData_CounterHitChainFlag, 0xFFFF);
    return ai_data;
}

/* ai_clearCounterHitChainFlag(r5 = battle object) -> r3 = AIData pointer */
Next ai_clearCounterHitChainFlag(void) {
    R3 = ai_clear_counter_hit_chain_flag(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_6 ── */
/* nullsub_6: empty stub; does nothing and returns immediately. */
Next nullsub_6(void) {
    RETURN_TO_CALLER();
}

/* ── battle_tickPoisonHpLoss_8014498 ── */
/* battle_tickPoisonHpLoss_8014498: decrement this battle object's HP by 1, but never let it drop
 * to 0 here. Does nothing once the battle is over, and only acts when the
 * AI data's flag at oAIData_PoisonDamagePerTick is set. Leaves the AI data pointer in r3
 * for the caller (except when returning early on battle-over). */
Next battle_tickPoisonHpLoss_8014498(void) {
    GUEST_CALL(battle_isBattleOver);
    if (R0 == 0) {
        u32 aiData = LD32(R5 + oBattleObject_AIDataPtr);
        R3 = aiData;

        if (LD16(aiData + oAIData_PoisonDamagePerTick) != 0) {
            u32 hp = LD16(R5 + oBattleObject_HP);
            if (hp != 1) {
                ST16(R5 + oBattleObject_HP, hp - 1);
            }
        }
    }
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnOpenProcess_80144C0 ── */
/* battle_beginTurnOpenProcess_80144C0 — begin the turn-open processing for the battle object whose
 * pointer the caller left in r5.
 *
 * battle_beginTurnOpenSetup is a second entry point that shares the whole body below; it
 * enters with r7 = 1 where this entry clears r7 to 0 first.  On the shared
 * tail that flag only decides whether battleObject_initAIData_800FEEC runs, so it is kept in the
 * guest r7 register exactly as the original does. */
Next battle_beginTurnOpenProcess_80144C0(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR7 = R7;

    /* shared-tail flag: this entry takes the full path */
    R7 = 0;
    GUEST_CALL(battle_beginTurnResetObject);

    /* wipe this object's chip hand: 0xC halfwords just past the hand header */
    R0 = LD8(R5 + oBattleObject_Alliance);
    GUEST_CALL(getBattleHandAddr_8010018);
    R0 += 0x26;
    R1 = 0xC;
    GUEST_CALL(ZeroFillByHalfword);

    R0 = 0x20;
    GUEST_CALL(ClearAIDataUnk0x48Flag);

    GUEST_CALL(GetBattleEffects);
    if ((R0 & 8) != 0) {
        R0 = LD8(R5 + oBattleObject_Alliance);
        GUEST_CALL(battle_networkInvert);
        if (R0 == 0) {
            /* rerun the processing against the opposing player object */
            R0 = LD8(R5 + oBattleObject_Alliance) ^ 1;
            R1 = 1;
            GUEST_CALL(battle_findPlayer);
            if (R0 != 0) {
                R5 = R0;
                GUEST_CALL(releaseSlotByValue_801DC36);
                R5 = savedR5;
            }
        }
    }

    GUEST_CALL(battle_IsNoCustomPlusActive_80107C0);
    R0 = R3;
    GUEST_CALL(battle_SetObjectHitModifier_8019F86);
    R0 = 1;
    GUEST_CALL(object_setCollisionRegion);
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);

    /* the battle_beginTurnOpenSetup entry (r7 = 1) skips this call */
    if (R7 == 0)
        GUEST_CALL(battleObject_initAIData_800FEEC);

    GUEST_CALL(sub_8014536);
    GUEST_CALL(battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C);
    GUEST_CALL(battle_applySelfDamageFromBattleEffect_80142C2);

    /* restore the callee-saved registers the original pops back */
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── nullsub_51 ── */
/* nullsub_51: does nothing; likely a stub replacing a removed routine. */
Next nullsub_51(void) {
    RETURN_TO_CALLER();
}

/* ── nullsub_56 ── */
/* nullsub_56: an empty placeholder function (a no-op hook point).
 * It takes no arguments, changes nothing, and simply returns to its caller. */
static void nullsub_56_body(void) {
    /* nothing to do */
}

/* sub_080145C0(nullsub_56) */
Next nullsub_56(void) {
    nullsub_56_body();
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectStatusUnlessPhase1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n; } call_battle_clearObjectStatusFlagsAndTimers_801A264_result;
/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline call_battle_clearObjectStatusFlagsAndTimers_801A264_result call_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
    return (call_battle_clearObjectStatusFlagsAndTimers_801A264_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Skips the per-object status cleanup while the battle is in phase 1;
 * otherwise runs battle_clearObjectStatusFlagsAndTimers on the current object.
 * Returns the outgoing r3: the callee's result, or the incoming r3 untouched
 * when the phase-1 check skips the call (the original leaves r3 alone there). */
static u32 clear_object_status_unless_phase1(u32 object_r5, u32 toolkit, u32 r3) {
    u32 battleState = LD32(toolkit + oToolkit_BattleStatePtr);
    u32 battlePhase = LD8(battleState + oBattleState_BattlePhase);

    if (battlePhase == 1)
        return r3;

    return call_battle_clearObjectStatusFlagsAndTimers_801A264(object_r5).r3;
}

/* battle_clearObjectStatusUnlessPhase1(r5 = battle object, r10 = toolkit, lr = return)
 * -> r3; nz/c/v and r0-r2/lr are clobbered, callers ignore them. */
Next battle_clearObjectStatusUnlessPhase1(void) {
    R3 = clear_object_status_unless_phase1(R5, R10, R3);
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionAndResolveCleared_8014606 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag1_result_sub_8014606;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_8014606 call_object_setFlag1_sub_8014606(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_8014606){ R2 };
}

typedef struct { u32 r3; } call_battle_IsNoCustomPlusActive_80107C0_result;
/* register form: generated wrapper: battle_IsNoCustomPlusActive_80107C0 has no typed C interface yet */
static inline call_battle_IsNoCustomPlusActive_80107C0_result call_battle_IsNoCustomPlusActive_80107C0(void) {
    GUEST_CALL(battle_IsNoCustomPlusActive_80107C0);
    return (call_battle_IsNoCustomPlusActive_80107C0_result){ R3 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionData_result_sub_8014606;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result_sub_8014606 call_object_updateCollisionData_sub_8014606(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result_sub_8014606){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool z, n, c, v; } call_sub_80E1620_result;
/* register form: generated wrapper: battle_spawnAndLinkTypeF_80E1620 has no typed C interface yet */
static inline call_sub_80E1620_result call_sub_80E1620(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnAndLinkTypeF_80E1620);
    return (call_sub_80E1620_result){ R0, R1, R2, R3, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * object_updateCollisionAndResolveCleared_8014606: set collision flag 0x30 on the current object, rebuild its
 * collision geometry, and if the object's status dword (at base+0x40) reads
 * as zero, delegate to the secondary collision handler battle_spawnAndLinkTypeF_80E1620.
 *
 * Inputs:  r4 = (unused on entry but forwarded to battle_spawnAndLinkTypeF_80E1620 on the zero path)
 *          r5 = object reference
 *          r6 = base pointer of the object block
 *          r10, lr = standard context
 * Outputs: r0-r6 from the callees, r7 restored, lr = original return,
 *          nz/c/v from CMP r0,#0 (non-zero path) or battle_spawnAndLinkTypeF_80E1620 (zero path).
 * r4, r5, r6, r7 end in the same state as the original assembly produces
 * (r4/r6 from callees, r5/r7 unchanged from entry).
 */

typedef struct {
    u32 r0, r1, r2, r3, r5, r6;
    u32 nz_val;   /* value whose SET_FLAGS_NZ reproduces N and Z */
    bool c, v;
} sub_8014606_result;

static sub_8014606_result sub_8014606_impl(u32 r4, u32 r5, u32 r6) {
    sub_8014606_result out;

    /* Mark the object with status flag 0x30 */
    call_object_setFlag1_sub_8014606(0x30, r5);

    /* Query whether NoCustom+ is active; result lands in the r3 we pass to the next call */
    u32 r3 = call_battle_IsNoCustomPlusActive_80107C0().r3;

    /* Rebuild collision geometry: r1 = 0x10, r2 = 2 */
    call_object_updateCollisionData_result_sub_8014606 col =
        call_object_updateCollisionData_sub_8014606(0x10, 2, r3, r5);

    /* r7 = 0x40 + r6 (object status pointer), then load the status dword */
    u32 status_addr = 0x40 + col.r6;
    u32 status = LD32(status_addr);

    if (status != 0) {
        /* Status non-zero: return immediately.
         * Flags mirror "cmp r0, #0": N = top bit, Z = 0, C = 1, V = 0 */
        out.r0 = status;
        out.r1 = col.r1;
        out.r2 = col.r2;
        out.r3 = col.r3;
        out.r5 = r5;
        out.r6 = col.r6;
        out.nz_val = status;    /* SET_FLAGS_NZ(status): N=(status>>31), Z=(status==0)=false */
        out.c = true;
        out.v = false;
    } else {
        /* Status zero: delegate to the secondary collision handler */
        call_sub_80E1620_result h =
            call_sub_80E1620(col.r1, col.r2, col.r3, col.r4, r5, status_addr);

        out.r0 = h.r0;
        out.r1 = h.r1;
        out.r2 = h.r2;
        out.r3 = h.r3;
        out.r5 = h.r5;
        out.r6 = h.r6;

        /* Encode h.n and h.z into a value that SET_FLAGS_NZ reproduces:
         *   z=1  → 0          (forces N=0, Z=1; N=1&&Z=1 impossible on ARM)
         *   n=0,z=0 → 1
         *   n=1,z=0 → 0x80000001 */
        if (h.z)
            out.nz_val = 0;
        else if (h.n)
            out.nz_val = 0x80000001u;
        else
            out.nz_val = 1;

        out.c = h.c;
        out.v = h.v;
    }

    /* r4 is a register output (modified by callees). We return it through
     * the implicit R4 already set by the wrapper; the adapter does not need
     * to re-write it because the convention says "the wrapper's call already
     * left it there".  Same for R5 on the non-zero path (unchanged) and R6
     * from updateCollisionData.  We only explicitly write what the typed
     * function itself computes beyond the last wrapper's effect. */
    return out;
}

/* object_updateCollisionAndResolveCleared_8014606(r4, r5, r6, r10, lr) -> {r0..r7, lr, nz, c, v}
 * register form: the four condition flags arise from either "cmp r0,#0"
 * (non-zero status) or the return of battle_spawnAndLinkTypeF_80E1620 (zero status).  No single
 * guest instruction reproduces both cases, so the adapter writes them
 * directly rather than through one SET_FLAGS_* call.  R7 is merely restored
 * from the original value held in the saved-stack slot (push {r7}). */
Next object_updateCollisionAndResolveCleared_8014606(void) {
    u32 saved_r7 = R7;
    sub_8014606_result res = sub_8014606_impl(R4, R5, R6);
    R0 = res.r0; R1 = res.r1; R2 = res.r2; R3 = res.r3;
    R5 = res.r5; R6 = res.r6; R7 = saved_r7;
    SET_FLAGS_NZ(res.nz_val);
    cpu.c = res.c; cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── sub_80147E4 ── */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words(const u32 *src, u32 *dest, u32 size) {
    R0 = (u32)src;
    R1 = (u32)dest;
    R2 = size;
    GUEST_CALL(CopyWords);
}

/* Install the two 0x10-byte descriptor blocks: copy each block into both the
 * live state at A_dword_20367F0 (at offsets 8 and 0x18) and the cached copies
 * at A_unk_203A980 / A_unk_203A990, then zero the state's word counter and
 * mark it active.
 */
static void install_descriptor_blocks(const u32 *src0, const u32 *src1) {
    u32 *state_base = (u32 *)A_dword_20367F0;

    copy_words(src0, state_base + 2,          0x10);
    copy_words(src0, (u32 *)A_unk_203A980,    0x10);
    copy_words(src1, (u32 *)(A_dword_20367F0 + 0x18), 0x10);
    copy_words(src1, (u32 *)A_unk_203A990,    0x10);

    ST32(state_base, 0);
    ST8(A_dword_20367F0 + 4, 1);
}

/* sub_80147E4(r0 = src0 = byte_203F558,
 *             r1 = src1 = byte_203F658) */
Next sub_80147E4(void) {
    install_descriptor_blocks((const u32 *)R0, (const u32 *)R1);
    RETURN_TO_CALLER();
}

/* ── timer_resetAndStart_801482C ── */
/* timer_resetAndStart_801482C:
 * Reset the counter at dword_20367F0 to zero and set the flag byte at
 * byte_20367F4 to 1, marking the tracked state as active/fresh.
 * Returns the struct address in r1. */
Next timer_resetAndStart_801482C(void) {
    u32 state = A_dword_20367F0;

    ST32(state, 0);
    ST8(state + 4, 1);

    R1 = state;
    RETURN_TO_CALLER();
}

/* ── sub_801486C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5; } call_sub_802DCDE_result;
/* register form: generated wrapper: sub_802DCDE has no typed C interface yet */
static inline call_sub_802DCDE_result call_sub_802DCDE(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_802DCDE);
    return (call_sub_802DCDE_result){ R1, R3, R5 };
}

typedef struct { u32 r3, r5, r6; bool z, n; } call_canBattleObjectBeastOut_80159C6_result;
/* register form: generated wrapper: canBattleObjectBeastOut_80159C6 has no typed C interface yet */
static inline call_canBattleObjectBeastOut_80159C6_result call_canBattleObjectBeastOut_80159C6(u32 r0) {
    R0 = r0;
    GUEST_CALL(canBattleObjectBeastOut_80159C6);
    return (call_canBattleObjectBeastOut_80159C6_result){ R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r5; } call_sub_8015994_result;
/* register form: generated wrapper: sub_8015994 has no typed C interface yet */
static inline call_sub_8015994_result call_sub_8015994(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8015994);
    return (call_sub_8015994_result){ R3, R5 };
}

/* Check two BattleObject slots (pointed to by r6 and r7) for a pending
 * transition and step any running action.  Writes 4 to [r5] when either
 * slot carries a type (offset 0 != 0xFF) without a running action
 * (offset 4 == 0xFF); otherwise writes 8.  For slots that are running
 * or fully empty, queries the beast-out gate and, if the gate allows
 * (Z clear from canBattleObjectBeastOut), calls sub_8015994. */

static void inspect_battle_slots(u32 slot_a, u32 slot_b, u32 result_ptr) {
    u32 has_pending = 0;
    call_canBattleObjectBeastOut_80159C6_result beast;

    /* --- first slot --- */
    if (LD8(slot_a + 4) != 0xFF) {
        /* action running: step it, then query beast-out */
        call_sub_802DCDE(LD32(slot_a + 8));
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_a + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_a + 8));
    } else if (LD8(slot_a) != 0xFF) {
        /* type present but no action started: mark pending */
        has_pending = 1;
    } else {
        /* fully empty: only query beast-out */
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_a + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_a + 8));
    }

    /* --- second slot --- */
    if (LD8(slot_b + 4) != 0xFF) {
        call_sub_802DCDE(LD32(slot_b + 8));
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_b + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_b + 8));
    } else if (LD8(slot_b) != 0xFF) {
        has_pending = 1;
    } else {
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_b + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_b + 8));
    }

    ST32(result_ptr, has_pending ? 4u : 8u);
}

/* sub_801486C(r5 = result ptr, r6 = slot A, r7 = slot B; r10, lr in) -> writes [r5] */
Next sub_801486C(void) {
    inspect_battle_slots(R6, R7, R5);
    RETURN_TO_CALLER();
}

/* ── battle_runBeastOutIntro_801498E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r2, r5; } call_SetScreenFade_result_battle_runBeastOutIntro_801498E;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_runBeastOutIntro_801498E call_SetScreenFade_battle_runBeastOutIntro_801498E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_runBeastOutIntro_801498E){ R2, R5 };
}

typedef struct { u32 r0, r1, r3; bool c, v; } call_IsScreenFadeActive_result_battle_runBeastOutIntro_801498E;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_runBeastOutIntro_801498E call_IsScreenFadeActive_battle_runBeastOutIntro_801498E(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_runBeastOutIntro_801498E){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; } call_battle_IsBattleEnding_800A97A_result;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result call_battle_IsBattleEnding_800A97A(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result){ R0, R1, R3 };
}

typedef struct { bool z, n; } call_TestBattleFlag_0x40_result;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result call_TestBattleFlag_0x40(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast-Out battle intro: kicks off a screen fade, then once the fade finishes,
 * dispatches to the appropriate intro step and advances the battle-object state. */

/* Screen-fade kind selected by battle mode. */
#define FADE_KIND_MODE1   0x6C
#define FADE_KIND_DEFAULT 0x40

/* dispatch_801DA48 parameters for each intro variant. */
#define DISPATCH_MODE1      0x40A0
#define DISPATCH_NO_FLAG    0x4090
#define DISPATCH_FLAG_SET   0x24080
#define DISPATCH_ENDING     0x4080

/* Field offsets in the battle-object (r5 pointer). */
#define oBattleObject_state 0   /* u32, advanced to 8 when intro dispatches */
#define oBattleObject_step  3   /* u8,  → 0 idle, 4 fade-in-progress */

/* Run one tick of the beast-out battle-intro state machine. */
static void run_battle_intro(u32 obj) {
    /* First call (step == 0): start the screen fade and mark progress. */
    if (LD8(obj + oBattleObject_step) == 0) {
        u32 fade_kind = (call_GetBattleMode() == 1) ? FADE_KIND_MODE1 : FADE_KIND_DEFAULT;
        call_SetScreenFade_battle_runBeastOutIntro_801498E(fade_kind, 0x10);
        ST8(obj + oBattleObject_step, 4);
    }

    /* If the fade is still running, wait for next tick. */
    if (call_IsScreenFadeActive_battle_runBeastOutIntro_801498E().r0 != 0)
        return;

    /* Fade finished – choose the dispatch parameter based on mode, flag, and ending. */
    u32 ending_flag = call_battle_IsBattleEnding_800A97A().r0;
    u32 param;

    if (call_GetBattleMode() == 1) {
        param = DISPATCH_MODE1;
    } else if (call_TestBattleFlag_0x40().z) {
        param = DISPATCH_NO_FLAG;
    } else {
        param = DISPATCH_FLAG_SET;
    }

    /* Battle ending overrides all other choices. */
    if (ending_flag != 0)
        param = DISPATCH_ENDING;

    call_dispatch_801DA48(param);

    /* Advance the battle-object state machine to phase 8. */
    ST32(obj + oBattleObject_state, 8);
}

/* battle_runBeastOutIntro_801498E(r5 = battle object, r10 preserved)
 * outputs: r2 r3 r4 r5 r8 r9 r10 r11 r12 (set by callees) */
Next battle_runBeastOutIntro_801498E(void) {
    run_battle_intro(R5);
    RETURN_TO_CALLER();
}

/* ── battle_runBeastTransformationAction_8014A38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_battle_runBeastTransformationAction_8014A38;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_battle_runBeastTransformationAction_8014A38 call_battle_ai_getActorInfo_801595E_battle_runBeastTransformationAction_8014A38(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_battle_runBeastTransformationAction_8014A38){ R0, R3 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R6 };
}

typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result call_GetAIDataUnk0x48Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result){ R0, R3 };
}

typedef struct { u32 r1, r2, r3, r5; bool z, n, c, v; } call_battleObject_updateSpriteAnimIfChanged_801BCD0_result;
/* register form: generated wrapper: battleObject_updateSpriteAnimIfChanged_801BCD0 has no typed C interface yet */
static inline call_battleObject_updateSpriteAnimIfChanged_801BCD0_result call_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateSpriteAnimIfChanged_801BCD0);
    return (call_battleObject_updateSpriteAnimIfChanged_801BCD0_result){ R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool z, n; } call_ClearAIDataUnk0x48Flag_result_battle_runBeastTransformationAction_8014A38;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_battle_runBeastTransformationAction_8014A38 call_ClearAIDataUnk0x48Flag_battle_runBeastTransformationAction_8014A38(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_battle_runBeastTransformationAction_8014A38){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battle_runBeastTransformationAction_8014A38 */

/* AI step handlers reached via a jump table have no generated wrappers;
 * call them through their code address with GUEST_CALL_ADDR.
 * register form: jump-table dispatch to per-alliance AI step routines */
static void call_ai_table_handler(u32 target, u32 hit_elem, u32 battle_obj, u32 attack_vars) {
    R0 = hit_elem;
    R5 = battle_obj;
    R7 = attack_vars;
    GUEST_CALL_ADDR(target);
}

/* Dispatch the per-type AI step for a beast-transformation attack, then update the
 * sprite animation unless the AI-data flag bit 0x80000 says to skip it.
 * Out-of-range actor types clear flag 0x80 and return. */
static void beast_transformation_ai_step(u32 battle_obj, u32 attack_vars) {
    u32 alliance = LD8(battle_obj + oBattleObject_Alliance);
    u32 actor_type = call_battle_ai_getActorInfo_801595E_battle_runBeastTransformationAction_8014A38(alliance).r0;

    if ((s32)actor_type < 1 || (s32)actor_type > 0x18) {
        call_ClearAIDataUnk0x48Flag_battle_runBeastTransformationAction_8014A38(0x80, battle_obj);
        return;
    }

    /* Select the handler table based on actor type */
    u32 table_base;
    if (actor_type >= 0x17) {
        table_base = A_off_8014AF0;
    } else if (actor_type >= 0x0D) {
        u32 stat_val = call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, battle_obj).r0; /* asm: r5 stays the battle object (callee reads its Alliance); passing the alliance byte read the wrong navi's stat */
        table_base = ((s32)stat_val > 0x0A) ? A_off_8014B04 : A_off_8014ADC;
    } else if (actor_type >= 0x0B) {
        table_base = A_off_8014AC8;
    } else {
        table_base = A_off_8014AB4;
    }

    /* Index the table by hit element and call the selected handler */
    u32 hit_elem = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 target = LD32(table_base + hit_elem);
    call_ai_table_handler(target, hit_elem, battle_obj, attack_vars);

    /* After the step returns, refresh sprite animation if not suppressed */
    u32 ai_flag = call_GetAIDataUnk0x48Flag(battle_obj).r0;
    if (!(ai_flag & 0x80000))
        call_battleObject_updateSpriteAnimIfChanged_801BCD0(battle_obj);
}

/* r5 = battle object, r7 = AI attack vars -> r5 r8 r9 r10 r11 r12 (via callees) */
Next battle_runBeastTransformationAction_8014A38(void) {
    beast_transformation_ai_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackFireStep_8014D70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_SetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result call_SetAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result){ R1, R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8014D70;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8014D70 call_PlaySoundEffect_sub_8014D70(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8014D70){ R3, R4, R5, R6, R7, R10 };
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

/* register form: generated wrapper: setIndexedTableByte has no typed C interface yet */
static inline void call_setIndexedTableByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setIndexedTableByte);
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result call_battle_ai_getActorInfo_801595E(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result){ R0, R3 };
}

typedef struct { u32 r2; } call_cameraSetShake_result;
/* register form: generated wrapper: cameraSetShake has no typed C interface yet */
static inline call_cameraSetShake_result call_cameraSetShake(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(cameraSetShake);
    return (call_cameraSetShake_result){ R2 };
}

/* battle_aiAttackFireStep_8014D70 -- AI attack-step handler for one battle actor.
 *
 * r7 points at the actor's AI attack variables, r5 at its battle object,
 * r2 is an untouched argument the first sound call needs.
 *
 * While AttackElement is clear, StepTimer counts down once per call; when
 * that decrement underflows, the attack fires: an AI-data flag is set, a
 * charge-up sound plays, an effect object is spawned from the battle
 * object's state, the attacker is lifted by 0xC00000, the alliance's table
 * slot is marked used, the attack cry plays and the camera shakes.  The
 * timer then reloads to 54 and AttackElement is set to 4, and the shared
 * tail decrements the reloaded timer once more.  Whenever a tail decrement
 * underflows, HitElement is set to 8 (the hit lands next).
 *
 * Both decrements compare the zero-extended 32-bit subtraction result (the
 * 16-bit field is loaded into a full register), so a timer value of
 * 0x8000..0xFFFF still counts as non-negative.
 *
 * On exit r5/r10 hold whatever the callees left behind (they are the
 * function's outputs); r4/r6 are preserved exactly as the original's
 * push {r4,r6} / pop {r4,r6} does.
 */

/* Shared tail: one more decrement of the step timer; underflow (negative
 * 32-bit result) arms the hit by writing 8 to HitElement. */
static void countdown_step_timer(u32 ai_vars) {
    u32 dec = LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
    ST16(ai_vars + oAIAttackVars_StepTimer, dec);
    if ((s32)dec < 0)
        ST16(ai_vars + oAIAttackVars_HitElement, 8);
}

/* The attack itself: flag, charge-up sound, effect object spawn, lift,
 * table marking, attack cry and camera shake.  Returns without touching
 * the AI variables when the effect object could not be spawned; the caller
 * reloads the timer and marks the element either way, as the original's
 * shared loc_8014DDE does. */
static void fire_attack_step(u32 battle_obj, u32 sound_r2) {
    call_SetAIDataUnk0x48Flag(0x80000, battle_obj);
    call_PlaySoundEffect_sub_8014D70(0xF7, sound_r2);

    /* Spawn parameters: three consecutive words at +0x34 of the battle
     * object, plus a type word carrying the owner's alliance in bits 8-15. */
    u32 type = 0x2E | ((u32)LD8(battle_obj + oBattleObject_Alliance) << 8);
    call_spawn_t1_0x0_EffectObject_result effect =
        call_spawn_t1_0x0_EffectObject(LD32(battle_obj + 0x34),
                                       LD32(battle_obj + 0x38),
                                       LD32(battle_obj + 0x3C),
                                       type);

    u32 obj = effect.r0;
    if (obj == 0)
        return;                          /* spawn pool exhausted */

    /* Initialise the spawned effect object: 54-frame timer, flag bit 2. */
    ST16(obj + oBattleObject_Timer, 0x36);
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 4);

    /* Lift the attacker by 0xC00000 (one tile up in fixed point). */
    ST32(battle_obj + oBattleObject_Y,
         LD32(battle_obj + oBattleObject_Y) + 0xC00000);

    /* Mark this alliance's slot in the indexed table as used. */
    call_setIndexedTableByte(LD8(battle_obj + oBattleObject_Alliance), 2, 1);

    /* Attack cry: actor identity 0xB uses sound 0x1CC, everyone else 0x1CD. */
    call_battle_ai_getActorInfo_801595E_result actor =
        call_battle_ai_getActorInfo_801595E(
            LD8(battle_obj + oBattleObject_Alliance));
    call_PlaySoundEffect_sub_8014D70(actor.r0 == 0xB ? 0x1CC : 0x1CD, 1);

    /* Impact feedback: strength 2 for 60 frames. */
    call_cameraSetShake(2, 0x3C);
}

static void ai_attack_step(u32 battle_obj, u32 ai_vars, u32 sound_r2) {
    /* register form: the original pushes r4/r6 and pops them on the way out,
     * because PlaySoundEffect and the effect-object spawner clobber both;
     * no wrapper returns them, so they must be saved and restored here. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    if (LD8(ai_vars + oAIAttackVars_AttackElement) != 0) {
        /* Attack already fired: only the tail decrement runs. */
        countdown_step_timer(ai_vars);
    } else {
        u32 dec = LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
        ST16(ai_vars + oAIAttackVars_StepTimer, dec);
        if ((s32)dec < 0) {
            /* Timer ran out: perform the attack, then reload the timer to
             * 54 and mark the attack element as fired (4). */
            fire_attack_step(battle_obj, sound_r2);
            ST16(ai_vars + oAIAttackVars_StepTimer, 0x36);
            ST8(ai_vars + oAIAttackVars_AttackElement, 4);
            countdown_step_timer(ai_vars);
        }
        /* else: still counting down, nothing else happens this call. */
    }

    R4 = saved_r4; /* register form: original pop {r4,r6}, see note above */
    R6 = saved_r6;
}

/* battle_aiAttackFireStep_8014D70(r2 = sound-call argument, r5 = battle object, r7 = AI attack
 * vars, r10 = passed through to cameraSetShake) -> r5, r10 (left in place
 * by the callees; the adapter writes nothing). */
Next battle_aiAttackFireStep_8014D70(void) {
    ai_attack_step(R5, R7, R2);
    RETURN_TO_CALLER();
}

/* ── object_aiAttackVarsExitState_8014F04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){ R3 };
}

typedef struct { u32 r2; } call_battle_clearFlags_result;
/* register form: generated wrapper: battle_clearFlags has no typed C interface yet */
static inline call_battle_clearFlags_result call_battle_clearFlags(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearFlags);
    return (call_battle_clearFlags_result){ R2 };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result){ R3 };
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

/* Exit the AI's attack state for one object.
 *   r5  = AI data pointer (passed through to the flag-clearing helpers)
 *   r6  = battle object
 *   r7  = AI attack vars block
 *   r10 = battle context (battle_clearFlags reads it from r10 itself)
 *
 * A freshly started attack (element 0) first gets its countdown set up:
 * a step timer of 20 and attack element 4. Each call then ticks the timer
 * down; while it is still non-negative nothing else happens. Once it goes
 * negative (it was 0 and wrapped), the AI's queued flag bits are cleared
 * and the object is handed back to its normal state machine.
 */
static void ai_attack_vars_exit_state(u32 ai_data, u32 object, u32 attack_vars) {
    /* First entry with no element assigned: initialize the attack countdown. */
    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST16(attack_vars + oAIAttackVars_StepTimer, 0x14);
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
    }

    /* Tick the step timer; the 32-bit decrement wraps to a negative value
     * when the 16-bit timer was zero, which is what ends the attack. */
    u32 timer = (u32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, timer);
    if ((s32)timer >= 0)
        return;

    /* Timer expired: clear this AI's pending flag bits and exit the attack. */
    call_ClearAIDataUnk0x48Flag(0x80, ai_data);
    call_battle_clearFlags(0x20);
    call_ClearAIDataUnk0x48Flag(0x80000, ai_data);
    call_ClearAIData_Unk_44_Flag(0x80008600, ai_data);
    call_object_exitAttackState(ai_data, object, attack_vars);
}

Next object_aiAttackVarsExitState_8014F04(void) {
    ai_attack_vars_exit_state(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_8015940 ── */
/* sub_8015940: reset the byte_203CED0 record — the marker byte and the
 * dword_203CED4 flag are both set to 0xFF — then ask battle_preUpdateAndGetPlayerObject_80103EC for a
 * value and store it at byte_203CED8. The c/v flags seen by the caller
 * are whatever battle_preUpdateAndGetPlayerObject_80103EC left behind; r4-r6 and r10 pass through. */
Next sub_8015940(void) {
    u32 record = A_byte_203CED0;

    ST8(record, 0xFF);
    ST8(record + 4, 0xFF);      /* dword_203CED4 - byte_203CED0 */

    /* The original keeps the record pointer in r5 across the call. */
    u32 saved_r5 = R5;
    R5 = record;
    GUEST_CALL(battle_preUpdateAndGetPlayerObject_80103EC);
    R5 = saved_r5;

    ST32(record + 8, R0);       /* byte_203CED8 - byte_203CED0 */
    RETURN_TO_CALLER();
}

/* ── storeRequestBytes_8015952 ── */
/* Record three bytes of request state at byte_203CED0 (offsets 0, 1 and 3; the
 * byte at offset 2 is left untouched). */
static void store_request_bytes(u32 value0, u32 value1, u32 value2) {
    ST8(A_byte_203CED0, value0);
    ST8(A_byte_203CED0 + 1, value1);
    ST8(A_byte_203CED0 + 3, value2);
}

/* storeRequestBytes_8015952(r0, r1, r2 = bytes to store) -> nothing */
Next storeRequestBytes_8015952(void) {
    store_request_bytes(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_clearAIFlag4000_801596E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_SetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: SetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_SetAIData_Unk_44_Flag_result call_SetAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIData_Unk_44_Flag);
    return (call_SetAIData_Unk_44_Flag_result){ R1, R3 };
}

/* If the AI object pointer in r0 is non-null, clear flag bit 0x4000 in its
 * data by calling SetAIData_Unk_44_Flag(0x4000, object); otherwise do nothing.
 *
 * The original saves r5, uses it to hold the object pointer for the call,
 * then pops it back, so callers see their own r5 unchanged afterwards.
 * The generated wrapper sets guest r5 to the object argument for the call
 * and the callee preserves it, so the adapter must restore r5 to its entry
 * value to match the original's pop. r3 is only ever whatever the callee
 * leaves behind, which the wrapper's call already puts in place. */
static u32 clear_ai_flag(u32 object, u32 saved_r5) {
    if (object != 0)
        call_SetAIData_Unk_44_Flag(0x4000, object);
    return saved_r5;
}

/* battle_clearAIFlag4000_801596E(r0 = AI object pointer) -> r3, r5 preserved */
Next battle_clearAIFlag4000_801596E(void) {
    u32 object = R0;
    u32 saved_r5 = R5;
    R5 = clear_ai_flag(object, saved_r5);
    RETURN_TO_CALLER();
}

/* ── battle_isObjectInSpecialAiState_80159A2 ── */
/* battle_isObjectInSpecialAiState_80159A2(r0 = object pointer):
 * "Is this object in a special AI state?" check. Returns 1 in r0 when the
 * object pointer is non-NULL and either bit 0x100 of the flag word at
 * AI+0x48 or bit 0x40 of the flag word at AI+0x44 is set; otherwise 0.
 *
 * The AI-data helpers are called with the object pointer in r5 and r7 = 1;
 * r5/r7 are saved and restored around them. The tail "mov r0, r7" is the
 * flag-setting MOVS/ADDS-immediate-zero form, so the function returns with
 * c = 0 and v = 0 on every path (n/z come from the result). */
Next battle_isObjectInSpecialAiState_80159A2(void) {
    u32 savedR5 = R5;
    u32 savedR7 = R7;
    u32 object = R0;
    u32 result = 0;

    if (object != 0) { /* beq tests the flags of "MOVS r5, r0" */
        result = 1;

        R5 = object; /* the helpers take the object pointer in r5 ... */
        R7 = 1;      /* ...and expect r7 = 1 */

        GUEST_CALL(GetAIDataUnk0x48Flag); /* r0 = flag word at AI+0x48 */
        R1 = 0x100;
        if ((R0 & 0x100) == 0) {
            GUEST_CALL(GetAIData_Unk_44_Flag); /* r0 = flag word at AI+0x44 */
            R1 = 0x40;
            if ((R0 & 0x40) == 0)
                result = 0;
        }

        R5 = savedR5;
        R7 = savedR7;
    }

    /* tail of the original: MOVS/ADDS r0, r7, #0 — n/z from the result,
     * carry always clear (adding 0), overflow clear */
    R0 = result;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_TickAIDataTimer0f_8015A16 ── */
/* battle_TickAIDataTimer0f_8015A16(r0 = battle object):
 * Counts down the one-byte timer at oAIData_BeastOutLockoutTimer of the object's AI data.
 * The timer is left alone when it is disabled (0xFF), already at zero, or when
 * the object's navi stats byte 0x29 is non-zero (i.e. the feature is off).
 *
 * Exits with r1 = AI data pointer and r2 = new timer value on the countdown
 * path (r1 = 0x29 from the stats query on the early bail-outs), and with
 * r5 restored to its incoming value -- the original pushes/pops r5 around
 * the body, only using it as scratch for the object pointer and the call. */
Next battle_TickAIDataTimer0f_8015A16(void) {
    u32 battleObject = R0;
    u32 savedR5 = R5;

    if (battleObject == 0)
        RETURN_TO_CALLER();

    R5 = battleObject; /* object pointer, as the callee expects to see it */
    R1 = 0x29;         /* navi stats byte to query */
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    R5 = savedR5;      /* pop {r5}: callers get their r5 back on all paths */

    if (R0 != 0)       /* stats byte set: timer not in use */
        RETURN_TO_CALLER();

    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    u32 timer = LD8(aiData + oAIData_BeastOutLockoutTimer);
    R1 = aiData;

    if (timer != 0xFF && timer != 0) {
        timer--;
        ST8(aiData + oAIData_BeastOutLockoutTimer, timer);
    }
    R2 = timer;

    RETURN_TO_CALLER();
}

/* ── sub_8015A38 ── */
/* Navi stat-byte indices (Get/SetBattleNaviStatsByte_AllianceFromBattleObject). */
enum {
    NAVI_STAT_0x17 = 0x17, /* navi state: 0x0B and 0x0C pause the countdown */
    NAVI_STAT_0x21 = 0x21, /* the countdown timer itself */
    NAVI_STAT_0x29 = 0x29, /* gate flag: must be clear for the countdown to run */
    NAVI_STAT_0x2C = 0x2C, /* status kind: must be 0x0B..0x18 for it to run */
};

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which
 * has no typed C interface yet. It takes the battle object in r5 (the original parks it there
 * with "mov r5, r0" and never reloads it), r1 is the stat index, and r0 carries no argument of
 * its own -- the original simply leaves the previous call's result there, so we pass that
 * leftover through. r7 is 0 at every call in the original ("mov r7, #0" up top). */
static u32 get_navi_stat_byte(u32 battleObject, u32 r0_prev, u32 statIndex) {
    u32 savedR5 = R5, savedR7 = R7;
    R0 = r0_prev;
    R1 = statIndex;
    R5 = battleObject; /* the object lives in r5 for this callee */
    R7 = 0;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    R5 = savedR5;
    R7 = savedR7;
    return R0;
}

/* register form: calls SetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which
 * has no typed C interface yet; same r5-object convention as the getter, new value in r2, and
 * the getter's last result still sitting in r0. */
static void set_navi_stat_byte(u32 battleObject, u32 r0_prev, u32 statIndex, u32 value) {
    u32 savedR5 = R5, savedR7 = R7;
    R0 = r0_prev;
    R1 = statIndex;
    R2 = value;
    R5 = battleObject;
    R7 = 0;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    R5 = savedR5;
    R7 = savedR7;
}

/* Tick the navi's stat-0x21 countdown down by one, but only while it may run: the gate flag
 * (stat 0x29) is clear, the navi state (stat 0x17) is neither 0x0B nor 0x0C, and the status
 * kind (stat 0x2C) is in 0x0B..0x18.  A NULL battle object, or an already-empty timer, does
 * nothing.  Always answers 0 (the original returns its zeroed r7). */
static u32 tick_navi_stat_0x21_countdown(u32 battleObject) {
    if (battleObject == 0)
        return 0;

    /* The original never reloads r0 between the stat calls, so each call sees the previous
     * call's result there; thread it along to keep every call bit-identical. */
    u32 r0_prev = battleObject; /* r0 still holds the object for the first read */

    r0_prev = get_navi_stat_byte(battleObject, r0_prev, NAVI_STAT_0x29);
    if (r0_prev != 0)
        return 0; /* gate flag set: countdown paused */

    u32 state = get_navi_stat_byte(battleObject, r0_prev, NAVI_STAT_0x17);
    if (state == 0x0B || state == 0x0C)
        return 0; /* these navi states pause the countdown */

    u32 kind = get_navi_stat_byte(battleObject, state, NAVI_STAT_0x2C);
    if ((s32)kind < 0x0B || (s32)kind > 0x18)
        return 0; /* only this status-kind range ticks */

    u32 timer = get_navi_stat_byte(battleObject, kind, NAVI_STAT_0x21);
    if (timer != 0)
        set_navi_stat_byte(battleObject, timer, NAVI_STAT_0x21, timer - 1);

    return 0;
}

/* sub_8015A38(r0 = battle object) -> r0 = 0.
 * r2 keeps whatever the last stat call left behind; r5/r6/r7 are preserved. */
Next sub_8015A38(void) {
    R0 = tick_navi_stat_0x21_countdown(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectTextId_8015B22 ── */
/* battle_setObjectTextId_8015B22(r0 = name id, r5 = battle object):
 * Store the object's NameID. Name id 0 maps to the default 0x1A0;
 * anything else is stored offset by 0x1AB (i.e. r0 - 1 + 0xAD + 0xFF). */
Next battle_setObjectTextId_8015B22(void) {
    u16 nameId;

    if (R0 == 0)
        nameId = 0x1A0;
    else
        nameId = (u16)(R0 + 0x1AB);

    ST16(R5 + oBattleObject_NameID, nameId);
    RETURN_TO_CALLER();
}

/* ── callPossiblyGetBattleEmotion_8015B54 ── */
/* callPossiblyGetBattleEmotion_8015B54: thin wrapper around
 * possiblyGetBattleEmotion_8015B64. All arguments and results pass straight
 * through in the registers (r0 = alliance flag in, r0..r3 = emotion /
 * transformation / mood / Beast-Out counter out); it exists only so callers
 * can tail-call the lookup without managing LR themselves. */
Next callPossiblyGetBattleEmotion_8015B54(void) {
    GUEST_CALL(possiblyGetBattleEmotion_8015B64);
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerEmotionPriorityThunk_8015B5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_sub_8015BA8_result;
/* register form: generated wrapper: battle_getPlayerEmotionPriority has no typed C interface yet */
static inline call_sub_8015BA8_result call_sub_8015BA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerEmotionPriority);
    return (call_sub_8015BA8_result){ R0, R1, R2, R3, R4, R5, R6 };
}

/* battle_getPlayerEmotionPriorityThunk_8015B5C is nothing but a tail call: it forwards r0 (r10 is untouched)
 * to battle_getPlayerEmotionPriority and lets its results stand as its own. The wrapper call
 * already leaves r4-r6 holding the callee's outputs, so only r0-r3 need
 * to be written here. */

/* Forwarding body: run battle_getPlayerEmotionPriority with the incoming argument. */
static call_sub_8015BA8_result sub_8015B5C_forward(u32 arg)
{
    return call_sub_8015BA8(arg);
}

/* battle_getPlayerEmotionPriorityThunk_8015B5C(r0 = argument, r10 = context) -> r0-r6 from battle_getPlayerEmotionPriority */
Next battle_getPlayerEmotionPriorityThunk_8015B5C(void)
{
    call_sub_8015BA8_result res = sub_8015B5C_forward(R0);

    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── possiblyGetBattleEmotion_8015B64 ── */
/* register form: calls GetBattleNaviStatsAddr outside this file, which has no typed C interface yet */
static u32 get_battle_navi_stats_addr(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return R0;
}

/* register form: calls battle_findPlayer outside this file, which has no typed C interface yet */
static u32 battle_find_player(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(battle_findPlayer);
    return R0;
}

/* Everything the caller consumes: the chosen emotion plus the NaviStats fields
 * it reads alongside it. The carry-out pair lets the adapter reproduce the
 * original's C flag without branching (see read_battle_emotion). */
struct BattleEmotion {
    u32 emotion;         /* r0: 0..5 picked from AI state and mood */
    u32 transformation;  /* r1: NaviStats.Transformation */
    u32 mood;            /* r2: NaviStats.Mood */
    u32 beastOutCounter; /* r3: NaviStats.BeastOutCounter */
    u32 carryOne;        /* SET_FLAGS_CMP(carryOne, carryZero) -> the original's C */
    u32 carryZero;
};

/* Decide the player's battle emotion: Beast Out / anger / chip-related AI
 * flags override the mood-based default, and mood 0 always reports "normal".
 *
 * The C flag out mirrors which of the original's comparisons was the last one
 * executed. The only unconditional flag setter is the "adds r5, r0, #0" behind
 * "mov r5, player", which clears C; the TSTs leave C alone; each CMP sets it
 * to "no borrow". So C ends up 1 exactly when a CMP ran and the final
 * CMP mood,#0xFF didn't see mood below 0xFF. */
static struct BattleEmotion read_battle_emotion(u32 alliance) {
    u32 stats = get_battle_navi_stats_addr(alliance);
    u32 player = battle_find_player(alliance);
    u32 ai = LD32(player + oBattleObject_AIDataPtr);

    u32 transformation = LD8(stats + oNaviStats_Transformation);
    u32 mood = LD8(stats + oNaviStats_Mood);

    u32 emotion;
    u32 carry;
    u32 unk36 = LD16(ai + oAIData_PoisonDamagePerTick);
    if (unk36 != 0) {
        /* Branch taken right after the first TST: no CMP ever ran, so C is
         * still the 0 left by "adds r5, r0, #0". */
        emotion = 5;
        carry = 0;
    } else if (mood == 0) {
        emotion = 5;
        carry = 1;          /* last CMP: mood, #0 */
    } else if (LD16(ai + oAIData_Anger) != 0) {
        emotion = 3;
        carry = 1;          /* last CMP: mood, #0 (mood != 0); TST leaves C */
    } else if (LD16(ai + oAIData_CounterHitChainFlag) != 0) {
        emotion = 1;
        carry = 1;
    } else if (mood == 0xFF) {
        emotion = 2;
        carry = 1;          /* last CMP: mood, #0xFF — equal, no borrow */
    } else {
        emotion = 0;
        carry = 0;          /* last CMP: mood, #0xFF — mood < 0xFF borrows */
    }

    struct BattleEmotion res;
    res.emotion = emotion;
    res.transformation = transformation;
    res.mood = mood;
    res.beastOutCounter = LD8(stats + oNaviStats_BeastOutCounter);
    res.carryOne = carry;
    res.carryZero = 1 - carry;   /* CMP x, 1-x yields C = x and V = 0 */
    return res;
}

/* possiblyGetBattleEmotion_8015B64(r0 = alliance) ->
 *   c: set unless the decision fell through to "emotion 0" or bailed out on
 *      AIData.Unk_36 before any CMP, v: always clear,
 *   r0 = emotion, r1 = transformation, r2 = mood, r3 = beast out counter
 *   (r4-r6 preserved) */
Next possiblyGetBattleEmotion_8015B64(void) {
    struct BattleEmotion res = read_battle_emotion(R0);
    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beastOutCounter;
    SET_FLAGS_CMP(res.carryOne, res.carryZero);
    RETURN_TO_CALLER();
}

/* ── battle_setPlayerNaviStatsField0E_8015BEC ── */
/* battle_setPlayerNaviStatsField0E_8015BEC(r0 = alliance flag, r1 = byte value):
 * Applies a one-byte update (offset 0x0E) to the NaviStats record of the
 * given side's player, but only if the player object exists and passes two
 * state checks (battle_aiAIDataUnk32IsZero_801445C / battle_checkAIDataUnk36IsNonZero_8014490, both taking the object in r5).
 * On every exit the flags are those left by the last executed call:
 * the early "no player" exit re-derives them from `cmp r0, #0`.
 * r0 = result of the last call (0 / check result / NaviStats pointer),
 * r1/r2 = as left by that call, r4-r6 preserved. */
Next battle_setPlayerNaviStatsField0E_8015BEC(void) {
    /* The original pushes r4-r6 and reuses them as scratch, restoring the
     * caller's values on every exit path. */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;

    R6 = R0; /* alliance flag, kept in r6 while calling helpers */
    R4 = R1; /* byte to store, kept in r4 */

    R0 = R6;
    GUEST_CALL(battle_findPlayer); /* -> player BattleObject, or NULL */
    if (R0 == 0) {
        SET_FLAGS_CMP(R0, 0); /* early exit: flags from `cmp r0, #0` */
        R4 = savedR4; R5 = savedR5; R6 = savedR6;
        RETURN_TO_CALLER();
    }
    R5 = R0; /* player object */

    GUEST_CALL(battle_aiAIDataUnk32IsZero_801445C); /* state check #1 (object in r5); NZ set */
    if (R0 != 0) {
        R4 = savedR4; R5 = savedR5; R6 = savedR6;
        RETURN_TO_CALLER();
    }

    GUEST_CALL(battle_checkAIDataUnk36IsNonZero_8014490); /* state check #2 (object in r5); NZ set */
    if (R0 != 0) {
        R4 = savedR4; R5 = savedR5; R6 = savedR6;
        RETURN_TO_CALLER();
    }

    R0 = R6;
    GUEST_CALL(GetBattleNaviStatsAddr); /* -> NaviStats of this alliance */
    ST8(R0 + 0xE, R4); /* strb r4, [r0,#0xe] */

    R4 = savedR4; R5 = savedR5; R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── navi_DecreaseMood_8015C12 ── */
/* navi_DecreaseMood_8015C12(r0 = alliance flag, r1 = amount): fetch the active Navi's stats
 * and reduce its mood by `amount`, never letting it drop below 1. If the mood
 * is already 0, nothing is written. Callers read the flags left by the final
 * CMP with 1 (mood - amount compared against 1), so an underflow to the clamp
 * value still reports "less than 1". */
Next navi_DecreaseMood_8015C12(void) {
    u32 delta = R1;

    GUEST_CALL(GetBattleNaviStatsAddr); /* alliance flag in R0 -> R0 = NaviStats * */
    u32 stats = R0;

    u32 mood = LD8(stats + oNaviStats_Mood);
    SET_FLAGS_NZ(mood); /* TST r1, r1 */
    if (mood != 0) {
        u32 reduced = mood - delta;
        u32 stored = reduced;
        if ((s32)reduced < 1) /* BGE: signed comparison */
            stored = 1;
        ST8(stats + oNaviStats_Mood, stored);
        SET_FLAGS_CMP(reduced, 1);
    }
    RETURN_TO_CALLER();
}

/* ── sub_8015C2C ── */
/* sub_8015C2C: return 0x80 (128). */
Next sub_8015C2C(void) {
    R0 = 0x80;
    RETURN_TO_CALLER();
}

/* ── ZeroAllNaviStatsMood ── */
/* ZeroAllNaviStatsMood: clear the Mood byte of every navi stats entry.
 * Calls SetNaviStatsByte(i, oNaviStats_Mood, 0) for i = 0..6.
 * r4 is preserved (pushed/popped by the original); the final flags come from
 * the loop's last comparison (cmp r4, #7 with r4 = 7), and r0-r3 hold whatever
 * the last SetNaviStatsByte call left in them. */
Next ZeroAllNaviStatsMood(void) {
    u32 navi;

    for (navi = 0; (s32)navi < 7; navi++) {
        R0 = navi;
        R1 = oNaviStats_Mood;
        R2 = 0;
        GUEST_CALL(SetNaviStatsByte);
    }

    SET_FLAGS_CMP(navi, 7);
    RETURN_TO_CALLER();
}

/* ── GetRandomRelativePanelFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call__GetRandomRelativePanelFiltered_result;
/* register form: generated wrapper: _GetRandomRelativePanelFiltered has no typed C interface yet */
static inline call__GetRandomRelativePanelFiltered_result call__GetRandomRelativePanelFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(_GetRandomRelativePanelFiltered);
    return (call__GetRandomRelativePanelFiltered_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* GetRandomRelativePanelFiltered (0x08015E46)
 *
 * Thin front end for _GetRandomRelativePanelFiltered.  The caller passes a
 * panel index in r4; this looks the matching panel-offset list up in
 * PanelOffsetListsPointerTable and calls the implementation with that list
 * pointer in r4 instead.  r4 and r7 are saved and restored around the call,
 * so the caller's copies survive; everything else the implementation leaves
 * behind (r0-r3, r5, the flags) passes straight through to our caller. */

/* Typed body: replace the panel index in r4 with its offset-list pointer and
 * run the implementation.  The generated wrapper leaves the implementation's
 * outputs (r0-r3, r5, nz/c/v) in the guest state, so nothing needs to be
 * carried back out of here. */
static void get_random_relative_panel_filtered_body(u32 a, u32 b, u32 c, u32 d,
                                                    u32 panel_index, u32 f)
{
    u32 offset_list = LD32(A_PanelOffsetListsPointerTable + (panel_index << 2));
    call__GetRandomRelativePanelFiltered(a, b, c, d, offset_list, f);
}

Next GetRandomRelativePanelFiltered(void) {
    u32 caller_r4 = R4;
    get_random_relative_panel_filtered_body(R0, R1, R2, R3, R4, R6);
    R4 = caller_r4;    /* the original pops r4 back off the stack on the way out */
    RETURN_TO_CALLER();
}

/* ── battle_object_runPhaseHandler_8016396 ── */
/* battle_object_runPhaseHandler_8016396 — phase dispatcher for the battle object in R5.
 *
 * Reads the object's current phase byte and tail-calls the matching
 * handler from the table at off_80163A8:
 *   phase 0 -> battleObject_joinAlly_80163B4   phase 4 -> battle_object_tickHitFlashAlpha_801641A   phase 8 -> battle_objectIntroEntryAndActedSetup_8016460
 *
 * The phase value doubles as the byte offset into the table (Thumb loads
 * cannot scale the index register), which is why the stored phase values
 * step by 4 instead of 1.
 *
 * Register note: the original loads the branch target into R1 and leaves
 * it there across the call, so each handler is entered with R1 holding
 * its own Thumb entry address (table word, e.g. battle_objectIntroEntryAndActedSetup_8016460+1) — and the
 * handlers preserve R1. That value must therefore still be set up before
 * the call, exactly as the table load in the original does. The phase
 * byte reaches the handler in R0; all other registers pass through
 * untouched. Any phase outside the table would send the original through
 * a garbage branch target, so it can never occur in practice.
 */
Next battle_object_runPhaseHandler_8016396(void) {
    R0 = LD8(R5 + oBattleObject_CurPhase);

    /* Load the selected handler's address, as the original's
     * "ldr r1, [r1, r0]" does — the callee sees this value in R1. */
    R1 = LD32(A_off_80163A8 + R0);

    switch (R0) {
    case 0: GUEST_CALL(battleObject_joinAlly_80163B4); break;
    case 4: GUEST_CALL(battle_object_tickHitFlashAlpha_801641A); break;
    case 8: GUEST_CALL(battle_objectIntroEntryAndActedSetup_8016460); break;
    }

    RETURN_TO_CALLER();
}

/* ── battleObject_joinAlly_80163B4 ── */
/* register form: calls list_tryAddUniqueEntry_800AA1A outside this file, which has no typed C interface yet */
static void list_tryAddUniqueEntry(u32 arg) {
    R0 = arg;
    GUEST_CALL(list_tryAddUniqueEntry_800AA1A);
}

/* register form: calls battle_getStateUnk5c_800139A outside this file, which has no typed C interface yet */
static u32 battle_getStateUnk5c(void) {
    GUEST_CALL(battle_getStateUnk5c_800139A);
    return R0;
}

/* register form: calls battleObject_isCurrentTurnBattleObject_800AA06 outside this file, which has no typed C interface yet */
static u32 sub_800AA06_query(u32 arg) {
    R0 = arg;
    GUEST_CALL(battleObject_isCurrentTurnBattleObject_800AA06);
    return R0;
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls sprite_setAlpha_8002c7a outside this file, which has no typed C interface yet.
 * Sprite alpha sets R1; the original returns immediately after, leaving whatever the callee put in R1. */
static u32 sprite_setAlpha_capture(u32 arg) {
    R0 = arg;
    GUEST_CALL(sprite_setAlpha_8002c7a);
    return R1;
}

/* On the "join same alliance" path the ORR sets r0 = oldFlags | 2, with r1 preloaded to 2.
 * The original's pop path leaves r0 = 8 (the value just written) and r1 = 2. */
static u8 join_same_alliance(u32 obj) {
    u8 flags = LD8(obj) | (u8)2;
    ST8(obj, flags);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 8);
    return 8;
}

/* Common fall-through path: clear bit 1 of oObjectHeader_Flags. The original sets r1 = 2
 * before the BIC, so the function exits with r1 = 2 regardless of r0. */
static u8 clear_flag_bit1(u32 obj) {
    u8 flags = LD8(obj);
    u8 cleared = flags & (u8)~2;
    ST8(obj, cleared);
    return cleared;
}

typedef struct { u32 r0; u32 r1; } R0R1;

/* Phase-initialization step for a battle object.
 *
 * - phaseInitialized == 0 (first entry):
 *     - if the object's alliance differs from the opposing side (`oBattleState_PlayerSide`),
 *       try to add a unique entry to the battle list, store 4 into phaseInitialized,
 *       and fall through to the common BIC path;
 *     - else set bit 1 of oObjectHeader_Flags, write 8 to
 *       oBattleObject_CurPhaseAndPhaseInitialized, and return.
 * - phaseInitialized != 0 (ongoing handling):
 *     - if battle-state bit 0 is set and battleObject_isCurrentTurnBattleObject_800AA06(0) is nonzero, play the join
 *       sound effect (0x94), set Timer = 2, Timer2 = 0x10, sprite alpha = 0,
 *       set CurPhase = 4, and return (r1 left as sprite_setAlpha left it).
 *     - otherwise fall through to the common BIC path.
 *
 * On the fall-through paths, r1 is 2 (set by `mov r1, #2` before the BIC). On the
 * same-alliance path, r1 is also 2 (set by `mov r1, #2` before the ORR). The
 * final returns mirror those immediate-r1 setups. */
static R0R1 sub_80163B4_typed(u32 obj, u32 toolkit) {
    u8 phaseInit = LD8(obj + oBattleObject_PhaseInitialized);
    R0R1 out;

    if (phaseInit == 0) {
        u32 battleState = LD32(toolkit + oToolkit_BattleStatePtr);
        u8 allianceObj      = LD8(obj + oBattleObject_Alliance);
        u8 opposingAlliance = LD8(battleState + oBattleState_PlayerSide);

        if (allianceObj == opposingAlliance) {
            out.r0 = join_same_alliance(obj);
            out.r1 = 2;
            return out;
        }
        list_tryAddUniqueEntry(0);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        /* fall through to common BIC path */
    } else {
        if ((battle_getStateUnk5c() & 1u) != 0 && sub_800AA06_query(0) != 0) {
            play_sound(0x94);
            ST16(obj + oBattleObject_Timer, 2);
            ST16(obj + oBattleObject_Timer2, 0x10);
            out.r1 = sprite_setAlpha_capture(0);
            ST8(obj + oBattleObject_CurPhase, 4);
            out.r0 = 4;
            return out;
        }
        /* fall through to common BIC path */
    }

    /* Common fall-through: clear bit 1 of oObjectHeader_Flags; r1 was set to 2
     * immediately before the BIC, so the function exits with r1 = 2. */
    out.r0 = clear_flag_bit1(obj);
    out.r1 = 2;
    return out;
}

Next battleObject_joinAlly_80163B4(void) {
    R0R1 result = sub_80163B4_typed(R5, R10);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_object_tickHitFlashAlpha_801641A ── */
/* register form: calls sprite_setMosaicSize outside this file, which has no typed C interface yet */
static void sprite_setMosaicSize_guest(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setMosaicSize);
}

/* register form: calls sprite_setAlpha_8002c7a outside this file, which has no typed C interface yet */
static void sprite_setAlpha_8002c7a_guest(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_setAlpha_8002c7a);
}

/* register form: calls sprite_disableAlpha outside this file, which has no typed C interface yet */
static void sprite_disableAlpha_guest(void) {
    GUEST_CALL(sprite_disableAlpha);
}

/* register form: calls sprite_clearMosaic outside this file, which has no typed C interface yet */
static void sprite_clearMosaic_guest(void) {
    GUEST_CALL(sprite_clearMosaic);
}

/* register form: calls battleObject_removeFromNextList_800AA40 outside this file, which has no typed C interface yet.
 * Original captures this callee's final C/V (they survive to the end of
 * battle_object_tickHitFlashAlpha_801641A because MOV/STRH don't touch flags), so forward them. */
static u32 sub_800AA40_guest(u32 r0, bool *out_c, bool *out_v) {
    R0 = r0;
    GUEST_CALL(battleObject_removeFromNextList_800AA40);
    *out_c = CARRY_FLAG();
    *out_v = OVERFLOW_FLAG();
    return R1;
}

struct sub_801641A_out {
    u32 r0;
    u32 r1;
    bool c;
    bool v;
};

/* Per-tick update for a battle object. Decrements the frame timer; when
 * it elapses, plays the hit-flash (mosaic + alpha) for `timer2` frames
 * with the in-flash flag set, then on expiry clears the flash effects,
 * runs battleObject_removeFromNextList_800AA40(0), and advances the phase word to 8. */
static struct sub_801641A_out sub_801641A_impl(u32 r5, u32 in_r1) {
    struct sub_801641A_out res;
    res.r1 = in_r1;

    u16 timer    = LD16(r5 + oBattleObject_Timer);
    u16 old_time = timer;
    timer -= 1;
    ST16(r5 + oBattleObject_Timer, timer);

    if (timer != 0) {
        /* SUBS r0, #1: r0 = old_time - 1 = timer.
         * C = NOT borrow = (old_time >= 1 unsigned).
         * V = 0 (old_time came from a u16, can't hit INT_MIN). */
        res.r0 = timer;
        res.c  = (old_time >= 1);
        res.v  = false;
        return res;
    }

    /* Frame timer elapsed: reload it and tick the flash duration. */
    ST16(r5 + oBattleObject_Timer, 2);
    u16 timer2 = LD16(r5 + oBattleObject_Timer2);
    timer2 -= 1;
    ST16(r5 + oBattleObject_Timer2, timer2);

    if (timer2 == 0) {
        /* Flash done: clear visual effects, run battleObject_removeFromNextList_800AA40(0), then
         * store 8 into the phase word. Final flags = battleObject_removeFromNextList_800AA40's. */
        sprite_disableAlpha_guest();
        sprite_clearMosaic_guest();
        res.r1 = sub_800AA40_guest(0, &res.c, &res.v);
        ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, 8);
        res.r0 = 8;
        return res;
    }

    /* Mid-flash frame: mosaic = timer2, alpha = 0x10 - timer2.
     *   sub r0, #0x10 ; neg r0, r0  =>  r0 = -(timer2 - 0x10).
     * Final ORR r0, r1 sets NZ from result and clears C, V. */
    sprite_setMosaicSize_guest(timer2, timer2);
    u32 alpha = (u32)(-(s32)((s32)timer2 - 0x10));
    sprite_setAlpha_8002c7a_guest(alpha);
    u8 flags = LD8(r5 + oObjectHeader_Flags) | 0x2;
    ST8(r5 + oObjectHeader_Flags, flags);
    res.r0 = flags;
    res.r1 = 2;
    res.c  = false;
    res.v  = false;
    return res;
}

Next battle_object_tickHitFlashAlpha_801641A(void) {
    struct sub_801641A_out res = sub_801641A_impl(R5, R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_NZ(R0);
    /* Original's tail differs per path: SUBS (C depends on old_time) for
     * the early return, ORR (C=V=0) mid-flash, or the callee's tail on
     * phase advance. SET_FLAGS_NZ fixes N/Z from R0; C/V are forwarded
     * from the typed function because no single SET_FLAGS_* macro can
     * reproduce all three paths' final flags. */
    cpu.c = res.c;
    cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── battle_objectIntroEntryAndActedSetup_8016460 ── */
/* battle_objectIntroEntryAndActedSetup_8016460 — turn-start setup for one battle object (r5 = object, r10 = toolkit).
 *
 * If bit 1 of the battle intro state is clear, there is nothing to do yet.
 * Otherwise the object is marked as having acted (CurAction = 1, phase
 * counter cleared). Unless this object's alliance already matches the side
 * recorded in the battle state (or the battle mode is 6), an entry effect
 * is run first via sub_801DC7C; objects whose NameID lies in 0x49..0x4E
 * get different effect arguments. */
Next battle_objectIntroEntryAndActedSetup_8016460(void) {
    u32 self = R5;         /* battle object */
    u32 toolkit = R10;     /* toolkit */

    GUEST_CALL(battle_getStateUnk5c_800139A);
    u32 state = R0;

    /* lsr r0, r0, #2 — carry out of the shift is bit 1 of the state;
     * when it is clear the intro sequence is not running yet. */
    cpu.c = (state >> 1) & 1;
    SET_FLAGS_NZ(state >> 2);
    if (!cpu.c) {
        R0 = state >> 2;
        RETURN_TO_CALLER();
    }

    GUEST_CALL(GetBattleMode);
    SET_FLAGS_CMP(R0, 6);                          /* cmp r0, #6 */

    u32 playEntryEffect;
    if (R0 == 6) {
        playEntryEffect = 1;
    } else {
        /* Skip the effect when the object fights on the side the current
         * battle state expects (eor result zero means "alliances equal"). */
        R1 = LD8(LD32(toolkit + oToolkit_BattleStatePtr) + oBattleState_PlayerSide);
        R0 = LD8(self + oBattleObject_Alliance);
        SET_FLAGS_NZ(R0 ^ R1);                     /* eor r0, r1 */
        playEntryEffect = (R0 != 0);
    }

    if (playEntryEffect) {
        u32 nameID = LD16(self + oBattleObject_NameID);
        R0 = 0;
        R1 = 0;
        if (nameID >= 0x49 && nameID <= 0x4E) {
            R0 = -0x20;                            /* neg r0, #0x20 */
            R1 = 3;
        }
        GUEST_CALL(sub_801DC7C);
    }

    /* Mark the object as acting and reset its phase/phase-initialized field. */
    ST8(self + 9, 1);                              /* oBattleObject_CurAction */
    R0 = 0;
    SET_FLAGS_NZ(R0);                              /* mov r0, #0 */
    ST16(self + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    RETURN_TO_CALLER();
}

/* ── battle_ResetObjectActionState_80165B8 ── */
/* The disassembly names this field offset oBattleObject_CurAction; the game.h
 * headers only provide neighbouring fields, so define it here (offset 9). */

/* battle_ResetObjectActionState_80165B8(r5 = battle object):
 * Reset the object's action state: set its current action to 8 and clear the
 * current phase (and its "phase initialized" flag) to 0.
 * Returns r0 = 0 with the NZ flags reflecting that zero. */
Next battle_ResetObjectActionState_80165B8(void) {
    ST8(R5 + oBattleObject_CurAction, 8);
    R0 = 0;
    ST16(R5 + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateDispatchPhase_80165C2 ── */
/* battle_objectUpdateDispatchPhase_80165C2: per-frame update for one battle object (object pointer in R5).
 *
 * - If the object's flag bit 0x40000000 is set, run battle_defeatPhaseDispatch for it instead.
 * - Otherwise, if the battle is currently paused, do nothing this frame.
 * - Otherwise tail-call the object's current phase handler, looked up in the
 *   table off_80165F0 by oBattleObject_CurPhase:
 *       phase 0 -> battle_teardownObject_80165F8
 *       phase 1 -> battle_fadeOutAndDespawnSelfActor_801664E
 *   The handler's results (R0, R1 and the flags) are passed straight through
 *   to our caller; the original achieves this by returning into a `pop {pc}`
 *   right after the handler returns. */
Next battle_objectUpdateDispatchPhase_80165C2(void) {
    GUEST_CALL(object_getFlag);            /* R0 = object flags */

    if (R0 & 0x40000000) {                 /* special-flagged object */
        GUEST_CALL(battle_defeatPhaseDispatch);
        RETURN_TO_CALLER();
    }

    GUEST_CALL(battle_isPaused);           /* R0 != 0 while battle is paused */
    if (R0 != 0)
        RETURN_TO_CALLER();

    u32 phase = LD8(R5 + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80165F0 + phase);  /* fetch handler from the table */

    R0 = phase;                            /* the original passes these to the */
    R1 = handler;                          /* handler in r0/r1 */
    if (phase == 0)
        GUEST_CALL(battle_teardownObject_80165F8);
    else                                   /* phase 1: the only other entry */
        GUEST_CALL(battle_fadeOutAndDespawnSelfActor_801664E);

    RETURN_TO_CALLER();
}

/* ── battle_teardownObject_80165F8 ── */
/* register form: calls object_clearCollisionRegion outside this file, which has no typed C interface yet */
static void clear_collision_region(void) {
    GUEST_CALL(object_clearCollisionRegion);
}

/* register form: calls battle_ClearObjectCollisionResult_801A5E2 outside this file, which has no typed C interface yet */
static void clear_object_collision_result(void) {
    GUEST_CALL(battle_ClearObjectCollisionResult_801A5E2);
}

/* register form: calls battle_resetCollisionState_80101C4 outside this file, which has no typed C interface yet */
static void reset_collision_state(void) {
    GUEST_CALL(battle_resetCollisionState_80101C4);
}

/* register form: calls releaseSlotByValue_801DC36 outside this file, which has no typed C interface yet */
static void release_slot_by_value(void) {
    GUEST_CALL(releaseSlotByValue_801DC36);
}

/* register form: calls battle_clearAIDataAndBarrier_801A7F4 outside this file, which has no typed C interface yet */
static void clear_ai_data_and_barrier(void) {
    GUEST_CALL(battle_clearAIDataAndBarrier_801A7F4);
}

/* register form: calls GetVerActorTyAndAIIdx_80182B4 outside this file, which has no typed C interface yet */
static const u8 *get_ver_actor_ty_and_ai_idx(u16 enemy_idx) {
    R0 = enemy_idx;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (const u8 *)(u32)R0;
}

/* register form: calls battleObject_incrementCollisionRegion_802D644 outside this file, which has no typed C interface yet */
static void dispatch_actor_init_low(u8 ai_index) {
    R0 = ai_index;
    GUEST_CALL(battleObject_incrementCollisionRegion_802D644);
}

/* register form: calls battle_clearObjectIndexedByte outside this file, which has no typed C interface yet */
static void dispatch_actor_init_high(u8 ai_index) {
    R0 = ai_index;
    GUEST_CALL(battle_clearObjectIndexedByte);
}

/* register form: calls relatedToIsBattleOver_800A11C outside this file, which has no typed C interface yet */
static void maybe_signal_battle_over(void) {
    GUEST_CALL(relatedToIsBattleOver_800A11C);
}

/* register form: calls battle_dispatchDestroyEvents_802EF5C outside this file, which has no typed C interface yet */
static void post_teardown_hook(void) {
    GUEST_CALL(battle_dispatchDestroyEvents_802EF5C);
}

/* Tear down one battle object (r5 = object ptr): clear collision region, drop slot,
 * blank chip/related-object state, clear AI and barrier, dispatch a version-specific
 * actor init based on the enemy's (version, actor_type, ai_index) record, optionally
 * signal the battle is over (when param2 < 1), then run a post-teardown hook and
 * set curPhaseAndPhaseInitialized = 4. Returns 4. */
static u32 teardown_battle_object(u32 obj_ptr) {
    clear_collision_region();
    clear_object_collision_result();
    reset_collision_state();
    release_slot_by_value();

    ST8(obj_ptr + oBattleObject_ChipsHeld, 0);
    ST16(obj_ptr + oBattleObject_Chip, (u16)(0 - 1));
    ST32(obj_ptr + oBattleObject_RelatedObject1Ptr, 0);

    clear_ai_data_and_barrier();

    u16 name_id = LD16(obj_ptr + oBattleObject_NameID);
    const u8 *rec = get_ver_actor_ty_and_ai_idx(name_id);

    u8 version = LD8(rec + 0);
    u8 actor_type = LD8(rec + 1);

    if (actor_type == 0) {
        u8 ai_index = LD8(rec + 2);
        if (version < 4) {
            dispatch_actor_init_low(ai_index);
        } else {
            dispatch_actor_init_high(ai_index);
        }
    }

    if (LD8(obj_ptr + oBattleObject_Param2) < 1) {
        maybe_signal_battle_over();
    }

    post_teardown_hook();
    ST16(obj_ptr + oBattleObject_CurPhaseAndPhaseInitialized, 4);
    return 4;
}

Next battle_teardownObject_80165F8(void) {
    R0 = teardown_battle_object(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepMoveToFuturePanel_8016730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_stepMoveToFuturePanel_8016730 call_object_removePanelReserve_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_stepMoveToFuturePanel_8016730){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ R0, R2, R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r3; } call_battle_getDirFromDelta_result;
/* register form: generated wrapper: battle_getDirFromDelta has no typed C interface yet */
static inline call_battle_getDirFromDelta_result call_battle_getDirFromDelta(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_getDirFromDelta);
    return (call_battle_getDirFromDelta_result){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; bool v; } call_battle_objectResolveContactOffset_800E468_result;
/* register form: generated wrapper: battle_objectResolveContactOffset_800E468 has no typed C interface yet */
static inline call_battle_objectResolveContactOffset_800E468_result call_battle_objectResolveContactOffset_800E468(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_objectResolveContactOffset_800E468);
    return (call_battle_objectResolveContactOffset_800E468_result){ R0, R1, R2, R3, R4, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6, r7; bool z, n, v; } call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: battle_objectCheckPanelByAlliance_800E5AC has no typed C interface yet */
static inline call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730 call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_objectCheckPanelByAlliance_800E5AC);
    return (call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730){ R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_reservePanel_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_battleObject_stepMoveToFuturePanel_8016730 call_object_reservePanel_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_battleObject_stepMoveToFuturePanel_8016730){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1; } call_object_setCollisionPanelsToCurrent_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_setCollisionPanelsToCurrent has no typed C interface yet */
static inline call_object_setCollisionPanelsToCurrent_result_battleObject_stepMoveToFuturePanel_8016730 call_object_setCollisionPanelsToCurrent_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCollisionPanelsToCurrent);
    return (call_object_setCollisionPanelsToCurrent_result_battleObject_stepMoveToFuturePanel_8016730){ R1 };
}

typedef struct { u32 r3, r5, r6; bool z, n, c, v; } call_object_setPanelsFromCoordinates_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_stepMoveToFuturePanel_8016730 call_object_setPanelsFromCoordinates_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_stepMoveToFuturePanel_8016730){ R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sub-pixel movement per panel step (X = 0xA0000, Y = 0x60000). */
#define SUBPIXEL_X_PER_PANEL  0xA0000u
#define SUBPIXEL_Y_PER_PANEL  0x60000u

#define DELTA_X_OFFSET  0x1C
#define DELTA_Y_OFFSET  0x1D

#define PANEL_TYPE_HOLE     7
#define PANEL_TYPE_MIN      9
#define PANEL_TYPE_MAX      0xC
#define FLAG_SHIFT_MASK     0x24
#define MOVE_STEP_TIMER     4
#define CONTACT_FREEZE      5
#define MOVE_COMPLETE_FLAG  (1u << 12)

/* Advance the object one sub-pixel frame and refresh panel/collision state. */
static void stepSubpixel(u32 obj) {
    s32 dx = LDS8(obj + DELTA_X_OFFSET);
    s32 dy = LDS8(obj + DELTA_Y_OFFSET);
    ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_X) + (s32)(SUBPIXEL_X_PER_PANEL * (u32)dx));
    ST32(obj + oBattleObject_Y, LD32(obj + oBattleObject_Y) + (s32)(SUBPIXEL_Y_PER_PANEL * (u32)dy));
    call_object_setPanelsFromCoordinates_battleObject_stepMoveToFuturePanel_8016730(obj);
    call_object_setCollisionPanelsToCurrent_battleObject_stepMoveToFuturePanel_8016730(obj);
}

/* Finalize the move: compute direction, reset AI/contact, clear the move-complete flag. */
static void finishMove(u32 obj) {
    s32 dx = LDS8(obj + DELTA_X_OFFSET);
    s32 dy = LDS8(obj + DELTA_Y_OFFSET);
    u8 alliance = LD8(obj + oBattleObject_Alliance);
    u32 dir = call_battle_getDirFromDelta((u32)dx, (u32)dy, (u32)alliance).r0;

    ST8(LD32(obj + oBattleObject_CollisionDataPtr) + oCollisionData_Direction, dir);
    ST8(obj + oBattleObject_AIType, 0);
    call_object_clearFlag_battleObject_stepMoveToFuturePanel_8016730(MOVE_COMPLETE_FLAG, obj);
    ST8(obj + oBattleObject_ContactState, 0);
    call_object_setCollisionPanelsToCurrent_battleObject_stepMoveToFuturePanel_8016730(obj);
}

/* Decrement the shift counter and try to reserve the next panel.
 * Returns 1 if a panel was reserved (caller should return early),
 * 0 if the shift budget ran out or the panel was invalid (caller should finalize). */
static int attemptShiftPanel(u32 *obj) {
    u32 counter = LD8(*obj + oBattleObject_PanelShiftCounter) - 1;
    ST8(*obj + oBattleObject_PanelShiftCounter, counter);
    if ((s32)counter <= 0)
        return 0;

    s32 dx = LDS8(*obj + DELTA_X_OFFSET);
    s32 dy = LDS8(*obj + DELTA_Y_OFFSET);
    u32 nextX = (u32)((s32)LD8(*obj + oBattleObject_FuturePanelX) + dx);
    u32 nextY = (u32)((s32)LD8(*obj + oBattleObject_FuturePanelY) + dy);

    call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730 chk =
        call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_stepMoveToFuturePanel_8016730(nextX, nextY, *obj);
    if (chk.z)
        return 0;

    *obj = chk.r5;
    ST8(*obj + oBattleObject_MoveToFuturePanelStepTimer, MOVE_STEP_TIMER);
    /* The original keeps nextX/nextY in r6/r7 across the check (mov r6, r0; mov r7, r1) and the callee
     * restores them; chk.r6/r7 would be the caller's stale R6/R7, since the C never sets them. */
    ST8(*obj + oBattleObject_FuturePanelX, nextX);
    ST8(*obj + oBattleObject_FuturePanelY, nextY);
    call_object_reservePanel_battleObject_stepMoveToFuturePanel_8016730(nextX, nextY, *obj);
    return 1;
}

/* One frame of the staged move-to-future-panel sequence.
 * obj (r5) is the battle object; all effects are memory/register side-effects. */
static void stepMoveToFuturePanel(u32 obj) {
    /* Tick the step timer down by 1. */
    u32 timer = LD8(obj + oBattleObject_MoveToFuturePanelStepTimer) - 1;
    ST8(obj + oBattleObject_MoveToFuturePanelStepTimer, timer);

    /* Still walking: advance sub-pixels and refresh. */
    if ((s32)timer > 0) {
        stepSubpixel(obj);
        return;
    }

    /* Timer expired – arrived at the future panel. Remove old reserve, snap position. */
    call_object_removePanelReserve_battleObject_stepMoveToFuturePanel_8016730(
        LD8(obj + oBattleObject_FuturePanelX),
        LD8(obj + oBattleObject_FuturePanelY),
        obj);
    ST16(obj + oBattleObject_PanelXY, LD16(obj + oBattleObject_FuturePanelXY));
    call_object_setCoordinatesFromPanels_battleObject_stepMoveToFuturePanel_8016730(obj);

    /* Read panel type at the future panel. */
    u32 panelPtr = call_object_getPanelDataOffset(
        LD8(obj + oBattleObject_FuturePanelX),
        LD8(obj + oBattleObject_FuturePanelY)).r0;
    u32 ptype = LD8(panelPtr + oPanelData_Type);

    /* Determine whether to shift, contact, or finalize.
     * The assembly's fall-through structure:
     *   type == 7 → check element → (≠2: inc counter, goto shift) or (==2: goto loc_8016768)
     *   loc_8016768: type < 9 → shift;  type > 0xC → shift;  9 ≤ type ≤ 0xC → flag/contact check */

    int goShift = 0;
    int goContact = 0;

    if (ptype == PANEL_TYPE_HOLE) {
        u32 colPtr = LD32(obj + oBattleObject_CollisionDataPtr);
        if (LD8(colPtr + oCollisionData_PrimaryElement) != 2) {
            /* Non-liquid hole: grant one extra shift and go to shift. */
            ST8(obj + oBattleObject_PanelShiftCounter,
                LD8(obj + oBattleObject_PanelShiftCounter) + 1);
            goShift = 1;
        }
        /* element == 2 falls through to loc_8016768; type 7 < 9 → shift (no extra increment). */
    }

    if (!goShift) {
        /* loc_8016768 logic: check type range. */
        if ((s32)ptype < PANEL_TYPE_MIN || (s32)ptype > PANEL_TYPE_MAX) {
            goShift = 1;
        } else {
            /* 9 ≤ type ≤ 0xC: check the "no-shift" object flags. */
            u32 flags = call_object_getFlag_battleObject_stepMoveToFuturePanel_8016730(obj);
            if (flags & FLAG_SHIFT_MASK) {
                goShift = 1;
            } else {
                goContact = 1;
            }
        }
    }

    if (goShift) {
        if (attemptShiftPanel(&obj))
            return;
        finishMove(obj);
        return;
    }

    /* goContact: panel type 9–0xC with no shift flags – handle contact. */
    u8 contactState = LD8(obj + oBattleObject_ContactState);

    if (contactState == 3) {
        /* Already in contact: freeze AI, then finalize. */
        ST16(LD32(obj + oBattleObject_AIDataPtr) + oAIData_CollisionFreezeTimer,
             CONTACT_FREEZE);
        finishMove(obj);
        return;
    }

    /* First contact: record direction, set state, resolve offset. */
    s32 cdx = LDS8(obj + DELTA_X_OFFSET);
    s32 cdy = LDS8(obj + DELTA_Y_OFFSET);
    u8 alliance = LD8(obj + oBattleObject_Alliance);
    u32 dir = call_battle_getDirFromDelta((u32)cdx, (u32)cdy, (u32)alliance).r0;

    ST8(LD32(obj + oBattleObject_CollisionDataPtr) + oCollisionData_Direction, dir);
    ST8(obj + oBattleObject_ContactState, 3);

    call_battle_objectResolveContactOffset_800E468_result off =
        call_battle_objectResolveContactOffset_800E468((u32)alliance, obj);
    obj = off.r5;
    ST8(obj + oBattleObject_ContactPanelOffsetX, off.r0);
    ST8(obj + oBattleObject_ContactOffsetY, off.r1);

    if (off.r2 != 0) {
        /* Resolve produced a non-zero offset: grant shift budget and try next panel. */
        ST8(obj + oBattleObject_PanelShiftCounter,
            LD8(obj + oBattleObject_PanelShiftCounter) + 1);
        if (attemptShiftPanel(&obj))
            return;
        /* Shift failed (counter exhausted or panel invalid): finalize. */
        finishMove(obj);
    } else {
        finishMove(obj);
    }
}

/* battleObject_stepMoveToFuturePanel_8016730 – thin adapter. */
Next battleObject_stepMoveToFuturePanel_8016730(void) {
    stepMoveToFuturePanel(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateColorShader_8016860 ── */
/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 get_battle_navi_stats_byte(u32 field) {
    R1 = field;    /* r0 is handed to the callee untouched, exactly as the original does */
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 object_get_flag(void) {
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 get_battle_mode_sub_8016860(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls battle_getStateUnk40_800A704 outside this file, which has no typed C interface yet */
static u32 battle_get_state_unk40(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

/* register form: calls sprite_setColorShader outside this file, which has no typed C interface yet */
static void sprite_set_color_shader(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setColorShader);
}

/* Per-frame battle object update: pulse the object's sprite color shader.
 * The shader value is a byte from a 32-entry triangular ramp table
 * (0, 2, ..., 0x1E, ..., 0) indexed by battle state unk40 & 0x1F, shifted
 * left 5 bits -- or used unshifted in battle mode 1.  The pulse is skipped
 * for alliances 0x17..0x18, for actions 0 and 0x56, and when the object's
 * flag bit 0x8 is clear. */
static void pulse_object_color_shader(u32 obj) {
    s32 alliance = (s32)get_battle_navi_stats_byte(0x2C /* alliance field */);
    if (alliance >= 0x17 && alliance <= 0x18)
        return;                        /* these alliances never pulse */

    u8 action = LD8(obj + oBattleObject_CurAction);
    if (action == 0 || action == 0x56)
        return;                        /* no action / action 0x56 */

    if ((object_get_flag() & 0x8) == 0)
        return;                        /* needs object flag bit 3 */

    u32 shift = 5;
    if (get_battle_mode_sub_8016860() == 1)
        shift = 0;                     /* battle mode 1 uses the byte unshifted */

    u32 ramp_step = battle_get_state_unk40() & 0x1F;
    u32 brightness = LD8(A_byte_80168A8 + ramp_step);  /* the ramp table in ROM */
    sprite_set_color_shader(brightness << shift);
}

/* battleObject_updateColorShader_8016860(r5 = battle object) */
Next battleObject_updateColorShader_8016860(void) {
    pulse_object_color_shader(R5);
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusSpriteTint_80168C8 ── */
/* battle_applyStatusSpriteTint_80168C8: give the current battle object's sprite a color-shader tint
 * when it carries status flag 0x800.  The tint index is bit 1 of the value
 * returned by battle_getStateUnk40_800A704, used as a byte offset into the
 * halfword table dword_80168EC = { 0x0000, 0x03FF }
 * (0 = no tint, 0x3FF = full tint). */
Next battle_applyStatusSpriteTint_80168C8(void) {
    GUEST_CALL(object_getFlag);
    u32 statusFlags = R0;

    if ((statusFlags & 0x0800) == 0) {
        /* Flag state on this exit path: carry was cleared by the
         * "lsl r1, #8" that built the test mask (bit 24 of 0x800),
         * and N/Z come from the "tst" (clear here). */
        SET_FLAGS_NZ(statusFlags & 0x0800);
        cpu.c = 0;
        RETURN_TO_CALLER();
    }

    GUEST_CALL(battle_getStateUnk40_800A704);
    u32 shaderOffset = R0 & 2; /* 0 or 2: halfword selector */
    R0 = LD16(A_dword_80168EC + shaderOffset);
    GUEST_CALL(sprite_setColorShader);

    RETURN_TO_CALLER();
}

/* ── object_applyTintIfFlag16_80168F0 ── */
/* object_applyTintIfFlag16_80168F0(r0 = object):
 * If the object's state flags have bit 16 set, re-tint its sprites with the
 * palette shader whose id was loaded from this function's literal pool.
 * Note: `ldr r0, word_8016908` fetches a full 32-bit pool word, so the id
 * 0x7E94 is accompanied by the next function's `push {lr}` opcode (0xB500)
 * in the upper half; sprite_setColorShader receives that whole value. */
Next object_applyTintIfFlag16_80168F0(void) {
    /* bl object_getFlag — the object pointer in r0 is passed through as-is. */
    GUEST_CALL(object_getFlag);

    /* mov r1,#1; lsl r1,#16: build the flag mask. Shifting the constant 1
     * by 16 always shifts out a zero bit, so this clears the carry flag
     * (callers read c/v after this routine, matching the original's flags). */
    R1 = 1 << 16;
    cpu.c = 0;

    if (R0 & R1) {                 /* tst r0, r1 */
        R0 = 0xB5007E94;           /* ldr r0, word_8016908 */
        GUEST_CALL(sprite_setColorShader);
    }

    RETURN_TO_CALLER();
}

/* ── battle_applyStateSpriteColorShader_801690A ── */
/* battle_applyStateSpriteColorShader_801690A: recolor a battle object's sprite to match the battle state.
 *
 * If the object's flags (object_getFlag) have bit 0x4000 set, read the current
 * battle phase (battle_getStateUnk40_800A704) and use bit 1 of it to pick one
 * of the two halfword entries in the table word_8016930 ({ 0x0000, 0xFFFF }),
 * then hand the selected color to sprite_setColorShader. Otherwise the sprite
 * is left untouched.
 *
 * Reads the current object via r5/r10 (passed through to object_getFlag).
 * The original never writes r3 itself; it ends up holding whatever
 * sprite_setColorShader leaves behind, which GUEST_CALL reproduces. */
Next battle_applyStateSpriteColorShader_801690A(void) {
    /* R0 = flags of the current battle object */
    GUEST_CALL(object_getFlag);

    if ((R0 & 0x4000) != 0) {
        /* R0 = current battle state; keep only its low bit pair */
        GUEST_CALL(battle_getStateUnk40_800A704);
        R0 &= 2;

        /* Look up the color for this state (0 or 2 bytes into the table)
         * and apply it to the object's sprite. */
        R0 = LD16(A_word_8016930 + R0);
        GUEST_CALL(sprite_setColorShader);
    }
    RETURN_TO_CALLER();
}

/* ── stepBattleObjectWobble_8016BFC ── */
/* register form: calls AddRandomVarianceToTwoCoords outside this file, which has no typed C interface yet */
static void apply_random_variance(u32 amplitude, u32 x16, u32 y, u32 z16,
                                  u32 *out_x, u32 *out_y, u32 *out_z) {
    R0 = amplitude;
    R1 = x16;
    R2 = y;
    R3 = z16;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    *out_x = R1;
    *out_y = R2;
    *out_z = R3;
}

/* Battle-object wobble tick.
 * - If no animation is already in flight, snapshot X16/Z16 into Unk_30/Unk_32 and
 *   arm a 4-frame guard (PreventAnim := 4, Unk_19 := 0).
 * - Read the halfword at collision-data+0x80; if non-zero, force the wobble
 *   counter (Unk_19) to 30.
 * - While the wobble counter is non-zero, decrement it and store a perturbed
 *   (X, Y, Z) triple into the block at offset 0x34.
 * - When the counter has expired, copy Unk_30/Unk_32 back into X16/Z16 (rest pose).
 * Returns the wobble counter value seen (used as the NZ flag source at exit).
 *
 * Register output mapping:
 *   wobble path: r1/r2/r3 = call results, r4 = preserved from entry.
 *   no-wobble:   r1 = LD16(collision-data+0x80), r2/r3/r4 = preserved from entry. */
static u32 step_battle_object_wobble(u32 obj, u32 r1_in, u32 r2_in, u32 r3_in, u32 r4_in,
                                     u32 *out_r1, u32 *out_r2, u32 *out_r3, u32 *out_r4) {
    if (!LD8(obj + oBattleObject_PreventAnim)) {
        ST16(obj + oBattleObject_ChipID, LD16(obj + oBattleObject_X16));
        ST16(obj + oBattleObject_Z16Save, LD16(obj + oBattleObject_Z16));
        ST8(obj + oBattleObject_WobbleOrEffectTimer, 0);
        ST8(obj + oBattleObject_PreventAnim, 4);
    }

    u32 coll_word = LD16(LD32(obj + oBattleObject_CollisionDataPtr) + 0x80);
    if (coll_word)
        ST8(obj + oBattleObject_WobbleOrEffectTimer, 0x1E);

    u32 wobble = LD8(obj + oBattleObject_WobbleOrEffectTimer);
    if (wobble) {
        ST8(obj + oBattleObject_WobbleOrEffectTimer, (u8)(wobble - 1));
        u32 x16 = (u32)LD16(obj + oBattleObject_ChipID) << 16;
        u32 y   = LD32(obj + oBattleObject_Y);
        u32 z16 = (u32)LD16(obj + oBattleObject_Z16Save) << 16;
        u32 vx = 0, vy = 0, vz = 0;
        apply_random_variance(3, x16, y, z16, &vx, &vy, &vz);
        u32 dst = obj + 0x34;
        ST32(dst,     vx);
        ST32(dst + 4, vy);
        ST32(dst + 8, vz);
        *out_r1 = vx;
        *out_r2 = vy;
        *out_r3 = vz;
    } else {
        ST16(obj + oBattleObject_X16, LD16(obj + oBattleObject_ChipID));
        ST16(obj + oBattleObject_Z16, LD16(obj + oBattleObject_Z16Save));
        *out_r1 = coll_word;
        *out_r2 = r2_in;
        *out_r3 = r3_in;
    }
    *out_r4 = r4_in;
    return wobble;
}

Next stepBattleObjectWobble_8016BFC(void) {
    u32 out_r1, out_r2, out_r3, out_r4;
    u32 nz_src = step_battle_object_wobble(R5, R1, R2, R3, R4,
                                           &out_r1, &out_r2, &out_r3, &out_r4);
    SET_FLAGS_NZ(nz_src);
    R1 = out_r1;
    R2 = out_r2;
    R3 = out_r3;
    R4 = out_r4;
    RETURN_TO_CALLER();
}

/* ── object_genericDestroy ── */
/* object_genericDestroy(r5 = object):
 * Generic battle-object destructor: release the object's reserved panel
 * tiles, its collision data, and finally the object memory itself.
 * Flags and r0-r3 are whatever object_freeMemory leaves behind. */
Next object_genericDestroy(void) {
    GUEST_CALL(RemoveBattleObjectPanelReserves);

    R0 = LD32(R5 + oBattleObject_CollisionDataPtr);
    GUEST_CALL(object_freeCollisionData);

    GUEST_CALL(object_freeMemory);
    RETURN_TO_CALLER();
}

/* ── object_freeMemoryWrapper_8016C9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_freeMemoryWrapper_8016C9C is a bare tail call: the caller passes the battle object to release
 * in r5, and this routine just forwards it to object_freeMemory. Everything the
 * callers see afterwards (r0-r3, r5, the flags) is exactly what the callee leaves
 * behind, so nothing needs to be copied or recomputed here. */
static void free_battle_object(u32 object) {
    call_object_freeMemory(object);
}

Next object_freeMemoryWrapper_8016C9C(void) {
    free_battle_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObjectStateDispatcher_8016CE8 ── */
/* battleObjectStateDispatcher_8016CE8: battle object state dispatcher.
 *
 * R5 points to a battle object. Its byte at oBattleObject_MoveSubState holds a
 * *byte offset* into the handler table at off_8016CFC (Thumb `ldr rd,[rn,rm]`
 * adds the index register unscaled), so the three handlers are selected by
 * offsets 0, 4 and 8:
 *
 *   off_8016CFC + 0 -> battleAdvanceObjectPhase_8016D08
 *   off_8016CFC + 4 -> battleObject_landOnDestinationPanel_8016D8C
 *   off_8016CFC + 8 -> battle_objectCountdownPhaseOrReset_8016E3C
 *
 * The handler is invoked with R0 = the state byte and R1 = the handler
 * address left over from the table load; every other register passes through
 * unchanged. After the handler returns, control goes straight back to this
 * function's caller.
 */
Next battleObjectStateDispatcher_8016CE8(void) {
    u32 state = LD8(R5 + oBattleObject_MoveSubState);

    R0 = state;
    R1 = LD32(A_off_8016CFC + state);   /* handler address, as the original leaves it */

    switch (state) {
    case 0:
        GUEST_CALL(battleAdvanceObjectPhase_8016D08);
        break;
    case 4:
        GUEST_CALL(battleObject_landOnDestinationPanel_8016D8C);
        break;
    case 8:
        GUEST_CALL(battle_objectCountdownPhaseOrReset_8016E3C);
        break;
    }

    RETURN_TO_CALLER();
}

/* ── battleAdvanceObjectPhase_8016D08 ── */
#define MOVE_FLAG_BIT     (1u << 20)   /* "this object is in motion" */
#define PHASE_CLEAR_BIT   0x1000u
#define X_VEL_PER_STEP    0xA0000u
#define Y_VEL_PER_STEP    0x60000u

/* register form: calls object_setFlag1 outside this file, which has no typed C interface yet */
static void call_set_flag1(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_setFlag1);
}

/* register form: calls battle_dispatchActorTurnByTypeAndAIIdx_800F404 outside this file */
static void call_dispatch_actor_turn(void) {
    GUEST_CALL(battle_dispatchActorTurnByTypeAndAIIdx_800F404);
}

/* register form: calls object_setCoordinatesFromPanels outside this file */
static void call_set_coords_from_panels(void) {
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: calls object_updateCollisionPanels outside this file */
static void call_update_collision_panels(void) {
    GUEST_CALL(object_updateCollisionPanels);
}

/* register form: calls object_clearFlag outside this file, which has no typed C interface yet */
static void call_clear_flag(u32 bit) {
    R0 = bit;
    GUEST_CALL(object_clearFlag);
}

/* register form: calls battle_resetCollisionState_80101C4 outside this file */
static void call_reset_collision_state(void) {
    GUEST_CALL(battle_resetCollisionState_80101C4);
}

/* register form: calls object_removePanelReserve outside this file */
static void call_remove_panel_reserve(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_removePanelReserve);
}

/* register form: calls sub_800E45E outside this file, which has no typed C interface yet */
static u32 call_sub_800E45E(u32 *dy_out, u32 *phase_out) {
    GUEST_CALL(sub_800E45E);
    *dy_out = R1;
    *phase_out = R2;
    return R0;
}

/* register form: calls object_reservePanel outside this file */
static void call_reserve_panel(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_reservePanel);
}

/* Advance a battle object through one phase tick.
 * Sets the "moving" flag, dispatches the actor's turn, resolves pending panel
 * movement and collisions, releases the old panel, queries the next-step routine,
 * then either queues a panel-advance (signed velocity + new reservation) or
 * resets the object to its idle phase.
 * Returns the phase-state byte that must appear in r0 at exit (4 or 8);
 * nz is derived from it by the adapter.  r1/r2 are left by the final callee. */
static u32 battle_phase_advance(u32 obj) {
    /* Flag this object as moving and give it a turn in the dispatcher. */
    call_set_flag1(MOVE_FLAG_BIT);
    call_dispatch_actor_turn();

    /* Drop ally reference; promote the future panel to the current one. */
    ST32(obj + oBattleObject_RelatedObject1Ptr, 0);
    ST16(obj + oBattleObject_PanelXY, LD16(obj + oBattleObject_FuturePanelXY));
    call_set_coords_from_panels();
    call_update_collision_panels();

    /* Clear the "phase complete" bit and reset per-frame collision state. */
    call_clear_flag(PHASE_CLEAR_BIT);
    call_reset_collision_state();

    /* Release the panel this object currently occupies. */
    call_remove_panel_reserve(LD8(obj + oBattleObject_FuturePanelX),
                              LD8(obj + oBattleObject_FuturePanelY));

    /* Query the phase-transition routine for next-step data. */
    u32 dy_raw, phase_raw;
    u32 dx_raw = call_sub_800E45E(&dy_raw, &phase_raw);

    ST8(obj + oBattleObject_ContactPanelOffsetX, dx_raw);
    ST8(obj + oBattleObject_ContactOffsetY, dy_raw);
    ST8(obj + oBattleObject_PhaseInitialized, phase_raw);

    if (phase_raw != 0) {
        /* Signed displacement determines per-step velocity and target panel. */
        s32 dx = (s8)dx_raw;
        s32 dy = (s8)dy_raw;
        ST32(obj + oBattleObject_XVelocity, (u32)(X_VEL_PER_STEP * dx));
        ST32(obj + oBattleObject_YVelocity, (u32)(Y_VEL_PER_STEP * dy));

        u32 new_fx = (u32)((s32)LD8(obj + oBattleObject_PanelX) + dx);
        u32 new_fy = (u32)((s32)LD8(obj + oBattleObject_PanelY) + dy);
        ST8(obj + oBattleObject_FuturePanelX, new_fx);
        ST8(obj + oBattleObject_FuturePanelY, new_fy);
        call_reserve_panel(new_fx, new_fy);

        ST8(obj + oBattleObject_MoveSubState, 4);
        return 4;
    }

    /* No pending phase step – return to idle. */
    ST8(obj + oBattleObject_CurPhase, 0x18);
    ST8(obj + oBattleObject_MoveSubState, 8);
    return 8;
}

/* battleAdvanceObjectPhase_8016D08(r5 = battle object ptr) -> r0 (4 or 8), r1/r2 from callee, nz */
Next battleAdvanceObjectPhase_8016D08(void) {
    R0 = battle_phase_advance(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownPhaseOrReset_8016E3C ── */
/* battle_objectCountdownPhaseOrReset_8016E3C (r5 = battle object):
 * Count down the object's current phase; once the decrement wraps below zero,
 * fully reset the object: clear its flag bitfields, clear its sub-counter,
 * and hand its saved state/action word back to the state machine.
 * Returns the decremented phase in r0 (0 on the reset path). */
Next battle_objectCountdownPhaseOrReset_8016E3C(void) {
    u32 phase = LD8(R5 + oBattleObject_CurPhase);

    /* phase-- (SUBS sets N/Z/C/V for the bge below) */
    SET_FLAGS_CMP(phase, 1);
    phase -= 1;
    ST8(R5 + oBattleObject_CurPhase, phase);

    if ((s32)phase >= 0) {
        /* Original leaves the decremented phase in r0 on this path. */
        R0 = phase;
        RETURN_TO_CALLER();
    }

    /* Phase expired: reset the object. */
    R0 = 0x101000;
    GUEST_CALL(object_clearFlag);
    R0 = 0x10;
    GUEST_CALL(object_clearFlag2);

    R0 = 0;
    ST8(R5 + oBattleObject_AIType, R0);
    ST32(R5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized,   /* asm: str at +0x8 (state..phase-init); +0xA only worked by store alignment */
         LD32(R5 + oBattleObject_PendingStateAction));

    /* Thumb `mov r0, #0` is MOVS, so it sets N/Z (C/V still come from
     * object_clearFlag2); the following store doesn't touch flags. */
    SET_FLAGS_NZ(R0);
    ST32(R5 + oBattleObject_PendingStateAction, R0);

    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_8016E64 ── */
/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static u32 call_sprite_update(void) {
    GUEST_CALL(sprite_update);
    return R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG();
}

/* register form: calls battle_isPaused outside this file, which has no typed C interface yet */
static bool call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return !ZERO_FLAG();
}

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 call_GetBattleMode_sub_8016E64(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 call_object_getFlag(void) {
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls object_getFlag2 outside this file, which has no typed C interface yet */
static u32 call_object_getFlag2(void) {
    GUEST_CALL(object_getFlag2);
    return R0;
}

/* Drives one battle object's sprite animation, gated on several conditions.
 * Side effect: writes oBattleObject_CurAnimCopy, calls sprite_update. */
static void update_battle_object_sprite(u32 obj) {
    /* TST header_flags, #8  -> bne early-out (no r0/r1/flags change in adapter) */
    u8 header_flags = LD8(obj + oObjectHeader_Flags);
    if (header_flags & 8)
        return;

    if (call_battle_isTimeStop())                 /* bne early-out */
        return;

    u16 name_id = LD16(obj + oBattleObject_NameID);
    if (name_id < 0x49 || name_id > 0x4E) {
        u16 hp = LD16(obj + oBattleObject_HP);
        if (hp == 0)                              /* TST hp,hp -> beq early-out */
            return;
    }

    u32 mode = call_GetBattleMode_sub_8016E64();
    if (mode != 1) {                              /* CMP #1 -> beq skip_pause */
        if (call_battle_isPaused())               /* bne early-out */
            return;
    }

    /* TST getFlag, #0x80110C00 */
    if (call_object_getFlag() & 0x80110C00)
        return;
    /* TST getFlag2, #8 */
    if (call_object_getFlag2() & 8)
        return;

    u8 cur_anim = LD8(obj + oBattleObject_CurAnim);
    if (cur_anim != LD8(obj + oBattleObject_CurAnimCopy)) {
        call_sprite_setAnimation(cur_anim);
        call_sprite_loadAnimationData();
        ST8(obj + oBattleObject_CurAnimCopy, cur_anim);
    }

    call_sprite_update();
}

Next battleObject_updateSprite_8016E64(void) {
    update_battle_object_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_destroy_80170E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

/* register form: generated wrapper: battle_ClearObjectCollisionResult_801A5E2 has no typed C interface yet */
static inline void call_battle_ClearObjectCollisionResult_801A5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ClearObjectCollisionResult_801A5E2);
}

typedef struct { u32 r2; } call_battle_resetCollisionState_80101C4_result;
/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline call_battle_resetCollisionState_80101C4_result call_battle_resetCollisionState_80101C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
    return (call_battle_resetCollisionState_80101C4_result){ R2 };
}

/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline void call_battleObject_clearPwrAtkState_8012EA8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
}

typedef struct { u32 r2, r3, r4, r6, r7; } call_releaseSlotByValue_801DC36_result;
/* register form: generated wrapper: releaseSlotByValue_801DC36 has no typed C interface yet */
static inline call_releaseSlotByValue_801DC36_result call_releaseSlotByValue_801DC36(u32 r5) {
    R5 = r5;
    GUEST_CALL(releaseSlotByValue_801DC36);
    return (call_releaseSlotByValue_801DC36_result){ R2, R3, R4, R6, R7 };
}

typedef struct { u32 r0; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

typedef struct { u32 r2, r3; bool c, v; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_clearAIDataAndBarrier_801A7F4 has no typed C interface yet */
static inline void call_battle_clearAIDataAndBarrier_801A7F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearAIDataAndBarrier_801A7F4);
}

typedef struct { u32 r2; } call_relatedToIsBattleOver_800A11C_result;
/* register form: generated wrapper: relatedToIsBattleOver_800A11C has no typed C interface yet */
static inline call_relatedToIsBattleOver_800A11C_result call_relatedToIsBattleOver_800A11C(u32 r5) {
    R5 = r5;
    GUEST_CALL(relatedToIsBattleOver_800A11C);
    return (call_relatedToIsBattleOver_800A11C_result){ R2 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_battle_dispatchDestroyEvents_802EF5C_result;
/* register form: generated wrapper: battle_dispatchDestroyEvents_802EF5C has no typed C interface yet */
static inline call_battle_dispatchDestroyEvents_802EF5C_result call_battle_dispatchDestroyEvents_802EF5C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchDestroyEvents_802EF5C);
    return (call_battle_dispatchDestroyEvents_802EF5C_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tear down a battle object: clear its collision and attack state, release its
 * slot, clear its held chips and chip id, reapply its flip, clear AI data, fire
 * destroy events, and set its phase to 4. */
static void battleObject_destroy(u32 battleObject) {
    call_object_clearCollisionRegion(battleObject);
    call_battle_ClearObjectCollisionResult_801A5E2(battleObject);
    call_battle_resetCollisionState_80101C4(battleObject);
    call_battleObject_clearPwrAtkState_8012EA8(battleObject);
    call_releaseSlotByValue_801DC36(battleObject);

    /* No chips held; chip id becomes -1 (no chip selected). */
    ST8(battleObject + oBattleObject_ChipsHeld, 0);
    ST16(battleObject + oBattleObject_Chip, 0xFFFF);

    /* Reapply the object's current flip to its sprite. */
    {
        u32 flip = call_object_getFlip(battleObject).r0;
        call_sprite_setFlip(flip, battleObject);
    }

    call_battle_clearAIDataAndBarrier_801A7F4(battleObject);

    /* Param2 == 0 (the original's bge skips for values >= 1): run the battle-over check. */
    if (LD8(battleObject + oBattleObject_Param2) == 0)
        call_relatedToIsBattleOver_800A11C(battleObject);

    call_battle_dispatchDestroyEvents_802EF5C(battleObject);
    ST16(battleObject + oBattleObject_CurPhaseAndPhaseInitialized, 4);
}

/* battleObject_destroy_80170E4(r5 = battle object) -> r0 = 4 (the original's last write to r0) */
Next battleObject_destroy_80170E4(void) {
    battleObject_destroy(R5);
    R0 = 4;
    RETURN_TO_CALLER();
}
