/*
 * overworld/trader_scenes.c
 * The bug frag trader and the chip trader in the map, with their slide-in pictures.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── e_playPetEffectStoreBugFragsAndSetFlag ── */
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
PetEffectLookup lookup_pet_effect_value(void);
StoredValueResult read_stored_value(void);
BugfragsCheck get_protected_bugfrags(u32 arg1);
u32 set_effect_bit_if_active(u32 caller_value);
u32 set_flag2001010_bit7(u32 current_value);

enum {
    PET_EFFECT_KIND_STORED_BUGFRAGS = 0x32 /* effect kind that records the shared counter */
};

/* What the calls leave behind for the event script. */

/* Start PET effect 0, record the effect kind and the BugFrag count in the
 * effect state, and set the related effect and status flags. */
static u32 play_pet_effect_store_bugfrags(Rec_play_pet_effect_store_bugfrags_effect *effect, u32 sound_arg) {
    PetEffectLookup lookup;
    u32 result;
    u32 bugfrags;
    u32 passed_value;

    do_pet_effect(0, sound_arg);
    lookup = lookup_pet_effect_value();

    effect->unk_08 = lookup.value;
    effect->unk_04 = lookup.value;

    if (effect->unk_08 == PET_EFFECT_KIND_STORED_BUGFRAGS) {
        StoredValueResult stored = read_stored_value();

        bugfrags = stored.value;
        passed_value = (uintptr_t)stored.address;
    } else {
        BugfragsCheck check = get_protected_bugfrags(lookup.value);

        bugfrags = check.bugfrags;
        passed_value = check.state_ptr;
    }
    effect->unk_70 = bugfrags;

    passed_value = set_effect_bit_if_active(passed_value);
    set_flag2001010_bit7(passed_value);
    result = lookup.entry;
    return result;
}

Next e_playPetEffectStoreBugFragsAndSetFlag(void) {
    u32 result = play_pet_effect_store_bugfrags(G(Rec_play_pet_effect_store_bugfrags_effect, R5), R2);
    R2 = result;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── screen_loadInitGraphicsSetField74_809A02C ── */
/* The word of the cutscene state that lies in a gap of CutsceneState; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
} CutsceneInitRecord;

enum {
    SCREEN_INIT_UNK_74_START = 0x20 /* starting value of unk_74 once the screen is loaded */
};

CopyListResult load_init_graphics(void);

/* Load the screen's startup graphics, then set up the cutscene state's word unk_74.
 * Returns what the graphics loader returned. */
static CopyListResult load_graphics_and_init_cutscene(CutsceneState *cutscene) {
    CopyListResult loaded = load_init_graphics();

    ((CutsceneInitRecord *)cutscene)->unk_74 = SCREEN_INIT_UNK_74_START;
    return loaded;
}

/* screen_loadInitGraphicsSetField74_809A02C(r5 = cutscene state) -> nz */
Next screen_loadInitGraphicsSetField74_809A02C(void) {
    CopyListResult loaded = load_graphics_and_init_cutscene(G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTrader_stepCountdown_809A03C ── */
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);

/* The screen's countdown timer: amount taken off per step, and the value it stops at. */
enum {
    TRADER_TIMER_STEP = 2,
    TRADER_TIMER_END = 0x15,
};

/* Advance the Bug Frag Trader screen countdown by one step, stopping at
 * TRADER_TIMER_END, and redraw the screen with the timer as its column.
 * Returns true while the countdown is still running, false once it has finished. */
static bool bugfrag_trader_step_countdown(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *work) {
    s32 timer = work->unk_74 - TRADER_TIMER_STEP;
    work->unk_74 = timer;

    bool running = timer > TRADER_TIMER_END;
    if (!running) {
        timer = TRADER_TIMER_END;
        work->unk_74 = timer;
    }

    draw_bugfrag_trader_screen(timer, work);
    return running;
}

/* ow_bugfragTrader_stepCountdown_809A03C(r5 = work struct) -> Z set when the countdown has finished */
Next ow_bugfragTrader_stepCountdown_809A03C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 running = bugfrag_trader_step_countdown(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(running);
    RETURN_TO_CALLER();
}

/* ── submenu_chipTraderRunResultScript ── */
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);

/* Show the chip trader's result message from the trader's text archive, redraw
 * the trader screen and reset the phase step. Returns 0, the value the original
 * ends on. */
static u32 run_chip_trader_result_script(u16 *trader_archive,
                                         Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *menu) {
    /* the word at 0x08 picks which message of the trader's script to run */
    chatbox_runScript_impl(trader_archive, menu->unk_08);
    /* the word at 0x74 is the tile column of the trader screen */
    draw_bugfrag_trader_screen(menu->unk_74, menu);
    menu->unk_09 = 0;
    return 0;
}

/* submenu_chipTraderRunResultScript(r5 = submenu state); the chip trader's text
 * archive is a fixed ROM label */
Next submenu_chipTraderRunResultScript(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SET_FLAGS_NZ(run_chip_trader_result_script(G(u16, A_TextScriptChipTrader86C580C),
                                               G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5)));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderExchange ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_ow_bugfragTraderExchange(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_ow_bugfragTraderExchange(void) {
    return chatbox_get_state();
}

void clear_trader_state(void);
/* generated wrapper: submenu_clearTraderState calls its typed function clear_trader_state directly (C values, no guest registers) */
static inline void call_submenu_clearTraderState(void) {
    clear_trader_state();
}

ChipTraderReward roll_chip_trader_reward(void);
GiveChipsResult give_chips_keeping_status(u32 chipIdx, u32 codeLetter, u32 count, u32 priorStatus);
BugfragTaking take_bugfrags(u32 amount);
void start_at_first_index(void);

void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);
/* generated wrapper: ow_bugfragTraderDrawScreen calls its typed function draw_bugfrag_trader_screen directly (C values, no guest registers) */
static inline void call_ow_bugfragTraderDrawScreen(u32 column,
                                                   Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object) {
    draw_bugfrag_trader_screen(column, object);
}

enum {
    CHATBOX_EXCHANGE_ACTIVE_FLAG = 0x80, /* chatbox flag: the exchange dialogue is running */
    CHATBOX_TRADE_CONFIRM_FLAG = 8,      /* chatbox flag: the trade may go ahead */
    TRADE_BUGFRAG_COST = 10,             /* BugFrags paid per trade */
    TRADE_RESULT_SCRIPT = 0xF,           /* script in TextScriptChipTrader86C580C */
    TRADER_RESULT_WAIT = 0x28,           /* value the trader state gets after a trade */
    LAST_MAP_OFFSET = 0xC                /* where the game state remembers the map */
};

/* The part of the game state that remembers the map, layout as this function uses it */
typedef struct {
    u8 pad_00[LAST_MAP_OFFSET];
    u16 LastMapId;
} GameStateLastMap;

/* Pay the BugFrags, give the rolled chip and start the result dialogue. */
static void perform_bugfrag_trade(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader, u32 *dest,
                                  u32 *and_run_chatbox_script_value) {
    /* Reset the trader state, then roll and hand out the reward chip */
    call_submenu_clearTraderState();
    ChipTraderReward rolled = roll_chip_trader_reward();
    eS200AC80.unk_04 = rolled.chip_id;
    eS200AC80.unk_06 = rolled.chip_code;
    give_chips_keeping_status(rolled.chip_id, rolled.chip_code, 1, 0);

    take_bugfrags(TRADE_BUGFRAG_COST);

    GameState *game_state = eToolkit.GameStatePtr;
    ((GameStateLastMap *)game_state)->LastMapId = game_state->MapId;
    start_at_first_index();

    /* Publish the chip ID and code for the dialogue text */
    Chatbox *text_args = eToolkit.ChatboxPtr;
    u32 chip_id = eS200AC80.unk_04;
    text_args->TextParam1 = chip_id;
    trader->unk_7C = chip_id;
    u32 chip_code = eS200AC80.unk_06;
    text_args->TextParam2 = chip_code;
    trader->unk_80 = chip_code;

    CopyByEightWordsResult words_result =
        reset_and_run_chatbox_script(TextScriptChipTrader86C580C, TRADE_RESULT_SCRIPT);
    *and_run_chatbox_script_value = words_result.carried_word;
    *dest = words_result.dest;

    /* Clear the pending reward and advance the trader state */
    eS200AC80.unk_30 = 0;
    eS200AC80.unk_04 = 0;
    eS200AC80.unk_06 = 0;
    trader->unk_06 = 0;
    trader->unk_05 = 0;
    trader->unk_0C = TRADER_RESULT_WAIT;
    trader->unk_09 = 1;
}

