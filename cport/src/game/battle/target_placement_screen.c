/*
 * battle/target_placement_screen.c
 * UNSURE: A battle phase in which up to two panels are picked with a cursor, with its own screen, fades and turn
 * order.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_resetBattleState_802A866 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
S20364C0 *battle_state_ptr_get_battleStatePtr(void);
/* generated wrapper: get_battleStatePtr calls its typed function battle_state_ptr_get_battleStatePtr directly (C values, no guest registers) */
static inline S20364C0 *call_get_battleStatePtr(void) {
    return battle_state_ptr_get_battleStatePtr();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    BATTLE_STATE_SIZE = 0x40,
};

/* Reset the battle state: zero the whole struct, then raise its flag at +7. */
void reset_battle_state(void) {
    call_ZeroFillByWord((uintptr_t)call_get_battleStatePtr(), BATTLE_STATE_SIZE);
    call_get_battleStatePtr()->ChipSelectCursorPos = 1;
}

/* battle_resetBattleState_802A866() */
Next battle_resetBattleState_802A866(void) {
    reset_battle_state();
    RETURN_TO_CALLER();
}

/* ── battle_runStateHandlerReadFlag_802A87C ── */
void init_chip_select_battle_chipSelectScreenSetup_802A8A4(S20364C0 *state);
void run_current_step(S20364C0 *state, S20364C0 *stateAddress, u16 *runDialog, u32 *handlerArg, u32 *cursorWord,
                      u32 *carriedValue, u32 *keptWordA, u32 *keptWordB);
void run_next_phase(S20364C0 *phase_state, bool entry_overflow);
S20364C0 *battle_state_ptr_get_battleStatePtr(void);

/* Selectors of off_802A898 (a byte offset; the ROM words, in order: 0x0802a8a5, 0x0802a975, 0x0802a935). */
enum {
    RUN_BATTLE_CHIP_SELECT_SCREEN_SETUP = 0,
    RUN_BATTLE_RUN_CURRENT_STEP_HANDLER = 4,
    RUN_BATTLE_RUN_NEXT_PHASE = 8,
};

/* Run the handler of the chip select screen's state and return its status. */
u32 run_battle_state_battle_runStateHandlerReadFlag_802A87C(void) {
    /* what the handlers leave in these is not read after the call */
    u32 handlerArg = 0;
    u32 cursorWord = 0;
    u32 carriedValue = 0;
    u32 keptWordA = 0;
    u32 keptWordB = 0;
    S20364C0 *screen = battle_state_ptr_get_battleStatePtr();
    switch (screen->JumpOffset00) {
    case RUN_BATTLE_CHIP_SELECT_SCREEN_SETUP:
        init_chip_select_battle_chipSelectScreenSetup_802A8A4(screen);
        break;
    case RUN_BATTLE_RUN_CURRENT_STEP_HANDLER:
        run_current_step(screen, screen, TextScriptBattleRunDialog, &handlerArg, &cursorWord, &carriedValue, &keptWordA,
                         &keptWordB);
        break;
    case RUN_BATTLE_RUN_NEXT_PHASE:
        run_next_phase(screen, false);
        break;
    default: /* past the handler table */
        break;
    }
    return screen->Unk_04;
}

/* battle_runStateHandlerReadFlag_802A87C(no arguments) */
Next battle_runStateHandlerReadFlag_802A87C(void) {
    u32 saved_r5 = R5;
    R0 = run_battle_state_battle_runStateHandlerReadFlag_802A87C();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectScreenSetup_802A8A4 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
void init_sequential_indices(SequentialTilemap *tilemap, u32 first_tile, u32 tile_gfx);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu);

void load_screen_assets_decomp_802B060(void);
/* generated wrapper: decomp_802B060 calls its typed function load_screen_assets_decomp_802B060 directly (C values, no guest registers) */
static inline void call_decomp_802B060(void) {
    load_screen_assets_decomp_802B060();
}

void write_tile_block(u16 *tilemap, u32 tile);
/* generated wrapper: tilemap_writeTileBlock4x3_802B51C calls its typed function write_tile_block directly (C values, no guest registers) */
static inline void call_sub_802B51C(u16 *tilemap, u32 tile) {
    write_tile_block((u16 *)(uintptr_t)tilemap, tile);
}

u32 get_event_flag_list(u8 *list);
/* generated wrapper: getEventFlagList calls its typed function get_event_flag_list directly (C values, no guest registers) */
static inline u32 call_getEventFlagList(u8 *list) {
    return get_event_flag_list(list);
}

u32 queue_bcd_digit_tiles(u32 digit_tiles, u16 *entry_list, S20364C0 *menu);
/* generated wrapper: queueBcdDigitTiles calls its typed function queue_bcd_digit_tiles directly (C values, no guest registers) */
static inline void call_queueBcdDigitTiles_sub_802A8A4(u32 digit_tiles, u16 *entry_list, S20364C0 *menu) {
    queue_bcd_digit_tiles(digit_tiles, entry_list, menu);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_sub_802A8A4(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

enum {
    NAME_FIRST_TILE = 0x9070,       /* first tile entry of the sequential tilemap */
    NAME_TILE_GFX = 0x6008E00,      /* VRAM address given with that tilemap */
    TILE_BLOCK_FIRST_TILE = 0x90D4, /* first tile entry of the 4x3 block */
    SCROLL_PENDING_NONE = 0xFF,
    TARGET_TABLE_INDEX_NONE = 0xFF,
    CHIP_SELECT_STATE_AFTER_SETUP = 4,
    SETUP_UPDATE_HANDLERS = 0x20000 /* battle screen update requested after setup */
};

/* Chip-select state block, layout as this function uses it: the members S20364C0 lacks. */
typedef struct {
    u32 State;
    u8 pad_04[0x1A];
    u16 EventFlagCount;
} ChipSelectSetupRecord;

/* Set up the battle chip-select screen: raise its event flags, load its tiles,
 * reset the state block, draw the chip names and digits, and switch to the next state. */
void init_chip_select_battle_chipSelectScreenSetup_802A8A4(S20364C0 *state) {
    ChipSelectSetupRecord *record = (ChipSelectSetupRecord *)state;

    story_flag_set_from_immediate(EVENT_197 >> 8, EVENT_197 & 0xFF);
    story_flag_set_from_immediate(EVENT_1AD >> 8, EVENT_1AD & 0xFF);

    /* Load the screen's graphics. */
    call_decomp_802B060();
    init_sequential_indices((SequentialTilemap *)unk_2035000, NAME_FIRST_TILE, NAME_TILE_GFX);
    call_sub_802B51C(unk_2035000, TILE_BLOCK_FIRST_TILE);

    record->EventFlagCount = call_getEventFlagList((u8 *)unk_2031000);

    anim_table_read_result anim = read_anim_table_byte(0, dword_8129180);
    state->FirstBattleTutorialStep = anim.index;
    state->Unk_0d = anim.byte;

    state->PulsePhase = 0;
    state->JumpOffset12 = 0;
    state->ScrollPending = SCROLL_PENDING_NONE;
    state->TargetTableIndex = TARGET_TABLE_INDEX_NONE;

    render_chip_select_names(unk_2031000, A_decomp_2032000, (Rec_render_chip_select_names_menu *)state);
    call_queueBcdDigitTiles_sub_802A8A4(A_unk_2030E60, unk_2031000, state);

    record->State = CHIP_SELECT_STATE_AFTER_SETUP;
    call_dispatch_801DACC_sub_802A8A4(SETUP_UPDATE_HANDLERS);
}

/* battle_chipSelectScreenSetup_802A8A4(r5 = chip-select state); r4 to r7 are kept, the other
 * registers and flags are left as the callees leave them. */
Next battle_chipSelectScreenSetup_802A8A4(void) {
    u32 held4 = R4, object = R5, held6 = R6, held7 = R7;
    init_chip_select_battle_chipSelectScreenSetup_802A8A4(G(S20364C0, R5));
    R4 = held4;
    R5 = object;
    R6 = held6;
    R7 = held7;
    RETURN_TO_CALLER();
}

/* ── battle_runNextPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48(u32 mask) {
    run_selected_routines(mask);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

enum {
    PHASE_HUD_FLAGS = 0x820080, /* battle scene setup routines and request bits for the HUD */
    PHASE_HIDE_FLAGS = 0x4,     /* battle screen update handler to run */
    NEXT_PHASE_STEP = 1         /* step the caller continues with */
};

/* The actor lists inside the battle state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u32 AliveActors[20];
    u32 ActorsCopy[];
} BattleActorLists;

/* Start the next battle phase: snapshot the alive actor list and, if it is not empty,
 * update the HUD and reset BG2's horizontal scroll. Then advance the caller's step. */
void run_next_phase(S20364C0 *phase_state, bool entry_overflow) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 actor_count = battle_state->AliveActorTurnIndex;
    u32 list_size = actor_count * sizeof(u32);

    battle_state->Alliance0AliveCount = actor_count;

    if (list_size != 0) {
        BattleActorLists *lists = (BattleActorLists *)battle_state;

        call_CopyWords((uintptr_t)lists->AliveActors, (uintptr_t)lists->ActorsCopy, list_size);
        call_dispatch_801DA48(PHASE_HUD_FLAGS);
        call_eStruct2035280_SetRequestBits_801BECC(PHASE_HUD_FLAGS);
        run_update_handlers_dispatch_801DACC(PHASE_HIDE_FLAGS, entry_overflow);

        eToolkit.RenderInfoPtr->BG2ScrollX = 0;
    }

    phase_state->Unk_04 = NEXT_PHASE_STEP;
}

