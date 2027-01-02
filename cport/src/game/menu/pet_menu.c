/*
 * menu/pet_menu.c
 * The PET menu: main screen, map name, navi select, and the switch to the submenus.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── TestPETMenuDataFlag ── */
/* Results of TestPETMenuDataFlag: the flags byte read from ePETMenuData, the
 * base address it was read from, and the masked test result that sets N/Z. */

/* Test the PET menu data flags byte against a mask (the original's ldrb + tst).
 * The mask is not modified; the caller branches on the N/Z result. */
PetMenuFlagTest test_pet_menu_flag(u32 mask) {
    PetMenuFlagTest t;
    t.base = A_ePETMenuData;
    /* The flags byte is at ePETMenuData + 5, which is the label eFlags200DF25. */
    t.flagByte = eFlags200DF25;
    t.result = t.flagByte & mask;
    return t;
}

/* TestPETMenuDataFlag(r0 = mask) -> nz; r1 = flags byte, r2 = ePETMenuData */
Next TestPETMenuDataFlag(void) {
    PetMenuFlagTest t = test_pet_menu_flag(R0);
    R1 = t.flagByte;
    R2 = t.base;
    SET_FLAGS_NZ(t.result);
    RETURN_TO_CALLER();
}

/* ── SetPETMenuDataFlag ── */
enum { PET_MENU_DATA_FLAGS_INDEX = 5 };

/* Mark the selected PET menu options as available. */
void set_pet_menu_data_flags(u32 flag_mask) {
    ePETMenuData[PET_MENU_DATA_FLAGS_INDEX] |= flag_mask;
}

/* SetPETMenuDataFlag(r0 = flag mask) -> no results */
Next SetPETMenuDataFlag(void) {
    set_pet_menu_data_flags(R0);
    RETURN_TO_CALLER();
}

/* ── ClearPETMenuDataFlag ── */
/* The flags byte sits past the 4 entries that the ePETMenuData declaration covers,
 * so it is indexed from the start of the PET menu data block. */
enum { PET_MENU_FLAGS_INDEX = A_eFlags200DF25 - A_ePETMenuData };

/* ClearPETMenuDataFlag: clear the bits in `clear_mask` from the PET menu flags byte.
 * Returns the ePETMenuData base address (the original leaves it in r2). */
u32 clear_pet_menu_data_flag(u32 clear_mask) {
    ePETMenuData[PET_MENU_FLAGS_INDEX] &= ~clear_mask;
    return A_ePETMenuData;
}

/* ClearPETMenuDataFlag(r0 = clear mask) -> r2 = ePETMenuData */
Next ClearPETMenuDataFlag(void) {
    R2 = clear_pet_menu_data_flag(R0);
    RETURN_TO_CALLER();
}

/* ── pet_ClearMenuData_811EC00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_pet_ClearMenuData_811EC00(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the PET menu data block at ePETMenuData. */
enum { PET_MENU_DATA_SIZE = 0x18 };

/* Zero the PET menu data block at ePETMenuData. */
void clear_pet_menu_data(void) {
    call_ZeroFillByWord_pet_ClearMenuData_811EC00(A_ePETMenuData, PET_MENU_DATA_SIZE);
}

/* pet_ClearMenuData_811EC00: 0811EC00-0811EC10 THUMB, bn6f asm32.s:35385
 *   inputs:  lr
 *   outputs: -
 *   clobbers (unused by callers): nz c v r0 r1 r4 lr
 *   preserved: r2 r3 */
Next pet_ClearMenuData_811EC00(void) {
    clear_pet_menu_data();
    RETURN_TO_CALLER();
}

/* ── pet_initMenu_811EC10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_pet_initMenu_811EC10(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void set_pet_menu_data_flags(u32 flag_mask);
/* generated wrapper: SetPETMenuDataFlag calls its typed function set_pet_menu_data_flags directly (C values, no guest registers) */
static inline void call_SetPETMenuDataFlag(u32 flag_mask) {
    set_pet_menu_data_flags(flag_mask);
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10
call_battleObject_advanceAnimTableBy0xFF_8120CC8_pet_initMenu_811EC10(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10){result.index, result.byte};
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

/* PET menu data, layout as this function uses it */
typedef struct {
    u8 pad_00[0x0A];
    u8 EntryIndex;
    u8 Entry;
    u8 pad_0C[4];
    u16 ScrollOffset;
    u8 pad_12[6];
} PetMenuData_pet_initMenu_811EC10;

enum { SUBMENU_BUFFER_SIZE = 0x80, PET_MENU_DATA_FLAG_INIT = 1, INITIAL_SCROLL_OFFSET = 0xFFE0 };

/* pet_initMenu_811EC10: clears the PET submenu buffer and the PET menu data,
 * raises the menu-data flag, seeds the scroll offset and the first menu entry
 * from the menu's animation table and resets the E-structure records. */
void init_pet_menu_pet_initMenu_811EC10(void) {
    PetMenuData_pet_initMenu_811EC10 *menu = (PetMenuData_pet_initMenu_811EC10 *)ePETMenuData;

    call_ZeroFillByWord_pet_initMenu_811EC10((uintptr_t)eToolkit.SubmenuPtr, SUBMENU_BUFFER_SIZE);
    call_ZeroFillByWord_pet_initMenu_811EC10(A_ePETMenuData, sizeof(PetMenuData_pet_initMenu_811EC10));
    call_SetPETMenuDataFlag(PET_MENU_DATA_FLAG_INIT);

    menu->ScrollOffset = INITIAL_SCROLL_OFFSET;

    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10 anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_pet_initMenu_811EC10(0, byte_811EBDA);
    menu->EntryIndex = anim.index;
    menu->Entry = anim.byte;

    call_battle_resetEStructRecords_8046664();
}

/* pet_initMenu_811EC10 (r10 = toolkit) */
Next pet_initMenu_811EC10(void) {
    init_pet_menu_pet_initMenu_811EC10();
    RETURN_TO_CALLER();
}

/* ── mapName_runSequence_811EC50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_queue_gfx_list(void);
/* generated wrapper: queueGFXTransfersFromTable_811EC68 calls its typed function build_and_queue_gfx_list directly (C values, no guest registers) */
static inline void call_queueGFXTransfersFromTable_811EC68(void) {
    build_and_queue_gfx_list();
}

struct mapname_hud_regs render_map_name_hud_gfx(u32 caller_a, u32 caller_b, u32 caller_c, u32 caller_d);

MapNameDisplayRegs update_map_name_display(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7);
/* generated wrapper: updateMapNameDisplay_811F014 calls its typed function update_map_name_display directly (C values, no guest registers) */
static inline void call_updateMapNameDisplay_811F014(void) {
    update_map_name_display(0, 0, 0, 0);
}

void draw_map_names_screen(void);
/* generated wrapper: drawMapNamesScreen_811F050 calls its typed function draw_map_names_screen directly (C values, no guest registers) */
static inline void call_drawMapNamesScreen_811F050(void) {
    draw_map_names_screen();
}

MapNameSavedRegs draw_current_map_name(u32 savedFirst, u32 savedSecond, u32 savedThird, u32 savedFourth);
/* generated wrapper: drawCurrentMapName_811F08C calls its typed function draw_current_map_name directly (C values, no guest registers) */
static inline void call_drawCurrentMapName_811F08C(void) {
    draw_current_map_name(0, 0, 0, 0);
}

/* Map-name screen per-frame update: queue the map-name GFX transfers, then run
 * the HUD, display, screen, and current-name draw steps in order. No step's
 * result is used by the next one. */
void run_map_name_sequence(void) {
    call_queueGFXTransfersFromTable_811EC68();
    /* the HUD step only hands its arguments back, and the result is unused here */
    render_map_name_hud_gfx(0, 0, 0, 0);
    call_updateMapNameDisplay_811F014();
    call_drawMapNamesScreen_811F050();
    call_drawCurrentMapName_811F08C();
}

/* 0811EC50: bl queueGFXTransfersFromTable_811EC68 ... bl drawCurrentMapName_811F08C */
Next mapName_runSequence_811EC50(void) {
    /* the draw steps can leave these changed; the caller expects them kept */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_map_name_sequence();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── queueGFXTransfersFromTable_811EC68 ── */
/* Build a GFX transfer list in eDecompInitRefsBuffer and queue it for DMA. off_811ECFC holds two
 * records of { key, table index, destination, size }. Each becomes a transfer entry
 * { source found by key lookup, destination, size }. The NULL-terminated list at off_811ECB4 is
 * then appended verbatim and the whole list goes to QueueGFXTransfersInList. */

enum {
    KEYED_SOURCE_WORDS = 8, /* words in off_811ECFC: two records */
    VERBATIM_WORDS = 2      /* destination and size, copied unchanged */
};

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_queue_gfx_transfers_in_list(u32 *dataRefs) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(dataRefs);
}

void build_and_queue_gfx_list(void) {
    u32 sourceIndex = 0;
    u32 listIndex = 0;

    while (sourceIndex < KEYED_SOURCE_WORDS) {
        u32 key = off_811ECFC[sourceIndex++];
        u32 tableIndex = off_811ECFC[sourceIndex++];

        /* The lookup's last four arguments only pass through to its result, which is unused here. */
        eDecompInitRefsBuffer[listIndex++] = find_key_entry(key, tableIndex, 0, 0, 0, 0).value;

        for (u32 i = 0; i < VERBATIM_WORDS; i++) {
            eDecompInitRefsBuffer[listIndex++] = off_811ECFC[sourceIndex++];
        }
    }

    /* Append the fixed transfers, including the NULL terminator. */
    {
        u32 tailIndex = 0;
        u32 word;
        do {
            word = off_811ECB4[tailIndex++];
            eDecompInitRefsBuffer[listIndex++] = word;
        } while (word != 0);
    }

    /* Queue the transfers described by the list. */
    call_queue_gfx_transfers_in_list(eDecompInitRefsBuffer);
}

Next queueGFXTransfersFromTable_811EC68(void) {
    build_and_queue_gfx_list();
    /* The original's last flag-setting instruction tests the NULL terminator. */
    RETURN_TO_CALLER();
}

/* ── ho_811ED1C ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void draw_and_animate_811F508(Rec_draw_and_animate_811F508_object *object);
void navi_select_tick(NaviSelectScreen *screen, Rec_load_gfx_anim_script *first_intro_anim,
                      Rec_load_gfx_anim_script *second_intro_anim, const CornerArrowOam *top_arrows,
                      const CornerArrowOam *bottom_arrows, const SpriteReplayFrame *name_frames);
void navi_select_update(PetNaviSelectState *menu, Rec_load_gfx_anim_script *first_anim,
                        Rec_load_gfx_anim_script *second_anim, const CornerArrowOam *top_arrows,
                        const CornerArrowOam *bottom_arrows, const SpriteReplayFrame *name_frames);
void process_battle_state_tick(Rec_process_battle_state_tick_state *state, const CursorTablePointer *cursor_table);
void init_nav_cust_menu_subscreen(PetMenuState *menu);
void naviSelect_setupBackgrounds(Rec_navi_select_scroll_background_work *work, const CornerArrowOam *top_arrows,
                                 const CornerArrowOam *bottom_arrows, const Rec_sub_811F0C8_impl_table *pulse_table);
void init_pet_select_screen(PetSelectScreen *screen, EmotionRecord *emotion_records,
                            Rec_load_gfx_anim_script *first_gfx_anim, Rec_load_gfx_anim_script *second_gfx_anim,
                            const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows);

/* Screen states, stored as byte offsets into the original's jump table. */
enum {
    STATE_NAVI_SELECT_START = 0x0,
    STATE_NAVI_SELECT_UPDATE = 0x4,
    STATE_BATTLE_TICK = 0x8,
    STATE_INIT_NAV_CUST = 0xC,
    STATE_SETUP_BACKGROUNDS = 0x10,
    STATE_INIT_PET_SELECT = 0x14
};

/* ho_811ED1C: 0811ED1C-0811ED58 THUMB, bn6f asm32.s:35529.
 * Runs the current PET menu state's handler, then the per-frame entity
 * update, sprite update and animation row draw. */

static void run_pet_state_handler(u32 state) {
    switch (state) {
    case STATE_NAVI_SELECT_START:
        navi_select_tick((NaviSelectScreen *)ePETMenuData, byte_811EA68, byte_811EAB8, dword_811F1F0, dword_811F204,
                         dword_811F278);
        break;
    case STATE_NAVI_SELECT_UPDATE:
        navi_select_update((PetNaviSelectState *)ePETMenuData, byte_811EB04, byte_811EB5C, dword_811F1F0, dword_811F204,
                           dword_811F278);
        break;
    case STATE_BATTLE_TICK:
        process_battle_state_tick((Rec_process_battle_state_tick_state *)ePETMenuData,
                                  (const CursorTablePointer *)&off_811F0F8);
        break;
    case STATE_INIT_NAV_CUST:
        init_nav_cust_menu_subscreen((PetMenuState *)ePETMenuData);
        break;
    case STATE_SETUP_BACKGROUNDS:
        naviSelect_setupBackgrounds((Rec_navi_select_scroll_background_work *)ePETMenuData, dword_811F1F0,
                                    dword_811F204, off_811F0F8);
        break;
    case STATE_INIT_PET_SELECT:
        init_pet_select_screen((PetSelectScreen *)ePETMenuData, byte_811EBA4, byte_811EAD4, byte_811EAEC, dword_811F1F0,
                               dword_811F204);
        break;
    default:
        break; /* past the end of the jump table: not a valid state */
    }
}

u32 pet_menu_frame(void) {
    run_pet_state_handler(ePETMenuData[0]);
    run_all_update_handlers();
    update_estruct_sprites();
    draw_and_animate_811F508((Rec_draw_and_animate_811F508_object *)ePETMenuData);
    return A_ePETMenuData; /* the menu data address the menu's caller keeps across the frame */
}

/* Thin adapter. Keeps the registers the original leaves as they were. */
Next ho_811ED1C(void) {
    u32 saved_r5 = R5, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    pet_menu_frame();
    R5 = saved_r5, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── startScreen_naviSelectTick_811ED58 ── */
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
u32 spawn_emotion_records(u32 record);
void queue_four_corner_arrows(const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows);
u32 replay_sprite_frames(SpriteReplayState *state, const SpriteReplayFrame *frame);
void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table);
void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state);
u32 navi_select_scroll_background(Rec_navi_select_scroll_background_work *work);

