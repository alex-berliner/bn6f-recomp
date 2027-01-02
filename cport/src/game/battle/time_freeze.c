/*
 * battle/time_freeze.c
 * The screen dimming, the chip name display and the phase steps of time-freeze chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_setBattleEffectParam2_800B884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_set_battle_effect_param2_entry *
call_byte_203CF00_getEntryPtr_800BF5C_object_setBattleEffectParam2_800B884(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_set_battle_effect_param2_entry, result + A_byte_203CF00);
}

/* Stores the low byte of `value` at byte offset 1 of the entry that
 * byte_203CF00_getEntryPtr_800BF5C finds for `entryKey`. */
void set_battle_effect_param2(u32 entryKey, u8 value) {
    Rec_set_battle_effect_param2_entry *entry =
        call_byte_203CF00_getEntryPtr_800BF5C_object_setBattleEffectParam2_800B884(entryKey);
    u8 *entryBytes = (u8 *)entry; /* the entry is 0x50 bytes; byte 1 is set */
    entryBytes[1] = value;
}

/* object_setBattleEffectParam2_800B884(r0 = entry key, r1 = value).
 * The callee overwrites r1, but the original saves and restores it, so r1 is preserved. */
Next object_setBattleEffectParam2_800B884(void) {
    u32 value = R1;
    set_battle_effect_param2(R0, (u8)value);
    R1 = value;
    RETURN_TO_CALLER();
}

/* ── battleObject_getIndex_800B892 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_battleObject_getIndex_entry *call_byte_203CF00_getEntryPtr_800BF5C_battleObject_getIndex_800B892(
    u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_battleObject_getIndex_entry, result + A_byte_203CF00);
}

/* Returns the byte at offset 1 of the entry pointer that byte_203CF00_getEntryPtr_800BF5C
 * yields for the given object. */
u32 battleObject_getIndex(u32 object) {
    Rec_battleObject_getIndex_entry *entry =
        call_byte_203CF00_getEntryPtr_800BF5C_battleObject_getIndex_800B892(object);
    return entry->unk_01;
}

/* battleObject_getIndex_800B892: r0 -> r0 */
Next battleObject_getIndex_800B892(void) {
    R0 = battleObject_getIndex(R0);
    RETURN_TO_CALLER();
}

/* ── battle_resetObjAnimState_800B89C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_reset_obj_anim_state_entry *call_byte_203CF00_getEntryPtr_800BF5C_battle_resetObjAnimState_800B89C(
    u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_reset_obj_anim_state_entry, result + A_byte_203CF00);
}

/* Clears the animation state of the entry returned by getEntryPtr:
 * the byte at offset +1 and the word at offset +8. */
void reset_obj_anim_state(u32 key) {
    Rec_reset_obj_anim_state_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battle_resetObjAnimState_800B89C(key);
    entry->unk_01 = 0;
    entry->unk_08 = 0;
}

/* battle_resetObjAnimState_800B89C(r0 = key) -> nothing */
Next battle_resetObjAnimState_800B89C(void) {
    reset_obj_anim_state(R0);
    RETURN_TO_CALLER();
}

/* ── writeByteToWorkSlots0And1_800B8AC ── */
u32 byte_203CF00_entry_offset(u32 index);

/* Store value in the first byte of the byte_203CF00 entries for slots 0 and 1.
 * byte_203CF00 has no typed global and the entry helper returns only a numeric offset, so the
 * G() casts stay until the array is declared as Rec_run_chip_attack_state_entry in the headers. */
void write_byte_to_work_slots_0_and_1(u8 value) {
    Rec_run_chip_attack_state_entry *slot0_entry =
        (Rec_run_chip_attack_state_entry *)((u8 *)byte_203CF00 + byte_203CF00_entry_offset(0));
    slot0_entry->unk_00 = value;

    Rec_run_chip_attack_state_entry *slot1_entry =
        (Rec_run_chip_attack_state_entry *)((u8 *)byte_203CF00 + byte_203CF00_entry_offset(1));
    slot1_entry->unk_00 = value;
}

/* writeByteToWorkSlots0And1_800B8AC(r0 = value) -> r4 preserved (not touched) */
Next writeByteToWorkSlots0And1_800B8AC(void) {
    write_byte_to_work_slots_0_and_1((u8)R0);
    RETURN_TO_CALLER();
}

/* ── entryTable_isSlotIdMatch_800B8C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline u8 *call_byte_203CF00_getEntryPtr_800BF5C_entryTable_isSlotIdMatch_800B8C2(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(u8, result + A_byte_203CF00);
}

/* Returns 1 if the byte at the entry pointed to by getEntryPtr(value) equals value, else 0.
 * The comparison is on the full 32-bit value, matching the original cmp of a zero-extended
 * byte against the saved argument. */
u32 entry_byte_matches(u32 value) {
    u8 *entry = call_byte_203CF00_getEntryPtr_800BF5C_entryTable_isSlotIdMatch_800B8C2(value);
    if (*entry == value) {
        return 1;
    }
    return 0;
}

/* entryTable_isSlotIdMatch_800B8C2(r0 = value) -> r0 (1 if matched, else 0); flags are not part of the contract. */
Next entryTable_isSlotIdMatch_800B8C2(void) {
    R0 = entry_byte_matches(R0);
    RETURN_TO_CALLER();
}

/* ── sub_800B8D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_entry_tag_matches_id_entry *call_byte_203CF00_getEntryPtr_800BF5C_sub_800B8D8(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_entry_tag_matches_id_entry, result + A_byte_203CF00);
}

/* Returns 1 if the byte at offset 3 of the entry for `id` equals `id`, else 0.
 * Compares the full 32-bit id, so ids above 0xFF never match. */
u32 entry_tag_matches_id(u32 id) {
    Rec_entry_tag_matches_id_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_sub_800B8D8(id);
    u32 tag = entry->unk_03;
    return (tag == id) ? 1u : 0u;
}

