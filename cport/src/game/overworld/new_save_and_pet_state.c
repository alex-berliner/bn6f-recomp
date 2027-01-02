/*
 * overworld/new_save_and_pet_state.c
 * Fills a fresh save, and keeps the state of the PET, the current navi and the player position.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── init_saveFresh ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    u32 address;
} call_SetEventFlagFromImmediate_result;
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_set_from_immediate(high, low);
    return (call_SetEventFlagFromImmediate_result){result.mask, result.address};
}

bool init_and_verify_work_area(void);
u32 write_and_verify_save(u32 keepStoredPosition, u32 r8, u32 r9, u32 r11, u32 r12);

/* Set up a fresh save: re-initialise and verify the work area and, when the
 * verification reports false, set the two new-game event flags, record `saveValue`
 * in the S2001c04 struct and write the save from EWRAM to SRAM.
 * `reservedWord` is not used; the four context words are only handed on to the save writer. */
void init_fresh_save(u32 saveValue, u32 reservedWord, u32 writerContext1, u32 writerContext2, u32 writerContext3,
                     u32 writerContext4) {
    (void)reservedWord;

    if (init_and_verify_work_area()) {
        return;
    }

    call_SetEventFlagFromImmediate(EVENT_E00 >> 8, EVENT_E00 & 0xFF);
    call_SetEventFlagFromImmediate(EVENT_1001 >> 8, EVENT_1001 & 0xFF);

    Rec_init_fresh_save_saveState *saveState = (Rec_init_fresh_save_saveState *)eToolkit.S2001c04_Ptr;
    saveState->unk_18 = saveValue;

    write_and_verify_save(1 /* keep the stored position */, writerContext1, writerContext2, writerContext3,
                          writerContext4);
}

/* init_saveFresh(r0 = value stored at S2001c04 + 0x18); r2 and r4-r7 are preserved */
Next init_saveFresh(void) {
    u32 savedR2 = R2, savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9,
        savedR11 = R11;
    init_fresh_save(R0, R7, R8, R9, R11, R12);
    R2 = savedR2, R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R11 = savedR11;
    RETURN_TO_CALLER();
}

/* ── battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* The two bytes of event flag 0x170C, as both event-flag calls take it. */
#define EVENT_170C_HIGH 0x17u
#define EVENT_170C_LOW  0x0Cu

/* Reset the battle state pointers if the battle event flag is set or the map changed,
 * then always clear the battle event flag. */
void reset_battle_state_if_map_changed(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    /* the wrapper returns true when the flag is clear */
    bool battle_event_flag_set = !call_TestEventFlagFromImmediate(EVENT_170C_HIGH, EVENT_170C_LOW);

    bool map_changed =
        game_state->MapGroup != game_state->LastMapGroup || game_state->MapNumber != game_state->LastMapNumber;

    if (battle_event_flag_set || map_changed) {
        game_state->CurBattleDataPtr = NULL;

        S2001c04 *battle_data = eToolkit.S2001c04_Ptr;
        battle_data->LastLockableBattlePtr = 0;
        battle_data->OptCurBattleDataPtr = 0;
        battle_data->EncounterGateFlag = 0;
    }

    call_ClearEventFlagFromImmediate(EVENT_170C_HIGH, EVENT_170C_LOW);
}

/* battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC: no results in registers.
 * r4-r7 are restored by the original's pop, so they are left untouched. */
Next battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC(void) {
    reset_battle_state_if_map_changed();
    RETURN_TO_CALLER();
}

/* ── reqBBS_addMissingMessagesForFlagRange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_reqBBS_addMissingMessagesForFlagRange(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

BbsAddResult add_bbs_message(u32 flag);
/* generated wrapper: reqBBS_addBBSMessage_813e5dc calls its typed function add_bbs_message directly (C values, no guest registers) */
static inline void call_reqBBS_addBBSMessage_813e5dc(u32 flag) {
    add_bbs_message(flag);
}

/* Walk `count` consecutive event flags starting at `first_flag`. The loop always runs at
 * least once, since the original tests the count only after decrementing it. For each flag
 * that is not yet set, queue its BBS message. */
