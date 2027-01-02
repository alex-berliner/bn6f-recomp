/*
 * text/chatbox_interfaces.c
 * Text script commands for sprites, moving the box, choices, number input and copied text.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_FC_interface ── */
ScriptEntryResult chatbox_processScriptEntry(u32 argument, u32 soundContext, u32 scriptContext, u32 scriptCursor,
                                             const u8 *entry, u32 chatbox, u32 savedContextA, u32 savedContextB,
                                             u32 savedContextC, u32 savedContextD, u32 savedContextE,
                                             u32 savedContextF);
u32 advance_chatbox_cursor_chatbox_80426A8(Rec_advance_chatbox_cursor_chatbox_80426A8_cursor *cursor, u32 *entry_script,
                                           u32 *bitfield_entry, u32 free_context_a, u32 free_context_b,
                                           u32 free_context_c, u8 *request_data, const u32 *empty_npc_list,
                                           const ChatboxBcdParamRecord *bcd_params);
ChatboxFadeStep open_chatbox_and_advance(u32 cursor);
ChatboxStep_chatbox_80426D4 chatbox_grant_then_step(u32 script_cursor, u32 chatbox_state, u32 carried_value,
                                                    u32 carried_scratch);
u32 chatbox_set_flag_and_advance(u32 step, Chatbox *chatbox);
ChatboxScriptState open_chatbox_script(const u8 *cursor, Chatbox *chatbox);
ChatboxQueueResult_chatbox_804271C queue_chatbox_slot(Rec_queue_chatbox_slot_request_ptr *command, Chatbox *chatbox,
                                                      u32 previous_tile_offset);
ChatboxSpriteResult init_chatbox_sprite(Rec_init_chatbox_sprite_entry_ptr *entry);
ChatboxAdvanceResult chatbox_advance_chatbox_80427B4(u32 script);
ChatboxStepResult chatbox_step_chatbox_80427E4(Chatbox *chatbox, u32 text_pos);
Chatbox8042804Result chatbox_mark_bbs_request(u32 cursor);
ChatboxTileStepResult store_tile_text_param(Chatbox *chatbox, u32 scriptCursor, u32 prevStride);

/* Byte offsets into the chatbox 0xFC handler table, named for each handler's work.
 * The other offsets have no handler. */
enum {
    ACTION_PROCESS_SCRIPT_ENTRY = 0x00,
    ACTION_RUN_SUBCOMMAND = 0x0C,
    ACTION_START_SCREEN_FADE = 0x10,
    ACTION_GRANT_NAVICUST_PROGRAMS = 0x14,
    ACTION_SET_CHATBOX_FLAG = 0x18,
    ACTION_OPEN_SCRIPT_BY_SAVE_DATA = 0x20,
    ACTION_QUEUE_SLOT = 0x24,
    ACTION_SWITCH_NAVI_SPRITE = 0x3C,
    ACTION_AWARD_BBS_POINTS = 0x40,
    ACTION_STORE_BBS_TEXT_PARAM = 0x44,
    ACTION_MARK_BBS_REQUEST = 0x4C,
    ACTION_STORE_TILE_TEXT_PARAM = 0x50
};

typedef struct {
    u32 status;      /* what the handler reports to the script interpreter */
    u32 next_cursor; /* script position after the command */
} ChatboxDispatchResult;

/* The words handed back by the navi sprite update, layout as this function uses it. */
typedef union {
    call_sprite_update_result_chatbox_sprite_8042770 update;
    struct {
        u32 unk_00;
        u32 unk_04;
        u32 unk_08;
    } words;
} SpriteUpdateWords;

/* Runs the handler selected by the action byte of the chatbox 0xFC command. */
static ChatboxDispatchResult chatbox_dispatch_step(Rec_chatbox_dispatch_step_obj *command, Chatbox *chatbox,
                                                   u32 *soundContext, u32 *scriptContext, u32 savedContextA,
                                                   u32 savedContextB, u32 savedContextC, u32 savedContextD,
                                                   u32 savedContextE, u32 savedContextF, u8 *request_data) {
    u32 table_offset = command->unk_01 << 2;
    u32 cursor = (uintptr_t)command;
    ChatboxDispatchResult result = {0, cursor};

    switch (table_offset) {
    case ACTION_PROCESS_SCRIPT_ENTRY: {
        ScriptEntryResult entry = chatbox_processScriptEntry(
            table_offset, *soundContext, *scriptContext, cursor, (const u8 *)command, (uintptr_t)chatbox, savedContextA,
            savedContextB, savedContextC, savedContextD, savedContextE, savedContextF);
        result.status = entry.processed;
        result.next_cursor = entry.scriptCursor;
        break;
    }
    case ACTION_RUN_SUBCOMMAND:
        result.next_cursor = advance_chatbox_cursor_chatbox_80426A8(
            (Rec_advance_chatbox_cursor_chatbox_80426A8_cursor *)command, soundContext, scriptContext,
            (uintptr_t)chatbox, savedContextA, savedContextB, request_data, dword_80351C4,
            (const ChatboxBcdParamRecord *)chatboxBcdParams_2000210);
        result.status = 1;
        break;
    case ACTION_START_SCREEN_FADE: {
        ChatboxFadeStep step = open_chatbox_and_advance(cursor);
        *soundContext = step.fade.fade_params;
        *scriptContext = step.fade.slot_offset;
        result.next_cursor = step.cursor;
        result.status = step.succeeded;
        break;
    }
    case ACTION_GRANT_NAVICUST_PROGRAMS: {
        ChatboxStep_chatbox_80426D4 step = chatbox_grant_then_step(cursor, savedContextD, savedContextE, savedContextF);
        result.status = step.status;
        result.next_cursor = step.next_cursor;
        break;
    }
    case ACTION_SET_CHATBOX_FLAG:
        result.next_cursor = chatbox_set_flag_and_advance(cursor, chatbox);
        result.status = 1;
        break;
    case ACTION_OPEN_SCRIPT_BY_SAVE_DATA: {
        ChatboxScriptState script = open_chatbox_script((const u8 *)command, chatbox);
        *soundContext = script.script_offset;
        *scriptContext = (uintptr_t)script.stats_record;
        result.next_cursor = script.next_cursor;
        result.status = 1;
        break;
    }
    case ACTION_QUEUE_SLOT: {
        ChatboxQueueResult_chatbox_804271C queued =
            queue_chatbox_slot((Rec_queue_chatbox_slot_request_ptr *)command, chatbox, *scriptContext);
        *soundContext = queued.queue_offset;
        *scriptContext = queued.tile_offset;
        result.status = queued.result;
        result.next_cursor = queued.next_command;
        break;
    }
    case ACTION_SWITCH_NAVI_SPRITE: {
        ChatboxSpriteResult sprite = init_chatbox_sprite((Rec_init_chatbox_sprite_entry_ptr *)command);
        SpriteUpdateWords handed_back = {sprite.update};
        *soundContext = handed_back.words.unk_04;
        *scriptContext = handed_back.words.unk_08;
        result.next_cursor = (uintptr_t)sprite.next_entry;
        result.status = 1;
        break;
    }
    case ACTION_AWARD_BBS_POINTS: {
        ChatboxAdvanceResult award = chatbox_advance_chatbox_80427B4(cursor);
        *soundContext = award.points_field_offset;
        *scriptContext = award.old_points;
        result.status = award.keep_going;
        result.next_cursor = award.next_script;
        break;
    }
    case ACTION_STORE_BBS_TEXT_PARAM: {
        ChatboxStepResult step = chatbox_step_chatbox_80427E4(chatbox, cursor);
        *soundContext = step.store_offset;
        result.status = step.success;
        result.next_cursor = step.next_text_pos;
        break;
    }
    case ACTION_MARK_BBS_REQUEST: {
        Chatbox8042804Result marked = chatbox_mark_bbs_request(cursor);
        *scriptContext = marked.eventFlag;
        result.next_cursor = marked.cursor;
        result.status = 1;
        break;
    }
    case ACTION_STORE_TILE_TEXT_PARAM: {
        ChatboxTileStepResult step = store_tile_text_param(chatbox, cursor, *soundContext);
        *soundContext = step.lookupStride;
        result.next_cursor = step.scriptCursor;
        result.status = 1;
        break;
    }
    default:
        break; /* no handler: out of domain */
    }
    return result;
}

Next chatbox_FC_interface(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r11 = R11;
    ChatboxDispatchResult res = chatbox_dispatch_step(G(Rec_chatbox_dispatch_step_obj, R4), G(Chatbox, R5), &R2, &R3,
                                                      R6, R7, R8, R9, R11, R12, G(u8, R7));
    R0 = res.status;
    R4 = res.next_cursor;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── chatbox_processScriptEntry_8042678 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status, argument, soundContext, scriptContext, chatbox;
    u32 savedContextA, savedContextB, savedContextC, savedContextD;
    u32 toolkit, savedContextE, savedContextF;
} call_sub_803F798_result;

/* register form: generated wrapper: enterLoc803F7A2WithR4Zero_803F798 has no typed C interface yet */
static inline call_sub_803F798_result call_sub_803F798(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8,
                                                       u32 r9, u32 r11, u32 r12) {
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
    return (call_sub_803F798_result){R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 soundContext, scriptContext, chatbox, savedContextA, savedContextB, toolkit;
} call_PlaySoundEffect_result_chatbox_processScriptEntry_8042678;

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_processScriptEntry_8042678
call_PlaySoundEffect_chatbox_processScriptEntry_8042678(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_processScriptEntry_8042678){R2, R3, R5, R6, R7, R10};
}

typedef struct {
    u32 scriptId, configContext, scriptContext, scriptCursor;
    bool carry, overflow;
} call_chatbox_config_80408D0_result_chatbox_processScriptEntry_8042678;