/* Navi select screen state, layout as this function uses it. */

enum {
    TIMER_STEP = 4,    /* added to the timer every tick */
    PHASE_INTRO = 4,   /* phase set when the intro starts */
    SUBPHASE_INTRO = 2 /* sub-phase set when the intro starts */
};

/* One tick of the navi select screen. */
void navi_select_tick(NaviSelectScreen *screen, Rec_load_gfx_anim_script *first_intro_anim,
                      Rec_load_gfx_anim_script *second_intro_anim, const CornerArrowOam *top_arrows,
                      const CornerArrowOam *bottom_arrows, const SpriteReplayFrame *name_frames) {
    /* Advance the timer. The sign test uses the unwrapped 32-bit sum,
     * but the stored value is 16 bits. */
    s32 timer = screen->Timer + TIMER_STEP;
    screen->Timer = timer;

    if (timer >= 0) {
        /* Timer has run out: load the intro animations and reset the screen state. */
        load_gfx_anim(first_intro_anim);
        load_gfx_anim(second_intro_anim);
        screen->Timer = 0;
        screen->unk_09 = 0;
        screen->unk_0E = 0;
        screen->SubPhase = SUBPHASE_INTRO;
        screen->Phase = PHASE_INTRO;

        /* Spawn the records, then the corner arrows, then the sprite replay. */
        spawn_emotion_records(A_byte_811EB78);
        queue_four_corner_arrows(top_arrows, bottom_arrows);
        replay_sprite_frames((SpriteReplayState *)screen, name_frames);
    }

    /* Per-frame work runs whether or not the intro just started. */
    update_cursor_pulse((Rec_sub_811F0C8_impl_r5 *)screen, off_811F0F8);
    pet_comm_save_init((Rec_pet_comm_save_init_state_addr *)screen);
    copy_pet_background_tiles((Rec_copy_pet_background_tiles_pet_state *)screen);

    /* Re-read the timer; draw the navi select layer once it is non-negative. */
    if (screen->Timer >= 0) {
        navi_select_scroll_background((Rec_navi_select_scroll_background_work *)screen);
    }
}

/* startScreen_naviSelectTick_811ED58: r5 = screen state, returns through LR. */
Next startScreen_naviSelectTick_811ED58(void) {
    navi_select_tick(G(NaviSelectScreen, R5), G(Rec_load_gfx_anim_script, A_byte_811EA68),
                     G(Rec_load_gfx_anim_script, A_byte_811EAB8), G(CornerArrowOam, A_dword_811F1F0),
                     G(CornerArrowOam, A_dword_811F204), G(SpriteReplayFrame, A_dword_811F278));
    RETURN_TO_CALLER();
}

/* ── pet_updateNaviSelectScreen_811EDB4 ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pet_updateNaviSelectScreen_811EDB4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
/* generated wrapper: petCommSaveInit_811F11C calls its typed function pet_comm_save_init directly (C values, no guest registers) */
static inline void call_petCommSaveInit_811F11C_pet_updateNaviSelectScreen_811EDB4(
    Rec_pet_comm_save_init_state_addr *state_addr) {
    pet_comm_save_init(state_addr);
}

void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state);
u32 navi_select_scroll_background(Rec_navi_select_scroll_background_work *work);
u32 replay_sprite_frames(SpriteReplayState *state, const SpriteReplayFrame *frame);
u32 read_gfx_anim_state(u32 anim_index);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void queue_four_corner_arrows(const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows);
void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table);

/* Navi-select screen state, layout as this function uses it. */

enum {
    INTRO_GFX_ANIM_SLOT = 0x10,
    STATE_LEAVE = 8,
    STATE_NAVI_CHOSEN = 0x10,
    NAVI_CHOSEN_FIRST_STEP = 4,
    BOTTOM_ENTRY = 8, /* cursor positions from here on are not navi slots */
    NAVI_ENTRY_COUNT = 8,
    COMM_LOCKED_SLOT_FIRST = 6, /* slots refused unless the event flag test is clear */
    COMM_LOCKED_SLOT_SECOND = 7,
    BOTTOM_EXIT_DELAY_FRAMES = 3
};

