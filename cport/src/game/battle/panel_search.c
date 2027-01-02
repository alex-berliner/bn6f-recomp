/*
 * battle/panel_search.c
 * Finds and counts panels by type, owner or distance from an object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_dead_getPanelsTypeAllianceCount ── */
typedef struct {
    u8 pad_00[2];
    u8 Type;
    u8 Alliance;
} PanelTypeAllianceRecord;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panelAddress;
} call_object_getPanelDataOffset_result_object_dead_getPanelsTypeAllianceCount;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_dead_getPanelsTypeAllianceCount
call_object_getPanelDataOffset_object_dead_getPanelsTypeAllianceCount(u32 r0, u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_dead_getPanelsTypeAllianceCount){lookup.panelData};
}

/* The battle field is 6 columns by 3 rows of panels, both numbered from 1. */
enum {
    FIRST_PANEL_COLUMN_object_dead_getPanelsTypeAllianceCount = 1,
    LAST_PANEL_COLUMN_object_dead_getPanelsTypeAllianceCount = 6,
    FIRST_PANEL_ROW_object_dead_getPanelsTypeAllianceCount = 1,
    LAST_PANEL_ROW_object_dead_getPanelsTypeAllianceCount = 3
};

/* Start of a panel's data, layout as this function uses it. */

/* Counts the panels of the battle field that have the given type and alliance. */
static u32 count_panels_of_type_alliance(u32 type, u32 alliance) {
    u32 count = 0;
    for (s32 row = FIRST_PANEL_ROW_object_dead_getPanelsTypeAllianceCount;
         row <= LAST_PANEL_ROW_object_dead_getPanelsTypeAllianceCount; row++) {
        for (s32 column = FIRST_PANEL_COLUMN_object_dead_getPanelsTypeAllianceCount;
             column <= LAST_PANEL_COLUMN_object_dead_getPanelsTypeAllianceCount; column++) {
            PanelTypeAllianceRecord *panel =
                (PanelTypeAllianceRecord *)call_object_getPanelDataOffset_object_dead_getPanelsTypeAllianceCount(column,
                                                                                                                 row)
                    .panelAddress;
            if (panel->Alliance != alliance) {
                continue;
            }
            if (panel->Type != type) {
                continue;
            }
            count++;
        }
    }
    return count;
}

/* object_dead_getPanelsTypeAllianceCount(r0 = type, r1 = alliance) -> r0 = matching panel count */
Next object_dead_getPanelsTypeAllianceCount(void) {
    R0 = count_panels_of_type_alliance(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_dead_getPanelsTypeCount ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel_data;
} call_object_getPanelDataOffset_result_object_dead_getPanelsTypeCount;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_dead_getPanelsTypeCount
call_object_getPanelDataOffset_object_dead_getPanelsTypeCount(u32 r0, u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_dead_getPanelsTypeCount){lookup.panelData};
}

/* Panel grid: columns 1..6 and rows 1..3. Each panel's type byte is at offset 2 of its panel data. */
enum {
    FIRST_PANEL_COLUMN_object_dead_getPanelsTypeCount = 1,
    LAST_PANEL_COLUMN_object_dead_getPanelsTypeCount = 6,
    FIRST_PANEL_ROW_object_dead_getPanelsTypeCount = 1,
    LAST_PANEL_ROW_object_dead_getPanelsTypeCount = 3,
};

/* Count the panels on the field whose type byte equals panel_type. */
static u32 count_panels_of_type(u32 panel_type) {
    u32 count = 0;
    for (u32 row = FIRST_PANEL_ROW_object_dead_getPanelsTypeCount; row <= LAST_PANEL_ROW_object_dead_getPanelsTypeCount;
         row++) {
        for (u32 column = FIRST_PANEL_COLUMN_object_dead_getPanelsTypeCount;
             column <= LAST_PANEL_COLUMN_object_dead_getPanelsTypeCount; column++) {
            PanelData *panel_data =
                call_object_getPanelDataOffset_object_dead_getPanelsTypeCount(column, row).panel_data;
            if (panel_data->Type == panel_type) {
                count++;
            }
        }
    }
    return count;
}

/* object_dead_getPanelsTypeCount(r0 = panel type) -> no outputs (r0 is clobbered). */
Next object_dead_getPanelsTypeCount(void) {
    (void)count_panels_of_type(R0);
    RETURN_TO_CALLER();
}

/* ── object_hidePanel ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* Make the panel at (panelX, panelY) invisible, if it exists. Returns the panel index the lookup checked. */
u32 hide_panel(u32 panelX, u32 panelY) {
    PanelDataLookup lookup = panel_data_lookup(panelX, panelY);

    if (lookup.panelData != NULL) {
        lookup.panelData->Visible = 0;
    }
    return lookup.checkedIndex;
}