/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_processScriptEntry_8042678
call_chatbox_config_80408D0_chatbox_processScriptEntry_8042678(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_processScriptEntry_8042678){R1, R2,           R3,
                                                                                   R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

enum { SCRIPT_ENTRY_HEADER_SIZE = 2, SCRIPT_ENTRY_END_MARKER = 0xFF, SCRIPT_ENTRY_SIZE = 5 };

/* Play the text blip when idle, then select the script for the current status. */
ScriptEntryResult chatbox_processScriptEntry(u32 argument, u32 soundContext, u32 scriptContext, u32 scriptCursor,
                                             const u8 *entry, u32 chatbox, u32 savedContextA, u32 savedContextB,
                                             u32 savedContextC, u32 savedContextD, u32 savedContextE,
                                             u32 savedContextF) {
    call_sub_803F798_result check =
        call_sub_803F798(argument, soundContext, scriptContext, scriptCursor, chatbox, savedContextA, savedContextB,
                         savedContextC, savedContextD, savedContextE, savedContextF);

    chatbox = check.chatbox;
    if (check.status == 0) {
        chatbox = call_PlaySoundEffect_chatbox_processScriptEntry_8042678(SOUND_UNK_74, check.soundContext).chatbox;
    }

    /* The script IDs follow the entry header in status order. */
    u8 scriptId = entry[SCRIPT_ENTRY_HEADER_SIZE + check.status];

    if (scriptId == SCRIPT_ENTRY_END_MARKER) {
        /* Skip the entire end-marker record. */
        scriptCursor += SCRIPT_ENTRY_SIZE;
    } else {
        scriptCursor = call_chatbox_config_80408D0_chatbox_processScriptEntry_8042678(scriptId, chatbox).scriptCursor;
    }

    return (ScriptEntryResult){1, scriptCursor};
}

Next chatbox_processScriptEntry_8042678(void) {
    ScriptEntryResult result = chatbox_processScriptEntry(R1, R2, R3, R4, G(u8, R4), R5, R6, R7, R8, R9, R11, R12);
    R0 = result.processed;
    R4 = result.scriptCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_80426A8 ── */
/* chatbox_80426A8: 080426A8-080426C4 THUMB, bn6f chatbox.s:6120
 * Chatbox script command 0xFC 0x03. The command's third byte selects a handler
 * (jump table jt_8043B00) and the fourth byte is the handler's argument. The
 * script cursor then advances past the command.
 */

/* Byte offsets of the handlers in jt_8043B00, and the BBS board size. */
enum {
    HANDLER_PET_EFFECT = 0x0,
    HANDLER_MINIGAME_EFFECT = 0x8,
    HANDLER_NOTHING = 0xC,
    HANDLER_SCENARIO_EFFECT = 0x10,
    HANDLER_RESET_EVENT_BLOCK = 0x14,
    HANDLER_CLEAR_SCENARIO_EFFECT = 0x18,
    HANDLER_ADD_SHOP_STOCK = 0x1C,
    HANDLER_SOUL_WEAPON_EFFECT = 0x20,
    HANDLER_READ_STORED_VALUE = 0x24,
    HANDLER_STORE_VALUE = 0x28,
    HANDLER_QUEUE_BBS_MESSAGES = 0x2C,
    HANDLER_SET_PLAYER_SPRITE = 0x30,
    HANDLER_QUEUE_BBS_RANGES = 0x34,
    HANDLER_SET_TEXT_PARAMS = 0x38,
    HANDLER_FREE_NPCS = 0x3C,
    HANDLER_SPAWN_NPCS = 0x40,
    HANDLER_RELOAD_NAVI_STATS = 0x44,
    HANDLER_RELOAD_NAVI_BOOSTS = 0x48,
    HANDLER_HEAL_NAVI = 0x4C,
    HANDLER_NOTHING_2 = 0x50,

    BBS_MESSAGES_PER_BOARD = 31
};

PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
MinigameEffectResult init_minigame_effect(u32 effect_arg);
void return_keeping_saved_regs(void);
u32 init_scenario_effect(u32 effect_id);
EventFlagByte reset_event_block_and_set_flag(void);
EventFlagByte clear_scenario_effect_state(void);
StockAddResult add_item_table_stock(u32 initial_remaining_bytes);
u32 store_soul_weapon_effect(void);
StoredValueResult read_stored_value(void);
void store_to_dword_2006740(u32 value);
void queue_bbs_message_table(void);
u32 set_sprite_param_0x4(u8 value);
RangeResult queue_range_requests(u8 *callerData);
ChatboxExtraParams set_chatbox_params_from_bcd(const ChatboxBcdParamRecord *record);
NpcListResult reset_npc_objects_from_list_with_bitfield_entry(const u32 *empty_list, u32 entry_script,
                                                              u32 free_context_a, u32 free_context_b,
                                                              u32 free_context_c, u32 *bitfield_entry);
void npc_spawn_overworld_npc_objects(void);
ReloadNaviResult reload_with_frame(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
NaviHealResult set_cur_navi_hp_to_full_SetCurNaviHPToFull(void);
void return_without_effect(void);

/* Runs the chatbox command at cursor and returns the advanced cursor.
 * entry_script and bitfield_entry are words that some handlers take in and
 * leave behind; they are updated only by the handlers that produce them.
 */
u32 advance_chatbox_cursor_chatbox_80426A8(Rec_advance_chatbox_cursor_chatbox_80426A8_cursor *cursor, u32 *entry_script,
                                           u32 *bitfield_entry, u32 free_context_a, u32 free_context_b,
                                           u32 free_context_c, u8 *request_data, const u32 *empty_npc_list,
                                           const ChatboxBcdParamRecord *bcd_params) {
    u32 table_offset = cursor->unk_02 << 2;
    u8 argument = cursor->unk_03;

    switch (table_offset) {
    case HANDLER_PET_EFFECT:
        do_pet_effect(argument, *entry_script);
        break;
    case HANDLER_MINIGAME_EFFECT:
        init_minigame_effect(argument);
        break;
    case HANDLER_NOTHING:
        return_keeping_saved_regs();
        break;
    case HANDLER_SCENARIO_EFFECT:
        init_scenario_effect(argument);
        break;
    case HANDLER_RESET_EVENT_BLOCK:
        *bitfield_entry = reset_event_block_and_set_flag().address;
        break;
    case HANDLER_CLEAR_SCENARIO_EFFECT:
        *bitfield_entry = clear_scenario_effect_state().address;
        break;
    case HANDLER_ADD_SHOP_STOCK: {
        StockAddResult added = add_item_table_stock(*entry_script);
        *entry_script = added.remaining_bytes;
        *bitfield_entry = added.stock_address;
        break;
    }
    case HANDLER_SOUL_WEAPON_EFFECT:
        store_soul_weapon_effect();
        break;
    case HANDLER_READ_STORED_VALUE:
        read_stored_value();
        break;
    case HANDLER_STORE_VALUE:
        store_to_dword_2006740(argument);
        break;
    case HANDLER_QUEUE_BBS_MESSAGES:
        queue_bbs_message_table();
        *entry_script = BBS_MESSAGES_PER_BOARD;
        *bitfield_entry = A_byte_813E68C;
        break;
    case HANDLER_SET_PLAYER_SPRITE:
        *bitfield_entry = set_sprite_param_0x4(argument);
        break;
    case HANDLER_QUEUE_BBS_RANGES: {
        RangeResult range = queue_range_requests(request_data);
        *entry_script = range.requestCount;
        *bitfield_entry = range.baseTableAddr;
        break;
    }
    case HANDLER_SET_TEXT_PARAMS: {
        ChatboxExtraParams params = set_chatbox_params_from_bcd(bcd_params);
        *entry_script = params.param_c;
        *bitfield_entry = params.text_param4;
        break;
    }
    case HANDLER_FREE_NPCS: {
        NpcListResult npcs = reset_npc_objects_from_list_with_bitfield_entry(
            empty_npc_list, *entry_script, free_context_a, free_context_b, free_context_c, bitfield_entry);
        *entry_script = npcs.script;
        break;
    }
    case HANDLER_SPAWN_NPCS:
        npc_spawn_overworld_npc_objects();
        break;
    case HANDLER_RELOAD_NAVI_STATS: {
        ReloadNaviResult reload = reload_with_frame();
        *entry_script = reload.reloaded_value;
        break;
    }
    case HANDLER_RELOAD_NAVI_BOOSTS:
        reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();
        break;
    case HANDLER_HEAL_NAVI: {
        NaviHealResult heal = set_cur_navi_hp_to_full_SetCurNaviHPToFull();
        *entry_script = heal.max_hp;
        *bitfield_entry = heal.stats_entry_addr;
        break;
    }
    case HANDLER_NOTHING_2:
        return_without_effect();
        break;
    default:
        /* no handler for this index: out of domain */
        break;
    }

    /* the command is one record long */
    return (uintptr_t)(cursor + 1);
}

/* chatbox_80426A8(r4 = cursor) -> r4 = cursor + 4, r0 = 1 */
Next chatbox_80426A8(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R4 = advance_chatbox_cursor_chatbox_80426A8(G(Rec_advance_chatbox_cursor_chatbox_80426A8_cursor, R4), &R2, &R3,
                                                saved_r5, saved_r6, saved_r7, G(u8, saved_r7), dword_80351C4,
                                                (const ChatboxBcdParamRecord *)chatboxBcdParams_2000210);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80426C4 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    CHATBOX_FADE_ID = 0xC,               /* screen fade started by this script step */
    CHATBOX_FADE_TIMER = 0xC,            /* timer given to that fade */
    CHATBOX_FADE_SLOT = 0,               /* offset of the fade slot this step uses: the first one */
    SCRIPT_STEP_SIZE_chatbox_80426C4 = 2 /* how far this step moves the script cursor */
};

/* Chatbox script step: start a screen fade, move the script cursor past the next
 * script word and report success. */
ChatboxFadeStep open_chatbox_and_advance(u32 cursor) {
    ChatboxFadeStep step;

    step.fade = set_screen_fade(CHATBOX_FADE_ID, CHATBOX_FADE_TIMER, CHATBOX_FADE_SLOT);
    step.cursor = cursor + SCRIPT_STEP_SIZE_chatbox_80426C4;
    step.succeeded = 1;
    return step;
}

/* chatbox_80426C4(r4 = cursor) -> r0 = 1, r4 = advanced cursor. */
Next chatbox_80426C4(void) {
    ChatboxFadeStep step = open_chatbox_and_advance(R4);
    R2 = step.fade.fade_params;
    R3 = step.fade.slot_offset;
    R4 = step.cursor;
    SET_FLAGS_NZ(R0 = step.succeeded);
    RETURN_TO_CALLER();
}

/* ── chatbox_80426D4 ── */
u32 grant_programs_from_table(u32 r9, u32 r11, u32 r12);

enum {
    SCRIPT_WORD_BYTES = 2, /* size of the script word this step skips */
    SCRIPT_STEP_SUCCESS = 1
};

/* Grant NaviCust programs to the player, skip the next script word and report success. */
ChatboxStep_chatbox_80426D4 chatbox_grant_then_step(u32 script_cursor, u32 chatbox_state, u32 carried_value,
                                                    u32 carried_scratch) {
    ChatboxStep_chatbox_80426D4 step;
    grant_programs_from_table(chatbox_state, carried_value, carried_scratch);
    step.next_cursor = script_cursor + SCRIPT_WORD_BYTES;
    step.status = SCRIPT_STEP_SUCCESS;
    return step;
}

/* chatbox_80426D4: 080426D4-080426E0 THUMB, bn6f chatbox.s:6313 */
Next chatbox_80426D4(void) {
    u32 cursor = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChatboxStep_chatbox_80426D4 step = chatbox_grant_then_step(cursor, R9, R11, R12);
    R0 = step.status;
    R4 = step.next_cursor, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_setFlag0x1000AndAdvanceStep_80426E0 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

/* Constants of the chatbox step handler. */
enum {
    CHATBOX_STEP_FLAG = 0x1000, /* chatbox flag word bit raised by this step */
    CHATBOX_STEP_ADVANCE = 2    /* amount the step pointer moves forward */
};

/* Raises the step flag in the chatbox's flag word, then returns the step
 * advanced by CHATBOX_STEP_ADVANCE. */
u32 chatbox_set_flag_and_advance(u32 step, Chatbox *chatbox) {
    chatbox_set_flags(CHATBOX_STEP_FLAG, chatbox);
    return step + CHATBOX_STEP_ADVANCE;
}

/* step = current step, chatbox = the chatbox state
 * -> returns 1 (continue) and the advanced step */
Next chatbox_setFlag0x1000AndAdvanceStep_80426E0(void) {
    R4 = chatbox_set_flag_and_advance(R4, G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80426F4 ── */
NaviStatsLookup navi_stats_lookup_GetNaviStatsByte(u32 record_flag, u32 field_offset);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    SCRIPT_CHOICE_NAVI_STAT = 0x22, /* navi stat that picks which script of the entry to play */
    SCRIPT_OFFSET_STAT_SET = 2,     /* script ID used when the stat is 1 */
    SCRIPT_OFFSET_STAT_OTHER = 3,   /* script ID used otherwise */
    SCRIPT_ID_NONE = 0xFF,          /* empty slot: no script to start */
    SCRIPT_ENTRY_SIZE_chatbox_80426F4 = 4
};

/* Starts the chatbox text script named by the table entry at `cursor`.
 * A navi stat picks which of the entry's two script IDs is used. If that ID is
 * empty, the entry is skipped by advancing the cursor past it. */
ChatboxScriptState open_chatbox_script(const u8 *cursor, Chatbox *chatbox) {
    ChatboxScriptState state;
    NaviStatsLookup lookup = navi_stats_lookup_GetNaviStatsByte(0, SCRIPT_CHOICE_NAVI_STAT);
    u32 script_offset = (lookup.value == 1) ? SCRIPT_OFFSET_STAT_SET : SCRIPT_OFFSET_STAT_OTHER;
    u32 script_id = cursor[script_offset];

    state.script_offset = script_offset;
    state.stats_record = lookup.record;

    if (script_id != SCRIPT_ID_NONE) {
        u32 config_value;
        state.next_cursor = (uintptr_t)chatbox_config(chatbox, script_id, &config_value);
        state.started = true;
        state.skip_carry = false;
        state.skip_overflow = false;
    } else {
        /* Empty slot: step past this entry. */
        u32 address = (uintptr_t)cursor;
        u32 next_address = address + SCRIPT_ENTRY_SIZE_chatbox_80426F4;

        state.next_cursor = next_address;
        state.started = false;
        state.skip_carry = next_address < address;
        state.skip_overflow = ((~(address ^ SCRIPT_ENTRY_SIZE_chatbox_80426F4) & (address ^ next_address)) >> 31) != 0;
    }
    return state;
}

/* chatbox_80426F4(r4 = table cursor, r5 = chatbox) -> r0 = 1, always */
Next chatbox_80426F4(void) {
    ChatboxScriptState s = open_chatbox_script(G(u8, R4), G(Chatbox, R5));
    R2 = s.script_offset;
    R3 = (u32)(uintptr_t)s.stats_record;
    R4 = s.next_cursor;
    SET_FLAGS_NZ(R0 = 1);
    cpu.c = s.skip_carry | (s.started & CARRY_FLAG()), cpu.v = s.skip_overflow | (s.started & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chatbox_804271C ── */
/* Queue one chat-box slot. Each call sets the request flag. If fewer than four slots are
 * in use, it claims the next slot and stores its graphics state, text byte and tile buffer
 * offset. */
enum {
    CHATBOX_MAX_SLOTS = 4,
    CHATBOX_COMMAND_SIZE_chatbox_804271C = 3 /* bytes of the script command that are skipped */
};

/* The chat box's slot queue: layout as this function uses it. */
typedef struct {
    u8 pad_000[0x1D4];
    u16 Requested; /* set to 1 on every call */
    u16 SlotCount; /* slots in use */
    u32 SlotTileBufferOffset[CHATBOX_MAX_SLOTS];
    u8 SlotGfxLoadState[CHATBOX_MAX_SLOTS];
    u8 SlotTextByte[CHATBOX_MAX_SLOTS]; /* byte 2 of the script command */
} ChatboxSlotQueue;

ChatboxQueueResult_chatbox_804271C queue_chatbox_slot(Rec_queue_chatbox_slot_request_ptr *command, Chatbox *chatbox,
                                                      u32 previous_tile_offset) {
    ChatboxSlotQueue *queue = (ChatboxSlotQueue *)chatbox;
    ChatboxQueueResult_chatbox_804271C out;
    u32 count;
    u32 slot;

    queue->Requested = 1;
    count = queue->SlotCount + 1;

    /* Results that hold on every path. */
    out.result = 1;
    out.table_address = A_off_804275C;
    out.tile_offset = previous_tile_offset; /* unchanged when the queue is full */
    out.next_command = (uintptr_t)command + CHATBOX_COMMAND_SIZE_chatbox_804271C;
    out.queue_offset = (u8 *)&queue->SlotCount - (u8 *)queue; /* stays when the queue is full */

    if (count > CHATBOX_MAX_SLOTS) {
        return out;
    }

    /* Claim the next slot. The slot index is the count before this call. */
    queue->SlotCount = count;
    slot = count - 1;
    queue->SlotGfxLoadState[slot] = chatbox->PrintLine;
    queue->SlotTextByte[slot] = command->unk_02;

    out.queue_offset = (u8 *)&queue->SlotTileBufferOffset[slot] - (u8 *)queue;
    out.tile_offset = chatbox->TileBufferOffset;
    queue->SlotTileBufferOffset[slot] = out.tile_offset;
    return out;
}

/* chatbox_804271C: 0804271C-08042770 THUMB, bn6f chatbox.s:6368
 * inputs: r4 r5 lr; outputs: nz c v r0 r1 r2 r3 r4 */
Next chatbox_804271C(void) {
    ChatboxQueueResult_chatbox_804271C out =
        queue_chatbox_slot(G(Rec_queue_chatbox_slot_request_ptr, R4), G(Chatbox, R5), R3);
    R0 = out.result, R1 = out.table_address, R2 = out.queue_offset, R3 = out.tile_offset, R4 = out.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_sprite_8042770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_chatbox_sprite_8042770(u32 flags2, u32 category, u32 index,
                                                                    ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_chatbox_sprite_8042770(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_chatbox_sprite_8042770(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_chatbox_sprite_8042770 call_sprite_update(ObjectHeader *r5) {
    SpriteUpdateResult result = sprite_update_frame(r5);
    return (call_sprite_update_result_chatbox_sprite_8042770){result.palette_row, result.palette_record,
                                                              result.last_sub_frame};
}

enum {
    CHATBOX_SPRITE_LOAD_FLAGS = 0x80, /* flags argument of sprite_load */
    CHATBOX_SPRITE_CATEGORY = 0x18,   /* sprite category of the PET navi sprites */
    CHATBOX_SPRITE_ANIMATION = 0      /* idle animation */
};

/* Records the PET navi named by the entry, then loads that navi's sprite onto the
 * overworld player object and starts its idle animation. */
ChatboxSpriteResult init_chatbox_sprite(Rec_init_chatbox_sprite_entry_ptr *entry) {
    u8 navi_index = entry->unk_02;

    /* Record the selected PET navi in the game state. */
    eToolkit.GameStatePtr->CurPETNavi = navi_index;

    /* Look up the sprite for this PET navi. */
    u8 sprite_index = dword_80427B0[navi_index];

    /* Load the sprite onto the overworld player object, then set it up. */
    ObjectHeader *object = call_sprite_load_chatbox_sprite_8042770(CHATBOX_SPRITE_LOAD_FLAGS, CHATBOX_SPRITE_CATEGORY,
                                                                   sprite_index, (ObjectHeader *)&eOWPlayerObject);
    call_sprite_setAnimation_chatbox_sprite_8042770(CHATBOX_SPRITE_ANIMATION, object);
    call_sprite_noShadow(object);
    call_sprite_loadAnimationData_chatbox_sprite_8042770(object);

    ChatboxSpriteResult result = {call_sprite_update(object), entry + 1};
    return result;
}

/* chatbox_sprite_8042770(r4 = entry pointer, r5 = preserved, r10 = toolkit) -> r0 = 1, r1..r4 */
Next chatbox_sprite_8042770(void) {
    /* Read the entry values first: the sprite calls overwrite r4 and r5. */
    u32 entry_r4 = R4, entry_r5 = R5;
    ChatboxSpriteResult res = init_chatbox_sprite(G(Rec_init_chatbox_sprite_entry_ptr, entry_r4));

    R1 = res.update.scratch_a, R2 = res.update.scratch_b, R3 = res.update.scratch_c,
    R4 = (u32)(uintptr_t)res.next_entry, R5 = entry_r5;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80427B4 ── */
/* chatbox_80427B4 (0x080427B4): add a table-derived step (plus one) to the
 * request BBS point count, capped at 0x4B, and skip past the 2-byte chatbox
 * script command. */

#define REQ_BBS_POINTS_MAX 0x4B

enum {
    REQ_BBS_SCRIPT_CMD_SIZE = 2 /* bytes the script pointer advances */
};

ChatboxAdvanceResult chatbox_advance_chatbox_80427B4(u32 script) {
    u32 step_index = eReqBBSGui.SelectedRequestId;
    u32 step = byte_813F380[step_index] + 1;
    u32 old_points = eReqBBSGui.NumPoints;
    u32 new_points = step + old_points;

    if (new_points > REQ_BBS_POINTS_MAX) {
        new_points = REQ_BBS_POINTS_MAX;
    }
    eReqBBSGui.NumPoints = new_points;

    ChatboxAdvanceResult result = {1, __builtin_offsetof(__typeof__(eReqBBSGui), NumPoints), old_points,
                                   script + REQ_BBS_SCRIPT_CMD_SIZE};
    return result;
}

/* chatbox_80427B4(r4 = r4, lr = return) -> r0, r2, r3, r4 */
Next chatbox_80427B4(void) {
    ChatboxAdvanceResult res = chatbox_advance_chatbox_80427B4(R4);
    R0 = res.keep_going;
    R2 = res.points_field_offset;
    R3 = res.old_points;
    R4 = res.next_script;
    RETURN_TO_CALLER();
}

/* ── chatbox_80427E4 ── */
/* Chatbox step: reads the pending request index, maps it through the lookup table,
 * stores (lookup + 1) in the chatbox text parameter, and advances the text cursor. */

/* Bytes the text cursor advances per step. */
enum { TEXT_CURSOR_STEP_BYTES = 2 };

ChatboxStepResult chatbox_step_chatbox_80427E4(Chatbox *chatbox, u32 text_pos) {
    ChatboxStepResult result;

    /* Read the pending request index from the BBS GUI request block, then map it through the table. */
    u8 req_index = eReqBBSGui.SelectedRequestId;
    u8 mapped = byte_813F380[req_index];

    /* Store the mapped value plus one into the chatbox text parameter. */
    chatbox->TextParam1 = mapped + 1;

    result.success = 1;
    result.store_offset = offsetof(Chatbox, TextParam1);
    result.next_text_pos = text_pos + TEXT_CURSOR_STEP_BYTES;
    return result;
}

/* Adapter: the chatbox and text position come from the guest registers; the results go back to them. */
Next chatbox_80427E4(void) {
    ChatboxStepResult res = chatbox_step_chatbox_80427E4(G(Chatbox, R5), R4);
    R0 = res.success;
    R2 = res.store_offset;
    R4 = res.next_text_pos;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042804 ── */
u32 mark_bbs_request_read(u32 flagIndex, const u32 *textTable);

/* Bytes the text cursor moves forward after the request is marked. */
enum { BBS_CURSOR_ENTRY_BYTES = 2 };

/* chatbox_8042804: 08042804-08042820 THUMB, bn6f chatbox.s:6333
 * Marks the BBS request currently selected in the request GUI as read,
 * then steps the chatbox text cursor forward by one entry. */
Chatbox8042804Result chatbox_mark_bbs_request(u32 cursor) {
    u32 eventFlag = mark_bbs_request_read(eReqBBSGui.SelectedRequestId, reqBBS_textualPointers);

    return (Chatbox8042804Result){eventFlag, cursor + BBS_CURSOR_ENTRY_BYTES};
}

/* chatbox_8042804(r4 = text cursor) -> r0 = 1, r3 = event flag result, r4 = advanced cursor */
Next chatbox_8042804(void) {
    Chatbox8042804Result result = chatbox_mark_bbs_request(R4);
    R3 = result.eventFlag;
    R4 = result.cursor;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepUpdateAndContinue_8042820 ── */
struct TileLookupResult tile_lookup(u32 prev_stride);

enum {
    TEXT_COMMAND_BYTES = 2 /* how far this step moves the text script cursor */
};

/* Chatbox text script step: look up the scenario data of the tile the overworld
 * player is standing on, keep it as the chatbox's first text parameter, and
 * move the script cursor past this command. */
ChatboxTileStepResult store_tile_text_param(Chatbox *chatbox, u32 scriptCursor, u32 prevStride) {
    struct TileLookupResult tile = tile_lookup(prevStride);

    chatbox->TextParam1 = tile.value;

    return (ChatboxTileStepResult){scriptCursor + TEXT_COMMAND_BYTES, tile.stride};
}

/* The same step on the main chatbox, with the script cursor counted from zero:
 * returns how far the command moves it. */
u32 chatbox_step(void) {
    return store_tile_text_param(&eChatbox, 0, 0).scriptCursor;
}

Next chatbox_stepUpdateAndContinue_8042820(void) {
    ChatboxTileStepResult step = store_tile_text_param(G(Chatbox, R5), R4, R2);
    R2 = step.lookupStride;
    R4 = step.scriptCursor;
    R0 = 1; /* continue running the text script */
    RETURN_TO_CALLER();
}

/* ── chatbox_F7_move ── */
ChoiceCursorResult chatbox_set_choice_cursor_geometry(const u8 *command, Chatbox *chatbox, const u32 *sizeTable);
u32 advance_read_pointer(u32 ptr);
ChatboxInitResult chatbox_init_from_script_entry(const u8 *scriptEntry, Chatbox *chatbox);
u32 skip_script_bytes(u32 position);
u32 copy_cursor_entry(const u8 *entry, Chatbox *chatbox);
CopyStep copy_record_bytes(u32 record_addr, Chatbox *record, CollisionData *target);
ChatboxBounds place_chatbox_cursors(Rec_place_chatbox_cursors_entry *entry, Chatbox *chatbox);
ChatboxPlaceText chatbox_place_text(const Rec_chatbox_place_text_scriptPtr *scriptPtr, Chatbox *chatbox);
struct chatbox_center_text_result chatbox_center_text_x(const Rec_chatbox_center_text_x_text_script_ptr *command,
                                                        Chatbox *chatbox);
ChatboxStep advance_chatbox_text(const u8 *script, Chatbox *chatbox);

/* Sub-commands of the chatbox script command 0xF7, selected by its second byte. */
enum {
    F7_SET_CHOICE_CURSOR_GEOMETRY = 0,
    F7_SKIP_COMMAND = 1,
    F7_INIT_FROM_ENTRY = 2,
    F7_SKIP_COMMAND_ALT = 3,
    F7_COPY_CURSOR_ENTRY = 4,
    F7_COPY_RECORD_PAIR = 5,
    F7_SET_CENTERED_BOUNDS = 6,
    F7_PLACE_CENTERED_TEXT = 7,
    F7_CENTER_TEXT_X = 8,
    F7_ADD_HALF_REMAINDER_OFFSET = 9,

    PLACE_TEXT_COMMAND_BYTES = 3
};

/* What a 0xF7 sub-command hands back to the script interpreter. */
typedef struct {
    u32 status;
    u32 detail;      /* second value left by some sub-commands */
    u32 position;    /* third value left by some sub-commands */
    u32 nextCommand; /* script address after the command */
    u32 halfWidth;   /* set only by the half-remainder offset sub-command */
} ChatboxF7Result;

/* Runs the 0xF7 sub-command at `script` on the chatbox. Values a sub-command
 * does not produce are returned as they were passed in. */
static ChatboxF7Result chatbox_F7_dispatch(const u8 *script, Chatbox *chatbox, const u32 *cursorSizeTable, u32 detail,
                                           u32 position, u32 halfWidth) {
    u32 scriptAddress = (uintptr_t)script;
    ChatboxF7Result result = {0, detail, position, scriptAddress, halfWidth};

    switch (script[1]) {
    case F7_SET_CHOICE_CURSOR_GEOMETRY: {
        ChoiceCursorResult cursor = chatbox_set_choice_cursor_geometry(script, chatbox, cursorSizeTable);
        result.status = cursor.continueScript;
        result.detail = cursor.height;
        result.position = cursor.entryOffset;
        result.nextCommand = scriptAddress + cursor.commandLength;
        break;
    }
    case F7_SKIP_COMMAND:
        result.nextCommand = advance_read_pointer(scriptAddress);
        result.status = 1;
        break;
    case F7_INIT_FROM_ENTRY: {
        ChatboxInitResult init = chatbox_init_from_script_entry(script, chatbox);
        result.status = init.status;
        result.detail = init.columnOffset;
        result.position = init.cursorColumn;
        result.nextCommand = scriptAddress + init.entrySize;
        break;
    }
    case F7_SKIP_COMMAND_ALT:
        result.nextCommand = skip_script_bytes(scriptAddress);
        result.status = 1;
        break;
    case F7_COPY_CURSOR_ENTRY:
        result.nextCommand = scriptAddress + copy_cursor_entry(script, chatbox);
        result.status = 1;
        break;
    case F7_COPY_RECORD_PAIR: {
        CopyStep step = copy_record_bytes(scriptAddress, (Chatbox *)script, (CollisionData *)chatbox);
        result.status = step.result;
        result.nextCommand = step.cursor;
        break;
    }
    case F7_SET_CENTERED_BOUNDS: {
        ChatboxBounds bounds = place_chatbox_cursors((Rec_place_chatbox_cursors_entry *)script, chatbox);
        result.status = 1;
        result.detail = bounds.bottom;
        result.nextCommand = (uintptr_t)bounds.nextEntry;
        break;
    }
    case F7_PLACE_CENTERED_TEXT: {
        ChatboxPlaceText placed = chatbox_place_text((const Rec_chatbox_place_text_scriptPtr *)script, chatbox);
        result.status = placed.result;
        result.detail = placed.alignedOffset;
        result.position = placed.nextCharX;
        result.nextCommand = scriptAddress + PLACE_TEXT_COMMAND_BYTES;
        break;
    }
    case F7_CENTER_TEXT_X: {
        struct chatbox_center_text_result centered =
            chatbox_center_text_x((const Rec_chatbox_center_text_x_text_script_ptr *)script, chatbox);
        result.status = centered.handled;
        result.detail = centered.entry_step;
        result.position = centered.x;
        result.nextCommand = (uintptr_t)centered.next_command;
        break;
    }
    case F7_ADD_HALF_REMAINDER_OFFSET: {
        ChatboxStep step = advance_chatbox_text(script, chatbox);
        result.status = 1;
        result.detail = step.accum_step;
        result.position = step.char_slot;
        result.nextCommand = scriptAddress + step.consumed_bytes;
        result.halfWidth = step.half_width;
        break;
    }
    default: /* past the end of the sub-command table: not used by any script */
        break;
    }
    return result;
}

/* chatbox_F7_move (08042830): runs the sub-command of script command 0xF7. */
Next chatbox_F7_move(void) {
    ChatboxF7Result out = chatbox_F7_dispatch(G(const u8, R4), G(Chatbox, R5), G(const u32, A_off_80428A0), R2, R3, R8);
    R0 = out.status;
    R2 = out.detail;
    R3 = out.position;
    R4 = out.nextCommand;
    R8 = out.halfWidth;
    RETURN_TO_CALLER();
}

/* ── chatbox_setChoiceCursorGeometry ── */
/* Choice cursor size table in ROM: one entry of two words {width16, height16}
 * per cursor source. The adapter supplies the table. */
enum {
    SIZE_ENTRY_WORDS = 2,
    SIZE_ENTRY_WIDTH = 0,
    SIZE_ENTRY_HEIGHT = 1,
};

/* Byte positions of the arguments in the script command, and its total length. */
enum {
    CURSOR_CMD_BLOCK_X = 2,
    CURSOR_CMD_BLOCK_Y = 3,
    CURSOR_CMD_SOURCE = 4,
    CURSOR_CMD_LENGTH = 5,
};

/* The cursor sits this many tiles back from the far edge of the box. */
enum { CURSOR_INSET_TILES = 2 };

ChoiceCursorResult chatbox_set_choice_cursor_geometry(const u8 *command, Chatbox *chatbox, const u32 *sizeTable) {
    ChoiceCursorResult result;

    u32 source = command[CURSOR_CMD_SOURCE];
    chatbox->ChoiceCursorSource = source;

    u32 entryOffset = source << 3;

    u32 blockX = command[CURSOR_CMD_BLOCK_X];
    chatbox->WindowTileX = blockX;

    u32 width = sizeTable[source * SIZE_ENTRY_WORDS + SIZE_ENTRY_WIDTH];
    chatbox->WindowTileWidth = width;

    /* Cursor index is the tile position past the box, in 8px units. */
    u32 cursorIdx = (blockX + width - CURSOR_INSET_TILES) << 3;
    chatbox->IconX = cursorIdx;

    u32 blockY = command[CURSOR_CMD_BLOCK_Y];
    chatbox->WindowTileY = blockY;

    u32 height = sizeTable[source * SIZE_ENTRY_WORDS + SIZE_ENTRY_HEIGHT];
    chatbox->WindowTileHeight = height;

    /* The original stores this pixel Y position into the cursor X field. */
    u32 cursorY = (blockY + height - CURSOR_INSET_TILES) << 3;
    chatbox->CursorX = cursorY;

    result.continueScript = 1;
    result.height = height;
    result.entryOffset = entryOffset;
    result.commandLength = CURSOR_CMD_LENGTH;
    return result;
}

/* chatbox_setChoiceCursorGeometry: 0804286C-080428B8 THUMB */
Next chatbox_setChoiceCursorGeometry(void) {
    ChoiceCursorResult result =
        chatbox_set_choice_cursor_geometry(G(const u8, R4), G(Chatbox, R5), G(const u32, A_off_80428A0));
    R0 = result.continueScript;
    R2 = result.height;
    R3 = result.entryOffset;
    R4 += result.commandLength;
    RETURN_TO_CALLER();
}

/* ── chatbox_advanceR4By2Return1_80428B8 ── */
enum {
    SKIPPED_BYTES = 2 /* how far the read pointer moves past the skipped data */
};

/* Skip the read pointer over the next two bytes without reading them. */
u32 advance_read_pointer(u32 ptr) {
    return ptr + SKIPPED_BYTES;
}

/* chatbox_advanceR4By2Return1_80428B8(r4 = read pointer) -> r4 = pointer + 2, r0 = 1. */
Next chatbox_advanceR4By2Return1_80428B8(void) {
    u32 old_ptr = R4;
    R4 = advance_read_pointer(old_ptr);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_initFromScriptEntry_80428C0 ── */
/* Byte positions within a chatbox script entry, and the entry's total length. */
enum {
    SCRIPT_ENTRY_CHAR_IDX = 2,
    SCRIPT_ENTRY_CURSOR_ROW = 3,
    SCRIPT_ENTRY_CURSOR_COLUMN = 4,
    SCRIPT_ENTRY_SIZE_chatbox_initFromScriptEntry_80428C0 = 5
};

enum {
    CURSOR_IDX_BASE = 0xAF,  /* added to the character index to get the cursor index */
    CURSOR_COLUMN_WIDTH = 12 /* horizontal units per cursor column */
};

/* Copies the text-script fields from a script entry into the chatbox, computes the
 * cursor position and reports how far to advance the script. The status is always 1. */
ChatboxInitResult chatbox_init_from_script_entry(const u8 *scriptEntry, Chatbox *chatbox) {
    ChatboxInitResult result;

    u8 charIdx = scriptEntry[SCRIPT_ENTRY_CHAR_IDX];
    chatbox->TextScriptCharIdx = charIdx;

    u8 cursorIdx = charIdx + CURSOR_IDX_BASE;
    chatbox->IconX = cursorIdx;

    u8 cursorRow = scriptEntry[SCRIPT_ENTRY_CURSOR_ROW];
    chatbox->CursorY = cursorRow;

    u8 cursorColumn = scriptEntry[SCRIPT_ENTRY_CURSOR_COLUMN];
    u32 columnOffset = CURSOR_COLUMN_WIDTH * cursorColumn;
    u8 cursorX = cursorRow + columnOffset;
    chatbox->CursorX = cursorX;

    /* Re-read the stored character index, as the original does, and keep a copy. */
    u8 storedCharIdx = chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = storedCharIdx;

    result.status = 1;
    result.columnOffset = columnOffset;
    result.cursorColumn = cursorColumn;
    result.entrySize = SCRIPT_ENTRY_SIZE_chatbox_initFromScriptEntry_80428C0;
    return result;
}

/* chatbox_initFromScriptEntry_80428C0(r4 = script entry, r5 = chatbox) -> r0, r2, r3, r4 */
Next chatbox_initFromScriptEntry_80428C0(void) {
    ChatboxInitResult res = chatbox_init_from_script_entry(G(u8, R4), G(Chatbox, R5));
    R0 = res.status;
    R2 = res.columnOffset;
    R3 = res.cursorColumn;
    R4 += res.entrySize;
    RETURN_TO_CALLER();
}

/* ── chatbox_addR4By2Return1_80428E4 ── */
enum {
    SKIPPED_SCRIPT_BYTES = 2 /* bytes the chatbox steps over */
};

/* Skip two bytes at the chatbox's current position. */
u32 skip_script_bytes(u32 position) {
    return position + SKIPPED_SCRIPT_BYTES;
}

/* chatbox_addR4By2Return1_80428E4(r4 = pointer) -> r0 = 1, r4 = pointer + 2. */
Next chatbox_addR4By2Return1_80428E4(void) {
    u32 old_position = R4;
    R4 = skip_script_bytes(old_position);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyCursorEntryAndAdvance_80428EC ── */
enum { CURSOR_ENTRY_INDEX = 2, CURSOR_ENTRY_X = 3, CURSOR_ENTRY_SIZE = 4 };

/* Copy the cursor settings and return the script entry size. */
u32 copy_cursor_entry(const u8 *entry, Chatbox *chatbox) {
    chatbox->IconX = entry[CURSOR_ENTRY_INDEX];
    chatbox->CursorX = entry[CURSOR_ENTRY_X];
    return CURSOR_ENTRY_SIZE;
}

/* chatbox_copyCursorEntryAndAdvance_80428EC(r4 = entry, r5 = chatbox) -> r0 = 1, r4 = next entry */
Next chatbox_copyCursorEntryAndAdvance_80428EC(void) {
    R4 += copy_cursor_entry(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyRecordPairAndAdvance_80428FC ── */
/* Copies byte 2 and byte 3 of the source record into two fields of the
 * target structure, then advances the record cursor by 4.
 * Returns 1 (true) and the advanced cursor.
 * Field names are inferred: the record offsets take the chatbox names (the symbol
 * name is chatbox_*), and the target offsets take the collision-data PanelDamage names.
 * Neither struct is confirmed for these pointers.
 * WIDTH: the original stores each value as a full 32-bit word (ST32). The header
 * types PanelDamage2 and PanelDamage4 as u16, so a plain member store would write
 * only 16 bits and leave the upper half of each word unchanged. The stores below
 * therefore write through a u32 view of the same member address, which keeps the
 * 32-bit width. The header should type these fields as u32 once confirmed. */

/* Bytes of record data consumed by one copy step. */
enum { RECORD_PAIR_BYTES = 4 };

CopyStep copy_record_bytes(u32 record_addr, Chatbox *record, CollisionData *target) {
    CopyStep step;
    u32 first = record->CurrLine;          /* record byte 2 */
    *(u32 *)&target->PanelDamage2 = first; /* 32-bit store, as the original */
    u32 second = record->SubState;         /* record byte 3 */
    *(u32 *)&target->PanelDamage4 = second;
    step.result = 1;
    step.cursor = record_addr + RECORD_PAIR_BYTES; /* skip the 4 bytes just consumed */
    return step;
}

/* Entry point: reads the record cursor and target, writes back the result and the advanced cursor. */
Next chatbox_copyRecordPairAndAdvance_80428FC(void) {
    CopyStep step = copy_record_bytes(R4, G(Chatbox, R4), G(CollisionData, R5));
    R0 = step.result;
    R4 = step.cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_setCenteredBounds_8042910 ── */
enum {
    BOUNDS_SCREEN_WIDTH = 240,
    BOUNDS_SCREEN_HEIGHT = 160,
    BOUNDS_COLUMN_WIDTH = 11, /* pixels */
    BOUNDS_ROW_HEIGHT = 14    /* pixels */
};

/* What the placement hands back besides the four bytes stored in the chatbox. */

/* Centres one chatbox entry's area (given in columns and rows) on the screen and stores its
 * left, right, top and bottom edges as bytes in the chatbox. */
ChatboxBounds place_chatbox_cursors(Rec_place_chatbox_cursors_entry *entry, Chatbox *chatbox) {
    ChatboxBounds out;

    /* Horizontal edges. */
    u32 columnCount = entry->unk_02;
    u32 width = BOUNDS_COLUMN_WIDTH * columnCount;
    u32 left = (BOUNDS_SCREEN_WIDTH - width) >> 1;
    chatbox->TextScriptCharIdx = left;
    chatbox->IconX = left + width;

    /* Vertical edges. */
    u32 rowCount = entry->unk_03;
    u32 height = BOUNDS_ROW_HEIGHT * rowCount;
    u32 top = (BOUNDS_SCREEN_HEIGHT - height) >> 1;
    chatbox->CursorY = top;
    chatbox->CursorX = top + height;

    out.rowCount = rowCount;
    out.bottom = top + height;
    out.nextEntry = entry + 1;
    return out;
}

Next chatbox_setCenteredBounds_8042910(void) {
    ChatboxBounds out = place_chatbox_cursors(G(Rec_place_chatbox_cursors_entry, R4), G(Chatbox, R5));
    R2 = out.bottom;
    R4 = (u32)(uintptr_t)out.nextEntry;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_placeCenteredTextRun_804293C ── */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

enum {
    CHATBOX_FLAG_NARROW_TEXT = 2, /* chatbox flag bit: alternate, narrower text layout */
    TEXT_TILE_WIDTH = 11,         /* pixels per tile of a text run */
    TEXT_RUN_MARGIN = 16,         /* pixels added to the run width */
    TEXT_RIGHT_EDGE = 240,        /* right edge of the normal text area */
    TEXT_RIGHT_EDGE_NARROW = 176  /* right edge of the narrow text area */
};

/* Outputs of the chatbox "place next text run" script command. */

/* Text script command that horizontally places the next run of chatbox text.
 * scriptPtr points at the 3-byte command (byte 2 = run length in tiles).
 * Computes the centered start X and records it in the chatbox. */
ChatboxPlaceText chatbox_place_text(const Rec_chatbox_place_text_scriptPtr *scriptPtr, Chatbox *chatbox) {
    ChatboxPlaceText out;

    /* Pixel width of the run: a full tile width for all tiles but the last, plus the margin. */
    u32 width = TEXT_TILE_WIDTH * (scriptPtr->unk_02 - 1) + TEXT_RUN_MARGIN;

    u32 rightEdge =
        mask_chatbox_flags_3e(CHATBOX_FLAG_NARROW_TEXT, chatbox) != 0 ? TEXT_RIGHT_EDGE_NARROW : TEXT_RIGHT_EDGE;

    /* Centered start offset: half of the free space... */
    u32 startX = (rightEdge - width) >> 1;

    /* ...shifted back by the characters already printed on the current line
     * when the narrow layout flag is clear. */
    if (mask_chatbox_flags_3e(CHATBOX_FLAG_NARROW_TEXT, chatbox) == 0) {
        startX -= chatbox->TextScriptCharIdx;
    }

    u32 nextCharX = startX + chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = nextCharX;

    /* Drop the low bit of the start offset and scale it (a multiple of 8),
     * then advance the position the text renderer draws from next. */
    u32 alignedOffset = (startX >> 1) << 3;
    u32 nextDrawPos = chatbox->TextDrawBitPos + alignedOffset;
    chatbox->TextDrawBitPos = nextDrawPos;

    out.result = 1;
    out.nextDrawPos = nextDrawPos;
    out.alignedOffset = alignedOffset;
    out.nextCharX = nextCharX;
    return out;
}

Next chatbox_placeCenteredTextRun_804293C(void) {
    ChatboxPlaceText out = chatbox_place_text(G(Rec_chatbox_place_text_scriptPtr, R4), G(Chatbox, R5));
    R0 = out.result;
    R2 = out.alignedOffset;
    R3 = out.nextCharX;
    R4 += 3;
    RETURN_TO_CALLER();
}

/* ── chatbox_centerTextX ── */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

enum {
    CHATBOX_FLAG_NARROW_TEXT_chatbox_centerTextX = 2, /* chatbox flag bit: text uses the reduced width */
    FULL_TEXT_WIDTH = 0xF0,                           /* in pixels */
    NARROW_TEXT_WIDTH = 0xB0,                         /* in pixels */
    GLYPH_WIDTH = 11,                                 /* in pixels, per character */
    TEXT_PADDING_chatbox_centerTextX = 8              /* in pixels, added to the text's width */
};

/* Center a line of text in the chatbox: take half of the width left over beside
 * the text (full or narrow width, by chatbox flag), store the x position and
 * move the chatbox's entry pointer on by 4 bytes per unit of offset. */
struct chatbox_center_text_result chatbox_center_text_x(const Rec_chatbox_center_text_x_text_script_ptr *command,
                                                        Chatbox *chatbox) {
    /* the command's third byte is the number of characters to center */
    u32 text_width = GLYPH_WIDTH * command->unk_02 + TEXT_PADDING_chatbox_centerTextX;

    u32 box_width = FULL_TEXT_WIDTH;
    if (mask_chatbox_flags_3e(CHATBOX_FLAG_NARROW_TEXT_chatbox_centerTextX, chatbox) != 0) {
        box_width = NARROW_TEXT_WIDTH;
    }

    u32 offset = (box_width - text_width) >> 1;

    /* without the narrow flag, the current character index is taken off the offset */
    if (mask_chatbox_flags_3e(CHATBOX_FLAG_NARROW_TEXT_chatbox_centerTextX, chatbox) == 0) {
        offset -= chatbox->TextScriptCharIdx;
    }

    u32 x = offset + chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = x;

    u32 entry_step = offset << 2;
    chatbox->TextDrawBitPos += entry_step;

    struct chatbox_center_text_result result;
    result.handled = 1;
    result.entry_step = entry_step;
    result.x = x;
    result.next_command = command + 1;
    return result;
}

/* chatbox_centerTextX(r4 = text script command, r5 = chatbox)
 * -> r0 = 1, r2 = entry pointer step, r3 = x position, r4 = next command */
Next chatbox_centerTextX(void) {
    struct chatbox_center_text_result res =
        chatbox_center_text_x(G(Rec_chatbox_center_text_x_text_script_ptr, R4), G(Chatbox, R5));
    R0 = res.handled;
    R2 = res.entry_step;
    R3 = res.x;
    R4 = (u32)(uintptr_t)res.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_addHalfRemainderOffset_80429D8 ── */
/* Script command read by the text-advance step: a 3-byte header whose last byte
 * is the column count. */
enum { SCRIPT_COLUMNS_INDEX = 2, SCRIPT_HEADER_SIZE = 3 };

/* Horizontal layout of the chatbox line, in pixels. */
enum { TEXT_AREA_WIDTH = 0xAC, COLUMN_WIDTH = 11, TEXT_PADDING = 16 };

/* Results of one chatbox text-advance step. */

/* Advances the chatbox text cursor for one script command.
 * The width left after the columns and padding is halved; the new char slot is
 * stored, and the chatbox accumulator grows by 8 * (half width / 2). */
ChatboxStep advance_chatbox_text(const u8 *script, Chatbox *chatbox) {
    u32 extra_columns = script[SCRIPT_COLUMNS_INDEX] - 1;
    u32 used_width = COLUMN_WIDTH * extra_columns + TEXT_PADDING;
    u32 half_width = (TEXT_AREA_WIDTH - used_width) >> 1;

    u32 char_slot = half_width + chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = char_slot;

    u32 accum_step = (half_width >> 1) << 3; /* 8-byte aligned slots */
    chatbox->TextDrawBitPos += accum_step;

    ChatboxStep step = {half_width, accum_step, char_slot, SCRIPT_HEADER_SIZE};
    return step;
}

/* chatbox_addHalfRemainderOffset_80429D8(r4 = script pointer, r5 = chatbox) -> r0 = 1, r2, r3, r4, r8.
 * r6/r7 are pushed and popped by the original, so they are left untouched. */
Next chatbox_addHalfRemainderOffset_80429D8(void) {
    ChatboxStep step = advance_chatbox_text(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = step.accum_step;
    R3 = step.char_slot;
    R4 += step.consumed_bytes;
    R8 = step.half_width;
    RETURN_TO_CALLER();
}

/* ── chatbox_formatBcdNumber_8042A14 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_to_bcd(u32 value, u32 buf) {
    return bcd_convert_memory_bcdConvert(value, buf, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_hex_digit_count(u32 bcd) {
    return count_hex_digits_countHexDigits_8000C5C(bcd);
}

enum {
    NUMBER_WIDTH_MASK = 0xF,      /* format flags: minimum field width */
    NUMBER_PAD_WITH_SPACE = 0x40, /* format flags: pad with glyph 1 instead of glyph 0 */
    NUMBER_RIGHT_ALIGN = 0x80,    /* format flags: pad before the digits */
    BCD_DIGIT_MASK = 0xF,
    BCD_DIGIT_BITS = 4,
    NUMBER_END_GLYPH = 0xE6 /* closes the glyph string, followed by two zero bytes */
};

/* Format a number into a chatbox glyph string.
 *   value  - integer to display
 *   flags  - minimum field width (0 = natural digit count), fill glyph and alignment
 *   buf    - address the glyphs are written to
 * Also hands back the padding count left over, the fill glyph and the BCD value. */
void format_chatbox_number(u32 value, u32 flags, u8 *buf, u32 *out_padding, u32 *out_fill, u32 *out_bcd) {
    u32 bcd = call_to_bcd(value, (uintptr_t)buf);
    u32 digits = call_hex_digit_count(bcd);

    u32 fill = (flags & NUMBER_PAD_WITH_SPACE) ? 1 : 0;

    u32 width = flags & NUMBER_WIDTH_MASK;
    if (width == 0) {
        width = digits;
    }

    /* Glyphs of padding needed; none when zero or negative */
    s32 pad = width - digits;

    /* Bit position of the most significant BCD digit */
    s32 shift = (digits - 1) << 2;

    /* The caller supplies the destination as a number, so it is converted here;
     * a pointer parameter needs the caller's type changed along with this one. */
    u8 *out = buf;

    if (!(flags & NUMBER_RIGHT_ALIGN)) {
        /* Left-aligned: digits from most to least significant, then the padding */
        do {
            u32 digit = (bcd >> shift) & BCD_DIGIT_MASK;
            *out++ = digit + 1; /* digit glyphs start at 1 */
            shift -= BCD_DIGIT_BITS;
        } while (shift >= 0);

        for (; pad > 0; pad--) {
            *out++ = fill;
        }
    } else {
        /* Right-aligned: the padding first, then the digits */
        for (; pad > 0; pad--) {
            *out++ = fill;
        }

        do {
            u32 digit = (bcd >> shift) & BCD_DIGIT_MASK;
            *out++ = digit + 1;
            shift -= BCD_DIGIT_BITS;
        } while (shift >= 0);
    }

    *out++ = NUMBER_END_GLYPH;
    *out++ = 0;
    *out = 0;

    *out_padding = pad;
    *out_fill = fill;
    *out_bcd = bcd;
}

/* chatbox_formatBcdNumber_8042A14(r0=value, r1=flags, r2=buffer) -> r3, r6, r7=0, r8; preserves r1,r4,r5 */
Next chatbox_formatBcdNumber_8042A14(void) {
    u32 padding, fill, bcd;
    format_chatbox_number(R0, R1, G(u8, R2), &padding, &fill, &bcd);
    R3 = padding;
    R6 = fill;
    R7 = 0;
    R8 = bcd;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042A9C ── */
u32 give_item_GiveItem(u32 item_id, u32 quantity);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
TakeItemResult take_item(u32 index, u32 amount);
u32 clear_key_item_slot_and_give(u32 item_index, u32 quantity);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_8042A9C(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

enum {
    CMD_GIVE_ITEM = 10,
    CMD_TAKE_ITEM = 11,
    CMD_GIVE_KEY_ITEM = 12,           /* every other subtype checks a key item */
    ITEM_FROM_TEXT_PARAM = 0xFF,      /* give the item named by the chatbox's text parameter */
    NO_SCRIPT_chatbox_8042A9C = 0xFF, /* close without applying a text script */
    DEFAULT_SOUND_PARAM = 0,          /* second argument of the sound request */
    ENTRY_TABLE_OFFSET = 4,           /* where the per-outcome script ids start in the command */
    ENTRY_COUNT = 3,
    CHECK_EQUAL = 0,
    CHECK_ABOVE = 1,
    CHECK_BELOW = 2
};

/* Item command of a chatbox script; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Subtype;
    u8 ItemIdx;
    u8 Amount;
    u8 EntryScripts[ENTRY_COUNT]; /* one script id per outcome */
} ItemCommand;

/* Result of running one chatbox script command. */
typedef struct {
    u32 handled;     /* always 1: command handled */
    u8 *next_script; /* script pointer to continue from */
} chatbox_cmd_result;

/* Finish a command. NO_SCRIPT_chatbox_8042A9C skips the whole command block;
 * any other byte is a chatbox config id to apply. */
static chatbox_cmd_result chatbox_finish(u8 script_id, ItemCommand *command, Chatbox *chatbox) {
    chatbox_cmd_result out;
    out.handled = 1;
    if (script_id == NO_SCRIPT_chatbox_8042A9C) {
        out.next_script = command->EntryScripts + ENTRY_COUNT;
    } else {
        u32 config_value;
        out.next_script = (u8 *)chatbox_config(chatbox, script_id, &config_value);
    }
    return out;
}

/* Run one chatbox script command: give an item, take an item, remove a key item and give it,
 * or check a key item and pick the script by comparison.
 * lookup_value and take_status are only written by the paths that produce them. */
static chatbox_cmd_result chatbox_run_command(ItemCommand *command, Chatbox *chatbox, u32 joypad, u32 context,
                                              u32 state, u32 data, u32 *lookup_value, u32 *take_status) {
    u8 subtype = command->Subtype;

    if (subtype == CMD_GIVE_ITEM) {
        u32 item_id = command->ItemIdx;
        if (item_id == ITEM_FROM_TEXT_PARAM) {
            item_id = chatbox->TextParam3;
        }

        u32 outcome = give_item_GiveItem(item_id, command->Amount);

        if (outcome != 1) { /* play the sound effect */
            play_sound_effect(SOUND_UNK_73, DEFAULT_SOUND_PARAM);
        }
        return chatbox_finish(command->EntryScripts[outcome], command, chatbox);
    }

    if (subtype == CMD_TAKE_ITEM) {
        TakeItemResult take = take_item(command->ItemIdx, command->Amount);
        *take_status = take.result;
        *lookup_value = take.keyItems;
        return chatbox_finish(command->EntryScripts[take.result], command, chatbox);
    }

    if (subtype == CMD_GIVE_KEY_ITEM) {
        u32 outcome = clear_key_item_slot_and_give(command->ItemIdx, command->Amount);
        chatbox_cmd_result out;
        if (outcome != 1) { /* play the sound effect */
            play_sound_effect(SOUND_UNK_73, DEFAULT_SOUND_PARAM);
        }
        out.handled = 1;
        out.next_script = command->EntryScripts; /* this command has no script table */
        return out;
    }

    {
        /* Check key item: pick the script for equal, above or below the target. */
        s32 owned = call_CheckKeyItem_chatbox_8042A9C(command->ItemIdx);
        s32 target = command->Amount;
        u32 choice = CHECK_EQUAL;
        if (owned != target) {
            choice = (owned > target) ? CHECK_ABOVE : CHECK_BELOW;
        }
        *lookup_value = ENTRY_TABLE_OFFSET + choice;
        return chatbox_finish(command->EntryScripts[choice], command, chatbox);
    }
}

/* chatbox_8042A9C: r4 = command block, r5 = chatbox state -> r0 = 1, r4 = next script */
Next chatbox_8042A9C(void) {
    u32 saved_r6 = R6;
    chatbox_cmd_result step = chatbox_run_command(G(ItemCommand, R4), G(Chatbox, R5), R7, R9, R11, R12, &R2, &R3);
    R0 = step.handled;
    R4 = (u32)(uintptr_t)step.next_script;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042B38 ── */
/* Script command: one-byte opcode, a little-endian zenny amount, then one text script id per outcome.
 * Layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Opcode;                   /* 0x02 onwards is the amount */
    Rec_read_u32_at_addr Amount; /* little-endian, unaligned */
    u8 NextScript[3];            /* indexed by the command's outcome; 0xFF: no script */
} ZennyScriptCommand;

enum {
    OPCODE_GIVE_ZENNY = 0x0E,
    OPCODE_TAKE_ZENNY = 0x0F,
    OPCODE_PROTECT_ZENNY = 0x10,

    NO_NEXT_SCRIPT = 0xFF,

    /* outcome of comparing the protected zenny with the command's amount */
    ZENNY_EQUAL = 0,
    ZENNY_MORE = 1,
    ZENNY_LESS = 2
};

/* Amount in a give command that means "give the amount in TextParam3 again". */
#define AMOUNT_FROM_TEXT_PARAM 0xFFFFFFFF

typedef struct {
    u32 handled;
    u32 leftover_a;          /* left by the amount decoding or the last callee; the caller sees it */
    u32 leftover_b;          /* likewise */
    const void *next_script; /* where the script stands after the command */
} ZennyCommandResult;

GiveZennyResult give_zenny(u32 amount, u32 kept1, u32 kept2, u32 kept3);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
TakeZennyResult take_zenny(u32 amount, u32 entry_zenny, u32 entry_state_address, u32 entry_status_copy);
void protect_zenny(u32 zenny);
u32 protected_zenny_or_zero(void);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Little-endian 32-bit value stored in four script bytes. */
static u32 read_amount(const Rec_read_u32_at_addr *bytes) {
    return bytes->unk_00 | (bytes->unk_01 << 8) | (bytes->unk_02 << 16) | (bytes->unk_03 << 24);
}

/* Shared tail of the give, take and compare commands. Without a next script, skip
 * the whole command. Otherwise start that script in the chatbox. */
static ZennyCommandResult finish_command(const ZennyScriptCommand *command, Chatbox *chatbox, u32 next_script_id,
                                         u32 leftover_a, u32 leftover_b) {
    ZennyCommandResult out;
    out.handled = 1;
    out.leftover_a = leftover_a;
    out.leftover_b = leftover_b;
    if (next_script_id == NO_NEXT_SCRIPT) {
        out.next_script = command + 1;
    } else {
        u32 unused_config_value;
        out.next_script = chatbox_config(chatbox, next_script_id, &unused_config_value);
    }
    return out;
}

/* Give zenny, then pick the next script by the status of the deposit. */
static ZennyCommandResult give_zenny_command(const ZennyScriptCommand *command, Chatbox *chatbox) {
    u32 amount = read_amount(&command->Amount);
    u32 byte2_bits = command->Amount.unk_02 << 16;
    u32 byte3_bits = command->Amount.unk_03 << 24;
    if (amount == AMOUNT_FROM_TEXT_PARAM) {
        amount = chatbox->TextParam3;
    }
    chatbox->TextParam3 = amount;

    GiveZennyResult give;
    give = give_zenny(amount, AMOUNT_FROM_TEXT_PARAM, byte2_bits, byte3_bits);
    play_sound_effect(SOUND_UNK_73, give.game_state_address);
    u32 next_script_id = command->NextScript[give.status];
    return finish_command(command, chatbox, next_script_id, give.game_state_address, give.deposit_status);
}

/* Take zenny, then pick the next script by whether it could be paid. */
static ZennyCommandResult take_zenny_command(const ZennyScriptCommand *command, Chatbox *chatbox) {
    u32 amount = read_amount(&command->Amount);
    u32 byte1_bits = command->Amount.unk_01 << 8;
    u32 byte2_bits = command->Amount.unk_02 << 16;
    u32 byte3_bits = command->Amount.unk_03 << 24;
    TakeZennyResult take = take_zenny(amount, byte1_bits, byte2_bits, byte3_bits);
    u32 next_script_id = command->NextScript[take.status];
    return finish_command(command, chatbox, next_script_id, take.game_state_address, take.status_copy);
}

/* Protect zenny and play the sound. No next script is read: the script stops
 * at the command's script id list. */
static ZennyCommandResult protect_zenny_command(const ZennyScriptCommand *command) {
    u32 amount = read_amount(&command->Amount);
    u32 byte2_bits = command->Amount.unk_02 << 16;
    u32 byte3_bits = command->Amount.unk_03 << 24;
    protect_zenny(amount);
    play_sound_effect(SOUND_UNK_73, byte2_bits);

    ZennyCommandResult out;
    out.handled = 1;
    out.leftover_a = byte2_bits;
    out.leftover_b = byte3_bits;
    out.next_script = command->NextScript;
    return out;
}

/* Any other opcode: compare the protected zenny amount (signed) with the command's
 * amount and pick the next script for equal, more or less. */
static ZennyCommandResult compare_zenny_command(const ZennyScriptCommand *command, Chatbox *chatbox) {
    u32 amount = read_amount(&command->Amount);
    u32 byte3_bits = command->Amount.unk_03 << 24;
    u32 balance = protected_zenny_or_zero();

    u32 outcome;
    if (balance == amount) {
        outcome = ZENNY_EQUAL;
    } else if ((s32)balance > (s32)amount) {
        outcome = ZENNY_MORE;
    } else {
        outcome = ZENNY_LESS;
    }

    u32 next_script_id = command->NextScript[outcome];
    return finish_command(command, chatbox, next_script_id, offsetof(ZennyScriptCommand, NextScript) + outcome,
                          byte3_bits);
}

static ZennyCommandResult run_chatbox_command(const ZennyScriptCommand *command, Chatbox *chatbox) {
    u32 opcode = command->Opcode;
    if (opcode == OPCODE_GIVE_ZENNY) {
        return give_zenny_command(command, chatbox);
    }
    if (opcode == OPCODE_TAKE_ZENNY) {
        return take_zenny_command(command, chatbox);
    }
    if (opcode == OPCODE_PROTECT_ZENNY) {
        return protect_zenny_command(command);
    }
    return compare_zenny_command(command, chatbox);
}

/* Thin adapter: r4 = script command, r5 = chatbox state, r0 = 1 on return. */
Next chatbox_8042B38(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ZennyCommandResult result = run_chatbox_command(G(ZennyScriptCommand, R4), G(Chatbox, R5));
    R0 = result.handled;
    R2 = result.leftover_a;
    R3 = result.leftover_b;
    R4 = (u32)(uintptr_t)result.next_script;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042C18 ── */
BugfragTaking take_bugfrags(u32 amount);

BugfragGrant grant_bugfrags(u32 amount, u32 previous_state_address, u32 previous_grant_status);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void sync_protected_bugfrags(u32 bugfrags);
BugfragsCheck get_protected_bugfrags(u32 arg1);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* chatbox_8042C18: 08042C18-08042CF8 THUMB, bn6f chatbox.s:6956.
 * Runs one BugFrags entry of a chatbox script: byte 1 selects the kind, bytes 2-5 hold a
 * little-endian operand, and the bytes after it name the script to run next. */

enum {
    FIRST_BUGFRAGS_COMMAND = 0x12, /* command byte of the "give" kind */
    KIND_GIVE = 0,
    KIND_TAKE = 1,
    KIND_SYNC = 2, /* any other kind compares */
    COMPARE_EQUAL = 0,
    COMPARE_GREATER = 1,
    COMPARE_LESS = 2,
    FOLLOW_UP_COUNT = 3, /* follow-up scripts in a full entry */
    NO_FOLLOW_UP_SCRIPT = 0xFF
};

#define OPERAND_USE_TEXT_PARAM 0xFFFFFFFF

/* layout as this function uses it: one BugFrags entry of a chatbox script */
typedef struct {
    u8 unk_00;
    u8 Command;
    u8 Operand0; /* lowest byte of the operand */
    u8 Operand1;
    u8 Operand2;
    u8 Operand3;          /* highest byte of the operand */
    u8 FollowUpScripts[]; /* script index for each outcome */
} BugfragsScriptEntry;

/* Runs the follow-up script chosen by the entry. NO_FOLLOW_UP_SCRIPT skips the whole entry instead.
 * Returns the new script position. */
static u32 finish_entry_chatbox_8042C18(BugfragsScriptEntry *entry, Chatbox *chatbox, u32 script_idx) {
    u32 unused;
    if (script_idx == NO_FOLLOW_UP_SCRIPT) {
        return (uintptr_t)&entry->FollowUpScripts[FOLLOW_UP_COUNT];
    }
    return (uintptr_t)chatbox_config(chatbox, script_idx, &unused);
}

/* Returns the script position after this entry. sound_param and top_byte receive the values
 * the step leaves behind for its caller; the calls made here may replace them. */
static u32 chatbox_step_chatbox_8042C18(BugfragsScriptEntry *entry, Chatbox *chatbox, u32 *sound_param, u32 *top_byte) {
    u32 kind = entry->Command - FIRST_BUGFRAGS_COMMAND;
    u32 operand = entry->Operand0 | (entry->Operand1 << 8) | (entry->Operand2 << 16) | (entry->Operand3 << 24);
    *sound_param = entry->Operand2 << 16;
    *top_byte = entry->Operand3 << 24;

    if (kind == KIND_GIVE) {
        /* Give BugFrags, either the operand or the number held by the chatbox. */
        if (operand == OPERAND_USE_TEXT_PARAM) {
            operand = chatbox->TextParam3;
        }
        chatbox->TextParam3 = operand;
        BugfragGrant bugfrag_grant = grant_bugfrags(operand, *sound_param, *top_byte);
        *top_byte = bugfrag_grant.grant_status;
        *sound_param = bugfrag_grant.game_state_address;
        u32 outcome = bugfrag_grant.outcome;
        play_sound_effect(SOUND_UNK_73, *sound_param);
        return finish_entry_chatbox_8042C18(entry, chatbox, entry->FollowUpScripts[outcome]);
    }

    if (kind == KIND_TAKE) {
        /* Take BugFrags. The result selects the follow-up script. */
        BugfragTaking taking = take_bugfrags(operand);
        if (taking.intact) {
            *sound_param = (uintptr_t)taking.gameState;
            *top_byte = taking.status;
        }
        return finish_entry_chatbox_8042C18(entry, chatbox, entry->FollowUpScripts[taking.status]);
    }

    if (kind == KIND_SYNC) {
        /* Sync the protected counters and play the sound. This entry has no follow-up bytes. */
        sync_protected_bugfrags(operand);
        play_sound_effect(SOUND_UNK_73, *sound_param);
        return (uintptr_t)entry->FollowUpScripts;
    }

    /* Compare the protected BugFrags with the operand and pick the matching follow-up script. */
    BugfragsCheck check = get_protected_bugfrags(entry->Operand1 << 8);
    u32 outcome;
    if (check.bugfrags == operand) {
        outcome = COMPARE_EQUAL;
    } else if ((s32)check.bugfrags > (s32)operand) {
        outcome = COMPARE_GREATER;
    } else {
        outcome = COMPARE_LESS;
    }
    *sound_param = offsetof(BugfragsScriptEntry, FollowUpScripts) + outcome;
    *top_byte = entry->Operand3 << 24;
    return finish_entry_chatbox_8042C18(entry, chatbox, entry->FollowUpScripts[outcome]);
}

Next chatbox_8042C18(void) {
    u32 chatbox = R5, saved_r6 = R6, saved_r7 = R7;
    R4 = chatbox_step_chatbox_8042C18(G(BugfragsScriptEntry, R4), G(Chatbox, R5), &R2, &R3);
    R0 = 1;
    R5 = chatbox;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_FE_numberinput ── */

/* Call a mode handler through its code address. The handler runs with
 * r0 = its address and r1 = mode * 4, the values the original's `bx r0` sees,
 * and with the flags left by `lsl r1, r1, #2`. r4 (the chatbox object) is
 * passed through unchanged. Its register results are left for the caller.
 * register form: a call through a code address has no generated wrapper. */
static void call_numberinput_handler(u32 handler, u32 mode_scaled) {
    R0 = handler;
    R1 = mode_scaled;
    SET_FLAGS_NZ(mode_scaled);
    GUEST_CALL_ADDR(handler);
}

/* Jump table A_jt_8042D0C holds one Thumb handler address per mode (4 bytes each).
 * Some entries are NULL; they are called unchanged, as the original does. */
static void dispatch_numberinput(Rec_dispatch_numberinput_chatbox *chatbox) {
    u32 mode = chatbox->unk_01;
    u32 mode_scaled = mode << 2;
    u32 handler = jt_8042D0C[mode_scaled / sizeof(*jt_8042D0C)];
    call_numberinput_handler(handler, mode_scaled);
}

/* chatbox_FE_numberinput(r4 = chatbox object): dispatch to the mode's handler, then return.
 * The handler's register results pass through unchanged. */
Next chatbox_FE_numberinput(void) {
    dispatch_numberinput(G(Rec_dispatch_numberinput_chatbox, R4));
    RETURN_TO_CALLER();
}

/* ── chatbox_clearByteAt4CByIndex_8042D58 ── */
enum {
    FLAG_RECORD_SIZE = 3 /* bytes in the record that names which byte to clear */
};

/* Clear the byte of the chatbox's TextParam1 area selected by the record's index, then
 * step past the record. Returns the address following it. */
static u32 clear_chatbox_entry_flag(Rec_clear_chatbox_entry_flag_entry *entry, Chatbox *chatbox) {
    u32 index = entry->unk_02;
    ((u8 *)&chatbox->TextParam1)[index] = 0;
    return (uintptr_t)entry + FLAG_RECORD_SIZE;
}

/* chatbox_clearByteAt4CByIndex_8042D58(r4 = entry, r5 = chatbox) -> r0 = 1, r4 advanced past the record */
Next chatbox_clearByteAt4CByIndex_8042D58(void) {
    R4 = clear_chatbox_entry_flag(G(Rec_clear_chatbox_entry_flag_entry, R4), G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042D68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8042D68(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

ChatboxCallerRegs clear_chatbox_rows(ChatboxCallerRegs saved);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_chatbox_8042D68(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_8042D68(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_chatbox_8042D68(u32 mask) {
    clear_eflags_bits(mask);
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_8042D68(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

enum {
    CHATBOX_PHASE_INPUT = 1,       /* CommandState while the box waits for input */
    CHATBOX_CURSOR_DONE = 8,       /* ChoiceCursorPos once Start was used */
    CHATBOX_EXIT_STATE_CLOSED = 4, /* exit state written when the box closes */
    CHATBOX_KEY_A = 0x1,           /* joypad button masks */
    CHATBOX_KEY_START = 0x8,
    CHATBOX_EFLAGS_LOW_BITS = 7,    /* event flag bits cleared before the selection is stored */
    CHATBOX_EFLAGS_CONFIRMED = 0x20 /* event flag set when A closes the box */
};

/* One frame of the chatbox script. `sound_param` is handed on as the second argument of the sound calls. */
static void chatbox_tick(Chatbox *chatbox, u32 sound_param) {
    call_chatbox_setflags_3e_chatbox_8042D68(FLAGS_3E_UNK_0001, chatbox);

    /* Blank the text buffer rows. The callee only hands the saved values back, and only the box matters here. */
    clear_chatbox_rows((ChatboxCallerRegs){.saved_f = chatbox});

    /* Wait for the timer to run out before reading any input. */
    u16 wait = chatbox->WaitTimer;
    if (wait != 0) {
        chatbox->WaitTimer = wait - 1;
        return;
    }

    /* First frame of the input phase: reset the cursor and show the input flags. */
    if (chatbox->CommandState != CHATBOX_PHASE_INPUT) {
        chatbox->ChoiceCursorPos = 0;
        chatbox->CommandState = CHATBOX_PHASE_INPUT;
        call_chatbox_setflags_3e_chatbox_8042D68(FLAGS_3E_UNK_0010, chatbox);
        return;
    }

    u16 keys = chatbox->JoypadPressed;

    if (keys & CHATBOX_KEY_A) {
        /* A confirms, but only after Start has already been used. */
        if (chatbox->ChoiceCursorPos != CHATBOX_CURSOR_DONE) {
            return;
        }
        call_PlaySoundEffect_chatbox_8042D68(chatbox->Unk_6E, sound_param);
        call_chatbox_clearFlags_3e_chatbox_8042D68(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
        call_chatbox_clear_eFlags2009F38_chatbox_8042D68(CHATBOX_EFLAGS_LOW_BITS);
        call_chatbox_set_eFlags2009F38_chatbox_8042D68(chatbox->ChoiceCursorPos);
        chatbox->CommandState = 0;
        chatbox->WaitTimer = 0;
        chatbox->PrintDelay = CHATBOX_EXIT_STATE_CLOSED;
        call_chatbox_set_eFlags2009F38_chatbox_8042D68(CHATBOX_EFLAGS_CONFIRMED);
        return;
    }

    /* Start plays the advance sound once and marks the cursor done. */
    if (!(keys & CHATBOX_KEY_START)) {
        return;
    }
    if (chatbox->ChoiceCursorPos == CHATBOX_CURSOR_DONE) {
        return;
    }
    call_PlaySoundEffect_chatbox_8042D68(chatbox->CursorSoundId, sound_param);
    chatbox->ChoiceCursorPos = CHATBOX_CURSOR_DONE;
}

/* chatbox_8042D68: no outputs; the original's return value 0 is not used. */
Next chatbox_8042D68(void) {
    chatbox_tick(G(Chatbox, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042EC8 ── */
enum {
    TEXT_PARAM_TARGET_TOTAL = 7 /* summed text parameter value that is reported to the caller */
};

/* Adds the two text parameters of the chatbox into TextParam1 (the original
 * also reads ParamC and TextParam4, but never uses them). Returns 1 when the
 * new total is exactly the target total, else 0. */
u32 chatbox_accumulate_text_params(Chatbox *chatbox) {
    u32 total = chatbox->TextParam1 + chatbox->TextParam2;
    chatbox->TextParam1 = total;
    return (total == TEXT_PARAM_TARGET_TOTAL) ? 1 : 0;
}

/* chatbox_8042EC8(r5 = chatbox) -> r0 */
Next chatbox_8042EC8(void) {
    R0 = chatbox_accumulate_text_params(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_entryMatchesBuffer_8042EE8 ── */
/* Compare one chatbox text-table entry against the bytes stored in the chatbox's TextParam1.
 * entry_index selects an 8-byte entry of the table at byte_8045CCC,
 * count is the number of bytes to compare (signed).
 * Returns 1 if all bytes match, 0 on the first difference.
 * Note: like the original, one byte is compared even when the count is <= 0. */
u32 chatbox_entry_matches(u32 entry_index, s32 count, const Chatbox *chatbox) {
    const u8 *entry = &byte_8045CCC[(entry_index << 3)];
    const u8 *buf = (const u8 *)&chatbox->TextParam1;
    u32 i = 0;

    do {
        if (entry[i] != buf[i]) {
            return 0;
        }
        i++;
    } while (--count > 0);

    return 1;
}

/* chatbox_entryMatchesBuffer_8042EE8(r0 = entry index, r1 = byte count, r5 = chatbox) -> r0 */
Next chatbox_entryMatchesBuffer_8042EE8(void) {
    R0 = chatbox_entry_matches(R0, (s32)R1, G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_8042F10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 remap_chatbox_word(u32 packed);
/* generated wrapper: chatbox_8042F34 calls its typed function remap_chatbox_word directly (C values, no guest registers) */
static inline u32 call_chatbox_8042F34(u32 packed) {
    return remap_chatbox_word(packed);
}

/* Result of scanning the chatbox text-id table (bn6f chatbox_8042F10). */

/* Look up the text id of a chatbox in the zero-terminated table at byte_8044264. */
ChatboxTableLookup lookup_chatbox_text_id(Rec_lookup_chatbox_text_id_chatbox *chatbox) {
    ChatboxTableLookup result;
    u32 text_id = call_chatbox_8042F34(chatbox->TextParam1);
    const u32 *entry = byte_8044264;
    u32 word = *entry;

    /* Walk the table until the 0 terminator or a matching id. */
    while (word != 0 && word != text_id) {
        entry += 1;
        word = *entry;
    }

    result.found = 1;
    if (word != 0 && word == text_id) {
        result.found = 0;
    }
    result.last = word;
    result.text_id = text_id;
    return result;
}

/* chatbox_8042F10: r5 = chatbox -> r0 = found flag, r1 = last table word, r3 = text id.
 * r2 is preserved by the original push/pop, so it is not written here. */
Next chatbox_8042F10(void) {
    ChatboxTableLookup lookup = lookup_chatbox_text_id(G(Rec_lookup_chatbox_text_id_chatbox, R5));
    R0 = lookup.found;
    R1 = lookup.last;
    R3 = lookup.text_id;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042F34 ── */
/* Chatbox glyph codes and the font tiles they are drawn with. */
enum {
    /* codes below this limit are in one run of font tiles */
    DIRECT_CODE_LIMIT = 0x5E,
    DIRECT_TILE_OFFSET = 0x2F,
    /* the remaining codes, apart from the special ones, move down by this much */
    UPPER_CODE_TILE_REBASE = 0x1D,

    /* codes with a font tile of their own */
    SPECIAL_CODE_A = 0x8F,
    SPECIAL_TILE_A = 0x2F,
    SPECIAL_CODE_B = 0x8A,
    SPECIAL_TILE_B = 0xA5,
    SPECIAL_CODE_C = 0x89,
    SPECIAL_TILE_C = 0x2E,
    SPECIAL_CODE_D = 0x79,
    SPECIAL_TILE_D = 0x2D,

    /* layout of a packed glyph word */
    GLYPH_BITS = 8,
    PACKED_WORD_BITS = 32
};

#define GLYPH_MASK 0xFFu

/* Maps one chatbox glyph code to the font tile index the game draws. */
static u32 map_chatbox_glyph(u32 code) {
    if (code < DIRECT_CODE_LIMIT) {
        return code + DIRECT_TILE_OFFSET;
    }
    if (code == SPECIAL_CODE_A) {
        return SPECIAL_TILE_A;
    }
    if (code == SPECIAL_CODE_B) {
        return SPECIAL_TILE_B;
    }
    if (code == SPECIAL_CODE_C) {
        return SPECIAL_TILE_C;
    }
    if (code == SPECIAL_CODE_D) {
        return SPECIAL_TILE_D;
    }
    return code - UPPER_CODE_TILE_REBASE;
}

/* Remaps each non-zero byte of a packed chatbox word, from the low byte up.
 * Stops at the first zero byte; the bytes after it stay as they are. */
u32 remap_chatbox_word(u32 packed) {
    u32 result = packed;
    u32 shift;

    for (shift = 0; shift < PACKED_WORD_BITS; shift += GLYPH_BITS) {
        u32 glyph = (result >> shift) & GLYPH_MASK;
        u32 mapped;

        if (glyph == 0) {
            break;
        }

        mapped = map_chatbox_glyph(glyph);
        result = (result & ~(GLYPH_MASK << shift)) | (mapped << shift);
    }
    return result;
}

/* chatbox_8042F34(r0 = packed glyph word) -> r0 */
Next chatbox_8042F34(void) {
    R0 = remap_chatbox_word(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042F84 ── */
/* Empty chatbox hook: the original does nothing but return. */
static void chatbox_noop(void) {
}

/* chatbox_8042F84() */
Next chatbox_8042F84(void) {
    chatbox_noop();
    RETURN_TO_CALLER();
}

/* ── sub_8042F88 ── */
enum {
    NIBBLE_BITS = 4,
    NIBBLE_MASK = 0xF,
    BYTE_BITS = 8,
    /* Bit positions of the first and last nibble of each 16-bit half. */
    HIGH_HALF_TOP_SHIFT = 28,
    HIGH_HALF_BOTTOM_SHIFT = 16,
    LOW_HALF_TOP_SHIFT = 12,
    LOW_HALF_BOTTOM_SHIFT = 0
};

/* Packs 4 nibbles of `value`, taken from bit `top_shift` down to `bottom_shift`
 * one nibble at a time, into consecutive bytes: the first nibble goes to the
 * lowest byte, the next to the byte above it, and so on. */
static u32 pack_nibbles(u32 value, s32 top_shift, s32 bottom_shift) {
    u32 packed = 0;
    s32 out_shift = 0;
    for (s32 shift = top_shift; shift >= bottom_shift; shift -= NIBBLE_BITS) {
        packed |= ((value >> shift) & NIBBLE_MASK) << out_shift;
        out_shift += BYTE_BITS;
    }
    return packed;
}

/* Splits a 32-bit value into two packed words for the chatbox:
 * one for the high 16 bits, then one for the low 16 bits.
 * Each word holds the 4 nibbles of its half, one per byte. */
static void write_chatbox_packed_words(u32 value) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam3 = pack_nibbles(value, HIGH_HALF_TOP_SHIFT, HIGH_HALF_BOTTOM_SHIFT);
    chatbox->TextParam4 = pack_nibbles(value, LOW_HALF_TOP_SHIFT, LOW_HALF_BOTTOM_SHIFT);
}

/* sub_8042F88(r0 = value, r10 = toolkit) -> no outputs */
Next sub_8042F88(void) {
    write_chatbox_packed_words(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_writeConstWordsAtR5Plus54_8042FC2 ── */
/* Two 32-bit words that the chatbox code stores into a record at
 * offsets 0x54 and 0x58. */
#define CHAT_TAG_WORD_LO 0x67625E6Fu
#define CHAT_TAG_WORD_HI 0x00687261u

/* Writes the chatbox tag pair into the record at base. */
static void write_chat_tag(Rec_write_chat_tag_base *base) {
    base->unk_54 = CHAT_TAG_WORD_LO;
    base->unk_58 = CHAT_TAG_WORD_HI;
}

/* chatbox_writeConstWordsAtR5Plus54_8042FC2(r5 = record base) -> no outputs; r0 is clobbered */
Next chatbox_writeConstWordsAtR5Plus54_8042FC2(void) {
    write_chat_tag(G(Rec_write_chat_tag_base, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_F9_storebyte ── */
SetCutsceneScriptVarResult chatbox_set_cutscene_state_byte(Rec_chatbox_set_cutscene_state_byte_script_ptr *script_ptr);
ChatboxStep_chatbox_8043008 chatbox_step_chatbox_8043008(Rec_chatbox_step_chatbox_8043008_record *record);

/* Which byte store the F9 opcode runs, from the byte after the opcode. */
enum { STORE_CUTSCENE_STATE_BYTE = 0, STORE_SCRIPT_VARIABLE = 1 };

typedef struct {
    u32 status;       /* 1 once a store handler has run */
    u32 script_vars;  /* table the cutscene byte was stored in, else unchanged */
    u32 next_command; /* script position after this command */
} ChatboxStoreByteResult;

/* Text script opcode F9: the byte after the opcode selects which byte-store
 * handler to run. */
static ChatboxStoreByteResult chatbox_dispatch_storebyte(u8 *script, u32 script_vars) {
    ChatboxStoreByteResult result = {0, script_vars, (uintptr_t)script};

    switch (script[1]) {
    case STORE_CUTSCENE_STATE_BYTE: {
        SetCutsceneScriptVarResult stored =
            chatbox_set_cutscene_state_byte((Rec_chatbox_set_cutscene_state_byte_script_ptr *)script);

        result.status = stored.status;
        result.script_vars = (uintptr_t)stored.scriptVars;
        result.next_command = (uintptr_t)stored.nextCommand;
        break;
    }
    case STORE_SCRIPT_VARIABLE: {
        ChatboxStep_chatbox_8043008 step =
            chatbox_step_chatbox_8043008((Rec_chatbox_step_chatbox_8043008_record *)script);

        result.status = 1;
        result.next_command = step.next_record;
        break;
    }
    default:
        break; /* the handler table has only these two entries */
    }
    return result;
}

/* chatbox_F9_storebyte: 08042FD8-08042FF4 THUMB
 * r4 = text script cursor. Returns to the caller in LR. */
Next chatbox_F9_storebyte(void) {
    ChatboxStoreByteResult result = chatbox_dispatch_storebyte(G(u8, R4), R2);
    R0 = result.status;
    R2 = result.script_vars;
    R4 = result.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_setCutsceneStateByte_8042FF4 ── */
/* CutsceneState, layout as this function uses it: the header has no member for the script variables. */
typedef struct {
    u8 pad_00[oCutsceneState_CutsceneScriptVars];
    u8 CutsceneScriptVars[];
} CutsceneScriptVarsView;

/* Store one script byte into the cutscene script-variable table.
 * The 4-byte script command holds the variable index in unk_02 and the value in unk_03. */

SetCutsceneScriptVarResult chatbox_set_cutscene_state_byte(Rec_chatbox_set_cutscene_state_byte_script_ptr *script_ptr) {
    CutsceneScriptVarsView *cutscene = (CutsceneScriptVarsView *)eToolkit.CutsceneStatePtr;
    u8 *script_vars = cutscene->CutsceneScriptVars;
    u8 index = script_ptr->unk_02;
    u8 value = script_ptr->unk_03;

    script_vars[index] = value;

    SetCutsceneScriptVarResult result;
    result.status = 1;
    result.scriptVars = script_vars;
    result.nextCommand = script_ptr + 1;
    return result;
}

/* chatbox_setCutsceneStateByte_8042FF4: inputs r4 (script pointer), r10 (toolkit);
 * outputs r0, r2, r4. The push/pop of lr is handled by RETURN_TO_CALLER(). */
Next chatbox_setCutsceneStateByte_8042FF4(void) {
    SetCutsceneScriptVarResult res =
        chatbox_set_cutscene_state_byte(G(Rec_chatbox_set_cutscene_state_byte_script_ptr, R4));
    R0 = res.status;
    R2 = (u32)(uintptr_t)res.scriptVars;
    R4 = (u32)(uintptr_t)res.nextCommand;
    RETURN_TO_CALLER();
}

/* ── chatbox_8043008 ── */
/* Result of one chatbox record step: the byte written and the advanced record
 * pointer. */

/* Reads one script record: its third byte selects a variable from the game's
 * pointer table, and its fourth byte is stored in that variable. The script
 * then moves on to the next record. */
ChatboxStep_chatbox_8043008 chatbox_step_chatbox_8043008(Rec_chatbox_step_chatbox_8043008_record *record) {
    u32 slot_index = record->unk_02;
    u8 *variable = off_8043C64[slot_index];
    u32 value = record->unk_03;

    *variable = value;

    ChatboxStep_chatbox_8043008 step;
    step.value = value;
    step.next_record = (uintptr_t)(record + 1);
    return step;
}

Next chatbox_8043008(void) {
    u32 record = R4;
    ChatboxStep_chatbox_8043008 step = chatbox_step_chatbox_8043008(G(Rec_chatbox_step_chatbox_8043008_record, record));
    R4 = step.next_record;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_FF_copytext ── */
ChatboxPushResult_chatbox_80430A0 push_text_script(Rec_chatbox_push_text_script_scriptPtr *scriptPtr, Chatbox *chatbox,
                                                   u8 *lastByteCopied);

enum {
    /* byte offsets into the two-entry handler table of the 0xFF text command */
    COPYTEXT_HANDLER_FIRST = 0,
    COPYTEXT_HANDLER_SECOND = 4,

    /* what the text copy handler leaves behind for the caller of this command */
    COPYTEXT_DONE = 1,
    COPYTEXT_WORD_SIZE = 4,
    COPYTEXT_CHATBOX_CURSOR_OFFSET = 0x64,
};

/* The 0xFF text script command: the byte after the command selects the handler.
 * Both table entries are the handler that starts a nested text block.
 * text_script is set from the last chatbox_push_text_script call; it stays as it is when there is none. */
static ChatboxPushResult_chatbox_80430A0 dispatch_chatbox_text_handler(
    Rec_dispatch_chatbox_text_handler_text_state *script, Chatbox *chatbox, u32 *text_script) {
    ChatboxPushResult_chatbox_80430A0 result = {0};
    u32 handler_offset = script->unk_01 << 2; /* 4-byte table entries */

    switch (handler_offset) {
    case COPYTEXT_HANDLER_FIRST:
    case COPYTEXT_HANDLER_SECOND:
        u8 lastByteCopied = 0;
        ChatboxPushResult_chatbox_80430A0 push_result =
            push_text_script((Rec_chatbox_push_text_script_scriptPtr *)script, chatbox, &lastByteCopied);
        *text_script = lastByteCopied;
        result = push_result;
        break;
    default: /* past the end of the table: not a valid command */
        break;
    }
    return result;
}

/* chatbox_FF_copytext (0x08043020) */
Next chatbox_FF_copytext(void) {
    ChatboxPushResult_chatbox_80430A0 res =
        dispatch_chatbox_text_handler(G(Rec_dispatch_chatbox_text_handler_text_state, R4), G(Chatbox, R5), &R3);
    R0 = COPYTEXT_DONE;
    R2 = COPYTEXT_WORD_SIZE;
    R4 = res.dest;
    R7 = R5 + COPYTEXT_CHATBOX_CURSOR_OFFSET;
    RETURN_TO_CALLER();
}

/* ── dead_804303C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_dead_804303C(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Copy the selected text into the next chatbox slot and enter its script. */
static void enter_chatbox_text_script(Rec_enter_chatbox_text_script_command *command,
                                      Rec_enter_chatbox_text_script_chatbox *chatbox) {
    enum {
        TEXT_SLOT_SIZE = 0x40,
        ALTERNATE_TEXT_OFFSET = 2,    /* table entries skipped to reach the alternate text */
        COMMAND_SIZE_dead_804303C = 3 /* script bytes taken by this command */
    };

    chatbox->unk_05++; /* script depth */

    u32 textIndex = command->unk_02;
    if (command->unk_01 != 0) {
        textIndex += ALTERNATE_TEXT_OFFSET;
    }

    u8 *source = off_8043088[textIndex];
    u8 *slot = &chatboxTextSlots[chatbox->unk_64 * TEXT_SLOT_SIZE];
    call_CopyBytes_dead_804303C(source, slot, TEXT_SLOT_SIZE);

    chatbox->unk_64++; /* next free text slot */

    /* Switch to the copied script and save where to resume the parent. */
    chatbox->unk_2C = (uintptr_t)slot;
    chatbox->unk_44 = (uintptr_t)command + COMMAND_SIZE_dead_804303C;
}

Next dead_804303C(void) {
    enter_chatbox_text_script(G(Rec_enter_chatbox_text_script_command, R4),
                              G(Rec_enter_chatbox_text_script_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_80430A0 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

enum {
    ALTERNATE_VARIANT_OFFSET = 2,           /* added to the variant when the command's flag byte is set */
    TEXT_SLOT_BYTES_chatbox_80430A0 = 0x40, /* size of one text block */
    TEXT_SLOT_SHIFT_chatbox_80430A0 = 6,    /* log2 of the text slot size */
    SCRIPT_COMMAND_BYTES = 3                /* length of the script command being handled */
};

/* Chatbox return stack, one script address per nesting level; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x140];
    u32 ReturnScript[1];
} ChatboxReturnStack_chatbox_80430A0;

/* Copy the chosen script text into the next free text slot, advance the slot
 * counter and the script cursors, and remember the return cursor for this depth.
 * lastByteCopied receives the byte the backward copy moved last. */
ChatboxPushResult_chatbox_80430A0 push_text_script(Rec_chatbox_push_text_script_scriptPtr *scriptPtr, Chatbox *chatbox,
                                                   u8 *lastByteCopied) {
    ChatboxPushResult_chatbox_80430A0 res;

    /* Nesting depth of text scripts goes up by one (byte wraps). */
    chatbox->TextScriptDepth++;

    /* Pick the text variant: byte 2, shifted to the alternate set when byte 1 is set. */
    u32 variant = scriptPtr->unk_02;
    if (scriptPtr->unk_01 != 0) {
        variant += ALTERNATE_VARIANT_OFFSET;
    }
    const u8 *sourceText = byte_80430FC[variant];

    /* Copy the text block into the slot picked by the text slot counter. */
    u8 *slot = &chatboxTextSlots[chatbox->TextScriptTimer << TEXT_SLOT_SHIFT_chatbox_80430A0];
    *lastByteCopied = copy_bytes_backward(sourceText, slot, TEXT_SLOT_BYTES_chatbox_80430A0);

    /* Advance the slot counter, then record the cursors. */
    chatbox->TextScriptTimer++;
    chatbox->TextScriptCursorPtr = (uintptr_t)slot;
    const u8 *returnScript = (const u8 *)scriptPtr + SCRIPT_COMMAND_BYTES;
    chatbox->ReturnScriptPtr = (uintptr_t)returnScript;

    /* Store the return cursor in the per-depth stack. */
    res.depthBytes = (chatbox->TextScriptDepth - 1) * sizeof(u32);
    res.depthSlotOffset = offsetof(ChatboxReturnStack_chatbox_80430A0, ReturnScript) + res.depthBytes;
    ((ChatboxReturnStack_chatbox_80430A0 *)chatbox)->ReturnScript[chatbox->TextScriptDepth - 1] =
        (uintptr_t)returnScript;

    res.dest = (uintptr_t)slot;
    return res;
}

/* Text script pushed onto the chatbox, for callers that do not need the last copied byte. */
ChatboxPushResult_chatbox_80430A0 chatbox_push_text_script(Rec_chatbox_push_text_script_scriptPtr *scriptPtr,
                                                           Chatbox *chatbox) {
    u8 lastByteCopied;

    return push_text_script(scriptPtr, chatbox, &lastByteCopied);
}

Next chatbox_80430A0(void) {
    u8 lastByteCopied;
    ChatboxPushResult_chatbox_80430A0 res =
        push_text_script(G(Rec_chatbox_push_text_script_scriptPtr, R4), G(Chatbox, R5), &lastByteCopied);
    R0 = 1;
    R2 = 4;
    R3 = lastByteCopied;
    R4 = res.dest;
    R7 = R5 + 0x64;
    RETURN_TO_CALLER();
}

/* ── chatbox_queueEntryToTable_804312C ── */
/* Size of the chatbox entry table. */
enum {
    CHATBOX_ENTRY_SLOTS_chatbox_queueEntryToTable_804312C =
        10 /* 12-byte slots between the table start and the entry count */
};

/* One queued entry, layout as this function uses it. */
typedef struct {
    u8 EntryId;
    u8 pad_01[3];
    u32 TileBufferOffset;
    u32 unk_08; /* copy of the chatbox's Unk_7C */
} ChatboxQueueEntry;

/* The chatbox's entry table and its running count, layout as this function uses it. */
typedef struct {
    u8 pad_000[0x154];
    ChatboxQueueEntry Entries[CHATBOX_ENTRY_SLOTS_chatbox_queueEntryToTable_804312C];
    u32 EntryCount;
} ChatboxEntryTable;

/* Queue one chatbox entry: clear the id's flag byte, claim the next table slot,
 * then copy the entry id and two words from the chatbox state into that slot. */
ChatboxQueueResult queue_chatbox_entry(Chatbox *chatbox, Rec_queue_chatbox_entry_record *record) {
    ChatboxQueueResult result;
    ChatboxEntryTable *table = (ChatboxEntryTable *)chatbox;
    ChatboxQueueEntry *entry;
    u8 *flag_bytes = (u8 *)&chatbox->TextParam1; /* one flag byte per entry id */

    /* Clear this id's flag byte. */
    flag_bytes[record->unk_02] = 0;

    /* Claim the next slot in the entry table. */
    entry = &table->Entries[table->EntryCount++];

    /* Write the entry id (re-read from the record, as the original does). */
    entry->EntryId = record->unk_02;

    /* Copy the tile buffer offset and the unknown word into the slot. */
    entry->TileBufferOffset = chatbox->TileBufferOffset;
    entry->unk_08 = chatbox->TextDrawBitPos;

    result.status = 1;
    result.cursor = (u8 *)&entry->unk_08 - (u8 *)table;
    result.record_next = (uintptr_t)record + sizeof(*record);
    return result;
}

/* Adapter for chatbox_queueEntryToTable_804312C: queues the record into the chatbox entry table. */
Next chatbox_queueEntryToTable_804312C(void) {
    ChatboxQueueResult res = queue_chatbox_entry(G(Chatbox, R5), G(Rec_queue_chatbox_entry_record, R4));
    R0 = res.status;
    R2 = res.cursor;
    R4 = res.record_next;
    RETURN_TO_CALLER();
}

/* ── chatbox_8043164 ── */
/* chatbox_8043164: choice-menu frame. Refreshes the box, draws the subtitle
 * line slots, moves the cursor on d-pad input and, on confirm, closes the
 * menu and advances the script. */

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ChatboxCallerRegs clear_chatbox_rows(ChatboxCallerRegs saved);
void update_choice_cursor(Chatbox *chatbox);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
u32 clear_eflags_bits(u32 mask);
void chatbox_or_eFlags2009F38(u32 bits);
void pack_subtitle_line(u32 line_index, u32 x_pixel);

enum {
    CHOICE_CONFIRM_ROW = 8,     /* cursor row of the confirm entry */
    CHOICE_ROW_COUNT = 9,       /* eight digits and the confirm entry */
    CHOICE_ROWS_OFFSET = 0xA0,  /* where the per-row entries start in the chatbox */
    CHOICE_ROW_TILES_FIELD = 8, /* position of the tile buffer offset in a row entry */
    LINE_SLOT_COUNT = 8,        /* subtitle line slots */
    PRINT_LINE_BIAS = 2,        /* lines the choice cursor is drawn above the print line */
    FIRST_TARGET_SHIFT = 12,    /* nibble of the move targets for the first key group */
    TARGET_SHIFT_STEP = 4,
    TARGET_ROW_MASK = 0xF,
    MOVE_KEY_BITS = 0xF0,           /* joypad bits consumed by a cursor move */
    CURSOR_MOVE_SOUND_PARAM = 0x6C, /* left over from loading the cursor sound id */
    KEY_RAISE_DIGIT = 0x40,
    KEY_LOWER_DIGIT = 0x80,
    DIGIT_MAX = 9,
    KEY_CONFIRM = 0x01,
    KEY_JUMP_TO_CONFIRM = 0x08,
    FONT_BASE_ENTRY = 2, /* entry of byte_803FCE4 added to a slot's position */
    EFLAGS_CHOICE_ROW_BITS = 7,
    EFLAGS_CHOICE_MADE = 0x20,
    CONFIRM_PRINT_DELAY = 4,
    CONFIRM_SCRIPT_ADVANCE = 2
};

/* One cursor row's entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 MoveTargets; /* one target row per nibble */
    u8 pad_06[2];
    u32 TileBufferOffset;
    u8 pad_0C[4];
} ChoiceCursorRow;

/* One subtitle line slot, layout as this function uses it. */
typedef struct {
    Rec_choice_frame_slot Head;
    u8 pad_08[4];
} ChoiceLineSlot;

/* The parts of the chatbox that hold the choice menu, as this function uses them. */
typedef struct {
    u8 pad_000[0xA0];
    ChoiceCursorRow Rows[CHOICE_ROW_COUNT];
    u8 pad_130[0x24];
    ChoiceLineSlot Slots[LINE_SLOT_COUNT];
} ChoiceMenuLayout;

ChoiceFrame choice_frame(u32 scriptPos, Chatbox *chatbox) {
    ChoiceMenuLayout *menu = (ChoiceMenuLayout *)chatbox;
    u8 *digits = (u8 *)&chatbox->TextParam1;
    ChoiceFrame out;

    /* Set the flag mask for this menu, then refresh the box state. */
    chatbox_set_flags(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
    scriptPos = clear_chatbox_rows((ChatboxCallerRegs){.saved_e = scriptPos, .saved_f = chatbox}).saved_e;

    /* Read the entry for the current row. */
    u32 cursor = chatbox->ChoiceCursorPos;
    u32 rowTilesOffset = CHOICE_ROWS_OFFSET + sizeof(ChoiceCursorRow) * cursor + CHOICE_ROW_TILES_FIELD;
    u32 moveTargets = menu->Rows[cursor].MoveTargets;
    chatbox->TileBufferOffset = menu->Rows[cursor].TileBufferOffset;

    /* Draw the choice cursor with the print line temporarily moved. */
    chatbox->PrintLine -= PRINT_LINE_BIAS;
    update_choice_cursor(chatbox);
    chatbox->PrintLine += PRINT_LINE_BIAS;

    /* Search the key table for the pressed button group. */
    u32 joy = chatbox->JoypadDown;
    u32 group = 0;
    s32 shift = FIRST_TARGET_SHIFT;
    u32 keyBits;
    for (;;) {
        keyBits = word_80432C0[group];
        if ((keyBits & joy) != 0) {
            break;
        }
        group++;
        shift -= TARGET_SHIFT_STEP;
        if (shift < 0) {
            break;
        }
    }
    bool found = (keyBits & joy) != 0;
    u32 shiftOrDigit = shift;
    /* The sound parameter is the address where the search stopped. */
    u32 soundParam = A_word_80432C0 + group * sizeof(u16);

    /* A group was pressed: clear its bits in the stored joypad word and
     * take the new cursor row from the move targets. */
    if (found) {
        keyBits = MOVE_KEY_BITS;
        chatbox->JoypadDown = joy & ~MOVE_KEY_BITS;
        u32 newCursor = (moveTargets >> shiftOrDigit) & TARGET_ROW_MASK;
        u32 oldCursor = chatbox->ChoiceCursorPos;
        chatbox->ChoiceCursorPos = newCursor;
        if (newCursor != oldCursor) {
            soundParam = CURSOR_MOVE_SOUND_PARAM;
            play_sound_effect(chatbox->CursorSoundId, soundParam);
        }
    }

    /* Off the confirm row, Up/Down steps this row's digit (0..9, wrapping). */
    cursor = chatbox->ChoiceCursorPos;
    if (cursor != CHOICE_CONFIRM_ROW) {
        shiftOrDigit = digits[cursor];
        u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
        bool stepped = false;
        if ((held & KEY_LOWER_DIGIT) != 0) {
            shiftOrDigit = (shiftOrDigit >= 1) ? shiftOrDigit - 1 : DIGIT_MAX;
            stepped = true;
        } else if ((held & KEY_RAISE_DIGIT) != 0) {
            shiftOrDigit++;
            if (shiftOrDigit > DIGIT_MAX) {
                shiftOrDigit = 0;
            }
            stepped = true;
        }
        if (stepped) {
            play_sound_effect(chatbox->CursorSoundId, soundParam);
            digits[chatbox->ChoiceCursorPos] = shiftOrDigit;
        }
    }

    /* Redraw every line slot. */
    for (u32 i = 0; i < LINE_SLOT_COUNT; i++) {
        const Rec_choice_frame_slot *slot = &menu->Slots[i].Head;
        u32 lineIndex = digits[slot->unk_00] + 1;
        u32 xPixel = (slot->unk_04 << 2) + byte_803FCE4[FONT_BASE_ENTRY];
        pack_subtitle_line(lineIndex, xPixel);
    }

    if (chatbox->CommandState != 1) {
        /* Text is still scrolling in: just arm the script state. */
        chatbox->CommandState = 1;
    } else {
        if (chatbox->JumpTableOffset_11 != 0) {
            chatbox->CurrLine = 0;
            chatbox->DroppedName = 0;
        }
        u32 pressed = chatbox->JoypadPressed;
        cursor = chatbox->ChoiceCursorPos;
        if ((pressed & KEY_CONFIRM) != 0) {
            /* A on the confirm row closes the menu and advances the script. */
            if (cursor == CHOICE_CONFIRM_ROW) {
                play_sound_effect(chatbox->Unk_6E, LINE_SLOT_COUNT);
                chatbox_clear_flags(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
                clear_eflags_bits(EFLAGS_CHOICE_ROW_BITS);
                chatbox_or_eFlags2009F38(chatbox->ChoiceCursorPos);
                chatbox->CommandState = 0;
                chatbox->WaitTimer = 0;
                chatbox->PrintDelay = CONFIRM_PRINT_DELAY;
                chatbox_or_eFlags2009F38(EFLAGS_CHOICE_MADE);
                scriptPos += CONFIRM_SCRIPT_ADVANCE;
            }
        } else if ((pressed & KEY_JUMP_TO_CONFIRM) != 0) {
            /* Start jumps the cursor to the confirm row. */
            if (cursor != CHOICE_CONFIRM_ROW) {
                play_sound_effect(chatbox->CursorSoundId, LINE_SLOT_COUNT);
                chatbox->ChoiceCursorPos = CHOICE_CONFIRM_ROW;
            }
        }
    }

    out.slotsDrawn = LINE_SLOT_COUNT;
    out.shiftOrDigit = shiftOrDigit;
    out.scriptPos = scriptPos;
    out.keyBits = keyBits;
    out.rowTilesOffset = rowTilesOffset;
    return out;
}

Next chatbox_8043164(void) {
    /* register form: the caller reads all of these registers after the call. */
    u32 saved_r5 = R5;
    ChoiceFrame f = choice_frame(R4, G(Chatbox, R5));
    R0 = 0;
    R2 = f.slotsDrawn;
    R3 = f.shiftOrDigit;
    R4 = f.scriptPos;
    R6 = f.keyBits;
    R7 = f.rowTilesOffset;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_80432C8 ── */
enum {
    DIGIT_KIND_FLAGGED = 4,    /* script byte 1 value that sets the digit's flag */
    DIGIT_LIST_OFFSET = 0x154, /* start of the digit list inside the chatbox */
    DIGIT_LIST_LENGTH = 10     /* entries that fit before the count */
};

/* One queued digit; layout as this function uses it. */
typedef struct {
    u8 Id;
    u8 pad_01[3];
    u32 TileBufferOffset;
    u32 Unk_7C;
} ChatboxDigitEntry;

/* The chatbox's digit list and its count; layout as this function uses it. */
typedef struct {
    u8 pad_000[DIGIT_LIST_OFFSET];
    ChatboxDigitEntry Entries[DIGIT_LIST_LENGTH];
    u32 Count;
} ChatboxDigitList;

/* Offsets into the chatbox that the original leaves behind for its caller. */

/* Set the digit's flag, then append one entry to the chatbox's digit list.
 * entry: the script command (byte +1 = kind, byte +2 = digit id). */
u32 queue_chatbox_entry_chatbox_80432C8(Rec_queue_chatbox_entry_chatbox_80432C8_entry *entry, Chatbox *chatbox) {
    u32 offsets;
    ChatboxDigitList *list = (ChatboxDigitList *)chatbox;
    u8 *digit_flags = (u8 *)&chatbox->TextParam1;
    ChatboxDigitEntry *digit;
    u32 count;

    /* The flag is 1 only for the flagged kind, 0 for every other kind. */
    digit_flags[entry->unk_02] = entry->unk_01 == DIGIT_KIND_FLAGGED;

    /* Append at the end of the list. */
    count = list->Count;
    digit = &list->Entries[count];
    list->Count = count + 1;

    digit->Id = entry->unk_02;
    digit->TileBufferOffset = chatbox->TileBufferOffset;
    digit->Unk_7C = chatbox->TextDrawBitPos;

    offsets = (u8 *)&digit->Unk_7C - (u8 *)chatbox;
    return offsets;
}

Next chatbox_80432C8(void) {
    u32 offsets =
        queue_chatbox_entry_chatbox_80432C8(G(Rec_queue_chatbox_entry_chatbox_80432C8_entry, R4), G(Chatbox, R5));
    R2 = offsets;
    R4 += 3;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_804330C ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ChatboxCallerRegs clear_chatbox_rows(ChatboxCallerRegs saved);
void update_choice_cursor(Chatbox *chatbox);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
void chatbox_or_eFlags2009F38(u32 bits);
u32 chatbox_accumulate_text_params(Chatbox *chatbox);
ChatboxTableLookup lookup_chatbox_text_id(Rec_lookup_chatbox_text_id_chatbox *chatbox);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
void pack_subtitle_line(u32 line_index, u32 x_pixel);

/* The number-dial ("enter a code") choice box. */
enum {
    DIAL_POSITION_SLOTS = 11,
    DIAL_DIGIT_SLOTS = 0x1E,
    DIAL_DIGIT_MAX = 9,
    DIAL_LAST_DIGIT_FROM_END = 2, /* position count - 2 is the last digit (count - 1 confirms) */
    DIAL_CURSOR_LINE_SHIFT = 2,   /* the cursor is drawn this many lines above the print line */
    DIAL_FIRST_DIRECTION_SHIFT = 12,
    DIAL_NIBBLE_BITS = 4,
    DIAL_NIBBLE_MASK = 0xF,
    DIAL_DPAD_KEYS = 0xF0,
    DIAL_KEY_A = 0x1,
    DIAL_KEY_B = 0x2,
    DIAL_KEY_START = 0x8,
    DIAL_KEY_UP = 0x40,
    DIAL_KEY_DOWN = 0x80,
    DIAL_FONT_BASE_ENTRY = 2, /* entry of byte_803FCE4 added to a digit's tile position */
    DIAL_STATE_READING = 1,   /* buttons are read from the frame after this is set */
    DIAL_KIND_SUM_CHECK = 3,
    DIAL_KIND_NO_CANCEL = 5,
    DIAL_PRINT_DELAY_FRAMES = 4,
    DIAL_CONFIRMED_EVENT_FLAG = 0x20,
    DIAL_NO_SCRIPT = 0xFF
};

/* Indices of the follow-up script ids in the dial command. */
enum { DIAL_FOLLOW_UP_CHECK_NONZERO = 0, DIAL_FOLLOW_UP_CHECK_ZERO = 1, DIAL_FOLLOW_UP_CANCEL = 2 };

/* The dial's text script command, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Kind;
    u8 FollowUpScripts[3];
} DialCommand;

/* One cursor position, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 Neighbors; /* a 4-bit target position per D-pad direction */
    u8 pad_06[2];
    u32 TileBufferOffset; /* where the cursor is drawn */
    u8 pad_0C[4];
} DialPosition;

/* One digit on screen, layout as this function uses it. */
typedef struct {
    u8 Position;
    u8 pad_01[3];
    u32 TileIndex;
    u8 pad_08[4];
} DialDigitSprite;

/* The dial's part of the chatbox, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x4C];
    u8 Digits[DIAL_DIGIT_SLOTS]; /* the digit 0-9 shown at each position */
    u16 CancelSound;
    u16 MoveSound;
    u16 CheckSound;
    u8 pad_70[0x10];
    union {
        u8 PositionCountByte;
        u32 PositionCount; /* number of cursor positions (the last one confirms) */
    };
    u8 pad_84[0x1C];
    DialPosition Positions[DIAL_POSITION_SLOTS];
    u8 pad_150[4];
    DialDigitSprite Sprites[];
} DialBox;

/* What the callers find after the dial's frame. */
typedef struct {
    u32 started;    /* 1 when a follow-up script was started */
    u32 last_value; /* digits left to draw, or the follow-up script's byte in the command */
    u32 dial_value; /* direction shift, digit under the cursor, or looked-up text id */
    u32 script_address;
    u32 keys; /* last direction key tested, or the D-pad mask */
    u32 position_offset;
} DialInputResult;

/* One frame of the number-dial choice box: move the cursor, change the selected digit,
 * redraw the digits, then handle B (cancel), START (jump to the end) and A (confirm). */
static DialInputResult update_number_dial(DialCommand *script, Chatbox *chatbox) {
    DialBox *dial = (DialBox *)chatbox;
    DialInputResult out;

    chatbox_set_flags(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
    clear_chatbox_rows((ChatboxCallerRegs){.saved_f = chatbox});

    /* Look up the current cursor position and draw it. */
    u32 cursor_index = chatbox->ChoiceCursorPos;
    DialPosition *position = &dial->Positions[cursor_index];
    u32 position_offset =
        offsetof(DialBox, Positions) + cursor_index * sizeof(DialPosition) + offsetof(DialPosition, TileBufferOffset);
    u32 neighbors = position->Neighbors;
    chatbox->TileBufferOffset = position->TileBufferOffset;
    chatbox->PrintLine -= DIAL_CURSOR_LINE_SHIFT;
    update_choice_cursor(chatbox);
    chatbox->PrintLine += DIAL_CURSOR_LINE_SHIFT;

    /* D-pad: move the cursor. The direction key table is a ROM table of halfwords. */
    u32 joy_down = chatbox->JoypadDown;
    const u16 *direction_key = byte_80434D8;
    s32 shift;
    u32 key = 0;
    for (shift = DIAL_FIRST_DIRECTION_SHIFT; shift >= 0; shift -= DIAL_NIBBLE_BITS) {
        key = *direction_key;
        if (key & joy_down) {
            break;
        }
        direction_key++;
    }
    u32 dial_value = shift;
    u32 keys = key;
    if (shift >= 0) {
        keys = DIAL_DPAD_KEYS;
        chatbox->JoypadDown = joy_down & ~keys;
        u32 target = (neighbors >> shift) & DIAL_NIBBLE_MASK;
        u32 previous = chatbox->ChoiceCursorPos;
        chatbox->ChoiceCursorPos = target;
        if (target != previous) {
            play_sound_effect(dial->MoveSound, offsetof(DialBox, MoveSound));
        }
    }

    /* Up/down: change the digit under the cursor (not on the confirm position). */
    u32 confirm_position = dial->PositionCountByte - 1;
    if (confirm_position != chatbox->ChoiceCursorPos) {
        u32 selected = chatbox->ChoiceCursorPos;
        if (selected != dial->PositionCount) {
            dial_value = dial->Digits[selected];
            u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
            if (held & (DIAL_KEY_UP | DIAL_KEY_DOWN)) {
                if (held & DIAL_KEY_DOWN) {
                    if (dial_value == 0) {
                        dial_value = DIAL_DIGIT_MAX;
                    } else {
                        dial_value--;
                    }
                } else {
                    dial_value++;
                    if (dial_value > DIAL_DIGIT_MAX) {
                        dial_value = 0;
                    }
                }
                play_sound_effect(dial->MoveSound, offsetof(DialBox, Digits) + selected);
                dial->Digits[selected] = dial_value;
            }
        }
    }

    /* Redraw every digit. */
    DialDigitSprite *sprite = dial->Sprites;
    s32 remaining = dial->PositionCountByte - DIAL_LAST_DIGIT_FROM_END;
    do {
        u32 glyph = dial->Digits[sprite->Position] + 1;
        u32 x_pixel = (sprite->TileIndex << 2) + byte_803FCE4[DIAL_FONT_BASE_ENTRY];
        pack_subtitle_line(glyph, x_pixel);
        sprite++;
    } while (--remaining >= 0);

    out.started = 0;
    out.last_value = remaining;
    out.dial_value = dial_value;
    out.script_address = (uintptr_t)script;
    out.keys = keys;
    out.position_offset = position_offset;

    /* Wait for the box to finish scrolling, then one more frame before reading buttons. */
    if (chatbox->WaitTimer != 0) {
        chatbox->WaitTimer--;
        return out;
    }
    if (chatbox->CommandState != DIAL_STATE_READING) {
        chatbox->CommandState = DIAL_STATE_READING;
        return out;
    }
    if (chatbox->JumpTableOffset_11 != 0) {
        chatbox->CurrLine = 0;
        chatbox->DroppedName = 0;
    }

    u32 kind = script->Kind;
    u32 follow_up;
    if (kind != DIAL_KIND_NO_CANCEL && (chatbox->JoypadPressed & DIAL_KEY_B)) {
        /* B: cancel */
        play_sound_effect(dial->CancelSound, out.last_value);
        follow_up = DIAL_FOLLOW_UP_CANCEL;
        out.last_value = offsetof(DialCommand, FollowUpScripts) + follow_up;
    } else {
        u32 pressed = chatbox->JoypadPressed;
        if (!(pressed & DIAL_KEY_A)) {
            if (pressed & DIAL_KEY_START) {
                /* START: jump to the confirm position */
                u32 cursor = chatbox->ChoiceCursorPos;
                if (cursor != dial->PositionCount - 1) {
                    play_sound_effect(dial->MoveSound, out.last_value);
                    chatbox->ChoiceCursorPos = dial->PositionCount - 1;
                }
            }
            return out;
        }

        /* A: only does something on the confirm position */
        if (chatbox->ChoiceCursorPos != dial->PositionCount - 1) {
            return out;
        }
        chatbox_clear_flags(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
        chatbox->CommandState = 0;
        chatbox->WaitTimer = 0;
        chatbox->PrintDelay = DIAL_PRINT_DELAY_FRAMES;
        chatbox_or_eFlags2009F38(DIAL_CONFIRMED_EVENT_FLAG);

        /* Check the entered code. */
        u32 check_result;
        if (script->Kind == DIAL_KIND_SUM_CHECK) {
            check_result = chatbox_accumulate_text_params(chatbox);
        } else {
            ChatboxTableLookup lookup = lookup_chatbox_text_id((Rec_lookup_chatbox_text_id_chatbox *)chatbox);
            check_result = lookup.found;
            out.dial_value = lookup.text_id;
        }
        if (check_result != 0) {
            play_sound_effect(dial->CheckSound, 1);
            follow_up = DIAL_FOLLOW_UP_CHECK_NONZERO;
        } else {
            follow_up = DIAL_FOLLOW_UP_CHECK_ZERO;
        }
        out.last_value = offsetof(DialCommand, FollowUpScripts) + follow_up;
    }

    chatbox_clear_flags(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
    chatbox->PrintDelay = DIAL_PRINT_DELAY_FRAMES;
    u32 script_id = script->FollowUpScripts[follow_up];
    if (script_id != DIAL_NO_SCRIPT) {
        u32 config_value;
        out.script_address = (uintptr_t)chatbox_config(chatbox, script_id, &config_value);
        out.started = 1;
    } else {
        /* No follow-up script: skip past this command. */
        out.script_address = (uintptr_t)(script + 1);
    }
    return out;
}

/* chatbox_804330C(r4 = script, r5 = chatbox) -> r0 */
Next chatbox_804330C(void) {
    u32 chatbox_address = R5;
    DialInputResult r = update_number_dial(G(DialCommand, R4), G(Chatbox, R5));
    R0 = r.started, R2 = r.last_value, R3 = r.dial_value;
    R4 = r.script_address, R6 = r.keys, R7 = r.position_offset;
    R5 = chatbox_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_80434E0 ── */
void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_80434E0(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void clear_chatbox_work_buffers(u32 size_units);
void update_choice_cursor(Chatbox *chatbox);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
u32 chatbox_entry_matches(u32 entry_index, s32 count, const Chatbox *chatbox);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
void pack_subtitle_line(u32 line_index, u32 x_pixel);

#define CHOICE_FLAGS_MASK (FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001)

enum {
    CURSOR_LINE_SHIFT = 2,    /* the choice cursor is drawn this many lines higher */
    FIRST_NIBBLE_SHIFT = 0xC, /* neighbour of the first direction key: top nibble */
    NIBBLE_BITS_chatbox_80434E0 = 4,
    NIBBLE_MASK_chatbox_80434E0 = 0xF,
    DPAD_KEYS = 0xF0,
    DIGIT_MAX_chatbox_80434E0 = 9,
    LINE_COUNTDOWN_BIAS = 2, /* one slot has no digit line, and the countdown includes 0 */
    SUBTITLE_GFX_ENTRY = 2,
    STATE_WAIT_INPUT = 1,
    CLOSE_PRINT_DELAY = 4,
    CHOICE_CONFIRMED_EVENT = 0x20,
    NO_SCRIPT_chatbox_80434E0 = 0xFF
};

/* byte positions in the script command */
enum {
    SCRIPT_MATCH_BYTE = 2,
    SCRIPT_MISMATCH_BYTE = 3,
    SCRIPT_CANCEL_BYTE = 4,
    SCRIPT_ANSWER_BYTE = 5,
    CHOICE_COMMAND_SIZE = 5
};

#define CHOICE_KEY_CANCEL      0x0002
#define CHOICE_KEY_CONFIRM     0x0001
#define CHOICE_KEY_JUMP_TO_END 0x0008
#define KEY_DOWN_HELD          0x80
#define KEY_UP_HELD            0x40

/* the chatbox as a number entry menu, layout as this function uses it */
typedef struct {
    u8 pad_00[0x4C];
    u8 ChoiceValues[0x34]; /* the digits entered */
    u32 ChoiceCount;
    u8 pad_84[0x1C];
    ChoiceSlot Slots[11];
    u8 pad_150[4];
    ChoiceLine Lines[];
} ChoiceMenu;

typedef struct {
    u32 started;       /* 1 if a new script was started */
    u32 script_select; /* last line countdown or script byte position */
    u32 input_value;   /* last direction nibble shift or edited digit */
    const u8 *script;
    u32 key_mask;
    u32 slot_tile_position; /* position of the slot's tile buffer offset in the chatbox */
} ChoiceResult;

/* Per-frame update of the chatbox number entry: move the cursor, change the
 * selected digit, redraw the digits, then handle confirm and cancel. */
static ChoiceResult chatbox_choice_update(const u8 *script, Chatbox *chatbox) {
    ChoiceMenu *menu = (ChoiceMenu *)chatbox;
    ChoiceResult result;
    u32 cursor, cursor_targets, joy_down, joy_pressed, script_id, entry_info;
    s32 shift, key;

    chatbox_set_flags(CHOICE_FLAGS_MASK, chatbox);
    clear_chatbox_work_buffers(chatbox->ChoiceSlotCount);

    /* tile buffer of the slot under the cursor */
    cursor = chatbox->ChoiceCursorPos;
    cursor_targets = menu->Slots[cursor].CursorTargets;
    result.slot_tile_position =
        offsetof(ChoiceMenu, Slots) + cursor * sizeof(ChoiceSlot) + offsetof(ChoiceSlot, TileBufferOffset);
    chatbox->TileBufferOffset = menu->Slots[cursor].TileBufferOffset;

    chatbox->PrintLine -= CURSOR_LINE_SHIFT;
    update_choice_cursor(chatbox);
    chatbox->PrintLine += CURSOR_LINE_SHIFT;

    /* direction keys move the cursor to the slot's neighbour */
    joy_down = chatbox->JoypadDown;
    shift = FIRST_NIBBLE_SHIFT;
    for (key = 0;; key++) {
        result.key_mask = word_80436A8[key];
        if (result.key_mask & joy_down) {
            u32 new_cursor, old_cursor;
            result.key_mask = DPAD_KEYS;
            chatbox->JoypadDown = joy_down & ~result.key_mask;
            new_cursor = (cursor_targets >> shift) & NIBBLE_MASK_chatbox_80434E0;
            old_cursor = chatbox->ChoiceCursorPos;
            chatbox->ChoiceCursorPos = new_cursor;
            if (new_cursor != old_cursor) {
                play_sound_effect(chatbox->CursorSoundId, offsetof(Chatbox, CursorSoundId));
            }
            break;
        }
        shift -= NIBBLE_BITS_chatbox_80434E0;
        if (shift < 0) {
            break;
        }
    }
    result.input_value = shift;

    /* up/down changes the digit of the selected slot (not on the last one) */
    cursor = chatbox->ChoiceCursorPos;
    if (chatbox->ChoiceSlotCount - 1 != cursor && cursor != menu->ChoiceCount) {
        u32 value_position = offsetof(ChoiceMenu, ChoiceValues) + cursor;
        u32 digit = menu->ChoiceValues[cursor];
        u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
        bool changed = true;
        if (held & KEY_DOWN_HELD) {
            if (digit >= 1) {
                digit--;
            } else {
                digit = DIGIT_MAX_chatbox_80434E0;
            }
        } else if (held & KEY_UP_HELD) {
            digit++;
            if (digit > DIGIT_MAX_chatbox_80434E0) {
                digit = 0;
            }
        } else {
            changed = false;
        }
        if (changed) {
            play_sound_effect(chatbox->CursorSoundId, value_position);
            menu->ChoiceValues[cursor] = digit;
        }
        result.input_value = digit;
    }

    /* draw every digit line */
    {
        const ChoiceLine *line = menu->Lines;
        s32 remaining = chatbox->ChoiceSlotCount - LINE_COUNTDOWN_BIAS;
        u32 gfx_base = byte_803FCE4[SUBTITLE_GFX_ENTRY];
        do {
            u32 glyph = menu->ChoiceValues[line->ValueIndex] + 1;
            pack_subtitle_line(glyph, (line->unk_04 << 2) + gfx_base);
            line++;
            remaining--;
        } while (remaining >= 0);
        result.script_select = remaining;
    }

    result.started = 0;
    result.script = script;

    if (chatbox->WaitTimer != 0) {
        chatbox->WaitTimer--;
        return result;
    }
    if (chatbox->CommandState != STATE_WAIT_INPUT) {
        chatbox->CommandState = STATE_WAIT_INPUT;
        return result;
    }
    if (chatbox->JumpTableOffset_11 != 0) {
        chatbox->CurrLine = 0;
        chatbox->DroppedName = 0;
    }

    joy_pressed = chatbox->JoypadPressed;
    if (joy_pressed & CHOICE_KEY_CANCEL) {
        play_sound_effect(chatbox->CancelSoundId, result.script_select);
        result.script_select = SCRIPT_CANCEL_BYTE;
    } else if (joy_pressed & CHOICE_KEY_CONFIRM) {
        /* confirm only works on the last slot */
        if (chatbox->ChoiceCursorPos != menu->ChoiceCount - 1) {
            return result;
        }
        chatbox_clear_flags(CHOICE_FLAGS_MASK, chatbox);
        chatbox->CommandState = 0;
        chatbox->WaitTimer = 0;
        chatbox->PrintDelay = CLOSE_PRINT_DELAY;
        call_chatbox_set_eFlags2009F38_chatbox_80434E0(CHOICE_CONFIRMED_EVENT);
        if (chatbox_entry_matches(script[SCRIPT_ANSWER_BYTE], menu->ChoiceCount - 1, chatbox) != 0) {
            play_sound_effect(chatbox->Unk_6E, 1);
            result.script_select = SCRIPT_MATCH_BYTE;
        } else {
            result.script_select = SCRIPT_MISMATCH_BYTE;
        }
    } else {
        /* jump the cursor to the last slot */
        if (joy_pressed & CHOICE_KEY_JUMP_TO_END) {
            if (chatbox->ChoiceCursorPos != menu->ChoiceCount - 1) {
                play_sound_effect(chatbox->CursorSoundId, result.script_select);
                chatbox->ChoiceCursorPos = menu->ChoiceCount - 1;
            }
        }
        return result;
    }

    /* run the script chosen by the outcome */
    chatbox_clear_flags(CHOICE_FLAGS_MASK, chatbox);
    chatbox->PrintDelay = CLOSE_PRINT_DELAY;
    script_id = script[result.script_select];
    if (script_id == NO_SCRIPT_chatbox_80434E0) {
        result.script = script + CHOICE_COMMAND_SIZE;
    } else {
        result.script = (const u8 *)chatbox_config(chatbox, script_id, &entry_info);
        result.started = 1;
    }
    return result;
}

/* chatbox_80434E0(r4 = script ptr, r5 = chatbox, r10 = toolkit) -> r0 (1 if script started) */
Next chatbox_80434E0(void) {
    ChoiceResult res = chatbox_choice_update(G(u8, R4), G(Chatbox, R5));
    R0 = res.started;
    R2 = res.script_select;
    R3 = res.input_value;
    R4 = (u32)(uintptr_t)res.script;
    R6 = res.key_mask;
    R7 = res.slot_tile_position;
    RETURN_TO_CALLER();
}

/* ── chatbox_80436B0 ── */
/* chatbox_80436B0: 080436B0-080436E8 THUMB, bn6f chatbox.s:8631.
 * Queues one tile-update entry for the chatbox: stores the 0x5E code at
 * the tile slot named by the command's byte 2, then appends a 12-byte record
 * (tile index, tile buffer offset, unk_7C) to the entry table and bumps its
 * counter. */

enum {
    CHATBOX_TILE_CODE_VALUE = 0x5E,                     /* halfword written into the tile code table */
    CHATBOX_TILE_CODES_OFFSET = 0x4C,                   /* start of the tile code table in the chatbox */
    CHATBOX_ENTRY_TABLE_OFFSET_chatbox_80436B0 = 0x154, /* start of the queued entry records */
    CHATBOX_TILE_CODE_SLOTS = (CHATBOX_ENTRY_TABLE_OFFSET_chatbox_80436B0 - CHATBOX_TILE_CODES_OFFSET) / sizeof(u16),
    CHATBOX_ENTRY_SLOTS = 10 /* records that fit before the counter */
};

/* One queued tile update, layout as this function uses it. */
typedef struct {
    u8 TileIndex;
    u8 pad_01[3];
    u32 TileBufferOffset;
    u32 unk_08;
} ChatboxTileEntry;

/* The chatbox's tile code table and entry queue, layout as this function uses it. */
typedef struct {
    u8 pad_00[CHATBOX_TILE_CODES_OFFSET];
    u16 TileCodes[CHATBOX_TILE_CODE_SLOTS];
    ChatboxTileEntry Entries[CHATBOX_ENTRY_SLOTS];
    u32 EntryCount;
} ChatboxTileQueue;

/* Returns the chatbox offset of the last word written in the new record. */
u32 chatbox_queue_tile_entry(Chatbox *chatbox, Rec_chatbox_queue_tile_entry_cmd_ptr *cmd_ptr) {
    ChatboxTileQueue *queue = (ChatboxTileQueue *)chatbox;
    u32 tile_index = cmd_ptr->unk_02;

    queue->TileCodes[tile_index] = CHATBOX_TILE_CODE_VALUE;

    u32 entry_count = queue->EntryCount;
    ChatboxTileEntry *entry = &queue->Entries[entry_count];
    queue->EntryCount = entry_count + 1;

    entry->TileIndex = tile_index;
    entry->TileBufferOffset = chatbox->TileBufferOffset;
    entry->unk_08 = chatbox->TextDrawBitPos;

    return (uintptr_t)&entry->unk_08 - (uintptr_t)chatbox;
}

Next chatbox_80436B0(void) {
    R2 = chatbox_queue_tile_entry(G(Chatbox, R5), G(Rec_chatbox_queue_tile_entry_cmd_ptr, R4));
    R4 = R4 + 3;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80436E8 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
void chatbox_or_eFlags2009F38(u32 bits);
void update_choice_cursor(Chatbox *chatbox);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void pack_subtitle_line(u32 line_index, u32 x_pixel);
u32 chatbox_accumulate_text_params(Chatbox *chatbox);
ChatboxTableLookup lookup_chatbox_text_id(Rec_lookup_chatbox_text_id_chatbox *chatbox);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    CHIP_NUMBER_MAX = 0x1B9,
    CHIP_NUMBER_SLOTS = 11,
    CHIP_NUMBER_VALUES = 0x1A,
    FIRST_DIRECTION_SHIFT = 12, /* a slot's target for the first direction key: top nibble */
    DIRECTION_BITS = 4,
    DIRECTION_MASK = 0xF,
    DIRECTION_KEYS = 0xF0,
    KEY_A_PRESSED = 1,
    KEY_B_PRESSED = 2,
    KEY_START_PRESSED = 8,
    KEY_UP = 0x40,
    KEY_DOWN = 0x80,
    NUMBER_ENTRY_READS_KEYS = 1,
    FIRST_PRINT_LINE = 2, /* the PrintLine whose start x is the first entry of byte_803FCE4 */
    NUMBER_ENTRY_PRINT_DELAY = 4,
    NUMBER_ENTERED_FLAG = 0x20
};

enum {
    NUMBER_ENTRY_SUM = 3,       /* compare the sum of two numbers; the other kinds refuse the words of a list */
    NUMBER_ENTRY_NO_CANCEL = 5, /* B does nothing */
    GO_ON_BEHIND_COMMAND = 0xFF
};

/* The chatbox as a number entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x4C];
    u16 Values[CHIP_NUMBER_VALUES];
    u8 SlotCount; /* the last slot confirms */
    u8 pad_81[0x1F];
    ChoiceSlot Slots[CHIP_NUMBER_SLOTS];
    u8 pad_150[4];
    ChoiceLine Lines[];
} NumberEntry;

#define DIRECTION_KEY_MASKS ((const u16 *)(uintptr_t)A_byte_80438A8) /* up, down, left, right */

/* A direction key moves the cursor to the slot's neighbour on that side. */
static void move_number_cursor(Chatbox *chatbox, u32 neighbours) {
    const u16 *key = DIRECTION_KEY_MASKS;

    for (s32 shift = FIRST_DIRECTION_SHIFT; shift >= 0; shift -= DIRECTION_BITS, key++) {
        if (chatbox->JoypadDown & *key) {
            u32 old_slot = chatbox->ChoiceCursorPos;
            chatbox->JoypadDown &= ~DIRECTION_KEYS;
            chatbox->ChoiceCursorPos = (neighbours >> shift) & DIRECTION_MASK;
            if (chatbox->ChoiceCursorPos != old_slot) {
                play_sound_effect(chatbox->CursorSoundId, 0);
            }
            return;
        }
    }
}

/* Up and down change the number in the slot, from 1 to CHIP_NUMBER_MAX and round again. */
static u32 stepped_chip_number(u32 number) {
    u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;

    if (held & KEY_DOWN) {
        return number + 1 > CHIP_NUMBER_MAX ? 1 : number + 1;
    }
    if (held & KEY_UP) {
        return number <= 1 ? CHIP_NUMBER_MAX : number - 1;
    }
    return number;
}

/* Leave the number entry: start the script `script_id`, or go on behind the command. */
static NumberEntryResult leave_number_entry(const NumberEntryCommand *command, u32 script_id, Chatbox *chatbox) {
    if (script_id == GO_ON_BEHIND_COMMAND) {
        return (NumberEntryResult){0, (const u8 *)(command + 1)};
    }
    u32 entry_info;
    return (NumberEntryResult){1, (const u8 *)chatbox_config(chatbox, script_id, &entry_info)};
}

/* A on the last slot checks what was entered; START jumps to that slot. */
static NumberEntryResult check_number_confirm(const NumberEntryCommand *command, Chatbox *chatbox) {
    NumberEntry *entry = (NumberEntry *)chatbox;
    const NumberEntryResult stay = {0, (const u8 *)command};
    const u32 confirm_slot = entry->SlotCount - 1;

    if (!(chatbox->JoypadPressed & KEY_A_PRESSED)) {
        if ((chatbox->JoypadPressed & KEY_START_PRESSED) && chatbox->ChoiceCursorPos != confirm_slot) {
            play_sound_effect(chatbox->CursorSoundId, 0);
            chatbox->ChoiceCursorPos = confirm_slot;
        }
        return stay;
    }
    if (chatbox->ChoiceCursorPos != confirm_slot) {
        return stay;
    }

    chatbox_clear_flags(FLAGS_3E_UNK_0010, chatbox);
    chatbox->CommandState = 0;
    chatbox->WaitTimer = 0;
    chatbox->PrintDelay = NUMBER_ENTRY_PRINT_DELAY;
    chatbox_or_eFlags2009F38(NUMBER_ENTERED_FLAG);

    u32 accepted = command->Kind == NUMBER_ENTRY_SUM
                       ? chatbox_accumulate_text_params(chatbox)
                       : lookup_chatbox_text_id((Rec_lookup_chatbox_text_id_chatbox *)chatbox).found;
    if (!accepted) {
        return leave_number_entry(command, command->RefuseScript, chatbox);
    }
    play_sound_effect(chatbox->Unk_6E, 0);
    return leave_number_entry(command, command->AcceptScript, chatbox);
}

/* One frame of entering a number: move the cursor, change the number, draw all numbers, then look at
 * the buttons. */
NumberEntryResult update_number_entry(const NumberEntryCommand *command, Chatbox *chatbox) {
    NumberEntry *entry = (NumberEntry *)chatbox;
    const NumberEntryResult stay = {0, (const u8 *)command};
    const u32 confirm_slot = entry->SlotCount - 1;

    chatbox_set_flags(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
    chatbox->CurrLine = 1;
    chatbox->DroppedName = 1;

    /* The cursor is drawn in the slot it leaves, one line higher. */
    const ChoiceSlot *slot = &entry->Slots[chatbox->ChoiceCursorPos];
    move_number_cursor(chatbox, slot->CursorTargets);
    chatbox->TileBufferOffset = slot->TileBufferOffset;
    chatbox->PrintLine--;
    update_choice_cursor(chatbox);
    chatbox->PrintLine++;

    if (chatbox->ChoiceCursorPos != confirm_slot) {
        u16 *number = &entry->Values[chatbox->ChoiceCursorPos];
        *number = stepped_chip_number(*number);
    }

    const ChoiceLine *line = entry->Lines;
    for (s32 left = confirm_slot; left > 0; left--, line++) {
        pack_subtitle_line(entry->Values[line->ValueIndex],
                           (line->unk_04 << 2) + byte_803FCE4[chatbox->PrintLine - FIRST_PRINT_LINE]);
    }

    /* Wait, then one more frame, before the buttons count. */
    if (chatbox->WaitTimer != 0) {
        chatbox->WaitTimer--;
        return stay;
    }
    if (chatbox->CommandState != NUMBER_ENTRY_READS_KEYS) {
        chatbox->CommandState = NUMBER_ENTRY_READS_KEYS;
        return stay;
    }

    if (command->Kind != NUMBER_ENTRY_NO_CANCEL && (chatbox->JoypadPressed & KEY_B_PRESSED)) {
        play_sound_effect(chatbox->CancelSoundId, 0);
        return leave_number_entry(command, command->CancelScript, chatbox);
    }

    return check_number_confirm(command, chatbox);
}

/* chatbox_80436E8(r4 = command in the text script, r5 = chatbox) -> r0 = 1 if another script starts, r4 = where the
 * text script goes on */
Next chatbox_80436E8(void) {
    NumberEntryResult result = update_number_entry(G(NumberEntryCommand, R4), G(Chatbox, R5));
    R0 = result.new_script;
    R4 = (uintptr_t)result.script;
    RETURN_TO_CALLER();
}

/* loc_8043804: the same unit from its button check on, with the return address already pushed. */
Next loc_8043804(void) {
    NumberEntryResult result = check_number_confirm(G(NumberEntryCommand, R4), G(Chatbox, R5));
    R0 = result.new_script;
    R4 = (uintptr_t)result.script;
    RETURN_POP_FRAME(0);
}

/* ── chatbox_80438B4 ── */
/* Chatbox queue helper: clear a per-chatbox flag byte, then append a 12-byte
 * record to the chatbox's queue and advance the queue count. The record holds
 * the chatbox id byte, the tile buffer offset and Unk_7C.
 * The byte at cursor+2 is read again before it is stored, as in the original.
 * Advances the cursor by 3. */
enum {
    CHATBOX_QUEUE_BASE_OFFSET = 0x154, /* start of the record array */
    CHATBOX_QUEUE_CAPACITY = 10,       /* records that fit before the count */
    CHATBOX_COMMAND_LENGTH = 3         /* bytes of this command in the script */
};

/* layout as this function uses it: one queued record */
typedef struct {
    u8 ChatboxId;
    u8 pad_01[3];
    u32 TileBufferOffset;
    u32 Unk_7C;
} ChatboxQueueRecord;

/* layout as this function uses it: the record queue inside a chatbox */
typedef struct {
    u8 pad_00[CHATBOX_QUEUE_BASE_OFFSET];
    ChatboxQueueRecord Records[CHATBOX_QUEUE_CAPACITY];
    u32 Count; /* number of queued records */
} ChatboxQueue;

typedef struct {
    u32 queued;          /* always 1 */
    u32 lastFieldOffset; /* offset of the last field written in the chatbox */
    u32 nextCursor;      /* command cursor past this command */
} ChatboxQueueResult_chatbox_80438B4;

static ChatboxQueueResult_chatbox_80438B4 queue_chatbox_record(Rec_queue_chatbox_record_cursor *cursor,
                                                               Chatbox *chatbox) {
    ChatboxQueueResult_chatbox_80438B4 res;
    ChatboxQueue *queue = (ChatboxQueue *)chatbox;
    ChatboxQueueRecord *record;

    /* Clear the flag byte for this chatbox id (byte table starting at TextParam1). */
    ((u8 *)&chatbox->TextParam1)[cursor->unk_02] = 0;

    /* Take the next free record slot and bump the queue count. */
    record = &queue->Records[queue->Count++];

    /* Record: id byte, tile buffer offset, Unk_7C. */
    record->ChatboxId = cursor->unk_02;
    record->TileBufferOffset = chatbox->TileBufferOffset;
    record->Unk_7C = chatbox->TextDrawBitPos;

    res.queued = 1;
    res.lastFieldOffset = (u8 *)&record->Unk_7C - (u8 *)chatbox;
    res.nextCursor = (uintptr_t)cursor + CHATBOX_COMMAND_LENGTH;
    return res;
}

/* The final `mov r0, #1` sets only N (0) and Z (0), leaving C/V. */
Next chatbox_80438B4(void) {
    ChatboxQueueResult_chatbox_80438B4 res =
        queue_chatbox_record(G(Rec_queue_chatbox_record_cursor, R4), G(Chatbox, R5));
    R0 = res.queued;
    R2 = res.lastFieldOffset;
    R4 = res.nextCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_80438EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1;
} call_chatbox_setflags_3e_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_80438EC call_chatbox_setflags_3e_chatbox_80438EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_80438EC){R1};
}

typedef struct {
    u32 r4, r5;
} call_chatbox_8040DBC_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_8040DBC has no typed C interface yet */
static inline call_chatbox_8040DBC_result_chatbox_80438EC call_chatbox_8040DBC_chatbox_80438EC(void) {
    GUEST_CALL(chatbox_8040DBC);
    return (call_chatbox_8040DBC_result_chatbox_80438EC){R4, R5};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
    bool c, v;
} call_PlaySoundEffect_result_chatbox_80438EC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_80438EC call_PlaySoundEffect_chatbox_80438EC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_80438EC){R1, R2, R3,  R4,           R5,
                                                         R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r4, r6, r7;
} call_chatbox_8040A9A_result;
/* register form: generated wrapper: chatbox_8040A9A has no typed C interface yet */
static inline call_chatbox_8040A9A_result call_chatbox_8040A9A(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_8040A9A);
    return (call_chatbox_8040A9A_result){R2, R4, R6, R7};
}

typedef struct {
    u32 r1;
} call_chatbox_clearFlags_3e_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_80438EC call_chatbox_clearFlags_3e_chatbox_80438EC(u32 r0,
                                                                                                           u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_80438EC){R1};
}

typedef struct {
    u32 r1, r2;
} call_chatbox_clear_eFlags2009F38_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result_chatbox_80438EC call_chatbox_clear_eFlags2009F38_chatbox_80438EC(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result_chatbox_80438EC){R1, R2};
}

typedef struct {
    u32 r1, r2;
} call_chatbox_set_eFlags2009F38_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_set_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_set_eFlags2009F38_result_chatbox_80438EC call_chatbox_set_eFlags2009F38_chatbox_80438EC(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_set_eFlags2009F38);
    return (call_chatbox_set_eFlags2009F38_result_chatbox_80438EC){R1, R2};
}

#define CHATBOX_CHOICE_VALUES  0x4C /* per-slot value (0..3) picked by each choice */
#define CHATBOX_CURSOR_SFX     0x6C
#define CHATBOX_CONFIRM_SFX    0x6E
#define CHATBOX_CHOICE_TABLE   0xA0  /* 0x10 bytes per cursor position */
#define CHATBOX_SUBTITLES      0x154 /* 0xC bytes per subtitle entry */
#define CHATBOX_SUBTITLE_COUNT 0x1CC

/* Values left for the caller. The C/V flags are those of flagA + flagB. */
typedef struct {
    u32 r1, r2, r3, r4, r6, r7;
    u32 flagA, flagB;
} ChoiceMenuResult;

/* register form: the IWRAM renderer is called through its address with arguments in r0-r3 and r6,
 * and r4-r7 must survive the call. */
static void render_subtitle_gfx(u32 value, u32 line, u32 gfx) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;

    R0 = 1;
    R1 = value;
    R2 = line;
    R3 = A_chatbox_renderLineSubtitleGfx_03007038 + 1;
    R6 = gfx;
    GUEST_CALL_ADDR(R3);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* D-pad moves the cursor between choices; each table entry holds one target nibble per direction.
 * Returns the value left in r6: the 0xF0 D-pad mask if a direction was pressed, otherwise the
 * last button mask that was tested. */
static u32 move_choice_cursor_chatbox_80438EC(Chatbox *chatbox, u32 neighbors) {
    u32 keys = chatbox->JoypadDown;
    const u16 *button = word_8043A48; /* Up, Down, Left, Right */
    u32 mask = 0;
    s32 shift;

    for (shift = 12; shift >= 0; shift -= 4, button += 1) {
        u32 target, previous;

        mask = *button;
        if (!(mask & keys)) {
            continue;
        }

        chatbox->JoypadDown = keys & ~0xF0;
        target = (neighbors >> shift) & 0xF;
        previous = chatbox->ChoiceCursorPos;
        chatbox->ChoiceCursorPos = target;
        if (target != previous) {
            call_PlaySoundEffect_chatbox_80438EC(chatbox->CursorSoundId, CHATBOX_CURSOR_SFX);
        }
        return 0xF0;
    }
    return mask;
}

/* Run one frame of a chatbox option menu: move the cursor, cycle the selected option's value,
 * redraw the value subtitles, and handle A (confirm) / Start. */
static ChoiceMenuResult update_option_menu(Chatbox *chatbox, u32 scriptCursor) {
    ChoiceMenuResult result;
    u32 choiceEntry, r2, value, held, entry, line, lineCount, glyph, state, keys;

    call_chatbox_setflags_3e_chatbox_80438EC(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, (u32)(uintptr_t)chatbox);
    call_chatbox_8040DBC_chatbox_80438EC();

    choiceEntry = CHATBOX_CHOICE_TABLE + (u32)chatbox->ChoiceCursorPos * 0x10;
    result.r6 = move_choice_cursor_chatbox_80438EC(chatbox, LD16((u32)(uintptr_t)chatbox + choiceEntry + 4));
    result.r7 = choiceEntry + 8;
    chatbox->ChoiceCursorPos = chatbox->ChoiceCursorPos;

    /* redraw the cursor using the tile offset of the entry we started on */
    chatbox->TileBufferOffset = LD32((u32)(uintptr_t)chatbox + choiceEntry + 8);
    chatbox->PrintLine = (u32)chatbox->PrintLine - 2;
    r2 = call_chatbox_8040A9A((u32)(uintptr_t)chatbox).r2;
    chatbox->PrintLine = (u32)chatbox->PrintLine + 2;

    /* Down/Up cycle the selected option's value through 0..3 */
    value = LD8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES + (u32)chatbox->ChoiceCursorPos);
    held = eToolkit.JoypadPtr->LowSensitivityHeld;
    if (held & (0x80 | 0x40)) {
        if (held & 0x80) {
            value = (s32)value >= 1 ? value - 1 : 3;
        } else {
            value = (s32)(value + 1) <= 3 ? value + 1 : 0;
        }
        call_PlaySoundEffect_chatbox_80438EC(chatbox->CursorSoundId, r2);
        ST8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES + (u32)chatbox->ChoiceCursorPos, value);
    }

    /* draw the current value of every option */
    entry = (u32)(uintptr_t)chatbox + CHATBOX_SUBTITLES;
    line = 0;
    do {
        u32 slot = LD8(entry);

        if (slot == 0) {
            glyph = byte_8043A54[LD8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES)];
        } else {
            glyph = LD8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES + slot);
        }
        glyph += 1;
        render_subtitle_gfx(glyph, line, (LD32(entry + 4) << 2) + byte_803FCE4[2]);
        entry += 0xC;
        line++;
        lineCount = LD32((u32)(uintptr_t)chatbox + CHATBOX_SUBTITLE_COUNT);
    } while ((s32)line < (s32)lineCount);

    result.r1 = glyph;
    result.r2 = line;
    result.r3 = lineCount;
    result.r4 = scriptCursor;

    /* flags of "state - 1" */
    state = chatbox->CommandState;
    result.flagA = state;
    result.flagB = 0xFFFFFFFF;

    if (state != 1) {
        /* first frame: only draw, take input from the next one */
        chatbox->CommandState = 1;
        return result;
    }

    if (chatbox->JumpTableOffset_11 != 0) {
        chatbox->CurrLine = 0;
        chatbox->DroppedName = 0;
    }

    keys = chatbox->JoypadPressed;
    if (keys & 1) {
        /* A: confirm and resume the text script */
        call_PlaySoundEffect_chatbox_80438EC(chatbox->Unk_6E, line);
        call_chatbox_clearFlags_3e_chatbox_80438EC(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, (u32)(uintptr_t)chatbox);
        call_chatbox_clear_eFlags2009F38_chatbox_80438EC(7);
        call_chatbox_set_eFlags2009F38_chatbox_80438EC(chatbox->ChoiceCursorPos);
        chatbox->CommandState = 0;
        chatbox->WaitTimer = 0;
        chatbox->PrintDelay = 4;
        call_chatbox_set_eFlags2009F38_chatbox_80438EC(0x20);

        result.r1 = CHATBOX_CONFIRM_SFX;
        result.r4 = scriptCursor + 2; /* advance the script cursor */
        result.flagA = scriptCursor;
        result.flagB = 2;
        return result;
    }

    result.r1 = 8;
    if (keys & 8) {
        /* Start: just the cursor sound */
        call_PlaySoundEffect_result_chatbox_80438EC sound =
            call_PlaySoundEffect_chatbox_80438EC(chatbox->CursorSoundId, line);

        result.r1 = CHATBOX_CURSOR_SFX;
        /* operands whose sum reproduces the C/V left by the sound call */
        if (sound.c) {
            result.flagA = sound.v ? 0x80000000 : 0xFFFFFFFF;
            result.flagB = sound.v ? 0x80000000 : 1;
        } else {
            result.flagA = sound.v ? 0x7FFFFFFF : 0;
            result.flagB = sound.v ? 1 : 0;
        }
    }
    return result;
}

/* chatbox_80438EC(r4 = script cursor, r5 = chatbox) -> r0 = 0, r1-r4, r6, r7, flags */
Next chatbox_80438EC(void) {
    ChoiceMenuResult result = update_option_menu(G(Chatbox, R5), R4);
    SET_FLAGS_ADD(result.flagA, result.flagB);
    SET_FLAGS_NZ(R0 = 0);
    R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = result.r4, R6 = result.r6, R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_8043A5C ── */
/* Script command handler for the navi-customizer / key-item commands.
 * The command byte selects:
 *   0x1B: give navi-cust programs (plays a sound first), 5-byte command
 *   0x1C: take navi-cust programs, 5-byte command
 *   0x1D: give a key item by alliance slot, on navi-cust programs (plays a sound first), 5-byte command
 *   else: compare a key item count against the wanted count and jump to one of
 *         three script IDs (equal / greater / less), or skip 8 bytes
 *         if the chosen target is 0xFF. */

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 give_program_with_context(u32 lookup_key, u32 lookup_ctx, u32 quantity);
TakeItemResult remove_program_items(u32 program, u32 variant, u32 count);
void give_key_item_by_alliance(u32 table, u32 alliance, u32 item, u32 caller_object, u32 caller_input, u32 context,
                               u32 state, u32 data);
sub_803D138_out do_key_item_sequence(u32 alliance, u32 search_arg);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    COMMAND_GIVE_PROGRAMS = 0x1B,
    COMMAND_TAKE_PROGRAMS = 0x1C,
    COMMAND_GIVE_BY_ALLIANCE = 0x1D,
    NAVI_CUST_ITEM_BASE = 0x90,
    FROM_TEXT_PARAMS = 0xFF, /* the value comes from the chatbox text params */
    NO_BRANCH_SCRIPT = 0xFF,
    PROGRAM_COMMAND_LENGTH = 5,
    CHECK_COMMAND_LENGTH = 8,
    BRANCH_IF_EQUAL = 4, /* positions of the target script IDs in the command */
    BRANCH_IF_GREATER = 5,
    BRANCH_IF_LESS = 6,
    BRANCH_COUNT = 3
};

/* Script command bytes, layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 Command;
    u8 Program;
    u8 Count; /* programs to give or take, or the count to compare with */
    union {
        u8 Variant;                     /* give / take commands */
        u8 BranchScripts[BRANCH_COUNT]; /* check command */
    } u;
    u8 CheckVariant; /* check command */
} NaviCustCommand;

/* Runs one command and returns the new script cursor. leftover_value and take_status
 * receive the values that the handler leaves behind for its caller. */
static u32 run_navi_cust_command(NaviCustCommand *script, Chatbox *chatbox, u32 *leftover_value, u32 *take_status,
                                 u32 caller_joypad, u32 context, u32 state, u32 data) {
    u32 command = script->Command;

    if (command == COMMAND_GIVE_PROGRAMS) {
        play_sound_effect(SOUND_UNK_73, *leftover_value);
        u32 program = script->Program;
        if (program == FROM_TEXT_PARAMS) {
            program = chatbox->TextParam3 - NAVI_CUST_ITEM_BASE;
        }
        u32 variant = script->u.Variant;
        if (variant == FROM_TEXT_PARAMS) {
            variant = chatbox->TextParam4;
        }
        u32 amount = script->Count;
        *leftover_value = amount;
        give_program_with_context(program + NAVI_CUST_ITEM_BASE, variant, amount);
        return (uintptr_t)script + PROGRAM_COMMAND_LENGTH;
    }

    if (command == COMMAND_TAKE_PROGRAMS) {
        u32 program = script->Program + NAVI_CUST_ITEM_BASE;
        TakeItemResult taken = remove_program_items(program, script->u.Variant, script->Count);
        *leftover_value = taken.keyItems;
        *take_status = taken.result;
        return (uintptr_t)script + PROGRAM_COMMAND_LENGTH;
    }

    if (command == COMMAND_GIVE_BY_ALLIANCE) {
        play_sound_effect(SOUND_UNK_73, *leftover_value);
        u32 program = script->Program + NAVI_CUST_ITEM_BASE;
        u32 variant = script->u.Variant;
        u32 amount = script->Count;
        *leftover_value = amount;
        give_key_item_by_alliance(program, variant, amount, (uintptr_t)chatbox, caller_joypad, context, state, data);
        return (uintptr_t)script + PROGRAM_COMMAND_LENGTH;
    }

    /* Key item count check: branch on equal, greater or less */
    u32 program = script->Program + NAVI_CUST_ITEM_BASE;
    sub_803D138_out check = do_key_item_sequence(program, script->CheckVariant);
    s32 count = check.owned_flag;
    s32 wanted = script->Count;
    u32 branch;
    if (count == wanted) {
        branch = BRANCH_IF_EQUAL;
    } else if (count > wanted) {
        branch = BRANCH_IF_GREATER;
    } else {
        branch = BRANCH_IF_LESS;
    }

    u32 target = script->u.BranchScripts[branch - BRANCH_IF_EQUAL];
    *leftover_value = branch;
    if (target == NO_BRANCH_SCRIPT) {
        return (uintptr_t)script + CHECK_COMMAND_LENGTH;
    }

    u32 unused_out;
    return (uintptr_t)chatbox_config(chatbox, target, &unused_out);
}

/* chatbox_8043A5C(r4 = script cursor, r5 = chatbox) -> r0 = 1, r4 = new cursor */
Next chatbox_8043A5C(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R4 = run_navi_cust_command(G(NaviCustCommand, R4), G(Chatbox, R5), &R2, &R3, R7, R9, R11, R12);
    R0 = 1;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_8045ED0 ── */
/* chatbox_8045ED0(r0 = index) -> r0
 * Returns the byte at byte_8043CA4[index]. r1 is only borrowed for the table
 * address and is restored by the original's pop, so the port leaves it alone. */
u32 chatbox_lookup_byte(u32 index) {
    return byte_8043CA4[index];
}

/* chatbox_8045ED0: 08045ED0-08045EDC THUMB, bn6f chatbox.s:11001 */
Next chatbox_8045ED0(void) {
    R0 = chatbox_lookup_byte(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_storeWord_8045EDC ── */
/* Store a word in the active chatbox's text parameter buffer. */
CutsceneState *chatbox_store_word(u32 slot_index, u32 value, CutsceneState *caller_state) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 *text_params = &chatbox->TextParam1;

    text_params[slot_index] = value;
    return caller_state;
}

Next chatbox_storeWord_8045EDC(void) {
    R5 = (u32)(uintptr_t)chatbox_store_word(R0, R1, G(CutsceneState, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_8045EEC ── */
/* Read one of the chatbox's 32-bit text parameters. The parameters are consecutive
 * words starting at TextParam1. Returns the selected word. */
u32 chatbox_entry(u32 index) {
    return (&eToolkit.ChatboxPtr->TextParam1)[index];
}

/* chatbox_8045EEC(r0 = index) -> r0 = chatbox text parameter */
Next chatbox_8045EEC(void) {
    R0 = chatbox_entry(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_setTextParams_8045EFC ── */
/* Store four text parameters into the chatbox owned by the toolkit.
 * The original's push/pop of its saved registers is not reproduced; the adapter
 * leaves those registers alone, so the caller sees them unchanged. */
void chatbox_set_text_params(u32 text_param1, u32 text_param2, u32 param_c, u32 text_param4) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = text_param1;
    chatbox->TextParam2 = text_param2;
    chatbox->TextParam3 = param_c;
    chatbox->TextParam4 = text_param4;
}

/* chatbox_setTextParams_8045EFC(params from the first four argument registers) */
Next chatbox_setTextParams_8045EFC(void) {
    chatbox_set_text_params(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── chatbox_getWords4CTo58_8045F0C ── */
/* The four chatbox words at offsets 0x4C..0x58, which chatbox_getWords4CTo58_8045F0C returns in r0..r3. */
typedef struct {
    u32 word_4C;
    u32 word_50;
    u32 word_54;
    u32 word_58;
} ChatboxWords;

/* Read the chatbox pointer from the toolkit, then its four words. */
static ChatboxWords read_chatbox_words(void) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    ChatboxWords words;
    words.word_4C = chatbox->TextParam1;
    words.word_50 = chatbox->TextParam2;
    words.word_54 = chatbox->TextParam3;
    words.word_58 = chatbox->TextParam4;
    return words;
}

/* chatbox_getWords4CTo58_8045F0C(void) -> r0..r3 = chatbox words 0x4C..0x58 (no flags) */
Next chatbox_getWords4CTo58_8045F0C(void) {
    ChatboxWords words = read_chatbox_words();
    R0 = words.word_4C;
    R1 = words.word_50;
    R2 = words.word_54;
    R3 = words.word_58;
    RETURN_TO_CALLER();
}

/* ── chatbox_set_eFlags2009F38 ── */
/* Set the bits in `bits` in the eFlags2009F38 word (read-modify-write).
 * The original saves and restores the scratch registers, so nothing is returned. */
void chatbox_or_eFlags2009F38(u32 bits) {
    u32 event_flags = eFlags2009F38;
    eFlags2009F38 = event_flags | bits;
}

/* chatbox_set_eFlags2009F38(r0 = bits): r1, r2 and flags are left unchanged */
Next chatbox_set_eFlags2009F38(void) {
    chatbox_or_eFlags2009F38(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_clear_eFlags2009F38 ── */
/* Clear the bits given in mask from the eFlags word at 0x02009F38. Returns the new word value. */
u32 clear_eflags_bits(u32 mask) {
    /* The header declares no global for this chatbox/event flag word */
    u32 flags = eFlags2009F38;
    u32 remaining = flags & ~mask;
    eFlags2009F38 = remaining;
    return remaining;
}

/* chatbox_clear_eFlags2009F38(mask = bits to clear); r1/r2 preserved */
Next chatbox_clear_eFlags2009F38(void) {
    u32 remaining = clear_eflags_bits(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_mask_eFlags2009F38 ── */
/* Read the chatbox/cutscene event flag bits selected by the mask. */
u32 chatbox_mask_eFlags(u32 flag_mask) {
    /* EFlags2009F38 is not declared as a global in the header */
    return flag_mask & eFlags2009F38;
}

/* (r0 = flag mask) -> r0 = masked flag; nz set from the result. r1 is left untouched. */
Next chatbox_mask_eFlags2009F38(void) {
    R0 = chatbox_mask_eFlags(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_GetState_8045F4C ── */
/* Low three bits of the flags word hold the chatbox state. */
enum { CHATBOX_STATE_MASK = 7 };

/* Chatbox state: the low three bits of the eFlags2009F38 word. */
u32 chatbox_get_state(void) {
    return eFlags2009F38 & CHATBOX_STATE_MASK;
}

/* chatbox_GetState_8045F4C(void) -> r0 = state; N/Z set from r0; r1 is preserved. */
Next chatbox_GetState_8045F4C(void) {
    R0 = chatbox_get_state();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_resetAndClearBuffers_8045F60 ── */
void zero_fill_by_eight_words(u32 dest, u32 size);

enum {
    CHATBOX_BUFFER_BYTES = 0xF00 /* bytes wiped in each of the two graphics buffers */
};

/* Clear the chatbox's tile-buffer state, then zero-fill its two graphics buffers. */
void chatbox_clear_buffers(Chatbox *chatbox) {
    chatbox->TileBufferOffset = 0;
    chatbox->PrintLine = 0;
    chatbox->ResetFlag = 0;
    chatbox->TextDrawBitPos = 0;

    zero_fill_by_eight_words(A_unk_200BEA0, CHATBOX_BUFFER_BYTES);
    zero_fill_by_eight_words(A_dword_200CDA0, CHATBOX_BUFFER_BYTES);
}

/* chatbox_resetAndClearBuffers_8045F60(r5 = chatbox) */
Next chatbox_resetAndClearBuffers_8045F60(void) {
    chatbox_clear_buffers(G(Chatbox, R5));
    RETURN_TO_CALLER();
}
