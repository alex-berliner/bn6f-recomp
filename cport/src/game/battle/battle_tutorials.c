/*
 * battle/battle_tutorials.c
 * The steps and messages of the battle tutorials on the custom screen.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleTutorialCheckCustomScreen ── */
enum {
    TUTORIAL_PHASE_CUSTOM_SCREEN = 0x0A, /* the only phase this check applies to */

    SCREEN_NONE = 0, /* nothing to show */
    SCREEN_SECOND_STEP_PROMPT = 0x0B,
    SCREEN_FIRST_STEP_PROMPT = 0x0C,
    SCREEN_WRONG_PICK_NAG = 0x17,

    ALLOWED_PICK_LOW = 0, /* the two picks the tutorial accepts */
    ALLOWED_PICK_HIGH = 2
};

/* Shared tail: no tutorial screen. */
static u32 tutorial_screen_none(void) {
    return SCREEN_NONE;
}

/* Picks the tutorial screen code from the battle object's tutorial bytes. */
u32 tutorial_check_custom_screen(Rec_tutorial_check_custom_screen_battle_obj *battle_obj) {
    u32 phase, step, first_pick, second_pick, low_pick, high_pick;

    phase = battle_obj->unk_07;
    if (phase != TUTORIAL_PHASE_CUSTOM_SCREEN) {
        return SCREEN_NONE;
    }

    step = battle_obj->unk_08;
    if (step == 0) {
        return SCREEN_FIRST_STEP_PROMPT;
    }

    if (step == 1) {
        /* Single-pick step: the pick must be one of the two accepted ones. */
        u32 pick = battle_obj->unk_48;
        if (pick == ALLOWED_PICK_LOW || pick == ALLOWED_PICK_HIGH) {
            return SCREEN_SECOND_STEP_PROMPT;
        }
        return SCREEN_WRONG_PICK_NAG;
    }

    /* Two-pick step: sort the picks so the order they were made in does not matter. */
    first_pick = battle_obj->unk_48;
    second_pick = battle_obj->unk_49;
    if (first_pick >= second_pick) {
        low_pick = second_pick;
        high_pick = first_pick;
    } else {
        low_pick = first_pick;
        high_pick = second_pick;
    }

    /* No screen only when both accepted picks were made. */
    if (low_pick == ALLOWED_PICK_LOW && high_pick == ALLOWED_PICK_HIGH) {
        return SCREEN_NONE;
    }
    return SCREEN_WRONG_PICK_NAG;
}

/* battleTutorialCheckCustomScreen(r5 = battle object) -> r0 */
Next battleTutorialCheckCustomScreen(void) {
    R0 = tutorial_check_custom_screen(G(Rec_tutorial_check_custom_screen_battle_obj, R5));
    RETURN_TO_CALLER();
}

/* Entry at loc_80299B2: the caller already pushed lr, so pop the frame on return. */
Next loc_80299B2(void) {
    R0 = tutorial_screen_none();
    RETURN_POP_FRAME(0);
}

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
u32 get_battle_object_status_code(BattleObject *obj);
u32 action_index_for_entity(S20364C0 *entity);
u32 sub_8029B16_body(void);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

enum {
    /* values of FirstBattleTutorialStep: which check picks the script */
    TUTORIAL_STEP_OBJECT_STATUS = 0,
    TUTORIAL_STEP_ACTION_INDEX = 1,
    TUTORIAL_STEP_STUB = 3,
    TUTORIAL_STEP_IDLE = 0xFF,

    /* menu jump offset to switch to once a tutorial script has been started */
    JUMP_OFFSET_TUTORIAL_TEXT = 0x34
};

/* Drive one tick of the first-battle tutorial chatbox.
 * The check for the current tutorial step picks a script index; if it is non-zero,
 * run that script from the step's archive, remember the menu's jump offset in Unk_0d,
 * switch to the tutorial text state and clear the handled flag and cust menu step. */
void driver_step(S20364C0 *menu) {
    u32 step = menu->FirstBattleTutorialStep;

    if (step == TUTORIAL_STEP_IDLE) {
        return;
    }

    u32 script_idx;
    switch (step) {
    case TUTORIAL_STEP_OBJECT_STATUS:
        script_idx = get_battle_object_status_code((BattleObject *)menu);
        break;
    case TUTORIAL_STEP_ACTION_INDEX:
        script_idx = action_index_for_entity(menu);
        break;
    case TUTORIAL_STEP_STUB:
        script_idx = sub_8029B16_body();
        break;
    default:
        return;
    }

    if (script_idx == 0) {
        return;
    }

    /* one text script archive per tutorial step */
    u16 *const *archives = (u16 *const *)TextScriptFirstBattleTutorials;
    chatbox_runScript_impl(archives[menu->FirstBattleTutorialStep], script_idx);

    menu->Unk_0d = menu->CustMenuState;
    menu->CustMenuState = JUMP_OFFSET_TUTORIAL_TEXT;
    menu->StateHandledAndCustMenuStep = 0;
}

