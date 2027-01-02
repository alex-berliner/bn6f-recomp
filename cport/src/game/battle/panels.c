/*
 * battle/panels.c
 * The panel grid: build, draw, types, cracks, ownership and highlights.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_buildPanelGridAndInitPairTable_800BF88 ── */
/* Named constants of the panel setup. */
enum {
    PANEL_CONTROL_WORD = 0x8C,        /* value written to the panel control word (byte_203CB04) */
    PANEL_TABLE_ENTRIES = 6,          /* number of two-byte panel slots */
    PANEL_ENTRY_SIZE_sub_800BF88 = 2, /* bytes per panel slot */
    PANEL_TABLE_FIRST_BYTE = 2,       /* byte offset in byte_2036740 of the first slot's first byte */
    PANEL_INDEX_HIGH = 14             /* index of the first slot; the others count down from here */
};

void build_battle_panels(u32 arg0, u32 col_mask);

/* Calls the panel grid builder, writes the control word, and sets up the
 * six-entry panel table at byte_2036740: each entry's first byte is cleared,
 * then each second byte gets a descending index, starting at PANEL_INDEX_HIGH. */
void init_player_panel_tables(u32 grid_arg, u32 column_mask) {
    /* The builder's last two arguments are not inputs of this setup. */
    build_battle_panels(grid_arg, column_mask);

    byte_203CB04 = PANEL_CONTROL_WORD;

    for (u32 i = 0; i < PANEL_TABLE_ENTRIES; i++) {
        byte_2036740[PANEL_TABLE_FIRST_BYTE + i * PANEL_ENTRY_SIZE_sub_800BF88] = 0;
    }
    for (u32 i = 0; i < PANEL_TABLE_ENTRIES; i++) {
        byte_2036740[PANEL_TABLE_FIRST_BYTE + i * PANEL_ENTRY_SIZE_sub_800BF88 + 1] = PANEL_INDEX_HIGH - i;
    }
}

/* Entry point: passes the arguments on to the table setup. */
Next battle_buildPanelGridAndInitPairTable_800BF88(void) {
    init_player_panel_tables(R0, R1);
    RETURN_TO_CALLER();
}

/* ── panel_800BFC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline u32 call_battle_isPaused(void) {
    return query_battle_paused().paused;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

void process_battle_panels(void);

void panel_object_update(u32 panelX, u32 panelY, Rec_finish_countdown_obj *obj);

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_panel_800BFC4(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define PANEL_TYPE_PARAMETERIZED 3    /* panel type whose parameters are refreshed each frame */
#define PANEL_ANIM_TIMER_PERIOD  0x8C /* reload value of the shared panel timer */
#define FIELD_FIRST_ROW          1
#define FIELD_LAST_ROW           3
#define FIELD_FIRST_COL          1
#define FIELD_LAST_COL           6
#define HIDDEN_BORDER_COLUMNS    2 /* off-field panel entries between two rows */

/* Per-frame update of the battle field panels.
 * Skipped while the battle is paused or time is stopped. Otherwise runs the
 * global panel update, ticks the shared panel timer (reloading it at zero),
 * then updates every visible panel (rows 1..3, columns 1..6) and refreshes its
 * stored panel parameters (only type-3 panels have any; others get 0). */
void update_battle_panels(void) {
    if (call_battle_isPaused() != 0) {
        return;
    }
    if (!call_battle_isTimeStop()) { /* time stop active */
        return;
    }

    process_battle_panels();

    if (--byte_203CB04 == 0) {
        byte_203CB04 = PANEL_ANIM_TIMER_PERIOD;
    }

    PanelData *panel = &ePanelData1_1;
    for (u32 row = FIELD_FIRST_ROW; row <= FIELD_LAST_ROW; row++) {
        for (u32 col = FIELD_FIRST_COL; col <= FIELD_LAST_COL; col++) {
            panel_object_update(col, row, (Rec_finish_countdown_obj *)panel);

            u32 params = 0;
            if (panel->Type == PANEL_TYPE_PARAMETERIZED) {
                params = call_object_getPanelParameters_panel_800BFC4(col, row);
            }
            panel->CrackedPanelFlags = params;

            panel++;
        }
        /* skip the hidden border columns between rows */
        panel += HIDDEN_BORDER_COLUMNS;
    }
}

/* panel_800BFC4(r6, r10 = battle context);
 * r4, r5, r6, r7 end as they were on entry. */
Next panel_800BFC4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_battle_panels();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_erasePanelRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

#define PANEL_COLUMNS_PER_SIDE 8 /* entries per player side in byte_800C182 */
#define PANEL_ROW_TILE_HEIGHT  3 /* tile rows per battle panel */
#define PANEL_FIELD_TOP_TILE   6 /* tile row of panel row 0 */
#define PANEL_STRIP_WIDTH      5 /* tiles wide */
#define PANEL_STRIP_HEIGHT     1 /* tiles tall */
#define PANEL_TILE_BLOCK       2 /* 32x32 tile block holding the panels */

/* Blank the 5x1 tile strip of the panel at (panel_x, panel_y) on the battle background.
 * The tile column is looked up per player side, so the field is mirrored for side 1. */
static void erase_panel_row(u32 panel_x, u32 panel_y) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 player_side = battle_state->PlayerSide;

    u32 tile_x = byte_800C182[player_side * PANEL_COLUMNS_PER_SIDE + panel_x];
    u32 tile_y = panel_y * PANEL_ROW_TILE_HEIGHT + PANEL_FIELD_TOP_TILE;

    /* byte_800C178 is all zeroes: blank tile ids */
    call_CopyBackgroundTiles(tile_x, tile_y, PANEL_TILE_BLOCK, A_byte_800C178, PANEL_STRIP_WIDTH, PANEL_STRIP_HEIGHT);
}

