/*
 * menu/library_menu.c
 * The chip library with its lists and pages.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── HandleLibraryMenu8124B3C ── */
u32 init_library(SubMenu *menu);
void dispatch_battle_phase(u32 r5, u32 r10);
u32 handle_chatbox_flag_action(u32 *flag_address);

/* States of the library screen, as byte offsets into its handler table. */
enum { LIBRARY_INIT = 0, LIBRARY_RUN = 4, LIBRARY_CLOSE = 8 };

/* Run the handler of the library screen's state. Returns 1 when the screen closes on a pending chatbox event, else 0. */
u32 dispatch_library_menu(SubMenu *menu) {
    u32 flag_address;
    switch (menu->JumpOffset01) {
    case LIBRARY_INIT:
        return init_library(menu);
    case LIBRARY_RUN:
        dispatch_battle_phase((uintptr_t)menu, A_eToolkit);
        return 0;
    case LIBRARY_CLOSE:
        return handle_chatbox_flag_action(&flag_address);
    default: /* past the handler table */
        return 0;
    }
}

/* HandleLibraryMenu8124B3C(r5 = menu) -> r0 = 1 when the screen closes on a pending chatbox event */
Next HandleLibraryMenu8124B3C(void) {
    u32 menu = R5, saved_r7 = R7;
    R0 = dispatch_library_menu(G(SubMenu, menu));
    R5 = menu, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_init_8124B5C ── */
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_palette_3001960(void);
void zero_fill_bg_tile_id_blocks(void);
u32 apply_overlay_palette(u32 entry_index);
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
void build_background_table_and_decompress(void);
void draw_label_text_strips(u16 *strips);
ChipTally tally_event_chips(u32 category);
ChipTableResult build_chip_availability_table(void);
s32 scan_chips_into_buffer(void);
u32 build_pack_data(void);
u32 rebuild_chip_collection_list(CollectedChipEntry *list, CollectedChipEntry *list_end);
u32 build_chip_filter(void);
void reset_records(u32 *flag_word);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
void load_scene_backgrounds(Rec_load_scene_backgrounds_scene_ptr *scene);
void draw_cust_folder_slots(SubMenu *folder, u32 *icon_vram);
CopyTilesResult redraw_object_tiles(SubMenu *obj);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    LIBRARY_OVERLAY_PALETTE = 0x10,
    LIBRARY_LCD_CONTROL = 0x7F40,
    LIBRARY_FIRST_PAGE = 4, /* the value of the phase byte after the setup */
    LIBRARY_FRAMES = 0xA0,
    LIBRARY_PAGES = 3,     /* one more with the fifth kind of chips */
    CHIP_KIND_CLASS_2 = 2, /* the kinds of chips as the counter numbers them */
    CHIP_KIND_NAVI = 4,
    CHIP_KIND_SECRET = 5,
    LIBRARY_ICON_VRAM = 0x06006C00,
    LIBRARY_FADE = 8,
    LIBRARY_FADE_FRAMES = 0x10
};

/* Open the chip library: clear the screen, count the collected chips of each kind, build the lists of the pages and draw
 * the first one. Returns 0: the library goes on. */
u32 init_library(SubMenu *menu) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 flag_word; /* what the reset looked at last: nobody needs it here */

    zero_fill_vram_zeroFillVRAM();
    zero_fill_palette_3001960();
    zero_fill_bg_tile_id_blocks();
    apply_overlay_palette(LIBRARY_OVERLAY_PALETTE);

    render_info->LCDControl = LIBRARY_LCD_CONTROL;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;
    init_chip_sprite_slot_buffer(0, menu, 0);

    menu->JumpOffset01 = LIBRARY_FIRST_PAGE;
    menu->JumpOffset02 = 0;
    build_background_table_and_decompress();
    draw_label_text_strips((u16 *)(uintptr_t)A_unk_201CC20);
    menu->FrameTimer = LIBRARY_FRAMES;
    menu->Unk_78 = LIBRARY_FRAMES;

    menu->SpriteSource = tally_event_chips(0).count;
    menu->PendingOperation = tally_event_chips(1).count;
    menu->HistoryCursor = tally_event_chips(CHIP_KIND_CLASS_2).count;
    menu->AltFlag = tally_event_chips(CHIP_KIND_SECRET).count;
    menu->PaletteStep = menu->AltFlag != 0 ? LIBRARY_PAGES + 1 : LIBRARY_PAGES;
    menu->SpawnState = tally_event_chips(CHIP_KIND_NAVI).count;

    menu->TileAttr12 = build_chip_availability_table().count;
    menu->SavedIndex = scan_chips_into_buffer();
    menu->CursorBPrev = build_pack_data();
    menu->PageScroll = rebuild_chip_collection_list((CollectedChipEntry *)(uintptr_t)A_dword_201F420,
                                                    (CollectedChipEntry *)(uintptr_t)A_eCollectedChipListBuffer);
    menu->TileIndexHigh = build_chip_filter();

    reset_records(&flag_word);
    walk_emotion_records((EmotionRecord *)(uintptr_t)A_byte_8124AE0, 0, 0);
    load_scene_backgrounds((Rec_load_scene_backgrounds_scene_ptr *)menu);
    draw_cust_folder_slots(menu, (u32 *)(uintptr_t)LIBRARY_ICON_VRAM);
    redraw_object_tiles(menu);

    anim_table_read_result duration = read_anim_table_byte(0, (u8 *)(uintptr_t)A_dword_8124A94);
    menu->SubStateOffset = duration.index | duration.byte << 4;
    set_screen_fade(LIBRARY_FADE, LIBRARY_FADE_FRAMES, 0);
    return 0;
}

/* battle_init_8124B5C(r5 = library menu) -> r0 = 0 */
Next battle_init_8124B5C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = init_library(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_8124C30 ── */
/* sub_8124C30: Battle-phase dispatcher.
 *
 * The work object at r5 stores the current battle-phase byte at +0x02.  That byte
 * is used as a *byte* offset into the handler table at off_8124C44 (the original
 * does ldr r0,[r0,r1] with no scaling, so the byte already encodes the table
 * index in 4-byte units: 0, 4, 8 … 0x4C for the 20 entries).  The selected
 * handler runs with r0 = its own address and r1 = the phase byte; r2, r5, r10
 * are passed through untouched.  After the handler returns the dispatcher forces
 * r0 = 0 (which also clears N and sets Z).
 *
 * Everything else (r1, r2, r3, r5, r7–r12, lr, c, v) is whatever the handler left.
 */

#define BATTLE_PHASE_BYTE(r5) ((u32)LD8((r5) + 2))

/* register form: the target is one of twenty thumb handler addresses read from
 * the jump table; those routines have no typed wrappers and the dispatcher must
 * hand every register and the c/v flags straight through to its caller. */
void dispatch_battle_phase(u32 r5, u32 r10) {
    u32 phase = BATTLE_PHASE_BYTE(r5);
    u32 handler = LD32(A_off_8124C44 + phase);

    R0 = handler; /* original: bx r0 with the target still in r0       */
    R1 = phase;   /* original: ldrb r1,[r5,#2] before the table load   */
    R5 = r5;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
}

/* sub_8124C30(r2, r5 = work object, r10) -> r0 = 0.
 * r1, r2, r3, r5, r7–r12, lr and c/v pass through from the phase handler. */
Next sub_8124C30(void) {
    dispatch_battle_phase(R5, R10);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_8124C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_cust_folder_slots(SubMenu *folder, u32 *icon_vram);

u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
u32 set_field13_with_result(u32 value, u32 id);
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}
MenuInputResult menu_handle_start_and_dpad(u32 obj_off, u32 sound_arg, SubMenu *menu, u32 list_index, u32 wrap_flag);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
queue_fixed_oam_result queue_fixed_animated_oam(u32 element_buffer, u32 extra_arg);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);

enum {
    FOLDER_CHIP_ICON_VRAM = 0x06006C00, /* tile memory that receives the chip icons */
    FIRST_SPRITE_OF_FIRST_GROUP = 4,    /* pool index where the first trio of sprites starts */
    FIRST_SPRITE_OF_SECOND_GROUP = 7,   /* pool index where the second trio of sprites starts */
};

/* Values the menu frame leaves behind for its caller. */
typedef struct {
    u32 last_object;
    u32 obj_off;
    u32 list_index;
    u32 wrap_flag;
} BattleFrameResult;

/* Battle menu state, one frame: reset the window effect, latch the cursor positions,
 * handle Start/D-pad input, run the transition and folder drawing, then queue
 * the menu's sprites and OAM entries. */
static BattleFrameResult battle_frame_update(SubMenu *menu, u32 tile_end_col, u32 reveal_word, u32 last_object,
                                             u32 obj_off, u32 list_index, u32 wrap_flag) {
    BattleFrameResult out;
    u32 last_offset;

    init_chip_sprite_slot_buffer(0, menu, 0);
    u32 sound_arg = set_field13_with_result(0, 1);

    menu->YesNoCursor = 0;
    menu->HealAmountLeft = menu->SelectedIndex;
    menu->ScrollXPrev = menu->ScrollX;

    /* Input is handled only while the screen fade check allows it. */
    if (!call_IsScreenFadeActive()) {
        MenuInputResult input = menu_handle_start_and_dpad(0, sound_arg, menu, list_index, wrap_flag);
        obj_off = input.obj_off;
        list_index = input.list_index;
        wrap_flag = input.wrap_flag;
    }

    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    draw_cust_folder_slots(menu, (u32 *)(uintptr_t)FOLDER_CHIP_ICON_VRAM);
    queue_fixed_oam_result fixed_oam = queue_fixed_animated_oam((uintptr_t)menu, transition.last_object);

    fill_halfword_pairs(menu->SpriteSource, menu->TileAttr12, FIRST_SPRITE_OF_FIRST_GROUP, &last_offset);
    fill_halfword_pairs(menu->PendingOperation, menu->SavedIndex, FIRST_SPRITE_OF_SECOND_GROUP, &last_offset);

    queue_status_oam_entries(transition.tile_end_col, (uintptr_t)menu, reveal_word, fixed_oam.extra_arg);
    /* The second argument is only handed back in the result, which is not used here. */
    queue_battle_oam_entry(menu, 0);

    out.last_object = fixed_oam.extra_arg;
    out.obj_off = obj_off;
    out.list_index = list_index;
    out.wrap_flag = wrap_flag;
    return out;
}

/* Thin adapter: sub_8124C94(r5 = battle submenu) -> r7, r8, r9, r12 */
Next sub_8124C94(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_lr = LR;
    BattleFrameResult s = battle_frame_update(G(SubMenu, R5), R4, R6, R7, R8, R9, R12);
    R5 = saved_r5, R6 = saved_r6, LR = saved_lr;
    R7 = s.last_object, R8 = s.obj_off, R9 = s.list_index, R12 = s.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── sub_8124CE8 ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);

void draw_cust_folder_slots(SubMenu *folder, u32 *icon_vram);

u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged);

enum {
    CURSOR_MOVED_sub_8124CE8 = 0xFF,
    TIMER_STEP = 2,                   /* amount the countdown drops each frame */
    TIMER_END = 0x8E,                 /* the countdown stops here */
    STATE_COUNTDOWN_DONE = 0x0C,      /* submenu state once the countdown has ended */
    SPRITE_PAIR_FIRST = 4,            /* first pool struct given the sprite source pair */
    OPERATION_PAIR_FIRST = 7,         /* first pool struct given the pending operation pair */
    OPERATION_USES_SAVED_INDEX = 0x27 /* the only pending operation that passes the saved index on */
};

/* Counts the submenu's timer down, refreshes the transition and folder screens,
 * and sets the halfword pairs of two groups of sprite structs.
 * Returns the object the battle transition reports as last redrawn. */
static u32 update_folder_transition(SubMenu *menu, u32 tile_end_col, u32 last_object) {
    init_chip_sprite_slot_buffer(0, menu, 0);

    /* Count down. At or below the end value, clamp the timer and finish. */
    u32 timer = menu->FrameTimer - TIMER_STEP;
    menu->FrameTimer = timer;
    if ((s32)timer <= TIMER_END) {
        menu->FrameTimer = TIMER_END;
        menu->JumpOffset02 = STATE_COUNTDOWN_DONE;
    }

    menu->CursorMoved = CURSOR_MOVED_sub_8124CE8;

    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    draw_cust_folder_slots(menu, folder_chip_icon_vram);
    redraw_folder_screen(menu, folder_screen_icon_vram, 0);

    u32 last_offset;
    fill_halfword_pairs(menu->SpriteSource, menu->TileAttr12, SPRITE_PAIR_FIRST, &last_offset);

    u32 operation = menu->PendingOperation;
    u32 saved_index = 0;
    if (operation == OPERATION_USES_SAVED_INDEX) {
        saved_index = menu->SavedIndex;
    }
    fill_halfword_pairs(operation, saved_index, OPERATION_PAIR_FIRST, &last_offset);

    return transition.last_object;
}

/* sub_8124CE8(r5 = submenu) -> r7 = last object redrawn by the battle transition */
Next sub_8124CE8(void) {
    u32 saved5 = R5, saved6 = R6, saved8 = R8, saved9 = R9, saved12 = R12;
    R7 = update_folder_transition(G(SubMenu, R5), R4, R7);
    R5 = saved5, R6 = saved6, R8 = saved8, R9 = saved9, R12 = saved12;
    RETURN_TO_CALLER();
}

/* ── battle_objTickTimerAndRefreshSpritePairs_8124D30 ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void draw_cust_folder_slots(SubMenu *folder, u32 *icon_vram);
u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);

#define FOLDER_SLOT_ICONS_VRAM 0x06006C00u
#define FOLDER_LIST_ICONS_VRAM 0x06007000u

enum {
    TIMER_STEP_battle_objTickTimerAndRefreshSpritePairs_8124D30 = 2,
    TIMER_END_battle_objTickTimerAndRefreshSpritePairs_8124D30 = 160,
    NO_CURSOR_MOVE = 0xFF,
    FIRST_SPRITE_PAIR_GROUP = 4,
    SECOND_SPRITE_PAIR_GROUP = 7,
    OPERATION_SHOWS_SAVED_INDEX = 0x27
};

/* One frame of the folder screen: count its timer up to the end, redraw the screen and set the
 * values of its two groups of sprites. */
static BattleTransitionResult update_object_timer_and_sprite_pairs(SubMenu *obj, u32 tile_end_col, u32 last_object) {
    u32 last_offset;

    init_chip_sprite_slot_buffer(0, obj, 0);
    obj->FrameTimer += TIMER_STEP_battle_objTickTimerAndRefreshSpritePairs_8124D30;
    if ((s32)obj->FrameTimer >= TIMER_END_battle_objTickTimerAndRefreshSpritePairs_8124D30) {
        obj->FrameTimer = TIMER_END_battle_objTickTimerAndRefreshSpritePairs_8124D30;
        obj->JumpOffset02 = 0;
    }

    obj->CursorMoved = NO_CURSOR_MOVE;
    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(obj, tile_end_col, last_object);
    draw_cust_folder_slots(obj, (u32 *)(uintptr_t)FOLDER_SLOT_ICONS_VRAM);
    redraw_folder_screen(obj, (u32 *)(uintptr_t)FOLDER_LIST_ICONS_VRAM, 0);

    fill_halfword_pairs(obj->SpriteSource, obj->TileAttr12, FIRST_SPRITE_PAIR_GROUP, &last_offset);
    fill_halfword_pairs(obj->PendingOperation,
                        obj->PendingOperation == OPERATION_SHOWS_SAVED_INDEX ? obj->SavedIndex : 0,
                        SECOND_SPRITE_PAIR_GROUP, &last_offset);
    return transition;
}

/* battle_objTickTimerAndRefreshSpritePairs_8124D30(r4, r5 = folder screen, r7) -> r4, r7: what the sprite queue left */
Next battle_objTickTimerAndRefreshSpritePairs_8124D30(void) {
    BattleTransitionResult left = update_object_timer_and_sprite_pairs(G(SubMenu, R5), R4, R7);
    R4 = left.tile_end_col;
    R7 = left.last_object;
    RETURN_TO_CALLER();
}

/* ── sprite_initForBattleEntry_8124D78 ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
u32 set_field13_with_result(u32 value, u32 id);
MenuTickListState tick_menu_input(u32 obj_off, u32 sound_arg, SubMenu *menu, u32 list_index, u32 wrap_flag);
u32 battle_runTransition(SubMenu *entity);
u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged);
AnimOamResult queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C(u32 submenu);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);

enum {
    PAGE_2_LIST_OFFSET = 10, /* the second page's list cursor, as an offset into the menu */
    PAGE_2_LIST_ICON_VRAM = 0x06007000,
    FIRST_KIND_COUNTERS = 4,
    SECOND_KIND_COUNTERS = 7,
    SECOND_KIND_ALL = 0x27 /* chips of the second kind */
};

/* One frame of the library's second page. */
static void show_library_page_2(SubMenu *menu) {
    u32 last_offset; /* what the counters leave: nobody needs it here */

    init_chip_sprite_slot_buffer(0, menu, 0);
    set_field13_with_result(1, 1);
    menu->YesNoCursor = 1;
    menu->CursorA = menu->EntryCount;
    menu->CursorB = menu->CursorAPrev;

    tick_menu_input(PAGE_2_LIST_OFFSET, 0, menu, 0, 0);
    battle_runTransition(menu);
    redraw_folder_screen(menu, (u32 *)(uintptr_t)PAGE_2_LIST_ICON_VRAM, 0);
    queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C((uintptr_t)menu);

    /* the list's length is shown as complete only when every chip of the kind is there */
    fill_halfword_pairs(menu->SpriteSource, menu->TileAttr12, FIRST_KIND_COUNTERS, &last_offset);
    fill_halfword_pairs(menu->PendingOperation, menu->PendingOperation == SECOND_KIND_ALL ? menu->SavedIndex : 0,
                        SECOND_KIND_COUNTERS, &last_offset);

    queue_status_oam_entries(0, (uintptr_t)menu, 0, 0);
    queue_battle_oam_entry(menu, 0);
}

/* sprite_initForBattleEntry_8124D78(r5 = library menu) */
Next sprite_initForBattleEntry_8124D78(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_library_page_2(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = PAGE_2_LIST_OFFSET;
    RETURN_TO_CALLER();
}

/* ── sprite_shieldUpdate_8124DCC ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged);
void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);

#define SLIDE_LIST_ICONS_VRAM  0x06007000u
#define SLIDE_ARENA_ICONS_VRAM 0x06007400u

enum {
    SLIDE_STEP = 2,
    SLIDE_END = 0x7C,
    SLIDE_HALFWAY = 0x86, /* from here on the other list's values show */
    SLIDE_DONE_STATE = 0x18,
    SLIDE_CURSOR_MOVED = 0xFF,
    SLIDE_FIRST_GROUP = 4, /* first sprites of the two groups */
    SLIDE_SECOND_GROUP = 7,
    SLIDE_OTHER_LIST_SOURCE = 5,
    SLIDE_SAVED_INDEX_SOURCE = 0x27
};

/* One frame of the folder screen's slide: count its timer down to the end, redraw the screen and
 * set the values of its two groups of sprites. */
static BattleTransitionResult run_shield_sprite_update(SubMenu *menu, u32 tile_end_col, u32 last_object) {
    u32 last_offset;

    init_chip_sprite_slot_buffer(0, menu, 0);
    menu->FrameTimer -= SLIDE_STEP;
    if ((s32)menu->FrameTimer <= SLIDE_END) {
        menu->FrameTimer = SLIDE_END;
        menu->JumpOffset02 = SLIDE_DONE_STATE;
    }

    menu->CursorMoved = SLIDE_CURSOR_MOVED;
    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    redraw_folder_screen(menu, (u32 *)(uintptr_t)SLIDE_LIST_ICONS_VRAM, 0);
    draw_arena_tiles(menu, (u32 *)(uintptr_t)SLIDE_ARENA_ICONS_VRAM);

    u32 source = menu->SpriteSource;
    u32 value = menu->TileAttr12;
    if ((s32)menu->FrameTimer <= SLIDE_HALFWAY) {
        source = menu->HistoryCursor;
        value = source == SLIDE_OTHER_LIST_SOURCE ? menu->CursorBPrev : 0;
    }
    fill_halfword_pairs(source, value, SLIDE_FIRST_GROUP, &last_offset);
    fill_halfword_pairs(menu->PendingOperation,
                        menu->PendingOperation == SLIDE_SAVED_INDEX_SOURCE ? menu->SavedIndex : 0, SLIDE_SECOND_GROUP,
                        &last_offset);
    return transition;
}

/* sprite_shieldUpdate_8124DCC(r4, r5 = folder screen, r7) -> r4, r7: what the sprite queue left */
Next sprite_shieldUpdate_8124DCC(void) {
    BattleTransitionResult left = run_shield_sprite_update(G(SubMenu, R5), R4, R7);
    R4 = left.tile_end_col;
    R7 = left.last_object;
    RETURN_TO_CALLER();
}

/* ── battle_tickChipFolderScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged);
/* generated wrapper: submenu_redrawFolderScreen calls its typed function redraw_folder_screen directly (C values, no guest registers) */
static inline void call_submenu_redrawFolderScreen_battle_tickChipFolderScreen(u32 menu) {
    redraw_folder_screen(G(SubMenu, menu), G(u32, 0x06007000), 0);
}

void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
/* generated wrapper: bg_drawArenaTiles_8125E78 calls its typed function draw_arena_tiles directly (C values, no guest registers) */
static inline void call_bg_drawArenaTiles_8125E78_battle_tickChipFolderScreen(u32 arena) {
    draw_arena_tiles(G(SubMenu, arena), G(u32, 0x06007400));
}

/* Chip-folder screen tick. */
enum {
    TICK_STEP = 2,                     /* frame counter advance per tick */
    TICK_LIMIT = 0x8E,                 /* the frame counter is held here */
    TICK_LATE = 0x84,                  /* past this tick the first sprite pair comes from the sprite source */
    PHASE_DONE = 0x0C,                 /* phase once the frame counter reaches its limit */
    REDRAW_REQUESTED = 0xFF,           /* value of the cursor-moved word that makes the transition reload the screen */
    CURSOR_KIND_WITH_PREV = 5,         /* history cursor value that uses the previous B cursor */
    OPERATION_WITH_SAVED_INDEX = 0x27, /* pending operation that uses the saved index */
    EARLY_PAIR_FIRST_STRUCT = 4,       /* first pool struct of the cursor's pairs */
    OPERATION_PAIR_FIRST_STRUCT = 7    /* first pool struct of the pending operation's pairs */
};

u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);

/* Advance the chip-folder screen by one tick and redraw it. Returns what the battle transition
 * reports: the tile redraw's end column and the last redrawn object. */
static BattleTransitionResult chipfolder_tick(SubMenu *menu, u32 tile_end_col, u32 last_object) {
    /* Reset the chip sprite slot buffer. */
    init_chip_sprite_slot_buffer(0, menu, 0);

    /* Advance the frame counter. At the limit, hold it and move to the done phase. */
    u32 tick = menu->FrameTimer + TICK_STEP;
    menu->FrameTimer = tick;
    if ((s32)tick >= TICK_LIMIT) {
        menu->FrameTimer = TICK_LIMIT;
        menu->JumpOffset02 = PHASE_DONE;
    }
    menu->CursorMoved = REDRAW_REQUESTED;

    /* Run the transition and redraw the screen and arena tiles. */
    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    call_submenu_redrawFolderScreen_battle_tickChipFolderScreen((uintptr_t)menu);
    call_bg_drawArenaTiles_8125E78_battle_tickChipFolderScreen((uintptr_t)menu);

    /* First sprite update. Its values depend on the frame counter re-read after the redraw. */
    u32 tick_now = menu->FrameTimer;
    u32 value_a;
    u32 value_b;
    if ((s32)tick_now > TICK_LATE) {
        value_a = menu->SpriteSource;
        value_b = menu->TileAttr12;
    } else {
        value_a = menu->HistoryCursor;
        value_b = 0;
        if (value_a == CURSOR_KIND_WITH_PREV) {
            value_b = menu->CursorBPrev;
        }
    }
    u32 last_offset;
    fill_halfword_pairs(value_a, value_b, EARLY_PAIR_FIRST_STRUCT, &last_offset);

    /* Second sprite update, keyed on the pending operation. */
    u32 operation = menu->PendingOperation;
    u32 operation_index = 0;
    if (operation == OPERATION_WITH_SAVED_INDEX) {
        operation_index = menu->SavedIndex;
    }
    fill_halfword_pairs(operation, operation_index, OPERATION_PAIR_FIRST_STRUCT, &last_offset);

    return transition;
}

/* battle_tickChipFolderScreen (0x08124E24): thin adapter. The registers the redraw code may
 * change are put back; the transition's end column and last object are passed out. */
Next battle_tickChipFolderScreen(void) {
    u32 object = R5, saved6 = R6, saved8 = R8, saved9 = R9, saved12 = R12;
    BattleTransitionResult result = chipfolder_tick(G(SubMenu, object), R4, R7);
    R4 = result.tile_end_col, R7 = result.last_object;
    R5 = object, R6 = saved6, R8 = saved8, R9 = saved9, R12 = saved12;
    RETURN_TO_CALLER();
}

/* ── sprite_stage2InitBattleState_8124E7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
/* generated wrapper: bg_drawArenaTiles_8125E78 calls its typed function draw_arena_tiles directly (C values, no guest registers) */
static inline void call_bg_drawArenaTiles_8125E78(u32 arena) {
    draw_arena_tiles(G(SubMenu, arena), G(u32, 0x06007400));
}

u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
u32 set_field13_with_result(u32 value, u32 id);
ListCursorReport handle_submenu_input(u32 param, u32 sound_arg, SubMenu *menu, ListCursorReport report);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
AnimOamResult queue_fixed_anim_entry(u32 anim_buffer);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);

enum {
    STAGE2_FIELD13_VALUE = 2,
    STAGE2_FIELD13_ENTITY = 1,
    STAGE2_OAM_SLOT = 2,
    STAGE2_SUBMENU_PARAM = 0x14,
    HISTORY_CURSOR_WITH_VALUE = 5,       /* history cursor that uses the previous B cursor */
    PENDING_OPERATION_WITH_VALUE = 0x27, /* pending operation that uses the saved index */
    HISTORY_PAIR_FIRST_STRUCT = 4,
    PENDING_PAIR_FIRST_STRUCT = 7
};

typedef struct {
    u32 submenu_param;
    ListCursorReport cursor;
    OamQueueRegs status;
} Stage2InitResult;

/* sprite_stage2InitBattleState_8124E7C: 08124E7C-08124ED4 THUMB, bn6f asm33.s:3733
 * Stage-2 battle state init for the battle submenu object. Runs the setup
 * routines, copies two halfword fields, then queues the OAM entry. */
