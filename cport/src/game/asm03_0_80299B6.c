/*
 * asm03_0_80299B6.c: readable functions of bn6f asm03_0.s, 0x080299B6-0x0802F2C8, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_getPrepStatus_80299B6 ── */
/* Preparation status codes returned in R0. Names are provisional, chosen from the
 * branches that produce them. */
enum { PREP_STATUS_NONE = 0, PREP_STATUS_PENDING = 8, PREP_STATUS_READY = 9, PREP_STATUS_BLOCKED = 0xD };

/* Prep state that enables the status lookup. Other prep states exit early. */
#define PREP_STATE_LOOKUP 0xA

/* Aux value left behind after each lookup path. */
#define AUX_AFTER_MODE_1      0x48
#define AUX_AFTER_MODE_2_PLUS 0x49

/* Returns the navi-cust battle preparation status for the given battle object.
 * aux_out reports the final value of the auxiliary slot the original leaves behind:
 * unchanged (aux_in) on the early-exit paths, 0x48 after the mode-1 path,
 * 0x49 after the mode-2+ path. */

PrepResult get_prep_status(BattleObject *battle_obj, u32 aux_in) {
    PrepResult result;

    u8 prep_state = battle_obj->Param4;
    if (prep_state != PREP_STATE_LOOKUP) {
        /* Early exit: only the prep state byte was examined; aux value untouched. */
        result.status = PREP_STATUS_NONE;
        result.aux_out = aux_in;
        return result;
    }

    u8 prep_mode = battle_obj->CurState;
    if (prep_mode == 0) {
        result.status = PREP_STATUS_PENDING;
        result.aux_out = aux_in;
        return result;
    }

    if (prep_mode == 1) {
        /* Mode 1: only the first slot byte (the low byte of ZVelocity) is read. */
        result.aux_out = AUX_AFTER_MODE_1;
        u8 slot0 = battle_obj->ZVelocity;
        result.status = (slot0 != 0) ? PREP_STATUS_PENDING : PREP_STATUS_BLOCKED;
        return result;
    }

    /* Mode 2 or higher: read both slot bytes. Slot 1 is the byte at offset 0x49,
     * which is the second byte of ZVelocity. */
    result.aux_out = AUX_AFTER_MODE_2_PLUS;
    u8 slot0 = battle_obj->ZVelocity;
    u8 slot1 = battle_obj->ZVelocity >> 8;

    if (slot0 == 0) {
        /* (0, 1) -> none, otherwise (0, not 1) -> blocked */
        result.status = (slot1 == 1) ? PREP_STATUS_NONE : PREP_STATUS_BLOCKED;
    } else if (slot0 == 1 && slot1 == 0) {
        result.status = PREP_STATUS_READY;
    } else {
        result.status = PREP_STATUS_PENDING;
    }
    return result;
}

/* battle_getPrepStatus_80299B6(battle object pointer in R5, aux value in R3) -> R0 = prep status,
 * R3 = aux value left behind by the lookup */
Next battle_getPrepStatus_80299B6(void) {
    PrepResult result = get_prep_status(G(BattleObject, R5), R3);
    R0 = result.status;
    R3 = result.aux_out;
    RETURN_TO_CALLER();
}

/* ── battleTutorial_getMessageId ── */
/* Battle tutorial phases and text message ids. */
enum {
    TUTORIAL_PHASE_NO_MESSAGE = 0x0B, /* phase: tutorial case that shows no message */
    TUTORIAL_PHASE_CASE_A = 0x0A,     /* phase: tutorial case with its own text */
    TUTORIAL_MSG_CASE_A = 0x25,       /* text message id: tutorial case A */
    TUTORIAL_MSG_DEFAULT = 0x24,      /* text message id: all other phases */
};

/* Battle tutorial message chooser.
 * Reads the battle state's phase byte (which selects the tutorial case) and its
 * beast-out flag (which suppresses the message when set).
 * Returns which text message to show:
 *   phase TUTORIAL_PHASE_NO_MESSAGE -> 0 (no message)
 *   phase TUTORIAL_PHASE_CASE_A     -> TUTORIAL_MSG_CASE_A if the flag is clear, else 0
 *   any other phase                 -> TUTORIAL_MSG_DEFAULT if the flag is clear, else 0
 */
u32 battleTutorial_pick_message(BattleState *battle_state) {
    u32 phase = battle_state->BattlePhase;

    /* phase TUTORIAL_PHASE_NO_MESSAGE: this tutorial case shows no message */
    if (phase == TUTORIAL_PHASE_NO_MESSAGE) {
        return 0;
    }

    /* phase TUTORIAL_PHASE_CASE_A: tutorial case with its own text message */
    if (phase == TUTORIAL_PHASE_CASE_A) {
        if (battle_state->RegularChipPending != 0) {
            return 0;
        }
        return TUTORIAL_MSG_CASE_A;
    }

    /* all other phases: default tutorial text message */
    if (battle_state->RegularChipPending != 0) {
        return 0;
    }
    return TUTORIAL_MSG_DEFAULT;
}

/* Adapter: battle state pointer arrives in R5, message id is returned in R0. */
Next battleTutorial_getMessageId(void) {
    R0 = battleTutorial_pick_message(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tutorialCheckEmotionMsg ── */
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor);

/* Named constants for the tutorial check. */
enum {
    TUTORIAL_ACTOR_TYPE = 0x0B,    /* actor type byte (+7) that qualifies for the tutorial */
    TUTORIAL_EMOTION_MSG_ID = 0x26 /* tutorial emotion message script id */
};

/* What the tutorial check hands back: the message id (0 when none applies)
 * and the actor's object address. */

/* Check whether a tutorial emotion message should be shown for the battle
 * actor: only when its type byte is TUTORIAL_ACTOR_TYPE and the emotion lookup
 * reports a zero Beast Out counter does it return TUTORIAL_EMOTION_MSG_ID;
 * otherwise it returns 0. The actor's address is returned unchanged. */
TutorialEmotionCheck tutorialCheckEmotionMsg(BattleObject *actor) {
    TutorialEmotionCheck check;
    BattleEmotion lookup;

    check.message = 0;
    check.actorAddr = (uintptr_t)actor;
    if (actor->Param4 != TUTORIAL_ACTOR_TYPE) {
        return check;
    }

    lookup = battle_getActorEmotion((Rec_battle_getActorEmotion_actor *)actor);
    if (lookup.beastOutCounter != 0) {
        return check;
    }

    check.message = TUTORIAL_EMOTION_MSG_ID;
    return check;
}

/* battle_tutorialCheckEmotionMsg(r5 = actor object, r10 = battle context) -> r0, r5 */
Next battle_tutorialCheckEmotionMsg(void) {
    TutorialEmotionCheck check = tutorialCheckEmotionMsg(G(BattleObject, R5));
    R0 = check.message;
    R5 = check.actorAddr;
    RETURN_TO_CALLER();
}

/* ── t1_checkCustomChipMsg ── */
enum {
    TUTORIAL_HINT_MESSAGE_ID = 4, /* message shown by the custom menu tutorial hint */
    HINT_SUPPRESSING_INDEX = 0x54 /* object index value for which no hint is shown */
};

/* Tutorial hint check for the first battle tutorial custMenu. Returns the hint
 * message id when the battle phase byte is 1, the object's wobble/effect timer
 * byte is zero, and the object's index byte is not the suppressing value; otherwise 0. */
u32 tutorial_hint_message_id(BattleObject *battle_object) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    if (battle_state->BattlePhase != 1) {
        return 0;
    }
    if (battle_object->WobbleOrEffectTimer != 0) {
        return 0;
    }
    if (battle_object->Index == HINT_SUPPRESSING_INDEX) {
        return 0;
    }
    return TUTORIAL_HINT_MESSAGE_ID;
}

/* t1_checkCustomChipMsg(r5 = battle object) -> r0 */
Next t1_checkCustomChipMsg(void) {
    R0 = tutorial_hint_message_id(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── firstBattleTutorial_step_8029A56 ── */
/* register form: calls battle_getObjectStatusCode_8029AAA outside this file, which has no typed C interface yet */
static u32 sub_8029AAA_register_form(void) {
    GUEST_CALL(battle_getObjectStatusCode_8029AAA);
    return R0;
}

/* register form: calls entity_getActionIndex_8029ADA outside this file, which has no typed C interface yet */
static u32 sub_8029ADA_register_form(void) {
    GUEST_CALL(entity_getActionIndex_8029ADA);
    return R0;
}

/* register form: calls returnZero_8029B16 outside this file, which has no typed C interface yet */
static u32 sub_8029B16_register_form(void) {
    GUEST_CALL(returnZero_8029B16);
    return R0;
}

/* register form: calls chatbox_runScript outside this file, which has no typed C interface yet */
static void chatbox_runScript_register_form(u32 script_archive, u32 script_idx) {
    R0 = script_archive;
    R1 = script_idx;
    GUEST_CALL(chatbox_runScript);
}

/* Drive one step of the first-battle tutorial chatbox.
 * Reads the driver state at (obj + 0xC). When the state is 0/1/3, the matching
 * predicate (battle_getObjectStatusCode_8029AAA/ADA/B16) is consulted; a non-zero result runs the
 * tutorial script indexed by `state` from TextScriptFirstBattleTutorials, then
 * stores the current chatbox state byte into offset 0xD, sets the new state to
 * 0x34 and clears the timer at offset 0x2. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void driver_step_inner(S20364C0 *obj) {
    u32 step = obj->FirstBattleTutorialStep;

    /* 0xFF (idle) and any unhandled state: nothing to do. */
    if (step == 0xFF) {
        return;
    }

    u32 next_step;
    switch (step) {
    case 0:
        next_step = sub_8029AAA_register_form();
        break;
    case 1:
        next_step = sub_8029ADA_register_form();
        break;
    case 3:
        next_step = sub_8029B16_register_form();
        break;
    default:
        return;
    }

    if (next_step == 0) {
        return;
    }

    /* Look up the script archive pointer, then run the script. */
    u32 archive_entry = (u32)(uintptr_t)TextScriptFirstBattleTutorials[step];
    chatbox_runScript_register_form(archive_entry, next_step);

    /* Snapshot the chatbox state byte, set new state to 0x34, clear timer. */
    u8 prev_state = obj->CustMenuState;
    obj->Unk_0d = prev_state;
    obj->CustMenuState = 0x34;
    obj->StateHandledAndCustMenuStep = 0;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void driver_step(S20364C0 *obj) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)obj;
    driver_step_inner(obj);
    R5 = kept_r5;
}

Next firstBattleTutorial_step_8029A56(void) {
    driver_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getObjectStatusCode_8029AAA ── */
/* Battle object mode byte values (+7) that share a status code. */
enum {
    OBJ_MODE_PRIMARY = 0,
    OBJ_MODE_SECONDARY = 2,
    OBJ_MODE_SPECIAL = 0xA,
};

/* Battle object sub-state byte values (+8) that the status code depends on. */
enum {
    OBJ_STATE_ACTIVE = 1,
    OBJ_STATE_ABOVE_LIMIT_BASE = 2, /* states above this are "other" */
};

/* Status codes returned to the battle logic. */
enum {
    STATUS_CODE_CLEAR = 0,
    STATUS_CODE_ACTIVE_PRIMARY = 9,
    STATUS_CODE_INACTIVE_PRIMARY = 0xE,
    STATUS_CODE_SPECIAL = 0x10,
    STATUS_CODE_DEFAULT = 0x16,
};

/* Compute a status code for a battle object from its mode byte and its current-state byte.
 * Mode 0 or 2: 9 if the state is 1, else 14.
 * Mode 10: 16.
 * Other modes: 0 if the state is greater than 2, else 22. */
u32 get_battle_object_status_code(BattleObject *obj) {
    u8 mode = obj->Param4;    /* mode byte */
    u8 state = obj->CurState; /* sub-state byte */

    if (mode == OBJ_MODE_PRIMARY || mode == OBJ_MODE_SECONDARY) {
        return (state == OBJ_STATE_ACTIVE) ? STATUS_CODE_ACTIVE_PRIMARY : STATUS_CODE_INACTIVE_PRIMARY;
    }

    if (mode == OBJ_MODE_SPECIAL) {
        return STATUS_CODE_SPECIAL;
    }

    /* Other modes: check whether the state is past the limit */
    return (state > OBJ_STATE_ABOVE_LIMIT_BASE) ? STATUS_CODE_CLEAR : STATUS_CODE_DEFAULT;
}

/* battle_getObjectStatusCode_8029AAA(battle object ptr) -> status code */
Next battle_getObjectStatusCode_8029AAA(void) {
    R0 = get_battle_object_status_code(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── entity_getActionIndex_8029ADA ── */
/* Cursor positions and selection limit, and the action index each case gives. */
enum {
    CURSOR_LAST_SPECIAL_POS = 0xA,
    SELECTION_LIMIT = 2,

    ACTION_INDEX_NONE = 0,
    ACTION_INDEX_POS0_ONE_SELECTED = 5,
    ACTION_INDEX_POS1_BELOW_LIMIT = 6,
    ACTION_INDEX_POS1_AT_LIMIT = 0xA,
    ACTION_INDEX_LAST_SPECIAL_POS = 0xF,
    ACTION_INDEX_OTHER_POS_BELOW_LIMIT = 7
};

/* Maps the chip select cursor position and the number of chips selected to an
 * action index. The selection count is read only on the paths that use it.
 * Returns ACTION_INDEX_NONE when no case matches. */
u32 action_index_for_entity(S20364C0 *entity) {
    u32 cursor_pos = entity->ChipSelectCursorPos;

    if (cursor_pos == 0) {
        /* Only exactly one selected chip gives an action here. */
        if (entity->NumChipsSelected == 1) {
            return ACTION_INDEX_POS0_ONE_SELECTED;
        }
        return ACTION_INDEX_NONE;
    }

    if (cursor_pos == 1) {
        u32 num_selected = entity->NumChipsSelected;
        if (num_selected < SELECTION_LIMIT) {
            return ACTION_INDEX_POS1_BELOW_LIMIT;
        }
        if (num_selected == SELECTION_LIMIT) {
            return ACTION_INDEX_POS1_AT_LIMIT;
        }
        return ACTION_INDEX_NONE;
    }

    if (cursor_pos == CURSOR_LAST_SPECIAL_POS) {
        return ACTION_INDEX_LAST_SPECIAL_POS;
    }

    /* Any other position gives an action only below the selection limit. */
    if (entity->NumChipsSelected >= SELECTION_LIMIT) {
        return ACTION_INDEX_NONE;
    }
    return ACTION_INDEX_OTHER_POS_BELOW_LIMIT;
}

/* entity_getActionIndex_8029ADA: r5 = entity pointer -> r0 = action index */
Next entity_getActionIndex_8029ADA(void) {
    R0 = action_index_for_entity(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── returnZero_8029B16 ── */
/* returnZero_8029B16: stub that just returns 0 in r0. */
u32 sub_8029B16_body(void) {
    return 0;
}

Next returnZero_8029B16(void) {
    R0 = sub_8029B16_body();
    RETURN_TO_CALLER();
}

/* ── battleTutorial_first_checkTextStep_8029B1C ── */
/*
 * First-battle tutorial chatbox trigger (r5 = tutorial work struct):
 *   +0x01  state/timer byte
 *   +0x02  u16 timer
 *   +0x0C  current tutorial step
 *   +0x0D  saved copy of the state byte, written when text starts
 *
 * Depending on the current step, a step checker decides whether a text
 * script should play now and returns its index (0 = nothing to show).
 * When a script plays, the task is handed over to its post-text wait
 * state and 1 is returned; otherwise 0.
 */

/* register form: calls battleTutorial_first_getStepTextValue_8029B86 outside this file, which has no typed C interface yet */
static u32 step0_script_index(void) {
    GUEST_CALL(battleTutorial_first_getStepTextValue_8029B86);
    return R0;
}

/* register form: calls battleTutorial_firstCheckStepFlag outside this file, which has no typed C interface yet */
static u32 step1_script_index(void) {
    GUEST_CALL(battleTutorial_firstCheckStepFlag);
    return R0;
}

/* register form: calls battleTutorial_firstGetStepScriptId outside this file, which has no typed C interface yet */
static u32 step3_4_script_index(void) {
    GUEST_CALL(battleTutorial_firstGetStepScriptId);
    return R0;
}

/* register form: calls battleTutorial_firstCheckTextTrigger outside this file, which has no typed C interface yet */
static u32 step6_script_index(void) {
    GUEST_CALL(battleTutorial_firstCheckTextTrigger);
    return R0;
}

/* register form: calls chatbox_runScript outside this file, which has no typed C interface yet */
static void chatbox_show_script(u32 archive, u32 script_idx) {
    R0 = archive;
    R1 = script_idx;
    GUEST_CALL(chatbox_runScript);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static u32 tutorial_text_update_inner(S20364C0 *work) {
    u32 step = work->FirstBattleTutorialStep;
    u32 script;

    switch (step) {
    case 0:
        script = step0_script_index();
        break;
    case 1:
        script = step1_script_index();
        break;
    case 3:
    case 4:
        script = step3_4_script_index();
        break;
    case 6:
        script = step6_script_index();
        break;
    default:
        /* Step 0xFF (tutorial finished) and unknown steps have no text;
         * the original branches to a shared return-0 epilogue here. */
        return 0;
    }

    if (script == 0) {
        return 0;
    }

    /* The table at TextScriptFirstBattleTutorials holds one text archive
     * per step; the checker picked the script inside that archive. */
    chatbox_show_script((u32)(uintptr_t)TextScriptFirstBattleTutorials[step], script);

    /* Save the old state byte and put the task into its post-text wait. */
    work->Unk_0d = work->CustMenuState;
    work->CustMenuState = 0x34;
    work->StateHandledAndCustMenuStep = 0;
    return 1;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 tutorial_text_update(S20364C0 *work) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)work;
    u32 closed_result = tutorial_text_update_inner(work);
    R5 = kept_r5;
    return closed_result;
}

Next battleTutorial_first_checkTextStep_8029B1C(void) {
    R0 = tutorial_text_update(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleTutorial_first_getStepTextValue_8029B86 ── */
enum {
    SELECTED_SLOT = 8, /* record byte: the slot in use, 1 or 2; 0 is none */
    SLOT_COUNT = 2,
    SLOT_STATES = 71,      /* record bytes from here + 1: the state of each slot */
    SLOT_STATE_SECOND = 2, /* the other state besides 0 that gives a value */
    VALUE_PER_SLOT = 5,
};

/* Scaled slot value for the record at r5 (battleTutorial_first_getStepTextValue_8029B86, shared with loc_8029BA8).
 * selector = record[8]; valid only when 1..2. state = record[0x47 + selector] must be 0 or 2,
 * then the value is selector * 5 + 5. Otherwise 0. force_zero is the loc_8029BA8 entry,
 * which returns 0 without reading memory. */
u32 scaled_slot_value(u8 *record, bool force_zero) {
    u32 selector;
    u32 state;

    if (force_zero) {
        return 0;
    }

    selector = record[SELECTED_SLOT];
    if (selector == 0 || selector > SLOT_COUNT) {
        return 0;
    }

    state = record[SLOT_STATES + selector];
    if (state != 0 && state != SLOT_STATE_SECOND) {
        return 0;
    }

    return (selector + 1) * VALUE_PER_SLOT;
}

/* battleTutorial_first_getStepTextValue_8029B86(r5 = record) -> r0 */
Next battleTutorial_first_getStepTextValue_8029B86(void) {
    R0 = scaled_slot_value(G(u8, R5), false);
    RETURN_TO_CALLER();
}

/* loc_8029BA8(r5 = record) -> r0 = 0, popping the {lr} pushed by the caller */
Next loc_8029BA8(void) {
    R0 = scaled_slot_value(G(u8, R5), true);
    RETURN_POP_FRAME(0);
}

/* ── battleTutorial_firstCheckStepFlag ── */
enum {
    ONE_CHIP_SELECTED = 1,
    TWO_CHIPS_SELECTED = 2,
    /* result codes of the first tutorial check */
    FIRST_CHECK_ONE_CHIP_CODE = 0xB,
    FIRST_CHECK_TWO_CHIPS_CODE = 0xC
};

/* Per-step flags of the tutorial object, indexed by the number of chips selected; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x47];
    u8 StepFlag[TWO_CHIPS_SELECTED + 1];
} FirstCheckStepFlags;

/* Returns the first-check step code for the tutorial object, or 0 if none applies.
 * One selected chip yields its code when that step's flag is clear; two yield theirs when the flag is set. */
u32 first_check_step_flag_result(S20364C0 *tutorial) {
    u32 chips_selected = tutorial->NumChipsSelected;

    if (chips_selected == 0 || chips_selected > TWO_CHIPS_SELECTED) {
        return 0;
    }

    u32 flag = ((FirstCheckStepFlags *)tutorial)->StepFlag[chips_selected];

    if (chips_selected == ONE_CHIP_SELECTED) {
        return (flag == 0) ? FIRST_CHECK_ONE_CHIP_CODE : 0;
    }

    /* two chips selected */
    return (flag == 1) ? FIRST_CHECK_TWO_CHIPS_CODE : 0;
}

/* battleTutorial_firstCheckStepFlag(r5 = tutorial object) -> r0 */
Next battleTutorial_firstCheckStepFlag(void) {
    R0 = first_check_step_flag_result(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleTutorial_firstGetStepScriptId ── */
enum {
    TUTORIAL_FIRST_STEP_SCRIPT = 0x27, /* chatbox script of the first tutorial step */
    TUTORIAL_NO_SCRIPT = 0             /* no text to show */
};

/* battleTutorial_firstGetStepScriptId: returns the first tutorial step's script
 * when exactly one chip is selected, otherwise no script. */
u32 first_get_step_script_id(S20364C0 *object) {
    if (object->NumChipsSelected == 1) {
        return TUTORIAL_FIRST_STEP_SCRIPT;
    }
    return TUTORIAL_NO_SCRIPT;
}

/* battleTutorial_firstGetStepScriptId(object) -> chatbox script ID */
Next battleTutorial_firstGetStepScriptId(void) {
    R0 = first_get_step_script_id(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleTutorial_firstCheckTextTrigger ── */
enum {
    TUTORIAL_TEXT_SKIP_PHASE = 0x54, /* JumpOffset01 value during which no tutorial text is shown */
    TUTORIAL_TEXT_TRIGGER = 5        /* result that makes the tutorial run its text entry */
};

/* Returns TUTORIAL_TEXT_TRIGGER when the first battle tutorial should show its
 * text: no chips are selected, an action is pending, and the battle is not at the
 * skipped jump offset. Otherwise returns 0. */
u32 first_check_text_trigger(S20364C0 *object) {
    if (object->NumChipsSelected != 0) {
        return 0;
    }
    if (object->CrossChosen == 0) {
        return 0;
    }
    if (object->CustMenuState == TUTORIAL_TEXT_SKIP_PHASE) {
        return 0;
    }
    return TUTORIAL_TEXT_TRIGGER;
}

/* battleTutorial_firstCheckTextTrigger(r5 = object) -> r0 */
Next battleTutorial_firstCheckTextTrigger(void) {
    R0 = first_check_text_trigger(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectAnimTick_8029C08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r6, r7;
} call_fifo_pushRecord16_8009FF8_result;
/* register form: generated wrapper: fifo_pushRecord16_8009FF8 has no typed C interface yet */
static inline call_fifo_pushRecord16_8009FF8_result call_fifo_pushRecord16_8009FF8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(fifo_pushRecord16_8009FF8);
    return (call_fifo_pushRecord16_8009FF8_result){R4, R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_sprite_setAffineTransform_802FE7A_result;
/* register form: generated wrapper: sprite_setAffineTransform_802FE7A has no typed C interface yet */
static inline call_sprite_setAffineTransform_802FE7A_result call_sprite_setAffineTransform_802FE7A(u32 r0, u32 r1,
                                                                                                   u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_setAffineTransform_802FE7A);
    return (call_sprite_setAffineTransform_802FE7A_result){
        R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battleObject_chipSelectAnimTick_8029C08 (0x08029C08) Queues the chip-select pulse sprite record,
 * then advances the pulse phase and, for phases 1..0x13, applies the affine transform for the current
 * step. */

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj) {
    ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 res;
    u8 jumpOffset;
    u32 y = 0;
    u32 attr;
    u8 actor, phase;
    u32 idx;
    u8 table0, table1;

    jumpOffset = obj->CustMenuState;

    if (jumpOffset != 0x48 && jumpOffset != 0x44) {
        y = eToolkit.RenderInfoPtr->BG2ScrollX;
        if (y > 0x67) {
            /* Off the bottom of the visible range: nothing to queue. */
            res.r0 = jumpOffset;
            res.keep_r0 = 0;
            res.r1 = y;
            res.keep_r1 = 0;
            res.flag_lhs = y;
            res.flag_rhs = 0x67;
            return res;
        }
    }

    /* Y position in bits 16..24 on top of the fixed attribute bits. */
    attr = (((0x57 - y) & 0x1FF) << 16) + 0x800001FC;

    actor = obj->ActorIndex;
    phase = obj->PulsePhase;

    /* Pulse wobble: nudge the Y field by one or two steps depending on the phase. */
    if (phase >= 2 && phase <= 6) {
        attr -= 1;
        if (phase >= 3 && phase <= 4) {
            attr -= 1;
        }
    }
    if (phase >= 5 && phase <= 11) {
        attr += 0x10000;
    }
    if (phase >= 2 && phase <= 3) {
        attr -= 0x10000;
    }

    attr |= actor << 25;

    call_fifo_pushRecord16_8009FF8(attr, 0xB782, 1, 0);

    /* Re-read the phase: the queue call may have run other code. */
    phase = obj->PulsePhase;

    res.r0 = 0;
    res.keep_r0 = 0;
    res.r1 = 0;
    res.keep_r1 = ~0u;
    res.flag_lhs = 0;
    res.flag_rhs = 0;

    if (phase == 0) {
        return res;
    }

    if (phase >= 0x14) {
        /* Pulse finished: reset the phase and stop. */
        obj->PulsePhase = 0;
        return res;
    }

    /* Advance the phase and apply this step's affine transform. */
    obj->PulsePhase = phase + 1;

    idx = (phase - 1) << 1;
    table0 = byte_8029CAC[idx];
    table1 = byte_8029CAC[idx + 1];

    call_sprite_setAffineTransform_802FE7A(table0, table1, table1, actor);

    res.keep_r0 = ~0u;
    res.keep_r1 = ~0u;
    return res;
}

Next battleObject_chipSelectAnimTick_8029C08(void) {
    ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 res =
        chip_select_tick_battleObject_chipSelectAnimTick_8029C08(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_redrawChipSlot_8029CD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
typedef struct {
    u32 offset;
    u32 tile_ptr;
} call_CopyBackgroundTiles_result;
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles_customScreen_redrawChipSlot_8029CD4(
    u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width, u32 height) {
    CopyTilesResult result =
        copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
    return (call_CopyBackgroundTiles_result){result.offset, result.tile_ptr};
}

enum {
    TILE_IDS_WIDTH = 15, /* size of the chip-slot tile-id table, in tiles */
    TILE_IDS_HEIGHT = 10,
    FIRST_SLOT_TILE_ROW = 3, /* where the first chip slot sits in that table */
    SLOT_TILE_COLUMN = 11,
    SLOT_TILE_COUNT = 4, /* tiles that make up one slot's graphic */
    SLOT_FIRST_TILE_ID = 0x89,
    UPLOAD_START_COLUMN = 0, /* where the table is copied to in the background */
    UPLOAD_START_ROW = 3,
    UPLOAD_TILE_BLOCK = 3
};

/* What the redraw leaves for its caller. If the upload is skipped, these are the skip flag
 * and the address of the slot's tile layout table; otherwise they come from the upload. */

/* Writes one chip slot's four tiles into the tile-id table, using the graphic picked by
 * `graphic`. When skip_upload is 0, also copies the table to its background tile block. */
ChipSlotRedraw redraw_chip_slot(u32 slot, u32 graphic, u32 skip_upload) {
    u32 first_tile_id = SLOT_FIRST_TILE_ID + (graphic << 1);
    u32 slot_cell = (((slot << 1) + FIRST_SLOT_TILE_ROW) * TILE_IDS_WIDTH) + SLOT_TILE_COLUMN;

    for (u32 i = 0; i < SLOT_TILE_COUNT; i++) {
        u16 byte_offset = byte_8029D18[i].unk_00;
        u16 tile_id = byte_8029D18[i].unk_02;
        unk_2035000[slot_cell + byte_offset / sizeof(u16)] = tile_id + first_tile_id;
    }

    ChipSlotRedraw result = {skip_upload, A_byte_8029D18};
    if (skip_upload == 0) {
        call_CopyBackgroundTiles_result upload = call_CopyBackgroundTiles_customScreen_redrawChipSlot_8029CD4(
            UPLOAD_START_COLUMN, UPLOAD_START_ROW, UPLOAD_TILE_BLOCK, A_customScreenChipSlotTileIds, TILE_IDS_WIDTH,
            TILE_IDS_HEIGHT);
        result.offset_or_flag = upload.offset;
        result.data_addr = upload.tile_ptr;
    }

    return result;
}

/* customScreen_redrawChipSlot_8029CD4(r0 = slot, r1 = graphic, r2 = skip_upload) -> r2 r3,
 * with r4-r6 preserved. */
Next customScreen_redrawChipSlot_8029CD4(void) {
    ChipSlotRedraw result = redraw_chip_slot(R0, R1, R2);
    R2 = result.offset_or_flag;
    R3 = result.data_addr;
    RETURN_TO_CALLER();
}

/* ── battle_endingBgUpdate_8029D34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3;
} call_battle_IsBattleEnding_800A97A_result;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result call_battle_IsBattleEnding_800A97A(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result){R0, R1, R3};
}

typedef struct {
    u32 r2, r3, r6, r7;
} call_sub_8029D80_result;
/* register form: generated wrapper: bg_call3005EbaFixedArgs_8029D80 has no typed C interface yet */
static inline call_sub_8029D80_result call_sub_8029D80(void) {
    GUEST_CALL(bg_call3005EbaFixedArgs_8029D80);
    return (call_sub_8029D80_result){R2, R3, R6, R7};
}

typedef struct {
    u32 r1, r2, r3, r6, r7;
} call_CopyBackgroundTiles_result_battle_endingBgUpdate_8029D34;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_endingBgUpdate_8029D34
call_CopyBackgroundTiles_battle_endingBgUpdate_8029D34(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_endingBgUpdate_8029D34){R1, R2, R3, R6, R7};
}

/* battle_endingBgUpdate_8029D34: once the battle is ending, redraw the ending
 * background tiles, choosing the path from the frame counter at object+0x40. */
void update_ending_background(Rec_update_ending_background_object *object) {
    if (call_battle_IsBattleEnding_800A97A().r0 == 0) {
        return;
    }

    u32 frame = object->unk_40 & 0x1F;
    if (frame < 0x1C) {
        call_CopyBackgroundTiles_battle_endingBgUpdate_8029D34(0xF, 4, 3, A_byte_8029D64, 7, 2);
    } else {
        call_sub_8029D80();
    }
}

Next battle_endingBgUpdate_8029D34(void) {
    /* The original pops r4, r5 and lr back off the stack. The wrapper calls
     * overwrite them, so save them here and restore them before returning. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_lr = LR;
    update_ending_background(G(Rec_update_ending_background_object, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── bg_call3005EbaFixedArgs_8029D80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r6, r7;
} call_call_sub_3005EBA_result_sub_8029D80;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_8029D80 call_call_sub_3005EBA_sub_8029D80(u32 r0, u32 r1, u32 r2, u32 r3,
                                                                                         u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_8029D80){R1, R2, R6, R7};
}

/* bg_call3005EbaFixedArgs_8029D80: 08029D80-08029D94 THUMB, bn6f asm03_0.s:8523.
 * Calls bg_fillTilemapRect_3005EBA with fixed parameters (0xF, 4, 3, 0, 7, 2).
 * Returns the callee's r2, r6, r7. The caller's r4 and r5 are restored,
 * since the original pops them back from the stack. */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
} probe_result;

static probe_result call_probe_with_fixed_params(u32 saved_r4, u32 saved_r5) {
    call_call_sub_3005EBA_result_sub_8029D80 res = call_call_sub_3005EBA_sub_8029D80(0xF, 4, 3, 0, 7, 2);
    probe_result out = {res.r2, saved_r4, saved_r5, res.r6, res.r7};
    return out;
}

Next bg_call3005EbaFixedArgs_8029D80(void) {
    probe_result res = call_probe_with_fixed_params(R4, R5);
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── beastsp_uploadBeastImageAndTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

#define BEAST_IMAGE_BYTES       0x240      /* 9x2 tiles, 4bpp */
#define BEAST_IMAGE_VRAM        0x0600A720 /* VRAM for the first slot's image */
#define BEASTS_PER_SET          5
#define SECOND_SET_MIN_SELECTOR 2 /* selectors from here on use the second set */
#define BEAST_TILEMAP_BG        3
#define BEAST_TILEMAP_X         1
#define BEAST_TILEMAP_Y         1
#define BEAST_WIDTH_TILES       9
#define BEAST_HEIGHT_TILES      2
#define BEAST_TILEMAP_BYTES     (BEAST_WIDTH_TILES * BEAST_HEIGHT_TILES * 2)

/* Show a beast's image in the given slot: queue its graphics for upload to VRAM,
 * then write the slot's 9x2 tile map. A high enough set_selector picks the
 * second set of five images. */
static void upload_beast_image_and_tiles(u32 slot, u32 beast, s32 set_selector) {
    u32 image = beast;
    if (set_selector >= SECOND_SET_MIN_SELECTOR) {
        image += BEASTS_PER_SET;
    }

    call_QueueEightWordAlignedGFXTransfer(A_beastSpImageGfx_86E7DCC + image * BEAST_IMAGE_BYTES,
                                          BEAST_IMAGE_VRAM + slot * BEAST_IMAGE_BYTES, BEAST_IMAGE_BYTES);

    /* each slot has its own tile ids and sits two tile rows below the previous one */
    call_CopyBackgroundTiles(BEAST_TILEMAP_X, BEAST_TILEMAP_Y + slot * BEAST_HEIGHT_TILES, BEAST_TILEMAP_BG,
                             A_byte_8029DF8 + slot * BEAST_TILEMAP_BYTES, BEAST_WIDTH_TILES, BEAST_HEIGHT_TILES);
}

/* beastsp_uploadBeastImageAndTiles(r0 = slot, r1 = beast, r2 = image set selector) */
Next beastsp_uploadBeastImageAndTiles(void) {
    upload_beast_image_and_tiles(R0, R1, (s32)R2);
    RETURN_TO_CALLER();
}

/* ── sprite_queueTileGfx ── */
/* Size of one tile in the sprite sheet and of the upload this function queues. */
enum { TILE_GFX_BYTES = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sprite_queueTileGfx(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* sprite_queueTileGfx: queue an 0x20-byte tile upload.
 * The source is tile `tileIndex` in the 0x20-byte-per-tile table at
 * A_spriteSheetTileGfx_86E944C; the destination is the fixed VRAM staging buffer
 * at A_unk_3001AA0. Registers r4-r6 are left as the callee set them. */
static void queue_tile_gfx(u32 tileIndex) {
    u32 srcAddr = A_spriteSheetTileGfx_86E944C + tileIndex * TILE_GFX_BYTES;
    u32 destAddr = A_unk_3001AA0;
    call_QueueEightWordAlignedGFXTransfer_sprite_queueTileGfx(srcAddr, destAddr, TILE_GFX_BYTES);
}

/* sprite_queueTileGfx(r0 = tile index) */
Next sprite_queueTileGfx(void) {
    queue_tile_gfx(R0);
    RETURN_TO_CALLER();
}

/* ── countUnmaskedEventFlags_8029EC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    EVENT_FLAG_TABLE_COUNT = 5, /* number of event flags in byte_8029F4C */
    MASK_FIRST_BIT = 5          /* mask bit of table entry 0 in dword_20349A0 */
};

/* Count the flags in the table that are set but not masked in dword_20349A0.
 * Bit (entry + MASK_FIRST_BIT) of the mask word hides table entry 'entry'.
 * Returns the number of unmasked, set flags. */
u32 count_unmasked_event_flags(void) {
    u32 count = 0;
    for (u32 entry = 0; entry < EVENT_FLAG_TABLE_COUNT; entry++) {
        u32 event_flag = byte_8029F4C[entry];
        if (call_TestEventFlag(event_flag)) {
            continue; /* flag is not set */
        }
        u32 masked_bit = 1u << (entry + MASK_FIRST_BIT);
        if (dword_20349A0 & masked_bit) {
            continue; /* flag is masked */
        }
        count++;
    }
    return count;
}

/* countUnmaskedEventFlags_8029EC8(-> r0) */
Next countUnmaskedEventFlags_8029EC8(void) {
    R0 = count_unmasked_event_flags();
    RETURN_TO_CALLER();
}

/* ── battle_buildSelectableNaviList_8029EF8 ── */
/* battle_buildSelectableNaviList_8029EF8: Build the list of selectable candidates into the caller's work area.
 *
 * Five candidates (index 0..4) are considered.  Candidate i is listed only when
 *  - its story event flag is set (flags 0xE7..0xEB, table at byte_8029F4C),
 *  - bit (5 + i) of the mask word at dword_20349A0 is clear, and
 *  - PET navi stats byte 0x17 does not name it as the active one (it reads 6 + i).
 * The n-th listed candidate writes its index to ListedIds[n] and 0 to ListedZero[n].
 * Returns how many candidates were listed.
 */

#define CANDIDATE_COUNT 5 /* one slot per candidate, indices 0..4 */

#define EVENT_FLAG_TABLE  byte_8029F4C  /* ROM table of the candidates' event flags */
#define EXCLUDE_MASK      dword_20349A0 /* RAM word: bit 5+index set = candidate unavailable */
#define EXCLUDE_MASK_BIT  5
#define ACTIVE_STATS_BYTE 0x17 /* PET navi stats byte reporting the active candidate */
#define ACTIVE_ID_BASE    6    /* ...as 6+index, i.e. 6..10 for candidates 0..4 */

/* The caller's work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u8 ListedIds[CANDIDATE_COUNT];  /* index of the n-th listed candidate */
    u8 ListedZero[CANDIDATE_COUNT]; /* parallel byte, always cleared to 0 */
} SelectableNaviList;

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u8 call_pet_navi_stats_byte(u32 navi, u32 stat) {
    NaviStatsByteResult result = find_curpet_navi_stats_byte(navi, stat);
    return (u8)result.value;
}

u32 list_selectable_candidates(u8 *work) {
    SelectableNaviList *list = (SelectableNaviList *)work;
    u32 listed = 0;

    for (u32 i = 0; i < CANDIDATE_COUNT; i++) {
        if (!call_event_flag_set(EVENT_FLAG_TABLE[i])) {
            continue; /* not unlocked yet */
        }
        if (EXCLUDE_MASK & (1u << (EXCLUDE_MASK_BIT + i))) {
            continue; /* masked out */
        }
        if (call_pet_navi_stats_byte(0, ACTIVE_STATS_BYTE) == ACTIVE_ID_BASE + i) {
            continue; /* skip the active candidate */
        }

        list->ListedIds[listed] = i;
        list->ListedZero[listed] = 0;
        listed++;
    }

    return listed;
}

Next battle_buildSelectableNaviList_8029EF8(void) {
    R0 = list_selectable_candidates(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8029F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_sub_8029F70(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8029F70(void) {
    return get_battle_effects_GetBattleEffects();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8029F70(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

/* Battle effect bit that blocks the check outright. */
#define BATTLE_EFFECT_BLOCK_BIT 0x200000

/* EVENT_163 is passed as group 1, index 0x63 (0x163 overall). */
#define EVENT_163_GROUP 1
#define EVENT_163_INDEX 0x63

/* Battle mode that always passes. */
#define BATTLE_MODE_ALWAYS_PASS 8

/* Battle modes 0, 0xA and 0xB go on to the effect and flag checks. */
#define BATTLE_MODE_NORMAL 0
#define BATTLE_MODE_ALT_A  0xA
#define BATTLE_MODE_ALT_B  0xB

/* Unit byte at +0x10: nonzero means the action is refused once EVENT_163 is set. */
#define UNIT_BLOCK_FLAG_OFFSET 0x10

/* Returns 1 if the unit may proceed, else 0.
 * unit is the object pointer the original keeps in r5. */
u32 battle_action_allowed(S20364C0 *unit) {
    u32 mode = call_GetBattleMode_sub_8029F70();

    if (mode == BATTLE_MODE_ALWAYS_PASS) {
        return 1;
    }
    if (mode != BATTLE_MODE_NORMAL && mode != BATTLE_MODE_ALT_A && mode != BATTLE_MODE_ALT_B) {
        return 0;
    }

    if (call_GetBattleEffects_sub_8029F70() & BATTLE_EFFECT_BLOCK_BIT) {
        return 0;
    }

    if (call_TestEventFlagFromImmediate_sub_8029F70(EVENT_163_GROUP, EVENT_163_INDEX)) {
        /* EVENT_163 not set: allowed only if the battle flag is set. */
        return call_TestBattleFlag_0x40() ? 1 : 0;
    }

    /* EVENT_163 set: allowed only if the unit's byte is zero. */
    return unit->ScrollPending == 0 ? 1 : 0;
}

/* sub_8029F70(r5 = unit) -> r0 = result.
 * The original restores r4 with its pop, so r4 is left as it was on entry. */
Next sub_8029F70(void) {
    R0 = battle_action_allowed(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── checkBattleEventGate_8029FB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_checkBattleEventGate_8029FB4(void) {
    return get_battle_mode();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_checkBattleEventGate_8029FB4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40_checkBattleEventGate_8029FB4(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_checkBattleEventGate_8029FB4(void) {
    return get_battle_effects_GetBattleEffects();
}

/* Battle mode 5 is the scripted battle mode. */
#define BATTLE_MODE_SCRIPTED 5

/* Event flags tested by the gate (group 1 for EVENT_163, group 0 for EVENT_E0). */
#define EVENT_163_INDEX_checkBattleEventGate_8029FB4 0x63
#define EVENT_E0_INDEX                               0xE0

#define EFFECT_BIT_0x200000 0x200000

/* True when the event flag is set. The wrapper's Z flag is clear when it is set. */
static bool is_event_flag_set(u32 flag_group, u32 flag_index) {
    return !call_TestEventFlagFromImmediate_checkBattleEventGate_8029FB4(flag_group, flag_index);
}

/* True when the current battle flags have bit 0x40 set (the Z flag is clear). */
bool battle_flag_0x40_set(void) {
    return !call_TestBattleFlag_0x40_checkBattleEventGate_8029FB4();
}

/* Decide whether an overworld event gate is open during a battle.
 * Returns 1 if the battle is in scripted mode, or if all of:
 *   - the battle-state byte at +0x10 is zero (no active sub-state),
 *   - EVENT_163 is NOT set,
 *   - battle flag 0x40 is NOT set,
 *   - no 0x200000 effect is active,
 *   - EVENT_E0 IS set.
 * Returns 0 otherwise. */
u32 check_event_gate(BattleState *battle_state) {
    if (call_GetBattleMode_checkBattleEventGate_8029FB4() == BATTLE_MODE_SCRIPTED) {
        return 1;
    }

    /* battle-state byte at +0x10: sub-state, zero when none is active */
    if (battle_state->LoserSide != 0) {
        return 0;
    }

    if (is_event_flag_set(1, EVENT_163_INDEX_checkBattleEventGate_8029FB4)) {
        return 0;
    }

    if (battle_flag_0x40_set()) {
        return 0;
    }

    if (call_GetBattleEffects_checkBattleEventGate_8029FB4() & EFFECT_BIT_0x200000) {
        return 0;
    }

    if (!is_event_flag_set(0, EVENT_E0_INDEX)) {
        return 0;
    }

    return 1;
}

/* checkBattleEventGate_8029FB4(r5 = battle state pointer) -> r0 = gate open? */
Next checkBattleEventGate_8029FB4(void) {
    R0 = check_event_gate(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── chipIDIs13f_8029FF4 ── */
/* Returns 1 if chip_id matches either of the two ID entries in the table at
 * A_dword_802A02C (entry 0 at +0, entry 1 at +4), else 0. */
u32 chip_id_is_13f(u32 chip_id) {
    /* ROM table of the two 13F chip IDs, first entry */
    if (chip_id == dword_802A02C) {
        return 1;
    }
    /* ROM table of the two 13F chip IDs, second entry */
    if (chip_id == dword_802A030) {
        return 1;
    }
    return 0;
}

/* chipIDIs13f_8029FF4(chip id in R0) -> R0 = 1 if it is a 13F chip ID, else 0.
 * The other registers are left as they were, so only R0 is written. */
Next chipIDIs13f_8029FF4(void) {
    R0 = chip_id_is_13f(R0);
    RETURN_TO_CALLER();
}

/* ── customScreen_checkSpecialIdMatch_802A00C ── */
/* Low 9 bits of the argument are the value being matched. */
#define MATCH_VALUE_MASK 0x1FF

/* The two special IDs the game compares against. Both literal-pool words
 * hold 0x13F in this build. */
#define SPECIAL_ID_PRIMARY   0x13F
#define SPECIAL_ID_SECONDARY 0x13F

/* Returns 1 if the low 9 bits of the ID equal either special ID, else 0.
 * The original's stack save/restore is not reproduced; the callee-saved
 * registers it restores are left untouched here. */
u32 matches_special_id(u32 id) {
    u32 key = id & MATCH_VALUE_MASK;
    if (key == SPECIAL_ID_PRIMARY) {
        return 1;
    }
    if (key == SPECIAL_ID_SECONDARY) {
        return 1;
    }
    return 0;
}

/* customScreen_checkSpecialIdMatch_802A00C(r0 = id) -> r0 */
Next customScreen_checkSpecialIdMatch_802A00C(void) {
    R0 = matches_special_id(R0);
    RETURN_TO_CALLER();
}

/* ── customScreen_getConstant13F_802A034 ── */
/* The fixed result of the getter. Its game meaning is not known yet. */
enum { SUB_802A034_FIXED_RESULT = 0x13F };

/* Returns the fixed result (319). */
u32 get_fixed_result(void) {
    return SUB_802A034_FIXED_RESULT;
}

/* customScreen_getConstant13F_802A034() -> r0 = fixed result, all other registers preserved */
Next customScreen_getConstant13F_802A034(void) {
    R0 = get_fixed_result();
    RETURN_TO_CALLER();
}

/* ── e_loadHudBattleFormByte ── */
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 emotion;
    u32 unused_a;
} call_callPossiblyGetBattleEmotion_8015B54_result;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    BattleEmotion res = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){res.transformation, res.beastOutCounter};
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C(u32 arg) {
    return sub_8015B5C_forward(arg).r1;
}

u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object);

enum {
    HUD_FORM_INDEX_BASE = 0xC /* added to a form/emotion number before the lookup */
};

/* Parts of the HUD state at eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x16];
    u8 EmotionHold; /* checked together with the navi status graphics index */
    u8 pad_17[0x31];
    BattleObject *Player; /* the player's battle object */
    u8 FormByte;          /* the looked-up battle form value */
} HudFormRecord;

/* The player's current battle emotion, for the HUD. */
static u32 hud_player_emotion(void) {
    HudFormRecord *hud = (HudFormRecord *)&eStruct2035280;
    u32 alliance = hud->Player->Alliance;

    if (eStruct2035280.NaviStatusGfxIdx != 0 && hud->EmotionHold == 0) {
        return call_callPossiblyGetBattleEmotion_8015B54(alliance).emotion;
    }
    return call_battle_getPlayerEmotionPriorityThunk_8015B5C(alliance);
}

/* Look up the HUD byte for a battle form and store it in the HUD state.
 * A form of 0 means "no form given": the player's emotion is used instead.
 * Returns caller_value, which the original saves and restores around its own use of that slot. */
u32 load_hud_battle_form_byte(u32 form, u32 caller_value) {
    if (form == 0) {
        form = hud_player_emotion();
    }

    u32 form_value = emotion_bonus(form + HUD_FORM_INDEX_BASE, (Rec_emotion_bonus_object *)&eStruct2035280);
    ((HudFormRecord *)&eStruct2035280)->FormByte = form_value;
    return caller_value;
}

/* e_loadHudBattleFormByte(r0 = battle form) */
Next e_loadHudBattleFormByte(void) {
    R5 = load_hud_battle_form_byte(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_loadPlayerEmotionStatusGfx_802A088 ── */
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 emotion;
    u32 unused_1;
} call_callPossiblyGetBattleEmotion_8015B54_result_sub_802A088;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_sub_802A088
call_callPossiblyGetBattleEmotion_8015B54_sub_802A088(u32 r0) {
    BattleEmotion res = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_sub_802A088){res.transformation, res.beastOutCounter};
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C_sub_802A088(u32 arg) {
    return sub_8015B5C_forward(arg).r1;
}

u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object);

enum {
    EMOTION_GFX_BASE = 6,         /* first graphic index of the emotion set */
    EMOTION_GFX_ALT_OFFSET = 0xC, /* offset to the alternate set */
    EMOTION_ALT_THRESHOLD = 0xB   /* emotions from here on use the alternate set */
};

/* Status block at eStruct2035280: layout of the members the header leaves as gaps, as this function uses them. */
typedef struct {
    u8 pad_00[0x16];
    u8 unk_16;
    u8 pad_17[0x31];
    BattleObject *Object; /* object whose alliance is shown */
    u8 EmotionAdjustedValue;
} PlayerEmotionStatus;

/* Store the emotion-adjusted value for the player's current emotion in the status block. */
KeptRegs_sub_802A088 load_emotion_status_gfx(u32 gfx_variant, KeptRegs_sub_802A088 kept) {
    PlayerEmotionStatus *status = (PlayerEmotionStatus *)&eStruct2035280;
    u32 gfx_index = gfx_variant + EMOTION_GFX_BASE;
    u32 alliance = status->Object->Alliance;
    s32 emotion;

    if (eStruct2035280.NaviStatusGfxIdx != 0 && status->unk_16 == 0) {
        emotion = call_callPossiblyGetBattleEmotion_8015B54_sub_802A088(alliance).emotion;
    } else {
        emotion = call_battle_getPlayerEmotionPriorityThunk_8015B5C_sub_802A088(alliance);
    }

    if (emotion >= EMOTION_ALT_THRESHOLD) {
        gfx_index += EMOTION_GFX_ALT_OFFSET;
    }

    status->EmotionAdjustedValue = emotion_bonus(gfx_index, (Rec_emotion_bonus_object *)&eStruct2035280);

    return kept;
}

/* battle_loadPlayerEmotionStatusGfx_802A088(r0 = graphic variant); r4, r5, r6 come back unchanged */
Next battle_loadPlayerEmotionStatusGfx_802A088(void) {
    KeptRegs_sub_802A088 kept = load_emotion_status_gfx(R0, (KeptRegs_sub_802A088){R4, R5, R6});
    R4 = kept.r4;
    R5 = kept.r5;
    R6 = kept.r6;
    RETURN_TO_CALLER();
}

/* ── battle_storeEmotionAdjustedValue_802A0C8 ── */
/* Layout as this function uses it: the byte of eStruct2035280 that receives
 * the emotion-adjusted value. */
typedef struct {
    u8 pad_00[0x4C];
    u8 EmotionAdjustedValue;
} EmotionValueRecord;

u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object);

enum {
    FIRST_EMOTION_SLOT = 0xD /* slot that belongs to index 1 */
};

/* Look up the emotion-adjusted base value for the slot of this index (counted
 * from 1) and store its low byte in eStruct2035280. Returns the offset of the
 * stored byte, which the original leaves behind for its caller. */
u32 store_emotion_value(u32 index) {
    u32 slot = index - 1 + FIRST_EMOTION_SLOT;
    u32 value = emotion_bonus(slot, (Rec_emotion_bonus_object *)&eStruct2035280);
    EmotionValueRecord *record = (EmotionValueRecord *)&eStruct2035280;

    record->EmotionAdjustedValue = value;

    return offsetof(EmotionValueRecord, EmotionAdjustedValue);
}

/* battle_storeEmotionAdjustedValue_802A0C8(r0 = index, r10 = toolkit, lr) -> r2 r3 r5 r6 */
Next battle_storeEmotionAdjustedValue_802A0C8(void) {
    u32 caller_r5 = R5;
    R2 = store_emotion_value(R0);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_ClearPendingEventFlag_802A0EC ── */
/* Offset of the pending-event byte within eStruct2035280 (byte_20352CC). */
enum { PENDING_EVENT_FLAG_OFFSET = 0x4C };

/* eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[PENDING_EVENT_FLAG_OFFSET];
    u8 PendingEventFlag;
} PendingEventRecord;

/* Clear the pending-event byte, marking the battle event it tracks as finished.
 * Returns the byte's offset, which the original also hands back to its caller. */
u32 clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC(void) {
    PendingEventRecord *record = (PendingEventRecord *)&eStruct2035280;

    record->PendingEventFlag = 0;
    return PENDING_EVENT_FLAG_OFFSET;
}

/* battle_ClearPendingEventFlag_802A0EC(lr) -> r2 */
Next battle_ClearPendingEventFlag_802A0EC(void) {
    R2 = clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC();
    RETURN_TO_CALLER();
}

/* ── battle_DispatchPendingEvent_802A0F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_DispatchPendingEvent_802A0F8(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

u32 clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC(void);

enum {
    UPDATE_REQUEST_PENDING_EVENT = 0x4000 /* update handler requested for a queued battle event */
};

/* eStruct2035280, layout as this function uses it: the pending-event byte lies in a gap of the header struct */
typedef struct {
    u8 pad_00[0x4C];
    u8 PendingEvent;
} PendingEventRecord_battle_DispatchPendingEvent_802A0F8;

/* battle_DispatchPendingEvent_802A0F8: 0802A0F8-0802A11C THUMB.
 * If a battle event is pending, run its update handler.
 * Then always clear the pending-event flag, and return what the clear leaves behind. */
u32 dispatch_pending_event(void) {
    const PendingEventRecord_battle_DispatchPendingEvent_802A0F8 *record =
        (const PendingEventRecord_battle_DispatchPendingEvent_802A0F8 *)&eStruct2035280;

    if (record->PendingEvent != 0) {
        call_dispatch_801DACC_battle_DispatchPendingEvent_802A0F8(UPDATE_REQUEST_PENDING_EVENT);
    }

    return clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC();
}

/* battle_DispatchPendingEvent_802A0F8(void) -> r2 = result of the flag clear */
Next battle_DispatchPendingEvent_802A0F8(void) {
    R2 = dispatch_pending_event();
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStatWithBonusSaturated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
s32 get_navi_stats_s8(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsSignedByte calls its typed function get_navi_stats_s8 directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsSignedByte(u32 alliance, u32 offset) {
    s32 result = get_navi_stats_s8(alliance, offset);
    return (u32)result;
}

enum {
    BONUS_STAT_OFFSET = 0x32, /* byte of the navi stats record that receives the slot bonus */
    BONUS_STAT_MAX = 9,
};

/* The player's navi stat plus the bonus that byte_802A148 holds at the stat slot.
 * A total above the maximum gives the maximum; a negative total gives 1. */
u32 navi_stat_with_bonus_saturated(u32 stat_slot) {
    u32 bonus = byte_802A148[stat_slot];
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 player_side = battle_state->PlayerSide;

    u32 base_stat = call_GetBattleNaviStatsSignedByte(player_side, BONUS_STAT_OFFSET);

    s32 total = base_stat + bonus;
    if (total > BONUS_STAT_MAX) {
        return BONUS_STAT_MAX;
    }
    if (total < 0) {
        return 1;
    }
    return total;
}

/* battle_getNaviStatWithBonusSaturated(r0 = stat slot, r10 = toolkit) -> r0 */
Next battle_getNaviStatWithBonusSaturated(void) {
    R0 = navi_stat_with_bonus_saturated(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setUnk20349A5Flag_802A210 ── */
enum { FIELD_CHANGE_FLAG_SET = 0xFF };

/* Signal a pending battle field change. */
void flag_field_change_if_pending(BattleState *battleState) {
    if (battleState->PendingFieldChange == 0) {
        return;
    }

    byte_20349A5 = FIELD_CHANGE_FLAG_SET;
}

/* battle_setUnk20349A5Flag_802A210(r5 = battle state), returns to lr */
Next battle_setUnk20349A5Flag_802A210(void) {
    flag_field_change_if_pending(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_computePuppeteerSwitchElement_802A220 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 flag_id_left, flag_scratch;
    bool z, n, c, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result
call_TestEventFlagFromImmediate_battleObject_computePuppeteerSwitchElement_802A220(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){
        R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battleObject_computePuppeteerSwitchElement_802A220(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battleObject_computePuppeteerSwitchElement_802A220(void) {
    return get_battle_mode();
}

NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
typedef struct {
    u32 value;
    u32 offset_left;
} call_GetBattleNaviStatsByte_result;
/* generated wrapper: GetBattleNaviStatsByte calls its typed function read_navi_stats_byte directly (C values, no guest registers) */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    NaviStatsByte result = read_navi_stats_byte(alliance, offset);
    return (call_GetBattleNaviStatsByte_result){result.value, result.table_base};
}

typedef struct {
    u32 element, scratch, query_left, scratch_high, saved;
    BattleObject *object;
    u32 switch_state;
} call_sub_8120B54_result;
/* register form: generated wrapper: style_getChipOverrideCode_8120B54 has no typed C interface yet */
static inline call_sub_8120B54_result call_sub_8120B54(u32 r2) {
    R2 = r2;
    GUEST_CALL(style_getChipOverrideCode_8120B54);
    return (call_sub_8120B54_result){R0, R1, R2, R3, R4, G(BattleObject, R5), R7};
}

#define NO_ELEMENT 0xFFu

/* Chooses the element for a puppeteer-style switch, or returns NO_ELEMENT.
 * query:       passed to the chip override lookup unchanged.
 * second_out:  receives the secondary value left by the last helper that produced one;
 *              the caller of this routine gets it back alongside the element. */
u32 compute_puppeteer_switch_element(u32 query, u32 *second_out) {
    u32 player_side, navi_stat, effects, mode;
    u32 element, shift, bit;
    call_TestEventFlagFromImmediate_result event_flag;
    call_GetBattleNaviStatsByte_result navi_read;
    call_sub_8120B54_result chip_override;

    /* Give up while event flag 0x163 is set (Z clear means set). */
    event_flag = call_TestEventFlagFromImmediate_battleObject_computePuppeteerSwitchElement_802A220(1, 0x63);
    *second_out = event_flag.flag_id_left;
    if (!event_flag.z) {
        return NO_ELEMENT;
    }

    /* Give up if battle effect bit 0x200000 is active. */
    effects = call_GetBattleEffects_battleObject_computePuppeteerSwitchElement_802A220();
    if (effects & 0x200000) {
        return NO_ELEMENT;
    }

    /* Only battle modes 0, 10 and 11 can switch. */
    mode = call_GetBattleMode_battleObject_computePuppeteerSwitchElement_802A220();
    if (mode != 0 && mode != 0xA && mode != 0xB) {
        return NO_ELEMENT;
    }

    /* Give up if the player's navi stat 0x29 is in the range 1..11. */
    player_side = eToolkit.BattleStatePtr->PlayerSide;
    navi_read = call_GetBattleNaviStatsByte(player_side, 0x29);
    *second_out = navi_read.offset_left;
    navi_stat = navi_read.value;
    if (navi_stat >= 1 && navi_stat <= 0xB) {
        return NO_ELEMENT;
    }

    /* The switch state byte must be set (not 0xFF). */
    if (byte_20349A5 == 0xFF) {
        return NO_ELEMENT;
    }

    chip_override = call_sub_8120B54(query);
    *second_out = chip_override.scratch;
    element = chip_override.element;
    if (element == 0xFF) {
        return NO_ELEMENT;
    }

    /* The lookup may hand back a different object, so use the one it returns. No switch if the element equals the object's halfword in the Y16 slot (member picked by
     * offset, assuming this is a battle object). */
    if (element == chip_override.object->Y16) {
        return NO_ELEMENT;
    }

    /* Bit (element & 0xFF) of the state block's 16-bit element mask; shifts of 32+ give 0. */
    shift = element & 0xFF;
    bit = (shift < 32) ? (1u << shift) : 0u;
    if (word_20349AE[0] & bit) {
        return NO_ELEMENT;
    }

    /* Without battle effect bit 8, the element is chosen. */
    effects = call_GetBattleEffects_battleObject_computePuppeteerSwitchElement_802A220();
    if ((effects & 0x8) == 0) {
        return element;
    }

    /* With bit 8, the element is chosen only while the state byte is below 2. */
    if (*&byte_20349A5 < 2) {
        return element;
    }

    return NO_ELEMENT;
}

/* battleObject_computePuppeteerSwitchElement_802A220: r2 = query -> r0 = chosen element, or 0xFF. */
Next battleObject_computePuppeteerSwitchElement_802A220(void) {
    u32 second_value;
    R0 = compute_puppeteer_switch_element(R2, &second_value);
    RETURN_TO_CALLER();
}

/* ── custMenu_dispatchState_802A2B0 ── */
/* custMenu_dispatchState_802A2B0: 0802A2B0-0802A2E8 THUMB, bn6f asm03_0.s:9166
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r4 r6 r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r5 r7 lr
 *   preserved: -
 *
 * Runs the handler for the current state (table at A_off_802A2D8, indexed by
 * the state's JumpOffset12), then advances the 6-bit tick counter. The
 * original's final comparisons only set flags and both branches return, so
 * they have no effect and are not reproduced. */

/* Calls the state handler through its code address (mov lr, pc; bx r1).
 * Returns the state pointer in r5 after the handler ran, since the handler may
 * replace it. lr is restored so the adapter returns to the original caller. */
/* register form: the handler is entered through a code address, and r5/lr are
 * read and restored around the call. */
static u32 run_state_handler(u32 handler, u32 jump_offset) {
    u32 return_lr = LR;
    R0 = jump_offset;
    GUEST_CALL_ADDR(handler);
    LR = return_lr;
    return R5;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void custMenu_dispatchState(S20364C0 *state) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)state;
    u32 jump_offset = state->JumpOffset12;
    u32 handler = off_802A2D8[jump_offset / sizeof(*off_802A2D8)];

    state = G(S20364C0, run_state_handler(handler, jump_offset));

    /* Advance the tick counter, wrapping at 64. */
    {
        u32 tick = (state->TickCounter + 1) & 0x3F;
        state->TickCounter = tick;
    }
}

/* Thin adapter: r5 holds the state pointer. */
Next custMenu_dispatchState_802A2B0(void) {
    custMenu_dispatchState(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── fadeScreenAndAdvanceState_802A2E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 hasAttr20, out1, out2, out3, out4, stateAddr, out6, out7;
} call_chipSelect_selectedSlotChipHasAttr20_802A394_result;
/* register form: generated wrapper: chipSelect_selectedSlotChipHasAttr20_802A394 has no typed C interface yet */
static inline call_chipSelect_selectedSlotChipHasAttr20_802A394_result
call_chipSelect_selectedSlotChipHasAttr20_802A394(u32 r5) {
    R5 = r5;
    GUEST_CALL(chipSelect_selectedSlotChipHasAttr20_802A394);
    return (call_chipSelect_selectedSlotChipHasAttr20_802A394_result){R0, R1, R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 out1, out2, out3, stateAddr;
    bool c, v;
} call_SetScreenFade_result_fadeScreenAndAdvanceState_802A2E8;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_fadeScreenAndAdvanceState_802A2E8
call_SetScreenFade_fadeScreenAndAdvanceState_802A2E8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_fadeScreenAndAdvanceState_802A2E8){R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Calls the routine at 0x08006274 (loc_8006274), which has no generated wrapper.
 * Passes a1 in r0 and a2 in r1. It returns nothing. */
static void call_loc_8006274(u32 a1,
                             u32 a2) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x08006274);
}

enum { FADE_ID_FIRST = 0x54, FADE_ID_SECOND = 0x5C, FADE_LENGTH_FRAMES = 0xA, STATE_STEP_AFTER_FADE = 4 };

/* If the selected slot's chip has attribute 20, start the screen fade and
 * advance the state machine: reset the fade sequence index and set the
 * jump offset to the post-fade step. Does nothing if the check fails.
 * The callees preserve the state pointer, so it is still valid afterwards. */
static void fade_and_advance_state(S20364C0 *state) {
    if (call_chipSelect_selectedSlotChipHasAttr20_802A394((uintptr_t)state).hasAttr20 == 0) {
        return;
    }

    call_SetScreenFade_fadeScreenAndAdvanceState_802A2E8(FADE_ID_FIRST, FADE_LENGTH_FRAMES);
    call_loc_8006274(FADE_ID_SECOND, FADE_LENGTH_FRAMES);

    state->FadeSeqIndex = 0;
    state->JumpOffset12 = STATE_STEP_AFTER_FADE;
}

/* Entry point. Outputs and flags are not in the contract, so this only returns. */
Next fadeScreenAndAdvanceState_802A2E8(void) {
    fade_and_advance_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sound_stepFadeSequence ── */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2);
u32 screen_fade_active_flag(void);
ScreenFadeCheck check_default_screen_fade_active(void);

enum {
    FIRST_FADE_SOUND_REQUEST = 0x1F,
    SECOND_FADE_SOUND_REQUEST = 0x16,
    FADE_SOUND_REQUEST_ARG = 0xFFFF,
    FADE_SEQ_ENTRY_SIZE = sizeof(u16), /* the sequence index is a byte offset into the fade tables */
    JUMP_OFFSET_FADE_DONE = 8
};

typedef struct {
    u32 second_sound_arg;
    u32 fade_offset;
} FadeSequenceStep;

/* Advance the screen-fade sound sequence by one step. Each step sends the two
 * fade sound requests for the current table entry, moves on to the next entry,
 * and once the screen fade has finished, arms the jump offset to end the sequence. */
static FadeSequenceStep step_fade_sequence(Rec_step_fade_sequence_fadeSeq *fadeSeq) {
    u32 offset = fadeSeq->FadeSeqIndex;
    FadeSequenceStep step;
    ScreenFadeCheck fade;

    sound_dispatch_request(FIRST_FADE_SOUND_REQUEST, FADE_SOUND_REQUEST_ARG,
                           byte_802A3F4[offset / FADE_SEQ_ENTRY_SIZE]);
    step.second_sound_arg = byte_802A400[offset / FADE_SEQ_ENTRY_SIZE];
    sound_dispatch_request(SECOND_FADE_SOUND_REQUEST, FADE_SOUND_REQUEST_ARG, step.second_sound_arg);

    fadeSeq->FadeSeqIndex = offset + FADE_SEQ_ENTRY_SIZE;

    screen_fade_active_flag();
    fade = check_default_screen_fade_active();
    if (fade.active_flag == 0) {
        fadeSeq->JumpOffset12 = JUMP_OFFSET_FADE_DONE;
    }

    step.fade_offset = fade.fade_offset;
    return step;
}

Next sound_stepFadeSequence(void) {
    FadeSequenceStep step = step_fade_sequence(G(Rec_step_fade_sequence_fadeSeq, R5));
    R2 = step.second_sound_arg;
    R3 = step.fade_offset;
    RETURN_TO_CALLER();
}

/* ── chipSelect_startFadeForSlotChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
} call_chipSelect_selectedSlotChipHasAttr20_802A394_result_chipSelect_startFadeForSlotChip;
/* register form: generated wrapper: chipSelect_selectedSlotChipHasAttr20_802A394 has no typed C interface yet */
static inline call_chipSelect_selectedSlotChipHasAttr20_802A394_result_chipSelect_startFadeForSlotChip
call_chipSelect_selectedSlotChipHasAttr20_802A394_chipSelect_startFadeForSlotChip(u32 r5) {
    R5 = r5;
    GUEST_CALL(chipSelect_selectedSlotChipHasAttr20_802A394);
    return (call_chipSelect_selectedSlotChipHasAttr20_802A394_result_chipSelect_startFadeForSlotChip){R0, R1, R2, R3,
                                                                                                      R4, R5, R6, R7};
}

typedef struct {
    u32 r1, r2, r3, r5;
    bool c, v;
} call_SetScreenFade_result_chipSelect_startFadeForSlotChip;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chipSelect_startFadeForSlotChip
call_SetScreenFade_chipSelect_startFadeForSlotChip(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chipSelect_startFadeForSlotChip){R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* loc_8006274(r0 = a1, r1 = a2): no generated wrapper exists, so call it through its address.
 * Callee register use is unknown here, so r4-r12 are saved and restored around the call, as the
 * original's callee leaves them unchanged. Register form: GUEST_CALL_ADDR needs guest R0/R1. */
static void run_loc_8006274(u32 a1, u32 a2) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r10 = R10, saved_r11 = R11, saved_r12 = R12;

    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x8006274);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R10 = saved_r10;
    R11 = saved_r11;
    R12 = saved_r12;
}

/* Start the screen fade for a slot chip's sequence, unless the selected slot chip
 * has attribute 20 (in which case nothing changes). */
static void start_fade_for_slot_chip(S20364C0 *state) {
    if (call_chipSelect_selectedSlotChipHasAttr20_802A394_chipSelect_startFadeForSlotChip((u32)(uintptr_t)state).r0 !=
        0) {
        return;
    }

    call_SetScreenFade_chipSelect_startFadeForSlotChip(0x50, 0xA);
    run_loc_8006274(0x58, 0xA);

    /* Reset the fade sequence and set the jump offset for the next step. */
    state->FadeSeqIndex = 0;
    state->JumpOffset12 = 0xC;
}

/* chipSelect_startFadeForSlotChip: 0802A33E. r5 = state struct; no results are returned. */
Next chipSelect_startFadeForSlotChip(void) {
    start_fade_for_slot_chip(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sound_playFadeSoundStep ── */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2);
u32 screen_fade_active_flag(void);
ScreenFadeCheck check_default_screen_fade_active(void);

/* Sound request ids and the "no parameter" argument used by the fade sound steps. */
#define SOUND_FADE_REQ_A    0x1F
#define SOUND_FADE_REQ_B    0x16
#define SOUND_FADE_NO_PARAM 0xFFFF

enum {
    FADE_SEQ_ENTRY_BYTES = 2 /* the sequence index is a byte offset into halfword tables */
};

typedef struct {
    u32 last_sound_value; /* table value sent with the second sound request */
    u32 fade_offset;      /* from the second screen fade check */
} FadeSoundStepResult;

/* Play the next pair of sounds of the fade sound sequence and advance its index.
 * Clears the state byte once the screen fade has finished. */
static FadeSoundStepResult advance_fade_sound_step(Rec_advance_fade_sound_step_fadeState *fadeState) {
    u8 seqOffset = fadeState->FadeSeqIndex;
    FadeSoundStepResult result;

    sound_dispatch_request(SOUND_FADE_REQ_A, SOUND_FADE_NO_PARAM, byte_802A400[seqOffset / FADE_SEQ_ENTRY_BYTES]);

    result.last_sound_value = byte_802A3F4[seqOffset / FADE_SEQ_ENTRY_BYTES];
    sound_dispatch_request(SOUND_FADE_REQ_B, SOUND_FADE_NO_PARAM, result.last_sound_value);

    fadeState->FadeSeqIndex = seqOffset + FADE_SEQ_ENTRY_BYTES;

    screen_fade_active_flag();
    ScreenFadeCheck fade = check_default_screen_fade_active();
    result.fade_offset = fade.fade_offset;

    if (fade.active_flag == 0) {
        fadeState->JumpOffset12 = 0;
    }

    return result;
}

/* sound_playFadeSoundStep(r5 = fade state) -> r2 = last sound value, r3 = fade offset */
Next sound_playFadeSoundStep(void) {
    FadeSoundStepResult result = advance_fade_sound_step(G(Rec_advance_fade_sound_step_fadeState, R5));
    R2 = result.last_sound_value;
    R3 = result.fade_offset;
    RETURN_TO_CALLER();
}

/* ── chipSelect_selectedSlotChipHasAttr20_802A394 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_chip_id(u32 chip_id);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    /* Custom menu states in which the selected slot's chip is checked. */
    CUST_MENU_STATE_CHECK_A = 0x18,
    CUST_MENU_STATE_CHECK_B = 0x04,

    CHIP_ID_MASK = 0x1FF, /* chip number is the low 9 bits */
    CHIP_ATTR_20 = 0x20
};

/* Active-chip entry, layout as this function uses it. */
typedef struct {
    u8 busy;
    u8 pad_01[7];
    u16 *chipRef;
} SelectedChipEntry;

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 attrFlags;
} SelectedChipData;

typedef struct {
    u32 hasAttr20;
    u32 chipTableStride; /* left by the chip data lookup, else the value passed in */
} SelectedChipAttrCheck;

/* Checks whether the chip in the selected chip-select slot has attribute 0x20. */
static SelectedChipAttrCheck selected_slot_chip_has_attr20(S20364C0 *menu, u32 chip_table_stride) {
    SelectedChipAttrCheck check = {0, chip_table_stride};

    u32 menu_state = menu->CustMenuState;
    if (menu_state != CUST_MENU_STATE_CHECK_A && menu_state != CUST_MENU_STATE_CHECK_B) {
        return check;
    }

    /* Find the active-chip entry for this slot; it must not be busy. */
    SelectedChipEntry *entry = (SelectedChipEntry *)locate_active_chip(menu->ChipSelectCursorPos).entry;
    if (entry->busy != 0) {
        return check;
    }

    /* Read the chip reference and resolve it to a chip number. */
    u32 which_chip = get_chip_id(*entry->chipRef) & CHIP_ID_MASK;

    /* Test the attribute bit in the chip's data record. */
    ChipDataPtr found = chip_data_ptr_getChip8021DA8(which_chip);
    check.chipTableStride = found.stride;
    SelectedChipData *chip_data = (SelectedChipData *)found.addr;
    if (chip_data->attrFlags & CHIP_ATTR_20) {
        check.hasAttr20 = 1;
    }
    return check;
}

Next chipSelect_selectedSlotChipHasAttr20_802A394(void) {
    SelectedChipAttrCheck check = selected_slot_chip_has_attr20(G(S20364C0, R5), R2);
    R0 = check.hasAttr20;
    R2 = check.chipTableStride;
    RETURN_TO_CALLER();
}

/* ── sound_playCrossTransformationJingle_802A3CC ── */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2);

/* Parameter pair sent with every transformation sound request. */
enum {
    SOUND_REQUEST_PARAM_GENERIC_A = 0xFFFF,
    SOUND_REQUEST_PARAM_GENERIC_B = 0x100,
};

/* Sound IDs played when the Cross/Beast transformation sequence starts. */
enum {
    SOUND_CROSS_TRANSFORMATION_JINGLE = 0x1F,
    SOUND_BEAST_ROAR = 0x16,
};

/* Request one transformation sound with the generic parameter pair. */
static void play_transformation_sound(u32 sound_id) {
    sound_dispatch_request(sound_id, SOUND_REQUEST_PARAM_GENERIC_A, SOUND_REQUEST_PARAM_GENERIC_B);
}

/* Request the pair of sounds played when the Cross/Beast transformation
 * sequence starts (jingle, then roar). */
void play_transformation_sounds(void) {
    play_transformation_sound(SOUND_CROSS_TRANSFORMATION_JINGLE);
    play_transformation_sound(SOUND_BEAST_ROAR);
}

Next sound_playCrossTransformationJingle_802A3CC(void) {
    play_transformation_sounds();
    R3 = A_eToolkit; /* the sound dispatch leaves the toolkit address behind */
    RETURN_TO_CALLER();
}

/* ── battle_updateBeastOutCounter_802A40C ── */
/* battle_updateBeastOutCounter_802A40C: compute how many beast-out turns the current
 * Navi has left (from the battle mode, Navi stats and a global bonus byte) and store
 * the count in the custom screen data. */

enum {
    /* battle modes that always use the fixed counter: FIRST..LAST and EXTRA */
    FIXED_COUNTER_MODE_FIRST = 2,
    FIXED_COUNTER_MODE_LAST = 5,
    FIXED_COUNTER_MODE_EXTRA = 8,
    FIXED_MODE_COUNTER = 5,
    /* transformations that are exempt from the Beast Over override */
    BEAST_OVER_EXEMPT_FORM_FIRST = 0xA,
    BEAST_OVER_EXEMPT_FORM_SECOND = 0x16,
    /* Navi stat offsets */
    NAVI_STAT_BASE_COUNTER = 0xA,
    NAVI_STAT_AGITATION = 0x63,
    MAX_BASE_COUNTER = 8,
    BEAST_OVER_COUNTER = 0xA,
    MIN_DRAINED_COUNTER = 2
};

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_guest_get_battle_mode(void) {
    return get_battle_mode();
}

BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline u8 call_guest_get_transformation(u8 alliance, u32 battle_state) {
    BattleEmotion result = forward_battle_emotion(alliance);
    return (u8)result.transformation;
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u8 call_guest_get_battle_navi_stats_byte(u8 alliance, u16 stat_id) {
    u32 result = get_navi_stats_byte_GetBattleNaviStatsByte(alliance, stat_id);
    return (u8)result;
}

u32 is_beast_over_enabled(void);
/* generated wrapper: battle_isBeastOverEnabled_802A5A0 calls its typed function is_beast_over_enabled directly (C values, no guest registers) */
static inline bool call_guest_is_beast_over_enabled(void) {
    u32 result = is_beast_over_enabled();
    return result != 0;
}

/* Compute the beast-out counter and write it to the custom screen data. */
void beast_update_out_counter(S20364C0 *dest) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    /* Some battle modes always give the same counter. */
    u32 mode = call_guest_get_battle_mode();
    if ((mode >= FIXED_COUNTER_MODE_FIRST && mode <= FIXED_COUNTER_MODE_LAST) || mode == FIXED_COUNTER_MODE_EXTRA) {
        dest->Unk_06 = FIXED_MODE_COUNTER;
        return;
    }

    u8 alliance = battle_state->PlayerSide;

    /* Two transformations bypass the Beast Over override. */
    u8 transformation = call_guest_get_transformation(alliance, (uintptr_t)battle_state);
    bool is_exempt_form =
        (transformation == BEAST_OVER_EXEMPT_FORM_FIRST || transformation == BEAST_OVER_EXEMPT_FORM_SECOND);

    /* Base counter: Navi stat plus the global bonus byte, clamped; the excess is kept. */
    u8 base_counter = call_guest_get_battle_navi_stats_byte(alliance, NAVI_STAT_BASE_COUNTER);
    u8 bonus = byte_20349B1;
    u32 total = base_counter + bonus;

    u8 counter;
    s32 excess;
    if (total > MAX_BASE_COUNTER) {
        excess = total - MAX_BASE_COUNTER;
        counter = MAX_BASE_COUNTER;
    } else {
        excess = 0;
        counter = total;
    }

    /* Beast Over: force its counter and take the whole bonus byte as the excess. */
    if (!is_exempt_form && call_guest_is_beast_over_enabled()) {
        counter = BEAST_OVER_COUNTER;
        excess = byte_20349B1;
    }

    /* Agitation drain: once the battle phase reaches a nonzero agitation value,
     * use up the excess first, then shorten the counter. */
    u8 agitation = call_guest_get_battle_navi_stats_byte(alliance, NAVI_STAT_AGITATION);
    if (agitation != 0) {
        u8 phase = battle_state->BattlePhase;
        if (phase >= agitation) {
            excess -= phase - agitation + 1;
            if (excess < 0) {
                s32 drained = counter + excess;
                counter = (drained < MIN_DRAINED_COUNTER) ? MIN_DRAINED_COUNTER : drained;
            }
        }
    }

    dest->Unk_06 = counter;
}

/* battle_updateBeastOutCounter_802A40C: updates the counter in the given custom screen data */
Next battle_updateBeastOutCounter_802A40C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    beast_update_out_counter(G(S20364C0, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── tickBeastOutCounter_802A49C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_tickBeastOutCounter_802A49C(void) {
    return get_battle_mode();
}

typedef struct {
    u32 emotion;
} call_callPossiblyGetBattleEmotion_8015B54_result_tickBeastOutCounter_802A49C;
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_tickBeastOutCounter_802A49C
call_callPossiblyGetBattleEmotion_8015B54_tickBeastOutCounter_802A49C(u32 r0) {
    BattleEmotion result = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_tickBeastOutCounter_802A49C){result.transformation};
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C_tickBeastOutCounter_802A49C(u32 arg) {
    return sub_8015B5C_forward(arg).r1;
}

enum {
    /* battle modes in which the counter never runs */
    NO_BEAST_OUT_MODE_A = 2,
    NO_BEAST_OUT_MODE_B = 3,
    NO_BEAST_OUT_MODE_C = 4,
    NO_BEAST_OUT_MODE_D = 5,
    NO_BEAST_OUT_MODE_E = 8,
    /* emotions that advance the counter */
    COUNTED_EMOTION_A = 5,
    COUNTED_EMOTION_B = 0x11,
    BEAST_OUT_COUNTER_MAX = 3
};

/* Beast-out counter: ticked every frame of battle. It counts up while the
 * player's emotion stays at a beast-out trigger, up to a cap, and resets to 0
 * in any other case. */
void tick_beast_out_counter(S20364C0 *unit) {
    u32 mode = call_GetBattleMode_tickBeastOutCounter_802A49C();

    /* Some battle modes never allow beast-out; neither does a unit with its
     * pending flag set. */
    if (mode == NO_BEAST_OUT_MODE_A || mode == NO_BEAST_OUT_MODE_B || mode == NO_BEAST_OUT_MODE_C ||
        mode == NO_BEAST_OUT_MODE_D || mode == NO_BEAST_OUT_MODE_E || unit->ScrollPending != 0) {
        byte_20349B1 = 0;
        return;
    }

    /* The unit picks which emotion check applies. */
    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;
    u32 emotion;
    if (unit->Unk_15 == 0) {
        emotion = call_callPossiblyGetBattleEmotion_8015B54_tickBeastOutCounter_802A49C(player_side).emotion;
    } else {
        emotion = call_battle_getPlayerEmotionPriorityThunk_8015B5C_tickBeastOutCounter_802A49C(player_side);
    }

    if (emotion == COUNTED_EMOTION_A || emotion == COUNTED_EMOTION_B) {
        /* Advance the counter, capped. */
        u32 next = byte_20349B1 + 1;
        if (next > BEAST_OUT_COUNTER_MAX) {
            next = BEAST_OUT_COUNTER_MAX;
        }
        byte_20349B1 = next;
    } else {
        byte_20349B1 = 0;
    }
}

/* tickBeastOutCounter_802A49C: r5 = unit, r10 = toolkit. Writes no registers. */
Next tickBeastOutCounter_802A49C(void) {
    tick_beast_out_counter(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── folder_tallyChipsByClass_802A4FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_tally_chips_by_class_chipData *call_getChip8021DA8_folder_tallyChipsByClass_802A4FC(u32 which_chip) {
    return G(Rec_tally_chips_by_class_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    FOLDER_LIST_ABSENT = 0xFF, /* first byte of the list block: nothing to count */
    FOLDER_SLOT_END = 0xFFFF,  /* terminator of the slot list */
    SLOT_CHIP_ID_MASK = 0x1FF, /* low 9 bits of a slot entry are the chip id */
    TALLIED_CLASS_COUNT = 3    /* chip classes 0..2 have a tally */
};

/* The block at byte_20366C0, layout as this function uses it. */
typedef struct {
    u8 Status;
    u8 pad_01[0x31];
    u16 Slots[];
} FolderChipList;

/* Counts the chips in the folder's slot list by class into one byte tally per
 * class; chips of other classes are skipped. The list ends at a terminator.
 * Does nothing if the list block is marked absent. */
void tally_chips_by_class(void) {
    if (byte_20366C0 == FOLDER_LIST_ABSENT) {
        return;
    }

    const FolderChipList *folder = (const FolderChipList *)&byte_20366C0;
    const u16 *slot = folder->Slots;
    u8 *classTallies = (u8 *)&dword_20367E0;

    while (*slot != FOLDER_SLOT_END) {
        u32 chipId = *slot & SLOT_CHIP_ID_MASK;
        Rec_tally_chips_by_class_chipData *chipData = call_getChip8021DA8_folder_tallyChipsByClass_802A4FC(chipId);

        /* ChipData +7 holds the chip's class. */
        u32 chipClass = chipData->unk_07;
        if (chipClass < TALLIED_CLASS_COUNT) {
            classTallies[chipClass]++;
        }

        slot++;
    }
}

/* folder_tallyChipsByClass_802A4FC: 0802A4FC-0802A53C THUMB */
Next folder_tallyChipsByClass_802A4FC(void) {
    tally_chips_by_class();
    RETURN_TO_CALLER();
}

/* ── battle_getChipWordIfUsable ── */
u32 can_use_chip(u32 chip);

/* battle_getChipWordIfUsable: if the chip can be used, return the chip word unchanged.
 * Otherwise return the 0x3785 fallback word. The caller's saved value is passed
 * through unchanged. */

#define CHIP_WORD_FALLBACK 0x3785u

ChipWordResult chip_word_if_usable(u32 chipId, u32 callerValue) {
    ChipWordResult out;
    out.preservedValue = callerValue; /* the caller's value is restored on return */

    if (can_use_chip(chipId) == 0) { /* zero: chip is usable */
        out.chipWord = chipId;
    } else { /* not usable: return the fallback word */
        out.chipWord = CHIP_WORD_FALLBACK;
    }

    return out;
}

/* battle_getChipWordIfUsable(chip id, preserved value) -> chip word */
Next battle_getChipWordIfUsable(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r6 = R6;
    ChipWordResult res = chip_word_if_usable(R0, R4);
    R0 = res.chipWord;
    R4 = res.preservedValue;
    R1 = saved_r1;
    R2 = saved_r2;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── getChipID_802A54E ── */
s32 check_battle_chip(u32 packedChip);

/* getChipID_802A54E: 0802A54E-0802A564 THUMB
 * Returns the chip ID unchanged when the anti-cheat check passes; otherwise returns the
 * fallback chip ID 0x3785. Callers only read the returned chip ID, and all other registers are preserved. */
#define CHIP_ID_FALLBACK 0x3785u

/* Called directly by other files, so it is not static. */
u32 get_chip_id(u32 chip_id) {
    if (check_battle_chip(chip_id) != 0) { /* the anti-cheat check failed, use the fallback ID */
        return CHIP_ID_FALLBACK;
    }
    return chip_id;
}

/* getChipID_802A54E: chip ID in, chip ID out */
Next getChipID_802A54E(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved6 = R6;
    R0 = get_chip_id(R0);
    R1 = saved1, R2 = saved2, R3 = saved3, R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── battle_getActorEmotion_802A564 ── */
BattleEmotion forward_battle_emotion(u32 alliance);
PlayerEmotionPriority player_emotion_priority(u32 alliance);

/* battle_getActorEmotion_802A564: the emotion of the player on this side, for the
 * alliance of ACTOR. Alliance 0 takes the battle emotion, any other the player's
 * emotion priority; transformation, mood and Beast Out counter come with both. */
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor) {
    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;

    if (actor->unk_15 == 0) {
        return forward_battle_emotion(player_side);
    }

    PlayerEmotionPriority player = player_emotion_priority(player_side);
    return (BattleEmotion){.emotion = player.priority,
                           .transformation = player.transformation,
                           .mood = player.mood,
                           .beastOutCounter = player.beast_out_counter};
}

/* battle_getActorEmotion_802A564(r5 = actor) -> r0 emotion, r1 transformation, r2 mood, r3 Beast Out counter */
Next battle_getActorEmotion_802A564(void) {
    BattleEmotion res = battle_getActorEmotion(G(Rec_battle_getActorEmotion_actor, R5));
    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beastOutCounter;
    RETURN_TO_CALLER();
}

/* ── battle_checkEmotionAllowsAction_802A57E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6;
} call_battle_getActorEmotion_802A564_result_sub_802A57E;
/* register form: generated wrapper: battle_getActorEmotion_802A564 has no typed C interface yet */
static inline call_battle_getActorEmotion_802A564_result_sub_802A57E call_battle_getActorEmotion_802A564_sub_802A57E(
    S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getActorEmotion_802A564);
    return (call_battle_getActorEmotion_802A564_result_sub_802A57E){R0, R1, R2, R3, R4, R5, R6};
}

/* Check whether the actor's battle emotion allows some action.
 *
 * Calls battle_getActorEmotion_802A564 (r5 = actor) and decides from the
 * emotion id in r0 and a secondary value in r1:
 *   - emotion 5                                  -> 0
 *   - emotion 1 with byte_20349B0 clear          -> 0
 *   - otherwise, 1 iff r1 < 0xB (signed), else 0
 * Returns the 0/1 result in r0; r3-r6 are left exactly as the callee left
 * them (the wrapper call already put them there). */
u32 check_emotion_ok(S20364C0 *actor) {
    call_battle_getActorEmotion_802A564_result_sub_802A57E em = call_battle_getActorEmotion_802A564_sub_802A57E(actor);

    if (em.r0 == 5) {
        return 0;
    }
    if (em.r0 == 1 && byte_20349B0 == 0) {
        return 0;
    }

    /* Emotion 1 with the flag set, or any emotion other than 0/5:
     * allowed only while the counter in r1 is still below 0xB. */
    return (s32)em.r1 < 0xB ? 1u : 0u;
}

Next battle_checkEmotionAllowsAction_802A57E(void) {
    R0 = check_emotion_ok(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_isBeastOverEnabled_802A5A0 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_battle_mode(void);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

enum {
    BEAST_OVER_CHECK_SLOT = 8,     /* active-chip entry examined by the check */
    BEAST_OVER_BLOCKING_VALUE = 8, /* first byte of that entry which rules Beast Over out */
    NAVI_STAT_BEAST_OVER = 0x61,   /* NaviStats byte offset: 1 when Beast Over is on */

    /* battle modes without Beast Over */
    FIRST_EXCLUDED_BATTLE_MODE = 1,
    SECOND_EXCLUDED_BATTLE_MODE = 6,
    THIRD_EXCLUDED_BATTLE_MODE = 7,
    FOURTH_EXCLUDED_BATTLE_MODE = 9
};

/* Beast Over is enabled when the examined active-chip entry does not hold the
 * blocking value, the battle mode is not one of the excluded modes, and the
 * player's Beast Over navi stat is 1.
 * Returns 1 if enabled, else 0. */
u32 is_beast_over_enabled(void) {
    ActiveChipLoc chip = locate_active_chip(BEAST_OVER_CHECK_SLOT);
    if (*((u8 *)chip.entry) == BEAST_OVER_BLOCKING_VALUE) {
        return 0;
    }

    u32 battle_mode = get_battle_mode();
    if (battle_mode == FIRST_EXCLUDED_BATTLE_MODE || battle_mode == SECOND_EXCLUDED_BATTLE_MODE ||
        battle_mode == THIRD_EXCLUDED_BATTLE_MODE || battle_mode == FOURTH_EXCLUDED_BATTLE_MODE) {
        return 0;
    }

    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;
    return get_navi_stats_byte_GetBattleNaviStatsByte(player_side, NAVI_STAT_BEAST_OVER) == 1;
}

/* battle_isBeastOverEnabled_802A5A0(r10 = battle toolkit) -> r0 */
Next battle_isBeastOverEnabled_802A5A0(void) {
    R0 = is_beast_over_enabled();
    RETURN_TO_CALLER();
}

/* ── battle_checkActiveSlot8NaviStatReady_802A5DA ── */
/* layout as this function uses it: one 12-byte entry of the active-chip list */

enum {
    CHECKED_CHIP_SLOT = 8,
    EMPTY_CHIP_ENTRY = 8,      /* first byte of a slot that holds no chip */
    REGULAR_BATTLE_MODE_A = 0, /* the battle modes that check the navi's stats */
    REGULAR_BATTLE_MODE_B = 5,
    REGULAR_BATTLE_MODE_C = 8,
    REGULAR_BATTLE_MODE_D = 10,
    REGULAR_BATTLE_MODE_E = 11,
    NAVI_STATS_READY_OFFSET = 0x60, /* byte of the NaviStats record */
    NAVI_STATS_READY = 1
};

ActiveChipLoc locate_active_chip(u32 slot);

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_checkActiveSlot8NaviStatReady_802A5DA(void) {
    return get_battle_mode();
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_checkActiveSlot8NaviStatReady_802A5DA(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

/* Whether an active Navi's ready status is checked in this battle mode. */
static bool battle_mode_checks_navi_stats(u32 mode) {
    return mode == REGULAR_BATTLE_MODE_A || mode == REGULAR_BATTLE_MODE_B || mode == REGULAR_BATTLE_MODE_C ||
           mode == REGULAR_BATTLE_MODE_D || mode == REGULAR_BATTLE_MODE_E;
}

/* Returns 1 if active chip slot 8 holds a chip, the battle mode checks navi stats
 * and the player side's navi stats mark it ready, else 0. */
u32 check_active_slot8_navi_ready(void) {
    ActiveChipLoc loc = locate_active_chip(CHECKED_CHIP_SLOT);

    ActiveChipEntry *chip = loc.entry;
    if (chip->unk_00 == EMPTY_CHIP_ENTRY) {
        return 0;
    }

    if (!battle_mode_checks_navi_stats(call_GetBattleMode_battle_checkActiveSlot8NaviStatReady_802A5DA())) {
        return 0;
    }

    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;
    u32 navi_stat =
        call_GetBattleNaviStatsByte_battle_checkActiveSlot8NaviStatReady_802A5DA(player_side, NAVI_STATS_READY_OFFSET);
    return navi_stat == NAVI_STATS_READY;
}

/* battle_checkActiveSlot8NaviStatReady_802A5DA: inputs r10 lr; outputs r0 (r4 is preserved).
 * The original sets r4 to 0/1 internally, but its final pop {r4,pc} restores the caller's r4
 * on every path, so the adapter must leave R4 untouched. */
Next battle_checkActiveSlot8NaviStatReady_802A5DA(void) {
    R0 = check_active_slot8_navi_ready();
    RETURN_TO_CALLER();
}

/* ── battle_clearActiveChipState2 ── */
FolderScan scan_folder_chips(void);
ActiveChipLoc locate_active_chip(u32 slot);

enum {
    CHIP_STATE_TO_CLEAR = 2 /* active-chip state byte value that is reset to 0 */
};

/* Walk the active chip slots and reset any slot in the state to clear.
 * The number of slots visited is the folder chip count, capped by the owner's slot limit.
 * The first slot is always visited, even if that limit is 0.
 * Returns the folder scan. */
FolderScan clear_active_chip_state2(S20364C0 *owner) {
    FolderScan folder = scan_folder_chips();
    s32 chipCount = folder.count;
    s32 slotLimit = owner->Unk_06;
    s32 numSlots = chipCount < slotLimit ? chipCount : slotLimit;
    s32 slot = 0;

    do {
        /* the slot lookup yields the entry's address as a plain number */
        ActiveChipEntry *chip = locate_active_chip(slot).entry;
        if (chip->unk_07 == CHIP_STATE_TO_CLEAR) {
            chip->unk_07 = 0;
        }
        slot++;
    } while (slot < numSlots);

    return folder;
}

/* battle_clearActiveChipState2(r5 = owner of the chip limit) -> r2, r3 as the folder scan leaves them */
Next battle_clearActiveChipState2(void) {
    u32 savedR4 = R4;
    FolderScan folder = clear_active_chip_state2(G(S20364C0, R5));
    R2 = folder.entryAddr;
    R3 = folder.slotsLeft;
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── expireBattleFlag_802A646 ── */
void expire_battle_flag(Rec_expire_battle_flag_battleObject *battleObject) {
    BattleState *battleState = eToolkit.BattleStatePtr;

    if (!battleState->HasTagChipPair) {
        return;
    }

    /* Clear the flag once the object's counter passes the expiration threshold. */
    u8 threshold = battleState->TagChipFolderIndex;
    u8 counter = battleObject->unk_06;
    if (counter > threshold) {
        battleState->HasTagChipPair = 0;
    }
}

Next expireBattleFlag_802A646(void) {
    expire_battle_flag(G(Rec_expire_battle_flag_battleObject, R5));
    RETURN_TO_CALLER();
}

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
    BATTLE_STATE_FLAG_07 = 0x07 /* byte set to 1 on a freshly cleared battle state */
};

/* Reset the battle state: zero the whole struct, then raise its flag at +7. */
void reset_battle_state(void) {
    call_ZeroFillByWord((uintptr_t)call_get_battleStatePtr(), BATTLE_STATE_SIZE);
    call_get_battleStatePtr()->ChipSelectCursorPos = 1;
}

/* battle_resetBattleState_802A866() -> r3 as left by ZeroFillByWord */
Next battle_resetBattleState_802A866(void) {
    reset_battle_state();
    RETURN_TO_CALLER();
}

/* ── battle_runStateHandlerReadFlag_802A87C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: get_battleStatePtr has no typed C interface yet */
static inline S20364C0 *call_get_battleStatePtr_sub_802A87C(void) {
    GUEST_CALL(get_battleStatePtr);
    return G(S20364C0, R0);
}

/* register form: the battle state handlers are reached through a jump table and
 * expect the BattleState pointer in r5 (r0 = table offset, r1 = handler address). */
static void call_battle_state_handler(u32 tableOffset, u32 handler, u32 battleState) {
    u32 callerR5 = R5;
    R0 = tableOffset;
    R1 = handler;
    R5 = battleState;
    SET_FLAGS_ADD(battleState, 0); /* the flags of the original's move to r5, which a handler reads */
    GUEST_CALL_ADDR(handler);
    R5 = callerR5;
}

/* Run the handler for the current battle state, then return the byte at
 * BattleState+4 as it stands after the handler has run.
 * The first BattleState byte is a byte offset into the handler table
 * (battle_chipSelectScreenSetup_802A8A4, battle_runCurrentStepHandler_802A974, battle_runNextPhase). */
static u32 run_battle_state(void) {
    S20364C0 *battleState = call_get_battleStatePtr_sub_802A87C();
    u32 stateOffset = battleState->JumpOffset00;
    u32 handler = off_802A898[stateOffset / sizeof(*off_802A898)];

    call_battle_state_handler(stateOffset, handler, (uintptr_t)battleState);
    return battleState->Unk_04;
}

/* battle_runStateHandlerReadFlag_802A87C() -> r0 = BattleState byte +4 */
Next battle_runStateHandlerReadFlag_802A87C(void) {
    R0 = run_battle_state();
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectScreenSetup_802A8A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r3;
} call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){R1, R3};
}

void load_screen_assets_decomp_802B060(void);
/* generated wrapper: decomp_802B060 calls its typed function load_screen_assets_decomp_802B060 directly (C values, no guest registers) */
static inline void call_decomp_802B060(void) {
    load_screen_assets_decomp_802B060();
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_sprite_initSequentialIndices_result;
/* register form: generated wrapper: sprite_initSequentialIndices has no typed C interface yet */
static inline call_sprite_initSequentialIndices_result call_sprite_initSequentialIndices(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_initSequentialIndices);
    return (call_sprite_initSequentialIndices_result){R4, R5, R6, R7};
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

typedef struct {
    u32 r0, r1;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* register form: generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 has no typed C interface yet */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){R0, R1};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderChipSelectNames_result_sub_802A8A4;
/* register form: generated wrapper: battle_renderChipSelectNames has no typed C interface yet */
static inline call_battle_renderChipSelectNames_result_sub_802A8A4 call_battle_renderChipSelectNames_sub_802A8A4(
    u32 r0, u32 r1, S20364C0 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderChipSelectNames);
    return (call_battle_renderChipSelectNames_result_sub_802A8A4){R4, R5, R6, R7, R8, R9, R10, R11, R12};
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

/* Fields of the chip-select state block (r5) written during setup. */
enum {
    CHIP_SELECT_STATE = 0x00,   /* u32 */
    CHIP_SELECT_ANIM_0C = 0x0C, /* u8, first result of the anim table lookup */
    CHIP_SELECT_ANIM_0D = 0x0D, /* u8, second result of the anim table lookup */
    CHIP_SELECT_BYTE_0F = 0x0F,
    CHIP_SELECT_BYTE_10 = 0x10,
    CHIP_SELECT_BYTE_11 = 0x11,
    CHIP_SELECT_BYTE_12 = 0x12,
    CHIP_SELECT_FLAG_LIST = 0x1E /* u16, result of getEventFlagList */
};

/* Set up the battle chip-select screen: raise its event flags, load its tiles,
 * reset the state block, draw the chip names and digits, and switch to state 4. */
static void init_chip_select(S20364C0 *state) {
    call_SetEventFlagFromImmediate(EVENT_197 >> 8, EVENT_197 & 0xFF);
    call_SetEventFlagFromImmediate(EVENT_1AD >> 8, EVENT_1AD & 0xFF);

    /* Load the screen's graphics. */
    call_decomp_802B060();
    call_sprite_initSequentialIndices(A_unk_2035000, 0x9070, 0x6008E00);
    call_sub_802B51C(unk_2035000, 0x90D4);

    ST16((uintptr_t)state + CHIP_SELECT_FLAG_LIST, call_getEventFlagList(G(u8, A_unk_2031000)));

    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8(0, A_dword_8129180);
    state->FirstBattleTutorialStep = anim.r0;
    state->Unk_0d = anim.r1;

    state->PulsePhase = 0;
    state->JumpOffset12 = 0;
    state->ScrollPending = 0xFF;
    state->TargetTableIndex = 0xFF;

    call_battle_renderChipSelectNames_sub_802A8A4(A_unk_2031000, A_decomp_2032000, state);
    call_queueBcdDigitTiles_sub_802A8A4(A_unk_2030E60, unk_2031000, state);

    ST32(state + CHIP_SELECT_STATE, 4);
    call_dispatch_801DACC_sub_802A8A4(0x20000);
}

/* battle_chipSelectScreenSetup_802A8A4(r5 = chip-select state); registers and flags are left as
 * dispatch_801DACC returns them. */
Next battle_chipSelectScreenSetup_802A8A4(void) {
    init_chip_select(G(S20364C0, R5));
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
static void run_next_phase(S20364C0 *phase_state, bool entry_overflow) {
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
void scroll_bg2_left_step(u32 soundArg, S20364C0 *state);
void pick_two_grid_items(S20364C0 *menu, u32 entry_r2);
WipeTransitionResult bg2_wipe_transition_step(S20364C0 *work);
void run_cursor_state(S20364C0 *object, u32 spawnArg, u32 handlerArg, u32 *spawnResult, u32 *cursorResult);
void update_enemy_entry(S20364C0 *unit);
void wait_for_chatbox(S20364C0 *waiter);
void chatbox_waitDrawListMarkers(u32 r2, S20364C0 *object);
void draw_next_arrow_oam(S20364C0 *object, u16 *dialogArchive, u32 markerValue);
void render_sprite_pair(S20364C0 *list, ObjectHeader *header, u32 carried);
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
static void run_current_step(S20364C0 *state, S20364C0 *stateAddress, u16 *runDialog, u32 *handlerArg, u32 *cursorWord,
                             u32 *carriedValue, u32 *keptWordA, u32 *keptWordB) {
    u32 stepArg = *handlerArg;
    u32 entryValue = *carriedValue;
    u32 entryWordA = *keptWordA;
    u32 entryWordB = *keptWordB;

    switch (state->CustMenuState) {
    case STEP_SCROLL_BG2_LEFT:
        scroll_bg2_left_step(stepArg, state);
        break;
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
Bg2ScrollResult scroll_bg2_left_write_tiles(S20364C0 *state, u32 soundArg);

enum { SCROLL_STEP_AFTER_LEFT = 4, SCROLL_NOTHING_PENDING = 0xFF };

/* Run one frame of the leftward BG2 scroll. Once the scroll position reaches 0, advance the scroll state;
 * the sub-step is 1 if a further scroll is pending, else 0. */
void scroll_bg2_left_step(u32 soundArg, S20364C0 *state) {
    Bg2ScrollResult scroll = scroll_bg2_left_write_tiles(state, soundArg);

    if (scroll.scrollX == 0) {
        state->CustMenuState = SCROLL_STEP_AFTER_LEFT;
        state->StateHandled = state->ScrollPending != SCROLL_NOTHING_PENDING;
    }
}

Next ow_scrollBg2LeftStepState(void) {
    scroll_bg2_left_step(R2, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battlePickTwoGridItems ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r5;
} call_battleObject_queueFourOamFromFixedTable_result;
/* register form: generated wrapper: battleObject_queueFourOamFromFixedTable has no typed C interface yet */
static inline call_battleObject_queueFourOamFromFixedTable_result call_battleObject_queueFourOamFromFixedTable(
    S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_queueFourOamFromFixedTable);
    return (call_battleObject_queueFourOamFromFixedTable_result){R2, R5};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_battlePickTwoGridItems;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battlePickTwoGridItems call_PlaySoundEffect_battlePickTwoGridItems(u32 r0,
                                                                                                             u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battlePickTwoGridItems){R2, R3, R4, R5, R6, R7, R10};
}

void subtract_lookup_value(u32 slot, S20364C0 *object);
/* generated wrapper: battle_subtractLookupValue calls its typed function subtract_lookup_value directly (C values, no guest registers) */
static inline void call_battle_subtractLookupValue(u32 slot, S20364C0 *object) {
    subtract_lookup_value(slot, object);
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderChipSelectNames_result;
/* register form: generated wrapper: battle_renderChipSelectNames has no typed C interface yet */
static inline call_battle_renderChipSelectNames_result call_battle_renderChipSelectNames(u32 r0, u32 r1, S20364C0 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderChipSelectNames);
    return (call_battle_renderChipSelectNames_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
} call_queueBcdDigitTiles_result;
/* register form: generated wrapper: queueBcdDigitTiles has no typed C interface yet */
static inline call_queueBcdDigitTiles_result call_queueBcdDigitTiles(u32 r0, u32 r1, S20364C0 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(queueBcdDigitTiles);
    return (call_queueBcdDigitTiles_result){R1, R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r4, r5, r6, r7;
} call_RunTextScriptBattleRunDialog_result;
/* register form: generated wrapper: RunTextScriptBattleRunDialog has no typed C interface yet */
static inline call_RunTextScriptBattleRunDialog_result call_RunTextScriptBattleRunDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptBattleRunDialog);
    return (call_RunTextScriptBattleRunDialog_result){R2, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r5;
} call_sub_802B5DC_result;
/* register form: generated wrapper: chatbox_runEText2030860Script_802B5DC has no typed C interface yet */
static inline call_sub_802B5DC_result call_sub_802B5DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_runEText2030860Script_802B5DC);
    return (call_sub_802B5DC_result){R2, R5};
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r12;
} call_menu_adjustCursorOrValue_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result call_menu_adjustCursorOrValue_811F7F8(u32 r0, u32 r1, u32 r2,
                                                                                                 u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result){R0, R3, R4, R5, R6, R7, R8, R9, R10, R12};
}

void cancel_submenu_entry(S20364C0 *menu);
/* generated wrapper: submenu_cancelEntryOnB calls its typed function cancel_submenu_entry directly (C values, no guest registers) */
static inline void call_submenu_cancelEntryOnB(S20364C0 *menu) {
    cancel_submenu_entry(menu);
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_sub_802B15C_result;
/* register form: generated wrapper: battle_drawListRowMarker_802B15C has no typed C interface yet */
static inline call_sub_802B15C_result call_sub_802B15C(u32 r0, S20364C0 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_drawListRowMarker_802B15C);
    return (call_sub_802B15C_result){R4, R5, R6, R7};
}

typedef struct {
    u32 r5;
} call_sub_802B1E4_result;
/* register form: generated wrapper: battle_drawTableAnimIfActive_802B1E4 has no typed C interface yet */
static inline call_sub_802B1E4_result call_sub_802B1E4(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_drawTableAnimIfActive_802B1E4);
    return (call_sub_802B1E4_result){R5};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_object_queueOamEntryFromBase_result;
/* register form: generated wrapper: object_queueOamEntryFromBase has no typed C interface yet */
static inline call_object_queueOamEntryFromBase_result call_object_queueOamEntryFromBase(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_queueOamEntryFromBase);
    return (call_object_queueOamEntryFromBase_result){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Chip select screen: the cursor grid from which up to two items are picked. */

enum {
    /* menu work struct (r5) */
    MENU_STATE = 0x01,
    MENU_SUBSTATE = 0x02,   /* non-zero: the "pick finished?" prompt is up */
    MENU_FIRST_PICK = 0x10, /* list index of each picked item, NO_PICK if empty */
    MENU_SECOND_PICK = 0x11,
    MENU_PICKED_COST = 0x12,
    MENU_SCROLL = 0x20,
    MENU_PREV_SCROLL = 0x22,
    MENU_CURSOR = 0x24,
    MENU_PREV_CURSOR = 0x26,

    NO_PICK = 0xFF,
    EMPTY_ENTRY = 0xFFFF,
    MAX_PICKED_COST = 0x32,

    ITEM_INFO_SIZE = 8,
    ITEM_INFO_COST = 4,

    /* joypad bits */
    PAD_A = 0x001,
    PAD_B = 0x002,
    PAD_RIGHT = 0x010,
    PAD_LEFT = 0x020,
    PAD_R = 0x100,
    PAD_L = 0x200
};

static u32 held_keys(Toolkit *toolkit_addr) {
    Toolkit *toolkit = toolkit_addr;
    return toolkit->JoypadPtr->LowSensitivityHeld;
}

/* List index under the cursor. */
static u32 selected_index(S20364C0 *menu) {
    u32 cursor = menu->ScrollTop;
    u32 scroll = menu->Unk_20;
    return cursor + scroll;
}

/* Redraw the chip names and the numbers next to them; returns the r2 left by the number drawing. */
static u32 redraw_list(S20364C0 *menu) {
    call_battle_renderChipSelectNames(A_unk_2031000, A_decomp_2032000, menu);
    return call_queueBcdDigitTiles(A_unk_2030E60, A_unk_2031000, menu).r2;
}

/* The prompt shown over the grid: A confirms, B takes back the last pick, Left returns.
 * sound_r2 is the r2 value that PlaySoundEffect receives. */
static void handle_prompt(S20364C0 *menu) {
    u32 sound_r2 = call_battleObject_queueFourOamFromFixedTable(menu).r2;

    if (held_keys(&eToolkit) & PAD_A) {
        if (menu->ScrollPending == NO_PICK) {
            call_PlaySoundEffect_battlePickTwoGridItems(SOUND_CANT_JACK_IN, sound_r2);
            return;
        }
        sound_r2 = call_PlaySoundEffect_battlePickTwoGridItems(SOUND_SELECT_82, sound_r2).r2;
        menu->CustMenuState = 8;
        menu->StateHandled = 0;
    } else if (held_keys(&eToolkit) & PAD_B) {
        /* remove the most recent pick */
        u32 pick = menu->TargetTableIndex;
        if (pick != NO_PICK) {
            call_battle_subtractLookupValue(pick, menu);
            menu->TargetTableIndex = NO_PICK;
        } else {
            pick = menu->ScrollPending;
            if (pick != NO_PICK) {
                call_battle_subtractLookupValue(pick, menu);
                menu->ScrollPending = NO_PICK;
            }
        }
        menu->StateHandled = 0;
        sound_r2 = redraw_list(menu);
        call_PlaySoundEffect_battlePickTwoGridItems(SOUND_EXIT_SUBMENU, sound_r2);
        return;
    }

    /* Left goes back to the grid, but only while a pick slot is still free */
    if (menu->ScrollPending != NO_PICK && menu->TargetTableIndex != NO_PICK) {
        return;
    }
    if (held_keys(&eToolkit) & PAD_LEFT) {
        menu->StateHandled = 0;
        call_PlaySoundEffect_battlePickTwoGridItems(SOUND_MENU_CUR_MOVE, sound_r2);
    }
}

/* A on the grid: put the item under the cursor into the next free pick slot. */
static void pick_selected_item(S20364C0 *menu) {
    u32 slot = MENU_FIRST_PICK;
    if (menu->ScrollPending != NO_PICK) {
        slot = MENU_SECOND_PICK;
    }

    u32 index = selected_index(menu);
    u32 item = unk_2031000[index];
    u32 cost = 0;
    bool allowed = false;

    if (item != EMPTY_ENTRY) {
        cost = LD16(A_byte_802B5FC + item * ITEM_INFO_SIZE + ITEM_INFO_COST);
        u32 total = LD16((u32)(uintptr_t)menu + MENU_PICKED_COST) + cost;
        allowed = total <= MAX_PICKED_COST && index != menu->ScrollPending && index != menu->TargetTableIndex;
    }

    if (!allowed) {
        call_PlaySoundEffect_battlePickTwoGridItems(SOUND_CANT_JACK_IN, EMPTY_ENTRY);
        return;
    }

    ST8((u32)(uintptr_t)menu + slot, index);
    menu->JumpOffset12 = (u32)menu->JumpOffset12 + cost;
    if (slot == MENU_SECOND_PICK) {
        menu->StateHandled = 4; /* both slots full: open the prompt */
    }

    call_PlaySoundEffect_battlePickTwoGridItems(SOUND_MENU_SELECT, redraw_list(menu));
}

/* Input handling while the cursor is on the grid. */
static void handle_grid(S20364C0 *menu, u32 entry_r2) {
    if (held_keys(&eToolkit) & PAD_L) {
        /* run from battle dialog */
        menu->CustMenuState = 0x1C;
        u32 sound_r2 = call_RunTextScriptBattleRunDialog(0).r2;
        call_PlaySoundEffect_battlePickTwoGridItems(SOUND_UNSELECT_7B, sound_r2);
        return;
    }

    if (held_keys(&eToolkit) & PAD_R) {
        /* show the description of the item under the cursor */
        u32 item = unk_2031000[selected_index(menu)];
        if (item != EMPTY_ENTRY) {
            u32 sound_r2 = call_sub_802B5DC(item).r2;
            menu->CustMenuState = 0x18;
            call_PlaySoundEffect_battlePickTwoGridItems(0x9C, sound_r2);
        }
        return;
    }

    if (held_keys(&eToolkit) & PAD_RIGHT) {
        menu->StateHandled = 4;
        call_PlaySoundEffect_battlePickTwoGridItems(SOUND_MENU_CUR_MOVE, entry_r2);
        return;
    }

    /* move the cursor / scroll the list */
    if (call_menu_adjustCursorOrValue_811F7F8(held_keys(&eToolkit), 5, 0, 0, (u32)(uintptr_t)menu).r0 != 0) {
        if (menu->ScrollTop != LD16((u32)(uintptr_t)menu + MENU_PREV_CURSOR)) {
            redraw_list(menu);
        } else if (menu->Unk_20 != LD16((u32)(uintptr_t)menu + MENU_PREV_SCROLL)) {
            call_queueBcdDigitTiles(A_unk_2030E60, A_unk_2031000, menu);
        }
        return;
    }

    if (held_keys(&eToolkit) & PAD_A) {
        pick_selected_item(menu);
    } else {
        call_submenu_cancelEntryOnB(menu);
    }
}

/* Per-frame update of the "pick two items from the grid" menu. */
void pick_two_grid_items(S20364C0 *menu, u32 entry_r2) {
    ST16((u32)(uintptr_t)menu + MENU_PREV_CURSOR, menu->ScrollTop);
    ST16((u32)(uintptr_t)menu + MENU_PREV_SCROLL, menu->Unk_20);

    if (menu->StateHandled != 0) {
        handle_prompt(menu);
    } else {
        handle_grid(menu, entry_r2);
    }

    /* draw both pick slots, the cursor (grid only) and the menu sprite */
    call_sub_802B15C(MENU_FIRST_PICK, menu);
    call_sub_802B15C(MENU_SECOND_PICK, menu);
    if (menu->StateHandled == 0) {
        call_sub_802B1E4(menu);
    }
    call_object_queueOamEntryFromBase(menu); /* its r0-r3 and flags are what callers see */
}

/* battlePickTwoGridItems(r5 = menu work struct, r10 = toolkit, r2 = passed on to the sound call) */
Next battlePickTwoGridItems(void) {
    pick_two_grid_items(G(S20364C0, R5), R2);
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
u32 spawn_enemy_step(S20364C0 *spawner, u32 r4, u32 r2);
u32 update_panel_target_cursor(S20364C0 *menu, u32 r2);

/* The object's state byte is a byte offset into the two-entry handler table. */
enum { CURSOR_STATE_SPAWN_ENEMY = 0, CURSOR_STATE_PANEL_TARGET = 4 };

/* Run the handler for the object's current cursor state. Each handler has its
 * own result slot; the slot of the handler that does not run is not written. */
void run_cursor_state(S20364C0 *object, u32 spawnArg, u32 handlerArg, u32 *spawnResult, u32 *cursorResult) {
    switch (object->StateHandled) {
    case CURSOR_STATE_SPAWN_ENEMY:
        *spawnResult = spawn_enemy_step(object, spawnArg, handlerArg);
        break;
    case CURSOR_STATE_PANEL_TARGET:
        *cursorResult = update_panel_target_cursor(object, handlerArg);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* battle_dispatchCursorStateHandler_802ABF4(r5 = object); all results are whatever the handler leaves */
Next battle_dispatchCursorStateHandler_802ABF4(void) {
    run_cursor_state(G(S20364C0, R5), R4, R2, &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyForSlotTick_802AC10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3, r4, r5, r6, r7, r8, r9, r12;
} call_battle_spawnEnemyDecompressSprite_result;
/* register form: generated wrapper: battle_spawnEnemyDecompressSprite has no typed C interface yet */
static inline call_battle_spawnEnemyDecompressSprite_result call_battle_spawnEnemyDecompressSprite(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(battle_spawnEnemyDecompressSprite);
    return (call_battle_spawnEnemyDecompressSprite_result){R0, R1, R3, R4, R5, R6, R7, R8, R9, R12};
}

BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
/* generated wrapper: battle_getEnemySpriteBySlot calls its typed function get_enemy_sprite_by_slot directly (C values, no guest registers) */
static inline BattleObject *call_battle_getEnemySpriteBySlot_sub_802AC10(S20364C0 *object) {
    return get_enemy_sprite_by_slot(object);
}

typedef struct {
    u32 r1, r2, r5;
    bool c, v;
} call_object_setFlag80000_result_sub_802AC10;
/* register form: generated wrapper: object_setFlag80000 has no typed C interface yet */
static inline call_object_setFlag80000_result_sub_802AC10 call_object_setFlag80000_sub_802AC10(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setFlag80000);
    return (call_object_setFlag80000_result_sub_802AC10){R1, R2, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Fields of the controller object in r5 */
enum {
    SPAWNER_PHASE = 0x01,      /* u8 */
    SPAWNER_PHASE_STEP = 0x02, /* u16 */
    SPAWNER_STARTED = 0x03,    /* u8: set once this step has begun */
    SPAWNER_SLOT = 0x05,       /* u8: enemy slot being handled */
    SPAWNER_ENEMY_ID = 0x07,   /* u8: 1-based */
    SPAWNER_VAR_8 = 0x08,      /* u8 */
    SPAWNER_VAR_9 = 0x09,      /* u8 */
    SPAWNER_SLOT_BYTES = 0x0A, /* u8 per slot */
    SPAWNER_SLOT_WORDS = 0x30, /* u32 per slot */
    SPAWNER_TIMER = 0x3C       /* u32 */
};

/* Output registers, and the values that reproduce the final condition flags */

/* Spawn the enemy for the current slot (at most two slots), then wait for its
 * sprite to report state 1 before moving on to the next phase. */
u32 spawn_enemy_step(S20364C0 *spawner, u32 r4, u32 r2) {
    u32 result;

    if (spawner->CustMenuStep == 0) {
        u32 slot;

        spawner->CustMenuStep = 1;
        slot = spawner->Unk_05;

        if (slot >= 2) {
            /* No slots left: reset the phase */
            spawner->CustMenuState = 0;
            spawner->StateHandledAndCustMenuStep = 0;

            result = r2;
            return result;
        }

        u32 spawnIndex = (spawner->ChipSelectCursorPos - 1) * 6 + 1;
        call_battle_spawnEnemyDecompressSprite_result spawned = call_battle_spawnEnemyDecompressSprite(spawnIndex, r4);

        ST32((uintptr_t)spawner + (spawner->Unk_05 << 2) + SPAWNER_SLOT_WORDS, spawned.r0);
        r2 = spawner->Unk_05 + SPAWNER_SLOT_BYTES;
        ST8((uintptr_t)spawner + r2, spawned.r1);

        spawner->NumChipsSelected = 2;
        spawner->Unk_09 = 2;
    }

    BattleObject *sprite = call_battle_getEnemySpriteBySlot_sub_802AC10(spawner);
    u32 spriteState = sprite->CurAction;

    if (spriteState != 1) {
        /* Still waiting */
        result = r2;
        return result;
    }

    sprite->PanelXY = 0;
    call_object_setFlag80000_result_sub_802AC10 flagged = call_object_setFlag80000_sub_802AC10((uintptr_t)sprite);

    spawner->CustMenuState = 0x28;
    spawner->StateHandledAndCustMenuStep = 4;
    spawner->WaitTimer = 8;

    result = flagged.r2;
    return result;
}

Next battle_spawnEnemyForSlotTick_802AC10(void) {
    u32 result = spawn_enemy_step(G(S20364C0, R5), R4, R2);
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── battle_panelTargetCursorUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r4, r5, r6, r7, r10;
} call_sound_playSfx66_result;
/* register form: generated wrapper: sound_playSfx66 has no typed C interface yet */
static inline call_sound_playSfx66_result call_sound_playSfx66(u32 r2) {
    R2 = r2;
    GUEST_CALL(sound_playSfx66);
    return (call_sound_playSfx66_result){R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r0, r2, r3;
} call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){R0, R2, R3};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_battle_panelTargetCursorUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_panelTargetCursorUpdate
call_PlaySoundEffect_battle_panelTargetCursorUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_panelTargetCursorUpdate){R3, R4, R5, R6, R7, R10};
}

BattleObject *get_enemy_sprite_by_slot(S20364C0 *object);
/* generated wrapper: battle_getEnemySpriteBySlot calls its typed function get_enemy_sprite_by_slot directly (C values, no guest registers) */
static inline u32 call_battle_getEnemySpriteBySlot(S20364C0 *object) {
    return (u32)(uintptr_t)get_enemy_sprite_by_slot(object);
}

typedef struct {
    u32 r1, r2, r5;
} call_object_setFlag80000_result;
/* register form: generated wrapper: object_setFlag80000 has no typed C interface yet */
static inline call_object_setFlag80000_result call_object_setFlag80000(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setFlag80000);
    return (call_object_setFlag80000_result){R1, R2, R5};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
} call_chatbox_runScript_result_battle_panelTargetCursorUpdate;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_panelTargetCursorUpdate
call_chatbox_runScript_battle_panelTargetCursorUpdate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_panelTargetCursorUpdate){R3, R4, R5, R6, R7};
}

void place_enemy_on_slot_panel(S20364C0 *slot_record);
/* generated wrapper: battle_placeEnemyOnSlotPanel_802AF0E calls its typed function place_enemy_on_slot_panel directly (C values, no guest registers) */
static inline void call_battle_placeEnemyOnSlotPanel_802AF0E(S20364C0 *slot_record) {
    place_enemy_on_slot_panel(slot_record);
}

/* Button bits of Joypad_LowSensitivityHeld */
#define CURSOR_KEY_A     0x01
#define CURSOR_KEY_B     0x02
#define CURSOR_KEY_RIGHT 0x10
#define CURSOR_KEY_LEFT  0x20
#define CURSOR_KEY_UP    0x40
#define CURSOR_KEY_DOWN  0x80

/* Fields of the targeting menu state (r5) */
#define TARGETING_STATE        0x01 /* u8: current menu state */
#define TARGETING_STATE_TIMER  0x02 /* u16: reset on every state change */
#define TARGETING_PICK_COUNT   0x05 /* u8: targets picked so far */
#define TARGETING_PICKED_VALUE 0x07 /* u8 */
#define TARGETING_PANEL_X      0x08 /* u8: columns 1..3 */
#define TARGETING_PANEL_Y      0x09 /* u8: rows 1..3 */
#define TARGETING_TABLE_INDEX  0x11 /* u8: index into unk_2031000, 0xFF = none */

/* A panel can be targeted if none of the blocking bits are set and the required bit is */
#define TARGET_PANEL_BLOCKING_FLAGS 0x0F800000
#define TARGET_PANEL_REQUIRED_FLAG  0x10

static void set_targeting_state(S20364C0 *menu, u32 state) {
    menu->CustMenuState = state;
    menu->StateHandledAndCustMenuStep = 0;
}

/* One frame of picking a panel with the cursor.
 * r2 is carried along because the sound routine takes it.
 * Returns the value left in r3: the joypad pointer, unless a callee replaced it. */
u32 update_panel_target_cursor(S20364C0 *menu, u32 r2) {
    Joypad *r3 = eToolkit.JoypadPtr;
    u32 keys = r3->LowSensitivityHeld;

    /* A direction that would leave the 3x3 area falls through to the next key */
    if ((keys & CURSOR_KEY_UP) && (u32)menu->Unk_09 > 1) {
        menu->Unk_09 = (u32)menu->Unk_09 - 1;
        call_sound_playSfx66(r2);
    } else if ((keys & CURSOR_KEY_DOWN) && (u32)menu->Unk_09 < 3) {
        menu->Unk_09 = (u32)menu->Unk_09 + 1;
        call_sound_playSfx66(r2);
    } else if ((keys & CURSOR_KEY_LEFT) && (u32)menu->NumChipsSelected > 1) {
        menu->NumChipsSelected = (u32)menu->NumChipsSelected - 1;
        call_sound_playSfx66(r2);
    } else if ((keys & CURSOR_KEY_RIGHT) && (u32)menu->NumChipsSelected < 3) {
        menu->NumChipsSelected = (u32)menu->NumChipsSelected + 1;
        call_sound_playSfx66(r2);
    } else if (keys & CURSOR_KEY_A) {
        call_object_getPanelParameters_result panel =
            call_object_getPanelParameters(menu->NumChipsSelected, menu->Unk_09);
        r2 = panel.r2;
        r3 = G(Joypad, panel.r3);

        if ((panel.r0 & TARGET_PANEL_BLOCKING_FLAGS) != 0 || (panel.r0 & TARGET_PANEL_REQUIRED_FLAG) == 0) {
            call_PlaySoundEffect_battle_panelTargetCursorUpdate(SOUND_CANT_JACK_IN, r2);
        } else {
            u32 enemy = call_battle_getEnemySpriteBySlot(menu);
            r2 = call_object_setFlag80000(enemy).r2;
            call_PlaySoundEffect_battle_panelTargetCursorUpdate(SOUND_SELECT_67, r2);

            u32 picks = (u32)menu->Unk_05 + 1;
            menu->Unk_05 = picks;

            u32 index = 0xFF;
            if (picks < 2) {
                index = menu->TargetTableIndex;
            }

            if (index == 0xFF) {
                /* Second pick, or no table entry: show the message */
                r3 = G(Joypad, call_chatbox_runScript_battle_panelTargetCursorUpdate(A_TextScript8736D74, 0x28).r3);
                set_targeting_state(menu, 0x14);
            } else {
                menu->ChipSelectCursorPos = unk_2031000[index];
                set_targeting_state(menu, 0xC);
            }
        }
    } else if (keys & CURSOR_KEY_B) {
        call_PlaySoundEffect_battle_panelTargetCursorUpdate(SOUND_UNSELECT_68, r2);
        set_targeting_state(menu, 0x10);
    }

    /* Draw the cursor. (The original also builds a position word from the panel
     * coordinates in r0, but battle_placeEnemyOnSlotPanel_802AF0E only takes r5.) */
    call_battle_placeEnemyOnSlotPanel_802AF0E(menu);
    return (u32)(uintptr_t)r3;
}

/* battle_panelTargetCursorUpdate(r2, r5 = targeting menu, r10 = toolkit)
 * r0-r2 and the flags are left as battle_placeEnemyOnSlotPanel_802AF0E returns them. */
Next battle_panelTargetCursorUpdate(void) {
    R3 = update_panel_target_cursor(G(S20364C0, R5), R2);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r5;
    bool z, n, c, v;
} call_sub_802AF0E_result_object_waitCountdownStep;
/* register form: generated wrapper: battle_placeEnemyOnSlotPanel_802AF0E has no typed C interface yet */
static inline call_sub_802AF0E_result_object_waitCountdownStep call_sub_802AF0E_object_waitCountdownStep(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_placeEnemyOnSlotPanel_802AF0E);
    return (call_sub_802AF0E_result_object_waitCountdownStep){
        R0, R1, R2, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Fields of the waiting object that this step touches */
#define WAIT_PHASE_OFFSET 0x01 /* u8 */
#define WAIT_STEP_OFFSET  0x02 /* u16 */
#define WAIT_TIMER_OFFSET 0x3C /* u32, frames left to wait */

#define WAIT_DONE_PHASE 0x0C
#define WAIT_DONE_STEP  4

/* register form: callers branch on the flags, which come from the timer decrement while waiting
 * but are whatever battle_placeEnemyOnSlotPanel_802AF0E leaves once the wait ends, so only the waiting path may set them. */
/* Count one frame off the object's wait timer. When it runs out, move the object on to its next
 * phase. Returns the r0 left behind: the frames remaining, or battle_placeEnemyOnSlotPanel_802AF0E's result. */
u32 count_down_wait(S20364C0 *object) {
    u32 framesBefore = LD32((u32)(uintptr_t)object + WAIT_TIMER_OFFSET);
    u32 framesLeft = framesBefore - 1;

    ST32((u32)(uintptr_t)object + WAIT_TIMER_OFFSET, framesLeft);
    if (framesLeft != 0) {
        SET_FLAGS_CMP(framesBefore, 1);
        return framesLeft;
    }

    ST8((u32)(uintptr_t)object + WAIT_PHASE_OFFSET, WAIT_DONE_PHASE);
    ST16((u32)(uintptr_t)object + WAIT_STEP_OFFSET, WAIT_DONE_STEP);
    return call_sub_802AF0E_object_waitCountdownStep(object).r0;
}

/* object_waitCountdownStep(r5 = object) -> r0, flags (r1, r2 are left by battle_placeEnemyOnSlotPanel_802AF0E) */
Next object_waitCountdownStep(void) {
    R0 = count_down_wait(G(S20364C0, R5));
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

void object_set_flag_80000(BattleObject *object);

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
 * Either way, hide the chatbox. */
void wait_for_chatbox(S20364C0 *waiter) {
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
        object_set_flag_80000(sprite);

        waiter->CustMenuState = WAITER_STEP_AFTER_SETUP;
        waiter->StateHandledAndCustMenuStep = WAITER_SUBSTEP_AFTER_SETUP;
    } else {
        /* one word-wide store over the state, step and timer fields */
        *(u32 *)waiter = WAITER_STATE_WORD_NO_CHAT;
    }

    call_chatbox_8040818();
}

/* ow_chatboxWaitStep(r5 = waiting object); r0-r2 and flags are as the last callee leaves them */
Next ow_chatboxWaitStep(void) {
    u32 waiter = R5;
    wait_for_chatbox(G(S20364C0, R5));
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
void queue_oam_entry_from_base(S20364C0 *object);

enum {
    CHATBOX_WAIT_FLAG_battle_chatboxWaitDrawListMarkers_802AE5C =
        0x80,               /* chatbox flag that holds off the step change */
    WAIT_DONE_SOUND = 0x9E, /* sound played once the flag is clear */
    MENU_STATE_AFTER_WAIT = 4,
    FIRST_MARKER_ENTRY_FIELD = 0x10, /* which stored list entry each marker surrounds */
    SECOND_MARKER_ENTRY_FIELD = 0x11
};

/* Chatbox wait tick: once chatbox flag 0x80 is clear, play a sound and advance the
 * menu state. Every tick, draw both list row markers and queue the menu's OAM entry. */
void chatbox_waitDrawListMarkers(u32 soundParam, S20364C0 *menuAddress) {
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
    queue_oam_entry_from_base(menu);
}

/* battle_chatboxWaitDrawListMarkers_802AE5C: 0802AE5C-0802AE84 THUMB */
Next battle_chatboxWaitDrawListMarkers_802AE5C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    chatbox_waitDrawListMarkers(R2, G(S20364C0, R5));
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
void queue_oam_entry_from_base(S20364C0 *object);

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
 * queue the arrow's OAM entry. The marker value is handed from the first marker drawing to the second. */
void draw_next_arrow_oam(S20364C0 *object, u16 *dialogArchive, u32 markerValue) {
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
    queue_oam_entry_from_base(object);
}

Next object_drawNextArrowOam(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    draw_next_arrow_oam(G(S20364C0, R5), G(u16, A_TextScriptBattleRunDialog), R4);
    R4 = saved4;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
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
void queue_oam_entry_from_base(S20364C0 *object);

enum {
    CHATBOX_RENDER_FLAG = 0x80,      /* chatbox flag tested before drawing */
    OBJECT_INDEX_NO_CHATBOX = 0x24,  /* object index used while that flag is clear */
    MARKER_ENTRY_FIELD_FIRST = 0x10, /* entry field of the first row marker */
    MARKER_ENTRY_FIELD_SECOND = 0x11 /* entry field of the second row marker */
};

/* Draw the two list row markers of the object, then queue its OAM entry.
 * While the chatbox flag is clear, the object's index is first set to OBJECT_INDEX_NO_CHATBOX.
 * header is the same object as list. carried is handed through both marker draws. */
void render_sprite_pair(S20364C0 *list, ObjectHeader *header, u32 carried) {
    if (call_chatbox_mask_eFlags2009F38_object_renderSpritePair(CHATBOX_RENDER_FLAG)) {
        header->Index = OBJECT_INDEX_NO_CHATBOX;
    }

    carried = draw_list_row_marker(list, MARKER_ENTRY_FIELD_FIRST, carried);
    draw_list_row_marker(list, MARKER_ENTRY_FIELD_SECOND, carried);

    queue_oam_entry_from_base(list);
}

/* object_renderSpritePair(r5 = object) */
Next object_renderSpritePair(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    render_sprite_pair(G(S20364C0, R5), G(ObjectHeader, R5), R4);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *lookup_enemy_struct1(u32 enemy_index);
/* generated wrapper: enemy_getStruct1 calls its typed function lookup_enemy_struct1 directly (C values, no guest registers) */
static inline u8 *call_enemy_getStruct1(u32 enemy_index) {
    return lookup_enemy_struct1(enemy_index);
}

typedef struct {
    u32 r0, r4, r6, r8, r9, r12;
} call_sprite_decompress_result;
/* register form: generated wrapper: sprite_decompress has no typed C interface yet */
static inline call_sprite_decompress_result call_sprite_decompress(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_decompress);
    return (call_sprite_decompress_result){R0, R4, R6, R8, R9, R12};
}

typedef struct {
    u32 r0, r3, r4, r7;
} call_battle_spawnEnemyObject_result;
/* register form: generated wrapper: battle_spawnEnemyObject has no typed C interface yet */
static inline call_battle_spawnEnemyObject_result call_battle_spawnEnemyObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                               u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnEnemyObject);
    return (call_battle_spawnEnemyObject_result){R0, R3, R4, R7};
}

/* Decompress the enemy's sprite, then spawn its battle object. */
SpawnedEnemy spawn_enemy_decompress_sprite(u32 enemy_id) {
    /* The first two bytes of the enemy's struct select its sprite. */
    u8 *enemy_info = call_enemy_getStruct1(enemy_id);
    u32 sprite_arg1 = enemy_info[1];
    u32 sprite_arg0 = *enemy_info;
    call_sprite_decompress_result decompressed = call_sprite_decompress(sprite_arg0, sprite_arg1);

    /* r4 is whatever sprite_decompress left; r6 and r7 carry the id and sprite result. */
    call_battle_spawnEnemyObject_result spawned =
        call_battle_spawnEnemyObject(enemy_id, 2, 2, 0, decompressed.r4, 0, enemy_id, decompressed.r0);

    SpawnedEnemy result = {spawned.r0, spawned.r7};
    return result;
}

/* battle_spawnEnemyDecompressSprite(r0 = enemy id) -> r0 = spawn result, r1 = sprite result.
 * r5-r7 are used to pass arguments to the callees, so they are saved and restored here. */
Next battle_spawnEnemyDecompressSprite(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpawnedEnemy result = spawn_enemy_decompress_sprite(R0);
    R0 = result.object;
    R1 = result.sprite;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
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

/* Panel position in the slot's record (r5 on entry). */
enum { SLOT_RECORD_PANEL_X = 0x8, SLOT_RECORD_PANEL_Y = 0x9 };

/* Panel fields of the enemy's battle object. */
enum { ENEMY_PANEL_X = 0x12, ENEMY_PANEL_Y = 0x13, ENEMY_FUTURE_PANEL_X = 0x14, ENEMY_FUTURE_PANEL_Y = 0x15 };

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
    R5 = (u32)(uintptr_t)slot_record;
    RETURN_TO_CALLER();
}

/* ── object_setFlag80000 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2;
} call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){R1, R2};
}

#define OBJECT_FLAG_80000 0x80000

/* Set object flag 0x80000 on a battle object. */
void object_set_flag_80000(BattleObject *object) {
    call_object_setFlag2(OBJECT_FLAG_80000, (u32)(uintptr_t)object);
}

/* object_setFlag80000(r0 = battle object); the caller's r5 is kept */
Next object_setFlag80000(void) {
    u32 saved_r5 = R5;
    object_set_flag_80000(G(BattleObject, R0));
    R5 = saved_r5;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_ow_scrollBg2LeftWriteTiles;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_scrollBg2LeftWriteTiles call_PlaySoundEffect_ow_scrollBg2LeftWriteTiles(
    u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_scrollBg2LeftWriteTiles){R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r2;
} call_bgmap_WriteTileIdAtBlock_800187C_result;
/* register form: generated wrapper: bgmap_WriteTileIdAtBlock_800187C has no typed C interface yet */
static inline call_bgmap_WriteTileIdAtBlock_800187C_result call_bgmap_WriteTileIdAtBlock_800187C(u32 r0, u32 r1, u32 r2,
                                                                                                 u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bgmap_WriteTileIdAtBlock_800187C);
    return (call_bgmap_WriteTileIdAtBlock_800187C_result){R2};
}

enum {
    BG2_SCROLL_START = 0x78,    /* initial BG2 X scroll; also marks the state as initialised */
    BG2_SCROLL_STEP = 0xC,      /* pixels scrolled left per call */
    BG2_FIRST_COLUMN = 0xF,     /* one past the first tile column to write */
    BG2_COLUMN_HEIGHT = 0x14,   /* tiles written per column */
    BG2_SOURCE_ROW_SIZE = 0x1E, /* bytes between rows of the tile source */
    BG2_TILE_LAYER = 3
};

/* Scroll BG2 one step to the left and write the tile columns that come into view.
 * state: +2 initialised byte, +0x38 scroll X, +0x3C next tile column (counts down).
 * soundArg is the r2 handed through to PlaySoundEffect on the first call. */
Bg2ScrollResult scroll_bg2_left_write_tiles(S20364C0 *state, u32 soundArg) {
    Bg2ScrollResult result;
    u32 columnsLeft;

    /* first call: set the starting scroll position and play the sound */
    if (state->StateHandled == 0) {
        eToolkit.RenderInfoPtr->BG2ScrollX = BG2_SCROLL_START;
        call_PlaySoundEffect_ow_scrollBg2LeftWriteTiles(SOUND_SELECT_79, soundArg);
        state->WaitTimer = BG2_FIRST_COLUMN;
        state->BackgroundScrollX = BG2_SCROLL_START;
        state->StateHandled = BG2_SCROLL_START;
    }

    result.scrollX = state->BackgroundScrollX - BG2_SCROLL_STEP;

    /* one or two columns this step, depending on bit 2 of the new scroll position */
    columnsLeft = ((result.scrollX & 4) >> 2) + 1;
    do {
        u32 column = state->WaitTimer - 1;
        u32 source, blockX, row;

        state->WaitTimer = column;
        source = A_unk_2035000 + (column << 1);
        blockX = (column << 1) >> 1; /* drops the top bit, as the original does */

        for (row = 0; row < BG2_COLUMN_HEIGHT; row++) {
            call_bgmap_WriteTileIdAtBlock_800187C(blockX, row, BG2_TILE_LAYER, LD16(source));
            source += BG2_SOURCE_ROW_SIZE;
        }
    } while (--columnsLeft != 0);

    state->BackgroundScrollX = result.scrollX;
    result.renderInfo = eToolkit.RenderInfoPtr;
    result.renderInfo->BG2ScrollX = result.scrollX;
    return result;
}

Next ow_scrollBg2LeftWriteTiles(void) {
    Bg2ScrollResult result = scroll_bg2_left_write_tiles(G(S20364C0, R5), R2);
    SET_FLAGS_CMP(result.scrollX, 0);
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
CopyListResult process_copy_list(u32 entry, u32 r1, u32 r3);

/* Load this screen's assets from the zero-terminated list at initRefs_802B070:
 * background and sprite tiles, two 0x20-byte palettes and a text script.
 * Each entry is (source, destination, work buffer or size). */
void load_screen_assets_decomp_802B060(void) {
    /* The list is not empty, so its entries replace the two carried-in values;
     * nothing here uses what the copy leaves behind, so 0 is passed for both. */
    process_copy_list(A_initRefs_802B070, 0, 0);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_object_computeAndQueueOamEntry_811FA98_result;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result call_object_computeAndQueueOamEntry_811FA98(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Halfword fields of the object in r5, passed on to the OAM builder.
 * Their meaning is not established by this function alone. */
#define OAM_SOURCE_FIELD_1E 0x1E
#define OAM_SOURCE_FIELD_24 0x24

/* Fixed OAM parameters for this kind of entry */
#define BASE_OAM_ARG0 ((0x62 << 16) | 0xC)
#define BASE_OAM_ARG1 0x10002
#define BASE_OAM_ARG4 7
#define BASE_OAM_ARG6 0xB370
#define BASE_OAM_ARG7 0x48

/* Queue the object's OAM entry using the fixed base settings and the object's
 * two halfword fields. Results and flags are those of the callee. */
void queue_oam_entry_from_base(S20364C0 *object) {
    u32 field1E = LD16((uintptr_t)object + OAM_SOURCE_FIELD_1E);
    u32 field24 = object->ScrollTop;

    call_object_computeAndQueueOamEntry_811FA98(BASE_OAM_ARG0, BASE_OAM_ARG1, field1E, field24, BASE_OAM_ARG4,
                                                BASE_OAM_ARG6, BASE_OAM_ARG7);
}

/* object_queueOamEntryFromBase(r5 = object); r4, r6 and r7 are preserved */
Next object_queueOamEntryFromBase(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    queue_oam_entry_from_base(G(S20364C0, R5));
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

/* ── getEventFlagList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_getEventFlagList(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

#define EVENT_FLAG_LIST_SLOTS 0x1B  /* number of entries in the flag table and the list */
#define EVENT_FLAG_LIST_BASE  0x197 /* flag that is listed as ID 1 */
#define EVENT_FLAG_LIST_BYTES (EVENT_FLAG_LIST_SLOTS * sizeof(u16)) /* size of the halfword list in bytes */
#define EVENT_FLAG_EMPTY_BYTE 0xFF /* fill byte: two of them make an empty 0xFFFF slot */

/* Build a list of which of 27 event flags are set. Each flag has its own halfword slot
 * in `list`: a set flag stores its 1-based ID, a clear one leaves the slot at 0xFFFF.
 * Returns the number of slots (not the number of flags that are set). */
u32 get_event_flag_list(u8 *list) {
    u16 *slots = (u16 *)list;
    u32 slot;

    call_ByteFill(list, EVENT_FLAG_LIST_BYTES, EVENT_FLAG_EMPTY_BYTE);

    for (slot = 0; slot < EVENT_FLAG_LIST_SLOTS; slot++) {
        /* the flag numbers are a word table in ROM */
        const u32 *flag_entry = &byte_802B2E0[slot];

        if (!call_TestEventFlag_getEventFlagList(*flag_entry)) { /* Z clear when the flag is set */
            slots[slot] = *flag_entry - EVENT_FLAG_LIST_BASE + 1;
        }
    }

    return slot;
}

/* getEventFlagList(r0 = halfword list to fill) -> r0 = slot count */
Next getEventFlagList(void) {
    R0 = get_event_flag_list(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── battle_renderChipSelectNames ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_battle_renderChipSelectNames(u32 text_base, u32 entry_index,
                                                                           u32 work_buffer, u32 vram_dest, u32 width,
                                                                           u32 lines, u32 glyph_tiles,
                                                                           u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

#define CHIP_NAME_ROWS     5
#define CHIP_NAME_GFX_SIZE 0x280 /* bytes of tile graphics per name */
#define CHIP_NAME_VRAM     0x6008E00
#define CHIP_NAME_NONE     0xFFFF /* empty slot in the chip list */
#define NO_MARKED_ROW      0xFF
#define NAME_COLOR_NORMAL  0x8
#define NAME_COLOR_MARKED  0xC

enum {
    EMPTY_SLOT_TEXT_INDEX = 0x29, /* text entry shown for an empty slot */
    CHIP_RECORD_HALFWORDS = 4,    /* size of one chip's record in byte_802B5FC */
    CHIP_RECORD_VALUE = 2,        /* halfword of the record checked against the limit */
    CHIP_TOTAL_LIMIT = 50,        /* a higher total marks the name */
    NAME_RENDER_WIDTH = 0xA       /* width argument of the text renderer */
};

/* Caller's registers that the text renderer's arguments overwrite. */
typedef struct {
    u32 r4, r5, r6, r7;
} ChipNamesSavedRegs;

/* Draw the names of the five chips visible in the chip list.
 * chip_ids: u16 chip list; gfx_buffer: RAM buffer for the rendered names;
 * menu: list state (+0x24 scroll position, +0x10/+0x11 marked entries,
 * +0x12 amount added to each chip's value before the limit check). */
static void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu) {
    for (u32 row = 0; row < CHIP_NAME_ROWS; row++) {
        u32 color = NAME_COLOR_NORMAL;
        u32 list_index = row + menu->unk_24;

        /* The second marked entry only counts if the first one is set. */
        u32 marked = menu->unk_10;
        if (marked != NO_MARKED_ROW) {
            if (list_index == marked) {
                color = NAME_COLOR_MARKED;
            } else {
                marked = menu->unk_11;
                if (marked != NO_MARKED_ROW && list_index == marked) {
                    color = NAME_COLOR_MARKED;
                }
            }
        }

        u32 chip = chip_ids[list_index];
        u32 text_script;
        u32 text_index;
        if (chip == CHIP_NAME_NONE) {
            text_script = A_TextScript8736D74;
            text_index = EMPTY_SLOT_TEXT_INDEX;
            color = NAME_COLOR_MARKED;
        } else {
            /* chips whose total goes over the limit get the marked color too */
            u32 total = byte_802B5FC[chip * CHIP_RECORD_HALFWORDS + CHIP_RECORD_VALUE] + (u32)menu->unk_12;
            if (total > CHIP_TOTAL_LIMIT) {
                color = NAME_COLOR_MARKED;
            }
            text_index = byte_802B3F8[chip];
            text_script = A_TextScriptVirusChipNames;
        }

        u32 gfx_offset = row * CHIP_NAME_GFX_SIZE;
        call_renderTextGfx_8045F8C_battle_renderChipSelectNames(text_script, text_index, gfx_buffer + gfx_offset,
                                                                CHIP_NAME_VRAM + gfx_offset, NAME_RENDER_WIDTH, 1,
                                                                A_dword_86B7AE0, color);
    }
}

/* battle_renderChipSelectNames(r0 = chip list, r1 = gfx buffer, r5 = menu state) */
Next battle_renderChipSelectNames(void) {
    ChipNamesSavedRegs saved = {R4, R5, R6, R7};
    render_chip_select_names(G(u16, R0), R1, G(Rec_render_chip_select_names_menu, R5));
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── queueBcdDigitTiles ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);

enum {
    BCD_NUMBER_ROWS = 3,        /* numbers shown per list entry */
    BCD_TABLE_ENTRY_STRIDE = 4, /* table halfwords per list entry id */
    BCD_TOP_DIGIT_SHIFT = 12,   /* bit position of the thousands digit */
    BCD_DIGIT_BITS = 4,
    BCD_DIGIT_MASK = 0xF,
    BCD_TILE_BYTES = 0x20,    /* one 4bpp 8x8 tile */
    BCD_BLANK_TILE = 10,      /* tile after digits 0-9 */
    BCD_EMPTY_ENTRY = 0xFFFF, /* list slot with nothing in it */
    BCD_DIGIT_VRAM = 0x6009A80,
    BCD_GFX_COPY_TYPE = 3 /* word-aligned graphics copy */
};

/* How far the drawing got, and what the last tile copy left behind. */

/* Draw the three 4-digit numbers of the selected list entry into VRAM.
 * digit_tiles: graphics for 0-9 followed by a blank tile.
 * entry_list:  u16 entry ids.
 * menu:        holds the list position as two halfwords. */
BcdTilesResult draw_bcd_digit_rows(u32 digit_tiles, u16 *entry_list, S20364C0 *menu) {
    BcdTilesResult result = {0};
    u32 tile_count = 0;
    u32 row = 0;

    do {
        u32 index = menu->ScrollTop + menu->Unk_20;
        u32 entry = entry_list[index];
        u32 bcd = 0;
        bool digit_shown = false;
        s32 shift;

        if (entry != BCD_EMPTY_ENTRY) {
            u32 number = byte_802B5FC[entry * BCD_TABLE_ENTRY_STRIDE + row];

            bcd = bcd_convert_memory_bcdConvert(number, 0, 0).packed_digits;
        }

        /* Most significant digit first; leading zeros are blank, the ones digit always shows. */
        for (shift = BCD_TOP_DIGIT_SHIFT; shift >= 0; shift -= BCD_DIGIT_BITS) {
            u32 tile = (bcd >> shift) & BCD_DIGIT_MASK;

            if (tile == 0 && !digit_shown && shift != 0) {
                tile = BCD_BLANK_TILE;
            } else {
                digit_shown = true;
            }

            result.last_dest = BCD_DIGIT_VRAM + tile_count * BCD_TILE_BYTES;
            result.last_copy = queue_gfx_transfer_QueueWordAlignedGFXTransfer(
                digit_tiles + tile * BCD_TILE_BYTES, result.last_dest, BCD_TILE_BYTES, BCD_GFX_COPY_TYPE);
            tile_count++;
        }
        row++;
    } while (row < BCD_NUMBER_ROWS);

    result.rows = row;
    return result;
}

/* Draw the selected entry's numbers. Returns the number of rows drawn. */
u32 queue_bcd_digit_tiles(u32 digit_tiles, u16 *entry_list, S20364C0 *menu) {
    return draw_bcd_digit_rows(digit_tiles, entry_list, menu).rows;
}

/* queueBcdDigitTiles(r0 = digit tile graphics, r1 = entry list, r5 = menu state) */
Next queueBcdDigitTiles(void) {
    u32 saved_r4 = R4; /* the original restores r4 */
    BcdTilesResult result = draw_bcd_digit_rows(R0, G(u16, R1), G(S20364C0, R5));
    R2 = BCD_TILE_BYTES;
    R3 = result.last_copy.r3;
    R4 = saved_r4;
    SET_FLAGS_CMP(result.rows, BCD_NUMBER_ROWS);
    RETURN_TO_CALLER();
}

/* ── sprite_initSequentialIndices ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

#define SEQ_ROWS        5
#define SEQ_COLS        10    /* entries per half-row */
#define SEQ_HALVES      2     /* left and right block */
#define SEQ_FIRST_ENTRY 0x40  /* offset of the first entry in the tilemap buffer */
#define SEQ_HALF_GAP    0xA   /* unwritten bytes after each half-row */
#define SEQ_TILES_BYTES 0xC80 /* 100 tiles of 0x20 bytes, one per entry */

/* Blank the tile graphics, then point two side-by-side 10x5 blocks of the tilemap
 * at consecutive tile numbers. The numbers alternate left/right along each row. */
void init_sequential_indices(SequentialTilemap *tilemap, u32 first_tile, u32 tile_gfx) {
    /* The shared signature passes the buffer address as a number, so it is converted here. */
    SequentialTilemap *map = tilemap;
    u32 tile = first_tile;

    call_ZeroFillByEightWords(tile_gfx, SEQ_TILES_BYTES);

    for (s32 row = 0; row < SEQ_ROWS; row++) {
        SequentialHalfRow *left = &map->rows[row][0];
        SequentialHalfRow *right = &map->rows[row][1];

        for (s32 col = 0; col < SEQ_COLS; col++) {
            left->entries[col] = tile++;
            right->entries[col] = tile++;
        }
    }
}

/* sprite_initSequentialIndices(r0 = tilemap buffer, r1 = first tile number, r2 = tile graphics) */
Next sprite_initSequentialIndices(void) {
    init_sequential_indices(G(SequentialTilemap, R0), R1, R2);
    RETURN_TO_CALLER();
}

/* ── tilemap_writeTileBlock4x3_802B51C ── */
enum {
    TILE_BLOCK_FIRST_ENTRY = (0xA + 0x1A4) / 2, /* first entry of the block within the buffer */
    TILE_BLOCK_ROWS = 3,
    TILE_BLOCK_COLUMNS = 4,
    TILEMAP_ROW_ENTRIES = 0x3C / 2 /* entries between rows */
};

/* Draw a 4x3 block of consecutive tile entries into the tilemap buffer,
 * starting with `tile` and counting up left to right, top to bottom.
 * The bottom row sits one column to the left of the two above it. */
void write_tile_block(u16 *tilemap, u32 tile) {
    u16 *rowEntries = &tilemap[TILE_BLOCK_FIRST_ENTRY];

    for (s32 row = 0; row < TILE_BLOCK_ROWS; row++) {
        for (s32 column = 0; column < TILE_BLOCK_COLUMNS; column++) {
            rowEntries[column] = tile;
            tile++;
        }

        rowEntries += TILEMAP_ROW_ENTRIES;
        if (row == 1) {
            rowEntries--; /* shift the bottom row left by one entry */
        }
    }
}

/* tilemap_writeTileBlock4x3_802B51C(r0 = tilemap buffer, r1 = first tile entry) */
Next tilemap_writeTileBlock4x3_802B51C(void) {
    write_tile_block(G(u16, R0), R1);
    RETURN_TO_CALLER();
}

/* ── submenu_cancelEntryOnB ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void subtract_lookup_value(u32 slot, S20364C0 *object);
/* generated wrapper: battle_subtractLookupValue calls its typed function subtract_lookup_value directly (C values, no guest registers) */
static inline void call_battle_subtractLookupValue_submenu_cancelEntryOnB(u32 slot, S20364C0 *object) {
    subtract_lookup_value(slot, object);
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderChipSelectNames_result_submenu_cancelEntryOnB;
/* register form: generated wrapper: battle_renderChipSelectNames has no typed C interface yet */
static inline call_battle_renderChipSelectNames_result_submenu_cancelEntryOnB
call_battle_renderChipSelectNames_submenu_cancelEntryOnB(u32 r0, u32 r1, S20364C0 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderChipSelectNames);
    return (call_battle_renderChipSelectNames_result_submenu_cancelEntryOnB){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
} call_queueBcdDigitTiles_result_submenu_cancelEntryOnB;
/* register form: generated wrapper: queueBcdDigitTiles has no typed C interface yet */
static inline call_queueBcdDigitTiles_result_submenu_cancelEntryOnB call_queueBcdDigitTiles_submenu_cancelEntryOnB(
    u32 r0, u32 r1, S20364C0 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(queueBcdDigitTiles);
    return (call_queueBcdDigitTiles_result_submenu_cancelEntryOnB){R1, R2, R3, R4, R5, R6, R7};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_cancelEntryOnB(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* B button bit in the joypad's held-keys halfword. */
#define CANCEL_KEY_B 2

/* The two entry slots in the submenu state (r5); 0xFF marks an empty slot. */
#define SUBMENU_ENTRY_0  0x10
#define SUBMENU_ENTRY_1  0x11
#define SUBMENU_NO_ENTRY 0xFF

/* On B, cancel the most recently filled entry slot of the submenu:
 * undo its value, empty the slot, redraw the names and digits, and play the exit sound.
 * Does nothing if B isn't held or both slots are already empty. */
void cancel_submenu_entry(S20364C0 *menu) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 slot;
    call_queueBcdDigitTiles_result_submenu_cancelEntryOnB digits;

    if (!(joypad->LowSensitivityHeld & CANCEL_KEY_B)) {
        return;
    }

    /* The second slot is cancelled first, then the first. */
    slot = SUBMENU_ENTRY_1;
    if (LD8((uintptr_t)menu + slot) == SUBMENU_NO_ENTRY) {
        slot = SUBMENU_ENTRY_0;
        if (LD8((uintptr_t)menu + slot) == SUBMENU_NO_ENTRY) {
            return;
        }
    }

    call_battle_subtractLookupValue_submenu_cancelEntryOnB(LD8((uintptr_t)menu + slot), menu);
    ST8((uintptr_t)menu + slot, SUBMENU_NO_ENTRY);

    call_battle_renderChipSelectNames_submenu_cancelEntryOnB(A_unk_2031000, A_decomp_2032000, menu);
    digits = call_queueBcdDigitTiles_submenu_cancelEntryOnB(A_unk_2030E60, A_unk_2031000, menu);

    /* PlaySoundEffect also takes r2, as left by the digit queueing. */
    call_PlaySoundEffect_submenu_cancelEntryOnB(SOUND_EXIT_SUBMENU, digits.r2);
}

/* submenu_cancelEntryOnB(r5 = submenu state, r10 = toolkit) */
Next submenu_cancelEntryOnB(void) {
    cancel_submenu_entry(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_subtractLookupValue ── */
/* Each 8-byte record of byte_802B5FC is four u16 entries. The amount is the
 * record's halfword at byte +4, which is entry 2 of the record. */
enum {
    LOOKUP_RECORD_HALFWORDS = 4,
    LOOKUP_AMOUNT_HALFWORD = 2,
};

/* Subtract a table amount from the object's value byte (wraps at 8 bits).
 * `slot` picks a halfword ID in unk_2031000; that ID picks a record in
 * byte_802B5FC, whose amount entry is the value subtracted. */
void subtract_lookup_value(u32 slot, S20364C0 *object) {
    u32 record_id = unk_2031000[slot];
    u32 amount = byte_802B5FC[record_id * LOOKUP_RECORD_HALFWORDS + LOOKUP_AMOUNT_HALFWORD];
    u32 value = object->JumpOffset12;

    object->JumpOffset12 = value - amount;
}

/* battle_subtractLookupValue(r0 = slot, r5 = object) */
Next battle_subtractLookupValue(void) {
    subtract_lookup_value(R0, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sound_playSfx66 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Play sound effect 0x66 (SOUND_UNK_66). The original is a plain call to
 * PlaySoundEffect, and the caller's sound parameter passes through unchanged. */
void play_sound_effect_66(u32 sound_param) {
    play_sound_effect(SOUND_UNK_66, sound_param);
}

/* sound_playSfx66(r2 = argument) -> r3..r7, r10 as left by PlaySoundEffect */
Next sound_playSfx66(void) {
    play_sound_effect_66(R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_runEText2030860Script_802B5DC ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

/* Run text script `script_idx` from the given text script archive in the chatbox. */
void show_chatbox_script(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

/* chatbox_runEText2030860Script_802B5DC(r0 = script index): tail of the chatbox script launcher,
 * running a script of the eTextScript2030860 archive. */
Next chatbox_runEText2030860Script_802B5DC(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    show_chatbox_script(G(u16, A_eTextScript2030860), R0);
    R4 = sr4;
    R5 = sr5;
    R6 = sr6;
    R7 = sr7;
    RETURN_TO_CALLER();
}

/* ── RunTextScriptBattleRunDialog ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

/* Run one script from the battle "Run" dialog text archive in the chatbox. */
void run_battle_run_dialog_script(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

/* RunTextScriptBattleRunDialog(r0 = script index) */
Next RunTextScriptBattleRunDialog(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_battle_run_dialog_script(G(u16, A_TextScriptBattleRunDialog), R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_802B6ECEnterWithR6Set_802B6EC ── */
/*
 * sub_802B6ECEnterWithR6Set_802B6EC: Proposed name: battleObject_initOnceThenWaitStep_802B6EC. Sets a first-frame flag and enters the
 * shared step body, so setup runs once and later frames only wait.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802B6EC-0802B6F2 THUMB, bn6f asm03_0.s:11911). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs nz c v
 * r0 r1 r2 r3 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802B6EC_typed) */
static Next L_sub_802B6ECEnterWithR6Set_802B6EC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0802B6EC: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0802B6EE: mov r6, #1 */
    r6 = 1;
    /* 0802B6F0: b loc_802B6F6 */
    TAIL(loc_802B6F6);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_802B6EC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_802B6ECEnterWithR6Set_802B6EC);
    LR = return_address;
    return R0;
}

/*
 * sub_802B6ECEnterWithR6Set_802B6EC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r5 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_802B6ECEnterWithR6Set_802B6EC(void) {
    R0 = sub_802B6EC_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── submenu_storeHalfwordListRecord ── */
/* Halfword list record at word_2036660: a header (one halfword and two bytes), the index of the
 * last list entry, and a copy of a 0xFFFF-terminated halfword list. */

/* layout as this function uses it; the byte at 0x07 is the header struct's own member */
typedef struct {
    u8 pad_00[4];
    u16 HeaderHalfword;
    u8 HeaderByte6;
    u8 pad_07[1];
    u8 LastIndex;
    u8 pad_09[11];
    u16 List[];
} HalfwordListRecord;

void zero_fill_by_word(u32 dest, u32 size);

enum {
    RECORD_SIZE = 0x20,
    INDEX_BEFORE_FIRST_ENTRY = 0xFF, /* stored as a byte, so the first entry gets index 0 */
    ENTRY_TAG_BITS = 0x1C << 9       /* set on every entry when tagging is requested */
};

#define LIST_TERMINATOR 0xFFFFFFFFu /* a sign-extended 0xFFFF entry */

/* Shared body. A non-zero tag_entries sets the tag bits on every entry.
 * The list is copied up to and including the first entry that reads as the terminator after tagging.
 * list_addr is the game address of list; the result reports where the list ended. */
HalfwordListResult store_halfword_list_record(u32 header_halfword, u32 header_byte6, u32 header_byte7, const s16 *list,
                                              u32 list_addr, u32 tag_entries) {
    HalfwordListRecord *record = (HalfwordListRecord *)&word_2036660;
    u32 tag_bits = 0;
    u32 last_index = INDEX_BEFORE_FIRST_ENTRY;
    u16 *dest = record->List;
    u32 value;
    HalfwordListResult res;

    /* Clear the whole record. */
    zero_fill_by_word(A_word_2036660, RECORD_SIZE);

    if (tag_entries != 0) {
        tag_bits = ENTRY_TAG_BITS;
    }

    /* Fill in the record header. */
    record->HeaderHalfword = header_halfword;
    record->HeaderByte6 = header_byte6;
    word_2036660.unk_07 = header_byte7;

    /* Copy the list, tagging each entry, until the terminator has been written. */
    do {
        last_index++;
        value = *list | tag_bits;
        *dest = value;
        list++;
        list_addr += sizeof(*list);
        dest++;
    } while (value != LIST_TERMINATOR);

    record->LastIndex = last_index;

    res.last_value = value;
    res.list_end = list_addr;
    return res;
}

/* Entry at submenu_storeHalfwordListRecord: the entries are stored untagged. */
Next submenu_storeHalfwordListRecord(void) {
    HalfwordListResult res = store_halfword_list_record(R0, R1, R2, G(const s16, R3), R3, 0);
    R3 = res.list_end;
    RETURN_TO_CALLER();
}

/* Entry at loc_802B6F6: r6 comes from the caller; the shared body's pop is replaced by
 * RETURN_POP_FRAME, which restores r4-r7 from the 20 bytes the caller pushed. */
Next loc_802B6F6(void) {
    HalfwordListResult res = store_halfword_list_record(R0, R1, R2, G(const s16, R3), R3, R6);
    R0 = res.last_value;
    R1 = 0xFFFFFFFFu;
    R2 = 0;
    R3 = res.list_end;
    SET_FLAGS_CMP(R0, R1);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── stateMachine_updateAndDispatch_802B734 ── */
/* Offsets in the state block at word_2036660 */
#define STATE_BLOCK_STATE       0x0 /* u8: byte offset into the handler table (0, 4, 8) */
#define STATE_BLOCK_FRAME_COUNT 0xC /* u32: incremented on every update */

/* register form: the state handlers take the state block's address in r5, which
 * no typed call can pass; the caller's r5 is restored afterwards. They also run
 * below the original's 8-byte {r5, lr} stack frame, and the stack addresses they
 * leave in registers depend on that depth. */
static void call_state_handler_sub_802B734(u32 state, u32 handler, u32 block) {
    u32 caller_r5 = R5;

    R0 = state;
    R1 = handler;
    R5 = block;
    SP -= 8;
    GUEST_CALL_ADDR(handler);
    SP += 8;
    R5 = caller_r5;
}

/* Per-frame update: count the frame, then run the handler for the current state. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_state_machine(u32 entry_r2, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    Rec_word_2036660 *block = &word_2036660;
    u32 frame_count = LD32((uintptr_t)block + STATE_BLOCK_FRAME_COUNT);
    u32 state;
    u32 handler;

    ST32((uintptr_t)block + STATE_BLOCK_FRAME_COUNT, frame_count + 1);

    state = LD8(block + STATE_BLOCK_STATE);
    handler = off_802B750[state / sizeof(*off_802B750)];
    call_state_handler_sub_802B734(state, handler, (uintptr_t)block);
}

/* stateMachine_updateAndDispatch_802B734(): the output registers are whatever the state handler leaves. */
Next stateMachine_updateAndDispatch_802B734(void) {
    update_state_machine(R2, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── stateMachine_setStateWordTo4_802B75C ── */
enum {
    STATE_SECOND_STEP = 4 /* state word value: jump-table offset of the second step */
};

/* Move the state structure to its second step (the whole state word is written) and return 0. */
static u32 set_state_word_to_4(u32 *state_word) {
    *state_word = STATE_SECOND_STEP;
    return 0;
}

/* stateMachine_setStateWordTo4_802B75C(r5 = state structure) -> r0 = 0 */
Next stateMachine_setStateWordTo4_802B75C(void) {
    R0 = set_state_word_to_4(G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── stateMachine_alwaysTrueHandler_802B766 ── */
/* Constant predicate: always answers 1 (true). */
static u32 always_true(void) {
    return 1;
}

/* stateMachine_alwaysTrueHandler_802B766() -> r0 = 1 */
Next stateMachine_alwaysTrueHandler_802B766(void) {
    R0 = always_true();
    RETURN_TO_CALLER();
}

/* ── chip_previewDispatchStep_802B76C ── */
/* register form: the handlers are reached through a code address and take the
 * state block in r5, which this function has to hand back to its caller unchanged.
 * They also run 8 bytes down the stack (the original's push {r5,lr}), because a
 * stack address a handler leaves in r3 is returned to the caller. */
static void call_state_handler(u32 tableOffset, u32 handler, u32 stateBlock) {
    u32 callerR5 = R5;
    R0 = tableOffset;
    R1 = handler;
    R5 = stateBlock;
    SP -= 8;
    GUEST_CALL_ADDR(handler);
    SP += 8;
    R5 = callerR5;
}

/* Run the current step of the state machine kept at word_2036660.
 * Byte 1 of the block is the step, stored as a byte offset into the handler table:
 * fade-out, cross-net wait, chip animation, chip preview and so on.
 * Always returns 0. */
static u32 run_current_step_sub_802B76C(void) {
    u32 stateBlock = A_word_2036660;
    u32 step = LD8(stateBlock + 1);
    u32 handler = off_802B784[step / sizeof(*off_802B784)];

    call_state_handler(step, handler, stateBlock);
    return 0;
}

/* chip_previewDispatchStep_802B76C() -> r0 = 0 */
Next chip_previewDispatchStep_802B76C(void) {
    R0 = run_current_step_sub_802B76C();
    RETURN_TO_CALLER();
}

/* ── battle_subEffectFadeOutDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_8byte_entry_copy(u32 index);
/* generated wrapper: copy_queue8Bytes calls its typed function queue_8byte_entry_copy directly (C values, no guest registers) */
static inline void call_copy_queue8Bytes(u32 index) {
    queue_8byte_entry_copy(index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
u32 screen_fade_active_flag(void);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    FADE_OUT_TYPE = 0x14,          /* screen fade type started by this step */
    FADE_OUT_SPEED = 8,            /* step value of that fade */
    KIND_EFFECT_FLAG_SET = 0x24,   /* follow-up effect kind when the kind flag is set */
    KIND_EFFECT_FLAG_CLEAR = 0x34, /* follow-up effect kind when the kind flag is clear */
    SUBEFFECT_STATE_FADED = 4      /* sub-effect state after the fade out */
};

/* Sub-effect work block, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
    union {
        u8 Step;         /* 0 = fade not started yet */
        u16 StepAndNext; /* cleared together when leaving the state */
    };
    u8 pad_04[3];
    u8 KindFlag; /* picks which kind effect follows the fade */
    u8 pad_08[8];
    u32 Timer;
} SubEffectFadeWork;

/* Start a screen fade on the first frame; once it has finished, fire the
 * follow-up kind effect and move the sub-effect to state 4.
 * Returns the follow-up effect's result; before the effect is fired, only the
 * second member is meaningful (the leftover of the fade start or fade check). */
static KindEffectResult sub_effect_fade_out(SubEffectFadeWork *effect, u32 effect_address, u32 *fade_params,
                                            u32 *dispatch_leftover) {
    if (effect->Step == 0) {
        effect->Step = 1;
        call_copy_queue8Bytes(0);
        /* the fade goes into the first fade slot, at offset 0 */
        ScreenFadeResult started = set_screen_fade(FADE_OUT_TYPE, FADE_OUT_SPEED, *fade_params, effect_address, 0);
        *fade_params = started.fade_params;
        return (KindEffectResult){0, started.slot_offset, 0, 0};
    }

    /* the fade check leaves 0 as its scratch value */
    if (screen_fade_active_flag() != 0) {
        return (KindEffectResult){0, 0, 0, 0};
    }

    u32 kind_flag = effect->KindFlag;
    u32 effect_kind = KIND_EFFECT_FLAG_SET;
    if (kind_flag == 0) {
        effect_kind = KIND_EFFECT_FLAG_CLEAR;
    }

    KindEffectResult dispatched = dispatch_kind_effect(effect_kind, kind_flag, *fade_params, 0, false);
    *dispatch_leftover = 0;

    effect->State = SUBEFFECT_STATE_FADED;
    effect->StepAndNext = 0;
    effect->Timer = 0;
    return dispatched;
}

Next battle_subEffectFadeOutDispatch(void) {
    u32 object = R5, saved6 = R6, saved7 = R7, dispatch_leftover = R4;
    KindEffectResult result = sub_effect_fade_out(G(SubEffectFadeWork, object), object, &R2, &dispatch_leftover);
    R3 = result.r3;
    R4 = dispatch_leftover;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── comm_waitCrossNetReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754(void) {
    return check_cross_net_battle_ready(false).status;
}

/* Offsets into the comm state block that r5 points to. */
#define COMM_STATE      0x01 /* u8: current state */
#define COMM_SUBSTATE   0x02 /* u8: 0 until the partner is ready (cleared as a u16) */
#define COMM_FIELD_0C   0x0C /* u32: reset when leaving this state */
#define COMM_WAIT_TIMER 0x10 /* u32: frames waited since the partner became ready */

#define CROSS_NET_READY       2 /* result of the readiness check */
#define CROSS_NET_WAIT_FRAMES 0x14
#define COMM_NEXT_STATE       8

/* Wait until the cross-net battle is ready, then pause for a short delay
 * before advancing to the next comm state. */
static void wait_cross_net_ready(Rec_wait_cross_net_ready_comm *comm) {
    u32 timer;

    if (comm->unk_02_u8 == 0) {
        if (call_comm_checkCrossNetBattleReady_801E754() != CROSS_NET_READY) {
            return;
        }
        comm->unk_02_u8 = 1;
    }

    timer = comm->unk_10 + 1;
    if ((s32)timer >= CROSS_NET_WAIT_FRAMES) {
        comm->unk_01 = COMM_NEXT_STATE;
        comm->unk_02 = 0;
        comm->unk_0C = 0;
        timer = 0;
    }
    comm->unk_10 = timer;
}

/* comm_waitCrossNetReady(r5 = comm state block); r1/r2 are whatever the readiness check left */
Next comm_waitCrossNetReady(void) {
    wait_cross_net_ready(G(Rec_wait_cross_net_ready_comm, R5));
    RETURN_TO_CALLER();
}

/* ── chipAnimFolderCycle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_copy_for_state(Rec_queue_copy_for_state_object *object);
/* generated wrapper: chip_queueVariantGfxCopy_802B9E4 calls its typed function queue_copy_for_state directly (C values, no guest registers) */
static inline u32 call_sub_802B9E4(Rec_queue_copy_for_state_object *object) {
    queue_copy_for_state(object);
    return (u32)(uintptr_t)object;
}

NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct {
    u32 text_table;
    u32 index;
} call_chip_SelectNameTextTable_8027D10_result;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result call_chip_SelectNameTextTable_8027D10(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result){(u32)(uintptr_t)result.text_table, result.index};
}

typedef struct {
    u32 r2, r8, r9, r10, r11, r12;
} call_renderTextGfx_8045F8C_result_chipAnimFolderCycle;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_chipAnimFolderCycle call_renderTextGfx_8045F8C_chipAnimFolderCycle(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_chipAnimFolderCycle){R2, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_chipAnimFolderCycle;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chipAnimFolderCycle call_PlaySoundEffect_chipAnimFolderCycle(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chipAnimFolderCycle){R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r2, r3, r4, r5, r6;
} call_sub_802B8B0_result;
/* register form: generated wrapper: chip_drawNameGlyphStrip_802B8B0 has no typed C interface yet */
static inline call_sub_802B8B0_result call_sub_802B8B0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_drawNameGlyphStrip_802B8B0);
    return (call_sub_802B8B0_result){R2, R3, R4, R5, R6};
}

enum {
    /* fields of the folder-cycle animation state */
    FOLDER_ANIM_STEP = 0x01,
    FOLDER_ANIM_MARK_START = 0x06, /* index of the first highlighted chip */
    FOLDER_ANIM_MARK_COUNT = 0x07, /* number of highlighted chips */
    FOLDER_ANIM_CHIP_COUNT = 0x08,
    FOLDER_ANIM_TIMER = 0x10,
    FOLDER_ANIM_CHIPS = 0x14, /* u16 per chip: ID in bits 0-8, code above */

    FOLDER_ANIM_STEP_DONE = 0x0C,
    FRAMES_PER_CHIP = 8,
    NAMED_CHIP_LIMIT = 0x160, /* only IDs below this get the second text drawn */
    MARKED_CHIP_SOUND = 0x91
};

/* register form: the callees leave stack addresses in registers that the caller sees (r3),
 * so they must run at the same guest stack depth as in the original. */
/* Every 8 frames, show the next chip of the folder: draw its name (and code),
 * then add its row to the list, highlighting the chips in the marked range.
 * Returns what the original leaves in r1. */
static u32 chip_anim_folder_cycle(Rec_queue_copy_for_state_object *entry_r5) {
    SP -= 4; /* the saved return address */

    u32 anim = call_sub_802B9E4(entry_r5);
    u32 timer = LD32(anim + FOLDER_ANIM_TIMER);
    u32 leftInR1 = FRAMES_PER_CHIP - 1;

    ST32(anim + FOLDER_ANIM_TIMER, timer + 1);
    if ((timer & (FRAMES_PER_CHIP - 1)) == 0) {
        /* the timer is a multiple of 8 here, so timer >> 2 is the byte offset of this chip */
        u32 chip = LD16(anim + FOLDER_ANIM_CHIPS + (timer >> 2));
        u32 tileOffset = 0x48 * timer;

        /* chip name */
        SP -= 32;
        call_chip_SelectNameTextTable_8027D10_result name = call_chip_SelectNameTextTable_8027D10(chip);
        call_renderTextGfx_8045F8C_chipAnimFolderCycle(name.text_table, name.index, A_byte_203C4E0,
                                                       0x6009560 + tileOffset, 9, 1, A_dword_86B7AE0, 0);
        SP += 32;

        /* chip code; soundR2 is whatever is left in r2 for the sound call below */
        u32 soundR2 = chip & 0x1FF;
        SP -= 20;
        if (soundR2 < NAMED_CHIP_LIMIT) {
            soundR2 = call_renderTextGfx_8045F8C_chipAnimFolderCycle(A_TextScript86F0300, chip >> 9,
                                                                     A_chipPreviewNameGlyphBuffers,
                                                                     0x6009760 + tileOffset, 1, 1, A_dword_86B7AE0, 0)
                          .r2;
        }
        SP += 20;

        /* pick the row's tile attributes: marked chips get their own look and a sound */
        u32 tile = 0xD0AB;
        s32 index = (s32)(LD32(anim + FOLDER_ANIM_TIMER) >> 3);
        s32 markStart = LD8(anim + FOLDER_ANIM_MARK_START);
        if (index >= markStart && index - markStart < (s32)LD8(anim + FOLDER_ANIM_MARK_COUNT)) {
            call_PlaySoundEffect_chipAnimFolderCycle(MARKED_CHIP_SOUND, soundR2);
            tile = 0xA0AB;
        }

        call_sub_802B8B0(tile + 0x12 * (timer >> 3), LD32(anim + FOLDER_ANIM_TIMER) >> 3);

        /* after the last chip, move on to the next step of the animation */
        s32 nextIndex = (s32)((LD32(anim + FOLDER_ANIM_TIMER) >> 3) + 1);
        u32 chipCount = LD8(anim + FOLDER_ANIM_CHIP_COUNT);
        if (nextIndex >= (s32)chipCount) {
            ST8(anim + FOLDER_ANIM_STEP, FOLDER_ANIM_STEP_DONE);
            ST32(anim + FOLDER_ANIM_TIMER, 0);
        }
        leftInR1 = chipCount;
    }

    SP += 4;
    return leftInR1;
}

/* chipAnimFolderCycle(r5 = animation state); r4-r7 come back as they went in */
Next chipAnimFolderCycle(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    R1 = chip_anim_folder_cycle(G(Rec_queue_copy_for_state_object, r5));
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── chip_drawNameGlyphStrip_802B8B0 ── */
u32 bg2_scroll_x_tile(void);
void copy_bg_tiles_if_requested(u32 j, u32 i, u32 tile_block, u16 *tile_ids, u32 j_size, u32 i_size);

enum {
    STRIP_WIDTH = 9, /* tiles per row of the strip */
    STRIP_HEIGHT = 2,
    STRIP_TILE_BLOCK = 3, /* tile_block argument of the background tile copy */
    STRIP_FIRST_LINE = 5, /* tile line of slot 0 */
    STRIP_LINES_PER_SLOT = 3,
    STRIP_FRAME_SIZE = 0x30 /* stack frame: 0xC bytes of saved values + the 0x24-byte tile buffer */
};

/* layout as this function uses it: the tile numbers of the strip, row by row */
typedef struct {
    u16 tile[STRIP_HEIGHT][STRIP_WIDTH];
} NameGlyphStrip;

/* Draw a 9x2 strip of chip name glyph tiles on BG2. Tile numbers run down each column then across,
 * starting at first_tile. The strip goes at the current BG2 scroll column, on the tile line of its slot.
 * `strip_address` is the game address of the `strip` buffer, as the tile copy takes it. */
static void draw_tile_strip(u32 first_tile, u32 slot, NameGlyphStrip *strip, u16 *strip_address) {
    u32 tile = first_tile;

    for (u32 column = 0; column < STRIP_WIDTH; column++) {
        strip->tile[0][column] = tile;
        tile++;
        strip->tile[1][column] = tile;
        tile++;
    }

    u32 line = slot * STRIP_LINES_PER_SLOT + STRIP_FIRST_LINE;
    u32 column = bg2_scroll_x_tile();
    copy_bg_tiles_if_requested(column, line, STRIP_TILE_BLOCK, strip_address, STRIP_WIDTH, STRIP_HEIGHT);
}

/* chip_drawNameGlyphStrip_802B8B0(r0 = first tile, r1 = slot); r2, r3, r6 are left as the tile copy leaves them */
/* register form: the tile buffer lives on the guest stack and its address is passed to the tile copy;
 * r2/r3 hold the copy's arguments going into it, and r4/r5 must be restored after it */
Next chip_drawNameGlyphStrip_802B8B0(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R3 = SP -= STRIP_FRAME_SIZE;
    R2 = STRIP_TILE_BLOCK;
    draw_tile_strip(R0, R1, G(NameGlyphStrip, SP), G(u16, SP));
    SP += STRIP_FRAME_SIZE;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chip_previewPlaySoundAfterDelay_802B8E0 ── */
void queue_copy_for_state(Rec_queue_copy_for_state_object *object);
u32 bg2_scroll_x_tile(void);
PreviewFillResult sound_preview_play_if_ready(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* layout as this function uses it: the object of one chip preview step */
typedef struct {
    u8 unk_00;
    u8 State;
    u16 Substate;
    u8 pad_04[2];
    u8 TopCell;
    u8 RowCount;
    u8 pad_08[8];
    s32 Timer;
} ChipPreviewStepObject;

enum {
    PREVIEW_WAIT_FRAMES = 0x18,
    STATE_AFTER_PREVIEW_SOUND = 0x10,
    TILES_PER_CELL = 3,
    PREVIEW_TOP_TILE = 5,
    PREVIEW_BACKGROUND = 3,
    PREVIEW_TILE = 0,
    PREVIEW_WIDTH_TILES = 9
};

/* Values left behind for the caller: the preview's Y edge, background and tile */
typedef struct {
    u32 background;
    u32 tile;
} PreviewWaitResult;

/* Run the per-frame graphics copy and count frames. Once the wait is over, call the preview
 * sound hook with a rectangle derived from the object's cells, then move the object to its
 * next state with substate and timer reset. While still waiting, the incoming values are
 * returned unchanged. */
static PreviewWaitResult update_and_wait(ChipPreviewStepObject *object, u32 background, u32 tile) {
    PreviewWaitResult result = {background, tile};

    queue_copy_for_state((Rec_queue_copy_for_state_object *)object);

    if (++object->Timer < PREVIEW_WAIT_FRAMES) {
        return result;
    }

    u32 top = object->TopCell * TILES_PER_CELL + PREVIEW_TOP_TILE;
    u32 height = object->RowCount * TILES_PER_CELL - 1;
    u32 scroll_x_tile = bg2_scroll_x_tile();
    PreviewFillResult fill =
        sound_preview_play_if_ready(scroll_x_tile, top, PREVIEW_BACKGROUND, PREVIEW_TILE, PREVIEW_WIDTH_TILES, height);

    object->State = STATE_AFTER_PREVIEW_SOUND;
    object->Substate = 0;
    object->Timer = 0;

    /* the hook leaves the bottom edge if it drew the rectangle (the right edge then differs
     * from the width), else the top */
    result.background = fill.background;
    result.tile = PREVIEW_TILE;
    return result;
}

Next chip_previewPlaySoundAfterDelay_802B8E0(void) {
    u32 saved_r4 = R4, object = R5;
    PreviewWaitResult result = update_and_wait(G(ChipPreviewStepObject, object), R2, R3);
    R2 = result.background;
    R3 = result.tile;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── chip_previewShowSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6;
} call_sub_802B9E4_result_chip_previewShowSelectedChip;
/* register form: generated wrapper: chip_queueVariantGfxCopy_802B9E4 has no typed C interface yet */
static inline call_sub_802B9E4_result_chip_previewShowSelectedChip call_sub_802B9E4_chip_previewShowSelectedChip(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(chip_queueVariantGfxCopy_802B9E4);
    return (call_sub_802B9E4_result_chip_previewShowSelectedChip){R1, R2, R3, R4, R5, R6};
}

typedef struct {
    u32 r3, r4, r5, r6;
} call_sub_802B8B0_result_chip_previewShowSelectedChip;
/* register form: generated wrapper: chip_drawNameGlyphStrip_802B8B0 has no typed C interface yet */
static inline call_sub_802B8B0_result_chip_previewShowSelectedChip call_sub_802B8B0_chip_previewShowSelectedChip(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_drawNameGlyphStrip_802B8B0);
    return (call_sub_802B8B0_result_chip_previewShowSelectedChip){R3, R4, R5, R6};
}

NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct {
    u32 text_table;
    u32 index;
} call_chip_SelectNameTextTable_8027D10_result_chip_previewShowSelectedChip;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result_chip_previewShowSelectedChip
call_chip_SelectNameTextTable_8027D10_chip_previewShowSelectedChip(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result_chip_previewShowSelectedChip){
        (u32)(uintptr_t)result.text_table, result.index};
}

typedef struct {
    u32 r1, r2, r3, r8, r9, r10, r11, r12;
} call_renderTextGfx_8045F8C_result_chip_previewShowSelectedChip;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_chip_previewShowSelectedChip
call_renderTextGfx_8045F8C_chip_previewShowSelectedChip(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                                        u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_chip_previewShowSelectedChip){R1, R2, R3, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
    bool z, n, c, v;
} call_PlaySoundEffect_result_chip_previewShowSelectedChip;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chip_previewShowSelectedChip
call_PlaySoundEffect_chip_previewShowSelectedChip(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chip_previewShowSelectedChip){
        R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1;
} call_sub_801E780_result;
/* register form: generated wrapper: object_readStateSetMarker_801E780 has no typed C interface yet */
static inline call_sub_801E780_result call_sub_801E780(void) {
    GUEST_CALL(object_readStateSetMarker_801E780);
    return (call_sub_801E780_result){R1};
}

u32 bg2_scroll_x_tile(void);
/* generated wrapper: get_bg2ScrollXTile calls its typed function bg2_scroll_x_tile directly (C values, no guest registers) */
static inline u32 call_get_bg2ScrollXTile(void) {
    return bg2_scroll_x_tile();
}

typedef struct {
    u32 r1, r2, r4, r6;
} call_sound_previewPlayIfReady_result;
/* register form: generated wrapper: sound_previewPlayIfReady has no typed C interface yet */
static inline call_sound_previewPlayIfReady_result call_sound_previewPlayIfReady(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                                 u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sound_previewPlayIfReady);
    return (call_sound_previewPlayIfReady_result){R1, R2, R4, R6};
}

/* Chip preview work struct (pointed to by r5). */
#define PREVIEW_STATE    0x01 /* u8: state of the preview */
#define PREVIEW_SUBSTATE 0x02 /* u16: cleared on a state change */
#define PREVIEW_CHIP_ID  0x04 /* u16: chip being shown */
#define PREVIEW_SLOT     0x06 /* u8: which preview slot it is drawn in */
#define PREVIEW_TIMER    0x10 /* s32: frames since the preview started */

#define PREVIEW_SHOW_FRAME   0x10 /* frame on which the chip name appears */
#define PREVIEW_END_FRAME    0x60 /* frame on which the preview is over */
#define PREVIEW_STATE_DONE   0x14
#define SOUND_CHIP_SHOWN     0x92
#define NAME_TILES_VRAM      0x6009560
#define NAME_TILES_SLOT_SIZE (0x48 * 8)

/* Registers the function must leave behind where it differs from what the last call left. */
typedef struct {
    u32 r4, r6, r7;
} PreviewRegs;

/* Advance the chip preview by one frame: on frame 0x10 draw the selected chip's name and
 * play a sound; from frame 0x60 on, finish the preview. r7 is passed in to be preserved. */
static PreviewRegs show_selected_chip(Rec_queue_copy_for_state_object *preview, u32 r7) {
    call_sub_802B9E4_result_chip_previewShowSelectedChip updated =
        call_sub_802B9E4_chip_previewShowSelectedChip((uintptr_t)preview);
    PreviewRegs regs = {updated.r4, updated.r6, r7};

    u32 timer = preview->unk_10 + 1;
    preview->unk_10 = timer;

    if ((s32)timer >= PREVIEW_END_FRAME) {
        preview->unk_01 = PREVIEW_STATE_DONE;
        preview->unk_02 = 0;
        call_sub_801E780();

        u32 scrollTile = call_get_bg2ScrollXTile();
        call_sound_previewPlayIfReady_result played = call_sound_previewPlayIfReady(scrollTile, 5, 3, 0, 9, 0xE);
        regs.r4 = played.r4;
        regs.r6 = played.r6;
    } else if (timer == PREVIEW_SHOW_FRAME) {
        u32 slot = preview->unk_06;
        call_sub_802B8B0_chip_previewShowSelectedChip(0xA0AB + 0x12 * slot, slot);

        /* Render the chip's name into this slot's tiles. */
        call_chip_SelectNameTextTable_8027D10_result_chip_previewShowSelectedChip name =
            call_chip_SelectNameTextTable_8027D10_chip_previewShowSelectedChip(preview->unk_04);
        u32 dest = NAME_TILES_VRAM + NAME_TILES_SLOT_SIZE * preview->unk_06;
        call_renderTextGfx_8045F8C_result_chip_previewShowSelectedChip rendered =
            call_renderTextGfx_8045F8C_chip_previewShowSelectedChip(name.text_table, name.index, A_byte_203C4E0, dest,
                                                                    9, 1, A_dword_86B7AE0, 0);

        call_PlaySoundEffect_chip_previewShowSelectedChip(SOUND_CHIP_SHOWN, rendered.r2);
    }

    return regs;
}

/* chip_previewShowSelectedChip(r5 = preview work struct) */
Next chip_previewShowSelectedChip(void) {
    PreviewRegs regs = show_selected_chip(G(Rec_queue_copy_for_state_object, R5), R7);
    R4 = regs.r4;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── comm_waitCrossNetReadyFallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_comm_waitCrossNetReadyFallback(void) {
    return check_cross_net_battle_ready(false).status;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_comm_waitCrossNetReadyFallback(u32 fade_index, u32 timer,
                                                                     ScreenFadeResult *fade) {
    *fade = set_screen_fade(fade_index, timer, 0, 0, 0);
}

/* Fields of the state block that r5 points to */
enum {
    COMM_STATE_STEP = 1, /* u8: current step of the comm sequence */
    COMM_STATE_TIMER = 2 /* u16: cleared when the step changes */
};

enum { COMM_STEP_AFTER_FALLBACK = 0x18, FALLBACK_FADE_TYPE = 0x10, FALLBACK_FADE_SPEED = 8 };

/* Check whether the CrossNet battle is ready. When the check returns 0,
 * advance to step 0x18, reset the timer and start a screen fade. */
static void wait_crossnet_ready_fallback(Rec_wait_crossnet_ready_fallback_state *state, ScreenFadeResult *fade) {
    if (call_comm_checkCrossNetBattleReady_801E754_comm_waitCrossNetReadyFallback() != 0) {
        return;
    }

    state->unk_01 = COMM_STEP_AFTER_FALLBACK;
    state->unk_02 = 0;
    call_SetScreenFade_comm_waitCrossNetReadyFallback(FALLBACK_FADE_TYPE, FALLBACK_FADE_SPEED, fade);
}

/* comm_waitCrossNetReadyFallback(r5 = comm state block) */
Next comm_waitCrossNetReadyFallback(void) {
    ScreenFadeResult fade = FADE_NOT_CALLED;
    wait_crossnet_ready_fallback(G(Rec_wait_crossnet_ready_fallback_state, R5), &fade);
    R3 = (R3 & ~fade.done_mask) | fade.slot_offset;
    R2 = (R2 & ~fade.done_mask) | fade.fade_params;
    RETURN_TO_CALLER();
}

/* ── chip_previewWaitForFadeEnd_802B9D4 ── */
u32 screen_fade_active_flag(void);

enum {
    /* Value written to the caller's state word once the fade is over.
     * Presumably the next step of the caller's state machine. */
    STATE_AFTER_FADE = 8
};

/* Wait for the screen fade: once no fade is running, advance the caller's
 * state word. While a fade is still active, nothing is changed. */
static void advance_state_after_fade(u32 *state_word) {
    if (!screen_fade_active_flag()) {
        *state_word = STATE_AFTER_FADE;
    }
}

Next chip_previewWaitForFadeEnd_802B9D4(void) {
    advance_state_after_fade(G(u32, R5));
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── chip_queueVariantGfxCopy_802B9E4 ── */
enum {
    COPY_BLOCK_MASK = 3,    /* low bits of the state word: any set means no copy */
    COPY_VARIANT_SHIFT = 4, /* position of the variant in the state word */
    COPY_VARIANT_MASK = 3,
    COPY_VARIANT_REMAPPED = 3,  /* this variant has no entry of its own */
    COPY_VARIANT_SUBSTITUTE = 1 /* entry used in its place */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_8byte_entry_copy(u32 index);
/* generated wrapper: copy_queue8Bytes calls its typed function queue_8byte_entry_copy directly (C values, no guest registers) */
static inline void call_copy_queue8Bytes_sub_802B9E4(u32 index) {
    queue_8byte_entry_copy(index);
}

/* Unless either of the low two bits of the word at +0xC is set, queue the 8-byte
 * copy selected by bits 4-5 of that word (selection 3 uses the same entry as 1). */
void queue_copy_for_state(Rec_queue_copy_for_state_object *object) {
    u32 state = object->unk_0C;

    if ((state & COPY_BLOCK_MASK) != 0) {
        return;
    }

    u32 variant = (state >> COPY_VARIANT_SHIFT) & COPY_VARIANT_MASK;
    if (variant == COPY_VARIANT_REMAPPED) {
        variant = COPY_VARIANT_SUBSTITUTE;
    }

    call_copy_queue8Bytes_sub_802B9E4(variant);
}

/* chip_queueVariantGfxCopy_802B9E4(r5 = object); r0 and r1 are preserved */
Next chip_queueVariantGfxCopy_802B9E4(void) {
    u32 saved_r0 = R0;
    u32 saved_r1 = R1;
    queue_copy_for_state(G(Rec_queue_copy_for_state_object, R5));
    R0 = saved_r0;
    R1 = saved_r1;
    RETURN_TO_CALLER();
}

/* ── copy_queue8Bytes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_copy_queue8Bytes(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Size of one entry in the ROM table byte_802BA48, in bytes. */
enum { TABLE_ENTRY_BYTES = 8 };

/* Number of bytes queued for each transfer into the buffer. */
enum { COPY_TRANSFER_BYTES = 8 };

/* Queue the transfer of one 8-byte entry of byte_802BA48 into the buffer at unk_3001AA0. */
void queue_8byte_entry_copy(u32 index) {
    u32 source = A_byte_802BA48 + index * TABLE_ENTRY_BYTES;
    call_QueueEightWordAlignedGFXTransfer_copy_queue8Bytes(source, A_unk_3001AA0, COPY_TRANSFER_BYTES);
}

/* copy_queue8Bytes(r0 = entry index); r1-r3 are preserved, r4-r6 are left as the queue call sets them */
Next copy_queue8Bytes(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    queue_8byte_entry_copy(R0);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── get_bg2ScrollXTile ── */
/* The tile column just past the one BG2's horizontal scroll is in:
 * scroll position in pixels / 8 (the tile width), plus one. */
u32 bg2_scroll_x_tile(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 scroll_x = render_info->BG2ScrollX;

    return (scroll_x >> 3) + 1;
}

/* get_bg2ScrollXTile(r10 = toolkit) -> r0 */
Next get_bg2ScrollXTile(void) {
    R0 = bg2_scroll_x_tile();
    RETURN_TO_CALLER();
}

/* ── bg_copyTilesIfRequested ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r7;
} call_CopyBackgroundTiles_result_bg_copyTilesIfRequested;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_copyTilesIfRequested call_CopyBackgroundTiles_bg_copyTilesIfRequested(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_copyTilesIfRequested){R2, R3, R7};
}

/* Copy a block of background tiles, but only if the request byte is set.
 * The arguments are passed unchanged to CopyBackgroundTiles, which also
 * leaves its own results in r2/r3. */
void copy_bg_tiles_if_requested(u32 j, u32 i, u32 tile_block, u16 *tile_ids, u32 j_size, u32 i_size) {
    if (byte_2036667 != 0) {
        call_CopyBackgroundTiles_bg_copyTilesIfRequested(j, i, tile_block, (u32)(uintptr_t)tile_ids, j_size, i_size);
    }
}

/* bg_copyTilesIfRequested(r0 = j, r1 = i, r2 = tile block, r3 = tile ids,
 *                         r4 = j size, r5 = i size) */
Next bg_copyTilesIfRequested(void) {
    copy_bg_tiles_if_requested(R0, R1, R2, G(u16, R3), R4, R5);
    RETURN_TO_CALLER();
}

/* ── sound_previewPlayIfReady ── */
/* Prototype of the background-rectangle fill behind call_sub_3005EBA. */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* What the preview hook hands back to its caller. */

/* Fill the preview's background rectangle, but only once the preview-ready flag is set. */
PreviewFillResult sound_preview_play_if_ready(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    PreviewFillResult result = {background, width};

    if (word_2036660.unk_07 != 0) {
        result.right = width + x;
        result.background = fill_background_rect(x, y, background, tile, width, height);
    }
    return result;
}

Next sound_previewPlayIfReady(void) {
    PreviewFillResult result = sound_preview_play_if_ready(R0, R1, R2, R3, R4, R5);
    R2 = result.background;
    R4 = result.right;
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelect_802BD60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2;
} call_battle_getStateTableEntryPtr_802C8EA_result;
/* register form: generated wrapper: battle_getStateTableEntryPtr_802C8EA has no typed C interface yet */
static inline call_battle_getStateTableEntryPtr_802C8EA_result call_battle_getStateTableEntryPtr_802C8EA(void) {
    GUEST_CALL(battle_getStateTableEntryPtr_802C8EA);
    return (call_battle_getStateTableEntryPtr_802C8EA_result){R0, R2};
}

typedef struct {
    u32 r2, r3, r4, r6, r7;
} call_CopyBackgroundTiles_result_battle_initChipSelect_802BD60;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_initChipSelect_802BD60
call_CopyBackgroundTiles_battle_initChipSelect_802BD60(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_initChipSelect_802BD60){R2, R3, R4, R6, R7};
}

typedef struct {
    u32 r1, r2, r3, r4;
    S20364C0 *r5;
    u32 r6, r7;
    bool c, v;
} call_battle_chipSelect_handleUpDownInput_802C460_result;
/* register form: generated wrapper: battle_chipSelect_handleUpDownInput_802C460 has no typed C interface yet */
static inline call_battle_chipSelect_handleUpDownInput_802C460_result call_battle_chipSelect_handleUpDownInput_802C460(
    u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_chipSelect_handleUpDownInput_802C460);
    return (call_battle_chipSelect_handleUpDownInput_802C460_result){
        R1, R2, R3, R4, G(S20364C0, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* eS20364C0: the chip select (Custom screen) state */
#define oChipSelect_Phase        0x00 /* byte offset into the phase handler table */
#define oChipSelect_Active       0x05
#define oChipSelect_ScrollColumn 0x06 /* signed tile column of the window */
#define oChipSelect_PrevColumn   0x07
#define oChipSelect_TableEntry   0x18

/* Run the handler for the current chip select phase (it expects the state in r5). */
static void run_chip_select_phase(
    u32 phase, u32 handler,
    u32 chip_select) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    R5 = chip_select;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame chip select update: run the current phase, redraw the window and
 * handle up/down input. Returns the active flag. */
/* register form: the callees must run at the original's stack depth, because a
 * stack address is left behind in r6 and is visible to the caller. */
static u32 update_chip_select(void) {
    u32 chip_select = A_eS20364C0;

    SP -= 8; /* the original's frame: saved r5 and lr */

    ST8(chip_select + oChipSelect_Active, 1);
    ST32(chip_select + oChipSelect_TableEntry, call_battle_getStateTableEntryPtr_802C8EA().r0);
    ST8(chip_select + oChipSelect_PrevColumn, LD8(chip_select + oChipSelect_ScrollColumn));

    u32 phase = LD8(chip_select + oChipSelect_Phase);
    run_chip_select_phase(phase, LD32(A_off_802BDA0 + phase), chip_select);
    chip_select = R5;

    /* copy the 24x18 tile window to tile block 3, at row 2 and the scroll column */
    u32 column = (u32)LDS8(chip_select + oChipSelect_ScrollColumn);
    SP -= 4; /* the state pointer is saved across the copy */
    call_CopyBackgroundTiles_result_battle_initChipSelect_802BD60 copied =
        call_CopyBackgroundTiles_battle_initChipSelect_802BD60(column, 2, 3, unk_2034B30, 0x18, 0x12);
    SP += 4;

    call_battle_chipSelect_handleUpDownInput_802C460_result input =
        call_battle_chipSelect_handleUpDownInput_802C460(chip_select, copied.r6);

    SP += 8;
    return LD8((u32)(uintptr_t)input.r5 + oChipSelect_Active);
}

/* battle_initChipSelect_802BD60() -> r0 = active flag; r5 is preserved */
Next battle_initChipSelect_802BD60(void) {
    u32 caller_r5 = R5;
    R0 = update_chip_select();
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_checkTimerWindowThenSetState4_802BDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void check_timer_window(S20364C0 *battle_state);
/* generated wrapper: battle_checkTimerWindowSubstate_802C97E calls its typed function check_timer_window directly (C values, no guest registers) */
static inline S20364C0 *call_battle_checkTimerWindowSubstate_802C97E(S20364C0 *battle_state) {
    check_timer_window(battle_state);
    return battle_state;
}

/* The word at the start of the battle state, layout as this function uses it. */
typedef struct {
    u32 State;
} TimerWindowHeader;

enum {
    TIMER_WINDOW_NEXT_STATE = 4 /* state set once the window has been checked */
};

/* Ends the timer-window step: the substate check runs first, then the state
 * word of the battle state it hands back is advanced. Returns that battle state. */
static S20364C0 *finish_timer_window_step(S20364C0 *window) {
    S20364C0 *checked = call_battle_checkTimerWindowSubstate_802C97E(window);
    ((TimerWindowHeader *)checked)->State = TIMER_WINDOW_NEXT_STATE;
    return checked;
}

/* battle_checkTimerWindowThenSetState4_802BDB4(r5 = window ptr) -> r5 */
Next battle_checkTimerWindowThenSetState4_802BDB4(void) {
    R5 = (u32)(uintptr_t)finish_timer_window_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectStep_802BDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r5, r6, r7;
} call_battle_chipSelectDrawMeterBlocks_802C85C_result;
/* register form: generated wrapper: battle_chipSelectDrawMeterBlocks_802C85C has no typed C interface yet */
static inline call_battle_chipSelectDrawMeterBlocks_802C85C_result call_battle_chipSelectDrawMeterBlocks_802C85C(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_chipSelectDrawMeterBlocks_802C85C);
    return (call_battle_chipSelectDrawMeterBlocks_802C85C_result){R5, R6, R7};
}

typedef struct {
    u32 r6, r7;
} call_sound_pushRequest_802CA5C_result;
/* register form: generated wrapper: sound_pushRequest_802CA5C has no typed C interface yet */
static inline call_sound_pushRequest_802CA5C_result call_sound_pushRequest_802CA5C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sound_pushRequest_802CA5C);
    return (call_sound_pushRequest_802CA5C_result){R6, R7};
}

/* Run the handler for the current chip-select step through its code address.
 * The handler gets the step's table offset in r0 and the state in r5; any other
 * registers it reads are still as on entry. Returns r5 as the handler leaves it. */
static u32 run_chip_select_handler(
    u32 stepOffset, u32 handler,
    u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stepOffset;
    R1 = handler;
    R5 = state;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* One frame of the battle chip-select screen: run the current step, then draw
 * the meter blocks and push any pending sound request. */
/* register form: the callees must run at the original's stack depth (one word
 * below entry), because a stack address is left behind in r6 for the caller. */
static void chip_select_step(S20364C0 *state) {
    /* byte 1 of the state is the current step, stored as a byte offset into the handler table */
    u32 stepOffset = LD8((u32)(uintptr_t)state + 1);
    u32 handler = LD32(A_off_802BDDC + stepOffset);

    SP -= 4; /* the word the original uses to save its return address */
    state = G(S20364C0, run_chip_select_handler(stepOffset, handler, (u32)(uintptr_t)state));
    state = G(S20364C0, call_battle_chipSelectDrawMeterBlocks_802C85C((u32)(uintptr_t)state).r5);
    call_sound_pushRequest_802CA5C((u32)(uintptr_t)state);
    SP += 4;
}

/* battle_chipSelectStep_802BDC0(r5 = chip-select state) */
Next battle_chipSelectStep_802BDC0(void) {
    chip_select_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchByStep ── */
/* object_dispatchByStep (0802BDF0): calls the handler for the object's current step.
 * The step is a byte at object+2, used directly as a byte offset into the handler table
 * at off_802BE04. Handler 0 is objStepFinishSetState4 (802BE0C), handler 4 is battleObject_tickProgressCounter_802BE36.
 * Returns the caller's return address, which the adapter restores into lr. */

/* Calls a step handler through its code address. The original sets r0 to the step and
 * r1 to the handler address, then does mov lr, pc; bx r1. */
/* register form: the handler is reached through a code address loaded from a table */
static u32 call_step_handler(u32 step, u32 handler) {
    R0 = step;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Runs the handler for the object's current step. The original pushes the return
 * address before the call and pops it after, so the handler sees the same SP. */
/* register form: the handler reads SP, so the return address is pushed and popped
 * around the call exactly as the original does */
static u32 dispatch_by_step(S20364C0 *object, u32 return_addr) {
    u32 step;
    u32 handler;
    u32 popped;

    SP -= 4;
    ST32(SP, return_addr);

    step = LD8((u32)(uintptr_t)object + 2);
    handler = LD32(A_off_802BE04 + step);
    (void)call_step_handler(step, handler);

    popped = LD32(SP);
    SP += 4;
    return popped;
}

/* object_dispatchByStep: r5 = object, lr = return address. Returns to the caller in lr. */
Next object_dispatchByStep(void) {
    LR = dispatch_by_step(G(S20364C0, R5), LR);
    RETURN_TO_CALLER();
}

/* ── objStepFinishSetState4_802BE0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_objStepFinishSetState4_802BE0C(u32 x, u32 y, u32 background, u32 tile,
                                                                        u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0(u32 event_kind, u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

enum {
    CLEARED_RECT_BACKGROUND = 3, /* background layer of the rectangle that is blanked */
    CLEARED_RECT_WIDTH = 6,
    CLEARED_RECT_HEIGHT = 2,
    OBJECT_STATE_FINISHED = 4 /* state entered when this step ends */
};

/* Finish the object's current step: blank a small rectangle at the top-left of
 * the background (tile 0), clear the BG2 horizontal scroll, post battle event
 * (0, 0), and move the object to the finished state. */
static void finish_step_and_set_state4(S20364C0 *object) {
    call_call_sub_3005EBA_objStepFinishSetState4_802BE0C(0, 0, CLEARED_RECT_BACKGROUND, 0, CLEARED_RECT_WIDTH,
                                                         CLEARED_RECT_HEIGHT);

    eToolkit.RenderInfoPtr->BG2ScrollX = 0;

    call_battle_eStruct2035280_postEvent_801E0A0(0, 0);

    object->StateHandledAndCustMenuStep = OBJECT_STATE_FINISHED;
}

/* objStepFinishSetState4_802BE0C(r5 = object, r10 = toolkit). The original pushes and pops r4. */
Next objStepFinishSetState4_802BE0C(void) {
    u32 saved_r4 = R4;
    finish_step_and_set_state4(G(S20364C0, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickProgressCounter_802BE36 ── */
/* ----------------------------------------------------------------------
 * battleObject_tickProgressCounter_802BE36 -- one per-frame tick of a battle object (r5 -> object).
 *
 * Object fields touched here:
 *   +0x01  u8   state     switched to 4 once the progress counter tops out
 *   +0x02  u16  timer     cleared at the same moment
 *   +0x04  u8   mode      mode 2 skips the per-frame updates below
 *   +0x06  s8   progress  stepped by 2 each tick, clamped at 3
 *   +0x08  u8   id        argument of battle_drawCounterDigitsToRow_802C6EC
 *   +0x0e  u8   frame     second argument of battle_drawBattleTimerDigits_802C4E8
 *   +0x1c  ptr  component first argument of battle_drawBattleTimerDigits_802C4E8
 * ---------------------------------------------------------------------- */

void draw_timer(u32 time, u32 palette);
/* generated wrapper: battle_drawBattleTimerDigits_802C4E8 calls its typed function draw_timer directly (C values, no guest registers) */
static inline void call_run_component_update(u32 component, u32 frame) {
    draw_timer(component, frame);
}

void draw_value_as_tiles(u32 value, u32 entry_r4);
/* generated wrapper: battle_drawCounterDigitsToRow_802C6EC calls its typed function draw_value_as_tiles directly (C values, no guest registers) */
static inline void call_run_display_update(u32 id) {
    draw_value_as_tiles(id, 0);
}

/* Advance the object's progress counter by 2.  When it reaches 3 the
 * sequence is finished: the counter is pinned at 3, the state moves on
 * to 4 and the timer restarts.  Unless the object is in mode 2 (frozen),
 * its component and display are refreshed afterwards. */
static void tick_object(S20364C0 *obj) {
    /* register form: the callees bake the guest stack pointer into r6 (an
     * output the caller reads), so SP must sit exactly where the original's
     * push {lr} leaves it -- 4 below entry, holding the saved return address
     * -- for the whole body; this guest-stack effect cannot be written in
     * plain C. */
    SP -= 4;
    ST32(SP, LR);

    s32 progress = (s8)LD8((u32)(uintptr_t)obj + 6) + 2;
    ST8((u32)(uintptr_t)obj + 6, progress);
    if (progress >= 3) {
        ST8((u32)(uintptr_t)obj + 6, 3);  /* pin the counter at its maximum */
        ST8((u32)(uintptr_t)obj + 1, 4);  /* switch to the follow-up state */
        ST16((u32)(uintptr_t)obj + 2, 0); /* restart the halfword timer */
    }

    if (LD8((u32)(uintptr_t)obj + 4) != 2) { /* mode 2: no per-frame updates */
        call_run_component_update(LD32((u32)(uintptr_t)obj + 0x1c), LD8((u32)(uintptr_t)obj + 0xe));
        call_run_display_update(LD8((u32)(uintptr_t)obj + 8));
    }

    SP += 4; /* the original's pop {pc} */
}

/* battleObject_tickProgressCounter_802BE36(r5 = object) -> r5 unchanged; r6/r7 as the last callee leaves them */
Next battleObject_tickProgressCounter_802BE36(void) {
    tick_object(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBattleObjectState_802BE90 ── */
/* Register-form helper for the one call no generated wrapper covers: the
 * battle object's state handler is reached through the four-entry jump table
 * at off_802BEA4, so its address is only known at runtime. This reproduces
 * the original sequence
 *
 *     push {lr}              ; caller's return address
 *     ldr  r1, =off_802BEA4
 *     ldrb r0, [r5,#2]
 *     ldr  r1, [r1,r0]
 *     mov  lr, pc
 *     bx   r1                ; call table[state]
 *     pop  {pc}
 *
 * register for register. The four stack bytes the push reserves matter: the
 * handlers compute frame-relative addresses, so SP must sit 4 below the entry
 * value for the duration of the call. The handler receives r0 = state byte,
 * r1 = handler address, and every other register exactly as the caller left
 * it; GUEST_CALL_ADDR performs the indirect call itself, including the
 * mov lr,pc return-point bookkeeping. Afterwards SP is popped back and the
 * entry lr is restored so RETURN_TO_CALLER() sends the results to the
 * original caller — the handler's r5-r12 results are already sitting in the
 * guest registers where the caller expects them.
 */
/* register form: indirect call through a runtime jump-table address, plus the
 * caller's push {lr}/pop {pc} around it; cannot be expressed as a typed call */
static void call_state_handler_sub_802BE90(u32 handler_addr, u32 state_byte) {
    u32 entry_lr = LR;

    SP -= 4;
    ST32(SP, entry_lr);
    R0 = state_byte;
    R1 = handler_addr;
    GUEST_CALL_ADDR(handler_addr);
    SP += 4;
    LR = entry_lr;
}

/* Send a battle object to the behavior routine for its current state: the
 * state byte of the object indexes the handler table. The handler runs with
 * the caller's register state, and whatever it leaves behind is what this
 * function's caller sees; the dispatch is a tail-call, so nothing here
 * computes results of its own. */
static void dispatch_battle_object_state_sub_802BE90(BattleObject *object) {
    u32 state_byte = object->Type;
    /* State handler jump table, indexed by byte offset */
    u32 handler_addr = off_802BEA4[state_byte / sizeof(*off_802BEA4)];

    call_state_handler_sub_802BE90(handler_addr, state_byte);
}

/* battle_dispatchBattleObjectState_802BE90: dispatch the battle object to its per-state handler.
 * The other input registers are live only because the handler consumes them;
 * they pass straight through the untouched guest registers. The outputs are
 * left behind by the handler itself, so the adapter writes nothing. */
Next battle_dispatchBattleObjectState_802BE90(void) {
    dispatch_battle_object_state_sub_802BE90(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchByType_802BEB4 ── */
/* Step values of the menu object, as byte offsets into the handler table. */
enum { STEP_POP_INPUT = 0, STEP_COUNTDOWN = 4, STEP_PICK_ANIM = 8 };

/* What the step handlers leave behind for the caller. */
typedef struct {
    u32 menuAddress;
    u32 animState;
} MenuDispatchResult;

u32 custMenu_handleInputQueuePop(S20364C0 *menu, S20364C0 *queueAddress);
void object_countdown_tick(S20364C0 *obj);
u32 pick_object_anim_state(S20364C0 *object);

/* Run the handler for the menu object's current step. Only the input-queue pop
 * can change the object address, and only the animation picker sets the
 * animation state; otherwise both are returned as they came in. */
static MenuDispatchResult dispatch_battle_object(S20364C0 *menu, u32 menuAddress, u32 animState) {
    MenuDispatchResult result;

    result.menuAddress = menuAddress;
    result.animState = animState;

    switch (menu->CustMenuStep) {
    case STEP_POP_INPUT:
        result.menuAddress = custMenu_handleInputQueuePop(menu, menu);
        break;
    case STEP_COUNTDOWN:
        object_countdown_tick(menu);
        break;
    case STEP_PICK_ANIM:
        result.animState = pick_object_anim_state(menu);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return result;
}

Next battle_objectDispatchByType_802BEB4(void) {
    MenuDispatchResult result = dispatch_battle_object(G(S20364C0, R5), R5, R7);
    R5 = result.menuAddress;
    R7 = result.animState;
    RETURN_TO_CALLER();
}

/* ── custMenu_handleInputQueuePop_802BED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_popHalfword(S20364C0 *queue);
/* generated wrapper: queue_popHalfword_802C8D4 calls its typed function queue_popHalfword directly (C values, no guest registers) */
static inline u32 call_queue_popHalfword_802C8D4(S20364C0 *queue) {
    return queue_popHalfword(queue);
}

enum { CUST_MENU_SCROLL_STRIP_UPDATE = 8, CUST_MENU_STEP_INPUT_HOLD = 4, CUST_MENU_INPUT_HOLD_FRAMES = 30 };

u32 custMenu_handleInputQueuePop(S20364C0 *menu, S20364C0 *queueAddress) {
    u32 poppedInput = call_queue_popHalfword_802C8D4(queueAddress);

    if (poppedInput == 0) {
        /* Return to the dispatcher and clear both state bytes together. */
        menu->CustMenuState = CUST_MENU_SCROLL_STRIP_UPDATE;
        __builtin_memset(&menu->StateHandled, 0, sizeof(u16));
        return (uintptr_t)queueAddress;
    }

    menu->ChipSelectScrollTimer = poppedInput;

    /* The first battle tutorial shortens the input hold to one frame. */
    u32 holdFrames = 1;
    if (menu->FirstBattleTutorialStep == 0) {
        holdFrames = CUST_MENU_INPUT_HOLD_FRAMES;
    }

    menu->CustMenuStepTimer = holdFrames;
    menu->CustMenuStep = CUST_MENU_STEP_INPUT_HOLD;
    return (uintptr_t)queueAddress;
}

Next custMenu_handleInputQueuePop_802BED4(void) {
    R5 = custMenu_handleInputQueuePop(G(S20364C0, R5), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── object_countdownTick_802BEFC ── */
/* Battle object fields used by the countdown (bn6f struct offsets). */
#define OBJ_COUNTDOWN_LEFT  0xB /* byte: ticks remaining before timeout */
#define OBJ_TIMEOUT_STATE   0x3 /* byte: state written when the countdown expires */
#define TIMEOUT_STATE_VALUE 8

/* Count one tick down. When the counter reaches zero, switch the object to the timeout state.
 * Matches the original: the byte is stored as (old - 1), and the state is written only when the
 * new value is zero, which is the same as old == 1. */
void object_countdown_tick(S20364C0 *obj) {
    if (--obj->CustMenuStepTimer == 0) {
        obj->CustMenuStep = TIMEOUT_STATE_VALUE;
    }
}

/* object_countdownTick_802BEFC(r5 = object) -> nothing; r0 is clobbered by the original */
Next object_countdownTick_802BEFC(void) {
    object_countdown_tick(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_pickObjectAnimState_802BF0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_drawChipSelectRowTilemapBlock(u32 row);
/* generated wrapper: battle_drawChipSelectRowTilemapBlock_802C810 calls its typed function battle_drawChipSelectRowTilemapBlock directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectRowTilemapBlock_802C810(u32 row) {
    battle_drawChipSelectRowTilemapBlock(row);
}

enum {
    MENU_STATE_DEFAULT = 4,    /* stored while the tutorial step is at most 1 */
    MENU_STATE_TUTORIAL = 0xC, /* stored once the tutorial step is above 1 */
    STATUS_CURSOR_OFFSET = 8,  /* position in the status block handed back after drawing row 0 */
    ROW_BLINK_FRAME_BIT = 8    /* frame counter bit that alternates the drawn row */
};

/* battle_pickObjectAnimState_802BF0C: if either status halfword has bit 0 set, store a
 * menu state in the object and redraw row 0. Otherwise redraw the row picked from
 * bit 3 of the current frame's flags. Returns the address the original was working
 * from when it called the row drawer (inside the status block, or the frame counter),
 * which it leaves behind for its caller. */
u32 pick_object_anim_state(S20364C0 *object) {
    u32 status_bits = dword_2036824.unk_00_u16 | dword_203682C.unk_00_u16;
    u32 source_address;

    if (status_bits & 1) {
        u32 menu_state;
        if (object->FirstBattleTutorialStep > 1) {
            menu_state = MENU_STATE_TUTORIAL;
        } else {
            menu_state = MENU_STATE_DEFAULT;
        }
        object->StateHandledAndCustMenuStep = menu_state;

        source_address = A_dword_2036820 + STATUS_CURSOR_OFFSET;
        call_battle_drawChipSelectRowTilemapBlock_802C810(0);
    } else {
        u16 *frame = eToolkit.CurFramePtr;
        u32 row = (*frame & ROW_BLINK_FRAME_BIT) >> 3;

        source_address = (uintptr_t)frame;
        call_battle_drawChipSelectRowTilemapBlock_802C810(row);
    }
    return source_address;
}

Next battle_pickObjectAnimState_802BF0C(void) {
    R7 = pick_object_anim_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── dispatchBattleObjectBehavior_802BF4C ── */
/* register form: calls one of three behavior handlers outside this file via a
 * 3-entry Thumb function-pointer table indexed by the byte at [object+3].
 * The callee receives R0=selector, R1=its own function pointer, and a stack
 * frame offset by 4 (from the push {lr}), so SP must be decremented first.
 * The if/else picks the handler; GUEST_CALL cannot do dynamic dispatch. */
static void dispatch_behavior_vtable(void) {
    u32 selector = LD8(R5 + 3);
    R0 = selector;
    R1 = LD32(A_off_802BF60 + selector);

    /* register form: push {lr} – callee builds its frame relative to SP;
     * without this the returned stack-pointer values in r2/r6 are offset by 4 */
    SP -= 4;
    ST32(SP, LR);

    if (selector == 0) {
        GUEST_CALL(setupChipListVisual_802BF6C);
    } else if (selector == 4) {
        GUEST_CALL(battle_chipSelectAnimTileStep);
    } else {
        GUEST_CALL(submenu_dispatchPendingSelection);
    }

    /* register form: pop {pc} – undo the push so SP is restored */
    SP += 4;
}

/* dispatchBattleObjectBehavior_802BF4C: vtable tail-dispatch to a battle-object behavior handler */
Next dispatchBattleObjectBehavior_802BF4C(void) {
    dispatch_behavior_vtable();
    RETURN_TO_CALLER();
}

/* ── setupChipListVisual_802BF6C ── */
#define CHIP_LIST_SIZE   0x2A
#define GFX_VRAM_PRIMARY 0x600BD00
#define GFX_PRIMARY_SIZE (CHIP_LIST_SIZE << 6) /* 0xA80 */
#define GFX_EXTRA_SIZE   0x20

enum {
    PACKED_ID_NONE_setupChipListVisual_802BF6C = 0xFFFF,

    /* group of a packed preview ID */
    PREVIEW_KIND_CHIP = 0,
    PREVIEW_KIND_IMAGE_A = 1,
    PREVIEW_KIND_IMAGE_B = 2,
    PREVIEW_KIND_SHARED_IMAGE = 3,

    /* shared-image previews: highest index that selects each palette */
    SHARED_FIRST_PALETTE_LAST_INDEX = 1,
    SHARED_SECOND_PALETTE_LAST_INDEX = 2,
    SHARED_THIRD_PALETTE_LAST_INDEX = 3,

    /* byte offsets of those palettes in the shared palette data */
    SHARED_FIRST_PALETTE_OFFSET = 0,
    SHARED_SECOND_PALETTE_OFFSET = 0x20,
    SHARED_THIRD_PALETTE_OFFSET = 0x40,
    SHARED_FOURTH_PALETTE_OFFSET = 0x60,

    CUST_MENU_STEP_PREVIEW_QUEUED = 4
};

/* Chip data record, layout as this function uses it: the preview graphics sources. */
typedef struct {
    u8 pad_00[0x24];
    u32 PreviewImageSrc;
    u32 PreviewPaletteSrc;
} ChipPreviewRecord;

ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline void call_shuffle_byte_list(u8 *list_ptr, u32 count, u32 swaps) {
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(list_ptr, count, swaps);
}

PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in);
/* generated wrapper: decodePackedIdFields_802C54C calls its typed function decode_packed_id_decodePackedIdFields_802C54C directly (C values, no guest registers) */
static inline void call_decode_packed_id(u32 packed, u32 *type, u32 *sub_id) {
    PackedIdFields result = decode_packed_id_decodePackedIdFields_802C54C(packed, 0);
    *type = result.kind;
    *sub_id = result.low;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_gfx_transfer_sub_802BF6C(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Prepare the chip/soul visual: shuffle the chip pool, select image and palette
 * sources based on the menu's packed preview ID, queue two GFX transfers to VRAM,
 * and advance the custom menu to the next step.
 * Returns the chip data record's address for a chip preview, otherwise the pool's. */
static u32 setup_chip_soul_visual(S20364C0 *menu) {
    /* Fill the chip pool with sequential indices, then shuffle them */
    u8 *pool = unk_2035320;
    for (u32 i = 0; i < CHIP_LIST_SIZE; i++) {
        pool[i] = i;
    }
    call_shuffle_byte_list(pool, CHIP_LIST_SIZE, CHIP_LIST_SIZE);

    /* Decode the packed chip/soul ID to choose image sources */
    u32 packed_id = menu->ChipSelectScrollTimer;
    u32 image_src, extra_src;
    u32 last_data_addr = (uintptr_t)pool;

    if (packed_id == PACKED_ID_NONE_setupChipListVisual_802BF6C) {
        image_src = A_chipPreviewTilesBase_8733E74;
        extra_src = A_chipPreviewTilesFiveRows;
    } else {
        u32 type, sub_id;
        call_decode_packed_id(packed_id, &type, &sub_id);

        switch (type) {
        case PREVIEW_KIND_CHIP: {
            const ChipPreviewRecord *chip = (const ChipPreviewRecord *)chip_data_ptr_getChip8021DA8(sub_id).addr;
            last_data_addr = (uintptr_t)chip;
            image_src = chip->PreviewImageSrc;
            extra_src = chip->PreviewPaletteSrc;
            break;
        }
        case PREVIEW_KIND_IMAGE_A:
            image_src = A_chipPreviewImageTilesA_8732E54;
            extra_src = A_chipPreviewPaletteA_8733394;
            break;
        case PREVIEW_KIND_IMAGE_B:
            if (sub_id != 0) {
                image_src = A_chipPreviewImageTilesB_87333B4;
                extra_src = A_chipPreviewPaletteB_87338F4;
            } else {
                image_src = A_chipPreviewTileSetA_8733914;
                extra_src = A_ChipSoulPreviewTiles;
            }
            break;
        case PREVIEW_KIND_SHARED_IMAGE: {
            u32 palette_offset;
            if ((s32)sub_id <= SHARED_FIRST_PALETTE_LAST_INDEX) {
                palette_offset = SHARED_FIRST_PALETTE_OFFSET;
            } else if (sub_id <= SHARED_SECOND_PALETTE_LAST_INDEX) {
                palette_offset = SHARED_SECOND_PALETTE_OFFSET;
            } else if (sub_id <= SHARED_THIRD_PALETTE_LAST_INDEX) {
                palette_offset = SHARED_THIRD_PALETTE_OFFSET;
            } else {
                palette_offset = SHARED_FOURTH_PALETTE_OFFSET;
            }
            image_src = A_dword_87343F4;
            extra_src = A_dword_8734934 + palette_offset;
            break;
        }
        default:
            image_src = A_chipPreviewTilesBase_8733E74;
            extra_src = A_chipPreviewTilesFiveRows;
            break;
        }
    }

    /* Queue image transfer to VRAM, then extra data (palette/tiles) transfer */
    call_queue_gfx_transfer_sub_802BF6C(image_src, GFX_VRAM_PRIMARY, GFX_PRIMARY_SIZE);
    call_queue_gfx_transfer_sub_802BF6C(extra_src, A_unk_3001AE0, GFX_EXTRA_SIZE);

    /* Restart the step timer and advance the menu step */
    menu->CustMenuStepTimer = 0;
    menu->CustMenuStep = CUST_MENU_STEP_PREVIEW_QUEUED;

    return last_data_addr;
}

/* setupChipListVisual_802BF6C(r5 = custom menu state) -> r7, flags */
Next setupChipListVisual_802BF6C(void) {
    R7 = setup_chip_soul_visual(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectAnimTileStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_fillChipSelectRow(u16 *dest);
/* generated wrapper: battle_fillChipSelectRow_802C588 calls its typed function battle_fillChipSelectRow directly (C values, no guest registers) */
static inline void call_battle_fillChipSelectRow_802C588(u16 *dest) {
    battle_fillChipSelectRow(dest);
}

typedef struct {
    u32 r2, r6, r7;
} call_blitTileBlockToRowBuffer_802C4B6_result_battle_chipSelectAnimTileStep;
/* register form: generated wrapper: blitTileBlockToRowBuffer_802C4B6 has no typed C interface yet */
static inline call_blitTileBlockToRowBuffer_802C4B6_result_battle_chipSelectAnimTileStep
call_blitTileBlockToRowBuffer_802C4B6_battle_chipSelectAnimTileStep(u32 r0, u32 r1, u16 *r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(blitTileBlockToRowBuffer_802C4B6);
    return (call_blitTileBlockToRowBuffer_802C4B6_result_battle_chipSelectAnimTileStep){R2, R6, R7};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
    bool z, n, c, v;
} call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){
        R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_chipSelectAnimTileStep (0802C044): advances the chip-select tile animation.
 * Fills the row buffer, reads the animation index at obj+0x0B and blits one tile
 * block per step. Every 4th step plays the cursor sound. An index of 0x2A or more
 * ends the animation: obj+3 = 8 and the index becomes 0x1E. */

typedef struct {
    S20364C0 *r5;
    u32 r6, r7, r10;
} ChipSelectRegs;

static ChipSelectRegs chipSelectAnimTileStep(S20364C0 *obj, u32 r7_entry, u32 r10_entry, u16 *row_buf) {
    u32 index, tile, quotient, remainder;
    call_blitTileBlockToRowBuffer_802C4B6_result_battle_chipSelectAnimTileStep blit;
    call_PlaySoundEffect_result sound;

    /* register form: the wrappers return r6/r7 as the callee leaves the guest registers.
     * The original has r6 = row buffer for the whole body and r7 = tile table just before
     * the blit, so those guest registers are set here. */
    R6 = (u32)(uintptr_t)row_buf;
    call_battle_fillChipSelectRow_802C588(G(u16, (u32)(uintptr_t)row_buf + 4));

    index = LD8((u32)(uintptr_t)obj + 0xB);
    if (index >= 0x2A) {
        /* Animation finished: switch the object's state and restart the index. */
        ST8((u32)(uintptr_t)obj + 3, 8);
        ST8((u32)(uintptr_t)obj + 0xB, 0x1E);
        return (ChipSelectRegs){obj, (u32)(uintptr_t)row_buf, r7_entry, r10_entry};
    }

    /* The table byte selects the tile. Its halfword is copied to the row buffer head. */
    tile = LD8(A_unk_2035320 + index);
    ST16((u32)(uintptr_t)row_buf, LD16((u32)(uintptr_t)row_buf + 4 + tile * 2));

    /* Split the tile into a column and a row for the blit (same as BIOS Div by 7). */
    quotient = tile / 7;
    remainder = tile % 7;
    /* register form: r7 holds the tile table address when the blit is called. */
    R7 = A_unk_2035320;
    blit = call_blitTileBlockToRowBuffer_802C4B6_battle_chipSelectAnimTileStep(remainder + 0xE, quotient + 0xA, row_buf,
                                                                               1, 1);

    index += 1;
    ST8((u32)(uintptr_t)obj + 0xB, index);

    /* Every 4th step plays the cursor sound. */
    if ((index & 3) == 3) {
        sound = call_PlaySoundEffect(SOUND_UNK_7E, blit.r2);
        return (ChipSelectRegs){G(S20364C0, sound.r5), sound.r6, sound.r7, sound.r10};
    }
    return (ChipSelectRegs){obj, blit.r6, blit.r7, r10_entry};
}

/* register form: the 0x74-byte row buffer lives on the guest stack, and its guest
 * address (SP after reserving the frame, which includes the lr slot) is passed to callees. */
Next battle_chipSelectAnimTileStep(void) {
    SP -= 0x78;
    ChipSelectRegs regs = chipSelectAnimTileStep(G(S20364C0, R5), R7, R10, G(u16, SP));
    SP += 0x78;
    R5 = (u32)(uintptr_t)regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    R10 = regs.r10;
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchPendingSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2;
} call_decodePackedIdFields_802C54C_result_submenu_dispatchPendingSelection;
/* register form: generated wrapper: decodePackedIdFields_802C54C has no typed C interface yet */
static inline call_decodePackedIdFields_802C54C_result_submenu_dispatchPendingSelection
call_decodePackedIdFields_802C54C_submenu_dispatchPendingSelection(u32 r0) {
    R0 = r0;
    GUEST_CALL(decodePackedIdFields_802C54C);
    return (call_decodePackedIdFields_802C54C_result_submenu_dispatchPendingSelection){R0, R1, R2};
}

typedef struct {
    u32 r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_drawChipNameTileRow_result;
/* register form: generated wrapper: drawChipNameTileRow has no typed C interface yet */
static inline call_drawChipNameTileRow_result call_drawChipNameTileRow(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(drawChipNameTileRow);
    return (call_drawChipNameTileRow_result){R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
    bool c, v;
} call_PlaySoundEffect_result_submenu_dispatchPendingSelection;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_dispatchPendingSelection
call_PlaySoundEffect_submenu_dispatchPendingSelection(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_dispatchPendingSelection){R1, R2, R3,  R4,           R5,
                                                                          R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_textWindow_openDialog_802C5B0_result;
/* register form: generated wrapper: textWindow_openDialog_802C5B0 has no typed C interface yet */
static inline call_textWindow_openDialog_802C5B0_result call_textWindow_openDialog_802C5B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(textWindow_openDialog_802C5B0);
    return (call_textWindow_openDialog_802C5B0_result){R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_submenu_drawNumberPanel_802C646_result;
/* register form: generated wrapper: submenu_drawNumberPanel_802C646 has no typed C interface yet */
static inline call_submenu_drawNumberPanel_802C646_result call_submenu_drawNumberPanel_802C646(u32 r0) {
    R0 = r0;
    GUEST_CALL(submenu_drawNumberPanel_802C646);
    return (call_submenu_drawNumberPanel_802C646_result){R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_submenu_drawCounterPanel_802C5E6_result;
/* register form: generated wrapper: submenu_drawCounterPanel_802C5E6 has no typed C interface yet */
static inline call_submenu_drawCounterPanel_802C5E6_result call_submenu_drawCounterPanel_802C5E6(u32 r0) {
    R0 = r0;
    GUEST_CALL(submenu_drawCounterPanel_802C5E6);
    return (call_submenu_drawCounterPanel_802C5E6_result){R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* Offsets into the submenu object (base pointer in r5). */
#define OFS_SUBMENU_TIMER      0x0B /* u8 countdown; the pending selection is handled at 0 */
#define OFS_SUBMENU_STATE      0x02 /* u16 menu state; cleared when a selection finishes */
#define OFS_SUBMENU_PHASE      0x03 /* u8 sub-phase, cleared when a dialog selection is shown */
#define OFS_SUBMENU_PENDING_ID 0x10 /* u16 picked id; 0xFFFF when nothing is pending */

#define PENDING_ID_NONE          0xFFFF
#define SUBMENU_TIMER_AFTER_PICK 0x1E /* frames before the menu accepts input again */
#define SUBMENU_STATE_AFTER_PICK 0x08
#define SFX_CHIP_NAME_SHOWN      0x96
#define SFX_SELECTION_CONFIRM    0x95

/* Finishes a pending menu selection once its countdown runs out.
 * Takes the submenu object pointer and returns it (the original leaves r5 as the callees left it). */
static u32 dispatch_pending_selection(S20364C0 *obj) {
    /* Count down; nothing else happens until the timer reaches zero. */
    u8 timer = (u32)obj->CustMenuStepTimer - 1;
    obj->CustMenuStepTimer = timer;
    if (timer != 0) {
        return (u32)(uintptr_t)obj;
    }

    u16 pending = obj->ChipSelectScrollTimer;
    if (pending == PENDING_ID_NONE) {
        obj->StateHandledAndCustMenuStep = 0;
        return (u32)(uintptr_t)obj;
    }

    call_decodePackedIdFields_802C54C_result_submenu_dispatchPendingSelection sel =
        call_decodePackedIdFields_802C54C_submenu_dispatchPendingSelection(pending);

    if (sel.r0 == 0) {
        /* Chip name row: draw it, then play the chip-name sound.
         * The original also looks up the chip's code table here, but every outcome of that
         * lookup reaches this same draw call, so the lookup does not change the result. */
        call_drawChipNameTileRow_result row = call_drawChipNameTileRow(sel.r1, sel.r2);
        call_PlaySoundEffect_result_submenu_dispatchPendingSelection snd =
            call_PlaySoundEffect_submenu_dispatchPendingSelection(SFX_CHIP_NAME_SHOWN, row.r2);
        obj = G(S20364C0, snd.r5);
    } else if (sel.r0 == 1) {
        /* Open a text dialog for the selection. */
        call_textWindow_openDialog_802C5B0_result dialog = call_textWindow_openDialog_802C5B0(sel.r1);
        call_PlaySoundEffect_result_submenu_dispatchPendingSelection snd =
            call_PlaySoundEffect_submenu_dispatchPendingSelection(SFX_SELECTION_CONFIRM, dialog.r2);
        obj = G(S20364C0, snd.r5);
    } else if (sel.r0 == 2) {
        /* Run the menu action, then reset the menu and return early (no state clear below). */
        call_submenu_drawNumberPanel_802C646_result action = call_submenu_drawNumberPanel_802C646(sel.r1);
        call_PlaySoundEffect_result_submenu_dispatchPendingSelection snd =
            call_PlaySoundEffect_submenu_dispatchPendingSelection(SFX_SELECTION_CONFIRM, action.r2);
        obj = G(S20364C0, snd.r5);
        obj->CustMenuStepTimer = SUBMENU_TIMER_AFTER_PICK;
        obj->StateHandled = SUBMENU_STATE_AFTER_PICK;
        obj->CustMenuStep = 0;
        return (u32)(uintptr_t)obj;
    } else if (sel.r0 == 3) {
        /* Run the second menu action. */
        call_submenu_drawCounterPanel_802C5E6_result panel = call_submenu_drawCounterPanel_802C5E6(sel.r1);
        call_PlaySoundEffect_result_submenu_dispatchPendingSelection snd =
            call_PlaySoundEffect_submenu_dispatchPendingSelection(SFX_SELECTION_CONFIRM, panel.r2);
        obj = G(S20364C0, snd.r5);
    }
    /* Every other kind just clears the menu state. */
    obj->StateHandledAndCustMenuStep = 0;
    return (u32)(uintptr_t)obj;
}

/* submenu_dispatchPendingSelection: r5 -> r5 (thin adapter; other outputs come from the callees). */
Next submenu_dispatchPendingSelection(void) {
    R5 = dispatch_pending_selection(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateHealEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in);
/* generated wrapper: decodePackedIdFields_802C54C calls its typed function decode_packed_id_decodePackedIdFields_802C54C directly (C values, no guest registers) */
static inline u32 call_decodePackedIdFields_802C54C(u32 packed) {
    return decode_packed_id_decodePackedIdFields_802C54C(packed, 0).low;
}

PlayerLookupResult find_player_object(void);
typedef struct {
    BattleObject *object;
    u32 sound_param;
} call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect;
/* generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC calls its typed function find_player_object directly (C values, no guest registers) */
static inline call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect
call_battle_preUpdateAndGetPlayerObject_80103EC_battle_updateHealEffect(void) {
    PlayerLookupResult result = find_player_object();
    return (call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect){result.object,
                                                                                            result.aux_2};
}

void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP(u32 r0, BattleObject *object) {
    object_add_hp(object, (s32)r0);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_updateHealEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { HEAL_EFFECT_STATE_HEALED = 4, HEAL_EFFECT_SPRITE_DATA_OFFSET = 8 };

/* Wait for the timer, then heal the player. Remove the effect on the next update.
 * A heal amount of 0 restores the player to full HP. */
static u32 update_heal_effect(S20364C0 *effect, u32 previous_address) {
    if (effect->CustMenuStep != 0) {
        u32 sprite_data = effect->TableEntryPtr + HEAL_EFFECT_SPRITE_DATA_OFFSET;
        effect->StateHandledAndCustMenuStep = 0;
        return sprite_data;
    }

    if (--effect->CustMenuStepTimer != 0) {
        return previous_address;
    }

    u32 amount = call_decodePackedIdFields_802C54C(effect->ChipSelectScrollTimer);
    BattleState *battle_state = eToolkit.BattleStatePtr;
    call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect found =
        call_battle_preUpdateAndGetPlayerObject_80103EC_battle_updateHealEffect();
    BattleObject *player = found.object;

    if (amount == 0) {
        player->HP = player->MaxHP;
    } else {
        call_object_addHP(amount, player);
    }

    call_PlaySoundEffect_battle_updateHealEffect(SOUND_UNK_8A, found.sound_param);
    battle_state->PlayerHPSnapshot = player->HP;
    effect->CustMenuStep = HEAL_EFFECT_STATE_HEALED;
    return (uintptr_t)battle_state;
}

/* battle_updateHealEffect(r5 = effect object, r10 = toolkit) -> r5 unchanged, r7 */
Next battle_updateHealEffect(void) {
    R7 = update_heal_effect(G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── runObjectStateHandler_802C1D4 ── */
u32 reset_shuffled_order_table(S20364C0 *object);
u32 chip_folder_screen_open(S20364C0 *screen);

/* Byte offsets into the handler table, as stored in the object's step byte. */
enum { STEP_RESET_ORDER_TABLE = 0, STEP_OPEN_FOLDER_SCREEN = 4 };

/* What the two handlers hand back to the caller; each one produces only its own value. */
typedef struct {
    u32 folder_open_value;
    u32 order_reset_value;
} StateHandlerResult;

/* Run the handler for the object's current step. The value of the handler that
 * does not run is passed through unchanged. */
static StateHandlerResult run_object_state_handler(S20364C0 *object, u32 folder_open_value, u32 order_reset_value) {
    StateHandlerResult result = {folder_open_value, order_reset_value};

    switch (object->CustMenuStep) {
    case STEP_RESET_ORDER_TABLE:
        result.order_reset_value = reset_shuffled_order_table(object);
        break;
    case STEP_OPEN_FOLDER_SCREEN:
        result.folder_open_value = chip_folder_screen_open(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
    return result;
}

/* runObjectStateHandler_802C1D4(r5 = object) */
Next runObjectStateHandler_802C1D4(void) {
    SP -= 4; /* the handlers run one word deeper, below the original's pushed lr */
    StateHandlerResult result = run_object_state_handler(G(S20364C0, R5), R6, R7);
    SP += 4;
    R6 = result.folder_open_value;
    R7 = result.order_reset_value;
    RETURN_TO_CALLER();
}

/* ── initShuffledOrderTable42_802C1F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline void call_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count) {
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(list, modulus, count);
}

enum {
    SHUFFLE_ORDER_COUNT = 0x2A,      /* number of entries in the shuffled order table */
    CUST_MENU_STEP_AFTER_SHUFFLE = 4 /* menu step to continue with once the order is shuffled */
};

/* Fill the order table with 0..41, shuffle it, then set the menu step and
 * clear its timer. Returns the address of the table. */
u32 reset_shuffled_order_table(S20364C0 *object) {
    u8 *table = unk_2035320;

    for (u32 i = 0; i < SHUFFLE_ORDER_COUNT; i++) {
        table[i] = i;
    }

    call_ShuffleByteList_PrimaryRNG(table, SHUFFLE_ORDER_COUNT, SHUFFLE_ORDER_COUNT);

    object->CustMenuStepTimer = 0;
    object->CustMenuStep = CUST_MENU_STEP_AFTER_SHUFFLE;
    return (uintptr_t)table;
}

/* initShuffledOrderTable42_802C1F0: r5 = object pointer (preserved).
 * r7 = order table address, as the original sets it; r6 is preserved. */
Next initShuffledOrderTable42_802C1F0(void) {
    R7 = reset_shuffled_order_table(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sub_802C218 ── */
/* sub_802C218 -- Chip Folder screen opening: redraw the folder window and
 * advance the screen object to its next state.
 *
 * Note: the binary carries a second path (0802C226-0802C27A) that revealed the
 * window one tile per call while the timer at +0xB was below 42 (= the 7x6
 * tiles of the window).  The unconditional branch at 0802C224 jumps straight
 * past its test, so that path is unreachable and is not ported. */

/* chip-folder screen object fields (offsets as in the disassembly) */
#define oFolderScreen_state 2   /* u16: state/phase id */
#define oFolderScreen_timer 0xB /* u8: frame counter/timer */

void chipFolder_clear_tilemap_area(u16 *tilemap);
/* generated wrapper: chipFolder_ClearTilemapArea_802C59C calls its typed function chipFolder_clear_tilemap_area directly (C values, no guest registers) */
static inline void call_clear_tilemap_area(u16 *row_buffer) {
    chipFolder_clear_tilemap_area(row_buffer);
}

u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline void call_blit_tile_block(u32 x, u32 y, u16 *row_buffer, u32 width, u32 height) {
    (u32)(uintptr_t) copy_tile_block_rows(x, y, row_buffer, width, height);
}

/* register form: the tilemap work buffer must live on the guest stack -- its
 * guest address is handed to the tilemap routines above, which read and write
 * guest memory through it */
u32 chip_folder_screen_open(S20364C0 *screen) {
    SP -= 0x78;     /* saved-lr slot + the original's 0x74-byte frame */
    u32 frame = SP; /* the original's r6; callers read it afterwards */
    u16 *row_buffer = G(u16, frame + 4);

    call_clear_tilemap_area(row_buffer);
    call_blit_tile_block(14, 10, row_buffer, 7, 6); /* 7x6-tile folder window at tile (14,10) */

    ST16((u32)(uintptr_t)screen + oFolderScreen_state, 4); /* switch to the next state */
    ST8((u32)(uintptr_t)screen + oFolderScreen_timer, 30); /* with a 30-frame timer */

    SP += 0x78;
    return frame; /* r6 keeps the address of the released frame */
}

/* sub_802C218(r5 = chip-folder screen object) -> r6 = stack-frame address; r5, r7 unchanged */
Next sub_802C218(void) {
    R6 = chip_folder_screen_open(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectWaitButtonThenBranch_802C280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3;
} call_table_GetByte16Row_203EAE0_800AB3A_result;
/* register form: generated wrapper: table_GetByte16Row_203EAE0_800AB3A has no typed C interface yet */
static inline call_table_GetByte16Row_203EAE0_800AB3A_result call_table_GetByte16Row_203EAE0_800AB3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(table_GetByte16Row_203EAE0_800AB3A);
    return (call_table_GetByte16Row_203EAE0_800AB3A_result){R0, R3};
}

/* battle_chipSelectWaitButtonThenBranch_802C280 (0802C280-0802C2D0, THUMB, bn6f asm03_0.s:13242)
 * Chip-select wait state. obj = r5 (the state block). r7 is the input and output pointer register.
 * r6 is never written. Returns the new r7.
 */

/* The original's `b loc_802C4B2` is a tail jump into code that finishes the state change and
 * returns to our caller. Here it is a call through the code address; the caller then returns
 * straight away. Caveat: loc_802C4B2 may expect the lr pushed on entry, which this port does not
 * model. */
static void tail_branch_to_802C4B2(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(0x0802C4B2);
}

static u32 chip_select_wait_button_then_branch(S20364C0 *obj, u32 r7_in) {
    if (obj->CustMenuStep == 0) {
        /* Idle phase: wait for a key in mask 0x9 in either of the two key words. */
        u32 keys = dword_2036824.unk_00_u16 | dword_203682C.unk_00_u16;

        if (keys & 9) {
            obj->CustMenuStepTimer = 0x14; /* start the countdown */
            obj->CustMenuStep = 4;         /* advance to the countdown phase */
        }
        /* The original leaves r7 at dword_2036820 + 8 on this path. */
        return A_dword_2036820 + 8;
    }

    /* Countdown phase: decrement the byte counter. */
    {
        u32 remaining = (u32)obj->CustMenuStepTimer - 1u;
        obj->CustMenuStepTimer = remaining;
        if (remaining != 0) {
            return r7_in; /* still counting down; r7 is untouched */
        }
    }

    /* Countdown finished: look up the table row and pick the next state. */
    {
        u32 row_found = call_table_GetByte16Row_203EAE0_800AB3A(0, 0xA).r0;

        if (row_found != 0) {
            obj->CustMenuState = 0x0C;
            obj->StateHandledAndCustMenuStep = 0;
            tail_branch_to_802C4B2(); /* b loc_802C4B2 */
            return r7_in;
        }
        obj->CustMenuState = 0x10;
        obj->StateHandledAndCustMenuStep = 0;
    }
    return r7_in;
}

/* battle_chipSelectWaitButtonThenBranch_802C280(r5 = state block, r7 = r7) -> r7 */
Next battle_chipSelectWaitButtonThenBranch_802C280(void) {
    R7 = chip_select_wait_button_then_branch(G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_newVirusDataMessageStep_802C2D0 ── */
ByteRowLookup get_byte_in_row(u32 row, u32 index);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    /* steps of the notice, kept in StateHandled */
    NOTICE_STEP_WAIT_CHATBOX = 1,

    /* delay before the "new virus data" notice script plays */
    NOTICE_DELAY_PER_CALL = 2,
    NOTICE_DELAY_END = 0x1E,

    /* cell of the byte table that holds the notice's script index */
    NOTICE_SCRIPT_ROW = 0,
    NOTICE_SCRIPT_COLUMN = 0xA,

    /* one-tile-wide background strip cleared while waiting */
    CLEAR_STRIP_X = 0x1D,
    CLEAR_STRIP_Y = 2,
    CLEAR_STRIP_BACKGROUND = 3,
    CLEAR_STRIP_HEIGHT = 0x12,

    CHATBOX_FLAG_BUSY_battle_newVirusDataMessageStep_802C2D0 = 0x80,
    CUST_STATE_AFTER_NOTICE = 0x10
};

/* Wait for the chatbox to be free, then move the menu on.
 * While the chatbox is busy, try again on a later frame. */
static void wait_for_chatbox_clear(S20364C0 *menu) {
    fill_background_rect(CLEAR_STRIP_X, CLEAR_STRIP_Y, CLEAR_STRIP_BACKGROUND, 0, 1, CLEAR_STRIP_HEIGHT);
    if (chatbox_mask_eFlags(CHATBOX_FLAG_BUSY_battle_newVirusDataMessageStep_802C2D0) != 0) {
        return;
    }
    menu->CustMenuState = CUST_STATE_AFTER_NOTICE;
    menu->StateHandledAndCustMenuStep = 0;
}

/* "New virus data" notice step. First counts a delay timer up on each call; once
 * it reaches the end, looks up the script index and runs the notice script.
 * Later calls wait for the chatbox to clear. */
static void advance_new_virus_notice(S20364C0 *menu, u16 *notice_archive) {
    s32 timer;
    u32 script_index;

    if (menu->StateHandled == NOTICE_STEP_WAIT_CHATBOX) {
        wait_for_chatbox_clear(menu);
        return;
    }

    /* the timer byte is read as signed */
    timer = (s8)menu->Unk_06 + NOTICE_DELAY_PER_CALL;
    menu->Unk_06 = timer;
    if (timer < NOTICE_DELAY_END) {
        return;
    }

    script_index = get_byte_in_row(NOTICE_SCRIPT_ROW, NOTICE_SCRIPT_COLUMN).byte_value;
    chatbox_runScript_impl(notice_archive, script_index);
    menu->StateHandled = NOTICE_STEP_WAIT_CHATBOX;
}

/* battle_newVirusDataMessageStep_802C2D0: r5 = menu state object; r5, r6 and r7 are kept. */
Next battle_newVirusDataMessageStep_802C2D0(void) {
    u32 menu = R5, saved_r6 = R6, saved_r7 = R7;
    advance_new_virus_notice(G(S20364C0, menu), G(u16, A_TextScriptYouGotNewVirusData));
    R5 = menu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_advanceFade_802C328 ── */
enum {
    BATTLE_FADE_ID = 0xC, /* fade parameters to load */
    BATTLE_FADE_TIMER = 0x10,
    FADE_RUNNING = 1, /* value of the fade slot's active flag */
    STATE_AFTER_FADE_battle_advanceFade_802C328 = 8
};

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
u32 screen_fade_active_flag(void);

/* Start a screen fade; the values handed back by the fade routine are not needed. */
void call_set_screen_fade(u32 duration, u32 mode) {
    set_screen_fade(duration, mode, 0, 0, 0);
}

/* Start the battle's screen fade once, then move on when it has finished. */
static void advance_battle_fade(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        call_set_screen_fade(BATTLE_FADE_ID, BATTLE_FADE_TIMER);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    }

    if (screen_fade_active_flag() != FADE_RUNNING) {
        /* Set the entire state word, clearing the subphase and its init flag. */
        *(u32 *)state = STATE_AFTER_FADE_battle_advanceFade_802C328;
    }
}

Next battle_advanceFade_802C328(void) {
    advance_battle_fade(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetChipSelectStateByte_802C348 ── */
/* Clear the byte at offset 5 of the battle object (the header of a chip-select
 * entry). ASSUMPTION: the struct is BattleObject and offset 5 is its Param2 byte;
 * the summary does not name the struct, so confirm the field and its width (u8). */
static void clear_object_flag_byte(BattleObject *obj) {
    obj->Param2 = 0;
}

/* battle_resetChipSelectStateByte_802C348(object = R5, return address = LR). Clobbers R0 and the flags. */
Next battle_resetChipSelectStateByte_802C348(void) {
    clear_object_flag_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── setupNaviDisplay_802C34E ── */
/* ── Navi display layout and constants ────────────────────────────────────── */

/* The display struct at eS20364C0, layout as this function uses it. */
typedef struct NaviDisplay {
    u8 pad_00[4];
    u8 NaviType; /* selects the tile sheet and the portrait */
    u8 pad_05[1];
    u8 State;
    u8 pad_07[1];
    u8 unk_08;
    u8 pad_09[4];
    u8 unk_0D;
    u8 pad_0E[6];
    union {
        u32 Reward;
        u16 RewardHalves[2];
    }; /* at 0x14 */
    u8 pad_18[4];
    u32 unk_1C;
} NaviDisplay;

#define TILE_STAGING_BUF  0x2034B30u  /* unk_2034B30 – EWRAM staging for copied tile sheet */
#define PET_CHIP_VRAM     0x06014000u /* VRAM destination for 80h chip data */
#define PERMUTED_REC_DEST 0x030016B0u /* gfxIWRAMTransferBuffer – WRAM dest for permuted record */

enum {
    NAVI_DISPLAY_ACTIVE = 0xE2,   /* "displayed" sentinel kept in the display state */
    TILE_SHEET_BYTES = 0x36 * 16, /* size of one navi tile sheet */
    PET_CHIP_BYTES = 0x80,        /* size of the PET navi's 80h record */
    PERMUTED_RECORD_BYTES = 0x20  /* size of the PET navi's permuted record */
};

/* ── Register-form helpers (game functions without a typed C interface) ───── */

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill(u8 *dest, u32 count) {
    zero_fill_bytes_ZeroFillByByte(dest, count);
}

void eOWPlayerObject_setUnk04(u32 value);
/* generated wrapper: eStruct200A008_setUnk04 calls its typed function eOWPlayerObject_setUnk04 directly (C values, no guest registers) */
static inline void call_navi_struct_set_field4(u16 value) {
    eOWPlayerObject_setUnk04(value);
}

void set_ow_player_object_field06(u16 value);
/* generated wrapper: eStruct200A008_setUnk06 calls its typed function set_ow_player_object_field06 directly (C values, no guest registers) */
static inline void call_navi_struct_set_field6(u16 value) {
    set_ow_player_object_field06((u16)value);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_copy8(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_gfx(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_cur_pet_navi(void) {
    return read_cur_pet_navi().navi;
}

u32 indexed_80h_record_ptr(u32 index);
/* generated wrapper: getIndexed80hRecordPtr_8028164 calls its typed function indexed_80h_record_ptr directly (C values, no guest registers) */
static inline u32 call_indexed80h_record(u32 navi) {
    return indexed_80h_record_ptr(navi);
}

u32 permuted_record_address(u32 index);
/* generated wrapper: getPermutedRecord32_8028172 calls its typed function permuted_record_address directly (C values, no guest registers) */
static inline u32 call_permuted_record(u32 navi) {
    return permuted_record_address(navi);
}

/* ── Typed implementation ─────────────────────────────────────────────────── */

/* Build the navi display struct from the 12-byte record of the player's side,
 * then queue every associated GFX transfer (portrait, tile sheet, background,
 * extra sheet, and the two PET navi records).
 *
 *   records   : one record per battle side
 *   display   : the display struct to fill
 *   portraits : (source, VRAM destination, size) per navi type */
static void setup_navi_display(const Rec_setup_navi_display_entry *records, NaviDisplay *display,
                               const Rec_off_802C3FC *portraits) {
    const Rec_setup_navi_display_entry *record = &records[eToolkit.BattleStatePtr->PlayerSide];

    call_zero_fill((u8 *)display, sizeof(NaviDisplay));

    display->NaviType = record->unk_00;
    display->unk_08 = record->unk_01;
    display->unk_0D = record->unk_03;
    display->unk_1C = record->unk_04;
    display->Reward = record->unk_08;

    /* Hand both halves of the reward to the overworld struct */
    call_navi_struct_set_field4(display->RewardHalves[0]);
    call_navi_struct_set_field6(display->RewardHalves[1]);

    display->State = NAVI_DISPLAY_ACTIVE;

    /* Copy the type-specific tile sheet into the staging buffer */
    call_copy8(off_802C434[display->NaviType], TILE_STAGING_BUF, TILE_SHEET_BYTES);

    /* Queue the portrait of this navi type */
    const Rec_off_802C3FC *portrait = &portraits[display->NaviType];
    call_queue_gfx(portrait->unk_00, portrait->unk_04, portrait->unk_08);

    /* Queue the background tile transfer */
    call_queue_gfx(off_802C424.unk_00, off_802C424.unk_04, off_802C424.unk_08);

    /* Queue the extra tile sheet */
    call_queue_gfx(off_802C448.unk_00, off_802C448.unk_04, off_802C448.unk_08);

    /* Queue the current PET navi's 80h record */
    u32 chip = call_indexed80h_record(call_cur_pet_navi());
    call_queue_gfx(chip, PET_CHIP_VRAM, PET_CHIP_BYTES);

    /* Queue the current PET navi's permuted record */
    u32 permuted = call_permuted_record(call_cur_pet_navi());
    call_queue_gfx(permuted, PERMUTED_REC_DEST, PERMUTED_RECORD_BYTES);
}

/* ── Thin adapter ─────────────────────────────────────────────────────────── */

/* setupNaviDisplay_802C34E(r0 = per-side records) → (r4-r7 preserved)
 * The fixed addresses of the display struct and the portrait table become
 * typed pointers here. */
Next setupNaviDisplay_802C34E(void) {
    setup_navi_display(G(Rec_setup_navi_display_entry, R0), G(NaviDisplay, A_eS20364C0),
                       G(Rec_off_802C3FC, A_off_802C3FC));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelect_handleUpDownInput_802C460 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RowSpan clamp_row_span(s32 start, u32 length);
typedef struct {
    u32 start;
    u32 drawable;
    u32 length;
    bool c;
    bool v;
} call_battle_chipSelectClampRowSpan_802C490_result;
/* generated wrapper: battle_chipSelectClampRowSpan_802C490 calls its typed function clamp_row_span directly (C values, no guest registers) */
static inline call_battle_chipSelectClampRowSpan_802C490_result call_battle_chipSelectClampRowSpan_802C490(
    u32 r0, u32 length, u32 unused_r6) {
    RowSpan result = clamp_row_span((s32)r0, length);
    return (call_battle_chipSelectClampRowSpan_802C490_result){result.start, result.drawable, result.length, false,
                                                               false};
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline u32 call_call_sub_3005EBA_battle_chipSelect_handleUpDownInput_802C460(u32 x, u32 y, u32 background,
                                                                                    u32 tile, u32 width, u32 height) {
    return fill_background_rect(x, y, background, tile, width, height);
}

enum {
    WRAPPED_SPAN_COLUMN_OFFSET = 0x18, /* added to the start when the cursor is past the other position */
    STRIP_TOP_ROW = 2,
    STRIP_BACKGROUND = 3,
    STRIP_HEIGHT_battle_chipSelect_handleUpDownInput_802C460 = 0x12
};

typedef struct {
    u32 status; /* whether the span is drawable, or the fill's result */
    u32 tile;   /* tile used by the fill */
} ChipSelectStripResult;

/* When the chip-select cursor differs from the position in Unk_06, fills the background
 * strip between the two with tile 0, after clamping its column span.
 * Both incoming values are returned unchanged where nothing replaces them. */
static ChipSelectStripResult chip_select_handle_updown(const S20364C0 *chip_select, u32 status, u32 tile) {
    ChipSelectStripResult result = {status, tile};
    s32 previous_pos = (s8)chip_select->Unk_06;
    s32 cursor_pos = (s8)chip_select->ChipSelectCursorPos;
    s32 start_column, column_count;
    call_battle_chipSelectClampRowSpan_802C490_result span;

    if (previous_pos == cursor_pos) {
        return result;
    }

    if (previous_pos > cursor_pos) {
        column_count = previous_pos - cursor_pos;
        start_column = cursor_pos;
    } else {
        column_count = cursor_pos - previous_pos;
        start_column = previous_pos + WRAPPED_SPAN_COLUMN_OFFSET;
    }

    span = call_battle_chipSelectClampRowSpan_802C490(start_column, column_count, 0);
    result.status = span.drawable;
    if (span.drawable == 0) { /* nothing of the span is left after clamping */
        return result;
    }

    result.status = call_call_sub_3005EBA_battle_chipSelect_handleUpDownInput_802C460(
        span.start, STRIP_TOP_ROW, STRIP_BACKGROUND, 0, span.length,
        STRIP_HEIGHT_battle_chipSelect_handleUpDownInput_802C460);
    result.tile = 0;
    return result;
}

/* battle_chipSelect_handleUpDownInput_802C460: 0802C460-0802C490 THUMB */
Next battle_chipSelect_handleUpDownInput_802C460(void) {
    ChipSelectStripResult result = chip_select_handle_updown(G(S20364C0, R5), R2, R3);
    R2 = result.status;
    R3 = result.tile;
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectClampRowSpan_802C490 ── */
/* Last on-screen tile column (the screen is 30 tiles wide). */
#define ROW_LAST_COLUMN 0x1D

/* Shared tail (loc_802C4B2): hand back the "span is drawable" result. */
static u32 chip_select_span_result(u32 drawable) {
    return drawable;
}

/* Clip the span [start, start + length] to the visible columns. A span that
 * starts past the right edge or ends left of column 0 is rejected, leaving
 * start and length as they were (apart from a negative start of a rejected
 * span, which is still raised to 0). An empty clipped span is not drawable. */
RowSpan clamp_row_span(s32 start, u32 length) {
    s32 end = start + length;
    RowSpan span;

    span.start = start;
    span.length = length;
    span.drawable = 0;

    if (start <= ROW_LAST_COLUMN) {
        if (start < 0) {
            span.start = 0;
        }
        if (end >= 0) {
            if (end > ROW_LAST_COLUMN) {
                end = ROW_LAST_COLUMN;
            }
            span.length = end - span.start;
            if (span.length != 0) {
                span.drawable = 1;
            }
        }
    }

    span.drawable = chip_select_span_result(span.drawable);
    return span;
}

/* battle_chipSelectClampRowSpan_802C490(r0 = start column, r4 = length)
 *   -> r0 = start, r4 = length, r2 = drawable; C and V clear */
Next battle_chipSelectClampRowSpan_802C490(void) {
    RowSpan span = clamp_row_span((s32)R0, R4);
    R0 = span.start;
    R4 = span.length;
    R2 = span.drawable;
    SET_FLAGS_ADD(R2, 0);
    RETURN_TO_CALLER();
}

/* loc_802C4B2(r6 = drawable) -> r2; C and V clear. Pops the {r6,lr} pushed by the jumper. */
Next loc_802C4B2(void) {
    R2 = chip_select_span_result(R6);
    SET_FLAGS_ADD(R2, 0);
    RETURN_POP_FRAME(1u << 6);
}

/* ── blitTileBlockToRowBuffer_802C4B6 ── */
/* Copies a width x height block of 16-bit tile entries from the source into the
 * row buffer, one row at a time. The buffer holds 24 entries per row, and the
 * block starts at the given column and row. The source is read continuously. */

#define ROW_BUFFER_WIDTH 0x18 /* entries per buffer row */

/* Returns the source address just past the copied entries. Each loop runs at
 * least once, so width and height are expected to be non-zero.
 * The source is a plain address because the callers in other files pass it as a u32. */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height) {
    u16 *rowStart = unk_2034B30 + (column + row * ROW_BUFFER_WIDTH);
    u32 rowIndex = 0;

    do {
        u16 *dst = rowStart;
        u32 i = 0;
        do {
            *dst++ = *src++;
            i++;
        } while (i != width);

        rowStart += ROW_BUFFER_WIDTH;
        rowIndex++;
    } while (rowIndex != height);

    return src;
}

/* blitTileBlockToRowBuffer_802C4B6(r0 = column, r1 = row, r2 = src, r3 = width, r4 = height) -> r2 */
Next blitTileBlockToRowBuffer_802C4B6(void) {
    R2 = (uintptr_t)copy_tile_block_rows(R0, R1, G(u16, R2), R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_drawBattleTimerDigits_802C4E8 ── */
/* Five-big-digit timer display: converts a value to BCD and draws it as five
 * 1x2-tile digits in an M'SS"CC layout (the gaps in the x positions below hold
 * the separator tiles), capped at 9'59"99. Digit glyphs start at tile 0xA0,
 * two tiles per digit, drawn with palette (palette + 9). */

#define TIMER_CAP_BCD     0x95999 /* BCD-coded 9'59"99, largest shown value */
#define TIMER_DIGIT_TILE  0xA0    /* first digit glyph tile ("0" = 0xA0/0xA1) */
#define TIMER_DIGIT_COUNT 5

/* x position (in tiles) of each digit, least significant first -- the
 * original's table at 0x802C538; gaps at 0x0F/0x12 are the separators */
static const u8 timer_digit_x[TIMER_DIGIT_COUNT] = {0x14, 0x13, 0x11, 0x10, 0x0E};

/* register form: calls memory_bcd_8000D84 outside this file, which has no typed C interface yet */
static u32 to_bcd(u32 value) {
    R0 = value;
    GUEST_CALL(memory_bcd_8000D84);
    return R0;
}

/* register form: calls blitTileBlockToRowBuffer_802C4B6 outside this file (no
 * typed C interface yet); the callee takes the digit's two tile-map entries by
 * guest address, so they must sit in the original's stack slot (entry SP - 12),
 * and the original leaves the loop's r6 (that slot) and r7 (the x table) in
 * those registers for its callers. */
static void blit_digit_tiles(u32 x, u16 top_entry, u16 bottom_entry) {
    SP -= 12;
    ST16(SP, top_entry);
    ST16(SP + 2, bottom_entry);
    R0 = x;  /* column */
    R1 = 4;  /* row */
    R2 = SP; /* the two tile-map entries on the guest stack */
    R3 = 1;  /* one tile wide */
    R4 = 2;  /* two tiles tall */
    GUEST_CALL(blitTileBlockToRowBuffer_802C4B6);
    R6 = SP;             /* return-time r6 = the digit buffer slot */
    R7 = A_byte_802C538; /* return-time r7 = the digit x-position table */
    SP += 12;
}

/* Draw `time` (converted to BCD) as the five big timer digits, using palette
 * number (palette + 9) for the tile-map entries. */
void draw_timer(u32 time, u32 palette) {
    u32 digits = to_bcd(time);
    if ((s32)digits > TIMER_CAP_BCD) { /* signed compare, as the original */
        digits = TIMER_CAP_BCD;
    }

    /* tile-map entry base: palette (palette + 9) in bits 12-15,
     * first of the digit's two glyph tiles in the low bits */
    u32 entry_base = ((palette + 9) << 12) | TIMER_DIGIT_TILE;

    for (int i = 0; i < TIMER_DIGIT_COUNT; i++) {
        u32 entry = entry_base + (digits & 0xF) * 2;
        blit_digit_tiles(timer_digit_x[i], entry, entry + 1);
        digits >>= 4; /* next digit, up to the ten-minutes place */
    }
}

/* battle_drawBattleTimerDigits_802C4E8(r0 = time value, r1 = palette) -> r5 unchanged, r6/r7 left as by the loop */
Next battle_drawBattleTimerDigits_802C4E8(void) {
    draw_timer(R0, R1);
    RETURN_TO_CALLER();
}

/* ── decodePackedIdFields_802C54C ── */
/* Packed ID layout:
 *   0xFFFF            -> "none": kind 0xFF, low 0xFFFF, high unchanged
 *   bits 15..14 == 0  -> kind 0: low = bits 8..0, high = packed >> 9
 *   bits 15..14 != 0  -> kind = tag (1 or 2), or 3 for any other tag;
 *                        low = bits 13..0, high unchanged
 * The "high" value is passed in and returned unchanged on the paths
 * that do not write it. */
#define PACKED_ID_NONE         0xFFFF
#define PACKED_ID_TAG_SHIFT    14
#define PACKED_ID_PAYLOAD_MASK 0x3FFF
#define PACKED_ID_SUB_MASK     0x1FF
#define PACKED_ID_SUB_SHIFT    9
#define PACKED_ID_NONE_KIND    0xFF
#define PACKED_ID_KIND_ZERO    0
#define PACKED_ID_KIND_OTHER   3
#define PACKED_ID_TAG_KIND_A   1 /* tag 1 keeps its value as the kind */
#define PACKED_ID_TAG_KIND_B   2 /* tag 2 keeps its value as the kind */

PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in) {
    /* Sentinel: nothing to decode, high value untouched. */
    if (packed == PACKED_ID_NONE) {
        return (PackedIdFields){PACKED_ID_NONE_KIND, PACKED_ID_NONE, high_in};
    }

    u32 tag = packed >> PACKED_ID_TAG_SHIFT;

    /* Tag 0: a short field plus a high field taken from the upper bits. */
    if (tag == PACKED_ID_KIND_ZERO) {
        return (PackedIdFields){PACKED_ID_KIND_ZERO, packed & PACKED_ID_SUB_MASK, packed >> PACKED_ID_SUB_SHIFT};
    }

    /* Tags 1 and 2 keep their value as the kind; any other tag maps to 3. */
    u32 kind = (tag == PACKED_ID_TAG_KIND_A || tag == PACKED_ID_TAG_KIND_B) ? tag : PACKED_ID_KIND_OTHER;
    return (PackedIdFields){kind, packed & PACKED_ID_PAYLOAD_MASK, high_in};
}

/* decodePackedIdFields_802C54C(r0 = lr) -> r0, r1, r2 */
Next decodePackedIdFields_802C54C(void) {
    PackedIdFields fields = decode_packed_id_decodePackedIdFields_802C54C(R0, R2);
    R0 = fields.kind;
    R1 = fields.low;
    R2 = fields.high;
    RETURN_TO_CALLER();
}

/* ── battle_fillChipSelectRow_802C588 ── */
#define CHIP_SELECT_FIRST_TILE 0xC1E8u
#define CHIP_SELECT_ROW_LEN    0x2Au

/* Fill the chip-select row with consecutive tile values. */
void battle_fillChipSelectRow(u16 *dest) {
    u16 *row = (u16 *)(uintptr_t)dest;

    for (u32 i = 0; i < CHIP_SELECT_ROW_LEN; i++) {
        row[i] = CHIP_SELECT_FIRST_TILE + i;
    }
}

/* battle_fillChipSelectRow_802C588(r0 = dest) */
Next battle_fillChipSelectRow_802C588(void) {
    battle_fillChipSelectRow(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── chipFolder_ClearTilemapArea_802C59C ── */
/* Fill 42 halfwords (84 bytes) of tilemap memory at the destination with the blank-tile value 0x90C6.
 * The original leaves the destination register advanced past the area, but that register is
 * clobbered by contract, so the result is not returned. */
#define CHIP_FOLDER_BLANK_TILE  0x90C6
#define CHIP_FOLDER_CLEAR_COUNT 42

void chipFolder_clear_tilemap_area(u16 *tilemap) {
    for (u32 i = 0; i < CHIP_FOLDER_CLEAR_COUNT; i++) {
        tilemap[i] = CHIP_FOLDER_BLANK_TILE;
    }
}

/* chipFolder_ClearTilemapArea_802C59C(r0 = tilemap destination) */
Next chipFolder_ClearTilemapArea_802C59C(void) {
    chipFolder_clear_tilemap_area(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── textWindow_openDialog_802C5B0 ── */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline u32 call_blitTileBlockToRowBuffer_802C4B6_textWindow_openDialog_802C5B0(u32 column, u32 row, u16 *src,
                                                                                      u32 width, u32 height) {
    return (u32)(uintptr_t)copy_tile_block_rows(column, row, src, width, height);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Dialog text layout: where the glyph chunk is drawn and the block copied into the row buffer. */
enum {
    DIALOG_TEXT_GLYPH_CHUNK = 5,     /* glyph chunk index of the dialog text */
    DIALOG_TEXT_VRAM = 0x600BA80,    /* VRAM address the dialog text tiles are drawn to */
    DIALOG_TEXT_WIDTH = 0xA,         /* dialog text width */
    DIALOG_TEXT_PALETTE_OFFSET = 8,  /* palette offset of the dialog text */
    DIALOG_BLIT_X = 2,               /* block x offset in the row buffer */
    DIALOG_BLIT_Y = 0xC,             /* block y offset in the row buffer */
    DIALOG_BLIT_WIDTH = 0xA,         /* block width in halfwords */
    DIALOG_BLIT_HEIGHT = 2,          /* block height in halfwords */
    DIALOG_STACK_FRAME_BYTES = 0x88, /* stack depth at which the callees run */
};

/* Open the dialog window: record the window id in the toolkit's window state,
 * then render the dialog text and draw its tile block into the row buffer.
 * Returns what the row buffer blit returns. */
static u32 textWindow_openDialog(u32 windowId, u16 *textScript) {
    S200A220 *windowState = eToolkit.Unk200a220_Ptr;
    windowState->Unk_08 = windowId;

    render_text_entry(textScript, DIALOG_TEXT_GLYPH_CHUNK, A_unk_2035320, DIALOG_TEXT_VRAM, DIALOG_TEXT_WIDTH, 1,
                      A_dword_86B7AE0, DIALOG_TEXT_PALETTE_OFFSET);
    return call_blitTileBlockToRowBuffer_802C4B6_textWindow_openDialog_802C5B0(
        DIALOG_BLIT_X, DIALOG_BLIT_Y, dialog_panel_tiles, DIALOG_BLIT_WIDTH, DIALOG_BLIT_HEIGHT);
}

/* sub_802C5B0: opens the dialog window for the window id it is given */
Next textWindow_openDialog_802C5B0(void) {
    /* register form: the callees must run on the original's stack frame, which sits
     * 0x88 bytes below the entry SP (saved r4-r7/lr, the 0x70 buffer, the pushed r6),
     * so their stack traffic lands at the same addresses. */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SP -= DIALOG_STACK_FRAME_BYTES;
    u32 rowBufferCursor = textWindow_openDialog(R0, G(u16, A_TextScript8736D74));
    SP += DIALOG_STACK_FRAME_BYTES;
    R2 = rowBufferCursor;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── submenu_drawCounterPanel_802C5E6 ── */
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_sub_802C5E6(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    ZERO_VALUE_DIGIT_COUNT = 4, /* digit count used to place the number when the value is zero */
    LABEL_TEXT_ENTRY = 6,       /* text entry drawn for a nonzero value */
    NUMBER_TEXT_ENTRY_submenu_drawCounterPanel_802C5E6 = 1, /* text entry drawn for the number */
    LABEL_VRAM_DEST = 0x600BC40,
    NUMBER_VRAM_DEST = 0x600BA80,
    LABEL_WIDTH = 3,
    NUMBER_RIGHT_COLUMN = 10, /* the number's width is this minus its digit count */
    TEXT_LINES_submenu_drawCounterPanel_802C5E6 = 1,
    TEXT_PALETTE_OFFSET_submenu_drawCounterPanel_802C5E6 = 8,
    PANEL_COLUMN_submenu_drawCounterPanel_802C5E6 = 2,
    PANEL_ROW_submenu_drawCounterPanel_802C5E6 = 12,
    PANEL_WIDTH_submenu_drawCounterPanel_802C5E6 = 10,
    PANEL_HEIGHT_submenu_drawCounterPanel_802C5E6 = 2
};

/* Draws the counter panel for a value. A nonzero value is stored in the
 * toolkit's buffer and gets its label drawn first; zero counts as four digits.
 * The number is then drawn with a width based on its digit count, followed by
 * the panel's tile block. */
CounterPanelResult draw_counter_panel(u32 value, u16 *text_archive) {
    u32 digit_count;

    if (value == 0) {
        digit_count = ZERO_VALUE_DIGIT_COUNT;
    } else {
        /* The two extra conversion inputs only pass through to unused results. */
        u32 bcd_value = bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
        digit_count = call_countHexDigits_8000C5C_sub_802C5E6(bcd_value);

        /* Store the raw value in the toolkit's buffer, then draw the label. */
        S200A220 *buffer = eToolkit.Unk200a220_Ptr;
        buffer->Unk_08 = value;
        render_text_entry(text_archive, LABEL_TEXT_ENTRY, A_unk_20354E0, LABEL_VRAM_DEST, LABEL_WIDTH,
                          TEXT_LINES_submenu_drawCounterPanel_802C5E6, A_dword_86B7AE0,
                          TEXT_PALETTE_OFFSET_submenu_drawCounterPanel_802C5E6);
    }

    /* Draw the number, right-aligned by digit count. */
    RenderedText number = render_text_entry(text_archive, NUMBER_TEXT_ENTRY_submenu_drawCounterPanel_802C5E6,
                                            A_unk_2035320, NUMBER_VRAM_DEST, NUMBER_RIGHT_COLUMN - digit_count,
                                            TEXT_LINES_submenu_drawCounterPanel_802C5E6, A_dword_86B7AE0,
                                            TEXT_PALETTE_OFFSET_submenu_drawCounterPanel_802C5E6);

    /* Blit the tile block to the row buffer. */
    CounterPanelResult result;
    result.blit_result = (uintptr_t)copy_tile_block_rows(
        PANEL_COLUMN_submenu_drawCounterPanel_802C5E6, PANEL_ROW_submenu_drawCounterPanel_802C5E6, dialog_panel_tiles,
        PANEL_WIDTH_submenu_drawCounterPanel_802C5E6, PANEL_HEIGHT_submenu_drawCounterPanel_802C5E6);
    result.renderer_left_first = number.left_r6;
    result.renderer_left_second = number.left_r7;
    return result;
}

/* submenu_drawCounterPanel_802C5E6: draws the counter panel for r0; r5 is kept. */
Next submenu_drawCounterPanel_802C5E6(void) {
    u32 saved = R5;
    CounterPanelResult panel = draw_counter_panel(R0, G(u16, A_TextScript8736D74));
    R2 = panel.blit_result;
    R5 = saved;
    R6 = panel.renderer_left_first;
    R7 = panel.renderer_left_second;
    RETURN_TO_CALLER();
}

/* ── submenu_drawNumberPanel_802C646 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    ZERO_VALUE_DIGITS = 4, /* layout width used when the value is zero */

    NUMBER_TEXT_ENTRY = 6, /* script entry that prints the number */
    NUMBER_TEXT_WIDTH = 3,
    NUMBER_TEXT_VRAM = 0x600BC40,

    LABEL_TEXT_FIRST_ENTRY = 6, /* the label's script entry is this plus the digit count */
    LABEL_TEXT_MAX_WIDTH = 10,  /* the label's width is this minus the digit count */
    LABEL_TEXT_VRAM = 0x600BA80,

    TEXT_LINES = 1,
    TEXT_PALETTE_OFFSET = 8,

    PANEL_COLUMN = 2,
    PANEL_ROW = 12,
    PANEL_WIDTH = 10,
    PANEL_HEIGHT = 2
};

/* What the panel drawing leaves behind for the caller */

/* Draw a number with its label into VRAM, then blit the 10x2 tile block under it.
 * A zero value renders no new number text and is laid out as 4 digits wide. */
NumberPanel draw_number_panel(u16 *text_script, u32 value) {
    NumberPanel panel;
    u32 digits = ZERO_VALUE_DIGITS;

    if (value != 0) {
        u32 packed_digits = bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
        digits = count_hex_digits_countHexDigits_8000C5C(packed_digits);

        /* the number the text script prints */
        S200A220 *text_state = eToolkit.Unk200a220_Ptr;
        text_state->Unk_08 = value;

        render_text_entry(text_script, NUMBER_TEXT_ENTRY, A_unk_20354E0, NUMBER_TEXT_VRAM, NUMBER_TEXT_WIDTH,
                          TEXT_LINES, A_dword_86B7AE0, TEXT_PALETTE_OFFSET);
    }

    /* the script entry and width depend on how many digits there are */
    panel.label_text =
        render_text_entry(text_script, digits + LABEL_TEXT_FIRST_ENTRY, A_unk_2035320, LABEL_TEXT_VRAM,
                          LABEL_TEXT_MAX_WIDTH - digits, TEXT_LINES, A_dword_86B7AE0, TEXT_PALETTE_OFFSET);

    panel.blit_result =
        (uintptr_t)copy_tile_block_rows(PANEL_COLUMN, PANEL_ROW, dialog_panel_tiles, PANEL_WIDTH, PANEL_HEIGHT);

    return panel;
}

/* submenu_drawNumberPanel_802C646(r0 = number to show, r10 = toolkit) */
Next submenu_drawNumberPanel_802C646(void) {
    u32 saved_r5 = R5;
    NumberPanel panel = draw_number_panel(G(u16, A_TextScript8736D74), R0);
    R2 = panel.blit_result;
    R5 = saved_r5;
    R6 = panel.label_text.left_r6;
    R7 = panel.label_text.left_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawCounterDigitsToRow_802C6EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline void call_blitTileBlockToRowBuffer_802C4B6(u32 column, u32 row, u16 *src, u32 width, u32 height) {
    (u32)(uintptr_t) copy_tile_block_rows(column, row, src, width, height);
}

#define NUMBER_TILE_BANK 0x90A0u /* first tile index of the digit glyphs */
#define MAX_DRAWN_VALUE  0xB     /* values above this are clamped to 11 */

/*
 * Render a small number as tile glyphs and blit it into the row buffer.
 *
 * A scratch row is built on the guest stack (SP lowered by 0x1C):
 *   +0x00..+0x13  five u16 tile slots, each duplicated at +0x0A
 *   +0x14         the clamped value (spill slot, as in the original)
 * The slots are pre-filled with a blank tile pair, then digit glyphs are
 * written right-to-left over them.  Values >= 11 draw a single glyph taken
 * from a tile bank shifted 0x1000 indices further in; smaller values are
 * converted to packed BCD first and drawn digit by digit.
 */
void draw_value_as_tiles(u32 value, u32 entry_r4) {
    /* register form: the scratch row must live at the guest SP because
     * blitTileBlockToRowBuffer is handed that exact stack address (r2 = sp),
     * so SP is lowered and restored around the build instead of using a
     * plain C array. */
    SP -= 0x1C;

    u32 clamped = ((s32)value > (s32)MAX_DRAWN_VALUE) ? MAX_DRAWN_VALUE : value;
    ST32(SP + 0x14, clamped);

    /* Pre-fill every slot, both copies, with a blank tile pair. */
    u32 blank = NUMBER_TILE_BANK + 0x14;
    u32 slot = SP;
    for (s32 i = 0; i < 5; i++) {
        ST16(slot, blank);
        ST16(slot + 0xA, blank + 1);
        slot += 2;
    }

    u32 bank;
    u32 digits;
    s32 digit_count;
    if ((s32)clamped >= (s32)MAX_DRAWN_VALUE) {
        /* 11: a single glyph from the bank 0x1000 tile indices further in. */
        bank = NUMBER_TILE_BANK + (1u << 12);
        digits = MAX_DRAWN_VALUE;
        digit_count = 1;
    } else {
        digits = call_memory_bcdConvert(clamped); /* packed BCD value */
        digit_count = (s32)call_countHexDigits_8000C5C(digits);
        bank = NUMBER_TILE_BANK;
    }

    /* Write the digit glyphs right-to-left; each slot's second copy gets
     * the following tile (glyph + 1). */
    u32 dst = SP + 8;
    do {
        u32 glyph = (digits & 0xF) * 2 + bank;
        ST16(dst, glyph);
        ST16(dst + 0xA, glyph + 1);
        digits >>= 4;
        dst -= 2;
        digit_count--;
    } while (digit_count > 0);

    /* Blit the finished row: 16x6 area, five tile pairs, 2 rows apart. */
    call_blitTileBlockToRowBuffer_802C4B6(0x10, 6, G(u16, SP), 5, 2);

    SP += 0x1C;
    /* register form: the blit wrapper passes r4 = 2 as an argument and the
     * callee keeps it, so the guest's r4 is left at 2, while the original
     * pops its saved r4 back over it.  No wrapper returns r4, so typed C
     * has no way to obtain and restore the entry value. */
    R4 = entry_r4;
}

/* battle_drawCounterDigitsToRow_802C6EC(r0 = value to draw)
 * r4-r6 are callee-saved (the original pushes/pops them); r7 ends as the
 * blit helper leaves it. */
Next battle_drawCounterDigitsToRow_802C6EC(void) {
    draw_value_as_tiles(R0, R4);
    RETURN_TO_CALLER();
}

/* ── drawChipNameTileRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12;
} call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                           u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r7;
} call_blitTileBlockToRowBuffer_802C4B6_result_drawChipNameTileRow;
/* register form: generated wrapper: blitTileBlockToRowBuffer_802C4B6 has no typed C interface yet */
static inline call_blitTileBlockToRowBuffer_802C4B6_result_drawChipNameTileRow
call_blitTileBlockToRowBuffer_802C4B6_drawChipNameTileRow(u32 r0, u32 r1, Rec_byte_802C7EC *r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(blitTileBlockToRowBuffer_802C4B6);
    return (call_blitTileBlockToRowBuffer_802C4B6_result_drawChipNameTileRow){R5, R7};
}

/* Tile constants from the original's literal pool. */
#define CHIP_NAME_TILE_PAIR  0x91E4u    /* first of two consecutive tile numbers (second is +1) */
#define CHIP_NAME_LINE1_DEST 0x600BA80u /* destination for the first name line */
#define CHIP_NAME_LINE2_DEST 0x600BC80u /* destination for the second name line */

/* Draws one chip-name tile row. packed = (name table index << 8) | glyph.
 * caller_r1 is the caller's r1, passed to the final text draw as the original does. */
void draw_chip_name_tile_row(u32 packed, u32 caller_r1) {
    u32 name_index, name_ptr, glyph;
    Rec_byte_802C7EC *row_buf;

    /* register form: the 0x70-byte row buffer lives on the guest stack and is passed to
     * blitTileBlockToRowBuffer by address, so SP must be moved to place it. The 12 bytes
     * above it stand in for the original's saved r0/r1/buffer pushes, keeping callees at
     * the same stack depth. */
    SP -= 0x84;
    row_buf = G(Rec_byte_802C7EC, SP + 12);

    /* Look up the chip name text for this table index and draw it. */
    name_index = (packed >> 8) << 2;
    name_ptr = LD32(A_off_802C7C4 + name_index);
    glyph = packed & 0xFF;
    call_renderTextGfx_8045F8C(name_ptr, glyph, A_unk_2035320, CHIP_NAME_LINE1_DEST, 8, 1, A_dword_86B7AE0, 8);

    /* Blit the separator tiles into the first line. */
    call_blitTileBlockToRowBuffer_802C4B6_drawChipNameTileRow(2, 0xC, &byte_802C7EC, 9, 2);

    /* Build the two-tile pair in the row buffer and blit it into the second line. */
    ST16((u32)(uintptr_t)row_buf, CHIP_NAME_TILE_PAIR);
    ST16((u32)(uintptr_t)row_buf + 2, CHIP_NAME_TILE_PAIR + 1);
    call_blitTileBlockToRowBuffer_802C4B6_drawChipNameTileRow(0xB, 0xC, row_buf, 1, 2);

    /* Final text draw, with the caller's r1 restored as the original does. */
    call_renderTextGfx_8045F8C(A_TextScript86EF71C, caller_r1, A_unk_2035520, CHIP_NAME_LINE2_DEST, 1, 1,
                               A_dword_86B7AE0, 8);

    /* register form: releases the frame reserved above. */
    SP += 0x84;
}

/* drawChipNameTileRow: 0802C75C-0802C810 THUMB.
 * inputs: r0 r1 r10 lr; outputs: r2 r5 r6 r7 r8 r9 r10 r11 r12;
 * clobbers: nz c v r0 r1 r3 r4 lr; preserved: r5 r8 r9. */
Next drawChipNameTileRow(void) {
    /* The original pops r5 back on exit, and the calls clobber it, so keep the entry value. */
    u32 saved_r5 = R5;
    draw_chip_name_tile_row(R0, R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectRowTilemapBlock_802C810 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline void call_blitTileBlockToRowBuffer_802C4B6_battle_drawChipSelectRowTilemapBlock_802C810(u32 column,
                                                                                                      u32 row, u16 *src,
                                                                                                      u32 width,
                                                                                                      u32 height) {
    (u32)(uintptr_t) copy_tile_block_rows(column, row, src, width, height);
}

/* Each row index selects one of two 10-byte tile strips (A_off_802C82C table). */
#define CHIP_SELECT_BLIT_ORIGIN_X 2
#define CHIP_SELECT_BLIT_ORIGIN_Y 0xE
#define CHIP_SELECT_BLIT_WIDTH    0xA
#define CHIP_SELECT_BLIT_MODE     1

/* Draw the tile block for one chip-select row into the row buffer. */
void battle_drawChipSelectRowTilemapBlock(u32 row) {
    /* Table of tile strip pointers indexed by row */
    u16 *tile_strip = chip_select_row_tiles[row];
    call_blitTileBlockToRowBuffer_802C4B6_battle_drawChipSelectRowTilemapBlock_802C810(
        CHIP_SELECT_BLIT_ORIGIN_X, CHIP_SELECT_BLIT_ORIGIN_Y, tile_strip, CHIP_SELECT_BLIT_WIDTH,
        CHIP_SELECT_BLIT_MODE);
}

/* battle_drawChipSelectRowTilemapBlock_802C810(row from the first argument register)
 * The blit call leaves its own results in the output registers; nothing is rewritten here. */
Next battle_drawChipSelectRowTilemapBlock_802C810(void) {
    battle_drawChipSelectRowTilemapBlock(R0);
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectDrawMeterBlocks_802C85C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline void call_blitTileBlockToRowBuffer_802C4B6_battle_chipSelectDrawMeterBlocks_802C85C(u32 column, u32 row,
                                                                                                  u16 *src, u32 width,
                                                                                                  u32 height) {
    (u32)(uintptr_t) copy_tile_block_rows(column, row, src, width, height);
}

/* battle_chipSelectDrawMeterBlocks_802C85C: 0802C85C-0802C8B0 THUMB, bn6f asm03_0.s:14067 */

enum {
    METER_BLINK_FRAME_FLAG = 0x10, /* frame flag bit that selects the second tile set */
    SECOND_TILE_SET_OFFSET = 4,    /* byte offset of the second set in the tile-set table */
    METER_COLUMN = 10,
    METER_ROW = 4,
    METER_WIDTH = 4,
    METER_HEIGHT = 2
};

/* Draws the blinking meter blocks of the chip-select screen.
 * Does nothing while the pulse phase is zero. Otherwise it picks one of two
 * tile sets from a bit of the current frame flags and blits it into the row buffer.
 * Returns the current frame pointer if it drew, else previous_value unchanged. */
static u32 draw_meter_blocks(S20364C0 *chip_select, u32 previous_value) {
    if (chip_select->PulsePhase == 0) {
        return previous_value;
    }

    u16 *frame = eToolkit.CurFramePtr;
    u16 frame_flags = *frame;
    u32 table_offset = (frame_flags & METER_BLINK_FRAME_FLAG) ? SECOND_TILE_SET_OFFSET : 0;
    u16 *tile_blocks = meter_tile_sets[table_offset / sizeof(*meter_tile_sets)];

    call_blitTileBlockToRowBuffer_802C4B6_battle_chipSelectDrawMeterBlocks_802C85C(METER_COLUMN, METER_ROW, tile_blocks,
                                                                                   METER_WIDTH, METER_HEIGHT);
    return (uintptr_t)frame;
}

/* battle_chipSelectDrawMeterBlocks_802C85C(r5 = object, r10 = toolkit) -> r7 */
Next battle_chipSelectDrawMeterBlocks_802C85C(void) {
    R7 = draw_meter_blocks(G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── get_weightedRandomIndex ── */
/*
 * get_weightedRandomIndex: Picks a random index from a byte-weight table, weighted by each entry's value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802C8B0-0802C8D4
 * THUMB, bn6f asm03_0.s:14343). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_weightedRandomIndex_typed) */
static Next L_get_weightedRandomIndex(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r7 = R7, lr = LR;
    /* 0802C8B0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802C8B2: sub sp, sp, #0xc */
    SP = SP - 0xC;
    /* 0802C8B4: str r0, [sp] */
    ST32(SP, r0);
    /* 0802C8B6: str r1, [sp,#8] */
    ST32(SP + 8, r1);
    /* 0802C8B8: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R7) LR = (u32)0x802C8BC | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x802C8BC);
        SYNC_CHECK(0x802C8BC, R7);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802C8BC);
    }
    /* 0802C8BC: lsr r0, r0, #8 */
    r0 = (r0 >> 8);
    /* 0802C8BE: ldr r1, [sp,#8] */
    r1 = LD32(SP + 8);
    /* 0802C8C0: svc 6 */
    SWI(6);
    /* 0802C8C2: mov r0, #0 */
    r0 = 0;
    /* 0802C8C4: ldr r7, [sp] */
    r7 = LD32(SP);
L_0802C8C6:;
    /* 0802C8C6: ldrb r2, [r7,r0] */
    r2 = LD8(r7 + r0);
    /* 0802C8C8: sub r1, r1, r2 */
    {
        u32 a = r1, b = r2;
        r1 = a - b;
        if ((s32)a < (s32)b) {
            goto L_0802C8D0;
        }
    }
    /* 0802C8CA: blt loc_802C8D0 */
    /* 0802C8CC: add r0, #1 */
    r0 = r0 + 1;
    /* 0802C8CE: b loc_802C8C6 */
    goto L_0802C8C6;
L_0802C8D0:;
    /* 0802C8D0: add sp, sp, #0xc */
    SP = SP + 0xC;
    /* 0802C8D2: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void get_weightedRandomIndex_typed(u32 pointer, u32 total_sum) {
    R0 = pointer;
    R1 = total_sum;
    u32 return_address = LR;
    run(L_get_weightedRandomIndex);
    LR = return_address;
}

/*
 * get_weightedRandomIndex(r0 = pointer, r1 = total_sum) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next get_weightedRandomIndex(void) {
    get_weightedRandomIndex_typed(R0, R1);
    return DONE;
}

/* ── queue_popHalfword_802C8D4 ── */
/* Queue layout as this function uses it: the head index (index of the next entry to pop) is
 * FirstBattleTutorialStep, the tail index (one past the last queued entry) is Unk_0d, and the
 * halfword entries start at the TickCounter member. */

/* Pops the next halfword from the queue at 'queue' if it is not empty.
 * Returns the popped value, or 0 if the queue is empty. */
u32 queue_popHalfword(S20364C0 *queue) {
    u32 head = queue->FirstBattleTutorialStep;
    u32 tail = queue->Unk_0d;

    if (head >= tail) {
        return 0;
    }

    const u16 *entries = (const u16 *)&queue->TickCounter;
    u32 value = entries[head];
    queue->FirstBattleTutorialStep = head + 1;
    return value;
}

/* queue_popHalfword_802C8D4(r5 = queue) -> r0 */
Next queue_popHalfword_802C8D4(void) {
    R0 = queue_popHalfword(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getStateTableEntryPtr_802C8EA ── */
enum {
    STATE_TABLE_ENTRY_SIZE = 8, /* bytes per side's entry in dword_2036820 */
};

/* Find this side's entry in the battle state table.
 * Returns the table entry address and its byte offset in the table. */
typedef struct {
    u32 entry;       /* dword_2036820 + side_offset */
    u32 side_offset; /* PlayerSide * entry size */
} StateTableLookup;

static StateTableLookup find_state_table_entry(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 player_side = battle_state->PlayerSide;
    u32 side_offset = player_side * STATE_TABLE_ENTRY_SIZE;

    StateTableLookup lookup;
    lookup.entry = A_dword_2036820 + side_offset;
    lookup.side_offset = side_offset;
    return lookup;
}

/* battle_getStateTableEntryPtr_802C8EA: -> r0 = entry, r2 = offset */
Next battle_getStateTableEntryPtr_802C8EA(void) {
    StateTableLookup lookup = find_state_table_entry();
    R0 = lookup.entry;
    R2 = lookup.side_offset;
    RETURN_TO_CALLER();
}

/* ── battle_fillBattleResultRecord_802C8FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_802C8FA(void) {
    return get_battle_effects_GetBattleEffects();
}

BattleResultNibbles get_battle_result_nibbles(void);
/* generated wrapper: battle_getStateByteNibbles_800A832 calls its typed function get_battle_result_nibbles directly (C values, no guest registers) */
static inline u32 call_battle_getStateByteNibbles_800A832(void) {
    return get_battle_result_nibbles().low;
}

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter();
}

typedef struct {
    BattleObject *r0;
} call_battle_preUpdateAndGetPlayerObject_80103EC_result;
/* register form: generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC has no typed C interface yet */
static inline call_battle_preUpdateAndGetPlayerObject_80103EC_result call_battle_preUpdateAndGetPlayerObject_80103EC(
    void) {
    GUEST_CALL(battle_preUpdateAndGetPlayerObject_80103EC);
    return (call_battle_preUpdateAndGetPlayerObject_80103EC_result){G(BattleObject, R0)};
}

typedef struct {
    u32 r0, r1, r4, r7;
    bool c, v;
} call_sub_80AA8E0_result;
/* register form: generated wrapper: battle_rollRewardAndBonus_80AA8E0 has no typed C interface yet */
static inline call_sub_80AA8E0_result call_sub_80AA8E0(u16 *r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_rollRewardAndBonus_80AA8E0);
    return (call_sub_80AA8E0_result){R0, R1, R4, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r4, r7;
    bool c, v;
} call_battle_rollRandomChipDrop_result;
/* register form: generated wrapper: battle_rollRandomChipDrop has no typed C interface yet */
static inline call_battle_rollRandomChipDrop_result call_battle_rollRandomChipDrop(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_rollRandomChipDrop);
    return (call_battle_rollRandomChipDrop_result){R0, R4, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

static void flag_operands(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        *a = overflow ? 0x80000000u : 0xFFFFFFFFu;
        *b = overflow ? 0x80000000u : 1u;
    } else {
        *a = overflow ? 0x7FFFFFFFu : 0u;
        *b = overflow ? 1u : 0u;
    }
}

/* Writes the busting record at base (r0), using the toolkit (r10) for the battle state.
 * The record is always addressed through base, since the original does the same. */
busting_result busting_update(Rec_busting_update_base *base) {
    u32 value_r0, value_r1, count;
    bool carry, overflow;
    busting_result res;

    /* Byte 0: 0 when the effect bit (0x8) is off, else 1 or 2 from the nibble state. */
    if ((call_GetBattleEffects_sub_802C8FA() & 0x8) != 0) {
        u32 nibble_state = call_battle_getStateByteNibbles_800A832();
        if (nibble_state == 1) {
            base->unk_00 = 1;
        } else {
            base->unk_00 = 2;
        }
    } else {
        base->unk_00 = 0;
    }

    /* Word 4: unk40 value. Byte 1: busting level category from the battle state. */
    base->unk_04 = call_battle_getStateUnk40_800A704();
    {
        BattleState *battle_state = eToolkit.BattleStatePtr;
        base->unk_01 = battle_state->BustingLevelCategory;
    }

    if ((call_GetBattleEffects_sub_802C8FA() & 0x8) != 0) {
        /* Chip-drop roll: the first result goes to the record, the second is 0. */
        call_battle_rollRandomChipDrop_result roll = call_battle_rollRandomChipDrop(base->unk_01);
        base->unk_08 = roll.r0;
        base->unk_0A = 0;
        value_r0 = roll.r0;
        value_r1 = 0;
        carry = roll.c;
        overflow = roll.v;
    } else {
        /* Player object path: compute the slot pointer and call the update routine. */
        BattleObject *player = call_battle_preUpdateAndGetPlayerObject_80103EC().r0;
        u32 alliance = player->Alliance;
        u32 opposing = alliance ^ 1;
        BattleState *battle_state = eToolkit.BattleStatePtr;
        u16 *slot_base = G(u16, (uintptr_t)battle_state + (opposing << 3) + 0x4C);
        u32 slot_byte = LD8((uintptr_t)battle_state + opposing + 8);
        u32 hp = player->HP;
        u32 max_hp = player->MaxHP;
        call_sub_80AA8E0_result sub = call_sub_80AA8E0(slot_base, slot_byte, base->unk_01, hp, max_hp, alliance);
        base->unk_08 = sub.r0;
        base->unk_0A = sub.r1;
        value_r0 = sub.r0;
        value_r1 = sub.r1;
        carry = sub.c;
        overflow = sub.v;
    }

    /* Count the non-zero results. */
    count = 0;
    if (value_r0 != 0) {
        count++;
    }
    if (value_r1 != 0) {
        count++;
    }
    if (count != 0) {
        carry = false;
        overflow = false;
    }
    base->unk_03 = count;

    res.count = count;
    flag_operands(carry, overflow, &res.flags_a, &res.flags_b);
    return res;
}

/* battle_fillBattleResultRecord_802C8FA(r0 = base, r10 = toolkit) -> r2, c, v; r4 left by the callee;
 * r5-r7 and lr restored to their entry values. */
Next battle_fillBattleResultRecord_802C8FA(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_lr = LR;
    busting_result res = busting_update(G(Rec_busting_update_base, R0));
    R2 = res.count;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_checkTimerWindowSubstate_802C97E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2(void) {
    return battle_player_side();
}

u32 find_boss_on_opposing_side(u32 side);

enum {
    TIMER_WINDOW_NONE = 0,
    TIMER_WINDOW_UNDER_BEST_TIME = 1,
    TIMER_WINDOW_UNDER_TARGET_TIME = 2,
    NO_BOSS_FOUND = 0xFF
};

/* Classify the battle time against the opposing boss's two records.
 * Only set the beaten flag when at least one record is beaten. */
void check_timer_window(S20364C0 *battle_state) {
    u32 window = TIMER_WINDOW_NONE;
    u32 player_side = call_battle_getStateByte0d_800A7E2();
    u32 boss = find_boss_on_opposing_side(player_side);

    if (boss != NO_BOSS_FOUND) {
        if ((s32)battle_state->BattleTime < unk_20018C0[boss]) {
            window = TIMER_WINDOW_UNDER_TARGET_TIME;
        } else if ((s32)battle_state->BattleTime < battleBestTimes[boss]) {
            window = TIMER_WINDOW_UNDER_BEST_TIME;
        }

        if (window != TIMER_WINDOW_NONE) {
            battle_state->PulsePhase = 1;
        }
    }

    battle_state->ActorIndex = window;
}

Next battle_checkTimerWindowSubstate_802C97E(void) {
    check_timer_window(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateSlotBestRecords_802C9B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_updateSlotBestRecords_802C9B8(void) {
    return battle_get_chip_use_frame_counter();
}

u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_updateSlotBestRecords_802C9B8(void) {
    return battle_player_side();
}

u32 find_boss_on_opposing_side(u32 side);
/* generated wrapper: battle_findSpecificBossOnOpposingSide_802CA1E calls its typed function find_boss_on_opposing_side directly (C values, no guest registers) */
static inline u32 call_battle_findSpecificBossOnOpposingSide_802CA1E_battle_updateSlotBestRecords_802C9B8(u32 side) {
    return find_boss_on_opposing_side(side);
}

/* returned by the boss lookup when the opposing side has no matching boss */
enum { NO_BOSS_SLOT = 0xFF };

/* battle_updateSlotBestRecords_802C9B8: 0802C9B8-0802C9EA THUMB, bn6f asm03_0.s:14281
 * Looks up the boss slot on the opposing side of the player. If a boss is found, updates
 * the halfword best-time records for its slot.
 * A new time below the current record replaces both the current record and the best time.
 * Otherwise only the best time is replaced, and only if the new time is below it. */
void update_slot_best_records(void) {
    /* The time and the side are read before the boss lookup. */
    u32 time = call_battle_getStateUnk40_800A704_battle_updateSlotBestRecords_802C9B8();
    u32 playerSide = call_battle_getStateByte0d_800A7E2_battle_updateSlotBestRecords_802C9B8();
    u32 bossSlot = call_battle_findSpecificBossOnOpposingSide_802CA1E_battle_updateSlotBestRecords_802C9B8(playerSide);
    if (bossSlot == NO_BOSS_SLOT) {
        return;
    }

    u32 currentRecord = unk_20018C0[bossSlot];
    if ((s32)time < (s32)currentRecord) {
        unk_20018C0[bossSlot] = time;
        battleBestTimes[bossSlot] = time;
        return;
    }

    u32 bestTime = battleBestTimes[bossSlot];
    if ((s32)time < (s32)bestTime) {
        battleBestTimes[bossSlot] = time;
    }
}

/* Thin adapter: no register arguments, no register results, the function ends the routine. */
Next battle_updateSlotBestRecords_802C9B8(void) {
    update_slot_best_records();
    RETURN_TO_CALLER();
}

/* ── battle_syncEffectSlotBetweenBuffers_802C9EA ── */
u32 get_battle_effects_GetBattleEffects(void);
RandomChipResult pick_random_chip(u32 table);

enum {
    BATTLE_EFFECT_SYNC_SLOT = 0x8, /* battle effect bit that turns the copy on */
    EMPTY_SLOT_ID = 0xFFFF
};

/* One side's effect buffer, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 ChipTable; /* table the random chip is drawn from when the slot is empty */
    u8 pad_02[6];
    union {
        u32 Word; /* the whole slot, as copied between buffers */
        u16 ChipAndCode;
    } Slot;
} SideEffectSlot;

/* If the battle effect bit is set, copy the slot from the source buffer to the
 * destination buffer. If the source slot is empty, refill the destination slot
 * with a random chip. The buffers swap roles by loser side.
 * Values that a path does not change are passed in and handed back. */
EffectSlotSync sync_effect_slot(u32 leftover_a, u32 leftover_b, u32 *source_address, u32 *dest_address, bool carry_in,
                                bool overflow_in) {
    EffectSlotSync out;

    u32 effects = get_battle_effects_GetBattleEffects();
    out.picker = (RandomChipResult){0, BATTLE_EFFECT_SYNC_SLOT, leftover_a, leftover_b, false};
    out.carry = carry_in;
    out.overflow = overflow_in;

    if ((effects & BATTLE_EFFECT_SYNC_SLOT) == 0) {
        return out;
    }

    /* Buffers are swapped when the loser side is nonzero. */
    SideEffectSlot *source = (SideEffectSlot *)&unk_203526C;
    SideEffectSlot *dest = (SideEffectSlot *)&unk_2035260;
    *source_address = A_unk_203526C;
    *dest_address = A_unk_2035260;
    if (eToolkit.BattleStatePtr->LoserSide != 0) {
        source = (SideEffectSlot *)&unk_2035260;
        dest = (SideEffectSlot *)&unk_203526C;
        *source_address = A_unk_2035260;
        *dest_address = A_unk_203526C;
    }

    /* Copy the whole slot word from source to destination. */
    dest->Slot.Word = source->Slot.Word;

    if (source->Slot.ChipAndCode != EMPTY_SLOT_ID) {
        out.picker = (RandomChipResult){0, EMPTY_SLOT_ID, leftover_a, leftover_b, false};
        /* flags of comparing a smaller 16-bit id with the empty id */
        out.carry = false;
        out.overflow = false;
        return out;
    }

    /* Empty: pick a replacement chip. The picker's leftovers are part of the final state. */
    out.picker = pick_random_chip(dest->ChipTable);
    out.carry = out.picker.none_found;
    out.overflow = false;
    dest->Slot.ChipAndCode = out.picker.chip_and_code;
    return out;
}

Next battle_syncEffectSlotBetweenBuffers_802C9EA(void) {
    EffectSlotSync res = sync_effect_slot(R2, R3, &R6, &R7, CARRY_FLAG(), OVERFLOW_FLAG());
    R2 = res.picker.r2;
    R3 = res.picker.r3;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_findSpecificBossOnOpposingSide_802CA1E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_find_boss_on_opposing_side_info *call_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx) {
    u32 offset;
    Rec_find_boss_on_opposing_side_info *result =
        G(Rec_find_boss_on_opposing_side_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

enum {
    ENEMY_SLOTS_PER_SIDE = 4,
    BOSS_ACTOR_TYPE = 1,
    BOSS_VERSION = 2,
    BOSS_AI_INDEX_LIMIT = 0x14, /* boss AI indices are below this */
    NO_BOSS_FOUND_battle_findSpecificBossOnOpposingSide_802CA1E = 0xFF
};

/* Battle state, layout as this function uses it: the enemy ids of each side's slots. */
typedef struct {
    u8 pad_00[0x4C];
    u16 EnemyIds[2][ENEMY_SLOTS_PER_SIDE];
} BattleEnemySlots;

/* Enemy-slot lookup for the battle opponents of the given side (0 or 1).
 * Returns the boss's AI index minus 1, or 0xFF if none of the opposing side's slots
 * holds a matching boss. */
u32 find_boss_on_opposing_side(u32 side) {
    u32 opposing_side = side ^ 1;
    const BattleEnemySlots *battle = (const BattleEnemySlots *)eToolkit.BattleStatePtr;
    const u16 *enemy_ids = battle->EnemyIds[opposing_side];

    for (u32 slot = 0; slot < ENEMY_SLOTS_PER_SIDE; slot++) {
        Rec_find_boss_on_opposing_side_info *info = call_GetVerActorTyAndAIIdx_80182B4(enemy_ids[slot]);

        u8 version = info->unk_00;
        u8 actor_type = info->unk_01;
        u8 ai_index = info->unk_02;

        if (actor_type != BOSS_ACTOR_TYPE) {
            continue;
        }
        if (ai_index >= BOSS_AI_INDEX_LIMIT) {
            continue;
        }
        if (version != BOSS_VERSION) {
            continue;
        }

        return ai_index - 1;
    }
    return NO_BOSS_FOUND_battle_findSpecificBossOnOpposingSide_802CA1E;
}

/* battle_findSpecificBossOnOpposingSide_802CA1E(r0 = side, r10 = toolkit) -> r0 */
Next battle_findSpecificBossOnOpposingSide_802CA1E(void) {
    R0 = find_boss_on_opposing_side(R0);
    RETURN_TO_CALLER();
}

/* ── sound_pushRequest_802CA5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
/* generated wrapper: fifo_pushRecord16_8009FF8 calls its typed function fifo_push_record16 directly (C values, no guest registers) */
static inline void call_fifo_pushRecord16_8009FF8_sound_pushRequest_802CA5C(u32 word0, u32 word1, u32 word2,
                                                                            u32 word3) {
    fifo_push_record16(word0, word1, word2, word3);
}

/* Sound FIFO request packing. Each request is a 32-bit word built from the
 * signed slot byte of the requesting object, then sent with fixed
 * parameters 0xB200, 0, 0 to fifo_pushRecord16. */
#define SOUND_REQ_SLOT_BIAS  0xD
#define SOUND_REQ_SLOT_MASK  0x1FF
#define SOUND_REQ_COMMAND    0x15
#define SOUND_REQ_FIELD_MASK 0xFFFF00FFu
#define SOUND_REQ_FLAG_BIT   0x40000000u
#define SOUND_REQ_PARAM      0xB200u

static void sound_pushRequest(BattleObject *obj) {
    s32 slot = (s8)obj->Param3;
    u32 word = (slot << 3) + SOUND_REQ_SLOT_BIAS;
    word &= SOUND_REQ_SLOT_MASK;
    word <<= 16;
    word += SOUND_REQ_COMMAND;
    word &= SOUND_REQ_FIELD_MASK;
    word += SOUND_REQ_FLAG_BIT;
    call_fifo_pushRecord16_8009FF8_sound_pushRequest_802CA5C(word, SOUND_REQ_PARAM, 0, 0);
}

/* sound_pushRequest_802CA5C(r5 = requesting object) */
Next sound_pushRequest_802CA5C(void) {
    sound_pushRequest(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_redrawOnDirtyFlags_802CA82 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_player_object_end_unk04(void);
/* generated wrapper: eStruct200A008_getUnk04 calls its typed function read_player_object_end_unk04 directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_getUnk04(void) {
    return read_player_object_end_unk04();
}

u32 read_ow_player_unk06(void);
/* generated wrapper: eStruct200A008_getUnk06 calls its typed function read_ow_player_unk06 directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_getUnk06(void) {
    return read_ow_player_unk06();
}

PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in);
u32 dispatch_reward(u32 kind, u32 reward_value, u32 chip_code);

/* The caller's redraw state, which this function keeps intact across the rewards. */
typedef struct {
    u32 cursor;
    u32 tile;
    u32 status;
} RedrawState;

/* Applies the reward of one dirty flag if its packed ID is nonzero.
 * Returns the high field to feed into the next decode: unchanged when the flag is clear,
 * otherwise the decoded high field, replaced by 1 when the reward dispatch asks for it. */
static u32 apply_reward_if_dirty(u32 packedId, u32 high_in) {
    if (packedId == 0) {
        return high_in;
    }

    PackedIdFields fields = decode_packed_id_decodePackedIdFields_802C54C(packedId, high_in);
    u32 force_one_mask = dispatch_reward(fields.kind, fields.low, fields.high);

    return (fields.high & ~force_one_mask) | (1 & force_one_mask);
}

/* Checks both dirty-flag slots in order and applies the reward of each one that is set. */
static void apply_rewards_on_dirty_flags(u32 high_in) {
    high_in = apply_reward_if_dirty(call_eStruct200A008_getUnk04(), high_in);
    apply_reward_if_dirty(call_eStruct200A008_getUnk06(), high_in);
}

/* eStruct200A008_redrawOnDirtyFlags_802CA82: r2 seeds the first decode, r5-r7 are kept */
Next eStruct200A008_redrawOnDirtyFlags_802CA82(void) {
    RedrawState state = {R5, R6, R7};
    apply_rewards_on_dirty_flags(R2);
    R5 = state.cursor;
    R6 = state.tile;
    R7 = state.status;
    RETURN_TO_CALLER();
}

/* ── battle_applyRewardByType_802CAA6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_802CAA6(void) {
    return get_battle_effects_GetBattleEffects();
}

typedef struct {
    u32 low_nibble;
} call_battle_getStateByteNibbles_800A832_result_sub_802CAA6;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_sub_802CAA6
call_battle_getStateByteNibbles_800A832_sub_802CAA6(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_sub_802CAA6){R0};
}

/* GiveChips returns no documented result; its fields are the registers it leaves behind. */
typedef struct {
    u32 out_a, out_b, out_c, out_d, out_e, out_f;
} call_GiveChips_result;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result call_GiveChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result){R2, R3, R4, R5, R6, R7};
}

/* TakeChips: owned_count is the owned count left (or the empty sentinel), status is its status code. */
typedef struct {
    u32 owned_count, status, out_c, out_d;
} call_TakeChips_result;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result call_TakeChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result){R2, R3, R4, R7};
}

/* GiveZenny: status is its status code. */
typedef struct {
    u32 status, out_b, out_c, out_d, out_e, out_f;
} call_GiveZenny_result;
/* register form: generated wrapper: GiveZenny has no typed C interface yet */
static inline call_GiveZenny_result call_GiveZenny(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveZenny);
    return (call_GiveZenny_result){R2, R3, R4, R5, R6, R7};
}

/* GiveBugfrags: no documented result; the fields are the registers it leaves behind. */
u32 give_bugfrags(u32 amount);
/* generated wrapper: GiveBugfrags calls its typed function give_bugfrags directly (C values, no guest registers) */
static inline void call_GiveBugfrags(u32 amount) {
    give_bugfrags(amount);
}

/* Reward dispatch: the first argument selects what is granted. */
#define REWARD_CHIPS    0 /* chips, or a chip take on the battle-effect path */
#define REWARD_ZENNY    1
#define REWARD_NO_OP    2 /* nothing happens */
#define REWARD_BUGFRAGS 3

#define BATTLE_EFFECT_CHIP_BIT 0x8u /* GetBattleEffects bit that enables the chip check */
#define CHIP_STATE_GIVE        1    /* chips are given */
#define CHIP_STATE_TAKE        2    /* chips are taken */

#define KEEP_OUTPUT_FROM_CALLEE 0x00000000u
#define FORCE_OUTPUT_TO_ONE     0xFFFFFFFFu

/* Grants or takes a reward. Returns FORCE_OUTPUT_TO_ONE when nothing is granted and
 * the result must be 1. Otherwise returns KEEP_OUTPUT_FROM_CALLEE: the result is either
 * the callee's value (already set by its wrapper) or unchanged. */
u32 dispatch_reward(u32 kind, u32 reward_value, u32 chip_code) {
    if (kind == REWARD_CHIPS) {
        if (call_GetBattleEffects_sub_802CAA6() & BATTLE_EFFECT_CHIP_BIT) {
            u32 chip_state = call_battle_getStateByteNibbles_800A832_sub_802CAA6().low_nibble;
            if (chip_state == CHIP_STATE_GIVE) {
                call_GiveChips(reward_value, chip_code, 1);
                return KEEP_OUTPUT_FROM_CALLEE;
            }
            if (chip_state == CHIP_STATE_TAKE) {
                call_TakeChips(reward_value, chip_code, 1);
                return KEEP_OUTPUT_FROM_CALLEE;
            }
            return FORCE_OUTPUT_TO_ONE; /* no chips changed */
        }
        call_GiveChips(reward_value, chip_code, 1);
        return KEEP_OUTPUT_FROM_CALLEE;
    }

    if (kind == REWARD_ZENNY) {
        call_GiveZenny(reward_value);
        return KEEP_OUTPUT_FROM_CALLEE;
    }

    if (kind == REWARD_BUGFRAGS) {
        call_GiveBugfrags(reward_value);
        return KEEP_OUTPUT_FROM_CALLEE;
    }

    /* REWARD_NO_OP and unknown kinds: the result is left as it was on entry */
    return KEEP_OUTPUT_FROM_CALLEE;
}

/* battle_applyRewardByType_802CAA6(r0 = kind, r1 = argument, r2 = extra) -> r2 */
Next battle_applyRewardByType_802CAA6(void) {
    u32 force_output_to_one = dispatch_reward(R0, R1, R2);
    /* Read R2 only after the call, so a callee's value is kept when the mask is 0 */
    R2 = (R2 & ~force_output_to_one) | (1u & force_output_to_one);
    RETURN_TO_CALLER();
}

/* ── battle_setDamageTakenComparison ── */
enum {
    /* Damage-taken comparison results, stored in the returned code. */
    DAMAGE_CMP_LESS = 0,    /* first value < second value (signed) */
    DAMAGE_CMP_GREATER = 1, /* first value > second value (signed) */
    DAMAGE_CMP_TIE = 0xFF,  /* values are equal */

    /* Side codes recorded in the comparison block. */
    SIDE_CODE_PLAYER_SIDE_DIFFERS = 1, /* comparison result is not the player's side number */
    SIDE_CODE_PLAYER_SIDE_MATCHES = 2, /* comparison result is the player's side number */
    SIDE_CODE_TIE = 3                  /* both sides took the same damage */
};

/* Compares the two damage-taken values, saves them and the result in the
 * battle comparison block, and records the winner's side code there.
 * recordAddr is the caller's struct; its byte at +0x10 gets the result.
 * Returns the comparison result (DAMAGE_CMP_*). */
u32 set_damage_taken_comparison(u32 damageA, u32 damageB, Rec_set_damage_taken_comparison_recordAddr *recordAddr) {
    u32 result;
    u32 sideCode;
    u8 playerSide;

    /* Save both values as halfwords in the comparison block. */
    word_203EAD8 = damageA;
    word_203EADA = damageB;

    if (damageA == damageB) {
        result = DAMAGE_CMP_TIE;
    } else if ((s32)damageA < (s32)damageB) {
        result = DAMAGE_CMP_LESS;
    } else {
        result = DAMAGE_CMP_GREATER;
    }

    recordAddr->unk_10 = result;

    /* Side code: tie, or whether the player side matches the result. */
    sideCode = SIDE_CODE_TIE;
    if (result != DAMAGE_CMP_TIE) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        playerSide = battleState->PlayerSide;
        sideCode = (playerSide == result) ? SIDE_CODE_PLAYER_SIDE_MATCHES : SIDE_CODE_PLAYER_SIDE_DIFFERS;
    }
    dword_203EAD4.unk_03 = sideCode;

    /* Clear the block's remaining fields. */
    dword_203EAD0.unk_00 = 0;
    word_203EADC = 0;
    word_203EADE = 0;

    return result;
}

/* battle_setDamageTakenComparison(r0 = damageA, r1 = damageB, r5 = record) -> r2 */
Next battle_setDamageTakenComparison(void) {
    R2 = set_damage_taken_comparison(R0, R1, G(Rec_set_damage_taken_comparison_recordAddr, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updatePhaseState ── */
/* battle_updatePhaseState (0802CB78): flag the phase update as pending, run the
 * handler picked from the table by the current phase byte, then return the pending
 * flag (r0) and the byte at +7 (r1) as the original does. */
typedef struct {
    u32 r0;
    u32 r1;
} PhaseUpdateResult;

/* register form: the table handler is entered with r0 = phase, r1 = its table entry and
 * r5 = the phase block base, as the original sets them before bx r1. The original pops the
 * caller's r5 after the handler returns, so this helper saves it and restores it too. */
static void call_phase_handler(u32 handler_address, u32 phase) {
    u32 caller_r5 = R5;
    R0 = phase;
    R1 = handler_address;
    R5 = A_dword_203EAD0;
    GUEST_CALL_ADDR(handler_address);
    R5 = caller_r5;
}

static PhaseUpdateResult update_phase_state(void) {
    PhaseUpdateResult result;
    u32 phase_index;
    u32 handler_address;

    /* Mark the phase update as pending before the handler runs. */
    dword_203EAD4.unk_00 = 1;

    /* The table is indexed by the raw phase byte, exactly as the original does. */
    phase_index = dword_203EAD0.unk_00_u8;
    handler_address = off_802CB94[phase_index / sizeof(*off_802CB94)];
    call_phase_handler(handler_address, phase_index);

    result.r0 = dword_203EAD4.unk_00;
    result.r1 = dword_203EAD4.unk_03;
    return result;
}

Next battle_updatePhaseState(void) {
    PhaseUpdateResult result = update_phase_state();
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_setR5WordTo4_802CBA4 ── */
/* Layout of the state word: the low byte is the state, the three bytes above it are cleared.
 * The state value is a byte offset into a table of words, so 4 selects its second entry. */
enum { STATE_SECOND_ENTRY_STEPS_CLEARED = 4 };

/* Puts the state word into its second state and clears the three bytes that follow the state byte. */
static void store_four_at(u32 *state_word) {
    *state_word = STATE_SECOND_ENTRY_STEPS_CLEARED;
}

/* battle_setR5WordTo4_802CBA4(r5 = target address, lr = return) */
Next battle_setR5WordTo4_802CBA4(void) {
    store_four_at(G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByStateByte1_802CBAC ── */
/* Effect handlers reached through the table at A_off_802CBC0. The byte at object+1 selects the
 * entry (byte offsets 0, 4, 8). Each handler is a Thumb address with the low bit set. */

/* Calls the handler at the given code address. r0 = the kind byte, r1 = the handler address. */
/* register form: the callee reads r0 and r1 directly, and the call goes through a code address */
static void call_effect_handler(u32 kind, u32 handler) {
    R0 = kind;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Looks up and runs the effect handler for the object's kind byte. */
static void run_object_effect_handler(Rec_run_object_effect_handler_object *object) {
    u8 kind = object->unk_01;
    u32 handler = off_802CBC0[kind / sizeof(*off_802CBC0)];
    call_effect_handler(kind, handler);
}

/* battle_dispatchByStateByte1_802CBAC(r5 = object) -> returns to the caller.
 * The original's push/pop of lr is replaced by saving the caller's return address
 * and restoring it before returning. */
Next battle_dispatchByStateByte1_802CBAC(void) {
    u32 caller_lr = LR;
    run_object_effect_handler(G(Rec_run_object_effect_handler_object, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnKindEffect40AtObjectPos ── */
/* layout as this function uses it: a stepped object that spawns an effect at its position */
typedef struct {
    u8 unk_00;
    u8 State;
    u16 Counter;
    u8 pad_04[4];
    u16 PosX;
    u16 PosY;
} KindEffectSpawner;

enum { SPAWNED_EFFECT_KIND = 0x28, STATE_EFFECT_SPAWNED = 4 };

typedef struct {
    u32 extraCoord; /* extra argument: the Y position when swapped, else 0 */
    KindEffectResult dispatch;
} SpawnedKindEffect;

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

/* Spawn sub-effect kind 0x28 at the object's position. When the player side is
 * nonzero, the two position fields are swapped before the effect is dispatched.
 * Afterwards the object advances to the spawned state with its counter cleared. */
SpawnedKindEffect spawn_kindEffect40_at_object_pos(KindEffectSpawner *obj, bool entryOverflow) {
    u32 posX = obj->PosX;
    u32 posY = obj->PosY;
    u32 firstCoord = posX;
    u32 secondCoord = posY;
    SpawnedKindEffect spawned;

    spawned.extraCoord = 0;
    if (eToolkit.BattleStatePtr->PlayerSide != 0) {
        firstCoord = posY;
        secondCoord = posX;
        spawned.extraCoord = posY;
    }

    spawned.dispatch =
        dispatch_kind_effect(SPAWNED_EFFECT_KIND, firstCoord, secondCoord, spawned.extraCoord, entryOverflow);

    obj->State = STATE_EFFECT_SPAWNED;
    obj->Counter = 0;
    return spawned;
}

/* battle_spawnKindEffect40AtObjectPos: 0802CBCC-0802CBF2 THUMB, bn6f asm03_0.s:14872 */
Next battle_spawnKindEffect40AtObjectPos(void) {
    u32 object = R5, preserved6 = R6, preserved7 = R7;
    SpawnedKindEffect spawned = spawn_kindEffect40_at_object_pos(G(KindEffectSpawner, object), OVERFLOW_FLAG());
    R3 = spawned.dispatch.r3;
    R5 = object;
    R6 = preserved6;
    R7 = preserved7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByStateByte2_802CBF2 ── */
/* Jump-table dispatch (bn6f battle_dispatchByStateByte2_802CBF2, 0802CBF2-0802CC10).
 * The object's state byte is a byte offset into a table of three handlers:
 * start the timer, roll the random digit pair, then show the pair. */

void set_object_fields(Rec_set_object_fields_obj *obj);
u32 update_random_offsets(RandomPairObject *obj, u32 r4);
void update_timed_effect_sub_802CC50(TimedDigitsRecord *obj);

/* Byte offsets of the handlers in the table. */
enum { STATE_START_TIMER = 0, STATE_ROLL_DIGITS = 4, STATE_SHOW_DIGITS = 8 };

/* Runs the handler selected by the object's state byte. Only the digit-rolling
 * handler updates the carried value; the other states return it unchanged. */
u32 dispatch_state_handler_sub_802CBF2(Rec_dispatch_state_handler_obj *obj, RandomPairObject *object_addr,
                                       u32 carried_value) {
    switch (obj->unk_02) {
    case STATE_START_TIMER:
        set_object_fields((Rec_set_object_fields_obj *)obj);
        break;
    case STATE_ROLL_DIGITS:
        carried_value = update_random_offsets(object_addr, carried_value);
        break;
    case STATE_SHOW_DIGITS:
        update_timed_effect_sub_802CC50((TimedDigitsRecord *)obj);
        break;
    default:
        /* past the end of the table: out of domain */
        break;
    }
    return carried_value;
}

Next battle_dispatchByStateByte2_802CBF2(void) {
    dispatch_state_handler_sub_802CBF2(G(Rec_dispatch_state_handler_obj, R5), G(RandomPairObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_setByte5To60AndState4_802CC10 ── */
/* Timer and state values, going by the function's proposed name (digits: set timer and state). */
enum { DIGITS_TIMER_FRAMES = 60, DIGITS_STATE_AFTER_SET = 4 };

/* Starts the object's 60-frame timer (+5) and sets its state byte (+2) to 4. */
void set_object_fields(Rec_set_object_fields_obj *obj) {
    obj->unk_05 = DIGITS_TIMER_FRAMES;
    obj->unk_02 = DIGITS_STATE_AFTER_SET;
}

/* battle_setByte5To60AndState4_802CC10(r5 = object) */
Next battle_setByte5To60AndState4_802CC10(void) {
    set_object_fields(G(Rec_set_object_fields_obj, R5));
    RETURN_TO_CALLER();
}

/* ── digits_tickRandomPair_802CC1A ── */
PositiveRngResult step_positive_rng(void);
void update_shared_field(u32 first, u32 second);

enum {
    RNG_MODULUS = 0x270E,   /* random numbers are kept below this */
    STATE_TIMER_EXPIRED = 8 /* state entered when the countdown ends */
};

/* Count down the timer. While it runs, roll a new pair of random numbers; when it
 * expires, move to the next state. Either way, publish the stored pair.
 * Returns the last raw RNG value, or the value passed in if the timer expired. */
u32 update_random_offsets(RandomPairObject *obj, u32 carried_value) {
    /* the callers pass the object's address as a number */
    RandomPairObject *object = obj;

    if (--object->Timer == 0) {
        object->StateAndPhase = STATE_TIMER_EXPIRED;
    } else {
        u32 random = step_positive_rng().value;
        carried_value = random;
        object->FirstNumber = (random & 0xFFFF) % RNG_MODULUS;
        object->SecondNumber = (random >> 16) % RNG_MODULUS;
    }

    update_shared_field(object->FirstNumber, object->SecondNumber);
    return carried_value;
}

Next digits_tickRandomPair_802CC1A(void) {
    u32 object = R5;
    update_random_offsets(G(RandomPairObject, object), R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_digitsStorePairTimed_802CC50 ── */

enum { TIMER_STEP_NOT_STARTED = 0, TIMER_STEP_COUNTING = 4, DISPLAY_FRAMES = 0x78, STATE_EXPIRED = 8 };

void update_shared_field(u32 first, u32 second);

/* Per-object countdown, called once per frame. When the timer runs out, the
 * object switches to the expired state and its step fields are cleared.
 * Otherwise it stores the object's coordinate pair again, swapped when the
 * player's side is nonzero. */
void update_timed_effect_sub_802CC50(TimedDigitsRecord *obj) {
    TimedDigitsRecord *record = obj;

    /* A timer that has not been started yet is loaded first. */
    if (record->TimerStep == TIMER_STEP_NOT_STARTED) {
        record->Timer = DISPLAY_FRAMES;
        record->TimerStep = TIMER_STEP_COUNTING;
    }

    if (--record->Timer == 0) {
        record->State = STATE_EXPIRED;
        record->StepWord = 0;
        return;
    }

    u32 first = record->X;
    u32 second = record->Y;

    /* The player's side decides whether the axes are swapped. */
    if (eToolkit.BattleStatePtr->PlayerSide != 0) {
        u32 swap = first;
        first = second;
        second = swap;
    }

    update_shared_field(first, second);
}

/* battle_digitsStorePairTimed_802CC50 (r5 = object, r10 = toolkit) */
Next battle_digitsStorePairTimed_802CC50(void) {
    u32 object = R5;
    update_timed_effect_sub_802CC50(G(TimedDigitsRecord, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_stateDelayTick ── */
/* object_stateDelayTick: 0802CC8C-0802CCAE, bn6f asm03_0.s:15002.
 * Object state machine step: while the object's phase byte is zero, run the
 * state-marker setup once and arm a 30-tick delay. Each call counts the delay
 * down; when it reaches zero, the object's state word becomes 8. */

void set_byte_2036847_for_state(Rec_set_byte_2036847_for_state_block *block);

enum { PHASE_NOT_STARTED = 0, PHASE_COUNTING = 4, DELAY_TICKS = 30, STATE_AFTER_DELAY = 8 };

/* Returns the address of the state-marker block if the setup ran on this tick,
 * else the value passed in, unchanged. */
u32 object_state_delay_tick(Rec_object_state_delay_tick_object *object,
                            Rec_set_byte_2036847_for_state_block *marker_block, u32 marker_block_address) {
    /* First tick of this phase: set up the state marker and start the delay. */
    if (object->unk_02 == PHASE_NOT_STARTED) {
        set_byte_2036847_for_state(marker_block);
        marker_block_address = A_byte_2036840;
        object->unk_05 = DELAY_TICKS;
        object->unk_02 = PHASE_COUNTING;
    }

    /* Count the delay down by one tick; when it expires, advance the object's state word. */
    if (--object->unk_05 == 0) {
        object->unk_00 = STATE_AFTER_DELAY;
    }

    return marker_block_address;
}

/* object_stateDelayTick(r5 = object) -> r2 */
Next object_stateDelayTick(void) {
    R2 = object_state_delay_tick(G(Rec_object_state_delay_tick_object, R5),
                                 G(Rec_set_byte_2036847_for_state_block, A_byte_2036840), R2);
    RETURN_TO_CALLER();
}

/* ── battle_clearPhaseFlagByte4_802CCAE ── */
/* Clear the phase-flag byte at offset 4 of the struct pointed to by base.
 * The original stores 0 there (and sets N/Z from the zero it moved into r0,
 * but those are clobbered by contract). */
static void clear_phase_flag_byte4(Rec_clear_phase_flag_byte4_base *base) {
    base->unk_04 = 0;
}

/* battle_clearPhaseFlagByte4_802CCAE(r5 = struct pointer) */
Next battle_clearPhaseFlagByte4_802CCAE(void) {
    clear_phase_flag_byte4(G(Rec_clear_phase_flag_byte4_base, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ClearAllianceTargetSlotIfSelf_802CDD0 ── */
/* Clears the alliance's target slot if it points at this battle object.
 * Alliance 0 uses the base slot; any other alliance uses the slot 0xC bytes later. */
void clear_alliance_target_slot_if_self(BattleObject *battle_object) {
    Rec_dword_203CFB0 *target_slot = dword_203CFB0;
    if (battle_object->Alliance != 0) {
        target_slot += 1;
    }
    if (target_slot->unk_08 == battle_object) {
        target_slot->unk_08 = 0;
    }
}

/* battle_ClearAllianceTargetSlotIfSelf_802CDD0(r5 = battle object) */
Next battle_ClearAllianceTargetSlotIfSelf_802CDD0(void) {
    clear_alliance_target_slot_if_self(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_DetachFromAllianceSlot_802CDE6 ── */
/* Detach a battle object from its alliance slot. Alliance 0 uses the slot at +0x0C
 * of the table, other alliances use the table base. The slot is cleared only if it
 * still holds this object. */
void detach_from_alliance_slot(BattleObject *battle_object) {
    Rec_dword_203CFB0 *slot = dword_203CFB0;
    if (battle_object->Alliance == 0) {
        slot += 1;
    }
    if (slot->unk_04 != battle_object) {
        return;
    }
    slot->unk_04 = 0;
    slot->unk_08 = 0;
}

Next battleObject_DetachFromAllianceSlot_802CDE6(void) {
    detach_from_alliance_slot(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── wrapCountersAt203CFB0ToU16_802CDFE ── */
/* Shift the two 32-bit counters at dword_203CFB0 and dword_203CFB0+0xC left by 16 bits,
 * keeping their low halves in the upper half-word. Returns nothing; r0/r1 are clobbered. */
void wrap_counters_to_u16(void) {
    Rec_dword_203CFB0 *counter_a_addr = dword_203CFB0;
    u32 counter_a = counter_a_addr->unk_00;
    counter_a_addr->unk_00 = counter_a << 16;

    Rec_dword_203CFB0 *counter_b_addr = counter_a_addr + 1;
    u32 counter_b = counter_b_addr->unk_00;
    counter_b_addr->unk_00 = counter_b << 16;
}

/* wrapCountersAt203CFB0ToU16_802CDFE: no inputs beyond lr, no outputs. */
Next wrapCountersAt203CFB0ToU16_802CDFE(void) {
    wrap_counters_to_u16();
    RETURN_TO_CALLER();
}

/* ── battleObject_accumulateFinalDamageUpperBound_802CE10 ── */
/* Final-damage upper-bound record, 0xC bytes each, at A_dword_203CFB0:
 *   +0  u16  upper bound on final damage
 *   +2  u16  bonus added to the damage when the owner is hit
 *   +8  u32  owning battle object
 * Alliance 0 uses the first record; any other alliance uses the second. */
#define DAMAGE_RECORD_SIZE 0xC

struct DamageAccumulation accumulate_final_damage_upper_bound(u32 damage, BattleObject *battle_object) {
    struct DamageAccumulation result;
    Rec_dword_203CFB0 *record = dword_203CFB0;

    if (battle_object->Alliance != 0) {
        record += 1;
    }

    result.owner = record->unk_08;
    if (battle_object == result.owner) {
        /* The owner's own bonus is added straight to the damage. */
        damage += record->unk_02;
    } else {
        /* Otherwise the record keeps the highest damage seen so far. */
        u32 bound = record->unk_00_u16;
        if (damage > bound) {
            record->unk_00_u16 = damage;
        }
    }

    result.damage = damage;
    return result;
}

Next battleObject_accumulateFinalDamageUpperBound_802CE10(void) {
    struct DamageAccumulation result = accumulate_final_damage_upper_bound(R0, G(BattleObject, R5));
    R0 = result.damage;
    R2 = result.owner;
    RETURN_TO_CALLER();
}

/* ── checkBattleOrderMatch_802CE30 ── */
/* Returns 1 if the battle-order slot for this object's side names this object
 * and has a non-zero follow-up field, else 0. Alliance 0 uses the second slot
 * (+0xC). */
u32 battle_order_matches(BattleObject *object) {
    Rec_dword_203CFB0 *slot = dword_203CFB0;
    if (object->Alliance == 0) {
        slot += 1;
    }
    if (slot->unk_04 != object) {
        return 0;
    }
    if (slot->unk_08 == 0) {
        return 0;
    }
    return 1;
}

/* checkBattleOrderMatch_802CE30(r5 = object) -> r0 = 1 or 0, flags from r0 */
Next checkBattleOrderMatch_802CE30(void) {
    R0 = battle_order_matches(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── zeroFill_802CE54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 fill_result_a, fill_result_b;
    bool c, v;
} call_ZeroFillByWord_result_zeroFill_802CE54;

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_802CE54(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the fixed work block at unk_2036720. */
enum { WORK_BLOCK_SIZE = 0x20 };

/* Clear the 0x20-byte block at unk_2036720 (a word-aligned fill of 0x20 bytes).
 * The original leaves r2/r3 as ZeroFillByWord returns them, so nothing is returned here. */
static void clear_work_block(void) {
    call_ZeroFillByWord_zeroFill_802CE54(A_unk_2036720, WORK_BLOCK_SIZE);
}

/* zeroFill_802CE54: clears the work block. Returns nothing; r2 comes from the callee. */
Next zeroFill_802CE54(void) {
    clear_work_block();
    RETURN_TO_CALLER();
}

/* ── battle_getStoryFlagFromBattleState_802CE60 ── */
/* One row of the story-flag table, layout as this function uses it (rows are 0x10 bytes). */
typedef struct {
    u16 Flag;
    u8 pad_02[14];
} StoryFlagEntry;

/* Return the first halfword of a story-flag table row.
 * The row is the caller's value flipped by the player's side. */
u16 story_flag_from_battle_state(u32 caller_value) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 player_side = battle_state->PlayerSide;
    u32 row = caller_value ^ player_side;
    StoryFlagEntry *entries = (StoryFlagEntry *)&unk_2036720;
    return entries[row].Flag;
}

/* battle_getStoryFlagFromBattleState_802CE60(r0 = caller value, r10 = toolkit) -> r0 */
Next battle_getStoryFlagFromBattleState_802CE60(void) {
    R0 = story_flag_from_battle_state(R0);
    RETURN_TO_CALLER();
}

/* ── getTable2036720EntryFields_802CE78 ── */
/* Table at unk_2036720 holds 16-byte rows. Fields of one row, by offset. */
enum { TABLE_ROW_BYTES = 16 };
_Static_assert(sizeof(S2036720) == TABLE_ROW_BYTES, "S2036720 must be one table row");

/* Read the fields of row `index` in the table at unk_2036720. */
TableEntryFields read_table_entry(u32 index) {
    S2036720 *entry = &(&unk_2036720)[index];
    TableEntryFields fields;
    fields.hw_00 = entry->Unk_00;
    fields.hw_02 = entry->Unk_02;
    fields.word_04 = entry->Unk_04;
    fields.word_08 = entry->Unk_08;
    return fields;
}

/* getTable2036720EntryFields_802CE78(r0 = row index) -> r0 r1 r2 r3
 * r0 = hw_00, r1 = word_04, r2 = hw_02, r3 = word_08. No flags are set. */
Next getTable2036720EntryFields_802CE78(void) {
    TableEntryFields fields = read_table_entry(R0);
    R0 = fields.hw_00;
    R1 = fields.word_04;
    R2 = fields.hw_02;
    R3 = fields.word_08;
    RETURN_TO_CALLER();
}

/* ── battle_setAllianceRecord_802CE8A ── */
/* Fill in the record belonging to the battle object's alliance (side) with
 * the four given values and a pointer back to the object. */
void set_alliance_record(BattleObject *object, u16 value0, u32 value4, u16 value2, u32 valueC) {
    S2036720 *record = &unk_2036720 + object->Alliance;

    record->Unk_00 = value0;
    record->Unk_04 = value4;
    record->Unk_02 = value2;
    record->Unk_08 = (uintptr_t)object;
    record->Unk_0c = valueC;
}

/* battle_setAllianceRecord_802CE8A(r0 = battle object, r1, r2, r3, r4 = record values)
 * r5 is listed as an output, but the original restores it, so it stays untouched. */
Next battle_setAllianceRecord_802CE8A(void) {
    set_alliance_record(G(BattleObject, R0), R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_clearImpactSlot ── */
#define IMPACT_SLOT_SIZE 0x10

/* Free an impact slot: zero its fields and, if an object is linked to it,
 * set that object's byte +5 and unlink it.
 * Returns 1 if an object was unlinked, else the passed-in value unchanged. */
u32 clear_impact_slot(u32 slotIndex, u32 unlinked) {
    ImpactSlot *slot = (ImpactSlot *)&unk_2036720 + slotIndex;
    Rec_clear_impact_slot_linkedObject *linkedObject;

    slot->unk_00 = 0;
    slot->unk_04 = 0;
    slot->unk_02 = 0;
    slot->unk_08 = 0;

    linkedObject = slot->LinkedObject;
    if (linkedObject != NULL) {
        linkedObject->unk_05 = 1;
        slot->LinkedObject = NULL;
        unlinked = 1;
    }
    return unlinked;
}

/* battle_clearImpactSlot(r0 = slot index) -> r1 = 0, r2; C/V from the slot address addition */
Next battle_clearImpactSlot(void) {
    R2 = clear_impact_slot(R0, R2);
    R1 = 0;
    SET_FLAGS_ADD(A_unk_2036720, R0 * IMPACT_SLOT_SIZE);
    RETURN_TO_CALLER();
}

/* ── runPendingHandlerForEntryPair_802CEC8 ── */
u32 clear_impact_slot(u32 slotIndex, u32 r2);

enum { IMPACT_SLOT_BYTES = 0x10 };

/* One slot of the impact-effect table, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    Rec_clear_pending_entry_entry *entry;
    u8 pad_0C[4];
} PendingImpactSlot;

/* Clear the impact slot of one pending entry, if the entry exists and its
 * busy halfword is zero (no handler still running). Returns the value carried
 * from one slot clear to the next, unchanged when nothing is cleared. */
static u32 clear_pending_entry(Rec_clear_pending_entry_entry *entry, u32 carried) {
    if (entry == NULL) {
        return carried;
    }
    if (entry->unk_24 != 0) {
        return carried;
    }
    return clear_impact_slot(entry->unk_16, carried);
}

/* Process the first two slots of the impact-effect table. Returns the second
 * slot's address. */
static u32 run_pending_handlers_for_entry_pair(PendingImpactSlot *slots, u32 carried) {
    carried = clear_pending_entry(slots[0].entry, carried);
    clear_pending_entry(slots[1].entry, carried);

    return A_unk_2036720 + IMPACT_SLOT_BYTES;
}

/* runPendingHandlerForEntryPair_802CEC8: inputs lr, outputs r4 */
Next runPendingHandlerForEntryPair_802CEC8(void) {
    R4 = run_pending_handlers_for_entry_pair(G(PendingImpactSlot, A_unk_2036720), R2);
    RETURN_TO_CALLER();
}

/* ── hiveBlockHappensHere_802CEF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag(BattleObject *battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object).flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_hiveBlockHappensHere_802CEF4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

TableEntryFields read_table_entry(u32 index);
/* generated wrapper: getTable2036720EntryFields_802CE78 calls its typed function read_table_entry directly (C values, no guest registers) */
static inline u32 call_getTable2036720EntryFields_802CE78(u32 index) {
    return read_table_entry(index).hw_00;
}

AIDataFlags read_ai_data_flags(BattleObject *battle_object);
/* generated wrapper: GetAIData_Unk_44_Flag calls its typed function read_ai_data_flags directly (C values, no guest registers) */
static inline u32 call_GetAIData_Unk_44_Flag(BattleObject *battle_object) {
    return read_ai_data_flags(battle_object).flags;
}

AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIData_Unk_44_Flag calls its typed function set_ai_data_flags directly (C values, no guest registers) */
static inline void call_SetAIData_Unk_44_Flag(u32 flag_bits, BattleObject *battle_object) {
    set_ai_data_flags(flag_bits, battle_object);
}

/* hiveBlockHappensHere_802CEF4
 * Evaluates a hive/antitarget collision and updates the AI flags/collision
 * damage buffer on a hive-block outcome. */

#define FLAG_HIVE_UP        0x00200000u
#define FLAG_HIVE_ACTIVE    0x00000800u
#define FLAG_AI_44_DONE     0x00008200u
#define FLAG_HIGH_OBJ_BITS  0xFF800000u
#define FLAG_HIVE_BROKEN    0x00000200u
#define FLAG_HIVE_REBUILT   0x00008000u
#define FLAG_ANTISWORD      0x00000400u
#define FLAG_SWORD_HIT      0x00002000u
#define FLAG_HIVE_INTACT    0x00020000u
#define MASK_OBJ_FLAGS2_CLR 0x000301BEu
#define MASK_COLL_HIVE_CLR  0x00000040u

#define ALLIANCE_TYPE_HIVE_BB   0xBB
#define ALLIANCE_TYPE_OTHER     0x157
#define ALLIANCE_TYPE_ANTISWORD 0xBC

static void clear_collision_damage(CollisionData *c) {
    Rec_clear_collision_damage_panel *panel =
        G(Rec_clear_collision_damage_panel, (u32)(uintptr_t)c + oCollisionData_PanelDamage1);
    panel->unk_00 = 0;
    panel->unk_02 = 0;
    panel->unk_04 = 0;
    panel->unk_06 = 0;
    panel->unk_08 = 0;
    c->MoodDamage = 0;
    c->MoodHitAccumulator = 0;
    c->CounterHealHits = 0;
    ST32((u32)(uintptr_t)c + 0x74, 0);
    c->HitModifierFinal = 0;
    c->StatusEffectFinal = 0;
    ST16((u32)(uintptr_t)c + 0xA4, 0);
    c->ParalyzeTimer = 0;
    c->HitInvulTimer = 0;
    c->HitStunTimer = 0;
    c->FlagsFromCollision = c->FlagsFromCollision & ~MASK_COLL_HIVE_CLR;
    c->ObjectFlags2 = c->ObjectFlags2 & ~MASK_OBJ_FLAGS2_CLR;
}

void hive_block(BattleObject *object) {
    CollisionData *c = object->CollisionDataPtr;

    /* --- Hive-up path: riskyhoney panel -- */
    u32 f48 = call_GetAIDataUnk0x48Flag(object);
    if ((f48 & FLAG_HIVE_UP) != 0 && c->PanelDamage2 == 0) {
        Rec_hive_block_p *p = G(Rec_hive_block_p, (uintptr_t)c + oCollisionData_PanelDamage1);
        u32 or_dmg = p->unk_00 | p->unk_04 | p->unk_06 | p->unk_08;
        if (or_dmg != 0) {
            AIAttackVars *aidata = G(AIAttackVars, (uintptr_t)object->AIDataPtr + 0xA0);
            aidata->ScratchVarWord = 1;
            (void)call_PlaySoundEffect_hiveBlockHappensHere_802CEF4(0x6E, or_dmg);
            clear_collision_damage(c);
            return;
        }
        clear_collision_damage(c);
        return;
    }

    /* --- Table-driven hive path --- */
    u32 alliance = object->Alliance;
    u32 entry = call_getTable2036720EntryFields_802CE78(alliance);

    u32 hive_type;
    u32 threshold;
    if (entry == ALLIANCE_TYPE_HIVE_BB || entry == ALLIANCE_TYPE_OTHER) {
        hive_type = entry;
        threshold = 0xA;
    } else {
        u32 f = call_GetAIDataUnk0x48Flag(object);
        if ((f & FLAG_HIVE_ACTIVE) != 0) {
            hive_type = ALLIANCE_TYPE_HIVE_BB;
            threshold = 1;
        } else {
            /* Not a hive type and not active: check AntiSword */
            if (entry != ALLIANCE_TYPE_ANTISWORD) {
                return;
            }
            u32 f44 = call_GetAIData_Unk_44_Flag(object);
            if ((f44 & FLAG_ANTISWORD) != 0) {
                clear_collision_damage(c);
                return;
            }
            u32 col_flags = c->FlagsFromCollision;
            if ((col_flags & FLAG_SWORD_HIT) == 0) {
                return;
            }
            if ((col_flags & FLAG_HIVE_INTACT) != 0) {
                return;
            }
            (void)call_SetAIData_Unk_44_Flag(FLAG_ANTISWORD, object);
            clear_collision_damage(c);
            return;
        }
    }

    /* --- Shared hive-broken logic --- */
    u32 f44 = call_GetAIData_Unk_44_Flag(object);
    if ((f44 & FLAG_AI_44_DONE) != 0) {
        clear_collision_damage(c);
        return;
    }
    u32 col_flags = c->FlagsFromCollision;
    if ((col_flags & FLAG_HIGH_OBJ_BITS) == 0) {
        return;
    }

    Rec_hive_block_dmg_base *dmg_base = G(Rec_hive_block_dmg_base, (uintptr_t)c + 0x82);
    u32 sum = (u32)dmg_base->unk_00 + (u32)dmg_base->unk_02 + (u32)dmg_base->unk_04 + (u32)dmg_base->unk_06 +
              (u32)dmg_base->unk_08;

    if ((s32)sum >= (s32)threshold) {
        u32 flag = (hive_type == ALLIANCE_TYPE_HIVE_BB) ? FLAG_HIVE_BROKEN : FLAG_HIVE_REBUILT;
        (void)call_SetAIData_Unk_44_Flag(flag, object);
        clear_collision_damage(c);
        return;
    }
    if (threshold == 1) {
        clear_collision_damage(c);
        return;
    }
}

Next hiveBlockHappensHere_802CEF4(void) {
    hive_block(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_handleImpact_802CFF8 ── */
TableEntryFields read_table_entry(u32 index);
u32 clear_impact_slot(u32 slotIndex, u32 r2);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    IMPACT_DAMAGE_ELEMENT_FLAG = 0x40, /* damage element bit that triggers the impact reaction */
    IMPACT_SOUND_EFFECT = 0x8E         /* sound played when the impact slot is cleared */
};

/* Returns true if the battle object's collision data has the impact
 * (shockwave) bit set among its damage elements. */
static bool has_impact_flag(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    u8 elements = collision_data->HitSecondaryElements;
    return (elements & IMPACT_DAMAGE_ELEMENT_FLAG) != 0;
}

/* Handle the "impact" reaction for a battle object: if the impact flag in its
 * collision data is set, look up its alliance in the impact-effect table; if
 * the entry is in use, clear that slot and play the impact sound. */
void handle_battle_object_impact(BattleObject *battle_object) {
    if (!has_impact_flag(battle_object)) {
        return;
    }

    TableEntryFields entry = read_table_entry(battle_object->Alliance);
    if (entry.hw_00 == 0) {
        return;
    }

    /* the entry's second halfword and then the slot clear's result are handed on to the next call */
    u32 sound_param = clear_impact_slot(battle_object->Alliance, entry.hw_02);
    play_sound_effect(IMPACT_SOUND_EFFECT, sound_param);
}

Next battleObject_handleImpact_802CFF8(void) {
    handle_battle_object_impact(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getTableEntryPtr32_802D064 ── */
/* Entry stride of the table at byte_203C4A0 (0x20 bytes per entry). */
#define TABLE32_ENTRY_SIZE 0x20

/* Address of entry 'index' in the 32-byte-entry table at byte_203C4A0. */
Table32Entry table32_entry_address(u32 index) {
    Table32Entry e;
    e.lhs = index * TABLE32_ENTRY_SIZE;
    e.rhs = A_byte_203C4A0;
    e.entry = &byte_203C4A0[index];
    return e;
}

/* getTableEntryPtr32_802D064(r0 = index) -> r0 = entry address */
Next getTableEntryPtr32_802D064(void) {
    Table32Entry e = table32_entry_address(R0);
    R0 = (u32)(uintptr_t)e.entry;
    RETURN_TO_CALLER();
}

/* ── initStateCounters100_802D08C ── */
Table32Entry table32_entry_address(u32 index);

enum {
    STATE_COUNTER_INIT = 0x64,
};

/* The table entry, the value written to its two counters, and the two addends
 * of the entry's address (entry offset and table base). */

/* Look up the table entry for the given index, clear its byte at 0x10,
 * and set both state counters to 100. */
static void init_state_counters_100(u32 table_index) {
    Table32Entry lookup = table32_entry_address(table_index);

    StateCounterEntry *entry = lookup.entry;

    entry->unk_10 = 0;
    entry->CounterA = STATE_COUNTER_INIT;
    entry->CounterB = STATE_COUNTER_INIT;
}

Next initStateCounters100_802D08C(void) {
    init_state_counters_100(R0);
    RETURN_TO_CALLER();
}

/* ── tableAddSaturatedByteColumn7_802D09E ── */
/*
 * tableAddSaturatedByteColumn7_802D09E: Proposed name: battle_addToRowCounterSaturated_802D09E. Adds a value to column 7 of a battle row
 * table, clamping the byte at 255.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D09E-0802D0BA
 * THUMB, bn6f asm03_0.s:15576). Contract: inputs r0 r1 r2 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D09E_typed) */
static Next L_tableAddSaturatedByteColumn7_802D09E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR;
    /* 0802D09E: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 0802D0A0: mov r6, r0 */
    r6 = r0;
    /* 0802D0A2: mov r4, r1 */
    r4 = r1;
    /* 0802D0A4: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 0802D0A6: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 0802D0A8: mov r3, #0x10 */
    r3 = 0x10;
    /* 0802D0AA: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 0802D0AC: mul r3, r4 */
    r3 = r3 * r4;
    /* 0802D0AE: mov r0, r4 */
    r0 = r4;
    /* 0802D0B0: mov r0, r6 */
    r0 = r6;
    /* 0802D0B2: mov r1, #7 */
    r1 = 7;
    /* 0802D0B4: bl tableAddSaturatedByte_800AB46 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x802D0B8 | 1u;
        CALL_LEAF(tableAddSaturatedByte_800AB46, 0x802D0B8);
        SYNC_CHECK(0x802D0B8, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x802D0B8);
    }
    /* 0802D0B8: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802D09E_typed(u32 a0, u32 a1, u32 a2, u32 a5) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R5 = a5;
    u32 return_address = LR;
    run(L_tableAddSaturatedByteColumn7_802D09E);
    LR = return_address;
}

/*
 * tableAddSaturatedByteColumn7_802D09E(r0 = a0, r1 = a1, r2 = a2, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next tableAddSaturatedByteColumn7_802D09E(void) {
    sub_802D09E_typed(R0, R1, R2, R5);
    return DONE;
}

/* ── clear_tableEntryFields ── */
/*
 * clear_tableEntryFields: Fetches one entry from the IWRAM table at byte_203C4A0 and zeroes its first two
 * words.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D0BA-0802D0C8
 * THUMB, bn6f asm03_0.s:15597). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is clear_tableEntryFields_typed) */
static Next L_clear_tableEntryFields(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802D0BA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802D0BC: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        LR = (u32)0x802D0C0 | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D0C0);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D0C0);
    }
    /* 0802D0C0: mov r1, #0 */
    r1 = 0;
    /* 0802D0C2: str r1, [r0] */
    ST32(r0, r1);
    /* 0802D0C4: str r1, [r0,#4] */
    ST32(r0 + 4, r1);
    /* 0802D0C6: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void clear_tableEntryFields_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_clear_tableEntryFields);
    LR = return_address;
}

/*
 * clear_tableEntryFields(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next clear_tableEntryFields(void) {
    clear_tableEntryFields_typed(R0);
    return DONE;
}

/* ── battle_storePercentRatios ── */
/*
 * battle_storePercentRatios: Computes a rounded-up percentage (100*a/b) from the player's and a specific
 * enemy's object fields and stores the two bytes into a 0x20-byte IWRAM table record.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D0C8-0802D118
 * THUMB, bn6f asm03_0.s:15611). Contract: inputs r0 r4 r5 r6 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_storePercentRatios_typed) */
static Next L_battle_storePercentRatios(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r7 = R7, lr = LR;
    /* 0802D0C8: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0802D0CA: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 0802D0CC: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        SYNC_SNAP(R2, R3, R4, R7) LR = (u32)0x802D0D0 | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D0D0);
        SYNC_CHECK(0x802D0D0, R2, R3, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D0D0);
    }
    /* 0802D0D0: mov r7, r0 */
    r7 = r0;
    /* 0802D0D2: bl battle_getStateByte0d_800A7E2 */
    {
        SYNC_SNAP(R1, R2, R3, R4, R7) LR = (u32)0x802D0D6 | 1u;
        CALL_LEAF(battle_getStateByte0d_800A7E2, 0x802D0D6);
        SYNC_CHECK(0x802D0D6, R1, R2, R3, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D0D6);
    }
    /* 0802D0D6: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        SYNC_SNAP(R3, R4, R7) LR = (u32)0x802D0DA | 1u;
        CALL_LEAF(battle_findPlayer, 0x802D0DA);
        SYNC_CHECK(0x802D0DA, R3, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D0DA);
    }
    /* 0802D0DA: mov r2, r0 */
    r2 = r0;
    /* 0802D0DC: ldrh r0, [r2,#0x24] */
    r0 = LD16(r2 + 0x24);
    /* 0802D0DE: mov r1, #0x64 */
    r1 = 0x64;
    /* 0802D0E0: mul r0, r1 */
    r0 = r0 * r1;
    /* 0802D0E2: ldrh r1, [r2,#0x26] */
    r1 = LD16(r2 + 0x26);
    /* 0802D0E4: sub r2, r1, #1 */
    r2 = r1 - 1;
    /* 0802D0E6: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0802D0E8: svc 6 */
    SWI(6);
    /* 0802D0EA: strb r0, [r7,#0xc] */
    ST8(r7 + 0xC, r0);
    /* 0802D0EC: bl battle_getStateByte0d_800A7E2 */
    {
        SYNC_SNAP(R1, R2, R3, R4, R7) LR = (u32)0x802D0F0 | 1u;
        CALL_LEAF(battle_getStateByte0d_800A7E2, 0x802D0F0);
        SYNC_CHECK(0x802D0F0, R1, R2, R3, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D0F0);
    }
    /* 0802D0F0: mov r3, #1 */
    r3 = 1;
    /* 0802D0F2: eor r3, r0 */
    r3 = r3 ^ r0;
    /* 0802D0F4: ldr r1, dword_802D218 // =0x17f */
    r1 = 0x17F;
    /* 0802D0F6: ldr r2, dword_802D218 // =0x17f */
    r2 = 0x17F;
    /* 0802D0F8: add r0, sp, #0 */
    r0 = SP;
    /* 0802D0FA: bl object_getEnemyByNameRange */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R7) LR = (u32)0x802D0FE | 1u;
        CALL_LEAF(object_getEnemyByNameRange, 0x802D0FE);
        SYNC_CHECK(0x802D0FE, R4, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802D0FE);
    }
    /* 0802D0FE: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802D112;
    }
    /* 0802D100: beq loc_802D112 */
    /* 0802D102: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 0802D104: ldrh r0, [r2,#0x24] */
    r0 = LD16(r2 + 0x24);
    /* 0802D106: mov r1, #0x64 */
    r1 = 0x64;
    /* 0802D108: mul r0, r1 */
    r0 = r0 * r1;
    /* 0802D10A: ldrh r1, [r2,#0x26] */
    r1 = LD16(r2 + 0x26);
    /* 0802D10C: sub r2, r1, #1 */
    r2 = r1 - 1;
    /* 0802D10E: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0802D110: svc 6 */
    SWI(6);
L_0802D112:;
    /* 0802D112: strb r0, [r7,#0xe] */
    ST8(r7 + 0xE, r0);
    /* 0802D114: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 0802D116: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r4,
 * r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void battle_storePercentRatios_typed(u32 record_index, u32 a4, u32 a5, u32 a6) {
    R0 = record_index;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_storePercentRatios);
    LR = return_address;
}

/*
 * battle_storePercentRatios(r0 = record_index, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_storePercentRatios(void) {
    battle_storePercentRatios_typed(R0, R4, R5, R6);
    return DONE;
}

/* ── battle_initResultEntryFromSideFlags_802D118 ── */
/*
 * battle_initResultEntryFromSideFlags_802D118: Proposed name: battle_initResultEntryFromSideFlags_802D118.
 * Fills the 0x20-byte battle result entry from the side flag bits, storing a remapped 2-bit code in bytes 0x10
 * and 0x11, and stores the rare event roll halfword at offset 0x14.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D118-0802D144
 * THUMB, bn6f asm03_0.s:15653). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initResultEntryFromSideFlags_802D118_typed) */
static Next L_battle_initResultEntryFromSideFlags_802D118(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, r7 = R7, lr = LR;
    /* 0802D118: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0802D11A: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        SYNC_SNAP(R6, R7) LR = (u32)0x802D11E | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D11E);
        SYNC_CHECK(0x802D11E, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D11E);
    }
    /* 0802D11E: mov r7, r0 */
    r7 = r0;
    /* 0802D120: bl battle_getSideFlagBits */
    {
        SYNC_SNAP(R6, R7) LR = (u32)0x802D124 | 1u;
        CALL_LEAF(battle_getSideFlagBits, 0x802D124);
        SYNC_CHECK(0x802D124, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D124);
    }
    /* 0802D124: mov r1, #0 */
    r1 = 0;
    /* 0802D126: cmp r0, #0 */
    if (r0 == 0) {
        goto L_0802D138;
    }
    /* 0802D128: beq loc_802D138 */
    /* 0802D12A: mov r1, #1 */
    r1 = 1;
    /* 0802D12C: cmp r0, #2 */
    if (r0 == 2) {
        goto L_0802D138;
    }
    /* 0802D12E: beq loc_802D138 */
    /* 0802D130: mov r1, #2 */
    r1 = 2;
    /* 0802D132: cmp r0, #1 */
    if (r0 == 1) {
        goto L_0802D138;
    }
    /* 0802D134: beq loc_802D138 */
    /* 0802D136: mov r1, #0 */
    r1 = 0;
L_0802D138:;
    /* 0802D138: strb r1, [r7,#0x11] */
    ST8(r7 + 0x11, r1);
    /* 0802D13A: strb r1, [r7,#0x10] */
    ST8(r7 + 0x10, r1);
    /* 0802D13C: bl battle_getRareEventRoll */
    {
        SYNC_SNAP(R1, R6, R7) LR = (u32)0x802D140 | 1u;
        CALL_LEAF(battle_getRareEventRoll, 0x802D140);
        SYNC_CHECK(0x802D140, R1, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D140);
    }
    /* 0802D140: strh r0, [r7,#0x14] */
    ST16(r7 + 0x14, r0);
    /* 0802D142: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_initResultEntryFromSideFlags_802D118_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_initResultEntryFromSideFlags_802D118);
    LR = return_address;
}

/*
 * battle_initResultEntryFromSideFlags_802D118(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initResultEntryFromSideFlags_802D118(void) {
    battle_initResultEntryFromSideFlags_802D118_typed(R0);
    return DONE;
}

/* ── clearTableEntryByte8_802D144 ── */
/*
 * clearTableEntryByte8_802D144: Proposed name: battle_clearResultEntryFlagByte8_802D144. Clears one flag byte in the battle
 * result table entry.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D144-0802D150
 * THUMB, bn6f asm03_0.s:15679). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D144_typed) */
static Next L_clearTableEntryByte8_802D144(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802D144: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802D146: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        LR = (u32)0x802D14A | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D14A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D14A);
    }
    /* 0802D14A: mov r1, #0 */
    r1 = 0;
    /* 0802D14C: strb r1, [r0,#8] */
    ST8(r0 + 8, r1);
    /* 0802D14E: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802D144_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_clearTableEntryByte8_802D144);
    LR = return_address;
}

/*
 * clearTableEntryByte8_802D144(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next clearTableEntryByte8_802D144(void) {
    sub_802D144_typed(R0);
    return DONE;
}

/* ── clearWord2006740_802D150 ── */
/* Zero the 32-bit word at dword_2006740. */
void clear_dword_2006740(void) {
    /* The header declares no global for this counter word */
    dword_2006740.unk_00 = 0;
}

/* clearWord2006740_802D150: no arguments; r0 and r1 are clobbered, so no outputs are written. */
Next clearWord2006740_802D150(void) {
    clear_dword_2006740();
    RETURN_TO_CALLER();
}

/* ── setWord2006740_802D158 ── */
/* Store r0 into the 32-bit word at dword_2006740. */
static void store_to_dword_2006740(u32 value) {
    dword_2006740.unk_00 = value;
}

Next setWord2006740_802D158(void) {
    store_to_dword_2006740(R0);
    RETURN_TO_CALLER();
}

/* ── bugFrag_getStoredValue_802D15E ── */
/* Stored-value slot: the word at 0x02006740 holds the value, and its address is returned too.
 * bugFrag_getStoredValue_802D15E: r0 = *(u32 *)0x02006740, r1 = 0x02006740 */

StoredValueResult read_stored_value(void) {
    StoredValueResult result;
    result.address = &dword_2006740;
    result.value = result.address->unk_00;
    return result;
}

Next bugFrag_getStoredValue_802D15E(void) {
    StoredValueResult stored = read_stored_value();
    R0 = stored.value;
    R1 = (u32)(uintptr_t)stored.address;
    RETURN_TO_CALLER();
}

/* ── addMoneyCapped ── */
/*
 * addMoneyCapped: Adds an amount to a stored counter (likely zenny), clamping it at 999999.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D164-0802D176
 * THUMB, bn6f asm03_0.s:15722). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is addMoneyCapped_typed) */
static Next L_addMoneyCapped(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0802D164: ldr r1, off_802D228 // =dword_2006740 */
    r1 = A_dword_2006740;
    /* 0802D166: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 0802D168: add r2, r2, r0 */
    r2 = r2 + r0;
    /* 0802D16A: ldr r3, dword_802D22C // =0xf423f */
    r3 = 0xF423F;
    /* 0802D16C: cmp r2, r3 */
    if ((s32)r2 <= (s32)r3) {
        goto L_0802D172;
    }
    /* 0802D16E: ble loc_802D172 */
    /* 0802D170: mov r2, r3 */
    r2 = r3;
L_0802D172:;
    /* 0802D172: str r2, [r1] */
    ST32(r1, r2);
    /* 0802D174: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void addMoneyCapped_typed(u32 amount) {
    R0 = amount;
    u32 return_address = LR;
    run(L_addMoneyCapped);
    LR = return_address;
}

/*
 * addMoneyCapped(r0 = amount) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next addMoneyCapped(void) {
    addMoneyCapped_typed(R0);
    return DONE;
}

/* ── sub_802D176 ── */
/*
 * sub_802D176: Proposed name: bugFrag_subtractStoredValueFloorZero_802D176. Subtracts a given amount from the
 * shared counter at dword_2006740 and stops it at zero.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D176-0802D184
 * THUMB, bn6f asm03_0.s:15738). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D176_typed) */
static Next L_sub_802D176(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0802D176: ldr r1, off_802D230 // =dword_2006740 */
    r1 = A_dword_2006740;
    /* 0802D178: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 0802D17A: sub r2, r2, r0 */
    {
        u32 a = r2, b = r0;
        r2 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_0802D180;
        }
    }
    /* 0802D17C: bge loc_802D180 */
    /* 0802D17E: mov r2, #0 */
    r2 = 0;
L_0802D180:;
    /* 0802D180: str r2, [r1] */
    ST32(r1, r2);
    /* 0802D182: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802D176_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_802D176);
    LR = return_address;
}

/*
 * sub_802D176(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_802D176(void) {
    sub_802D176_typed(R0);
    return DONE;
}

/* ── table_sumRowBonusWithStateNibble_802D184 ── */
/*
 * table_sumRowBonusWithStateNibble_802D184: Proposed name: battle_sumStateAndTableBonus_802D184. Builds a numeric total from a battle state
 * nibble and two table byte checks, adding fixed bonuses and a doubled table value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D184-0802D1B4
 * THUMB, bn6f asm03_0.s:15752). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D184_typed) */
static Next L_table_sumRowBonusWithStateNibble_802D184(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r7 = R7, lr = LR, c = cpu.c, v = cpu.v;
    /* 0802D184: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0802D186: mov r4, r0 */
    r4 = ADDS(r0, 0);
    /* 0802D188: mov r7, #0 */
    r7 = 0;
    /* 0802D18A: bl battle_getStateByteNibbles_800A832 */
    {
        SYNC_SNAP(R4, R7) LR = (u32)0x802D18E | 1u;
        CALL_LEAF(battle_getStateByteNibbles_800A832, 0x802D18E);
        SYNC_CHECK(0x802D18E, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D18E);
    }
    /* 0802D18E: cmp r0, #1 */
    if (r0 != 1) {
        goto L_0802D194;
    }
    /* 0802D190: bne loc_802D194 */
    /* 0802D192: add r7, #0xa */
    r7 = r7 + 0xA;
L_0802D194:;
    /* 0802D194: mov r0, r4 */
    r0 = r4;
    /* 0802D196: mov r1, #9 */
    r1 = 9;
    /* 0802D198: bl table_GetByte16Row_203EAE0_800AB3A */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R7) LR = (u32)0x802D19C | 1u;
        CALL_LEAF(table_GetByte16Row_203EAE0_800AB3A, 0x802D19C);
        SYNC_CHECK(0x802D19C, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D19C);
    }
    /* 0802D19C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802D1A2;
    }
    /* 0802D19E: beq loc_802D1A2 */
    /* 0802D1A0: add r7, #0xa */
    r7 = r7 + 0xA;
L_0802D1A2:;
    /* 0802D1A2: mov r0, r4 */
    r0 = r4;
    /* 0802D1A4: mov r1, #7 */
    r1 = 7;
    /* 0802D1A6: bl table_GetByte16Row_203EAE0_800AB3A */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R7) LR = (u32)0x802D1AA | 1u;
        CALL_LEAF(table_GetByte16Row_203EAE0_800AB3A, 0x802D1AA);
        SYNC_CHECK(0x802D1AA, R4, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D1AA);
    }
    /* 0802D1AA: mov r1, #2 */
    r1 = 2;
    /* 0802D1AC: mul r0, r1 */
    r0 = r0 * r1;
    /* 0802D1AE: add r7, r7, r0 */
    r7 = r7 + r0;
    /* 0802D1B0: mov r0, r7 */
    r0 = r7;
    /* 0802D1B2: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802D184_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_table_sumRowBonusWithStateNibble_802D184);
    LR = return_address;
}

/*
 * table_sumRowBonusWithStateNibble_802D184(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next table_sumRowBonusWithStateNibble_802D184(void) {
    sub_802D184_typed(R0);
    return DONE;
}

/* ── battle_getSideCounterValue_802D1B4 ── */
/*
 * battle_getSideCounterValue_802D1B4: Proposed name: battle_getSideCounterValue_802D1B4. Returns the byte at
 * offset 0x0d of the 0x20-byte entry for the given battle slot, obtained through getTableEntryPtr32_802D064.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802D1B4-0802D1BE THUMB, bn6f asm03_0.s:15781). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getSideCounterValue_802D1B4_typed) */
static Next L_battle_getSideCounterValue_802D1B4(void) {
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
    /* 0802D1B4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802D1B6: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        LR = (u32)0x802D1BA | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D1BA);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D1BA);
    }
    /* 0802D1BA: ldrb r0, [r0,#0xd] */
    r0 = LD8(r0 + 0xD);
    /* 0802D1BC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_getSideCounterValue_802D1B4_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_getSideCounterValue_802D1B4);
    LR = return_address;
    return R0;
}

/*
 * battle_getSideCounterValue_802D1B4(r0 = a0) -> r0. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_getSideCounterValue_802D1B4(void) {
    R0 = battle_getSideCounterValue_802D1B4_typed(R0);
    return DONE;
}

/* ── getBattleSideCounter ── */
/*
 * getBattleSideCounter: Returns the three-digit counter value for the selected battle side.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802D1BE-0802D1C8 THUMB, bn6f asm03_0.s:15792). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is getBattleSideCounter_typed) */
static Next L_getBattleSideCounter(void) {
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
    /* 0802D1BE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802D1C0: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        LR = (u32)0x802D1C4 | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D1C4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D1C4);
    }
    /* 0802D1C4: ldrb r0, [r0,#0xf] */
    r0 = LD8(r0 + 0xF);
    /* 0802D1C6: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 getBattleSideCounter_typed(u32 battle_side_index) {
    R0 = battle_side_index;
    u32 return_address = LR;
    run(L_getBattleSideCounter);
    LR = return_address;
    return R0;
}

/*
 * getBattleSideCounter(r0 = battle_side_index) -> r0. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next getBattleSideCounter(void) {
    R0 = getBattleSideCounter_typed(R0);
    return DONE;
}

/* ── battle_setFlag2Bit8000OnSlotObjects_802D1C8 ── */
/*
 * battle_setFlag2Bit8000OnSlotObjects_802D1C8: Proposed name: battle_releaseSideSlotEntries_802D1C8. Walks three pointer slots of the current
 * battle state for one side and releases each non-null entry.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D1C8-0802D1EC
 * THUMB, bn6f asm03_0.s:15802). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D1C8_typed) */
static Next L_battle_setFlag2Bit8000OnSlotObjects_802D1C8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r10 = R10, lr = LR;
    /* 0802D1C8: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0802D1CA: mov r1, #0xc */
    r1 = 0xC;
    /* 0802D1CC: mul r0, r1 */
    r0 = r0 * r1;
    /* 0802D1CE: add r0, #0x84 */
    r0 = r0 + 0x84;
    /* 0802D1D0: mov r4, r10 */
    r4 = r10;
    /* 0802D1D2: ldr r4, [r4,#oToolkit_BattleStatePtr] */
    r4 = LD32(r4 + oToolkit_BattleStatePtr);
    /* 0802D1D4: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 0802D1D6: mov r5, #0 */
    r5 = 0;
L_0802D1D8:;
    /* 0802D1D8: ldr r0, [r4] */
    r0 = LD32(r4);
    /* 0802D1DA: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802D1E2;
    }
    /* 0802D1DC: beq loc_802D1E2 */
    /* 0802D1DE: bl battle_objectSetFlag2Bit8000_800EC3C */
    {
        R0 = r0;
        R5 = r5;
        SYNC_SNAP(R4, R10) LR = (u32)0x802D1E2 | 1u;
        CALL_LEAF(battle_objectSetFlag2Bit8000_800EC3C, 0x802D1E2);
        SYNC_CHECK(0x802D1E2, R4, R10);
        lr = LR;
        RET_ASSERT(0x802D1E2);
    }
L_0802D1E2:;
    /* 0802D1E2: add r4, #4 */
    r4 = r4 + 4;
    /* 0802D1E4: add r5, #1 */
    r5 = r5 + 1;
    /* 0802D1E6: cmp r5, #3 */
    if ((s32)r5 < (s32)3) {
        goto L_0802D1D8;
    }
    /* 0802D1E8: blt loc_802D1D8 */
    /* 0802D1EA: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802D1C8_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_setFlag2Bit8000OnSlotObjects_802D1C8);
    LR = return_address;
}

/*
 * battle_setFlag2Bit8000OnSlotObjects_802D1C8(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setFlag2Bit8000OnSlotObjects_802D1C8(void) {
    sub_802D1C8_typed(R0);
    return DONE;
}

/* ── battle_clearEntryByteByMode_802D1EC ── */
/*
 * battle_clearEntryByteByMode_802D1EC: Proposed name: battle_resetSideCounterByState_802D1EC. Reads a battle state byte and clears one
 * of two counter fields of the current slot entry depending on its value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D1EC-0802D234
 * THUMB, bn6f asm03_0.s:15827). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D1EC_typed) */
static Next L_battle_clearEntryByteByMode_802D1EC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0802D1EC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802D1EE: bl battle_getStateByte0d_800A7E2 */
    {
        SYNC_SNAP(R1, R2) LR = (u32)0x802D1F2 | 1u;
        CALL_LEAF(battle_getStateByte0d_800A7E2, 0x802D1F2);
        SYNC_CHECK(0x802D1F2, R1, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D1F2);
    }
    /* 0802D1F2: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        SYNC_SNAP(R2) LR = (u32)0x802D1F6 | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x802D1F6);
        SYNC_CHECK(0x802D1F6, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802D1F6);
    }
    /* 0802D1F6: ldrb r1, [r0,#0x12] */
    r1 = LD8(r0 + 0x12);
    /* 0802D1F8: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0802D1FE;
    }
    /* 0802D1FA: bne loc_802D1FE */
    /* 0802D1FC: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0802D1FE:;
    /* 0802D1FE: cmp r1, #2 */
    if (r1 != 2) {
        goto L_0802D208;
    }
    /* 0802D200: bne loc_802D208 */
    /* 0802D202: mov r2, #0 */
    r2 = 0;
    /* 0802D204: strb r2, [r0,#0xd] */
    ST8(r0 + 0xD, r2);
    /* 0802D206: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0802D208:;
    /* 0802D208: cmp r1, #1 */
    if (r1 != 1) {
        goto L_0802D212;
    }
    /* 0802D20A: bne locret_802D212 */
    /* 0802D20C: mov r2, #0 */
    r2 = 0;
    /* 0802D20E: strb r2, [r0,#0xf] */
    ST8(r0 + 0xF, r2);
    /* 0802D210: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0802D212:;
    /* 0802D212: pop {pc} */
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
static void sub_802D1EC_typed(void) {
    u32 return_address = LR;
    run(L_battle_clearEntryByteByMode_802D1EC);
    LR = return_address;
}

/*
 * battle_clearEntryByteByMode_802D1EC() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearEntryByteByMode_802D1EC(void) {
    sub_802D1EC_typed();
    return DONE;
}

/* ── GetBattleModeFromBattleSettings ── */
/* Battle settings record: the battle mode is the byte at offset 3. */
#define BATTLE_SETTINGS_MODE_OFFSET 3

/* Returns the battle mode byte from a battle settings record (zero-extended). */
u32 get_battle_mode_from_settings(Rec_get_battle_mode_from_settings_settings *settings) {
    return settings->unk_03;
}

/* GetBattleModeFromBattleSettings: 0802D242-0802D246 THUMB
 * inputs: r0 = settings pointer; outputs: r0 = battle mode */
Next GetBattleModeFromBattleSettings(void) {
    R0 = get_battle_mode_from_settings(G(Rec_get_battle_mode_from_settings_settings, R0));
    RETURN_TO_CALLER();
}

/* ── GetBattleEffects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_from_settings(Rec_get_battle_effects_from_settings_settings *settings);
/* generated wrapper: GetBattleEffectsFromBattleSettings calls its typed function get_battle_effects_from_settings directly (C values, no guest registers) */
static inline u32 call_GetBattleEffectsFromBattleSettings(Rec_get_battle_effects_from_settings_settings *settings) {
    return get_battle_effects_from_settings(settings);
}

/* Returns the battle effects bitmask of the current battle, taken from the
 * battle settings that the battle state refers to. */
u32 get_battle_effects_GetBattleEffects(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    Rec_get_battle_effects_from_settings_settings *settings =
        ((Rec_get_battle_effects_from_settings_settings *)battle_state->BattleSettings);
    return call_GetBattleEffectsFromBattleSettings(settings);
}

/* GetBattleEffects: r10 = toolkit pointer -> r0 = battle effects.
 * Returns to the caller via lr, as the original's pop {pc} does. */
Next GetBattleEffects(void) {
    R0 = get_battle_effects_GetBattleEffects();
    RETURN_TO_CALLER();
}

/* ── GetBattleEffectsFromBattleSettings ── */
/* Returns the unknown option-settings word stored in a battle settings struct.
 * settings: pointer to the battle settings struct (guest address). */
u32 get_battle_effects_from_settings(Rec_get_battle_effects_from_settings_settings *settings) {
    return settings->UnkOptSettings;
}

/* GetBattleEffectsFromBattleSettings(r0 = settings ptr) -> r0 = battle effects word */
Next GetBattleEffectsFromBattleSettings(void) {
    R0 = get_battle_effects_from_settings(G(Rec_get_battle_effects_from_settings_settings, R0));
    RETURN_TO_CALLER();
}

/* ── GetBattleSettingsUnk01 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(
    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings);
/* generated wrapper: GetBattleSettingsUnk01FromBattleSettings calls its typed function get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings directly (C values, no guest registers) */
static inline u32 call_GetBattleSettingsUnk01FromBattleSettings(
    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings) {
    return get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(battle_settings);
}

/* GetBattleSettingsUnk01: 0802D258-0802D266 THUMB, bn6f asm03_0.s:15647.
 * Returns the unk01 value of the current battle's settings. */
u32 get_battle_settings_unk01(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings =
        ((Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *)
             battle_state->BattleSettings);
    return call_GetBattleSettingsUnk01FromBattleSettings(battle_settings);
}

/* GetBattleSettingsUnk01(r10 = toolkit) -> r0 */
Next GetBattleSettingsUnk01(void) {
    R0 = get_battle_settings_unk01();
    RETURN_TO_CALLER();
}

/* ── GetBattleSettingsUnk01FromBattleSettings ── */
/* Reads the byte at offset 1 of a battle settings block (the "unk01" field).
 * Returns the byte zero-extended, as ldrb does. */
u32 get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(
    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings) {
    return battle_settings->unk_01;
}

/* GetBattleSettingsUnk01FromBattleSettings(r0 = battle settings ptr) -> r0 */
Next GetBattleSettingsUnk01FromBattleSettings(void) {
    R0 = get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(
        G(Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings, R0));
    RETURN_TO_CALLER();
}

/* ── GetBattlePanelColumnPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings(
    Rec_get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings_battle_settings *battle_settings);
/* generated wrapper: GetBattlePanelColumnPatternFromBattleSettings calls its typed function get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPatternFromBattleSettings(
    Rec_get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings_battle_settings
        *battle_settings) {
    return get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings(battle_settings);
}

/* Returns the column pattern for the current battle's panel layout.
 * Reads the battle state through the toolkit and passes its battle settings
 * to the panel-pattern routine. */
u32 get_battle_panel_column_pattern(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    Rec_get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings_battle_settings *battle_settings =
        ((Rec_get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings_battle_settings *)
             battle_state->BattleSettings);
    return call_GetBattlePanelColumnPatternFromBattleSettings(battle_settings);
}

/* GetBattlePanelColumnPattern(r10 = toolkit) -> r0 */
Next GetBattlePanelColumnPattern(void) {
    R0 = get_battle_panel_column_pattern();
    RETURN_TO_CALLER();
}

/* ── GetBattlePanelColumnPatternFromBattleSettings ── */
/* Byte offset of the column pattern inside the battle settings struct. */
#define oBattleSettings_ColumnPattern 6

/* Read the battle-panel column pattern byte from a battle settings block.
 * Returns the byte zero-extended to 32 bits, as ldrb r0 does. */
u32 get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings(
    Rec_get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings_battle_settings
        *battle_settings) {
    return battle_settings->unk_06;
}

/* GetBattlePanelColumnPatternFromBattleSettings(r0 = battle settings) -> r0 */
Next GetBattlePanelColumnPatternFromBattleSettings(void) {
    R0 = get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings(
        G(Rec_get_battle_panel_column_pattern_GetBattlePanelColumnPatternFromBattleSettings_battle_settings, R0));
    RETURN_TO_CALLER();
}

/* ── getBattleSettings_200AF60 ── */
/* getBattleSettings_200AF60: returns the address of the battle settings table. */
u32 get_battle_settings_address(void) {
    return A_BattleSettings_200AF60;
}

/* getBattleSettings_200AF60() -> r0 = address of BattleSettings_200AF60 */
Next getBattleSettings_200AF60(void) {
    R0 = get_battle_settings_address();
    RETURN_TO_CALLER();
}

/* ── copyBattleSettingsTo_200AF60 ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Size in bytes of the battle settings block. */
#define BATTLE_SETTINGS_SIZE 0x10

/* Copy the battle settings block from src into BattleSettings_200AF60.
 * Returns the block size, which the copy leaves in place for the caller. */
u32 copy_battle_settings(u32 src) {
    copy_words_CopyWords(src, A_BattleSettings_200AF60, BATTLE_SETTINGS_SIZE);
    return BATTLE_SETTINGS_SIZE;
}

/* copyBattleSettingsTo_200AF60(r0 = src) -> r2 */
Next copyBattleSettingsTo_200AF60(void) {
    u32 src = R0, saved_r3 = R3;
    R2 = copy_battle_settings(src);
    R0 = src;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── battleSettings_setFlags_unkSettings ── */
/* battleSettings_setFlags_unkSettings: ORs the given bits into the
 * BattleSettings optional-settings word and returns the updated word. */
#define BATTLE_SETTINGS_OPTIONAL_FLAGS_OFFSET 0x8

u32 battle_settings_set_optional_flags(u32 flags) {
    Rec_BattleSettings_200AF60 *settings = &BattleSettings_200AF60;
    u32 updated = settings->unk_08 | flags;
    settings->unk_08 = updated;
    return updated;
}

/* battleSettings_setFlags_unkSettings(r0 = flags) -> r2 = updated optional-settings word */
Next battleSettings_setFlags_unkSettings(void) {
    R2 = battle_settings_set_optional_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battlteSettings_clearFlags_UnkSettings ── */
/*
 * battlteSettings_clearFlags_UnkSettings: Turns off the bits given in r0 in the UnknownOptionalSettings word of
 * the global battle settings block.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D296-0802D2A0
 * THUMB, bn6f asm03_0.s:16002). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battlteSettings_clearFlags_UnkSettings_typed) */
static Next L_battlteSettings_clearFlags_UnkSettings(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0802D296: ldr r1, off_802D2F0 // =BattleSettings_200AF60 */
    r1 = A_BattleSettings_200AF60;
    /* 0802D298: ldr r2, [r1,#0x8] // BattleSettings.UnknownOptionalSettings */
    r2 = LD32(r1 + 8);
    /* 0802D29A: bic r2, r0 */
    r2 = r2 & ~r0;
    /* 0802D29C: str r2, [r1,#0x8] // BattleSettings.UnknownOptionalSettings */
    ST32(r1 + 8, r2);
    /* 0802D29E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battlteSettings_clearFlags_UnkSettings_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battlteSettings_clearFlags_UnkSettings);
    LR = return_address;
}

/*
 * battlteSettings_clearFlags_UnkSettings(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battlteSettings_clearFlags_UnkSettings(void) {
    battlteSettings_clearFlags_UnkSettings_typed(R0);
    return DONE;
}

/* ── battleSettings_getUnkOptSettings ── */
/* battleSettings_getUnkOptSettings: returns the UnknownOptionalSettings word of BattleSettings (at +0x8).
 * Returns the value in r0; r1 is clobbered (not needed by callers). */
u32 get_unknown_optional_settings(void) {
    return BattleSettings_200AF60.unk_08; /* BattleSettings.UnknownOptionalSettings */
}

/* battleSettings_getUnkOptSettings(lr) -> r0 */
Next battleSettings_getUnkOptSettings(void) {
    R0 = get_unknown_optional_settings();
    RETURN_TO_CALLER();
}

/* ── battleSettings_setUnkOptSettings ── */
/* Stores the unknown optional settings word (r0) into BattleSettings_200AF60.
 * Only r1 is used as scratch by the original, and it is listed as clobbered. */
#define oBattleSettings_UnknownOptionalSettings 0x8

void set_unknown_optional_settings(u32 value) {
    BattleSettings_200AF60.unk_08 = value;
}

/* battleSettings_setUnkOptSettings(r0 = value) -> nothing */
Next battleSettings_setUnkOptSettings(void) {
    set_unknown_optional_settings(R0);
    RETURN_TO_CALLER();
}

/* ── battleSettings_setBackground ── */
/* battleSettings_setBackground: store the background id (r0) into BattleSettings.background.
 * The original also loads the settings base into r1 (clobbered, so not reproduced). */
void set_battle_background(u8 background) {
    BattleSettings_200AF60.unk_04 = background; /* BattleSettings.background */
}

/* battleSettings_setBackground(r0 = background) -> no outputs */
Next battleSettings_setBackground(void) {
    set_battle_background((u8)R0);
    RETURN_TO_CALLER();
}

/* ── battleSettings_802D2B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_unknown_optional_settings(void);
/* generated wrapper: battleSettings_getUnkOptSettings calls its typed function get_unknown_optional_settings directly (C values, no guest registers) */
static inline u32 call_battleSettings_getUnkOptSettings(void) {
    return get_unknown_optional_settings();
}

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

void set_unknown_optional_settings(u32 value);
/* generated wrapper: battleSettings_setUnkOptSettings calls its typed function set_unknown_optional_settings directly (C values, no guest registers) */
static inline void call_battleSettings_setUnkOptSettings(u32 value) {
    set_unknown_optional_settings(value);
}

void set_battle_background(u8 background);
/* generated wrapper: battleSettings_setBackground calls its typed function set_battle_background directly (C values, no guest registers) */
static inline void call_battleSettings_setBackground(u32 background) {
    set_battle_background((u8)background);
}

u32 get_battle_settings_address(void);
/* generated wrapper: getBattleSettings_200AF60 calls its typed function get_battle_settings_address directly (C values, no guest registers) */
static inline u32 call_getBattleSettings_200AF60(void) {
    return get_battle_settings_address();
}

/* Each round's table entry is a pair of bytes: settings list index, then background id. */
enum { ROUND_ENTRY_SIZE = 2 };

/* Load the battle settings for the current event count. Applies the unk option,
 * copies the settings selected by the event-count table, sets the background
 * from the same table entry, and returns the BattleSettings pointer. */
u32 load_round_battle_settings(void) {
    u32 unkOptSettings = call_battleSettings_getUnkOptSettings();

    BattleState *battleState = eToolkit.BattleStatePtr;
    u8 eventCount = battleState->State4EventCount;

    /* Indexed by eventCount - 1. A count of 0 reaches the pair just before the
     * table, as the original's 32-bit address arithmetic does. */
    const u8 *roundTable = (const u8 *)&byte_203CA50;
    const u8 *entry = &roundTable[(eventCount - 1) * ROUND_ENTRY_SIZE];

    u8 settingsIndex = entry[0];
    call_copyBattleSettingsTo_200AF60(call_getBattleSettingsFromList1(settingsIndex));

    call_battleSettings_setUnkOptSettings(unkOptSettings);
    call_battleSettings_setBackground(entry[1]);

    return call_getBattleSettings_200AF60();
}

/* battleSettings_802D2B2: () -> r0 */
Next battleSettings_802D2B2(void) {
    u32 kept_r3 = R3;
    R0 = load_round_battle_settings();
    R3 = kept_r3;
    RETURN_TO_CALLER();
}

/* ── battle_clearAIDataStateBlock ── */
enum {
    AI_STATE_BLOCK_OFFSET = 0xF0 /* where the state block starts within the object's AI data */
};

/* A battle object's AI data, layout as this function uses it: a 16-byte state block. */
typedef struct {
    u8 pad_00[AI_STATE_BLOCK_OFFSET];
    u32 unk_F0;
    u32 unk_F4;
    u32 unk_F8;
    u32 unk_FC;
} AiStateRecord;

/* Zero the 16-byte state block in a battle object's AI data.
 * Returns the block's address. */
u32 clear_ai_state_block(BattleObject *object) {
    AiStateRecord *ai_data = (AiStateRecord *)object->AIDataPtr;

    ai_data->unk_F0 = 0;
    ai_data->unk_F4 = 0;
    ai_data->unk_F8 = 0;
    ai_data->unk_FC = 0;
    return (uintptr_t)&ai_data->unk_F0;
}

Next battle_clearAIDataStateBlock(void) {
    clear_ai_state_block(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tickPlayerCustomState ── */
/* State block of this AI routine, inside the object's AI data */
#define AI_CUSTOM_STATE_OFFSET   0xF0
#define AI_CUSTOM_WORK_OFFSET    0xA0
#define oCustomState_Step        0x0 /* byte offset into the step handler table */
#define oCustomState_Initialized 0x8

/* Step 8: ai_pickTargetPanelAndStartAttack */
#define CUSTOM_STEP_PICK_TARGET_PANEL 8

/* register form: the step handlers take the state block in r6 and the work area in r7,
 * and r4, r6 and r7 must be restored after the call (the handlers may change them). */
static void call_custom_step(u32 handler, u32 step, u32 state, u32 work) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = step;
    R1 = handler;
    R6 = state;
    R7 = work;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run one tick of the player AI's custom state: set it up on first use,
 * then run the handler for the current step. */
void tick_player_custom_state(BattleObject *object) {
    u32 state = (uintptr_t)object->AIDataPtr + AI_CUSTOM_STATE_OFFSET;
    u32 work = (uintptr_t)object->AIDataPtr + AI_CUSTOM_WORK_OFFSET;

    if (LD8(state + oCustomState_Initialized) == 0) {
        ST8(state + oCustomState_Initialized, 1);
        ST16(state + oCustomState_Step, CUSTOM_STEP_PICK_TARGET_PANEL);
    }

    u32 step = LD8(state + oCustomState_Step);
    u32 handler = off_802D34C[step / sizeof(*off_802D34C)];
    call_custom_step(handler, step, state, work);
}

/* ai_tickPlayerCustomState(r5 = battle object); r0, r1, r3 etc. are left by the step handler */
Next ai_tickPlayerCustomState(void) {
    tick_player_custom_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── playerAI_stepTryAttackChipOnTarget ── */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY);
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 layer);
CurChipLookup lookup_current_chip(BattleObject *battle_object);
AttackChipResult try_execute_attack_chip(BattleObject *battle_obj, u32 caller_r2, u32 caller_r4, u32 caller_r7,
                                         u32 caller_r8, u32 caller_r9, u32 caller_r11, u32 caller_r12);

/* Object flag (ObjectFlags1 bit 9): a target with this set is not attacked */
#define TARGET_NO_ATTACK_FLAG 0x200u
#define NO_CHIP               0xFFFFu

enum {
    LAST_TARGET_CHECK_PHASE = 3, /* the target is checked up to this phase */
    AI_FLAG_CHIP_ATTACK = 4,     /* AI data flag set before firing the chip */
    AI_STEP_GIVE_UP = 4,
    AI_STEP_ATTACK_STARTED = 8
};

/* What the attack step hands back to its caller */

/* AI step: unless the object at the target's panel is flagged as not attackable,
 * try to use the current chip. Moves to the "attack started" step on success,
 * otherwise to the "give up" step.
 * chipExtra receives the chip hand address or the attack boost; it is not
 * written when the target is protected. */
ChipStepOutcome try_attack_chip_on_target(Rec_try_attack_chip_on_target_aiState *aiState, BattleObject *obj,
                                          u32 heldTarget, u32 heldOther, u32 callerCollision, u32 callerPointer,
                                          u32 callerValueA, u32 callerValueB, u32 *chipExtra) {
    ChipStepOutcome result;
    u32 searchedTarget = heldTarget;

    result.heldTarget = heldTarget;
    result.heldOther = heldOther;

    /* The target is only checked during the first phases */
    if (aiState->unk_04 <= LAST_TARGET_CHECK_PHASE) {
        u32 targetX, targetY;
        get_target_object_pos(obj, &targetX, &targetY);

        PanelActorSearch found = find_actor_with_collision_on_panel(targetX, targetY, obj->Alliance);
        searchedTarget = (uintptr_t)found.actor;

        if (found.actor != NULL) {
            if (found.actor->CollisionDataPtr->ObjectFlags1 & TARGET_NO_ATTACK_FLAG) {
                aiState->unk_00 = AI_STEP_GIVE_UP;
                result.started = 0;
                result.detail = TARGET_NO_ATTACK_FLAG;
                result.last = found.slot;
                return result;
            }
        }
    }

    CurChipLookup lookup = lookup_current_chip(obj);
    result.detail = lookup.offset;
    *chipExtra = (uintptr_t)lookup.hand;
    result.last = NO_CHIP;

    if (lookup.chip != NO_CHIP) {
        set_ai_data_flags(AI_FLAG_CHIP_ATTACK, obj);

        AttackChipResult attack = try_execute_attack_chip(obj, (uintptr_t)lookup.hand, searchedTarget, heldOther,
                                                          callerCollision, callerPointer, callerValueA, callerValueB);
        result.detail = attack.damage;
        *chipExtra = attack.attack_boost;

        if (attack.chip_id != NO_CHIP) {
            aiState->unk_04 = 0;
            aiState->unk_00 = AI_STEP_ATTACK_STARTED;
            result.started = 1;
            return result;
        }
    }

    /* No chip in hand, or it could not be executed */
    aiState->unk_00 = AI_STEP_GIVE_UP;
    result.started = 0;
    return result;
}

/* playerAI_stepTryAttackChipOnTarget(r5 = battle object, r6 = AI step state) -> r0 */
Next playerAI_stepTryAttackChipOnTarget(void) {
    ChipStepOutcome result = try_attack_chip_on_target(G(Rec_try_attack_chip_on_target_aiState, R6),
                                                       G(BattleObject, R5), R4, R7, R8, R9, R11, R12, &R2);
    R0 = result.started;
    R4 = result.heldTarget;
    R7 = result.heldOther;
    RETURN_TO_CALLER();
}

/* ── battle_aiPickRandomRowObject ── */
RowPickRegs pick_random_row_object_field(u32 r0_in, BattleObject *r5_in, AIAttackVars *saved_r7);

/* The values the random row-object picker leaves behind: the picked object's id (0 if the pick failed),
 * its attribute field and two further values that this step only passes on. */
typedef struct {
    u32 object_id;
    u32 attribute;
    u32 leftover_a;
    u32 leftover_b;
} call_battle_pickRandomRowObjectFields_810971A_result;

static inline call_battle_pickRandomRowObjectFields_810971A_result call_battle_pickRandomRowObjectFields_810971A(
    u32 panel_y, BattleObject *obj, AIAttackVars *attack_vars) {
    RowPickRegs picked = pick_random_row_object_field(panel_y, obj, attack_vars);
    return (call_battle_pickRandomRowObjectFields_810971A_result){picked.column_or_count, picked.row, picked.r2,
                                                                  picked.r3};
}

enum {
    ROW_PICK_AI_ACTION = 8,     /* value this step writes to the AI work struct */
    ROW_PICK_ATTEMPT_LIMIT = 2, /* the picker is skipped once the counter is above this */
    ROW_PICK_RETRY = 0,
    ROW_PICK_DONE = 2
};

/* Try to pick a random object in this object's panel row.
 * Returns ROW_PICK_DONE (and resets the counter) if the counter has passed its limit or the
 * picker returned non-zero, otherwise ROW_PICK_RETRY. The limit check skips the picker. */
static AiRowPickResult ai_pick_random_row_object(BattleObject *obj, Rec_ai_pick_random_row_object_ai_state *ai_state,
                                                 u32 attribute, u32 leftover_a, u32 leftover_b,
                                                 AIAttackVars *attack_vars) {
    AiRowPickResult result = {ROW_PICK_DONE, attribute, leftover_a, leftover_b};

    ai_state->unk_00 = ROW_PICK_AI_ACTION;

    if (ai_state->unk_04 <= ROW_PICK_ATTEMPT_LIMIT) {
        call_battle_pickRandomRowObjectFields_810971A_result picked =
            call_battle_pickRandomRowObjectFields_810971A(obj->PanelY, obj, attack_vars);
        result.attribute = picked.attribute;
        result.leftover_a = picked.leftover_a;
        result.leftover_b = picked.leftover_b;
        if (picked.object_id == 0) {
            result.status = ROW_PICK_RETRY;
            return result;
        }
    }

    ai_state->unk_04 = 0;
    return result;
}

/* battle_aiPickRandomRowObject(r5 = battle object, r6 = AI state) -> r0, flags */
Next battle_aiPickRandomRowObject(void) {
    u32 held4 = R4, held5 = R5, held6 = R6, held7 = R7;
    AiRowPickResult result = ai_pick_random_row_object(
        G(BattleObject, R5), G(Rec_ai_pick_random_row_object_ai_state, R6), R1, R2, R3, G(AIAttackVars, R7));
    R0 = result.status, R1 = result.attribute, R2 = result.leftover_a, R3 = result.leftover_b;
    R4 = held4, R5 = held5, R6 = held6, R7 = held7;
    RETURN_TO_CALLER();
}

/* ── ai_pickTargetPanelAndStartAttack ── */
u32 object_read_flags(BattleObject *object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
TargetPanel_battle_pickRandomTargetPanel pick_random_target_panel_battle_pickRandomTargetPanel(BattleObject *object,
                                                                                               u32 requiredFlags,
                                                                                               u32 forbiddenFlags);
SavedRegs_aiAttack_initVarsAndStart_80116AE init_attack_vars_and_start(u32 attackBoost2, u32 duration,
                                                                       u32 difficultyTier, BattleObject *battleObject,
                                                                       u32 r6, u32 savedR4, u32 savedR7);

enum {
    TARGETING_ALT_FLAG = 0x10, /* object flag that selects the second targeting table */
    PANEL_ATTACK_BOOST = 5,    /* AttackBoost2 of the started attack */
    PANEL_ATTACK_DURATION = 8, /* AttackDuration of the started attack */
    PANEL_ATTACK_TIER = 2      /* difficulty tier, stored as AttackVariant */
};

/* Pick a random target panel and start an attack against it, then advance the AI to its next step.
 * carried_value is handed on to the attack setup. */
void pick_target_panel_and_start_attack(BattleObject *user, Rec_pick_target_panel_and_start_attack_ai_state *ai_state,
                                        AIAttackVars *attack_vars, const u32 *default_filters, const u32 *alt_filters,
                                        u32 carried_value) {
    u32 object_flags = object_read_flags(user);

    /* Panel requirements for the random pick; they depend on the object's flags and alliance. */
    const u32 *filter_table = default_filters;
    if (object_flags & TARGETING_ALT_FLAG) {
        filter_table = alt_filters;
    }

    PanelParamPair filters = get_alliance_dependent_panel_param_args(filter_table, user);
    TargetPanel_battle_pickRandomTargetPanel target =
        pick_random_target_panel_battle_pickRandomTargetPanel(user, filters.param, filters.args);

    attack_vars->TargetPanelX = target.x;
    attack_vars->TargetPanelY = target.y;
    attack_vars->TargetObjectPtr = NULL;
    attack_vars->ScratchVarWord = 0;

    init_attack_vars_and_start(PANEL_ATTACK_BOOST, PANEL_ATTACK_DURATION, PANEL_ATTACK_TIER, user, (uintptr_t)ai_state,
                               carried_value, (uintptr_t)attack_vars);

    /* Advance the AI to its next step and reset the halfword at the start of its state. */
    ai_state->unk_04++;
    ai_state->unk_00 = 0;
}

/* ai_pickTargetPanelAndStartAttack(r5 = object, r6 = AI state, r7 = attack vars) -> r0 = 3 */
Next ai_pickTargetPanelAndStartAttack(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    pick_target_panel_and_start_attack(G(BattleObject, R5), G(Rec_pick_target_panel_and_start_attack_ai_state, R6),
                                       G(AIAttackVars, R7), G(u32, A_byte_802D410), G(u32, A_byte_802D420), R4);
    R4 = saved_r4;
    R7 = saved_r7;
    R0 = 3;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1;
} call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){R1};
}

typedef struct {
    u32 r0, r1, r4, r5, r6, r7;
} call_battle_pickRandomRowObjectFields_810971A_result_battle_pickRandomTargetPanel;
/* register form: generated wrapper: battle_pickRandomRowObjectFields_810971A has no typed C interface yet */
static inline call_battle_pickRandomRowObjectFields_810971A_result_battle_pickRandomTargetPanel
call_battle_pickRandomRowObjectFields_810971A_battle_pickRandomTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_pickRandomRowObjectFields_810971A);
    return (call_battle_pickRandomRowObjectFields_810971A_result_battle_pickRandomTargetPanel){R0, R1, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r1, r5, r7;
} call_battle_pickRandomPanelAlongRow_result;
/* register form: generated wrapper: battle_pickRandomPanelAlongRow has no typed C interface yet */
static inline call_battle_pickRandomPanelAlongRow_result call_battle_pickRandomPanelAlongRow(u32 r0, u32 r1, u32 r2,
                                                                                             u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_pickRandomPanelAlongRow);
    return (call_battle_pickRandomPanelAlongRow_result){R0, R1, R5, R7};
}

typedef struct {
    u32 r0, r1, r4, r5, r6, r7;
} call_object_getPanelsInRowFiltered_result;
/* register form: generated wrapper: object_getPanelsInRowFiltered has no typed C interface yet */
static inline call_object_getPanelsInRowFiltered_result call_object_getPanelsInRowFiltered(u32 r0, u32 r2, u32 r3,
                                                                                           u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInRowFiltered);
    return (call_object_getPanelsInRowFiltered_result){R0, R1, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r2, r3, r7;
} call_GetPositiveSignedRNG_result_battle_pickRandomTargetPanel;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_pickRandomTargetPanel
call_GetPositiveSignedRNG_battle_pickRandomTargetPanel(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_pickRandomTargetPanel){R0, R2, R3, R7};
}

typedef struct {
    u32 r3;
} call_object_removePanelReserve_result;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result call_object_removePanelReserve(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result){R3};
}

#define ROW_FIRST         1
#define ROW_LAST          3
#define FRAME_SIZE        0x30 /* same stack depth as the original */
#define CANDIDATES_OFFSET 8    /* candidate list within the frame */

/* Pick a random target panel in rows 1-3. Candidates are packed one per byte as x | y << 4.
 * Falls back to the object's own panel if no row offers a candidate. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
TargetPanel_battle_pickRandomTargetPanel pick_random_target_panel_battle_pickRandomTargetPanel(BattleObject *object,
                                                                                               u32 requiredFlags,
                                                                                               u32 forbiddenFlags) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)object;
    TargetPanel_battle_pickRandomTargetPanel target;
    u8 *candidates;
    u32 next, count, row;

    /* register form: the candidate list lives on the guest stack, and its address is passed
     * to object_getPanelsInRowFiltered */
    SP -= FRAME_SIZE;
    candidates = G(u8, SP + CANDIDATES_OFFSET);

    /* Hold the object's own panel while searching. */
    call_object_reservePanel(LD8((u32)(uintptr_t)object + oBattleObject_PanelX),
                             LD8((u32)(uintptr_t)object + oBattleObject_PanelY), (u32)(uintptr_t)object);

    /* First choice: one random panel along each row that has something to target. */
    next = (u32)(uintptr_t)candidates;
    count = 0;
    for (row = ROW_FIRST; row <= ROW_LAST; row++) {
        call_battle_pickRandomRowObjectFields_810971A_result_battle_pickRandomTargetPanel found =
            call_battle_pickRandomRowObjectFields_810971A_battle_pickRandomTargetPanel(row, (u32)(uintptr_t)object);
        if (found.r0 != 0) {
            call_battle_pickRandomPanelAlongRow_result panel = call_battle_pickRandomPanelAlongRow(
                found.r0, found.r1, requiredFlags, forbiddenFlags, 0, (u32)(uintptr_t)object);
            u32 packed = panel.r0 | (panel.r1 << 4);
            ST8(next, packed);
            if (packed != 0) {
                count++;
            }
            next++;
        }
    }

    /* Second choice: every panel passing the filter in those rows. */
    if (count == 0) {
        next = (u32)(uintptr_t)candidates;
        for (row = ROW_FIRST; row <= ROW_LAST; row++) {
            if (call_battle_pickRandomRowObjectFields_810971A_battle_pickRandomTargetPanel(row, (u32)(uintptr_t)object)
                    .r0 != 0) {
                u32 added = call_object_getPanelsInRowFiltered(row, requiredFlags, forbiddenFlags, next).r0;
                count += added;
                next += added;
            }
        }
    }

    if (count == 0) {
        target.x = LD8((u32)(uintptr_t)object + oBattleObject_PanelX);
        target.y = LD8((u32)(uintptr_t)object + oBattleObject_PanelY);
    } else {
        u32 index = (u32)bios_divide(call_GetPositiveSignedRNG_battle_pickRandomTargetPanel().r0, count).remainder;
        u32 packed = LD8((u32)(uintptr_t)candidates + index);
        target.x = packed & 7;
        target.y = packed >> 4;
    }

    call_object_removePanelReserve(LD8((u32)(uintptr_t)object + oBattleObject_PanelX),
                                   LD8((u32)(uintptr_t)object + oBattleObject_PanelY), (u32)(uintptr_t)object);

    SP += FRAME_SIZE;
    TargetPanel_battle_pickRandomTargetPanel closed_result = target;
    R5 = kept_r5;
    return closed_result;
}

/* battle_pickRandomTargetPanel(r2 = required panel flags, r3 = forbidden panel flags,
 *                              r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_pickRandomTargetPanel(void) {
    u32 savedR4 = R4, savedR7 = R7;
    TargetPanel_battle_pickRandomTargetPanel target =
        pick_random_target_panel_battle_pickRandomTargetPanel(G(BattleObject, R5), R2, R3);
    R0 = target.x;
    R1 = target.y;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── playerAI_dispatchPickStateStep_802D4C6 ── */
/* Calls one pick-state handler through its code address, as the original's
 * `mov lr, pc; bx r1` does. The handler gets r0 = state byte, r1 = its address,
 * r6/r7 = the two AI data pointers, and the other registers as the caller left them. */
static void invoke_pick_handler(
    u32 handler, u32 state, u32 state_ptr,
    u32 ai_ptr) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    R6 = state_ptr;
    R7 = ai_ptr;
    GUEST_CALL_ADDR(handler);
}

/* Reads the AI state byte and calls the matching pick-state handler.
 * The state byte is used as a byte offset into the handler table, not as an index. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void dispatch_pick_state_step(BattleObject *battle_object, u32 entry_r2, u32 entry_r3, u32 entry_r4, u32 entry_r8,
                              u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R3 = entry_r3;
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)battle_object;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    AIData *ai_data = battle_object->AIDataPtr;
    u8 *state_ptr = G(u8, (uintptr_t)ai_data + 0xF0); /* the original subtracts 0xF, then adds 0xFF */
    u32 ai_ptr = (uintptr_t)ai_data + 0xA0;
    u32 state = *state_ptr;
    u32 handler = off_802D4E4[state / sizeof(*off_802D4E4)];
    invoke_pick_handler(handler, state, (u32)(uintptr_t)state_ptr, ai_ptr);
    R4 = kept_r4;
}

/* Adapter: the original pops r4, r6, r7 and lr from the stack after the handler returns,
 * so restore them to their entry values before returning. */
Next playerAI_dispatchPickStateStep_802D4C6(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7, return_lr = LR;
    dispatch_pick_state_step(G(BattleObject, R5), R2, R3, R4, R8, R9, R11, R12);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── playerAI_startRandomChipUnlessTargetFlag200_802D4F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_802D4F0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY);
typedef struct {
    u32 value;
    u32 value2;
} call_ai_getTargetObjectPos_result_sub_802D4F0;
/* generated wrapper: ai_getTargetObjectPos calls its typed function get_target_object_pos directly (C values, no guest registers) */
static inline call_ai_getTargetObjectPos_result_sub_802D4F0 call_ai_getTargetObjectPos_sub_802D4F0(
    BattleObject *battleObject) {
    u32 x;
    u32 y;
    get_target_object_pos(battleObject, &x, &y);
    return (call_ai_getTargetObjectPos_result_sub_802D4F0){x, y};
}

typedef struct {
    BattleObject *r0;
    u32 r2, r3, r6;
} call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_result_sub_802D4F0;
/* register form: generated wrapper: ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 has no typed C interface yet */
static inline call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_result_sub_802D4F0
call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_sub_802D4F0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486);
    return (call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_result_sub_802D4F0){G(BattleObject, R0),
                                                                                                 R2, R3, R6};
}

u32 pick_random_entry_by_stat_tier(BattleObject *battle_object, u32 *rollQuotient);
/* generated wrapper: battle_pickRandomEntryByStatTier calls its typed function pick_random_entry_by_stat_tier directly (C values, no guest registers) */
static inline u32 call_battle_pickRandomEntryByStatTier(BattleObject *battle_object) {
    u32 rollQuotient;
    u32 result = pick_random_entry_by_stat_tier(battle_object, &rollQuotient);
    return result;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u32 call_getChip8021DA8_sub_802D4F0(u32 which_chip) {
    ChipDataPtr result = chip_data_ptr_getChip8021DA8(which_chip);
    return (u32)(uintptr_t)result.addr;
}

typedef struct {
    u32 r1, r2;
    bool c, v;
} call_object_setAttack5_result;
/* register form: generated wrapper: object_setAttack5 has no typed C interface yet */
static inline call_object_setAttack5_result call_object_setAttack5(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack5);
    return (call_object_setAttack5_result){R1, R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_802D4F0;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_802D4F0
call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_802D4F0(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_802D4F0){R0, R6};
}

/* Note on the last check: it reported no compile error, register violation or behaviour
 * difference. All 6 captured calls were out of domain, so nothing was compared, and the
 * report gives no cause. The logic below was re-read against the assembly and is unchanged;
 * it is still unverified by test. The harness's out-of-domain reason for these snapshots is
 * what needs checking next. */

/* Fields of the AI decision state at r6 */
#define AI_STATE_STEP                0 /* u16: next step of the AI */
#define AI_STATE_COUNTER_sub_802D4F0 4 /* u16: a target is only looked for while this is <= 3 */
#define AI_STATE_DELAY               6 /* u16: wait time before attacking */
#define AI_STATE_SOUND_DONE          8 /* u8: the sound has already been played */

/* Fields of ChipData */
#define CHIP_EXTRA_DAMAGE    0x0A
#define CHIP_ATTACK_TYPE     0x0B
#define CHIP_DIFFICULTY_TIER 0x0C
#define CHIP_PWR_ATK_STATE   0x0F
#define CHIP_ATTACK_BOOST    0x10
#define CHIP_DAMAGE          0x1A

static void encode_carry_overflow(bool carry, bool overflow, AiChipChoice *out) {
    if (overflow) {
        out->cmp_a = carry ? 0x80000000 : 0x7FFFFFFF;
        out->cmp_b = carry ? 1 : 0xFFFFFFFF;
    } else {
        out->cmp_a = 0;
        out->cmp_b = carry ? 0 : 1;
    }
}

/* Is there an actor on the target's panel with object flag 0x200 set? */
static bool target_panel_has_flagged_actor(BattleObject *obj) {
    call_ai_getTargetObjectPos_result_sub_802D4F0 target = call_ai_getTargetObjectPos_sub_802D4F0(obj);
    u32 alliance = obj->Alliance;
    BattleObject *actor = call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_sub_802D4F0(
                              target.value, target.value2, alliance)
                              .r0;

    if (actor == 0) {
        return false;
    }

    CollisionData *collision = G(CollisionData, G(BattleObject, actor)->CollisionDataPtr);
    return (collision->ObjectFlags1 & (1 << 9)) != 0;
}

/* Roll a random chip and load its attack parameters into the attack variables. */
static AiChipChoice set_up_random_chip(BattleObject *obj, Rec_ai_decide_chip_attack_ai_state *ai_state,
                                       Rec_set_up_random_chip_attack_vars *attack_vars) {
    ai_state->unk_04 = 0;

    u32 chip_id = call_battle_pickRandomEntryByStatTier(obj);
    attack_vars->ChipID = chip_id;

    u32 chip = call_getChip8021DA8_sub_802D4F0(chip_id);
    attack_vars->AiDifficultyTier = LD8(chip + CHIP_DIFFICULTY_TIER);
    attack_vars->AttackBoost2 = LD32(chip + CHIP_ATTACK_BOOST);
    attack_vars->Damage = LD16(chip + CHIP_DAMAGE);
    attack_vars->ExtraDamage = LD8(chip + CHIP_EXTRA_DAMAGE) | 0x80;

    /* Chip 0x153 takes its damage from chip 0x52. */
    if (attack_vars->ChipID == 0x153) {
        u32 damage_chip = call_getChip8021DA8_sub_802D4F0(0x52);
        attack_vars->Damage = LD16(damage_chip + CHIP_DAMAGE);
    }

    call_object_setAttack5_result attack = call_object_setAttack5(LD8(chip + CHIP_ATTACK_TYPE), (u32)(uintptr_t)obj);

    attack_vars->PwrAtkState = LD8(chip + CHIP_PWR_ATK_STATE);
    ai_state->unk_00 = 8;

    AiChipChoice result;
    result.used_chip = 1;
    result.r1 = attack.r1;
    encode_carry_overflow(attack.c, attack.v, &result);
    return result;
}

/* A flagged actor is on the target's panel: hold the chip and wait. */
static AiChipChoice wait_before_attacking(BattleObject *obj, Rec_ai_decide_chip_attack_ai_state *ai_state) {
    ai_state->unk_00 = 4;

    u32 stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_802D4F0(0x2C, obj).r0;
    u32 delay = 6;
    if (stat == 0xB || stat == 0xC) {
        delay = 2;
    }
    ai_state->unk_06 = delay;

    AiChipChoice result;
    result.used_chip = 0;
    result.r1 = 6;
    result.cmp_a = stat;
    result.cmp_b = (stat == 0xB) ? 0xB : 0xC;
    return result;
}

/* AI chip decision: play the sound once, then either wait or set up a random chip attack. */
AiChipChoice ai_decide_chip_attack(u32 r2, BattleObject *obj, Rec_ai_decide_chip_attack_ai_state *ai_state,
                                   Rec_set_up_random_chip_attack_vars *attack_vars) {
    if (ai_state->unk_08 == 0) {
        ai_state->unk_08 = 1;
        call_PlaySoundEffect_sub_802D4F0(0x182, r2);
    }

    if (ai_state->unk_04 <= 3 && target_panel_has_flagged_actor(obj)) {
        return wait_before_attacking(obj, ai_state);
    }

    return set_up_random_chip(obj, ai_state, attack_vars);
}

Next playerAI_startRandomChipUnlessTargetFlag200_802D4F0(void) {
    AiChipChoice choice = ai_decide_chip_attack(R2, G(BattleObject, R5), G(Rec_ai_decide_chip_attack_ai_state, R6),
                                                G(Rec_set_up_random_chip_attack_vars, R7));
    R0 = choice.used_chip;
    RETURN_TO_CALLER();
}

/* ── ai_tryPickRowObject ── */
RowPickRegs pick_random_row_object_field(u32 r0_in, BattleObject *r5_in, AIAttackVars *saved_r7);

enum { PICK_FAILED = 0, PICK_KEEP_TRYING = 2, PICK_STATE_AFTER_GIVE_UP = 8 };

typedef struct {
    u32 status;
    RowPickRegs pick;
} RowPickAttempt;

/* ai_tryPickRowObject: 0802D588-0802D5A8 THUMB, bn6f asm03_0.s:16471.
 * Picks a random object in the battle object's row and counts down the attempt
 * counter of the pick state. The status says to keep trying while attempts remain.
 * If nothing was picked or the attempts ran out, the pick state moves on and the
 * status is failure. The rest of the picker's result is handed back to the caller. */
RowPickAttempt try_pick_row_object(BattleObject *battle_object, Rec_try_pick_row_object_pick_state *pick_state,
                                   AIAttackVars *attack_vars) {
    RowPickAttempt attempt;
    attempt.pick = pick_random_row_object_field(battle_object->PanelY, battle_object, attack_vars);

    if (attempt.pick.column_or_count == 0) {
        pick_state->unk_00 = PICK_STATE_AFTER_GIVE_UP;
        attempt.status = PICK_FAILED;
        return attempt;
    }

    /* Count down one attempt. The 16-bit store truncates; the zero test uses the 32-bit difference. */
    u32 attempts_left = pick_state->unk_06 - 1;
    pick_state->unk_06 = attempts_left;
    if (attempts_left == 0) {
        pick_state->unk_00 = PICK_STATE_AFTER_GIVE_UP;
        attempt.status = PICK_FAILED;
        return attempt;
    }

    attempt.status = PICK_KEEP_TRYING;
    return attempt;
}

/* ai_tryPickRowObject(r5 = battle object, r6 = pick state) -> r0 */
Next ai_tryPickRowObject(void) {
    u32 attack_vars = R7;
    RowPickAttempt attempt =
        try_pick_row_object(G(BattleObject, R5), G(Rec_try_pick_row_object_pick_state, R6), G(AIAttackVars, R7));
    R0 = attempt.status;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomEntryByStatTier ── */
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

/* Navi stat whose value, in hundreds, selects the tier. */
#define TIER_STAT_ID  0x3E
#define STAT_PER_TIER 100

/* byte_802D5E4 holds halfword entries, three per tier. The top tier draws from
 * six, so it takes in the three entries that follow its own row. */
#define ENTRIES_PER_TIER 3
#define ENTRIES_TOP_TIER 6
#define TOP_TIER         9

/* Pick a random table entry for the tier given by the navi's stat:
 * below 200 is tier 0, then one tier per further 100, capped at 9.
 * *rollQuotient receives the magnitude of the quotient of the random roll, which the original also hands back. */
u32 pick_random_entry_by_stat_tier(BattleObject *battle_object, u32 *rollQuotient) {
    s32 stat = navi_stats_hword_for_object(battle_object, TIER_STAT_ID);
    s32 hundreds = stat / STAT_PER_TIER;

    s32 tier = 0;
    if (hundreds > 1) {
        tier = hundreds - 1;
        if (tier > TOP_TIER) {
            tier = TOP_TIER;
        }
    }

    const u16 *row = &byte_802D5E4[tier * ENTRIES_PER_TIER];

    s32 roll = call_GetPositiveSignedRNG();
    s32 choices = (tier == TOP_TIER) ? ENTRIES_TOP_TIER : ENTRIES_PER_TIER;
    s32 quotient = roll / choices;
    s32 index = roll % choices;

    *rollQuotient = quotient < 0 ? -quotient : quotient;
    return row[index];
}

Next battle_pickRandomEntryByStatTier(void) {
    u32 rollQuotient;
    R0 = pick_random_entry_by_stat_tier(G(BattleObject, R5), &rollQuotient);
    RETURN_TO_CALLER();
}

/* ── memBlock_ClearWorkArea_802D638 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Leftover values ZeroFillByWord leaves in the BIOS CpuSet control registers. */
typedef struct {
    u32 cpuset_control;
    u32 cpuset_scratch;
} call_ZeroFillByWord_result_memBlock_ClearWorkArea_802D638;

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_memBlock_ClearWorkArea_802D638(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size of the memBlock work buffer in bytes. */
enum { MEMBLOCK_WORK_AREA_BYTES = 0x20 };

/* Clear the memBlock work area: zero-fill the 32-byte work buffer at byte_2000070. */
void clear_memblock_work_area(void) {
    call_ZeroFillByWord_memBlock_ClearWorkArea_802D638(A_byte_2000070, MEMBLOCK_WORK_AREA_BYTES);
}

/* memBlock_ClearWorkArea_802D638(lr) -> nothing; r2/r3 are left as the callee set them. */
Next memBlock_ClearWorkArea_802D638(void) {
    clear_memblock_work_area();
    RETURN_TO_CALLER();
}

/* ── battleObject_incrementCollisionRegion_802D644 ── */
enum {
    COLLISION_REGION_COUNT_MAX = 0xFF, /* the per-region counter is one byte */
    PALETTE_BUS_START = 0x05000000,    /* palette RAM and its mirrors */
    PALETTE_BUS_SIZE = 0x01000000
};

/* Increment the collision-region counter for this region index, saturating at
 * COLLISION_REGION_COUNT_MAX. The stored byte is updated only when the new value
 * fits in a byte, so a full counter stays full. Returns the incremented value
 * (one past the maximum when the counter was already full).
 * The index is not range-checked. If it reaches palette RAM, the hardware turns
 * a byte store into the same byte in both halves of the halfword, so both
 * bytes are written here. */
u32 increment_collision_region(u32 index) {
    u32 count = byte_2000070[index] + 1;
    if (count <= COLLISION_REGION_COUNT_MAX) {
        if (A_byte_2000070 + index - PALETTE_BUS_START < PALETTE_BUS_SIZE) {
            u32 halfword_start = index & ~1; /* the counter table starts on an even address */
            byte_2000070[halfword_start] = count;
            byte_2000070[halfword_start + 1] = count;
        } else {
            byte_2000070[index] = count;
        }
    }
    return count;
}

Next battleObject_incrementCollisionRegion_802D644(void) {
    increment_collision_region(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getSpawnSlotByte ── */
/* Byte `slot` of the spawn slot table in EWRAM, used by the battle's version-specific boss spawn check. */
u32 spawn_slot_byte(u32 slot) {
    return byte_2000070[slot];
}

/* battle_getSpawnSlotByte(r0 = slot) -> r0 = its byte */
Next battle_getSpawnSlotByte(void) {
    R0 = spawn_slot_byte(R0);
    RETURN_TO_CALLER();
}

/* ── storeByteToArray2000070_802D658 ── */
/*
 * storeByteToArray2000070_802D658: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D658-0802D65E
 * THUMB, bn6f asm03_0.s:16567). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D658_typed) */
static Next L_storeByteToArray2000070_802D658(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0802D658: ldr r2, off_802D698 // =byte_2000070 */
    r2 = A_byte_2000070;
    /* 0802D65A: strb r1, [r2,r0] */
    ST8(r2 + r0, r1);
    /* 0802D65C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_802D658_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_storeByteToArray2000070_802D658);
    LR = return_address;
}

/*
 * storeByteToArray2000070_802D658(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next storeByteToArray2000070_802D658(void) {
    sub_802D658_typed(R0, R1);
    return DONE;
}

/* ── battle_clearObjectIndexedByte ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_test(u32 flag);
u32 set_indexed_table_byte(u32 index, u32 offset, u8 value);

enum {
    /* Event flag OBJECT_KEEP_FLAG_BASE + index protects that object index from being cleared. */
    OBJECT_KEEP_FLAG_BASE = 0x196,
    /* Object indices that are never cleared. */
    FIRST_EXEMPT_INDEX = 0xD,
    SECOND_EXEMPT_INDEX = 0xA,
    /* Entry of the 16-byte-per-entry table that holds one byte per object index. */
    OBJECT_BYTE_TABLE_ENTRY = 0xA
};

/* While event 0x1D8 is set, zero this object's byte in the object byte table entry,
 * unless the object's own keep flag is set or its index is exempt.
 * Returns what the last callee leaves for the caller: the address of the tested flag byte
 * after a flag test, or the result of the table write. */
u32 clear_object_indexed_byte(u32 index) {
    /* The event flag number is passed as its high and low bytes. */
    EventFlagByte gate = story_flag_test_from_immediate(EVENT_1D8 >> 8, EVENT_1D8 & 0xFF);
    if ((gate.value & gate.mask) == 0) {
        return gate.address;
    }

    EventFlagByte keep = story_flag_test(OBJECT_KEEP_FLAG_BASE + index);
    if ((keep.value & keep.mask) != 0) {
        return keep.address;
    }
    if (index == FIRST_EXEMPT_INDEX || index == SECOND_EXEMPT_INDEX) {
        return keep.address;
    }

    return set_indexed_table_byte(0, OBJECT_BYTE_TABLE_ENTRY, index);
}

/* battle_clearObjectIndexedByte(r0 = object index) -> r3 */
Next battle_clearObjectIndexedByte(void) {
    R3 = clear_object_indexed_byte(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initPlayerTracker_802D6A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline u32 call_battle_findPlayer(u32 alliance) {
    return (u32)(uintptr_t)find_player_actor(alliance).actor;
}

/* Reset the player tracker: clear the flag word, store the player objects
 * found for alliance 0 and 1, and set the active byte. */
void init_player_tracker(void) {
    /* Player tracker block */
    dword_203C970 = 0;

    u32 firstSide = call_battle_findPlayer(0);
    dword_203C978 = firstSide;

    u32 secondSide = call_battle_findPlayer(1);
    dword_203C97C = secondSide;
    byte_203C974 = 1;
}

/* battle_initPlayerTracker_802D6A0 (0802D6A0): no arguments. The original pops
 * the saved registers before returning, so they hand back their entry values;
 * the callees' other results are left as the last call set them. */
Next battle_initPlayerTracker_802D6A0(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_player_tracker();
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_tickTwoSlotStateMachine_802D6C4 ── */
u32 zero_return_value(void);
/* generated wrapper: sub_802DD1E calls its typed function zero_return_value directly (C values, no guest registers) */
static inline u32 call_sub_802DD1E_typed(u32 arg) {
    return zero_return_value();
}

/* register form: calls battle_setAiFlag8000000IfObject_802DD10 outside this file, which has no typed C interface yet */
static void sub_802DD10_typed(u32 arg) {
    R0 = arg;
    GUEST_CALL(battle_setAiFlag8000000IfObject_802DD10);
}

/* register form: calls ai_checkUnk48FlagSet_802DD4A outside this file, which has no typed C interface yet */
static u32 sub_802DD4A_typed(u32 arg) {
    R0 = arg;
    GUEST_CALL(ai_checkUnk48FlagSet_802DD4A);
    return R0;
}

/* tick drive on the two A_dword_203C970-state objects.
 * If the state byte at +3 is 0, run sub_802DD1E on each of the two pointers (base+8, base+0xC),
 * calling battle_setAiFlag8000000IfObject_802DD10 on whichever returns nonzero, then mark the gate byte +3 with 4.
 * Otherwise poll both with ai_checkUnk48FlagSet_802DD4A; if both return zero, clear byte +4 to 0.
 * Returns byte_203C974 (state at base+4) in r0, with NZ set as for a plain load. */
u32 tick_state(Rec_tick_state_base *base) {
    u8 gate = base->unk_03;

    if (gate == 0) {
        u32 a = (u32)(uintptr_t)base->unk_08;
        if (call_sub_802DD1E_typed(a) != 0) {
            sub_802DD10_typed(a);
        }

        u32 b = (u32)(uintptr_t)base->unk_0C;
        if (call_sub_802DD1E_typed(b) != 0) {
            sub_802DD10_typed(b);
        }

        base->unk_03 = 4;
    } else {
        u32 a = (u32)(uintptr_t)base->unk_08;
        if (sub_802DD4A_typed(a) != 0) {
            return base->unk_04;
        }
        u32 c = (u32)(uintptr_t)base->unk_0C;
        if (sub_802DD4A_typed(c) != 0) {
            return base->unk_04;
        }
        base->unk_04 = 0;
    }
    return base->unk_04;
}

Next battle_tickTwoSlotStateMachine_802D6C4(void) {
    u32 result = tick_state(G(Rec_tick_state_base, A_dword_203C970));
    R0 = result;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_attackLandDelayedHitStep ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 check_emerge_direction_flip(BattleObject *battleObject);
void refresh_sprite_and_arm(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    LANDING_CLEARED_FLAGS = 0x1C41, /* ObjectFlags1 bits dropped on landing */
    LANDING_CLEARED_FLAGS2 = 0x10,  /* ObjectFlags2 bit dropped on landing */
    LANDING_ANIMATION = 4,
    LANDING_DONE = 4,      /* nonzero AttackElement: the landing has happened */
    HIT_ELEMENT_ACTIVE = 4 /* written when the delay after landing runs out */
};

/* Delayed-hit landing step of the attack AI. On the first call the attacker snaps onto its future
 * panel, refreshes its sprite and clears its related pointers. Every call then counts down the step
 * timer, and once it runs out the hit element is set. */
static void ai_attackLandDelayedHitStep_body(BattleObject *obj, AIAttackVars *vars) {
    if (vars->AttackElement == 0) {
        /* First call: land on the future panel. */
        u8 panelX = obj->FuturePanelX;
        obj->PanelX = panelX;
        u8 panelY = obj->FuturePanelY;
        obj->PanelY = panelY;
        remove_panel_reserve(panelX, panelY, (uintptr_t)obj);
        set_coordinates_from_panels(obj);
        *(u32 *)&obj->Z = 0; /* the whole word of the height is cleared */
        update_collision_panels_object_updateCollisionPanels(obj);
        obj->DirectionFlip = check_emerge_direction_flip(obj);
        refresh_sprite_and_arm(obj);
        clear_object_flags(LANDING_CLEARED_FLAGS, obj);
        clear_object_flags2(LANDING_CLEARED_FLAGS2, obj);
        set_object_animation_object_setAnimation(obj, LANDING_ANIMATION);
        obj->RelatedObject1Ptr = NULL;
        obj->AIDataPtr->TempAttackObjectPtr = NULL;
        set_collision_region_object_setCollisionRegion(obj, 1);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
        vars->AttackElement = LANDING_DONE;
    }

    /* Count the step timer down. Once it is no longer positive, mark the hit element. */
    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining <= 0) {
        *(u16 *)&vars->HitElement = HIT_ELEMENT_ACTIVE; /* halfword: also zeroes AttackElement */
    }
}

/* ai_attackLandDelayedHitStep: r5 = battle object, r7 = AI attack vars. */
Next ai_attackLandDelayedHitStep(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    ai_attackLandDelayedHitStep_body(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenExitAttackState_802D8F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_struct2035280_byte_1c(u8 value);
/* generated wrapper: battle_setByte203529C_801E0D0 calls its typed function set_struct2035280_byte_1c directly (C values, no guest registers) */
static inline void call_sub_801E0D0_sub_802D8F0(u32 value) {
    set_struct2035280_byte_1c((u8)value);
}

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIDataUnk0x48Flag calls its typed function set_ai_data_flag_bits directly (C values, no guest registers) */
static inline void call_SetAIDataUnk0x48Flag(u32 flag_bits, BattleObject *battle_object) {
    set_ai_data_flag_bits(flag_bits, battle_object);
}

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
/* generated wrapper: ClearAIDataUnk0x48Flag calls its typed function clear_ai_data_flags_ClearAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline void call_ClearAIDataUnk0x48Flag_sub_802D8F0(u32 clear_mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(clear_mask, battle_object);
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
/* generated wrapper: ClearAIData_Unk_44_Flag calls its typed function clear_ai_data_flags_ClearAIData_Unk_44_Flag directly (C values, no guest registers) */
static inline void call_ClearAIData_Unk_44_Flag_sub_802D8F0(u32 mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(mask, battle_object);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
typedef struct {
    bool c;
    bool v;
} call_object_exitAttackState_result_sub_802D8F0;
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline call_object_exitAttackState_result_sub_802D8F0 call_object_exitAttackState_sub_802D8F0(
    BattleObject *battle_object, u32 unused_r6, u32 unused_r7) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(battle_object);
    return (call_object_exitAttackState_result_sub_802D8F0){
        (u32)(0u - result.carry) + (u32)result.carry < (u32)(0u - result.carry),
        ((~((u32)(0u - result.carry) ^ (u32)result.carry) &
          ((u32)(0u - result.carry) ^ ((u32)(0u - result.carry) + (u32)result.carry))) >>
         31) != 0};
}

enum {
    /* AI data flag bits changed when the timed attack ends */
    ATTACK_END_SET_FLAGS_48 = 0x4000,   /* set in the flags word at 0x48 */
    ATTACK_END_CLEAR_FLAGS_48 = 0x1800, /* cleared in the flags word at 0x48 */
    ATTACK_END_CLEAR_FLAGS_44 = 0x8600  /* cleared in the flags word at 0x44 */
};

/* Counts down the attack's step timer. A new attack starts with the default
 * timeout and attack element. When the timer runs out, the attack ends. */
static void step_attack_timer(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->AttackElement == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    if (attack_vars->StepTimer-- != 0) {
        return;
    }

    /* Timer expired: clear the attack state and exit the attack. */
    call_sub_801E0D0_sub_802D8F0(0);
    call_SetAIDataUnk0x48Flag(ATTACK_END_SET_FLAGS_48, object);
    call_ClearAIDataUnk0x48Flag_sub_802D8F0(ATTACK_END_CLEAR_FLAGS_48, object);
    call_ClearAIData_Unk_44_Flag_sub_802D8F0(ATTACK_END_CLEAR_FLAGS_44, object);
    /* The last two arguments are unused by the exit. */
    call_object_exitAttackState_sub_802D8F0(object, 0, 0);
}

/* aiAttack_waitThenExitAttackState_802D8F0: 0802D8F0-0802D926 THUMB, bn6f asm03_0.s:16922
 * inputs: r5 r6 r7 lr; outputs: lr (the flags are clobbered) */
Next aiAttack_waitThenExitAttackState_802D8F0(void) {
    step_attack_timer(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_returnToFuturePanelTick_802D950 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 check_emerge_direction_flip(BattleObject *battleObject);
void refresh_sprite_and_arm(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

enum {
    RETURN_CLEARED_FLAGS = 0x1C41, /* ObjectFlags1 bits dropped on return */
    RETURN_CLEARED_FLAGS2 = 0x10,  /* ObjectFlags2 bit dropped on return */
    RETURN_ANIMATION = 4,          /* animation started on the future panel */
    RETURN_WAIT_TICKS = 4          /* length of the pause after returning */
};

/* On the first tick the object is snapped to its future panel, its panel reservation and collision are
 * refreshed, and its animation and AI links are reset. Every tick then counts the step timer down, and
 * when it runs out the attack goes back to its starting step. */
static void returnToFuturePanelTick(BattleObject *object, AIAttackVars *attackVars) {
    /* AttackElement is zero until the return has been set up. */
    if (attackVars->AttackElement == 0) {
        u8 futurePanelX = object->FuturePanelX;
        object->PanelX = futurePanelX;
        u8 futurePanelY = object->FuturePanelY;
        object->PanelY = futurePanelY;

        remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        *(u32 *)&object->Z = 0; /* the whole word at Z is cleared */
        update_collision_panels_object_updateCollisionPanels(object);
        object->DirectionFlip = check_emerge_direction_flip(object);
        refresh_sprite_and_arm(object);
        clear_object_flags(RETURN_CLEARED_FLAGS, object);
        clear_object_flags2(RETURN_CLEARED_FLAGS2, object);
        set_object_animation_object_setAnimation(object, RETURN_ANIMATION);

        object->RelatedObject1Ptr = NULL;
        object->AIDataPtr->TempAttackObjectPtr = NULL;
        object->AIDataPtr->AIScriptOffset = 0;

        attackVars->StepTimer = RETURN_WAIT_TICKS;
        attackVars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    /* Count the step timer down. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        /* Halfword write: sets the step and clears the set-up byte after it. */
        *(u16 *)&attackVars->HitElement = AI_ATTACK_STEP_START;
    }
}

Next aiAttack_returnToFuturePanelTick_802D950(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    returnToFuturePanelTick(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_initNaviObjectFromStats ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_getObjectNameID_8011020_result;
/* register form: generated wrapper: battle_getObjectNameID_8011020 has no typed C interface yet */
static inline call_battle_getObjectNameID_8011020_result call_battle_getObjectNameID_8011020(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getObjectNameID_8011020);
    return (call_battle_getObjectNameID_8011020_result){R3, R5, R6, R7, R8, R9, R10, R11, R12};
}

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsAddr(u32 navi_index) {
    return (u32)(uintptr_t)navi_stats_addr(navi_index).entry_address;
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_battle_initNaviObjectFromStats(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_initNaviObjectFromStats(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

typedef struct {
    u32 r0, r6;
    bool v;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initNaviObjectFromStats;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initNaviObjectFromStats
call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initNaviObjectFromStats(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initNaviObjectFromStats){
        R0, R6, OVERFLOW_FLAG()};
}

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
typedef struct {
    u32 value;
    u32 result;
} call_chip_class_lookup_800FC9E_result;
/* generated wrapper: chip_class_lookup_800FC9E calls its typed function chip_class_lookup directly (C values, no guest registers) */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 class, u32 code) {
    u32 flag;
    u32 result = chip_class_lookup(class, code, &flag);
    return (call_chip_class_lookup_800FC9E_result){flag, result};
}

typedef struct {
    u32 r4, r5;
} call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load(u32 r0, u32 r1, u32 r2, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){R4, R5};
}

typedef struct {
    u32 r1, r2, r3, r4, r5;
} call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){R1, R2, R3, R4, R5};
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 r0, r1, r2, r4, r5, r6, r7;
} call_battle_pickPaletteIndexForNavi_801002C_result;
/* register form: generated wrapper: battle_pickPaletteIndexForNavi_801002C has no typed C interface yet */
static inline call_battle_pickPaletteIndexForNavi_801002C_result call_battle_pickPaletteIndexForNavi_801002C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickPaletteIndexForNavi_801002C);
    return (call_battle_pickPaletteIndexForNavi_801002C_result){R0, R1, R2, R4, R5, R6, R7};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0;
} call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){R0};
}

typedef struct {
    u32 r2, r3;
} call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){R2, R3};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_objectNameIdToPopupHandler_8010DD0_result;
/* register form: generated wrapper: battle_objectNameIdToPopupHandler_8010DD0 has no typed C interface yet */
static inline call_battle_objectNameIdToPopupHandler_8010DD0_result call_battle_objectNameIdToPopupHandler_8010DD0(
    u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_objectNameIdToPopupHandler_8010DD0);
    return (call_battle_objectNameIdToPopupHandler_8010DD0_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6;
    AIAttackVars *r7;
    u32 r8, r9, r10, r11, r12;
} call_dispatchMode_8011268_result;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result call_dispatchMode_8011268(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result){R4, R5, R6, G(AIAttackVars, R7), R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3;
} call_battle_clearObjectStatusFlagsAndTimers_801A264_result;
/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline call_battle_clearObjectStatusFlagsAndTimers_801A264_result
call_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
    return (call_battle_clearObjectStatusFlagsAndTimers_801A264_result){R2, R3};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_beginTurnOpenProcess_80144C0_result;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result call_battle_beginTurnOpenProcess_80144C0(
    u32 r4, u32 r5, u32 r6, AIAttackVars *r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2;
} call_ai_resetAIState_result;
/* register form: generated wrapper: ai_resetAIState has no typed C interface yet */
static inline call_ai_resetAIState_result call_ai_resetAIState(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_resetAIState);
    return (call_ai_resetAIState_result){R2};
}

typedef struct {
    u32 r0, r1, r6;
    bool c, v;
} call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battle_initNaviObjectFromStats;
/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battle_initNaviObjectFromStats
call_GetBattleNaviStatsHword_AllianceFromBattleObject_battle_initNaviObjectFromStats(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battle_initNaviObjectFromStats){
        R0, R1, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

void set_struct2035280_byte_1c(u8 value);
/* generated wrapper: battle_setByte203529C_801E0D0 calls its typed function set_struct2035280_byte_1c directly (C values, no guest registers) */
static inline void call_sub_801E0D0(u32 value) {
    set_struct2035280_byte_1c((u8)value);
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
} call_battleRefreshTrackedObjectArmPos_801DBD4_result;
/* register form: generated wrapper: battleRefreshTrackedObjectArmPos_801DBD4 has no typed C interface yet */
static inline call_battleRefreshTrackedObjectArmPos_801DBD4_result call_battleRefreshTrackedObjectArmPos_801DBD4(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(battleRefreshTrackedObjectArmPos_801DBD4);
    return (call_battleRefreshTrackedObjectArmPos_801DBD4_result){R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_battle_processChipRangeInHand_result;
/* register form: generated wrapper: battle_processChipRangeInHand has no typed C interface yet */
static inline call_battle_processChipRangeInHand_result call_battle_processChipRangeInHand(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_processChipRangeInHand);
    return (call_battle_processChipRangeInHand_result){R4, R5, R6, R7};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_battle_clearCollisionData_result;
/* register form: generated wrapper: battle_clearCollisionData has no typed C interface yet */
static inline call_battle_clearCollisionData_result call_battle_clearCollisionData(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearCollisionData);
    return (call_battle_clearCollisionData_result){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2;
} call_object_clearFlag_result;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result call_object_clearFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result){R2};
}

typedef struct {
    u32 r2, r4, r6;
    bool c, v;
} call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result;
/* register form: generated wrapper: battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C has no typed C interface yet */
static inline call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result
call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C);
    return (call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result){R2, R4, R6, CARRY_FLAG(),
                                                                                         OVERFLOW_FLAG()};
}

typedef struct {
    u32 r3, r5, r6;
    AIAttackVars *r7;
    u32 r8, r9, r10, r11, r12;
    bool c, v;
} call_battle_beginTurnForSide_result;
/* register form: generated wrapper: battle_beginTurnForSide has no typed C interface yet */
static inline call_battle_beginTurnForSide_result call_battle_beginTurnForSide(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7,
                                                                               u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_beginTurnForSide);
    return (call_battle_beginTurnForSide_result){R3,  R5,  R6,           G(AIAttackVars, R7), R8, R9, R10,
                                                 R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2;
} call_object_clearInvulnerableTime_result;
/* register form: generated wrapper: object_clearInvulnerableTime has no typed C interface yet */
static inline call_object_clearInvulnerableTime_result call_object_clearInvulnerableTime(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearInvulnerableTime);
    return (call_object_clearInvulnerableTime_result){R1, R2};
}

/* Stored in the AI attack vars after init (the original writes 8 to the hit element). */
#define NAVI_INIT_HIT_ELEMENT 8
#define NAVI_STATS_BLOCK_SIZE 0x64

/* The init returns the value for r0 and the entry value of r4, which the original
 * restores with its final pop. */
typedef struct {
    u32 r0;
    u32 r4;
} NaviInitResult;

/* register form: the original keeps the AI data pointer in r4 across the following calls, and
 * handlers reached from them read r4; the wrappers of those calls take no r4 argument */
static inline void keep_ai_data_in_r4(u32 ai_data) {
    R4 = ai_data;
}

/* Initialize a navi battle object from its stats table. Each wrapper's returned
 * registers are the values the next call consumes, so they are kept in locals where
 * they are needed. */
static NaviInitResult init_navi_object_from_stats(BattleObject *obj, u32 entry_r4) {
    /* Refresh the object's name lookup first (its result is not needed here). */
    call_battle_getObjectNameID_8011020(obj);

    /* Copy this alliance's navi stats block into the working slot. */
    u32 alliance = obj->Alliance;
    u32 stats_dest = call_GetBattleNaviStatsAddr(alliance);
    u32 stats_src = A_eBattleNaviStats2034A60 + alliance * NAVI_STATS_BLOCK_SIZE;
    call_CopyWords_battle_initNaviObjectFromStats(stats_src, stats_dest, NAVI_STATS_BLOCK_SIZE);

    /* AI index comes from the stats; the navi name ID is the AI index plus 0x1A0. */
    AIData *ai_data = obj->AIDataPtr;
    keep_ai_data_in_r4((u32)(uintptr_t)ai_data);
    u32 ai_index = call_GetBattleNaviStatsByte_battle_initNaviObjectFromStats(alliance, 0x29);
    ai_data->AIIndex = ai_index;
    obj->NameID = ai_index + 0x1A0;

    /* Sprite comes from the two alliance-dependent stats. */
    u32 first_stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initNaviObjectFromStats(0x2C, obj).r0;
    u32 second_stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initNaviObjectFromStats(0x29, obj).r0;
    call_chip_class_lookup_800FC9E_result chip = call_chip_class_lookup_800FC9E(second_stat, first_stat);
    call_sprite_load(0x80, chip.value, chip.result, obj);
    call_sprite_loadAnimationData((u32)(uintptr_t)obj);
    call_sprite_hasShadow((u32)(uintptr_t)obj);
    obj->CurAnim = 3; /* the original stores this twice; one store writes the same byte */
    call_sprite_setAnimation(3, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData((u32)(uintptr_t)obj);

    /* Palette and flip. */
    call_battle_pickPaletteIndexForNavi_801002C_result pick =
        call_battle_pickPaletteIndexForNavi_801002C((u32)(uintptr_t)obj);
    call_sprite_setPalette(pick.r0, (u32)(uintptr_t)obj);
    u32 flip = call_object_getFlip((u32)(uintptr_t)obj).r0;
    u32 flip_r3 = call_sprite_setFlip(flip, (u32)(uintptr_t)obj).r3;
    u32 popup_r3 = call_battle_objectNameIdToPopupHandler_8010DD0(flip_r3, (u32)(uintptr_t)obj).r3;

    /* Dispatch mode and turn-open setup. */
    u32 dispatch_alliance =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initNaviObjectFromStats(0x2C, obj).r0;
    call_dispatchMode_8011268_result dispatch =
        call_dispatchMode_8011268(dispatch_alliance, popup_r3, (u32)(uintptr_t)obj);
    call_battle_clearObjectStatusFlagsAndTimers_801A264((u32)(uintptr_t)obj);
    call_battle_beginTurnOpenProcess_80144C0_result turn_open =
        call_battle_beginTurnOpenProcess_80144C0(dispatch.r4, (u32)(uintptr_t)obj, dispatch.r6, dispatch.r7);
    call_ai_resetAIState((u32)(uintptr_t)obj);

    /* HP and max HP, both from the stats halfwords. */
    u32 hp =
        call_GetBattleNaviStatsHword_AllianceFromBattleObject_battle_initNaviObjectFromStats(0x40, (u32)(uintptr_t)obj)
            .r0;
    obj->HP = hp;
    u32 max_hp =
        call_GetBattleNaviStatsHword_AllianceFromBattleObject_battle_initNaviObjectFromStats(0x42, (u32)(uintptr_t)obj)
            .r0;
    obj->MaxHP = max_hp;

    /* Arm position, chip range, collision and weakness setup. */
    call_sub_801E0D0(1);
    call_battleRefreshTrackedObjectArmPos_801DBD4((u32)(uintptr_t)obj);
    call_battle_processChipRangeInHand_result chip_range = call_battle_processChipRangeInHand(obj->Alliance);
    call_battle_clearCollisionData((u32)(uintptr_t)obj);
    call_object_clearFlag(0x08000000, (u32)(uintptr_t)obj);
    call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result weakness =
        call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C((u32)(uintptr_t)obj);

    /* Begin the side's turn with the registers the earlier calls left behind. */
    call_battle_beginTurnForSide_result side =
        call_battle_beginTurnForSide(weakness.r2, weakness.r4, (u32)(uintptr_t)obj, weakness.r6, chip_range.r7,
                                     turn_open.r8, turn_open.r9, turn_open.r11, turn_open.r12);
    call_object_clearInvulnerableTime((u32)(uintptr_t)obj);

    /* Hit element is written through the r7 value that the side-turn call left behind. */
    side.r7->StepAndInitFlag = NAVI_INIT_HIT_ELEMENT;

    NaviInitResult result;
    result.r0 = NAVI_INIT_HIT_ELEMENT;
    result.r4 = entry_r4;
    return result;
}

/* battle_initNaviObjectFromStats(r5 = battle object) -> r0 = 8, r4 restored */
Next battle_initNaviObjectFromStats(void) {
    NaviInitResult result = init_navi_object_from_stats(G(BattleObject, R5), R4);
    R0 = result.r0;
    R4 = result.r4;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownAndExitState_802DA78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_struct2035280_byte_1c(u8 value);
/* generated wrapper: battle_setByte203529C_801E0D0 calls its typed function set_struct2035280_byte_1c directly (C values, no guest registers) */
static inline void call_sub_801E0D0_aiAttack_countdownAndExitState_802DA78(u32 value) {
    set_struct2035280_byte_1c((u8)value);
}

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
/* generated wrapper: ClearAIDataUnk0x48Flag calls its typed function clear_ai_data_flags_ClearAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline void call_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(clear_mask, battle_object);
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
/* generated wrapper: ClearAIData_Unk_44_Flag calls its typed function clear_ai_data_flags_ClearAIData_Unk_44_Flag directly (C values, no guest registers) */
static inline void call_ClearAIData_Unk_44_Flag_aiAttack_countdownAndExitState_802DA78(u32 mask,
                                                                                       BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(mask, battle_object);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline u32 call_object_exitAttackState(BattleObject *battle_object, u32 unused_r6, u32 r7) {
    exit_attack_state_object_exitAttackState(battle_object);
    return r7;
}

enum {
    /* AI flag bits dropped when this attack ends */
    EXIT_CLEARED_AI_DATA_48_FLAGS = 0x6800,
    EXIT_CLEARED_AI_DATA_44_FLAGS = 0x4008600
};

/* Counts down the attack's step timer. When the timer runs out, it clears the
 * attack's flags and leaves the attack state. Returns the address of the attack
 * variables, as handed back by the exit routine once it has run. */
static u32 countdown_and_exit_attack(BattleObject *battle_object, u32 exit_passthrough, AIAttackVars *attack_vars) {
    u32 attack_vars_address = (uintptr_t)attack_vars;
    s32 timer;

    /* First frame of the attack: start the wait and mark the attack as counting down. */
    if (attack_vars->AttackElement == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    /* Keep waiting while the decremented step timer is still non-negative. */
    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer >= 0) {
        return attack_vars_address;
    }

    /* Timer expired: reset the byte at eStruct2035280+0x1C, clear the AI flags, and exit the attack. */
    call_sub_801E0D0_aiAttack_countdownAndExitState_802DA78(0);
    call_ClearAIDataUnk0x48Flag(EXIT_CLEARED_AI_DATA_48_FLAGS, battle_object);
    call_ClearAIData_Unk_44_Flag_aiAttack_countdownAndExitState_802DA78(EXIT_CLEARED_AI_DATA_44_FLAGS, battle_object);
    return call_object_exitAttackState(battle_object, exit_passthrough, attack_vars_address);
}

Next aiAttack_countdownAndExitState_802DA78(void) {
    R7 = countdown_and_exit_attack(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_802DAA8 ── */
/*
 * battleObject_dispatchPhaseHandler_802DAA8: Proposed name: battleObject_dispatchPhaseHandler_802DAA8.
 * Dispatches the battle object to the handler for its current state by reading the state byte and calling the
 * matching entry in a four-entry handler table: emerge, flash, init and attack-end.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DAA8-0802DACC
 * THUMB, bn6f asm03_0.s:17105). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchPhaseHandler_802DAA8_typed) */
static Next L_battleObject_dispatchPhaseHandler_802DAA8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
    /* 0802DAA8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DAAA: ldr r1, off_802DAB8 // =off_802DABC */
    r1 = A_off_802DABC;
    /* 0802DAAC: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 0802DAAE: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0802DAB0: mov lr, pc */
    lr = 0x802DAB4;
    /* 0802DAB2: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x802DAB4, 0)) {
            RET_MISMATCH(0x802DAB4);
        }
    }
    /* 0802DAB4: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_dispatchPhaseHandler_802DAA8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                            u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                            u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchPhaseHandler_802DAA8);
    LR = return_address;
}

/*
 * battleObject_dispatchPhaseHandler_802DAA8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchPhaseHandler_802DAA8(void) {
    battleObject_dispatchPhaseHandler_802DAA8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_objectPanelEmergeStep ── */
/*
 * battle_objectPanelEmergeStep: Per-frame state step that plays an object's one-shot emerge-from-panel setup
 * (white flash, panel reserve, flip, effects, sound) and then counts down a 10-frame timer before advancing the
 * state machine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DACC-0802DB58 THUMB, bn6f asm03_0.s:17128). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectPanelEmergeStep_typed) */
static Next L_battle_objectPanelEmergeStep(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0802DACC:;
    /* 0802DACC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DACE: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DAD2 | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x802DAD2);
        SYNC_CHECK(0x802DAD2, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DAD2);
    }
    /* 0802DAD2: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802DAD4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802DB4A;
    }
    /* 0802DAD6: bne loc_802DB4A */
    /* 0802DAD8: mov r0, #4 */
    r0 = 4;
    /* 0802DADA: bl battle_setFlags */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x802DADE | 1u;
        CALL_LEAF(battle_setFlags, 0x802DADE);
        SYNC_CHECK(0x802DADE, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DADE);
    }
    /* 0802DADE: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 0802DAE0: strb r0, [r5,#0x12] */
    ST8(r5 + 0x12, r0);
    /* 0802DAE2: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 0802DAE4: strb r1, [r5,#0x13] */
    ST8(r5 + 0x13, r1);
    /* 0802DAE6: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DAEA | 1u;
        CALL_LEAF(object_removePanelReserve, 0x802DAEA);
        SYNC_CHECK(0x802DAEA, R4, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DAEA);
    }
    /* 0802DAEA: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x802DAEE | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x802DAEE);
        SYNC_CHECK(0x802DAEE, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DAEE);
    }
    /* 0802DAEE: mov r0, #0 */
    r0 = 0;
    /* 0802DAF0: str r0, [r5,#0x3c] */
    ST32(r5 + 0x3C, r0);
    /* 0802DAF2: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DAF6 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x802DAF6);
        SYNC_CHECK(0x802DAF6, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DAF6);
    }
    /* 0802DAF6: bl battle_checkEmergeDirectionFlip */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R7) LR = (u32)0x802DAFA | 1u;
        CALL_LEAF(battle_checkEmergeDirectionFlip, 0x802DAFA);
        SYNC_CHECK(0x802DAFA, R1, R2, R3, R4, R5, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DAFA);
    }
    /* 0802DAFA: strb r0, [r5,#0x17] */
    ST8(r5 + 0x17, r0);
    /* 0802DAFC: bl battleObject_refreshSpriteAndArm_800F2C6 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB00 | 1u;
        CALL_LEAF(battleObject_refreshSpriteAndArm_800F2C6, 0x802DB00);
        SYNC_CHECK(0x802DB00, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB00);
    }
    /* 0802DB00: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 0802DB02: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 0802DB04: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB08 | 1u;
        CALL_LEAF(object_reservePanel, 0x802DB08);
        SYNC_CHECK(0x802DB08, R4, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DB08);
    }
    /* 0802DB08: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802DB0C | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x802DB0C);
        SYNC_CHECK(0x802DB0C, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB0C);
    }
    /* 0802DB0C: ldr r0, dword_802DCB4 // =0x1c41 */
    r0 = 0x1C41;
    /* 0802DB0E: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x802DB12 | 1u;
        CALL_LEAF(object_clearFlag, 0x802DB12);
        SYNC_CHECK(0x802DB12, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB12);
    }
    /* 0802DB12: mov r1, #0x10 */
    r1 = 0x10;
    /* 0802DB14: bl object_clearFlag2 */
    {
        SYNC_SNAP(R0, R3, R4, R5, R7) LR = (u32)0x802DB18 | 1u;
        CALL_LEAF(object_clearFlag2, 0x802DB18);
        SYNC_CHECK(0x802DB18, R0, R3, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DB18);
    }
    /* 0802DB18: mov r0, #2 */
    r0 = 2;
    /* 0802DB1A: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802DB1E | 1u;
        CALL_LEAF(object_setAnimation, 0x802DB1E);
        SYNC_CHECK(0x802DB1E, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB1E);
    }
    /* 0802DB1E: mov r0, #0x34 */
    r0 = 0x34;
    /* 0802DB20: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 0802DB22: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 0802DB24: mov r4, #3 */
    r4 = 3;
    /* 0802DB26: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x802DB2A | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x802DB2A);
        SYNC_CHECK(0x802DB2A, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DB2A);
    }
    /* 0802DB2A: bl spawn_t1_0x0_EffectObject */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB2E | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x802DB2E);
        SYNC_CHECK(0x802DB2E, R4, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DB2E);
    }
    /* 0802DB2E: mov r0, #0 */
    r0 = 0;
    /* 0802DB30: str r0, [r5,#0x4c] */
    ST32(r5 + 0x4C, r0);
    /* 0802DB32: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 0802DB34: str r0, [r1,#0x68] */
    ST32(r1 + 0x68, r0);
    /* 0802DB36: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 0802DB38: mov r0, #0 */
    r0 = 0;
    /* 0802DB3A: str r0, [r1,#0x5c] */
    ST32(r1 + 0x5C, r0);
    /* 0802DB3C: mov r0, #0x6c */
    r0 = 0x6C;
    /* 0802DB3E: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802DB42 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x802DB42);
        SYNC_CHECK(0x802DB42, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB42);
    }
    /* 0802DB42: mov r0, #0xa */
    r0 = 0xA;
    /* 0802DB44: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB46: mov r0, #4 */
    r0 = 4;
    /* 0802DB48: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
L_0802DB4A:;
    /* 0802DB4A: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 0802DB4C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0802DB4E: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB50: bgt locret_802DB56 */
    if (COND_GT) {
        goto L_0802DB56;
    }
    /* 0802DB52: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 0802DB54: strh r0, [r7] */
    ST16(r7, r0);
L_0802DB56:;
    /* 0802DB56: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectPanelEmergeStep_typed(u32 battle_object, u32 state_work_struct) {
    R5 = battle_object;
    R7 = state_work_struct;
    u32 return_address = LR;
    run(L_battle_objectPanelEmergeStep);
    LR = return_address;
    return R0;
}

/*
 * battle_objectPanelEmergeStep(r5 = battle_object, r7 = state_work_struct) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objectPanelEmergeStep(void) {
    R0 = battle_objectPanelEmergeStep_typed(R5, R7);
    return DONE;
}

/* ── object_flashWhiteDelay ── */
/*
 * object_flashWhiteDelay: One-shot state handler: flashes the battle object white, plays animation 4 for 4
 * frames, then advances the object to state 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DB58-0802DB80 THUMB, bn6f asm03_0.s:17193). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_flashWhiteDelay_typed) */
static Next L_object_flashWhiteDelay(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0802DB58:;
    /* 0802DB58: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DB5A: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R7) LR = (u32)0x802DB5E | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x802DB5E);
        SYNC_CHECK(0x802DB5E, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DB5E);
    }
    /* 0802DB5E: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802DB60: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802DB72;
    }
    /* 0802DB62: bne loc_802DB72 */
    /* 0802DB64: mov r0, #4 */
    r0 = 4;
    /* 0802DB66: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DB6A | 1u;
        CALL_LEAF(object_setAnimation, 0x802DB6A);
        SYNC_CHECK(0x802DB6A, R7);
        lr = LR;
        RET_ASSERT(0x802DB6A);
    }
    /* 0802DB6A: mov r0, #4 */
    r0 = 4;
    /* 0802DB6C: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB6E: mov r0, #4 */
    r0 = 4;
    /* 0802DB70: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
L_0802DB72:;
    /* 0802DB72: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 0802DB74: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0802DB76: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB78: bgt locret_802DB7E */
    if (COND_GT) {
        goto L_0802DB7E;
    }
    /* 0802DB7A: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 0802DB7C: strh r0, [r7] */
    ST16(r7, r0);
L_0802DB7E:;
    /* 0802DB7E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_flashWhiteDelay_typed(u32 a5, u32 battle_object_struct) {
    R5 = a5;
    R7 = battle_object_struct;
    u32 return_address = LR;
    run(L_object_flashWhiteDelay);
    LR = return_address;
    return R0;
}

/*
 * object_flashWhiteDelay(r5 = a5, r7 = battle_object_struct) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next object_flashWhiteDelay(void) {
    R0 = object_flashWhiteDelay_typed(R5, R7);
    return DONE;
}

/* ── battleObject_initNaviFromStats_802DB80 ── */
/*
 * battleObject_initNaviFromStats_802DB80: Proposed name: battleObject_initNaviFromStats_802DB80. Initializes a
 * navi battle object from its navi stats: copies the stats block into a per-navi table, loads the sprite and
 * palette, sets position and element data, clears status and timers, and sets the object's state byte to 12.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DB80-0802DC66 THUMB, bn6f asm03_0.s:17219). Contract: inputs r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c
 * v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_initNaviFromStats_802DB80_typed) */
static Next L_battleObject_initNaviFromStats_802DB80(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0802DB80:;
    /* 0802DB80: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0802DB82: bl battle_getObjectNameID_8011020 */
    {
        LR = (u32)0x802DB86 | 1u;
        CALL_LEAF(battle_getObjectNameID_8011020, 0x802DB86);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        RET_ASSERT(0x802DB86);
    }
    /* 0802DB86: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DB88: bl GetBattleNaviStatsAddr // (alliance: bool) -> * NaviStats */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DB8C | 1u;
        CALL_LEAF(GetBattleNaviStatsAddr, 0x802DB8C);
        SYNC_CHECK(0x802DB8C, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DB8C);
    }
    /* 0802DB8C: mov r1, r0 */
    r1 = r0;
    /* 0802DB8E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DB90: mov r2, #0x64 */
    r2 = 0x64;
    /* 0802DB92: mul r2, r0 */
    r2 = r2 * r0;
    /* 0802DB94: ldr r0, off_802DCC4 // =eBattleNaviStats2034A60 */
    r0 = A_eBattleNaviStats2034A60;
    /* 0802DB96: add r0, r0, r2 */
    r0 = ADDS(r0, r2);
    /* 0802DB98: mov r2, #0x64 */
    r2 = 0x64;
    /* 0802DB9A: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB9E | 1u;
        CALL_LEAF(CopyWords, 0x802DB9E);
        SYNC_CHECK(0x802DB9E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB9E);
    }
    /* 0802DB9E: ldr r4, [r5,#0x58] */
    r4 = LD32(r5 + 0x58);
    /* 0802DBA0: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DBA2: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802DBA4: bl GetBattleNaviStatsByte */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBA8 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte, 0x802DBA8);
        SYNC_CHECK(0x802DBA8, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBA8);
    }
    /* 0802DBA8: strb r0, [r4,#1] */
    ST8(r4 + 1, r0);
    /* 0802DBAA: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 0802DBAC: add r0, #0xa1 */
    r0 = r0 + 0xA1;
    /* 0802DBAE: strh r0, [r5,#0x28] */
    ST16(r5 + 0x28, r0);
    /* 0802DBB0: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0802DBB2: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBB6 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802DBB6);
        SYNC_CHECK(0x802DBB6, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBB6);
    }
    /* 0802DBB6: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0802DBB8: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802DBBA: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBBE | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802DBBE);
        SYNC_CHECK(0x802DBBE, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBBE);
    }
    /* 0802DBBE: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0802DBC0: bl chip_class_lookup_800FC9E */
    {
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBC4 | 1u;
        CALL_LEAF(chip_class_lookup_800FC9E, 0x802DBC4);
        SYNC_CHECK(0x802DBC4, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBC4);
    }
    /* 0802DBC4: mov r0, #0x80 */
    r0 = 0x80;
    /* 0802DBC6: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x802DBCA | 1u;
        CALL_LEAF(sprite_load, 0x802DBCA);
        SYNC_CHECK(0x802DBCA, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DBCA);
    }
    /* 0802DBCA: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBCE | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x802DBCE);
        SYNC_CHECK(0x802DBCE, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBCE);
    }
    /* 0802DBCE: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBD2 | 1u;
        CALL_LEAF(sprite_hasShadow, 0x802DBD2);
        SYNC_CHECK(0x802DBD2, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DBD2);
    }
    /* 0802DBD2: mov r0, #3 */
    r0 = 3;
    /* 0802DBD4: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
    /* 0802DBD6: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
    /* 0802DBD8: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x802DBDC | 1u;
        CALL_LEAF(sprite_setAnimation, 0x802DBDC);
        SYNC_CHECK(0x802DBDC, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DBDC);
    }
    /* 0802DBDC: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBE0 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x802DBE0);
        SYNC_CHECK(0x802DBE0, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBE0);
    }
    /* 0802DBE0: bl battle_pickPaletteIndexForNavi_801002C */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBE4 | 1u;
        CALL_LEAF(battle_pickPaletteIndexForNavi_801002C, 0x802DBE4);
        SYNC_CHECK(0x802DBE4, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBE4);
    }
    /* 0802DBE4: bl sprite_setPalette // (int pallete) -> void */
    {
        SYNC_SNAP(R0, R1, R2, R4, R5, R7) LR = (u32)0x802DBE8 | 1u;
        CALL_LEAF(sprite_setPalette, 0x802DBE8);
        SYNC_CHECK(0x802DBE8, R0, R1, R2, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DBE8);
    }
    /* 0802DBE8: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBEC | 1u;
        CALL_LEAF(object_getFlip, 0x802DBEC);
        SYNC_CHECK(0x802DBEC, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBEC);
    }
    /* 0802DBEC: bl sprite_setFlip */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBF0 | 1u;
        CALL_LEAF(sprite_setFlip, 0x802DBF0);
        SYNC_CHECK(0x802DBF0, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBF0);
    }
    /* 0802DBF0: bl battle_objectNameIdToPopupHandler_8010DD0 */
    {
        LR = (u32)0x802DBF4 | 1u;
        CALL_LEAF(battle_objectNameIdToPopupHandler_8010DD0, 0x802DBF4);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        RET_ASSERT(0x802DBF4);
    }
    /* 0802DBF4: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0802DBF6: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBFA | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802DBFA);
        SYNC_CHECK(0x802DBFA, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x802DBFA);
    }
    /* 0802DBFA: mov r2, #0 */
    r2 = 0;
    /* 0802DBFC: bl dispatchMode_8011268 */
    {
        LR = (u32)0x802DC00 | 1u;
        CALL_LEAF(dispatchMode_8011268, 0x802DC00);
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC00);
    }
    /* 0802DC00: bl battle_clearObjectStatusFlagsAndTimers_801A264 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC04 | 1u;
        CALL_LEAF(battle_clearObjectStatusFlagsAndTimers_801A264, 0x802DC04);
        SYNC_CHECK(0x802DC04, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC04);
    }
    /* 0802DC04: bl battle_beginTurnOpenProcess_80144C0 */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        LR = (u32)0x802DC08 | 1u;
        CALL_DIRECT(battle_beginTurnOpenProcess_80144C0);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x802DC08, 0)) {
            RET_MISMATCH(0x802DC08);
        }
    }
    /* 0802DC08: bl ai_resetAIState */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC0C | 1u;
        CALL_LEAF(ai_resetAIState, 0x802DC0C);
        SYNC_CHECK(0x802DC0C, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC0C);
    }
    /* 0802DC0C: mov r1, #0x40 */
    r1 = 0x40;
    /* 0802DC0E: bl GetBattleNaviStatsHword_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DC12 | 1u;
        CALL_LEAF(GetBattleNaviStatsHword_AllianceFromBattleObject, 0x802DC12);
        SYNC_CHECK(0x802DC12, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DC12);
    }
    /* 0802DC12: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 0802DC14: mov r1, #0x42 */
    r1 = 0x42;
    /* 0802DC16: bl GetBattleNaviStatsHword_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DC1A | 1u;
        CALL_LEAF(GetBattleNaviStatsHword_AllianceFromBattleObject, 0x802DC1A);
        SYNC_CHECK(0x802DC1A, R2, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC1A);
    }
    /* 0802DC1A: strh r0, [r5,#0x26] */
    ST16(r5 + 0x26, r0);
    /* 0802DC1C: mov r0, #1 */
    r0 = 1;
    /* 0802DC1E: bl battle_setByte203529C_801E0D0 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x802DC22 | 1u;
        CALL_LEAF(battle_setByte203529C_801E0D0, 0x802DC22);
        SYNC_CHECK(0x802DC22, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DC22);
    }
    /* 0802DC22: bl battleRefreshTrackedObjectArmPos_801DBD4 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC26 | 1u;
        CALL_LEAF(battleRefreshTrackedObjectArmPos_801DBD4, 0x802DC26);
        SYNC_CHECK(0x802DC26, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC26);
    }
    /* 0802DC26: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DC28: bl battle_processChipRangeInHand */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC2C | 1u;
        CALL_LEAF(battle_processChipRangeInHand, 0x802DC2C);
        SYNC_CHECK(0x802DC2C, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC2C);
    }
    /* 0802DC2C: bl battle_clearCollisionData */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC30 | 1u;
        CALL_LEAF(battle_clearCollisionData, 0x802DC30);
        SYNC_CHECK(0x802DC30, R4, R5, R7);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x802DC30);
    }
    /* 0802DC30: bl battle_setObjectInvisible */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC34 | 1u;
        CALL_LEAF(battle_setObjectInvisible, 0x802DC34);
        SYNC_CHECK(0x802DC34, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DC34);
    }
    /* 0802DC34: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 0802DC36: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 0802DC38: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC3C | 1u;
        CALL_LEAF(object_removePanelReserve, 0x802DC3C);
        SYNC_CHECK(0x802DC3C, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC3C);
    }
    /* 0802DC3C: ldr r0, off_802DCA4 // =0x8000000 */
    r0 = 0x8000000;
    /* 0802DC3E: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC42 | 1u;
        CALL_LEAF(object_clearFlag, 0x802DC42);
        SYNC_CHECK(0x802DC42, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC42);
    }
    /* 0802DC42: bl battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC46 | 1u;
        CALL_LEAF(battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C, 0x802DC46);
        SYNC_CHECK(0x802DC46, R4, R5, R7);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC46);
    }
    /* 0802DC46: bl battle_beginTurnForSide */
    {
        LR = (u32)0x802DC4A | 1u;
        CALL_LEAF(battle_beginTurnForSide, 0x802DC4A);
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC4A);
    }
    /* 0802DC4A: bl object_clearInvulnerableTime */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC4E | 1u;
        CALL_LEAF(object_clearInvulnerableTime, 0x802DC4E);
        SYNC_CHECK(0x802DC4E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DC4E);
    }
    /* 0802DC4E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DC50: bl battle_networkInvert */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC54 | 1u;
        CALL_LEAF(battle_networkInvert, 0x802DC54);
        SYNC_CHECK(0x802DC54, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC54);
    }
    /* 0802DC54: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802DC60;
    }
    /* 0802DC56: beq loc_802DC60 */
    /* 0802DC58: mov r0, #0 */
    r0 = 0;
    /* 0802DC5A: mov r1, #0 */
    r1 = 0;
    /* 0802DC5C: bl battle_statusListClaimSlot_801DC7C */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC60 | 1u;
        CALL_LEAF(battle_statusListClaimSlot_801DC7C, 0x802DC60);
        SYNC_CHECK(0x802DC60, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC60);
    }
L_0802DC60:;
    /* 0802DC60: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 0802DC62: strh r0, [r7] */
    ST16(r7, r0);
    /* 0802DC64: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_initNaviFromStats_802DB80_typed(u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battleObject_initNaviFromStats_802DB80);
    LR = return_address;
    return R0;
}

/*
 * battleObject_initNaviFromStats_802DB80(r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) ->
 * r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_initNaviFromStats_802DB80(void) {
    R0 = battleObject_initNaviFromStats_802DB80_typed(R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── battle_attackEndTimerStep ── */
/*
 * battle_attackEndTimerStep: Per-frame step that gives an attacking battle object a 4-frame lingering window
 * (with collision region 1 set on entry), then clears its AI condition flags and exits the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DC66-0802DCCC THUMB, bn6f asm03_0.s:17307). Contract: inputs r5 r6 r7 r10 lr; outputs nz c v r0 r1 r2 r3
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_attackEndTimerStep_typed) */
static Next L_battle_attackEndTimerStep(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0802DC66:;
    /* 0802DC66: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DC68: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802DC6A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802DC7C;
    }
    /* 0802DC6C: bne loc_802DC7C */
    /* 0802DC6E: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0802DC70: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DC74 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x802DC74);
        SYNC_CHECK(0x802DC74, R7);
        lr = LR;
        RET_ASSERT(0x802DC74);
    }
    /* 0802DC74: mov r0, #4 */
    r0 = 4;
    /* 0802DC76: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DC78: mov r0, #4 */
    r0 = 4;
    /* 0802DC7A: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
L_0802DC7C:;
    /* 0802DC7C: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 0802DC7E: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0802DC80: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DC82: bgt locret_802DCA0 */
    if (COND_GT) {
        goto L_0802DCA0;
    }
    /* 0802DC84: mov r0, #0 */
    r0 = 0;
    /* 0802DC86: bl battle_setByte203529C_801E0D0 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DC8A | 1u;
        CALL_LEAF(battle_setByte203529C_801E0D0, 0x802DC8A);
        SYNC_CHECK(0x802DC8A, R7);
        lr = LR;
        RET_ASSERT(0x802DC8A);
    }
    /* 0802DC8A: ldr r0, dword_802DCBC // =0x6800 */
    r0 = 0x6800;
    /* 0802DC8C: bl ClearAIDataUnk0x48Flag */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DC90 | 1u;
        CALL_LEAF(ClearAIDataUnk0x48Flag, 0x802DC90);
        SYNC_CHECK(0x802DC90, R7);
        lr = LR;
        RET_ASSERT(0x802DC90);
    }
    /* 0802DC90: ldr r0, dword_802DCC8 // =0xc008600 */
    r0 = 0xC008600;
    /* 0802DC92: bl ClearAIData_Unk_44_Flag */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DC96 | 1u;
        CALL_LEAF(ClearAIData_Unk_44_Flag, 0x802DC96);
        SYNC_CHECK(0x802DC96, R7);
        lr = LR;
        RET_ASSERT(0x802DC96);
    }
    /* 0802DC96: mov r0, #4 */
    r0 = 4;
    /* 0802DC98: bl battle_clearFlags */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DC9C | 1u;
        CALL_LEAF(battle_clearFlags, 0x802DC9C);
        SYNC_CHECK(0x802DC9C, R7);
        lr = LR;
        RET_ASSERT(0x802DC9C);
    }
    /* 0802DC9C: bl object_exitAttackState */
    {
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        LR = (u32)0x802DCA0 | 1u;
        CALL_DIRECT(object_exitAttackState);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x802DCA0, 0)) {
            RET_MISMATCH(0x802DCA0);
        }
    }
L_0802DCA0:;
    /* 0802DCA0: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_attackEndTimerStep_typed(u32 a5, u32 a6, u32 battle_object) {
    R5 = a5;
    R6 = a6;
    R7 = battle_object;
    u32 return_address = LR;
    run(L_battle_attackEndTimerStep);
    LR = return_address;
    return R0;
}

/*
 * battle_attackEndTimerStep(r5 = a5, r6 = a6, r7 = battle_object) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_attackEndTimerStep(void) {
    R0 = battle_attackEndTimerStep_typed(R5, R6, R7);
    return DONE;
}

/* ── battle_getLoadedNaviId ── */
/* One 16-byte record of the loaded-NAVI table at unk_203A980, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 NaviId;
    u8 pad_05[11];
} LoadedNaviRecord;

/* Returns the NAVI id stored in the given loaded-NAVI slot. */
static u8 get_loaded_navi_id(u32 slotIndex) {
    const LoadedNaviRecord *records = (const LoadedNaviRecord *)unk_203A980;
    return records[slotIndex].NaviId;
}

/* battle_getLoadedNaviId(r0 = slot index) -> r0 = NAVI id */
Next battle_getLoadedNaviId(void) {
    R0 = get_loaded_navi_id(R0);
    RETURN_TO_CALLER();
}

/* ── sub_802DCD8_storeByte203CED4_802DCD8 ── */
/*
 * sub_802DCD8_storeByte203CED4_802DCD8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DCD8-0802DCDE
 * THUMB, bn6f asm03_0.s:17373). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802DCD8_typed) */
static Next L_sub_802DCD8_storeByte203CED4_802DCD8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802DCD8: ldr r1, off_802DE44 // =byte_203CED0 */
    r1 = A_byte_203CED0;
    /* 0802DCDA: strb r0, [r1,#0x4] // (dword_203CED4 - 0x203ced0) */
    ST8(r1 + (A_dword_203CED4 - 0x203CED0), r0);
    /* 0802DCDC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802DCD8_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_802DCD8_storeByte203CED4_802DCD8);
    LR = return_address;
}

/*
 * sub_802DCD8_storeByte203CED4_802DCD8(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_802DCD8_storeByte203CED4_802DCD8(void) {
    sub_802DCD8_typed(R0);
    return DONE;
}

/* ── battle_setBeastGateFlagIfSet_802DCDE ── */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);

#define BEAST_GATE_AI_FLAG 0x4000000

/* Set the Beast gate flag in the AI data of a battle object, if there is one. With no object, the
 * returned values are zero and ai_flags is left as passed in. */
BeastGateResult set_beast_gate_flag_if_set(BattleObject *battle_object, AIFlagsResult *ai_flags) {
    if (battle_object == NULL) {
        return (BeastGateResult){0, 0};
    }

    *ai_flags = set_ai_data_flags(BEAST_GATE_AI_FLAG, battle_object);
    return (BeastGateResult){BEAST_GATE_AI_FLAG, ai_flags->flags};
}

Next battle_setBeastGateFlagIfSet_802DCDE(void) {
    AIFlagsResult ai_flags = {R1, R3};
    BeastGateResult result = set_beast_gate_flag_if_set(G(BattleObject, R0), &ai_flags);
    R3 = ai_flags.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_CheckSpecialFlagPair_802DCEC ── */
/* ai_CheckSpecialFlagPair_802DCEC: 0802DCEC-0802DD10 THUMB, bn6f asm03_0.s:17083
 * Returns 1 if either special AI flag of the battle object is set, else 0.
 * Returns 0 right away when there is no object. The first flag word is checked
 * before the second; the second is only read if the first is clear. */

#define AI_FLAG_UNK48_MASK 0x1000
#define AI_FLAG_UNK44_MASK 0x4000000

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);

/* The answer, plus the AI data pointer of the last flag read, which the original also hands back. */

/* ai_data is returned unchanged when there is no object. */
SpecialFlagPairCheck check_special_flag_pair(BattleObject *battle_object, AIData *ai_data) {
    SpecialFlagPairCheck check = {0, ai_data};

    if (battle_object == NULL) {
        return check;
    }

    struct AIDataFlagsResult_GetAIDataUnk0x48Flag first = read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object);
    check.ai_data = first.ai_data;
    if (first.flags & AI_FLAG_UNK48_MASK) {
        check.has_flag = 1;
        return check;
    }

    AIDataFlags second = read_ai_data_flags(battle_object);
    check.ai_data = second.ai_data;
    if (second.flags & AI_FLAG_UNK44_MASK) {
        check.has_flag = 1;
    }
    return check;
}

/* ai_CheckSpecialFlagPair_802DCEC(r0 = battle object) -> r0 = 0 or 1, r3 = AI data pointer */
Next ai_CheckSpecialFlagPair_802DCEC(void) {
    SpecialFlagPairCheck check = check_special_flag_pair(G(BattleObject, R0), G(AIData, R3));
    R0 = check.has_flag;
    R3 = (u32)(uintptr_t)check.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_setAiFlag8000000IfObject_802DD10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIData_Unk_44_Flag calls its typed function set_ai_data_flags directly (C values, no guest registers) */
static inline u32 call_SetAIData_Unk_44_Flag_sub_802DD10(u32 flag_bits, BattleObject *battle_object) {
    return set_ai_data_flags(flag_bits, battle_object).ai_data;
}

enum {
    AI_FLAG_SET_IF_OBJECT_PRESENT = 0x8000000 /* AI flag bit this function raises on the given object */
};

/* If there is a battle object, raise the flag in its AI data's AI flags and return the AI data
 * the flag setter hands back. With no object, return the incoming value unchanged. */
u32 set_ai_data_unk44_flag_if_selected(BattleObject *battle_object, u32 incoming_ai_data) {
    if (battle_object == NULL) {
        return incoming_ai_data;
    }
    return call_SetAIData_Unk_44_Flag_sub_802DD10(AI_FLAG_SET_IF_OBJECT_PRESENT, battle_object);
}

/* battle_setAiFlag8000000IfObject_802DD10(r0 = battle object or 0, r3 = in/out) -> r3; r5 preserved */
Next battle_setAiFlag8000000IfObject_802DD10(void) {
    u32 entry_r5 = R5;
    R3 = set_ai_data_unk44_flag_if_selected(G(BattleObject, R0), R3);
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sub_802DD1E ── */
/* Returns 0. The original zeroes r7 and returns it in r0; its push/pop of
 * r5, r7 and lr leaves those registers unchanged, so only r0 is set. */
u32 zero_return_value(void) {
    return 0;
}

/* sub_802DD1E: returns r0 = 0. r5 and r7 are preserved; nz c v are clobbered. */
Next sub_802DD1E(void) {
    R0 = zero_return_value();
    RETURN_TO_CALLER();
}

/* ── battle_isAllianceActiveAndAiFlag0x4000_802DD2A ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);

enum {
    NAVI_STAT_ALLIANCE_ACTIVE = 0x29,
    BATTLE_NAVI_STATS_ADDRESS = 0x0203CE00,
    ALLIANCE_REQUIRED_AI_FLAG = 0x4000,
    ALLIANCE_AI_SUCCESS_MASK = 0x2000
};

/* The check's result plus the AI data pointer that the flag lookup hands back. */
typedef struct {
    AllianceAiResult result;
    u32 aiData;
} AllianceAiCheck;

/* Is the object's side active in its navi stats and its AI flag set?
 * The AI data address is replaced only when the AI flags are looked up. */
static AllianceAiCheck check_alliance_ai(BattleObject *battleObject, u32 aiData) {
    u8 allianceActive = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_ALLIANCE_ACTIVE);

    /* Inactive alliances skip the AI check and hand back the navi stats address the stat read used. */
    if (allianceActive == 0) {
        return (AllianceAiCheck){{0, BATTLE_NAVI_STATS_ADDRESS}, aiData};
    }

    struct AIDataFlagsResult_GetAIDataUnk0x48Flag ai = read_ai_data_flags_GetAIDataUnk0x48Flag(battleObject);
    aiData = (uintptr_t)ai.ai_data;

    if ((ai.flags & ALLIANCE_REQUIRED_AI_FLAG) == 0) {
        return (AllianceAiCheck){{0, ALLIANCE_REQUIRED_AI_FLAG}, aiData};
    }

    return (AllianceAiCheck){{1, ALLIANCE_AI_SUCCESS_MASK}, aiData};
}

AllianceAiResult battle_alliance_ai_check(BattleObject *battleObjectAddr) {
    /* This interface does not return the AI data address. */
    return check_alliance_ai(battleObjectAddr, 0).result;
}

Next battle_isAllianceActiveAndAiFlag0x4000_802DD2A(void) {
    AllianceAiCheck check = check_alliance_ai(G(BattleObject, R5), R3);
    R0 = check.result.activeAndFlagged;
    R1 = check.result.selectorOrMask;
    R3 = check.aiData;
    RETURN_TO_CALLER();
}

/* ── ai_checkUnk48FlagSet_802DD4A ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);

/* Unk0x48 flag bit tested on AI data, see GetAIDataUnk0x48Flag. */
#define AI_UNK48_FLAG_BIT 0x2000u

/* flag: the answer; copy: the second copy of it; ai_data_address: where the AI data looked up is. */

/* Returns 1 when the object's AI data unk0x48 flags have AI_UNK48_FLAG_BIT set, else 0.
 * With no object it returns 0 without a lookup, and the copy and AI data address stay as they were. */
AIUnk48FlagCheck check_ai_unk48_flag(BattleObject *object, u32 copy_on_entry, u32 ai_data_on_entry) {
    AIUnk48FlagCheck check;

    if (object == NULL) {
        check.flag = 0;
        check.copy = copy_on_entry;
        check.ai_data_address = ai_data_on_entry;
        return check;
    }

    struct AIDataFlagsResult_GetAIDataUnk0x48Flag lookup = read_ai_data_flags_GetAIDataUnk0x48Flag(object);
    check.flag = (lookup.flags & AI_UNK48_FLAG_BIT) != 0;
    check.copy = check.flag;
    check.ai_data_address = (uintptr_t)lookup.ai_data;
    return check;
}

/* ai_checkUnk48FlagSet_802DD4A(r0 = battle object or 0) -> r0 = r2 = unk0x48 flag, r3 = AI data */
Next ai_checkUnk48FlagSet_802DD4A(void) {
    AIUnk48FlagCheck check = check_ai_unk48_flag(G(BattleObject, R0), R2, R3);
    R0 = check.flag;
    R2 = check.copy;
    R3 = check.ai_data_address;
    RETURN_TO_CALLER();
}

/* ── battle_decrementByte18AtPtr58_802DD62 ── */
/*
 * battle_decrementByte18AtPtr58_802DD62: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DD62-0802DD70
 * THUMB, bn6f asm03_0.s:17490). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802DD62_typed) */
static Next L_battle_decrementByte18AtPtr58_802DD62(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0802DD62: ldr r1, [r0,#0x58] */
    r1 = LD32(r0 + 0x58);
    /* 0802DD64: ldrb r2, [r1,#0x18] */
    r2 = LD8(r1 + 0x18);
    /* 0802DD66: tst r2, r2 */
    if ((r2 & r2) == 0) {
        goto L_0802DD6E;
    }
    /* 0802DD68: beq locret_802DD6E */
    /* 0802DD6A: sub r2, #1 */
    r2 = r2 - 1;
    /* 0802DD6C: strb r2, [r1,#0x18] */
    ST8(r1 + 0x18, r2);
L_0802DD6E:;
    /* 0802DD6E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802DD62_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_decrementByte18AtPtr58_802DD62);
    LR = return_address;
}

/*
 * battle_decrementByte18AtPtr58_802DD62(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_decrementByte18AtPtr58_802DD62(void) {
    sub_802DD62_typed(R0);
    return DONE;
}

/* ── battle_getU16FromTable802DD88_802DD70 ── */
/* battle_getU16FromTable802DD88_802DD70(r0 = row, r1 = column) -> r0
 * Reads one u16 from a table of 7-entry rows (14 bytes per row).
 * The original preserves r4 (push/pop), so the adapter leaves R4 untouched. */
enum {
    ENTRIES_PER_ROW = 7, /* columns in each row of byte_802DD88 */
    ENTRY_SIZE = 2       /* bytes per table entry */
};

static u32 lookup_row_entry(u32 row, u32 column) {
    u32 offset = (row * ENTRIES_PER_ROW + column) * ENTRY_SIZE;
    return byte_802DD88[offset / sizeof(*byte_802DD88)]; /* zero-extended, like ldrh */
}

Next battle_getU16FromTable802DD88_802DD70(void) {
    R0 = lookup_row_entry(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIScript_802DE5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40_battleObject_runAIScript_802DE5C(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

void process_selected_chip(u32 side);

/* battleObject_runAIScript_802DE5C: 0802DE5C-0802DE74 THUMB, bn6f asm03_0.s:17233.
 * If battle flag 0x40 is set, process the selected chip of side 0 and then of
 * side 1. Otherwise do nothing. */
void run_ai_script_if_flagged(void) {
    if (call_TestBattleFlag_0x40_battleObject_runAIScript_802DE5C()) { /* flag not set: nothing to do */
        return;
    }
    process_selected_chip(0);
    process_selected_chip(1);
}

/* inputs: r10 lr; outputs: r2-r12 (r4-r7 preserved, the rest as left by the callee); clobbers: nz c v r0 r1 lr */
Next battleObject_runAIScript_802DE5C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_ai_script_if_flagged();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_handShiftStep ── */
/*
 * battle_handShiftStep: Performs one left-shift step of the selected battle-hand slot's chip data (removing its
 * front entry) and flags the corresponding record for update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DE74-0802DEAE
 * THUMB, bn6f asm03_0.s:17573). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_handShiftStep_typed) */
static Next L_battle_handShiftStep(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 0802DE74: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 0802DE76: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DE78: bl getBattleHandAddr_8010018 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x802DE7C | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x802DE7C);
        SYNC_CHECK(0x802DE7C, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DE7C);
    }
    /* 0802DE7C: mov r7, r0 */
    r7 = r0;
    /* 0802DE7E: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802DE80: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802DEA0;
    }
    /* 0802DE82: beq loc_802DEA0 */
    /* 0802DE84: sub r0, #1 */
    r0 = r0 - 1;
    /* 0802DE86: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 0802DE88: add r2, r7, #2 */
    r2 = r7 + 2;
    /* 0802DE8A: mov r3, #0 */
    r3 = 0;
L_0802DE8C:;
    /* 0802DE8C: ldrh r0, [r2,#2] */
    r0 = LD16(r2 + 2);
    /* 0802DE8E: strh r0, [r2] */
    ST16(r2, r0);
    /* 0802DE90: ldrh r0, [r2,#0xe] */
    r0 = LD16(r2 + 0xE);
    /* 0802DE92: strh r0, [r2,#0xc] */
    ST16(r2 + 0xC, r0);
    /* 0802DE94: ldrh r0, [r2,#0x1a] */
    r0 = LD16(r2 + 0x1A);
    /* 0802DE96: strh r0, [r2,#0x18] */
    ST16(r2 + 0x18, r0);
    /* 0802DE98: add r2, #2 */
    r2 = r2 + 2;
    /* 0802DE9A: add r3, #1 */
    r3 = r3 + 1;
    /* 0802DE9C: cmp r3, #5 */
    if ((s32)r3 < (s32)5) {
        goto L_0802DE8C;
    }
    /* 0802DE9E: blt loc_802DE8C */
L_0802DEA0:;
    /* 0802DEA0: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DEA2: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x802DEA6 | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802DEA6);
        SYNC_CHECK(0x802DEA6, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DEA6);
    }
    /* 0802DEA6: mov r1, #1 */
    r1 = 1;
    /* 0802DEA8: mov r2, #0x53 */
    r2 = 0x53;
    /* 0802DEAA: strb r1, [r0,r2] */
    ST8(r0 + r2, r1);
    /* 0802DEAC: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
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
static void battle_handShiftStep_typed(u32 battle_hand_object) {
    R5 = battle_hand_object;
    u32 return_address = LR;
    run(L_battle_handShiftStep);
    LR = return_address;
}

/*
 * battle_handShiftStep(r5 = battle_hand_object) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_handShiftStep(void) {
    battle_handShiftStep_typed(R5);
    return DONE;
}

/* ── battle_getObjectHandCardId ── */
/*
 * battle_getObjectHandCardId: Returns the chip ID of the card in the hand slot selected by a battle object, or
 * 0xFFFF when the object's flags mark it as having none.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DEAE-0802DED8
 * THUMB, bn6f asm03_0.s:17610). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getObjectHandCardId_typed) */
static Next L_battle_getObjectHandCardId(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0802DEAE: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0802DEB0: ldr r4, dword_802DED0 // =0xffff */
    r4 = 0xFFFF;
    /* 0802DEB2: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 0802DEB4: ldrb r1, [r1,#0x19] */
    r1 = LD8(r1 + 0x19);
    /* 0802DEB6: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_0802DECC;
    }
    /* 0802DEB8: bne loc_802DECC */
    /* 0802DEBA: bl object_getFlag // () -> int */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x802DEBE | 1u;
        CALL_LEAF(object_getFlag, 0x802DEBE);
        SYNC_CHECK(0x802DEBE, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DEBE);
    }
    /* 0802DEBE: ldr r1, off_802DED4 // =0x1000 */
    r1 = 0x1000;
    /* 0802DEC0: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0802DECC;
    }
    /* 0802DEC2: bne loc_802DECC */
    /* 0802DEC4: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DEC6: bl getBattleHandAddr_8010018 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x802DECA | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x802DECA);
        SYNC_CHECK(0x802DECA, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DECA);
    }
    /* 0802DECA: ldrh r4, [r0,#2] */
    r4 = LD16(r0 + 2);
L_0802DECC:;
    /* 0802DECC: mov r0, r4 */
    r0 = r4;
    /* 0802DECE: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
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
static void battle_getObjectHandCardId_typed(u32 object_context_x16) {
    R5 = object_context_x16;
    u32 return_address = LR;
    run(L_battle_getObjectHandCardId);
    LR = return_address;
}

/*
 * battle_getObjectHandCardId(r5 = object_context_x16) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_getObjectHandCardId(void) {
    battle_getObjectHandCardId_typed(R5);
    return DONE;
}

/* ── battle_dispatchHandSlotChip ── */
/*
 * battle_dispatchHandSlotChip: Reads the selected hand slot index (r5+0x16), looks up its per-slot record and
 * hand entry, skips empty slots (chipID==0xFFFF), adds two record-based bonuses to a hand-stored u16 when
 * chip-data byte 9 has bits 0x2/0x4 set, then calls battle_chipEffectDispatcher_80109A4 and returns chipID,
 * dispatcher result, adjusted value, and the ChipData pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DED8-0802DF34
 * THUMB, bn6f asm03_0.s:17639). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_dispatchHandSlotChip_typed) */
static Next L_battle_dispatchHandSlotChip(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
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
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0802DED8: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0802DEDA: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DEDC: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x802DEE0 | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802DEE0);
        SYNC_CHECK(0x802DEE0, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DEE0);
    }
    /* 0802DEE0: mov r6, r0 */
    r6 = r0;
    /* 0802DEE2: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DEE4: bl getBattleHandAddr_8010018 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x802DEE8 | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x802DEE8);
        SYNC_CHECK(0x802DEE8, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DEE8);
    }
    /* 0802DEE8: ldrh r2, [r0,#0x1a] */
    r2 = LD16(r0 + 0x1A);
    /* 0802DEEA: ldrh r1, [r0,#0xe] */
    r1 = LD16(r0 + 0xE);
    /* 0802DEEC: ldrh r0, [r0,#2] */
    r0 = LD16(r0 + 2);
    /* 0802DEEE: ldr r3, dword_802DF30 // =0xffff */
    r3 = 0xFFFF;
    /* 0802DEF0: cmp r0, r3 */
    if (r0 == r3) {
        goto L_0802DF2E;
    }
    /* 0802DEF2: beq locret_802DF2E */
    /* 0802DEF4: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0802DEF6: mov r7, r2 */
    r7 = r2;
    /* 0802DEF8: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x802DEFC | 1u;
        CALL_LEAF(getChip8021DA8, 0x802DEFC);
        SYNC_CHECK(0x802DEFC, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DEFC);
    }
    /* 0802DEFC: mov r4, r0 */
    r4 = r0;
    /* 0802DEFE: ldrb r0, [r4,#9] */
    r0 = LD8(r4 + 9);
    /* 0802DF00: mov r1, #2 */
    r1 = 2;
    /* 0802DF02: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0802DF14;
    }
    /* 0802DF04: beq loc_802DF14 */
    /* 0802DF06: ldrh r3, [r6,#0x36] */
    r3 = LD16(r6 + 0x36);
    /* 0802DF08: add r7, r7, r3 */
    r7 = r7 + r3;
    /* 0802DF0A: mov r1, #4 */
    r1 = 4;
    /* 0802DF0C: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0802DF14;
    }
    /* 0802DF0E: beq loc_802DF14 */
    /* 0802DF10: ldrh r3, [r6,#0x38] */
    r3 = LD16(r6 + 0x38);
    /* 0802DF12: add r7, r7, r3 */
    r7 = r7 + r3;
L_0802DF14:;
    /* 0802DF14: mov r2, r7 */
    r2 = r7;
    /* 0802DF16: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0802DF18: push {r0,r2} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r2);
    }
    /* 0802DF1A: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 0802DF1C: bl battle_chipEffectDispatcher_80109A4 */
    {
        R0 = r0;
        R1 = r1;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x802DF20 | 1u;
        CALL_LEAF(battle_chipEffectDispatcher_80109A4, 0x802DF20);
        r0 = R0;
        r3 = R3;
        r5 = R5;
        r6 = R6;
        lr = LR;
        RET_ASSERT(0x802DF20);
    }
    /* 0802DF20: mov r1, r0 */
    r1 = r0;
    /* 0802DF22: pop {r0,r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r2 = LD32(a + 4);
        SP = a + 8;
    }
    /* 0802DF24: push {r0-r2} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
    }
    /* 0802DF26: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x802DF2A | 1u;
        CALL_LEAF(getChip8021DA8, 0x802DF2A);
        SYNC_CHECK(0x802DF2A, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DF2A);
    }
    /* 0802DF2A: mov r3, r0 */
    r3 = r0;
    /* 0802DF2C: pop {r0-r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        SP = a + 12;
    }
L_0802DF2E:;
    /* 0802DF2E: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_dispatchHandSlotChip_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_dispatchHandSlotChip);
    LR = return_address;
}

/*
 * battle_dispatchHandSlotChip(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_dispatchHandSlotChip(void) {
    battle_dispatchHandSlotChip_typed(R5);
    return DONE;
}

/* ── battle_startChipAttackAndCount_802DF34 ── */
/*
 * battle_startChipAttackAndCount_802DF34: Proposed name: battle_loadChipAttackIntoObject_802DF34. Loads a chip's attack data into the
 * object's attack fields and starts its attack action.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DF34-0802DF8C
 * THUMB, bn6f asm03_0.s:17689). Contract: inputs r0 r1 r2 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802DF34_typed) */
static Next L_battle_startChipAttackAndCount_802DF34(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 0802DF34: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0802DF36: push {r1,r2} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
    }
    /* 0802DF38: ldr r7, [r5,#0x58] */
    r7 = LD32(r5 + 0x58);
    /* 0802DF3A: add r7, #0xa0 */
    r7 = r7 + 0xA0;
    /* 0802DF3C: strh r0, [r7,#0x14] */
    ST16(r7 + 0x14, r0);
    /* 0802DF3E: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DF42 | 1u;
        CALL_LEAF(getChip8021DA8, 0x802DF42);
        SYNC_CHECK(0x802DF42, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DF42);
    }
    /* 0802DF42: mov r4, r0 */
    r4 = r0;
    /* 0802DF44: pop {r1,r2} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        SP = a + 8;
    }
    /* 0802DF46: strh r1, [r7,#8] */
    ST16(r7 + 8, r1);
    /* 0802DF48: strh r2, [r7,#6] */
    ST16(r7 + 6, r2);
    /* 0802DF4A: ldrb r1, [r0,#0xa] */
    r1 = LD8(r0 + 0xA);
    /* 0802DF4C: strh r1, [r7,#0xa] */
    ST16(r7 + 0xA, r1);
    /* 0802DF4E: ldrh r1, [r0,#4] */
    r1 = LD16(r0 + 4);
    /* 0802DF50: strh r1, [r7,#2] */
    ST16(r7 + 2, r1);
    /* 0802DF52: ldr r1, [r0,#0x10] */
    r1 = LD32(r0 + 0x10);
    /* 0802DF54: str r1, [r7,#0xc] */
    ST32(r7 + 0xC, r1);
    /* 0802DF56: ldrb r1, [r0,#0xc] */
    r1 = LD8(r0 + 0xC);
    /* 0802DF58: strb r1, [r7,#3] */
    ST8(r7 + 3, r1);
    /* 0802DF5A: ldrb r1, [r0,#0x14] */
    r1 = LD8(r0 + 0x14);
    /* 0802DF5C: strb r1, [r7,#5] */
    ST8(r7 + 5, r1);
    /* 0802DF5E: mov r1, #0 */
    r1 = 0;
    /* 0802DF60: strh r1, [r7] */
    ST16(r7, r1);
    /* 0802DF62: strb r1, [r7,#4] */
    ST8(r7 + 4, r1);
    /* 0802DF64: ldrb r0, [r0,#0xb] */
    r0 = LD8(r0 + 0xB);
    /* 0802DF66: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DF6A | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802DF6A, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DF6A);
    }
    /* 0802DF6A: mov r0, #0x40 */
    r0 = 0x40;
    /* 0802DF6C: bl dispatch_801DACC // (a0: flags32) -> () */
    {
        R0 = r0;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x802DF70 | 1u;
        CALL_LEAF(dispatch_801DACC, 0x802DF70);
        SYNC_CHECK(0x802DF70, R5);
        r4 = R4;
        lr = LR;
        RET_ASSERT(0x802DF70);
    }
    /* 0802DF70: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DF72: ldrh r1, [r7,#0x14] */
    r1 = LD16(r7 + 0x14);
    /* 0802DF74: bl incrementRecordCounterByte_8021D14 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DF78 | 1u;
        CALL_LEAF(incrementRecordCounterByte_8021D14, 0x802DF78);
        SYNC_CHECK(0x802DF78, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DF78);
    }
    /* 0802DF78: ldrb r0, [r4,#9] */
    r0 = LD8(r4 + 9);
    /* 0802DF7A: mov r1, #4 */
    r1 = 4;
    /* 0802DF7C: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0802DF8A;
    }
    /* 0802DF7E: beq locret_802DF8A */
    /* 0802DF80: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DF82: mov r1, #6 */
    r1 = 6;
    /* 0802DF84: mov r2, #1 */
    r2 = 1;
    /* 0802DF86: bl tableAddSaturatedByte_800AB46 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DF8A | 1u;
        CALL_LEAF(tableAddSaturatedByte_800AB46, 0x802DF8A);
        SYNC_CHECK(0x802DF8A, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DF8A);
    }
L_0802DF8A:;
    /* 0802DF8A: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802DF34_typed(u32 a0, u32 a1, u32 a2, u32 a5) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_startChipAttackAndCount_802DF34);
    LR = return_address;
}

/*
 * battle_startChipAttackAndCount_802DF34(r0 = a0, r1 = a1, r2 = a2, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_startChipAttackAndCount_802DF34(void) {
    sub_802DF34_typed(R0, R1, R2, R5);
    return DONE;
}

/* ── battle_startChipAttack_802DF8C ── */
/*
 * battle_startChipAttack_802DF8C: Proposed name: battleObject_loadChipAttackData_802DF8C. Loads a chip's attack stats from the
 * chip database into the battle object's attack slot and refreshes the battle HUD.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DF8C-0802DFC8
 * THUMB, bn6f asm03_0.s:17735). Contract: inputs r0 r1 r2 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802DF8C_typed) */
static Next L_battle_startChipAttack_802DF8C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r7 = R7, lr = LR;
    /* 0802DF8C: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 0802DF8E: push {r1,r2} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
    }
    /* 0802DF90: ldr r7, [r5,#0x58] */
    r7 = LD32(r5 + 0x58);
    /* 0802DF92: add r7, #0xa0 */
    r7 = r7 + 0xA0;
    /* 0802DF94: strh r0, [r7,#0x14] */
    ST16(r7 + 0x14, r0);
    /* 0802DF96: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x802DF9A | 1u;
        CALL_LEAF(getChip8021DA8, 0x802DF9A);
        SYNC_CHECK(0x802DF9A, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DF9A);
    }
    /* 0802DF9A: pop {r1,r2} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        SP = a + 8;
    }
    /* 0802DF9C: strh r1, [r7,#8] */
    ST16(r7 + 8, r1);
    /* 0802DF9E: strh r2, [r7,#6] */
    ST16(r7 + 6, r2);
    /* 0802DFA0: ldrb r1, [r0,#0xa] */
    r1 = LD8(r0 + 0xA);
    /* 0802DFA2: strh r1, [r7,#0xa] */
    ST16(r7 + 0xA, r1);
    /* 0802DFA4: ldrh r1, [r0,#4] */
    r1 = LD16(r0 + 4);
    /* 0802DFA6: strh r1, [r7,#2] */
    ST16(r7 + 2, r1);
    /* 0802DFA8: ldr r1, [r0,#0x10] */
    r1 = LD32(r0 + 0x10);
    /* 0802DFAA: str r1, [r7,#0xc] */
    ST32(r7 + 0xC, r1);
    /* 0802DFAC: ldrb r1, [r0,#0xc] */
    r1 = LD8(r0 + 0xC);
    /* 0802DFAE: strb r1, [r7,#3] */
    ST8(r7 + 3, r1);
    /* 0802DFB0: ldrb r1, [r0,#0x14] */
    r1 = LD8(r0 + 0x14);
    /* 0802DFB2: strb r1, [r7,#5] */
    ST8(r7 + 5, r1);
    /* 0802DFB4: mov r1, #0 */
    r1 = 0;
    /* 0802DFB6: strh r1, [r7] */
    ST16(r7, r1);
    /* 0802DFB8: strb r1, [r7,#4] */
    ST8(r7 + 4, r1);
    /* 0802DFBA: ldrb r0, [r0,#0xb] */
    r0 = LD8(r0 + 0xB);
    /* 0802DFBC: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x802DFC0 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802DFC0, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DFC0);
    }
    /* 0802DFC0: mov r0, #0x40 */
    r0 = 0x40;
    /* 0802DFC2: bl dispatch_801DACC // (a0: flags32) -> () */
    {
        R0 = r0;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x802DFC6 | 1u;
        CALL_LEAF(dispatch_801DACC, 0x802DFC6);
        SYNC_CHECK(0x802DFC6, R5);
        lr = LR;
        RET_ASSERT(0x802DFC6);
    }
    /* 0802DFC6: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802DF8C_typed(u32 a0, u32 a1, u32 a2, u32 a5) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_startChipAttack_802DF8C);
    LR = return_address;
}

/*
 * battle_startChipAttack_802DF8C(r0 = a0, r1 = a1, r2 = a2, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_startChipAttack_802DF8C(void) {
    sub_802DF8C_typed(R0, R1, R2, R5);
    return DONE;
}

/* ── battle_setupAllianceEntryKind3_802DFC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_battle_setupAllianceEntryKind3_802DFC8(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_setupAllianceEntryKind3_802DFC8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline bool call_battle_testFlag0x40_800A8F8_battle_setupAllianceEntryKind3_802DFC8(void) {
    u32 result = is_battle_flag_0x40_set();
    return result == 0;
}

u32 init_alliance_entry_defaults(u32 entryIndex);
/* generated wrapper: battle_initAllianceEntryDefaults calls its typed function init_alliance_entry_defaults directly (C values, no guest registers) */
static inline void call_battle_initAllianceEntryDefaults(u32 entryIndex) {
    init_alliance_entry_defaults(entryIndex);
}

/* One per-alliance record of the pool at unk_2036120, layout as this function uses it. */
typedef struct {
    u8 Active;
    u8 pad_01[0x0A];
    u8 Target;
    u8 pad_0C[2];
    u8 Kind;
    u8 pad_0F[1];
    u8 Ready;
    u8 PanelX;
    u8 pad_12[0x1BE];
} AllianceEntry_battle_setupAllianceEntryKind3_802DFC8;

enum {
    ALLIANCE_ENTRY_NO_TARGET = 0xFF,
    ALLIANCE_ENTRY_KIND_BATTLE_OBJECT = 3 /* the "kind 3" entry set up for a battle object */
};

/* Set up a kind-3 alliance entry for a battle object.
 * Clears the entry of the object's alliance, then fills it in only if
 * battle_testFlag0x40 reports that the flag is set. */
void setup_alliance_entry_kind3(BattleObject *battle) {
    u8 alliance = battle->Alliance;
    u32 entry_address = call_getEntryPtr_2036120_1D0_802E070_battle_setupAllianceEntryKind3_802DFC8(alliance);
    AllianceEntry_battle_setupAllianceEntryKind3_802DFC8 *entry =
        (AllianceEntry_battle_setupAllianceEntryKind3_802DFC8 *)&unk_2036120 + alliance;

    call_ZeroFillByWord_battle_setupAllianceEntryKind3_802DFC8(
        entry_address, sizeof(AllianceEntry_battle_setupAllianceEntryKind3_802DFC8));

    if (call_battle_testFlag0x40_800A8F8_battle_setupAllianceEntryKind3_802DFC8()) {
        return;
    }

    entry->Active = 1;
    entry->Target = ALLIANCE_ENTRY_NO_TARGET;
    entry->Ready = 1;
    entry->PanelX = battle->PanelX;
    entry->Kind = ALLIANCE_ENTRY_KIND_BATTLE_OBJECT;

    call_battle_initAllianceEntryDefaults(battle->Alliance);
}

/* battle_setupAllianceEntryKind3_802DFC8: r5 = battle object -> (none) */
Next battle_setupAllianceEntryKind3_802DFC8(void) {
    setup_alliance_entry_kind3(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initWorkArea_802DFFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initWorkArea_802DFFC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void clear_work_buffer_20000A0(void);
/* generated wrapper: zeroFill_802E544 calls its typed function clear_work_buffer_20000A0 directly (C values, no guest registers) */
static inline void call_zeroFill_802E544(void) {
    clear_work_buffer_20000A0();
}

enum { BATTLE_WORK_AREA_BYTES = 0x3A0 };

/* Battle setup: clear the battle work area, hook up the first battle object,
 * then clear the separate fixed work buffer. */
void init_battle_work_area(void) {
    call_ZeroFillByWord_battle_initWorkArea_802DFFC(A_unk_2036120, BATTLE_WORK_AREA_BYTES);

    /* Battle object pointer slot inside the work area, so it is written after the clear. */
    dword_2036334 = A_eT1BattleObject0;

    call_zeroFill_802E544();
}

/* battle_initWorkArea_802DFFC: no arguments. */
Next battle_initWorkArea_802DFFC(void) {
    init_battle_work_area();
    RETURN_TO_CALLER();
}

/* ── zeroFill_802E014 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_802E014(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void clear_work_buffer_20000A0(void);
/* generated wrapper: zeroFill_802E544 calls its typed function clear_work_buffer_20000A0 directly (C values, no guest registers) */
static inline void call_zeroFill_802E544_zeroFill_802E014(void) {
    clear_work_buffer_20000A0();
}

/* Size in bytes of each battle scratch buffer cleared at startup. */
#define BATTLE_SCRATCH_BYTES 0x60

/* Clear the two battle scratch buffers, point the battle object's
 * owner slot at eT1BattleObject0, then run the follow-up clear.
 * The follow-up clear preserves r2, so r2 keeps the value the
 * ZeroFillByWord call left there. */
static void clear_battle_scratch_buffers(void) {
    call_ZeroFillByWord_zeroFill_802E014(A_unk_2036120, BATTLE_SCRATCH_BYTES);
    call_ZeroFillByWord_zeroFill_802E014(A_unk_20362F0, BATTLE_SCRATCH_BYTES);

    /* Store the first battle object pointer at offset 0x44 of the second buffer. */
    dword_2036334 = A_eT1BattleObject0;

    call_zeroFill_802E544_zeroFill_802E014();
}

/* zeroFill_802E014(lr) -> r2
 * r2 is not written here: it is the value left by the last ZeroFillByWord call. */
Next zeroFill_802E014(void) {
    clear_battle_scratch_buffers();
    RETURN_TO_CALLER();
}

/* ── battle_addCappedCounter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_battle_addCappedCounter(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

enum { COUNTER_CAP = 0x4000 };

/* One 0x1D0-byte entry of the table at unk_2036120, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    u16 Counter;
    u8 pad_2A[0x1A6];
} BattleEntry;

/* Add `amount` to the counter of the entry selected by `entryIndex`, capping it at COUNTER_CAP.
 * Returns the entry's address. */
u32 add_capped_counter(u32 entryIndex, u32 amount) {
    u32 entryAddress = call_getEntryPtr_2036120_1D0_802E070_battle_addCappedCounter(entryIndex);
    BattleEntry *entry = &((BattleEntry *)&unk_2036120)[entryIndex];
    s32 total = entry->Counter + amount;

    if (total > COUNTER_CAP) {
        total = COUNTER_CAP;
    }
    entry->Counter = total;
    return entryAddress;
}

/* battle_addCappedCounter(r0 = entry index, r1 = amount) -> r1 = cap, r2 = entry address */
Next battle_addCappedCounter(void) {
    R2 = add_capped_counter(R0, R1);
    R1 = COUNTER_CAP;
    RETURN_TO_CALLER();
}

/* ── battle_subCappedCounter ── */
/*
 * battle_subCappedCounter: Subtracts a (scaled) amount from a battle entity's counter at field 0x28, clamping
 * to zero.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E04E-0802E066
 * THUMB, bn6f asm03_0.s:17874). Contract: inputs r0 r1 lr; outputs c v r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_subCappedCounter_typed) */
static Next L_battle_subCappedCounter(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0802E04E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E050: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0802E052: bl getEntryPtr_2036120_1D0_802E070 */
    {
        SYNC_SNAP(R2) LR = (u32)0x802E056 | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802E056);
        SYNC_CHECK(0x802E056, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E056);
    }
    /* 0802E056: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0802E058: mov r2, r0 */
    r2 = r0;
    /* 0802E05A: ldrh r0, [r2,#0x28] */
    r0 = LD16(r2 + 0x28);
    /* 0802E05C: sub r0, r0, r1 */
    r0 = SUBS(r0, r1);
    nz = r0;
    /* 0802E05E: bge loc_802E062 */
    if (COND_GE) {
        goto L_0802E062;
    }
    /* 0802E060: mov r0, #0 */
    r0 = 0;
L_0802E062:;
    /* 0802E062: strh r0, [r2,#0x28] */
    ST16(r2 + 0x28, r0);
    /* 0802E064: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_subCappedCounter_typed(u32 entity_index, u32 amount) {
    R0 = entity_index;
    R1 = amount;
    u32 return_address = LR;
    run(L_battle_subCappedCounter);
    LR = return_address;
}

/*
 * battle_subCappedCounter(r0 = entity_index, r1 = amount) -> nothing. The other results its contract lists (c v
 * r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_subCappedCounter(void) {
    battle_subCappedCounter_typed(R0, R1);
    return DONE;
}

/* ── copy_readEntryHalfword28_802E066 ── */
/*
 * copy_readEntryHalfword28_802E066: Proposed name: copy_readEntryHalfword28_802E066. Returns the 16-bit value
 * at offset 0x28 of entry r0 in the fixed-stride record array at unk_2036120.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E066-0802E070 THUMB, bn6f asm03_0.s:17892). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is copy_readEntryHalfword28_802E066_typed) */
static Next L_copy_readEntryHalfword28_802E066(void) {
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
    /* 0802E066: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E068: bl getEntryPtr_2036120_1D0_802E070 */
    {
        LR = (u32)0x802E06C | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802E06C);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E06C);
    }
    /* 0802E06C: ldrh r0, [r0,#0x28] */
    r0 = LD16(r0 + 0x28);
    /* 0802E06E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 copy_readEntryHalfword28_802E066_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_copy_readEntryHalfword28_802E066);
    LR = return_address;
    return R0;
}

/*
 * copy_readEntryHalfword28_802E066(r0 = a0) -> r0. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next copy_readEntryHalfword28_802E066(void) {
    R0 = copy_readEntryHalfword28_802E066_typed(R0);
    return DONE;
}

/* ── getEntryPtr_2036120_1D0_802E070 ── */
/* Bytes per entry: 0xE8 * 2 = 0x1D0. */
#define ENTRY_STRIDE 0x1D0

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base) {
    EntrySlotAddr result;
    result.product = index * ENTRY_STRIDE;
    result.sum = (BattleAllianceEntry *)(table_base + result.product);
    return result;
}

/* getEntryPtr_2036120_1D0_802E070(r0 = index) -> r0 = &unk_2036120[index], r1 = table base. */
Next getEntryPtr_2036120_1D0_802E070(void) {
    EntrySlotAddr slot = entry_slot_address(R0, (u8 *)&unk_2036120);
    R0 = (u32)(uintptr_t)slot.sum;
    R1 = A_unk_2036120;
    RETURN_TO_CALLER();
}

/* ── battle_initAllianceEntryDefaults ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_battle_initAllianceEntryDefaults(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

/* One 0x1D0-byte alliance-pool entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 unk_02;
    u8 unk_03;
    u8 pad_04[0x14];
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 pad_24[6];
    u16 unk_2A;
    u8 pad_2C[0x24];
    u8 unk_50;
    u8 pad_51[0x17F];
} AllianceEntry_battle_initAllianceEntryDefaults;

enum { ENTRY_UNK_02_DEFAULT = 0xB4, ENTRY_UNK_50_OFFSET = 0x50 };

/* Clear the alliance entry's per-battle state and set its defaults.
 * Returns the offset of the last cleared byte, which the original leaves behind. */
u32 init_alliance_entry_defaults(u32 entryIndex) {
    /* the alliance pool is an array of these entries */
    AllianceEntry_battle_initAllianceEntryDefaults *entry =
        (AllianceEntry_battle_initAllianceEntryDefaults *)&unk_2036120 + entryIndex;

    call_getEntryPtr_2036120_1D0_802E070_battle_initAllianceEntryDefaults(entryIndex);

    entry->unk_03 = 0;
    entry->unk_2A = 0;
    entry->unk_50 = 0;
    entry->unk_18 = -1; /* mark the three word slots as unset */
    entry->unk_1C = -1;
    entry->unk_20 = -1;
    entry->unk_02 = ENTRY_UNK_02_DEFAULT;

    return ENTRY_UNK_50_OFFSET;
}

/* battle_initAllianceEntryDefaults: r0 = entry index -> r2 */
Next battle_initAllianceEntryDefaults(void) {
    R2 = init_alliance_entry_defaults(R0);
    RETURN_TO_CALLER();
}

/* ── TestBattleFlag_0x40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags(void) {
    return battle_get_flags();
}

/* TestBattleFlag_0x40: r0 = battle_getFlags() & 0x40, r1 = 0x40 (the mask).
 * Flags N/Z follow the AND result. The return address in LR comes from the
 * call wrapper, as in the original's bl. */

#define BATTLE_FLAG_MASK_0x40 0x40u

FlagTestResult test_battle_flag_mask(u32 mask) {
    FlagTestResult result;
    u32 flags = call_battle_getFlags();
    result.mask = mask;
    result.masked = flags & mask;
    return result;
}

/* TestBattleFlag_0x40(r10 = battle object) -> r0 = masked flags, r1 = 0x40, flags NZ */
Next TestBattleFlag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(BATTLE_FLAG_MASK_0x40);
    R0 = result.masked;
    R1 = result.mask;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_rollStatTableJitter_802E0A6 ── */
/*
 * battle_rollStatTableJitter_802E0A6: Proposed name: battle_rollStatTableJitter_802E0A6. Returns a random value
 * from 0 to 7 added to a byte from a small 11-entry table. The table index is a NaviStats byte (offset 0x29)
 * read for the battle object's alliance.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E0A6-0802E0D4
 * THUMB, bn6f asm03_0.s:17951). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_rollStatTableJitter_802E0A6_typed) */
static Next L_battle_rollStatTableJitter_802E0A6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, lr = LR;
    /* 0802E0A6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E0A8: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4) LR = (u32)0x802E0AC | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x802E0AC);
        SYNC_CHECK(0x802E0AC, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E0AC);
    }
    /* 0802E0AC: mov r4, #7 */
    r4 = 7;
    /* 0802E0AE: and r4, r0 */
    r4 = r4 & r0;
    /* 0802E0B0: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802E0B2: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R4) LR = (u32)0x802E0B6 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802E0B6);
        SYNC_CHECK(0x802E0B6, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E0B6);
    }
    /* 0802E0B6: ldr r1, off_802E0C0 // =byte_802E0C4 */
    r1 = A_byte_802E0C4;
    /* 0802E0B8: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0802E0BA: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 0802E0BC: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_rollStatTableJitter_802E0A6_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_rollStatTableJitter_802E0A6);
    LR = return_address;
}

/*
 * battle_rollStatTableJitter_802E0A6(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_rollStatTableJitter_802E0A6(void) {
    battle_rollStatTableJitter_802E0A6_typed(R5);
    return DONE;
}

/* ── aiAttack_startStatsAttack ── */
/*
 * aiAttack_startStatsAttack: AI attack launcher: stashes three incoming attack parameters into the battle
 * object's AI sub-struct, reads a NaviStats byte for the object's side, then starts attack 0x10 and steps the
 * AI attack state machine once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E0D4-0802E112
 * THUMB, bn6f asm03_0.s:17976). Contract: inputs r0 r1 r2 r4 r5 r6 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_startStatsAttack_typed) */
static Next L_aiAttack_startStatsAttack(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 0802E0D4: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 0802E0D6: ldr r7, [r5,#0x58] */
    r7 = LD32(r5 + 0x58);
    /* 0802E0D8: add r7, #0xa0 */
    r7 = r7 + 0xA0;
    /* 0802E0DA: push {r0-r2} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
    }
    /* 0802E0DC: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802E0DE: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x802E0E2 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802E0E2);
        SYNC_CHECK(0x802E0E2, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E0E2);
    }
    /* 0802E0E2: mov r3, r0 */
    r3 = r0;
    /* 0802E0E4: pop {r0-r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        SP = a + 12;
    }
    /* 0802E0E6: strb r0, [r7,#0x16] */
    ST8(r7 + 0x16, r0);
    /* 0802E0E8: strb r1, [r7,#0x17] */
    ST8(r7 + 0x17, r1);
    /* 0802E0EA: strh r2, [r7,#0x18] */
    ST16(r7 + 0x18, r2);
    /* 0802E0EC: mov r0, #2 */
    r0 = 2;
    /* 0802E0EE: strb r0, [r7,#3] */
    ST8(r7 + 3, r0);
    /* 0802E0F0: mov r0, #0x10 */
    r0 = 0x10;
    /* 0802E0F2: bl object_setAttack4 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x802E0F6 | 1u;
        CALL_DIRECT(object_setAttack4);
        SYNC_CHECK(0x802E0F6, R3, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802E0F6);
    }
    /* 0802E0F6: bl aiAttack_stepStateMachine_80EB04C */
    {
        R3 = r3;
        R7 = r7;
        LR = (u32)0x802E0FA | 1u;
        CALL_LEAF(aiAttack_stepStateMachine_80EB04C, 0x802E0FA);
        lr = LR;
        RET_ASSERT(0x802E0FA);
    }
    /* 0802E0FA: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void aiAttack_startStatsAttack_typed(u32 a0, u32 a1, u32 three_attack_parameter, u32 a4, u32 battle_object,
                                            u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = three_attack_parameter;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    u32 return_address = LR;
    run(L_aiAttack_startStatsAttack);
    LR = return_address;
}

/*
 * aiAttack_startStatsAttack(r0 = a0, r1 = a1, r2 = three_attack_parameter, r4 = a4, r5 = battle_object, r6 =
 * a6) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_startStatsAttack(void) {
    aiAttack_startStatsAttack_typed(R0, R1, R2, R4, R5, R6);
    return DONE;
}

/* ── battle_setBeastLinkFlag_0802E112 ── */
#define BATTLE_FLAG_BEAST_LINK             0x40
#define BATTLE_EFFECT_BLOCK_BEAST_LINK     0x200000
#define BATTLE_EFFECT_NETWORK              0x08
#define EVENT_1722_BEAST_LINK_GATE_RELATED 0x1722

enum {
    BEAST_LINK_MODE_CROSSOVER = 1,
    BEAST_LINK_MODE_TOMAHAWK = 7,
    BEAST_LINK_MODE_DUSTMAN = 9,
    BEAST_LINK_MODE_VIRUS_BATTLER = 6
};

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result != 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 hi, u16 lo) {
    EventFlagByte result = story_flag_test_from_immediate(hi, lo);
    return !((result.value & result.mask) == 0);
}

BattleFlagsResult set_battle_flags(u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline void call_battle_setFlags(u32 flags) {
    set_battle_flags(flags);
}

void maybe_set_battle_flag_0x40(void) {
    /* Beast Link is unavailable in crossover and minigame battles. */
    u32 mode = call_GetBattleMode();
    if (mode == BEAST_LINK_MODE_CROSSOVER || mode == BEAST_LINK_MODE_TOMAHAWK || mode == BEAST_LINK_MODE_DUSTMAN ||
        mode == BEAST_LINK_MODE_VIRUS_BATTLER) {
        return;
    }

    if (call_GetBattleEffects() & BATTLE_EFFECT_BLOCK_BEAST_LINK) {
        return;
    }

    /* With the gate byte clear, require a network battle and the event flag. */
    if (!call_notZero_eByte200AD04()) {
        if (!(call_GetBattleEffects() & BATTLE_EFFECT_NETWORK)) {
            return;
        }
        if (!call_TestEventFlagFromImmediate(EVENT_1722_BEAST_LINK_GATE_RELATED >> 16,
                                             EVENT_1722_BEAST_LINK_GATE_RELATED)) {
            return;
        }
    }

    call_battle_setFlags(BATTLE_FLAG_BEAST_LINK);
}

Next battle_setBeastLinkFlag_0802E112(void) {
    maybe_set_battle_flag_0x40();
    RETURN_TO_CALLER();
}

/* ── battle_updateCustGaugeFromAI_802E156 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40_battle_updateCustGaugeFromAI_802E156(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_update_cust_gauge_from_ai_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_update_cust_gauge_from_ai_entry, entry_slot_address(index, (u8 *)&unk_2036120).sum);
}

SetCustGaugeResult set_cust_gauge(u32 requested);
/* generated wrapper: SetCustGauge calls its typed function set_cust_gauge directly (C values, no guest registers) */
static inline void call_SetCustGauge(u32 requested) {
    set_cust_gauge(requested);
}

/* battle_updateCustGaugeFromAI_802E156: 0802E156-0802E1B4 THUMB
 * Updates the Cust gauge from the player side's entry when battle flag 0x40 is set.
 * The flag test is a TST, so Z set means the flag is clear and the function returns early.
 * r4 is saved and restored by the original push/pop, so it is left untouched here.
 * The flags from SetCustGauge (and from the flag test on the early path) reach the
 * caller through the wrapper calls, so the adapter does not set them. */

void update_cust_gauge_from_ai(void) {
    if (call_TestBattleFlag_0x40_battle_updateCustGaugeFromAI_802E156()) { /* beq: Z set means the flag is clear */
        return;
    }

    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 player_side = battle_state->PlayerSide;

    Rec_update_cust_gauge_from_ai_entry *entry = call_getEntryPtr_2036120_1D0_802E070(player_side);
    u16 gauge = entry->unk_28;
    call_SetCustGauge(gauge);
}

/* 0802E156: entry point. Takes the toolkit pointer in r10 and returns to the caller. */
Next battle_updateCustGaugeFromAI_802E156(void) {
    update_cust_gauge_from_ai();
    RETURN_TO_CALLER();
}

/* ── sub_zeroIfAbove0x139_802E1B4 ── */
/* sub_zeroIfAbove0x139_802E1B4: 0802E1B4-0802E1BE THUMB, bn6f asm03_0.s:18107
 * Passes r0 through if it is at most 0x139 as a signed value; otherwise returns 0.
 * r2 always ends up holding the threshold 0x139. */
#define THRESHOLD_139 0x139

u32 zero_if_above_threshold(u32 value) {
    if ((s32)value <= THRESHOLD_139) { /* signed compare, as ble */
        return value;
    }
    return 0;
}

/* sub_zeroIfAbove0x139_802E1B4(r0 = value) -> r0 = clamped value, r2 = 0x139 */
Next sub_zeroIfAbove0x139_802E1B4(void) {
    R0 = zero_if_above_threshold(R0);
    R2 = THRESHOLD_139;
    RETURN_TO_CALLER();
}

/* ── battle_setEntryFieldBAndTimer ── */
u32 is_battle_flag_0x40_set(void);

/* Timer values written to the entry. */
enum {
    ENTRY_TIMER_BASE = 0x1E0,
    ENTRY_TIMER_FLAGGED = 0x168 /* used when battle flag 0x40 is set */
};

/* One 0x1D0-byte record of the table at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0B];
    u8 unk_0B;
    u8 pad_0C[0x22];
    u16 Timer;
    u8 pad_30[0x1A0];
} BattleEntrySlot;

/* Store field B and the timer into the table entry for this battle object's alliance. */
static void set_entry_field_b_and_timer(BattleObject *battle_object, u8 field_b, BattleEntrySlot *entries) {
    u16 timer = ENTRY_TIMER_BASE;
    if (is_battle_flag_0x40_set() != 0) {
        timer = ENTRY_TIMER_FLAGGED;
    }

    BattleEntrySlot *entry = &entries[battle_object->Alliance];

    entry->unk_0B = field_b;
    entry->Timer = timer;
}

/* battle_setEntryFieldBAndTimer(r4 = field B value, r5 = battle object) -> r1 = entry table address */
Next battle_setEntryFieldBAndTimer(void) {
    set_entry_field_b_and_timer(G(BattleObject, R5), (u8)R4, G(BattleEntrySlot, A_unk_2036120));
    R1 = A_unk_2036120;
    RETURN_TO_CALLER();
}

/* ── battle_DecrementAllianceTimer_802E1D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_battle_DecrementAllianceTimer_802E1D8(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

/* One per-alliance record of the table at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x30];
    u16 Timer;
    u8 pad_32[0x19E];
} AllianceEntry_battle_DecrementAllianceTimer_802E1D8;

/* Count down the alliance entry's timer by one tick, stopping at zero.
 * The entry is selected by the object's alliance byte. */
void decrement_alliance_timer(BattleObject *battle_object) {
    u32 alliance = battle_object->Alliance;
    AllianceEntry_battle_DecrementAllianceTimer_802E1D8 *entries =
        (AllianceEntry_battle_DecrementAllianceTimer_802E1D8 *)&unk_2036120;
    AllianceEntry_battle_DecrementAllianceTimer_802E1D8 *entry = &entries[alliance];

    /* the game's entry getter; it yields the address of this same entry */
    call_getEntryPtr_2036120_1D0_802E070_battle_DecrementAllianceTimer_802E1D8(alliance);

    if (entry->Timer != 0) {
        entry->Timer--;
    }
}

/* battle_DecrementAllianceTimer_802E1D8(r5 = battle object); returns to lr */
Next battle_DecrementAllianceTimer_802E1D8(void) {
    decrement_alliance_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_clearAllianceState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u8 *call_getEntryPtr_2036120_1D0_802E070_ai_clearAllianceState(u32 index) {
    return G(u8, entry_slot_address(index, (u8 *)&unk_2036120).sum);
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);

/* Offsets of the two per-alliance state bytes in the entry that is cleared. */
#define ALLIANCE_ENTRY_STATE_40 0x40
#define ALLIANCE_ENTRY_STATE_41 0x41

/* AI data flags (word at +0x44) that are dropped along with the alliance state. */
#define AI_ALLIANCE_FLAGS 0x1F00000

/* One alliance's AI state record; layout as this function uses it. */
typedef struct {
    u8 pad_00[ALLIANCE_ENTRY_STATE_40];
    u8 unk_40;
    u8 unk_41;
} AllianceAiState;

/* Reset the shared state of the battle object's alliance, then clear the
 * matching flags in the object's AI data. */
ClearAllianceStateResult clear_alliance_state(BattleObject *object) {
    u32 alliance = object->Alliance;
    AllianceAiState *entry = (AllianceAiState *)call_getEntryPtr_2036120_1D0_802E070_ai_clearAllianceState(alliance);

    entry->unk_40 = 0;
    entry->unk_41 = 0;

    ClearAIFlagsResult cleared = clear_ai_data_flags_ClearAIData_Unk_44_Flag(AI_ALLIANCE_FLAGS, object);
    return (ClearAllianceStateResult){ALLIANCE_ENTRY_STATE_41, cleared.ai_data};
}

Next ai_clearAllianceState(void) {
    ClearAllianceStateResult result = clear_alliance_state(G(BattleObject, R5));
    R2 = result.last_entry_offset;
    RETURN_TO_CALLER();
}

/* ── loadIndexedPaletteToBuffer_802E240 ── */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

/* Number of halfwords copied into ePaletteBuffer. */
#define PALETTE_COPY_HALFWORDS 0x3C

/* Copies the palette selected by `index` into ePaletteBuffer.
 * The table at off_802E260 holds one 32-bit source pointer per index. */
void load_indexed_palette_to_buffer(u32 index) {
    u32 source = off_802E260[index];
    copy_halfwords_CopyHalfwords(source, A_ePaletteBuffer, PALETTE_COPY_HALFWORDS);
}

/* loadIndexedPaletteToBuffer_802E240(r0 = palette index) */
Next loadIndexedPaletteToBuffer_802E240(void) {
    u32 preserved = R3;
    load_indexed_palette_to_buffer(R0);
    R3 = preserved;
    RETURN_TO_CALLER();
}

/* ── getPointerFromTable802E260_802E252 ── */
/*
 * getPointerFromTable802E260_802E252: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E252-0802E284 THUMB, bn6f asm03_0.s:18199). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E252_typed) */
static Next L_getPointerFromTable802E260_802E252(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802E252: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0802E254: ldr r1, off_802E25C // =off_802E260 */
    r1 = A_off_802E260;
    /* 0802E256: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0802E258: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_802E252_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_getPointerFromTable802E260_802E252);
    LR = return_address;
}

/*
 * getPointerFromTable802E260_802E252(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getPointerFromTable802E260_802E252(void) {
    sub_802E252_typed(R0);
    return DONE;
}

/* ── sub_802E284_getTablePointerByIndex_802E284 ── */
/*
 * sub_802E284_getTablePointerByIndex_802E284: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E284-0802E2C4
 * THUMB, bn6f asm03_0.s:18225). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E284_typed) */
static Next L_sub_802E284_getTablePointerByIndex_802E284(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802E284: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0802E286: ldr r1, off_802E28C // =off_802E290 */
    r1 = A_off_802E290;
    /* 0802E288: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0802E28A: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802E284_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_802E284_getTablePointerByIndex_802E284);
    LR = return_address;
}

/*
 * sub_802E284_getTablePointerByIndex_802E284(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_802E284_getTablePointerByIndex_802E284(void) {
    sub_802E284_typed(R0);
    return DONE;
}

/* ── battle_processSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    Rec_commit_network_chip_entry *r0;
} call_getEntryPtr_2036120_1D0_802E070_result_battle_processSelectedChip;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_battle_processSelectedChip
call_getEntryPtr_2036120_1D0_802E070_battle_processSelectedChip(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_battle_processSelectedChip){
        G(Rec_commit_network_chip_entry, R0)};
}

EntryProbeResult probe_entry(u32 selector, u32 entry_r7);
typedef struct {
    u32 value;
    u32 value2;
} call_sub_802E558_result;
/* generated wrapper: battle_getValidChipIdAtR7_802E558 calls its typed function probe_entry directly (C values, no guest registers) */
static inline call_sub_802E558_result call_sub_802E558(u32 selector, u32 r7) {
    EntryProbeResult result = probe_entry(selector, r7);
    return (call_sub_802E558_result){result.r0, result.r1};
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline u32 call_battle_isPaused(void) {
    return query_battle_paused().paused;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 compute_scaled_value(Rec_commit_network_chip_entry *obj);
/* generated wrapper: battle_getChipUseDelay_802E69C calls its typed function compute_scaled_value directly (C values, no guest registers) */
static inline u32 call_sub_802E69C(Rec_commit_network_chip_entry *obj) {
    return compute_scaled_value(obj);
}

typedef struct {
    u32 r2;
} call_battle_addCappedCounter_result;
/* register form: generated wrapper: battle_addCappedCounter has no typed C interface yet */
static inline call_battle_addCappedCounter_result call_battle_addCappedCounter(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_addCappedCounter);
    return (call_battle_addCappedCounter_result){R2};
}

typedef struct {
    u32 r0, r3;
} call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){R0, R3};
}

typedef struct {
    u32 r0, r2;
} call_getChip8021DA8_result_battle_processSelectedChip;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battle_processSelectedChip call_getChip8021DA8_battle_processSelectedChip(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battle_processSelectedChip){R0, R2};
}

typedef struct {
    u32 r0, r2, r6, r7;
} call_sub_802E82A_result;
/* register form: generated wrapper: battle_enter802E834WithR7Zero_802E82A has no typed C interface yet */
static inline call_sub_802E82A_result call_sub_802E82A(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_enter802E834WithR7Zero_802E82A);
    return (call_sub_802E82A_result){R0, R2, R6, R7};
}

typedef struct {
    u32 r0, r2, r6, r7;
} call_battle_setEntryFieldAndAIDataFlag_result;
/* register form: generated wrapper: battle_setEntryFieldAndAIDataFlag has no typed C interface yet */
static inline call_battle_setEntryFieldAndAIDataFlag_result call_battle_setEntryFieldAndAIDataFlag(u32 r0, u32 r1,
                                                                                                   u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_setEntryFieldAndAIDataFlag);
    return (call_battle_setEntryFieldAndAIDataFlag_result){R0, R2, R6, R7};
}

typedef struct {
    u32 r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_battle_processSelectedChip;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_processSelectedChip call_PlaySoundEffect_battle_processSelectedChip(
    u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_processSelectedChip){R4, R5, R6, R7, R10};
}

void queue_battle_hud_gfx_and_start_timer(void);
/* generated wrapper: battle_hudQueueGfxLoadAndStartTimer calls its typed function queue_battle_hud_gfx_and_start_timer directly (C values, no guest registers) */
static inline void call_battle_hudQueueGfxLoadAndStartTimer(void) {
    queue_battle_hud_gfx_and_start_timer();
}

typedef struct {
    u32 r0, r2, r4, r5, r6, r7;
} call_getRemainingChipCount_result_battle_processSelectedChip;
/* register form: generated wrapper: getRemainingChipCount has no typed C interface yet */
static inline call_getRemainingChipCount_result_battle_processSelectedChip
call_getRemainingChipCount_battle_processSelectedChip(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(getRemainingChipCount);
    return (call_getRemainingChipCount_result_battle_processSelectedChip){R0, R2, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r2;
} call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){R0, R2};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_sub_801E2BA_result_battle_processSelectedChip;
/* register form: generated wrapper: battle_showTextWithValue_801E2BA has no typed C interface yet */
static inline call_sub_801E2BA_result_battle_processSelectedChip call_sub_801E2BA_battle_processSelectedChip(
    u32 r0, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_showTextWithValue_801E2BA);
    return (call_sub_801E2BA_result_battle_processSelectedChip){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7;
} call_queueRecordHalfwordEntry_result;
/* register form: generated wrapper: queueRecordHalfwordEntry has no typed C interface yet */
static inline call_queueRecordHalfwordEntry_result call_queueRecordHalfwordEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(queueRecordHalfwordEntry);
    return (call_queueRecordHalfwordEntry_result){R5, R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r6, r7, r8, r9, r10, r11, r12;
} call_sub_8029514_result;
/* register form: generated wrapper: battle_enterLoc802952AWithFlag1_8029514 has no typed C interface yet */
static inline call_sub_8029514_result call_sub_8029514(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_enterLoc802952AWithFlag1_8029514);
    return (call_sub_8029514_result){R0, R1, R2, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2;
} call_battle_initAllianceEntryDefaults_result_battle_processSelectedChip;
/* register form: generated wrapper: battle_initAllianceEntryDefaults has no typed C interface yet */
static inline call_battle_initAllianceEntryDefaults_result_battle_processSelectedChip
call_battle_initAllianceEntryDefaults_battle_processSelectedChip(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_initAllianceEntryDefaults);
    return (call_battle_initAllianceEntryDefaults_result_battle_processSelectedChip){R2};
}

void update_entry_countdown(u32 slot);
/* generated wrapper: battle_tickRecordListShuffle_802E790 calls its typed function update_entry_countdown directly (C values, no guest registers) */
static inline void call_sub_802E790(u32 slot) {
    update_entry_countdown(slot);
}

/* battle_processSelectedChip: 0802E2C4-0802E440 THUMB, bn6f asm03_0.s:18254.
 * Callee-saved r4-r7: the generated wrappers may leave them changed, so the adapter
 * saves them on entry and writes them back on the single return path (as the original's
 * push/pop does). The typed code itself works only on C locals. */

/* Shows the "can't jack in" feedback (sound + HUD) when the entry belongs to the local player. */
static void show_cant_jack_in(u32 side, u32 r2_arg) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    if (battle_state->PlayerSide != side) {
        return;
    }
    call_PlaySoundEffect_battle_processSelectedChip(SOUND_CANT_JACK_IN, r2_arg);
    call_battle_hudQueueGfxLoadAndStartTimer();
}

/* Records a network-slot selection: stores the new cost/state fields in the entry. */
static void commit_network_chip(u32 side, Rec_commit_network_chip_entry *entry, u32 chip_ptr, u32 reserved) {
    call_queueRecordHalfwordEntry(side, entry->unk_24, reserved);
    u32 invert = call_battle_networkInvert(side).r0;
    call_sub_8029514_result rec =
        call_sub_8029514((uintptr_t)entry + 0x18, invert, side, chip_ptr, side, (uintptr_t)entry);
    entry->unk_2A = rec.r0;
    entry->unk_04 = rec.r1;
    entry->unk_05 = rec.r2;

    if (rec.r0 == 0) {
        entry->unk_02 = 0xB4;
        return;
    }
    call_battle_setEntryFieldAndAIDataFlag(side, entry->unk_2A, reserved);
    call_battle_initAllianceEntryDefaults_battle_processSelectedChip(side);
    entry->unk_28 = 0;
}

/* Network chips (entry flag +0x50 set): need the larger gauge threshold, then are
 * queued through the network path. */
static void select_network_chip(u32 side, Rec_commit_network_chip_entry *entry, u32 chip, BattleObject *chip_ptr,
                                u32 reserved, u32 r2_left) {
    if (entry->unk_28 < 0x1500) {
        show_cant_jack_in(side, r2_left);
        return;
    }
    if (!reserved) {
        call_getRemainingChipCount_result_battle_processSelectedChip remaining =
            call_getRemainingChipCount_battle_processSelectedChip(side, chip, 1, (uintptr_t)chip_ptr, side,
                                                                  (uintptr_t)entry);
        if (remaining.r0 == 0xFF) {
            return;
        }
        if (call_battle_networkInvert(side).r0 == 0) {
            call_sub_801E2BA_battle_processSelectedChip(remaining.r0, 1, chip_ptr, side, (uintptr_t)entry);
        }
    }
    commit_network_chip(side, entry, (uintptr_t)chip_ptr, reserved);
}

/* Normal chips: the gauge must reach the cost from the table indexed by the chip's type. */
static void select_standard_chip(u32 side, Rec_commit_network_chip_entry *entry, u32 chip,
                                 Rec_select_standard_chip_chip_ptr *chip_ptr, u32 reserved) {
    u32 cost_index = (chip_ptr->unk_09 & 0x20) ? 1 : chip_ptr->unk_07;
    u32 required = byte_802E430[cost_index];
    u32 r2_left = required;

    if (entry->unk_28 < required) {
        show_cant_jack_in(side, r2_left);
        return;
    }
    if (!reserved) {
        call_sub_802E82A_result check = call_sub_802E82A(side, chip, 0, (uintptr_t)chip_ptr, side, (uintptr_t)entry);
        r2_left = check.r2;
        if (check.r0 == 0xFF) {
            show_cant_jack_in(side, r2_left);
            return;
        }
    }
    call_battle_setEntryFieldAndAIDataFlag_result set =
        call_battle_setEntryFieldAndAIDataFlag(side, entry->unk_24, reserved);
    if (set.r0 != 0) {
        return; /* jacked in: no feedback */
    }
    show_cant_jack_in(side, set.r2);
}

/* Handles the selected chip for one side. Every early return corresponds to a path that
 * skips the rest of the update; the caller stores the last selection afterwards. */
static void select_chip(u32 side, Rec_commit_network_chip_entry *entry) {
    call_sub_802E558_result sel = call_sub_802E558(side, (uintptr_t)entry);
    u32 chip = sel.value & 0x1FF;
    /* Second result of battle_getValidChipIdAtR7_802E558, kept in a stack slot in the original.
     * Nonzero means the selection is already reserved, so the checks are skipped. */
    u32 reserved = sel.value2;
    entry->unk_24 = chip;

    if (call_battle_isPaused() != 0) {
        return;
    }
    if (!call_battle_isTimeStop()) {
        return;
    }

    u32 counter = call_sub_802E69C(entry);
    call_battle_addCappedCounter(side, counter);
    if (call_battle_isBattleOver().r0 != 0) {
        return;
    }

    u32 network = entry->unk_50 != 0;
    chip = entry->unk_24;
    if (chip == 0 || chip == entry->unk_26) {
        return;
    }

    call_getChip8021DA8_result_battle_processSelectedChip chip_info =
        call_getChip8021DA8_battle_processSelectedChip(chip);
    u32 chip_ptr = chip_info.r0;

    if (network) {
        select_network_chip(side, entry, chip, G(BattleObject, chip_ptr), reserved, chip_info.r2);
    } else {
        select_standard_chip(side, entry, chip, G(Rec_select_standard_chip_chip_ptr, chip_ptr), reserved);
    }
}

/* Per-side update: runs the chip selection when the entry is active, then the
 * common epilogue (last-selection bookkeeping and battle_tickRecordListShuffle_802E790). */
void process_selected_chip(u32 side) {
    u32 entry = (uintptr_t)call_getEntryPtr_2036120_1D0_802E070_battle_processSelectedChip(side).r0;
    if (LD8(entry) != 0) {
        select_chip(side, G(Rec_commit_network_chip_entry, entry));
        ST16(entry + 0x26, LD16(entry + 0x24)); /* remember the last selection */
    }
    call_sub_802E790(side);
}

/* battle_processSelectedChip(r0 = side); r10 is always A_eToolkit. */
Next battle_processSelectedChip(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    process_selected_chip(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── bg_getParam0 ── */
/*
 * bg_getParam0: Returns the first halfword parameter of a background-table entry looked up from the given id,
 * used when laying out background tiles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E440-0802E44A THUMB, bn6f asm03_0.s:18443). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is bg_getParam0_typed) */
static Next L_bg_getParam0(void) {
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
    /* 0802E440: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E442: bl battle_lookupRecordByIndex_802E490 */
    {
        LR = (u32)0x802E446 | 1u;
        CALL_LEAF(battle_lookupRecordByIndex_802E490, 0x802E446);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E446);
    }
    /* 0802E446: ldrh r0, [r0] */
    r0 = LD16(r0);
    /* 0802E448: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 bg_getParam0_typed(u32 background_table_id) {
    R0 = background_table_id;
    u32 return_address = LR;
    run(L_bg_getParam0);
    LR = return_address;
    return R0;
}

/*
 * bg_getParam0(r0 = background_table_id) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next bg_getParam0(void) {
    R0 = bg_getParam0_typed(R0);
    return DONE;
}

/* ── bg_getParam1 ── */
/*
 * bg_getParam1: Gets parameter 1 from a battle BG context.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E44A-0802E454 THUMB, bn6f asm03_0.s:18454). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is bg_getParam1_typed) */
static Next L_bg_getParam1(void) {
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
    /* 0802E44A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E44C: bl battle_lookupRecordByIndex_802E490 */
    {
        LR = (u32)0x802E450 | 1u;
        CALL_LEAF(battle_lookupRecordByIndex_802E490, 0x802E450);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E450);
    }
    /* 0802E450: ldrh r0, [r0,#2] */
    r0 = LD16(r0 + 2);
    /* 0802E452: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 bg_getParam1_typed(u32 context_pointer) {
    R0 = context_pointer;
    u32 return_address = LR;
    run(L_bg_getParam1);
    LR = return_address;
    return R0;
}

/*
 * bg_getParam1(r0 = context_pointer) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next bg_getParam1(void) {
    R0 = bg_getParam1_typed(R0);
    return DONE;
}

/* ── battle_readRecordHalfword4_802E454 ── */
/*
 * battle_readRecordHalfword4_802E454: Proposed name: battle_readRecordHalfword4_802E454. Reads the halfword at
 * offset 4 of the battle record returned by sub_802E490 for the given index, and returns it in r0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E454-0802E45E THUMB, bn6f asm03_0.s:18464). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_readRecordHalfword4_802E454_typed) */
static Next L_battle_readRecordHalfword4_802E454(void) {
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
    /* 0802E454: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E456: bl battle_lookupRecordByIndex_802E490 */
    {
        LR = (u32)0x802E45A | 1u;
        CALL_LEAF(battle_lookupRecordByIndex_802E490, 0x802E45A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E45A);
    }
    /* 0802E45A: ldrh r0, [r0,#4] */
    r0 = LD16(r0 + 4);
    /* 0802E45C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_readRecordHalfword4_802E454_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_readRecordHalfword4_802E454);
    LR = return_address;
    return R0;
}

/*
 * battle_readRecordHalfword4_802E454(r0 = a0) -> r0. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_readRecordHalfword4_802E454(void) {
    R0 = battle_readRecordHalfword4_802E454_typed(R0);
    return DONE;
}

/* ── battle_copyIntoRecordByIndex_802E45E ── */
/*
 * battle_copyIntoRecordByIndex_802E45E: Proposed name: battle_copyPacketIntoRecord_802E45E. Writes a link packet into a battle record,
 * filling the unused part of the record with 0xFFFF first.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E45E-0802E490 THUMB, bn6f asm03_0.s:18474). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E45E_typed) */
static Next L_battle_copyIntoRecordByIndex_802E45E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, c = cpu.c, v = cpu.v;
    /* 0802E45E: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0802E460: mov r4, r1 */
    r4 = r1;
    /* 0802E462: bl battle_lookupRecordByIndex_802E490 */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x802E466 | 1u;
        CALL_LEAF(battle_lookupRecordByIndex_802E490, 0x802E466);
        SYNC_CHECK(0x802E466, R2, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E466);
    }
    /* 0802E466: mov r5, r0 */
    r5 = r0;
    /* 0802E468: add r0, #6 */
    r0 = r0 + 6;
    /* 0802E46A: mov r1, #0x3c */
    r1 = 0x3C;
    /* 0802E46C: ldr r2, dword_802E48C // =0xffff */
    r2 = 0xFFFF;
    /* 0802E46E: bl HalfwordFill */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x802E472 | 1u;
        CALL_LEAF(HalfwordFill, 0x802E472);
        SYNC_CHECK(0x802E472, R4, R5);
        lr = LR;
        RET_ASSERT(0x802E472);
    }
    /* 0802E472: ldrh r0, [r4] */
    r0 = LD16(r4);
    /* 0802E474: strh r0, [r5] */
    ST16(r5, r0);
    /* 0802E476: ldrh r0, [r4,#2] */
    r0 = LD16(r4 + 2);
    /* 0802E478: strh r0, [r5,#2] */
    ST16(r5 + 2, r0);
    /* 0802E47A: ldrh r0, [r4,#4] */
    r0 = LD16(r4 + 4);
    /* 0802E47C: strh r0, [r5,#4] */
    ST16(r5 + 4, r0);
    /* 0802E47E: add r0, r4, #6 */
    r0 = r4 + 6;
    /* 0802E480: add r1, r5, #6 */
    r1 = ADDS(r5, 6);
    /* 0802E482: mov r2, #0x36 */
    r2 = 0x36;
    /* 0802E484: bl CopyHalfwords // (u16 *src, u16 *dest, int halfwordCount) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x802E488 | 1u;
        CALL_LEAF(CopyHalfwords, 0x802E488);
        SYNC_CHECK(0x802E488, R4, R5);
        lr = LR;
        RET_ASSERT(0x802E488);
    }
    /* 0802E488: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802E45E_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_battle_copyIntoRecordByIndex_802E45E);
    LR = return_address;
}

/*
 * battle_copyIntoRecordByIndex_802E45E(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_copyIntoRecordByIndex_802E45E(void) {
    sub_802E45E_typed(R0, R1);
    return DONE;
}

/* ── battle_lookupRecordByIndex_802E490 ── */
/* Each battle record is 0x42 bytes long; the record table starts at byte_203CA80. */
#define BATTLE_RECORD_SIZE 0x42

/* Address of record number `index` in the battle record table. */
u8 *battle_recordAddress(u32 index) {
    return byte_203CA80 + index * BATTLE_RECORD_SIZE;
}

/* battle_lookupRecordByIndex_802E490(r0 = record index) -> r0 = record address */
Next battle_lookupRecordByIndex_802E490(void) {
    R0 = (u32)(uintptr_t)battle_recordAddress(R0);
    RETURN_TO_CALLER();
}

/* ── battle_resetAIAttackState ── */
/*
 * battle_resetAIAttackState: Resets a battle object's AI attack-related state: clears a sub-state byte, wipes
 * the charged-attack (PwrAtk) state, and clears AI flag 0x40000.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E4A0-0802E4B8
 * THUMB, bn6f asm03_0.s:18520). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_resetAIAttackState_typed) */
static Next L_battle_resetAIAttackState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r6 = R6, lr = LR;
    /* 0802E4A0: push {r6,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, lr);
    }
    /* 0802E4A2: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 0802E4A4: mov r0, #0 */
    r0 = 0;
    /* 0802E4A6: strb r0, [r1,#0x1e] */
    ST8(r1 + 0x1E, r0);
    /* 0802E4A8: bl battleObject_clearPwrAtkState_8012EA8 */
    {
        SYNC_SNAP(R5, R6) LR = (u32)0x802E4AC | 1u;
        CALL_LEAF(battleObject_clearPwrAtkState_8012EA8, 0x802E4AC);
        SYNC_CHECK(0x802E4AC, R5, R6);
        lr = LR;
        RET_ASSERT(0x802E4AC);
    }
    /* 0802E4AC: ldr r0, dword_802E4B4 // =0x40000 */
    r0 = 0x40000;
    /* 0802E4AE: bl ClearAIData_Unk_44_Flag */
    {
        R0 = r0;
        SYNC_SNAP(R5, R6) LR = (u32)0x802E4B2 | 1u;
        CALL_LEAF(ClearAIData_Unk_44_Flag, 0x802E4B2);
        SYNC_CHECK(0x802E4B2, R5, R6);
        lr = LR;
        RET_ASSERT(0x802E4B2);
    }
    /* 0802E4B2: pop {r6,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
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
static void battle_resetAIAttackState_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_resetAIAttackState);
    LR = return_address;
}

/*
 * battle_resetAIAttackState(r5 = battle_object) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_resetAIAttackState(void) {
    battle_resetAIAttackState_typed(R5);
    return DONE;
}

/* ── battle_getAllianceEntryStatus_802E4B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_battle_getAllianceEntryStatus_802E4B8(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

/* One alliance's entry in the record block at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u8 FirstStatusFlag;
    u8 pad_51[3];
    u8 SecondStatusFlag;
} AllianceEntry;

enum { ENTRY_STATUS_NO_FLAG = 1, ENTRY_STATUS_FIRST_FLAG = 9, ENTRY_STATUS_SECOND_FLAG = 0xD };

/* Returns the status code for a battle object's alliance entry. The first
 * status flag takes priority over the second. */
u32 allianceEntryStatus(BattleObject *battleObject) {
    u32 entryAddress =
        call_getEntryPtr_2036120_1D0_802E070_battle_getAllianceEntryStatus_802E4B8(battleObject->Alliance);
    /* the lookup yields a numeric address: locate that entry within the record block */
    const u8 *records = (const u8 *)&unk_2036120;
    const AllianceEntry *entry = (const AllianceEntry *)(records + (entryAddress - A_unk_2036120));

    if (entry->FirstStatusFlag != 0) {
        return ENTRY_STATUS_FIRST_FLAG;
    }
    if (entry->SecondStatusFlag != 0) {
        return ENTRY_STATUS_SECOND_FLAG;
    }
    return ENTRY_STATUS_NO_FLAG;
}

/* battle_getAllianceEntryStatus_802E4B8: r5 = battle object -> r0 = status.
 * The original pops r7 and lr back to their entry values, so restore both. */
Next battle_getAllianceEntryStatus_802E4B8(void) {
    u32 savedR7 = R7;
    u32 savedLR = LR;
    R0 = allianceEntryStatus(G(BattleObject, R5));
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickAITimerFlags_802E4E4 ── */
/* One-shot bits in the AI-data flag word read by GetAIData_Unk_44_Flag. */
#define AIDATA_FLAG_TIMER  0x02000000u /* literal "timer_2000000" in the disassembly */
#define AIDATA_FLAG_INVULN 0x20000000u /* drives the permanent-invulnerability branch */

enum {
    ENTRY_COUNTDOWN_FRAMES = 480,    /* loaded into the alliance entry's timer */
    PERMANENT_INVULN_FRAMES = 0xFFFF /* effectively unlimited invulnerability */
};

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
ClearAllianceStateResult clear_alliance_state(BattleObject *object);
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
u32 clear_ai_state_block(BattleObject *object);

/* Consume two one-shot AI-data flag bits on behalf of a battle object, applying each one to the entry
 * for the object's alliance (0x1D0-byte entries, table at 0x2036120): AIDATA_FLAG_TIMER: set the
 * entry's first marker byte, then reset the alliance state. AIDATA_FLAG_INVULN: set the entry's second
 * marker byte, reset the alliance state, start the entry's countdown, make the object invulnerable
 * indefinitely and clear its AI state block. Both bits are checked even if the first one already
 * fired. last_cleared_offset receives the offset reported by each alliance state reset, before any
 * later call. */
static void consume_ai_timer_flags(BattleObject *object, u32 *last_cleared_offset) {
    EntrySlotAddr slot = entry_slot_address(object->Alliance, (u8 *)&unk_2036120);
    /* the entry table has no typed global: the entry's address is a number */
    BattleAllianceEntry *entry = slot.sum;

    if (read_ai_data_flags(object).flags & AIDATA_FLAG_TIMER) {
        clear_ai_data_flags_ClearAIData_Unk_44_Flag(AIDATA_FLAG_TIMER, object);
        entry->unk_50 = 1;
        *last_cleared_offset = clear_alliance_state(object).last_entry_offset;
    }

    AIDataFlags ai_flags = read_ai_data_flags(object);

    if (ai_flags.flags & AIDATA_FLAG_INVULN) {
        clear_ai_data_flags_ClearAIData_Unk_44_Flag(AIDATA_FLAG_INVULN, object);
        entry->unk_54 = 1;
        ClearAllianceStateResult reset = clear_alliance_state(object);
        *last_cleared_offset = reset.last_entry_offset;
        entry->unk_30 = ENTRY_COUNTDOWN_FRAMES;
        set_invulnerable_time_object_setInvulnerableTime(object, PERMANENT_INVULN_FRAMES);
        clear_ai_state_block(object);
    }
}

void handle_ai_data_flag_triggers(BattleObject *object) {
    u32 last_cleared_offset;

    consume_ai_timer_flags(object, &last_cleared_offset);
}

Next battleObject_tickAITimerFlags_802E4E4(void) {
    consume_ai_timer_flags(G(BattleObject, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── zeroFill_802E544 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Size of the fixed work buffer at unk_20000A0 (0x71 + 0xFF bytes). */
enum { WORK_BUFFER_BYTES = 0x170 };

/* Clear the 0x170-byte work buffer at unk_20000A0.
 * Writes only guest memory, through ZeroFillByByte; no results are returned. */
void clear_work_buffer_20000A0(void) {
    call_ZeroFillByByte(unk_20000A0, WORK_BUFFER_BYTES);
}

/* zeroFill_802E544: no arguments, leaves r2 as ZeroFillByByte left it. */
Next zeroFill_802E544(void) {
    clear_work_buffer_20000A0();
    RETURN_TO_CALLER();
}

/* ── battle_getValidChipIdAtR7_802E558 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline void call_getEntryPtr_2036120_1D0_802E070_sub_802E558(u32 index) {
    entry_slot_address(index, (u8 *)&unk_2036120);
}

typedef struct {
    u32 r0, r2;
} call_sub_802E1B4_result;
/* register form: generated wrapper: sub_zeroIfAbove0x139_802E1B4 has no typed C interface yet */
static inline call_sub_802E1B4_result call_sub_802E1B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_zeroIfAbove0x139_802E1B4);
    return (call_sub_802E1B4_result){R0, R2};
}

/* battle_getValidChipIdAtR7_802E558: r0 = selector. Looks up the entry at r7 and returns 0, or the
 * non-zero result of sub_zeroIfAbove0x139_802E1B4 when the entry's word at +0x2C is not 0xFFFF
 * and that call succeeds. Returns r1 = 0x4C on the fall-through path, else 0.
 * The original restores r6 and r7 on return, so the adapter puts r7 back. */

/* register form: getEntryPtr_2036120_1D0_802E070 leaves its entry pointer in r7
 * rather than returning it as a C value, and the code below reads the entry's
 * fields through that pointer, so R7 is read right after the wrapper call. */
static Rec_probe_entry_entry *get_entry_pointer(u32 selector) {
    call_getEntryPtr_2036120_1D0_802E070_sub_802E558(selector);
    return G(Rec_probe_entry_entry, R7);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static EntryProbeResult probe_entry_inner(u32 selector, u32 entry_r7) {
    EntryProbeResult res;
    Rec_probe_entry_entry *entry = get_entry_pointer(selector);
    u32 word = entry->unk_2C;

    /* 0xFFFF marks an unused entry; otherwise ask sub_zeroIfAbove0x139_802E1B4 about it. */
    if (word != 0xFFFF) {
        call_sub_802E1B4_result check = call_sub_802E1B4(word);
        if (check.r0 != 0) {
            res.r0 = check.r0;
            res.r1 = 0;
            return res;
        }
    }

    /* Fall-through path: the original's byte load at +0x4C only sets flags
     * that are then discarded, so it is omitted. */
    res.r0 = 0;
    res.r1 = 0x4C;
    return res;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
EntryProbeResult probe_entry(u32 selector, u32 entry_r7) {
    u32 kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R7 = entry_r7;
    EntryProbeResult closed_result = probe_entry_inner(selector, entry_r7);
    R7 = kept_r7;
    return closed_result;
}

Next battle_getValidChipIdAtR7_802E558(void) {
    u32 caller_r7 = R7;
    EntryProbeResult res = probe_entry(R0, R7);
    R0 = res.r0;
    R1 = res.r1;
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battle_handAddChip ── */
/*
 * battle_handAddChip: Adds a chip (by ID) to one of the battle hand structures, failing if that hand already
 * holds 5 chips, and optionally records the chip ID in an event-flag block.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E588-0802E5FC
 * THUMB, bn6f asm03_0.s:18668). Contract: inputs r0 r1 r2 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_handAddChip_typed) */
static Next L_battle_handAddChip(void) {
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
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0802E588: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0802E58A: sub sp, sp, #0xc */
    SP = SP - 0xC;
    /* 0802E58C: str r0, [sp] */
    ST32(SP, r0);
    /* 0802E58E: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0802E590: str r2, [sp,#8] */
    ST32(SP + 8, r2);
    /* 0802E592: bl getBattleHandAddr_8010018 */
    {
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802E596 | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x802E596);
        SYNC_CHECK(0x802E596, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E596);
    }
    /* 0802E596: mov r7, r0 */
    r7 = r0;
    /* 0802E598: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802E59A: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802E59E | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802E59E);
        SYNC_CHECK(0x802E59E, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E59E);
    }
    /* 0802E59E: mov r6, r0 */
    r6 = r0;
    /* 0802E5A0: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 0802E5A2: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802E5A6 | 1u;
        CALL_LEAF(getChip8021DA8, 0x802E5A6);
        SYNC_CHECK(0x802E5A6, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802E5A6);
    }
    /* 0802E5A6: mov r4, r0 */
    r4 = r0;
    /* 0802E5A8: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802E5AA: cmp r0, #5 */
    if ((s32)r0 >= (s32)5) {
        goto L_0802E5CA;
    }
    /* 0802E5AC: bge loc_802E5CA */
    /* 0802E5AE: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 0802E5B0: add r0, #2 */
    r0 = r0 + 2;
    /* 0802E5B2: add r5, r7, r0 */
    r5 = r7 + r0;
    /* 0802E5B4: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 0802E5B6: strh r0, [r5] */
    ST16(r5, r0);
    /* 0802E5B8: ldrh r1, [r4,#0x1a] */
    r1 = LD16(r4 + 0x1A);
    /* 0802E5BA: strh r1, [r5,#0xc] */
    ST16(r5 + 0xC, r1);
    /* 0802E5BC: mov r0, #0 */
    r0 = 0;
    /* 0802E5BE: strh r0, [r5,#0x18] */
    ST16(r5 + 0x18, r0);
    /* 0802E5C0: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 0802E5C2: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802E5C4: add r0, #1 */
    r0 = r0 + 1;
    /* 0802E5C6: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 0802E5C8: b loc_802E5CE */
    goto L_0802E5CE;
L_0802E5CA:;
    /* 0802E5CA: mov r0, #0 */
    r0 = 0;
    /* 0802E5CC: b loc_802E5F4 */
    goto L_0802E5F4;
L_0802E5CE:;
    /* 0802E5CE: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802E5D0: ldr r1, [sp,#8] */
    r1 = LD32(SP + 8);
    /* 0802E5D2: bl battle_recordMoveHeadEntryToSlot_802E674 */
    {
        R0 = r0;
        R1 = r1;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4) LR = (u32)0x802E5D6 | 1u;
        CALL_LEAF(battle_recordMoveHeadEntryToSlot_802E674, 0x802E5D6);
        SYNC_CHECK(0x802E5D6, R4);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802E5D6);
    }
    /* 0802E5D6: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802E5D8: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802E5F2;
    }
    /* 0802E5DA: bne loc_802E5F2 */
    /* 0802E5DC: ldr r0, [sp,#8] */
    r0 = LD32(SP + 8);
    /* 0802E5DE: cmp r0, #0 */
    if (r0 != 0) {
        goto L_0802E5F2;
    }
    /* 0802E5E0: bne loc_802E5F2 */
    /* 0802E5E2: ldr r0, off_802E5F8 // =EVENT_2020 */
    r0 = EVENT_2020;
    /* 0802E5E4: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0802E5E6: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0802E5E8: mov r0, r0 */
    r0 = r0;
    /* 0802E5EA: bl SetEventFlag */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802E5EE | 1u;
        CALL_LEAF(SetEventFlag, 0x802E5EE);
        SYNC_CHECK(0x802E5EE, R2, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x802E5EE);
    }
    /* 0802E5EE: bl encryption_80070bc */
    {
        R4 = r4;
        SYNC_SNAP(R1, R2, R5, R6, R7) LR = (u32)0x802E5F2 | 1u;
        CALL_LEAF(encryption_80070bc, 0x802E5F2);
        SYNC_CHECK(0x802E5F2, R1, R2, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x802E5F2);
    }
L_0802E5F2:;
    /* 0802E5F2: mov r0, #1 */
    r0 = 1;
L_0802E5F4:;
    /* 0802E5F4: add sp, sp, #0xc */
    SP = SP + 0xC;
    /* 0802E5F6: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, and LR is kept as GUEST_CALL keeps it
 */
static void battle_handAddChip_typed(u32 hand_entry_index, u32 chip_id, u32 mode_flag) {
    R0 = hand_entry_index;
    R1 = chip_id;
    R2 = mode_flag;
    u32 return_address = LR;
    run(L_battle_handAddChip);
    LR = return_address;
}

/*
 * battle_handAddChip(r0 = hand_entry_index, r1 = chip_id, r2 = mode_flag) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_handAddChip(void) {
    battle_handAddChip_typed(R0, R1, R2);
    return DONE;
}

/* ── queueRecordHalfwordEntry ── */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
void record_move_head_entry_to_slot(u32 record_index, u32 slot);

enum {
    RECORD_HALFWORD_MAX = 5 /* a record holds at most this many queued halfwords */
};

/* One 0x1D0-byte record of the array at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 HalfwordCount; /* number of halfwords recorded so far */
    u8 pad_04[0x14];
    u16 Halfwords[RECORD_HALFWORD_MAX];
} HalfwordRecord;

/* Append `value` to the record's halfword list if there is room, then move the record's
 * head entry to slot `slot`. Returns false, changing nothing, when the list is full. */
bool queue_record_halfword_entry(u32 record_index, u32 value, u32 slot) {
    HalfwordRecord *record = (HalfwordRecord *)entry_slot_address(record_index, (u8 *)&unk_2036120).sum;
    u32 count = record->HalfwordCount;

    if (count >= RECORD_HALFWORD_MAX) {
        return false;
    }

    record->Halfwords[count] = value;
    record->HalfwordCount++;

    record_move_head_entry_to_slot(record_index, slot);
    return true;
}

Next queueRecordHalfwordEntry(void) {
    queue_record_halfword_entry(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_setEntryFieldAndAIDataFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_battle_setEntryFieldAndAIDataFlag(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_battle_setEntryFieldAndAIDataFlag(u32 flag) {
    story_flag_set(flag);
}

void encrypt_flagged_bytes(void);
/* generated wrapper: encryption_80070bc calls its typed function encrypt_flagged_bytes directly (C values, no guest registers) */
static inline void call_encryption_80070bc(void) {
    encrypt_flagged_bytes();
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_setEntryFieldAndAIDataFlag(u32 alliance) {
    return find_player_actor(alliance).actor;
}

AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIData_Unk_44_Flag calls its typed function set_ai_data_flags directly (C values, no guest registers) */
static inline void call_SetAIData_Unk_44_Flag_battle_setEntryFieldAndAIDataFlag(u32 flag_bits,
                                                                                BattleObject *battle_object) {
    set_ai_data_flags(flag_bits, battle_object);
}

enum {
    ENTRY_AI_DATA_FLAG = 0x10000 /* raised in the player's AI data once the entry's value is stored */
};

/* One 0x1D0-byte battle record of the array at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x34];
    u16 unk_34;
    u8 pad_36[0x19A];
} BattleEntryRecord;

/* Stores the low 16 bits of `field` in the entry's record. For entry 0 with a zero flag argument, it
 * also sets event flag EVENT_2020 + field and runs encryption. Then it sets the AI-data flag for the
 * player object of the entry. Always returns 1. */
u32 set_entry_field_and_ai_flag(u32 entry_index, u32 field, u32 flag_arg) {
    BattleEntryRecord *records = (BattleEntryRecord *)&unk_2036120;

    /* the address lookup yields the address of records[entry_index] */
    call_getEntryPtr_2036120_1D0_802E070_battle_setEntryFieldAndAIDataFlag(entry_index);
    records[entry_index].unk_34 = field;

    if (entry_index == 0 && flag_arg == 0) {
        call_SetEventFlag_battle_setEntryFieldAndAIDataFlag(EVENT_2020 + field);
        call_encryption_80070bc();
    }

    BattleObject *player = call_battle_findPlayer_battle_setEntryFieldAndAIDataFlag(entry_index);
    call_SetAIData_Unk_44_Flag_battle_setEntryFieldAndAIDataFlag(ENTRY_AI_DATA_FLAG, player);
    return 1;
}

/* Thin adapter: r0 = entry index, r1 = field, r2 = flag argument; returns 1 in r0.
 * The original pops r4-r7 on return, so the callees' changes to them are undone here. */
Next battle_setEntryFieldAndAIDataFlag(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = set_entry_field_and_ai_flag(R0, R1, R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_recordMoveHeadEntryToSlot_802E674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_recordAddress(u32 index);

void compact_halfword_array_skip_ffff(u16 *array, u32 count);

enum { RECORD_SLOT_COUNT = 3, RECORD_QUEUE_LENGTH = 30, RECORD_EMPTY_MARK = 0xFFFF };

/* One 0x42-byte move queue record, layout as this function uses it: numbered slots, then the queue (head first). */
typedef struct {
    u16 Slots[RECORD_SLOT_COUNT];
    u16 Queue[RECORD_QUEUE_LENGTH];
} MoveQueueRecord;

/* Move the head entry of a record's queue into a numbered slot (1-based) and free the head.
 * Slot 0 does nothing. Otherwise the head is copied to the slot, marked empty,
 * and the queue is compacted. */
void record_move_head_entry_to_slot(u32 record_index, u32 slot) {
    MoveQueueRecord *record;

    if (slot == 0) {
        return;
    }

    record = (MoveQueueRecord *)battle_recordAddress(record_index);

    /* Copy the head into the slot, then mark the head empty. */
    record->Slots[slot - 1] = record->Queue[0];
    record->Queue[0] = RECORD_EMPTY_MARK;

    /* Close the gap left by the freed head. */
    compact_halfword_array_skip_ffff(record->Queue, RECORD_QUEUE_LENGTH);
}

/* battle_recordMoveHeadEntryToSlot_802E674(r0 = record index, r1 = slot) */
Next battle_recordMoveHeadEntryToSlot_802E674(void) {
    record_move_head_entry_to_slot(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_getChipUseDelay_802E69C ── */
enum {
    USE_DELAY_TABLE_ENTRIES = 3, /* (threshold, delay) pairs before the fallback delay */
    SLOW_USE_DELAY_FACTOR = 2,   /* multiplier applied to the delay when the halfword at +0x3A is set */
};

/* Delay-table lookup. The table at word_802E6DC holds three (threshold, delay)
 * halfword pairs, 4 bytes apart. Returns the delay of the first entry whose
 * threshold is greater than key. If no entry matches, returns the fallback
 * delay stored after the third entry. */
static u32 lookup_scale_value(u32 key) {
    u32 entry = 0;
    while (entry < USE_DELAY_TABLE_ENTRIES && !((s32)key < word_802E6DC[entry].unk_00)) {
        entry++;
    }
    return word_802E6DC[entry].unk_02;
}

/* Computes the chip-use delay for the object.
 * Returns the busy byte at +0x50 unchanged when it is nonzero, 0 when the state
 * byte at +6 is 1, and otherwise the table delay, doubled if +0x3A is set and
 * then halved, rounding up, if +0x3C is set. */
u32 compute_scaled_value(Rec_commit_network_chip_entry *obj) {
    u8 busy = obj->unk_50;
    if (busy != 0) {
        return busy;
    }
    if (obj->unk_06 == 1) {
        return 0;
    }

    u32 delay = lookup_scale_value(obj->unk_28);
    if (obj->unk_3A != 0) {
        delay *= SLOW_USE_DELAY_FACTOR;
    }
    if (obj->unk_3C != 0) {
        delay = (delay + 1) >> 1;
    }
    return delay;
}

/* battle_getChipUseDelay_802E69C(r7 = object) -> r0 */
Next battle_getChipUseDelay_802E69C(void) {
    R0 = compute_scaled_value(G(Rec_commit_network_chip_entry, R7));
    RETURN_TO_CALLER();
}

/* ── battle_shuffleRecordHwordList_802E6EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_recordAddress(u32 index);
/* generated wrapper: battle_lookupRecordByIndex_802E490 calls its typed function battle_recordAddress directly (C values, no guest registers) */
static inline u32 call_battle_lookupRecordByIndex_802E490_sub_802E6EC(u32 index) {
    return (u32)(uintptr_t)battle_recordAddress(index);
}

u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value) {
    fill_halfwords_HalfwordFill(dest, halfword_count, fill_value);
}

void shuffle_hword_pair(u16 *base, u32 divisor, u32 count);
/* generated wrapper: ShuffleHwordList_PrimaryRNG calls its typed function shuffle_hword_pair directly (C values, no guest registers) */
static inline void call_ShuffleHwordList_PrimaryRNG(u16 *base, u32 divisor, u32 count) {
    shuffle_hword_pair(base, divisor, count);
}

#define HWORD_EMPTY 0xFFFF /* empty record slot, and the end marker of the list */

/* Gathers the live halfwords of record[index] (three fixed slots at +0/+2/+4, then a
 * list at +6 that ends at 0xFFFF), shuffles them, and writes them back in the same slots.
 * Returns the leftover count r3: 0 if nothing was live, otherwise -1 (the tail loop
 * always ends by counting below zero). */
u32 rebuild_record(u32 index) {
    /* register form: the scratch list lives in this stack frame and its guest address is
     * passed to the fill/shuffle routines, so SP is lowered around the calls. */
    SP -= 0x4C;
    u32 scratch = SP;

    u32 record = call_battle_lookupRecordByIndex_802E490_sub_802E6EC(index);
    call_HalfwordFill(scratch, 0x3C, HWORD_EMPTY);

    /* Gather the live entries into the scratch list. */
    u32 count = 0;
    for (u32 offset = 0; offset < 6; offset += 2) {
        u16 value = LD16(record + offset);
        if (value != HWORD_EMPTY) {
            ST16(scratch + count * 2, value);
            count++;
        }
    }
    for (u32 addr = record + 6; LD16(addr) != HWORD_EMPTY; addr += 2) {
        ST16(scratch + count * 2, LD16(addr));
        count++;
    }

    u32 left = count;

    if (count != 0) {
        /* The shuffle works in place on the scratch list; the record pointer is still
         * the one looked up above. */
        call_ShuffleHwordList_PrimaryRNG(G(u16, scratch), count, count);

        /* Write the shuffled values back into the fixed slots that were occupied. */
        u32 cursor = scratch;
        for (u32 offset = 0; offset < 6; offset += 2) {
            if (LD16(record + offset) != HWORD_EMPTY) {
                ST16(record + offset, LD16(cursor));
                cursor += 2;
                left--;
            }
        }

        /* Write the remaining values into the list tail. The loop exits when the
         * count goes below zero, which leaves the count at -1. */
        u32 dest = record + 6;
        while (true) {
            u16 value = LD16(cursor);
            left--;
            if ((s32)left < 0) {
                break;
            }
            ST16(dest, value);
            dest += 2;
            cursor += 2;
        }
    }

    SP += 0x4C;
    return left;
}

/* battle_shuffleRecordHwordList_802E6EC(r0 = record index) -> r3 (leftover count).
 * The original pops r6 on return, so r6 is left exactly as the caller set it and is not written. */
Next battle_shuffleRecordHwordList_802E6EC(void) {
    R3 = rebuild_record(R0);
    RETURN_TO_CALLER();
}

/* ── battle_tickRecordListShuffle_802E790 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u8 *r0;
} call_getEntryPtr_2036120_1D0_802E070_result_sub_802E790;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_sub_802E790 call_getEntryPtr_2036120_1D0_802E070_sub_802E790(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_sub_802E790){G(u8, R0)};
}

typedef struct {
    u32 r0, r1, r3;
} call_battle_isBattleOver_result_sub_802E790;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_sub_802E790 call_battle_isBattleOver_sub_802E790(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_sub_802E790){R0, R1, R3};
}

typedef struct {
    u32 r0, r1, r2;
} call_battle_networkInvert_result_sub_802E790;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_sub_802E790 call_battle_networkInvert_sub_802E790(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_sub_802E790){R0, R1, R2};
}

/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline void call_flags_clearBits_eStruct2035280_801BED6(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
}

/* register form: generated wrapper: flags_clearBits_20352C4_801BEC2 has no typed C interface yet */
static inline void call_flags_clearBits_20352C4_801BEC2(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_20352C4_801BEC2);
}

typedef struct {
    u32 r2, r3, r6, r7, r8, r9, r10, r11, r12;
} call_battle_hudDrawTextScript_result;
/* register form: generated wrapper: battle_hudDrawTextScript has no typed C interface yet */
static inline call_battle_hudDrawTextScript_result call_battle_hudDrawTextScript(void) {
    GUEST_CALL(battle_hudDrawTextScript);
    return (call_battle_hudDrawTextScript_result){R2, R3, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r6;
} call_sub_802E6EC_result;
/* register form: generated wrapper: battle_shuffleRecordHwordList_802E6EC has no typed C interface yet */
static inline call_sub_802E6EC_result call_sub_802E6EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_shuffleRecordHwordList_802E6EC);
    return (call_sub_802E6EC_result){R3, R6};
}

typedef struct {
    u32 r1, r2, r3, r10;
    bool c, v;
} call_PlaySoundEffect_result_sub_802E790;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_802E790 call_PlaySoundEffect_sub_802E790(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_802E790){R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline void call_eStruct2035280_SetRequestBits_801BECC_sub_802E790(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
}

typedef struct {
    u32 r2;
} call_flagSetBits_eStruct2035280_801BEB8_result;
/* register form: generated wrapper: flagSetBits_eStruct2035280_801BEB8 has no typed C interface yet */
static inline call_flagSetBits_eStruct2035280_801BEB8_result call_flagSetBits_eStruct2035280_801BEB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(flagSetBits_eStruct2035280_801BEB8);
    return (call_flagSetBits_eStruct2035280_801BEB8_result){R2};
}

/* Per-entry countdown state for the battle (battle_tickRecordListShuffle_802E790).
 * Entry fields used by this routine. */
#define oEntry_ArmedFlag   0x4C /* nonzero while the entry is armed */
#define oEntry_StartedFlag 0x4D /* set once the countdown has started */
#define oEntry_Countdown   0x4E /* counts down from 0x32 */

#define FLAG_BIT_80000 0x80000

/* BIOS Div (svc 6): returns the quotient in r0. The BIOS also leaves
 * r1 = remainder and r3 = |quotient|. r3 is left as the caller's output,
 * so this must be a real svc, not a plain C division. */
/* register form: BIOS call, operands go in r0/r1 and no typed wrapper exists */
static u32 bios_div(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

void update_entry_countdown(u32 slot) {
    u8 *entry = call_getEntryPtr_2036120_1D0_802E070_sub_802E790(slot).r0;

    if (call_battle_isBattleOver_sub_802E790().r0 != 0) {
        return;
    }
    if (entry[76] == 0) {
        return;
    }

    /* First time through: start the countdown and show the text. */
    if (entry[77] == 0) {
        if (call_battle_networkInvert_sub_802E790(slot).r0 == 0) {
            call_flags_clearBits_eStruct2035280_801BED6(FLAG_BIT_80000);
            call_flags_clearBits_20352C4_801BEC2(FLAG_BIT_80000);
        }
        if (call_battle_networkInvert_sub_802E790(slot).r0 == 0) {
            call_battle_hudDrawTextScript();
        }

        entry[78] = 0x32;
        entry[77] = 1;
    }

    /* Tick the countdown. */
    s32 remaining = (s32)entry[78] - 1;
    entry[78] = remaining;

    if (remaining < 0) {
        /* Countdown finished: set the request bits, then disarm. */
        if (call_battle_networkInvert_sub_802E790(slot).r0 == 0) {
            call_eStruct2035280_SetRequestBits_801BECC_sub_802E790(FLAG_BIT_80000);
            call_flagSetBits_eStruct2035280_801BEB8(FLAG_BIT_80000);
        }
        entry[76] = 0;
        return;
    }

    /* Still counting: every 10th frame (remainder 9) fire the periodic tick. */
    u32 ticks = (u32)remaining;
    bios_div(ticks, 10);
    if (ticks % 10 != 9) {
        return;
    }

    call_sub_802E6EC(slot);
    call_battle_networkInvert_result_sub_802E790 inv = call_battle_networkInvert_sub_802E790(slot);
    if (inv.r0 == 0) {
        call_PlaySoundEffect_sub_802E790(SOUND_CUR_MOVE_80, inv.r2);
    }
}

Next battle_tickRecordListShuffle_802E790(void) {
    update_entry_countdown(R0);
    RETURN_TO_CALLER();
}

/* ── battle_enter802E834WithR7Zero_802E82A ── */
/* register form: the original pushes {r4-r7,lr} and branches into loc_802E834,
 * which works on that stack frame and pops it. The frame must be on the guest
 * stack, and r0, r1, r4, r5 and r6 pass through to the loop unchanged.
 * The body of loc_802E834 was not provided, so its behaviour is left entirely to it. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void run_loop_from_zero(u32 entry_r0, u32 entry_r1, u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R0 = entry_r0;
    R1 = entry_r1;
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    u32 return_address = LR;

    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, return_address);

    R7 = 0;                  /* starting value for the loop at loc_802E834 */
    GUEST_CALL(loc_802E834); /* leaves r0, r2, r6, r7 and releases the frame */

    LR = return_address;
}

/* battle_enter802E834WithR7Zero_802E82A(r0, r1, r4, r5, r6, r7) -> r0, r2, r6, r7 (all left by loc_802E834) */
Next battle_enter802E834WithR7Zero_802E82A(void) {
    run_loop_from_zero(R0, R1, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── getRemainingChipCount ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2;
} call_getChip8021DA8_result_getRemainingChipCount;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_getRemainingChipCount call_getChip8021DA8_getRemainingChipCount(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_getRemainingChipCount){R0, R2};
}

typedef struct {
    u32 r0;
} call_getEntryPtr_2036120_1D0_802E070_result_getRemainingChipCount;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_getRemainingChipCount
call_getEntryPtr_2036120_1D0_802E070_getRemainingChipCount(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_getRemainingChipCount){R0};
}

/* Result of the shared body: the value left in r0 and the count left in r2. */

/* Shared body of getRemainingChipCount and loc_802E834.
 * entry_index:      slot whose chip-count table is read (r0 on entry).
 * chip_index:       which chip to count (r1 on entry).
 * commit_increment: write the bumped count back to the table (r7 != 0).
 * Returns remaining = 0xFF when the count has already reached the chip's limit. */
ChipCountResult_getRemainingChipCount count_remaining_chips(u32 entry_index, u32 chip_index, bool commit_increment) {
    ChipCountResult_getRemainingChipCount result;
    u32 chip_data = call_getChip8021DA8_getRemainingChipCount(chip_index).r0;
    u32 table = call_getEntryPtr_2036120_1D0_802E070_getRemainingChipCount(entry_index).r0 + 0x60;
    u8 *count_addr = G(u8, table + chip_index);
    u32 count = *count_addr;
    u32 limit = LD8(chip_data + 0x1E); /* max count for this chip */

    result.count = count;
    if ((s32)count >= (s32)limit) {
        /* Already at the limit: nothing left to take. */
        result.remaining = 0xFF;
        return result;
    }

    count += 1;
    result.count = count;
    if (commit_increment) {
        *count_addr = count;
    }
    result.remaining = limit - count;
    return result;
}

/* getRemainingChipCount head: the count is always committed. */
Next getRemainingChipCount(void) {
    ChipCountResult_getRemainingChipCount res = count_remaining_chips(R0, R1, true);
    R0 = res.remaining;
    R2 = res.count;
    RETURN_TO_CALLER();
}

/* Entry at loc_802E834: the caller's r7 selects whether the count is committed. */
Next loc_802E834(void) {
    ChipCountResult_getRemainingChipCount res = count_remaining_chips(R0, R1, R7 != 0);
    R0 = res.remaining;
    R2 = res.count;
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── getEntry2036120Byte4C_802E860 ── */
/*
 * getEntry2036120Byte4C_802E860: Proposed name: battle_getEntryField4c_802E860. Returns the byte at offset 0x4C of a battle
 * record looked up by index
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E860-0802E86C
 * THUMB, bn6f asm03_0.s:19090). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E860_typed) */
static Next L_getEntry2036120Byte4C_802E860(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802E860: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E862: bl getEntryPtr_2036120_1D0_802E070 */
    {
        LR = (u32)0x802E866 | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802E866);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E866);
    }
    /* 0802E866: mov r1, #0x4c */
    r1 = 0x4C;
    /* 0802E868: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0802E86A: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802E860_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_getEntry2036120Byte4C_802E860);
    LR = return_address;
}

/*
 * getEntry2036120Byte4C_802E860(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getEntry2036120Byte4C_802E860(void) {
    sub_802E860_typed(R0);
    return DONE;
}

/* ── battle_checkBgParamsUnset_802E86C ── */
/*
 * battle_checkBgParamsUnset_802E86C: Proposed name: battle_checkBgParamsUnset_802E86C. Returns 0 when the two
 * background parameters from bg_getParam0 and bg_getParam1 and the value from sub_802E454 are all 0xFFFF.
 * Otherwise it returns 1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E86C-0802E896
 * THUMB, bn6f asm03_0.s:19101). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_checkBgParamsUnset_802E86C_typed) */
static Next L_battle_checkBgParamsUnset_802E86C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR;
    /* 0802E86C: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0802E86E: ldr r5, dword_802E948 // =0xffff */
    r5 = 0xFFFF;
    /* 0802E870: mov r4, r0 */
    r4 = r0;
    /* 0802E872: bl bg_getParam0 */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x802E876 | 1u;
        CALL_LEAF(bg_getParam0, 0x802E876);
        SYNC_CHECK(0x802E876, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E876);
    }
    /* 0802E876: cmp r0, r5 */
    if (r0 != r5) {
        goto L_0802E892;
    }
    /* 0802E878: bne loc_802E892 */
    /* 0802E87A: mov r0, r4 */
    r0 = r4;
    /* 0802E87C: bl bg_getParam1 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x802E880 | 1u;
        CALL_LEAF(bg_getParam1, 0x802E880);
        SYNC_CHECK(0x802E880, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E880);
    }
    /* 0802E880: cmp r0, r5 */
    if (r0 != r5) {
        goto L_0802E892;
    }
    /* 0802E882: bne loc_802E892 */
    /* 0802E884: mov r0, r4 */
    r0 = r4;
    /* 0802E886: bl battle_readRecordHalfword4_802E454 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x802E88A | 1u;
        CALL_LEAF(battle_readRecordHalfword4_802E454, 0x802E88A);
        SYNC_CHECK(0x802E88A, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E88A);
    }
    /* 0802E88A: cmp r0, r5 */
    if (r0 != r5) {
        goto L_0802E892;
    }
    /* 0802E88C: bne loc_802E892 */
    /* 0802E88E: mov r0, #0 */
    r0 = 0;
    /* 0802E890: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
L_0802E892:;
    /* 0802E892: mov r0, #1 */
    r0 = 1;
    /* 0802E894: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_checkBgParamsUnset_802E86C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_checkBgParamsUnset_802E86C);
    LR = return_address;
}

/*
 * battle_checkBgParamsUnset_802E86C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_checkBgParamsUnset_802E86C(void) {
    battle_checkBgParamsUnset_802E86C_typed(R0);
    return DONE;
}

/* ── zeroFill2000370_802E896 ── */
/*
 * zeroFill2000370_802E896: Proposed name: battle_zeroFillWorkBuffer_802E896. Clears a 0x170-byte work buffer at unk_2000370
 * to zero
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E896-0802E8A4
 * THUMB, bn6f asm03_0.s:19126). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E896_typed) */
static Next L_zeroFill2000370_802E896(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0802E896: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802E898: ldr r0, off_802E950 // =unk_2000370 */
    r0 = A_unk_2000370;
    /* 0802E89A: mov r1, #0x71 */
    r1 = 0x71;
    /* 0802E89C: add r1, #0xff */
    r1 = r1 + 0xFF;
    /* 0802E89E: bl ZeroFillByByte // (mut_mem: *mut (), num_bytes: usize) -> () */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x802E8A2 | 1u;
        CALL_LEAF(ZeroFillByByte, 0x802E8A2);
        lr = LR;
        RET_ASSERT(0x802E8A2);
    }
    /* 0802E8A2: pop {pc} */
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
static void sub_802E896_typed(void) {
    u32 return_address = LR;
    run(L_zeroFill2000370_802E896);
    LR = return_address;
}

/*
 * zeroFill2000370_802E896() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next zeroFill2000370_802E896(void) {
    sub_802E896_typed();
    return DONE;
}

/* ── pickHighestWeightRandomTiebreak ── */
/*
 * pickHighestWeightRandomTiebreak: Scans a 0x170-byte weight table within one record and returns the offset of
 * the highest-weight entry, breaking ties randomly via the secondary RNG.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E8A4-0802E8DE
 * THUMB, bn6f asm03_0.s:19140). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pickHighestWeightRandomTiebreak_typed) */
static Next L_pickHighestWeightRandomTiebreak(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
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
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0802E8A4: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0802E8A6: ldr r2, off_802E954 // =0x170 */
    r2 = 0x170;
    /* 0802E8A8: mul r2, r0 */
    r2 = r2 * r0;
    /* 0802E8AA: ldr r0, off_802E958 // =unk_203A0A0 */
    r0 = A_unk_203A0A0;
    /* 0802E8AC: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0802E8AE: ldr r6, dword_802E948 // =0xffff */
    r6 = 0xFFFF;
    /* 0802E8B0: mov r7, #0 */
    r7 = 0;
    /* 0802E8B2: mov r2, #0 */
    r2 = 0;
L_0802E8B4:;
    /* 0802E8B4: ldrb r1, [r0,r2] */
    r1 = LD8(r0 + r2);
    /* 0802E8B6: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_0802E8D2;
    }
    /* 0802E8B8: beq loc_802E8D2 */
    /* 0802E8BA: cmp r1, r7 */
    nz = SUBS(r1, r7);
    /* 0802E8BC: blt loc_802E8D2 */
    if (COND_LT) {
        goto L_0802E8D2;
    }
    /* 0802E8BE: bgt loc_802E8CE */
    if (COND_GT) {
        goto L_0802E8CE;
    }
    /* 0802E8C0: push {r0-r2} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
    }
    /* 0802E8C2: bl GetRNGSecondary // () -> void */
    {
        R7 = r7;
        SYNC_SNAP(R6) LR = (u32)0x802E8C6 | 1u;
        CALL_LEAF(GetRNGSecondary, 0x802E8C6);
        SYNC_CHECK(0x802E8C6, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E8C6);
    }
    /* 0802E8C6: lsr r3, r0, #0x1c */
    {
        u32 t = (r0 >> 28);
        c = ((r0 >> 27) & 1);
        r3 = t;
    }
    /* 0802E8C8: lsr r0, r3 */
    r0 = LSR_REG_C(r0, (r3 & 0xFF));
    /* 0802E8CA: pop {r0-r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        SP = a + 12;
    }
    /* 0802E8CC: bcc loc_802E8D2 */
    if (COND_CC) {
        goto L_0802E8D2;
    }
L_0802E8CE:;
    /* 0802E8CE: mov r6, r2 */
    r6 = r2;
    /* 0802E8D0: mov r7, r1 */
    r7 = r1;
L_0802E8D2:;
    /* 0802E8D2: add r2, #1 */
    r2 = r2 + 1;
    /* 0802E8D4: ldr r3, off_802E954 // =0x170 */
    r3 = 0x170;
    /* 0802E8D6: cmp r2, r3 */
    if ((s32)r2 < (s32)r3) {
        goto L_0802E8B4;
    }
    /* 0802E8D8: blt loc_802E8B4 */
    /* 0802E8DA: mov r0, r6 */
    r0 = r6;
    /* 0802E8DC: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void pickHighestWeightRandomTiebreak_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_pickHighestWeightRandomTiebreak);
    LR = return_address;
}

/*
 * pickHighestWeightRandomTiebreak(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next pickHighestWeightRandomTiebreak(void) {
    pickHighestWeightRandomTiebreak_typed(R0);
    return DONE;
}

/* ── battle_countRecordUsedEntries_802E8DE ── */
/*
 * battle_countRecordUsedEntries_802E8DE: Proposed name: battle_countFilledTableEntries_802E8DE. Counts how many of the 33 halfword
 * entries in a table from sub_802E490 are not 0xFFFF and returns that count.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802E8DE-0802E8FE
 * THUMB, bn6f asm03_0.s:19177). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E8DE_typed) */
static Next L_battle_countRecordUsedEntries_802E8DE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
    /* 0802E8DE: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0802E8E0: mov r4, #0 */
    r4 = 0;
    /* 0802E8E2: mov r5, #0 */
    r5 = 0;
    /* 0802E8E4: bl battle_lookupRecordByIndex_802E490 */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x802E8E8 | 1u;
        CALL_LEAF(battle_lookupRecordByIndex_802E490, 0x802E8E8);
        SYNC_CHECK(0x802E8E8, R2, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E8E8);
    }
    /* 0802E8E8: ldr r2, dword_802E948 // =0xffff */
    r2 = 0xFFFF;
L_0802E8EA:;
    /* 0802E8EA: ldrh r1, [r0] */
    r1 = LD16(r0);
    /* 0802E8EC: cmp r1, r2 */
    if (r1 == r2) {
        goto L_0802E8F2;
    }
    /* 0802E8EE: beq loc_802E8F2 */
    /* 0802E8F0: add r4, #1 */
    r4 = r4 + 1;
L_0802E8F2:;
    /* 0802E8F2: add r0, #2 */
    r0 = r0 + 2;
    /* 0802E8F4: add r5, #1 */
    r5 = r5 + 1;
    /* 0802E8F6: cmp r5, #0x21 */
    if ((s32)r5 < (s32)0x21) {
        goto L_0802E8EA;
    }
    /* 0802E8F8: blt loc_802E8EA */
    /* 0802E8FA: mov r0, r4 */
    r0 = r4;
    /* 0802E8FC: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802E8DE_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_countRecordUsedEntries_802E8DE);
    LR = return_address;
}

/*
 * battle_countRecordUsedEntries_802E8DE(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_countRecordUsedEntries_802E8DE(void) {
    sub_802E8DE_typed(R0);
    return DONE;
}

/* ── object_scanRowForPanelMask ── */
/*
 * object_scanRowForPanelMask: Starting at (r0,r1), walks one row of the 6x3 battle grid in the direction
 * returned by object_getAllianceDirection for the caller, returning 1 if a panel whose status word ANDed with a
 * table mask (selected by r2) is non-zero is encountered, else 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E8FE-0802E95C THUMB, bn6f asm03_0.s:19202). Contract: inputs r0 r1 r2 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_scanRowForPanelMask_typed) */
static Next L_object_scanRowForPanelMask(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0802E8FE: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0802E900: mov r6, r0 */
    r6 = r0;
    /* 0802E902: mov r7, r1 */
    r7 = r1;
    /* 0802E904: mov r5, r2 */
    r5 = r2;
    /* 0802E906: mov r0, r2 */
    r0 = r2;
    /* 0802E908: bl object_getAllianceDirection */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R6, R7) LR = (u32)0x802E90C | 1u;
        CALL_LEAF(object_getAllianceDirection, 0x802E90C);
        SYNC_CHECK(0x802E90C, R1, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E90C);
    }
    /* 0802E90C: mov r4, r0 */
    r4 = r0;
L_0802E90E:;
    /* 0802E90E: add r6, r6, r4 */
    r6 = r6 + r4;
    /* 0802E910: mov r0, r6 */
    r0 = r6;
    /* 0802E912: mov r1, r7 */
    r1 = r7;
    /* 0802E914: bl object_isValidPanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802E918 | 1u;
        CALL_LEAF(object_isValidPanel, 0x802E918);
        SYNC_CHECK(0x802E918, R2, R4, R5, R6, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x802E918);
    }
    /* 0802E918: beq loc_802E92E */
    if (COND_EQ) {
        goto L_0802E92E;
    }
    /* 0802E91A: mov r0, r6 */
    r0 = r6;
    /* 0802E91C: mov r1, r7 */
    r1 = r7;
    /* 0802E91E: bl object_getPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802E922 | 1u;
        CALL_LEAF(object_getPanelParameters, 0x802E922);
        SYNC_CHECK(0x802E922, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E922);
    }
    /* 0802E922: lsl r1, r5, #2 */
    r1 = (r5 << 2);
    /* 0802E924: ldr r2, off_802E938 // =off_802E93C */
    r2 = A_off_802E93C;
    /* 0802E926: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 0802E928: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0802E932;
    }
    /* 0802E92A: bne loc_802E932 */
    /* 0802E92C: b loc_802E90E */
    goto L_0802E90E;
L_0802E92E:;
    /* 0802E92E: mov r0, #0 */
    r0 = 0;
    /* 0802E930: pop {r4-r7,pc} */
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
L_0802E932:;
    /* 0802E932: mov r0, #1 */
    r0 = 1;
    /* 0802E934: pop {r4-r7,pc} */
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
 * r1, r2, and LR is kept as GUEST_CALL keeps it
 */
static void object_scanRowForPanelMask_typed(u32 start_column_based, u32 row, u32 alliance_id_flag) {
    R0 = start_column_based;
    R1 = row;
    R2 = alliance_id_flag;
    u32 return_address = LR;
    run(L_object_scanRowForPanelMask);
    LR = return_address;
}

/*
 * object_scanRowForPanelMask(r0 = start_column_based, r1 = row, r2 = alliance_id_flag) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next object_scanRowForPanelMask(void) {
    object_scanRowForPanelMask_typed(R0, R1, R2);
    return DONE;
}

/* ── battle_dispatchByNaviStat29_802E95C ── */
/*
 * battle_dispatchByNaviStat29_802E95C: Proposed name: battle_applyNaviStatsAndCounterDelta_802E95C. Applies the stat-table effects for
 * a battle object's alliance and action, sets a halfword stat at offset 8, then adds or subtracts a capped
 * counter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802E95C-0802EB5C THUMB, bn6f asm03_0.s:19254). Contract: inputs r0 r2 r3 r5 r8 r9 r10 r11 r12 lr; outputs
 * -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802E95C_typed) */
static Next L_battle_dispatchByNaviStat29_802E95C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0802E95C: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0802E95E: mov r7, r0 */
    r7 = r0;
    /* 0802E960: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802E962: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802E966 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802E966);
        SYNC_CHECK(0x802E966, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E966);
    }
    /* 0802E966: mov r4, r0 */
    r4 = r0;
    /* 0802E968: ldr r6, [r5,#0x58] */
    r6 = LD32(r5 + 0x58);
    /* 0802E96A: add r6, #0xa0 */
    r6 = ADDS(r6, 0xA0);
    /* 0802E96C: bl battle_testFlag0x40_800A8F8 */
    {
        R4 = r4;
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x802E970 | 1u;
        CALL_LEAF(battle_testFlag0x40_800A8F8, 0x802E970);
        SYNC_CHECK(0x802E970, R2, R5, R6, R7);
        r0 = R0;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x802E970);
    }
    /* 0802E970: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802E978;
    }
    /* 0802E972: bne loc_802E978 */
    /* 0802E974: ldr r1, off_802E9D4 // =off_802E9D8 */
    r1 = A_off_802E9D8;
    /* 0802E976: b loc_802E97A */
    goto L_0802E97A;
L_0802E978:;
    /* 0802E978: ldr r1, off_802EA04 // =off_802EA08 */
    r1 = A_off_802EA08;
L_0802E97A:;
    /* 0802E97A: lsl r0, r7, #2 */
    r0 = (r7 << 2);
    /* 0802E97C: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0802E97E: lsl r0, r4, #2 */
    {
        u32 t = (r4 << 2);
        c = ((r4 >> 30) & 1);
        r0 = t;
    }
    nz = r0;
    /* 0802E980: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0802E982: mov lr, pc */
    lr = 0x802E986;
    /* 0802E984: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R6 = r6;
        R7 = r7;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r6 = R6;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x802E986, 0)) {
            RET_MISMATCH(0x802E986);
        }
    }
    /* 0802E986: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0802E988: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0802E98A: mov r1, #0x3c */
    r1 = 0x3C;
    /* 0802E98C: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802E990 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802E990);
        SYNC_CHECK(0x802E990, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802E990);
    }
    /* 0802E990: ldr r2, off_802E9E4 // =off_802E9E8 */
    r2 = A_off_802E9E8;
    /* 0802E992: lsl r1, r7, #2 */
    r1 = (r7 << 2);
    /* 0802E994: ldr r2, [r1,r2] */
    r2 = LD32(r1 + r2);
    /* 0802E996: add r1, r4, r4 */
    r1 = r4 + r4;
    /* 0802E998: ldrh r1, [r2,r1] */
    r1 = LD16(r2 + r1);
    /* 0802E99A: pop {r2} */
    {
        u32 a = SP;
        r2 = LD32(a);
        SP = a + 4;
    }
    /* 0802E99C: cmp r2, #2 */
    nz = SUBS(r2, 2);
    /* 0802E99E: bne loc_802E9A8 */
    if (COND_NE) {
        goto L_0802E9A8;
    }
    /* 0802E9A0: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802E9AA;
    }
    /* 0802E9A2: beq loc_802E9AA */
    /* 0802E9A4: mov r1, #0xa */
    r1 = 0xA;
    /* 0802E9A6: b loc_802E9AA */
    goto L_0802E9AA;
L_0802E9A8:;
    /* 0802E9A8: lsl r1, r0 */
    r1 = LSL_REG(r1, (r0 & 0xFF));
L_0802E9AA:;
    /* 0802E9AA: strh r1, [r6,#8] */
    ST16(r6 + 8, r1);
    /* 0802E9AC: ldr r2, off_802E9F4 // =off_802E9F8 */
    r2 = A_off_802E9F8;
    /* 0802E9AE: lsl r1, r7, #2 */
    r1 = (r7 << 2);
    /* 0802E9B0: ldr r2, [r1,r2] */
    r2 = LD32(r1 + r2);
    /* 0802E9B2: ldrb r1, [r2,r4] */
    r1 = LD8(r2 + r4);
    /* 0802E9B4: mov r0, #0x80 */
    r0 = 0x80;
    /* 0802E9B6: tst r1, r0 */
    if ((r1 & r0) != 0) {
        goto L_0802E9C4;
    }
    /* 0802E9B8: bne loc_802E9C4 */
    /* 0802E9BA: lsl r1, r1, #8 */
    r1 = (r1 << 8);
    /* 0802E9BC: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802E9BE: bl battle_addCappedCounter */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802E9C2 | 1u;
        CALL_LEAF(battle_addCappedCounter, 0x802E9C2);
        SYNC_CHECK(0x802E9C2, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x802E9C2);
    }
    /* 0802E9C2: b loc_802E9D0 */
    goto L_0802E9D0;
L_0802E9C4:;
    /* 0802E9C4: mov r0, #0x7f */
    r0 = 0x7F;
    /* 0802E9C6: and r1, r0 */
    r1 = r1 & r0;
    /* 0802E9C8: lsl r1, r1, #8 */
    r1 = (r1 << 8);
    /* 0802E9CA: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802E9CC: bl battle_subCappedCounter */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802E9D0 | 1u;
        CALL_LEAF(battle_subCappedCounter, 0x802E9D0);
        SYNC_CHECK(0x802E9D0, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x802E9D0);
    }
L_0802E9D0:;
    /* 0802E9D0: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0802E9D2: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r2, r3, r5, r8, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802E95C_typed(u32 a0, u32 a2, u32 a3, u32 a5, u32 a8, u32 a9, u32 a11, u32 a12) {
    R0 = a0;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battle_dispatchByNaviStat29_802E95C);
    LR = return_address;
}

/*
 * battle_dispatchByNaviStat29_802E95C(r0 = a0, r2 = a2, r3 = a3, r5 = a5, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> nothing. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_dispatchByNaviStat29_802E95C(void) {
    sub_802E95C_typed(R0, R2, R3, R5, R8, R9, R11, R12);
    return DONE;
}

/* ── battle_returnZero_802EB5C ── */
/*
 * battle_returnZero_802EB5C: Proposed name: battle_noOpReturnZero_802EB5C. A do-nothing handler that returns 0, used as a
 * placeholder entry in action dispatch tables.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EB5C-0802EB60
 * THUMB, bn6f asm03_0.s:19418). Contract: inputs lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EB5C_typed) */
static Next L_battle_returnZero_802EB5C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, lr = LR, nz = cpu.nz;
L_0802EB5C:;
    /* 0802EB5C: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 0802EB5E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_802EB5C_typed(void) {
    u32 return_address = LR;
    run(L_battle_returnZero_802EB5C);
    LR = return_address;
    return R0;
}

/*
 * battle_returnZero_802EB5C() -> r0. The other results its contract lists (nz) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_returnZero_802EB5C(void) {
    R0 = sub_802EB5C_typed();
    return DONE;
}

/* ── battle_initAttack11_802EB60 ── */
/*
 * battle_initAttack11_802EB60: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EB60-0802EB80
 * THUMB, bn6f asm03_0.s:19426). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EB60_typed) */
static Next L_battle_initAttack11_802EB60(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r6 = R6, lr = LR, nz = cpu.nz;
L_0802EB60:;
    /* 0802EB60: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EB62: mov r0, #0 */
    r0 = 0;
    /* 0802EB64: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802EB66: mov r0, #0 */
    r0 = 0;
    /* 0802EB68: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802EB6A: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802EB6C: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802EB6E: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802EB70: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802EB72: mov r0, #0 */
    r0 = 0;
    /* 0802EB74: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802EB76: mov r0, #0x11 */
    r0 = 0x11;
    /* 0802EB78: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EB7C | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802EB7C, R6);
        lr = LR;
        RET_ASSERT(0x802EB7C);
    }
    /* 0802EB7C: mov r0, #2 */
    r0 = 2;
    nz = r0;
    /* 0802EB7E: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_802EB60_typed(u32 a5, u32 a6) {
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_initAttack11_802EB60);
    LR = return_address;
    return R0;
}

/*
 * battle_initAttack11_802EB60(r5 = a5, r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_initAttack11_802EB60(void) {
    R0 = sub_802EB60_typed(R5, R6);
    return DONE;
}

/* ── object_initAttackState ── */
/*
 * object_initAttackState: Initializes a battle object's attack/state struct (state 0, counter 3, timer 0x23C)
 * and queues attack 0x2B via object_setAttack0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EB80-0802EBA8
 * THUMB, bn6f asm03_0.s:19448). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_initAttackState_typed) */
static Next L_object_initAttackState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r6 = R6, lr = LR, nz = cpu.nz;
L_0802EB80:;
    /* 0802EB80: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EB82: mov r0, #0 */
    r0 = 0;
    /* 0802EB84: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802EB86: mov r0, #3 */
    r0 = 3;
    /* 0802EB88: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802EB8A: mov r0, #0 */
    r0 = 0;
    /* 0802EB8C: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802EB8E: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802EB90: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802EB92: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802EB94: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802EB96: ldr r0, off_802EBA4 // =0x23c */
    r0 = 0x23C;
    /* 0802EB98: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802EB9A: mov r0, #0x2b */
    r0 = 0x2B;
    /* 0802EB9C: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EBA0 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802EBA0, R6);
        lr = LR;
        RET_ASSERT(0x802EBA0);
    }
    /* 0802EBA0: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0802EBA2: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_initAttackState_typed(u32 a5, u32 object_struct_pointer) {
    R5 = a5;
    R6 = object_struct_pointer;
    u32 return_address = LR;
    run(L_object_initAttackState);
    LR = return_address;
    return R0;
}

/*
 * object_initAttackState(r5 = a5, r6 = object_struct_pointer) -> r0. The other results its contract lists (nz c
 * v r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_initAttackState(void) {
    R0 = object_initAttackState_typed(R5, R6);
    return DONE;
}

/* ── battle_initAttack2B ── */
/*
 * battle_initAttack2B: Resets an entity's attack-state fields and queues attack 0x2B via object_setAttack0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EBA8-0802EBD0
 * THUMB, bn6f asm03_0.s:19476). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initAttack2B_typed) */
static Next L_battle_initAttack2B(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r6 = R6, lr = LR, nz = cpu.nz;
L_0802EBA8:;
    /* 0802EBA8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EBAA: mov r0, #0 */
    r0 = 0;
    /* 0802EBAC: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802EBAE: mov r0, #3 */
    r0 = 3;
    /* 0802EBB0: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802EBB2: mov r0, #0 */
    r0 = 0;
    /* 0802EBB4: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802EBB6: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802EBB8: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802EBBA: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802EBBC: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802EBBE: ldr r0, off_802EBCC // =0x13c */
    r0 = 0x13C;
    /* 0802EBC0: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802EBC2: mov r0, #0x2b */
    r0 = 0x2B;
    /* 0802EBC4: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EBC8 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802EBC8, R6);
        lr = LR;
        RET_ASSERT(0x802EBC8);
    }
    /* 0802EBC8: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0802EBCA: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initAttack2B_typed(u32 a5, u32 battle_entity_attack) {
    R5 = a5;
    R6 = battle_entity_attack;
    u32 return_address = LR;
    run(L_battle_initAttack2B);
    LR = return_address;
    return R0;
}

/*
 * battle_initAttack2B(r5 = a5, r6 = battle_entity_attack) -> r0. The other results its contract lists (nz c v
 * r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initAttack2B(void) {
    R0 = battle_initAttack2B_typed(R5, R6);
    return DONE;
}

/* ── battle_setNaviStatAndStartChargeShot_802EBD0 ── */
/*
 * battle_setNaviStatAndStartChargeShot_802EBD0: Proposed name: battle_setNaviStatAndStartChargeShot_802EBD0.
 * Writes one Navi stats byte for the object's alliance through SetBattleNaviStatsByte_AllianceFromBattleObject,
 * then sets up the charge shot through battle_chargeShotSetup.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EBD0-0802EBE4
 * THUMB, bn6f asm03_0.s:19502). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setNaviStatAndStartChargeShot_802EBD0_typed) */
static Next L_battle_setNaviStatAndStartChargeShot_802EBD0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r1 = R1, r2 = R2, r5 = R5, r6 = R6, lr = LR;
    /* 0802EBD0: push {r6,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, lr);
    }
    /* 0802EBD2: mov r1, #2 */
    r1 = 2;
    /* 0802EBD4: mov r2, #4 */
    r2 = 4;
    /* 0802EBD6: bl SetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R6) LR = (u32)0x802EBDA | 1u;
        CALL_LEAF(SetBattleNaviStatsByte_AllianceFromBattleObject, 0x802EBDA);
        SYNC_CHECK(0x802EBDA, R5, R6);
        lr = LR;
        RET_ASSERT(0x802EBDA);
    }
    /* 0802EBDA: ldr r6, [r5,#0x58] */
    r6 = LD32(r5 + 0x58);
    /* 0802EBDC: add r6, #0xa0 */
    r6 = r6 + 0xA0;
    /* 0802EBDE: bl battle_chargeShotSetup */
    {
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x802EBE2 | 1u;
        CALL_LEAF(battle_chargeShotSetup, 0x802EBE2);
        SYNC_CHECK(0x802EBE2, R5);
        lr = LR;
        RET_ASSERT(0x802EBE2);
    }
    /* 0802EBE2: pop {r6,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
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
static void battle_setNaviStatAndStartChargeShot_802EBD0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_setNaviStatAndStartChargeShot_802EBD0);
    LR = return_address;
}

/*
 * battle_setNaviStatAndStartChargeShot_802EBD0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_setNaviStatAndStartChargeShot_802EBD0(void) {
    battle_setNaviStatAndStartChargeShot_802EBD0_typed(R5);
    return DONE;
}

/* ── battle_copyNaviStatsByteToObject ── */
/*
 * battle_copyNaviStatsByteToObject: Copies one NaviStats byte (offset 2) from the 203CB10 record into the navi
 * stats record of the battle object at [r5+0x16], then calls a follow-up routine with [r5+0x58]+0xA0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EBE4-0802EC00
 * THUMB, bn6f asm03_0.s:19519). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_copyNaviStatsByteToObject_typed) */
static Next L_battle_copyNaviStatsByteToObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r6 = R6, lr = LR;
    /* 0802EBE4: push {r6,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, lr);
    }
    /* 0802EBE6: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EBE8: mov r1, #2 */
    r1 = 2;
    /* 0802EBEA: bl GetBattleNaviStats203CB10Byte */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R5, R6) LR = (u32)0x802EBEE | 1u;
        CALL_LEAF(GetBattleNaviStats203CB10Byte, 0x802EBEE);
        SYNC_CHECK(0x802EBEE, R2, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EBEE);
    }
    /* 0802EBEE: mov r2, r0 */
    r2 = r0;
    /* 0802EBF0: mov r1, #2 */
    r1 = 2;
    /* 0802EBF2: bl SetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R6) LR = (u32)0x802EBF6 | 1u;
        CALL_LEAF(SetBattleNaviStatsByte_AllianceFromBattleObject, 0x802EBF6);
        SYNC_CHECK(0x802EBF6, R5, R6);
        lr = LR;
        RET_ASSERT(0x802EBF6);
    }
    /* 0802EBF6: ldr r6, [r5,#0x58] */
    r6 = LD32(r5 + 0x58);
    /* 0802EBF8: add r6, #0xa0 */
    r6 = r6 + 0xA0;
    /* 0802EBFA: bl battle_chargeShotSetup */
    {
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x802EBFE | 1u;
        CALL_LEAF(battle_chargeShotSetup, 0x802EBFE);
        SYNC_CHECK(0x802EBFE, R5);
        lr = LR;
        RET_ASSERT(0x802EBFE);
    }
    /* 0802EBFE: pop {r6,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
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
static void battle_copyNaviStatsByteToObject_typed(u32 battle_object_work) {
    R5 = battle_object_work;
    u32 return_address = LR;
    run(L_battle_copyNaviStatsByteToObject);
    LR = return_address;
}

/*
 * battle_copyNaviStatsByteToObject(r5 = battle_object_work) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_copyNaviStatsByteToObject(void) {
    battle_copyNaviStatsByteToObject_typed(R5);
    return DONE;
}

/* ── battle_dispatchByArgAndNaviStat29_802EC00 ── */
/*
 * battle_dispatchByArgAndNaviStat29_802EC00: Proposed name: battle_dispatchStatActionHandler_802EC00. Reads a navi stat byte for the object's
 * side, marks the side with a value, and calls the action handler chosen by a two-level table lookup.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802EC00-0802ECFC THUMB, bn6f asm03_0.s:19536). Contract: inputs r0 r3 r5 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EC00_typed) */
static Next L_battle_dispatchByArgAndNaviStat29_802EC00(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0802EC00: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0802EC02: mov r7, r0 */
    r7 = r0;
    /* 0802EC04: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802EC06: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x802EC0A | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802EC0A);
        SYNC_CHECK(0x802EC0A, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EC0A);
    }
    /* 0802EC0A: mov r4, r0 */
    r4 = r0;
    /* 0802EC0C: mov r2, #4 */
    r2 = 4;
    /* 0802EC0E: mov r1, #2 */
    r1 = 2;
    /* 0802EC10: bl SetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        R2 = r2;
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x802EC14 | 1u;
        CALL_LEAF(SetBattleNaviStatsByte_AllianceFromBattleObject, 0x802EC14);
        SYNC_CHECK(0x802EC14, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x802EC14);
    }
    /* 0802EC14: ldr r6, [r5,#0x58] */
    r6 = LD32(r5 + 0x58);
    /* 0802EC16: add r6, #0xa0 */
    r6 = ADDS(r6, 0xA0);
    /* 0802EC18: ldr r1, off_802EC28 // =off_802EC2C */
    r1 = A_off_802EC2C;
    /* 0802EC1A: lsl r0, r7, #2 */
    r0 = (r7 << 2);
    /* 0802EC1C: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0802EC1E: lsl r0, r4, #2 */
    {
        u32 t = (r4 << 2);
        c = ((r4 >> 30) & 1);
        r0 = t;
    }
    nz = r0;
    /* 0802EC20: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0802EC22: mov lr, pc */
    lr = 0x802EC26;
    /* 0802EC24: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R6 = r6;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r6 = R6;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x802EC26, 0)) {
            RET_MISMATCH(0x802EC26);
        }
    }
    /* 0802EC26: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r3, r5, r8, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802EC00_typed(u32 a0, u32 a3, u32 a5, u32 a8, u32 a9, u32 a11, u32 a12) {
    R0 = a0;
    R3 = a3;
    R5 = a5;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battle_dispatchByArgAndNaviStat29_802EC00);
    LR = return_address;
}

/*
 * battle_dispatchByArgAndNaviStat29_802EC00(r0 = a0, r3 = a3, r5 = a5, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_dispatchByArgAndNaviStat29_802EC00(void) {
    sub_802EC00_typed(R0, R3, R5, R8, R9, R11, R12);
    return DONE;
}

/* ── nullsub_34 ── */
/*
 * nullsub_34: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802ECFC-0802ECFE
 * THUMB, bn6f asm03_0.s:19620). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_34_typed) */
static Next L_nullsub_34(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 0802ECFC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_34_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_34);
    LR = return_address;
}

/*
 * nullsub_34() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_34(void) {
    nullsub_34_typed();
    return DONE;
}

/* ── battle_chargeShotSetup ── */
/*
 * battle_chargeShotSetup: Sets up the Navi's charge shot attack: rolls a special charge-shot pick, otherwise
 * initializes default charge-shot state and fires attack 0x11.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802ECFE-0802ED68
 * THUMB, bn6f asm03_0.s:19629). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_chargeShotSetup_typed) */
static Next L_battle_chargeShotSetup(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR, nz = cpu.nz;
L_0802ECFE:;
    /* 0802ECFE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802ED00: bl battle_rollChargeShotOutcome_8013D5E */
    {
        SYNC_SNAP(R6) LR = (u32)0x802ED04 | 1u;
        CALL_LEAF(battle_rollChargeShotOutcome_8013D5E, 0x802ED04);
        SYNC_CHECK(0x802ED04, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802ED04);
    }
    /* 0802ED04: cmp r0, #0 */
    if (r0 == 0) {
        goto L_0802ED0E;
    }
    /* 0802ED06: beq loc_802ED0E */
    /* 0802ED08: bl battle_startAttack33 */
    {
        SYNC_SNAP(R6) LR = (u32)0x802ED0C | 1u;
        CALL_LEAF(battle_startAttack33, 0x802ED0C);
        SYNC_CHECK(0x802ED0C, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x802ED0C);
    }
    /* 0802ED0C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0802ED0E:;
    /* 0802ED0E: mov r0, #0 */
    r0 = 0;
    /* 0802ED10: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802ED12: mov r0, #0 */
    r0 = 0;
    /* 0802ED14: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802ED16: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802ED18: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802ED1A: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802ED1C: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802ED1E: mov r0, #0 */
    r0 = 0;
    /* 0802ED20: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802ED22: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802ED24: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R6) LR = (u32)0x802ED28 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802ED28);
        SYNC_CHECK(0x802ED28, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802ED28);
    }
    /* 0802ED28: ldr r1, off_802ED4C // =byte_802ED5C */
    r1 = A_byte_802ED5C;
    /* 0802ED2A: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0802ED2C: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802ED2E: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802ED30: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R6) LR = (u32)0x802ED34 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802ED34);
        SYNC_CHECK(0x802ED34, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802ED34);
    }
    /* 0802ED34: ldr r1, off_802ED48 // =byte_802ED50 */
    r1 = A_byte_802ED50;
    /* 0802ED36: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0802ED38: bl battle_addCounterAmount */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802ED3C | 1u;
        CALL_LEAF(battle_addCounterAmount, 0x802ED3C);
        SYNC_CHECK(0x802ED3C, R6);
        lr = LR;
        RET_ASSERT(0x802ED3C);
    }
    /* 0802ED3C: mov r0, #0x11 */
    r0 = 0x11;
    /* 0802ED3E: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802ED42 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802ED42, R6);
        lr = LR;
        RET_ASSERT(0x802ED42);
    }
    /* 0802ED42: mov r0, #0 */
    r0 = 0;
    /* 0802ED44: mov r1, #0 */
    r1 = 0;
    nz = r1;
    /* 0802ED46: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_chargeShotSetup_typed(u32 a5, u32 attack_state_struct) {
    R5 = a5;
    R6 = attack_state_struct;
    u32 return_address = LR;
    run(L_battle_chargeShotSetup);
    LR = return_address;
    return R0;
}

/*
 * battle_chargeShotSetup(r5 = a5, r6 = attack_state_struct) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_chargeShotSetup(void) {
    R0 = battle_chargeShotSetup_typed(R5, R6);
    return DONE;
}

/* ── battle_startAttack33 ── */
/*
 * battle_startAttack33: Clears the current battle entity's attack-state fields and queues attack 0x33 on it,
 * used from the charge-shot setup path.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802ED68-0802ED8A
 * THUMB, bn6f asm03_0.s:19677). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_startAttack33_typed) */
static Next L_battle_startAttack33(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR, nz = cpu.nz;
    /* 0802ED68: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802ED6A: mov r0, #0 */
    r0 = 0;
    /* 0802ED6C: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802ED6E: mov r0, #0 */
    r0 = 0;
    /* 0802ED70: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802ED72: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802ED74: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802ED76: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802ED78: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802ED7A: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802ED7C: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802ED7E: mov r0, #0x33 */
    r0 = 0x33;
    /* 0802ED80: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802ED84 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802ED84, R6);
        lr = LR;
        RET_ASSERT(0x802ED84);
    }
    /* 0802ED84: mov r0, #0 */
    r0 = 0;
    /* 0802ED86: mov r1, #0 */
    r1 = 0;
    nz = r1;
    /* 0802ED88: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_startAttack33_typed(u32 a5, u32 battle_entity_struct) {
    R5 = a5;
    R6 = battle_entity_struct;
    u32 return_address = LR;
    run(L_battle_startAttack33);
    LR = return_address;
    return R0;
}

/*
 * battle_startAttack33(r5 = a5, r6 = battle_entity_struct) -> r0. The other results its contract lists (nz c v
 * r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_startAttack33(void) {
    R0 = battle_startAttack33_typed(R5, R6);
    return DONE;
}

/* ── battle_initAttack2bState ── */
/*
 * battle_initAttack2bState: Battle-side setup routine that initializes an entity's action state and arms attack
 * 0x2b with a counter bump.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802ED8A-0802EDBC
 * THUMB, bn6f asm03_0.s:19700). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initAttack2bState_typed) */
static Next L_battle_initAttack2bState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR, nz = cpu.nz;
L_0802ED8A:;
    /* 0802ED8A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802ED8C: mov r0, #0 */
    r0 = 0;
    /* 0802ED8E: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802ED90: mov r0, #3 */
    r0 = 3;
    /* 0802ED92: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802ED94: mov r0, #0 */
    r0 = 0;
    /* 0802ED96: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802ED98: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802ED9A: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802ED9C: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802ED9E: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802EDA0: ldr r0, off_802EDB8 // =0x23c */
    r0 = 0x23C;
    /* 0802EDA2: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802EDA4: mov r0, #0x8b */
    r0 = 0x8B;
    /* 0802EDA6: bl battle_addCounterAmount */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EDAA | 1u;
        CALL_LEAF(battle_addCounterAmount, 0x802EDAA);
        SYNC_CHECK(0x802EDAA, R6);
        lr = LR;
        RET_ASSERT(0x802EDAA);
    }
    /* 0802EDAA: mov r0, #0x2b */
    r0 = 0x2B;
    /* 0802EDAC: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EDB0 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802EDB0, R6);
        lr = LR;
        RET_ASSERT(0x802EDB0);
    }
    /* 0802EDB0: mov r0, #1 */
    r0 = 1;
    /* 0802EDB2: mov r1, #0 */
    r1 = 0;
    nz = r1;
    /* 0802EDB4: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initAttack2bState_typed(u32 a5, u32 battle_entity_object) {
    R5 = a5;
    R6 = battle_entity_object;
    u32 return_address = LR;
    run(L_battle_initAttack2bState);
    LR = return_address;
    return R0;
}

/*
 * battle_initAttack2bState(r5 = a5, r6 = battle_entity_object) -> r0. The other results its contract lists (nz
 * c v r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_initAttack2bState(void) {
    R0 = battle_initAttack2bState_typed(R5, R6);
    return DONE;
}

/* ── ai_startAttack22 ── */
/*
 * ai_startAttack22: Initializes an enemy's state-work fields, sets a 40-frame timer, and makes the object begin
 * attack id 0x16 (22).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EDBC-0802EDE8
 * THUMB, bn6f asm03_0.s:19730). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_startAttack22_typed) */
static Next L_ai_startAttack22(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR, nz = cpu.nz;
L_0802EDBC:;
    /* 0802EDBC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EDBE: mov r0, #0 */
    r0 = 0;
    /* 0802EDC0: strb r0, [r6,#2] */
    ST8(r6 + 2, r0);
    /* 0802EDC2: mov r0, #0 */
    r0 = 0;
    /* 0802EDC4: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802EDC6: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802EDC8: strh r0, [r6,#6] */
    ST16(r6 + 6, r0);
    /* 0802EDCA: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802EDCC: strb r0, [r6,#5] */
    ST8(r6 + 5, r0);
    /* 0802EDCE: mov r0, #0 */
    r0 = 0;
    /* 0802EDD0: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802EDD2: mov r0, #0x28 */
    r0 = 0x28;
    /* 0802EDD4: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802EDD6: mov r0, #0xa */
    r0 = 0xA;
    /* 0802EDD8: bl battle_addCounterAmount */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EDDC | 1u;
        CALL_LEAF(battle_addCounterAmount, 0x802EDDC);
        SYNC_CHECK(0x802EDDC, R6);
        lr = LR;
        RET_ASSERT(0x802EDDC);
    }
    /* 0802EDDC: mov r0, #0x16 */
    r0 = 0x16;
    /* 0802EDDE: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EDE2 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802EDE2, R6);
        lr = LR;
        RET_ASSERT(0x802EDE2);
    }
    /* 0802EDE2: mov r0, #1 */
    r0 = 1;
    /* 0802EDE4: mov r1, #0 */
    r1 = 0;
    nz = r1;
    /* 0802EDE6: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_startAttack22_typed(u32 a5, u32 object_enemy_work) {
    R5 = a5;
    R6 = object_enemy_work;
    u32 return_address = LR;
    run(L_ai_startAttack22);
    LR = return_address;
    return R0;
}

/*
 * ai_startAttack22(r5 = a5, r6 = object_enemy_work) -> r0. The other results its contract lists (nz c v r1 r2
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ai_startAttack22(void) {
    R0 = ai_startAttack22_typed(R5, R6);
    return DONE;
}

/* ── battle_nullHandler_802EDE8 ── */
/*
 * battle_nullHandler_802EDE8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EDE8-0802EDEC
 * THUMB, bn6f asm03_0.s:19756). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EDE8_typed) */
static Next L_battle_nullHandler_802EDE8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0802EDE8:;
    /* 0802EDE8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EDEA: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_802EDE8_typed(void) {
    u32 return_address = LR;
    run(L_battle_nullHandler_802EDE8);
    LR = return_address;
}

/*
 * battle_nullHandler_802EDE8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_nullHandler_802EDE8(void) {
    sub_802EDE8_typed();
    return DONE;
}

/* ── battleObject_setupAttackAndCounter_802EDEC ── */
/*
 * battleObject_setupAttackAndCounter_802EDEC: Proposed name: battleObject_setupAttackAndCounter_802EDEC.
 * Prepares a battle object for an attack. It stores two halfword values at offsets 8 and 0xa, clears the word
 * at 0xc, sets the bytes at offsets 3 and 4 to 1, puts the object into attack action 0x13, and adds 0x95 to the
 * battle counter. It then returns 1 in r0 and 0 in r1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EDEC-0802EE14
 * THUMB, bn6f asm03_0.s:19764). Contract: inputs r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_setupAttackAndCounter_802EDEC_typed) */
static Next L_battleObject_setupAttackAndCounter_802EDEC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR;
    /* 0802EDEC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EDEE: mov r0, #0x8c */
    r0 = 0x8C;
    /* 0802EDF0: strh r0, [r6,#8] */
    ST16(r6 + 8, r0);
    /* 0802EDF2: mov r0, #0x94 */
    r0 = 0x94;
    /* 0802EDF4: strh r0, [r6,#0xa] */
    ST16(r6 + 0xA, r0);
    /* 0802EDF6: mov r0, #0 */
    r0 = 0;
    /* 0802EDF8: str r0, [r6,#0xc] */
    ST32(r6 + 0xC, r0);
    /* 0802EDFA: mov r0, #1 */
    r0 = 1;
    /* 0802EDFC: strb r0, [r6,#3] */
    ST8(r6 + 3, r0);
    /* 0802EDFE: mov r0, #1 */
    r0 = 1;
    /* 0802EE00: strb r0, [r6,#4] */
    ST8(r6 + 4, r0);
    /* 0802EE02: mov r0, #0x13 */
    r0 = 0x13;
    /* 0802EE04: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EE08 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x802EE08, R6);
        lr = LR;
        RET_ASSERT(0x802EE08);
    }
    /* 0802EE08: mov r0, #0x95 */
    r0 = 0x95;
    /* 0802EE0A: bl battle_addCounterAmount */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x802EE0E | 1u;
        CALL_LEAF(battle_addCounterAmount, 0x802EE0E);
        SYNC_CHECK(0x802EE0E, R6);
        lr = LR;
        RET_ASSERT(0x802EE0E);
    }
    /* 0802EE0E: mov r0, #1 */
    r0 = 1;
    /* 0802EE10: mov r1, #0 */
    r1 = 0;
    /* 0802EE12: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_setupAttackAndCounter_802EDEC_typed(u32 a5, u32 a6) {
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battleObject_setupAttackAndCounter_802EDEC);
    LR = return_address;
}

/*
 * battleObject_setupAttackAndCounter_802EDEC(r5 = a5, r6 = a6) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battleObject_setupAttackAndCounter_802EDEC(void) {
    battleObject_setupAttackAndCounter_802EDEC_typed(R5, R6);
    return DONE;
}

/* ── nullsub_802EE14 ── */
/*
 * nullsub_802EE14: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EE14-0802EE18
 * THUMB, bn6f asm03_0.s:19788). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EE14_typed) */
static Next L_nullsub_802EE14(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 0802EE14: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EE16: pop {pc} */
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
static void sub_802EE14_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_802EE14);
    LR = return_address;
}

/*
 * nullsub_802EE14() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_802EE14(void) {
    sub_802EE14_typed();
    return DONE;
}

/* ── battle_getRandom0To7PlusStat29TableByte_802EE18 ── */
/*
 * battle_getRandom0To7PlusStat29TableByte_802EE18: Proposed name: battle_rollRandomStatOffset_802EE18. Rolls a random offset from 0 to 7 and adds a
 * per-alliance table value taken from the battle object's NaviStats byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EE18-0802EE40
 * THUMB, bn6f asm03_0.s:19796). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EE18_typed) */
static Next L_battle_getRandom0To7PlusStat29TableByte_802EE18(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, lr = LR;
    /* 0802EE18: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EE1A: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4) LR = (u32)0x802EE1E | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x802EE1E);
        SYNC_CHECK(0x802EE1E, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EE1E);
    }
    /* 0802EE1E: mov r4, #7 */
    r4 = 7;
    /* 0802EE20: and r4, r0 */
    r4 = r4 & r0;
    /* 0802EE22: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802EE24: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R4) LR = (u32)0x802EE28 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802EE28);
        SYNC_CHECK(0x802EE28, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EE28);
    }
    /* 0802EE28: ldr r1, off_802EE30 // =byte_802EE34 */
    r1 = A_byte_802EE34;
    /* 0802EE2A: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0802EE2C: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 0802EE2E: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_802EE18_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getRandom0To7PlusStat29TableByte_802EE18);
    LR = return_address;
}

/*
 * battle_getRandom0To7PlusStat29TableByte_802EE18(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getRandom0To7PlusStat29TableByte_802EE18(void) {
    sub_802EE18_typed(R5);
    return DONE;
}

/* ── battle_getNaviStat29TableByte_802EE40 ── */
/*
 * battle_getNaviStat29TableByte_802EE40: Proposed name: battle_getAllianceTimerValue_802EE40. Returns a timer value from a per-alliance
 * table for a given index, and 0 when the index is 3.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EE40-0802EEA2
 * THUMB, bn6f asm03_0.s:19817). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EE40_typed) */
static Next L_battle_getNaviStat29TableByte_802EE40(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0802EE40: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EE42: cmp r0, #3 */
    if (r0 == 3) {
        goto L_0802EE5C;
    }
    /* 0802EE44: beq loc_802EE5C */
    /* 0802EE46: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0802EE48: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802EE4A: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2) LR = (u32)0x802EE4E | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802EE4E);
        SYNC_CHECK(0x802EE4E, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EE4E);
    }
    /* 0802EE4E: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0802EE50: mov r2, #3 */
    r2 = 3;
    /* 0802EE52: mul r0, r2 */
    r0 = r0 * r2;
    /* 0802EE54: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0802EE56: ldr r1, off_802EE60 // =byte_802EE64 */
    r1 = A_byte_802EE64;
    /* 0802EE58: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0802EE5A: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0802EE5C:;
    /* 0802EE5C: mov r0, #0 */
    r0 = 0;
    /* 0802EE5E: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_802EE40_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getNaviStat29TableByte_802EE40);
    LR = return_address;
}

/*
 * battle_getNaviStat29TableByte_802EE40(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getNaviStat29TableByte_802EE40(void) {
    sub_802EE40_typed(R0, R5);
    return DONE;
}

/* ── battle_addCounterAmount ── */
/*
 * battle_addCounterAmount: Adds an encoded amount (256 per unit) to a battle entity's counter at field 0x28,
 * choosing a capped or alternate add path based on bit 7 of the argument.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802EEA2-0802EEC4
 * THUMB, bn6f asm03_0.s:19850). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_addCounterAmount_typed) */
static Next L_battle_addCounterAmount(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 0802EEA2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EEA4: mov r1, #0x80 */
    r1 = 0x80;
    /* 0802EEA6: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0802EEB4;
    }
    /* 0802EEA8: bne loc_802EEB4 */
    /* 0802EEAA: lsl r1, r0, #8 */
    r1 = (r0 << 8);
    /* 0802EEAC: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EEAE: bl battle_addCappedCounter */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x802EEB2 | 1u;
        CALL_LEAF(battle_addCappedCounter, 0x802EEB2);
        SYNC_CHECK(0x802EEB2, R5);
        lr = LR;
        RET_ASSERT(0x802EEB2);
    }
    /* 0802EEB2: b locret_802EEC0 */
    goto L_0802EEC0;
L_0802EEB4:;
    /* 0802EEB4: mov r1, #0x7f */
    r1 = 0x7F;
    /* 0802EEB6: and r1, r0 */
    r1 = r1 & r0;
    /* 0802EEB8: lsl r1, r1, #8 */
    r1 = (r1 << 8);
    /* 0802EEBA: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EEBC: bl battle_subCappedCounter */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x802EEC0 | 1u;
        CALL_LEAF(battle_subCappedCounter, 0x802EEC0);
        SYNC_CHECK(0x802EEC0, R5);
        lr = LR;
        RET_ASSERT(0x802EEC0);
    }
L_0802EEC0:;
    /* 0802EEC0: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_addCounterAmount_typed(u32 encoded_amount, u32 battle_entity_pointer) {
    R0 = encoded_amount;
    R5 = battle_entity_pointer;
    u32 return_address = LR;
    run(L_battle_addCounterAmount);
    LR = return_address;
}

/*
 * battle_addCounterAmount(r0 = encoded_amount, r5 = battle_entity_pointer) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_addCounterAmount(void) {
    battle_addCounterAmount_typed(R0, R5);
    return DONE;
}

/* ── battle_getPanelBehindSideObject_802EEC4 ── */
/*
 * battle_getPanelBehindSideObject_802EEC4: Proposed name: battle_findTargetPanelForObject_802EEC4. Finds a target panel coordinate for a
 * battle object, preferring a panel of the matching type and otherwise the closest panel in a row.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802EEC4-0802EF5C THUMB, bn6f asm03_0.s:19873). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802EEC4_typed) */
static Next L_battle_getPanelBehindSideObject_802EEC4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0802EEC4: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0802EEC6: sub sp, sp, #8 */
    SP = SP - 8;
    /* 0802EEC8: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EECA: bl getBattleObjectEntryField44 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802EECE | 1u;
        CALL_LEAF(getBattleObjectEntryField44, 0x802EECE);
        SYNC_CHECK(0x802EECE, R2, R3, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x802EECE);
    }
    /* 0802EECE: mov r7, r0 */
    {
        u32 a = r0, b = 0;
        r7 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_0802EF44;
        }
    }
    /* 0802EED0: beq loc_802EF44 */
    /* 0802EED2: bl object_getEnemyDirection */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R7) LR = (u32)0x802EED6 | 1u;
        CALL_DIRECT(object_getEnemyDirection);
        SYNC_CHECK(0x802EED6, R1, R2, R3, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EED6);
    }
    /* 0802EED6: neg r4, r0 */
    r4 = 0 - r0;
    /* 0802EED8: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EEDA: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802EEDE | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x802EEDE);
        SYNC_CHECK(0x802EEDE, R2, R3, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EEDE);
    }
    /* 0802EEDE: ldrb r1, [r0,#0xe] */
    r1 = LD8(r0 + 0xE);
    /* 0802EEE0: mul r1, r4 */
    r1 = r1 * r4;
    /* 0802EEE2: ldrb r0, [r7,#0x12] */
    r0 = LD8(r7 + 0x12);
    /* 0802EEE4: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0802EEE6: ldrb r1, [r7,#0x13] */
    r1 = LD8(r7 + 0x13);
    /* 0802EEE8: str r0, [sp] */
    ST32(SP, r0);
    /* 0802EEEA: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0802EEEC: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802EEF0 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x802EEF0);
        SYNC_CHECK(0x802EEF0, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EEF0);
    }
    /* 0802EEF0: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802EF00;
    }
    /* 0802EEF2: beq loc_802EF00 */
    /* 0802EEF4: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802EEF6: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0802EEF8: bl battle_checkPanelTypeMatch */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802EEFC | 1u;
        CALL_LEAF(battle_checkPanelTypeMatch, 0x802EEFC);
        SYNC_CHECK(0x802EEFC, R4, R5, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x802EEFC);
    }
    /* 0802EEFC: beq loc_802EF18 */
    if (COND_EQ) {
        goto L_0802EF18;
    }
    /* 0802EEFE: b loc_802EF12 */
    goto L_0802EF12;
L_0802EF00:;
    /* 0802EF00: mov r1, #0 */
    r1 = 0;
    /* 0802EF02: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802EF04: cmp r0, #1 */
    if ((s32)r0 > (s32)1) {
        goto L_0802EF0A;
    }
    /* 0802EF06: bgt loc_802EF0A */
    /* 0802EF08: mov r1, #1 */
    r1 = 1;
L_0802EF0A:;
    /* 0802EF0A: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EF0C: eor r0, r1 */
    r0 = r0 ^ r1;
    if (r0 == 0) {
        goto L_0802EF18;
    }
    /* 0802EF0E: beq loc_802EF18 */
    /* 0802EF10: b loc_802EF2E */
    goto L_0802EF2E;
L_0802EF12:;
    /* 0802EF12: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802EF14: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0802EF16: b loc_802EF3A */
    goto L_0802EF3A;
L_0802EF18:;
    /* 0802EF18: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EF1A: ldr r3, off_802EF48 // =byte_802EF4C */
    r3 = A_byte_802EF4C;
    /* 0802EF1C: lsl r2, r0, #3 */
    r2 = (r0 << 3);
    /* 0802EF1E: add r3, r3, r2 */
    r3 = r3 + r2;
    /* 0802EF20: ldr r2, [r3] */
    r2 = LD32(r3);
    /* 0802EF22: ldr r3, [r3,#4] */
    r3 = LD32(r3 + 4);
    /* 0802EF24: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0802EF26: bl object_getClosestPanelMatchingRowFiltered */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x802EF2A | 1u;
        CALL_LEAF(object_getClosestPanelMatchingRowFiltered, 0x802EF2A);
        SYNC_CHECK(0x802EF2A, R5, R7);
        lr = LR;
        RET_ASSERT(0x802EF2A);
    }
    /* 0802EF2A: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0802EF2C: b loc_802EF44 */
    goto L_0802EF44;
L_0802EF2E:;
    /* 0802EF2E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EF30: mov r1, #5 */
    r1 = 5;
    /* 0802EF32: mul r0, r1 */
    r0 = r0 * r1;
    /* 0802EF34: add r0, #1 */
    r0 = r0 + 1;
    /* 0802EF36: str r0, [sp] */
    ST32(SP, r0);
    /* 0802EF38: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
L_0802EF3A:;
    /* 0802EF3A: bl battle_checkPanelTypeMatch */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802EF3E | 1u;
        CALL_LEAF(battle_checkPanelTypeMatch, 0x802EF3E);
        SYNC_CHECK(0x802EF3E, R4, R5, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x802EF3E);
    }
    /* 0802EF3E: beq loc_802EF44 */
    if (COND_EQ) {
        goto L_0802EF44;
    }
    /* 0802EF40: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802EF42: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
L_0802EF44:;
    /* 0802EF44: add sp, sp, #8 */
    SP = SP + 8;
    /* 0802EF46: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_802EEC4_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getPanelBehindSideObject_802EEC4);
    LR = return_address;
}

/*
 * battle_getPanelBehindSideObject_802EEC4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getPanelBehindSideObject_802EEC4(void) {
    sub_802EEC4_typed(R5);
    return DONE;
}

/* ── battle_dispatchDestroyEvents_802EF5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

typedef struct {
    u32 result;
    u32 aux1;
    u32 aux2;
    u32 aux4;
    u32 object_state;
    u32 aux6;
    u32 aux7;
    bool z, n, c, v;
} call_sub_802EF74_result;
/* register form: generated wrapper: battle_repickFrontObjectForEntry_802EF74 has no typed C interface yet */
static inline call_sub_802EF74_result call_sub_802EF74(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_repickFrontObjectForEntry_802EF74);
    return (call_sub_802EF74_result){
        R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_dispatchDestroyEvents_802EF5C: 0802EF5C-0802EF74 THUMB
 * If battle_testFlag0x40_800A8F8 reports the flag set, runs battle_repickFrontObjectForEntry_802EF74 for
 * destroy event 0 and then event 1. The second call receives the object state
 * the first call left.
 *
 * Flags: from the compare of the test's result with 0 when it is not set, else as the last
 * battle_repickFrontObjectForEntry_802EF74 call left them. */

DispatchDestroyResult dispatch_destroy_events(u32 dispatch_state) {
    DispatchDestroyResult res;
    u32 flag = call_battle_testFlag0x40_800A8F8();

    if (flag == 0u) {
        /* Nothing queued: the result stays 0 and the flags come from a compare with 0. */
        res.result = flag;
        res.cmp_lhs = flag; /* equals 0 on this path */
        res.cmp_rhs = 0u;
        SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs); /* register form: the other path keeps the callee's flags */
        return res;
    }

    /* Flag set: run destroy event 0, then destroy event 1. */
    call_sub_802EF74_result first = call_sub_802EF74(0u, dispatch_state);
    call_sub_802EF74_result second = call_sub_802EF74(1u, first.object_state);

    res.result = second.result;
    res.cmp_lhs = second.result; /* not used: the flags are the callee's */
    res.cmp_rhs = 0u;
    return res;
}

/* battle_dispatchDestroyEvents_802EF5C(r5, r10, lr) -> r0, nz, c, v */
Next battle_dispatchDestroyEvents_802EF5C(void) {
    DispatchDestroyResult res = dispatch_destroy_events(R5);
    R0 = res.result;
    RETURN_TO_CALLER();
}

/* ── battle_repickFrontObjectForEntry_802EF74 ── */
u32 is_battle_flag_0x40_set(void);
BattleObjectEntryField read_battle_object_entry_field44(u32 battle_object);
FrontPick pick_more_front_object(Rec_pick_more_front_object_objectA *objectA,
                                 Rec_pick_more_front_object_objectB *objectB, BattleObject *self);
void store_value_into_entry(u32 key, u32 value);

enum {
    BATTLE_SIDES = 2,
    OBJECT_SLOTS_PER_SIDE = 4,
    FRONT_REPICK_BATTLE_FLAG = 0x40 /* battle flag that enables the repick */
};

/* The battle state's object lists, one per side (layout as this function uses it). */
typedef struct {
    u8 pad_00[0x80];
    BattleObject *SideObjects[BATTLE_SIDES][OBJECT_SLOTS_PER_SIDE];
} BattleStateSideObjects;

typedef struct {
    u32 value;           /* the chosen object, the entry's mismatching value, or 0 */
    u32 secondary;       /* tested flag mask, entry table address, or stored object */
    FrontPick last_pick; /* what the last front comparison left (the caller's value if none ran) */
    u32 nz_value;        /* value the N and Z flags describe */
    bool carry;
    bool overflow;
} FrontSearchResult;

/* If battle flag 0x40 is set and the other side's entry still points at `self`,
 * pick the front-most object of this side and store it in that entry. */
static FrontSearchResult pick_front_object_for_side(u32 side, u32 carried, BattleObject *self) {
    FrontPick last_pick = {0, carried};
    u32 other_side = side ^ 1;
    BattleStateSideObjects *state;
    BattleObject *best = NULL;
    int slot;

    /* Flag clear: the flag test's mask is left as the secondary result. */
    if (is_battle_flag_0x40_set() == 0) {
        return (FrontSearchResult){.value = 0,
                                   .secondary = FRONT_REPICK_BATTLE_FLAG,
                                   .last_pick = last_pick,
                                   .nz_value = 0,
                                   .carry = true,
                                   .overflow = false};
    }

    BattleObjectEntryField entry = read_battle_object_entry_field44(other_side);

    /* Empty entry: carry and overflow stay as the entry lookup's address addition left them. */
    if (entry.value == 0) {
        u32 address = entry.product + entry.table_base;
        bool carry = address < entry.product;
        bool overflow = ((~(entry.product ^ entry.table_base) & (entry.product ^ address)) >> 31) != 0;

        return (FrontSearchResult){.value = 0,
                                   .secondary = entry.table_base,
                                   .last_pick = last_pick,
                                   .nz_value = 0,
                                   .carry = carry,
                                   .overflow = overflow};
    }

    /* The entry points at another object: flags describe the comparison with `self`. */
    u32 self_address = (uintptr_t)self;
    if (entry.value != self_address) {
        u32 difference = entry.value - self_address;
        bool carry = entry.value >= self_address;
        bool overflow = (((entry.value ^ self_address) & (entry.value ^ difference)) >> 31) != 0;

        return (FrontSearchResult){.value = entry.value,
                                   .secondary = entry.table_base,
                                   .last_pick = last_pick,
                                   .nz_value = difference,
                                   .carry = carry,
                                   .overflow = overflow};
    }

    /* Scan this side's slots and keep the front-most object. */
    state = (BattleStateSideObjects *)eToolkit.BattleStatePtr;
    for (slot = 0; slot < OBJECT_SLOTS_PER_SIDE; slot++) {
        BattleObject *object = state->SideObjects[side][slot];
        if (object == NULL) {
            continue;
        }
        if (best == NULL) {
            best = object;
        } else {
            /* The comparison answers with one of the two objects it was given. */
            last_pick = pick_more_front_object((Rec_pick_more_front_object_objectA *)object,
                                               (Rec_pick_more_front_object_objectB *)best, self);
            if (last_pick.object == object) {
                best = object;
            }
        }
    }

    u32 best_address = (uintptr_t)best;
    store_value_into_entry(other_side, best_address);

    return (FrontSearchResult){.value = best_address,
                               .secondary = best_address,
                               .last_pick = last_pick,
                               .nz_value = best_address,
                               .carry = false,
                               .overflow = false};
}

/* battle_repickFrontObjectForEntry_802EF74(r0 = side, r5 = object the other side's entry must hold) -> r0 */
Next battle_repickFrontObjectForEntry_802EF74(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    FrontSearchResult found = pick_front_object_for_side(R0, R2, G(BattleObject, R5));
    R0 = found.value, R1 = found.secondary, R2 = found.last_pick.r2;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    SET_FLAGS_NZ(found.nz_value);
    cpu.c = found.carry;
    cpu.v = found.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelTypeMatch ── */
/*
 * battle_checkPanelTypeMatch: Returns 1 if the panel at the given (x,y) has the same type byte as the calling
 * object's field 0x16, else 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802EFD8-0802EFEE THUMB, bn6f asm03_0.s:20026). Contract: inputs r0 r1 r5 lr; outputs nz.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_checkPanelTypeMatch_typed) */
static Next L_battle_checkPanelTypeMatch(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz;
    /* 0802EFD8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802EFDA: bl object_getPanelDataOffset */
    {
        SYNC_SNAP(R5) LR = (u32)0x802EFDE | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x802EFDE);
        SYNC_CHECK(0x802EFDE, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802EFDE);
    }
    /* 0802EFDE: ldrb r1, [r0,#3] */
    r1 = LD8(r0 + 3);
    /* 0802EFE0: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802EFE2: cmp r0, r1 */
    if (r0 == r1) {
        goto L_0802EFEA;
    }
    /* 0802EFE4: beq loc_802EFEA */
    /* 0802EFE6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 0802EFE8: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0802EFEA:;
    /* 0802EFEA: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0802EFEC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_checkPanelTypeMatch_typed(u32 panel_x, u32 panel_y, u32 object) {
    R0 = panel_x;
    R1 = panel_y;
    R5 = object;
    u32 return_address = LR;
    run(L_battle_checkPanelTypeMatch);
    LR = return_address;
}

/*
 * battle_checkPanelTypeMatch(r0 = panel_x, r1 = panel_y, r5 = object) -> nothing. The other results its
 * contract lists (nz) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_checkPanelTypeMatch(void) {
    battle_checkPanelTypeMatch_typed(R0, R1, R5);
    return DONE;
}

/* ── getBattleObjectEntryField44 ── */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);

/* Looks up the battle object's entry and returns its field at offset 0x44. */
BattleObjectEntryField read_battle_object_entry_field44(u32 battle_object) {
    EntrySlotAddr slot = entry_slot_address(battle_object, (u8 *)&unk_2036120);
    /* The lookup gives the entry's address only as a number: the table has no typed global yet. */
    BattleAllianceEntry *entry = slot.sum;
    return (BattleObjectEntryField){entry->unk_44, slot.product, A_unk_2036120};
}

/* getBattleObjectEntryField44(r0 = battle object) -> r0, r1 = table base, flags of the address add */
Next getBattleObjectEntryField44(void) {
    BattleObjectEntryField field = read_battle_object_entry_field44(R0);
    R0 = field.value;
    R1 = field.table_base;
    RETURN_TO_CALLER();
}

/* ── battle_setEntryField44_802EFF8 ── */
/* One entry of the array based at unk_2036120 (layout as this function uses it). */
typedef struct {
    u8 pad_00[0x44];
    u32 unk_44;
    u8 pad_48[0x188];
} Entry2036120;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070_sub_802EFF8(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

/* Look up entry number `key`, then store `value` into its word at +0x44.
 * The store indexes the entry array itself, at the same address the lookup computes. */
void store_value_into_entry(u32 key, u32 value) {
    Entry2036120 *entries = (Entry2036120 *)&unk_2036120;

    call_getEntryPtr_2036120_1D0_802E070_sub_802EFF8(key);
    entries[key].unk_44 = value;
}

/* battle_setEntryField44_802EFF8(r0 = key, r1 = value); r1 and lr are preserved, r0 is clobbered. */
Next battle_setEntryField44_802EFF8(void) {
    u32 value = R1;       /* the original pushes r1 and pops it after the call */
    u32 return_addr = LR; /* the original returns through its saved lr */
    store_value_into_entry(R0, value);
    R1 = value;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_pickMoreFrontObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    BattleObject *r0;
    u32 r1, r2, r4, r6;
} call_battle_findPlayer_result;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result call_battle_findPlayer_battle_pickMoreFrontObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result){G(BattleObject, R0), R1, R2, R4, R6};
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* The chosen object, plus the value the original leaves in r2. */

/* Of two battle objects, pick the one further to the front, as seen from the
 * player opposing `self`:
 *  1. compare their columns, counted from the panel just ahead of that player;
 *  2. if tied, take the one whose row is closer to the player's row;
 *  3. if still tied, take the one with the smaller row (objectB if equal).
 * objectA is also the answer when there is no opposing player. */
FrontPick pick_more_front_object(Rec_pick_more_front_object_objectA *objectA,
                                 Rec_pick_more_front_object_objectB *objectB, BattleObject *self) {
    u32 opposingAlliance = self->Alliance ^ 1;
    call_battle_findPlayer_result found = call_battle_findPlayer_battle_pickMoreFrontObject(opposingAlliance);
    BattleObject *player = found.r0;
    FrontPick pick;

    pick.object = (u32)(uintptr_t)objectA;
    pick.r2 = found.r2;
    if (player == 0) {
        return pick;
    }

    u32 direction = call_object_getEnemyDirection(player);
    u32 frontX = (u32)player->PanelX + direction;
    u32 depthA = (u32)objectA->PanelX - frontX;
    u32 depthB = (u32)objectB->PanelX - frontX;
    u32 playerAlliance = player->Alliance;
    if (playerAlliance != 0) {
        depthA = 0 - depthA;
        depthB = 0 - depthB;
    }

    pick.r2 = playerAlliance;
    if (depthA != depthB) {
        /* unsigned: a column behind the front panel wraps to a large depth */
        if (depthA > depthB) {
            pick.object = (u32)(uintptr_t)objectB;
        }
        return pick;
    }

    u32 playerY = player->PanelY;
    s32 rowDistanceA = (s32)((u32)objectA->PanelY - playerY);
    if (rowDistanceA < 0) {
        rowDistanceA = -rowDistanceA;
    }
    s32 rowDistanceB = (s32)((u32)objectB->PanelY - playerY);
    if (rowDistanceB < 0) {
        rowDistanceB = -rowDistanceB;
    }

    pick.r2 = playerY;
    if (rowDistanceA != rowDistanceB) {
        if (rowDistanceA > rowDistanceB) {
            pick.object = (u32)(uintptr_t)objectB;
        }
    } else if ((u32)objectA->PanelY >= (u32)objectB->PanelY) {
        pick.object = (u32)(uintptr_t)objectB;
    }
    return pick;
}

/* battle_pickMoreFrontObject(r0 = objectA, r1 = objectB, r5 = self) -> r0; r4 and r5 are kept */
Next battle_pickMoreFrontObject(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    FrontPick pick = pick_more_front_object(G(Rec_pick_more_front_object_objectA, R0),
                                            G(Rec_pick_more_front_object_objectB, R1), G(BattleObject, R5));
    R0 = pick.object;
    R2 = pick.r2;
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_tickAllianceEntryTimer_802F068 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u8 *r0;
    u32 r1;
} call_getEntryPtr_2036120_1D0_802E070_result_battle_tickAllianceEntryTimer_802F068;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_battle_tickAllianceEntryTimer_802F068
call_getEntryPtr_2036120_1D0_802E070_battle_tickAllianceEntryTimer_802F068(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_battle_tickAllianceEntryTimer_802F068){G(u8, R0), R1};
}

typedef struct {
    u32 r1, r3;
} call_battle_resetAllianceEntry_result;
/* register form: generated wrapper: battle_resetAllianceEntry has no typed C interface yet */
static inline call_battle_resetAllianceEntry_result call_battle_resetAllianceEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetAllianceEntry);
    return (call_battle_resetAllianceEntry_result){R1, R3};
}

/* Counts down the alliance entry's timer byte (at +2). When the timer runs out,
 * the battle object's alliance entry is reset. */
#define ALLIANCE_ENTRY_TIMER_OFFSET 2

void tick_alliance_entry_timer(BattleObject *battle_object) {
    u32 alliance = battle_object->Alliance;
    u8 *entry = call_getEntryPtr_2036120_1D0_802E070_battle_tickAllianceEntryTimer_802F068(alliance).r0;
    u32 timer = entry[2];

    if (timer != 0) {
        timer -= 1;
        entry[2] = timer;
        if (timer != 0) {
            return; /* still counting down */
        }
    }

    /* Timer expired (or was already zero): reset the entry. */
    call_battle_resetAllianceEntry((u32)(uintptr_t)battle_object);
}

/* battle_tickAllianceEntryTimer_802F068: r5 = battle object -> (r1, r3 from callees) */
Next battle_tickAllianceEntryTimer_802F068(void) {
    tick_alliance_entry_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetAllianceEntry ── */
u32 init_alliance_entry_defaults(u32 entryIndex);
/* generated wrapper: battle_initAllianceEntryDefaults calls its typed function init_alliance_entry_defaults directly (C values, no guest registers) */
static inline void call_battle_initAllianceEntryDefaults_battle_resetAllianceEntry(u32 entryIndex) {
    init_alliance_entry_defaults(entryIndex);
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);

enum { ALLIANCE_ENTRY_SIZE = 0x1D0 };

/* One element of the per-alliance entry array, layout as this function uses it. */
typedef struct {
    Rec_reset_alliance_entry_entry fields;
    u8 pad_2A[ALLIANCE_ENTRY_SIZE - sizeof(Rec_reset_alliance_entry_entry)];
} AllianceEntrySlot;

/* Reset the alliance entry of a battle object: clear its pending timer if it
 * has one, re-initialise the entry's defaults, then clear the object's AI-data
 * flag. Returns what the flag clear reports. */
static ClearAIFlagsResult reset_alliance_entry(BattleObject *object, AllianceEntrySlot *entries) {
    Rec_reset_alliance_entry_entry *entry = &entries[object->Alliance].fields;

    if (entry->unk_03 != 0) {
        entry->unk_28 = 0;
    }

    call_battle_initAllianceEntryDefaults_battle_resetAllianceEntry(object->Alliance);
    /* the address of timer_2000000 serves as the flag mask */
    return clear_ai_data_flags_ClearAIData_Unk_44_Flag(A_timer_2000000, object);
}

Next battle_resetAllianceEntry(void) {
    ClearAIFlagsResult result = reset_alliance_entry(G(BattleObject, R5), G(AllianceEntrySlot, A_unk_2036120));
    RETURN_TO_CALLER();
}

/* ── toolkit_ClearAllEventFlags_802F0C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_toolkit_ClearAllEventFlags_802F0C4(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Size of the event-flag block in bytes: 630 halfwords. */
#define EVENT_FLAG_BLOCK_BYTES (630 * 2)

/* Zero the whole event-flag block of the toolkit. */
void clear_all_event_flags(void) {
    u32 event_flags = (uintptr_t)eToolkit.EventFlagsPtr;
    call_ZeroFillByHalfword_toolkit_ClearAllEventFlags_802F0C4(event_flags, EVENT_FLAG_BLOCK_BYTES);
}

/* toolkit_ClearAllEventFlags_802F0C4 -> no outputs */
Next toolkit_ClearAllEventFlags_802F0C4(void) {
    clear_all_event_flags();
    RETURN_TO_CALLER();
}

/* ── eventflags_ClearTwoHalfwordsAt2DE_802F0D8 ── */
/* Event flags cleared by this routine: 2 halfwords (32 flag bits), starting at offset 0x2DE
 * in the event flags buffer. */
enum {
    EVENT_FLAGS_CLEAR_OFFSET_eventflags_ClearTwoHalfwordsAt2DE_802F0D8 = 0x2DE,
    EVENT_FLAGS_CLEAR_HALFWORDS_eventflags_ClearTwoHalfwordsAt2DE_802F0D8 = 2,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* fill_end and fill_left are the values ZeroFillByHalfword leaves in r2 and r3; this caller ignores them. */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_eventflags_ClearTwoHalfwordsAt2DE_802F0D8(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Zero-fill the event flag halfwords that this routine clears, in the event flags buffer
 * pointed to by the toolkit. */
void clear_two_halfwords_at_2de(void) {
    call_ZeroFillByHalfword_eventflags_ClearTwoHalfwordsAt2DE_802F0D8(
        (uintptr_t)eToolkit.EventFlagsPtr + EVENT_FLAGS_CLEAR_OFFSET_eventflags_ClearTwoHalfwordsAt2DE_802F0D8,
        EVENT_FLAGS_CLEAR_HALFWORDS_eventflags_ClearTwoHalfwordsAt2DE_802F0D8);
}

/* eventflags_ClearTwoHalfwordsAt2DE_802F0D8() -> nothing */
Next eventflags_ClearTwoHalfwordsAt2DE_802F0D8(void) {
    clear_two_halfwords_at_2de();
    RETURN_TO_CALLER();
}

/* ── eventFlags_ClearRangeAt2C8_802F0F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clear the event-flag block at toolkit->EventFlagsPtr + 0x2C8:
 * 0x16 halfwords are zero-filled. */
#define EVENT_FLAGS_CLEAR_OFFSET    0x2C8
#define EVENT_FLAGS_CLEAR_HALFWORDS 0x16

void clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4(void) {
    u32 event_flags = (uintptr_t)eToolkit.EventFlagsPtr;
    call_ZeroFillByHalfword(event_flags + EVENT_FLAGS_CLEAR_OFFSET, EVENT_FLAGS_CLEAR_HALFWORDS);
}

/* eventFlags_ClearRangeAt2C8_802F0F4 (r10 = toolkit); no outputs */
Next eventFlags_ClearRangeAt2C8_802F0F4(void) {
    clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4();
    RETURN_TO_CALLER();
}

/* ── SetEventFlagRangeFromImmediate ── */
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count);

/* Set a run of consecutive event flags, with the first flag's number given as two bytes:
 * the high part (flag_group) and the low byte (flag_index). */
SetFlagRangeResult set_event_flag_range_from_immediate(u32 flag_group, u32 flag_index, u32 count) {
    u32 first_flag = (flag_group << 8) | flag_index;

    return set_event_flag_range_SetEventFlagRange(first_flag, count);
}

/* SetEventFlagRangeFromImmediate(r0 = flag group, r1 = flag index, r2 = count)
 * -> r1 = last flag's bit mask, r2 = remaining count, r3 = last flag's byte address */
Next SetEventFlagRangeFromImmediate(void) {
    SetFlagRangeResult r = set_event_flag_range_from_immediate(R0, R1, R2);
    R1 = r.last_mask;
    R2 = r.remaining;
    R3 = (u32)(uintptr_t)r.last_byte;
    RETURN_TO_CALLER();
}

/* ── SetEventFlagRange ── */
/* Register values the original leaves behind after setting a run of flags. */

enum {
    FIRST_FLAG_MASK_SetEventFlagRange = 0x80, /* bit of the lowest-numbered flag in a byte */
    FLAG_BIT_INDEX_MASK_SetEventFlagRange = 7 /* position of a flag within its byte */
};

/* Set `count` consecutive event flags starting at `first_flag`.
 * Flags are stored most significant bit first. At least one flag is always set,
 * even if count is zero or negative. */
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count) {
    u8 *event_flags = eToolkit.EventFlagsPtr;
    u32 flag = first_flag;
    SetFlagRangeResult result;
    bool more;

    result.remaining = count;
    do {
        result.last_byte = &event_flags[flag >> 3];
        result.last_mask = (u32)FIRST_FLAG_MASK_SetEventFlagRange >> (flag & FLAG_BIT_INDEX_MASK_SetEventFlagRange);
        *result.last_byte |= result.last_mask;

        flag++;
        more = (s32)result.remaining > 1;
        result.remaining--;
    } while (more);

    return result;
}

/* SetEventFlagRange(r0 = first flag, r2 = count) -> r1, r2, r3 */
Next SetEventFlagRange(void) {
    SetFlagRangeResult r = set_event_flag_range_SetEventFlagRange(R0, R2);
    R1 = r.last_mask;
    R2 = r.remaining;
    R3 = (u32)(uintptr_t)r.last_byte;
    RETURN_TO_CALLER();
}

/* ── ClearEventFlagRangeFromImmediate ── */
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);

/* Clear a run of consecutive event flags whose first flag ID is given as two
 * immediate parts: the high byte and the low byte. Returns where the clearing ended. */
ClearedFlags clear_event_flag_range_from_immediate(u32 flag_high, u32 flag_low, u32 flag_count) {
    u32 first_flag = (flag_high << 8) | flag_low;

    return clear_event_flag_range_ClearEventFlagRange(first_flag, flag_count);
}

/* ClearEventFlagRangeFromImmediate(r0 = flag high byte, r1 = flag low byte, r2 = flag count) */
Next ClearEventFlagRangeFromImmediate(void) {
    ClearedFlags last = clear_event_flag_range_from_immediate(R0, R1, R2);
    R0 = last.byte;
    R2 = last.remaining;
    RETURN_TO_CALLER();
}

/* ── ClearEventFlagRange ── */

enum {
    FLAGS_PER_BYTE = 8,
    FIRST_FLAG_IN_BYTE_MASK = 0x80 /* flags are stored highest bit first */
};

/* Clear `count` consecutive event flags starting at `flag`.
 * At least one flag is always cleared, even if count <= 0. */
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count) {
    u8 *flags_address = eToolkit.EventFlagsPtr;
    u8 *event_flags = flags_address;
    ClearedFlags last;
    bool more;

    do {
        /* flags are packed eight per byte, highest bit first */
        u32 byte_index = flag / FLAGS_PER_BYTE;

        last.address = (uintptr_t)flags_address + byte_index;
        last.mask = FIRST_FLAG_IN_BYTE_MASK >> (flag % FLAGS_PER_BYTE);
        last.byte = event_flags[byte_index] & ~last.mask;
        event_flags[byte_index] = last.byte;

        flag++;
        more = (s32)count > 1;
        count--;
    } while (more);

    last.remaining = count;
    return last;
}

/* ClearEventFlagRange(r0 = first flag, r2 = number of flags) -> r0-r3 */
Next ClearEventFlagRange(void) {
    ClearedFlags last = clear_event_flag_range_ClearEventFlagRange(R0, R2);
    R0 = last.byte;
    R1 = last.mask;
    R2 = last.remaining;
    R3 = last.address;
    RETURN_TO_CALLER();
}

/* ── TestEventFlagRangeFromImmediate ── */
EventFlagRange test_event_flag_range(u32 flag, u32 count);

/* Test a run of consecutive event flags whose first flag ID is given as two immediate bytes
 * (high byte, low byte). */
EventFlagRange test_event_flag_range_from_immediate(u32 flagHigh, u32 flagLow, u32 count) {
    u32 firstFlag = (flagHigh << 8) | flagLow;

    return test_event_flag_range(firstFlag, count);
}

/* TestEventFlagRangeFromImmediate(r0 = flag high byte, r1 = flag low byte, r2 = count)
 * -> N/Z and registers as TestEventFlagRange leaves them */
Next TestEventFlagRangeFromImmediate(void) {
    EventFlagRange r = test_event_flag_range_from_immediate(R0, R1, R2);
    R1 = r.lastMask;
    R2 = r.remaining;
    R3 = r.lastByte;
    SET_FLAGS_NZ(r.allSet);
    RETURN_TO_CALLER();
}

/* ── TestEventFlagRange ── */
enum {
    FIRST_FLAG_MASK = 0x80, /* flags are stored MSB-first: flag 0 of a byte is its top bit */
    FLAG_BIT_INDEX_MASK = 7 /* position of a flag within its byte */
};

/* Test `count` consecutive event flags starting at `flag`.
 * At least one flag is always tested, even if count is zero or negative.
 * Flags are stored MSB-first within each byte of eEventFlags. */
EventFlagRange test_event_flag_range(u32 flag, u32 count) {
    u8 *eventFlags = eToolkit.EventFlagsPtr;
    const u8 *flagBytes = eventFlags;
    u32 numSet = 0;
    u32 remaining = count;
    bool more;
    EventFlagRange result;

    do {
        result.lastByte = (uintptr_t)eventFlags + (flag >> 3);
        result.lastMask = FIRST_FLAG_MASK >> (flag & FLAG_BIT_INDEX_MASK);
        if (flagBytes[flag >> 3] & result.lastMask) {
            numSet++;
        }
        flag++;
        more = (s32)remaining > 1;
        remaining--;
    } while (more);

    result.remaining = remaining;
    result.allSet = numSet == count;
    return result;
}

/* TestEventFlagRange(r0 = first flag, r2 = count) -> Z clear if all are set; r1, r2, r3 */
Next TestEventFlagRange(void) {
    EventFlagRange r = test_event_flag_range(R0, R2);
    R1 = r.lastMask;
    R2 = r.remaining;
    R3 = r.lastByte;
    SET_FLAGS_NZ(r.allSet);
    RETURN_TO_CALLER();
}

/* ── addMail_802f238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline u32 call_SetEventFlag(u32 flag) {
    return story_flag_set(flag).address;
}

/* Mail list: MAIL_LIST holds one byte per entry, MAIL_COUNT holds the entry count.
 * Each new entry goes to the front; the older entries shift back by one. */
#define MAIL_LIST  A_byte_2006530
#define MAIL_COUNT dword_2001140

enum {
    MAIL_ID_BASE = 0x1CA0,              /* mail id of the first list value */
    MAIL_COMPANION_FLAG_DISTANCE = 0x80 /* from a mail's event flag to its companion flag */
};

typedef struct {
    u32 shift_index; /* shift source index after the loop, or the mail id base if nothing moved */
    u32 last_value;  /* last entry moved, or the companion flag's byte address if nothing moved */
} AddMailResult;

/* Sets the two mail flags, shifts the list back one slot, and stores the new id at the front. */
static AddMailResult add_mail_entry(u32 raw_id) {
    AddMailResult out;
    u32 count, index, src, mail_id;
    u8 moved_byte;
    bool more;

    call_SetEventFlag(raw_id);
    out.last_value = call_SetEventFlag(raw_id + MAIL_COMPANION_FLAG_DISTANCE);

    mail_id = raw_id - MAIL_ID_BASE;
    count = MAIL_COUNT.unk_00;
    out.shift_index = MAIL_ID_BASE;

    /* Shift each existing entry back one slot, from the end of the list to the front. */
    if (count != 0) {
        index = count;
        src = count - 1;
        do {
            more = (s32)src >= 1;
            moved_byte = byte_2006530[src];
            byte_2006530[index] = moved_byte;
            index--;
            src--;
        } while (more);
        out.shift_index = src;
        out.last_value = moved_byte;
    }

    byte_2006530[0] = mail_id;
    MAIL_COUNT.unk_00 = count + 1;
    return out;
}

Next addMail_802f238(void) {
    AddMailResult res = add_mail_entry(R0);
    R1 = res.shift_index;
    R2 = MAIL_LIST;
    R3 = res.last_value;
    RETURN_TO_CALLER();
}

/* ── ow_removeQueuedEvent ── */
/*
 * ow_removeQueuedEvent: Removes an event id from the active-event list and clears its event flag pair (id and
 * id+0x80).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802F270-0802F2C8
 * THUMB, bn6f asm03_0.s:20761). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_removeQueuedEvent_typed) */
static Next L_ow_removeQueuedEvent(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0802F270: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0802F272: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0802F274: str r0, [sp] */
    ST32(SP, r0);
    /* 0802F276: ldr r1, off_802F2C4 // =0x1ca0 */
    r1 = 0x1CA0;
    /* 0802F278: sub r7, r0, r1 */
    r7 = r0 - r1;
    /* 0802F27A: ldr r6, off_802F2E0 // =dword_2001140 */
    r6 = A_dword_2001140;
    /* 0802F27C: ldr r1, [r6] */
    r1 = LD32(r6);
    /* 0802F27E: ldr r2, off_802F2DC // =byte_2006530 */
    r2 = A_byte_2006530;
L_0802F280:;
    /* 0802F280: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 0802F282: cmp r0, r7 */
    if (r0 == r7) {
        goto L_0802F28E;
    }
    /* 0802F284: beq loc_802F28E */
    /* 0802F286: add r2, #1 */
    r2 = r2 + 1;
    /* 0802F288: sub r1, #1 */
    {
        u32 a = r1, b = 1;
        r1 = a - b;
        if ((s32)a > (s32)b) {
            goto L_0802F280;
        }
    }
    /* 0802F28A: bgt loc_802F280 */
    /* 0802F28C: b loc_802F2BC */
    goto L_0802F2BC;
L_0802F28E:;
    /* 0802F28E: cmp r1, #1 */
    if ((s32)r1 <= (s32)1) {
        goto L_0802F29E;
    }
    /* 0802F290: ble loc_802F29E */
    /* 0802F292: add r3, r2, #1 */
    r3 = r2 + 1;
    /* 0802F294: ldrb r0, [r3] */
    r0 = LD8(r3);
    /* 0802F296: strb r0, [r2] */
    ST8(r2, r0);
    /* 0802F298: add r2, #1 */
    r2 = r2 + 1;
    /* 0802F29A: sub r1, #1 */
    r1 = r1 - 1;
    /* 0802F29C: b loc_802F28E */
    goto L_0802F28E;
L_0802F29E:;
    /* 0802F29E: mov r0, #0x80 */
    r0 = 0x80;
    /* 0802F2A0: strb r0, [r2] */
    ST8(r2, r0);
    /* 0802F2A2: ldrb r0, [r6] */
    r0 = LD8(r6);
    /* 0802F2A4: sub r0, #1 */
    r0 = r0 - 1;
    /* 0802F2A6: str r0, [r6] */
    ST32(r6, r0);
    /* 0802F2A8: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802F2AA: mov r7, r0 */
    r7 = r0;
    /* 0802F2AC: mov r0, r0 */
    r0 = r0;
    /* 0802F2AE: bl ClearEventFlag // (u16 entryFlagBitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x802F2B2 | 1u;
        CALL_LEAF(ClearEventFlag, 0x802F2B2);
        SYNC_CHECK(0x802F2B2, R2, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x802F2B2);
    }
    /* 0802F2B2: mov r0, r7 */
    r0 = r7;
    /* 0802F2B4: add r0, #0x80 */
    r0 = r0 + 0x80;
    /* 0802F2B6: mov r0, r0 */
    r0 = r0;
    /* 0802F2B8: bl ClearEventFlag // (u16 entryFlagBitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x802F2BC | 1u;
        CALL_LEAF(ClearEventFlag, 0x802F2BC);
        SYNC_CHECK(0x802F2BC, R2, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x802F2BC);
    }
L_0802F2BC:;
    /* 0802F2BC: add sp, sp, #4 */
    SP = SP + 4;
    /* 0802F2BE: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void ow_removeQueuedEvent_typed(u32 event_flag_id) {
    R0 = event_flag_id;
    u32 return_address = LR;
    run(L_ow_removeQueuedEvent);
    LR = return_address;
}

/*
 * ow_removeQueuedEvent(r0 = event_flag_id) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next ow_removeQueuedEvent(void) {
    ow_removeQueuedEvent_typed(R0);
    return DONE;
}
