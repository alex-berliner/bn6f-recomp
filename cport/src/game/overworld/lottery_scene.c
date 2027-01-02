/*
 * overworld/lottery_scene.c
 * The lottery number scene and the talk around it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_setupSceneOnEventF5_809A950 ── */
u32 spawn_emotion_records(EmotionRecord *record);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

enum {
    SCENE_SPRITES_X = -48,
    SCENE_SPRITES_Y = 0x58,
    SCENE_FIRST_SPRITE_ID = 0,
    SCENE_FIRST_ENTRY = 0,
    SCENE_ENTRY_THIRD_VALUE = 0,
};

/* If event flag F5 is set, reset the object's state byte, spawn the records listed at
 * byte_809A898, set up the three table entries from the object's two stored values and
 * place sprite ID range 3. Returns 0 if that was done. If the flag is clear, returns 1
 * and reports the flag's bit and byte address; otherwise those two are not written. */
static u32 setup_scene_on_event_f5(Rec_setup_scene_on_event_f5_object *object, u32 objectAddress, u32 *flagMask,
                                   u32 *flagAddress) {
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_F5 >> 8, EVENT_F5 & 0xFF);
    if ((flag.value & flag.mask) == 0) {
        *flagMask = flag.mask;
        *flagAddress = flag.address;
        return 1;
    }

    object->unk_04 = 0;
    spawn_emotion_records(byte_809A898);
    set_fields_in_three_entries(object->unk_7C, object->unk_80, SCENE_FIRST_ENTRY, SCENE_ENTRY_THIRD_VALUE);
    setPositionForIdRange3(SCENE_SPRITES_X, SCENE_SPRITES_Y, SCENE_FIRST_SPRITE_ID, objectAddress);
    return 0;
}