/* Start leaving the navi-select screen and load both of its exit GFX animations. */
static void navi_select_leave(PetNaviSelectState *menu, Rec_load_gfx_anim_script *first_anim,
                              Rec_load_gfx_anim_script *second_anim) {
    menu->State = STATE_LEAVE;
    menu->Leaving = 1;
    load_gfx_anim(first_anim);
    load_gfx_anim(second_anim);
}

/* D-pad handling: moves between the navi slots and the bottom entry. */
static void navi_select_move_cursor(PetNaviSelectState *menu) {
    if (menu->Cursor >= BOTTOM_ENTRY) {
        /* Bottom entry: DOWN, UP or LEFT goes back to the saved slot. */
        if (!call_IsButtonPressed(JOYPAD_DOWN | JOYPAD_UP | JOYPAD_LEFT)) {
            play_sound_effect(SOUND_MENU_CUR_MOVE, 0);
            menu->Cursor = menu->SavedCursor;
            menu->InputDelay = BOTTOM_EXIT_DELAY_FRAMES;
        }
    } else if (!call_IsButtonPressed(JOYPAD_RIGHT)) {
        /* RIGHT: jump to the bottom entry and remember the old slot. */
        play_sound_effect(SOUND_MENU_CUR_MOVE, 0);
        menu->SavedCursor = menu->Cursor;
        menu->Cursor = BOTTOM_ENTRY;
        menu->unk_06 = 0;
        menu->unk_07 = 0;
    } else {
        /* Otherwise let the menu move the cursor up or down. */
        u32 held_keys = eToolkit.JoypadPtr->LowSensitivityHeld;
        CursorMove moved = move_cursor_up_down(held_keys, NAVI_ENTRY_COUNT, 1, menu->Cursor);
        menu->Cursor = moved.index;
    }
}

/* One frame of button handling. */
static void navi_select_handle_input(PetNaviSelectState *menu, Rec_load_gfx_anim_script *first_anim,
                                     Rec_load_gfx_anim_script *second_anim) {
    if (!call_IsButtonPressed(JOYPAD_START | JOYPAD_B)) {
        navi_select_leave(menu, first_anim, second_anim);
        return;
    }

    if (!call_IsButtonPressed(JOYPAD_A)) {
        u8 cursor = menu->Cursor;

        /* A on the bottom entry leaves the screen. */
        if (cursor >= BOTTOM_ENTRY) {
            navi_select_leave(menu, first_anim, second_anim);
            return;
        }

        bool flag_clear = call_TestEventFlagFromImmediate_pet_updateNaviSelectScreen_811EDB4(
            EVENT_PET_COMM_SAVE_DISABLED >> 8, EVENT_PET_COMM_SAVE_DISABLED & 0xFF);
        if (flag_clear || (cursor != COMM_LOCKED_SLOT_FIRST && cursor != COMM_LOCKED_SLOT_SECOND)) {
            /* Confirm the chosen navi. */
            play_sound_effect(SOUND_MENU_SELECT, 0);
            menu->State = STATE_NAVI_CHOSEN;
            menu->unk_01 = NAVI_CHOSEN_FIRST_STEP;
            return;
        }

        /* This slot cannot be picked; the d-pad still works this frame. */
        play_sound_effect(SOUND_CANT_JACK_IN, 0);
    }

    navi_select_move_cursor(menu);
}

/* Navi-select screen: one frame of drawing and input. */
void navi_select_update(PetNaviSelectState *menu, Rec_load_gfx_anim_script *first_anim,
                        Rec_load_gfx_anim_script *second_anim, const CornerArrowOam *top_arrows,
                        const CornerArrowOam *bottom_arrows, const SpriteReplayFrame *name_frames) {
    /* Redraw background tiles and sprite frames for this screen. */
    copy_pet_background_tiles((Rec_copy_pet_background_tiles_pet_state *)menu);
    navi_select_scroll_background((Rec_navi_select_scroll_background_work *)menu);
    replay_sprite_frames((SpriteReplayState *)menu, name_frames);

    /* Input is only handled while the GFX animation slot reads as idle. */
    if (read_gfx_anim_state(INTRO_GFX_ANIM_SLOT) == 0) {
        if (menu->InputDelay != 0) {
            menu->InputDelay--;
        } else if (!call_IsScreenFadeActive()) {
            navi_select_handle_input(menu, first_anim, second_anim);
        }
    }

    /* Corner arrows, cursor pulse and PET comm-save state are refreshed every frame. */
    queue_four_corner_arrows(top_arrows, bottom_arrows);
    update_cursor_pulse((Rec_sub_811F0C8_impl_r5 *)menu, off_811F0F8);
    call_petCommSaveInit_811F11C_pet_updateNaviSelectScreen_811EDB4((Rec_pet_comm_save_init_state_addr *)menu);
}

Next pet_updateNaviSelectScreen_811EDB4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    navi_select_update(G(PetNaviSelectState, R5), G(Rec_load_gfx_anim_script, A_byte_811EB04),
                       G(Rec_load_gfx_anim_script, A_byte_811EB5C), G(CornerArrowOam, A_dword_811F1F0),
                       G(CornerArrowOam, A_dword_811F204), G(SpriteReplayFrame, A_dword_811F278));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_state_tick_811EE98 ── */
/* Battle countdown: it falls by a fixed step each tick and stops at the floor. */
enum { COUNTDOWN_STEP = 4, COUNTDOWN_FLOOR = -32, PET_GFX_ANIM_SLOT = 0x10, BATTLE_STATE_TIMEOUT = 0xC };

/* ROM word holding the address of the cursor pulse's default table (layout as this function uses it). */

u32 read_gfx_anim_state(u32 anim_index);
void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table);
void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state);
u32 navi_select_scroll_background(Rec_navi_select_scroll_background_work *work);

/* Count the battle countdown down by one step.  Once it reaches the floor, hold it there
 * and, when the PET animation is no longer playing, move to the timeout state.
 * Then update the cursor pulse, the PET comm save slots and the backgrounds. */
void process_battle_state_tick(Rec_process_battle_state_tick_state *state, const CursorTablePointer *cursor_table) {
    s32 countdown = (s16)state->unk_10 - COUNTDOWN_STEP;
    state->unk_10 = countdown;

    if (countdown <= COUNTDOWN_FLOOR) {
        state->unk_10 = COUNTDOWN_FLOOR;
        if (read_gfx_anim_state(PET_GFX_ANIM_SLOT) == 0) {
            state->unk_00 = BATTLE_STATE_TIMEOUT;
        }
    }

    update_cursor_pulse((Rec_sub_811F0C8_impl_r5 *)state, cursor_table->table);
    pet_comm_save_init((Rec_pet_comm_save_init_state_addr *)state);
    copy_pet_background_tiles((Rec_copy_pet_background_tiles_pet_state *)state);
    navi_select_scroll_background((Rec_navi_select_scroll_background_work *)state);
}

/* battle_state_tick_811EE98(r5 = battle state ptr) -> void
 * r4, r5 and r7 are held across the background redraws and put back. */
Next battle_state_tick_811EE98(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r7 = R7;
    process_battle_state_tick(G(Rec_process_battle_state_tick_state, R5), G(CursorTablePointer, A_off_811F0F8));
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── pet_initNavCustMenuSubscreen_811EED0 ── */
enum { NAV_CUST_SUB_STATE = 8 };

void load_map_gfx(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

u32 clear_pet_menu_data_flag(u32 clear_mask);
/* generated wrapper: ClearPETMenuDataFlag calls its typed function clear_pet_menu_data_flag directly (C values, no guest registers) */
static inline u32 call_ClearPETMenuDataFlag(u32 clear_mask) {
    return clear_pet_menu_data_flag(clear_mask);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline void call_GetCurPETNavi_pet_initNavCustMenuSubscreen_811EED0(void) {
    read_cur_pet_navi();
}

void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table);

void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);

void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state);

/* Sets up the PET nav-cust menu subscreen: reload graphics, play the unselect
 * sound, set the menu's sub-state, then refresh its cursor, comm save slots
 * and background. */
void init_nav_cust_menu_subscreen(PetMenuState *menu) {
    call_copyMemory_8001850();
    load_map_gfx();

    /* The result of clearing the PET menu data flag is passed on as the sound parameter. */
    u32 cleared = call_ClearPETMenuDataFlag(1);
    play_sound_effect(SOUND_UNSELECT_7C, cleared);

    bool event_flag_clear = call_TestEventFlagFromImmediate(1, EVENT_163);
    if (!event_flag_clear) {
        /* The navi value is unused; the call is kept for its side effects. */
        call_GetCurPETNavi_pet_initNavCustMenuSubscreen_811EED0();
    }

    menu->SubState = NAV_CUST_SUB_STATE;

    update_cursor_pulse((Rec_sub_811F0C8_impl_r5 *)menu, off_811F0F8);
    pet_comm_save_init((Rec_pet_comm_save_init_state_addr *)menu);
    copy_pet_background_tiles((Rec_copy_pet_background_tiles_pet_state *)menu);
}