/* battle_runNextPhase(r5 = phase state) */
Next battle_runNextPhase(void) {
    R2 = 0; /* the empty list's size; the calls made for a non-empty list leave their own value */
    run_next_phase(G(S20364C0, R5), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_runCurrentStepHandler_802A974 ── */
Bg2ScrollStep scroll_bg2_left_step(u32 soundArg, S20364C0 *state);
void pick_two_grid_items(S20364C0 *menu, u32 entry_r2);
WipeTransitionResult bg2_wipe_transition_step(S20364C0 *work);
void run_cursor_state(S20364C0 *object, u32 spawnArg, u32 handlerArg, u32 *spawnResult, u32 *cursorResult);
void update_enemy_entry(S20364C0 *unit);
void wait_for_chatbox(S20364C0 *waiter);
ScaledOamEntry chatbox_waitDrawListMarkers(u32 r2, S20364C0 *object);
ScaledOamEntry draw_next_arrow_oam(S20364C0 *object, u16 *dialogArchive, u32 markerValue);
ScaledOamEntry render_sprite_pair(S20364C0 *list, ObjectHeader *header, u32 carried);
CopyTilesResult advance_phase14_wipe(Rec_wipe_bg2_columns_wipe *wipe);
u32 count_down_wait(S20364C0 *object);

/* Steps of the state machine, as byte offsets into its handler table. */
enum {
    STEP_SCROLL_BG2_LEFT = 0x00,
    STEP_PICK_GRID_ITEMS = 0x04,
    STEP_BG2_WIPE_TRANSITION = 0x08,
    STEP_CURSOR_STATE = 0x0C,
    STEP_REMOVE_SLOT_OBJECTS = 0x10,
    STEP_CHATBOX_WAIT = 0x14,
    STEP_CHATBOX_WAIT_LIST_MARKERS = 0x18,
    STEP_NEXT_ARROW = 0x1C,
    STEP_RENDER_SPRITE_PAIR = 0x20,
    STEP_ADVANCE_PHASE14_WIPE = 0x24,
    STEP_WAIT_COUNTDOWN = 0x28
};

/* Run the current step of the state machine whose control block is `state`.
 * Byte 1 of the block is the step, stored as a byte offset into the handler
 * table (BG2 scroll/wipe, grid picking, chatbox wait, next-arrow OAM, ...).
 * The word pointers hold values carried through the step: each is written only
 * by the steps that produce or restore it. */
void run_current_step(S20364C0 *state, S20364C0 *stateAddress, u16 *runDialog, u32 *handlerArg, u32 *cursorWord,
                      u32 *carriedValue, u32 *keptWordA, u32 *keptWordB) {
    u32 stepArg = *handlerArg;
    u32 entryValue = *carriedValue;
    u32 entryWordA = *keptWordA;
    u32 entryWordB = *keptWordB;

    switch (state->CustMenuState) {
    case STEP_SCROLL_BG2_LEFT: {
        Bg2ScrollStep scrolled = scroll_bg2_left_step(stepArg, state);

        *handlerArg = scrolled.screenOffset;
        *cursorWord = scrolled.lastTileId;
        break;
    }
    case STEP_PICK_GRID_ITEMS:
        pick_two_grid_items(state, stepArg);
        break;
    case STEP_BG2_WIPE_TRANSITION:
        bg2_wipe_transition_step(state);
        break;
    case STEP_CURSOR_STATE:
        run_cursor_state(state, entryValue, stepArg, handlerArg, cursorWord);
        break;
    case STEP_REMOVE_SLOT_OBJECTS:
        update_enemy_entry(state);
        break;
    case STEP_CHATBOX_WAIT:
        wait_for_chatbox(state);
        break;
    case STEP_CHATBOX_WAIT_LIST_MARKERS:
        chatbox_waitDrawListMarkers(stepArg, stateAddress);
        break;
    case STEP_NEXT_ARROW:
        draw_next_arrow_oam(state, runDialog, entryValue);
        *carriedValue = entryValue;
        *keptWordA = entryWordA;
        *keptWordB = entryWordB;
        break;
    case STEP_RENDER_SPRITE_PAIR:
        render_sprite_pair(state, (ObjectHeader *)state, entryValue);
        *carriedValue = entryValue;
        *keptWordA = entryWordA;
        *keptWordB = entryWordB;
        break;
    case STEP_ADVANCE_PHASE14_WIPE: {
        CopyTilesResult lastCopy = advance_phase14_wipe((Rec_wipe_bg2_columns_wipe *)state);

        *carriedValue = entryValue;
        *handlerArg = lastCopy.offset;
        *cursorWord = lastCopy.tile_ptr;
        break;
    }
    case STEP_WAIT_COUNTDOWN:
        count_down_wait(state);
        break;
    default:
        /* past the end of the handler table: not a valid step */
        break;
    }
}

/* battle_runCurrentStepHandler_802A974(r5 = state block); r0-r3 and flags are whatever the handler leaves */
Next battle_runCurrentStepHandler_802A974(void) {
    u32 state = R5;
    run_current_step(G(S20364C0, state), G(S20364C0, state), G(u16, A_TextScriptBattleRunDialog), &R2, &R3, &R4, &R6,
                     &R7);
    R5 = state; /* r5 is preserved across the handler */
    RETURN_TO_CALLER();
}

/* ── ow_scrollBg2LeftStepState ── */
Bg2ScrollStep scroll_bg2_left_step_ow_scrollBg2LeftWriteTiles(S20364C0 *state, u32 soundArg);

enum { SCROLL_STEP_AFTER_LEFT = 4, SCROLL_NOTHING_PENDING = 0xFF };

/* Run one frame of the leftward BG2 scroll. Once the scroll position reaches 0, advance the scroll state;
 * the sub-step is 1 if a further scroll is pending, else 0.
 * Returns the result of scroll_bg2_left_step_ow_scrollBg2LeftWriteTiles(). */
Bg2ScrollStep scroll_bg2_left_step(u32 soundArg, S20364C0 *state) {
    Bg2ScrollStep scroll_step = scroll_bg2_left_step_ow_scrollBg2LeftWriteTiles(state, soundArg);
    Bg2ScrollResult scroll = scroll_step.scroll;

    if (scroll.scrollX == 0) {
        state->CustMenuState = SCROLL_STEP_AFTER_LEFT;
        state->StateHandled = state->ScrollPending != SCROLL_NOTHING_PENDING;
    }
    return scroll_step;
}

Next ow_scrollBg2LeftStepState(void) {
    Bg2ScrollStep scroll_step = scroll_bg2_left_step(R2, G(S20364C0, R5));
    R2 = scroll_step.screenOffset;
    R3 = scroll_step.lastTileId;
    RETURN_TO_CALLER();
}

/* ── battlePickTwoGridItems ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void queue_four_fixed_oam(S20364C0 *object);
void subtract_lookup_value(u32 slot, S20364C0 *object);
void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu);
BcdTilesResult draw_bcd_digit_rows(u32 digit_tiles, u16 *entry_list, S20364C0 *menu);
void run_battle_run_dialog_script(u16 *archive, u32 script_idx);
void show_chatbox_script(u16 *archive, u32 script_idx);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
void cancel_submenu_entry(S20364C0 *menu);
u32 draw_list_row_marker(S20364C0 *list, u32 entryField, u32 preservedValue);
u32 draw_table_anim_if_active(BattleObject *obj, S20364C0 *object_addr);
ScaledOamEntry queue_base_oam_entry(S20364C0 *object);

/* Chip select screen: the cursor grid from which up to two items are picked. */

enum {
    FIRST_PICK_FIELD = 0x10,  /* menu byte holding the list index of the first pick */
    SECOND_PICK_FIELD = 0x11, /* menu byte holding the list index of the second pick */

    NO_PICK = 0xFF,
    EMPTY_ENTRY = 0xFFFF,
    MAX_PICKED_COST = 0x32,

    ITEM_INFO_HALFWORDS = 4,
    ITEM_INFO_COST_HALFWORD = 2,

    VISIBLE_ROWS = 5,
    DIGIT_TILE_BYTES_battlePickTwoGridItems = 0x20, /* size of each queued digit copy, handed on to the sound call */

    CUST_STATE_CONFIRM = 8,
    CUST_STATE_DESCRIPTION = 0x18,
    CUST_STATE_RUN_DIALOG = 0x1C,
    PROMPT_OPEN = 4,

    RUN_DIALOG_SCRIPT = 0,
    ITEM_DESCRIPTION_SOUND = 0x9C,

    /* joypad bits */
    PAD_A = 0x001,
    PAD_B = 0x002,
    PAD_RIGHT = 0x010,
    PAD_LEFT = 0x020,
    PAD_R = 0x100,
    PAD_L = 0x200
};

/* Menu work struct, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x12];
    u16 PickedCost;
    u8 pad_14[0x0E];
    u16 PrevCursorRow;
    u8 pad_24[2];
    u16 PrevScrollTop;
} PickGridRecord;

/* The sprite entry queued last, and the values the list cursor handling reports. */
typedef struct {
    ScaledOamEntry oam;
    u32 lastRow; /* index of the bottom visible row */
    u32 wrap;    /* cursor wrap mode */
} PickGridResult;

static u32 held_keys(void) {
    return eToolkit.JoypadPtr->LowSensitivityHeld;
}

/* List index under the cursor. */
static u32 selected_index(S20364C0 *menu) {
    u32 top = menu->ScrollTop;
    u32 row = menu->Unk_20;
    return top + row;
}

/* Redraw the chip names and the numbers next to them. */
static void redraw_list(S20364C0 *menu) {
    render_chip_select_names(unk_2031000, A_decomp_2032000, (Rec_render_chip_select_names_menu *)menu);
    draw_bcd_digit_rows(A_unk_2030E60, unk_2031000, menu);
}

/* The prompt shown over the grid: A confirms, B takes back the last pick, Left returns. */
static void handle_prompt(S20364C0 *menu, u32 sound_param) {
    queue_four_fixed_oam(menu);

    if (held_keys() & PAD_A) {
        if (menu->ScrollPending == NO_PICK) {
            play_sound_effect(SOUND_CANT_JACK_IN, sound_param);
            return;
        }
        play_sound_effect(SOUND_SELECT_82, sound_param);
        menu->CustMenuState = CUST_STATE_CONFIRM;
        menu->StateHandled = 0;
    } else if (held_keys() & PAD_B) {
        /* remove the most recent pick */
        u32 pick = menu->TargetTableIndex;
        if (pick != NO_PICK) {
            subtract_lookup_value(pick, menu);
            menu->TargetTableIndex = NO_PICK;
        } else {
            pick = menu->ScrollPending;
            if (pick != NO_PICK) {
                subtract_lookup_value(pick, menu);
                menu->ScrollPending = NO_PICK;
            }
        }
        menu->StateHandled = 0;
        redraw_list(menu);
        play_sound_effect(SOUND_EXIT_SUBMENU, DIGIT_TILE_BYTES_battlePickTwoGridItems);
        return;
    }

    /* Left goes back to the grid, but only while a pick slot is still free */
    if (menu->ScrollPending != NO_PICK && menu->TargetTableIndex != NO_PICK) {
        return;
    }
    if (held_keys() & PAD_LEFT) {
        menu->StateHandled = 0;
        play_sound_effect(SOUND_MENU_CUR_MOVE, sound_param);
    }
}

/* A on the grid: put the item under the cursor into the next free pick slot. */
static void pick_selected_item(S20364C0 *menu) {
    bool second = menu->ScrollPending != NO_PICK;

    u32 index = selected_index(menu);
    u32 item = unk_2031000[index];
    u32 cost = 0;
    bool allowed = false;

    if (item != EMPTY_ENTRY) {
        cost = byte_802B5FC[item * ITEM_INFO_HALFWORDS + ITEM_INFO_COST_HALFWORD];
        u32 total = ((PickGridRecord *)menu)->PickedCost + cost;
        allowed = total <= MAX_PICKED_COST && index != menu->ScrollPending && index != menu->TargetTableIndex;
    }

    if (!allowed) {
        play_sound_effect(SOUND_CANT_JACK_IN, EMPTY_ENTRY);
        return;
    }

    if (second) {
        menu->TargetTableIndex = index;
    } else {
        menu->ScrollPending = index;
    }
    menu->JumpOffset12 += cost;
    if (second) {
        menu->StateHandled = PROMPT_OPEN; /* both slots full */
    }

    redraw_list(menu);
    play_sound_effect(SOUND_MENU_SELECT, DIGIT_TILE_BYTES_battlePickTwoGridItems);
}

/* Input handling while the cursor is on the grid. */
static void handle_grid(S20364C0 *menu, u32 sound_param, PickGridResult *result) {
    if (held_keys() & PAD_L) {
        /* run from battle dialog */
        menu->CustMenuState = CUST_STATE_RUN_DIALOG;
        run_battle_run_dialog_script(TextScriptBattleRunDialog, RUN_DIALOG_SCRIPT);
        play_sound_effect(SOUND_UNSELECT_7B, sound_param);
        return;
    }

    if (held_keys() & PAD_R) {
        /* show the description of the item under the cursor */
        u32 item = unk_2031000[selected_index(menu)];
        if (item != EMPTY_ENTRY) {
            show_chatbox_script(eTextScript2030860, item);
            menu->CustMenuState = CUST_STATE_DESCRIPTION;
            play_sound_effect(ITEM_DESCRIPTION_SOUND, sound_param);
        }
        return;
    }

    if (held_keys() & PAD_RIGHT) {
        menu->StateHandled = PROMPT_OPEN;
        play_sound_effect(SOUND_MENU_CUR_MOVE, sound_param);
        return;
    }

    /* move the cursor / scroll the list */
    MenuCursorResult cursor = adjust_menu_cursor(held_keys(), VISIBLE_ROWS, 0, 0, (u8 *)menu);
    result->lastRow = cursor.lastRow;
    result->wrap = cursor.wrap;
    if (cursor.moved != 0) {
        if (menu->ScrollTop != ((PickGridRecord *)menu)->PrevScrollTop) {
            redraw_list(menu);
        } else if (menu->Unk_20 != ((PickGridRecord *)menu)->PrevCursorRow) {
            draw_bcd_digit_rows(A_unk_2030E60, unk_2031000, menu);
        }
        return;
    }

    if (held_keys() & PAD_A) {
        pick_selected_item(menu);
    } else {
        cancel_submenu_entry(menu);
    }
}

/* Per-frame update of the "pick two items from the grid" menu. */
static PickGridResult update_pick_grid_menu(S20364C0 *menu, u32 sound_param, u32 lastRow, u32 wrap) {
    PickGridResult result;
    result.lastRow = lastRow;
    result.wrap = wrap;

    ((PickGridRecord *)menu)->PrevScrollTop = menu->ScrollTop;
    ((PickGridRecord *)menu)->PrevCursorRow = menu->Unk_20;

    if (menu->StateHandled != 0) {
        handle_prompt(menu, sound_param);
    } else {
        handle_grid(menu, sound_param, &result);
    }

    /* draw both pick slots, the cursor (grid only) and the menu sprite */
    draw_list_row_marker(menu, FIRST_PICK_FIELD, 0);
    draw_list_row_marker(menu, SECOND_PICK_FIELD, 0);
    if (menu->StateHandled == 0) {
        draw_table_anim_if_active((BattleObject *)menu, menu);
    }
    result.oam = queue_base_oam_entry(menu);
    return result;
}

void pick_two_grid_items(S20364C0 *menu, u32 sound_param) {
    update_pick_grid_menu(menu, sound_param, 0, 0);
}

/* battlePickTwoGridItems(r5 = menu work struct, r10 = toolkit, r2 = passed on to the sound call) */
Next battlePickTwoGridItems(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    PickGridResult result = update_pick_grid_menu(G(S20364C0, R5), R2, R9, R12);
    R2 = result.oam.layer;
    R3 = result.oam.order;
    R9 = result.lastRow;
    R12 = result.wrap;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_bg2WipeTransitionStep ── */
WipeBg2Frame wipe_bg2_frame(Rec_wipe_bg2_columns_wipe *wipe);

enum {
    WIPE_DONE_SCROLL_X = 120, /* BG2 scroll at which the column wipe is complete */
    STATE_AFTER_WIPE = 0xC    /* transition state entered once the wipe is done */
};

#define UINT32_LARGEST 0xFFFFFFFFu
#define INT32_SIGN_BIT 0x80000000u
#define INT32_LARGEST  0x7FFFFFFFu

/* Pick two addends whose addition produces the requested carry and overflow. */
static void flag_addends(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        *a = overflow ? INT32_SIGN_BIT : UINT32_LARGEST;
        *b = overflow ? INT32_SIGN_BIT : 1;
    } else {
        *a = overflow ? INT32_LARGEST : 0;
        *b = overflow ? 1 : 0;
    }
}

/* Run one frame of the BG2 column wipe. Once it has finished, move the transition
 * to its next state and load the entry of the 0x2031000 table selected by ScrollPending.
 * last_copy receives what the wipe's last column copy left behind. */
static WipeTransitionResult run_wipe_transition_frame(S20364C0 *work, CopyTilesResult *last_copy) {
    WipeBg2Frame frame = wipe_bg2_frame((Rec_wipe_bg2_columns_wipe *)work);
    u32 scroll_x = frame.wipe.scroll_x;
    WipeTransitionResult result;

    *last_copy = frame.last_copy;

    if (scroll_x != WIPE_DONE_SCROLL_X) {
        /* Still wiping: report the carry and overflow of the end-of-wipe comparison. */
        bool carry = scroll_x >= WIPE_DONE_SCROLL_X;
        bool overflow = (((scroll_x ^ WIPE_DONE_SCROLL_X) & (scroll_x ^ (scroll_x - WIPE_DONE_SCROLL_X))) >> 31) != 0;

        flag_addends(carry, overflow, &result.addA, &result.addB);
        return result;
    }

    work->CustMenuState = STATE_AFTER_WIPE;
    work->StateHandled = 0;
    work->CustMenuStep = 0;

    work->ChipSelectCursorPos = unk_2031000[work->ScrollPending];

    flag_addends(false, false, &result.addA, &result.addB);
    return result;
}

WipeTransitionResult bg2_wipe_transition_step(S20364C0 *work) {
    CopyTilesResult last_copy;

    return run_wipe_transition_frame(work, &last_copy);
}

Next ow_bg2WipeTransitionStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult last_copy;
    run_wipe_transition_frame(G(S20364C0, saved_r5), &last_copy);
    R4 = saved_r4;
    R5 = saved_r5;
    R2 = last_copy.offset;
    R3 = last_copy.tile_ptr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCursorStateHandler_802ABF4 ── */
SpawnEnemyStepResult spawn_enemy_step_full(S20364C0 *spawner, u32 slotOffsetOrFlags, u32 recordSizeOrEntry,
                                           u32 bubbleSource);
u32 update_panel_target_cursor(S20364C0 *menu, u32 r2);

/* The object's state byte is a byte offset into the two-entry handler table. */
enum { CURSOR_STATE_SPAWN_ENEMY = 0, CURSOR_STATE_PANEL_TARGET = 4 };

/* Run the handler for the object's current cursor state. Each handler has its
 * own result slot; the slot of the handler that does not run is not written.
 * bubble_source is set from the last spawn_enemy_step_full call; it stays as it is when there is none. */
void run_cursor_state_with_bubble_source(S20364C0 *object, u32 spawnArg, u32 handlerArg, u32 *spawnResult,
                                         u32 *cursorResult, u32 *bubble_source) {
    switch (object->StateHandled) {
    case CURSOR_STATE_SPAWN_ENEMY:
        SpawnEnemyStepResult step_result = spawn_enemy_step_full(object, handlerArg, *cursorResult, spawnArg);
        *bubble_source = step_result.bubbleSource;
        *cursorResult = step_result.recordSizeOrEntry;
        *spawnResult = step_result.slotOffsetOrFlags;
        break;
    case CURSOR_STATE_PANEL_TARGET:
        *cursorResult = update_panel_target_cursor(object, handlerArg);
        *spawnResult = PANEL_Y_ORIGIN;
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* The same for callers that do not need bubble_source. */
void run_cursor_state(S20364C0 *object, u32 spawnArg, u32 handlerArg, u32 *spawnResult, u32 *cursorResult) {
    u32 bubble_source = 0;
    run_cursor_state_with_bubble_source(object, spawnArg, handlerArg, spawnResult, cursorResult, &bubble_source);
}

/* battle_dispatchCursorStateHandler_802ABF4(r5 = object); all results are whatever the handler leaves */
Next battle_dispatchCursorStateHandler_802ABF4(void) {
    run_cursor_state_with_bubble_source(G(S20364C0, R5), R4, R2, &R2, &R3, &R4);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyForSlotTick_802AC10 ── */
DecompressedEnemySpawn spawn_enemy_with_sprite(u32 enemy_id);
BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
ObjectFlags2Update set_flag_80000_update(BattleObject *object);

enum {
    ENEMY_SLOT_COUNT = 2,            /* at most this many enemies are spawned */
    ENEMY_IDS_PER_CURSOR_POS = 6,    /* enemy ids in each cursor position's group */
    SPAWNED_CHIP_COUNT = 2,          /* written to both selection counts after a spawn */
    SPRITE_ACTION_READY = 1,         /* the sprite's action once it can be used */
    MENU_STATE_ENEMY_SPAWNED = 0x28, /* phase that follows the spawn */
    MENU_STATE_HANDLED_SPAWNED = 4,  /* state-handled byte for that phase; clears the step */
    SPAWNED_WAIT_FRAMES = 8,
};

/* Spawn the enemy for the current slot (at most two slots), then wait for its
 * sprite to report state 1 before moving on to the next phase. The values passed
 * in are returned unchanged on the paths that do not replace them. */
SpawnEnemyStepResult spawn_enemy_step_full(S20364C0 *spawner, u32 slotOffsetOrFlags, u32 recordSizeOrEntry,
                                           u32 bubbleSource) {
    SpawnEnemyStepResult result = {slotOffsetOrFlags, recordSizeOrEntry, bubbleSource};

    if (spawner->CustMenuStep == 0) {
        spawner->CustMenuStep = 1;

        if (spawner->Unk_05 >= ENEMY_SLOT_COUNT) {
            /* No slots left: reset the phase */
            spawner->CustMenuState = 0;
            spawner->StateHandledAndCustMenuStep = 0;
            return result;
        }

        u32 enemyId = (spawner->ChipSelectCursorPos - 1) * ENEMY_IDS_PER_CURSOR_POS + 1;
        DecompressedEnemySpawn spawn = spawn_enemy_with_sprite(enemyId);
        result.recordSizeOrEntry = spawn.record_size_or_entry;
        result.bubbleSource = spawn.bubble_source;

        /* Remember the spawned object and its sprite value in the slot tables */
        (&spawner->ConfirmCount)[spawner->Unk_05] = spawn.spawned.object;
        result.slotOffsetOrFlags = spawner->Unk_05 + offsetof(S20364C0, Unk_0a);
        (&spawner->Unk_0a)[spawner->Unk_05] = spawn.spawned.sprite;

        spawner->NumChipsSelected = SPAWNED_CHIP_COUNT;
        spawner->Unk_09 = SPAWNED_CHIP_COUNT;
    }

    BattleObject *sprite = get_enemy_sprite_by_slot(spawner);

    if (sprite->CurAction != SPRITE_ACTION_READY) {
        /* Still waiting */
        return result;
    }

    sprite->PanelXY = 0;
    result.slotOffsetOrFlags = set_flag_80000_update(sprite).flags2;

    spawner->CustMenuState = MENU_STATE_ENEMY_SPAWNED;
    spawner->StateHandledAndCustMenuStep = MENU_STATE_HANDLED_SPAWNED;
    spawner->WaitTimer = SPAWNED_WAIT_FRAMES;

    return result;
}

u32 spawn_enemy_step(S20364C0 *spawner, u32 bubbleSource, u32 slotOffsetOrFlags) {
    return spawn_enemy_step_full(spawner, slotOffsetOrFlags, 0, bubbleSource).slotOffsetOrFlags;
}

Next battle_spawnEnemyForSlotTick_802AC10(void) {
    SpawnEnemyStepResult result = spawn_enemy_step_full(G(S20364C0, R5), R2, R3, R4);
    R2 = result.slotOffsetOrFlags;
    R3 = result.recordSizeOrEntry;
    R4 = result.bubbleSource;
    RETURN_TO_CALLER();
}

/* ── battle_panelTargetCursorUpdate ── */
void play_sound_effect_66(u32 sound_param);
PanelQuery query_panel(u32 panelX, u32 panelY);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
ObjectFlags2Update set_flag_80000_update(BattleObject *object);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
void place_enemy_on_slot_panel(S20364C0 *slot_record);

/* Button bits of Joypad_LowSensitivityHeld */
#define CURSOR_KEY_A     0x01
#define CURSOR_KEY_B     0x02
#define CURSOR_KEY_RIGHT 0x10
#define CURSOR_KEY_LEFT  0x20
#define CURSOR_KEY_UP    0x40
#define CURSOR_KEY_DOWN  0x80

/* A panel can be targeted if none of the blocking bits are set and the required bit is */
#define TARGET_PANEL_BLOCKING_FLAGS 0x0F800000
#define TARGET_PANEL_REQUIRED_FLAG  0x10

enum {
    CURSOR_LAST_COLUMN = 3,
    CURSOR_LAST_ROW = 3,
    TARGET_PICKS_NEEDED = 2,
    NO_TARGET_TABLE_INDEX = 0xFF,
    TARGET_CONFIRM_TEXT_SCRIPT = 0x28,
    STATE_TARGET_PICKED = 0x0C,
    STATE_TARGET_CANCELLED = 0x10,
    STATE_TARGET_MESSAGE = 0x14
};

static void set_targeting_state(S20364C0 *menu, u32 state) {
    menu->CustMenuState = state;
    menu->StateHandledAndCustMenuStep = 0;
}

/* One frame of picking a panel with the cursor.
 * NumChipsSelected is the cursor's panel column and Unk_09 its panel row.
 * sound_param is handed on to the sound routines.
 * Returns the joypad address; if the A button was handled, the index last
 * range-checked by the panel lookup, or all ones after the message was started. */
u32 update_panel_target_cursor(S20364C0 *menu, u32 sound_param) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 keys = joypad->LowSensitivityHeld;
    u32 lookup_value = (uintptr_t)joypad;

    /* A direction that would leave the 3x3 area falls through to the next key */
    if ((keys & CURSOR_KEY_UP) && menu->Unk_09 > 1) {
        menu->Unk_09--;
        play_sound_effect_66(sound_param);
    } else if ((keys & CURSOR_KEY_DOWN) && menu->Unk_09 < CURSOR_LAST_ROW) {
        menu->Unk_09++;
        play_sound_effect_66(sound_param);
    } else if ((keys & CURSOR_KEY_LEFT) && menu->NumChipsSelected > 1) {
        menu->NumChipsSelected--;
        play_sound_effect_66(sound_param);
    } else if ((keys & CURSOR_KEY_RIGHT) && menu->NumChipsSelected < CURSOR_LAST_COLUMN) {
        menu->NumChipsSelected++;
        play_sound_effect_66(sound_param);
    } else if (keys & CURSOR_KEY_A) {
        PanelQuery panel = query_panel(menu->NumChipsSelected, menu->Unk_09);
        u32 panel_sound_param = A__object_getPanelDataOffset + 1;
        lookup_value = panel.checkedIndex;

        if ((panel.lookup.flags & TARGET_PANEL_BLOCKING_FLAGS) != 0 ||
            (panel.lookup.flags & TARGET_PANEL_REQUIRED_FLAG) == 0) {
            play_sound_effect(SOUND_CANT_JACK_IN, panel_sound_param);
        } else {
            BattleObject *enemy = get_enemy_sprite_by_slot(menu);
            u32 enemy_flags2 = set_flag_80000_update(enemy).flags2;
            play_sound_effect(SOUND_SELECT_67, enemy_flags2);

            u32 picks = menu->Unk_05 + 1;
            menu->Unk_05 = picks;

            u32 table_index = NO_TARGET_TABLE_INDEX;
            if (picks < TARGET_PICKS_NEEDED) {
                table_index = menu->TargetTableIndex;
            }

            if (table_index == NO_TARGET_TABLE_INDEX) {
                /* Second pick, or no table entry: show the message */
                chatbox_runScript_impl(TextScript8736D74, TARGET_CONFIRM_TEXT_SCRIPT);
                lookup_value = -1; /* what the chatbox setup leaves behind */
                set_targeting_state(menu, STATE_TARGET_MESSAGE);
            } else {
                menu->ChipSelectCursorPos = unk_2031000[table_index];
                set_targeting_state(menu, STATE_TARGET_PICKED);
            }
        }
    } else if (keys & CURSOR_KEY_B) {
        play_sound_effect(SOUND_UNSELECT_68, sound_param);
        set_targeting_state(menu, STATE_TARGET_CANCELLED);
    }

    /* Draw the cursor: put the slot's enemy on the chosen panel */
    place_enemy_on_slot_panel(menu);
    return lookup_value;
}

/* battle_panelTargetCursorUpdate(r2, r5 = targeting menu, r10 = toolkit)
 * r0-r2 and the flags are left as the callees leave them. */
Next battle_panelTargetCursorUpdate(void) {
    u32 saved4 = R4, menu = R5, saved6 = R6, saved7 = R7;
    R3 = update_panel_target_cursor(G(S20364C0, R5), R2);
    R2 = PANEL_Y_ORIGIN;
    R4 = saved4;
    R5 = menu;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_stepRemoveSlotObjects_802AD84 ── */
BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
u32 set_object_flag2_8000(BattleObject *object);
SpriteQueuePopResult pop_sprite_queue_entry(u32 r2, u32 r8);
void object_set_flag_80000(BattleObject *object);

enum {
    STEP_SET_UP_NEXT_SLOT = 0x28, /* step entered for the next lower slot */
    NEXT_SLOT_WAIT_FRAMES = 8
};

/* Per-frame battle step that removes the enemy in the current slot. The first time
 * (step flag clear) the enemy is marked uncounted, flagged, and taken out of the battle counts.
 * Once the enemy object is inactive, the step either moves on to the next lower slot or,
 * at slot 0, resets the step bytes. Later accesses go through the object returned by the
 * first lookup, as the original does.
 * `carry` holds scratch values that the flag call and the sprite queue pop may change. */
static SpriteQueuePopResult remove_slot_step(S20364C0 *unit, SpriteQueuePopResult carry) {
    BattleObject *sprite;

    if (unit->CustMenuStep == 0) {
        BattleState *battle;

        unit->CustMenuStep = 1;
        sprite = get_enemy_sprite_by_slot(unit);
        unit = (S20364C0 *)sprite;
        sprite->AIDataPtr->IsUncountedActor = 1;
        carry.entry_value = set_object_flag2_8000(sprite);

        /* Remove the enemy from the battle counts. */
        battle = eToolkit.BattleStatePtr;
        battle->AllianceEntryCount--;
        battle->AliveActorTurnIndex--;
    }

    /* Wait until the enemy object is inactive. */
    sprite = get_enemy_sprite_by_slot(unit);
    if (sprite->Flags != 0) {
        return carry;
    }

    /* A nonzero per-slot byte means a sprite queue entry may need popping. */
    if ((&unit->Unk_0a)[unit->Unk_05] != 0) {
        carry = pop_sprite_queue_entry(carry.entry_value, carry.record_address);
    }

    if (unit->Unk_05 == 0) {
        /* Last slot done: reset the step bytes. */
        unit->CustMenuState = 0;
        unit->StateHandledAndCustMenuStep = 0;
        return carry;
    }

    /* Go to the next lower slot: save that enemy's panel position and clear it. */
    unit->Unk_05--;
    sprite = get_enemy_sprite_by_slot(unit);
    unit->NumChipsSelected = sprite->PanelX;
    unit->Unk_09 = sprite->PanelY;
    sprite->PanelXY = 0;
    object_set_flag_80000(sprite);
    unit->CustMenuState = STEP_SET_UP_NEXT_SLOT;
    unit->WaitTimer = NEXT_SLOT_WAIT_FRAMES;
    return carry;
}

/* Entry point for C callers, which do not use the carried scratch values. */
void update_enemy_entry(S20364C0 *unit) {
    SpriteQueuePopResult unused = {0, 0, 0};

    remove_slot_step(unit, unused);
}

Next battle_stepRemoveSlotObjects_802AD84(void) {
    SpriteQueuePopResult entry = {R2, R3, R8};
    SpriteQueuePopResult res = remove_slot_step(G(S20364C0, R5), entry);
    R2 = res.entry_value;
    R3 = res.count_or_bank;
    R8 = res.record_address;
    RETURN_TO_CALLER();
}

/* ── object_waitCountdownStep ── */
void place_enemy_on_slot_panel(S20364C0 *slot_record);

enum { WAIT_DONE_STATE = 0x0C, WAIT_DONE_STEP = 4 };

/* Count one frame off the object's wait timer. When it runs out, move the object on to its next
 * state and place the enemy on its panel. Returns the frames remaining. */
u32 count_down_wait(S20364C0 *object) {
    u32 frames_left = --object->WaitTimer;

    if (frames_left == 0) {
        object->CustMenuState = WAIT_DONE_STATE;
        object->StateHandledAndCustMenuStep = WAIT_DONE_STEP;
        place_enemy_on_slot_panel(object);
    }
    return frames_left;
}

/* What the wait leaves in r2: the placement of its last frame ends with the panels' origin there. */
static u32 wait_second_value(u32 frames_left, u32 unchanged) {
    return frames_left == 0 ? PANEL_Y_ORIGIN : unchanged;
}

/* object_waitCountdownStep(r5 = object) -> r0 = frames remaining, with the flags of the count */
Next object_waitCountdownStep(void) {
    u32 object = R5;
    R0 = count_down_wait(G(S20364C0, object));
    R2 = wait_second_value(R0, R2);
    R5 = object;
    SET_FLAGS_CMP(R0 + 1, 1);
    RETURN_TO_CALLER();
}

/* ── ow_chatboxWaitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_ow_chatboxWaitStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_ow_chatboxWaitStep(void) {
    return chatbox_get_state();
}

BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
/* generated wrapper: battle_getEnemySpriteBySlot calls its typed function get_enemy_sprite_by_slot directly (C values, no guest registers) */
static inline BattleObject *call_battle_getEnemySpriteBySlot_ow_chatboxWaitStep(S20364C0 *object) {
    return get_enemy_sprite_by_slot(object);
}

ObjectFlags2Update set_flag_80000_update(BattleObject *object);

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

enum {
    CHATBOX_WAIT_FLAG = 0x20,         /* chatbox event flag that gates this step */
    WAITER_STEP_PREPARE_ENEMY = 0x10, /* step held while the enemy sprite is set up */
    WAITER_STEP_AFTER_SETUP = 0xC,    /* step once the enemy sprite is set up */
    WAITER_SUBSTEP_AFTER_SETUP = 4,
    WAITER_STATE_WORD_NO_CHAT = 8 /* whole state word: new state, step and timer cleared */
};

/* Wait for the chatbox flag. If the chatbox state is nonzero, step back one
 * enemy slot, save and clear the panel position of that enemy's sprite, and set
 * its 0x80000 flag. Otherwise switch the waiting object to its next state.
 * Either way, hide the chatbox.
 * flags2 is set from the last object_set_flag_80000 call; it stays as it is when there is none. */
void wait_for_chatbox_with_flags2(S20364C0 *waiter, u32 *flags2) {
    if (call_chatbox_mask_eFlags2009F38_ow_chatboxWaitStep(CHATBOX_WAIT_FLAG)) {
        return;
    }

    if (call_chatbox_GetState_8045F4C_ow_chatboxWaitStep() != 0) {
        BattleObject *sprite;

        waiter->CustMenuState = WAITER_STEP_PREPARE_ENEMY;
        waiter->StateHandledAndCustMenuStep = 0;
        waiter->Unk_05--; /* enemy slot */

        sprite = call_battle_getEnemySpriteBySlot_ow_chatboxWaitStep(waiter);
        waiter->NumChipsSelected = sprite->PanelX; /* saved panel column */
        waiter->Unk_09 = sprite->PanelY;           /* saved panel row */
        sprite->PanelXY = 0;
        *flags2 = set_flag_80000_update(sprite).flags2;

        waiter->CustMenuState = WAITER_STEP_AFTER_SETUP;
        waiter->StateHandledAndCustMenuStep = WAITER_SUBSTEP_AFTER_SETUP;
    } else {
        /* one word-wide store over the state, step and timer fields */
        *(u32 *)waiter = WAITER_STATE_WORD_NO_CHAT;
    }

    call_chatbox_8040818();
}

/* The same for callers that do not need flags2. */
void wait_for_chatbox(S20364C0 *waiter) {
    u32 flags2 = 0;
    wait_for_chatbox_with_flags2(waiter, &flags2);
}

/* ow_chatboxWaitStep(r5 = waiting object); r0-r2 and flags are as the last callee leaves them */
Next ow_chatboxWaitStep(void) {
    u32 waiter = R5;
    wait_for_chatbox_with_flags2(G(S20364C0, R5), &R2);
    R5 = waiter;
    RETURN_TO_CALLER();
}

/* ── battle_chatboxWaitDrawListMarkers_802AE5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_chatboxWaitDrawListMarkers_802AE5C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 draw_list_row_marker(S20364C0 *list, u32 entryField, u32 preservedValue);
ScaledOamEntry queue_base_oam_entry(S20364C0 *object);

enum {
    CHATBOX_WAIT_FLAG_battle_chatboxWaitDrawListMarkers_802AE5C =
        0x80,               /* chatbox flag that holds off the step change */
    WAIT_DONE_SOUND = 0x9E, /* sound played once the flag is clear */
    MENU_STATE_AFTER_WAIT = 4,
    FIRST_MARKER_ENTRY_FIELD = 0x10, /* which stored list entry each marker surrounds */
    SECOND_MARKER_ENTRY_FIELD = 0x11
};

/* Chatbox wait tick: once chatbox flag 0x80 is clear, play a sound and advance the
 * menu state. Every tick, draw both list row markers and queue the menu's OAM entry.
 * Returns the result of queue_base_oam_entry(). */
ScaledOamEntry chatbox_waitDrawListMarkers(u32 soundParam, S20364C0 *menuAddress) {
    /* The exported interface takes the menu state as a plain address, so it is
     * converted here; removing this needs the callers to pass an S20364C0 *. */
    S20364C0 *menu = menuAddress;

    if (call_chatbox_mask_eFlags2009F38_battle_chatboxWaitDrawListMarkers_802AE5C(
            CHATBOX_WAIT_FLAG_battle_chatboxWaitDrawListMarkers_802AE5C)) {
        play_sound_effect(WAIT_DONE_SOUND, soundParam);
        menu->CustMenuState = MENU_STATE_AFTER_WAIT;
    }
    /* the marker routine only hands its last argument back, and nothing here uses it */
    draw_list_row_marker(menu, FIRST_MARKER_ENTRY_FIELD, 0);
    draw_list_row_marker(menu, SECOND_MARKER_ENTRY_FIELD, 0);
    return queue_base_oam_entry(menu);
}

/* battle_chatboxWaitDrawListMarkers_802AE5C: 0802AE5C-0802AE84 THUMB */
Next battle_chatboxWaitDrawListMarkers_802AE5C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ScaledOamEntry oam_entry = chatbox_waitDrawListMarkers(R2, G(S20364C0, R5));
    R2 = oam_entry.layer;
    R3 = oam_entry.order;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_drawNextArrowOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

void run_battle_run_dialog_script(u16 *archive, u32 script_idx);
u32 draw_list_row_marker(S20364C0 *list, u32 entryField, u32 callerR4);
ScaledOamEntry queue_base_oam_entry(S20364C0 *object);

/* Chatbox event flag tested before the arrow updates its state */
enum {
    CHATBOX_FLAG_BUSY = 0x80,
};

/* Arrow object state indices */
enum {
    ARROW_STATE_CHATBOX_ACTIVE = 4,    /* chatbox is showing text: keep waiting */
    ARROW_STATE_DIALOG_STARTED = 0x20, /* chatbox idle: dialog script was started */
};

/* Text script index of the battle run dialog played when the chatbox is idle */
enum {
    BATTLE_RUN_DIALOG_SCRIPT = 1,
};

/* Entry fields of the list whose row markers are drawn for the arrow */
enum {
    LIST_ROW_MARKER_FIRST_ENTRY_FIELD = 0x10,
    LIST_ROW_MARKER_SECOND_ENTRY_FIELD = 0x11,
};

/* Update the arrow object's state according to the chatbox, then draw the two list row markers and
 * queue the arrow's OAM entry. The marker value is handed from the first marker drawing to the second.
 * Returns the result of queue_base_oam_entry(). */
ScaledOamEntry draw_next_arrow_oam(S20364C0 *object, u16 *dialogArchive, u32 markerValue) {
    if (call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_BUSY)) {
        if (call_chatbox_GetState_8045F4C() != 0) {
            object->CustMenuState = ARROW_STATE_CHATBOX_ACTIVE;
        } else {
            /* chatbox idle: run battle dialog script */
            run_battle_run_dialog_script(dialogArchive, BATTLE_RUN_DIALOG_SCRIPT);
            object->CustMenuState = ARROW_STATE_DIALOG_STARTED;
        }
    }

    markerValue = draw_list_row_marker(object, LIST_ROW_MARKER_FIRST_ENTRY_FIELD, markerValue);
    draw_list_row_marker(object, LIST_ROW_MARKER_SECOND_ENTRY_FIELD, markerValue);
    return queue_base_oam_entry(object);
}

Next object_drawNextArrowOam(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    ScaledOamEntry oam_entry = draw_next_arrow_oam(G(S20364C0, R5), G(u16, A_TextScriptBattleRunDialog), R4);
    R2 = oam_entry.layer;
    R3 = oam_entry.order;
    R4 = saved4, R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── object_renderSpritePair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_object_renderSpritePair(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 draw_list_row_marker(S20364C0 *list, u32 entryField, u32 callerR4);
ScaledOamEntry queue_base_oam_entry(S20364C0 *object);

enum {
    CHATBOX_RENDER_FLAG = 0x80,      /* chatbox flag tested before drawing */
    OBJECT_INDEX_NO_CHATBOX = 0x24,  /* object index used while that flag is clear */
    MARKER_ENTRY_FIELD_FIRST = 0x10, /* entry field of the first row marker */
    MARKER_ENTRY_FIELD_SECOND = 0x11 /* entry field of the second row marker */
};

/* Draw the two list row markers of the object, then queue its OAM entry.
 * While the chatbox flag is clear, the object's index is first set to OBJECT_INDEX_NO_CHATBOX.
 * header is the same object as list. carried is handed through both marker draws.
 * Returns the result of queue_base_oam_entry(). */
ScaledOamEntry render_sprite_pair(S20364C0 *list, ObjectHeader *header, u32 carried) {
    if (call_chatbox_mask_eFlags2009F38_object_renderSpritePair(CHATBOX_RENDER_FLAG)) {
        header->Index = OBJECT_INDEX_NO_CHATBOX;
    }

    carried = draw_list_row_marker(list, MARKER_ENTRY_FIELD_FIRST, carried);
    draw_list_row_marker(list, MARKER_ENTRY_FIELD_SECOND, carried);

    return queue_base_oam_entry(list);
}

/* object_renderSpritePair(r5 = object) */
Next object_renderSpritePair(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ScaledOamEntry oam_entry = render_sprite_pair(G(S20364C0, R5), G(ObjectHeader, R5), R4);
    R2 = oam_entry.layer;
    R3 = oam_entry.order;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_advancePhase14Wipe ── */
WipeBg2Frame wipe_bg2_frame(Rec_wipe_bg2_columns_wipe *wipe);
u32 battle_state_goto_phase14(void);

enum {
    WIPE_FINISHED_SCROLL_X = 120, /* BG2 scroll at which the column wipe is complete */
    WIPE_DONE_NEXT_STATE = 8      /* written to the record's first byte once the wipe has finished */
};

/* Run one step of the BG2 column wipe. Once the scroll reaches its end, move the battle
 * to phase 14 and write the next state byte.
 * Returns what the last column copy of the wipe left behind. */
CopyTilesResult advance_phase14_wipe(Rec_wipe_bg2_columns_wipe *wipe) {
    WipeBg2Frame frame = wipe_bg2_frame(wipe);

    if (frame.wipe.scroll_x == WIPE_FINISHED_SCROLL_X) {
        battle_state_goto_phase14();
        /* layout as this function uses it: the state byte is the record's first byte */
        *(u8 *)wipe = WIPE_DONE_NEXT_STATE;
    }
    return frame.last_copy;
}

Next battle_advancePhase14Wipe(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult last_copy = advance_phase14_wipe(G(Rec_wipe_bg2_columns_wipe, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R2 = last_copy.offset;
    R3 = last_copy.tile_ptr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyDecompressSprite ── */
u8 *lookup_enemy_struct1(u32 enemy_index);
bool decompress_sprite(u32 category, u32 index);
EnemyObjectSpawnOutcome spawn_enemy_object_outcome(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                                                   BattleObject *bubbleSource, u32 counterDisabled);

enum { ENEMY_SPAWN_PANEL_X = 2, ENEMY_SPAWN_PANEL_Y = 2, ENEMY_SPAWN_ALLIANCE = 0, ENEMY_SPAWN_COUNTER_DISABLED = 0 };

/* Decompress the enemy's sprite, then spawn its battle object. */
DecompressedEnemySpawn spawn_enemy_with_sprite(u32 enemy_id) {
    /* The first two bytes of the enemy's struct select its sprite. */
    u8 *enemy_info = lookup_enemy_struct1(enemy_id);
    u32 sprite_index = enemy_info[1];
    u32 sprite_category = enemy_info[0];
    bool sprite_loaded = decompress_sprite(sprite_category, sprite_index);

    EnemyObjectSpawnOutcome outcome = spawn_enemy_object_outcome(
        enemy_id, ENEMY_SPAWN_PANEL_X, ENEMY_SPAWN_PANEL_Y, ENEMY_SPAWN_ALLIANCE, NULL, ENEMY_SPAWN_COUNTER_DISABLED);

    DecompressedEnemySpawn result = {{outcome.object, sprite_loaded}, outcome.record_size_or_entry, 0};
    return result;
}

SpawnedEnemy spawn_enemy_decompress_sprite(u32 enemy_id) {
    return spawn_enemy_with_sprite(enemy_id).spawned;
}

/* battle_spawnEnemyDecompressSprite(r0 = enemy id) -> r0 = spawn result, r1 = sprite result.
 * r5-r7 are saved and restored around the spawn. */
Next battle_spawnEnemyDecompressSprite(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    DecompressedEnemySpawn result = spawn_enemy_with_sprite(R0);
    R0 = result.spawned.object;
    R1 = result.spawned.sprite;
    R3 = result.record_size_or_entry;
    R4 = result.bubble_source;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_placeEnemyOnSlotPanel_802AF0E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
/* generated wrapper: battle_getEnemySpriteBySlot calls its typed function get_enemy_sprite_by_slot directly (C values, no guest registers) */
static inline BattleObject *call_battle_getEnemySpriteBySlot_sub_802AF0E(S20364C0 *object) {
    return get_enemy_sprite_by_slot(object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

/* Place the enemy belonging to this slot record on the record's panel, then
 * recompute its coordinates from that panel. */
void place_enemy_on_slot_panel(S20364C0 *slot_record) {
    BattleObject *enemy = call_battle_getEnemySpriteBySlot_sub_802AF0E(slot_record);

    u8 panel_x = slot_record->NumChipsSelected;
    enemy->PanelX = panel_x;
    enemy->FuturePanelX = panel_x;

    u8 panel_y = slot_record->Unk_09;
    enemy->PanelY = panel_y;
    enemy->FuturePanelY = panel_y;

    /* r0-r2 and the flags this leaves behind are also this function's outputs. */
    call_object_setCoordinatesFromPanels(enemy);
}

/* battle_placeEnemyOnSlotPanel_802AF0E(r5 = slot record); r5 is preserved. */
Next battle_placeEnemyOnSlotPanel_802AF0E(void) {
    S20364C0 *slot_record = G(S20364C0, R5);
    place_enemy_on_slot_panel(slot_record);
    R2 = PANEL_Y_ORIGIN;
    R5 = (u32)(uintptr_t)slot_record;
    RETURN_TO_CALLER();
}

/* ── object_setFlag80000 ── */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

#define OBJECT_FLAG_80000 0x80000

/* Set object flag 0x80000 in a battle object's collision flags 2 and report the update. */
ObjectFlags2Update set_flag_80000_update(BattleObject *object) {
    return object_setFlag2_update(OBJECT_FLAG_80000, object);
}

/* Set object flag 0x80000 on a battle object. */
void object_set_flag_80000(BattleObject *object) {
    set_flag_80000_update(object);
}

/* object_setFlag80000(r0 = battle object) -> r2 = the object's new flags 2 word */
Next object_setFlag80000(void) {
    R2 = set_flag_80000_update(G(BattleObject, R0)).flags2;
    RETURN_TO_CALLER();
}

/* ── battle_getEnemySpriteBySlot ── */
/* Look up the cached decompressed enemy sprite for the current slot.
 * The sprite pointer table starts at the ConfirmCount field. */
BattleObject *get_enemy_sprite_by_slot(S20364C0 *object) {
    u8 slot = object->Unk_05;
    BattleObject **sprites = (BattleObject **)&object->ConfirmCount;

    return sprites[slot];
}

/* battle_getEnemySpriteBySlot(r5 = object) -> r0 = sprite for its current slot */
Next battle_getEnemySpriteBySlot(void) {
    R0 = (u32)(uintptr_t)get_enemy_sprite_by_slot(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_removePrevSlotObject_802AF42 ── */
/*
 * battle_removePrevSlotObject_802AF42: Proposed name: battle_enemySlotRemoveAndDecCount_802AF42. Removes an enemy from its slot by
 * hiding its sprite and lowering the battle's enemy and alliance counters
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802AF42-0802AF6C
 * THUMB, bn6f asm03_0.s:11026). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802AF42_typed) */
static Next L_battle_removePrevSlotObject_802AF42(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, lr = LR;
    /* 0802AF42: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 0802AF44: ldrb r0, [r5,#5] */
    r0 = LD8(r5 + 5);
    /* 0802AF46: sub r0, #1 */
    r0 = r0 - 1;
    /* 0802AF48: strb r0, [r5,#5] */
    ST8(r5 + 5, r0);
    /* 0802AF4A: bl battle_getEnemySpriteBySlot */
    {
        SYNC_SNAP(R1, R2, R5, R10) LR = (u32)0x802AF4E | 1u;
        CALL_LEAF(battle_getEnemySpriteBySlot, 0x802AF4E);
        SYNC_CHECK(0x802AF4E, R1, R2, R5, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802AF4E);
    }
    /* 0802AF4E: mov r5, r0 */
    r5 = r0;
    /* 0802AF50: ldr r2, [r0,#0x58] */
    r2 = LD32(r0 + 0x58);
    /* 0802AF52: mov r1, #1 */
    r1 = 1;
    /* 0802AF54: strb r1, [r2,#2] */
    ST8(r2 + 2, r1);
    /* 0802AF56: bl battle_objectSetFlag2Bit8000_800EC3C */
    {
        R5 = r5;
        SYNC_SNAP(R10) LR = (u32)0x802AF5A | 1u;
        CALL_LEAF(battle_objectSetFlag2Bit8000_800EC3C, 0x802AF5A);
        SYNC_CHECK(0x802AF5A, R10);
        lr = LR;
        RET_ASSERT(0x802AF5A);
    }
    /* 0802AF5A: mov r1, r10 */
    r1 = r10;
    /* 0802AF5C: ldr r1, [r1,#oToolkit_BattleStatePtr] */
    r1 = LD32(r1 + oToolkit_BattleStatePtr);
    /* 0802AF5E: ldrb r0, [r1,#8] */
    r0 = LD8(r1 + 8);
    /* 0802AF60: sub r0, #1 */
    r0 = r0 - 1;
    /* 0802AF62: strb r0, [r1,#8] */
    ST8(r1 + 8, r0);
    /* 0802AF64: ldrb r0, [r1,#4] */
    r0 = LD8(r1 + 4);
    /* 0802AF66: sub r0, #1 */
    r0 = r0 - 1;
    /* 0802AF68: strb r0, [r1,#4] */
    ST8(r1 + 4, r0);
    /* 0802AF6A: pop {r5,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802AF42_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_removePrevSlotObject_802AF42);
    LR = return_address;
}

/*
 * battle_removePrevSlotObject_802AF42(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_removePrevSlotObject_802AF42(void) {
    sub_802AF42_typed(R5);
    return DONE;
}

/* ── ow_scrollBg2LeftWriteTiles ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
TileIdWriteResult write_tile_id_at_block(u32 column, u32 row, u32 screen, u32 tile_id);

enum {
    BG2_SCROLL_START = 0x78,    /* initial BG2 X scroll; also marks the state as initialised */
    BG2_SCROLL_STEP = 0xC,      /* pixels scrolled left per call */
    BG2_EXTRA_COLUMN_BIT = 4,   /* scroll position bit that asks for a second column */
    BG2_FIRST_COLUMN = 0xF,     /* one past the first tile column to write */
    BG2_COLUMN_HEIGHT = 0x14,   /* tiles written per column */
    BG2_SOURCE_ROW_TILES = 0xF, /* tiles between rows of the tile source */
    BG2_TILE_LAYER = 3
};

/* What one scroll step produces, including what the last tile write left behind. */

/* Scroll BG2 one step to the left and write the tile columns that come into view.
 * The state holds an initialised byte, the scroll X and the next tile column (counts down).
 * soundArg is handed through to the sound effect on the first call. */
Bg2ScrollStep scroll_bg2_left_step_ow_scrollBg2LeftWriteTiles(S20364C0 *state, u32 soundArg) {
    Bg2ScrollStep step;
    u32 columnsLeft;

    /* first call: set the starting scroll position and play the sound */
    if (state->StateHandled == 0) {
        eToolkit.RenderInfoPtr->BG2ScrollX = BG2_SCROLL_START;
        play_sound_effect(SOUND_SELECT_79, soundArg);
        state->WaitTimer = BG2_FIRST_COLUMN;
        state->BackgroundScrollX = BG2_SCROLL_START;
        state->StateHandled = BG2_SCROLL_START;
    }

    step.scroll.scrollX = state->BackgroundScrollX - BG2_SCROLL_STEP;

    /* one or two columns this step, depending on a bit of the new scroll position */
    columnsLeft = ((step.scroll.scrollX & BG2_EXTRA_COLUMN_BIT) >> 2) + 1;
    do {
        u32 column = state->WaitTimer - 1;
        u32 blockX, row;

        state->WaitTimer = column;
        blockX = (column << 1) >> 1; /* drops the top bit, as the original does */

        for (row = 0; row < BG2_COLUMN_HEIGHT; row++) {
            step.lastTileId = unk_2035000[column + row * BG2_SOURCE_ROW_TILES];
            step.screenOffset = write_tile_id_at_block(blockX, row, BG2_TILE_LAYER, step.lastTileId).screen_offset;
        }
    } while (--columnsLeft != 0);

    state->BackgroundScrollX = step.scroll.scrollX;
    step.scroll.renderInfo = eToolkit.RenderInfoPtr;
    step.scroll.renderInfo->BG2ScrollX = step.scroll.scrollX;
    return step;
}

Bg2ScrollResult scroll_bg2_left_write_tiles(S20364C0 *state, u32 soundArg) {
    return scroll_bg2_left_step_ow_scrollBg2LeftWriteTiles(state, soundArg).scroll;
}

Next ow_scrollBg2LeftWriteTiles(void) {
    Bg2ScrollStep step = scroll_bg2_left_step_ow_scrollBg2LeftWriteTiles(G(S20364C0, R5), R2);
    R2 = step.screenOffset;
    R3 = step.lastTileId;
    SET_FLAGS_CMP(step.scroll.scrollX, 0);
    RETURN_TO_CALLER();
}

/* ── ow_wipeBg2Columns ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    WIPE_STATE_RUNNING = 4,
    WIPE_PIXELS_PER_FRAME = 12,
    WIPE_END_SCROLL_X = 0x78,

    WIPE_HALF_TILE_BIT = 4, /* set in the scroll position when it is half a tile off */
    WIPE_COLUMNS_SHORT_STEP = 1,
    WIPE_COLUMNS_LONG_STEP = 2,

    WIPE_TILE_BLOCK = 3,
    WIPE_COLUMN_WIDTH = 1,  /* tiles */
    WIPE_COLUMN_HEIGHT = 20 /* tiles: the full screen height */
};

/* Advance the BG2 column wipe by one frame: blank the next one or two tile
 * columns and scroll BG2 along by 12 pixels. */
WipeBg2Frame wipe_bg2_frame(Rec_wipe_bg2_columns_wipe *wipe) {
    WipeBg2Frame frame;

    if (wipe->unk_02 == 0) {
        wipe->unk_3C = 0;
        wipe->unk_38 = 0;
        wipe->unk_02 = WIPE_STATE_RUNNING;
    }

    u32 scroll_x = wipe->unk_38 + WIPE_PIXELS_PER_FRAME;

    /* 12 pixels is 1.5 tiles, so alternate between 2 and 1 columns */
    u32 columns = (scroll_x & WIPE_HALF_TILE_BIT) ? WIPE_COLUMNS_SHORT_STEP : WIPE_COLUMNS_LONG_STEP;
    do {
        u32 column = wipe->unk_3C;
        wipe->unk_3C = column + 1;
        frame.last_copy =
            copy_background_tile_block(column, 0, WIPE_TILE_BLOCK, byte_802B024, WIPE_COLUMN_WIDTH, WIPE_COLUMN_HEIGHT);
        columns--;
    } while (columns != 0);

    wipe->unk_38 = scroll_x;
    frame.wipe.scroll_x = scroll_x;
    frame.wipe.render_info = eToolkit.RenderInfoPtr;
    frame.wipe.render_info->BG2ScrollX = scroll_x;
    return frame;
}

/* r4 and r5 are kept across the tile copies. */
Next ow_wipeBg2Columns(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    WipeBg2Frame frame = wipe_bg2_frame(G(Rec_wipe_bg2_columns_wipe, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R2 = frame.last_copy.offset;
    R3 = frame.last_copy.tile_ptr;
    SET_FLAGS_CMP(frame.wipe.scroll_x, WIPE_END_SCROLL_X);
    RETURN_TO_CALLER();
}

/* ── decomp_802B060 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load this screen's assets from the zero-terminated list at initRefs_802B070:
 * background and sprite tiles, two 0x20-byte palettes and a text script.
 * Each entry is (source, destination, work buffer or size). */
void load_screen_assets_decomp_802B060(void) {
    process_copy_list(initRefs_802B070);
}

/* decomp_802B060() */
Next decomp_802B060(void) {
    load_screen_assets_decomp_802B060();
    RETURN_TO_CALLER();
}

/* ── battleObject_queueFourOamFromFixedTable ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

enum {
    FOUR_OAM_COUNT = 4,
    FOUR_OAM_PACKED_ATTR = 0x10002, /* packed OAM argument shared by all four sprites */
    FOUR_OAM_X_SHIFT = 16           /* the screen position is x in the high half, y in the low half */
};

/* Queue the object's four sprites at the fixed screen positions listed in dword_802B11C. */
void queue_four_fixed_oam(S20364C0 *object) {
    const Rec_dword_802B11C *row = dword_802B11C;
    u32 next_frame = 0;

    for (int i = 0; i < FOUR_OAM_COUNT; i++) {
        u32 x = row->unk_00;
        u32 y = row->unk_04;
        u32 position = (x << FOUR_OAM_X_SHIFT) | y;
        u32 unused_leftover;

        next_frame = queue_oam_from_table_row(position, FOUR_OAM_PACKED_ATTR, object->PulsePhase, byte_802A848,
                                              row->unk_08, &unused_leftover);

        row++;
    }

    /* only the value returned for the last sprite is written back */
    object->PulsePhase = next_frame;
}

/* battleObject_queueFourOamFromFixedTable(r5 = battle object); r2 is left as the last call set it */
Next battleObject_queueFourOamFromFixedTable(void) {
    queue_four_fixed_oam(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_drawListRowMarker_802B15C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline void call_battleObject_queueOamFromTableRow_811FAF4_sub_802B15C(u32 coords, u32 packed, u32 row,
                                                                              u32 table, u32 extra_attr) {
    u32 left_r1 = packed;
    queue_oam_from_table_row(coords, packed, row, G(u16, table), extra_attr, &left_r1);
}

#define LIST_NO_ENTRY     0xFF
#define LIST_VISIBLE_ROWS 5
#define LIST_ROW_HEIGHT   16

#define MARKER_PIECES     4
#define MARKER_OAM_PARAMS 0x10002 /* OAM queue settings shared by all marker pieces */

/* Draw the four-piece marker on the visible list row holding the entry stored at
 * list[entryField]. Nothing is drawn if there is no entry or it is scrolled out of view.
 * Returns preservedValue unchanged. */
u32 draw_list_row_marker(S20364C0 *list, u32 entryField, u32 preservedValue) {
    /* the caller picks which byte field of the list holds the entry */
    const u8 *listBytes = (const u8 *)list;
    u32 entry = listBytes[entryField];
    if (entry == LIST_NO_ENTRY) {
        return preservedValue;
    }

    u32 scrollTop = list->ScrollTop;
    if ((s32)entry < (s32)scrollTop || (s32)entry >= (s32)(scrollTop + LIST_VISIBLE_ROWS)) {
        return preservedValue;
    }

    u32 rowY = (entry - scrollTop) * LIST_ROW_HEIGHT;
    const Rec_dword_802B1A4 *piece = dword_802B1A4;
    for (s32 i = 0; i < MARKER_PIECES; i++) {
        u32 position = (piece->unk_00 << 16) | (piece->unk_04 + rowY);
        call_battleObject_queueOamFromTableRow_811FAF4_sub_802B15C(position, MARKER_OAM_PARAMS, 0, A_dword_802A862,
                                                                   piece->unk_08);
        piece += 1;
    }
    return preservedValue;
}

/* battle_drawListRowMarker_802B15C(r0 = entry field offset, r5 = list) */
Next battle_drawListRowMarker_802B15C(void) {
    R4 = draw_list_row_marker(G(S20364C0, R5), R0, R4);
    RETURN_TO_CALLER();
}

/* ── battle_drawTableAnimIfActive_802B1E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_and_tick_table_anim(u32 highCoord, u32 lowCoord, u32 shiftOffset, u32 stateOffset, u16 *oamArg3,
                              S20364C0 *object, u32 oamArg4, u32 oamArg1);
/* generated wrapper: battleObject_drawAndTickTableAnim_802B20C calls its typed function draw_and_tick_table_anim directly (C values, no guest registers) */
static inline void call_battleObject_drawAndTickTableAnim_802B20C(u32 highCoord, u32 lowCoord, u32 shiftOffset,
                                                                  u32 stateOffset, u32 oamArg3, S20364C0 *object,
                                                                  u32 oamArg4, u32 oamArg1) {
    draw_and_tick_table_anim(highCoord, lowCoord, shiftOffset, stateOffset, G(u16, oamArg3), object, oamArg4, oamArg1);
}

enum {
    TABLE_ANIM_DRAW_PARAM_A = 2,
    TABLE_ANIM_DRAW_PARAM_B = 0x12,
    TABLE_ANIM_DRAW_PARAM_C = 0x20,
    TABLE_ANIM_DRAW_PARAM_D = 0xC,
    TABLE_ANIM_SPRITE_FLAGS = 0x40000000,
    TABLE_ANIM_FRAME_CONFIG = 0x10002
};

/* Draw and advance the table animation only while it is active. */
u32 draw_table_anim_if_active(BattleObject *obj, S20364C0 *object_addr) {
    if (obj->Unk_1e_Unk_1f != 0) {
        call_battleObject_drawAndTickTableAnim_802B20C(TABLE_ANIM_DRAW_PARAM_A, TABLE_ANIM_DRAW_PARAM_B,
                                                       TABLE_ANIM_DRAW_PARAM_C, TABLE_ANIM_DRAW_PARAM_D, A_byte_802A840,
                                                       object_addr, TABLE_ANIM_SPRITE_FLAGS, TABLE_ANIM_FRAME_CONFIG);
    }
    return (uintptr_t)object_addr;
}

Next battle_drawTableAnimIfActive_802B1E4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = draw_table_anim_if_active(G(BattleObject, R5), G(S20364C0, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_drawAndTickTableAnim_802B20C ── */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

enum {
    ANIM_ROW_MASK = 0xF,             /* low nibble of the state byte: the table row */
    COORD_SHIFT_STEP = 16,           /* how far one unit of the shift field moves the sprite */
    VIDEO_MEMORY_START = 0x06000000, /* video memory takes writes a halfword at a time */
    VIDEO_MEMORY_END = 0x06018000
};

/* Store one byte the way the console's memory bus does: in video memory a byte store
 * fills both bytes of the halfword that holds the address. */
static void store_byte_on_bus(u8 *destination, u8 value) {
    uintptr_t address = (uintptr_t)destination;
    if (address >= VIDEO_MEMORY_START && address < VIDEO_MEMORY_END) {
        u16 *halfword = (u16 *)(destination - (address & 1));
        *halfword = value | (value << 8);
    } else {
        *destination = value;
    }
}

/* Queue the sprite for an object's table-driven animation and tick its timer.
 *
 * The state byte at object + stateOffset holds the table row in its low nibble and the
 * ticks left in its high nibble. shiftOffset (0 = none) is the offset of a halfword in
 * the object that moves the sprite's low coordinate in steps of 16. */
void draw_and_tick_table_anim(u32 highCoord, u32 lowCoord, u32 shiftOffset, u32 stateOffset, u16 *oamArg3,
                              S20364C0 *object, u32 oamArg4, u32 oamArg1) {
    /* the callers choose which fields of the object are used, by byte offset */
    u8 *objectBytes = (u8 *)object;

    u32 shift = 0;
    if (shiftOffset != 0) {
        shift = *(u16 *)&objectBytes[shiftOffset];
    }
    u32 position = (highCoord << 16) | (lowCoord + shift * COORD_SHIFT_STEP);

    u32 state = objectBytes[stateOffset];
    u32 unusedLeftover = oamArg1;
    u32 nextRow = queue_oam_from_table_row(position, oamArg1, state & ANIM_ROW_MASK, oamArg3, oamArg4, &unusedLeftover);

    u32 ticksLeft = (state >> 4) - 1;
    if (ticksLeft == 0) {
        /* frame finished: move on to the next row and fetch its duration */
        anim_table_read_result next = read_anim_table_byte(nextRow, dword_8129180);
        store_byte_on_bus(&objectBytes[stateOffset], next.index);
        ticksLeft = next.byte;
    }

    u32 row = objectBytes[stateOffset] & ANIM_ROW_MASK;
    store_byte_on_bus(&objectBytes[stateOffset], row | (ticksLeft << 4));
}

/* battleObject_drawAndTickTableAnim_802B20C(r0 = high coordinate, r1 = low coordinate, r2 = shift field offset,
 *             r3 = anim state offset, r4, r5 = object, r6, r7) */
Next battleObject_drawAndTickTableAnim_802B20C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    draw_and_tick_table_anim(R0, R1, R2, R3, G(u16, savedR4), G(S20364C0, savedR5), savedR6, savedR7);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_queueOamEntryFromBase ── */
ScaledOamEntry queue_scaled_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base,
                                      u32 numerator);

/* layout as this function uses it: the halfword of the object that the header leaves unnamed */
typedef struct {
    u8 pad_00[0x1E];
    u16 unk_1E;
} OamSourceRecord;

/* Fixed OAM parameters for this kind of entry */
enum {
    BASE_OAM_X = 0x62,
    BASE_OAM_Y = 0xC,
    BASE_OAM_ATTR01 = (BASE_OAM_X << 16) | BASE_OAM_Y,
    BASE_OAM_PACKED = 0x10002,
    BASE_OAM_ORIGIN = 7,
    BASE_OAM_ATTR2 = 0xB370,
    BASE_OAM_SCALE_NUMERATOR = 0x48
};

/* Queue the object's OAM entry using the fixed base settings and the object's
 * two halfword fields. */
ScaledOamEntry queue_base_oam_entry(S20364C0 *object) {
    u32 layer = ((OamSourceRecord *)object)->unk_1E;
    u32 scale = object->ScrollTop;

    return queue_scaled_oam_entry(BASE_OAM_ATTR01, BASE_OAM_PACKED, layer, scale, BASE_OAM_ORIGIN, BASE_OAM_ATTR2,
                                  BASE_OAM_SCALE_NUMERATOR);
}

void queue_oam_entry_from_base(S20364C0 *object) {
    queue_base_oam_entry(object);
}

/* object_queueOamEntryFromBase(r5 = object); r4, r6 and r7 are preserved */
Next object_queueOamEntryFromBase(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ScaledOamEntry entry = queue_base_oam_entry(G(S20364C0, R5));
    R2 = entry.layer;
    R3 = entry.order;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── get_battleStatePtr ── */
/* The battle state lives at a fixed address; hand callers a pointer to it. */
S20364C0 *battle_state_ptr_get_battleStatePtr(void) {
    return &eS20364C0;
}

/* get_battleStatePtr() -> r0 = address of the battle state */
Next get_battleStatePtr(void) {
    R0 = (u32)(uintptr_t)battle_state_ptr_get_battleStatePtr();
    RETURN_TO_CALLER();
}