/* sub_800B8D8(r0 = id) -> r0 = 1 if the entry's tag matches id, else 0 */
Next sub_800B8D8(void) {
    R0 = entry_tag_matches_id(R0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectAtColumn2Or5Row4_800B8EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_800B8EE;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_800B8EE call_object_getCoordinatesForPanels_sub_800B8EE(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_800B8EE){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_800B8EE(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    PANEL_COLUMNS_PER_SIDE_battle_spawnEffectAtColumn2Or5Row4_800B8EE = 3,
    SIDE_MIDDLE_COLUMN = 2, /* middle column of the left side */
    EFFECT_PANEL_ROW = 4,
    EFFECT_HEIGHT = 0x780000, /* 16.16 fixed-point z position */
    EFFECT_PARAMS = 0x1E,
    EFFECT_SPAWN_SOUND = 0xA5
};

/* Spawns a type 0 effect object over row 4, column 5 (index 0) or column 2
 * (index 1), then plays its sound effect. */
void play_panel_hit_effect(u32 panel_index) {
    u32 column =
        (panel_index ^ 1u) * PANEL_COLUMNS_PER_SIDE_battle_spawnEffectAtColumn2Or5Row4_800B8EE + SIDE_MIDDLE_COLUMN;
    call_object_getCoordinatesForPanels_result_sub_800B8EE coords =
        call_object_getCoordinatesForPanels_sub_800B8EE(column, EFFECT_PANEL_ROW);

    spawn_effect_object_0(coords.x, coords.y, EFFECT_HEIGHT, EFFECT_PARAMS);

    /* the sound call's second argument is the effect's screen y */
    call_PlaySoundEffect_sub_800B8EE(EFFECT_SPAWN_SOUND, coords.y);
}

/* Entry point: r0 = panel index, returns nothing; r4 and r5 keep their entry values */
Next battle_spawnEffectAtColumn2Or5Row4_800B8EE(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    play_panel_hit_effect(R0);
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── object_timefreezeBegin ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_object_timefreezeBegin(u32 value) {
    return battle_network_invert(value).result;
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_object_timefreezeBegin(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

u32 entry_tag_matches_id(u32 id);
/* generated wrapper: sub_800B8D8 calls its typed function entry_tag_matches_id directly (C values, no guest registers) */
static inline u32 call_sub_800B8D8_object_timefreezeBegin(u32 id) {
    return entry_tag_matches_id(id);
}

BattleFlagsResult set_battle_flags(u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline void call_battle_setFlags(u32 flagBits) {
    set_battle_flags(flagBits);
}

/* Battle flag bit raised for a time freeze (ORed into the battle flags halfword). */
enum { BATTLE_FLAG_TIMEFREEZE = 4 };

/* Dispatch request bit queued when a time freeze begins and the network is not inverted. */
enum { DISPATCH_REQUEST_TIMEFREEZE = 0x40 };

/* Begin a time freeze on the object: if the alliance's network is not inverted,
 * queue the time-freeze dispatch first. If the alliance check passes, set the
 * time-freeze battle flag. Then clear the alliance's freeze counter and move the
 * object to the freeze-update state. */
void object_timefreeze_begin(BattleObject *obj) {
    if (call_battle_networkInvert_object_timefreezeBegin(obj->Alliance) == 0) {
        call_dispatch_801DACC_object_timefreezeBegin(DISPATCH_REQUEST_TIMEFREEZE);
    }

    if (call_sub_800B8D8_object_timefreezeBegin(obj->Alliance) != 0) {
        call_battle_setFlags(BATTLE_FLAG_TIMEFREEZE);
    }

    eFreezeCounterByAlliance[obj->Alliance] = 0;
    obj->CurState = CUR_STATE_UPDATE;
}

/* object_timefreezeBegin: takes the object's address; returns nothing. */
Next object_timefreezeBegin(void) {
    object_timefreeze_begin(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_dimScreen ── */
/* Constants for the screen-dim phase. */
enum {
    SCREEN_DIM_FADE_ID = 0x3C,     /* fade id for the dim-to-dark fade */
    SCREEN_DIM_FADE_TIMER = 4,     /* timer argument of the dim fade */
    CUR_ACTION_STEP_AFTER_DIM = 4, /* action step: move to the state after the dim */
};

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);

/* object_dimScreen: advance an object's screen-dim phase.
 * On first entry, start the fade and reset the timer. Each call bumps the timer.
 * When the fade finishes, advance the action by one step and clear the phase counter. */
void update_dim_screen(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* the last three arguments are only carried through to the unused result */
        set_screen_fade(SCREEN_DIM_FADE_ID, SCREEN_DIM_FADE_TIMER, 0);
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    obj->Timer++;

    if (screen_fade_active_flag() == 0) {
        obj->CurAction += CUR_ACTION_STEP_AFTER_DIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* object_dimScreen(object) */
Next object_dimScreen(void) {
    update_dim_screen(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitScreenFadeEnd ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    STEP_FADE_ID = 0x78,    /* fade started by this step */
    STEP_FADE_TIMER = 0x80, /* timer value handed to that fade */
    NEXT_ACTION_OFFSET = 4  /* distance to the object's next action */
};

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive_battle_waitScreenFadeEnd(void) {
    return screen_fade_active_flag();
}

/* Battle step: start a screen fade on the first frame, then wait for it to finish
 * and advance the object's current action. */
void wait_screen_fade_end(BattleObject *obj) {
    BattleObject *object = obj;

    if (object->PhaseInitialized == 0) {
        /* Offset 0 is the first fade slot, as in SetScreenFade itself. */
        set_screen_fade(STEP_FADE_ID, STEP_FADE_TIMER, 0);
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    object->Timer++;

    /* The active flag is zero once the fade is over. */
    if (call_IsScreenFadeActive_battle_waitScreenFadeEnd() == 0) {
        object->CurAction += NEXT_ACTION_OFFSET;
        /* Reset both the phase and its initialized flag for the next action. */
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_waitScreenFadeEnd(r5 = battle object) */
Next battle_waitScreenFadeEnd(void) {
    wait_screen_fade_end(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_drawChipName ── */
enum {
    CHIP_FLAG_MASK = 0x10000, /* battle screen update bit used by the chip-name banner */
    CHIP_SOUND_EFFECT = 0x173,

    /* per-alliance state while the chip name is being announced */
    SIDE_STATE_IDLE_object_drawChipName = 0,
    SIDE_STATE_ANNOUNCE = 2,
    SIDE_STATE_HOLDING = 3,
    SIDE_STATE_ADVANCING = 4,
    SIDE_STATE_FINISHED_object_drawChipName = 5,

    CHIP_DATA_SHOWS_DAMAGE = 1 << 1, /* chip data flag: the banner shows a damage number */

    KIND_CHIP_NAME = 0x4C,          /* banner effect kind */
    KIND_CHIP_NAME_INVERTED = 0x50, /* banner effect kind when the inverted alliance is nonzero */

    ACTION_STEP_NEXT = 4,
    ACTION_STEP_SKIP = 8
};

/* chip data record, layout as this function uses it */
typedef struct {
    u8 pad_00[9];
    u8 Flags;
} ChipNameChipData;

void set_battle_effect_param2(u32 entryKey, u8 value);
/* generated wrapper: object_setBattleEffectParam2_800B884 calls its typed function set_battle_effect_param2 directly (C values, no guest registers) */
static inline void call_alliance_set_state(u32 alliance, u32 state) {
    set_battle_effect_param2(alliance, (u8)state);
}

u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_alliance_phase_query(u32 value) {
    return battleObject_getIndex(value);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_chip_flags_clear(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_event_dispatch(u32 flags) {
    run_update_handlers_dispatch_801DACC(flags, false);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_network_invert(u32 alliance) {
    return battle_network_invert(alliance).result;
}

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_play_chip_sound(u32 sfx) {
    play_sound_effect(sfx, 0);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_cross_net_ready(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 entry_byte_matches(u32 value);
/* generated wrapper: entryTable_isSlotIdMatch_800B8C2 calls its typed function entry_byte_matches directly (C values, no guest registers) */
static inline u32 call_alliance_ready_check(u32 alliance) {
    return entry_byte_matches(alliance);
}

u32 byte_203CF00_entry_offset(u32 index);

/* First visit: mark this alliance as announcing, then, if the opposing alliance is idle or
 * holding, clear the chip-display flag, dispatch the event, look up whether the chip shows
 * damage, and write the chip-name banner. PhaseInitialized is then set so this runs only once. */
static void draw_chip_name(BattleObject *obj) {
    call_alliance_set_state(obj->Alliance, SIDE_STATE_ANNOUNCE);

    u32 opp_state = call_alliance_phase_query(obj->Alliance ^ 1);
    if (opp_state != SIDE_STATE_HOLDING && opp_state != SIDE_STATE_IDLE_object_drawChipName) {
        return;
    }

    call_chip_flags_clear(CHIP_FLAG_MASK);
    call_event_dispatch(CHIP_FLAG_MASK);

    const ChipNameChipData *chip_data = (const ChipNameChipData *)chip_data_ptr_getChip8021DA8(obj->ChipID).addr;

    u32 damage = 0;
    u32 extra = 0;
    if (chip_data->Flags & CHIP_DATA_SHOWS_DAMAGE) {
        damage = obj->Damage;
        extra = obj->Z16Save;
    }

    u32 chip_id = obj->ChipID;
    u32 inverted_alliance = call_network_invert(obj->Alliance);
    dispatch_kind_effect(inverted_alliance ? KIND_CHIP_NAME_INVERTED : KIND_CHIP_NAME, damage, extra, chip_id, false);

    call_play_chip_sound(CHIP_SOUND_EFFECT);
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* PhaseInitialized once the banner has been drawn */
}

/* Banner already drawn: once the cross-net check passes, either hold this alliance while the
 * opposing one is still busy, or advance CurAction by one or two steps. */
static void advance_chip_name_phase(BattleObject *obj) {
    if (call_cross_net_ready() != 0) {
        return;
    }

    /* If this alliance's entry does not match, look at the opposing alliance: unless it is
     * idle or finished, hold and leave CurAction alone. */
    if (call_alliance_ready_check(obj->Alliance) == 0) {
        u32 opp_state = call_alliance_phase_query(obj->Alliance ^ 1);
        if (opp_state != SIDE_STATE_IDLE_object_drawChipName && opp_state != SIDE_STATE_FINISHED_object_drawChipName) {
            call_alliance_set_state(obj->Alliance, SIDE_STATE_HOLDING);
            return;
        }
    }

    call_alliance_set_state(obj->Alliance, SIDE_STATE_ADVANCING);

    u32 entry_offset = byte_203CF00_entry_offset(obj->Alliance);
    Rec_run_chip_attack_state_entry *entry = &byte_203CF00[entry_offset / sizeof(Rec_run_chip_attack_state_entry)];
    u32 step = ACTION_STEP_NEXT;
    if (entry->unk_02 == 0 && entry->Object->HP == 0) {
        step = ACTION_STEP_SKIP;
    }

    obj->CurAction += step;
    obj->CurPhaseAndPhaseInitialized = 0;
}

void chip_name_dispatch(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        draw_chip_name(obj);
    } else {
        advance_chip_name_phase(obj);
    }
}

/* The object and the two other preserved values are put back, since a callee can change them. */
Next object_drawChipName(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    chip_name_dispatch(G(BattleObject, object));
    R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSnakeArm_800BA8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(u32 object) {
    return battleObject_getIndex(object);
}

void set_battle_effect_param2(u32 entryKey, u8 value);
/* generated wrapper: object_setBattleEffectParam2_800B884 calls its typed function set_battle_effect_param2 directly (C values, no guest registers) */
static inline void call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(u32 entryKey,
                                                                                               u32 value) {
    set_battle_effect_param2(entryKey, (u8)value);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_snake_arm_start_chip *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_snake_arm_start_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battleObject_stepSnakeArm_800BA8A(u32 value) {
    return battle_network_invert(value).result;
}

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_stepSnakeArm_800BA8A(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 entry_byte_matches(u32 value);
/* generated wrapper: entryTable_isSlotIdMatch_800B8C2 calls its typed function entry_byte_matches directly (C values, no guest registers) */
static inline u32 call_sub_800B8C2(u32 value) {
    return entry_byte_matches(value);
}

u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_snake_arm_resolve_entry *call_byte_203CF00_getEntryPtr_800BF5C_battleObject_stepSnakeArm_800BA8A(
    u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_snake_arm_resolve_entry, result + A_byte_203CF00);
}

enum {
    SNAKE_ARM_START_FLAGS = 0x10000,
    SNAKE_ARM_SOUND = 0x74 + 0xFF,
    SNAKE_ARM_KIND_LOCAL = 0x4C, /* effect kind when the alliance is not network-inverted */
    SNAKE_ARM_KIND_INVERTED = 0x50,
    SNAKE_ARM_CHIP_RANGE_FIRST = 0xDD,
    SNAKE_ARM_CHIP_RANGE_LAST_OFFSET = 0x3B,
    SNAKE_ARM_COUNTER_ENTRY_VALUE = 0xBA,
    SNAKE_ARM_CHIP_SHOWS_DAMAGE = 0x2, /* chip record flag bit */

    /* per-alliance battle effect state (second byte of the byte_203CF00 entry) */
    SLOT_STATE_NONE = 0,
    SLOT_STATE_REQUESTED = 2,
    SLOT_STATE_YIELDING = 3,
    SLOT_STATE_PROCEEDING = 4,
    SLOT_STATE_FINISHED = 5,

    /* changes to CurAction, relative to the current action */
    ACTION_STEP_COUNTERED = -4,
    ACTION_STEP_NEXT_battleObject_stepSnakeArm_800BA8A = 4,
    ACTION_STEP_NO_HP = 8
};

TableEntryFields read_table_entry(u32 index);
/* generated wrapper: getTable2036720EntryFields_802CE78 calls its typed function read_table_entry directly (C values, no guest registers) */
static inline u32 call_get_table_entry_first_field(u32 alliance) {
    return read_table_entry(alliance).hw_00;
}

/* Move the object to another action (relative to the current one) and restart its phases. */
static void snake_arm_change_action(BattleObject *obj, s32 delta) {
    obj->CurAction = obj->CurAction + delta;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* First phase: wait until both sides allow it, then show the chip's effect and play its sound. */
static void snake_arm_start(BattleObject *obj) {
    if (call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(obj->Alliance) != SLOT_STATE_PROCEEDING) {
        call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(obj->Alliance,
                                                                                    SLOT_STATE_REQUESTED);

        u32 opponentState = call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(obj->Alliance ^ 1);
        if (opponentState != SLOT_STATE_YIELDING && opponentState != SLOT_STATE_NONE) {
            return;
        }
    }

    call_flags_clearBits_eStruct2035280_801BED6(SNAKE_ARM_START_FLAGS);
    run_update_handlers_dispatch_801DACC(SNAKE_ARM_START_FLAGS, false);

    /* Damage and its saved extra value are only shown for chips with this flag bit. */
    Rec_snake_arm_start_chip *chip = call_getChip8021DA8(obj->ChipID);
    u32 damage = 0;
    u32 extra = 0;
    if (chip->unk_09 & SNAKE_ARM_CHIP_SHOWS_DAMAGE) {
        damage = obj->Damage;
        extra = obj->Z16Save;
    }

    u32 chipId = obj->ChipID;
    u32 inverted = call_battle_networkInvert_battleObject_stepSnakeArm_800BA8A(obj->Alliance);
    u32 kind = inverted ? SNAKE_ARM_KIND_INVERTED : SNAKE_ARM_KIND_LOCAL;
    KindEffectResult effect = dispatch_kind_effect(kind, damage, extra, chipId, false);

    call_PlaySoundEffect_battleObject_stepSnakeArm_800BA8A(SNAKE_ARM_SOUND, effect.effect_arg2);
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Later phase: once the link is ready and the opponent is in a suitable state,
 * choose which action the snake arm continues with. */
static void snake_arm_resolve(BattleObject *obj) {
    /* The original calls the same readiness check on both sides of this inversion test. */
    call_battle_networkInvert_battleObject_stepSnakeArm_800BA8A(obj->Alliance);
    if (call_comm_checkCrossNetBattleReady_801E754() != 0) {
        return;
    }

    if (call_sub_800B8C2(obj->Alliance) == 0) {
        u32 opponentState = call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(obj->Alliance ^ 1);
        if (opponentState != SLOT_STATE_NONE && opponentState != SLOT_STATE_FINISHED) {
            call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(obj->Alliance,
                                                                                        SLOT_STATE_YIELDING);
            return;
        }
    }

    call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(obj->Alliance, SLOT_STATE_PROCEEDING);

    Rec_snake_arm_resolve_entry *entry =
        call_byte_203CF00_getEntryPtr_800BF5C_battleObject_stepSnakeArm_800BA8A(obj->Alliance);
    if (entry->unk_0C->HP == 0) {
        eFreezeCounterByAlliance[obj->Alliance] = 1;
        snake_arm_change_action(obj, ACTION_STEP_NO_HP);
        return;
    }

    u32 chipOffset = obj->ChipID - SNAKE_ARM_CHIP_RANGE_FIRST;
    if (chipOffset <= SNAKE_ARM_CHIP_RANGE_LAST_OFFSET &&
        call_get_table_entry_first_field(obj->Alliance ^ 1) == SNAKE_ARM_COUNTER_ENTRY_VALUE) {
        snake_arm_change_action(obj, ACTION_STEP_COUNTERED);
    } else {
        snake_arm_change_action(obj, ACTION_STEP_NEXT_battleObject_stepSnakeArm_800BA8A);
    }
}

void snake_arm_step(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        snake_arm_start(obj);
    } else {
        snake_arm_resolve(obj);
    }
}

/* battleObject_stepSnakeArm_800BA8A(r5 = battle object) */
Next battleObject_stepSnakeArm_800BA8A(void) {
    u32 object = R5, gameState = R6, tableRecord = R7;
    snake_arm_step(G(BattleObject, object));
    R5 = object;
    R6 = gameState;
    R7 = tableRecord;
    RETURN_TO_CALLER();
}

/* ── battle_chipUseStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_battle_effect_param2(u32 entryKey, u8 value);
/* generated wrapper: object_setBattleEffectParam2_800B884 calls its typed function set_battle_effect_param2 directly (C values, no guest registers) */
static inline void call_object_setBattleEffectParam2_800B884_battle_chipUseStep(u32 entryKey, u32 value) {
    set_battle_effect_param2(entryKey, (u8)value);
}

u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892_battle_chipUseStep(u32 object) {
    return battleObject_getIndex(object);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_battle_chipUseStep(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_use_start_chipData *call_getChip8021DA8_battle_chipUseStep(u32 which_chip) {
    return G(Rec_chip_use_start_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battle_chipUseStep(u32 value) {
    return battle_network_invert(value).result;
}

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_chipUseStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_chipUseStep(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 entry_byte_matches(u32 value);
/* generated wrapper: entryTable_isSlotIdMatch_800B8C2 calls its typed function entry_byte_matches directly (C values, no guest registers) */
static inline u32 call_sub_800B8C2_battle_chipUseStep(u32 value) {
    return entry_byte_matches(value);
}

u32 byte_203CF00_entry_offset(u32 index);
/* Per-side entry of byte_203CF00; layout as this function uses it. */
typedef struct {
    u8 pad_00[12];
    Rec_chip_use_finish_entryData *Data;
} ChipUseSideEntry;

/* Chip data byte 9: bit 1 means the effect receives the object's damage and saved Z value. */
#define CHIP_DATA_FLAG_HAS_DAMAGE 0x02

#define CHIP_USE_EFFECT_FLAGS   0x10000
#define CHIP_USE_EFFECT_KIND    0x4C
#define CHIP_USE_HIDDEN_KIND    0x50 /* used when battle_networkInvert returns nonzero */
#define CHIP_USE_PLACEHOLDER_ID 0x171
#define CHIP_USE_SOUND          (0x74 + 0xFF)

enum {
    SIDE_STATE_IDLE = 0,
    SIDE_STATE_USING_CHIP = 2,
    SIDE_STATE_WAITING = 3,
    SIDE_STATE_CHIP_DONE = 4,
    SIDE_STATE_FINISHED = 5,

    ACTION_STEP_HALFWORD_SET = 4,
    ACTION_STEP_HALFWORD_CLEAR = 8
};

/* First phase: once the opposing side is in state 0 or 3, show the chip being used
 * (effect and sound) and move on to the waiting phase. */
static void chip_use_start(BattleObject *obj) {
    call_object_setBattleEffectParam2_800B884_battle_chipUseStep(obj->Alliance, SIDE_STATE_USING_CHIP);

    u32 opponentState = call_battleObject_getIndex_800B892_battle_chipUseStep(obj->Alliance ^ 1);
    if (opponentState != SIDE_STATE_WAITING && opponentState != SIDE_STATE_IDLE) {
        return;
    }

    call_flags_clearBits_eStruct2035280_801BED6_battle_chipUseStep(CHIP_USE_EFFECT_FLAGS);
    run_update_handlers_dispatch_801DACC(CHIP_USE_EFFECT_FLAGS, false);

    Rec_chip_use_start_chipData *chipData = call_getChip8021DA8_battle_chipUseStep(obj->ChipID);
    u32 damage = 0;
    u32 savedZ = 0;
    if (chipData->unk_09 & CHIP_DATA_FLAG_HAS_DAMAGE) {
        damage = obj->Damage;
        savedZ = obj->Z16Save;
    }
    u32 chipId = obj->ChipID;

    u32 effectKind;
    u32 shownChipId;
    if (call_battle_networkInvert_battle_chipUseStep(obj->Alliance) == 0) {
        effectKind = CHIP_USE_EFFECT_KIND;
        shownChipId = chipId;
        if (obj->Param4 == 1) {
            shownChipId = CHIP_USE_PLACEHOLDER_ID;
            damage = 0;
            savedZ = 0;
        }
    } else {
        effectKind = CHIP_USE_HIDDEN_KIND;
        shownChipId = CHIP_USE_PLACEHOLDER_ID;
        damage = 0;
        savedZ = 0;
    }

    dispatch_kind_effect(effectKind, damage, savedZ, shownChipId, false);
    /* The second argument is only queued: the queued m4a_SongNumStart never reads it. */
    call_PlaySoundEffect_battle_chipUseStep(CHIP_USE_SOUND, 0);

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Later phase: wait until the battle and the opposing side are ready, then advance the action.
 * The action moves on by 4 or 8 depending on a halfword in this side's entry. */
static void chip_use_finish(BattleObject *obj) {
    if (call_comm_checkCrossNetBattleReady_801E754_battle_chipUseStep() != 0) {
        return;
    }

    if (call_sub_800B8C2_battle_chipUseStep(obj->Alliance) == 0) {
        u32 opponentState = call_battleObject_getIndex_800B892_battle_chipUseStep(obj->Alliance ^ 1);
        if (opponentState != SIDE_STATE_IDLE && opponentState != SIDE_STATE_FINISHED) {
            call_object_setBattleEffectParam2_800B884_battle_chipUseStep(obj->Alliance, SIDE_STATE_WAITING);
            return;
        }
    }

    call_object_setBattleEffectParam2_800B884_battle_chipUseStep(obj->Alliance, SIDE_STATE_CHIP_DONE);

    ChipUseSideEntry *entry = (ChipUseSideEntry *)((u8 *)byte_203CF00 + byte_203CF00_entry_offset(obj->Alliance));
    u32 actionStep = (entry->Data->unk_24 != 0) ? ACTION_STEP_HALFWORD_SET : ACTION_STEP_HALFWORD_CLEAR;

    obj->CurAction += actionStep;
    obj->CurPhaseAndPhaseInitialized = 0;
}

void battle_chip_use_step(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        chip_use_start(obj);
    } else {
        chip_use_finish(obj);
    }
}

/* battle_chipUseStep(r5 = battle object) */
Next battle_chipUseStep(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    battle_chip_use_step(G(BattleObject, object));
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── object_undimScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892_object_undimScreen(u32 object) {
    return battleObject_getIndex(object);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive(void) {
    return screen_fade_active_flag();
}

/* object_undimScreen (0800BC88): fade the battle object's screen back in, then
 * destroy the object once the fade has finished. Returns the object unchanged. */

enum {
    UNDIM_FADE_OBJECT_INDEX = 5, /* besides 0, the other object index that gets the fade */
    UNDIM_SCREEN_FADE = 0x38,    /* fade id that brings the screen back */
    UNDIM_FADE_TIMER = 4,
    MAIN_FADE_SLOT_OFFSET = 0 /* first fade slot, the one the wait below checks */
};

/* Set the object's current state to DESTROY. */
static void destroy_battle_object(BattleObject *object_addr) {
    BattleObject *object = object_addr;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

u32 undim_battle_object(BattleObject *object) {
    /* First visit: pick the screen fade for this object's side. */
    if (object->PhaseInitialized == 0) {
        u32 alliance = object->Alliance;
        u32 index = call_battleObject_getIndex_800B892_object_undimScreen(alliance ^ 1);

        /* Only two indices get a fade; any other object is destroyed right away. */
        if (index != UNDIM_FADE_OBJECT_INDEX && index != 0) {
            destroy_battle_object(object);
            return (uintptr_t)object;
        }

        set_screen_fade(UNDIM_SCREEN_FADE, UNDIM_FADE_TIMER, MAIN_FADE_SLOT_OFFSET);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Wait while the fade is still running, then destroy the object. */
    if (call_IsScreenFadeActive() != 0) {
        return (uintptr_t)object;
    }

    destroy_battle_object(object);
    return (uintptr_t)object;
}

Next object_undimScreen(void) {
    R5 = undim_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_fadeScreenWaitDestroy ── */
/* End-of-battle screen fade: the fade id and its timer. */
#define FADE_END_OF_BATTLE_ID    0x74
#define FADE_END_OF_BATTLE_TIMER 0x80

/* Opponent object kinds that start the end-of-battle fade (the values come from the game's data). */
enum { FADE_TRIGGER_KIND_A = 0, FADE_TRIGGER_KIND_B = 5 };

u32 battleObject_getIndex(u32 object);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);

/* Wait for the end-of-battle screen fade, then move the object to its destroy state.
 * The fade is only started when the opposing side's index is one of the trigger kinds;
 * otherwise the object is destroyed right away. */
void fade_screen_wait_destroy(BattleObject *obj) {
    if (!obj->PhaseInitialized) {
        u32 opponent = obj->Alliance ^ 1;
        u32 opponentKind = battleObject_getIndex(opponent);

        if (opponentKind != FADE_TRIGGER_KIND_B && opponentKind != FADE_TRIGGER_KIND_A) {
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }

        /* The fade's pass-through values and result are not used here. */
        set_screen_fade(FADE_END_OF_BATTLE_ID, FADE_END_OF_BATTLE_TIMER, 0);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Destroy once the fade has finished. */
    if (!screen_fade_active_flag()) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battleObject_fadeScreenWaitDestroy(battle object) */
Next battleObject_fadeScreenWaitDestroy(void) {
    fade_screen_wait_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beginScreenFadeTransition_800BCF6 ── */
u32 battleObject_getIndex(u32 object);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);

enum {
    FADE_PHASE_STARTED = 4,     /* phase byte: the fade has been started */
    OBJECT_STATE_FADE_DONE = 8, /* state word once the fade has finished */

    SPECIAL_FADE_OPPONENT_INDEX = 5, /* opposing entry index that, like 0, gets the special fade */

    NORMAL_FADE_TYPE = 0x3C,
    NORMAL_FADE_STEP = 0x100,
    SPECIAL_FADE_TYPE = 0x84,
    SPECIAL_FADE_STEP = 0x10
};

/* Start the screen fade for this battle object once, then advance its
 * state when the fade has finished. */
static void begin_screen_fade_transition(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* The fade is chosen by the battle object index of the opposite side */
        u32 opponentIndex = battleObject_getIndex(obj->Alliance ^ 1);

        if (opponentIndex != SPECIAL_FADE_OPPONENT_INDEX && opponentIndex != 0) {
            set_screen_fade(NORMAL_FADE_TYPE, NORMAL_FADE_STEP, 0);
        } else {
            set_screen_fade(SPECIAL_FADE_TYPE, SPECIAL_FADE_STEP, 0);
        }

        obj->PhaseInitialized = FADE_PHASE_STARTED;
    }

    /* When the fade is no longer active, mark the transition complete */
    if (screen_fade_active_flag() == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = OBJECT_STATE_FADE_DONE;
    }
}

Next battle_beginScreenFadeTransition_800BCF6(void) {
    begin_screen_fade_transition(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_timefreezeEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline u32 call_object_freeMemory(BattleObject *obj) {
    release_battle_object_memory(obj);
    return (u32)(uintptr_t)obj;
}

void set_battle_effect_param2(u32 entryKey, u8 value);
/* generated wrapper: object_setBattleEffectParam2_800B884 calls its typed function set_battle_effect_param2 directly (C values, no guest registers) */
static inline void call_object_setBattleEffectParam2_800B884_object_timefreezeEnd(u32 entryKey, u32 value) {
    set_battle_effect_param2(entryKey, (u8)value);
}

u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892(u32 object) {
    return battleObject_getIndex(object);
}

u32 entry_tag_matches_id(u32 id);
/* generated wrapper: sub_800B8D8 calls its typed function entry_tag_matches_id directly (C values, no guest registers) */
static inline u32 call_sub_800B8D8(u32 id) {
    return entry_tag_matches_id(id);
}

u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_clear_opposing_freeze_entry_entry *call_byte_203CF00_getEntryPtr_800BF5C(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_clear_opposing_freeze_entry_entry, result + A_byte_203CF00);
}

void reset_obj_anim_state(u32 key);
/* generated wrapper: battle_resetObjAnimState_800B89C calls its typed function reset_obj_anim_state directly (C values, no guest registers) */
static inline void call_battle_resetObjAnimState_800B89C(u32 key) {
    reset_obj_anim_state(key);
}

u32 battle_clear_flags(u32 flags_to_clear);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear);
}

enum {
    FREEZE_STATE_ENDING = 5,      /* side's freeze entry state while its freeze is being ended */
    FREEZE_LINKED_STATE_END = 8,  /* written to the linked record's state word to end it */
    FREEZE_LINKED_PHASE_END = 4,  /* written to the linked record's byte at 0x0B to end it */
    TIME_FREEZE_BATTLE_FLAG = 0x4 /* battle state flag dropped when the freeze ends */
};

/* One side's entry in the byte_203CF00 table, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    Rec_clear_opposing_freeze_entry_linked *linked;
    u32 unk_0C;
} FreezeEntry;

/* Alliance byte of a battle object, and the opposing side (alliance ^ 1). */
static u32 alliance_of(BattleObject *obj) {
    return obj->Alliance;
}

static u32 opposing_side(BattleObject *obj) {
    return alliance_of(obj) ^ 1;
}

/* Clear the opposing side's freeze entry: end the record it links to, if any, and zero the entry's word at 0x0C. */
static void clear_opposing_freeze_entry(BattleObject *obj) {
    FreezeEntry *entry = (FreezeEntry *)call_byte_203CF00_getEntryPtr_800BF5C(opposing_side(obj));
    Rec_clear_opposing_freeze_entry_linked *linked = entry->linked;
    if (linked != NULL) {
        linked->unk_08 = FREEZE_LINKED_STATE_END;
        linked->unk_0B = FREEZE_LINKED_PHASE_END;
    }
    entry->unk_0C = 0;
}

/* Ends the time freeze for battle object obj. Returns obj, or the value
 * returned by object_freeMemory when the object is released. */
u32 end_time_freeze(BattleObject *obj) {
    if (obj->PhaseInitialized != 0) {
        return call_object_freeMemory(obj);
    }

    call_object_setBattleEffectParam2_800B884_object_timefreezeEnd(alliance_of(obj), FREEZE_STATE_ENDING);
    u32 opposing_state = call_battleObject_getIndex_800B892(opposing_side(obj));
    if (opposing_state != FREEZE_STATE_ENDING && opposing_state != 0) {
        return (uintptr_t)obj;
    }

    if (call_sub_800B8D8(alliance_of(obj)) != 0) {
        clear_opposing_freeze_entry(obj);
        call_battle_resetObjAnimState_800B89C(opposing_side(obj));
        call_battle_clearFlags(TIME_FREEZE_BATTLE_FLAG);
    }

    call_object_setBattleEffectParam2_800B884_object_timefreezeEnd(alliance_of(obj), 0);
    call_battle_resetObjAnimState_800B89C(alliance_of(obj));
    Rec_clear_opposing_freeze_entry_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C(alliance_of(obj));
    entry->unk_0C = 0;
    return call_object_freeMemory(obj);
}

/* object_timefreezeEnd(r5 = battle object) -> r5 */
Next object_timefreezeEnd(void) {
    R5 = end_time_freeze(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_800BDB2 ── */
/* battleObject_dispatchPhaseHandler_800BDB2: battle object phase dispatcher.
 *
 * Runs the handler for the object's current phase (the jump table at
 * off_800BDC4): attack setup, the 30-frame wait, or the alliance flip on
 * cross-network sync. The phase byte is a byte offset into that table.
 */

void battle_object_try_setup(BattleObject *object);
void battle_wait30Frames_step(Rec_battle_wait30Frames_step_obj *obj);
void flip_alliance_on_cross_net_sync(BattleObject *obj);

enum {
    PHASE_ATTACK_SETUP = 0,
    PHASE_WAIT_30_FRAMES = 4,
    PHASE_CROSS_NET_SYNC = 8,
};

/* The three caller values are only handed on to the cross-network sync handler. */
void dispatch_object_phase_battleObject_dispatchPhaseHandler_800BDB2(BattleObject *object, u32 caller_value_a,
                                                                     u32 caller_value_b, u32 caller_value_c) {
    switch (object->CurPhase) {
    case PHASE_ATTACK_SETUP:
        battle_object_try_setup(object);
        break;
    case PHASE_WAIT_30_FRAMES:
        battle_wait30Frames_step((Rec_battle_wait30Frames_step_obj *)object);
        break;
    case PHASE_CROSS_NET_SYNC:
        flip_alliance_on_cross_net_sync(object);
        break;
    default:
        break; /* past the table: not a phase of this object */
    }
}

Next battleObject_dispatchPhaseHandler_800BDB2(void) {
    dispatch_object_phase_battleObject_dispatchPhaseHandler_800BDB2(G(BattleObject, R5), R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_tryStartAttackSetup_800BDD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryFields read_table_entry(u32 index);
/* generated wrapper: getTable2036720EntryFields_802CE78 calls its typed function read_table_entry directly (C values, no guest registers) */
static inline u32 call_getTable2036720EntryFields_802CE78(u32 index) {
    return read_table_entry(index).hw_00;
}

void set_battle_effect_param2(u32 entryKey, u8 value);
/* generated wrapper: object_setBattleEffectParam2_800B884 calls its typed function set_battle_effect_param2 directly (C values, no guest registers) */
static inline void call_object_setBattleEffectParam2_800B884(u32 entryKey, u32 value) {
    set_battle_effect_param2(entryKey, (u8)value);
}

void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY);

/* Battle-object step: if the object's chip ID is in range and the opposing side's
 * table entry accepts it, run the attack setup and move the object to the setup
 * phase. Otherwise advance its action and reset its phase. */

enum {
    CHIP_ID_RANGE_BASE = 0xDD, /* chip IDs 0xDD..0xDD+0x3B are candidates */
    CHIP_ID_RANGE_MAX = 0x3B,
    TABLE_ACCEPT_VALUE = 0xBA,     /* table entry value meaning "accept" */
    ATTACK_SETUP_EFFECT_PARAM = 4, /* battle effect parameter set for the object's side */
    SETUP_PHASE = 4,               /* phase stored once setup has run */
    ACTION_ADVANCE = 4             /* CurAction step taken when setup is rejected */
};

void battle_object_try_setup(BattleObject *object) {
    /* Unsigned wrap-around: IDs below the base become huge and fail the range test. */
    u32 chip_index = object->ChipID - CHIP_ID_RANGE_BASE;

    bool accepted = chip_index <= CHIP_ID_RANGE_MAX &&
                    call_getTable2036720EntryFields_802CE78(object->Alliance ^ 1) == TABLE_ACCEPT_VALUE;

    if (!accepted) {
        object->CurAction += ACTION_ADVANCE;
        object->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    call_object_setBattleEffectParam2_800B884(object->Alliance, ATTACK_SETUP_EFFECT_PARAM);
    spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(object->PanelX, object->PanelY);
    object->CurPhaseAndPhaseInitialized = SETUP_PHASE;
}

/* battleObject_tryStartAttackSetup_800BDD0: r5 = battle object. Result is in the object itself. */
Next battleObject_tryStartAttackSetup_800BDD0(void) {
    u32 savedR4 = R4;
    battle_object_try_setup(G(BattleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_phaseWait30Frames ── */
/* battle_phaseWait30Frames (0800BE0C): 30-frame wait for the battle object in r5. First call (phase
 * not yet initialized): set the timer to 30 frames and mark the phase as initialized. Later calls:
 * count the timer down one frame. When it goes below zero, move the object to phase 8. */

#define WAIT_FRAMES_FIRST_CALL 0x1E
#define PHASE_AFTER_WAIT       8

void battle_wait30Frames_step(Rec_battle_wait30Frames_step_obj *obj) {
    if (obj->PhaseInitialized == 0) {
        /* First call: start the 30-frame wait and mark the phase as initialized. */
        obj->Timer = WAIT_FRAMES_FIRST_CALL;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Later calls: count the timer down one frame. */
    u32 timer = obj->Timer;
    s32 remaining = timer - 1;
    obj->Timer = remaining;

    if (remaining >= 0) {
        /* Still waiting: flags are those of timer - 1. */
        return;
    }

    /* Timer ran out: move the object to the next phase. */
    obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_WAIT;
}

Next battle_phaseWait30Frames(void) {
    battle_wait30Frames_step(G(Rec_battle_wait30Frames_step_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_flipAllianceOnCrossNetSync_800BE2C ── */
InvertResult battle_network_invert(u32 value);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
void reset_obj_anim_state(u32 key);
void write_byte_to_work_slots_0_and_1(u8 value);
void set_battle_effect_param2(u32 entryKey, u8 value);
TableEntryFields read_table_entry(u32 index);
u32 clear_impact_slot(u32 slotIndex, u32 unlinked);
u32 byte_203CF00_entry_offset(u32 index);

enum {
    /* the banner, by whose turn to hold the field it is */
    FLIP_BANNER_OTHER_SIDE = 0x4C,
    FLIP_BANNER_OWN_SIDE = 0x50,
    FLIP_BANNER_PARAM = 0xBA,
    FLIP_SOUND = 0x173,
    FLIP_EFFECT_PARAM = 4,
    FLIP_REQUEST_STATE = 8, /* what the object of a queued chip request goes on with */
    FLIP_ACTION_SIZE = 4    /* CurAction counts in bytes of the handler table */
};

/* First frame: the banner and its sound. */
static void start_alliance_flip(BattleObject *obj) {
    u32 banner = battle_network_invert(obj->Alliance ^ 1).result != 0 ? FLIP_BANNER_OWN_SIDE : FLIP_BANNER_OTHER_SIDE;
    KindEffectResult effect = dispatch_kind_effect(banner, 0, 0, FLIP_BANNER_PARAM, false);
    play_sound_effect(FLIP_SOUND, effect.effect_arg2);
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* The chip use record of a side. */
static Rec_run_chip_attack_state_entry *chip_use_record(u32 side) {
    return (Rec_run_chip_attack_state_entry *)((u8 *)byte_203CF00 + byte_203CF00_entry_offset(side));
}

/* Change the object's side once the banner is gone, with everything that is kept by side. */
static void complete_alliance_flip(BattleObject *obj) {
    reset_obj_anim_state(obj->Alliance);
    obj->Alliance ^= 1;
    write_byte_to_work_slots_0_and_1(obj->Alliance);
    set_battle_effect_param2(obj->Alliance, FLIP_EFFECT_PARAM);

    T4BattleObject *request = chip_use_record(obj->Alliance)->RequestObject;
    if (request != NULL) {
        request->CurStateActionPhaseAndPhaseInitialized = FLIP_REQUEST_STATE;
        request->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }
    chip_use_record(0)->unk_03 = obj->Alliance;
    chip_use_record(1)->unk_03 = obj->Alliance;

    BattleObject *other = (BattleObject *)(uintptr_t)read_table_entry(obj->Alliance).word_08;
    if (other != NULL) {
        obj->PanelXY = other->PanelXY;
        obj->RelatedObject1Ptr = other;
    }
    clear_impact_slot(obj->Alliance, 0);
    obj->CurAction += FLIP_ACTION_SIZE;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* The object goes over to the other side: show the banner, then change the side when the banner is gone. */
void flip_alliance_on_cross_net_sync(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        start_alliance_flip(obj);
    } else if (check_cross_net_battle_ready(false).status == 0) {
        complete_alliance_flip(obj);
    }
}

Next battleObject_flipAllianceOnCrossNetSync_800BE2C(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    flip_alliance_on_cross_net_sync(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_checkAllianceSlotReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_alliance_slot_ready_entry *call_byte_203CF00_getEntryPtr_800BF5C_battle_checkAllianceSlotReady(
    u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_alliance_slot_ready_entry, result + A_byte_203CF00);
}

/* Alliance slot states, by the part they play in the readiness check. */
enum {
    OWN_STATE_IDLE = 0,         /* own slot may be in this state... */
    OWN_STATE_ALT_IDLE = 3,     /* ...or in this one */
    OPPOSING_STATE_REQUIRED = 2 /* state the opposing slot must be in */
};

/* Returns 1 when the alliance's entry slot is free (or held by this object) and
 * idle (state 0 or 3), and the opposing alliance's slot has no flag set and is
 * in state 2. Otherwise returns 0. */
u32 alliance_slot_ready(BattleObject *battle_obj) {
    u32 alliance = battle_obj->Alliance;
    Rec_alliance_slot_ready_entry *entry =
        call_byte_203CF00_getEntryPtr_800BF5C_battle_checkAllianceSlotReady(alliance);

    /* Slot must be unowned or owned by this object. */
    u32 owner = entry->unk_0C;
    if (owner != 0 && owner != battle_obj) {
        return 0;
    }

    /* Slot must be idle. */
    u32 state = entry->unk_01;
    if (state != OWN_STATE_IDLE && state != OWN_STATE_ALT_IDLE) {
        return 0;
    }

    /* Check the opposing alliance's slot. */
    u32 opposing_alliance = alliance ^ 1;
    Rec_alliance_slot_ready_entry *opposing_entry =
        call_byte_203CF00_getEntryPtr_800BF5C_battle_checkAllianceSlotReady(opposing_alliance);
    if (opposing_entry->unk_02 != 0) {
        return 0;
    }
    if (opposing_entry->unk_01 != OPPOSING_STATE_REQUIRED) {
        return 0;
    }

    return 1;
}

/* battle_checkAllianceSlotReady(r5 = battle object) -> r0 (1 if ready, else 0) */
Next battle_checkAllianceSlotReady(void) {
    R0 = alliance_slot_ready(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueEffectRequest ── */
u32 byte_203CF00_entry_offset(u32 index);
void write_byte_to_work_slots_0_and_1(u8 value);

/* State that the object of a replaced request goes to. */
enum { REPLACED_REQUEST_STATE = 8, REPLACED_REQUEST_PHASE_INIT = 4 };

static Rec_run_chip_attack_state_entry *effect_request_entry(u32 index) {
    return (Rec_run_chip_attack_state_entry *)((u8 *)byte_203CF00 + byte_203CF00_entry_offset(index));
}

/* Queue one effect request in the entry for effect_id (an alliance). `payload` is the object of
 * the request and `aux` the one it belongs to. An object whose request is replaced is ended. */
QueueResult queue_effect_body(u32 effect_id, u32 kind, u32 payload, u32 aux) {
    write_byte_to_work_slots_0_and_1(effect_id);

    Rec_run_chip_attack_state_entry *entry = effect_request_entry(effect_id);
    BattleObject *replaced = (BattleObject *)entry->RequestObject;
    if (replaced != NULL) {
        replaced->CurState = REPLACED_REQUEST_STATE;
        replaced->CurAction = 0;
        replaced->CurPhase = 0;
        replaced->PhaseInitialized = REPLACED_REQUEST_PHASE_INIT;
    }

    entry->unk_02 = kind;
    entry->unk_08 = payload;
    entry->unk_0C = aux;
    entry->unk_01 = true;
    return (QueueResult){true, (uintptr_t)replaced};
}

/* The same, and both alliances' entries note the effect id first. */
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux) {
    effect_request_entry(0)->unk_03 = effect_id;
    effect_request_entry(1)->unk_03 = effect_id;
    return queue_effect_body(effect_id, kind, payload, aux);
}

/* battle_queueEffectRequest(r0 = effect id, r1 = kind, r2 = payload, r5 = aux) -> r1, r3 */
Next battle_queueEffectRequest(void) {
    QueueResult request = queue_effect_with_head(R0, R1, R2, R5);
    R1 = request.queued;
    R3 = request.displaced_object;
    SET_FLAGS_ADD(byte_203CF00_entry_offset(R0), A_byte_203CF00); /* the last address computed */
    RETURN_TO_CALLER();
}

/* loc_800BF30: the entry that leaves out the note, with the same registers. */
Next loc_800BF30(void) {
    QueueResult request = queue_effect_body(R0, R1, R2, R5);
    R1 = request.queued;
    R3 = request.displaced_object;
    RETURN_TO_CALLER();
}

/* ── byte_203CF00_getEntryPtr_800BF5C ── */
/* Each entry in the byte_203CF00 table is 0x50 bytes long. */
#define BYTE_203CF00_ENTRY_SIZE 0x50

/* Byte offset of entry `index` within the table. */
u32 byte_203CF00_entry_offset(u32 index) {
    return index * BYTE_203CF00_ENTRY_SIZE;
}

/* byte_203CF00_getEntryPtr_800BF5C(r0 = entry index) -> r0 = table base + entry offset.
 * Sets C and V from the final add (ADDS r0, r0, r1). r1 holds the table base on return. */
Next byte_203CF00_getEntryPtr_800BF5C(void) {
    u32 offset = byte_203CF00_entry_offset(R0);
    R1 = A_byte_203CF00;
    R0 = offset + R1;
    SET_FLAGS_ADD(offset, R1);
    RETURN_TO_CALLER();
}

/* ── zeroFill_800BF66 ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Clears the 0xA0-byte work buffer at byte_203CF00 by word-filling it with zeros. */
#define BLOCK_203CF00_SIZE 0xA0

void clear_block_203CF00(void) {
    zero_fill_by_word(A_byte_203CF00, BLOCK_203CF00_SIZE);
}

/* zeroFill_800BF66: no inputs beyond lr. */
Next zeroFill_800BF66(void) {
    clear_block_203CF00();
    RETURN_TO_CALLER();
}
