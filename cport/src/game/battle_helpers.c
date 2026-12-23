/*
 * battle_helpers.c — small battle queries (bn6f object.s, battle.s).
 *
 * Written by outside models with tools/convert/farm.py from the assembly and
 * the lifted C, and kept only after matching the lifted functions on the
 * original's own captured calls and on random inputs; then checked with the
 * lockstep tests like all hand-written code. Model per function: GLM-5.3
 * (battle_isTimeStop, GetBattleMode, GetBattleNaviStatsByte_AllianceFrom-
 * BattleObject), Kimi K3 (unpackVerActorTyAndAIIdx_800F29C, battle_panelGridFinalizeOrPickDimension_800C488, object_isValidPanel).
 */
#include "game.h"
#include "runtime.h"

/* battle_isTimeStop (0x0800A098):
 * Reports whether a time-stop effect is currently freezing the battle
 * clock. Reads the battle flags and keeps only the time-stop bit:
 * r0 = flags & TIMESTOP (nonzero means time is stopped), r1 = TIMESTOP,
 * condition flags set from the result. */
#define BATTLE_FLAG_TIMESTOP (1u << 2) /* battle flags bit 2: time stopped */

/* The battle's flags with only the time-stop bit left: nonzero while time is stopped. */
u32 battle_get_flags(void);
u32 battle_time_stop_flag(void) {
    return battle_get_flags() & BATTLE_FLAG_TIMESTOP;
}

Next battle_isTimeStop(void) {
    R0 = battle_time_stop_flag();
    R1 = 4;                        /* BATTLE_FLAG_TIMESTOP */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* GetBattleMode(r10 = toolkit):
 * returns the battle mode recorded in the toolkit's battle state settings. */
u32 get_battle_mode_from_settings(u32 settings);
u32 get_battle_mode(void) {
    return get_battle_mode_from_settings(eToolkit.BattleStatePtr->BattleSettings);
}

Next GetBattleMode(void) {
    R0 = get_battle_mode();
    RETURN_TO_CALLER();
}

/* GetBattleNaviStatsByte_AllianceFromBattleObject(r5 = *BattleObject, r1 = statOffset):
 * read a single stat byte from the NaviStats block belonging to the object's
 * side (alliance selects the player's or the enemy's stats). */
Next GetBattleNaviStatsByte_AllianceFromBattleObject(void) {
    u32 statOffset = R1;

    /* the object's alliance picks which NaviStats block to use */
    R0 = LD8(R5 + oBattleObject_Alliance);
    GUEST_CALL(GetBattleNaviStatsAddr);   /* -> *NaviStats */

    R0 = LD8(R0 + statOffset);            /* NaviStats[statOffset] */
    RETURN_TO_CALLER();
}

/* unpackVerActorTyAndAIIdx_800F29C(r0 = enemy index): fetch the enemy's version/actor-type/AI-index
 * record and unpack it: r0 = actor type, r1 = AI index, r2 = version. */
Next unpackVerActorTyAndAIIdx_800F29C(void) {
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4); // r0 -> struct { u8 version; u8 actor_type; u8 ai_index; }
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *info = G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0);
    u32 version    = LD8((u32)(uintptr_t)info);
    u32 actor_type = LD8((u32)(uintptr_t)info + 1);
    u32 ai_index   = LD8((u32)(uintptr_t)info + 2);
    R0 = actor_type;
    R1 = ai_index;
    R2 = version;
    RETURN_TO_CALLER();
}

/* battle_panelGridFinalizeOrPickDimension_800C488: r1 = 0x1E0 (480) when GetBattleMode() reports mode 1, 0x258
 * (600) otherwise. Its callers (object.s) store r1 as a halfword at offset
 * 0x0E of the structure in r7, several next to 0x708 (1800) at 0x12, so
 * these are likely frame counts. r0, r2 and r3 keep their incoming values. */
Next battle_panelGridFinalizeOrPickDimension_800C488(void) {
    /* r0/r2/r3 are preserved across this call, as the original's push/pop does */
    u32 savedR0 = R0, savedR2 = R2, savedR3 = R3;

    GUEST_CALL(GetBattleMode);

    R1 = (R0 == 1) ? 0x1E0 : 0x258;

    R0 = savedR0;
    R2 = savedR2;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* object_isValidPanel(r0 = panel column, r1 = panel row):
 * check whether 1-based panel coordinates lie inside the 6x3 battle
 * grid (columns 1-6, rows 1-3). Returns r0 = 1 when valid, 0 otherwise.
 * r1 is only decremented once the column check has passed. Flags: N/Z
 * come from the result moved into r0, C/V survive from the last bounds
 * compare that ran. */
enum { PANEL_COLUMNS = 6, PANEL_ROWS = 3 };

PanelOnGrid panel_on_grid(u32 column, u32 row) {
    PanelOnGrid at = { 0, row, column - 1, PANEL_COLUMNS };
    if (at.compared < PANEL_COLUMNS) {
        at.row = row - 1;
        at.compared = at.row;
        at.limit = PANEL_ROWS;
        at.valid = at.row < PANEL_ROWS;
    }
    return at;
}

Next object_isValidPanel(void) {
    PanelOnGrid at = panel_on_grid(R0, R1);
    R0 = at.valid;
    R1 = at.row;
    SET_FLAGS_CMP(at.compared, at.limit);
    SET_FLAGS_NZ(at.valid);        /* MOVS r0, #0 / #1: sets N/Z, keeps C/V */
    RETURN_TO_CALLER();
}

/* ── drafted by Hyper GLM-5.3 Flash (farm batch 3) ── */

/* battle_getFlags: read the battle's current flag word.
 * Returns (r0) the halfword at oBattleState_BattleStateFlags of the active battle state. */
u32 battle_get_flags(void) {
    return eToolkit.BattleStatePtr->BattleStateFlags;
}

Next battle_getFlags(void) {
    R0 = battle_get_flags();
    RETURN_TO_CALLER();
}

/* getLocOfActiveChips_8027E1C(r0 = chip slot index):
 * Returns the address of one entry in the active-chip list (12 bytes per slot).
 *   r0 = &activeChips[slot], r1 = activeChips (base pointer).
 * Flags c/v reflect the final address addition (ADDS). */
Next getLocOfActiveChips_8027E1C(void) {
    u32 entry = R0 * 0xC;          /* each active-chip entry is 12 bytes */
    u32 base  = A_activeChipEntries;

    R1 = base;
    R0 = base + entry;
    SET_FLAGS_ADD(entry, base);

    RETURN_TO_CALLER();
}
