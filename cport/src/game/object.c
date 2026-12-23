/*
 * object.c: readable functions of bn6f object.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── object_setBattleEffectParam2_800B884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_set_battle_effect_param2_entry *call_byte_203CF00_getEntryPtr_800BF5C_object_setBattleEffectParam2_800B884(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_set_battle_effect_param2_entry, result + A_byte_203CF00);
}

/* Stores the low byte of `value` at byte offset 1 of the entry that
 * byte_203CF00_getEntryPtr_800BF5C finds for `entryKey`. */
void set_battle_effect_param2(u32 entryKey, u8 value) {
    Rec_set_battle_effect_param2_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_object_setBattleEffectParam2_800B884(entryKey);
    ST8((u32)(uintptr_t)entry + 1, value);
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
static inline Rec_battleObject_getIndex_entry *call_byte_203CF00_getEntryPtr_800BF5C_battleObject_getIndex_800B892(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_battleObject_getIndex_entry, result + A_byte_203CF00);
}

/* Returns the byte at offset 1 of the entry pointer that byte_203CF00_getEntryPtr_800BF5C
 * yields for the given object. */
u32 battleObject_getIndex(u32 object) {
    Rec_battleObject_getIndex_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battleObject_getIndex_800B892(object);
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
static inline Rec_reset_obj_anim_state_entry *call_byte_203CF00_getEntryPtr_800BF5C_battle_resetObjAnimState_800B89C(u32 index) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_run_chip_attack_state_entry *r0; } call_byte_203CF00_getEntryPtr_800BF5C_result_writeByteToWorkSlots0And1_800B8AC;
/* register form: generated wrapper: byte_203CF00_getEntryPtr_800BF5C has no typed C interface yet */
static inline call_byte_203CF00_getEntryPtr_800BF5C_result_writeByteToWorkSlots0And1_800B8AC call_byte_203CF00_getEntryPtr_800BF5C_writeByteToWorkSlots0And1_800B8AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(byte_203CF00_getEntryPtr_800BF5C);
    return (call_byte_203CF00_getEntryPtr_800BF5C_result_writeByteToWorkSlots0And1_800B8AC){ G(Rec_run_chip_attack_state_entry, R0) };
}

/* Store the low byte of value at the entry pointers for slots 0 and 1.
 * The original keeps the value in r4 across both calls, so it is a parameter here. */
void write_byte_to_work_slots_0_and_1(u8 value) {
    Rec_run_chip_attack_state_entry *slot0_ptr = call_byte_203CF00_getEntryPtr_800BF5C_writeByteToWorkSlots0And1_800B8AC(0).r0;
    slot0_ptr->unk_00 = value;

    Rec_run_chip_attack_state_entry *slot1_ptr = call_byte_203CF00_getEntryPtr_800BF5C_writeByteToWorkSlots0And1_800B8AC(1).r0;
    slot1_ptr->unk_00 = value;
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
    if (*entry == value)
        return 1;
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

/* ── sub_800B8EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct { u32 x; u32 y; } call_object_getCoordinatesForPanels_result_sub_800B8EE;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_800B8EE call_object_getCoordinatesForPanels_sub_800B8EE(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_800B8EE){ result.x, result.y };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_800B8EE;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_800B8EE call_spawn_t1_0x0_EffectObject_sub_800B8EE(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_800B8EE){ R1, R2, R3, R4, R5, R6, R7 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_800B8EE(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Maps the panel index to a panel code, looks up its screen coordinates,
 * spawns the panel-hit effect object there, then plays the hit sound.
 * The original pushes r4 on entry and pops it on return; the wrappers
 * clobber r4 (used as the spawn's y argument), so the adapter restores it. */
static void play_panel_hit_effect(u32 panel_index) {
    u32 panel_code = ((panel_index ^ 1u) * 3u) + 2u;
    call_object_getCoordinatesForPanels_result_sub_800B8EE coords =
        call_object_getCoordinatesForPanels_sub_800B8EE(panel_code, 4u);

    /* Effect position: x = 0x78 << 16 (fixed-point), y = 0x1E */
    call_spawn_t1_0x0_EffectObject_result_sub_800B8EE effect =
        call_spawn_t1_0x0_EffectObject_sub_800B8EE(coords.x, coords.y, 0x780000u, 0x1Eu);

    /* The sound call takes the effect spawn's r2 as its second argument */
    call_PlaySoundEffect_sub_800B8EE(0xA5u, effect.r2);
}

/* Entry point: r0 = panel index, returns nothing; r4 is restored to its entry value */
Next sub_800B8EE(void) {
    u32 entry_r4 = R4;
    play_panel_hit_effect(R0);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── object_timefreezeBegin ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InvertResult battle_network_invert(u32 value, Toolkit *toolkit);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_object_timefreezeBegin(u32 value) {
    return battle_network_invert(value, &eToolkit).result;
}

typedef struct { u32 status, index, count, cursor, scratch_a, scratch_b, scratch_c, scratch_d, scratch_e, scratch_f, scratch_g; } call_dispatch_801DACC_result_object_timefreezeBegin;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_object_timefreezeBegin call_dispatch_801DACC_object_timefreezeBegin(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_object_timefreezeBegin){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 entry_tag_matches_id(u32 id);
/* generated wrapper: sub_800B8D8 calls its typed function entry_tag_matches_id directly (C values, no guest registers) */
static inline u32 call_sub_800B8D8_object_timefreezeBegin(u32 id) {
    return entry_tag_matches_id(id);
}

BattleFlagsResult set_battle_flags(Toolkit *toolkit, u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline void call_battle_setFlags(u32 flagBits) {
    set_battle_flags(&eToolkit, flagBits);
}

/* Battle flag bit raised for a time freeze (ORed into the battle flags halfword). */
enum { BATTLE_FLAG_TIMEFREEZE = 4 };

/* Dispatch request bit queued when a time freeze begins and the network is not inverted. */
enum { DISPATCH_REQUEST_TIMEFREEZE = 0x40 };

/* Begin a time freeze on the object: if the alliance's network is not inverted,
 * queue the time-freeze dispatch first. If the alliance check passes, set the
 * time-freeze battle flag. Then clear the alliance's freeze counter and move the
 * object to the freeze-update state. */
static void object_timefreeze_begin(BattleObject *obj) {
    if (call_battle_networkInvert_object_timefreezeBegin(obj->Alliance) == 0)
        call_dispatch_801DACC_object_timefreezeBegin(DISPATCH_REQUEST_TIMEFREEZE);

    if (call_sub_800B8D8_object_timefreezeBegin(obj->Alliance) != 0)
        call_battle_setFlags(BATTLE_FLAG_TIMEFREEZE);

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
    SCREEN_DIM_FADE_ID = 0x3C,      /* fade slot id for the dim-to-dark fade */
    SCREEN_DIM_FADE_MODE = 4,       /* SetScreenFade mode argument for the dim fade */
    CUR_ACTION_STEP_AFTER_DIM = 4,  /* action step: move to the state after the dim */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fade_result_a, fade_result_b; } call_SetScreenFade_result_object_dimScreen;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_object_dimScreen call_SetScreenFade_object_dimScreen(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_object_dimScreen){ R2, R5 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive_object_dimScreen(void) {
    return screen_fade_active_flag();
}

/* object_dimScreen: advance an object's screen-dim phase.
 * On first entry, start the fade and reset the timer. Each call bumps the timer.
 * When the fade finishes, advance the action by one step and clear the phase counter. */
static void update_dim_screen(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        call_SetScreenFade_object_dimScreen(SCREEN_DIM_FADE_ID, SCREEN_DIM_FADE_MODE);
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    obj->Timer++;

    if (call_IsScreenFadeActive_object_dimScreen() == 0) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; SubMenu *r5; } call_SetScreenFade_result_battle_waitScreenFadeEnd;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_waitScreenFadeEnd call_SetScreenFade_battle_waitScreenFadeEnd(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_waitScreenFadeEnd){ R2, G(SubMenu, R5) };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive_battle_waitScreenFadeEnd(void) {
    return screen_fade_active_flag();
}

/* Battle step: start a screen fade on the first frame, then wait for it to finish
 * and advance the object's current action. */
static void wait_screen_fade_end(u32 obj) {
    if (G(BattleObject, obj)->PhaseInitialized == 0) {
        /* The rest of the step uses r5 as SetScreenFade leaves it. */
        obj = (u32)(uintptr_t)call_SetScreenFade_battle_waitScreenFadeEnd(0x78, 0x80).r5;
        G(BattleObject, obj)->Timer = 0;
        G(BattleObject, obj)->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    G(BattleObject, obj)->Timer = G(BattleObject, obj)->Timer + 1;

    /* IsScreenFadeActive returns zero in r0 once the fade is over. */
    if (call_IsScreenFadeActive_battle_waitScreenFadeEnd() == 0) {
        G(BattleObject, obj)->CurAction = G(BattleObject, obj)->CurAction + 4;
        /* Reset both the phase and its initialized flag for the next action. */
        G(BattleObject, obj)->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_waitScreenFadeEnd(r5 = battle object) */
Next battle_waitScreenFadeEnd(void) {
    wait_screen_fade_end(R5);
    RETURN_TO_CALLER();
}

/* ── object_drawChipName ── */
#define CHIP_FLAG_MASK    0x10000u
#define CHIP_SOUND_EFFECT 0x173u

/* register form: calls object_setBattleEffectParam2_800B884 outside this file, which has no typed C interface yet */
static void alliance_set_state(u32 alliance, u32 state) {
    R0 = alliance;
    R1 = state;
    GUEST_CALL(object_setBattleEffectParam2_800B884);
}

/* register form: calls battleObject_getIndex_800B892 outside this file, which has no typed C interface yet */
static u32 alliance_phase_query(u32 value) {
    R0 = value;
    GUEST_CALL(battleObject_getIndex_800B892);
    return R0;
}

/* register form: calls flags_clearBits_eStruct2035280_801BED6 outside this file,
 * which has no typed C interface yet */
static void chip_flags_clear(u32 mask) {
    R0 = mask;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
}

/* register form: calls dispatch_801DACC outside this file, which has no typed C interface yet */
static void event_dispatch(u32 flags) {
    R0 = flags;
    GUEST_CALL(dispatch_801DACC);
}

/* register form: calls getChip8021DA8 outside this file, which has no typed C interface yet */
static u32 chip_data_ptr(u32 chip_idx) {
    R0 = chip_idx;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* register form: calls battle_networkInvert outside this file, which has no typed C interface yet */
static u32 network_invert(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(battle_networkInvert);
    return R0;
}

/* register form: calls battle_dispatchKindEffect_801E792 outside this file, which has no typed C interface yet */
static void chip_display_write(u32 display_type, u32 damage, u32 extra, u32 chip_idx) {
    R0 = display_type;
    R1 = damage;
    R2 = extra;
    R3 = chip_idx;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_chip_sound(u32 sfx) {
    R0 = sfx;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls comm_checkCrossNetBattleReady_801E754 outside this file,
 * which has no typed C interface yet */
static u32 cross_net_ready(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return R0;
}

/* register form: calls entryTable_isSlotIdMatch_800B8C2 outside this file, which has no typed C interface yet */
static u32 alliance_ready_check(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(entryTable_isSlotIdMatch_800B8C2);
    return R0;
}

/* register form: calls byte_203CF00_getEntryPtr_800BF5C outside this file,
 * which has no typed C interface yet */
static Rec_run_chip_attack_state_entry *alliance_entry_ptr(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(byte_203CF00_getEntryPtr_800BF5C);
    return G(Rec_run_chip_attack_state_entry, R0);
}

/* First visit: set alliance to state 2, then if the opposing alliance is in state 0 or 3,
 * clear the chip-display flag, dispatch the event, look up chip damage, and write the
 * chip-name banner. Finally mark PhaseInitialized so this runs only once per battle object. */
static void draw_chip_name(BattleObject *obj) {
    alliance_set_state(obj->Alliance, 2);

    u32 opp_state = alliance_phase_query(obj->Alliance ^ 1);
    if (opp_state != 3 && opp_state != 0)
        return;

    chip_flags_clear(CHIP_FLAG_MASK);
    event_dispatch(CHIP_FLAG_MASK);

    u32 chip_idx = obj->ChipID;
    u32 data = chip_data_ptr(chip_idx);

    u32 damage = 0;
    u32 extra = 0;
    /* ChipData+9 bit 1 set means this chip has damage to display */
    if ((LD8(data + 9) >> 1) & 1) {
        damage = obj->Damage;
        extra  = obj->Z16Save;
    }

    /* Network battle uses a different banner ID than normal */
    u32 is_network = network_invert(obj->Alliance);
    chip_display_write(is_network ? 0x50 : 0x4C, damage, extra, chip_idx);

    play_chip_sound(CHIP_SOUND_EFFECT);
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
}

/* Already initialized: if cross-net not ready, check alliance readiness and
 * advance CurAction by 4 or 8 depending on whether the opposing slot is idle. */
static void advance_chip_name_phase(BattleObject *obj) {
    if (cross_net_ready() != 0)
        return;

    /* If the alliance itself is not ready (entryTable_isSlotIdMatch_800B8C2 == 0), peek at the opposing
     * alliance's phase: only when it is 0 or 5 do we fall through to the BA56 path;
     * otherwise set our own state to 3 and return without touching CurAction. */
    if (alliance_ready_check(obj->Alliance) == 0) {
        u32 opp = alliance_phase_query(obj->Alliance ^ 1);
        if (opp != 0 && opp != 5) {
            alliance_set_state(obj->Alliance, 3);
            return;
        }
    }

    /* BA56: set alliance to state 4 and advance CurAction */
    alliance_set_state(obj->Alliance, 4);

    Rec_run_chip_attack_state_entry *entry = alliance_entry_ptr(obj->Alliance);
    u32 step = 4;
    if (entry->unk_02 == 0 && LD16(entry->unk_0C + 0x24) == 0)
        step = 8;

    obj->CurAction = (u32)obj->CurAction + step;
    obj->CurPhaseAndPhaseInitialized = 0;
}

static void chip_name_dispatch(BattleObject *obj) {
    if (obj->PhaseInitialized == 0)
        draw_chip_name(obj);
    else
        advance_chip_name_phase(obj);
}

/* register form: the function has no meaningful return value; all register outputs
 * come from the GUEST_CALLs inside the helpers above. */
Next object_drawChipName(void) {
    chip_name_dispatch(G(BattleObject, R5));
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
static inline void call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(u32 entryKey, u32 value) {
    set_battle_effect_param2(entryKey, (u8)value);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_snake_arm_start_chip *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_snake_arm_start_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

InvertResult battle_network_invert(u32 value, Toolkit *toolkit);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battleObject_stepSnakeArm_800BA8A(u32 value) {
    return battle_network_invert(value, &eToolkit).result;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result call_battle_dispatchKindEffect_801E792(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_stepSnakeArm_800BA8A(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r0, r1, r2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result call_comm_checkCrossNetBattleReady_801E754(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 entry_byte_matches(u32 value);
/* generated wrapper: entryTable_isSlotIdMatch_800B8C2 calls its typed function entry_byte_matches directly (C values, no guest registers) */
static inline u32 call_sub_800B8C2(u32 value) {
    return entry_byte_matches(value);
}

u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_snake_arm_resolve_entry *call_byte_203CF00_getEntryPtr_800BF5C_battleObject_stepSnakeArm_800BA8A(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_snake_arm_resolve_entry, result + A_byte_203CF00);
}

enum {
    SNAKE_ARM_PHASE_WAITING = 4,          /* PhaseInitialized value once the effect has started */
    SNAKE_ARM_START_FLAGS = 0x10000,
    SNAKE_ARM_SOUND = 0x74 + 0xFF,
    SNAKE_ARM_KIND_LOCAL = 0x4C,          /* effect kind when the alliance is not network-inverted */
    SNAKE_ARM_KIND_INVERTED = 0x50,
    SNAKE_ARM_CHIP_RANGE_FIRST = 0xDD,
    SNAKE_ARM_CHIP_RANGE_LAST_OFFSET = 0x3B,
    SNAKE_ARM_COUNTER_ENTRY_VALUE = 0xBA
};

TableEntryFields read_table_entry(u32 index);
/* generated wrapper: getTable2036720EntryFields_802CE78 calls its typed function read_table_entry directly (C values, no guest registers) */
static inline u32 call_get_table_entry_first_field(u32 alliance) {
    return read_table_entry(alliance).hw_00;
}

/* Move the object to another action (relative to the current one) and restart its phases. */
static void snake_arm_change_action(BattleObject *obj, s32 delta) {
    obj->CurAction = (u32)obj->CurAction + delta;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* First phase: wait until both sides allow it, then show the chip's effect and play its sound. */
static void snake_arm_start(BattleObject *obj) {
    if (call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(obj->Alliance) != 4) {
        call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(obj->Alliance, 2);

        u32 opponentIndex =
            call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(obj->Alliance ^ 1);
        if (opponentIndex != 3 && opponentIndex != 0)
            return;
    }

    call_flags_clearBits_eStruct2035280_801BED6(SNAKE_ARM_START_FLAGS);
    call_dispatch_801DACC_result ui = call_dispatch_801DACC(SNAKE_ARM_START_FLAGS);

    /* Damage and its saved extra value are only shown for chips with this flag bit. */
    Rec_snake_arm_start_chip *chip = call_getChip8021DA8(obj->ChipID);
    u32 damage = 0;
    u32 extra = 0;
    if (chip->unk_09 & 2) {
        damage = obj->Damage;
        extra = obj->Z16Save;
    }

    u32 chipId = obj->ChipID;
    u32 inverted = call_battle_networkInvert_battleObject_stepSnakeArm_800BA8A(obj->Alliance);
    u32 kind = inverted ? SNAKE_ARM_KIND_INVERTED : SNAKE_ARM_KIND_LOCAL;
    call_battle_dispatchKindEffect_801E792_result effect =
        call_battle_dispatchKindEffect_801E792(kind, damage, extra, chipId,
                                               ui.r4, ui.r5, ui.r6, ui.r7);

    call_PlaySoundEffect_battleObject_stepSnakeArm_800BA8A(SNAKE_ARM_SOUND, effect.r2);
    obj->PhaseInitialized = SNAKE_ARM_PHASE_WAITING;
}

/* Later phase: once the link is ready and the opponent is in a suitable state,
 * choose which action the snake arm continues with. */
static void snake_arm_resolve(BattleObject *obj) {
    /* The original calls the same readiness check on both sides of this inversion test. */
    call_battle_networkInvert_battleObject_stepSnakeArm_800BA8A(obj->Alliance);
    if (call_comm_checkCrossNetBattleReady_801E754().r0 != 0)
        return;

    if (call_sub_800B8C2(obj->Alliance) == 0) {
        u32 opponentIndex =
            call_battleObject_getIndex_800B892_battleObject_stepSnakeArm_800BA8A(obj->Alliance ^ 1);
        if (opponentIndex != 0 && opponentIndex != 5) {
            call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(obj->Alliance, 3);
            return;
        }
    }

    call_object_setBattleEffectParam2_800B884_battleObject_stepSnakeArm_800BA8A(obj->Alliance, 4);

    Rec_snake_arm_resolve_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battleObject_stepSnakeArm_800BA8A(obj->Alliance);
    if (LD16(entry->unk_0C + 0x24) == 0) {
        eFreezeCounterByAlliance[(u32)obj->Alliance] = 1;
        snake_arm_change_action(obj, 8);
        return;
    }

    u32 chipOffset = (u32)obj->ChipID - SNAKE_ARM_CHIP_RANGE_FIRST;
    if (chipOffset <= SNAKE_ARM_CHIP_RANGE_LAST_OFFSET &&
        call_get_table_entry_first_field(obj->Alliance ^ 1) ==
            SNAKE_ARM_COUNTER_ENTRY_VALUE) {
        snake_arm_change_action(obj, -4);
    } else {
        snake_arm_change_action(obj, 4);
    }
}

static void snake_arm_step(BattleObject *obj) {
    if (obj->PhaseInitialized == 0)
        snake_arm_start(obj);
    else
        snake_arm_resolve(obj);
}

/* battleObject_stepSnakeArm_800BA8A(r5 = battle object) */
Next battleObject_stepSnakeArm_800BA8A(void) {
    snake_arm_step(G(BattleObject, R5));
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

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result_battle_chipUseStep;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_chipUseStep call_dispatch_801DACC_battle_chipUseStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_chipUseStep){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_use_start_chipData *call_getChip8021DA8_battle_chipUseStep(u32 which_chip) {
    return G(Rec_chip_use_start_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

InvertResult battle_network_invert(u32 value, Toolkit *toolkit);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battle_chipUseStep(u32 value) {
    return battle_network_invert(value, &eToolkit).result;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_chipUseStep;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_chipUseStep call_battle_dispatchKindEffect_801E792_battle_chipUseStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_chipUseStep){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_chipUseStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r0, r1, r2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result_battle_chipUseStep;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_chipUseStep call_comm_checkCrossNetBattleReady_801E754_battle_chipUseStep(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_chipUseStep){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 entry_byte_matches(u32 value);
/* generated wrapper: entryTable_isSlotIdMatch_800B8C2 calls its typed function entry_byte_matches directly (C values, no guest registers) */
static inline u32 call_sub_800B8C2_battle_chipUseStep(u32 value) {
    return entry_byte_matches(value);
}

u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_chip_use_finish_entry *call_byte_203CF00_getEntryPtr_800BF5C_battle_chipUseStep(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_chip_use_finish_entry, result + A_byte_203CF00);
}

/* Chip data byte 9: bit 1 means the effect receives the object's damage and saved Z value. */
#define CHIP_DATA_FLAGS          9
#define CHIP_DATA_FLAG_HAS_DAMAGE 0x02

#define CHIP_USE_EFFECT_FLAGS    0x10000
#define CHIP_USE_EFFECT_KIND     0x4C
#define CHIP_USE_HIDDEN_KIND     0x50   /* used when battle_networkInvert returns nonzero */
#define CHIP_USE_PLACEHOLDER_ID  0x171
#define CHIP_USE_SOUND           (0x74 + 0xFF)

/* First phase: once the opposing side is in state 0 or 3, show the chip being used
 * (effect and sound) and move on to the waiting phase. */
static void chip_use_start(BattleObject *obj) {
    call_object_setBattleEffectParam2_800B884_battle_chipUseStep(obj->Alliance, 2);

    u32 opponentState = call_battleObject_getIndex_800B892_battle_chipUseStep(obj->Alliance ^ 1);
    if (opponentState != 3 && opponentState != 0)
        return;

    call_flags_clearBits_eStruct2035280_801BED6_battle_chipUseStep(CHIP_USE_EFFECT_FLAGS);
    /* r4, r6 and r7 as this call leaves them are handed on to the effect below */
    call_dispatch_801DACC_result_battle_chipUseStep regs = call_dispatch_801DACC_battle_chipUseStep(CHIP_USE_EFFECT_FLAGS);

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

    call_battle_dispatchKindEffect_801E792_result_battle_chipUseStep effect = call_battle_dispatchKindEffect_801E792_battle_chipUseStep(
        effectKind, damage, savedZ, shownChipId, regs.r4, obj, regs.r6, regs.r7);
    call_PlaySoundEffect_battle_chipUseStep(CHIP_USE_SOUND, effect.r2);

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
}

/* Later phase: wait until the battle and the opposing side are ready, then advance the action.
 * The action moves on by 4 or 8 depending on a halfword in this side's entry. */
static void chip_use_finish(BattleObject *obj) {
    if (call_comm_checkCrossNetBattleReady_801E754_battle_chipUseStep().r0 != 0)
        return;

    if (call_sub_800B8C2_battle_chipUseStep(obj->Alliance) == 0) {
        u32 opponentState = call_battleObject_getIndex_800B892_battle_chipUseStep(obj->Alliance ^ 1);
        if (opponentState != 0 && opponentState != 5) {
            call_object_setBattleEffectParam2_800B884_battle_chipUseStep(obj->Alliance, 3);
            return;
        }
    }

    call_object_setBattleEffectParam2_800B884_battle_chipUseStep(obj->Alliance, 4);

    Rec_chip_use_finish_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battle_chipUseStep(obj->Alliance);
    Rec_chip_use_finish_entryData *entryData = G(Rec_chip_use_finish_entryData, entry->unk_0C);
    u32 actionStep = (entryData->unk_24 != 0) ? 4 : 8;

    obj->CurAction = obj->CurAction + actionStep;
    obj->CurPhaseAndPhaseInitialized = 0;
}

static void battle_chip_use_step(BattleObject *obj) {
    if (obj->PhaseInitialized == 0)
        chip_use_start(obj);
    else
        chip_use_finish(obj);
}

/* battle_chipUseStep(r5 = battle object) */
Next battle_chipUseStep(void) {
    battle_chip_use_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_undimScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892_object_undimScreen(u32 object) {
    return battleObject_getIndex(object);
}

typedef struct { u32 r2, r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R2, R5 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive(void) {
    return screen_fade_active_flag();
}

/* object_undimScreen (0800BC88): fade the battle object's screen back in, then
 * destroy the object once the fade has finished. Returns the object unchanged. */

/* Set the object's current state to DESTROY. */
static void destroy_battle_object(BattleObject *object_addr) {
    BattleObject *object = object_addr;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

static u32 undim_battle_object(BattleObject *object) {
    /* First visit: pick the screen fade for this object's side. */
    if (object->PhaseInitialized == 0) {
        u32 alliance = object->Alliance;
        u32 index = call_battleObject_getIndex_800B892_object_undimScreen(alliance ^ 1);

        /* Only indices 0 and 5 get a fade; any other object is destroyed right away. */
        if (index != 5 && index != 0) {
            destroy_battle_object(object);
            return (uintptr_t)object;
        }

        call_SetScreenFade(0x38, 4);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    /* Wait while the fade is still running, then destroy the object. */
    if (call_IsScreenFadeActive() != 0)
        return (uintptr_t)object;

    destroy_battle_object(object);
    return (uintptr_t)object;
}

Next object_undimScreen(void) {
    R5 = undim_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_fadeScreenWaitDestroy ── */
/* Fade id and second argument for the end-of-battle screen fade (names from the
 * game's SetScreenFade usage; the second argument's meaning is not yet known). */
#define FADE_END_OF_BATTLE_ID   0x74
#define FADE_END_OF_BATTLE_ARG  0x80

/* Opponent object kinds that start the end-of-battle fade (the values come from the game's data). */
enum {
    FADE_TRIGGER_KIND_A = 0,
    FADE_TRIGGER_KIND_B = 5
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892_battleObject_fadeScreenWaitDestroy(u32 object) {
    return battleObject_getIndex(object);
}

typedef struct { u32 fadeIdOut, fadeParamsOut; } call_SetScreenFade_result_battleObject_fadeScreenWaitDestroy;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battleObject_fadeScreenWaitDestroy call_SetScreenFade_battleObject_fadeScreenWaitDestroy(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battleObject_fadeScreenWaitDestroy){ R2, R5 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive_battleObject_fadeScreenWaitDestroy(void) {
    return screen_fade_active_flag();
}

/* Wait for the end-of-battle screen fade, then move the object to its destroy state.
 * The fade is only started when the opposing side's index is one of the trigger kinds;
 * otherwise the object is destroyed right away. */
static void fade_screen_wait_destroy(BattleObject *obj) {
    if (!obj->PhaseInitialized) {
        u32 opponent = obj->Alliance ^ 1;
        u32 opponentKind = call_battleObject_getIndex_800B892_battleObject_fadeScreenWaitDestroy(opponent);

        if (opponentKind != FADE_TRIGGER_KIND_B && opponentKind != FADE_TRIGGER_KIND_A) {
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }

        call_SetScreenFade_battleObject_fadeScreenWaitDestroy(FADE_END_OF_BATTLE_ID, FADE_END_OF_BATTLE_ARG);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    /* Destroy once the fade has finished. */
    if (!call_IsScreenFadeActive_battleObject_fadeScreenWaitDestroy())
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_fadeScreenWaitDestroy(battle object) */
Next battleObject_fadeScreenWaitDestroy(void) {
    fade_screen_wait_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beginScreenFadeTransition_800BCF6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getIndex(u32 object);
/* generated wrapper: battleObject_getIndex_800B892 calls its typed function battleObject_getIndex directly (C values, no guest registers) */
static inline u32 call_battleObject_getIndex_800B892_battle_beginScreenFadeTransition_800BCF6(u32 object) {
    return battleObject_getIndex(object);
}

typedef struct { u32 r2; SubMenu *r5; } call_SetScreenFade_result_battle_beginScreenFadeTransition_800BCF6;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_beginScreenFadeTransition_800BCF6 call_SetScreenFade_battle_beginScreenFadeTransition_800BCF6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_beginScreenFadeTransition_800BCF6){ R2, G(SubMenu, R5) };
}

typedef struct { u32 r0; } call_IsScreenFadeActive_result_battle_beginScreenFadeTransition_800BCF6;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_beginScreenFadeTransition_800BCF6 call_IsScreenFadeActive_battle_beginScreenFadeTransition_800BCF6(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_beginScreenFadeTransition_800BCF6){ R0 };
}

/* Battle object fade states: byte at +0xB, dword at +0x8 */
#define FADE_STATE_OFFSET      0x0B
#define FADE_SIDE_OFFSET       0x16
#define FADE_STATE_STARTED     4
#define FADE_STATE_COMPLETE    8
#define FADE_NEXT_STATE_OFFSET 0x08

/* Fade parameters passed to SetScreenFade (duration, style) */
#define FADE_NORMAL_DURATION   0x3C
#define FADE_NORMAL_STYLE      0x100
#define FADE_SPECIAL_DURATION  0x84
#define FADE_SPECIAL_STYLE     0x10

/* Start the screen fade for this battle object once, then advance its
 * state when the fade has finished. */
static void begin_screen_fade_transition(u32 obj) {
    if (LD8(obj + FADE_STATE_OFFSET) == 0) {
        /* Index of the battle object on the opposite side */
        u32 side = LD8(obj + FADE_SIDE_OFFSET) ^ 1;
        u32 index = call_battleObject_getIndex_800B892_battle_beginScreenFadeTransition_800BCF6(side);

        /* SetScreenFade returns r5; the original stores through that value,
         * so use it for the following store. */
        if (index != 5 && index != 0)
            obj = (u32)(uintptr_t)call_SetScreenFade_battle_beginScreenFadeTransition_800BCF6(FADE_NORMAL_DURATION, FADE_NORMAL_STYLE).r5;
        else
            obj = (u32)(uintptr_t)call_SetScreenFade_battle_beginScreenFadeTransition_800BCF6(FADE_SPECIAL_DURATION, FADE_SPECIAL_STYLE).r5;

        ST8(obj + FADE_STATE_OFFSET, FADE_STATE_STARTED);
    }

    /* When the fade is no longer active, mark the transition complete */
    if (call_IsScreenFadeActive_battle_beginScreenFadeTransition_800BCF6().r0 == 0)
        ST32(obj + FADE_NEXT_STATE_OFFSET, FADE_STATE_COMPLETE);
}

Next battle_beginScreenFadeTransition_800BCF6(void) {
    begin_screen_fade_transition(R5);
    RETURN_TO_CALLER();
}

/* ── object_timefreezeEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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

u32 battle_clear_flags(u32 flags_to_clear, Toolkit *toolkit);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear, &eToolkit);
}

/* Alliance byte of a battle object, and the opposing side (alliance ^ 1). */
static u32 alliance_of(BattleObject *obj) {
    return obj->Alliance;
}

static u32 opposing_side(BattleObject *obj) {
    return alliance_of(obj) ^ 1;
}

/* Clear the opposing side's freeze entry: relink its timer and zero its link field. */
static void clear_opposing_freeze_entry(BattleObject *obj) {
    Rec_clear_opposing_freeze_entry_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C(opposing_side(obj));
    Rec_clear_opposing_freeze_entry_linked *linked = G(Rec_clear_opposing_freeze_entry_linked, entry->unk_08);
    if (linked != 0) {
        linked->unk_08 = 8;
        linked->unk_0B = 4;
    }
    entry->unk_0C = 0;
}

/* Ends the time freeze for battle object obj. Returns obj (the original's r5),
 * or the value returned by object_freeMemory when that path is taken. */
u32 end_time_freeze(BattleObject *obj) {
    if (obj->PhaseInitialized != 0)
        return call_object_freeMemory((uintptr_t)obj).r5;

    call_object_setBattleEffectParam2_800B884_object_timefreezeEnd(alliance_of(obj), 5);
    u32 index = call_battleObject_getIndex_800B892(opposing_side(obj));
    if (index != 5 && index != 0)
        return (uintptr_t)obj;

    if (call_sub_800B8D8(alliance_of(obj)) != 0) {
        clear_opposing_freeze_entry(obj);
        call_battle_resetObjAnimState_800B89C(opposing_side(obj));
        call_battle_clearFlags(4);
    }

    call_object_setBattleEffectParam2_800B884_object_timefreezeEnd(alliance_of(obj), 0);
    call_battle_resetObjAnimState_800B89C(alliance_of(obj));
    Rec_clear_opposing_freeze_entry_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C(alliance_of(obj));
    entry->unk_0C = 0;
    return call_object_freeMemory((uintptr_t)obj).r5;
}

/* object_timefreezeEnd(r5 = battle object) -> r5 */
Next object_timefreezeEnd(void) {
    R5 = end_time_freeze(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_800BDB2 ── */
/* battleObject_dispatchPhaseHandler_800BDB2 — battle object phase dispatcher.
 *
 * Reads the object's current phase byte and jumps through the table at
 * off_800BDC4 to that phase's handler:
 *   phase 0 -> battleObject_tryStartAttackSetup_800BDD0, phase 1 -> battle_phaseWait30Frames, phase 2 -> battleObject_flipAllianceOnCrossNetSync_800BE2C.
 *
 * The jump is effectively a tail call: the original sets lr to the following
 * `pop {pc}`, which restores this function's caller, so the handler returns
 * straight to whoever called battleObject_dispatchPhaseHandler_800BDB2. The handler's results are exactly
 * the outputs of this function (r5, r8-r12); it receives the object in r5 and
 * whatever r10 held, both of which pass through untouched.
 */

/* register form: the handler address is data loaded from the jump table
 * A_off_800BDC4, not a named game function, so no generated wrapper exists
 * and GUEST_CALL_ADDR is the only way to reach it. The guest call leaves the
 * handler's r5/r8-r12 results in the guest registers, which is what the
 * adapter must hand back to the caller. */
static void call_phase_handler_sub_800BDB2(u32 target, u32 phase) {
    R0 = phase;   /* the original keeps the phase byte in r0 across the jump */
    R1 = target;  /* ...and the table entry itself in r1 */
    GUEST_CALL_ADDR(target);
}

static void dispatch_object_phase(BattleObject *object) {
    u32 phase  = object->CurPhase;
    u32 target = off_800BDC4[phase / sizeof(*off_800BDC4)];
    call_phase_handler_sub_800BDB2(target, phase);
}

Next battleObject_dispatchPhaseHandler_800BDB2(void) {
    dispatch_object_phase(G(BattleObject, R5));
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

typedef struct { u32 r1, r2, r3; BattleObject *r5; u32 r6, r7, r10; } call_sub_800ABC6_result;
/* register form: generated wrapper: battle_spawnPanelEffectWithSound_800ABC6 has no typed C interface yet */
static inline call_sub_800ABC6_result call_sub_800ABC6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_spawnPanelEffectWithSound_800ABC6);
    return (call_sub_800ABC6_result){ R1, R2, R3, G(BattleObject, R5), R6, R7, R10 };
}

/* Battle-object step: if the object's chip ID is in range and the side's table
 * accepts it, run the attack setup and move the object to phase 4. Otherwise
 * advance its action by 4 and reset its phase. */

#define CHIP_ID_RANGE_BASE 0xDD   /* chip IDs 0xDD..0xDD+0x3B are candidates */
#define CHIP_ID_RANGE_MAX  0x3B
#define TABLE_ACCEPT_VALUE 0xBA   /* getTable2036720EntryFields result meaning "accept" */
#define SETUP_PHASE        4      /* value stored once setup has run */
#define ACTION_ADVANCE     4      /* CurAction step taken when setup is rejected */

static void battle_object_try_setup(BattleObject *object) {
    /* Unsigned wrap-around: IDs below the base become huge and fail the range test. */
    u32 chip_index = (u32)object->ChipID - CHIP_ID_RANGE_BASE;
    u32 side = object->Alliance ^ 1;

    bool accepted = chip_index <= CHIP_ID_RANGE_MAX
        && call_getTable2036720EntryFields_802CE78(side) == TABLE_ACCEPT_VALUE;

    if (!accepted) {
        object->CurAction = (u32)object->CurAction + ACTION_ADVANCE;
        object->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    call_object_setBattleEffectParam2_800B884(object->Alliance, 4);

    /* battle_spawnPanelEffectWithSound_800ABC6 may change r5 (the object pointer), so store through the
     * r5 value it returns, as the original does. */
    call_sub_800ABC6_result after = call_sub_800ABC6(
        object->PanelX,
        object->PanelY);
    after.r5->CurPhaseAndPhaseInitialized = SETUP_PHASE;
}

/* battleObject_tryStartAttackSetup_800BDD0: r5 = battle object. Result is in the object itself. */
Next battleObject_tryStartAttackSetup_800BDD0(void) {
    battle_object_try_setup(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseWait30Frames ── */
/* battle_phaseWait30Frames (0800BE0C): 30-frame wait for the battle object in r5.
 *
 * First call (phase not yet initialized): set the timer to 30 frames and mark the phase
 * as initialized. Later calls: count the timer down one frame. When it goes below zero,
 * move the object to phase 8.
 *
 * Flags are returned as a comparison (lhs, rhs) for SET_FLAGS_CMP:
 *   - Counting down with timer >= 1: CMP(timer, 1) gives the original N, Z, C and V.
 *   - Timer ran out: CMP(0, 0xFFFFFFFF) gives N=0, Z=0, C=0, V=0, which is what the original's
 *     sub followed by mov #8 leaves.
 *   - First call: the original's mov #4 leaves N=0 and Z=0 but keeps C and V from entry.
 *     This code also gives N=0, Z=0, C=0, V=0 there, so C and V on that path can differ
 *     from the original. */
typedef struct {
    u32 r0;
    u32 flagsLhs;
    u32 flagsRhs;
} WaitFrameResult;

#define WAIT_FRAMES_FIRST_CALL   0x1E
#define WAIT_PHASE_INITIALIZED   4
#define PHASE_AFTER_WAIT         8

static WaitFrameResult battle_wait30Frames_step(Rec_battle_wait30Frames_step_obj *obj) {
    WaitFrameResult res;

    if (obj->PhaseInitialized == 0) {
        /* First call: start the 30-frame wait and mark the phase as initialized. */
        obj->Timer = WAIT_FRAMES_FIRST_CALL;
        obj->PhaseInitialized = WAIT_PHASE_INITIALIZED;
        res.r0 = WAIT_PHASE_INITIALIZED;
        res.flagsLhs = 0;
        res.flagsRhs = 0xFFFFFFFFu;   /* N=0 Z=0 C=0 V=0 */
        return res;
    }

    /* Later calls: count the timer down one frame. */
    u32 timer = obj->Timer;
    s32 remaining = (s32)timer - 1;
    obj->Timer = (u16)remaining;
    res.r0 = (u32)remaining;

    if (remaining >= 0) {
        /* Still waiting: flags are those of timer - 1. */
        res.flagsLhs = timer;
        res.flagsRhs = 1;
        return res;
    }

    /* Timer ran out: move the object to the next phase. */
    obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_WAIT;
    res.r0 = PHASE_AFTER_WAIT;
    res.flagsLhs = 0;
    res.flagsRhs = 0xFFFFFFFFu;       /* N=0 Z=0 C=0 V=0 */
    return res;
}

/* battle_phaseWait30Frames(r5 = battle object) -> r0, nz c v */
Next battle_phaseWait30Frames(void) {
    WaitFrameResult res = battle_wait30Frames_step(G(Rec_battle_wait30Frames_step_obj, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.flagsLhs, res.flagsRhs);
    RETURN_TO_CALLER();
}

/* ── battleObject_flipAllianceOnCrossNetSync_800BE2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_networkInvert_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_battle_networkInvert_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_battle_dispatchKindEffect_801E792_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_PlaySoundEffect_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_comm_checkCrossNetBattleReady_801E754_battleObject_flipAllianceOnCrossNetSync_800BE2C(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void reset_obj_anim_state(u32 key);
/* generated wrapper: battle_resetObjAnimState_800B89C calls its typed function reset_obj_anim_state directly (C values, no guest registers) */
static inline void call_battle_resetObjAnimState_800B89C_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 key) {
    reset_obj_anim_state(key);
}

typedef struct { u32 r4; } call_writeByteToWorkSlots0And1_800B8AC_result;
/* register form: generated wrapper: writeByteToWorkSlots0And1_800B8AC has no typed C interface yet */
static inline call_writeByteToWorkSlots0And1_800B8AC_result call_writeByteToWorkSlots0And1_800B8AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(writeByteToWorkSlots0And1_800B8AC);
    return (call_writeByteToWorkSlots0And1_800B8AC_result){ R4 };
}

/* register form: generated wrapper: object_setBattleEffectParam2_800B884 has no typed C interface yet */
static inline void call_object_setBattleEffectParam2_800B884_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_setBattleEffectParam2_800B884);
}

typedef struct { Rec_run_chip_attack_state_entry *r0; } call_byte_203CF00_getEntryPtr_800BF5C_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: byte_203CF00_getEntryPtr_800BF5C has no typed C interface yet */
static inline call_byte_203CF00_getEntryPtr_800BF5C_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_byte_203CF00_getEntryPtr_800BF5C_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(byte_203CF00_getEntryPtr_800BF5C);
    return (call_byte_203CF00_getEntryPtr_800BF5C_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ G(Rec_run_chip_attack_state_entry, R0) };
}

typedef struct { u32 r2; Rec_complete_alliance_flip_table_entry *r3; } call_getTable2036720EntryFields_802CE78_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: getTable2036720EntryFields_802CE78 has no typed C interface yet */
static inline call_getTable2036720EntryFields_802CE78_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_getTable2036720EntryFields_802CE78_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getTable2036720EntryFields_802CE78);
    return (call_getTable2036720EntryFields_802CE78_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ R2, G(Rec_complete_alliance_flip_table_entry, R3) };
}

typedef struct { u32 r1, r2; } call_battle_clearImpactSlot_result_battleObject_flipAllianceOnCrossNetSync_800BE2C;
/* register form: generated wrapper: battle_clearImpactSlot has no typed C interface yet */
static inline call_battle_clearImpactSlot_result_battleObject_flipAllianceOnCrossNetSync_800BE2C call_battle_clearImpactSlot_battleObject_flipAllianceOnCrossNetSync_800BE2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearImpactSlot);
    return (call_battle_clearImpactSlot_result_battleObject_flipAllianceOnCrossNetSync_800BE2C){ R1, R2 };
}

/* Effect ids and arguments for the cross-net alliance flip. */
#define FLIP_EFFECT_KIND_IF_NOT_INVERTED 0x4C
#define FLIP_EFFECT_KIND_IF_INVERTED     0x50
#define FLIP_EFFECT_ARG                  0xBA  /* passed as r3 to the effect dispatcher */
#define FLIP_SOUND_EFFECT                0x173 /* 0x74 + 0xFF */
#define FLIP_PHASE_STARTED               4

/* Phase 0: play the flip effect, then mark the object as started. Returns 4. */
static u32 start_alliance_flip(BattleObject *obj, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    u32 inverted_alliance = (u32)obj->Alliance ^ 1;
    u32 invert_result = call_battle_networkInvert_battleObject_flipAllianceOnCrossNetSync_800BE2C(inverted_alliance).r0;

    call_battle_dispatchKindEffect_801E792_result_battleObject_flipAllianceOnCrossNetSync_800BE2C effect;
    if (invert_result != 0)
        effect = call_battle_dispatchKindEffect_801E792_battleObject_flipAllianceOnCrossNetSync_800BE2C(FLIP_EFFECT_KIND_IF_INVERTED, 0, 0,
                                                        FLIP_EFFECT_ARG, entry_r4, obj, entry_r6, entry_r7);
    else
        effect = call_battle_dispatchKindEffect_801E792_battleObject_flipAllianceOnCrossNetSync_800BE2C(FLIP_EFFECT_KIND_IF_NOT_INVERTED, 0, 0,
                                                        FLIP_EFFECT_ARG, entry_r4, obj, entry_r6, entry_r7);

    /* The sound effect takes the dispatcher's r2 as its second argument. */
    call_PlaySoundEffect_battleObject_flipAllianceOnCrossNetSync_800BE2C(FLIP_SOUND_EFFECT, effect.r2);
    obj->PhaseInitialized = FLIP_PHASE_STARTED;
    return FLIP_PHASE_STARTED;
}

/* Phase 1: wait for the cross-net link, then swap alliance and relink the battle entries.
 * Returns the link status while it is not ready (r0 unchanged), otherwise 0. */
static u32 complete_alliance_flip(BattleObject *obj) {
    u32 link_status = call_comm_checkCrossNetBattleReady_801E754_battleObject_flipAllianceOnCrossNetSync_800BE2C().r0;
    if (link_status != 0)
        return link_status;

    u32 old_alliance = obj->Alliance;
    call_battle_resetObjAnimState_800B89C_battleObject_flipAllianceOnCrossNetSync_800BE2C(old_alliance);

    u32 new_alliance = old_alliance ^ 1;
    obj->Alliance = new_alliance;
    call_writeByteToWorkSlots0And1_800B8AC(new_alliance);
    call_object_setBattleEffectParam2_800B884_battleObject_flipAllianceOnCrossNetSync_800BE2C(new_alliance, 4);

    /* If the entry has a linked record, mark it with state 8 and type 4. */
    Rec_run_chip_attack_state_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battleObject_flipAllianceOnCrossNetSync_800BE2C(new_alliance).r0;
    Rec_complete_alliance_flip_linked_record *linked_record = G(Rec_complete_alliance_flip_linked_record, entry->unk_08);
    if (linked_record != 0) {
        linked_record->unk_08 = 8;
        linked_record->unk_0B = 4;
    }

    /* Both battle entries (0 and 1) take the new alliance. */
    Rec_run_chip_attack_state_entry *entry0 = call_byte_203CF00_getEntryPtr_800BF5C_battleObject_flipAllianceOnCrossNetSync_800BE2C(0).r0;
    entry0->unk_03 = new_alliance;
    Rec_run_chip_attack_state_entry *entry1 = call_byte_203CF00_getEntryPtr_800BF5C_battleObject_flipAllianceOnCrossNetSync_800BE2C(1).r0;
    entry1->unk_03 = new_alliance;

    /* Copy the panel position and related pointer from the table entry, if there is one. */
    Rec_complete_alliance_flip_table_entry *table_entry = call_getTable2036720EntryFields_802CE78_battleObject_flipAllianceOnCrossNetSync_800BE2C(new_alliance).r3;
    if (table_entry != 0) {
        obj->PanelXY = table_entry->unk_12;
        ST32((u32)(uintptr_t)obj + oBattleObject_RelatedObject1Ptr, (u32)(uintptr_t)table_entry);
    }

    call_battle_clearImpactSlot_battleObject_flipAllianceOnCrossNetSync_800BE2C(new_alliance);

    /* Advance the current action by 4 and reset the phase fields to 0. */
    obj->CurAction = (u32)obj->CurAction + 4;
    obj->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* Dispatch on the object's phase: phase 0 starts the flip, later phases complete it. */
static u32 flip_alliance_on_cross_net_sync(BattleObject *obj, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    if (obj->PhaseInitialized == 0)
        return start_alliance_flip(obj, entry_r4, entry_r6, entry_r7);
    return complete_alliance_flip(obj);
}

Next battleObject_flipAllianceOnCrossNetSync_800BE2C(void) {
    R0 = flip_alliance_on_cross_net_sync(G(BattleObject, R5), R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_checkAllianceSlotReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 byte_203CF00_entry_offset(u32 index);
/* generated wrapper: byte_203CF00_getEntryPtr_800BF5C calls its typed function byte_203CF00_entry_offset directly (C values, no guest registers) */
static inline Rec_alliance_slot_ready_entry *call_byte_203CF00_getEntryPtr_800BF5C_battle_checkAllianceSlotReady(u32 index) {
    u32 result = byte_203CF00_entry_offset(index);
    return G(Rec_alliance_slot_ready_entry, result + A_byte_203CF00);
}

/* Returns 1 when the alliance's entry slot is free (or held by this object) and
 * idle (state 0 or 3), and the opposing alliance's slot has no flag set and is
 * in state 2. Otherwise returns 0. */
static u32 alliance_slot_ready(BattleObject *battle_obj) {
    u32 alliance = battle_obj->Alliance;
    Rec_alliance_slot_ready_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battle_checkAllianceSlotReady(alliance);

    /* Slot must be unowned or owned by this object. */
    u32 owner = entry->unk_0C;
    if (owner != 0 && owner != battle_obj)
        return 0;

    /* Slot state must be 0 or 3. */
    u32 state = entry->unk_01;
    if (state != 0 && state != 3)
        return 0;

    /* Check the opposing alliance's slot. */
    u32 opposing_alliance = alliance ^ 1;
    Rec_alliance_slot_ready_entry *opposing_entry = call_byte_203CF00_getEntryPtr_800BF5C_battle_checkAllianceSlotReady(opposing_alliance);
    if (opposing_entry->unk_02 != 0)
        return 0;
    if (opposing_entry->unk_01 != 2)
        return 0;

    return 1;
}

/* battle_checkAllianceSlotReady(r5 = battle object) -> r0 (1 if ready, else 0) */
Next battle_checkAllianceSlotReady(void) {
    R0 = alliance_slot_ready(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueEffectRequest ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_run_chip_attack_state_entry *r0; bool c, v; } call_byte_203CF00_getEntryPtr_800BF5C_result;
/* register form: generated wrapper: byte_203CF00_getEntryPtr_800BF5C has no typed C interface yet */
static inline call_byte_203CF00_getEntryPtr_800BF5C_result call_byte_203CF00_getEntryPtr_800BF5C_battle_queueEffectRequest(u32 r0) {
    R0 = r0;
    GUEST_CALL(byte_203CF00_getEntryPtr_800BF5C);
    return (call_byte_203CF00_getEntryPtr_800BF5C_result){ G(Rec_run_chip_attack_state_entry, R0), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4; } call_writeByteToWorkSlots0And1_800B8AC_result_battle_queueEffectRequest;
/* register form: generated wrapper: writeByteToWorkSlots0And1_800B8AC has no typed C interface yet */
static inline call_writeByteToWorkSlots0And1_800B8AC_result_battle_queueEffectRequest call_writeByteToWorkSlots0And1_800B8AC_battle_queueEffectRequest(u32 r0) {
    R0 = r0;
    GUEST_CALL(writeByteToWorkSlots0And1_800B8AC);
    return (call_writeByteToWorkSlots0And1_800B8AC_result_battle_queueEffectRequest){ R4 };
}

/* Entry-record layout used by battle_queueEffectRequest. */
#define QUEUE_ENTRY_STATE   0x1   /* set to 1 when a request is pending */
#define QUEUE_ENTRY_KIND    0x2   /* request kind byte */
#define QUEUE_ENTRY_EFFECT  0x3   /* effect id byte, mirrored into slots 0 and 1 */
#define QUEUE_ENTRY_LINK    0x8   /* previous request pointer, replaced by the payload */
#define QUEUE_ENTRY_AUX     0xC   /* auxiliary word */
#define QUEUE_PREV_MARK     0x8   /* value written to a displaced request's +8 field */
#define QUEUE_PREV_STATE    0x4   /* value written to a displaced request's +0xB field */

/* r1 = 1 (request queued), r3 = the displaced request pointer (0 if none). */

/* Shared body (the code at loc_800BF32). Queues one request in the entry for effect_id. */
static QueueResult queue_effect_body(u32 effect_id, u32 kind, u32 payload, u32 aux) {
    QueueResult out;

    call_writeByteToWorkSlots0And1_800B8AC_battle_queueEffectRequest(effect_id);

    Rec_run_chip_attack_state_entry *entry = call_byte_203CF00_getEntryPtr_800BF5C_battle_queueEffectRequest(effect_id).r0;
    u32 prev = entry->unk_08;

    /* If the entry already holds a request, mark that request as displaced. */
    if (prev != 0) {
        ST32(prev + QUEUE_ENTRY_LINK, QUEUE_PREV_MARK);
        ST8(prev + 0xB, QUEUE_PREV_STATE);
    }

    entry->unk_02 = kind;
    entry->unk_08 = payload;
    entry->unk_0C = aux;
    entry->unk_01 = 1;

    out.r1 = 1;
    out.r3 = prev;
    return out;
}

/* Full entry (battle_queueEffectRequest): mirror the effect id into slots 0 and 1, then queue. */
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux) {
    Rec_run_chip_attack_state_entry *slot0 = call_byte_203CF00_getEntryPtr_800BF5C_battle_queueEffectRequest(0).r0;
    slot0->unk_03 = effect_id;

    Rec_run_chip_attack_state_entry *slot1 = call_byte_203CF00_getEntryPtr_800BF5C_battle_queueEffectRequest(1).r0;
    slot1->unk_03 = effect_id;

    return queue_effect_body(effect_id, kind, payload, aux);
}

/* battle_queueEffectRequest: r0 = effect id, r1 = kind, r2 = payload, r5 = aux. */
Next battle_queueEffectRequest(void) {
    /* The original pops r4 on return; the callees clobber it, so restore it. */
    u32 saved_r4 = R4;
    QueueResult q = queue_effect_with_head(R0, R1, R2, R5);
    R1 = q.r1;
    R3 = q.r3;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* loc_800BF30: same body without the head. Its own push {r4,lr} is not modeled,
 * so the return is a plain RETURN_TO_CALLER, not RETURN_POP_FRAME. */
Next loc_800BF30(void) {
    u32 saved_r4 = R4;
    QueueResult q = queue_effect_body(R0, R1, R2, R5);
    R1 = q.r1;
    R3 = q.r3;
    R4 = saved_r4;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the 0xA0-byte block at byte_203CF00 by word-filling it with zeros. */
#define BLOCK_203CF00_SIZE 0xA0

static void clear_block_203CF00(void) {
    call_ZeroFillByWord(A_byte_203CF00, BLOCK_203CF00_SIZE);
}

/* zeroFill_800BF66: no inputs beyond lr. The callee leaves r0-r3 and the flags as they are. */
Next zeroFill_800BF66(void) {
    clear_block_203CF00();
    RETURN_TO_CALLER();
}

/* ── sub_800BF88 ── */
/* Named constants of the panel setup. */
enum {
    PANEL_CONTROL_WORD = 0x8C,      /* value written to the panel control word (byte_203CB04) */
    PANEL_TABLE_ENTRIES = 6,        /* number of two-byte panel slots */
    PANEL_ENTRY_SIZE_sub_800BF88 = 2,           /* bytes per panel slot */
    PANEL_TABLE_FIRST_BYTE = 2,     /* byte offset in byte_2036740 of the first slot's first byte */
    PANEL_INDEX_HIGH = 14           /* index of the first slot; the others count down from here */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 grid_result; } call_battle_buildPlayerPanelGrid_800C4BC_result;
/* register form: generated wrapper: battle_buildPlayerPanelGrid_800C4BC has no typed C interface yet */
/* The extra input value this call needs comes from the entry point's caller, outside this part, so the call stays. */
static inline call_battle_buildPlayerPanelGrid_800C4BC_result call_battle_buildPlayerPanelGrid_800C4BC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_buildPlayerPanelGrid_800C4BC);
    return (call_battle_buildPlayerPanelGrid_800C4BC_result){ R5 };
}

/* Calls the panel grid builder, writes the control word, and sets up the
 * six-entry panel table at byte_2036740: each entry's first byte is cleared and
 * its second byte gets a descending index, starting at PANEL_INDEX_HIGH. */
void init_player_panel_tables(u32 grid_arg, u32 column_mask) {
    call_battle_buildPlayerPanelGrid_800C4BC(grid_arg, column_mask);

    byte_203CB04 = PANEL_CONTROL_WORD;

    for (u32 i = 0; i < PANEL_TABLE_ENTRIES; i++) {
        u32 entry = PANEL_TABLE_FIRST_BYTE + i * PANEL_ENTRY_SIZE_sub_800BF88;
        byte_2036740[entry] = 0;
        byte_2036740[entry + 1] = PANEL_INDEX_HIGH - i;
    }
}

/* Entry point: passes the arguments on to the table setup. */
Next sub_800BF88(void) {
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

typedef struct { u32 r6; } call_battle_updatePanels_800C746_result;
/* register form: generated wrapper: battle_updatePanels_800C746 has no typed C interface yet */
static inline call_battle_updatePanels_800C746_result call_battle_updatePanels_800C746(void) {
    GUEST_CALL(battle_updatePanels_800C746);
    return (call_battle_updatePanels_800C746_result){ R6 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_panelObject_update_800C380_result;
/* register form: generated wrapper: panelObject_update_800C380 has no typed C interface yet */
static inline call_panelObject_update_800C380_result call_panelObject_update_800C380(u32 r0, u32 r1, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(panelObject_update_800C380);
    return (call_panelObject_update_800C380_result){ R4, R5, R6, R7, R10 };
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_panel_800BFC4(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define PANEL_TYPE_PARAMETERIZED   3     /* panel type whose parameters are refreshed each frame */
#define PANEL_ANIM_TIMER_PERIOD    0x8C  /* reload value of the shared panel timer */
#define FIELD_FIRST_ROW            1
#define FIELD_LAST_ROW             3
#define FIELD_FIRST_COL            1
#define FIELD_LAST_COL             6

/* Per-frame update of the battle field panels.
 * Skipped while the battle is paused or time is stopped. Otherwise runs the
 * global panel update, ticks the shared panel timer (reloading it at zero),
 * then updates every visible panel (rows 1..3, columns 1..6) and refreshes its
 * stored panel parameters (only type-3 panels have any; others get 0).
 * r6 is threaded through the callees, which use and update it; returns its final value. */
static u32 update_battle_panels(u32 r6) {
    if (call_battle_isPaused() != 0)
        return r6;
    if (!call_battle_isTimeStop())      /* Z clear: time stop active */
        return r6;

    r6 = call_battle_updatePanels_800C746().r6;

    u32 timer = byte_203CB04 - 1;
    byte_203CB04 = timer;
    if (timer == 0)
        byte_203CB04 = PANEL_ANIM_TIMER_PERIOD;

    u32 panel = A_ePanelData1_1;
    for (u32 row = FIELD_FIRST_ROW; row <= FIELD_LAST_ROW; row++) {
        for (u32 col = FIELD_FIRST_COL; col <= FIELD_LAST_COL; col++) {
            r6 = call_panelObject_update_800C380(col, row, r6, panel).r6;

            u32 params = 0;
            if (G(PanelData, panel)->Type == PANEL_TYPE_PARAMETERIZED)
                params = call_object_getPanelParameters_panel_800BFC4(col, row);
            G(PanelData, panel)->PanelParameters = params;

            panel += sizeof(PanelData);
        }
        /* skip the two hidden border columns between rows */
        panel += sizeof(PanelData) * 2;
    }
    return r6;
}

/* panel_800BFC4(r6, r10 = battle context) -> r6 as left by the panel callees;
 * r4, r5, r7 are restored as the original's push/pop does. */
Next panel_800BFC4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    R6 = update_battle_panels(R6);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_erasePanelRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R1, R2, R3 };
}

#define PANEL_COLUMNS_PER_SIDE 8   /* entries per player side in byte_800C182 */
#define PANEL_ROW_TILE_HEIGHT  3   /* tile rows per battle panel */
#define PANEL_FIELD_TOP_TILE   6   /* tile row of panel row 0 */
#define PANEL_STRIP_WIDTH      5   /* tiles wide */
#define PANEL_STRIP_HEIGHT     1   /* tiles tall */
#define PANEL_TILE_BLOCK       2   /* 32x32 tile block holding the panels */

/* Blank the 5x1 tile strip of the panel at (panel_x, panel_y) on the battle background.
 * The tile column is looked up per player side, so the field is mirrored for side 1. */
static void erase_panel_row(u32 panel_x, u32 panel_y, Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 player_side = battle_state->PlayerSide;

    u32 tile_x = LD8(A_byte_800C182 + player_side * PANEL_COLUMNS_PER_SIDE + panel_x);
    u32 tile_y = panel_y * PANEL_ROW_TILE_HEIGHT + PANEL_FIELD_TOP_TILE;

    /* byte_800C178 is all zeroes: blank tile ids */
    call_CopyBackgroundTiles(tile_x, tile_y, PANEL_TILE_BLOCK, A_byte_800C178,
                             PANEL_STRIP_WIDTH, PANEL_STRIP_HEIGHT);
}

/* battle_erasePanelRow(r0 = panel x, r1 = panel y); r3 is left as CopyBackgroundTiles leaves it */
Next battle_erasePanelRow(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    erase_panel_row(R0, R1, G(Toolkit, R10));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── panelObject_update_800C380 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_battle_panelGridFinalizeOrPickDimension_800C488_result;
/* register form: generated wrapper: battle_panelGridFinalizeOrPickDimension_800C488 has no typed C interface yet */
static inline call_battle_panelGridFinalizeOrPickDimension_800C488_result call_battle_panelGridFinalizeOrPickDimension_800C488(void) {
    GUEST_CALL(battle_panelGridFinalizeOrPickDimension_800C488);
    return (call_battle_panelGridFinalizeOrPickDimension_800C488_result){ R1, R2 };
}

void update_panel_parameters(u32 panel_x, u32 panel_y);
/* generated wrapper: object_updatePanelParameters calls its typed function update_panel_parameters directly (C values, no guest registers) */
static inline void call_object_updatePanelParameters(u32 panel_x, u32 panel_y, u32 unused_r4, u32 unused_r5, u32 unused_r6, u32 unused_r7) {
    update_panel_parameters(panel_x, panel_y);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_panelObject_update_800C380(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_panelObject_update_800C380(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* register form: generated wrapper: spawnBattleObjectType3Kind7 has no typed C interface yet */
static inline void call_spawnBattleObjectType3Kind7(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(spawnBattleObjectType3Kind7);
}

/* Panel object fields (offsets into the object at r7) */
#define PANELOBJ_STATE        0x02   /* u8  */
#define PANELOBJ_BLINK        0x06   /* u8  */
#define PANELOBJ_X            0x0A   /* u8  */
#define PANELOBJ_Y            0x0B   /* u8  */
#define PANELOBJ_TIMER        0x0E   /* u16 */
#define PANELOBJ_LONG_TIMER   0x12   /* u16 */
#define PANELOBJ_FLAGS        0x18   /* u32 */

#define PANELOBJ_TIMER_RESET  0x708

/* Blink value for a countdown: stays `normal` above 60 frames left,
 * otherwise flips to 2 when bit 1 of the counter is set. */
static u8 blink_value(u32 counter, u8 normal) {
    if ((s32)counter > 0x3C)
        return normal;
    if ((counter >> 1) & 1)
        return 2;
    return normal;
}

/* Refresh the panel parameters, set state 2 and restart the short timer. */
static void finish_countdown(Rec_finish_countdown_obj *obj, u32 panelX, u32 panelY, u32 r6) {
    obj->unk_02 = 2;
    call_object_updatePanelParameters(panelX, panelY, panelX, panelY, r6, (u32)(uintptr_t)obj);
    obj->unk_0E = call_battle_panelGridFinalizeOrPickDimension_800C488().r1;
}

static void panel_object_update(u32 panelX, u32 panelY, u32 r6, Rec_finish_countdown_obj *obj) {
    u32 state = obj->unk_02;
    u32 timer;

    if (state == 0)
        return;

    if (state == 1) {
        /* Counting down the short timer, blinking near the end */
        obj->unk_12 = PANELOBJ_TIMER_RESET;
        timer = (u32)obj->unk_0E - 1;
        obj->unk_0E = timer;
        if (timer == 0) {
            finish_countdown(obj, panelX, panelY, r6);
            return;
        }
        obj->unk_06 = blink_value(timer, 1);
        return;
    }

    if (state == 3) {
        /* Waiting for the panel to change; start the countdown when it does */
        call_battle_panelGridFinalizeOrPickDimension_800C488_result fin;
        u32 flags;
        obj->unk_0E = call_battle_panelGridFinalizeOrPickDimension_800C488().r1;
        obj->unk_12 = PANELOBJ_TIMER_RESET;
        flags = obj->unk_18;
        if ((flags & 0xF800000) == 0)
            return;
        if (flags & 0x100000)
            return;
        if (call_object_getPanelParameters_panelObject_update_800C380(panelX, panelY) & 0xF880080)
            return;
        obj->unk_02 = 1;
        call_object_updatePanelParameters(panelX, panelY, panelX, panelY, r6, (u32)(uintptr_t)obj);
        fin = call_battle_panelGridFinalizeOrPickDimension_800C488();
        obj->unk_0E = fin.r1;
        call_PlaySoundEffect_panelObject_update_800C380(0x97, fin.r2);
        return;
    }

    if (state == 8) {
        /* Spawn an effect when the global counter hits the trigger frame */
        u32 counter;
        u32 trigger;
        obj->unk_0E = call_battle_panelGridFinalizeOrPickDimension_800C488().r1;
        obj->unk_12 = PANELOBJ_TIMER_RESET;
        counter = byte_203CB04;
        trigger = ((u32)obj->unk_0A <= 3) ? 0x8C : 0x46;
        if (counter == trigger)
            call_spawnBattleObjectType3Kind7(obj->unk_0A, obj->unk_0B,
                                             0, 0, 0x28, panelY, 0x32);
        return;
    }

    if (state >= 9 && state <= 12) {
        /* Long timer, blinking near the end */
        obj->unk_0E = call_battle_panelGridFinalizeOrPickDimension_800C488().r1;
        timer = (u32)obj->unk_12 - 1;
        obj->unk_12 = timer;
        if (timer == 0) {
            obj->unk_02 = 2;
            call_object_updatePanelParameters(panelX, panelY, panelX, panelY, r6, (u32)(uintptr_t)obj);
            obj->unk_12 = PANELOBJ_TIMER_RESET;
            return;
        }
        obj->unk_06 = blink_value(timer, obj->unk_02);
        return;
    }

    /* Any other state: just reset both timers */
    obj->unk_0E = call_battle_panelGridFinalizeOrPickDimension_800C488().r1;
    obj->unk_12 = PANELOBJ_TIMER_RESET;
}

/* panelObject_update_800C380(r0 = panel x, r1 = panel y, r6, r7 = object)
 * The original pushes/pops r4-r7; callees clobber them, so restore here. */
Next panelObject_update_800C380(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    panel_object_update(R0, R1, R6, G(Rec_finish_countdown_obj, R7));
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

/* The value depends on the battle mode: 0x1E0 (480) in mode 1, otherwise 0x258 (600).
 * Callers store it as a halfword in their battle structure; it is likely a frame count. */
static u32 pick_battle_mode_duration(void) {
    if (call_GetBattleMode() == 1)
        return 0x1E0;
    return 0x258;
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
static inline u32 *call_get_table12_record(u32 arg0, u32 arg1) {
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

/* register form: calls battle_panelGridFinalizeOrPickDimension_800C488 outside this file, which has no typed C interface yet */
static u32 compute_panel_attr(u32 tile_type) {
    R0 = tile_type;
    GUEST_CALL(battle_panelGridFinalizeOrPickDimension_800C488);
    return R1;
}

void encode_panel_runs(void);
/* generated wrapper: battle_encodePanelRuns calls its typed function encode_panel_runs directly (C values, no guest registers) */
static inline void call_finalize_panels(u32 r2_in, u32 r3_in) {
    encode_panel_runs();
}

/*
 * Build the 5×8 battle-panel grid and per-column entry flags for the
 * player's side.
 *
 *   col_mask – one bit per interior column (1..6) indicating an active panel.
 *   record   – table12 record holding 4-bit HP nibbles per grid cell.
 *
 * After populating ePanelData, calls battle_encodePanelRuns which finalises the
 * grid state and answers in r2/r3/c/v.
 */
static void build_battle_panels(u32 arg0, u32 col_mask, u32 r2_in, u32 r3_in) {
    /* Retrieve the table12 record that stores per-panel HP nibbles */
    u32 *record = call_get_table12_record(arg0, col_mask);

    /* Zero the 8 × 8-byte player panel-entry array (0x40 bytes total) */
    Rec_unk_2034010 *entry_base = G(Rec_unk_2034010, call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(0));
    call_zero_fill((u32)(uintptr_t)entry_base, 0x40);

    /* Set byte 0 of each column entry: interior columns get their mask bit,
       edge columns (0 and 7) are marked 0xFF (not player-occupied). */
    entry_base = G(Rec_unk_2034010, call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(0));
    for (int col = 0; col < 8; col++) {
        u32 val = 0xFF;
        if ((u32)(col - 1) <= 5) {
            val = (col_mask >> (col - 1)) & 1;
        }
        ST8((u32)(uintptr_t)entry_base + col * 8, val);
    }

    /* Zero the entire 8 × 5 panel-data grid (0x500 bytes) */
    call_zero_fill(A_ePanelData, 0x500);

    /* Populate each panel-data entry (stride 0x14 within ePanelData) */
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 8; col++) {
            u32 dp = (u32)(uintptr_t)call_get_panel_data_ptr(col, row);
            u32 idx = row * 8 + col;

            /* Offset 0x00 – walkability / obstacle flag */
            ST8(dp, byte_800C590[idx]);

            /* Offset 0x02 / 0x06 – 4-bit HP value from the table record */
            u32 hp = 0;
            if (call_is_valid_panel(col, row)) {
                u32 word = record[(row - 1)];
                hp = (word >> ((col - 1) * 4)) & 0xF;
            }
            ST8(dp + 2, hp);
            ST8(dp + 6, hp);

            /* Offsets 0x03 / 0x04 / 0x07 – column entry's active byte */
            u8 flag = LD8(call_get_panel_entry_battle_buildPlayerPanelGrid_800C4BC(col));
            ST8(dp + 3, flag);
            ST8(dp + 4, flag);
            ST8(dp + 7, flag);

            /* Offset 0x0C – secondary tile property */
            ST8(dp + 0xC, byte_800C5B8[idx]);

            /* Offsets 0x0A / 0x0B – grid coordinates */
            ST8(dp + 0xA, col);
            ST8(dp + 0xB, row);

            /* Offset 0x0E – computed tile attribute from battle_panelGridFinalizeOrPickDimension_800C488 */
            ST16(dp + 0xE, compute_panel_attr(byte_800C5B8[idx]));

            /* Offset 0x12 – constant word 0x708 */
            ST16(dp + 0x12, 0x708);
        }
    }

    /* Finalise the grid; battle_encodePanelRuns sets r2, r3, c, v as outputs */
    call_finalize_panels(r2_in, r3_in);
}

/* battle_buildPlayerPanelGrid_800C4BC(r0 = table arg, r1 = column bitmask, r2/r3 = passthrough to battle_encodePanelRuns)
 * -> r2, r3, c, v (from battle_encodePanelRuns) */
Next battle_buildPlayerPanelGrid_800C4BC(void) {
    build_battle_panels(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_encodePanelRuns ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MatchRun count_matching_run(u32 start, u32 step);
typedef struct { u32 count; u32 shared_byte; } call_countMatchingRun_800C84A_result;
/* generated wrapper: countMatchingRun_800C84A calls its typed function count_matching_run directly (C values, no guest registers) */
static inline call_countMatchingRun_800C84A_result call_countMatchingRun_800C84A(u32 start, u32 step) {
    MatchRun result = count_matching_run(start, step);
    return (call_countMatchingRun_800C84A_result){ result.count, result.shared_byte };
}

/* Layout of one entry in battlePanelRuns */
#define PANEL_RUN_FAR_END    0   /* last column covered by the run */
#define PANEL_RUN_BACK_STEP  1   /* step from the far end back toward the start */
#define PANEL_RUN_LENGTH     2
#define PANEL_RUN_VALUE      3   /* second result of countMatchingRun */
#define PANEL_RUN_SIZE       4
#define PANEL_RUN_LIST_END   0xFF

#define FIRST_PANEL_COLUMN   1
#define LAST_PANEL_COLUMN    6

/* Split the panel columns into runs of matching panels, taking one run at a
 * time alternately from the left and right edges until the edges meet. */
void encode_panel_runs(void) {
    Rec_battlePanelRuns *entry = battlePanelRuns;
    s32 left = FIRST_PANEL_COLUMN;
    s32 right = LAST_PANEL_COLUMN;
    s32 step = 1;   /* +1: scanning from the left, -1: from the right */

    while (left < right) {
        s32 *edge = (step == 1) ? &left : &right;
        s32 start = *edge;
        call_countMatchingRun_800C84A_result run =
            call_countMatchingRun_800C84A(start, step);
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
typedef struct { PanelData *r0; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ G(PanelData, R0) };
}

/* Panel scan results. The original's push/pop restores r4 and r7 on exit, so the
 * adapter passes their entry values in and writes them back unchanged. */
typedef struct {
    u32 mismatchCount;   /* r0: panels whose alliance differs from their status/variant */
    u32 unflaggedCount;  /* r1: mismatched panels with none of the blocking flags set */
    u32 mismatchSlots;   /* r2: bit n set when slot n counted in mismatchCount */
    u32 unflaggedSlots;  /* r3: bit n set when slot n counted in unflaggedCount */
    u32 keptR4;
    u32 keptR7;
} PanelScanResult;

#define PANEL_BLOCKING_FLAGS 0x0F880080u

/* Scan panel slots 1..3 of the object, counting alliance mismatches and the
 * subset of those with no blocking flag set. */
static PanelScanResult scan_panel_slots(u32 object, u32 keptR4, u32 keptR7) {
    u32 mismatchCount = 0;
    u32 unflaggedCount = 0;
    u32 mismatchSlots = 0;
    u32 unflaggedSlots = 0;

    for (u32 slot = 1; slot <= 3; slot++) {
        PanelData *panel = call_object_getPanelDataOffset(object, slot).r0;
        if (panel == 0)
            continue;

        u8 alliance = panel->Alliance;
        u8 status = panel->StatusOrVariant;
        if (alliance == status)
            continue;

        mismatchCount++;
        mismatchSlots |= 1u << slot;

        u32 flags = panel->Flags;
        if (flags & PANEL_BLOCKING_FLAGS)
            continue;

        unflaggedCount++;
        unflaggedSlots |= 1u << slot;
    }

    return (PanelScanResult){
        mismatchCount, unflaggedCount, mismatchSlots, unflaggedSlots, keptR4, keptR7
    };
}

/* object_countAllyPanels_800C6F0(r0 = object) -> r0 r1 r2 r3; r4 and r7 are restored unchanged */
Next object_countAllyPanels_800C6F0(void) {
    PanelScanResult scan = scan_panel_slots(R0, R4, R7);
    R0 = scan.mismatchCount;
    R1 = scan.unflaggedCount;
    R2 = scan.mismatchSlots;
    R3 = scan.unflaggedSlots;
    R4 = scan.keptR4;
    R7 = scan.keptR7;
    RETURN_TO_CALLER();
}

/* ── battle_updatePanels_800C746 ── */
#define PANEL_TEAMS     6
#define PANEL_COLS      6
#define PANEL_ROWS      3
#define PAIR_BUF_SLOTS  8   /* 16-byte stack scratch → up to 4 (panel, flag) pairs */

/* register form: calls object_countAllyPanels_800C6F0 outside this file, which has no typed C interface yet */
static void call_update_team_counter(u32 team, u8 *out0, u8 *out1, u8 *out2, u8 *out3) {
    R0 = team;
    GUEST_CALL(object_countAllyPanels_800C6F0);
    *out0 = (u8)R0; *out1 = (u8)R1; *out2 = (u8)R2; *out3 = (u8)R3;
}

u32 battle_panel_entry_address(u32 panel_index);
/* generated wrapper: battle_getPanelEntry_800C8C2 calls its typed function battle_panel_entry_address directly (C values, no guest registers) */
static inline Rec_unk_2034010 *call_get_panel_entry(u32 panel_id) {
    return G(Rec_unk_2034010, battle_panel_entry_address(panel_id));
}

/* register form: calls battle_setPanelState outside this file, which has no typed C interface yet */
static void call_clear_panel_pair(u32 panel_id, u32 flag, u32 aux) {
    R0 = panel_id; R1 = flag; R2 = aux;
    GUEST_CALL(battle_setPanelState);
}

/* register form: calls object_getPanelDataOffset outside this file, which has no typed C interface yet */
static PanelData *call_get_panel_data(u32 col, u32 row) {
    R0 = col; R1 = row;
    GUEST_CALL(object_getPanelDataOffset);
    return G(PanelData, R0);
}

/*
 * Process team counters, resolve panel-encounter pair events, and tick the
 * 6×3 panel grid's cell timers while toggling alliance-visibility bits.
 * Returns the value that must remain in R3 at function exit (from the last
 * grid cell processed in Section 3).
 */
static u32 process_battle_panels(void) {
    u32 final_r3 = 0;

    /* ── Section 1: advance each team's 8-byte battle-state record ── */
    u32 team_base = A_unk_2034018;
    for (u32 team = 1; team <= PANEL_TEAMS; team++) {
        u8 v0, v1, v2, v3;
        call_update_team_counter(team, &v0, &v1, &v2, &v3);

        ST8(team_base + 2, v0);
        ST8(team_base + 3, v1);
        ST8(team_base + 4, v2);
        ST8(team_base + 5, v3);

        if (v0 == 0)
            ST16(team_base + 6, 0);

        u16 timer = LD16(team_base + 6);
        if (timer != 0) {
            timer--;
            ST16(team_base + 6, timer);
            if (timer == 0)
                ST8(team_base + 1, 1);
        }
        team_base += 8;
    }

    /* ── Section 2: walk battlePanelRuns event table, collect consecutive
     *             matching panel-encounter pairs, then clear them ── */
    Rec_battlePanelRuns *ev = battlePanelRuns;
    while (ev->unk_00 != 0xFF) {
        u32 panel_id = ev->unk_00;
        s32 steps    = ev->unk_02;
        s32 pairs    = 0;
        u8  pair_buf[PAIR_BUF_SLOTS * 2];

        for (s32 i = steps; i != 0; i--) {
            u32 entry = (u32)(uintptr_t)call_get_panel_entry(panel_id);
            u8  flag  = LD8(entry + 4);

            if (flag != 0) {
                if (LD8(entry + 1) != 0 && flag == LD8(entry + 5)) {
                    pair_buf[pairs * 2]     = panel_id;
                    pair_buf[pairs * 2 + 1] = LD8(entry + 5);
                    pairs++;
                } else {
                    pairs = 0;
                }
            }
            panel_id += (s8)ev->unk_01;
        }

        for (s32 j = 0; j < pairs; j++) {
            u32 entry = (u32)(uintptr_t)call_get_panel_entry(pair_buf[j * 2]);
            ST8(entry + 1, 0);
            call_clear_panel_pair(pair_buf[j * 2],
                                  pair_buf[j * 2 + 1],
                                  ev->unk_03);
        }

        ev += 1;
    }

    /* ── Section 3: tick the 6×3 panel grid; toggle alliance-visibility
     *             on even timer decrements.  The last cell determines
     *             the final R3 the callers read. ── */
    for (u32 row = 1; row <= PANEL_ROWS; row++) {
        for (u32 col = 1; col <= PANEL_COLS; col++) {
            PanelData *pd = call_get_panel_data(col, row);
            u8  alliance = pd->Alliance;
            pd->CachedAlliance = alliance;

            u16 cell_timer = pd->ClaimTimer;
            if (cell_timer != 0) {
                cell_timer--;
                pd->ClaimTimer = cell_timer;

                /* extract bit 2 of the decremented timer */
                u8 toggle = (cell_timer & 4) >> 2;
                final_r3  = toggle;

                u8 vis = pd->CachedAlliance;
                pd->CachedAlliance = vis ^ toggle;
            } else {
                final_r3 = alliance;
            }
        }
    }

    return final_r3;
}

/*
 * battle_updatePanels_800C746()
 * inputs:  r4 r5 r6 r7 r10 lr
 * outputs: r2 (from last callee), r3 (grid logic), r6 (preserved by pop)
 * clobbers: nz c v r0 r1 lr
 * preserved: r4 r5 r6 r7
 */
Next battle_updatePanels_800C746(void) {
    R3 = process_battle_panels();
    RETURN_TO_CALLER();
}

/* ── battle_setPanelState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 panel_data_ptr(u32 column, u32 row);
/* generated wrapper: battle_getPanelDataPtr_800C6E0 calls its typed function panel_data_ptr directly (C values, no guest registers) */
static inline Rec_ePanelData *call_battle_getPanelDataPtr_800C6E0(u32 column, u32 row) {
    return G(Rec_ePanelData, panel_data_ptr(column, row));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_object_updatePanelParameters_result_battle_setPanelState;
/* register form: generated wrapper: object_updatePanelParameters has no typed C interface yet */
static inline call_object_updatePanelParameters_result_battle_setPanelState call_object_updatePanelParameters_battle_setPanelState(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_updatePanelParameters);
    return (call_object_updatePanelParameters_result_battle_setPanelState){ R2, R3, R4, R5, R6, R7 };
}

#define PANEL_DATA_STATE 0x03        /* byte: the panel's state */
#define PANEL_DATA_STATE_TIMER 0x10  /* byte: countdown for that state */
#define PANEL_STATE_DURATION 0x5A    /* 90 frames */

/* Give the panels in column panelX the state `state` and restart their state timer.
 * Bit n of rowMask selects row n (rows start at 1; bit 0 is ignored). */
void set_column_panel_states(u32 panelX, u32 rowMask, u32 state) {
    u32 rowsLeft = rowMask >> 1;
    u32 panelY = 1;

    do {
        bool selected = (rowsLeft & 1) != 0;
        rowsLeft >>= 1;

        if (selected) {
            u32 panel = (u32)(uintptr_t)call_battle_getPanelDataPtr_800C6E0(panelX, panelY);
            ST8(panel + PANEL_DATA_STATE, state);
            ST8(panel + PANEL_DATA_STATE_TIMER, PANEL_STATE_DURATION);
            /* the panel update's handler reads r4 (panel X), so pass r4-r7 as the original holds them */
            call_object_updatePanelParameters_battle_setPanelState(panelX, panelY, panelX, panelY, state, rowsLeft);
        }
        panelY++;
    } while (rowsLeft != 0);
}

/* battle_setPanelState(r0 = panel X, r1 = row mask, r2 = panel state); r4-r7 are preserved */
Next battle_setPanelState(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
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

/* Result of countMatchingRun: r0 = run length, r1 = byte shared by the run. */

/* Counts panels in a row from `start` in direction `step` whose first byte
 * matches the start panel's. The panel table stride is 8 bytes per step.
 * The column bound is checked before each cell is read. */
MatchRun count_matching_run(u32 start, u32 step) {
    u32 pos = start;
    u32 cell = (u32)(uintptr_t)call_battle_getPanelEntry_800C8C2(start);
    u8 first_byte = LD8(cell);
    u32 cell_stride = 8 * step;
    u32 count = 1;

    cell += cell_stride;
    while (pos - 1 <= 5 && LD8(cell) == first_byte) {
        count++;
        cell += cell_stride;
        pos += step;
    }

    MatchRun run;
    run.count = count;
    run.shared_byte = first_byte;
    return run;
}

/* countMatchingRun_800C84A(r0 = start, r1 = step) -> r0 = count, r1 = shared byte.
 * r4 and r6 are restored by the original's pop, so they are left untouched. */
Next countMatchingRun_800C84A(void) {
    MatchRun run = count_matching_run(R0, R1);
    R0 = run.count;
    R1 = run.shared_byte;
    RETURN_TO_CALLER();
}

/* ── sub_800C878 ── */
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

typedef struct { u32 r3, r4, r5, r6, r7; } call_object_updatePanelParameters_result;
/* register form: generated wrapper: object_updatePanelParameters has no typed C interface yet */
static inline call_object_updatePanelParameters_result call_object_updatePanelParameters_sub_800C878(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_updatePanelParameters);
    return (call_object_updatePanelParameters_result){ R3, R4, R5, R6, R7 };
}

/* Mark the 8-byte slots selected by the bits of (mask >> 1) at A_unk_2034010.
 * For each selected slot: byte +1 = 1, halfword +6 = 0, byte +0 = value.
 * Returns the slot pointer the original leaves in r6 (one step past the last slot). */
static u32 mark_slots(u32 mask, u32 value) {
    u32 slot = A_unk_2034010;
    for (u32 bits = mask >> 1; bits != 0; bits >>= 1) {
        slot += 8;
        if (bits & 1) {
            ST8(slot + 1, 1);
            ST16(slot + 6, 0);
            ST8(slot, value);
        }
    }
    return slot + 8;
}

/* For every panel (row 0..4, column 0..7): copy the panel's entry byte into its
 * data block and refresh the panel parameters. The loop counters and slot pointer
 * follow the values returned by object_updatePanelParameters, as the original does. */
static void update_panel_grid(u32 mask, u32 value) {
    u32 slot = mark_slots(mask, value);
    u32 row = 0;
    while (row < 5) {
        u32 col = 0;
        while (col < 8) {
            u32 panel = (u32)(uintptr_t)call_battle_getPanelDataPtr_800C6E0_sub_800C878(col, row);
            u32 entry = (u32)(uintptr_t)call_battle_getPanelEntry_800C8C2_sub_800C878(col);
            ST8(panel + 4, LD8(entry));
            call_object_updatePanelParameters_result r =
                call_object_updatePanelParameters_sub_800C878(col, row, col, row, slot, panel);
            col = r.r4 + 1;
            row = r.r5;
            slot = r.r6;
        }
        row = row + 1;
    }
}

/* sub_800C878(r0 = slot mask, r1 = value)
 * The callees clobber r4-r7, but the original pushes and pops them, so save
 * the entry values here and restore them before returning. */
Next sub_800C878(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_panel_grid(R0, R1);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_sub_800C918_result;
void update_all_panel_parameters_via_address(void);
/* register form: generated wrapper: battle_updateAllPanelParams_800C918 runs its typed function update_all_panel_parameters_via_address directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_800C918_result call_sub_800C918(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    update_all_panel_parameters_via_address();
    return (call_sub_800C918_result){ R5, R6, R7 };
}

/* battle_initRefreshPanelParams_800C8F0: forwards to battle_updateAllPanelParams_800C918. Its results (r5-r7) are left in the
 * registers by the callee's wrapper, so nothing else needs to be written here. */
static void forward_to_sub_800C918(u32 state_ptr, u32 arg) {
    call_sub_800C918(state_ptr, arg);
}

/* battle_initRefreshPanelParams_800C8F0(r6 = state pointer, r7 = argument, r10 = context) -> r5 r6 r7 */
Next battle_initRefreshPanelParams_800C8F0(void) {
    forward_to_sub_800C918(R6, R7);
    RETURN_TO_CALLER();
}

/* ── object_getPanelParameters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panelData;   /* panel data pointer, NULL if the object has none */
    u32 extraOut;           /* the extra argument, passed back unchanged */
    u32 extraWord2;         /* not used by this part */
    u32 extraWord3;         /* not used by this part */
    bool carry;
    bool overflow;
} call_object_getPanelDataOffset_result_object_getPanelParameters;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_getPanelParameters call_object_getPanelDataOffset_object_getPanelParameters(u32 object, u32 extra) {
    R0 = object;
    R1 = extra;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_getPanelParameters){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the panel lookup: the flags word, and the extra value handed back unchanged. */

/* Looks up the panel data of the object. The flags word is 0 if the object has no panel data. */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra) {
    call_object_getPanelDataOffset_result_object_getPanelParameters found =
        call_object_getPanelDataOffset_object_getPanelParameters(object, extra);
    PanelLookup_object_getPanelParameters lookup;
    lookup.extra = found.extraOut;
    if (found.panelData == NULL) {
        lookup.flags = 0;
    } else {
        lookup.flags = found.panelData->Flags;
    }
    return lookup;
}

/* object_getPanelParameters: returns the flags word of the object's panel data,
 * or 0 if the object has no panel data. */
u32 get_panel_parameters(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* object_getPanelParameters(r0 = object, r1 = extra) -> r0, r1 */
Next object_getPanelParameters(void) {
    PanelLookup_object_getPanelParameters found = find_panel_parameters(R0, R1);
    R0 = found.flags;
    R1 = found.extra;
    RETURN_TO_CALLER();
}

/* ── object_getPanelDataOffset ── */
/* object_getPanelDataOffset: 0800C90A-0800C918 THUMB, bn6f object.s:2252
 *
 * Pure interworking trampoline: it saves lr on the stack, loads the Thumb
 * entry address of the real implementation (the word stored at off_800C914,
 * i.e. _object_getPanelDataOffset+1) into r2, points lr at the instruction
 * after the bx with "mov lr, pc", and branches there. When the callee
 * returns into the trampoline, "pop {pc}" returns straight to the
 * trampoline's own caller. The net effect is a tail call: the caller
 * receives whatever the callee leaves behind in r0-r3, the C/V flags and
 * lr, so no result has to be copied back explicitly. */

/* register form: the original reaches the callee through its code address
 * (ldr r2, =target; mov lr, pc; bx r2), not through a named function, so
 * this helper must drive the guest call itself. r2 is loaded with the same
 * branch target the original puts there (the callee sees that value on
 * entry), and every register and flag the callee leaves behind is the
 * trampoline's result, so the helper touches nothing after the call. */
static void tail_call_object_getPanelDataOffset(u32 arg0, u32 arg1) {
    R0 = arg0;
    R1 = arg1;
    R2 = A__object_getPanelDataOffset + 1; /* Thumb entry word from off_800C914 */
    GUEST_CALL_ADDR(A__object_getPanelDataOffset + 1);
}

/* Typed body: pass the caller's two arguments on to the real routine.
 * All outputs (r0-r3, C/V, lr) are produced by the callee's call itself and
 * stay in place, so there is nothing to return. */
static void object_getPanelDataOffset_body(u32 arg0, u32 arg1) {
    tail_call_object_getPanelDataOffset(arg0, arg1);
}

Next object_getPanelDataOffset(void) {
    object_getPanelDataOffset_body(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_updateAllPanelParams_800C918 ── */
/* battle_updateAllPanelParams_800C918: 0800C918-0800C928 THUMB, bn6f object.s:2318
 * Recomputes the parameters of every battle panel by calling
 * object_updateAllPanelParameters through a code-address literal
 * (Thumb entry, so +1), then returns to the caller.
 * No value is passed in or out.
 *
 * Register-free status: NOT fully achieved. The only operation is a call through
 * a guest code address, which C cannot make without a register-level call, so
 * update_all_panel_parameters_via_address keeps its register form note. The
 * address computation is split into a typed function so the part has a typed
 * function with real logic. */

/* Thumb entry point of the panel-update routine (bit 0 set selects Thumb). */
static u32 panel_update_thumb_entry(void) {
    return A_object_updateAllPanelParameters + 1;
}

/* register form: the panel update is reached only through a guest code address
 * (mov lr, pc; bx rN). C has no way to make that call without GUEST_CALL_ADDR,
 * so this function cannot be made register-free. */
void update_all_panel_parameters_via_address(void) {
    u32 target = panel_update_thumb_entry();
    GUEST_CALL_ADDR(target);
}

/* battle_updateAllPanelParams_800C918() -> nothing. Clobbers: nz c v r0 r1 r2 r3 lr. */
Next battle_updateAllPanelParams_800C918(void) {
    update_all_panel_parameters_via_address();
    RETURN_TO_CALLER();
}

/* ── object_updatePanelParameters ── */
/* Run the main panel-update routine, reached through its code address.
 * r2 holds the target address at the call, as in the original; r2 and r3 are
 * then left however the routine leaves them. */
static void call_panel_update_routine(u32 panel_x, u32 panel_y) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = panel_x;
    R1 = panel_y;
    R2 = A__object_updatePanelParameters + 1;
    GUEST_CALL_ADDR(A__object_updatePanelParameters + 1);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_crackPanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_crackPanel call_object_getPanelDataOffset_object_crackPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_crackPanel){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PANEL_TYPE_BROKEN = 1,
    PANEL_TYPE_CRACKED = 3,
};

#define PANEL_FLAG_SOLID          0x10u        /* panel has a floor that can be damaged */
#define PANEL_FLAG_CRACKED        0x40u
#define PANEL_FLAGS_OCCUPIED      0x0F880080u  /* any of these keeps a cracked panel from breaking */
#define PANEL_FLAGS_CRACK_CLEAR   0x3F0Fu      /* replaced when a panel cracks */
#define PANEL_FLAGS_BREAK_CLEAR   0x3F5Fu      /* replaced when a panel breaks (incl. solid, cracked) */
#define SOUND_PANEL_CRACK         0x97


/* Store the panel's new flags and type, then play the cracking sound. */
static CrackPanelResult set_damaged_panel(PanelData *panel, u32 flags, u32 type) {
    panel->Flags = flags;
    panel->Type = type;
    panel->Animation = type;

    call_PlaySoundEffect_result sound = call_PlaySoundEffect(SOUND_PANEL_CRACK, type);

    /* the original still has the new flags in r1 after the sound call */
    return (CrackPanelResult){ 1, flags, sound.r2 };
}

/* Damage the panel at (x, y): a solid panel becomes cracked, and a cracked panel
 * with nothing on it breaks. */
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y) {
    call_object_getPanelDataOffset_result_object_crackPanel lookup = call_object_getPanelDataOffset_object_crackPanel(x, y);
    PanelData *panel = lookup.r0;
    if (panel == 0)
        return (CrackPanelResult){ 0, lookup.r1, lookup.r2 };

    u32 flags = panel->Flags;
    if (!(flags & PANEL_FLAG_SOLID))
        return (CrackPanelResult){ 0, flags, PANEL_FLAG_SOLID };

    if (!(flags & PANEL_FLAG_CRACKED)) {
        u32 cracked = ((flags | PANEL_FLAG_CRACKED) & ~PANEL_FLAGS_CRACK_CLEAR) + PANEL_TYPE_CRACKED;
        return set_damaged_panel(panel, cracked, PANEL_TYPE_CRACKED);
    }

    if (flags & PANEL_FLAGS_OCCUPIED)
        return (CrackPanelResult){ 0, flags, PANEL_FLAGS_OCCUPIED };

    u32 broken = (flags & ~PANEL_FLAGS_BREAK_CLEAR) + PANEL_TYPE_BROKEN;
    return set_damaged_panel(panel, broken, PANEL_TYPE_BROKEN);
}

/* object_crackPanel(r0 = panel x, r1 = panel y) -> r0 = changed */
Next object_crackPanel(void) {
    CrackPanelResult result = crack_panel_object_crackPanel(R0, R1);
    R0 = result.changed;
    R1 = result.r1;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── object_crackPanelDup1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_crackPanelDup1;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_crackPanelDup1 call_object_getPanelDataOffset_object_crackPanelDup1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_crackPanelDup1){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_object_crackPanelDup1;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_crackPanelDup1 call_PlaySoundEffect_object_crackPanelDup1(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_crackPanelDup1){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_FLAG_SOLID_object_crackPanelDup1      0x10
#define PANEL_FLAG_CRACKED_object_crackPanelDup1    0x40
#define PANEL_FLAGS_OCCUPIED_object_crackPanelDup1  0x0F880080   /* any of these keeps a cracked panel from breaking */
#define PANEL_CRACK_CLEAR_object_crackPanelDup1     0x3F0F       /* flag bits replaced when a panel cracks */
#define PANEL_BREAK_CLEAR_object_crackPanelDup1     0x3F5F       /* flag bits replaced when a panel breaks */
#define PANEL_TYPE_BROKEN_object_crackPanelDup1     1
#define PANEL_TYPE_CRACKED_object_crackPanelDup1    3
#define SOUND_PANEL_CRACK_object_crackPanelDup1     0x97

/* changed is the result in r0; r1 and r2 are what the original leaves in those registers. */

/* Store the panel's new flags and type, then play the cracking sound.
 * The new flags and type are what remain in r1 and r2 afterwards. */
static CrackPanelResult_object_crackPanelDup1 change_panel(PanelData *panel, u32 flags, u32 type) {
    panel->Flags = flags;
    panel->Type = type;
    panel->Animation = type;

    call_PlaySoundEffect_object_crackPanelDup1(SOUND_PANEL_CRACK_object_crackPanelDup1, type);
    return (CrackPanelResult_object_crackPanelDup1){ 1, flags, type };
}

/* Damage the panel at (x, y): a solid panel becomes cracked, and a cracked
 * panel with nothing on it becomes broken. */
CrackPanelResult_object_crackPanelDup1 crack_panel_object_crackPanelDup1(u32 x, u32 y) {
    call_object_getPanelDataOffset_result_object_crackPanelDup1 lookup = call_object_getPanelDataOffset_object_crackPanelDup1(x, y);
    PanelData *panel = lookup.r0;
    if (panel == 0)
        return (CrackPanelResult_object_crackPanelDup1){ 0, lookup.r1, lookup.r2 };

    u32 flags = panel->Flags;
    if (!(flags & PANEL_FLAG_SOLID_object_crackPanelDup1))
        return (CrackPanelResult_object_crackPanelDup1){ 0, flags, PANEL_FLAG_SOLID_object_crackPanelDup1 };

    if (!(flags & PANEL_FLAG_CRACKED_object_crackPanelDup1)) {
        u32 crackedFlags = ((flags | PANEL_FLAG_CRACKED_object_crackPanelDup1) & ~PANEL_CRACK_CLEAR_object_crackPanelDup1) + PANEL_TYPE_CRACKED_object_crackPanelDup1;
        return change_panel(panel, crackedFlags, PANEL_TYPE_CRACKED_object_crackPanelDup1);
    }

    if (flags & PANEL_FLAGS_OCCUPIED_object_crackPanelDup1)
        return (CrackPanelResult_object_crackPanelDup1){ 0, flags, PANEL_FLAGS_OCCUPIED_object_crackPanelDup1 };

    u32 brokenFlags = (flags & ~PANEL_BREAK_CLEAR_object_crackPanelDup1) + PANEL_TYPE_BROKEN_object_crackPanelDup1;
    return change_panel(panel, brokenFlags, PANEL_TYPE_BROKEN_object_crackPanelDup1);
}

/* object_crackPanelDup1(r0 = panel x, r1 = panel y) -> r0 = 1 if the panel changed, else 0 */
Next object_crackPanelDup1(void) {
    CrackPanelResult_object_crackPanelDup1 result = crack_panel_object_crackPanelDup1(R0, R1);
    R0 = result.changed;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_breakPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_breakPanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_breakPanel call_object_getPanelDataOffset_object_breakPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_breakPanel){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_object_breakPanel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

/* object_breakPanel(r0 = panel object, r1 = panel index) -> r0
 * Breaks a panel if it is breakable and not locked. Returns 1 on success, 0 otherwise.
 * r2 is returned as the original leaves it on each path. */

#define PANEL_FLAG_BREAKABLE   0x10u
#define PANEL_FLAG_BLOCK_MASK  0xF880080u   /* any of these bits blocks breaking */
#define PANEL_FLAG_RESET_MASK  0x3F5Fu      /* state bits cleared on a break */
#define PANEL_TYPE_BROKEN_object_breakPanel      1u
#define SFX_PANEL_BREAK_object_breakPanel        0x97u


PanelBreakResult break_panel_object_breakPanel(u32 arg0, u32 arg1) {
    call_object_getPanelDataOffset_result_object_breakPanel lookup = call_object_getPanelDataOffset_object_breakPanel(arg0, arg1);
    PanelData *panel = lookup.r0;

    /* No panel data: fail. r2 is whatever the lookup left behind. */
    if (panel == 0)
        return (PanelBreakResult){ 0, lookup.r2 };

    u32 flags = panel->Flags;

    /* Panel is not breakable: fail, with r2 holding the tested mask. */
    if ((flags & PANEL_FLAG_BREAKABLE) == 0)
        return (PanelBreakResult){ 0, PANEL_FLAG_BREAKABLE };

    /* Panel is locked: fail, with r2 holding the blocking mask. */
    if ((flags & PANEL_FLAG_BLOCK_MASK) != 0)
        return (PanelBreakResult){ 0, PANEL_FLAG_BLOCK_MASK };

    /* Clear the state bits, bump the flags value, and mark the panel as broken. */
    flags = (flags & ~PANEL_FLAG_RESET_MASK) + 1;
    panel->Flags = flags;
    panel->Type = PANEL_TYPE_BROKEN_object_breakPanel;
    panel->Animation = PANEL_TYPE_BROKEN_object_breakPanel;

    /* Play the break sound. Its r2 is what the sound routine left behind. */
    u32 sfx = call_PlaySoundEffect_object_breakPanel(SFX_PANEL_BREAK_object_breakPanel, PANEL_TYPE_BROKEN_object_breakPanel);
    return (PanelBreakResult){ 1, sfx };
}

/* Thin adapter. The flags are not set here: nz is clobbered, and c/v are left
 * by the last callee wrapper, as in the original. */
Next object_breakPanel(void) {
    PanelBreakResult result = break_panel_object_breakPanel(R0, R1);
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── object_breakPanel_dup1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r3; } call_object_getPanelDataOffset_result_object_breakPanel_dup1;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_breakPanel_dup1 call_object_getPanelDataOffset_object_breakPanel_dup1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_breakPanel_dup1){ G(PanelData, R0), R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_breakPanel_dup1;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_breakPanel_dup1 call_PlaySoundEffect_object_breakPanel_dup1(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_breakPanel_dup1){ R3, R4, R5, R6, R7, R10 };
}

/* object_breakPanel_dup1 (0800CA34): break the panel found by object_getPanelDataOffset.
 * Returns 1 if the panel was broken (normal path), 0 otherwise. The original leaves
 * r0 holding this result, so the adapter writes it back. */

#define PANEL_ACTIVE_FLAG      0x10u
#define PANEL_BLOCK_FLAGS      0xF080080u
#define PANEL_CLEAR_MASK_NORM  0x3F5Fu
#define PANEL_CLEAR_MASK_BLOCK 0x3F0Fu
#define PANEL_BLOCK_BIT        0x40u
#define PANEL_BREAK_SOUND      0x97u

static u32 break_panel_object_breakPanel_dup1(u32 object, u32 panelKey) {
    PanelData *panel = call_object_getPanelDataOffset_object_breakPanel_dup1(object, panelKey).r0;
    if (panel == 0)
        return 0;

    u32 flags = panel->Flags;
    if ((flags & PANEL_ACTIVE_FLAG) == 0)
        return 0;

    if ((flags & PANEL_BLOCK_FLAGS) == 0) {
        /* Plain break: clear the state bits, advance the counter, play the break sound. */
        flags = (flags & ~PANEL_CLEAR_MASK_NORM) + 1;
        panel->Flags = flags;
        panel->Type = 1;
        panel->Animation = 1;
        call_PlaySoundEffect_object_breakPanel_dup1(PANEL_BREAK_SOUND, 1);
        return 1;
    }

    /* Blocked variant: set the block bit, clear the other state bits, advance by 3. */
    flags = ((flags | PANEL_BLOCK_BIT) & ~PANEL_CLEAR_MASK_BLOCK) + 3;
    panel->Flags = flags;
    panel->Type = 3;
    panel->Animation = 3;
    call_PlaySoundEffect_object_breakPanel_dup1(PANEL_BREAK_SOUND, 3);
    return 0;
}

Next object_breakPanel_dup1(void) {
    R0 = break_panel_object_breakPanel_dup1(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_breakPanel_dup2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_breakPanel_dup2;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_breakPanel_dup2 call_object_getPanelDataOffset_object_breakPanel_dup2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_breakPanel_dup2){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_object_breakPanel_dup2;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_breakPanel_dup2 call_PlaySoundEffect_object_breakPanel_dup2(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_breakPanel_dup2){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_FLAG_SOLID_object_breakPanel_dup2      0x10        /* panel has a floor that can be broken */
#define PANEL_FLAG_CRACKED_object_breakPanel_dup2    0x40
#define PANEL_OCCUPIED_MASK   0x0F880080  /* something is on the panel, so it can't become a hole */
#define PANEL_BREAK_CLEAR     0x3F5F      /* flag bits replaced when the panel breaks */
#define PANEL_CRACK_CLEAR     0x3F0F      /* flag bits replaced when the panel only cracks */
#define PANEL_TYPE_BROKEN_object_breakPanel_dup2     1
#define PANEL_TYPE_CRACKED_object_breakPanel_dup2    3
#define SOUND_PANEL_BREAK     0x97

/* register form: callers read r1/r2 afterwards, and r1 must already hold the panel flags
 * when PlaySoundEffect is called (its wrapper does not take r1).
 *
 * Break the panel at (panel_x, panel_y). An occupied panel is only cracked.
 * Returns 1 if the panel was changed, 0 if there is no solid panel there. */
static u32 break_panel(u32 panel_x, u32 panel_y) {
    PanelData *panel = call_object_getPanelDataOffset_object_breakPanel_dup2(panel_x, panel_y).r0;
    if (panel == 0)
        return 0;

    u32 flags = LD32((u32)(uintptr_t)panel + oPanelData_Flags);
    if (!(flags & PANEL_FLAG_SOLID_object_breakPanel_dup2)) {
        R1 = flags;
        R2 = PANEL_FLAG_SOLID_object_breakPanel_dup2;
        return 0;
    }

    u32 type;
    if (flags & PANEL_OCCUPIED_MASK) {
        type = PANEL_TYPE_CRACKED_object_breakPanel_dup2;
        flags = ((flags | PANEL_FLAG_CRACKED_object_breakPanel_dup2) & ~PANEL_CRACK_CLEAR) + type;
    } else {
        type = PANEL_TYPE_BROKEN_object_breakPanel_dup2;
        flags = (flags & ~PANEL_BREAK_CLEAR) + type;
    }

    /* the low bits of the flags word mirror the panel type */
    ST32((u32)(uintptr_t)panel + oPanelData_Flags, flags);
    ST8((u32)(uintptr_t)panel + oPanelData_Type, type);
    ST8((u32)(uintptr_t)panel + oPanelData_Animation, type);

    R1 = flags;
    call_PlaySoundEffect_object_breakPanel_dup2(SOUND_PANEL_BREAK, type);
    return 1;
}

/* object_breakPanel_dup2(r0 = panel x, r1 = panel y) */
Next object_breakPanel_dup2(void) {
    R0 = break_panel(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_breakPanel_dup3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_breakPanel_dup3;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_breakPanel_dup3 call_object_getPanelDataOffset_object_breakPanel_dup3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_breakPanel_dup3){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { u32 sound_param; bool c; bool v; } call_PlaySoundEffect_result_object_breakPanel_dup3;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_breakPanel_dup3 call_PlaySoundEffect_object_breakPanel_dup3(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_breakPanel_dup3){ sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

#define PANEL_FLAG_SOLID_object_breakPanel_dup3      0x10        /* panel can be broken or cracked */
#define PANEL_FLAGS_OCCUPIED_object_breakPanel_dup3  0x0F880080  /* something is on the panel */
#define PANEL_TYPE_BROKEN_object_breakPanel_dup3     1
#define PANEL_TYPE_CRACKED_object_breakPanel_dup3    3
#define SFX_PANEL_BREAK       0x97

typedef struct {
    u32 changed;  /* 1 if the panel was broken or cracked, else 0 */
    u32 r1;       /* leftover r1 and r2, which callers can see */
    u32 r2;
    u32 flag_a;   /* flag_a + flag_b == changed, with the C and V the original leaves */
    u32 flag_b;
} BreakPanelResult;

/* Pick addends that give the result `changed` and the wanted carry and overflow.
 * (Overflow without carry cannot occur with a result of 0 or 1.) */
static void set_exit_flag_operands(BreakPanelResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flag_a = 0x80000000u;
        result->flag_b = 0x80000000u + result->changed;
    } else if (carry) {
        result->flag_a = 0xFFFFFFFFu;
        result->flag_b = result->changed + 1;
    } else {
        result->flag_a = result->changed;
        result->flag_b = 0;
    }
}

/* Break the panel at (x, y). A panel with something on it is only cracked. */
static BreakPanelResult break_or_crack_panel(u32 x, u32 y) {
    BreakPanelResult result;
    call_object_getPanelDataOffset_result_object_breakPanel_dup3 lookup = call_object_getPanelDataOffset_object_breakPanel_dup3(x, y);
    PanelData *panel = lookup.r0;
    u32 flags, type;

    result.changed = 0;
    result.r1 = lookup.r1;
    result.r2 = lookup.r2;
    set_exit_flag_operands(&result, lookup.c, lookup.v);
    if (panel == 0)
        return result;

    flags = panel->Flags;
    if (!(flags & PANEL_FLAG_SOLID_object_breakPanel_dup3)) {
        result.r1 = flags;
        result.r2 = PANEL_FLAG_SOLID_object_breakPanel_dup3;
        return result;
    }

    if (flags & PANEL_FLAGS_OCCUPIED_object_breakPanel_dup3) {
        flags = ((flags | 0x40) & ~0x3F0F) + PANEL_TYPE_CRACKED_object_breakPanel_dup3;
        type = PANEL_TYPE_CRACKED_object_breakPanel_dup3;
    } else {
        flags = (flags & ~0x3F5F) + PANEL_TYPE_BROKEN_object_breakPanel_dup3;
        type = PANEL_TYPE_BROKEN_object_breakPanel_dup3;
    }
    panel->Flags = flags;
    panel->Type = type;
    panel->Animation = type;

    call_PlaySoundEffect_result_object_breakPanel_dup3 sound = call_PlaySoundEffect_object_breakPanel_dup3(SFX_PANEL_BREAK, type);
    result.changed = 1;
    result.r1 = flags;      /* PlaySoundEffect preserves r1: the new panel flags remain */
    result.r2 = sound.sound_param;
    set_exit_flag_operands(&result, sound.c, sound.v);
    return result;
}

/* object_breakPanel_dup3(r0 = panel x, r1 = panel y) -> r0 = 1 if broken or cracked */
Next object_breakPanel_dup3(void) {
    BreakPanelResult result = break_or_crack_panel(R0, R1);
    R0 = result.changed;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    RETURN_TO_CALLER();
}

/* ── object_breakPanelLoud ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; } call_object_getPanelDataOffset_result_object_breakPanelLoud;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_breakPanelLoud call_object_getPanelDataOffset_object_breakPanelLoud(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_breakPanelLoud){ G(PanelData, R0), R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_breakPanelLoud;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_breakPanelLoud call_PlaySoundEffect_object_breakPanelLoud(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_breakPanelLoud){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Object constants and panel flag bits for object_breakPanelLoud. */
#define PANEL_FLAG_BREAK_READY   0x10u        /* panel must be breakable to break */
#define PANEL_FLAG_HEAVY_BLOCK   0x0F880080u  /* any of these bits selects the heavy break */
#define PANEL_FLAG_HEAVY_SET     0x40u        /* marks a heavy break in the flags */
#define PANEL_LIGHT_CLEAR_MASK   0x3F5Fu      /* bits cleared by a light break */
#define PANEL_HEAVY_CLEAR_MASK   0x3F0Fu      /* bits cleared by a heavy break */
#define PANEL_LIGHT_BREAK_STATE  1u           /* Type/Animation value and flags counter, light */
#define PANEL_HEAVY_BREAK_STATE  3u           /* Type/Animation value and flags counter, heavy */
#define SOUND_PANEL_BREAK_object_breakPanelLoud        0xDAu        /* sound effect id for a panel break */

typedef struct {
    u32 r0;   /* return value: 1 if the panel broke, 0 otherwise */
    u32 r1;
    u32 r2;
} BreakPanelResult_object_breakPanelLoud;

/* Break the panel at the given object if it is breakable.
 * Paths that do not break a panel keep the values the callees left in r1/r2.
 * On the breaking path, PlaySoundEffect leaves r1 holding the new flags the
 * original computed just before the call, and r2 holds what the sound call returned. */
static BreakPanelResult_object_breakPanelLoud break_panel_loud(u32 arg0, u32 arg1) {
    BreakPanelResult_object_breakPanelLoud res;
    call_object_getPanelDataOffset_result_object_breakPanelLoud pd = call_object_getPanelDataOffset_object_breakPanelLoud(arg0, arg1);
    PanelData *panel = pd.r0;
    u32 flags;
    u32 new_flags;
    u32 state;
    call_PlaySoundEffect_result_object_breakPanelLoud snd;

    /* Default: no panel, so return 0 and keep the callee's r1/r2. */
    res.r0 = 0;
    res.r1 = pd.r1;
    res.r2 = pd.r2;

    if (panel == 0)
        return res;

    flags = panel->Flags;
    if ((flags & PANEL_FLAG_BREAK_READY) == 0) {
        res.r1 = flags;
        res.r2 = PANEL_FLAG_BREAK_READY;
        return res;
    }

    /* Pick the heavy or light break and compute the new flags. */
    if ((flags & PANEL_FLAG_HEAVY_BLOCK) != 0) {
        new_flags = ((flags | PANEL_FLAG_HEAVY_SET) & ~PANEL_HEAVY_CLEAR_MASK)
                    + PANEL_HEAVY_BREAK_STATE;
        state = PANEL_HEAVY_BREAK_STATE;
    } else {
        new_flags = (flags & ~PANEL_LIGHT_CLEAR_MASK) + PANEL_LIGHT_BREAK_STATE;
        state = PANEL_LIGHT_BREAK_STATE;
    }

    panel->Flags = new_flags;
    panel->Type = state;
    panel->Animation = state;

    snd = call_PlaySoundEffect_object_breakPanelLoud(SOUND_PANEL_BREAK_object_breakPanelLoud, state);
    res.r0 = 1;
    res.r1 = new_flags;   /* r1 stays as the new flags across the sound call */
    res.r2 = snd.r2;
    return res;
}

/* object_breakPanelLoud(r0, r1) -> r0, r1, r2 */
Next object_breakPanelLoud(void) {
    BreakPanelResult_object_breakPanelLoud res = break_panel_loud(R0, R1);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── object_panel_setPoison ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_panel_setPoison;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_panel_setPoison call_object_getPanelDataOffset_object_panel_setPoison(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_panel_setPoison){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_object_panel_setPoison;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_panel_setPoison call_PlaySoundEffect_object_panel_setPoison(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_panel_setPoison){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define POISON_PANEL_DATA_TYPE          0x02  /* panel's current type */
#define POISON_PANEL_DATA_TYPE_COPY     0x06  /* second copy of the type, written together with it */
#define POISON_PANEL_DATA_FLAGS         0x14

#define POISON_PANEL_FLAG_CHANGEABLE    0x10    /* panel must have this to be turned to poison */
#define POISON_PANEL_FLAGS_CLEARED      0x3F5F  /* flag bits belonging to the old panel type */
#define POISON_PANEL_FLAGS_SET          0x114   /* flag bits of a poison panel */
#define POISON_PANEL_TYPE               4
#define POISON_PANEL_SOUND              0x90

typedef struct {
    u32 changed;  /* 1 if the panel became poison, else 0 */
    u32 r1, r2;   /* values left in r1/r2, which differ per path */
} SetPoisonResult;

/* Turn the panel at (panelX, panelY) into a poison panel, with its sound effect.
 * Does nothing if there is no panel there or it cannot be changed. */
static SetPoisonResult set_panel_poison(u32 panelX, u32 panelY) {
    call_object_getPanelDataOffset_result_object_panel_setPoison lookup = call_object_getPanelDataOffset_object_panel_setPoison(panelX, panelY);
    u32 panel = lookup.r0;
    if (panel == 0)
        return (SetPoisonResult){ 0, lookup.r1, lookup.r2 };

    u32 flags = LD32(panel + POISON_PANEL_DATA_FLAGS);
    if (!(flags & POISON_PANEL_FLAG_CHANGEABLE))
        return (SetPoisonResult){ 0, flags, POISON_PANEL_FLAG_CHANGEABLE };

    flags = (flags & ~(u32)POISON_PANEL_FLAGS_CLEARED) | POISON_PANEL_FLAGS_SET;
    ST32(panel + POISON_PANEL_DATA_FLAGS, flags);
    ST8(panel + POISON_PANEL_DATA_TYPE, POISON_PANEL_TYPE);
    ST8(panel + POISON_PANEL_DATA_TYPE_COPY, POISON_PANEL_TYPE);

    /* the sound call leaves r1 alone, so the new flags stay in it */
    call_PlaySoundEffect_result_object_panel_setPoison sound = call_PlaySoundEffect_object_panel_setPoison(POISON_PANEL_SOUND, POISON_PANEL_TYPE);
    return (SetPoisonResult){ 1, flags, sound.r2 };
}

/* object_panel_setPoison(r0 = panel X, r1 = panel Y) -> r0 = changed, N/Z from r0 */
Next object_panel_setPoison(void) {
    SetPoisonResult result = set_panel_poison(R0, R1);
    R0 = result.changed;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_highlightPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_object_isValidPanel_result_object_highlightPanel;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_highlightPanel call_object_isValidPanel_object_highlightPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_highlightPanel){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { PanelData *r0; u32 r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_highlightPanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_highlightPanel call_object_getPanelDataOffset_object_highlightPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_highlightPanel){ G(PanelData, R0), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of object_highlightPanel. nzSource feeds SET_FLAGS_NZ in the adapter:
 * 0 when the panel was invalid (Z set, N clear), 1 when it was highlighted (Z and N clear). */

/* Mark a panel as highlighted if it is valid. The original restores r0/r1 on the
 * invalid path, so the arguments are returned unchanged there. C and V and the
 * remaining registers are left by the wrapper calls. */
highlight_result highlight_panel(u32 panel, u32 arg1) {
    highlight_result res;
    call_object_isValidPanel_result_object_highlightPanel valid = call_object_isValidPanel_object_highlightPanel(panel, arg1);

    if (valid.z) {
        /* Invalid panel: nothing to do. */
        res.r0 = panel;
        res.r1 = arg1;
        res.nzSource = 0;
        return res;
    }

    call_object_getPanelDataOffset_result_object_highlightPanel data = call_object_getPanelDataOffset_object_highlightPanel(panel, arg1);
    data.r0->HighlightState = 1;

    res.r0 = (u32)(uintptr_t)data.r0;
    res.r1 = 1;
    res.nzSource = 1;
    return res;
}

/* object_highlightPanel(r0 = panel, r1 = arg1) -> r0, r1, flags */
Next object_highlightPanel(void) {
    highlight_result res = highlight_panel(R0, R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_NZ(res.nzSource);
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelBlue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_object_isValidPanel_result_object_highlightPanelBlue;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_highlightPanelBlue call_object_isValidPanel_object_highlightPanelBlue(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_highlightPanelBlue){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { PanelData *r0; u32 r2, r3; } call_object_getPanelDataOffset_result_object_highlightPanelBlue;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_highlightPanelBlue call_object_getPanelDataOffset_object_highlightPanelBlue(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_highlightPanelBlue){ G(PanelData, R0), R2, R3 };
}

/* object_highlightPanelBlue: 0800CBEE-0800CC0A THUMB, bn6f object.s:2779.
 * Turns a valid panel's highlight state blue (2) unless it is already 1.
 * Returns the panel's resulting highlight state, or `slot` unchanged if the
 * panel is invalid (the original restores r1 from the stack on that path). */
static u32 highlight_panel_blue(u32 panel, u32 slot) {
    if (call_object_isValidPanel_object_highlightPanelBlue(panel, slot).z)
        return slot;

    PanelData *panelData = call_object_getPanelDataOffset_object_highlightPanelBlue(panel, slot).r0;
    u32 highlightState = panelData->HighlightState;
    if (highlightState == 1)
        return highlightState;

    panelData->HighlightState = 2;
    return 2;
}

/* object_highlightPanelBlue(r0 = panel, r1 = slot) -> r1 */
Next object_highlightPanelBlue(void) {
    R1 = highlight_panel_blue(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_setPanelType ── */
/* object_setPanelType: 0800CC0A-0800CC14 THUMB, bn6f object.s:2754.
 * A trampoline: calls the real routine _object_setPanelType through a code
 * pointer (Thumb address + 1), then returns to the caller. The callee's
 * registers and flags (c, v, r1-r3, r5-r7) are left as the callee returns them.
 * r4-r6 are restored to their entry values, as the original's pop does. */

/* Call the routine at _object_setPanelType with the current registers as its inputs. */
static void call_object_setPanelType_routine(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(A__object_setPanelType + 1);
}

/* inputs: r0 r1 r2 r7 r10 lr; outputs: c v r1 r2 r3 r4 r5 r6 r7 */
Next object_setPanelType(void) {
    /* register form: the original's push/pop restores r4-r6 to their entry values */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    call_object_setPanelType_routine();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_setPanelAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *panel; } call_object_getPanelDataOffset_result_object_setPanelAlliance;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_setPanelAlliance call_object_getPanelDataOffset_object_setPanelAlliance(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_setPanelAlliance){ G(PanelData, R0) };
}

typedef struct { u32 updateValue, updateContext; } call_object_updatePanelParameters_result_object_setPanelAlliance;
/* register form: generated wrapper: object_updatePanelParameters has no typed C interface yet */
static inline call_object_updatePanelParameters_result_object_setPanelAlliance call_object_updatePanelParameters_object_setPanelAlliance(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_updatePanelParameters);
    return (call_object_updatePanelParameters_result_object_setPanelAlliance){ R3, R7 };
}

/* Results of object_setPanelAlliance: the last value and context as the
 * callee leaves them, and three values handed back exactly as they came in
 * (the original restores them from the stack). */
typedef struct {
    u32 lastValue;
    u32 preservedFirst;
    BattleObject *preservedSecond;
    u32 preservedThird;
    u32 context;
} PanelAllianceResult;

/* Sets the alliance of the panel at (object, position). If the panel has a type,
 * stores the new alliance, clears its claim timer, and refreshes the panel's
 * parameters. Otherwise the panel is left untouched. The preserved values are
 * returned as passed in, because the original pops them unchanged. */
static PanelAllianceResult set_panel_alliance(u32 object, u32 position, u32 alliance,
                                              u32 preservedFirst, BattleObject *preservedSecond,
                                              u32 preservedThird, u32 context) {
    PanelAllianceResult result;
    call_object_getPanelDataOffset_result_object_setPanelAlliance lookup =
        call_object_getPanelDataOffset_object_setPanelAlliance(object, position);
    PanelData *panel = lookup.panel;
    u8 panelType = panel->Type;

    /* Empty panel: the last value is the zero type and the context is unchanged. */
    result.lastValue = panelType;
    result.preservedFirst = preservedFirst;
    result.preservedSecond = preservedSecond;
    result.preservedThird = preservedThird;
    result.context = context;
    if (panelType == 0)
        return result;

    panel->Alliance = alliance;
    panel->ClaimTimer = 0;

    /* The callee takes the object, position and alliance again, plus the context. */
    call_object_updatePanelParameters_result_object_setPanelAlliance update =
        call_object_updatePanelParameters_object_setPanelAlliance(object, position, object, position,
                                          alliance, context);
    result.lastValue = update.updateValue;
    result.context = update.updateContext;
    return result;
}

/* object_setPanelAlliance(r0 = object, r1 = position, r2 = alliance, r7) -> r3, r7
 * (r4..r6 are restored to their entry values). */
Next object_setPanelAlliance(void) {
    PanelAllianceResult result =
        set_panel_alliance(R0, R1, R2, R4, G(BattleObject, R5), R6, R7);
    R3 = result.lastValue;
    R4 = result.preservedFirst;
    R5 = (u32)(uintptr_t)result.preservedSecond;
    R6 = result.preservedThird;
    R7 = result.context;
    RETURN_TO_CALLER();
}

/* ── object_setPanelAllianceTimerLong ── */
/* Panel alliance timer table: 8-byte entries, with the long timer as a halfword at +6. */
#define PANEL_TIMER_ENTRY_SIZE   8
#define PANEL_TIMER_LONG_OFFSET  6
#define PANEL_TIMER_LONG_VALUE   0x708

/* Writes the long timer for one panel entry and returns that entry's address. */
u32 set_panel_alliance_timer_long(u32 panel) {
    Rec_unk_2034010 *entry = &unk_2034010[panel];
    entry->unk_06 = PANEL_TIMER_LONG_VALUE;
    return (uintptr_t)entry;
}

/* object_setPanelAllianceTimerLong(r0 = panel) -> r1 = entry address, r2 = 0x708; C and V from the add */
Next object_setPanelAllianceTimerLong(void) {
    u32 entry = set_panel_alliance_timer_long(R0);
    R1 = entry;
    R2 = PANEL_TIMER_LONG_VALUE;
    SET_FLAGS_ADD(R0 * PANEL_TIMER_ENTRY_SIZE, A_unk_2034010);
    RETURN_TO_CALLER();
}

/* ── object_setPanelAllianceTimerShort ── */
/* unk_2034010 holds one 8-byte record per alliance; the halfword at +6 is its panel timer. */
#define ALLIANCE_PANEL_RECORD_SIZE 8
#define ALLIANCE_PANEL_TIMER_OFFSET 6
#define SHORT_PANEL_ALLIANCE_TIMER 1

/* Cut the given alliance's panel timer down to a single tick.
 * Returns the address of that alliance's record. */
static u32 set_panel_alliance_timer_short(u32 alliance) {
    Rec_unk_2034010 *record = &unk_2034010[alliance];
    record->unk_06 = SHORT_PANEL_ALLIANCE_TIMER;
    return (uintptr_t)record;
}

/* object_setPanelAllianceTimerShort(r0 = alliance) -> r1 = record, r2 = timer value */
Next object_setPanelAllianceTimerShort(void) {
    R1 = set_panel_alliance_timer_short(R0);
    R2 = SHORT_PANEL_ALLIANCE_TIMER;
    RETURN_TO_CALLER();
}

/* ── object_setPanelTypeBlink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; } call_object_getPanelDataOffset_result_object_setPanelTypeBlink;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_setPanelTypeBlink call_object_getPanelDataOffset_object_setPanelTypeBlink(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_setPanelTypeBlink){ G(PanelData, R0) };
}

/* Make the panel at (panelX, panelY) blink: set its blink flag, store the blink parameter and
 * the secondary panel type used for the blink.
 * Returns the address of the panel's data. */
u32 set_panel_type_blink(u32 panelX, u32 panelY, u8 blinkParam, u8 secondaryPanelType) {
    PanelData *panelData = call_object_getPanelDataOffset_object_setPanelTypeBlink(panelX, panelY).r0;

    panelData->TypeBlinkFlag = 1;
    panelData->BlinkParamA = blinkParam;
    panelData->BlinkPanelTypeSecondary = secondaryPanelType;
    return (u32)(uintptr_t)panelData;
}

/* object_setPanelTypeBlink(r0 = panel x, r1 = panel y, r2 = blink parameter,
 * r3 = secondary panel type) -> r0 = panel data, r1 = 1; r2 and r3 are kept */
Next object_setPanelTypeBlink(void) {
    u32 blinkParam = R2, secondaryPanelType = R3;
    R0 = set_panel_type_blink(R0, R1, blinkParam, secondaryPanelType);
    R1 = 1; /* the blink flag value is left in r1 */
    R2 = blinkParam;
    R3 = secondaryPanelType;
    RETURN_TO_CALLER();
}

/* ── object_isCurrentPanelValid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_isCurrentPanelValid call_object_isValidPanel_object_isCurrentPanelValid(u32 panelX, u32 panelY) {
    R0 = panelX;
    R1 = panelY;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_isCurrentPanelValid){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_isCurrentPanelValid: 0800CC66-0800CC72 THUMB, bn6f object.s:2830.
 * Checks the panel under a battle object by passing its panel X and Y to
 * object_isValidPanel. The callee's Z/N/C/V flags and the link register are
 * left as the callee sets them, so the adapter does not set flags. */

/* Reads the object's panel coordinates and returns object_isValidPanel's
 * results. The callee's flags remain live after the call. */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject) {
    u8 panelX = battleObject->PanelX;
    u8 panelY = battleObject->PanelY;
    return call_object_isValidPanel_object_isCurrentPanelValid(panelX, panelY);
}

/* Battle object in, validity result out (plus flags from object_isValidPanel). */
Next object_isCurrentPanelValid(void) {
    call_object_isValidPanel_result_object_isCurrentPanelValid res = check_current_panel(G(BattleObject, R5));
    R0 = res.resultX;
    R1 = res.resultY;
    RETURN_TO_CALLER();
}

/* ── object_checkPanelParameters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* NOTE: the register-free request cannot be fully met here. The callee
 * object_getPanelParameters has no typed interface that returns its C and V
 * flags, and the forbidden-bit path must reproduce them. The typed signature
 * get_panel_parameters(u32, u32) -> u32 would lose them, so the generated
 * wrapper stays until the callee gets a typed interface that returns them.
 * The callee's second result is returned through PanelCheckResult.panel_aux.
 */
typedef struct {
    u32 flags;          /* status flags word of the panel */
    u32 aux;            /* the callee's second result */
    u32 extra_word_a;   /* the callee leaves these; not read here */
    u32 extra_word_b;
    bool carry;         /* C flag left by the callee */
    bool overflow;      /* V flag left by the callee */
} call_object_getPanelParameters_result_object_checkPanelParameters;

/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_object_checkPanelParameters call_object_getPanelParameters_object_checkPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_object_checkPanelParameters){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_checkPanelParameters: 0800CC86-0800CCA6 THUMB
 *
 * Does the panel at (object, aux) pass the flag test? The panel's flags word
 * must be non-empty, must have none of the wanted-clear bits, and must have
 * all of the wanted-set bits. Returns 1 if it passes, else 0.
 *
 * The final C and V flags depend on the path taken:
 *   - pass:                   CMP of (1, 0)-like operands, so C=1 V=0
 *   - flags empty or forbidden bit set:
 *                             C and V are left over from the callee
 *   - a wanted bit is missing:
 *                             C and V come from CMP(masked, wanted_set)
 * Each path returns the operands of the CMP that yields those C and V,
 * and the adapter applies them before setting N and Z.
 */

/* Operand values used to build a CMP with overflow or a full borrow. */
#define SIGNED_MIN_32 0x80000000u
#define SIGNED_MAX_32 0x7FFFFFFFu
#define ALL_BITS_32   0xFFFFFFFFu

/* Operands of a CMP whose C and V flags equal the given values. */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands;

static CmpOperands cmp_operands_for_cv(bool carry, bool overflow) {
    CmpOperands ops;
    if (carry) {
        if (overflow) {
            ops.lhs = SIGNED_MIN_32; ops.rhs = 1u;      /* C=1, V=1 */
        } else {
            ops.lhs = 1u; ops.rhs = 0u;                  /* C=1, V=0 */
        }
    } else {
        if (overflow) {
            ops.lhs = SIGNED_MAX_32; ops.rhs = ALL_BITS_32;  /* C=0, V=1 */
        } else {
            ops.lhs = 0u; ops.rhs = 1u;                  /* C=0, V=0 */
        }
    }
    return ops;
}


PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux,
                                          u32 wanted_set, u32 wanted_clear) {
    call_object_getPanelParameters_result_object_checkPanelParameters panel =
        call_object_getPanelParameters_object_checkPanelParameters(object, aux);
    PanelCheckResult_object_checkPanelParameters out;
    CmpOperands ops;
    u32 set_bits = panel.flags & wanted_set;

    if (panel.flags == 0 || (panel.flags & wanted_clear) != 0) {
        /* No flags, or a forbidden flag is set: fail. C and V are the callee's. */
        out.result = 0;
        ops = cmp_operands_for_cv(panel.carry, panel.overflow);
    } else if (set_bits != wanted_set) {
        /* A wanted flag is missing: fail. C and V come from the compare. */
        out.result = 0;
        ops.lhs = set_bits;
        ops.rhs = wanted_set;
    } else {
        /* Pass: the final compare was equal, so C=1 and V=0. */
        out.result = 1;
        ops = cmp_operands_for_cv(true, false);
    }

    out.cmp_lhs = ops.lhs;
    out.cmp_rhs = ops.rhs;
    out.panel_aux = panel.aux;
    return out;
}

/* object_checkPanelParameters(object, aux, wanted set, wanted clear) -> result */
Next object_checkPanelParameters(void) {
    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(R0, R1, R2, R3);
    SET_FLAGS_CMP(check.cmp_lhs, check.cmp_rhs);   /* sets C and V (and N, Z) */
    SET_FLAGS_NZ(check.result);                    /* overrides N and Z only */
    R0 = check.result;
    R1 = check.panel_aux;
    RETURN_TO_CALLER();
}

/* ── object_isCurrentPanelSolid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 solidResult, otherOut1, otherOut2, otherOut3; bool zero, negative, carry, overflow; } call_object_isPanelSolid_result_object_isCurrentPanelSolid;
/* register form: generated wrapper: object_isPanelSolid has no typed C interface yet */
static inline call_object_isPanelSolid_result_object_isCurrentPanelSolid call_object_isPanelSolid_object_isCurrentPanelSolid(u32 panelX, u32 panelY) {
    R0 = panelX;
    R1 = panelY;
    GUEST_CALL(object_isPanelSolid);
    return (call_object_isPanelSolid_result_object_isCurrentPanelSolid){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_isCurrentPanelSolid: looks up the battle object's current panel
 * coordinates and asks object_isPanelSolid whether that panel is solid.
 * The callee leaves its result in r0-r3 and the flags, so nothing is returned here. */
static void check_current_panel_solid(BattleObject *obj) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    call_object_isPanelSolid_object_isCurrentPanelSolid(panelX, panelY);
}

/* The battle object is the adapter's argument. Returns to the caller through lr. */
Next object_isCurrentPanelSolid(void) {
    check_current_panel_solid(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_isPanelSolid ── */
/* Mask for the panel-solid bit in the value returned by get_panel_parameters. */
#define PANEL_SOLID_BIT 0x10u

/* Returns the status flags word of the panel at the given coordinates, or 0 if off the field. */
u32 get_panel_parameters(u32 object, u32 extra);

/* Returns PANEL_SOLID_BIT if the panel at this position is solid, else 0.
 * Caveat: the original's C and V flags came from the panel lookup. This direct call
 * returns only the status word, so those flags are not reproduced here. The adapter
 * sets only N and Z, as before. */
u32 object_panelSolidBits(u32 object, u32 position) {
    u32 panel_status = get_panel_parameters(object, position);
    return panel_status & PANEL_SOLID_BIT;
}

/* object_isPanelSolid(r0 = object, r1 = position) -> r0 = solid bit or 0, r1 = PANEL_SOLID_BIT */
Next object_isPanelSolid(void) {
    R0 = object_panelSolidBits(R0, R1);
    R1 = PANEL_SOLID_BIT;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_highlightCurrentCollisionPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_highlightPanelRegion_result;
/* register form: generated wrapper: object_highlightPanelRegion has no typed C interface yet */
static inline call_object_highlightPanelRegion_result call_object_highlightPanelRegion(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelRegion);
    return (call_object_highlightPanelRegion_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_highlightCurrentCollisionPanels: highlights the panel region that the
 * object's collision data describes. Panel X/Y and the region come from the
 * collision data; the flip bit is XORed into the alliance to pick the highlight
 * variant. The callee's result registers and flags pass through unchanged. */
void highlight_current_collision_panels(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 panel_x = collision->PanelX;
    u32 panel_y = collision->PanelY;
    u32 region = collision->Region;
    u32 alliance = object->Alliance;
    u32 flip = object->DirectionFlip;

    call_object_highlightPanelRegion(panel_x, panel_y, region, alliance ^ flip);
}

/* Entry point: object in r5; returns to lr. r0-r3 and the flags are left by the
 * callee, as in the original. r4 and lr are saved and restored, matching the
 * original's push {r4,lr} / pop {r4,pc}. */
Next object_highlightCurrentCollisionPanels(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;

    highlight_current_collision_panels(G(BattleObject, R5));

    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlipDirection_result;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result call_object_getFlipDirection(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result){ R0 };
}

typedef struct { u32 r1, r2, r3; } call_object_highlightPanel_result;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result call_object_highlightPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result){ R1, R2, R3 };
}

#define PANEL_LIST_END_object_highlightPanelRegion 0x7F

/* Registers the region highlight leaves behind for its caller */
typedef struct {
    u32 r2;
    u32 r3;
} HighlightRegionLeftovers;

/* register form: object_highlightPanel takes only r0/r1 but can return with r2/r3
 * untouched, and callers of the region highlight see them, so r2/r3 must hold the
 * original's values at the time of the call. */
static call_object_highlightPanel_result highlight_panel_keeping(u32 x, u32 y,
                                                                 u32 carried_r2,
                                                                 u32 carried_r3) {
    R2 = carried_r2;
    R3 = carried_r3;
    return call_object_highlightPanel(x, y);
}

/* Highlight every panel of a shape, placed relative to (panelX, panelY).
 * shape indexes PanelOffsetListsPointerTable; each list holds signed (dx, dy)
 * byte pairs and ends with 0x7F.
 * flipArgs packs the two arguments of object_getFlipDirection (low byte, and
 * the rest above it); its result mirrors the x offsets. */
static HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY,
                                                       u32 shape, u32 flipArgs) {
    u32 flipSide = flipArgs & 0xFF;
    u32 flipMode = flipArgs >> 8;
    u32 xDirection = call_object_getFlipDirection(flipSide, flipMode).r0;
    u32 offset = (u32)(uintptr_t)PanelOffsetListsPointerTable[shape];

    /* values left in r2/r3 if the list is empty */
    HighlightRegionLeftovers leftovers = { shape * 4, flipMode };

    while (LD8(offset) != PANEL_LIST_END_object_highlightPanelRegion) {
        u32 x = panelX + LDS8(offset) * xDirection;
        u32 y = LDS8(offset + 1) + panelY;
        call_object_highlightPanel_result highlighted =
            highlight_panel_keeping(x, y, panelY, leftovers.r3);

        leftovers.r2 = highlighted.r2;
        leftovers.r3 = highlighted.r3;
        offset += 2;
    }
    return leftovers;
}

/* object_highlightPanelRegion(r0 = panel x, r1 = panel y, r2 = shape, r3 = flip args) */
Next object_highlightPanelRegion(void) {
    HighlightRegionLeftovers leftovers = highlight_panel_region(R0, R1, R2, R3);
    R0 = PANEL_LIST_END_object_highlightPanelRegion;            /* the terminator that ended the loop */
    R2 = leftovers.r2;
    R3 = leftovers.r3;
    SET_FLAGS_CMP(R0, PANEL_LIST_END_object_highlightPanelRegion);
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelRegionBlue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlipDirection_result_object_highlightPanelRegionBlue;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result_object_highlightPanelRegionBlue call_object_getFlipDirection_object_highlightPanelRegionBlue(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result_object_highlightPanelRegionBlue){ R0 };
}

typedef struct { u32 r1, r2, r3; } call_object_highlightPanelBlue_result;
/* register form: generated wrapper: object_highlightPanelBlue has no typed C interface yet */
static inline call_object_highlightPanelBlue_result call_object_highlightPanelBlue(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanelBlue);
    return (call_object_highlightPanelBlue_result){ R1, R2, R3 };
}

typedef struct { u32 r0, r1, r4, r5; } call_object_checkPanelParameters_result_object_highlightPanelRegionBlue;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_highlightPanelRegionBlue call_object_checkPanelParameters_object_highlightPanelRegionBlue(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_highlightPanelRegionBlue){ R0, R1, R4, R5 };
}

#define PANEL_OFFSET_LIST_END 0x7F
#define REGION_BY_PARAMETERS  0x80  /* region id bit: pick panels by their flags, not by offset list */
#define FIELD_COLUMNS 6
#define FIELD_ROWS    3

/* Values the original leaves in r1-r3 */
typedef struct {
    u32 r1, r2, r3;
} HighlightRegionResult;

/* register form: object_highlightPanelBlue can leave r2 and r3 untouched, and they are
 * outputs of this function, so they must hold the original's values at the call.
 * The generated wrapper only sets r0 and r1. */
static HighlightRegionResult highlight_panel_blue_passing_r2_r3(u32 x, u32 y, u32 r2, u32 r3) {
    HighlightRegionResult result;
    R0 = x;
    R1 = y;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_highlightPanelBlue);
    result.r1 = R1;
    result.r2 = R2;
    result.r3 = R3;
    return result;
}

/* Highlight blue every panel in an offset list, relative to (baseX, baseY).
 * The X offsets are mirrored according to the attacker's facing direction. */
static HighlightRegionResult highlight_offset_list_blue(u32 baseX, u32 baseY, u32 region, u32 facing) {
    u32 side = facing & 0xFF;
    u32 flip = facing >> 8;
    u32 direction = call_object_getFlipDirection_object_highlightPanelRegionBlue(side, flip).r0;
    u32 tableOffset = region << 2;
    u32 offsets = (u32)(uintptr_t)PanelOffsetListsPointerTable[tableOffset / sizeof(*PanelOffsetListsPointerTable)];

    /* left as they are if the list is empty */
    HighlightRegionResult result = { flip, tableOffset, flip };

    while (LD8(offsets) != PANEL_OFFSET_LIST_END) {
        u32 x = baseX + (u32)LDS8(offsets) * direction;
        u32 y = (u32)LDS8(offsets + 1) + baseY;
        result = highlight_panel_blue_passing_r2_r3(x, y, baseY, result.r3);
        offsets += 2;
    }
    return result;
}

/* Highlight blue every panel of the field whose parameters match the region's filter. */
static HighlightRegionResult highlight_matching_panels_blue(u32 region) {
    const Rec_byte_8019C34 *filter = &byte_8019C34[(region & 0x7F)];
    u32 required = filter->unk_00;
    u32 forbidden = filter->unk_04;
    u32 lastR1 = 0;

    for (s32 y = 1; y <= FIELD_ROWS; y++) {
        for (s32 x = 1; x <= FIELD_COLUMNS; x++) {
            call_object_checkPanelParameters_result_object_highlightPanelRegionBlue check =
                call_object_checkPanelParameters_object_highlightPanelRegionBlue((u32)x, (u32)y, required, forbidden);
            lastR1 = check.r1;
            if (check.r0 != 0)
                lastR1 = call_object_highlightPanelBlue((u32)x, (u32)y).r1;
        }
    }

    HighlightRegionResult result = { lastR1, required, forbidden };
    return result;
}

static HighlightRegionResult highlight_panel_region_blue(u32 baseX, u32 baseY, u32 region, u32 facing) {
    if (region & REGION_BY_PARAMETERS)
        return highlight_matching_panels_blue(region);
    return highlight_offset_list_blue(baseX, baseY, region, facing);
}

/* object_highlightPanelRegionBlue(r0 = panel X, r1 = panel Y, r2 = region id,
 * r3 = side | flip << 8) */
Next object_highlightPanelRegionBlue(void) {
    HighlightRegionResult result = highlight_panel_region_blue(R0, R1, R2, R3);
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── object_dead_getPanelsTypeAllianceCount ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getPanelDataOffset_result_object_dead_getPanelsTypeAllianceCount;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_dead_getPanelsTypeAllianceCount call_object_getPanelDataOffset_object_dead_getPanelsTypeAllianceCount(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_dead_getPanelsTypeAllianceCount){ R0 };
}

/* Counts the panels in the 6x3 battle field whose type byte (+2) and alliance byte (+3)
 * match the given values. Scans rows y = 1..3, columns x = 1..6. */
static u32 count_panels_of_type_alliance(u32 type, u32 alliance) {
    u32 count = 0;
    for (s32 y = 1; y <= 3; y++) {
        for (s32 x = 1; x <= 6; x++) {
            u32 panel = call_object_getPanelDataOffset_object_dead_getPanelsTypeAllianceCount((u32)x, (u32)y).r0;
            if (LD8(panel + 3) != alliance)
                continue;
            if (LD8(panel + 2) != type)
                continue;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getPanelDataOffset_result_object_dead_getPanelsTypeCount;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_dead_getPanelsTypeCount call_object_getPanelDataOffset_object_dead_getPanelsTypeCount(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_dead_getPanelsTypeCount){ R0 };
}

/* Panel grid: columns 1..6 and rows 1..3. Each panel's type byte is at offset 2 of its panel data. */
#define PANEL_COLUMNS_object_dead_getPanelsTypeCount      6
#define PANEL_ROWS_object_dead_getPanelsTypeCount         3
#define PANEL_TYPE_OFFSET  2

/* Count the panels on the field whose type byte equals panel_type. */
static u32 count_panels_of_type(u32 panel_type) {
    u32 count = 0;
    for (u32 row = 1; row <= PANEL_ROWS_object_dead_getPanelsTypeCount; row++) {
        for (u32 column = 1; column <= PANEL_COLUMNS_object_dead_getPanelsTypeCount; column++) {
            u32 panel = call_object_getPanelDataOffset_object_dead_getPanelsTypeCount(column, row).r0;
            if (LD8(panel + PANEL_TYPE_OFFSET) == panel_type)
                count++;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; } call_object_getPanelDataOffset_result_object_hidePanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_hidePanel call_object_getPanelDataOffset_object_hidePanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_hidePanel){ G(PanelData, R0), R1, R2, R3 };
}

typedef struct {
    PanelData *panel_data;  /* address of the panel's data, or 0 if there is no such panel */
    u32 r1;          /* 0 after hiding a panel, else whatever the lookup left in r1 */
} HidePanelResult;

/* Make the panel at (panel_x, panel_y) invisible, if it exists. */
static HidePanelResult hide_panel(u32 panel_x, u32 panel_y) {
    call_object_getPanelDataOffset_result_object_hidePanel lookup =
        call_object_getPanelDataOffset_object_hidePanel(panel_x, panel_y);
    HidePanelResult result = { lookup.r0, lookup.r1 };

    if (result.panel_data != 0) {
        result.panel_data->Visible = 0;
        result.r1 = 0;
    }
    return result;
}

/* object_hidePanel(r0 = panel X, r1 = panel Y) -> r0 = panel data, r1;
 * r2 and r3 are left as the panel lookup set them. */
Next object_hidePanel(void) {
    HidePanelResult result = hide_panel(R0, R1);
    R0 = (u32)(uintptr_t)result.panel_data;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── object_showPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getPanelDataOffset_result_object_showPanel;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_showPanel call_object_getPanelDataOffset_object_showPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_showPanel){ R0 };
}

/* Show an object's panel: if getPanelDataOffset finds the panel's data,
 * set its visibility byte to 1. Does nothing when no panel data is found. */
static void show_object_panel(u32 object, u32 arg) {
    u32 panel_data = call_object_getPanelDataOffset_object_showPanel(object, arg).r0;
    if (panel_data == 0)
        return;
    ST8(panel_data, 1);
}

/* object_showPanel(r0 = object, r1 = arg) -> no results */
Next object_showPanel(void) {
    show_object_panel(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_getPanelsExceptCurrentFiltered ── */
#define PANEL_COLUMNS 6
#define PANEL_ROWS_object_getPanelsExceptCurrentFiltered    3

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

            if ((params & forbidden) != 0 || (params & required) != required)
                continue;
            if (x == object->PanelX && y == object->PanelY)
                continue;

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
    R1 = 0;                     /* the row counter runs down to zero */
    R2 = required;              /* kept across the panel lookups */
    R3 = forbidden;
    R7 = panel_list;
    SET_FLAGS_ADD(R0, 0);       /* clears C and V */
    RETURN_TO_CALLER();
}

/* ── object_getPanelsFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_object_getPanelsFiltered(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

enum {
    PANEL_COLUMNS_object_getPanelsFiltered = 6,
    PANEL_ROWS_object_getPanelsFiltered = 3
};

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
    R1 = 0;          /* the row counter has run out */
    R2 = required;   /* both masks are kept across the panel lookups */
    R3 = excluded;
    RETURN_TO_CALLER();
}

/* ── object_getRandomPanelFromCurrentColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_object_getPanelsInColumnIgnoreRowFiltered_result;
/* register form: generated wrapper: object_getPanelsInColumnIgnoreRowFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnIgnoreRowFiltered_result call_object_getPanelsInColumnIgnoreRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnIgnoreRowFiltered);
    return (call_object_getPanelsInColumnIgnoreRowFiltered_result){ R0, R4, R5, R6 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3 };
}

/* Picks a random panel from one column's list. The list is filled by
 * object_getPanelsInColumnIgnoreRowFiltered into `buffer`, one byte per panel:
 * low 3 bits = panel row, high nibble = extra data (unused by callers).
 * Column index 0 mirrors the requested row (7 - row). Returns the panel row,
 * or 0 if no panel matches. */
static u32 pick_random_panel_in_column(u32 row, u32 filter, u32 column_table,
                                       Rec_pick_random_panel_in_column_object *object, u8 *buffer) {
    u32 column_offset = (u32)object->unk_16 << 3;   /* column index * 8 */
    Rec_pick_random_panel_in_column_entry *entry = G(Rec_pick_random_panel_in_column_entry, column_table + column_offset);
    u32 panel_count;
    s32 pick;
    u8 panel_byte;

    if (column_offset == 0)
        row = 7 - row;

    panel_count = call_object_getPanelsInColumnIgnoreRowFiltered(
        row, filter, entry->unk_00, entry->unk_04, (u32)(uintptr_t)buffer).r0;
    if (panel_count == 0)
        return 0;

    /* Random list index: RNG modulo count, with signed semantics like the BIOS Div. */
    pick = (s32)call_GetPositiveSignedRNG().r0 % (s32)panel_count;
    panel_byte = buffer[pick];
    return panel_byte & 7;
}

/* object_getRandomPanelFromCurrentColumn(r0 = row, r1 = filter, r2 = column table, r5 = object)
 * No result registers. The original preserves r7, so it is saved and restored here. */
Next object_getRandomPanelFromCurrentColumn(void) {
    u32 saved_r7 = R7;
    /* register form: the callee receives the panel list buffer's guest address in r7.
     * The original reserves 0x18 bytes (saved r7/lr plus the 0x10-byte buffer) and
     * the buffer sits at the bottom of that reservation, so the buffer is SP. */
    SP -= 0x18;
    pick_random_panel_in_column(R0, R1, R2, G(Rec_pick_random_panel_in_column_object, R5), G(u8, SP));
    SP += 0x18;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInColumnIgnoreRowFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_getPanelsInColumnIgnoreRowFiltered(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* Panel rows scanned in a column: FIRST_PANEL_ROW_object_getPanelsInColumnIgnoreRowFiltered up to, not including, PANEL_ROW_END. */
enum {
    FIRST_PANEL_ROW_object_getPanelsInColumnIgnoreRowFiltered = 1,
    PANEL_ROW_END = 4
};

/* Scan the rows of one panel column, skipping the ignored row. Each panel that passes
 * object_checkPanelParameters is appended to out_panels as one packed byte
 * (column in the low nibble, row in the high nibble). Returns the number stored. */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                       u32 forbidden_flags, u8 *out_panels) {
    u32 count = 0;
    u32 row;

    for (row = FIRST_PANEL_ROW_object_getPanelsInColumnIgnoreRowFiltered; row < PANEL_ROW_END; row++) {
        if (row == ignored_row)
            continue;

        if (!call_object_checkPanelParameters_object_getPanelsInColumnIgnoreRowFiltered(column, row, required_flags, forbidden_flags))
            continue;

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
static inline u32 call_object_checkPanelParameters_object_getPanelsInRowIgnoreColumnFiltered(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    FIRST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered = 1,
    LAST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered = 6
};

/* Scan every column of one panel row, skipping ignoredColumn, and write each panel
 * that passes the parameter check to panelList as (row << 4) | column.
 * Returns the number of panels written. */
u32 collect_row_panels_ignoring_column(u32 ignoredColumn, u32 row, u32 requiredFlags,
                                              u32 forbiddenFlags, u8 *panelList) {
    u32 count = 0;

    for (u32 column = FIRST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered; column <= LAST_PANEL_COLUMN_object_getPanelsInRowIgnoreColumnFiltered; column++) {
        if (column == ignoredColumn)
            continue;

        if (call_object_checkPanelParameters_object_getPanelsInRowIgnoreColumnFiltered(column, row, requiredFlags, forbiddenFlags) != 0) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_object_getPanelsIgnoreRowFiltered;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getPanelsIgnoreRowFiltered call_object_checkPanelParameters_object_getPanelsIgnoreRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getPanelsIgnoreRowFiltered){ R0, R4, R5 };
}

/* Result of scanning the panel grid: the number of panel entries written (r0) and
 * the column index after the scan (r1). */
typedef struct {
    u32 count;
    u32 column;
} PanelScanResult_object_getPanelsIgnoreRowFiltered;

/* register form: the row to skip must be in r4 while object_checkPanelParameters runs, because
 * the callee can return r4 unchanged and the wrapper only sets r0-r3. */
static call_object_checkPanelParameters_result_object_getPanelsIgnoreRowFiltered check_panel_with_skip_row(u32 skip, u32 row, u32 column, u32 r2, u32 r3) {
    u32 saved_r4 = R4;
    R4 = skip;
    call_object_checkPanelParameters_result_object_getPanelsIgnoreRowFiltered check = call_object_checkPanelParameters_object_getPanelsIgnoreRowFiltered(row, column, r2, r3);
    R4 = saved_r4;
    return check;
}

/* Scan rows 1..6, skipping the row given by skipRow (which checkPanelParameters can
 * change), and columns 1..3. For each valid panel, store one byte at outBuf[count]
 * holding row | (column << 4). Returns the count and the final column. */
static PanelScanResult_object_getPanelsIgnoreRowFiltered scan_panels_ignore_row(u32 skipRow, u8 *outBuf, u32 r2, u32 r3) {
    PanelScanResult_object_getPanelsIgnoreRowFiltered scan = {0, 0};
    u32 skip = skipRow;      /* r4: row to ignore; the callee's r4 becomes the new value */
    u32 row;
    u32 column = 1;

    for (row = 1; row <= 6; row++) {
        if (row == skip)
            continue;

        for (column = 1; column <= 3; column++) {
            call_object_checkPanelParameters_result_object_getPanelsIgnoreRowFiltered check =
                check_panel_with_skip_row(skip, row, column, r2, r3);
            skip = check.r4;

            if (check.r0 != 0) {
                outBuf[scan.count] = row | (column << 4);
                scan.count++;
            }
        }
    }

    /* The inner loop always runs at least once, so column ends at 4. */
    scan.column = column;
    return scan;
}

/* object_getPanelsIgnoreRowFiltered(r0 = row to ignore, r2, r3, r7 = output buffer)
 * -> r0 = count, r1 = column. r2 and r3 are restored to their entry values, as the
 * original's push/pop around each call does. r5 is left as the last callee set it. */
Next object_getPanelsIgnoreRowFiltered(void) {
    u32 entry_r2 = R2;
    u32 entry_r3 = R3;
    PanelScanResult_object_getPanelsIgnoreRowFiltered scan = scan_panels_ignore_row(R0, G(u8, R7), entry_r2, entry_r3);
    R0 = scan.count;
    R1 = scan.column;
    R2 = entry_r2;
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsIgnoreColumnFiltered ── */
typedef struct { u32 matches, first_extra, second_extra; } call_object_checkPanelParameters_result_object_getPanelsIgnoreColumnFiltered;

/* register form: calls object_checkPanelParameters through its register interface */
static call_object_checkPanelParameters_result_object_getPanelsIgnoreColumnFiltered call_object_checkPanelParameters_object_getPanelsIgnoreColumnFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0; R1 = r1; R2 = r2; R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getPanelsIgnoreColumnFiltered){ R0, R4, R5 };
}

enum {
    PANEL_ROW_COUNT = 3,      /* battle grid rows are numbered from 1 */
    PANEL_COLUMN_COUNT = 6,   /* battle grid columns are numbered from 1 */
};

/* Scan the battle grid row by row, skipping the row matching ignore_row.
 * Each panel that passes the flag test (param_a, param_b) is packed as
 * (col | row << 4) into the next byte of panel_list.
 * Returns the number of panels written. */
s32 scan_panels_filtered(u32 ignore_row, u32 param_a, u32 param_b, u8 *panel_list) {
    s32 count = 0;
    for (s32 row = 1; row <= PANEL_ROW_COUNT; row++) {
        if (row == ignore_row)
            continue;
        for (s32 col = 1; col <= PANEL_COLUMN_COUNT; col++) {
            if (call_object_checkPanelParameters_object_getPanelsIgnoreColumnFiltered(col, row, param_a, param_b).matches != 0) {
                panel_list[count] = col | (row << 4);
                count++;
            }
        }
    }
    return count;
}

/* object_getPanelsIgnoreColumnFiltered(r0 = ignore_row, r2 = param_a, r3 = param_b, r7 = output buf) -> r0 = count, r1 = 4 */
Next object_getPanelsIgnoreColumnFiltered(void) {
    u32 param_a = R2;
    u32 param_b = R3;
    R0 = scan_panels_filtered(R0, param_a, param_b, G(u8, R7));
    R1 = PANEL_ROW_COUNT + 1;   /* the row counter's final value */
    R2 = param_a;
    R3 = param_b;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInColumnFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 matches, row_echo, param2_out, param3_out, scratch4, scratch5; } call_object_checkPanelParameters_result_object_getPanelsInColumnFiltered;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getPanelsInColumnFiltered call_object_checkPanelParameters_object_getPanelsInColumnFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getPanelsInColumnFiltered){ R0, R1, R2, R3, R4, R5 };
}

enum {
    PANEL_COLUMN_FIRST_ROW = 1,
    PANEL_COLUMN_LAST_ROW = 3
};

/* Result of a column scan: the number of panel entries written, and the
 * secondary value the original leaves behind. That is the last checked row's
 * second result from the callee, or row << 4 when that row's entry was written. */

/* Checks the rows of the column for this object. Each row that passes the
 * check appends one byte, (object | row << 4), to the panel ID list. */
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 param2, u32 param3) {
    PanelColumnScan scan = {0, 0};
    for (s32 row = PANEL_COLUMN_FIRST_ROW; row <= PANEL_COLUMN_LAST_ROW; row++) {
        call_object_checkPanelParameters_result_object_getPanelsInColumnFiltered check =
            call_object_checkPanelParameters_object_getPanelsInColumnFiltered(object, row, param2, param3);
        scan.last_row_value = check.row_echo;
        if (check.matches != 0) {
            panel_id_list[scan.count] = object | (row << 4);
            scan.count++;
            scan.last_row_value = row << 4;
        }
    }
    return scan;
}

/* object_getPanelsInColumnFiltered(r0 = object, r2, r3, r7 = out list) -> r0 = count */
Next object_getPanelsInColumnFiltered(void) {
    PanelColumnScan scan = scan_panel_column(R0, G(u8, R7), R2, R3);
    R0 = scan.count;
    R1 = scan.last_row_value;
    RETURN_TO_CALLER();
}

/* ── object_getPanelsInRowFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 matches, row, required_flags, forbidden_flags, scratch_a, scratch_b; } call_object_checkPanelParameters_result_object_getPanelsInRowFiltered;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getPanelsInRowFiltered call_object_checkPanelParameters_object_getPanelsInRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getPanelsInRowFiltered){ R0, R1, R2, R3, R4, R5 };
}

#define PANEL_INDEX_FIRST 1
#define PANEL_INDEX_LAST  6

/* Collects the panels in one battle row that pass the panel flag filter.
 * Each accepted panel writes one byte to panels_out: the column in the low
 * nibble and the row above it. Returns the number of panels collected. */
static u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out) {
    u32 count = 0;
    for (u32 column = PANEL_INDEX_FIRST; column <= PANEL_INDEX_LAST; column++) {
        if (call_object_checkPanelParameters_object_getPanelsInRowFiltered(column, row, required_flags, forbidden_flags).matches != 0) {
            panels_out[count] = column | (row << 4);
            count++;
        }
    }
    return count;
}

/* object_getPanelsInRowFiltered(r0 = row, r2, r3, r7 = out ptr) -> r0 = count */
Next object_getPanelsInRowFiltered(void) {
    R0 = get_panels_in_row_filtered(R0, R2, R3, G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── object_getEnemyPlayerPanelY ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *r0; u32 r5; } call_battle_findPlayer_result_object_getEnemyPlayerPanelY;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_object_getEnemyPlayerPanelY call_battle_findPlayer_object_getEnemyPlayerPanelY(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_object_getEnemyPlayerPanelY){ G(BattleObject, R0), R5 };
}

/* Returns the panel row for an object standing against the enemy player.
 * Looks up the player battle object on the opposite side. If it exists and its
 * row (+0x13) is 1..3, that row is used. Otherwise the row at +0x15 is used.
 * If no player object is found, the object's own row (+0x13) is returned. */
static u32 object_enemy_player_panel_y(Rec_object_enemy_player_panel_y_object *object) {
    u32 alliance = object->Alliance ^ 1;
    BattleObject *player = call_battle_findPlayer_object_getEnemyPlayerPanelY(alliance).r0;

    if (player == 0)
        return object->unk_13;

    u32 player_row = player->PanelY;
    if (player_row >= 1 && player_row <= 3)
        return player_row;
    return player->FuturePanelY;
}

/* object_getEnemyPlayerPanelY: r5 = object -> r0 = panel Y */
Next object_getEnemyPlayerPanelY(void) {
    R0 = object_enemy_player_panel_y(G(Rec_object_enemy_player_panel_y_object, R5));
    RETURN_TO_CALLER();
}

/* ── object_getEnemyPlayerPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *r0; u32 r4; BattleObject *r5; u32 r6; } call_battle_findPlayer_result_object_getEnemyPlayerPanels;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_object_getEnemyPlayerPanels call_battle_findPlayer_object_getEnemyPlayerPanels(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_object_getEnemyPlayerPanels){ G(BattleObject, R0), R4, G(BattleObject, R5), R6 };
}

/* object_getEnemyPlayerPanels (0800D06A):
 * Finds the player object on the opposite side (alliance XOR 1) and returns its panel
 * X/Y. If there is no such object, returns this object's own panel X/Y.
 * The battle object pointer is left in r5 by the callee, and that value is kept. */

EnemyPanelResult get_enemy_player_panels(BattleObject *battle_obj) {
    EnemyPanelResult out;
    u32 enemy_alliance = battle_obj->Alliance ^ 1;
    call_battle_findPlayer_result_object_getEnemyPlayerPanels found = call_battle_findPlayer_object_getEnemyPlayerPanels(enemy_alliance);
    BattleObject *obj = found.r5;

    out.r5 = (u32)(uintptr_t)obj;
    if (found.r0 != 0) {
        /* Enemy-side player found: use its panel position. */
        out.panelX = found.r0->PanelX;
        out.panelY = found.r0->PanelY;
    } else {
        /* Not found: fall back to this object's own panel position. */
        out.panelX = obj->PanelX;
        out.panelY = obj->PanelY;
    }
    return out;
}

Next object_getEnemyPlayerPanels(void) {
    EnemyPanelResult res = get_enemy_player_panels(G(BattleObject, R5));
    R0 = res.panelX;
    R1 = res.panelY;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── object_getClosestPanelMatchingRowFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 direction; } call_object_getAllianceDirection_result;
/* register form: generated wrapper: object_getAllianceDirection has no typed C interface yet */
static inline call_object_getAllianceDirection_result call_object_getAllianceDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_getAllianceDirection);
    return (call_object_getAllianceDirection_result){ R0 };
}

typedef struct { u32 matches, extraA, extraB; bool c, v; } call_object_checkPanelParameters_result_object_getClosestPanelMatchingRowFiltered;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getClosestPanelMatchingRowFiltered call_object_checkPanelParameters_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getClosestPanelMatchingRowFiltered){ R0, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 isValid; bool c, v; } call_object_isValidPanel_result_object_getClosestPanelMatchingRowFiltered;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_getClosestPanelMatchingRowFiltered call_object_isValidPanel_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_getClosestPanelMatchingRowFiltered){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The search's start panel is START_PANEL_BASE - START_PANEL_SIDE_STEP * object. */
enum {
    START_PANEL_BASE = 6,
    START_PANEL_SIDE_STEP = 5,
};

/* Result of the panel search. The filter arguments and the two caller values
 * are carried through because the original restores them on every path. */
typedef struct {
    u32 position;
    u32 flagValue;   /* Z is clear when a panel was found */
    u32 filterArg1, filterArg2, filterArg3;
    u32 callerValueA; BattleObject *callerValueB;
} PanelSearchResult;

/* Walks outward from the object's row, stepping by the negated alliance
 * direction, until checkPanelParameters reports a match. Returns the matching
 * position, or 0 once isValidPanel reports the search has ended. */
static PanelSearchResult find_closest_panel(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                            u32 callerValueA, BattleObject *callerValueB) {
    /* The step stays negated for the whole search: the match call's result
     * never replaces it. */
    u32 step = -call_object_getAllianceDirection(object).direction;
    u32 pos = START_PANEL_BASE - START_PANEL_SIDE_STEP * object;
    u32 position = 0;
    u32 flagValue = 0;

    for (;;) {
        call_object_checkPanelParameters_result_object_getClosestPanelMatchingRowFiltered panelCheck =
            call_object_checkPanelParameters_object_getClosestPanelMatchingRowFiltered(pos, filterArg1, filterArg2, filterArg3);
        if (panelCheck.matches != 0) {
            position = pos;
            flagValue = panelCheck.matches;
            break;
        }

        pos += step;
        if (call_object_isValidPanel_object_getClosestPanelMatchingRowFiltered(pos, filterArg1).isValid == 0)
            break;   /* search over: not found, so position and flagValue stay 0 */
    }

    PanelSearchResult result = { position, flagValue, filterArg1, filterArg2, filterArg3, callerValueA, callerValueB };
    return result;
}

/* object_getClosestPanelMatchingRowFiltered(object, filter args) -> position
 * Z is clear when a panel was found. c and v are left by the last wrapper call,
 * as in the original. The filter arguments and caller values are restored. */
Next object_getClosestPanelMatchingRowFiltered(void) {
    PanelSearchResult found = find_closest_panel(R0, R1, R2, R3, R4, G(BattleObject, R5));
    R0 = found.position;
    R1 = found.filterArg1, R2 = found.filterArg2, R3 = found.filterArg3, R4 = found.callerValueA, R5 = (u32)(uintptr_t)found.callerValueB;
    SET_FLAGS_NZ(found.flagValue);
    RETURN_TO_CALLER();
}

/* ── object_getFirstPanelInDirectionFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 matches, flagsFound, flagsMissing; bool c, v; } call_object_checkPanelParameters_result_object_getFirstPanelInDirectionFiltered;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getFirstPanelInDirectionFiltered call_object_checkPanelParameters_object_getFirstPanelInDirectionFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getFirstPanelInDirectionFiltered){ R0, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 inBoard; bool c, v; } call_object_isValidPanel_result_object_getFirstPanelInDirectionFiltered;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_getFirstPanelInDirectionFiltered call_object_isValidPanel_object_getFirstPanelInDirectionFiltered(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_getFirstPanelInDirectionFiltered){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the panel search, plus the caller's arguments that survive it. */

/* Walk along row panelY from column panelX, stepping by stepX, until a panel
 * passes the parameter filter or the walk leaves the board. The starting panel
 * is checked too. The C and V flags are left as the last callee set them. */
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                 u32 requiredFlags, u32 forbiddenFlags,
                                                 u32 stepX) {
    PanelSearch_object_getFirstPanelInDirectionFiltered search = { 0, panelY, requiredFlags, forbiddenFlags, 0 };

    do {
        u32 matches = call_object_checkPanelParameters_object_getFirstPanelInDirectionFiltered(panelX, panelY,
                                                       requiredFlags, forbiddenFlags).matches;
        if (matches != 0) {
            search.panelX = panelX;
            search.flagValue = matches;
            return search;
        }
        panelX += stepX;
    } while (call_object_isValidPanel_object_getFirstPanelInDirectionFiltered(panelX, panelY).inBoard != 0);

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
    SET_FLAGS_NZ(search.flagValue);
    RETURN_TO_CALLER();
}

/* ── object_getFirstPanelInDirectionWithinDistanceFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_object_getFirstPanelInDirectionWithinDistanceFiltered;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getFirstPanelInDirectionWithinDistanceFiltered call_object_checkPanelParameters_object_getFirstPanelInDirectionWithinDistanceFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getFirstPanelInDirectionWithinDistanceFiltered){ R0, R4, R5 };
}

typedef struct { u32 r0; } call_object_isValidPanel_result_object_getFirstPanelInDirectionWithinDistanceFiltered;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_getFirstPanelInDirectionWithinDistanceFiltered call_object_isValidPanel_object_getFirstPanelInDirectionWithinDistanceFiltered(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_getFirstPanelInDirectionWithinDistanceFiltered){ R0 };
}

/* object_getFirstPanelInDirectionWithinDistanceFiltered: 0800D0DC-0800D100 THUMB, bn6f object.s:3648
 *
 * Walks up to max_steps panels from `panel` in the direction given by the step
 * that object_checkPanelParameters reports (r4). A panel the check accepts is
 * returned as the result. The walk returns 0 if it runs out of distance or
 * reaches an invalid panel.
 */
static u32 find_first_panel_in_direction_object_getFirstPanelInDirectionWithinDistanceFiltered(u32 panel, u32 arg1, u32 arg2, u32 arg3, u32 max_steps) {
    u32 steps_left = max_steps;

    for (;;) {
        call_object_checkPanelParameters_result_object_getFirstPanelInDirectionWithinDistanceFiltered check =
            call_object_checkPanelParameters_object_getFirstPanelInDirectionWithinDistanceFiltered(panel, arg1, arg2, arg3);

        if (check.r0 != 0)          /* this panel passes the filter: it is the answer */
            return panel;

        panel += check.r4;          /* advance one panel in the reported direction */

        if ((s32)steps_left <= 1)   /* no distance left */
            return 0;
        steps_left -= 1;

        if (call_object_isValidPanel_object_getFirstPanelInDirectionWithinDistanceFiltered(panel, arg1).r0 == 0)  /* ran off the valid area */
            return 0;
    }
}

/* object_getFirstPanelInDirectionWithinDistanceFiltered(r0 = panel, r1-r3 = check args,
 * r4 = direction step set by the caller, r6 = max distance) -> r0.
 * The wrappers overwrite r1-r3 with their own arguments, so save them and restore
 * them afterwards, as the original's push/pop does. */
Next object_getFirstPanelInDirectionWithinDistanceFiltered(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    R0 = find_first_panel_in_direction_object_getFirstPanelInDirectionWithinDistanceFiltered(R0, R1, R2, R3, R6);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── object_getFirstPanelInDirectionFilteredDup1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_object_getFirstPanelInDirectionFilteredDup1;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getFirstPanelInDirectionFilteredDup1 call_object_checkPanelParameters_object_getFirstPanelInDirectionFilteredDup1(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getFirstPanelInDirectionFilteredDup1){ R0, R4, R5 };
}

typedef struct { u32 r0; } call_object_isValidPanel_result_object_getFirstPanelInDirectionFilteredDup1;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_getFirstPanelInDirectionFilteredDup1 call_object_isValidPanel_object_getFirstPanelInDirectionFilteredDup1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_getFirstPanelInDirectionFilteredDup1){ R0 };
}

/* Walk along a row or column in steps of `step` from `position`, while the panel
 * check passes and the panel at each new position is valid. Returns the object
 * (r0) when the parameter check fails, or 0 when a panel at a stepped position
 * is not valid. The original restores r0-r3 around each call, so the arguments
 * stay the same on every iteration except position, which advances by step. */
static u32 find_first_panel_in_direction_object_getFirstPanelInDirectionFilteredDup1(u32 object, u32 position, u32 arg2, u32 arg3, u32 step) {
    for (;;) {
        if (call_object_checkPanelParameters_object_getFirstPanelInDirectionFilteredDup1(object, position, arg2, arg3).r0 != 0)
            return object;

        position += step;

        if (call_object_isValidPanel_object_getFirstPanelInDirectionFilteredDup1(object, position).r0 == 0)
            return 0;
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
u32 find_last_matching_panel_x(u32 startX, u32 startY, u32 requiredFlags,
                                      u32 forbiddenFlags, u32 xStep) {
    u32 panelX = startX;
    u32 lastMatchX = startX;

    do {
        if (call_object_checkPanelParameters_sub_800D120(panelX, startY, requiredFlags, forbiddenFlags) != 0)
            lastMatchX = panelX;
        panelX += xStep;
    } while (call_object_isValidPanel_sub_800D120(panelX, startY) != 0);

    if (lastMatchX == startX)
        return 0;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 matches, rowStep, auxValue; } call_object_checkPanelParameters_result_battle_scanPanelColumnForMatch;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_scanPanelColumnForMatch call_object_checkPanelParameters_battle_scanPanelColumnForMatch(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_scanPanelColumnForMatch){ R0, R4, R5 };
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_scanPanelColumnForMatch(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Result of a column scan: the last matching row, and the column (0 if that row is the start row). */
typedef struct {
    u32 column;
    u32 row;
} ColumnScanResult;

/* Walk down a panel column from (panelX, startY), moving by the row step reported by the
 * parameter check, until leaving the field. Remember the last panel that passes the parameter
 * check. If that is still the starting row (nothing further matched), the returned column is 0. */
static ColumnScanResult scan_panel_column_battle_scanPanelColumnForMatch(u32 panelX, u32 startY, u32 requiredFlags, u32 forbiddenFlags) {
    ColumnScanResult result;
    u32 panelY = startY;
    u32 matchY = startY;

    do {
        call_object_checkPanelParameters_result_battle_scanPanelColumnForMatch check =
            call_object_checkPanelParameters_battle_scanPanelColumnForMatch(panelX, panelY, requiredFlags, forbiddenFlags);
        if (check.matches != 0)
            matchY = panelY;
        panelY += check.rowStep;
    } while (call_object_isValidPanel_battle_scanPanelColumnForMatch(panelX, panelY) != 0);

    result.column = (matchY == startY) ? 0 : panelX;
    result.row = matchY;
    return result;
}

/* battle_scanPanelColumnForMatch(r0 = panel X, r1 = panel Y, r2, r3 = panel check masks,
 * r4 = row step) -> r0 = panel X or 0, r1 = last matching row; r2-r7 unchanged */
Next battle_scanPanelColumnForMatch(void) {
    u32 requiredFlags = R2;
    u32 forbiddenFlags = R3;
    ColumnScanResult result = scan_panel_column_battle_scanPanelColumnForMatch(R0, R1, requiredFlags, forbiddenFlags);
    R0 = result.column;
    R1 = result.row;
    R2 = requiredFlags;
    R3 = forbiddenFlags;
    RETURN_TO_CALLER();
}

/* ── object_findExtremeMatchingRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_getClosestPanelMatchingRowFiltered_result;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result call_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result){ R0, R4, R5 };
}

/* Scan panel rows 1..3 with the filtered closest-panel search. Keep the non-zero
 * results (as bytes). Return the largest of them when mode == 0, the smallest
 * otherwise, or 0 if no row matched. */
static u32 find_extreme_matching_row(u32 mode, u32 arg2, u32 arg3) {
    u8 found[4];                 /* scratch list of matches; was the stack buffer */
    u32 found_count = 0;

    for (u32 row = 1; row <= 3; row++) {
        u32 panel = call_object_getClosestPanelMatchingRowFiltered(mode, row, arg2, arg3).r0;
        if (panel != 0)
            found[found_count++] = (u8)panel;
    }

    if (found_count == 0)
        return 0;

    u8 best = found[0];
    for (u32 i = 1; i < found_count; i++) {
        if (mode == 0) {
            if (found[i] >= best)        /* keep the largest */
                best = found[i];
        } else {
            if (found[i] <= best)        /* keep the smallest */
                best = found[i];
        }
    }
    return best;
}

/* sub_800D190 (object_findExtremeMatchingRow): r0 = mode, r2, r3 -> r0 */
Next object_findExtremeMatchingRow(void) {
    R0 = find_extreme_matching_row(R0, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_findFacingRowPanelsByByte3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlipDirection_result_battle_findFacingRowPanelsByByte3;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result_battle_findFacingRowPanelsByByte3 call_object_getFlipDirection_battle_findFacingRowPanelsByByte3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result_battle_findFacingRowPanelsByByte3){ R0 };
}

typedef struct { u32 r0; } call_object_getPanelDataOffset_result_battle_findFacingRowPanelsByByte3;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battle_findFacingRowPanelsByByte3 call_object_getPanelDataOffset_battle_findFacingRowPanelsByByte3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battle_findFacingRowPanelsByByte3){ R0 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battle_findFacingRowPanelsByByte3;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_findFacingRowPanelsByByte3 call_object_checkPanelParameters_battle_findFacingRowPanelsByByte3(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_findFacingRowPanelsByByte3){ R0, R4, R5 };
}

/* Scan panel columns 1..3 for panels whose byte 3 matches `a`, starting from a row
 * derived from (a ^ b) and stepping by the facing direction. Each accepted panel
 * is written to out_buf as (row | column << 4). Returns the number written. */
static u32 find_facing_row_panels_by_byte3(u32 a, u32 b, u32 c, u32 d, u8 *out_buf) {
    u32 count = 0;
    u32 flip = call_object_getFlipDirection_battle_findFacingRowPanelsByByte3(a, b).r0;
    u32 row_step = 0 - flip;
    u32 base_row = 6 - 5 * (a ^ b);

    for (u32 col = 1; col <= 3; col++) {
        u32 row = base_row;
        for (;;) {
            u32 panel = call_object_getPanelDataOffset_battle_findFacingRowPanelsByByte3(row, col).r0;
            if (panel == 0)
                break;

            if (LD8(panel + 3) == a) {
                /* Matching panel: keep it if its parameters check out. */
                if (call_object_checkPanelParameters_battle_findFacingRowPanelsByByte3(row, col, c, d).r0 != 0) {
                    out_buf[count] = row | (col << 4);
                    count++;
                }
                break;
            }

            /* Not a match: step to the next row in the facing direction and retry. */
            row += row_step;
        }
    }
    return count;
}

/* battle_findFacingRowPanelsByByte3(r0 = a, r1 = b, r2 = c, r3 = d, r7 = out buffer)
 * Writes results to the buffer; no output registers. */
Next battle_findFacingRowPanelsByByte3(void) {
    (void)find_facing_row_panels_by_byte3(R0, R1, R2, R3, G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── object_findMatchingPanelsAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlipDirection_result_object_findMatchingPanelsAhead;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result_object_findMatchingPanelsAhead call_object_getFlipDirection_object_findMatchingPanelsAhead(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result_object_findMatchingPanelsAhead){ R0 };
}

typedef struct { u32 r0; } call_object_getPanelDataOffset_result_object_findMatchingPanelsAhead;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_findMatchingPanelsAhead call_object_getPanelDataOffset_object_findMatchingPanelsAhead(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_findMatchingPanelsAhead){ R0 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_object_findMatchingPanelsAhead;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_findMatchingPanelsAhead call_object_checkPanelParameters_object_findMatchingPanelsAhead(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_findMatchingPanelsAhead){ R0, R4, R5 };
}

/* Scans panel rows 1..3 from the object's base column. Along the flip direction it
 * skips panels of the wanted type, then scans back from the first other panel. If that
 * panel is the wanted type and the parameter check passes, a (column | row << 4) byte
 * is appended to out_list. Returns the number of bytes appended. */
static u32 find_matching_panels_ahead(u32 panel_type, u32 flip_arg, u32 check_a, u32 check_b,
                                      Rec_find_matching_panels_ahead_object *object, u8 *out_list) {
    u32 flip_dir = call_object_getFlipDirection_object_findMatchingPanelsAhead(panel_type, flip_arg).r0;
    u32 base_col = object->unk_12;
    u32 count = 0;

    for (u32 row = 1; row <= 3; row++) {
        u32 col = base_col;
        u32 panel = 0;

        /* Slide forward over panels of the wanted type. */
        for (;;) {
            panel = call_object_getPanelDataOffset_object_findMatchingPanelsAhead(col, row).r0;
            if (panel == 0 || LD8(panel + 3) != panel_type)
                break;
            col += flip_dir;
        }
        if (panel == 0)
            continue;

        /* Step back until a panel of the wanted type is found, then test it. */
        for (;;) {
            panel = call_object_getPanelDataOffset_object_findMatchingPanelsAhead(col, row).r0;
            if (panel == 0)
                break;
            if (LD8(panel + 3) == panel_type) {
                if (call_object_checkPanelParameters_object_findMatchingPanelsAhead(col, row, check_a, check_b).r0 != 0) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlipDirection_result_battle_findMatchingPanelsPerRow;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result_battle_findMatchingPanelsPerRow call_object_getFlipDirection_battle_findMatchingPanelsPerRow(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result_battle_findMatchingPanelsPerRow){ R0 };
}

typedef struct { u32 r0; } call_object_getPanelDataOffset_result_battle_findMatchingPanelsPerRow;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battle_findMatchingPanelsPerRow call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battle_findMatchingPanelsPerRow){ R0 };
}

typedef struct { u32 r0; } call_object_getPanelParameters_result_battle_findMatchingPanelsPerRow;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_findMatchingPanelsPerRow call_object_getPanelParameters_battle_findMatchingPanelsPerRow(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_findMatchingPanelsPerRow){ R0 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battle_findMatchingPanelsPerRow;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_findMatchingPanelsPerRow call_object_checkPanelParameters_battle_findMatchingPanelsPerRow(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_findMatchingPanelsPerRow){ R0, R4, R5 };
}

/* Owner (alliance) byte within a panel record, and the two block-flag masks
 * tested by panel_is_blocked(): side 0 uses the first, every other side the second. */
#define PANEL_OWNER_OFFSET   3
#define BLOCK_FLAGS_SIDE0    0x1800000u
#define BLOCK_FLAGS_OTHER    0x2800000u
#define FIRST_ROW            1
#define LAST_ROW             3

/* True if the panel at (col, row) carries a blocking flag for this alliance. */
static bool panel_is_blocked(u32 col, u32 row, u32 alliance) {
    u32 flags = call_object_getPanelParameters_battle_findMatchingPanelsPerRow(col, row).r0;
    u32 mask = (alliance == 0) ? BLOCK_FLAGS_SIDE0 : BLOCK_FLAGS_OTHER;
    return (flags & mask) != 0;
}

/* For each row, walk from the object's start column in the flip direction past
 * panels owned by this alliance, then back toward them until one is found, and
 * record (column | row << 4) for each row where the placement check passes.
 * Writes the records to outBuf and returns how many were written. */
static u32 find_matching_panels_per_row(u32 alliance, u32 flipArg, u32 arg2, u32 arg3,
                                        Rec_find_matching_panels_per_row_object *object, u8 *outBuf) {
    u32 count = 0;
    u32 startCol = object->unk_12;      /* object's starting column */
    u32 flip = call_object_getFlipDirection_battle_findMatchingPanelsPerRow(alliance, flipArg).r0;

    for (u32 row = FIRST_ROW; row <= LAST_ROW; row++) {
        u32 col = startCol;

        /* Skip forward over panels already owned by this alliance. */
        u32 panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).r0;
        while (panel != 0 && LD8(panel + PANEL_OWNER_OFFSET) == alliance) {
            col += flip;
            panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).r0;
        }

        /* Give up on this row if the panel is missing or blocked. */
        if (panel == 0 || panel_is_blocked(col, row, alliance))
            continue;

        /* Step back toward the nearest panel owned by this alliance. */
        panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).r0;
        while (panel != 0 && LD8(panel + PANEL_OWNER_OFFSET) != alliance) {
            col -= flip;
            panel = call_object_getPanelDataOffset_battle_findMatchingPanelsPerRow(col, row).r0;
        }
        if (panel == 0)
            continue;

        /* Record the position if the placement check passes. */
        if (call_object_checkPanelParameters_battle_findMatchingPanelsPerRow(col, row, arg2, arg3).r0 != 0) {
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

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_checkPanelParameters_result_object_getPanelRegion;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_getPanelRegion call_object_checkPanelParameters_object_getPanelRegion(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_getPanelRegion){ R0, R1, R2, R3, R4, R5 };
}

/* Marks the end of a panel offset list */
#define PANEL_LIST_END 0x7F

typedef struct {
    u32 count;    /* number of panels written to the output list */
    u32 r1_left;  /* value the original leaves in r1 */
} PanelRegion;

/* Collect the panels of a region shape around (x, y) that pass the panel flag check.
 * The shape is a list of (dx, dy) byte pairs, with dx mirrored to face the alliance's
 * direction. Each accepted panel is written to out_list as one byte, x | (y << 4). */
static PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags,
                                    u32 shape, u32 alliance, u8 *out_list) {
    u32 offset = (u32)(uintptr_t)PanelOffsetListsPointerTable[shape];
    u32 direction = call_object_getAllianceDirection_object_getPanelRegion(alliance);
    PanelRegion region = { 0, y };  /* r1 stays y if the shape is empty */

    for (; LDS8(offset) != PANEL_LIST_END; offset += 2) {
        u32 panel_x = LDS8(offset) * direction + x;
        u32 panel_y = LDS8(offset + 1) + y;

        call_object_checkPanelParameters_result_object_getPanelRegion check =
            call_object_checkPanelParameters_object_getPanelRegion(panel_x, panel_y, required_flags, forbidden_flags);
        region.r1_left = check.r1;

        if (check.r0 != 0) {
            u32 shifted_y = panel_y << 4;
            out_list[region.count] = panel_x | shifted_y;
            region.count++;
            region.r1_left = shifted_y;
        }
    }
    return region;
}

/* object_getPanelRegion(r0 = x, r1 = y, r2 = required flags, r3 = forbidden flags,
 *                       r4 = shape index, r6 = alliance, r7 = output list) -> r0 = count */
Next object_getPanelRegion(void) {
    PanelRegion region = get_panel_region(R0, R1, R2, R3, R4, R6, G(u8, R7));
    R0 = region.count;
    R1 = region.r1_left;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_collectAdjacentPanelsByFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_collectAdjacentPanelsByFlags(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Collect panels just outside the player's 3×3 battle area whose flags
 * include all of requiredFlags and share no bits with excludeFlags.
 * Each match is stored as (rowOffset << 4) | colOffset in outputBuffer.
 * Returns the number of matching panels found. */
static s32 battle_collectAdjacentPanelsByFlags_impl(u32 requiredFlags,
                                                    u32 excludeFlags,
                                                    BattleObject *battleObjPtr,
                                                    u8 *outputBuffer) {
    s32 count = 0;
    s32 panelX = (s32)LD8((u32)(uintptr_t)battleObjPtr + oBattleObject_PanelX);
    s32 panelY = (s32)LD8((u32)(uintptr_t)battleObjPtr + oBattleObject_PanelY);

    /* Scan a ring around the 3×3 area: offsets x∈{1..6}, y∈{1..3} */
    for (s32 y = 3; y >= 1; y--) {
        for (s32 x = 6; x >= 1; x--) {
            /* Relative position inside the 3×3 grid (0-based) */
            s32 relX = panelX - x + 1;
            s32 relY = panelY - y + 1;

            /* Inside the player's own area → not adjacent, skip */
            if (relX >= 0 && relX <= 2 &&
                relY >= 0 && relY <= 2)
                continue;

            /* Query the adjacent cell's panel flags.
             * register form: object_getPanelParameters may clobber r2/r3
             * which this function must preserve. */
            u32 saved_r2 = R2;
            u32 saved_r3 = R3;
            u32 flags = call_object_getPanelParameters_battle_collectAdjacentPanelsByFlags((u32)x, (u32)y);
            R2 = saved_r2;
            R3 = saved_r3;

            /* Reject if any excluded bit is set */
            if (flags & excludeFlags)
                continue;

            /* Reject if not all required bits are present */
            if ((flags & requiredFlags) != requiredFlags)
                continue;

            /* Pack (row << 4 | col) into the output buffer */
            ST8((u32)(uintptr_t)outputBuffer + (u32)count, (u8)((y << 4) | x));
            count++;
        }
    }

    return count;
}

/* battle_collectAdjacentPanelsByFlags(r2 = requiredFlags, r3 = excludeFlags,
 *   r5 = battle object ptr, r7 = output buffer) -> r0 = count
 *   preserves r2 r3 r4 r6 r7 */
Next battle_collectAdjacentPanelsByFlags(void) {
    R0 = (u32)battle_collectAdjacentPanelsByFlags_impl(R2, R3, G(BattleObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sub_800D4AC ── */
/* The two bytes this function returns, in r0 and r1. */
typedef struct {
    u8 first;   /* r0 */
    u8 second;  /* r1 */
} BytePair;

#define OBJ_SUB_PTR_OFFSET   0x58   /* object -> sub-object pointer */
#define SUB_LINK_PTR_OFFSET  0x78   /* sub-object -> linked object pointer */
#define PAIR_FIELD_A_OFFSET  0x12
#define PAIR_FIELD_B_OFFSET  0x13

/* Reads the bytes at +0x12/+0x13 from the object's linked object if one is set,
 * otherwise from the object itself. */
static BytePair read_pair_for_object(Rec_read_pair_for_object_object *object) {
    Rec_read_pair_for_object_sub_object *sub_object = object->unk_58;
    Rec_read_pair_for_object_linked *linked = G(Rec_read_pair_for_object_linked, sub_object->unk_78);
    BytePair pair;

    if (linked != 0) {
        pair.first = linked->unk_12;
        pair.second = linked->unk_13;
    } else {
        pair.first = object->unk_12;
        pair.second = object->unk_13;
    }
    return pair;
}

/* sub_800D4AC(r5 = object) -> r0, r1 */
Next sub_800D4AC(void) {
    BytePair pair = read_pair_for_object(G(Rec_read_pair_for_object_object, R5));
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── object_getEdgePanelMatchingRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* result of object_getPanelInFlipDirection: the scanned panel's column and row,
 * the scan step it used, and the N/Z flags */
typedef struct { u32 panel, column, row, step_dx, step_dy; bool z, n; } call_object_getPanelInFlipDirection_result;
/* register form: generated wrapper: object_getPanelInFlipDirection has no typed C interface yet */
static inline call_object_getPanelInFlipDirection_result call_object_getPanelInFlipDirection(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_getPanelInFlipDirection);
    return (call_object_getPanelInFlipDirection_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Find the edge panel in the object's current row, with the side chosen by its
 * alliance and facing flip. The results and N/Z flags are exactly what
 * object_getPanelInFlipDirection leaves behind. */
static void get_edge_panel_matching_row(BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 panel_y = object->PanelY;

    call_object_getPanelInFlipDirection(alliance, direction_flip, panel_y);
}

/* object_getEdgePanelMatchingRow(battle object) -> panel, column, row, step, nz (from the callee) */
Next object_getEdgePanelMatchingRow(void) {
    get_edge_panel_matching_row(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_getPanelInFlipDirection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlipDirection_result_object_getPanelInFlipDirection;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result_object_getPanelInFlipDirection call_object_getFlipDirection_object_getPanelInFlipDirection(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result_object_getPanelInFlipDirection){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_battle_findAllianceEdgeColumn_result;
/* register form: generated wrapper: battle_findAllianceEdgeColumn has no typed C interface yet */
static inline call_battle_findAllianceEdgeColumn_result call_battle_findAllianceEdgeColumn(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_findAllianceEdgeColumn);
    return (call_battle_findAllianceEdgeColumn_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool c, v; } call_object_getFirstPanelInDirectionFiltered_result_object_getPanelInFlipDirection;
/* register form: generated wrapper: object_getFirstPanelInDirectionFiltered has no typed C interface yet */
static inline call_object_getFirstPanelInDirectionFiltered_result_object_getPanelInFlipDirection call_object_getFirstPanelInDirectionFiltered_object_getPanelInFlipDirection(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_getFirstPanelInDirectionFiltered);
    return (call_object_getFirstPanelInDirectionFiltered_result_object_getPanelInFlipDirection){ R0, R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; bool c, v; } call_object_isValidPanel_result_object_getPanelInFlipDirection;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_getPanelInFlipDirection call_object_isValidPanel_object_getPanelInFlipDirection(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_getPanelInFlipDirection){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the panel search. */
typedef struct {
    u32 column;      /* panel X, or 0 if none was found */
    u32 row;         /* panel Y if a column was found, else whatever the failing search left in r1 */
    u32 flagValue;   /* value whose N/Z flags the function returns (0 = no usable panel) */
} FlipPanel;

/* In the given row, start at the alliance's edge column and scan against the flip
 * direction for the first panel passing the alliance's panel filter. The result is
 * the panel one step in the flip direction from that one. */
static FlipPanel get_panel_in_flip_direction(u32 alliance, u32 flip, u32 row) {
    FlipPanel result;

    u32 scanDirection = 0 - call_object_getFlipDirection_object_getPanelInFlipDirection(alliance, flip).r0;

    call_battle_findAllianceEdgeColumn_result edge =
        call_battle_findAllianceEdgeColumn(row, alliance, flip);
    if (edge.r0 == 0) {
        result.column = 0;
        result.row = edge.r1;
        result.flagValue = 0;
        return result;
    }

    /* per-alliance pair of panel filter words: required flags, forbidden flags */
    const Rec_byte_800D52C *filter = &byte_800D52C[alliance];
    u32 requiredFlags = filter->unk_00;
    u32 forbiddenFlags = filter->unk_04;

    call_object_getFirstPanelInDirectionFiltered_result_object_getPanelInFlipDirection found =
        call_object_getFirstPanelInDirectionFiltered_object_getPanelInFlipDirection(edge.r0, row, requiredFlags,
                                                     forbiddenFlags, scanDirection);
    if (found.r0 == 0) {
        result.column = 0;
        result.row = found.r1;
        result.flagValue = 0;
        return result;
    }

    /* step back one panel, in the flip direction */
    result.column = call_object_getFlipDirection_object_getPanelInFlipDirection(alliance, flip).r0 + found.r0;
    result.row = row;
    result.flagValue = call_object_isValidPanel_object_getPanelInFlipDirection(result.column, row).r0;
    return result;
}

/* object_getPanelInFlipDirection(r0 = alliance, r1 = flip, r2 = row)
 * -> r0 = column, r1 = row, Z set if there is no valid panel */
Next object_getPanelInFlipDirection(void) {
    u32 savedR4 = R4;   /* r4 carries the scan direction into a callee */
    FlipPanel panel = get_panel_in_flip_direction(R0, R1, R2);
    R0 = panel.column;
    R1 = panel.row;
    R4 = savedR4;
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
typedef struct { u32 row; bool z; bool c; bool v; } call_object_isValidPanel_result_battle_findAllianceEdgeColumn;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_findAllianceEdgeColumn call_object_isValidPanel_battle_findAllianceEdgeColumn(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_findAllianceEdgeColumn){ result.row, result.valid == 0, (u32)result.compared >= (u32)result.limit, ((((u32)result.compared ^ (u32)result.limit) & ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >> 31) != 0 };
}

typedef struct { PanelData *r0; u32 r2, r3; } call_object_getPanelDataOffset_result_battle_findAllianceEdgeColumn;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battle_findAllianceEdgeColumn call_object_getPanelDataOffset_battle_findAllianceEdgeColumn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battle_findAllianceEdgeColumn){ G(PanelData, R0), R2, R3 };
}

/* What the scan leaves behind: the column, the final r1/r2, and a pair of
 * operands whose CMP gives the final C and V flags. */
typedef struct {
    u32 column;
    u32 r1;
    u32 r2;
    u32 cmpLeft;
    u32 cmpRight;
} AllianceEdge;

/* Choose CMP operands that produce the given carry and overflow flags. */
static void operands_for_carry_overflow(bool carry, bool overflow, u32 *left, u32 *right) {
    if (overflow) {
        *left = carry ? 0x80000000u : 0x7FFFFFFFu;
        *right = carry ? 1u : 0xFFFFFFFFu;
    } else {
        *left = 0;
        *right = carry ? 0u : 1u;
    }
}

/* Starting at an alliance's back column in the given row, step toward the other
 * side while the panels still belong to that alliance. The result column is the
 * first panel owned by someone else, or 0 if the scan runs off the field. */
static AllianceEdge find_alliance_edge_column(u32 row, u32 alliance, u32 flip) {
    AllianceEdge edge;

    /* back column: 6 or 1, depending on alliance and field flip */
    u32 column = 6 - (flip ^ alliance) * 5;
    edge.r2 = column;

    u32 step = 0 - call_object_getFlipDirection_battle_findAllianceEdgeColumn(alliance, flip);

    for (;;) {
        call_object_isValidPanel_result_battle_findAllianceEdgeColumn valid = call_object_isValidPanel_battle_findAllianceEdgeColumn(column, row);
        if (valid.z) {
            edge.column = 0;
            edge.r1 = valid.row;
            operands_for_carry_overflow(valid.c, valid.v, &edge.cmpLeft, &edge.cmpRight);
            return edge;
        }

        call_object_getPanelDataOffset_result_battle_findAllianceEdgeColumn panel = call_object_getPanelDataOffset_battle_findAllianceEdgeColumn(column, row);
        u32 owner = panel.r0->Alliance;
        edge.r2 = panel.r2;

        if (owner != alliance) {
            edge.column = column;
            edge.r1 = alliance;
            edge.cmpLeft = owner;
            edge.cmpRight = alliance;
            return edge;
        }

        column += step;
    }
}

/* battle_findAllianceEdgeColumn(r0 = row, r1 = alliance, r2 = flip) -> r0 = column */
Next battle_findAllianceEdgeColumn(void) {
    AllianceEdge edge = find_alliance_edge_column(R0, R1, R2);
    R0 = edge.column;
    R1 = edge.r1;
    R2 = edge.r2;
    SET_FLAGS_CMP(edge.cmpLeft, edge.cmpRight);
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelsInFront_800D58C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 panel_x, object; } call_battle_findPanelXAwayFromEnemies_result;
/* register form: generated wrapper: battle_findPanelXAwayFromEnemies has no typed C interface yet */
static inline call_battle_findPanelXAwayFromEnemies_result call_battle_findPanelXAwayFromEnemies(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_findPanelXAwayFromEnemies);
    return (call_battle_findPanelXAwayFromEnemies_result){ R0, R5 };
}

typedef struct { u32 direction; } call_object_getFrontDirection_result_battle_scanPanelsInFront_800D58C;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_scanPanelsInFront_800D58C call_object_getFrontDirection_battle_scanPanelsInFront_800D58C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_scanPanelsInFront_800D58C){ R0 };
}

typedef struct { u32 count, left1, left2, left3, left4, left5, left6, left7; } call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_result_battle_scanPanelsInFront_800D58C;
/* register form: generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 has no typed C interface yet */
static inline call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_result_battle_scanPanelsInFront_800D58C call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_battle_scanPanelsInFront_800D58C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_countAdjacentPanelsOfOtherAlliance_800D5F0);
    return (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_result_battle_scanPanelsInFront_800D58C){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 is_valid, row; bool z, n; } call_object_isValidPanel_result_battle_scanPanelsInFront_800D58C;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_battle_scanPanelsInFront_800D58C call_object_isValidPanel_battle_scanPanelsInFront_800D58C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_battle_scanPanelsInFront_800D58C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Scans panel columns from a starting column along the object's front direction.
 * Returns the first column that has adjacent panels of the other alliance, or
 * the failed validity check's result once the scan steps off the field.
 * object and object_addr refer to the same battle object; the object left by
 * the starting column search is stored in *object_out. */
static u32 scan_panels_in_front(const BattleObject *object, u32 object_addr, u32 *object_out) {
    call_battle_findPanelXAwayFromEnemies_result start =
        call_battle_findPanelXAwayFromEnemies(object_addr);
    u32 panel_x = start.panel_x;
    u32 alliance = object->Alliance;
    u32 direction = call_object_getFrontDirection_battle_scanPanelsInFront_800D58C(start.object).direction;

    *object_out = start.object;

    for (;;) {
        /* Stop here if this column borders panels of the other alliance. */
        if (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_battle_scanPanelsInFront_800D58C(panel_x, alliance).count != 0)
            return panel_x;

        panel_x += direction;

        /* Stop once the next column is off the field (row 1 is used for the check). */
        call_object_isValidPanel_result_battle_scanPanelsInFront_800D58C check =
            call_object_isValidPanel_battle_scanPanelsInFront_800D58C(panel_x, 1);
        if (check.z)
            return check.is_valid;
    }
}

/* Entry point: r5 = object, returns the scanned panel column in r0.
 * r1 and r3 are left by the last callee, as in the original. */
Next battle_scanPanelsInFront_800D58C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, object;
    R0 = scan_panels_in_front(G(BattleObject, R5), R5, &object);
    R5 = object;
    /* register form: restores r4/r6/r7 that the original pops back from the
     * stack, since the callees wrapped above may leave other values in them */
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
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
static u32 find_panel_x_away_from_enemies(BattleObject *battle_object, BattleObject *battle_object_addr) {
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
        if (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(panel_x, alliance) == 0)
            return panel_x;

        panel_x += step;
    }
}

/* battle_findPanelXAwayFromEnemies(battle object) -> panel X */
Next battle_findPanelXAwayFromEnemies(void) {
    R0 = find_panel_x_away_from_enemies(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_countAdjacentPanelsOfOtherAlliance_800D5F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; } call_object_getPanelDataOffset_result_battle_countAdjacentPanelsOfOtherAlliance_800D5F0;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battle_countAdjacentPanelsOfOtherAlliance_800D5F0 call_object_getPanelDataOffset_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battle_countAdjacentPanelsOfOtherAlliance_800D5F0){ G(PanelData, R0), R1, R2, R3 };
}

#define FIRST_PANEL_ROW 1
#define LAST_PANEL_ROW  3


/* Count the panels in one column (rows 1-3) that do not belong to `alliance`. */
OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance) {
    OtherAlliancePanels result = { 0, 0 };

    for (s32 panel_y = FIRST_PANEL_ROW; panel_y <= LAST_PANEL_ROW; panel_y++) {
        call_object_getPanelDataOffset_result_battle_countAdjacentPanelsOfOtherAlliance_800D5F0 panel =
            call_object_getPanelDataOffset_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(panel_x, panel_y);
        result.last_r1 = panel.r1;

        if (panel.r0 != 0) { /* 0 means there is no panel data here */
            u32 owner = panel.r0->Alliance;
            result.last_r1 = owner;
            if (owner != alliance)
                result.count++;
        }
    }
    return result;
}

/* battle_countAdjacentPanelsOfOtherAlliance_800D5F0(r0 = panel x, r1 = alliance) -> r0 = count */
Next battle_countAdjacentPanelsOfOtherAlliance_800D5F0(void) {
    OtherAlliancePanels result = count_column_panels_of_other_alliance(R0, R1);
    R0 = result.count;
    R1 = result.last_r1;
    SET_FLAGS_ADD(R0, 0); /* the final `mov r0, r5` clears C and V */
    RETURN_TO_CALLER();
}

/* ── object_checkPanelTypeMatchesValue_800D618 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
    u32 lookupX, lookupY, panelOffset;
    bool carry, overflow;
} call_object_getPanelDataOffset_result_object_checkPanelTypeMatchesValue_800D618;

/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_checkPanelTypeMatchesValue_800D618 call_object_getPanelDataOffset_object_checkPanelTypeMatchesValue_800D618(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_checkPanelTypeMatchesValue_800D618){ R0 ? G(PanelData, R0) : NULL, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 matches;
    u32 statusOrVariant;
    u32 alliance;
    u32 compareLeft, compareRight;
} PanelTypeCheck;

/* Preserve the lookup's carry and overflow when no panel was found. */
static void operands_for_carry_overflow_object_checkPanelTypeMatchesValue_800D618(
    bool carry, bool overflow, u32 *left, u32 *right) {
    static const u32 signedMin = 0x80000000u;
    static const u32 signedMax = 0x7FFFFFFFu;
    static const u32 negativeOne = 0xFFFFFFFFu;

    if (carry) {
        if (overflow) {
            *left = signedMin;
            *right = 1;
        } else {
            *left = 0;
            *right = 0;
        }
    } else {
        if (overflow) {
            *left = signedMax;
            *right = negativeOne;
        } else {
            *left = 0;
            *right = 1;
        }
    }
}

/* Check the requested panel status, excluding statuses equal to the alliance. */
static PanelTypeCheck check_panel_type_matches_value(u32 panelX, u32 panelY, u32 wantedType) {
    call_object_getPanelDataOffset_result_object_checkPanelTypeMatchesValue_800D618 lookup =
        call_object_getPanelDataOffset_object_checkPanelTypeMatchesValue_800D618(panelX, panelY);
    PanelTypeCheck result = {0};
    PanelData *panel = lookup.panel;

    if (panel == NULL) {
        /* A missing panel leaves the lookup's other results unchanged. */
        result.statusOrVariant = lookup.lookupX;
        result.alliance = lookup.lookupY;
        operands_for_carry_overflow_object_checkPanelTypeMatchesValue_800D618(
            lookup.carry, lookup.overflow, &result.compareLeft, &result.compareRight);
        return result;
    }

    result.statusOrVariant = panel->StatusOrVariant;
    result.alliance = panel->Alliance;

    result.compareLeft = result.statusOrVariant;
    result.compareRight = result.alliance;
    if (result.statusOrVariant == result.alliance)
        return result;

    result.compareRight = wantedType;
    if (result.statusOrVariant == wantedType)
        result.matches = 1;

    return result;
}

Next object_checkPanelTypeMatchesValue_800D618(void) {
    PanelTypeCheck check = check_panel_type_matches_value(R0, R1, R2);
    R0 = check.matches;
    R1 = check.statusOrVariant;
    R2 = check.alliance;
    SET_FLAGS_CMP(check.compareLeft, check.compareRight);
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelGroupNeighborhoodAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_battle_checkPanelGroupAlliance_result;
/* register form: generated wrapper: battle_checkPanelGroupAlliance has no typed C interface yet */
static inline call_battle_checkPanelGroupAlliance_result call_battle_checkPanelGroupAlliance(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkPanelGroupAlliance);
    return (call_battle_checkPanelGroupAlliance_result){ R0, R4, R5, R6 };
}

/* Panel info table at unk_2034010: 8-byte entries indexed by panel group,
 * where the first byte is the group's alliance. */
#define PANEL_GROUP_ENTRY_SIZE 8

/* Returns 0 when the group belongs to `alliance` and both neighbouring groups
 * (group - 1 and group + 1) pass battle_checkPanelGroupAlliance, else 1. */
static u32 check_panel_group_neighborhood_alliance(u32 group, u32 alliance) {
    u32 entry = A_unk_2034010 + PANEL_GROUP_ENTRY_SIZE * group;

    if (LD8(entry) != alliance)
        return 1;
    if (call_battle_checkPanelGroupAlliance(group - 1, alliance).r0 != 0)
        return 1;
    if (call_battle_checkPanelGroupAlliance(group + 1, alliance).r0 != 0)
        return 1;
    return 0;
}

/* battle_checkPanelGroupNeighborhoodAlliance(r0 = group, r1 = alliance) -> r0 */
Next battle_checkPanelGroupNeighborhoodAlliance(void) {
    R0 = check_panel_group_neighborhood_alliance(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_800D668 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool c, v; } call_object_isValidPanel_result_sub_800D668;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_sub_800D668 call_object_isValidPanel_sub_800D668(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_sub_800D668){ R0, R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4; bool c, v; } call_object_checkPanelTypeMatchesValue_800D618_result;
/* register form: generated wrapper: object_checkPanelTypeMatchesValue_800D618 has no typed C interface yet */
static inline call_object_checkPanelTypeMatchesValue_800D618_result call_object_checkPanelTypeMatchesValue_800D618(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_checkPanelTypeMatchesValue_800D618);
    return (call_object_checkPanelTypeMatchesValue_800D618_result){ R0, R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_checkPanelGroupAlliance_result_sub_800D668;
/* register form: generated wrapper: battle_checkPanelGroupAlliance has no typed C interface yet */
static inline call_battle_checkPanelGroupAlliance_result_sub_800D668 call_battle_checkPanelGroupAlliance_sub_800D668(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkPanelGroupAlliance);
    return (call_battle_checkPanelGroupAlliance_result_sub_800D668){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for a CMP whose carry and overflow flags match the given values.
 * Lets the adapter reproduce flags left by a callee without branching. */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_sub_800D668;

/* What the search leaves behind: r0 result, r3 as the original leaves it,
 * and the CMP operands that reproduce the carry/overflow flags. */

static CmpOperands_sub_800D668 cmp_operands_for_flags_sub_800D668(bool carry, bool overflow) {
    CmpOperands_sub_800D668 ops;
    /* SUBS a, b gives C = (a >= b unsigned) and V = signed overflow. */
    if (carry) {
        ops.a = overflow ? 0x80000000u : 1u;
        ops.b = 1u;
    } else {
        ops.a = overflow ? 0x7FFFFFFFu : 0u;
        ops.b = overflow ? 0xFFFFFFFFu : 1u;
    }
    return ops;
}

static PanelScanResult_sub_800D668 panel_scan_result(u32 result, u32 r3, CmpOperands_sub_800D668 flags) {
    PanelScanResult_sub_800D668 res;
    res.result = result;
    res.r3 = r3;
    res.flag_a = flags.a;
    res.flag_b = flags.b;
    return res;
}

/* Searches along the row from `start`: first in one direction, then the other.
 * If the panel at `start` does not have the wanted type, returns 1 at once.
 * Each step checks that the panel is valid, then that its type matches `wanted`
 * (which ends that sweep), then the alliance check (which returns 1).
 * Returns 0 when both sweeps end without the alliance check firing. */
PanelScanResult_sub_800D668 search_row_for_panel(u32 start, u32 context, u32 wanted) {
    u32 entry_byte = LD8(A_unk_2034010 + 8u * start);
    u32 r3 = entry_byte;                        /* holds the panel byte until a callee overwrites it */
    CmpOperands_sub_800D668 flags = { entry_byte, wanted }; /* flags of CMP r3, r2 */
    u32 step = 1;                               /* first sweep is +1, then -1 */
    bool reversed = false;

    if (entry_byte != wanted)
        return panel_scan_result(1, r3, flags);

    for (;;) {
        u32 pos = start;
        for (;;) {
            pos += step;

            call_object_isValidPanel_result_sub_800D668 valid = call_object_isValidPanel_sub_800D668(pos, context);
            flags = cmp_operands_for_flags_sub_800D668(valid.c, valid.v);
            if (valid.r0 == 0)
                break;                          /* no valid panel here: end this sweep */

            call_object_checkPanelTypeMatchesValue_800D618_result typed =
                call_object_checkPanelTypeMatchesValue_800D618(pos, context, wanted);
            r3 = typed.r3;
            flags = cmp_operands_for_flags_sub_800D668(typed.c, typed.v);
            if (typed.r0 != 0)
                break;                          /* type matches: end this sweep */

            call_battle_checkPanelGroupAlliance_result_sub_800D668 group =
                call_battle_checkPanelGroupAlliance_sub_800D668(pos, wanted);
            r3 = group.r3;
            flags = cmp_operands_for_flags_sub_800D668(group.c, group.v);
            if (group.r0 != 0)
                return panel_scan_result(1, r3, flags);
        }

        if (reversed)
            return panel_scan_result(0, r3, flags);

        step = 0u - step;                       /* reverse direction for the second sweep */
        reversed = true;
    }
}

/* sub_800D668(r0 = start, r1 = context, r2 = wanted) -> r0 */
Next sub_800D668(void) {
    PanelScanResult_sub_800D668 scan = search_row_for_panel(R0, R1, R2);
    R0 = scan.result;
    R3 = scan.r3;
    SET_FLAGS_CMP(scan.flag_a, scan.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelGroupAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result_battle_checkPanelGroupAlliance;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battle_checkPanelGroupAlliance call_object_getPanelDataOffset_battle_checkPanelGroupAlliance(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battle_checkPanelGroupAlliance){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_checkPanelGroupAlliance: 0800D6CC-0800D700 THUMB, bn6f object.s:4488
 *
 * Returns r0 = 1 if the panels in columns 1..3 of `group` all belong to the
 * alliance recorded for that group in unk_2034010 (8-byte entries), and that
 * alliance equals `alliance`. Otherwise returns 0.
 */


static PanelGroupCheck make_result(u32 result, u32 r1, u32 r2, u32 r3,
                                   u32 lhs, u32 rhs) {
    PanelGroupCheck out;
    out.r0 = result;
    out.r1 = r1;
    out.r2 = r2;
    out.r3 = r3;
    out.cmp_lhs = lhs;
    out.cmp_rhs = rhs;
    out.nz_result = lhs - rhs;   /* N and Z of a CMP lhs, rhs */
    return out;
}

/* Operands whose subtraction (lhs - rhs) gives the requested carry and overflow. */
static void flag_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (c) {
        *lhs = v ? 0x80000000u : 1u;
        *rhs = v ? 1u : 0u;
    } else {
        *lhs = v ? 0x7FFFFFFFu : 0u;
        *rhs = v ? 0xFFFFFFFFu : 1u;
    }
}

PanelGroupCheck check_panel_group_alliance(u32 group, u32 alliance) {
    u32 offset = 8 * group;
    u32 entry = A_unk_2034010 + offset;
    u32 group_alliance = LD8(entry);

    /* Output r2/r3 stay as the table lookup until a panel lookup runs. */
    u32 last_r2 = offset;
    u32 last_r3 = entry;

    /* Group's alliance must match the requested one. */
    if (group_alliance != alliance)
        return make_result(0, alliance, last_r2, last_r3, group_alliance, alliance);

    /* Check the panels in columns 1..3. */
    u32 col = 1;
    while (col <= 3) {
        call_object_getPanelDataOffset_result_battle_checkPanelGroupAlliance panel =
            call_object_getPanelDataOffset_battle_checkPanelGroupAlliance(group, col);
        last_r2 = panel.r2;
        last_r3 = panel.r3;

        if (panel.r0 == 0) {
            /* No panel here. TST r0, r0 sets N=0 and Z=1 and leaves C and V
             * as the callee left them. */
            PanelGroupCheck out = make_result(0, panel.r1, last_r2, last_r3, 0, 0);
            flag_operands_for_cv(panel.c, panel.v, &out.cmp_lhs, &out.cmp_rhs);
            out.nz_result = 0;
            return out;
        }

        u32 panel_alliance = panel.r0->Alliance;
        if (panel_alliance != group_alliance)
            return make_result(0, panel_alliance, last_r2, last_r3,
                               panel_alliance, group_alliance);
        col++;
    }

    /* All three matched. r1 holds the last panel's alliance, which equals
     * group_alliance. The last compare was 4 against 3. */
    return make_result(1, group_alliance, last_r2, last_r3, 4, 3);
}

/* battle_checkPanelGroupAlliance(r0 = group, r1 = alliance) -> r0, r1, r2, r3 */
Next battle_checkPanelGroupAlliance(void) {
    PanelGroupCheck out = check_panel_group_alliance(R0, R1);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_CMP(out.cmp_lhs, out.cmp_rhs);
    SET_FLAGS_NZ(out.nz_result);
    RETURN_TO_CALLER();
}

/* ── object_countPanelEntriesWithByte3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getPanelDataOffset_result_object_countPanelEntriesWithByte3;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_countPanelEntriesWithByte3 call_object_getPanelDataOffset_object_countPanelEntriesWithByte3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_countPanelEntriesWithByte3){ R0 };
}

/* Count how many of the object's panel entries (indices 1..3) have byte 3 equal to target. */
static u32 count_panel_entries_with_byte3(u32 object, u32 target) {
    u32 count = 0;
    for (u32 index = 1; index <= 3; index++) {
        u32 panel = call_object_getPanelDataOffset_object_countPanelEntriesWithByte3(object, index).r0;
        if ((u32)LD8(panel + 3) == target)
            count++;
    }
    return count;
}

/* object_countPanelEntriesWithByte3(r0 = object, r1 = target) -> r0 = match count */
Next object_countPanelEntriesWithByte3(void) {
    R0 = count_panel_entries_with_byte3(R0, R1);
    RETURN_TO_CALLER();
}

/* ── convertBattleObjectXYToPanelXY_800E24C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 panel_x, panel_y, leftover_a, leftover_b, object, preserved; } call_convertXYToPanelXY_800E258_result;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result){ R0, R1, R2, R3, R5, R6 };
}

/* Panel (column, row) coordinates on the battle field. */

/* Converts a battle object's pixel X/Y position to panel X/Y.
 * The header declares X and Y as 16-bit members, but this function reads the full
 * 32-bit word starting at each one, so the member addresses are read as words.
 * Plain member reads would drop the upper halves. The header's X/Y types are worth
 * reviewing. */
PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj) {
    u32 x = *(const u32 *)&obj->X;
    u32 y = *(const u32 *)&obj->Y;
    call_convertXYToPanelXY_800E258_result converted = call_convertXYToPanelXY_800E258(x, y);
    PanelXY_convertBattleObjectXYToPanelXY_800E24C panel = { converted.panel_x, converted.panel_y };
    return panel;
}

/* convertBattleObjectXYToPanelXY_800E24C: r5 = battle object -> r0 = panel X, r1 = panel Y.
 * r5 is preserved. */
Next convertBattleObjectXYToPanelXY_800E24C(void) {
    PanelXY_convertBattleObjectXYToPanelXY_800E24C panel = convert_battle_object_to_panel_xy(G(BattleObject, R5));
    R0 = panel.panel_x;
    R1 = panel.panel_y;
    RETURN_TO_CALLER();
}

/* ── convertXYToPanelXY_800E258 ── */
#define SWI_DIV       6
#define PANEL_WIDTH   0x28
#define PANEL_HEIGHT  0x18
#define PANEL_BIAS_X  0xA0   /* shifts world X so that it divides into panel columns */
#define PANEL_BIAS_Y  0x20   /* shifts world Y so that it divides into panel rows */

typedef struct {
    u32 column;
    u32 row;
} PanelPosition;

/* BIOS Div: signed numerator / denominator, returning the quotient.
 * It also leaves the BIOS's r3 result behind, which is an output of this function. */
static u32 bios_div(s32 numerator, s32 denominator) { /* register form: a BIOS call (svc SWI_DIV) (noted by the tool) */
    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(SWI_DIV);
    return R0;
}

/* Convert a 16.16 fixed-point field position into battle panel coordinates. */
static PanelPosition position_to_panel(s32 x, s32 y) {
    PanelPosition panel;

    panel.column = bios_div((x >> 16) + PANEL_BIAS_X, PANEL_WIDTH);
    panel.row = bios_div((y >> 16) + PANEL_BIAS_Y, PANEL_HEIGHT);
    return panel;
}

/* convertXYToPanelXY_800E258(r0 = X, r1 = Y) -> r0 = panel column, r1 = panel row */
Next convertXYToPanelXY_800E258(void) {
    PanelPosition panel = position_to_panel((s32)R0, (s32)R1);
    R0 = panel.column;
    R1 = panel.row;
    SET_FLAGS_ADD(R1, 0);
    RETURN_TO_CALLER();
}

/* ── object_getCoordinatesForPanels ── */
/* Panel-to-screen coordinate conversion.
 * A panel column is scaled by 40 px and a row by 24 px. Each result is a
 * 16.16 fixed-point position offset by the screen origin (X -140 px, Y -20 px). */
#define PANEL_STRIDE_X    0x28
#define PANEL_STRIDE_Y    0x18
#define PANEL_X_ORIGIN    0xFF740000u   /* -140 px, 16.16 */
#define PANEL_Y_ORIGIN    0xFFEC0000u   /* -20 px, 16.16 */


PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row) {
    /* The original sign-extends the low byte of each argument. */
    s32 col = (s8)column;
    s32 rowIndex = (s8)row;
    PanelPos_object_getCoordinatesForPanels pos;

    pos.x = ((col * PANEL_STRIDE_X) << 16) + PANEL_X_ORIGIN;
    pos.yOffset = (rowIndex * PANEL_STRIDE_Y) << 16;
    pos.y = pos.yOffset + PANEL_Y_ORIGIN;
    return pos;
}

/* object_getCoordinatesForPanels(r0 = column, r1 = row) -> r0 = x, r1 = y, r2 = Y origin */
Next object_getCoordinatesForPanels(void) {
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(R0, R1);
    R0 = pos.x;
    R1 = pos.y;
    R2 = PANEL_Y_ORIGIN;
    SET_FLAGS_ADD(pos.yOffset, PANEL_Y_ORIGIN);   /* the final ADDS sets nz, c, v */
    RETURN_TO_CALLER();
}

/* ── object_setCoordinatesFromPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_setCoordinatesFromPanels: 0800E29C-0800E2AC THUMB, bn6f object.s:4912
 * Reads the object's panel X/Y, converts them to pixel coordinates via
 * object_getCoordinatesForPanels, and stores the result in the object.
 * The flags and r0-r2 are left as the callee left them. */
void set_coordinates_from_panels(BattleObject *battleObject) {
    u8 panelX = battleObject->PanelX;
    u8 panelY = battleObject->PanelY;

    call_object_getCoordinatesForPanels_result coords =
        call_object_getCoordinatesForPanels(panelX, panelY);

    battleObject->XCoord = coords.r0;
    battleObject->YCoord = coords.r1;
}

/* object_setCoordinatesFromPanels(r5 = battle object) */
Next object_setCoordinatesFromPanels(void) {
    set_coordinates_from_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setPanelsFromCoordinates ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6; bool z, n, c, v; } call_convertXYToPanelXY_800E258_result_object_setPanelsFromCoordinates;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result_object_setPanelsFromCoordinates call_convertXYToPanelXY_800E258_object_setPanelsFromCoordinates(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result_object_setPanelsFromCoordinates){ R0, R1, R2, R3, G(BattleObject, R5), R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_setPanelsFromCoordinates: 0800E2AC-0800E2C0 THUMB.
 * Reads the object's X and Y, converts them to panel coordinates, and stores
 * the result in PanelX/PanelY. Returns the object's Z, which the original
 * leaves in r2 for the caller (the conversion does not change r2). */
u32 set_panels_from_object(BattleObject *obj) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;

    /* The conversion takes only X and Y; Z is left in r2 across the call. */
    call_convertXYToPanelXY_800E258_result_object_setPanelsFromCoordinates panel =
        call_convertXYToPanelXY_800E258_object_setPanelsFromCoordinates(x, y);

    /* The original stores through the r5 the conversion leaves behind. */
    panel.r5->PanelX = panel.r0;
    panel.r5->PanelY = panel.r1;

    return z;
}

/* object_setPanelsFromCoordinates: r5 = object -> panel X/Y stored, r2 = object's Z, returns to caller */
Next object_setPanelsFromCoordinates(void) {
    R2 = set_panels_from_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_getEnemyDirection ── */
/* object_getEnemyDirection (0800E2C0): returns +1 for the player side and -1 for the enemy side.
 * Computes 1 - 2*alliance. The original's final NEG is an RSBS from 0, so N/Z/C/V come from
 * 0 - operand, where operand = 2*alliance - 1 and the result is its negation. */

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 operand = (alliance << 1) - 1;
    DirectionResult result;
    result.direction = 0 - operand;
    result.operand = operand;
    return result;
}

/* object_getEnemyDirection(r5 = object) -> r0 = direction; sets C and V as the final NEG does */
Next object_getEnemyDirection(void) {
    DirectionResult d = get_alliance_direction_object_getEnemyDirection(G(BattleObject, R5));
    R0 = d.direction;
    SET_FLAGS_CMP((u32)0, d.operand);
    RETURN_TO_CALLER();
}

/* ── object_getAllianceDirection ── */
/* Returns 2*alliance - 1. The original negates this value to get the direction. */
u32 alliance_direction_offset(u32 alliance) {
    return (alliance << 1) - 1;
}

/* object_getAllianceDirection(r0 = alliance) -> r0 = -(2*alliance - 1).
 * Flags come from the final NEG, which is the same as CMP 0, offset. */
Next object_getAllianceDirection(void) {
    u32 offset = alliance_direction_offset(R0);
    R0 = 0u - offset;
    SET_FLAGS_CMP(0u, offset);
    RETURN_TO_CALLER();
}

/* ── object_getFrontDirection ── */
/* object_getFrontDirection: 0800E2CA-0800E2CE THUMB, bn6f object.s:4966
 * Reads the alliance and direction-flip bytes of the battle object, then
 * computes the flip value that object_getFlipDirection returns (the logic is
 * inlined here since it is pure arithmetic on the two bytes).
 *
 * The facing multiplier is +1 or -1, the direction flip byte is returned as
 * loaded, and the flags come from the final negation (0 - pre_negation). */


FrontDirection front_direction_of(BattleObject *obj) {
    FrontDirection out;
    u32 alliance = obj->Alliance;
    u32 dir_flip = obj->DirectionFlip;

    /* Differing flags give a nonzero XOR; the shift and -1 map it to
     * the value that the original negates. */
    u32 shifted = (alliance ^ dir_flip) << 1;
    s32 pre_neg = shifted - 1;

    out.facing_multiplier = -pre_neg;
    out.direction_flip = dir_flip;
    out.pre_negation = pre_neg;
    return out;
}

/* object_getFrontDirection(object) -> facing multiplier, direction flip;
 * flags as RSBS 0, pre_negation */
Next object_getFrontDirection(void) {
    FrontDirection res = front_direction_of(G(BattleObject, R5));
    R0 = res.facing_multiplier;
    R1 = res.direction_flip;
    SET_FLAGS_CMP(0, res.pre_negation);
    RETURN_TO_CALLER();
}

/* ── object_getFlipDirection ── */
/* object_getFlipDirection: returns 1 - 2 * (a ^ b) in 32-bit arithmetic.
 * This is +1 when the two flip values agree and -1 when they differ,
 * for values that are 0 or 1 (the only inputs the callers use). */
u32 flip_direction(u32 a, u32 b) {
    u32 differs = a ^ b;
    u32 doubled = differs << 1;    /* 2 * (a ^ b)   */
    u32 minus_one = doubled - 1;   /* 2 * (a ^ b) - 1 */
    return 0u - minus_one;         /* negate: 1 - 2 * (a ^ b) */
}

/* object_getFlipDirection(r0 = a, r1 = b) -> r0; flags as set by the final NEG (0 - x). */
Next object_getFlipDirection(void) {
    R0 = flip_direction(R0, R1);
    /* NEG sets flags from 0 - x, where x = 0 - R0 is the pre-negation value. */
    SET_FLAGS_CMP(0, 0u - R0);
    RETURN_TO_CALLER();
}

/* ── object_subtractHP ── */
/* Result of subtracting damage from an object's HP.
 * old_hp: HP before the hit, zero-extended (the flags come from old_hp - damage).
 * new_hp: HP after the hit, clamped at zero. */

/* Subtract damage from an object's HP, clamping at zero.
 * The subtraction is done in 32 bits, and the clamp applies when the
 * signed result would be negative. */
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage) {
    HPSubtractResult res;
    u32 difference;
    bool still_alive;

    res.old_hp = object->HP;
    difference = res.old_hp - damage;
    still_alive = (s32)res.old_hp >= (s32)damage;

    /* Clamp HP at zero instead of going negative */
    res.new_hp = still_alive ? difference : 0;
    object->HP = res.new_hp;
    return res;
}

/* object_subtractHP(r0 = damage, r5 = object) -> r1 = new HP; flags from old HP - damage */
Next object_subtractHP(void) {
    HPSubtractResult res = subtract_object_hp(G(BattleObject, R5), R0);
    SET_FLAGS_CMP(res.old_hp, R0);
    R1 = res.new_hp;
    RETURN_TO_CALLER();
}

/* ── object_addHP ── */
/* Adds amount to a battle object's HP and clamps the result to its max HP.
 * The original compares as signed values (ble), so the comparison is signed too. */
void object_add_hp(BattleObject *object, s32 amount) {
    u32 hp = object->HP;
    s32 new_hp = hp + amount;
    s32 max_hp = object->MaxHP;

    if (new_hp > max_hp)
        new_hp = max_hp;
    object->HP = new_hp;
}

/* object_addHP(r0 = amount, r5 = battle object). No results or flags. */
Next object_addHP(void) {
    object_add_hp(G(BattleObject, R5), (s32)R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_applyHPAndHandleSpecial_800E2FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_getTable2036720EntryFields_802CE78_result_battleObject_applyHPAndHandleSpecial_800E2FC;
/* register form: generated wrapper: getTable2036720EntryFields_802CE78 has no typed C interface yet */
static inline call_getTable2036720EntryFields_802CE78_result_battleObject_applyHPAndHandleSpecial_800E2FC call_getTable2036720EntryFields_802CE78_battleObject_applyHPAndHandleSpecial_800E2FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(getTable2036720EntryFields_802CE78);
    return (call_getTable2036720EntryFields_802CE78_result_battleObject_applyHPAndHandleSpecial_800E2FC){ R0, R2, R3 };
}

void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP(u32 r0, u32 object) {
    object_add_hp(G(BattleObject, object), (s32)r0);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_applyHPAndHandleSpecial_800E2FC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_applyHPAndHandleSpecial_800E2FC call_PlaySoundEffect_battleObject_applyHPAndHandleSpecial_800E2FC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_applyHPAndHandleSpecial_800E2FC){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3, r4, r5, r6; } call_sub_80E37D2_result;
/* register form: generated wrapper: sub_80E37D2 has no typed C interface yet */
static inline call_sub_80E37D2_result call_sub_80E37D2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E37D2);
    return (call_sub_80E37D2_result){ R0, R3, R4, R5, R6 };
}

typedef struct { u32 r3, r4; } call_battle_queueEffectRequest_result;
/* register form: generated wrapper: battle_queueEffectRequest has no typed C interface yet */
static inline call_battle_queueEffectRequest_result call_battle_queueEffectRequest(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_queueEffectRequest);
    return (call_battle_queueEffectRequest_result){ R3, R4 };
}

void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY, Toolkit *toolkit);
/* generated wrapper: battle_spawnPanelEffectWithSound_800ABC6 calls its typed function spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6 directly (C values, no guest registers) */
static inline void call_sub_800ABC6_battleObject_applyHPAndHandleSpecial_800E2FC(u32 panelX, u32 panelY) {
    spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(panelX, panelY, &eToolkit);
}

typedef struct { u32 r1, r2; bool c, v; } call_battle_clearImpactSlot_result;
/* register form: generated wrapper: battle_clearImpactSlot has no typed C interface yet */
static inline call_battle_clearImpactSlot_result call_battle_clearImpactSlot(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearImpactSlot);
    return (call_battle_clearImpactSlot_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Damage/heal a battle object. If special handling is requested and the opposing
 * side's table entry is 0xBD, the HP change is turned into a special effect
 * request instead of being applied: a value of hp + 0x1E0000 goes to sub_80E37D2,
 * the effect is queued on the object's panel, the panel is processed, and the
 * opponent's impact slot is cleared. Otherwise the HP is applied with a hit spark
 * and sound.
 * Returns 1 if the special path was taken, 0 if HP was applied normally. */
static u32 apply_hp_and_handle_special(u32 hp, u32 checkSpecial, u32 savedR4, BattleObject *obj) {
    if (checkSpecial != 0) {
        u32 opponent = obj->Alliance ^ 1;
        call_getTable2036720EntryFields_802CE78_result_battleObject_applyHPAndHandleSpecial_800E2FC entry =
            call_getTable2036720EntryFields_802CE78_battleObject_applyHPAndHandleSpecial_800E2FC(opponent);

        if (entry.r0 == 0xBD) {
            u32 panelX = obj->PanelX;
            u32 panelY = obj->PanelY;
            call_sub_80E37D2_result special =
                call_sub_80E37D2(panelX, panelY, 0, entry.r3, savedR4, (uintptr_t)obj,
                                 hp + (0x1E << 16), entry.r0);

            call_battle_queueEffectRequest(obj->Alliance, 1,
                                           special.r0, special.r4, (uintptr_t)obj);

            call_sub_800ABC6_battleObject_applyHPAndHandleSpecial_800E2FC(obj->PanelX,
                             obj->PanelY);

            call_battle_clearImpactSlot(obj->Alliance ^ 1);
            return 1;
        }
    }

    /* Normal path: apply the HP change, spawn a hit effect at the object's
     * position (three words at +0x34), and play the hit sound. */
    call_object_addHP(hp, (uintptr_t)obj);
    call_spawn_t1_0x0_EffectObject_result spawned =
        call_spawn_t1_0x0_EffectObject(obj->XCoord, obj->YCoord,
                                       obj->ZCoord, 6);
    call_PlaySoundEffect_battleObject_applyHPAndHandleSpecial_800E2FC(SOUND_UNK_8A, spawned.r2);
    return 0;
}

/* battleObject_applyHPAndHandleSpecial_800E2FC(r0 = hp delta, r1 = check special,
 *   r5 = battle object) -> r0 = 1 if special effect path taken, else 0.
 * The original pushes/pops r4, r6, r7, so they are restored after the callees. */
Next battleObject_applyHPAndHandleSpecial_800E2FC(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R0 = apply_hp_and_handle_special(R0, R1, savedR4, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_applyHPRecovery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_getTable2036720EntryFields_802CE78_result_battle_applyHPRecovery;
/* register form: generated wrapper: getTable2036720EntryFields_802CE78 has no typed C interface yet */
static inline call_getTable2036720EntryFields_802CE78_result_battle_applyHPRecovery call_getTable2036720EntryFields_802CE78_battle_applyHPRecovery(u32 r0) {
    R0 = r0;
    GUEST_CALL(getTable2036720EntryFields_802CE78);
    return (call_getTable2036720EntryFields_802CE78_result_battle_applyHPRecovery){ R0, R2, R3 };
}

void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP_battle_applyHPRecovery(u32 r0, u32 object) {
    object_add_hp(G(BattleObject, object), (s32)r0);
}

typedef struct { u32 r3, r5; } call_spawn_t1_0x0_EffectObject_result_battle_applyHPRecovery;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_applyHPRecovery call_spawn_t1_0x0_EffectObject_battle_applyHPRecovery(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_applyHPRecovery){ R3, R5 };
}

typedef struct { u32 r0, r3, r4, r5, r6; } call_sub_80E37D2_result_battle_applyHPRecovery;
/* register form: generated wrapper: sub_80E37D2 has no typed C interface yet */
static inline call_sub_80E37D2_result_battle_applyHPRecovery call_sub_80E37D2_battle_applyHPRecovery(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E37D2);
    return (call_sub_80E37D2_result_battle_applyHPRecovery){ R0, R3, R4, R5, R6 };
}

typedef struct { u32 r3, r4; } call_battle_queueEffectRequest_result_battle_applyHPRecovery;
/* register form: generated wrapper: battle_queueEffectRequest has no typed C interface yet */
static inline call_battle_queueEffectRequest_result_battle_applyHPRecovery call_battle_queueEffectRequest_battle_applyHPRecovery(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_queueEffectRequest);
    return (call_battle_queueEffectRequest_result_battle_applyHPRecovery){ R3, R4 };
}

void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY, Toolkit *toolkit);
/* generated wrapper: battle_spawnPanelEffectWithSound_800ABC6 calls its typed function spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6 directly (C values, no guest registers) */
static inline void call_sub_800ABC6_battle_applyHPRecovery(u32 panelX, u32 panelY) {
    spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(panelX, panelY, &eToolkit);
}

/* register form: generated wrapper: battle_clearImpactSlot has no typed C interface yet */
static inline void call_battle_clearImpactSlot_battle_applyHPRecovery(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearImpactSlot);
}

#define ANTI_RECOVERY_ID      0xBD        /* opponent's entry that turns healing into damage */
#define ANTI_RECOVERY_FLAGS   0x1E0000    /* added to the amount when it is dealt as damage */
#define RECOVERY_EFFECT_ID    6
#define OBJECT_POSITION       0x34        /* x, y, z words of a battle object */

/* Heal the battle object `object` by `amount`, with a recovery effect.
 * If `can_be_countered` and the opposing side has AntiRecovery set, the heal is
 * turned into an attack on the healer instead. Returns true if it was countered.
 * `r4` is the caller's r4, which is handed on to the attack. */
static bool apply_hp_recovery(u32 amount, u32 can_be_countered, u32 r4, BattleObject *object) {
    if (can_be_countered != 0) {
        u32 opponent = object->Alliance ^ 1;
        call_getTable2036720EntryFields_802CE78_result_battle_applyHPRecovery trap =
            call_getTable2036720EntryFields_802CE78_battle_applyHPRecovery(opponent);

        if (trap.r0 == ANTI_RECOVERY_ID) {
            /* spawn the counter-attack on the healer's panel */
            call_sub_80E37D2_result_battle_applyHPRecovery attack = call_sub_80E37D2_battle_applyHPRecovery(
                object->PanelX,
                object->PanelY,
                0,
                trap.r3,
                r4,
                (uintptr_t)object,
                amount + ANTI_RECOVERY_FLAGS,
                trap.r0);

            call_battle_queueEffectRequest_battle_applyHPRecovery(object->Alliance, 1,
                                           attack.r0, attack.r4, attack.r5);
            call_sub_800ABC6_battle_applyHPRecovery(object->PanelX,
                             object->PanelY);
            call_battle_clearImpactSlot_battle_applyHPRecovery(object->Alliance ^ 1);
            return true;
        }
    }

    /* normal recovery: add the HP and show the effect at the object's position */
    call_object_addHP_battle_applyHPRecovery(amount, (uintptr_t)object);
    call_spawn_t1_0x0_EffectObject_battle_applyHPRecovery(object->XCoord,
                                   object->YCoord,
                                   object->ZCoord,
                                   RECOVERY_EFFECT_ID);
    return false;
}

/* battle_applyHPRecovery(r0 = amount, r1 = can be countered, r5 = battle object) -> r0 = countered */
Next battle_applyHPRecovery(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R0 = apply_hp_recovery(R0, R1, R4, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE ── */
/* Final damage is the sum of the five PanelDamage1..5 halfwords of the
 * battle object's collision data. The sum is stored as FinalDamage, and the
 * PanelDamage6 halfword is returned alongside it. */
typedef struct {
    u32 finalDamage;     /* 32-bit sum of PanelDamage1..5 (stored as 16 bits) */
    u32 panel6Damage;    /* halfword PanelDamage6, read after the store */
    u32 collisionData;   /* the battle object's collision data pointer */
} FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE;

static FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE calc_final_damage_from_panel_damage(BattleObject *battleObject) {
    FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE res;
    CollisionData *collisionData = battleObject->CollisionDataPtr;

    /* Sum the five panel damage values, in the same order as the game reads them. */
    u32 sum = collisionData->PanelDamage1
            + collisionData->PanelDamage2
            + collisionData->PanelDamage3
            + collisionData->PanelDamage4
            + collisionData->PanelDamage5;

    /* Store the total as FinalDamage, then read PanelDamage6. */
    collisionData->FinalDamage = sum;
    res.finalDamage = sum;
    res.panel6Damage = collisionData->PanelDamage6;
    res.collisionData = (uintptr_t)collisionData;
    return res;
}

/* calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE
 * (battle object from the object register) -> final damage, PanelDamage6, and the
 * collision data pointer. */
Next calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE(void) {
    FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE res = calc_final_damage_from_panel_damage(G(BattleObject, R5));
    R0 = res.finalDamage;
    R1 = res.panel6Damage;
    R3 = res.collisionData;
    RETURN_TO_CALLER();
}

/* ── object_calculateFinalDamage1 ── */
/* register form: calls object_getPanelDataOffset outside this file, which has no typed C interface yet */
static PanelData *get_panel_data_offset(u32 panel_x, u32 panel_y) {
    R0 = panel_x;
    R1 = panel_y;
    GUEST_CALL(object_getPanelDataOffset);
    return G(PanelData, R0);
}

/* register form: calls battleObject_accumulateFinalDamageUpperBound_802CE10 outside this file, which has no typed C interface yet */
static u32 clamp_final_damage(u32 damage) {
    R0 = damage;
    GUEST_CALL(battleObject_accumulateFinalDamageUpperBound_802CE10);
    return R0;
}

/* Sum the object's five panel-damage entries into its final damage.
 * On holy panels (panel type 5) each entry is halved, rounding up
 * ((damage + 1) >> 1); on normal panels the entries are summed as-is.
 * The total is passed through battleObject_accumulateFinalDamageUpperBound_802CE10 (damage caps etc.) and stored
 * into oCollisionData_FinalDamage.
 * Returns the CollisionDataPtr so the adapter can reproduce the flags of
 * the original's final `add r3, #oCollisionData_FinalDamage`.
 * Leaves r2 as battleObject_accumulateFinalDamageUpperBound_802CE10 left it (callers read it from there). */
static u32 total_panel_damage(BattleObject *object_ptr) {
    CollisionData *collision = object_ptr->CollisionDataPtr;

    PanelData *panel = get_panel_data_offset(object_ptr->PanelX,
                                      object_ptr->PanelY);

    u32 holy_shift = 0;
    if (panel->Type == 5)      /* holy panel? */
        holy_shift = 1;

    /* (1 << shift) - 1: the +1 added before halving so it rounds up */
    u32 holy_bonus = (1u << holy_shift) - 1u;

    u32 total = 0;
    u32 entry = (uintptr_t)collision + oCollisionData_PanelDamage1;
    for (int i = 0; i < 5; i++) {
        u32 dmg = (LD16(entry) + holy_bonus) >> holy_shift;
        ST16(entry, dmg);
        total += dmg;
        entry += 2;
    }

    total = clamp_final_damage(total);

    u16 *final_ptr = &collision->FinalDamage;
    *final_ptr = total;
    return (uintptr_t)collision;
}

/* object_calculateFinalDamage1(r4 = scratch in, r5 = object, r6 = scratch in, lr)
 * -> r4/r6 restored, r2 as left by battleObject_accumulateFinalDamageUpperBound_802CE10, c/v from collisionPtr + oCollisionData_FinalDamage */
Next object_calculateFinalDamage1(void) {
    u32 collision = total_panel_damage(G(BattleObject, R5));
    SET_FLAGS_ADD(collision, oCollisionData_FinalDamage);
    RETURN_TO_CALLER();
}

/* ── object_calculateFinalDamage2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; } call_object_getPanelDataOffset_result_object_calculateFinalDamage2;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_calculateFinalDamage2 call_object_getPanelDataOffset_object_calculateFinalDamage2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_calculateFinalDamage2){ G(PanelData, R0) };
}

/* Final damage calculation for a battle object.
 * Looks up the panel under the object. If the panel type is 5, each of the
 * five hit-data halfwords gets +1 and is then halved (shifted right by 1);
 * otherwise each is left as is. The summed result is stored in the object's
 * collision data at +0x80. */

typedef struct {
    u32 lastValue; /* r2: last adjusted hit value */
    u16 *statsAddr; /* r3: collision data + 0x80 (address of the total) */
    u32 statsBase; /* collision data base, the ADDS operand that sets V */
} FinalDamageResult;

static FinalDamageResult calc_final_damage(BattleObject *battleObject) {
    FinalDamageResult res;
    PanelData *panel = call_object_getPanelDataOffset_object_calculateFinalDamage2(
        battleObject->PanelX,
        battleObject->PanelY).r0;

    /* Panel type 5 gives a bonus of 1, otherwise 0. */
    u32 bonus = (panel->Type == 5) ? 1 : 0;

    u32 hitValue = (uintptr_t)battleObject->CollisionDataPtr + 0x82;
    u32 total = 0;
    u32 value = 0;

    /* Five hit-data halfwords: add the bonus, then shift right by it. */
    for (int i = 0; i < 5; i++) {
        value = LD16(hitValue) + bonus;
        value = value >> bonus;
        ST16(hitValue, value);
        total += value;
        hitValue += 2;
    }

    res.lastValue = value;
    res.statsBase = (uintptr_t)battleObject->CollisionDataPtr;
    res.statsAddr = G(u16, res.statsBase + 0x80);
    *res.statsAddr = total;
    return res;
}

/* object_calculateFinalDamage2(r5 = battle object, lr) -> r2, r3, V */
Next object_calculateFinalDamage2(void) {
    FinalDamageResult res = calc_final_damage(G(BattleObject, R5));
    R2 = res.lastValue;
    R3 = (u32)(uintptr_t)res.statsAddr;
    SET_FLAGS_ADD(res.statsBase, 0x80);
    RETURN_TO_CALLER();
}

/* ── object_getFlip ── */
/* Flip state of a battle object: the alliance byte XOR the direction-flip byte.
 * Returns the XOR (r0) and the raw direction flip (r1). */

ObjectFlip read_object_flip(BattleObject *obj) {
    ObjectFlip result;
    u32 alliance = obj->Alliance;
    u32 direction = obj->DirectionFlip;
    result.flipped = alliance ^ direction;
    result.direction = direction;
    return result;
}

/* object_getFlip(r5 = object) -> r0 = alliance ^ direction, r1 = direction */
Next object_getFlip(void) {
    ObjectFlip flip = read_object_flip(G(BattleObject, R5));
    R0 = flip.flipped;
    R1 = flip.direction;
    RETURN_TO_CALLER();
}

/* ── sub_800E45E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; bool v; } call_battle_objectResolveContactOffset_800E468_result;
/* register form: generated wrapper: battle_objectResolveContactOffset_800E468 has no typed C interface yet */
static inline call_battle_objectResolveContactOffset_800E468_result call_battle_objectResolveContactOffset_800E468(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_objectResolveContactOffset_800E468);
    return (call_battle_objectResolveContactOffset_800E468_result){ R0, R1, R2, R3, R4, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* sub_800E45E: tail-call wrapper. Calls battle_objectResolveContactOffset_800E468
 * with r0 = 1 and passes its r2/r5 arguments through. The callee's outputs stay
 * in the guest registers after the wrapper returns, so nothing is copied back. */
static void call_contact_offset_with_flag(u32 r2, u32 r5) {
    call_battle_objectResolveContactOffset_800E468(r2, r5);
}

/* sub_800E45E(r2, r5) -> the callee's r0..r12 are left in place. */
Next sub_800E45E(void) {
    R0 = 1;
    call_contact_offset_with_flag(R2, R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectResolveContactOffset_800E468 ── */
typedef struct { u32 x, y, extra; } ContactOffset;

/* register form: calls battle_dispatchObjectContactHandler_800E498 outside this file, which has no typed C interface yet */
static ContactOffset dispatch_contact_handler(u8 contact_type) {
    R0 = contact_type;
    GUEST_CALL(battle_dispatchObjectContactHandler_800E498);
    return (ContactOffset){R0, R1, R2};
}

/* register form: calls battle_objectCheckPanelByAlliance_800E5AC outside this file, which has no typed C interface yet */
static bool panel_check_alliance(u32 x, u32 y, u32 panel_y) {
    R0 = x;
    R1 = y;
    R3 = panel_y;
    GUEST_CALL(battle_objectCheckPanelByAlliance_800E5AC);
    return !ZERO_FLAG();  /* non-zero → panel is valid for this alliance */
}

/* Compute the contact offset for a battle object.
 * The raw offset from the contact handler is kept only when the target
 * panel (object position + offset) belongs to the object's alliance;
 * otherwise the result is (0, 0, 0). */
static ContactOffset get_contact_offset(BattleObject *obj) {
    u8 type = obj->ContactState;
    ContactOffset raw = dispatch_contact_handler(type);

    u32 panel_y = obj->PanelY;
    u32 check_x = raw.x + obj->PanelX;
    u32 check_y = raw.y + panel_y;

    if (!panel_check_alliance(check_x, check_y, panel_y))
        return (ContactOffset){0, 0, 0};

    return raw;
}

/* battle_objectResolveContactOffset_800E468(r5 = battle object ptr) -> r0,r1,r2 = contact offset; c,v,r3 from panel check callee */
Next battle_objectResolveContactOffset_800E468(void) {
    ContactOffset result = get_contact_offset(G(BattleObject, R5));
    R0 = result.x;
    R1 = result.y;
    R2 = result.extra;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectContactHandler_800E498 ── */
/* Calls the contact routine at `routine` with r0 = collision direction.
 * r1 is set to the routine address before the call, as the original's bx r1 leaves it.
 * Returns the routine's r0. */
static u32 call_contact_routine(u32 routine, u32 direction) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = direction;
    R1 = routine;
    GUEST_CALL_ADDR(routine);
    return R0;
}

/* Looks up the contact routine for the selector (table index in units of 4),
 * then calls it with the object's collision direction. */
static u32 dispatch_object_contact(u32 selector, BattleObject *object) {
    u32 routine = off_800E4B0[selector];
    CollisionData *collision = object->CollisionDataPtr;
    u8 direction = collision->Direction;
    return call_contact_routine(routine, direction);
}

/* battle_dispatchObjectContactHandler_800E498(r0 = selector, r5 = object) -> r0 */
Next battle_dispatchObjectContactHandler_800E498(void) {
    R0 = dispatch_object_contact(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_800E4C0 ── */
/* Results of sub_800E4C0: all three result registers are cleared to zero. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} ClearedResults;

/* Returns zero in r0, r1 and r2. The caller's Z flag is set from r0 (zero). */
static ClearedResults clear_result_registers(void) {
    ClearedResults results = {0, 0, 0};
    return results;
}

/* sub_800E4C0: outputs r0 = 0, r1 = 0, r2 = 0, flags from r0 */
Next sub_800E4C0(void) {
    ClearedResults results = clear_result_registers();
    R0 = results.r0;
    R1 = results.r1;
    R2 = results.r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_getDirDelta ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* object_getDirDelta: 0800E4C8-0800E500 THUMB, bn6f object.s:5324
 *
 * Looks up a 4-byte delta entry by index (entry_index << 2):
 *   +0 s8  delta_x   (scaled by the enemy's facing direction)
 *   +1 s8  delta_y
 *   +2 u8  flags
 * Returns the scaled x delta in r0, delta_y in r1, flags in r2.
 */

#define DIR_DELTA_TABLE       A_byte_800E4E8
#define DIR_DELTA_ENTRY_SHIFT 2

typedef struct {
    u32 scaled_dx;  /* r0: enemy direction * delta_x */
    u32 dy;         /* r1: delta_y, sign-extended */
    u32 flags;      /* r2: flags byte, zero-extended */
} DirDeltaResult;

static DirDeltaResult get_dir_delta(u32 entry_index, BattleObject *object) {
    DirDeltaResult out;

    /* The enemy's facing direction is computed first, as in the original. */
    u32 dir = call_object_getEnemyDirection(object);

    Rec_byte_800E4E8 *entry = G(Rec_byte_800E4E8, DIR_DELTA_TABLE + (entry_index << DIR_DELTA_ENTRY_SHIFT));
    s32 delta_x = entry->unk_00;
    s32 delta_y = entry->unk_01;

    out.scaled_dx = dir * delta_x;
    out.dy = delta_y;
    out.flags = entry->unk_02;
    return out;
}

Next object_getDirDelta(void) {
    DirDeltaResult res = get_dir_delta(R0, G(BattleObject, R5));
    R0 = res.scaled_dx;
    R1 = res.dy;
    R2 = res.flags;
    RETURN_TO_CALLER();
}

/* ── battle_getPanelSlideDelta ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r3; bool c, v; } call_object_getPanelDataOffset_result_battle_getPanelSlideDelta;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battle_getPanelSlideDelta call_object_getPanelDataOffset_battle_getPanelSlideDelta(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battle_getPanelSlideDelta){ G(PanelData, R0), R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel types 9..12 are the road panels that push whatever stands on them. */
#define FIRST_SLIDE_PANEL_TYPE 9
#define LAST_SLIDE_PANEL_TYPE  0xC

/* Layout of one entry of byte_800E538 (one per slide panel type: up, down, left, right) */
#define SLIDE_ENTRY_SIZE 4
#define SLIDE_DELTA_X    0
#define SLIDE_DELTA_Y    1
#define SLIDE_ACTIVE     2

typedef struct {
    s32 deltaX;   /* panels moved horizontally */
    s32 deltaY;   /* panels moved vertically */
    u32 slides;   /* nonzero if the panel slides the object */
} PanelSlide;

/* How the panel under the battle object pushes it; all zero if it is not a slide panel. */
static void get_panel_slide_delta(BattleObject *object, PanelSlide *slide) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelData *panel = call_object_getPanelDataOffset_battle_getPanelSlideDelta(panelX, panelY).r0;

    slide->deltaX = 0;
    slide->deltaY = 0;
    slide->slides = 0;

    if (panel == 0)
        return;

    u32 type = panel->Type;
    if (type < FIRST_SLIDE_PANEL_TYPE || type > LAST_SLIDE_PANEL_TYPE)
        return;

    const Rec_byte_800E538 *entry = &byte_800E538[(type - FIRST_SLIDE_PANEL_TYPE)];
    slide->deltaX = entry->unk_00;
    slide->deltaY = entry->unk_01;
    slide->slides = entry->unk_02;
}

/* battle_getPanelSlideDelta(r5 = battle object) -> r0 = X delta, r1 = Y delta, r2 = slides */
Next battle_getPanelSlideDelta(void) {
    PanelSlide slide;
    get_panel_slide_delta(G(BattleObject, R5), &slide);
    R0 = (u32)slide.deltaX;
    R1 = (u32)slide.deltaY;
    R2 = slide.slides;
    RETURN_TO_CALLER();
}

/* ── battle_getHitModifierOffsets_800E548 ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_get_enemy_direction(BattleObject *object_ptr, u32 r4_in, u32 r6_in) {
    return get_alliance_direction_object_getEnemyDirection(object_ptr).direction;
}

/* Table at 0x0800E58C: 3-byte entries indexed by hit-modifier class.
 * Entry[0] = direction multiplier (s8), Entry[1] = X offset (s8), Entry[2] = Y offset (u8). */
#define HIT_MODIFIER_TABLE 0x0800E58Cu

typedef struct {
    u32 result;        /* r0 = direction * multiplier (s32 product) */
    u32 offset_x;      /* r1 = entry[1] sign-extended */
    u32 offset_y;      /* r2 = entry[2] zero-extended */
    u32 collision_ptr; /* r3 = collision data pointer (unchanged by later code) */
} HitModifierResult;

/* battle_getHitModifierOffsets_800E548: compute knockback from enemy direction and hit modifier. */
static HitModifierResult compute_hit_offsets(BattleObject *object_ptr, u32 r4_in, u32 r6_in) {
    u32 direction = call_get_enemy_direction(object_ptr, r4_in, r6_in);

    CollisionData *collision_ptr = object_ptr->CollisionDataPtr;
    u8 modifier = collision_ptr->HitModifierFinal;

    /* Bit 7 marks a "final" hit variant; index shifts by 5. */
    u32 index_base = 0;
    if (modifier & 0x80) {
        modifier &= ~0x80;
        index_base = 5;
    }

    /* Count trailing zeros of (modifier >> 2), capped at 4. */
    u32 value = modifier >> 2;
    u32 shift_count = 0;
    while (true) {
        bool carry_out = (value & 1) != 0;
        value >>= 1;
        if (carry_out) break;
        shift_count++;
        if (shift_count >= 4) break;
    }

    Rec_byte_800E58C *entry_addr = G(Rec_byte_800E58C, HIT_MODIFIER_TABLE + (shift_count + index_base) * 3);

    s8 multiplier = entry_addr->unk_00;
    s8 offset_x   = entry_addr->unk_01;
    u8 offset_y   = entry_addr->unk_02;

    HitModifierResult res;
    res.result        = direction * multiplier;
    res.offset_x      = offset_x;
    res.offset_y      = offset_y;
    res.collision_ptr = (uintptr_t)collision_ptr;
    return res;
}

/* battle_getHitModifierOffsets_800E548(r5 = battle object) -> r0..r3, flags */
Next battle_getHitModifierOffsets_800E548(void) {
    HitModifierResult e = compute_hit_offsets(G(BattleObject, R5), R4, R6);
    R0 = e.result;
    R1 = e.offset_x;
    R2 = e.offset_y;
    R3 = e.collision_ptr;
    SET_FLAGS_ADD(1, 0); /* MOV r1,#1 after MUL: N=0 Z=0 C=0 V=0 */
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckPanelByAlliance_800E5AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct { u32 row; bool z; bool v; } call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC call_object_isValidPanel_battle_objectCheckPanelByAlliance_800E5AC(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC){ result.row, result.valid == 0, ((((u32)result.compared ^ (u32)result.limit) & ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >> 31) != 0 };
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_objectCheckPanelByAlliance_800E5AC(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_checkPanelParameters_result_battle_objectCheckPanelByAlliance_800E5AC;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_objectCheckPanelByAlliance_800E5AC call_object_checkPanelParameters_battle_objectCheckPanelByAlliance_800E5AC(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_objectCheckPanelByAlliance_800E5AC){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for SET_FLAGS_ADD(a, b) that leave Z = z, N = n, V = v. */
static void nzv_as_add_operands(bool z, bool n, bool v, u32 *a, u32 *b) {
    if (z) {
        /* 0 + 0 sets Z only; 0x80000000 + 0x80000000 also overflows (V). */
        *a = v ? 0x80000000u : 0;
        *b = *a;
    } else if (n) {
        if (v) { *a = 0x40000000u; *b = 0x40000000u; }   /* N and V */
        else   { *a = 0xFFFFFFFFu; *b = 0; }             /* N only */
    } else {
        if (v) { *a = 0x80000000u; *b = 0x80000001u; }   /* V only */
        else   { *a = 1; *b = 0; }                       /* no flags */
    }
}

typedef struct {
    u32 r1;
    u32 r3;
    BattleObject *r5;
    u32 flag_a;   /* SET_FLAGS_ADD operands that carry the N, Z, V flags */
    u32 flag_b;
} PanelCheckResult;

/* Check the panel at (panel_x, panel_y) for the battle object. The table row
 * depends on the object's alliance and on bit 0x10 of its flags. */
static PanelCheckResult check_panel_by_alliance(u32 panel_x, u32 panel_y,
                                                u32 r3_in, BattleObject *object) {
    PanelCheckResult res;
    call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC valid = call_object_isValidPanel_battle_objectCheckPanelByAlliance_800E5AC(panel_x, panel_y);

    if (valid.z) {
        /* Not a valid panel: the result is 0, so Z is set and N is clear.
         * V keeps the value left by the validity check. */
        res.r1 = valid.row;
        res.r3 = r3_in;
        res.r5 = object;
        nzv_as_add_operands(true, false, valid.v, &res.flag_a, &res.flag_b);
        return res;
    }

    u32 flags = call_object_getFlag_battle_objectCheckPanelByAlliance_800E5AC(object);
    u32 row_offset = 0;
    if (flags & 0x10)
        row_offset = 0x10;
    row_offset += object->Alliance << 3;

    Rec_check_panel_by_alliance_entry *entry = G(Rec_check_panel_by_alliance_entry, A_byte_800E660 + row_offset);
    u32 word0 = entry->unk_00;
    u32 word1 = entry->unk_04;

    call_object_checkPanelParameters_result_battle_objectCheckPanelByAlliance_800E5AC check =
        call_object_checkPanelParameters_battle_objectCheckPanelByAlliance_800E5AC(panel_x, panel_y, word0, word1);
    res.r1 = check.r1;
    res.r3 = check.r3;
    res.r5 = G(BattleObject, check.r5);
    nzv_as_add_operands(check.z, check.n, check.v, &res.flag_a, &res.flag_b);
    return res;
}

/* battle_objectCheckPanelByAlliance_800E5AC(r0 = panel_x, r1 = panel_y, r3, r5 = object) -> r1 r3 r5, flags */
Next battle_objectCheckPanelByAlliance_800E5AC(void) {
    PanelCheckResult res = check_panel_by_alliance(R0, R1, R3, G(BattleObject, R5));
    R1 = res.r1;
    R3 = res.r3;
    R5 = (u32)(uintptr_t)res.r5;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── object_canMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_canMove(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Object status flags that stop an object from moving. */
#define OBJECT_IMMOBILE_FLAGS 0x5040

/* True if none of the object's status flags prevent it from moving. */
bool object_can_move(BattleObject *object) {
    u32 flags = call_object_getFlag_object_canMove(object);
    return (flags & OBJECT_IMMOBILE_FLAGS) == 0;
}

/* object_canMove(r5 = object) -> r0 = 1 if it can move, else 0; r1 = the mask tested */
Next object_canMove(void) {
    R0 = object_can_move(G(BattleObject, R5));
    R1 = OBJECT_IMMOBILE_FLAGS;
    SET_FLAGS_ADD(R0, 0);   /* N/Z follow the result; C and V end up clear */
    RETURN_TO_CALLER();
}

/* ── object_isFlagMask1040Clear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_isFlagMask1040Clear(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

#define FLAG_MASK_1040 0x1040

/* True if the battle object (r5) has neither of the 0x1040 object flags set. */
static bool is_flag_mask_1040_clear(BattleObject *obj) {
    return (call_object_getFlag_object_isFlagMask1040Clear(obj) & FLAG_MASK_1040) == 0;
}

/* object_isFlagMask1040Clear(r5 = battle object) -> r0 = 1 if clear, else 0.
 * Also leaves the mask in r1 and returns with C and V clear. */
Next object_isFlagMask1040Clear(void) {
    R0 = is_flag_mask_1040_clear(G(BattleObject, R5));
    R1 = FLAG_MASK_1040;
    SET_FLAGS_ADD(R0, 0);   /* callers see C = 0, V = 0 */
    RETURN_TO_CALLER();
}

/* ── playerObjectMovingToPanelValidityRelated_800E618 ── */
/*
 * Player-object "may move onto this panel?" pre-check.
 *
 * (r0, r1) describe the panel being moved onto, r5 is the moving object.
 * The real verdict comes from object_checkPanelParameters; this function only
 * picks which of the four parameter pairs in the table at byte_800E660 to pass
 * it: the pair is selected by the object's alliance, offset by 0x10 when the
 * object carries flag bit 0x10 or is not standing on a solid panel.
 * Every observable output (r0-r3, nz/c/v, lr) is simply what the last callee
 * left behind, so nothing is computed or rewritten here on the way out.
 */

/* {word0, word1} pairs passed to object_checkPanelParameters, indexed by
 * alliance*8 + (0 or 0x10); the table lives in the original ROM image. */
#define PANEL_PARAM_TABLE A_byte_800E660

/* register form: calls object_isValidPanel outside this file, which has no typed C interface yet */
static bool target_panel_is_valid(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_isValidPanel);
    return !ZERO_FLAG();          /* Z set when the panel is not valid */
}

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 object_get_flag(void) {
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls object_isPanelSolid outside this file, which has no typed C interface yet */
static bool panel_is_solid(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_isPanelSolid);
    return !ZERO_FLAG();          /* Z set when the panel is not solid */
}

/* register form: calls object_checkPanelParameters outside this file, which has no typed C interface yet */
static void check_panel_parameters(u32 x, u32 y, u32 param_a, u32 param_b) {
    R0 = x;
    R1 = y;
    R2 = param_a;
    R3 = param_b;
    GUEST_CALL(object_checkPanelParameters);
    /* leaves r0-r3 and nz/c/v exactly as object_checkPanelParameters set them */
}

static void player_object_moving_to_panel_check(u32 x, u32 y, BattleObject *obj) {
    if (!target_panel_is_valid(x, y))
        return;                   /* early out: flags (Z set) and r1-r3 stay as object_isValidPanel left them */

    /* Table base offset: 0x10 unless the object has flag bit 0x10 clear and
     * already stands on a solid panel, in which case the first pair is used. */
    u32 base = 0x10;
    if ((object_get_flag() & 0x10) == 0 &&
        panel_is_solid(obj->PanelX, obj->PanelY))
        base = 0;

    Rec_player_object_moving_to_panel_check_entry *entry = G(Rec_player_object_moving_to_panel_check_entry, PANEL_PARAM_TABLE + base + ((u32)obj->Alliance << 3));
    check_panel_parameters(x, y, entry->unk_00, entry->unk_04);
}

Next playerObjectMovingToPanelValidityRelated_800E618(void) {
    player_object_moving_to_panel_check(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_checkEnemyOrAllyPanel_800E680 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 object_panelSolidBits(u32 object, u32 position);
/* generated wrapper: object_isPanelSolid calls its typed function object_panelSolidBits directly (C values, no guest registers) */
static inline bool call_object_isPanelSolid(u32 object, u32 position) {
    u32 result = object_panelSolidBits(object, position);
    return result == 0;
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R2, R3, R4, R5 };
}

/* object_checkEnemyOrAllyPanel_800E680
 *
 * Decides which panel-parameter pair applies to an object and hands it, along
 * with the position the caller supplied, to object_checkPanelParameters.
 * If the position is not a valid panel, returns 0 right away.
 *
 * The parameter pair comes from a table indexed by base + alliance * 8, where
 * base is 0x10 for objects carrying flag 0x10 or whose own panel reads as
 * non-solid, and 0 otherwise:
 *   base 0x00: {0x10, 0x07800000}, {0x10, 0x0B800000}   (alliance 0 / 1)
 *   base 0x10: {0x00, 0x07800000}, {0x00, 0x0B800000}   (alliance 0 / 1) */
u32 check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(u32 x, u32 y, BattleObject *obj) {
    /* object_isValidPanel sets Z when the position is not a valid panel. */
    if (call_object_isValidPanel(x, y))
        return 0;

    u32 base;
    if ((call_object_getFlag(obj) & 0x10) != 0) {
        base = 0x10;
    } else if (call_object_isPanelSolid(obj->PanelX,
                                        obj->PanelY)) {
        /* isPanelSolid returned zero -> use the 0x10 base as well. */
        base = 0x10;
    } else {
        base = 0;
    }

    Rec_check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680_entry *entry = G(Rec_check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680_entry, A_byte_800E6C8 + base + (obj->Alliance << 3));
    u32 kind = entry->unk_00;
    u32 attrs = entry->unk_04;

    return call_object_checkPanelParameters(x, y, kind, attrs).r0;
}

/* inputs: r0 r1 r5 lr; outputs: r0 (r2/r3/r4 are the callee's leftovers,
 * r5-r7 pass through untouched; flags are clobbered, not returned). */
Next object_checkEnemyOrAllyPanel_800E680(void) {
    R0 = check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── IsR2BetweenR0AndR1 ── */
/* IsR2BetweenR0AndR1: returns 1 when value lies in (lower, upper], where the two
 * bounds may be given in either order; returns 0 otherwise. */
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b) {
    s32 lower = bound_a;
    s32 upper = bound_b;
    if (bound_a > bound_b) {
        lower = bound_b;
        upper = bound_a;
    }
    return (value > lower && value <= upper) ? 1 : 0;
}

/* IsR2BetweenR0AndR1(r0 = bound A, r1 = bound B, r2 = value) -> r0 = r3 = 0 or 1 */
Next IsR2BetweenR0AndR1(void) {
    R0 = is_value_in_range((s32)R2, (s32)R0, (s32)R1);
    R3 = R0;
    RETURN_TO_CALLER();
}

/* ── e_isValueInRangeInclusive ── */
/* True if value lies between boundA and boundB, endpoints included.
 * The bounds may be given in either order (signed comparison). */
bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value) {
    if (value == boundA || value == boundB)
        return true;

    if (boundA <= boundB)
        return value > boundA && value <= boundB;

    return value >= boundB && value <= boundA;
}

/* e_isValueInRangeInclusive(r0 = bound, r1 = bound, r2 = value) -> r0, r3 = 0 or 1 */
Next e_isValueInRangeInclusive(void) {
    R0 = is_value_in_range_inclusive((s32)R0, (s32)R1, (s32)R2);
    R3 = R0;
    RETURN_TO_CALLER();
}

/* ── object_tickStatusEffectTimers_800E730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_object_tickStatusEffectTimers_800E730(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
typedef struct { u32 collision_data; u32 flags; } call_object_clearFlag_result;
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline call_object_clearFlag_result call_object_clearFlag(u32 clear_mask, BattleObject *object) {
    ObjectFlagsResult result = clear_object_flags(clear_mask, object);
    return (call_object_clearFlag_result){ result.collision_data, result.flags };
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_tickStatusEffectTimers_800E730(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
typedef struct { u32 collisionData; u32 flags; } call_object_setFlag1_result;
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline call_object_setFlag1_result call_object_setFlag1(u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (call_object_setFlag1_result){ (u32)(uintptr_t)result.collisionData, result.flags };
}

typedef struct { u32 r3, r4, r5, r6; } call_battle_spawnLinkedType4_result;
/* register form: generated wrapper: battle_spawnLinkedType4 has no typed C interface yet */
static inline call_battle_spawnLinkedType4_result call_battle_spawnLinkedType4(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedType4);
    return (call_battle_spawnLinkedType4_result){ R3, R4, R5, R6 };
}

typedef struct { u32 r3, r5, r6; } call_battle_spawnLinkedObj3C_result;
/* register form: generated wrapper: battle_spawnLinkedObj3C has no typed C interface yet */
static inline call_battle_spawnLinkedObj3C_result call_battle_spawnLinkedObj3C(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 *r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_spawnLinkedObj3C);
    return (call_battle_spawnLinkedObj3C_result){ R3, R5, R6 };
}

typedef struct { u32 r3, r5, r6; } call_battle_spawnParentLinkedObj6_result;
/* register form: generated wrapper: battle_spawnParentLinkedObj6 has no typed C interface yet */
static inline call_battle_spawnParentLinkedObj6_result call_battle_spawnParentLinkedObj6(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 *r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_spawnParentLinkedObj6);
    return (call_battle_spawnParentLinkedObj6_result){ R3, R5, R6 };
}

/* Collision-data offsets of the "linked object" pointers for each status effect. */
#define COLL_PARALYZE_OBJ_PTR  0x58   /* object spawned by battle_spawnLinkedType4 */
#define COLL_FREEZE_OBJ_PTR    0x60   /* object spawned by battle_spawnLinkedObj3C */
#define COLL_BUBBLE_OBJ_PTR    0x48   /* battle_spawnParentLinkedObj6, kind 0 */
#define COLL_BLIND_OBJ_PTR     0x4C   /* battle_spawnParentLinkedObj6, kind 1 */

/* Count a 16-bit timer down by one. Returns true while it is still running
 * (the decremented value is > 0); the caller handles the expired case. */
static bool count_down_timer(u16 *timer_addr_addr) {
    u16 *timer_addr = timer_addr_addr;
    s32 remaining = (s32)*timer_addr - 1;
    *timer_addr = remaining;
    return remaining > 0;
}

/* Interrupt the object's current state with the given action: remember the
 * current state as pending (unless one is already pending), switch action, reset phase. */
static void enter_status_action(BattleObject *obj, u8 action) {
    if (obj->PendingStateAction == 0)
        obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
    obj->CurAction = action;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Tick every status-effect timer of a battle object once per frame, applying
 * newly requested effects (flags2) and clearing expired ones.
 * spawn_r3/spawn_r4 are the caller's r3/r4, handed on to the spawn helpers.
 * Returns the caller's r4 (restored on exit by the original). */
static u32 tick_status_effect_timers(u32 spawn_r3, u32 spawn_r4, BattleObject *obj) {
    u32 caller_r4 = spawn_r4;
    u32 requested = call_object_getFlag2(obj);
    CollisionData *coll = obj->CollisionDataPtr;

    if (!call_battle_isPaused_object_tickStatusEffectTimers_800E730())
        return caller_r4;

    /* --- Paralysis-type effect (flag 0x800, action 4) --- */
    if (!count_down_timer(&coll->StatusEffectTimer1)) {
        call_object_clearFlag(0x800, obj);
        call_object_clearFlag2(8, obj);
        coll->StatusEffectTimer1 = 0;
    } else {
        if (requested & 8) {
            call_object_clearFlag2(0x88, obj);
            enter_status_action(obj, 4);
            coll->StatusEffectTimer = 0;
            coll->HitInvulTimer = 0;
            coll->HitStunTimer = 0;
        }
        call_object_clearFlag(0x80018000, obj);
        if (!(call_object_getFlag_object_tickStatusEffectTimers_800E730(obj) & 0x800)) {
            call_object_setFlag1(0x800, obj);
            enter_status_action(obj, 4);
        }
    }

    /* --- Hit-invulnerability effect (flag 0x10000, action 6) --- */
    bool skip_hitstun_tick = false;
    if (!count_down_timer(&coll->HitInvulTimer)) {
        call_object_clearFlag(0x10000, obj);
        coll->HitInvulTimer = 0;
    } else {
        if (requested & 0x10000) {
            call_object_clearFlag2(0x30080, obj);
            enter_status_action(obj, 6);
            coll->StatusEffectTimer = 0;
            coll->StatusEffectTimer1 = 0;
            coll->HitStunTimer = 0;
        }
        call_object_clearFlag(0x80008000, obj);
        if (!(call_object_getFlag_object_tickStatusEffectTimers_800E730(obj) & 0x10000)) {
            call_object_setFlag1_result set = call_object_setFlag1(0x10000, obj);
            enter_status_action(obj, 6);
            if (coll->Unk_58 != 0) {
                /* effect object already exists: skip the hit-stun countdown */
                skip_hitstun_tick = true;
            } else {
                call_battle_spawnLinkedType4_result sp = call_battle_spawnLinkedType4(
                    set.collisionData, set.flags, spawn_r3, spawn_r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)coll + COLL_PARALYZE_OBJ_PTR);
                spawn_r3 = sp.r3;
                spawn_r4 = sp.r4;
            }
        }
    }

    /* --- Hit-stun effect (flag 0x80000000, action 7) --- */
    bool skip_status_tick = false;
    if (!skip_hitstun_tick && !count_down_timer(&coll->HitStunTimer)) {
        call_object_clearFlag(0x80000000, obj);
        coll->HitStunTimer = 0;
        coll->StunSubTimer = 0;
    } else {
        if (requested & 0x20000) {
            call_object_clearFlag2(0x20080, obj);
            enter_status_action(obj, 7);
            coll->StatusEffectTimer = 0;
            coll->StatusEffectTimer1 = 0;
            coll->HitInvulTimer = 0;
        }
        call_object_clearFlag(0x8000, obj);
        if (!(call_object_getFlag_object_tickStatusEffectTimers_800E730(obj) & 0x80000000)) {
            call_object_setFlag1_result set = call_object_setFlag1(0x80000000, obj);
            enter_status_action(obj, 7);
            if (coll->StunSubTimer != 0) {
                skip_status_tick = true;
            } else {
                call_battle_spawnLinkedObj3C_result sp = call_battle_spawnLinkedObj3C(
                    set.collisionData, set.flags, spawn_r3, spawn_r4, (u32)(uintptr_t)obj, &coll->StunSubTimer);
                spawn_r3 = sp.r3;
            }
        }
    }

    /* --- Bubble-type effect (flag 0x8000) --- */
    if (!skip_status_tick && !count_down_timer(&coll->StatusEffectTimer)) {
        call_object_clearFlag(0x8000, obj);
        call_object_clearFlag2(0x80, obj);
        coll->StatusEffectTimer = 0;
        coll->LastHitObjectPtr = 0;
    } else {
        if (requested & 0x80) {
            call_object_clearFlag2(0x30088, obj);
            coll->StatusEffectTimer1 = 0;
            coll->HitInvulTimer = 0;
            coll->HitStunTimer = 0;
        }
        call_object_setFlag1(0x8000, obj);
        call_object_clearFlag_result clr = call_object_clearFlag(0x80010800, obj);
        if (coll->LastHitObjectPtr == 0) {
            call_battle_spawnParentLinkedObj6_result sp = call_battle_spawnParentLinkedObj6(
                clr.collision_data, clr.flags, spawn_r3, 0, (u32)(uintptr_t)obj, &coll->LastHitObjectPtr);
            spawn_r3 = sp.r3;
        }
    }

    /* --- Effect with flag 0x4000 (request bit 0x40) --- */
    if (!count_down_timer(&coll->StatusEffectTimer8)) {
        call_object_clearFlag(0x4000, obj);
        coll->StatusEffectTimer8 = 0;
    } else if (requested & 0x40) {
        call_object_clearFlag2(0x40, obj);
        call_object_setFlag1(0x4000, obj);
    }

    /* --- Blindness (flag 0x2000, request bit 0x20) --- */
    if (!count_down_timer(&coll->BlindTimer)) {
        call_object_clearFlag(0x2000, obj);
        coll->BlindTimer = 0;
        ST32((u32)(uintptr_t)coll + COLL_BLIND_OBJ_PTR, 0);
    } else if (requested & 0x20) {
        call_object_clearFlag2(0x20, obj);
        call_object_setFlag1_result set = call_object_setFlag1(0x2000, obj);
        if (LD32((u32)(uintptr_t)coll + COLL_BLIND_OBJ_PTR) == 0)
            call_battle_spawnParentLinkedObj6(set.collisionData, set.flags, spawn_r3, 1, (u32)(uintptr_t)obj,
                                              G(u32, (u32)(uintptr_t)coll + COLL_BLIND_OBJ_PTR));
    }

    /* --- Invulnerability --- */
    if (!count_down_timer(&coll->InvulnerabilityTimer)) {
        call_object_clearFlag(8, obj);
        coll->InvulnerabilityTimer = 0;
    } else {
        call_object_setFlag1(OBJECT_FLAGS_INVULNERABLE, obj);
    }

    return caller_r4;
}

/* object_tickStatusEffectTimers_800E730(r3, r4, r5 = object) -> r4, r5 unchanged */
Next object_tickStatusEffectTimers_800E730(void) {
    /* register form: the spawn callees overwrite r6/r7, which the original restores by pop */
    u32 saved_r6 = R6, saved_r7 = R7;
    R4 = tick_status_effect_timers(R3, R4, G(BattleObject, R5));
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_classifyPanelDeltaDirection_800E994 ── */
/* Classify the signed position deltas (ax-bx, ay-by) to produce a direction code.
 * Codes: 0=origin, 1=dy<0, 2=dy>0, 3/4 depend on the sign of dx and flip_codes, 5=out-of-range.
 * The flags are always left from the compare against 2: the dx value if the first
 * check (dx >= 2) hit, otherwise the dy value. The adapter sets them from flag_src. */

typedef struct { u32 code; u32 dy; u32 flag_src; } E994Result;

static E994Result classify_direction(u32 ax, u32 ay, u32 bx, u32 by, u32 flip_codes) {
    s32 dx = ax - bx;
    s32 dy = ay - by;
    u32 dy_u = ay - by;

    if (dx >= 2)
        return (E994Result){5, dy_u, dx};
    if (dy >= 2)
        return (E994Result){5, dy_u, dy_u};

    if (dx > 0) {
        if (dy != 0)
            return (E994Result){5, dy_u, dy_u};
        return (E994Result){flip_codes ? 3 : 4, dy_u, dy_u};
    }
    if (dx < 0) {
        if (dy != 0)
            return (E994Result){5, dy_u, dy_u};
        return (E994Result){flip_codes ? 4 : 3, dy_u, dy_u};
    }
    /* dx == 0 */
    if (dy > 0)
        return (E994Result){2, dy_u, dy_u};
    if (dy < 0)
        return (E994Result){1, dy_u, dy_u};
    return (E994Result){0, dy_u, dy_u};
}

/* object_classifyPanelDeltaDirection_800E994: inputs ax, ay, bx, by, flip flag; outputs direction code, dy, flags */
Next object_classifyPanelDeltaDirection_800E994(void) {
    E994Result res = classify_direction(R0, R1, R2, R3, R4);
    R0 = res.code;
    R1 = res.dy;
    SET_FLAGS_CMP(res.flag_src, 2);
    SET_FLAGS_NZ(res.code);
    RETURN_TO_CALLER();
}

/* ── object_setCounterTime ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

enum {
    PLAYER_COUNTER_EFFECT_MASK = 1 << 3
};

typedef struct {
    u32 actor_type_or_mask;
    AIData *ai_data;
    u32 collision_address;
    u32 flag_lhs;
    u32 flag_rhs;
} CounterResult;

/* Set the counter timer. Players require the corresponding battle effect. */
static CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address) {
    AIData *ai_data = obj->AIDataPtr;
    u32 actor_type = ai_data->ActorType;
    CounterResult out;

    out.actor_type_or_mask = actor_type;
    out.ai_data = ai_data;
    out.collision_address = previous_collision_address;
    out.flag_lhs = actor_type;
    out.flag_rhs = ACTOR_TYPE_PLAYER;

    if (actor_type == ACTOR_TYPE_PLAYER) {
        u32 effects = call_GetBattleEffects();
        u32 counter_effect = effects & PLAYER_COUNTER_EFFECT_MASK;

        out.actor_type_or_mask = PLAYER_COUNTER_EFFECT_MASK;
        out.flag_lhs = counter_effect;
        out.flag_rhs = 0;
        if (counter_effect == 0)
            return out;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    collision->CounterTimer = value;
    out.collision_address = (uintptr_t)collision;
    return out;
}

Next object_setCounterTime(void) {
    u32 value = R0;
    CounterResult res = set_counter_time(value, G(BattleObject, R5), R3);
    R0 = value;
    R1 = res.actor_type_or_mask;
    R2 = (uintptr_t)res.ai_data;
    R3 = res.collision_address;
    SET_FLAGS_CMP(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── sub_800E9FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_sub_800E9FA(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

#define COLLISION_FLAGS2_TO_CLEAR 0x301FE
#define COLLISION_CLEAR_OFFSET    0x80
#define COLLISION_CLEAR_SIZE      0xE

/* Reset part of a battle object's collision state: clear a set of its flag2 bits,
 * then zero the 0xE bytes at offset 0x80 of its collision data. */
void reset_collision_state_sub_800E9FA(BattleObject *obj) {
    call_object_clearFlag2_sub_800E9FA(COLLISION_FLAGS2_TO_CLEAR, obj);

    CollisionData *collision_data = obj->CollisionDataPtr;
    call_ZeroFillByHalfword((uintptr_t)collision_data + COLLISION_CLEAR_OFFSET, COLLISION_CLEAR_SIZE);
}

/* sub_800E9FA(r5 = battle object); r3 is left as ZeroFillByHalfword leaves it */
Next sub_800E9FA(void) {
    reset_collision_state_sub_800E9FA(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_clearFlag2_result_battle_clearCollisionData;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battle_clearCollisionData call_object_clearFlag2_battle_clearCollisionData(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battle_clearCollisionData){ R2 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByHalfword_result_battle_clearCollisionData;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result_battle_clearCollisionData call_ZeroFillByHalfword_battle_clearCollisionData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result_battle_clearCollisionData){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_clearCollisionData: clear the object's collision flag (0x301FE), then
 * zero-fill 0xE halfwords of its collision data starting at offset 0x80.
 * The flags and r0-r3 come from ZeroFillByHalfword, as the original leaves them. */
static void clear_collision_data(BattleObject *object) {
    call_object_clearFlag2_battle_clearCollisionData(0x301FE, (u32)(uintptr_t)object);
    CollisionData *collisionData = object->CollisionDataPtr;
    call_ZeroFillByHalfword_battle_clearCollisionData((u32)(uintptr_t)collisionData + 0x80, 0xE);
}

/* battle_clearCollisionData(r5 = object) */
Next battle_clearCollisionData(void) {
    clear_collision_data(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearCollisionQueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_clearCollisionQueue(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

/* ObjectFlags2 bits cleared from the object (no name yet) */
#define COLLISION_FLAGS_TO_CLEAR 0x300EE

/* Queued damage amounts: u16 slots from PanelDamage1 up to, not including, PanelDamage6 */
#define COLLISION_QUEUE_SLOTS 5

/* Disable the object's collision and empty its queue, removing each queued
 * amount from the running total.
 * Returns the offset of the total (FinalDamage), which the original leaves in r3. */
u32 clear_collision_queue(BattleObject *object) {
    CollisionData *collision;
    u16 *queue;
    u32 total;
    u32 slot;

    call_object_clearFlag2_battle_clearCollisionQueue(COLLISION_FLAGS_TO_CLEAR, object);

    collision = object->CollisionDataPtr;
    collision->Enabled = 0;

    total = collision->FinalDamage;
    /* The queue slots are consecutive u16 fields starting at PanelDamage1 */
    queue = &collision->PanelDamage1;
    for (slot = 0; slot < COLLISION_QUEUE_SLOTS; slot++) {
        total -= queue[slot];
        queue[slot] = 0;
    }
    /* Clears the 32-bit queue end at PanelDamage6 */
    collision->PanelDamage6 = 0;
    collision->FinalDamage = total;

    return offsetof(CollisionData, FinalDamage);
}

/* battle_clearCollisionQueue(r5 = battle object) -> r3 */
Next battle_clearCollisionQueue(void) {
    R3 = clear_collision_queue(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_800EA4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2_sub_800EA4E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

/* Object state block, reached through object + oBattleObject_StatePtr.
 * Field names are descriptive guesses from how sub_800EA4E uses them. */
#define oBattleObject_StatePtr   0x54
#define oObjState_Flag           0x00  /* byte, cleared */
#define oObjState_Total          0x80  /* u16 total, reduced by the slot values */
#define oObjState_SlotFirst      0x82  /* five u16 slots at 0x82..0x8A */
#define oObjState_SlotEnd        0x8C
#define oObjState_Extra          0x8E  /* u16, cleared */

/* Clears the object's state block. If the total is still positive after the
 * slots are subtracted, it is stored back as the new total. Otherwise both the
 * total and the first slot are set to 1. */
static void clear_object_state(BattleObject *object) {
    call_object_clearFlag2_sub_800EA4E(0x301FE, (u32)(uintptr_t)object);

    CollisionData *state = object->CollisionDataPtr;
    state->Enabled = 0;

    /* Start from the total and subtract each of the five slot values,
     * clearing the slots as we go. */
    u32 remaining = state->FinalDamage;
    for (u32 off = oObjState_SlotFirst; off != oObjState_SlotEnd; off += 2) {
        remaining -= LD16((u32)(uintptr_t)state + off);
        ST16((u32)(uintptr_t)state + off, 0);
    }
    state->PanelDamage7 = 0;

    /* Positive, non-zero remainder: keep it as the new total. */
    if (remaining != 0 && (remaining & 0x80000000u) == 0) {
        state->FinalDamage = remaining;
        return;
    }

    /* Otherwise reload the state pointer (as the original does) and mark it as 1. */
    state = object->CollisionDataPtr;
    state->FinalDamage = 1;
    state->PanelDamage1 = 1;
}

/* sub_800EA4E: clears the state of the object in r5. No outputs. */
Next sub_800EA4E(void) {
    clear_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_slowTickTimers ── */
/* Slow-tick the battle timers: halve each per-hit collision timer in the
 * object's collision data (offsets 0x82..0x8A, rounding up), and bank the
 * lost odd ticks into the master slow timer at offset 0x80.
 * Reports whether the master slow timer kept its previous value (no ticks
 * were lost this tick), and returns the collision data pointer along with
 * the master timer offset. */
typedef struct {
    u32 unchanged;         /* 1 when the master slow timer kept its previous value, else 0 */
    u32 collData;          /* the object's collision data pointer */
    u32 masterTimerOffset; /* offset of the master slow timer in the collision data (0x80) */
} SlowTickResult;

static SlowTickResult battle_slowTickTimers_typed(BattleObject *battleObject)
{
    SlowTickResult out;
    CollisionData *collData = battleObject->CollisionDataPtr;

    /* Collision data: 0x80 is the master slow timer, 0x82..0x8A the per-hit timers. */
    u32 masterTimerOffset = 0x80;
    u32 masterTotal = LD16((uintptr_t)collData + masterTimerOffset);
    u32 oldMasterTotal = masterTotal;

    for (u32 timerOffset = 0x82; timerOffset != 0x8C; timerOffset += 2) {
        u32 halfTicks = (LD16((uintptr_t)collData + timerOffset) + 1) >> 1; /* halve, rounding up */
        masterTotal -= halfTicks;
        ST16((uintptr_t)collData + timerOffset, halfTicks);
    }

    ST16((uintptr_t)collData + masterTimerOffset, masterTotal);

    out.unchanged = (masterTotal == oldMasterTotal);
    out.collData = (uintptr_t)collData;
    out.masterTimerOffset = masterTimerOffset;
    return out;
}

/* Entry point: the battle object comes in on R5; the "unchanged" flag, the
 * collision data pointer and the master timer offset go out on R0, R2 and R3.
 * R4 is preserved, so it is not touched. */
Next battle_slowTickTimers(void) {
    SlowTickResult res = battle_slowTickTimers_typed(G(BattleObject, R5));
    R0 = res.unchanged;
    R2 = res.collData;
    R3 = res.masterTimerOffset;
    RETURN_TO_CALLER();
}

/* ── sub_800EABA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_object_clearFlag2_result_sub_800EABA;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_sub_800EABA call_object_clearFlag2_sub_800EABA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_sub_800EABA){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Object flag 0x301FE is cleared by object_clearFlag2. The callee's Z and N
 * flags are carried through as a value that SET_FLAGS_NZ reproduces exactly. */
#define OBJECT_FLAG_0x301FE 0x301FE

typedef struct {
    u32 r1;
    u32 r2;
    u32 flags;   /* value whose N/Z flags match the callee's result */
} ClearObjectFlagResult;

static u32 nz_flags_value(bool z, bool n) {
    if (n)
        return 0x80000000u;   /* N set, Z clear */
    return z ? 0u : 1u;       /* Z set for zero, else Z clear and N clear */
}

static ClearObjectFlagResult clear_object_flag_0x301FE(u32 r5) {
    call_object_clearFlag2_result_sub_800EABA res = call_object_clearFlag2_sub_800EABA(OBJECT_FLAG_0x301FE, r5);
    ClearObjectFlagResult out;
    out.r1 = res.r1;
    out.r2 = res.r2;
    out.flags = nz_flags_value(res.z, res.n);
    return out;
}

/* sub_800EABA(r5 = unused by callee, lr = return) -> r1, r2, nz; r0 left by callee */
Next sub_800EABA(void) {
    ClearObjectFlagResult res = clear_object_flag_0x301FE(R5);
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_NZ(res.flags);
    RETURN_TO_CALLER();
}

/* ── battle_settleCollisionCounters ── */
/* battle_settleCollisionCounters (0800EAC4): the collision data holds a pending
 * hit count at +0x84 and a running counter at +0x80. Clear the pending count and
 * subtract it from the running counter. Returns the running counter's offset
 * (the original leaves 0x80 in r3). */
#define COLLISION_COUNTER_OFS 0x80
#define COLLISION_PENDING_OFS 0x84

static u32 settle_collision_counters(BattleObject *object) {
    Rec_settle_collision_counters_collision *collision = G(Rec_settle_collision_counters_collision, (u32)(uintptr_t)object->CollisionDataPtr);

    u16 pending = collision->unk_84;
    collision->unk_84 = 0;

    u16 counter = collision->unk_80;
    collision->unk_80 = (u16)(counter - pending);

    return COLLISION_COUNTER_OFS;
}

Next battle_settleCollisionCounters(void) {
    R3 = settle_collision_counters(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_recoverFromHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_clearFlag2_result_battle_recoverFromHit;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battle_recoverFromHit call_object_clearFlag2_battle_recoverFromHit(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battle_recoverFromHit){ R2 };
}

typedef struct { u32 r2, r3; bool v; } call_ZeroFillByHalfword_result_battle_recoverFromHit;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result_battle_recoverFromHit call_ZeroFillByHalfword_battle_recoverFromHit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result_battle_recoverFromHit){ R2, R3, OVERFLOW_FLAG() };
}

/* battle_recoverFromHit: clears a battle object's flag bits, zero-fills 14 halfwords of its
 * collision data at offset 0x80, then zeroes the hit-stun and status-effect timers.
 * object: the battle object (r5). */
static void battle_recoverFromHit_impl(BattleObject *object) {
    call_object_clearFlag2_battle_recoverFromHit(0x301FE, (u32)(uintptr_t)object);

    /* The collision block pointer is read again after the first call, as the original does. */
    call_ZeroFillByHalfword_battle_recoverFromHit((u32)(uintptr_t)object->CollisionDataPtr + 0x80, 0xE);

    CollisionData *collision = object->CollisionDataPtr;
    collision->HitStunTimer = 0;
    collision->StatusEffectTimer1 = 0;
}

/* battle_recoverFromHit: r5 = battle object. No outputs of its own; r3 is whatever the
 * ZeroFillByHalfword call left there. */
Next battle_recoverFromHit(void) {
    battle_recoverFromHit_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_800EAF6 ── */
/* sub_800EAF6: push {r4,r6,r7,lr} / pop {r4,r6,r7,pc}.
 * The pushed values are popped back unchanged, so r4, r6, r7 and SP end
 * as they started, and control returns to the caller through LR.
 * The stack slots written by the push are scratch below SP and are not
 * reproduced here. */
static void return_to_caller_unchanged_sub_800EAF6(void) {
    /* Nothing to do: the register save and restore cancel out. */
}

/* sub_800EAF6 (THUMB, 0800EAF6): inputs lr, outputs none, preserved r4 r6 r7. */
Next sub_800EAF6(void) {
    return_to_caller_unchanged_sub_800EAF6();
    RETURN_TO_CALLER();
}

/* ── object_setInvulnerableTime ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_object_setFlag1_result_object_setInvulnerableTime;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_object_setInvulnerableTime call_object_setFlag1_object_setInvulnerableTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_object_setInvulnerableTime){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Make a battle object invulnerable for `frames` frames: start its invulnerability
 * timer and raise the matching object flag. */
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames) {
    CollisionData *collision = obj->CollisionDataPtr;

    collision->InvulnerabilityTimer = frames;
    call_object_setFlag1_object_setInvulnerableTime(OBJECT_FLAGS_INVULNERABLE, (uintptr_t)obj);
}

/* object_setInvulnerableTime(r0 = frames, r5 = battle object).
 * r0, r1, r2 and the N/Z flags are left as the object_setFlag1 call leaves them. */
Next object_setInvulnerableTime(void) {
    set_invulnerable_time_object_setInvulnerableTime(G(BattleObject, R5), (u16)R0);
    RETURN_TO_CALLER();
}

/* ── object_clearInvulnerableTime ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_clearFlag_result_object_clearInvulnerableTime;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_object_clearInvulnerableTime call_object_clearFlag_object_clearInvulnerableTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_object_clearInvulnerableTime){ R1, R2 };
}

/* object_clearInvulnerableTime: zero the invulnerability timer in the object's
 * collision data, then clear flag 8 on the object. */
void clear_invulnerable_time(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->InvulnerabilityTimer = 0;
    call_object_clearFlag_object_clearInvulnerableTime(8, (uintptr_t)object);
}

/* object_clearInvulnerableTime(r5 = object) */
Next object_clearInvulnerableTime(void) {
    clear_invulnerable_time(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_800EB18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_sub_800EB18(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* sub_800EB18: stores the low halfword of its argument into the sub-struct
 * pointed to by object+0x54, then sets flag 0x4000 on the object. */
#define OBJ_SUBSTRUCT_PTR_OFF   0x54
#define SUBSTRUCT_VALUE_OFF     0x22
#define OBJECT_FLAG_SET_4000    0x4000

static void store_value_and_set_flag(u32 value, BattleObject *object) {
    CollisionData *substruct = object->CollisionDataPtr;
    substruct->StatusEffectTimer8 = (u16)value;
    call_object_setFlag1_sub_800EB18(OBJECT_FLAG_SET_4000, (u32)(uintptr_t)object);
}

/* sub_800EB18(r0 = value, r5 = object) -> - */
Next sub_800EB18(void) {
    store_value_and_set_flag(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyFlattenHitStatus_800EB26 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2(u32 flagsToSet, u32 battleObject) {
    object_setFlag2_update(flagsToSet, G(BattleObject, battleObject));
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_applyFlattenHitStatus_800EB26(u32 clearMask, u32 object) {
    clear_object_flags2(clearMask, G(BattleObject, object));
}

/* battle_applyFlattenHitStatus_800EB26: 0800EB26-0800EB4E THUMB, bn6f object.s:6276 */
/*   inputs:  r5 (object) lr
 *   outputs: -
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 lr
 *   preserved: - */

#define COLLISION_FLAG_HIT          0x40u     /* set in FlagsFromCollision when this object was hit */
#define STATUS_EFFECT_FLATTEN       0x12u     /* status written when the hit is applied */
#define STATUS_EXEMPT_MIN           0x60u     /* statuses 0x60..0x65 are not overwritten */
#define STATUS_EXEMPT_MAX           0x65u
#define OBJECT_FLAG2_BIT_4000       0x4000u   /* flag bit passed to object_setFlag2 */
#define OBJECT_FLAG2_CLEAR_ID       6u        /* flag id passed to object_clearFlag2 */

/* If the object was hit and its final status is not in the exempt range,
 * set the flatten status and update the object's flag2 bits. */
void apply_flatten_hit_status(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    if ((collision->FlagsFromCollision & COLLISION_FLAG_HIT) == 0)
        return;

    u8 status = collision->StatusEffectFinal;
    if (status >= STATUS_EXEMPT_MIN && status <= STATUS_EXEMPT_MAX)
        return;

    collision->StatusEffectFinal = STATUS_EFFECT_FLATTEN;
    call_object_setFlag2(OBJECT_FLAG2_BIT_4000, (uintptr_t)object);
    call_object_clearFlag2_battle_applyFlattenHitStatus_800EB26(OBJECT_FLAG2_CLEAR_ID, (uintptr_t)object);
}

/* Thin adapter: no results or flags to return. */
Next battle_applyFlattenHitStatus_800EB26(void) {
    apply_flatten_hit_status(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_800EB4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline void call_object_setFlag2_sub_800EB4E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
}

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2_sub_800EB4E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

/* Object data-block offsets used by sub_800EB4E. Names are descriptive, not authoritative. */
#define OBJ_DATA_PTR        0x54    /* object -> pointer to its data block */
#define DATA_FLAGS          0x70    /* data block: flags word */
#define DATA_FLAG_40        0x40    /* flag bit that gates the update */
#define DATA_BYTE_11        0x11    /* data block: byte set to 0x12 when the flag is set */

/* Runs when the data block's 0x40 flag is set: sets the byte at +0x11 to 0x12,
 * then calls object_setFlag2(0x4000) and object_clearFlag2(6) on the object. */
static void update_object_when_flagged(BattleObject *object) {
    CollisionData *data = object->CollisionDataPtr;
    if ((data->FlagsFromCollision & DATA_FLAG_40) == 0)
        return;
    data->StatusEffectFinal = 0x12;
    call_object_setFlag2_sub_800EB4E(0x4000, (u32)(uintptr_t)object);
    call_object_clearFlag2_sub_800EB4E(6, (u32)(uintptr_t)object);
}

/* sub_800EB4E(r5 = object) -> no outputs */
Next sub_800EB4E(void) {
    update_object_when_flagged(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findPlayerByAlliance_800EB6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){ R0, R1, R2 };
}

typedef struct { BattleObject *r0; u32 r1, r2, r4, r6; } call_battle_findPlayer_result;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result call_battle_findPlayer(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result){ G(BattleObject, R0), R1, R2, R4, R6 };
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_findPlayerByAlliance_800EB6C(BattleObject *object) {
    return object_read_flags(object);
}

/* Object flag bit that rejects a player object (dword_800ECE4 = 0x2000). */
#define OBJ_FLAG_REJECT 0x2000u

/* register form: the original's `mov r5, r0` after battle_findPlayer (adds r5, r0, #0)
 * clears C, and only on the path that runs the lookup; on the other path C stays as
 * battle_networkInvert left it, so the branch-free adapter cannot set it. */
static void set_flags_from_found_player(u32 player) {
    SET_FLAGS_ADD(player, 0);
}

/* Returns 0 if the player object for this alliance is found and does not have
 * OBJ_FLAG_REJECT set. Returns 1 otherwise, including when the alliance has no
 * player object. The network invert result decides whether the lookup runs.
 * The original also loads the toolkit's battle state pointer here, but nothing
 * reads that value, so the load is dropped. */
u32 find_player_by_alliance(u32 alliance) {
    u32 invert_result = call_battle_networkInvert(alliance).r0;
    if (invert_result == 0)
        return 1;

    BattleObject *player = call_battle_findPlayer(alliance ^ 1).r0;
    set_flags_from_found_player((u32)(uintptr_t)player);
    if (player == 0)
        return 1;

    u32 flags = call_object_getFlag_battle_findPlayerByAlliance_800EB6C(player);
    if (flags & OBJ_FLAG_REJECT)
        return 0;
    return 1;
}

/* battle_findPlayerByAlliance_800EB6C(alliance) -> result
 * The original restores its saved callee registers on exit, so their entry values
 * are put back here after the callee wrappers have overwritten them. C is left by
 * battle_networkInvert or cleared after the player lookup, and nz and V are
 * clobbered, so no flags are set here. */
Next battle_findPlayerByAlliance_800EB6C(void) {
    BattleObject *saved_r4 = G(BattleObject, R4);
    u32 saved_r5 = R5;
    R0 = find_player_by_alliance(R0);
    R4 = (u32)(uintptr_t)saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_spawnHiteffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused_object_spawnHiteffect(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_spawnHiteffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_spawnHiteffect call_PlaySoundEffect_object_spawnHiteffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_spawnHiteffect){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r6, r7; } call_AddRandomVarianceToTwoCoords_result;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result call_AddRandomVarianceToTwoCoords(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result){ R1, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_object_spawnRelatedChildEffect_80E08C4_result;
/* register form: generated wrapper: object_spawnRelatedChildEffect_80E08C4 has no typed C interface yet */
static inline call_object_spawnRelatedChildEffect_80E08C4_result call_object_spawnRelatedChildEffect_80E08C4(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_spawnRelatedChildEffect_80E08C4);
    return (call_object_spawnRelatedChildEffect_80E08C4_result){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SOUND_OBJECT_HIT = 0x6E,
    HIT_EFFECT_TYPE = 8,
    HIT_EFFECT_JITTER = 15
};

#define COLLISION_FLAG_SPAWN_HIT_EFFECT 0x20000u
#define OBJECT_POSITION_OFFSET 0x34          /* x, y, z as 16.16 fixed point */
#define HIT_EFFECT_Z_LIFT (0x10u << 16)      /* 16.0 */

typedef struct {
    u32 r0;
    u32 r1;
    bool carry;
    bool overflow;
} HitEffectResult;

/* When a collision lands on this battle object, play the hit sound and spawn a
 * hit spark over it. Does nothing while the battle is paused, or if the
 * collision flags don't ask for a hit effect. */
static HitEffectResult spawn_hit_effect(u32 object, u32 soundArg, bool carry, bool overflow) {
    call_battle_isPaused_result paused = call_battle_isPaused_object_spawnHiteffect();
    if (!paused.z)
        return (HitEffectResult){ paused.r0, paused.r1, carry, overflow };

    u32 collisionData = LD32(object + oBattleObject_CollisionDataPtr);
    u32 collisionFlags = LD32(collisionData + oCollisionData_FlagsFromCollision);
    if ((collisionFlags & COLLISION_FLAG_SPAWN_HIT_EFFECT) == 0)
        return (HitEffectResult){ collisionFlags, COLLISION_FLAG_SPAWN_HIT_EFFECT, carry, overflow };

    call_PlaySoundEffect_object_spawnHiteffect(SOUND_OBJECT_HIT, soundArg);

    /* Lift the spark above the object, then jitter its coordinates. */
    u32 position = object + OBJECT_POSITION_OFFSET;
    u32 x = LD32(position);
    u32 y = LD32(position + 4);
    u32 z = LD32(position + 8) + HIT_EFFECT_Z_LIFT;
    call_AddRandomVarianceToTwoCoords_result jittered =
        call_AddRandomVarianceToTwoCoords(HIT_EFFECT_JITTER, x, z);

    /* the jitter leaves y as it was */
    call_object_spawnRelatedChildEffect_80E08C4_result effect =
        call_object_spawnRelatedChildEffect_80E08C4(
            jittered.r1, y, jittered.r3, HIT_EFFECT_TYPE, object);

    return (HitEffectResult){ effect.r0, effect.r1, effect.c, effect.v };
}

/* object_spawnHiteffect(r2 = passed to the sound call, r5 = battle object) */
Next object_spawnHiteffect(void) {
    u32 savedR4 = R4, savedR6 = R6;   /* the callees overwrite these */
    HitEffectResult result = spawn_hit_effect(R5, R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    R4 = savedR4, R6 = savedR6;
    cpu.c = result.carry; cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_getEnemyByNameRange ── */
/* object_getEnemyByNameRange (0800EBD4): scan the four actor slots of one battle-state
 * actor set and append every living object whose NameID lies in [minNameId, maxNameId]
 * to outList. Returns how many were appended.
 * The original's push/pop restores r4-r7, so the adapter leaves them alone. */
#define ENEMY_SLOT_COUNT 4

u32 collect_enemies_in_name_range(u32 outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex) {
    u32 *slotBase = G(u32, (uintptr_t)eToolkit.BattleStatePtr
                 + actorSetIndex * (oBattleState_AliveOpponentActors - oBattleState_AlivePlayerActors)
                 + oBattleState_AliveBattleActors);
    u32 found = 0;

    for (u32 slot = 0; slot < ENEMY_SLOT_COUNT; slot++) {
        BattleObject *actor = G(BattleObject, slotBase[slot]);
        if (actor == 0)
            continue;

        s32 nameId = actor->NameID;
        if (nameId < minNameId || nameId > maxNameId)
            continue;

        ST32(outList, actor);
        outList += 4;
        found++;
    }
    return found;
}

/* object_getEnemyByNameRange(r0 = out list, r1 = min NameID, r2 = max NameID, r3 = actor set) -> r0 = count
 * The loop always leaves r3 at ENEMY_SLOT_COUNT. */
Next object_getEnemyByNameRange(void) {
    R0 = collect_enemies_in_name_range(R0, (s32)R1, (s32)R2, R3);
    R3 = ENEMY_SLOT_COUNT;
    RETURN_TO_CALLER();
}

/* ── sub_800EC08 ── */
/* Collect the battle objects in one 4-entry slot group whose halfword at +0x28
 * lies in [minValue, maxValue]. Each match pointer is written to outList in turn.
 * Returns the number of matches (the original leaves this in r0). */
static u32 collect_matching_objects(u32 *outList, s32 minValue, s32 maxValue, u32 slotGroup) {
    /* Each slot group is 0x10 bytes, starting at +0xD0 in the battle state block. */
    u32 *slotBase = G(u32, (u32)(uintptr_t)eToolkit.BattleStatePtr + slotGroup * 0x10 + 0xD0);
    u32 matchCount = 0;

    for (u32 i = 0; i < 4; i++) {
        Rec_collect_matching_objects_object *object = G(Rec_collect_matching_objects_object, slotBase[i]);
        if (object == 0)
            continue;

        s32 key = (s32)object->unk_28;
        if (key < minValue || key > maxValue)
            continue;

        outList[matchCount] = (u32)(uintptr_t)object;
        matchCount++;
    }
    return matchCount;
}

/* sub_800EC08(r0 = out list, r1 = min, r2 = max, r3 = slot group) -> r0 = match count */
Next sub_800EC08(void) {
    R0 = collect_matching_objects(G(u32, R0), (s32)R1, (s32)R2, R3);
    RETURN_TO_CALLER();
}

/* ── sub_800EC3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag2_result_sub_800EC3C;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_800EC3C call_object_setFlag2_sub_800EC3C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_800EC3C){ R2 };
}

/* object_setFlag2 is called with the flag mask 0x8000 and the object pointer.
 * Returns the callee's r2 result. */
static u32 set_object_flag2_8000(u32 object) {
    return call_object_setFlag2_sub_800EC3C(0x8000, object).r2;
}

/* sub_800EC3C(r0 = object) -> r2. The original restores r5 from the stack
 * on return, so the adapter puts the caller's r5 back after the call. */
Next sub_800EC3C(void) {
    u32 saved_r5 = R5;
    R2 = set_object_flag2_8000(R0);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── GetAllianceDependentPanelParamArgs2 ── */
/* A pair of panel parameters, picked by which side an object is on. */
typedef struct {
    u32 first;
    u32 second;
} PanelParamArgs;

/* Look up the object's alliance row in a table of panel parameter pairs. */
static PanelParamArgs get_alliance_panel_params(const PanelParamArgs *table, BattleObject *object) {
    const PanelParamArgs *row = &table[object->Alliance];
    PanelParamArgs args;

    args.first = row->first;
    args.second = row->second;
    return args;
}

/* GetAllianceDependentPanelParamArgs2(table, battle object) -> first and second panel parameter words */
Next GetAllianceDependentPanelParamArgs2(void) {
    PanelParamArgs args = get_alliance_panel_params(G(PanelParamArgs, R3), G(BattleObject, R5));
    R2 = args.first;
    R3 = args.second;
    RETURN_TO_CALLER();
}

/* ── selectVirusOrNaviNamesAndWhich_800EC56 ── */
/* Largest battle chip ID that belongs to the Virus chip-name table. Navi chip IDs are above it. */
enum { MAX_VIRUS_CHIP_ID = 0xFF };

/* Result of selecting a chip-name table: the table's text script address and
 * the chip index (low byte of the selector) that the caller uses within it. */

/* Signed selector <= MAX_VIRUS_CHIP_ID uses the Virus chip-name table, larger values use
 * the Navi chip-name table. The chip index is always the low byte. */
ChipNameSelection select_chip_name_table(u32 selector) {
    ChipNameSelection result;
    if ((s32)selector <= MAX_VIRUS_CHIP_ID)
        result.textScript = A_TextScriptVirusChipNames;
    else
        result.textScript = A_TextScriptNaviChipNames;
    result.chipIndex = selector & 0xFF;
    return result;
}

/* selectVirusOrNaviNamesAndWhich_800EC56(r0 = selector) -> r0 = text script, r1 = chip index */
Next selectVirusOrNaviNamesAndWhich_800EC56(void) {
    ChipNameSelection selection = select_chip_name_table(R0);
    R0 = selection.textScript;
    R1 = selection.chipIndex;
    RETURN_TO_CALLER();
}

/* ── sub_800EC66 ── */
/* Reads the battle-state slot pointer at +0x94 and the word after it. The original
 * leaves its result only in r0/r1 and the flags, and the contract declares those
 * clobbered with no outputs, so the value is discarded by the adapter. */
static bool battle_state_slot_pair_set(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    Rec_battle_state_slot_pair_set_slot *slot = G(Rec_battle_state_slot_pair_set_slot, (u32)(uintptr_t)battle_state + 0x94);
    if (slot->unk_00 == 0)
        return false;
    return slot->unk_04 != 0;
}

/* sub_800EC66(r10 = toolkit, lr = return) -> no outputs */
Next sub_800EC66(void) {
    (void)battle_state_slot_pair_set();
    RETURN_TO_CALLER();
}

/* ── battle_computeEnemyEncounterRarity_800EC80 ── */
u32 stub_return_zero_stub_returnZero_8000E30(void);
/* generated wrapper: stub_returnZero_8000E30 calls its typed function stub_return_zero_stub_returnZero_8000E30 directly (C values, no guest registers) */
static inline s32 call_stub_returnZero(void) {
    u32 result = stub_return_zero_stub_returnZero_8000E30();
    return (s32)result;
}

u32 current_navi_stat_tier(void);
/* generated wrapper: getCurNaviStatTier_8014150 calls its typed function current_navi_stat_tier directly (C values, no guest registers) */
static inline s32 call_cur_navi_stat_tier(void) {
    u32 result = current_navi_stat_tier();
    return (s32)result;
}

u32 get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_adjust_enemy_index_info *call_enemy_version_and_actor_type(u32 enemy_idx) {
    u32 offset;
    Rec_adjust_enemy_index_info *result = G(Rec_adjust_enemy_index_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

/* Adjust an enemy chip index based on the current navi stat tier, capped by the
 * enemy's version for enemies whose actor type is 0 (bosses). Other actor types
 * pass the index through unchanged. (The original binary also contains a dead
 * actor-type-1 branch capping with 2 - version; it is unreachable and omitted.) */
static u32 adjust_enemy_index(u32 enemy_idx) {
    s32 bonus = call_stub_returnZero();      /* floor value; the stub always yields 0 */
    s32 tier = call_cur_navi_stat_tier();
    if (tier > bonus)
        bonus = tier;

    Rec_adjust_enemy_index_info *info = call_enemy_version_and_actor_type(enemy_idx);
    u32 actor_type = info->unk_01;
    if (actor_type != 0)
        return enemy_idx;

    s32 version_cap = 5 - (u32)info->unk_00;   /* higher version -> smaller cap */
    if (version_cap <= 0)
        return enemy_idx;

    s32 doubled = bonus + bonus;
    if (doubled > version_cap)
        doubled = version_cap;
    return enemy_idx + doubled;
}

/* battle_computeEnemyEncounterRarity_800EC80(r0 = enemy_idx) -> r0 (r4/r5/r6/r7 preserved) */
Next battle_computeEnemyEncounterRarity_800EC80(void) {
    R0 = adjust_enemy_index(R0);
    RETURN_TO_CALLER();
}

/* ── ai_resetAIDataSlots_800ED00 ── */
#define AI_DATA_SLOT_COUNT_ai_resetAIDataSlots_800ED00   8
#define AI_DATA_SLOT_STRIDE_ai_resetAIDataSlots_800ED00  0x100
#define AI_DATA_FIRST_OWNER_MASK  0x80000000u

typedef struct {
    u32 bitfield_addr;
    u32 slot_count;
    u32 slot_stride;
} AIDataResetRegs;

/* Assign each AI slot a unique owner bit, highest bit first, then free all slots. */
static AIDataResetRegs reset_ai_data_slots(void) {
    u32 owner_mask = AI_DATA_FIRST_OWNER_MASK;
    u32 i;

    for (i = 0; i < AI_DATA_SLOT_COUNT_ai_resetAIDataSlots_800ED00; i++) {
        eAIData[i].unk_7C = owner_mask;
        owner_mask >>= 1;
    }

    eUsedAIDataBitfield = 0;

    AIDataResetRegs result;
    result.bitfield_addr = A_eUsedAIDataBitfield;
    result.slot_count = i;
    result.slot_stride = AI_DATA_SLOT_STRIDE_ai_resetAIDataSlots_800ED00;
    return result;
}

/* ai_resetAIDataSlots_800ED00(lr) -> nz c v r0 r1 r2 r3 */
Next ai_resetAIDataSlots_800ED00(void) {
    AIDataResetRegs result = reset_ai_data_slots();
    R0 = 0;
    R1 = result.bitfield_addr;
    R2 = result.slot_count;
    R3 = result.slot_stride;
    SET_FLAGS_CMP(result.slot_count, AI_DATA_SLOT_COUNT_ai_resetAIDataSlots_800ED00);
    RETURN_TO_CALLER();
}

/* ── object_createAIData ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_object_createAIData(u32 addr, u32 num_bytes) {
    zero_fill_by_word(addr, num_bytes);
}

#define AI_DATA_SLOT_COUNT  8
#define AI_DATA_SLOT_STRIDE 0x100 /* one slot: AIData + AIState + AIAttackVars */
#define AI_DATA_FIRST_SLOT_BIT 0x80000000u /* slot 0 is the top bit of the used bitfield */

/* Where each part of a slot starts, and how many bytes of it are cleared. */
enum {
    AI_DATA_CLEAR_BYTES        = 0x7C,
    AI_STATE_START             = 0x80,
    AI_STATE_CLEAR_BYTES       = 0x20,
    AI_ATTACK_VARS_START       = 0xA0,
    AI_ATTACK_VARS_CLEAR_BYTES = 0x50
};

/* What the original leaves behind for its callers. */
struct AIDataAlloc {
    Rec_eAIData *block;        /* the newly claimed AIData block, or NULL if all slots are taken */
    u32 usedBits;     /* eUsedAIDataBitfield value at return */
    u32 usedBitsAddr; /* address of eUsedAIDataBitfield */
    u32 passThrough;  /* caller's value, handed back unchanged */
};

/* Allocate the first free AI data slot for a battle object. The 8 slots are
 * tracked in the top byte of eUsedAIDataBitfield, bit 31 = slot 0, and live
 * back to back starting at eAIData. On success the slot's bit is set and its
 * AIData/AIState/AIAttackVars fields are cleared. */
static struct AIDataAlloc create_ai_data(u32 passThrough) {
    u32 *usedBitsAddr = &eUsedAIDataBitfield;
    u32 usedBits = *usedBitsAddr;
    u32 slotBit = AI_DATA_FIRST_SLOT_BIT;
    u32 block = A_eAIData;

    for (u32 slot = 0; slot < AI_DATA_SLOT_COUNT; slot++) {
        if ((usedBits & slotBit) == 0) {
            usedBits |= slotBit;    /* mark the slot as used */
            *usedBitsAddr = usedBits;

            call_zero_fill_by_word_object_createAIData(block, AI_DATA_CLEAR_BYTES);
            call_zero_fill_by_word_object_createAIData(block + AI_STATE_START, AI_STATE_CLEAR_BYTES);
            call_zero_fill_by_word_object_createAIData(block + AI_ATTACK_VARS_START, AI_ATTACK_VARS_CLEAR_BYTES);

            struct AIDataAlloc ok = { G(Rec_eAIData, block), usedBits, (uintptr_t)usedBitsAddr, passThrough };
            return ok;
        }
        block += AI_DATA_SLOT_STRIDE;
        slotBit >>= 1;
    }

    /* No free slot: return NULL, bitfield left untouched. */
    struct AIDataAlloc full = { 0, usedBits, (uintptr_t)usedBitsAddr, passThrough };
    return full;
}

/* object_createAIData: () -> Nullable<* AIData> */
Next object_createAIData(void) {
    struct AIDataAlloc res = create_ai_data(R5);
    R0 = (u32)(uintptr_t)res.block;
    R2 = res.usedBits;
    R3 = res.usedBitsAddr;
    R5 = res.passThrough;
    RETURN_TO_CALLER();
}