/* Per-frame step of the BugFrag trader's exchange while its dialogue runs.
 * Returns true only while the exchange is active and the trade is not yet confirmed.
 * dest is set from the last chatbox_runScript_impl call; it stays as it is when there is none.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
static bool bugfrag_trader_exchange(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader, u32 *dest,
                                    u32 *and_run_chatbox_script_value) {
    if (!call_chatbox_mask_eFlags2009F38_ow_bugfragTraderExchange(CHATBOX_EXCHANGE_ACTIVE_FLAG)) {
        if (call_chatbox_mask_eFlags2009F38_ow_bugfragTraderExchange(CHATBOX_TRADE_CONFIRM_FLAG)) {
            call_ow_bugfragTraderDrawScreen(trader->unk_74, trader);
            return true;
        }
        if (call_chatbox_GetState_8045F4C_ow_bugfragTraderExchange() == 0) {
            perform_bugfrag_trade(trader, dest, and_run_chatbox_script_value);
        }
    }
    call_ow_bugfragTraderDrawScreen(trader->unk_74, trader);
    return false;
}

/* ow_bugfragTraderExchange(r5 = trader state, r10 = toolkit) -> nz */
Next ow_bugfragTraderExchange(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    bool waiting = bugfrag_trader_exchange(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, saved_r5), &R1, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(waiting);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderSlideInTick_809A104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_809A104(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);

enum {
    CHATBOX_FLAG_SLIDE_HOLD = 0x80,    /* holds the slide-in while set ... */
    CHATBOX_FLAG_SLIDE_OVERRIDE = 0x8, /* ... unless this one is set too */
    TRADER_SCREEN_POS_STEP = 2,
    TRADER_SCREEN_POS_MAX = 0x20
};

/* layout as this function uses it: the slide position of the BugFrag trader screen,
 * kept in a gap of the cutscene state */
typedef struct {
    u8 pad_00[0x74];
    u32 ScreenPos;
} TraderSlideRecord;

/* Draw the BugFrag trader screen, advancing its slide-in by one step unless the
 * chatbox holds it.
 * Returns 0 once the slide has reached its end, 1 otherwise. */
static u32 update_bugfrag_trader_screen(CutsceneState *work) {
    TraderSlideRecord *slide = (TraderSlideRecord *)work;

    if (!call_chatbox_mask_eFlags2009F38_sub_809A104(CHATBOX_FLAG_SLIDE_OVERRIDE) ||
        call_chatbox_mask_eFlags2009F38_sub_809A104(CHATBOX_FLAG_SLIDE_HOLD)) {
        u32 pos = slide->ScreenPos + TRADER_SCREEN_POS_STEP;
        slide->ScreenPos = pos;

        if ((s32)pos >= TRADER_SCREEN_POS_MAX) {
            /* clamp to the final position and report that the slide is done */
            slide->ScreenPos = TRADER_SCREEN_POS_MAX;
            draw_bugfrag_trader_screen(slide->ScreenPos, (Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *)work);
            return 0;
        }
    }

    draw_bugfrag_trader_screen(slide->ScreenPos, (Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *)work);
    return 1;
}

/* ow_bugfragTraderSlideInTick_809A104(r5 = work struct) -> Z set when the slide has finished */
Next ow_bugfragTraderSlideInTick_809A104(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = update_bugfrag_trader_screen(G(CutsceneState, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderCountdownStep_809A138 ── */
void load_two_compressed_assets(void);
/* generated wrapper: loadTwoCompressedAssets calls its typed function load_two_compressed_assets directly (C values, no guest registers) */
static inline void call_loadTwoCompressedAssets(void) {
    load_two_compressed_assets();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_809A138(void) {
    reset_entity_records();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
BugfragsCheck get_protected_bugfrags(u32 arg1);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
IdRangePlacement place_id_range(u32 x, u32 y, u32 firstId, u32 preservedValue, u32 spriteBlock);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);

enum {
    FRAMES_PER_FRAG_TICK = 4,        /* the shown count drops once per this many countdown frames */
    TRADER_STATE_NEXT_SCREEN = 0x20, /* menu state entered when the countdown is over */
    TRADER_SPRITES_X = -0x30,
    TRADER_SPRITES_Y = 0x58,
    TRADER_FIRST_SPRITE_ID = 0,
    STEP_SET_UP_SCREEN = 0,
    STEP_DREW_SCREEN = 1
};

/* Advance the trader while EVENT_F6 is set: first run the countdown, ticking
 * the shown bugfrag count down every 4th frame; once it has expired, resync the
 * count and, if EVENT_F5 is set, set up the next screen from the record table.
 * Returns 0 after that setup (also reporting the cleared flag's bit mask and
 * byte address), 1 after drawing the trader screen. */
static u32 update_bugfrag_trader(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader,
                                 EmotionRecord *screen_records, u32 *cleared_flag_mask, u32 *cleared_flag_address) {
    EventFlagByte countdown_flag = story_flag_test_from_immediate(EVENT_F6 >> 8, EVENT_F6 & 0xFF);

    if ((countdown_flag.value & countdown_flag.mask) != 0) {
        u32 frames_left = trader->unk_0C - 1;

        if ((s32)trader->unk_0C > 0) {
            trader->unk_0C = frames_left;
            if (bios_divide(frames_left, FRAMES_PER_FRAG_TICK).remainder == 0) {
                --trader->unk_70;
            }
        } else {
            EventFlagByte setup_flag;

            trader->unk_70 = get_protected_bugfrags(countdown_flag.mask).bugfrags;

            setup_flag = story_flag_test_from_immediate(EVENT_F5 >> 8, EVENT_F5 & 0xFF);
            if ((setup_flag.value & setup_flag.mask) != 0) {
                EventFlagByte cleared;

                trader->unk_04 = TRADER_STATE_NEXT_SCREEN;
                call_loadTwoCompressedAssets();
                call_battle_resetEStructRecords_8046664_sub_809A138();
                /* the table has entries, so the starting offset and parameter are not used */
                walk_emotion_records(screen_records, 0, 0);
                set_fields_in_three_entries(trader->unk_7C, trader->unk_80, 0, 0);
                place_id_range(TRADER_SPRITES_X, TRADER_SPRITES_Y, TRADER_FIRST_SPRITE_ID, (uintptr_t)trader, 0);
                cleared = story_flag_clear_from_immediate(EVENT_F6 >> 8, EVENT_F6 & 0xFF);
                *cleared_flag_mask = cleared.mask;
                *cleared_flag_address = cleared.address;
                return STEP_SET_UP_SCREEN;
            }
        }
    }

    draw_bugfrag_trader_screen(trader->unk_74, trader);
    return STEP_DREW_SCREEN;
}

/* ow_bugfragTraderCountdownStep_809A138(r5 = trader work area) -> nz */
Next ow_bugfragTraderCountdownStep_809A138(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = update_bugfrag_trader(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5),
                               G(EmotionRecord, A_byte_8099E90), &R1, &R3);
    SET_FLAGS_NZ(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTrader_slideInFrame_809A1B4 ── */
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

enum {
    SLIDE_STEP_ow_bugfragTrader_slideInFrame_809A1B4 = 0x10, /* slide counter advance per frame */
    SLIDE_END_ow_bugfragTrader_slideInFrame_809A1B4 = 0x60,  /* slide counter value once fully slid in */
    SPRITE_X_BEHIND_SLIDE = 0x30,                            /* the sprites' x trails the slide counter by this much */
    SPRITE_Y = 0x58
};

typedef struct {
    bool flagSet;    /* whether EVENT_F5 is set */
    u32 flagMask;    /* EVENT_F5's bit in its flag byte */
    u32 flagAddress; /* address of EVENT_F5's flag byte */
} BugfragSlideResult;

/* One frame of the screen's slide-in.
 * Advances the slide counter (capped at its end position), moves the sprites along with it,
 * updates the entities and redraws the Bugfrag Trader screen.
 * Reports whether event flag EVENT_F5 is set. */
static BugfragSlideResult update_bugfrag_trader_slide(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader) {
    u32 slide = trader->unk_04 + SLIDE_STEP_ow_bugfragTrader_slideInFrame_809A1B4;

    if (slide > SLIDE_END_ow_bugfragTrader_slideInFrame_809A1B4) {
        /* Past the end of the slide: reload two trader fields and hold at the end position */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        trader->unk_06 = chatbox->TextParam1;
        trader->unk_05 = chatbox->TextParam2;
        slide = SLIDE_END_ow_bugfragTrader_slideInFrame_809A1B4;
    }
    trader->unk_04 = slide;

    /* x follows the slide, y is fixed */
    setPositionForIdRange3(slide - SPRITE_X_BEHIND_SLIDE, SPRITE_Y, 0, (uintptr_t)trader);
    run_all_update_handlers();
    update_estruct_sprites();
    draw_bugfrag_trader_screen(trader->unk_74, trader);

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_F5 >> 8, EVENT_F5 & 0xFF);
    BugfragSlideResult result;
    result.flagSet = (flag.value & flag.mask) != 0;
    result.flagMask = flag.mask;
    result.flagAddress = flag.address;
    return result;
}

/* ow_bugfragTrader_slideInFrame_809A1B4(r5 = trader state, r10 = toolkit) -> Z clear if EVENT_F5 is set;
 * the flag test leaves the flag's mask in r1 and the flag byte's address in r3 */
Next ow_bugfragTrader_slideInFrame_809A1B4(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    BugfragSlideResult result = update_bugfrag_trader_slide(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    R0 = result.flagSet;
    R1 = result.flagMask;
    R3 = result.flagAddress;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderSlideOutStep_809A1FC ── */
void run_all_update_handlers(void);
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
EStructLastValues update_estruct_sprites(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
BugfragsCheck get_protected_bugfrags(u32 arg1);
u32 chatbox_get_state(void);
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object);

enum {
    TRADER_SLIDE_STEP = 0x10,     /* slide distance removed each frame */
    TRADER_SPRITE_BASE_X = -0x30, /* sprite x once the slide offset is 0 */
    TRADER_SPRITE_Y = 0x58,
    TRADER_MIN_BUGFRAGS = 10,      /* bugfrags needed to be able to trade */
    TRADER_PROMPT_CHATBOX_FLAG = 8 /* chatbox flag that enables the trade availability check */
};

/* Per-frame update of the bugfrag trader screen.
 * Returns 1 if the chatbox flag is clear, 0 if it is set. */
static u32 update_bugfrag_trader_screen_sub_809A1FC(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader) {
    /* Lower the slide offset (unk_04), stopping at 0, and move the sprites with it. */
    s32 slide = trader->unk_04 - TRADER_SLIDE_STEP;
    if (slide < 0) {
        slide = 0;
    }
    trader->unk_04 = slide;
    /* The last argument is only handed back in the result, which is unused here. */
    setPositionForIdRange3(slide + TRADER_SPRITE_BASE_X, TRADER_SPRITE_Y, 0, 0);

    run_all_update_handlers();
    update_estruct_sprites();

    u32 prompt_flag = chatbox_mask_eFlags(TRADER_PROMPT_CHATBOX_FLAG);
    if (prompt_flag == 0) {
        /* Flag clear: just redraw, leaving the availability byte as it is. */
        draw_bugfrag_trader_screen(trader->unk_74, trader);
        return 1;
    }

    /* Trading is available (unk_09) only with enough bugfrags and an idle chatbox. */
    s32 bugfrags = get_protected_bugfrags(0).bugfrags;
    bool can_trade = bugfrags >= TRADER_MIN_BUGFRAGS && chatbox_get_state() == 0;
    trader->unk_09 = can_trade;
    draw_bugfrag_trader_screen(trader->unk_74, trader);
    return 0;
}

/* ow_bugfragTraderSlideOutStep_809A1FC(r5 = trader screen state) -> nz (Z set when chatbox flag 8 is set) */
Next ow_bugfragTraderSlideOutStep_809A1FC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R0 = update_bugfrag_trader_screen_sub_809A1FC(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9;
    /* The sprite update changes r8 and r12: the original ends with the entry r8 in r1 and r12 intact. */
    R1 = saved_r8, R12 = saved_r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── event_playPetEffectAndReloadGfx ── */
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
void copy_init_data_blocks(void);
void load_map_gfx_tiles(u32 *queue_word);
EffectInitFlags init_effect_state_with_flags(bool carry, bool overflow);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
void clear_effect_active_flag(void);
u32 ack_new_flag_byte(void);

enum {
    SCENE_PET_EFFECT = 1, /* PET effect this event routine plays */
    LOOKUP_ENTRY_COUNT = 6,
    LOOKUP_ENTRY_SIZE = 8,
    LOOKUP_TABLE_SIZE = LOOKUP_ENTRY_COUNT * LOOKUP_ENTRY_SIZE
};

/* event_playPetEffectAndReloadGfx: 0809A260-0809A2DC THUMB, bn6f asm28_0.s:1346
 * Plays a PET effect, reloads the effect graphics, and clears the effect state.
 * Returns what acknowledging the new-event flag leaves behind.
 * queue_word is set from the last load_map_gfx call; it stays as it is when there is none. */
static u32 play_pet_effect_and_reload_gfx(u32 sound_arg, u32 *queue_word) {
    PetEffectFlags pet_flags = do_pet_effect(SCENE_PET_EFFECT, sound_arg);
    copy_init_data_blocks();
    load_map_gfx_tiles(queue_word);
    EffectInitFlags effect_flags = init_effect_state_with_flags(pet_flags.carry, pet_flags.overflow);
    init_work_area(effect_flags.carry, effect_flags.overflow);
    clear_effect_active_flag();
    return ack_new_flag_byte();
}

/* Result of the table lookup at sub_809A284. Every register the code after the
 * label leaves behind is carried here so the adapter can write it. */

/* sub_809A284 (entered mid-function): read the game-state key (bytes 4 and 5 of the
 * game state, high byte first) and scan the 6-entry table at byte_809A2AC
 * (8 bytes per entry: a u32 key, then a u8 value). */
PetEffectLookup lookup_pet_effect_value(void) {
    PetEffectLookup result = {0};
    GameState *game_state = eToolkit.GameStatePtr;
    u32 key = (game_state->MapGroup << 8) | game_state->MapNumber;
    const Rec_byte_809A2AC *entry = byte_809A2AC;
    u32 offset = 0;

    result.game_state = (uintptr_t)game_state;
    while (offset < LOOKUP_TABLE_SIZE) {
        if (entry->unk_00 == key) {
            result.value = entry->unk_04;
            result.entry = (uintptr_t)entry;
            result.offset = offset;
            return result;
        }
        entry += 1;
        offset += LOOKUP_ENTRY_SIZE;
    }
    /* No match: the loop ran past the end of the table. */
    result.value = key;
    result.entry = (uintptr_t)entry;
    result.offset = offset;
    return result;
}

/* Head entry: the original ends with mov r0, #0 and pop {r4-r7, pc}. */
Next event_playPetEffectAndReloadGfx(void) {
    R1 = play_pet_effect_and_reload_gfx(R2, &R3);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Mid-function entry: nothing was pushed for this entry, and the code after the label
 * ends with mov pc, lr, so it returns with RETURN_TO_CALLER(). Every exit ends on an
 * equal comparison (Z set), so the flags are set from an equal compare. */
Next sub_809A284(void) {
    PetEffectLookup found = lookup_pet_effect_value();
    R1 = found.value;
    R2 = found.entry;
    R3 = found.game_state;
    R4 = found.offset;
    SET_FLAGS_CMP(found.offset, found.offset);
    RETURN_TO_CALLER();
}

/* ── screen_loadInitGraphics_809A2DC ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load this screen's graphics from its init-refs list: 0x20 bytes into the
 * work-RAM buffer at unk_3001B20 and 0x220 bytes into VRAM at 0x600D000. */
CopyListResult load_init_graphics(void) {
    /* The list is not empty, so its entries replace both starting values. */
    return process_copy_list(byte_809A2EC);
}

Next screen_loadInitGraphics_809A2DC(void) {
    CopyListResult result = load_init_graphics();
    RETURN_TO_CALLER();
}

/* ── loadTwoCompressedAssets ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Decompress the two compressed assets listed in initRefs_809A318
 * (comp_86C7980 and comp_86C73D8) and copy each to its destination. */
void load_two_compressed_assets(void) {
    /* The other two arguments are only carried values, replaced by the list's entries. */
    process_copy_list(initRefs_809A318);
}

/* loadTwoCompressedAssets() */
Next loadTwoCompressedAssets(void) {
    load_two_compressed_assets();
    RETURN_TO_CALLER();
}

/* ── ow_loadBugFragTraderGfx_809A334 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load the bug-fragment trader's graphics. The init table at initRefs_809A344
 * holds two {source, destination, size} records, NULL-terminated, which
 * process_copy_list works through. The two scratch values are the ones the
 * copy loop takes in and hands back. */
CopyListResult load_bug_frag_trader_graphics(void) {
    return process_copy_list(initRefs_809A344);
}

/* ow_loadBugFragTraderGfx_809A334(): no arguments. */
Next ow_loadBugFragTraderGfx_809A334(void) {
    CopyListResult result = load_bug_frag_trader_graphics();
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderDrawScreen ── */
/* Bugfrag Trader screen layout (tiles) and its text rendering settings */
enum {
    TRADER_PANEL_WIDTH_ow_bugfragTraderDrawScreen = 9,
    TRADER_PANEL_HEIGHT_ow_bugfragTraderDrawScreen = 5,
    TRADER_LABEL_ROW = 2,
    TRADER_LABEL_WIDTH = 7,
    TRADER_LABEL_HEIGHT = 2,
    TRADER_TEXT_ENTRY_ow_bugfragTraderDrawScreen = 0x40,
    TRADER_TEXT_VRAM_ow_bugfragTraderDrawScreen = 0x600D400,
    TRADER_TEXT_WIDTH_ow_bugfragTraderDrawScreen = 7,
    TRADER_TEXT_LINES_ow_bugfragTraderDrawScreen = 1,
    TRADER_TEXT_PALETTE_OFFSET_ow_bugfragTraderDrawScreen = 4
};

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Draw the Bugfrag Trader screen: copy its two background tile blocks and render its text.
 * `column` is the left tile column of the layout; `object` is the caller's work struct. */
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object) {
    S200A220 *unk200a220 = eToolkit.Unk200a220_Ptr;
    unk200a220->Unk_08 = object->unk_70;

    /* panel at the top of the screen */
    copy_background_tile_block(column, 0, 0, bugFragTraderTilemap_86C54D4,
                               TRADER_PANEL_WIDTH_ow_bugfragTraderDrawScreen,
                               TRADER_PANEL_HEIGHT_ow_bugfragTraderDrawScreen);

    /* tile label, one column in and two rows down */
    copy_background_tile_block(column + 1, TRADER_LABEL_ROW, 0, byte_8099E5C, TRADER_LABEL_WIDTH, TRADER_LABEL_HEIGHT);

    /* the trader's text, drawn with the 86A5D60 font */
    render_text_entry(TextScriptChipTrader86C580C, TRADER_TEXT_ENTRY_ow_bugfragTraderDrawScreen, A_unk_200EF40,
                      TRADER_TEXT_VRAM_ow_bugfragTraderDrawScreen, TRADER_TEXT_WIDTH_ow_bugfragTraderDrawScreen,
                      TRADER_TEXT_LINES_ow_bugfragTraderDrawScreen, A_textFontGlyphTiles_86A5D60,
                      TRADER_TEXT_PALETTE_OFFSET_ow_bugfragTraderDrawScreen);
}

/* ow_bugfragTraderDrawScreen(r0 = tile column, r5 = work struct, r10 = toolkit) */
Next ow_bugfragTraderDrawScreen(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_bugfrag_trader_screen(R0, G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    R4 = saved_r4; /* the callees may leave these changed; the original restores them */
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── loadGfxAndSetWord74_809A3BC ── */
CopyListResult load_bug_frag_trader_graphics(void);

/* Cutscene state, layout as this function uses it: the word at 0x74 falls in a gap of CutsceneState. */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
} BugFragTraderCutsceneRecord;

enum { BUG_FRAG_TRADER_INITIAL_WORD = 0x20 };

/* Load the BugFrag trader graphics, then initialise the cutscene state's word at 0x74.
 * Returns the graphics loader's result, which the caller of this function can still observe. */
static CopyListResult load_bug_frag_trader_and_init(CutsceneState *cutscene) {
    CopyListResult load = load_bug_frag_trader_graphics();
    ((BugFragTraderCutsceneRecord *)cutscene)->unk_74 = BUG_FRAG_TRADER_INITIAL_WORD;
    return load;
}

/* Flags: nz from r0, c and v from the load's last addition. */
Next loadGfxAndSetWord74_809A3BC(void) {
    CopyListResult load = load_bug_frag_trader_and_init(G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_ADD(load.flag_lhs, load.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipTrader_stepValue74Down_809A3CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);

enum { TRADER_SCROLL_STEP = 2, TRADER_SCROLL_FLOOR = 0x15 };

/* Step the trader menu's scroll position down, clamped to its floor.
 * Redraws the trader tiles and text either way.
 * Returns 1 if the scroll is still above the floor, else 0. */
static u32 advance_trader_scroll(Rec_chip_trader_menu_step_traderObj *menu, u16 *text_archive) {
    s32 scroll = menu->unk_74 - TRADER_SCROLL_STEP;
    menu->unk_74 = scroll;

    if (scroll > TRADER_SCROLL_FLOOR) {
        draw_trader_tiles_and_text(scroll, menu, text_archive);
        return 1;
    }

    scroll = TRADER_SCROLL_FLOOR;
    menu->unk_74 = scroll;
    draw_trader_tiles_and_text(scroll, menu, text_archive);
    return 0;
}

/* chipTrader_stepValue74Down_809A3CC(r5 = menu) -> r0 (0 or 1), flags from the r0 result */
Next chipTrader_stepValue74Down_809A3CC(void) {
    R0 = advance_trader_scroll(G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipTrader_runScriptAndDraw_809A3EC ── */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);

/* layout as this function uses it: the trader object's chat script index, in a gap of its record */
typedef struct {
    u8 pad_00[8];
    u32 ScriptIndex;
} TraderChatRecord;

/* Start the trader chat: run the trader's chat script, then draw the trader tiles
 * and text. Returns 0. */
static u32 start_trader_chat(Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive) {
    u32 script_index = ((const TraderChatRecord *)trader)->ScriptIndex;
    chatbox_runScript_impl(TextScriptChipTrader86C580C, script_index);

    draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
    return 0;
}

/* chipTrader_runScriptAndDraw_809A3EC(r5 = trader object) -> r0 = 0 (original returns 0 with Z set) */
Next chipTrader_runScriptAndDraw_809A3EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = start_trader_chat(G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipTrader_waitFlag8ThenRunScript33_809A404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);
/* generated wrapper: menu_drawTraderTilesAndText_809A80C calls its typed function draw_trader_tiles_and_text directly (C values, no guest registers) */
static inline void call_menu_drawTraderTilesAndText_809A80C_sub_809A404(u32 tile_column,
                                                                        Rec_chip_trader_menu_step_traderObj *trader) {
    draw_trader_tiles_and_text(tile_column, trader, G(u16, A_eTextScript2033404));
}

u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    CHATBOX_TRADER_PROMPT_FLAG = 8, /* chatbox flag that lets the prompt start */
    TRADER_PROMPT_SCRIPT = 0x33,    /* script in the chip trader's text archive */
    TRADER_EVENT_FLAG_HIGH = 0x17,  /* event flag 0x1725, cleared when the script starts */
    TRADER_EVENT_FLAG_LOW = 0x25,
    TRADER_STEP_AFTER_SCRIPT_START = 8,
};

typedef struct {
    u32 done; /* 1 when the prompt is over, 0 while still running */
    bool carry, overflow;
    bool flags_kept; /* carry and overflow stay as the redraw left them */
} TraderChipTickResult;

/* Trader chip prompt: each tick redraws the trader, then checks chatbox flag 8.
 * If it is clear, the prompt is done. If the chatbox is busy, it clears the trader's
 * "script started" byte. If the chatbox is idle, it starts the trader's chip script,
 * clears event flag 0x1725, stores the next step and marks the script as started.
 * Only that last path fills in the two values left behind for the caller. */
static TraderChipTickResult trader_chip_tick(Rec_chip_trader_menu_step_traderObj *trader, u32 *step_offset_left,
                                             u32 *flag_address_left) {
    TraderChipTickResult result = {0, false, false, false};

    call_menu_drawTraderTilesAndText_809A80C_sub_809A404(trader->unk_74, trader);

    if (chatbox_mask_eFlags(CHATBOX_TRADER_PROMPT_FLAG) == 0) {
        result.done = 1;
        result.flags_kept = true;
        return result;
    }

    if (chatbox_get_state() != 0) {
        trader->unk_09 = 0;
        /* as the comparison of the chatbox state with 0 leaves them */
        result.carry = true;
        return result;
    }

    chatbox_runScript_impl(TextScriptChipTrader86C580C, TRADER_PROMPT_SCRIPT);
    EventFlagByte flag = story_flag_clear_from_immediate(TRADER_EVENT_FLAG_HIGH, TRADER_EVENT_FLAG_LOW);
    trader->unk_84 = TRADER_STEP_AFTER_SCRIPT_START;
    trader->unk_09 = 1;

    /* carry and overflow stay clear after the flag's address calculation */
    *step_offset_left = __builtin_offsetof(Rec_chip_trader_menu_step_traderObj, unk_84);
    *flag_address_left = flag.address;
    return result;
}

/* chipTrader_waitFlag8ThenRunScript33_809A404(r5 = trader object) -> r0 = 1 when done, 0 while still running */
Next chipTrader_waitFlag8ThenRunScript33_809A404(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    TraderChipTickResult result = trader_chip_tick(G(Rec_chip_trader_menu_step_traderObj, R5), &R1, &R3);
    R0 = result.done;
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry | (CARRY_FLAG() & result.flags_kept);
    cpu.v = result.overflow | (OVERFLOW_FLAG() & result.flags_kept);
    RETURN_TO_CALLER();
}

/* ── chipTrader_waitChatboxFlagOrBCancel_809A44C ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* Chip trader menu step. */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 hide_chatbox_visible(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void set_chatbox_var4c_from_table(Rec_chip_trader_menu_step_traderObj *base);

enum {
    EVENT_1725_HIGH_chipTrader_waitChatboxFlagOrBCancel_809A44C = 0x17, /* event flag 0x1725, high byte */
    EVENT_1725_LOW_chipTrader_waitChatboxFlagOrBCancel_809A44C = 0x25,  /* event flag 0x1725, low byte */
    TRADER_CANCEL_BUTTON = 0x02,                                        /* B in the pad's pressed buttons */
    TRADER_CANCELLED = 1,                                               /* trader byte +9 after B */
    CHATBOX_READY_FLAG = 8,            /* chatbox event flag that starts the dialogue */
    CHIP_TRADER_DIALOGUE_SCRIPT = 0x35 /* script in the chip trader archive */
};

#define COUNTDOWN_SIGNED_MIN 0x80000000u /* the only value whose decrement overflows */

typedef struct {
    u32 idle; /* 1 when nothing was shown, 0 when the frame was consumed */
    bool carry;
    bool overflow;
    bool keep_script_flags; /* carry and overflow stay as the dialogue script left them */
} ChipTraderStepResult;

/* Draws the trader menu. While event 1725 is set, counts the trader's countdown down and lets B cancel.
 * Otherwise, or without B, starts the trader dialogue once the chatbox is ready.
 * The last bit test and the flag byte's address are stored before the script runs, which may replace them. */
static ChipTraderStepResult chip_trader_menu_step(Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive,
                                                  u16 *dialogue_archive, const u32 *drawn_sound_param,
                                                  u32 *last_bit_test, u32 *flag_byte_address) {
    ChipTraderStepResult result;

    draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);

    EventFlagByte event = story_flag_test_from_immediate(EVENT_1725_HIGH_chipTrader_waitChatboxFlagOrBCancel_809A44C,
                                                         EVENT_1725_LOW_chipTrader_waitChatboxFlagOrBCancel_809A44C);
    *last_bit_test = event.mask;
    *flag_byte_address = event.address;
    result.carry = false;
    result.overflow = false;
    result.keep_script_flags = false;

    if ((event.value & event.mask) != 0) {
        u32 countdown = trader->unk_84;
        if (countdown != 0) {
            trader->unk_84 = countdown - 1;
            result.carry = true;
            result.overflow = countdown == COUNTDOWN_SIGNED_MIN;
        }

        /* B pressed: play the cancel sound and hide the chatbox. */
        u32 cancel_pressed = eToolkit.JoypadPtr->Pressed & TRADER_CANCEL_BUTTON;
        *last_bit_test = cancel_pressed;
        if (cancel_pressed != 0) {
            trader->unk_09 = TRADER_CANCELLED;
            /* The sound call takes the parameter as the drawing left it. */
            SoundQueueFlags sound = play_sound_effect(SOUND_UNSELECT_68, *drawn_sound_param);
            u32 sum = sound.lhs + sound.rhs;
            result.carry = sum < sound.lhs;
            result.overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
            hide_chatbox_visible();
            result.idle = 0;
            return result;
        }
    }

    /* Chatbox not ready: the trader stays idle. */
    if (chatbox_mask_eFlags(CHATBOX_READY_FLAG) == 0) {
        result.idle = 1;
        return result;
    }

    /* Start the chip trader dialogue script. */
    trader->unk_88 = eToolkit.ChatboxPtr->TextParam1;
    set_chatbox_var4c_from_table(trader);
    CopyByEightWordsResult words_result = reset_and_run_chatbox_script(dialogue_archive, CHIP_TRADER_DIALOGUE_SCRIPT);
    *flag_byte_address = words_result.carried_word;
    *last_bit_test = words_result.dest;
    trader->unk_09 = 0;
    result.carry = false;
    result.overflow = false;
    result.keep_script_flags = true;
    result.idle = 0;
    return result;
}

/* chipTrader_waitChatboxFlagOrBCancel_809A44C: r5 = trader object. Returns r0 = 0 or 1 with flags set from it. */
Next chipTrader_waitChatboxFlagOrBCancel_809A44C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChipTraderStepResult result =
        chip_trader_menu_step(G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404),
                              G(u16, A_TextScriptChipTrader86C580C), &R2, &R1, &R3);
    R0 = result.idle;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry | (result.keep_script_flags & CARRY_FLAG());
    cpu.v = result.overflow | (result.keep_script_flags & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chipTrader_raiseDrawValueTo20_809A4B8 ── */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    HOLD_OVERRIDE_CHATBOX_FLAG = 0x08, /* while set, the menu keeps advancing */
    HOLD_REQUEST_CHATBOX_FLAG = 0x80,  /* while set (and no override), the menu holds still */
    TRADER_MENU_TIMER_STEP = 2,
    TRADER_MENU_TIMER_END = 0x20
};

/* Advances the trader menu by one step and draws it. The counter (unk_74 of the menu
 * object) moves forward unless the hold-request chatbox flag is set while the override
 * flag is clear, in which case the current frame is only redrawn. Once the counter
 * reaches its end value it is clamped there and the menu is finished.
 * Returns 0 when finished, 1 while still running. */
static u32 update_trader_menu(Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive) {
    bool hold_frame = false;

    if (chatbox_mask_eFlags(HOLD_OVERRIDE_CHATBOX_FLAG) == 0) {
        hold_frame = chatbox_mask_eFlags(HOLD_REQUEST_CHATBOX_FLAG) != 0;
    }

    if (!hold_frame) {
        u32 timer = trader->unk_74 + TRADER_MENU_TIMER_STEP;
        trader->unk_74 = timer;

        if ((s32)timer >= TRADER_MENU_TIMER_END) {
            trader->unk_74 = TRADER_MENU_TIMER_END;
            draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
            return 0;
        }
    }

    draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
    return 1;
}

/* chipTrader_raiseDrawValueTo20_809A4B8(r5 = menu object) -> r0 = 1 while running, 0 when finished */
Next chipTrader_raiseDrawValueTo20_809A4B8(void) {
    R0 = update_trader_menu(G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── mysteryData_clearFlagsAndInitEffects_809A4EC ── */
enum {
    MYSTERY_DATA_FIRST_EVENT_FLAG = 0x00F5,
    MYSTERY_DATA_SECOND_EVENT_FLAG = 0x1725,
    MYSTERY_DATA_PET_EFFECT = 1 /* PET effect index queued for this setup step */
};

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
void copy_init_data_blocks(void);
void load_map_gfx_tiles(u32 *queue_word);
void init_effect_state(void);
void init_struct_2001010(void);
void clear_effect_active_flag(void);
u32 ack_new_flag_byte(void);

typedef struct {
    u32 status;            /* always 0 */
    u32 ack_result;        /* left by acknowledging the new-flag byte */
    PetEffectFlags effect; /* carry and overflow left by the PET effect */
} MysteryDataSetupResult;

/* Clear two event flags, run the PET effect setup, reload graphics, reset the
 * effect state, and acknowledge the new-flag byte.
 * queue_word is set from the last load_map_gfx call; it stays as it is when there is none. */
static MysteryDataSetupResult mysteryData_clearFlagsAndInitEffects(u32 sound_arg, u32 *queue_word) {
    MysteryDataSetupResult result;

    story_flag_clear_from_immediate(MYSTERY_DATA_FIRST_EVENT_FLAG >> 8, MYSTERY_DATA_FIRST_EVENT_FLAG & 0xFF);
    story_flag_clear_from_immediate(MYSTERY_DATA_SECOND_EVENT_FLAG >> 8, MYSTERY_DATA_SECOND_EVENT_FLAG & 0xFF);

    result.effect = do_pet_effect(MYSTERY_DATA_PET_EFFECT, sound_arg);
    copy_init_data_blocks();
    load_map_gfx_tiles(queue_word);
    init_effect_state();
    init_struct_2001010();
    clear_effect_active_flag();
    result.ack_result = ack_new_flag_byte();

    result.status = 0;
    return result;
}

/* mysteryData_clearFlagsAndInitEffects_809A4EC: r2 -> r0, r1, nz, c, v */
Next mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    MysteryDataSetupResult result = mysteryData_clearFlagsAndInitEffects(R2, &R3);
    R0 = result.status;
    R1 = result.ack_result;
    SET_FLAGS_NZ(R0);
    cpu.c = result.effect.carry;
    cpu.v = result.effect.overflow;
    RETURN_TO_CALLER();
}

/* ── menu_tickBugFragTraderStep_809A520 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520
call_menu_drawTraderTilesAndText_809A80C_sub_809A520(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520){
        R1, R2, R3, R4, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result_sub_809A520;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_809A520 call_chatbox_mask_eFlags2009F38_sub_809A520(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_809A520){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r0;
} call_chatbox_GetState_8045F4C_result_sub_809A520;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_sub_809A520 call_chatbox_GetState_8045F4C_sub_809A520(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_sub_809A520){R0};
}

typedef struct {
    u32 r0, r1, r2, r3;
    u8 *r4;
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_sub_813D48C_result;
/* register form: generated wrapper: sub_813D48C has no typed C interface yet */
static inline call_sub_813D48C_result call_sub_813D48C(u32 r0, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_813D48C);
    return (call_sub_813D48C_result){R0, R1, R2, R3, G(u8, R4), R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7;
} call_GiveChips_result_sub_809A520;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result_sub_809A520 call_GiveChips_sub_809A520(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result_sub_809A520){R2, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r3, r4, r6, r8, r9, r10, r11, r12;
} call_GiveItem_result_sub_809A520;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result_sub_809A520 call_GiveItem_sub_809A520(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9,
                                                                         u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result_sub_809A520){R2, R3, R4, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7;
} call_GiveBugfrags_result_sub_809A520;
/* register form: generated wrapper: GiveBugfrags has no typed C interface yet */
static inline call_GiveBugfrags_result_sub_809A520 call_GiveBugfrags_sub_809A520(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveBugfrags);
    return (call_GiveBugfrags_result_sub_809A520){R2, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r8, r9, r10, r11, r12;
} call_sub_803F798_result_sub_809A520;
/* register form: generated wrapper: enterLoc803F7A2WithR4Zero_803F798 has no typed C interface yet */
static inline call_sub_803F798_result_sub_809A520 call_sub_803F798_sub_809A520(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5,
                                                                               u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                                               u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(enterLoc803F7A2WithR4Zero_803F798);
    return (call_sub_803F798_result_sub_809A520){R2, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r5, r10;
} call_sub_803F9E4_result_sub_809A520;
/* register form: generated wrapper: save_writeInfoTextBlock_803F9E4 has no typed C interface yet */
static inline call_sub_803F9E4_result_sub_809A520 call_sub_803F9E4_sub_809A520(u32 r8, u32 r9, u32 r11, u32 r12) {
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_writeInfoTextBlock_803F9E4);
    return (call_sub_803F9E4_result_sub_809A520){R1, R2, R3, R5, R10};
}

typedef struct {
    u32 r3, r5, r10;
    bool c, v;
} call_PlaySoundEffect_result_sub_809A520;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_809A520 call_PlaySoundEffect_sub_809A520(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_809A520){R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: get_bugfragTraderCost has no typed C interface yet */
static inline u32 call_get_bugfragTraderCost(u32 r5) {
    R5 = r5;
    GUEST_CALL(get_bugfragTraderCost);
    return R0;
}

/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_sub_809A520(u32 archive, u32 script_idx, u32 *and_run_chatbox_script_value) {
    *and_run_chatbox_script_value = reset_and_run_chatbox_script((u16 *)(uintptr_t)archive, script_idx).carried_word;
}

/* Wait for the trader prompt, then handle the player's choice and reward.
 * and_run_chatbox_script_value is set from the last chatbox_runScript_impl call; it stays as it is when there is none. */
static u32 update_bugfrag_trader_sub_809A520(u32 menu, u32 *scriptOffset, u32 *and_run_chatbox_script_value) {
    call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520 draw =
        call_menu_drawTraderTilesAndText_809A80C_sub_809A520(LD32(menu + 0x74), menu);

    if (call_chatbox_mask_eFlags2009F38_sub_809A520(0x80).z || call_chatbox_mask_eFlags2009F38_sub_809A520(0x20).z) {
        return 1;
    }

    if (call_chatbox_GetState_8045F4C_sub_809A520().r0 != 0) {
        call_chatbox_runScript_sub_809A520(A_TextScriptChipTrader86C580C, 0x33, and_run_chatbox_script_value);
        ST32(menu + 0x84, 8);
        ST8(menu + 9, 0);
        *scriptOffset = 0x84;
        return 0;
    }

    call_sub_813D48C_result reward =
        call_sub_813D48C(LD32(menu + 0x88), menu, draw.r6, draw.r8, draw.r9, draw.r11, draw.r12);

    if (reward.r0 == 0 || reward.r0 == 2) {
        call_chatbox_runScript_sub_809A520(A_TextScriptChipTrader86C580C, 0x36, and_run_chatbox_script_value);
        ST8(menu + 9, 2);
        return 0;
    }

    u32 rewardId = reward.r2;
    u32 rewardScript;
    u32 grantResult = reward.r2;
    u8 *itemList = reward.r4;
    u32 itemIndex = reward.r6;

    switch (reward.r1) {
    case 1: {
        /* Item 0x86 awards every item in the bundle. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = rewardId;

        if (rewardId == 0x86) {
            itemList = byte_809A628;
            itemIndex = 0;
        }

        for (;;) {
            u32 item = rewardId;
            if (rewardId == 0x86) {
                item = itemList[itemIndex];
                if (item == 0xFF) {
                    break;
                }
            }

            call_GiveItem_result_sub_809A520 given =
                call_GiveItem_sub_809A520(item, 1, menu, reward.r7, reward.r9, reward.r11, reward.r12);
            grantResult = given.r2;
            reward.r8 = given.r8;
            reward.r9 = given.r9;
            reward.r11 = given.r11;
            reward.r12 = given.r12;

            if (rewardId != 0x86) {
                break;
            }
            ++itemIndex;
        }

        rewardScript = 0x38;
        break;
    }

    case 2: {
        /* The reward value is the number of BugFrags. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = rewardId;
        grantResult = call_GiveBugfrags_sub_809A520(rewardId).r2;
        rewardScript = 0x39;
        break;
    }

    default: {
        /* Keep the chip and its code for the reward display. */
        u32 chipCode = reward.r3;
        ST32(menu + 0x7C, rewardId);
        ST32(menu + 0x80, chipCode);

        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = rewardId;
        chatbox->TextParam2 = chipCode;
        grantResult = call_GiveChips_sub_809A520(rewardId, chipCode, 1).r2;
        rewardScript = 0x37;
        break;
    }
    }

    ST32(menu + 0x8C, rewardScript);

    /* Record the current map before committing the trade. */
    GameState *gameState = eToolkit.GameStatePtr;
    ST16((u32)(uintptr_t)gameState + oGameState_LastMapGroup, gameState->MapId);

    call_sub_803F798_result_sub_809A520 saved =
        call_sub_803F798_sub_809A520(0x8C, grantResult, (u32)(uintptr_t)gameState, (u32)(uintptr_t)itemList, menu,
                                     itemIndex, reward.r7, reward.r8, reward.r9, reward.r11, reward.r12);
    call_sub_803F9E4_result_sub_809A520 committed =
        call_sub_803F9E4_sub_809A520(saved.r8, saved.r9, saved.r11, saved.r12);

    menu = committed.r5;
    ST8(menu + 9, 1);
    call_PlaySoundEffect_sub_809A520(SOUND_UNK_8A, saved.r2);

    /* Initialize the trader animation and cost display. */
    u32 cost = call_get_bugfragTraderCost(menu);
    ST16(menu + 0x1A, cost);

    u32 traderType = LD32(menu + 0x88);
    ST16(menu + 0x0E, off_809A624[traderType]);
    ST16(menu + 0x0C, 10);

    u32 tens = (u32)bios_divide(cost, 10).quotient;
    ST8(menu + 0x0F, tens);
    return 0;
}

Next menu_tickBugFragTraderStep_809A520(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = update_bugfrag_trader_sub_809A520(R5, &R1, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── init_stepCountdownAndSceneSetup ── */
void load_two_compressed_assets(void);
/* generated wrapper: loadTwoCompressedAssets calls its typed function load_two_compressed_assets directly (C values, no guest registers) */
static inline void call_loadTwoCompressedAssets_init_stepCountdownAndSceneSetup(void) {
    load_two_compressed_assets();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_init_stepCountdownAndSceneSetup(void) {
    reset_entity_records();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
StoredValueResult read_stored_value(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
IdRangePlacement place_id_range(u32 x, u32 y, u32 firstId, u32 preservedValue, u32 spriteBlock);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);

enum {
    SCENE_PARAM_SET_UP = 0x20,
    SPRITE_GROUP_X_init_stepCountdownAndSceneSetup = -0x30,
    SPRITE_GROUP_Y_init_stepCountdownAndSceneSetup = 0x58,
};

/* The chip trader's fields in the scene object that CutsceneState does not describe,
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 Countdown; /* 0x0C */
    u8 pad_0E[0x62];
    u32 ShownBugFrags; /* 0x70 */
    u32 TileColumn;    /* 0x74 */
    u8 pad_78[0x4];
    u32 EntryFieldA; /* 0x7C */
    u32 EntryFieldB; /* 0x80 */
} TraderCountdownFields;

/* Draws the trader tiles and text for this scene. */
static void draw_trader_screen(CutsceneState *scene, u16 *text_archive) {
    TraderCountdownFields *trader = (TraderCountdownFields *)scene;
    draw_trader_tiles_and_text(trader->TileColumn, (Rec_chip_trader_menu_step_traderObj *)scene, text_archive);
}

/* init_stepCountdownAndSceneSetup (0809A630): once the countdown event flag F6 is set,
 * tick a countdown and drain the shown BugFrag count each step. When the countdown
 * runs out, set up the scene and clear F6. Otherwise, draw the trader tiles and text.
 * Returns 0 after the scene setup, 1 when only drawing.
 * The scene setup also reports the mask and byte address of the cleared flag. */
static u32 step_countdown_and_scene_setup(CutsceneState *scene, u16 *text_archive, EmotionRecord *emotion_table,
                                          u32 *flag_mask, u32 *flag_address) {
    TraderCountdownFields *trader = (TraderCountdownFields *)scene;

    /* Nothing to step unless event flag F6 is set. */
    EventFlagByte countdown_flag = story_flag_test_from_immediate(0, EVENT_F6);
    if ((countdown_flag.value & countdown_flag.mask) == 0) {
        draw_trader_screen(scene, text_archive);
        return 1;
    }

    if (trader->Countdown != 0) {
        /* Still counting down: tick the timer and drain the shown count. */
        trader->Countdown--;
        trader->ShownBugFrags -= scene->CutsceneScript4PauseTimer;
        draw_trader_screen(scene, text_archive);
        return 1;
    }

    /* Countdown finished: show the stored count and check flag F5. */
    trader->ShownBugFrags = read_stored_value().value;
    EventFlagByte setup_flag = story_flag_test_from_immediate(0, EVENT_F5);
    if ((setup_flag.value & setup_flag.mask) == 0) {
        draw_trader_screen(scene, text_archive);
        return 1;
    }

    /* Set up the scene: assets, E-struct records, table entries and sprite position. */
    scene->CutsceneParam32 = SCENE_PARAM_SET_UP;
    call_loadTwoCompressedAssets_init_stepCountdownAndSceneSetup();
    call_battle_resetEStructRecords_8046664_init_stepCountdownAndSceneSetup();
    walk_emotion_records(emotion_table, 0, 0);
    set_fields_in_three_entries(trader->EntryFieldA, trader->EntryFieldB, 0, 0);
    place_id_range(SPRITE_GROUP_X_init_stepCountdownAndSceneSetup, SPRITE_GROUP_Y_init_stepCountdownAndSceneSetup, 0,
                   (uintptr_t)scene, 0);

    /* The scene is set up, so clear F6. */
    EventFlagByte cleared_flag = story_flag_clear_from_immediate(0, EVENT_F6);
    *flag_mask = cleared_flag.mask;
    *flag_address = cleared_flag.address;
    return 0;
}

/* Thin adapter: the object pointer comes in r5, the result goes to r0. */
Next init_stepCountdownAndSceneSetup(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = step_countdown_and_scene_setup(G(CutsceneState, R5), G(u16, A_eTextScript2033404),
                                        G(EmotionRecord, A_byte_8099E90), &R1, &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_updateChatboxProgressSprites ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_object_updateChatboxProgressSprites(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);
/* generated wrapper: menu_drawTraderTilesAndText_809A80C calls its typed function draw_trader_tiles_and_text directly (C values, no guest registers) */
static inline void call_menu_drawTraderTilesAndText_809A80C_object_updateChatboxProgressSprites(
    u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader) {
    draw_trader_tiles_and_text(tile_column, trader, G(u16, A_eTextScript2033404));
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

enum {
    CHATBOX_SLIDE_STEP = 0x10,
    CHATBOX_SLIDE_MAX = 0x60,
    CHATBOX_SPRITE_X_ORIGIN = 0x30, /* sprite x is the slide offset minus this */
    CHATBOX_SPRITE_Y = 0x58,
    CHATBOX_FIRST_SPRITE_ID_object_updateChatboxProgressSprites = 0,
    CHATBOX_EVENT_FLAG_HIGH = 0,
    CHATBOX_EVENT_FLAG_LOW = 0xF5 /* EVENT_F5 */
};

/* The start of the object, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 slide;       /* slide-in offset of the sprites */
    u8 textParam2;  /* copy of the chatbox's TextParam2 */
    u16 textParam1; /* copy of the chatbox's TextParam1 */
} ChatboxSlideHeader;

typedef struct {
    u32 flagSet;     /* 1 if EVENT_F5 is set, else 0 */
    u32 flagMask;    /* the flag's bit in its byte */
    u32 flagAddress; /* address of the flag's byte */
    bool carry;
    bool overflow;
} ChatboxProgressResult;

/* Chatbox progress sprites: the sprites' slide offset rises to its maximum,
 * copying the chatbox text parameters into the object once it goes past the top.
 * Then the sprites are positioned and drawn. Reports whether EVENT_F5 is set. */
static ChatboxProgressResult update_chatbox_progress_sprites(Rec_chip_trader_menu_step_traderObj *obj) {
    ChatboxSlideHeader *header = (ChatboxSlideHeader *)obj;
    u32 slide = header->slide + CHATBOX_SLIDE_STEP;

    if (slide > CHATBOX_SLIDE_MAX) {
        /* Past the top: latch the chatbox text parameters into the object and clamp. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        header->textParam1 = chatbox->TextParam1;
        header->textParam2 = chatbox->TextParam2;
        slide = CHATBOX_SLIDE_MAX;
    }
    header->slide = slide;

    setPositionForIdRange3(slide - CHATBOX_SPRITE_X_ORIGIN, CHATBOX_SPRITE_Y,
                           CHATBOX_FIRST_SPRITE_ID_object_updateChatboxProgressSprites, (uintptr_t)obj);
    call_entity_runAllUpdateHandlers_80465BC_object_updateChatboxProgressSprites();
    update_estruct_sprites();
    call_menu_drawTraderTilesAndText_809A80C_object_updateChatboxProgressSprites(obj->unk_74, obj);

    EventFlagByte flag = story_flag_test_from_immediate(CHATBOX_EVENT_FLAG_HIGH, CHATBOX_EVENT_FLAG_LOW);
    ChatboxProgressResult result;
    result.flagMask = flag.mask;
    result.flagAddress = flag.address;
    /* The flag test leaves carry and overflow clear for this flag. */
    result.carry = false;
    result.overflow = false;
    if ((flag.value & flag.mask) == 0) {
        result.flagSet = 0;
    } else {
        result.flagSet = 1;
    }
    return result;
}

/* object_updateChatboxProgressSprites(r5 = object) -> r0 */
Next object_updateChatboxProgressSprites(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    ChatboxProgressResult result = update_chatbox_progress_sprites(G(Rec_chip_trader_menu_step_traderObj, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    R0 = result.flagSet, R1 = result.flagMask, R3 = result.flagAddress;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── chipTrader_slideSpritesAndRunScript33_809A6EC ── */
void run_all_update_handlers(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);
IdRangePlacement place_id_range(u32 x, u32 y, u32 firstId, u32 preservedValue, u32 spriteBlock);
EStructLastValues update_estruct_sprites(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    SLIDE_STEP_chipTrader_slideSpritesAndRunScript33_809A6EC = 0x10, /* how far the sprites slide in each frame */
    SLIDE_SPRITE_X_BIAS = 0x30,                                      /* sprite x is the slide position minus this */
    SLIDE_SPRITE_Y_chipTrader_slideSpritesAndRunScript33_809A6EC = 0x58,
    TRADER_SCRIPT_ID = 0x33, /* script index inside the chip-trader archive */
    TRADER_FLAG_HI = 0x17,   /* EVENT_1725, passed as two bytes */
    TRADER_FLAG_LO = 0x25,
    CHATBOX_MASK_BIT = 8,   /* chatbox flag checked each frame */
    TRADER_STATE_SCRIPT = 8 /* state set when the trade script starts */
};

/* Where the sprites were put this frame; the entity update handlers that run next receive these values. */
typedef struct {
    u32 x;           /* x position of the sprites */
    u32 entryOffset; /* table offset of the last sprite's entry */
} TraderSpritePlacement;

/* Slides the trader's sprites one step and places them. */
static TraderSpritePlacement slide_trader_sprites(Rec_chip_trader_menu_step_traderObj *trader, u32 trader_address,
                                                  u32 sprite_block) {
    /* The slide position byte lies in a gap of the trader record. */
    CutsceneState *scene = (CutsceneState *)trader;
    TraderSpritePlacement placed;

    /* Slide the position down each frame, clamped at 0. */
    s32 slide = scene->CutsceneParam32 - SLIDE_STEP_chipTrader_slideSpritesAndRunScript33_809A6EC;
    if (slide < 0) {
        slide = 0;
    }
    scene->CutsceneParam32 = slide;

    /* Position the three sprites from the slide offset. */
    placed.x = slide - SLIDE_SPRITE_X_BIAS;
    placed.entryOffset = place_id_range(placed.x, SLIDE_SPRITE_Y_chipTrader_slideSpritesAndRunScript33_809A6EC, 0,
                                        trader_address, sprite_block)
                             .entryOffset;
    return placed;
}

/* Redraws the trader menu tiles and text for this trader. */
static void redraw_trader_menu(Rec_chip_trader_menu_step_traderObj *trader) {
    draw_trader_tiles_and_text(trader->unk_74, trader, eTextScript2033404);
}

/* Updates entities and sprites, then the chip trader menu.
 * Returns 1 while the chatbox flag is clear, 0 otherwise. */
static u32 trader_menu_update(Rec_chip_trader_menu_step_traderObj *trader) {
    run_all_update_handlers();
    update_estruct_sprites();

    /* Chatbox flag clear: only redraw the menu. */
    if (chatbox_mask_eFlags(CHATBOX_MASK_BIT) == 0) {
        redraw_trader_menu(trader);
        return 1;
    }

    /* A script is already showing: hide the menu and redraw. */
    if (chatbox_get_state() != 0) {
        trader->unk_09 = 0;
        redraw_trader_menu(trader);
        return 0;
    }

    /* Chatbox free: start the trade script, clear the flag, and enter the script state. */
    chatbox_runScript_impl(TextScriptChipTrader86C580C, TRADER_SCRIPT_ID);
    story_flag_clear_from_immediate(TRADER_FLAG_HI, TRADER_FLAG_LO);
    trader->unk_84 = TRADER_STATE_SCRIPT;
    trader->unk_09 = 1;
    redraw_trader_menu(trader);
    return 0;
}

/* chipTrader_slideSpritesAndRunScript33_809A6EC: r5 = trader -> r0 = 1 if idle, else 0; nz set from r0. */
Next chipTrader_slideSpritesAndRunScript33_809A6EC(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    TraderSpritePlacement placed = slide_trader_sprites(G(Rec_chip_trader_menu_step_traderObj, R5), R5, R3);
    R0 = placed.x, R1 = SLIDE_SPRITE_Y_chipTrader_slideSpritesAndRunScript33_809A6EC,
    R2 = placed.entryOffset; /* read by the update handlers */
    u32 idle = trader_menu_update(G(Rec_chip_trader_menu_step_traderObj, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    R0 = idle;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipTrader_drawAndRunScript_809A75C ── */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);

/* The chip trader with the script it runs next. */
typedef struct {
    Rec_chip_trader_menu_step_traderObj trader;
    u32 script_index; /* 0x8C */
} ChipTraderWithScript;

#define TRADER_TEXT_ARCHIVE ((u16 *)(uintptr_t)A_eTextScript2033404)

enum { CHIP_TRADER_SCRIPT_ASKS = 0x37 /* the script after which the trader waits in state 1 */ };

/* Draw the trader's screen and run its script. */
static void draw_trader_and_run_script(ChipTraderWithScript *menu) {
    draw_trader_tiles_and_text(menu->trader.unk_74, &menu->trader, TRADER_TEXT_ARCHIVE);
    chatbox_runScript_impl(TextScriptChipTrader86C580C, menu->script_index);
    menu->trader.unk_09 = menu->script_index == CHIP_TRADER_SCRIPT_ASKS;
}

/* chipTrader_drawAndRunScript_809A75C(r5 = chip trader) -> r0 = 0, Z set */
Next chipTrader_drawAndRunScript_809A75C(void) {
    u32 caller_r4 = R4, trader = R5, caller_r6 = R6, caller_r7 = R7;
    draw_trader_and_run_script(G(ChipTraderWithScript, trader));
    R4 = caller_r4, R5 = trader, R6 = caller_r6, R7 = caller_r7;
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── mysteryData_advanceSlideWhenClear_809A784 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);

enum {
    CHATBOX_FLAG_HOLD_SLIDE = 0x80, /* chatbox event flag that pauses the slide */
    MYSTERY_SLIDE_STEP = 2,
    MYSTERY_SLIDE_LIMIT = 0x20,
    MYSTERY_SLIDE_DONE = 0,
    MYSTERY_SLIDE_RUNNING = 1,
};

/* Advance the slide by one step while the chatbox is clear. The menu is redrawn at the
 * slide position on every call. Returns "running" while the slide is still in progress
 * (or the chatbox is busy), and "done" once it reaches the limit. */
static u32 advance_mystery_slide_when_clear(Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive) {
    /* Chatbox busy: hold the slide and redraw at the current position. */
    if (chatbox_mask_eFlags(CHATBOX_FLAG_HOLD_SLIDE) != 0) {
        draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
        return MYSTERY_SLIDE_RUNNING;
    }

    /* Otherwise step the slide position forward. */
    trader->unk_74 += MYSTERY_SLIDE_STEP;

    if ((s32)trader->unk_74 < MYSTERY_SLIDE_LIMIT) {
        draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
        return MYSTERY_SLIDE_RUNNING;
    }

    /* Clamp at the limit, redraw, and report the slide as finished. */
    trader->unk_74 = MYSTERY_SLIDE_LIMIT;
    draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
    return MYSTERY_SLIDE_DONE;
}

/* mysteryData_advanceSlideWhenClear_809A784(r5 = mystery object) -> r0 (0 = done, 1 = in progress) */
Next mysteryData_advanceSlideWhenClear_809A784(void) {
    R0 = advance_mystery_slide_when_clear(G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── npc_chipTraderStep ── */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader, u16 *trader_text_archive);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 hide_chatbox_visible(void);

enum {
    CHATBOX_WAIT_FLAG = 0x20,                  /* chatbox flag the trader waits for before talking */
    CHIP_TRADER_SCRIPT = 0x33,                 /* entry of the chip trader's text archive to run */
    EVENT_1725_HIGH_npc_chipTraderStep = 0x17, /* event flag 0x1725, passed as two bytes */
    EVENT_1725_LOW_npc_chipTraderStep = 0x25,
    INTRO_TIMER_FRAMES = 8,
    TRADER_BUSY = 1 /* the trader waits on another chatbox */
};

/* The trader's countdown fields, a part of the object that its header record leaves as padding
 * (layout as this function uses it). */
typedef struct {
    u8 pad_00[0x0C];
    u16 Countdown; /* frames left before the trader acts */
    u8 pad_0E[1];
    u8 SlideStep; /* subtracted from the position each countdown frame */
} ChipTraderCountdown;

typedef struct {
    u32 waiting;        /* 1 while the trader is still waiting (menu redrawn) */
    bool event_cleared; /* the trader started talking and cleared its event flag */
} ChipTraderStepResult_npc_chipTraderStep;

/* One step of the chip trader. The scratch value and flag byte address are written only on the
 * paths where the step itself leaves them behind; otherwise the callees' values stay. */
static ChipTraderStepResult_npc_chipTraderStep chip_trader_step(Rec_chip_trader_menu_step_traderObj *trader,
                                                                u16 *trader_text_archive, u32 *scratch_value,
                                                                u32 *flag_byte_address) {
    ChipTraderCountdown *timer = (ChipTraderCountdown *)trader;

    /* Countdown still running: tick it down and slide the position. */
    if (timer->Countdown != 0) {
        timer->Countdown--;
        trader->unk_70 -= timer->SlideStep;
        draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
        return (ChipTraderStepResult_npc_chipTraderStep){1, false};
    }

    /* Countdown finished: while the chatbox flag is clear, just redraw. */
    if (chatbox_mask_eFlags(CHATBOX_WAIT_FLAG) == 0) {
        draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
        return (ChipTraderStepResult_npc_chipTraderStep){1, false};
    }

    /* Chatbox is busy with another script: hide it, mark the trader busy and wait. */
    if (chatbox_get_state() != 0) {
        hide_chatbox_visible();
        trader->unk_09 = TRADER_BUSY;
        *scratch_value = TRADER_BUSY;
        return (ChipTraderStepResult_npc_chipTraderStep){0, false};
    }

    /* Chatbox is free: redraw, start the chip trader script, clear EVENT_1725
     * and start the intro timer. */
    draw_trader_tiles_and_text(trader->unk_74, trader, trader_text_archive);
    trader->unk_09 = 0;
    chatbox_runScript_impl(TextScriptChipTrader86C580C, CHIP_TRADER_SCRIPT);
    EventFlagByte cleared =
        story_flag_clear_from_immediate(EVENT_1725_HIGH_npc_chipTraderStep, EVENT_1725_LOW_npc_chipTraderStep);
    trader->unk_84 = INTRO_TIMER_FRAMES;
    *scratch_value = offsetof(Rec_chip_trader_menu_step_traderObj, unk_84);
    *flag_byte_address = cleared.address;
    return (ChipTraderStepResult_npc_chipTraderStep){0, true};
}

Next npc_chipTraderStep(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    ChipTraderStepResult_npc_chipTraderStep r =
        chip_trader_step(G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404), &R1, &R3);
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    R0 = r.waiting;
    SET_FLAGS_NZ(R0);
    cpu.c = CARRY_FLAG() && !r.event_cleared;    /* clearing the event flag leaves carry clear */
    cpu.v = OVERFLOW_FLAG() && !r.event_cleared; /* and overflow clear */
    RETURN_TO_CALLER();
}

/* ── menu_drawTraderTilesAndText_809A80C ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    TRADER_TILE_BLOCK = 0, /* background tile block both rectangles go into */

    TRADER_PANEL_ROW = 0,
    TRADER_PANEL_WIDTH = 9,
    TRADER_PANEL_HEIGHT = 5,

    TRADER_INSET_COLUMN_OFFSET = 2, /* from the large panel's left edge */
    TRADER_INSET_ROW = 2,
    TRADER_INSET_WIDTH = 6,
    TRADER_INSET_HEIGHT = 2,

    TRADER_TEXT_ENTRY = 6, /* entry of the chip trader text archive */
    TRADER_TEXT_VRAM = 0x600D400,
    TRADER_TEXT_WIDTH = 6,
    TRADER_TEXT_LINES = 1,
    TRADER_TEXT_PALETTE_OFFSET = 4
};

/* Redraws the chip trader menu: stores the trader object's word into the
 * toolkit's Unk200a220 buffer, draws the two background tile rectangles and
 * renders the trader text. */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *trader,
                                u16 *trader_text_archive) {
    S200A220 *buffer = eToolkit.Unk200a220_Ptr;
    buffer->Unk_08 = trader->unk_70;

    /* Large panel at the given column. */
    copy_background_tile_block(tile_column, TRADER_PANEL_ROW, TRADER_TILE_BLOCK, tileIds86C5790, TRADER_PANEL_WIDTH,
                               TRADER_PANEL_HEIGHT);

    /* Small inset over it. */
    copy_background_tile_block(tile_column + TRADER_INSET_COLUMN_OFFSET, TRADER_INSET_ROW, TRADER_TILE_BLOCK,
                               tileIds8099E78, TRADER_INSET_WIDTH, TRADER_INSET_HEIGHT);

    render_text_entry(trader_text_archive, TRADER_TEXT_ENTRY, A_unk_200EF40, TRADER_TEXT_VRAM, TRADER_TEXT_WIDTH,
                      TRADER_TEXT_LINES, A_textFontGlyphTiles_86A5D60, TRADER_TEXT_PALETTE_OFFSET);
}

Next menu_drawTraderTilesAndText_809A80C(void) {
    /* The original pushes and pops r4-r7, while the code run by the callees
     * can change them, so put the entry values back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_trader_tiles_and_text(R0, G(Rec_chip_trader_menu_step_traderObj, R5), G(u16, A_eTextScript2033404));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_setVar4CFromTable ── */
/* Copy one byte from the table at dword_809A890, indexed by the word at [r5 + 0x88],
 * into the chatbox's variable slot 4C, then clear the companion slot 50. */
void set_chatbox_var4c_from_table(Rec_chip_trader_menu_step_traderObj *base) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 index = base->unk_88;
    u8 entry = dword_809A890[index];

    chatbox->TextParam1 = entry;
    chatbox->TextParam2 = 0;
}

/* chatbox_setVar4CFromTable(r5 = base) -> no outputs */
Next chatbox_setVar4CFromTable(void) {
    set_chatbox_var4c_from_table(G(Rec_chip_trader_menu_step_traderObj, R5));
    RETURN_TO_CALLER();
}

/* ── get_bugfragTraderCost ── */
/* The trader menu's working memory, layout as this function uses it: the word
 * lies in a padding gap of CutsceneState and holds the selected trade option. */
typedef struct {
    u8 pad_00[0x88];
    u32 BugfragIndex;
} BugfragTraderRecord;

/* Bug Frag cost of the selected trade option: one byte per option from the
 * table at A_dword_809A890 (10, 20, 30 or 50 frags). */
u32 bugfrag_trader_cost(CutsceneState *state) {
    BugfragTraderRecord *trader = (BugfragTraderRecord *)state;
    return dword_809A890[trader->BugfragIndex];
}

/* get_bugfragTraderCost(r5 = cutscene state) -> r0 */
Next get_bugfragTraderCost(void) {
    R0 = bugfrag_trader_cost(G(CutsceneState, R5));
    RETURN_TO_CALLER();
}

/* ── scenario_initScreenFromPendingRequest_809A8E4 ── */
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
u32 set_effect_bit_if_active(u32 caller_value);
u32 set_flag2001010_bit7(u32 current_value);
void reset_entity_records(void);
CopyListResult process_copy_list(const CopyListEntry *entry);

enum {
    PENDING_MODE_SHORT_START = 3, /* the one request mode with its own first step */
    FIRST_STEP_SHORT_START = 3,
    FIRST_STEP_DEFAULT = 9
};

/* Set up the screen: hand the two pending values from eS200AC80 to the chatbox
 * and the state object, pick the first step, reset effects and load graphics.
 * Returns what the graphics loader leaves behind. */
static CopyListResult init_from_pending_request(u32 effect_arg, Rec_init_from_pending_request_state *state) {
    do_pet_effect(0, effect_arg);

    Chatbox *chatbox = eToolkit.ChatboxPtr;

    u32 value_a = eS200AC80.unk_04;
    chatbox->TextParam1 = value_a;
    state->unk_7C = value_a;

    u32 value_b = eS200AC80.unk_06;
    chatbox->TextParam2 = value_b;
    state->unk_80 = value_b;

    u32 first_step = FIRST_STEP_DEFAULT;
    if (eS200AC80.unk_30_u16 == PENDING_MODE_SHORT_START) {
        first_step = FIRST_STEP_SHORT_START;
    }
    state->unk_04 = first_step;

    /* the request has been consumed */
    eS200AC80.unk_30_u16 = 0;
    eS200AC80.unk_04 = 0;
    eS200AC80.unk_06 = 0;
    state->unk_06 = 0;
    state->unk_05 = 0;

    u32 effect_value = set_effect_bit_if_active(first_step);
    effect_value = set_flag2001010_bit7(effect_value);
    reset_entity_records();

    /* load the list of compressed graphics */
    return process_copy_list(byte_809A934);
}

/* scenario_initScreenFromPendingRequest_809A8E4(r2 = PET effect argument, r5 = state object, r10 = toolkit) */
Next scenario_initScreenFromPendingRequest_809A8E4(void) {
    CopyListResult loaded = init_from_pending_request(R2, G(Rec_init_from_pending_request_state, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
