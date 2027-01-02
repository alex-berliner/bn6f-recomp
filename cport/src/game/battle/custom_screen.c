/*
 * battle/custom_screen.c
 * The custom screen state machine: open, choose, confirm and close.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_initCustomScreen_8026840 ── */
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initCustomScreen_8026840(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void flag_field_change_if_pending(BattleState *battleState);
/* generated wrapper: battle_setUnk20349A5Flag_802A210 calls its typed function flag_field_change_if_pending directly (C values, no guest registers) */
static inline void call_battle_setUnk20349A5Flag_802A210(BattleState *battleState_addr) {
    flag_field_change_if_pending(battleState_addr);
}

void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge_battle_initCustomScreen_8026840(void) {
    clear_cust_gauge();
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_initCustomScreen_8026840(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

u32 battle_action_allowed(S20364C0 *unit);
/* generated wrapper: sub_8029F70 calls its typed function battle_action_allowed directly (C values, no guest registers) */
static inline u32 call_sub_8029F70(u32 unit) {
    return battle_action_allowed(G(S20364C0, unit));
}

typedef struct {
    u32 emotion;
    u32 scratch1;
    u32 scratch2;
    u32 detail;
    u32 actorAddr;
} call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840;
/* generated wrapper: battle_getActorEmotion_802A564 calls its typed function battle_getActorEmotion directly (C values, no guest registers) */
static inline call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840
call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(Rec_battle_getActorEmotion_actor *r5) {
    BattleEmotion res = battle_getActorEmotion(r5);
    return (call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840){
        res.emotion, res.transformation, res.mood, res.beastOutCounter, (u32)(uintptr_t)r5};
}

u32 count_unmasked_event_flags(void);
/* generated wrapper: countUnmaskedEventFlags_8029EC8 calls its typed function count_unmasked_event_flags directly (C values, no guest registers) */
static inline u32 call_countUnmaskedEventFlags_8029EC8(void) {
    return count_unmasked_event_flags();
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

u32 fill_grid_rect(u32 column, u32 row, u32 firstTile, u32 width, u32 height, u32 columnWise);

u32 list_selectable_candidates(u8 *work);
/* generated wrapper: battle_buildSelectableNaviList_8029EF8 calls its typed function list_selectable_candidates directly (C values, no guest registers) */
static inline u32 call_battle_buildSelectableNaviList_8029EF8(u8 *work) {
    return list_selectable_candidates(work);
}

void flush_gfx_list_and_queue_record_tiles(u32 *gfx_list, S20364C0 *screen);
/* generated wrapper: gfx_flushDataListAndContinue_802811C calls its typed function flush_gfx_list_and_queue_record_tiles directly (C values, no guest registers) */
static inline void call_gfx_flushDataListAndContinue_802811C(u32 screen) {
    flush_gfx_list_and_queue_record_tiles(G(u32, A_off_802A744), G(S20364C0, screen));
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_initCustomScreen_8026840(void) {
    return get_battle_mode();
}

void tick_beast_out_counter(S20364C0 *unit);

void beast_update_out_counter(S20364C0 *dest);
/* generated wrapper: battle_updateBeastOutCounter_802A40C calls its typed function beast_update_out_counter directly (C values, no guest registers) */
static inline void call_battle_updateBeastOutCounter_802A40C_battle_initCustomScreen_8026840(S20364C0 *dest) {
    beast_update_out_counter(dest);
}

void compact_folder_chip_list(void);
/* generated wrapper: battle_compactFolderChipList_802945A calls its typed function compact_folder_chip_list directly (C values, no guest registers) */
static inline void call_battle_compactFolderChipList_802945A_battle_initCustomScreen_8026840(void) {
    compact_folder_chip_list();
}

void expire_battle_flag(Rec_expire_battle_flag_battleObject *battleObject);
/* generated wrapper: expireBattleFlag_802A646 calls its typed function expire_battle_flag directly (C values, no guest registers) */
static inline void call_expireBattleFlag_802A646(u32 battleObject) {
    expire_battle_flag(G(Rec_expire_battle_flag_battleObject, battleObject));
}

FolderScan scan_folder_chips(void);

void init_chip_select_turn(S20364C0 *chipSelect);
/* generated wrapper: battle_initChipSelectTurn_8027E2C calls its typed function init_chip_select_turn directly (C values, no guest registers) */
static inline void call_battle_initChipSelectTurn_8027E2C(S20364C0 *chipSelect) {
    init_chip_select_turn(chipSelect);
}

void reload_custom_screen_from_chip_entries(u32 selector);

call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
/* generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 calls its typed function copy_obj_tiles_to_vram_slot directly (C values, no guest registers) */
static inline void call_sprite_CopyObjTilesToVramSlot_80281D4_battle_initCustomScreen_8026840(u32 source, u32 slot) {
    copy_obj_tiles_to_vram_slot(source, slot);
}

ChipSlotRedraw redraw_chip_slot(u32 slot, u32 graphic, u32 skip_upload);

void run_active_chip(S20364C0 *screen);

void update_player_object_slot(void);
/* generated wrapper: battle_resetRecord203CED0AndStorePlayerObject_8015940 calls its typed function update_player_object_slot directly (C values, no guest registers) */
static inline void call_sub_8015940(void) {
    update_player_object_slot();
}

u32 clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC(void);

enum {
    BATTLE_SHARED_DATA_SIZE = 0x14,
    OPENING_SCREEN_UPDATES = 0x30172,
    OPENING_SCREEN_EXTRA_UPDATE = 0x400,
    OPENING_SCREEN_CLEARED_FLAGS = 0x20130,
    NAVI_STATS_NAVI_INDEX = 0x29,
    EMOTION_WITHOUT_NAVI_CHOICE = 5,
    CUSTOM_TILEMAP_SIZE = 0x258,
    FIRST_RECT_TILE = 0x9B,
    TILE_NUMBER_MASK_battle_initCustomScreen_8026840 = 0xFFF,
    TILE_PALETTE_SHIFT = 12,
    RECT_LIST_END = 0xFF,
    CUSTOM_SCREEN_STATE_SIZE = 0x70,
    TUTORIAL_STEP_NONE = 0xFF,
    TUTORIAL_STEP_LATER_TURN = 5,
    BATTLE_MODE_LATER_TURN_TUTORIAL = 5,
    OPENING_SCREEN_STATE_09 = 0x1A,
    OPENING_SCREEN_STATE_20 = 0xFFFF,
    LAST_CHIP_SLOT = 4,
    BLANK_CHIP_ICON = 0x1FF
};

/* Chip-select state at eS20364C0, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 unk_04;
    u8 FolderChipCount;
    u8 pad_06[3];
    u8 unk_09;
    u8 pad_0A[2];
    u8 TutorialStep;
    u8 pad_0D[3];
    u8 NaviIndex;
    u8 unk_11;
    u8 pad_12[3];
    u8 unk_15;
    u8 pad_16[2];
    u8 NaviChoiceCount;
    u8 pad_19[7];
    u16 unk_20;
    u8 pad_22[22];
    u16 unk_38;
    u16 unk_3A;
} CustomScreenRecord;

/* Set up the Custom screen as it opens and advance the battle phase. */
u32 init_custom_screen(BattleState *actor) {
    CustomScreenRecord *screen = (CustomScreenRecord *)&eS20364C0;
    Rec_battle_getActorEmotion_actor *emotionActor = (Rec_battle_getActorEmotion_actor *)&eS20364C0;
    BattleState *battle = eToolkit.BattleStatePtr;

    /* Reset shared battle data on the first turn. */
    if (battle->BattlePhase == 0) {
        call_ZeroFillByWord_battle_initCustomScreen_8026840(A_dword_20349A0, BATTLE_SHARED_DATA_SIZE);
        call_battle_setUnk20349A5Flag_802A210(actor);
    }

    call_ClearCustGauge_battle_initCustomScreen_8026840();
    call_dispatch_801DACC_battle_initCustomScreen_8026840(OPENING_SCREEN_UPDATES);
    call_dispatch_801DACC_battle_initCustomScreen_8026840(OPENING_SCREEN_EXTRA_UPDATE);
    flags_clear_bits_eStruct2035280(OPENING_SCREEN_CLEARED_FLAGS);

    /* Choose the layout with Navi selection when available. */
    battle = eToolkit.BattleStatePtr;
    u32 side = battle->PlayerSide;
    u32 navi = call_GetBattleNaviStatsByte(side, NAVI_STATS_NAVI_INDEX);
    u32 tilemap = A_byte_86E625C;

    if (navi == 0) {
        u32 canSelect = call_sub_8029F70((uintptr_t)(&eS20364C0));
        if (canSelect != 0) {
            u32 emotion = call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(emotionActor).emotion;
            if (emotion != EMOTION_WITHOUT_NAVI_CHOICE) {
                u32 available = call_countUnmaskedEventFlags_8029EC8();
                if (available != 0) {
                    tilemap = A_battleCustomScreenTilemap_86E64B4;
                }
            }
        }
    }

    /* The last argument is only handed back by the copy. */
    copy_by_eight_words_CopyByEightWords(tilemap, A_unk_2035000, CUSTOM_TILEMAP_SIZE, 0);

    /* Continue the tile sequence across rectangles and palette changes. */
    const Rec_byte_8027B2C *rect = byte_8027B2C;
    u32 tile = FIRST_RECT_TILE;
    u32 height;
    do {
        tile = (tile & TILE_NUMBER_MASK_battle_initCustomScreen_8026840) | (rect->unk_04 << TILE_PALETTE_SHIFT);
        u32 x = rect->unk_00;
        u32 y = rect->unk_01;
        u32 width = rect->unk_02;
        height = rect->unk_03;
        u32 columnWise = rect->unk_05;

        tile = fill_grid_rect(x, y, tile, width, height, columnWise);
        rect++;
    } while (rect->unk_00 != RECT_LIST_END);

    /* Initialize the Custom Screen for the player's current Navi. */
    call_ZeroFillByWord_battle_initCustomScreen_8026840(A_eS20364C0, CUSTOM_SCREEN_STATE_SIZE);
    battle = eToolkit.BattleStatePtr;
    side = battle->PlayerSide;
    navi = call_GetBattleNaviStatsByte(side, NAVI_STATS_NAVI_INDEX);

    screen->NaviIndex = navi;
    screen->unk_11 = navi;
    screen->unk_15 = navi;
    screen->unk_3A = 0;
    screen->unk_38 = 0;
    screen->unk_04 = 1;
    screen->TutorialStep = TUTORIAL_STEP_NONE;

    u32 canSelect = call_sub_8029F70((uintptr_t)(&eS20364C0));
    if (canSelect != 0) {
        u32 emotion = call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(emotionActor).emotion;
        if (emotion != EMOTION_WITHOUT_NAVI_CHOICE) {
            u32 naviCount = call_battle_buildSelectableNaviList_8029EF8((u8 *)&eS20364C0);
            screen->NaviChoiceCount = naviCount;
        }
    }

    call_gfx_flushDataListAndContinue_802811C((uintptr_t)(&eS20364C0));
    screen->unk_09 = OPENING_SCREEN_STATE_09;
    screen->unk_20 = OPENING_SCREEN_STATE_20;

    /* Advance the battle phase and apply the mode-specific selection. */
    battle = eToolkit.BattleStatePtr;
    u32 phase = battle->BattlePhase;
    battle->BattlePhase = phase + 1;

    u32 mode = call_GetBattleMode_battle_initCustomScreen_8026840();
    if (phase == 0) {
        screen->TutorialStep = byte_80269BC[mode];
    } else if (mode == BATTLE_MODE_LATER_TURN_TUTORIAL) {
        if (call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(emotionActor).detail == 0) {
            screen->TutorialStep = TUTORIAL_STEP_LATER_TURN;
        }
    }

    /* Update turn counters and prepare the remaining folder chips. */
    tick_beast_out_counter(&eS20364C0);
    call_battle_updateBeastOutCounter_802A40C_battle_initCustomScreen_8026840(&eS20364C0);
    call_battle_compactFolderChipList_802945A_battle_initCustomScreen_8026840();
    call_expireBattleFlag_802A646((uintptr_t)&eS20364C0);

    screen->FolderChipCount = scan_folder_chips().count;
    call_battle_initChipSelectTurn_8027E2C(&eS20364C0);
    reload_custom_screen_from_chip_entries(1);

    /* Reset all five chip slots before starting the picker effect. */
    for (s32 slot = LAST_CHIP_SLOT; slot >= 0; --slot) {
        call_sprite_CopyObjTilesToVramSlot_80281D4_battle_initCustomScreen_8026840(BLANK_CHIP_ICON, slot);
        redraw_chip_slot(slot, 0, 1);
    }

    run_active_chip(&eS20364C0);
    call_sub_8015940();
    return clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC();
}

Next battle_initCustomScreen_8026840(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R2 = init_custom_screen(G(BattleState, saved5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── camera_isObjectInFrontOfCamera_80269D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleByteResult get_battle_byte_at_14(u32 index);
/* generated wrapper: battle_GetObjectByteAt14_800A9E2 calls its typed function get_battle_byte_at_14 directly (C values, no guest registers) */
static inline u32 call_battle_GetObjectByteAt14_800A9E2(u32 index) {
    return get_battle_byte_at_14(index).value;
}

/* Mask for the object-byte test: bits 0 and 2 mark an object in front of the camera. */
enum { OBJECT_IN_FRONT_MASK = 5 };

/* Returns 1 if the object byte (queried for slot 0) has any in-front bit set, else 0. */
u32 object_isInFrontOfCamera(void) {
    u32 objectByte = call_battle_GetObjectByteAt14_800A9E2(0);

    if ((objectByte & OBJECT_IN_FRONT_MASK) == 0) {
        return 0;
    }
    return 1;
}

/* camera_isObjectInFrontOfCamera_80269D0: returns 1 if the current battle actor is in front of
 * the camera, else 0; the second output is the in-front mask. */
Next camera_isObjectInFrontOfCamera_80269D0(void) {
    R0 = object_isInFrontOfCamera();
    RETURN_TO_CALLER();
}

/* ── camera_shouldApplyBgScrollToBothLayerPairs_80269E2 ── */
/* Jump offsets the chip-select check accepts as the first byte. */
static const u8 CHIP_SELECT_FIRST_BYTE_ALLOWED[] = {
    0x00,
    0x08,
};

/* Jump offsets the chip-select check accepts as the second byte. */
static const u8 CHIP_SELECT_SECOND_BYTE_ALLOWED[] = {
    0x00, 0x08, 0x04, 0x0C, 0x2C, 0x30, 0x34, 0x10, 0x14, 0x18, 0x1C, 0x20,
};

/* Value the rejected path compares the second byte against. */
enum {
    CHIP_SELECT_REJECT_COMPARE = 0x20,
};

/* Result of the chip-select check. allowed is 1 or 0. */

/* True when value appears in the first count entries of table. */
static bool table_contains(const u8 *table, u32 count, u8 value) {
    for (u32 i = 0; i < count; i++) {
        if (table[i] == value) {
            return true;
        }
    }
    return false;
}

/* Byte 0 of the chip-select table is allowed when it is in the first-byte list. */
static bool is_allowed_first_byte(u8 value) {
    return table_contains(CHIP_SELECT_FIRST_BYTE_ALLOWED,
                          sizeof(CHIP_SELECT_FIRST_BYTE_ALLOWED) / sizeof(CHIP_SELECT_FIRST_BYTE_ALLOWED[0]), value);
}

/* Byte 1 of the chip-select table is allowed when it is in the second-byte list. */
static bool is_allowed_second_byte(u8 value) {
    return table_contains(CHIP_SELECT_SECOND_BYTE_ALLOWED,
                          sizeof(CHIP_SELECT_SECOND_BYTE_ALLOWED) / sizeof(CHIP_SELECT_SECOND_BYTE_ALLOWED[0]), value);
}

ChipSelectCheck check_chip_select_offsets(void) {
    u8 first_byte = eS20364C0.JumpOffset00;
    u8 second_byte = eS20364C0.CustMenuState;
    ChipSelectCheck check;

    if (is_allowed_first_byte(first_byte)) {
        check.allowed = 1;
        check.cmp_lhs = first_byte;
        check.cmp_rhs = first_byte;
    } else if (is_allowed_second_byte(second_byte)) {
        check.allowed = 1;
        check.cmp_lhs = second_byte;
        check.cmp_rhs = second_byte;
    } else {
        /* Not allowed: the last compare is the second byte against the reject value,
         * which differs, so the not-equal flags stay set. */
        check.allowed = 0;
        check.cmp_lhs = second_byte;
        check.cmp_rhs = CHIP_SELECT_REJECT_COMPARE;
    }
    return check;
}

/* camera_shouldApplyBgScrollToBothLayerPairs_80269E2() -> allowed flag, sets flags from the last compare. */
Next camera_shouldApplyBgScrollToBothLayerPairs_80269E2(void) {
    ChipSelectCheck check = check_chip_select_offsets();
    R0 = check.allowed;
    RETURN_TO_CALLER();
}

/* ── battle_endSequenceDispatchStateTick_8026A28 ── */
AffineActorInit init_affine_actor(S20364C0 *actor);
CustMenuStepResult cust_menu_main_step(u32 caller_r5);
FrameUpdateResult battle_object_frame_update(S20364C0 *object);

/* Steps of the custom menu object, entries of the handler table off_8026A3C (byte offsets). */
enum { CUST_MENU_ALLOC_ACTOR = 0, CUST_MENU_MAIN = 4, CUST_MENU_FRAME_UPDATE = 8 };

/* Run the handler of the custom menu's current step. Returns the handler's status.
 * second and third receive what two of the handlers leave. */
u32 step_custom_screen(u32 caller_value, u32 *second, u32 *third) {
    switch (eS20364C0.JumpOffset00) {
    case CUST_MENU_ALLOC_ACTOR: {
        AffineActorInit init = init_affine_actor(&eS20364C0);
        *second = init.table_index;
        *third = init.scale_y;
        return init.status;
    }
    case CUST_MENU_MAIN:
        return cust_menu_main_step(caller_value).result;
    case CUST_MENU_FRAME_UPDATE: {
        FrameUpdateResult update = battle_object_frame_update(&eS20364C0);
        *second = update.dispatch_value;
        *third = A_eToolkit; /* as left by the sound step */
        return update.state;
    }
    default: /* past the table: never stored */
        return 0;
    }
}

/* battle_endSequenceDispatchStateTick_8026A28() -> r0 = status, r2, r3; r5 is preserved */
Next battle_endSequenceDispatchStateTick_8026A28(void) {
    u32 saved_r5 = R5;
    R0 = step_custom_screen(saved_r5, &R2, &R3);
    SET_FLAGS_NZ(R0);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_allocActorAndStartAffine_8026A50 ── */
ActorIndexResult allocate_actor_index(void);
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);

enum {
    AFFINE_START_SIZE = 0x40,      /* width and height given to a new actor's affine transform */
    ACTOR_STATE_AFFINE_STARTED = 4 /* state the actor moves to once its transform is set up */
};

/* Set up a freshly spawned actor for affine sprite drawing: allocate an actor
 * index, store it in the actor record, start the affine transform for that
 * index, then advance the actor's state. The status is always 0. */
AffineActorInit init_affine_actor(S20364C0 *actor) {
    u32 actor_index = allocate_actor_index().slot;

    actor->ActorIndex = actor_index;

    AffineSetup setup = set_affine_entries(0, AFFINE_START_SIZE, actor_index, AFFINE_START_SIZE);

    /* one word store: sets the state byte and clears the three step bytes after it */
    *(u32 *)&actor->JumpOffset00 = ACTOR_STATE_AFFINE_STARTED;
    return (AffineActorInit){0, setup.table_index, setup.scale_y};
}

/* Allocate an actor index for the object and start its affine transform. */
Next battle_allocActorAndStartAffine_8026A50(void) {
    AffineActorInit init = init_affine_actor(G(S20364C0, R5));
    R0 = init.status;
    R2 = init.table_index;
    R3 = init.scale_y;
    RETURN_TO_CALLER();
}

/* ── object_runFrameUpdate_8026A6C ── */
sub_80062EC_result run_sub_80062EC(u32 slot);
void custom_gauge_end_turn(void);
ClearFlagBitResult clear_flag_word_bit(u32 bit_index);
void play_transformation_sounds(void);
u32 dispatch_pending_event(void);

/* Per-frame update for a battle object: runs the custom gauge end-turn step,
 * clears the object's flag bit, resets the second screen-fade slot, plays the
 * transformation sounds, then dispatches pending battle events. */
FrameUpdateResult battle_object_frame_update(S20364C0 *object) {
    FrameUpdateResult result;

    custom_gauge_end_turn();
    clear_flag_word_bit(object->ActorIndex);
    run_sub_80062EC((uintptr_t)object);
    play_transformation_sounds();
    result.dispatch_value = dispatch_pending_event();
    result.state = object->Unk_04;
    return result;
}

/* object_runFrameUpdate_8026A6C: r5 = object -> r0 = byte at object+4 */
Next object_runFrameUpdate_8026A6C(void) {
    FrameUpdateResult result = battle_object_frame_update(G(S20364C0, R5));
    R0 = result.state;
    R2 = result.dispatch_value;
    /* The toolkit address, as left by the sound step. */
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── custMenuMainMaybe_8026A88 ── */
/* Register contract for the custom-menu state machine step:
 * dispatches the handler selected by oS20364C0_CustMenuState from the table at
 * off_8026AA4, then runs the shared per-frame update custMenu_dispatchState_802A2B0. Both are
 * called with the menu work area (0x020364C0) in r5; the state handler also
 * receives the raw table offset in r0 and its own table entry in r1, exactly
 * as the original's jump-table dispatch leaves the registers. */

/* register form: calls the custom-menu state handlers (battle_custMenuAnimateCursorToOK_8026B04,
 * custMenuUpdateWaitSelectionState_8026CCC, scrollStrip_update_8026BF4, battleObject_chipSelectOverlayTick,
 * custMenu_runStateMachineThenSetState14_8026DB0, battle_endChipSelectionBeginTurn_8026DC4, chatbox_stateMaybeFinishText_8026E4C,
 * battle_updateObjectByKind_8026E98, battle_runTutorialDialog_8026FC0, battleObject_chipSelectStateTick, customScreen_runShuffleFrameStep_80271F8,
 * chatbox_dispatchStateHandler_802728C, battleObject_dispatchModeHandler_80273A4, chatbox_resetTextStateIfHidden_80273EC,
 * customScreen_chipSelectTick_8027406, custMenu_setByte1To4_802753E, battleObject_chipSelectUpdate, battleObjectStep, battleObject_chipSelectAnimTick_802770C,
 * battle_customScreen_playOpenAnimStep_8027834, battle_customScreenChipUseAnimStep, battle_customScreen_refreshSlotStrip_802794A, battleObject_chipSelectTick, battleObject_tickPhaseDispatch_8027A58) outside
 * this file; they have no typed C interface yet */
static void run_state_handler(u32 state_offset, S20364C0 *self) {
    u32 handler = LD32(A_off_8026AA4 + state_offset);

    /* handlers see the table offset in r0 */
    R1 = handler;              /* the original holds the table entry in r1 across bx */
    R5 = (u32)(uintptr_t)self; /* handlers receive the menu work area in r5 */

    /* JumpOffset01 always holds one of the word offsets into the handler
     * table, so switch on it directly; the table entry above is what the
     * original would have jumped through. */
    switch (state_offset) {
    case 0x00:
        GUEST_CALL(battle_custMenuAnimateCursorToOK_8026B04);
        break;
    case 0x04:
        GUEST_CALL(custMenuUpdateWaitSelectionState_8026CCC);
        break;
    case 0x08:
        GUEST_CALL(scrollStrip_update_8026BF4);
        break;
    case 0x0C:
        GUEST_CALL(battleObject_chipSelectOverlayTick);
        break;
    case 0x10:
        GUEST_CALL(custMenu_runStateMachineThenSetState14_8026DB0);
        break;
    case 0x14:
        GUEST_CALL(battle_endChipSelectionBeginTurn_8026DC4);
        break;
    case 0x18:
        GUEST_CALL(chatbox_stateMaybeFinishText_8026E4C);
        break;
    case 0x1C:
        GUEST_CALL(battle_updateObjectByKind_8026E98);
        break;
    case 0x20:
        GUEST_CALL(battle_runTutorialDialog_8026FC0);
        break;
    case 0x24:
        GUEST_CALL(battleObject_chipSelectStateTick);
        break;
    case 0x28:
        GUEST_CALL(customScreen_runShuffleFrameStep_80271F8);
        break;
    case 0x2C:
        GUEST_CALL(chatbox_dispatchStateHandler_802728C);
        break;
    case 0x30:
        GUEST_CALL(battleObject_dispatchModeHandler_80273A4);
        break;
    case 0x34:
        GUEST_CALL(chatbox_resetTextStateIfHidden_80273EC);
        break;
    case 0x38:
        GUEST_CALL(customScreen_chipSelectTick_8027406);
        break;
    case 0x3C:
        GUEST_CALL(custMenu_setByte1To4_802753E);
        break;
    case 0x40:
        GUEST_CALL(battleObject_chipSelectUpdate);
        break;
    case 0x44:
        GUEST_CALL(battleObjectStep);
        break;
    case 0x48:
        GUEST_CALL(battleObject_chipSelectAnimTick_802770C);
        break;
    case 0x4C:
        GUEST_CALL(battle_customScreen_playOpenAnimStep_8027834);
        break;
    case 0x50:
        GUEST_CALL(battle_customScreenChipUseAnimStep);
        break;
    case 0x54:
        GUEST_CALL(battle_customScreen_refreshSlotStrip_802794A);
        break;
    case 0x58:
        GUEST_CALL(battleObject_chipSelectTick);
        break;
    case 0x5C:
        GUEST_CALL(battleObject_tickPhaseDispatch_8027A58);
        break;
    default:
        break; /* unreachable: the state byte is always a table offset */
    }
}

/* register form: calls custMenu_dispatchState_802A2B0 outside this file, which has no typed C interface yet */
static void run_menu_update(u32 self) {
    R5 = self; /* custMenu_dispatchState_802A2B0 receives the menu work area in r5 */
    GUEST_CALL(custMenu_dispatchState_802A2B0);
}

/* Advance the custom menu state machine one frame: run the handler for the
 * current state, then the shared per-frame update. r0 comes back 0 (the
 * original's `movs r0,#0`, which sets Z set / N clear and leaves C/V alone). */
CustMenuStepResult cust_menu_main_step(u32 caller_r5) {
    /* fixed work area 0x020364C0 */
    u32 state_offset = eS20364C0.CustMenuState;

    run_state_handler(state_offset, &eS20364C0);
    run_menu_update(A_eS20364C0);

    {
        CustMenuStepResult out;
        out.result = 0;
        out.caller_r5 = caller_r5;
        return out;
    }
}

/* custMenuMainMaybe_8026A88(void) -> r0 = 0 with Z set / N clear (from the
 * original's final `movs r0,#0`), r5 preserved, other registers as the
 * callees leave them. */
Next custMenuMainMaybe_8026A88(void) {
    CustMenuStepResult out = cust_menu_main_step(R5);
    R0 = out.result;
    R5 = out.caller_r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_custMenuAnimateCursorToOK_8026B04 ── */
/* Number of tile entries per animation row */
#define TILEMAP_COLS 0x14
/* Byte stride between successive tilemap columns */
#define TILEMAP_STRIDE 0x1E
/* Total animation countdown value */
#define TILE_ANIM_TOTAL 0x78
/* Tile rows per animation frame */
#define TILE_ROW_COUNT 0xF
/* Camera scroll step (dword_8026CC8) */
#define CAMERA_SCROLL_STEP 0x18000
/* Jump offset for the trigger-selection state */
#define JUMP_OFFSET_TRIGGER 0x2C
/* Jump offset for wait-selection state */
#define JUMP_OFFSET_WAIT_SEL 4

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect_battle_custMenuAnimateCursorToOK_8026B04(u32 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

void set_navi_status_gfx(u8 status_gfx);
/* generated wrapper: battle_setNaviStatusGfx_801E71C calls its typed function set_navi_status_gfx directly (C values, no guest registers) */
static inline void call_bg_scroll_apply(u32 scroll_delta) {
    set_navi_status_gfx((u8)scroll_delta);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_bg_flags(u32 flags) {
    run_update_handlers_dispatch_801DACC(flags, false);
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_tile_bg_setup(u32 rows, u32 start) {
    post_battle_event(rows, start);
}

/* register form: calls bgmap_WriteTileIdAtBlock_800187C outside this file, which has no typed C interface yet */
static void write_bg_tile(u32 row, u32 col, u32 bg_index, u16 tile_id) {
    R0 = row;
    R1 = col;
    R2 = bg_index;
    R3 = tile_id;
    GUEST_CALL(bgmap_WriteTileIdAtBlock_800187C);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_get_battle_mode_sub_8026B04(void) {
    return get_battle_mode();
}

/* register form: calls RetrieveAndRenderEnemyVirusNamesInBattle_801E574 outside this file, which has no typed C interface yet */
static void render_enemy_virus_names(void) {
    GUEST_CALL(RetrieveAndRenderEnemyVirusNamesInBattle_801E574);
}

/* register form: calls battle_damagePlayerLeave1HP_8013FD0 outside this file, which has no typed C interface yet */
static void damage_player_leave_1hp(u32 player_index) {
    R0 = player_index;
    GUEST_CALL(battle_damagePlayerLeave1HP_8013FD0);
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
/* register form: its callers hand on the r2 and r3 that the chip select tick leaves */
static inline void call_s20364c0_finalize(S20364C0 *self) {
    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(self), &R2, &R3);
}

/* Update the tile-scrolling battle object (S20364C0).
 * self:    pointer to the state struct (r5)
 * toolkit: global toolkit pointer (r10)
 * r4, r6:  caller-saved values that battleObject_chipSelectAnimTick_8029C08 reads via those registers.
 * R2/R3 are written as guest registers inside the camera path because the game
 * passes them forward through multiple GUEST_CALLs to battleObject_chipSelectAnimTick_8029C08. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void s20364c0_update_inner(S20364C0 *self) {
    /* --- Initialization (only when state flag is zero) --- */
    if (LD8((u32)(uintptr_t)self + oS20364C0_StateHandled) == 0) {
        play_sound_effect_battle_custMenuAnimateCursorToOK_8026B04(SOUND_SELECT_79);

        Rec_s20364c0_update_render_info *render_info =
            G(Rec_s20364c0_update_render_info, LD32((u32)(uintptr_t)&eToolkit + oToolkit_RenderInfoPtr));
        ST16((u32)(uintptr_t)render_info + 0x18, TILE_ANIM_TOTAL);

        call_bg_scroll_apply(0);
        call_dispatch_bg_flags(0x80);
        call_tile_bg_setup(TILE_ROW_COUNT, 0);

        ST32((u32)(uintptr_t)self + 0x44, TILE_ROW_COUNT);
        ST32((u32)(uintptr_t)self + 0x40, TILE_ANIM_TOTAL);
        ST8((u32)(uintptr_t)self + oS20364C0_StateHandled, TILE_ANIM_TOTAL);
    }

    /* --- Tile-rendering loop --- */
    u32 progress = LD32((u32)(uintptr_t)self + 0x40) - 0xc;
    u32 rows = ((4 & progress) >> 2) + 1;

    for (u32 row_iter = 0; row_iter < rows; row_iter++) {
        u32 tile_index = LD32((u32)(uintptr_t)self + 0x44) - 1;
        ST32((u32)(uintptr_t)self + 0x44, tile_index);
        u32 tilemap_ptr = A_unk_2035000 + tile_index * 2;

        for (u32 col = 0; col < TILEMAP_COLS; col++) {
            u16 tile_id = LD16(tilemap_ptr);
            write_bg_tile(tile_index, col, 3, tile_id);
            tilemap_ptr += TILEMAP_STRIDE;
        }
    }

    /* --- Camera adjustment: if not in battle mode 1, scroll camera up --- */
    if (call_get_battle_mode_sub_8026B04() != 1) {
        Rec_s20364c0_update_camera *camera =
            G(Rec_s20364c0_update_camera, LD32((u32)(uintptr_t)&eToolkit + oToolkit_CameraPtr));
        ST32((u32)(uintptr_t)camera + 0x34, LD32((u32)(uintptr_t)camera + 0x34) - CAMERA_SCROLL_STEP);
        /* register form: battleObject_chipSelectAnimTick_8029C08 reads r2/r3 as accumulated register state; C locals
         * cannot flow into those guest registers through the intervening GUEST_CALLs */
        R2 = (u32)(uintptr_t)camera;
        R3 = CAMERA_SCROLL_STEP;
    }

    /* --- Write back progress and scroll position --- */
    ST32((u32)(uintptr_t)self + 0x40, progress);
    Rec_s20364c0_update_render_info *render_info =
        G(Rec_s20364c0_update_render_info, LD32((u32)(uintptr_t)&eToolkit + oToolkit_RenderInfoPtr));
    ST16((u32)(uintptr_t)render_info + 0x18, progress);
    call_bg_scroll_apply(TILE_ANIM_TOTAL - progress);

    /* --- When animation completes (progress reached zero): resolve outcome --- */
    if (progress == 0) {
        BattleState *battle_state = G(BattleState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_BattleStatePtr));

        if (LD8((u32)(uintptr_t)battle_state + oBattleState_BattlePhase) == 1) {
            render_enemy_virus_names();
        } else {
            damage_player_leave_1hp(0);
            damage_player_leave_1hp(1);
        }

        /* Choose next state based on the mode byte in self */
        u8 mode = LD8((u32)(uintptr_t)self + oS20364C0_FirstBattleTutorialStep);
        bool go_wait;

        if (mode == 0xFF) {
            go_wait = true;
        } else if (mode != 5) {
            go_wait = false;
        } else {
            Rec_s20364c0_update_bs *bs =
                G(Rec_s20364c0_update_bs, LD32((u32)(uintptr_t)&eToolkit + oToolkit_BattleStatePtr));
            go_wait = (LD8((u32)(uintptr_t)bs + 7) >= 5);
        }

        if (go_wait) {
            ST8((u32)(uintptr_t)self + oS20364C0_CustMenuState, JUMP_OFFSET_WAIT_SEL);
        } else {
            ST8((u32)(uintptr_t)self + oS20364C0_CustMenuState, JUMP_OFFSET_TRIGGER);
        }
        ST16((u32)(uintptr_t)self + oS20364C0_StateHandled, 0);
    }

    /* --- Finalize: call object method that produces this function's return registers --- */
    call_s20364c0_finalize(self);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void s20364c0_update(S20364C0 *self) {
    u32 kept_r5 = R5;
    s20364c0_update_inner(self);
    R5 = kept_r5;
}

/* battle_custMenuAnimateCursorToOK_8026B04(r5=self, r10=toolkit, r4, r6=state for battleObject_chipSelectAnimTick_8029C08) -> all regs + flags */
Next battle_custMenuAnimateCursorToOK_8026B04(void) {
    s20364c0_update(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── scrollStrip_update_8026BF4 ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
u32 clear_fixed_background_rect(void);
BattleState *clear_battle_state_flags(u32 clear_mask);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 get_battle_mode(void);
void set_navi_status_gfx(u8 status_gfx);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);

enum {
    SLIDE_OUT_UPDATE_REQUEST = 0x2000,
    SLIDE_OUT_BATTLE_FLAG = 4,
    SLIDE_OUT_PIXELS = 12, /* a frame, which is one and a half tiles: one column and two columns in turn */
    SLIDE_OUT_END = 120,
    SLIDE_OUT_HALF_TILE_BIT = 4,
    SLIDE_OUT_TWO_COLUMNS = 2,
    SLIDE_OUT_TILE_BLOCK = 3,
    SLIDE_OUT_ROWS = 20,
    SLIDE_OUT_EMPTY_COLUMN = 0x08026C88, /* the zeros behind the code of this function */
    SLIDE_OUT_CAMERA_STEP = 0x18000,     /* 16.16: 1.5 pixels */
    BATTLE_MODE_LINK = 1
};

/* One frame of the custom screen sliding out to the left: clear the columns that it leaves, and move the camera back. */
void slide_custom_screen_out(S20364C0 *screen) {
    if (!screen->StateHandled) {
        screen->StepTimer2 = 0;
        screen->StepTimer = 0;
        screen->StateHandled = true;
        run_update_handlers_dispatch_801DACC(SLIDE_OUT_UPDATE_REQUEST, false);
        clear_fixed_background_rect();
        clear_battle_state_flags(SLIDE_OUT_BATTLE_FLAG);
    }

    u32 scroll = screen->StepTimer + SLIDE_OUT_PIXELS;
    u32 columns = scroll & SLIDE_OUT_HALF_TILE_BIT ? 1 : SLIDE_OUT_TWO_COLUMNS;
    for (u32 i = 0; i < columns; i++) {
        copy_background_tile_block(screen->StepTimer2++, 0, SLIDE_OUT_TILE_BLOCK,
                                   (u16 *)(uintptr_t)SLIDE_OUT_EMPTY_COLUMN, 1, SLIDE_OUT_ROWS);
    }
    if (get_battle_mode() != BATTLE_MODE_LINK) {
        eToolkit.CameraPtr->Y += SLIDE_OUT_CAMERA_STEP;
    }
    screen->StepTimer = scroll;
    eToolkit.RenderInfoPtr->BG2ScrollX = scroll;
    set_navi_status_gfx(SLIDE_OUT_END - scroll);
    if (scroll == SLIDE_OUT_END) {
        screen->CustMenuState = screen->CustMenuStepTimer; /* holds the state that comes next */
        screen->StateHandled = false;
    }
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen);
}

/* scrollStrip_update_8026BF4(r5 = custom screen) */
Next scrollStrip_update_8026BF4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    slide_custom_screen_out(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── custMenuUpdateWaitSelectionState_8026CCC ── */
u32 compute_puppeteer_switch_element_with_bit(u32 query, u32 *second_out, u32 *element_bit);
void handle_custom_menu_input(u32 pickerParam, u32 pickerData, S20364C0 *menu, u32 battle, Joypad *joypad);
void draw_cust_menu_selection(S20364C0 *screen);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);
probe_result update_ending_background(S20364C0 *screen, u16 *ending_tiles, u32 tile_offset, u32 *data_address);

enum {
    NO_SWITCH_ELEMENT = 0xFF,             /* the puppeteer check chose no element */
    CUST_MENU_STATE_SWITCH_ELEMENT = 0x40 /* menu state that applies the chosen element */
};

/* Wait-for-selection step of the custom menu. Once the puppeteer switch element
 * is known, it is latched and the menu moves on. Until then, each menu sub-system
 * is ticked in order, and the wait counter is advanced.
 * The two effect words are shared by the steps: each one reads what the steps
 * before it left there. */
static void cust_menu_update_wait_selection(u32 *effect_arg, u32 *effect_data, S20364C0 *menu, u32 battle,
                                            u16 *ending_tiles) {
    u32 second_value;
    u32 element = compute_puppeteer_switch_element_with_bit(*effect_arg, &second_value, effect_arg);

    if (element != NO_SWITCH_ELEMENT) {
        /* A switch element was chosen: latch it, request the chip select
         * update, and reset the wait counter. */
        menu->PuppeteerSwitchElement = element;
        menu->CustMenuState = CUST_MENU_STATE_SWITCH_ELEMENT;
        menu->StateHandled = 0;
        menu->StepTimer = 0;
        return;
    }

    /* Nothing chosen yet: run the menu sub-systems and count the wait. */
    handle_custom_menu_input(*effect_arg, *effect_data, menu, battle, eToolkit.JoypadPtr);
    draw_cust_menu_selection(menu);
    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(menu), effect_arg, effect_data);
    FrameTileUploadResult upload = upload_frame_tiles(menu, *effect_arg, *effect_data);

    u32 data_address = upload.record_word3;
    probe_result background = update_ending_background(menu, ending_tiles, upload.record_word2, &data_address);
    *effect_arg = background.tile_offset;
    *effect_data = data_address;

    menu->StepTimer++;
}

/* custMenuUpdateWaitSelectionState_8026CCC(r2, r5, r6, r10) -> r2, r3 */
Next custMenuUpdateWaitSelectionState_8026CCC(void) {
    /* The original keeps r4 to r7; register code inside the callees may not. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    cust_menu_update_wait_selection(&R2, &R3, G(S20364C0, R5), R6, cleared_selection_tiles);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectOverlayTick ── */
void set_navi_status_gfx(u8 status_gfx);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
u32 clear_fixed_background_rect(void);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 compute_puppeteer_switch_element(u32 query, u32 *second_out);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
void run_selected_routines(u32 mask);

enum {
    OVERLAY_OPEN = 0,  /* draw the overlay */
    OVERLAY_SHOWN = 1, /* wait for a button press */
    OVERLAY_CLOSE = 2, /* finish up and leave this mode */

    MENU_STATE_AFTER_OVERLAY = 4,

    OVERLAY_SCROLL_X = 0x78,
    NAVI_STATUS_GFX_AFTER_OVERLAY = 0x78,
    OVERLAY_HUD_FLAGS = 0x2000,

    OVERLAY_TILE_BLOCK = 3,
    OVERLAY_WIDTH = 15,  /* in tiles */
    OVERLAY_HEIGHT = 20, /* in tiles */

    NO_ELEMENT_SWITCH = 0xFF,
    BATTLE_KIND_WITH_SCENE_SETUP = 1,

    /* bytes of stack the tick's own frame takes */
    TICK_FRAME_SIZE = 12
};

/* layout as this function uses it */

/* Values the tick hands on; a keep mask of all ones leaves what the last callee left. */
typedef struct {
    u32 fillResult;
    u32 keepFillResult;
    u32 renderInfoOrZero;
    u32 keepRenderInfoOrZero;
} ChipOverlayTickResult;

/* What drawing the button leaves, when it is the last thing the tick does. */
static ChipOverlayTickResult button_draw_result(ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 tick) {
    u32 kept = tick.drawn ? 0 : -1;
    return (ChipOverlayTickResult){tick.layer_or_table_index, kept, tick.scale_y, kept};
}

/* Per-frame tick of the chip select overlay. */
static ChipOverlayTickResult chip_select_overlay_tick(u32 elementQuery, S20364C0 *self, u32 probeArgument) {
    Rec_chip_select_overlay_tick_renderInfo *renderInfo =
        (Rec_chip_select_overlay_tick_renderInfo *)eToolkit.RenderInfoPtr;
    u8 state = self->StateHandled;

    if (state == OVERLAY_CLOSE) {
        ChipOverlayTickResult drawn =
            button_draw_result(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(self));
        self->CustMenuState = MENU_STATE_AFTER_OVERLAY;
        self->StateHandledAndCustMenuStep = 0; /* also resets the menu step */
        return drawn;
    }

    if (state == OVERLAY_OPEN) {
        self->StateHandled = OVERLAY_SHOWN;
        renderInfo->unk_18 = OVERLAY_SCROLL_X;
        set_navi_status_gfx(0);
        run_update_handlers_dispatch_801DACC(OVERLAY_HUD_FLAGS, false);
        clear_fixed_background_rect();
        u32 fillResult = fill_background_rect(0, 0, OVERLAY_TILE_BLOCK, 0, OVERLAY_WIDTH, OVERLAY_HEIGHT);
        play_sound_effect(SOUND_CUR_MOVE_80, fillResult);
        return (ChipOverlayTickResult){fillResult, 0, 0, 0};
    }

    /* Shown: close on any button press, or when the puppeteer element check asks for it */
    if (eToolkit.JoypadPtr->Pressed == 0) {
        u32 secondElement;
        if (compute_puppeteer_switch_element(elementQuery, &secondElement) == NO_ELEMENT_SWITCH) {
            return (ChipOverlayTickResult){0, -1, (uintptr_t)renderInfo, 0};
        }
    }

    self->StateHandled = OVERLAY_CLOSE;
    renderInfo->unk_18 = 0;
    set_navi_status_gfx(NAVI_STATUS_GFX_AFTER_OVERLAY);
    CopyTilesResult copy =
        copy_background_tile_block(0, 0, OVERLAY_TILE_BLOCK, unk_2035000, OVERLAY_WIDTH, OVERLAY_HEIGHT);
    ChipOverlayTickResult drawn = button_draw_result(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(self));
    play_sound_effect(SOUND_CUR_MOVE_80, copy.offset);

    BattleState *battleState = eToolkit.BattleStatePtr;
    if (battleState->BattlePhase == BATTLE_KIND_WITH_SCENE_SETUP) {
        run_selected_routines(OVERLAY_HUD_FLAGS);
        return (ChipOverlayTickResult){0, -1, 0, -1}; /* as the routines leave them */
    }

    return drawn;
}

/* battleObject_chipSelectOverlayTick(r5 = self) -> r2, r3. On some paths these two are what the callees leave in
 * them, possibly an address in the stack frame, so r3 starts as the original loads it and SP is at its depth. */
Next battleObject_chipSelectOverlayTick(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = (uintptr_t)eToolkit.RenderInfoPtr, SP -= TICK_FRAME_SIZE;
    ChipOverlayTickResult result = chip_select_overlay_tick(R2, G(S20364C0, R5), R4);
    SP += TICK_FRAME_SIZE;
    R2 = (R2 & result.keepFillResult) | result.fillResult;
    R3 = (R3 & result.keepRenderInfoOrZero) | result.renderInfoOrZero;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── custMenu_runStateMachineThenSetState14_8026DB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4;
    Rec_enter_state_14_if_ready_self *r5;
    u32 r6, r8, r9, r10, r11, r12;
} call_sub_802B734_result;
/* register form: generated wrapper: stateMachine_updateAndDispatch_802B734 has no typed C interface yet */
static inline call_sub_802B734_result call_sub_802B734(u32 r2, u32 r4, u32 r6) {
    R2 = r2;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(stateMachine_updateAndDispatch_802B734);
    return (call_sub_802B734_result){R0, R1, R2, R3,  R4,  G(Rec_enter_state_14_if_ready_self, R5),
                                     R6, R8, R9, R10, R11, R12};
}

enum {
    OBJ_STATE_14 = 0x14,
};

/* Run the check in stateMachine_updateAndDispatch_802B734; if it succeeds, switch the object to state 0x14
 * and restart that state from the beginning. The object pointer used is the one
 * stateMachine_updateAndDispatch_802B734 leaves in r5. */
void enter_state_14_if_ready(u32 r2, u32 r4, u32 r6) {
    call_sub_802B734_result check = call_sub_802B734(r2, r4, r6);

    if (check.r0 != 0) {
        Rec_enter_state_14_if_ready_self *self = check.r5;

        self->unk_01 = OBJ_STATE_14;
        self->unk_02 = 0;
    }
}

/* custMenu_runStateMachineThenSetState14_8026DB0(r2, r4, r6, r7 passed on to stateMachine_updateAndDispatch_802B734; r5 = object).
 * The output registers are those stateMachine_updateAndDispatch_802B734 leaves behind. */
Next custMenu_runStateMachineThenSetState14_8026DB0(void) {
    enter_state_14_if_ready(R2, R4, R6);
    RETURN_TO_CALLER();
}

/* ── battle_endChipSelectionBeginTurn_8026DC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void custom_gauge_end_turn(void);
/* generated wrapper: battle_customGauge_EndTurn_8027D78 calls its typed function custom_gauge_end_turn directly (C values, no guest registers) */
static inline void call_battle_customGauge_EndTurn_8027D78(void) {
    custom_gauge_end_turn();
}

void tally_chips_by_class(void);
/* generated wrapper: folder_tallyChipsByClass_802A4FC calls its typed function tally_chips_by_class directly (C values, no guest registers) */
static inline void call_folder_tallyChipsByClass_802A4FC(void) {
    tally_chips_by_class();
}

void backup_battle_state_for_restart(void);
/* generated wrapper: battle_backupStateForRestart_800B3A2 calls its typed function backup_battle_state_for_restart directly (C values, no guest registers) */
static inline void call_battle_backupStateForRestart_800B3A2(void) {
    backup_battle_state_for_restart();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_endChipSelectionBeginTurn_8026DC4(void) {
    return get_battle_effects_GetBattleEffects();
}

void set_hud_variant(u32 variant);

TrackedIdMatch match_tracked_ids(u32 id);

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

void transfer_battle_hand_navi_stats(void);

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_endChipSelectionBeginTurn_8026DC4(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48(u32 mask) {
    run_selected_routines(mask);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

enum {
    BATTLE_EFFECT_HUD_REFRESH = 8, /* battle effect bit: the HUD is redone when the turn starts */
    HUD_VARIANT_DEFAULT = 0,
    TURN_SYNC_ID = 0x56789123,       /* id both tracked slots must hold before the turn starts */
    HUD_VARIANT_UPDATE_BIT = 0x1000, /* HUD update handler bit */
    TURN_SCENE_ROUTINE_BIT = 2,      /* battle scene setup routine run at turn start */
    TURN_REQUEST_BIT = 2,            /* request bit posted at turn start */
    TUTORIAL_STEP_NONE_battle_endChipSelectionBeginTurn_8026DC4 = 0xFF,
    TUTORIAL_STEP_NO_PROMPT_A = 3,
    TUTORIAL_STEP_NO_PROMPT_B = 4,
    TUTORIAL_STEP_NO_PROMPT_C = 5,
    CUST_STATE_TUTORIAL_PROMPT = 0x30,
    SELECTION_STATE_BEGIN_TURN = 8
};

/* End chip selection and begin the turn once both tracked ids match.
 * checked_id receives the sync id at the time of the check (later calls may replace it);
 * transfer_kept is a value that must survive the hand transfer.
 * Returns the second tracked id while waiting, else the request word. */
u32 battle_endChipSelectionBeginTurn(S20364C0 *state, u32 *checked_id, u32 *transfer_kept) {
    /* First pass this turn: end the custom gauge, tally chips, back up state. */
    if (state->StateHandled == 0) {
        call_battle_customGauge_EndTurn_8027D78();
        state->StateHandled = 1;
        call_folder_tallyChipsByClass_802A4FC();
        call_battle_backupStateForRestart_800B3A2();
        if (call_GetBattleEffects_battle_endChipSelectionBeginTurn_8026DC4() & BATTLE_EFFECT_HUD_REFRESH) {
            set_hud_variant(HUD_VARIANT_DEFAULT);
        }
    }

    /* Continue only when the tracked IDs match. */
    TrackedIdMatch match = match_tracked_ids(TURN_SYNC_ID);
    *checked_id = TURN_SYNC_ID;
    if (match.matched == 0) {
        return match.tracked_id;
    }

    call_battle_resetLinkSyncFlags_800B460();
    u32 held_value = *transfer_kept;
    transfer_battle_hand_navi_stats();
    *transfer_kept = held_value;
    *checked_id = TURN_SYNC_ID;
    if (call_GetBattleEffects_battle_endChipSelectionBeginTurn_8026DC4() & BATTLE_EFFECT_HUD_REFRESH) {
        flags_clear_bits_eStruct2035280(HUD_VARIANT_UPDATE_BIT);
        call_dispatch_801DACC_battle_endChipSelectionBeginTurn_8026DC4(HUD_VARIANT_UPDATE_BIT);
    }
    call_dispatch_801DA48(TURN_SCENE_ROUTINE_BIT);
    SetRequestBitsResult request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(TURN_REQUEST_BIT);

    /* Outside the scripted tutorial prompts the turn begins; otherwise the
     * custom menu goes to the prompt state and its step counters restart. */
    u8 tutorial_step = state->FirstBattleTutorialStep;
    if (tutorial_step == TUTORIAL_STEP_NONE_battle_endChipSelectionBeginTurn_8026DC4 ||
        tutorial_step == TUTORIAL_STEP_NO_PROMPT_A || tutorial_step == TUTORIAL_STEP_NO_PROMPT_B ||
        tutorial_step == TUTORIAL_STEP_NO_PROMPT_C) {
        state->JumpOffset00 = SELECTION_STATE_BEGIN_TURN;
    } else {
        state->CustMenuState = CUST_STATE_TUTORIAL_PROMPT;
        state->StateHandledAndCustMenuStep = 0;
    }
    return request.bits;
}

/* Thin adapter: r5 holds the battle state pointer. */
Next battle_endChipSelectionBeginTurn_8026DC4(void) {
    R2 = battle_endChipSelectionBeginTurn(G(S20364C0, R5), &R3, &R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_stateMaybeFinishText_8026E4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_chatbox_stateMaybeFinishText_8026E4C(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

u32 compute_puppeteer_switch_element(u32 query, u32 *second_out);
u32 hide_chatbox_visible(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_chatbox_stateMaybeFinishText_8026E4C(
    S20364C0 *obj, u32 *layer_or_query, u32 *scale_y) {
    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(obj), layer_or_query, scale_y);
}

/* Chatbox text-finished step. While the chatbox flag is set and the puppeteer
 * switch element is not "no switch", the chatbox is hidden. Unless it returns early
 * for "no switch", the finish sound plays and the state advances with its timer cleared.
 * The chip-select animation ticks on every path. */
enum { CHATBOX_FINISH_FLAG = 0x80, SFX_TEXT_FINISH = 0x9E, CHATBOX_STATE_DONE = 4, PUPPETEER_NO_SWITCH = 0xFF };

void chatbox_finishText(u32 *layer_or_query, GFXAnimState *anim, S20364C0 *object, u32 *scale_y) {
    u32 puppeteerQuery = *layer_or_query;
    if (call_chatbox_mask_eFlags2009F38_chatbox_stateMaybeFinishText_8026E4C(CHATBOX_FINISH_FLAG) != 0) {
        u32 puppeteerSecondValue;
        if (compute_puppeteer_switch_element(puppeteerQuery, &puppeteerSecondValue) == PUPPETEER_NO_SWITCH) {
            /* Not ready to finish yet: just run the animation tick. */
            call_battleObject_chipSelectAnimTick_8029C08_chatbox_stateMaybeFinishText_8026E4C(object, layer_or_query,
                                                                                              scale_y);
            return;
        }
        hide_chatbox_visible();
    }

    play_sound_effect(SFX_TEXT_FINISH, puppeteerQuery);
    anim->Index = CHATBOX_STATE_DONE;
    anim->Timer = 0;
    call_battleObject_chipSelectAnimTick_8029C08_chatbox_stateMaybeFinishText_8026E4C(object, layer_or_query, scale_y);
}

Next chatbox_stateMaybeFinishText_8026E4C(void) {
    chatbox_finishText(&R2, G(GFXAnimState, R5), G(S20364C0, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_battleObject_chipSelectTick(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_chipSelectTick(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectTick(S20364C0 *obj,
                                                                                            u32 *layer_or_sound_param,
                                                                                            u32 *scale_y) {
    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(obj), layer_or_sound_param, scale_y);
}

enum {
    CHIP_SELECT_CHATBOX_FLAG = 0x80,
    CHIP_SELECT_SOUND = 0x9E,
    CHIP_SELECT_NEXT_STATE = 0x54,

};

/* Per-frame chip select update: while the chatbox flag is clear, play a sound
 * and move to the next state. The animation is ticked either way.
 * sound_r2 is the caller's r2, which PlaySoundEffect also takes. */
void chip_select_tick(S20364C0 *self, u32 *layer_or_sound_param, u32 *scale_y) {
    if (call_chatbox_mask_eFlags2009F38_battleObject_chipSelectTick(CHIP_SELECT_CHATBOX_FLAG) == 0) {
        call_PlaySoundEffect_battleObject_chipSelectTick(CHIP_SELECT_SOUND, *layer_or_sound_param);
        self->CustMenuState = CHIP_SELECT_NEXT_STATE;
        self->StateHandledAndCustMenuStep = 0;
    }
    call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectTick(self, layer_or_sound_param, scale_y);
}

/* battleObject_chipSelectTick(r5 = self, r2); output registers and flags are
 * those left by the animation tick. */
Next battleObject_chipSelectTick(void) {
    chip_select_tick(G(S20364C0, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectByKind_8026E98 ── */
CopyByEightWordsResult run_battle_dialog(u32 script_base, S20364C0 *state_ptr, u16 *run_dialog_archive);
void tick_player_chip_cursor(u32 switch_arg, S20364C0 *cursor, u32 *roll_mask, u32 *threshold_size);
void advance_chip_state_if_chat_flag_clear(S20364C0 *chip);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
u32 get_battle_effects_GetBattleEffects(void);
enum { BATTLE_EFFECT_MENU_FLAG = 0x200000, MENU_FLAG_ON = 4 };

/* Selectors of off_8026EBC (a byte offset; the ROM words, in order: 0x08026ec9, 0x08026f1b, 0x08026fab). */
enum {
    RUN_RUN_BATTLE_DIALOG = 0,
    RUN_BATTLE_CUST_MENU_TICK_PLAYER_CHIP_CURSOR = 4,
    RUN_CHIP_ADVANCE_STATE_IF_CHAT_FLAG_CLEAR = 8,
};

/* Run the handler of the current step of the battle's run dialog. The selector is a byte offset into the handler table. */
void battle_updateObjectByKind(S20364C0 *screen, u32 switch_arg) {
    /* what the handlers leave in these is not read after the call */
    u32 roll_mask = switch_arg;
    u32 threshold_size = 0;
    u32 menuFlag = (get_battle_effects_GetBattleEffects() & BATTLE_EFFECT_MENU_FLAG) != 0 ? MENU_FLAG_ON : 0;
    switch (screen->StateHandled) {
    case RUN_RUN_BATTLE_DIALOG:
        run_battle_dialog(menuFlag, screen, TextScriptBattleRunDialog);
        break;
    case RUN_BATTLE_CUST_MENU_TICK_PLAYER_CHIP_CURSOR:
        tick_player_chip_cursor(switch_arg, screen, &roll_mask, &threshold_size);
        break;
    case RUN_CHIP_ADVANCE_STATE_IF_CHAT_FLAG_CLEAR:
        advance_chip_state_if_chat_flag_clear(screen);
        break;
    default: /* past the handler table */
        break;
    }
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen);
}

/* battle_updateObjectByKind_8026E98(r5 = the object) */
Next battle_updateObjectByKind_8026E98(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    battle_updateObjectByKind(G(S20364C0, R5), R2);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── runBattleDialog_8026EC8 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 get_battle_effects_GetBattleEffects(void);
u32 get_battle_mode(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BATTLE_EFFECT_RUN_DIALOG_ONLY = 0x20, /* battle effect: show the run dialog, never a tutorial */
    RUN_DIALOG_MENU_STATE = 4,            /* handled state / menu step for the run-only dialog */
    TUTORIAL_DIALOG_MENU_STATE = 8,       /* handled state / menu step for the other dialogs */
    BATTLE_MODE_FIXED_TUTORIAL = 5,       /* battle mode with one set tutorial script */
    FIXED_TUTORIAL_ARCHIVE = 3,           /* word after the three per-step tutorial archives */
    FIXED_TUTORIAL_SCRIPT = 0x23,
    NO_TUTORIAL_STEP = 0xFF,
    NO_TUTORIAL_SCRIPT_OFFSET = 3, /* run dialog script used when there is no tutorial step */
    SOUND_PARAM_NONE = 0
};

/* Runs the tutorial or battle-run dialog script that fits the current battle
 * and plays the unselect jingle. script_base is the first run-dialog script index.
 * Returns the result of reset_and_run_chatbox_script(). */
CopyByEightWordsResult run_battle_dialog(u32 script_base, S20364C0 *state_ptr, u16 *run_dialog_archive) {
    u32 effects = get_battle_effects_GetBattleEffects();
    u16 *archive;
    u32 script_idx;

    if (effects & BATTLE_EFFECT_RUN_DIALOG_ONLY) {
        state_ptr->StateHandledAndCustMenuStep = RUN_DIALOG_MENU_STATE;
        archive = run_dialog_archive;
        script_idx = script_base;
    } else {
        state_ptr->StateHandledAndCustMenuStep = TUTORIAL_DIALOG_MENU_STATE;
        if (get_battle_mode() == BATTLE_MODE_FIXED_TUTORIAL) {
            archive = TextScriptFirstBattleTutorials[FIXED_TUTORIAL_ARCHIVE];
            script_idx = FIXED_TUTORIAL_SCRIPT;
        } else {
            u32 step = state_ptr->FirstBattleTutorialStep;
            if (step == NO_TUTORIAL_STEP) {
                archive = run_dialog_archive;
                script_idx = script_base + NO_TUTORIAL_SCRIPT_OFFSET;
            } else {
                archive = TextScriptFirstBattleTutorials[step];
                script_idx = byte_8027034[step];
            }
        }
    }

    CopyByEightWordsResult words_result = reset_and_run_chatbox_script(archive, script_idx);
    play_sound_effect(SOUND_UNSELECT_7B, SOUND_PARAM_NONE);
    return words_result;
}

Next runBattleDialog_8026EC8(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    CopyByEightWordsResult words_result = run_battle_dialog(R4, G(S20364C0, R5), G(u16, A_TextScriptBattleRunDialog));
    R2 = words_result.size, R3 = words_result.carried_word;
    R4 = sr4, R5 = sr5, R6 = sr6, R7 = sr7;
    RETURN_TO_CALLER();
}

/* ── battle_custMenuTickPlayerChipCursor_8026F1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_battle_custMenuTickPlayerChipCursor_8026F1A(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

typedef struct {
    u32 r0, r1, r3, r4, r6, r7;
} call_battleObject_computePuppeteerSwitchElement_802A220_result_battle_custMenuTickPlayerChipCursor_8026F1A;
/* register form: generated wrapper: battleObject_computePuppeteerSwitchElement_802A220 has no typed C interface yet */
static inline call_battleObject_computePuppeteerSwitchElement_802A220_result_battle_custMenuTickPlayerChipCursor_8026F1A
call_battleObject_computePuppeteerSwitchElement_802A220_battle_custMenuTickPlayerChipCursor_8026F1A(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_computePuppeteerSwitchElement_802A220);
    return (call_battleObject_computePuppeteerSwitchElement_802A220_result_battle_custMenuTickPlayerChipCursor_8026F1A){
        R0, R1, R3, R4, R6, R7};
}

typedef struct {
    u32 r1, r2, r5;
} call_chatbox_8040818_result_battle_custMenuTickPlayerChipCursor_8026F1A;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_battle_custMenuTickPlayerChipCursor_8026F1A
call_chatbox_8040818_battle_custMenuTickPlayerChipCursor_8026F1A(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_battle_custMenuTickPlayerChipCursor_8026F1A){R1, R2, R5};
}

typedef struct {
    u32 r0, r1;
} call_chatbox_GetState_8045F4C_result;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result call_chatbox_GetState_8045F4C(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result){R0, R1};
}

/* register form: generated wrapper: GetBattleSettingsUnk01 has no typed C interface yet */
static inline u32 call_GetBattleSettingsUnk01(void) {
    GUEST_CALL(GetBattleSettingsUnk01);
    return R0;
}

u32 get_navi_stats_hword_GetBattleNaviStatsHword(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsHword calls its typed function get_navi_stats_hword_GetBattleNaviStatsHword directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsHword(u32 alliance, u32 offset) {
    return get_navi_stats_hword_GetBattleNaviStatsHword(alliance, offset);
}

typedef struct {
    u32 r0, r3, r7;
} call_GetRNGSecondary_result;
/* register form: generated wrapper: GetRNGSecondary has no typed C interface yet */
static inline call_GetRNGSecondary_result call_GetRNGSecondary(void) {
    GUEST_CALL(GetRNGSecondary);
    return (call_GetRNGSecondary_result){R0, R3, R7};
}

/* roll_mask receives the mask of the random roll and threshold_size the size of the computed threshold; each is left
 * alone when its step does not run. */
void tick_player_chip_cursor(u32 switch_arg, S20364C0 *cursor, u32 *roll_mask, u32 *threshold_size) {
    if (call_chatbox_mask_eFlags2009F38_battle_custMenuTickPlayerChipCursor_8026F1A(0x80) != 0) {
        if (call_battleObject_computePuppeteerSwitchElement_802A220_battle_custMenuTickPlayerChipCursor_8026F1A(
                switch_arg, (u32)(uintptr_t)cursor)
                .r0 == 0xFF) {
            return;
        }

        call_chatbox_8040818_battle_custMenuTickPlayerChipCursor_8026F1A();
    } else if (call_chatbox_GetState_8045F4C().r0 != 1) {
        byte_20366C0 = 0xFF;

        s32 setting = call_GetBattleSettingsUnk01();
        BattleState *battle = eToolkit.BattleStatePtr;
        u32 player = battle->PlayerSide;
        u32 stat = call_GetBattleNaviStatsHword(player, 0x3E);
        BiosDivision division = bios_divide(stat + 4, 5);
        u32 threshold = (u32)division.quotient;
        *threshold_size = division.magnitude;

        bool set_mode = (s32)threshold > setting;
        if (!set_mode) {
            /* Select the chance table using half-threshold increments. */
            u32 step = threshold >> 1;
            u32 table_offset = 8;
            if (setting >= (s32)(threshold + step)) {
                table_offset = 4;
                if (setting >= (s32)(threshold + step + step)) {
                    table_offset = 0;
                }
            }

            u8 *table = off_8027014[table_offset / sizeof(*off_8027014)];
            u32 index = dword_20349A8;
            dword_20349A8 = index + 1;

            u32 chance = table[index];
            u32 roll = call_GetRNGSecondary().r0;
            *roll_mask = 0xF;
            set_mode = (roll & 0xF) < chance;
        }

        if (set_mode) {
            cursor->Unk_04 = 2;
        }

        cursor->CustMenuStepTimer = 0x20;
        cursor->CustMenuState = 8;
        cursor->StateHandledAndCustMenuStep = 0;
        return;
    }

    /* Resume cursor handling after the chatbox. */
    cursor->CustMenuState = 4;
    cursor->StateHandledAndCustMenuStep = 0;
}

Next battle_custMenuTickPlayerChipCursor_8026F1A(void) {
    u32 saved_r4 = R4;
    tick_player_chip_cursor(R2, G(S20364C0, R5), &R2, &R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── chip_advanceStateIfChatFlagClear ── */
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    CHATBOX_FLAG_WAIT = 0x80, /* chatbox/cutscene flag that holds the chip back */
    CHIP_STEP_NEXT = 4        /* step the chip moves to once released */
};

/* Advance the chip and reset its counter when the chatbox releases it. */
void advance_chip_state_if_chat_flag_clear(S20364C0 *chip) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_WAIT) == 0) {
        chip->CustMenuState = CHIP_STEP_NEXT;
        chip->StateHandledAndCustMenuStep = 0;
    }
}

Next chip_advanceStateIfChatFlagClear(void) {
    advance_chip_state_if_chat_flag_clear(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runTutorialDialog_8026FC0 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* Battle-run ("run away") tutorial dialog, driven by the S20364C0 state object:
 * StateHandled says whether the script has been started, CustMenuState takes
 * the timer armed when the dialog is done, Unk_04 selects the script page. */
enum {
    BATTLE_EFFECT_ALT_RUN_TUTORIAL = 0x200000, /* battle-effects bit: use the alternate pages */
    ALT_PAGE_OFFSET = 4,                       /* distance from a page to its alternate */
    FIRST_PAGE_MODE = 2,                       /* mode that shows the first page */
    SCRIPT_PAGE_FIRST_MODE = 1,
    SCRIPT_PAGE_OTHER_MODES = 2,
    CHATBOX_FLAG_BUSY = 0x80, /* chatbox flag set while the dialog runs */
    DONE_TIMER_FRAMES = 0x14
};

u32 get_battle_effects_GetBattleEffects(void);
u32 clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC(void);
u32 chatbox_mask_eFlags(u32 flag_mask);

/* Drive the "battle is about to run away" tutorial dialog.
 *  - On first entry: mark the tutorial seen, clear the pending event flag and
 *    run the tutorial script page for the mode, moved to the alternate page
 *    when the battle effects ask for it.
 *  - On later entries: wait while the chatbox is busy, then arm the timer and
 *    zero the 16-bit state field.
 * size is set from the last chatbox_runScript_impl call; it stays as it is when there is none.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
u32 run_battle_run_tutorial(S20364C0 *self, u16 *dialog_archive, u32 *size, u32 *and_run_chatbox_script_value) {
    u32 page_offset = (get_battle_effects_GetBattleEffects() & BATTLE_EFFECT_ALT_RUN_TUTORIAL) ? ALT_PAGE_OFFSET : 0;

    if (self->StateHandled == 0) {
        self->StateHandled = 1;
        clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC();
        u32 script_idx = (self->Unk_04 == FIRST_PAGE_MODE) ? SCRIPT_PAGE_FIRST_MODE : SCRIPT_PAGE_OTHER_MODES;
        script_idx += page_offset;
        CopyByEightWordsResult words_result = reset_and_run_chatbox_script(dialog_archive, script_idx);
        *and_run_chatbox_script_value = words_result.carried_word;
        *size = words_result.size;
        return 0;
    }

    u32 busy = chatbox_mask_eFlags(CHATBOX_FLAG_BUSY);
    if (busy != 0) {
        return busy;
    }
    self->CustMenuState = DONE_TIMER_FRAMES;
    self->StateHandledAndCustMenuStep = 0;
    return 0;
}

Next battle_runTutorialDialog_8026FC0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_battle_run_tutorial(G(S20364C0, R5), G(u16, A_TextScriptBattleRunDialog), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectStateTick ── */
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_active_chip_gfx(Rec_queue_active_chip_gfx_chip_state *chip_state);
void advance_cycle_timer(S20364C0 *object);
void tick_fade_state(S20364C0 *object);
void chipSelectWaitFadeThenAdvance(S20364C0 *object);
void trigger_screen_fade_out(S20364C0 *object);
void shift_chip_select_up(S20364C0 *menu);
void start_first_battle_tutorial(S20364C0 *cust_menu, u32 *tutorial_step, u32 *fade_slot);

enum { CHIP_GFX_BYTES = 0x20 }; /* size of the last transfer of the chip graphics */

/* Chip-select states: the state byte is a byte offset into the handler table */
enum {
    STATE_QUEUE_CHIP_GFX = 0x00,
    STATE_WAIT_TIMER = 0x04,
    STATE_TIMER_FADE = 0x08,
    STATE_WAIT_FADE = 0x0C,
    STATE_FADE_OUT = 0x10,
    STATE_SHIFT_CHIPS_UP = 0x14,
    STATE_CHECK_TUTORIAL = 0x18
};

/* One tick of the chip-select state machine: run the current state's handler,
 * then advance the chip-select animation and stream the chip graphics.
 * The two words receive those of the uploaded graphics record; they stay when nothing is uploaded. */
static void tick_chip_select_state(S20364C0 *battle_object, u32 *record_word2, u32 *record_word3) {
    FrameTileUploadResult upload;

    switch (battle_object->StateHandled) {
    case STATE_QUEUE_CHIP_GFX: {
        GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
            queue_active_chip_gfx((Rec_queue_active_chip_gfx_chip_state *)battle_object);
        *record_word2 = CHIP_GFX_BYTES;
        *record_word3 = queued.count_address_or_queue_word;
        break;
    }
    case STATE_WAIT_TIMER:
        advance_cycle_timer(battle_object);
        break;
    case STATE_TIMER_FADE:
        tick_fade_state(battle_object);
        break;
    case STATE_WAIT_FADE:
        chipSelectWaitFadeThenAdvance(battle_object);
        break;
    case STATE_FADE_OUT:
        trigger_screen_fade_out(battle_object);
        break;
    case STATE_SHIFT_CHIPS_UP:
        shift_chip_select_up(battle_object);
        break;
    case STATE_CHECK_TUTORIAL:
        start_first_battle_tutorial(battle_object, record_word2, record_word3);
        break;
    default:
        /* past the handler table: not a valid state */
        break;
    }

    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(battle_object), record_word2,
                      record_word3);

    upload = upload_frame_tiles(battle_object, *record_word2, *record_word3);
    *record_word2 = upload.record_word2;
    *record_word3 = upload.record_word3;
}

/* battleObject_chipSelectStateTick: 08027044-08027058 THUMB */
Next battleObject_chipSelectStateTick(void) {
    tick_chip_select_state(G(S20364C0, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_queueActiveChipGfx ── */
ActiveChipLoc locate_active_chip(u32 slot);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    ACTIVE_CHIP_SLOT_battle_queueActiveChipGfx = 0xB, /* active-chip entry whose icon is shown */
    FLAGGED_ENTRY_ICON = 0xD,                         /* icon used when the entry's byte at +6 is set */
    CHIP_ICON_SIZE = 0x80,                            /* bytes of tiles per chip icon */
    CHIP_ICON_VRAM = 0x60172C0,
    ICON_TILE_OFFSET_STRIDE = 0x10,
    ICON_TILE_OFFSET_BASE = 0x18,
    UI_PALETTE_SIZE = 0x20,
    STEP_AFTER_QUEUE = 4
};

/* battle_queueActiveChipGfx: queue the chip-icon tiles and the shared UI palette for the
 * active chip, and record the icon's tile offset in the chip state.
 * Returns the result of the palette transfer. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_active_chip_gfx(
    Rec_queue_active_chip_gfx_chip_state *chip_state) {
    /* Clear the counter before queueing. */
    chip_state->unk_40 = 0;

    /* Find the active chip's info block. The lookup gives its address as a number
     * (ActiveChipLoc.entry is still u32). */
    ActiveChipEntry *chip_info = locate_active_chip(ACTIVE_CHIP_SLOT_battle_queueActiveChipGfx).entry;

    u32 icon_index;
    if (chip_info->unk_06 != 0) {
        icon_index = FLAGGED_ENTRY_ICON;
    } else {
        icon_index = chip_info->unk_05;
    }

    /* Upload this chip's icon tile block to VRAM. */
    u32 icon_tiles = A_chipIconTileBlocks_8725894 + icon_index * CHIP_ICON_SIZE;
    queue_eight_word_transfer(icon_tiles, CHIP_ICON_VRAM, CHIP_ICON_SIZE);

    /* Store the icon's tile offset. */
    chip_state->unk_44 = chip_state->unk_08 * ICON_TILE_OFFSET_STRIDE + ICON_TILE_OFFSET_BASE;

    /* Upload the shared UI palette through the decompression work buffer. */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer palette_transfer =
        queue_eight_word_transfer(A_sharedUiPalette_872CF94, A_gfxDecompressWorkBuffer, UI_PALETTE_SIZE);

    /* Advance the chip state to its next step. */
    chip_state->unk_02 = STEP_AFTER_QUEUE;

    return palette_transfer;
}

Next battle_queueActiveChipGfx(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer =
        queue_active_chip_gfx(G(Rec_queue_active_chip_gfx_chip_state, R5));
    R2 = UI_PALETTE_SIZE;
    R3 = transfer.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectWait16ThenState8_80270D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void push_object_record(S20364C0 *object);
enum {
    RECORD_WORD2_battleObject_chipSelectWait16ThenState8_80270D0 = 1,
    RECORD_WORD3_battleObject_chipSelectWait16ThenState8_80270D0 = 0
};

/* generated wrapper: battle_pushFifoRecordD796_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_sub_80270D0(S20364C0 *object) {
    push_object_record(object);
}

/* Per-object cycle timer: after the shared update, count the object's timer up
 * and, on reaching 16, restart it and set the object's state field to 8. */
#define CYCLE_LENGTH      0x10
#define CYCLE_STATE_VALUE 8

void advance_cycle_timer(S20364C0 *object) {
    call_sub_80298D8_sub_80270D0(object);

    s32 timer = object->StepTimer + 1;
    object->StepTimer = timer;

    if (timer < CYCLE_LENGTH) {
        return;
    }

    object->StepTimer = 0;
    object->StateHandledAndCustMenuStep = CYCLE_STATE_VALUE;
}

/* battleObject_chipSelectWait16ThenState8_80270D0(r5 = object) */
Next battleObject_chipSelectWait16ThenState8_80270D0(void) {
    advance_cycle_timer(G(S20364C0, R5));
    R3 = RECORD_WORD3_battleObject_chipSelectWait16ThenState8_80270D0; /* what the call leaves there */
    R2 = RECORD_WORD2_battleObject_chipSelectWait16ThenState8_80270D0; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── object_timerFadeStateTick ── */
void push_object_record(S20364C0 *object);
enum { RECORD_WORD2_object_timerFadeStateTick = 1, RECORD_WORD3_object_timerFadeStateTick = 0 };

/* generated wrapper: battle_pushFifoRecordD796_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_object_timerFadeStateTick(S20364C0 *object) {
    push_object_record(object);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FADE_OFFSET_STEP = 2,                           /* amount StepTimer2 drops each tick */
    FADE_FRAME_LIMIT = 8,                           /* ticks before the screen fade starts */
    STATE_FADE_DONE = 0x0C,                         /* object state once the fade has started */
    FADE_OUT_TYPE_object_timerFadeStateTick = 0x34, /* screen fade type used here */
    FADE_OUT_TIMER_STEP = 0x20,                     /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_object_timerFadeStateTick = 0,
    SOUND_FADE_CUE = 0x91 /* sound effect played with the fade */
};

/* Lower the fade offset and count the frame. When the frame counter reaches the
 * limit, restart it, start the screen fade and its sound cue, and move the object
 * to its fade-done state. The object's record is pushed on every tick. */
void tick_fade_state(S20364C0 *object) {
    u32 frame;

    object->StepTimer2 -= FADE_OFFSET_STEP;
    frame = object->StepTimer + 1;
    object->StepTimer = frame;

    if ((s32)frame >= FADE_FRAME_LIMIT) {
        ScreenFadeResult fade;

        object->StepTimer = 0;
        fade = set_screen_fade(FADE_OUT_TYPE_object_timerFadeStateTick, FADE_OUT_TIMER_STEP,
                               FIRST_FADE_SLOT_OFFSET_object_timerFadeStateTick);
        /* The sound request takes the fade parameters' address as its parameter. */
        play_sound_effect(SOUND_FADE_CUE, fade.fade_params);
        object->StateHandledAndCustMenuStep = STATE_FADE_DONE;
    }

    call_sub_80298D8_object_timerFadeStateTick(object);
}

/* object_timerFadeStateTick: THUMB 080270EA-08027118, bn6f asm03_0.s:1865 */
Next object_timerFadeStateTick(void) {
    tick_fade_state(G(S20364C0, R5));
    R3 = RECORD_WORD3_object_timerFadeStateTick; /* what the call leaves there */
    R2 = RECORD_WORD2_object_timerFadeStateTick; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectWaitFadeThenAdvance_8027118 ── */
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void push_object_record(S20364C0 *object);

enum {
    CHIP_SELECT_STEP_AFTER_FADE = 0x10, /* value of the state/menu step halfword once the fade is over */
    CHIP_SELECT_FADE_TYPE = 0x30,
    CHIP_SELECT_FADE_STEP = 0x20,
    FIRST_FADE_SLOT_OFFSET_battleObject_chipSelectWaitFadeThenAdvance_8027118 = 0
};

enum { RECORD_WORD2_battleObject_chipSelectWaitFadeThenAdvance_8027118 = 1 };

/* Chip-select wait: while a screen fade is running, leave the menu step alone. Once it has
 * finished, advance the step and start the next fade. In both cases push the object's record. */
void chipSelectWaitFadeThenAdvance(S20364C0 *object) {
    if (screen_fade_active_flag() == 0) {
        object->StateHandledAndCustMenuStep = CHIP_SELECT_STEP_AFTER_FADE;
        set_screen_fade(CHIP_SELECT_FADE_TYPE, CHIP_SELECT_FADE_STEP,
                        FIRST_FADE_SLOT_OFFSET_battleObject_chipSelectWaitFadeThenAdvance_8027118);
    }
    push_object_record(object);
}

/* battleObject_chipSelectWaitFadeThenAdvance_8027118: r5 = battle object */
Next battleObject_chipSelectWaitFadeThenAdvance_8027118(void) {
    R3 = 0; /* first fade slot offset, as the fade check leaves it ahead of the record push */
    chipSelectWaitFadeThenAdvance(G(S20364C0, R5));
    R2 = RECORD_WORD2_battleObject_chipSelectWaitFadeThenAdvance_8027118; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── triggerScreenFadeOut ── */
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

void push_object_record(S20364C0 *object);
enum { RECORD_WORD2_triggerScreenFadeOut = 1, RECORD_WORD3_triggerScreenFadeOut = 0 };

/* generated wrapper: battle_pushFifoRecordD796_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_triggerScreenFadeOut(S20364C0 *object) {
    push_object_record(object);
}

enum {
    FADE_OUT_TYPE = 4,    /* screen fade type used for this fade-out */
    FADE_OUT_STEP = 0x20, /* step value of the fade-out */
    FIRST_FADE_SLOT_OFFSET_triggerScreenFadeOut = 0,
    MENU_STEP_FADING_OUT = 0x14 /* stored in the object when the fade-out starts */
};

/* Start a fade-out if no fade is running, then queue the object's record. */
void trigger_screen_fade_out(S20364C0 *object) {
    if (screen_fade_active_flag() == 0) {
        set_screen_fade(FADE_OUT_TYPE, FADE_OUT_STEP, FIRST_FADE_SLOT_OFFSET_triggerScreenFadeOut);
        object->StateHandledAndCustMenuStep = MENU_STEP_FADING_OUT;
    }
    call_sub_80298D8_triggerScreenFadeOut(object);
}

/* triggerScreenFadeOut: 08027134-08027150 THUMB, bn6f asm03_0.s:1912
 * inputs: r5 lr   outputs: r2 r3 r4 r5 r6 r7 lr   clobbers: c nz r0 r1 v */
Next triggerScreenFadeOut(void) {
    trigger_screen_fade_out(G(S20364C0, R5));
    R3 = RECORD_WORD3_triggerScreenFadeOut; /* what the call leaves there */
    R2 = RECORD_WORD2_triggerScreenFadeOut; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── submenu_shiftChipSelectUp ── */
u32 screen_fade_active_flag(void);
ActiveChipLoc locate_active_chip(u32 slot);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
enum { RECORD_WORD2_submenu_shiftChipSelectUp = 1, RECORD_WORD3_submenu_shiftChipSelectUp = 0 };

/* generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 calls its typed function copy_obj_tiles_to_vram_slot directly (C values, no guest registers) */
static inline void call_sprite_CopyObjTilesToVramSlot_80281D4_submenu_shiftChipSelectUp(u32 source, u32 slot) {
    copy_obj_tiles_to_vram_slot(source, slot);
}

void queue_indexed_tile_block(u32 src_index, u32 dest_index);
/* generated wrapper: sprite_queueIndexedTileBlock calls its typed function queue_indexed_tile_block directly (C values, no guest registers) */
static inline void call_sprite_queueIndexedTileBlock(u32 src_index, u32 dest_index) {
    queue_indexed_tile_block(src_index, dest_index);
}

S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_submenu_shiftChipSelectUp(S20364C0 *selectedSlot) {
    customScreen_exitSequence(selectedSlot);
}

void push_object_record(S20364C0 *object);
/* generated wrapper: battle_pushFifoRecordD796_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_submenu_shiftChipSelectUp(S20364C0 *object) {
    push_object_record(object);
}

enum {
    INSERTED_CHIP_SLOT = 0x0B,    /* active-chip entry put at the front of the list */
    INSERTED_ENTRY_MARK = 2,      /* written to that entry's byte 7 */
    OVERRIDE_ICON_INDEX = 0x0D,   /* icon used when the entry's byte 6 is set */
    CHIP_TILE_INDEX_MASK = 0x1FF, /* low 9 bits of the chip's halfword */
    FIRST_FADE_SLOT_OFFSET_submenu_shiftChipSelectUp = 0,
    SHIFT_FADE_STEP = 0x20,
    SHIFT_SOUND_EFFECT = 0x92,
    MENU_STEP_AFTER_SHIFT = 0x18
};

/* Shifts the chip-select list up one slot, inserts a new entry at the front and starts the
 * screen fade, unless a fade is already running. */
void shift_chip_select_up(S20364C0 *menu) {
    if (screen_fade_active_flag() == 0) {
        /* Move each listed chip one slot up, starting from the end of the list,
         * and upload its sprite tiles into the matching VRAM slot. */
        u8 *chip_order = &menu->Unk_48;
        u32 remaining = menu->NumChipsSelected - 1;
        while (remaining != 0) {
            u32 chip = chip_order[remaining - 1];
            chip_order[remaining] = chip;

            Rec_shift_chip_select_up_chip_info *chip_info =
                (Rec_shift_chip_select_up_chip_info *)locate_active_chip(chip).entry;
            u32 tile_index = *chip_info->unk_08 & CHIP_TILE_INDEX_MASK;
            call_sprite_CopyObjTilesToVramSlot_80281D4_submenu_shiftChipSelectUp(tile_index, remaining);
            remaining -= 1;
        }

        /* Put the new entry in the freed front slot. */
        chip_order[0] = INSERTED_CHIP_SLOT;

        /* Mark its entry and queue its icon tiles. */
        Rec_shift_chip_select_up_chip_info *inserted_info =
            (Rec_shift_chip_select_up_chip_info *)locate_active_chip(INSERTED_CHIP_SLOT).entry;
        inserted_info->unk_07 = INSERTED_ENTRY_MARK;
        u32 icon;
        if (inserted_info->unk_06 != 0) {
            icon = OVERRIDE_ICON_INDEX;
        } else {
            icon = inserted_info->unk_05;
        }
        call_sprite_queueIndexedTileBlock(icon, 0);

        call_customScreen_ExitSequence_8028E32_submenu_shiftChipSelectUp(menu);

        /* Start the screen fade (it is handed the chip list's address), then play the
         * shift sound with the value the fade leaves. */
        ScreenFadeResult fade = set_screen_fade(0, SHIFT_FADE_STEP, FIRST_FADE_SLOT_OFFSET_submenu_shiftChipSelectUp);
        play_sound_effect(SHIFT_SOUND_EFFECT, fade.fade_params);

        menu->StateHandledAndCustMenuStep = MENU_STEP_AFTER_SHIFT;
    }
    call_sub_80298D8_submenu_shiftChipSelectUp(menu);
}

/* submenu_shiftChipSelectUp: 08027150-080271C2 THUMB */
Next submenu_shiftChipSelectUp(void) {
    shift_chip_select_up(G(S20364C0, R5));
    R3 = RECORD_WORD3_submenu_shiftChipSelectUp; /* what the call leaves there */
    R2 = RECORD_WORD2_submenu_shiftChipSelectUp; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── custMenu_waitFadeThenCheckTutorial_80271C2 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 screen_fade_active_flag(void);

enum {
    CUST_MENU_STATE_FADE_DONE = 4,        /* set once the screen fade has finished */
    CUST_MENU_STATE_TUTORIAL_TEXT = 0x34, /* set once the tutorial text has been started */
    FIRST_BATTLE_TUTORIAL_PLAY_STEP = 3,  /* tutorial step at which the text plays */
    FIRST_BATTLE_TUTORIAL_NEXT_STEP = 4,  /* stored once the text has been started */
    TUTORIAL_CHATBOX_SCRIPT = 0xA         /* script index in the tutorial's text archive */
};

/* Once the screen fade has finished, move the Custom menu on and start the first-battle tutorial
 * text if the tutorial is at the step that plays it.
 * fade_check_leftover receives the value the fade check leaves behind; step_leftover receives the
 * tutorial step when it is not the one that plays, and is otherwise left alone. */
void start_first_battle_tutorial(struct S20364C0 *cust_menu, u32 *step_leftover, u32 *fade_check_leftover) {
    u32 fade_active = screen_fade_active_flag();
    *fade_check_leftover = 0;
    if (fade_active != 0) {
        return;
    }

    cust_menu->CustMenuState = CUST_MENU_STATE_FADE_DONE;
    cust_menu->StateHandledAndCustMenuStep = 0;

    u32 tutorial_step = cust_menu->FirstBattleTutorialStep;
    if (tutorial_step != FIRST_BATTLE_TUTORIAL_PLAY_STEP) {
        *step_leftover = tutorial_step;
        return;
    }

    CopyByEightWordsResult words_result =
        reset_and_run_chatbox_script(TextScriptFirstBattleTutorials[tutorial_step], TUTORIAL_CHATBOX_SCRIPT);
    *fade_check_leftover = words_result.carried_word;
    *step_leftover = words_result.size;

    /* The tutorial text is running: advance the tutorial step and the menu state. */
    cust_menu->Unk_0d = FIRST_BATTLE_TUTORIAL_NEXT_STEP;
    cust_menu->CustMenuState = CUST_MENU_STATE_TUTORIAL_TEXT;
    cust_menu->StateHandledAndCustMenuStep = 0;
}

Next custMenu_waitFadeThenCheckTutorial_80271C2(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    start_first_battle_tutorial(G(struct S20364C0, R5), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── customScreen_runShuffleFrameStep_80271F8 ── */
/* the handlers of off_8027214 */
u32 begin_custom_screen_exit(S20364C0 *state);
void tick_shuffle_animation(u32 word2, S20364C0 *screen);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);

/* States of the shuffle step: byte offsets into the handler table off_8027214. */
enum {
    STATE_INITIAL_SHUFFLE = 0,
    STATE_SHUFFLE_ANIMATION = 4,
};

/* Per-frame custom screen update: run the current state's handler
 * (initial shuffle or the shuffle animation), then tick the chip select animation.
 * The graphics are streamed right after this. */
static void custom_screen_tick(S20364C0 *screen, u32 *word2, u32 *word3) {
    switch (screen->StateHandled) {
    case STATE_INITIAL_SHUFFLE:
        begin_custom_screen_exit(screen);
        break;
    case STATE_SHUFFLE_ANIMATION:
        tick_shuffle_animation(*word2, screen);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen), word2, word3);
}

/* customScreen_runShuffleFrameStep_80271F8(r5 = screen); the upload takes r2/r3 as the screen update leaves them */
Next customScreen_runShuffleFrameStep_80271F8(void) {
    S20364C0 *screen = G(S20364C0, R5);
    custom_screen_tick(screen, &R2, &R3);
    FrameTileUploadResult upload = upload_frame_tiles(screen, R2, R3);
    R2 = upload.record_word2;
    R3 = upload.record_word3;
    RETURN_TO_CALLER();
}

/* ── customScreen_startShuffle_802721C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void rebuild_and_shuffle_chip_list(S20364C0 *deck);
/* generated wrapper: customScreen_buildShuffledChipList_8029788 calls its typed function rebuild_and_shuffle_chip_list directly (C values, no guest registers) */
static inline void call_sub_8029788(S20364C0 *deck) {
    rebuild_and_shuffle_chip_list(deck);
}

ActiveChipLoc locate_active_chip(u32 slot);

S20364C0 *customScreen_exitSequence_with_last_offset(S20364C0 *selectedSlot, u32 *last_offset, u32 *last_word);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_sub_802721C(S20364C0 *selectedSlot, u32 *last_offset,
                                                                      u32 *last_word_value) {
    u32 last_word = 0;
    customScreen_exitSequence_with_last_offset(selectedSlot, last_offset, last_word_value);
}

enum {
    SHUFFLE_CHIP_SLOT = 8,     /* active-chip entry that gets marked here */
    SHUFFLE_CHIP_MARK = 2,     /* value written to byte 7 of that entry */
    CUSTOM_STEP_AFTER_EXIT = 4 /* custom menu step that follows this one */
};

/* Start of the chip shuffle: reset the step timer, rebuild the shuffled chip
 * list, mark active-chip entry 8, run the custom screen exit sequence and
 * advance the menu step. Returns the new step.
 * last_offset is set from the last customScreen_exitSequence call; it stays as it is when there is none.
 * last_word_value is set from the last customScreen_exitSequence_with_last_offset call; it stays as it is when there is none. */
u32 begin_custom_screen_exit_with_last_offset(S20364C0 *state, u32 *last_offset, u32 *last_word_value) {
    u32 next_step = CUSTOM_STEP_AFTER_EXIT;

    state->StepTimer = 0;
    call_sub_8029788(state);

    /* layout as this function uses it: only byte 7 of the entry is written */
    Rec_begin_custom_screen_exit_chip_location *chip_location =
        (Rec_begin_custom_screen_exit_chip_location *)locate_active_chip(SHUFFLE_CHIP_SLOT).entry;
    chip_location->unk_07 = SHUFFLE_CHIP_MARK;

    call_customScreen_ExitSequence_8028E32_sub_802721C(state, last_offset, last_word_value);

    state->StateHandledAndCustMenuStep = next_step;
    return next_step;
}

/* The same for callers that do not need last_offset. */
u32 begin_custom_screen_exit(S20364C0 *state) {
    u32 last_word_value = 0;
    u32 last_offset = 0;
    return begin_custom_screen_exit_with_last_offset(state, &last_offset, &last_word_value);
}

Next customScreen_startShuffle_802721C(void) {
    begin_custom_screen_exit_with_last_offset(G(S20364C0, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── customScreen_shuffleAnimationTick ── */
s32 refill_battle_folder(Rec_refill_battle_folder_hand *hand);
ActiveChipLoc locate_active_chip(u32 slot);
void run_active_chip(S20364C0 *screen);
void shuffle_battle_folder(u32 count, S20364C0 *hand);
S20364C0 *customScreen_exitSequence_with_last_offset(S20364C0 *selectedSlot, u32 *last_offset, u32 *last_word);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SHUFFLE_STEP_FRAMES = 4, /* one animation step every 4 frames */
    SHUFFLE_ANIM_STEPS = 8,  /* steps before the shuffle is committed */
    SHUFFLE_SOUND_EFFECT = 0x14 + 0xFF,
    SHUFFLE_CHIP_SLOT_customScreen_shuffleAnimationTick = 8, /* active chip entry that pays for the shuffle */
    CUST_MENU_STATE_AFTER_SHUFFLE = 4,
};

/* One frame of the chip shuffle animation. `effect_value_a` and `effect_value_b` are handed on
 * to the chip effect. Returns the Custom Screen state the exit sequence leaves selected,
 * or `screen` itself on a waiting frame.
 * last_offset is set from the last customScreen_exitSequence call; it stays as it is when there is none.
 * last_word_value is set by the last of these calls: refill_battle_folder, customScreen_exitSequence_with_last_offset; it stays as it is when there is none. */
static S20364C0 *run_shuffle_tick(u32 shuffle_count, S20364C0 *screen, u32 effect_value_a, u32 effect_value_b,
                                  u32 *last_offset, u32 *last_word_value) {
    u32 frames = screen->StepTimer + 1;
    screen->StepTimer = frames;

    if (frames % SHUFFLE_STEP_FRAMES != 0) {
        return screen;
    }

    u32 sound_param = shuffle_count;
    if (frames / SHUFFLE_STEP_FRAMES >= SHUFFLE_ANIM_STEPS) {
        /* animation finished: commit the shuffle */
        s32 refill_result = refill_battle_folder((Rec_refill_battle_folder_hand *)screen);
        *last_word_value = refill_result;
        screen->ShuffleUseCount++; /* count this shuffle */

        /* use up one count in the shuffle chip's entry, and flag it when none are left */
        Rec_tick_shuffle_animation_entry *entry =
            (Rec_tick_shuffle_animation_entry *)locate_active_chip(SHUFFLE_CHIP_SLOT_customScreen_shuffleAnimationTick)
                .entry;
        u32 used_up = --entry->unk_04 == 0;
        entry->unk_07 = used_up;

        run_active_chip(screen);
        sound_param = used_up;

        screen->CustMenuState = CUST_MENU_STATE_AFTER_SHUFFLE;
        screen->StateHandledAndCustMenuStep = 0; /* and reset its substates */
    } else {
        shuffle_battle_folder(shuffle_count, screen); /* next animation step */
    }

    u32 last_word = 0;
    S20364C0 *selected = customScreen_exitSequence_with_last_offset(screen, last_offset, last_word_value);
    play_sound_effect(SHUFFLE_SOUND_EFFECT, sound_param);
    return selected;
}

/* Advance the Custom Screen's chip shuffle animation by one frame.
 * `screen` is the Custom Screen state. This entry receives no values to hand on to the
 * chip effect, so it gives 0 for both. */
void tick_shuffle_animation(u32 shuffle_count, S20364C0 *screen) {
    u32 last_word_value = 0;
    u32 last_offset = 0;
    run_shuffle_tick(shuffle_count, screen, 0, 0, &last_offset, &last_word_value);
}

Next customScreen_shuffleAnimationTick(void) {
    R5 = (u32)(uintptr_t)run_shuffle_tick(R2, G(S20364C0, R5), R4, R6, &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchStateHandler_802728C ── */

/* State-handler table.  The original picks the target with an unscaled
 * "ldr r1,[r1,r0]": the state byte indexes the table in bytes, one word slot
 * per state value (0x00,0x04,0x08,0x0C,0x10). */
#define CHATBOX_HANDLER_TABLE 0x080272A4

/* The five table entries (function addresses with the Thumb bit set). */
#define CHATBOX_H_LOAD_OBJ_AND_SET_STATE4 (0x080272B8 + 1) /* state 0x00 */
#define CHATBOX_H_80272D0                 (0x080272D0 + 1) /* state 0x04 */
#define CHATBOX_H_SET_STATE4_IF_FLAG80    (0x08027320 + 1) /* state 0x08 */
#define CHATBOX_H_8027332                 (0x08027332 + 1) /* state 0x0C */
#define CHATBOX_H_8027394                 (0x08027394 + 1) /* state 0x10 */

/* register form: calls battle_loadObjTableEntryAndSetState4_80272B8 outside this file, which has no typed C interface yet */
static void chatbox_state_load_obj_table_entry(u32 self) {
    /* the state byte itself */
    R1 = CHATBOX_H_LOAD_OBJ_AND_SET_STATE4; /* handler's own address, as the table load leaves r1 */
    R5 = self;
    GUEST_CALL(battle_loadObjTableEntryAndSetState4_80272B8);
}

/* register form: calls battle_tutorialRunScriptStep outside this file, which has no typed C interface yet */
static void chatbox_state_80272D0(S20364C0 *self, Rec_tutorial_runScriptStep_scriptPtr *work) {
    R1 = CHATBOX_H_80272D0;
    R4 = (u32)(uintptr_t)work;
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(battle_tutorialRunScriptStep);
}

/* register form: calls chatbox_setState4IfFlag80Clear_8027320 outside this file, which has no typed C interface yet */
static void chatbox_state_set_state4_if_flag80_clear(u32 self) {
    R1 = CHATBOX_H_SET_STATE4_IF_FLAG80;
    R5 = self;
    GUEST_CALL(chatbox_setState4IfFlag80Clear_8027320);
}

/* register form: calls battle_runScriptBatchAndWait_8027332 outside this file, which has no typed C interface yet */
static void chatbox_state_8027332(u32 self, u32 work) {
    R1 = CHATBOX_H_8027332;
    R4 = work;
    R5 = self;
    GUEST_CALL(battle_runScriptBatchAndWait_8027332);
}

/* register form: calls sub_8027394 outside this file, which has no typed C interface yet */
static void chatbox_state_8027394(u32 self) {
    R1 = CHATBOX_H_8027394;
    R5 = self;
    GUEST_CALL(sub_8027394);
}

/* register form: calls battleObject_chipSelectAnimTick_8029C08 outside this file, which has no typed C interface yet */
static void chatbox_common_update(void) {
    /* No argument: run with the r5 the state handler left behind, exactly as
     * the original's "bl battleObject_chipSelectAnimTick_8029C08" does (it never reloads r5). */
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
}

/* Advance the battle chat window one frame: run the handler picked by the
 * state byte from the table at 0x080272A4, then always run the common
 * follow-up update.  Returns the caller's r4, which the original only saves
 * and restores around the whole sequence. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 chatbox_step_chatbox_dispatchStateHandler_802728C(S20364C0 *self, u32 saved_r4) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)self;
    u32 work = self->StepTimer;
    u32 state = self->StateHandled;

    /* Same fetch the original performs: an unscaled word load from the handler
     * table at the raw byte offset stored in the state field. */
    u32 handler = LD32(CHATBOX_HANDLER_TABLE + state);

    switch (handler) {
    case CHATBOX_H_LOAD_OBJ_AND_SET_STATE4: /* load obj table entry, move to state 4 */
        chatbox_state_load_obj_table_entry((uintptr_t)self);
        break;
    case CHATBOX_H_80272D0:
        chatbox_state_80272D0(self, G(Rec_tutorial_runScriptStep_scriptPtr, work));
        break;
    case CHATBOX_H_SET_STATE4_IF_FLAG80: /* state 4 unless flag 0x80 is set */
        chatbox_state_set_state4_if_flag80_clear((uintptr_t)self);
        break;
    case CHATBOX_H_8027332:
        chatbox_state_8027332((uintptr_t)self, work);
        break;
    case CHATBOX_H_8027394:
        chatbox_state_8027394((uintptr_t)self);
        break;
    default:
        /* Unreachable with live game data: any other state byte would send
         * the original's bx outside the table (a crash). */
        break;
    }

    chatbox_common_update();
    return saved_r4;
}

/* chatbox_dispatchStateHandler_802728C(r5 = chat window object).
 * r2/r3/r5/r6/r8-r12 end up as whatever the callees leave behind. */
Next chatbox_dispatchStateHandler_802728C(void) {
    R4 = chatbox_step_chatbox_dispatchStateHandler_802728C(G(S20364C0, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_loadObjTableEntryAndSetState4_80272B8 ── */
enum { BATTLE_STATE_TABLE_ENTRY_LOADED = 4 };

/* Load the table entry for the current tutorial step and advance the state. */
void battle_loadObjTableEntryAndSetState4(S20364C0 *obj) {
    u8 table_index = obj->FirstBattleTutorialStep;

    obj->StepTimer = off_8027BEC[table_index];
    obj->StateHandledAndCustMenuStep = BATTLE_STATE_TABLE_ENTRY_LOADED;
}

Next battle_loadObjTableEntryAndSetState4_80272B8(void) {
    battle_loadObjTableEntryAndSetState4(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tutorialRunScriptStep ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
NaviFieldResult set_mood_of_free_player(u32 alliance, u32 value, u32 version);

/* Commands of the first-battle tutorial script (first byte of each step). */
enum {
    TUTORIAL_OP_RUN_TEXT_SCRIPT = 0, /* show a tutorial chatbox script */
    TUTORIAL_OP_WAIT = 1,            /* wait for a fixed number of frames */
    TUTORIAL_OP_SET_NAVI_MOOD = 2,   /* write the player's navi mood */
};

/* Next state of the tutorial controller. */
enum {
    TUTORIAL_STATE_TEXT_SCRIPT = 0x8,
    TUTORIAL_STATE_WAIT = 0xC,
    TUTORIAL_STATE_UNKNOWN_OP = 0x10,
};

enum {
    TUTORIAL_WAIT_FRAMES = 80,
};

/* Run one two-byte step {command, argument} of the first-battle tutorial script
 * and set the controller's next state. heldValue and carriedWord are set by the
 * step's callee: the size and carried word of the text script's last copy, or the
 * navi mood write's own value; other steps keep them. */
void tutorial_runScriptStep(Rec_tutorial_runScriptStep_scriptPtr *step, S20364C0 *tutorial, u32 *heldValue,
                            u32 *carriedWord) {
    switch (step->unk_00) {
    case TUTORIAL_OP_RUN_TEXT_SCRIPT: {
        tutorial->StateHandledAndCustMenuStep = TUTORIAL_STATE_TEXT_SCRIPT;

        /* The argument is the script number in this tutorial's text archive. */
        CopyByEightWordsResult last_copy = reset_and_run_chatbox_script(
            TextScriptFirstBattleTutorials[tutorial->FirstBattleTutorialStep], step->unk_01);
        *heldValue = last_copy.size;
        *carriedWord = last_copy.carried_word;

        /* StepTimer holds the script position here: move past this step. */
        tutorial->StepTimer = (uintptr_t)(step + 1);
        break;
    }

    case TUTORIAL_OP_WAIT:
        tutorial->StateHandledAndCustMenuStep = TUTORIAL_STATE_WAIT;
        tutorial->StepTimer2 = TUTORIAL_WAIT_FRAMES;
        break;

    case TUTORIAL_OP_SET_NAVI_MOOD: {
        BattleState *battleState = eToolkit.BattleStatePtr;
        *heldValue = set_mood_of_free_player(battleState->PlayerSide, step->unk_01, *heldValue).version;

        /* StepTimer holds the script position here: move past this step. */
        tutorial->StepTimer = (uintptr_t)(step + 1);
        break;
    }

    default:
        tutorial->StateHandledAndCustMenuStep = TUTORIAL_STATE_UNKNOWN_OP;
        break;
    }
}

/* battle_tutorialRunScriptStep: r4 = script position, r5 = tutorial state,
 * r10 = toolkit. r2 and r3 change only as the callees leave them. */
Next battle_tutorialRunScriptStep(void) {
    u32 state = R5, saved6 = R6, saved7 = R7;
    tutorial_runScriptStep(G(Rec_tutorial_runScriptStep_scriptPtr, R4), G(S20364C0, R5), &R2, &R3);
    R5 = state;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── chatbox_setState4IfFlag80Clear_8027320 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_chatbox_setState4IfFlag80Clear_8027320(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

enum {
    CHATBOX_EVENT_FLAG_HOLD_STATE = 0x80, /* while set, the chatbox state is left alone */
    CHATBOX_STATE_AFTER_HOLD = 4          /* state entered once that flag is clear */
};

/* Move the chatbox on to its next state unless the hold flag is still set. */
void chatbox_set_state4_if_flag80_clear(Chatbox *chatbox) {
    u32 holdFlag =
        call_chatbox_mask_eFlags2009F38_chatbox_setState4IfFlag80Clear_8027320(CHATBOX_EVENT_FLAG_HOLD_STATE);

    if (holdFlag == 0) {
        /* The store is a halfword: it starts at the current line byte and also clears the byte after it. */
        *(u16 *)&chatbox->CurrLine = CHATBOX_STATE_AFTER_HOLD;
    }
}

/* chatbox_setState4IfFlag80Clear_8027320(r5 = chatbox) -> none */
Next chatbox_setState4IfFlag80Clear_8027320(void) {
    chatbox_set_state4_if_flag80_clear(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runScriptBatchAndWait_8027332 ── */
/* battle_runScriptBatchAndWait_8027332 -- a scripted-batch step: draw every entry of the current batch,
 * then count the step's wait timer down and end the step when it expires or the
 * player cuts it short with buttons. */

enum {
    ENTRY_TABLE_INDEX_MASK = 0x7F,   /* entry flags: index into the sprite attribute table */
    ENTRY_LAST_IN_BATCH = 0x80,      /* entry flags: this entry ends the batch             */
    BATCH_SPRITE_BASE_TILE = 0xB37A, /* base tile value of every sprite in a batch         */
    SKIPPABLE_WAIT_FRAMES = 0x44,    /* buttons can cut the wait once this little remains  */
    BUTTON_A_MASK = 1,
    BUTTON_B_MASK = 2,
    STEP_STATE_FINISHED = 4
};

/* ROM table (byte_8027388) of sprite attribute words, indexed by an entry's flags */
#define ENTRY_ATTR_TABLE byte_8027388

void draw_blinking_sprite_default(u32 x, u32 attrLow, u32 attrExtra, u32 baseTile);

/* Draws the batch, then ticks the wait timer. The step ends -- script position
 * saved, state 4 -- when the timer reaches zero, or early on the A button once no
 * more than 0x44 frames remain, or on the B button at any point in that window.
 * The joypad address is stored to joypadAddress only if the joypad is read. */
void run_batch_and_wait(const BatchScript *script, S20364C0 *owner, u32 *joypadAddress) {
    const BatchEntry *entry = script->Entries;

    bool last_entry;
    do {
        draw_blinking_sprite_default(entry->X, entry->AttrLow, ENTRY_ATTR_TABLE[entry->Flags & ENTRY_TABLE_INDEX_MASK],
                                     BATCH_SPRITE_BASE_TILE);
        last_entry = (entry->Flags & ENTRY_LAST_IN_BATCH) != 0; /* re-read after the call, as the original does */
        entry++;
    } while (!last_entry);

    u32 frames_left = owner->StepTimer2 - 1;
    owner->StepTimer2 = frames_left;

    bool step_done = frames_left == 0;
    if (!step_done && (s32)frames_left <= SKIPPABLE_WAIT_FRAMES) {
        Joypad *joypad = eToolkit.JoypadPtr;
        *joypadAddress = (uintptr_t)joypad;
        step_done = (joypad->Pressed & BUTTON_A_MASK) != 0 || (joypad->LowSensitivityHeld & BUTTON_B_MASK) != 0;
    }

    if (step_done) {
        owner->StepTimer = (uintptr_t)entry; /* resume the script after the batch */
        owner->StateHandledAndCustMenuStep = STEP_STATE_FINISHED;
    }
}

/* battle_runScriptBatchAndWait_8027332(r4 = entry-list position, r5 = owning object, r10 = toolkit).
 * r2 and r3 keep what the last sprite draw left there, except that r3 becomes the joypad
 * address when the joypad is read; r5/r6/r10 are untouched. */
Next battle_runScriptBatchAndWait_8027332(void) {
    run_batch_and_wait(G(BatchScript, R4), G(S20364C0, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── sub_8027394 ── */
/* Battle state index this routine switches to. */
enum { BATTLE_STATE_INDEX_RESET = 4 };

/* Puts the battle state into its reset state index and clears its phase/init-flag halfword.
 * Called by sub_8027394 with the state pointer. */
void reset_object_state_sub_8027394(BattleState *state) {
    state->PhaseIndex = BATTLE_STATE_INDEX_RESET;
    state->StatePhaseAndInitFlag = 0;
}

/* sub_8027394(r5 = battle state) */
Next sub_8027394(void) {
    reset_object_state_sub_8027394(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchModeHandler_80273A4 ── */
void battle_object_select_handler_by_mode(S20364C0 *object);
void tutorial_runScriptStep(Rec_tutorial_runScriptStep_scriptPtr *step, S20364C0 *tutorial, u32 *heldValue,
                            u32 *carriedWord);
void chatbox_set_state4_if_flag80_clear(Chatbox *chatbox);
void run_batch_and_wait(const BatchScript *script, S20364C0 *owner, u32 *joypadAddress);
void store_byte_eight(S20364C0 *state);

/* Selectors of off_80273B8 (a byte offset; the ROM words, in order: 0x080273cd, 0x080272d1, 0x08027321, 0x08027333, 0x080273e5). */
enum {
    RUN_BATTLE_OBJECT_SELECT_HANDLER_BY_MODE = 0,
    RUN_BATTLE_TUTORIAL_RUN_SCRIPT_STEP = 4,
    RUN_CHATBOX_SET_STATE4_IF_FLAG80_CLEAR = 8,
    RUN_BATTLE_RUN_SCRIPT_BATCH_AND_WAIT = 12,
    RUN_BATTLE_OBJECT_SET_STATE_BYTE_TO8 = 16,
};

/* Run the step of the tutorial or of the message that the custom screen waits for. */
void dispatch_battle_object_mode(S20364C0 *screen) {
    /* what the handlers leave in these is not read after the call */
    u32 heldValue = 0;
    u32 carriedWord = 0;
    switch (screen->StateHandled) {
    case RUN_BATTLE_OBJECT_SELECT_HANDLER_BY_MODE:
        battle_object_select_handler_by_mode(screen);
        break;
    case RUN_BATTLE_TUTORIAL_RUN_SCRIPT_STEP:
        tutorial_runScriptStep((Rec_tutorial_runScriptStep_scriptPtr *)(uintptr_t)screen->StepTimer, screen, &heldValue,
                               &carriedWord);
        break;
    case RUN_CHATBOX_SET_STATE4_IF_FLAG80_CLEAR:
        chatbox_set_state4_if_flag80_clear((Chatbox *)screen);
        break;
    case RUN_BATTLE_RUN_SCRIPT_BATCH_AND_WAIT:
        run_batch_and_wait((BatchScript *)(uintptr_t)screen->StepTimer, screen, &carriedWord);
        break;
    case RUN_BATTLE_OBJECT_SET_STATE_BYTE_TO8:
        store_byte_eight(screen);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchModeHandler_80273A4(r5 = the object) */
Next battleObject_dispatchModeHandler_80273A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    dispatch_battle_object_mode(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_object_SelectHandlerByMode_80273CC ── */
enum { HANDLER_SELECTED_STATE = 4 };

/* Select the next routine for the object's mode and advance its state. */
void battle_object_select_handler_by_mode(S20364C0 *object) {
    u8 mode = object->FirstBattleTutorialStep;

    object->StepTimer = off_8027C84[mode];
    object->StateHandledAndCustMenuStep = HANDLER_SELECTED_STATE;
}

/* battle_object_SelectHandlerByMode_80273CC: r5 = battle object, lr = return address */
Next battle_object_SelectHandlerByMode_80273CC(void) {
    battle_object_select_handler_by_mode(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateByteTo8_80273E4 ── */
enum { THIRD_STATE_HANDLER_OFFSET = 8 };

void store_byte_eight(S20364C0 *state) {
    state->JumpOffset00 = THIRD_STATE_HANDLER_OFFSET;
}

Next battleObject_setStateByteTo8_80273E4(void) {
    store_byte_eight(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_resetTextStateIfHidden_80273EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_chatbox_resetTextStateIfHidden_80273EC(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_chatbox_resetTextStateIfHidden_80273EC(
    S20364C0 *obj, u32 *layer_or_table_index, u32 *scale_y) {
    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(obj), layer_or_table_index, scale_y);
}

/* Flag passed to the chatbox mask test: set while the chatbox is hidden. */
#define CHATBOX_HIDDEN_FLAG 0x80

/* Resets the chatbox text state unless the chatbox is hidden, then ticks its
 * chip-select animation. The hidden check uses the mask-flag result, and the
 * animation tick runs on every path. */
void reset_text_state_if_hidden(S20364C0 *chatbox, u32 *layer_or_table_index, u32 *scale_y) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_resetTextStateIfHidden_80273EC(CHATBOX_HIDDEN_FLAG) == 0) {
        /* Copy the stored text-state byte into the active slot, then clear the counter. */
        chatbox->CustMenuState = chatbox->Unk_0d;
        chatbox->StateHandledAndCustMenuStep = 0;
    }
    call_battleObject_chipSelectAnimTick_8029C08_chatbox_resetTextStateIfHidden_80273EC(chatbox, layer_or_table_index,
                                                                                        scale_y);
}

/* chatbox_resetTextStateIfHidden_80273EC: r5 = chatbox. No results of its own;
 * r2-r6 are left by the animation tick. */
Next chatbox_resetTextStateIfHidden_80273EC(void) {
    reset_text_state_if_hidden(G(S20364C0, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── customScreen_chipSelectTick_8027406 ── */
u16 *reset_work_state(S20364C0 *work);
void consume_selected_chips_step(S20364C0 *screen, u32 *effectValue, u32 *countValue, u32 chipEffectParam);
void confirm_chip_selection(S20364C0 *screen, u32 *last_offset, u32 *last_word_value);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);

/* Selectors of off_8027428 (a byte offset; the ROM words, in order: 0x08027435, 0x08027459, 0x0802750d). */
enum {
    RUN_CUSTOM_SCREEN_RESET_CHIP_SELECT_STATE = 0,
    RUN_CUSTOM_SCREEN_CONSUME_SELECTED_CHIPS_STEP = 4,
    RUN_CUSTOM_SCREEN_CONFIRM_CHIP_SELECTION = 8,
};

/* Run the handler of the current chip selection step. The selector is a byte offset into the handler table. */
void update_chip_select(S20364C0 *screen, u32 chipEffectParam) {
    /* what the handlers leave in these is not read after the call */
    u32 effectValue = 0;
    u32 countValue = 0;
    switch (screen->StateHandled) {
    case RUN_CUSTOM_SCREEN_RESET_CHIP_SELECT_STATE:
        reset_work_state(screen);
        break;
    case RUN_CUSTOM_SCREEN_CONSUME_SELECTED_CHIPS_STEP:
        consume_selected_chips_step(screen, &effectValue, &countValue, chipEffectParam);
        break;
    case RUN_CUSTOM_SCREEN_CONFIRM_CHIP_SELECTION:
        confirm_chip_selection(screen, &effectValue, &countValue);
        break;
    default: /* past the handler table */
        break;
    }
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen);
    upload_frame_tiles(screen, 0, 0);
}

/* customScreen_chipSelectTick_8027406(r5 = the object) */
Next customScreen_chipSelectTick_8027406(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    update_chip_select(G(S20364C0, R5), R6);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── customScreen_resetChipSelectState_8027434 ── */
enum {
    LIST_OFFSET = 0x60,
    LIST_ENTRIES = 8,
    LIST_EMPTY = 0xFFFF,
    /* Starting step timer of the chip-select screen; not the AI attack timer's charge/fire step. */
    INITIAL_STEP_TIMER = 0x18,
    /* Halfword value of the state byte and menu step after a reset. */
    STATE_AFTER_RESET = 4
};

/* Selection list inside the custom screen work state, layout as this function uses it. */
typedef struct {
    u8 pad_00[LIST_OFFSET];
    u16 Entries[LIST_ENTRIES];
} ChipSelectList;

/* Reset the chip-select work state: initialise its step timers and discard count,
 * empty its selection list and set the state for the next menu step.
 * Returns the selection list. */
u16 *reset_work_state(S20364C0 *work) {
    ChipSelectList *selection = (ChipSelectList *)work;

    work->StepTimer = INITIAL_STEP_TIMER;
    work->StepTimer2 = 0;
    work->DiscardCount = 0;

    for (u32 i = 0; i < LIST_ENTRIES; i++) {
        selection->Entries[i] = LIST_EMPTY;
    }

    work->StateHandledAndCustMenuStep = STATE_AFTER_RESET;
    return selection->Entries;
}

/* customScreen_resetChipSelectState_8027434(r5 = work state) -> r2 = address of its list */
Next customScreen_resetChipSelectState_8027434(void) {
    R2 = (u32)(uintptr_t)reset_work_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_consumeSelectedChipsStep ── */
ActiveChipLoc locate_active_chip(u32 slot);
call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
ChipSlotRedraw redraw_chip_slot(u32 slot, u32 graphic, u32 skip_upload);
void run_active_chip(S20364C0 *screen);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void compact_folder_chip_list(void);
void refill_folder_from_discard_pile(S20364C0 *owner);
FolderScan clear_active_chip_state2(S20364C0 *owner);

enum {
    CHIP_CONSUME_PERIOD = 25, /* frames between two consumed chips */
    CHIP_GLOW_FRAMES = 20,    /* how long the glow entry stays highlighted afterwards */
    GLOW_CHIP_SLOT = 8,       /* active-chip entry that shows the glow */
    CHIP_HIGHLIGHT_ON = 3,
    EMPTY_CHIP_SLOT = 0xFFFF,
    EMPTY_CHIP_TILES_SOURCE = 0x1FF, /* tiles loaded into the freed selection slot */
    CHIP_CONSUMED_SOUND = 0x196,
    CUSTMENU_STEP_CHIPS_CONSUMED = 8
};

/* The custom screen's chip lists, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x48];
    u8 SelectedSlots[0x18]; /* active-chip entry of each selected chip, in selection order */
    u16 DiscardedChips[];   /* chips used up so far */
} CustomScreenChipLists;

/* One active-chip entry, layout as this function uses it. */
typedef struct {
    u8 State; /* nonzero: nothing to consume */
    u8 pad_01[3];
    u8 Flags; /* bit 0: the regular chip */
    u8 pad_05[2];
    u8 Highlight;
    u16 *FolderSlot; /* the chip's place in the battle folder */
} CustomChipEntry;

/* Nothing left to consume: tidy the folder, refill it and advance the screen.
 * Hands back where the last folder scan stopped. */
static void finish_chip_consumption(S20364C0 *screen, u32 *effectValue, u32 *countValue) {
    compact_folder_chip_list();
    refill_folder_from_discard_pile(screen);
    FolderScan folder = clear_active_chip_state2(screen);
    *effectValue = folder.entryAddr;
    *countValue = folder.slotsLeft;
    screen->StateHandledAndCustMenuStep = CUSTMENU_STEP_CHIPS_CONSUMED;
}

/* Take the last selected chip out of its folder slot, record it, redraw the screen
 * and run the chip-picker effect. */
static void consume_chip(S20364C0 *screen, CustomChipEntry *chipEntry, u32 *effectValue, u32 *countValue,
                         u32 chipEffectParam) {
    CustomScreenChipLists *lists = (CustomScreenChipLists *)screen;

    if (chipEntry->Flags & 1) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        battleState->RegularChipPending = 0;
    }

    /* empty the chip's folder slot and append the chip to the consumed list */
    u16 *folderSlot = chipEntry->FolderSlot;
    u16 chip = *folderSlot;
    *folderSlot = EMPTY_CHIP_SLOT;

    u32 consumedCount = screen->DiscardCount;
    lists->DiscardedChips[consumedCount] = chip;
    screen->DiscardCount = consumedCount + 1;

    screen->NumChipsSelected--;

    copy_obj_tiles_to_vram_slot(EMPTY_CHIP_TILES_SOURCE, screen->NumChipsSelected);

    ChipSlotRedraw redraw = redraw_chip_slot(screen->NumChipsSelected, 0, 0);
    *effectValue = redraw.offset_or_flag;
    *countValue = redraw.data_addr;
    run_active_chip(screen);

    /* the sound request takes the value the chip effect left behind */
    play_sound_effect(CHIP_CONSUMED_SOUND, *effectValue);

    screen->StepTimer2 = CHIP_GLOW_FRAMES;
}

void consume_selected_chips_step(S20364C0 *screen, u32 *effectValue, u32 *countValue, u32 chipEffectParam) {
    u32 frame = screen->StepTimer + 1;
    screen->StepTimer = frame;

    BiosDivision periods = bios_divide(frame, CHIP_CONSUME_PERIOD);
    *countValue = periods.magnitude;

    if (periods.remainder == 0) {
        u32 selectedCount = screen->NumChipsSelected;
        if (selectedCount == 0) {
            finish_chip_consumption(screen, effectValue, countValue);
            return;
        }

        CustomScreenChipLists *lists = (CustomScreenChipLists *)screen;
        u32 slot = lists->SelectedSlots[selectedCount - 1];
        CustomChipEntry *chipEntry = (CustomChipEntry *)locate_active_chip(slot).entry;
        if (chipEntry->State != 0) {
            finish_chip_consumption(screen, effectValue, countValue);
            return;
        }

        consume_chip(screen, chipEntry, effectValue, countValue, chipEffectParam);
    }

    /* highlight the glow entry while the glow timer is running */
    u32 glowTimer = screen->StepTimer2;
    if (glowTimer != 0) {
        screen->StepTimer2 = glowTimer - 1;
        CustomChipEntry *glowEntry = (CustomChipEntry *)locate_active_chip(GLOW_CHIP_SLOT).entry;
        glowEntry->Highlight = CHIP_HIGHLIGHT_ON;
    } else {
        CustomChipEntry *glowEntry = (CustomChipEntry *)locate_active_chip(GLOW_CHIP_SLOT).entry;
        glowEntry->Highlight = 0;
    }
}

Next customScreen_consumeSelectedChipsStep(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    consume_selected_chips_step(G(S20364C0, R5), &R2, &R3, savedR6);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── customScreen_confirmChipSelection ── */
S20364C0 *customScreen_exitSequence_with_last_offset(S20364C0 *selectedSlot, u32 *last_offset, u32 *last_word);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_customScreen_confirmChipSelection(S20364C0 *selectedSlot,
                                                                                            u32 *last_offset,
                                                                                            u32 *last_word_value) {
    u32 last_word = 0;
    customScreen_exitSequence_with_last_offset(selectedSlot, last_offset, last_word_value);
}

ActiveChipLoc locate_active_chip(u32 slot);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CONFIRM_COUNTDOWN_SLOT = 8, /* active-chip entry ticked by each confirm */
    ACTIVE_CHIPS_EXPIRED = 2,   /* mark for an entry whose countdown has just run out */
    CUSTOM_SCREEN_STATE_EXIT = 4,
    SOUND_CONFIRM_SELECTION = 0x182
};

/* The player confirms the chosen chips: tick the active-chips countdown,
 * play the confirm sound and start closing the custom screen.
 * last_offset is set from the last customScreen_exitSequence call; it stays as it is when there is none.
 * last_word_value is set from the last customScreen_exitSequence_with_last_offset call; it stays as it is when there is none. */
void confirm_chip_selection(S20364C0 *screen, u32 *last_offset, u32 *last_word_value) {
    screen->ConfirmCount++;

    /* the lookup provides the entry's address as a number */
    ActiveChipEntry *activeChips = locate_active_chip(CONFIRM_COUNTDOWN_SLOT).entry;

    /* the entry is marked on the confirm that brings its countdown to zero */
    u32 expiredMark = 0;
    if (--activeChips->unk_04 == 0) {
        expiredMark = ACTIVE_CHIPS_EXPIRED;
    }
    activeChips->unk_07 = expiredMark;

    screen->CustMenuState = CUSTOM_SCREEN_STATE_EXIT;
    screen->StateHandledAndCustMenuStep = 0;

    /* the expiry mark is also the sound effect's parameter */
    play_sound_effect(SOUND_CONFIRM_SELECTION, expiredMark);
    call_customScreen_ExitSequence_8028E32_customScreen_confirmChipSelection(screen, last_offset, last_word_value);
}

/* customScreen_confirmChipSelection(r5 = custom screen state) */
Next customScreen_confirmChipSelection(void) {
    confirm_chip_selection(G(S20364C0, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── custMenu_setByte1To4_802753E ── */
enum {
    CUST_MENU_NEXT_STATE = 4 /* custom menu state this function switches to */
};

/* Moves the custom menu to its next state (byte at +1) and restarts that
 * state's step counter (halfword at +2). */
void reset_object_display_fields(S20364C0 *object) {
    object->CustMenuState = CUST_MENU_NEXT_STATE;
    object->StateHandledAndCustMenuStep = 0;
}

Next custMenu_setByte1To4_802753E(void) {
    reset_object_display_fields(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectUpdate ── */
void clear_obj_word_and_set_halfword(S20364C0 *obj);
void advance_fade_step(S20364C0 *fade_obj, ScreenFadeResult *fade);
u32 start_fade_for_object(S20364C0 *menu, u32 unchanged_value, u32 *beast_out_counter);
void wait_fade_then_advance(S20364C0 *stateObj);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);

/* Selectors of off_8027564 (a byte offset; the ROM words, in order: 0x08027575, 0x08027581, 0x0802759f, 0x080275d9). */
enum {
    RUN_BATTLE_CHIP_SELECT_CLEAR_WORD40_SET_HALF2_TO4 = 0,
    RUN_START_FADE_STEP = 4,
    RUN_BATTLE_CHIP_SELECT_MARK_SLOT_AND_START_FADE = 8,
    RUN_STATE_WAIT_FADE_END_THEN_ADVANCE = 12,
};

/* Run the handler of the current chip selection step. The selector is a byte offset into the handler table. */
void chipSelect_update(S20364C0 *screen, u32 unchanged_value) {
    /* what the handlers leave in these is not read after the call */
    u32 beast_out_counter = 0;
    ScreenFadeResult fade = {0};
    switch (screen->StateHandled) {
    case RUN_BATTLE_CHIP_SELECT_CLEAR_WORD40_SET_HALF2_TO4:
        clear_obj_word_and_set_halfword(screen);
        break;
    case RUN_START_FADE_STEP:
        advance_fade_step(screen, &fade);
        break;
    case RUN_BATTLE_CHIP_SELECT_MARK_SLOT_AND_START_FADE:
        start_fade_for_object(screen, unchanged_value, &beast_out_counter);
        break;
    case RUN_STATE_WAIT_FADE_END_THEN_ADVANCE:
        wait_fade_then_advance(screen);
        break;
    default: /* past the handler table */
        break;
    }
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen);
    upload_frame_tiles(screen, 0, 0);
}

/* battleObject_chipSelectUpdate(r5 = the object) */
Next battleObject_chipSelectUpdate(void) {
    u32 saved_r5 = R5;
    chipSelect_update(G(S20364C0, R5), R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectClearWord40SetHalf2To4_8027574 ── */
enum {
    /* Stored as a halfword: the handled state in the low byte, menu step 0 in the high byte. */
    CHIP_SELECT_NEXT_STATE_sub_8027574 = 4
};

/* Restarts the step timer and moves the chip select screen on to its next state,
 * starting at that state's first menu step. */
void clear_obj_word_and_set_halfword(S20364C0 *obj) {
    obj->StepTimer = 0;
    obj->StateHandledAndCustMenuStep = CHIP_SELECT_NEXT_STATE_sub_8027574;
}

/* battle_chipSelectClearWord40SetHalf2To4_8027574(r5 = object pointer) */
Next battle_chipSelectClearWord40SetHalf2To4_8027574(void) {
    clear_obj_word_and_set_halfword(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── startFadeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_startFadeStep(u32 fade_index, u32 timer, ScreenFadeResult *fade) {
    *fade = set_screen_fade(fade_index, timer, 0);
}

#define FADE_STEP_FRAMES     0x10 /* frames per fade step */
#define FADE_STATE_STEP_DONE 0x08 /* state value written when a step completes */
#define FADE_TYPE_SCREEN     0x04 /* SetScreenFade type argument */
#define FADE_PARAM_SCREEN    0x20 /* SetScreenFade parameter argument */

/* Count one frame of a screen fade. When a step's frames have elapsed, restart
 * the counter, start the screen fade, and move the fade object to its done state. */
void advance_fade_step(S20364C0 *fade_obj, ScreenFadeResult *fade) {
    u32 counter = fade_obj->StepTimer + 1;
    fade_obj->StepTimer = counter;

    if ((s32)counter < FADE_STEP_FRAMES) {
        return;
    }

    fade_obj->StepTimer = 0;
    call_SetScreenFade_startFadeStep(FADE_TYPE_SCREEN, FADE_PARAM_SCREEN, fade);
    fade_obj->StateHandledAndCustMenuStep = FADE_STATE_STEP_DONE;
}

/* startFadeStep(r5 = fade object) */
Next startFadeStep(void) {
    ScreenFadeResult fade = FADE_NOT_CALLED;
    advance_fade_step(G(S20364C0, R5), &fade);
    R2 = (R2 & ~fade.done_mask) | fade.fade_params;
    R3 = (R3 & ~fade.done_mask) | fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectMarkSlotAndStartFade_802759E ── */
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 store_emotion_value_with_beast_out_counter(u32 index, u32 *beast_out_counter);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    MARK_FADE_TYPE = 0,    /* fade type used after marking a slot */
    MARK_FADE_STEP = 0x20, /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_battle_chipSelectMarkSlotAndStartFade_802759E =
        0,                        /* offset of the fade slot that was just checked */
    SHIFT_LIMIT = 32,             /* a shift by this much or more gives 0 */
    SLOT_MARKED_SOUND = 0x92,     /* sound effect played once the fade has started */
    MENU_STATE_FADE_STARTED = 0xC /* menu state set once the fade has started */
};

/* Unless a screen fade is already running: start one, mark the menu's current slot in
 * the flag halfword at word_20349AE, store the emotion-adjusted value for that slot,
 * play a sound and advance the menu state.
 * Returns the stored value if the fade was started, else unchanged_value.
 * beast_out_counter is set by the last of these calls: screen_fade_active_flag, set_screen_fade, store_emotion_value. */
u32 start_fade_for_object(S20364C0 *menu, u32 unchanged_value, u32 *beast_out_counter) {
    *beast_out_counter = 0;
    if (screen_fade_active_flag() != 0) {
        return unchanged_value;
    }

    *beast_out_counter = set_screen_fade(MARK_FADE_TYPE, MARK_FADE_STEP,
                                         FIRST_FADE_SLOT_OFFSET_battle_chipSelectMarkSlotAndStartFade_802759E)
                             .slot_offset;

    /* Keep a copy of the selected slot number. */
    menu->CursorAnimPhase = menu->PuppeteerSwitchElement;

    /* Only the low byte of the slot number is used as the shift count. */
    u32 shift = menu->CursorAnimPhase & 0xFF;
    u32 slot_bit = (shift < SHIFT_LIMIT) ? (1u << shift) : 0;
    word_20349AE[0] |= slot_bit;

    u32 emotion_value = store_emotion_value_with_beast_out_counter(menu->CursorAnimPhase, beast_out_counter);
    play_sound_effect(SLOT_MARKED_SOUND, emotion_value);

    menu->StateHandledAndCustMenuStep = MENU_STATE_FADE_STARTED;
    return emotion_value;
}

/* battle_chipSelectMarkSlotAndStartFade_802759E(r5 = object) */
Next battle_chipSelectMarkSlotAndStartFade_802759E(void) {
    u32 menu_address = R5;
    R3 = 0; /* left by the fade check; a started fade's callees overwrite it */
    R2 = start_fade_for_object(G(S20364C0, R5), R2, &R3);
    R5 = menu_address;
    RETURN_TO_CALLER();
}

/* ── state_waitFadeEndThenAdvance ── */
u32 screen_fade_active_flag(void);

enum {
    STATE_AFTER_FADE_state_waitFadeEndThenAdvance = 4 /* state the object moves to once the screen fade has ended */
};

/* Wait while the screen fade is running. Once it has ended, move the
 * state object to the next state and reset its sub-step counter. */
void wait_fade_then_advance(S20364C0 *stateObj) {
    if (screen_fade_active_flag() != 0) {
        return;
    }
    stateObj->CustMenuState = STATE_AFTER_FADE_state_waitFadeEndThenAdvance;
    stateObj->StateHandledAndCustMenuStep = 0; /* sub-step counter */
}

/* state_waitFadeEndThenAdvance(r5 = state object) */
Next state_waitFadeEndThenAdvance(void) {
    wait_fade_then_advance(G(S20364C0, R5));
    R3 = 0; /* left by the screen fade check */
    RETURN_TO_CALLER();
}

/* ── battleObjectStep ── */
void enter_state_4(BattleState *state);
WaitFadeResult wait_then_fade_screen(Rec_wait_then_fade_screen_obj *obj);
u32 wait_frames_then_set_state_c(S20364C0 *object, u32 fade_slot);
void rotate_selected_chips_and_exit(S20364C0 *customScreen);
void run_first_tutorial_chatbox_step(S20364C0 *state, u32 *tutorialOut, u32 *fadeCheckOut);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);

/* States of the object, as byte offsets into the handler table. */
enum {
    STEP_ENTER_STATE_4 = 0x0,
    STEP_WAIT_THEN_FADE_SCREEN = 0x4,
    STEP_WAIT_THEN_SET_STATE_C = 0x8,
    STEP_ROTATE_CHIPS_AND_EXIT = 0xC,
    STEP_FIRST_TUTORIAL_CHATBOX = 0x10
};

/* Per-frame battle object update: run the handler for the current state,
 * then advance the chip select animation.
 * tutorial_value and fade_value are the two words that some handlers leave behind for the caller;
 * they are stored before the animation runs, which may replace them. */
void battle_object_step_battleObjectStep(S20364C0 *self, u32 *tutorial_value, u32 *fade_value) {
    switch (self->StateHandled) {
    case STEP_ENTER_STATE_4:
        enter_state_4((BattleState *)self);
        break;
    case STEP_WAIT_THEN_FADE_SCREEN:
        wait_then_fade_screen((Rec_wait_then_fade_screen_obj *)self);
        break;
    case STEP_WAIT_THEN_SET_STATE_C:
        *fade_value = wait_frames_then_set_state_c(self, *fade_value);
        break;
    case STEP_ROTATE_CHIPS_AND_EXIT:
        rotate_selected_chips_and_exit(self);
        break;
    case STEP_FIRST_TUTORIAL_CHATBOX:
        run_first_tutorial_chatbox_step(self, tutorial_value, fade_value);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    store_button_draw(chip_select_tick_battleObject_chipSelectAnimTick_8029C08(self), tutorial_value, fade_value);
}

/* battleObjectStep(r5 = battle object) */
Next battleObjectStep(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    battle_object_step_battleObjectStep(G(S20364C0, R5), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battleObject_enterState4_8027618 ── */
/* Put the battle state into phase 4 and clear the chip use frame counter. */
void enter_state_4(BattleState *state) {
    const u16 new_phase = 4; /* state ID: no existing name */

    state->ChipUseFrameCounter = 0;
    state->StatePhaseAndInitFlag = new_phase;
}

Next battleObject_enterState4_8027618(void) {
    enter_state_4(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── t4_waitThenFadeScreen ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 camera_set_shake(u32 shake_index, u32 shake_frames);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FADE_WAIT_FRAMES = 0x10,
    FADE_MODE = 0x64,
    FADE_SPEED_t4_waitThenFadeScreen = 8,
    FIRST_FADE_SLOT_OFFSET_t4_waitThenFadeScreen = 0,
    SHAKE_INTENSITY = 1,
    SHAKE_FRAMES = 0x28,
    SOUND_FADE_FIRST = 0x94 + 0xFF,
    SOUND_FADE_SECOND = 0xBC,
    NEXT_STATE = 8
};

#define LARGEST_NEGATIVE_WORD 0x80000000u
#define LARGEST_POSITIVE_WORD 0x7FFFFFFFu
#define ALL_BITS_SET          0xFFFFFFFFu

/* What the step leaves behind for its caller. */
typedef struct {
    WaitFadeResult compare;
    u32 shake_value;
    u32 slot_offset;
} WaitFadeStep;

/* Operands of a compare (a - b) that produces the given carry and overflow. */
static void compare_operands_for_cv(bool carry, bool overflow, u32 *a, u32 *b) {
    if (overflow) {
        *a = carry ? LARGEST_NEGATIVE_WORD : LARGEST_POSITIVE_WORD;
        *b = carry ? 1 : ALL_BITS_SET;
    } else {
        *a = carry ? 1 : 0;
        *b = carry ? 0 : 1;
    }
}

/* Wait 16 frames, then start the screen fade with a camera shake and two
 * sound effects, and move the object on to its next state. */
static WaitFadeStep step_wait_then_fade(Rec_wait_then_fade_screen_obj *obj, u32 shake_value, u32 slot_offset) {
    WaitFadeStep step;
    u32 timer = obj->unk_40 + 1;

    obj->unk_40 = timer;
    if ((s32)timer < FADE_WAIT_FRAMES) {
        step.compare.cmp_a = timer;
        step.compare.cmp_b = FADE_WAIT_FRAMES;
        step.shake_value = shake_value;
        step.slot_offset = slot_offset;
        return step;
    }

    obj->unk_40 = 0;
    ScreenFadeResult fade =
        set_screen_fade(FADE_MODE, FADE_SPEED_t4_waitThenFadeScreen, FIRST_FADE_SLOT_OFFSET_t4_waitThenFadeScreen);
    step.slot_offset = fade.slot_offset;

    /* the value left by the shake setup is also the parameter of both sound effects */
    step.shake_value = camera_set_shake(SHAKE_INTENSITY, SHAKE_FRAMES);
    play_sound_effect(SOUND_FADE_FIRST, step.shake_value);
    SoundQueueFlags sound = play_sound_effect(SOUND_FADE_SECOND, step.shake_value);

    obj->unk_02 = NEXT_STATE;

    /* carry and overflow of the addition reported by the last sound effect */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    compare_operands_for_cv(carry, overflow, &step.compare.cmp_a, &step.compare.cmp_b);
    return step;
}

WaitFadeResult wait_then_fade_screen(Rec_wait_then_fade_screen_obj *obj) {
    return step_wait_then_fade(obj, 0, 0).compare;
}

Next t4_waitThenFadeScreen(void) {
    WaitFadeStep step = step_wait_then_fade(G(Rec_wait_then_fade_screen_obj, R5), R2, R3);
    R2 = step.shake_value;
    R3 = step.slot_offset;
    RETURN_TO_CALLER();
}

/* ── objectWaitFramesThenSetStateC ── */
u32 screen_fade_active_flag(void);

enum { WAIT_FRAMES = 0x32, STATE_AFTER_WAIT = 0xC };

/* Count one frame on the object. Once at least WAIT_FRAMES have passed and no
 * screen fade is running, move the object to STATE_AFTER_WAIT.
 * fade_slot is passed through unchanged until the wait is over; checking the
 * fade leaves it at 0, the first screen fade slot. */
u32 wait_frames_then_set_state_c(S20364C0 *object, u32 fade_slot) {
    u32 frames = ++object->StepTimer;

    if ((s32)frames < WAIT_FRAMES) {
        return fade_slot;
    }

    bool fading = screen_fade_active_flag() != 0;
    fade_slot = 0;
    if (fading) {
        return fade_slot;
    }

    object->StateHandledAndCustMenuStep = STATE_AFTER_WAIT;
    return fade_slot;
}

Next objectWaitFramesThenSetStateC(void) {
    R3 = wait_frames_then_set_state_c(G(S20364C0, R5), R3);
    RETURN_TO_CALLER();
}

/* ── customScreen_rotateSelectedChipsAndExit_8027672 ── */
u32 load_hud_battle_form_byte(u32 form, u32 caller_r5);
ActiveChipLoc locate_active_chip(u32 slot);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
/* generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 calls its typed function copy_obj_tiles_to_vram_slot directly (C values, no guest registers) */
static inline void call_sprite_CopyObjTilesToVramSlot_80281D4_sub_8027672(u32 source, u32 slot) {
    copy_obj_tiles_to_vram_slot(source, slot);
}

S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_sub_8027672(S20364C0 *selectedSlot) {
    customScreen_exitSequence(selectedSlot);
}

enum {
    CHIP_ICON_ID_MASK = 0x1FF, /* the icon id is the low 9 bits */
    EXIT_FADE_TYPE = 0x60,     /* screen fade used when leaving the custom screen */
    EXIT_FADE_STEP = 8,
    FIRST_FADE_SLOT_OFFSET_customScreen_rotateSelectedChipsAndExit_8027672 = 0,
    CUSTOM_SCREEN_STATE_EXIT_FADE = 0x10
};

/* layout as this function uses it: an active-chip entry holds a pointer to its icon id */
typedef struct {
    u8 pad_00[8];
    u16 *IconId;
} ActiveChipIconEntry;

/* Copy the icon of one selected chip into the VRAM slot for its list position. */
static void load_selected_chip_icon(u32 selection, u32 slot) {
    const ActiveChipIconEntry *chip = (const ActiveChipIconEntry *)locate_active_chip(selection).entry;
    u32 iconId = *chip->IconId & CHIP_ICON_ID_MASK;

    call_sprite_CopyObjTilesToVramSlot_80281D4_sub_8027672(iconId, slot);
}

/* Move the last selected chip to the front of the selection list (the others shift back by one),
 * redraw their icons, then leave the custom screen with a screen fade.
 * Returns what starting the fade produced. */
static ScreenFadeResult rotate_selected_chips_and_exit_with_result(S20364C0 *customScreen) {
    load_hud_battle_form_byte(0, (uintptr_t)customScreen);

    u8 *list = &customScreen->Unk_48;
    u32 index = customScreen->NumChipsSelected - 1;
    u32 lastSelection = list[index];

    while (index != 0) {
        u32 selection = list[index - 1];
        list[index] = selection;
        load_selected_chip_icon(selection, index);
        index--;
    }

    *list = lastSelection;
    load_selected_chip_icon(lastSelection, 0);

    call_customScreen_ExitSequence_8028E32_sub_8027672(customScreen);
    /* the third argument is replaced once the fade is started */
    ScreenFadeResult fade = set_screen_fade(EXIT_FADE_TYPE, EXIT_FADE_STEP,
                                            FIRST_FADE_SLOT_OFFSET_customScreen_rotateSelectedChipsAndExit_8027672);

    customScreen->StateHandledAndCustMenuStep = CUSTOM_SCREEN_STATE_EXIT_FADE;
    return fade;
}

/* The same for callers that need no result. */
void rotate_selected_chips_and_exit(S20364C0 *customScreen) {
    rotate_selected_chips_and_exit_with_result(customScreen);
}

Next customScreen_rotateSelectedChipsAndExit_8027672(void) {
    ScreenFadeResult fade = rotate_selected_chips_and_exit_with_result(G(S20364C0, R5));
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── battle_runFirstTutorialChatboxStep ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 screen_fade_active_flag(void);

enum {
    CUST_MENU_STATE_AFTER_FADE = 4,       /* phase entered once the fade is over */
    CUST_MENU_STATE_TUTORIAL_CHAT = 0x34, /* phase while the tutorial chat is shown */
    TUTORIAL_ID_WITH_CHAT = 3,            /* the first-battle tutorial that has a chat */
    TUTORIAL_SCRIPT_INDEX = 0xA,          /* script of that chat in its text archive */
    TUTORIAL_CHAT_STARTED = 4
};

/* Once the screen fade is over, move on to the next phase. For the tutorial that
 * has a chat, also start its text script and go to the chatbox phase instead.
 * The two out values are leftovers that callers can see; starting the chatbox
 * may overwrite both. */
void run_first_tutorial_chatbox_step(S20364C0 *state, u32 *tutorialOut, u32 *fadeCheckOut) {
    u32 fadeActive = screen_fade_active_flag();
    *fadeCheckOut = 0; /* the fade check always leaves 0 here */
    if (fadeActive != 0) {
        return;
    }

    state->CustMenuState = CUST_MENU_STATE_AFTER_FADE;
    state->StateHandledAndCustMenuStep = 0;

    u32 tutorialId = state->FirstBattleTutorialStep;
    *tutorialOut = tutorialId;
    if (tutorialId != TUTORIAL_ID_WITH_CHAT) {
        return;
    }

    *tutorialOut = tutorialId << 2; /* byte offset of the archive's table entry */
    /* pointer field TextScriptFirstBattleTutorials is still u32: the table needs
     * a pointer type in the headers before this cast can go */
    CopyByEightWordsResult words_result =
        reset_and_run_chatbox_script(TextScriptFirstBattleTutorials[tutorialId], TUTORIAL_SCRIPT_INDEX);
    *fadeCheckOut = words_result.carried_word;
    *tutorialOut = words_result.size;

    state->Unk_0d = TUTORIAL_CHAT_STARTED;
    state->CustMenuState = CUST_MENU_STATE_TUTORIAL_CHAT;
    state->StateHandledAndCustMenuStep = 0;
}

/* battle_runFirstTutorialChatboxStep(r5 = battle step state) */
Next battle_runFirstTutorialChatboxStep(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    run_first_tutorial_chatbox_step(G(S20364C0, R5), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectAnimTick_802770C ── */
/* the handlers of off_8027724 (typed functions, called directly) */
void init_object_state(BattleObject *object);
FadeTransitionResult start_screen_fade_transition(BattleState *state);
u32 tick_fade_hold_counter(S20364C0 *obj, u32 leftover);
ScreenFadeResult leave_custom_screen(S20364C0 *battleObj);
u32 advance_script_state_on_fade_done(S20364C0 *script, u32 unchanged_step);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);

/* battleObject_chipSelectAnimTick_802770C -- one tick of the chip-select
 * animation for a battle object.
 *
 * The object's current animation step lives in the StateHandled byte.  That
 * byte is a byte offset into the handler table at off_8027724, and the tick
 * starts by calling the selected handler through it, passing the step and the
 * handler address.  After the handler returns, the shared pulse animation
 * tick runs on the (possibly updated) object pointer.
 *
 * The state handler's outputs in the high registers stay in the guest
 * register file and never pass through C; the final low-register results come
 * from the pulse animation tick and are returned to the adapter explicitly.
 */

/* Selectors of off_8027724 (a byte offset; the ROM words, in order: 0x08027739, 0x0802774d, 0x0802777d, 0x08027797, 0x08027807). */
enum {
    RUN_OBJECT_SET_STATE_PHASE4_8027738 = 0,
    RUN_START_FADE_SHAKE_TRANSITION_802774C = 4,
    RUN_OBJECT_TICK_FADE_HOLD_THEN_SET_STATE12_802777C = 8,
    RUN_BATTLE_CUSTOM_SCREEN_EXIT_ROTATE_CHIPS_8027796 = 12,
    RUN_BATTLE_ADVANCE_SCRIPT_STATE_ON_FADE_DONE = 16,
};

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_anim_tick(S20364C0 *self) {
    u32 step = self->StateHandled;

    switch (step) {
    case RUN_OBJECT_SET_STATE_PHASE4_8027738:
        init_object_state((BattleObject *)self);
        break;
    case RUN_START_FADE_SHAKE_TRANSITION_802774C:
        start_screen_fade_transition((BattleState *)self);
        break;
    case RUN_OBJECT_TICK_FADE_HOLD_THEN_SET_STATE12_802777C:
        tick_fade_hold_counter(self, 0);
        break;
    case RUN_BATTLE_CUSTOM_SCREEN_EXIT_ROTATE_CHIPS_8027796:
        leave_custom_screen(self);
        break;
    case RUN_BATTLE_ADVANCE_SCRIPT_STATE_ON_FADE_DONE:
        advance_script_state_on_fade_done(self, 0);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }

    return chip_select_tick_battleObject_chipSelectAnimTick_8029C08(self);
}

/* battleObject_chipSelectAnimTick_802770C(r5 = self) -> r2, r3: what drawing the button leaves */
Next battleObject_chipSelectAnimTick_802770C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    store_button_draw(chip_select_anim_tick(G(S20364C0, R5)), &R2, &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_setStatePhase4_8027738 ── */
enum { OBJECT_STATE_PHASE_4 = 4 };

void init_object_state(BattleObject *object) {
    const u16 phase = OBJECT_STATE_PHASE_4;

    object->XVelocity = 0;
    object->DirectionFlip = 1;
    object->ContactState = 1;
    /* The phase occupies two bytes starting at the Type alias. */
    __builtin_memcpy(&object->Type, &phase, sizeof(phase));
}

Next object_setStatePhase4_8027738(void) {
    init_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── startFadeShakeTransition_802774C ── */
u32 camera_set_shake(u32 shake_index, u32 shake_frames);
/* generated wrapper: cameraSetShake calls its typed function camera_set_shake directly (C values, no guest registers) */
static inline u32 call_sub_80302B6(u32 shake_index, u32 shake_frames) {
    return camera_set_shake(shake_index, shake_frames);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_sub_802774C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    TRANSITION_FADE_ID = 100,
    FADE_SPEED = 8,
    FIRST_FADE_SLOT_OFFSET = 0,
    CAMERA_SHAKE_PATTERN = 1,
    CAMERA_SHAKE_FRAMES = 40,
    SOUND_TRANSITION_START = 0x193,
    SOUND_TRANSITION_END = 0xBC,
    TRANSITION_STATE_FADING = 8
};

/* Open a scripted transition: clear the frame counter, set up a screen fade,
 * start a camera shake, play three sound effects, then advance the object to
 * state 8. */
FadeTransitionResult start_screen_fade_transition(BattleState *state) {
    FadeTransitionResult result;

    state->ChipUseFrameCounter = 0;

    result.fade = set_screen_fade(TRANSITION_FADE_ID, FADE_SPEED, FIRST_FADE_SLOT_OFFSET);

    u32 chain = call_sub_80302B6(CAMERA_SHAKE_PATTERN, CAMERA_SHAKE_FRAMES);
    chain = call_PlaySoundEffect_sub_802774C(SOUND_TRANSITION_START, chain);
    chain = call_PlaySoundEffect_sub_802774C(SOUND_MENU_SELECT, chain);
    chain = call_PlaySoundEffect_sub_802774C(SOUND_TRANSITION_END, chain);

    state->StatePhaseAndInitFlag = TRANSITION_STATE_FADING;
    result.sound_param = chain;
    return result;
}

/* startFadeShakeTransition_802774C(r5 = state object, r10 = toolkit)
 * -> r2 value handed through the sound calls; r3 fade slot offset; r4 r5 r6 r10 unchanged. */
Next startFadeShakeTransition_802774C(void) {
    FadeTransitionResult result = start_screen_fade_transition(G(BattleState, R5));
    R2 = result.sound_param;
    R3 = result.fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── object_tickFadeHoldThenSetState12_802777C ── */
u32 screen_fade_active_flag(void);

enum { FADE_HOLD_FRAMES = 50, STATE_AFTER_FADE_HOLD = 0xC };

/* Count up the object's hold timer. Once it has reached FADE_HOLD_FRAMES and no
 * screen fade is running, move the object on to STATE_AFTER_FADE_HOLD.
 *
 * `leftover` is an output the original only changes through the screen fade
 * check: it is returned unchanged while the timer is still short, and as 0
 * once the check has been made. */
u32 tick_fade_hold_counter(S20364C0 *obj, u32 leftover) {
    u32 count = obj->StepTimer + 1;
    obj->StepTimer = count;

    if ((s32)count < FADE_HOLD_FRAMES) {
        return leftover;
    }

    if (screen_fade_active_flag() == 0) {
        obj->StateHandledAndCustMenuStep = STATE_AFTER_FADE_HOLD;
    }
    return 0;
}

/* object_tickFadeHoldThenSetState12_802777C(r5 = object work area) */
Next object_tickFadeHoldThenSetState12_802777C(void) {
    R3 = tick_fade_hold_counter(G(S20364C0, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battle_customScreenExitRotateChips_8027796 ── */
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 emotion;
    u32 leftover_a;
    u32 leftover_b;
    u32 actor;
} call_battle_getActorEmotion_802A564_result_sub_8027796;
/* generated wrapper: battle_getActorEmotion_802A564 calls its typed function battle_getActorEmotion directly (C values, no guest registers) */
static inline call_battle_getActorEmotion_802A564_result_sub_8027796 call_battle_getActorEmotion_802A564_sub_8027796(
    Rec_battle_getActorEmotion_actor *r5) {
    BattleEmotion res = battle_getActorEmotion(r5);
    return (call_battle_getActorEmotion_802A564_result_sub_8027796){res.emotion, res.mood, res.beastOutCounter,
                                                                    (u32)(uintptr_t)r5};
}

call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
/* generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 calls its typed function copy_obj_tiles_to_vram_slot directly (C values, no guest registers) */
static inline void call_sprite_CopyObjTilesToVramSlot_80281D4(u32 source, u32 slot) {
    copy_obj_tiles_to_vram_slot(source, slot);
}

u32 get_fixed_result(void);
/* generated wrapper: customScreen_getConstant13F_802A034 calls its typed function get_fixed_result directly (C values, no guest registers) */
static inline u32 call_sub_802A034(void) {
    return get_fixed_result();
}

u32 load_hud_battle_form_byte(u32 form, u32 caller_r5);
ActiveChipLoc locate_active_chip(u32 slot);
S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    EMOTION_WITH_OWN_HUD_FORM = 1,
    HUD_FORM_DEFAULT = 0,
    HUD_FORM_FOR_EMOTION = 0xC,
    TILE_NUMBER_MASK = 0x1FF,
    EXIT_CHIP_SLOT = 0xB,
    CHIP_SLOT_TAKEN = 2,
    CUSTOM_EXIT_FADE_TYPE = 0x60,
    CUSTOM_EXIT_FADE_STEP = 8,
    FIRST_FADE_SLOT_OFFSET_battle_customScreenExitRotateChips_8027796 = 0,
    CUST_STATE_LEAVING = 0x10
};

/* Active-chip entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[7];
    u8 State;
    u16 *TileHeader; /* the low 9 bits are the chip's tile number */
} CustomScreenExitChip;

/* Exit sequence for the chip custom screen: rotate the chip-id list, re-upload
 * the moved chips' sprite tiles, mark the exit slot as taken and start leaving
 * the screen. Returns what starting the fade produced. */
ScreenFadeResult leave_custom_screen(S20364C0 *battleObj) {
    u32 form = HUD_FORM_DEFAULT;
    if (call_battle_getActorEmotion_802A564_sub_8027796((Rec_battle_getActorEmotion_actor *)battleObj).emotion ==
        EMOTION_WITH_OWN_HUD_FORM) {
        form = HUD_FORM_FOR_EMOTION;
    }
    load_hud_battle_form_byte(form, (uintptr_t)battleObj);

    /* Rotate the selected chip ids by one: the last one is kept aside, the
     * others move up and it goes to the front. */
    u8 *chipIds = &battleObj->Unk_48;
    u32 index = battleObj->NumChipsSelected - 1;
    u8 lastChipId = chipIds[index];

    while (index != 0) {
        u8 chipId = chipIds[index - 1];
        chipIds[index] = chipId;

        /* Re-upload this chip's sprite tiles into its new VRAM slot. */
        CustomScreenExitChip *chip = (CustomScreenExitChip *)locate_active_chip(chipId).entry;
        call_sprite_CopyObjTilesToVramSlot_80281D4(*chip->TileHeader & TILE_NUMBER_MASK, index);
        index--;
    }

    chipIds[0] = lastChipId;

    /* Refill the first tile slot, then mark the exit chip slot as taken. */
    call_sprite_CopyObjTilesToVramSlot_80281D4(call_sub_802A034(), 0);

    CustomScreenExitChip *exitChip = (CustomScreenExitChip *)locate_active_chip(EXIT_CHIP_SLOT).entry;
    exitChip->State = CHIP_SLOT_TAKEN;

    /* Run the custom-screen exit sequence and start the fade. */
    battleObj = customScreen_exitSequence(battleObj);
    ScreenFadeResult fade = set_screen_fade(CUSTOM_EXIT_FADE_TYPE, CUSTOM_EXIT_FADE_STEP,
                                            FIRST_FADE_SLOT_OFFSET_battle_customScreenExitRotateChips_8027796);

    battleObj->StateHandledAndCustMenuStep = CUST_STATE_LEAVING;
    return fade;
}

/* battle_customScreenExitRotateChips_8027796(r5 = battle object, r10 = ...) -> r2, r3, r4, r6, r8, r9, r10, r11, r12 */
Next battle_customScreenExitRotateChips_8027796(void) {
    u32 savedFirst = R4;
    u32 savedSecond = R6;
    ScreenFadeResult fade = leave_custom_screen(G(S20364C0, R5));
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    R4 = savedFirst;
    R6 = savedSecond;
    RETURN_TO_CALLER();
}

/* ── battle_advanceScriptStateOnFadeDone ── */
u32 screen_fade_active_flag(void);

/* battle_advanceScriptStateOnFadeDone: 08027806-08027834 THUMB, bn6f asm03_0.s:2935
 *
 * Waits for the screen fade to finish, then advances the battle script state.
 * If the first battle tutorial was at the step waiting for the fade, it moves on
 * to the next step and switches to the tutorial text state.
 */

enum {
    STATE_AFTER_FADE = 0x04,
    STATE_TUTORIAL_TEXT = 0x2C,
    TUTORIAL_STEP_WAITING_FOR_FADE = 3,
    TUTORIAL_STEP_FADE_DONE = 4,
    TUTORIAL_SUBSTEP_FADE_DONE = 4
};

/* Returns the tutorial step as loaded, before any change.
 * While the fade is still running, returns unchanged_step. */
u32 advance_script_state_on_fade_done(S20364C0 *script, u32 unchanged_step) {
    if (screen_fade_active_flag() != 0) {
        return unchanged_step; /* still fading: nothing changes */
    }

    script->CustMenuState = STATE_AFTER_FADE;
    script->StateHandledAndCustMenuStep = 0;

    u8 step = script->FirstBattleTutorialStep;
    if (step == TUTORIAL_STEP_WAITING_FOR_FADE) {
        script->FirstBattleTutorialStep = TUTORIAL_STEP_FADE_DONE;
        script->Unk_0d = TUTORIAL_SUBSTEP_FADE_DONE;
        script->CustMenuState = STATE_TUTORIAL_TEXT;
        script->StateHandledAndCustMenuStep = 0;
    }
    return step;
}

/* battle_advanceScriptStateOnFadeDone(r5 = script state struct, r2 = step) -> r2, r3 */
Next battle_advanceScriptStateOnFadeDone(void) {
    R2 = advance_script_state_on_fade_done(G(S20364C0, R5), R2);
    R3 = 0; /* as the screen fade check leaves it */
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_playOpenAnimStep_8027834 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_sub_8027834;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8027834 call_PlaySoundEffect_sub_8027834(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8027834){R2, R3, R4, R5, R6, R7, R10};
}

/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

typedef struct {
    u32 r2, r6;
} call_sub_8027CCC_result_sub_8027834;
/* register form: generated wrapper: tilemap_stampTileIndexRect_8027CCC has no typed C interface yet */
static inline call_sub_8027CCC_result_sub_8027834 call_sub_8027CCC_sub_8027834(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                               u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(tilemap_stampTileIndexRect_8027CCC);
    return (call_sub_8027CCC_result_sub_8027834){R2, R6};
}

typedef struct {
    u32 r2, r6, r7;
} call_CopyBackgroundTiles_result_sub_8027834;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_8027834 call_CopyBackgroundTiles_sub_8027834(u32 r0, u32 r1, u32 r2,
                                                                                               u16 *r3, u32 r4,
                                                                                               u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_8027834){R2, R6, R7};
}

/* register form: generated wrapper: battle_customScreen_refreshSlotStrip_802794A has no typed C interface yet */
static inline void call_sub_802794A(u32 r2, S20364C0 *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_customScreen_refreshSlotStrip_802794A);
}

/* register form: generated wrapper: battle_customScreen_clearSelection_80279C8 has no typed C interface yet */
static inline void call_battle_customScreen_clearSelection_80279C8_sub_8027834(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_customScreen_clearSelection_80279C8);
}

#define ANIM_LAST_TICK      0x14
#define ANIM_TICKS_PER_STEP 3
#define ANIM_INTRO_STEPS    3
#define ANIM_NEXT_STATE     0x54
#define ANIM_TILEMAP_SIZE   0x258
#define ANIM_FIRST_TILE     0xE1

/* Build the tilemap picture in the work buffer, stamp the extra tile blocks on it
 * and copy it to background block 3. Returns the r2 left by the final copy. */
/* register form: the original saves r4-r6 around these calls (push/pop). The call
 * wrappers overwrite them, and the callee run afterwards hands them on to our caller. */
static u32 draw_anim_picture(u32 picture) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;

    call_CopyByEightWords(picture, A_unk_2035000, ANIM_TILEMAP_SIZE);

    /* 6-byte records {x, y, width, height, palette, arg}, ended by 0xFF.
     * The tile number carries on from one block to the next. */
    u32 tile = ANIM_FIRST_TILE;
    u32 block = A_byte_8027B4A;
    do {
        u32 attributes = (LD8(block + 4) << 12) | (tile & 0xFFF);
        tile = call_sub_8027CCC_sub_8027834(LD8(block), LD8(block + 1), attributes, LD8(block + 2), LD8(block + 3),
                                            LD8(block + 5))
                   .r2;
        block += 6;
    } while (LD8(block) != 0xFF);

    u32 result_r2 = call_CopyBackgroundTiles_sub_8027834(0, 0, 3, unk_2035000, 0xF, 0x14).r2;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    return result_r2;
}

/* One tick of the custom screen's opening animation: every third tick draw the
 * next picture; after the last one (or after 20 ticks) move to the next state. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void update_custom_screen_anim_inner(S20364C0 *self, u32 r2, u32 entry_r4) {
    if (self->StateHandled == 0) {
        self->StepTimer2 = 0;
        self->StepTimer = 0;
        self->StateHandled = 1;
        r2 = call_PlaySoundEffect_sub_8027834(SOUND_SELECT_7A, r2).r2;
    }

    u32 timer = self->StepTimer + 1;
    self->StepTimer = timer;

    if ((s32)timer <= ANIM_LAST_TICK) {
        if ((u32)bios_divide(timer, ANIM_TICKS_PER_STEP).remainder != 0) {
            call_battle_customScreen_clearSelection_80279C8_sub_8027834((uintptr_t)self);
            return;
        }

        /* Table: three intro pictures, then one per frame index */
        u32 step = self->StepTimer2;
        u32 table_offset;
        if ((s32)step < ANIM_INTRO_STEPS) {
            table_offset = step << 2;
        } else {
            table_offset = ((self->CrossChoiceCount - 1) << 2) + ANIM_INTRO_STEPS * 4;
        }
        r2 = draw_anim_picture(off_80278E0[table_offset / sizeof(*off_80278E0)]);

        if ((s32)self->StepTimer2 < ANIM_INTRO_STEPS) {
            self->StepTimer2 = self->StepTimer2 + 1;
            call_battle_customScreen_clearSelection_80279C8_sub_8027834((uintptr_t)self);
            return;
        }
    }

    /* Animation finished */
    self->CustMenuState = ANIM_NEXT_STATE;
    self->StateHandledAndCustMenuStep = 0;
    call_sub_802794A(r2, self);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_custom_screen_anim(S20364C0 *self, u32 r2, u32 entry_r4) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)self;
    update_custom_screen_anim_inner(self, r2, entry_r4);
    R5 = kept_r5;
}

/* battle_customScreen_playOpenAnimStep_8027834(r5 = custom screen object); the output registers are left by the callees */
Next battle_customScreen_playOpenAnimStep_8027834(void) {
    update_custom_screen_anim(G(S20364C0, R5), R2, R4);
    RETURN_TO_CALLER();
}

/* ── battle_customScreenChipUseAnimStep ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void init_bg_tilemap(void);
S20364C0 *clear_chip_selection(S20364C0 *screen_addr, S20364C0 *screen);
void run_active_chip(S20364C0 *screen);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);

enum {
    CHIP_ANIM_LAST_FRAME = 5,      /* the chip-use animation runs while the counter is at most this */
    CUST_MENU_STATE_AFTER_CHIP = 4 /* menu state once the chip's picker effect has run */
};

/* Custom-screen chip-use animation, advanced one step per frame.
 * The phase byte is 0 until the animation starts. The first step resets the
 * frame counters and plays the sound. Once the counter passes the last frame, the
 * selection is cleared, the chip's picker effect runs, the menu state advances
 * and the phase is reset. */
static ChipUseAnimResult chip_use_anim_step(u32 word2, u32 word3, u32 kept_first, u32 kept_third, S20364C0 *obj) {
    if (obj->StateHandled == 0) {
        obj->StepTimer2 = 0;
        obj->StepTimer = 0;
        obj->StateHandled = 1;
        play_sound_effect(SOUND_UNK_7D, word2);
    }

    u32 frame = obj->StepTimer + 1;
    obj->StepTimer = frame;

    if ((s32)frame > CHIP_ANIM_LAST_FRAME) {
        init_bg_tilemap();
        obj = clear_chip_selection(obj, obj);
        run_active_chip(obj);
        obj->CustMenuState = CUST_MENU_STATE_AFTER_CHIP;
        obj->StateHandledAndCustMenuStep = 0;
    }

    ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 tick =
        chip_select_tick_battleObject_chipSelectAnimTick_8029C08(obj);
    store_button_draw(tick, &word2, &word3);
    FrameTileUploadResult upload = upload_frame_tiles(obj, word2, word3);

    ChipUseAnimResult result;
    result.screen = obj;
    result.record_word2 = upload.record_word2;
    result.record_word3 = upload.record_word3;
    result.keep_words = upload.record_addr == 0 && !tick.drawn ? -1 : 0;
    return result;
}

Next battle_customScreenChipUseAnimStep(void) {
    u32 saved = R4;
    ChipUseAnimResult result = chip_use_anim_step(R2, R3, R4, R6, G(S20364C0, R5));
    R2 = (R2 & result.keep_words) | (result.record_word2 & ~result.keep_words);
    R3 = (R3 & result.keep_words) | (result.record_word3 & ~result.keep_words);
    R4 = saved;
    R5 = (u32)(uintptr_t)result.screen;
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_refreshSlotStrip_802794A ── */
void push_sprite_strip(S20364C0 *state);
void chip_select_update(S20364C0 *menu, Joypad *pad, u32 sound_arg, u16 *description_archive);
S20364C0 *clear_chip_selection(S20364C0 *screen_addr, S20364C0 *screen);
void queue_cross_tile_gfx(u32 tile_index);
void upload_beast_image_and_tiles(u32 slot, u32 beast, s32 set_selector);

enum {
    CROSS_CHOICES_MAX = 5,
    CROSS_TILES_USED = 5, /* from here on: the pictures of the Crosses that cannot be chosen */
    CROSS_IMAGE_SELECTED = 0,
    CROSS_IMAGE_OTHER = 2
};

/* The list of Crosses in the custom screen; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u8 Cross[CROSS_CHOICES_MAX];
    u8 Used[CROSS_CHOICES_MAX];
} CrossChoices;

/* One frame of the choice of a Cross: the input, the picture of the chosen one and the list. */
void sprite_strip_update(S20364C0 *screen) {
    const CrossChoices *choices = (const CrossChoices *)screen;
    u32 i = 0;

    if (!screen->StateHandled) {
        screen->StepTimer2 = 0;
        screen->StepTimer = 0;
        screen->StateHandled = true;
    } else {
        chip_select_update(screen, eToolkit.JoypadPtr, 0, (u16 *)(uintptr_t)A_TextScriptChipDesc86EF4D4);
    }
    clear_chip_selection(screen, screen);

    do {
        if (i == screen->SelectedColumn) {
            queue_cross_tile_gfx(choices->Cross[i] + (choices->Used[i] ? CROSS_TILES_USED : 0));
        }
        i++;
    } while (i < screen->CrossChoiceCount);

    i = 0;
    do {
        upload_beast_image_and_tiles(i, choices->Cross[i],
                                     i == screen->SelectedColumn ? CROSS_IMAGE_SELECTED : CROSS_IMAGE_OTHER);
        i++;
    } while (i < screen->CrossChoiceCount);

    push_sprite_strip(screen);
    screen->StepTimer++;
}

/* battle_customScreen_refreshSlotStrip_802794A(r5 = custom screen) */
Next battle_customScreen_refreshSlotStrip_802794A(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    sprite_strip_update(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_clearSelection_80279C8 ── */
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);
probe_result update_ending_background(S20364C0 *screen, u16 *ending_tiles, u32 tile_offset, u32 *data_address);
ChipSlotRedraw redraw_chip_slot(u32 slot, u32 graphic, u32 skip_upload);
S20364C0 *customScreen_exitSequence_with_last_offset(S20364C0 *selectedSlot, u32 *last_offset, u32 *last_word);

enum {
    LAST_SELECTION_SLOT = 4, /* selection slots are 0..4 */
    UPLOAD_SLOT_TILES = 0    /* redraw_chip_slot: do not skip the tile upload */
};

/* One frame of clearing the custom screen's chip selection: run the screen's
 * animations, redraw all five selection slots, then run the exit sequence.
 * Returns the screen pointer the exit sequence leaves behind.
 * last_offset and last_word_value receive what the last slot redraw reports,
 * unless the exit sequence changes them. */
S20364C0 *clear_chip_selection_with_last_offset(S20364C0 *screen_addr, S20364C0 *screen, u32 *last_offset,
                                                u32 *last_word_value) {
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen_addr);

    /* The record words of the graphics transfer and background update are
     * replaced by the slot redraws below, so they start out empty. */
    FrameTileUploadResult upload_result = upload_frame_tiles(screen_addr, 0, 0);
    u32 data_address = upload_result.record_word3;
    update_ending_background(screen_addr, cleared_selection_tiles, upload_result.record_word2, &data_address);

    for (s32 slot = LAST_SELECTION_SLOT; slot >= 0; slot--) {
        /* slots below the selected count hold a chip */
        u32 slot_occupied = slot < screen->NumChipsSelected;
        ChipSlotRedraw redraw = redraw_chip_slot(slot, slot_occupied, UPLOAD_SLOT_TILES);
        *last_offset = redraw.offset_or_flag;
        *last_word_value = redraw.data_addr;
    }

    return customScreen_exitSequence_with_last_offset(screen_addr, last_offset, last_word_value);
}

/* The same for callers that do not need last_offset. */
S20364C0 *clear_chip_selection(S20364C0 *screen_addr, S20364C0 *screen) {
    u32 last_word_value = 0;
    u32 last_offset = 0;
    return clear_chip_selection_with_last_offset(screen_addr, screen, &last_offset, &last_word_value);
}

/* battle_customScreen_clearSelection_80279C8: screen_addr = custom screen state */
Next battle_customScreen_clearSelection_80279C8(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_lr = LR;
    clear_chip_selection_with_last_offset(G(S20364C0, R5), G(S20364C0, R5), &R2, &R3);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── initBackgroundTilemap ── */
u32 fill_grid_rect(u32 column, u32 row, u32 firstTile, u32 width, u32 height, u32 columnWise);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    TILEMAP_BYTES = 0x258,        /* size of the custom screen tilemap */
    FIRST_TILE_INDEX = 0x9B,      /* first tile number stamped into the grid */
    TILE_INDEX_MASK = 0xFFF,      /* low bits of a tile attribute; the palette sits above them */
    RECT_TABLE_END = 0xFF,        /* column value that ends the rectangle table */
    CUSTOM_SCREEN_TILE_BLOCK = 3, /* 32x32 background tile block that receives the grid */
    CUSTOM_SCREEN_WIDTH = 15,     /* in tiles */
    CUSTOM_SCREEN_HEIGHT = 20     /* in tiles */
};

/*
 * Copies the custom screen tilemap into the work buffer, stamps each rectangle of the
 * attribute table (ended by column 0xFF) over it with running tile numbers, then copies
 * the 15x20 tile grid into background tile block 3.
 *
 * Each table entry is: column, row, width, height, palette, column-wise numbering flag.
 * The tile number that one stamp returns is where the next rectangle starts.
 *
 * The three kept values are handed back unchanged.
 */
void init_bg_tilemap(void) {
    copy_by_eight_words_CopyByEightWords(A_battleCustomScreenTilemap_86E64B4, A_unk_2035000, TILEMAP_BYTES, 0);

    u32 tile = FIRST_TILE_INDEX;
    const Rec_byte_8027B2C *rect = byte_8027B2C;

    do {
        u32 attributes = (rect->unk_04 << 12) | (tile & TILE_INDEX_MASK);

        tile = fill_grid_rect(rect->unk_00, rect->unk_01, attributes, rect->unk_02, rect->unk_03, rect->unk_05);
        rect++;
    } while (rect->unk_00 != RECT_TABLE_END);

    copy_background_tile_block(0, 0, CUSTOM_SCREEN_TILE_BLOCK, unk_2035000, CUSTOM_SCREEN_WIDTH, CUSTOM_SCREEN_HEIGHT);
}

/* initBackgroundTilemap(r4, r5, r6) -> r4, r5, r6 (all restored to entry values) */
Next initBackgroundTilemap(void) {
    init_bg_tilemap();
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseDispatch_8027A58 ── */
void reset_actor_fields(BattleObject *actor);
void screen_fade_wait_step(BattleState *state, ScreenFadeResult *fade);
void confirm_selected_chip(S20364C0 *customScreen, u32 pickerMode, u32 pickerTag);
void tick_tutorial_custom_screen(u32 *step_out, u32 *fade_scratch, u32 kept_value, u32 *picker_scratch,
                                 S20364C0 *screen);
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj);
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3);

/* Selectors of off_8027A74 (a byte offset; the ROM words, in order: 0x08027a85, 0x08027a91, 0x08027aaf, 0x08027adf). */
enum {
    RUN_BATTLE_OBJECT_SET_FIELD2_TO4 = 0,
    RUN_SCREEN_FADE_WAIT_STEP = 4,
    RUN_BATTLE_CUSTOM_SCREEN_CONFIRM_SELECTED_CHIP = 8,
    RUN_BATTLE_TICK_TUTORIAL_CUSTOM_SCREEN = 12,
};

/* Run the handler of the current step of the tutorial's custom screen. The selector is a byte offset into the handler table. */
void sub_8027A58_body(S20364C0 *screen, u32 pickerMode, u32 pickerTag) {
    /* what the handlers leave in these is not read after the call */
    u32 step_out = 0;
    u32 fade_scratch = 0;
    u32 picker_scratch = pickerTag;
    ScreenFadeResult fade = {0};
    switch (screen->StateHandled) {
    case RUN_BATTLE_OBJECT_SET_FIELD2_TO4:
        reset_actor_fields((BattleObject *)screen);
        break;
    case RUN_SCREEN_FADE_WAIT_STEP:
        screen_fade_wait_step((BattleState *)screen, &fade);
        break;
    case RUN_BATTLE_CUSTOM_SCREEN_CONFIRM_SELECTED_CHIP:
        confirm_selected_chip(screen, pickerMode, pickerTag);
        break;
    case RUN_BATTLE_TICK_TUTORIAL_CUSTOM_SCREEN:
        tick_tutorial_custom_screen(&step_out, &fade_scratch, pickerMode, &picker_scratch, screen);
        break;
    default: /* past the handler table */
        break;
    }
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen);
    upload_frame_tiles(screen, 0, 0);
}

/* battleObject_tickPhaseDispatch_8027A58(r5 = the object) */
Next battleObject_tickPhaseDispatch_8027A58(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    sub_8027A58_body(G(S20364C0, R5), R4, R6);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectSetField2To4_8027A84 ── */
/* Value of the phase marker written when the work counter is restarted. */
enum { RESET_TIMER_PHASE_MARKER = 4 };

/* Restart the battle object's work counter (kept in the XVelocity field) and set its
 * phase marker. */
void reset_actor_fields(BattleObject *actor) {
    actor->XVelocity = 0;
    /* the marker is a halfword: it covers the Type byte and the byte after it */
    *(u16 *)&actor->Type = RESET_TIMER_PHASE_MARKER;
}

/* battle_objectSetField2To4_8027A84(r5 = actor) -> nothing */
Next battle_objectSetField2To4_8027A84(void) {
    reset_actor_fields(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── screenFadeWaitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade(u32 fade_index, u32 timer, ScreenFadeResult *fade) {
    *fade = set_screen_fade(fade_index, timer, 0);
}

enum {
    FADE_WAIT_FRAMES_screenFadeWaitStep = 16,
    WAIT_FADE_ID = 4,
    WAIT_FADE_PARAM = 0x20,
    STATE_PHASE_AFTER_FADE = 8,
};

/* Advances the frame counter by one each call. Once it reaches 16 frames, resets
 * the counter, starts a screen fade and moves the state phase on.
 * The state pointer is untouched; the fade routine leaves it in place. */
void screen_fade_wait_step(BattleState *state, ScreenFadeResult *fade) {
    state->ChipUseFrameCounter++;
    if ((s32)state->ChipUseFrameCounter < FADE_WAIT_FRAMES_screenFadeWaitStep) {
        return;
    }

    state->ChipUseFrameCounter = 0;
    call_SetScreenFade(WAIT_FADE_ID, WAIT_FADE_PARAM, fade);
    state->StatePhaseAndInitFlag = STATE_PHASE_AFTER_FADE;
}

/* screenFadeWaitStep(r5 = battle state); the pointer register stays as the callee left it */
Next screenFadeWaitStep(void) {
    ScreenFadeResult fade = FADE_NOT_CALLED;
    screen_fade_wait_step(G(BattleState, R5), &fade);
    R2 = (R2 & ~fade.done_mask) | fade.fade_params;
    R3 = (R3 & ~fade.done_mask) | fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── battle_customScreenConfirmSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
static inline void call_sub_802A088(u32 gfx_variant, u32 picker_mode, S20364C0 *screen, u32 picker_tag) {
    KeptRegs_sub_802A088 load_emotion_status_gfx(u32 gfx_variant, KeptRegs_sub_802A088);
    load_emotion_status_gfx(gfx_variant, (KeptRegs_sub_802A088){picker_mode, (u32)(uintptr_t)screen, picker_tag});
}

u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void init_bg_tilemap(void);
S20364C0 *clear_chip_selection(S20364C0 *screen_addr, S20364C0 *screen);
void run_active_chip(S20364C0 *screen);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { CONFIRM_FADE_STEP = 0x20, SOUND_CUSTOM_CONFIRM_CHIP = 0x92, CUSTOM_SCREEN_STATE_CONFIRMED = 0x0C };

/* Confirm the chip selection on the custom screen.
 * pickerMode and pickerTag are handed on to the graphics reload and the chip picker effect. */
void confirm_selected_chip(S20364C0 *customScreen, u32 pickerMode, u32 pickerTag) {
    /* Do nothing while a screen fade is still running. */
    if (screen_fade_active_flag() != 0) {
        return;
    }

    set_screen_fade(0, CONFIRM_FADE_STEP, 0);
    call_sub_802A088(customScreen->EmotionSpriteVariant, pickerMode, customScreen, pickerTag);
    init_bg_tilemap();

    S20364C0 *screen = clear_chip_selection(customScreen, customScreen);

    run_active_chip(screen);

    play_sound_effect(SOUND_CUSTOM_CONFIRM_CHIP, 0);

    /* Move the custom screen on to its "confirmed" state. */
    screen->StateHandledAndCustMenuStep = CUSTOM_SCREEN_STATE_CONFIRMED;
}

/* battle_customScreenConfirmSelectedChip(r5 = custom screen); r4/r6 restored by the original's pop */
Next battle_customScreenConfirmSelectedChip(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R3 = 0; /* what the fade check leaves when the function only waits */
    confirm_selected_chip(G(S20364C0, R5), saved_r4, saved_r6);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_tickTutorialCustomScreen ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 screen_fade_active_flag(void);
void init_bg_tilemap(void);
S20364C0 *clear_chip_selection(S20364C0 *screen_addr, S20364C0 *screen);
void run_active_chip(S20364C0 *screen);

enum {
    CUST_MENU_STATE_RESTART = 4,        /* custom menu state entered once the screen is rebuilt */
    CUST_MENU_STATE_WAIT_SCRIPT = 0x34, /* custom menu state that waits for the tutorial text */
    TUTORIAL_STEP_WITH_SCRIPT = 6,      /* first battle tutorial step that shows a text script */
    TUTORIAL_TEXT_SCRIPT = 2            /* script started within the tutorial's archive */
};

/* Per-frame tick of the tutorial custom screen.
 * Once the screen fade has finished, rebuild the custom screen background, clear the
 * selection and run the chip picker effect, then restart the state machine.
 * At the tutorial step with a text script, start the script and switch to the state
 * that waits for it.
 * step_out receives the tutorial step once the fade is over (the script start may
 * change it afterwards). The other pointed-to values are scratch values that the
 * callees share with the caller. */
void tick_tutorial_custom_screen(u32 *step_out, u32 *fade_scratch, u32 kept_value, u32 *picker_scratch,
                                 S20364C0 *screen) {
    u32 fading = screen_fade_active_flag();
    *fade_scratch = 0; /* the fade check also zeroes this value */
    if (fading != 0) {
        return;
    }

    init_bg_tilemap();
    S20364C0 *cleared = clear_chip_selection(screen, screen);
    /* the second argument is only a leftover of the selection clear: nothing to hand on */
    run_active_chip(cleared);

    cleared->CustMenuState = CUST_MENU_STATE_RESTART;
    cleared->StateHandledAndCustMenuStep = 0;

    u32 step = cleared->FirstBattleTutorialStep;
    *step_out = step;
    if (step != TUTORIAL_STEP_WITH_SCRIPT) {
        return;
    }

    /* starting the script must not disturb the picker's value */
    u32 picker_value = *picker_scratch;
    CopyByEightWordsResult words_result =
        reset_and_run_chatbox_script(TextScriptFirstBattleTutorials[step], TUTORIAL_TEXT_SCRIPT);
    *fade_scratch = words_result.carried_word;
    *step_out = words_result.size;
    *picker_scratch = picker_value;

    cleared->Unk_0d = CUST_MENU_STATE_RESTART;
    cleared->CustMenuState = CUST_MENU_STATE_WAIT_SCRIPT;
    cleared->StateHandledAndCustMenuStep = 0;
}

/* battle_tickTutorialCustomScreen(r5 = custom screen state, r10 = toolkit) */
Next battle_tickTutorialCustomScreen(void) {
    u32 object4 = R4, object5 = R5, object7 = R7;
    tick_tutorial_custom_screen(&R2, &R3, R4, &R6, G(S20364C0, R5));
    R4 = object4;
    R5 = object5;
    R7 = object7;
    RETURN_TO_CALLER();
}
