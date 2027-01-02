/*
 * net/beast_link_gate.c
 * The Beast Link Gate session, its counters, and the packets that copy data between two players.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── e_beastLinkGateFrameHandler ── */
/* e_beastLinkGateFrameHandler: 0812B5C8-0812B5EC THUMB, bn6f asm33.s:17832
 *
 * Runs the link dispatcher, stores its result byte in the gate state, then
 * runs the handler for the current gate step (picked by a byte of the
 * submenu). When the menu reports the gate complete, it runs the entity and
 * sprite updates. */

LinkFrameResult link_dispatch_mode_handler(void);
u32 dispatch_menu_state(SubMenu *menu);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);
void pet_default_navi_scene_step(SubMenu *submenu, u32 *lookup_address);
void post_battle_reset_state(SubMenu *overworld);
u32 end_beast_link_gate_sequence(u32 in_r2, u32 in_r4, SubMenu *battle_obj, u32 in_r6, u32 in_r7, u32 in_r8, u32 in_r9,
                                 u32 in_r11, u32 in_r12);
SubMenu *reset_battle_link_and_load_scene(SubMenu *entity, u32 stop_mode_arg_a, u32 stop_mode_arg_b);
PackedValueParts unpack_object_field(Rec_unpack_object_field_object *object);

/* Byte offsets into the gate step jump table. */
enum {
    STEP_DEFAULT_NAVI_SCENE = 0x0,
    STEP_POST_BATTLE_RESET = 0x4,
    STEP_END_SEQUENCE = 0x8,
    STEP_REINIT_SCENE = 0xC,
    STEP_SPLIT_PACKED_WORD = 0x10
};

enum {
    MENU_STATE_GATE_COMPLETE = 0x1C /* menu state that means the gate sequence is done */
};

/* The values passed by address are changed by the link dispatcher, so they are
 * read only after it has run. */
static void beast_link_gate_frame(SubMenu **submenu, u32 *queue_word, u32 battle_loop_arg_a, u32 battle_loop_arg_b,
                                  const u32 *battle_loop_arg_c, const u32 *stop_mode_arg_a, const u32 *stop_mode_arg_b,
                                  const u32 *battle_loop_arg_d) {
    /* Run the link dispatcher and record its result byte in the gate state. */
    LinkFrameResult link = link_dispatch_mode_handler();
    eStruct203F7D8.Unk_01 = link.status;

    /* Run the handler for the current gate step. */
    switch ((*submenu)->JumpOffset02) {
    case STEP_DEFAULT_NAVI_SCENE:
        pet_default_navi_scene_step(*submenu, queue_word);
        break;
    case STEP_POST_BATTLE_RESET:
        post_battle_reset_state(*submenu);
        break;
    case STEP_END_SEQUENCE:
        end_beast_link_gate_sequence(link.sound_param, A_eStruct203F7D8, *submenu, battle_loop_arg_a, battle_loop_arg_b,
                                     *battle_loop_arg_c, *stop_mode_arg_a, *stop_mode_arg_b, *battle_loop_arg_d);
        break;
    case STEP_REINIT_SCENE:
        *submenu = reset_battle_link_and_load_scene(*submenu, *stop_mode_arg_a, *stop_mode_arg_b);
        break;
    case STEP_SPLIT_PACKED_WORD:
        unpack_object_field((Rec_unpack_object_field_object *)*submenu);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    /* Run the menu state machine. When it reports the gate complete, run the
     * entity and sprite updates. */
    if (dispatch_menu_state(*submenu) == MENU_STATE_GATE_COMPLETE) {
        run_all_update_handlers();
        update_estruct_sprites_with_queue_word(queue_word);
    }
}

/* Thin adapter. The original's pop {r4,pc} restores r4 to its entry value. */
Next e_beastLinkGateFrameHandler(void) {
    u32 saved_r4 = R4;
    SubMenu *submenu = G(SubMenu, R5);
    beast_link_gate_frame(&submenu, &R3, R6, R7, &R8, &R9, &R11, &R12);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)submenu;
    RETURN_TO_CALLER();
}

/* ── pet_updateDefaultNaviSceneStep ── */
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);
void start_battle_battle_startBattle(u32 battle_settings_idx, u32 background, SubMenu *settings);

/* pet_updateDefaultNaviSceneStep: 0812B608-0812B640 THUMB, bn6f asm33.s:17870.
 *
 * Stores the current PET navi into the submenu, resets it to 0 when EVENT_163
 * is not set, then starts a battle when the two bytes of the submenu's 16-bit
 * field are in range. */

enum {
    EVENT_163_HIGH = 0x01, /* story flag 0x163, as its two bytes */
    EVENT_163_LOW = 0x63,
    DEFAULT_NAVI = 0,
    BATTLE_SETTINGS_LIMIT = 0xC0,   /* first battle settings index out of range */
    BATTLE_BACKGROUND_LIMIT = 0x16, /* first background out of range */
    SCENE_STEP_BATTLE_STARTED = 4
};

/* `lookup_address` receives the address each lookup leaves behind for the caller.
 * It is written before the battle starts, which may replace it. */
void pet_default_navi_scene_step(SubMenu *submenu, u32 *lookup_address) {
    CurPETNaviInfo current;
    EventFlagByte flag;
    u32 battle_word;
    u32 settings_idx;
    u32 background;

    /* Store the current PET navi in the submenu. */
    current = read_cur_pet_navi();
    *lookup_address = current.game_state;
    submenu->Unk_1a = current.navi;

    /* Reset the navi when the story flag is clear. */
    flag = story_flag_test_from_immediate(EVENT_163_HIGH, EVENT_163_LOW);
    *lookup_address = flag.address;
    if ((flag.value & flag.mask) == 0) {
        *lookup_address = set_cur_pet_navi_SetCurPETNavi(DEFAULT_NAVI);
    }

    /* Keep the 16-bit field: low byte is the battle settings, high byte the background. */
    battle_word = submenu->ListRow;
    submenu->PieceShapePtr = battle_word;
    settings_idx = battle_word & 0xFF;
    background = battle_word >> 8;

    if (settings_idx < BATTLE_SETTINGS_LIMIT && background < BATTLE_BACKGROUND_LIMIT) {
        /* In range: start the battle, then advance the scene step. */
        start_battle_battle_startBattle(settings_idx, background, submenu);
        ((Rec_battle_startBattle_result_r5 *)submenu)->unk_02 = SCENE_STEP_BATTLE_STARTED;
    }
}