/* object_hidePanel(r0 = panel x, r1 = panel y) -> r3 */
Next object_hidePanel(void) {
    R3 = hide_panel(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_showPanel ── */
/* Show a panel: set the visibility byte of its panel data to 1.
 * Does nothing when no panel data was found. */
static void show_object_panel(bool found, u8 *panel_visible) {
    if (!found) {
        return;
    }
    *panel_visible = 1;
}

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* object_showPanel(r0 = panel column, r1 = panel row) -> no results */
Next object_showPanel(void) {
    PanelData *panel = panel_data_lookup(R0, R1).panelData;
    show_object_panel(panel != NULL, (u8 *)panel);
    RETURN_TO_CALLER();
}

/* ── object_getPanelsExceptCurrentFiltered ── */
#define PANEL_COLUMNS                                    6
#define PANEL_ROWS_object_getPanelsExceptCurrentFiltered 3

u32 get_panel_parameters(u32 object, u32 extra);

/* List every battlefield panel, other than the one the object stands on, whose
 * parameters have all of the required flags and none of the forbidden ones.
 * Each entry is a byte 0xYX, written to panel_list from the bottom-right panel
 * backwards. Returns the number of entries. */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list) {
    u32 count = 0;

    for (u32 y = PANEL_ROWS_object_getPanelsExceptCurrentFiltered; y != 0; y--) {
        for (u32 x = PANEL_COLUMNS; x != 0; x--) {
            u32 params = get_panel_parameters(x, y);

            if ((params & forbidden) != 0 || (params & required) != required) {
                continue;
            }
            if (x == object->PanelX && y == object->PanelY) {
                continue;
            }

            panel_list[count] = (y << 4) | x;
            count++;
        }
    }
    return count;
}

/* object_getPanelsExceptCurrentFiltered(r2 = required flags, r3 = forbidden flags,
 *                                       r5 = battle object, r7 = output list) -> r0 = count */
Next object_getPanelsExceptCurrentFiltered(void) {
    u32 required = R2, forbidden = R3, panel_list = R7;
    R0 = get_other_panels_filtered(required, forbidden, G(BattleObject, R5), G(u8, panel_list));
    R1 = 0;        /* the row counter runs down to zero */
    R2 = required; /* kept across the panel lookups */
    R3 = forbidden;
    R7 = panel_list;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_object_getPanelsFiltered(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

enum { PANEL_COLUMNS_object_getPanelsFiltered = 6, PANEL_ROWS_object_getPanelsFiltered = 3 };

/* Build a list of the battle panels that have every flag in `required` and none
 * of the flags in `excluded`. Each entry is one byte, (row << 4) | column.
 * Panels are scanned from the last row and column back to the first.
 * Returns the number of panels written to `list`. */
u32 get_panels_filtered_object_getPanelsFiltered(u32 required, u32 excluded, u8 *list) {
    u32 count = 0;

    for (u32 y = PANEL_ROWS_object_getPanelsFiltered; y != 0; y--) {
        for (u32 x = PANEL_COLUMNS_object_getPanelsFiltered; x != 0; x--) {
            u32 params = call_object_getPanelParameters_object_getPanelsFiltered(x, y);

            if ((params & excluded) == 0 && (params & required) == required) {
                list[count] = (y << 4) | x;
                count++;
            }
        }
    }
    return count;
}

/* object_getPanelsFiltered(r2 = required flags, r3 = excluded flags, r7 = list) -> r0 = count */
Next object_getPanelsFiltered(void) {
    u32 required = R2;
    u32 excluded = R3;
    R0 = get_panels_filtered_object_getPanelsFiltered(required, excluded, G(u8, R7));
    R1 = 0;        /* the row counter has run out */
    R2 = required; /* both masks are kept across the panel lookups */
    R3 = excluded;
    RETURN_TO_CALLER();
}

/* ── object_getRandomPanelFromCurrentColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
/* generated wrapper: object_getPanelsInColumnIgnoreRowFiltered calls its typed function scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered directly (C values, no guest registers) */
static inline u32 call_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                 u32 forbidden_flags, u8 *out_panels) {
    return scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, ignored_row, required_flags,
                                                                       forbidden_flags, out_panels);
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

enum {
    MIRRORED_COLUMN_SUM = 7, /* a column and its mirror image add up to this */
    PANEL_ROW_MASK = 7       /* row bits of a packed panel byte */
};

/* Picks a random panel from one column's list. The list is filled by
 * object_getPanelsInColumnIgnoreRowFiltered into `buffer`, one byte per panel:
 * low 3 bits = panel row, high nibble = extra data (unused by callers).
 * The column table has one pair of panel filter flags per alliance; alliance 0
 * mirrors the requested column. Returns the panel row, or 0 if no panel matches. */
static u32 pick_random_panel_in_column(u32 column, u32 ignored_row,
                                       const Rec_pick_random_panel_in_column_entry *column_table, BattleObject *object,
                                       u8 *buffer) {
    const Rec_pick_random_panel_in_column_entry *entry = &column_table[object->Alliance];
    u32 panel_count;
    s32 pick;
    u8 panel_byte;

    if (object->Alliance == 0) {
        column = MIRRORED_COLUMN_SUM - column;
    }

    panel_count =
        call_object_getPanelsInColumnIgnoreRowFiltered(column, ignored_row, entry->unk_00, entry->unk_04, buffer);
    if (panel_count == 0) {
        return 0;
    }

    /* Random list index: RNG modulo count, with signed semantics like the BIOS Div. */
    pick = (s32)call_GetPositiveSignedRNG() % (s32)panel_count;
    panel_byte = buffer[pick];
    return panel_byte & PANEL_ROW_MASK;
}

/* object_getRandomPanelFromCurrentColumn(r0 = column, r1 = ignored row, r2 = column table, r5 = object)
 * No result registers. The original preserves r7, so it is saved and restored here. */
Next object_getRandomPanelFromCurrentColumn(void) {
    u32 saved_r7 = R7;
    /* register form: the callee receives the panel list buffer's guest address in r7.
     * The original reserves 0x18 bytes (saved r7/lr plus the 0x10-byte buffer) and
     * the buffer sits at the bottom of that reservation, so the buffer is SP. */
    SP -= 0x18;
    pick_random_panel_in_column(R0, R1, G(Rec_pick_random_panel_in_column_entry, R2), G(BattleObject, R5), G(u8, SP));
    SP += 0x18;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInColumnIgnoreRowFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_getPanelsInColumnIgnoreRowFiltered(u32 object, u32 aux,
                                                                                             u32 wanted_set,
                                                                                             u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* Panel rows scanned in a column: FIRST_PANEL_ROW_object_getPanelsInColumnIgnoreRowFiltered up to, not including, PANEL_ROW_END. */
enum { FIRST_PANEL_ROW_object_getPanelsInColumnIgnoreRowFiltered = 1, PANEL_ROW_END = 4 };

/* Scan the rows of one panel column, skipping the ignored row. Each panel that passes
 * object_checkPanelParameters is appended to out_panels as one packed byte
 * (column in the low nibble, row in the high nibble). Returns the number stored. */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels) {
    u32 count = 0;
    u32 row;

    for (row = FIRST_PANEL_ROW_object_getPanelsInColumnIgnoreRowFiltered; row < PANEL_ROW_END; row++) {
        if (row == ignored_row) {
            continue;
        }

        if (!call_object_checkPanelParameters_object_getPanelsInColumnIgnoreRowFiltered(column, row, required_flags,
                                                                                        forbidden_flags)) {
            continue;
        }

        out_panels[count] = column | (row << 4);
        count++;
    }

    return count;
}

/* Thin adapter: r0 = column, r1 = ignored row, r2/r3 = passed to the check,
 * r7 = output buffer. Returns r0 = count stored, r1 = end row of the scan;
 * r2..r5 are restored because the panel check changes them. */
Next object_getPanelsInColumnIgnoreRowFiltered(void) {
    u32 saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r5 = R5;
    R0 = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(R0, R1, R2, R3, G(u8, R7));
    R1 = PANEL_ROW_END;
    R2 = saved_r2;
    R3 = saved_r3;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInRowIgnoreColumnFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_getPanelsInRowIgnoreColumnFiltered(u32 object, u32 aux,
                                                                                             u32 wanted_set,
                                                                                             u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    FIRST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered = 1,
    LAST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered = 6
};

/* Scan every column of one panel row, skipping ignoredColumn, and write each panel
 * that passes the parameter check to panelList as (row << 4) | column.
 * Returns the number of panels written. */
u32 collect_row_panels_ignoring_column(u32 ignoredColumn, u32 row, u32 requiredFlags, u32 forbiddenFlags,
                                       u8 *panelList) {
    u32 count = 0;

    for (u32 column = FIRST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered;
         column <= LAST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered; column++) {
        if (column == ignoredColumn) {
            continue;
        }

        if (call_object_checkPanelParameters_object_getPanelsInRowIgnoreColumnFiltered(column, row, requiredFlags,
                                                                                       forbiddenFlags) != 0) {
            panelList[count] = column | (row << 4);
            count++;
        }
    }
    return count;
}

/* object_getPanelsInRowIgnoreColumnFiltered(r0 = ignored column, r1 = row,
 * r2, r3 = panel parameter filters, r7 = output list) -> r0 = panel count.
 * r1-r4 keep their entry values; r5 is left as the last panel check set it. */
Next object_getPanelsInRowIgnoreColumnFiltered(void) {
    u32 row = R1, requiredFlags = R2, forbiddenFlags = R3, savedR4 = R4;
    R0 = collect_row_panels_ignoring_column(R0, row, requiredFlags, forbiddenFlags, G(u8, R7));
    R1 = row;
    R2 = requiredFlags;
    R3 = forbiddenFlags;
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsIgnoreRowFiltered ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum { LAST_PANEL_COLUMN_object_getPanelsIgnoreRowFiltered = 6, LAST_PANEL_ROW_object_getPanelsIgnoreRowFiltered = 3 };

/* Scan every panel column except skipColumn, and every row in it. For each panel that
 * passes the flag check, store one byte in outBuf holding column | (row << 4).
 * Returns the count and the final row. */
PanelScanResult_object_getPanelsIgnoreRowFiltered scan_panels_ignore_row(u32 skipColumn, u8 *outBuf, u32 wantedSet,
                                                                         u32 wantedClear) {
    PanelScanResult_object_getPanelsIgnoreRowFiltered scan = {0, 0};
    u32 column;
    u32 row = 1;

    for (column = 1; column <= LAST_PANEL_COLUMN_object_getPanelsIgnoreRowFiltered; column++) {
        if (column == skipColumn) {
            continue;
        }

        for (row = 1; row <= LAST_PANEL_ROW_object_getPanelsIgnoreRowFiltered; row++) {
            if (check_panel_flags(column, row, wantedSet, wantedClear).result != 0) {
                outBuf[scan.count] = column | (row << 4);
                scan.count++;
            }
        }
    }

    /* At most one column is skipped, so the row loop has run and row is past the last one. */
    scan.row = row;
    return scan;
}

/* object_getPanelsIgnoreRowFiltered(r0 = column to ignore, r2 = wanted flags, r3 = unwanted flags,
 * r7 = output buffer) -> r0 = count, r1 = row after the scan. r2 and r3 keep their entry values. */
Next object_getPanelsIgnoreRowFiltered(void) {
    u32 entry_r2 = R2;
    u32 entry_r3 = R3;
    PanelScanResult_object_getPanelsIgnoreRowFiltered scan = scan_panels_ignore_row(R0, G(u8, R7), entry_r2, entry_r3);
    R0 = scan.count;
    R1 = scan.row;
    R2 = entry_r2;
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsIgnoreColumnFiltered ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum {
    PANEL_ROW_COUNT = 3,    /* battle grid rows are numbered from 1 */
    PANEL_COLUMN_COUNT = 6, /* battle grid columns are numbered from 1 */
};

/* Scan the battle grid row by row, skipping the row matching ignore_row.
 * Each panel that passes the flag test (all of wanted_set, none of
 * wanted_clear) is packed as (col | row << 4) into the next byte of panel_list.
 * Returns the number of panels written. */
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list) {
    s32 count = 0;
    for (s32 row = 1; row <= PANEL_ROW_COUNT; row++) {
        if (row == ignore_row) {
            continue;
        }
        for (s32 col = 1; col <= PANEL_COLUMN_COUNT; col++) {
            if (check_panel_flags(col, row, wanted_set, wanted_clear).result != 0) {
                panel_list[count] = col | (row << 4);
                count++;
            }
        }
    }
    return count;
}

/* object_getPanelsIgnoreColumnFiltered(r0 = ignore_row, r2 = wanted_set, r3 = wanted_clear, r7 = output buf) -> r0 = count, r1 = 4 */
Next object_getPanelsIgnoreColumnFiltered(void) {
    u32 wanted_set = R2;
    u32 wanted_clear = R3;
    R0 = scan_panels_filtered(R0, wanted_set, wanted_clear, G(u8, R7));
    R1 = PANEL_ROW_COUNT + 1; /* the row counter's final value */
    R2 = wanted_set;
    R3 = wanted_clear;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInColumnFiltered ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum { PANEL_COLUMN_FIRST_ROW = 1, PANEL_COLUMN_LAST_ROW = 3 };

/* Result of a column scan: the number of panel entries written, and the
 * secondary value the original leaves behind. That is the last checked row's
 * second result from the callee, or row << 4 when that row's entry was written. */

/* Checks the rows of the column for this object against the wanted panel flags
 * (all of one mask set, none of the other). Each row that passes appends one
 * byte, (object | row << 4), to the panel ID list.
 * object_get_panel_data_offset_address is set from the last check_panel_flags call; it stays as it is when there is none.
 * checked_index_value is set from the last check_panel_flags call; it stays as it is when there is none. */
PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value) {
    PanelColumnScan scan = {0, 0};
    for (s32 row = PANEL_COLUMN_FIRST_ROW; row <= PANEL_COLUMN_LAST_ROW; row++) {
        u32 checked_index = 0;
        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(object, row, wanted_set, wanted_clear, checked_index_value).check;
        *object_get_panel_data_offset_address = A__object_getPanelDataOffset + 1;
        scan.last_row_value = check.panel_aux;
        if (check.result != 0) {
            panel_id_list[scan.count] = object | (row << 4);
            scan.count++;
            scan.last_row_value = row << 4;
        }
    }
    return scan;
}

/* The same for callers that do not need object_get_panel_data_offset_address. */
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear) {
    u32 checked_index_value = 0;
    u32 object_get_panel_data_offset_address = 0;
    return scan_panel_column_with_object_get_panel_data_offset_address(
        object, panel_id_list, wanted_set, wanted_clear, &object_get_panel_data_offset_address, &checked_index_value);
}

/* object_getPanelsInColumnFiltered(r0 = object, r2, r3, r7 = out list) -> r0 = count */
Next object_getPanelsInColumnFiltered(void) {
    PanelColumnScan scan = scan_panel_column_with_object_get_panel_data_offset_address(R0, G(u8, R7), R2, R3, &R2, &R3);
    R0 = scan.count;
    R1 = scan.last_row_value;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInRowFiltered ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

#define PANEL_INDEX_FIRST 1
#define PANEL_INDEX_LAST  6

/* Collects the panels in one battle row that pass the panel flag filter.
 * Each accepted panel writes one byte to panels_out: the column in the low
 * nibble and the row above it. Returns the number of panels collected.
 * second_result gets the value left by the last column: the shifted row if that
 * panel was collected, else what the panel check handed back.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
u32 get_panels_in_row_filtered_with_checked_index(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out,
                                                  u32 *second_result, u32 *checked_index) {
    u32 count = 0;
    for (u32 column = PANEL_INDEX_FIRST; column <= PANEL_INDEX_LAST; column++) {
        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(column, row, required_flags, forbidden_flags, checked_index).check;
        *second_result = check.panel_aux;
        if (check.result != 0) {
            u32 row_bits = row << 4;
            panels_out[count] = column | row_bits;
            count++;
            *second_result = row_bits;
        }
    }
    return count;
}

/* The same for callers that do not need checked_index. */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result) {
    u32 checked_index = 0;
    return get_panels_in_row_filtered_with_checked_index(row, required_flags, forbidden_flags, panels_out,
                                                         second_result, &checked_index);
}

/* object_getPanelsInRowFiltered(r0 = row, r2, r3, r7 = out ptr) -> r0 = count, r1 */
Next object_getPanelsInRowFiltered(void) {
    u32 second_result;
    R0 = get_panels_in_row_filtered_with_checked_index(R0, R2, R3, G(u8, R7), &second_result, &R3);
    R1 = second_result;
    RETURN_TO_CALLER();
}

/* ── object_getEnemyPlayerPanelY ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_object_getEnemyPlayerPanelY(u32 alliance) {
    return find_player_actor(alliance).actor;
}

/* Panel rows that lie on the battle field. */
enum { FIRST_FIELD_ROW = 1, LAST_FIELD_ROW = 3 };

/* Returns the panel row for an object standing against the enemy player.
 * Looks up the player battle object on the opposite side. If it exists and its
 * PanelY is a row on the field, that row is used. Otherwise its FuturePanelY is used.
 * If no player object is found, the object's own PanelY is returned. */
static u32 object_enemy_player_panel_y(BattleObject *object) {
    u32 alliance = object->Alliance ^ 1;
    BattleObject *player = call_battle_findPlayer_object_getEnemyPlayerPanelY(alliance);

    if (player == 0) {
        return object->PanelY;
    }

    u32 player_row = player->PanelY;
    if (player_row >= FIRST_FIELD_ROW && player_row <= LAST_FIELD_ROW) {
        return player_row;
    }
    return player->FuturePanelY;
}

/* object_getEnemyPlayerPanelY: r5 = object -> r0 = panel Y */
Next object_getEnemyPlayerPanelY(void) {
    R0 = object_enemy_player_panel_y(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_getEnemyPlayerPanels ── */
FindPlayerResult find_player_actor(u32 alliance);

/* object_getEnemyPlayerPanels (0800D06A):
 * Finds the player object on the opposite side (alliance XOR 1) and returns its panel
 * X/Y. If there is no such object, returns this object's own panel X/Y.
 * The result also carries this object's address, which the search leaves unchanged. */

EnemyPanelResult get_enemy_player_panels(BattleObject *battle_obj) {
    u32 enemy_alliance = battle_obj->Alliance ^ 1;
    BattleObject *enemy = find_player_actor(enemy_alliance).actor;
    u32 panel_x;
    u32 panel_y;

    if (enemy != NULL) {
        /* Enemy-side player found: use its panel position. */
        panel_x = enemy->PanelX;
        panel_y = enemy->PanelY;
    } else {
        /* Not found: fall back to this object's own panel position. */
        panel_x = battle_obj->PanelX;
        panel_y = battle_obj->PanelY;
    }
    /* Members in order: panel column, panel row, this object's address. */
    return (EnemyPanelResult){panel_x, panel_y, (uintptr_t)battle_obj};
}

Next object_getEnemyPlayerPanels(void) {
    EnemyPanelResult res = get_enemy_player_panels(G(BattleObject, R5));
    R0 = res.panelX;
    R1 = res.panelY;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── object_getClosestPanelMatchingRowFiltered ── */
u32 alliance_direction_offset(u32 alliance);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* The search's start column is START_COLUMN_BASE - START_COLUMN_SIDE_STEP * alliance. */
enum {
    START_COLUMN_BASE = 6,
    START_COLUMN_SIDE_STEP = 5,
};

/* The search result plus the operands of the last comparison made by a panel
 * test, which decide the final C and V flags. */

/* Walks the columns of one row, starting from the column given by the alliance,
 * until a panel has the wanted flags. The result holds the matching column and
 * the match value, or 0 for both once the walk leaves the grid. The filter
 * arguments and the two caller values are carried through unchanged. */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB) {
    u32 step = alliance_direction_offset(alliance);
    u32 column = START_COLUMN_BASE - START_COLUMN_SIDE_STEP * alliance;
    u32 position = 0;
    u32 matchValue = 0;
    u32 compareLeft;
    u32 compareRight;

    for (;;) {
        PanelCheckResult_object_checkPanelParameters check = check_panel_flags(column, row, wantedSet, wantedClear);
        compareLeft = check.cmp_lhs;
        compareRight = check.cmp_rhs;
        if (check.result != 0) {
            position = column;
            matchValue = check.result;
            break;
        }

        column += step;
        PanelOnGrid next = panel_on_grid(column, row);
        compareLeft = next.compared;
        compareRight = next.limit;
        if (next.valid == 0) {
            break; /* off the grid: no panel found */
        }
    }

    PanelSearchWithCompare result = {
        {position, matchValue, row, wantedSet, wantedClear, callerValueA, callerValueB},
        compareLeft,
        compareRight,
    };
    return result;
}

/* Finds the first panel of the row, seen from the alliance's start column, that
 * passes the flag filter. */
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB) {
    return search_row_for_panel_object_getClosestPanelMatchingRowFiltered(object, filterArg1, filterArg2, filterArg3,
                                                                          callerValueA, callerValueB)
        .search;
}

/* object_getClosestPanelMatchingRowFiltered(alliance, row, filter masks) -> column
 * Z is clear when a panel was found. c and v come from the last panel test's
 * comparison. The filter arguments and caller values are restored. */
Next object_getClosestPanelMatchingRowFiltered(void) {
    u32 row = R1, wantedSet = R2, wantedClear = R3;
    u32 callerValueA = R4, callerObject = R5;
    PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        R0, row, wantedSet, wantedClear, callerValueA, G(BattleObject, callerObject));
    R0 = found.search.position;
    R1 = row, R2 = wantedSet, R3 = wantedClear, R4 = callerValueA, R5 = callerObject;
    SET_FLAGS_CMP(found.compareLeft, found.compareRight);
    SET_FLAGS_NZ(found.search.flagValue);
    RETURN_TO_CALLER();
}

/* ── object_getFirstPanelInDirectionFiltered ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* Result of the panel search, plus the caller's arguments that survive it. */

/* Walk along row panelY from column panelX, stepping by stepX, until a panel
 * passes the parameter filter or the walk leaves the board. The starting panel
 * is checked too. */
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX) {
    PanelSearch_object_getFirstPanelInDirectionFiltered search = {0, panelY, requiredFlags, forbiddenFlags, 0};

    do {
        u32 matches = check_panel_flags(panelX, panelY, requiredFlags, forbiddenFlags).result;
        if (matches != 0) {
            search.panelX = panelX;
            search.flagValue = matches;
            return search;
        }
        panelX += stepX;
    } while (panel_on_grid(panelX, panelY).valid != 0);

    return search;
}

/* object_getFirstPanelInDirectionFiltered(r0 = panel X, r1 = panel Y,
 * r2 = required flags, r3 = forbidden flags, r4 = X step) -> r0 = panel X or 0;
 * r1-r3 keep their entry values */
Next object_getFirstPanelInDirectionFiltered(void) {
    PanelSearch_object_getFirstPanelInDirectionFiltered search = find_first_panel_in_direction(R0, R1, R2, R3, R4);
    R0 = search.panelX;
    R1 = search.panelY;
    R2 = search.requiredFlags;
    R3 = search.forbiddenFlags;
    RETURN_TO_CALLER();
}

/* ── object_getFirstPanelInDirectionWithinDistanceFiltered ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* object_getFirstPanelInDirectionWithinDistanceFiltered: 0800D0DC-0800D100 THUMB, bn6f object.s:3648
 *
 * Walks along `row`, starting at `column` (which is tested too) and moving by
 * column_step, for up to max_steps panels. Returns the first column whose panel
 * passes the flag filter (all of wanted_set, none of wanted_clear). Returns 0 if
 * the walk runs out of distance or leaves the battle grid.
 */
static u32 find_first_panel_in_direction_object_getFirstPanelInDirectionWithinDistanceFiltered(
    u32 column, u32 row, u32 wanted_set, u32 wanted_clear, u32 column_step, u32 max_steps) {
    u32 steps_left = max_steps;

    for (;;) {
        PanelCheckResult_object_checkPanelParameters check = check_panel_flags(column, row, wanted_set, wanted_clear);

        if (check.result != 0) { /* this panel passes the filter: it is the answer */
            return column;
        }

        column += column_step; /* advance one panel in the search direction */

        if ((s32)steps_left <= 1) { /* no distance left */
            return 0;
        }
        steps_left--;

        if (panel_on_grid(column, row).valid == 0) { /* ran off the grid */
            return 0;
        }
    }
}

/* object_getFirstPanelInDirectionWithinDistanceFiltered(r0 = column, r1 = row, r2 = flags wanted set,
 * r3 = flags wanted clear, r4 = column step, r6 = max distance) -> r0.
 * r1-r3 are kept across the search, as the original's push/pop does. */
Next object_getFirstPanelInDirectionWithinDistanceFiltered(void) {
    u32 row = R1, wanted_set = R2, wanted_clear = R3;
    R0 = find_first_panel_in_direction_object_getFirstPanelInDirectionWithinDistanceFiltered(R0, row, wanted_set,
                                                                                             wanted_clear, R4, R6);
    R1 = row;
    R2 = wanted_set;
    R3 = wanted_clear;
    RETURN_TO_CALLER();
}

/* ── object_getFirstPanelInDirectionFilteredDup1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_getFirstPanelInDirectionFilteredDup1(u32 object, u32 aux,
                                                                                               u32 wanted_set,
                                                                                               u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_object_getFirstPanelInDirectionFilteredDup1(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Walk along a row or column in steps of `step` from `position`, while the panel
 * check passes and the panel at each new position is valid. Returns the object
 * (r0) when the parameter check fails, or 0 when a panel at a stepped position
 * is not valid. The original restores r0-r3 around each call, so the arguments
 * stay the same on every iteration except position, which advances by step. */
static u32 find_first_panel_in_direction_object_getFirstPanelInDirectionFilteredDup1(u32 object, u32 position, u32 arg2,
                                                                                     u32 arg3, u32 step) {
    for (;;) {
        if (call_object_checkPanelParameters_object_getFirstPanelInDirectionFilteredDup1(object, position, arg2,
                                                                                         arg3) != 0) {
            return object;
        }

        position += step;

        if (call_object_isValidPanel_object_getFirstPanelInDirectionFilteredDup1(object, position) == 0) {
            return 0;
        }
    }
}

/* object_getFirstPanelInDirectionFilteredDup1(r0 = object, r1 = position,
 *   r2, r3, r4 = step) -> r0. The original preserves r2 and r3 across its
 * calls, so the adapter restores them from the values present at entry. */
Next object_getFirstPanelInDirectionFilteredDup1(void) {
    u32 savedR2 = R2;
    u32 savedR3 = R3;
    R0 = find_first_panel_in_direction_object_getFirstPanelInDirectionFilteredDup1(R0, R1, R2, R3, R4);
    R2 = savedR2;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── battle_scanRowForLastMatchingPanel_800D120 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* matched: 1 when the panel fits the required and forbidden flags. secondary and tertiary are
 * the callee's other outputs, not yet identified. */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_800D120(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* inGrid: nonzero when the (column, row) pair is inside the battle grid. */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_800D120(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Scan along a row, starting at (startX, startY) and stepping xStep panels at a time
 * until leaving the field. Returns the X of the last panel that satisfies the panel
 * parameters, or 0 if that is still the starting X (including when none matched). */
u32 find_last_matching_panel_x(u32 startX, u32 startY, u32 requiredFlags, u32 forbiddenFlags, u32 xStep) {
    u32 panelX = startX;
    u32 lastMatchX = startX;

    do {
        if (call_object_checkPanelParameters_sub_800D120(panelX, startY, requiredFlags, forbiddenFlags) != 0) {
            lastMatchX = panelX;
        }
        panelX += xStep;
    } while (call_object_isValidPanel_sub_800D120(panelX, startY) != 0);

    if (lastMatchX == startX) {
        return 0;
    }
    return lastMatchX;
}

/* battle_scanRowForLastMatchingPanel_800D120(r0 = panel X, r1 = panel Y, r2 = required flags, r3 = forbidden flags,
 *             r4 = X step) -> r0 = panel X or 0; r1-r3 are left as on entry */
Next battle_scanRowForLastMatchingPanel_800D120(void) {
    u32 startX = R0, startY = R1, requiredFlags = R2, forbiddenFlags = R3;
    R0 = find_last_matching_panel_x(startX, startY, requiredFlags, forbiddenFlags, R4);
    R1 = startY;
    R2 = requiredFlags;
    R3 = forbiddenFlags;
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelColumnForMatch ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* Result of a column scan: the last matching row, and the column (0 if that row is the start row). */

/* Walk a panel column from (panelX, startY), moving by rowStep, until leaving the field.
 * Remember the last panel that passes the flag check. If that is still the starting row
 * (nothing further matched), the returned column is 0. */
ColumnScanResult scan_panel_column_battle_scanPanelColumnForMatch(u32 panelX, u32 startY, u32 requiredFlags,
                                                                  u32 forbiddenFlags, u32 rowStep) {
    ColumnScanResult result;
    u32 panelY = startY;
    u32 matchY = startY;

    do {
        if (check_panel_flags(panelX, panelY, requiredFlags, forbiddenFlags).result != 0) {
            matchY = panelY;
        }
        panelY += rowStep;
    } while (panel_on_grid(panelX, panelY).valid != 0);

    result.column = (matchY == startY) ? 0 : panelX;
    result.row = matchY;
    return result;
}

/* battle_scanPanelColumnForMatch(r0 = panel X, r1 = panel Y, r2, r3 = panel check masks,
 * r4 = row step) -> r0 = panel X or 0, r1 = last matching row; r2-r7 unchanged */
Next battle_scanPanelColumnForMatch(void) {
    u32 requiredFlags = R2;
    u32 forbiddenFlags = R3;
    ColumnScanResult result =
        scan_panel_column_battle_scanPanelColumnForMatch(R0, R1, requiredFlags, forbiddenFlags, R4);
    R0 = result.column;
    R1 = result.row;
    R2 = requiredFlags;
    R3 = forbiddenFlags;
    RETURN_TO_CALLER();
}

/* ── object_findExtremeMatchingRow ── */
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);

enum {
    FIRST_PANEL_ROW_object_findExtremeMatchingRow = 1,
    LAST_PANEL_ROW_object_findExtremeMatchingRow = 3,
    PANEL_ROW_COUNT_object_findExtremeMatchingRow =
        LAST_PANEL_ROW_object_findExtremeMatchingRow - FIRST_PANEL_ROW_object_findExtremeMatchingRow + 1
};

/* Scan each panel row with the filtered closest-panel search. Keep the non-zero
 * results (as bytes). Return the largest of them when mode == 0, the smallest
 * otherwise, or 0 if no row matched. */
static u32 find_extreme_matching_row(u32 mode, u32 filter_arg_a, u32 filter_arg_b, BattleObject *object) {
    u8 found[PANEL_ROW_COUNT_object_findExtremeMatchingRow]; /* scratch list of matches */
    u32 found_count = 0;

    for (u32 row = FIRST_PANEL_ROW_object_findExtremeMatchingRow; row <= LAST_PANEL_ROW_object_findExtremeMatchingRow;
         row++) {
        u32 panel = find_closest_panel_object_getClosestPanelMatchingRowFiltered(mode, row, filter_arg_a, filter_arg_b,
                                                                                 found_count, object)
                        .position;
        if (panel != 0) {
            found[found_count++] = panel;
        }
    }

    if (found_count == 0) {
        return 0;
    }

    u8 best = found[0];
    for (u32 i = 1; i < found_count; i++) {
        if (mode == 0) {
            if (found[i] >= best) { /* keep the largest */
                best = found[i];
            }
        } else {
            if (found[i] <= best) { /* keep the smallest */
                best = found[i];
            }
        }
    }
    return best;
}

/* object_findExtremeMatchingRow (object_findExtremeMatchingRow): r0 = mode, r2, r3 = search filters, r5 = object -> r0 */
Next object_findExtremeMatchingRow(void) {
    R0 = find_extreme_matching_row(R0, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findFacingRowPanelsByByte3 ── */
typedef struct {
    u8 pad_00[3];
    u8 Alliance;
} FacingPanelRecord;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
u32 flip_direction(u32 a, u32 b);

typedef struct {
    PanelData *panel_address;
} call_object_getPanelDataOffset_result_battle_findFacingRowPanelsByByte3;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_battle_findFacingRowPanelsByByte3
call_object_getPanelDataOffset_battle_findFacingRowPanelsByByte3(u32 r0, u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_battle_findFacingRowPanelsByByte3){lookup.panelData};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Panel record, layout as this function uses it: only the side that owns the panel is read. */

enum {
    FAR_COLUMN = 6,  /* starting column when the two facing arguments are equal */
    COLUMN_SPAN = 5, /* distance from the far column to the opposite edge */
    FIRST_ROW_battle_findFacingRowPanelsByByte3 = 1,
    LAST_ROW_battle_findFacingRowPanelsByByte3 = 3
};

/* For each battle grid row, walk the columns in the facing direction to the first panel
 * owned by `alliance`. If that panel passes the flag check, store it in out_buf as
 * (column | row << 4). Returns the number of panels stored. */
static u32 find_facing_row_panels_by_byte3(u32 alliance, u32 facing_flip, u32 wanted_set, u32 wanted_clear,
                                           u8 *out_buf) {
    u32 count = 0;
    u32 column_step = 0 - flip_direction(alliance, facing_flip);
    u32 start_column = FAR_COLUMN - COLUMN_SPAN * (alliance ^ facing_flip);

    for (u32 row = FIRST_ROW_battle_findFacingRowPanelsByByte3; row <= LAST_ROW_battle_findFacingRowPanelsByByte3;
         row++) {
        u32 column = start_column;
        for (;;) {
            FacingPanelRecord *panel_address =
                (FacingPanelRecord *)call_object_getPanelDataOffset_battle_findFacingRowPanelsByByte3(column, row)
                    .panel_address;
            if (panel_address == 0) {
                break;
            }

            FacingPanelRecord *panel = panel_address;
            if (panel->Alliance == alliance) {
                if (check_panel_flags(column, row, wanted_set, wanted_clear).result != 0) {
                    out_buf[count] = column | (row << 4);
                    count++;
                }
                break;
            }

            column += column_step;
        }
    }
    return count;
}

/* battle_findFacingRowPanelsByByte3(r0 = alliance, r1 = facing flip, r2 = wanted flags, r3 = unwanted flags, r7 = out buffer)
 * Writes results to the buffer; no output registers. */
Next battle_findFacingRowPanelsByByte3(void) {
    (void)find_facing_row_panels_by_byte3(R0, R1, R2, R3, G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── object_findMatchingPanelsAhead ── */
typedef struct {
    u8 pad_00[3];
    u8 Type;
} FindMatchingPanelsPanel;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection_object_findMatchingPanelsAhead(u32 a, u32 b) {
    return flip_direction(a, b);
}

typedef struct {
    PanelData *panel_addr;
} call_object_getPanelDataOffset_result_object_findMatchingPanelsAhead;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_findMatchingPanelsAhead
call_object_getPanelDataOffset_object_findMatchingPanelsAhead(u32 r0, u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_findMatchingPanelsAhead){lookup.panelData};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_findMatchingPanelsAhead(u32 object, u32 aux, u32 wanted_set,
                                                                                  u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* Battle panel data, layout as this function uses it. */

enum { FIRST_PANEL_ROW_object_findMatchingPanelsAhead = 1, LAST_PANEL_ROW_object_findMatchingPanelsAhead = 3 };

/* Scans panel rows 1..3 from the object's base column. Along the flip direction it
 * skips panels of the wanted type, then scans back from the first other panel. If that
 * panel is the wanted type and the parameter check passes, a (column | row << 4) byte
 * is appended to out_list. Returns the number of bytes appended. */
static u32 find_matching_panels_ahead(u32 panel_type, u32 flip_arg, u32 check_a, u32 check_b,
                                      Rec_find_matching_panels_ahead_object *object, u8 *out_list) {
    u32 flip_dir = call_object_getFlipDirection_object_findMatchingPanelsAhead(panel_type, flip_arg);
    u32 base_col = object->unk_12;
    u32 count = 0;

    for (u32 row = FIRST_PANEL_ROW_object_findMatchingPanelsAhead; row <= LAST_PANEL_ROW_object_findMatchingPanelsAhead;
         row++) {
        u32 col = base_col;
        FindMatchingPanelsPanel *panel_addr = 0;

        /* Slide forward over panels of the wanted type. */
        for (;;) {
            panel_addr =
                (FindMatchingPanelsPanel *)call_object_getPanelDataOffset_object_findMatchingPanelsAhead(col, row)
                    .panel_addr;
            /* the panel lookup hands back a plain address */
            if (panel_addr == 0 || panel_addr->Type != panel_type) {
                break;
            }
            col += flip_dir;
        }
        if (panel_addr == 0) {
            continue;
        }

        /* Step back until a panel of the wanted type is found, then test it. */
        for (;;) {
            panel_addr =
                (FindMatchingPanelsPanel *)call_object_getPanelDataOffset_object_findMatchingPanelsAhead(col, row)
                    .panel_addr;
            if (panel_addr == 0) {
                break;
            }
            if (panel_addr->Type == panel_type) {
                if (call_object_checkPanelParameters_object_findMatchingPanelsAhead(col, row, check_a, check_b) != 0) {
                    out_list[count] = col | (row << 4);
                    count++;
                }
                break;
            }
            col -= flip_dir;
        }
    }
    return count;
}

Next object_findMatchingPanelsAhead(void) {
    R0 = find_matching_panels_ahead(R0, R1, R2, R3, G(Rec_find_matching_panels_ahead_object, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── battle_findMatchingPanelsPerRow ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
u32 flip_direction(u32 a, u32 b);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

typedef struct {
    PanelData *panel_data;
} call_object_getPanelDataOffset_result_battle_findMatchingPanelsPerRow;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_battle_findMatchingPanelsPerRow
call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(u32 r0, u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_battle_findMatchingPanelsPerRow){lookup.panelData};
}

/* Owner (alliance) byte within a panel record, and the two block-flag masks
 * tested by panel_is_blocked(): side 0 uses the first, every other side the second. */
#define BLOCK_FLAGS_SIDE0 0x1800000u
#define BLOCK_FLAGS_OTHER 0x2800000u
#define FIRST_ROW         1
#define LAST_ROW          3

/* True if the panel at (col, row) carries a blocking flag for this alliance. */
static bool panel_is_blocked(u32 col, u32 row, u32 alliance) {
    u32 flags = find_panel_parameters(col, row).flags;
    u32 mask = (alliance == 0) ? BLOCK_FLAGS_SIDE0 : BLOCK_FLAGS_OTHER;
    return (flags & mask) != 0;
}

/* For each row, walk from the object's start column in the flip direction past
 * panels owned by this alliance, then back toward them until one is found, and
 * record (column | row << 4) for each row where the placement check passes.
 * Writes the records to outBuf and returns how many were written. */
static u32 find_matching_panels_per_row(u32 alliance, u32 flipArg, u32 wantedSet, u32 wantedClear,
                                        Rec_find_matching_panels_per_row_object *object, u8 *outBuf) {
    u32 count = 0;
    u32 startCol = object->unk_12; /* object's starting column */
    u32 flip = flip_direction(alliance, flipArg);

    for (u32 row = FIRST_ROW; row <= LAST_ROW; row++) {
        u32 col = startCol;

        /* Skip forward over panels already owned by this alliance. */
        PanelData *panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).panel_data;
        while (panel != 0 && panel->Alliance == alliance) {
            col += flip;
            panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).panel_data;
        }

        /* Give up on this row if the panel is missing or blocked. */
        if (panel == 0 || panel_is_blocked(col, row, alliance)) {
            continue;
        }

        /* Step back toward the nearest panel owned by this alliance. */
        panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).panel_data;
        while (panel != 0 && panel->Alliance != alliance) {
            col -= flip;
            panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).panel_data;
        }
        if (panel == 0) {
            continue;
        }

        /* Record the position if the placement check passes. */
        if (check_panel_flags(col, row, wantedSet, wantedClear).result != 0) {
            outBuf[count] = col | (row << 4);
            count++;
        }
    }
    return count;
}

Next battle_findMatchingPanelsPerRow(void) {
    R0 = find_matching_panels_per_row(R0, R1, R2, R3, G(Rec_find_matching_panels_per_row_object, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── object_getPanelRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection_object_getPanelRegion(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Marks the end of a panel offset list */
#define PANEL_LIST_END 0x7F

/* One panel of a region shape, relative to its origin; layout as this function uses it */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset;

/* Collect the panels of a region shape around (x, y) that pass the panel flag check.
 * The shape is a list of (dx, dy) byte pairs, with dx mirrored to face the alliance's
 * direction. Each accepted panel is written to out_list as one byte, x | (y << 4).
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
PanelRegion get_panel_region_with_checked_index(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape,
                                                u32 alliance, u8 *out_list, u32 *checked_index) {
    const PanelOffset *offset = (const PanelOffset *)PanelOffsetListsPointerTable[shape];
    u32 direction = call_object_getAllianceDirection_object_getPanelRegion(alliance);
    PanelRegion region = {0, y}; /* the second result stays y if the shape is empty */

    for (; offset->dx != PANEL_LIST_END; offset++) {
        u32 panel_x = offset->dx * direction + x;
        u32 panel_y = offset->dy + y;

        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(panel_x, panel_y, required_flags, forbidden_flags, checked_index).check;
        region.r1_left = check.panel_aux;

        if (check.result != 0) {
            u32 shifted_y = panel_y << 4;
            out_list[region.count] = panel_x | shifted_y;
            region.count++;
            region.r1_left = shifted_y;
        }
    }
    return region;
}

/* The same for callers that do not need checked_index. */
PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list) {
    u32 checked_index = 0;
    return get_panel_region_with_checked_index(x, y, required_flags, forbidden_flags, shape, alliance, out_list,
                                               &checked_index);
}

/* object_getPanelRegion(r0 = x, r1 = y, r2 = required flags, r3 = forbidden flags,
 *                       r4 = shape index, r6 = alliance, r7 = output list) -> r0 = count */
Next object_getPanelRegion(void) {
    PanelRegion region = get_panel_region_with_checked_index(R0, R1, R2, R3, R4, R6, G(u8, R7), &R3);
    R0 = region.count;
    R1 = region.r1_left;
    RETURN_TO_CALLER();
}

/* ── battle_collectAdjacentPanelsByFlags ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

enum {
    PANEL_COLUMN_COUNT_battle_collectAdjacentPanelsByFlags = 6,
    PANEL_ROW_COUNT_battle_collectAdjacentPanelsByFlags = 3,
    PACKED_PANEL_ROW_SHIFT = 4, /* a packed panel holds its row in the high nibble */
};

/* Whether the panel is in the 3x3 block around the object's own panel. */
static bool is_next_to_object(const BattleObject *object, s32 column, s32 row) {
    s32 columns_apart = object->PanelX - column;
    s32 rows_apart = object->PanelY - row;
    return columns_apart >= -1 && columns_apart <= 1 && rows_apart >= -1 && rows_apart <= 1;
}

/* Collect the panels outside the 3x3 block around the object whose flags include all of
 * required_flags and none of excluded_flags. Each one is stored packed in panel_list.
 * Returns how many there are. */
u32 collect_distant_panels(u32 required_flags, u32 excluded_flags, const BattleObject *object, u8 *panel_list) {
    u32 count = 0;

    for (s32 row = PANEL_ROW_COUNT_battle_collectAdjacentPanelsByFlags; row >= 1; row--) {
        for (s32 column = PANEL_COLUMN_COUNT_battle_collectAdjacentPanelsByFlags; column >= 1; column--) {
            if (is_next_to_object(object, column, row)) {
                continue;
            }

            u32 flags = find_panel_parameters(column, row).flags;
            if ((flags & excluded_flags) == 0 && (flags & required_flags) == required_flags) {
                panel_list[count++] = (row << PACKED_PANEL_ROW_SHIFT) | column;
            }
        }
    }
    return count;
}

/* battle_collectAdjacentPanelsByFlags(r2 = required flags, r3 = excluded flags, r5 = battle object,
 * r7 = panel list) -> r0 = count; r2 to r7 are kept */
Next battle_collectAdjacentPanelsByFlags(void) {
    R0 = collect_distant_panels(R2, R3, G(BattleObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── object_getLinkedOrOwnBytes12And13_800D4AC ── */
/* A battle panel position: column and row. */
typedef struct {
    u8 x;
    u8 y;
} PanelPosition;

/* Returns the panel position of the object linked from this object's AI data
 * if one is set, otherwise the object's own panel position. */
static PanelPosition read_pair_for_object(BattleObject *object) {
    BattleObject *linked = object->AIDataPtr->BattleObjectPtr;
    PanelPosition position;

    if (linked != NULL) {
        position.x = linked->PanelX;
        position.y = linked->PanelY;
    } else {
        position.x = object->PanelX;
        position.y = object->PanelY;
    }
    return position;
}

/* object_getLinkedOrOwnBytes12And13_800D4AC(r5 = object) -> r0 = panel X, r1 = panel Y */
Next object_getLinkedOrOwnBytes12And13_800D4AC(void) {
    PanelPosition position = read_pair_for_object(G(BattleObject, R5));
    R0 = position.x;
    R1 = position.y;
    RETURN_TO_CALLER();
}

/* ── object_getEdgePanelMatchingRow ── */
FlipPanel search_panel_in_flip_direction(u32 alliance, u32 flip, u32 row, u32 *searchForbiddenFlags);

/* Find the edge panel in the object's current row, with the side chosen by its
 * alliance and facing flip. Returns the panel the flip-direction scan reaches.
 * searchForbiddenFlags is set from the last get_panel_in_flip_direction call; it stays as it is when there is none. */
FlipPanel get_edge_panel_matching_row(BattleObject *object, u32 *searchForbiddenFlags) {
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 panel_y = object->PanelY;

    return search_panel_in_flip_direction(alliance, direction_flip, panel_y, searchForbiddenFlags);
}

/* object_getEdgePanelMatchingRow(battle object) -> panel column, row, nz (from the callee) */
Next object_getEdgePanelMatchingRow(void) {
    u32 savedR4 = R4;
    FlipPanel panel = get_edge_panel_matching_row(G(BattleObject, R5), &R3);
    R0 = panel.column;
    R1 = panel.row;
    R4 = savedR4;
    SET_FLAGS_NZ(panel.flagValue);
    RETURN_TO_CALLER();
}

/* ── object_getPanelInFlipDirection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection_object_getPanelInFlipDirection(u32 a, u32 b) {
    return flip_direction(a, b);
}

AllianceEdge find_alliance_edge_column(u32 row, u32 alliance, u32 flip);
typedef struct {
    u32 column;
    u32 value;
} call_battle_findAllianceEdgeColumn_result;
/* generated wrapper: battle_findAllianceEdgeColumn calls its typed function find_alliance_edge_column directly (C values, no guest registers) */
static inline call_battle_findAllianceEdgeColumn_result call_battle_findAllianceEdgeColumn(u32 row, u32 alliance,
                                                                                           u32 flip) {
    AllianceEdge result = find_alliance_edge_column(row, alliance, flip);
    return (call_battle_findAllianceEdgeColumn_result){result.column, result.r1};
}

PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_object_getPanelInFlipDirection(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Result of the panel search. */

/* In the given row, start at the alliance's edge column and scan against the flip
 * direction for the first panel passing the alliance's panel filter. The result is
 * the panel one step in the flip direction from that one.
 * searchForbiddenFlags receives the forbidden-flags word of the filter if the row
 * is searched, and is left unchanged otherwise. */
FlipPanel search_panel_in_flip_direction(u32 alliance, u32 flip, u32 row, u32 *searchForbiddenFlags) {
    FlipPanel result;

    u32 scanDirection = 0 - call_object_getFlipDirection_object_getPanelInFlipDirection(alliance, flip);

    call_battle_findAllianceEdgeColumn_result edge = call_battle_findAllianceEdgeColumn(row, alliance, flip);
    if (edge.column == 0) {
        result.column = 0;
        result.row = edge.value;
        result.flagValue = 0;
        return result;
    }

    /* per-alliance pair of panel filter words: required flags, forbidden flags */
    const Rec_byte_800D52C *filter = &byte_800D52C[alliance];
    u32 requiredFlags = filter->unk_00;
    u32 forbiddenFlags = filter->unk_04;

    PanelSearch_object_getFirstPanelInDirectionFiltered found =
        find_first_panel_in_direction(edge.column, row, requiredFlags, forbiddenFlags, scanDirection);
    *searchForbiddenFlags = found.forbiddenFlags;
    if (found.panelX == 0) {
        result.column = 0;
        result.row = found.panelY;
        result.flagValue = 0;
        return result;
    }

    /* step back one panel, in the flip direction */
    result.column = call_object_getFlipDirection_object_getPanelInFlipDirection(alliance, flip) + found.panelX;
    result.row = row;
    result.flagValue = call_object_isValidPanel_object_getPanelInFlipDirection(result.column, row);
    return result;
}

FlipPanel get_panel_in_flip_direction(u32 alliance, u32 flip, u32 row) {
    u32 forbiddenFlags = 0;
    return search_panel_in_flip_direction(alliance, flip, row, &forbiddenFlags);
}

/* object_getPanelInFlipDirection(r0 = alliance, r1 = flip, r2 = row)
 * -> r0 = column, r1 = row, r3 = forbidden panel flags if the row was searched,
 * Z set if there is no valid panel */
Next object_getPanelInFlipDirection(void) {
    u32 forbiddenFlags = R3;
    FlipPanel panel = search_panel_in_flip_direction(R0, R1, R2, &forbiddenFlags);
    R0 = panel.column;
    R1 = panel.row;
    R3 = forbiddenFlags;
    SET_FLAGS_NZ(panel.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_findAllianceEdgeColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection_battle_findAllianceEdgeColumn(u32 a, u32 b) {
    return flip_direction(a, b);
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 row;
    bool z;
    bool c;
    bool v;
} call_object_isValidPanel_result_battle_findAllianceEdgeColumn;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_findAllianceEdgeColumn
call_object_isValidPanel_battle_findAllianceEdgeColumn(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_findAllianceEdgeColumn){
        result.row, result.valid == 0, (u32)result.compared >= (u32)result.limit,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

enum {
    FIRST_PANEL_COLUMN_battle_findAllianceEdgeColumn = 1,
    LAST_PANEL_COLUMN_battle_findAllianceEdgeColumn = 6,
};

#define SIGNED_MIN_BITS 0x80000000u
#define SIGNED_MAX_BITS 0x7FFFFFFFu

/* field order of AllianceEdge that the positional initializers below rely on */
_Static_assert(__builtin_offsetof(AllianceEdge, column) == 0, "AllianceEdge: column is first");
_Static_assert(__builtin_offsetof(AllianceEdge, r1) == sizeof(u32), "AllianceEdge: second field");
_Static_assert(__builtin_offsetof(AllianceEdge, r2) == sizeof(u32) + sizeof(u32), "AllianceEdge: third field");
_Static_assert(__builtin_offsetof(AllianceEdge, cmpLeft) == sizeof(u32) + sizeof(u32) + sizeof(u32),
               "AllianceEdge: fourth field");

/* Pick two operands whose comparison produces the given carry and overflow. */
static void operands_for_carry_overflow(bool carry, bool overflow, u32 *left, u32 *right) {
    if (overflow) {
        *left = carry ? SIGNED_MIN_BITS : SIGNED_MAX_BITS;
        *right = carry ? 1 : -1;
    } else {
        *left = 0;
        *right = carry ? 0 : 1;
    }
}

/* Starting at an alliance's back column in the given row, step toward the other
 * side while the panels still belong to that alliance. The result column is the
 * first panel owned by someone else, or 0 if the scan runs off the field.
 * checkedIndex receives the index last range-checked by a panel lookup, and is
 * left unchanged if no panel was looked up. */
static AllianceEdge scan_alliance_row(u32 row, u32 alliance, u32 flip, u32 *checkedIndex) {
    /* back column: last or first, depending on alliance and field flip */
    u32 column = LAST_PANEL_COLUMN_battle_findAllianceEdgeColumn -
                 (flip ^ alliance) * (LAST_PANEL_COLUMN_battle_findAllianceEdgeColumn -
                                      FIRST_PANEL_COLUMN_battle_findAllianceEdgeColumn);
    /* the back column until a panel is looked up, then the lookup routine's address */
    u32 scratch = column;

    u32 step = 0 - call_object_getFlipDirection_battle_findAllianceEdgeColumn(alliance, flip);

    for (;;) {
        call_object_isValidPanel_result_battle_findAllianceEdgeColumn valid =
            call_object_isValidPanel_battle_findAllianceEdgeColumn(column, row);
        if (valid.z) {
            u32 cmpLeft;
            u32 cmpRight;
            operands_for_carry_overflow(valid.c, valid.v, &cmpLeft, &cmpRight);
            return (AllianceEdge){0, valid.row, scratch, cmpLeft, cmpRight};
        }

        PanelDataLookup lookup = panel_data_lookup(column, row);
        u32 owner = lookup.panelData->Alliance;
        scratch = A__object_getPanelDataOffset + 1;
        *checkedIndex = lookup.checkedIndex;

        if (owner != alliance) {
            return (AllianceEdge){column, alliance, scratch, owner, alliance};
        }

        column += step;
    }
}

AllianceEdge find_alliance_edge_column(u32 row, u32 alliance, u32 flip) {
    u32 checkedIndex = 0;
    return scan_alliance_row(row, alliance, flip, &checkedIndex);
}

/* battle_findAllianceEdgeColumn(r0 = row, r1 = alliance, r2 = flip) -> r0 = column */
Next battle_findAllianceEdgeColumn(void) {
    u32 checkedIndex = R3;
    AllianceEdge edge = scan_alliance_row(R0, R1, R2, &checkedIndex);
    R0 = edge.column;
    R1 = edge.r1;
    R3 = checkedIndex;
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelsInFront_800D58C ── */
u32 find_panel_x_away_from_enemies(BattleObject *battle_object, BattleObject *battle_object_addr);
FrontDirection front_direction_of(BattleObject *obj);
OtherAlliancePanels scan_column_panels(u32 panel_x, u32 alliance, u32 *checked_index);
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* Where the scan ended, and the leftover value of the last check made. */

/* Scans panel columns from a starting column along the object's front direction.
 * Stops at the first column that has adjacent panels of the other alliance, or
 * with the failed validity check's result once the scan steps off the field.
 * checked_index is set from the last count_column_panels_of_other_alliance call; it stays as it is when there is none. */
PanelScan scan_panels_in_front_with_checked_index(BattleObject *object, u32 *checked_index) {
    u32 panel_x = find_panel_x_away_from_enemies(object, object);
    u32 alliance = object->Alliance;
    u32 direction = front_direction_of(object).facing_multiplier;

    for (;;) {
        /* Stop here if this column borders panels of the other alliance. */
        OtherAlliancePanels others = scan_column_panels(panel_x, alliance, checked_index);
        if (others.count != 0) {
            return (PanelScan){panel_x, others.last_r1};
        }

        panel_x += direction;

        /* Stop once the next column is off the field (row 1 is used for the check). */
        PanelOnGrid check = panel_on_grid(panel_x, 1);
        if (check.valid == 0) {
            return (PanelScan){check.valid, check.row};
        }
    }
}

/* The same for callers that do not need checked_index. */
PanelScan scan_panels_in_front(BattleObject *object) {
    u32 checked_index = 0;
    return scan_panels_in_front_with_checked_index(object, &checked_index);
}

/* Entry point: r5 = object, returns the scanned panel column in r0.
 * r1 is left by the last check, as in the original. */
Next battle_scanPanelsInFront_800D58C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    PanelScan scan = scan_panels_in_front_with_checked_index(G(BattleObject, R5), &R3);
    R0 = scan.column;
    R1 = scan.leftover_row;
    /* register form: restores r4/r6/r7 that the original pops back from the
     * stack, since the callees may leave other values in them */
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_findPanelXAwayFromEnemies ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel_battle_findPanelXAwayFromEnemies(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance);
/* generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 calls its typed function count_column_panels_of_other_alliance directly (C values, no guest registers) */
static inline u32 call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 panel_x, u32 alliance) {
    return count_column_panels_of_other_alliance(panel_x, alliance).count;
}

/* Scan from the object's panel column in its facing direction, stepping away from
 * enemies, and return the first column where the next panel is valid and has no
 * adjacent panels of another alliance. If the scan leaves the valid grid, reset to the
 * object's own column and search the opposite way. */
u32 find_panel_x_away_from_enemies(BattleObject *battle_object, BattleObject *battle_object_addr) {
    u32 panel_x = battle_object->PanelX;
    u32 alliance = battle_object->Alliance;
    u32 step = 0u - call_object_getFrontDirection(battle_object_addr);

    for (;;) {
        if (call_object_isValidPanel_battle_findPanelXAwayFromEnemies(panel_x, 1)) {
            /* Invalid panel: restart from the object's column, searching the other way. */
            panel_x = battle_object->PanelX;
            step = call_object_getFrontDirection(battle_object_addr);
            continue;
        }

        /* A panel with no adjacent panels of another alliance is the answer. */
        if (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(panel_x, alliance) == 0) {
            return panel_x;
        }

        panel_x += step;
    }
}

/* battle_findPanelXAwayFromEnemies(battle object) -> panel X */
Next battle_findPanelXAwayFromEnemies(void) {
    R0 = find_panel_x_away_from_enemies(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_countAdjacentPanelsOfOtherAlliance_800D5F0 ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

#define FIRST_PANEL_ROW 1
#define LAST_PANEL_ROW  3

/* Count the panels in one column (rows 1-3) that do not belong to `alliance`.
 * `checked_index` receives the index the last panel lookup range-checked. */
OtherAlliancePanels scan_column_panels(u32 panel_x, u32 alliance, u32 *checked_index) {
    OtherAlliancePanels result = {0, 0};

    for (s32 panel_y = FIRST_PANEL_ROW; panel_y <= LAST_PANEL_ROW; panel_y++) {
        PanelDataLookup lookup = panel_data_lookup(panel_x, panel_y);
        result.last_r1 = lookup.auxValue;
        *checked_index = lookup.checkedIndex;

        if (lookup.panelData != NULL) { /* NULL: off the grid */
            u32 owner = lookup.panelData->Alliance;
            result.last_r1 = owner;
            if (owner != alliance) {
                result.count++;
            }
        }
    }
    return result;
}

/* Count the panels in one column (rows 1-3) that do not belong to `alliance`. */
OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance) {
    u32 checked_index;
    return scan_column_panels(panel_x, alliance, &checked_index);
}

/* battle_countAdjacentPanelsOfOtherAlliance_800D5F0(r0 = panel x, r1 = alliance) -> r0 = count */
Next battle_countAdjacentPanelsOfOtherAlliance_800D5F0(void) {
    u32 checked_index;
    OtherAlliancePanels result = scan_column_panels(R0, R1, &checked_index);
    R0 = result.count;
    R1 = result.last_r1;
    R3 = checked_index;
    RETURN_TO_CALLER();
}

/* ── object_checkPanelTypeMatchesValue_800D618 ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* Check whether the panel has the requested status, excluding a status equal to its alliance.
 * checkedIndex receives the index that the panel lookup last range-checked. */
PanelTypeCheck check_panel_type(u32 panelX, u32 panelY, u32 wantedType, u32 *checkedIndex) {
    PanelDataLookup lookup = panel_data_lookup(panelX, panelY);
    PanelTypeCheck result = {0};
    PanelData *panel = lookup.panelData;

    *checkedIndex = lookup.checkedIndex;

    if (panel == NULL) {
        /* Off the grid: what the lookup's trampoline leaves behind is passed on. */
        result.statusOrVariant = lookup.auxValue;
        result.alliance = A__object_getPanelDataOffset + 1;
        return result;
    }

    result.statusOrVariant = panel->StatusOrVariant;
    result.alliance = panel->Alliance;

    result.compareLeft = result.statusOrVariant;
    result.compareRight = result.alliance;
    if (result.statusOrVariant == result.alliance) {
        return result;
    }

    result.compareRight = wantedType;
    if (result.statusOrVariant == wantedType) {
        result.matches = 1;
    }

    return result;
}

/* Check the requested panel status, excluding statuses equal to the alliance. */
PanelTypeCheck check_panel_type_matches_value(u32 panelX, u32 panelY, u32 wantedType) {
    u32 checkedIndex;

    return check_panel_type(panelX, panelY, wantedType, &checkedIndex);
}

Next object_checkPanelTypeMatchesValue_800D618(void) {
    u32 checkedIndex;
    PanelTypeCheck check = check_panel_type(R0, R1, R2, &checkedIndex);
    R0 = check.matches;
    R2 = check.alliance;
    R3 = checkedIndex;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelGroupNeighborhoodAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelGroupCheck check_panel_group_alliance(u32 group, u32 alliance);
/* generated wrapper: battle_checkPanelGroupAlliance calls its typed function check_panel_group_alliance directly (C values, no guest registers) */
static inline u32 call_battle_checkPanelGroupAlliance(u32 group, u32 alliance) {
    return check_panel_group_alliance(group, alliance).matched;
}

/* One entry of the panel group table, layout as this function uses it:
 * 8 bytes per group, the first being the group's alliance. */
typedef struct {
    u8 Alliance;
    u8 pad_01[7];
} PanelGroupEntry;

/* Returns 0 when the group belongs to `alliance` and both neighbouring groups
 * (group - 1 and group + 1) pass battle_checkPanelGroupAlliance, else 1. */
static u32 check_panel_group_neighborhood_alliance(u32 group, u32 alliance) {
    PanelGroupEntry *entries = (PanelGroupEntry *)unk_2034010;

    if (entries[group].Alliance != alliance) {
        return 1;
    }
    if (call_battle_checkPanelGroupAlliance(group - 1, alliance) != 0) {
        return 1;
    }
    if (call_battle_checkPanelGroupAlliance(group + 1, alliance) != 0) {
        return 1;
    }
    return 0;
}

/* battle_checkPanelGroupNeighborhoodAlliance(r0 = group, r1 = alliance) -> r0 */
Next battle_checkPanelGroupNeighborhoodAlliance(void) {
    R0 = check_panel_group_neighborhood_alliance(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_800D668 ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelTypeCheck check_panel_type_matches_value(u32 panelX, u32 panelY, u32 wantedType);
PanelGroupCheck check_panel_group_alliance(u32 group, u32 alliance);

/* One 8-byte entry per panel column in unk_2034010, layout as this function uses it. */
typedef struct {
    u8 alliance;
    u8 pad_01[7];
} PanelColumnRecord_sub_800D668;

/* The search's answer, plus the values the last check left behind for the caller. */

/* Searches the row on both sides of `column`: first to the right, then to the left.
 * If the record of the starting column does not hold `alliance`, returns found = 1 at once.
 * Each step checks that the panel is on the grid, then that its type matches `alliance`
 * (either failing or matching respectively ends that sweep), then the column's three panels
 * (all matching returns found = 1).
 * Returns found = 0 when both sweeps end without that. */
RowScan_sub_800D668 scan_row_for_alliance(u32 column, u32 row, u32 alliance) {
    const PanelColumnRecord_sub_800D668 *records = (const PanelColumnRecord_sub_800D668 *)unk_2034010;
    u32 columnAlliance = records[column].alliance;
    RowScan_sub_800D668 scan = {1, row, alliance, columnAlliance, columnAlliance, alliance};
    u32 step = 1;
    bool reversed = false;

    if (columnAlliance != alliance) {
        return scan;
    }

    for (;;) {
        u32 pos = column;
        for (;;) {
            pos += step;

            PanelOnGrid onGrid = panel_on_grid(pos, row);
            scan.detail = onGrid.row;
            scan.compareLeft = onGrid.compared;
            scan.compareRight = onGrid.limit;
            if (!onGrid.valid) {
                break;
            }

            PanelTypeCheck typed = check_panel_type_matches_value(pos, row, alliance);
            scan.detail = typed.statusOrVariant;
            scan.alliance = typed.alliance;
            scan.compareLeft = typed.compareLeft;
            scan.compareRight = typed.compareRight;
            if (typed.matches) {
                break;
            }

            PanelGroupCheck group;
            group = check_panel_group_alliance(pos, alliance);
            scan.detail = group.last_compared;
            scan.alliance = group.lookup_value;
            scan.lookup_position = group.lookup_position;
            scan.compareLeft = group.cmp_lhs;
            scan.compareRight = group.cmp_rhs;
            if (group.matched) {
                return scan;
            }
        }

        if (reversed) {
            scan.found = 0;
            return scan;
        }

        step = -step; /* second sweep goes the other way */
        reversed = true;
    }
}

PanelScanResult_sub_800D668 search_row_for_panel(u32 start, u32 context, u32 wanted) {
    RowScan_sub_800D668 scan = scan_row_for_alliance(start, context, wanted);
    return (PanelScanResult_sub_800D668){scan.found, scan.lookup_position, scan.compareLeft, scan.compareRight};
}

/* sub_800D668(r0 = column, r1 = row, r2 = alliance) -> r0 */
Next sub_800D668(void) {
    RowScan_sub_800D668 scan = scan_row_for_alliance(R0, R1, R2);
    R0 = scan.found;
    R1 = scan.detail;
    R2 = scan.alliance;
    R3 = scan.lookup_position;
    SET_FLAGS_CMP(scan.compareLeft, scan.compareRight);
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelGroupAlliance ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* battle_checkPanelGroupAlliance: 0800D6CC-0800D700 THUMB, bn6f object.s:4488
 *
 * Returns 1 if the alliance recorded for `group` in unk_2034010 (8-byte entries)
 * equals `alliance`, and the panels at panel X `group`, panel Y 1..3, all belong
 * to it. Otherwise returns 0.
 */

enum { GROUP_ENTRY_SIZE = 8, FIRST_PANEL_Y = 1, LAST_PANEL_Y = 3 };

#define SIGN_BIT         0x80000000u
#define LARGEST_POSITIVE 0x7FFFFFFFu
#define ALL_BITS_SET     0xFFFFFFFFu

/* One entry of unk_2034010, layout as this function uses it. */
typedef struct {
    u8 Alliance;
    u8 pad_01[GROUP_ENTRY_SIZE - 1];
} PanelGroupEntry_battle_checkPanelGroupAlliance;

/* The fields are given in the order PanelGroupCheck declares them. */
static PanelGroupCheck make_result(u32 matched, u32 last_compared, u32 lookup_value, u32 lookup_position, u32 lhs,
                                   u32 rhs) {
    PanelGroupCheck out = {matched, last_compared, lookup_value, lookup_position, lhs, rhs, lhs - rhs};
    return out;
}

/* Operands whose subtraction (lhs - rhs) gives the requested carry and overflow. */
static void flag_operands_for_cv(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry) {
        *lhs = overflow ? SIGN_BIT : 1u;
        *rhs = overflow ? 1u : 0u;
    } else {
        *lhs = overflow ? LARGEST_POSITIVE : 0u;
        *rhs = overflow ? ALL_BITS_SET : 1u;
    }
}

PanelGroupCheck check_panel_group_alliance(u32 group, u32 alliance) {
    u32 table_offset = GROUP_ENTRY_SIZE * group;
    const PanelGroupEntry_battle_checkPanelGroupAlliance *entry =
        &((const PanelGroupEntry_battle_checkPanelGroupAlliance *)unk_2034010)[group];
    u32 group_alliance = entry->Alliance;

    /* The table offset and entry address are handed back until a panel lookup runs. */
    u32 lookup_value = table_offset;
    u32 lookup_position = (uintptr_t)entry;

    /* Group's alliance must match the requested one. */
    if (group_alliance != alliance) {
        return make_result(0, alliance, lookup_value, lookup_position, group_alliance, alliance);
    }

    for (u32 panel_y = FIRST_PANEL_Y; panel_y <= LAST_PANEL_Y; panel_y++) {
        PanelDataLookup lookup = panel_data_lookup(group, panel_y);
        lookup_value = A__object_getPanelDataOffset + 1;
        lookup_position = lookup.checkedIndex;

        if (lookup.panelData == NULL) {
            /* No panel here: carry and overflow stay as the lookup's addition left them. */
            u32 sum = lookup.flagLhs + lookup.flagRhs;
            bool carry = sum < lookup.flagLhs;
            bool overflow = (~(lookup.flagLhs ^ lookup.flagRhs) & (lookup.flagLhs ^ sum)) >> 31;
            PanelGroupCheck out = make_result(0, lookup.auxValue, lookup_value, lookup_position, 0, 0);
            flag_operands_for_cv(carry, overflow, &out.cmp_lhs, &out.cmp_rhs);
            out.nz_result = 0;
            return out;
        }

        u32 panel_alliance = lookup.panelData->Alliance;
        if (panel_alliance != group_alliance) {
            return make_result(0, panel_alliance, lookup_value, lookup_position, panel_alliance, group_alliance);
        }
    }

    /* All three matched. The last compare was the loop counter passing the last panel. */
    return make_result(1, group_alliance, lookup_value, lookup_position, LAST_PANEL_Y + 1, LAST_PANEL_Y);
}

Next battle_checkPanelGroupAlliance(void) {
    PanelGroupCheck out = check_panel_group_alliance(R0, R1);
    R0 = out.matched;
    R2 = out.lookup_value;
    R3 = out.lookup_position;
    RETURN_TO_CALLER();
}

/* ── object_countPanelEntriesWithByte3 ── */
typedef struct {
    u8 pad_00[3];
    u8 unk_03;
} PanelDataRecord;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panelData;
} call_object_getPanelDataOffset_result_object_countPanelEntriesWithByte3;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_countPanelEntriesWithByte3
call_object_getPanelDataOffset_object_countPanelEntriesWithByte3(u32 r0, u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_countPanelEntriesWithByte3){lookup.panelData};
}

enum { FIRST_PANEL_ROW_object_countPanelEntriesWithByte3 = 1, LAST_PANEL_ROW_object_countPanelEntriesWithByte3 = 3 };

/* Panel data, layout as this function uses it. */

/* Count the panels in one column (rows 1 to 3) whose data byte unk_03 equals target. */
static u32 count_panel_entries_with_byte3(u32 panelX, u32 target) {
    u32 count = 0;
    for (u32 panelY = FIRST_PANEL_ROW_object_countPanelEntriesWithByte3;
         panelY <= LAST_PANEL_ROW_object_countPanelEntriesWithByte3; panelY++) {
        /* the panel data address is only known as a number */
        const PanelDataRecord *panel =
            (PanelDataRecord *)call_object_getPanelDataOffset_object_countPanelEntriesWithByte3(panelX, panelY)
                .panelData;
        if (panel->unk_03 == target) {
            count++;
        }
    }
    return count;
}

/* object_countPanelEntriesWithByte3(r0 = panel column, r1 = target) -> r0 = match count */
Next object_countPanelEntriesWithByte3(void) {
    R0 = count_panel_entries_with_byte3(R0, R1);
    RETURN_TO_CALLER();
}