void add_missing_messages_for_flag_range(u32 first_flag, s32 count) {
    u32 flag = first_flag;
    do {
        /* TestEventFlag: Z clear when the flag is set, so Z set means it is missing */
        if (call_TestEventFlag_reqBBS_addMissingMessagesForFlagRange(flag)) {
            call_reqBBS_addBBSMessage_813e5dc(flag);
        }
        flag++;
        count--;
    } while (count > 0);
}

/* reqBBS_addMissingMessagesForFlagRange(r0 = first flag, r1 = count) -> no outputs */
Next reqBBS_addMissingMessagesForFlagRange(void) {
    add_missing_messages_for_flag_range(R0, (s32)R1);
    RETURN_TO_CALLER();
}

/* ── reqBBS_addMissingMessagesForFlags17A0_8001002 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_missing_messages_for_flag_range(u32 first_flag, s32 count);
/* generated wrapper: reqBBS_addMissingMessagesForFlagRange calls its typed function add_missing_messages_for_flag_range directly (C values, no guest registers) */
static inline void call_reqBBS_addMissingMessagesForFlagRange(u32 first_flag, u32 r1) {
    add_missing_messages_for_flag_range(first_flag, (s32)r1);
}

/* Queue the BBS messages for flags 0x17A0 onward (count 10) that are still missing.
 * Stateless: the game's reqBBS helper does the work, and nothing is returned. */
#define BBS_MISSING_MSG_FLAG_BASE 0x17A0
#define BBS_MISSING_MSG_COUNT     10

static void add_missing_bbs_messages(void) {
    call_reqBBS_addMissingMessagesForFlagRange(BBS_MISSING_MSG_FLAG_BASE, BBS_MISSING_MSG_COUNT);
}

/* reqBBS_addMissingMessagesForFlags17A0_8001002(r10 = A_eToolkit) -> none. Saved r4-r7 and lr are restored by the
 * wrapper's return, so nothing else is needed here. */
Next reqBBS_addMissingMessagesForFlags17A0_8001002(void) {
    add_missing_bbs_messages();
    RETURN_TO_CALLER();
}

/* ── bbs_requestUnsetFlagRange_8001014 ── */
EventFlagByte story_flag_test(u32 flag);
RequestAppend append_request(u32 requestPtr, u32 keptValue, u8 *keptPointer);

/* Walks `count` consecutive event flags starting at `first_flag` and queues a
 * BBS request for each one that is not set. At least one flag is always checked. */
static s32 request_unset_flag_range(u32 first_flag, s32 count, u8 *kept_pointer) {
    s32 result;
    u32 flag = first_flag;
    s32 remaining = count;

    do {
        EventFlagByte tested = story_flag_test(flag);

        if ((tested.value & tested.mask) == 0) {
            append_request(flag, tested.address, kept_pointer);
        }

        flag++;
        result = remaining;
        remaining--;
    } while (result > 1);

    return result;
}

