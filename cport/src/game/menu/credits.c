/*
 * menu/credits.c
 * The credits scene.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── game_clearSceneStructAndSetMode_8138294 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_unk_2011CE0(void);
/* generated wrapper: scene_getStateBlockPtr_8138750 calls its typed function get_unk_2011CE0 directly (C values, no guest registers) */
static inline u32 call_sub_8138750_sub_8138294(void) {
    return get_unk_2011CE0();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8138294(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    CLEARED_STATE_SIZE = 0x24,
    NEXT_MAIN_JUMPTABLE_INDEX = 0x38,
};

/* Clear the 0x24-byte block returned by scene_getStateBlockPtr_8138750, then move the main
 * jumptable on to entry 0x38. */
void clear_state_and_advance(void) {
    u32 block = call_sub_8138750_sub_8138294();
    call_ZeroFillByWord_sub_8138294(block, CLEARED_STATE_SIZE);

    u8 *jumptableIndexPtr = eToolkit.MainJumptableIndexPtr;
    *jumptableIndexPtr = NEXT_MAIN_JUMPTABLE_INDEX;
}

/* game_clearSceneStructAndSetMode_8138294(r10 = toolkit) */
Next game_clearSceneStructAndSetMode_8138294(void) {
    clear_state_and_advance();
    RETURN_TO_CALLER();
}

/* ── cb_81382AC ── */
void init_credits_scene(Rec_init_credits_scene_scene *scene);
void run_mode_handler_steps(Rec_run_mode_handler_steps_record *record);
void finish_fade_into_fresh_save(Rec_finish_fade_into_fresh_save_state *state, u32 forwarded_a, u32 forwarded_b,
                                 u32 forwarded_c, u32 forwarded_d, u32 forwarded_e);
u32 get_unk_2011CE0(void);

/* Selectors of JumpTable81382C4 (a byte offset; the ROM words, in order: 0x081382d1, 0x08138349, 0x08138731). */
enum {
    RUN_PLAY_CREDITS_SCENE = 0,
    RUN_GAME_RUN_MODE_HANDLERS_AND_FRAME_TICK = 4,
    RUN_GAME_FADE_DONE_INIT_SAVE_AND_JUMP = 8,
};

/* Run the handler of the current credits scene state. The selector is a byte offset into the handler table. */
static void run_credits_scene_mode(u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d,
                                   u32 forwarded_e) {
    u8 *scene = (u8 *)(uintptr_t)get_unk_2011CE0();
    switch (*scene) {
    case RUN_PLAY_CREDITS_SCENE:
        init_credits_scene((Rec_init_credits_scene_scene *)scene);
        break;
    case RUN_GAME_RUN_MODE_HANDLERS_AND_FRAME_TICK:
        run_mode_handler_steps((Rec_run_mode_handler_steps_record *)scene);
        break;
    case RUN_GAME_FADE_DONE_INIT_SAVE_AND_JUMP:
        finish_fade_into_fresh_save((Rec_finish_fade_into_fresh_save_state *)scene, forwarded_a, forwarded_b,
                                    forwarded_c, forwarded_d, forwarded_e);
        break;
    default: /* past the handler table */
        break;
    }
}

/* cb_81382AC(no arguments) */
Next cb_81382AC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r11 = R11;
    run_credits_scene_mode(R7, R8, R9, R11, R12);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── playCreditsScene_81382D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_playCreditsScene_81382D0(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_playCreditsScene_81382D0(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_playCreditsScene_81382D0(void) {
    zero_fill_bg_tile_id_blocks();
}

RenderInfo *reset_render_info_control(void);
/* generated wrapper: render_setLcdControlTo0x40_8138758 calls its typed function reset_render_info_control directly (C values, no guest registers) */
static inline RenderInfo *call_sub_8138758_playCreditsScene_81382D0(void) {
    return reset_render_info_control();
}

S2001c04Read read_s2001c04_field_18(void);
/* generated wrapper: toolkit_getS2001c04Word18_8000E28 calls its typed function read_s2001c04_field_18 directly (C values, no guest registers) */
static inline u32 call_sub_8000E28(void) {
    return read_s2001c04_field_18().value;
}

void init_credits_overworld(void);
void reset_entity_records(void);
void init_text_graphics(void);
u32 count_event_chips(s32 chip_type);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

enum {
    FRAMES_PER_MINUTE = 60 * 60,
    FRAMES_PER_HOUR = 60 * FRAMES_PER_MINUTE,
    CHIP_TALLY_FIRST = 0,
    CHIP_TALLY_SECOND = 1,
    CHIP_TALLY_THIRD = 2,
    CREDITS_MUSIC_CALLEE_ARG = 0x40,
    CREDITS_START_TIMER_FRAMES = 120,
    CREDITS_START_STATE = 4
};

/* Render info, layout as this function uses it: six halfwords cleared for the credits. */
typedef struct {
    u8 pad_00[0x10];
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u16 unk_16;
    u16 unk_18;
    u16 unk_1A;
} CreditsRenderClear;

/* Clear the six halfwords of the render info block. */
static void clear_credits_render_values(CreditsRenderClear *render_info) {
    render_info->unk_10 = 0;
    render_info->unk_12 = 0;
    render_info->unk_14 = 0;
    render_info->unk_16 = 0;
    render_info->unk_18 = 0;
    render_info->unk_1A = 0;
}

/* Set up the credits scene: reset video and the overworld, record the play time and
 * chip counts shown in the credits, start the song and arm the scene timer. */
void init_credits_scene(Rec_init_credits_scene_scene *scene) {
    call_zeroFillVRAM_playCreditsScene_81382D0();
    call_ZeroFill_byte_3001960_playCreditsScene_81382D0();
    call_ZeroFillGFX30025c0_playCreditsScene_81382D0();

    init_credits_overworld();

    clear_credits_render_values((CreditsRenderClear *)call_sub_8138758_playCreditsScene_81382D0());

    reset_entity_records();
    init_text_graphics();

    u32 play_time = call_sub_8000E28();
    scene->unk_20 = play_time;

    /* Split the play time (in frames) into hours and minutes, with signed division. */
    s32 frames = play_time;
    scene->unk_0A = frames / FRAMES_PER_HOUR;
    scene->unk_0B = (frames % FRAMES_PER_HOUR) / FRAMES_PER_MINUTE;

    /* Count the event flag chips in each of the three categories. */
    scene->unk_0E = count_event_chips(CHIP_TALLY_FIRST);
    scene->unk_10 = count_event_chips(CHIP_TALLY_SECOND);
    scene->unk_12 = count_event_chips(CHIP_TALLY_THIRD);

    /* The handed-back values of PlayMusic are not needed here. */
    play_music_PlayMusic(SONG_CREDITS, CREDITS_MUSIC_CALLEE_ARG, 0, 0, 0);

    scene->unk_04 = CREDITS_START_TIMER_FRAMES;
    scene->unk_00 = CREDITS_START_STATE;
    scene->unk_01 = 0;
}

/* playCreditsScene_81382D0: thin adapter. */
Next playCreditsScene_81382D0(void) {
    init_credits_scene(G(Rec_init_credits_scene_scene, R5));
    RETURN_TO_CALLER();
}

/* ── game_runModeHandlersAndFrameTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result_game_runModeHandlersAndFrameTick;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_game_runModeHandlersAndFrameTick
call_entity_runAllUpdateHandlers_80465BC_game_runModeHandlersAndFrameTick(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_game_runModeHandlersAndFrameTick){R2, R3, R4,  R5,  R6, R7,
                                                                                              R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateEStructSprites_80465F8_result_game_runModeHandlersAndFrameTick;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_game_runModeHandlersAndFrameTick
call_battle_updateEStructSprites_80465F8_game_runModeHandlersAndFrameTick(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_game_runModeHandlersAndFrameTick){R2, R3, R4,  R5,  R6, R7,
                                                                                              R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: ow_perFrameUpdateAndRender has no typed C interface yet */
static inline void call_ow_perFrameUpdateAndRender(u32 r2, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ow_perFrameUpdateAndRender);
}

/* Calls one mode handler. r0 = handler address, r1 = state index, as the original sets them. */
static void call_mode_handler_game_runModeHandlersAndFrameTick(
    u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Runs the mode handler selected by the state byte at +1, repeating while the byte at +0
 * is 4 and the step counter has not run out. Then runs the entity update, sprite update
 * and overworld render. */
/* register form: the step counter is guest r7, which a mode handler may change, so it is
 * read back from R7 after every call, as the original does. The original pushes and pops
 * r7, so the entry value is saved and restored here. */
void run_mode_handler_steps(Rec_run_mode_handler_steps_record *record) {
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)record;

    /* Counter starts at 0x10 when the byte at +9 is set, otherwise 1. */
    R7 = (LD8((u32)(uintptr_t)record + 9) != 0) ? 0x10 : 1;

    for (;;) {
        u32 state = LD8((u32)(uintptr_t)record + 1);
        call_mode_handler_game_runModeHandlersAndFrameTick(LD32(A_off_813837C + state), state);

        if (LD8((u32)(uintptr_t)record) != 4) {
            break;
        }

        R7 -= 1;
        if (R7 == 0) {
            break;
        }
    }

    call_entity_runAllUpdateHandlers_80465BC_game_runModeHandlersAndFrameTick();
    call_battle_updateEStructSprites_80465F8_game_runModeHandlersAndFrameTick();
    call_ow_perFrameUpdateAndRender(R2, R8, R9, R11, R12);

    R7 = saved_r7;
}

/* game_runModeHandlersAndFrameTick: 08138348-08138376 THUMB, bn6f asm36.s:17998
 * The callees leave their results in the guest registers; the adapter writes no outputs. */
Next game_runModeHandlersAndFrameTick(void) {
    run_mode_handler_steps(G(Rec_run_mode_handler_steps_record, R5));
    RETURN_TO_CALLER();
}

/* ── t4_delayedScreenScrollFade ── */
/* Screen-fade hold timer: a u16 countdown in the object's state. While it stays
 * positive after the decrement, nothing else happens. When it runs out, program
 * the display settings in the render info, start the screen fade, clear the
 * timer, and move the object to its done state. */
enum {
    SCREEN_FADE_LCD_CONTROL = 0x1240,
    SCREEN_FADE_BG2_CONTROL = 0x1D00,
    SCREEN_FADE_BG3_CONTROL = 0x1E89,
    DELAYED_FADE_TYPE = 8,
    DELAYED_FADE_STEP = 4,
    FIRST_FADE_SLOT_OFFSET_t4_delayedScreenScrollFade = 0,
    DELAYED_FADE_STATE_DONE = 4
};

/* The background settings in the render info, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u16 bg2Control;
    u16 bg3Control;
} DelayedFadeBackgroundSettings;

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* Fills in the fade's results only when the timer runs out and the fade is started. */
static void tick_delayed_screen_fade(Rec_tick_delayed_screen_fade_state *state, ScreenFadeResult *fade) {
    s32 timer = state->unk_04 - 1;
    state->unk_04 = timer;
    if (timer > 0) {
        return;
    }

    RenderInfo *render = eToolkit.RenderInfoPtr;
    DelayedFadeBackgroundSettings *backgrounds = (DelayedFadeBackgroundSettings *)eToolkit.RenderInfoPtr;
    render->LCDControl = SCREEN_FADE_LCD_CONTROL;
    backgrounds->bg2Control = SCREEN_FADE_BG2_CONTROL;
    backgrounds->bg3Control = SCREEN_FADE_BG3_CONTROL;

    *fade = set_screen_fade(DELAYED_FADE_TYPE, DELAYED_FADE_STEP, FIRST_FADE_SLOT_OFFSET_t4_delayedScreenScrollFade);

    state->unk_04 = 0;
    state->unk_01 = DELAYED_FADE_STATE_DONE;
}

/* t4_delayedScreenScrollFade(r5 = state) -> r2 r5 (r5 unchanged) */
Next t4_delayedScreenScrollFade(void) {
    ScreenFadeResult fade = {.fade_params = R2};
    tick_delayed_screen_fade(G(Rec_tick_delayed_screen_fade_state, R5), &fade);
    R2 = fade.fade_params;
    RETURN_TO_CALLER();
}

/* ── startFadeState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_startFadeState(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    FADE_STATE_FADE_TYPE = 0x80,              /* fade type this state starts */
    FADE_STATE_FADE_STEP = 0xFF,              /* step value; SetScreenFade takes it as 0x100 */
    FADE_STATE_FIRST_STEP = 8,                /* step the state object starts at */
    FIRST_FADE_SLOT_OFFSET_startFadeState = 0 /* the fade goes into the first fade slot */
};

/* Unless the wrapper reports a running screen fade, start one and set up the
 * fade state object. Returns the fade parameters address left by the fade
 * start, or the passed-in value when nothing was started. */
static u32 start_fade_state(Rec_start_fade_state_fade_state *fade_state, u32 fade_params) {
    if (call_IsScreenFadeActive_startFadeState()) {
        return fade_params;
    }

    ScreenFadeResult fade =
        set_screen_fade(FADE_STATE_FADE_TYPE, FADE_STATE_FADE_STEP, FIRST_FADE_SLOT_OFFSET_startFadeState);
    fade_state->unk_18 = A_screenFadeScriptPrimary_8138944; /* script pointer */
    fade_state->unk_1C = A_byte_8138B90;                    /* script data */
    fade_state->unk_0C = 0;
    fade_state->unk_01 = FADE_STATE_FIRST_STEP;
    fade_state->unk_02 = 0;
    return fade.fade_params;
}

/* startFadeState: r5 = fade object -> r2 = fade parameters (if a fade was started), r5 unchanged */
Next startFadeState(void) {
    R2 = start_fade_state(G(Rec_start_fade_state_fade_state, R5), R2);
    RETURN_TO_CALLER();
}

/* ── game_dispatchStepThenSubstep_81383F4 ── */
SequenceScratch dispatch_sequence_opcodes(Rec_dispatch_sequence_opcodes_object *object, u32 scratch_value,
                                          u32 carried_first, u32 carried_second, u32 carried_third);
BgScrollYStepResult step_bg_scroll_y(Rec_bg_scroll_y_with_timer_obj *obj, u32 strip_tile);
u32 tick_scroll_timer(Rec_bg_scroll_y_with_timer_obj *obj);
void run_npc_script(Rec_run_npc_script_actor *actor, u32 *fade_params);
void return_to_caller_stub_game_emptyHandler_81386EC(void);
void tick_object_countdown(Rec_tick_object_countdown_object *object);
/* Selectors of off_8138420 (a byte offset; the ROM words, in order: 0x08138601, 0x081386ed, 0x081386f1). */
enum {
    RUN_OW_RUN_SCRIPT_UNTIL_NONZERO = 0,
    RUN_GAME_EMPTY_HANDLER = 4,
    RUN_OBJECT_COUNTDOWN_TIMER = 8,
};

/* Selectors of off_8138410 (a byte offset; the ROM words, in order: 0x0813842d, 0x081385bd, 0x081385f1). */
enum {
    RUN_GAME_DISPATCH_SEQUENCE_OPCODES = 0,
    RUN_GAME_STEP_BG_SCROLL_YWITH_TIMER = 4,
    RUN_TICK_SCROLL_TIMER = 8,
};

/* Run the handler of the credits' current step, then the handler of its substep. Both selectors are byte offsets into
 * their tables; the second is read after the first handler has run. */
static void dispatch_step_then_substep(BattleObject *object, u32 scratch_value, u32 strip_tile, u32 carried_first,
                                       u32 carried_second, u32 carried_third) {
    /* what the handlers leave in these is not read after the call */
    u32 fade_params = scratch_value;
    switch (object->Type) {
    case RUN_GAME_DISPATCH_SEQUENCE_OPCODES:
        dispatch_sequence_opcodes((Rec_dispatch_sequence_opcodes_object *)object, scratch_value, carried_first,
                                  carried_second, carried_third);
        break;
    case RUN_GAME_STEP_BG_SCROLL_YWITH_TIMER:
        step_bg_scroll_y((Rec_bg_scroll_y_with_timer_obj *)object, strip_tile);
        break;
    case RUN_TICK_SCROLL_TIMER:
        tick_scroll_timer((Rec_bg_scroll_y_with_timer_obj *)object);
        break;
    default: /* past the handler table */
        break;
    }
    switch (object->ListIndex) {
    case RUN_OW_RUN_SCRIPT_UNTIL_NONZERO:
        run_npc_script((Rec_run_npc_script_actor *)object, &fade_params);
        break;
    case RUN_GAME_EMPTY_HANDLER:
        return_to_caller_stub_game_emptyHandler_81386EC();
        break;
    case RUN_OBJECT_COUNTDOWN_TIMER:
        tick_object_countdown((Rec_tick_object_countdown_object *)object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* game_dispatchStepThenSubstep_81383F4(r5 = the object) */
Next game_dispatchStepThenSubstep_81383F4(void) {
    u32 saved_r5 = R5;
    dispatch_step_then_substep(G(BattleObject, R5), R2, R3, R4, R6, R7);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── game_dispatchSequenceOpcodes_813842C ── */
u32 sprite_advance_anim_frame(u32 r0, u32 r1, u32 r2, Rec_sprite_advance_anim_frame_animEntry *animEntry, u32 r4,
                              Rec_bg_copyTilesetStrip_impl_tileset *sprite, u32 r6, u32 r7);
StartBgScrollYResult start_bg_scroll_y_with_timer(Rec_start_bg_scroll_y_with_timer_command *command,
                                                  Rec_bg_scroll_y_with_timer_obj *scroll);
u32 start_script_command(Rec_start_script_command_script *script, Rec_bg_scroll_y_with_timer_obj *obj);
u32 clear_type25_and_advance(Rec_clear_type25_and_advance_controller *controller);
u32 copy_tile_band_and_advance(u32 script_pos, u32 carried_value, Rec_copy_bg_tile_band_record *work);
u32 publish_params_and_animate(u32 forwardedAddress, Rec_sprite_advance_anim_frame_animEntry *animEntry,
                               Rec_publish_and_advance_anim_object *object, u32 forwardedValueA, u32 forwardedValueB,
                               u32 forwardedValueC);
u32 publish_value_and_advance_anim(Rec_publish_and_advance_anim_object *object, u32 passthrough_a,
                                   Rec_sprite_advance_anim_frame_animEntry *anim_entry, u32 passthrough_b,
                                   u32 passthrough_c, u32 passthrough_d);
u32 record_anim_and_advance_sprite(u32 frame_arg, Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                                   Rec_publish_and_advance_anim_object *object, u32 passed_value4, u32 passed_value6,
                                   u32 passed_value7);
u32 publish_and_advance_anim(u32 anim_data, Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                             Rec_publish_and_advance_anim_object *object, u32 carried_first, u32 carried_second,
                             u32 carried_third);
void stub_return_to_caller_sub_8138580(void);
u32 run_fade_screen_command(Rec_run_fade_screen_command_script_state *script_state,
                            Rec_run_fade_screen_command_cmd *cmd);
u32 script_cmd_start_fade(Rec_script_cmd_start_fade_cursor *cursor,
                          Rec_script_cmd_start_fade_script_state *script_state);
u32 store_script_byte_arg(Rec_store_script_byte_arg_script *script, Rec_store_script_byte_arg_state *state);

/* Sequence opcodes: each is a byte offset into the handler table. */
enum {
    OPCODE_ADVANCE_ANIM = 0x0,
    OPCODE_START_BG_SCROLL_Y = 0x4,
    OPCODE_LOAD_PARAM_STEP = 0x8,
    OPCODE_CLEAR_TYPE25 = 0xC,
    OPCODE_COPY_TILE_BAND = 0x10,
    OPCODE_PUBLISH_PARAMS_AND_ANIMATE = 0x14,
    OPCODE_PUBLISH_VALUE_E_AND_ANIMATE = 0x18,
    OPCODE_PUBLISH_VALUE_10_AND_ANIMATE = 0x1C,
    OPCODE_PUBLISH_VALUE_12_AND_ANIMATE = 0x20,
    OPCODE_NOP = 0x24,
    OPCODE_FADE_SCREEN = 0x28,
    OPCODE_START_FADE_8 = 0x2C,
    OPCODE_SET_STATE_BYTE = 0x30
};

/* Mask that keeps every bit of the value the handlers' own calls left behind. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Run sequence opcodes for the object until a handler returns nonzero.
 * The script pointer is at object+0x18; the opcode byte is already a byte offset
 * into the handler table. A handler that returns 0 means "keep going". */
SequenceScratch dispatch_sequence_opcodes(Rec_dispatch_sequence_opcodes_object *object, u32 scratch_value,
                                          u32 carried_first, u32 carried_second, u32 carried_third) {
    SequenceScratch scratch = {KEEP_ALL_BITS, 0};
    u32 result;

    do {
        u8 *script = object->unk_18;
        u8 opcode = *script;

        switch (opcode) {
        case OPCODE_ADVANCE_ANIM:
            result = sprite_advance_anim_frame(
                off_8138444[0], A_off_8138444, scratch_value, (Rec_sprite_advance_anim_frame_animEntry *)script,
                carried_first, (Rec_bg_copyTilesetStrip_impl_tileset *)object, carried_second, carried_third);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_START_BG_SCROLL_Y: {
            StartBgScrollYResult scroll = start_bg_scroll_y_with_timer(
                (Rec_start_bg_scroll_y_with_timer_command *)script, (Rec_bg_scroll_y_with_timer_obj *)object);
            result = scroll.started;
            scratch_value = scroll.step_result;
            scratch.keep_mask = 0;
            scratch.new_value = scroll.step_result;
            break;
        }
        case OPCODE_LOAD_PARAM_STEP:
            result = start_script_command((Rec_start_script_command_script *)script,
                                          (Rec_bg_scroll_y_with_timer_obj *)object);
            break;
        case OPCODE_CLEAR_TYPE25:
            result = clear_type25_and_advance((Rec_clear_type25_and_advance_controller *)object);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_COPY_TILE_BAND:
            result =
                copy_tile_band_and_advance((uintptr_t)script, carried_first, (Rec_copy_bg_tile_band_record *)object);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_PUBLISH_PARAMS_AND_ANIMATE:
            result = publish_params_and_animate(A_off_8138444, (Rec_sprite_advance_anim_frame_animEntry *)script,
                                                (Rec_publish_and_advance_anim_object *)object, carried_first,
                                                carried_second, carried_third);
            scratch_value = (uintptr_t)eToolkit.Unk200a220_Ptr;
            scratch.keep_mask = 0;
            scratch.new_value = scratch_value;
            break;
        case OPCODE_PUBLISH_VALUE_E_AND_ANIMATE:
            result = publish_value_and_advance_anim((Rec_publish_and_advance_anim_object *)object, A_off_8138444,
                                                    (Rec_sprite_advance_anim_frame_animEntry *)script, carried_first,
                                                    carried_second, carried_third);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_PUBLISH_VALUE_10_AND_ANIMATE:
            result = record_anim_and_advance_sprite(A_off_8138444, (Rec_sprite_advance_anim_frame_animEntry *)script,
                                                    (Rec_publish_and_advance_anim_object *)object, carried_first,
                                                    carried_second, carried_third);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_PUBLISH_VALUE_12_AND_ANIMATE:
            result = publish_and_advance_anim(A_off_8138444, (Rec_sprite_advance_anim_frame_animEntry *)script,
                                              (Rec_publish_and_advance_anim_object *)object, carried_first,
                                              carried_second, carried_third);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_NOP:
            stub_return_to_caller_sub_8138580();
            /* the nop hands back no result, so the sequence stops here */
            result = 1;
            break;
        case OPCODE_FADE_SCREEN:
            result = run_fade_screen_command((Rec_run_fade_screen_command_script_state *)object,
                                             (Rec_run_fade_screen_command_cmd *)script);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_START_FADE_8:
            result = script_cmd_start_fade((Rec_script_cmd_start_fade_cursor *)script,
                                           (Rec_script_cmd_start_fade_script_state *)object);
            scratch.keep_mask = KEEP_ALL_BITS;
            scratch.new_value = 0;
            break;
        case OPCODE_SET_STATE_BYTE:
            result = store_script_byte_arg((Rec_store_script_byte_arg_script *)script,
                                           (Rec_store_script_byte_arg_state *)object);
            break;
        default:
            /* opcodes past the handler table do not occur */
            result = 1;
            break;
        }
    } while (result == 0);

    return scratch;
}

Next game_dispatchSequenceOpcodes_813842C(void) {
    u32 object = R5;
    SequenceScratch scratch =
        dispatch_sequence_opcodes(G(Rec_dispatch_sequence_opcodes_object, object), R2, R4, R6, R7);
    R2 = (R2 & scratch.keep_mask) | scratch.new_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_advanceAnimFrame ── */
enum {
    FRAME_RENDER_LENGTH = 0xC, /* length setting for the frame graphics renderer */
    FRAME_COUNTER_MASK = 0xF,  /* the sprite's frame counter is 4 bits wide */
    ANIM_ENTRY_STRIDE = 4      /* bytes from one animation entry to the next */
};

void queue_sheet_gfx_upload(Rec_publish_and_advance_anim_object *sheet);
u32 bg_copyTilesetStrip_impl(Rec_bg_copyTilesetStrip_impl_strip *strip, Rec_bg_copyTilesetStrip_impl_tileset *tileset);

/* Decompress the current animation frame's graphics, queue the sprite sheet upload and
 * copy the tileset strip, then advance the sprite's frame counter (wraps at 16) and
 * point it at the next animation entry. */
AdvanceAnimFrameResult advance_anim_frame(Rec_sprite_advance_anim_frame_animEntry *animEntry,
                                          Rec_bg_copyTilesetStrip_impl_tileset *sprite) {
    /* Decompress the frame (frame index = second byte of the animation entry). */
    TextDrawing text = {
        .archive = (const u16 *)(uintptr_t)A_byte_2017A00,
        .entry = animEntry->unk_01,
        .bitmap = (u8 *)(uintptr_t)A_eDecompBuffer2013A00,
        .vram_dest = A_eDecompBuffer2014A00,
        .columns = FRAME_RENDER_LENGTH,
        .rows = 1,
        .glyphs = chatboxFontGlyphTiles_86ACD60,
        .tiles = (Rec_copy_tile_dest *)(uintptr_t)A_unk_2014000,
    };
    draw_archive_text(&text);

    /* Queue the sheet's graphics upload, then copy the tileset strip. */
    queue_sheet_gfx_upload((Rec_publish_and_advance_anim_object *)sprite);
    u32 stripResult = bg_copyTilesetStrip_impl((Rec_bg_copyTilesetStrip_impl_strip *)animEntry, sprite);

    /* Advance the frame counter. */
    sprite->unk_0D = (sprite->unk_0D + 1) & FRAME_COUNTER_MASK;

    /* Point the sprite at the next animation entry. */
    sprite->unk_18 = (uintptr_t)animEntry + ANIM_ENTRY_STRIDE;

    return (AdvanceAnimFrameResult){0, stripResult};
}

/* Entry point for other C code: only the animation entry and the sprite matter.
 * Returns the status (always 0); the strip copy's result is not passed on. */
u32 sprite_advance_anim_frame(u32 r0, u32 r1, u32 r2, Rec_sprite_advance_anim_frame_animEntry *animEntry, u32 r4,
                              Rec_bg_copyTilesetStrip_impl_tileset *sprite, u32 r6, u32 r7) {
    return advance_anim_frame(animEntry, sprite).status;
}

/* sprite_advanceAnimFrame(r3 = animation entry, r5 = sprite) -> r0 = 0, r2 = strip copy result */
Next sprite_advanceAnimFrame(void) {
    u32 held_r4 = R4, held_r5 = R5, held_r6 = R6, held_r7 = R7;
    AdvanceAnimFrameResult result =
        advance_anim_frame(G(Rec_sprite_advance_anim_frame_animEntry, R3), G(Rec_bg_copyTilesetStrip_impl_tileset, R5));
    R0 = result.status;
    R2 = result.stripResult;
    R4 = held_r4, R5 = held_r5, R6 = held_r6, R7 = held_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueSheetGfxUpload ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Upload one sheet's graphics to VRAM. Each sheet slot is 0x600 bytes, and the
 * slot index is the byte at offset 0xD of the sheet structure in r5. The data is
 * copied from the shared decompression buffer to VRAM at base + index * 0x600. */
#define VRAM_BASE       0x6000000
#define SHEET_GFX_BYTES 0x600

void queue_sheet_gfx_upload(Rec_publish_and_advance_anim_object *sheet) {
    u32 slot = sheet->unk_0D;
    u32 vram_dest = VRAM_BASE + slot * SHEET_GFX_BYTES;

    call_QueueEightWordAlignedGFXTransfer(A_eDecompBuffer2014A00, vram_dest, SHEET_GFX_BYTES);
}

/* sprite_queueSheetGfxUpload(r5 = sheet) -> r3-r7 preserved.
 * The original pushes and pops r3, so r3 is restored after the transfer call
 * (the callee's wrapper changes it). */
Next sprite_queueSheetGfxUpload(void) {
    Rec_bg_copyTilesetStrip_impl_strip *saved_r3 = G(Rec_bg_copyTilesetStrip_impl_strip, R3);
    queue_sheet_gfx_upload(G(Rec_publish_and_advance_anim_object, R5));
    R3 = (u32)(uintptr_t)saved_r3;
    RETURN_TO_CALLER();
}

/* ── game_startBgScrollYFromScript_81384E0 ── */
u32 bg_scroll_y_with_timer(Rec_bg_scroll_y_with_timer_obj *obj);

enum { SCROLL_FRAMES_PER_DURATION_UNIT = 0x40, STATE_SCROLL_Y_WITH_TIMER = 4 };

/* Start a vertical background scroll step from a script command.
 * The command's argument byte is the duration in units of 0x40 frames.
 * Stores the timer, switches the scroll object to the timed Y scroll state and runs the first step right away.
 * Then saves the position of the next command and returns 1, along with what the first step returned. */
StartBgScrollYResult start_bg_scroll_y_with_timer(Rec_start_bg_scroll_y_with_timer_command *command,
                                                  Rec_bg_scroll_y_with_timer_obj *scroll) {
    StartBgScrollYResult result;
    u32 duration = command->unk_01;

    scroll->unk_04 = duration * SCROLL_FRAMES_PER_DURATION_UNIT;
    scroll->unk_02 = STATE_SCROLL_Y_WITH_TIMER;

    result.step_result = bg_scroll_y_with_timer(scroll);
    /* the next command follows the opcode and its argument byte */
    scroll->unk_18 = (uintptr_t)(command + 1);

    result.started = 1;
    return result;
}

/* game_startBgScrollYFromScript_81384E0(r3 = command pointer, r5 = scroll object) -> r0 = 1, r2 = first step's result */
Next game_startBgScrollYFromScript_81384E0(void) {
    StartBgScrollYResult result = start_bg_scroll_y_with_timer(G(Rec_start_bg_scroll_y_with_timer_command, R3),
                                                               G(Rec_bg_scroll_y_with_timer_obj, R5));
    R0 = result.started;
    R2 = result.step_result;
    RETURN_TO_CALLER();
}

/* ── bgEffect_loadScriptParamStep_81384FC ── */
u32 tick_scroll_timer(Rec_bg_scroll_y_with_timer_obj *obj);

enum {
    STATE_SCROLL_TIMER = 8, /* object state this command switches to before ticking the timer */
    SCRIPT_COMMAND_SIZE = 2 /* opcode byte and one argument byte */
};

/* Script command with a one-byte argument: store the argument in the object,
 * switch the object to the scroll timer state, tick the timer once, then save
 * the position of the next command. Always returns 1. */
u32 start_script_command(Rec_start_script_command_script *script, Rec_bg_scroll_y_with_timer_obj *obj) {
    u8 argument = script->unk_01;

    obj->unk_04 = argument;
    obj->unk_02 = STATE_SCROLL_TIMER;
    tick_scroll_timer(obj);

    obj->unk_18 = (uintptr_t)script + SCRIPT_COMMAND_SIZE;
    return 1;
}

/* bgEffect_loadScriptParamStep_81384FC(r3 = script position, r5 = object) -> r0 */
Next bgEffect_loadScriptParamStep_81384FC(void) {
    R0 = start_script_command(G(Rec_start_script_command_script, R3), G(Rec_bg_scroll_y_with_timer_obj, R5));
    RETURN_TO_CALLER();
}

/* ── object_clearType25AndAdvance ── */
u32 free_all_objects_of_type_25(void);

enum {
    CONTROLLER_STATE_AFTER_CLEAR = 0x0C /* state the controller moves to when the objects are cleared */
};

/* Controlling structure, layout as this function uses it. */
typedef struct {
    u8 pad_00[1];
    u8 State;
    u8 pad_02[0x16];
    u32 unk_18;
} Clear25Controller;

typedef struct {
    u32 status;            /* always 1 */
    u32 objectMemoryEntry; /* address of the ObjectMemoryPointers entry where the free routine stopped */
} Clear25Result;

/* Move the controller to its next state, free every type 25 object, then record
 * the address just past the free routine's active-bitfield table position. */
static Clear25Result clear_type25_objects(Rec_clear_type25_and_advance_controller *controller) {
    Clear25Controller *state = (Clear25Controller *)controller;

    state->State = CONTROLLER_STATE_AFTER_CLEAR;

    u32 slot = free_all_objects_of_type_25();

    state->unk_18 = A_ActiveObjectBitfieldPointers + slot + 1;
    return (Clear25Result){1, A_ObjectMemoryPointers + slot};
}

/* Clear all type 25 objects and advance the controller. Always returns 1. */
u32 clear_type25_and_advance(Rec_clear_type25_and_advance_controller *controller) {
    return clear_type25_objects(controller).status;
}

/* object_clearType25AndAdvance(r5 = controller) -> r0 = 1, r2 = object memory entry */
Next object_clearType25AndAdvance(void) {
    u32 caller_lr = LR;
    Clear25Result result = clear_type25_objects(G(Rec_clear_type25_and_advance_controller, R5));
    R0 = result.status;
    R2 = result.objectMemoryEntry;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── game_sequenceOpCopyBgTileBand_8138528 ── */
CopyTilesResult draw_bg_tile_band(Rec_copy_bg_tile_band_record *record);

/* Values the work record's step byte takes. */
enum { STEP_BAND_COPIED = 1 };

/* Sequence op: copy one band of background tiles, record the position following
 * the current one and move the routine to its next step. Always returns 0.
 * offset is set from the last copy_bg_tile_band call. */
u32 copy_tile_band_and_advance_with_offset(u32 script_pos, u32 carried_value, Rec_copy_bg_tile_band_record *work,
                                           u32 *offset) {
    *offset = draw_bg_tile_band(work).offset;

    work->unk_18 = script_pos + 1;
    work->unk_08 = STEP_BAND_COPIED;
    return 0;
}

/* The same for callers that do not need offset. */
u32 copy_tile_band_and_advance(u32 script_pos, u32 carried_value, Rec_copy_bg_tile_band_record *work) {
    u32 offset = 0;
    return copy_tile_band_and_advance_with_offset(script_pos, carried_value, work, &offset);
}

/* game_sequenceOpCopyBgTileBand_8138528(r3 = script position, r5 = work record) -> r0 = 0; r2 as the tile copy leaves it */
Next game_sequenceOpCopyBgTileBand_8138528(void) {
    u32 carried_value = R4;
    u32 record = R5;
    R0 = copy_tile_band_and_advance_with_offset(R3, carried_value, G(Rec_copy_bg_tile_band_record, record), &R2);
    R4 = carried_value;
    R5 = record;
    RETURN_TO_CALLER();
}

/* ── sprite_loadFrameParamsAndAdvance_813853C ── */
AdvanceAnimFrameResult advance_anim_frame(Rec_sprite_advance_anim_frame_animEntry *animEntry,
                                          Rec_bg_copyTilesetStrip_impl_tileset *sprite);

/* Publish the object's bytes at +0xA and +0xB as two words in the toolkit's
 * unk200a220 block, then step the sprite animation by one frame.
 * The other arguments are only forwarded to the animation step, whose result
 * is returned.
 * strip_result is set from the last sprite_advance_anim_frame call. */
u32 publish_params_and_animate_with_strip_result(u32 forwardedAddress,
                                                 Rec_sprite_advance_anim_frame_animEntry *animEntry,
                                                 Rec_publish_and_advance_anim_object *object, u32 forwardedValueA,
                                                 u32 forwardedValueB, u32 forwardedValueC, u32 *strip_result) {
    S200A220 *block = eToolkit.Unk200a220_Ptr;
    u32 first = object->unk_0A;
    u32 second;

    block->Unk_08 = first;
    second = object->unk_0B;
    block->Unk_0c = second;

    /* the second byte and the block address are also handed on to the animation step */
    AdvanceAnimFrameResult frame_result = advance_anim_frame(animEntry, (Rec_bg_copyTilesetStrip_impl_tileset *)object);
    *strip_result = frame_result.stripResult;
    return frame_result.status;
}

/* The same for callers that do not need strip_result. */
u32 publish_params_and_animate(u32 forwardedAddress, Rec_sprite_advance_anim_frame_animEntry *animEntry,
                               Rec_publish_and_advance_anim_object *object, u32 forwardedValueA, u32 forwardedValueB,
                               u32 forwardedValueC) {
    u32 strip_result = 0;
    return publish_params_and_animate_with_strip_result(forwardedAddress, animEntry, object, forwardedValueA,
                                                        forwardedValueB, forwardedValueC, &strip_result);
}

/* sprite_loadFrameParamsAndAdvance_813853C(r1, r3, r5 = object) -> r0; r2 = unk200a220 block unless the animation step changes it */
Next sprite_loadFrameParamsAndAdvance_813853C(void) {
    R2 = (u32)(uintptr_t)eToolkit.Unk200a220_Ptr;
    R0 = publish_params_and_animate_with_strip_result(R1, G(Rec_sprite_advance_anim_frame_animEntry, R3),
                                                      G(Rec_publish_and_advance_anim_object, R5), R4, R6, R7, &R2);
    RETURN_TO_CALLER();
}

/* ── sprite_copyHalfwordAndAdvanceAnim_8138550 ── */
AdvanceAnimFrameResult advance_anim_frame(Rec_sprite_advance_anim_frame_animEntry *animEntry,
                                          Rec_bg_copyTilesetStrip_impl_tileset *sprite);

/* Publish the object's halfword at +0xE to word 8 of the toolkit's 0x200A220 block,
 * then advance the object's sprite animation by one frame.
 * The published value and the block address are also handed to the animation routine;
 * the other arguments are passed through from the caller. Returns the routine's result.
 * strip_result is set from the last sprite_advance_anim_frame call. */
u32 publish_value_and_advance_anim_with_strip_result(Rec_publish_and_advance_anim_object *object, u32 passthrough_a,
                                                     Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                                                     u32 passthrough_b, u32 passthrough_c, u32 passthrough_d,
                                                     u32 *strip_result) {
    S200A220 *block = eToolkit.Unk200a220_Ptr;
    u32 value = object->unk_0E;

    block->Unk_08 = value;
    AdvanceAnimFrameResult frame_result =
        advance_anim_frame(anim_entry, (Rec_bg_copyTilesetStrip_impl_tileset *)object);
    *strip_result = frame_result.stripResult;
    return frame_result.status;
}

/* The same for callers that do not need strip_result. */
u32 publish_value_and_advance_anim(Rec_publish_and_advance_anim_object *object, u32 passthrough_a,
                                   Rec_sprite_advance_anim_frame_animEntry *anim_entry, u32 passthrough_b,
                                   u32 passthrough_c, u32 passthrough_d) {
    u32 strip_result = 0;
    return publish_value_and_advance_anim_with_strip_result(object, passthrough_a, anim_entry, passthrough_b,
                                                            passthrough_c, passthrough_d, &strip_result);
}

/* sprite_copyHalfwordAndAdvanceAnim_8138550(r5 = object; r1, r3, r4, r6, r7 passed through to the animation routine)
 * r0 is the animation routine's result. */
Next sprite_copyHalfwordAndAdvanceAnim_8138550(void) {
    R0 = publish_value_and_advance_anim_with_strip_result(G(Rec_publish_and_advance_anim_object, R5), R1,
                                                          G(Rec_sprite_advance_anim_frame_animEntry, R3), R4, R6, R7,
                                                          &R2);
    RETURN_TO_CALLER();
}

/* ── sprite_copyHalfwordAndAdvanceAnim_8138560 ── */
AdvanceAnimFrameResult advance_anim_frame(Rec_sprite_advance_anim_frame_animEntry *animEntry,
                                          Rec_bg_copyTilesetStrip_impl_tileset *sprite);

/* Publish the object's current animation halfword (object +0x10) to the
 * Unk200a220 work area (+8), then advance its sprite animation by one frame.
 * Returns what the animation advance returns. The other arguments are only
 * passed on to it.
 * strip_result is set from the last sprite_advance_anim_frame call. */
u32 record_anim_and_advance_sprite_with_strip_result(u32 frame_arg, Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                                                     Rec_publish_and_advance_anim_object *object, u32 passed_value4,
                                                     u32 passed_value6, u32 passed_value7, u32 *strip_result) {
    S200A220 *work = eToolkit.Unk200a220_Ptr;
    u32 anim = object->unk_10;

    work->Unk_08 = anim;
    AdvanceAnimFrameResult frame_result =
        advance_anim_frame(anim_entry, (Rec_bg_copyTilesetStrip_impl_tileset *)object);
    *strip_result = frame_result.stripResult;
    return frame_result.status;
}

/* The same for callers that do not need strip_result. */
u32 record_anim_and_advance_sprite(u32 frame_arg, Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                                   Rec_publish_and_advance_anim_object *object, u32 passed_value4, u32 passed_value6,
                                   u32 passed_value7) {
    u32 strip_result = 0;
    return record_anim_and_advance_sprite_with_strip_result(frame_arg, anim_entry, object, passed_value4, passed_value6,
                                                            passed_value7, &strip_result);
}

/* sprite_copyHalfwordAndAdvanceAnim_8138560(r5 = object; r1, r3, r4, r6, r7 passed on to sprite_advanceAnimFrame) -> r0 */
Next sprite_copyHalfwordAndAdvanceAnim_8138560(void) {
    R0 = record_anim_and_advance_sprite_with_strip_result(R1, G(Rec_sprite_advance_anim_frame_animEntry, R3),
                                                          G(Rec_publish_and_advance_anim_object, R5), R4, R6, R7, &R2);
    RETURN_TO_CALLER();
}

/* ── sprite_copyHalfwordAndAdvanceAnim_8138570 ── */
AdvanceAnimFrameResult advance_anim_frame(Rec_sprite_advance_anim_frame_animEntry *animEntry,
                                          Rec_bg_copyTilesetStrip_impl_tileset *sprite);

/* Copy the object's halfword at +0x12 into word 8 of the toolkit's
 * Unk200a220 block, then advance the object's sprite animation by one frame.
 * The other arguments are only handed on to the frame advance, whose result is returned.
 * strip_result is set from the last sprite_advance_anim_frame call. */
u32 publish_and_advance_anim_with_strip_result(u32 anim_data, Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                                               Rec_publish_and_advance_anim_object *object, u32 carried_first,
                                               u32 carried_second, u32 carried_third, u32 *strip_result) {
    S200A220 *unk_block = eToolkit.Unk200a220_Ptr;
    u32 value = object->unk_12;

    unk_block->Unk_08 = value;
    AdvanceAnimFrameResult frame_result =
        advance_anim_frame(anim_entry, (Rec_bg_copyTilesetStrip_impl_tileset *)object);
    *strip_result = frame_result.stripResult;
    return frame_result.status;
}

/* The same for callers that do not need strip_result. */
u32 publish_and_advance_anim(u32 anim_data, Rec_sprite_advance_anim_frame_animEntry *anim_entry,
                             Rec_publish_and_advance_anim_object *object, u32 carried_first, u32 carried_second,
                             u32 carried_third) {
    u32 strip_result = 0;
    return publish_and_advance_anim_with_strip_result(anim_data, anim_entry, object, carried_first, carried_second,
                                                      carried_third, &strip_result);
}

/* sprite_copyHalfwordAndAdvanceAnim_8138570(r1, r3, r5 = object) -> r0 */
Next sprite_copyHalfwordAndAdvanceAnim_8138570(void) {
    R0 = publish_and_advance_anim_with_strip_result(R1, G(Rec_sprite_advance_anim_frame_animEntry, R3),
                                                    G(Rec_publish_and_advance_anim_object, R5), R4, R6, R7, &R2);
    RETURN_TO_CALLER();
}

/* ── game_sequenceOpNop_8138580 ── */
/* game_sequenceOpNop_8138580 (08138580): a bare return stub. The original pushes LR and pops it
 * straight back into PC, so the net effect is returning to the caller. The
 * push/pop of the saved LR is not reproduced, since it only round-trips LR
 * through the stack. */
void stub_return_to_caller_sub_8138580(void) {
    /* Nothing to do: the caller's return address is already in LR. */
}

/* game_sequenceOpNop_8138580(lr = return address) -> (no outputs) */
Next game_sequenceOpNop_8138580(void) {
    stub_return_to_caller_sub_8138580();
    RETURN_TO_CALLER();
}

/* ── scriptCmdFadeScreen ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    SCRIPT_FADE_TYPE_scriptCmdFadeScreen = 0xC, /* fade type every use of this script command starts */
    FADE_COMMAND_SIZE = 2                       /* bytes: opcode, fade speed */
};

/* Start the screen fade of a fade script command.
 * Format: [opcode][fade speed]. */
static ScreenFadeResult start_script_fade_scriptCmdFadeScreen(Rec_run_fade_screen_command_script_state *script_state,
                                                              Rec_run_fade_screen_command_cmd *cmd) {
    u32 fade_speed = cmd->unk_01;

    /* advance past this command before starting the fade */
    script_state->unk_18 = (uintptr_t)cmd + FADE_COMMAND_SIZE;
    return set_screen_fade(SCRIPT_FADE_TYPE_scriptCmdFadeScreen, fade_speed, 0);
}

/* Script command: start a screen fade. Returns 0. */
u32 run_fade_screen_command(Rec_run_fade_screen_command_script_state *script_state,
                            Rec_run_fade_screen_command_cmd *cmd) {
    start_script_fade_scriptCmdFadeScreen(script_state, cmd);
    return 0;
}

/* scriptCmdFadeScreen(r5 = script state, r3 = current command) -> r0 = 0, r2 = fade parameters */
Next scriptCmdFadeScreen(void) {
    ScreenFadeResult fade = start_script_fade_scriptCmdFadeScreen(G(Rec_run_fade_screen_command_script_state, R5),
                                                                  G(Rec_run_fade_screen_command_cmd, R3));
    R0 = 0;
    R2 = fade.fade_params;
    RETURN_TO_CALLER();
}

/* ── game_scriptOpStartScreenFade8_8138598 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    SCRIPT_FADE_TYPE = 8,  /* fade type this script command starts */
    SCRIPT_CMD_LENGTH = 2, /* bytes: opcode, fade speed */
    FIRST_FADE_SLOT_OFFSET = 0
};

/* Saves the script cursor past the command, then starts the screen fade with the command's speed. */
static ScreenFadeResult start_script_fade(Rec_script_cmd_start_fade_cursor *cursor,
                                          Rec_script_cmd_start_fade_script_state *script_state) {
    u8 fade_speed = cursor->unk_01;

    script_state->unk_18 = (uintptr_t)cursor + SCRIPT_CMD_LENGTH;
    return set_screen_fade(SCRIPT_FADE_TYPE, fade_speed, FIRST_FADE_SLOT_OFFSET);
}

/* Script command, 2 bytes: [opcode, fade speed].
 * Starts the screen fade and always returns 0. */
u32 script_cmd_start_fade(Rec_script_cmd_start_fade_cursor *cursor,
                          Rec_script_cmd_start_fade_script_state *script_state) {
    start_script_fade(cursor, script_state);
    return 0;
}

/* game_scriptOpStartScreenFade8_8138598(r3 = script cursor, r5 = script state) -> r0 = 0
 * r2 is left as SetScreenFade leaves it; r5 is unchanged. */
Next game_scriptOpStartScreenFade8_8138598(void) {
    ScreenFadeResult fade =
        start_script_fade(G(Rec_script_cmd_start_fade_cursor, R3), G(Rec_script_cmd_start_fade_script_state, R5));
    R0 = 0;
    R2 = fade.fade_params;
    RETURN_TO_CALLER();
}

/* ── battle_scriptCmdSetStateByteField_81385AC ── */

/* Length of this command in the script: the command byte plus its one-byte argument. */
enum {
    ONE_BYTE_ARG_COMMAND_LENGTH = 2,
};

/* Script command with one byte of argument (command byte at `script`, argument
 * after it): store the argument and move the cursor past the 2-byte command.
 * Always returns 0. */
u32 store_script_byte_arg(Rec_store_script_byte_arg_script *script, Rec_store_script_byte_arg_state *state) {
    u8 argument = script->unk_01;

    state->unk_09 = argument;
    state->unk_18 = (uintptr_t)script + ONE_BYTE_ARG_COMMAND_LENGTH;
    return 0;
}

/* battle_scriptCmdSetStateByteField_81385AC(r3 = script cursor, r5 = script state) -> r0 */
Next battle_scriptCmdSetStateByteField_81385AC(void) {
    R0 = store_script_byte_arg(G(Rec_store_script_byte_arg_script, R3), G(Rec_store_script_byte_arg_state, R5));
    RETURN_TO_CALLER();
}

/* ── game_stepBgScrollYWithTimer_81385BC ── */
u32 fill_strip_below_screen(const Rec_sub_81388EE_request_object *object);

enum {
    SCROLL_TICK_MASK = 3,        /* the background moves one pixel every 4 ticks */
    STRIP_FILL_TICK_MASK = 0x3F, /* a tile strip is redrawn every 64 ticks */
    FILLED_STRIP_TILE = 0xD300   /* tile value the strip fill leaves behind */
};

/* Count the scroll timer down by one. When it reaches zero, clear the
 * active flag. Shared by both entries. Returns the new timer value. */
u32 tick_scroll_timer(Rec_bg_scroll_y_with_timer_obj *obj) {
    u32 timer = obj->unk_04 - 1;
    obj->unk_04 = timer;
    if (timer == 0) {
        obj->unk_02 = 0;
    }
    return timer;
}

/* Tick the timer. Every 4 ticks, advance the BG1 Y scroll position and publish
 * it to the render info. Then, if unk_08 is 0 and the timer is on a 64-tick
 * boundary, fill the tile strip below the screen. */
BgScrollYStepResult step_bg_scroll_y(Rec_bg_scroll_y_with_timer_obj *obj, u32 strip_tile) {
    u32 timer = tick_scroll_timer(obj);

    if ((timer & SCROLL_TICK_MASK) == 0) {
        u32 scroll_y = obj->unk_0C + 1;
        obj->unk_0C = scroll_y;
        eToolkit.RenderInfoPtr->BG1ScrollY = scroll_y;
    }

    u32 pending = obj->unk_08;
    if (pending != 0 || (timer & STRIP_FILL_TICK_MASK) != 0) {
        return (BgScrollYStepResult){pending, strip_tile};
    }

    u32 fill_result = fill_strip_below_screen((const Rec_sub_81388EE_request_object *)obj);
    return (BgScrollYStepResult){fill_result, FILLED_STRIP_TILE};
}

/* The full scroll step, for callers that only need its result. */
u32 bg_scroll_y_with_timer(Rec_bg_scroll_y_with_timer_obj *obj) {
    return step_bg_scroll_y(obj, 0).step_result;
}

/* Entry game_stepBgScrollYWithTimer_81385BC: full step, then maybe the strip fill. */
Next game_stepBgScrollYWithTimer_81385BC(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    BgScrollYStepResult result = step_bg_scroll_y(G(Rec_bg_scroll_y_with_timer_obj, object), R3);
    R2 = result.step_result;
    R3 = result.strip_tile;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* Entry loc_81385F0 (jumped into): only the timer step, no frame update or call.
 * Its own push/pop of lr balance, so it returns to the caller normally. */
Next loc_81385F0(void) {
    tick_scroll_timer(G(Rec_bg_scroll_y_with_timer_obj, R5));
    RETURN_TO_CALLER();
}

/* ── ow_runScriptUntilNonzero_8138600 ── */
/* Overworld NPC script interpreter.
 * The script cursor is stored in the actor's work area. Each command starts with
 * an opcode byte, which is the byte offset of its handler in the table at
 * off_8138618: spawn NPC group, set state and wait frames, or stop.
 * A handler returns 0 to run the next command right away, or nonzero to stop
 * for this frame. */

u32 ow_spawn_npc_group(Rec_ow_spawn_npc_group_script *script, Rec_run_npc_script_actor *actor, u32 *fade_params);
u32 set_state_and_wait_frames(Rec_set_state_and_wait_frames_command *command,
                              Rec_set_state_and_wait_frames_object *object);
u32 always_true_sub_81386E4(void);

/* Opcodes: byte offsets into the handler table. */
enum { OPCODE_SPAWN_NPC_GROUP = 0, OPCODE_SET_STATE_AND_WAIT = 4, OPCODE_STOP = 8 };

void run_npc_script(Rec_run_npc_script_actor *actor, u32 *fade_params) {
    u32 yield = 0;

    do {
        u8 *cursor = actor->unk_1C;

        switch (*cursor) {
        case OPCODE_SPAWN_NPC_GROUP:
            yield = ow_spawn_npc_group((Rec_ow_spawn_npc_group_script *)cursor, actor, fade_params);
            break;
        case OPCODE_SET_STATE_AND_WAIT:
            yield = set_state_and_wait_frames((Rec_set_state_and_wait_frames_command *)cursor,
                                              (Rec_set_state_and_wait_frames_object *)actor);
            break;
        case OPCODE_STOP:
            yield = always_true_sub_81386E4();
            break;
        default: /* past the end of the handler table: not a valid script */
            break;
        }
    } while (yield == 0);
}

/* ow_runScriptUntilNonzero_8138600(r5 = actor running the script) */
Next ow_runScriptUntilNonzero_8138600(void) {
    u32 saved_r6 = R6;
    run_npc_script(G(Rec_run_npc_script_actor, R5), &R2);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ow_scriptOpSpawnNpcGroup ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
NpcListResult switch_npc_list(const u32 *list, u32 entry_script, u32 *bitfield_entry);

enum {
    NPC_GROUP_NONE = 0x80,      /* group id meaning "no group: just fade the screen" */
    FADE_TYPE_NO_GROUP = 0x80,  /* screen fade when the NPCs stay */
    FADE_TYPE_NEW_GROUP = 0x7C, /* screen fade after spawning a group */
    FADE_STEP = 8,
    SPAWN_OP_SIZE = 2 /* opcode byte and group id byte */
};

/* Load the sprites and NPC list for an overworld NPC group and fade the screen
 * in (or only fade, for NPC_GROUP_NONE), then advance the script pointer past
  * the 2-byte op. script points at the opcode; byte 1 is the group id.
 * Always returns 0 (script continues); *fade_params gets the parameters of the fade. */
u32 ow_spawn_npc_group(Rec_ow_spawn_npc_group_script *script, Rec_run_npc_script_actor *actor, u32 *fade_params) {
    u32 group = script->unk_01;

    if (group == NPC_GROUP_NONE) {
        *fade_params = set_screen_fade(FADE_TYPE_NO_GROUP, FADE_STEP, 0).fade_params;
    } else {
        u32 bitfield_entry = (uintptr_t)script;

        init_uncomp_sprite_state(A_unk_202A000);
        /* Decompress this group's sprite set */
        uncomp_sprite_list(off_8138694[group]);
        /* Free old objects and spawn the group's NPCs */
        switch_npc_list(npc_group_lists[group], 0, &bitfield_entry);
        *fade_params = set_screen_fade(FADE_TYPE_NEW_GROUP, FADE_STEP, 0).fade_params;
    }

    actor->unk_1C = (u8 *)script + SPAWN_OP_SIZE;
    return 0;
}

/* ow_scriptOpSpawnNpcGroup(r3 = script ptr, r5 = script state) -> r0 */
Next ow_scriptOpSpawnNpcGroup(void) {
    u32 incoming_r4 = R4, incoming_r5 = R5, incoming_r6 = R6;
    R0 = ow_spawn_npc_group(G(Rec_ow_spawn_npc_group_script, R3), G(Rec_run_npc_script_actor, R5), &R2);

    R4 = incoming_r4, R5 = incoming_r5, R6 = incoming_r6;
    RETURN_TO_CALLER();
}

/* ── object_setStateAndWaitFrames ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void tick_object_countdown(Rec_tick_object_countdown_object *object);
/* generated wrapper: object_countdownTimer calls its typed function tick_object_countdown directly (C values, no guest registers) */
static inline void call_object_countdownTimer(u32 object) {
    tick_object_countdown(G(Rec_tick_object_countdown_object, object));
}

enum {
    OBJECT_STATE_WAIT_FRAMES = 8,
    WAIT_COMMAND_SIZE = 2 /* opcode byte + frame count byte */
};

/* Command handler: start waiting for the number of frames given in the command's
 * second byte, tick the timer once right away, and move the object's command
 * pointer past this command. Always returns 1. */
u32 set_state_and_wait_frames(Rec_set_state_and_wait_frames_command *command,
                              Rec_set_state_and_wait_frames_object *object) {
    object->unk_06 = command->unk_01;
    object->unk_03 = OBJECT_STATE_WAIT_FRAMES;
    call_object_countdownTimer((uintptr_t)object);

    object->unk_1C = (uintptr_t)command + WAIT_COMMAND_SIZE;
    return 1;
}

/* object_setStateAndWaitFrames(r3 = command, r5 = object) -> r0 */
Next object_setStateAndWaitFrames(void) {
    R0 = set_state_and_wait_frames(G(Rec_set_state_and_wait_frames_command, R3),
                                   G(Rec_set_state_and_wait_frames_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_scriptOpStop_81386E4 ── */
/* Constant query that always answers 1. */
u32 always_true_sub_81386E4(void) {
    return 1;
}

/* ow_scriptOpStop_81386E4() -> r0 = 1 */
Next ow_scriptOpStop_81386E4(void) {
    R0 = always_true_sub_81386E4();
    RETURN_TO_CALLER();
}

/* ── game_emptyHandler_81386EC ── */
/* Nothing to compute: the original only saves LR and restores it into PC, so the
 * function simply returns to whoever called it. */
void return_to_caller_stub_game_emptyHandler_81386EC(void) {
}

/* game_emptyHandler_81386EC: returns straight to its caller. */
Next game_emptyHandler_81386EC(void) {
    return_to_caller_stub_game_emptyHandler_81386EC();
    RETURN_TO_CALLER();
}

/* ── object_countdownTimer ── */

/* Tick the object's countdown by one frame; on reaching zero, clear its byte at +3.
 * A timer that is already 0 wraps to 0xFFFF and does not count as expiring. */
void tick_object_countdown(Rec_tick_object_countdown_object *object) {
    u32 remaining = object->unk_06 - 1;

    object->unk_06 = remaining;
    if (remaining == 0) {
        object->unk_03 = 0;
    }
}

/* object_countdownTimer(r5 = object) */
Next object_countdownTimer(void) {
    tick_object_countdown(G(Rec_tick_object_countdown_object, R5));
    RETURN_TO_CALLER();
}

/* ── scene_waitPressThenStartFade_8138700 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_scene_waitPressThenStartFade_8138700(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_scene_waitPressThenStartFade_8138700(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

u32 dispatch_cue(u32 cueIndex, u32 cueArg, u32 callerContext);

enum {
    SCENE_FADE_TYPE_scene_waitPressThenStartFade_8138700 = 0xC, /* screen fade started on the button press */
    SCENE_FADE_STEP_scene_waitPressThenStartFade_8138700 = 8,   /* step value of that fade */
    SCENE_CUE_INDEX = 0x1F,                                     /* sound cue played with the fade */
    SCENE_CUE_ARG = 0xE,                                        /* argument of that cue */
    SCENE_NEXT_STATE = 8,                                       /* scene state that follows the press */
    SCENE_NEXT_TIMER = 0xE0                                     /* timer value the next state starts with */
};

/* Once no screen fade is running and a button is newly pressed, start the fade
 * and its sound cue, then move the scene record on to its next state.
 * Returns what the cue dispatch returned, or previousCueResult if nothing
 * was started. */
static u32 scene_startFadeOnPress(Rec_scene_startFadeOnPress_record *scene, u32 previousCueResult) {
    if (call_IsScreenFadeActive_scene_waitPressThenStartFade_8138700()) {
        return previousCueResult;
    }

    if (eToolkit.JoypadPtr->Pressed == 0) {
        return previousCueResult;
    }

    call_SetScreenFade_scene_waitPressThenStartFade_8138700(SCENE_FADE_TYPE_scene_waitPressThenStartFade_8138700,
                                                            SCENE_FADE_STEP_scene_waitPressThenStartFade_8138700);
    u32 cueResult = dispatch_cue(SCENE_CUE_INDEX, SCENE_CUE_ARG, A_eToolkit);

    scene->unk_04 = SCENE_NEXT_TIMER;
    scene->unk_00 = SCENE_NEXT_STATE;
    scene->unk_01 = 0;

    return cueResult;
}

/* scene_waitPressThenStartFade_8138700: thin adapter, the scene record in r5, the cue result in r2. */
Next scene_waitPressThenStartFade_8138700(void) {
    R2 = scene_startFadeOnPress(G(Rec_scene_startFadeOnPress_record, R5), R2);
    RETURN_TO_CALLER();
}

/* ── game_fadeDoneInitSaveAndJump_8138730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_fresh_save(u32 saveValue, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8138730(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

RenderInfo *reset_render_info_control(void);
/* generated wrapper: render_setLcdControlTo0x40_8138758 calls its typed function reset_render_info_control directly (C values, no guest registers) */
static inline void call_sub_8138758(void) {
    reset_render_info_control();
}

void jump_to_post_fade_scene(void);
/* generated wrapper: start_postFadeSceneJump calls its typed function jump_to_post_fade_scene directly (C values, no guest registers) */
static inline void call_start_postFadeSceneJump(void) {
    jump_to_post_fade_scene();
}

/* Count down the step timer. Once it expires and IsScreenFadeActive reports a nonzero
 * result (Z clear), set up a fresh save and start the post-fade scene jump.
 * The forwarded values are not used here; they are passed through to init_fresh_save. */
void finish_fade_into_fresh_save(Rec_finish_fade_into_fresh_save_state *state, u32 forwarded_a, u32 forwarded_b,
                                 u32 forwarded_c, u32 forwarded_d, u32 forwarded_e) {
    if (--state->unk_04 != 0) {
        return;
    }

    if (call_IsScreenFadeActive_sub_8138730()) {
        return;
    }

    init_fresh_save(state->unk_20, forwarded_a, forwarded_b, forwarded_c, forwarded_d, forwarded_e);
    call_sub_8138758();
    call_start_postFadeSceneJump();
}

/* game_fadeDoneInitSaveAndJump_8138730(r5 = step state; r7-r9, r11, r12 forwarded to init_saveFresh) */
Next game_fadeDoneInitSaveAndJump_8138730(void) {
    u32 savedR2 = R2, savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r11 = R11;
    finish_fade_into_fresh_save(G(Rec_finish_fade_into_fresh_save_state, R5), R7, R8, R9, R11, R12);
    R2 = savedR2, R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R8 = saved_r8, R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── scene_getStateBlockPtr_8138750 ── */
/* Return the guest address of the work-RAM block at unk_2011CE0. */
u32 get_unk_2011CE0(void) {
    return A_unk_2011CE0;
}

/* scene_getStateBlockPtr_8138750() -> r0 = address of unk_2011CE0 */
Next scene_getStateBlockPtr_8138750(void) {
    R0 = get_unk_2011CE0();
    RETURN_TO_CALLER();
}

/* ── render_setLcdControlTo0x40_8138758 ── */
/* Value stored in the first halfword of the render info (presumably the
 * display control shadow, where 0x40 selects 1D OBJ tile mapping). */
#define RENDER_INFO_INIT_VALUE 0x40

/* Reset the first halfword of the toolkit's render info to 0x40.
 * Returns the render info address. */
RenderInfo *reset_render_info_control(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    render_info->LCDControl = RENDER_INFO_INIT_VALUE;
    return render_info;
}

/* render_setLcdControlTo0x40_8138758(r10 = toolkit) -> r0 = render info address */
Next render_setLcdControlTo0x40_8138758(void) {
    R0 = (u32)(uintptr_t)reset_render_info_control();
    RETURN_TO_CALLER();
}

/* ── credits_loadBgAndTextData_8138768 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8138768(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_sub_8138768(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

enum {
    TEXT_VRAM_CLEAR_BYTES = 0x20,   /* one 4bpp tile */
    BG_TILE_ID_BLOCK_TILES = 0x400, /* halfword tile IDs in one block */
    BG_TILE_ID_BLANK = 0x300
};
#define BG_TEXT_VRAM_BASE 0x6006000

/* Fill the second BG tile-ID block with blank tile IDs. */
static void fill_bg_tile_id_block(void) {
    u16 *block = eToolkit.iBGTileIdBlocks_Ptr + BG_TILE_ID_BLOCK_TILES;
    /* Walk from the last tile ID down to the first, inclusive. */
    for (s32 tile = BG_TILE_ID_BLOCK_TILES - 1; tile >= 0; tile--) {
        block[tile] = BG_TILE_ID_BLANK;
    }
}

/* Clear the text VRAM, reset the tile-ID block, then decompress the text graphics. */
void init_text_graphics(void) {
    call_ZeroFillByEightWords_sub_8138768(BG_TEXT_VRAM_BASE, TEXT_VRAM_CLEAR_BYTES);
    fill_bg_tile_id_block();
    /* The init-refs table at A_off_8138790 holds the address A_off_8138794. */
    call_decompAndCopyData_sub_8138768(A_off_8138794);
}

/* credits_loadBgAndTextData_8138768: no arguments; the callees' results are already in the registers. */
Next credits_loadBgAndTextData_8138768(void) {
    init_text_graphics();
    RETURN_TO_CALLER();
}

/* ── ow_initCreditsOverworld ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_800260C_impl(void);
/* generated wrapper: resetOverworldScene_800260C calls its typed function copy_800260C_impl directly (C values, no guest registers) */
static inline void call_resetOverworldScene_800260C(void) {
    copy_800260C_impl();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_placement_settings(void);
/* generated wrapper: sprite_initPlacementSettings calls its typed function init_placement_settings directly (C values, no guest registers) */
static inline void call_sprite_initPlacementSettings(void) {
    init_placement_settings();
}

void set_map_tiles_size_64(void);
/* generated wrapper: t3_setMapTilesSize64 calls its typed function set_map_tiles_size_64 directly (C values, no guest registers) */
static inline void call_t3_setMapTilesSize64(void) {
    set_map_tiles_size_64();
}

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z);
/* generated wrapper: SetCameraXYZ calls its typed function set_camera_xyz directly (C values, no guest registers) */
static inline void call_SetCameraXYZ(u32 camera_x, u32 camera_y, u32 camera_z) {
    set_camera_xyz(camera_x, camera_y, camera_z);
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2(void) {
    init_struct_2001010();
}

void clear_two_halfwords_at_2de(void);
/* generated wrapper: eventflags_ClearTwoHalfwordsAt2DE_802F0D8 calls its typed function clear_two_halfwords_at_2de directly (C values, no guest registers) */
static inline void call_eventflags_ClearTwoHalfwordsAt2DE_802F0D8(void) {
    clear_two_halfwords_at_2de();
}

void clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4(void);
/* generated wrapper: eventFlags_ClearRangeAt2C8_802F0F4 calls its typed function clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4 directly (C values, no guest registers) */
static inline void call_eventFlags_ClearRangeAt2C8_802F0F4(void) {
    clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4();
}

CutsceneState *clear_cutscene_script_pos_if_magic(void);
/* generated wrapper: clearCutsceneScriptPosIfMagicValue0x1_8036F24 calls its typed function clear_cutscene_script_pos_if_magic directly (C values, no guest registers) */
static inline void call_clearCutsceneScriptPosIfMagicValue0x1_8036F24(void) {
    clear_cutscene_script_pos_if_magic();
}

void clear_battle_state_if_pending(void);
/* generated wrapper: clearBattleStateIfEvent1708Pending_809F90C calls its typed function clear_battle_state_if_pending directly (C values, no guest registers) */
static inline void call_clearBattleStateIfEvent1708Pending_809F90C(void) {
    clear_battle_state_if_pending();
}

void copy_chatbox_blocks(void);
EventFlagByte cutscene_force_end_current_cutscene_forceEndCurrent_8036EFE(void);
u32 free_object_types(u32 type_mask);

enum {
    CREDITS_EVENT_GROUP = 0, /* the map whose events are loaded */
    CREDITS_EVENT_MAP = 2,
    CREDITS_CAMERA_GROUP = 0xD0, /* gives the camera its plain mode */
    CREDITS_FREED_TYPES = 0x25   /* object types 0, 2 and 5 */
};

/* Reset the overworld for the credits: clear the game-state pointer slot, reset the
 * scene, graphics, camera and event/cutscene state, then free the object pools. */
void init_credits_overworld(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->Ptr_20 = 0;

    call_resetOverworldScene_800260C();
    call_resetAllGraphicsState_8005F40();
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sprite_initPlacementSettings();
    copy_chatbox_blocks();
    call_t3_setMapTilesSize64();

    decompress_coord_event(CREDITS_EVENT_GROUP, CREDITS_EVENT_MAP);

    /* Camera at the origin. As in camera_reset_to_origin(), the source pointer gets the Y scroll position. */
    u32 saved_y = camera_init(0, 0, 0, CREDITS_CAMERA_GROUP, 0);
    call_camera_writeUnk03_14_80301b2(0, saved_y);
    call_SetCameraXYZ(0, 0, 0);

    call_zeroFill_80024A2();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2();
    call_eventflags_ClearTwoHalfwordsAt2DE_802F0D8();
    call_eventFlags_ClearRangeAt2C8_802F0F4();

    cutscene_force_end_current_cutscene_forceEndCurrent_8036EFE();
    call_clearCutsceneScriptPosIfMagicValue0x1_8036F24();
    call_clearBattleStateIfEvent1708Pending_809F90C();

    free_object_types(CREDITS_FREED_TYPES);
}

Next ow_initCreditsOverworld(void) {
    init_credits_overworld();
    RETURN_TO_CALLER();
}

/* ── ow_perFrameUpdateAndRender ── */
void zero_fill_object_interaction_areas(void);
void try_update_ow_players(void);
void update_overworld_npcs(u32 entry_r2);
void update_overworld_map_objects(u32 entry_r2);
OWPairResult scan_ow_pairs(u32 last_other_in, u32 passes_in, u32 other_index_in);
void camera_update(void);
void sprite_set_render_flush_state(void);
void sprite_resetPaletteCount(void);
void update_overworld_player_sprites(void);
void init_frame_palette_group_record(void);
void draw_npc_sprites(void);
void finalize_battle_sprite_group_queue(void);
void finish_sprite_group(void);
void queue_overworld_map_object_sprites(void);

/* Per-frame overworld update: clear interaction areas, update every object,
 * check interactions, set up the camera and palettes, draw, then queue sprites.
 * object_update_arg goes to the NPC and map-object updates. The interaction scan takes its starting
 * values from the last three parameters and its result is returned. */
static OWPairResult overworld_frame_update_and_render(u32 object_update_arg, u32 last_other, u32 passes,
                                                      u32 other_index) {
    /* Reset the per-frame object interaction areas. */
    zero_fill_object_interaction_areas();

    /* Update the player objects, then the NPCs and map objects. */
    try_update_ow_players();
    update_overworld_npcs(object_update_arg);
    update_overworld_map_objects(object_update_arg);

    /* Resolve object interactions and move the camera. */
    OWPairResult pairs = scan_ow_pairs(last_other, passes, other_index);
    camera_update();

    /* Reset the sprite flush state and palette counter for this frame. */
    sprite_set_render_flush_state();
    sprite_resetPaletteCount();

    /* Render the player object, then set up palette groups and draw NPC sprites. */
    update_overworld_player_sprites();
    init_frame_palette_group_record();
    draw_npc_sprites();

    /* Finish the battle sprite group and queue the map object sprites. */
    finalize_battle_sprite_group_queue();
    finish_sprite_group();
    queue_overworld_map_object_sprites();

    return pairs;
}

/* ow_perFrameUpdateAndRender: hands on what the interaction scan leaves behind and
 * keeps the values the original preserves across the callees. */
Next ow_perFrameUpdateAndRender(void) {
    u32 kept_r5 = R5, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    OWPairResult pairs = overworld_frame_update_and_render(R2, R4, R6, R7);
    R4 = pairs.r4, R6 = pairs.r6;
    R5 = kept_r5, R8 = kept_r8, R9 = kept_r9, R12 = kept_r12;
    RETURN_TO_CALLER();
}

/* ── object_freeAllOfType25 ── */
u32 free_object_types(u32 type_mask);

/* Object type mask handed to free_object_types by this routine. */
#define TYPE_25_OBJECT_MASK 0x25

/* Free every active object selected by the type mask 0x25.
 * Returns the object table position that the freeing walk leaves behind. */
u32 free_all_objects_of_type_25(void) {
    return free_object_types(TYPE_25_OBJECT_MASK);
}

/* object_freeAllOfType25: the two table pointers that the freeing walk ends on
 * are part of the result */
Next object_freeAllOfType25(void) {
    u32 caller_lr = LR;
    u32 slot = free_all_objects_of_type_25();
    R2 = A_ObjectMemoryPointers + slot;
    R3 = A_ActiveObjectBitfieldPointers + slot;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── bg_copyTilesetStrip ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    TILESET_STRIP_TILES = 0x30, /* tiles that one strip takes up */
    TILESET_STRIP_MAX_WIDTH = 24,
    TILESET_STRIP_HEIGHT = 2,
    TILESET_BLOCK_WIDTH = 2,
    TILESET_ROW_OFFSET = 0xA0, /* added to the sprite's Y before it becomes a tile row */
    TILESET_ROW_PIXELS = 8,
    TILESET_MAP_BLOCK = 1,
    TILESET_MAP_WIDTH = 32,
    TILESET_FIRST_TILE = 0xD000,
    TILESET_BLANK_TILE = 0xD300
};

/* Clear a two-row strip of the background, then draw the strip's 2x2 tile blocks in it.
 * Returns the offset that the tile copy leaves. */
u32 bg_copyTilesetStrip_impl(Rec_bg_copyTilesetStrip_impl_strip *strip, Rec_bg_copyTilesetStrip_impl_tileset *tileset) {
    u16 tiles[TILESET_STRIP_HEIGHT * TILESET_STRIP_MAX_WIDTH];
    u32 tile = TILESET_FIRST_TILE + tileset->unk_0D * TILESET_STRIP_TILES;
    u32 width = strip->unk_03;
    u32 row = (u8)(tileset->unk_0C + TILESET_ROW_OFFSET) / TILESET_ROW_PIXELS;

    for (u32 x = 0; x < width; x += TILESET_BLOCK_WIDTH) {
        u16 *top = &tiles[x];
        u16 *bottom = &tiles[width + x];
        top[0] = tile++;
        top[1] = tile++;
        bottom[0] = tile++;
        bottom[1] = tile++;
    }

    fill_background_rect(0, row, TILESET_MAP_BLOCK, TILESET_BLANK_TILE, TILESET_MAP_WIDTH, TILESET_STRIP_HEIGHT);
    return copy_background_tile_block(strip->unk_02, row, TILESET_MAP_BLOCK, tiles, width, TILESET_STRIP_HEIGHT).offset;
}

/* bg_copyTilesetStrip(r3 = strip descriptor, r5 = tileset info) -> r2 */
Next bg_copyTilesetStrip(void) {
    R2 = bg_copyTilesetStrip_impl(G(Rec_bg_copyTilesetStrip_impl_strip, R3),
                                  G(Rec_bg_copyTilesetStrip_impl_tileset, R5));
    RETURN_TO_CALLER();
}

/* ── bg_call3005ebaWithByteCIndex_81388EE ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    SCREEN_HEIGHT_PIXELS = 0xA0,
    TILE_PIXEL_SHIFT = 3,
    STRIP_TILE = 0xD300,
    STRIP_WIDTH_TILES = 0x20,
    STRIP_HEIGHT_TILES = 2
};

/* Fill a two-row, 32-tile-wide background strip. Its tile row comes from the
 * object's byte at +0xC, moved down by one screen height (wrapping at 8 bits). */
u32 fill_strip_below_screen(const Rec_sub_81388EE_request_object *object) {
    u8 pixel_y = object->unk_0C + SCREEN_HEIGHT_PIXELS;
    u32 tile_row = pixel_y >> TILE_PIXEL_SHIFT;

    return fill_background_rect(0, tile_row, 1, STRIP_TILE, STRIP_WIDTH_TILES, STRIP_HEIGHT_TILES);
}

/* bg_call3005ebaWithByteCIndex_81388EE(r5 = object) -> r2 = fill result, r3 = fill tile; r4 and r5 are handed back unchanged */
Next bg_call3005ebaWithByteCIndex_81388EE(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    R2 = fill_strip_below_screen(G(Rec_sub_81388EE_request_object, object));
    R3 = STRIP_TILE;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── copyBgTileBand ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* copyBgTileBand: 08138908-0813B768 THUMB, bn6f asm36.s:19009 */

enum {
    BAND_POSITION_BIAS = 0xA0, /* added to the position counter, wrapping at a byte */
    BAND_PIXELS_TO_ROW_SHIFT = 3,
    BAND_BG_BLOCK = 1,
    BAND_FILL_TILE = 0xD300,
    BAND_WIDTH = 32,
    BAND_HEIGHT = 8,
    PATCH_COLUMN = 9,
    PATCH_ROW_IN_BAND = 1,
    PATCH_WIDTH = 14,
    PATCH_HEIGHT = 6
};

/* Picks the background band's top row from the position counter in the record, fills the
 * 32x8 band, then copies the 14x6 tile patch from byte_2016A00 into it. */
CopyTilesResult draw_bg_tile_band(Rec_copy_bg_tile_band_record *record) {
    u32 band_row = (u8)(record->unk_0C + BAND_POSITION_BIAS) >> BAND_PIXELS_TO_ROW_SHIFT;

    fill_background_rect(0, band_row, BAND_BG_BLOCK, BAND_FILL_TILE, BAND_WIDTH, BAND_HEIGHT);
    /* the headers give the patch's tile ids no typed global, only the label's address */
    return copy_background_tile_block(PATCH_COLUMN, band_row + PATCH_ROW_IN_BAND, BAND_BG_BLOCK, bg_band_tiles,
                                      PATCH_WIDTH, PATCH_HEIGHT);
}

/* Draws the band and hands back the script position, the sequence value and the record unchanged. */
BgBandSavedRegs copy_bg_tile_band(u32 script_pos, u32 sequence_value, Rec_copy_bg_tile_band_record *record) {
    draw_bg_tile_band(record);

    return (BgBandSavedRegs){script_pos, sequence_value, (uintptr_t)record};
}

/* Thin adapter. The original's push/pop restores r3, r4 and r5 to their entry values;
 * r2 is left as the tile copy leaves it. */
Next copyBgTileBand(void) {
    u32 saved_r3 = R3, saved_r4 = R4, record_address = R5;
    CopyTilesResult patch = draw_bg_tile_band(G(Rec_copy_bg_tile_band_record, record_address));
    R2 = patch.offset;
    R3 = saved_r3;
    R4 = saved_r4;
    R5 = record_address;
    RETURN_TO_CALLER();
}
