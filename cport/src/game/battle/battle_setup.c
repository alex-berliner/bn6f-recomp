/*
 * battle/battle_setup.c
 * Prepares a battle: memory, video, and the spawn of player, enemies and mystery data from the battle settings.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── initBattleStructsAndVram_80071D4 ── */
void zero_fill_by_word(u32 dest, u32 size);
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
void zero_fill_by_eight_words(u32 dest, u32 size);
u32 set_primary_toolkit_pointers_SetPrimaryToolkitPointersWrapper(void);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_sub_8005F78(void);
u32 get_battle_mode(void);
void palette_init_transfer_state(void);
void init_sprite_projection(void);
void set_flags32_bits(u32 bits);
void clear_enemy_fadein_list(void);
u32 fifo_clearWriteCounter(void);
void load_scene_gfx(void);
void clear_scroll_cb_counters(void);
void init_puzzle_field_bg_and_anims(void);
InitTablesResult init_toolkit_display_tables(void);
void reset_printer_state(void);
void clear_eStruct2038160(void);
u32 reset_ai_data_slots(void);
void init_navi_stats_by_index(u32 index);
void clear_block_203CF00(void);
void battle_init_type_and_field(void);
void init_both_id_lists(void);
void clear_shared_block_800AB70(void);
void clear_work_block(void);
void play_sfx_0c(void);
void clear_battle_paused(void);
void clear_three_ram_bytes(void);
void init_battle_work_area(void);
void clear_battle_work_buffer(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void eOWPlayerObject_setUnk04(u32 value);
void set_ow_player_object_field06(u16 value);
void set_ow_player_object_end(u8 value);
void clear_cancel_request_byte(void);
void init_state_counters_100(u32 table_index);

enum {
    BATTLE_WORK_BYTES = 0x6AA0, /* from dword_2033000 on */
    EWRAM_END = 0x02040000,
    BATTLE_START_FLAG = 1,
    BATTLE_SELECTION_BYTES = 0x10,
    BG_TILE_ID_BLOCK_BYTES = 0x800,
    BATTLE_BG_BLOCKS = 3, /* the blocks behind the first */
    BATTLE_OBJ_VRAM_START = 0x6014000,

    EVENT_1733_GROUP = 0x17,
    EVENT_1733_BIT = 0x33,
    EVENT_1735_GROUP = 0x17,
    EVENT_1735_BIT = 0x35,
};

/* The custom screen's record at the start of a battle, layout as this function uses it. */
typedef struct {
    u32 NextVram;
    u32 NextEntry;
    u8 Entries[];
} CustomScreenUploads;

/* Reset everything a battle uses and start it with `settings`. After an escape event 1735 keeps its state. */
void init_battle(BattleSettingsRecord *settings, bool keep_event_1735) {
    BattleState *battle = eToolkit.BattleStatePtr;
    CustomScreenUploads *uploads = (CustomScreenUploads *)&eS20364C0;

    zero_fill_by_word((uintptr_t)battle, sizeof(BattleState));
    battle->BattleSettings = settings;
    battle->PauseFlag = TRUE;

    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_sub_8005F78();
    if (get_battle_mode() == BATTLE_MODE_CROSSOVER) {
        init_sprite_projection();
    } else {
        palette_init_transfer_state();
    }
    set_flags32_bits(BATTLE_START_FLAG);
    clear_enemy_fadein_list();
    battle->PanelSelectedCount = 1;
    zero_fill_bytes_ZeroFillByByte((u8 *)dword_2036820, BATTLE_SELECTION_BYTES);
    zero_fill_by_eight_words((uintptr_t)eToolkit.iBGTileIdBlocks_Ptr + BG_TILE_ID_BLOCK_BYTES,
                             BATTLE_BG_BLOCKS * BG_TILE_ID_BLOCK_BYTES);
    eCamera.pad_4C[0] = 0; /* the player's side: left */

    fifo_clearWriteCounter();
    load_scene_gfx();
    clear_scroll_cb_counters();
    init_puzzle_field_bg_and_anims();
    init_toolkit_display_tables();
    reset_printer_state();
    clear_eStruct2038160();
    reset_ai_data_slots();
    init_navi_stats_by_index(0);
    init_navi_stats_by_index(1);
    clear_block_203CF00();
    battle_init_type_and_field();
    init_both_id_lists();
    clear_shared_block_800AB70();
    clear_work_block();
    play_sfx_0c();
    clear_battle_paused();
    clear_three_ram_bytes();
    init_battle_work_area();
    clear_battle_work_buffer();

    uploads->NextVram = BATTLE_OBJ_VRAM_START;
    uploads->NextEntry = (uintptr_t)uploads->Entries;

    story_flag_clear_from_immediate(EVENT_1733_GROUP, EVENT_1733_BIT);
    if (!keep_event_1735) {
        story_flag_clear_from_immediate(EVENT_1735_GROUP, EVENT_1735_BIT);
    }

    eOWPlayerObject_setUnk04(0);
    set_ow_player_object_field06(0);
    set_ow_player_object_end(0);
    clear_cancel_request_byte();
    init_state_counters_100(0);
    init_state_counters_100(1);
}

/* Clear the battle's memory, then start the battle with `settings`. */
void init_battle_structs_and_vram(BattleSettingsRecord *settings) {
    zero_fill_by_word((uintptr_t)dword_2033000, BATTLE_WORK_BYTES);
    zero_fill_by_word(A_unk_2039ADC, A_eNaviStats203CCE0 - A_unk_2039ADC);
    zero_fill_by_word(A_byte_203CDA8, EWRAM_END - A_byte_203CDA8);
    set_primary_toolkit_pointers_SetPrimaryToolkitPointersWrapper();
    init_battle(settings, false);
}

/* initBattleStructsAndVram_80071D4(r0 = battle settings) */
Next initBattleStructsAndVram_80071D4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_battle_structs_and_vram(G(BattleSettingsRecord, R0));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* loc_80071FE(r0 = battle settings): restart after an escape */
Next loc_80071FE(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_battle(G(BattleSettingsRecord, R0), true);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* loc_8007204(r0 = battle settings): the next round of the same battle */
Next loc_8007204(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_battle(G(BattleSettingsRecord, R0), false);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── camera_resetToOrigin_8007338 ── */
void map_tiles_reset_dimensions_to_default(void);
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

enum {
    CAMERA_RESET_MAP_GROUP = 0xF0,
    CAMERA_NO_SHAKE = 0,
};

/* Restore the default tile grid and snap the camera to the origin. */
void camera_reset_to_origin(void) {
    map_tiles_reset_dimensions_to_default();

    u32 saved_y = camera_init(0, 0, 0, CAMERA_RESET_MAP_GROUP, 0);

    /* the original hands on the Y scroll position that camera_init leaves as the source pointer */
    call_camera_writeUnk03_14_80301b2(CAMERA_NO_SHAKE, saved_y);
}

Next camera_resetToOrigin_8007338(void) {
    camera_reset_to_origin();
    RETURN_TO_CALLER();
}

/* ── battle_SpawnEnemyObjects_8007358 ── */
void spawn_battle_objects_from_config(u8 *setup_list, BattleState *battle_state);
HeldChipRollResult roll_held_chip_drop(void);

/* battle_SpawnEnemyObjects_8007358: spawns the enemy objects listed in the battle's
 * enemy setup array, then rolls the random item drops.
 * Returns the result of roll_held_chip_drop(). */
HeldChipRollResult spawn_enemy_objects(BattleState *battle_state) {
    /* the word at this offset of the battle settings is the enemy setup array */
    const Rec_spawn_enemy_objects_battle_settings *battle_settings =
        (const Rec_spawn_enemy_objects_battle_settings *)battle_state->BattleSettings;
    spawn_battle_objects_from_config(battle_settings->unk_0C_ptr, battle_state);
    return roll_held_chip_drop();
}

/* battle_SpawnEnemyObjects_8007358: no flags or results of its own to set. */
Next battle_SpawnEnemyObjects_8007358(void) {
    HeldChipRollResult roll_result = spawn_enemy_objects(G(BattleState, R5));
    R2 = roll_result.seed_or_ai_offset;
    R3 = roll_result.sign_or_version_offset;
    RETURN_TO_CALLER();
}

/* ── SpawnBattleObjectUsingBattleEntityConfig_8007368 ── */
void spawn_rock_cube(Rec_spawn_rock_cube_setup *setup);
void spawn_rock(BattleState *battle, u32 battle_address, Rec_spawn_rock_enemy_setup *enemy_setup, u32 *spawn_z);
void spawn_mystery_data(Rec_spawn_mystery_data_setup *setup);
void spawn_metal_cube(BattleState *battle, Rec_spawn_metal_cube_r6 *setup, u32 *leftover_height);
void spawn_mega_man(const u8 *enemy_setup);
GuardianObjectSpawn spawn_guardian_from_setup(Rec_spawn_guardian_from_setup_setup *setup, BattleObject *parent);
void spawn_enemy_from_setup(const Rec_spawn_enemy_from_setup_setup *setup);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    SETUP_ENTRY_BYTES = 4,
    SETUP_KIND_MASK = 0xF0, /* high nibble of an entry's first byte: what to spawn (off_80073A0) */
    SETUP_KIND_MEGA_MAN = 0x00,
    SETUP_KIND_ENEMY = 0x10,
    SETUP_KIND_MYSTERY_DATA = 0x20,
    SETUP_KIND_ROCK = 0x30,
    SETUP_KIND_NOTHING_4 = 0x40,
    SETUP_KIND_NOTHING_5 = 0x50,
    SETUP_KIND_OBJECT_41 = 0x60,
    SETUP_KIND_OBJECT_9C = 0x70,
    SETUP_KIND_ROCK_CUBE = 0x80,
    SETUP_KIND_GUARDIAN = 0x90,
    SETUP_KIND_METAL_CUBE = 0xA0,
    SETUP_KIND_END = 0xF0,
    ACTOR_LIST_BYTES = sizeof(eBattleState.AlivePlayerActors) + sizeof(eBattleState.AliveOpponentActors)
};

/* Spawn what a battle's setup list names, then remember which actors the battle started with. */
void spawn_battle_objects_from_config(u8 *setup_list, BattleState *battle_state) {
    u32 height; /* what the panel lookup leaves: nobody needs it here */

    for (u8 *entry = setup_list; (*entry & SETUP_KIND_MASK) != SETUP_KIND_END; entry += SETUP_ENTRY_BYTES) {
        switch (*entry & SETUP_KIND_MASK) {
        case SETUP_KIND_MEGA_MAN:
            spawn_mega_man(entry);
            break;
        case SETUP_KIND_ENEMY:
            spawn_enemy_from_setup((const Rec_spawn_enemy_from_setup_setup *)entry);
            break;
        case SETUP_KIND_MYSTERY_DATA:
            spawn_mystery_data((Rec_spawn_mystery_data_setup *)entry);
            break;
        case SETUP_KIND_ROCK:
            spawn_rock(battle_state, (uintptr_t)battle_state, (Rec_spawn_rock_enemy_setup *)entry, &height);
            break;
        case SETUP_KIND_ROCK_CUBE:
            spawn_rock_cube((Rec_spawn_rock_cube_setup *)entry);
            break;
        case SETUP_KIND_GUARDIAN:
            spawn_guardian_from_setup((Rec_spawn_guardian_from_setup_setup *)entry, (BattleObject *)battle_state);
            break;
        case SETUP_KIND_METAL_CUBE:
            spawn_metal_cube(battle_state, (Rec_spawn_metal_cube_r6 *)entry, &height);
            break;
        case SETUP_KIND_NOTHING_4:
        case SETUP_KIND_NOTHING_5:
            break;
        case SETUP_KIND_OBJECT_41: /* no list holds these two: their handlers are dead code */
        case SETUP_KIND_OBJECT_9C:
        default: /* past the handler table */
            break;
        }
    }

    battle_state->HeldChipIndex = battle_state->AliveActorCounts;

    BattleState *battle = eToolkit.BattleStatePtr;
    copy_words_CopyWords((uintptr_t)battle->AlivePlayerActors, (uintptr_t)battle->PlayerActors, ACTOR_LIST_BYTES);
}

/* Entry point: r0 = EnemySetup list, r5 = battle state */
Next SpawnBattleObjectUsingBattleEntityConfig_8007368(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_battle_objects_from_config(G(u8, R0), G(BattleState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawnMegaMan_80073CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

void spawn_battle_object(u32 panel_x, u32 panel_y, u32 alliance);

/* spawnMegaMan_80073CC: 080073CC-080073E2 THUMB, bn6f asm00_1.s:9260 */

enum {
    ENEMY_SETUP_PANEL_X_MASK = 0x7,
    ENEMY_SETUP_ALLIANCE_MASK = 1,
};

/* Spawn Mega Man on the panel and side encoded in his EnemySetup entry. */
void spawn_mega_man(const u8 *enemy_setup) {
    u32 position = enemy_setup[1];
    u32 panel_y = position >> 4;
    u32 panel_x = position & ENEMY_SETUP_PANEL_X_MASK;
    u32 alliance = enemy_setup[0] & ENEMY_SETUP_ALLIANCE_MASK;

    spawn_battle_object(panel_x, panel_y, alliance);
}

/* spawnMegaMan_80073CC(r6 = EnemySetup*) */
Next spawnMegaMan_80073CC(void) {
    spawn_mega_man(G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── spawnEnemy_80073E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
u32 adjust_enemy_index(u32 enemy_idx);
void spawn_enemy_battle_object(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance, BattleObject *bubbleSource);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

enum {
    BATTLE_EFFECT_NO_RARITY_ROLL = 0x8000, /* GetBattleEffects bit that skips the encounter rarity step */
    SETUP_PANEL_X_MASK = 0x7,              /* panel column bits of the position byte */
    SETUP_ENEMY_IDX_HIGH_MASK = 0xF        /* bits of the last byte that extend the enemy index */
};

/* Spawn the enemy described by an EnemySetup entry:
 *   byte 0, bit 0:      alliance
 *   byte 1:             panel X (bits 0-2), panel Y (bits 4-7)
 *   byte 2 and byte 3:  12-bit enemy index (viruses, and navis above 0xFF) */
void spawn_enemy_from_setup(const Rec_spawn_enemy_from_setup_setup *setup) {
    u32 position = setup->unk_01;
    u32 panel_x = position & SETUP_PANEL_X_MASK;
    u32 panel_y = position >> 4;
    u32 enemy_idx = setup->unk_02 + ((setup->unk_03 & SETUP_ENEMY_IDX_HIGH_MASK) << 8);
    u32 alliance = setup->unk_00 & 1;

    if (!(call_GetBattleEffects() & BATTLE_EFFECT_NO_RARITY_ROLL)) {
        /* the rarity step may replace the enemy index */
        enemy_idx = adjust_enemy_index(enemy_idx);
    }

    spawn_enemy_battle_object(enemy_idx, panel_x, panel_y, alliance, NULL);
}

/* spawnEnemy_80073E2(r6 = EnemySetup*) -> r4 = 0; r5 to r7 are preserved */
Next spawnEnemy_80073E2(void) {
    u32 caller_r5 = R5, setup = R6, caller_r7 = R7;
    spawn_enemy_from_setup(G(Rec_spawn_enemy_from_setup_setup, setup));
    R4 = 0; /* the spawned enemy has no bubble source */
    R5 = caller_r5, R6 = setup, R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── spawnMysteryData_8007424 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
void spawn_type_a9_object_at_panel(u32 panel_x, u32 panel_y, u32 element, u32 extra);

u32 pick_random_halfword_from_table_entry(u32 table_index);
/* generated wrapper: rng_pickRandomHalfwordFromTableEntry_80DA9FE calls its typed function pick_random_halfword_from_table_entry directly (C values, no guest registers) */
static inline u32 call_rng_pickRandomHalfwordFromTableEntry_80DA9FE(u32 table_index) {
    return pick_random_halfword_from_table_entry(table_index);
}

enum {
    SPAWN_ROLL_RANGE = 15, /* the spawn roll is 0..14 */
    PANEL_X_MASK = 7       /* panel column bits of the packed panel byte */
};

/* Battle-start mystery data: roll once against byte 2 of the EnemySetup record.
 * If that byte beats the roll, spawn a mystery-data object on the panel packed
 * in byte 1, with random contents from the table row selected by the high
 * nibble of byte 2. */
void spawn_mystery_data(Rec_spawn_mystery_data_setup *setup) {
    u32 roll = step_positive_rng().value % SPAWN_ROLL_RANGE;
    u8 spawn_byte = setup->unk_02;

    if (spawn_byte <= roll) {
        return;
    }

    u32 table_index = spawn_byte >> 4;
    u32 contents = call_rng_pickRandomHalfwordFromTableEntry_80DA9FE(table_index);

    /* Byte 1: high nibble is the panel row, low 3 bits are the panel column. */
    u8 panel_byte = setup->unk_01;
    u32 panel_y = panel_byte >> 4;
    u32 panel_x = panel_byte & PANEL_X_MASK;

    spawn_type_a9_object_at_panel(panel_x, panel_y, 0, contents);
}

/* spawnMysteryData_8007424: r6 = EnemySetup* -> r4 r5 r6 r7 (all unchanged) */
Next spawnMysteryData_8007424(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    spawn_mystery_data(G(Rec_spawn_mystery_data_setup, R6));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── spawnRock_8007450 ── */
PanelQuery query_panel(u32 panelX, u32 panelY);
u32 spawn_panel_object_sub_80D2430(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 alliance, u32 damage,
                                   u32 extra_vars);

enum {
    ROCK_SLOTS_OFFSET = 0xB8, /* the two rock slots within the battle data */
    ROCK_SLOT_COUNT = 2,
    PANEL_COLUMN_MASK = 7,      /* setup position byte: column in bits 0-2, row in bits 4-7 */
    PANEL_ALLIANCE_FLAG = 0x20, /* panel parameter bit that gives the rock its alliance */
    ROCK_DAMAGE = 0xC8
};

/* layout as this function uses it: the battle state with its two rock object slots */
typedef struct {
    u8 pad_00[ROCK_SLOTS_OFFSET];
    u32 RockSlots[ROCK_SLOT_COUNT];
} SpawnRockBattleData;

/* Spawn a rock on the panel given by the enemy setup entry and store the new
 * object in a rock slot. Nothing is spawned if both slots are in use.
 * battle_address is the game address of the battle state, which the rock needs
 * to find its slot. spawn_z is read only after the panel lookup: the rock's
 * height is the value the lookup leaves there. */
void spawn_rock(BattleState *battle, u32 battle_address, Rec_spawn_rock_enemy_setup *enemy_setup, u32 *spawn_z) {
    SpawnRockBattleData *data = (SpawnRockBattleData *)battle;
    u32 slot = 0;
    if (data->RockSlots[slot] != 0) {
        slot++;
        if (data->RockSlots[slot] != 0) {
            return;
        }
    }

    u32 position = enemy_setup->unk_01;
    PanelQuery panel_query = query_panel(position & PANEL_COLUMN_MASK, position >> 4);
    *spawn_z = panel_query.checkedIndex;
    PanelLookup_object_getPanelParameters panel = panel_query.lookup;
    u32 alliance = (panel.flags & PANEL_ALLIANCE_FLAG) >> 5;

    /* the position byte is read again, as in the original */
    position = enemy_setup->unk_01;
    u32 column = position & PANEL_COLUMN_MASK;
    u32 slot_address = battle_address + ROCK_SLOTS_OFFSET + slot * sizeof(data->RockSlots[0]);
    data->RockSlots[slot] =
        spawn_panel_object_sub_80D2430(column, position >> 4, 0, *spawn_z, alliance, ROCK_DAMAGE, slot_address);
}

/* spawnRock_8007450(r5 = battle data, r6 = enemy setup entry)
 * r4, r5, r6 and r7 are preserved across the call. */
Next spawnRock_8007450(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_rock(G(BattleState, R5), R5, G(Rec_spawn_rock_enemy_setup, R6), &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawnMetalCube_800748A ── */
PanelQuery query_panel(u32 panelX, u32 panelY);
battle_spawn_result spawn_battle_object_sub_80D85F0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 alliance,
                                                    u32 caller_object, u32 damage, u32 extra_word);

/* spawnMetalCube_800748A: 0800748A-080074C4 THUMB (bn6f asm00_1.s:9394)
 *
 * Spawns a metal cube into the battle state's two-slot cube pair.
 * Nothing happens if both slots are in use. Otherwise the cube is created on
 * the setup entry's panel, with the alliance taken from that panel's flags,
 * and its handle is stored in the first free slot.
 */

enum {
    METAL_CUBE_SLOTS_OFFSET = 0xB8,
    PANEL_COLUMN_MASK_spawnMetalCube_800748A =
        0x7,                    /* low bits of the packed panel position; the row is the high nibble */
    PANEL_ALLIANCE_MASK = 0x20, /* panel flags bit giving the side the panel belongs to */
    PANEL_ALLIANCE_SHIFT = 5,
    METAL_CUBE_DURABILITY = 0x64 /* damage/stamina counter of a new cube */
};

/* layout as this function uses it: the metal cube handles kept in the battle state */
typedef struct {
    u8 pad_00[METAL_CUBE_SLOTS_OFFSET];
    u32 cube_slots[2];
} MetalCubeBattleState;

/* The spawn height is a value the panel lookup leaves behind without returning it in its
 * result, so it is read through leftover_height only after the lookup has run. */
void spawn_metal_cube(BattleState *battle, Rec_spawn_metal_cube_r6 *setup, u32 *leftover_height) {
    MetalCubeBattleState *cubes = (MetalCubeBattleState *)battle;
    u32 *free_slot;

    /* Use the first slot if free, else the second if free, else leave everything alone. */
    if (cubes->cube_slots[0] == 0) {
        free_slot = &cubes->cube_slots[0];
    } else if (cubes->cube_slots[1] == 0) {
        free_slot = &cubes->cube_slots[1];
    } else {
        return;
    }

    /* The setup entry packs the panel position into one byte. */
    u32 lookup_column = setup->unk_01 & PANEL_COLUMN_MASK_spawnMetalCube_800748A;
    u32 lookup_row = setup->unk_01 >> 4;
    PanelQuery panel_query = query_panel(lookup_column, lookup_row);
    *leftover_height = panel_query.checkedIndex;
    PanelLookup_object_getPanelParameters panel = panel_query.lookup;

    u32 alliance = (panel.flags & PANEL_ALLIANCE_MASK) >> PANEL_ALLIANCE_SHIFT;

    u32 cube_column = setup->unk_01 & PANEL_COLUMN_MASK_spawnMetalCube_800748A;
    u32 cube_row = setup->unk_01 >> 4;
    battle_spawn_result cube =
        spawn_battle_object_sub_80D85F0(cube_column, cube_row, 0, *leftover_height, alliance, (uintptr_t)battle,
                                        METAL_CUBE_DURABILITY, (uintptr_t)free_slot);

    /* Remember the new cube (0 if the spawn failed). */
    *free_slot = cube.object;
}

/* Thin entry adapter. Inputs: r5, r6, lr. Outputs: r4-r7, all as on entry. */
Next spawnMetalCube_800748A(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_metal_cube(G(BattleState, R5), G(Rec_spawn_metal_cube_r6, R6), &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_40 ── */
/*
 * nullsub_40: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C4-080074C6 THUMB, bn6f asm00_1.s:9557). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_40_typed) */
static Next L_nullsub_40(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080074C4:;
    /* 080074C4: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_40_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_40);
    LR = return_address;
}

/*
 * nullsub_40() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_40(void) {
    nullsub_40_typed();
    return DONE;
}

/* ── nullsub_41 ── */
/*
 * nullsub_41: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C6-080074C8 THUMB, bn6f asm00_1.s:9564). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_41_typed) */
static Next L_nullsub_41(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080074C6:;
    /* 080074C6: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_41_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_41);
    LR = return_address;
}

/*
 * nullsub_41() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_41(void) {
    nullsub_41_typed();
    return DONE;
}

/* ── battle_spawnType41FromSetup_80074C8 ── */
/*
 * battle_spawnType41FromSetup_80074C8: Proposed name: battle_spawnEntityByPackedId_80074C8. Builds a 17 bit object id from the two
 * setup bytes at offsets 2 and 3 of an entity config record, then passes it to the spawn helper battle_spawnType4Obj41SetAllianceFromParam2_80E5368.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C8-080074DE THUMB, bn6f asm00_1.s:9571). Contract: inputs r1 r2 r3 r6 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80074C8_typed) */
static Next L_battle_spawnType41FromSetup_80074C8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, lr = LR;
L_080074C8:;
    /* 080074C8: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080074CA: mov r4, #1 */
    r4 = 1;
    /* 080074CC: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080074CE: ldrb r0, [r6,#2] */
    r0 = LD8(r6 + 2);
    /* 080074D0: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080074D2: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080074D4: ldrb r0, [r6,#3] */
    r0 = LD8(r6 + 3);
    /* 080074D6: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080074D8: bl battle_spawnType4Obj41SetAllianceFromParam2_80E5368 */
    {
        R4 = r4;
        SYNC_SNAP(R6) LR = (u32)0x80074DC | 1u;
        CALL_LEAF(battle_spawnType4Obj41SetAllianceFromParam2_80E5368, 0x80074DC);
        SYNC_CHECK(0x80074DC, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80074DC);
    }
    /* 080074DC: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80074C8_typed(u32 a1, u32 a2, u32 a3, u32 a6) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnType41FromSetup_80074C8);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnType41FromSetup_80074C8(r1 = a1, r2 = a2, r3 = a3, r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_spawnType41FromSetup_80074C8(void) {
    R0 = sub_80074C8_typed(R1, R2, R3, R6);
    return DONE;
}

/* ── battle_unpackSetupEntryForSub80D8D5A_80074DE ── */
/*
 * battle_unpackSetupEntryForSub80D8D5A_80074DE: Proposed name: battle_unpackSetupBytesAndSpawn_80074DE. Unpacks several bit fields from the
 * entity config bytes at offsets 1 and 2 and passes them as arguments to the spawn routine battle_spawnType3Object9CWithHp_80D8D5A.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074DE-080074FA THUMB, bn6f asm00_1.s:9587). Contract: inputs r6 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80074DE_typed) */
static Next L_battle_unpackSetupEntryForSub80D8D5A_80074DE(void) {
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
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, lr = LR;
L_080074DE:;
    /* 080074DE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080074E0: ldrb r0, [r6,#1] */
    r0 = LD8(r6 + 1);
    /* 080074E2: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 080074E4: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 080074E6: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 080074E8: mov r2, r1 */
    r2 = r1;
    /* 080074EA: mov r1, r0 */
    r1 = r0;
    /* 080074EC: ldrb r3, [r6,#2] */
    r3 = LD8(r6 + 2);
    /* 080074EE: lsr r4, r3, #7 */
    r4 = (r3 >> 7);
    /* 080074F0: lsl r3, r3, #0x19 */
    r3 = (r3 << 25);
    /* 080074F2: lsr r3, r3, #0x16 */
    r3 = (r3 >> 22);
    /* 080074F4: bl battle_spawnType3Object9CWithHp_80D8D5A */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R6) LR = (u32)0x80074F8 | 1u;
        CALL_LEAF(battle_spawnType3Object9CWithHp_80D8D5A, 0x80074F8);
        SYNC_CHECK(0x80074F8, R6);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80074F8);
    }
    /* 080074F8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80074DE_typed(u32 a6) {
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_unpackSetupEntryForSub80D8D5A_80074DE);
    LR = return_address;
    return R0;
}

/*
 * battle_unpackSetupEntryForSub80D8D5A_80074DE(r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_unpackSetupEntryForSub80D8D5A_80074DE(void) {
    R0 = sub_80074DE_typed(R6);
    return DONE;
}

/* ── spawnRockCube_80074FA ── */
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

FieldPanelSpawnResult spawn_field_panel_object(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                               u32 damage);
/* generated wrapper: battle_spawnFieldPanelObject calls its typed function spawn_field_panel_object directly (C values, no guest registers) */
static inline void call_battle_spawnFieldPanelObject(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                                     u32 damage) {
    spawn_field_panel_object(panelX, panelY, alliance, spawnZ, spawnParams, damage);
}

enum {
    PANEL_X_MASK_spawnRockCube_80074FA = 7, /* panel column bits of the packed position */
    PANEL_Y_SHIFT = 4,                      /* panel row is in the high nibble */
    ROCK_CUBE_BASE_PARAMS = 0x30000,        /* spawn parameter word; the variant is added to it */
    ROCK_CUBE_DAMAGE = 0xC8
};

/* Place a rock cube on the panel named by an enemy setup entry.
 * Setup byte 1 packs the panel position (X in the low 3 bits, Y in the high nibble),
 * and byte 2 is the cube's variant. The cube takes the alliance of the panel it is on. */
void spawn_rock_cube(Rec_spawn_rock_cube_setup *setup) {
    u32 packed_pos = setup->unk_01;
    u32 panel_x = packed_pos & PANEL_X_MASK_spawnRockCube_80074FA;
    u32 panel_y = packed_pos >> PANEL_Y_SHIFT;

    PanelData *panel = call_object_getPanelDataOffset(panel_x, panel_y).panel;
    u32 alliance = panel->Alliance;

    u32 variant = setup->unk_02;

    call_battle_spawnFieldPanelObject(panel_x, panel_y, alliance, variant, ROCK_CUBE_BASE_PARAMS + variant,
                                      ROCK_CUBE_DAMAGE);
}

/* spawnRockCube_80074FA(r6 = enemy setup entry); r4 and r6 are kept,
 * r5 and r7 are whatever battle_spawnFieldPanelObject leaves. */
Next spawnRockCube_80074FA(void) {
    u32 saved_r4 = R4;
    u32 setup = R6;
    spawn_rock_cube(G(Rec_spawn_rock_cube_setup, setup));
    R4 = saved_r4;
    R6 = setup;
    RETURN_TO_CALLER();
}

/* ── spawnGuardian_800751C ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
GuardianObjectSpawn spawn_guardian_object(u32 panel_x, u32 panel_y, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_params,
                                          BattleObject *parent, u32 damage);

enum {
    SETUP_PANEL_X_MASK_spawnGuardian_800751C = 7, /* panel column in the packed position byte */
    SETUP_PANEL_Y_SHIFT = 4,                      /* panel row is the high nibble */
    GUARDIAN_SPAWN_PARAMS = 1,
    GUARDIAN_DAMAGE = 0xA800C8 /* damage value of every guardian */
};

/* Spawn the guardian object described by an EnemySetup record.
 * The second byte packs the panel position, the third is passed on to the new object.
 * The guardian takes the alliance of the panel it appears on. */
GuardianObjectSpawn spawn_guardian_from_setup(Rec_spawn_guardian_from_setup_setup *setup, BattleObject *parent) {
    u8 packed_position = setup->unk_01;
    u32 panel_y = packed_position >> SETUP_PANEL_Y_SHIFT;
    u32 panel_x = packed_position & SETUP_PANEL_X_MASK_spawnGuardian_800751C;

    PanelData *panel_data = panel_data_lookup(panel_x, panel_y).panelData;
    u32 alliance = panel_data->Alliance;
    u32 spawn_slot = setup->unk_02;

    return spawn_guardian_object(panel_x, panel_y, alliance, spawn_slot, GUARDIAN_SPAWN_PARAMS, parent,
                                 GUARDIAN_DAMAGE);
}

/* spawnGuardian_800751C: r5 = parent object, r6 = EnemySetup pointer. */
Next spawnGuardian_800751C(void) {
    u32 parent = R5;

    GuardianObjectSpawn spawn =
        spawn_guardian_from_setup(G(Rec_spawn_guardian_from_setup_setup, R6), G(BattleObject, parent));

    R2 = spawn.displaced_or_panel_y;
    R3 = spawn.spare_or_spawn_arg;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnNaviOnPanel_800753C ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
AIDataAlloc create_ai_data(u32 passThrough);
UnscalableResult release_battle_object_memory(BattleObject *obj);
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
u32 register_alive_actor(BattleObject *actor);
u32 free_ai_data_bits(Rec_free_ai_data_bits_aiData *aiData);
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
u8 *lookup_enemy_struct1(u32 enemy_index);
u32 add_alliance_entry(BattleObject *obj);

enum {
    NAVI_STAT_NAVI_INDEX = 0x29, /* byte of the navi stats: which navi it is */
    FIRST_NAVI_NAME_ID = 0x1A0,
    UNKNOWN_ACTOR_TYPE = 2,          /* until the table below gives the real one */
    NAVI_STRUCT1_PALETTE_STRIDE = 2, /* place in the enemy's record */
    NO_AI_SUBORDINATE = 0xFF
};

/* Spawn the navi of one side on a panel: an object, its AI data, and its place in the lists of the side's actors. */
void spawn_battle_object(u32 panel_x, u32 panel_y, u32 alliance) {
    BattleObject *navi = spawn_type1(0, 0, 0, 0, 0).object;
    if (navi == NULL) {
        return;
    }

    navi->Alliance = alliance;
    navi->PanelX = panel_x;
    navi->PanelY = panel_y;
    navi->FuturePanelX = panel_x;
    navi->FuturePanelY = panel_y;

    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panel_x, panel_y);
    navi->XCoord = position.x;
    navi->YCoord = position.y;
    navi->ZCoord = 0;
    navi->Flags |= OBJECT_FLAG_PAUSE_UPDATE;

    AIData *ai = (AIData *)create_ai_data(0).block;
    navi->AIDataPtr = ai;
    if (ai == NULL) {
        release_battle_object_memory(navi);
        return;
    }
    ai->ActorType = UNKNOWN_ACTOR_TYPE;
    navi->NameID = read_navi_stats_byte(navi->Alliance, NAVI_STAT_NAVI_INDEX).value + FIRST_NAVI_NAME_ID;

    /* no place left among the side's living actors: the object goes, though the rest is still filled in */
    if (register_alive_actor(navi) == 0) {
        free_ai_data_bits((Rec_free_ai_data_bits_aiData *)navi->AIDataPtr);
        release_battle_object_memory(navi);
    }

    u32 record_offset;
    const EnemyActorRecord *record = get_enemy_info_GetVerActorTyAndAIIdx_80182B4(navi->NameID, &record_offset);
    ai->Version_16 = record->version;
    ai->AppliedVersion = record->version;
    ai->ActorType = record->actorType;
    ai->AIIndex = record->aiIndex;
    ai->PaletteVersionStride = lookup_enemy_struct1(navi->NameID)[NAVI_STRUCT1_PALETTE_STRIDE];
    ai->AISubordinateSlot = NO_AI_SUBORDINATE;

    add_alliance_entry(navi);
}

/* battle_spawnNaviOnPanel_800753C(r0 = panel column, r1 = panel row, r2 = alliance) */
Next battle_spawnNaviOnPanel_800753C(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    spawn_battle_object(R0, R1, R2);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── loadSceneGfx_80075CA ── */
void zero_fill_by_word(u32 dest, u32 size);

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_queue_gfx_transfers_in_list(u32 dataRefs) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, dataRefs));
}

enum {
    SCENE_TILE_BUFFER_VRAM = 0x6008000, /* VRAM area cleared before the scene loads */
    SCENE_TILE_BUFFER_BYTES = 0x40,
    SCENE_TILE_SET_VRAM = 0x6001460 /* VRAM destination of the unpacked tile set */
};

/* Load this scene's graphics:
 * - clear the tile buffer in VRAM (the original clears it twice),
 * - queue the VRAM/palette transfers described by the list at off_80075F0,
 * - LZ77-decompress the tile set sceneTileSetLz77_86DDBA0 into VRAM. */
void load_scene_gfx(void) {
    zero_fill_by_word(SCENE_TILE_BUFFER_VRAM, SCENE_TILE_BUFFER_BYTES);
    zero_fill_by_word(SCENE_TILE_BUFFER_VRAM, SCENE_TILE_BUFFER_BYTES);
    call_queue_gfx_transfers_in_list(A_off_80075F0);
    bios_lz77_unpack_vram((const void *)(uintptr_t)A_sceneTileSetLz77_86DDBA0, SCENE_TILE_SET_VRAM);
}

/* loadSceneGfx_80075CA(): no arguments and no computed results */
Next loadSceneGfx_80075CA(void) {
    load_scene_gfx();
    RETURN_TO_CALLER();
}

/* ── battle_initDisplayTables_8007628 ── */
/* Table-driven init of two display memory regions from toolkit pointers.
 * Each table is a sequence of (u16 byte-offset, u16 value) pairs terminated by offset 0xFF. */

enum {
    TABLE_END = 0xFF /* offset that terminates an (offset, value) table */
};

InitTablesResult init_toolkit_display_tables(void) {
    InitTablesResult result;
    u16 offset;
    u16 value;
    u32 i;

    /* Initialize BG control / render-info registers */
    u16 *render_info = (u16 *)eToolkit.RenderInfoPtr;
    for (i = 0; (offset = word_800765C[i].unk_00) != TABLE_END; i++) {
        value = word_800765C[i].unk_02;
        render_info[offset / sizeof(u16)] = value;
    }

    /* Initialize palette / BG character-data region */
    result.base_ptr = eToolkit.Unk200f3a0_Ptr;
    u16 *char_data = (u16 *)result.base_ptr;
    for (i = 0; (offset = word_8007672[i].unk_00) != TABLE_END; i++) {
        value = word_8007672[i].unk_02;
        char_data[offset / sizeof(u16)] = value;
    }

    result.table_end = A_word_8007672 + i * sizeof(word_8007672[0]);
    result.value = value;
    return result;
}

/* battle_initDisplayTables_8007628(r10 = toolkit base) -> r0, r1, r3 */
Next battle_initDisplayTables_8007628(void) {
    InitTablesResult result = init_toolkit_display_tables();
    R0 = (u32)(uintptr_t)result.base_ptr;
    R1 = result.table_end;
    R3 = result.value;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyObject_800768C ── */
EnemyObjectSpawnOutcome spawn_enemy_object_outcome(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                                                   BattleObject *bubbleSource, u32 counterDisabled);

/* Spawn an enemy's battle object that counts for its alliance. */
void spawn_enemy_battle_object(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance, BattleObject *bubbleSource) {
    spawn_enemy_object_outcome(enemyIndex, panelX, panelY, alliance, bubbleSource, 0);
}

/* battle_spawnEnemyObject_800768C(r0 = enemy index, r1 = panel x, r2 = panel y, r3 = alliance,
 * r5 = bubble source object) -> r4 = bubble source object */
Next battle_spawnEnemyObject_800768C(void) {
    u32 bubble_source = R5, saved_r6 = R6, saved_r7 = R7;
    EnemyObjectSpawnOutcome spawn = spawn_enemy_object_outcome(R0, R1, R2, R3, G(BattleObject, bubble_source), 0);
    R0 = spawn.object;
    R3 = spawn.record_size_or_entry;
    R4 = R5 = bubble_source;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── dead_8007696 ── */
/*
 * dead_8007696: Probably an unused entry point that sets a local flag to 1 and then jumps into a shared body at
 * loc_80076A8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007696-080076A0
 * THUMB, bn6f asm00_1.s:9859). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_8007696_typed) */
static Next L_dead_8007696(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08007696: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08007698: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 0800769A: mov r4, #1 */
    r4 = 1;
    /* 0800769C: str r4, [sp,#stack_800768C_unk_10] */
    ST32(SP + stack_800768C_unk_10, r4);
    /* 0800769E: b loc_80076A8 */
    TAIL(loc_80076A8);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void dead_8007696_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_dead_8007696);
    LR = return_address;
}

/*
 * dead_8007696(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_8007696(void) {
    dead_8007696_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── battle_spawnEnemyObject ── */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);
AIDataAlloc create_ai_data(u32 passThrough);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 register_alive_actor(BattleObject *actor);
u32 free_ai_data_bits(Rec_free_ai_data_bits_aiData *aiData);
u8 *lookup_enemy_struct1(u32 enemy_index);
Struct2Lookup lookup_enemy_struct2(u32 enemy_idx);
u32 add_alliance_entry(BattleObject *obj);

enum {
    NO_CHIP = 0xFFFF,
    NO_SUBORDINATE_SLOT = 0xFF,
    ENEMY_HP_MASK = 0xFFF,    /* low 12 bits of the stats halfword */
    ENEMY_ELEMENT_SHIFT = 12, /* the element is in the top 4 bits */
    INITIAL_STAMINA_COUNTER_DISABLER = 0xA,
    FRAME_LOCALS_BEFORE_FLAG = 0x10 /* stack bytes below the counter-disable flag */
};

/* per-enemy version record, layout as this function uses it */
typedef struct {
    u8 Version;
    u8 ActorType;
    u8 AIIndex;
} EnemyVersionRecord;

/* per-enemy data, layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 PaletteVersionStride;
} EnemyDataRecord;

/* per-version enemy stats, layout as this function uses it */
typedef struct {
    u16 HPAndElement;
    u8 pad_02[2];
    u16 Damage;
} EnemyStatsRecord;

/* stack frame of the shared entry, layout as this function uses it */
typedef struct {
    u8 pad_00[FRAME_LOCALS_BEFORE_FLAG];
    u32 CounterDisabled;
    BattleObject *SavedBubbleSource;
} SpawnEnemyFrame;

/* Spawn an enemy's battle object on a panel and set up its AI data and stats.
 * counterDisabled is nonzero for the alternate entry's spawns: it is stored in the
 * AI data and object, and such enemies are not added to the alliance entry list. */
EnemyObjectSpawnOutcome spawn_enemy_object_outcome(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                                                   BattleObject *bubbleSource, u32 counterDisabled) {
    u32 tableOffset;
    const EnemyVersionRecord *actorInfo =
        (const EnemyVersionRecord *)get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemyIndex, &tableOffset);

    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelX, panelY);
    SpawnedBattleObject spawned = spawn_type1(0, coords.x, coords.y, 0, actorInfo->Version);
    BattleObject *object = spawned.object;
    if (object == NULL) {
        return (EnemyObjectSpawnOutcome){spawned.index_or_descriptor_offset, spawned.z_or_pool_end};
    }

    object->Alliance = alliance;

    AIData *aiData = (AIData *)create_ai_data((uintptr_t)object).block;
    object->AIDataPtr = aiData;
    if (aiData == NULL) {
        UnscalableResult released = release_battle_object_memory(object);
        return (EnemyObjectSpawnOutcome){released.value, released.offset_or_mask};
    }

    aiData->IsUncountedActor = counterDisabled;
    object->Param2 = counterDisabled;

    if (register_alive_actor(object) == 0) {
        /* the battle can't take this actor: release the object and its AI data */
        release_battle_object_memory(object);
        AIData *allocatedAiData = object->AIDataPtr;
        u32 freedBits = free_ai_data_bits((Rec_free_ai_data_bits_aiData *)allocatedAiData);
        return (EnemyObjectSpawnOutcome){(uintptr_t)allocatedAiData, freedBits};
    }

    (object)->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
    object->NameID = enemyIndex;

    const EnemyVersionRecord *info =
        (const EnemyVersionRecord *)get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemyIndex, &tableOffset);
    u8 version = info->Version;
    aiData->Version_16 = version;
    aiData->AppliedVersion = version;
    aiData->ActorType = info->ActorType;
    aiData->AIIndex = info->AIIndex;

    const EnemyDataRecord *enemyData = (const EnemyDataRecord *)lookup_enemy_struct1(enemyIndex);
    aiData->PaletteVersionStride = enemyData->PaletteVersionStride;

    Struct2Lookup lookup = lookup_enemy_struct2(enemyIndex);
    const EnemyStatsRecord *stats = (const EnemyStatsRecord *)lookup.version_record;
    u32 hpAndElement = stats->HPAndElement;
    u32 hp = hpAndElement & ENEMY_HP_MASK;
    object->HP = hp;
    object->MaxHP = hp;
    object->Element = hpAndElement >> ENEMY_ELEMENT_SHIFT;
    object->Damage = stats->Damage;
    object->StaminaDamageCounterDisabler = INITIAL_STAMINA_COUNTER_DISABLER;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;

    aiData->BubbleSourceObjectPtr = bubbleSource;
    object->Chip = NO_CHIP;
    aiData->AISubordinateSlot = NO_SUBORDINATE_SLOT;

    u32 record_size_or_entry = lookup.record_size;
    if (counterDisabled == 0) {
        record_size_or_entry = add_alliance_entry(object);
    }

    return (EnemyObjectSpawnOutcome){(uintptr_t)object, record_size_or_entry};
}

/* Spawn an enemy's battle object; returns the new object, or on failure what the
 * failing step produced. */
u32 spawn_enemy_object(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance, BattleObject *bubbleSource,
                       u32 counterDisabled) {
    return spawn_enemy_object_outcome(enemyIndex, panelX, panelY, alliance, bubbleSource, counterDisabled).object;
}

/* Entry with the frame already set up: the counter-disable flag is in its stack slot. */
static EnemyObjectSpawnOutcome spawn_enemy_object_from_frame(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                                                             BattleObject *bubbleSource, SpawnEnemyFrame *frame) {
    u32 counterDisabled = frame->CounterDisabled;
    /* the caller gets the bubble source back from this saved slot */
    frame->SavedBubbleSource = bubbleSource;
    return spawn_enemy_object_outcome(enemyIndex, panelX, panelY, alliance, bubbleSource, counterDisabled);
}

/* battle_spawnEnemyObject(r0 = enemy index, r1 = panel x, r2 = panel y, r3 = alliance,
 * r5 = bubble source object) -> r0 = object, r4 = bubble source object */
Next battle_spawnEnemyObject(void) {
    u32 bubbleSource = R5, savedR6 = R6, savedR7 = R7;
    EnemyObjectSpawnOutcome result = spawn_enemy_object_outcome(R0, R1, R2, R3, G(BattleObject, bubbleSource), 0);
    R0 = result.object;
    R3 = result.record_size_or_entry;
    R4 = R5 = bubbleSource;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* Shared body entered with r4-r7, lr and the 0x14-byte local area already on the stack. */
Next loc_80076A8(void) {
    EnemyObjectSpawnOutcome result =
        spawn_enemy_object_from_frame(R0, R1, R2, R3, G(BattleObject, R5), G(SpawnEnemyFrame, SP));
    R0 = result.object;
    R3 = result.record_size_or_entry;
    SP += 0x14;
    RETURN_POP_FRAME(0xF0);
}

/* ── modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 ── */
enum { ALLIANCE_COUNT = 2, ACTOR_SLOTS_PER_ALLIANCE = 4, ALIVE_COUNTS_OFFSET = 4 };

/* The alive-actor counts and slot lists within the battle state, layout as this function uses it. */
typedef struct {
    u8 pad_00[ALIVE_COUNTS_OFFSET];
    u8 AliveActorCount[ALLIANCE_COUNT];
    u8 pad_06[oBattleState_AliveBattleActors - ALIVE_COUNTS_OFFSET - ALLIANCE_COUNT];
    BattleObject *AliveBattleActors[ALLIANCE_COUNT][ACTOR_SLOTS_PER_ALLIANCE];
} BattleStateActorLists;

/* Register an alive actor in the first free AliveBattleActors slot of its alliance.
 * Returns 1 if the actor was registered, 0 if all four slots are taken.
 * On success, the alliance's counter is incremented unless the AI disables it. */
u32 register_alive_actor(BattleObject *actor) {
    u32 alliance = actor->Alliance;
    BattleStateActorLists *lists = (BattleStateActorLists *)eToolkit.BattleStatePtr;

    for (u32 i = 0; i < ACTOR_SLOTS_PER_ALLIANCE; i++) {
        if (lists->AliveBattleActors[alliance][i] != NULL) {
            continue;
        }

        lists->AliveBattleActors[alliance][i] = actor;

        AIData *ai_data = actor->AIDataPtr;
        if (ai_data->IsUncountedActor != 1) {
            lists->AliveActorCount[alliance]++;
        }
        return 1;
    }
    return 0;
}

/* modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778(r5 = battle object) -> r0 */
Next modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778(void) {
    R0 = register_alive_actor(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── RemoveGivenAliveBattleActorFromList ── */
enum {
    ALIVE_ACTOR_SLOTS = 8 /* actor slots walked in the alive-actor list */
};

/* Clears every slot of the battle state's alive-player-actor list that holds
 * actor_id. Returns the pointer just past the last slot and the value that
 * was last read from the final slot (0 if that slot was just cleared). */

RemoveActorScan remove_alive_actor(u32 actor_id) {
    /* one word per actor; the list is walked as words from the start of the member */
    u32 *slots = (u32 *)eToolkit.BattleStatePtr->AlivePlayerActors;
    u32 last_value = 0;

    for (u32 i = 0; i < ALIVE_ACTOR_SLOTS; i++) {
        last_value = slots[i];
        if (last_value == actor_id) {
            slots[i] = 0;
            last_value = 0;
        }
    }

    RemoveActorScan scan;
    scan.end_ptr = (uintptr_t)(slots + ALIVE_ACTOR_SLOTS);
    scan.last_value = last_value;
    return scan;
}

/* RemoveGivenAliveBattleActorFromList(r0 = actor ID) -> r1, r2, r3 */
Next RemoveGivenAliveBattleActorFromList(void) {
    RemoveActorScan scan = remove_alive_actor(R0);
    R1 = scan.end_ptr;
    R2 = scan.last_value;
    R3 = ALIVE_ACTOR_SLOTS; /* loop counter ends at the slot count */
    RETURN_TO_CALLER();
}

/* ── battle_addObjectToAllianceEntryList_80077D2 ── */
/* Layout of the battle state as this function uses it: the per-alliance lists of
 * combatant name IDs, a region the header struct does not name. */
enum { ENTRIES_PER_ALLIANCE = 4 };

typedef struct {
    u8 pad_00[0x4C];
    u16 NameIDs[][ENTRIES_PER_ALLIANCE];
} AllianceEntryLists;

/* battle_addObjectToAllianceEntryList_80077D2: appends a battle object's name ID to the
 * alliance entry list of the battle state. Increments the per-alliance count byte, then
 * stores the name ID at the next 16-bit slot. Returns the battle state pointer. */
u32 add_alliance_entry(BattleObject *obj) {
    u32 name_id = obj->NameID;
    u32 alliance = obj->AllianceAndDirectionFlip;
    BattleState *battle_state = eToolkit.BattleStatePtr;

    /* Per-alliance entry count byte; bump it and keep the old value as the slot index. */
    u8 *entry_counts = &battle_state->AllianceEntryCount;
    u32 slot = entry_counts[alliance];
    entry_counts[alliance] = slot + 1;

    AllianceEntryLists *lists = (AllianceEntryLists *)battle_state;
    lists->NameIDs[alliance][slot] = name_id;

    return (uintptr_t)battle_state;
}

/* Thin adapter: passes the object on, and returns the battle state pointer
 * as the result. Flags are clobbered by the original and not listed as outputs, so none are set. */
Next battle_addObjectToAllianceEntryList_80077D2(void) {
    R3 = add_alliance_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
