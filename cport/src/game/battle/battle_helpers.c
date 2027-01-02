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

/* ── battle_isTimeStop ── */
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
    R1 = 4; /* BATTLE_FLAG_TIMESTOP */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── GetBattleMode ── */
/* GetBattleMode(r10 = toolkit):
 * returns the battle mode recorded in the toolkit's battle state settings. */
u32 get_battle_mode_from_settings(Rec_get_battle_mode_from_settings_settings *settings);
u32 get_battle_mode(void) {
    return get_battle_mode_from_settings(
        (Rec_get_battle_mode_from_settings_settings *)eToolkit.BattleStatePtr->BattleSettings);
}

Next GetBattleMode(void) {
    R0 = get_battle_mode();
    RETURN_TO_CALLER();
}

/* ── object_isValidPanel ── */
/* object_isValidPanel(r0 = panel column, r1 = panel row):
 * check whether 1-based panel coordinates lie inside the 6x3 battle
 * grid (columns 1-6, rows 1-3). Returns r0 = 1 when valid, 0 otherwise.
 * r1 is only decremented once the column check has passed. Flags: N/Z
 * come from the result moved into r0, C/V survive from the last bounds
 * compare that ran. */
enum { PANEL_COLUMNS = 6, PANEL_ROWS = 3 };

PanelOnGrid panel_on_grid(u32 column, u32 row) {
    PanelOnGrid at = {0, row, column - 1, PANEL_COLUMNS};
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
    SET_FLAGS_NZ(at.valid); /* MOVS r0, #0 / #1: sets N/Z, keeps C/V */
    RETURN_TO_CALLER();
}

/* ── battle_getFlags ── */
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
