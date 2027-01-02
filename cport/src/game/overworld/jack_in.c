/*
 * overworld/jack_in.c
 * PET effects, the jack-in animation, and the step from one map to the next.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── doPETEffect_8033fc0 ── */
/* doPETEffect_8033fc0: 08033FC0-08033FDC THUMB, bn6f asm03_1_0.s:1080 */

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define SOUND_PET_EFFECT 0x9B
/* effect index whose request also plays SOUND_PET_EFFECT */
#define PET_EFFECT_PLAY_SOUND 3

/* carry and overflow conditions that callers of the PET effect request see */

/* Records the requested PET effect and clears the pending flag. For the effect that plays a sound,
 * also plays SOUND_PET_EFFECT. The returned conditions come from the sound request if it was made,
 * else from comparing the effect index with PET_EFFECT_PLAY_SOUND. */
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg) {
    eS2011E30.AlertSoundTimer = 0;
    eS2011E30.PETStateIndex = effect_index;

    PetEffectFlags result;
    if (effect_index != PET_EFFECT_PLAY_SOUND) {
        u32 difference = effect_index - PET_EFFECT_PLAY_SOUND;
        result.carry = effect_index >= PET_EFFECT_PLAY_SOUND;
        result.overflow = (((effect_index ^ PET_EFFECT_PLAY_SOUND) & (effect_index ^ difference)) >> 31) != 0;
        return result;
    }

    SoundQueueFlags sound = play_sound_effect(SOUND_PET_EFFECT, sound_arg);
    u32 sum = sound.lhs + sound.rhs;
    result.carry = sum < sound.lhs;
    result.overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    return result;
}