/* battle_setupSceneOnEventF5_809A950(r5 = object) -> r0, with NZ set from it */
Next battle_setupSceneOnEventF5_809A950(void) {
    u32 object = R5;
    R0 = setup_scene_on_event_f5(G(Rec_setup_scene_on_event_f5_object, object), object, &R1, &R3);
    R5 = object;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_scriptStepSlideSpriteTriple ── */
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
EStructLastValues update_estruct_sprites(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_battle_scriptStepSlideSpriteTriple(void) {
    run_all_update_handlers();
}

enum {
    SLIDE_STEP = 0x10,     /* progress added per call */
    SLIDE_END = 0x60,      /* progress at which the slide stops */
    SLIDE_X_ORIGIN = 0x30, /* sprite X is progress minus this */
    SLIDE_SPRITE_Y = 0x58,
    SLIDE_FIRST_SPRITE_ID = 0,    /* first of the three sprites that slide */
    SLIDE_DONE_EVENT_FLAG = 0xF5, /* event flag that ends the script step */
};

typedef struct {
    u32 done;        /* 1 once the event flag is set, else 0 */
    u32 flagMask;    /* the flag's bit, as the flag test leaves it */
    u32 flagAddress; /* address of the flag's byte, as the flag test leaves it */
} SlideStepResult;

/* Slide three sprites one step further in from the left, then update entities and sprites.
 * `step` is the script step's state: +4 slide progress, +5 and +6 values taken from the
 * chatbox on a step that would overshoot the end. */
static SlideStepResult step_slide_sprite_triple(Rec_step_slide_sprite_triple_step *step) {
    s32 progress = (u32)step->unk_04 + SLIDE_STEP;

    if (progress > SLIDE_END) {
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        step->unk_06 = chatbox->TextParam1;
        step->unk_05 = chatbox->TextParam2;
        progress = SLIDE_END;
    }
    step->unk_04 = progress;

    /* the last argument is only handed back by the callee and is not used here */
    setPositionForIdRange3(progress - SLIDE_X_ORIGIN, SLIDE_SPRITE_Y, SLIDE_FIRST_SPRITE_ID, 0);
    call_entity_runAllUpdateHandlers_80465BC_battle_scriptStepSlideSpriteTriple();
    update_estruct_sprites();

    EventFlagByte flag = story_flag_test_from_immediate(SLIDE_DONE_EVENT_FLAG >> 8, SLIDE_DONE_EVENT_FLAG & 0xFF);
    SlideStepResult result;
    result.done = (flag.value & flag.mask) != 0;
    result.flagMask = flag.mask;
    result.flagAddress = flag.address;
    return result;
}

/* battle_scriptStepSlideSpriteTriple(r5 = script step state, r10 = toolkit)
 * -> nz (Z clear when flag 0xF5 is set) */
Next battle_scriptStepSlideSpriteTriple(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    SlideStepResult result = step_slide_sprite_triple(G(Rec_step_slide_sprite_triple_step, R5));
    R0 = result.done, R1 = result.flagMask, R3 = result.flagAddress;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A9CC ── */
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    SLIDE_SPEED = 0x10,    /* drop of the slide offset per frame */
    SLIDE_X_OFFSET = 0x30, /* the group comes to rest this far left of x = 0 */
    SPRITE_GROUP_Y = 0x58,
    SLIDE_SIGNAL_CHATBOX_FLAG = 0x80 /* chatbox event flag reported to the caller */
};

/* Per-frame step of a sliding sprite group. The slide offset counts down to 0
 * and the group's x position follows it, ending at -SLIDE_X_OFFSET.
 * Battle entities and sprites keep updating meanwhile.
 * Returns 1 if the signal chatbox flag is set, else 0. */
static u32 update_sliding_sprites(CutsceneState *state, u32 preserved_value, EStructLastValues *sprite_values) {
    s32 slide = state->CutsceneParam32 - SLIDE_SPEED;
    if (slide < 0) {
        slide = 0;
    }
    state->CutsceneParam32 = slide;

    setPositionForIdRange3(slide - SLIDE_X_OFFSET, SPRITE_GROUP_Y, 0, preserved_value);
    run_all_update_handlers();
    *sprite_values = update_estruct_sprites();

    if (chatbox_mask_eFlags(SLIDE_SIGNAL_CHATBOX_FLAG) == 0) {
        return 0;
    }
    return 1;
}

/* sub_809A9CC(r5 = state) -> nz */
Next sub_809A9CC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    EStructLastValues sprite_values;
    R0 = update_sliding_sprites(G(CutsceneState, R5), R5, &sprite_values);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── scenario_resetEffectsAndStartPetEffect_809AA04 ── */
void init_effect_state(void);
InitStruct2001010Flags init_work_area(bool carry, bool overflow);
void clear_effect_active_flag(void);
u32 ack_new_flag_byte(void);
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);

enum {
    PET_EFFECT_AFTER_RESET = 1, /* PET effect started once the scripted-effect state is reset */
};

/* Reset the scripted-effect (cutscene) state: initialise the effect state, clear its work area, active
 * flag and new-flag byte, then run the PET effect. */
static void reset_effect_state_and_start_pet_effect(u32 sound_arg, bool carry, bool overflow) {
    init_effect_state();
    init_work_area(carry, overflow);
    clear_effect_active_flag();
    ack_new_flag_byte();
    do_pet_effect(PET_EFFECT_AFTER_RESET, sound_arg);
}

/* scenario_resetEffectsAndStartPetEffect_809AA04() -> Z set (the original ends with r0 = 0); the callee-saved registers are kept for the caller */
Next scenario_resetEffectsAndStartPetEffect_809AA04(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    reset_effect_state_and_start_pet_effect(R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── pet_endState ── */
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
u32 set_effect_bit_if_active(u32 caller_value);
u32 set_flag2001010_bit7(u32 current_value);
void reset_entity_records(void);

enum {
    PET_END_TEXT_SCRIPT = 0xA /* entry of the archive run when the PET state ends */
};

/* pet_endState (0809AAB8): end-of-PET-screen cleanup.
 * Clears the PET effect, marks the active effect states, runs the closing text
 * script, resets the battle-overlay scene records, then clears the byte at +8
 * of the cutscene state. */
static void end_pet_state(CutsceneState *cutscene, u16 *text_archive, u32 sound_arg) {
    do_pet_effect(0, sound_arg);
    u32 carried_value = set_effect_bit_if_active(0);
    set_flag2001010_bit7(carried_value);
    chatbox_runScript_impl(text_archive, PET_END_TEXT_SCRIPT);
    reset_entity_records();

    /* The header struct has only padding at this offset. */
    ((Rec_battle_resetEStructRecords_8046664_result_r5 *)cutscene)->unk_08 = 0;
}

/* pet_endState(r2 = doPETEffect sound argument, r5 = cutscene state) -> nz; r1-r3 as the last callee leaves them */
Next pet_endState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    end_pet_state(G(CutsceneState, R5), G(u16, A_eTextScript2033404), R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepScriptAdvance ── */
u32 chatbox_mask_eFlags(u32 flag_mask);

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* chatbox_stepScriptAdvance (0809AADC): advance the chatbox's text-script step.
 * Returns 0 when a script was started, 1 when the chatbox-active flag is clear.
 * The caller reads the Z flag from the result. */
enum {
    CHATBOX_ACTIVE_FLAG = 0x8, /* bit of the chatbox event flag word */
    ADVANCE_SCRIPT = 0xC,      /* script queued when the chatbox state is 0 */
    BUSY_SCRIPT = 0xB,         /* script queued again while the chatbox is busy */
    NEXT_CONTROLLER_STATE = 8,
    EVENT_1725_HIGH = 0x17, /* EVENT_1725 is passed as two bytes */
    EVENT_1725_LOW = 0x25
};

/* second_value and flag_byte_address are further outputs: each is written only on the
 * paths that set it here, otherwise it keeps what is already there. */
static u32 chatbox_step_script_advance(Rec_chatbox_step_script_advance_chatbox *chatbox, u16 *text_archive,
                                       u32 *second_value, u32 *flag_byte_address) {
    if (chatbox_mask_eFlags(CHATBOX_ACTIVE_FLAG) == 0) {
        /* Chatbox-active flag clear: nothing to do this frame. */
        return 1;
    }

    if (call_chatbox_GetState_8045F4C() == 0) {
        /* Start the follow-up script, set the chatbox byte, clear EVENT_1725 and advance the controller. */
        *second_value = ADVANCE_SCRIPT;
        chatbox_runScript_impl(text_archive, ADVANCE_SCRIPT);
        chatbox->unk_08 = 1;
        EventFlagByte event_flag = story_flag_clear_from_immediate(EVENT_1725_HIGH, EVENT_1725_LOW);
        chatbox->unk_84 = NEXT_CONTROLLER_STATE;
        *second_value = offsetof(Rec_chatbox_step_script_advance_chatbox, unk_84);
        *flag_byte_address = event_flag.address;
        return 0;
    }

    /* Otherwise queue the busy script again and clear the chatbox byte. */
    *second_value = BUSY_SCRIPT;
    chatbox_runScript_impl(text_archive, BUSY_SCRIPT);
    chatbox->unk_08 = 0;
    return 0;
}

/* chatbox_stepScriptAdvance: inputs r5 r10 lr; outputs nz r1 r2 r3 r4 r5 r7 */
Next chatbox_stepScriptAdvance(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = chatbox_step_script_advance(G(Rec_chatbox_step_script_advance_chatbox, R5), G(u16, A_eTextScript2033404), &R1,
                                     &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_lotteryStep_809AB20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    bool z;
} call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20
call_TestEventFlagFromImmediate_battle_lotteryStep_809AB20(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20){result.mask,
                                                                               (result.value & result.mask) == 0};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_lotteryStep_809AB20(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

SecretCodeResult check_secret_code_ow_checkSecretCode(u8 *input);

GiveChipsResult give_chips_keeping_status(u32 chipIdx, u32 codeLetter, u32 count, u32 priorStatus);
/* generated wrapper: GiveChips calls its typed function give_chips_keeping_status directly (C values, no guest registers) */
static inline void call_GiveChips(u32 chipIdx, u32 codeLetter, u32 count) {
    give_chips_keeping_status(chipIdx, codeLetter, count, 0);
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

u32 give_item_GiveItem(u32 item_id, u32 quantity);

u32 lookup_id_pair(u32 id);
/* generated wrapper: get_valueFromIdPairTable calls its typed function lookup_id_pair directly (C values, no guest registers) */
static inline u32 call_get_valueFromIdPairTable(u32 id) {
    return lookup_id_pair(id);
}

u32 give_program_with_context(u32 lookup_key, u32 lookup_ctx, u32 quantity);

#define JOYPAD_B_BUTTON 0x02

enum { CODE_WINS = 1, CODE_ALTERNATE_REPLY = 2 };
enum { PRIZE_KEY_ITEM = 1, PRIZE_ITEM = 2, PRIZE_NAVICUST_PROGRAM = 3 }; /* otherwise: a chip */

/* event flag 1725, as the two bytes the test takes */
enum { CANCEL_ALLOWED_FLAG_HIGH = 0x17, CANCEL_ALLOWED_FLAG_LOW = 0x25 };

/* states of the lottery entry */
enum { LOTTERY_STATE_START = 0, LOTTERY_STATE_REPLY = 1, LOTTERY_STATE_PRIZE = 3, LOTTERY_STATE_CANCELLED = 4 };

/* scripts of the lottery text archives */
enum { CANCEL_SCRIPT = 0x0B, WRONG_CODE_SCRIPT = 0x0D, ALTERNATE_REPLY_SCRIPT = 0x14, PRIZE_SCRIPT = 0x0E };

/* message about the prize, kept for the prize script */
enum { MESSAGE_CHIP = 0x0F, MESSAGE_ITEM_ADDED = 0x11, MESSAGE_ITEM_NOT_ADDED = 0x12, MESSAGE_NAVICUST_PROGRAM = 0x13 };

enum { CODE_ENTERED_FLAG_MASK = 8 };
enum { ENTERED_CODE_WORDS = 2 }; /* the player's code is 8 bytes */

/* Show a lottery message; the entry is then finished (nothing left to wait for). */
static u32 finish_with_script(u16 *archive, u32 script) {
    chatbox_runScript_impl(archive, script);
    return 0;
}

/* One frame of the lottery number entry. Returns 1 while still waiting for the code,
 * 0 once the entry is cancelled or the code has been checked. */
static u32 lottery_step(Rec_lottery_step_lottery *lottery, u32 lottery_address, u32 sound_param, u32 script_position,
                        u32 give_context, u32 give_extra, u32 give_link) {
    /* With event flag 1725 set, B cancels the entry. */
    call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20 cancel_flag =
        call_TestEventFlagFromImmediate_battle_lotteryStep_809AB20(CANCEL_ALLOWED_FLAG_HIGH, CANCEL_ALLOWED_FLAG_LOW);

    if (!cancel_flag.z) {
        u32 countdown = lottery->unk_84;
        if (countdown != 0) {
            lottery->unk_84 = countdown - 1;
        }

        if (eToolkit.JoypadPtr->Pressed & JOYPAD_B_BUTTON) {
            lottery->unk_08 = LOTTERY_STATE_CANCELLED;
            call_PlaySoundEffect(SOUND_UNSELECT_68, sound_param);
            return finish_with_script(eTextScript2033404, CANCEL_SCRIPT);
        }
    }

    /* Wait until the chatbox reports that the code has been entered. */
    if (call_chatbox_mask_eFlags2009F38_battle_lotteryStep_809AB20(CODE_ENTERED_FLAG_MASK)) {
        return 1;
    }

    /* Check a copy of the two words typed by the player. */
    u32 entered_code[ENTERED_CODE_WORDS] = {eToolkit.ChatboxPtr->TextParam1, eToolkit.ChatboxPtr->TextParam2};
    SecretCodeResult code = check_secret_code_ow_checkSecretCode((u8 *)entered_code);
    lottery->unk_78 = code.event_flag;

    if (code.status == CODE_ALTERNATE_REPLY) {
        u32 waiting = finish_with_script(eTextScript2033404, ALTERNATE_REPLY_SCRIPT);
        lottery->unk_08 = LOTTERY_STATE_REPLY;
        return waiting;
    }
    if (code.status != CODE_WINS) {
        u32 waiting = finish_with_script(eTextScript2033404, WRONG_CODE_SCRIPT);
        lottery->unk_08 = LOTTERY_STATE_REPLY;
        return waiting;
    }

    /* Winning code: hand out the prize. */
    u32 prize_type = code.value_a;
    u32 prize_id = code.value_b;
    u32 prize_variant = code.value_c;
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = prize_id;
    chatbox->TextParam2 = prize_variant;

    u32 message;
    u32 next_state = LOTTERY_STATE_PRIZE;

    if (prize_type == PRIZE_KEY_ITEM) {
        give_item_GiveItem(prize_id, 1);
        message = call_get_valueFromIdPairTable(prize_id);
    } else if (prize_type == PRIZE_ITEM) {
        if (give_item_GiveItem(prize_id, 1) == 0) {
            message = MESSAGE_ITEM_ADDED;
        } else {
            message = MESSAGE_ITEM_NOT_ADDED;
            next_state = LOTTERY_STATE_START;
        }
    } else if (prize_type == PRIZE_NAVICUST_PROGRAM) {
        chatbox->TextParam1 = prize_id;
        give_program_with_context(prize_id, prize_variant, 1);
        message = MESSAGE_NAVICUST_PROGRAM;
    } else {
        lottery->unk_7C = prize_id;
        lottery->unk_80 = prize_variant;
        lottery->unk_06 = 0;
        lottery->unk_05 = 0;
        call_GiveChips(prize_id, prize_variant, 1);
        call_decompAndCopyData(A_dword_809AC2C); /* load the chip prize graphics */
        message = MESSAGE_CHIP;
    }

    lottery->unk_74 = message;
    lottery->unk_08 = next_state;
    return finish_with_script(TextScriptLottery86C67E4, PRIZE_SCRIPT);
}

/* battle_lotteryStep_809AB20(r5 = lottery state) -> Z set when the entry is finished */
Next battle_lotteryStep_809AB20(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7, saved_r6 = R6;
    u32 waiting = lottery_step(G(Rec_lottery_step_lottery, R5), R5, R2, R7, R9, R11, R12);
    SET_FLAGS_NZ(waiting);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── get_valueFromIdPairTable ── */
enum {
    ID_PAIR_SIZE = 2,
    ID_PAIR_TERMINATOR = 0xFF,
    ID_PAIR_DEFAULT_VALUE = 0x1A,
};

/* Return the value for the first matching ID, or the default at the end of the table. */
u32 lookup_id_pair(u32 id) {
    for (const u8 *entry = byte_809AC68;; entry += ID_PAIR_SIZE) {
        u8 key = entry[0];
        u8 value = entry[1];

        if (key == ID_PAIR_TERMINATOR) {
            return ID_PAIR_DEFAULT_VALUE;
        }
        if (key == id) {
            return value;
        }
    }
}

/* get_valueFromIdPairTable(r0 = id) -> r0 */
Next get_valueFromIdPairTable(void) {
    R0 = lookup_id_pair(R0);
    RETURN_TO_CALLER();
}

/* ── lottery_clearFlagAndRunScript_809AC70 ── */
EventFlagByte story_flag_clear(u32 flag);

/* Clear the lottery's event flag, then run its result text script from the lottery archive. */
static u32 lottery_clear_flag_and_run_script(Rec_lottery_clear_flag_and_run_script_lottery_state *lottery_state) {
    story_flag_clear(lottery_state->unk_78);                                 /* event flag to clear */
    chatbox_runScript_impl(TextScriptLottery86C67E4, lottery_state->unk_74); /* script index to run */
    return 0;
}

/* lottery_clearFlagAndRunScript_809AC70: r5 = lottery state; returns r0 = 0 */
Next lottery_clearFlagAndRunScript_809AC70(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = lottery_clear_flag_and_run_script(G(Rec_lottery_clear_flag_and_run_script_lottery_state, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── npc_lotteryTalkStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_npc_lotteryTalkStep(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

/* npc_lotteryTalkStep: 0809AC88-0809ACA4 THUMB, bn6f asm28_0.s:2653.
 * Starts the lottery NPC's talk script, then sets the NPC's state byte to
 * 0x1C if the NPC's script index is 0xF afterwards, else 0. */

#define LOTTERY_SCRIPT_INDEX_DONE 0xF /* script index that selects the 0x1C state */
#define LOTTERY_STATE_DONE        0x1C

static void lottery_npc_talk_step(OverworldNPCObject *npc) {
    /* Run the lottery talk script from the NPC's current script index. */
    call_chatbox_runScript_npc_lotteryTalkStep(TextScriptLottery86C67E4, npc->Unk_74);

    /* Read the script index again, since the script may have changed it. */
    u32 state = (npc->Unk_74 == LOTTERY_SCRIPT_INDEX_DONE) ? LOTTERY_STATE_DONE : 0;

    /* The member name for the state byte is assumed: it was not in the supplied definitions. */
    npc->CurState = state;
}

Next npc_lotteryTalkStep(void) {
    u32 npc_addr = R5;
    lottery_npc_talk_step(G(OverworldNPCObject, npc_addr));
    R5 = npc_addr; /* the script call overwrites it */
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectAndPlaceSprite_809ACA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

enum { SPRITE_GROUP_X = -48, SPRITE_GROUP_Y_battle_resetObjectAndPlaceSprite_809ACA4 = 0x58 };

/* Resets the flag byte of the object, reloads the spawn table, reapplies the
 * object's two table fields, and moves the sprite group to a fixed position. */
static void reset_object_and_place_sprite(Rec_reset_object_and_place_sprite_object *object, u32 object_address) {
    /* Clear the flag byte. */
    object->unk_04 = 0;

    /* Load the spawn table and set up its entries. Must run before the
     * fields below are read, since the call may change them. */
    call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_809AA24);

    set_fields_in_three_entries(object->unk_7C, object->unk_80, 0, 0);

    /* Place the three sprites starting at id 0. */
    setPositionForIdRange3(SPRITE_GROUP_X, SPRITE_GROUP_Y_battle_resetObjectAndPlaceSprite_809ACA4, 0, object_address);
}

/* battle_resetObjectAndPlaceSprite_809ACA4(r5 = object) -> r0 = 0, flags set from r0 */
Next battle_resetObjectAndPlaceSprite_809ACA4(void) {
    u32 object = R5;
    reset_object_and_place_sprite(G(Rec_reset_object_and_place_sprite_object, object), object);
    R5 = object;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_animateWindowOpen ── */
void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC(void) {
    run_all_update_handlers();
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
EStructLastValues update_estruct_sprites(void);

/* Chatbox open-window animation, one frame. The chatbox's open progress advances
 * by CHATBOX_OPEN_STEP. While it is at most CHATBOX_OPEN_MAX, store it and slide
 * the three window sprites; once past it, copy the two text parameters from the
 * toolkit's chatbox into the record and pin progress at the maximum. Then run the
 * per-frame entity and eStruct sprite updates. */
enum {
    CHATBOX_OPEN_STEP = 0x10,      /* progress added each frame */
    CHATBOX_OPEN_MAX = 0x60,       /* progress of the fully open window */
    CHATBOX_SLIDE_Y = 0x58,        /* sprite Y passed to the slide call */
    CHATBOX_SLIDE_X_ORIGIN = 0x30, /* subtracted from progress for the slide X */
    CHATBOX_FIRST_SPRITE_ID = 0    /* first of the three window sprites */
};

static u32 chatbox_stepOpenAnimation(Rec_chatbox_stepOpenAnimation_chatbox *chatbox, u32 preservedValue) {
    u32 progress = chatbox->unk_04 + CHATBOX_OPEN_STEP;
    u32 result;

    if (progress <= CHATBOX_OPEN_MAX) {
        chatbox->unk_04 = progress;
        setPositionForIdRange3(progress - CHATBOX_SLIDE_X_ORIGIN, CHATBOX_SLIDE_Y, CHATBOX_FIRST_SPRITE_ID,
                               preservedValue);
        result = 1;
    } else {
        Chatbox *owner = eToolkit.ChatboxPtr;
        chatbox->unk_06 = owner->TextParam1;
        chatbox->unk_05 = owner->TextParam2;
        chatbox->unk_04 = CHATBOX_OPEN_MAX;
        result = 0;
    }

    call_entity_runAllUpdateHandlers_80465BC();
    update_estruct_sprites();
    return result;
}

/* chatbox_animateWindowOpen: 0809ACD0-0809AD0C THUMB
 * inputs r5 (chatbox), r10 (ctx); returns 1 (still opening) or 0 in r0 */
Next chatbox_animateWindowOpen(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    u32 result = chatbox_stepOpenAnimation(G(Rec_chatbox_stepOpenAnimation_chatbox, R5), R5);
    R0 = result;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_updateSlideInCutscene ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    SLIDE_STEP_sprite_updateSlideInCutscene = 16, /* how far the slide-in offset closes each frame */
    SLIDE_SPRITE_X_ORIGIN = 48,                   /* sprite x is the offset minus this */
    SLIDE_SPRITE_Y_sprite_updateSlideInCutscene = 0x58,
    SLIDE_FIRST_SPRITE_ID_sprite_updateSlideInCutscene = 0,
    CHATBOX_REPORT_FLAG = 0x80 /* chatbox flag reported to the caller */
};

/* Close the cutscene's slide-in offset by one step (clamped at 0),
 * then reposition the sprite group from it. */
static void slide_in_step(CutsceneState *cutscene, u32 preservedValue) {
    s32 offset = cutscene->CutsceneParam32 - SLIDE_STEP_sprite_updateSlideInCutscene;

    if (offset < 0) {
        offset = 0;
    }
    cutscene->CutsceneParam32 = offset;
    setPositionForIdRange3(offset - SLIDE_SPRITE_X_ORIGIN, SLIDE_SPRITE_Y_sprite_updateSlideInCutscene,
                           SLIDE_FIRST_SPRITE_ID_sprite_updateSlideInCutscene, preservedValue);
}

/* While EVENT_F5 is set, slide the sprites in. Then run the entity and
 * e-structure update handlers and report the chatbox flag. */
static bool update_slide_in_cutscene(CutsceneState *cutscene, u32 preservedValue) {
    bool out;
    EventFlagByte event = story_flag_test_from_immediate(0, EVENT_F5);

    if (event.value & event.mask) {
        slide_in_step(cutscene, preservedValue);
    }

    run_all_update_handlers();
    update_estruct_sprites();
    out = chatbox_mask_eFlags(CHATBOX_REPORT_FLAG) != 0;
    return out;
}

Next sprite_updateSlideInCutscene(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7, saved8 = R8, saved9 = R9, saved12 = R12;
    bool res = update_slide_in_cutscene(G(CutsceneState, R5), R5);
    R0 = res;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7, R8 = saved8, R9 = saved9, R12 = saved12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
