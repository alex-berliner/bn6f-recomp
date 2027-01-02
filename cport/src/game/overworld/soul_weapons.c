/*
 * overworld/soul_weapons.c
 * The soul weapon cursors on the map, their unlock count, and the map tiles they change.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── soulWeapons_setStateForCurrentMap_814227A ── */
u32 get_soul_weapons_map_index(void);

/* Look up this map's soul-weapon effect value and store it in the scenario
 * effect state. Returns 0. */
u32 store_soul_weapon_effect(void) {
    /* Position of the current map in the soul-weapon map list, 0xFF when not listed. */
    u32 list_index = get_soul_weapons_map_index();

    /* Table of u32 entries indexed by the soul-weapon list position. */
    u32 effect_value = byte_8142294[list_index];

    dword_2000790 = effect_value;
    return 0;
}

/* soulWeapons_setStateForCurrentMap_814227A(): takes no arguments and hands
 * no result back to its callers. */
Next soulWeapons_setStateForCurrentMap_814227A(void) {
    store_soul_weapon_effect();
    RETURN_TO_CALLER();
}

/* ── e_clearScenarioEffectValue ── */
/* e_clearScenarioEffectValue: 081422B4-081422BE THUMB, bn6f asm37_1.s:1155
 * Zeroes the scenario effect value (the dword at offset 0x10 of the
 * scenario effect state). */
void clear_scenario_effect_value(void) {
    /* The header lists no definition or member for the scenario effect state at this offset */
    dword_2000790 = 0;
}

/* Thin adapter: no register arguments are read; LR is used only by RETURN_TO_CALLER. */
Next e_clearScenarioEffectValue(void) {
    clear_scenario_effect_value();
    RETURN_TO_CALLER();
}

/* ── battle_getBeastOutAvailability_81422BE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_getBeastOutAvailability_81422BE(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 get_soul_weapons_map_index(void);
u32 soul_weapon_base_value(void);

enum { PET_MENU_FLAG_BEAST_OUT_LOCK = 1, SOUL_WEAPON_MAP_NOT_FOUND = 0xFF };

/* Returns 0 if the Beast Out is available, 1 if it is not.
 * Unavailable when the PET menu data flag 1 is set, when no soul weapon map
 * index exists, or when either the base event flag or the per-weapon
 * event flag is clear. */
u32 get_beast_out_availability(void) {
    u32 soulWeaponIndex;
    u32 baseEventFlag;
    u32 weaponEventFlag;

    /* PET menu data flag set: not available */
    if (!call_TestPETMenuDataFlag(PET_MENU_FLAG_BEAST_OUT_LOCK)) {
        return 1;
    }

    soulWeaponIndex = get_soul_weapons_map_index();
    if (soulWeaponIndex == SOUL_WEAPON_MAP_NOT_FOUND) {
        return 1;
    }

    baseEventFlag = soul_weapon_base_value();
    if (call_TestEventFlag_battle_getBeastOutAvailability_81422BE(baseEventFlag)) {
        return 1;
    }

    /* Per-soul-weapon event flag table (u16 entries) */
    weaponEventFlag = byte_81422F8[soulWeaponIndex];
    if (call_TestEventFlag_battle_getBeastOutAvailability_81422BE(weaponEventFlag)) {
        return 1;
    }

    return 0;
}