/* bbs_requestUnsetFlagRange_8001014(r0 = first flag, r1 = count) */
Next bbs_requestUnsetFlagRange_8001014(void) {
    s32 result = request_unset_flag_range(R0, (s32)R1, G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sub_8001040 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BLINK_SOUND = 0x91,
    BLINK_FRAME_BIT = 0x10, /* the tile swaps every 16 frames */
    BLINK_SOUND_PERIOD_MASK = 0xF,
    BLINK_BEEP_ON = 1,
    DEFAULT_LAYER = 1,
    DEFAULT_LIST_POSITION = 0
};

/* Queue a sprite that alternates between two tiles (4 apart) every 16 frames,
 * beeping every 16 frames while beep is nonzero.
 * packedPosition: low byte = list position, upper halfword = the sprite layer. */
void draw_blinking_sprite(u32 x, u32 attrLow, u32 attrExtra, u32 baseTile, u32 packedPosition, u32 beep) {
    u32 frame = *eToolkit.CurFramePtr;
    u32 attr01 = (x << 16) | attrLow | attrExtra;
    u32 tile = baseTile + ((frame & BLINK_FRAME_BIT) >> 2);
    u32 layer = packedPosition >> 16;

    queue_sprite_oam_entry(attr01, tile, layer, packedPosition & 0xFF);

    if (beep != 0 && (frame & BLINK_SOUND_PERIOD_MASK) == 0) {
        play_sound_effect(BLINK_SOUND, layer);
    }
}

/* Entry with the default packed position (layer 1, list position 0) and the beep on. */
void draw_blinking_sprite_default(u32 x, u32 attrLow, u32 attrExtra, u32 baseTile) {
    draw_blinking_sprite(x, attrLow, attrExtra, baseTile, (DEFAULT_LAYER << 16) | DEFAULT_LIST_POSITION, BLINK_BEEP_ON);
}

Next sub_8001040(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    draw_blinking_sprite(R0, R1, R2, R3, (DEFAULT_LAYER << 16) | DEFAULT_LIST_POSITION, R4);
    R2 = DEFAULT_LAYER;
    R3 = DEFAULT_LIST_POSITION;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* Entry where the caller supplies the packed position in r5. */
Next loc_8001048(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    draw_blinking_sprite(R0, R1, R2, R3, R5, R4);
    R2 = savedR5 >> 16;
    R3 = savedR5 & 0xFF;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── updatePlayerGameState_800107A ── */
/* Copy the overworld player's position and facing from its object into the
 * game state, so the game remembers where the player stood before a warp.
 * Position fields are 32-bit fixed-point values. */
void copy_overworld_player_to_game_state(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;

    game_state->PlayerX = player_object->X;
    game_state->PlayerY = player_object->Y;
    game_state->PlayerZ = player_object->Z;
    game_state->PlayerFacingDirection = player_object->FacingDirection;
}

/* Adapter: copies the overworld player's position and facing into the game
 * state. No arguments and no results. */
Next updatePlayerGameState_800107A(void) {
    copy_overworld_player_to_game_state();
    RETURN_TO_CALLER();
}

/* ── saveRealWorldPos_8001092 ── */
/* Store the real-world position, facing and map id into the game state.
 * The game state pointer is reached through the toolkit at r10. */
void save_real_world_position(u32 x, u32 y, u32 z, u32 facing, u32 map_id) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->SavedRealWorldX = x;
    game_state->SavedRealWorldY = y;
    game_state->SavedRealWorldZ = z;
    game_state->SavedRealWorldFacingDirection = facing;
    game_state->SavedRealWorldMapId = map_id;
}

/* saveRealWorldPos_8001092(r0 = x, r1 = y, r2 = z, r3 = facing, r4 = map id, r10 = toolkit) */
Next saveRealWorldPos_8001092(void) {
    save_real_world_position(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── ow_saveInternetReturnPosition ── */
/* Save the player's Internet (overworld) return position into the game state:
 * X, Y, Z, facing direction and map id. Takes no return value. */
static void save_internet_return_position(u32 x, u32 y, u32 z, u32 facing_direction, u32 map_id) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->SavedInternetX = x;
    game_state->SavedInternetY = y;
    game_state->SavedInternetZ = z;
    game_state->SavedInternetFacingDirection = facing_direction;
    game_state->SavedInternetMapId = map_id;
}

/* ow_saveInternetReturnPosition(r0 = x, r1 = y, r2 = z, r3 = facing direction, r4 = map id) -> - */
Next ow_saveInternetReturnPosition(void) {
    save_internet_return_position(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNavi ── */
/* GetCurPETNavi: returns the currently equipped PET navi (u8) and the
 * game-state pointer that the caller uses next. */

/* Reads the equipped navi from the game state, which the toolkit points to. */
CurPETNaviInfo read_cur_pet_navi(void) {
    CurPETNaviInfo info;
    GameState *state = eToolkit.GameStatePtr;
    info.navi = state->CurPETNavi;
    info.game_state = (uintptr_t)state;
    return info;
}

/* GetCurPETNavi() -> navi and game-state pointer, delivered in the output registers */
Next GetCurPETNavi(void) {
    CurPETNaviInfo info = read_cur_pet_navi();
    R0 = info.navi;
    R3 = info.game_state;
    RETURN_TO_CALLER();
}

/* ── SetCurPETNavi ── */
/* Store the current PET Navi index in the game state. The toolkit is always at A_eToolkit, and the
 * game state pointer is read from it. */
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->CurPETNavi = navi;
    return (uintptr_t)game_state;
}

Next SetCurPETNavi(void) {
    set_cur_pet_navi_SetCurPETNavi((u8)R0);
    RETURN_TO_CALLER();
}

/* ── writeCurPETNaviToS2001c04_Unk07_80010c6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

/* Store the current PET navi id into the S2001c04 block of the toolkit.
 * The toolkit pointer is passed in r10; GetCurPETNavi leaves r10 unchanged. */
void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    u8 navi_id = call_GetCurPETNavi();
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    s2001c04->CurPETNaviId = navi_id;
}

/* writeCurPETNaviToS2001c04_Unk07_80010c6(r10 = toolkit) -> no results */
Next writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6();
    RETURN_TO_CALLER();
}

/* ── GetMaxAndCurHPForCurPETNavi_80010D4 ── */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);

/* Read the PET Navi's max HP, then its current HP.
 * Also reports where the current HP stat was read from. */
NaviHp read_max_and_cur_hp(u32 which_navi, u32 *cur_hp_addr) {
    NaviHp hp;
    NaviStatHword max_lookup = get_cur_pet_navi_stats_hword(which_navi, offsetof(NaviStats, MaxHP));
    NaviStatHword cur_lookup;

    hp.max_hp = max_lookup.value;
    cur_lookup = get_cur_pet_navi_stats_hword(which_navi, offsetof(NaviStats, CurHP));
    hp.cur_hp = cur_lookup.value;
    *cur_hp_addr = cur_lookup.entry_addr;
    return hp;
}

/* Current and max HP of the Navi equipped in the PET. */
NaviHp get_max_and_cur_hp(u32 which_navi) {
    u32 cur_hp_addr;
    return read_max_and_cur_hp(which_navi, &cur_hp_addr);
}

Next GetMaxAndCurHPForCurPETNavi_80010D4(void) {
    u32 cur_hp_addr;
    NaviHp hp = read_max_and_cur_hp(R0, &cur_hp_addr);
    R0 = hp.cur_hp;
    R1 = hp.max_hp;
    RETURN_TO_CALLER();
}

/* ── pet_clampNaviStatToCap_80010EC ── */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* Navi stat IDs: the clamped stat is written, and its cap is read from the stat beside it. */
enum {
    NAVI_STAT_CLAMPED = 0x40, /* stat: value being clamped and stored */
    NAVI_STAT_CAP = 0x42,     /* stat: cap for NAVI_STAT_CLAMPED */
};

/* Caps the requested value at the navi's cap stat (signed compare), then
 * stores the result as the clamped stat. */
CappedStatStore clamp_and_store_navi_stat(u32 navi, u32 value) {
    u32 limit = get_cur_pet_navi_stats_hword(navi, NAVI_STAT_CAP).value;
    if ((s32)value > (s32)limit) {
        value = limit;
    }
    NaviStatsEntryAddr written = set_cur_pet_navi_stats_hword(navi, NAVI_STAT_CLAMPED, value);
    return (CappedStatStore){value, written.entry_addr};
}

/* Same clamp and store, for callers that need nothing back. */
void cap_navi_stat_and_store(u32 navi, u32 value) {
    clamp_and_store_navi_stat(navi, value);
}

/* pet_clampNaviStatToCap_80010EC(r0 = navi, r1 = value) -> r2 = stored value, r3 = stats entry */
Next pet_clampNaviStatToCap_80010EC(void) {
    CappedStatStore result = clamp_and_store_navi_stat(R0, R1);
    R2 = result.stored_value;
    R3 = result.entry_addr;
    RETURN_TO_CALLER();
}

/* ── sub_800110A ── */
enum {
    NIBBLE_MASK = 0xF, /* selects one 4-bit nibble */
    HALFWORD_BYTES = 2 /* step between halfwords in the buffer */
};

/* Remap one halfword's four nibbles through the 16-entry nibble table at
 * A_byte_8001144. Each nibble is replaced by its table entry and placed back
 * in the same nibble position. */
static u32 remap_halfword_nibbles(u8 *table, u32 value) {
    u32 low = table[(value & NIBBLE_MASK)];
    u32 second = table[((value >> 4) & NIBBLE_MASK)];
    u32 third = table[((value >> 8) & NIBBLE_MASK)];
    u32 high = table[((value >> 12) & NIBBLE_MASK)];
    return low | (second << 4) | (third << 8) | (high << 12);
}

/* Walk the halfwords of a buffer from the last one back to the first, remapping
 * each in place. byteLength is the buffer size in bytes, and the first halfword
 * processed is at byteLength - 2. */
static void remap_halfwords_backward(u8 *buffer, u32 byteLength) {
    u8 *table = byte_8001144;
    s32 offset = byteLength - HALFWORD_BYTES;
    s32 previous;

    do {
        u16 *halfword = (u16 *)&buffer[offset];
        *halfword = remap_halfword_nibbles(table, *halfword);
        previous = offset;
        offset -= HALFWORD_BYTES;
    } while (previous >= HALFWORD_BYTES);
}

/* sub_800110A(r0 = buffer base, r1 = buffer length in bytes) */
Next sub_800110A(void) {
    remap_halfwords_backward(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── nullsub_8001154 ── */
/* nullsub_8001154: push {r4-r7,lr} / pop {r4-r7,pc}. The routine saves r4-r7 and
 * restores them unchanged before returning, so there is no work to do here. */
void return_keeping_saved_regs(void) {
}

/* nullsub_8001154(lr) -> r4-r7 unchanged, returns to caller */
Next nullsub_8001154(void) {
    return_keeping_saved_regs();
    RETURN_TO_CALLER();
}

/* ── scriptListRun_8001158 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    SPRITE_ENTRY_WORDS = 2, /* words per list entry */
};

typedef struct {
    u32 last_index;          /* index of the last entry queued, 0 if the list is empty */
    u32 attr2, layer, order; /* arguments of the last queue call */
} ScriptListRun;

/* Walks a list of two-word sprite entries, ending at the first entry whose
 * first word is zero. Each entry queues one sprite OAM entry with its two
 * words as the first two arguments and zero for the last two. The attr2, layer
 * and order passed in are returned unchanged if the list is empty. */
static ScriptListRun walk_script_list(const u32 *list, u32 attr2, u32 layer, u32 order) {
    ScriptListRun run = {0, attr2, layer, order};
    u32 queued_count = 0;
    for (const u32 *entry = list; entry[0] != 0; entry += SPRITE_ENTRY_WORDS) {
        run.attr2 = entry[1];
        run.layer = 0;
        run.order = 0;
        queue_sprite_oam_entry(entry[0], run.attr2, run.layer, run.order);
        queued_count++;
    }
    if (queued_count != 0) {
        run.last_index = queued_count - 1;
    }
    return run;
}

/* Queues every sprite of the list and returns the index of the last entry
 * queued, or 0 if the list is empty. */
u32 run_script_list(const u32 *list) {
    return walk_script_list(list, 0, 0, 0).last_index;
}

Next scriptListRun_8001158(void) {
    u32 list_address = R0;
    ScriptListRun run = walk_script_list(G(u32, list_address), R1, R2, R3);
    R2 = run.layer;
    RETURN_TO_CALLER();
}

/* ── gameState_setUnk09_8001172 ── */
/* Store the jack-out lock state in the game state that the toolkit points to.
 * Returns the game state pointer. */
u32 set_jack_out_lock_state(u8 lock_state) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->JackOutLockState = lock_state;
    return (uintptr_t)game_state;
}

/* gameState_setUnk09_8001172: lock state in R0, toolkit is A_eToolkit; game state returned in R3 */
Next gameState_setUnk09_8001172(void) {
    R3 = set_jack_out_lock_state((u8)R0);
    RETURN_TO_CALLER();
}