Next pet_initNavCustMenuSubscreen_811EED0(void) {
    init_nav_cust_menu_subscreen(G(PetMenuState, R5));
    RETURN_TO_CALLER();
}

/* ── naviSelect_SetupBackgrounds_811EF0C ── */
void queue_four_corner_arrows(const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows);
void queue_fixed_oam_entries(void);
void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table);
void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state);
u32 navi_select_scroll_background(Rec_navi_select_scroll_background_work *work);

/* Rebuilds the Navi select screen: queues the corner arrows and fixed sprites,
 * pulses the cursor, initializes the PET comm save slots, then draws the PET
 * background and scrolls the Navi select tiles. All steps share one screen work area. */
void naviSelect_setupBackgrounds(Rec_navi_select_scroll_background_work *work, const CornerArrowOam *top_arrows,
                                 const CornerArrowOam *bottom_arrows, const Rec_sub_811F0C8_impl_table *pulse_table) {
    queue_four_corner_arrows(top_arrows, bottom_arrows);
    queue_fixed_oam_entries();
    update_cursor_pulse((Rec_sub_811F0C8_impl_r5 *)work, pulse_table);
    pet_comm_save_init((Rec_pet_comm_save_init_state_addr *)work);
    copy_pet_background_tiles((Rec_copy_pet_background_tiles_pet_state *)work);
    navi_select_scroll_background(work);
}

/* naviSelect_SetupBackgrounds_811EF0C: 0811EF0C-0811EF28 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r5 r7 */
Next naviSelect_SetupBackgrounds_811EF0C(void) {
    u32 savedR4 = R4, savedR5 = R5;
    naviSelect_setupBackgrounds(G(Rec_navi_select_scroll_background_work, R5), G(CornerArrowOam, A_dword_811F1F0),
                                G(CornerArrowOam, A_dword_811F204), off_811F0F8);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── initPetSelectScreen_811EF28 ── */
/* The PET/Navi-select screen's work area; layout as this function uses it. */

enum { SCREEN_STATE_AFTER_INIT = 4 };

void reset_entity_records(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
void queue_four_corner_arrows(const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows);
void queue_fixed_oam_entries(void);
void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table);
void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state);
u32 navi_select_scroll_background(Rec_navi_select_scroll_background_work *work);

/* Initialize the PET/Navi-select screen background. */
void init_pet_select_screen(PetSelectScreen *screen, EmotionRecord *emotion_records,
                            Rec_load_gfx_anim_script *first_gfx_anim, Rec_load_gfx_anim_script *second_gfx_anim,
                            const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows) {
    screen->BgColumn = 0;
    reset_entity_records();
    /* the table walk sets its own offset and parameter for each entry */
    walk_emotion_records(emotion_records, 0, 0);
    screen->State = SCREEN_STATE_AFTER_INIT;
    load_gfx_anim(first_gfx_anim);
    load_gfx_anim(second_gfx_anim);
    queue_four_corner_arrows(top_arrows, bottom_arrows);
    queue_fixed_oam_entries();
    update_cursor_pulse((Rec_sub_811F0C8_impl_r5 *)screen, off_811F0F8);
    pet_comm_save_init((Rec_pet_comm_save_init_state_addr *)screen);
    copy_pet_background_tiles((Rec_copy_pet_background_tiles_pet_state *)screen);
    navi_select_scroll_background((Rec_navi_select_scroll_background_work *)screen);
}

/* initPetSelectScreen_811EF28(r5 = screen state) -> void */
Next initPetSelectScreen_811EF28(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r7 = R7;
    init_pet_select_screen(G(PetSelectScreen, R5), G(EmotionRecord, A_byte_811EBA4),
                           G(Rec_load_gfx_anim_script, A_byte_811EAD4), G(Rec_load_gfx_anim_script, A_byte_811EAEC),
                           G(CornerArrowOam, A_dword_811F1F0), G(CornerArrowOam, A_dword_811F204));
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── CopyBackgroundTiles_PET_811EF70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Size of the PET screen background, in tiles. */
enum { PET_BG_WIDTH_TILES = 30, PET_BG_HEIGHT_TILES = 20 };

/* Copies the PET background tile block. The start column is a signed 16-bit
 * field of the PET state; the tile area is fixed at row 0 of block 0. */
void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state) {
    u32 start_col = pet_state->unk_10;
    call_CopyBackgroundTiles(start_col, 0, 0, A_PET_Gfx_tileIds, PET_BG_WIDTH_TILES, PET_BG_HEIGHT_TILES);
}