static Stage2InitResult init_stage2_battle_state(SubMenu *obj, u32 tile_end_col, u32 status_value, u32 last_object,
                                                 ListCursorReport cursor) {
    Stage2InitResult result;
    u32 last_offset;

    /* Reset the chip sprite slot buffer, then set field 13 of the first entity. */
    init_chip_sprite_slot_buffer(0, obj, 0);
    u32 sound_arg = set_field13_with_result(STAGE2_FIELD13_VALUE, STAGE2_FIELD13_ENTITY);

    /* Mark the object as stage 2 and copy the two halfword fields. */
    obj->YesNoCursor = STAGE2_OAM_SLOT;
    obj->ListRow = obj->PieceXOrCount;
    obj->ListTop = obj->PieceY;

    /* Run the submenu input handler, transition, arena tiles, and the fixed animation. */
    result.submenu_param = STAGE2_SUBMENU_PARAM;
    result.cursor = handle_submenu_input(STAGE2_SUBMENU_PARAM, sound_arg, obj, cursor);
    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(obj, tile_end_col, last_object);
    call_bg_drawArenaTiles_8125E78((uintptr_t)obj);
    queue_fixed_anim_entry((uintptr_t)obj);

    /* The previous B cursor is used only for one history cursor value. */
    u32 history = obj->HistoryCursor;
    u32 history_value = 0;
    if (history == HISTORY_CURSOR_WITH_VALUE) {
        history_value = obj->CursorBPrev;
    }
    fill_halfword_pairs(history, history_value, HISTORY_PAIR_FIRST_STRUCT, &last_offset);

    /* The saved index is used only for one pending operation. */
    u32 operation = obj->PendingOperation;
    u32 operation_value = 0;
    if (operation == PENDING_OPERATION_WITH_VALUE) {
        operation_value = obj->SavedIndex;
    }
    fill_halfword_pairs(operation, operation_value, PENDING_PAIR_FIRST_STRUCT, &last_offset);

    /* Reveal the intro graphic, then queue the battle OAM entry. */
    result.status =
        queue_status_oam_entries(transition.tile_end_col, (uintptr_t)obj, status_value, transition.last_object);
    queue_battle_oam_entry(obj, 0);
    return result;
}

Next sprite_stage2InitBattleState_8124E7C(void) {
    u32 object = R5, saved_r6 = R6;
    Stage2InitResult result = init_stage2_battle_state(G(SubMenu, R5), R4, R6, R7, (ListCursorReport){R9, R12});
    R8 = result.submenu_param;
    R9 = result.cursor.index, R12 = result.cursor.wrap_flag;
    R7 = result.status.last_object;
    R5 = object, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_updateSceneFrame ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void redraw_chip_select_scroll_column(SubMenu *scroll);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);

void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
/* generated wrapper: bg_drawArenaTiles_8125E78 calls its typed function draw_arena_tiles directly (C values, no guest registers) */
static inline void call_bg_drawArenaTiles_8125E78_battle_updateSceneFrame(u32 arena) {
    draw_arena_tiles(G(SubMenu, arena), G(u32, 0x06007400));
}

enum {
    SCENE_TIMER_STEP = 2,
    SCENE_TIMER_FLOOR = 0x6A,
    SCENE_TIMER_SECOND_PHASE = 0x72, /* at or below this the first sprite group shows the alternate values */
    SCENE_STEP_TIMER_EXPIRED = 0x24,
    TILEMAP_RELOAD_REQUEST = 0xFF,
    OPERATION_WITH_INDEX = 0x27, /* pending operation that shows the saved index */
    ALT_FLAG_WITH_SCROLL = 0xF,  /* alternate value that shows the page scroll */
    HISTORY_WITH_CURSOR = 5,     /* history cursor that shows the previous cursor */
    FIRST_SPRITE_GROUP = 7,      /* first pool index of each sprite group */
    SECOND_SPRITE_GROUP = 4
};

/* What the transition pump hands back to the caller of the scene update. */
typedef struct {
    u32 tileEndCol;
    u32 lastObject;
} SceneFrameResult;

/* battle_updateSceneFrame: 08124ED4-08124F30 THUMB.
 * Per-frame update of the battle scene: count the scene timer down, redraw the
 * transition, arena and chip-select scroll, and refresh the two scroll sprite
 * groups. */
static SceneFrameResult battle_updateSceneFrameCore(SubMenu *submenu, u32 submenuAddress, u32 tileEndCol,
                                                    u32 lastObject) {
    s32 timer;
    BattleTransitionResult transition;
    u32 valueA;
    u32 valueB;
    u32 lastOffset;

    /* Re-initialise the chip sprite slot buffer. */
    init_chip_sprite_slot_buffer(0, submenu, 0);

    /* Count the scene timer down. At or below the floor, clamp it and move the
     * scene to its next step. */
    timer = submenu->FrameTimer - SCENE_TIMER_STEP;
    submenu->FrameTimer = timer;
    if (timer <= SCENE_TIMER_FLOOR) {
        submenu->FrameTimer = SCENE_TIMER_FLOOR;
        submenu->JumpOffset02 = SCENE_STEP_TIMER_EXPIRED;
    }

    submenu->CursorMoved = TILEMAP_RELOAD_REQUEST;

    /* Redraw the transition, the arena tiles and the chip-select scroll column. */
    transition = run_battle_transition_battle_runTransition_8125444(submenu, tileEndCol, lastObject);
    call_bg_drawArenaTiles_8125E78_battle_updateSceneFrame(submenuAddress);
    redraw_chip_select_scroll_column(submenu);

    /* First scroll sprite group. */
    valueB = 0;
    valueA = submenu->PendingOperation;
    if (valueA == OPERATION_WITH_INDEX) {
        valueB = submenu->SavedIndex;
    }
    if ((s32)submenu->FrameTimer <= SCENE_TIMER_SECOND_PHASE) {
        valueB = 0;
        valueA = submenu->AltFlag;
        if (valueA == ALT_FLAG_WITH_SCROLL) {
            valueB = submenu->PageScroll;
        }
    }
    fill_halfword_pairs(valueA, valueB, FIRST_SPRITE_GROUP, &lastOffset);

    /* Second scroll sprite group. */
    valueB = 0;
    valueA = submenu->HistoryCursor;
    if (valueA == HISTORY_WITH_CURSOR) {
        valueB = submenu->CursorBPrev;
    }
    fill_halfword_pairs(valueA, valueB, SECOND_SPRITE_GROUP, &lastOffset);

    return (SceneFrameResult){transition.tile_end_col, transition.last_object};
}