/* battle_getBeastOutAvailability_81422BE() -> r0 (0 = available), Z flag from r0 */
Next battle_getBeastOutAvailability_81422BE(void) {
    R0 = get_beast_out_availability();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── soulWeapons_apply_8142510 ── */
SetFlagRangeResult set_event_flag_range_from_immediate(u32 flag_group, u32 flag_index, u32 count);
u32 soul_weapon_base_value(void);
EventFlagByte story_flag_test(u32 flag);
u32 soul_weapons_map_param(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void clear_soul_weapons_map_state(void);
void scenario_set_effect_state_0E(u8 value);
u32 get_soul_weapons_map_index(void);
u32 soulWeapons_formDataOffset(u32 base);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
void scenario_effect_advance_step(void);
EventFlagByte story_flag_clear(u32 flag);
void set_event_flag_e17_b0_f7(void);
void set_map_music(u8 music_id);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 load_event_gfx_anims(void);

enum {
    SOUL_WEAPON_OBJECT_FLAGS = 0x1650, /* first of the event flags, one per target */
    TARGET_FLAGS_GROUP = 0x16,         /* the same first flag, as two bytes */
    TARGET_FLAGS_INDEX = 0x50,
    TARGET_FLAG_COUNT = 0x18,

    SOUL_WEAPON_MUSIC = 0x21,
    SOUL_WEAPON_MAP_OBJECT = 0x0F,

    SOUL_WEAPONS_FLAG_GROUP = 0x07,
    RESTART_TARGETS_FLAG_INDEX = 0x40,
    SESSION_FLAG_A_INDEX = 0x42,
    SESSION_FLAG_B_INDEX = 0x43,
    START_CUTSCENE_FLAG_INDEX = 0x44,
    SESSION_FLAG_C_INDEX = 0x46,
    SESSION_FLAG_D_INDEX = 0x47,

    SKIP_EVENT_ANIMS_FLAG_INDEX = 0x28, /* in flag group 0 */
    FIRST_MAP_WITHOUT_EVENT_ANIMS = 6
};

/* The last event flag operation's bit and byte, which the caller is left with. */
typedef struct {
    u32 last_flag_mask;
    u32 last_flag_address;
    bool loaded_event_anims; /* the event animations were loaded in between */
} SoulWeaponsApplyResult;

/* Spawn the targets listed for the current map whose event flag is not yet set.
 * When reset_state is true, each target's state record is first reloaded from
 * the map's list. */
static void spawn_targets(bool reset_state, u32 spawn_y) {
    u32 map_index = get_soul_weapons_map_index();
    const SoulWeaponTargetEntry *entry = off_814230C[map_index];
    Rec_byte_2006670 *state = byte_2006670;

    for (u32 i = 0; entry->unk_00 != 0; i++, state++, entry++) {
        if (reset_state) {
            state->unk_04 = entry->unk_00;
            state->unk_02 = entry->unk_03;
            state->unk_03 = entry->unk_02;
        }

        u32 target_flag = soulWeapons_formDataOffset(i);
        EventFlagByte test = story_flag_test(target_flag);
        if ((test.value & test.mask) == 0) {
            /* The x and z positions are whatever the flag test left over. */
            spawn_overworld_map_object(SOUL_WEAPON_MAP_OBJECT, test.mask, spawn_y, test.address, i, 0);
            scenario_effect_advance_step();
            story_flag_clear(SOUL_WEAPON_OBJECT_FLAGS + i);
        }
    }
}

/* Set up the Soul Weapons minigame on the current map, if it is active. */
static SoulWeaponsApplyResult apply_soul_weapons(void) {
    /* Set all the per-target flags; spawned targets get theirs cleared below. */
    SetFlagRangeResult range =
        set_event_flag_range_from_immediate(TARGET_FLAGS_GROUP, TARGET_FLAGS_INDEX, TARGET_FLAG_COUNT);

    u32 active_flag = soul_weapon_base_value();
    EventFlagByte flag = story_flag_test(active_flag);
    if ((flag.value & flag.mask) == 0) {
        return (SoulWeaponsApplyResult){flag.mask, flag.address, false};
    }

    soul_weapons_map_param();

    /* EVENT_740: start the map's targets afresh. */
    flag = story_flag_test_from_immediate(SOUL_WEAPONS_FLAG_GROUP, RESTART_TARGETS_FLAG_INDEX);
    bool reset_state = (flag.value & flag.mask) != 0;
    if (reset_state) {
        clear_soul_weapons_map_state();
    }

    scenario_set_effect_state_0E(0);
    spawn_targets(reset_state, range.remaining);

    set_event_flag_e17_b0_f7();
    set_map_music(SOUL_WEAPON_MUSIC);

    bool loaded_event_anims = false;
    flag = story_flag_test_from_immediate(0, SKIP_EVENT_ANIMS_FLAG_INDEX); /* EVENT_28 */
    if ((flag.value & flag.mask) == 0 && (s32)get_soul_weapons_map_index() < FIRST_MAP_WITHOUT_EVENT_ANIMS) {
        load_event_gfx_anims();
        loaded_event_anims = true;
    }

    /* Store the per-map text script index. */
    u32 map_index = get_soul_weapons_map_index();
    u8 map_value = byte_8142610[map_index];
    eToolkit.GameStatePtr->LMessageScriptIndex = map_value;

    flag = story_flag_test_from_immediate(SOUL_WEAPONS_FLAG_GROUP, START_CUTSCENE_FLAG_INDEX); /* EVENT_744 */
    if ((flag.value & flag.mask) != 0) {
        start_cutscene_StartCutscene(A_byte_8089448, 0);
    }

    story_flag_clear_from_immediate(SOUL_WEAPONS_FLAG_GROUP, RESTART_TARGETS_FLAG_INDEX);  /* EVENT_740 */
    story_flag_clear_from_immediate(SOUL_WEAPONS_FLAG_GROUP, SESSION_FLAG_A_INDEX);        /* EVENT_742 */
    story_flag_clear_from_immediate(SOUL_WEAPONS_FLAG_GROUP, SESSION_FLAG_B_INDEX);        /* EVENT_743 */
    story_flag_clear_from_immediate(SOUL_WEAPONS_FLAG_GROUP, SESSION_FLAG_C_INDEX);        /* EVENT_746 */
    flag = story_flag_clear_from_immediate(SOUL_WEAPONS_FLAG_GROUP, SESSION_FLAG_D_INDEX); /* EVENT_747 */

    return (SoulWeaponsApplyResult){flag.mask, flag.address, loaded_event_anims};
}

void soul_weapons_apply(void) {
    apply_soul_weapons();
}

/* soulWeapons_apply_8142510(r10 = toolkit) */
/* register form: the called game functions may leave their own values in r4-r7,
 * which this function must hand back to its caller unchanged. r2 starts as the
 * flag fill's finished count (0), and later callees may replace it. */
Next soulWeapons_apply_8142510(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = 0;
    SoulWeaponsApplyResult result = apply_soul_weapons();
    if (result.loaded_event_anims) {
        R2 = R9; /* loading an animation leaves it */
    }
    R1 = result.last_flag_mask;
    R3 = result.last_flag_address;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── cutscene_dispatchEventFlags_8142618 ── */
bool player_advance_allowed(void);
u32 soul_weapon_base_value(void);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
u32 coord_interaction_allowed(void);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* Event flags gating these cutscenes, split into high and low bytes (movflag). */
enum { EVENT_74X_HIGH = 7, EVENT_742_LOW = 0x42, EVENT_743_LOW = 0x43, EVENT_746_LOW = 0x46, EVENT_747_LOW = 0x47 };

/* Cutscene scripts started by this dispatcher. */
#define SCRIPT_ADVANCE_FORWARD A_byte_8089554
#define SCRIPT_EVENT_746       A_byte_80893CC
#define SCRIPT_EVENT_747       A_dword_8089128

/* True when the tested flag's bit is set in its byte. */
static bool event_flag_is_set_cutscene_dispatchEventFlags_8142618(EventFlagByte flag) {
    return (flag.value & flag.mask) != 0;
}

/*
 * Dispatch event-flag-gated cutscenes for an overworld interaction.
 *
 * 1. If the player cannot advance forward or the soul-weapon event flag is clear,
 *    reset EVENT_742 and EVENT_743.
 * 2. Otherwise step through EVENT_742 and EVENT_743, starting the "advance forward"
 *    cutscene once both are set.
 * 3. Independently start the EVENT_746 and EVENT_747 cutscenes if their flags are
 *    set, then clear both.
 *
 * Returns the result of the last flag clear.
 */
static EventFlagByte cutscene_dispatch(void) {
    bool reset_742_743 = false;

    if (!player_advance_allowed() ||
        !event_flag_is_set_cutscene_dispatchEventFlags_8142618(story_flag_test(soul_weapon_base_value()))) {
        reset_742_743 = true;
    } else if (!event_flag_is_set_cutscene_dispatchEventFlags_8142618(
                   story_flag_test_from_immediate(EVENT_74X_HIGH, EVENT_742_LOW))) {
        /* EVENT_742 not set: set it if a coordinate interaction was triggered */
        GameState *game_state = eToolkit.GameStatePtr;
        if (game_state->CoordInteractionTriggered != 0) {
            story_flag_set_from_immediate(EVENT_74X_HIGH, EVENT_742_LOW);
        }
    } else if (!event_flag_is_set_cutscene_dispatchEventFlags_8142618(
                   story_flag_test_from_immediate(EVENT_74X_HIGH, EVENT_743_LOW))) {
        story_flag_set_from_immediate(EVENT_74X_HIGH, EVENT_743_LOW);
    } else {
        /* both set: the cutscene starts only when the interaction check returns 0 */
        if (coord_interaction_allowed() == 0) {
            start_cutscene_StartCutscene(SCRIPT_ADVANCE_FORWARD, 0);
        }
        reset_742_743 = true;
    }

    if (reset_742_743) {
        story_flag_clear_from_immediate(EVENT_74X_HIGH, EVENT_742_LOW);
        story_flag_clear_from_immediate(EVENT_74X_HIGH, EVENT_743_LOW);
    }

    if (event_flag_is_set_cutscene_dispatchEventFlags_8142618(
            story_flag_test_from_immediate(EVENT_74X_HIGH, EVENT_746_LOW))) {
        start_cutscene_StartCutscene(SCRIPT_EVENT_746, 0);
    }

    if (event_flag_is_set_cutscene_dispatchEventFlags_8142618(
            story_flag_test_from_immediate(EVENT_74X_HIGH, EVENT_747_LOW))) {
        start_cutscene_StartCutscene(SCRIPT_EVENT_747, 0);
    }

    story_flag_clear_from_immediate(EVENT_74X_HIGH, EVENT_746_LOW);
    return story_flag_clear_from_immediate(EVENT_74X_HIGH, EVENT_747_LOW);
}

/* cutscene_dispatchEventFlags_8142618() -> r1, r3 from the last flag clear; r2 as the callees leave it */
Next cutscene_dispatchEventFlags_8142618(void) {
    EventFlagByte last_clear = cutscene_dispatch();
    R1 = last_clear.mask;
    R3 = last_clear.address;
    RETURN_TO_CALLER();
}

/* ── nullsub_37 ── */
/* nullsub_37 (081426CC): an empty routine. The original only returns to its caller via LR. */
static void nullsub_37_body(void) {
    /* Nothing to do. */
}

/* nullsub_37: mov pc, lr */
Next nullsub_37(void) {
    nullsub_37_body();
    RETURN_TO_CALLER();
}

/* ── GetSoulWeaponsMapIndex ── */
/* Soul weapons map table lookup (GetSoulWeaponsMapIndex, 081426CE).
 * Returns the 0-based index of map_id in SoulWeaponsMaps, or 0xFF if absent. */
#define NO_SOUL_WEAPONS_MAP 0xFF

static u32 find_soul_weapons_map_index(u32 map_id) {
    u32 index = 0;
    for (;;) {
        u16 entry = SoulWeaponsMaps[index];
        if (entry == 0) { /* table is zero-terminated */
            return NO_SOUL_WEAPONS_MAP;
        }
        if (entry == map_id) {
            return index;
        }
        index++;
    }
}

/* Reads the current map id from the toolkit's game state, then looks it up. */
u32 get_soul_weapons_map_index(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u16 map_id = game_state->MapId;
    return find_soul_weapons_map_index(map_id);
}

/* GetSoulWeaponsMapIndex(r10 = toolkit) -> r0. r4-r6 are restored by the
 * original's pop, so they are left untouched. Flags are clobbered. */
Next GetSoulWeaponsMapIndex(void) {
    R0 = get_soul_weapons_map_index();
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponsUnlockedCount ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_soul_weapons_map_index(void);
/* generated wrapper: GetSoulWeaponsMapIndex calls its typed function get_soul_weapons_map_index directly (C values, no guest registers) */
static inline u32 call_GetSoulWeaponsMapIndex_getSoulWeaponsUnlockedCount(void) {
    return get_soul_weapons_map_index();
}

u32 soul_weapons_map_param(void);
/* generated wrapper: getSoulWeaponsMapParam calls its typed function soul_weapons_map_param directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponsMapParam(void) {
    return soul_weapons_map_param();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_getSoulWeaponsUnlockedCount(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Count the Soul Weapons entries of the current map whose event flags are set.
 * The map index selects a base flag ID from a u16 table; entry i's flag is base + i. */
static u32 count_soul_weapons_unlocked(void) {
    u32 map_index = call_GetSoulWeaponsMapIndex_getSoulWeaponsUnlockedCount();
    u16 flag_base = byte_8142774[map_index];
    s32 entry_count = call_getSoulWeaponsMapParam();
    u32 unlocked = 0;

    /* Walk the entries from last to first. */
    for (s32 i = entry_count - 1; i >= 0; i--) {
        /* TestEventFlag: Z clear when the flag is set. */
        if (!call_TestEventFlag_getSoulWeaponsUnlockedCount(flag_base + (u32)i)) {
            unlocked++;
        }
    }
    return unlocked;
}

/* getSoulWeaponsUnlockedCount: r0 = number of unlocked Soul Weapons on the current map.
 * Clobbers r0 and the flags; no other registers change. */
Next getSoulWeaponsUnlockedCount(void) {
    R0 = count_soul_weapons_unlocked();
    RETURN_TO_CALLER();
}

/* ── clearSoulWeaponsMapState ── */
/* typed functions of the game, called directly */
u32 get_soul_weapons_map_index(void);
u32 soul_weapons_map_param(void);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearSoulWeaponsMapState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 current_soul_weapon_id(void);
/* generated wrapper: getSoulWeaponId calls its typed function current_soul_weapon_id directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponId(void) {
    return current_soul_weapon_id();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_clearSoulWeaponsMapState(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 store_soul_weapon_effect(void);
/* generated wrapper: soulWeapons_setStateForCurrentMap_814227A calls its typed function store_soul_weapon_effect directly (C values, no guest registers) */
static inline void call_soulWeapons_setStateForCurrentMap_814227A(void) {
    store_soul_weapon_effect();
}

/* Size in bytes of the soul weapons state block that gets wiped */
enum { SOUL_WEAPONS_STATE_SIZE = 0xA0 };

/* Clears the event flags of the current soul weapon's map entries (one per
 * entry, counted down from the last), wipes the state block at
 * A_byte_2006670, then re-runs the soul weapon's event handler only if its
 * flag is still set. */
void clear_soul_weapons_map_state(void) {
    u32 index = get_soul_weapons_map_index();

    u32 flag_base = byte_8142774[index];

    u32 entry_count = soul_weapons_map_param();

    /* Clear flag_base + i for i = entry_count-1 down to 0 */
    s32 i = entry_count;
    while (i > 0) {
        i--;
        call_ClearEventFlag(flag_base + i);
    }

    call_ZeroFillByWord_clearSoulWeaponsMapState(A_byte_2006670, SOUL_WEAPONS_STATE_SIZE);

    /* Only if the soul weapon's flag is still set (Z clear) */
    u32 soul_weapon_id = call_getSoulWeaponId();
    if (!call_TestEventFlag_clearSoulWeaponsMapState(soul_weapon_id)) {
        call_soulWeapons_setStateForCurrentMap_814227A();
    }
}

Next clearSoulWeaponsMapState(void) {
    clear_soul_weapons_map_state();
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponsMapParam ── */
/* Map index of the current soul-weapons map, from the game's lookup (0xFF if the map is not on the list). */
u32 get_soul_weapons_map_index(void);

/* Returns the map parameter byte for the current soul-weapons map.
 * Indexes the byte table at byte_814279C by the map index. */
u32 soul_weapons_map_param(void) {
    u32 map_index = get_soul_weapons_map_index();
    return byte_814279C[map_index];
}

/* getSoulWeaponsMapParam: game entry point. Returns the map parameter to the caller. */
Next getSoulWeaponsMapParam(void) {
    R0 = soul_weapons_map_param();
    RETURN_TO_CALLER();
}

/* ── soulWeapons_getFormDataOffset ── */
u32 get_soul_weapons_map_index(void);

/* Returns the byte offset of this soul weapon's form data: a per-map table entry
 * (indexed by the soul weapons map index) plus the caller's base value.
 * The original adds the base it saved on entry, not the callee's other result. */
u32 soulWeapons_formDataOffset(u32 base) {
    u32 soulWeaponsMapIndex = get_soul_weapons_map_index();
    /* Per-map form data offset table in ROM (u16 entries) */
    u16 tableEntry = byte_81427BC[soulWeaponsMapIndex];
    return tableEntry + base;
}

/* soulWeapons_getFormDataOffset: r0 = base -> r0 = form data offset */
Next soulWeapons_getFormDataOffset(void) {
    R0 = soulWeapons_formDataOffset(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getSoulWeaponBase_81427CE ── */
u32 get_soul_weapons_map_index(void);

/* Look up the 16-bit soul weapon base value (0x07F0..0x07F7) for the
 * soul weapon map index returned by get_soul_weapons_map_index. The table has
 * one halfword per index. */
u32 soul_weapon_base_value(void) {
    u32 map_index = get_soul_weapons_map_index();
    /* ROM table of soul weapon base values, one halfword per map index */
    return byte_81427E0[map_index];
}

/* battle_getSoulWeaponBase_81427CE(void) -> r0
 * The saved registers are left alone. */
Next battle_getSoulWeaponBase_81427CE(void) {
    R0 = soul_weapon_base_value();
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponId ── */
/* Position of the current map in the soul weapons map list; 0xFF if the map is not listed. */
u32 get_soul_weapons_map_index(void);

/* Soul weapon ID table: one u16 per map index, starting at A_byte_8142804 (halfword stride).
 * Returns the soul weapon ID for a map index. */
static u32 soul_weapon_id_from_map_index(u32 map_index) {
    const u16 *entry_addr = &byte_8142804[map_index];
    return *entry_addr;
}

/* Soul weapon ID for the current map: find the map's list position, then look up its ID. */
u32 current_soul_weapon_id(void) {
    u32 map_index = get_soul_weapons_map_index();
    return soul_weapon_id_from_map_index(map_index);
}

/* getSoulWeaponId: returns the soul weapon ID for the current map. */
Next getSoulWeaponId(void) {
    R0 = current_soul_weapon_id();
    RETURN_TO_CALLER();
}

/* ── ow_getCursorMapTileIndex ── */
/* Map tile grid: 256 tiles per row, and tile indices are biased by 0x80. */
enum { MAP_TILE_INDEX_BIAS = 0x80, MAP_TILES_PER_ROW = 0x100 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void get_soul_weapon_cursor_camera_offset(s32 *out_x, s32 *out_y);
typedef struct {
    u32 cameraOffsetX;
    u32 cameraOffsetY;
} call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex;
/* generated wrapper: GetSoulWeaponCursorCameraOffsetForMap calls its typed function get_soul_weapon_cursor_camera_offset directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex
call_GetSoulWeaponCursorCameraOffsetForMap_ow_getCursorMapTileIndex(void) {
    s32 x;
    s32 y;
    get_soul_weapon_cursor_camera_offset(&x, &y);
    return (call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex){(u32)x, (u32)y};
}

/* Converts the cursor's position (16.16 fixed point, plus the camera offset from
 * GetSoulWeaponCursorCameraOffsetForMap) into a map tile index. The tile grid is
 * 32 pixels wide, with a 0x80 bias and 0x100 tiles per row. */
u32 cursor_map_tile_index(u32 cursorXFixed, u32 cursorYFixed) {
    call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex camera =
        call_GetSoulWeaponCursorCameraOffsetForMap_ow_getCursorMapTileIndex();

    /* Integer part of each cursor coordinate, added to the camera offset. */
    u32 pixelX = camera.cameraOffsetX + ((s32)cursorXFixed >> 16);
    u32 pixelY = camera.cameraOffsetY + ((s32)cursorYFixed >> 16);

    /* Convert pixels to tile coordinates, biased by MAP_TILE_INDEX_BIAS. */
    u32 tileX = ((s32)pixelX >> 5) + MAP_TILE_INDEX_BIAS;
    u32 tileY = ((s32)pixelY >> 5) + MAP_TILE_INDEX_BIAS;

    /* Row-major index with MAP_TILES_PER_ROW tiles per row. */
    return tileX + tileY * MAP_TILES_PER_ROW;
}

/* ow_getCursorMapTileIndex(cursor X, cursor Y) -> tile index.
 * The original's pop restores the saved registers, so the adapter leaves them untouched. */
Next ow_getCursorMapTileIndex(void) {
    R0 = cursor_map_tile_index(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetSoulWeaponCursorCameraOffsetForMap ── */
u32 get_soul_weapons_map_index(void);

/* One map's cursor camera offset: two signed bytes, X then Y. */
typedef s8 SoulWeaponCameraOffset[2];

/* Look up the cursor camera offset for the current soul-weapon map.
 * out_x = X offset (signed), out_y = Y offset (signed).
 */
void get_soul_weapon_cursor_camera_offset(s32 *out_x, s32 *out_y) {
    /* position of the current map in the soul-weapon map list */
    u32 map_index = get_soul_weapons_map_index();
    const SoulWeaponCameraOffset *offsets_by_map = SoulWeaponMapBasedCameraOffsets;

    *out_x = offsets_by_map[map_index][0];
    *out_y = offsets_by_map[map_index][1];
}

/* Returns the cursor's X and Y camera offsets for the current soul-weapon map. */
Next GetSoulWeaponCursorCameraOffsetForMap(void) {
    s32 x, y;
    get_soul_weapon_cursor_camera_offset(&x, &y);
    R0 = (u32)x;
    R1 = (u32)y;
    RETURN_TO_CALLER();
}

/* ── GetSoulWeaponCursorCameraCoords ── */
/* Name constants used by the cursor camera math. */
#define PACKED_TILE_ROW_STRIDE 256  /* packed pair = y * 256 + x */
#define CAMERA_CENTER_TILE     0x80 /* tile the cursor is recentred on */
#define HALF_TILE_UNITS        0x10 /* half a tile in 32-unit scale */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void get_soul_weapon_cursor_camera_offset(s32 *out_x, s32 *out_y);
typedef struct {
    u32 offset_x;
    u32 offset_y;
} call_GetSoulWeaponCursorCameraOffsetForMap_result;
/* generated wrapper: GetSoulWeaponCursorCameraOffsetForMap calls its typed function get_soul_weapon_cursor_camera_offset directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraOffsetForMap_result call_GetSoulWeaponCursorCameraOffsetForMap(void) {
    s32 x;
    s32 y;
    get_soul_weapon_cursor_camera_offset(&x, &y);
    return (call_GetSoulWeaponCursorCameraOffsetForMap_result){(u32)x, (u32)y};
}

/* Camera-relative position of the soul weapon cursor, in 16.16 fixed point.
 * The input packs two tile coordinates; the BIOS Div by 256 splits them
 * (quotient = y, remainder = x). Each is recentred on tile 0x80 and scaled
 * by 32, then offset by the map's camera origin. */

CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles) {
    s32 tile_y = (s32)packed_tiles / PACKED_TILE_ROW_STRIDE;
    s32 tile_x = (s32)packed_tiles % PACKED_TILE_ROW_STRIDE;
    u32 origin_x = (tile_x - CAMERA_CENTER_TILE) << 5;
    u32 origin_y = (tile_y - CAMERA_CENTER_TILE) << 5;

    call_GetSoulWeaponCursorCameraOffsetForMap_result cam = call_GetSoulWeaponCursorCameraOffsetForMap();

    CursorCameraPos pos;
    pos.x = (origin_x - cam.offset_x + HALF_TILE_UNITS) << 16;
    pos.y = (origin_y - cam.offset_y + HALF_TILE_UNITS) << 16;
    return pos;
}

/* GetSoulWeaponCursorCameraCoords(R0 = packed tile pair) -> R0 = x, R1 = y, R2 = 0 */
Next GetSoulWeaponCursorCameraCoords(void) {
    CursorCameraPos pos = soul_weapon_cursor_camera_pos(R0);
    R0 = pos.x;
    R1 = pos.y;
    R2 = 0;
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponCursorDir8 ── */
CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);
AngleResult calc_angle(u32 first, u32 second);

enum {
    ANGLE_SECTOR_SHIFT = 4,                      /* angle units per sector: 1 << 4 = 16 */
    ANGLE_SECTOR_COUNT = 16,                     /* sectors per full turn */
    ANGLE_SECTOR_BIAS = 1 << ANGLE_SECTOR_SHIFT, /* one whole sector is added before dividing */
    DIRECTION_COUNT = 8,                         /* directions the sixteen sectors fold into */
};

/* Direction (0-7) from the cursor's camera position toward the other cursor point.
 * angle = calc_angle(x2 - x1, y1 - y2), then
 * ((angle + one sector) >> 4 & 15) >> 1, minus 1, & 7 (u32 wrap-around is intended). */
u32 soul_weapon_cursor_dir8(u32 cursor_entry, u32 target_entry) {
    CursorCameraPos from = soul_weapon_cursor_camera_pos(cursor_entry);
    CursorCameraPos to = soul_weapon_cursor_camera_pos(target_entry);

    u32 dx = to.x - from.x;
    u32 dy = from.y - to.y;
    u32 angle = calc_angle(dx, dy).angle;

    /* Pick the 1/16-turn sector, then fold 16 sectors into 8 directions. */
    u32 sector = ((angle + ANGLE_SECTOR_BIAS) >> ANGLE_SECTOR_SHIFT) & (ANGLE_SECTOR_COUNT - 1);
    return ((sector >> 1) - 1) & (DIRECTION_COUNT - 1);
}

/* getSoulWeaponCursorDir8(r0 = cursor, r1 = target) -> r0 (r5 unchanged) */
Next getSoulWeaponCursorDir8(void) {
    /* The original pops r5 back to its entry value; a callee may have changed it. */
    u32 saved_r5 = R5;
    R0 = soul_weapon_cursor_dir8(R0, R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_getByIndex_81428C2 ── */
/* Battle object pool: slots are 8 bytes apart, starting at byte_2006670. */
#define BATTLE_OBJECT_SLOT_SIZE 8

/* Address of battle object `index`: pool base plus index * slot size. */
u8 *battleObject_slotAddress(u32 index) {
    return (u8 *)byte_2006670 + index * BATTLE_OBJECT_SLOT_SIZE;
}

/* The original loads r5 with the pool base but restores the caller's r5 on return (pop {r4-r7,pc}), so
 * r5 is left untouched here. */
Next battleObject_getByIndex_81428C2(void) {
    R0 = (u32)(uintptr_t)battleObject_slotAddress(R0);
    RETURN_TO_CALLER();
}

/* ── selectSoulWeaponCursorDir ── */
/* The eight overworld directions are numbered 0..7 and wrap around. */
enum { DIRECTION_MASK_selectSoulWeaponCursorDir = 7 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990(void) {
    return get_player_coords_and_process();
}

u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_selectSoulWeaponCursorDir(void) {
    return get_ow_player_facing_direction();
}

u32 move_packed_coords_by_dir(u32 packed, u32 dir, u32 scale);
/* generated wrapper: movePackedCoordsByDir calls its typed function move_packed_coords_by_dir directly (C values, no guest registers) */
static inline u32 call_movePackedCoordsByDir(u32 packed, u32 dir, u32 scale) {
    return move_packed_coords_by_dir(packed, dir, scale);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir
call_ReadOWPlayerObjectCoords_selectSoulWeaponCursorDir(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir){result.x, result.y};
}

CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);
typedef struct {
    u32 x;
    u32 y;
} call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir;
/* generated wrapper: GetSoulWeaponCursorCameraCoords calls its typed function soul_weapon_cursor_camera_pos directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir
call_GetSoulWeaponCursorCameraCoords_selectSoulWeaponCursorDir(u32 packed_tiles) {
    CursorCameraPos result = soul_weapon_cursor_camera_pos(packed_tiles);
    return (call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir){result.x, result.y};
}

u32 hypot_fixed12(s32 x, s32 y);
/* generated wrapper: calc_hypotFixed12 calls its typed function hypot_fixed12 directly (C values, no guest registers) */
static inline u32 call_calc_hypotFixed12(u32 r0, u32 r1) {
    return hypot_fixed12((s32)r0, (s32)r1);
}

/* Distance from the player's object position to the soul weapon cursor's
 * camera position, for a cursor placed on the given packed tile. */
static u32 cursor_distance_to_player(u32 tile_packed, u32 player_x, u32 player_y) {
    call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir cam =
        call_GetSoulWeaponCursorCameraCoords_selectSoulWeaponCursorDir(tile_packed);
    return call_calc_hypotFixed12(cam.x - player_x, cam.y - player_y);
}

/* Returns the packed tile the soul weapon cursor should move to.
 * Odd facing: one step straight ahead.
 * Even facing: one step to each side; keep the candidate closer to the
 * player's object position (ties go to the clockwise-side candidate). */
u32 select_soul_weapon_cursor_dir(void) {
    u32 player_tile = call_ow_getPlayerTileMapIndex_8142990();
    u32 facing = call_GetOWPlayerFacingDirection_selectSoulWeaponCursorDir();

    if (facing & 1) {
        return call_movePackedCoordsByDir(player_tile, facing, 1);
    }

    /* Neighbouring directions. */
    u32 left_dir = (facing - 1) & DIRECTION_MASK_selectSoulWeaponCursorDir;
    u32 right_dir = (facing + 1) & DIRECTION_MASK_selectSoulWeaponCursorDir;
    u32 left_tile = call_movePackedCoordsByDir(player_tile, left_dir, 1);
    u32 right_tile = call_movePackedCoordsByDir(player_tile, right_dir, 1);

    call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir player =
        call_ReadOWPlayerObjectCoords_selectSoulWeaponCursorDir();
    u32 left_dist = cursor_distance_to_player(left_tile, player.x, player.y);
    u32 right_dist = cursor_distance_to_player(right_tile, player.x, player.y);

    /* Signed comparison, as in the original. */
    if ((s32)right_dist <= (s32)left_dist) {
        return right_tile;
    }
    return left_tile;
}

/* selectSoulWeaponCursorDir (0x081428D4): returns the chosen packed tile. */
Next selectSoulWeaponCursorDir(void) {
    R0 = select_soul_weapon_cursor_dir();
    RETURN_TO_CALLER();
}

/* ── movePackedCoordsByDir ── */
/* Moves a packed coordinate by `scale` steps in direction `dir`.
 * The packed value holds x in bits 0-7 and y from bit 8 up.
 * Direction table entries are signed (dx, dy) byte pairs, indexed by dir. */
u32 move_packed_coords_by_dir(u32 packed, u32 dir, u32 scale) {
    const Rec_byte_8142980 *entry = &byte_8142980[dir];
    s32 dx = entry->unk_00;
    s32 dy = entry->unk_01;

    /* Plain 32-bit arithmetic, no clamping: an x overflow carries into the y bits,
     * which is what the original does. */
    u32 x = (packed & 0xFF) + dx * scale;
    u32 y = (packed >> 8) + dy * scale;
    return x | (y << 8);
}

/* movePackedCoordsByDir(r0 = packed, r1 = dir, r2 = scale) -> r0 */
Next movePackedCoordsByDir(void) {
    R0 = move_packed_coords_by_dir(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── ow_getPlayerTileMapIndex_8142990 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result){result.x, result.y};
}

u32 cursor_map_tile_index(u32 cursorXFixed, u32 cursorYFixed);
/* generated wrapper: ow_getCursorMapTileIndex calls its typed function cursor_map_tile_index directly (C values, no guest registers) */
static inline u32 call_sub_8142816(u32 cursorXFixed, u32 cursorYFixed) {
    return cursor_map_tile_index(cursorXFixed, cursorYFixed);
}

/* ow_getPlayerTileMapIndex_8142990: fetch the overworld player object's coordinates, then hand the
 * first two of them to ow_getCursorMapTileIndex and return its result.
 * r4-r7 are only saved/restored around the calls, so they end unchanged. */
u32 get_player_coords_and_process(void) {
    call_ReadOWPlayerObjectCoords_result coords = call_ReadOWPlayerObjectCoords();
    return call_sub_8142816(coords.x, coords.y);
}

/* ow_getPlayerTileMapIndex_8142990(r10 = context) -> r0; r4-r7 preserved */
Next ow_getPlayerTileMapIndex_8142990(void) {
    R0 = get_player_coords_and_process();
    RETURN_TO_CALLER();
}

/* ── get_isAdjacentPos ── */
/* Absolute value of a signed difference, using the same wrap-around as the original neg. */
static u32 abs_diff_s32(u32 diff) {
    if ((s32)diff >= 0) {
        return diff;
    }
    return 0u - diff;
}

/* Positions pack x in the high byte and y in the low byte. */
AdjacencyResult check_adjacent_pos(u32 posA, u32 posB) {
    AdjacencyResult res;
    u32 dx = abs_diff_s32((posA >> 8) - (posB >> 8));
    u32 dy = abs_diff_s32((posA & 0xFF) - (posB & 0xFF));
    u32 distance = dx + dy;

    res.adjacent = ((s32)distance > 1) ? 0 : 1;
    res.distance = distance;
    res.absDy = dy;
    return res;
}

/* get_isAdjacentPos(r0 = posA, r1 = posB) -> r0 = 1 if adjacent else 0 */
Next get_isAdjacentPos(void) {
    AdjacencyResult res = check_adjacent_pos(R0, R1);
    R0 = res.adjacent;
    R2 = res.distance;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA ── */
/* Generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The three typed callees are called directly, so their wrappers are gone. */
u32 *scenario_effect_state_addr(void);
u32 get_player_coords_and_process(void);
u32 read_scenario_effect_state_byte(void);

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction();
}

enum {
    OFFSET_MATRIX_ZERO_FILL_SIZE = 0x10, /* 4 entries of one word each */
    FACING_PAIR_COUNT = 4,               /* (dx,dy) pairs per record, one for each even facing */
    OFFSET_RECORD_END_MARKER = 0x7F      /* dx value that terminates the record stream */
};

/* One signed tile delta; a record is FACING_PAIR_COUNT of these (layout as this function uses it). */
typedef struct {
    s8 dx;
    s8 dy;
} TileOffset;

/* Initialize a 4-entry (16-byte) player-offset matrix for a scenario-effect
 * camera. The table is chosen by a scenario-effect state field (0..3), and the
 * pair within each record by the player's facing (two directions per pair).
 * A dx of 0x7F terminates the record stream.
 *
 * Each (dx,dy) is added to the player's tile position (low byte x, next byte y)
 * and packed the same way into the zero-filled destination buffer.
 *
 * Returns the dy byte of the terminating record. */
u32 init_player_offset_matrix(void) {
    /* Destination buffer (scenario-effect state slot) */
    u32 *buffer_addr = scenario_effect_state_addr();

    /* Zero-initialize the buffer */
    call_ZeroFillByWord_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA((uintptr_t)buffer_addr,
                                                                                  OFFSET_MATRIX_ZERO_FILL_SIZE);

    /* Player's tile position: low byte x, next byte y */
    u32 player_tile_pos = get_player_coords_and_process();

    /* Select one of the four offset tables */
    u32 table_index = read_scenario_effect_state_byte();
    const TileOffset *table = (const TileOffset *)off_8142A1C[table_index];

    /* The facing picks the pair inside each record */
    u32 facing = call_GetOWPlayerFacingDirection();
    const TileOffset *step = &table[facing >> 1];

    /* The buffer address is only available as a number from the callee */
    u32 *entry = buffer_addr;

    /* Walk records until the end marker */
    for (;;) {
        s32 dx = step->dx;
        s32 dy = step->dy;
        if (dx == OFFSET_RECORD_END_MARKER) {
            return dy;
        }

        u32 packed_x = (player_tile_pos & 0xFF) + dx;
        u32 packed_y = ((player_tile_pos >> 8) + dy) << 8;
        *entry++ = packed_x | packed_y;

        step += FACING_PAIR_COUNT;
    }
}

Next battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA(void) {
    init_player_offset_matrix();
    RETURN_TO_CALLER();
}

/* ── ow_countPanelChipsAtPlayerPos_8142A84 ── */
PlayerPanelSearch search_player_panel(OverworldMapObject *obj, u32 playerZ, u32 playerObject);
SlotSearch find_effect_slot(u32 target);

#define OVERWORLD_OBJECT_COUNT 0x38 /* entries scanned */

/* The count, plus what the last lookups left behind for the caller. */

/* Counts overworld objects that have a panel chip at their player position
 * and whose chip is registered as a scenario effect. */
PanelChipCount count_matching_overworld_objects(u32 playerZ, u32 playerObject) {
    PanelChipCount result;
    result.count = 0;
    result.playerZ = playerZ;
    result.playerObject = playerObject;

    for (u32 index = 0; index < OVERWORLD_OBJECT_COUNT; index++) {
        PlayerPanelSearch panel = search_player_panel((OverworldMapObject *)&eOverworldMapObjects[index],
                                                      result.playerZ, result.playerObject);
        result.detail = panel.detail;
        result.playerZ = panel.playerZ;
        result.playerObject = panel.playerObject;

        if (panel.chip != 0) {
            /* A chip was found: check whether it is registered. */
            SlotSearch effect = find_effect_slot(panel.chip);
            result.detail = effect.last;
            if (effect.found != 0) {
                result.count++;
            }
        }
    }
    return result;
}

/* ow_countPanelChipsAtPlayerPos_8142A84 -> r0 = count, flags from the count */
Next ow_countPanelChipsAtPlayerPos_8142A84(void) {
    PanelChipCount matches = count_matching_overworld_objects(R2, R3);
    R0 = matches.count;
    R2 = matches.playerZ;
    SET_FLAGS_NZ(R0); /* tst r0, r0 */
    RETURN_TO_CALLER();
}

/* ── e_scenarioIsActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_field_18(void);
/* generated wrapper: getField0x18OfScenarioEffectState2000780_81421e0 calls its typed function read_scenario_effect_state_field_18 directly (C values, no guest registers) */
static inline u32 call_getField0x18OfScenarioEffectState2000780_81421e0(void) {
    return read_scenario_effect_state_field_18();
}

/* Scenario slot table: 20 entries of 8 bytes at byte_2006670; each entry's
 * scenario ID is a halfword at +4, and 0 marks an empty slot. */
#define SCENARIO_SLOT_COUNT 0x14

/* Returns 1 if the scenario effect currently being played is in the slot table
 * (a non-empty slot whose ID matches), else 0. */
static u32 scenario_is_active(void) {
    u32 active_id = call_getField0x18OfScenarioEffectState2000780_81421e0();

    for (u32 slot = 0; slot < SCENARIO_SLOT_COUNT; slot++) {
        Rec_byte_2006670 *entry = &byte_2006670[slot];
        u16 entry_id = entry->unk_04;
        if (entry_id != 0 && entry_id == active_id) {
            return 1;
        }
    }
    return 0;
}

/* e_scenarioIsActive: no inputs; r0 = 1 if active, else 0. Flags are not
 * part of the contract, and r4-r7 are preserved by the typed function. */
Next e_scenarioIsActive(void) {
    R0 = scenario_is_active();
    RETURN_TO_CALLER();
}

/* ── ow_countEntriesAdjacentToPlayer_8142ADA ── */
u32 get_player_coords_and_process(void);
AdjacencyResult check_adjacent_pos(u32 posA, u32 posB);

enum {
    OW_ENTRY_COUNT = 20 /* slots in the overworld entry table at byte_2006670 */
};

/* Count the active overworld entries whose tile is the player's tile or a 4-neighbour of it.
 * lastTile, distance and rowDelta keep the values passed in when no slot is active. */
OwAdjacentScan scan_adjacent_entries(u32 lastTile, u32 distance, u32 rowDelta) {
    OwAdjacentScan scan = {0, lastTile, distance, rowDelta};
    Rec_byte_2006670 *entry = byte_2006670;

    for (u32 slot = 0; slot < OW_ENTRY_COUNT; slot++, entry++) {
        /* Skip empty slots. */
        if (entry->unk_04 == 0) {
            continue;
        }

        /* Get the player's tile, then test this entry's tile against it. */
        u32 playerTile = get_player_coords_and_process();
        scan.lastTile = entry->unk_04;
        AdjacencyResult adjacency = check_adjacent_pos(playerTile, scan.lastTile);
        scan.distance = adjacency.distance;
        scan.rowDelta = adjacency.absDy;
        if (adjacency.adjacent != 0) {
            scan.count++;
        }
    }

    return scan;
}

Next ow_countEntriesAdjacentToPlayer_8142ADA(void) {
    OwAdjacentScan scan = scan_adjacent_entries(R1, R2, R3);
    R2 = scan.distance;
    SET_FLAGS_NZ(scan.count);
    RETURN_TO_CALLER();
}

/* ── owMapObject_countByChipOrSomething_8142B04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelChipLookup find_player_panel_chip(OverworldMapObject *obj);
typedef struct {
    u32 panel_chip;
    bool z;
} call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result;
/* generated wrapper: battleObject_getPanelChipByIndexAtPlayerPos_8142B28 calls its typed function find_player_panel_chip directly (C values, no guest registers) */
static inline call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result
call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28(OverworldMapObject *obj) {
    PanelChipLookup result = find_player_panel_chip(obj);
    return (call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result){result.chip, result.chip == 0};
}

enum { OW_MAP_OBJECT_COUNT = 0x38 };

/* The match count, plus the caller's two preserved values, which come back unchanged. */

/* Count the overworld map objects whose panel chip equals chip. */
MapObjectChipCount count_map_objects_with_chip(u32 chip, u32 saved_first, u32 saved_second) {
    MapObjectChipCount result = {0, saved_first, saved_second};
    OverworldMapObject *object = (OverworldMapObject *)eOverworldMapObjects;

    for (s32 i = 0; i < OW_MAP_OBJECT_COUNT; i++) {
        call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result panel =
            call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28(object);

        /* Z set means this object has no chip to compare */
        if (!panel.z && panel.panel_chip == chip) {
            result.count++;
        }

        object++;
    }
    return result;
}

/* owMapObject_countByChipOrSomething_8142B04(r0 = chip) -> r0 = count, Z set if none */
Next owMapObject_countByChipOrSomething_8142B04(void) {
    MapObjectChipCount result = count_map_objects_with_chip(R0, R4, R5);
    R0 = result.count;
    R4 = result.saved_first;
    R5 = result.saved_second;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_getPanelChipByIndexAtPlayerPos_8142B28 ── */
u8 *battleObject_slotAddress(u32 index);
typedef struct {
    Rec_battleObject_getByIndex_81428C2_result_result *result;
    u32 value;
} call_battleObject_getByIndex_81428C2_result;
/* generated wrapper: battleObject_getByIndex_81428C2 calls its typed function battleObject_slotAddress directly (C values, no guest registers) */
static inline call_battleObject_getByIndex_81428C2_result call_battleObject_getByIndex_81428C2(u32 index) {
    Rec_battleObject_getByIndex_81428C2_result_result *result =
        G(Rec_battleObject_getByIndex_81428C2_result_result, battleObject_slotAddress(index));
    return (call_battleObject_getByIndex_81428C2_result){result, 8};
}

OWPlayerCoords read_ow_player_coords(void);

enum {
    PANEL_CHIP_OBJECT_INDEX = 0xF, /* object kind that carries a panel chip */
    NO_LOOKUP_DETAIL = 1           /* second result when the player position was never read */
};

/* Returns the panel chip of an active panel chip object at the player's height,
 * or chip 0. The player values passed in are kept when the position is not read. */
PlayerPanelSearch search_player_panel(OverworldMapObject *obj, u32 playerZ, u32 playerObject) {
    PlayerPanelSearch search = {0, NO_LOOKUP_DETAIL, playerZ, playerObject};

    if (obj->Flags == 0) {
        return search;
    }
    if (obj->Index != PANEL_CHIP_OBJECT_INDEX) {
        return search;
    }

    /* Compare the object's stored height with the player's current one. */
    OWPlayerCoords coords = read_ow_player_coords();
    search.detail = coords.y;
    search.playerZ = coords.z;
    search.playerObject = (uintptr_t)coords.object;
    if (obj->Z != coords.z) {
        return search;
    }

    /* Look up the panel object by index and read its chip. */
    call_battleObject_getByIndex_81428C2_result panel = call_battleObject_getByIndex_81428C2(obj->Param1);
    search.detail = panel.value;
    search.chip = panel.result->unk_04;
    return search;
}

/* The panel chip lookup for callers that only need the chip and the second result. */
PanelChipLookup find_player_panel_chip(OverworldMapObject *obj) {
    PlayerPanelSearch search = search_player_panel(obj, 0, 0);
    return (PanelChipLookup){search.chip, search.detail};
}

/* nz reflects r0. */
Next battleObject_getPanelChipByIndexAtPlayerPos_8142B28(void) {
    PlayerPanelSearch found = search_player_panel(G(OverworldMapObject, R5), R2, R3);
    R0 = found.chip;
    R2 = found.playerZ;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponCursorDir8ByEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_field_18(void);
/* generated wrapper: getField0x18OfScenarioEffectState2000780_81421e0 calls its typed function read_scenario_effect_state_field_18 directly (C values, no guest registers) */
static inline u32 call_getField0x18OfScenarioEffectState2000780_81421e0_getSoulWeaponCursorDir8ByEffect(void) {
    return read_scenario_effect_state_field_18();
}

u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect(void) {
    return get_player_coords_and_process();
}

u32 soul_weapon_cursor_dir8(u32 cursor_entry, u32 target_entry);
/* generated wrapper: getSoulWeaponCursorDir8 calls its typed function soul_weapon_cursor_dir8 directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponCursorDir8_getSoulWeaponCursorDir8ByEffect(u32 cursor_entry, u32 target_entry) {
    return soul_weapon_cursor_dir8(cursor_entry, target_entry);
}

AdjacencyResult check_adjacent_pos(u32 posA, u32 posB);
/* generated wrapper: get_isAdjacentPos calls its typed function check_adjacent_pos directly (C values, no guest registers) */
static inline bool call_get_isAdjacentPos_getSoulWeaponCursorDir8ByEffect(u32 posA, u32 posB) {
    AdjacencyResult result = check_adjacent_pos(posA, posB);
    return result.adjacent == 0;
}

/* getSoulWeaponCursorDir8ByEffect (08142B58): cursor direction toward the first
 * qualifying soul-weapon effect. Returns 0xFF when no effect qualifies. */

enum {
    SOUL_EFFECT_ENTRY_COUNT = 0x14, /* slots in byte_2006670; tile index 0 marks an empty one */
    CURSOR_DIR_NONE = 0xFF
};

/* Pass 1: an effect lying exactly on the tile the scenario reports. */
static bool find_effect_on_scenario_tile(u32 *dir) {
    for (u32 i = 0; i < SOUL_EFFECT_ENTRY_COUNT; i++) {
        Rec_byte_2006670 *entry = &byte_2006670[i];
        if (entry->unk_04 == 0) {
            continue;
        }
        if (call_getField0x18OfScenarioEffectState2000780_81421e0_getSoulWeaponCursorDir8ByEffect() != entry->unk_04) {
            continue;
        }
        *dir = call_getSoulWeaponCursorDir8_getSoulWeaponCursorDir8ByEffect(
            call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect(), entry->unk_04);
        return true;
    }
    return false;
}

/* Pass 2: an effect adjacent to the player's current tile. */
static bool find_effect_adjacent_to_player(u32 *dir) {
    for (u32 i = 0; i < SOUL_EFFECT_ENTRY_COUNT; i++) {
        Rec_byte_2006670 *entry = &byte_2006670[i];
        if (entry->unk_04 == 0) {
            continue;
        }
        u32 playerTile = call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect();
        bool adjacent = !call_get_isAdjacentPos_getSoulWeaponCursorDir8ByEffect(playerTile, entry->unk_04);
        if (!adjacent) {
            continue;
        }
        *dir = call_getSoulWeaponCursorDir8_getSoulWeaponCursorDir8ByEffect(
            call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect(), entry->unk_04);
        return true;
    }
    return false;
}

u32 soul_weapon_cursor_dir_by_effect(void) {
    u32 dir;
    if (find_effect_on_scenario_tile(&dir)) {
        return dir;
    }
    if (find_effect_adjacent_to_player(&dir)) {
        return dir;
    }
    return CURSOR_DIR_NONE;
}

/* getSoulWeaponCursorDir8ByEffect: -> r0 (the original restores r4-r7 via pop) */
Next getSoulWeaponCursorDir8ByEffect(void) {
    R0 = soul_weapon_cursor_dir_by_effect();
    RETURN_TO_CALLER();
}

/* ── battle_tickSoulWeaponCursorSlots_8142BB6 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SlotSearch find_effect_slot(u32 target);
CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);
u32 alloc_overworld_map_object(u32 object_index, u32 pos_x, u32 pos_y, u32 pos_z, u32 param);

enum {
    CURSOR_SLOT_COUNT = 20,
    CURSOR_SLOT_TRIGGERED = 4,    /* slot state once its effect has been started */
    TRIGGER_EFFECT_OBJECT = 0x13, /* map object spawned at the slot's cursor position */
    TRIGGER_EFFECT_SOUND = 0x6D   /* sound played with that effect */
};

/* Spawn the trigger effect object at the slot's on-screen cursor position. */
static void spawn_slot_effect(const Rec_byte_2006670 *slot) {
    CursorCameraPos pos = soul_weapon_cursor_camera_pos(slot->unk_04);
    alloc_overworld_map_object(TRIGGER_EFFECT_OBJECT, pos.x, pos.y, 0, 0);
}

/* For every occupied slot whose id is in the scenario effect table: mark it triggered, spawn an effect object
 * at its on-screen position and play a sound. Returns the value left by the last table lookup, or
 * last_lookup_value unchanged when every slot is empty. */
u32 trigger_slot_effects(u32 last_lookup_value, u32 sound_param) {
    Rec_byte_2006670 *slot = byte_2006670;

    for (s32 i = 0; i < CURSOR_SLOT_COUNT; i++, slot++) {
        u32 id = slot->unk_04;
        if (id == 0) {
            continue;
        }

        SlotSearch search = find_effect_slot(id);
        last_lookup_value = search.last;
        if (search.found == 0) {
            continue;
        }

        slot->unk_06 = CURSOR_SLOT_TRIGGERED;
        spawn_slot_effect(slot);
        call_PlaySoundEffect(TRIGGER_EFFECT_SOUND, sound_param);
    }

    return last_lookup_value;
}

Next battle_tickSoulWeaponCursorSlots_8142BB6(void) {
    u32 sound_param = R2;
    u32 entry_r3 = R3;
    trigger_slot_effects(R1, sound_param);
    R2 = sound_param;
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── battle_enterLoc8142BFEWithR7Of20_8142BF4 ── */
void mark_adjacent_navicust_slots(u32 mark);

enum { ADJACENT_SLOT_MARK_20 = 20 };

/* battle_enterLoc8142BFEWithR7Of20_8142BF4(): mark the adjacent NaviCust slots with 20.
 * The flags are those of the slot loop's last compare, which is equal. */
Next battle_enterLoc8142BFEWithR7Of20_8142BF4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    mark_adjacent_navicust_slots(ADJACENT_SLOT_MARK_20);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_CMP(0, 0);
    RETURN_TO_CALLER();
}

/* ── ow_markAdjacentNavicust ── */
u32 get_player_coords_and_process(void);
AdjacencyResult check_adjacent_pos(u32 posA, u32 posB);

/* Navicust slot table (byte_2006670), as this part uses it:
 * unk_04 is a packed tile position (0 = unused slot),
 * unk_06 is a mark byte, set for slots adjacent to the player. */
enum { NAVICUST_SLOT_COUNT = 20, ADJACENT_SLOT_MARK = 0xC };

/* Mark every used Navicust slot that is on or next to the player's tile.
 * Shared by ow_markAdjacentNavicust and loc_8142BFE; `mark` is the value written. */
void mark_adjacent_navicust_slots(u32 mark) {
    for (u32 i = 0; i < NAVICUST_SLOT_COUNT; i++) {
        if (byte_2006670[i].unk_04 == 0) { /* unused slot: skip */
            continue;
        }

        u32 player_tile = get_player_coords_and_process();

        if (check_adjacent_pos(player_tile, byte_2006670[i].unk_04).adjacent != 0) {
            byte_2006670[i].unk_06 = mark;
        }
    }
}

/* Entry point: mark the slots adjacent to the player. */
Next ow_markAdjacentNavicust(void) {
    mark_adjacent_navicust_slots(ADJACENT_SLOT_MARK);
    RETURN_TO_CALLER();
}

/* Entry into the shared body with the mark value chosen by the caller; pops the
 * caller's saved frame, as the original's final pop does. The final loop compare
 * (count against count) leaves C set and V clear. */
Next loc_8142BFE(void) {
    mark_adjacent_navicust_slots(R7);
    SET_FLAGS_CMP(NAVICUST_SLOT_COUNT, NAVICUST_SLOT_COUNT);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_countAliveActorsOnTeam_8142C20 ── */
#define ACTOR_ENTRY_COUNT 20

/* Count the living actors in the battle actor table that are on the given team. */
u32 count_alive_actors_on_team(u32 team) {
    u32 alive = 0;

    for (u32 i = 0; i < ACTOR_ENTRY_COUNT; i++) {
        Rec_byte_2006670 *entry = &byte_2006670[i];

        if (entry->unk_04 != 0 && entry->unk_06 == team) {
            alive++;
        }
    }
    return alive;
}

Next battle_countAliveActorsOnTeam_8142C20(void) {
    R0 = count_alive_actors_on_team(R0);
    RETURN_TO_CALLER();
}

/* ── ow_dealDamageToCurrentNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviHp get_max_and_cur_hp(u32 which_navi);
/* generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 calls its typed function get_max_and_cur_hp directly (C values, no guest registers) */
static inline u32 call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 which_navi) {
    return get_max_and_cur_hp(which_navi).cur_hp;
}

void cap_navi_stat_and_store(u32 navi, u32 value);
/* generated wrapper: pet_clampNaviStatToCap_80010EC calls its typed function cap_navi_stat_and_store directly (C values, no guest registers) */
static inline void call_pet_clampNaviStatToCap_80010EC(u32 navi, u32 value) {
    cap_navi_stat_and_store(navi, value);
}

OWPlayerCoords read_ow_player_coords(void);
u32 alloc_overworld_map_object(u32 object_index, u32 pos_x, u32 pos_y, u32 pos_z, u32 param);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    HIT_EFFECT_MAP_OBJECT = 0x13, /* overworld map object spawned on the player */
    HIT_EFFECT_PARAM = 4,
    HIT_SHAKE_MAGNITUDE = 1,
    HIT_SHAKE_FRAMES = 0x14,
    SECOND_HIT_SOUND = 0x0D + 0xFF
};

/* Deal `damage` to the player's current Navi: subtract it from the Navi's HP (floored at 0),
 * clamp the result to the Navi's cap, then spawn the hit effect at the player's position,
 * shake the camera and play the hit sounds. Returns what the camera shake setup returned. */
u32 deal_damage_to_current_navi(s32 damage) {
    u32 navi = call_GetCurPETNavi();
    s32 current_hp = call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);

    s32 remaining_hp = 0;
    if (current_hp >= damage) {
        remaining_hp = current_hp - damage;
    }

    u32 navi_now = call_GetCurPETNavi();
    call_pet_clampNaviStatToCap_80010EC(navi_now, remaining_hp);

    /* Spawn the hit effect at the player's overworld position. */
    OWPlayerCoords pos = read_ow_player_coords();
    alloc_overworld_map_object(HIT_EFFECT_MAP_OBJECT, pos.x, pos.y, pos.z, HIT_EFFECT_PARAM);

    /* Shake the camera, then play the two hit sounds. */
    u32 shake_result = camera_initShakeEffect(HIT_SHAKE_MAGNITUDE, HIT_SHAKE_FRAMES);
    play_sound_effect(SOUND_HIT_6B, shake_result);
    play_sound_effect(SECOND_HIT_SOUND, shake_result);
    return shake_result;
}

/* ow_dealDamageToCurrentNavi(r0 = damage) -> r2
 * The original pushes and pops r4-r7, so the callees' changes to them are undone here. */
Next ow_dealDamageToCurrentNavi(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = deal_damage_to_current_navi((s32)R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_emptyStub_8142C90 ── */
/* battleObject_emptyStub_8142C90: 08142C90-08142C94 THUMB, bn6f asm37_1.s:2302
 * An empty stub. The original pushes r4-r7 and lr, then pops them back,
 * returning to the caller. Nothing is computed, so the typed body is empty.
 * The saved registers are restored unchanged, so the port does not reproduce
 * the push/pop. Stack slots below SP keep the pushed values in the original;
 * no caller reads them. */
void battleObject_emptyStub(void) {
}

/* inputs: lr. outputs: none. preserved: r4 r5 r6 r7 */
Next battleObject_emptyStub_8142C90(void) {
    battleObject_emptyStub();
    RETURN_TO_CALLER();
}

/* ── init_queueBeastSpGfx ── */
/* Beast-Out SP sprite graphics: destination in VRAM and transfer length */
enum {
    BEAST_SP_GFX_VRAM_DEST = 0x6006C00, /* VRAM address the Beast-Out SP tiles are uploaded to */
    BEAST_SP_GFX_TRANSFER_LEN = 0x420,  /* length of the Beast-Out SP tile upload */
};

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Queue a VRAM transfer that uploads the Beast-Out SP sprite graphics.
 * The result carries no information: it is returned zeroed. */
call_QueueEightWordAlignedGFXTransfer_result_init_queueBeastSpGfx queue_beast_sp_gfx(void) {
    queue_eight_word_transfer(A_beastSpGfxTiles, BEAST_SP_GFX_VRAM_DEST, BEAST_SP_GFX_TRANSFER_LEN);
    return (call_QueueEightWordAlignedGFXTransfer_result_init_queueBeastSpGfx){0};
}

/* init_queueBeastSpGfx() */
Next init_queueBeastSpGfx(void) {
    queue_beast_sp_gfx();
    RETURN_TO_CALLER();
}

/* ── battle_resolveMapTileAddr_8142CB0 ── */
u32 calc_map_tile_offset(void);
u32 resolve_map_tile_addr(u32 base_addr, const MapTilesState200be70 *tiles_state,
                          const Rec_resolve_map_tile_addr_tile_data_ptr *tile_data);

/* The address, in the tilemap's second layer, of the map tile that the camera position picks. */
u16 *resolve_map_tile_address(void) {
    const TilemapHeader *tilemap = eMapTilesState200be70.TilemapPtr;
    const u8 *second_layer = (const u8 *)tilemap + tilemap->SecondLayerOffset;
    u32 tile_offset = resolve_map_tile_addr(calc_map_tile_offset(), &eMapTilesState200be70,
                                            (const Rec_resolve_map_tile_addr_tile_data_ptr *)(uintptr_t)A_unk_2000B40);

    return (u16 *)(second_layer + tile_offset);
}

/* battle_resolveMapTileAddr_8142CB0() -> r0 = tile address; r5-r7 preserved */
Next battle_resolveMapTileAddr_8142CB0(void) {
    u32 saved_r5 = R5;
    R0 = (u32)(uintptr_t)resolve_map_tile_address();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_stampMapTileTemplate ── */
enum {
    /* Width in cells of each tile template. */
    TEMPLATE_ROW_STRIDE = 8,

    /* The two cells of row 0 that are stamped. */
    HEADER_ROW = 0,
    HEADER_LEFT_COLUMN = 3,
    HEADER_RIGHT_COLUMN = 4,

    /* Rows 1 and 2 are stamped over the wide column span. */
    UPPER_BODY_ROW = 1,
    LOWER_BODY_ROW = 2,
    BODY_FIRST_COLUMN = 1,
    BODY_END_COLUMN = 7,

    /* Row 3 is stamped over the narrow column span. */
    BOTTOM_ROW = 3,
    BOTTOM_FIRST_COLUMN = 3,
    BOTTOM_END_COLUMN = 5
};

/* Index of one cell in a grid of rows that are row_stride cells wide. */
static u32 cell_index(u32 row_stride, u32 row, u32 col) {
    return row_stride * row + col;
}

/* Stamp a tile template onto a map-tile destination buffer.
 *   dest      – address of the map tile buffer to stamp
 *   tile_type – index (0 or 1) selecting the template table entry
 *
 * Reads the destination row width from the global map-tiles state,
 * then copies two cells of row 0 and three rows of column spans from the
 * selected template into the destination at the matching positions.
 * Row 0 uses the same position in both, so it does not depend on the width. */
void stamp_map_tile_template(u16 *dest, u32 tile_type) {
    u32 dest_row_width = eMapTilesState200be70.MapWidth;
    /* The destination address and the template table entries are plain numbers. */
    const u16 *template_cells = off_8142D44[tile_type];
    u16 *dest_cells = dest;

    u32 header_left = cell_index(TEMPLATE_ROW_STRIDE, HEADER_ROW, HEADER_LEFT_COLUMN);
    u32 header_right = cell_index(TEMPLATE_ROW_STRIDE, HEADER_ROW, HEADER_RIGHT_COLUMN);
    dest_cells[header_left] = template_cells[header_left];
    dest_cells[header_right] = template_cells[header_right];

    for (u32 col = BODY_FIRST_COLUMN; col < BODY_END_COLUMN; col++) {
        u32 src = cell_index(TEMPLATE_ROW_STRIDE, UPPER_BODY_ROW, col);
        u32 dst = cell_index(dest_row_width, UPPER_BODY_ROW, col);
        dest_cells[dst] = template_cells[src];
    }

    for (u32 col = BODY_FIRST_COLUMN; col < BODY_END_COLUMN; col++) {
        u32 src = cell_index(TEMPLATE_ROW_STRIDE, LOWER_BODY_ROW, col);
        u32 dst = cell_index(dest_row_width, LOWER_BODY_ROW, col);
        dest_cells[dst] = template_cells[src];
    }

    for (u32 col = BOTTOM_FIRST_COLUMN; col < BOTTOM_END_COLUMN; col++) {
        u32 src = cell_index(TEMPLATE_ROW_STRIDE, BOTTOM_ROW, col);
        u32 dst = cell_index(dest_row_width, BOTTOM_ROW, col);
        dest_cells[dst] = template_cells[src];
    }
}

/* ow_stampMapTileTemplate(dest address, tile type) – only guest memory is modified;
 * the callee-saved registers are left as the caller set them. */
Next ow_stampMapTileTemplate(void) {
    stamp_map_tile_template(G(u16, R0), R1);
    RETURN_TO_CALLER();
}

/* ── ow_redrawMapTilemapsCb ── */
void redraw_tilemap_at_camera(void);

/* Repaint both tilemap layers of the overworld map window centered on the camera. */
void redraw_map_tilemaps(void) {
    redraw_tilemap_at_camera();
}

/* Callback form of the overworld map tilemap redraw. */
Next ow_redrawMapTilemapsCb(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    redraw_map_tilemaps();
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7, R8 = kept_r8, R9 = kept_r9, R12 = kept_r12;
    RETURN_TO_CALLER();
}

/* ── ow_calcMapTileOffset_8142D58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 ow_getAreaMapTilesOffset_impl(void);
/* generated wrapper: ow_getAreaMapTilesOffset calls its typed function ow_getAreaMapTilesOffset_impl directly (C values, no guest registers) */
static inline u32 call_ow_getAreaMapTilesOffset(void) {
    return ow_getAreaMapTilesOffset_impl();
}

enum {
    CAMERA_POSITION_CENTER = 0x80, /* camera position byte is centered on this value */
    MAP_BORDER_TILES = 2,          /* tiles of the map width that are not part of the row stride */
    MAP_TILE_ENTRY_BYTES = 4       /* bytes of one step of the offset */
};

/* Compute the byte offset within the area map tile array for the current
 * camera position. The position byte is centered at CAMERA_POSITION_CENTER;
 * the map width determines the row stride. */
u32 calc_map_tile_offset(void) {
    u8 map_width = eMapTilesState200be70.MapWidth;
    u8 camera_position = byte_2000B48; /* Camera position byte */

    /* Distance from center, kept as unsigned magnitude */
    u32 distance;
    if (camera_position >= CAMERA_POSITION_CENTER) {
        distance = camera_position - CAMERA_POSITION_CENTER;
    } else {
        distance = CAMERA_POSITION_CENTER - camera_position;
    }

    /* wraps mod 2^32 as in ARM */
    u32 offset = MAP_TILE_ENTRY_BYTES * distance * (map_width - MAP_BORDER_TILES);

    u32 base_offset = call_ow_getAreaMapTilesOffset();

    if (camera_position >= CAMERA_POSITION_CENTER) {
        return base_offset - offset;
    }
    return base_offset + offset;
}

/* ow_calcMapTileOffset_8142D58() -> r0 */
Next ow_calcMapTileOffset_8142D58(void) {
    R0 = calc_map_tile_offset();
    RETURN_TO_CALLER();
}

/* ── map_resolveTileAddress_8142DA0 ── */
/* The row index stored in the tile data is biased around this midpoint. */
enum { ROW_INDEX_CENTER = 0x80 };

/* Resolve a map tile's RAM address by moving a base pointer up or down.
 * The distance of the row index from the midpoint is the number of steps: an
 * index at or above it moves forward, one below it moves backward.
 *
 * offset = (delta * 2 * width + delta * 4) * 2 */
u32 resolve_map_tile_addr(u32 base_addr, const MapTilesState200be70 *tiles_state,
                          const Rec_resolve_map_tile_addr_tile_data_ptr *tile_data) {
    u32 map_width = tiles_state->MapWidth;
    u32 row_index = tile_data->unk_09;
    u32 delta, offset;

    if (row_index >= ROW_INDEX_CENTER) {
        delta = row_index - ROW_INDEX_CENTER;
        offset = ((delta << 1) * map_width + (delta << 2)) << 1;
        return base_addr + offset;
    } else {
        delta = ROW_INDEX_CENTER - row_index;
        offset = ((delta << 1) * map_width + (delta << 2)) << 1;
        return base_addr - offset;
    }
}

/* map_resolveTileAddress_8142DA0(r0 = base address) -> r0 = adjusted tile address */
Next map_resolveTileAddress_8142DA0(void) {
    R0 = resolve_map_tile_addr(R0, &eMapTilesState200be70, G(Rec_resolve_map_tile_addr_tile_data_ptr, A_unk_2000B40));
    RETURN_TO_CALLER();
}

/* ── ow_getAreaMapTilesOffset ── */
/* Tile-offset lookup table for area maps: one halfword per map area. */
#define AREA_MAP_TILE_OFFSETS byte_8142E0C

enum {
    SKY_AREA_TILE_OFFSET_ENTRY = 3 /* table entry the Sky Area always uses */
};

/* Return the tile offset used to draw the area map for the current map.
 * Map group 0x85 is the special Sky Area, which always uses entry 3;
 * every other group uses its own area number from the game state.
 * The game state is found through the toolkit's GameStatePtr field. */
u32 ow_getAreaMapTilesOffset_impl(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;

    u32 area_id;
    if (map_group == MAP_GROUP_OVERWORLD) {
        area_id = SKY_AREA_TILE_OFFSET_ENTRY;
    } else {
        area_id = game_state->MapNumber; /* current area number */
    }

    return AREA_MAP_TILE_OFFSETS[area_id];
}

/* ow_getAreaMapTilesOffset() -> r0 */
Next ow_getAreaMapTilesOffset(void) {
    R0 = ow_getAreaMapTilesOffset_impl();
    RETURN_TO_CALLER();
}