/* battle_erasePanelRow(r0 = panel x, r1 = panel y); r3 is left as CopyBackgroundTiles leaves it */
Next battle_erasePanelRow(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    erase_panel_row(R0, R1);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── panelObject_update_800C380 ── */
u32 pick_battle_mode_duration(void);
void update_panel_parameters(u32 panel_x, u32 panel_y);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_type3_kind7(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, u32 damage);

enum {
    /* panel types this update acts on */
    UPDATE_TYPE_NONE = 0,
    UPDATE_TYPE_BROKEN = 1,
    UPDATE_TYPE_NORMAL = 2,
    UPDATE_TYPE_CRACKED = 3,
    UPDATE_TYPE_SPAWNER = 8,
    UPDATE_TYPE_TIMED_9 = 9,
    UPDATE_TYPE_TIMED_10 = 10,
    UPDATE_TYPE_TIMED_11 = 11,
    UPDATE_TYPE_TIMED_12 = 12,

    TYPE_TIMER_FRAMES = 0x708,
    BLINK_WARNING_FRAMES = 60,

    /* bits of the cracked-panel flags word */
    CRACKED_PANEL_TRIGGER_MASK = 0xF800000,
    CRACKED_PANEL_HOLD_FLAG = 0x100000,
    /* panel parameter bits that keep a cracked panel from breaking */
    PANEL_BREAK_BLOCK_MASK = 0xF880080,
    PANEL_BREAK_SOUND = 0x97,

    /* when and how the spawner panel creates its object */
    PLAYER_SIDE_LAST_COLUMN = 3,
    PLAYER_SIDE_SPAWN_FRAME = 0x8C,
    ENEMY_SIDE_SPAWN_FRAME = 0x46,
    SPAWN_OBJECT_PARAMS = 0x28,
    SPAWN_OBJECT_DAMAGE = 0x32
};

/* Shown panel type during a countdown: stays `type` above the warning time,
 * then alternates with the normal type (on bit 1 of the counter) to blink. */
static u8 blink_value(s32 remaining, u8 type) {
    if (remaining > BLINK_WARNING_FRAMES) {
        return type;
    }
    if ((remaining >> 1) & 1) {
        return UPDATE_TYPE_NORMAL;
    }
    return type;
}

/* The broken panel is repaired: make it normal, refresh its parameters and restart the short timer. */
static void finish_countdown(Rec_finish_countdown_obj *obj, u32 panelX, u32 panelY) {
    PanelData *panel = (PanelData *)obj;

    panel->Type = UPDATE_TYPE_NORMAL;
    update_panel_parameters(panelX, panelY);
    obj->unk_0E = pick_battle_mode_duration();
}

/* Per-frame update of one battle panel, a state machine on its type. */
void panel_object_update(u32 panelX, u32 panelY, Rec_finish_countdown_obj *obj) {
    PanelData *panel = (PanelData *)obj;
    s32 remaining;

    switch (panel->Type) {
    case UPDATE_TYPE_NONE:
        break;

    case UPDATE_TYPE_BROKEN:
        /* Counting down the short timer, blinking near the end */
        panel->TypeTimer = TYPE_TIMER_FRAMES;
        remaining = obj->unk_0E - 1;
        obj->unk_0E = remaining;
        if (remaining == 0) {
            finish_countdown(obj, panelX, panelY);
        } else {
            panel->CachedType = blink_value(remaining, UPDATE_TYPE_BROKEN);
        }
        break;

    case UPDATE_TYPE_CRACKED: {
        /* Break the panel once its flags call for it and nothing blocks it */
        u32 crackFlags;

        obj->unk_0E = pick_battle_mode_duration();
        panel->TypeTimer = TYPE_TIMER_FRAMES;
        crackFlags = panel->CrackedPanelFlags;
        if ((crackFlags & CRACKED_PANEL_TRIGGER_MASK) == 0) {
            break;
        }
        if (crackFlags & CRACKED_PANEL_HOLD_FLAG) {
            break;
        }
        if (find_panel_parameters(panelX, panelY).flags & PANEL_BREAK_BLOCK_MASK) {
            break;
        }
        panel->Type = UPDATE_TYPE_BROKEN;
        update_panel_parameters(panelX, panelY);
        obj->unk_0E = pick_battle_mode_duration();
        /* this update gives the sound routine no second argument of its own */
        play_sound_effect(PANEL_BREAK_SOUND, 0);
        break;
    }

    case UPDATE_TYPE_SPAWNER: {
        /* Spawn an object when the global counter hits this side's frame */
        u32 counter;
        u32 spawnFrame;

        obj->unk_0E = pick_battle_mode_duration();
        panel->TypeTimer = TYPE_TIMER_FRAMES;
        counter = byte_203CB04;
        spawnFrame = obj->unk_0A <= PLAYER_SIDE_LAST_COLUMN ? PLAYER_SIDE_SPAWN_FRAME : ENEMY_SIDE_SPAWN_FRAME;
        if (counter == spawnFrame) {
            spawn_type3_kind7(obj->unk_0A, obj->unk_0B, 0, 0, SPAWN_OBJECT_PARAMS, SPAWN_OBJECT_DAMAGE);
        }
        break;
    }

    case UPDATE_TYPE_TIMED_9:
    case UPDATE_TYPE_TIMED_10:
    case UPDATE_TYPE_TIMED_11:
    case UPDATE_TYPE_TIMED_12:
        /* Long type timer, blinking near the end */
        obj->unk_0E = pick_battle_mode_duration();
        remaining = panel->TypeTimer - 1;
        panel->TypeTimer = remaining;
        if (remaining == 0) {
            panel->Type = UPDATE_TYPE_NORMAL;
            update_panel_parameters(panelX, panelY);
            panel->TypeTimer = TYPE_TIMER_FRAMES;
        } else {
            panel->CachedType = blink_value(remaining, panel->Type);
        }
        break;

    default:
        /* Any other type: just reset both timers */
        obj->unk_0E = pick_battle_mode_duration();
        panel->TypeTimer = TYPE_TIMER_FRAMES;
        break;
    }
}

/* panelObject_update_800C380(r0 = panel x, r1 = panel y, r6, r7 = object)
 * The original pushes/pops r4-r7; callees clobber them, so restore here. */
Next panelObject_update_800C380(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    panel_object_update(R0, R1, G(Rec_finish_countdown_obj, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_panelGridFinalizeOrPickDimension_800C488 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

/* Durations, apparently in frames, that callers keep as a halfword. */
enum { PANEL_DURATION_MODE_1 = 480, PANEL_DURATION_OTHER_MODES = 600 };

/* The panel duration depends on the battle mode: mode 1 has the shorter one. */
u32 pick_battle_mode_duration(void) {
    if (call_GetBattleMode() == 1) {
        return PANEL_DURATION_MODE_1;
    }
    return PANEL_DURATION_OTHER_MODES;
}

/* battle_panelGridFinalizeOrPickDimension_800C488() -> r1; r0, r2 and r3 are preserved */
Next battle_panelGridFinalizeOrPickDimension_800C488(void) {
    /* the call overwrites r0 (and may use r2/r3), but callers expect them unchanged */
    u32 savedR0 = R0, savedR2 = R2, savedR3 = R3;
    R1 = pick_battle_mode_duration();
    R0 = savedR0;
    R2 = savedR2;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── battle_buildPlayerPanelGrid_800C4BC ── */
u32 table12_record_address(u32 index);
/* generated wrapper: getTable12Record_800D730_800C6D6 calls its typed function table12_record_address directly (C values, no guest registers) */
static inline u32 *call_get_table12_record(u32 arg0) {
    return G(u32, table12_record_address(arg0));
}

u32 battle_panel_entry_address(u32 panel_index);
/* generated wrapper: battle_getPanelEntry_800C8C2 calls its typed function battle_panel_entry_address directly (C values, no guest registers) */
static inline u32 call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(u32 index) {
    return battle_panel_entry_address(index);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill(u32 ptr, u32 bytes) {
    zero_fill_by_word(ptr, bytes);
}

u32 panel_data_ptr(u32 column, u32 row);
/* generated wrapper: battle_getPanelDataPtr_800C6E0 calls its typed function panel_data_ptr directly (C values, no guest registers) */
static inline Rec_ePanelData *call_get_panel_data_ptr(u32 col, u32 row) {
    return G(Rec_ePanelData, panel_data_ptr(col, row));
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_is_valid_panel(u32 col, u32 row) {
    return panel_on_grid(col, row).valid;
}

u32 pick_battle_mode_duration(void);
/* generated wrapper: battle_panelGridFinalizeOrPickDimension_800C488 calls its typed function pick_battle_mode_duration directly (C values, no guest registers) */
static inline u32 call_compute_panel_attr(void) {
    return pick_battle_mode_duration();
}

void encode_panel_runs(void);
/* generated wrapper: battle_encodePanelRuns calls its typed function encode_panel_runs directly (C values, no guest registers) */
static inline void call_finalize_panels(void) {
    encode_panel_runs();
}

enum {
    GRID_COLUMNS = 8, /* includes the two edge columns */
    GRID_ROWS = 5,    /* includes the two edge rows */
    FIRST_INTERIOR_COLUMN = 1,
    LAST_INTERIOR_COLUMN = 6,
    EDGE_COLUMN_FLAG = 0xFF, /* column flag of the two edge columns */
    HP_NIBBLE_BITS = 4,
    HP_NIBBLE_MASK = 0xF,
    PANEL_UNK_12_INITIAL = 0x708
};

/* Per-column entry of the battle panel array; layout as this function uses it. */
typedef struct PanelColumnEntry {
    u8 Active;
    u8 pad_01[7];
} PanelColumnEntry;

/* Fields of a panel-data entry that lie in the gaps of Rec_ePanelData; layout as this function uses it. */
typedef struct PanelGridEntry {
    u8 pad_00[2];
    u8 Hp;
    u8 ColumnFlag_03;
    u8 ColumnFlag_04;
    u8 pad_05[9];
    u16 ModeDuration;
    u8 pad_10[2];
    u16 unk_12;
    u8 pad_14[12];
} PanelGridEntry;

/*
 * Build the 5×8 battle-panel grid and per-column entry flags for the
 * player's side.
 *
 *   record_index – table12 record holding 4-bit HP nibbles per grid cell.
 *   col_mask     – one bit per interior column (1..6) indicating an active panel.
 *
 * After populating ePanelData, calls battle_encodePanelRuns which finalises the
 * grid state.
 */
void build_battle_panels(u32 record_index, u32 col_mask) {
    /* Retrieve the table12 record that stores per-panel HP nibbles */
    u32 *record = call_get_table12_record(record_index);
    PanelColumnEntry *columns = (PanelColumnEntry *)unk_2034010;

    /* Zero the player panel-entry array, one entry per column */
    call_zero_fill(call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(0),
                   GRID_COLUMNS * sizeof(PanelColumnEntry));

    /* Interior columns get their mask bit, edge columns are marked as not
       player-occupied. */
    call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(0);
    for (int col = 0; col < GRID_COLUMNS; col++) {
        u32 active = EDGE_COLUMN_FLAG;
        if (col >= FIRST_INTERIOR_COLUMN && col <= LAST_INTERIOR_COLUMN) {
            active = (col_mask >> (col - FIRST_INTERIOR_COLUMN)) & 1;
        }
        columns[col].Active = active;
    }

    /* Zero the entire panel-data grid */
    call_zero_fill(A_ePanelData, GRID_ROWS * GRID_COLUMNS * sizeof(Rec_ePanelData));

    /* Populate each panel-data entry */
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLUMNS; col++) {
            Rec_ePanelData *panel = call_get_panel_data_ptr(col, row);
            PanelGridEntry *entry = (PanelGridEntry *)panel;
            u32 cell = row * GRID_COLUMNS + col;

            /* walkability / obstacle flag */
            panel->unk_00 = byte_800C590[cell];

            /* 4-bit HP value from the table record, only for panels on the field */
            u32 hp = 0;
            if (call_is_valid_panel(col, row)) {
                u32 row_nibbles = record[row - 1];
                hp = (row_nibbles >> ((col - FIRST_INTERIOR_COLUMN) * HP_NIBBLE_BITS)) & HP_NIBBLE_MASK;
            }
            entry->Hp = hp;
            panel->unk_06 = hp;

            /* the column's active flag */
            call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(col);
            u8 active = columns[col].Active;
            entry->ColumnFlag_03 = active;
            entry->ColumnFlag_04 = active;
            panel->unk_07 = active;

            /* secondary tile property */
            panel->unk_0C = byte_800C5B8[cell];

            /* grid coordinates */
            panel->unk_0A = col;
            panel->unk_0B = row;

            /* duration picked from the battle mode */
            entry->ModeDuration = call_compute_panel_attr();

            entry->unk_12 = PANEL_UNK_12_INITIAL;
        }
    }

    /* Finalise the grid */
    call_finalize_panels();
}

/* battle_buildPlayerPanelGrid_800C4BC(r0 = table arg, r1 = column bitmask, r2/r3 = passthrough to battle_encodePanelRuns) */
Next battle_buildPlayerPanelGrid_800C4BC(void) {
    build_battle_panels(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_encodePanelRuns ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MatchRun count_matching_run(u32 start, u32 step);
typedef struct {
    u32 count;
    u32 shared_byte;
} call_countMatchingRun_800C84A_result;
/* generated wrapper: countMatchingRun_800C84A calls its typed function count_matching_run directly (C values, no guest registers) */
static inline call_countMatchingRun_800C84A_result call_countMatchingRun_800C84A(u32 start, u32 step) {
    MatchRun result = count_matching_run(start, step);
    return (call_countMatchingRun_800C84A_result){result.count, result.shared_byte};
}

/* Layout of one entry in battlePanelRuns */
#define PANEL_RUN_LIST_END 0xFF

#define FIRST_PANEL_COLUMN 1
#define LAST_PANEL_COLUMN  6

/* Split the panel columns into runs of matching panels, taking one run at a
 * time alternately from the left and right edges until the edges meet. */
void encode_panel_runs(void) {
    Rec_battlePanelRuns *entry = battlePanelRuns;
    s32 left = FIRST_PANEL_COLUMN;
    s32 right = LAST_PANEL_COLUMN;
    s32 step = 1; /* +1: scanning from the left, -1: from the right */

    while (left < right) {
        s32 *edge = (step == 1) ? &left : &right;
        s32 start = *edge;
        call_countMatchingRun_800C84A_result run = call_countMatchingRun_800C84A(start, step);
        u32 length = run.count;

        entry->unk_02 = length;
        entry->unk_03 = run.shared_byte;
        entry->unk_00 = (length - 1) * step + start;
        entry->unk_01 = -step;

        /* move this edge past the run, then switch sides */
        *edge = *edge + length * step;
        step = -step;
        entry += 1;
    }

    entry->unk_00 = PANEL_RUN_LIST_END;
}

Next battle_encodePanelRuns(void) {
    encode_panel_runs();
    RETURN_TO_CALLER();
}

/* ── getTable12Record_800D730_800C6D6 ── */
/* Table 12 record size in bytes. */
#define TABLE12_RECORD_SIZE 0xC

/* Returns the address of record `index` in the table at byte_800D730. */
u32 table12_record_address(u32 index) {
    return A_byte_800D730 + index * TABLE12_RECORD_SIZE;
}

/* getTable12Record_800D730_800C6D6(r0 = index) -> r0 = record address.
 * Clobbers r1 only. Flags are not part of the contract, so none are set. */
Next getTable12Record_800D730_800C6D6(void) {
    R0 = table12_record_address(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPanelDataPtr_800C6E0 ── */
/* Battle panel grid: each row holds 8 panel entries, and each entry in ePanelData is 0x20 bytes. */
enum {
    PANEL_ROW_WIDTH = 8,
    PANEL_ENTRY_SIZE = 0x20,
};

/* battle_getPanelDataPtr_800C6E0: returns the address of the panel entry at
 * (column, row) in ePanelData. Each row is PANEL_ROW_WIDTH entries wide and each
 * entry is PANEL_ENTRY_SIZE bytes. */
u32 panel_data_ptr(u32 column, u32 row) {
    u32 panel_index = column + row * PANEL_ROW_WIDTH;
    return panel_index * PANEL_ENTRY_SIZE + A_ePanelData;
}

/* battle_getPanelDataPtr_800C6E0(r0 = column, r1 = row) -> r0 */
Next battle_getPanelDataPtr_800C6E0(void) {
    R0 = panel_data_ptr(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_countAllyPanels_800C6F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result){G(PanelData, ((u32)(uintptr_t)result.panelData))};
}

enum { FIRST_PANEL_ROW_object_countAllyPanels_800C6F0 = 1, LAST_PANEL_ROW_object_countAllyPanels_800C6F0 = 3 };

#define PANEL_BLOCKING_FLAGS 0x0F880080u

/* Scan the panels of one column. Counts the panels whose alliance differs from their
 * status/variant byte, and the subset of those with no blocking flag set, each with a
 * bitmask of the rows. The two caller values are handed back unchanged. */
PanelScanResult_object_countAllyPanels_800C6F0 scan_panel_slots(u32 column, u32 callerValueA, u32 callerValueB) {
    u32 mismatchCount = 0;
    u32 unflaggedCount = 0;
    u32 mismatchRows = 0;
    u32 unflaggedRows = 0;

    for (u32 row = FIRST_PANEL_ROW_object_countAllyPanels_800C6F0; row <= LAST_PANEL_ROW_object_countAllyPanels_800C6F0;
         row++) {
        PanelData *panel = call_object_getPanelDataOffset(column, row).panel;
        if (panel == NULL) {
            continue;
        }

        u8 alliance = panel->Alliance;
        u8 status = panel->StatusOrVariant;
        if (alliance == status) {
            continue;
        }

        mismatchCount++;
        mismatchRows |= 1u << row;

        u32 flags = panel->Flags;
        if (flags & PANEL_BLOCKING_FLAGS) {
            continue;
        }

        unflaggedCount++;
        unflaggedRows |= 1u << row;
    }

    return (PanelScanResult_object_countAllyPanels_800C6F0){mismatchCount, unflaggedCount, mismatchRows,
                                                            unflaggedRows, callerValueA,   callerValueB};
}

/* object_countAllyPanels_800C6F0(r0 = panel column) -> r0 r1 r2 r3; r4 and r7 are restored unchanged */
Next object_countAllyPanels_800C6F0(void) {
    PanelScanResult_object_countAllyPanels_800C6F0 scan = scan_panel_slots(R0, R4, R7);
    R0 = scan.mismatchCount;
    R1 = scan.unflaggedCount;
    R2 = scan.mismatchSlots;
    R3 = scan.unflaggedSlots;
    R4 = scan.keptR4;
    R7 = scan.keptR7;
    RETURN_TO_CALLER();
}

/* ── battle_updatePanels_800C746 ── */
enum {
    PANEL_COLS = 6,
    PANEL_ROWS = 3,
    PAIR_BUF_SLOTS = 8,   /* (column, row mask) pairs collected from one run */
    PANEL_RUNS_END = 0xFF /* start column that ends the run table */
};

/* Per-column record of the battle panel array, indexed by column; layout as this function uses it. */
typedef struct ColumnPanelRecord {
    u8 unk_00;
    u8 ready; /* set when the countdown expires */
    u8 mismatchCount;
    u8 unflaggedCount;
    u8 mismatchSlots;  /* row mask */
    u8 unflaggedSlots; /* row mask */
    u16 timer;         /* countdown */
} ColumnPanelRecord;

PanelScanResult_object_countAllyPanels_800C6F0 scan_panel_slots(u32 object, u32 keptR4, u32 keptR7);
/* generated wrapper: object_countAllyPanels_800C6F0 calls its typed function scan_panel_slots directly (C values, no guest registers) */
static inline void call_update_team_counter(u32 team, u8 *out0, u8 *out1, u8 *out2, u8 *out3) {
    PanelScanResult_object_countAllyPanels_800C6F0 result = scan_panel_slots(team, 0, 0);
    *out0 = (u8)result.mismatchCount;
    *out1 = (u8)result.unflaggedCount;
    *out2 = (u8)result.mismatchSlots;
    *out3 = (u8)result.unflaggedSlots;
}

void set_column_panel_states(u32 panelX, u32 rowMask, u32 state);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

static PanelData *call_get_panel_data(u32 col, u32 row) {
    return panel_data_lookup(col, row).panelData;
}

/*
 * Per-frame panel update: refresh each column's panel counts and countdown,
 * apply the state of each queued panel run to its matching columns, then tick
 * the 6x3 grid's alliance blink timers.
 */
void process_battle_panels(void) {
    ColumnPanelRecord *columns = (ColumnPanelRecord *)unk_2034010;

    /* Refresh each column's record. */
    for (u32 column = 1; column <= PANEL_COLS; column++) {
        ColumnPanelRecord *record = &columns[column];

        call_update_team_counter(column, &record->mismatchCount, &record->unflaggedCount, &record->mismatchSlots,
                                 &record->unflaggedSlots);

        if (record->mismatchCount == 0) {
            record->timer = 0;
        }

        if (record->timer != 0) {
            if (--record->timer == 0) {
                record->ready = 1;
            }
        }
    }

    /* Walk each run of columns, collect the trailing ready columns whose two
     * row masks match, then apply the run's panel state to them. */
    for (Rec_battlePanelRuns *run = battlePanelRuns; run->unk_00 != PANEL_RUNS_END; run++) {
        u32 column = run->unk_00;
        s32 matches = 0;
        struct {
            u8 column;
            u8 rowMask;
        } matched[PAIR_BUF_SLOTS];

        for (s32 remaining = run->unk_02; remaining != 0; remaining--) {
            ColumnPanelRecord *record = &columns[column];
            u8 rowMask = record->mismatchSlots;

            if (rowMask != 0) {
                bool isMatch = false;

                if (record->ready != 0) {
                    u8 unflaggedMask = record->unflaggedSlots;

                    if (rowMask == unflaggedMask) {
                        matched[matches].column = column;
                        matched[matches].rowMask = unflaggedMask;
                        matches++;
                        isMatch = true;
                    }
                }
                if (!isMatch) {
                    matches = 0;
                }
            }
            column += (s8)run->unk_01; /* signed column step */
        }

        for (s32 i = 0; i < matches; i++) {
            columns[matched[i].column].ready = 0;
            set_column_panel_states(matched[i].column, matched[i].rowMask, run->unk_03);
        }
    }

    /* Show each panel's alliance, blinking it while its timer runs. */
    for (u32 row = 1; row <= PANEL_ROWS; row++) {
        for (u32 col = 1; col <= PANEL_COLS; col++) {
            PanelData *panel = call_get_panel_data(col, row);
            panel->DisplayAlliance = panel->Alliance;

            if (panel->AllianceBlinkTimer != 0) {
                u16 blinkTimer = --panel->AllianceBlinkTimer;

                /* bit 2 of the timer flips the shown alliance */
                panel->DisplayAlliance ^= (blinkTimer >> 2) & 1;
            }
        }
    }
}

/*
 * battle_updatePanels_800C746()
 * inputs:  r10 lr
 * outputs: r6 (unchanged)
 * clobbers: nz c v r0 r1 r2 r3 lr
 * preserved: r4 r5 r6 r7
 */
Next battle_updatePanels_800C746(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    process_battle_panels();
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_setPanelState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 panel_data_ptr(u32 column, u32 row);
/* generated wrapper: battle_getPanelDataPtr_800C6E0 calls its typed function panel_data_ptr directly (C values, no guest registers) */
static inline Rec_ePanelData *call_battle_getPanelDataPtr_800C6E0(u32 column, u32 row) {
    return G(Rec_ePanelData, panel_data_ptr(column, row));
}

void update_panel_parameters(u32 panel_x, u32 panel_y);

/* panel data entry, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 State;
    u8 pad_04[12];
    u8 StateTimer; /* countdown for the state */
} PanelStateRecord;

enum { PANEL_STATE_DURATION_FRAMES = 90 };

/* Give the panels in column panelX the state `state` and restart their state timer.
 * Bit n of rowMask selects row n (rows start at 1; bit 0 is ignored). */
void set_column_panel_states(u32 panelX, u32 rowMask, u32 state) {
    u32 rowsLeft = rowMask >> 1;
    u32 panelY = 1;

    do {
        bool selected = (rowsLeft & 1) != 0;
        rowsLeft >>= 1;

        if (selected) {
            PanelStateRecord *panel = (PanelStateRecord *)call_battle_getPanelDataPtr_800C6E0(panelX, panelY);
            panel->State = state;
            panel->StateTimer = PANEL_STATE_DURATION_FRAMES;
            update_panel_parameters(panelX, panelY);
        }
        panelY++;
    } while (rowsLeft != 0);
}

/* battle_setPanelState(r0 = panel X, r1 = row mask, r2 = panel state); r4-r7 are preserved.
 * The panel update's handler reads the panel X from r4, so it is held there during the call. */
Next battle_setPanelState(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R4 = R0;
    set_column_panel_states(R0, R1, R2);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── countMatchingRun_800C84A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_panel_entry_address(u32 panel_index);
/* generated wrapper: battle_getPanelEntry_800C8C2 calls its typed function battle_panel_entry_address directly (C values, no guest registers) */
static inline Rec_unk_2034010 *call_battle_getPanelEntry_800C8C2(u32 panel_index) {
    return G(Rec_unk_2034010, battle_panel_entry_address(panel_index));
}

/* One 8-byte entry of the battle panel array, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[7];
} PanelEntry;

enum { FIRST_PANEL_COLUMN_countMatchingRun_800C84A = 1, LAST_PANEL_COLUMN_countMatchingRun_800C84A = 6 };

/* Result of countMatchingRun: run length and the byte shared by the run. */

/* Counts panels in a row from `start` in direction `step` whose first byte
 * matches the start panel's. The column bound is checked before each
 * following entry is read. */
MatchRun count_matching_run(u32 start, u32 step) {
    u32 column = start;
    PanelEntry *panel = (PanelEntry *)call_battle_getPanelEntry_800C8C2(start);
    u8 first_byte = panel->unk_00;
    u32 count = 1;

    panel += step;
    while (column - FIRST_PANEL_COLUMN_countMatchingRun_800C84A <=
               LAST_PANEL_COLUMN_countMatchingRun_800C84A - FIRST_PANEL_COLUMN_countMatchingRun_800C84A &&
           panel->unk_00 == first_byte) {
        count++;
        panel += step;
        column += step;
    }

    MatchRun run;
    run.count = count;
    run.shared_byte = first_byte;
    return run;
}

/* countMatchingRun_800C84A: takes the start panel and step, returns the run
 * length and the shared byte. */
Next countMatchingRun_800C84A(void) {
    MatchRun run = count_matching_run(R0, R1);
    R0 = run.count;
    R1 = run.shared_byte;
    RETURN_TO_CALLER();
}

/* ── battle_setPanelEntriesByMaskAndUpdatePanels_800C878 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 panel_data_ptr(u32 column, u32 row);
/* generated wrapper: battle_getPanelDataPtr_800C6E0 calls its typed function panel_data_ptr directly (C values, no guest registers) */
static inline Rec_ePanelData *call_battle_getPanelDataPtr_800C6E0_sub_800C878(u32 column, u32 row) {
    return G(Rec_ePanelData, panel_data_ptr(column, row));
}

u32 battle_panel_entry_address(u32 panel_index);
/* generated wrapper: battle_getPanelEntry_800C8C2 calls its typed function battle_panel_entry_address directly (C values, no guest registers) */
static inline Rec_unk_2034010 *call_battle_getPanelEntry_800C8C2_sub_800C878(u32 panel_index) {
    return G(Rec_unk_2034010, battle_panel_entry_address(panel_index));
}

void update_panel_parameters(u32 panel_x, u32 panel_y);
/* generated wrapper: object_updatePanelParameters calls its typed function update_panel_parameters directly (C values, no guest registers) */
static inline void call_object_updatePanelParameters_sub_800C878(u32 r0, u32 r1) {
    update_panel_parameters(r0, r1);
}

enum {
    PANEL_ROWS_battle_setPanelEntriesByMaskAndUpdatePanels_800C878 = 5,
    PANEL_COLUMNS_battle_setPanelEntriesByMaskAndUpdatePanels_800C878 = 8
};

/* First bytes of an 8-byte panel entry, layout as this function uses it. */
typedef struct {
    u8 value;
    u8 unk_01;
} PanelEntryHead;

/* Start of a panel's data block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 entry_value;
} PanelDataHead;

/* For each set bit n (n >= 1) of the mask, give panel entry n the new value,
 * set its byte 1 and clear its halfword at 6.
 * Returns the address of the entry one past the last one visited. */
static u32 mark_panel_entries(u32 mask, u32 value) {
    u32 index = 0;
    for (u32 bits = mask >> 1; bits != 0; bits >>= 1) {
        index++;
        if (bits & 1) {
            PanelEntryHead *head = (PanelEntryHead *)&unk_2034010[index];
            head->unk_01 = 1;
            unk_2034010[index].unk_06 = 0;
            head->value = value;
        }
    }
    return A_unk_2034010 + (index + 1) * sizeof(Rec_unk_2034010);
}

/* Mark the selected entries, then for every panel copy the value of the entry
 * indexed by its column into its data block and refresh the panel parameters. */
static void set_panel_entries_and_update_panels(u32 mask, u32 value) {
    u32 entry_cursor = mark_panel_entries(mask, value);
    for (u32 row = 0; row < PANEL_ROWS_battle_setPanelEntriesByMaskAndUpdatePanels_800C878; row++) {
        for (u32 column = 0; column < PANEL_COLUMNS_battle_setPanelEntriesByMaskAndUpdatePanels_800C878; column++) {
            PanelDataHead *panel = (PanelDataHead *)call_battle_getPanelDataPtr_800C6E0_sub_800C878(column, row);
            PanelEntryHead *entry = (PanelEntryHead *)call_battle_getPanelEntry_800C8C2_sub_800C878(column);
            panel->entry_value = entry->value;
            call_object_updatePanelParameters_sub_800C878(column, row);
        }
    }
}

/* battle_setPanelEntriesByMaskAndUpdatePanels_800C878(r0 = entry mask, r1 = value)
 * The original pushes and pops r4-r7, so hold the entry values across the call. */
Next battle_setPanelEntriesByMaskAndUpdatePanels_800C878(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    set_panel_entries_and_update_panels(R0, R1);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_getPanelEntry_800C8C2 ── */
/* Each battle panel entry is 8 bytes, stored back to back from unk_2034010. */
#define BATTLE_PANEL_ENTRY_SIZE 8

/* Address of the battle panel entry at panel_index. */
u32 battle_panel_entry_address(u32 panel_index) {
    return A_unk_2034010 + panel_index * BATTLE_PANEL_ENTRY_SIZE;
}

/* battle_getPanelEntry_800C8C2(r0 = panel index) -> r0 = panel entry address */
Next battle_getPanelEntry_800C8C2(void) {
    R0 = battle_panel_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initRefreshPanelParams_800C8F0 ── */
void refresh_all_panel_parameters(void);

/* Battle start step: recompute the parameters of every battle panel. */
void init_refresh_panel_params(u32 entry_r6, u32 entry_r7) {
    refresh_all_panel_parameters();
}

/* battle_initRefreshPanelParams_800C8F0(r6 = state pointer, r7 = argument, r10 = context) */
Next battle_initRefreshPanelParams_800C8F0(void) {
    init_refresh_panel_params(R6, R7);
    RETURN_TO_CALLER();
}

/* ── object_getPanelParameters ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* The panel lookup plus what the bounds check of the panel search leaves behind. */

/* Looks up the panel at the coordinates. The flags word is 0 if they are off the field. */
PanelQuery query_panel(u32 panelX, u32 panelY) {
    PanelDataLookup found = panel_data_lookup(panelX, panelY);
    PanelQuery query;
    query.lookup.extra = found.auxValue;
    if (found.panelData == NULL) {
        query.lookup.flags = 0;
    } else {
        query.lookup.flags = found.panelData->Flags;
    }
    query.checkedIndex = found.checkedIndex;
    query.flagLhs = found.flagLhs;
    query.flagRhs = found.flagRhs;
    return query;
}

/* Result of the panel lookup: the flags word, and the lookup's auxiliary value. */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 panelX, u32 panelY) {
    return query_panel(panelX, panelY).lookup;
}

/* object_getPanelParameters: returns the flags word of the panel at the coordinates,
 * or 0 if they are off the field. */
u32 get_panel_parameters(u32 panelX, u32 panelY) {
    return find_panel_parameters(panelX, panelY).flags;
}

/* object_getPanelParameters(r0 = panel X, r1 = panel Y) -> r0, r1, r2, r3, c, v */
Next object_getPanelParameters(void) {
    PanelQuery query = query_panel(R0, R1);
    R0 = query.lookup.flags;
    R1 = query.lookup.extra;
    R2 = A__object_getPanelDataOffset + 1;
    R3 = query.checkedIndex;
    SET_FLAGS_ADD(query.flagLhs, query.flagRhs);
    RETURN_TO_CALLER();
}

/* ── object_getPanelDataOffset ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);

/* Panel data of the battle panel at (panelX, panelY), or no panel when the
 * position is off the grid; the other members are what the lookup leaves.
 * The ROM entry of _object_getPanelDataOffset, which runs from IWRAM. */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY) {
    return lookup_panel_data(panelX, panelY);
}

/* object_getPanelDataOffset(r0 = panel x, r1 = panel y) -> r0 = panel data or 0, r1, r2, r3, N, Z, C, V */
Next object_getPanelDataOffset(void) {
    PanelDataLookup lookup = panel_data_lookup(R0, R1);
    R0 = (u32)(uintptr_t)lookup.panelData;
    R1 = lookup.auxValue;
    R2 = A__object_getPanelDataOffset + 1;
    R3 = lookup.checkedIndex;
    SET_FLAGS_ADD(lookup.flagLhs, lookup.flagRhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_updateAllPanelParams_800C918 ── */
void update_all_panel_parameters(void);

/* Recompute the parameters of every battle panel. The ROM entry of object_updateAllPanelParameters, which runs from
 * IWRAM. */
void refresh_all_panel_parameters(void) {
    update_all_panel_parameters();
}

/* battle_updateAllPanelParams_800C918() */
Next battle_updateAllPanelParams_800C918(void) {
    refresh_all_panel_parameters();
    RETURN_TO_CALLER();
}

/* ── object_updatePanelParameters ── */
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY);
/* generated wrapper: _object_updatePanelParameters calls its typed function update_panel_parameters__object_updatePanelParameters directly (C values, no guest registers) */
static inline void call_panel_update_routine(u32 panel_x, u32 panel_y) {
    update_panel_parameters__object_updatePanelParameters(panel_x, panel_y);
}

/* Update the parameters of the battle panel at (panel_x, panel_y). */
void update_panel_parameters(u32 panel_x, u32 panel_y) {
    call_panel_update_routine(panel_x, panel_y);
}

/* object_updatePanelParameters(r0 = panel x, r1 = panel y) */
Next object_updatePanelParameters(void) {
    update_panel_parameters(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_crackPanel ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PANEL_TYPE_BROKEN = 1,
    PANEL_TYPE_CRACKED = 3,
};

#define PANEL_FLAG_SOLID        0x10u /* panel has a floor that can be damaged */
#define PANEL_FLAG_CRACKED      0x40u
#define PANEL_FLAGS_OCCUPIED    0x0F880080u /* any of these keeps a cracked panel from breaking */
#define PANEL_FLAGS_CRACK_CLEAR 0x3F0Fu     /* replaced when a panel cracks */
#define PANEL_FLAGS_BREAK_CLEAR 0x3F5Fu     /* replaced when a panel breaks (incl. solid, cracked) */
#define SOUND_PANEL_CRACK       0x97

/* Store the panel's new flags and type, then play the cracking sound. */
static CrackPanelResult set_damaged_panel(PanelData *panel, u32 flags, u32 type) {
    panel->Flags = flags;
    panel->Type = type;
    panel->CachedType = type;

    play_sound_effect(SOUND_PANEL_CRACK, type);

    /* the new flags and the panel type are handed back along with the success value */
    return (CrackPanelResult){1, flags, type};
}

/* Damage the panel at (x, y): a solid panel becomes cracked, and a cracked panel
 * with nothing on it breaks. Also reports the last index the panel lookup range-checked. */
static CrackPanelResult crack_panel(u32 x, u32 y, u32 *checked_index) {
    PanelDataLookup lookup = panel_data_lookup(x, y);
    *checked_index = lookup.checkedIndex;

    PanelData *panel = lookup.panelData;
    if (panel == NULL) {
        /* off the grid: the lookup's leftovers are passed on, including its Thumb entry address */
        return (CrackPanelResult){0, lookup.auxValue, A__object_getPanelDataOffset + 1};
    }

    u32 flags = panel->Flags;
    if (!(flags & PANEL_FLAG_SOLID)) {
        return (CrackPanelResult){0, flags, PANEL_FLAG_SOLID};
    }

    if (!(flags & PANEL_FLAG_CRACKED)) {
        u32 cracked = ((flags | PANEL_FLAG_CRACKED) & ~PANEL_FLAGS_CRACK_CLEAR) + PANEL_TYPE_CRACKED;
        return set_damaged_panel(panel, cracked, PANEL_TYPE_CRACKED);
    }

    if (flags & PANEL_FLAGS_OCCUPIED) {
        return (CrackPanelResult){0, flags, PANEL_FLAGS_OCCUPIED};
    }

    u32 broken = (flags & ~PANEL_FLAGS_BREAK_CLEAR) + PANEL_TYPE_BROKEN;
    return set_damaged_panel(panel, broken, PANEL_TYPE_BROKEN);
}

/* Crack or break the panel at (x, y). */
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y) {
    u32 checked_index;
    return crack_panel(x, y, &checked_index);
}

Next object_crackPanel(void) {
    u32 checked_index;
    CrackPanelResult result = crack_panel(R0, R1, &checked_index);
    R1 = result.panel_flags;
    R2 = result.panel_type_or_mask;
    R3 = checked_index;
    RETURN_TO_CALLER();
}

/* ── object_crackPanelDup1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_crackPanelDup1(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define PANEL_FLAG_SOLID_object_crackPanelDup1     0x10
#define PANEL_FLAG_CRACKED_object_crackPanelDup1   0x40
#define PANEL_FLAGS_OCCUPIED_object_crackPanelDup1 0x0F880080 /* any of these keeps a cracked panel from breaking */
#define PANEL_CRACK_CLEAR_object_crackPanelDup1    0x3F0F     /* flag bits replaced when a panel cracks */
#define PANEL_BREAK_CLEAR_object_crackPanelDup1    0x3F5F     /* flag bits replaced when a panel breaks */
#define PANEL_TYPE_BROKEN_object_crackPanelDup1    1
#define PANEL_TYPE_CRACKED_object_crackPanelDup1   3
#define SOUND_PANEL_CRACK_object_crackPanelDup1    0x97

/* The result of damaging a panel, with the index the panel lookup range-checked last. */
typedef struct {
    CrackPanelResult_object_crackPanelDup1 result;
    u32 checkedIndex;
} CrackPanelOutcome_object_crackPanelDup1;

/* Store the panel's new flags and type, then play the cracking sound.
 * The new flags and type are also reported in the result. */
static CrackPanelResult_object_crackPanelDup1 change_panel(PanelData *panel, u32 flags, u32 type) {
    panel->Flags = flags;
    panel->Type = type;
    panel->CachedType = type;

    call_PlaySoundEffect_object_crackPanelDup1(SOUND_PANEL_CRACK_object_crackPanelDup1, type);
    return (CrackPanelResult_object_crackPanelDup1){1, flags, type};
}

/* Damage a looked-up panel: a solid panel becomes cracked, and a cracked
 * panel with nothing on it becomes broken. */
static CrackPanelResult_object_crackPanelDup1 damage_panel(PanelDataLookup lookup) {
    PanelData *panel = lookup.panelData;
    if (panel == NULL) {
        /* off the grid: also report the address of the lookup routine (Thumb) */
        return (CrackPanelResult_object_crackPanelDup1){0, lookup.auxValue, A__object_getPanelDataOffset + 1};
    }

    u32 flags = panel->Flags;
    if (!(flags & PANEL_FLAG_SOLID_object_crackPanelDup1)) {
        return (CrackPanelResult_object_crackPanelDup1){0, flags, PANEL_FLAG_SOLID_object_crackPanelDup1};
    }

    if (!(flags & PANEL_FLAG_CRACKED_object_crackPanelDup1)) {
        u32 crackedFlags =
            ((flags | PANEL_FLAG_CRACKED_object_crackPanelDup1) & ~PANEL_CRACK_CLEAR_object_crackPanelDup1) +
            PANEL_TYPE_CRACKED_object_crackPanelDup1;
        return change_panel(panel, crackedFlags, PANEL_TYPE_CRACKED_object_crackPanelDup1);
    }

    if (flags & PANEL_FLAGS_OCCUPIED_object_crackPanelDup1) {
        return (CrackPanelResult_object_crackPanelDup1){0, flags, PANEL_FLAGS_OCCUPIED_object_crackPanelDup1};
    }

    u32 brokenFlags = (flags & ~PANEL_BREAK_CLEAR_object_crackPanelDup1) + PANEL_TYPE_BROKEN_object_crackPanelDup1;
    return change_panel(panel, brokenFlags, PANEL_TYPE_BROKEN_object_crackPanelDup1);
}

/* Look up the panel at (x, y) and damage it, keeping the lookup's checked index. */
static CrackPanelOutcome_object_crackPanelDup1 damage_panel_at(u32 x, u32 y) {
    PanelDataLookup lookup = panel_data_lookup(x, y);
    CrackPanelResult_object_crackPanelDup1 result = damage_panel(lookup);
    return (CrackPanelOutcome_object_crackPanelDup1){result, lookup.checkedIndex};
}

/* Damage the panel at (x, y). */
CrackPanelResult_object_crackPanelDup1 crack_panel_object_crackPanelDup1(u32 x, u32 y) {
    return damage_panel_at(x, y).result;
}

/* damage_panel_at for callers that only need to know whether the panel changed. */
bool crack_panel_at(u32 panel_x, u32 panel_y) {
    return damage_panel_at(panel_x, panel_y).result.changed != 0;
}

/* object_crackPanelDup1(r0 = panel x, r1 = panel y) -> r0 = 1 if the panel changed, else 0 */
Next object_crackPanelDup1(void) {
    CrackPanelOutcome_object_crackPanelDup1 outcome = damage_panel_at(R0, R1);
    R0 = outcome.result.changed;
    R1 = outcome.result.r1;
    R3 = outcome.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── object_breakPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
    u32 second, leftover, fourth;
    bool carry, overflow;
} call_object_getPanelDataOffset_result_object_breakPanel;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_breakPanel call_object_getPanelDataOffset_object_breakPanel(
    u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_breakPanel){
        G(PanelData, ((u32)(uintptr_t)result.panelData)),
        result.auxValue,
        (A__object_getPanelDataOffset + 1),
        result.checkedIndex,
        ((u32)result.flagLhs + (u32)result.flagRhs < (u32)result.flagLhs),
        (((~((u32)result.flagLhs ^ (u32)result.flagRhs) &
           ((u32)result.flagLhs ^ ((u32)result.flagLhs + (u32)result.flagRhs))) >>
          31) != 0)};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_object_breakPanel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

/* Breaks the panel at the given position. Returns 1 on success, 0 otherwise, together with
 * the secondary value the original hands back on each path. */

#define PANEL_FLAG_BREAKABLE                0x10u
#define PANEL_FLAG_BLOCK_MASK               0xF880080u /* any of these bits blocks breaking */
#define PANEL_FLAG_RESET_MASK               0x3F5Fu    /* state bits cleared on a break */
#define PANEL_TYPE_BROKEN_object_breakPanel 1u
#define SFX_PANEL_BREAK_object_breakPanel   0x97u

PanelBreakResult break_panel_object_breakPanel(u32 panel_x, u32 panel_y) {
    call_object_getPanelDataOffset_result_object_breakPanel lookup =
        call_object_getPanelDataOffset_object_breakPanel(panel_x, panel_y);
    PanelData *panel = lookup.panel;

    /* No panel data: fail, passing on what the lookup left behind. */
    if (panel == NULL) {
        return (PanelBreakResult){0, lookup.leftover};
    }

    u32 flags = panel->Flags;

    /* Panel is not breakable: fail, handing back the tested mask. */
    if ((flags & PANEL_FLAG_BREAKABLE) == 0) {
        return (PanelBreakResult){0, PANEL_FLAG_BREAKABLE};
    }

    /* Panel is locked: fail, handing back the blocking mask. */
    if ((flags & PANEL_FLAG_BLOCK_MASK) != 0) {
        return (PanelBreakResult){0, PANEL_FLAG_BLOCK_MASK};
    }

    /* Clear the state bits, bump the flags value, and mark the panel as broken. */
    flags = (flags & ~PANEL_FLAG_RESET_MASK) + 1;
    panel->Flags = flags;
    panel->Type = PANEL_TYPE_BROKEN_object_breakPanel;
    panel->CachedType = PANEL_TYPE_BROKEN_object_breakPanel;

    /* Play the break sound and pass on the value it leaves behind. */
    u32 sfx =
        call_PlaySoundEffect_object_breakPanel(SFX_PANEL_BREAK_object_breakPanel, PANEL_TYPE_BROKEN_object_breakPanel);
    return (PanelBreakResult){1, sfx};
}

/* Thin adapter. The flags are not set here: nz is clobbered, and c/v are left
 * by the last callee wrapper, as in the original. */
Next object_breakPanel(void) {
    PanelBreakResult result = break_panel_object_breakPanel(R0, R1);
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── object_breakPanel_dup1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result_object_breakPanel_dup1;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_breakPanel_dup1
call_object_getPanelDataOffset_object_breakPanel_dup1(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_breakPanel_dup1){result.panelData};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_breakPanel_dup1(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* object_breakPanel_dup1 (0800CA34): damage the panel at the given position one stage. A plain panel
 * becomes broken, one with any of the blocking flags only becomes cracked; both play the break sound. */

#define BREAK_PANEL_ACTIVE_FLAG        0x10u
#define BREAK_PANEL_BLOCK_FLAGS        0xF080080u
#define BREAK_PANEL_CLEAR_MASK_BROKEN  0x3F5Fu
#define BREAK_PANEL_CLEAR_MASK_CRACKED 0x3F0Fu
#define BREAK_PANEL_CRACKED_KEEP_BIT   0x40u
#define BREAK_PANEL_SOUND              0x97u

enum { BREAK_PANEL_TYPE_BROKEN = 1, BREAK_PANEL_TYPE_CRACKED = 3 };

void break_panel_object_breakPanel_dup1(u32 panel_x, u32 panel_y) {
    PanelData *panel = call_object_getPanelDataOffset_object_breakPanel_dup1(panel_x, panel_y).panel;
    if (panel == NULL) {
        return;
    }

    u32 flags = panel->Flags;
    if ((flags & BREAK_PANEL_ACTIVE_FLAG) == 0) {
        return;
    }

    if ((flags & BREAK_PANEL_BLOCK_FLAGS) == 0) {
        /* Break: clear the state bits and put the new panel type in the low bits of the flags. */
        flags = (flags & ~BREAK_PANEL_CLEAR_MASK_BROKEN) + BREAK_PANEL_TYPE_BROKEN;
        panel->Flags = flags;
        panel->Type = BREAK_PANEL_TYPE_BROKEN;
        panel->CachedType = BREAK_PANEL_TYPE_BROKEN;
        call_PlaySoundEffect_object_breakPanel_dup1(BREAK_PANEL_SOUND, BREAK_PANEL_TYPE_BROKEN);
        return;
    }

    /* Blocked panel: set the extra bit, clear the other state bits and only crack it. */
    flags = ((flags | BREAK_PANEL_CRACKED_KEEP_BIT) & ~BREAK_PANEL_CLEAR_MASK_CRACKED) + BREAK_PANEL_TYPE_CRACKED;
    panel->Flags = flags;
    panel->Type = BREAK_PANEL_TYPE_CRACKED;
    panel->CachedType = BREAK_PANEL_TYPE_CRACKED;
    call_PlaySoundEffect_object_breakPanel_dup1(BREAK_PANEL_SOUND, BREAK_PANEL_TYPE_CRACKED);
}

Next object_breakPanel_dup1(void) {
    break_panel_object_breakPanel_dup1(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_breakPanel_dup2 ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PANEL_HAS_FLOOR = 0x10, /* without a floor there is nothing to break */
    PANEL_CRACKED_FLAG = 0x40,
    PANEL_OCCUPIED_BITS = 0x0F880080, /* something is on the panel, so it can't become a hole */
    PANEL_BREAK_CLEARED_BITS = 0x3F5F,
    PANEL_CRACK_CLEARED_BITS = 0x3F0F,
    PANEL_BECOMES_BROKEN = 1, /* panel types; the low bits of the flags word mirror them */
    PANEL_BECOMES_CRACKED = 3,
    PANEL_BREAK_SOUND_object_breakPanel_dup2 = 0x97
};

/* Break the panel at the given place, or only crack it if something is on it. */
PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y) {
    PanelDataLookup lookup = panel_data_lookup(panel_x, panel_y);
    PanelData *panel = lookup.panelData;
    if (panel == NULL) {
        return (PanelChange){0, lookup.auxValue, A__object_getPanelDataOffset + 1};
    }

    u32 flags = panel->Flags;
    if ((flags & PANEL_HAS_FLOOR) == 0) {
        return (PanelChange){0, flags, PANEL_HAS_FLOOR};
    }

    u32 type = PANEL_BECOMES_BROKEN;
    if (flags & PANEL_OCCUPIED_BITS) {
        type = PANEL_BECOMES_CRACKED;
        flags = (flags | PANEL_CRACKED_FLAG) & ~PANEL_CRACK_CLEARED_BITS;
    } else {
        flags &= ~PANEL_BREAK_CLEARED_BITS;
    }
    flags += type;

    panel->Flags = flags;
    panel->Type = type;
    panel->CachedType = type;
    play_sound_effect(PANEL_BREAK_SOUND_object_breakPanel_dup2, type);
    return (PanelChange){1, flags, type};
}

/* object_breakPanel_dup2(r0 = panel x, r1 = panel y) -> r0 = changed, r1, r2 */
Next object_breakPanel_dup2(void) {
    PanelChange change = break_panel_object_breakPanel_dup2(R0, R1);
    R0 = change.changed;
    R1 = change.flags;
    R2 = change.type_or_mask;
    RETURN_TO_CALLER();
}

/* ── object_breakPanel_dup3 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

enum {
    PANEL_FLAG_SOLID_object_breakPanel_dup3 = 0x10,           /* panel can be broken or cracked */
    PANEL_FLAGS_OCCUPIED_object_breakPanel_dup3 = 0x0F880080, /* something is on the panel */
    PANEL_FLAG_SET_ON_CRACK = 0x40,
    PANEL_FLAGS_CLEARED_ON_CRACK = 0x3F0F,
    PANEL_FLAGS_CLEARED_ON_BREAK = 0x3F5F,
    PANEL_TYPE_BROKEN_HOLE = 1,
    PANEL_TYPE_CRACKED_FLOOR = 3,
    SFX_PANEL_BREAK = 0x97
};

#define ADD_SIGN_BIT 0x80000000u
#define ADD_ALL_ONES 0xFFFFFFFFu

/* Carry of the addition lhs + rhs. */
static bool add_carries(u32 lhs, u32 rhs) {
    return lhs + rhs < lhs;
}

/* Signed overflow of the addition lhs + rhs. */
static bool add_overflows(u32 lhs, u32 rhs) {
    return ((~(lhs ^ rhs) & (lhs ^ (lhs + rhs))) >> 31) != 0;
}

/* Build the result. Its members are, in order: changed, the two words left over for the caller,
 * and two addends that give the result `changed` with the wanted carry and overflow.
 * (Overflow without carry cannot occur with a result of 0 or 1.) */
static BreakPanelResult make_break_result(u32 changed, u32 panel_word, u32 extra_word, bool carry, bool overflow) {
    if (carry && overflow) {
        return (BreakPanelResult){changed, panel_word, extra_word, ADD_SIGN_BIT, ADD_SIGN_BIT + changed};
    }
    if (carry) {
        return (BreakPanelResult){changed, panel_word, extra_word, ADD_ALL_ONES, changed + 1};
    }
    return (BreakPanelResult){changed, panel_word, extra_word, changed, 0};
}

/* Break the panel at (x, y). A panel with something on it is only cracked.
 * checked_index receives the last index the panel lookup range-checked. */
static BreakPanelResult break_panel(u32 x, u32 y, u32 *checked_index) {
    PanelDataLookup lookup = panel_data_lookup(x, y);
    PanelData *panel = lookup.panelData;
    bool lookup_carry = add_carries(lookup.flagLhs, lookup.flagRhs);
    bool lookup_overflow = add_overflows(lookup.flagLhs, lookup.flagRhs);
    u32 flags, type;

    *checked_index = lookup.checkedIndex;
    if (panel == NULL) {
        return make_break_result(0, lookup.auxValue, A__object_getPanelDataOffset + 1, lookup_carry, lookup_overflow);
    }

    flags = panel->Flags;
    if (!(flags & PANEL_FLAG_SOLID_object_breakPanel_dup3)) {
        return make_break_result(0, flags, PANEL_FLAG_SOLID_object_breakPanel_dup3, lookup_carry, lookup_overflow);
    }

    if (flags & PANEL_FLAGS_OCCUPIED_object_breakPanel_dup3) {
        flags = ((flags | PANEL_FLAG_SET_ON_CRACK) & ~PANEL_FLAGS_CLEARED_ON_CRACK) + PANEL_TYPE_CRACKED_FLOOR;
        type = PANEL_TYPE_CRACKED_FLOOR;
    } else {
        flags = (flags & ~PANEL_FLAGS_CLEARED_ON_BREAK) + PANEL_TYPE_BROKEN_HOLE;
        type = PANEL_TYPE_BROKEN_HOLE;
    }
    panel->Flags = flags;
    panel->Type = type;
    panel->CachedType = type;

    SoundQueueFlags sound = play_sound_effect(SFX_PANEL_BREAK, type);
    return make_break_result(1, flags, type, add_carries(sound.lhs, sound.rhs), add_overflows(sound.lhs, sound.rhs));
}

/* Break or crack the panel at (x, y). */
BreakPanelResult break_or_crack_panel(u32 x, u32 y) {
    u32 checked_index;
    return break_panel(x, y, &checked_index);
}

/* break_panel for callers that only need to know whether the panel changed. */
bool break_panel_at(u32 panel_x, u32 panel_y) {
    u32 checked_index;
    return break_panel(panel_x, panel_y, &checked_index).changed != 0;
}

/* object_breakPanel_dup3(r0 = panel x, r1 = panel y) -> r0 = 1 if broken or cracked */
Next object_breakPanel_dup3(void) {
    u32 checked_index;
    BreakPanelResult result = break_panel(R0, R1, &checked_index);
    R0 = result.changed;
    R1 = result.r1;
    R3 = checked_index;
    RETURN_TO_CALLER();
}

/* ── object_breakPanelLoud ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Object constants and panel flag bits for object_breakPanelLoud. */
#define PANEL_FLAG_BREAK_READY                  0x10u       /* panel must be breakable to break */
#define PANEL_FLAG_HEAVY_BLOCK                  0x0F880080u /* any of these bits selects the heavy break */
#define PANEL_FLAG_HEAVY_SET                    0x40u       /* marks a heavy break in the flags */
#define PANEL_LIGHT_CLEAR_MASK                  0x3F5Fu     /* bits cleared by a light break */
#define PANEL_HEAVY_CLEAR_MASK                  0x3F0Fu     /* bits cleared by a heavy break */
#define PANEL_LIGHT_BREAK_STATE                 1u          /* Type/Animation value and flags counter, light */
#define PANEL_HEAVY_BREAK_STATE                 3u          /* Type/Animation value and flags counter, heavy */
#define SOUND_PANEL_BREAK_object_breakPanelLoud 0xDAu       /* sound effect id for a panel break */

/* Break the looked-up panel if it exists and is breakable, with a sound. */
static void break_panel_loud(PanelData *panel) {
    u32 flags;
    u32 new_flags;
    u32 state;

    if (panel == NULL) {
        return;
    }

    flags = panel->Flags;
    if ((flags & PANEL_FLAG_BREAK_READY) == 0) {
        return;
    }

    /* Pick the heavy or light break and compute the new flags. */
    if ((flags & PANEL_FLAG_HEAVY_BLOCK) != 0) {
        new_flags = ((flags | PANEL_FLAG_HEAVY_SET) & ~PANEL_HEAVY_CLEAR_MASK) + PANEL_HEAVY_BREAK_STATE;
        state = PANEL_HEAVY_BREAK_STATE;
    } else {
        new_flags = (flags & ~PANEL_LIGHT_CLEAR_MASK) + PANEL_LIGHT_BREAK_STATE;
        state = PANEL_LIGHT_BREAK_STATE;
    }

    panel->Flags = new_flags;
    panel->Type = state;
    panel->CachedType = state;

    play_sound_effect(SOUND_PANEL_BREAK_object_breakPanelLoud, new_flags);
}

Next object_breakPanelLoud(void) {
    break_panel_loud(panel_data_lookup(R0, R1).panelData);
    RETURN_TO_CALLER();
}

/* ── object_panel_setPoison ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

enum {
    POISON_PANEL_FLAG_CHANGEABLE = 0x10, /* panel must have this to be turned to poison */
    POISON_PANEL_FLAGS_CLEARED = 0x3F5F, /* flag bits belonging to the old panel type */
    POISON_PANEL_FLAGS_SET = 0x114,      /* flag bits of a poison panel */
    POISON_PANEL_TYPE = 4,
    POISON_PANEL_SOUND = 0x90
};

/* panel data layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 Type; /* panel's current type */
    u8 pad_03[3];
    u8 TypeCopy; /* second copy of the type, written together with it */
    u8 pad_07[0xD];
    u32 Flags;
} PoisonPanel;

typedef struct {
    u32 changed;      /* 1 if the panel became poison, else 0 */
    u32 panelValue;   /* the panel's flags, or the lookup's leftover value when there is no panel */
    u32 checkedIndex; /* last index range-checked by the panel lookup */
} SetPoisonResult;

/* Turn the panel at (panelX, panelY) into a poison panel, with its sound effect.
 * Does nothing if there is no panel there or it cannot be changed. */
static SetPoisonResult set_panel_poison(u32 panelX, u32 panelY) {
    PanelDataLookup lookup = panel_data_lookup(panelX, panelY);
    PoisonPanel *panel = (PoisonPanel *)lookup.panelData;
    if (panel == NULL) {
        return (SetPoisonResult){0, lookup.auxValue, lookup.checkedIndex};
    }

    u32 flags = panel->Flags;
    if (!(flags & POISON_PANEL_FLAG_CHANGEABLE)) {
        return (SetPoisonResult){0, flags, lookup.checkedIndex};
    }

    flags = (flags & ~POISON_PANEL_FLAGS_CLEARED) | POISON_PANEL_FLAGS_SET;
    panel->Flags = flags;
    panel->Type = POISON_PANEL_TYPE;
    panel->TypeCopy = POISON_PANEL_TYPE;

    play_sound_effect(POISON_PANEL_SOUND, POISON_PANEL_TYPE);
    return (SetPoisonResult){1, flags, lookup.checkedIndex};
}

/* set_panel_poison for callers that only need to know whether the panel changed. */
bool poison_panel_at(u32 panel_x, u32 panel_y) {
    return set_panel_poison(panel_x, panel_y).changed != 0;
}

Next object_panel_setPoison(void) {
    SetPoisonResult result = set_panel_poison(R0, R1);
    R0 = result.changed;
    R1 = result.panelValue;
    R3 = result.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── object_highlightPanel ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* The highlight result, plus the two values the panel data lookup leaves behind
 * (both stay as they were when the panel is off the grid). */

/* Mark the panel at (column, row) as highlighted if it is on the battle grid.
 * The highlight result holds the row and 0 for an off-grid panel, else 1 and 1. */
PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex) {
    PanelOnGrid onGrid = panel_on_grid(column, row);

    if (onGrid.valid == 0) {
        /* Off the grid: nothing to do. */
        return (PanelHighlight){{row, 0}, lookupRoutine, checkedIndex};
    }

    PanelDataLookup lookup = panel_data_lookup(column, row);
    lookup.panelData->HighlightState = 1;

    return (PanelHighlight){{1, 1}, A__object_getPanelDataOffset + 1, lookup.checkedIndex};
}

highlight_result highlight_panel(u32 column, u32 row) {
    return highlight_panel_with_lookup(column, row, 0, 0).highlight;
}

/* object_highlightPanel(r0 = column, r1 = row) -> r1, r2, r3 */
Next object_highlightPanel(void) {
    PanelHighlight res = highlight_panel_with_lookup(R0, R1, R2, R3);
    R1 = res.highlight.highlighted;
    R2 = res.lookupRoutine;
    R3 = res.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelBlue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel_object_highlightPanelBlue(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

typedef struct {
    PanelData *panelData;
} call_object_getPanelDataOffset_result_object_highlightPanelBlue;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_highlightPanelBlue
call_object_getPanelDataOffset_object_highlightPanelBlue(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_highlightPanelBlue){result.panelData};
}

enum {
    PANEL_HIGHLIGHT_KEPT = 1, /* a panel in this highlight state is left as it is */
    PANEL_HIGHLIGHT_BLUE = 2
};

/* object_highlightPanelBlue: 0800CBEE-0800CC0A THUMB, bn6f object.s:2779.
 * Turns a valid panel's highlight state blue unless it is in the kept state.
 * Returns the panel's resulting highlight state, or `row` unchanged if the
 * panel is outside the battle grid. */
u32 highlight_panel_blue(u32 column, u32 row) {
    if (call_object_isValidPanel_object_highlightPanelBlue(column, row)) {
        return row;
    }

    PanelData *panel = call_object_getPanelDataOffset_object_highlightPanelBlue(column, row).panelData;
    u32 highlightState = panel->HighlightState;
    if (highlightState == PANEL_HIGHLIGHT_KEPT) {
        return highlightState;
    }

    panel->HighlightState = PANEL_HIGHLIGHT_BLUE;
    return PANEL_HIGHLIGHT_BLUE;
}

/* object_highlightPanelBlue(r0 = column, r1 = row) -> r1 */
Next object_highlightPanelBlue(void) {
    R1 = highlight_panel_blue(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_setPanelType ── */
u32 change_panel_type(u32 x, u32 y, u32 type, u32 *panel_address_out, u32 *lookup_value_out, u32 *mask_out,
                      u32 *old_type_out);

/* Set the type of the panel at (panel_x, panel_y), unless the panel has none.
 * Returns the value that looking up the panel leaves. */
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type) {
    u32 panel_address, lookup_value = panel_y, mask = type, old_type = 0;
    change_panel_type(panel_x, panel_y, type, &panel_address, &lookup_value, &mask, &old_type);
    return lookup_value;
}

/* object_setPanelType(r0 = panel x, r1 = panel y, r2 = type); r4-r7 keep their entry values */
Next object_setPanelType(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    change_panel_type(R0, R1, R2, &R0, &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_setPanelAlliance ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
void update_panel_parameters(u32 panel_x, u32 panel_y);

/* Claims the panel at (panelX, panelY) for an alliance. If the panel has a type,
 * stores the new alliance, clears its blink timer, and refreshes the panel's
 * parameters. Otherwise the panel is left untouched. The preserved values and
 * the context are handed back as passed in. */
PanelAllianceResult set_panel_alliance(u32 panelX, u32 panelY, u32 alliance, u32 preservedFirst,
                                       BattleObject *preservedSecond, u32 preservedThird, u32 context) {
    PanelAllianceResult result;
    PanelData *panel = panel_data_lookup(panelX, panelY).panelData;
    u8 panelType = panel->Type;

    result.lastValue = panelType;
    result.preservedFirst = preservedFirst;
    result.preservedSecond = preservedSecond;
    result.preservedThird = preservedThird;
    result.context = context;
    if (panelType == 0) {
        return result;
    }

    panel->Alliance = alliance;
    panel->AllianceBlinkTimer = 0;

    update_panel_parameters(panelX, panelY);
    return result;
}

Next object_setPanelAlliance(void) {
    PanelAllianceResult result = set_panel_alliance(R0, R1, R2, R4, G(BattleObject, R5), R6, R7);
    R4 = result.preservedFirst;
    R5 = (u32)(uintptr_t)result.preservedSecond;
    R6 = result.preservedThird;
    R7 = result.context;
    RETURN_TO_CALLER();
}

/* ── object_setPanelAllianceTimerLong ── */
/* Panel alliance timer table: 8-byte entries, with the long timer as a halfword at +6. */
#define PANEL_TIMER_LONG_VALUE 0x708

/* Writes the long timer for one panel entry and returns that entry's address. */
u32 set_panel_alliance_timer_long(u32 panel) {
    Rec_unk_2034010 *entry = &unk_2034010[panel];
    entry->unk_06 = PANEL_TIMER_LONG_VALUE;
    return (uintptr_t)entry;
}

Next object_setPanelAllianceTimerLong(void) {
    u32 entry = set_panel_alliance_timer_long(R0);
    R2 = PANEL_TIMER_LONG_VALUE;
    RETURN_TO_CALLER();
}

/* ── object_setPanelAllianceTimerShort ── */
/* unk_2034010 holds one 8-byte record per alliance; the halfword at +6 is its panel timer. */
#define SHORT_PANEL_ALLIANCE_TIMER 1

/* Cut the given alliance's panel timer down to a single tick.
 * Returns the address of that alliance's record. */
u32 set_panel_alliance_timer_short(u32 alliance) {
    Rec_unk_2034010 *record = &unk_2034010[alliance];
    record->unk_06 = SHORT_PANEL_ALLIANCE_TIMER;
    return (uintptr_t)record;
}

Next object_setPanelAllianceTimerShort(void) {
    set_panel_alliance_timer_short(R0);
    R2 = SHORT_PANEL_ALLIANCE_TIMER;
    RETURN_TO_CALLER();
}

/* ── object_setPanelTypeBlink ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* Make a panel blink: set its blink flag, store the blink parameter and
 * the secondary panel type used for the blink. */
void set_panel_type_blink(u32 panelX, u32 panelY, u8 blinkParam, u8 secondaryPanelType) {
    PanelData *panelData = panel_data_lookup(panelX, panelY).panelData;

    panelData->TypeBlinkFlag = 1;
    panelData->BlinkParamA = blinkParam;
    panelData->BlinkPanelTypeSecondary = secondaryPanelType;
}

/* object_setPanelTypeBlink(r0 = panel x, r1 = panel y, r2 = blink parameter, r3 = second panel type) */
Next object_setPanelTypeBlink(void) {
    set_panel_type_blink(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── object_isCurrentPanelValid ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* object_isCurrentPanelValid: 0800CC66-0800CC72 THUMB, bn6f object.s:2830.
 * Checks whether the panel under a battle object is on the battle grid. */

/* Returns the grid check of the object's panel: the validity, the row, and the
 * condition flags that callers may branch on. */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject) {
    PanelOnGrid grid = panel_on_grid(battleObject->PanelX, battleObject->PanelY);
    u32 compared = grid.compared;
    u32 limit = grid.limit;
    bool zero = grid.valid == 0;
    bool negative = false; /* validity is only 0 or 1 */
    bool carry = compared >= limit;
    bool overflow = (((compared ^ limit) & (compared ^ (compared - limit))) >> 31) != 0;

    return (call_object_isValidPanel_result_object_isCurrentPanelValid){grid.valid, grid.row, zero,
                                                                        negative,   carry,    overflow};
}

/* Battle object in, validity result and row out, plus the grid check's flags. */
Next object_isCurrentPanelValid(void) {
    call_object_isValidPanel_result_object_isCurrentPanelValid res = check_current_panel(G(BattleObject, R5));
    R0 = res.resultX;
    R1 = res.resultY;
    SET_FLAGS_NZ(res.resultX);
    cpu.c = res.c;
    cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── object_checkPanelParameters ── */
PanelQuery query_panel(u32 panelX, u32 panelY);

/* object_checkPanelParameters: 0800CC86-0800CCA6 THUMB
 *
 * Does the panel at (object, aux) pass the flag test? The panel's flags word
 * must be non-empty, must have none of the wanted-clear bits, and must have
 * all of the wanted-set bits. Returns 1 if it passes, else 0.
 *
 * The final C and V flags depend on the path taken:
 *   - flags empty or forbidden bit set:
 *                             C and V stay as the panel lookup left them
 *   - otherwise:              C and V come from CMP(masked, wanted_set)
 */

/* checked_index is set from the last find_panel_parameters call. */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index) {
    PanelQuery panel_query = query_panel(object, aux);
    *checked_index = panel_query.checkedIndex;
    PanelLookup_object_getPanelParameters panel = panel_query.lookup;
    PanelTest test;
    u32 lhs = 0;
    u32 rhs = 1;

    test.check.result = 0;
    test.keeps_lookup_flags = true;

    if (panel.flags != 0 && (panel.flags & wanted_clear) == 0) {
        /* Panel has flags and none are forbidden: check the wanted ones. */
        lhs = panel.flags & wanted_set;
        rhs = wanted_set;
        test.keeps_lookup_flags = false;
        if (lhs == rhs) {
            test.check.result = 1;
        }
    }

    test.check.cmp_lhs = lhs;
    test.check.cmp_rhs = rhs;
    test.check.panel_aux = panel.extra;
    if (test.keeps_lookup_flags) { /* no compare ran: the addition of the lookup's bounds check stands */
        u32 sum = panel_query.flagLhs + panel_query.flagRhs;
        test.carry = sum < panel_query.flagLhs;
        test.overflow = ((~(panel_query.flagLhs ^ panel_query.flagRhs) & (panel_query.flagLhs ^ sum)) >> 31) != 0;
    } else {
        test.carry = lhs >= rhs;
        test.overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    }
    return test;
}

/* The same for callers that do not need checked_index. */
PanelTest test_panel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    u32 checked_index = 0;
    return test_panel_with_checked_index(object, aux, wanted_set, wanted_clear, &checked_index);
}

/* The panel test for C callers. */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    u32 checked_index = 0;
    return test_panel_with_checked_index(object, aux, wanted_set, wanted_clear, &checked_index).check;
}

/* object_checkPanelParameters(object, aux, wanted set, wanted clear) -> result */
Next object_checkPanelParameters(void) {
    PanelTest test = test_panel_with_checked_index(R0, R1, R2, R3, &R3);
    R2 = A__object_getPanelDataOffset + 1; /* what the call leaves there */
    R0 = test.check.result;
    R1 = test.check.panel_aux;
    SET_FLAGS_NZ(R0);
    cpu.c = test.carry;
    cpu.v = test.overflow;
    RETURN_TO_CALLER();
}

/* ── object_isCurrentPanelSolid ── */
u32 object_panelSolidBits(u32 object, u32 position);

/* The solid bit of the panel the battle object stands on, or 0. */
u32 check_current_panel_solid(BattleObject *obj) {
    return object_panelSolidBits(obj->PanelX, obj->PanelY);
}

Next object_isCurrentPanelSolid(void) {
    R0 = check_current_panel_solid(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_isPanelSolid ── */
/* Mask for the panel-solid bit in the value returned by get_panel_parameters. */
#define PANEL_SOLID_BIT 0x10u

/* Returns the status flags word of the panel at the given coordinates, or 0 if off the field. */
PanelQuery query_panel(u32 panelX, u32 panelY);

/* Returns PANEL_SOLID_BIT if the panel at this position is solid, else 0.
 * Caveat: the original's C and V flags came from the panel lookup. This direct call
 * returns only the status word, so those flags are not reproduced here. The adapter
 * sets only N and Z, as before.
 * checked_index is set from the last get_panel_parameters call. */
u32 object_panelSolidBits_with_checked_index(u32 object, u32 position, u32 *checked_index) {
    PanelQuery panel_query = query_panel(object, position);
    *checked_index = panel_query.checkedIndex;
    u32 panel_status = panel_query.lookup.flags;
    return panel_status & PANEL_SOLID_BIT;
}

/* The same for callers that do not need checked_index. */
u32 object_panelSolidBits(u32 object, u32 position) {
    u32 checked_index = 0;
    return object_panelSolidBits_with_checked_index(object, position, &checked_index);
}

Next object_isPanelSolid(void) {
    R0 = object_panelSolidBits_with_checked_index(R0, R1, &R3);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_highlightCurrentCollisionPanels ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

/* Highlights the panel region that the object's collision data describes, around
 * the collision's panel. The object's direction flip is XORed into its alliance
 * to pick the mirroring of the region. */
HighlightRegionLeftovers highlight_collision_region(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 panelX = collision->PanelX;
    u32 panelY = collision->PanelY;
    u32 region = collision->Region;
    u32 flip = object->Alliance ^ object->DirectionFlip;

    return highlight_panel_region(panelX, panelY, region, flip);
}

void highlight_current_collision_panels(BattleObject *object) {
    highlight_collision_region(object);
}

/* Entry point: object in r5. */
Next object_highlightCurrentCollisionPanels(void) {
    u32 saved_lr = LR;
    HighlightRegionLeftovers leftovers = highlight_collision_region(G(BattleObject, R5));
    R1 = leftovers.highlighted;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelRegion ── */
u32 flip_direction(u32 a, u32 b);
PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);

enum {
    PANEL_LIST_END_object_highlightPanelRegion = 0x7F, /* column offset that ends a shape's list */
};

/* One panel of a shape, relative to its origin; layout as this function uses it.
 * The first byte is also read unsigned to find the end of the list. */
typedef struct {
    union {
        u8 endMarker;
        s8 column;
    };
    s8 row;
} PanelOffset_object_highlightPanelRegion;

/* Highlight every panel of a shape, placed relative to (panelX, panelY).
 * shape indexes PanelOffsetListsPointerTable; each list holds signed (column, row)
 * byte pairs and ends with PANEL_LIST_END_object_highlightPanelRegion.
 * flipArgs packs the two arguments of flip_direction (low byte, and the rest
 * above it); its result mirrors the column offsets. */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs) {
    u32 flipSide = flipArgs & 0xFF;
    u32 flipMode = flipArgs >> 8;
    u32 columnDirection = flip_direction(flipSide, flipMode);
    const PanelOffset_object_highlightPanelRegion *offset =
        (const PanelOffset_object_highlightPanelRegion *)PanelOffsetListsPointerTable[shape];

    /* values handed back if the list is empty: the flip mode, and the shape's
     * byte position in the pointer table */
    HighlightRegionLeftovers result = {shape << 2, flipMode, flipMode};

    while (offset->endMarker != PANEL_LIST_END_object_highlightPanelRegion) {
        u32 column = panelX + offset->column * columnDirection;
        u32 row = offset->row + panelY;
        PanelHighlight panel = highlight_panel_with_lookup(column, row, panelY, result.row_index_or_flip_mode);

        result.highlighted = panel.highlight.highlighted;
        result.row_or_lookup_address = panel.lookupRoutine;
        result.row_index_or_flip_mode = panel.checkedIndex;
        offset++;
    }
    return result;
}

/* object_highlightPanelRegion(r0 = panel x, r1 = panel y, r2 = shape, r3 = flip args) */
Next object_highlightPanelRegion(void) {
    HighlightRegionLeftovers result = highlight_panel_region(R0, R1, R2, R3);
    R0 = PANEL_LIST_END_object_highlightPanelRegion; /* the terminator that ended the loop */
    R1 = result.highlighted;
    R2 = result.row_or_lookup_address;
    R3 = result.row_index_or_flip_mode;
    SET_FLAGS_CMP(R0, PANEL_LIST_END_object_highlightPanelRegion);
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelRegionBlue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection_object_highlightPanelRegionBlue(u32 a, u32 b) {
    return flip_direction(a, b);
}

u32 highlight_panel_blue(u32 panel, u32 slot);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
typedef struct {
    u32 result;
    u32 panel_aux;
} call_object_checkPanelParameters_result_object_highlightPanelRegionBlue;
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline call_object_checkPanelParameters_result_object_highlightPanelRegionBlue
call_object_checkPanelParameters_object_highlightPanelRegionBlue(u32 object, u32 aux, u32 wanted_set,
                                                                 u32 wanted_clear) {
    PanelCheckResult_object_checkPanelParameters result = check_panel_flags(object, aux, wanted_set, wanted_clear);
    return (call_object_checkPanelParameters_result_object_highlightPanelRegionBlue){result.result, result.panel_aux};
}

enum {
    PANEL_OFFSET_LIST_END = 0x7F,
    REGION_BY_PARAMETERS = 0x80, /* region id bit: pick panels by their flags, not by offset list */
    REGION_FILTER_INDEX_MASK = REGION_BY_PARAMETERS - 1,
    FIELD_COLUMNS = 6,
    FIELD_ROWS = 3
};

/* One entry of a panel offset list (layout as this function uses it). */
typedef struct {
    s8 column; /* PANEL_OFFSET_LIST_END closes the list */
    s8 row;
} PanelOffset_object_highlightPanelRegionBlue;

/* Highlight blue every panel in an offset list, relative to (baseX, baseY).
 * The X offsets are mirrored according to the attacker's facing direction.
 * Returns the flip flag if the list is empty, else what the last highlight returned.
 * The two out values are the caller-visible leftovers; the highlight may replace them. */
static u32 highlight_offset_list_blue(u32 baseX, u32 baseY, u32 region, u32 facing, u32 *tableOffsetOrRowOut,
                                      u32 *flipOut) {
    u32 side = facing & 0xFF;
    u32 flip = facing >> 8;
    u32 direction = call_object_getFlipDirection_object_highlightPanelRegionBlue(side, flip);
    u32 tableOffset = region << 2;
    const PanelOffset_object_highlightPanelRegionBlue *offset = (const PanelOffset_object_highlightPanelRegionBlue *)
        PanelOffsetListsPointerTable[tableOffset / sizeof(*PanelOffsetListsPointerTable)];
    u32 lastPanelValue = flip;

    *tableOffsetOrRowOut = tableOffset;
    *flipOut = flip;

    while (offset->column != PANEL_OFFSET_LIST_END) {
        u32 x = baseX + offset->column * direction;
        u32 y = offset->row + baseY;
        *tableOffsetOrRowOut = baseY;
        lastPanelValue = highlight_panel_blue(x, y);
        offset++;
    }
    return lastPanelValue;
}

/* Highlight blue every panel of the field whose parameters match the region's filter.
 * Returns what the last panel check or highlight left, and gives out the filter's two flag sets. */
static u32 highlight_matching_panels_blue(u32 region, u32 *requiredOut, u32 *forbiddenOut) {
    const Rec_byte_8019C34 *filter = &byte_8019C34[region & REGION_FILTER_INDEX_MASK];
    u32 required = filter->unk_00;
    u32 forbidden = filter->unk_04;
    u32 lastPanelValue = 0;

    for (s32 y = 1; y <= FIELD_ROWS; y++) {
        for (s32 x = 1; x <= FIELD_COLUMNS; x++) {
            call_object_checkPanelParameters_result_object_highlightPanelRegionBlue check =
                call_object_checkPanelParameters_object_highlightPanelRegionBlue(x, y, required, forbidden);
            lastPanelValue = check.panel_aux;
            if (check.result != 0) {
                lastPanelValue = highlight_panel_blue(x, y);
            }
        }
    }

    *requiredOut = required;
    *forbiddenOut = forbidden;
    return lastPanelValue;
}

static u32 highlight_panel_region_blue(u32 baseX, u32 baseY, u32 region, u32 facing, u32 *tableOffsetRowOrSetOut,
                                       u32 *flipOrFilterClearOut) {
    if (region & REGION_BY_PARAMETERS) {
        return highlight_matching_panels_blue(region, tableOffsetRowOrSetOut, flipOrFilterClearOut);
    }
    return highlight_offset_list_blue(baseX, baseY, region, facing, tableOffsetRowOrSetOut, flipOrFilterClearOut);
}

/* object_highlightPanelRegionBlue(r0 = panel X, r1 = panel Y, r2 = region id,
 * r3 = side | flip << 8) */
Next object_highlightPanelRegionBlue(void) {
    R1 = highlight_panel_region_blue(R0, R1, R2, R3, &R2, &R3);
    RETURN_TO_CALLER();
}