/* Thin adapter: r5 = battle submenu; r4 and r7 are what the transition pump leaves. */
Next battle_updateSceneFrame(void) {
    u32 savedR5 = R5, savedR6 = R6, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    SceneFrameResult result = battle_updateSceneFrameCore(G(SubMenu, R5), R5, R4, R7);
    R4 = result.tileEndCol;
    R7 = result.lastObject;
    R5 = savedR5, R6 = savedR6, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_updateIntroState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_arena_tiles(SubMenu *arena, u32 *iconVram);

SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
/* generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 calls its typed function fill_halfword_pairs directly (C values, no guest registers) */
static inline void call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateIntroState(u32 value_a, u32 value_b,
                                                                                            u32 first) {
    u32 last_offset;
    fill_halfword_pairs(value_a, value_b, first, &last_offset);
}

u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void redraw_chip_select_scroll_column(SubMenu *scroll);

enum {
    INTRO_CHIP_ICON_VRAM = 0x06007400,            /* tile memory that receives the chip icons */
    INTRO_TIMER_STEP_battle_updateIntroState = 2, /* intro timer advance per frame */
    INTRO_TIMER_LATE_STAGE = 0x72,                /* from here the first sprite pair follows the pending operation */
    INTRO_TIMER_LAST_FRAME = 0x7C,                /* the timer stops here and the menu advances */
    INTRO_DONE_JUMP_OFFSET = 0x18,                /* menu state entered when the intro ends */
    INTRO_CURSOR_MOVED = 0xFF,                    /* set every intro frame, so the transition redraws */
    ALT_FLAG_SHOWS_PAGE_SCROLL = 0xF,
    PENDING_SHOWS_SAVED_INDEX = 0x27,
    HISTORY_SHOWS_PREV_CURSOR = 5,
    FIRST_PAIR_POOL_INDEX = 7, /* first pool struct of the first sprite pair */
    SECOND_PAIR_POOL_INDEX = 4 /* first pool struct of the second sprite pair */
};

/* Advance the intro frame counter. When it reaches the last frame, clamp it and
 * move the menu to its next state. */
static void intro_advance_timer(SubMenu *menu) {
    u32 timer = menu->FrameTimer + INTRO_TIMER_STEP_battle_updateIntroState;
    menu->FrameTimer = timer;
    if ((s32)timer >= INTRO_TIMER_LAST_FRAME) {
        menu->FrameTimer = INTRO_TIMER_LAST_FRAME;
        menu->JumpOffset02 = INTRO_DONE_JUMP_OFFSET;
    }
}

/* Per-frame intro update: set up the window effect, advance the timer, draw the
 * transition, arena and scroll column, then refresh the two intro sprite pairs.
 * Returns what the battle transition reports. */
static BattleTransitionResult update_intro_state(SubMenu *menu, u32 tile_end_col, u32 last_object) {
    init_chip_sprite_slot_buffer(0, menu, 0);
    intro_advance_timer(menu);
    menu->CursorMoved = INTRO_CURSOR_MOVED;

    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    draw_arena_tiles(menu, (u32 *)(uintptr_t)INTRO_CHIP_ICON_VRAM);
    redraw_chip_select_scroll_column(menu);

    /* First sprite pair: shows the page scroll for one alternate flag value. In
     * the late stage it follows the pending operation and saved index instead. */
    u32 selector = menu->AltFlag;
    u32 shown = 0;
    if (selector == ALT_FLAG_SHOWS_PAGE_SCROLL) {
        shown = menu->PageScroll;
    }
    if ((s32)menu->FrameTimer >= INTRO_TIMER_LATE_STAGE) {
        shown = 0;
        selector = menu->PendingOperation;
        if (selector == PENDING_SHOWS_SAVED_INDEX) {
            shown = menu->SavedIndex;
        }
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateIntroState(selector, shown, FIRST_PAIR_POOL_INDEX);

    /* Second sprite pair: shows the previous cursor for one history cursor value. */
    u32 history = menu->HistoryCursor;
    u32 prev_cursor = 0;
    if (history == HISTORY_SHOWS_PREV_CURSOR) {
        prev_cursor = menu->CursorBPrev;
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateIntroState(history, prev_cursor,
                                                                             SECOND_PAIR_POOL_INDEX);

    return transition;
}

/* battle_updateIntroState: 08124F30-08124F8C THUMB */
Next battle_updateIntroState(void) {
    u32 object = R5, saved_r6 = R6, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    BattleTransitionResult transition = update_intro_state(G(SubMenu, object), R4, R7);
    R4 = transition.tile_end_col;
    R7 = transition.last_object;
    R5 = object;
    R6 = saved_r6, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_menuHandlerSetByte0dTo3_8124F8C ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
EntryScreenCursor handle_entry_screen_input(u32 obj_off, u32 sound_arg, SubMenu *menu, EntryScreenCursor cursor);

call_e_setField13_result_e_setField13FromChipAtIndex set_field13_from_chip_at_index(SubMenu *object);
/* generated wrapper: e_setField13FromChipAtIndex calls its typed function set_field13_from_chip_at_index directly (C values, no guest registers) */
static inline void call_e_setField13FromChipAtIndex(SubMenu *object) {
    set_field13_from_chip_at_index(object);
}

u32 battle_runTransition(SubMenu *entity);
/* generated wrapper: battle_runTransition_8125444 calls its typed function battle_runTransition directly (C values, no guest registers) */
static inline void call_battle_runTransition_8125444_sub_8124F8C(SubMenu *entity) {
    battle_runTransition(entity);
}

void redraw_chip_select_scroll_column(SubMenu *scroll);
u32 queue_transition_anim_oam(SubMenu *caller_r5);
SetHalfwordsResult set_halfwords_on_three(u32 value_a, u32 value_b, u32 first);
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *object, u32 r3_in);

enum {
    ENTRY_YES_NO_CURSOR = 3,          /* value the yes/no cursor byte is set to on every run */
    ENTRY_INPUT_OBJECT_OFFSET = 0x1E, /* object offset handed to the entry screen input handler */
    HISTORY_CURSOR_WITH_POSITION = 5, /* history cursor value that uses the saved cursor position */
    ALT_FLAG_WITH_POSITION = 0xF,     /* alternate flag value that uses the page scroll */
    HISTORY_SPRITE_FIRST = 4,         /* first pool index of the history cursor sprites */
    ALT_SPRITE_FIRST = 7              /* first pool index of the alternate sprites */
};

typedef struct {
    EntryScreenCursor cursor;
    BattleOamResult oam;
} ChipSelectSpritesResult;

/* Queue the chip-select sprites for one menu: reset its slot buffer, copy two
 * saved halfword positions, run the entry, transition and scroll updates, then queue the
 * OAM entries for the two sprite slots. Called once per frame by the chip-select code.
 * live_oam_value points to a value the earlier calls may change, so it is read only
 * when the last OAM entry is queued. */
static ChipSelectSpritesResult queue_chip_select_sprites(SubMenu *menu, u32 unread_value, const u32 *live_oam_value,
                                                         EntryScreenCursor cursor, u32 preserved_low, u32 preserved_mid,
                                                         u32 preserved_high) {
    ChipSelectSpritesResult result;

    /* Reset the chip sprite slot buffer; the value it returns goes on to the input handler. */
    u32 sound_arg = init_chip_sprite_slot_buffer(0, menu, unread_value);

    /* Set the yes/no cursor and copy the saved positions to their live fields. */
    menu->YesNoCursor = ENTRY_YES_NO_CURSOR;
    menu->CursorRow = menu->PageScrollPrev;
    menu->TileIndexLow = menu->Unk_36;

    result.cursor = handle_entry_screen_input(ENTRY_INPUT_OBJECT_OFFSET, sound_arg, menu, cursor);
    call_e_setField13FromChipAtIndex(menu);
    call_battle_runTransition_8125444_sub_8124F8C(menu);
    redraw_chip_select_scroll_column(menu);
    queue_transition_anim_oam(menu);

    /* First sprite slot: the position is only used for one history cursor value. */
    u32 history_cursor = menu->HistoryCursor;
    u32 history_pos = 0;
    if (history_cursor == HISTORY_CURSOR_WITH_POSITION) {
        history_pos = menu->CursorBPrev;
    }
    set_halfwords_on_three(history_cursor, history_pos, HISTORY_SPRITE_FIRST);

    /* Second sprite slot: the position is only used for one alternate flag value. */
    u32 alt_flag = menu->AltFlag;
    u32 alt_pos = 0;
    if (alt_flag == ALT_FLAG_WITH_POSITION) {
        alt_pos = menu->PageScroll;
    }
    set_halfwords_on_three(alt_flag, alt_pos, ALT_SPRITE_FIRST);

    queue_status_oam_entries(preserved_low, (uintptr_t)menu, preserved_mid, preserved_high);

    result.oam = queue_battle_oam_entry(menu, *live_oam_value);
    return result;
}

/* battle_menuHandlerSetByte0dTo3_8124F8C: queue the chip-select sprites for the menu in r5. */
Next battle_menuHandlerSetByte0dTo3_8124F8C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChipSelectSpritesResult res =
        queue_chip_select_sprites(G(SubMenu, R5), R2, &R3, (EntryScreenCursor){R9, R12}, R4, R6, R7);
    R2 = res.oam.r2, R3 = res.oam.r3;
    R8 = ENTRY_INPUT_OBJECT_OFFSET;
    R9 = res.cursor.selected_index, R12 = res.cursor.wrap_flag;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectScrollOutTick_8124FE0 ── */
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
/* generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 calls its typed function fill_halfword_pairs directly (C values, no guest registers) */
static inline void call_sprite_setStructHalfwordPairOnThree_8117084_battle_chipSelectScrollOutTick_8124FE0(u32 value_a,
                                                                                                           u32 value_b,
                                                                                                           u32 first) {
    u32 last_offset;
    fill_halfword_pairs(value_a, value_b, first, &last_offset);
}

u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void redraw_chip_select_scroll_column(SubMenu *scroll);
u32 draw_chip_slot_strips(SubMenu *slot, u32 unchanged_result);

enum {
    SCROLL_STEP = 2,                  /* scroll position drop per frame */
    SCROLL_OUT_END_POS = 0x58,        /* scroll position where the slide-out stops */
    SCROLL_OUT_DONE_PHASE = 0x30,     /* phase set once the slide-out has stopped */
    TRANSITION_REDRAW_REQUEST = 0xFF, /* makes the transition reload the scene tilemaps */
    SPRITE_SWITCH_POS = 0x60,         /* at or below this position the first sprites follow the spawn state */
    HISTORY_CURSOR_WITH_VALUE_battle_chipSelectScrollOutTick_8124FE0 =
        5,                         /* history cursor whose sprites take the previous cursor value */
    SPAWN_STATE_WITH_VALUE = 0x1D, /* spawn state whose sprites take the high tile index */
    ALT_FLAG_WITH_VALUE = 0xF,     /* alternate flag value whose sprites take the page scroll */
    FIRST_PAIR_SPRITE = 4,         /* first pool index of the first group of three sprites */
    SECOND_PAIR_SPRITE = 7         /* first pool index of the second group of three sprites */
};

/* What the battle transition reports back from its redraw. */
typedef struct {
    u32 tile_end_col;
    u32 last_object;
} ChipScrollOutResult;

/* One frame of the chip-select scroll-out animation. */
static ChipScrollOutResult chip_select_scroll_out_tick(SubMenu *menu, u32 tile_end_col, u32 last_object) {
    /* Reset the chip slot sprite buffer for this frame. */
    init_chip_sprite_slot_buffer(0, menu, 0);

    /* Slide the scroll position toward its end; stop and mark the menu at the end. */
    s32 scroll_pos = menu->FrameTimer - SCROLL_STEP;
    menu->FrameTimer = scroll_pos;
    if (scroll_pos <= SCROLL_OUT_END_POS) {
        menu->FrameTimer = SCROLL_OUT_END_POS;
        menu->JumpOffset02 = SCROLL_OUT_DONE_PHASE;
    }

    menu->CursorMoved = TRANSITION_REDRAW_REQUEST;

    /* Advance the transition and redraw the chip select visuals. */
    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    redraw_chip_select_scroll_column(menu);
    draw_chip_slot_strips(menu, 0);

    /* First sprite update: its arguments depend on the history cursor and scroll
     * position read after the calls above. */
    u32 sprite_key = menu->HistoryCursor;
    u32 sprite_value =
        (sprite_key == HISTORY_CURSOR_WITH_VALUE_battle_chipSelectScrollOutTick_8124FE0) ? menu->CursorBPrev : 0;
    if ((s32)menu->FrameTimer <= SPRITE_SWITCH_POS) {
        sprite_key = menu->SpawnState;
        sprite_value = (sprite_key == SPAWN_STATE_WITH_VALUE) ? menu->TileIndexHigh : 0;
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_chipSelectScrollOutTick_8124FE0(sprite_key, sprite_value,
                                                                                            FIRST_PAIR_SPRITE);

    /* Second sprite update, keyed by the alternate flag. */
    u32 alt_flag = menu->AltFlag;
    u32 alt_value = (alt_flag == ALT_FLAG_WITH_VALUE) ? menu->PageScroll : 0;
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_chipSelectScrollOutTick_8124FE0(alt_flag, alt_value,
                                                                                            SECOND_PAIR_SPRITE);

    ChipScrollOutResult result = {transition.tile_end_col, transition.last_object};
    return result;
}

/* battle_chipSelectScrollOutTick_8124FE0(r5 = battle submenu) */
Next battle_chipSelectScrollOutTick_8124FE0(void) {
    u32 entry_r5 = R5, entry_r6 = R6, entry_r8 = R8, entry_r9 = R9, entry_r12 = R12;
    ChipScrollOutResult result = chip_select_scroll_out_tick(G(SubMenu, R5), R4, R7);
    R4 = result.tile_end_col;
    R7 = result.last_object;
    R5 = entry_r5, R6 = entry_r6;
    R8 = entry_r8, R9 = entry_r9, R12 = entry_r12;
    RETURN_TO_CALLER();
}

/* ── battle_tickChipSendTransition ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void redraw_chip_select_scroll_column(SubMenu *scroll);
u32 draw_chip_slot_strips(SubMenu *slot, u32 unchanged_result);
void queue_fixed_overlay_oam(BattleObject *obj, u32 object_addr, u16 *anim_state);

SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
/* generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 calls its typed function fill_halfword_pairs directly (C values, no guest registers) */
static inline void call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipSendTransition(u32 value_a,
                                                                                                  u32 value_b,
                                                                                                  u32 first) {
    u32 last_offset;
    fill_halfword_pairs(value_a, value_b, first, &last_offset);
}

enum {
    SLOT_BUFFER_TARGET = 1, /* argument of the window-effect setup */
    SEND_PHASE_STEP = 2,    /* phase advance per tick */
    SEND_PHASE_LATE = 0x60, /* from this phase on, the first sprite pair uses the late source */
    SEND_PHASE_END = 0x6A,  /* phase at which the send is finished */
    SEND_DONE_STATE = 0x24, /* state written when the send finishes */
    TILEMAP_RELOAD_REQUEST_battle_tickChipSendTransition = 0xFF, /* makes the battle transition reload the tilemaps */
    EARLY_PAIR_SPAWN_STATE = 0x1D, /* spawn state in which the early first pair has a value */
    LATE_PAIR_HISTORY_CURSOR = 5,  /* history cursor at which the late first pair has a value */
    SECOND_PAIR_ALT_FLAG = 0xF,    /* alt flag at which the second pair has a value */
    FIRST_PAIR_SPRITE_INDEX = 4,   /* first sprite struct of the first pair */
    SECOND_PAIR_SPRITE_INDEX = 7   /* first sprite struct of the second pair */
};

/* Advance the chip send transition of one battle submenu by one tick. */
static BattleTransitionResult tick_chip_send_transition(SubMenu *menu, u32 tile_end_col, u32 last_object,
                                                        u16 *overlay_anim_state) {
    BattleTransitionResult transition;
    u32 phase;
    u32 gate;
    u32 value;

    /* Set up the chip sprite slot buffer. */
    init_chip_sprite_slot_buffer(SLOT_BUFFER_TARGET, menu, 0);

    /* Advance the phase. When it reaches the end, clamp it and mark the send as done. */
    phase = menu->FrameTimer + SEND_PHASE_STEP;
    menu->FrameTimer = phase;
    if ((s32)phase >= SEND_PHASE_END) {
        menu->FrameTimer = SEND_PHASE_END;
        menu->JumpOffset02 = SEND_DONE_STATE;
    }
    menu->CursorMoved = TILEMAP_RELOAD_REQUEST_battle_tickChipSendTransition;

    /* Run the transition, the chip select scroll column and the chip slot strips. */
    transition = run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    redraw_chip_select_scroll_column(menu);
    draw_chip_slot_strips(menu, 0);

    /* First sprite value pair: early phases key on the spawn state, late phases on the history cursor. */
    phase = menu->FrameTimer;
    if ((s32)phase < SEND_PHASE_LATE) {
        gate = menu->SpawnState;
        value = (gate == EARLY_PAIR_SPAWN_STATE) ? menu->TileIndexHigh : 0;
    } else {
        gate = menu->HistoryCursor;
        value = (gate == LATE_PAIR_HISTORY_CURSOR) ? menu->CursorBPrev : 0;
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipSendTransition(gate, value,
                                                                                   FIRST_PAIR_SPRITE_INDEX);

    /* Second sprite value pair: keyed on the alt flag. */
    gate = menu->AltFlag;
    value = (gate == SECOND_PAIR_ALT_FLAG) ? menu->PageScroll : 0;
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipSendTransition(gate, value,
                                                                                   SECOND_PAIR_SPRITE_INDEX);

    /* Queue the fixed overlay OAM entries. */
    queue_fixed_overlay_oam((BattleObject *)menu, (uintptr_t)menu, overlay_anim_state);

    return transition;
}

/* battle_tickChipSendTransition: r5 = battle submenu. r4 and r7 end as the battle transition leaves them. */
Next battle_tickChipSendTransition(void) {
    u32 object = R5, saved_r6 = R6, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    BattleTransitionResult result = tick_chip_send_transition(G(SubMenu, R5), R4, R7, G(u16, A_byte_8124A98));
    R4 = result.tile_end_col;
    R7 = result.last_object;
    R5 = object, R6 = saved_r6, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_runIntro_812508C_812509C ── */
enum {
    CHIP_SPRITE_SLOT_TARGET = 1, /* window-effect setup argument used by the intro */
    INTRO_OAM_SLOT = 4,          /* sprite slot queued by the intro's OAM entry */
    INTRO_LIST_OFFSET = 0x28,    /* where the page's list cursor is in the menu */
};

u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
MenuTickListState battle_input_tick(u32 list_offset, SubMenu *menu, u32 list_index, u32 wrap_flag);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void draw_chip_slot_strips_alt_tick(SubMenu *slot);
u32 draw_chip_slot_strips(SubMenu *slot, u32 unchanged_result);
void queue_battle_animated_oam(SubMenu *anim_element);
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);
void queue_fixed_overlay_oam(BattleObject *obj, u32 object_addr, u16 *anim_state);

typedef struct {
    MenuTickListState input; /* what the menu input tick handed back */
    OamQueueRegs status_oam; /* what the intro reveal queueing handed back */
} LibraryIntroResult;

/* Set up the battle intro on the battle submenu: copy the pre-battle state, run one
 * input tick and the screen transition, draw the chip slot strips in the variant the
 * flag selects, then queue the intro's OAM entries. */
static LibraryIntroResult do_battle_intro(SubMenu *obj, u32 window_value, u32 tile_end_col, u32 reveal_value,
                                          u32 last_object, u32 tick_context, u32 tick_extra, u16 *overlay_anim_state) {
    LibraryIntroResult result;
    BattleTransitionResult transition;

    init_chip_sprite_slot_buffer(CHIP_SPRITE_SLOT_TARGET, obj, window_value);

    obj->YesNoCursor = INTRO_OAM_SLOT;
    obj->StagedY = obj->StagedX;
    obj->Unk_42 = obj->Unk_40;

    result.input = battle_input_tick(INTRO_LIST_OFFSET, obj, tick_context, tick_extra);
    transition = run_battle_transition_battle_runTransition_8125444(obj, tile_end_col, last_object);

    if (obj->AltFlag != 0) {
        draw_chip_slot_strips(obj, 0);
    } else {
        draw_chip_slot_strips_alt_tick(obj);
    }

    queue_battle_animated_oam(obj);
    result.status_oam =
        queue_status_oam_entries(transition.tile_end_col, transition.entity, reveal_value, transition.last_object);
    queue_battle_oam_entry(obj, 0);
    queue_fixed_overlay_oam((BattleObject *)obj, transition.entity, overlay_anim_state);
    return result;
}

Next battle_runIntro_812508C_812509C(void) {
    u32 object = R5, saved_value = R6;
    LibraryIntroResult res = do_battle_intro(G(SubMenu, R5), R2, R4, R6, R7, R9, R12, G(u16, A_byte_8124A98));
    R5 = object, R6 = saved_value;
    R7 = res.status_oam.last_object;
    R8 = INTRO_LIST_OFFSET, R9 = res.input.index, R12 = res.input.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── battle_runUpdatesAndCheckFade_81250E0 ── */
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
queue_fixed_oam_result queue_fixed_animated_oam(u32 element_buffer, u32 extra_arg);
u32 screen_fade_active_flag(void);

enum {
    SCREEN_FADE_RUNNING = 1,    /* fade flag value while the first fade slot is still running */
    STEP_OFFSET_AFTER_FADE = 8, /* submenu step to go to once the fade is over */
};

void draw_cust_folder_slots(SubMenu *folder, u32 *icon_vram);

/* Run the five battle draw/update passes, then advance the submenu step if no screen fade is running.
 * Returns the last object that the transition and fixed OAM passes hand on. */
static u32 run_updates_and_check_fade(SubMenu *menu, u32 menu_address, u32 tile_column, u32 oam_attributes,
                                      u32 last_object) {
    OamQueueRegs status = queue_status_oam_entries(tile_column, menu_address, oam_attributes, last_object);
    queue_battle_oam_entry(menu, 0);

    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, status.tile_end_col, status.last_object);

    draw_cust_folder_slots(menu, folder_chip_icon_vram);

    queue_fixed_oam_result fixed_oam = queue_fixed_animated_oam(transition.entity, transition.last_object);

    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING) {
        menu->JumpOffset01 = STEP_OFFSET_AFTER_FADE;
    }

    return fixed_oam.extra_arg;
}

/* battle_runUpdatesAndCheckFade_81250E0() */
Next battle_runUpdatesAndCheckFade_81250E0(void) {
    u32 object = R5, saved_r6 = R6, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R7 = run_updates_and_check_fade(G(SubMenu, object), object, R4, saved_r6, R7);
    R5 = object, R6 = saved_r6, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_transitionStepWaitForFade ── */
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);
u32 battle_runTransition(SubMenu *entity);
u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged);
AnimOamResult queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C(u32 submenu);
u32 screen_fade_active_flag(void);

enum { LIBRARY_AFTER_FADE_IN = 8, FADE_IN_LIST_ICON_VRAM = 0x06007000 };

/* One frame of the library's first page while the screen fades in. */
static void wait_for_library_fade_in(SubMenu *menu) {
    queue_status_oam_entries(0, (uintptr_t)menu, 0, 0);
    queue_battle_oam_entry(menu, 0);
    battle_runTransition(menu);
    redraw_folder_screen(menu, (u32 *)(uintptr_t)FADE_IN_LIST_ICON_VRAM, 0);
    queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C((uintptr_t)menu);

    if (screen_fade_active_flag() != 1) {
        menu->JumpOffset01 = LIBRARY_AFTER_FADE_IN;
    }
}

/* battle_transitionStepWaitForFade(r5 = library menu) */
Next battle_transitionStepWaitForFade(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    wait_for_library_fade_in(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawIntroScene ── */
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);
u32 battle_runTransition(SubMenu *entity);
void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
AnimOamResult queue_fixed_anim_entry(u32 anim_buffer);
u32 screen_fade_active_flag(void);

enum { PAGE_AFTER_FADE = 8, SMALL_LIST_ICON_VRAM = 0x06007400 };

/* One frame of a library page with the small list while the screen fades in. */
static void wait_for_library_page_fade_in(SubMenu *menu) {
    queue_status_oam_entries(0, (uintptr_t)menu, 0, 0);
    queue_battle_oam_entry(menu, 0);
    battle_runTransition(menu);
    draw_arena_tiles(menu, (u32 *)(uintptr_t)SMALL_LIST_ICON_VRAM);
    queue_fixed_anim_entry((uintptr_t)menu);

    if (screen_fade_active_flag() != 1) {
        menu->JumpOffset01 = PAGE_AFTER_FADE;
    }
}

/* battle_drawIntroScene(r5 = library menu) */
Next battle_drawIntroScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    wait_for_library_page_fade_in(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_transitionAnimUpdate ── */
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *object, u32 r3_in);
u32 battle_runTransition(SubMenu *entity);
void redraw_chip_select_scroll_column(SubMenu *scroll);
u32 queue_transition_anim_oam(SubMenu *caller_r5);
u32 screen_fade_active_flag(void);

/* battle_transitionAnimUpdate (0812514C): run one frame of the battle transition animation on the
 * transition object. Once the screen fade is no longer active, mark the object as done with state 8.
 * The kept values and the entry detail are only handed through to the sprite queueing callees.
 * Returns what the transition animation's OAM queueing leaves for the caller. */

#define TRANSITION_ANIM_DONE_STATE 8 /* value written to transition object + 1 */

static u32 battle_transitionAnimUpdate_impl(SubMenu *transitionObj, u32 keptFirst, u32 keptSecond, u32 keptThird,
                                            u32 oamDetail) {
    SubMenu *objectAddress = transitionObj;

    /* Queue the sprites and draw each layer of the transition. */
    queue_status_oam_entries(keptFirst, (uintptr_t)objectAddress, keptSecond, keptThird);
    queue_battle_oam_entry(objectAddress, oamDetail);
    battle_runTransition(objectAddress);
    redraw_chip_select_scroll_column(transitionObj);
    u32 animOamResult = queue_transition_anim_oam(transitionObj);

    /* Once the screen fade has finished, mark the transition as done. */
    if (screen_fade_active_flag() != 1) {
        transitionObj->JumpOffset01 = TRANSITION_ANIM_DONE_STATE;
    }

    return animOamResult;
}

Next battle_transitionAnimUpdate(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    R2 = battle_transitionAnimUpdate_impl(G(SubMenu, object), saved4, saved6, saved7, R3);
    R4 = saved4;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_transitionTick_8125170 ── */
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object);
BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
u32 draw_chip_slot_strips(SubMenu *slot, u32 unchanged_result);
void queue_battle_animated_oam(SubMenu *anim_element);
void queue_fixed_overlay_oam(BattleObject *obj, u32 object_addr, u16 *anim_state);
u32 screen_fade_active_flag(void);

enum {
    PHASE_AFTER_TRANSITION = 8, /* phase byte written once the fade check passes */
};

/* Run one tick of the battle visual-transition sequence: six draw/update
 * stages, then move the submenu to its next phase unless the first screen
 * fade slot's flag reads 1. Returns the address of the object last redrawn by
 * the transition stage (the incoming value if no redraw ran). */
static u32 battle_transition_tick(SubMenu *menu, BattleObject *overlay_obj, u32 menu_addr, u32 tile_end_col,
                                  u32 oam_attr_bits, u32 last_object, u16 *overlay_anim_state) {
    queue_status_oam_entries(tile_end_col, menu_addr, oam_attr_bits, last_object);
    queue_battle_oam_entry(menu, 0);
    BattleTransitionResult transition =
        run_battle_transition_battle_runTransition_8125444(menu, tile_end_col, last_object);
    draw_chip_slot_strips(menu, 0);
    queue_battle_animated_oam(menu);
    queue_fixed_overlay_oam(overlay_obj, menu_addr, overlay_anim_state);

    if (screen_fade_active_flag() != 1) {
        menu->JumpOffset01 = PHASE_AFTER_TRANSITION;
    }

    return transition.last_object;
}

/* battle_transitionTick_8125170(r5 = battle submenu) */
Next battle_transitionTick_8125170(void) {
    u32 menu_addr = R5, oam_attr_bits = R6, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R7 = battle_transition_tick(G(SubMenu, menu_addr), G(BattleObject, menu_addr), menu_addr, R4, oam_attr_bits, R7,
                                G(u16, A_byte_8124A98));
    R5 = menu_addr;
    R6 = oam_attr_bits;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_tickObjectFrameRefreshSprites_8125198 ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object);
void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
void draw_chip_slot_strips_alt_tick(SubMenu *slot);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);

enum {
    CURSOR_MOVED_battle_tickObjectFrameRefreshSprites_8125198 = 0xFF,
    FRAME_TIMER_STEP = 2,
    FRAME_TIMER_MIN = 0x6A,
    JUMP_OFFSET_AT_TIMER_MIN = 0x30,
    LATE_FRAME_TIMER_LIMIT = 0x60, /* at or below this, the second pair follows the pending operation */
    LAYOUT_WITH_PREV_CURSOR = 5,
    SPAWN_STATE_WITH_SAVED_INDEX = 0x27,
    OPERATION_WITH_TILE_INDEX = 0x1D,
    LAYOUT_PAIR_FIRST_SPRITE = 4,
    STATE_PAIR_FIRST_SPRITE = 7,
    ARENA_CHIP_ICON_VRAM = 0x06007400, /* tile memory that receives the chip icons */
};

/* Count the submenu's frame timer down (not below its minimum), run the screen redraw steps
 * and refresh the value pairs of two sprite groups.
 * Returns the object last redrawn by the battle transition, or last_object if there was none. */
static u32 tick_object_frame(SubMenu *submenu, u32 last_object, u32 *icon_vram) {
    init_chip_sprite_slot_buffer(0, submenu, 0);

    u32 frame = submenu->FrameTimer - FRAME_TIMER_STEP;
    submenu->FrameTimer = frame;

    if ((s32)frame <= FRAME_TIMER_MIN) {
        submenu->FrameTimer = FRAME_TIMER_MIN;
        submenu->JumpOffset02 = JUMP_OFFSET_AT_TIMER_MIN;
    }

    submenu->CursorMoved = CURSOR_MOVED_battle_tickObjectFrameRefreshSprites_8125198;

    BattleTransitionResult transition = run_battle_transition_battle_runTransition_8125444(submenu, 0, last_object);
    draw_arena_tiles(submenu, icon_vram);
    draw_chip_slot_strips_alt_tick(submenu);

    /* First sprite group: the layout word, plus the previous cursor in one layout. */
    u32 layout = submenu->HistoryCursor;
    u32 layout_detail = 0;
    if (layout == LAYOUT_WITH_PREV_CURSOR) {
        layout_detail = submenu->CursorBPrev;
    }
    u32 last_offset;
    fill_halfword_pairs(layout, layout_detail, LAYOUT_PAIR_FIRST_SPRITE, &last_offset);

    /* Second sprite group: the spawn state, replaced by the pending operation late in the timer. */
    u32 state = submenu->SpawnState;
    u32 state_detail = 0;
    if (state == SPAWN_STATE_WITH_SAVED_INDEX) {
        state_detail = submenu->SavedIndex;
    }
    if ((s32)submenu->FrameTimer <= LATE_FRAME_TIMER_LIMIT) {
        state_detail = 0;
        state = submenu->PendingOperation;
        if (state == OPERATION_WITH_TILE_INDEX) {
            state_detail = submenu->TileIndexHigh;
        }
    }
    fill_halfword_pairs(state, state_detail, STATE_PAIR_FIRST_SPRITE, &last_offset);

    return transition.last_object;
}

Next battle_tickObjectFrameRefreshSprites_8125198(void) {
    u32 submenu = R5, saved6 = R6, saved8 = R8, saved9 = R9, saved12 = R12;
    R7 = tick_object_frame(G(SubMenu, R5), R7, G(u32, ARENA_CHIP_ICON_VRAM));
    R5 = submenu;
    R6 = saved6;
    R8 = saved8;
    R9 = saved9;
    R12 = saved12;
    RETURN_TO_CALLER();
}

/* ── battle_runIntroFrame ── */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
u32 battle_runTransition(SubMenu *entity);
void draw_arena_tiles(SubMenu *arena, u32 *iconVram);
void draw_chip_slot_strips_alt_tick(SubMenu *slot);
SetHalfwordsResult fill_halfword_pairs(u32 value_a, u32 value_b, u32 first, u32 *last_offset);
void queue_fixed_overlay_oam(BattleObject *obj, u32 object_addr, u16 *anim_state);

enum {
    PAGE_SLIDE_STEP = 2, /* pixels a frame */
    PAGE_SLIDE_END = 0x7C,
    SLIDE_SHOWS_NEXT_KIND = 0x72,
    PAGE_SLIDE_DONE_STATE = 0x18,
    SLIDE_REDRAW = 0xFF,
    SLIDE_ICON_VRAM = 0x06007400,
    SLIDE_LEFT_COUNTERS = 4,
    SLIDE_RIGHT_COUNTERS = 7,
    KIND_2_ALL = 0x27, /* chips of each kind */
    KIND_3_ALL = 5,
    KIND_5_ALL = 0x1D
};

/* One frame of the slide from one library page to the next. */
static void slide_library_page(SubMenu *menu) {
    u32 last_offset; /* what the counters leave: nobody needs it here */

    init_chip_sprite_slot_buffer(1, menu, 0);
    menu->FrameTimer += PAGE_SLIDE_STEP;
    if ((s32)menu->FrameTimer >= PAGE_SLIDE_END) {
        menu->FrameTimer = PAGE_SLIDE_END;
        menu->JumpOffset02 = PAGE_SLIDE_DONE_STATE;
    }
    menu->CursorMoved = SLIDE_REDRAW;

    battle_runTransition(menu);
    draw_arena_tiles(menu, (u32 *)(uintptr_t)SLIDE_ICON_VRAM);
    draw_chip_slot_strips_alt_tick(menu);

    fill_halfword_pairs(menu->HistoryCursor, menu->HistoryCursor == KIND_3_ALL ? menu->CursorBPrev : 0,
                        SLIDE_LEFT_COUNTERS, &last_offset);

    u32 collected = menu->PendingOperation;
    u32 complete = collected == KIND_2_ALL ? menu->SavedIndex : 0;
    if ((s32)menu->FrameTimer <= SLIDE_SHOWS_NEXT_KIND) {
        collected = menu->SpawnState;
        complete = collected == KIND_5_ALL ? menu->TileIndexHigh : 0;
    }
    fill_halfword_pairs(collected, complete, SLIDE_RIGHT_COUNTERS, &last_offset);

    queue_fixed_overlay_oam((BattleObject *)menu, (uintptr_t)menu, (u16 *)(uintptr_t)A_byte_8124A98);
}

/* battle_runIntroFrame(r5 = library menu) */
Next battle_runIntroFrame(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    slide_library_page(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_flagResolve_8125254 ── */
#define EVENT_CHATBOX_FLAG 0x1711
/* eFlags word bit: per-dialogue state, cleared when the chatbox closes */
#define CHATBOX_DIALOGUE_STATE_BIT 0x40

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 hide_chatbox_visible(void);
u32 clear_eflags_bits(u32 mask);
u32 pet_menuExitToMap(void);

/* Start the fade that leaves the PET and returns to the map. */
void pet_menu_exit_to_map(void) {
    pet_menuExitToMap();
}

/* Handle the chatbox/pet-menu decision gated on EVENT_CHATBOX_FLAG.
 * If the flag is set: close the chatbox, clear the dialogue state bit, clear the flag, return 1.
 * The address of the cleared flag's byte goes to flag_address on this path only.
 * Otherwise: exit the pet menu back to the map, return 0. */
u32 handle_chatbox_flag_action(u32 *flag_address) {
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_CHATBOX_FLAG >> 8, EVENT_CHATBOX_FLAG & 0xFF);

    if (flag.value & flag.mask) {
        hide_chatbox_visible();
        clear_eflags_bits(CHATBOX_DIALOGUE_STATE_BIT);
        *flag_address = story_flag_clear_from_immediate(EVENT_CHATBOX_FLAG >> 8, EVENT_CHATBOX_FLAG & 0xFF).address;
        return 1;
    }
    pet_menu_exit_to_map();
    return 0;
}

/* chatbox_flagResolve_8125254() -> r0, r3 */
Next chatbox_flagResolve_8125254(void) {
    R0 = handle_chatbox_flag_action(&R3);
    RETURN_TO_CALLER();
}

/* ── initRefs_buildAndDecompressTable_8125280 ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

enum {
    KEY_TABLE_WORDS = 20, /* five rows of four words */
    ROW_LITERAL_WORDS = 2 /* words copied as they are after each row's key pair */
};

/* Each table row is a key pair resolved through the keyed table lookup, followed by two literal words.
 * Five rows are copied into the tilemap copy buffer, then a zero terminator is written and
 * two blocks are decompressed. */
void build_background_table_and_decompress(void) {
    u32 tableIndex = 0;
    u32 bufferIndex = 0;

    while (tableIndex < KEY_TABLE_WORDS) {
        u32 key = off_8125310[tableIndex++];
        u32 keyTableIndex = off_8125310[tableIndex++];

        /* The lookup's last four arguments are only handed back, and are not used here. */
        iBackgroundTilemapCopyBuffer[bufferIndex++] = find_key_entry(key, keyTableIndex, 0, 0, 0, 0).value;

        /* Copy the two literal words that follow the key pair. */
        for (u32 i = 0; i < ROW_LITERAL_WORDS; i++) {
            iBackgroundTilemapCopyBuffer[bufferIndex++] = off_8125310[tableIndex++];
        }
    }

    /* Terminate the buffer, then decompress both blocks into place.
     * The loader's other two arguments only feed results that are discarded here. */
    iBackgroundTilemapCopyBuffer[bufferIndex] = 0;
    process_copy_list((const CopyListEntry *)iBackgroundTilemapCopyBuffer);
    process_copy_list((const CopyListEntry *)byte_8125368);
}

/* initRefs_buildAndDecompressTable_8125280: no register inputs; r5 comes back as it went in. */
Next initRefs_buildAndDecompressTable_8125280(void) {
    u32 saved = R5;
    build_background_table_and_decompress();
    R5 = saved;
    RETURN_TO_CALLER();
}

/* ── scene_loadBackgrounds_81252C0 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    SCENE_TOP_ROW = 2, /* the two rows above it belong to the fixed map */
    SCENE_COLUMNS = 30,
    SCENE_ROWS = 17,
    SCREEN_ROWS = 20,
    OVERLAY_ROWS = 2,
    FIXED_MAP_BLOCK = 1,
    SCENE_MAP_BLOCK = 2,
    OVERLAY_BLOCK = 3,
    SCENE_MAP_WIDTH = 91,
    SCENE_MAP_ORIGIN = 0x95 /* the scene's scroll position at which its map starts in column 0 */
};

/* Blank the scene's two tile blocks, then copy the fixed tilemap and the scene's own,
 * the latter at the column that the scene's scroll position gives. */
void load_scene_backgrounds(Rec_load_scene_backgrounds_scene_ptr *scene) {
    fill_background_rect(0, SCENE_TOP_ROW, SCENE_MAP_BLOCK, 0, SCENE_COLUMNS, SCENE_ROWS);
    fill_background_rect(0, SCENE_TOP_ROW, OVERLAY_BLOCK, 0, SCENE_COLUMNS, OVERLAY_ROWS);
    copy_background_tile_block(0, 0, FIXED_MAP_BLOCK, eTextScript201BA20, SCENE_COLUMNS, SCREEN_ROWS);
    copy_background_tile_block(scene->unk_74 - SCENE_MAP_ORIGIN, SCENE_TOP_ROW, SCENE_MAP_BLOCK,
                               (u16 *)eTextScript201BF20, SCENE_MAP_WIDTH, SCENE_ROWS);
}

/* scene_loadBackgrounds_81252C0(r5 = scene); r4-r7 are preserved */
Next scene_loadBackgrounds_81252C0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_scene_backgrounds(G(Rec_load_scene_backgrounds_scene_ptr, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runTransition_8125444 ── */
void draw_battle_rows(SubMenu *battle);
void update_battle_sprite(SubMenu *obj);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void load_scene_backgrounds(Rec_load_scene_backgrounds_scene_ptr *scene_ptr);
CopyTilesResult redraw_object_tiles(SubMenu *obj);

/* What the transition frame leaves behind for its caller. */

/* Run the per-frame battle sprite and entity updates. If a redraw is pending,
 * clear the flag, reload the scene backgrounds and redraw the background tiles.
 * Without a redraw, the tile column and object values pass through unchanged. */
BattleTransitionResult run_battle_transition_battle_runTransition_8125444(SubMenu *entity, u32 tile_end_col,
                                                                          u32 last_object) {
    draw_battle_rows(entity);
    update_battle_sprite(entity);
    run_all_update_handlers();
    update_estruct_sprites();

    if (entity->CursorMoved != 0) {
        entity->CursorMoved = 0;
        load_scene_backgrounds((Rec_load_scene_backgrounds_scene_ptr *)entity);
        CopyTilesResult redraw = redraw_object_tiles(entity);
        tile_end_col = redraw.end_col;
        last_object = (uintptr_t)entity;
    }
    return (BattleTransitionResult){(uintptr_t)entity, tile_end_col, last_object};
}

/* One frame of the battle transition; returns the submenu's address. */
u32 battle_runTransition(SubMenu *entity) {
    return run_battle_transition_battle_runTransition_8125444(entity, 0, 0).entity;
}

/* battle_runTransition_8125444: r5 = entity -> r5; r4/r7 change only when the tiles are redrawn */
Next battle_runTransition_8125444(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    BattleTransitionResult result =
        run_battle_transition_battle_runTransition_8125444(G(SubMenu, R5), savedR4, savedR7);
    R4 = result.tile_end_col;
    R5 = result.entity;
    R7 = result.last_object;
    R6 = savedR6, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_drawBgTileRows_812546C ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* The graphic is a strip of 9x2 tile segments laid side by side. Each segment's column is
 * the menu's frame timer minus that segment's offset. */
enum {
    SEGMENT_SPACING = 0x12,
    SEGMENT_0_OFFSET = 0x94,
    SEGMENT_1_OFFSET = SEGMENT_0_OFFSET - SEGMENT_SPACING,
    SEGMENT_2_OFFSET = SEGMENT_1_OFFSET - SEGMENT_SPACING,
    SEGMENT_3_OFFSET = SEGMENT_2_OFFSET - SEGMENT_SPACING,
    SEGMENT_4_OFFSET = SEGMENT_3_OFFSET - SEGMENT_SPACING,

    SEGMENT_ROW = 2,
    SEGMENT_TILE_BLOCK = 3,
    SEGMENT_WIDTH = 9,
    SEGMENT_HEIGHT = 2
};

/* Draw the scrolling background strip of a submenu. The first three segments are always
 * the same; the alt flag selects a different fourth segment and adds a fifth.
 * The frame timer is reloaded before every copy. Returns the result of the last copy. */
CopyTilesResult redraw_object_tiles(SubMenu *obj) {
    CopyTilesResult copy;

    copy_background_tile_block(obj->FrameTimer - SEGMENT_0_OFFSET, SEGMENT_ROW, SEGMENT_TILE_BLOCK, byte_812489C,
                               SEGMENT_WIDTH, SEGMENT_HEIGHT);
    copy_background_tile_block(obj->FrameTimer - SEGMENT_1_OFFSET, SEGMENT_ROW, SEGMENT_TILE_BLOCK, byte_81248C0,
                               SEGMENT_WIDTH, SEGMENT_HEIGHT);
    copy_background_tile_block(obj->FrameTimer - SEGMENT_2_OFFSET, SEGMENT_ROW, SEGMENT_TILE_BLOCK, byte_81248E4,
                               SEGMENT_WIDTH, SEGMENT_HEIGHT);

    if (obj->AltFlag == 0) {
        copy = copy_background_tile_block(obj->FrameTimer - SEGMENT_3_OFFSET, SEGMENT_ROW, SEGMENT_TILE_BLOCK,
                                          byte_812492C, SEGMENT_WIDTH, SEGMENT_HEIGHT);
    } else {
        copy_background_tile_block(obj->FrameTimer - SEGMENT_3_OFFSET, SEGMENT_ROW, SEGMENT_TILE_BLOCK, byte_8124908,
                                   SEGMENT_WIDTH, SEGMENT_HEIGHT);
        copy = copy_background_tile_block(obj->FrameTimer - SEGMENT_4_OFFSET, SEGMENT_ROW, SEGMENT_TILE_BLOCK,
                                          byte_812492C, SEGMENT_WIDTH, SEGMENT_HEIGHT);
    }
    return copy;
}

Next battle_drawBgTileRows_812546C(void) {
    u32 object = R5;
    CopyTilesResult last_copy = redraw_object_tiles(G(SubMenu, object));
    R4 = last_copy.end_col;
    R5 = object;
    R7 = object;
    RETURN_TO_CALLER();
}

/* ── battle_drawLabelTextStrips_81254FC ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Draw the five pre-rendered text-graphic strips of the name/label box.
 * All strips share the text base, size, glyph tiles and palette offset; only
 * the text entry, the work buffer and the VRAM destination change. */
void draw_label_text_strips(u16 *text_base) {
    enum {
        /* text entry drawn into each VRAM slot, in slot order */
        LABEL_ENTRY_SLOT_A = 0,
        LABEL_ENTRY_SLOT_B = 1,
        LABEL_ENTRY_SLOT_C = 2,
        LABEL_ENTRY_SLOT_D = 5,
        LABEL_ENTRY_SLOT_E = 3,
        /* consecutive VRAM destinations of the strips */
        LABEL_VRAM_SLOT_A = 0x6009000,
        LABEL_VRAM_SLOT_B = 0x6009400,
        LABEL_VRAM_SLOT_C = 0x6009800,
        LABEL_VRAM_SLOT_D = 0x6009C00,
        LABEL_VRAM_SLOT_E = 0x600A000,
        LABEL_STRIP_WIDTH = 9,
        LABEL_STRIP_LINES = 1
    };

    render_text_entry(text_base, LABEL_ENTRY_SLOT_A, A_unk_2018A00, LABEL_VRAM_SLOT_A, LABEL_STRIP_WIDTH,
                      LABEL_STRIP_LINES, A_dword_86B7AE0, 0);
    render_text_entry(text_base, LABEL_ENTRY_SLOT_B, A_unk_2018E00, LABEL_VRAM_SLOT_B, LABEL_STRIP_WIDTH,
                      LABEL_STRIP_LINES, A_dword_86B7AE0, 0);
    render_text_entry(text_base, LABEL_ENTRY_SLOT_C, A_unk_2019200, LABEL_VRAM_SLOT_C, LABEL_STRIP_WIDTH,
                      LABEL_STRIP_LINES, A_dword_86B7AE0, 0);
    render_text_entry(text_base, LABEL_ENTRY_SLOT_D, A_unk_2019600, LABEL_VRAM_SLOT_D, LABEL_STRIP_WIDTH,
                      LABEL_STRIP_LINES, A_dword_86B7AE0, 0);
    render_text_entry(text_base, LABEL_ENTRY_SLOT_E, A_byte_2019A00, LABEL_VRAM_SLOT_E, LABEL_STRIP_WIDTH,
                      LABEL_STRIP_LINES, A_dword_86B7AE0, 0);
}

/* battle_drawLabelTextStrips_81254FC: renders all five text strips.
 * The text renderer leaves values in r4-r7, which the original saves and
 * restores, so the adapter holds the incoming ones across the call. */
Next battle_drawLabelTextStrips_81254FC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_label_text_strips(G(u16, A_unk_201CC20));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── menu_handleStartAndDpad_8125594 ── */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
u32 play_sound_effect_7a(u32 caller_arg);
SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 index_arg, u32 wrap_on, SubMenu *base, u32 obj_off);

enum {
    EXIT_CONFIRM_STATE = 0x34,              /* submenu selection recorded on exit */
    JUMP_STATE_RIGHT = 4,                   /* menu state entered by pressing Right */
    MENU_LIST_INDEX = 7,                    /* list index argument of the cursor move */
    MENU_LIST_WRAP = 0,                     /* the cursor does not wrap around */
    SHOULDER_BUTTONS = JOYPAD_L | JOYPAD_R, /* page jumps */
    VERTICAL_KEYS = JOYPAD_UP | JOYPAD_DOWN /* single-row moves */
};

/* What the menu input handler leaves for its caller. */

/* Menu input: START/B confirms exit, Right in the repeat/held word sets the
 * menu state and plays a sound, otherwise the D-pad and L/R move the list cursor. */
MenuInputResult menu_handle_start_and_dpad(u32 obj_off, u32 sound_arg, SubMenu *menu, u32 list_index, u32 wrap_flag) {
    MenuInputResult result = {obj_off, menu, list_index, wrap_flag};
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;

    /* START or B: confirm exit and fade */
    if (pressed & (JOYPAD_START | JOYPAD_B)) {
        menu_confirmExitAndFade(EXIT_CONFIRM_STATE, sound_arg, menu);
        return result;
    }

    /* Right: change the menu state and play the sound */
    if (joypad->LowSensitivityHeld & JOYPAD_RIGHT) {
        menu->JumpOffset02 = JUMP_STATE_RIGHT;
        play_sound_effect_7a(sound_arg);
        return result;
    }

    /* Nothing to scroll if the list is empty */
    if (menu->TileAttr12 == 0) {
        return result;
    }

    u32 keys = joypad->LowSensitivityHeld;
    u32 held = joypad->Held;

    if (keys & SHOULDER_BUTTONS) {
        /* Shoulder-button page move: ignore the up/down bits */
        keys &= ~VERTICAL_KEYS;
    } else if ((held & SHOULDER_BUTTONS) || !(keys & VERTICAL_KEYS)) {
        /* No up/down move while a shoulder button is held, or without up/down */
        return result;
    }

    SubmenuCursorMove move = submenu_move_list_cursor(keys, MENU_LIST_INDEX, MENU_LIST_WRAP, menu, obj_off);
    move.base->CursorMoved = move.cursor_sound;
    result.list_index = move.index;
    result.wrap_flag = move.wrap_flag;
    return result;
}

/* menu_handleStartAndDpad_8125594(r0, r2, r5, r10) -> r5 r8 r9 r10 r12
 * The original pushes and pops r4-r7, so they keep their entry values;
 * r10 is returned as it was on entry. */
Next menu_handleStartAndDpad_8125594(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    MenuInputResult res = menu_handle_start_and_dpad(R0, R2, G(SubMenu, R5), R9, R12);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    R5 = (u32)(uintptr_t)res.menu;
    R8 = res.obj_off;
    R9 = res.list_index, R12 = res.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── menu_tickInput_81255F8 ── */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
u32 play_sound_effect_7a(u32 caller_arg);
SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 index_arg, u32 wrap_on, SubMenu *base, u32 obj_off);

enum {
    CONFIRM_EXIT_STATE = 0x38, /* exit state recorded when Start or B leaves the menu */
    JUMP_OFFSET_RIGHT = 0x10,  /* jump offset set by Right */
    JUMP_OFFSET_LEFT = 8,      /* jump offset set by Left */
    PENDING_LIST_INDEX = 7,    /* list index handed to the cursor mover */
};

/* What the list cursor mover reports back to the menu's caller. */

/* Menu input tick: Start/B leaves the menu, Right/Left start a page turn, and a
 * pending list operation temporarily replaces the cursor index while the list
 * cursor reacts to Up/Down and L/R. The list index and wrap flag are returned
 * unchanged when the cursor mover does not run. */
MenuTickListState tick_menu_input(u32 obj_off, u32 sound_arg, SubMenu *menu, u32 list_index, u32 wrap_flag) {
    MenuTickListState list = {list_index, wrap_flag};
    Joypad *joypad = eToolkit.JoypadPtr;

    /* Start or B freshly pressed: confirm the exit and fade out. */
    if (joypad->Pressed & (JOYPAD_START | JOYPAD_B)) {
        menu_confirmExitAndFade(CONFIRM_EXIT_STATE, sound_arg, menu);
        return list;
    }

    /* Right or Left: set the jump offset and play the page-turn sound. */
    u32 repeat_keys = joypad->LowSensitivityHeld;
    if (repeat_keys & JOYPAD_RIGHT) {
        menu->JumpOffset02 = JUMP_OFFSET_RIGHT;
        play_sound_effect_7a(sound_arg);
        return list;
    }
    if (repeat_keys & JOYPAD_LEFT) {
        menu->JumpOffset02 = JUMP_OFFSET_LEFT;
        play_sound_effect_7a(sound_arg);
        return list;
    }

    u32 pending_op = menu->PendingOperation;
    if (pending_op == 0) {
        return list;
    }

    /* Swap the pending operation in as the cursor index, then restore it. */
    u16 saved_index = menu->SavedIndex;
    menu->SavedIndex = pending_op;

    u32 keys = joypad->LowSensitivityHeld;
    u32 held_keys = joypad->Held;

    if (keys & (JOYPAD_L | JOYPAD_R)) {
        /* L or R repeating: page jump, ignoring Up/Down. */
        SubmenuCursorMove move =
            submenu_move_list_cursor(keys & ~(JOYPAD_UP | JOYPAD_DOWN), PENDING_LIST_INDEX, 0, menu, obj_off);
        menu = move.base;
        list.index = move.index;
        list.wrap_flag = move.wrap_flag;
        menu->CursorMoved = move.cursor_sound;
    } else if (!(held_keys & (JOYPAD_L | JOYPAD_R)) && (keys & (JOYPAD_UP | JOYPAD_DOWN))) {
        /* Up or Down with neither L nor R held: move one row. */
        SubmenuCursorMove move = submenu_move_list_cursor(keys, PENDING_LIST_INDEX, 0, menu, obj_off);
        menu = move.base;
        list.index = move.index;
        list.wrap_flag = move.wrap_flag;
        menu->CursorMoved = move.cursor_sound;
    }

    menu->SavedIndex = saved_index;
    return list;
}

/* menu_tickInput_81255F8(r0 = object offset, r2 = sound argument, r5 = menu state)
 *   -> r8 = object offset, r9 = list index, r12 = wrap flag; r4-r7 are kept. */
Next menu_tickInput_81255F8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R8 = R0;
    MenuTickListState list = tick_menu_input(R8, R2, G(SubMenu, R5), R9, R12);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R9 = list.index;
    R12 = list.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── sprite_stage2SubmenuHandleInput ── */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
u32 play_sound_effect_7a(u32 caller_arg);
SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 index_arg, u32 wrap_on, SubMenu *base, u32 obj_off);

/* Joypad bits tested here */
enum {
    KEY_DPAD_RIGHT = 0x10,
    KEY_DPAD_LEFT = 0x20,
    KEY_DPAD_UP_DOWN = 0xC0,
    KEY_SHOULDERS = 0x300, /* L and R */
};

enum {
    EXIT_SELECTION = 0x3C,         /* selection recorded when Start/B leaves the submenu */
    SUBMENU_STEP_LEFT = 0x14,      /* submenu state entered with Left */
    SUBMENU_STEP_RIGHT_ALT = 0x1C, /* submenu state entered with Right when AltFlag is set */
    SUBMENU_STEP_RIGHT = 0x48,     /* submenu state entered with Right otherwise */
    LIST_CURSOR_INDEX_ARG = 7,     /* index argument this list gives the cursor code */
};

/* What the list cursor code reports back to this submenu's caller */

/* Move the list cursor for the given keys and record the result.
 * Returns the submenu state pointer as the cursor code leaves it. */
static SubMenu *move_list_cursor(u32 keys, u32 param, SubMenu *menu, ListCursorReport *report) {
    SubmenuCursorMove moved = submenu_move_list_cursor(keys, LIST_CURSOR_INDEX_ARG, 0, menu, param);
    moved.base->CursorMoved = moved.cursor_sound;
    report->index = moved.index;
    report->wrap_flag = moved.wrap_flag;
    return moved.base;
}

/* Handle one frame of joypad input for the submenu:
 * Start/B leaves, Right/Left switch state, L/R or Up/Down move through the list.
 * The cursor report is returned unchanged unless the cursor code runs. */
ListCursorReport handle_submenu_input(u32 param, u32 sound_arg, SubMenu *menu, ListCursorReport report) {
    Joypad *joypad = eToolkit.JoypadPtr;

    if (joypad->Pressed & (JOYPAD_START | JOYPAD_B)) {
        menu_confirmExitAndFade(EXIT_SELECTION, sound_arg, menu);
        return report;
    }

    u32 keys = joypad->LowSensitivityHeld;

    if (keys & KEY_DPAD_RIGHT) {
        if (menu->AltFlag == 0) {
            menu->JumpOffset02 = SUBMENU_STEP_RIGHT;
        } else {
            menu->JumpOffset02 = SUBMENU_STEP_RIGHT_ALT;
        }
        play_sound_effect_7a(sound_arg);
        return report;
    }

    if (keys & KEY_DPAD_LEFT) {
        menu->JumpOffset02 = SUBMENU_STEP_LEFT;
        play_sound_effect_7a(sound_arg);
        return report;
    }

    /* This list's scroll position; 0 = nothing to move through */
    u32 list_scroll = menu->HistoryCursor;
    if (list_scroll == 0) {
        return report;
    }

    /* Swap this list's scroll position into the field the cursor code works on */
    u16 saved_scroll = menu->CursorBPrev;
    menu->CursorBPrev = list_scroll;

    keys = joypad->LowSensitivityHeld;
    u32 held = joypad->Held;
    if (keys & KEY_SHOULDERS) {
        /* L/R take priority: drop Up/Down */
        menu = move_list_cursor(keys & ~KEY_DPAD_UP_DOWN, param, menu, &report);
    } else if (!(held & KEY_SHOULDERS) && (keys & KEY_DPAD_UP_DOWN)) {
        menu = move_list_cursor(keys, param, menu, &report);
    }

    menu->CursorBPrev = saved_scroll;
    return report;
}

/* sprite_stage2SubmenuHandleInput(r0 = param, r2, r5 = submenu state) -> r8 = param, r9, r12 = cursor report
 * r4-r7 are preserved: the cursor code may change them, so they are restored here. */
Next sprite_stage2SubmenuHandleInput(void) {
    u32 param = R0, menu = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ListCursorReport report = handle_submenu_input(param, R2, G(SubMenu, menu), (ListCursorReport){R9, R12});
    R8 = param;
    R9 = report.index, R12 = report.wrap_flag;
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_handleEntryScreenInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
/* generated wrapper: menu_confirmExitAndFade_812580C calls its typed function menu_confirmExitAndFade directly (C values, no guest registers) */
static inline void call_menu_confirmExitAndFade_812580C_submenu_handleEntryScreenInput(u32 exitState, u32 soundArg,
                                                                                       SubMenu *base) {
    menu_confirmExitAndFade(exitState, soundArg, base);
}

u32 play_sound_effect_7a(u32 caller_arg);
/* generated wrapper: playSoundEffect_7A_81258E8 calls its typed function play_sound_effect_7a directly (C values, no guest registers) */
static inline void call_playSoundEffect_7A_81258E8_submenu_handleEntryScreenInput(u32 caller_arg) {
    play_sound_effect_7a(caller_arg);
}

SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 index_arg, u32 wrap_on, SubMenu *base, u32 obj_off);

enum {
    /* Argument for menu_confirmExitAndFade when START or B leaves the entry screen. */
    ENTRY_CONFIRM_FADE_ARG = 0x40,
    /* Values stored to the menu's mode byte for Right and Left. */
    MENU_STATE_RIGHT = 0x28,
    MENU_STATE_LEFT = 0x20,
    /* Rows of the list the cursor moves through. */
    ENTRY_LIST_ROWS = 7,
};

/* What the list cursor routine reports; unchanged when the cursor routine is not run. */

/* Move the list cursor by the given keys and store the cursor routine's sound
 * status in the menu. Returns the menu pointer the cursor routine hands back. */
static SubMenu *move_cursor_and_latch(u32 keys, u32 obj_off, SubMenu *menu, EntryScreenCursor *cursor) {
    SubmenuCursorMove move = submenu_move_list_cursor(keys, ENTRY_LIST_ROWS, 0, menu, obj_off);

    move.base->CursorMoved = move.cursor_sound;
    cursor->selected_index = move.index;
    cursor->wrap_flag = move.wrap_flag;
    return move.base;
}

/* One frame of input on the entry screen. */
EntryScreenCursor handle_entry_screen_input(u32 obj_off, u32 sound_arg, SubMenu *menu, EntryScreenCursor cursor) {
    Joypad *joypad = eToolkit.JoypadPtr;

    /* START or B: leave the entry screen with the fade-out. */
    if (joypad->Pressed & (JOYPAD_START | JOYPAD_B)) {
        call_menu_confirmExitAndFade_812580C_submenu_handleEntryScreenInput(ENTRY_CONFIRM_FADE_ARG, sound_arg, menu);
        return cursor;
    }

    /* Directional and shoulder keys, with low-sensitivity repeat. */
    u32 pressed = joypad->LowSensitivityHeld;

    /* Right: set the mode byte and play the cursor sound. */
    if (pressed & JOYPAD_RIGHT) {
        menu->JumpOffset02 = MENU_STATE_RIGHT;
        call_playSoundEffect_7A_81258E8_submenu_handleEntryScreenInput(sound_arg);
        return cursor;
    }

    /* Left: set the mode byte and play the cursor sound. */
    if (pressed & JOYPAD_LEFT) {
        menu->JumpOffset02 = MENU_STATE_LEFT;
        call_playSoundEffect_7A_81258E8_submenu_handleEntryScreenInput(sound_arg);
        return cursor;
    }

    /* Nothing to do unless the menu has a cursor latch set. */
    u32 cursor_latch = menu->AltFlag;
    if (cursor_latch == 0) {
        return cursor;
    }

    /* The cursor routine reads the latch from the page scroll field, so place it
     * there temporarily and restore the old halfword afterwards. */
    u16 saved_page_scroll = menu->PageScroll;
    menu->PageScroll = cursor_latch;

    u32 held = joypad->Held;
    if (pressed & (JOYPAD_L | JOYPAD_R)) {
        /* L or R pressed: move the cursor by the keys other than Up/Down. */
        menu = move_cursor_and_latch(pressed & ~(JOYPAD_UP | JOYPAD_DOWN), obj_off, menu, &cursor);
    } else if (!(held & (JOYPAD_L | JOYPAD_R)) && (pressed & (JOYPAD_UP | JOYPAD_DOWN))) {
        /* Up or Down pressed while L and R are not held: move by the full key set. */
        menu = move_cursor_and_latch(pressed, obj_off, menu, &cursor);
    }

    menu->PageScroll = saved_page_scroll;
    return cursor;
}

/* submenu_handleEntryScreenInput: r0 = object offset, r2 = sound argument, r5 = menu.
 * Outputs r8 (entry r0), r9 and r12 (from the list cursor). r4 to r7 are kept, as the original's pops do. */
Next submenu_handleEntryScreenInput(void) {
    u32 obj_off = R0, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    EntryScreenCursor cursor = handle_entry_screen_input(obj_off, R2, G(SubMenu, R5), (EntryScreenCursor){R9, R12});
    R8 = obj_off;
    R9 = cursor.selected_index;
    R12 = cursor.wrap_flag;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_input_tick_8125784 ── */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
void cycle_entry_group_index(SubMenu *obj);
u32 play_sound_effect_7a(u32 caller_arg);
SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 visible_rows, u32 wrap_on, SubMenu *base, u32 obj_off);

enum {
    LAST_PAGE_EXIT_STATE = 0x44,
    LEFT_TO_KIND_3_PAGE = 0x4C,
    LEFT_TO_SECRET_PAGE = 0x2C,
    LAST_PAGE_VISIBLE_ROWS = 7
};

/* One frame of the buttons on the library's last page: Start or B leaves, A changes the order, Left goes back a page (past
 * the secret one while it is empty), and the others move the list's cursor.
 * list_offset: where the page's list cursor is in the menu. list_index and wrap_flag are what the cursor's move leaves. */
MenuTickListState battle_input_tick(u32 list_offset, SubMenu *menu, u32 list_index, u32 wrap_flag) {
    MenuTickListState list = {list_index, wrap_flag};
    const Joypad *joypad = eToolkit.JoypadPtr;

    if (joypad->Pressed & (JOYPAD_START | JOYPAD_B)) {
        menu_confirmExitAndFade(LAST_PAGE_EXIT_STATE, 0, menu);
        return list;
    }
    if (joypad->Pressed & JOYPAD_A) {
        cycle_entry_group_index(menu);
        return list;
    }
    if (joypad->LowSensitivityHeld & JOYPAD_LEFT) {
        menu->JumpOffset02 = menu->AltFlag == 0 ? LEFT_TO_KIND_3_PAGE : LEFT_TO_SECRET_PAGE;
        play_sound_effect_7a(0);
        return list;
    }
    if (menu->SpawnState == 0) {
        return list;
    }

    u32 keys = joypad->LowSensitivityHeld;
    if (keys & (JOYPAD_L | JOYPAD_R)) {
        keys &= ~(JOYPAD_UP | JOYPAD_DOWN);
    } else if ((joypad->Held & (JOYPAD_L | JOYPAD_R)) || !(keys & (JOYPAD_UP | JOYPAD_DOWN))) {
        return list;
    }

    /* while the cursor moves, the list is as long as the number of chips */
    u16 list_length = menu->TileIndexHigh;
    menu->TileIndexHigh = menu->SpawnState;
    SubmenuCursorMove move = submenu_move_list_cursor(keys, LAST_PAGE_VISIBLE_ROWS, 0, menu, list_offset);
    menu->CursorMoved = move.cursor_sound;
    menu->TileIndexHigh = list_length;
    return (MenuTickListState){move.index, move.wrap_flag};
}

/* battle_input_tick_8125784(r0 = list offset, r5 = library menu) -> r8, r9, r12 */
Next battle_input_tick_8125784(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R8 = R0;
    MenuTickListState list = battle_input_tick(R0, G(SubMenu, R5), R9, R12);
    R9 = list.index, R12 = list.wrap_flag;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── menu_confirmExitAndFade_812580C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_menu_confirmExitAndFade_812580C(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum { SUBMENU_EXIT_FADE_KIND = 0xC, SUBMENU_EXIT_FADE_FRAMES = 16 };

/* Record the exit selection, play the exit sound and start the screen fade. */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base) {
    base->JumpOffset02 = exitState;
    call_PlaySoundEffect(SOUND_EXIT_SUBMENU, soundArg);
    call_SetScreenFade_menu_confirmExitAndFade_812580C(SUBMENU_EXIT_FADE_KIND, SUBMENU_EXIT_FADE_FRAMES);
}

/* 0812580C: r0 = exit state, r2 = sound argument, r5 = submenu */
Next menu_confirmExitAndFade_812580C(void) {
    menu_confirmExitAndFade(R0, R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_moveListCursor ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* submenu_moveListCursor (0x08125820): moves a scrolling list's cursor for the held keys.
 * The list's record holds the entry count (TileAttr12), the cursor's row in the visible
 * window (SelectedIndex) and the first visible entry (ScrollX). Up/Down move one row and
 * scroll at the window edges, L/R jump a whole page. The cursor sound plays only when
 * something moved. */

/* Held-key bits as this menu reads them. */
enum {
    CURSOR_KEY_UP = 0x040,
    CURSOR_KEY_DOWN = 0x080,
    CURSOR_KEY_PAGE_DOWN = 0x100,
    CURSOR_KEY_PAGE_UP = 0x200,
    CURSOR_MOVED = 0xFF
};

/* Subtract step from value, stopping at zero. */
static s32 step_back_to_zero(s32 value, s32 step) {
    return value > step ? value - step : 0;
}

SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 visible_rows, u32 wrap_on, SubMenu *base, u32 obj_off) {
    SubMenu *list = (SubMenu *)((u8 *)base + obj_off);
    s32 last_row = (s32)visible_rows - 1;
    s32 last_entry = list->TileAttr12 - 1;
    s32 cursor_row = list->SelectedIndex;
    s32 scroll_top = (u16)list->ScrollX;
    u32 cursor_sound;

    if (keys & CURSOR_KEY_PAGE_UP) {
        /* L: scroll back a whole page, stopping at the top. */
        scroll_top = step_back_to_zero(scroll_top, last_row + 1);
    } else if ((keys & CURSOR_KEY_UP) && cursor_row < 1) {
        /* Up from the first visible row: wrap to the end of the list when allowed,
         * then scroll up one entry. */
        cursor_row = 0;
        if (wrap_on && scroll_top == 0) {
            cursor_row = last_row;
            scroll_top = last_entry - last_row + 1;
        }
        scroll_top = step_back_to_zero(scroll_top, 1);
    } else {
        s32 scroll_step = 1;
        bool scroll_down = false;

        if (keys & CURSOR_KEY_UP) {
            cursor_row -= 1;
        }

        if (keys & CURSOR_KEY_PAGE_DOWN) {
            /* R: scroll forward a whole page. */
            scroll_step = last_row + 1;
            scroll_down = true;
        } else if (keys & CURSOR_KEY_DOWN) {
            /* Down: next row; past the last usable row, scroll instead. */
            if (last_entry >= last_row) {
                last_entry = last_row;
            }
            cursor_row += 1;
            if (cursor_row > last_entry) {
                cursor_row = last_entry;
                scroll_down = true;
            }
        }

        if (scroll_down && last_entry >= last_row) {
            /* Scroll down, at most until the last entry is in the last row. */
            s32 max_scroll = list->TileAttr12 - last_row - 1;
            scroll_top += scroll_step;
            if (scroll_top > max_scroll) {
                scroll_top = max_scroll;
                if (wrap_on) {
                    cursor_row = 0;
                    scroll_top = 0;
                }
            }
        }
    }

    /* Play the cursor sound only if the cursor or the list actually moved. */
    if (cursor_row == list->SelectedIndex && scroll_top == (u16)list->ScrollX) {
        cursor_sound = 0;
    } else {
        play_sound_effect(SOUND_MENU_CUR_MOVE, cursor_row);
        cursor_sound = CURSOR_MOVED;
    }

    list->SelectedIndex = cursor_row;
    list->ScrollX = scroll_top;

    return (SubmenuCursorMove){base, cursor_sound, last_row, wrap_on};
}

/* submenu_moveListCursor(r0 = keys, r1 = visible rows, r2 = wrap, r5 = base, r8 = obj_off) */
Next submenu_moveListCursor(void) {
    SubmenuCursorMove res = submenu_move_list_cursor(R0, R1, R2, G(SubMenu, R5), R8);
    R5 = (u32)(uintptr_t)res.base;
    R7 = res.cursor_sound;
    R9 = res.index;
    R12 = res.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── playSoundEffect_7A_81258E8 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Plays sound effect 0x7A, forwarding the caller's sound parameter unchanged to the
 * sound engine. Returns the address of the toolkit, which the call leaves in place. */
#define SOUND_EFFECT_ID 0x7A

u32 play_sound_effect_7a(u32 caller_arg) {
    play_sound_effect(SOUND_EFFECT_ID, caller_arg);
    return A_eToolkit;
}

/* playSoundEffect_7A_81258E8(caller's sound parameter) */
Next playSoundEffect_7A_81258E8(void) {
    play_sound_effect_7a(R2);
    RETURN_TO_CALLER();
}

/* ── buildChipAvailabilityTable_81258F8 ── */
/* Chip availability table: 4 bytes per slot (u16 chip_id, u8 status, u8 pad) */
#define CHIP_TABLE_ADDR            A_unk_201DC20
#define CHIP_TABLE_SIZE            0x320
#define CHIP_COUNT_MAX_sub_81258F8 0x13F

/* Event-flag ranges used to classify chip ownership state */
#define CHIP_FLAG_OWNED       0x1E20 /* already in the player's library */
#define CHIP_FLAG_ACQUIRED    0x2220 /* newly acquired this run */
#define CHIP_FLAG_CAN_ACQUIRE 0x2020 /* available to acquire */
#define CHIP_FLAG_ALREADY_GOT 0x1711 /* "has ever been obtained" check */

enum {
    CHIP_SPECIAL_BIT = 0x40, /* chip data byte 0x09: chip belongs in the table */
    CHIP_DISABLED_BIT = 1,   /* chip data byte 0x16: chip is left out */

    CHIP_STATUS_OWNED = 0,
    CHIP_STATUS_NEW = 1,
    CHIP_STATUS_OBTAINED_BEFORE = 2
};

void zero_fill_by_word(u32 dest, u32 size);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_chip_availability_table_data *call_get_chip_data_sub_81258F8(s32 chip_id) {
    return G(Rec_build_chip_availability_table_data, chip_data_ptr_getChip8021DA8((u32)chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_81258F8(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_from_immediate(u32 page, u32 bit) {
    EventFlagByte result = story_flag_test_from_immediate(page, bit);
    return !((result.value & result.mask) == 0);
}

/* Build the chip availability table in RAM.
 *
 * Iterates chips 1..319. A chip qualifies when:
 *   - byte 0x09 has the special-type bit set
 *   - byte 0x16 has the disabled bit clear
 *   - byte 0x07 == 0         (category zero only)
 *
 * For each qualifying chip the group index (byte 0x15 - 1) selects a slot.
 * The slot stores the chip id and a status:
 *   owned, newly acquired (or acquirable), or acquirable but previously obtained.
 *
 * Returns the count written, plus the last chip bit the loop tested
 * (the special bit when the last chip lacked it, else the disabled bit). */
ChipTableResult build_chip_availability_table(void) {
    zero_fill_by_word(CHIP_TABLE_ADDR, CHIP_TABLE_SIZE);

    s32 count = 0;
    u32 last_tested_bit = 0;

    for (s32 chip = 1; chip <= CHIP_COUNT_MAX_sub_81258F8; chip++) {
        Rec_build_chip_availability_table_data *data = call_get_chip_data_sub_81258F8(chip);

        last_tested_bit = CHIP_SPECIAL_BIT;
        if (!(data->unk_09 & CHIP_SPECIAL_BIT)) {
            continue;
        }

        last_tested_bit = CHIP_DISABLED_BIT;
        if (data->unk_16 & CHIP_DISABLED_BIT) {
            continue;
        }

        if (data->unk_07 != 0) {
            continue;
        }

        s32 group = data->unk_15 - 1;
        Rec_unk_201DC20 *entry = &unk_201DC20[group];
        count++;

        if (call_event_flag_set_sub_81258F8(CHIP_FLAG_OWNED + chip)) {
            entry->unk_00 = chip;
            entry->unk_02 = CHIP_STATUS_OWNED;
        } else if (call_event_flag_set_sub_81258F8(CHIP_FLAG_ACQUIRED + chip)) {
            entry->unk_00 = chip;
            entry->unk_02 = CHIP_STATUS_NEW;
        } else if (call_event_flag_set_sub_81258F8(CHIP_FLAG_CAN_ACQUIRE + chip)) {
            entry->unk_00 = chip;
            entry->unk_02 = call_event_flag_set_from_immediate(CHIP_FLAG_ALREADY_GOT >> 8, CHIP_FLAG_ALREADY_GOT & 0xFF)
                                ? CHIP_STATUS_OBTAINED_BEFORE
                                : CHIP_STATUS_NEW;
        }
    }

    return (ChipTableResult){count, last_tested_bit};
}

Next buildChipAvailabilityTable_81258F8(void) {
    ChipTableResult res = build_chip_availability_table();
    R0 = (u32)res.count;
    RETURN_TO_CALLER();
}

/* ── buildChipCatalogByType_8125994 ── */
/* Collect available chips into a category-indexed buffer, then compact it.
 *
 * Scans chip IDs 1..CHIP_ID_MAX. A chip qualifies if its kind (field 7) is
 * CHIP_KIND_NORMAL, it carries attribute CHIP_ATTR_AVAILABLE (field 9), is not
 * hidden (field 0x16 bit 0), and one of three event-flag ranges is unlocked for
 * it. The chip ID and a category (CATEGORY_EARLY, CATEGORY_MID or CATEGORY_LATE)
 * are written into a per-type slot in dword_201E420. After the scan, empty (zero)
 * slots are compacted away by pulling subsequent entries forward.
 *
 * Returns the number of chips that passed the qualification tests. */

enum {
    CHIP_SLOT_BYTES = 0x578, /* 350 four-byte slots, one per possible chip type */
    CHIP_SLOT_COUNT = CHIP_SLOT_BYTES / sizeof(u32),
    CHIP_ID_MAX = 0x13F,            /* highest chip ID scanned */
    CHIP_ATTR_AVAILABLE = 0x40,     /* bit in chip attribute field 9 */
    CHIP_KIND_NORMAL = 1,           /* chip kind in field 7 */
    CHIP_HIDDEN_BIT = 1,            /* bit 0 of field 0x16 */
    EVENT_FLAG_EARLY_BASE = 0x1E20, /* early availability flags, plus chip ID */
    EVENT_FLAG_MID_BASE = 0x2220,   /* mid-game flags, plus chip ID */
    EVENT_FLAG_LATE_BASE = 0x2020,  /* late flags, plus chip ID */
    CATEGORY_EARLY = 0,
    CATEGORY_MID = 1,
    CATEGORY_LATE = 2,
};

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_sub_8125994(u32 mem, u32 byte_size) {
    zero_fill_by_word(mem, byte_size);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_scan_chips_into_buffer_data *call_chip_data_ptr(s32 chip_id) {
    return G(Rec_scan_chips_into_buffer_data, chip_data_ptr_getChip8021DA8((u32)chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_8125994(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_flag_1711_set(void) {
    EventFlagByte result = story_flag_test_from_immediate(0x17, 0x11);
    return !((result.value & result.mask) == 0);
}

/* Write one catalogue entry: the chip ID and its category, into the slot. */
static void record_chip_slot(u32 slot, s32 chip_id, u32 category) {
    Rec_scan_chips_into_buffer_write_addr *write_addr = (Rec_scan_chips_into_buffer_write_addr *)&dword_201E420[slot];
    write_addr->unk_00 = chip_id;
    write_addr->unk_02 = category;
}

s32 scan_chips_into_buffer(void) {
    call_zero_fill_sub_8125994(A_dword_201E420, CHIP_SLOT_BYTES);

    s32 count = 0;

    for (s32 chip_id = 1; chip_id <= CHIP_ID_MAX; chip_id++) {
        Rec_scan_chips_into_buffer_data *data = call_chip_data_ptr(chip_id);

        /* Slot is determined by chip usage-type (field 0x15), 1-based. */
        u32 slot = data->unk_15 - 1;

        /* Chip must have the "available" attribute. */
        if ((data->unk_09 & CHIP_ATTR_AVAILABLE) == 0) {
            continue;
        }

        /* Chip must not be hidden. */
        if ((data->unk_16 & CHIP_HIDDEN_BIT) != 0) {
            continue;
        }

        /* Chip kind must be the normal kind. */
        if (data->unk_07 != CHIP_KIND_NORMAL) {
            continue;
        }

        /* Three-tier event-flag gate, checked in priority order. */
        if (call_event_flag_set_sub_8125994(EVENT_FLAG_EARLY_BASE + chip_id)) {
            /* Early availability flag unlocked. */
            count++;
            record_chip_slot(slot, chip_id, CATEGORY_EARLY);
        } else if (call_event_flag_set_sub_8125994(EVENT_FLAG_MID_BASE + chip_id)) {
            /* Mid-game flag unlocked. */
            count++;
            record_chip_slot(slot, chip_id, CATEGORY_MID);
        } else if (call_event_flag_set_sub_8125994(EVENT_FLAG_LATE_BASE + chip_id)) {
            /* Late flag unlocked: category is late if special flag 0x1711 is set, else mid. */
            count++;
            u32 category = call_flag_1711_set() ? CATEGORY_LATE : CATEGORY_MID;
            record_chip_slot(slot, chip_id, category);
        }
    }

    /* Compact: for each empty slot, pull subsequent non-zero entries forward. */
    for (u32 slot = 0; slot < CHIP_ID_MAX; slot++) {
        if (dword_201E420[slot] != 0) {
            continue;
        }

        u32 dst = slot;
        for (u32 src = slot + 1; src < CHIP_SLOT_COUNT; src++) {
            u32 value = dword_201E420[src];
            if (value == 0) {
                continue;
            }
            dword_201E420[dst] = value;
            dword_201E420[src] = 0;
            dst++;
        }
    }

    return count;
}

/* buildChipCatalogByType_8125994(void) -> r0 = number of chips catalogued */
Next buildChipCatalogByType_8125994(void) {
    R0 = (u32)scan_chips_into_buffer();
    RETURN_TO_CALLER();
}

/* ── packBuildChipLibraryTable_8125A6C ── */
/* Chip record (Rec_build_pack_data_chip) fields used here: unk_07 chip type, unk_09 flags, unk_15 pack type. */
#define CHIP_COUNT       0x13F /* chip ids 1..CHIP_COUNT are scanned */
#define CHIP_TYPE_PACK   2     /* chip type value of a pack chip */
#define CHIP_FLAG_LISTED 0x40  /* flags bit 6: chip is listed in the library */

#define PACK_DATA_BASE  A_dword_201EC20
#define PACK_DATA_SIZE  0x578
#define PACK_DATA_WORDS (PACK_DATA_SIZE / sizeof(u32)) /* table length in words */

/* Event-flag page bases (per-chip flag = base + chip id). */
#define FLAG_READY_BASE    0x1E20
#define FLAG_USED_BASE     0x2220
#define FLAG_UNUSED_BASE   0x2020
#define SPECIAL_FLAG_PAGE  0x17
#define SPECIAL_FLAG_INDEX 0x11 /* flag index within SPECIAL_FLAG_PAGE */

/* Readiness codes stored at slot +2. */
#define PACK_READINESS_READY   0
#define PACK_READINESS_USED    1 /* also used for unused chips without the special flag */
#define PACK_READINESS_UPGRADE 2 /* unused chip with the special flag set */

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_sub_8125A6C(u32 addr, u32 size) {
    zero_fill_by_word(addr, size);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_pack_data_chip *call_get_chip_ptr(u32 chip_id) {
    return G(Rec_build_pack_data_chip, chip_data_ptr_getChip8021DA8(chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_8125A6C(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_from_pair(u8 page, u8 offset) {
    EventFlagByte result = story_flag_test_from_immediate(page, offset);
    return !((result.value & result.mask) == 0);
}

/* Build the chip-pack availability table for the chip library screen. Zero the table, then scan
 * every chip (1..CHIP_COUNT). A chip qualifies if its flags have CHIP_FLAG_LISTED set and its type
 * is CHIP_TYPE_PACK. Each qualifying chip goes into the slot for its pack type (pack type 1 is slot 0),
 * recording the chip id and a readiness code. Afterwards the non-zero slots are moved to the front.
 * Returns the number of accepted chips. */
u32 build_pack_data(void) {
    call_zero_fill_sub_8125A6C(PACK_DATA_BASE, PACK_DATA_SIZE);

    u32 count = 0;

    for (u32 chip_id = 1; chip_id <= CHIP_COUNT; chip_id++) {
        Rec_build_pack_data_chip *chip = call_get_chip_ptr(chip_id);
        u32 pack_slot = chip->unk_15 - 1;
        u32 flags = chip->unk_09;

        if (!(flags & CHIP_FLAG_LISTED)) {
            continue;
        }
        if (chip->unk_07 != CHIP_TYPE_PACK) {
            continue;
        }

        Rec_build_pack_data_slot_addr *slot_addr = (Rec_build_pack_data_slot_addr *)&dword_201EC20[pack_slot];

        if (call_event_flag_set_sub_8125A6C(FLAG_READY_BASE + chip_id)) {
            count++;
            slot_addr->unk_00 = chip_id;
            slot_addr->unk_02 = PACK_READINESS_READY;
        } else if (call_event_flag_set_sub_8125A6C(FLAG_USED_BASE + chip_id)) {
            count++;
            slot_addr->unk_00 = chip_id;
            slot_addr->unk_02 = PACK_READINESS_USED;
        } else if (call_event_flag_set_sub_8125A6C(FLAG_UNUSED_BASE + chip_id)) {
            count++;
            slot_addr->unk_00 = chip_id;
            slot_addr->unk_02 = call_event_flag_set_from_pair(SPECIAL_FLAG_PAGE, SPECIAL_FLAG_INDEX)
                                    ? PACK_READINESS_UPGRADE
                                    : PACK_READINESS_USED;
        }
    }

    /* Compact: for each empty word, move the next non-zero word after it into the gap. */
    for (u32 i = 0; i < CHIP_COUNT; i++) {
        if (dword_201EC20[i] != 0) {
            continue;
        }

        u32 dst = i;
        for (u32 src = i + 1; src < PACK_DATA_WORDS; src++) {
            u32 val = dword_201EC20[src];
            if (val == 0) {
                continue;
            }
            dword_201EC20[dst] = val;
            dword_201EC20[src] = 0;
            dst++;
        }
    }

    return count;
}

/* r3 is a callee side-effect from the last TestEventFlag/...FromImmediate call. r4-r7 are preserved by
 * the original's push/pop (never modified here). */
Next packBuildChipLibraryTable_8125A6C(void) {
    R0 = build_pack_data();
    RETURN_TO_CALLER();
}

/* ── library_rebuildCollectedChipList_8125B3C ── */
/* Chip collection list at dword_201F420: one word-sized entry per library slot,
 * 0x578 bytes total (list end = eCollectedChipListBuffer). Standard chip ids
 * run 1..0x13F. */
#define CHIP_LIST         A_dword_201F420
#define CHIP_LIST_END     A_eCollectedChipListBuffer
#define CHIP_LIST_BYTES   0x578
#define STANDARD_CHIP_MAX 0x13F

/* "Which libara page registered this chip" flag, passed to the immediate
 * form of the event-flag test as page 0x17 / bit 0x11. */
#define EVENT_1711 0x1711

enum {
    CHIP_OWNED_BIT = 0x40,   /* in the chip data byte at +9 */
    CHIP_REGISTERED_BIT = 1, /* in the chip data byte at +0x16 */

    /* "obtained" event flags, each indexed by chip id */
    OBTAINED_FIRST_FLAGS = 0x1E20,
    OBTAINED_SECOND_FLAGS = 0x2220,
    OBTAINED_THIRD_FLAGS = 0x2020,

    /* how a collected chip was obtained */
    SOURCE_FIRST = 0,
    SOURCE_SECOND = 1,
    SOURCE_THIRD = 1,
    SOURCE_THIRD_EVENT_1711 = 2
};

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_sub_8125B3C(u32 dest, u32 num_bytes) {
    zero_fill_by_word(dest, num_bytes);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_rebuild_chip_collection_list_data *call_chip_data_sub_8125B3C(u32 which_chip) {
    return G(Rec_rebuild_chip_collection_list_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline u8 call_event_flag_set_sub_8125B3C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline u8 call_immediate_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

/* Rebuild the player's collected-chip list: clear it, then for every standard
 * chip that is owned and registered, record chip id and source byte at the slot
 * named by the chip's library index (1-based); the source byte says which
 * "obtained" event flag answered, the third one split by EVENT_1711.
 * Afterwards slide entries down so the list is left without gaps.
 * Returns the number of chips recorded. */
u32 rebuild_chip_collection_list(CollectedChipEntry *list, CollectedChipEntry *list_end) {
    call_zero_fill_by_word_sub_8125B3C(CHIP_LIST, CHIP_LIST_BYTES);

    u32 count = 0;
    for (u32 chip = 1; chip <= STANDARD_CHIP_MAX; chip++) {
        Rec_rebuild_chip_collection_list_data *data = call_chip_data_sub_8125B3C(chip);
        CollectedChipEntry *entry = &list[data->unk_15 - 1]; /* library index */
        if ((data->unk_09 & CHIP_OWNED_BIT) == 0) {
            continue;
        }
        if ((data->unk_16 & CHIP_REGISTERED_BIT) == 0) {
            continue;
        }
        if (call_event_flag_set_sub_8125B3C(OBTAINED_FIRST_FLAGS + chip)) {
            count++;
            entry->ChipId = chip;
            entry->Source = SOURCE_FIRST;
        } else if (call_event_flag_set_sub_8125B3C(OBTAINED_SECOND_FLAGS + chip)) {
            count++;
            entry->ChipId = chip;
            entry->Source = SOURCE_SECOND;
        } else if (call_event_flag_set_sub_8125B3C(OBTAINED_THIRD_FLAGS + chip)) {
            count++;
            entry->ChipId = chip;
            u8 source;
            if (call_immediate_event_flag_set(EVENT_1711)) {
                source = SOURCE_THIRD_EVENT_1711;
            } else {
                source = SOURCE_THIRD;
            }
            entry->Source = source;
        }
    }

    /* Compact: over every empty slot, pull the following entries down. */
    CollectedChipEntry *slot = list;
    for (u32 i = 0; i < STANDARD_CHIP_MAX; i++) {
        if (slot->word == 0) {
            CollectedChipEntry *dst = slot;
            for (CollectedChipEntry *src = slot + 1; src < list_end; src++) {
                u32 word = src->word;
                if (word != 0) {
                    dst->word = word;
                    src->word = 0;
                    dst++;
                }
            }
        }
        slot++;
    }

    return count;
}

/* Returns the number of collected chips. */
Next library_rebuildCollectedChipList_8125B3C(void) {
    R0 = rebuild_chip_collection_list(G(CollectedChipEntry, CHIP_LIST), G(CollectedChipEntry, CHIP_LIST_END));
    RETURN_TO_CALLER();
}

/* ── buildComChipFilter_8125C08 ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_sub_8125C08(u32 addr, u32 bytes) {
    zero_fill_by_word(addr, bytes);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_chip_filter_data *call_get_chip_data_sub_8125C08(u32 chip_id) {
    return G(Rec_build_chip_filter_data, chip_data_ptr_getChip8021DA8(chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_test(u32 flag, u32 *out_r3) {
    EventFlagByte result = story_flag_test(flag);
    *out_r3 = result.address;
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_immediate(u32 page, u32 idx, u32 *out_r3) {
    EventFlagByte result = story_flag_test_from_immediate(page, idx);
    *out_r3 = result.address;
    return !((result.value & result.mask) == 0);
}

/* Sizes, chip IDs, event flags and statuses of the COM-chip scan. */
enum {
    SLOT_WORD_SIZE = 4,         /* each slot is one 32-bit word */
    FILTER_TABLE_BYTES = 0x578, /* size of the slot table cleared on each run */
    FILTER_TABLE_WORDS = FILTER_TABLE_BYTES / SLOT_WORD_SIZE,
    COMPACT_WORD_COUNT = 0x13F, /* slots visited by the compaction pass */

    COM_CHIP_FIRST_ID = 0x140, /* the scan starts at this chip ID */
    COM_CHIP_COUNT = 0x1F,     /* 31 chips scanned */
    CHIP_TYPE_COM = 4,         /* chip type value for COM chips */

    COM_FLAG_PRIMARY = 0x1F60,   /* event flag base: COM chip primary */
    COM_FLAG_SECONDARY = 0x2360, /* event flag base: COM chip secondary */
    COM_FLAG_TERTIARY = 0x2160,  /* event flag base: COM chip tertiary */

    STORY_FLAG_PAGE = 0x17, /* story flag checked for the tertiary status */
    STORY_FLAG_INDEX = 0x11,

    STATUS_PRIMARY = 0,        /* status stored for a primary-flag chip */
    STATUS_SECONDARY = 1,      /* status stored for a secondary-flag chip */
    STATUS_TERTIARY = 1,       /* status stored for a tertiary-flag chip without the story flag */
    STATUS_TERTIARY_STORY = 2, /* status stored for a tertiary-flag chip with the story flag */
    SLOT_STATUS_SHIFT = 16     /* the status sits in the high half of the slot word */
};

/* Stores one listed chip in its kind's slot: chip ID in the low half, status in the high half.
 * The slot table is 350 words, wider than the 64 declared entries of dword_201FC20. */
static void list_com_chip(u32 kind, u32 chip_id, u32 status) {
    dword_201FC20[kind - 1].unk_00 = chip_id | (status << SLOT_STATUS_SHIFT);
}

/* Build the COM-chip availability list. Clears the slot table, then for each COM-type chip in the
 * scan range whose event flag is set, stores the chip ID and a status byte in its slot. Afterwards
 * the non-empty slots are packed to the front of the table. Returns how many chips were listed. */
u32 build_chip_filter(void) {
    call_zero_fill_sub_8125C08(A_dword_201FC20, FILTER_TABLE_BYTES);

    u32 listed_count = 0;
    u32 flag_address = 0; /* address reported by the flag test wrapper; not used here */

    /* Main pass: check each chip in the scan range */
    for (u32 i = 0; i < COM_CHIP_COUNT; i++) {
        const u32 chip_id = COM_CHIP_FIRST_ID + i;
        Rec_build_chip_filter_data *chip = call_get_chip_data_sub_8125C08(chip_id);

        const u32 kind = chip->unk_15;
        if (chip->unk_07 != CHIP_TYPE_COM) {
            continue;
        }

        /* primary event flag set */
        if (call_event_flag_test(COM_FLAG_PRIMARY + i, &flag_address)) {
            listed_count++;
            list_com_chip(kind, chip_id, STATUS_PRIMARY);
            continue;
        }

        /* secondary event flag set */
        if (call_event_flag_test(COM_FLAG_SECONDARY + i, &flag_address)) {
            listed_count++;
            list_com_chip(kind, chip_id, STATUS_SECONDARY);
            continue;
        }

        /* tertiary event flag: status depends on the story flag */
        if (!call_event_flag_test(COM_FLAG_TERTIARY + i, &flag_address)) {
            continue;
        }

        listed_count++;
        const bool story_flag_set = call_event_flag_immediate(STORY_FLAG_PAGE, STORY_FLAG_INDEX, &flag_address);
        list_com_chip(kind, chip_id, story_flag_set ? STATUS_TERTIARY_STORY : STATUS_TERTIARY);
    }

    /* Compaction pass: shift non-zero slots forward and clear the slots they leave behind */
    for (u32 i = 0; i < COMPACT_WORD_COUNT; i++) {
        if (dword_201FC20[i].unk_00 != 0) {
            continue;
        }

        u32 dest = i;
        for (u32 src = i + 1; src < FILTER_TABLE_WORDS; src++) {
            const u32 entry = dword_201FC20[src].unk_00;
            if (entry == 0) {
                continue;
            }
            dword_201FC20[dest].unk_00 = entry;
            dword_201FC20[src].unk_00 = 0;
            dest++;
        }
    }

    return listed_count;
}

Next buildComChipFilter_8125C08(void) {
    R0 = build_chip_filter();
    RETURN_TO_CALLER();
}

/* ── battle_drawCustFolderSlots_8125D10 ── */
SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_r7);
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count);
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout);
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu);
void run_chip_row(u32 r0_in, Rec_run_chip_row_r5 *r1_in, Rec_run_chip_row_r2 *r2_in, u32 *r3_in, u32 *r4_in);
void draw_tile_region_2x14(u32 j, u32 i, u32 tile_ids);
void fill_chip_slots(u32 chipIndex, ChipListEntry *baseAddr, SelectionSlot *slotAddr);
u32 copy_tile_patch_block2(u32 j, u32 i, u32 tile_ids);

enum {
    PANEL_SCROLL_ORIGIN = 0xA0, /* horizontal position at which the columns below apply unshifted */
    NAME_STRIP_COLUMN_battle_drawCustFolderSlots_8125D10 = 0xC,
    ICON_REGION_COLUMN_battle_drawCustFolderSlots_8125D10 = 0xF,
    WIDE_STRIP_COLUMN = 0x11,
    PATCH_BLOCK_COLUMN = 0x19,
    PANEL_TOP_ROW = 4,
    NAME_STRIP_COUNT = 7,
    WIDE_STRIP_HEIGHT = 0xE,
    CHIP_NAME_PALETTE = 0xA,
    CHIP_NAME_ALT_PALETTE = 0xB,
    CHIP_NAME_LAYOUT_battle_drawCustFolderSlots_8125D10 = 0x70,   /* seven chips (count in the high nibble) */
    CHIP_ICON_VRAM_battle_drawCustFolderSlots_8125D10 = 0x6006C00 /* tile memory that receives the chip icons */
};

/* Index of the first chip shown in the list. */
static u16 list_position(const SubMenu *folder) {
    return folder->ScrollX;
}

/* Tile column of a panel piece, following the panel's horizontal position. */
static u32 panel_column(const SubMenu *folder, u32 column) {
    return folder->FrameTimer - PANEL_SCROLL_ORIGIN + column;
}

/* battle_drawCustFolderSlots_8125D10: 08125D10-08125D94 THUMB, bn6f asm33.s:5749.
 * Draws the chip list panel of the custom folder screen: row numbers, chip names,
 * chip icons, selection slots and the surrounding tile strips. */
void draw_cust_folder_slots(SubMenu *folder, u32 *icon_vram) {
    SubMenu *menu = draw_bcd_rows(list_position(folder), (u16 *)byte_2017A00, folder);

    draw_tile_strip_3_wide(panel_column(menu, NAME_STRIP_COLUMN_battle_drawCustFolderSlots_8125D10), PANEL_TOP_ROW,
                           A_byte_2017A00, NAME_STRIP_COUNT);

    draw_chip_name_tiles(list_position(menu), (ChipNameListEntry *)unk_201DC20, (u16 *)byte_2017A00, CHIP_NAME_PALETTE,
                         CHIP_NAME_ALT_PALETTE, CHIP_NAME_LAYOUT_battle_drawCustFolderSlots_8125D10);

    draw_tile_strip_block(panel_column(menu, WIDE_STRIP_COLUMN), PANEL_TOP_ROW, (u16 *)byte_2017A00, WIDE_STRIP_HEIGHT,
                          menu);

    run_chip_row(list_position(menu), (Rec_run_chip_row_r5 *)unk_201DC20, (Rec_run_chip_row_r2 *)byte_2017A00,
                 byte_81249A4, icon_vram);

    draw_tile_region_2x14(panel_column(menu, ICON_REGION_COLUMN_battle_drawCustFolderSlots_8125D10), PANEL_TOP_ROW,
                          A_byte_2017A00);

    fill_chip_slots(list_position(menu), (ChipListEntry *)unk_201DC20, (SelectionSlot *)byte_2017A00);

    copy_tile_patch_block2(panel_column(menu, PATCH_BLOCK_COLUMN), PANEL_TOP_ROW, A_byte_2017A00);
}

/* 08125D10: push {r4-r7,lr} ... pop {r4-r7,pc} */
Next battle_drawCustFolderSlots_8125D10(void) {
    /* register form: the original's pop restores r4-r7 and lr saved on entry */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;

    draw_cust_folder_slots(G(SubMenu, saved_r5), G(u32, CHIP_ICON_VRAM_battle_drawCustFolderSlots_8125D10));

    /* register form: restore the entry values the original pops */
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── submenu_redrawFolderScreen ── */
SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_r7);
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count);
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout);
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu);
void run_chip_row(u32 r0_in, Rec_run_chip_row_r5 *r1_in, Rec_run_chip_row_r2 *r2_in, u32 *r3_in, u32 *r4_in);
u32 copy_tile_patch_block2(u32 j, u32 i, u32 tile_ids);

enum {
    OPERATION_NONE = 0,
    OPERATION_REDRAW_NUMBERED = 0x27, /* layout with a row-number column */

    FRAME_TIMER_ORIGIN = 0x83, /* FrameTimer value at which the layout starts at column 0 */
    NUMBERED_COLUMN_SHIFT = 3, /* extra columns taken by the row numbers */
    NUMBER_STRIP_COLUMN = 1,
    NAME_STRIP_COLUMN = 3,
    ICON_COLUMN = 1,
    SLOT_COLUMN = 11,
    LIST_TOP_ROW = 4,

    NUMBER_STRIP_COUNT_submenu_redrawFolderScreen = 7, /* one per listed chip */
    NAME_STRIP_HEIGHT_submenu_redrawFolderScreen = 14,

    NAME_COLOR_NORMAL = 10,
    NAME_COLOR_ALT = 11,
    NAME_LAYOUT_NUMBERED = 0x70,
    NAME_LAYOUT_PLAIN = 0x71,

    CHIP_ICON_VRAM_submenu_redrawFolderScreen = 0x06007000 /* where the chip icon graphics are loaded */
};

void draw_tile_region_2x14(u32 j, u32 i, u32 tile_ids);
/* generated wrapper: bg_drawTileRegion2x14_8126484 calls its typed function draw_tile_region_2x14 directly (C values, no guest registers) */
static inline void call_bg_drawTileRegion2x14_8126484_submenu_redrawFolderScreen(u32 j, u32 i, u32 tile_ids) {
    draw_tile_region_2x14(j, i, tile_ids);
}

void fill_chip_slots(u32 chipIndex, ChipListEntry *baseAddr, SelectionSlot *slotAddr);
/* generated wrapper: packSelectionSlots_8126494 calls its typed function fill_chip_slots directly (C values, no guest registers) */
static inline void call_packSelectionSlots_8126494_submenu_redrawFolderScreen(u32 chipIndex, ChipListEntry *baseAddr,
                                                                              u32 slotAddr) {
    fill_chip_slots(chipIndex, baseAddr, G(SelectionSlot, slotAddr));
}

/* Redraw the chip-folder select screen for the pending operation.
 * Returns what the last tile copy leaves behind, or `unchanged` if nothing is drawn. */
u32 redraw_folder_screen(SubMenu *menu, u32 *icon_vram, u32 unchanged) {
    u16 *tileBuffer = (u16 *)byte_2017A00;
    ChipListEntry *chipList = (ChipListEntry *)dword_201E420;
    u32 mode = menu->PendingOperation;

    if (mode == OPERATION_NONE) {
        return unchanged;
    }

    /* The numbered layout reserves extra columns for row numbers. */
    bool numbered = mode == OPERATION_REDRAW_NUMBERED;
    u32 columnOffset = numbered ? NUMBERED_COLUMN_SHIFT : 0;
    u32 nameLayout = numbered ? NAME_LAYOUT_NUMBERED : NAME_LAYOUT_PLAIN;

    if (numbered) {
        menu = draw_bcd_rows(menu->CursorAPrev, tileBuffer, menu);
        draw_tile_strip_3_wide(menu->FrameTimer - FRAME_TIMER_ORIGIN + NUMBER_STRIP_COLUMN, LIST_TOP_ROW,
                               (uintptr_t)tileBuffer, NUMBER_STRIP_COUNT_submenu_redrawFolderScreen);
    }

    /* Draw the chip names. */
    draw_chip_name_tiles(menu->CursorAPrev, (ChipNameListEntry *)chipList, tileBuffer, NAME_COLOR_NORMAL,
                         NAME_COLOR_ALT, nameLayout);
    draw_tile_strip_block(menu->FrameTimer - FRAME_TIMER_ORIGIN + NAME_STRIP_COLUMN + columnOffset, LIST_TOP_ROW,
                          tileBuffer, NAME_STRIP_HEIGHT_submenu_redrawFolderScreen, menu);

    /* Load and draw the chip icons. */
    run_chip_row(menu->CursorAPrev, (Rec_run_chip_row_r5 *)dword_201E420, (Rec_run_chip_row_r2 *)tileBuffer,
                 byte_81249DC, icon_vram);
    call_bg_drawTileRegion2x14_8126484_submenu_redrawFolderScreen(
        menu->FrameTimer - FRAME_TIMER_ORIGIN + ICON_COLUMN + columnOffset, LIST_TOP_ROW, (uintptr_t)tileBuffer);

    /* Draw the selection slots beside the chip names. */
    call_packSelectionSlots_8126494_submenu_redrawFolderScreen(menu->CursorAPrev, chipList, (uintptr_t)tileBuffer);
    return copy_tile_patch_block2(menu->FrameTimer - FRAME_TIMER_ORIGIN + SLOT_COLUMN + columnOffset, LIST_TOP_ROW,
                                  (uintptr_t)tileBuffer);
}

Next submenu_redrawFolderScreen(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    redraw_folder_screen(G(SubMenu, R5), G(u32, CHIP_ICON_VRAM_submenu_redrawFolderScreen), R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── bg_drawArenaTiles_8125E78 ── */
/* Redraw the chip-list screen into BG tile block 2. */
enum {
    LAYOUT_HIDDEN = 0,       /* nothing to draw */
    LAYOUT_WITH_NUMBERS = 5, /* layout that also shows the row numbers */
    NUMBER_COLUMNS = 3,      /* extra columns taken by the row numbers */

    SCROLL_ORIGIN = 0x71, /* scroll position that puts the list at column 0 */
    LIST_TOP_ROW_bg_drawArenaTiles_8125E78 = 4,
    NUMBER_STRIP_COLUMN_bg_drawArenaTiles_8125E78 = 1,
    NAME_STRIP_COLUMN_bg_drawArenaTiles_8125E78 = 3,
    ICON_REGION_COLUMN = 1,
    SLOT_PATCH_COLUMN = 11,

    NUMBER_STRIP_TILE_COUNT_bg_drawArenaTiles_8125E78 = 5,
    NAME_STRIP_HEIGHT_bg_drawArenaTiles_8125E78 = 10,
    NAME_NORMAL_PALETTE = 10,
    NAME_ALT_PALETTE = 11,
    /* chip name layout: the high nibble is the number of names */
    NAME_LAYOUT_PLAIN_bg_drawArenaTiles_8125E78 = 0x71,
    NAME_LAYOUT_WITH_NUMBERS = 0x70,

    CHIP_ICON_VRAM_bg_drawArenaTiles_8125E78 = 0x06007400 /* VRAM destination of the chip icons */
};

SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_r7);
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count);
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout);
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu);
void run_chip_row(u32 r0_in, Rec_run_chip_row_r5 *r1_in, Rec_run_chip_row_r2 *r2_in, u32 *r3_in, u32 *r4_in);
void draw_tile_region_2x14(u32 j, u32 i, u32 tile_ids);
void fill_chip_slots(u32 chipIndex, ChipListEntry *baseAddr, SelectionSlot *slotAddr);
u32 copy_tile_patch_block2(u32 j, u32 i, u32 tile_ids);

void draw_arena_tiles(SubMenu *arena, u32 *iconVram) {
    const u32 tiles = A_byte_2017A00;
    u32 mode = arena->HistoryCursor;

    if (mode == LAYOUT_HIDDEN) {
        return;
    }

    bool showNumbers = mode == LAYOUT_WITH_NUMBERS;
    u32 columnOffset = showNumbers ? NUMBER_COLUMNS : 0;
    u32 nameLayout = showNumbers ? NAME_LAYOUT_WITH_NUMBERS : NAME_LAYOUT_PLAIN_bg_drawArenaTiles_8125E78;

    if (showNumbers) {
        draw_bcd_rows(arena->PieceY, (u16 *)byte_2017A00, arena);
        draw_tile_strip_3_wide(arena->FrameTimer - SCROLL_ORIGIN + NUMBER_STRIP_COLUMN_bg_drawArenaTiles_8125E78,
                               LIST_TOP_ROW_bg_drawArenaTiles_8125E78, tiles,
                               NUMBER_STRIP_TILE_COUNT_bg_drawArenaTiles_8125E78);
    }

    /* Draw the chip names. */
    draw_chip_name_tiles(arena->PieceY, (ChipNameListEntry *)dword_201EC20, (u16 *)byte_2017A00, NAME_NORMAL_PALETTE,
                         NAME_ALT_PALETTE, nameLayout);
    draw_tile_strip_block(arena->FrameTimer - SCROLL_ORIGIN + NAME_STRIP_COLUMN_bg_drawArenaTiles_8125E78 +
                              columnOffset,
                          LIST_TOP_ROW_bg_drawArenaTiles_8125E78, (u16 *)byte_2017A00,
                          NAME_STRIP_HEIGHT_bg_drawArenaTiles_8125E78, arena);

    /* Load the chip icons and draw their two-column region. */
    run_chip_row(arena->PieceY, (Rec_run_chip_row_r5 *)dword_201EC20, (Rec_run_chip_row_r2 *)byte_2017A00, byte_8124A14,
                 iconVram);
    draw_tile_region_2x14(arena->FrameTimer - SCROLL_ORIGIN + ICON_REGION_COLUMN + columnOffset,
                          LIST_TOP_ROW_bg_drawArenaTiles_8125E78, tiles);

    /* Draw the selection slots beside the chip names. */
    fill_chip_slots(arena->PieceY, (ChipListEntry *)dword_201EC20, (SelectionSlot *)byte_2017A00);
    copy_tile_patch_block2(arena->FrameTimer - SCROLL_ORIGIN + SLOT_PATCH_COLUMN + columnOffset,
                           LIST_TOP_ROW_bg_drawArenaTiles_8125E78, tiles);
}

Next bg_drawArenaTiles_8125E78(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    /* the adapter supplies the fixed VRAM destination as a pointer */
    draw_arena_tiles(G(SubMenu, R5), G(u32, CHIP_ICON_VRAM_bg_drawArenaTiles_8125E78));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_redrawChipSelectScrollColumn ── */
SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_r7);
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count);
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout);
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu);
void run_chip_row(u32 start_index, Rec_run_chip_row_r5 *chip_list, Rec_run_chip_row_r2 *entries_addr,
                  u32 *entry_template, u32 *icon_buffer);
void draw_tile_region_2x14(u32 j, u32 i, u32 tile_ids);
void fill_chip_slots(u32 chipIndex, ChipListEntry *baseAddr, SelectionSlot *slotAddr);
u32 copy_tile_patch_block2(u32 j, u32 i, u32 tile_ids);

/* battle_redrawChipSelectScrollColumn: 08125F5C-08126030
 * Redraws one column of the chip-select list from the menu's scroll state.
 * Mode 0 means idle; mode 0xF selects the special layout. */

enum {
    SCROLL_MODE_SPECIAL = 0xF,
    SCROLL_TILE_BIAS = 0x5F, /* subtracted from the frame timer to get the tile column */
    COLUMN_TOP_ROW = 4,      /* tile row where every strip starts */
    LEFT_STRIP_TILE_COUNT = 7,
    NAME_BLOCK_HEIGHT = 0xE,
    CHIP_NAME_COLOR = 0xA,
    CHIP_NAME_ALT_COLOR_battle_redrawChipSelectScrollColumn = 0xB,
    CHIP_NAME_LAYOUT_battle_redrawChipSelectScrollColumn = 0x71,

    /* strip columns, relative to the scroll tile origin */
    SPECIAL_LEFT_STRIP_COLUMN = 1,
    SPECIAL_NAME_BLOCK_COLUMN = 6,
    SPECIAL_MIDDLE_STRIP_COLUMN = 4,
    SPECIAL_PATCH_COLUMN = 0xE,
    NORMAL_NAME_BLOCK_COLUMN = 3,
    NORMAL_MIDDLE_STRIP_COLUMN = 1,
    NORMAL_PATCH_COLUMN = 0xB
};

/* VRAM destination of the chip icon tiles. */

/* Re-read from guest memory at each use, as the original does. */
static u32 scroll_row(SubMenu *scroll) {
    return scroll->Unk_36;
}

static u32 scroll_tile_origin(SubMenu *scroll) {
    return scroll->FrameTimer - SCROLL_TILE_BIAS;
}

static void draw_chip_names(SubMenu *scroll) {
    draw_chip_name_tiles(scroll_row(scroll), (ChipNameListEntry *)dword_201F420, (u16 *)byte_2017A00, CHIP_NAME_COLOR,
                         CHIP_NAME_ALT_COLOR_battle_redrawChipSelectScrollColumn,
                         CHIP_NAME_LAYOUT_battle_redrawChipSelectScrollColumn);
}

static void load_chip_icons(SubMenu *scroll) {
    run_chip_row(scroll_row(scroll), dword_201F420, (Rec_run_chip_row_r2 *)byte_2017A00, byte_8124A4C,
                 chip_select_column_icons);
}

static void fill_selection_slots(SubMenu *scroll) {
    fill_chip_slots(scroll_row(scroll), (ChipListEntry *)dword_201F420, (SelectionSlot *)byte_2017A00);
}

/* Column layout used when the scroll mode is 0xF. */
static void draw_special_column(SubMenu *scroll) {
    draw_bcd_rows(scroll_row(scroll), (u16 *)byte_2017A00, scroll);
    draw_tile_strip_3_wide(scroll_tile_origin(scroll) + SPECIAL_LEFT_STRIP_COLUMN, COLUMN_TOP_ROW, A_byte_2017A00,
                           LEFT_STRIP_TILE_COUNT);
    draw_chip_names(scroll);
    draw_tile_strip_block(scroll_tile_origin(scroll) + SPECIAL_NAME_BLOCK_COLUMN, COLUMN_TOP_ROW, (u16 *)byte_2017A00,
                          NAME_BLOCK_HEIGHT, scroll);
    load_chip_icons(scroll);
    draw_tile_region_2x14(scroll_tile_origin(scroll) + SPECIAL_MIDDLE_STRIP_COLUMN, COLUMN_TOP_ROW, A_byte_2017A00);
    fill_selection_slots(scroll);
    copy_tile_patch_block2(scroll_tile_origin(scroll) + SPECIAL_PATCH_COLUMN, COLUMN_TOP_ROW, A_byte_2017A00);
}

/* Column layout for any other nonzero mode. */
static void draw_normal_column(SubMenu *scroll) {
    draw_chip_names(scroll);
    draw_tile_strip_block(scroll_tile_origin(scroll) + NORMAL_NAME_BLOCK_COLUMN, COLUMN_TOP_ROW, (u16 *)byte_2017A00,
                          NAME_BLOCK_HEIGHT, scroll);
    load_chip_icons(scroll);
    draw_tile_region_2x14(scroll_tile_origin(scroll) + NORMAL_MIDDLE_STRIP_COLUMN, COLUMN_TOP_ROW, A_byte_2017A00);
    fill_selection_slots(scroll);
    copy_tile_patch_block2(scroll_tile_origin(scroll) + NORMAL_PATCH_COLUMN, COLUMN_TOP_ROW, A_byte_2017A00);
}

void redraw_chip_select_scroll_column(SubMenu *scroll) {
    u32 mode = scroll->AltFlag;
    if (mode == 0) {
        return;
    }
    if (mode == SCROLL_MODE_SPECIAL) {
        draw_special_column(scroll);
    } else {
        draw_normal_column(scroll);
    }
}

Next battle_redrawChipSelectScrollColumn(void) {
    /* The original pushes and pops r4-r7, so the callees' register use must not leak out. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    redraw_chip_select_scroll_column(G(SubMenu, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectScreen ── */
/*
 * battle_drawChipSelectScreen: Redraws the battle chip-selection screen (slot frame, chip icons, packed slot
 * data) in one of two layouts depending on a mode field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08126030-08126114
 * THUMB, bn6f asm33.s:6218). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawChipSelectScreen_typed) */
static Next L_battle_drawChipSelectScreen(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 08126030: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08126032: mov r7, r5 */
    r7 = r5;
    /* 08126034: ldr r0, [r7,#0x64] */
    r0 = LD32(r7 + 0x64);
    /* 08126036: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08126100;
    }
    /* 08126038: beq locret_8126100 */
    /* 0812603A: cmp r0, #0xf */
    nz = SUBS(r0, 0xF);
    /* 0812603C: bne loc_81260AC */
    if (COND_NE) {
        goto L_081260AC;
    }
    /* 0812603E: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126040: ldr r1, off_8126104 // =byte_2017A00 */
    r1 = A_byte_2017A00;
    /* 08126042: bl battle_drawBcdRowNumbers_81261FC */
    {
        R0 = r0;
        R1 = r1;
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x8126046 | 1u;
        CALL_LEAF(battle_drawBcdRowNumbers_81261FC, 0x8126046);
        SYNC_CHECK(0x8126046, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x8126046);
    }
    /* 08126046: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 08126048: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 0812604A: add r0, #1 */
    r0 = r0 + 1;
    /* 0812604C: mov r1, #4 */
    r1 = 4;
    /* 0812604E: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 08126050: mov r3, #7 */
    r3 = 7;
    /* 08126052: bl bg_drawTileStrip3Wide */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126056 | 1u;
        CALL_LEAF(bg_drawTileStrip3Wide, 0x8126056);
        SYNC_CHECK(0x8126056, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8126056);
    }
    /* 08126056: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126058: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 0812605A: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 0812605C: mov r3, #0xa */
    r3 = 0xA;
    /* 0812605E: mov r4, #0xb */
    r4 = 0xB;
    /* 08126060: mov r5, #0x71 */
    r5 = 0x71;
    /* 08126062: bl submenu_drawChipNameTiles */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        SYNC_SNAP(R6, R7) LR = (u32)0x8126066 | 1u;
        CALL_LEAF(submenu_drawChipNameTiles, 0x8126066);
        SYNC_CHECK(0x8126066, R6, R7);
        lr = LR;
        RET_ASSERT(0x8126066);
    }
    /* 08126066: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 08126068: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 0812606A: add r0, #6 */
    r0 = r0 + 6;
    /* 0812606C: mov r1, #4 */
    r1 = 4;
    /* 0812606E: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 08126070: mov r3, #0xe */
    r3 = 0xE;
    /* 08126072: bl bg_drawTileStripTileBlock2_8126404 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126076 | 1u;
        CALL_LEAF(bg_drawTileStripTileBlock2_8126404, 0x8126076);
        SYNC_CHECK(0x8126076, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8126076);
    }
    /* 08126076: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126078: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 0812607A: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 0812607C: ldr r3, off_8126110 // =byte_8124A4C */
    r3 = A_byte_8124A4C;
    /* 0812607E: ldr r4, dword_812610C // =0x6007800 */
    r4 = 0x6007800;
    /* 08126080: bl battle_loadChipIconSprites_8126430 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8126084 | 1u;
        CALL_LEAF(battle_loadChipIconSprites_8126430, 0x8126084);
        SYNC_CHECK(0x8126084, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8126084);
    }
    /* 08126084: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 08126086: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 08126088: add r0, #4 */
    r0 = r0 + 4;
    /* 0812608A: mov r1, #4 */
    r1 = 4;
    /* 0812608C: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 0812608E: bl bg_drawTileRegion2x14_8126484 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126092 | 1u;
        CALL_LEAF(bg_drawTileRegion2x14_8126484, 0x8126092);
        SYNC_CHECK(0x8126092, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8126092);
    }
    /* 08126092: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126094: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 08126096: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 08126098: bl packSelectionSlots_8126494 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x812609C | 1u;
        CALL_LEAF(packSelectionSlots_8126494, 0x812609C);
        SYNC_CHECK(0x812609C, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x812609C);
    }
    /* 0812609C: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 0812609E: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260A0: add r0, #0xe */
    r0 = r0 + 0xE;
    /* 081260A2: mov r1, #4 */
    r1 = 4;
    /* 081260A4: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260A6: bl bg_copyTilePatchBlock2_81264E4 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81260AA | 1u;
        CALL_LEAF(bg_copyTilePatchBlock2_81264E4, 0x81260AA);
        SYNC_CHECK(0x81260AA, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x81260AA);
    }
    /* 081260AA: b locret_8126100 */
    goto L_08126100;
L_081260AC:;
    /* 081260AC: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 081260AE: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 081260B0: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260B2: mov r3, #0xa */
    r3 = 0xA;
    /* 081260B4: mov r4, #0xb */
    r4 = 0xB;
    /* 081260B6: mov r5, #0x71 */
    r5 = 0x71;
    /* 081260B8: bl submenu_drawChipNameTiles */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R7 = r7;
        SYNC_SNAP(R6) LR = (u32)0x81260BC | 1u;
        CALL_LEAF(submenu_drawChipNameTiles, 0x81260BC);
        SYNC_CHECK(0x81260BC, R6);
        lr = LR;
        RET_ASSERT(0x81260BC);
    }
    /* 081260BC: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 081260BE: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260C0: add r0, #3 */
    r0 = r0 + 3;
    /* 081260C2: mov r1, #4 */
    r1 = 4;
    /* 081260C4: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260C6: mov r3, #0xe */
    r3 = 0xE;
    /* 081260C8: bl bg_drawTileStripTileBlock2_8126404 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81260CC | 1u;
        CALL_LEAF(bg_drawTileStripTileBlock2_8126404, 0x81260CC);
        SYNC_CHECK(0x81260CC, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x81260CC);
    }
    /* 081260CC: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 081260CE: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 081260D0: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260D2: ldr r3, off_8126110 // =byte_8124A4C */
    r3 = A_byte_8124A4C;
    /* 081260D4: ldr r4, dword_812610C // =0x6007800 */
    r4 = 0x6007800;
    /* 081260D6: bl battle_loadChipIconSprites_8126430 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x81260DA | 1u;
        CALL_LEAF(battle_loadChipIconSprites_8126430, 0x81260DA);
        SYNC_CHECK(0x81260DA, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x81260DA);
    }
    /* 081260DA: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 081260DC: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260DE: add r0, #1 */
    r0 = r0 + 1;
    /* 081260E0: mov r1, #4 */
    r1 = 4;
    /* 081260E2: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260E4: bl bg_drawTileRegion2x14_8126484 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81260E8 | 1u;
        CALL_LEAF(bg_drawTileRegion2x14_8126484, 0x81260E8);
        SYNC_CHECK(0x81260E8, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x81260E8);
    }
    /* 081260E8: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 081260EA: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 081260EC: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260EE: bl packSelectionSlots_8126494 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x81260F2 | 1u;
        CALL_LEAF(packSelectionSlots_8126494, 0x81260F2);
        SYNC_CHECK(0x81260F2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x81260F2);
    }
    /* 081260F2: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 081260F4: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260F6: add r0, #0xb */
    r0 = r0 + 0xB;
    /* 081260F8: mov r1, #4 */
    r1 = 4;
    /* 081260FA: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260FC: bl bg_copyTilePatchBlock2_81264E4 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126100 | 1u;
        CALL_LEAF(bg_copyTilePatchBlock2_81264E4, 0x8126100);
        SYNC_CHECK(0x8126100, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8126100);
    }
L_08126100:;
    /* 08126100: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_drawChipSelectScreen_typed(u32 screen_work_struct) {
    R5 = screen_work_struct;
    u32 return_address = LR;
    run(L_battle_drawChipSelectScreen);
    LR = return_address;
}

/*
 * battle_drawChipSelectScreen(r5 = screen_work_struct) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_drawChipSelectScreen(void) {
    battle_drawChipSelectScreen_typed(R5);
    return DONE;
}

/* ── battle_drawChipSlotStripsTick_8126114 ── */
SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_r7);
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count);
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout);
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu);

enum {
    STATE_SHOW_NUMBER = 0x1D, /* spawn state that also shows the row numbers */
    STRIP_ROW_battle_drawChipSlotStripsTick_8126114 = 4,
    NUMBER_STRIP_COUNT = 7,
    NAME_STRIP_HEIGHT_battle_drawChipSlotStripsTick_8126114 = 0xE,
    NUMBER_COLUMN_BIAS = 0x4C,        /* frame timer value at number column 0 */
    NAME_COLUMN_BIAS = 0x4B,          /* frame timer value at name column 0 */
    NUMBERED_NAME_COLUMN_BIAS = 0x47, /* same, with the name placed after the number */
    CHIP_NAME_NORMAL_COLOR = 0xA,
    CHIP_NAME_ALT_COLOR = 0xB,
    CHIP_NAME_LAYOUT = 0x71
};

/* Redraw the chip slot tile strips for this frame; nothing is drawn while the spawn state is 0.
 * Returns what the last strip blit returns, or the value passed in when nothing is drawn. */
u32 draw_chip_slot_strips(SubMenu *slot, u32 unchanged_result) {
    u32 state = slot->SpawnState;
    if (state == 0) {
        return unchanged_result;
    }

    bool show_number = state == STATE_SHOW_NUMBER;
    if (show_number) {
        slot = draw_bcd_rows(slot->Unk_40, (u16 *)byte_2017A00, slot);

        u32 number_x = slot->FrameTimer - NUMBER_COLUMN_BIAS;
        draw_tile_strip_3_wide(number_x, STRIP_ROW_battle_drawChipSlotStripsTick_8126114, A_byte_2017A00,
                               NUMBER_STRIP_COUNT);
    }

    draw_chip_name_tiles(slot->Unk_40, (ChipNameListEntry *)dword_201FC20, (u16 *)byte_2017A00, CHIP_NAME_NORMAL_COLOR,
                         CHIP_NAME_ALT_COLOR, CHIP_NAME_LAYOUT);

    u32 name_x = slot->FrameTimer - (show_number ? NUMBERED_NAME_COLUMN_BIAS : NAME_COLUMN_BIAS);
    return draw_tile_strip_block(name_x, STRIP_ROW_battle_drawChipSlotStripsTick_8126114, (u16 *)byte_2017A00,
                                 NAME_STRIP_HEIGHT_battle_drawChipSlotStripsTick_8126114, slot);
}

Next battle_drawChipSlotStripsTick_8126114(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chip_slot_strips(G(SubMenu, R5), R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSlotStripsAltTick_8126184 ── */
SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_r7);
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count);
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout);
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu);

enum {
    NUMBER_TICK = 0x1D, /* tick on which the row numbers are drawn too */
    STRIP_ROW = 4,
    NUMBER_STRIP_COL_OFFSET = 0x5E,
    NUMBER_STRIP_TILE_COUNT = 7,
    NAME_NORMAL_COLOR = 0xA,
    NAME_ALT_COLOR = 0xB,
    NAME_TILE_LAYOUT = 0x71,
    NAME_COL_OFFSET_WITH_NUMBER = 0x59,
    NAME_COL_OFFSET_ALONE = 0x5D,
    NAME_STRIP_HEIGHT = 0xE
};

/* Redraw the second set of chip slot strips. */
void draw_chip_slot_strips_alt_tick(SubMenu *slot) {
    u32 tick = slot->SpawnState;
    if (tick == 0) {
        return;
    }

    /* On the number tick, draw the row numbers before the chip name. */
    bool showNumber = tick == NUMBER_TICK;
    if (showNumber) {
        slot = draw_bcd_rows(slot->Unk_40, (u16 *)byte_2017A00, slot);
        draw_tile_strip_3_wide(slot->FrameTimer - NUMBER_STRIP_COL_OFFSET, STRIP_ROW, A_byte_2017A00,
                               NUMBER_STRIP_TILE_COUNT);
    }

    draw_chip_name_tiles(slot->Unk_40, (ChipNameListEntry *)dword_201FC20, (u16 *)byte_2017A00, NAME_NORMAL_COLOR,
                         NAME_ALT_COLOR, NAME_TILE_LAYOUT);

    /* Leave room for the number when it is visible. */
    u32 nameX = slot->FrameTimer - (showNumber ? NAME_COL_OFFSET_WITH_NUMBER : NAME_COL_OFFSET_ALONE);
    draw_tile_strip_block(nameX, STRIP_ROW, (u16 *)byte_2017A00, NAME_STRIP_HEIGHT, slot);
}

Next battle_drawChipSlotStripsAltTick_8126184(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    draw_chip_slot_strips_alt_tick(G(SubMenu, R5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_drawBcdRowNumbers_81261FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyHalfwords calls its typed function copy_halfwords_CopyHalfwords directly (C values, no guest registers) */
static inline void call_CopyHalfwords_sub_81261FC(u32 src, u32 dest, u32 size) {
    copy_halfwords_CopyHalfwords(src, dest, size);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

/* battle_drawBcdRowNumbers_81261FC: 081261FC-0812625C THUMB, bn6f asm33.s:6357 */

enum {
    TILE_TABLE_HALFWORDS = 0x54, /* length of the tile table copied to the destination */
    NUMBER_ROW_COUNT = 7,
    DIGIT_TILE_BASE = 0xA202, /* map entry of the first tile of digit 0 */
    TILES_PER_DIGIT = 2,
    BCD_DIGIT_BITS = 4,
    BCD_DIGIT_MASK = 0xF,
    TOP_DIGIT_SHIFT = 8,   /* hundreds digit of the BCD value */
    SECOND_TILE_ENTRY = 3, /* map entries from a digit's first tile to its second */
    ROW_GAP_ENTRIES = 3    /* map entries skipped after a row's last digit */
};

/* Copies the tile table to dest, then draws seven rows. Row i shows the BCD form
 * of start_value + i + 1 as three digits, with leading zeros blanked. Each digit
 * writes one tile at its map entry and the next tile three entries further on.
 * The menu pointer is handed back unchanged. */
SubMenu *draw_bcd_rows(u32 start_value, u16 *dest, SubMenu *saved_menu) {
    call_CopyHalfwords_sub_81261FC(A_byte_8124950, (uintptr_t)dest, TILE_TABLE_HALFWORDS);

    /* The destination is a number in the interface shared with the callers. */
    u16 *map_entry = dest;

    for (u32 row = 0; row < NUMBER_ROW_COUNT; row++) {
        u32 bcd = call_memory_bcdConvert(start_value + row + 1);
        bool started = 0; /* set once the first nonzero digit is seen */

        /* Digits from high to low. */
        for (s32 shift = TOP_DIGIT_SHIFT; shift >= 0; shift -= BCD_DIGIT_BITS) {
            u32 digit = (bcd >> shift) & BCD_DIGIT_MASK;

            /* Blank leading zeros; the last digit of an all-zero row is blank too. */
            if (started || digit != 0) {
                started = 1;
                map_entry[0] = DIGIT_TILE_BASE + digit * TILES_PER_DIGIT;
                map_entry[SECOND_TILE_ENTRY] = DIGIT_TILE_BASE + digit * TILES_PER_DIGIT + 1;
            }
            map_entry++;
        }
        map_entry += ROW_GAP_ENTRIES;
    }

    return saved_menu;
}

/* battle_drawBcdRowNumbers_81261FC(r0 = start value, r1 = destination) -> r7 (unchanged) */
Next battle_drawBcdRowNumbers_81261FC(void) {
    R7 = (u32)(uintptr_t)draw_bcd_rows(R0, G(u16, R1), G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── bg_drawTileStrip3Wide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_bg_drawTileStrip3Wide(u32 start_col, u32 start_row, u32 block_index,
                                                                  u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    STRIP_TILE_BLOCK = 2,  /* 32x32 BG tile block the strip is copied into */
    STRIP_WIDTH_TILES = 3, /* strip width in tiles */
};

/* bg_drawTileStrip3Wide: 0812625C-0812626C THUMB, bn6f asm33.s:6417
 * Copies a 3-tile-wide strip of tile ids into 32x32 tile block 2 at (start_x, start_y).
 * The count argument is in tiles and is doubled to a byte size, since each
 * tile id is a u16. */
void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count) {
    u32 strip_bytes = count << 1;
    call_CopyBackgroundTiles_bg_drawTileStrip3Wide(start_x, start_y, STRIP_TILE_BLOCK, tile_ids, STRIP_WIDTH_TILES,
                                                   strip_bytes);
}

/* bg_drawTileStrip3Wide(r0 = start_x, r1 = start_y, r2 = tile_ids, r3 = count) -> r7 preserved.
 * register form: the generated wrapper leaves r4 and r5 set to its own arguments,
 * but the original restores the caller's r4 and r5 from its stack frame, so they
 * are saved here and written back after the call. */
Next bg_drawTileStrip3Wide(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    draw_tile_strip_3_wide(R0, R1, R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_drawChipNameTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Encryption80070eResult encryption_80070e6_compare(u32 index);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index);
    return result.flags == 0;
}

u32 decode_char_tiles8(const u8 *text, u16 *first_tiles, u16 *second_tiles, u32 base_tile);

/* One entry of a submenu chip list; layout as this function uses it */
typedef struct {
    u16 ChipId;
    u8 ColorState; /* above 1 selects the alternate colour */
    u8 unk_03;
} DrawChipNameEntry;

enum {
    CHIP_NAME_STYLE_BASE = 0x200,  /* tile style: colour bank in bits 12+, plus this base */
    LAYOUT_BLANK_EMPTY_MASK = 0xF, /* part of the layout that leaves empty entries blank */
    TILE_ROW_ENTRIES = 8,          /* tile-map entries in one 8-wide strip */
    PLACEHOLDER_NAME_ID = 4        /* placeholder name in the fallback text table (off_81263C4) */
};

/* Zero 16 bytes of tile data */
static void clear_tile_row(Rec_clear_tile_row_dest *dest) {
    dest->unk_00 = 0;
    dest->unk_04 = 0;
    dest->unk_08 = 0;
    dest->unk_0C = 0;
}

/* A chip id failed the check: flag it in the submenu state and wipe some of its fields */
static void reset_submenu_on_bad_chip(void) {
    SubMenu *submenu = eToolkit.SubmenuPtr;

    submenu->TileFlags |= 1;

    submenu->SpriteSource = 0;
    submenu->PendingOperation = 0;
    submenu->HistoryCursor = 0;
    submenu->AltFlag = 0;
    submenu->SpawnState = 0;

    submenu->TileAttr12 = 0;
    submenu->SavedIndex = 0;
    submenu->CursorBPrev = 0;
    submenu->PageScroll = 0;
    submenu->TileIndexHigh = 0;
}

/* Draw the names of a run of chips in a submenu list as 8-pixel text tiles.
 * layout: low 4 bits = leave empty entries blank, the rest = number of rows. */
void draw_chip_name_tiles(u32 first_index, ChipNameListEntry *chip_list, u16 *tiles, u32 normal_color, u32 alt_color,
                          u32 layout) {
    s32 row_count = layout >> 4;
    u32 blank_empty_rows = layout & LAYOUT_BLANK_EMPTY_MASK;
    u32 normal_style = (normal_color << 12) | CHIP_NAME_STYLE_BASE;
    u32 alt_style = (alt_color << 12) | CHIP_NAME_STYLE_BASE;

    const DrawChipNameEntry *entry = (const DrawChipNameEntry *)chip_list + first_index;
    u16 *upper_tiles = tiles;
    u16 *lower_tiles = tiles + TILE_ROW_ENTRIES;
    s32 row = 0;

    do {
        u32 style = normal_style;
        /* The name tables hold the addresses of text archives */
        const u16 *const *name_table = (const u16 *const *)TextScriptChipNamesPtrs;
        u32 name_id = entry->ChipId;

        if (name_id == 0 && blank_empty_rows != 0) {
            clear_tile_row((Rec_clear_tile_row_dest *)upper_tiles);
            clear_tile_row((Rec_clear_tile_row_dest *)lower_tiles);
            upper_tiles += TILE_ROW_ENTRIES;
            lower_tiles += TILE_ROW_ENTRIES;
        } else {
            bool use_placeholder = true;

            if (name_id != 0) {
                /* Z clear means the chip id did not pass the check */
                if (!call_encryption_80070e6(name_id)) {
                    reset_submenu_on_bad_chip();
                } else {
                    use_placeholder = false;
                    if (entry->ColorState > 1) {
                        style = alt_style;
                    }
                }
            }
            if (use_placeholder) {
                name_table = (const u16 *const *)off_81263C4;
                name_id = PLACEHOLDER_NAME_ID;
            }

            /* The high byte picks a text archive, the low byte a string in it */
            const u16 *archive = name_table[(name_id >> 8)];
            const u8 *name = (const u8 *)archive + archive[(name_id & 0xFF)];

            /* Both strips advance by the number of entries decoded */
            u32 entries = decode_char_tiles8(name, upper_tiles, lower_tiles, style);
            upper_tiles += entries;
            lower_tiles += entries;
        }

        entry++;
        upper_tiles += TILE_ROW_ENTRIES;
        lower_tiles += TILE_ROW_ENTRIES;
        row++;
    } while (row < row_count);
}

/* submenu_drawChipNameTiles(r0 = first index, r1 = chip list, r2 = tile buffer,
 *                           r3 = colour, r4 = alternate colour, r5 = layout, r10 = toolkit)
 * r4-r6 are preserved for the caller, but the callees change them, so restore them. */
Next submenu_drawChipNameTiles(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    draw_chip_name_tiles(R0, G(ChipNameListEntry, R1), G(u16, R2), R3, R4, R5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── text_renderChipNameEntries ── */
/*
 * text_renderChipNameEntries: Renders up to 5 chip-name strings from a list of chip-code entries into tilemap
 * buffers, zero-filling empty slots.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08126334-081263D0 THUMB, bn6f asm33.s:6639). Contract: inputs r0 r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is text_renderChipNameEntries_typed) */
static Next L_text_renderChipNameEntries(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        R8 = r8;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r8 = R8;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR;
    /* 08126334: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08126336: mov r7, r8 */
    r7 = r8;
    /* 08126338: push {r7} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r7);
    }
    /* 0812633A: mov r8, r5 */
    r8 = r5;
    /* 0812633C: ldr r6, off_81263CC // =0x200 */
    r6 = 0x200;
    /* 0812633E: lsl r3, r3, #0xc */
    r3 = (r3 << 12);
    /* 08126340: lsl r4, r4, #0xc */
    r4 = (r4 << 12);
    /* 08126342: orr r3, r6 */
    r3 = r3 | r6;
    /* 08126344: orr r4, r6 */
    r4 = r4 | r6;
    /* 08126346: sub sp, sp, #8 */
    SP = SP - 8;
    /* 08126348: str r3, [sp] */
    ST32(SP, r3);
    /* 0812634A: str r4, [sp,#4] */
    ST32(SP + 4, r4);
    /* 0812634C: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0812634E: add r5, r0, r1 */
    r5 = r0 + r1;
    /* 08126350: mov r3, #0x10 */
    r3 = 0x10;
    /* 08126352: add r3, r3, r2 */
    r3 = r3 + r2;
    /* 08126354: mov r4, #0 */
    r4 = 0;
L_08126356:;
    /* 08126356: ldr r6, [sp] */
    r6 = LD32(SP);
    /* 08126358: ldr r0, TextScriptChipNamesPtrs_p // =TextScriptChipNamesPtrs */
    r0 = A_TextScriptChipNamesPtrs;
    /* 0812635A: ldrh r1, [r5] */
    r1 = LD16(r5);
    /* 0812635C: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_0812636C;
    }
    /* 0812635E: bne loc_812636C */
    /* 08126360: mov r7, r8 */
    r7 = r8;
    /* 08126362: tst r7, r7 */
    if ((r7 & r7) != 0) {
        goto L_0812638A;
    }
    /* 08126364: bne loc_812638A */
    /* 08126366: ldr r0, off_81263C0 // =off_81263C4 */
    r0 = A_off_81263C4;
    /* 08126368: mov r1, #4 */
    r1 = 4;
    /* 0812636A: b loc_8126374 */
    goto L_08126374;
L_0812636C:;
    /* 0812636C: ldrb r7, [r5,#2] */
    r7 = LD8(r5 + 2);
    /* 0812636E: cmp r7, #1 */
    if ((s32)r7 <= (s32)1) {
        goto L_08126374;
    }
    /* 08126370: ble loc_8126374 */
    /* 08126372: ldr r6, [sp,#4] */
    r6 = LD32(SP + 4);
L_08126374:;
    /* 08126374: lsr r7, r1, #8 */
    r7 = (r1 >> 8);
    /* 08126376: lsl r7, r7, #2 */
    r7 = (r7 << 2);
    /* 08126378: ldr r0, [r0,r7] */
    r0 = LD32(r0 + r7);
    /* 0812637A: lsl r1, r1, #0x18 */
    r1 = (r1 << 24);
    /* 0812637C: lsr r1, r1, #0x18 */
    r1 = (r1 >> 24);
    /* 0812637E: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 08126380: ldrh r1, [r0,r1] */
    r1 = LD16(r0 + r1);
    /* 08126382: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08126384: bl text_decodeCharTiles8_801263D0_81263D0 */
    {
        R0 = r0;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R8) LR = (u32)0x8126388 | 1u;
        CALL_LEAF(text_decodeCharTiles8_801263D0_81263D0, 0x8126388);
        SYNC_CHECK(0x8126388, R8);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8126388);
    }
    /* 08126388: b loc_81263A0 */
    goto L_081263A0;
L_0812638A:;
    /* 0812638A: mov r1, #0 */
    r1 = 0;
    /* 0812638C: str r1, [r2] */
    ST32(r2, r1);
    /* 0812638E: str r1, [r2,#4] */
    ST32(r2 + 4, r1);
    /* 08126390: str r1, [r2,#8] */
    ST32(r2 + 8, r1);
    /* 08126392: str r1, [r2,#0xc] */
    ST32(r2 + 0xC, r1);
    /* 08126394: str r1, [r3] */
    ST32(r3, r1);
    /* 08126396: str r1, [r3,#4] */
    ST32(r3 + 4, r1);
    /* 08126398: str r1, [r3,#8] */
    ST32(r3 + 8, r1);
    /* 0812639A: str r1, [r3,#0xc] */
    ST32(r3 + 0xC, r1);
    /* 0812639C: add r2, #0x10 */
    r2 = r2 + 0x10;
    /* 0812639E: add r3, #0x10 */
    r3 = r3 + 0x10;
L_081263A0:;
    /* 081263A0: add r5, #4 */
    r5 = r5 + 4;
    /* 081263A2: add r2, #0x10 */
    r2 = r2 + 0x10;
    /* 081263A4: add r3, #0x10 */
    r3 = r3 + 0x10;
    /* 081263A6: add r4, #1 */
    r4 = r4 + 1;
    /* 081263A8: cmp r4, #5 */
    if ((s32)r4 < (s32)5) {
        goto L_08126356;
    }
    /* 081263AA: blt loc_8126356 */
    /* 081263AC: add sp, sp, #8 */
    SP = SP + 8;
    /* 081263AE: pop {r7} */
    {
        u32 a = SP;
        r7 = LD32(a);
        SP = a + 4;
    }
    /* 081263B0: mov r8, r7 */
    r8 = r7;
    /* 081263B2: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void text_renderChipNameEntries_typed(u32 a0, u32 array, u32 dest_tilemap_buffer, u32 a3, u32 decoder_words,
                                             u32 zero_fill_flag) {
    R0 = a0;
    R1 = array;
    R2 = dest_tilemap_buffer;
    R3 = a3;
    R4 = decoder_words;
    R5 = zero_fill_flag;
    u32 return_address = LR;
    run(L_text_renderChipNameEntries);
    LR = return_address;
}

/*
 * text_renderChipNameEntries(r0 = a0, r1 = array, r2 = dest_tilemap_buffer, r3 = a3, r4 = decoder_words, r5 =
 * zero_fill_flag) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next text_renderChipNameEntries(void) {
    text_renderChipNameEntries_typed(R0, R1, R2, R3, R4, R5);
    return DONE;
}

/* ── text_decodeCharTiles8_801263D0_81263D0 ── */
enum {
    TEXT_CONTROL_CODE_MIN = 0xE5, /* codes from here up end the run of characters */
    TILE_STRIP_ENTRIES = 8        /* minimum number of entries written to each table */
};

/* Turn a run of character codes into pairs of tile-map entries: each character gets
 * the tile base_tile + ch*2 in the first table and the tile after it in the second.
 * A run shorter than the strip is padded with blank tiles.
 * Returns the number of entries written to each table. */
u32 decode_char_tiles8(const u8 *text, u16 *first_tiles, u16 *second_tiles, u32 base_tile) {
    u32 count = 0;

    /* Copy character codes until the end-of-string marker or a higher code. */
    for (;;) {
        u8 ch = text[count];
        if (ch >= TEXT_CONTROL_CODE_MIN) {
            break;
        }
        u32 tile = base_tile + (ch << 1);
        first_tiles[count] = tile;
        second_tiles[count] = tile + 1;
        count++;
    }

    /* Pad the remainder of the strip with blank tiles. */
    while (count < TILE_STRIP_ENTRIES) {
        first_tiles[count] = 0;
        second_tiles[count] = 0;
        count++;
    }

    return count;
}

/* text_decodeCharTiles8_801263D0_81263D0(r0 = src, r2 = dst_a, r3 = dst_b, r6 = base_tile) -> r2, r3
 * r4 and r5 are saved and restored by the original, so they are left untouched here. */
Next text_decodeCharTiles8_801263D0_81263D0(void) {
    u32 entries = decode_char_tiles8(G(u8, R0), G(u16, R2), G(u16, R3), R6);
    R2 += entries * sizeof(u16);
    R3 += entries * sizeof(u16);
    RETURN_TO_CALLER();
}

/* ── bg_drawTileStripTileBlock2_8126404 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* bg_drawTileStripTileBlock2_8126404 (0x08126404)
 * Draws a strip of background tiles, 8 tiles wide, into tile block 2. The submenu's tile
 * flags select between a plain fill with tile 0 and a copy from the caller's tile ID table. */
enum { TILE_FLAG_PLAIN_FILL = 1, TILE_STRIP_BLOCK = 2, TILE_STRIP_WIDTH = 8 };

/* Returns 0 (the fill tile) after a plain fill, else the tile ID source pointer after the copy. */
u32 draw_tile_strip_block(u32 col, u32 row, u16 *tile_ids_addr, u32 height, SubMenu *submenu) {
    if (submenu->TileFlags & TILE_FLAG_PLAIN_FILL) {
        fill_background_rect(col, row, TILE_STRIP_BLOCK, 0, TILE_STRIP_WIDTH, height);
        return 0;
    }

    CopyTilesResult copy =
        copy_background_tile_block(col, row, TILE_STRIP_BLOCK, tile_ids_addr, TILE_STRIP_WIDTH, height);
    return copy.tile_ptr;
}

Next bg_drawTileStripTileBlock2_8126404(void) {
    /* The original restores r4 and r5 from its stack frame on return. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_tile_strip_block(R0, R1, G(u16, R2), R3, G(SubMenu, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipIconSprites_8126430 ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Chip data record, layout as this function uses it: only the icon graphics pointer. */
typedef struct {
    u8 pad_00[0x20];
    const u32 *Icon;
} ChipIconRecord;

enum {
    WINDOW_SLOTS = 7,         /* chips shown in one window of the list */
    ENTRY_BLOCK_BYTES = 0x38, /* one 8-byte entry per window slot */
    ICON_WORDS = 32,
    ICON_BYTES = ICON_WORDS * 4
};

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline const void *call_get_chip_raw(s32 which_chip) {
    ChipDataPtr result = chip_data_ptr_getChip8021DA8((u32)which_chip);
    return (const void *)(u32)(uintptr_t)result.addr;
}

/* Prepare the icons for a 7-slot window of a chip list: copy the block of slot entries, then
 * copy each listed chip's icon into its slot of the icon buffer. A slot with no chip, or whose
 * record has a nonzero third byte, gets its entry zeroed instead. */
void run_chip_row(u32 start_index, Rec_run_chip_row_r5 *chip_list, Rec_run_chip_row_r2 *entries_addr,
                  u32 *entry_template, u32 *icon_buffer) {

    copy_words_CopyWords((uintptr_t)entry_template, (uintptr_t)entries_addr, ENTRY_BLOCK_BYTES);

    Rec_run_chip_row_r5 *record = &chip_list[start_index];
    u32 *icon_dest = icon_buffer;
    /* the destination arrives as a number from callers in other files */
    Rec_run_chip_row_r2 *entry = entries_addr;

    for (s32 slot = 0; slot < WINDOW_SLOTS; slot++) {
        u16 chip_id = record->unk_00;
        if (chip_id == 0 || record->unk_02 != 0) {
            entry->unk_00 = 0;
            entry->unk_04 = 0;
        } else {
            const ChipIconRecord *chip = call_get_chip_raw(chip_id);
            copy_words_CopyWords((uintptr_t)chip->Icon, (uintptr_t)icon_dest, ICON_BYTES);
        }

        record++;
        icon_dest += ICON_WORDS;
        entry++;
    }
}

Next battle_loadChipIconSprites_8126430(void) {
    u32 entry_template = R3;
    run_chip_row(R0, G(Rec_run_chip_row_r5, R1), G(Rec_run_chip_row_r2, R2), G(u32, entry_template), G(u32, R4));
    R3 = entry_template;
    RETURN_TO_CALLER();
}

/* ── bg_drawTileRegion2x14_8126484 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_bg_drawTileRegion2x14_8126484(u32 start_col, u32 start_row, u32 block_index,
                                                                          u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Draw a 2 x 14 block of tiles from tile_ids into 32x32 tile block 2.
 * The callee takes its arguments in r4/r5 and may clobber r4-r7; the original's pop
 * restores them, so the adapter does the same. */
void draw_tile_region_2x14(u32 j, u32 i, u32 tile_ids) {
    const u32 tile_block_32x32 = 2;
    const u32 j_size = 2;
    const u32 i_size = 0xE;

    call_CopyBackgroundTiles_bg_drawTileRegion2x14_8126484(j, i, tile_block_32x32, tile_ids, j_size, i_size);
}

/* bg_drawTileRegion2x14_8126484(r0 = j, r1 = i, r2 = tile_ids); r4-r7 restored on return */
Next bg_drawTileRegion2x14_8126484(void) {
    /* register form: the call overwrites r4/r5 with its arguments, and the original's
     * pop {r4-r7,pc} restores r4-r7 afterwards, which needs direct register writes */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_tile_region_2x14(R0, R1, R2);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── packSelectionSlots_8126494 ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_fill_chip_slots_chip *call_get_chip_ptr_packSelectionSlots_8126494(u32 which_chip) {
    return G(Rec_fill_chip_slots_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    SELECTION_SLOT_COUNT = 7,
    SLOT_TILE_BASE = 0x8340,   /* first tile entry written into a filled slot */
    SLOT_TILES_PER_VARIANT = 3 /* each value of the chip's byte 5 has its own run of three entries */
};

/* One entry of the chip index list; layout as this function uses it. */
typedef struct {
    u16 chip_id;
    u8 pad_02[2];
} SelectionIndexEntry;

/* Fill the 7 chip selection slots from the chip index list, starting at entry chipIndex.
 * An entry of 0 clears its slot. Otherwise the first three halfwords are zeroed and the
 * last three get consecutive tile entries chosen by byte 5 of the chip's data. */
void fill_chip_slots(u32 chipIndex, ChipListEntry *baseAddr, SelectionSlot *slotAddr) {
    const SelectionIndexEntry *entry = (const SelectionIndexEntry *)baseAddr + chipIndex;
    /* the slot buffer is passed as a number by the callers of this function */
    SelectionSlot *slot = slotAddr;

    for (u32 i = 0; i < SELECTION_SLOT_COUNT; i++) {
        u16 chip_id = entry->chip_id;
        if (chip_id == 0) {
            slot->word_00 = 0;
            slot->word_04 = 0;
            slot->word_08 = 0;
            slot->third_tile = 0;
        } else {
            Rec_fill_chip_slots_chip *chip = call_get_chip_ptr_packSelectionSlots_8126494(chip_id);
            u32 tile = SLOT_TILE_BASE + chip->unk_05 * SLOT_TILES_PER_VARIANT;
            slot->unk_00 = 0;
            slot->unk_02 = 0;
            slot->unk_04 = 0;
            slot->first_tile = tile;
            slot->second_tile = tile + 1;
            slot->third_tile = tile + 1 + 1;
        }
        entry++;
        slot++;
    }
}

/* packSelectionSlots_8126494(r0 = chipIndex, r1 = baseAddr, r2 = slotAddr) */
Next packSelectionSlots_8126494(void) {
    fill_chip_slots(R0, G(ChipListEntry, R1), G(SelectionSlot, R2));
    RETURN_TO_CALLER();
}

/* ── bg_copyTilePatchBlock2_81264E4 ── */
/* Fixed patch of background tiles: tile block 2, 3 tiles wide by 14 tiles tall. */
enum {
    PATCH_TILE_BLOCK = 2,
    PATCH_WIDTH_TILES = 3,
    PATCH_HEIGHT_TILES = 14,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline u32 call_CopyBackgroundTiles_bg_copyTilePatchBlock2_81264E4(u32 start_col, u32 start_row, u32 block_index,
                                                                          u32 tile_ids_addr, u32 width, u32 height) {
    return copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height).tile_ptr;
}

/* Copy a 3 x 14 tile patch from the given tile IDs into tile block 2 (a 32x32 block).
 * Calls CopyBackgroundTiles(j, i, tile block 2, tile_ids, 3 wide, 14 tall) and returns
 * the value the callee leaves. */
u32 copy_tile_patch_block2(u32 j, u32 i, u32 tile_ids) {
    return call_CopyBackgroundTiles_bg_copyTilePatchBlock2_81264E4(j, i, PATCH_TILE_BLOCK, tile_ids, PATCH_WIDTH_TILES,
                                                                   PATCH_HEIGHT_TILES);
}

/* bg_copyTilePatchBlock2_81264E4(j, i, tile_ids) -> result */
Next bg_copyTilePatchBlock2_81264E4(void) {
    /* register form: the callee overwrites r4 and r5, and the original's pop restores
     * their entry values, so save them here and put them back after the call */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R3 = copy_tile_patch_block2(R0, R1, R2);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_queueFixedAnimatedOam_81264F4 ── */
AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

/* Fixed arguments of the animated OAM queue call. */
enum {
    FIXED_OAM_ATTR01 = 0x5A,          /* attribute 0/1 value */
    FIXED_OAM_ATTR1_BASE = 0x20,      /* attribute 1 base */
    FIXED_OAM_ROW_OFFSET = 0x14,      /* row offset */
    FIXED_OAM_SLOT_OFFSET = 0xC,      /* slot offset */
    FIXED_OAM_EXTRA_FLAG = 0x40000000 /* fixed flag argument */
};

/* Queue one animated OAM entry with fixed placement, the byte_8124A84 table
 * and a fixed flag, using the given per-element animation buffer.
 * The element buffer and the extra argument are handed back unchanged. */
queue_fixed_oam_result queue_fixed_animated_oam(u32 element_buffer, u32 extra_arg) {
    queue_animated_oam_entry(FIXED_OAM_ATTR01, FIXED_OAM_ATTR1_BASE, FIXED_OAM_ROW_OFFSET, FIXED_OAM_SLOT_OFFSET,
                             byte_8124A84, element_buffer, FIXED_OAM_EXTRA_FLAG, (u8 *)(uintptr_t)A_dword_8124A94);

    queue_fixed_oam_result out;
    out.element_buffer = element_buffer;
    out.extra_arg = extra_arg;
    return out;
}

/* battle_queueFixedAnimatedOam_81264F4(r5, r7, r4, r6) -> r7; r4 and r6 are preserved */
Next battle_queueFixedAnimatedOam_81264F4(void) {
    /* The original pops r4, r6 and r7 back from its stack save, so keep their entry values. */
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    queue_fixed_oam_result res = queue_fixed_animated_oam(R5, entry_r7);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = res.extra_arg;
    RETURN_TO_CALLER();
}

/* ── wrapper_sub8126570_fixedArgs_812650C ── */
/* Fixed arguments of the animated overlay queued by this part. */
enum {
    FIXED_ANIM_ATTR01_wrapper_sub8126570_fixedArgs_812650C = 0x5A,
    FIXED_ANIM_ATTR1_BASE = 0x20,
    FIXED_ANIM_ROW_OFFSET = 0x1E,
    FIXED_ANIM_SLOT_OFFSET = 0xC,
    ANIM_QUEUE_FLAG_BIT30 = 0x40000000
};

AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

/* Queues the fixed-parameter animated OAM entry for the submenu and returns
 * the callee's result. */
AnimOamResult queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C(u32 submenu) {

    AnimOamResult closed_result = queue_animated_oam_entry(
        FIXED_ANIM_ATTR01_wrapper_sub8126570_fixedArgs_812650C, FIXED_ANIM_ATTR1_BASE, FIXED_ANIM_ROW_OFFSET,
        FIXED_ANIM_SLOT_OFFSET, byte_8124A84, submenu, ANIM_QUEUE_FLAG_BIT30, (u8 *)(uintptr_t)A_dword_8124A94);
    return closed_result;
}

/* wrapper_sub8126570_fixedArgs_812650C (0812650C-08126524 THUMB):
 * inputs r5 (submenu); output r2; r4, r6 and r7 are preserved. */
Next wrapper_sub8126570_fixedArgs_812650C(void) {
    queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C(R5);
    RETURN_TO_CALLER();
}

/* ── battle_queueFixedAnimOamEntry28_8126524 ── */
AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

/* Fixed arguments of the overlay's animated OAM entry. */
enum {
    OVERLAY_ATTR01 = 0x5A,
    OVERLAY_ATTR1_BASE = 0x20,
    OVERLAY_ROW_OFFSET = 0x28,
    OVERLAY_SLOT_OFFSET = 0xC,
    OVERLAY_ANIM_FLAGS = 0x40000000,
};

/* Queue the fixed animated overlay entry. The caller's animation buffer is passed through unchanged. */
AnimOamResult queue_fixed_anim_entry(u32 anim_buffer) {
    return queue_animated_oam_entry(OVERLAY_ATTR01, OVERLAY_ATTR1_BASE, OVERLAY_ROW_OFFSET, OVERLAY_SLOT_OFFSET,
                                    byte_8124A84, anim_buffer, OVERLAY_ANIM_FLAGS, (u8 *)(uintptr_t)A_dword_8124A94);
}

/* battle_queueFixedAnimOamEntry28_8126524(r5 = animation buffer) -> r2 from the queued entry; r4-r7 preserved */
Next battle_queueFixedAnimOamEntry28_8126524(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_lr = LR;
    queue_fixed_anim_entry(entry_r5);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── battle_transitionAnimQueueOam ── */
AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

enum {
    TRANSITION_OAM_ATTR01 = 0x5A,
    TRANSITION_OAM_ATTR1_BASE = 0x20,
    TRANSITION_OAM_ROW_OFFSET = 0x32,
    TRANSITION_ANIM_SLOT_OFFSET = 0xC,
    TRANSITION_OAM_EXTRA_FLAGS = 0x40000000,
    /* The animation table (dword_8124A94) directly follows byte_8124A84; this is its position in halfwords. */
    TRANSITION_ANIM_TABLE_INDEX = 8
};

/* battle_transitionAnimQueueOam: 0812653C-08126554 THUMB, bn6f asm33.s:6992
 *
 * Queues the fixed animated OAM entry of the battle transition animation.
 * The caller's object is the buffer that holds the animation state.
 * Returns the row offset of the entry. */
u32 queue_transition_anim_oam(SubMenu *anim_buffer) {
    queue_animated_oam_entry(TRANSITION_OAM_ATTR01, TRANSITION_OAM_ATTR1_BASE, TRANSITION_OAM_ROW_OFFSET,
                             TRANSITION_ANIM_SLOT_OFFSET, byte_8124A84, (uintptr_t)anim_buffer,
                             TRANSITION_OAM_EXTRA_FLAGS, (u8 *)&byte_8124A84[TRANSITION_ANIM_TABLE_INDEX]);
    return TRANSITION_OAM_ROW_OFFSET;
}

/* The original pops r4-r7 back to their entry values, so the adapter saves
 * them on entry and restores them after the typed call. */
Next battle_transitionAnimQueueOam(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R2 = queue_transition_anim_oam(G(SubMenu, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_queueFixedAnimOamEntry3C_8126554 ── */
AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

/* Fixed arguments of the animated OAM entry queued by battle_queueFixedAnimOamEntry3C_8126554. */
enum {
    FIXED_ANIM_ATTR01 = 0x5A,                                             /* base OAM attributes of the entry */
    FIXED_ANIM_ATTR1_BASE_battle_queueFixedAnimOamEntry3C_8126554 = 0x20, /* base of the second OAM attribute */
    FIXED_ANIM_ROW_OFFSET_battle_queueFixedAnimOamEntry3C_8126554 = 0x3C, /* row offset of the entry */
    FIXED_ANIM_SLOT_OFFSET_battle_queueFixedAnimOamEntry3C_8126554 =
        0xC,                           /* offset of the element's animation-state slot */
    FIXED_ANIM_FLAG_WORD = 0x40000000, /* flag word for the queued entry */
};

/* battle_queueFixedAnimOamEntry3C_8126554: queue the battle animated OAM entry with fixed arguments.
 * The animation element is passed through unchanged. */
void queue_battle_animated_oam(SubMenu *anim_element) {
    queue_animated_oam_entry(FIXED_ANIM_ATTR01, FIXED_ANIM_ATTR1_BASE_battle_queueFixedAnimOamEntry3C_8126554,
                             FIXED_ANIM_ROW_OFFSET_battle_queueFixedAnimOamEntry3C_8126554,
                             FIXED_ANIM_SLOT_OFFSET_battle_queueFixedAnimOamEntry3C_8126554, byte_8124A84,
                             (uintptr_t)anim_element, FIXED_ANIM_FLAG_WORD, (u8 *)(uintptr_t)A_dword_8124A94);
}

/* battle_queueFixedAnimOamEntry3C_8126554(r5, r10, lr) */
Next battle_queueFixedAnimOamEntry3C_8126554(void) {
    queue_battle_animated_oam(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueAnimatedOamEntry ── */
RowDrawResult draw_table_row(u32 coords, u32 packed, u32 row, const u16 *tiles, u32 table_address, u32 extra_attr);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

enum {
    ANIM_SPRITE_PACKED = 2, /* packed OAM argument of these sprites */
    ANIM_SPRITE_X_SHIFT = 16,
    ANIM_SPRITE_LINE_PIXELS = 16,
    ANIM_TABLE_END_MARK = 0xFF /* read_anim_table_byte compares with it */
};

/* One byte of animation state. */
typedef struct {
    u8 Frame : 4; /* row of the sprite table */
    u8 Ticks : 4; /* frames left of it */
} SpriteAnimState;

/* Queue one animated sprite of the object at `table` and step its animation, whose state is
 * the object's byte at slot_off. The halfword at row_offset moves the sprite down by that
 * many lines; an offset of 0 means there is none. */
AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table) {
    /* the callers give the object as a plain address, and choose its members by offset */
    u8 *object = (u8 *)(uintptr_t)table;
    SpriteAnimState *anim = (SpriteAnimState *)&object[slot_off];
    u32 line = row_offset != 0 ? *(const u16 *)&object[row_offset] : 0;
    u32 position = (attr01 << ANIM_SPRITE_X_SHIFT) | (attr1_base + line * ANIM_SPRITE_LINE_PIXELS);
    u32 ticks = anim->Ticks - 1;
    AnimOamResult result = {0};

    u32 next_row =
        draw_table_row(position, ANIM_SPRITE_PACKED, anim->Frame, extra_a, (uintptr_t)extra_a, extra_b).next_row;

    if (ticks == 0) {
        anim_table_read_result next = read_anim_table_byte(next_row, anim_table);
        u32 difference = next.tested - ANIM_TABLE_END_MARK;
        object[slot_off] = next.index;
        ticks = next.byte;
        result.overflow = (s32)((next.tested ^ ANIM_TABLE_END_MARK) & (next.tested ^ difference)) < 0;
    }
    anim->Ticks = ticks;

    result.carry = (s32)(ticks << 3) < 0; /* the last bit that moving the ticks to their place drops */
    result.queue_result = (ticks << 4) | anim->Frame;
    return result;
}

/* battle_queueAnimatedOamEntry(r0 = x, r1 = y, r2 = line offset, r3 = state offset, r4 = sprite table,
 * r5 = object, r6 = extra attributes, r7 = animation table) -> r0, flags */
Next battle_queueAnimatedOamEntry(void) {
    AnimOamResult res = queue_animated_oam_entry(R0, R1, R2, R3, G(u16, R4), R5, R6, G(u8, R7));
    R0 = res.queue_result;
    SET_FLAGS_NZ(R0);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── drawBattleRowSprites_81265DC ── */
u32 layoutSubmenuEntrySprites(u32 baseX, u32 baseY, u32 firstIndex, u32 spriteBlock);

enum {
    FIRST_ROW_ENTRY_INDEX = 4, /* submenu entry slot of the first row drawn */
    ENTRIES_PER_ROW = 3,       /* selected entry and its two neighbours */
    ROW_ANCHOR_Y = 0x1B,
    ROW_SPRITES_SCROLL_ORIGIN = 0x100, /* frame timer value at which a row sits at its table x */
    MIN_ANCHOR_X = -40,                /* rows further left than this wrap around */
    ROW_WRAP_WIDTH = 0x120
};

/* Draw the two battle rows of the field transition, row 1 first. Each row's
 * anchor x is its table x scrolled by the frame timer; an anchor left of the
 * limit is wrapped to the right, at most twice. */
void draw_battle_rows(SubMenu *battle) {
    u32 entry_index = FIRST_ROW_ENTRY_INDEX;
    for (s32 row = 1; row >= 0; row--) {
        u32 table_x = off_812661C[row];
        u32 timer = battle->FrameTimer;
        u32 anchor_x = table_x + ((timer - ROW_SPRITES_SCROLL_ORIGIN) << 3);
        if ((s32)anchor_x < MIN_ANCHOR_X) {
            anchor_x += ROW_WRAP_WIDTH;
            if ((s32)anchor_x < MIN_ANCHOR_X) {
                anchor_x += ROW_WRAP_WIDTH;
            }
        }
        /* the sprite block argument is not set by this function */
        layoutSubmenuEntrySprites(anchor_x, ROW_ANCHOR_Y, entry_index, 0);
        entry_index += ENTRIES_PER_ROW;
    }
}

/* drawBattleRowSprites_81265DC(r5 = submenu) */
Next drawBattleRowSprites_81265DC(void) {
    draw_battle_rows(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateChipSprite_8126630 ── */
StructEntryLookup lookup_struct_entry(u32 index);
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
IdRangePlacement place_id_range(u32 x, u32 y, u32 firstId, u32 preservedValue, u32 spriteBlock);
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value);
void set_slot_fields_from_start_to_3(u16 slot_id, u8 slot_kind, s32 start_index, u16 slot_flag);
void move_live_slots(u32 x, u32 y, u32 first_slot);

enum {
    CHIP_LIST_PAGE = 4, /* this page shows the chip list, the others show their own lists */
    CHIP_SPRITE_X = 0x2F,
    CHIP_SPRITE_Y = 0x58,
    LIST_SPRITE_KIND = 0x16,
    CHIP_SPRITE_KIND = 0x1A,
    CHIP_SPRITE_SLOT = 3,
    LIST_SPRITE_PALETTE = 0xFF
};

/* The sprite object in the first slot; layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 Kind;
} ChipSpriteObject;

/* Cursor of one of the lists: they lie 10 bytes apart. */
typedef struct {
    u8 pad_00[20];
    u16 Row;
    u8 pad_16[2];
    u16 FirstRow;
} ListCursor;

enum { LIST_CURSOR_BYTES = 10 };

/* An entry of the chip list. */
typedef struct {
    u16 Chip;
    u8 pad_02;
    u8 Code;
} ShownChipEntry;

static void spawn_sprite_records(u32 records) {
    walk_emotion_records((EmotionRecord *)(uintptr_t)records, 0, 0);
}

/* Show the picture of the entry under the cursor: of the chip list, or of the list of the page. */
void update_battle_sprite(SubMenu *menu) {
    u32 page = menu->YesNoCursor;
    StructEntryLookup first = lookup_struct_entry(0);
    if (first.flagByte == 0) {
        return;
    }
    u32 kind = ((const ChipSpriteObject *)first.address)->Kind;

    if (page == CHIP_LIST_PAGE) {
        if (kind != CHIP_SPRITE_KIND) {
            spawn_sprite_records(A_byte_8124B08);
        }
        const ShownChipEntry *entry = &((const ShownChipEntry *)dword_201FC20)[menu->StagedX + menu->Unk_40];
        set_slot_fields_from_start_to_3(entry->Chip, entry->Code, 0, 0);
        move_live_slots(CHIP_SPRITE_X, CHIP_SPRITE_Y, 0);
        return;
    }

    if (kind != LIST_SPRITE_KIND) {
        clear_sprite_slot_scale(CHIP_SPRITE_SLOT, 0);
        spawn_sprite_records(A_byte_8124AE0);
    }
    const Rec_update_battle_sprite_table *list = (const Rec_update_battle_sprite_table *)(uintptr_t)off_81266C4[page];
    const ListCursor *cursor = (const ListCursor *)((const u8 *)menu + page * LIST_CURSOR_BYTES);
    set_fields_in_three_entries(list[cursor->Row + cursor->FirstRow].unk_00, LIST_SPRITE_PALETTE, 0, 0);
    place_id_range(CHIP_SPRITE_X, CHIP_SPRITE_Y, 0, 0, 0);
    init_chip_sprite_slot_buffer(0, menu, 0);
}

/* battle_updateChipSprite_8126630(r5 = menu) */
Next battle_updateChipSprite_8126630(void) {
    update_battle_sprite(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_cycleEntryGroupIndex ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ENTRY_CODE_COUNT = 29,  /* entries in the group code table */
    ENTRY_CODE_BIAS = 0x100 /* table values are the entry code plus this */
};

/* Cycle the counter of one battle entry group: advance it, wrap it at the group's
 * limit, and play the cursor sound if it changed. The entry is chosen by the sum
 * of the menu's two u16 position fields.
 * Does nothing if the entry's busy flag is set. */
void cycle_entry_group_index(SubMenu *obj) {
    u32 entryIndex = obj->Unk_40 + obj->StagedX;
    u32 code = dword_201FC20[entryIndex].unk_00;

    /* Group is busy: leave its counter alone. */
    if (dword_201FC20[entryIndex].unk_02 != 0) {
        return;
    }

    u32 oldCounter = dword_201FC20[entryIndex].unk_03;

    /* Find the group matching this code. If none does, the index ends up one past
     * the last table entry. */
    u32 groupIndex;
    for (groupIndex = 0; groupIndex < ENTRY_CODE_COUNT; groupIndex++) {
        if (byte_8124AA4[groupIndex] - ENTRY_CODE_BIAS == code) {
            break;
        }
    }

    /* Each group has a size limit; wrap the counter back to 0 when it is reached. */
    u32 groupLimit = byte_8124B1C[groupIndex];
    u32 counter = oldCounter + 1;
    if (counter >= groupLimit) {
        counter = 0;
    }

    dword_201FC20[entryIndex].unk_03 = counter;

    /* Play the cursor sound only when the counter actually changed. */
    if (oldCounter != counter) {
        /* The sound parameter is the counter's byte offset in the entry list. */
        u32 counterOffset = entryIndex * sizeof(dword_201FC20[0]) + offsetof(Rec_dword_201FC20, unk_03);
        play_sound_effect(SOUND_CUR_MOVE_80, counterOffset);
    }
}

Next battle_cycleEntryGroupIndex(void) {
    cycle_entry_group_index(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueIntroRevealOamEntries_812674C ── */
AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

#define INTRO_FIRST_SPRITE_ATTR 0x10000000u

enum {
    INTRO_FIRST_SPRITE_X = 0x58,
    INTRO_SECOND_SPRITE_X = 0xE2,
    INTRO_SPRITES_Y = 0x14,
    INTRO_FIRST_ANIM_OFFSET = 0xF, /* the object's bytes that hold the sprites' animation states */
    INTRO_SECOND_ANIM_OFFSET = 0x10
};

/* The object that shows the intro; layout as this function uses it. */
typedef struct {
    u8 pad_00[13];
    u8 Page; /* 0 = the first one */
    u8 ItemCount;
} IntroRevealObject;

/* Queue the two arrow sprites of the intro: the first one unless this is the first page, and
 * the second one unless this is the last. The other three parameters are only handed back. */
OamQueueRegs queue_status_oam_entries(u32 tile_end_col, u32 menu, u32 reveal_word, u32 last_object) {
    /* the callers give the object as a plain address */
    const IntroRevealObject *object = (const IntroRevealObject *)(uintptr_t)menu;
    u16 *sprites = (u16 *)(uintptr_t)A_byte_8124A8C;
    u8 *durations = (u8 *)(uintptr_t)A_dword_8124A94;
    OamQueueRegs unchanged = {tile_end_col, menu, reveal_word, last_object};

    if (object->Page != 0) {
        queue_animated_oam_entry(INTRO_FIRST_SPRITE_X, INTRO_SPRITES_Y, 0, INTRO_FIRST_ANIM_OFFSET, sprites, menu,
                                 INTRO_FIRST_SPRITE_ATTR, durations);
        if (byte_81267A0[object->Page] >= object->ItemCount) {
            return unchanged;
        }
    }
    queue_animated_oam_entry(INTRO_SECOND_SPRITE_X, INTRO_SPRITES_Y, 0, INTRO_SECOND_ANIM_OFFSET, sprites, menu, 0,
                             durations);
    return unchanged;
}

/* battle_queueIntroRevealOamEntries_812674C(r5 = object); r4-r7 are kept */
Next battle_queueIntroRevealOamEntries_812674C(void) {
    queue_status_oam_entries(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_queueBattleOamEntry ── */
/* sprite_queueBattleOamEntry: 081267A8-081267F0 THUMB, bn6f asm33.s:7262
 *
 * Queues one battle OAM sprite for the menu's selected slot, only when that slot's
 * counter is at least 7. Slot 0 uses the first halfword of its slot record as the
 * counter; other slots use their word in the counter table.
 *
 * Besides the values, the result carries the operands of the last compare, from
 * which the adapter sets the flags.
 */

enum {
    OAM_MIN_COUNTER = 7,  /* queue when the counter is at least this */
    OAM_LAYER_ORIGIN = 7, /* the layer is scaled relative to this */
    OAM_ATTR01 = 0xE2001A,
    OAM_ATTR2_BASE = 0xC24C,
    OAM_SCALE_NUMERATOR = 0x6A
};

/* Per-slot sprite record, layout as this function uses it. */
typedef struct {
    u16 Layer;
    u8 pad_02[4];
    u16 Scale;
    u8 pad_08[2];
} OamSlotRecord;

u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);

BattleOamResult queue_battle_oam_entry(SubMenu *menu, u32 passthrough) {
    /* The object address arrives as a number from the callers. */
    u32 slot = menu->YesNoCursor;
    OamSlotRecord *record = (OamSlotRecord *)&menu->TileAttr12 + slot;
    u32 counter;
    u32 tableStart;
    u32 tablePosition;

    if (slot != 0) {
        /* The counter is this slot's word in the counter table. */
        counter = (&menu->SpriteSource)[slot];
        tableStart = offsetof(SubMenu, SpriteSource);
        tablePosition = offsetof(SubMenu, SpriteSource) + slot * sizeof(u32);
    } else {
        /* The counter is the halfword in the slot record. */
        counter = record->Layer;
        tableStart = sizeof(OamSlotRecord);
        tablePosition = slot;
    }

    if ((s32)counter < OAM_MIN_COUNTER) {
        return (BattleOamResult){counter, tableStart, tablePosition, passthrough, counter, OAM_MIN_COUNTER};
    }

    {
        u32 layer = record->Layer;
        u32 scale = record->Scale;
        u32 queued = compute_and_queue_oam_entry(OAM_ATTR01, 0, layer, scale, OAM_LAYER_ORIGIN, OAM_ATTR2_BASE,
                                                 OAM_SCALE_NUMERATOR);

        /* The flags of a queued entry are the callee's compare of the layer with its origin. */
        return (BattleOamResult){queued, 0, layer, scale, layer, OAM_LAYER_ORIGIN};
    }
}

/* sprite_queueBattleOamEntry: r5 = object, r3 = pass-through -> r0..r3, flags */
Next sprite_queueBattleOamEntry(void) {
    /* The original's pop restores the entry values of r4, r6 and r7. */
    u32 keep_r4 = R4, keep_r6 = R6, keep_r7 = R7;
    BattleOamResult res = queue_battle_oam_entry(G(SubMenu, R5), R3);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    R4 = keep_r4, R6 = keep_r6, R7 = keep_r7;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_queueFixedOverlayOam ── */
/* battle_queueFixedOverlayOam: 081267F0-08126818 THUMB
 * If the 16-bit field at the object's 0x3A offset is nonzero, queues the fixed overlay OAM entry. */

AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset, u32 slot_off, u16 *extra_a,
                                       u32 table, u32 extra_b, u8 *anim_table);

/* Arguments of the fixed overlay OAM entry (the names say the role in the call). */
static const u32 FIXED_OVERLAY_ANIM_ID = 0x43;      /* OAM animation ID: fixed overlay */
static const u32 FIXED_OVERLAY_SUBTYPE = 0xE;       /* subtype argument of the fixed overlay entry */
static const u32 FIXED_OVERLAY_SORT_KEY = 0x11;     /* sort key argument of the fixed overlay entry */
static const u32 FIXED_OVERLAY_FLAGS = 0x40000000u; /* flag argument of the fixed overlay entry */

void queue_fixed_overlay_oam(BattleObject *obj, u32 object_addr, u16 *anim_state) {
    /* nonzero: the fixed overlay is still to be queued */
    if (obj->Y16 != 0) {
        queue_animated_oam_entry(FIXED_OVERLAY_ANIM_ID, FIXED_OVERLAY_SUBTYPE, 0, FIXED_OVERLAY_SORT_KEY, anim_state,
                                 object_addr, FIXED_OVERLAY_FLAGS, (u8 *)(uintptr_t)A_byte_8124A9E);
    }
}

/* Thin adapter for battle_queueFixedOverlayOam. */
Next battle_queueFixedOverlayOam(void) {
    queue_fixed_overlay_oam(G(BattleObject, R5), R5, G(u16, A_byte_8124A98));
    RETURN_TO_CALLER();
}

/* ── battleObject_initChipSpriteSlotBuffer_8126818 ── */
/* Slot-buffer setup for the chip sprite. The layout of the staging buffer is as
 * this function uses it: all single bytes. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
} ChipSpriteSlotBuffer;

enum {
    /* Bytes written the same way in every case. */
    SLOT_INIT_00 = 0xF0,
    SLOT_INIT_01 = 0x58,
    SLOT_INIT_04 = 0x9A,
    SLOT_INIT_08 = 0x3F,
    SLOT_INIT_09 = 0x22,
    SLOT_INIT_0A = 0x32,

    /* Bytes of the per-case setup. */
    SLOT_02_DEFAULT = 0x50,
    SLOT_02_HIGH_TILE_SET = 0x47,
    SLOT_03_INIT = 0x0E,
    SLOT_06_INIT = 0x12,
    SLOT_07_NO_TARGET = 0x10,
    SLOT_07_WITH_TARGET = 0x11
};

/* Writes the four bytes that are set per case. */
static void write_chip_slot_fields(ChipSpriteSlotBuffer *buf, u8 field3, u8 field7, u8 field2, u8 field6) {
    buf->unk_03 = field3;
    buf->unk_07 = field7;
    buf->unk_02 = field2;
    buf->unk_06 = field6;
}

/* Writes the fixed bytes, then the per-case ones. Returns the object's high tile
 * index when there is a target, otherwise unread_value unchanged. */
u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, u32 unread_value) {
    ChipSpriteSlotBuffer *buf = (ChipSpriteSlotBuffer *)eToolkit.Unk200f3a0_Ptr;

    /* Fixed bytes, written in every case. */
    buf->unk_08 = SLOT_INIT_08;
    buf->unk_09 = SLOT_INIT_09;
    buf->unk_0a = SLOT_INIT_0A;
    buf->unk_01 = SLOT_INIT_01;
    buf->unk_05 = 0;
    buf->unk_00 = SLOT_INIT_00;
    buf->unk_04 = SLOT_INIT_04;

    if (target == 0) {
        /* No target: the tile index is not read. */
        write_chip_slot_fields(buf, SLOT_03_INIT, SLOT_07_NO_TARGET, SLOT_02_DEFAULT, SLOT_06_INIT);
        return unread_value;
    }

    u32 tile_index_high = battle_object->TileIndexHigh;
    if (tile_index_high != 0) {
        write_chip_slot_fields(buf, SLOT_03_INIT, SLOT_07_WITH_TARGET, SLOT_02_HIGH_TILE_SET, SLOT_06_INIT);
        return tile_index_high;
    }

    write_chip_slot_fields(buf, SLOT_03_INIT, SLOT_07_WITH_TARGET, SLOT_02_DEFAULT, SLOT_06_INIT);
    return tile_index_high;
}

/* battleObject_initChipSpriteSlotBuffer_8126818(r0 = target, r5 = battle object,
 * r2 = entry value) -> r2. r4-r7 and the flags are left alone. */
Next battleObject_initChipSpriteSlotBuffer_8126818(void) {
    R2 = init_chip_sprite_slot_buffer(R0, G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_812687C ── */
/*
 * sub_812687C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812687C-081268D8
 * THUMB, bn6f asm33.s:7491). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_812687C_typed) */
static Next L_sub_812687C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0812687C: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0812687E: mov r7, r10 */
    r7 = r10;
    /* 08126880: ldr r0, [r7,#0x1c] */
    r0 = LD32(r7 + 0x1C);
    /* 08126882: mov r1, #0x3f */
    r1 = 0x3F;
    /* 08126884: strb r1, [r0,#8] */
    ST8(r0 + 8, r1);
    /* 08126886: mov r1, #0x32 */
    r1 = 0x32;
    /* 08126888: strb r1, [r0,#9] */
    ST8(r0 + 9, r1);
    /* 0812688A: mov r1, #0x32 */
    r1 = 0x32;
    /* 0812688C: strb r1, [r0,#0xa] */
    ST8(r0 + 0xA, r1);
    /* 0812688E: ldrh r0, [r5,#0x3a] */
    r0 = LD16(r5 + 0x3A);
    /* 08126890: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_081268B6;
    }
    /* 08126892: bne loc_81268B6 */
    /* 08126894: mov r1, #0 */
    r1 = 0;
    /* 08126896: strb r1, [r0,#1] */
    ST8(r0 + 1, r1);
    /* 08126898: mov r1, #0 */
    r1 = 0;
    /* 0812689A: strb r1, [r0,#5] */
    ST8(r0 + 5, r1);
    /* 0812689C: mov r1, #0xf0 */
    r1 = 0xF0;
    /* 0812689E: strb r1, [r0] */
    ST8(r0, r1);
    /* 081268A0: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268A2: strb r1, [r0,#4] */
    ST8(r0 + 4, r1);
    /* 081268A4: mov r1, #0 */
    r1 = 0;
    /* 081268A6: strb r1, [r0,#3] */
    ST8(r0 + 3, r1);
    /* 081268A8: mov r1, #0 */
    r1 = 0;
    /* 081268AA: strb r1, [r0,#7] */
    ST8(r0 + 7, r1);
    /* 081268AC: mov r1, #0 */
    r1 = 0;
    /* 081268AE: strb r1, [r0,#2] */
    ST8(r0 + 2, r1);
    /* 081268B0: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268B2: strb r1, [r0,#6] */
    ST8(r0 + 6, r1);
    /* 081268B4: b locret_81268D6 */
    goto L_081268D6;
L_081268B6:;
    /* 081268B6: mov r1, #0xa */
    r1 = 0xA;
    /* 081268B8: strb r1, [r0,#1] */
    ST8(r0 + 1, r1);
    /* 081268BA: mov r1, #0 */
    r1 = 0;
    /* 081268BC: strb r1, [r0,#5] */
    ST8(r0 + 5, r1);
    /* 081268BE: mov r1, #0xf0 */
    r1 = 0xF0;
    /* 081268C0: strb r1, [r0] */
    ST8(r0, r1);
    /* 081268C2: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268C4: strb r1, [r0,#4] */
    ST8(r0 + 4, r1);
    /* 081268C6: mov r1, #0 */
    r1 = 0;
    /* 081268C8: strb r1, [r0,#3] */
    ST8(r0 + 3, r1);
    /* 081268CA: mov r1, #0 */
    r1 = 0;
    /* 081268CC: strb r1, [r0,#7] */
    ST8(r0 + 7, r1);
    /* 081268CE: mov r1, #0xa */
    r1 = 0xA;
    /* 081268D0: strb r1, [r0,#2] */
    ST8(r0 + 2, r1);
    /* 081268D2: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268D4: strb r1, [r0,#6] */
    ST8(r0 + 6, r1);
L_081268D6:;
    /* 081268D6: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_812687C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_812687C);
    LR = return_address;
}

/*
 * sub_812687C(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_812687C(void) {
    sub_812687C_typed(R5);
    return DONE;
}

/* ── e_setField13FromChipAtIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_set_field13_from_chip_at_index_chip *call_getChip8021DA8_e_setField13FromChipAtIndex(u32 which_chip) {
    return G(Rec_set_field13_from_chip_at_index_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void set_field13(u32 value, u32 id);

/* e_setField13FromChipAtIndex: 081268D8-08126B4C.
 * Adds the menu's two 16-bit list positions, takes the chip ID in that row of the
 * table at dword_201F420, and stores that chip's element byte with set_field13.
 * The returned struct carries nothing: callers ignore it. */
call_e_setField13_result_e_setField13FromChipAtIndex set_field13_from_chip_at_index(SubMenu *object) {
    u32 selected_row = object->PageScrollPrev + object->Unk_36;
    /* the chip ID is the first halfword of the row */
    u32 chip_id = *(u16 *)&dword_201F420[selected_row];
    Rec_set_field13_from_chip_at_index_chip *chip = call_getChip8021DA8_e_setField13FromChipAtIndex(chip_id);
    set_field13(chip->unk_07, 1);
    call_e_setField13_result_e_setField13FromChipAtIndex unused = {0};
    return unused;
}

/* 081268D8(r5 = object, lr = return) -> r5, r6 (both unchanged) */
Next e_setField13FromChipAtIndex(void) {
    set_field13_from_chip_at_index(G(SubMenu, R5));
    RETURN_TO_CALLER();
}