Next firstBattleTutorial_step_8029A56(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    driver_step(G(S20364C0, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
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
u32 scaled_slot_value(u8 *record, bool force_zero);
u32 first_check_step_flag_result(S20364C0 *tutorial);
u32 first_get_step_script_id(S20364C0 *object);
u32 first_check_text_trigger(S20364C0 *object);

/* The steps of the first battle tutorial that can show a text. */
enum {
    TUTORIAL_STEP_START = 0,
    TUTORIAL_STEP_FLAG = 1,
    TUTORIAL_STEP_SCRIPT_A = 3,
    TUTORIAL_STEP_SCRIPT_B = 4,
    TUTORIAL_STEP_TRIGGER = 6
};

enum { CUST_MENU_STATE_TUTORIAL_TEXT = 0x34 };

/* The script of the current step's text archive that shall play now, 0 for none. */
static u32 tutorial_script(S20364C0 *work) {
    switch (work->FirstBattleTutorialStep) {
    case TUTORIAL_STEP_START:
        return scaled_slot_value((u8 *)work, false);
    case TUTORIAL_STEP_FLAG:
        return first_check_step_flag_result(work);
    case TUTORIAL_STEP_SCRIPT_A:
    case TUTORIAL_STEP_SCRIPT_B:
        return first_get_step_script_id(work);
    case TUTORIAL_STEP_TRIGGER:
        return first_check_text_trigger(work);
    default: /* the other steps, and 0xFF after the tutorial, have no text */
        return 0;
    }
}

/* Start the tutorial text that the current step asks for, and let the custom screen wait for
 * it; the state to go back to is kept. Returns whether a text was started. */
u32 tutorial_text_update(S20364C0 *work) {
    u32 script = tutorial_script(work);
    if (script == 0) {
        return false;
    }
    chatbox_runScript_impl((u16 *)(uintptr_t)TextScriptFirstBattleTutorials[work->FirstBattleTutorialStep], script);
    work->Unk_0d = work->CustMenuState;
    work->CustMenuState = CUST_MENU_STATE_TUTORIAL_TEXT;
    work->StateHandledAndCustMenuStep = 0;
    return true;
}

/* battleTutorial_first_checkTextStep_8029B1C(r5 = custom screen) -> r0 */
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
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);

enum {
    /* menu states in which the OK button stays in place instead of scrolling with BG2 */
    MENU_STATE_FIXED_A = 0x44,
    MENU_STATE_FIXED_B = 0x48,
    SCROLL_LIMIT = 0x67, /* scrolled further than this, the button is off the screen */

    BUTTON_X = 0x57,
    OAM_X_MASK = 0x1FF,
    OAM_X_SHIFT = 16,
    OAM_AFFINE_INDEX_SHIFT = 25,
    OAM_ONE_PIXEL_X = 1 << OAM_X_SHIFT,
    BUTTON_TILE_ATTRIBUTES = 0xB782,
    BUTTON_SPRITE_LAYER = 1,

    PULSE_STEP_COUNT = 0x14, /* phases 1 to 0x13 scale the button */
    /* phases in which the button is moved */
    PULSE_UP_FIRST = 2,
    PULSE_UP_LAST = 6,
    PULSE_UP_MORE_FIRST = 3,
    PULSE_UP_MORE_LAST = 4,
    PULSE_RIGHT_FIRST = 5,
    PULSE_RIGHT_LAST = 11,
    PULSE_LEFT_FIRST = 2,
    PULSE_LEFT_LAST = 3
};
#define BUTTON_OAM_BASE 0x800001FCu /* the button's fixed OAM attribute bits and its Y position */

/* Move the button with its pulse, so that it grows and shrinks around its centre. */
static u32 pulse_offset(u32 attributes, u32 phase) {
    if (phase >= PULSE_UP_FIRST && phase <= PULSE_UP_LAST) {
        attributes -= 1;
    }
    if (phase >= PULSE_UP_MORE_FIRST && phase <= PULSE_UP_MORE_LAST) {
        attributes -= 1;
    }
    if (phase >= PULSE_RIGHT_FIRST && phase <= PULSE_RIGHT_LAST) {
        attributes += OAM_ONE_PIXEL_X;
    }
    if (phase >= PULSE_LEFT_FIRST && phase <= PULSE_LEFT_LAST) {
        attributes -= OAM_ONE_PIXEL_X;
    }
    return attributes;
}

/* Queue the chip-select button's sprite, then advance its pulse and, for the phases that have one, set the affine
 * transform of the current step. Does nothing while the button is scrolled off the screen. */
ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(
    S20364C0 *obj) {
    u32 scroll = 0;
    if (obj->CustMenuState != MENU_STATE_FIXED_B && obj->CustMenuState != MENU_STATE_FIXED_A) {
        scroll = eToolkit.RenderInfoPtr->BG2ScrollX;
        if (scroll > SCROLL_LIMIT) {
            return (ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08){.drawn = false};
        }
    }

    u32 attributes = (((BUTTON_X - scroll) & OAM_X_MASK) << OAM_X_SHIFT) + BUTTON_OAM_BASE;
    u32 actor = obj->ActorIndex;
    attributes = pulse_offset(attributes, obj->PulsePhase) | actor << OAM_AFFINE_INDEX_SHIFT;
    fifo_push_record16(attributes, BUTTON_TILE_ATTRIBUTES, BUTTON_SPRITE_LAYER, 0);

    ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 result = {true, BUTTON_SPRITE_LAYER, 0};
    u32 phase = obj->PulsePhase;
    if (phase == 0) {
        return result;
    }
    if (phase >= PULSE_STEP_COUNT) {
        /* Pulse finished. */
        obj->PulsePhase = 0;
        return result;
    }

    obj->PulsePhase = phase + 1;
    /* each step has two bytes: the angle and the scale */
    const u8 *step = &byte_8029CAC[(phase - 1) * 2];
    AffineSetup affine = set_affine_entries(step[0], step[1], actor, step[1]);
    result.layer_or_table_index = affine.table_index;
    result.scale_y = affine.scale_y;
    return result;
}

/* battleObject_chipSelectAnimTick_8029C08(r5 = custom screen state) -> r2, r3 */
Next battleObject_chipSelectAnimTick_8029C08(void) {
    ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 tick =
        chip_select_tick_battleObject_chipSelectAnimTick_8029C08(G(S20364C0, R5));
    R2 = set_or_kept(tick.drawn, tick.layer_or_table_index, R2);
    R3 = set_or_kept(tick.drawn, tick.scale_y, R3);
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
BattleEndingCheck check_battle_ending(u32 carried_value);
u32 clear_fixed_background_rect(void);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    STEP_TIMER_CYCLE_MASK = 0x1F, /* the step timer is read modulo 32 frames */
    LATE_PHASE_FRAME = 0x1C,      /* from this frame of the cycle on, the fixed-argument routine runs */
    ENDING_STRIP_COLUMN = 0xF,
    ENDING_STRIP_ROW = 4,
    ENDING_STRIP_TILE_BLOCK = 3,
    ENDING_STRIP_WIDTH = 7,
    ENDING_STRIP_HEIGHT = 2
};

/* battle_endingBgUpdate_8029D34: once the battle is ending, redraw the ending
 * background tiles, choosing the path from the screen's step timer.
 * The first member of the result is the tile offset the drawing left (the given one if nothing was drawn).
 * data_address is written only while the battle is ending: it receives the address the battle check
 * or the tile copy left. */
probe_result update_ending_background(S20364C0 *screen, u16 *ending_tiles, u32 tile_offset, u32 *data_address) {
    /* the check's argument and the late routine's two arguments are only handed back, and not used here */
    BattleEndingCheck ending = check_battle_ending(0);
    if (ending.is_ending == 0) {
        return (probe_result){tile_offset};
    }
    *data_address = ending.state_address;

    u32 frame = screen->StepTimer & STEP_TIMER_CYCLE_MASK;
    if (frame >= LATE_PHASE_FRAME) {
        *data_address = 0;
        return (probe_result){clear_fixed_background_rect()};
    }

    CopyTilesResult copy = copy_background_tile_block(ENDING_STRIP_COLUMN, ENDING_STRIP_ROW, ENDING_STRIP_TILE_BLOCK,
                                                      ending_tiles, ENDING_STRIP_WIDTH, ENDING_STRIP_HEIGHT);
    *data_address = copy.tile_ptr;
    return (probe_result){copy.offset};
}

Next battle_endingBgUpdate_8029D34(void) {
    /* the original pops r4, r5 and lr back off the stack and keeps r6 and r7 */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_lr = LR;
    R2 = update_ending_background(G(S20364C0, R5), G(u16, A_byte_8029D64), R2, &R3).tile_offset;
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── bg_call3005EbaFixedArgs_8029D80 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* The rectangle of background tiles that this routine clears. */
enum { CLEAR_RECT_X = 15, CLEAR_RECT_Y = 4, CLEAR_RECT_BACKGROUND = 3, CLEAR_RECT_WIDTH = 7, CLEAR_RECT_HEIGHT = 2 };

/* Clear a fixed 7x2 rectangle of background 3. Returns the tile offset the fill leaves. */
u32 clear_fixed_background_rect(void) {
    return fill_background_rect(CLEAR_RECT_X, CLEAR_RECT_Y, CLEAR_RECT_BACKGROUND, 0, CLEAR_RECT_WIDTH,
                                CLEAR_RECT_HEIGHT);
}

/* bg_call3005EbaFixedArgs_8029D80() -> r2 = tile offset, r3 */
Next bg_call3005EbaFixedArgs_8029D80(void) {
    R2 = clear_fixed_background_rect();
    R3 = 0; /* the tile */
    RETURN_TO_CALLER();
}