/* CopyBackgroundTiles_PET_811EF70: 0811EF70-0811EF8C THUMB.
 *   inputs:  r5 (pet state pointer), r10, lr
 *   outputs: r4 r5 r6 r7 (r4, r5, r7 restored to entry values; r6 left by callee)
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *   preserved: r4 r5 r6 r7 */
Next CopyBackgroundTiles_PET_811EF70(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r7 = R7;
    copy_pet_background_tiles(G(Rec_copy_pet_background_tiles_pet_state, R5));
    /* The callee clobbers r4, r5 and r7; restore the values from entry. */
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_loadTwoBlocksToObjVram_811EF8C ── */
/*
 * sprite_loadTwoBlocksToObjVram_811EF8C: Proposed name: sprite_loadTileSetsToVram_811EF8C. Loads two sprite tile sets from ROM into VRAM
 * at fixed tile addresses using a table-driven decompression copy.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811EF8C-0811EFB8
 * THUMB, bn6f asm32.s:36861). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811EF8C_typed) */
static Next L_sprite_loadTwoBlocksToObjVram_811EF8C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 0811EF8C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811EF8E: ldr r0, off_811EF98 // =off_811EF9C */
    r0 = A_off_811EF9C;
    /* 0811EF90: bl decompAndCopyData // (u32 *initRefs) -> void */
    {
        R0 = r0;
        LR = (u32)0x811EF94 | 1u;
        CALL_LEAF(decompAndCopyData, 0x811EF94);
        lr = LR;
        RET_ASSERT(0x811EF94);
    }
    /* 0811EF94: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_811EF8C_typed(void) {
    u32 return_address = LR;
    run(L_sprite_loadTwoBlocksToObjVram_811EF8C);
    LR = return_address;
}

/*
 * sprite_loadTwoBlocksToObjVram_811EF8C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_loadTwoBlocksToObjVram_811EF8C(void) {
    sub_811EF8C_typed();
    return DONE;
}

/* ── ow_renderMapNameHudGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool pet_navi_active(void);
/* generated wrapper: isPetNaviPresent_8123360 calls its typed function pet_navi_active directly (C values, no guest registers) */
static inline u32 call_sub_8123360(void) {
    return pet_navi_active();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

void transfer_tiles(SpriteTileRow *src, u32 *dst, u32 width, u32 height);
/* generated wrapper: sprite_repackAndQueueTiles_811F5DC calls its typed function transfer_tiles directly (C values, no guest registers) */
static inline void call_sprite_repackAndQueueTiles_811F5DC(u32 *src, u32 *dst, u32 width, u32 height) {
    transfer_tiles((SpriteTileRow *)src, dst, width, height);
}

/* Map-name HUD refresh (overworld).
 *
 * What it does, in order:
 *   1. Takes the toolkit's stat cache record and either clears its two
 *      cached stat words or refreshes them from the current PET navi,
 *      depending on whether a PET navi is present.
 *   2. Renders the map-name text (9 glyphs) into the scratch tile buffer.
 *   3. Repacks that buffer and queues the tiles to VRAM.
 *
 * The four caller working values come back unchanged.
 */
enum {
    NAVI_STAT_CACHE_A = 0x40,                              /* navi stat cached into Unk_08 */
    NAVI_STAT_CACHE_B = 0x42,                              /* navi stat cached into Unk_0c */
    MAP_NAME_TEXT_ENTRY_ow_renderMapNameHudGfx = 0xF0,     /* entry of the map-names text script */
    MAP_NAME_GLYPH_COUNT = 9,                              /* glyphs in one map name */
    MAP_NAME_VRAM_DEST_ow_renderMapNameHudGfx = 0x6015000, /* VRAM: map-name tiles */
};

struct mapname_hud_regs render_map_name_hud_gfx(u32 caller_a, u32 caller_b, u32 caller_c, u32 caller_d) {
    S200A220 *pet_stats = eToolkit.Unk200a220_Ptr;
    struct mapname_hud_regs out = {0};

    if (call_sub_8123360() == 0) {
        /* No PET navi present: clear both cached stat words. */
        pet_stats->Unk_08 = 0;
        pet_stats->Unk_0c = 0;
    } else {
        /* Cache the current navi's two stats. */
        u32 navi = call_GetCurPETNavi();
        pet_stats->Unk_08 = call_GetCurPETNaviStatsHword(navi, NAVI_STAT_CACHE_A);
        pet_stats->Unk_0c = call_GetCurPETNaviStatsHword(navi, NAVI_STAT_CACHE_B);
    }

    /* Render the map-name text into the scratch tile buffer: no VRAM
     * destination, one line, no palette offset. */
    render_text_entry(TextScriptMapNames, MAP_NAME_TEXT_ENTRY_ow_renderMapNameHudGfx, A_unk_200BEA0, 0,
                      MAP_NAME_GLYPH_COUNT, 1, A_textFontGlyphTiles_86A5D60, 0);

    /* Repack the rendered tiles and queue them to VRAM. */
    call_sprite_repackAndQueueTiles_811F5DC(unk_200BEA0, (u32 *)ow_RenderedMapNameGfx,
                                            MAP_NAME_VRAM_DEST_ow_renderMapNameHudGfx, MAP_NAME_GLYPH_COUNT);

    out.caller_a = caller_a;
    out.caller_b = caller_b;
    out.caller_c = caller_c;
    out.caller_d = caller_d;
    return out;
}

Next ow_renderMapNameHudGfx(void) {
    struct mapname_hud_regs out = render_map_name_hud_gfx(R4, R5, R6, R7);
    R4 = out.caller_a, R5 = out.caller_b, R6 = out.caller_c, R7 = out.caller_d;
    RETURN_TO_CALLER();
}

/* ── updateMapNameDisplay_811F014 ── */
u32 protected_zenny_or_zero(void);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
void transfer_tiles(SpriteTileRow *src, u32 *dst, u32 width, u32 height);

/* updateMapNameDisplay_811F014 (0811F014-0811F050, THUMB)
 * Refreshes the map-name HUD: stores the current Zenny value in the toolkit's
 * display slot, renders the map name into the tile buffer, then queues those
 * tiles for VRAM. The caller's preserved values are handed back unchanged. */

enum {
    MAP_NAME_TEXT_ENTRY = 0xF1, /* entry of the map name text script that is drawn */
    MAP_NAME_TILE_COLUMNS = 7,
    MAP_NAME_TEXT_LINES = 1,
    MAP_NAME_VRAM_ADDR = 0x6015240 /* where the map name tiles are shown */
};

MapNameDisplayRegs update_map_name_display(u32 preserved_a, u32 preserved_b, u32 preserved_c, u32 preserved_d) {
    MapNameDisplayRegs kept = {preserved_a, preserved_b, preserved_c, preserved_d};

    /* Store the current Zenny value in the toolkit's display slot. */
    u32 zenny = protected_zenny_or_zero();
    S200A220 *display = eToolkit.Unk200a220_Ptr;
    display->Unk_08 = zenny;

    /* Render the map name text into the tile buffer. */
    render_text_entry(TextScriptMapNames, MAP_NAME_TEXT_ENTRY, A_eMapNameDisplayTileBuffer, 0, MAP_NAME_TILE_COLUMNS,
                      MAP_NAME_TEXT_LINES, A_textFontGlyphTiles_86A5D60, 0);

    /* Queue the rendered tiles for VRAM. */
    transfer_tiles(eMapNameDisplayTileBuffer, byte_200CF20, MAP_NAME_VRAM_ADDR, MAP_NAME_TILE_COLUMNS);
    return kept;
}

/* Thin adapter: the callee clobbers r4-r7, so restore them from the typed result. */
Next updateMapNameDisplay_811F014(void) {
    MapNameDisplayRegs kept = update_map_name_display(R4, R5, R6, R7);
    R4 = kept.r4;
    R5 = kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── drawMapNamesScreen_811F050 ── */
BugfragsCheck get_protected_bugfrags(u32 arg1);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
void transfer_tiles(SpriteTileRow *src, u32 *dst, u32 width, u32 height);

/* VRAM destination and size of the map names tile upload */
#define MAP_NAMES_TILES_VRAM_ADDR 0x6015400
#define MAP_NAMES_TILE_ROWS       6

/* Text size for the map names screen, in tiles and lines */
#define MAP_NAMES_TEXT_WIDTH        6
#define MAP_NAMES_TEXT_LINES        1
#define MAP_NAMES_TEXT_SCRIPT_ENTRY 0xF2 /* text script entry: map names */

/* drawMapNamesScreen_811F050 (0811F050-0811F08C THUMB).
 * Stores the protected bugfrag count for the map names screen, then draws the
 * map names text and queues its tilemap upload. */
void draw_map_names_screen(void) {
    /* The getter's arguments only feed its state pointer, which is not used here. */
    u32 bugfrag_count = get_protected_bugfrags(0).bugfrags;
    S200A220 *map_names_state = eToolkit.Unk200a220_Ptr;
    map_names_state->Unk_08 = bugfrag_count;

    /* Render the map names text into the work buffer. */
    render_text_entry(TextScriptMapNames, MAP_NAMES_TEXT_SCRIPT_ENTRY, A_mapNamesTextWorkBuffer, 0,
                      MAP_NAMES_TEXT_WIDTH, MAP_NAMES_TEXT_LINES, A_textFontGlyphTiles_86A5D60, 0);

    /* Queue the work buffer as tiles for the map names screen tilemap. */
    transfer_tiles(mapNamesTextWorkBuffer, eMapNamesScreenTilemap, MAP_NAMES_TILES_VRAM_ADDR, MAP_NAMES_TILE_ROWS);
}

Next drawMapNamesScreen_811F050(void) {
    draw_map_names_screen();
    RETURN_TO_CALLER();
}

/* ── drawCurrentMapName_811F08C ── */
u32 current_map_bgm(void);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

void transfer_tiles(SpriteTileRow *src, u32 *dst, u32 width, u32 height);

enum {
    MAP_NAME_TILE_COUNT = 12,      /* tiles in the map-name text graphic */
    MAP_NAME_VRAM_DEST = 0x6015780 /* VRAM slot of the map name */
};

/* Render the name of the map with the music map_bgm into the text work buffer. */
static void render_map_name_text(u32 map_bgm) {
    render_text_entry(TextScriptMapNames, map_bgm, A_byte_200C620, 0, MAP_NAME_TILE_COUNT, 1,
                      A_textFontGlyphTiles_86A5D60, 0);
}

/* Draw the current map's name into the text work buffer, then queue its tiles.
 * Returns the caller's preserved values unchanged. */
MapNameSavedRegs draw_current_map_name(u32 savedFirst, u32 savedSecond, u32 savedThird, u32 savedFourth) {
    /* The map's BGM id selects its entry in the map-name text script. */
    u32 map_bgm = current_map_bgm();

    render_map_name_text(map_bgm);

    /* Repack the rendered text and queue it as tiles at the map-name VRAM slot.
     * Neither buffer has a typed global, so both are reached by address. */
    transfer_tiles(map_name_tiles, map_name_text_buffer, MAP_NAME_VRAM_DEST, MAP_NAME_TILE_COUNT);

    MapNameSavedRegs saved = {savedFirst, savedSecond, savedThird, savedFourth};
    return saved;
}

/* drawCurrentMapName_811F08C: the preserved registers are restored to their entry values. */
Next drawCurrentMapName_811F08C(void) {
    MapNameSavedRegs saved = draw_current_map_name(R4, R5, R6, R7);
    R4 = saved.first;
    R5 = saved.second;
    R6 = saved.third;
    R7 = saved.fourth;
    RETURN_TO_CALLER();
}

/* ── battle_updateCursorPulsate_811F0C8 ── */
EntryResult fetch_table_entry(u32 count, u32 *table_base, u32 entry_index, u16 *out_ptr);
/* generated wrapper: battle_stepCursorPulseTable_811F184 calls its typed function fetch_table_entry directly (C values, no guest registers) */
static inline void call_sub_811F184(u8 out[2], u8 in6, u8 in7) {
    EntryResult result = fetch_table_entry(in7, G(u32, A_off_811F0F8), in6, G(u16, A_word_3001B2C));
    out[0] = (u8)result.r0;
    out[1] = (u8)result.r1;
}

enum { CURSOR_PULSE_ACTIVE_STATE = 8, CURSOR_PULSE_RESULT_BYTES = 2 };

/* Advance the active cursor pulse or restore its default palette index. */
void update_cursor_pulse(Rec_sub_811F0C8_impl_r5 *cursor, const Rec_sub_811F0C8_impl_table *default_table) {
    if (cursor->unk_04 == CURSOR_PULSE_ACTIVE_STATE) {
        u8 entry_index = cursor->unk_06;
        u8 frames_left = cursor->unk_07;
        u8 pulse_state[CURSOR_PULSE_RESULT_BYTES];

        call_sub_811F184(pulse_state, entry_index, frames_left);
        cursor->unk_07 = pulse_state[0];
        cursor->unk_06 = pulse_state[1];
    } else {
        word_3001B2C = default_table->unk_04;
    }
}

Next battle_updateCursorPulsate_811F0C8(void) {
    update_cursor_pulse(G(Rec_sub_811F0C8_impl_r5, R5), off_811F0F8);
    RETURN_TO_CALLER();
}

/* ── petCommSaveInit_811F11C ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag, 6);
    return !((result.value & result.mask) == 0);
}

enum {
    SAVE_SLOT_COUNT = 8,   /* entries in the slot pointer table */
    NO_ACTIVE_SLOT = 8,    /* selected slot value: no slot is highlighted */
    DISABLED_SLOT_LOW = 6, /* the two slots patched when comm save is disabled */
    DISABLED_SLOT_HIGH = 7,
    SLOT_VALUE_DEFAULT = 0x537F,
    SLOT_VALUE_ACTIVE = 0x7BFE,
    SLOT_VALUE_DISABLED = 0x5A7A
};

/* Pet-network save handler. Walks the 8-slot pointer table, writes a default
 * halfword to each slot, stamps an override on the active slot (unless there is none),
 * and applies the EVENT_PET_COMM_SAVE_DISABLED patch when set. */
void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr) {
    for (u32 slot = 0; slot < SAVE_SLOT_COUNT; slot++) {
        *byte_811F158[slot] = SLOT_VALUE_DEFAULT;
    }
    u32 active_slot = state_addr->unk_04;
    if (active_slot != NO_ACTIVE_SLOT) {
        *byte_811F158[active_slot] = SLOT_VALUE_ACTIVE;
    }
    /* the wrapper takes the flag's high byte and supplies the low byte itself */
    if (call_event_flag_set(EVENT_PET_COMM_SAVE_DISABLED >> 8)) {
        *byte_811F158[DISABLED_SLOT_HIGH] = SLOT_VALUE_DISABLED;
        *byte_811F158[DISABLED_SLOT_LOW] = SLOT_VALUE_DISABLED;
    }
}

Next petCommSaveInit_811F11C(void) {
    pet_comm_save_init(G(Rec_pet_comm_save_init_state_addr, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepCursorPulseTable_811F184 ── */
/* Results the typed function hands back to the adapter: the frame count, then the entry index. */

/* The toolkit's S2001c04 data; layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 TableSelector;
} CursorPulseSelect;

/* One 4-byte step of a cursor pulse table row; layout as this function uses it. */
typedef struct {
    u16 value;
    u16 frames;
} CursorPulseStep;

/* battle_stepCursorPulseTable_811F184(r0 = out_ptr, r1 = table_base, r2 = entry_index, r3 = count) -> r0, r1
 * While count is above 1, just count down and pass the index through.
 * Otherwise read the table row picked by the toolkit's selector byte, store the
 * value of the step at entry_index (or of the row's first step when that value
 * is zero), and return that step's frame count with the next index. */
EntryResult fetch_table_entry(u32 count, u32 *table_base, u32 entry_index, u16 *out_ptr) {
    if ((s32)count > 1) {
        return (EntryResult){count - 1, entry_index};
    }

    CursorPulseSelect *select = (CursorPulseSelect *)eToolkit.S2001c04_Ptr;
    CursorPulseStep *const *rows = (CursorPulseStep *const *)table_base;
    CursorPulseStep *row = rows[select->TableSelector];

    u16 value = row[entry_index].value;
    if (value != 0) {
        *out_ptr = value;
        return (EntryResult){row[entry_index].frames, entry_index + 1};
    }

    /* Zero value: restart from the row's first step. */
    *out_ptr = row->value;
    return (EntryResult){row->frames, 1};
}

/* battle_stepCursorPulseTable_811F184 is a thin adapter: arguments come from r0-r3, results go to r0 and r1. */
Next battle_stepCursorPulseTable_811F184(void) {
    EntryResult res = fetch_table_entry(R3, G(u32, R1), R2, G(u16, R0));
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── startScreen_queueFourCornerArrows_811F1B8 ── */
enum {
    ARROWS_PER_BLOCK = 2,
    CORNER_ARROW_OAM_LAYER = 0,
    CORNER_ARROW_OAM_ORDER = 1,
};

/* One corner arrow's OAM attributes, layout as this function uses it. */

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Queue one corner arrow's OAM entry. */
void call_sub_802FE28(u32 a, u16 b) {
    queue_sprite_oam_entry(a, b, CORNER_ARROW_OAM_LAYER, CORNER_ARROW_OAM_ORDER);
}

/* Queue one block of corner arrows (a left and a right one), in table order. */
static void queue_arrow_block(const CornerArrowOam *block) {
    for (u32 index = 0; index < ARROWS_PER_BLOCK; index++) {
        queue_sprite_oam_entry(block[index].attr01, block[index].attr2, CORNER_ARROW_OAM_LAYER, CORNER_ARROW_OAM_ORDER);
    }
}

/* Queue the four corner-arrow OAM entries: the top pair, then the bottom pair. */
void queue_four_corner_arrows(const CornerArrowOam *top_arrows, const CornerArrowOam *bottom_arrows) {
    queue_arrow_block(top_arrows);
    queue_arrow_block(bottom_arrows);
}

Next startScreen_queueFourCornerArrows_811F1B8(void) {
    queue_four_corner_arrows(G(CornerArrowOam, A_dword_811F1F0), G(CornerArrowOam, A_dword_811F204));
    RETURN_TO_CALLER();
}

/* ── naviSelect_queueFixedOamEntries_811F214 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sub_811F214(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    FIXED_OAM_ENTRY_COUNT = 3 /* records read from the table at dword_811F234 */
};

/* Queue the three fixed OAM entries from the table at dword_811F234.
 * Each 8-byte record holds the two words of one entry (passed as attr01 and attr2);
 * each is queued on layer 0 with list position 1. */
void queue_fixed_oam_entries(void) {
    const Rec_dword_811F234 *entry = dword_811F234;
    for (u32 i = 0; i < FIXED_OAM_ENTRY_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28_sub_811F214(entry->unk_00, entry->unk_04, 0, 1);
        entry += 1;
    }
}

/* naviSelect_queueFixedOamEntries_811F214: no inputs or results. The original's push/pop restores the
 * saved registers, so the adapter writes no outputs. */
Next naviSelect_queueFixedOamEntries_811F214(void) {
    queue_fixed_oam_entries();
    RETURN_TO_CALLER();
}

/* ── replaySpriteFrames_811F24C ── */
enum { REPLAY_MAX_FRAMES = 3, REPLAY_OAM_LAYER = 0, REPLAY_OAM_ORDER = 1 };

/* State block of the replay, layout as this function uses it. */

/* OAM data of one sprite frame in the ROM table, layout as this function uses it. */

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Reveal one more sprite frame (up to 3), then queue an OAM entry for each revealed frame.
 * Returns the OAM layer the frames were queued on. */
u32 replay_sprite_frames(SpriteReplayState *state, const SpriteReplayFrame *frame) {
    u32 count = state->RevealedFrameCount + 1;
    if (count <= REPLAY_MAX_FRAMES) {
        state->RevealedFrameCount = count;
    }

    s32 index = 0;
    /* The first frame is always queued; the count is only tested after a call. */
    do {
        queue_sprite_oam_entry(frame->Attr01, frame->Attr2, REPLAY_OAM_LAYER, REPLAY_OAM_ORDER);
        frame++;
        index++;
    } while (index < state->RevealedFrameCount);

    return REPLAY_OAM_LAYER;
}

/* replaySpriteFrames_811F24C(r5 = state block) -> r2 = OAM layer */
Next replaySpriteFrames_811F24C(void) {
    R2 = replay_sprite_frames(G(SpriteReplayState, R5), G(SpriteReplayFrame, A_dword_811F278));
    RETURN_TO_CALLER();
}

/* ── getCurrentMapBgm_811F290 ── */
enum {
    /* table index of the first map group numbered from MAP_GROUP_REAL_WORLD_START */
    REAL_WORLD_TABLE_INDEX = 7
};

/* Return the BGM id for the current map (0xFF = no BGM assigned). */
u32 current_map_bgm(void) {
    GameState *state = eToolkit.GameStatePtr;
    u32 map_group = state->MapGroup;

    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        map_group = map_group - MAP_GROUP_REAL_WORLD_START + REAL_WORLD_TABLE_INDEX;
    }

    u32 map_number = state->MapNumber;

    return off_811F2B0[map_group][map_number];
}

Next getCurrentMapBgm_811F290(void) {
    R0 = current_map_bgm();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_drawAndAdvanceAnimRow_811F508 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline u32 call_battleObject_queueOamFromTableRow_811FAF4(u32 coords, u32 packed, u32 row, u32 table,
                                                                 u32 extra_attr) {
    u32 left_r1 = packed;
    u32 result = queue_oam_from_table_row(coords, packed, row, G(u16, table), extra_attr, &left_r1);
    return result;
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline u32 call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    return read_anim_table_byte(index, table).byte;
}

enum {
    ANIM_SPRITE_COORDS = 0x10 << 16,    /* packed screen position of the animated sprite */
    ANIM_SPRITE_EXTRA_ATTR = 0x40000000 /* extra OAM attribute bits of that sprite */
};

/* Draw the object's current animation row, then count down the row's duration.
 * When it runs out, move to the next row and load that row's duration.
 * In the object: unk_0A is the current row of the animation table, unk_0B the frames left on that row;
 * nothing is drawn or animated while unk_10 is nonzero. */
void draw_and_animate_811F508(Rec_draw_and_animate_811F508_object *object) {
    if (object->unk_10 != 0) {
        return;
    }

    u32 row = object->unk_0A;
    u32 next_row = call_battleObject_queueOamFromTableRow_811FAF4(ANIM_SPRITE_COORDS, 0, row, A_byte_811EBD0,
                                                                  ANIM_SPRITE_EXTRA_ATTR);

    u32 frames_left = object->unk_0B - 1;
    object->unk_0B = frames_left;
    if (frames_left != 0) {
        return;
    }

    object->unk_0A = next_row;
    u32 duration = call_battleObject_advanceAnimTableBy0xFF_8120CC8(next_row, byte_811EBDA);
    object->unk_0B = duration;
}

/* battleObject_drawAndAdvanceAnimRow_811F508(r5 = object); r7 is left as the OAM queueing call sets it.
 * r4 is preserved for the caller, although the OAM call takes an argument in it. */
Next battleObject_drawAndAdvanceAnimRow_811F508(void) {
    u32 caller_r4 = R4;
    draw_and_animate_811F508(G(Rec_draw_and_animate_811F508_object, R5));
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── CopyBackgroundTiles_onNaviSelect_811F54C ── */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_get_cur_pet_navi(void) {
    return read_cur_pet_navi().navi;
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* ROM pointer table off_811F5B8: one tile-id array per 32x32 block row. */
#define TILE_ID_TABLE off_811F5B8

enum {
    SCROLL_STEP_FRAMES = 2,       /* frames between two steps of the row counter */
    ROW_COUNTER_LIMIT = 8,        /* the row counter never reaches this */
    NAVI_OVERLAY_ROW = 3,         /* row that changes while a navi is selected on the PET */
    NAVI_OVERLAY_TABLE_INDEX = 8, /* table entry with the navi's tiles for that row */
    COPY_COLUMN_OFFSET = 4,       /* first column, relative to the base column */
    COPY_FIRST_ROW = 3,           /* first tile row of block row 0 */
    COPY_WIDTH = 9,               /* tiles per copied row */
    COPY_HEIGHT = 2,              /* tile rows per block row */
    TILE_BLOCK_INDEX = 0          /* 32x32 background tile block written to */
};

/* Scroll the navi select screen's background up by one block row:
 *  - tick the scroll timer; when it runs out, reload it and step the row
 *    counter (never letting it reach the limit),
 *  - then copy every block row from the row counter down to 0, taking the
 *    tile ids from the table entry for that row; while a navi is selected on
 *    the PET, one row uses the extra (navi-specific) tile table instead.
 * Returns the counter value the final loop decrement consumed (always 0). */
u32 navi_select_scroll_background(Rec_navi_select_scroll_background_work *work) {
    bool naviSelected = call_get_cur_pet_navi() != 0;

    if (--work->unk_0D == 0) { /* scroll timer */
        work->unk_0D = SCROLL_STEP_FRAMES;
        u32 nextRow = work->unk_0E + 1;
        if (nextRow < ROW_COUNTER_LIMIT) {
            work->unk_0E = nextRow; /* row counter */
        }
    }

    s32 row = work->unk_0E;
    while (row >= 0) {
        s32 baseColumn = work->unk_10;
        u32 tableIndex = row;
        if (row == NAVI_OVERLAY_ROW && naviSelected) {
            tableIndex = NAVI_OVERLAY_TABLE_INDEX;
        }
        copy_background_tile_block(baseColumn + COPY_COLUMN_OFFSET, COPY_FIRST_ROW + COPY_HEIGHT * (u32)row,
                                   TILE_BLOCK_INDEX, TILE_ID_TABLE[tableIndex], COPY_WIDTH, COPY_HEIGHT);
        row--;
    }

    return row + 1;
}

/* CopyBackgroundTiles_onNaviSelect_811F54C(r5 = work struct) */
Next CopyBackgroundTiles_onNaviSelect_811F54C(void) {
    u32 savedR4 = R4, savedR5 = R5;
    u32 lastCounter = navi_select_scroll_background(G(Rec_navi_select_scroll_background_work, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── sprite_repackAndQueueTiles_811F5DC ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_gfx_transfer(u32 r0_val, u32 r1_val, u32 r2_val) {
    queue_eight_word_transfer(r0_val, r1_val, r2_val);
}

enum {
    TILE_WORDS = 8,
    TILES_PER_ROW = 2,
    ROW_WORDS = TILES_PER_ROW * TILE_WORDS,
    ROW_BYTES = ROW_WORDS * sizeof(u32),
    LARGE_BLOCK_ROWS = 4,
    SMALL_BLOCK_ROWS = 2
};

/* Pack each block one tile column at a time, taking four rows,
 * then two rows, then a single remaining row. */
static void repack_tile_rows(const SpriteTileRow *source, u32 *packed, u32 height) {
    u32 first_row = 0;
    s32 rows_left = height;

    while (1) {
        u32 block_rows;

        if (rows_left >= LARGE_BLOCK_ROWS) {
            block_rows = LARGE_BLOCK_ROWS;
        } else if (rows_left >= SMALL_BLOCK_ROWS) {
            block_rows = SMALL_BLOCK_ROWS;
        } else if (rows_left >= 1) {
            block_rows = 1;
        } else {
            return;
        }

        rows_left -= block_rows;

        for (u32 column = 0; column < TILES_PER_ROW; ++column) {
            for (u32 row = 0; row < block_rows; ++row) {
                const u32 *tile = source[first_row + row].tiles[column];

                for (u32 word = 0; word < TILE_WORDS; ++word) {
                    *packed++ = tile[word];
                }
            }
        }

        first_row += block_rows;
    }
}

/* Repack the source tile rows into the packed buffer, then queue its transfer. */
void transfer_tiles(SpriteTileRow *src, u32 *dst, u32 width, u32 height) {
    repack_tile_rows(src, dst, height);

    /* Queue the packed tiles at the requested VRAM destination. */
    call_queue_gfx_transfer((uintptr_t)dst, width, height * ROW_BYTES);
}

Next sprite_repackAndQueueTiles_811F5DC(void) {
    transfer_tiles(G(SpriteTileRow, R0), G(u32, R1), R2, R3);
    RETURN_TO_CALLER();
}

/* ── pet_prepareMenuOnReturn_811F6C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_pet_prepareMenuOnReturn_811F6C0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    SUBMENU_WORK_SIZE = 0x80,    /* bytes of the submenu work area cleared on return */
    PET_MENU_LAST_PAGE_INDEX = 4 /* byte of the PET menu data holding the last selected page */
};

/* Re-enter the PET menu: clear the submenu work area, restore the last selected page
 * (times 4) as the cursor, and record the current map as the last one visited. */
void prepare_menu_on_return(void) {
    SubMenu *submenu = eToolkit.SubmenuPtr;
    call_ZeroFillByWord_pet_prepareMenuOnReturn_811F6C0((uintptr_t)submenu, SUBMENU_WORK_SIZE);

    u8 last_page = ePETMenuData[PET_MENU_LAST_PAGE_INDEX];
    submenu->idx_00 = last_page << 2;

    GameState *game_state = eToolkit.GameStatePtr;
    /* one halfword store, starting at the last-map-group byte */
    *(u16 *)&game_state->LastMapGroup = game_state->MapId;
}

/* pet_prepareMenuOnReturn_811F6C0(r10 = toolkit). r2 is left by ZeroFillByWord,
 * and r4 and r5 are restored to their entry values, so nothing else is written. */
Next pet_prepareMenuOnReturn_811F6C0(void) {
    prepare_menu_on_return();
    RETURN_TO_CALLER();
}

/* ── petMenu_openSubmenuAndSaveMapGroup_811F6E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_811F6E0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    SUBMENU_BLOCK_SIZE = 0x80,    /* bytes of the submenu block that are cleared */
    PET_MENU_INITIAL_INDEX = 0x10 /* starting value of the submenu's first index byte */
};

/* Opens the PET menu: clears the submenu block, sets its starting index and cursor,
 * and saves the current map (group and number) as the last map in the game state. */
void init_pet_menu(void) {
    SubMenu *submenu = eToolkit.SubmenuPtr;
    call_ZeroFillByWord_sub_811F6E0((uintptr_t)submenu, SUBMENU_BLOCK_SIZE);

    submenu->idx_00 = PET_MENU_INITIAL_INDEX;
    submenu->YesNoCursor = 1;

    GameState *game_state = eToolkit.GameStatePtr;
    /* one halfword store: it starts at the last map group and also covers the byte after it */
    *(u16 *)&game_state->LastMapGroup = game_state->MapId;
}

/* petMenu_openSubmenuAndSaveMapGroup_811F6E0(r10 = toolkit) -> nothing; r4 and r5 are restored to their entry values */
Next petMenu_openSubmenuAndSaveMapGroup_811F6E0(void) {
    init_pet_menu();
    RETURN_TO_CALLER();
}

/* ── pet_menuExitToMap_811F708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void exit_to_map(void);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map();
}

enum {
    EXIT_MAP_FADE_PARAM = 8,    /* map-enter fade parameter used when leaving the PET */
    PET_MENU_STATE_EXIT = 0x14, /* PET menu state: leaving to the map */
    PET_MENU_EXIT_UNK_09 = 3    /* value of the byte at 0x09 on exit */
};

/* PET menu data block, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 unk_01;
    u8 pad_02[6];
    u8 unk_08;
    u8 unk_09;
} PetMenuData;

/* pet_menuExitToMap_811F708: 0811F708-0811F726 THUMB. Runs the exit-to-map sequence, sets the map-fade
 * parameter, and resets the PET menu data to its exit state. Returns the address of the PET menu data. */
u32 pet_menuExitToMap(void) {
    call_next_exitToMap_811F728();

    /* Map transition: fade parameter in the game state. */
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->EnterMapFadeType = EXIT_MAP_FADE_PARAM;

    PetMenuData *petMenu = (PetMenuData *)ePETMenuData;
    petMenu->State = PET_MENU_STATE_EXIT;
    petMenu->unk_01 = 0;
    petMenu->unk_08 = 0;
    petMenu->unk_09 = PET_MENU_EXIT_UNK_09;

    return A_ePETMenuData;
}

Next pet_menuExitToMap_811F708(void) {
    pet_menuExitToMap();
    RETURN_TO_CALLER();
}

/* ── next_exitToMap_811F728 ── */
u32 apply_overlay_palette(u32 entry_index);
Sub809F68C_Result clear_npc_busy_flags(void);
u32 hide_chatbox_visible(void);
u32 clear_eflags_bits(u32 mask);

enum {
    MAP_EXIT_MAIN_JUMP_GAME_STATE = 4, /* main loop entry that runs the game-state handler */
    MAP_EXIT_LCD_CONTROL = 0x40,       /* display control value: 1D sprite tile mapping */
    MAP_EXIT_OVERLAY_PALETTE = 6,      /* overlay palette table entry used when leaving */
    MAP_EXIT_CHATBOX_EFLAGS = 0x40     /* chatbox event flag bits to clear */
};

/* Leave the current mode for the overworld: request the map-enter game state,
 * reset the display mode, and clear the overlay, NPC busy and chatbox state.
 * Returns what the NPC busy-flag sweep reports about its walk over the NPCs. */
static Sub809F68C_Result leave_for_overworld(void) {
    /* Main loop jumps to the game-state handler. */
    u8 *mainJumpIndex = eToolkit.MainJumptableIndexPtr;
    *mainJumpIndex = MAP_EXIT_MAIN_JUMP_GAME_STATE;

    /* The game-state handler then enters the map (subsystem 0). */
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->SubsystemIndex = 0;

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl = MAP_EXIT_LCD_CONTROL;

    apply_overlay_palette(MAP_EXIT_OVERLAY_PALETTE);
    Sub809F68C_Result npcSweep = clear_npc_busy_flags();
    hide_chatbox_visible();
    clear_eflags_bits(MAP_EXIT_CHATBOX_EFLAGS);
    return npcSweep;
}

/* Leave the current map and return to the overworld. */
void exit_to_map(void) {
    leave_for_overworld();
}

/* Entry point: r10 holds the toolkit pointer. */
Next next_exitToMap_811F728(void) {
    Sub809F68C_Result npcSweep = leave_for_overworld();
    R2 = npcSweep.r2;
    RETURN_TO_CALLER();
}

/* ── battle_resetAndInitScene ── */
u32 reset_game_and_goto_main_state(void);
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state_r5, u32 *out_r0, u32 *out_r1);

enum { SUBMENU_STATE_BATTLE_SCENE_START = 0x18 };

/* Tear down the current mode, set the submenu state and initialise the battle
 * scene. Returns both values the scene init produces. */
SceneStartResult start_battle_scene(Rec_init_battle_scene_sub_8129248_state_r5 *scene_state) {
    SceneStartResult result;

    reset_game_and_goto_main_state();

    eToolkit.SubmenuPtr->idx_00 = SUBMENU_STATE_BATTLE_SCENE_START;

    init_battle_scene_sub_8129248(scene_state, &result.status, &result.init_value);
    return result;
}

void reset_and_init_scene(u32 saved_a, Rec_init_battle_scene_sub_8129248_state_r5 *scene_arg_in, u32 saved_c,
                          u32 saved_d, u32 saved_e, u32 saved_f, u32 saved_g) {
    start_battle_scene(scene_arg_in);
}

Next battle_resetAndInitScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 caller_r9 = R9, caller_r11 = R11;
    SceneStartResult result = start_battle_scene(G(Rec_init_battle_scene_sub_8129248_state_r5, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R9 = caller_r9, R11 = caller_r11;
    RETURN_TO_CALLER();
}

/* ── SubMenuControl ── */
void handle_chip_folder_menu(SubMenu *menu, u32 sound_param);
void dispatch_subchip_menu(SubMenu *state);
u32 dispatch_library_menu(SubMenu *menu);
void run_status_menu_handler(BattleObject *battle_object, u32 sound_param);
void run_email_submenu_handler(u32 sound_param, u32 row_work_a, u32 row_work_b, u32 entry_value7);
void dispatch_key_item_menu(SubMenu *menu, u32 sound_param);
void comm_menu_execute(u32 entry_r5);
u32 dispatch_save_menu_phase(SubMenu *state, SubMenu *menu_state);
void dispatch_battle_update(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg);
void dispatch_beastsp_handler(SubMenu *menu);
void run_beastsp_dialog(u32 tile_base, u32 piece_word, u32 table_word);
u32 battle_run_state_handler_for_unit(SubMenu *menu, u32 sound_param, u32 summon_first, u32 summon_third,
                                      u32 summon_fourth);
void run_event_scene_state(SubMenu *scene, BattleState *battle, BattleObject *obj, Chatbox *box, u32 boxAddress);
RngStep advance_rng_GetRNG(void);

/* Screens of the pause ("sub") menu, as byte offsets into its handler table. The screens from SUBMENU_UNK_20 on have no
 * known name yet; the comments give their original routines. */
enum SubmenuScreen {
    SUBMENU_CHIP_FOLDER = 0x00,
    SUBMENU_SUB_CHIP = 0x04,
    SUBMENU_LIBRARY = 0x08,
    SUBMENU_MEGAMAN = 0x0C,
    SUBMENU_EMAIL = 0x10,
    SUBMENU_KEY_ITEMS = 0x14,
    SUBMENU_COMM = 0x18,
    SUBMENU_SAVE = 0x1C,
    SUBMENU_UNK_20 = 0x20, /* battleObject_dispatchUpdateByState_8133200 */
    SUBMENU_UNK_24 = 0x24, /* beastsp_dispatchHandler_81356D4 */
    SUBMENU_UNK_28 = 0x28, /* battleObject_runBeastSpFunction_8136DE0 */
    SUBMENU_UNK_2C = 0x2C, /* battle_runStateHandler */
    SUBMENU_UNK_30 = 0x30  /* subMenu_runEventSceneState_8128CBC */
};

/* Run one frame of the menu's screen. The values besides the menu and the sound parameter are leftovers of the caller that
 * some screens pass on. */
static void run_submenu_screen(SubMenu *menu, u32 sound_param, u32 work_a, u32 work_b, u32 work_c, u32 table_word) {
    switch (menu->idx_00) {
    case SUBMENU_CHIP_FOLDER:
        handle_chip_folder_menu(menu, sound_param);
        break;
    case SUBMENU_SUB_CHIP:
        dispatch_subchip_menu(menu);
        break;
    case SUBMENU_LIBRARY:
        dispatch_library_menu(menu);
        break;
    case SUBMENU_MEGAMAN:
        run_status_menu_handler((BattleObject *)menu, sound_param);
        break;
    case SUBMENU_EMAIL:
        run_email_submenu_handler(sound_param, work_a, work_b, work_c);
        break;
    case SUBMENU_KEY_ITEMS:
        dispatch_key_item_menu(menu, sound_param);
        break;
    case SUBMENU_COMM:
        comm_menu_execute((uintptr_t)menu);
        break;
    case SUBMENU_SAVE:
        dispatch_save_menu_phase(menu, menu);
        break;
    case SUBMENU_UNK_20:
        dispatch_battle_update(menu, sound_param, work_a, work_b);
        break;
    case SUBMENU_UNK_24:
        dispatch_beastsp_handler(menu);
        break;
    case SUBMENU_UNK_28:
        run_beastsp_dialog(sound_param, work_b, table_word);
        break;
    case SUBMENU_UNK_2C:
        battle_run_state_handler_for_unit(menu, sound_param, work_a, work_b, work_c);
        break;
    case SUBMENU_UNK_30:
        run_event_scene_state(menu, (BattleState *)menu, (BattleObject *)menu, (Chatbox *)menu, (uintptr_t)menu);
        break;
    default: /* the other table entries are empty */
        break;
    }
}

/* One frame of the pause menu: run its screen, then step the random number generator, except on two screens under the
 * communication menu. */
void update_submenu(u32 sound_param, u32 work_a, u32 work_b, u32 work_c, u32 table_word) {
    SubMenu *menu = eToolkit.SubmenuPtr;
    run_submenu_screen(menu, sound_param, work_a, work_b, work_c, table_word);
    /* the handler may have changed the screen */
    bool keeps_rng =
        menu->idx_00 == SUBMENU_COMM && (menu->JumpOffset01 == SUBMENU_COMM || menu->JumpOffset01 == SUBMENU_SAVE);
    if (!keeps_rng) {
        advance_rng_GetRNG();
    }
}

/* SubMenuControl() */
Next SubMenuControl(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R5 = (u32)(uintptr_t)eToolkit.SubmenuPtr; /* the handlers that still take the menu in a register find it here */
    update_submenu(R2, saved_r4, saved_r6, saved_r7, R12);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