/* doPETEffect_8033fc0(effect index, sound argument) -> carry, overflow */
Next doPETEffect_8033fc0(void) {
    PetEffectFlags flags = do_pet_effect(R0, R2);
    R1 = 0;
    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── resetPetNaviSetup_8033FDC ── */
/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_navi_stat_boosts(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_sub_8033FDC(u32 entry, u32 byte_idx) {
    R0 = entry;
    R1 = byte_idx;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls SetEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_sub_8033FDC(u32 entry, u32 byte_idx) {
    R0 = entry;
    R1 = byte_idx;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool test_event_flag_sub_8033FDC(u32 entry, u32 byte_idx) {
    R0 = entry;
    R1 = byte_idx;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG(); /* Z clear → flag is set */
}

/* register form: calls ClearEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_range(u32 entry, u32 byte_idx, u32 count) {
    R0 = entry;
    R1 = byte_idx;
    R2 = count;
    GUEST_CALL(ClearEventFlagRangeFromImmediate);
}

/* register form: calls SetEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_range(u32 entry, u32 byte_idx, u32 count) {
    R0 = entry;
    R1 = byte_idx;
    R2 = count;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
}

/* register form: calls mysteryData_processMapGroups_809F9DC outside this file, which has no typed C interface yet */
static void call_sub_809F9DC(void) {
    GUEST_CALL(mysteryData_processMapGroups_809F9DC);
}

/* register form: calls SetCurNaviHPToFull outside this file, which has no typed C interface yet */
static void set_cur_navi_hp_full(void) {
    GUEST_CALL(SetCurNaviHPToFull);
}

/* register form: calls SetBeastOutCounterTo3 outside this file, which has no typed C interface yet */
static void set_beast_out_counter_3(void) {
    GUEST_CALL(SetBeastOutCounterTo3);
}

/* register form: calls ZeroAllNaviStatsMood outside this file, which has no typed C interface yet */
static void zero_all_navi_stats_mood(void) {
    GUEST_CALL(ZeroAllNaviStatsMood);
}

/* register form: calls clearBattleStateCounter_800A908 outside this file, which has no typed C interface yet */
static void call_sub_800A908(void) {
    GUEST_CALL(clearBattleStateCounter_800A908);
}

/* register form: calls gameState_setUnk09_8001172 outside this file, which has no typed C interface yet */
static void call_sub_8001172(u32 arg0) {
    R0 = arg0;
    GUEST_CALL(gameState_setUnk09_8001172);
}

/* Fully reset the PET Nav state: heal, reload boosts, clear all "active" flags,
 * reset stats/mood/Beast counter, zero toolkit S2001c04 sub-fields,
 * and adjust story flags depending on EVENT_224 and EVENT_1008. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void reset_pet_navi_setup(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                          u32 entry_r12) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    /* Reload stat boosts, then mark PET Nav as no longer active */
    reload_navi_stat_boosts();
    clear_event_flag_sub_8033FDC(0x17, 0x1D); /* EVENT_PET_NAVI_ACTIVE */
    clear_event_flag_sub_8033FDC(0x17, 0x03); /* EVENT_1703 */
    clear_event_flag_sub_8033FDC(0x01, 0x27); /* EVENT_127 */
    clear_event_flag_sub_8033FDC(0x17, 0x21); /* EVENT_1721 */

    /* Restore HP and adjust navi state */
    call_sub_809F9DC();
    set_cur_navi_hp_full();
    set_event_flag_sub_8033FDC(0x17, 0x24);   /* EVENT_1724 */
    clear_event_flag_sub_8033FDC(0x05, 0xDF); /* EVENT_5DF */
    set_event_flag_sub_8033FDC(0x06, 0x8E);   /* EVENT_68E */
    clear_event_flag_sub_8033FDC(0x06, 0x8F); /* EVENT_68F */
    set_event_flag_sub_8033FDC(0x07, 0x40);   /* EVENT_740 */
    clear_event_flag_sub_8033FDC(0x02, 0x25); /* EVENT_225 */

    /* Beast flags: set them if EVENT_224 is set, otherwise clear */
    if (test_event_flag_sub_8033FDC(0x02, 0x24)) { /* EVENT_224 */
        set_event_flag_range(0x01, 0x8E, 9);       /* EVENT_18E */
    } else {
        clear_event_flag_range(0x01, 0x2A, 0xA); /* EVENT_12A range */
        clear_event_flag_range(0x01, 0x8E, 9);   /* EVENT_18E range */
    }

    /* Reset Beast counter, navi stats, and mood */
    set_beast_out_counter_3();
    zero_all_navi_stats_mood();
    call_sub_800A908();

    /* Clear PET Nav session flag */
    clear_event_flag_sub_8033FDC(0x17, 0x00); /* EVENT_1700 */

    /* Zero two halfword fields in the S2001c04 sub-structure */
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    s2001c04->EncounterStepAccumulator = 0;
    s2001c04->LastEncounterCheckSteps = 0;

    /* Reset navi data via gameState_setUnk09_8001172 */
    call_sub_8001172(0);

    /* Set "navi initialized" flag and clear session-state flags */
    set_event_flag_sub_8033FDC(0x00, 0x79);   /* EVENT_79 */
    clear_event_flag_sub_8033FDC(0x10, 0x06); /* EVENT_1006 */
    clear_event_flag_sub_8033FDC(0x10, 0x09); /* EVENT_1009 */
    clear_event_flag_sub_8033FDC(0x10, 0x0A); /* EVENT_100A */
    clear_event_flag_sub_8033FDC(0x10, 0x1C); /* EVENT_101C */

    /* Clear/set flag ranges for quest/state tracking */
    clear_event_flag_range(0x01, 0xBC, 0xC); /* EVENT_1BC range */
    clear_event_flag_range(0x01, 0xC8, 6);   /* EVENT_1C8 range */
    set_event_flag_range(0x01, 0xCE, 6);     /* EVENT_1CE range */

    /* If EVENT_1008 is set, swap 1C8/1CE ranges and re-set 101C */
    if (test_event_flag_sub_8033FDC(0x10, 0x08)) { /* EVENT_1008 */
        set_event_flag_sub_8033FDC(0x10, 0x1C);    /* EVENT_101C */
        set_event_flag_range(0x01, 0xC8, 6);       /* EVENT_1C8 range */
        clear_event_flag_range(0x01, 0xCE, 6);     /* EVENT_1CE range */
    }
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
}

/* resetPetNaviSetup_8033FDC(r10 = toolkit ptr) — resets PET Nav and clears related event flags */
Next resetPetNaviSetup_8033FDC(void) {
    reset_pet_navi_setup(R4, R5, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── endOfSection_NaviSetup_80340F6 ── */
/* Story event flags used by the Navi setup, as (group, bit) pairs. */
enum {
    EVENT_163_GROUP_endOfSection_NaviSetup_80340F6 = 0x01,
    EVENT_163_BIT = 0x63,
    EVENT_172A_GROUP = 0x17,
    EVENT_172A_BIT = 0x2A,
    EVENT_PET_NAVI_ACTIVE_GROUP = 0x17,
    EVENT_PET_NAVI_ACTIVE_BIT = 0x1D,
    EVENT_170A_GROUP = 0x17,
    EVENT_170A_BIT = 0x0A,
    EVENT_170B_GROUP = 0x17,
    EVENT_170B_BIT = 0x0B,
    EVENT_1709_GROUP = 0x17,
    EVENT_1709_BIT = 0x09,
    EVENT_4E9_GROUP = 0x04,
    EVENT_4E9_BIT = 0xE9,
    EVENT_5F2_GROUP = 0x05,
    EVENT_5F2_BIT = 0xF2,
    EVENT_5DF_GROUP = 0x05,
    EVENT_5DF_BIT = 0xDF,
    EVENT_1721_GROUP = 0x17,
    EVENT_1721_BIT = 0x21,
    EVENT_1700_GROUP = 0x17,
    EVENT_1700_BIT = 0x00,
};

/* GameProgress value that asks for the progress to be reloaded from save slot 0. */
#define GAME_PROGRESS_RELOAD_FROM_SAVE 0x80

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(void);
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);
ReloadNaviResult reload_with_frame(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
NaviHealResult set_cur_navi_hp_to_full_SetCurNaviHPToFull(void);
void enable_ghost_navi(void);
BeastOutCounterResult set_beast_out_counter_to_3_SetBeastOutCounterTo3(void);
u32 zero_all_navi_mood_stats(void);
void clear_battle_state_counter(void);
void copy_game_progress_byte(u32 save_offset);

/* Reload the current PET navi's base stats for callers that have no frame words for the reload to keep. */
void reload_cur_navi_base_stats(void) {
    reload_with_frame();
}

/* Heal/clamp the current PET navi's HP after a stat boost reload. */
void reload_cur_navi_stat_boosts(void) {
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();
}

/* A story flag is set when its bit is set in the flag's byte. */
static bool is_story_flag_set(u32 group, u32 bit) {
    EventFlagByte flag = story_flag_test_from_immediate(group, bit);
    return (flag.value & flag.mask) != 0;
}

/* End-of-section Navi setup. Optionally reloads the chapter save slot, fully
 * reloads the active PET Navi (or just refreshes stat boosts if no swap is
 * required), makes sure the "PET navi active" flag is set, refills the navi's
 * HP, clears a batch of transient event flags, enables the ghost Navi, zeroes
 * a few scratch fields in the S2001c04 Navi struct, re-arms Beast Out, resets
 * all navi moods and clears the battle state counter.
 * The frame arguments are the caller's words that the base stat reload keeps. */
void navi_80340F6_impl(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    if (game_state->GameProgress == GAME_PROGRESS_RELOAD_FROM_SAVE) {
        copy_game_progress_byte(0);
    }

    if (!is_story_flag_set(EVENT_163_GROUP_endOfSection_NaviSetup_80340F6, EVENT_163_BIT)) {
        write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6();
        set_cur_pet_navi_SetCurPETNavi(0);
        reload_with_frame();
        reload_cur_navi_stat_boosts();
        write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6();
    } else {
        reload_cur_navi_stat_boosts();
    }

    if (!is_story_flag_set(EVENT_172A_GROUP, EVENT_172A_BIT)) {
        story_flag_set_from_immediate(EVENT_PET_NAVI_ACTIVE_GROUP, EVENT_PET_NAVI_ACTIVE_BIT);
    }

    set_cur_navi_hp_to_full_SetCurNaviHPToFull();

    S2001c04 *navi = eToolkit.S2001c04_Ptr;
    navi->SneakRunStepsLeft = 0;
    navi->EncounterGateFlag = 0;

    story_flag_clear_from_immediate(EVENT_170A_GROUP, EVENT_170A_BIT);
    story_flag_clear_from_immediate(EVENT_170B_GROUP, EVENT_170B_BIT);
    story_flag_clear_from_immediate(EVENT_1709_GROUP, EVENT_1709_BIT);
    story_flag_clear_from_immediate(EVENT_4E9_GROUP, EVENT_4E9_BIT);
    story_flag_clear_from_immediate(EVENT_5F2_GROUP, EVENT_5F2_BIT);
    story_flag_set_from_immediate(EVENT_5DF_GROUP, EVENT_5DF_BIT);

    enable_ghost_navi();

    story_flag_clear_from_immediate(EVENT_1721_GROUP, EVENT_1721_BIT);
    story_flag_clear_from_immediate(EVENT_1700_GROUP, EVENT_1700_BIT);

    navi = eToolkit.S2001c04_Ptr;
    navi->EncounterStepAccumulator = 0;
    navi->LastEncounterCheckSteps = 0;

    set_beast_out_counter_to_3_SetBeastOutCounterTo3();
    zero_all_navi_mood_stats();
    clear_battle_state_counter();
}

Next endOfSection_NaviSetup_80340F6(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    navi_80340F6_impl();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── clearWorkBuffer_2011A40_80341AA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearWorkBuffer_2011A40_80341AA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clear the 12-byte work buffer at byte_2011A40 by zero-filling it word by word. */
#define WORK_BUFFER_BYTES 0xC

void clear_work_buffer_clearWorkBuffer_2011A40_80341AA(void) {
    call_ZeroFillByWord_clearWorkBuffer_2011A40_80341AA(A_byte_2011A40, WORK_BUFFER_BYTES);
}

/* clearWorkBuffer_2011A40_80341AA: no register inputs or outputs.
 * ZeroFillByWord's r2/r3 results are left in place by the wrapper call. */
Next clearWorkBuffer_2011A40_80341AA(void) {
    clear_work_buffer_clearWorkBuffer_2011A40_80341AA();
    RETURN_TO_CALLER();
}

/* ── ho_jackIn_80341B6 ── */
/* Jack-in sequence dispatcher (hooked into the jack-in cutscene).
 *
 * byte_2011A40 holds the current jack-in step as a word offset (0, 4 or 8).
 * Depending on whether the map being entered lies in the internet or the real
 * world, that step selects one of two sets of handlers. The handlers advance
 * the step through the same byte. The values the caller keeps across this
 * function come back unchanged. */

enum { STEP_START = 0, STEP_RUN = 4, STEP_ENTER_MAP = 8 };

typedef struct {
    u32 firstKept, secondKept, thirdKept, fourthKept;
} JackInCallerValues;

void begin_transmission_scene(u32 music_argument, u8 *scene_state);
void run_object_state_tick(JackInScreenState *state);
void setup_enter_map_after_warp(u32 r4, u32 r6);
void set_jack_in_step_phase(u8 *step_phase);
void store_byte_eight_sub_80342E4(S20364C0 *addr);
void beginEnterMapOnWarpStep4(void);

/* Run the handler for the current jack-in step and return the caller's kept
 * values. */
static JackInCallerValues run_jack_in_step(u32 callerFirst, u32 callerSecond, u32 callerThird, u32 callerFourth) {
    JackInCallerValues kept = {callerFirst, callerSecond, callerThird, callerFourth};
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 step = byte_2011A40;

    if (mapGroup >= INTERNET_MAP_GROUP_START) {
        /* internet map groups */
        switch (step) {
        case STEP_START:
            set_jack_in_step_phase(&byte_2011A40);
            break;
        case STEP_RUN:
            store_byte_eight_sub_80342E4((S20364C0 *)&byte_2011A40);
            break;
        case STEP_ENTER_MAP:
            beginEnterMapOnWarpStep4();
            break;
        default: /* no such step in the table */
            break;
        }
    } else {
        /* real-world map groups */
        switch (step) {
        case STEP_START:
            begin_transmission_scene((uintptr_t)gameState, &byte_2011A40);
            break;
        case STEP_RUN:
            run_object_state_tick((JackInScreenState *)&byte_2011A40);
            break;
        case STEP_ENTER_MAP:
            setup_enter_map_after_warp(callerFirst, callerThird);
            break;
        default: /* no such step in the table */
            break;
        }
    }

    return kept;
}

Next ho_jackIn_80341B6(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    JackInCallerValues kept = run_jack_in_step(R4, R5, R6, R7);
    R4 = kept.firstKept;
    R5 = kept.secondKept;
    R6 = kept.thirdKept;
    R7 = kept.fourthKept;
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── transmission_BeginTransmissionScene_80341F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_transmission_BeginTransmissionScene_80341F8(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size();
}

play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

enum { TRANSMISSION_SCENE_ACTIVE = 4, TRANSMISSION_LCD_CONTROL = 0x40 };

/* Activate the transmission screen and start its background music. */
void begin_transmission_scene(u32 music_argument, u8 *scene_state) {
    *scene_state = TRANSMISSION_SCENE_ACTIVE;

    /* Configure the display and reset the render counters. */
    call_SetRenderInfoLCDControl_transmission_BeginTransmissionScene_80341F8(TRANSMISSION_LCD_CONTROL);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();

    /* The music result is not used here, so the other passthrough values are irrelevant. */
    play_music_PlayMusic(SONG_TRANSMISSION, music_argument, 0, music_argument, 0);
}

Next transmission_BeginTransmissionScene_80341F8(void) {
    begin_transmission_scene(R2, G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── ho_8034218 ── */
call_sub_80343B0_result init_jack_in_animation_screen(JackInScreenState *state);
UpdateWorldResult fade_timer_tick(JackInScreenState *fade_state);
UpdateWorldResult world_map_tick(JackInScreenState *state);

/* Selectors of jt_8034230 (a byte offset; the ROM words, in order: 0x08034269, 0x080342a5, 0x080342c7). */
enum {
    RUN_INIT_JACK_IN_ANIMATION_SCREEN = 0,
    RUN_FADE_TIMER_TICK = 4,
    RUN_OW_WORLD_MAP_TICK = 8,
};

/* Run the handler of the current Jack In screen step, then count the frame. */
void run_object_state_tick(JackInScreenState *state) {
    switch (state->Step) {
    case RUN_INIT_JACK_IN_ANIMATION_SCREEN:
        init_jack_in_animation_screen(state);
        break;
    case RUN_FADE_TIMER_TICK:
        fade_timer_tick(state);
        break;
    case RUN_OW_WORLD_MAP_TICK:
        world_map_tick(state);
        break;
    default: /* past the handler table */
        break;
    }
    state->unk_08++;
}

/* ho_8034218(r5 = screen state) */
Next ho_8034218(void) {
    run_object_state_tick(G(JackInScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── map_setupEnterMapAfterWarp_803423C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_map_setupEnterMapAfterWarp_803423C(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_map_setupEnterMapAfterWarp_803423C(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 set_busy_flag_byte(u32 *flag_address);
/* generated wrapper: sys_setByte20081B0To80_8006910 calls its typed function set_busy_flag_byte directly (C values, no guest registers) */
static inline void call_sub_8006910(void) {
    u32 address = 0;
    set_busy_flag_byte(&address);
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C;
/* register form: generated wrapper: map_triggerEnterMapOnWarp_8005C04 has no typed C interface yet */
static inline call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C
call_map_triggerEnterMapOnWarp_8005C04_map_setupEnterMapAfterWarp_803423C(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(map_triggerEnterMapOnWarp_8005C04);
    return (call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C){R4, R5,  R6,  R7, R8,
                                                                                              R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r2, r8, r10;
} call_resetPetNaviSetup_8033FDC_result;
/* register form: generated wrapper: resetPetNaviSetup_8033FDC has no typed C interface yet */
static inline call_resetPetNaviSetup_8033FDC_result call_resetPetNaviSetup_8033FDC(u32 r4, u32 r5, u32 r6, u32 r7,
                                                                                   u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(resetPetNaviSetup_8033FDC);
    return (call_resetPetNaviSetup_8033FDC_result){R0, R2, R8, R10};
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

/* Jump-table index that selects the "enter map" main state. */
#define MAIN_JUMPTABLE_INDEX_ENTER_MAP 4

/* Final stage of the warp-into-map setup: reset the VRAM and GFX state, clear
 * the map fade parameter, then run the warp-entry, pet-navi and music setup.
 * r4, r6: pass-through values from the caller.
 * toolkit: the toolkit pointer (guest r10), which stays the same across the calls. */
void setup_enter_map_after_warp(u32 r4, u32 r6) {
    /* Select the enter-map state in the main jump table. */
    u8 *main_index_ptr = eToolkit.MainJumptableIndexPtr;
    *main_index_ptr = MAIN_JUMPTABLE_INDEX_ENTER_MAP;

    call_zeroFillVRAM_map_setupEnterMapAfterWarp_803423C();
    call_ZeroFillGFX30025c0_map_setupEnterMapAfterWarp_803423C();
    call_sub_8006910();

    /* Clear the fade parameter used when entering the map. */
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->EnterMapFadeType = 0;

    /* Run the warp-entry setup, then the pet-navi setup with its results. */
    call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C warp =
        call_map_triggerEnterMapOnWarp_8005C04_map_setupEnterMapAfterWarp_803423C(r4, r6, (uintptr_t)&eToolkit);
    call_resetPetNaviSetup_8033FDC_result navi =
        call_resetPetNaviSetup_8033FDC(warp.r4, warp.r5, warp.r6, warp.r7, warp.r9, warp.r11, warp.r12);

    /* Start the music for the new game state. */
    call_musicGameState_8000784(navi.r0, navi.r2);
}

/* map_setupEnterMapAfterWarp_803423C: r4 r6 r10 in, no results (r8-r12 left by the callees). */
Next map_setupEnterMapAfterWarp_803423C(void) {
    setup_enter_map_after_warp(R4, R6);
    RETURN_TO_CALLER();
}

/* ── initJackInAnimationScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

void jack_in_animation_gfx(Rec_jack_in_animation_gfx_obj *obj);
/* generated wrapper: decompJackInAnimationGfx_8034314 calls its typed function jack_in_animation_gfx directly (C values, no guest registers) */
static inline Rec_jack_in_animation_gfx_obj *call_decompJackInAnimationGfx_8034314(Rec_jack_in_animation_gfx_obj *obj) {
    jack_in_animation_gfx(obj);
    return obj;
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

UpdateWorldResult update_world_map(JackInScreenState *state, u32 r10_in);
/* generated wrapper: ow_worldMapAnimTableAdvance_80343B0 calls its typed function update_world_map directly (C values, no guest registers) */
static inline call_sub_80343B0_result call_sub_80343B0(JackInScreenState *r5) {
    UpdateWorldResult result = update_world_map(r5, A_eToolkit);
    return (call_sub_80343B0_result){result.r5, result.r8, result.r9, result.r10, result.r11, result.r12};
}

enum {
    JACK_IN_OVERLAY_PALETTE = 9,
    JACK_IN_LCD_CONTROL = 0x1341,
    JACK_IN_INITIAL_TIMER = 0x50,
    JACK_IN_FADE_TYPE = 0,
    JACK_IN_FADE_STEP = 4,
    JACK_IN_INITIAL_STEP = 4,
    FIRST_FADE_SLOT_OFFSET = 0
};

/* Set up the Jack In animation screen: clear VRAM and graphics, load the
 * animation graphics, set the LCD mode and fade, then run the per-frame
 * setup sub-routine. */
call_sub_80343B0_result init_jack_in_animation_screen(JackInScreenState *state) {
    call_toolkit_applyOverlayPalette_80015FC(JACK_IN_OVERLAY_PALETTE);
    call_zeroFillVRAM();
    call_ZeroFillGFX30025c0();
    call_decompJackInAnimationGfx_8034314((Rec_jack_in_animation_gfx_obj *)state);
    call_SetRenderInfoLCDControl(JACK_IN_LCD_CONTROL);

    state->Timer = JACK_IN_INITIAL_TIMER;
    state->unk_08 = 0;
    set_screen_fade(JACK_IN_FADE_TYPE, JACK_IN_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
    state->Step = JACK_IN_INITIAL_STEP;

    return call_sub_80343B0(state);
}

/* initJackInAnimationScreen: r5 = state block, kept for the caller. r10 and r11
 * are as set by the per-frame setup sub-routine. */
Next initJackInAnimationScreen(void) {
    u32 state = R5;
    call_sub_80343B0_result out = init_jack_in_animation_screen(G(JackInScreenState, state));
    R11 = out.leftover_third;
    R5 = state;
    RETURN_TO_CALLER();
}

/* ── fadeTimerTick_80342A4 ── */
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
UpdateWorldResult update_world_map(JackInScreenState *state, u32 r10_in);

enum {
    TIMEOUT_FADE_TYPE = 4,    /* fade type started when the countdown expires */
    TIMEOUT_FADE_STEP = 0x10, /* step value of that fade */
    PHASE_TIMER_EXPIRED = 8,  /* phase entered once that fade has been started */
    FIRST_FADE_SLOT_OFFSET_fadeTimerTick_80342A4 = 0
};

/* Advance the fade countdown for one frame.
 * Unless the first fade slot's flag reads 1, decrement the timer; when it runs out,
 * start the next fade and move to the next phase.  Always finishes with the
 * world-map update, whose results are passed back to the caller. */
UpdateWorldResult fade_timer_tick(JackInScreenState *fade_state) {
    if (screen_fade_active_flag() != 1) {
        s32 timer = fade_state->Timer - 1;
        fade_state->Timer = timer;

        if (timer <= 0) {
            set_screen_fade(TIMEOUT_FADE_TYPE, TIMEOUT_FADE_STEP, FIRST_FADE_SLOT_OFFSET_fadeTimerTick_80342A4);
            fade_state->Step = PHASE_TIMER_EXPIRED;
        }
    }

    return update_world_map(fade_state, A_eToolkit);
}

/* fadeTimerTick_80342A4 (r5 = fade state ptr) -> r10, r11 as the world-map update leaves them */
Next fadeTimerTick_80342A4(void) {
    UpdateWorldResult res = fade_timer_tick(G(JackInScreenState, R5));
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── ow_worldMapTick ── */
u32 screen_fade_active_flag(void);
UpdateWorldResult update_world_map(JackInScreenState *state, u32 r10_in);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

enum {
    WORLD_MAP_STATE_FADE_OVER = 8 /* state entered when the fade check does not report 1 */
};

/* Start of the world-map state record, layout as this function uses it. */
typedef struct {
    u8 state;
    u8 step;
} WorldMapStateHeader;

/* Move the world-map screen to its post-fade state when the fade check does not report 1,
 * then advance the map's animation table. */
UpdateWorldResult world_map_tick(JackInScreenState *state) {
    if (!call_IsScreenFadeActive()) {
        WorldMapStateHeader *header = (WorldMapStateHeader *)state;

        header->state = WORLD_MAP_STATE_FADE_OVER;
        header->step = 0;
    }

    return update_world_map(state, A_eToolkit);
}

Next ow_worldMapTick(void) {
    UpdateWorldResult res = world_map_tick(G(JackInScreenState, R5));
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── jackIn_setR5ByteTo4_80342DC ── */
/* Jack-in state machine values. The name follows the symbol database's proposed
 * "set step phase 4"; what that phase does is not confirmed. */
enum { JACK_IN_STEP_PHASE_4 = 4 };

/* Moves the jack-in sequence on by setting its step phase byte. */
void set_jack_in_step_phase(u8 *step_phase) {
    *step_phase = JACK_IN_STEP_PHASE_4;
}

/* jackIn_setR5ByteTo4_80342DC(r5 = step phase byte). r0 and the NZ flags are free to clobber. */
Next jackIn_setR5ByteTo4_80342DC(void) {
    set_jack_in_step_phase(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── jackIn_setR5ByteTo8_80342E4 ── */
enum {
    JACK_IN_STATE_JUMP_OFFSET = 8 /* jump offset of the state that jack-in switches to */
};

/* Set the jump offset of the given record to the jack-in state. */
void store_byte_eight_sub_80342E4(S20364C0 *addr) {
    addr->JumpOffset00 = JACK_IN_STATE_JUMP_OFFSET;
}

/* jackIn_setR5ByteTo8_80342E4(r5 = byte address) -> nothing (clobbers r0 and flags) */
Next jackIn_setR5ByteTo8_80342E4(void) {
    store_byte_eight_sub_80342E4(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── map_beginEnterMapOnWarpStep4_80342EC ── */
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_bg_tile_id_blocks(void);
EnterMapOnWarpResult trigger_enter_map_on_warp(void);
void navi_80340F6_impl(void);

enum { MAIN_JUMPTABLE_ENTER_MAP = 4, WARP_FADE_TYPE = 0, WARP_FADE_TIME = 0x10 };

/* Last step of the jack-in: clear the screen, then enter the new map and set up its Navi. */
void beginEnterMapOnWarpStep4(void) {
    *eToolkit.MainJumptableIndexPtr = MAIN_JUMPTABLE_ENTER_MAP;
    zero_fill_vram_zeroFillVRAM();
    zero_fill_bg_tile_id_blocks();

    GameState *game_state = eToolkit.GameStatePtr;
    game_state->EnterMapFadeType = WARP_FADE_TYPE;
    game_state->EnterMapFadeParam2 = WARP_FADE_TIME;
    trigger_enter_map_on_warp();
    navi_80340F6_impl();
}

/* map_beginEnterMapOnWarpStep4_80342EC() */
Next map_beginEnterMapOnWarpStep4_80342EC(void) {
    u32 kept_r6 = R6;
    beginEnterMapOnWarpStep4();
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── decompJackInAnimationGfx_8034314 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_sub_8046664(u32 table) {
    reset_entity_records();
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_sub_80465A0(u32 frameList) {
    spawn_emotion_records(G(EmotionRecord, frameList));
}

/* Decompress the jack-in animation graphics (chip selection screen) and set up the
 * animation state at `obj`: reset its byte at +3, copy the frame count from the
 * animation table header, initialise the animator from that table, and hand it the
 * frame list (tile 0x39 entries for tiles 0..E, 0xFF terminator). */
void jack_in_animation_gfx(Rec_jack_in_animation_gfx_obj *obj) {
    /* the copy list is not empty, so the two carried-through arguments are unused */
    process_copy_list(initRefs_8034338);

    obj->unk_03 = 0;
    obj->unk_06 = off_8034400.unk_08;

    call_sub_8046664(A_off_8034400);
    call_sub_80465A0(A_byte_8034370);
}

/* decompJackInAnimationGfx_8034314(r5 = animation state object) */
Next decompJackInAnimationGfx_8034314(void) {
    jack_in_animation_gfx(G(Rec_jack_in_animation_gfx_obj, R5));
    RETURN_TO_CALLER();
}

/* ── ow_worldMapAnimTableAdvance_80343B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueWordAlignedGFXTransfer calls its typed function queue_gfx_transfer_QueueWordAlignedGFXTransfer directly (C values, no guest registers) */
static inline void call_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, size, 3);
}

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_sub_80343B0(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sub_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_sub_80465F8_result call_sub_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_sub_80465F8_result){
        R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Per-frame advance of the world-map animation table pointed to by state.
 * state+3 holds the current 8-bit row offset into a 12-byte-per-row table
 * rooted at off_8034400; state+6 holds a 16-bit frames-remaining counter.
 * When the counter is still > 1, just decrement it. Otherwise look at the
 * next row slot: if its first word is non-zero, advance to that row; if
 * it is zero (end-of-table sentinel), wrap back to row 0 -- but keep the
 * row pointer on the row that just expired (the original assembly leaves
 * r3 unchanged in that branch, so the palette queued below comes from the
 * old row). Then queue that row's palette into VRAM, re-stamp the standard
 * 32x20 BG tile block, tick every per-frame entity handler, and drain the
 * queued GFX list. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
UpdateWorldResult update_world_map(JackInScreenState *state, u32 r10_in) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)state;
    UpdateWorldResult res;
    /* register form: r4/r6/r7 are preserved by the caller but clobbered
     * by QueueWordAlignedGFXTransfer, CopyBackgroundTiles,
     * entity_runAllUpdateHandlers_80465BC, and battle_updateEStructSprites_80465F8, so snapshot
     * them on entry and restore on exit. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    Rec_off_8034400 *base = (Rec_off_8034400 *)&off_8034400;
    u32 row_idx = LD8((u32)(uintptr_t)state + 3);
    Rec_update_world_map_row_ptr *row_ptr = G(Rec_update_world_map_row_ptr, (u32)(uintptr_t)base + row_idx);
    u32 frames_left = LD16((u32)(uintptr_t)state + 6);
    Rec_update_world_map_row_ptr *next_row_ptr;

    if ((s32)frames_left > 1) {
        /* Same row, one fewer tick on its frame counter. */
        frames_left -= 1;
        next_row_ptr = row_ptr;
    } else {
        /* Counter elapsed -- peek at the next 12-byte row slot. */
        u32 next_marker = LD32((u32)(uintptr_t)row_ptr + 0xC);
        if (next_marker == 0) {
            /* End-of-table sentinel: wrap to row 0 for the *next* tick.
             * The original keeps r3 on the row that just expired, so
             * the palette queued below still comes from that row. */
            row_idx = 0;
            frames_left = LD32((u32)(uintptr_t)base + (A_dword_8034408 - A_off_8034400));
            next_row_ptr = row_ptr;
        } else {
            /* Step to the next row and pick up its frame count. */
            row_idx += 0xC;
            next_row_ptr = G(Rec_update_world_map_row_ptr, (u32)(uintptr_t)base + row_idx);
            frames_left = LD32((u32)(uintptr_t)next_row_ptr + 8);
        }
    }

    ST8((u32)(uintptr_t)state + 3, (u8)row_idx);
    ST16((u32)(uintptr_t)state + 6, (u16)frames_left);

    /* Queue the chosen row's palette source into palette_3001960. */
    call_QueueWordAlignedGFXTransfer(LD32((u32)(uintptr_t)next_row_ptr + 4), A_palette_3001960, 0x20);
    /* Re-stamp the standard 32x20 background tile block with the world tile IDs. */
    call_CopyBackgroundTiles_sub_80343B0(0, 0, 1, G(u16, A_eTileIds2017A04), 0x20, 0x14);
    /* Tick every per-frame entity update handler. */
    call_entity_runAllUpdateHandlers_80465BC();
    /* Drain the queued GFX list; r8/r9/r10/r11/r12 come from here. */
    call_sub_80465F8_result s = call_sub_80465F8();

    /* Restore the preserved registers we snapshotted at entry. */
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;

    /* r10_in is the caller's R10; the callees that need r10 (CopyBackgroundTiles,
     * entity_runAllUpdateHandlers_80465BC) read it straight from the guest
     * register, so this parameter is just along for the ride. */
    (void)r10_in;
    res.r5 = (u32)(uintptr_t)state;
    res.r8 = s.r8;
    res.r9 = s.r9;
    res.r10 = s.r10;
    res.r11 = s.r11;
    res.r12 = s.r12;
    UpdateWorldResult closed_result = res;
    R5 = kept_r5;
    return closed_result;
}

Next ow_worldMapAnimTableAdvance_80343B0(void) {
    UpdateWorldResult res = update_world_map(G(JackInScreenState, R5), R10);
    R5 = res.r5;
    R8 = res.r8;
    R9 = res.r9;
    R10 = res.r10;
    R11 = res.r11;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── map_8034B4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

MapIds play_map_music_for_event(void);
/* generated wrapper: playCertainMapMusicBasedOnEventByte_8036e44 calls its typed function play_map_music_for_event directly (C values, no guest registers) */
static inline void call_playCertainMapMusicBasedOnEventByte_8036e44(void) {
    play_map_music_for_event();
}

struct internet_hook_regs dispatch_internet_group_hook(void);
/* generated wrapper: map_dispatchInternetGroupHook calls its typed function dispatch_internet_group_hook directly (C values, no guest registers) */
static inline void call_sub_8035028(void) {
    dispatch_internet_group_hook();
}

typedef struct {
    u32 r5, r6, r7;
} call_owPlayer_80350a8_result;
/* register form: generated wrapper: owPlayer_80350a8 has no typed C interface yet */
static inline call_owPlayer_80350a8_result call_owPlayer_80350a8(void) {
    GUEST_CALL(owPlayer_80350a8);
    return (call_owPlayer_80350a8_result){R5, R6, R7};
}

void npc_spawn_overworld_npc_objects(void);
/* generated wrapper: npc_spawnOverworldNPCObjectsForMap calls its typed function npc_spawn_overworld_npc_objects directly (C values, no guest registers) */
static inline void call_npc_spawnOverworldNPCObjectsForMap(void) {
    npc_spawn_overworld_npc_objects();
}

void apply_autoinc_event_28(void);
/* generated wrapper: map_rearmEvent28ByMapGroup_803537C calls its typed function apply_autoinc_event_28 directly (C values, no guest registers) */
static inline void call_sub_803537C(void) {
    apply_autoinc_event_28();
}

bool ow_load_event_gfx_anims_if_flagged(void);
/* generated wrapper: ow_loadEventGfxAnims calls its typed function ow_load_event_gfx_anims_if_flagged directly (C values, no guest registers) */
static inline void call_sub_80353DA(void) {
    ow_load_event_gfx_anims_if_flagged();
}

typedef struct {
    u32 r2, r10, r11;
} call_StoreMapScriptsThenRunOnInitMapScript_result;
/* register form: generated wrapper: StoreMapScriptsThenRunOnInitMapScript has no typed C interface yet */
static inline call_StoreMapScriptsThenRunOnInitMapScript_result call_StoreMapScriptsThenRunOnInitMapScript(u8 *r0,
                                                                                                           u32 r1) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    GUEST_CALL(StoreMapScriptsThenRunOnInitMapScript);
    return (call_StoreMapScriptsThenRunOnInitMapScript_result){R2, R10, R11};
}

void play_map_music(u32 pass_through_r2);
/* generated wrapper: PlayMapMusic calls its typed function play_map_music directly (C values, no guest registers) */
static inline void call_PlayMapMusic(u32 pass_through_r2) {
    play_map_music(pass_through_r2);
}

// Typed wrappers are generated for the game functions listed below; call them, don't define them.

/* Load and bring up a map: clear the per-map work block, run the music/event
 * setup helpers and the NPC spawner, run the map's on-init/on-update script
 * pair for the resolved group, then start the map's music.
 *
 * map_group/map_number index the *real-world* table by default; groups past
 * INTERNET_MAP_GROUP_START index the separate Internet table.
 *
 * The original saves r8/r9/r12 across this routine and the saved-back values
 * come from r2-r4 that it pushes before the first call. But none of the called
 * functions return r8/r9/r12 in their results, so they must be preserved by the
 * routine itself: snapshot the guest r8/r9/r12 at entry and restore them on
 * exit, exactly as the assembly does by hand.
 */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void load_map(u32 map_group, u32 map_number, u32 entry_r8, u32 entry_r9, u32 entry_r11) {
    u32 kept_r8 = R8, kept_r9 = R9;
    /* the guest calls below take these registers from here */
    R1 = map_number;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    /* register form: this routine is literally the assembly, register use is unavoidable. */
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    u32 saved_r12 = R12;

    /* Clear the 0x40-byte per-map work block at unk_2011EA0. */
    call_ZeroFillByWord(A_unk_2011EA0, 0x40);

    /* Bring the music (event-driven), the gamestate module (map_dispatchInternetGroupHook),
     * the overworld player (owPlayer_80350a8) and the map's NPCs online. */
    call_playCertainMapMusicBasedOnEventByte_8036e44();
    call_sub_8035028();
    call_owPlayer_80350a8();
    call_npc_spawnOverworldNPCObjectsForMap();

    /* map_rearmEvent28ByMapGroup_803537C runs first, then ow_loadEventGfxAnims on the r0/r1 it leaves behind.
     * Both are typed wrappers; their interface already encodes the leftover
     * semantics, so just chain them. */
    call_sub_803537C();
    call_sub_80353DA();

    /* Pick the script-pointer table for this map group, offset the group down
     * to 0 if it lives in the Internet range. */
    Rec_load_map_group_entry *script_tables = G(Rec_load_map_group_entry, A_RealWorldMapScriptPointers);
    if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        script_tables = G(Rec_load_map_group_entry, A_InternetMapScriptPointers);
        map_group -= INTERNET_MAP_GROUP_START;
    }

    /* Each group owns a pair of script tables (on-init, on-update), one entry
     * per map number. Resolve both pointer-to-pointer chains. */
    Rec_load_map_group_entry *group_entry =
        G(Rec_load_map_group_entry, (u32)(uintptr_t)script_tables + (map_group << 3));
    u8 *on_init_script = G(u8, LD32(LD32((u32)(uintptr_t)group_entry) + (map_number << 2)));
    u32 on_update_script = LD32(LD32((u32)(uintptr_t)group_entry + 4) + (map_number << 2));

    /* Store the script pair (which runs on_init for this map) and start music. */
    call_StoreMapScriptsThenRunOnInitMapScript(on_init_script, on_update_script);
    call_PlayMapMusic(R2);

    /* Restore the saved high registers exactly as the original's epilogue does. */
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    R8 = kept_r8;
    R9 = kept_r9;
}

/* map_8034B4C(r0 = map_group, r1 = map_number) -> () */
Next map_8034B4C(void) {
    load_map(R0, R1, R8, R9, R11);
    RETURN_TO_CALLER();
}
