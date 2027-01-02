/*
 * overworld/game_state.c
 * The overworld game state: new game, entering a map, the per-frame update, and the jumps to battles, shops and
 * menus.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── scenario_prepareEnterMap_8004D48 ── */
enum {
    ENTER_MAP_FADE_TYPE = 8,
    ENTER_MAP_FADE_PARAM = 0x10,
    OVERWORLD_DEFAULT_BGM_INDICATOR = 0x63,
    MAP_TRACKING_SENTINEL = 0xFF
};

/* Map transition tracking layout relative to eStruct200ace0. */
typedef struct {
    u8 unk_00;
    u8 pad_01[0x17];
    u32 unk_18;
    u8 unk_1C;
    u8 pad_1D[3];
    u32 unk_20;
    u8 pad_24[0x470C];
    u8 TransitionState;
} MapTransitionTracking;

/* Camera interaction state as used when entering a map. */
typedef struct {
    u8 pad_00[0x4C];
    u8 InteractionFlag;
} MapEntryCameraState;

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_evt_clear(u16 flag) {
    story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_evt_set(u16 flag) {
    story_flag_set_from_immediate(flag >> 8, flag & 0xFF);
}

void set_player_can_move_event_flag(void);
/* generated wrapper: SetPlayerCanMoveEventFlag calls its typed function set_player_can_move_event_flag directly (C values, no guest registers) */
static inline void call_set_player_can_move(void) {
    set_player_can_move_event_flag();
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_sub_8004702(void) {
    clear_overworld_npc_active_words();
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_clear_effect_active(void) {
    clear_effect_active_flag();
}

u32 ack_new_flag_byte(void);
/* generated wrapper: event_ackNewFlagByte_8003AEA calls its typed function ack_new_flag_byte directly (C values, no guest registers) */
static inline void call_ack_new_flag_byte(void) {
    ack_new_flag_byte();
}

void clear_pet_menu_data(void);
/* generated wrapper: pet_ClearMenuData_811EC00 calls its typed function clear_pet_menu_data directly (C values, no guest registers) */
static inline void call_pet_clear_menu(void) {
    clear_pet_menu_data();
}

void encryption_applyPackList(void);
/* generated wrapper: encryption_applyPackList_800B110 calls its typed function encryption_applyPackList directly (C values, no guest registers) */
static inline void call_encryption_apply_pack(void) {
    encryption_applyPackList();
}

u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline u32 call_sub_803C3E0(void) {
    return read_status_byte();
}

void shop_copyItemTableToShopData(void);
/* generated wrapper: shop_copyItemTableToShopData_8048C98 calls its typed function shop_copyItemTableToShopData directly (C values, no guest registers) */
static inline void call_shop_copy_item_table(void) {
    shop_copyItemTableToShopData();
}

/* Reset per-location state and prepare the player to enter the new map. */
void reset_state_for_new_location(void) {
    GameState *gs = eToolkit.GameStatePtr;
    MapTransitionTracking *tracking = (MapTransitionTracking *)&eStruct200ace0;
    MapEntryCameraState *camera = (MapEntryCameraState *)&eCamera;

    /* Start EnterMap with its default fade and clear interaction state. */
    gs->SubsystemIndex = 0;
    gs->EnterMapFadeType = ENTER_MAP_FADE_TYPE;
    gs->EnterMapFadeParam2 = ENTER_MAP_FADE_PARAM;
    gs->CoordInteractionValue = 0;
    gs->LastInteractionValue = 0;
    gs->LMessageScriptIndex = 0;
    gs->BattlePaused = 0;
    gs->AntiTamperFlags = 0;
    gs->BGMusicIndicator = OVERWORLD_DEFAULT_BGM_INDICATOR;
    gs->CoordInteractionTriggered = 0;
    gs->OWPlayerBusyOrCutscene = 0;

    /* Reset map-transition tracking. */
    tracking->TransitionState = 0;
    tracking->unk_00 = 0;
    tracking->unk_18 = 0;
    tracking->unk_20 = 0;
    tracking->unk_1C = MAP_TRACKING_SENTINEL;

    /* Restore player movement and reset the camera and overworld NPCs. */
    call_set_player_can_move();
    camera->InteractionFlag = 0;
    *(u8 *)&eRenderDirtyFlags = 0; /* only the first of the two flag bytes */
    call_sub_8004702();

    /* Clear navigation and interaction flags. */
    call_evt_clear(EVENT_1703);
    call_evt_clear(EVENT_171B);
    call_evt_clear(EVENT_EVENT_CUR_DIR_LOCKED);
    call_evt_clear(EVENT_172D);

    /* Reset scenario effects and the PET menu, then reapply encryption packs. */
    call_clear_effect_active();
    call_ack_new_flag_byte();
    call_pet_clear_menu();
    call_encryption_apply_pack();

    /* Keep the transition pending only when the submenu reports a result. */
    call_evt_clear(EVENT_91);
    if (call_sub_803C3E0() != 0) {
        call_evt_set(EVENT_91);
    }

    /* Refresh shop inventory from the item table. */
    call_shop_copy_item_table();
}

Next scenario_prepareEnterMap_8004D48(void) {
    reset_state_for_new_location();
    RETURN_TO_CALLER();
}

/* ── initNewGameData_8004DF0 ── */
/* initNewGameData: sets all game state to fresh-start values and fires one-time init on subsystems */

#define INITIAL_MAP_GROUP 0x100
#define DEFAULT_FACING    4
#define CHIP_RECORD_BYTES (0x3C * 3)

/* ---------- event-flag helpers ---------- */

/* register form: calls SetEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag(u8 entry_idx, u8 byte_idx) {
    R0 = entry_idx;
    R1 = byte_idx;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: calls SetEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_range(u8 entry_idx, u8 byte_idx, u32 count) {
    R0 = entry_idx;
    R1 = byte_idx;
    R2 = count;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag(u8 entry_idx, u8 byte_idx) {
    R0 = entry_idx;
    R1 = byte_idx;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* ---------- subsystem init helpers (no args) ---------- */

/* register form: calls toolkit_ClearAllEventFlags_802F0C4 outside this file, which has no typed C interface yet */
static void call_clear_all_event_flags(void) {
    GUEST_CALL(toolkit_ClearAllEventFlags_802F0C4);
}

/* register form: calls encryption_initAll_8006d00 outside this file, which has no typed C interface yet */
static void call_encryption_init(void) {
    GUEST_CALL(encryption_initAll_8006d00);
}

/* register form: calls keyItems_ResetInventoryAndGrantScenarioItems_803CD74 outside this file, which has no typed C interface yet */
static void call_reset_key_items(void) {
    GUEST_CALL(keyItems_ResetInventoryAndGrantScenarioItems_803CD74);
}

/* register form: calls resetPaletteScratch_802F2C8 outside this file, which has no typed C interface yet */
static void call_sub_802F2C8(void) {
    GUEST_CALL(resetPaletteScratch_802F2C8);
}

/* register form: calls gameState_resetModeSevenPhaseFour_81284A4 outside this file, which has no typed C interface yet */
static void call_sub_81284A4(void) {
    GUEST_CALL(gameState_resetModeSevenPhaseFour_81284A4);
}

/* register form: calls owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2 outside this file, which has no typed C interface yet */
static void call_owplayer_init(void) {
    GUEST_CALL(owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2);
}

/* register form: calls SetDefaultOWPlayerNaviColorShader outside this file, which has no typed C interface yet */
static void call_owplayer_shader(void) {
    GUEST_CALL(SetDefaultOWPlayerNaviColorShader);
}

/* register form: calls ow_clearByte2000AA3_809E304 outside this file, which has no typed C interface yet */
static void call_sub_809E304(void) {
    GUEST_CALL(ow_clearByte2000AA3_809E304);
}

/* register form: calls ZeroOWPlayerNaviPaletteIndex outside this file, which has no typed C interface yet */
static void call_owplayer_palette_idx(void) {
    GUEST_CALL(ZeroOWPlayerNaviPaletteIndex);
}

/* register form: calls owPlayer_zeroS2000AA0Param0x4_809e312 outside this file, which has no typed C interface yet */
static void call_owplayer_zero4(void) {
    GUEST_CALL(owPlayer_zeroS2000AA0Param0x4_809e312);
}

/* register form: calls ow_player_clearStateByte_809E3AA outside this file, which has no typed C interface yet */
static void call_sub_809E3AA(void) {
    GUEST_CALL(ow_player_clearStateByte_809E3AA);
}

/* register form: calls resetStruct2000aa0State_809E3B2 outside this file, which has no typed C interface yet */
static void call_reset_2000aa0(void) {
    GUEST_CALL(resetStruct2000aa0State_809E3B2);
}

/* register form: calls Clear_eStruct2000780 outside this file, which has no typed C interface yet */
static void call_clear_e2000780(void) {
    GUEST_CALL(Clear_eStruct2000780);
}

/* register form: calls battle_ClearEStruct2001010_8003A58 outside this file, which has no typed C interface yet */
static void call_battle_clear_2001010(void) {
    GUEST_CALL(battle_ClearEStruct2001010_8003A58);
}

/* register form: calls zeroFill_e2004348 outside this file, which has no typed C interface yet */
static void call_zero_fill_e2004348(void) {
    GUEST_CALL(zeroFill_e2004348);
}

/* register form: calls mysteryData_InitMapGroupTables_809FAF4 outside this file, which has no typed C interface yet */
static void call_mystery_init(void) {
    GUEST_CALL(mysteryData_InitMapGroupTables_809FAF4);
}

/* register form: calls mysteryData_processMapGroups_809F9DC outside this file, which has no typed C interface yet */
static void call_sub_809F9DC(void) {
    GUEST_CALL(mysteryData_processMapGroups_809F9DC);
}

/* register form: calls chatbox_initTextLineBuffer_8049CF8 outside this file, which has no typed C interface yet */
static void call_sub_8049CF8(void) {
    GUEST_CALL(chatbox_initTextLineBuffer_8049CF8);
}

/* register form: calls textScript_buildFolderNameBuffers_804A17A outside this file, which has no typed C interface yet */
static void call_sub_804A17A(void) {
    GUEST_CALL(textScript_buildFolderNameBuffers_804A17A);
}

/* register form: calls clearS2001c04Byte6_811FB78 outside this file, which has no typed C interface yet */
static void call_clear_s2001c04_b6(void) {
    GUEST_CALL(clearS2001c04Byte6_811FB78);
}

/* register form: calls shop_resetStockTable_8048C68 outside this file, which has no typed C interface yet */
static void call_shop_reset(void) {
    GUEST_CALL(shop_resetStockTable_8048C68);
}

/* register form: calls clearSetFlags_80355a8 outside this file, which has no typed C interface yet */
static void call_clear_set_flags(void) {
    GUEST_CALL(clearSetFlags_80355a8);
}

/* register form: calls memBlock_ClearWorkArea_802D638 outside this file, which has no typed C interface yet */
static void call_memblock_clear(void) {
    GUEST_CALL(memBlock_ClearWorkArea_802D638);
}

/* register form: calls clearWorkBuffer_2000DC0_80356EC outside this file, which has no typed C interface yet */
static void call_clear_work_2000dc0(void) {
    GUEST_CALL(clearWorkBuffer_2000DC0_80356EC);
}

/* register form: calls initGameProgressBuffer_803532c outside this file, which has no typed C interface yet */
static void call_init_progress_buf(void) {
    GUEST_CALL(initGameProgressBuffer_803532c);
}

/* register form: calls initRamBuffers_8021D36 outside this file, which has no typed C interface yet */
static void call_sub_8021D36(void) {
    GUEST_CALL(initRamBuffers_8021D36);
}

/* register form: calls zeroFill_e2002230 outside this file, which has no typed C interface yet */
static void call_zero_fill_e2002230(void) {
    GUEST_CALL(zeroFill_e2002230);
}

/* register form: calls clearToolkitUnk2002230RecordFields_81376E8 outside this file, which has no typed C interface yet */
static void call_clear_record_fields(void) {
    GUEST_CALL(clearToolkitUnk2002230RecordFields_81376E8);
}

/* register form: calls timer_setNoTimeout_8137700 outside this file, which has no typed C interface yet */
static void call_timer_no_timeout(void) {
    GUEST_CALL(timer_setNoTimeout_8137700);
}

/* register form: calls clearChipGiftRecordAndTakeChipsSlot0_8137808 outside this file, which has no typed C interface yet */
static void call_clear_chip_gift(void) {
    GUEST_CALL(clearChipGiftRecordAndTakeChipsSlot0_8137808);
}

/* register form: calls battle_initSlotsOrderPhaseB_80133EC outside this file, which has no typed C interface yet */
static void call_battle_init_slots(void) {
    GUEST_CALL(battle_initSlotsOrderPhaseB_80133EC);
}

/* register form: calls toolkit_resetToolState_813B768 outside this file, which has no typed C interface yet */
static void call_reset_tool_state(void) {
    GUEST_CALL(toolkit_resetToolState_813B768);
}

/* register form: calls zeroFill_813B934 outside this file, which has no typed C interface yet */
static void call_zero_fill_813B934(void) {
    GUEST_CALL(zeroFill_813B934);
}

/* register form: calls eraseMem_ClearBuffer_813C324 outside this file, which has no typed C interface yet */
static void call_erase_clear(void) {
    GUEST_CALL(eraseMem_ClearBuffer_813C324);
}

/* register form: calls clearWorkArea_200DCF0_8121144 outside this file, which has no typed C interface yet */
static void call_clear_work_200dcf0(void) {
    GUEST_CALL(clearWorkArea_200DCF0_8121144);
}

/* register form: calls initNewGame_clearFirstEntryPair_800AAF2 outside this file, which has no typed C interface yet */
static void call_sub_800AAF2(void) {
    GUEST_CALL(initNewGame_clearFirstEntryPair_800AAF2);
}

/* register form: calls clearWorkArea_2000FA0_800AB22 outside this file, which has no typed C interface yet */
static void call_clear_work_2000fa0(void) {
    GUEST_CALL(clearWorkArea_2000FA0_800AB22);
}

/* register form: calls reqBBS_813E616 outside this file, which has no typed C interface yet */
static void call_reqbbs_1(void) {
    GUEST_CALL(reqBBS_813E616);
}

/* register form: calls reqBBS_initMemory_813F9DA outside this file, which has no typed C interface yet */
static void call_reqbbs_init_mem(void) {
    GUEST_CALL(reqBBS_initMemory_813F9DA);
}

/* register form: calls reqBBS_8140984 outside this file, which has no typed C interface yet */
static void call_reqbbs_2(void) {
    GUEST_CALL(reqBBS_8140984);
}

/* ---------- parameterized helpers ---------- */

/* register form: calls copyOamEntry_80AA004 outside this file, which has no typed C interface yet */
static void call_sub_80aa004(u32 table_idx) {
    R0 = table_idx;
    GUEST_CALL(copyOamEntry_80AA004);
}

/* register form: calls palette_copyTableRow_80AA104 outside this file, which has no typed C interface yet */
static void call_palette_copy_row(u32 table_idx) {
    R0 = table_idx;
    GUEST_CALL(palette_copyTableRow_80AA104);
}

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void call_zero_fill_word(u32 mem, u32 num_bytes) {
    R0 = mem;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: calls sChip_loadRecordIntoSlot_8021AB4 outside this file, which has no typed C interface yet */
static void call_schip_load_record(u32 src, u32 slot) {
    R0 = src;
    R1 = slot;
    GUEST_CALL(sChip_loadRecordIntoSlot_8021AB4);
}

/* register form: calls loadIndexedPaletteToBuffer_802E240 outside this file, which has no typed C interface yet */
static void call_load_indexed_palette(u32 idx) {
    R0 = idx;
    GUEST_CALL(loadIndexedPaletteToBuffer_802E240);
}

/* ---------- main typed function ---------- */

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void init_new_game_data(void) {
    u32 kept_r4 = R4, kept_r7 = R7;
    GameState *gs = eToolkit.GameStatePtr;

    /* Zero out / set initial GameState fields */
    gs->Ptr_20 = 0;
    ST16((uintptr_t)gs + oGameState_LastMapGroup, 0xFFFF);
    gs->ProtectedZenny = 0;
    gs->ProtectedBugfrags = 0;
    gs->AntiTamperFlags = 0;
    gs->ZennyChecksumMirror = 0xFFFFFFFF;
    gs->ProtectedBugfragsObfuscated = 0xFFFFFFFF;
    ST32((uintptr_t)gs + oGameState_CurBattleDataPtr, 0);
    gs->SavedChipDescByte = 0;
    gs->CurPETNavi = 0;
    gs->CopyBotSpotIndex = 0xFF;

    /* Zero out / set initial S2001c04 (scenario-state) fields */
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    s2001c04->GameTimeFrames = 0;
    ST8((uintptr_t)s2001c04 + 5, 1);
    s2001c04->EncounterStepAccumulator = 0;
    s2001c04->LastEncounterCheckSteps = 0;
    s2001c04->LastLockableBattlePtr = 0;
    ST16((uintptr_t)s2001c04 + 0x8, 0);
    ST16((uintptr_t)s2001c04 + 0xA, 0);
    ST16((uintptr_t)s2001c04 + 0xC, 0);
    ST16((uintptr_t)s2001c04 + 0x10, 0);
    ST32(s2001c04 + 0x0, 0);
    ST32((uintptr_t)s2001c04 + 0x30, 0);
    s2001c04->SneakRunStepsLeft = 0;
    s2001c04->EncounterGateFlag = 0;
    s2001c04->MapMusic = 0x63;
    ST16((uintptr_t)s2001c04 + 0x16, 0);

    /* Clear event flags, init encryption, reset key items */
    call_clear_all_event_flags();
    call_encryption_init();
    call_reset_key_items();

    gs->SeenListEntryCount = 0;
    gs->Unk_78 = 0;

    /* Overworld player / struct reset */
    call_sub_802F2C8();
    call_sub_81284A4();
    call_owplayer_init();
    call_owplayer_shader();
    call_sub_809E304();
    call_owplayer_palette_idx();
    call_owplayer_zero4();
    call_sub_809E3AA();
    call_reset_2000aa0();
    call_clear_e2000780();
    call_battle_clear_2001010();
    call_zero_fill_e2004348();

    /* Mystery data, shop */
    call_mystery_init();
    call_sub_809F9DC();
    call_sub_8049CF8();
    call_sub_804A17A();
    call_clear_s2001c04_b6();
    call_shop_reset();

    /* Set scenario event flags */
    set_event_flag(0x17, 0x1D);          /* EVENT_PET_NAVI_ACTIVE */
    set_event_flag(4, 1);                /* EVENT_401 */
    set_event_flag_range(4, 0xE7, 2);    /* EVENT_4E7–4E8 */
    set_event_flag(4, 0x6D);             /* EVENT_46D */
    set_event_flag(4, 0x83);             /* EVENT_483 */
    set_event_flag_range(0, 1, 3);       /* EVENT_1–3 */
    set_event_flag(0, 4);                /* EVENT_4 */
    set_event_flag_range(0, 6, 8);       /* EVENT_6–D */
    set_event_flag_range(0, 0xF, 2);     /* EVENT_F–10 */
    set_event_flag_range(5, 0xEE, 3);    /* EVENT_5EE–5F0 */
    set_event_flag_range(0, 0x31, 2);    /* EVENT_31–32 */
    set_event_flag_range(0, 0x3B, 3);    /* EVENT_3B–3D */
    set_event_flag(0, 0x72);             /* EVENT_72 */
    set_event_flag_range(0, 0x73, 7);    /* EVENT_73–79 */
    set_event_flag_range(9, 0xF6, 9);    /* EVENT_9F6–9FE */
    set_event_flag(0, 0x87);             /* EVENT_87 */
    set_event_flag(0, 0x89);             /* EVENT_89 */
    set_event_flag(8, 0x7D);             /* EVENT_87D */
    set_event_flag(0xA, 0x99);           /* EVENT_A99 */
    set_event_flag_range(0xB, 0xFD, 3);  /* EVENT_BFD–BFF */
    set_event_flag(0, 0x70);             /* EVENT_70 */
    set_event_flag(0, 0x8A);             /* EVENT_8A */
    set_event_flag_range(0xC, 0xD7, 4);  /* EVENT_CD7–CD9 */
    set_event_flag(0, 0x8C);             /* EVENT_8C */
    set_event_flag(0xC, 0xE6);           /* EVENT_CE6 */
    set_event_flag_range(0xF, 0xF9, 7);  /* EVENT_FF9–FFF */
    set_event_flag(1, 0x36);             /* EVENT_136 */
    set_event_flag_range(1, 0x38, 2);    /* EVENT_138–139 */
    set_event_flag(1, 0x3A);             /* EVENT_13A */
    set_event_flag_range(1, 0x64, 0x19); /* EVENT_164–17C */
    set_event_flag(0, 0x7B);             /* EVENT_7B */
    set_event_flag(0, 0x7F);             /* EVENT_7F */
    set_event_flag(0, 0x81);             /* EVENT_81 */
    set_event_flag_range(1, 0x8E, 9);    /* EVENT_18E–196 */
    set_event_flag(0, 0x86);             /* EVENT_86 */
    set_event_flag_range(1, 0xCE, 6);    /* EVENT_1CE–1D3 */
    set_event_flag(0x10, 1);             /* EVENT_1001 */
    set_event_flag(6, 0x8E);             /* EVENT_68E */
    clear_event_flag(6, 0x8F);           /* EVENT_68F */
    set_event_flag_range(0, 0x82, 2);    /* EVENT_82–83 */
    set_event_flag(0, 0x85);             /* EVENT_85 */

    call_clear_set_flags();

    set_event_flag(0, 0x38); /* EVENT_38 */
    set_event_flag(0, 0x39); /* EVENT_39 */
    set_event_flag(0, 0x11); /* EVENT_11 */

    /* Palette / memory work-area init */
    call_sub_80aa004(0);
    call_palette_copy_row(0);
    call_memblock_clear();
    call_clear_work_2000dc0();

    /* Set initial map / location / facing */
    gs->MapId = INITIAL_MAP_GROUP;
    gs->SavedRealWorldMapId = INITIAL_MAP_GROUP;
    gs->SavedInternetMapId = INITIAL_MAP_GROUP;
    gs->GameProgress = 0;
    gs->MapSubArea = 0;
    gs->ChatboxMessageSlot = 0;
    gs->PlayerX = 0;
    gs->SavedRealWorldX = 0;
    gs->SavedInternetX = 0;
    gs->PlayerY = 0;
    gs->SavedRealWorldY = 0;
    gs->SavedInternetY = 0;
    gs->PlayerZ = 0;
    gs->SavedRealWorldZ = 0;
    gs->SavedInternetZ = 0;
    gs->PlayerFacingDirection = DEFAULT_FACING;
    gs->SavedRealWorldFacingDirection = DEFAULT_FACING;
    gs->SavedInternetFacingDirection = DEFAULT_FACING;

    /* Game progress buffer + chip/battle/tool init */
    call_init_progress_buf();
    call_sub_8021D36();

    /* Zero chip record table */
    u32 chip_mem = (u32)(uintptr_t)eToolkit.S_Chip_2002178_Ptr;
    call_zero_fill_word(chip_mem, CHIP_RECORD_BYTES);

    call_zero_fill_e2002230();
    call_schip_load_record(A_newGameDefaultFolder_80213AC, 0);
    call_clear_record_fields();
    call_timer_no_timeout();
    call_clear_chip_gift();
    call_battle_init_slots();
    call_reset_tool_state();
    call_zero_fill_813B934();
    call_erase_clear();
    call_clear_work_200dcf0();
    call_sub_800AAF2();
    call_clear_work_2000fa0();

    /* Palette + reqBBS init */
    call_load_indexed_palette(1);
    call_reqbbs_1();
    call_reqbbs_init_mem();

    /* Clear late-game flags */
    clear_event_flag(0x17, 0x3A); /* EVENT_173A */
    clear_event_flag(0x17, 0x3D); /* EVENT_IN_SLIPRUN_STATE */
    clear_event_flag(0x17, 0x3E); /* EVENT_173E */
    clear_event_flag(0x17, 0x3F); /* EVENT_173F */

    call_reqbbs_2();
    R4 = kept_r4;
    R7 = kept_r7;
}

/* initNewGameData_8004DF0() -> (r2, r4-r12 preserved/callee-side-effects) */
Next initNewGameData_8004DF0(void) {
    init_new_game_data();
    RETURN_TO_CALLER();
}

/* ── cbGameState_80050EC ── */
/*
 * cbGameState_80050EC — one tick of the top-level game state machine.
 *
 * Reads the current GameState from the toolkit, runs the subsystem handler
 * selected by its SubsystemIndex through GameStateJumptable, then ticks both
 * hardware RNGs. All registers the original leaves behind (r0-r3 and the
 * flags) come straight out of the last callee; r4-r7 are restored to the
 * caller's values, exactly as the original's push/pop does.
 */

/* register form: calls GetRNG outside this file, which has no typed C interface yet.
 * The result is discarded by the caller, so R0 is left as GetRNG leaves it. */
static void call_GetRNG(void) {
    GUEST_CALL(GetRNG);
}

/* register form: calls GetRNGSecondary outside this file, which has no typed C
 * interface yet. R0/R1 and the flags are left exactly as the callee leaves them,
 * since they are this function's observable outputs. */
static void call_GetRNGSecondary(void) {
    GUEST_CALL(GetRNGSecondary);
}

/* register form: the subsystem handler is selected at run time from
 * GameStateJumptable, so the call has no single typed C interface to wrap.
 * Call state matches the original `mov lr, pc / bx r0`: R0 holds the handler's
 * own address (left over from the table load), R1 the raw subsystem index byte,
 * and R5 the GameState pointer the handlers use as their self. */
static void call_subsystem_handler(u32 index, u32 game_state) {
    R0 = LD32(A_GameStateJumptable + index);
    R5 = game_state;
    switch (index) {
    case 0x00:
        GUEST_CALL(EnterMap);
        break;
    case 0x04:
        GUEST_CALL(gamestate_OnMapUpdate_8005268);
        break;
    case 0x08:
        GUEST_CALL(battle_init_80052D8);
        break;
    case 0x0C:
        GUEST_CALL(HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap);
        break;
    case 0x10:
        GUEST_CALL(overworld_owMap_renderAndTickSubsystems_800536E);
        break;
    case 0x14:
        GUEST_CALL(scene_nextOrUpdate_80053E4);
        break;
    case 0x18:
        GUEST_CALL(pet_menuUpdateAndHandleExit_8005462);
        break;
    case 0x1C:
        GUEST_CALL(gameState_runFrameAndTeardownOnFadeEnd_800555A);
        break;
    case 0x20:
        GUEST_CALL(scenario_finalizeFrameOrRestart_8005642);
        break;
    case 0x24:
        GUEST_CALL(gameState_tickFrameAndHandleFadeTransition);
        break;
    case 0x28:
        GUEST_CALL(start_reloadDuringFadeTick);
        break;
    case 0x2C:
        GUEST_CALL(pet_tickSceneAndReloadOnFade);
        break;
    case 0x30:
        GUEST_CALL(gamestate_runOverworldSceneStep_80055CE);
        break;
    case 0x34:
        GUEST_CALL(mainState_runFrame_8005814);
        break;
    case 0x38:
        GUEST_CALL(pet_perFrameTickWithFadeReset);
        break;
    }
}

/* Run the active game state subsystem, then advance both RNG counters. */
static void game_state_update(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 subsystem = game_state->SubsystemIndex;

    call_subsystem_handler(subsystem, (uintptr_t)game_state);
    call_GetRNG();
    call_GetRNGSecondary();
}

/* cbGameState_80050EC (r10 = toolkit) */
Next cbGameState_80050EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    game_state_update();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── EnterMap ── */
/* EnterMap — map-entry gamestate routine (0x08005148).
 *
 * Prepares everything needed to walk around on the overworld: resets graphics
 * state, rebuilds the map object structs, clears scenario/event/cutscene state,
 * loads the destination map's graphics, then hands control to the on-map update
 * subsystem. While a screen fade is still running it does nothing and returns
 * to its caller immediately.
 */

/* IsScreenFadeActive answers in Z (set = a fade is running). When it does,
 * EnterMap returns straight to its caller, so the callee's leftover r0/r1 are
 * part of EnterMap's observable result and must be handed back untouched. */
struct FadeCheck_EnterMap {
    bool fade_active;
    u32 leftover_r0;
    u32 leftover_r1;
};

/* What the adapter has to write back. nz_value is the value whose N/Z the
 * adapter reproduces: on the normal path the original's last flag write is
 * `movs r0, #4` (N clear, Z clear); on the fade-active early return the
 * callee's boolean answer (Z set, N clear) is reproduced by 0. */

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static struct FadeCheck_EnterMap check_screen_fade_EnterMap(void) {
    struct FadeCheck_EnterMap fade;
    GUEST_CALL(IsScreenFadeActive);
    fade.fade_active = ZERO_FLAG(); /* Z set: a fade is still running */
    fade.leftover_r0 = R0;
    fade.leftover_r1 = R1;
    return fade;
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void reset_all_graphics_state(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void run_setup_step_and_clear_work_area(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_EnterMap(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls InitializeOverworldMapObjectStructs outside this file, which has no typed C interface yet */
static void initialize_overworld_map_object_structs(void) {
    GUEST_CALL(InitializeOverworldMapObjectStructs);
}

/* register form: calls copy_8002668 outside this file, which has no typed C interface yet */
static void call_copy_8002668(void) {
    GUEST_CALL(copy_8002668);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void zero_fill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void scenario_init_effect_state(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void zero_fill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls eventflags_ClearTwoHalfwordsAt2DE_802F0D8 outside this file, which has no typed C interface yet */
static void eventflags_clear_two_halfwords_at_2DE(void) {
    GUEST_CALL(eventflags_ClearTwoHalfwordsAt2DE_802F0D8);
}

/* register form: calls eventFlags_ClearRangeAt2C8_802F0F4 outside this file, which has no typed C interface yet */
static void eventflags_clear_range_at_2C8(void) {
    GUEST_CALL(eventFlags_ClearRangeAt2C8_802F0F4);
}

/* register form: calls cutscene_forceEndCurrent_8036EFE outside this file, which has no typed C interface yet */
static void cutscene_force_end_current(void) {
    GUEST_CALL(cutscene_forceEndCurrent_8036EFE);
}

/* register form: calls clearCutsceneScriptPosIfMagicValue0x1_8036F24 outside this file, which has no typed C interface yet */
static void clear_cutscene_script_pos_if_magic_value_1(void) {
    GUEST_CALL(clearCutsceneScriptPosIfMagicValue0x1_8036F24);
}

/* register form: calls clearBattleStateIfEvent1708Pending_809F90C outside this file, which has no typed C interface yet */
static void call_sub_809F90C(void) {
    GUEST_CALL(clearBattleStateIfEvent1708Pending_809F90C);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_EnterMap(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_test(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG(); /* Z clear: the flag is set */
}

/* register form: calls battle_resetStateForNewBattle_803F6B0 outside this file, which has no typed C interface yet */
static void call_sub_803F6B0(u32 arg) {
    R0 = arg;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
}

/* register form: calls setHalfword200AD06To180_803F500 outside this file, which has no typed C interface yet */
static void call_sub_803F500(void) {
    GUEST_CALL(setHalfword200AD06To180_803F500);
}

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void randomize_extra_toolkit_pointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_cur_navi_stat_boosts_EnterMap(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* register form: calls battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC outside this file, which has no typed C interface yet;
 * it takes the game state in r5 */
static void init_map_state_8000FAC(u32 game_state) {
    R5 = game_state;
    GUEST_CALL(battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC);
}

/* register form: calls navi_updateRealWorldMapFlag_80355EC outside this file, which has no typed C interface yet */
static void call_sub_80355EC(void) {
    GUEST_CALL(navi_updateRealWorldMapFlag_80355EC);
}

/* register form: calls gameState_setUnk09_8001172 outside this file, which has no typed C interface yet */
static void call_sub_8001172(u32 arg) {
    R0 = arg;
    GUEST_CALL(gameState_setUnk09_8001172);
}

/* register form: calls triggerSomeUpdateForInternetOrRealWorld_8033948 outside this file, which has no typed C interface yet */
static void trigger_update_for_internet_or_real_world(void) {
    GUEST_CALL(triggerSomeUpdateForInternetOrRealWorld_8033948);
}

/* register form: calls SetRenderInfoLCDControl outside this file, which has no typed C interface yet */
static void set_render_info_lcd_control(u16 value) {
    R0 = value;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* register form: calls LoadGFXAnimsForMapGroup outside this file, which has no typed C interface yet */
static void load_gfx_anims_for_map_group(u8 map_group, u8 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(LoadGFXAnimsForMapGroup);
}

/* register form: calls map_lookupMapIdByGroupAndNumber_8001708 outside this file, which has no typed C interface yet */
static void map_lookup_map_id_by_group_and_number(u8 map_group, u8 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(map_lookupMapIdByGroupAndNumber_8001708);
}

/* register form: calls map_8034B4C outside this file, which has no typed C interface yet */
static void call_map_8034B4C(u8 map_group, u8 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(map_8034B4C);
}

/* register form: calls EnterMap_RunMapGroupAsmFunction_8030A00 outside this file, which has no typed C interface yet */
static void enter_map_run_map_group(u8 map_group) {
    R0 = map_group;
    GUEST_CALL(EnterMap_RunMapGroupAsmFunction_8030A00);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade_EnterMap(u32 param1, u32 param2) {
    R0 = param1;
    R1 = param2;
    GUEST_CALL(SetScreenFade);
}

/* Body of EnterMap. `toolkit` is the r10 toolkit base the caller provides;
 * the game state pointer is read from it. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
struct EnterMapExit enter_map(u32 entry_r5, u32 entry_r8, u32 entry_r9, u32 entry_r11) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    struct EnterMapExit out;

    /* While a screen fade is running, leave everything alone: the caller sees
     * the callee's registers and flags unchanged. */
    struct FadeCheck_EnterMap fade = check_screen_fade_EnterMap();
    if (fade.fade_active) {
        out.r0 = fade.leftover_r0;
        out.r1 = fade.leftover_r1;
        out.nz_value = 0; /* boolean answer: N clear, Z set */
        return out;
    }

    reset_all_graphics_state();
    run_setup_step_and_clear_work_area();
    call_sub_80027C4_EnterMap();
    initialize_overworld_map_object_structs();
    call_copy_8002668();
    zero_fill_80024A2();
    scenario_init_effect_state();
    zero_fill_8003AB2();
    eventflags_clear_two_halfwords_at_2DE();
    eventflags_clear_range_at_2C8();
    cutscene_force_end_current();
    clear_cutscene_script_pos_if_magic_value_1();
    call_sub_809F90C();

    clear_event_flag_EnterMap(0x1731); /* EVENT_1731 */

    call_sub_803F6B0(0);
    call_sub_803F500();
    randomize_extra_toolkit_pointers();

    /* Re-read the current navi's stat boosts unless EVENT_1741 suppresses it. */
    if (!event_flag_test(0x1741)) {
        reload_cur_navi_stat_boosts_EnterMap();
    }

    GameState *game_state = eToolkit.GameStatePtr;

    init_map_state_8000FAC((uintptr_t)game_state);
    call_sub_80355EC();
    call_sub_8001172(0);

    /* Clear leftover interaction/coordination state from the previous map. */
    game_state->LMessageScriptIndex = 0;
    game_state->CoordInteractionValue = 0;
    game_state->LastInteractionValue = 0;
    game_state->FrameCountdown = 0;

    /* Drop all the temporary mode flags a cutscene/battle may have left set. */
    clear_event_flag_EnterMap(0x1719); /* EVENT_1719 */
    clear_event_flag_EnterMap(0x1701); /* EVENT_NPC_OBJECTS_DISABLED */
    clear_event_flag_EnterMap(0x1702); /* EVENT_NON_NPC_ANIMATION_LOCKED */
    clear_event_flag_EnterMap(0x1700); /* EVENT_1700 */
    clear_event_flag_EnterMap(0x1707); /* EVENT_PET_DISABLED */
    clear_event_flag_EnterMap(0x1739); /* EVENT_1739 */
    clear_event_flag_EnterMap(0x1732); /* EVENT_1732 */
    clear_event_flag_EnterMap(0x01BB); /* EVENT_1BB */

    trigger_update_for_internet_or_real_world();
    set_render_info_lcd_control(0x1740);

    /* Load the destination map's graphics and per-map tables. The group/number
     * bytes are re-read before each call, as the original does. */
    u8 map_group = game_state->MapGroup;
    u8 map_number = game_state->MapNumber;
    load_gfx_anims_for_map_group(map_group, map_number);

    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    map_lookup_map_id_by_group_and_number(map_group, map_number);

    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    call_map_8034B4C(map_group, map_number);

    map_group = game_state->MapGroup;
    enter_map_run_map_group(map_group);

    /* Leaving a map ends SlipRun mode and its follow-up flags. */
    clear_event_flag_EnterMap(0x173D); /* EVENT_IN_SLIPRUN_STATE */
    clear_event_flag_EnterMap(0x173E); /* EVENT_173E */
    clear_event_flag_EnterMap(0x173F); /* EVENT_173F */

    /* Start the fade-in from the parameters the caller stored, then reset them
     * for the next transition. */
    set_screen_fade_EnterMap(game_state->EnterMapFadeType, game_state->EnterMapFadeParam2);

    game_state->EnterMapFadeType = 8;
    game_state->EnterMapFadeParam2 = 0x10;

    /* Clear the warp-state byte. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    warp->WarpState = 0;

    /* Hand control to the on-map update subsystem (gamestate_OnMapUpdate). */
    game_state->SubsystemIndex = 4;

    out.r0 = 4;
    out.r1 = 0;
    out.nz_value = 4;
    return out;
}

/* EnterMap(r10 = toolkit) -> r0 = 4, r1 = 0, r5 = game state, flags from `movs r0, #4`.
 * r2/r3 and r4–r12 are whatever the last callee left behind, which the guest
 * calls already placed in the registers, so the adapter leaves them alone. */
Next EnterMap(void) {
    struct EnterMapExit out = enter_map(R5, R8, R9, R11);
    R0 = out.r0;
    R1 = out.r1;
    SET_FLAGS_NZ(out.nz_value);
    RETURN_TO_CALLER();
}

/* ── gamestate_OnMapUpdate_8005268 ── */
/* register form: calls clearCutsceneScriptPosIfMagicValue0x1_8036F24 outside this file, which has no typed C interface yet */
static void call_clearCutsceneScriptPos(void) {
    GUEST_CALL(clearCutsceneScriptPosIfMagicValue0x1_8036F24);
}

/* register form: calls cutscene_8034BB8 outside this file, which has no typed C interface yet */
static void call_cutsceneUpdate(void) {
    GUEST_CALL(cutscene_8034BB8);
}

/* register form: calls ZeroFillObjectInteractionAreas_800378C outside this file, which has no typed C interface yet */
static void call_zeroFillInteractionAreas(void) {
    GUEST_CALL(ZeroFillObjectInteractionAreas_800378C);
}

/* register form: calls TryUpdateEachOWPlayerObject_8003BA2 outside this file, which has no typed C interface yet */
static void call_updatePlayerObjects(void) {
    GUEST_CALL(TryUpdateEachOWPlayerObject_8003BA2);
}

/* register form: calls TryUpdateEachOverworldNPCObject_800461E outside this file, which has no typed C interface yet */
static void call_updateNpcObjects(void) {
    GUEST_CALL(TryUpdateEachOverworldNPCObject_800461E);
}

/* register form: calls TryUpdateEachOverworldMapObject_80048D2 outside this file, which has no typed C interface yet */
static void call_updateMapObjects(void) {
    GUEST_CALL(TryUpdateEachOverworldMapObject_80048D2);
}

/* register form: calls npc_checkProximityDiamond_809F942 outside this file, which has no typed C interface yet */
static void call_sub_809F942(void) {
    GUEST_CALL(npc_checkProximityDiamond_809F942);
}

/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_eventDispatch(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls checkOWObjectInteractions_80037f4 outside this file, which has no typed C interface yet */
static void call_checkObjectInteractions(void) {
    GUEST_CALL(checkOWObjectInteractions_80037f4);
}

/* register form: calls camera_802FFF4 outside this file, which has no typed C interface yet */
static void call_updateCamera(void) {
    GUEST_CALL(camera_802FFF4);
}

/* register form: calls scrollBGTileMapToCamera_8030580 outside this file, which has no typed C interface yet */
static void call_scrollBGTileMap(void) {
    GUEST_CALL(scrollBGTileMapToCamera_8030580);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npcDrawSprites(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934_gamestate_OnMapUpdate_8005268(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_runArmedCallback(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls owMap_checkWarpTrigger_80058D0 outside this file, which has no typed C interface yet */
static void call_sub_80058D0(void) {
    GUEST_CALL(owMap_checkWarpTrigger_80058D0);
}

/* register form: calls checkThenStartBattle_8005A8C outside this file, which has no typed C interface yet */
static void call_checkThenStartBattle(void) {
    GUEST_CALL(checkThenStartBattle_8005A8C);
}

/* register form: calls nullsub_8005B6A outside this file, which has no typed C interface yet */
static void call_nullsub_8005B6A(void) {
    GUEST_CALL(nullsub_8005B6A);
}

/* register form: calls gamestate_openPetMenuOnStartPress_8005AF4 outside this file, which has no typed C interface yet */
static void call_sub_8005AF4(void) {
    GUEST_CALL(gamestate_openPetMenuOnStartPress_8005AF4);
}

/* Per-frame overworld map update: cutscene, object movement, interactions,
 * camera, tile scroll, sprite drawing, events, and battle check. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void map_update_body(GameState *game_state, u32 entry_r4, u32 entry_r6, u32 entry_r7, u32 entry_r8, u32 entry_r9,
                     u32 entry_r11) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    /* Clear any pending cutscene scripting position marker */
    call_clearCutsceneScriptPos();

    /* Advance active cutscene state machine */
    call_cutsceneUpdate();

    /* Reset coordinate-interaction flag for this frame */
    game_state->CoordInteractionValue = 0;

    /* Wipe interaction areas (collision zones around objects) */
    call_zeroFillInteractionAreas();

    /* Update player, NPC, and map object positions/animation */
    call_updatePlayerObjects();
    call_updateNpcObjects();
    call_updateMapObjects();

    /* Miscellaneous state poll */
    call_sub_809F942();

    /* Process dispatched events */
    call_eventDispatch();

    /* Per-object update passes */
    call_sub_80039AA_gamestate_OnMapUpdate_8005268();
    call_sub_8003AFA_gamestate_OnMapUpdate_8005268();

    /* Check whether the player touched an interactive object */
    call_checkObjectInteractions();

    /* Update camera position toward the player */
    call_updateCamera();

    /* Scroll the BG tile map to match the camera */
    call_scrollBGTileMap();

    /* Additional overworld subsystems */
    call_sub_80027B4_gamestate_OnMapUpdate_8005268();
    call_sub_800286C_gamestate_OnMapUpdate_8005268();
    call_sub_8003BF4_gamestate_OnMapUpdate_8005268();
    call_sub_8003E98_gamestate_OnMapUpdate_8005268();

    /* Render NPC sprites into OAM */
    call_npcDrawSprites();

    /* Further sprite/object drawing passes */
    call_sub_8004298_gamestate_OnMapUpdate_8005268();
    call_sub_8004590_gamestate_OnMapUpdate_8005268();
    call_sub_8004934_gamestate_OnMapUpdate_8005268();

    /* Fire any armed event callback for this frame */
    call_runArmedCallback();

    /* Miscellaneous map-state update */
    call_sub_80058D0();

    /* Random encounter check → possibly start a battle */
    call_checkThenStartBattle();

    /* Stub (placeholder for a future feature) */
    call_nullsub_8005B6A();

    /* Final per-frame housekeeping */
    call_sub_8005AF4();
}

/* gamestate_OnMapUpdate_8005268(r5 = GameState*) */
Next gamestate_OnMapUpdate_8005268(void) {
    map_update_body(G(GameState, R5), R4, R6, R7, R8, R9, R11);
    RETURN_TO_CALLER();
}

/* ── battle_init_80052D8 ── */
/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_dispatch_80339CC(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npc_drawSprites_800467C(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_event_runArmedCallback_80024AE(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls tickCountdownGate_803F530 outside this file, which has no typed C interface yet.
 * Returns true when the countdown has finished (Z set). */
static bool tick_countdown_gate_done(void) {
    GUEST_CALL(tickCountdownGate_803F530);
    return ZERO_FLAG();
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet.
 * Returns true while a screen fade is in progress (Z clear). */
static bool is_screen_fade_active_battle_init_80052D8(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();
}

/* register form: calls endBattleAndEnterMap_800531C outside this file, which has no typed C interface yet */
static void call_sub_800531C(void) {
    GUEST_CALL(endBattleAndEnterMap_800531C);
}

/* Battle scene init: runs the per-frame dispatch and the various sub-systems, then, once the
 * start countdown has finished and the screen fade is still in progress, hands control to the
 * battle main loop (endBattleAndEnterMap_800531C). */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void do_battle_init(u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    call_dispatch_80339CC();
    call_sub_80039AA();
    call_sub_8003AFA();
    call_sub_80027B4();
    call_sub_800286C();
    call_sub_8003BF4();
    call_sub_8003E98();
    call_npc_drawSprites_800467C();
    call_sub_8004298();
    call_sub_8004590();
    call_sub_8004934();
    call_event_runArmedCallback_80024AE();

    if (tick_countdown_gate_done() && is_screen_fade_active_battle_init_80052D8()) {
        call_sub_800531C();
    }
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
}

Next battle_init_80052D8(void) {
    do_battle_init(R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── endBattleAndEnterMap_800531C ── */
/* Object type bits freed at the end of a battle (the battle object types). */
#define BATTLE_OBJECT_TYPE_MASK 0x21

/* Subsystem index of the map entry handler that cbGameState_80050EC triggers. */
#define SUBSYSTEM_MAP_ENTRY 0xC

/* Number of bytes filled from the start of the logo screen state at the end of a battle. */
#define LOGO_SCREEN_FILL_SIZE 0x2180

u32 hide_chatbox_visible(void);
u32 free_object_types(u32 type_mask);
NpcResetResult clear_overworld_npc_active_words(void);
void zero_fill_struct200a6a0(void);
EffectInitFlags init_effect_state_with_flags(bool carry, bool overflow);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
void init_battle_structs_and_vram(BattleSettingsRecord *settings);
void word_fill_WordFill(u32 dest, u32 size, u32 value);

/* Free every active object of the types in the mask. */
void free_objects_of_type(u32 typeBits) {
    free_object_types(typeBits);
}

/* End-of-battle teardown: hide the chatbox and free all battle objects, reset the
 * misc state blocks, then switch the game state to the map entry subsystem
 * (the handler cbGameState_80050EC waits for battle main to end and then
 * triggers the map entry), rebuild the battle structures/VRAM one last time,
 * and fill the logo screen state buffer with all ones. */
static void finish_battle_and_enter_map(void) {
    hide_chatbox_visible();
    free_objects_of_type(BATTLE_OBJECT_TYPE_MASK);
    clear_overworld_npc_active_words();
    zero_fill_struct200a6a0();

    /* the condition flags these two hand on are not used after the teardown */
    EffectInitFlags effectFlags = init_effect_state_with_flags(false, false);
    init_work_area(effectFlags.carry, effectFlags.overflow);

    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();

    GameState *gameState = eToolkit.GameStatePtr;

    /* queue the enter-map transition */
    gameState->SubsystemIndex = SUBSYSTEM_MAP_ENTRY;

    init_battle_structs_and_vram((BattleSettingsRecord *)gameState->CurBattleDataPtr);

    word_fill_WordFill(A_eLogoScreenState, LOGO_SCREEN_FILL_SIZE, ~0u);
}

Next endBattleAndEnterMap_800531C(void) {
    u32 return_address = LR;
    finish_battle_and_enter_map();
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap ── */
BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7);

/* HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap: 08005360-0800536E THUMB
 *   inputs:  r2 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 r6 r7 lr
 *   preserved: r4 r5 */

/* Runs one battle tick. While the tick reports a nonzero value the battle is
 * still going and nothing changes. On zero (battle over), sets the GameState
 * subsystem index to 0 so the game moves to the EnterMap subsystem next.
 * The battle_arg values are only carried through to the battle tick. */
void run_battle_step_and_maybe_enter_map(u32 battle_arg_2, u32 battle_arg_4, GameState *game_state, u32 battle_arg_6,
                                         u32 battle_arg_7, u32 battle_arg_8, u32 battle_arg_9, u32 battle_arg_11,
                                         u32 battle_arg_12) {
    BattleMainResult battle_step = battle_main((uintptr_t)game_state, battle_arg_8, battle_arg_9, battle_arg_11,
                                               battle_arg_12, battle_arg_2, battle_arg_4, battle_arg_6, battle_arg_7);
    if (battle_step.pauseFlag != 0) {
        return;
    }
    game_state->SubsystemIndex = 0; /* subsystem: enter map */
}

/* Thin adapter: the battle tick can leave the two preserved registers changed,
 * so they are held across the call. */
Next HandlesBattleMainUntilEndOfBattleThenTriggersEnterMap(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    run_battle_step_and_maybe_enter_map(R2, R4, G(GameState, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── overworld_owMap_renderAndTickSubsystems_800536E ── */
/* Sound ids for the early warp cue, selected by the GameState byte at +5
 * (ROM table hword_80053E0: 0xE7, 0xEC). */
static const u16 warp_entry_cues[2] = {0xE7, 0xEC};

/* register form: calls the overworld per-frame update/draw routines
 * (dispatch_80339CC, scenario_runEffectStateJumptable_80039AA, object_dispatchByType_8003AFA, sprite_setRenderFlushState_80027B4, sprite_resetPaletteCount_800286C,
 * owMapObject_renderAll_8003BF4, scene_perFrame_paletteGroupRecordInit_8003E98, npc_drawSprites_800467C, sprite_finalizeBattleSpriteGroupQueue_8004298,
 * sprite_finishGroup_8004590, owMapObject_queueSprites_8004934, event_runArmedCallback_80024AE) outside this
 * file, which have no typed C interface yet */
static void run_overworld_updates(void) {
    GUEST_CALL(dispatch_80339CC);
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    GUEST_CALL(object_dispatchByType_8003AFA);
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
    GUEST_CALL(sprite_resetPaletteCount_800286C);
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
    GUEST_CALL(npc_drawSprites_800467C);
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
    GUEST_CALL(sprite_finishGroup_8004590);
    GUEST_CALL(owMapObject_queueSprites_8004934);
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG(); /* answers in Z: set when no fade is running */
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect_sub_800536E(u32 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void run_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls map_triggerEnterMapOnWarp_8005C04 outside this file, which has no typed C interface yet */
static void map_trigger_enter_on_warp(void) {
    GUEST_CALL(map_triggerEnterMapOnWarp_8005C04);
}

/* GameState::Tick (self in r5): run every overworld subsystem's frame update,
 * then, while a screen fade is running, step the warp countdown in
 * oGameState_FrameCountdown — play cue sounds at fixed steps and, once it expires,
 * finish the warp via the chatbox and the map's on-warp-enter event. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void game_state_tick_inner(GameState *self, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    run_overworld_updates();

    if (!screen_fade_active()) {
        return;
    }

    s32 countdown = self->FrameCountdown - 1;
    if (countdown < 0) {
        /* Timer ran out (field is still 0 on disk): complete the map warp. */
        run_chatbox_8040818();
        map_trigger_enter_on_warp();
        return;
    }
    self->FrameCountdown = countdown;

    if (countdown == 0x29) {
        play_sound_effect_sub_800536E(0x171); /* late warp cue */
    } else if (countdown == 0x9E) {
        u32 variant = self->MapNumber; /* GameState byte at +5 picks the cue */
        if (variant <= 1) {
            play_sound_effect_sub_800536E(warp_entry_cues[variant]);
        }
    }
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void game_state_tick(GameState *self, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    game_state_tick_inner(self, entry_r4, entry_r6, entry_r7);
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
}

/* overworld_owMap_renderAndTickSubsystems_800536E(r5 = self) -> r8..r12 (left by the callees) */
Next overworld_owMap_renderAndTickSubsystems_800536E(void) {
    game_state_tick(G(GameState, R5), R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── scene_nextOrUpdate_80053E4 ── */
hp_draw_regs run_pet_menu_scene(u32 easeDirection, u32 hudValue);
void dispatch_scenario_effect_scenario_runEffectStateJumptable_80039AA(void);
void dispatch_object_by_type(void);
void sprite_set_render_flush_state(void);
void sprite_resetPaletteCount(void);
void update_overworld_player_sprites(void);
void init_frame_palette_group_record(void);
void draw_npc_sprites(void);
void finalize_battle_sprite_group_queue(void);
void finish_sprite_group(void);
void queue_overworld_map_object_sprites(void);
void run_armed_event_callback(void);
u32 screen_fade_active_flag(void);
u32 hide_chatbox_visible(void);
u32 free_object_types(u32 type_mask);
void clear_work_buffer_clearWorkBuffer_2011A40_80341AA(void);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
void init_battle_fade_gfx_state(void);
void zero_fill_struct200a6a0(void);
EffectInitFlags init_effect_state_with_flags(bool carry, bool overflow);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);

enum {
    SCENE_CHANGE_FREE_TYPE_MASK = 0x25, /* object types freed when the scene changes */
    MAIN_STEP_NEXT_SCENE = 8,           /* main jump table step that follows the reset */
    NEXT_SCENE_LCD_CONTROL = 0x40       /* display control for the new scene: 1D sprite mapping */
};

/* Per-frame scene update for the GameState dispatch table.
 * Runs NPC/sprite/event updates each frame; if a screen fade is active it
 * returns early. Otherwise it performs a full scene-transition reset:
 * frees objects, clears work buffers, sets the main jump table to step 8,
 * resets graphics, and configures the LCD for the next scene.
 *
 * Returns the game state it was given on the fade-active path, or the
 * toolkit's game state pointer on the reset path.
 * pet_menu_scene_value is set from the last dispatch_pet_menu_scene call; it stays as it is when there is none. */
static GameState *scene_update(GameState *game_state, u32 *pet_menu_scene_value) {
    /* Per-frame updates: dispatch, NPC AI, sprites, events */
    *pet_menu_scene_value = run_pet_menu_scene(0, *pet_menu_scene_value).digit_printed;
    dispatch_scenario_effect_scenario_runEffectStateJumptable_80039AA();
    dispatch_object_by_type();
    sprite_set_render_flush_state();
    sprite_resetPaletteCount();
    update_overworld_player_sprites();
    init_frame_palette_group_record();
    draw_npc_sprites();
    finalize_battle_sprite_group_queue();
    finish_sprite_group();
    queue_overworld_map_object_sprites();
    run_armed_event_callback();

    if (screen_fade_active_flag() == 1) {
        return game_state;
    }

    /* Scene transition: clear the old scene and prepare the next */
    hide_chatbox_visible();
    free_object_types(SCENE_CHANGE_FREE_TYPE_MASK);
    clear_work_buffer_clearWorkBuffer_2011A40_80341AA();

    *eToolkit.MainJumptableIndexPtr = MAIN_STEP_NEXT_SCENE;

    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    init_battle_fade_gfx_state();
    zero_fill_struct200a6a0();
    EffectInitFlags effect_flags = init_effect_state_with_flags(false, false);
    init_work_area(effect_flags.carry, effect_flags.overflow);
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();

    /* Configure LCD rendering for the new scene */
    set_render_info_lcd_control_SetRenderInfoLCDControl(NEXT_SCENE_LCD_CONTROL);

    return eToolkit.GameStatePtr;
}

/* scene_nextOrUpdate_80053E4(r5 = gamestate, r10 = toolkit) -> r5 */
Next scene_nextOrUpdate_80053E4(void) {
    u32 keep_r4 = R4, keep_r6 = R6, keep_lr = LR;
    GameState *state = scene_update(G(GameState, R5), &R8);
    R5 = (uintptr_t)state;
    R4 = keep_r4, R6 = keep_r6, LR = keep_lr;
    RETURN_TO_CALLER();
}

/* ── pet_menuUpdateAndHandleExit_8005462 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_map_name_sequence(void);
/* generated wrapper: mapName_runSequence_811EC50 calls its typed function run_map_name_sequence directly (C values, no guest registers) */
static inline void call_mapName_runSequence_811EC50(void) {
    run_map_name_sequence();
}

void dispatch_pet_menu_scene(void);
/* generated wrapper: dispatch_80339CC calls its typed function dispatch_pet_menu_scene directly (C values, no guest registers) */
static inline void call_dispatch_80339CC_pet_menuUpdateAndHandleExit_8005462(void) {
    dispatch_pet_menu_scene();
}

void dispatch_scenario_effect_scenario_runEffectStateJumptable_80039AA(void);

void dispatch_object_by_type(void);

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_pet_menuUpdateAndHandleExit_8005462(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_pet_menuUpdateAndHandleExit_8005462(void) {
    sprite_resetPaletteCount();
}

void update_overworld_player_sprites(void);

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_menuUpdateAndHandleExit_8005462(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_pet_menuUpdateAndHandleExit_8005462(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_menuUpdateAndHandleExit_8005462(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_pet_menuUpdateAndHandleExit_8005462(void) {
    finish_sprite_group();
}

void queue_overworld_map_object_sprites(void);

void run_armed_event_callback(void);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_pet_menuUpdateAndHandleExit_8005462(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_pet_menuUpdateAndHandleExit_8005462(void) {
    copy_init_data_blocks();
}

u32 zero_fill_toolkit_buffer(void);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e2009740(void) {
    zero_fill_toolkit_buffer();
}

void zero_fill_unk200f3a0_block(void);
/* generated wrapper: zeroFill_e200F3A0 calls its typed function zero_fill_unk200f3a0_block directly (C values, no guest registers) */
static inline void call_zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block();
}

void prepare_menu_on_return(void);

u32 reset_game_and_goto_main_state(void);

call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_pet_menuUpdateAndHandleExit_8005462(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_menuUpdateAndHandleExit_8005462(void) {
    hide_chatbox_visible();
}

u32 pet_menu_frame(void);

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_pet_menuUpdateAndHandleExit_8005462(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void clear_owplayer_state_bytes(void);
/* generated wrapper: owPlayer_ClearStateBytes_D_E_F_809E04C calls its typed function clear_owplayer_state_bytes directly (C values, no guest registers) */
static inline void call_owPlayer_ClearStateBytes_D_E_F_809E04C(void) {
    clear_owplayer_state_bytes();
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_pet_menuUpdateAndHandleExit_8005462(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

enum {
    PETMENU_STATE_CLOSING = 4, /* menu is closing: fade out, then go back to the overworld */
    PETMENU_STATE_EXIT = 8,    /* menu is done: hand control back to the game state */
    GAMESTATE_MODE_OVERWORLD = 4,
    CLOSING_FADE_INDEX = 0xC, /* screen fade started while the menu closes */
    CLOSING_FADE_SPEED = 0x10,
    MENU_EXIT_GFX_ANIM = 0x11 /* graphics animation stopped when the menu is left */
};

/* ClearEventFlagFromImmediate takes the flag split into a high byte and a low byte */
static void clear_event_flag_pet_menuUpdateAndHandleExit_8005462(u32 flag) {
    call_ClearEventFlagFromImmediate_pet_menuUpdateAndHandleExit_8005462(flag >> 8, flag & 0xFF);
}

/* One frame of the PET menu: run the menu, update and draw the world behind it,
 * then deal with the menu closing or exiting. */
void pet_menu_update_and_handle_exit(GameState *game_state, u32 reset_context) {
    /* On the menu's first frame, start the map name sequence */
    if (byte_200DF28 == 0) {
        byte_200DF28 = 1;
        call_mapName_runSequence_811EC50();
    }

    /* Update the scene and objects, then queue the sprites to draw */
    call_dispatch_80339CC_pet_menuUpdateAndHandleExit_8005462();
    dispatch_scenario_effect_scenario_runEffectStateJumptable_80039AA();
    dispatch_object_by_type();
    call_sprite_setRenderFlushState_80027B4_pet_menuUpdateAndHandleExit_8005462();
    call_sprite_resetPaletteCount_800286C_pet_menuUpdateAndHandleExit_8005462();
    update_overworld_player_sprites();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_menuUpdateAndHandleExit_8005462();
    call_npc_drawSprites_800467C_pet_menuUpdateAndHandleExit_8005462();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_menuUpdateAndHandleExit_8005462();
    call_sprite_finishGroup_8004590_pet_menuUpdateAndHandleExit_8005462();
    queue_overworld_map_object_sprites();
    run_armed_event_callback();

    /* Closing and the screen fade has finished: reset and leave */
    if (byte_200DF21 == PETMENU_STATE_CLOSING && !call_IsScreenFadeActive_pet_menuUpdateAndHandleExit_8005462()) {
        call_copyMemory_8001850_pet_menuUpdateAndHandleExit_8005462();
        call_zeroFill_e2009740();
        call_zeroFill_e200F3A0();
        prepare_menu_on_return();
        reset_game_and_goto_main_state();
        call_TerminateGFXAnim(MENU_EXIT_GFX_ANIM);
        call_battle_resetEStructRecords_8046664_pet_menuUpdateAndHandleExit_8005462();
        call_chatbox_8040818_pet_menuUpdateAndHandleExit_8005462();
        return;
    }

    /* Run the menu itself */
    pet_menu_frame();

    if (byte_200DF21 == PETMENU_STATE_CLOSING) {
        call_SetScreenFade_pet_menuUpdateAndHandleExit_8005462(CLOSING_FADE_INDEX, CLOSING_FADE_SPEED);
        return;
    }
    if (byte_200DF21 != PETMENU_STATE_EXIT) {
        return;
    }

    /* Exit to the overworld */
    game_state->SubsystemIndex = GAMESTATE_MODE_OVERWORLD;
    game_state->CoordInteractionValue = 0;
    call_owPlayer_ClearStateBytes_D_E_F_809E04C();
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(EVENT_742);
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(EVENT_743);
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(EVENT_962);
    clear_event_flag_pet_menuUpdateAndHandleExit_8005462(EVENT_963);
}

/* pet_menuUpdateAndHandleExit_8005462(r5 = game state); r8-r12 are left as the callees set them.
 * r5 and r7 are preserved across the callees. */
Next pet_menuUpdateAndHandleExit_8005462(void) {
    u32 game_state = R5;
    u32 saved_r7 = R7;
    pet_menu_update_and_handle_exit(G(GameState, R5), R4);
    R5 = game_state;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── mainState_resetGameAndGoto28_8005524 ── */
u32 free_object_types(u32 type_mask);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
void init_battle_fade_gfx_state(void);
void zero_fill_struct200a6a0(void);
void init_effect_state(void);
void init_struct_2001010(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
NpcResetResult clear_overworld_npc_active_words(void);
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);

enum {
    OBJECT_TYPES_TO_FREE = 0x21,
    MAIN_STATE_AFTER_RESET = 0x28 /* main jumptable index of the state the game moves to */
};

/* Reset the object, graphics, scenario and effect state, then go to MAIN_STATE_AFTER_RESET.
 * Returns that state. */
u32 reset_game_and_goto_main_state(void) {
    free_object_types(OBJECT_TYPES_TO_FREE);
    clear_overworld_npc_active_words();
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    init_battle_fade_gfx_state();
    zero_fill_struct200a6a0();
    init_effect_state();
    init_struct_2001010();
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();

    *eToolkit.MainJumptableIndexPtr = MAIN_STATE_AFTER_RESET;
    return MAIN_STATE_AFTER_RESET;
}

Next mainState_resetGameAndGoto28_8005524(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_game_and_goto_main_state();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── gameState_runFrameAndTeardownOnFadeEnd_800555A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_sub_800555A;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_sub_800555A call_dispatch_80339CC_sub_800555A(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A
call_scenario_runEffectStateJumptable_80039AA_sub_800555A(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline void call_object_dispatchByType_8003AFA_sub_800555A(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_sub_800555A(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_sub_800555A(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_sub_800555A;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_sub_800555A call_owMapObject_renderAll_8003BF4_sub_800555A(
    void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_sub_800555A){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_sub_800555A(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_sub_800555A(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_sub_800555A(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_sub_800555A(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_sub_800555A;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_sub_800555A
call_owMapObject_queueSprites_8004934_sub_800555A(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_sub_800555A){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_sub_800555A;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_sub_800555A call_event_runArmedCallback_80024AE_sub_800555A(
    u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_sub_800555A){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_800555A(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r5;
} call_chatbox_8040818_result_sub_800555A;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_800555A call_chatbox_8040818_sub_800555A(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_800555A){R5};
}

typedef struct {
    u32 r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A call_FreeAllObjectsOfSpecifiedTypes_sub_800555A(
    u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A){R8, R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_sub_800555A(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_sub_800555A(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_sub_800555A(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_sub_800555A(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_sub_800555A(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_sub_800555A(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_sub_800555A(void) {
    init_struct_2001010();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_sub_800555A;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_sub_800555A call_RandomizeExtraToolkitPointers_sub_800555A(
    void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_sub_800555A){R1, R2, R4,           R5,
                                                                   R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline void call_reloadCurNaviStatBoosts_813c3ac_sub_800555A(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11,
                                                                    u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Main jumptable state entered once the overworld has been torn down. */
#define MAIN_STATE_AFTER_TEARDOWN 0x24
/* Argument to FreeAllObjectsOfSpecifiedTypes: which object types to free. */
#define TEARDOWN_OBJECT_TYPES 0x21

/* One frame of this game state: run the scenario, objects and sprite drawing.
 * While IsScreenFadeActive leaves Z clear, also free the scene and switch the
 * main jumptable to its next state. r8-r12 are left as the callees leave them. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void update_frame_and_teardown_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                            u32 entry_r11, u32 entry_r12) {
    call_dispatch_80339CC_sub_800555A();
    call_scenario_runEffectStateJumptable_80039AA_result_sub_800555A scenario =
        call_scenario_runEffectStateJumptable_80039AA_sub_800555A();
    call_object_dispatchByType_8003AFA_sub_800555A(scenario.r4, scenario.r6);

    /* Build this frame's sprites. */
    call_sprite_setRenderFlushState_80027B4_sub_800555A();
    call_sprite_resetPaletteCount_800286C_sub_800555A();
    call_owMapObject_renderAll_8003BF4_sub_800555A();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_sub_800555A();
    call_npc_drawSprites_800467C_sub_800555A();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_sub_800555A();
    call_sprite_finishGroup_8004590_sub_800555A();
    call_owMapObject_queueSprites_8004934_result_sub_800555A queued =
        call_owMapObject_queueSprites_8004934_sub_800555A();

    call_event_runArmedCallback_80024AE_result_sub_800555A event =
        call_event_runArmedCallback_80024AE_sub_800555A(queued.r4, queued.r6, queued.r7);

    if (call_IsScreenFadeActive_sub_800555A()) {
        return;
    }

    /* Tear down the scene and reset its systems. */
    call_chatbox_8040818_result_sub_800555A chatbox = call_chatbox_8040818_sub_800555A();
    call_FreeAllObjectsOfSpecifiedTypes_result_sub_800555A freed = call_FreeAllObjectsOfSpecifiedTypes_sub_800555A(
        TEARDOWN_OBJECT_TYPES, event.r4, chatbox.r5, event.r6, event.r7);
    call_npc_clearOverworldNpcStateWord_8004702_sub_800555A();
    call_resetAllGraphicsState_8005F40_sub_800555A();
    call_runSetupStepAndClearWorkArea_8005F6C_sub_800555A();
    call_sprite_initBattleFadeGfxState_80027C4_sub_800555A();
    call_zeroFill_80024A2_sub_800555A();
    call_scenario_initEffectState_8003962_sub_800555A();
    call_zeroFill_8003AB2_sub_800555A();
    call_RandomizeExtraToolkitPointers_result_sub_800555A randomized = call_RandomizeExtraToolkitPointers_sub_800555A();
    call_reloadCurNaviStatBoosts_813c3ac_sub_800555A(randomized.r4, randomized.r5, randomized.r6, randomized.r7,
                                                     freed.r9, freed.r11, freed.r12);

    ST8((u32)(uintptr_t)eToolkit.MainJumptableIndexPtr, MAIN_STATE_AFTER_TEARDOWN);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_frame_and_teardown(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                               u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    update_frame_and_teardown_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

Next gameState_runFrameAndTeardownOnFadeEnd_800555A(void) {
    update_frame_and_teardown(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── gamestate_runOverworldSceneStep_80055CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE
call_dispatch_80339CC_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_gamestate_runOverworldSceneStep_80055CE){R4, R5,  R6,  R7, R8,
                                                                                  R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE
call_scenario_runEffectStateJumptable_80039AA_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE){
        R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline void call_object_dispatchByType_8003AFA_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_gamestate_runOverworldSceneStep_80055CE(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_gamestate_runOverworldSceneStep_80055CE(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE
call_owMapObject_renderAll_8003BF4_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_gamestate_runOverworldSceneStep_80055CE){R4, R5,  R6,  R7, R8,
                                                                                               R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_gamestate_runOverworldSceneStep_80055CE(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_gamestate_runOverworldSceneStep_80055CE(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_gamestate_runOverworldSceneStep_80055CE(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_gamestate_runOverworldSceneStep_80055CE(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE;
void queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE
call_owMapObject_queueSprites_8004934_gamestate_runOverworldSceneStep_80055CE(void) {
    queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE){
        R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE
call_event_runArmedCallback_80024AE_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE){R2, R4, R5,  R6,  R7,
                                                                                                R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gamestate_runOverworldSceneStep_80055CE(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r5;
} call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE
call_chatbox_8040818_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE){R5};
}

typedef struct {
    u32 r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE
call_FreeAllObjectsOfSpecifiedTypes_gamestate_runOverworldSceneStep_80055CE(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE){R8, R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_gamestate_runOverworldSceneStep_80055CE(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_gamestate_runOverworldSceneStep_80055CE(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_gamestate_runOverworldSceneStep_80055CE(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_gamestate_runOverworldSceneStep_80055CE(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_gamestate_runOverworldSceneStep_80055CE(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_gamestate_runOverworldSceneStep_80055CE(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_gamestate_runOverworldSceneStep_80055CE(void) {
    init_struct_2001010();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE
call_RandomizeExtraToolkitPointers_gamestate_runOverworldSceneStep_80055CE(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE
call_reloadCurNaviStatBoosts_813c3ac_gamestate_runOverworldSceneStep_80055CE(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9,
                                                                             u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE){
        R2, R3, R4, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Overworld scene step: run the per-frame update and draw chain, then, unless the
 * screen-fade check sets Z (beq locret), reset the scene and set the main
 * jumptable state to 0x44. Returns the r8..r12 the original leaves behind. */

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static OverworldStepRegs overworld_scene_step_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7,
                                                    u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    OverworldStepRegs out;
    call_scenario_runEffectStateJumptable_80039AA_result_gamestate_runOverworldSceneStep_80055CE scenario;
    call_owMapObject_queueSprites_8004934_result_gamestate_runOverworldSceneStep_80055CE queued;
    call_event_runArmedCallback_80024AE_result_gamestate_runOverworldSceneStep_80055CE armed;
    call_chatbox_8040818_result_gamestate_runOverworldSceneStep_80055CE chatbox;
    call_FreeAllObjectsOfSpecifiedTypes_result_gamestate_runOverworldSceneStep_80055CE freed;
    call_RandomizeExtraToolkitPointers_result_gamestate_runOverworldSceneStep_80055CE extra;
    call_reloadCurNaviStatBoosts_813c3ac_result_gamestate_runOverworldSceneStep_80055CE reloaded;
    Toolkit *toolkit;

    /* Per-frame update and draw chain. */
    call_dispatch_80339CC_gamestate_runOverworldSceneStep_80055CE();
    scenario = call_scenario_runEffectStateJumptable_80039AA_gamestate_runOverworldSceneStep_80055CE();
    call_object_dispatchByType_8003AFA_gamestate_runOverworldSceneStep_80055CE(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_resetPaletteCount_800286C_gamestate_runOverworldSceneStep_80055CE();
    call_owMapObject_renderAll_8003BF4_gamestate_runOverworldSceneStep_80055CE();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_gamestate_runOverworldSceneStep_80055CE();
    call_npc_drawSprites_800467C_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_finishGroup_8004590_gamestate_runOverworldSceneStep_80055CE();
    queued = call_owMapObject_queueSprites_8004934_gamestate_runOverworldSceneStep_80055CE();
    armed =
        call_event_runArmedCallback_80024AE_gamestate_runOverworldSceneStep_80055CE(queued.r4, queued.r6, queued.r7);

    /* Skip the scene reset when the fade check sets Z. */
    if (call_IsScreenFadeActive_gamestate_runOverworldSceneStep_80055CE()) {
        out.r8 = armed.r8;
        out.r9 = armed.r9;
        out.r10 = armed.r10;
        out.r11 = armed.r11;
        out.r12 = armed.r12;
        return out;
    }

    /* Scene reset. */
    chatbox = call_chatbox_8040818_gamestate_runOverworldSceneStep_80055CE();
    freed = call_FreeAllObjectsOfSpecifiedTypes_gamestate_runOverworldSceneStep_80055CE(0x21, armed.r4, chatbox.r5,
                                                                                        armed.r6, armed.r7);
    call_npc_clearOverworldNpcStateWord_8004702_gamestate_runOverworldSceneStep_80055CE();
    call_resetAllGraphicsState_8005F40_gamestate_runOverworldSceneStep_80055CE();
    call_runSetupStepAndClearWorkArea_8005F6C_gamestate_runOverworldSceneStep_80055CE();
    call_sprite_initBattleFadeGfxState_80027C4_gamestate_runOverworldSceneStep_80055CE();
    call_zeroFill_80024A2_gamestate_runOverworldSceneStep_80055CE();
    call_scenario_initEffectState_8003962_gamestate_runOverworldSceneStep_80055CE();
    call_zeroFill_8003AB2_gamestate_runOverworldSceneStep_80055CE();
    extra = call_RandomizeExtraToolkitPointers_gamestate_runOverworldSceneStep_80055CE();
    reloaded = call_reloadCurNaviStatBoosts_813c3ac_gamestate_runOverworldSceneStep_80055CE(
        extra.r4, extra.r5, extra.r6, extra.r7, freed.r9, freed.r11, freed.r12);

    /* Set the main jumptable state to 0x44 through the toolkit's pointer.
     * (The original's load of the game-state pointer into r5 is dead and omitted.) */
    toolkit = reloaded.r10;
    ST8((u32)(uintptr_t)toolkit->MainJumptableIndexPtr, 0x44);

    out.r8 = reloaded.r8;
    out.r9 = reloaded.r9;
    out.r10 = (u32)(uintptr_t)reloaded.r10;
    out.r11 = reloaded.r11;
    out.r12 = reloaded.r12;
    return out;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
OverworldStepRegs overworld_scene_step(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                       u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    OverworldStepRegs closed_result =
        overworld_scene_step_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
    return closed_result;
}

Next gamestate_runOverworldSceneStep_80055CE(void) {
    OverworldStepRegs out = overworld_scene_step(R4, R5, R6, R7, R9, R11, R12);
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── scenario_finalizeFrameOrRestart_8005642 ── */
/* Main-jumptable state that scenario_finalizeFrameOrRestart_8005642 switches into once the scenario restart
 * sequence has run. */
#define MAIN_STATE_SCENARIO_RESTART 0x2C

/* Object-type selection passed to FreeAllObjectsOfSpecifiedTypes. The value is
 * still sitting in r0 when reloadCurNaviStatBoosts is called at the end of the
 * reset sequence, so it is passed on there as well. */
#define RESET_OBJECT_TYPES 0x21

/* IsScreenFadeActive answers in the Z flag, but on the early-exit path its r0/r1
 * leftovers are also caller-visible state, so the helper reports all three. */
struct FadeCheck_sub_8005642 {
    u32 r0;
    u32 r1;
    bool zero;
};

/* Final register values the adapter has to publish. Registers the original only
 * leaves behind from a callee (r2/r3, r8-r12, lr) and the C/V flags are already
 * correct in the guest register file and are left untouched by the adapter. */

/* register form: calls dispatch_80339CC outside this file, which has no typed C interface yet */
static void call_dispatch_80339CC_sub_8005642(void) {
    GUEST_CALL(dispatch_80339CC);
}

/* register form: calls scenario_runEffectStateJumptable_80039AA outside this file, which has no typed C interface yet */
static void call_sub_80039AA_sub_8005642(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
}

/* register form: calls object_dispatchByType_8003AFA outside this file, which has no typed C interface yet */
static void call_sub_8003AFA_sub_8005642(void) {
    GUEST_CALL(object_dispatchByType_8003AFA);
}

/* register form: calls sprite_setRenderFlushState_80027B4 outside this file, which has no typed C interface yet */
static void call_sub_80027B4_sub_8005642(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: calls sprite_resetPaletteCount_800286C outside this file, which has no typed C interface yet */
static void call_sub_800286C_sub_8005642(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

/* register form: calls owMapObject_renderAll_8003BF4 outside this file, which has no typed C interface yet */
static void call_sub_8003BF4_sub_8005642(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
}

/* register form: calls scene_perFrame_paletteGroupRecordInit_8003E98 outside this file, which has no typed C interface yet */
static void call_sub_8003E98_sub_8005642(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

/* register form: calls npc_drawSprites_800467C outside this file, which has no typed C interface yet */
static void call_npc_drawSprites_800467C_sub_8005642(void) {
    GUEST_CALL(npc_drawSprites_800467C);
}

/* register form: calls sprite_finalizeBattleSpriteGroupQueue_8004298 outside this file, which has no typed C interface yet */
static void call_sub_8004298_sub_8005642(void) {
    GUEST_CALL(sprite_finalizeBattleSpriteGroupQueue_8004298);
}

/* register form: calls sprite_finishGroup_8004590 outside this file, which has no typed C interface yet */
static void call_sub_8004590_sub_8005642(void) {
    GUEST_CALL(sprite_finishGroup_8004590);
}

/* register form: calls owMapObject_queueSprites_8004934 outside this file, which has no typed C interface yet */
static void call_sub_8004934_sub_8005642(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
}

/* register form: calls event_runArmedCallback_80024AE outside this file, which has no typed C interface yet */
static void call_event_runArmedCallback_80024AE_sub_8005642(void) {
    GUEST_CALL(event_runArmedCallback_80024AE);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet;
 * r0/r1 are read here because on the early-exit path they are the last caller-visible
 * register state and nothing later in the sequence runs to leave them behind */
static struct FadeCheck_sub_8005642 check_screen_fade_sub_8005642(void) {
    struct FadeCheck_sub_8005642 result;
    GUEST_CALL(IsScreenFadeActive);
    result.r0 = R0;
    result.r1 = R1;
    result.zero = ZERO_FLAG();
    return result;
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_chatbox_8040818_sub_8005642(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
static void free_all_objects_of_specified_types(u32 types) {
    R0 = types;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls npc_clearOverworldNpcStateWord_8004702 outside this file, which has no typed C interface yet */
static void call_sub_8004702_sub_8005642(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void call_resetAllGraphicsState_8005F40(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_sub_8005642(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void call_zeroFill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void call_scenario_initEffectState_8003962(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void call_zeroFill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls RandomizeExtraToolkitPointers outside this file, which has no typed C interface yet */
static void call_RandomizeExtraToolkitPointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_cur_navi_stat_boosts_sub_8005642(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Finish the current frame's scenario bookkeeping, then, unless the screen fade
 * check says to hold off, tear the scenario down and step the main jumptable to
 * state 0x2C. r5_in/r7_in are returned unchanged on the early-exit path, where
 * the original never writes them. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static struct ScenarioRestartResult restart_scenario_inner(u32 r5_in, u32 r7_in, u32 entry_r4, u32 entry_r6,
                                                           u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    struct ScenarioRestartResult res;

    /* end pending effects and draw the scene one final time */
    call_dispatch_80339CC_sub_8005642();
    call_sub_80039AA_sub_8005642();
    call_sub_8003AFA_sub_8005642();
    call_sub_80027B4_sub_8005642();
    call_sub_800286C_sub_8005642();
    call_sub_8003BF4_sub_8005642();
    call_sub_8003E98_sub_8005642();
    call_npc_drawSprites_800467C_sub_8005642();
    call_sub_8004298_sub_8005642();
    call_sub_8004590_sub_8005642();
    call_sub_8004934_sub_8005642();
    call_event_runArmedCallback_80024AE_sub_8005642();

    /* branch taken on the fade check: nothing to reset, leave the scene as-is */
    struct FadeCheck_sub_8005642 fade = check_screen_fade_sub_8005642();
    if (fade.zero) {
        res.r0 = fade.r0;
        res.r1 = fade.r1;
        res.r5 = r5_in;
        res.r7 = r7_in;
        res.nz_operand = 0; /* Z set and N clear, as the zero result of the check */
        return res;
    }

    /* full scenario reset: drop the chatbox, free objects, clear graphics and
     * work areas, reinitialize scenario state and the current navi's boosts */
    call_chatbox_8040818_sub_8005642();
    free_all_objects_of_specified_types(RESET_OBJECT_TYPES);
    call_sub_8004702_sub_8005642();
    call_resetAllGraphicsState_8005F40();
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sub_80027C4_sub_8005642();
    call_zeroFill_80024A2();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2();
    call_RandomizeExtraToolkitPointers();
    reload_cur_navi_stat_boosts_sub_8005642();

    /* park the game state pointer and step the main jumptable */
    GameState *game_state = eToolkit.GameStatePtr;
    u32 main_jumptable_index = (u32)(uintptr_t)eToolkit.MainJumptableIndexPtr;
    ST8(main_jumptable_index, MAIN_STATE_SCENARIO_RESTART);

    res.r0 = main_jumptable_index;
    res.r1 = MAIN_STATE_SCENARIO_RESTART;
    res.r5 = (uintptr_t)game_state;
    res.r7 = (u32)(uintptr_t)&eToolkit;
    res.nz_operand = MAIN_STATE_SCENARIO_RESTART; /* mov r1,#0x2C leaves N clear, Z clear */
    return res;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
struct ScenarioRestartResult restart_scenario(u32 r5_in, u32 r7_in, u32 entry_r4, u32 entry_r6, u32 entry_r9,
                                              u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = r7_in;
    struct ScenarioRestartResult closed_result =
        restart_scenario_inner(r5_in, r7_in, entry_r4, entry_r6, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
    return closed_result;
}

/* scenario_finalizeFrameOrRestart_8005642: (r10 = toolkit, r5/r7 = live across the call) -> r0 r1 r5 r7, nz */
Next scenario_finalizeFrameOrRestart_8005642(void) {
    struct ScenarioRestartResult res = restart_scenario(R5, R7, R4, R6, R9, R11, R12);
    R0 = res.r0;
    R1 = res.r1;
    R5 = res.r5;
    R7 = res.r7;
    SET_FLAGS_NZ(res.nz_operand);
    RETURN_TO_CALLER();
}

/* ── gameState_tickFrameAndHandleFadeTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition
call_dispatch_80339CC_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_gameState_tickFrameAndHandleFadeTransition){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition
call_scenario_runEffectStateJumptable_80039AA_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition){
        R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline void call_object_dispatchByType_8003AFA_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_gameState_tickFrameAndHandleFadeTransition(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_gameState_tickFrameAndHandleFadeTransition(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition
call_owMapObject_renderAll_8003BF4_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_gameState_tickFrameAndHandleFadeTransition){R4, R5,  R6,  R7, R8,
                                                                                                  R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_gameState_tickFrameAndHandleFadeTransition(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_gameState_tickFrameAndHandleFadeTransition(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_gameState_tickFrameAndHandleFadeTransition(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_gameState_tickFrameAndHandleFadeTransition(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition;
void queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition
call_owMapObject_queueSprites_8004934_gameState_tickFrameAndHandleFadeTransition(void) {
    queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition){
        R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition
call_event_runArmedCallback_80024AE_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition){
        R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gameState_tickFrameAndHandleFadeTransition(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r5;
} call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition
call_chatbox_8040818_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition){R5};
}

typedef struct {
    u32 r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition
call_FreeAllObjectsOfSpecifiedTypes_gameState_tickFrameAndHandleFadeTransition(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition){R8, R9, R10, R11,
                                                                                                   R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_gameState_tickFrameAndHandleFadeTransition(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_gameState_tickFrameAndHandleFadeTransition(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_gameState_tickFrameAndHandleFadeTransition(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_gameState_tickFrameAndHandleFadeTransition(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_gameState_tickFrameAndHandleFadeTransition(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_gameState_tickFrameAndHandleFadeTransition(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_gameState_tickFrameAndHandleFadeTransition(void) {
    init_struct_2001010();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition
call_RandomizeExtraToolkitPointers_gameState_tickFrameAndHandleFadeTransition(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition
call_reloadCurNaviStatBoosts_813c3ac_gameState_tickFrameAndHandleFadeTransition(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9,
                                                                                u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition){
        R2, R3, R4, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define OBJECT_TYPES_TO_FREE_gameState_tickFrameAndHandleFadeTransition 0x21
#define MAIN_STATE_AFTER_FADE                                           0x34

/* Run one overworld frame (effects, objects, NPCs, sprites, armed event callback).
 * When the screen fade check reports Z clear, tear down the overworld and
 * graphics state and move the main jumptable on to its next state. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void tick_frame_and_handle_fade_transition_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7,
                                                        u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    /* Per-frame update and sprite drawing. */
    call_dispatch_80339CC_gameState_tickFrameAndHandleFadeTransition();
    call_scenario_runEffectStateJumptable_80039AA_result_gameState_tickFrameAndHandleFadeTransition effects =
        call_scenario_runEffectStateJumptable_80039AA_gameState_tickFrameAndHandleFadeTransition();
    call_object_dispatchByType_8003AFA_gameState_tickFrameAndHandleFadeTransition(effects.r4, effects.r6);
    call_sprite_setRenderFlushState_80027B4_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_resetPaletteCount_800286C_gameState_tickFrameAndHandleFadeTransition();
    call_owMapObject_renderAll_8003BF4_gameState_tickFrameAndHandleFadeTransition();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_gameState_tickFrameAndHandleFadeTransition();
    call_npc_drawSprites_800467C_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_finishGroup_8004590_gameState_tickFrameAndHandleFadeTransition();
    call_owMapObject_queueSprites_8004934_result_gameState_tickFrameAndHandleFadeTransition queued =
        call_owMapObject_queueSprites_8004934_gameState_tickFrameAndHandleFadeTransition();
    call_event_runArmedCallback_80024AE_result_gameState_tickFrameAndHandleFadeTransition event =
        call_event_runArmedCallback_80024AE_gameState_tickFrameAndHandleFadeTransition(queued.r4, queued.r6, queued.r7);

    if (call_IsScreenFadeActive_gameState_tickFrameAndHandleFadeTransition()) {
        return;
    }

    /* Tear down objects, NPC state, graphics and effect work areas. */
    call_chatbox_8040818_result_gameState_tickFrameAndHandleFadeTransition chatbox =
        call_chatbox_8040818_gameState_tickFrameAndHandleFadeTransition();
    call_FreeAllObjectsOfSpecifiedTypes_result_gameState_tickFrameAndHandleFadeTransition freed =
        call_FreeAllObjectsOfSpecifiedTypes_gameState_tickFrameAndHandleFadeTransition(
            OBJECT_TYPES_TO_FREE_gameState_tickFrameAndHandleFadeTransition, event.r4, chatbox.r5, event.r6, event.r7);
    call_npc_clearOverworldNpcStateWord_8004702_gameState_tickFrameAndHandleFadeTransition();
    call_resetAllGraphicsState_8005F40_gameState_tickFrameAndHandleFadeTransition();
    call_runSetupStepAndClearWorkArea_8005F6C_gameState_tickFrameAndHandleFadeTransition();
    call_sprite_initBattleFadeGfxState_80027C4_gameState_tickFrameAndHandleFadeTransition();
    call_zeroFill_80024A2_gameState_tickFrameAndHandleFadeTransition();
    call_scenario_initEffectState_8003962_gameState_tickFrameAndHandleFadeTransition();
    call_zeroFill_8003AB2_gameState_tickFrameAndHandleFadeTransition();
    call_RandomizeExtraToolkitPointers_result_gameState_tickFrameAndHandleFadeTransition randomized =
        call_RandomizeExtraToolkitPointers_gameState_tickFrameAndHandleFadeTransition();
    call_reloadCurNaviStatBoosts_813c3ac_result_gameState_tickFrameAndHandleFadeTransition reloaded =
        call_reloadCurNaviStatBoosts_813c3ac_gameState_tickFrameAndHandleFadeTransition(
            randomized.r4, randomized.r5, randomized.r6, randomized.r7, freed.r9, freed.r11, freed.r12);

    /* Switch the main loop to the post-fade state. */
    u8 *main_index_ptr = reloaded.r10->MainJumptableIndexPtr;
    *main_index_ptr = MAIN_STATE_AFTER_FADE;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void tick_frame_and_handle_fade_transition(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                           u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    tick_frame_and_handle_fade_transition_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

Next gameState_tickFrameAndHandleFadeTransition(void) {
    tick_frame_and_handle_fade_transition(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── start_reloadDuringFadeTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_start_reloadDuringFadeTick call_dispatch_80339CC_start_reloadDuringFadeTick(
    void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_start_reloadDuringFadeTick){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick
call_scenario_runEffectStateJumptable_80039AA_start_reloadDuringFadeTick(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                             R9, R10, R11, R12};
}

/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline void call_object_dispatchByType_8003AFA_start_reloadDuringFadeTick(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_start_reloadDuringFadeTick(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_start_reloadDuringFadeTick(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick
call_owMapObject_renderAll_8003BF4_start_reloadDuringFadeTick(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                  R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_start_reloadDuringFadeTick(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_start_reloadDuringFadeTick(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_start_reloadDuringFadeTick(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_start_reloadDuringFadeTick(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick
call_owMapObject_queueSprites_8004934_start_reloadDuringFadeTick(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick){R2, R4, R5,  R6,  R7,
                                                                                     R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline void call_event_runArmedCallback_80024AE_start_reloadDuringFadeTick(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
} call_IsScreenFadeActive_result_start_reloadDuringFadeTick;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_start_reloadDuringFadeTick
call_IsScreenFadeActive_start_reloadDuringFadeTick(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_start_reloadDuringFadeTick){result, 1, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_start_reloadDuringFadeTick(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick
call_FreeAllObjectsOfSpecifiedTypes_start_reloadDuringFadeTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick){R4, R5,  R6,  R7, R8,
                                                                                   R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_start_reloadDuringFadeTick(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_start_reloadDuringFadeTick(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_start_reloadDuringFadeTick(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_start_reloadDuringFadeTick(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_start_reloadDuringFadeTick(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_start_reloadDuringFadeTick(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_start_reloadDuringFadeTick(void) {
    init_struct_2001010();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick
call_RandomizeExtraToolkitPointers_start_reloadDuringFadeTick(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline void call_reloadCurNaviStatBoosts_813c3ac_start_reloadDuringFadeTick(u32 r4, u32 r5, u32 r6, u32 r7,
                                                                                   u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Per-frame update during a screen fade. The fade is checked after the scene update.
 * If the fade is not active, the tick ends early. Otherwise the battle graphics and
 * the toolkit's main-jumptable index are reset to 0x3C. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void reload_during_fade_tick_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                          u32 entry_r11, u32 entry_r12) {
    /* Scene update. Each call's results feed the next call's inputs. */
    call_dispatch_80339CC_start_reloadDuringFadeTick();
    call_scenario_runEffectStateJumptable_80039AA_result_start_reloadDuringFadeTick scenario =
        call_scenario_runEffectStateJumptable_80039AA_start_reloadDuringFadeTick();
    call_object_dispatchByType_8003AFA_start_reloadDuringFadeTick(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_start_reloadDuringFadeTick();
    call_sprite_resetPaletteCount_800286C_start_reloadDuringFadeTick();
    call_owMapObject_renderAll_8003BF4_start_reloadDuringFadeTick();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_start_reloadDuringFadeTick();
    call_npc_drawSprites_800467C_start_reloadDuringFadeTick();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_start_reloadDuringFadeTick();
    call_sprite_finishGroup_8004590_start_reloadDuringFadeTick();

    call_owMapObject_queueSprites_8004934_result_start_reloadDuringFadeTick queued =
        call_owMapObject_queueSprites_8004934_start_reloadDuringFadeTick();
    call_event_runArmedCallback_80024AE_start_reloadDuringFadeTick(queued.r4, queued.r6, queued.r7);

    /* Stop here unless the screen fade is inactive (Z set). */
    call_IsScreenFadeActive_result_start_reloadDuringFadeTick fade =
        call_IsScreenFadeActive_start_reloadDuringFadeTick();
    if (fade.z) {
        /* Z is set and N is taken as clear, as for a zero compare. */
        return;
    }

    /* Fade-reset path: clear chatbox, objects and graphics state, then reload. */
    call_chatbox_8040818_start_reloadDuringFadeTick();
    call_FreeAllObjectsOfSpecifiedTypes_result_start_reloadDuringFadeTick freed =
        call_FreeAllObjectsOfSpecifiedTypes_start_reloadDuringFadeTick(0x21);
    call_npc_clearOverworldNpcStateWord_8004702_start_reloadDuringFadeTick();
    call_resetAllGraphicsState_8005F40_start_reloadDuringFadeTick();
    call_runSetupStepAndClearWorkArea_8005F6C_start_reloadDuringFadeTick();
    call_sprite_initBattleFadeGfxState_80027C4_start_reloadDuringFadeTick();
    call_zeroFill_80024A2_start_reloadDuringFadeTick();
    call_scenario_initEffectState_8003962_start_reloadDuringFadeTick();
    call_zeroFill_8003AB2_start_reloadDuringFadeTick();
    call_RandomizeExtraToolkitPointers_result_start_reloadDuringFadeTick extra =
        call_RandomizeExtraToolkitPointers_start_reloadDuringFadeTick();
    call_reloadCurNaviStatBoosts_813c3ac_start_reloadDuringFadeTick(extra.r4, extra.r5, extra.r6, extra.r7, freed.r9,
                                                                    freed.r11, freed.r12);

    /* Read the toolkit's game state and jumptable index, then set the index to 0x3C. */
    u32 mainJumptableIndexPtr = (u32)(uintptr_t)eToolkit.MainJumptableIndexPtr;
    ST8(mainJumptableIndexPtr, 0x3C);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void reload_during_fade_tick(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                             u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    reload_during_fade_tick_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* start_reloadDuringFadeTick: 0800572C-080057A0 THUMB, bn6f asm00_1.s:5227 */
Next start_reloadDuringFadeTick(void) {
    reload_during_fade_tick(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── pet_tickSceneAndReloadOnFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade
call_dispatch_80339CC_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_tickSceneAndReloadOnFade){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade
call_scenario_runEffectStateJumptable_80039AA_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                               R9, R10, R11, R12};
}

/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline void call_object_dispatchByType_8003AFA_pet_tickSceneAndReloadOnFade(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_pet_tickSceneAndReloadOnFade(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_pet_tickSceneAndReloadOnFade(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade
call_owMapObject_renderAll_8003BF4_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                    R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_tickSceneAndReloadOnFade(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_pet_tickSceneAndReloadOnFade(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_tickSceneAndReloadOnFade(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_pet_tickSceneAndReloadOnFade(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade
call_owMapObject_queueSprites_8004934_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade){R2, R4, R5,  R6,  R7,
                                                                                       R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline void call_event_runArmedCallback_80024AE_pet_tickSceneAndReloadOnFade(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
} call_IsScreenFadeActive_result;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive_pet_tickSceneAndReloadOnFade(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result){result, 1, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_tickSceneAndReloadOnFade(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade
call_FreeAllObjectsOfSpecifiedTypes_pet_tickSceneAndReloadOnFade(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_pet_tickSceneAndReloadOnFade(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_pet_tickSceneAndReloadOnFade(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_pet_tickSceneAndReloadOnFade(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_pet_tickSceneAndReloadOnFade(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_pet_tickSceneAndReloadOnFade(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_pet_tickSceneAndReloadOnFade(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_pet_tickSceneAndReloadOnFade(void) {
    init_struct_2001010();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade
call_RandomizeExtraToolkitPointers_pet_tickSceneAndReloadOnFade(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline void call_reloadCurNaviStatBoosts_813c3ac_pet_tickSceneAndReloadOnFade(u32 r4, u32 r5, u32 r6, u32 r7,
                                                                                     u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Runs one frame of the pet scene. Once the screen fade is in progress,
 * resets the scene state and reloads it through the main jumptable. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void tick_scene_and_reload_on_fade_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                                u32 entry_r11, u32 entry_r12) {
    call_scenario_runEffectStateJumptable_80039AA_result_pet_tickSceneAndReloadOnFade scenario;
    call_owMapObject_queueSprites_8004934_result_pet_tickSceneAndReloadOnFade queue;
    call_IsScreenFadeActive_result fade;
    call_FreeAllObjectsOfSpecifiedTypes_result_pet_tickSceneAndReloadOnFade freed;
    call_RandomizeExtraToolkitPointers_result_pet_tickSceneAndReloadOnFade toolkit_extra;
    u32 jumptable_index_ptr;

    /* Update and draw the frame. */
    call_dispatch_80339CC_pet_tickSceneAndReloadOnFade();
    scenario = call_scenario_runEffectStateJumptable_80039AA_pet_tickSceneAndReloadOnFade();
    call_object_dispatchByType_8003AFA_pet_tickSceneAndReloadOnFade(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_pet_tickSceneAndReloadOnFade();
    call_sprite_resetPaletteCount_800286C_pet_tickSceneAndReloadOnFade();
    call_owMapObject_renderAll_8003BF4_pet_tickSceneAndReloadOnFade();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_tickSceneAndReloadOnFade();
    call_npc_drawSprites_800467C_pet_tickSceneAndReloadOnFade();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_tickSceneAndReloadOnFade();
    call_sprite_finishGroup_8004590_pet_tickSceneAndReloadOnFade();
    queue = call_owMapObject_queueSprites_8004934_pet_tickSceneAndReloadOnFade();
    call_event_runArmedCallback_80024AE_pet_tickSceneAndReloadOnFade(queue.r4, queue.r6, queue.r7);

    /* Z set: no fade in progress, so nothing to reload this frame. */
    fade = call_IsScreenFadeActive_pet_tickSceneAndReloadOnFade();
    if (fade.z) {
        return;
    }

    /* Fade in progress: tear down and rebuild the scene state. */
    call_chatbox_8040818_pet_tickSceneAndReloadOnFade();
    freed = call_FreeAllObjectsOfSpecifiedTypes_pet_tickSceneAndReloadOnFade(0x21);
    call_npc_clearOverworldNpcStateWord_8004702_pet_tickSceneAndReloadOnFade();
    call_resetAllGraphicsState_8005F40_pet_tickSceneAndReloadOnFade();
    call_runSetupStepAndClearWorkArea_8005F6C_pet_tickSceneAndReloadOnFade();
    call_sprite_initBattleFadeGfxState_80027C4_pet_tickSceneAndReloadOnFade();
    call_zeroFill_80024A2_pet_tickSceneAndReloadOnFade();
    call_scenario_initEffectState_8003962_pet_tickSceneAndReloadOnFade();
    call_zeroFill_8003AB2_pet_tickSceneAndReloadOnFade();
    toolkit_extra = call_RandomizeExtraToolkitPointers_pet_tickSceneAndReloadOnFade();
    call_reloadCurNaviStatBoosts_813c3ac_pet_tickSceneAndReloadOnFade(
        toolkit_extra.r4, toolkit_extra.r5, toolkit_extra.r6, toolkit_extra.r7, freed.r9, freed.r11, freed.r12);

    jumptable_index_ptr = LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr);
    ST8(jumptable_index_ptr, 0x40);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void tick_scene_and_reload_on_fade(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                                   u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    tick_scene_and_reload_on_fade_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* pet_tickSceneAndReloadOnFade: r10 = toolkit, no other inputs read. */
Next pet_tickSceneAndReloadOnFade(void) {
    tick_scene_and_reload_on_fade(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── mainState_runFrame_8005814 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result call_dispatch_80339CC_mainState_runFrame_8005814(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result call_scenario_runEffectStateJumptable_80039AA(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_object_dispatchByType_8003AFA_result;
void dispatch_object_by_type(void);
/* register form: generated wrapper: object_dispatchByType_8003AFA runs its typed function dispatch_object_by_type directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_dispatchByType_8003AFA_result call_object_dispatchByType_8003AFA(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    dispatch_object_by_type();
    return (call_object_dispatchByType_8003AFA_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result call_owMapObject_renderAll_8003BF4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98(void) {
    init_frame_palette_group_record();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_npc_drawSprites_800467C_result;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result call_npc_drawSprites_800467C_mainState_runFrame_8005814(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result;
void queue_overworld_map_object_sprites(void);
/* register form: generated wrapper: owMapObject_queueSprites_8004934 runs its typed function queue_overworld_map_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_queueSprites_8004934_result call_owMapObject_queueSprites_8004934(void) {
    queue_overworld_map_object_sprites();
    return (call_owMapObject_queueSprites_8004934_result){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_event_runArmedCallback_80024AE_result;
/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline call_event_runArmedCallback_80024AE_result call_event_runArmedCallback_80024AE_mainState_runFrame_8005814(
    u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
    return (call_event_runArmedCallback_80024AE_result){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5;
} call_sub_811F6E0_result;
void init_pet_menu(void);
/* register form: generated wrapper: petMenu_openSubmenuAndSaveMapGroup_811F6E0 runs its typed function init_pet_menu directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_811F6E0_result call_sub_811F6E0(void) {
    init_pet_menu();
    return (call_sub_811F6E0_result){R4, R5};
}

typedef struct {
    u32 r1, r2, r3, r5, r8, r9, r10, r11, r12;
} call_mainState_resetGameAndGoto28_8005524_result;
u32 reset_game_and_goto_main_state(void);
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 runs its typed function reset_game_and_goto_main_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_mainState_resetGameAndGoto28_8005524_result call_mainState_resetGameAndGoto28_8005524(
    u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    R1 = reset_game_and_goto_main_state();
    return (call_mainState_resetGameAndGoto28_8005524_result){R1, R2, R3, R5, R8, R9, R10, R11, R12};
}

/* Registers the frame loop hands back to its caller. */

/* One frame of the main state. Each callee's returned registers are carried
 * into the next call, as the original leaves them in r4-r12. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static FrameRegs mainState_runFrame_inner(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r10, u32 r11, u32 r12) {
    u32 r8 = 0; /* not an input; every full-return call below sets it */

    /* Update the world, effects, and objects. */
    {
        call_dispatch_80339CC_result s = call_dispatch_80339CC_mainState_runFrame_8005814();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    {
        call_scenario_runEffectStateJumptable_80039AA_result s = call_scenario_runEffectStateJumptable_80039AA();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    {
        call_object_dispatchByType_8003AFA_result s = call_object_dispatchByType_8003AFA(r4, r6);
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }

    /* Render the map and sprites for this frame. */
    call_sprite_setRenderFlushState_80027B4();
    call_sprite_resetPaletteCount_800286C();
    {
        call_owMapObject_renderAll_8003BF4_result s = call_owMapObject_renderAll_8003BF4();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    call_scene_perFrame_paletteGroupRecordInit_8003E98();
    {
        call_npc_drawSprites_800467C_result s = call_npc_drawSprites_800467C_mainState_runFrame_8005814();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    call_sprite_finalizeBattleSpriteGroupQueue_8004298();
    call_sprite_finishGroup_8004590();
    {
        call_owMapObject_queueSprites_8004934_result s = call_owMapObject_queueSprites_8004934();
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }
    {
        call_event_runArmedCallback_80024AE_result s =
            call_event_runArmedCallback_80024AE_mainState_runFrame_8005814(r4, r6, r7);
        r4 = s.r4;
        r5 = s.r5;
        r6 = s.r6;
        r7 = s.r7;
        r8 = s.r8;
        r9 = s.r9;
        r10 = s.r10;
        r11 = s.r11;
        r12 = s.r12;
    }

    /* While a screen fade runs, the chatbox and the map-reset path also run. */
    if (!call_IsScreenFadeActive()) {
        call_chatbox_8040818();
        {
            call_sub_811F6E0_result s = call_sub_811F6E0();
            r4 = s.r4;
            r5 = s.r5;
        }
        {
            call_mainState_resetGameAndGoto28_8005524_result s =
                call_mainState_resetGameAndGoto28_8005524(r4, r5, r6, r7, r9, r11, r12);
            r8 = s.r8;
            r9 = s.r9;
            r10 = s.r10;
            r11 = s.r11;
            r12 = s.r12;
        }
    }

    return (FrameRegs){r8, r9, r10, r11, r12};
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
FrameRegs mainState_runFrame(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r10, u32 r11, u32 r12) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    FrameRegs closed_result = mainState_runFrame_inner(r4, r5, r6, r7, r9, r10, r11, r12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    return closed_result;
}

/* mainState_runFrame_8005814: inputs r4-r7 r9-r12 lr; outputs r8-r12. */
Next mainState_runFrame_8005814(void) {
    FrameRegs out = mainState_runFrame(R4, R5, R6, R7, R9, R10, R11, R12);
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── pet_perFrameTickWithFadeReset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: dispatch_80339CC has no typed C interface yet */
static inline call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset
call_dispatch_80339CC_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(dispatch_80339CC);
    return (call_dispatch_80339CC_result_pet_perFrameTickWithFadeReset){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: scenario_runEffectStateJumptable_80039AA has no typed C interface yet */
static inline call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset
call_scenario_runEffectStateJumptable_80039AA_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(scenario_runEffectStateJumptable_80039AA);
    return (call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                                R9, R10, R11, R12};
}

/* register form: generated wrapper: object_dispatchByType_8003AFA has no typed C interface yet */
static inline void call_object_dispatchByType_8003AFA_pet_perFrameTickWithFadeReset(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(object_dispatchByType_8003AFA);
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_pet_perFrameTickWithFadeReset(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_pet_perFrameTickWithFadeReset(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset
call_owMapObject_renderAll_8003BF4_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                     R9, R10, R11, R12};
}

void init_frame_palette_group_record(void);
/* generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 calls its typed function init_frame_palette_group_record directly (C values, no guest registers) */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_perFrameTickWithFadeReset(void) {
    init_frame_palette_group_record();
}

void draw_npc_sprites(void);
/* generated wrapper: npc_drawSprites_800467C calls its typed function draw_npc_sprites directly (C values, no guest registers) */
static inline void call_npc_drawSprites_800467C_pet_perFrameTickWithFadeReset(void) {
    draw_npc_sprites();
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_perFrameTickWithFadeReset(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590_pet_perFrameTickWithFadeReset(void) {
    finish_sprite_group();
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset
call_owMapObject_queueSprites_8004934_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset){R2, R4, R5,  R6,  R7,
                                                                                        R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: event_runArmedCallback_80024AE has no typed C interface yet */
static inline void call_event_runArmedCallback_80024AE_pet_perFrameTickWithFadeReset(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(event_runArmedCallback_80024AE);
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
} call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset
call_IsScreenFadeActive_pet_perFrameTickWithFadeReset(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset){result, 1, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_pet_perFrameTickWithFadeReset(void) {
    hide_chatbox_visible();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset
call_FreeAllObjectsOfSpecifiedTypes_pet_perFrameTickWithFadeReset(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset){R4, R5,  R6,  R7, R8,
                                                                                      R9, R10, R11, R12};
}

NpcResetResult clear_overworld_npc_active_words(void);
/* generated wrapper: npc_clearOverworldNpcStateWord_8004702 calls its typed function clear_overworld_npc_active_words directly (C values, no guest registers) */
static inline void call_npc_clearOverworldNpcStateWord_8004702_pet_perFrameTickWithFadeReset(void) {
    clear_overworld_npc_active_words();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_pet_perFrameTickWithFadeReset(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_pet_perFrameTickWithFadeReset(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_pet_perFrameTickWithFadeReset(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_pet_perFrameTickWithFadeReset(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_pet_perFrameTickWithFadeReset(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_pet_perFrameTickWithFadeReset(void) {
    init_struct_2001010();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset
call_RandomizeExtraToolkitPointers_pet_perFrameTickWithFadeReset(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset){
        R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline void call_reloadCurNaviStatBoosts_813c3ac_pet_perFrameTickWithFadeReset(u32 r4, u32 r5, u32 r6, u32 r7,
                                                                                      u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Object-type mask freed when a screen fade resets the scene (FreeAllObjectsOfSpecifiedTypes argument). */
#define FADE_RESET_OBJECT_TYPES 0x21u
/* Main jumptable index written when a fade reset finishes. */
#define FADE_RESET_MAIN_STATE 0x50u

/* Values the adapter writes back. */

/* Runs one frame of the overworld/battle pipeline. Otherwise it resets the scene and graphics state
 * and requests the fade-reset main state. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void pet_tickWithFadeReset_inner(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9,
                                        u32 entry_r11, u32 entry_r12) {
    /* Per-frame update and sprite queueing. */
    call_dispatch_80339CC_pet_perFrameTickWithFadeReset();
    call_scenario_runEffectStateJumptable_80039AA_result_pet_perFrameTickWithFadeReset scenario =
        call_scenario_runEffectStateJumptable_80039AA_pet_perFrameTickWithFadeReset();
    call_object_dispatchByType_8003AFA_pet_perFrameTickWithFadeReset(scenario.r4, scenario.r6);
    call_sprite_setRenderFlushState_80027B4_pet_perFrameTickWithFadeReset();
    call_sprite_resetPaletteCount_800286C_pet_perFrameTickWithFadeReset();
    call_owMapObject_renderAll_8003BF4_pet_perFrameTickWithFadeReset();
    call_scene_perFrame_paletteGroupRecordInit_8003E98_pet_perFrameTickWithFadeReset();
    call_npc_drawSprites_800467C_pet_perFrameTickWithFadeReset();
    call_sprite_finalizeBattleSpriteGroupQueue_8004298_pet_perFrameTickWithFadeReset();
    call_sprite_finishGroup_8004590_pet_perFrameTickWithFadeReset();
    call_owMapObject_queueSprites_8004934_result_pet_perFrameTickWithFadeReset queued =
        call_owMapObject_queueSprites_8004934_pet_perFrameTickWithFadeReset();
    call_event_runArmedCallback_80024AE_pet_perFrameTickWithFadeReset(queued.r4, queued.r6, queued.r7);

    /* Nothing more to do unless a screen fade is running. */
    call_IsScreenFadeActive_result_pet_perFrameTickWithFadeReset fade =
        call_IsScreenFadeActive_pet_perFrameTickWithFadeReset();
    if (fade.z) {
        return;
    }

    /* Fade in progress: reset the chatbox, objects, graphics and effect state. */
    call_chatbox_8040818_pet_perFrameTickWithFadeReset();
    call_FreeAllObjectsOfSpecifiedTypes_result_pet_perFrameTickWithFadeReset freed =
        call_FreeAllObjectsOfSpecifiedTypes_pet_perFrameTickWithFadeReset(FADE_RESET_OBJECT_TYPES);
    call_npc_clearOverworldNpcStateWord_8004702_pet_perFrameTickWithFadeReset();
    call_resetAllGraphicsState_8005F40_pet_perFrameTickWithFadeReset();
    call_runSetupStepAndClearWorkArea_8005F6C_pet_perFrameTickWithFadeReset();
    call_sprite_initBattleFadeGfxState_80027C4_pet_perFrameTickWithFadeReset();
    call_zeroFill_80024A2_pet_perFrameTickWithFadeReset();
    call_scenario_initEffectState_8003962_pet_perFrameTickWithFadeReset();
    call_zeroFill_8003AB2_pet_perFrameTickWithFadeReset();
    call_RandomizeExtraToolkitPointers_result_pet_perFrameTickWithFadeReset extra =
        call_RandomizeExtraToolkitPointers_pet_perFrameTickWithFadeReset();
    call_reloadCurNaviStatBoosts_813c3ac_pet_perFrameTickWithFadeReset(extra.r4, extra.r5, extra.r6, extra.r7, freed.r9,
                                                                       freed.r11, freed.r12);

    /* Ask the main state machine to switch to the fade-reset state. */
    u32 jumptableIndexPtr = (u32)(uintptr_t)eToolkit.MainJumptableIndexPtr;
    ST8(jumptableIndexPtr, FADE_RESET_MAIN_STATE);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void pet_tickWithFadeReset(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                           u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    pet_tickWithFadeReset_inner(entry_r4, entry_r5, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
    R4 = kept_r4;
    R6 = kept_r6;
}

/* pet_perFrameTickWithFadeReset: 0800585A-080058D0 THUMB */
Next pet_perFrameTickWithFadeReset(void) {
    pet_tickWithFadeReset(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── owMap_checkWarpTrigger_80058D0 ── */
/* ---------------------------------------------------------------------------
 * owMap_checkWarpTrigger_80058D0 -- overworld warp trigger check
 *
 * Runs from the overworld dispatcher.  While the on-map-update gamestate is
 * active and nothing else owns the screen (no fade, no cutscene, no PET menu
 * state), the player's coordinates are matched against the current map's
 * warp triggers.  When one fires and its "warp seen" event flag is still
 * clear, the warp is armed in the oWarp2011bb0 state block and the cutscene
 * handler matching the warp's type is started.
 *
 * The warp's type byte is a byte offset into the handler table, so warp types
 * 0,4,8,...,0x20 select its nine entries:
 *   0x00 fade to black warp
 *   0x04 fade to white warp
 *   0x08 jack out anim, fade to black, fade from black, jack in anim,
 *        walk in direction
 *   0x0C jack out anim, auto camera scroll to another area in the same map,
 *        jack in anim, walk in direction
 *   0x10 jack out warp
 *   0x14 levbus warp
 *   0x18 underground warp
 *   0x1C like 0x00, but with a delay + plays a hardcoded sound
 *   0x20 same as above, different delay
 * ------------------------------------------------------------------------- */

OwBusyQuery owPlayer_queryBusy(void);
u32 read_warp_state(void);
PetMenuFlagTest test_pet_menu_flag(u32 mask);
u32 screen_fade_active_flag(void);
u32 cutscene_script_position(void);
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);
EventFlagByte story_flag_test(u32 flag);
void gameState_beginEndingSequence(GameState *game_state);
void set_event_flags_and_fade_out(u8 *game_state);
void start_map_warp_cutscene(void);
void start_in_map_warp_cutscene(void);
void ow_startJackOutMapEnterCutscene_impl(void);
void start_beast_sp_cutscene(void);
void start_cutscene_with_flag_swap(void);
void start_events_and_fade_body(GameState *state);
void fade_to_overworld_after_event(GameState *state);

enum {
    /* oGameState_SubsystemIndex value while the map update gamestate is running. */
    SUBSYSTEM_ON_MAP_UPDATE = 4,
    /* Highest warp trigger value the coordinate check may report. */
    WARP_TRIGGER_MAX = 0xF,
    /* PET menu data flag that must be clear for a warp to start. */
    PET_MENU_FLAG_BLOCKS_WARP = 1
};

/* Warp types: byte offsets of the handlers in the warp cutscene table. */
enum {
    WARP_TYPE_ENDING_SEQUENCE = 0x00,
    WARP_TYPE_FADE_TO_WHITE = 0x04,
    WARP_TYPE_ON_MAP = 0x08,
    WARP_TYPE_IN_MAP = 0x0C,
    WARP_TYPE_JACK_OUT = 0x10,
    WARP_TYPE_LEVBUS = 0x14,
    WARP_TYPE_UNDERGROUND = 0x18,
    WARP_TYPE_DELAYED_FADE_WITH_SOUND = 0x1C,
    WARP_TYPE_FADE_AFTER_EVENT = 0x20
};

/* Start the cutscene that belongs to a warp type. */
static void start_warp_cutscene(u32 warp_type, GameState *game_state) {
    switch (warp_type) {
    case WARP_TYPE_ENDING_SEQUENCE:
        gameState_beginEndingSequence(game_state);
        break;
    case WARP_TYPE_FADE_TO_WHITE:
        set_event_flags_and_fade_out((u8 *)game_state);
        break;
    case WARP_TYPE_ON_MAP:
        start_map_warp_cutscene();
        break;
    case WARP_TYPE_IN_MAP:
        start_in_map_warp_cutscene();
        break;
    case WARP_TYPE_JACK_OUT:
        ow_startJackOutMapEnterCutscene_impl();
        break;
    case WARP_TYPE_LEVBUS:
        start_beast_sp_cutscene();
        break;
    case WARP_TYPE_UNDERGROUND:
        start_cutscene_with_flag_swap();
        break;
    case WARP_TYPE_DELAYED_FADE_WITH_SOUND:
        start_events_and_fade_body(game_state);
        break;
    case WARP_TYPE_FADE_AFTER_EVENT:
        fade_to_overworld_after_event(game_state);
        break;
    default: /* not a warp type in the table */
        break;
    }
}

/* Check the player's position against the map's warp triggers and start the matching warp
 * cutscene when one fires. */
static void check_map_warp_start(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    /* Warp triggers are only honoured while the on-map-update gamestate is active. */
    if (game_state->SubsystemIndex != SUBSYSTEM_ON_MAP_UPDATE) {
        return;
    }

    /* Bail out while anything else rules out starting a warp. */
    if (owPlayer_queryBusy().busy != 0) {
        return;
    }
    if (read_warp_state() != 0) {
        return;
    }
    if (test_pet_menu_flag(PET_MENU_FLAG_BLOCKS_WARP).result != 0) {
        return;
    }
    if (screen_fade_active_flag() == 1) {
        return;
    }
    if (cutscene_script_position() != 0) {
        return;
    }

    /* Which warp trigger, if any, is the player standing on? */
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    s32 warp_index = find_coordinate_trigger((Rec_check_player_interaction_coords *)&player->Coords).result;
    if (warp_index < 1 || warp_index > WARP_TRIGGER_MAX) {
        return;
    }

    /* Each trigger has a "warp seen" flag; ignore warps already taken. */
    EventFlagByte seen = story_flag_test(EVENT_16F0 + warp_index);
    if ((seen.value & seen.mask) != 0) {
        return;
    }

    /* Arm the warp in the shared warp state block. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    warp->WarpState = 1;
    warp->WarpIndex = warp_index;
    warp->MapGroupTransitionType = 0;

    /* Hand control to the cutscene for this warp's type.  Triggers count from 1. */
    WarpDataEntry *warp_data = &warp->WarpDataPtr[warp_index - 1];
    start_warp_cutscene(warp_data->header.unk_02, game_state);
}

/* owMap_checkWarpTrigger_80058D0(r10 = toolkit)
 * r5 is preserved, and r8, r9 and r12 end as they were at entry. */
Next owMap_checkWarpTrigger_80058D0(void) {
    u32 object = R5, high8 = R8, high9 = R9, high12 = R12;
    check_map_warp_start();
    R5 = object;
    R8 = high8;
    R9 = high9;
    R12 = high12;
    RETURN_TO_CALLER();
}

/* ── gameState_beginEndingSequence_800596C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0);
}

TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738_gameState_beginEndingSequence_800596C(void) {
    tick_countdown_table();
}

/* Begin the ending sequence: set the two ending event flags, start the screen fade,
 * reset the countdown timers, and hand the game state over to the overworld subsystem. */

#define SUBSYSTEM_OVERWORLD_RENDER 0x10 /* picked up by cbGameState_80050EC */
#define FADE_ARG_0                 0xC
#define FADE_ARG_1                 0x10

/* Event flags are passed as two bytes: a shared high byte and a per-event low byte. */
#define ENDING_EVENT_HIGH_BYTE 0x17
#define EVENT_1703_LOW_BYTE    3
#define EVENT_1738_LOW_BYTE    0x38

void gameState_beginEndingSequence(GameState *game_state) {
    call_SetEventFlagFromImmediate(ENDING_EVENT_HIGH_BYTE, EVENT_1703_LOW_BYTE);
    call_SetEventFlagFromImmediate(ENDING_EVENT_HIGH_BYTE, EVENT_1738_LOW_BYTE);
    call_SetScreenFade(FADE_ARG_0, FADE_ARG_1);
    call_timer_tickCountdownTable_8035738_gameState_beginEndingSequence_800596C();
    game_state->SubsystemIndex = SUBSYSTEM_OVERWORLD_RENDER;
}

Next gameState_beginEndingSequence_800596C(void) {
    gameState_beginEndingSequence(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── gamestate_setEventFlagsAndFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_gamestate_setEventFlagsAndFadeOut(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738_gamestate_setEventFlagsAndFadeOut(void) {
    tick_countdown_table();
}

enum {
    /* The two story flags set on leaving for the overworld map, each given as high and low byte. */
    WARP_EVENT_FLAG_HIGH = 0x17,
    WARP_EVENT_FLAG_FIRST_LOW = 0x03,
    WARP_EVENT_FLAG_SECOND_LOW = 0x38,

    /* Screen fade-out started here: fade type and step per frame. */
    WARP_FADE_OUT_TYPE = 4,
    WARP_FADE_OUT_STEP = 0x10,

    /* Subsystem index for the overworld map (run by overworld_owMap_renderAndTickSubsystems_800536E). */
    OVERWORLD_MAP_SUBSYSTEM = 0x10
};

/* Set two event flags, start the screen fade-out, tick the countdown-timer table, and switch the game state
 * to the overworld map subsystem. */
void set_event_flags_and_fade_out(u8 *game_state) {
    call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(WARP_EVENT_FLAG_HIGH, WARP_EVENT_FLAG_FIRST_LOW);
    call_SetEventFlagFromImmediate_gamestate_setEventFlagsAndFadeOut(WARP_EVENT_FLAG_HIGH, WARP_EVENT_FLAG_SECOND_LOW);
    call_SetScreenFade_gamestate_setEventFlagsAndFadeOut(WARP_FADE_OUT_TYPE, WARP_FADE_OUT_STEP);
    call_timer_tickCountdownTable_8035738_gamestate_setEventFlagsAndFadeOut();
    *game_state = OVERWORLD_MAP_SUBSYSTEM;
}

/* gamestate_setEventFlagsAndFadeOut: r5 = GameState pointer. */
Next gamestate_setEventFlagsAndFadeOut(void) {
    set_event_flags_and_fade_out(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── map_onMapWarpCutscene_80059B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_map_onMapWarpCutscene_80059B4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_map_onMapWarpCutscene_80059B4(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Map-warp cutscene setup: clear EVENT_1703, set EVENT_1738, then start the
 * on-warp cutscene script with param 0. Returns nothing. */
#define EVENT_1703_HI 0x17 /* movflag EVENT_1703: r0 */
#define EVENT_1703_LO 3    /* movflag EVENT_1703: r1 */
#define EVENT_1738_HI 0x17 /* movflag EVENT_1738: r0 */
#define EVENT_1738_LO 0x38 /* movflag EVENT_1738: r1 */

void start_map_warp_cutscene(void) {
    call_ClearEventFlagFromImmediate(EVENT_1703_HI, EVENT_1703_LO);
    call_SetEventFlagFromImmediate_map_onMapWarpCutscene_80059B4(EVENT_1738_HI, EVENT_1738_LO);

    /* Disabling this causes warps like in Lan's HP to no longer interact (but they
     * animate). Reproduces in Lan's HP, but not RoboDogComp, likely because it
     * applies to HomePages. */
    call_StartCutscene_map_onMapWarpCutscene_80059B4(A_CutsceneScriptOnMapWarp_8098a02, 0);
}

/* map_onMapWarpCutscene_80059B4 (0x080059B4): no inputs or outputs. */
Next map_onMapWarpCutscene_80059B4(void) {
    start_map_warp_cutscene();
    RETURN_TO_CALLER();
}

/* ── startInMapWarpCutscene_80059D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_startInMapWarpCutscene_80059D0(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_startInMapWarpCutscene_80059D0(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Event flag ids for the two flags set on an in-map warp.
 * The original sets them with movflag, which loads the flag bank
 * into r0 and the bit into r1. */
#define WARP_FLAG_BANK       0x17
#define WARP_FLAG_EVENT_1703 3    /* EVENT_1703 */
#define WARP_FLAG_EVENT_1738 0x38 /* EVENT_1738 */

/* Mark the in-map warp flags, then start the warp cutscene script with param 0. */
void start_in_map_warp_cutscene(void) {
    call_SetEventFlagFromImmediate_startInMapWarpCutscene_80059D0(WARP_FLAG_BANK, WARP_FLAG_EVENT_1703);
    call_SetEventFlagFromImmediate_startInMapWarpCutscene_80059D0(WARP_FLAG_BANK, WARP_FLAG_EVENT_1738);
    call_StartCutscene_startInMapWarpCutscene_80059D0(A_CutsceneScriptOnInMapWarp_8098a78, 0);
}

/* startInMapWarpCutscene_80059D0: no inputs used, no outputs. */
Next startInMapWarpCutscene_80059D0(void) {
    start_in_map_warp_cutscene();
    RETURN_TO_CALLER();
}

/* ── ow_startJackOutMapEnterCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_startJackOutMapEnterCutscene(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Play the "jack-out finished" map-enter cutscene: first clear event flag 0x1703
 * (the flag that triggered the jack-out sequence), then start the cutscene script
 * CutsceneScriptOnMapEnterAfterJackOut with no parameter. */
void ow_startJackOutMapEnterCutscene_impl(void) {
    call_ClearEventFlagFromImmediate_ow_startJackOutMapEnterCutscene(EVENT_1703 >> 8,
                                                                     EVENT_1703 & 0xFF); /* group 0x17, mask 3 */
    call_StartCutscene(A_CutsceneScriptOnMapEnterAfterJackOut_8098a2e, 0);
}

/* ow_startJackOutMapEnterCutscene() -> () */
Next ow_startJackOutMapEnterCutscene(void) {
    ow_startJackOutMapEnterCutscene_impl();
    RETURN_TO_CALLER();
}

/* ── startBeastSpCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_startBeastSpCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Start the beast SP cutscene (CutsceneScript_809b5ad, parameter 0).
 * The cutscene's results are not used, and the function returns nothing. */
void start_beast_sp_cutscene(void) {
    call_StartCutscene_startBeastSpCutscene(A_CutsceneScript_809b5ad, 0);
}

/* startBeastSpCutscene: no register inputs used, no outputs */
Next startBeastSpCutscene(void) {
    start_beast_sp_cutscene();
    RETURN_TO_CALLER();
}

/* ── start_cutsceneWithFlagSwap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_start_cutsceneWithFlagSwap(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_start_cutsceneWithFlagSwap(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_start_cutsceneWithFlagSwap(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Swap the story event flags (clear 1703, set 1738), then start the cutscene
 * that goes with the new state. */
void start_cutscene_with_flag_swap(void) {
    /* flag ids are passed split into high and low bytes */
    call_ClearEventFlagFromImmediate_start_cutsceneWithFlagSwap(EVENT_1703 >> 8, EVENT_1703 & 0xFF);
    call_SetEventFlagFromImmediate_start_cutsceneWithFlagSwap(EVENT_1738 >> 8, EVENT_1738 & 0xFF);

    call_StartCutscene_start_cutsceneWithFlagSwap(A_CutsceneScript_8098b1c, 0);
}

/* start_cutsceneWithFlagSwap() */
Next start_cutsceneWithFlagSwap(void) {
    start_cutscene_with_flag_swap();
    RETURN_TO_CALLER();
}

/* ── start_setEventsAndFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_start_setEventsAndFade(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade_start_setEventsAndFade(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0);
}

TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738_start_setEventsAndFade(void) {
    tick_countdown_table();
}

#define EVENT_FLAG_GROUP_17 0x17
#define EVENT_1703_BIT      3
#define EVENT_1738_BIT      0x38

#define FADE_MODE  0xC
#define FADE_PARAM 0x10

#define FRAME_COUNTDOWN_START 60
#define SUBSYSTEM_OVERWORLD   0x10

/* Set the story flags and begin the transition to the overworld. */
void start_events_and_fade_body(GameState *state) {
    call_SetEventFlagFromImmediate_start_setEventsAndFade(EVENT_FLAG_GROUP_17, EVENT_1703_BIT);
    call_SetEventFlagFromImmediate_start_setEventsAndFade(EVENT_FLAG_GROUP_17, EVENT_1738_BIT);
    call_SetScreenFade_start_setEventsAndFade(FADE_MODE, FADE_PARAM);
    call_timer_tickCountdownTable_8035738_start_setEventsAndFade();

    /* Hand off to the overworld with a 60-frame countdown. */
    state->FrameCountdown = FRAME_COUNTDOWN_START;
    state->SubsystemIndex = SUBSYSTEM_OVERWORLD;
}

Next start_setEventsAndFade(void) {
    start_events_and_fade_body(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── gameState_fadeToOverworldAfterEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_gameState_fadeToOverworldAfterEvent(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade_gameState_fadeToOverworldAfterEvent(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0);
}

/* timer_tickCountdownTable_8035738 returns the table registers and flags; this function ignores them. */
TickResult tick_countdown_table(void);
/* generated wrapper: timer_tickCountdownTable_8035738 calls its typed function tick_countdown_table directly (C values, no guest registers) */
static inline void call_timer_tickCountdownTable_8035738(void) {
    tick_countdown_table();
}

/* Flag IDs are encoded as word-in-the-high-byte, bit-index-in-the-low-byte;
 * SetEventFlagFromImmediate takes the two halves as separate arguments. */

/* Screen fade and state timing used when leaving the map after an event. */
enum {
    OVERWORLD_FADE_FRAMES_DOWN = 12,        /* frames the fade takes to go down */
    OVERWORLD_FADE_FRAMES_PER_STEP = 16,    /* frames per fade step */
    OVERWORLD_ENTRY_COUNTDOWN_FRAMES = 160, /* state countdown before the overworld starts */
    /* Game state ID for the overworld map subsystem. The name is descriptive, not
     * taken from bn6f_constants.h; check for an existing name there. */
    GAME_SUBSYSTEM_OVERWORLD_MAP = 0x10,
};

/* Fade out and return to the overworld after an event/cutscene finishes:
 * clear the cutscene event flags, start a screen fade, keep the countdown
 * table ticking, then arm the state timer and switch the game state to the
 * overworld map subsystem. */
void fade_to_overworld_after_event(GameState *state) {
    /* EVENT_1703: the event/cutscene has finished */
    call_SetEventFlagFromImmediate_gameState_fadeToOverworldAfterEvent(EVENT_1703 >> 8, EVENT_1703 & 0xFF);
    /* EVENT_1738: leaving the map after the event */
    call_SetEventFlagFromImmediate_gameState_fadeToOverworldAfterEvent(EVENT_1738 >> 8, EVENT_1738 & 0xFF);

    call_SetScreenFade_gameState_fadeToOverworldAfterEvent(OVERWORLD_FADE_FRAMES_DOWN, OVERWORLD_FADE_FRAMES_PER_STEP);

    call_timer_tickCountdownTable_8035738();

    state->FrameCountdown = OVERWORLD_ENTRY_COUNTDOWN_FRAMES;

    /* triggers overworld_owMap_renderAndTickSubsystems_800536E via cbGameState_80050EC */
    state->SubsystemIndex = GAME_SUBSYSTEM_OVERWORLD_MAP;
}

/* gameState_fadeToOverworldAfterEvent(r5 = self: * GameState, r10 = flag bank) -> void */
Next gameState_fadeToOverworldAfterEvent(void) {
    fade_to_overworld_after_event(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── checkThenStartBattle_8005A8C ── */
/* Event flags (bank 0x17) that suppress an automatic battle start.
 * The high byte is the flag bank, the low byte the index within it. */
#define EVENT_FLAG_PLAYER_ADVANCE_FORWARD 0x1717
#define EVENT_FLAG_1700                   0x1700
#define EVENT_FLAG_173E                   0x173E

enum {
    SUBSYSTEM_FIELD = 4,                /* game subsystem: walking around the overworld */
    CHATBOX_FLAG_BLOCKS_BATTLE = 0x80,  /* chatbox flag that holds back the battle */
    SCREEN_FADE_FLAG_BLOCKS_BATTLE = 1, /* first fade slot's flag value that holds back the battle */
    BATTLE_START_FADE = 0x2C,           /* fade id used going into a battle */
    BATTLE_START_FADE_TIMER = 0x10
};

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
OwBusyQuery owPlayer_queryBusy(void);
u32 read_warp_state(void);
PetMenuFlagTest test_pet_menu_flag(u32 mask);
u32 screen_fade_active_flag(void);
u32 cutscene_script_position(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
EncounterResult try_encounter(u32 entry_r2);
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

static bool event_flag_set_checkThenStartBattle_8005A8C(u16 flag) {
    EventFlagByte state = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return (state.value & state.mask) != 0;
}

/* While in the field, start the queued battle with a fade if every guard passes. */
static void check_then_start_battle(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    if (game_state->SubsystemIndex != SUBSYSTEM_FIELD) {
        return;
    }

    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_PLAYER_ADVANCE_FORWARD)) {
        return; /* player is stepping forward */
    }
    if (owPlayer_queryBusy().busy) {
        return; /* player is busy or in a cutscene */
    }
    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_1700)) {
        return;
    }
    if (event_flag_set_checkThenStartBattle_8005A8C(EVENT_FLAG_173E)) {
        return;
    }
    if (read_warp_state() != 0) {
        return; /* a warp is in progress */
    }

    PetMenuFlagTest pet_menu = test_pet_menu_flag(1);
    if (pet_menu.result != 0) {
        return; /* a PET menu is open */
    }
    if (screen_fade_active_flag() == SCREEN_FADE_FLAG_BLOCKS_BATTLE) {
        return;
    }
    if (cutscene_script_position() != 0) {
        return; /* a cutscene script is running */
    }
    if (chatbox_mask_eFlags(CHATBOX_FLAG_BLOCKS_BATTLE) != 0) {
        return;
    }

    /* Everything is clear: take the pending battle settings and start the fight. */
    EncounterResult encounter = try_encounter(pet_menu.base);
    if (encounter.result == 0) {
        return; /* no battle queued */
    }

    /* the encounter lookup hands back the settings address as a number */
    start_battle_StartBattle(encounter.result, 1, encounter.out_r2);

    /* Fade out into the battle. The two zero arguments are only handed back
     * when no fade starts, and this fade id always starts one. */
    set_screen_fade(BATTLE_START_FADE, BATTLE_START_FADE_TIMER, 0);
}

/* checkThenStartBattle_8005A8C: checks the field-state guards and, if all pass,
 * starts the queued battle and fades the screen. */
Next checkThenStartBattle_8005A8C(void) {
    u32 saved_object = R5, saved_r7 = R7;
    check_then_start_battle();
    R5 = saved_object, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── gamestate_openPetMenuOnStartPress_8005AF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_gamestate_openPetMenuOnStartPress_8005AF4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 read_warp_state(void);
/* generated wrapper: warp_LoadCurrentAndReadUnk10_8005F28 calls its typed function read_warp_state directly (C values, no guest registers) */
static inline bool call_warp_LoadCurrentAndReadUnk10_8005F28(void) {
    u32 result = read_warp_state();
    return result == 0;
}

PetMenuFlagTest test_pet_menu_flag(u32 mask);
typedef struct {
    u32 base;
    bool z;
} call_TestPETMenuDataFlag_result;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result){result.base, result.result == 0};
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_gamestate_openPetMenuOnStartPress_8005AF4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    copy_overworld_player_to_game_state();
}

void init_pet_menu_pet_initMenu_811EC10(void);
/* generated wrapper: pet_initMenu_811EC10 calls its typed function init_pet_menu_pet_initMenu_811EC10 directly (C values, no guest registers) */
static inline void call_pet_initMenu_811EC10(void) {
    init_pet_menu_pet_initMenu_811EC10();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_gamestate_openPetMenuOnStartPress_8005AF4(void) {
    init_struct_2001010();
}

enum {
    PET_MENU_FLAG_BANK = 0x17, /* high part of every event flag checked here */
    SUBSYSTEM_OVERWORLD_gamestate_openPetMenuOnStartPress_8005AF4 = 4,
    SUBSYSTEM_PET_MENU = 0x18,
    CHATBOX_INPUT_BLOCK_MASK = 0x80 /* chatbox flag that blocks opening the menu */
};

/* TestEventFlagFromImmediate: Z clear when the flag is set. */
static bool pet_menu_flag_is_set(u32 flag) {
    return !call_TestEventFlagFromImmediate_gamestate_openPetMenuOnStartPress_8005AF4(PET_MENU_FLAG_BANK, flag);
}

/* Opens the PET menu when Start is pressed on the overworld and nothing blocks it.
 * If the PET menu data flag is already set, only the subsystem index changes. */
void open_pet_menu_on_start(void) {
    GameState *gamestate = eToolkit.GameStatePtr;

    if (gamestate->SubsystemIndex != SUBSYSTEM_OVERWORLD_gamestate_openPetMenuOnStartPress_8005AF4) {
        return;
    }
    if (pet_menu_flag_is_set(EVENT_1717_PLAYER_ADVANCE_FORWARD)) {
        return;
    }
    if (pet_menu_flag_is_set(EVENT_IN_SLIPRUN_STATE)) {
        return;
    }
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462()) { /* player busy */
        return;
    }
    if (!call_warp_LoadCurrentAndReadUnk10_8005F28()) { /* warp in progress */
        return;
    }

    call_TestPETMenuDataFlag_result menu = call_TestPETMenuDataFlag(1);
    if (!menu.z) {
        /* PET menu data is already set up: go straight to the PET menu state. */
        gamestate->SubsystemIndex = SUBSYSTEM_PET_MENU;
        return;
    }

    if (call_IsScreenFadeActive_gamestate_openPetMenuOnStartPress_8005AF4()) { /* screen fade running */
        return;
    }
    if (!call_IsCutsceneScriptNonNull()) { /* cutscene running */
        return;
    }
    if (!call_chatbox_mask_eFlags2009F38(CHATBOX_INPUT_BLOCK_MASK)) { /* chatbox blocking input */
        return;
    }
    if (call_IsButtonPressed(JOYPAD_START)) { /* Start not pressed */
        return;
    }
    if (pet_menu_flag_is_set(EVENT_PET_DISABLED)) {
        return;
    }

    /* The sound parameter is the value the PET menu data flag test left behind,
     * as in the original. */
    call_PlaySoundEffect_gamestate_openPetMenuOnStartPress_8005AF4(SOUND_SELECT_79, menu.base);
    call_updatePlayerGameState_800107A_gamestate_openPetMenuOnStartPress_8005AF4();
    call_pet_initMenu_811EC10();
    call_scenario_initEffectState_8003962_gamestate_openPetMenuOnStartPress_8005AF4();

    call_zeroFill_8003AB2_gamestate_openPetMenuOnStartPress_8005AF4();
    gamestate->SubsystemIndex = SUBSYSTEM_PET_MENU;
}

/* gamestate_openPetMenuOnStartPress_8005AF4(r10 = toolkit) */
Next gamestate_openPetMenuOnStartPress_8005AF4(void) {
    open_pet_menu_on_start();
    RETURN_TO_CALLER();
}

/* ── nullsub_8005B6A ── */
/* nullsub_8005B6A: does nothing. The push {r5,lr} / pop {r5,pc} pair saves
 * r5 and lr, then restores r5 and returns through lr, so r5 and the stack
 * are unchanged on exit. Only the return remains. */
void nullsub_8005B6A_body(void) {
    /* intentionally empty */
}

/* nullsub_8005B6A: 08005B6A-08005B6E THUMB, bn6f asm00_1.s:5768
 *   inputs:  lr
 *   outputs: -
 *   clobbers: -
 *   preserved: r5 */
Next nullsub_8005B6A(void) {
    nullsub_8005B6A_body();
    RETURN_TO_CALLER();
}

/* ── ow_selectHandlerGuarded ── */
/*
 * ow_selectHandlerGuarded: Per-frame overworld gate that runs the Select-button handler only when no cutscene,
 * fade, busy state, or blocking flag is active.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08005B6E-08005BC8
 * THUMB, bn6f asm00_1.s:5835). Contract: inputs r10; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_selectHandlerGuarded_typed) */
static Next L_ow_selectHandlerGuarded(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r10 = R10;                                                                                                     \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08005B6E: mov r5, r10 */
    r5 = r10;
    /* 08005B70: ldr r5, [r5,#oToolkit_GameStatePtr] */
    r5 = LD32(r5 + oToolkit_GameStatePtr);
    /* 08005B72: ldrb r0, [r5,#oGameState_SubsystemIndex] */
    r0 = LD8(r5);
    /* 08005B74: cmp r0, #4 */
    if (r0 != 4) {
        goto L_08005BC6;
    }
    /* 08005B76: bne locret_8005BC6 */
    /* 08005B78: movflag EVENT_1717_PLAYER_ADVANCE_FORWARD */
    r0 = 0x17;
    /* 08005B7A: movs r1, #23 */
    r1 = 0x17;
    /* 08005B7C: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B80 | 1u;
        CALL_DIRECT(TestEventFlagFromImmediate);
        SYNC_CHECK(0x8005B80, R2, R5, R10);
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8005B80);
    }
    /* 08005B80: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B82: bl owPlayer_isBusyOrCutsceneActive_809E462 */
    {
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B86 | 1u;
        CALL_LEAF(owPlayer_isBusyOrCutsceneActive_809E462, 0x8005B86);
        SYNC_CHECK(0x8005B86, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005B86);
    }
    /* 08005B86: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B88: bl warp_LoadCurrentAndReadUnk10_8005F28 */
    {
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B8C | 1u;
        CALL_LEAF(warp_LoadCurrentAndReadUnk10_8005F28, 0x8005B8C);
        SYNC_CHECK(0x8005B8C, R2, R5, R10);
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8005B8C);
    }
    /* 08005B8C: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B8E: mov r0, #1 */
    r0 = 1;
    /* 08005B90: bl TestPETMenuDataFlag */
    {
        R0 = r0;
        SYNC_SNAP(R5, R10) LR = (u32)0x8005B94 | 1u;
        CALL_LEAF(TestPETMenuDataFlag, 0x8005B94);
        SYNC_CHECK(0x8005B94, R5, R10);
        r2 = R2;
        nz = cpu.nz;
        RET_ASSERT(0x8005B94);
    }
    /* 08005B94: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005B96: bl IsScreenFadeActive // () -> zf */
    {
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005B9A | 1u;
        CALL_DIRECT(IsScreenFadeActive);
        SYNC_CHECK(0x8005B9A, R2, R5, R10);
        r1 = R1;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8005B9A);
    }
    /* 08005B9A: beq locret_8005BC6 */
    if (COND_EQ) {
        goto L_08005BC6;
    }
    /* 08005B9C: bl IsCutsceneScriptNonNull // () -> !zf */
    {
        SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x8005BA0 | 1u;
        CALL_LEAF(IsCutsceneScriptNonNull, 0x8005BA0);
        SYNC_CHECK(0x8005BA0, R1, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005BA0);
    }
    /* 08005BA0: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005BA2: mov r0, #0x80 */
    r0 = 0x80;
    /* 08005BA4: bl chatbox_mask_eFlags2009F38 // (int flag) -> int */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x8005BA8 | 1u;
        CALL_LEAF(chatbox_mask_eFlags2009F38, 0x8005BA8);
        SYNC_CHECK(0x8005BA8, R1, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005BA8);
    }
    /* 08005BA8: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005BAA: movflag EVENT_1739 */
    r0 = 0x17;
    /* 08005BAC: movs r1, #57 */
    r1 = 0x39;
    /* 08005BAE: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R5, R10) LR = (u32)0x8005BB2 | 1u;
        CALL_DIRECT(TestEventFlagFromImmediate);
        SYNC_CHECK(0x8005BB2, R2, R5, R10);
        nz = cpu.nz;
        RET_ASSERT(0x8005BB2);
    }
    /* 08005BB2: bne locret_8005BC6 */
    if (COND_NE) {
        goto L_08005BC6;
    }
    /* 08005BB4: mov r0, r10 */
    r0 = r10;
    /* 08005BB6: ldr r0, [r0,#oToolkit_JoypadPtr] */
    r0 = LD32(r0 + oToolkit_JoypadPtr);
    /* 08005BB8: ldrh r1, [r0] */
    r1 = LD16(r0);
    /* 08005BBA: ldrh r0, [r0,#2] */
    r0 = LD16(r0 + 2);
    /* 08005BBC: mov r2, #4 */
    r2 = 4;
    /* 08005BBE: tst r0, r2 */
    if ((r0 & r2) == 0) {
        goto L_08005BC6;
    }
    /* 08005BC0: beq locret_8005BC6 */
    /* 08005BC2: bl ow_startWarpTransition */
    {
        R5 = r5;
        SYNC_SNAP(R10) LR = (u32)0x8005BC6 | 1u;
        CALL_LEAF(ow_startWarpTransition, 0x8005BC6);
        SYNC_CHECK(0x8005BC6, R10);
        RET_ASSERT(0x8005BC6);
    }
L_08005BC6:;
    /* 08005BC6: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void ow_selectHandlerGuarded_typed(void) {
    u32 return_address = LR;
    run(L_ow_selectHandlerGuarded);
    LR = return_address;
}

/*
 * ow_selectHandlerGuarded() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_selectHandlerGuarded(void) {
    ow_selectHandlerGuarded_typed();
    return DONE;
}

/* ── StartBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_from_settings(Rec_get_battle_effects_from_settings_settings *settings);
/* generated wrapper: GetBattleEffectsFromBattleSettings calls its typed function get_battle_effects_from_settings directly (C values, no guest registers) */
static inline u32 call_GetBattleEffectsFromBattleSettings(Rec_get_battle_effects_from_settings_settings *settings) {
    return get_battle_effects_from_settings(settings);
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A(void) {
    copy_overworld_player_to_game_state();
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BATTLE_EFFECT_LOCKABLE_BATTLE = 0x4000, /* battle effects bit: remember this battle's data */
    BATTLE_SUBSYSTEM_INDEX = 8              /* game state subsystem that runs the battle init */
};

/* StartBattle (0x08005BC8, bn6f asm00_1.s:5821).
 * Records the battle data pointer, copies the map group into the last-map
 * slot, optionally refreshes the player state, then starts the battle
 * subsystem with its music and the battle-start sound effect. */
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param) {
    GameState *game_state = eToolkit.GameStatePtr;
    S2001c04 *lockable_record = eToolkit.S2001c04_Ptr;

    game_state->CurBattleDataPtr = (BattleState *)battle_data;

    /* A lockable battle is also remembered in the S2001c04 block. */
    if (call_GetBattleEffectsFromBattleSettings(battle_data) & BATTLE_EFFECT_LOCKABLE_BATTLE) {
        lockable_record->LastLockableBattlePtr = (uintptr_t)game_state->CurBattleDataPtr;
    }

    /* Map group and map number are copied together as one halfword. */
    *(u16 *)&game_state->LastMapGroup = game_state->MapId;

    if (update_player_state != 0) {
        call_updatePlayerGameState_800107A();
    }

    /* Hand control to the battle init subsystem. */
    game_state->SubsystemIndex = BATTLE_SUBSYSTEM_INDEX;
    call_musicGameState_8000784(BATTLE_SUBSYSTEM_INDEX, sound_param);

    play_sound_effect(SOUND_BATTLE_START, sound_param);
}

/* StartBattle: r0 = battle data, r1 = update player state flag,
 * r2 passed through to the music and sound calls. */
Next StartBattle(void) {
    u32 sound_param = R2;
    start_battle_StartBattle(G(Rec_get_battle_effects_from_settings_settings, R0), R1, sound_param);
    R2 = sound_param;
    RETURN_TO_CALLER();
}

/* ── map_triggerEnterMapOnWarp_8005C04 ── */
#define WARP_TRANSITION_EVENT_FLAG 0x171B /* Set while the warp animation plays. */

enum {
    WARP_OBJECT_TYPE_MASK = 0x25,
    WARP_LCD_CONTROL = 0x40,
    MAP_GROUP_INTERNET_BIT = 0x80,
    WARP_ENTRY_BYTES = oWarpData_Size,
    WARP_STATE_SAME_WORLD = 2
};

u32 free_object_types(u32 type_mask);
/* generated wrapper: FreeAllObjectsOfSpecifiedTypes calls its typed function free_object_types directly (C values, no guest registers) */
static inline void call_free_all_objects_of_specified_types(u32 type_mask) {
    free_object_types(type_mask);
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_copy_words(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

void map_lookupMapIdByGroupAndNumber(u32 map_group, u32 map_number);
/* generated wrapper: map_lookupMapIdByGroupAndNumber_8001708 calls its typed function map_lookupMapIdByGroupAndNumber directly (C values, no guest registers) */
static inline void call_map_lookup_map_id(u32 map_group, u32 map_number) {
    map_lookupMapIdByGroupAndNumber(map_group, map_number);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_set_render_info_lcd_control(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_test_event_flag(u32 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_clear_event_flag(u32 flag) {
    story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
}

/* Finish the warp and prepare the game state to enter the destination map. */
EnterMapOnWarpResult trigger_enter_map_on_warp(void) {
    EnterMapOnWarpResult result;
    GameState *game_state = eToolkit.GameStatePtr;

    /* Release the warp sequence and remove the old map's objects. */
    game_state->Ptr_20 = 0;
    call_free_all_objects_of_specified_types(WARP_OBJECT_TYPE_MASK);

    /* Warp table indices start at one. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 warp_entry = (uintptr_t)warp->WarpDataPtr + (warp->WarpIndex - 1) * WARP_ENTRY_BYTES;
    call_copy_words(warp_entry, (uintptr_t)warp, WARP_ENTRY_BYTES);

    game_state = eToolkit.GameStatePtr;
    call_map_lookup_map_id(game_state->MapGroup, game_state->MapNumber);
    call_set_render_info_lcd_control(WARP_LCD_CONTROL);

    warp = eToolkit.Warp2011bb0_Ptr;
    game_state = eToolkit.GameStatePtr;

    /* Animated warps have already saved the player's return position. */
    if (!call_test_event_flag(WARP_TRANSITION_EVENT_FLAG)) {
        u32 warp_group = warp->MapGroup;
        u32 current_group = game_state->MapGroup;

        if ((warp_group ^ current_group) & MAP_GROUP_INTERNET_BIT) {
            /* Save the return position in the world the player is leaving. */
            if (warp_group & MAP_GROUP_INTERNET_BIT) {
                OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
                game_state->SavedRealWorldX = player->X;
                game_state->SavedRealWorldY = player->Y;
                game_state->SavedRealWorldZ = player->Z;
                game_state->SavedRealWorldFacingDirection = player->FacingDirection;
                game_state->SavedRealWorldMapId = (game_state->MapNumber << 8) | game_state->MapGroup;
            } else {
                OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
                game_state->SavedInternetX = player->X;
                game_state->SavedInternetY = player->Y;
                game_state->SavedInternetZ = player->Z;
                game_state->SavedInternetFacingDirection = player->FacingDirection;
                game_state->SavedInternetMapId = (game_state->MapNumber << 8) | game_state->MapGroup;
            }
        }
    }

    call_clear_event_flag(WARP_TRANSITION_EVENT_FLAG);

    /* Crossings restore the destination world's saved position. */
    u32 transition_type = warp->MapGroupTransitionType;
    u32 x, y, z, facing_direction, target_map_id;

    if (transition_type == MAP_GROUP_TRANSITION_TYPE_INTERNET_TO_REAL_WORLD) {
        x = game_state->SavedRealWorldX;
        y = game_state->SavedRealWorldY;
        z = game_state->SavedRealWorldZ;
        facing_direction = game_state->SavedRealWorldFacingDirection;
        target_map_id = game_state->SavedRealWorldMapId;
    } else if (transition_type == MAP_GROUP_TRANSITION_TYPE_REAL_WORLD_TO_INTERNET) {
        x = game_state->SavedInternetX;
        y = game_state->SavedInternetY;
        z = game_state->SavedInternetZ;
        facing_direction = game_state->SavedInternetFacingDirection;
        target_map_id = game_state->SavedInternetMapId;
    } else {
        /* Same-world warps use the destination from the selected entry. */
        warp->WarpState = WARP_STATE_SAME_WORLD;
        x = warp->X;
        y = warp->Y;
        z = warp->Z;
        facing_direction = warp->FacingDirection;
        target_map_id = warp->MapId;
    }

    game_state->PlayerX = x;
    game_state->PlayerY = y;
    game_state->PlayerZ = z;
    game_state->PlayerFacingDirection = facing_direction;

    u32 target_group = target_map_id & 0xFF;
    u32 target_number = (target_map_id >> 8) & 0xFF;

    /* Restart the map subsystem and record the map we came from. */
    game_state->SubsystemIndex = 0;
    game_state->LastMapNumber = game_state->MapNumber;
    u32 previous_group = game_state->MapGroup;
    result.old_last_map_group = game_state->LastMapGroup;
    game_state->LastMapGroup = previous_group;
    game_state->MapGroup = target_group;
    game_state->MapNumber = target_number;

    /* Restart encounter tracking on the new map. */
    S2001c04 *warp_state = eToolkit.S2001c04_Ptr;
    warp_state->EncounterStepAccumulator = 0;
    warp_state->LastEncounterCheckSteps = 0;

    result.old_map_group = previous_group;
    result.player_z = z;
    result.target_map_id = target_map_id;
    return result;
}

Next map_triggerEnterMapOnWarp_8005C04(void) {
    EnterMapOnWarpResult result = trigger_enter_map_on_warp();
    RETURN_TO_CALLER();
}

/* ── subsystem_launchBBS ── */
u32 reset_req_bbs(u32 slot);
void copy_overworld_player_to_game_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    SUBSYSTEM_BBS = 0x1C, /* cbGameState_80050EC runs gameState_runFrameAndTeardownOnFadeEnd_800555A */
    BBS_FADE = 0xC,
    BBS_FADE_TIMER = 0x10
};

/* Open a bulletin board: request the BBS, remember the current map group,
 * start the screen fade and switch the game state to the BBS subsystem. */
ScreenFadeResult launch_bbs(u32 bbs) {
    GameState *gameState = eToolkit.GameStatePtr;

    reset_req_bbs(bbs);
    gameState->LastMapGroup = gameState->MapGroup;
    gameState->LastMapNumber = gameState->MapNumber;
    copy_overworld_player_to_game_state();
    ScreenFadeResult fade = set_screen_fade(BBS_FADE, BBS_FADE_TIMER, 0);
    gameState->SubsystemIndex = SUBSYSTEM_BBS;
    return fade;
}

/* subsystem_launchBBS(r0 = bulletin board) -> r2, r3 as the screen fade leaves them */
Next subsystem_launchBBS(void) {
    ScreenFadeResult fade = launch_bbs(R0);
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── subsystem_launchReqBBS ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reqBBS_reset_gui_for_entry(u32 index);
/* generated wrapper: reqBBS_init_s_2005780 calls its typed function reqBBS_reset_gui_for_entry directly (C values, no guest registers) */
static inline void call_reqBBS_init_s_2005780(u32 index) {
    reqBBS_reset_gui_for_entry(index);
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_subsystem_launchReqBBS(void) {
    copy_overworld_player_to_game_state();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade_subsystem_launchReqBBS(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0);
}

enum { BBS_FADE_ID = 0xC, BBS_FADE_SPEED = 0x10, SUBSYSTEM_OVERWORLD_SCENE_STEP = 0x30 };

/* subsystem_launchReqBBS: switch to the BBS subsystem.
 * Resets the Request BBS GUI entry, remembers the current map group as the
 * last one (copied as 16 bits, like the original), saves the player's position
 * into the game state, starts a screen fade, then sets the subsystem index so
 * the overworld scene step runs.
 * Returns what the screen fade call leaves. */
ScreenFadeResult launch_req_bbs(u32 initArg) {
    call_reqBBS_init_s_2005780(initArg);

    GameState *state = eToolkit.GameStatePtr;
    *(u16 *)&state->LastMapGroup = *(u16 *)&state->MapGroup;

    call_updatePlayerGameState_800107A_subsystem_launchReqBBS();

    ScreenFadeResult fade = call_SetScreenFade_subsystem_launchReqBBS(BBS_FADE_ID, BBS_FADE_SPEED);

    /* Trigger gamestate_runOverworldSceneStep_80055CE via cbGameState_80050EC. */
    state->SubsystemIndex = SUBSYSTEM_OVERWORLD_SCENE_STEP;

    return fade;
}

/* subsystem_launchReqBBS(r0) -> r2, r3;
 * r4-r7 are restored from the stack by the original's pop. */
Next subsystem_launchReqBBS(void) {
    ScreenFadeResult fade = launch_req_bbs(R0);
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── subsystem_launchShop ── */
enum {
    SHOP_FADE_TYPE = 0xC,       /* screen fade used to leave the map for the shop */
    SHOP_FADE_STEP = 0x10,      /* step value of that fade */
    SHOP_SUBSYSTEM_INDEX = 0x20 /* triggers scenario_finalizeFrameOrRestart_8005642 */
};

u32 init_request_work_area(u32 request_index);
void copy_overworld_player_to_game_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* Switch to the shop subsystem. Remember the map being left, fade the screen
 * out, and set the subsystem index so the scenario loop picks up the shop.
 * Returns the state of the started fade. */
ScreenFadeResult fade_out_to_shop(u32 request_arg) {
    init_request_work_area(request_arg);

    GameState *game_state = eToolkit.GameStatePtr;
    /* map group and number are remembered together in one halfword */
    *(u16 *)&game_state->LastMapGroup = game_state->MapId;

    copy_overworld_player_to_game_state();
    ScreenFadeResult fade = set_screen_fade(SHOP_FADE_TYPE, SHOP_FADE_STEP, 0);

    game_state->SubsystemIndex = SHOP_SUBSYSTEM_INDEX;
    return fade;
}

void launch_shop(u32 request_arg) {
    fade_out_to_shop(request_arg);
}

/* subsystem_launchShop: r0 = request argument, r10 = toolkit pointer.
 * r2 and r3 are left as the screen fade sets them. */
Next subsystem_launchShop(void) {
    ScreenFadeResult fade = fade_out_to_shop(R0);
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── subsystem_launchChipTrader ── */
PackRebuildResult rebuild_pack_and_count_categories(void);

void init_scene_chip_trader(u32 trader_arg);
/* generated wrapper: submenu_initSceneChipTrader calls its typed function init_scene_chip_trader directly (C values, no guest registers) */
static inline void call_submenu_initSceneChipTrader(u32 trader_arg) {
    init_scene_chip_trader(trader_arg);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    CHIP_TRADER_LAUNCHED = 0,
    CHIP_TRADER_TOO_FEW_CHIPS = 1,
    /* GameState subsystem that ticks the frame until the fade finishes */
    SUBSYSTEM_FADE_TRANSITION = 0x24,
    /* SetScreenFade fade id of the chip trader fade-out */
    SCREEN_FADE_CHIP_TRADER = 0xC,
    /* timer of the chip trader fade-out */
    SCREEN_FADE_CHIP_TRADER_TIMER = 0x10
};

/* Outcome of trying to open the chip trader, plus what the last step leaves for the caller. */

/* Open the chip trader if the player has at least `requiredChips` chips to offer.
 * The status is CHIP_TRADER_LAUNCHED, or CHIP_TRADER_TOO_FEW_CHIPS if nothing was started. */
ChipTraderLaunchResult launch_chip_trader(u32 requiredChips) {
    /* The chips the player can offer are the sum of library categories 0, 1 and 5. */
    PackRebuildResult counts = rebuild_pack_and_count_categories();
    s32 availableChips = counts.cat0_count + counts.cat1_count + counts.cat5_count;

    if (availableChips < (s32)requiredChips) {
        /* No fade is started: the caller gets the category 2 and 5 counts in the third and fourth values. */
        ScreenFadeResult noFade = {0, 0, counts.cat2_count, counts.cat5_count, 0, 0};
        return (ChipTraderLaunchResult){CHIP_TRADER_TOO_FEW_CHIPS, noFade};
    }

    call_submenu_initSceneChipTrader(requiredChips);

    /* Remember where the player stands and faces, to restore it afterwards. */
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    gameState->PlayerX = player->X;
    gameState->PlayerY = player->Y;
    gameState->PlayerZ = player->Z;
    gameState->PlayerFacingDirection = player->FacingDirection;

    /* Fade out, then switch to the trader scene. */
    gameState->SubsystemIndex = SUBSYSTEM_FADE_TRANSITION;
    ScreenFadeResult fade = set_screen_fade(SCREEN_FADE_CHIP_TRADER, SCREEN_FADE_CHIP_TRADER_TIMER, counts.cat5_count);
    return (ChipTraderLaunchResult){CHIP_TRADER_LAUNCHED, fade};
}

/* subsystem_launchChipTrader(required chip count) -> flags NZ (Z set if launched) */
Next subsystem_launchChipTrader(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    ChipTraderLaunchResult result = launch_chip_trader(R0);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R0 = result.status, R2 = result.fade.fade_params, R3 = result.fade.slot_offset;
    SET_FLAGS_NZ(result.status);
    RETURN_TO_CALLER();
}

/* ── scene_resetAllStateForNewScene_8005D88 ── */
u32 free_object_types(u32 type_mask);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
void init_battle_fade_gfx_state(void);
void zero_fill_struct200a6a0(void);
void init_effect_state(void);
void init_struct_2001010(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
void reset_scratch_and_set_main_state(void);
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);

enum { SCENE_FREED_OBJECT_TYPES = 0x25 };

/* Clear the scene's state and set up every subsystem for a new scene: free the scene's objects, run the
 * graphics, effect and toolkit setup, then reload the navi's stat boosts. */
void reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(void) {
    eToolkit.GameStatePtr->Ptr_20 = 0;
    free_object_types(SCENE_FREED_OBJECT_TYPES);
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    init_battle_fade_gfx_state();
    zero_fill_struct200a6a0();
    init_effect_state();
    init_struct_2001010();
    reset_scratch_and_set_main_state();
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();
}

Next scene_resetAllStateForNewScene_8005D88(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initFullSetup_8005DBE ── */
u32 free_object_types(u32 type_mask);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
void init_battle_fade_gfx_state(void);
void zero_fill_struct200a6a0(void);
void init_effect_state(void);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
void trigger_s200f348_state(void);
NaviReloadLeftovers reload_navi_stats(u32 bug_value);

enum { BATTLE_FREED_OBJECT_TYPES = 0x25 };

/* Set up everything for a battle: forget the overworld state, free the objects of the overworld, then run the first step
 * of each part in order. */
void battle_setup_sequence_battle_initFullSetup_8005DBE(void) {
    eToolkit.GameStatePtr->Ptr_20 = 0;
    free_object_types(BATTLE_FREED_OBJECT_TYPES);
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    init_battle_fade_gfx_state();
    zero_fill_struct200a6a0();
    init_effect_state();
    init_work_area(false, false);
    trigger_s200f348_state();
    reload_navi_stats(0);
}

/* battle_initFullSetup_8005DBE(r10 = toolkit) -> preserves r4-r12 */
Next battle_initFullSetup_8005DBE(void) {
    battle_setup_sequence_battle_initFullSetup_8005DBE();
    RETURN_TO_CALLER();
}