Next pet_updateDefaultNaviSceneStep(void) {
    pet_default_navi_scene_step(G(SubMenu, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── ow_postBattleResetState ── */
u32 screen_fade_active_flag(void);
void reset_records(u32 *flag_word);
u32 hide_chatbox_visible(void);
u32 free_object_types(u32 type_mask);
NpcResetResult clear_overworld_npc_active_words(void);
void zero_fill_struct200a6a0(void);
void init_effect_state(void);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
EventFlagByte story_flag_clear(u32 flag);
void init_battle_structs_and_vram(BattleSettingsRecord *settings);
u32 get_battle_settings_address(void);

enum {
    SCREEN_FADE_ACTIVE = 1,
    BATTLE_STATE_SETS_MENU_FLAG = 4,
    MENU_FLAG_AFTER_BATTLE = 0x02,
    MENU_STEP_AFTER_RESET = 8,
    POST_BATTLE_FREED_OBJECT_TYPES = 0x21
};

/* Reset the overworld after a battle and set up the next one, once no screen fade is running. */
void post_battle_reset_state(SubMenu *overworld) {
    u32 flag_word;
    if (eStruct203F7D8.Unk_01 == BATTLE_STATE_SETS_MENU_FLAG) {
        overworld->MenuFlags |= MENU_FLAG_AFTER_BATTLE;
    }
    if (screen_fade_active_flag() == SCREEN_FADE_ACTIVE) {
        return;
    }
    overworld->JumpOffset02 = MENU_STEP_AFTER_RESET;
    reset_records(&flag_word);
    hide_chatbox_visible();
    free_object_types(POST_BATTLE_FREED_OBJECT_TYPES);
    clear_overworld_npc_active_words();
    zero_fill_struct200a6a0();
    init_effect_state();
    init_work_area(false, false);
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
    story_flag_clear(EVENT_172D);
    story_flag_clear(EVENT_172F);
    init_battle_structs_and_vram((BattleSettingsRecord *)(uintptr_t)get_battle_settings_address());
}

/* ow_postBattleResetState(r5 = the overworld menu) */
Next ow_postBattleResetState(void) {
    u32 saved_r5 = R5;
    post_battle_reset_state(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── e_endBeastLinkGateSequence ── */
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);
/* generated wrapper: SetCurPETNavi calls its typed function set_cur_pet_navi_SetCurPETNavi directly (C values, no guest registers) */
static inline void call_SetCurPETNavi(u32 navi) {
    set_cur_pet_navi_SetCurPETNavi((u8)navi);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    u32 address;
} call_ClearEventFlagFromImmediate_result;
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_clear_from_immediate(high, low);
    return (call_ClearEventFlagFromImmediate_result){result.mask, result.address};
}

BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7);
void bump_counter_if_active(SubMenu *obj);
void bump_counter_if_active_sub_812B7E0(SubMenu *submenu);
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void zero_fill_struct200a6a0(void);
EffectInitFlags init_effect_state_with_flags(bool carry, bool overflow);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
void play_map_music(u32 pass_through_r2);
void start_at_first_index(void);

enum {
    MENU_FLAG_GATE_STAGE = 2,     /* bit of SubMenu.MenuFlags */
    LINK_GATE_TEARDOWN_STAGE = 4, /* value for eStruct203F7D8.Unk_01 */
    BATTLE_END_COUNT_BOTH = 1,    /* battle states that bump the S2001c04 counters */
    BATTLE_END_COUNT_FIRST_A = 2,
    BATTLE_END_COUNT_FIRST_B = 3,
    SEQUENCE_STEP_AFTER_TEARDOWN = 0x0C,
    BEAST_LINK_GATE_EVENT_INDEX = 0x22 /* low byte of event flag 0x1722 */
};

/* e_endBeastLinkGateSequence: 0812B698-0812B708 (THUMB, bn6f asm33.s:17942). Runs one battle tick
 * and, once the battle no longer reports busy, resets graphics and effects, restores the Navi,
 * plays the map music and clears the beast-link gate event flag. Returns the battle's busy value. */
u32 end_beast_link_gate_sequence(u32 sound_param, u32 link_state_addr, SubMenu *battle_obj, u32 tick_mask,
                                 u32 tick_phase, u32 tick_extra, u32 tick_context, u32 tick_mode, u32 tick_tail) {
    if (battle_obj->MenuFlags & MENU_FLAG_GATE_STAGE) {
        eStruct203F7D8.Unk_01 = LINK_GATE_TEARDOWN_STAGE;
    }

    BattleMainResult battle = battle_main((uintptr_t)battle_obj, tick_extra, tick_context, tick_mode, tick_tail,
                                          sound_param, link_state_addr, tick_mask, tick_phase);

    /* The battle is still running: stay in this state. */
    if (battle.pauseFlag != 0) {
        return battle.pauseFlag;
    }

    u32 end_state = battle.nibbleLo;
    battle_obj->CursorAPrev = end_state;

    if (end_state == BATTLE_END_COUNT_BOTH) {
        bump_counter_if_active(battle_obj);
        bump_counter_if_active_sub_812B7E0(battle_obj);
    } else if (end_state == BATTLE_END_COUNT_FIRST_A || end_state == BATTLE_END_COUNT_FIRST_B) {
        bump_counter_if_active(battle_obj);
    }

    /* Reset graphics and effect state. */
    u32 graphics_reset_value = reset_all_graphics_state_resetAllGraphicsState_8005F40();
    zero_fill_struct200a6a0();
    init_effect_state_with_flags(false, false);
    init_work_area(false, false);

    battle_obj->JumpOffset02 = SEQUENCE_STEP_AFTER_TEARDOWN;
    call_SetCurPETNavi(battle_obj->Unk_1a);
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();
    play_map_music(graphics_reset_value);

    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, BEAST_LINK_GATE_EVENT_INDEX);

    start_at_first_index();

    return battle.pauseFlag;
}

/* Thin adapter. */
Next e_endBeastLinkGateSequence(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    end_beast_link_gate_sequence(R2, R4, G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── beastLinkGate_reinitScene_812B708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_812B708(void) {
    return read_jump_offset00().offset_byte;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_812B708(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);

void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
void link_init_and_reset(void);
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state, u32 *out_zero,
                                   u32 *out_variant_byte);
u32 load_entity_jump_offset00_gfx(SubMenu *entity);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
u32 screens3_load_background_tiles(void);

/* Reset the battle link and rebuild the battle scene.
 * If the jump-offset check is nonzero, stop RFU link mode and wait for it to finish.
 * Then reset the link and scene, load the entity graphics, toggle bit 0 of the
 * entity's flags byte (the byte is overwritten with 0 or 1), advance the menu
 * sub-state, set the entity's two state bytes, zero a work buffer, load background
 * tiles, and spawn the entity records from the table.
 * Returns the entity as the menu sub-state step leaves it. */

enum {
    RFU_WAIT_RETURN_ADDR = 0x0812B71B, /* code address following the RFU wait call */
    REINIT_NEXT_STEP = 0x10,           /* menu step set after the reset */
    SCENE_BUFFER_BYTES = 0x10          /* bytes zeroed in the scene work buffer */
};

SubMenu *reset_battle_link_and_load_scene(SubMenu *entity, u32 stop_mode_arg_a, u32 stop_mode_arg_b) {
    /* Stop RFU link mode if the jump-offset check reports it is active. */
    if (call_eStruct200BC30_getJumpOffset00_sub_812B708() != 0) {
        request_stop_mode(stop_mode_arg_a, stop_mode_arg_b);
        rfu_wait_req_complete(RFU_WAIT_RETURN_ADDR);
    }

    /* Keep the flags byte as it was loaded; the calls below are then made in order. */
    u32 flags = entity->MenuFlags;

    link_init_and_reset();

    u32 scene_zero;
    u32 scene_variant_byte;
    init_battle_scene_sub_8129248((Rec_init_battle_scene_sub_8129248_state_r5 *)entity, &scene_zero,
                                  &scene_variant_byte);
    load_entity_jump_offset00_gfx(entity);

    /* Flags byte becomes 1 if the old bit 0 was clear, else 0. */
    entity->MenuFlags = 1u & ~flags;

    entity = update_menu_sub_state((uintptr_t)entity, (BattleObject *)entity).objectAddr;

    entity->JumpOffset03 = REINIT_NEXT_STEP;
    entity->NextIndex = 0;

    /* Clear the scene work buffer. */
    call_ZeroFillByWord_sub_812B708(A_unk_20251A0, SCENE_BUFFER_BYTES);

    screens3_load_background_tiles();

    /* Spawn the entity records from the table. */
    walk_emotion_records(scene_emotion_records, 0, 0);

    return entity;
}

/* beastLinkGate_reinitScene_812B708(r5 = entity, r9, r11 = link-mode arguments) -> r5 = entity */
Next beastLinkGate_reinitScene_812B708(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_r11 = R11;
    SubMenu *entity = reset_battle_link_and_load_scene(G(SubMenu, R5), R9, R11);
    R5 = (u32)(uintptr_t)entity;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── beastLinkGate_splitWord44_812B758 ── */

/* Split the packed field into its low byte and upper 24 bits. */
PackedValueParts unpack_object_field(Rec_unpack_object_field_object *object) {
    u32 packed = object->unk_44;
    return (PackedValueParts){packed, packed >> 8};
}

Next beastLinkGate_splitWord44_812B758(void) {
    PackedValueParts parts = unpack_object_field(G(Rec_unpack_object_field_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_settings_from_list1(u32 battleSettingsIdx);
/* generated wrapper: getBattleSettingsFromList1 calls its typed function get_battle_settings_from_list1 directly (C values, no guest registers) */
static inline u32 call_getBattleSettingsFromList1(u32 battleSettingsIdx) {
    return get_battle_settings_from_list1(battleSettingsIdx);
}

u32 copy_battle_settings(u32 src);
/* generated wrapper: copyBattleSettingsTo_200AF60 calls its typed function copy_battle_settings directly (C values, no guest registers) */
static inline void call_copyBattleSettingsTo_200AF60(u32 src) {
    copy_battle_settings(src);
}

u32 battle_settings_set_optional_flags(u32 flags);
/* generated wrapper: battleSettings_setFlags_unkSettings calls its typed function battle_settings_set_optional_flags directly (C values, no guest registers) */
static inline void call_battleSettings_setFlags_unkSettings(u32 flags) {
    battle_settings_set_optional_flags(flags);
}

void set_battle_background(u8 background);
/* generated wrapper: battleSettings_setBackground calls its typed function set_battle_background directly (C values, no guest registers) */
static inline void call_battleSettings_setBackground(u32 background) {
    set_battle_background((u8)background);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_startBattle(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    FLAG_TABLE_COLUMNS = 2,        /* entries per row of the battle flag table */
    BATTLE_START_FADE_TYPE = 0x2C, /* screen fade used to enter a battle */
    BATTLE_START_FADE_STEP = 0x10
};

/* battle_startBattle: 0812B768-0812B7C4 THUMB, bn6f asm33.s:18050.
 * Loads battle settings `battle_settings_idx`, copies them into the global
 * battle settings block, applies the flag mask from the table entry selected by
 * the submenu's row indices (if non-zero) together with the background, then
 * fades out and starts the battle music and sound effect. */
void start_battle_battle_startBattle(u32 battle_settings_idx, u32 background, SubMenu *settings) {
    u32 loaded = call_getBattleSettingsFromList1(battle_settings_idx);
    call_copyBattleSettingsTo_200AF60(loaded);

    u32 flag_index = settings->RowIndex * FLAG_TABLE_COLUMNS + settings->RowIndexPrev;
    u32 flag_mask = off_812B7AC[flag_index];
    if (flag_mask != 0) {
        call_battleSettings_setFlags_unkSettings(flag_mask);
        call_battleSettings_setBackground(background);
    }

    /* Fade out, then start the battle music and the battle-start sound.
     * The address of the fade parameters is handed on to both sound calls.
     * The last three fade arguments are caller leftovers, not needed here. */
    ScreenFadeResult fade = set_screen_fade(BATTLE_START_FADE_TYPE, BATTLE_START_FADE_STEP, 0);
    call_musicGameState_8000784(fade.fade_index, fade.fade_params);
    call_PlaySoundEffect_battle_startBattle(SOUND_BATTLE_START, fade.fade_params);
}

Next battle_startBattle(void) {
    start_battle_battle_startBattle(R0, R1, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── s2001c04_incCounter8Max999IfByte13Is1_812B7C4 ── */
/* s2001c04_incCounter8Max999IfByte13Is1_812B7C4: if the submenu's byte at RowIndexPrev is 1, add 1 to the
 * 16-bit counter in the toolkit's S2001c04 block, but only while the result
 * stays at or below 999. Otherwise the counter is left unchanged. */
enum { ROW_INDEX_PREV_COUNTED = 1, COUNTER_CAP = 999 };

/* S2001c04 block, layout as this function uses it: only the counter is known. */
typedef struct {
    u8 pad_00[8];
    u16 Counter;
} S2001c04CounterRecord;

void bump_counter_if_active(SubMenu *obj) {
    if (obj->RowIndexPrev != ROW_INDEX_PREV_COUNTED) {
        return;
    }
    S2001c04CounterRecord *counter_block = (S2001c04CounterRecord *)eToolkit.S2001c04_Ptr;
    u32 next = counter_block->Counter + 1;
    if (next > COUNTER_CAP) {
        return;
    }
    counter_block->Counter = next;
}

/* s2001c04_incCounter8Max999IfByte13Is1_812B7C4(r5 = object) */
Next s2001c04_incCounter8Max999IfByte13Is1_812B7C4(void) {
    bump_counter_if_active(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_incS2001c04CounterAIfState1_812B7E0 ── */
/* Add 1 to the first counter of the toolkit's S2001c04 block when the submenu's
 * byte RowIndexPrev is 1. The counter saturates at 999: if the new value would
 * exceed that, nothing is stored. */
enum { COUNTER_A_CAP = 999 };

/* layout as this function uses it */
typedef struct {
    u8 pad_00[0xA];
    u16 CounterA;
} S2001c04Counters;

void bump_counter_if_active_sub_812B7E0(SubMenu *submenu) {
    if (submenu->RowIndexPrev != 1) {
        return;
    }

    S2001c04Counters *counters = (S2001c04Counters *)eToolkit.S2001c04_Ptr;
    u32 count = counters->CounterA + 1;
    if (count > COUNTER_A_CAP) {
        return;
    }

    counters->CounterA = count;
}

/* e_incS2001c04CounterAIfState1_812B7E0(r5 = submenu) */
Next e_incS2001c04CounterAIfState1_812B7E0(void) {
    bump_counter_if_active_sub_812B7E0(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── link_runCommMenuFrame_812B80C ── */
void update_link_end_step(SubMenu *state);
void recv_queue_entries(SubMenu *menu);
LinkMatchResult link_matchPartner(SubMenu *state, bool checkMarker, u32 link_address);
LinkCheckResult check_link_connection_type(SubMenu *menu, LinkCheckResult out);
void dispatch_substate_handler(SubMenu *link_state, u32 sound_param, u32 stop_arg_a, u32 stop_arg_b, u32 held_r3);
void run_event_handler(SubMenu *state);
void dispatch_scene_init_state(SubMenu *scene);
JumpOffsetResult read_jump_offset00(void);
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);
CustomCursorDraw draw_custom_chip_cursor(u32 x, u32 y, u32 transfer_size, u32 queue_word);
void draw_battle_bottom_bar(void);

/* The step that compares the two players' records draws its own screen at its last substep. */
static bool is_partner_check_screen_link_runCommMenuFrame_812B80C(const SubMenu *menu) {
    return menu->JumpOffset02 == PARTNER_CHECK_STEP && menu->JumpOffset03 == PARTNER_CHECK_LAST_SUBSTEP;
}

/* Selectors of off_812B858 (a byte offset; the ROM words, in order: 0x0812b8dd, 0x0812b97d, 0x0812b9f9, 0x0812bb09, 0x0812bc15, 0x0812bf6d, 0x0812c07d). */
enum {
    RUN_LINK_CHECK_BOTH_RECORDS_AND_RUN_SCRIPT_812B80C = 0,
    RUN_E_RECV_QUEUE_ENTRIES_812B80C = 4,
    RUN_LINK_VERIFY_CHECKSUM_AND_MATCH_PARTNER = 8,
    RUN_CAMERA_CHECK_LINK_CONNECTION_TYPE_812B80C = 12,
    RUN_LINK_DISPATCH_SUB_STATE_HANDLER = 16,
    RUN_LINK_DISPATCH_SUB_STEP = 20,
    RUN_SCREENS3_DISPATCH_INIT_SCENE_STATE_812B80C = 24,
};

/* Run one frame of the link battle menu: the bottom bar while the link state is 8, the handler of the current step (a byte offset into
 * the handler table), the frame update, and the cursor while the link state is not 0. */
static void battle_object_frame(SubMenu *menu, u32 sound_param, u32 arg3, u32 arg4, u32 arg6, u32 arg7, u32 arg8,
                                u32 arg9, u32 arg11, u32 arg12) {
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    if (read_jump_offset00().offset_byte == LINK_STATE_MENU &&
        !is_partner_check_screen_link_runCommMenuFrame_812B80C(menu)) {
        draw_battle_bottom_bar();
    }
    switch (menu->JumpOffset02) {
    case RUN_LINK_CHECK_BOTH_RECORDS_AND_RUN_SCRIPT_812B80C:
        update_link_end_step(menu);
        break;
    case RUN_E_RECV_QUEUE_ENTRIES_812B80C:
        recv_queue_entries(menu);
        break;
    case RUN_LINK_VERIFY_CHECKSUM_AND_MATCH_PARTNER:
        link_matchPartner(menu, false, arg6);
        break;
    case RUN_CAMERA_CHECK_LINK_CONNECTION_TYPE_812B80C:
        check_link_connection_type(menu, (LinkCheckResult){arg4, arg6, arg7});
        break;
    case RUN_LINK_DISPATCH_SUB_STATE_HANDLER:
        dispatch_substate_handler(menu, sound_param, arg9, arg11, arg3);
        break;
    case RUN_LINK_DISPATCH_SUB_STEP:
        run_event_handler(menu);
        break;
    case RUN_SCREENS3_DISPATCH_INIT_SCENE_STATE_812B80C:
        dispatch_scene_init_state(menu);
        break;
    default: /* past the handler table */
        break;
    }
    if (!is_partner_check_screen_link_runCommMenuFrame_812B80C(menu)) {
        run_battle_frame_battle_runFrameUpdate((u8 *)menu, FRAME_ANIM_TABLE, &queueWord);
    }
    if (read_jump_offset00().offset_byte != 0) {
        draw_custom_chip_cursor(CURSOR_CHIP, CURSOR_MODE, 0, 0);
    }
}

/* link_runCommMenuFrame_812B80C(r5 = menu) */
Next link_runCommMenuFrame_812B80C(void) {
    u32 saved_r5 = R5;
    battle_object_frame(G(SubMenu, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_runCustomScreenFrame ── */
LinkMatchResult link_matchPartner(SubMenu *state, bool checkMarker, u32 link_address);
void update_link_end_step(SubMenu *state);
void recv_queue_entries(SubMenu *menu);
LinkCheckResult check_link_connection_type(SubMenu *menu, LinkCheckResult out);
void dispatch_sub_state(SubMenu *menu, u32 *menuAddr, u32 *frameWordA, u32 *frameWordB, u32 *frameWordC,
                        u32 *chatboxContext, u32 *requestContext, u32 fadeParams, u32 fadeSlot, bool carry,
                        bool overflow);
void run_selected_chat_handler(SubMenu *submenu, u32 sound_param);
void dispatch_scene_init_state(SubMenu *scene);
JumpOffsetResult read_jump_offset00(void);
void run_battle_frame_battle_runFrameUpdate(u8 *obj, u32 anim_table_index, u32 *queue_word);
CustomCursorDraw draw_custom_chip_cursor(u32 x, u32 y, u32 transfer_size, u32 queue_word);
void draw_battle_bottom_bar(void);

/* The step that compares the two players' records draws its own screen at its last substep. */
static bool is_partner_check_screen_battle_runCustomScreenFrame(const SubMenu *menu) {
    return menu->JumpOffset02 == PARTNER_CHECK_STEP && menu->JumpOffset03 == PARTNER_CHECK_LAST_SUBSTEP;
}

/* Selectors of off_812B8C0 (a byte offset; the ROM words, in order: 0x0812b8dd, 0x0812b97d, 0x0812ba1d, 0x0812bb09, 0x0812bdc1, 0x0812bff5, 0x0812c07d). */
enum {
    RUN_LINK_CHECK_BOTH_RECORDS_AND_RUN_SCRIPT = 0,
    RUN_E_RECV_QUEUE_ENTRIES = 4,
    RUN_MATCH_PARTNER_AND_CHECK_MARKER = 8,
    RUN_CAMERA_CHECK_LINK_CONNECTION_TYPE = 12,
    RUN_BATTLE_DISPATCH_SUB_STATE_HANDLER = 16,
    RUN_BATTLE_CUSTOM_SCREEN_DISPATCH_SUB_STEP = 20,
    RUN_SCREENS3_DISPATCH_INIT_SCENE_STATE = 24,
};

/* Run one frame of the record check before a linked battle: the bottom bar while the link state is 8, the handler of the current step (a byte offset into
 * the handler table), the frame update, and the cursor while the link state is not 0. */
static void run_custom_screen_frame(SubMenu *menu, u32 fadeParams, u32 arg3, u32 arg4, u32 arg6, u32 arg7, u32 arg8,
                                    u32 arg9, u32 arg11, u32 arg12) {
    /* what the handlers leave in these is not read after the call */
    u32 menuAddr = 0;
    u32 frameWordA = arg4;
    u32 frameWordB = arg6;
    u32 frameWordC = arg7;
    u32 chatboxContext = arg9;
    u32 requestContext = arg11;
    u32 queueWord = 0; /* what the frame update leaves here is not read after the call */
    if (read_jump_offset00().offset_byte == LINK_STATE_MENU &&
        !is_partner_check_screen_battle_runCustomScreenFrame(menu)) {
        draw_battle_bottom_bar();
    }
    switch (menu->JumpOffset02) {
    case RUN_LINK_CHECK_BOTH_RECORDS_AND_RUN_SCRIPT:
        update_link_end_step(menu);
        break;
    case RUN_E_RECV_QUEUE_ENTRIES:
        recv_queue_entries(menu);
        break;
    case RUN_MATCH_PARTNER_AND_CHECK_MARKER:
        link_matchPartner(menu, true, arg6);
        break;
    case RUN_CAMERA_CHECK_LINK_CONNECTION_TYPE:
        check_link_connection_type(menu, (LinkCheckResult){arg4, arg6, arg7});
        break;
    case RUN_BATTLE_DISPATCH_SUB_STATE_HANDLER:
        dispatch_sub_state(menu, &menuAddr, &frameWordA, &frameWordB, &frameWordC, &chatboxContext, &requestContext,
                           fadeParams, arg3, false, false);
        break;
    case RUN_BATTLE_CUSTOM_SCREEN_DISPATCH_SUB_STEP:
        run_selected_chat_handler(menu, fadeParams);
        break;
    case RUN_SCREENS3_DISPATCH_INIT_SCENE_STATE:
        dispatch_scene_init_state(menu);
        break;
    default: /* past the handler table */
        break;
    }
    if (!is_partner_check_screen_battle_runCustomScreenFrame(menu)) {
        run_battle_frame_battle_runFrameUpdate((u8 *)menu, FRAME_ANIM_TABLE, &queueWord);
    }
    if (read_jump_offset00().offset_byte != 0) {
        draw_custom_chip_cursor(CURSOR_CHIP, CURSOR_MODE, 0, 0);
    }
}

/* battle_runCustomScreenFrame(r5 = menu) */
Next battle_runCustomScreenFrame(void) {
    u32 saved_r5 = R5;
    run_custom_screen_frame(G(SubMenu, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── link_checkBothRecordsAndRunScript_812B8DC ── */
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_and_advance(LinkSyncRecord *records, SubMenu *menu);
u32 run_chatbox_text_script(u32 script_idx);
void zero_fill_by_eight_words(u32 dest, u32 size);
u32 set_link_state_fields(SubMenu *linkState);
LinkFrameResult link_dispatch_mode_handler(void);
void camera_dispatchEndStateStep(SubMenu *camera_state);

/* One of the two collected link records, layout as this function uses it. */
typedef struct {
    u8 unk_00[2];
    u16 LinkModeId;
    u32 SessionId;
    u16 CodeLimit;
    u16 ReadyMarker;
    u8 pad_0C[4];
} LinkEndRecord;

enum {
    LINK_WAIT_TEXT_PARAM = 6,

    /* link frame status */
    LINK_STATUS_BUSY = 1,
    LINK_STATUS_RESTART_STATE = 4,
    LINK_STATUS_HOLD_BIT = 0x8,
    LINK_STATUS_SKIP_CAMERA_STEP_BIT = 0x10,

    /* one bit is shifted out per matching record and one more per ready record */
    PENDING_RECORD_CHECKS = 8,
    LINK_READY_MARKER = 0x4321,

    READY_JUMP_OFFSET_02 = 4,
    READY_JUMP_OFFSET_03 = 8,
    JUMP_OFFSET_01_WITH_OWN_SCRIPT = 0x20,
    BOTH_READY_OWN_SCRIPT = 0x32,
    BOTH_READY_DEFAULT_SCRIPT = 0x35,

    LINK_END_BUFFER_SIZE = 0x800
};

/* Wait for both link records to match before advancing the dialogue. */
void update_link_end_step(SubMenu *state) {
    state->TextParam = LINK_WAIT_TEXT_PARAM;
    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_STATUS_RESTART_STATE) {
        set_link_state_fields(state);
        return;
    }

    if (status == LINK_STATUS_BUSY) {
        return;
    }

    if (!(status & LINK_STATUS_SKIP_CAMERA_STEP_BIT)) {
        camera_dispatchEndStateStep(state);
    }

    if (status & LINK_STATUS_HOLD_BIT) {
        return;
    }

    LinkState *linkState = eLinkState_address();
    LinkSyncRecord *found = scan_and_advance(get_link_state_unk38(), state);
    if (found == NULL) {
        return;
    }

    const LinkEndRecord *record = (const LinkEndRecord *)found;
    const LinkEndRecord *lastRecord = record + 1;
    u32 pending = PENDING_RECORD_CHECKS;

    do {
        /* Check the two identifiers against the current link session. */
        if (record->SessionId != linkState->Unk_1c) {
            return;
        }

        pending >>= 1;
        if (record->LinkModeId != linkState->LinkModeId) {
            return;
        }

        /* Save each ready record's value as soon as it arrives. */
        if (record->ReadyMarker == LINK_READY_MARKER) {
            state->CodeLimit = record->CodeLimit;
            pending >>= 1;
        }

        record++;
    } while (record <= lastRecord);

    if (pending != 0) {
        return;
    }

    /* Both records are ready. Reset the counters and start the dialogue. */
    state->JumpOffset03 = READY_JUMP_OFFSET_03;
    state->JumpOffset02 = READY_JUMP_OFFSET_02;
    state->Unk_38_3b = 0;
    state->CodeIndex = 0;
    state->CursorBPrev = 0;

    run_chatbox_text_script(state->JumpOffset01 == JUMP_OFFSET_01_WITH_OWN_SCRIPT ? BOTH_READY_OWN_SCRIPT
                                                                                  : BOTH_READY_DEFAULT_SCRIPT);

    zero_fill_by_eight_words(A_unk_2033C00, LINK_END_BUFFER_SIZE);
}

Next link_checkBothRecordsAndRunScript_812B8DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_link_end_step(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_recvQueueEntries ── */
void camera_dispatchEndStateStep(SubMenu *camera_state);
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
ModeCheckResult check_mode_or_link_state(void);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
u32 advance_timer_and_position(SubMenu *obj);
u32 set_link_state_fields(SubMenu *linkState);

enum {
    RECEIVING_TEXT_PARAM = 6,
    FIRST_CHUNK_MODE_ID = 0x8888, /* a chunk carries this plus its number where other records have their mode */
    CHUNK_BYTES = 8,
    STEP_ALL_RECEIVED = 8
};

/* One frame of receiving a larger piece of data from the other player: the next chunk goes to the end of the buffer at
 * 0x2033C00, and the last one ends the step. */
void recv_queue_entries(SubMenu *menu) {
    u32 status = link_dispatch_mode_handler().status;
    u32 last_counter = 0; /* nobody needs it here */

    if (status == LINK_FRAME_FAILED) {
        set_link_state_fields(menu);
        return;
    }
    if (status == LINK_FRAME_WAITING) {
        return;
    }

    menu->TextParam = RECEIVING_TEXT_PARAM;
    camera_dispatchEndStateStep(menu);

    const LinkSyncRecord *record = scan_with_counter(get_link_state_unk38(), menu, &last_counter);
    if (record == NULL) {
        return;
    }
    if (!check_mode_or_link_state().is_set) {
        record++; /* the other player's record is the second one here */
    }
    if (record->LinkModeId != FIRST_CHUNK_MODE_ID + menu->ListTop) {
        return;
    }

    copy_words_CopyWords((uintptr_t)&record->unk_04, A_unk_2033C00 + menu->CodeIndex, CHUNK_BYTES);
    menu->CodeIndex += CHUNK_BYTES;
    advance_timer_and_position(menu);
    if (menu->CodeIndex == menu->CodeLimit) {
        menu->JumpOffset02 = STEP_ALL_RECEIVED;
    }
}

/* e_recvQueueEntries(r5 = menu) */
Next e_recvQueueEntries(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    recv_queue_entries(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_verifyChecksumAndMatchPartner ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
u32 compare_link_states(const LinkSyncRecord *records);
u32 set_link_state_fields(SubMenu *linkState);

enum {
    TRAILER_BYTES = 8,         /* bytes of the packet limit not covered by the checksum */
    MARKED_TRAILER_BYTES = 12, /* the same for the format with a marker */
    PACKET_MARKER = 1,
    CHECKSUM_GOOD = 4,
    CHECKSUM_BAD = 8,
    MATCHING_TEXT_PARAM = 6,
    PARTIAL_MATCH_TEXT_PARAM = 2,
    LOW_RANK_TEXT_PARAM = 0x0F,
    TOP_RANK_TEXT_PARAM = 0x10,
    RECORD_COUNT = 2,
    INITIAL_SCORE = 8, /* halved for every field that matches */
    HIGHEST_LOW_RANK = 2,
    TOP_RANK = 4,
    RANK_NONE = 0xFF,
    STEP_AFTER_MATCH = 0x0C,
    LOW_RANK_CHOICE = 0x10,
    TOP_RANK_CHOICE = 0x20
};

#define NO_RECORD_PAIR 0xFFFFFFFFu

static LinkMatchResult link_matchResult(LinkMatchResult match, u32 status, u32 compared, u32 limit, u32 flag_value) {
    match.status = status;
    match.compared = compared;
    match.limit = limit;
    match.flag_value = flag_value;
    return match;
}

/* Checksum the received packet, then match the partner's records against our link state to pick the next state. */
LinkMatchResult link_matchPartner(SubMenu *state, bool checkMarker, u32 link_address) {
    LinkMatchResult match = {A_unk_2033C00, link_address, 0, 0, 0, 0};
    const u8 *packet = (const u8 *)unk_2033C00;
    s32 length = state->CodeLimit - (checkMarker ? MARKED_TRAILER_BYTES : TRAILER_BYTES);
    u32 checksum = 0;
    s32 offset = 0;

    do {
        checksum += packet[offset];
        offset++;
    } while (offset < length);

    /* The alternate packet format also requires a marker after the checksum. */
    u32 storedChecksum = checkMarker ? dword_2033C2C : *(const u32 *)&packet[offset];
    bool valid = storedChecksum == checksum;
    if (checkMarker && valid) {
        valid = dword_2033C30 == PACKET_MARKER;
    }
    state->CursorBPrev = valid ? CHECKSUM_GOOD : CHECKSUM_BAD;

    u32 status = link_dispatch_mode_handler().status;
    if (status == LINK_FRAME_FAILED) {
        u32 reset = set_link_state_fields(state);
        return link_matchResult(match, reset, status, LINK_FRAME_FAILED, reset);
    }
    if (status == LINK_FRAME_WAITING) {
        return link_matchResult(match, status, status, LINK_FRAME_WAITING, 0);
    }

    /* Publish the checksum status in the saved link state. */
    u32 frame_flags = MATCHING_TEXT_PARAM;
    state->TextParam = frame_flags;
    match.records = frame_flags;
    if (!(frame_flags & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = state->CursorBPrev;
    }
    if (frame_flags & LINK_FRAME_SKIP_CHECK) {
        return link_matchResult(match, frame_flags, frame_flags, 0, 0);
    }

    const LinkState *link = eLinkState_address();
    match.link_address = (uintptr_t)link;
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), state, &counter);
    if (records == NULL) {
        match.records = NO_RECORD_PAIR;
        return link_matchResult(match, NO_RECORD_PAIR, NO_RECORD_PAIR, NO_RECORD_PAIR, 0);
    }
    match.records = (uintptr_t)records;

    /* Each matching field halves the score. Both records must match
     * the primary field before the secondary matches can be used. */
    u32 score = INITIAL_SCORE;
    for (u32 i = 0; i < RECORD_COUNT; i++) {
        u32 partnerId = records[i].unk_04;
        u32 localId = link->Unk_1c;

        if (partnerId != localId) {
            return link_matchResult(match, (uintptr_t)&records[i], partnerId, localId, partnerId - localId);
        }

        score >>= 1;
        if (records[i].LinkModeId == link->LinkModeId) {
            score >>= 1;
        }
    }

    if (score > 1) {
        return link_matchResult(match, (uintptr_t)&records[RECORD_COUNT], score, 1, score - 1);
    }

    if (score == 1) {
        state->TextParam = PARTIAL_MATCH_TEXT_PARAM;
        u32 reset = set_link_state_fields(state);
        return link_matchResult(match, reset, score, 1, reset);
    }

    /* All four fields matched. Resolve the next link state. */
    s32 rank = compare_link_states(records);
    if (rank <= HIGHEST_LOW_RANK) {
        state->JumpOffset02 = STEP_AFTER_MATCH;
        state->TextParam = LOW_RANK_TEXT_PARAM;
        state->CursorBPrev = LOW_RANK_CHOICE;
        return link_matchResult(match, rank, rank, HIGHEST_LOW_RANK, LOW_RANK_CHOICE);
    }

    if (rank == RANK_NONE) {
        return link_matchResult(match, rank, rank, RANK_NONE, 0);
    }

    if (rank == TOP_RANK) {
        state->JumpOffset02 = STEP_AFTER_MATCH;
        state->TextParam = TOP_RANK_TEXT_PARAM;
        state->CursorBPrev = TOP_RANK_CHOICE;
        return link_matchResult(match, STEP_AFTER_MATCH, rank, TOP_RANK, TOP_RANK_CHOICE);
    }

    return link_matchResult(match, rank, rank, TOP_RANK, rank - TOP_RANK);
}

Next link_verifyChecksumAndMatchPartner(void) {
    u32 menu = R5, saved_r7 = R7;
    R4 = A_unk_2033C00; /* the link mode handler is entered with the packet address */
    LinkMatchResult match = link_matchPartner(G(SubMenu, R5), false, R6);
    R4 = match.records;
    R6 = match.link_address;
    R5 = menu, R7 = saved_r7;
    RETURN_TO_CALLER();
}

Next loc_812BA1C(void) {
    u32 menu = R5, saved_r7 = R7;
    R4 = A_unk_2033C00; /* the link mode handler is entered with the packet address */
    LinkMatchResult match = link_matchPartner(G(SubMenu, R5), true, R6);
    R4 = match.records, R6 = match.link_address, R5 = menu, R7 = saved_r7;
    R0 = match.status;
    SET_FLAGS_CMP(match.compared, match.limit);
    SET_FLAGS_NZ(match.flag_value);
    RETURN_TO_CALLER();
}

/* ── camera_checkLinkConnectionType ── */
LinkFrameResult link_dispatch_mode_handler(void);
LinkSyncRecord *copy_link_state_to_end(void);
LinkState *eLinkState_address(void);
LinkSyncRecord *get_link_state_unk38(void);
LinkSyncRecord *scan_with_counter(LinkSyncRecord *records, SubMenu *menu, u32 *counter_looked_up);
ModeCheckResult check_mode_or_link_state(void);
LinkConnectionTypes read_link_connection_type(const LinkSyncRecord *base);
u32 set_link_state_fields(SubMenu *linkState);

enum {
    PLAYER_COUNT_camera_checkLinkConnectionType = 2,
    MATCH_COUNTDOWN_START = 8, /* halved once per record, and once more per matching mode id */
    ONE_MODE_ID_MATCHED = 1,   /* countdown left when only one record has our mode id */
    SINGLE_MISMATCH_PARAM = 2,
    STEP_CONNECTED = 0x10
};

#define CONNECTION_TYPE_A 0x10
#define CONNECTION_TYPE_B 8
#define CONNECTION_TYPE_C 0x20
#define NO_LINK_RECORDS   0xFFFFFFFF

/* Do both sides report a pair of connection types that fits our own type? */
static bool connection_types_match(const LinkSyncRecord *records, u32 own_type) {
    bool is_first_side = check_mode_or_link_state().is_set;
    LinkConnectionTypes types = read_link_connection_type(records);

    if (own_type == CONNECTION_TYPE_A) {
        if (is_first_side) {
            return types.second == CONNECTION_TYPE_A &&
                   (types.first == CONNECTION_TYPE_A || types.first == CONNECTION_TYPE_B);
        }
        return types.first == CONNECTION_TYPE_A &&
               (types.second == CONNECTION_TYPE_A || types.second == CONNECTION_TYPE_B);
    }
    if (own_type == CONNECTION_TYPE_B) {
        if (is_first_side) {
            return types.first == CONNECTION_TYPE_A && types.second == CONNECTION_TYPE_B;
        }
        return types.second == CONNECTION_TYPE_A && types.first == CONNECTION_TYPE_B;
    }
    return types.second == CONNECTION_TYPE_C && types.first == CONNECTION_TYPE_C;
}

/* Run the link mode handler, then verify the two link records against our link state
 * and the connection types they report. */
LinkCheckResult check_link_connection_type(SubMenu *menu, LinkCheckResult out) {
    u32 status = link_dispatch_mode_handler().status;

    if (status == LINK_FRAME_FAILED) {
        set_link_state_fields(menu);
        return out;
    }
    if (status == LINK_FRAME_WAITING) {
        return out;
    }

    out.status_or_records = status;
    if (!(status & LINK_FRAME_SKIP_SEND)) {
        LinkSyncRecord *outgoing = copy_link_state_to_end();
        outgoing->State = menu->CursorBPrev;
    }
    if (status & LINK_FRAME_SKIP_CHECK) {
        return out;
    }

    const LinkState *link = eLinkState_address();
    u32 counter = 0;
    const LinkSyncRecord *records = scan_with_counter(get_link_state_unk38(), menu, &counter);
    out.link_address = (uintptr_t)link;
    if (records == NULL) {
        out.status_or_records = NO_LINK_RECORDS;
        return out;
    }
    out.status_or_records = (uintptr_t)records;
    out.last_record_address = (uintptr_t)&records[PLAYER_COUNT_camera_checkLinkConnectionType - 1];

    /* The countdown reaches 0 only if both records also carry our mode id. */
    u32 countdown = MATCH_COUNTDOWN_START;
    for (u32 i = 0; i < PLAYER_COUNT_camera_checkLinkConnectionType; i++) {
        if (records[i].unk_04 != link->Unk_1c) {
            return out;
        }
        countdown >>= 1;
        if (records[i].LinkModeId == link->LinkModeId) {
            countdown >>= 1;
        }
    }

    if (countdown != 0) {
        if (countdown > ONE_MODE_ID_MATCHED) {
            return out;
        }
        menu->TextParam = SINGLE_MISMATCH_PARAM;
        set_link_state_fields(menu);
        return out;
    }

    if (connection_types_match(records, menu->CursorBPrev)) {
        menu->JumpOffset02 = STEP_CONNECTED;
        menu->SubStateOffset = 0;
        menu->JumpOffset03 = 0;
    }
    return out;
}

Next camera_checkLinkConnectionType(void) {
    u32 saved_r5 = R5;
    LinkCheckResult out = check_link_connection_type(G(SubMenu, R5), (LinkCheckResult){R4, R6, R7});
    R4 = out.status_or_records;
    R5 = saved_r5;
    R6 = out.link_address;
    R7 = out.last_record_address;
    RETURN_TO_CALLER();
}

/* ── link_dispatchSubStateHandler_812BC14 ── */
/* the handlers of off_812BC28 (typed functions, called directly) */
void run_comm_step_sub_state(u8 *comm);
void merge_new_flags(SubMenu *menu);
void run_script_on_timer(SubMenu *obj, u32 sound_param);
LinkAbPressResult handle_link_ab_press(SubMenu *menu, u32 menu_addr, BattleObject *object, u32 stop_arg_a,
                                       u32 stop_arg_b);

/* Selectors of off_812BC28 (a byte offset; the ROM words, in order: 0x0812ac15, 0x0812bc39, 0x0812bd35, 0x0812bd61). */
enum {
    RUN_SUB_812AC14 = 0,
    RUN_SUBMENU_CHIP_LIBRARY_MERGE_NEW_FLAGS = 4,
    RUN_OBJECT_RUN_STATE_SCRIPT_ON_TIMER = 8,
    RUN_LINK_HANDLE_AB_PRESS_812BD60 = 12,
};

/* Run the sub-state handler selected by the byte at +0xC of the link state object.
 * The byte is a raw byte offset into the table at A_off_812BC28 (entries are 4 bytes apart,
 * so the byte value itself is the offset). */
void dispatch_substate_handler(SubMenu *link_state, u32 sound_param, u32 stop_arg_a, u32 stop_arg_b, u32 held_r3) {
    u32 sub_state = link_state->SubStateOffset;
    switch (sub_state) {
    case RUN_SUB_812AC14:
        run_comm_step_sub_state((u8 *)link_state);
        break;
    case RUN_SUBMENU_CHIP_LIBRARY_MERGE_NEW_FLAGS:
        merge_new_flags(link_state);
        break;
    case RUN_OBJECT_RUN_STATE_SCRIPT_ON_TIMER:
        run_script_on_timer(link_state, sound_param);
        break;
    case RUN_LINK_HANDLE_AB_PRESS_812BD60:
        handle_link_ab_press(link_state, (uintptr_t)link_state, (BattleObject *)link_state, stop_arg_a, stop_arg_b);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7c28b5f0) */
        break;
    }
}

/* link_dispatchSubStateHandler_812BC14: 0812BC14-0812BC38 THUMB, bn6f asm33.s:18696
 *   inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: - */
Next link_dispatchSubStateHandler_812BC14(void) {
    dispatch_substate_handler(G(SubMenu, R5), R2, R9, R11, R3);
    RETURN_TO_CALLER();
}

/* ── submenu_chipLibraryMergeNewFlags ── */
/* submenu_chipLibraryMergeNewFlags: 0812BC38-0812BD34 THUMB, bn6f asm33.s:18719. Merges the "newly
 * seen" chip flags into the library's flag block, then marks the menu state. Ends by calling
 * start_at_first_index when a chip was found. */

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_clear(u32 flag);
void encrypt_flagged_bytes(void);
void start_at_first_index(void);

enum {
    MENU_PARAM_SKIP_MERGE = 0xF,
    MENU_PARAM_NO_NEW_CHIP = 0x11,
    MENU_PARAM_NEW_CHIP = 0x12,
    SUBSTATE_AFTER_MERGE = 8,
    AFTER_MERGE_FRAMES = 0x96,
    REGISTERED_CHIP_FLAGS = 0x2220, /* first event flag of the library's "registered" block */
    CHIP_FLAG_COUNT = 0x200,
    CHIP_FLAG_BLOCK_BYTES = 0x40, /* one bit per chip */
    CHIP_IN_LIBRARY = 0x40        /* bit of the chip record's flags: the chip has a library entry */
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 Flags;
} ChipLibraryView;

/* The byte of the event flag array that holds a flag's bit. */
static u8 *event_flag_bits(u32 flag) {
    return eToolkit.EventFlagsPtr + (flag >> 3);
}

static bool event_flag_is_set(u32 flag) {
    EventFlagByte tested = story_flag_test(flag);
    return (tested.value & tested.mask) != 0;
}

static bool chip_has_library_entry(u32 chip_id) {
    const ChipLibraryView *chip = (const ChipLibraryView *)chip_data_ptr_getChip8021DA8(chip_id).addr;
    return (chip->Flags & CHIP_IN_LIBRARY) != 0;
}

/* True if some library chip has its EVENT_2020 flag set and both its EVENT_1E20 and
 * registered flags clear. */
static bool find_new_chip(void) {
    for (u32 chip_id = 0; chip_id < CHIP_FLAG_COUNT; chip_id++) {
        if (!chip_has_library_entry(chip_id)) {
            continue;
        }
        if (!event_flag_is_set(EVENT_2020 + chip_id)) {
            continue;
        }
        if (event_flag_is_set(EVENT_1E20 + chip_id)) {
            continue;
        }
        if (event_flag_is_set(REGISTERED_CHIP_FLAGS + chip_id)) {
            continue;
        }
        return true;
    }
    return false;
}

/* Clears EVENT_2020 for every chip without a library entry. */
static void clear_unlisted_chip_flags(void) {
    for (u32 chip_id = 0; chip_id < CHIP_FLAG_COUNT; chip_id++) {
        if (!chip_has_library_entry(chip_id)) {
            story_flag_clear(EVENT_2020 + chip_id);
        }
    }
}

void merge_new_flags(SubMenu *menu) {
    /* Nothing to merge: go straight to the next step. */
    if (menu->TextParam == MENU_PARAM_SKIP_MERGE) {
        menu->SubStateOffset = SUBSTATE_AFTER_MERGE;
        menu->PieceXOrCount = AFTER_MERGE_FRAMES;
        return;
    }

    /* OR the EVENT_2020 block into the registered block. */
    const u32 *new_words = (const u32 *)event_flag_bits(EVENT_2020);
    u32 *registered_words = (u32 *)event_flag_bits(REGISTERED_CHIP_FLAGS);
    for (u32 word = 0; word < CHIP_FLAG_BLOCK_BYTES / sizeof(u32); word++) {
        registered_words[word] |= new_words[word];
    }

    /* Set EVENT_2020, then copy the saved block at unk_2033C00 over the EVENT_2020 block. */
    EventFlagByte set_flag = story_flag_set_from_immediate(EVENT_2020 >> 8, EVENT_2020 & 0xFF);
    copy_by_eight_words_CopyByEightWords(A_unk_2033C00, (uintptr_t)event_flag_bits(EVENT_2020), CHIP_FLAG_BLOCK_BYTES,
                                         set_flag.address);

    u8 result = find_new_chip() ? MENU_PARAM_NEW_CHIP : MENU_PARAM_NO_NEW_CHIP;

    menu->SubStateOffset = SUBSTATE_AFTER_MERGE;
    menu->TextParam = result;
    menu->PieceXOrCount = AFTER_MERGE_FRAMES;

    clear_unlisted_chip_flags();

    encrypt_flagged_bytes();

    if (menu->TextParam != MENU_PARAM_NO_NEW_CHIP) {
        start_at_first_index();
    }
}

/* submenu_chipLibraryMergeNewFlags: inputs r5 r8 r9 r10 r11 r12 lr; r10 is always A_eToolkit. */
Next submenu_chipLibraryMergeNewFlags(void) {
    u32 saved_r4 = R4, saved_menu = R5, saved_r6 = R6, saved_r7 = R7;
    merge_new_flags(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_menu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_runStateScriptOnTimer ── */
/* Script-timer object tick: counts down the object's timer. When it runs out,
 * starts a chatbox script chosen by the object's kind (with a sound effect for
 * the default script), then moves the object to its next sub-state. */

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    /* object kinds that have their own script and play no sound */
    KIND_FIXED_SCRIPT_A = 0x11,
    KIND_FIXED_SCRIPT_B = 0x0F,

    /* script indices in eTextScript201BA20 */
    SCRIPT_FOR_KIND_A = 0x34,
    SCRIPT_FOR_KIND_B = 0x2C,
    SCRIPT_FOR_OTHER_KINDS = 0x33,

    SUB_STATE_AFTER_SCRIPT_object_runStateScriptOnTimer = 0x0C
};

void run_script_on_timer(SubMenu *obj, u32 sound_param) {
    if (--obj->PieceXOrCount != 0) {
        return;
    }

    u32 kind = obj->TextParam;
    u32 script_idx;
    if (kind == KIND_FIXED_SCRIPT_A) {
        script_idx = SCRIPT_FOR_KIND_A;
    } else if (kind == KIND_FIXED_SCRIPT_B) {
        script_idx = SCRIPT_FOR_KIND_B;
    } else {
        play_sound_effect(SOUND_UNK_73, sound_param);
        script_idx = SCRIPT_FOR_OTHER_KINDS;
    }

    run_chatbox_text_script(script_idx);
    obj->SubStateOffset = SUB_STATE_AFTER_SCRIPT_object_runStateScriptOnTimer;
}

Next object_runStateScriptOnTimer(void) {
    run_script_on_timer(G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── link_handleAbPress_812BD60 ── */
enum {
    /* menu kinds (the menu's TextParam byte) in which closing the link depends on the jump offset */
    LINK_MENU_KIND_CHOICE_A = 0x0F,
    LINK_MENU_KIND_CHOICE_B = 0x11,
    /* values for the menu's JumpOffset02 */
    STATE_LINK_CLOSE = 0x14,
    STATE_LINK_CLOSE_FROM_CHOICE = 0x18,
    /* screen fade started when the link is closed */
    LINK_CLOSE_FADE_TYPE = 0x0C,
    LINK_CLOSE_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET = 0,
    /* ROM addresses the wait for the RFU request returns to, one per call site */
    WAIT_RETURN_ADDR_OTHER_MENU = 0x0812BD95,
    WAIT_RETURN_ADDR_CHOICE_MENU = 0x0812BDB7
};

/* What the update leaves for its caller. A "keep" member selects what the last
 * called function left behind instead of the value given here. */

u32 read_pressed_buttons(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
JumpOffsetResult read_jump_offset00(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);

/* Store the menu state, clear the sub-state, and fade the screen out. */
static ScreenFadeResult enter_link_close_state(SubMenu *menu, u8 state) {
    menu->JumpOffset02 = state;
    menu->JumpOffset03 = 0;
    return set_screen_fade(LINK_CLOSE_FADE_TYPE, LINK_CLOSE_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
}

/* Stop RFU mode and wait for the request to complete. */
static LinkAbPressResult stop_rfu_link(u32 menu_addr, u32 stop_arg_a, u32 stop_arg_b, u32 return_addr) {
    request_stop_mode(stop_arg_a, stop_arg_b);
    rfu_wait_req_complete(return_addr);

    return (LinkAbPressResult){
        .menu_addr = menu_addr,
        .keep_nz = true,
        .keep_carry_overflow = true,
    };
}

/* Link menu update: on a new A or B press, start closing the wireless link
 * according to the kind of menu. */
LinkAbPressResult handle_link_ab_press(SubMenu *menu, u32 menu_addr, BattleObject *object, u32 stop_arg_a,
                                       u32 stop_arg_b) {
    u32 pressed = read_pressed_buttons();
    u32 ab_pressed = pressed & (JOYPAD_B | JOYPAD_A);
    if (ab_pressed == 0) {
        return (LinkAbPressResult){
            .menu_addr = menu_addr,
            .nz_value_link_handleAbPress_812BD60 = ab_pressed,
            .keep_carry_overflow = true,
        };
    }

    u8 kind = menu->TextParam;
    if (kind == LINK_MENU_KIND_CHOICE_B || kind == LINK_MENU_KIND_CHOICE_A) {
        if (read_jump_offset00().offset_byte == 0) {
            SubStateResult step = update_menu_sub_state(menu_addr, object);
            u32 difference = step.cmpLhs - step.cmpRhs;

            return (LinkAbPressResult){
                .menu_addr = (uintptr_t)step.objectAddr,
                .nz_value_link_handleAbPress_812BD60 = step.value,
                .carry = step.cmpLhs >= step.cmpRhs,
                .overflow = (((step.cmpLhs ^ step.cmpRhs) & (step.cmpLhs ^ difference)) >> 31) != 0,
            };
        }
        enter_link_close_state(menu, STATE_LINK_CLOSE_FROM_CHOICE);
        return stop_rfu_link(menu_addr, stop_arg_a, stop_arg_b, WAIT_RETURN_ADDR_CHOICE_MENU);
    }

    ScreenFadeResult fade = enter_link_close_state(menu, STATE_LINK_CLOSE);
    JumpOffsetResult jump = read_jump_offset00();
    if (jump.offset_byte == 0) {
        /* no link to stop: flags of comparing the zero offset with zero */
        return (LinkAbPressResult){
            .fade = fade,
            .has_fade = true,
            .menu_addr = menu_addr,
            .carry = true,
        };
    }
    return stop_rfu_link(menu_addr, stop_arg_a, stop_arg_b, WAIT_RETURN_ADDR_OTHER_MENU);
}

/* link_handleAbPress_812BD60: link menu update, r5 = menu. */
Next link_handleAbPress_812BD60(void) {
    u32 saved_r9 = R9, saved_r11 = R11;
    LinkAbPressResult result = handle_link_ab_press(G(SubMenu, R5), R5, G(BattleObject, R5), R9, R11);
    R2 = (R2 & (result.has_fade - 1u)) | result.fade.fade_params,
    R3 = (R3 & (result.has_fade - 1u)) | result.fade.slot_offset;
    R5 = result.menu_addr;
    SET_FLAGS_NZ(result.nz_value_link_handleAbPress_812BD60 |
                 (-(u32)result.keep_nz & (((u32)NEGATIVE_FLAG() << 31) | !ZERO_FLAG())));
    cpu.c = result.carry | (result.keep_carry_overflow & CARRY_FLAG()),
    cpu.v = result.overflow | (result.keep_carry_overflow & OVERFLOW_FLAG());
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSubStateHandler_812BDC0 ── */
void run_comm_step_sub_state(u8 *comm);
void check_counters_set_flags(SubMenu *menu);
void wait_timer_then_chatbox_script(u32 sound_param, SubMenu *menu);
CancelButtonResult handle_cancel_button(SubMenu *menu, u32 *menuAddr, u32 *detail, u32 *fadeParams, u32 *fadeSlot,
                                        u32 chatboxContext, u32 requestContext, bool carry, bool overflow);

/* Byte offsets into the sub-state handler table. */
enum {
    SUB_STATE_COMM_STEP = 0,
    SUB_STATE_CHECK_COUNTERS = 4,
    SUB_STATE_WAIT_THEN_SCRIPT = 8,
    SUB_STATE_CANCEL_BUTTON = 12
};

/* Run the handler for the submenu's current sub-state.
 * The comm step and counter check leave the menu address and the three frame
 * words as they found them; the cancel button handler leaves the chatbox and
 * request contexts as it found them. */
void dispatch_sub_state(SubMenu *menu, u32 *menuAddr, u32 *frameWordA, u32 *frameWordB, u32 *frameWordC,
                        u32 *chatboxContext, u32 *requestContext, u32 fadeParams, u32 fadeSlot, bool carry,
                        bool overflow) {
    u32 subStateOffset = menu->SubStateOffset;
    u32 savedMenuAddr = *menuAddr;
    u32 savedWordA = *frameWordA;
    u32 savedWordB = *frameWordB;
    u32 savedWordC = *frameWordC;
    u32 savedChatboxContext = *chatboxContext;
    u32 savedRequestContext = *requestContext;

    switch (subStateOffset) {
    case SUB_STATE_COMM_STEP:
        run_comm_step_sub_state((u8 *)menu);
        *menuAddr = savedMenuAddr;
        *frameWordA = savedWordA;
        *frameWordB = savedWordB;
        *frameWordC = savedWordC;
        break;
    case SUB_STATE_CHECK_COUNTERS:
        check_counters_set_flags(menu);
        *menuAddr = savedMenuAddr;
        *frameWordA = savedWordA;
        *frameWordB = savedWordB;
        *frameWordC = savedWordC;
        break;
    case SUB_STATE_WAIT_THEN_SCRIPT:
        wait_timer_then_chatbox_script(fadeParams, menu);
        break;
    case SUB_STATE_CANCEL_BUTTON: {
        u32 detail = subStateOffset;

        handle_cancel_button(menu, menuAddr, &detail, &fadeParams, &fadeSlot, savedChatboxContext, savedRequestContext,
                             carry, overflow);
        *chatboxContext = savedChatboxContext;
        *requestContext = savedRequestContext;
        break;
    }
    default: /* past the end of the handler table: does not happen */
        break;
    }
}

Next battle_dispatchSubStateHandler_812BDC0(void) {
    dispatch_sub_state(G(SubMenu, R5), &R5, &R4, &R6, &R7, &R9, &R11, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── e_checkCountersSetFlags ── */
EventFlagByte story_flag_set(u32 flag);
void start_at_first_index(void);

enum {
    TRADE_COUNTER_COUNT = 20,
    TRADE_TEXT_NO_CHANGE = 0x11,
    TRADE_TEXT_NEW_FLAGS = 0x12,
    TRADE_SUB_STATE_WAIT = 8,
    TRADE_WAIT_FRAMES = 150
};

/* Compare the 20 counters with their saved copies. Each one that went down is saved again and sets its two event flags,
 * if it has them. Then the menu waits; the game is saved when a flag was set. */
void check_counters_set_flags(SubMenu *menu) {
    bool flags_set = false;

    for (u32 i = 0; i < TRADE_COUNTER_COUNT; i++) {
        if (unk_20018C0[i] <= unk_2033C00[i]) {
            continue;
        }
        unk_20018C0[i] = unk_2033C00[i];
        if (off_812BE48[i] != 0) {
            story_flag_set(off_812BE48[i]);
            story_flag_set(byte_812BE9C[i]);
            flags_set = true;
        }
    }
    menu->TextParam = flags_set ? TRADE_TEXT_NEW_FLAGS : TRADE_TEXT_NO_CHANGE;
    menu->SubStateOffset = TRADE_SUB_STATE_WAIT;
    menu->PieceXOrCount = TRADE_WAIT_FRAMES;
    if (flags_set) {
        start_at_first_index(); /* save the game */
    }
}

Next e_checkCountersSetFlags(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    check_counters_set_flags(G(SubMenu, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenChatboxScript ── */
/* object_waitTimerThenChatboxScript: 0812BEEC-0812BF10 THUMB, bn6f asm33.s:19029 */

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    SILENT_TEXT_PARAM = 0x11,         /* this text parameter plays no sound */
    TIMEOUT_SCRIPT_SILENT = 0x37,     /* text script run without the sound */
    TIMEOUT_SCRIPT_WITH_SOUND = 0x36, /* text script run after the sound */
    SUB_STATE_AFTER_SCRIPT = 0xC      /* sub-state entered once the script is started */
};

/* Count the object's timer down. When it runs out, start a chatbox script
 * (with a sound effect unless the text parameter is the silent one) and
 * advance the sub-state. */
void wait_timer_then_chatbox_script(u32 sound_param, SubMenu *menu) {
    if (--menu->PieceXOrCount != 0) {
        /* Still counting down. */
        return;
    }

    u32 script_id = TIMEOUT_SCRIPT_SILENT;
    if (menu->TextParam != SILENT_TEXT_PARAM) {
        play_sound_effect(SOUND_UNK_73, sound_param);
        script_id = TIMEOUT_SCRIPT_WITH_SOUND;
    }

    run_chatbox_text_script(script_id);

    menu->SubStateOffset = SUB_STATE_AFTER_SCRIPT;
}

/* Callees have already left their registers in place. */
Next object_waitTimerThenChatboxScript(void) {
    wait_timer_then_chatbox_script(R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_menuHandleCancelBtn ── */
u32 read_pressed_buttons(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
JumpOffsetResult read_jump_offset00(void);
void request_stop_mode(u32 r9, u32 r11);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);

enum {
    RFU_CANCEL_STATE_PROMPT = 0x11,
    RFU_NEXT_STATE_CANCEL_A = 0x14,
    RFU_NEXT_STATE_CANCEL_B = 0x18,
    CANCEL_FADE_KIND = 0x0C,
    CANCEL_FADE_STEP = 0x10,
    CANCEL_FADE_SLOT = 0,
    CANCEL_WAIT_RETURN = 0x0812BF41,
    PROMPT_WAIT_RETURN = 0x0812BF63
};

/* Advance the menu, clear its sub-state and begin the exit fade. */
static ScreenFadeResult start_cancel_fade(SubMenu *menu, u8 nextState) {
    menu->JumpOffset02 = nextState;
    menu->JumpOffset03 = 0;
    return set_screen_fade(CANCEL_FADE_KIND, CANCEL_FADE_STEP, CANCEL_FADE_SLOT);
}

/* Shut down the wireless adapter and wait for the request to finish. */
static RfuWaitResult stop_rfu_session(u32 chatboxContext, u32 requestContext, u32 returnAddr) {
    request_stop_mode(chatboxContext, requestContext);
    return rfu_wait_req_complete(returnAddr);
}

CancelButtonResult handle_cancel_button(SubMenu *menu, u32 *menuAddr, u32 *detail, u32 *fadeParams, u32 *fadeSlot,
                                        u32 chatboxContext, u32 requestContext, bool carry, bool overflow) {
    u32 buttons = read_pressed_buttons();
    u32 cancelButtons = JOYPAD_B | JOYPAD_A;

    if ((buttons & cancelButtons) == 0) {
        *detail = buttons;
        return (CancelButtonResult){.carry = carry, .overflow = overflow};
    }

    u32 waitReturn;
    if (menu->TextParam != RFU_CANCEL_STATE_PROMPT) {
        ScreenFadeResult fade = start_cancel_fade(menu, RFU_NEXT_STATE_CANCEL_A);
        JumpOffsetResult wireless = read_jump_offset00();

        /* With no active link, the fade completes the cancellation. */
        if (wireless.offset_byte == 0) {
            *detail = wireless.table_base;
            *fadeParams = fade.fade_params;
            *fadeSlot = fade.slot_offset;
            return (CancelButtonResult){.carry = true, .overflow = false};
        }

        waitReturn = CANCEL_WAIT_RETURN;
    } else {
        JumpOffsetResult wireless = read_jump_offset00();

        /* At the prompt, an inactive link returns to the choice handler. */
        if (wireless.offset_byte == 0) {
            SubStateResult choice = update_menu_sub_state(*menuAddr, (BattleObject *)menu);
            u32 difference = choice.cmpLhs - choice.cmpRhs;
            *menuAddr = (uintptr_t)choice.objectAddr;
            return (CancelButtonResult){
                .carry = choice.cmpLhs >= choice.cmpRhs,
                .overflow = (((choice.cmpLhs ^ choice.cmpRhs) & (choice.cmpLhs ^ difference)) >> 31) != 0};
        }

        start_cancel_fade(menu, RFU_NEXT_STATE_CANCEL_B);
        waitReturn = PROMPT_WAIT_RETURN;
    }

    RfuWaitResult request = stop_rfu_session(chatboxContext, requestContext, waitReturn);
    *detail = request.return_addr;
    return (CancelButtonResult){.keepCalleeFlags = true};
}

Next rfu_menuHandleCancelBtn(void) {
    u32 saved_r9 = R9, saved_r11 = R11;
    CancelButtonResult result =
        handle_cancel_button(G(SubMenu, R5), &R5, &R1, &R2, &R3, R9, R11, CARRY_FLAG(), OVERFLOW_FLAG());
    u32 savedFlags = ((u32)NEGATIVE_FLAG() << 31) | !ZERO_FLAG();
    cpu.c = result.carry | (result.keepCalleeFlags & CARRY_FLAG());
    cpu.v = result.overflow | (result.keepCalleeFlags & OVERFLOW_FLAG());
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── link_dispatchSubStep_812BF6C ── */
/* link_dispatchSubStep_812BF6C: runs one of the two sub-menu event steps, picked by the byte offset in
 * the state's JumpOffset03. Returns nothing. */

enum { STEP_CHATBOX_CLEANUP = 0, STEP_INIT_SCENE_WHEN_MENU_DONE = 4 };

void chatbox_cleanup_step(void);
void init_scene_when_menu_done(SubMenu *scene);

/* Dispatches the current sub-step. */
void run_event_handler(SubMenu *state) {
    switch (state->JumpOffset03) {
    case STEP_CHATBOX_CLEANUP:
        chatbox_cleanup_step();
        break;
    case STEP_INIT_SCENE_WHEN_MENU_DONE:
        init_scene_when_menu_done(state);
        break;
    default:
        /* past the end of the two-entry table: out of domain */
        break;
    }
}

/* link_dispatchSubStep_812BF6C: inputs r2 (passed on to the scene setup step), r5 (state pointer) */
Next link_dispatchSubStep_812BF6C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_event_handler(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_eventStepChatboxCleanup ── */
u32 screen_fade_active_flag(void);
void zero_fill_by_eight_words(u32 dest, u32 size);
u32 hide_chatbox_visible(void);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    FADE_STILL_RUNNING_ow_eventStepChatboxCleanup = 1, /* screen fade slot's active flag */
    CHATBOX_BUFFER_BYTES = 0x80,
    CLEANUP_DONE_FLAG_HIGH = 0x17, /* EVENT_1711, passed as two bytes */
    CLEANUP_DONE_FLAG_LOW = 0x11,
    STEP_AFTER_CLEANUP = 4 /* jump offset of the following step */
};

/* ow_eventStepChatboxCleanup: 0812BF88-0812BFAC THUMB Once the screen fade is no longer active, clears
 * the chatbox buffer, hides the chatbox, sets EVENT_1711 and advances the submenu to its next step.
 * While a fade is still running it does nothing. */
static void cleanup_chatbox_after_fade(SubMenu *submenu) {
    if (screen_fade_active_flag() == FADE_STILL_RUNNING_ow_eventStepChatboxCleanup) {
        return;
    }

    zero_fill_by_eight_words(A_unk_2037780, CHATBOX_BUFFER_BYTES);
    hide_chatbox_visible();

    story_flag_set_from_immediate(CLEANUP_DONE_FLAG_HIGH, CLEANUP_DONE_FLAG_LOW);

    submenu->JumpOffset03 = STEP_AFTER_CLEANUP;
}

void chatbox_cleanup_step(void) {
    cleanup_chatbox_after_fade(&sSubmenu);
}

Next ow_eventStepChatboxCleanup(void) {
    cleanup_chatbox_after_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── ow_eventInitSceneOnMenuDone_812BFAC ── */
u32 dispatch_library_menu(SubMenu *menu);
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state, u32 *out_zero,
                                   u32 *out_variant_byte);
u32 load_entity_jump_offset00_gfx(SubMenu *entity);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
void zero_fill_by_word(u32 dest, u32 size);
u32 screens3_load_background_tiles(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);

enum {
    COMM_MENU_STEP_SCENE_READY = 0x10, /* JumpOffset03 once the scene is built */
    COMM_MENU_CHOICE_BYTES = 0x10
};

/* Build the communication menu's scene again: graphics, menu state, choice buffer, background and sprites. */
void rebuild_comm_menu_scene(SubMenu *scene) {
    u32 zero, variant_byte;
    init_battle_scene_sub_8129248((Rec_init_battle_scene_sub_8129248_state_r5 *)scene, &zero, &variant_byte);
    load_entity_jump_offset00_gfx(scene);
    update_menu_sub_state((uintptr_t)scene, (BattleObject *)scene);
    scene->JumpOffset03 = COMM_MENU_STEP_SCENE_READY;
    scene->NextIndex = 0;
    zero_fill_by_word(A_unk_20251A0, COMM_MENU_CHOICE_BYTES);
    screens3_load_background_tiles();
    walk_emotion_records(scene_emotion_records, 0, 0);
}

/* Run the library that the communication menu has opened; once it reports that it is done, build the communication menu
 * again. */
void init_scene_when_menu_done(SubMenu *scene) {
    if (dispatch_library_menu((SubMenu *)&unk_2037780) != 0) {
        rebuild_comm_menu_scene(scene);
    }
}

/* ow_eventInitSceneOnMenuDone_812BFAC(r5 = menu) */
Next ow_eventInitSceneOnMenuDone_812BFAC(void) {
    u32 saved_r4 = R4, scene = R5, saved_r6 = R6, saved_r7 = R7;
    init_scene_when_menu_done(G(SubMenu, scene));
    R4 = saved_r4, R5 = scene, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_dispatchSubStep_812BFF4 ── */
/* battle_customScreen_dispatchSubStep_812BFF4: runs the custom screen's current sub-step, picked by the byte at
 * offset 3 of the submenu state. That byte is a byte offset into the handler
 * table. */

void wait_fade_then_close_chat(Rec_wait_fade_then_close_chat_state *state);
void init_custom_screen_scene(SubMenu *scene, u32 sound_param);

enum { STEP_WAIT_FADE_THEN_CLOSE_CHAT = 0, STEP_INIT_CUSTOM_SCREEN_SCENE = 4 };

void run_selected_chat_handler(SubMenu *submenu, u32 sound_param) {
    switch (submenu->JumpOffset03) {
    case STEP_WAIT_FADE_THEN_CLOSE_CHAT:
        wait_fade_then_close_chat((Rec_wait_fade_then_close_chat_state *)submenu);
        break;
    case STEP_INIT_CUSTOM_SCREEN_SCENE:
        init_custom_screen_scene(submenu, sound_param);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* Runs the selected sub-step; the caller's saved registers and return address
 * are put back afterwards. */
Next battle_customScreen_dispatchSubStep_812BFF4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7, return_lr = LR;
    run_selected_chat_handler(G(SubMenu, R5), R2);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── e_waitFadeThenCloseChat ── */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_e_waitFadeThenCloseChat(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_e_waitFadeThenCloseChat(void) {
    hide_chatbox_visible();
}

u32 screen_fade_active_flag(void);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    CHAT_BUFFER_SIZE = 0x80, /* bytes of the chat buffer that are cleared */
    STATE_CHAT_CLOSED = 4    /* the caller's state once the chat is closed */
};

/* Once the fade finishes, clear the chat buffer and advance the state. */
static void close_chat_after_fade(Rec_wait_fade_then_close_chat_state *state) {
    if (screen_fade_active_flag() == 1) {
        return;
    }

    call_ZeroFillByEightWords_e_waitFadeThenCloseChat(A_unk_2037780, CHAT_BUFFER_SIZE);
    call_chatbox_8040818_e_waitFadeThenCloseChat();
    story_flag_set_from_immediate(EVENT_1710 >> 8, EVENT_1710 & 0xFF);
    state->unk_03 = STATE_CHAT_CLOSED;
}

void wait_fade_then_close_chat(Rec_wait_fade_then_close_chat_state *state) {
    close_chat_after_fade(state);
}

Next e_waitFadeThenCloseChat(void) {
    close_chat_after_fade(G(Rec_wait_fade_then_close_chat_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_initScene_812C034 ── */
u32 battle_run_state_handler_for_unit(SubMenu *menu, u32 sound_param, u32 summon_first, u32 summon_third,
                                      u32 summon_fourth);
void rebuild_comm_menu_scene(SubMenu *scene);

/* Run the menu that the communication screen has opened; once it reports that it is done, build the communication screen
 * again. */
void init_custom_screen_scene(SubMenu *scene, u32 sound_param) {
    if (battle_run_state_handler_for_unit((SubMenu *)&unk_2037780, sound_param, 0, 0, 0) != 0) {
        rebuild_comm_menu_scene(scene);
    }
}

/* battle_customScreen_initScene_812C034(r2 = sound parameter, r5 = menu) */
Next battle_customScreen_initScene_812C034(void) {
    u32 saved_r4 = R4, scene = R5, saved_r6 = R6, saved_r7 = R7;
    init_custom_screen_scene(G(SubMenu, scene), R2);
    R4 = saved_r4, R5 = scene, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── screens3_dispatchInitSceneState_812C07C ── */
void init_screens3_scene(SubMenu *scene);

/* Byte offsets into the initialization jump table. */
enum { INIT_STATE_SCENE = 0 };

/* Run the setup step selected by the submenu's initialization state. */
void dispatch_scene_init_state(SubMenu *scene) {
    switch (scene->JumpOffset03) {
    case INIT_STATE_SCENE:
        init_screens3_scene(scene);
        break;
    default:
        break; /* past the end of the jump table: out of domain */
    }
}

Next screens3_dispatchInitSceneState_812C07C(void) {
    dispatch_scene_init_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── screens3_initSceneState ── */
u32 screen_fade_active_flag(void);
void init_battle_scene_sub_8129248(Rec_init_battle_scene_sub_8129248_state_r5 *state, u32 *out_zero,
                                   u32 *out_variant_byte);
u32 load_entity_jump_offset00_gfx(SubMenu *entity);
SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
void zero_fill_by_word(u32 dest, u32 size);
u32 screens3_load_background_tiles(void);
u32 spawn_emotion_records(EmotionRecord *record);

enum {
    SCENE_STATE_AFTER_INIT = 0x10, /* stored in JumpOffset03 once the scene is set up */
    SCENE_WORK_BYTES = 0x10        /* size of the scene's working data */
};

void init_screens3_scene(SubMenu *scene) {
    u32 zero;
    u32 variant_byte;

    /* Wait for the screen fade before initializing the scene. */
    if (screen_fade_active_flag() == 1) {
        return;
    }

    init_battle_scene_sub_8129248((Rec_init_battle_scene_sub_8129248_state_r5 *)scene, &zero, &variant_byte);
    load_entity_jump_offset00_gfx(scene);
    update_menu_sub_state((uintptr_t)scene, (BattleObject *)scene);

    /* Advance the scene state and clear its working data. */
    scene->JumpOffset03 = SCENE_STATE_AFTER_INIT;
    scene->NextIndex = 0;
    zero_fill_by_word(A_unk_20251A0, SCENE_WORK_BYTES);

    screens3_load_background_tiles();
    spawn_emotion_records(scene_emotion_records);
}

Next screens3_initSceneState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6,
        saved_r7 = R7; /* the typed functions called below use them for their guest calls */
    init_screens3_scene(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── camera_dispatchEndStateStep_812C0CC ── */
/* the handlers of off_812C0E0 (typed functions, called directly) */
void publish_link_state(SubMenu *link_base);
void init_end_from_link_state(SubMenu *cam);
void copy_entity_block(SubMenu *entity);
/* Selectors of off_812C0E0 (a byte offset; the ROM words, in order: 0x0812c0ed, 0x0812c11d, 0x0812c141). */
enum {
    RUN_SUB_812C0EC = 0,
    RUN_CAMERA_INIT_END_FROM_LINK_STATE = 4,
    RUN_SUB_812C140 = 8,
};

/* Dispatches the camera's end-state step. The state byte at +3 is used directly as a
 * byte offset into the handler table (not scaled by 4), as the original does. */
void camera_dispatchEndStateStep(SubMenu *camera_state) {
    u32 handler_index = camera_state->JumpOffset03;
    switch (handler_index) {
    case RUN_SUB_812C0EC:
        publish_link_state(camera_state);
        break;
    case RUN_CAMERA_INIT_END_FROM_LINK_STATE:
        init_end_from_link_state(camera_state);
        break;
    case RUN_SUB_812C140:
        copy_entity_block(camera_state);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf006b580) */
        break;
    }
}

/* camera_dispatchEndStateStep_812C0CC(r5 = camera state) -> returns to caller with the callee's results */
Next camera_dispatchEndStateStep_812C0CC(void) {
    camera_dispatchEndStateStep(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── link_fillUnk2034400AndSetState4_812C0EC ── */
LinkSyncRecord *copy_link_state_to_end(void);
void init_block_from_template(TemplateBlock *block);
void fill_link_block_with_event_flags(void);

enum {
    LINK_STATE_TEMPLATE_READY = 0x30,
    LINK_STATE_FLAGS_READY = 0x48,
    LINK_BLOCK_READY_TAG = 0x4321,
    LINK_MENU_STEP_SEND = 4
};

/* Fill the link block at unk_2034400, from its template or from the event flags as the menu's
 * row says, tell the other player which, and go on to the sending step. */
void publish_link_state(SubMenu *menu) {
    LinkSyncRecord *sent = copy_link_state_to_end();
    u32 state;

    if (menu->RowIndex != 0) {
        init_block_from_template((TemplateBlock *)(uintptr_t)A_unk_2034400);
        state = LINK_STATE_TEMPLATE_READY;
    } else {
        fill_link_block_with_event_flags();
        state = LINK_STATE_FLAGS_READY;
    }

    sent->State = state;
    sent->unk_0A = LINK_BLOCK_READY_TAG;
    menu->JumpOffset03 = LINK_MENU_STEP_SEND;
    menu->TransferPosition = 0;
}

/* link_fillUnk2034400AndSetState4_812C0EC(r5 = menu) */
Next link_fillUnk2034400AndSetState4_812C0EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    publish_link_state(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── camera_initEndFromLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkSyncRecord *copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline LinkSyncRecord *call_camera_copyLinkStateToEnd_camera_initEndFromLinkState(void) {
    return copy_link_state_to_end();
}

/* Values written to the record to send; the code depends on the link-state byte. */
enum {
    END_ENTRY_CODE_LINKED = 0x30,   /* link-state byte is nonzero */
    END_ENTRY_CODE_UNLINKED = 0x48, /* link-state byte is zero */
    END_ENTRY_TAG = 0x4321          /* fixed tag stored after the code */
};

/* Fill the record to send from the current link state and reset the camera's
 * end-phase counters. */
void init_end_from_link_state(SubMenu *cam) {

    LinkSyncRecord *outgoing = call_camera_copyLinkStateToEnd_camera_initEndFromLinkState();

    if (cam->RowIndex != 0) {
        outgoing->State = END_ENTRY_CODE_LINKED;
    } else {
        outgoing->State = END_ENTRY_CODE_UNLINKED;
    }
    outgoing->unk_0A = END_ENTRY_TAG;

    cam->TransferPosition = 0;
    cam->ListTop = 0;
}

/* camera_initEndFromLinkState (0812C11C): r5 = camera object. */
Next camera_initEndFromLinkState(void) {
    init_end_from_link_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── link_writeChunkToBuffer_812C140 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkSyncRecord *read_link_state_word_34(void);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    CHUNK_TAG_BASE = 0x8888, /* added to the menu's list position to form the chunk's tag */
    CHUNK_DATA_BYTES = 8     /* payload size of one chunk */
};

/* One outgoing link chunk; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 Tag;
    u8 Data[CHUNK_DATA_BYTES];
} LinkChunk;

/* Writes one chunk into the link buffer: the tag (CHUNK_TAG_BASE plus the menu's ListTop), then
 * CHUNK_DATA_BYTES bytes of unk_2034400 starting at the menu's transfer position.
 * The menu fields are read after the buffer pointer is fetched. */
void copy_entity_block(SubMenu *entity) {
    LinkChunk *chunk = (LinkChunk *)read_link_state_word_34();
    chunk->Tag = CHUNK_TAG_BASE + entity->ListTop;
    copy_words_CopyWords(A_unk_2034400 + entity->TransferPosition, (uintptr_t)chunk->Data, CHUNK_DATA_BYTES);
}

/* link_writeChunkToBuffer_812C140: r5 = entity. The copy's size is left in r2, and r3 ends as it was
 * on entry. */
Next link_writeChunkToBuffer_812C140(void) {
    u32 saved_r3 = R3;
    copy_entity_block(G(SubMenu, R5));
    R2 = CHUNK_DATA_BYTES;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── link_advanceChunkCounterAndOffset_812C160 ── */
enum {
    TRANSFER_CHUNK_SIZE = 8,
    TRANSFER_LIMIT_FIRST_ROW = 0x48,
    TRANSFER_LIMIT_OTHER_ROWS = 0x30,
};

/* Count the chunk and advance the transfer offset while below the row's limit. */
u32 advance_timer_and_position(SubMenu *obj) {
    ++obj->ListTop;

    s32 limit = TRANSFER_LIMIT_FIRST_ROW;
    if (obj->RowIndex != 0) {
        limit = TRANSFER_LIMIT_OTHER_ROWS;
    }

    u32 nextPosition = obj->TransferPosition + TRANSFER_CHUNK_SIZE;
    if ((s32)nextPosition < limit) {
        obj->TransferPosition = nextPosition;
    }

    return limit;
}

/* link_advanceChunkCounterAndOffset_812C160(r5 = submenu) -> r2 = transfer limit */
Next link_advanceChunkCounterAndOffset_812C160(void) {
    R2 = advance_timer_and_position(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── event_mergeFlagRegions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_encryption_entries(void);
/* generated wrapper: encryption_800710a calls its typed function check_encryption_entries directly (C values, no guest registers) */
static inline bool call_encryption_800710a(void) {
    u32 result = check_encryption_entries();
    return result == 0;
}

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
typedef struct {
    bool c;
    bool v;
} call_ZeroFillByByte_result;
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline call_ZeroFillByByte_result call_ZeroFillByByte_event_mergeFlagRegions(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
    return (call_ZeroFillByByte_result){true, false};
}

/* Event flag IDs where each of the three merged regions starts */
#define FLAG_REGION_A 0x1E20
#define FLAG_REGION_B 0x2020
#define FLAG_REGION_C 0x2220

#define MERGED_REGION_SIZE 0x40 /* bytes per region; the trailer follows */
#define MERGE_BUFFER_SIZE  0x50 /* bytes cleared in the destination */
#define SIZE_ROUNDING_MASK 0xF0 /* reported as the byte count when the buffer is only cleared */

enum {
    TRAILER_WORDS = (MERGE_BUFFER_SIZE - MERGED_REGION_SIZE) / sizeof(u32),
    TRAILER_CHECKSUM = 0 /* trailer word holding the byte sum of the merged flags */
};

/* Destination of the merge, layout as this function uses it */
typedef struct {
    u8 Flags[MERGED_REGION_SIZE];
    u32 Trailer[TRAILER_WORDS];
} MergedFlagBuffer;

typedef struct {
    u32 byte_count;     /* bytes merged, or the mask when only cleared */
    u32 region_address; /* start of the first merged region, or the caller's value when only cleared */
} EventFlagMergeResult;

/* OR three event flag regions together into dest and append the byte sum.
 * If encryption_800710a reports Z clear, dest is only cleared.
 * The clear-only path hands the caller's value back unchanged. */
EventFlagMergeResult merge_event_flag_regions(MergedFlagBuffer *dest, u32 caller_value) {
    EventFlagMergeResult result;

    if (!call_encryption_800710a()) {
        call_ZeroFillByByte_event_mergeFlagRegions(dest->Flags, MERGE_BUFFER_SIZE);

        result.byte_count = SIZE_ROUNDING_MASK;
        result.region_address = caller_value;
        return result;
    }

    call_ZeroFillByByte_event_mergeFlagRegions(dest->Flags, MERGE_BUFFER_SIZE);

    u8 *event_flags = eToolkit.EventFlagsPtr;
    u8 *region_a = &event_flags[FLAG_REGION_A >> 3];
    u8 *region_b = &event_flags[FLAG_REGION_B >> 3];
    u8 *region_c = &event_flags[FLAG_REGION_C >> 3];

    u32 checksum = 0;
    u32 i;
    for (i = 0; i < MERGED_REGION_SIZE; i++) {
        u32 merged = region_a[i];
        merged |= region_b[i];
        merged |= region_c[i];
        dest->Flags[i] = merged;
        checksum += merged;
    }
    dest->Trailer[TRAILER_CHECKSUM] = checksum;

    result.byte_count = i;
    result.region_address = (uintptr_t)region_a;
    /* flags of the loop's last bounds check */
    return result;
}

/* Fill the link block at unk_2034400 with the merged event flags. */
void fill_link_block_with_event_flags(void) {
    merge_event_flag_regions((MergedFlagBuffer *)(uintptr_t)A_unk_2034400, 0);
}

Next event_mergeFlagRegions(void) {
    EventFlagMergeResult result = merge_event_flag_regions(G(MergedFlagBuffer, R0), R3);
    R2 = result.byte_count;
    RETURN_TO_CALLER();
}

/* ── copyUnk20018C0WithByteSum_812C21C ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    TEMPLATE_BYTES = 0x28, /* size of the template at unk_20018C0 */
};

/* Copy the template into the block, then store the byte sum of the
 * copied data and set the ready flag. */
void init_block_from_template(TemplateBlock *block) {
    copy_words_CopyWords(A_unk_20018C0, (uintptr_t)block, TEMPLATE_BYTES);

    TemplateBlock *dest = block;
    u32 sum = 0;
    for (u32 i = 0; i < TEMPLATE_BYTES; i++) {
        sum += dest->Data[i];
    }

    dest->ByteSum = sum;
    dest->Ready = 1;
}

/* copyUnk20018C0WithByteSum_812C21C(r0 = block); r2 is left holding the copy size
 * and r3 keeps its value from entry. */
Next copyUnk20018C0WithByteSum_812C21C(void) {
    u32 saved_r3 = R3;
    init_block_from_template(G(TemplateBlock, R0));
    R2 = TEMPLATE_BYTES;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── link_setStateFields ── */
enum {
    NEXT_LINK_STATE = 0x34 /* link-communication state handler that this function switches to */
};

/* Switch to the next link state and reset its substates. */
u32 set_link_state_fields(SubMenu *linkState) {
    linkState->JumpOffset01 = NEXT_LINK_STATE;
    linkState->JumpOffset02 = 0;
    linkState->JumpOffset03 = 0;
    return 0;
}

Next link_setStateFields(void) {
    set_link_state_fields(G(SubMenu, R5));
    RETURN_TO_CALLER();
}
